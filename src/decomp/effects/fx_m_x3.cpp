// effects/fx: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_0009D500 (0009D500): not in the symbol list
void Func_0009D500(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 0009D503 push esi
    Push(c, c.edi);  // 0009D504 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0009D52B;  // 0009D505 jnl 0x0009D52B
    c.esi = 0x1u;  // 0009D507 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0009D50C shl esi, cl
loc_0009D50E:
    c.edi = R32(0x3F8320u);  // 0009D50E mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 0009D514 or edi, esi
    c.ecx = c.ecx << 5u;  // 0009D516 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 0009D519 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 0009D51F add ecx, eax
    c.edi = Pop(c);  // 0009D521 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 0009D522 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 0009D529 pop esi
    return Ret(c);  // 0009D52A ret
loc_0009D52B:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 0009D52E jnl 0x0009D539
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 0009D530 mov esi, [eax*4+0x8314F8]
        goto loc_0009D50E;  // 0009D537 jmp 0x0009D50E
    }
    if (c.eax == 0x1Cu) {  // 0009D53C jnz 0x0009D548
        Push(c, c.edx);  // 0009D53E push edx
        Push(c, c.ecx);  // 0009D53F push ecx
        CallAt(c, 0x003E8A20, 0x0009D545);  // 0009D540 call 0x003E8A20
        c.edi = Pop(c);  // 0009D545 pop edi
        c.esi = Pop(c);  // 0009D546 pop esi
        return Ret(c);  // 0009D547 ret
    }
    if (c.eax == 0x1Du) {  // 0009D54B jnz 0x0009D557
        Push(c, c.edx);  // 0009D54D push edx
        Push(c, c.ecx);  // 0009D54E push ecx
        CallAt(c, 0x003E8BA0, 0x0009D554);  // 0009D54F call 0x003E8BA0
        c.edi = Pop(c);  // 0009D554 pop edi
        c.esi = Pop(c);  // 0009D555 pop esi
        return Ret(c);  // 0009D556 ret
    }
    if (c.eax == 0x1Eu) {  // 0009D55A jnz 0x0009D566
        Push(c, c.edx);  // 0009D55C push edx
        Push(c, c.ecx);  // 0009D55D push ecx
        CallAt(c, 0x003E8BF0, 0x0009D563);  // 0009D55E call 0x003E8BF0
        c.edi = Pop(c);  // 0009D563 pop edi
        c.esi = Pop(c);  // 0009D564 pop esi
        return Ret(c);  // 0009D565 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 0009D569 jnle 0x0009D573
        Push(c, c.edx);  // 0009D56B push edx
        Push(c, c.eax);  // 0009D56C push eax
        Push(c, c.ecx);  // 0009D56D push ecx
        CallAt(c, 0x003E8B30, 0x0009D573);  // 0009D56E call 0x003E8B30
    }
    c.edi = Pop(c);  // 0009D573 pop edi
    c.esi = Pop(c);  // 0009D574 pop esi
    return Ret(c);  // 0009D575 ret
}

// Func_0009D580 (0009D580): not in the symbol list
void Func_0009D580(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 0009D580 add ecx, 0x60
    if (c.eax == 0x1u) {  // 0009D586 jnz 0x0009D58D
        return Jump(c, 0x003E7440);  // 0009D588 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 0009D58D shl eax, 0x02
    Push(c, c.eax);  // 0009D590 push eax
    CallAt(c, 0x003E7490, 0x0009D596);  // 0009D591 call 0x003E7490
    return Ret(c);  // 0009D596 ret
}

// Func_000A6610 (000A6610): not in the symbol list
void Func_000A6610(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 000A6613 push esi
    Push(c, c.edi);  // 000A6614 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_000A663B;  // 000A6615 jnl 0x000A663B
    c.esi = 0x1u;  // 000A6617 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 000A661C shl esi, cl
loc_000A661E:
    c.edi = R32(0x3F8320u);  // 000A661E mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 000A6624 or edi, esi
    c.ecx = c.ecx << 5u;  // 000A6626 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 000A6629 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 000A662F add ecx, eax
    c.edi = Pop(c);  // 000A6631 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 000A6632 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 000A6639 pop esi
    return Ret(c);  // 000A663A ret
loc_000A663B:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 000A663E jnl 0x000A6649
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 000A6640 mov esi, [eax*4+0x8314F8]
        goto loc_000A661E;  // 000A6647 jmp 0x000A661E
    }
    if (c.eax == 0x1Cu) {  // 000A664C jnz 0x000A6658
        Push(c, c.edx);  // 000A664E push edx
        Push(c, c.ecx);  // 000A664F push ecx
        CallAt(c, 0x003E8A20, 0x000A6655);  // 000A6650 call 0x003E8A20
        c.edi = Pop(c);  // 000A6655 pop edi
        c.esi = Pop(c);  // 000A6656 pop esi
        return Ret(c);  // 000A6657 ret
    }
    if (c.eax == 0x1Du) {  // 000A665B jnz 0x000A6667
        Push(c, c.edx);  // 000A665D push edx
        Push(c, c.ecx);  // 000A665E push ecx
        CallAt(c, 0x003E8BA0, 0x000A6664);  // 000A665F call 0x003E8BA0
        c.edi = Pop(c);  // 000A6664 pop edi
        c.esi = Pop(c);  // 000A6665 pop esi
        return Ret(c);  // 000A6666 ret
    }
    if (c.eax == 0x1Eu) {  // 000A666A jnz 0x000A6676
        Push(c, c.edx);  // 000A666C push edx
        Push(c, c.ecx);  // 000A666D push ecx
        CallAt(c, 0x003E8BF0, 0x000A6673);  // 000A666E call 0x003E8BF0
        c.edi = Pop(c);  // 000A6673 pop edi
        c.esi = Pop(c);  // 000A6674 pop esi
        return Ret(c);  // 000A6675 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 000A6679 jnle 0x000A6683
        Push(c, c.edx);  // 000A667B push edx
        Push(c, c.eax);  // 000A667C push eax
        Push(c, c.ecx);  // 000A667D push ecx
        CallAt(c, 0x003E8B30, 0x000A6683);  // 000A667E call 0x003E8B30
    }
    c.edi = Pop(c);  // 000A6683 pop edi
    c.esi = Pop(c);  // 000A6684 pop esi
    return Ret(c);  // 000A6685 ret
}

// Func_000A6690 (000A6690): not in the symbol list
void Func_000A6690(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 000A6690 add ecx, 0x60
    if (c.eax == 0x1u) {  // 000A6696 jnz 0x000A669D
        return Jump(c, 0x003E7440);  // 000A6698 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 000A669D shl eax, 0x02
    Push(c, c.eax);  // 000A66A0 push eax
    CallAt(c, 0x003E7490, 0x000A66A6);  // 000A66A1 call 0x003E7490
    return Ret(c);  // 000A66A6 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0009D500) { decomp::exact::Func_0009D500(ctx); }
DECOMP_FUNC(0009D580) { decomp::exact::Func_0009D580(ctx); }
DECOMP_FUNC(000A6610) { decomp::exact::Func_000A6610(ctx); }
DECOMP_FUNC(000A6690) { decomp::exact::Func_000A6690(ctx); }
