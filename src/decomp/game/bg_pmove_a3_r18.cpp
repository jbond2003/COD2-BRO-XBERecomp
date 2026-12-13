// game / bg_pmove, agent 3 round 18: small functions (0x2B5820, 0x2B5870, 0x2B58C0).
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

// BG_FindWeaponName (002B5820): (edi the name) the weapon whose name matches (0x441C0) in the table at 0x928368
void BG_FindWeaponName(X86Context& c) {
    c.eax = R32(0x929B14u);  // 002B5820 mov eax, [0x00929B14]
    Push(c, c.esi);  // 002B5825 push esi
    c.esi = 0u;  // 002B5826 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_002B585C;  // 002B582A jle 0x002B585C
    c.esp = c.esp;  // 002B582C lea esp, [esp]
loc_002B5830:
    c.eax = R32(c.esi * 4 + 0x928368u);  // 002B5830 mov eax, [esi*4+0x928368]
    if (c.eax == 0) goto loc_002B5852;  // 002B5839 jz 0x002B5852
    if (c.edi == 0) goto loc_002B5852;  // 002B583D jz 0x002B5852
    Push(c, 0x1869Fu);  // 002B583F push 0x1869F
    Push(c, c.edi);  // 002B5844 push edi
    Push(c, c.eax);  // 002B5845 push eax
    CallAt(c, 0x000441C0, 0x002B584B);  // 002B5846 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002B584B add esp, 0x0C
    if (c.eax == 0) goto loc_002B5860;  // 002B5850 jz 0x002B5860
loc_002B5852:
    c.eax = R32(0x929B14u);  // 002B5852 mov eax, [0x00929B14]
    c.esi = c.esi + 1u;  // 002B5857 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_002B5830;  // 002B585A jl 0x002B5830
loc_002B585C:
    c.eax = 0u;  // 002B585C xor eax, eax
    c.esi = Pop(c);  // 002B585E pop esi
    return Ret(c);  // 002B585F ret
loc_002B5860:
    c.eax = c.esi;  // 002B5860 mov eax, esi
    c.esi = Pop(c);  // 002B5862 pop esi
    return Ret(c);  // 002B5863 ret
}

// BG_FindItemName (002B5870): (edi the name) the item whose name matches in the table at 0x935128
void BG_FindItemName(X86Context& c) {
    c.eax = R32(0x92F5ECu);  // 002B5870 mov eax, [0x0092F5EC]
    Push(c, c.esi);  // 002B5875 push esi
    c.esi = 0u;  // 002B5876 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_002B58AC;  // 002B587A jle 0x002B58AC
    c.esp = c.esp;  // 002B587C lea esp, [esp]
loc_002B5880:
    c.eax = R32(c.esi * 4 + 0x935128u);  // 002B5880 mov eax, [esi*4+0x935128]
    if (c.eax == 0) goto loc_002B58A2;  // 002B5889 jz 0x002B58A2
    if (c.edi == 0) goto loc_002B58A2;  // 002B588D jz 0x002B58A2
    Push(c, 0x1869Fu);  // 002B588F push 0x1869F
    Push(c, c.edi);  // 002B5894 push edi
    Push(c, c.eax);  // 002B5895 push eax
    CallAt(c, 0x000441C0, 0x002B589B);  // 002B5896 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002B589B add esp, 0x0C
    if (c.eax == 0) goto loc_002B58B0;  // 002B58A0 jz 0x002B58B0
loc_002B58A2:
    c.eax = R32(0x92F5ECu);  // 002B58A2 mov eax, [0x0092F5EC]
    c.esi = c.esi + 1u;  // 002B58A7 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_002B5880;  // 002B58AA jl 0x002B5880
loc_002B58AC:
    c.eax = 0u;  // 002B58AC xor eax, eax
    c.esi = Pop(c);  // 002B58AE pop esi
    return Ret(c);  // 002B58AF ret
loc_002B58B0:
    c.eax = c.esi;  // 002B58B0 mov eax, esi
    c.esi = Pop(c);  // 002B58B2 pop esi
    return Ret(c);  // 002B58B3 ret
}

// BG_FreeClientInfo (002B58C0): the client info blocks of 0x95F4D8 freed and cleared
void BG_FreeClientInfo(X86Context& c) {
    c.ecx = R32(0x95F4D8u);  // 002B58C0 mov ecx, [0x0095F4D8]
    Push(c, c.esi);  // 002B58C6 push esi
    c.esi = 0u;  // 002B58C7 xor esi, esi
    c.esp = c.esp;  // 002B58C9 lea esp, [esp]
loc_002B58D0:
    c.eax = R32(c.esi + c.ecx * 1);  // 002B58D0 mov eax, [esi+ecx*1]
    if (c.eax != 0) {  // 002B58D5 jz 0x002B58ED
        Push(c, c.eax);  // 002B58D7 push eax
        CallAt(c, 0x000428D0, 0x002B58DD);  // 002B58D8 call 0x000428D0
        c.ecx = R32(0x95F4D8u);  // 002B58DD mov ecx, [0x0095F4D8]
        c.esp = c.esp + 0x4u;  // 002B58E3 add esp, 0x04
        W32(c.esi + c.ecx * 1, 0x0u);  // 002B58E6 mov dword ptr [esi+ecx*1], 0x00
    }
    c.esi = c.esi + 0x4u;  // 002B58ED add esi, 0x04
    if (int32_t(c.esi) < int32_t(0x170u)) goto loc_002B58D0;  // 002B58F6 jl 0x002B58D0
    c.esi = Pop(c);  // 002B58F8 pop esi
    return Ret(c);  // 002B58F9 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002B5820) { decomp::BG_FindWeaponName(ctx); }
DECOMP_FUNC(002B5870) { decomp::BG_FindItemName(ctx); }
DECOMP_FUNC(002B58C0) { decomp::BG_FreeClientInfo(ctx); }
