// qcommon / common, agent 3 round 19: small functions (0x2CFBA0).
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

// Com_ErrorToFrontEnd (002CFBA0): two 0x29C030 prints, the 0x95F678 flags cleared, 0x2CDBC0 and 0x2FC2A0 run and the
// front end sent message 6
void Com_ErrorToFrontEnd(X86Context& c) {
    Push(c, c.edi);  // 002CFBA0 push edi
    Push(c, 0x1u);  // 002CFBA1 push 0x01
    Push(c, 0x82E098u);  // 002CFBA3 push 0x82E098
    Push(c, 0x8353B8u);  // 002CFBA8 push 0x8353B8
    CallAt(c, 0x0029C030, 0x002CFBB2);  // 002CFBAD call 0x0029C030
    Push(c, 0x1u);  // 002CFBB2 push 0x01
    Push(c, 0x82E098u);  // 002CFBB4 push 0x82E098
    Push(c, 0x82CA00u);  // 002CFBB9 push 0x82CA00
    CallAt(c, 0x0029C030, 0x002CFBC3);  // 002CFBBE call 0x0029C030
    c.edi = R32(0x95F4E0u);  // 002CFBC3 mov edi, [0x0095F4E0]
    SetLow8(c.eax, 0u);  // 002CFBC9 xor al, al
    c.esp = c.esp + 0x18u;  // 002CFBCB add esp, 0x18
    W8(0x95F678u, uint8_t((c.eax & 0xFF)));  // 002CFBCE mov byte ptr [0x0095F678], al
    W8(0x95F679u, uint8_t((c.eax & 0xFF)));  // 002CFBD3 mov byte ptr [0x0095F679], al
    W8(c.edi, uint8_t((c.eax & 0xFF)));  // 002CFBD8 mov byte ptr [edi], al
    CallAt(c, 0x002CDBC0, 0x002CFBDF);  // 002CFBDA call 0x002CDBC0
    Push(c, 0x8DD1D8u);  // 002CFBDF push 0x8DD1D8
    CallAt(c, 0x002FC2A0, 0x002CFBE9);  // 002CFBE4 call 0x002FC2A0
    c.eax = R32(0x95F8FCu);  // 002CFBE9 mov eax, [0x0095F8FC]
    W8(0x95F919u, uint8_t(0x1u));  // 002CFBEE mov byte ptr [0x0095F919], 0x01
    c.ecx = R32(c.eax + 0x4u);  // 002CFBF5 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x18u);  // 002CFBF8 mov edx, [ecx+0x18]
    W32(c.edx + 0x58u, 0x2u);  // 002CFBFB mov dword ptr [edx+0x58], 0x02
    c.ecx = R32(0x95F8FCu);  // 002CFC02 mov ecx, [0x0095F8FC]
    c.eax = R32(c.ecx);  // 002CFC08 mov eax, [ecx]
    Push(c, 0x6u);  // 002CFC0A push 0x06
    W8(0x95F508u, uint8_t(0x1u));  // 002CFC0C mov byte ptr [0x0095F508], 0x01
    CallAt(c, R32(c.eax + 0xCu), 0x002CFC16);  // 002CFC13 call [eax+0x0C]
    c.edi = Pop(c);  // 002CFC16 pop edi
    return Ret(c);  // 002CFC17 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002CFBA0) { decomp::Com_ErrorToFrontEnd(ctx); }
