// script/g_scr_runtime: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Scr_NotifyLoop100ms (0011FDF0): (self, notify, end): ends on the end string, then notifies the string on self every 0.1 seconds (Scr_QueueNotify, Scr_Wait)
void Scr_NotifyLoop100ms(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011FDF0 push 0xFFFFFFFF
    Push(c, 0x36B12Au);  // 0011FDF2 push 0x36B12A
    c.eax = R32(c.fs_base);  // 0011FDF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011FDFD push eax
    W32(c.fs_base, c.esp);  // 0011FDFE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011FE05 push ecx
    Push(c, c.esi);  // 0011FE06 push esi
    c.ecx = R32(c.esp + 0x38u);  // 0011FE07 mov ecx, [esp+0x38]
    ua = c.ecx;
    W32(c.esp + 0x10u, 0x2u);  // 0011FE0D mov dword ptr [esp+0x10], 0x02
    if (ua == 0) goto loc_0011FE3A;  // 0011FE15 jz 0x0011FE3A
    c.eax = R32(0x922EE0u);  // 0011FE17 mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 0011FE1E jz 0x0011FE25
        c.eax = c.eax + 0x4u;  // 0011FE20 add eax, 0x04
        goto loc_0011FE27;  // 0011FE23 jmp 0x0011FE27
    }
    c.eax = 0u;  // 0011FE25 xor eax, eax
loc_0011FE27:
    c.eax = R32(c.eax);  // 0011FE27 mov eax, [eax]
    c.ecx = c.ecx + 0x6u;  // 0011FE29 add ecx, 0x06
    Push(c, c.ecx);  // 0011FE2C push ecx
    Push(c, c.ecx);  // 0011FE2D push ecx
    c.ecx = c.esp;  // 0011FE2E mov ecx, esp
    W32(c.ecx, c.eax);  // 0011FE30 mov [ecx], eax
    CallAt(c, 0x0011D930, 0x0011FE37);  // 0011FE32 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0011FE37 add esp, 0x08
loc_0011FE3A:
    c.eax = R32(c.esp + 0x34u);  // 0011FE3A mov eax, [esp+0x34]
    if (c.eax == 0) goto loc_0011FEA0;  // 0011FE40 jz 0x0011FEA0
    c.eax = R32(0x922EE0u);  // 0011FE42 mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 0011FE49 jz 0x0011FE50
        c.esi = c.eax + 0x4u;  // 0011FE4B lea esi, [eax+0x04]
        goto loc_0011FE52;  // 0011FE4E jmp 0x0011FE52
    }
    c.esi = 0u;  // 0011FE50 xor esi, esi
loc_0011FE52:
    c.eax = c.esp + 0x34u;  // 0011FE52 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0011FE56 push eax
    c.ecx = c.esp + 0x8u;  // 0011FE57 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0011FE5B push ecx
    CallAt(c, 0x0011D8B0, 0x0011FE61);  // 0011FE5C call 0x0011D8B0
    c.eax = R32(c.eax);  // 0011FE61 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0011FE63 mov ecx, [esi]
    Push(c, c.eax);  // 0011FE65 push eax
    Push(c, c.ecx);  // 0011FE66 push ecx
    CallAt(c, R32(0x9221A4u), 0x0011FE6D);  // 0011FE67 call [0x009221A4]
    c.eax = R32(0x922EE0u);  // 0011FE6D mov eax, [0x00922EE0]
    c.esp = c.esp + 0x10u;  // 0011FE72 add esp, 0x10
    if (c.eax != 0) {  // 0011FE77 jz 0x0011FE7E
        c.eax = c.eax + 0x4u;  // 0011FE79 add eax, 0x04
        goto loc_0011FE80;  // 0011FE7C jmp 0x0011FE80
    }
    c.eax = 0u;  // 0011FE7E xor eax, eax
loc_0011FE80:
    c.ecx = R32(c.esp + 0x34u);  // 0011FE80 mov ecx, [esp+0x34]
    ua = c.ecx;
    c.eax = R32(c.eax);  // 0011FE86 mov eax, [eax]
    if (ua != 0) {  // 0011FE88 jz 0x0011FE8F
        c.ecx = c.ecx + 0x6u;  // 0011FE8A add ecx, 0x06
        goto loc_0011FE91;  // 0011FE8D jmp 0x0011FE91
    }
    c.ecx = 0u;  // 0011FE8F xor ecx, ecx
loc_0011FE91:
    Push(c, c.ecx);  // 0011FE91 push ecx
    Push(c, c.ecx);  // 0011FE92 push ecx
    c.ecx = c.esp;  // 0011FE93 mov ecx, esp
    W32(c.ecx, c.eax);  // 0011FE95 mov [ecx], eax
    CallAt(c, 0x0011D930, 0x0011FE9C);  // 0011FE97 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0011FE9C add esp, 0x08
loc_0011FEA0:
    Push(c, 0x3DCCCCCDu);  // 0011FEA0 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0011FEAA);  // 0011FEA5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0011FEAA add esp, 0x04
    goto loc_0011FEA0;  // 0011FEAD jmp 0x0011FEA0
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0011FDF0) { decomp::exact::Scr_NotifyLoop100ms(ctx); }
