// ui / fe_setup, agent 3 round 20: small functions (0x32A770, 0x32A7B0).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// FE_SetupScreenDestroy (0032A770): (ecx the screen) the vtable reset, 0x316320 when 0x95F454 is set, 0x95F91A cleared
// and the +0x1C child destroyed
void FE_SetupScreenDestroy(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F454u);  // 0032A770 mov eax, [0x0095F454]
    ua = c.eax;
    Push(c, c.esi);  // 0032A777 push esi
    c.esi = c.ecx;  // 0032A778 mov esi, ecx
    W32(c.esi, 0x82905Cu);  // 0032A77A mov dword ptr [esi], 0x82905C
    if (ua != 0) {  // 0032A780 jz 0x0032A78C
        Push(c, 0x1u);  // 0032A782 push 0x01
        CallAt(c, 0x00316320, 0x0032A789);  // 0032A784 call 0x00316320
        c.esp = c.esp + 0x4u;  // 0032A789 add esp, 0x04
    }
    W8(0x95F91Au, uint8_t(0x0u));  // 0032A78C mov byte ptr [0x0095F91A], 0x00
    c.ecx = R32(c.esi + 0x1Cu);  // 0032A793 mov ecx, [esi+0x1C]
    if (c.ecx != 0) {  // 0032A798 jz 0x0032A7A0
        c.eax = R32(c.ecx);  // 0032A79A mov eax, [ecx]
        Push(c, 0x1u);  // 0032A79C push 0x01
        CallAt(c, R32(c.eax), 0x0032A7A0);  // 0032A79E call [eax]
    }
    c.ecx = c.esi;  // 0032A7A0 mov ecx, esi
    c.esi = Pop(c);  // 0032A7A2 pop esi
    return Jump(c, 0x00314790);  // 0032A7A3 jmp 0x00314790
}

// FE_SetupSetLayer (0032A7B0): (esi the screen, eax the layer) +0x34 set, Panel_SetLayer and the named item's text set
void FE_SetupSetLayer(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0032A7B0 push edi
    c.edi = c.eax;  // 0032A7B1 mov edi, eax
    ua = c.edi;
    W32(c.esi + 0x34u, c.edi);  // 0032A7B5 mov [esi+0x34], edi
    if (ua != 0) {  // 0032A7B8 jz 0x0032A7DD
        Push(c, c.ebx);  // 0032A7BA push ebx
        Push(c, 0x2u);  // 0032A7BB push 0x02
        CallAt(c, 0x00310070, 0x0032A7C2);  // 0032A7BD call 0x00310070
        c.eax = R32(c.esi + 0x34u);  // 0032A7C2 mov eax, [esi+0x34]
        Push(c, c.eax);  // 0032A7C5 push eax
        c.ebx = 0x82CBD0u;  // 0032A7C6 mov ebx, 0x82CBD0
        CallAt(c, 0x003215C0, 0x0032A7D0);  // 0032A7CB call 0x003215C0
        c.edx = R32(c.eax);  // 0032A7D0 mov edx, [eax]
        Push(c, 0x82CBB0u);  // 0032A7D2 push 0x82CBB0
        c.ecx = c.eax;  // 0032A7D7 mov ecx, eax
        CallAt(c, R32(c.edx + 0x6Cu), 0x0032A7DC);  // 0032A7D9 call [edx+0x6C]
        c.ebx = Pop(c);  // 0032A7DC pop ebx
    }
    c.edi = Pop(c);  // 0032A7DD pop edi
    return Ret(c);  // 0032A7DE ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0032A770) { decomp::FE_SetupScreenDestroy(ctx); }
DECOMP_FUNC(0032A7B0) { decomp::FE_SetupSetLayer(ctx); }
