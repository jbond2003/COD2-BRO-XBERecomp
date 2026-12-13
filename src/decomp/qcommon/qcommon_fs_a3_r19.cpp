// qcommon / qcommon_fs, agent 3 round 19: small functions (0x312390, 0x3123E0, 0x312530, 0x312560, 0x3125B0).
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

// FS_ComputeSaveKey (00312390): a key built from 0xD1E10(0x400) and two 0xD1EC0 values
void FS_ComputeSaveKey(X86Context& c) {
    Push(c, c.esi);  // 00312390 push esi
    Push(c, 0x400u);  // 00312391 push 0x400
    CallAt(c, 0x000D1E10, 0x0031239B);  // 00312396 call 0x000D1E10
    c.esi = c.eax;  // 0031239B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0031239D add esp, 0x04
    c.esi = c.esi << 2u;  // 003123A0 shl esi, 0x02
    CallAt(c, 0x000D1EC0, 0x003123A8);  // 003123A3 call 0x000D1EC0
    c.esi = c.esi + c.eax * 2;  // 003123A8 lea esi, [esi+eax*2]
    CallAt(c, 0x000D1EC0, 0x003123B0);  // 003123AB call 0x000D1EC0
    c.ecx = c.eax;  // 003123B0 mov ecx, eax
    c.eax = c.esi + c.ecx * 4;  // 003123B2 lea eax, [esi+ecx*4]
    c.eax = c.eax + c.ecx;  // 003123B5 add eax, ecx
    c.esi = Pop(c);  // 003123B7 pop esi
    return Ret(c);  // 003123B8 ret
}

// FS_EnsureSaveBuffer (003123E0): (esi the save) +0x11BC allocated from +0x11DC when it is null
void FS_EnsureSaveBuffer(X86Context& c) {
    c.eax = R32(c.esi + 0x11BCu);  // 003123E0 mov eax, [esi+0x11BC]
    if (c.eax == 0) {  // 003123E8 jnz 0x003123FF
        c.eax = R32(c.esi + 0x11DCu);  // 003123EA mov eax, [esi+0x11DC]
        Push(c, c.eax);  // 003123F0 push eax
        CallAt(c, 0x00042C30, 0x003123F6);  // 003123F1 call 0x00042C30
        c.esp = c.esp + 0x4u;  // 003123F6 add esp, 0x04
        W32(c.esi + 0x11BCu, c.eax);  // 003123F9 mov [esi+0x11BC], eax
    }
    return Ret(c);  // 003123FF ret
}

// FE_HandleScroll (00312530): (ecx the item) method 0x5C or 0x58 called by the +0x2A and +0x32 input bytes
void FE_HandleScroll(X86Context& c) {
    c.eax = 0u;  // 00312530 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x2Au)));  // 00312532 mov al, byte ptr [ecx+0x2A]
    c.eax = c.eax >> 7u;  // 00312535 shr eax, 0x07
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_00312556;  // 0031253A jz 0x00312556
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x32u)));  // 0031253C mov al, byte ptr [ecx+0x32]
    if ((c.eax & 0xFF) == 0x20u) {  // 00312541 jnz 0x0031254B
        c.edx = R32(c.ecx);  // 00312543 mov edx, [ecx]
        Push(c, 0x0u);  // 00312545 push 0x00
        CallAt(c, R32(c.edx + 0x5Cu), 0x0031254A);  // 00312547 call [edx+0x5C]
        return Ret(c);  // 0031254A ret
    }
    if ((c.eax & 0xFF) != 0x10u) goto loc_00312556;  // 0031254D jnz 0x00312556
    c.eax = R32(c.ecx);  // 0031254F mov eax, [ecx]
    Push(c, 0x0u);  // 00312551 push 0x00
    CallAt(c, R32(c.eax + 0x58u), 0x00312556);  // 00312553 call [eax+0x58]
loc_00312556:
    return Ret(c);  // 00312556 ret
}

// FE_PopWhenNoProfile (00312560): (ret 4) the owner sent 6 when the 0x95F900 count is under the limit
void FE_PopWhenNoProfile(X86Context& c) {
    c.eax = R32(0x95F900u);  // 00312560 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00312565 mov edx, [eax+0x0C]
    if (int32_t(c.edx) < 0) {  // 0031256A jnl 0x0031257C
        c.ecx = R32(c.ecx + 0x8u);  // 0031256C mov ecx, [ecx+0x08]
        c.edx = R32(c.ecx);  // 0031256F mov edx, [ecx]
        W32(c.esp + 0x4u, 0x6u);  // 00312571 mov dword ptr [esp+0x04], 0x06
        return Jump(c, R32(c.edx + 0xCu));  // 00312579 jmp [edx+0x0C]
    }
    return Ret(c, 0x4);  // 0031257C ret 0x04
}

// FE_ShowSaveMessage (003125B0): 0x95EE08 set and 0x2B1EB0 called with 0x82C894; returns 1
void FE_ShowSaveMessage(X86Context& c) {
    c.eax = 0x82C894u;  // 003125B0 mov eax, 0x82C894
    W8(0x95EE08u, uint8_t(0x1u));  // 003125B5 mov byte ptr [0x0095EE08], 0x01
    CallAt(c, 0x002B1EB0, 0x003125C1);  // 003125BC call 0x002B1EB0
    SetLow8(c.eax, 0x1u);  // 003125C1 mov al, 0x01
    return Ret(c);  // 003125C3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00312390) { decomp::FS_ComputeSaveKey(ctx); }
DECOMP_FUNC(003123E0) { decomp::FS_EnsureSaveBuffer(ctx); }
DECOMP_FUNC(00312530) { decomp::FE_HandleScroll(ctx); }
DECOMP_FUNC(00312560) { decomp::FE_PopWhenNoProfile(ctx); }
DECOMP_FUNC(003125B0) { decomp::FE_ShowSaveMessage(ctx); }
