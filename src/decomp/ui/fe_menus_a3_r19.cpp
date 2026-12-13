// ui / fe_menus, agent 3 round 19: small functions (0x30CFF0, 0x30D000, 0x30DF80, 0x30DFA0, 0x313DD0).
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

// FE_MenuSend0 (0030CFF0): the menu manager (0x95F8F8) method 0xC called with 0; returns 1
void FE_MenuSend0(X86Context& c) {
    c.ecx = R32(0x95F8F8u);  // 0030CFF0 mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx);  // 0030CFF6 mov eax, [ecx]
    Push(c, 0x0u);  // 0030CFF8 push 0x00
    CallAt(c, R32(c.eax + 0xCu), 0x0030CFFD);  // 0030CFFA call [eax+0x0C]
    SetLow8(c.eax, 0x1u);  // 0030CFFD mov al, 0x01
    return Ret(c);  // 0030CFFF ret
}

// FE_MenuSend0b (0030D000): the second copy: the menu manager (0x95F8F8) method 0xC called with 0; returns 1
void FE_MenuSend0b(X86Context& c) {
    c.ecx = R32(0x95F8F8u);  // 0030D000 mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx);  // 0030D006 mov eax, [ecx]
    Push(c, 0x0u);  // 0030D008 push 0x00
    CallAt(c, R32(c.eax + 0xCu), 0x0030D00D);  // 0030D00A call [eax+0x0C]
    SetLow8(c.eax, 0x1u);  // 0030D00D mov al, 0x01
    return Ret(c);  // 0030D00F ret
}

// FE_MenuSend3 (0030DF80): the menu manager (0x95F8F8) method 0xC called with 3; returns 1
void FE_MenuSend3(X86Context& c) {
    c.ecx = R32(0x95F8F8u);  // 0030DF80 mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx);  // 0030DF86 mov eax, [ecx]
    Push(c, 0x3u);  // 0030DF88 push 0x03
    CallAt(c, R32(c.eax + 0xCu), 0x0030DF8D);  // 0030DF8A call [eax+0x0C]
    SetLow8(c.eax, 0x1u);  // 0030DF8D mov al, 0x01
    return Ret(c);  // 0030DF8F ret
}

// FE_CopyItemValue (0030DFA0): (esi the screen) a value read from its +4 item (method 0x84) and given to the +0x3C item
// (method 0x90)
void FE_CopyItemValue(X86Context& c) {
    Push(c, c.ecx);  // 0030DFA0 push ecx
    c.eax = R32(c.esi + 0x4u);  // 0030DFA1 mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 0030DFA4 mov ecx, [eax]
    c.edx = R32(c.ecx);  // 0030DFA6 mov edx, [ecx]
    c.eax = c.esp;  // 0030DFA8 lea eax, [esp]
    Push(c, c.eax);  // 0030DFAB push eax
    CallAt(c, R32(c.edx + 0x84u), 0x0030DFB2);  // 0030DFAC call [edx+0x84]
    c.ecx = R32(c.esi + 0x3Cu);  // 0030DFB2 mov ecx, [esi+0x3C]
    c.eax = R32(c.eax);  // 0030DFB5 mov eax, [eax]
    c.edx = R32(c.ecx);  // 0030DFB7 mov edx, [ecx]
    Push(c, c.eax);  // 0030DFB9 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0030DFC0);  // 0030DFBA call [edx+0x90]
    c.ecx = Pop(c);  // 0030DFC0 pop ecx
    return Ret(c);  // 0030DFC1 ret
}

// UI_SetChildFlag45 (00313DD0): (eax the object, cl the value) the +0x1C child's +0x45 byte set when it exists
void UI_SetChildFlag45(X86Context& c) {
    c.eax = R32(c.eax + 0x1Cu);  // 00313DD0 mov eax, [eax+0x1C]
    if (c.eax != 0) {  // 00313DD5 jz 0x00313DDA
        W8(c.eax + 0x45u, uint8_t((c.ecx & 0xFF)));  // 00313DD7 mov byte ptr [eax+0x45], cl
    }
    return Ret(c);  // 00313DDA ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030CFF0) { decomp::FE_MenuSend0(ctx); }
DECOMP_FUNC(0030D000) { decomp::FE_MenuSend0b(ctx); }
DECOMP_FUNC(0030DF80) { decomp::FE_MenuSend3(ctx); }
DECOMP_FUNC(0030DFA0) { decomp::FE_CopyItemValue(ctx); }
DECOMP_FUNC(00313DD0) { decomp::UI_SetChildFlag45(ctx); }
