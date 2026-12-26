// script/tunisia: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_tunisia_PlaySound_RandomFloatRange_mf_88_dust_kick (004DC625): calls the script interface's GScr_PlaySound ("mf_88_dust_kick"), 0x4DC3F0, the script interface's Scr_RandomFloatRange, Scr_Wait, the script interface's Scr_RandomInt ("flak_burst"), DynArray_Resize, the script interface's GScr_PlaySound, the script interface's Scr_RandomFloatRange, Scr_Wait; sets to 1 the byte +0x3C of an object it holds (the level object for a notify)
void BroLvl_tunisia_PlaySound_RandomFloatRange_mf_88_dust_kick(X86Context& c) {
    // 004DC625 lea esp, [esp] (filler)
    // 004DC62C lea esp, [esp] (filler)
loc_004DC630:
    Push(c, 0x7FF3E8u);  // 004DC630 push 0x7FF3E8
    c.ecx = c.esp + 0x14u;  // 004DC635 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004DC63E);  // 004DC639 call 0x0011EB50
    Push(c, 0x0u);  // 004DC63E push 0x00
    Push(c, 0x0u);  // 004DC640 push 0x00
    Push(c, 0x0u);  // 004DC642 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004DC644 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004DC648 push ecx
    Push(c, c.edi);  // 004DC649 push edi
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 004DC64A mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221DCu), 0x004DC655);  // 004DC64F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004DC655 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004DC658 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 004DC65C mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x004DC666);  // 004DC661 call 0x0011D640
    Push(c, c.ecx);  // 004DC666 push ecx
    c.eax = c.esp;  // 004DC667 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004DC669 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004DC66D push ecx
    W32(c.eax, c.edi);  // 004DC66E mov [eax], edi
    c.eax = c.esp;  // 004DC670 mov eax, esp
    c.edx = c.esp + 0x38u;  // 004DC672 lea edx, [esp+0x38]
    W32(c.esp + 0x24u, c.esp);  // 004DC676 mov [esp+0x24], esp
    Push(c, c.edx);  // 004DC67A push edx
    W32(c.eax, c.edi);  // 004DC67B mov [eax], edi
    CallAt(c, 0x004DC3F0, 0x004DC682);  // 004DC67D call 0x004DC3F0
    c.esp = c.esp + 0xCu;  // 004DC682 add esp, 0x0C
    c.ebp = 0x3u;  // 004DC685 mov ebp, 0x03
    // 004DC68A lea ebx, [ebx] (filler)
loc_004DC690:
    Push(c, 0x3E99999Au);  // 004DC690 push 0x3E99999A
    Push(c, 0x3DCCCCCDu);  // 004DC695 push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x004DC6A0);  // 004DC69A call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 004DC6A0 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 004DC6A4 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x004DC6AC);  // 004DC6A7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004DC6AC add esp, 0x04
    Push(c, 0x7F5DC0u);  // 004DC6AF push 0x7F5DC0
    c.ecx = c.esp + 0x18u;  // 004DC6B4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004DC6BD);  // 004DC6B8 call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 004DC6BD mov eax, [esp+0x18]
    Push(c, c.eax);  // 004DC6C1 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 004DC6C2 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x92222Cu), 0x004DC6CD);  // 004DC6C7 call [0x0092222C]
    c.esi = c.eax;  // 004DC6CD mov esi, eax
    c.eax = R32(c.esp + 0x40u);  // 004DC6CF mov eax, [esp+0x40]
    c.esp = c.esp + 0x4u;  // 004DC6D3 add esp, 0x04
    if (c.esi >= c.eax) {  // 004DC6D8 jb 0x004DC6EF
        c.ecx = c.esi + 0x4u;  // 004DC6DA lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004DC6DD push ecx
        c.edx = c.esi + 0x1u;  // 004DC6DE lea edx, [esi+0x01]
        Push(c, c.edx);  // 004DC6E1 push edx
        c.ecx = c.esp + 0x3Cu;  // 004DC6E2 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x004DC6EB);  // 004DC6E6 call 0x00015A90
        c.ebx = R32(c.esp + 0x34u);  // 004DC6EB mov ebx, [esp+0x34]
    }
    Push(c, 0x0u);  // 004DC6EF push 0x00
    Push(c, 0x0u);  // 004DC6F1 push 0x00
    c.eax = c.ebx + c.esi * 4;  // 004DC6F3 lea eax, [ebx+esi*4]
    c.eax = R32(c.eax);  // 004DC6F6 mov eax, [eax]
    Push(c, 0x0u);  // 004DC6F8 push 0x00
    c.ecx = c.esp + 0x20u;  // 004DC6FA lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004DC6FE push ecx
    Push(c, c.eax);  // 004DC6FF push eax
    CallAt(c, R32(0x9221DCu), 0x004DC706);  // 004DC700 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004DC706 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004DC709 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 004DC70D mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x004DC717);  // 004DC712 call 0x0011D640
    c.ebp = c.ebp - 1u;  // 004DC717 dec ebp
    if (c.ebp != 0) goto loc_004DC690;  // 004DC718 jnz 0x004DC690
    Push(c, 0x40400000u);  // 004DC71E push 0x40400000
    Push(c, 0x3F800000u);  // 004DC723 push 0x3F800000
    CallAt(c, R32(0x922238u), 0x004DC72E);  // 004DC728 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 004DC72E fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 004DC732 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x004DC73A);  // 004DC735 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004DC73A add esp, 0x04
    goto loc_004DC630;  // 004DC73D jmp 0x004DC630
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(004DC625) { decomp::exact::BroLvl_tunisia_PlaySound_RandomFloatRange_mf_88_dust_kick(ctx); }
