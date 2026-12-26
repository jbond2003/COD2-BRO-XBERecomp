// script/buchholz: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// BroLvl_liberator_WaitExactLoop_7649D0_BUCHHOLZ (007649D0): a piece of FUN_00566c80 (+0x480); calls Scr_WaitExact; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_liberator_WaitExactLoop_567100, 0x00567100, of LIBEATOR)
void BroLvl_liberator_WaitExactLoop_7649D0_BUCHHOLZ(X86Context& c) {
    Push(c, 0x42200000u);  // 007649D0 push 0x42200000
    CallAt(c, 0x0011E4F0, 0x007649DA);  // 007649D5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007649DA add esp, 0x04
    return Jump(c, 0x007629F0);  // 007649DD jmp 0x007629F0
}

// BroLvl_buchholz_WaitTillLoop_77A680 (0077A680): the texts _targets; calls ScrHandle_GetString2B50, ScriptString_ConcatText, BroLvl_buchholz_CopyEntArrayByName, ScriptString_Release, DynArray_Resize, Scr_WaitTill; the script interface's 0x922188, 0x922234, 0x922928, 0x92216C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_buchholz_WaitTillLoop_77A680(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0077A680 push 0xFFFFFFFF
    Push(c, 0x368C88u);  // 0077A682 push 0x368C88
    c.eax = R32(c.fs_base);  // 0077A687 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077A68D push eax
    W32(c.fs_base, c.esp);  // 0077A68E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0077A695 sub esp, 0x10
    Push(c, c.ebp);  // 0077A698 push ebp
    c.ebp = R32(c.esp + 0x24u);  // 0077A699 mov ebp, [esp+0x24]
    Push(c, c.esi);  // 0077A69D push esi
    Push(c, c.edi);  // 0077A69E push edi
    Push(c, 0x6730AE8u);  // 0077A69F push 0x6730AE8
    Push(c, c.ebp);  // 0077A6A4 push ebp
    CallAt(c, R32(0x922188u), 0x0077A6AB);  // 0077A6A5 call [0x00922188]
    Push(c, 0x8C08B122u);  // 0077A6AB push 0x8C08B122
    Push(c, c.ebp);  // 0077A6B0 push ebp
    CallAt(c, R32(0x922188u), 0x0077A6B7);  // 0077A6B1 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 0077A6B7 add esp, 0x10
    c.eax = c.esp + 0xCu;  // 0077A6BA lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0077A6BE push eax
    c.ecx = c.esp + 0x30u;  // 0077A6BF lea ecx, [esp+0x30]
    CallAt(c, 0x00119EF0, 0x0077A6C8);  // 0077A6C3 call 0x00119EF0
    Push(c, c.ecx);  // 0077A6C8 push ecx
    c.ecx = c.esp;  // 0077A6C9 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0077A6CB mov [esp+0x30], esp
    Push(c, 0x7F7A7Cu);  // 0077A6CF push 0x7F7A7C
    Push(c, c.eax);  // 0077A6D4 push eax
    Push(c, c.ecx);  // 0077A6D5 push ecx
    W32(c.esp + 0x34u, 0x0u);  // 0077A6D6 mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011EEC0, 0x0077A6E3);  // 0077A6DE call 0x0011EEC0
    c.edx = c.esp + 0x20u;  // 0077A6E3 lea edx, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 0077A6E7 add esp, 0x0C
    Push(c, c.edx);  // 0077A6EA push edx
    CallAt(c, 0x0076F8C0, 0x0077A6F0);  // 0077A6EB call 0x0076F8C0
    c.esp = c.esp + 0x8u;  // 0077A6F0 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0077A6F3 lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 0077A6F7 mov byte ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D640, 0x0077A701);  // 0077A6FC call 0x0011D640
loc_0077A701:
    c.eax = R32(c.esp + 0x18u);  // 0077A701 mov eax, [esp+0x18]
    c.eax = c.eax - 1u;  // 0077A705 dec eax
    Push(c, c.eax);  // 0077A706 push eax
    Push(c, 0x0u);  // 0077A707 push 0x00
    CallAt(c, R32(0x922234u), 0x0077A70F);  // 0077A709 call [0x00922234]
    c.esi = c.eax;  // 0077A70F mov esi, eax
    c.eax = R32(c.esp + 0x20u);  // 0077A711 mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0077A715 add esp, 0x08
    if (c.esi >= c.eax) {  // 0077A71A jb 0x0077A72D
        c.edx = c.esi + 0x4u;  // 0077A71C lea edx, [esi+0x04]
        Push(c, c.edx);  // 0077A71F push edx
        c.eax = c.esi + 0x1u;  // 0077A720 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0077A723 push eax
        c.ecx = c.esp + 0x18u;  // 0077A724 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x0077A72D);  // 0077A728 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x10u);  // 0077A72D mov ecx, [esp+0x10]
    c.edi = R32(0x922EB4u);  // 0077A731 mov edi, [0x00922EB4]
    c.eax = c.ecx + c.esi * 4;  // 0077A737 lea eax, [ecx+esi*4]
    c.esi = R32(c.eax);  // 0077A73A mov esi, [eax]
    Push(c, 0x18u);  // 0077A73C push 0x18
    CallAt(c, R32(0x922928u), 0x0077A744);  // 0077A73E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0077A744 add esp, 0x04
    if (c.eax != 0) {  // 0077A749 jz 0x0077A767
        W32(c.eax, 0x82059Cu);  // 0077A74B mov dword ptr [eax], 0x82059C
        W32(c.eax + 0x4u, 0x77A330u);  // 0077A751 mov dword ptr [eax+0x04], 0x77A330
        W32(c.eax + 0x8u, c.ebp);  // 0077A758 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.esi);  // 0077A75B mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.edi);  // 0077A75E mov [eax+0x10], edi
        W8(c.eax + 0x14u, uint8_t(0x0u));  // 0077A761 mov byte ptr [eax+0x14], 0x00
        goto loc_0077A769;  // 0077A765 jmp 0x0077A769
    }
    c.eax = 0u;  // 0077A767 xor eax, eax
loc_0077A769:
    Push(c, 0x0u);  // 0077A769 push 0x00
    Push(c, c.eax);  // 0077A76B push eax
    Push(c, c.ebp);  // 0077A76C push ebp
    Push(c, 0x0u);  // 0077A76D push 0x00
    Push(c, 0x0u);  // 0077A76F push 0x00
    Push(c, 0x0u);  // 0077A771 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0077A779);  // 0077A773 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0077A779 add esp, 0x18
    c.eax = 0x2F89DFA3u;  // 0077A77C mov eax, 0x2F89DFA3
    Push(c, c.eax);  // 0077A781 push eax
    Push(c, c.ecx);  // 0077A782 push ecx
    c.eax = c.esp;  // 0077A783 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0077A785 mov [esp+0x34], esp
    W32(c.eax, c.ebp);  // 0077A789 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x0077A790);  // 0077A78B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0077A790 add esp, 0x08
    goto loc_0077A701;  // 0077A793 jmp 0x0077A701
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(007649D0) { decomp::exact::BroLvl_liberator_WaitExactLoop_7649D0_BUCHHOLZ(ctx); }
DECOMP_FUNC(0077A680) { decomp::exact::BroLvl_buchholz_WaitTillLoop_77A680(ctx); }
