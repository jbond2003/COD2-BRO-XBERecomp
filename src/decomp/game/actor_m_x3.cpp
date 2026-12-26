// game/actor: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_00216E77 (00216E77): not in the symbol list
void Func_00216E77(X86Context& c) {
    c.ecx = R32(c.esp + 0xB0u);  // 00216E77 mov ecx, [esp+0xB0]
    if (c.ecx == c.ebx) {  // 00216E80 jnz 0x00216EB6
        c.ecx = c.esp + 0x68u;  // 00216E82 lea ecx, [esp+0x68]
        CallAt(c, 0x0011D640, 0x00216E8B);  // 00216E86 call 0x0011D640
        c.ecx = c.esp + 0x64u;  // 00216E8B lea ecx, [esp+0x64]
        CallAt(c, 0x0011D640, 0x00216E94);  // 00216E8F call 0x0011D640
        c.ecx = c.esp + 0x60u;  // 00216E94 lea ecx, [esp+0x60]
        CallAt(c, 0x0011D640, 0x00216E9D);  // 00216E98 call 0x0011D640
        c.ecx = c.esp + 0x5Cu;  // 00216E9D lea ecx, [esp+0x5C]
        CallAt(c, 0x0011D640, 0x00216EA6);  // 00216EA1 call 0x0011D640
        c.edi = Pop(c);  // 00216EA6 pop edi
        c.esi = Pop(c);  // 00216EA7 pop esi
        c.ebp = Pop(c);  // 00216EA8 pop ebp
        c.eax = 0x1u;  // 00216EA9 mov eax, 0x01
        c.ebx = Pop(c);  // 00216EAE pop ebx
        c.esp = c.esp + 0x9Cu;  // 00216EAF add esp, 0x9C
        return Ret(c);  // 00216EB5 ret
    }
    c.edx = R32(c.esp + 0xC8u);  // 00216EB6 mov edx, [esp+0xC8]
    Push(c, c.edx);  // 00216EBD push edx
    c.edx = R32(c.esp + 0xC8u);  // 00216EBE mov edx, [esp+0xC8]
    Push(c, c.edx);  // 00216EC5 push edx
    c.edx = R32(c.esp + 0xBCu);  // 00216EC6 mov edx, [esp+0xBC]
    Push(c, c.eax);  // 00216ECD push eax
    c.eax = R32(c.esp + 0xC4u);  // 00216ECE mov eax, [esp+0xC4]
    Push(c, c.edi);  // 00216ED5 push edi
    Push(c, c.esi);  // 00216ED6 push esi
    Push(c, c.eax);  // 00216ED7 push eax
    CallAt(c, 0x002144F0, 0x00216EDD);  // 00216ED8 call 0x002144F0
    c.ecx = c.esp + 0x68u;  // 00216EDD lea ecx, [esp+0x68]
    c.esi = c.eax;  // 00216EE1 mov esi, eax
    CallAt(c, 0x0011D640, 0x00216EE8);  // 00216EE3 call 0x0011D640
    c.ecx = c.esp + 0x64u;  // 00216EE8 lea ecx, [esp+0x64]
    CallAt(c, 0x0011D640, 0x00216EF1);  // 00216EEC call 0x0011D640
    c.ecx = c.esp + 0x60u;  // 00216EF1 lea ecx, [esp+0x60]
    CallAt(c, 0x0011D640, 0x00216EFA);  // 00216EF5 call 0x0011D640
    c.ecx = c.esp + 0x5Cu;  // 00216EFA lea ecx, [esp+0x5C]
    CallAt(c, 0x0011D640, 0x00216F03);  // 00216EFE call 0x0011D640
    c.edi = Pop(c);  // 00216F03 pop edi
    c.eax = c.esi;  // 00216F04 mov eax, esi
    c.esi = Pop(c);  // 00216F06 pop esi
    c.ebp = Pop(c);  // 00216F07 pop ebp
    c.ebx = Pop(c);  // 00216F08 pop ebx
    c.esp = c.esp + 0x9Cu;  // 00216F09 add esp, 0x9C
    return Ret(c);  // 00216F0F ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00216E77) { decomp::exact::Func_00216E77(ctx); }
