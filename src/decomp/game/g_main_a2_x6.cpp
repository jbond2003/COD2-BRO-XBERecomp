// game/g_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// G_FindAnimTreeByName (002F5790)
// the anim tree record (12 bytes, its name first) whose name is name (case ignored), in the table at 0x0095f524 -> +4
// ({count, records}; record 0 skipped); 0 when none is or name is 0
void G_FindAnimTreeByName(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002F5790 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 002F5791 mov ebp, [esp+0x08]
    if (c.ebp == 0) {  // 002F5797 jnz 0x002F579D
        c.eax = 0u;  // 002F5799 xor eax, eax
        c.ebp = Pop(c);  // 002F579B pop ebp
        return Ret(c);  // 002F579C ret
    }
    c.eax = R32(0x95F524u);  // 002F579D mov eax, [0x0095F524]
    Push(c, c.ebx);  // 002F57A2 push ebx
    c.ebx = R32(c.eax + 0x4u);  // 002F57A3 mov ebx, [eax+0x04]
    c.ecx = R32(c.ebx);  // 002F57A6 mov ecx, [ebx]
    Push(c, c.esi);  // 002F57A8 push esi
    c.esi = 0x1u;  // 002F57A9 mov esi, 0x01
    ua = c.ecx; ub = c.esi;
    Push(c, c.edi);  // 002F57B0 push edi
    if (ua <= ub) goto loc_002F57DC;  // 002F57B1 jbe 0x002F57DC
loc_002F57B3:
    ua = c.esi; ub = c.ecx;
    c.eax = c.esi;  // 002F57B5 mov eax, esi
    if (ua >= ub) {  // 002F57B7 jb 0x002F57BB
        c.eax = 0u;  // 002F57B9 xor eax, eax
    }
    c.edx = R32(c.ebx + 0x4u);  // 002F57BB mov edx, [ebx+0x04]
    c.ecx = c.eax + c.eax * 2;  // 002F57BE lea ecx, [eax+eax*2]
    c.eax = R32(c.edx + c.ecx * 4);  // 002F57C1 mov eax, [edx+ecx*4]
    c.edi = c.edx + c.ecx * 4;  // 002F57C4 lea edi, [edx+ecx*4]
    Push(c, c.ebp);  // 002F57C7 push ebp
    Push(c, c.eax);  // 002F57C8 push eax
    CallAt(c, 0x001F1443, 0x002F57CE);  // 002F57C9 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F57CE add esp, 0x08
    if (c.eax == 0) goto loc_002F57E3;  // 002F57D3 jz 0x002F57E3
    c.ecx = R32(c.ebx);  // 002F57D5 mov ecx, [ebx]
    c.esi = c.esi + 1u;  // 002F57D7 inc esi
    if (c.esi < c.ecx) goto loc_002F57B3;  // 002F57DA jb 0x002F57B3
loc_002F57DC:
    c.edi = Pop(c);  // 002F57DC pop edi
    c.esi = Pop(c);  // 002F57DD pop esi
    c.ebx = Pop(c);  // 002F57DE pop ebx
    c.eax = 0u;  // 002F57DF xor eax, eax
    c.ebp = Pop(c);  // 002F57E1 pop ebp
    return Ret(c);  // 002F57E2 ret
loc_002F57E3:
    c.eax = c.edi;  // 002F57E3 mov eax, edi
    c.edi = Pop(c);  // 002F57E5 pop edi
    c.esi = Pop(c);  // 002F57E6 pop esi
    c.ebx = Pop(c);  // 002F57E7 pop ebx
    c.ebp = Pop(c);  // 002F57E8 pop ebp
    return Ret(c);  // 002F57E9 ret
}

// G_EntityCallNotifyCallback (002F5D60)
// G_EntityCallNotifyCallback: the script's notify call (0x0095f49c +0x880) for an entity (its number +0x224) with
// the callback record's words (+0, +0, +8, +0xc), or with 0, 0 and the empty value 0x00922eb8 twice when there is
// no record; esi is passed first, as the game has it
void G_EntityCallNotifyCallback(X86Context& c) {
    uint32_t ua = 0;
    ua = c.eax;
    Push(c, c.edi);  // 002F5D62 push edi
    c.edi = c.ecx;  // 002F5D63 mov edi, ecx
    if (ua != 0) {  // 002F5D65 jz 0x002F5D99
        c.ecx = R32(c.eax + 0xCu);  // 002F5D67 mov ecx, [eax+0x0C]
        c.edx = R32(c.eax + 0x8u);  // 002F5D6A mov edx, [eax+0x08]
        Push(c, c.ecx);  // 002F5D6D push ecx
        c.ecx = R32(c.eax);  // 002F5D6E mov ecx, [eax]
        Push(c, c.edx);  // 002F5D70 push edx
        Push(c, c.ecx);  // 002F5D71 push ecx
        c.edx = c.esp;  // 002F5D72 mov edx, esp
        W32(c.edx, c.ecx);  // 002F5D74 mov [edx], ecx
        c.eax = R32(c.eax);  // 002F5D76 mov eax, [eax]
        Push(c, c.ecx);  // 002F5D78 push ecx
        c.ecx = c.esp;  // 002F5D79 mov ecx, esp
        W32(c.ecx, c.eax);  // 002F5D7B mov [ecx], eax
        c.eax = R32(c.edi + 0x224u);  // 002F5D7D mov eax, [edi+0x224]
        Push(c, c.ecx);  // 002F5D83 push ecx
        c.ecx = c.esp;  // 002F5D84 mov ecx, esp
        W32(c.ecx, c.eax);  // 002F5D86 mov [ecx], eax
        c.eax = R32(0x95F49Cu);  // 002F5D88 mov eax, [0x0095F49C]
        Push(c, c.esi);  // 002F5D8D push esi
        CallAt(c, R32(c.eax + 0x880u), 0x002F5D94);  // 002F5D8E call [eax+0x880]
        c.esp = c.esp + 0x18u;  // 002F5D94 add esp, 0x18
        c.edi = Pop(c);  // 002F5D97 pop edi
        return Ret(c);  // 002F5D98 ret
    }
    c.eax = R32(0x922EB8u);  // 002F5D99 mov eax, [0x00922EB8]
    Push(c, c.eax);  // 002F5D9E push eax
    Push(c, c.eax);  // 002F5D9F push eax
    Push(c, c.ecx);  // 002F5DA0 push ecx
    c.eax = c.esp;  // 002F5DA1 mov eax, esp
    W32(c.eax, 0x0u);  // 002F5DA3 mov dword ptr [eax], 0x00
    Push(c, c.ecx);  // 002F5DA9 push ecx
    c.eax = c.esp;  // 002F5DAA mov eax, esp
    W32(c.eax, 0x0u);  // 002F5DAC mov dword ptr [eax], 0x00
    c.edi = R32(c.edi + 0x224u);  // 002F5DB2 mov edi, [edi+0x224]
    Push(c, c.ecx);  // 002F5DB8 push ecx
    c.eax = c.esp;  // 002F5DB9 mov eax, esp
    W32(c.eax, c.edi);  // 002F5DBB mov [eax], edi
    c.ecx = R32(0x95F49Cu);  // 002F5DBD mov ecx, [0x0095F49C]
    Push(c, c.esi);  // 002F5DC3 push esi
    CallAt(c, R32(c.ecx + 0x880u), 0x002F5DCA);  // 002F5DC4 call [ecx+0x880]
    c.esp = c.esp + 0x18u;  // 002F5DCA add esp, 0x18
    c.edi = Pop(c);  // 002F5DCD pop edi
    return Ret(c);  // 002F5DCE ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002F5790) { decomp::exact::G_FindAnimTreeByName(ctx); }
DECOMP_FUNC(002F5D60) { decomp::exact::G_EntityCallNotifyCallback(ctx); }
