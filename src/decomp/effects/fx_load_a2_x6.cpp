// effects/fx_load: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// FX_LoadEffectFromStream (00291140)
// an effect file read from a stream (eax, ecx: set up in a local by 0x554b0, closed by 0x554e0) by FX_LoadEffectFile
// (with ebx and `name`); when that gives an effect, a slot is made for `name` (0x28eeb0, into a local) in the table
// of `owner` at +0x5c+ebx*4 (0x25150) and the effect stored in it. eax as the close leaves it
void FX_LoadEffectFromStream(X86Context& c) {
    c.esp = c.esp - 0x34u;  // 00291140 sub esp, 0x34
    Push(c, c.esi);  // 00291143 push esi
    Push(c, c.edi);  // 00291144 push edi
    c.edi = R32(c.esp + 0x44u);  // 00291145 mov edi, [esp+0x44]
    Push(c, c.eax);  // 00291149 push eax
    Push(c, c.ecx);  // 0029114A push ecx
    c.ecx = c.esp + 0x10u;  // 0029114B lea ecx, [esp+0x10]
    CallAt(c, 0x000554B0, 0x00291154);  // 0029114F call 0x000554B0
    Push(c, c.ebx);  // 00291154 push ebx
    Push(c, c.edi);  // 00291155 push edi
    c.eax = c.esp + 0x10u;  // 00291156 lea eax, [esp+0x10]
    CallAt(c, 0x0023E6C0, 0x0029115F);  // 0029115A call 0x0023E6C0
    c.esi = c.eax;  // 0029115F mov esi, eax
    c.esp = c.esp + 0x8u;  // 00291161 add esp, 0x08
    if (c.esi != 0) {  // 00291166 jz 0x0029118A
        c.eax = c.edi;  // 00291168 mov eax, edi
        c.edi = c.esp + 0x1Cu;  // 0029116A lea edi, [esp+0x1C]
        CallAt(c, 0x0028EEB0, 0x00291173);  // 0029116E call 0x0028EEB0
        c.edx = R32(c.esp + 0x40u);  // 00291173 mov edx, [esp+0x40]
        c.edi = R32(c.edx + c.ebx * 4 + 0x5Cu);  // 00291177 mov edi, [edx+ebx*4+0x5C]
        c.ecx = R32(c.esp + 0x1Cu);  // 0029117B mov ecx, [esp+0x1C]
        c.eax = c.esp + 0x20u;  // 0029117F lea eax, [esp+0x20]
        CallAt(c, 0x00025150, 0x00291188);  // 00291183 call 0x00025150
        W32(c.eax, c.esi);  // 00291188 mov [eax], esi
    }
    c.ecx = c.esp + 0x8u;  // 0029118A lea ecx, [esp+0x08]
    CallAt(c, 0x000554E0, 0x00291193);  // 0029118E call 0x000554E0
    c.edi = Pop(c);  // 00291193 pop edi
    c.esi = Pop(c);  // 00291194 pop esi
    c.esp = c.esp + 0x34u;  // 00291195 add esp, 0x34
    return Ret(c, 0x8);  // 00291198 ret 0x08
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00291140) { decomp::exact::FX_LoadEffectFromStream(ctx); }
