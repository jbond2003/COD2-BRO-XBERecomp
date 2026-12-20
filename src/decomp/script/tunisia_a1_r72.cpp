// script / TUNISIA mission section, agent 1 round 72: tunisia level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_tunisia_HandleSkipto_WaitTill_4B4760 (004B4760): a piece of BroLvl_tunisia_HandleSkipto (+0x110); calls Scr_WaitTill; the script interface's 0x922880
void BroLvl_tunisia_HandleSkipto_WaitTill_4B4760(X86Context& c) {
    c.eax = 0xE2A210CFu;  // 004B4760 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004B4765 push eax
    Push(c, c.ecx);  // 004B4766 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 004B4767 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 004B476B mov eax, esp
    W32(c.eax, c.ecx);  // 004B476D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004B4774);  // 004B476F call 0x0011E570
    c.edx = R32(c.esp + 0x10u);  // 004B4774 mov edx, [esp+0x10]
    Push(c, c.edx);  // 004B4778 push edx
    CallAt(c, R32(0x922880u), 0x004B477F);  // 004B4779 call [0x00922880]
    c.esp = c.esp + 0xCu;  // 004B477F add esp, 0x0C
    return Ret(c);  // 004B4782 ret
}

// BroLvl_tunisia__DestroyTruck_Wait_4B52D0 (004B52D0): a piece of Bro_tunisia2__DestroyTruck (+0x130); calls Scr_Wait; the script interface's 0x9221A4
void BroLvl_tunisia__DestroyTruck_Wait_4B52D0(X86Context& c) {
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0xCu)));  // 004B52D0 cvtsi2ss xmm0, [esp+0x0C]
    Push(c, c.ecx);  // 004B52D6 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 004B52D7 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x004B52E1);  // 004B52DC call 0x0011E4F0
    c.eax = R32(c.esp + 0xCu);  // 004B52E1 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 004B52E5 mov ecx, [esp+0x08]
    Push(c, c.eax);  // 004B52E9 push eax
    Push(c, c.ecx);  // 004B52EA push ecx
    CallAt(c, R32(0x9221A4u), 0x004B52F1);  // 004B52EB call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 004B52F1 add esp, 0x0C
    return Ret(c);  // 004B52F4 ret
}

// BroLvl_tunisia_WaitOnObject_4B71C0 (004B71C0): a piece of FUN_004b7190 (+0x30); calls Scr_WaitOnObject; the script interface's 0x9224A4
void BroLvl_tunisia_WaitOnObject_4B71C0(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004B71C0 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x898u);  // 004B71C5 mov ecx, [eax+0x898]
    Push(c, 0x0u);  // 004B71CB push 0x00
    Push(c, c.ecx);  // 004B71CD push ecx
    CallAt(c, R32(0x9224A4u), 0x004B71D4);  // 004B71CE call [0x009224A4]
    c.edx = R32(0x921D6Cu);  // 004B71D4 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x898u);  // 004B71DA mov eax, [edx+0x898]
    Push(c, c.eax);  // 004B71E0 push eax
    CallAt(c, 0x0011E780, 0x004B71E6);  // 004B71E1 call 0x0011E780
    c.esp = c.esp + 0xCu;  // 004B71E6 add esp, 0x0C
    return Ret(c);  // 004B71E9 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B4760) { decomp::BroLvl_tunisia_HandleSkipto_WaitTill_4B4760(ctx); }
DECOMP_FUNC(004B52D0) { decomp::BroLvl_tunisia__DestroyTruck_Wait_4B52D0(ctx); }
DECOMP_FUNC(004B71C0) { decomp::BroLvl_tunisia_WaitOnObject_4B71C0(ctx); }
