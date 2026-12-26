// ui/fe_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// FE_ProfileLoadStart (003347B0): (stack the menu, ret 4) starts the reading of the profiles when their save exists and closes the dialog, or shows
// the dialog MEM_XBOX_LOAD_FAILED; whether it started at +0x3F of the menu
void FE_ProfileLoadStart(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 003347B0 push esi
    c.esi = R32(0x95F480u);  // 003347B1 mov esi, [0x0095F480]
    CallAt(c, 0x0030C300, 0x003347BC);  // 003347B7 call 0x0030C300
    if ((c.eax & 0xFF) != 0) {  // 003347BE jz 0x003347E0
        c.eax = c.esi;  // 003347C0 mov eax, esi
        W8(0x8D50DDu, uint8_t(0x0u));  // 003347C2 mov byte ptr [0x008D50DD], 0x00
        CallAt(c, 0x0031ACF0, 0x003347CE);  // 003347C9 call 0x0031ACF0
        c.esi = c.esi + 0x4u;  // 003347CE add esi, 0x04
        Push(c, c.esi);  // 003347D1 push esi
        CallAt(c, 0x000D0FD0, 0x003347D7);  // 003347D2 call 0x000D0FD0
        c.esp = c.esp + 0x4u;  // 003347D7 add esp, 0x04
        c.eax = 0u - c.eax;  // 003347DA neg eax
        SetLow8(c.eax, c.eax != 0 ? 0xFFu : 0u);  // 003347DC sbb al, al
        SetLow8(c.eax, (c.eax & 0xFF) + 1u);  // 003347DE inc al
    }
    c.ecx = R32(c.esp + 0x8u);  // 003347E0 mov ecx, [esp+0x08]
    W8(c.ecx + 0x3Fu, uint8_t((c.eax & 0xFF)));  // 003347E4 mov byte ptr [ecx+0x3F], al
    ua = (c.eax & 0xFF);
    c.eax = R32(0x95F900u);  // 003347E9 mov eax, [0x0095F900]
    if (ua != 0) {  // 003347EE jz 0x00334809
        CallAt(c, 0x0031F6E0, 0x003347F5);  // 003347F0 call 0x0031F6E0
        c.ecx = R32(0x95F8F8u);  // 003347F5 mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx);  // 003347FB mov edx, [ecx]
        c.esi = Pop(c);  // 003347FD pop esi
        W32(c.esp + 0x4u, 0x0u);  // 003347FE mov dword ptr [esp+0x04], 0x00
        return Jump(c, R32(c.edx + 0xCu));  // 00334806 jmp [edx+0x0C]
    }
    Push(c, c.edi);  // 00334809 push edi
    Push(c, 0x1u);  // 0033480A push 0x01
    Push(c, 0x82DFEBu);  // 0033480C push 0x82DFEB
    Push(c, 0x0u);  // 00334811 push 0x00
    Push(c, 0x0u);  // 00334813 push 0x00
    Push(c, c.eax);  // 00334815 push eax
    c.eax = 0x82AF94u;  // 00334816 mov eax, 0x82AF94
    CallAt(c, 0x003319E0, 0x00334820);  // 0033481B call 0x003319E0
    c.eax = R32(0x95F900u);  // 00334820 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00334825 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00334828 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 0033482C mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0033482F setnz cl
    Push(c, 0x82B0B0u);  // 00334832 push 0x82B0B0
    c.esi = R32(c.edx + c.ecx * 4);  // 00334837 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 0033483A mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 0033483D mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00334840 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00334843 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00334848);  // 00334845 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00334848 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x30D000u);  // 0033484B mov dword ptr [esi+eax*4+0x38], 0x30D000
    c.ecx = R32(c.esi + 0x34u);  // 00334853 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00334856 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00334859 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 0033485C mov eax, [ecx]
    Push(c, 0x0u);  // 0033485E push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00334863);  // 00334860 call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00334863 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00334866 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 0033486B mov edx, [eax+0x0C]
    c.ecx = 0u;  // 0033486E xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00334872 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00334875 setnz cl
    SetLow8(c.eax, 0x1u);  // 00334878 mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 0033487A mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00334882);  // 0033487D call 0x0031F4B0
    c.edi = Pop(c);  // 00334882 pop edi
    c.esi = Pop(c);  // 00334883 pop esi
    return Ret(c, 0x4);  // 00334884 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(003347B0) { decomp::exact::FE_ProfileLoadStart(ctx); }
