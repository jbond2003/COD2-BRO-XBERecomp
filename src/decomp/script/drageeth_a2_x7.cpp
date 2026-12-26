// script/drageeth: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// BroLvl_drageeth_WaitLoop_7A3C30 (007A3C30): calls ScriptString_Copy, BroLvl_drageeth_CopyEntArrayA, DynArray_Resize, Scr_Wait; the script interface's 0x922188, 0x922234, 0x922928, 0x92216C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_drageeth_WaitLoop_7A3C30(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007A3C30 push 0xFFFFFFFF
    Push(c, 0x36AD00u);  // 007A3C32 push 0x36AD00
    c.eax = R32(c.fs_base);  // 007A3C37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A3C3D push eax
    W32(c.fs_base, c.esp);  // 007A3C3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 007A3C45 sub esp, 0x10
    Push(c, c.esi);  // 007A3C48 push esi
    Push(c, c.edi);  // 007A3C49 push edi
    c.eax = 0xD786B4Cu;  // 007A3C4A mov eax, 0xD786B4C
    Push(c, c.eax);  // 007A3C4F push eax
    Push(c, c.ecx);  // 007A3C50 push ecx
    c.eax = c.esp + 0x34u;  // 007A3C51 lea eax, [esp+0x34]
    c.ecx = c.esp;  // 007A3C55 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A3C57 mov [esp+0x10], esp
    Push(c, c.eax);  // 007A3C5B push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 007A3C5C mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x007A3C69);  // 007A3C64 call 0x0011D5E0
    c.ecx = c.esp + 0x14u;  // 007A3C69 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007A3C6D push ecx
    CallAt(c, 0x00797DF0, 0x007A3C73);  // 007A3C6E call 0x00797DF0
    c.edi = R32(c.esp + 0x34u);  // 007A3C73 mov edi, [esp+0x34]
    Push(c, 0xA79D83C5u);  // 007A3C77 push 0xA79D83C5
    Push(c, c.edi);  // 007A3C7C push edi
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 007A3C7D mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x922188u), 0x007A3C88);  // 007A3C82 call [0x00922188]
    c.esp = c.esp + 0x14u;  // 007A3C88 add esp, 0x14
    goto loc_007A3C90;  // 007A3C8B jmp 0x007A3C90
loc_007A3C90:
    c.edx = R32(c.esp + 0x14u);  // 007A3C90 mov edx, [esp+0x14]
    Push(c, c.edx);  // 007A3C94 push edx
    Push(c, 0x0u);  // 007A3C95 push 0x00
    CallAt(c, R32(0x922234u), 0x007A3C9D);  // 007A3C97 call [0x00922234]
    c.esi = c.eax;  // 007A3C9D mov esi, eax
    c.eax = R32(c.esp + 0x1Cu);  // 007A3C9F mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 007A3CA3 add esp, 0x08
    if (c.esi >= c.eax) {  // 007A3CA8 jb 0x007A3CBB
        c.ecx = c.esi + 0x4u;  // 007A3CAA lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 007A3CAD push ecx
        c.edx = c.esi + 0x1u;  // 007A3CAE lea edx, [esi+0x01]
        Push(c, c.edx);  // 007A3CB1 push edx
        c.ecx = c.esp + 0x14u;  // 007A3CB2 lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x007A3CBB);  // 007A3CB6 call 0x00015A90
    }
    c.eax = R32(c.esp + 0xCu);  // 007A3CBB mov eax, [esp+0x0C]
    Push(c, 0x10u);  // 007A3CBF push 0x10
    c.esi = c.eax + c.esi * 4;  // 007A3CC1 lea esi, [eax+esi*4]
    CallAt(c, R32(0x922928u), 0x007A3CCA);  // 007A3CC4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A3CCA add esp, 0x04
    if (c.eax != 0) {  // 007A3CCF jz 0x007A3CE8
        W32(c.eax, 0x7F4A28u);  // 007A3CD1 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x7A37B0u);  // 007A3CD7 mov dword ptr [eax+0x04], 0x7A37B0
        W32(c.eax + 0x8u, c.edi);  // 007A3CDE mov [eax+0x08], edi
        c.ecx = R32(c.esi);  // 007A3CE1 mov ecx, [esi]
        W32(c.eax + 0xCu, c.ecx);  // 007A3CE3 mov [eax+0x0C], ecx
        goto loc_007A3CEA;  // 007A3CE6 jmp 0x007A3CEA
    }
    c.eax = 0u;  // 007A3CE8 xor eax, eax
loc_007A3CEA:
    Push(c, 0x0u);  // 007A3CEA push 0x00
    Push(c, c.eax);  // 007A3CEC push eax
    Push(c, c.edi);  // 007A3CED push edi
    Push(c, 0x0u);  // 007A3CEE push 0x00
    Push(c, 0x0u);  // 007A3CF0 push 0x00
    Push(c, 0x0u);  // 007A3CF2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A3CFA);  // 007A3CF4 call [0x0092216C]
    Push(c, 0x40C00000u);  // 007A3CFA push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x007A3D04);  // 007A3CFF call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 007A3D04 add esp, 0x1C
    goto loc_007A3C90;  // 007A3D07 jmp 0x007A3C90
}

// BroLvl_drageeth_RandomIntRange_DynArray_Resize (007A3C8D): calls the script interface's Scr_RandomIntRange, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait
void BroLvl_drageeth_RandomIntRange_DynArray_Resize(X86Context& c) {
    // 007A3C8D lea ecx, [ecx] (filler)
loc_007A3C90:
    c.edx = R32(c.esp + 0x14u);  // 007A3C90 mov edx, [esp+0x14]
    Push(c, c.edx);  // 007A3C94 push edx
    Push(c, 0x0u);  // 007A3C95 push 0x00
    CallAt(c, R32(0x922234u), 0x007A3C9D);  // 007A3C97 call [0x00922234]
    c.esi = c.eax;  // 007A3C9D mov esi, eax
    c.eax = R32(c.esp + 0x1Cu);  // 007A3C9F mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 007A3CA3 add esp, 0x08
    if (c.esi >= c.eax) {  // 007A3CA8 jb 0x007A3CBB
        c.ecx = c.esi + 0x4u;  // 007A3CAA lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 007A3CAD push ecx
        c.edx = c.esi + 0x1u;  // 007A3CAE lea edx, [esi+0x01]
        Push(c, c.edx);  // 007A3CB1 push edx
        c.ecx = c.esp + 0x14u;  // 007A3CB2 lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x007A3CBB);  // 007A3CB6 call 0x00015A90
    }
    c.eax = R32(c.esp + 0xCu);  // 007A3CBB mov eax, [esp+0x0C]
    Push(c, 0x10u);  // 007A3CBF push 0x10
    c.esi = c.eax + c.esi * 4;  // 007A3CC1 lea esi, [eax+esi*4]
    CallAt(c, R32(0x922928u), 0x007A3CCA);  // 007A3CC4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A3CCA add esp, 0x04
    if (c.eax != 0) {  // 007A3CCF jz 0x007A3CE8
        W32(c.eax, 0x7F4A28u);  // 007A3CD1 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x7A37B0u);  // 007A3CD7 mov dword ptr [eax+0x04], 0x7A37B0
        W32(c.eax + 0x8u, c.edi);  // 007A3CDE mov [eax+0x08], edi
        c.ecx = R32(c.esi);  // 007A3CE1 mov ecx, [esi]
        W32(c.eax + 0xCu, c.ecx);  // 007A3CE3 mov [eax+0x0C], ecx
        goto loc_007A3CEA;  // 007A3CE6 jmp 0x007A3CEA
    }
    c.eax = 0u;  // 007A3CE8 xor eax, eax
loc_007A3CEA:
    Push(c, 0x0u);  // 007A3CEA push 0x00
    Push(c, c.eax);  // 007A3CEC push eax
    Push(c, c.edi);  // 007A3CED push edi
    Push(c, 0x0u);  // 007A3CEE push 0x00
    Push(c, 0x0u);  // 007A3CF0 push 0x00
    Push(c, 0x0u);  // 007A3CF2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A3CFA);  // 007A3CF4 call [0x0092216C]
    Push(c, 0x40C00000u);  // 007A3CFA push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x007A3D04);  // 007A3CFF call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 007A3D04 add esp, 0x1C
    goto loc_007A3C90;  // 007A3D07 jmp 0x007A3C90
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(007A3C30) { decomp::exact::BroLvl_drageeth_WaitLoop_7A3C30(ctx); }
DECOMP_FUNC(007A3C8D) { decomp::exact::BroLvl_drageeth_RandomIntRange_DynArray_Resize(ctx); }
