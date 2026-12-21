// script / OMAHEACH mission section, agent 2 round 47: omaheach level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_omaheach_Client_GetFlag20_ScrIface_Jump9E8_player_is_ads (006996F0): calls the script interface's Client_GetFlag20, ScrIface_Jump9E8, ScriptKeyTable_Find, Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_Set, ScrIface_Jump9E8 ("player_is_ads", "player_is_ads"), ScriptKeyTable_Set, Scr_HashName ("player_is_not_ads"), the script interface's Scr_QueueNotify, Scr_Wait (notify hashes 0x3E800000, 0x3A83126F); sets to 1 the byte +0x04 of an object it holds (the level object for a notify)
void BroLvl_omaheach_Client_GetFlag20_ScrIface_Jump9E8_player_is_ads(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 006996F0 sub esp, 0x10
    Push(c, c.esi);  // 006996F3 push esi
loc_006996F4:
    c.eax = R32(0x921F94u);  // 006996F4 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x7F8u);  // 006996F9 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 006996FF push eax
    CallAt(c, R32(0x922810u), 0x00699706);  // 00699700 call [0x00922810]
    c.esp = c.esp + 0x4u;  // 00699706 add esp, 0x04
    if (c.eax == 0) goto loc_006997AA;  // 0069970B jz 0x006997AA
    c.ecx = R32(0x921F94u);  // 00699711 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x4u);  // 00699717 mov edx, [ecx+0x04]
    Push(c, c.edx);  // 0069971A push edx
    CallAt(c, 0x0011DB20, 0x00699720);  // 0069971B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00699720 add esp, 0x04
    if (c.eax == 0) {  // 00699725 jnz 0x0069972C
        c.eax = 0x922E94u;  // 00699727 mov eax, 0x922E94
    }
    Push(c, 0x11452C7u);  // 0069972C push 0x11452C7
    c.ecx = c.eax;  // 00699731 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00699738);  // 00699733 call 0x0011DB70
    if (c.eax != 0) {  // 0069973A jz 0x00699740
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0069973C mov al, byte ptr [eax]
        goto loc_00699745;  // 0069973E jmp 0x00699745
    }
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00699740 mov al, byte ptr [0x00922ED0]
loc_00699745:
    if ((c.eax & 0xFF) == 0) {  // 00699747 jnz 0x00699756
        Push(c, 0x3E800000u);  // 00699749 push 0x3E800000
        CallAt(c, 0x0011E4F0, 0x00699753);  // 0069974E call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00699753 add esp, 0x04
    }
    c.eax = R32(0x921F94u);  // 00699756 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x4u);  // 0069975B mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 0069975E push ecx
    CallAt(c, 0x0011DB20, 0x00699764);  // 0069975F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00699764 add esp, 0x04
    if (c.eax == 0) {  // 00699769 jnz 0x00699770
        c.eax = 0x922E94u;  // 0069976B mov eax, 0x922E94
    }
    W8(c.esp + 0x4u, uint8_t(0x1u));  // 00699770 mov byte ptr [esp+0x04], 0x01
    c.edx = R32(c.esp + 0x4u);  // 00699775 mov edx, [esp+0x04]
    Push(c, c.edx);  // 00699779 push edx
    Push(c, 0x11452C7u);  // 0069977A push 0x11452C7
    c.ecx = c.eax;  // 0069977F mov ecx, eax
    CallAt(c, 0x0011EA10, 0x00699786);  // 00699781 call 0x0011EA10
    c.eax = R32(0x921F94u);  // 00699786 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 0069978D jz 0x0069979D
        c.esi = c.eax + 0x4u;  // 0069978F lea esi, [eax+0x04]
        Push(c, 0x80EFECu);  // 00699792 push 0x80EFEC
        c.eax = c.esp + 0x10u;  // 00699797 lea eax, [esp+0x10]
        goto loc_006997F3;  // 0069979B jmp 0x006997F3
    }
    c.esi = 0u;  // 0069979D xor esi, esi
    Push(c, 0x80EFECu);  // 0069979F push 0x80EFEC
    c.eax = c.esp + 0x10u;  // 006997A4 lea eax, [esp+0x10]
    goto loc_006997F3;  // 006997A8 jmp 0x006997F3
loc_006997AA:
    c.eax = R32(0x921F94u);  // 006997AA mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x4u);  // 006997AF mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 006997B2 push ecx
    CallAt(c, 0x0011DB20, 0x006997B8);  // 006997B3 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006997B8 add esp, 0x04
    if (c.eax == 0) {  // 006997BD jnz 0x006997C4
        c.eax = 0x922E94u;  // 006997BF mov eax, 0x922E94
    }
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 006997C4 mov byte ptr [esp+0x08], 0x00
    c.edx = R32(c.esp + 0x8u);  // 006997C9 mov edx, [esp+0x08]
    Push(c, c.edx);  // 006997CD push edx
    Push(c, 0x11452C7u);  // 006997CE push 0x11452C7
    c.ecx = c.eax;  // 006997D3 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x006997DA);  // 006997D5 call 0x0011EA10
    c.eax = R32(0x921F94u);  // 006997DA mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006997E1 jz 0x006997E8
        c.esi = c.eax + 0x4u;  // 006997E3 lea esi, [eax+0x04]
        goto loc_006997EA;  // 006997E6 jmp 0x006997EA
    }
    c.esi = 0u;  // 006997E8 xor esi, esi
loc_006997EA:
    Push(c, 0x80EFD8u);  // 006997EA push 0x80EFD8
    c.eax = c.esp + 0x14u;  // 006997EF lea eax, [esp+0x14]
loc_006997F3:
    Push(c, c.eax);  // 006997F3 push eax
    CallAt(c, 0x0011D890, 0x006997F9);  // 006997F4 call 0x0011D890
    c.ecx = R32(c.eax);  // 006997F9 mov ecx, [eax]
    c.edx = R32(c.esi);  // 006997FB mov edx, [esi]
    Push(c, c.ecx);  // 006997FD push ecx
    Push(c, c.edx);  // 006997FE push edx
    CallAt(c, R32(0x9221A4u), 0x00699805);  // 006997FF call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00699805 add esp, 0x10
    Push(c, 0x3A83126Fu);  // 00699808 push 0x3A83126F
    CallAt(c, 0x0011E4F0, 0x00699812);  // 0069980D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00699812 add esp, 0x04
    goto loc_006996F4;  // 00699815 jmp 0x006996F4
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006996F0) { decomp::BroLvl_omaheach_Client_GetFlag20_ScrIface_Jump9E8_player_is_ads(ctx); }
