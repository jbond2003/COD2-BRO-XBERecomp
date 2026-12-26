// ui/fe_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// UIPicture_GetSize (00011A90)
// a picture's width (index 0) or height (index 1): its bounds' max minus min, at the game's precision, left on the
// x87 stack; eax the min's (the pointer to it). The bounds go where the game's frame has them (0x18 and 0xc below
// the return address), the calls at the game's depth
void UIPicture_GetSize(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00011A90 sub esp, 0x18
    Push(c, c.esi);  // 00011A93 push esi
    Push(c, c.edi);  // 00011A94 push edi
    c.eax = c.esp + 0x8u;  // 00011A95 lea eax, [esp+0x08]
    c.esi = c.ecx;  // 00011A99 mov esi, ecx
    Push(c, c.eax);  // 00011A9B push eax
    c.eax = c.esi;  // 00011A9C mov eax, esi
    CallAt(c, 0x0032C430, 0x00011AA3);  // 00011A9E call 0x0032C430
    c.ecx = c.esp + 0x14u;  // 00011AA3 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 00011AA7 mov edi, eax
    Push(c, c.ecx);  // 00011AA9 push ecx
    c.eax = c.esi;  // 00011AAA mov eax, esi
    CallAt(c, 0x0032C200, 0x00011AB1);  // 00011AAC call 0x0032C200
    x87_push(c, double(F(c.edi)));  // 00011AB1 fld [edi]
    { uint32_t ea = (uint32_t)(c.eax); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00011AB3 fsub [eax]
    c.edi = Pop(c);  // 00011AB5 pop edi
    c.esi = Pop(c);  // 00011AB6 pop esi
    c.esp = c.esp + 0x18u;  // 00011AB7 add esp, 0x18
    return Ret(c);  // 00011ABA ret
}

// UIPicture_GetSize_00011AC0 (00011AC0)
// a picture's width (index 0) or height (index 1): its bounds' max minus min, at the game's precision, left on the
// x87 stack; eax the min's (the pointer to it). The bounds go where the game's frame has them (0x18 and 0xc below
// the return address), the calls at the game's depth
void UIPicture_GetSize_00011AC0(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00011AC0 sub esp, 0x18
    Push(c, c.esi);  // 00011AC3 push esi
    Push(c, c.edi);  // 00011AC4 push edi
    c.eax = c.esp + 0x8u;  // 00011AC5 lea eax, [esp+0x08]
    c.esi = c.ecx;  // 00011AC9 mov esi, ecx
    Push(c, c.eax);  // 00011ACB push eax
    c.eax = c.esi;  // 00011ACC mov eax, esi
    CallAt(c, 0x0032C430, 0x00011AD3);  // 00011ACE call 0x0032C430
    c.ecx = c.esp + 0x14u;  // 00011AD3 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 00011AD7 mov edi, eax
    Push(c, c.ecx);  // 00011AD9 push ecx
    c.eax = c.esi;  // 00011ADA mov eax, esi
    CallAt(c, 0x0032C200, 0x00011AE1);  // 00011ADC call 0x0032C200
    x87_push(c, double(F(c.edi + 0x4u)));  // 00011AE1 fld [edi+0x04]
    { uint32_t ea = (uint32_t)(c.eax + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00011AE4 fsub [eax+0x04]
    c.edi = Pop(c);  // 00011AE7 pop edi
    c.esi = Pop(c);  // 00011AE8 pop esi
    c.esp = c.esp + 0x18u;  // 00011AE9 add esp, 0x18
    return Ret(c);  // 00011AEC ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00011A90) { decomp::exact::UIPicture_GetSize(ctx); }
DECOMP_FUNC(00011AC0) { decomp::exact::UIPicture_GetSize_00011AC0(ctx); }
