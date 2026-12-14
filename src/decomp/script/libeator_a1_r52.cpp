// script / LIBEATOR mission section, agent 1 round 52: the libeator level script's functions whose code is the same, instruction
// for instruction, as a PROLOGUE or ORAN function decompiled in rounds 38-48 (only the addresses differ: the section's own
// callees, globals, keys and vtables), drafted by tools/decomp/draft.py and reviewed against the game's listing (each
// line keeps the instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_libeator_Nop_567040 (00567040): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_libeator_Nop_567040(X86Context& c) {
    return Ret(c);  // 00567040 ret
}

// BroLvl_libeator_Nop_567050 (00567050): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_libeator_Nop_567050(X86Context& c) {
    return Ret(c);  // 00567050 ret
}

// BroLvl_libeator_Nop_567080 (00567080): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_libeator_Nop_567080(X86Context& c) {
    return Ret(c);  // 00567080 ret
}

// BroLvl_libeator_Nop_567090 (00567090): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_libeator_Nop_567090(X86Context& c) {
    return Ret(c);  // 00567090 ret
}

// BroLvl_libeator_Nop_567480 (00567480): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_libeator_Nop_567480(X86Context& c) {
    return Ret(c);  // 00567480 ret
}

// BroLvl_libeator_LevelApi_Empty74 (005678B0): the level callback at +0x74: a tail jump to BroScr_EmptyFunc_77 (0x124AA0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_libeator_LevelApi_Empty74(X86Context& c) {
    return Jump(c, 0x00124AA0);  // 005678B0 jmp 0x00124AA0
}

// BroLvl_libeator_LevelApi_Empty74_567940 (00567940): the level callback at +0x74: a tail jump to 0x124BC0 (0x124BC0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_libeator_LevelApi_Empty74_567940(X86Context& c) {
    return Jump(c, 0x00124BC0);  // 00567940 jmp 0x00124BC0
}

// BroLvl_libeator_LevelApi_BothTrue (00567950): the level callback at +0x5C: BroScr_ReturnTrue_2 (0x124BD0) called twice, al 1 when the second answers true (its low byte not 0), else 0 (the same code as BroLvl_prologue_LevelApi_BothTrue, 0x0041B890, of PROLOGUE)
void BroLvl_libeator_LevelApi_BothTrue(X86Context& c) {
    CallAt(c, 0x00124BD0, 0x00567955);  // 00567950 call 0x00124BD0
    CallAt(c, 0x00124BD0, 0x0056795A);  // 00567955 call 0x00124BD0
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 0056795C setnz al
    return Ret(c);  // 0056795F ret
}

// BroLvl_libeator_LevelApi_IsAnimType (005679D0): the level callback at +0x60: (i, a, b) when i is below 12, the script interface's 0x922160 (a, the i-th of "flak88", "flakvierling", ..., "generic_human", ..., b) != 0; else 0 (al) (the same code as BroLvl_prologue_LevelApi_IsAnimType, 0x0041B910, of PROLOGUE)
void BroLvl_libeator_LevelApi_IsAnimType(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x30u;  // 005679D0 sub esp, 0x30
    c.eax = R32(c.esp + 0x34u);  // 005679D3 mov eax, [esp+0x34]
    ua = c.eax; ub = 0xCu;
    W32(c.esp, 0x7F49D4u);  // 005679DA mov dword ptr [esp], 0x7F49D4
    W32(c.esp + 0x4u, 0x7F49C4u);  // 005679E1 mov dword ptr [esp+0x04], 0x7F49C4
    W32(c.esp + 0x8u, 0x7F49B0u);  // 005679E9 mov dword ptr [esp+0x08], 0x7F49B0
    W32(c.esp + 0xCu, 0x83A894u);  // 005679F1 mov dword ptr [esp+0x0C], 0x83A894
    W32(c.esp + 0x10u, 0x805424u);  // 005679F9 mov dword ptr [esp+0x10], 0x805424
    W32(c.esp + 0x14u, 0x805410u);  // 00567A01 mov dword ptr [esp+0x14], 0x805410
    W32(c.esp + 0x18u, 0x7F49A8u);  // 00567A09 mov dword ptr [esp+0x18], 0x7F49A8
    W32(c.esp + 0x1Cu, 0x7F499Cu);  // 00567A11 mov dword ptr [esp+0x1C], 0x7F499C
    W32(c.esp + 0x20u, 0x7F4970u);  // 00567A19 mov dword ptr [esp+0x20], 0x7F4970
    W32(c.esp + 0x24u, 0x7F4960u);  // 00567A21 mov dword ptr [esp+0x24], 0x7F4960
    W32(c.esp + 0x28u, 0x7F4954u);  // 00567A29 mov dword ptr [esp+0x28], 0x7F4954
    W32(c.esp + 0x2Cu, 0x7F4948u);  // 00567A31 mov dword ptr [esp+0x2C], 0x7F4948
    if (int32_t(ua) < int32_t(ub)) {  // 00567A39 jnl 0x00567A5B
        c.ecx = R32(c.esp + 0x3Cu);  // 00567A3B mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + c.eax * 4);  // 00567A3F mov edx, [esp+eax*4]
        c.eax = R32(c.esp + 0x38u);  // 00567A42 mov eax, [esp+0x38]
        Push(c, c.ecx);  // 00567A46 push ecx
        Push(c, c.edx);  // 00567A47 push edx
        Push(c, c.eax);  // 00567A48 push eax
        CallAt(c, R32(0x922160u), 0x00567A4F);  // 00567A49 call [0x00922160]
        c.esp = c.esp + 0xCu;  // 00567A4F add esp, 0x0C
        SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 00567A54 setnz al
        c.esp = c.esp + 0x30u;  // 00567A57 add esp, 0x30
        return Ret(c);  // 00567A5A ret
    }
    SetLow8(c.eax, 0u);  // 00567A5B xor al, al
    c.esp = c.esp + 0x30u;  // 00567A5D add esp, 0x30
    return Ret(c);  // 00567A60 ret
}

// BroLvl_libeator_LevelApi_AnimHandle (00567A70): the level callback at +0x58: (a, hi, b, lo) the function at 0x5678C0 with (a, b, 0, hi << 16 + lo); returns what that returns (the same code as BroLvl_prologue_LevelApi_AnimHandle, 0x0041B9B0, of PROLOGUE)
void BroLvl_libeator_LevelApi_AnimHandle(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00567A70 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x10u);  // 00567A74 mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 00567A78 mov ecx, [esp+0x0C]
    c.eax = c.eax << 16u;  // 00567A7C shl eax, 0x10
    c.eax = c.eax + c.edx;  // 00567A7F add eax, edx
    c.edx = R32(c.esp + 0x4u);  // 00567A81 mov edx, [esp+0x04]
    Push(c, c.eax);  // 00567A85 push eax
    Push(c, 0x0u);  // 00567A86 push 0x00
    Push(c, c.ecx);  // 00567A88 push ecx
    Push(c, c.edx);  // 00567A89 push edx
    CallAt(c, 0x005678C0, 0x00567A8F);  // 00567A8A call 0x005678C0
    c.esp = c.esp + 0x10u;  // 00567A8F add esp, 0x10
    return Ret(c);  // 00567A92 ret
}

// BroLvl_libeator_Nop_567AA0 (00567AA0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_libeator_Nop_567AA0(X86Context& c) {
    return Ret(c);  // 00567AA0 ret
}

// BroLvl_libeator_Nop_567AB0 (00567AB0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_libeator_Nop_567AB0(X86Context& c) {
    return Ret(c);  // 00567AB0 ret
}

// BroLvl_libeator_Nop_567B10 (00567B10): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_libeator_Nop_567B10(X86Context& c) {
    return Ret(c);  // 00567B10 ret
}

// ScrField_77C745B5_LIBEATOR (0056A720): (ent) key 0x77C745B5 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_77C745B5_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056A720 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0056A724 push esi
    Push(c, c.eax);  // 0056A725 push eax
    CallAt(c, 0x0011DB20, 0x0056A72B);  // 0056A726 call 0x0011DB20
    c.esi = c.eax;  // 0056A72B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056A72D add esp, 0x04
    if (c.esi == 0) {  // 0056A732 jnz 0x0056A739
        c.esi = 0x922E94u;  // 0056A734 mov esi, 0x922E94
    }
    Push(c, 0x77C745B5u);  // 0056A739 push 0x77C745B5
    c.ecx = c.esi;  // 0056A73E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056A745);  // 0056A740 call 0x0011DB70
    if (c.eax == 0) {  // 0056A747 jnz 0x0056A75B
        c.eax = R32(0x922EC0u);  // 0056A749 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056A74E push eax
        Push(c, 0x77C745B5u);  // 0056A74F push 0x77C745B5
        c.ecx = c.esi;  // 0056A754 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056A75B);  // 0056A756 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056A75B pop esi
    return Ret(c);  // 0056A75C ret
}

// ScrField_AF656855_LIBEATOR (0056A760): (ent) key 0xAF656855 of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_AF656855_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056A760 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056A761 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056A765 push esi
    Push(c, c.eax);  // 0056A766 push eax
    CallAt(c, 0x0011DB20, 0x0056A76C);  // 0056A767 call 0x0011DB20
    c.esi = c.eax;  // 0056A76C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056A76E add esp, 0x04
    if (c.esi == 0) {  // 0056A773 jnz 0x0056A77A
        c.esi = 0x922E94u;  // 0056A775 mov esi, 0x922E94
    }
    Push(c, 0xAF656855u);  // 0056A77A push 0xAF656855
    c.ecx = c.esi;  // 0056A77F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056A786);  // 0056A781 call 0x0011DB70
    if (c.eax == 0) {  // 0056A788 jnz 0x0056A79F
        c.ecx = c.esp + 0x4u;  // 0056A78A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0056A78E push ecx
        Push(c, 0xAF656855u);  // 0056A78F push 0xAF656855
        c.ecx = c.esi;  // 0056A794 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0056A796 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0056A79F);  // 0056A79A call 0x00458E10
    }
    c.esi = Pop(c);  // 0056A79F pop esi
    c.ecx = Pop(c);  // 0056A7A0 pop ecx
    return Ret(c);  // 0056A7A1 ret
}

// ScrField_AF656855_IsDefined_LIBEATOR (0056A7B0): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0xAF656855 naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_stuka_wing_IsDefined_PROLOGUE, 0x00422C90, of PROLOGUE)
void ScrField_AF656855_IsDefined_LIBEATOR(X86Context& c) {
    Push(c, c.edi);  // 0056A7B0 push edi
    c.edi = R32(c.esp + 0x8u);  // 0056A7B1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 0056A7B5 push edi
    CallAt(c, R32(0x922214u), 0x0056A7BC);  // 0056A7B6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056A7BC add esp, 0x04
    if (c.eax != 0) {  // 0056A7C1 jz 0x0056A7D0
        Push(c, c.edi);  // 0056A7C3 push edi
        CallAt(c, 0x0011DB20, 0x0056A7C9);  // 0056A7C4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0056A7C9 add esp, 0x04
        if (c.eax != 0) goto loc_0056A7D7;  // 0056A7CE jnz 0x0056A7D7
    }
    W8(c.esi, uint8_t(0x0u));  // 0056A7D0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0056A7D3 mov eax, esi
    c.edi = Pop(c);  // 0056A7D5 pop edi
    return Ret(c);  // 0056A7D6 ret
loc_0056A7D7:
    Push(c, 0xAF656855u);  // 0056A7D7 push 0xAF656855
    c.ecx = c.eax;  // 0056A7DC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0056A7E3);  // 0056A7DE call 0x0011DB70
    if (c.eax != 0) {  // 0056A7E5 jz 0x0056A7EB
        c.eax = R32(c.eax);  // 0056A7E7 mov eax, [eax]
        goto loc_0056A7ED;  // 0056A7E9 jmp 0x0056A7ED
    }
    c.eax = 0u;  // 0056A7EB xor eax, eax
loc_0056A7ED:
    Push(c, c.eax);  // 0056A7ED push eax
    CallAt(c, R32(0x922214u), 0x0056A7F4);  // 0056A7EE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056A7F4 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0056A7F9 setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056A7FC mov byte ptr [esi], al
    c.eax = c.esi;  // 0056A7FE mov eax, esi
    c.edi = Pop(c);  // 0056A800 pop edi
    return Ret(c);  // 0056A801 ret
}

// ScrField_0035AAF3_LIBEATOR (0056A810): (ent) key 0x0035AAF3 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_0035AAF3_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056A810 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0056A814 push esi
    Push(c, c.eax);  // 0056A815 push eax
    CallAt(c, 0x0011DB20, 0x0056A81B);  // 0056A816 call 0x0011DB20
    c.esi = c.eax;  // 0056A81B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056A81D add esp, 0x04
    if (c.esi == 0) {  // 0056A822 jnz 0x0056A829
        c.esi = 0x922E94u;  // 0056A824 mov esi, 0x922E94
    }
    Push(c, 0x35AAF3u);  // 0056A829 push 0x35AAF3
    c.ecx = c.esi;  // 0056A82E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056A835);  // 0056A830 call 0x0011DB70
    if (c.eax == 0) {  // 0056A837 jnz 0x0056A84B
        c.eax = R32(0x922EC0u);  // 0056A839 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056A83E push eax
        Push(c, 0x35AAF3u);  // 0056A83F push 0x35AAF3
        c.ecx = c.esi;  // 0056A844 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056A84B);  // 0056A846 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056A84B pop esi
    return Ret(c);  // 0056A84C ret
}

// ScrField_0035AAF3_IsDefined_LIBEATOR (0056A850): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x035AAF3 naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_firing_IsDefined_PROLOGUE, 0x00422FD0, of PROLOGUE)
void ScrField_0035AAF3_IsDefined_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0056A850 push edi
    c.edi = R32(c.esp + 0x8u);  // 0056A851 mov edi, [esp+0x08]
    Push(c, c.edi);  // 0056A855 push edi
    CallAt(c, R32(0x922214u), 0x0056A85C);  // 0056A856 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056A85C add esp, 0x04
    if (c.eax != 0) {  // 0056A861 jz 0x0056A870
        Push(c, c.edi);  // 0056A863 push edi
        CallAt(c, 0x0011DB20, 0x0056A869);  // 0056A864 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0056A869 add esp, 0x04
        if (c.eax != 0) goto loc_0056A877;  // 0056A86E jnz 0x0056A877
    }
    W8(c.esi, uint8_t(0x0u));  // 0056A870 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0056A873 mov eax, esi
    c.edi = Pop(c);  // 0056A875 pop edi
    return Ret(c);  // 0056A876 ret
loc_0056A877:
    Push(c, 0x35AAF3u);  // 0056A877 push 0x35AAF3
    c.ecx = c.eax;  // 0056A87C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0056A883);  // 0056A87E call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0056A885 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0056A88B jz 0x0056A89A
        c.eax = R32(c.eax);  // 0056A88D mov eax, [eax]
        SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0056A891 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056A894 mov byte ptr [esi], al
        c.eax = c.esi;  // 0056A896 mov eax, esi
        c.edi = Pop(c);  // 0056A898 pop edi
        return Ret(c);  // 0056A899 ret
    }
    c.eax = c.ecx;  // 0056A89A mov eax, ecx
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0056A89E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056A8A1 mov byte ptr [esi], al
    c.eax = c.esi;  // 0056A8A3 mov eax, esi
    c.edi = Pop(c);  // 0056A8A5 pop edi
    return Ret(c);  // 0056A8A6 ret
}

// BroLvl_libeator_GetEntKey27B39948 (0056A8B0): (ent) the value of key 0x27B39948 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_libeator_GetEntKey27B39948(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056A8B0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0056A8B4 push eax
    CallAt(c, 0x0011DB20, 0x0056A8BA);  // 0056A8B5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0056A8BA add esp, 0x04
    if (c.eax == 0) {  // 0056A8BF jnz 0x0056A8C6
        c.eax = 0x922E94u;  // 0056A8C1 mov eax, 0x922E94
    }
    Push(c, 0x27B39948u);  // 0056A8C6 push 0x27B39948
    c.ecx = c.eax;  // 0056A8CB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0056A8D2);  // 0056A8CD call 0x00458DA0
    return Ret(c);  // 0056A8D2 ret
}

// ScrField_49AA371A_LIBEATOR (0056A8E0): (ent) key 0x49AA371A of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_49AA371A_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056A8E0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056A8E1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056A8E5 push esi
    Push(c, c.eax);  // 0056A8E6 push eax
    CallAt(c, 0x0011DB20, 0x0056A8EC);  // 0056A8E7 call 0x0011DB20
    c.esi = c.eax;  // 0056A8EC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056A8EE add esp, 0x04
    if (c.esi == 0) {  // 0056A8F3 jnz 0x0056A8FA
        c.esi = 0x922E94u;  // 0056A8F5 mov esi, 0x922E94
    }
    Push(c, 0x49AA371Au);  // 0056A8FA push 0x49AA371A
    c.ecx = c.esi;  // 0056A8FF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056A906);  // 0056A901 call 0x0011DB70
    if (c.eax == 0) {  // 0056A908 jnz 0x0056A91F
        c.ecx = c.esp + 0x4u;  // 0056A90A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0056A90E push ecx
        Push(c, 0x49AA371Au);  // 0056A90F push 0x49AA371A
        c.ecx = c.esi;  // 0056A914 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0056A916 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0056A91F);  // 0056A91A call 0x00458E10
    }
    c.esi = Pop(c);  // 0056A91F pop esi
    c.ecx = Pop(c);  // 0056A920 pop ecx
    return Ret(c);  // 0056A921 ret
}

// ScrField_7827B39E_LIBEATOR (0056A930): (ent) key 0x7827B39E of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_7827B39E_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056A930 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056A931 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056A935 push esi
    Push(c, c.eax);  // 0056A936 push eax
    CallAt(c, 0x0011DB20, 0x0056A93C);  // 0056A937 call 0x0011DB20
    c.esi = c.eax;  // 0056A93C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056A93E add esp, 0x04
    if (c.esi == 0) {  // 0056A943 jnz 0x0056A94A
        c.esi = 0x922E94u;  // 0056A945 mov esi, 0x922E94
    }
    Push(c, 0x7827B39Eu);  // 0056A94A push 0x7827B39E
    c.ecx = c.esi;  // 0056A94F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056A956);  // 0056A951 call 0x0011DB70
    if (c.eax == 0) {  // 0056A958 jnz 0x0056A975
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056A95A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0056A960 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0056A964 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0056A968 push edx
        Push(c, 0x7827B39Eu);  // 0056A969 push 0x7827B39E
        c.ecx = c.esi;  // 0056A96E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056A975);  // 0056A970 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056A975 pop esi
    c.ecx = Pop(c);  // 0056A976 pop ecx
    return Ret(c);  // 0056A977 ret
}

// ScrField_06ED1731_LIBEATOR (0056A980): (ent) key 0x06ED1731 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_06ED1731_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056A980 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0056A984 push esi
    Push(c, c.eax);  // 0056A985 push eax
    CallAt(c, 0x0011DB20, 0x0056A98B);  // 0056A986 call 0x0011DB20
    c.esi = c.eax;  // 0056A98B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056A98D add esp, 0x04
    if (c.esi == 0) {  // 0056A992 jnz 0x0056A999
        c.esi = 0x922E94u;  // 0056A994 mov esi, 0x922E94
    }
    Push(c, 0x6ED1731u);  // 0056A999 push 0x6ED1731
    c.ecx = c.esi;  // 0056A99E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056A9A5);  // 0056A9A0 call 0x0011DB70
    if (c.eax == 0) {  // 0056A9A7 jnz 0x0056A9BB
        c.eax = R32(0x922EC0u);  // 0056A9A9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056A9AE push eax
        Push(c, 0x6ED1731u);  // 0056A9AF push 0x6ED1731
        c.ecx = c.esi;  // 0056A9B4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056A9BB);  // 0056A9B6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056A9BB pop esi
    return Ret(c);  // 0056A9BC ret
}

// ScrField_06ED1731_IsDefined_LIBEATOR (0056A9C0): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x6ED1731 naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_firing_IsDefined_PROLOGUE, 0x00422FD0, of PROLOGUE)
void ScrField_06ED1731_IsDefined_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0056A9C0 push edi
    c.edi = R32(c.esp + 0x8u);  // 0056A9C1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 0056A9C5 push edi
    CallAt(c, R32(0x922214u), 0x0056A9CC);  // 0056A9C6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056A9CC add esp, 0x04
    if (c.eax != 0) {  // 0056A9D1 jz 0x0056A9E0
        Push(c, c.edi);  // 0056A9D3 push edi
        CallAt(c, 0x0011DB20, 0x0056A9D9);  // 0056A9D4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0056A9D9 add esp, 0x04
        if (c.eax != 0) goto loc_0056A9E7;  // 0056A9DE jnz 0x0056A9E7
    }
    W8(c.esi, uint8_t(0x0u));  // 0056A9E0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0056A9E3 mov eax, esi
    c.edi = Pop(c);  // 0056A9E5 pop edi
    return Ret(c);  // 0056A9E6 ret
loc_0056A9E7:
    Push(c, 0x6ED1731u);  // 0056A9E7 push 0x6ED1731
    c.ecx = c.eax;  // 0056A9EC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0056A9F3);  // 0056A9EE call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0056A9F5 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0056A9FB jz 0x0056AA0A
        c.eax = R32(c.eax);  // 0056A9FD mov eax, [eax]
        SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0056AA01 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056AA04 mov byte ptr [esi], al
        c.eax = c.esi;  // 0056AA06 mov eax, esi
        c.edi = Pop(c);  // 0056AA08 pop edi
        return Ret(c);  // 0056AA09 ret
    }
    c.eax = c.ecx;  // 0056AA0A mov eax, ecx
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0056AA0E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056AA11 mov byte ptr [esi], al
    c.eax = c.esi;  // 0056AA13 mov eax, esi
    c.edi = Pop(c);  // 0056AA15 pop edi
    return Ret(c);  // 0056AA16 ret
}

// ScrField_071A29A7_LIBEATOR (0056AA20): (ent) key 0x71A29A7 of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_071A29A7_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056AA20 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056AA21 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056AA25 push esi
    Push(c, c.eax);  // 0056AA26 push eax
    CallAt(c, 0x0011DB20, 0x0056AA2C);  // 0056AA27 call 0x0011DB20
    c.esi = c.eax;  // 0056AA2C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056AA2E add esp, 0x04
    if (c.esi == 0) {  // 0056AA33 jnz 0x0056AA3A
        c.esi = 0x922E94u;  // 0056AA35 mov esi, 0x922E94
    }
    Push(c, 0x71A29A7u);  // 0056AA3A push 0x71A29A7
    c.ecx = c.esi;  // 0056AA3F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056AA46);  // 0056AA41 call 0x0011DB70
    if (c.eax == 0) {  // 0056AA48 jnz 0x0056AA5F
        c.ecx = c.esp + 0x4u;  // 0056AA4A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0056AA4E push ecx
        Push(c, 0x71A29A7u);  // 0056AA4F push 0x71A29A7
        c.ecx = c.esi;  // 0056AA54 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0056AA56 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0056AA5F);  // 0056AA5A call 0x00458E10
    }
    c.esi = Pop(c);  // 0056AA5F pop esi
    c.ecx = Pop(c);  // 0056AA60 pop ecx
    return Ret(c);  // 0056AA61 ret
}

// ScrField_06ED1732_LIBEATOR (0056AA70): (ent) key 0x06ED1732 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_06ED1732_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056AA70 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0056AA74 push esi
    Push(c, c.eax);  // 0056AA75 push eax
    CallAt(c, 0x0011DB20, 0x0056AA7B);  // 0056AA76 call 0x0011DB20
    c.esi = c.eax;  // 0056AA7B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056AA7D add esp, 0x04
    if (c.esi == 0) {  // 0056AA82 jnz 0x0056AA89
        c.esi = 0x922E94u;  // 0056AA84 mov esi, 0x922E94
    }
    Push(c, 0x6ED1732u);  // 0056AA89 push 0x6ED1732
    c.ecx = c.esi;  // 0056AA8E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056AA95);  // 0056AA90 call 0x0011DB70
    if (c.eax == 0) {  // 0056AA97 jnz 0x0056AAAB
        c.eax = R32(0x922EC0u);  // 0056AA99 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056AA9E push eax
        Push(c, 0x6ED1732u);  // 0056AA9F push 0x6ED1732
        c.ecx = c.esi;  // 0056AAA4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056AAAB);  // 0056AAA6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056AAAB pop esi
    return Ret(c);  // 0056AAAC ret
}

// ScrField_06ED1732_IsDefined_LIBEATOR (0056AAB0): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x6ED1732 naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_firing_IsDefined_PROLOGUE, 0x00422FD0, of PROLOGUE)
void ScrField_06ED1732_IsDefined_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0056AAB0 push edi
    c.edi = R32(c.esp + 0x8u);  // 0056AAB1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 0056AAB5 push edi
    CallAt(c, R32(0x922214u), 0x0056AABC);  // 0056AAB6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056AABC add esp, 0x04
    if (c.eax != 0) {  // 0056AAC1 jz 0x0056AAD0
        Push(c, c.edi);  // 0056AAC3 push edi
        CallAt(c, 0x0011DB20, 0x0056AAC9);  // 0056AAC4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0056AAC9 add esp, 0x04
        if (c.eax != 0) goto loc_0056AAD7;  // 0056AACE jnz 0x0056AAD7
    }
    W8(c.esi, uint8_t(0x0u));  // 0056AAD0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0056AAD3 mov eax, esi
    c.edi = Pop(c);  // 0056AAD5 pop edi
    return Ret(c);  // 0056AAD6 ret
loc_0056AAD7:
    Push(c, 0x6ED1732u);  // 0056AAD7 push 0x6ED1732
    c.ecx = c.eax;  // 0056AADC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0056AAE3);  // 0056AADE call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0056AAE5 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0056AAEB jz 0x0056AAFA
        c.eax = R32(c.eax);  // 0056AAED mov eax, [eax]
        SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0056AAF1 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056AAF4 mov byte ptr [esi], al
        c.eax = c.esi;  // 0056AAF6 mov eax, esi
        c.edi = Pop(c);  // 0056AAF8 pop edi
        return Ret(c);  // 0056AAF9 ret
    }
    c.eax = c.ecx;  // 0056AAFA mov eax, ecx
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0056AAFE setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056AB01 mov byte ptr [esi], al
    c.eax = c.esi;  // 0056AB03 mov eax, esi
    c.edi = Pop(c);  // 0056AB05 pop edi
    return Ret(c);  // 0056AB06 ret
}

// BroLvl_libeator_GetEntKey0CE67DD8 (0056AB60): (ent) the value of key 0x0CE67DD8 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_libeator_GetEntKey0CE67DD8(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056AB60 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0056AB64 push eax
    CallAt(c, 0x0011DB20, 0x0056AB6A);  // 0056AB65 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0056AB6A add esp, 0x04
    if (c.eax == 0) {  // 0056AB6F jnz 0x0056AB76
        c.eax = 0x922E94u;  // 0056AB71 mov eax, 0x922E94
    }
    Push(c, 0xCE67DD8u);  // 0056AB76 push 0xCE67DD8
    c.ecx = c.eax;  // 0056AB7B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0056AB82);  // 0056AB7D call 0x00458DA0
    return Ret(c);  // 0056AB82 ret
}

// ScrField_6425D7EE_LIBEATOR (0056AB90): (ent) key 0x6425D7EE of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_6425D7EE_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056AB90 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0056AB94 push esi
    Push(c, c.eax);  // 0056AB95 push eax
    CallAt(c, 0x0011DB20, 0x0056AB9B);  // 0056AB96 call 0x0011DB20
    c.esi = c.eax;  // 0056AB9B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056AB9D add esp, 0x04
    if (c.esi == 0) {  // 0056ABA2 jnz 0x0056ABA9
        c.esi = 0x922E94u;  // 0056ABA4 mov esi, 0x922E94
    }
    Push(c, 0x6425D7EEu);  // 0056ABA9 push 0x6425D7EE
    c.ecx = c.esi;  // 0056ABAE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056ABB5);  // 0056ABB0 call 0x0011DB70
    if (c.eax == 0) {  // 0056ABB7 jnz 0x0056ABCB
        c.eax = R32(0x922EC0u);  // 0056ABB9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056ABBE push eax
        Push(c, 0x6425D7EEu);  // 0056ABBF push 0x6425D7EE
        c.ecx = c.esi;  // 0056ABC4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056ABCB);  // 0056ABC6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056ABCB pop esi
    return Ret(c);  // 0056ABCC ret
}

// ScrField_A6289AC2_LIBEATOR (0056ABD0): (ent) key 0xA6289AC2 of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_A6289AC2_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056ABD0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056ABD1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056ABD5 push esi
    Push(c, c.eax);  // 0056ABD6 push eax
    CallAt(c, 0x0011DB20, 0x0056ABDC);  // 0056ABD7 call 0x0011DB20
    c.esi = c.eax;  // 0056ABDC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056ABDE add esp, 0x04
    if (c.esi == 0) {  // 0056ABE3 jnz 0x0056ABEA
        c.esi = 0x922E94u;  // 0056ABE5 mov esi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 0056ABEA push 0xA6289AC2
    c.ecx = c.esi;  // 0056ABEF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056ABF6);  // 0056ABF1 call 0x0011DB70
    if (c.eax == 0) {  // 0056ABF8 jnz 0x0056AC0F
        c.ecx = c.esp + 0x4u;  // 0056ABFA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0056ABFE push ecx
        Push(c, 0xA6289AC2u);  // 0056ABFF push 0xA6289AC2
        c.ecx = c.esi;  // 0056AC04 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0056AC06 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0056AC0F);  // 0056AC0A call 0x00458E10
    }
    c.esi = Pop(c);  // 0056AC0F pop esi
    c.ecx = Pop(c);  // 0056AC10 pop ecx
    return Ret(c);  // 0056AC11 ret
}

// ScrField_8ECBBB75_LIBEATOR (0056AD00): (ent) key 0x8ECBBB75 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_8ECBBB75_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056AD00 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056AD01 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056AD05 push esi
    Push(c, c.eax);  // 0056AD06 push eax
    CallAt(c, 0x0011DB20, 0x0056AD0C);  // 0056AD07 call 0x0011DB20
    c.esi = c.eax;  // 0056AD0C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056AD0E add esp, 0x04
    if (c.esi == 0) {  // 0056AD13 jnz 0x0056AD1A
        c.esi = 0x922E94u;  // 0056AD15 mov esi, 0x922E94
    }
    Push(c, 0x8ECBBB75u);  // 0056AD1A push 0x8ECBBB75
    c.ecx = c.esi;  // 0056AD1F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056AD26);  // 0056AD21 call 0x0011DB70
    if (c.eax == 0) {  // 0056AD28 jnz 0x0056AD45
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056AD2A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0056AD30 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0056AD34 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0056AD38 push edx
        Push(c, 0x8ECBBB75u);  // 0056AD39 push 0x8ECBBB75
        c.ecx = c.esi;  // 0056AD3E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056AD45);  // 0056AD40 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056AD45 pop esi
    c.ecx = Pop(c);  // 0056AD46 pop ecx
    return Ret(c);  // 0056AD47 ret
}

// ScrField_CAA8A9A7_LIBEATOR (0056AD50): (ent) key 0xCAA8A9A7 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_CAA8A9A7_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056AD50 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056AD51 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056AD55 push esi
    Push(c, c.eax);  // 0056AD56 push eax
    CallAt(c, 0x0011DB20, 0x0056AD5C);  // 0056AD57 call 0x0011DB20
    c.esi = c.eax;  // 0056AD5C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056AD5E add esp, 0x04
    if (c.esi == 0) {  // 0056AD63 jnz 0x0056AD6A
        c.esi = 0x922E94u;  // 0056AD65 mov esi, 0x922E94
    }
    Push(c, 0xCAA8A9A7u);  // 0056AD6A push 0xCAA8A9A7
    c.ecx = c.esi;  // 0056AD6F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056AD76);  // 0056AD71 call 0x0011DB70
    if (c.eax == 0) {  // 0056AD78 jnz 0x0056AD95
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056AD7A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0056AD80 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0056AD84 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0056AD88 push edx
        Push(c, 0xCAA8A9A7u);  // 0056AD89 push 0xCAA8A9A7
        c.ecx = c.esi;  // 0056AD8E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056AD95);  // 0056AD90 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056AD95 pop esi
    c.ecx = Pop(c);  // 0056AD96 pop ecx
    return Ret(c);  // 0056AD97 ret
}

// ScrField_003768B8_LIBEATOR (0056AE00): (ent) key 0x003768B8 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_003768B8_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056AE00 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0056AE04 push esi
    Push(c, c.eax);  // 0056AE05 push eax
    CallAt(c, 0x0011DB20, 0x0056AE0B);  // 0056AE06 call 0x0011DB20
    c.esi = c.eax;  // 0056AE0B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056AE0D add esp, 0x04
    if (c.esi == 0) {  // 0056AE12 jnz 0x0056AE19
        c.esi = 0x922E94u;  // 0056AE14 mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0056AE19 push 0x3768B8
    c.ecx = c.esi;  // 0056AE1E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056AE25);  // 0056AE20 call 0x0011DB70
    if (c.eax == 0) {  // 0056AE27 jnz 0x0056AE3B
        c.eax = R32(0x922EC0u);  // 0056AE29 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056AE2E push eax
        Push(c, 0x3768B8u);  // 0056AE2F push 0x3768B8
        c.ecx = c.esi;  // 0056AE34 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056AE3B);  // 0056AE36 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056AE3B pop esi
    return Ret(c);  // 0056AE3C ret
}

// ScrField_003768B8_IsDefined_LIBEATOR (0056AE40): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x03768B8 naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_firing_IsDefined_PROLOGUE, 0x00422FD0, of PROLOGUE)
void ScrField_003768B8_IsDefined_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0056AE40 push edi
    c.edi = R32(c.esp + 0x8u);  // 0056AE41 mov edi, [esp+0x08]
    Push(c, c.edi);  // 0056AE45 push edi
    CallAt(c, R32(0x922214u), 0x0056AE4C);  // 0056AE46 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056AE4C add esp, 0x04
    if (c.eax != 0) {  // 0056AE51 jz 0x0056AE60
        Push(c, c.edi);  // 0056AE53 push edi
        CallAt(c, 0x0011DB20, 0x0056AE59);  // 0056AE54 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0056AE59 add esp, 0x04
        if (c.eax != 0) goto loc_0056AE67;  // 0056AE5E jnz 0x0056AE67
    }
    W8(c.esi, uint8_t(0x0u));  // 0056AE60 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0056AE63 mov eax, esi
    c.edi = Pop(c);  // 0056AE65 pop edi
    return Ret(c);  // 0056AE66 ret
loc_0056AE67:
    Push(c, 0x3768B8u);  // 0056AE67 push 0x3768B8
    c.ecx = c.eax;  // 0056AE6C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0056AE73);  // 0056AE6E call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0056AE75 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0056AE7B jz 0x0056AE8A
        c.eax = R32(c.eax);  // 0056AE7D mov eax, [eax]
        SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0056AE81 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056AE84 mov byte ptr [esi], al
        c.eax = c.esi;  // 0056AE86 mov eax, esi
        c.edi = Pop(c);  // 0056AE88 pop edi
        return Ret(c);  // 0056AE89 ret
    }
    c.eax = c.ecx;  // 0056AE8A mov eax, ecx
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0056AE8E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056AE91 mov byte ptr [esi], al
    c.eax = c.esi;  // 0056AE93 mov eax, esi
    c.edi = Pop(c);  // 0056AE95 pop edi
    return Ret(c);  // 0056AE96 ret
}

// BroLvl_libeator_GetEntKey0CD4EFD7 (0056AEA0): (ent) the value of key 0x0CD4EFD7 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_libeator_GetEntKey0CD4EFD7(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056AEA0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0056AEA4 push eax
    CallAt(c, 0x0011DB20, 0x0056AEAA);  // 0056AEA5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0056AEAA add esp, 0x04
    if (c.eax == 0) {  // 0056AEAF jnz 0x0056AEB6
        c.eax = 0x922E94u;  // 0056AEB1 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 0056AEB6 push 0xCD4EFD7
    c.ecx = c.eax;  // 0056AEBB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0056AEC2);  // 0056AEBD call 0x00458DA0
    return Ret(c);  // 0056AEC2 ret
}

// ScrField_C51BB6D1_LIBEATOR (0056AED0): (ent) key 0xC51BB6D1 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_C51BB6D1_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056AED0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0056AED4 push esi
    Push(c, c.eax);  // 0056AED5 push eax
    CallAt(c, 0x0011DB20, 0x0056AEDB);  // 0056AED6 call 0x0011DB20
    c.esi = c.eax;  // 0056AEDB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056AEDD add esp, 0x04
    if (c.esi == 0) {  // 0056AEE2 jnz 0x0056AEE9
        c.esi = 0x922E94u;  // 0056AEE4 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 0056AEE9 push 0xC51BB6D1
    c.ecx = c.esi;  // 0056AEEE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056AEF5);  // 0056AEF0 call 0x0011DB70
    if (c.eax == 0) {  // 0056AEF7 jnz 0x0056AF0B
        c.eax = R32(0x922EC0u);  // 0056AEF9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056AEFE push eax
        Push(c, 0xC51BB6D1u);  // 0056AEFF push 0xC51BB6D1
        c.ecx = c.esi;  // 0056AF04 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056AF0B);  // 0056AF06 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056AF0B pop esi
    return Ret(c);  // 0056AF0C ret
}

// ScrField_EEB54044_LIBEATOR (0056AF10): (ent) key 0xEEB54044 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_EEB54044_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056AF10 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0056AF14 push esi
    Push(c, c.eax);  // 0056AF15 push eax
    CallAt(c, 0x0011DB20, 0x0056AF1B);  // 0056AF16 call 0x0011DB20
    c.esi = c.eax;  // 0056AF1B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056AF1D add esp, 0x04
    if (c.esi == 0) {  // 0056AF22 jnz 0x0056AF29
        c.esi = 0x922E94u;  // 0056AF24 mov esi, 0x922E94
    }
    Push(c, 0xEEB54044u);  // 0056AF29 push 0xEEB54044
    c.ecx = c.esi;  // 0056AF2E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056AF35);  // 0056AF30 call 0x0011DB70
    if (c.eax == 0) {  // 0056AF37 jnz 0x0056AF4B
        c.eax = R32(0x922EC0u);  // 0056AF39 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056AF3E push eax
        Push(c, 0xEEB54044u);  // 0056AF3F push 0xEEB54044
        c.ecx = c.esi;  // 0056AF44 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056AF4B);  // 0056AF46 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056AF4B pop esi
    return Ret(c);  // 0056AF4C ret
}

// ScrField_E6F61FF2_LIBEATOR (0056AFB0): (ent) key 0xE6F61FF2 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_E6F61FF2_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056AFB0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056AFB1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056AFB5 push esi
    Push(c, c.eax);  // 0056AFB6 push eax
    CallAt(c, 0x0011DB20, 0x0056AFBC);  // 0056AFB7 call 0x0011DB20
    c.esi = c.eax;  // 0056AFBC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056AFBE add esp, 0x04
    if (c.esi == 0) {  // 0056AFC3 jnz 0x0056AFCA
        c.esi = 0x922E94u;  // 0056AFC5 mov esi, 0x922E94
    }
    Push(c, 0xE6F61FF2u);  // 0056AFCA push 0xE6F61FF2
    c.ecx = c.esi;  // 0056AFCF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056AFD6);  // 0056AFD1 call 0x0011DB70
    if (c.eax == 0) {  // 0056AFD8 jnz 0x0056AFF5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056AFDA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0056AFE0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0056AFE4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0056AFE8 push edx
        Push(c, 0xE6F61FF2u);  // 0056AFE9 push 0xE6F61FF2
        c.ecx = c.esi;  // 0056AFEE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056AFF5);  // 0056AFF0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056AFF5 pop esi
    c.ecx = Pop(c);  // 0056AFF6 pop ecx
    return Ret(c);  // 0056AFF7 ret
}

// BroLvl_libeator_EntFlagE6F61FF2 (0056B000): (esi out, ent) *out = whether the entity is valid (the script interface's 0x922214), has a key table (0x11DB20) and the table's entry E6F61FF2 (ScriptKeyTable_Find, else the byte at 0x922ED0) is not 0; out returned (the same code as BroLvl_oran_EntFlag6E4EE086, 0x004705B0, of ORAN)
void BroLvl_libeator_EntFlagE6F61FF2(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0056B000 push edi
    c.edi = R32(c.esp + 0x8u);  // 0056B001 mov edi, [esp+0x08]
    Push(c, c.edi);  // 0056B005 push edi
    CallAt(c, R32(0x922214u), 0x0056B00C);  // 0056B006 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056B00C add esp, 0x04
    if (c.eax != 0) {  // 0056B011 jz 0x0056B020
        Push(c, c.edi);  // 0056B013 push edi
        CallAt(c, 0x0011DB20, 0x0056B019);  // 0056B014 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0056B019 add esp, 0x04
        if (c.eax != 0) goto loc_0056B027;  // 0056B01E jnz 0x0056B027
    }
    W8(c.esi, uint8_t(0x0u));  // 0056B020 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0056B023 mov eax, esi
    c.edi = Pop(c);  // 0056B025 pop edi
    return Ret(c);  // 0056B026 ret
loc_0056B027:
    Push(c, 0xE6F61FF2u);  // 0056B027 push 0xE6F61FF2
    c.ecx = c.eax;  // 0056B02C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0056B033);  // 0056B02E call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056B035 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0056B03B jz 0x0056B04A
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0056B03D mov al, byte ptr [eax]
        SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 0056B041 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056B044 mov byte ptr [esi], al
        c.eax = c.esi;  // 0056B046 mov eax, esi
        c.edi = Pop(c);  // 0056B048 pop edi
        return Ret(c);  // 0056B049 ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0056B04A mov al, cl
    SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 0056B04E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056B051 mov byte ptr [esi], al
    c.eax = c.esi;  // 0056B053 mov eax, esi
    c.edi = Pop(c);  // 0056B055 pop edi
    return Ret(c);  // 0056B056 ret
}

// ScrField_58D2A901_LIBEATOR (0056B060): (ent) key 0x58D2A901 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_58D2A901_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056B060 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056B061 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056B065 push esi
    Push(c, c.eax);  // 0056B066 push eax
    CallAt(c, 0x0011DB20, 0x0056B06C);  // 0056B067 call 0x0011DB20
    c.esi = c.eax;  // 0056B06C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B06E add esp, 0x04
    if (c.esi == 0) {  // 0056B073 jnz 0x0056B07A
        c.esi = 0x922E94u;  // 0056B075 mov esi, 0x922E94
    }
    Push(c, 0x58D2A901u);  // 0056B07A push 0x58D2A901
    c.ecx = c.esi;  // 0056B07F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B086);  // 0056B081 call 0x0011DB70
    if (c.eax == 0) {  // 0056B088 jnz 0x0056B0A5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056B08A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0056B090 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0056B094 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0056B098 push edx
        Push(c, 0x58D2A901u);  // 0056B099 push 0x58D2A901
        c.ecx = c.esi;  // 0056B09E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056B0A5);  // 0056B0A0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056B0A5 pop esi
    c.ecx = Pop(c);  // 0056B0A6 pop ecx
    return Ret(c);  // 0056B0A7 ret
}

// BroLvl_libeator_EntFlag58D2A901 (0056B0B0): (esi out, ent) *out = whether the entity is valid (the script interface's 0x922214), has a key table (0x11DB20) and the table's entry 58D2A901 (ScriptKeyTable_Find, else the byte at 0x922ED0) is not 0; out returned (the same code as BroLvl_oran_EntFlag6E4EE086, 0x004705B0, of ORAN)
void BroLvl_libeator_EntFlag58D2A901(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0056B0B0 push edi
    c.edi = R32(c.esp + 0x8u);  // 0056B0B1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 0056B0B5 push edi
    CallAt(c, R32(0x922214u), 0x0056B0BC);  // 0056B0B6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056B0BC add esp, 0x04
    if (c.eax != 0) {  // 0056B0C1 jz 0x0056B0D0
        Push(c, c.edi);  // 0056B0C3 push edi
        CallAt(c, 0x0011DB20, 0x0056B0C9);  // 0056B0C4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0056B0C9 add esp, 0x04
        if (c.eax != 0) goto loc_0056B0D7;  // 0056B0CE jnz 0x0056B0D7
    }
    W8(c.esi, uint8_t(0x0u));  // 0056B0D0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0056B0D3 mov eax, esi
    c.edi = Pop(c);  // 0056B0D5 pop edi
    return Ret(c);  // 0056B0D6 ret
loc_0056B0D7:
    Push(c, 0x58D2A901u);  // 0056B0D7 push 0x58D2A901
    c.ecx = c.eax;  // 0056B0DC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0056B0E3);  // 0056B0DE call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056B0E5 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0056B0EB jz 0x0056B0FA
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0056B0ED mov al, byte ptr [eax]
        SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 0056B0F1 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056B0F4 mov byte ptr [esi], al
        c.eax = c.esi;  // 0056B0F6 mov eax, esi
        c.edi = Pop(c);  // 0056B0F8 pop edi
        return Ret(c);  // 0056B0F9 ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0056B0FA mov al, cl
    SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 0056B0FE setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056B101 mov byte ptr [esi], al
    c.eax = c.esi;  // 0056B103 mov eax, esi
    c.edi = Pop(c);  // 0056B105 pop edi
    return Ret(c);  // 0056B106 ret
}

// ScrField_06ED1733_LIBEATOR (0056B110): (ent) key 0x06ED1733 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_06ED1733_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056B110 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0056B114 push esi
    Push(c, c.eax);  // 0056B115 push eax
    CallAt(c, 0x0011DB20, 0x0056B11B);  // 0056B116 call 0x0011DB20
    c.esi = c.eax;  // 0056B11B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B11D add esp, 0x04
    if (c.esi == 0) {  // 0056B122 jnz 0x0056B129
        c.esi = 0x922E94u;  // 0056B124 mov esi, 0x922E94
    }
    Push(c, 0x6ED1733u);  // 0056B129 push 0x6ED1733
    c.ecx = c.esi;  // 0056B12E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B135);  // 0056B130 call 0x0011DB70
    if (c.eax == 0) {  // 0056B137 jnz 0x0056B14B
        c.eax = R32(0x922EC0u);  // 0056B139 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056B13E push eax
        Push(c, 0x6ED1733u);  // 0056B13F push 0x6ED1733
        c.ecx = c.esi;  // 0056B144 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056B14B);  // 0056B146 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056B14B pop esi
    return Ret(c);  // 0056B14C ret
}

// ScrField_06ED1733_IsDefined_LIBEATOR (0056B150): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x6ED1733 naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_firing_IsDefined_PROLOGUE, 0x00422FD0, of PROLOGUE)
void ScrField_06ED1733_IsDefined_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0056B150 push edi
    c.edi = R32(c.esp + 0x8u);  // 0056B151 mov edi, [esp+0x08]
    Push(c, c.edi);  // 0056B155 push edi
    CallAt(c, R32(0x922214u), 0x0056B15C);  // 0056B156 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056B15C add esp, 0x04
    if (c.eax != 0) {  // 0056B161 jz 0x0056B170
        Push(c, c.edi);  // 0056B163 push edi
        CallAt(c, 0x0011DB20, 0x0056B169);  // 0056B164 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0056B169 add esp, 0x04
        if (c.eax != 0) goto loc_0056B177;  // 0056B16E jnz 0x0056B177
    }
    W8(c.esi, uint8_t(0x0u));  // 0056B170 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0056B173 mov eax, esi
    c.edi = Pop(c);  // 0056B175 pop edi
    return Ret(c);  // 0056B176 ret
loc_0056B177:
    Push(c, 0x6ED1733u);  // 0056B177 push 0x6ED1733
    c.ecx = c.eax;  // 0056B17C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0056B183);  // 0056B17E call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0056B185 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0056B18B jz 0x0056B19A
        c.eax = R32(c.eax);  // 0056B18D mov eax, [eax]
        SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0056B191 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056B194 mov byte ptr [esi], al
        c.eax = c.esi;  // 0056B196 mov eax, esi
        c.edi = Pop(c);  // 0056B198 pop edi
        return Ret(c);  // 0056B199 ret
    }
    c.eax = c.ecx;  // 0056B19A mov eax, ecx
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0056B19E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056B1A1 mov byte ptr [esi], al
    c.eax = c.esi;  // 0056B1A3 mov eax, esi
    c.edi = Pop(c);  // 0056B1A5 pop edi
    return Ret(c);  // 0056B1A6 ret
}

// ScrField_E6A020C4_LIBEATOR (0056B200): (ent) key 0xE6A020C4 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_E6A020C4_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056B200 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056B201 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056B205 push esi
    Push(c, c.eax);  // 0056B206 push eax
    CallAt(c, 0x0011DB20, 0x0056B20C);  // 0056B207 call 0x0011DB20
    c.esi = c.eax;  // 0056B20C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B20E add esp, 0x04
    if (c.esi == 0) {  // 0056B213 jnz 0x0056B21A
        c.esi = 0x922E94u;  // 0056B215 mov esi, 0x922E94
    }
    Push(c, 0xE6A020C4u);  // 0056B21A push 0xE6A020C4
    c.ecx = c.esi;  // 0056B21F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B226);  // 0056B221 call 0x0011DB70
    if (c.eax == 0) {  // 0056B228 jnz 0x0056B245
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056B22A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0056B230 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0056B234 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0056B238 push edx
        Push(c, 0xE6A020C4u);  // 0056B239 push 0xE6A020C4
        c.ecx = c.esi;  // 0056B23E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056B245);  // 0056B240 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056B245 pop esi
    c.ecx = Pop(c);  // 0056B246 pop ecx
    return Ret(c);  // 0056B247 ret
}

// BroLvl_libeator_EntFlagE6A020C4 (0056B250): (esi out, ent) *out = whether the entity is valid (the script interface's 0x922214), has a key table (0x11DB20) and the table's entry E6A020C4 (ScriptKeyTable_Find, else the byte at 0x922ED0) is not 0; out returned (the same code as BroLvl_oran_EntFlag6E4EE086, 0x004705B0, of ORAN)
void BroLvl_libeator_EntFlagE6A020C4(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0056B250 push edi
    c.edi = R32(c.esp + 0x8u);  // 0056B251 mov edi, [esp+0x08]
    Push(c, c.edi);  // 0056B255 push edi
    CallAt(c, R32(0x922214u), 0x0056B25C);  // 0056B256 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056B25C add esp, 0x04
    if (c.eax != 0) {  // 0056B261 jz 0x0056B270
        Push(c, c.edi);  // 0056B263 push edi
        CallAt(c, 0x0011DB20, 0x0056B269);  // 0056B264 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0056B269 add esp, 0x04
        if (c.eax != 0) goto loc_0056B277;  // 0056B26E jnz 0x0056B277
    }
    W8(c.esi, uint8_t(0x0u));  // 0056B270 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0056B273 mov eax, esi
    c.edi = Pop(c);  // 0056B275 pop edi
    return Ret(c);  // 0056B276 ret
loc_0056B277:
    Push(c, 0xE6A020C4u);  // 0056B277 push 0xE6A020C4
    c.ecx = c.eax;  // 0056B27C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0056B283);  // 0056B27E call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056B285 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0056B28B jz 0x0056B29A
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0056B28D mov al, byte ptr [eax]
        SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 0056B291 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056B294 mov byte ptr [esi], al
        c.eax = c.esi;  // 0056B296 mov eax, esi
        c.edi = Pop(c);  // 0056B298 pop edi
        return Ret(c);  // 0056B299 ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0056B29A mov al, cl
    SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 0056B29E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056B2A1 mov byte ptr [esi], al
    c.eax = c.esi;  // 0056B2A3 mov eax, esi
    c.edi = Pop(c);  // 0056B2A5 pop edi
    return Ret(c);  // 0056B2A6 ret
}

// ScrField_0036B205_LIBEATOR (0056B2B0): (ent) key 0x036B205 of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_0036B205_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056B2B0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056B2B1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056B2B5 push esi
    Push(c, c.eax);  // 0056B2B6 push eax
    CallAt(c, 0x0011DB20, 0x0056B2BC);  // 0056B2B7 call 0x0011DB20
    c.esi = c.eax;  // 0056B2BC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B2BE add esp, 0x04
    if (c.esi == 0) {  // 0056B2C3 jnz 0x0056B2CA
        c.esi = 0x922E94u;  // 0056B2C5 mov esi, 0x922E94
    }
    Push(c, 0x36B205u);  // 0056B2CA push 0x36B205
    c.ecx = c.esi;  // 0056B2CF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B2D6);  // 0056B2D1 call 0x0011DB70
    if (c.eax == 0) {  // 0056B2D8 jnz 0x0056B2EF
        c.ecx = c.esp + 0x4u;  // 0056B2DA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0056B2DE push ecx
        Push(c, 0x36B205u);  // 0056B2DF push 0x36B205
        c.ecx = c.esi;  // 0056B2E4 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0056B2E6 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0056B2EF);  // 0056B2EA call 0x00458E10
    }
    c.esi = Pop(c);  // 0056B2EF pop esi
    c.ecx = Pop(c);  // 0056B2F0 pop ecx
    return Ret(c);  // 0056B2F1 ret
}

// ScrField_E61FE49B_LIBEATOR (0056B300): (ent) key 0xE61FE49B of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_E61FE49B_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056B300 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056B301 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056B305 push esi
    Push(c, c.eax);  // 0056B306 push eax
    CallAt(c, 0x0011DB20, 0x0056B30C);  // 0056B307 call 0x0011DB20
    c.esi = c.eax;  // 0056B30C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B30E add esp, 0x04
    if (c.esi == 0) {  // 0056B313 jnz 0x0056B31A
        c.esi = 0x922E94u;  // 0056B315 mov esi, 0x922E94
    }
    Push(c, 0xE61FE49Bu);  // 0056B31A push 0xE61FE49B
    c.ecx = c.esi;  // 0056B31F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B326);  // 0056B321 call 0x0011DB70
    if (c.eax == 0) {  // 0056B328 jnz 0x0056B345
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056B32A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0056B330 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0056B334 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0056B338 push edx
        Push(c, 0xE61FE49Bu);  // 0056B339 push 0xE61FE49B
        c.ecx = c.esi;  // 0056B33E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056B345);  // 0056B340 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056B345 pop esi
    c.ecx = Pop(c);  // 0056B346 pop ecx
    return Ret(c);  // 0056B347 ret
}

// ScrField_B4730057_LIBEATOR (0056B350): (ent) key 0xB4730057 of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_B4730057_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056B350 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056B351 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056B355 push esi
    Push(c, c.eax);  // 0056B356 push eax
    CallAt(c, 0x0011DB20, 0x0056B35C);  // 0056B357 call 0x0011DB20
    c.esi = c.eax;  // 0056B35C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B35E add esp, 0x04
    if (c.esi == 0) {  // 0056B363 jnz 0x0056B36A
        c.esi = 0x922E94u;  // 0056B365 mov esi, 0x922E94
    }
    Push(c, 0xB4730057u);  // 0056B36A push 0xB4730057
    c.ecx = c.esi;  // 0056B36F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B376);  // 0056B371 call 0x0011DB70
    if (c.eax == 0) {  // 0056B378 jnz 0x0056B38F
        c.ecx = c.esp + 0x4u;  // 0056B37A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0056B37E push ecx
        Push(c, 0xB4730057u);  // 0056B37F push 0xB4730057
        c.ecx = c.esi;  // 0056B384 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0056B386 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0056B38F);  // 0056B38A call 0x00458E10
    }
    c.esi = Pop(c);  // 0056B38F pop esi
    c.ecx = Pop(c);  // 0056B390 pop ecx
    return Ret(c);  // 0056B391 ret
}

// ScrField_4D751CE9_LIBEATOR (0056B3A0): (ent) key 0x4D751CE9 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_4D751CE9_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056B3A0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0056B3A4 push esi
    Push(c, c.eax);  // 0056B3A5 push eax
    CallAt(c, 0x0011DB20, 0x0056B3AB);  // 0056B3A6 call 0x0011DB20
    c.esi = c.eax;  // 0056B3AB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B3AD add esp, 0x04
    if (c.esi == 0) {  // 0056B3B2 jnz 0x0056B3B9
        c.esi = 0x922E94u;  // 0056B3B4 mov esi, 0x922E94
    }
    Push(c, 0x4D751CE9u);  // 0056B3B9 push 0x4D751CE9
    c.ecx = c.esi;  // 0056B3BE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B3C5);  // 0056B3C0 call 0x0011DB70
    if (c.eax == 0) {  // 0056B3C7 jnz 0x0056B3DB
        c.eax = R32(0x922EC0u);  // 0056B3C9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056B3CE push eax
        Push(c, 0x4D751CE9u);  // 0056B3CF push 0x4D751CE9
        c.ecx = c.esi;  // 0056B3D4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056B3DB);  // 0056B3D6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056B3DB pop esi
    return Ret(c);  // 0056B3DC ret
}

// BroLvl_libeator_InitEntKeyFD2768EA (0056B3E0): (ent) key 0xFD2768EA of the entity's script object (the empty table 0x922E94 when it has none) set to -1 (ScriptKeyTable_Set) when ScriptKeyTable_Find does not have it (the same code as BroLvl_prologue_InitEntKey714CEA67, 0x00422B60, of PROLOGUE)
void BroLvl_libeator_InitEntKeyFD2768EA(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056B3E0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0056B3E4 push esi
    Push(c, c.eax);  // 0056B3E5 push eax
    CallAt(c, 0x0011DB20, 0x0056B3EB);  // 0056B3E6 call 0x0011DB20
    c.esi = c.eax;  // 0056B3EB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B3ED add esp, 0x04
    if (c.esi == 0) {  // 0056B3F2 jnz 0x0056B3F9
        c.esi = 0x922E94u;  // 0056B3F4 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 0056B3F9 push 0xFD2768EA
    c.ecx = c.esi;  // 0056B3FE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B405);  // 0056B400 call 0x0011DB70
    if (c.eax == 0) {  // 0056B407 jnz 0x0056B417
        Push(c, 0xFFFFFFFFu);  // 0056B409 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 0056B40B push 0xFD2768EA
        c.ecx = c.esi;  // 0056B410 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056B417);  // 0056B412 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056B417 pop esi
    return Ret(c);  // 0056B418 ret
}

// ScrField_18D2A901_LIBEATOR (0056B420): (ent) key 0x18D2A901 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_18D2A901_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056B420 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056B421 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056B425 push esi
    Push(c, c.eax);  // 0056B426 push eax
    CallAt(c, 0x0011DB20, 0x0056B42C);  // 0056B427 call 0x0011DB20
    c.esi = c.eax;  // 0056B42C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B42E add esp, 0x04
    if (c.esi == 0) {  // 0056B433 jnz 0x0056B43A
        c.esi = 0x922E94u;  // 0056B435 mov esi, 0x922E94
    }
    Push(c, 0x18D2A901u);  // 0056B43A push 0x18D2A901
    c.ecx = c.esi;  // 0056B43F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B446);  // 0056B441 call 0x0011DB70
    if (c.eax == 0) {  // 0056B448 jnz 0x0056B465
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056B44A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0056B450 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0056B454 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0056B458 push edx
        Push(c, 0x18D2A901u);  // 0056B459 push 0x18D2A901
        c.ecx = c.esi;  // 0056B45E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056B465);  // 0056B460 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056B465 pop esi
    c.ecx = Pop(c);  // 0056B466 pop ecx
    return Ret(c);  // 0056B467 ret
}

// BroLvl_libeator_EntFlag18D2A901 (0056B470): (esi out, ent) *out = whether the entity is valid (the script interface's 0x922214), has a key table (0x11DB20) and the table's entry 18D2A901 (ScriptKeyTable_Find, else the byte at 0x922ED0) is not 0; out returned (the same code as BroLvl_oran_EntFlag6E4EE086, 0x004705B0, of ORAN)
void BroLvl_libeator_EntFlag18D2A901(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0056B470 push edi
    c.edi = R32(c.esp + 0x8u);  // 0056B471 mov edi, [esp+0x08]
    Push(c, c.edi);  // 0056B475 push edi
    CallAt(c, R32(0x922214u), 0x0056B47C);  // 0056B476 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056B47C add esp, 0x04
    if (c.eax != 0) {  // 0056B481 jz 0x0056B490
        Push(c, c.edi);  // 0056B483 push edi
        CallAt(c, 0x0011DB20, 0x0056B489);  // 0056B484 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0056B489 add esp, 0x04
        if (c.eax != 0) goto loc_0056B497;  // 0056B48E jnz 0x0056B497
    }
    W8(c.esi, uint8_t(0x0u));  // 0056B490 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0056B493 mov eax, esi
    c.edi = Pop(c);  // 0056B495 pop edi
    return Ret(c);  // 0056B496 ret
loc_0056B497:
    Push(c, 0x18D2A901u);  // 0056B497 push 0x18D2A901
    c.ecx = c.eax;  // 0056B49C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0056B4A3);  // 0056B49E call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056B4A5 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0056B4AB jz 0x0056B4BA
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0056B4AD mov al, byte ptr [eax]
        SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 0056B4B1 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056B4B4 mov byte ptr [esi], al
        c.eax = c.esi;  // 0056B4B6 mov eax, esi
        c.edi = Pop(c);  // 0056B4B8 pop edi
        return Ret(c);  // 0056B4B9 ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0056B4BA mov al, cl
    SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 0056B4BE setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056B4C1 mov byte ptr [esi], al
    c.eax = c.esi;  // 0056B4C3 mov eax, esi
    c.edi = Pop(c);  // 0056B4C5 pop edi
    return Ret(c);  // 0056B4C6 ret
}

// ScrField_AE2893A2_LIBEATOR (0056B4D0): (ent) key 0xAE2893A2 of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_AE2893A2_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056B4D0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056B4D1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056B4D5 push esi
    Push(c, c.eax);  // 0056B4D6 push eax
    CallAt(c, 0x0011DB20, 0x0056B4DC);  // 0056B4D7 call 0x0011DB20
    c.esi = c.eax;  // 0056B4DC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B4DE add esp, 0x04
    if (c.esi == 0) {  // 0056B4E3 jnz 0x0056B4EA
        c.esi = 0x922E94u;  // 0056B4E5 mov esi, 0x922E94
    }
    Push(c, 0xAE2893A2u);  // 0056B4EA push 0xAE2893A2
    c.ecx = c.esi;  // 0056B4EF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B4F6);  // 0056B4F1 call 0x0011DB70
    if (c.eax == 0) {  // 0056B4F8 jnz 0x0056B50F
        c.ecx = c.esp + 0x4u;  // 0056B4FA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0056B4FE push ecx
        Push(c, 0xAE2893A2u);  // 0056B4FF push 0xAE2893A2
        c.ecx = c.esi;  // 0056B504 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0056B506 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0056B50F);  // 0056B50A call 0x00458E10
    }
    c.esi = Pop(c);  // 0056B50F pop esi
    c.ecx = Pop(c);  // 0056B510 pop ecx
    return Ret(c);  // 0056B511 ret
}

// ScrField_AE2893A2_IsDefined_LIBEATOR (0056B520): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0xAE2893A2 naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_stuka_wing_IsDefined_PROLOGUE, 0x00422C90, of PROLOGUE)
void ScrField_AE2893A2_IsDefined_LIBEATOR(X86Context& c) {
    Push(c, c.edi);  // 0056B520 push edi
    c.edi = R32(c.esp + 0x8u);  // 0056B521 mov edi, [esp+0x08]
    Push(c, c.edi);  // 0056B525 push edi
    CallAt(c, R32(0x922214u), 0x0056B52C);  // 0056B526 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056B52C add esp, 0x04
    if (c.eax != 0) {  // 0056B531 jz 0x0056B540
        Push(c, c.edi);  // 0056B533 push edi
        CallAt(c, 0x0011DB20, 0x0056B539);  // 0056B534 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0056B539 add esp, 0x04
        if (c.eax != 0) goto loc_0056B547;  // 0056B53E jnz 0x0056B547
    }
    W8(c.esi, uint8_t(0x0u));  // 0056B540 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0056B543 mov eax, esi
    c.edi = Pop(c);  // 0056B545 pop edi
    return Ret(c);  // 0056B546 ret
loc_0056B547:
    Push(c, 0xAE2893A2u);  // 0056B547 push 0xAE2893A2
    c.ecx = c.eax;  // 0056B54C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0056B553);  // 0056B54E call 0x0011DB70
    if (c.eax != 0) {  // 0056B555 jz 0x0056B55B
        c.eax = R32(c.eax);  // 0056B557 mov eax, [eax]
        goto loc_0056B55D;  // 0056B559 jmp 0x0056B55D
    }
    c.eax = 0u;  // 0056B55B xor eax, eax
loc_0056B55D:
    Push(c, c.eax);  // 0056B55D push eax
    CallAt(c, R32(0x922214u), 0x0056B564);  // 0056B55E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056B564 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0056B569 setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056B56C mov byte ptr [esi], al
    c.eax = c.esi;  // 0056B56E mov eax, esi
    c.edi = Pop(c);  // 0056B570 pop edi
    return Ret(c);  // 0056B571 ret
}

// ScrField_06FA29A7_LIBEATOR (0056B580): (ent) key 0x6FA29A7 of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_06FA29A7_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056B580 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056B581 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056B585 push esi
    Push(c, c.eax);  // 0056B586 push eax
    CallAt(c, 0x0011DB20, 0x0056B58C);  // 0056B587 call 0x0011DB20
    c.esi = c.eax;  // 0056B58C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B58E add esp, 0x04
    if (c.esi == 0) {  // 0056B593 jnz 0x0056B59A
        c.esi = 0x922E94u;  // 0056B595 mov esi, 0x922E94
    }
    Push(c, 0x6FA29A7u);  // 0056B59A push 0x6FA29A7
    c.ecx = c.esi;  // 0056B59F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B5A6);  // 0056B5A1 call 0x0011DB70
    if (c.eax == 0) {  // 0056B5A8 jnz 0x0056B5BF
        c.ecx = c.esp + 0x4u;  // 0056B5AA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0056B5AE push ecx
        Push(c, 0x6FA29A7u);  // 0056B5AF push 0x6FA29A7
        c.ecx = c.esi;  // 0056B5B4 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0056B5B6 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0056B5BF);  // 0056B5BA call 0x00458E10
    }
    c.esi = Pop(c);  // 0056B5BF pop esi
    c.ecx = Pop(c);  // 0056B5C0 pop ecx
    return Ret(c);  // 0056B5C1 ret
}

// ScrField_003B894C_LIBEATOR (0056B630): (ent) key 0x03B894C of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_003B894C_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056B630 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056B631 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056B635 push esi
    Push(c, c.eax);  // 0056B636 push eax
    CallAt(c, 0x0011DB20, 0x0056B63C);  // 0056B637 call 0x0011DB20
    c.esi = c.eax;  // 0056B63C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B63E add esp, 0x04
    if (c.esi == 0) {  // 0056B643 jnz 0x0056B64A
        c.esi = 0x922E94u;  // 0056B645 mov esi, 0x922E94
    }
    Push(c, 0x3B894Cu);  // 0056B64A push 0x3B894C
    c.ecx = c.esi;  // 0056B64F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B656);  // 0056B651 call 0x0011DB70
    if (c.eax == 0) {  // 0056B658 jnz 0x0056B66F
        c.ecx = c.esp + 0x4u;  // 0056B65A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0056B65E push ecx
        Push(c, 0x3B894Cu);  // 0056B65F push 0x3B894C
        c.ecx = c.esi;  // 0056B664 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0056B666 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0056B66F);  // 0056B66A call 0x00458E10
    }
    c.esi = Pop(c);  // 0056B66F pop esi
    c.ecx = Pop(c);  // 0056B670 pop ecx
    return Ret(c);  // 0056B671 ret
}

// ScrField_D41BEA7E_LIBEATOR (0056B680): (ent) key 0xD41BEA7E of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_D41BEA7E_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056B680 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0056B684 push esi
    Push(c, c.eax);  // 0056B685 push eax
    CallAt(c, 0x0011DB20, 0x0056B68B);  // 0056B686 call 0x0011DB20
    c.esi = c.eax;  // 0056B68B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B68D add esp, 0x04
    if (c.esi == 0) {  // 0056B692 jnz 0x0056B699
        c.esi = 0x922E94u;  // 0056B694 mov esi, 0x922E94
    }
    Push(c, 0xD41BEA7Eu);  // 0056B699 push 0xD41BEA7E
    c.ecx = c.esi;  // 0056B69E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B6A5);  // 0056B6A0 call 0x0011DB70
    if (c.eax == 0) {  // 0056B6A7 jnz 0x0056B6BB
        c.eax = R32(0x922EC0u);  // 0056B6A9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056B6AE push eax
        Push(c, 0xD41BEA7Eu);  // 0056B6AF push 0xD41BEA7E
        c.ecx = c.esi;  // 0056B6B4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056B6BB);  // 0056B6B6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056B6BB pop esi
    return Ret(c);  // 0056B6BC ret
}

// ScrField_D41BEA7E_IsDefined_LIBEATOR (0056B6C0): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0xD41BEA7E naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_firing_IsDefined_PROLOGUE, 0x00422FD0, of PROLOGUE)
void ScrField_D41BEA7E_IsDefined_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0056B6C0 push edi
    c.edi = R32(c.esp + 0x8u);  // 0056B6C1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 0056B6C5 push edi
    CallAt(c, R32(0x922214u), 0x0056B6CC);  // 0056B6C6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056B6CC add esp, 0x04
    if (c.eax != 0) {  // 0056B6D1 jz 0x0056B6E0
        Push(c, c.edi);  // 0056B6D3 push edi
        CallAt(c, 0x0011DB20, 0x0056B6D9);  // 0056B6D4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0056B6D9 add esp, 0x04
        if (c.eax != 0) goto loc_0056B6E7;  // 0056B6DE jnz 0x0056B6E7
    }
    W8(c.esi, uint8_t(0x0u));  // 0056B6E0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0056B6E3 mov eax, esi
    c.edi = Pop(c);  // 0056B6E5 pop edi
    return Ret(c);  // 0056B6E6 ret
loc_0056B6E7:
    Push(c, 0xD41BEA7Eu);  // 0056B6E7 push 0xD41BEA7E
    c.ecx = c.eax;  // 0056B6EC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0056B6F3);  // 0056B6EE call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0056B6F5 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0056B6FB jz 0x0056B70A
        c.eax = R32(c.eax);  // 0056B6FD mov eax, [eax]
        SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0056B701 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056B704 mov byte ptr [esi], al
        c.eax = c.esi;  // 0056B706 mov eax, esi
        c.edi = Pop(c);  // 0056B708 pop edi
        return Ret(c);  // 0056B709 ret
    }
    c.eax = c.ecx;  // 0056B70A mov eax, ecx
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0056B70E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056B711 mov byte ptr [esi], al
    c.eax = c.esi;  // 0056B713 mov eax, esi
    c.edi = Pop(c);  // 0056B715 pop edi
    return Ret(c);  // 0056B716 ret
}

// ScrField_E62840C4_LIBEATOR (0056B720): (ent) key 0xE62840C4 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_E62840C4_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056B720 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056B721 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056B725 push esi
    Push(c, c.eax);  // 0056B726 push eax
    CallAt(c, 0x0011DB20, 0x0056B72C);  // 0056B727 call 0x0011DB20
    c.esi = c.eax;  // 0056B72C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B72E add esp, 0x04
    if (c.esi == 0) {  // 0056B733 jnz 0x0056B73A
        c.esi = 0x922E94u;  // 0056B735 mov esi, 0x922E94
    }
    Push(c, 0xE62840C4u);  // 0056B73A push 0xE62840C4
    c.ecx = c.esi;  // 0056B73F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B746);  // 0056B741 call 0x0011DB70
    if (c.eax == 0) {  // 0056B748 jnz 0x0056B765
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056B74A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0056B750 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0056B754 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0056B758 push edx
        Push(c, 0xE62840C4u);  // 0056B759 push 0xE62840C4
        c.ecx = c.esi;  // 0056B75E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056B765);  // 0056B760 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056B765 pop esi
    c.ecx = Pop(c);  // 0056B766 pop ecx
    return Ret(c);  // 0056B767 ret
}

// ScrField_9EAB50E1_LIBEATOR (0056B770): (ent) key 0x9EAB50E1 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_9EAB50E1_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056B770 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0056B774 push esi
    Push(c, c.eax);  // 0056B775 push eax
    CallAt(c, 0x0011DB20, 0x0056B77B);  // 0056B776 call 0x0011DB20
    c.esi = c.eax;  // 0056B77B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B77D add esp, 0x04
    if (c.esi == 0) {  // 0056B782 jnz 0x0056B789
        c.esi = 0x922E94u;  // 0056B784 mov esi, 0x922E94
    }
    Push(c, 0x9EAB50E1u);  // 0056B789 push 0x9EAB50E1
    c.ecx = c.esi;  // 0056B78E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B795);  // 0056B790 call 0x0011DB70
    if (c.eax == 0) {  // 0056B797 jnz 0x0056B7AB
        c.eax = R32(0x922EC0u);  // 0056B799 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056B79E push eax
        Push(c, 0x9EAB50E1u);  // 0056B79F push 0x9EAB50E1
        c.ecx = c.esi;  // 0056B7A4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056B7AB);  // 0056B7A6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056B7AB pop esi
    return Ret(c);  // 0056B7AC ret
}

// ScrField_D8D2AA25_LIBEATOR (0056B7B0): (ent) key 0xD8D2AA25 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_D8D2AA25_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056B7B0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056B7B1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056B7B5 push esi
    Push(c, c.eax);  // 0056B7B6 push eax
    CallAt(c, 0x0011DB20, 0x0056B7BC);  // 0056B7B7 call 0x0011DB20
    c.esi = c.eax;  // 0056B7BC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B7BE add esp, 0x04
    if (c.esi == 0) {  // 0056B7C3 jnz 0x0056B7CA
        c.esi = 0x922E94u;  // 0056B7C5 mov esi, 0x922E94
    }
    Push(c, 0xD8D2AA25u);  // 0056B7CA push 0xD8D2AA25
    c.ecx = c.esi;  // 0056B7CF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B7D6);  // 0056B7D1 call 0x0011DB70
    if (c.eax == 0) {  // 0056B7D8 jnz 0x0056B7F5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056B7DA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0056B7E0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0056B7E4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0056B7E8 push edx
        Push(c, 0xD8D2AA25u);  // 0056B7E9 push 0xD8D2AA25
        c.ecx = c.esi;  // 0056B7EE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056B7F5);  // 0056B7F0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056B7F5 pop esi
    c.ecx = Pop(c);  // 0056B7F6 pop ecx
    return Ret(c);  // 0056B7F7 ret
}

// BroLvl_libeator_EntFlagD8D2AA25 (0056B800): (esi out, ent) *out = whether the entity is valid (the script interface's 0x922214), has a key table (0x11DB20) and the table's entry D8D2AA25 (ScriptKeyTable_Find, else the byte at 0x922ED0) is not 0; out returned (the same code as BroLvl_oran_EntFlag6E4EE086, 0x004705B0, of ORAN)
void BroLvl_libeator_EntFlagD8D2AA25(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0056B800 push edi
    c.edi = R32(c.esp + 0x8u);  // 0056B801 mov edi, [esp+0x08]
    Push(c, c.edi);  // 0056B805 push edi
    CallAt(c, R32(0x922214u), 0x0056B80C);  // 0056B806 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056B80C add esp, 0x04
    if (c.eax != 0) {  // 0056B811 jz 0x0056B820
        Push(c, c.edi);  // 0056B813 push edi
        CallAt(c, 0x0011DB20, 0x0056B819);  // 0056B814 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0056B819 add esp, 0x04
        if (c.eax != 0) goto loc_0056B827;  // 0056B81E jnz 0x0056B827
    }
    W8(c.esi, uint8_t(0x0u));  // 0056B820 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0056B823 mov eax, esi
    c.edi = Pop(c);  // 0056B825 pop edi
    return Ret(c);  // 0056B826 ret
loc_0056B827:
    Push(c, 0xD8D2AA25u);  // 0056B827 push 0xD8D2AA25
    c.ecx = c.eax;  // 0056B82C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0056B833);  // 0056B82E call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056B835 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0056B83B jz 0x0056B84A
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0056B83D mov al, byte ptr [eax]
        SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 0056B841 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056B844 mov byte ptr [esi], al
        c.eax = c.esi;  // 0056B846 mov eax, esi
        c.edi = Pop(c);  // 0056B848 pop edi
        return Ret(c);  // 0056B849 ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0056B84A mov al, cl
    SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 0056B84E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056B851 mov byte ptr [esi], al
    c.eax = c.esi;  // 0056B853 mov eax, esi
    c.edi = Pop(c);  // 0056B855 pop edi
    return Ret(c);  // 0056B856 ret
}

// ScrField_07095844_LIBEATOR (0056B860): (ent) key 0x07095844 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_07095844_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056B860 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0056B864 push esi
    Push(c, c.eax);  // 0056B865 push eax
    CallAt(c, 0x0011DB20, 0x0056B86B);  // 0056B866 call 0x0011DB20
    c.esi = c.eax;  // 0056B86B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B86D add esp, 0x04
    if (c.esi == 0) {  // 0056B872 jnz 0x0056B879
        c.esi = 0x922E94u;  // 0056B874 mov esi, 0x922E94
    }
    Push(c, 0x7095844u);  // 0056B879 push 0x7095844
    c.ecx = c.esi;  // 0056B87E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B885);  // 0056B880 call 0x0011DB70
    if (c.eax == 0) {  // 0056B887 jnz 0x0056B89B
        c.eax = R32(0x922EC0u);  // 0056B889 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056B88E push eax
        Push(c, 0x7095844u);  // 0056B88F push 0x7095844
        c.ecx = c.esi;  // 0056B894 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056B89B);  // 0056B896 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056B89B pop esi
    return Ret(c);  // 0056B89C ret
}

// ScrField_0648B2D0_LIBEATOR (0056B8A0): (ent) key 0x0648B2D0 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_0648B2D0_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056B8A0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0056B8A4 push esi
    Push(c, c.eax);  // 0056B8A5 push eax
    CallAt(c, 0x0011DB20, 0x0056B8AB);  // 0056B8A6 call 0x0011DB20
    c.esi = c.eax;  // 0056B8AB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B8AD add esp, 0x04
    if (c.esi == 0) {  // 0056B8B2 jnz 0x0056B8B9
        c.esi = 0x922E94u;  // 0056B8B4 mov esi, 0x922E94
    }
    Push(c, 0x648B2D0u);  // 0056B8B9 push 0x648B2D0
    c.ecx = c.esi;  // 0056B8BE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B8C5);  // 0056B8C0 call 0x0011DB70
    if (c.eax == 0) {  // 0056B8C7 jnz 0x0056B8DB
        c.eax = R32(0x922EC0u);  // 0056B8C9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056B8CE push eax
        Push(c, 0x648B2D0u);  // 0056B8CF push 0x648B2D0
        c.ecx = c.esi;  // 0056B8D4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056B8DB);  // 0056B8D6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056B8DB pop esi
    return Ret(c);  // 0056B8DC ret
}

// ScrField_98D2A901_LIBEATOR (0056B990): (ent) key 0x98D2A901 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_98D2A901_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056B990 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056B991 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056B995 push esi
    Push(c, c.eax);  // 0056B996 push eax
    CallAt(c, 0x0011DB20, 0x0056B99C);  // 0056B997 call 0x0011DB20
    c.esi = c.eax;  // 0056B99C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056B99E add esp, 0x04
    if (c.esi == 0) {  // 0056B9A3 jnz 0x0056B9AA
        c.esi = 0x922E94u;  // 0056B9A5 mov esi, 0x922E94
    }
    Push(c, 0x98D2A901u);  // 0056B9AA push 0x98D2A901
    c.ecx = c.esi;  // 0056B9AF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056B9B6);  // 0056B9B1 call 0x0011DB70
    if (c.eax == 0) {  // 0056B9B8 jnz 0x0056B9D5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056B9BA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0056B9C0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0056B9C4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0056B9C8 push edx
        Push(c, 0x98D2A901u);  // 0056B9C9 push 0x98D2A901
        c.ecx = c.esi;  // 0056B9CE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056B9D5);  // 0056B9D0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056B9D5 pop esi
    c.ecx = Pop(c);  // 0056B9D6 pop ecx
    return Ret(c);  // 0056B9D7 ret
}

// BroLvl_libeator_EntFlag98D2A901 (0056B9E0): (esi out, ent) *out = whether the entity is valid (the script interface's 0x922214), has a key table (0x11DB20) and the table's entry 98D2A901 (ScriptKeyTable_Find, else the byte at 0x922ED0) is not 0; out returned (the same code as BroLvl_oran_EntFlag6E4EE086, 0x004705B0, of ORAN)
void BroLvl_libeator_EntFlag98D2A901(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0056B9E0 push edi
    c.edi = R32(c.esp + 0x8u);  // 0056B9E1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 0056B9E5 push edi
    CallAt(c, R32(0x922214u), 0x0056B9EC);  // 0056B9E6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056B9EC add esp, 0x04
    if (c.eax != 0) {  // 0056B9F1 jz 0x0056BA00
        Push(c, c.edi);  // 0056B9F3 push edi
        CallAt(c, 0x0011DB20, 0x0056B9F9);  // 0056B9F4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0056B9F9 add esp, 0x04
        if (c.eax != 0) goto loc_0056BA07;  // 0056B9FE jnz 0x0056BA07
    }
    W8(c.esi, uint8_t(0x0u));  // 0056BA00 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0056BA03 mov eax, esi
    c.edi = Pop(c);  // 0056BA05 pop edi
    return Ret(c);  // 0056BA06 ret
loc_0056BA07:
    Push(c, 0x98D2A901u);  // 0056BA07 push 0x98D2A901
    c.ecx = c.eax;  // 0056BA0C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0056BA13);  // 0056BA0E call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056BA15 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0056BA1B jz 0x0056BA2A
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0056BA1D mov al, byte ptr [eax]
        SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 0056BA21 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056BA24 mov byte ptr [esi], al
        c.eax = c.esi;  // 0056BA26 mov eax, esi
        c.edi = Pop(c);  // 0056BA28 pop edi
        return Ret(c);  // 0056BA29 ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0056BA2A mov al, cl
    SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 0056BA2E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056BA31 mov byte ptr [esi], al
    c.eax = c.esi;  // 0056BA33 mov eax, esi
    c.edi = Pop(c);  // 0056BA35 pop edi
    return Ret(c);  // 0056BA36 ret
}

// ScrField_1CC429BB_LIBEATOR (0056BA40): (ent) key 0x1CC429BB of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_1CC429BB_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 0056BA40 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0056BA41 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0056BA45 push esi
    Push(c, c.eax);  // 0056BA46 push eax
    CallAt(c, 0x0011DB20, 0x0056BA4C);  // 0056BA47 call 0x0011DB20
    c.esi = c.eax;  // 0056BA4C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056BA4E add esp, 0x04
    if (c.esi == 0) {  // 0056BA53 jnz 0x0056BA5A
        c.esi = 0x922E94u;  // 0056BA55 mov esi, 0x922E94
    }
    Push(c, 0x1CC429BBu);  // 0056BA5A push 0x1CC429BB
    c.ecx = c.esi;  // 0056BA5F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056BA66);  // 0056BA61 call 0x0011DB70
    if (c.eax == 0) {  // 0056BA68 jnz 0x0056BA85
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056BA6A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0056BA70 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0056BA74 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0056BA78 push edx
        Push(c, 0x1CC429BBu);  // 0056BA79 push 0x1CC429BB
        c.ecx = c.esi;  // 0056BA7E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056BA85);  // 0056BA80 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056BA85 pop esi
    c.ecx = Pop(c);  // 0056BA86 pop ecx
    return Ret(c);  // 0056BA87 ret
}

// BroLvl_libeator_EntFlag1CC429BB (0056BA90): (esi out, ent) *out = whether the entity is valid (the script interface's 0x922214), has a key table (0x11DB20) and the table's entry 1CC429BB (ScriptKeyTable_Find, else the byte at 0x922ED0) is not 0; out returned (the same code as BroLvl_oran_EntFlag6E4EE086, 0x004705B0, of ORAN)
void BroLvl_libeator_EntFlag1CC429BB(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0056BA90 push edi
    c.edi = R32(c.esp + 0x8u);  // 0056BA91 mov edi, [esp+0x08]
    Push(c, c.edi);  // 0056BA95 push edi
    CallAt(c, R32(0x922214u), 0x0056BA9C);  // 0056BA96 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056BA9C add esp, 0x04
    if (c.eax != 0) {  // 0056BAA1 jz 0x0056BAB0
        Push(c, c.edi);  // 0056BAA3 push edi
        CallAt(c, 0x0011DB20, 0x0056BAA9);  // 0056BAA4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0056BAA9 add esp, 0x04
        if (c.eax != 0) goto loc_0056BAB7;  // 0056BAAE jnz 0x0056BAB7
    }
    W8(c.esi, uint8_t(0x0u));  // 0056BAB0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0056BAB3 mov eax, esi
    c.edi = Pop(c);  // 0056BAB5 pop edi
    return Ret(c);  // 0056BAB6 ret
loc_0056BAB7:
    Push(c, 0x1CC429BBu);  // 0056BAB7 push 0x1CC429BB
    c.ecx = c.eax;  // 0056BABC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0056BAC3);  // 0056BABE call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056BAC5 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0056BACB jz 0x0056BADA
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0056BACD mov al, byte ptr [eax]
        SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 0056BAD1 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056BAD4 mov byte ptr [esi], al
        c.eax = c.esi;  // 0056BAD6 mov eax, esi
        c.edi = Pop(c);  // 0056BAD8 pop edi
        return Ret(c);  // 0056BAD9 ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0056BADA mov al, cl
    SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 0056BADE setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056BAE1 mov byte ptr [esi], al
    c.eax = c.esi;  // 0056BAE3 mov eax, esi
    c.edi = Pop(c);  // 0056BAE5 pop edi
    return Ret(c);  // 0056BAE6 ret
}

// ScrField_890B89DE_LIBEATOR (0056BAF0): (ent) key 0x890B89DE of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_890B89DE_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056BAF0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0056BAF4 push esi
    Push(c, c.eax);  // 0056BAF5 push eax
    CallAt(c, 0x0011DB20, 0x0056BAFB);  // 0056BAF6 call 0x0011DB20
    c.esi = c.eax;  // 0056BAFB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056BAFD add esp, 0x04
    if (c.esi == 0) {  // 0056BB02 jnz 0x0056BB09
        c.esi = 0x922E94u;  // 0056BB04 mov esi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 0056BB09 push 0x890B89DE
    c.ecx = c.esi;  // 0056BB0E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056BB15);  // 0056BB10 call 0x0011DB70
    if (c.eax == 0) {  // 0056BB17 jnz 0x0056BB2B
        c.eax = R32(0x922EC0u);  // 0056BB19 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056BB1E push eax
        Push(c, 0x890B89DEu);  // 0056BB1F push 0x890B89DE
        c.ecx = c.esi;  // 0056BB24 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056BB2B);  // 0056BB26 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056BB2B pop esi
    return Ret(c);  // 0056BB2C ret
}

// BroLvl_libeator_GetEntKey6229C1E2 (0056BB30): (ent) the value of key 0x6229C1E2 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_libeator_GetEntKey6229C1E2(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056BB30 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0056BB34 push eax
    CallAt(c, 0x0011DB20, 0x0056BB3A);  // 0056BB35 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0056BB3A add esp, 0x04
    if (c.eax == 0) {  // 0056BB3F jnz 0x0056BB46
        c.eax = 0x922E94u;  // 0056BB41 mov eax, 0x922E94
    }
    Push(c, 0x6229C1E2u);  // 0056BB46 push 0x6229C1E2
    c.ecx = c.eax;  // 0056BB4B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0056BB52);  // 0056BB4D call 0x00458DA0
    return Ret(c);  // 0056BB52 ret
}

// BroLvl_libeator_StartThread567B20 (00574E40): a thread of 0x567B20 on the level object's (0x921E54) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_libeator_StartThread567B20(X86Context& c) {
    c.eax = R32(0x921E54u);  // 00574E40 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00574E47 jz 0x00574E4E
        c.eax = c.eax + 0x4u;  // 00574E49 add eax, 0x04
        goto loc_00574E50;  // 00574E4C jmp 0x00574E50
    }
    c.eax = 0u;  // 00574E4E xor eax, eax
loc_00574E50:
    c.eax = R32(c.eax);  // 00574E50 mov eax, [eax]
    Push(c, c.ecx);  // 00574E52 push ecx
    c.ecx = c.esp;  // 00574E53 mov ecx, esp
    Push(c, 0x567B20u);  // 00574E55 push 0x567B20
    Push(c, 0x0u);  // 00574E5A push 0x00
    Push(c, 0x0u);  // 00574E5C push 0x00
    Push(c, 0x0u);  // 00574E5E push 0x00
    Push(c, 0x0u);  // 00574E60 push 0x00
    W32(c.ecx, c.eax);  // 00574E62 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00574E69);  // 00574E64 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00574E69 add esp, 0x18
    return Ret(c);  // 00574E6C ret
}

// BroLvl_libeator_StartThread567C70 (00574E70): a thread of 0x567C70 on the level object's (0x921E54) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_libeator_StartThread567C70(X86Context& c) {
    c.eax = R32(0x921E54u);  // 00574E70 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00574E77 jz 0x00574E7E
        c.eax = c.eax + 0x4u;  // 00574E79 add eax, 0x04
        goto loc_00574E80;  // 00574E7C jmp 0x00574E80
    }
    c.eax = 0u;  // 00574E7E xor eax, eax
loc_00574E80:
    c.eax = R32(c.eax);  // 00574E80 mov eax, [eax]
    Push(c, c.ecx);  // 00574E82 push ecx
    c.ecx = c.esp;  // 00574E83 mov ecx, esp
    Push(c, 0x567C70u);  // 00574E85 push 0x567C70
    Push(c, 0x0u);  // 00574E8A push 0x00
    Push(c, 0x0u);  // 00574E8C push 0x00
    Push(c, 0x0u);  // 00574E8E push 0x00
    Push(c, 0x0u);  // 00574E90 push 0x00
    W32(c.ecx, c.eax);  // 00574E92 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00574E99);  // 00574E94 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00574E99 add esp, 0x18
    return Ret(c);  // 00574E9C ret
}

// BroLvl_libeator_GetEntKey626BBA27 (00582150): (ent) the value of key 0x626BBA27 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_libeator_GetEntKey626BBA27(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00582150 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00582154 push eax
    CallAt(c, 0x0011DB20, 0x0058215A);  // 00582155 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0058215A add esp, 0x04
    if (c.eax == 0) {  // 0058215F jnz 0x00582166
        c.eax = 0x922E94u;  // 00582161 mov eax, 0x922E94
    }
    Push(c, 0x626BBA27u);  // 00582166 push 0x626BBA27
    c.ecx = c.eax;  // 0058216B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00582172);  // 0058216D call 0x0045CD50
    return Ret(c);  // 00582172 ret
}

// BroLvl_libeator_GetEntKeyF9364BE7 (00582180): (ent) the value of key 0xF9364BE7 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_libeator_GetEntKeyF9364BE7(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00582180 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00582184 push eax
    CallAt(c, 0x0011DB20, 0x0058218A);  // 00582185 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0058218A add esp, 0x04
    if (c.eax == 0) {  // 0058218F jnz 0x00582196
        c.eax = 0x922E94u;  // 00582191 mov eax, 0x922E94
    }
    Push(c, 0xF9364BE7u);  // 00582196 push 0xF9364BE7
    c.ecx = c.eax;  // 0058219B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x005821A2);  // 0058219D call 0x0045CD50
    return Ret(c);  // 005821A2 ret
}

// BroLvl_libeator_LevelApi_Empty74_583530 (00583530): the level callback at +0x74: a tail jump to 0x5798C0 (0x5798C0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_libeator_LevelApi_Empty74_583530(X86Context& c) {
    return Jump(c, 0x005798C0);  // 00583530 jmp 0x005798C0
}

// BroLvl_libeator_LevelApi_Empty74_58E0B0 (0058E0B0): the level callback at +0x74: a tail jump to 0x582670 (0x582670) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_libeator_LevelApi_Empty74_58E0B0(X86Context& c) {
    return Jump(c, 0x00582670);  // 0058E0B0 jmp 0x00582670
}

// BroLvl_libeator_LevelApi_Empty74_598DC0 (00598DC0): the level callback at +0x74: a tail jump to 0x593830 (0x593830) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_libeator_LevelApi_Empty74_598DC0(X86Context& c) {
    return Jump(c, 0x00593830);  // 00598DC0 jmp 0x00593830
}

// BroLvl_libeator_SetVarAccessors (00599CE0): (table) the level variable accessors put in the table's slots +0x14 to +0x50 (0x5B6A30 to 0x5B6F80) (the same code as BroLvl_prologue_SetVarAccessors, 0x004533D0, of PROLOGUE)
void BroLvl_libeator_SetVarAccessors(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00599CE0 mov eax, [esp+0x04]
    W32(c.eax + 0x14u, 0x5B6A30u);  // 00599CE4 mov dword ptr [eax+0x14], 0x5B6A30
    W32(c.eax + 0x18u, 0x5B6AF0u);  // 00599CEB mov dword ptr [eax+0x18], 0x5B6AF0
    W32(c.eax + 0x1Cu, 0x5B6B90u);  // 00599CF2 mov dword ptr [eax+0x1C], 0x5B6B90
    W32(c.eax + 0x20u, 0x5B6BD0u);  // 00599CF9 mov dword ptr [eax+0x20], 0x5B6BD0
    W32(c.eax + 0x24u, 0x5B6C00u);  // 00599D00 mov dword ptr [eax+0x24], 0x5B6C00
    W32(c.eax + 0x28u, 0x5B6C50u);  // 00599D07 mov dword ptr [eax+0x28], 0x5B6C50
    W32(c.eax + 0x2Cu, 0x5B6C80u);  // 00599D0E mov dword ptr [eax+0x2C], 0x5B6C80
    W32(c.eax + 0x30u, 0x5B6CC0u);  // 00599D15 mov dword ptr [eax+0x30], 0x5B6CC0
    W32(c.eax + 0x34u, 0x5B6CF0u);  // 00599D1C mov dword ptr [eax+0x34], 0x5B6CF0
    W32(c.eax + 0x38u, 0x5B6DB0u);  // 00599D23 mov dword ptr [eax+0x38], 0x5B6DB0
    W32(c.eax + 0x3Cu, 0x5B6E50u);  // 00599D2A mov dword ptr [eax+0x3C], 0x5B6E50
    W32(c.eax + 0x40u, 0x5B6E90u);  // 00599D31 mov dword ptr [eax+0x40], 0x5B6E90
    W32(c.eax + 0x44u, 0x5B6EC0u);  // 00599D38 mov dword ptr [eax+0x44], 0x5B6EC0
    W32(c.eax + 0x48u, 0x5B6F10u);  // 00599D3F mov dword ptr [eax+0x48], 0x5B6F10
    W32(c.eax + 0x4Cu, 0x5B6F40u);  // 00599D46 mov dword ptr [eax+0x4C], 0x5B6F40
    W32(c.eax + 0x50u, 0x5B6F80u);  // 00599D4D mov dword ptr [eax+0x50], 0x5B6F80
    return Ret(c);  // 00599D54 ret
}

// BroLvl_libeator_Shutdown (0059D630): the objects at 0x921E5C and 0x921E60, when there are any, deleted (their deleting destructor, flag 1); the words 0x921E54, 0x921E58, 0x921E5C, 0x921E60, 0x922EE0, 0x922EE4, 0x922EF8 and 0x922EFC cleared; the twelve static hash maps destroyed (the section's StaticHashMap_..._CreateOrDestroy_LIBEATOR functions with 1) (the same code as BroLvl_oran_Shutdown, 0x004A6E10, of ORAN)
void BroLvl_libeator_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x921E5Cu);  // 0059D630 mov ecx, [0x00921E5C]
    Push(c, c.esi);  // 0059D636 push esi
    c.esi = 0u;  // 0059D637 xor esi, esi
    if (c.ecx != c.esi) {  // 0059D63B jz 0x0059D643
        c.eax = R32(c.ecx);  // 0059D63D mov eax, [ecx]
        Push(c, 0x1u);  // 0059D63F push 0x01
        CallAt(c, R32(c.eax), 0x0059D643);  // 0059D641 call [eax]
    }
    c.ecx = R32(0x921E60u);  // 0059D643 mov ecx, [0x00921E60]
    ua = c.ecx; ub = c.esi;
    W32(0x921E5Cu, c.esi);  // 0059D64B mov [0x00921E5C], esi
    W32(0x921E54u, c.esi);  // 0059D651 mov [0x00921E54], esi
    W32(0x922EF8u, c.esi);  // 0059D657 mov [0x00922EF8], esi
    W32(0x922EE0u, c.esi);  // 0059D65D mov [0x00922EE0], esi
    if (ua != ub) {  // 0059D663 jz 0x0059D66B
        c.edx = R32(c.ecx);  // 0059D665 mov edx, [ecx]
        Push(c, 0x1u);  // 0059D667 push 0x01
        CallAt(c, R32(c.edx), 0x0059D66B);  // 0059D669 call [edx]
    }
    Push(c, 0x1u);  // 0059D66B push 0x01
    W32(0x921E60u, c.esi);  // 0059D66D mov [0x00921E60], esi
    W32(0x921E58u, c.esi);  // 0059D673 mov [0x00921E58], esi
    W32(0x922EFCu, c.esi);  // 0059D679 mov [0x00922EFC], esi
    W32(0x922EE4u, c.esi);  // 0059D67F mov [0x00922EE4], esi
    CallAt(c, 0x005B64B0, 0x0059D68A);  // 0059D685 call 0x005B64B0
    Push(c, 0x1u);  // 0059D68A push 0x01
    CallAt(c, 0x005B6FB0, 0x0059D691);  // 0059D68C call 0x005B6FB0
    Push(c, 0x1u);  // 0059D691 push 0x01
    CallAt(c, 0x005B7060, 0x0059D698);  // 0059D693 call 0x005B7060
    Push(c, 0x1u);  // 0059D698 push 0x01
    CallAt(c, 0x005B6560, 0x0059D69F);  // 0059D69A call 0x005B6560
    Push(c, 0x1u);  // 0059D69F push 0x01
    CallAt(c, 0x005B6610, 0x0059D6A6);  // 0059D6A1 call 0x005B6610
    Push(c, 0x1u);  // 0059D6A6 push 0x01
    CallAt(c, 0x005B66C0, 0x0059D6AD);  // 0059D6A8 call 0x005B66C0
    Push(c, 0x1u);  // 0059D6AD push 0x01
    CallAt(c, 0x005B6770, 0x0059D6B4);  // 0059D6AF call 0x005B6770
    Push(c, 0x1u);  // 0059D6B4 push 0x01
    CallAt(c, 0x005B7110, 0x0059D6BB);  // 0059D6B6 call 0x005B7110
    Push(c, 0x1u);  // 0059D6BB push 0x01
    CallAt(c, 0x005B6820, 0x0059D6C2);  // 0059D6BD call 0x005B6820
    Push(c, 0x1u);  // 0059D6C2 push 0x01
    CallAt(c, 0x005B71C0, 0x0059D6C9);  // 0059D6C4 call 0x005B71C0
    Push(c, 0x1u);  // 0059D6C9 push 0x01
    CallAt(c, 0x005B68D0, 0x0059D6D0);  // 0059D6CB call 0x005B68D0
    Push(c, 0x1u);  // 0059D6D0 push 0x01
    CallAt(c, 0x005B6980, 0x0059D6D7);  // 0059D6D2 call 0x005B6980
    c.esp = c.esp + 0x30u;  // 0059D6D7 add esp, 0x30
    c.esi = Pop(c);  // 0059D6DA pop esi
    return Ret(c);  // 0059D6DB ret
}

// BroLvl_libeator_LevelApi_Empty74_59FD50 (0059FD50): the level callback at +0x74: a tail jump to 0x59A8D0 (0x59A8D0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_libeator_LevelApi_Empty74_59FD50(X86Context& c) {
    return Jump(c, 0x0059A8D0);  // 0059FD50 jmp 0x0059A8D0
}

// BroLvl_libeator_StartThread5AA0F0 (005ABBB0): a thread of 0x5AA0F0 on the level object's (0x921E54) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_libeator_StartThread5AA0F0(X86Context& c) {
    c.eax = R32(0x921E54u);  // 005ABBB0 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005ABBB7 jz 0x005ABBBE
        c.eax = c.eax + 0x4u;  // 005ABBB9 add eax, 0x04
        goto loc_005ABBC0;  // 005ABBBC jmp 0x005ABBC0
    }
    c.eax = 0u;  // 005ABBBE xor eax, eax
loc_005ABBC0:
    c.eax = R32(c.eax);  // 005ABBC0 mov eax, [eax]
    Push(c, c.ecx);  // 005ABBC2 push ecx
    c.ecx = c.esp;  // 005ABBC3 mov ecx, esp
    Push(c, 0x5AA0F0u);  // 005ABBC5 push 0x5AA0F0
    Push(c, 0x0u);  // 005ABBCA push 0x00
    Push(c, 0x0u);  // 005ABBCC push 0x00
    Push(c, 0x0u);  // 005ABBCE push 0x00
    Push(c, 0x0u);  // 005ABBD0 push 0x00
    W32(c.ecx, c.eax);  // 005ABBD2 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x005ABBD9);  // 005ABBD4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005ABBD9 add esp, 0x18
    return Ret(c);  // 005ABBDC ret
}

// std_fill_u32_LIBEATOR (005B4200): (first, last, value*) each word from first up to last set to *value; returns last (the same code as std_fill_u32_PROLOGUE, 0x00458F40, of PROLOGUE)
void std_fill_u32_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 005B4200 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 005B4204 mov ecx, [esp+0x08]
    if (c.eax == c.ecx) goto loc_005B421D;  // 005B420A jz 0x005B421D
    c.edx = R32(c.esp + 0xCu);  // 005B420C mov edx, [esp+0x0C]
    Push(c, c.esi);  // 005B4210 push esi
loc_005B4211:
    c.esi = R32(c.edx);  // 005B4211 mov esi, [edx]
    W32(c.eax, c.esi);  // 005B4213 mov [eax], esi
    c.eax = c.eax + 0x4u;  // 005B4215 add eax, 0x04
    if (c.eax != c.ecx) goto loc_005B4211;  // 005B421A jnz 0x005B4211
    c.esi = Pop(c);  // 005B421C pop esi
loc_005B421D:
    return Ret(c);  // 005B421D ret
}

// BroLvl_libeator_SetVtable7F48C4 (005B4220): (ecx object) its vtable set to 0x7F48C4 (the same code as BroLvl_prologue_SetVtable7F48C4, 0x00458FC0, of PROLOGUE)
void BroLvl_libeator_SetVtable7F48C4(X86Context& c) {
    W32(c.ecx, 0x7F48C4u);  // 005B4220 mov dword ptr [ecx], 0x7F48C4
    return Ret(c);  // 005B4226 ret
}

// AeThreadFunctor4_ent_u_str_u_LIBEATOR_Ctor (005B4260): constructs a script functor (entity, word, string, word): vtable 0x805448, the function and arguments stored, the string copied (ScriptString_Copy) (ret 0x14) (the same code as AeThreadFunctor4_ent_u_str_u_ORAN_Ctor, 0x004AFC10, of ORAN)
void AeThreadFunctor4_ent_u_str_u_LIBEATOR_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B4260 push 0xFFFFFFFF
    Push(c, 0x34DFE8u);  // 005B4262 push 0x34DFE8
    c.eax = R32(c.fs_base);  // 005B4267 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B426D push eax
    W32(c.fs_base, c.esp);  // 005B426E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B4275 push ecx
    Push(c, c.esi);  // 005B4276 push esi
    c.esi = c.ecx;  // 005B4277 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 005B4279 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 005B427D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 005B4281 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 005B4285 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 005B4288 mov eax, [esp+0x20]
    W32(c.esi, 0x805448u);  // 005B428C mov dword ptr [esi], 0x805448
    c.edx = R32(c.ecx);  // 005B4292 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 005B4294 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 005B4297 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 005B4299 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 005B429D mov [esi+0x0C], ecx
    Push(c, c.edx);  // 005B42A0 push edx
    c.ecx = c.esi + 0x10u;  // 005B42A1 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 005B42A4 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x005B42B1);  // 005B42AC call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 005B42B1 mov eax, [esp+0x28]
    c.ecx = R32(c.eax);  // 005B42B5 mov ecx, [eax]
    W32(c.esi + 0x14u, c.ecx);  // 005B42B7 mov [esi+0x14], ecx
    c.ecx = R32(c.esp + 0x8u);  // 005B42BA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 005B42BE mov eax, esi
    c.esi = Pop(c);  // 005B42C0 pop esi
    W32(c.fs_base, c.ecx);  // 005B42C1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B42C8 add esp, 0x10
    return Ret(c, 0x14);  // 005B42CB ret 0x14
}

// Scr_StartThread_ent_str_f_f_LIBEATOR (005B4690): (ent, body, arguments...) a thread functor (vtable 0x805448, built by 0x5B4260) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005B4690 push 0xFFFFFFFF
    Push(c, 0x34DF8Bu);  // 005B4692 push 0x34DF8B
    c.eax = R32(c.fs_base);  // 005B4697 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B469D push eax
    W32(c.fs_base, c.esp);  // 005B469E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B46A5 push ecx
    Push(c, 0x18u);  // 005B46A6 push 0x18
    CallAt(c, R32(0x922928u), 0x005B46AE);  // 005B46A8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B46AE add esp, 0x04
    W32(c.esp, c.eax);  // 005B46B1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 005B46B6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 005B46BE jz 0x005B46E2
        c.ecx = R32(c.esp + 0x34u);  // 005B46C0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 005B46C4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 005B46C8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 005B46C9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 005B46CD push edx
        Push(c, c.ecx);  // 005B46CE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 005B46CF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 005B46D3 lea edx, [esp+0x34]
        Push(c, c.edx);  // 005B46D7 push edx
        Push(c, c.ecx);  // 005B46D8 push ecx
        c.ecx = c.eax;  // 005B46D9 mov ecx, eax
        CallAt(c, 0x005B4260, 0x005B46E0);  // 005B46DB call 0x005B4260
        goto loc_005B46E4;  // 005B46E0 jmp 0x005B46E4
    }
    c.eax = 0u;  // 005B46E2 xor eax, eax
loc_005B46E4:
    c.edx = R32(c.esp + 0x14u);  // 005B46E4 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 005B46E8 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 005B46EC push edx
    c.edx = R32(c.esp + 0x20u);  // 005B46ED mov edx, [esp+0x20]
    Push(c, c.eax);  // 005B46F1 push eax
    c.eax = R32(c.esp + 0x30u);  // 005B46F2 mov eax, [esp+0x30]
    Push(c, c.eax);  // 005B46F6 push eax
    c.eax = R32(c.esp + 0x24u);  // 005B46F7 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 005B46FB push ecx
    Push(c, c.edx);  // 005B46FC push edx
    Push(c, c.eax);  // 005B46FD push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005B46FE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x005B470C);  // 005B4706 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 005B470C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 005B4710 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 005B4717 add esp, 0x28
    return Ret(c);  // 005B471A ret
}

// std_copy_backward_u32_LIBEATOR (005B4A10): (first, last, dest_end) the words of first..last copied backwards to end at dest_end; returns the destination's start (the same code as std_copy_backward_u32_PROLOGUE, 0x0045BCA0, of PROLOGUE)
void std_copy_backward_u32_LIBEATOR(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 005B4A10 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 005B4A14 mov edx, [esp+0x04]
    ua = c.edx; ub = c.ecx;
    c.eax = R32(c.esp + 0xCu);  // 005B4A1A mov eax, [esp+0x0C]
    if (ua == ub) goto loc_005B4A31;  // 005B4A1E jz 0x005B4A31
    Push(c, c.esi);  // 005B4A20 push esi
loc_005B4A21:
    c.esi = R32(c.ecx - 0x4u);  // 005B4A21 mov esi, [ecx-0x04]
    c.ecx = c.ecx - 0x4u;  // 005B4A24 sub ecx, 0x04
    c.eax = c.eax - 0x4u;  // 005B4A27 sub eax, 0x04
    ua = c.ecx; ub = c.edx;
    W32(c.eax, c.esi);  // 005B4A2C mov [eax], esi
    if (ua != ub) goto loc_005B4A21;  // 005B4A2E jnz 0x005B4A21
    c.esi = Pop(c);  // 005B4A30 pop esi
loc_005B4A31:
    return Ret(c);  // 005B4A31 ret
}

// BroLvl_libeator_DeletingDtor7F48C4 (005B4A60): (ecx object, flags; ret 4) its vtable set back to 0x7F48C4 (0x5B4220) and the object freed (Scr_Free) when flags bit 0 is set; returns the object (the same code as BroLvl_prologue_DeletingDtor7F48C4, 0x0045BDA0, of PROLOGUE)
void BroLvl_libeator_DeletingDtor7F48C4(X86Context& c) {
    Push(c, c.esi);  // 005B4A60 push esi
    c.esi = c.ecx;  // 005B4A61 mov esi, ecx
    CallAt(c, 0x005B4220, 0x005B4A68);  // 005B4A63 call 0x005B4220
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 005B4A6D jz 0x005B4A78
        Push(c, c.esi);  // 005B4A6F push esi
        CallAt(c, 0x002F5E10, 0x005B4A75);  // 005B4A70 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005B4A75 add esp, 0x04
    }
    c.eax = c.esi;  // 005B4A78 mov eax, esi
    c.esi = Pop(c);  // 005B4A7A pop esi
    return Ret(c, 0x4);  // 005B4A7B ret 0x04
}

// AeThreadFunctor_LIBEATOR_DeletingDtor (005B4A80): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_LIBEATOR_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 005B4A80 push esi
    c.esi = c.ecx;  // 005B4A81 mov esi, ecx
    CallAt(c, 0x005B4B10, 0x005B4A88);  // 005B4A83 call 0x005B4B10
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 005B4A8D jz 0x005B4A99
        Push(c, c.esi);  // 005B4A8F push esi
        CallAt(c, R32(0x92292Cu), 0x005B4A96);  // 005B4A90 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 005B4A96 add esp, 0x04
    }
    c.eax = c.esi;  // 005B4A99 mov eax, esi
    c.esi = Pop(c);  // 005B4A9B pop esi
    return Ret(c, 0x4);  // 005B4A9C ret 0x04
}

// AeThreadFunctor_LIBEATOR_DeletingDtor_5B4AA0 (005B4AA0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_LIBEATOR_DeletingDtor_5B4AA0(X86Context& c) {
    Push(c, c.esi);  // 005B4AA0 push esi
    c.esi = c.ecx;  // 005B4AA1 mov esi, ecx
    CallAt(c, 0x005B4AC0, 0x005B4AA8);  // 005B4AA3 call 0x005B4AC0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 005B4AAD jz 0x005B4AB9
        Push(c, c.esi);  // 005B4AAF push esi
        CallAt(c, R32(0x92292Cu), 0x005B4AB6);  // 005B4AB0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 005B4AB6 add esp, 0x04
    }
    c.eax = c.esi;  // 005B4AB9 mov eax, esi
    c.esi = Pop(c);  // 005B4ABB pop esi
    return Ret(c, 0x4);  // 005B4ABC ret 0x04
}

// BroLvl_libeator_Dtor_String10 (005B4AC0): (ecx object) the script string at +0x10 released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_String10, 0x0045C060, of PROLOGUE)
void BroLvl_libeator_Dtor_String10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B4AC0 push 0xFFFFFFFF
    Push(c, 0x34DFE8u);  // 005B4AC2 push 0x34DFE8
    c.eax = R32(c.fs_base);  // 005B4AC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B4ACD push eax
    W32(c.fs_base, c.esp);  // 005B4ACE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B4AD5 push ecx
    Push(c, c.esi);  // 005B4AD6 push esi
    c.esi = c.ecx;  // 005B4AD7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 005B4AD9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x10u;  // 005B4ADD lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0x0u);  // 005B4AE0 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x005B4AED);  // 005B4AE8 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005B4AED mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 005B4AF1 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 005B4AF7 pop esi
    W32(c.fs_base, c.ecx);  // 005B4AF8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B4AFF add esp, 0x10
    return Ret(c);  // 005B4B02 ret
}

// BroLvl_libeator_SetVtable7F48D4 (005B4B10): (ecx object) its vtable set to 0x7F48D4 (the same code as BroLvl_prologue_SetVtable7F48C4, 0x00458FC0, of PROLOGUE)
void BroLvl_libeator_SetVtable7F48D4(X86Context& c) {
    W32(c.ecx, 0x7F48D4u);  // 005B4B10 mov dword ptr [ecx], 0x7F48D4
    return Ret(c);  // 005B4B16 ret
}

// std_uninitialized_copy_u32_LIBEATOR (005B4BA0): (first, last, dest) the words of first..last copied to dest, a word written only while dest is not null; returns the end of the destination (the same code as std_uninitialized_copy_u32_PROLOGUE, 0x0045C990, of PROLOGUE)
void std_uninitialized_copy_u32_LIBEATOR(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 005B4BA0 mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0x8u);  // 005B4BA4 mov edx, [esp+0x08]
    ua = c.ecx; ub = c.edx;
    c.eax = R32(c.esp + 0xCu);  // 005B4BAA mov eax, [esp+0x0C]
    if (ua == ub) goto loc_005B4BC4;  // 005B4BAE jz 0x005B4BC4
    Push(c, c.esi);  // 005B4BB0 push esi
loc_005B4BB1:
    if (c.eax != 0) {  // 005B4BB3 jz 0x005B4BB9
        c.esi = R32(c.ecx);  // 005B4BB5 mov esi, [ecx]
        W32(c.eax, c.esi);  // 005B4BB7 mov [eax], esi
    }
    c.ecx = c.ecx + 0x4u;  // 005B4BB9 add ecx, 0x04
    c.eax = c.eax + 0x4u;  // 005B4BBC add eax, 0x04
    if (c.ecx != c.edx) goto loc_005B4BB1;  // 005B4BC1 jnz 0x005B4BB1
    c.esi = Pop(c);  // 005B4BC3 pop esi
loc_005B4BC4:
    return Ret(c);  // 005B4BC4 ret
}

// BroLvl_libeator_NewListHead34 (005B4BE0): a 0x34-byte block from Scr_Alloc (align 4) whose first two words point at itself (an empty list head); each written only when its address is not 0 (the same code as BroLvl_prologue_NewListHead34, 0x0045CA80, of PROLOGUE)
void BroLvl_libeator_NewListHead34(X86Context& c) {
    Push(c, 0x4u);  // 005B4BE0 push 0x04
    Push(c, 0x34u);  // 005B4BE2 push 0x34
    CallAt(c, 0x002FB3D0, 0x005B4BE9);  // 005B4BE4 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 005B4BE9 add esp, 0x08
    if (c.eax != 0) {  // 005B4BEE jz 0x005B4BF2
        W32(c.eax, c.eax);  // 005B4BF0 mov [eax], eax
    }
    c.ecx = c.eax + 0x4u;  // 005B4BF2 lea ecx, [eax+0x04]
    if (c.ecx != 0) {  // 005B4BF7 jz 0x005B4BFB
        W32(c.ecx, c.eax);  // 005B4BF9 mov [ecx], eax
    }
    return Ret(c);  // 005B4BFB ret
}

// BroLvl_libeator_List_Erase (005B4C00): (ecx list; result, node; ret 8) node unlinked from the list and freed (Scr_Free) and the count (+8) lowered, unless node is the list head (+4); *result = node's next; returns result (the same code as BroLvl_prologue_List_Erase, 0x0045D440, of PROLOGUE)
void BroLvl_libeator_List_Erase(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 005B4C00 mov eax, [esp+0x08]
    Push(c, c.esi);  // 005B4C04 push esi
    c.esi = c.ecx;  // 005B4C05 mov esi, ecx
    ua = c.eax; ub = R32(c.esi + 0x4u);
    Push(c, c.edi);  // 005B4C0A push edi
    c.edi = R32(c.eax);  // 005B4C0B mov edi, [eax]
    if (ua != ub) {  // 005B4C0D jz 0x005B4C2E
        c.ecx = R32(c.eax + 0x4u);  // 005B4C0F mov ecx, [eax+0x04]
        c.edx = R32(c.eax);  // 005B4C12 mov edx, [eax]
        W32(c.ecx, c.edx);  // 005B4C14 mov [ecx], edx
        c.ecx = R32(c.eax);  // 005B4C16 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 005B4C18 mov edx, [eax+0x04]
        Push(c, c.eax);  // 005B4C1B push eax
        W32(c.ecx + 0x4u, c.edx);  // 005B4C1C mov [ecx+0x04], edx
        CallAt(c, 0x002F5E10, 0x005B4C24);  // 005B4C1F call 0x002F5E10
        c.eax = R32(c.esi + 0x8u);  // 005B4C24 mov eax, [esi+0x08]
        c.esp = c.esp + 0x4u;  // 005B4C27 add esp, 0x04
        c.eax = c.eax - 1u;  // 005B4C2A dec eax
        W32(c.esi + 0x8u, c.eax);  // 005B4C2B mov [esi+0x08], eax
    }
    c.eax = R32(c.esp + 0xCu);  // 005B4C2E mov eax, [esp+0x0C]
    W32(c.eax, c.edi);  // 005B4C32 mov [eax], edi
    c.edi = Pop(c);  // 005B4C34 pop edi
    c.esi = Pop(c);  // 005B4C35 pop esi
    return Ret(c, 0x8);  // 005B4C36 ret 0x08
}

// std_list_Clear_Plain_LIBEATOR (005B4C40): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node freed (0x2F5E10), walking until the head comes round (the same code as std_list_Clear_Plain_PROLOGUE, 0x0045CA00, of PROLOGUE)
void std_list_Clear_Plain_LIBEATOR(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 005B4C40 push esi
    c.esi = c.ecx;  // 005B4C41 mov esi, ecx
    c.ecx = R32(c.esi + 0x4u);  // 005B4C43 mov ecx, [esi+0x04]
    c.eax = R32(c.ecx);  // 005B4C46 mov eax, [ecx]
    W32(c.ecx, c.ecx);  // 005B4C48 mov [ecx], ecx
    c.ecx = R32(c.esi + 0x4u);  // 005B4C4A mov ecx, [esi+0x04]
    W32(c.ecx + 0x4u, c.ecx);  // 005B4C4D mov [ecx+0x04], ecx
    ua = c.eax; ub = R32(c.esi + 0x4u);
    W32(c.esi + 0x8u, 0x0u);  // 005B4C53 mov dword ptr [esi+0x08], 0x00
    if (ua == ub) goto loc_005B4C75;  // 005B4C5A jz 0x005B4C75
    Push(c, c.edi);  // 005B4C5C push edi
    c.ecx = c.ecx;  // 005B4C5D lea ecx, [ecx]
loc_005B4C60:
    c.edi = R32(c.eax);  // 005B4C60 mov edi, [eax]
    Push(c, c.eax);  // 005B4C62 push eax
    CallAt(c, 0x002F5E10, 0x005B4C68);  // 005B4C63 call 0x002F5E10
    c.ecx = R32(c.esi + 0x4u);  // 005B4C68 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x4u;  // 005B4C6B add esp, 0x04
    ua = c.edi; ub = c.ecx;
    c.eax = c.edi;  // 005B4C70 mov eax, edi
    if (ua != ub) goto loc_005B4C60;  // 005B4C72 jnz 0x005B4C60
    c.edi = Pop(c);  // 005B4C74 pop edi
loc_005B4C75:
    c.esi = Pop(c);  // 005B4C75 pop esi
    return Ret(c);  // 005B4C76 ret
}

// BroLvl_libeator_NewListHead10 (005B4C80): a 0x10-byte block from Scr_Alloc (align 4) whose first two words point at itself (an empty list head); each written only when its address is not 0 (the same code as BroLvl_prologue_NewListHead10, 0x0045CA60, of PROLOGUE)
void BroLvl_libeator_NewListHead10(X86Context& c) {
    Push(c, 0x4u);  // 005B4C80 push 0x04
    Push(c, 0x10u);  // 005B4C82 push 0x10
    CallAt(c, 0x002FB3D0, 0x005B4C89);  // 005B4C84 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 005B4C89 add esp, 0x08
    if (c.eax != 0) {  // 005B4C8E jz 0x005B4C92
        W32(c.eax, c.eax);  // 005B4C90 mov [eax], eax
    }
    c.ecx = c.eax + 0x4u;  // 005B4C92 lea ecx, [eax+0x04]
    if (c.ecx != 0) {  // 005B4C97 jz 0x005B4C9B
        W32(c.ecx, c.eax);  // 005B4C99 mov [ecx], eax
    }
    return Ret(c);  // 005B4C9B ret
}

// BroLvl_libeator_NewPairNode (005B4CA0): (a, b, pair*; ret 0xC) a 0x10-byte node from Scr_Alloc (align 4) holding a, b and the two words of the pair, or 0 (the same code as BroLvl_prologue_NewPairNode, 0x0045CAA0, of PROLOGUE)
void BroLvl_libeator_NewPairNode(X86Context& c) {
    Push(c, 0x4u);  // 005B4CA0 push 0x04
    Push(c, 0x10u);  // 005B4CA2 push 0x10
    CallAt(c, 0x002FB3D0, 0x005B4CA9);  // 005B4CA4 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 005B4CA9 add esp, 0x08
    if (c.eax != 0) {  // 005B4CAE jz 0x005B4CCC
        c.ecx = R32(c.esp + 0x4u);  // 005B4CB0 mov ecx, [esp+0x04]
        c.edx = R32(c.esp + 0x8u);  // 005B4CB4 mov edx, [esp+0x08]
        W32(c.eax, c.ecx);  // 005B4CB8 mov [eax], ecx
        c.ecx = R32(c.esp + 0xCu);  // 005B4CBA mov ecx, [esp+0x0C]
        W32(c.eax + 0x4u, c.edx);  // 005B4CBE mov [eax+0x04], edx
        c.edx = R32(c.ecx);  // 005B4CC1 mov edx, [ecx]
        W32(c.eax + 0x8u, c.edx);  // 005B4CC3 mov [eax+0x08], edx
        c.ecx = R32(c.ecx + 0x4u);  // 005B4CC6 mov ecx, [ecx+0x04]
        W32(c.eax + 0xCu, c.ecx);  // 005B4CC9 mov [eax+0x0C], ecx
    }
    return Ret(c, 0xC);  // 005B4CCC ret 0x0C
}

// BroLvl_libeator_DynArray_At_Resize (005B4D70): (ecx array, i; ret 4) the address of element i, the array first grown to i+1 (capacity i+4, DynArray_Resize) when i is not below its count (+8) (the same code as BroLvl_prologue_DynArray_At_Resize, 0x0045CB70, of PROLOGUE)
void BroLvl_libeator_DynArray_At_Resize(X86Context& c) {
    Push(c, c.esi);  // 005B4D70 push esi
    c.esi = c.ecx;  // 005B4D71 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 005B4D73 mov eax, [esi+0x08]
    Push(c, c.edi);  // 005B4D76 push edi
    c.edi = R32(c.esp + 0xCu);  // 005B4D77 mov edi, [esp+0x0C]
    if (c.edi >= c.eax) {  // 005B4D7D jb 0x005B4D8E
        c.ecx = c.edi + 0x4u;  // 005B4D7F lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 005B4D82 push ecx
        c.edx = c.edi + 0x1u;  // 005B4D83 lea edx, [edi+0x01]
        Push(c, c.edx);  // 005B4D86 push edx
        c.ecx = c.esi;  // 005B4D87 mov ecx, esi
        CallAt(c, 0x005B4B20, 0x005B4D8E);  // 005B4D89 call 0x005B4B20
    }
    c.eax = R32(c.esi);  // 005B4D8E mov eax, [esi]
    c.eax = c.eax + c.edi * 4;  // 005B4D90 lea eax, [eax+edi*4]
    c.edi = Pop(c);  // 005B4D93 pop edi
    c.esi = Pop(c);  // 005B4D94 pop esi
    return Ret(c, 0x4);  // 005B4D95 ret 0x04
}

// std_uninitialized_fill_n_u32_LIBEATOR (005B4E20): (dest, n, value*) n words from dest set to *value, a word written only while dest is not null (the same code as std_uninitialized_fill_n_u32_PROLOGUE, 0x0045D6E0, of PROLOGUE)
void std_uninitialized_fill_n_u32_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 005B4E20 mov eax, [esp+0x08]
    if (int32_t(c.eax) == 0) goto loc_005B4E42;  // 005B4E26 jbe 0x005B4E42
    c.edx = R32(c.esp + 0xCu);  // 005B4E28 mov edx, [esp+0x0C]
    c.ecx = c.eax;  // 005B4E2C mov ecx, eax
    c.eax = R32(c.esp + 0x4u);  // 005B4E2E mov eax, [esp+0x04]
    Push(c, c.esi);  // 005B4E32 push esi
loc_005B4E33:
    if (c.eax != 0) {  // 005B4E35 jz 0x005B4E3B
        c.esi = R32(c.edx);  // 005B4E37 mov esi, [edx]
        W32(c.eax, c.esi);  // 005B4E39 mov [eax], esi
    }
    c.eax = c.eax + 0x4u;  // 005B4E3B add eax, 0x04
    c.ecx = c.ecx - 1u;  // 005B4E3E dec ecx
    if (c.ecx != 0) goto loc_005B4E33;  // 005B4E3F jnz 0x005B4E33
    c.esi = Pop(c);  // 005B4E41 pop esi
loc_005B4E42:
    return Ret(c);  // 005B4E42 ret
}

// BroLvl_libeator_UninitFillN (005B4F10): (first, n, value; ret 0xC) std_UninitializedFillN4_PROLOGUE (first, n, value, ecx, value) and first + n*4 returned (the same code as BroLvl_prologue_UninitFillN, 0x0045E5D0, of PROLOGUE)
void BroLvl_libeator_UninitFillN(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 005B4F10 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 005B4F14 push esi
    c.esi = R32(c.esp + 0xCu);  // 005B4F15 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 005B4F19 push edi
    c.edi = R32(c.esp + 0xCu);  // 005B4F1A mov edi, [esp+0x0C]
    Push(c, c.eax);  // 005B4F1E push eax
    Push(c, c.ecx);  // 005B4F1F push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 005B4F20 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005B4F24 push ecx
    Push(c, c.esi);  // 005B4F25 push esi
    Push(c, c.edi);  // 005B4F26 push edi
    CallAt(c, 0x005B4E20, 0x005B4F2C);  // 005B4F27 call 0x005B4E20
    c.esp = c.esp + 0x14u;  // 005B4F2C add esp, 0x14
    c.eax = c.edi + c.esi * 4;  // 005B4F2F lea eax, [edi+esi*4]
    c.edi = Pop(c);  // 005B4F32 pop edi
    c.esi = Pop(c);  // 005B4F33 pop esi
    return Ret(c, 0xC);  // 005B4F34 ret 0x0C
}

// PtrVector_Erase_LIBEATOR (005B4F40): (ecx vector, out*, first, last; ret 0xC) erase: the words from last to the end (+8) moved down to first and the end set after them; *out = first; returns out (the same code as PtrVector_Erase_PROLOGUE, 0x0045E9D0, of PROLOGUE)
void PtrVector_Erase_LIBEATOR(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);  // 005B4F40 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 005B4F44 push edi
    c.edi = R32(c.esp + 0xCu);  // 005B4F45 mov edi, [esp+0x0C]
    if (c.edi == c.eax) goto loc_005B4F6B;  // 005B4F4B jz 0x005B4F6B
    Push(c, c.esi);  // 005B4F4D push esi
    c.esi = R32(c.ecx + 0x8u);  // 005B4F4E mov esi, [ecx+0x08]
    ua = c.eax; ub = c.esi;
    c.edx = c.edi;  // 005B4F53 mov edx, edi
    if (ua == ub) goto loc_005B4F67;  // 005B4F55 jz 0x005B4F67
    Push(c, c.ebx);  // 005B4F57 push ebx
loc_005B4F58:
    c.ebx = R32(c.eax);  // 005B4F58 mov ebx, [eax]
    W32(c.edx, c.ebx);  // 005B4F5A mov [edx], ebx
    c.eax = c.eax + 0x4u;  // 005B4F5C add eax, 0x04
    c.edx = c.edx + 0x4u;  // 005B4F5F add edx, 0x04
    if (c.eax != c.esi) goto loc_005B4F58;  // 005B4F64 jnz 0x005B4F58
    c.ebx = Pop(c);  // 005B4F66 pop ebx
loc_005B4F67:
    W32(c.ecx + 0x8u, c.edx);  // 005B4F67 mov [ecx+0x08], edx
    c.esi = Pop(c);  // 005B4F6A pop esi
loc_005B4F6B:
    c.eax = R32(c.esp + 0x8u);  // 005B4F6B mov eax, [esp+0x08]
    W32(c.eax, c.edi);  // 005B4F6F mov [eax], edi
    c.edi = Pop(c);  // 005B4F71 pop edi
    return Ret(c, 0xC);  // 005B4F72 ret 0x0C
}

// BroLvl_libeator_DynArray_Clear (005B4F80): (ecx array) its data (+4) freed (Scr_Free) when not 0, and +4, +8 and +0xC set to 0 (the same code as BroLvl_prologue_DynArray_Clear, 0x0045E780, of PROLOGUE)
void BroLvl_libeator_DynArray_Clear(X86Context& c) {
    Push(c, c.esi);  // 005B4F80 push esi
    c.esi = c.ecx;  // 005B4F81 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 005B4F83 mov eax, [esi+0x04]
    if (c.eax != 0) {  // 005B4F88 jz 0x005B4F93
        Push(c, c.eax);  // 005B4F8A push eax
        CallAt(c, 0x002F5E10, 0x005B4F90);  // 005B4F8B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005B4F90 add esp, 0x04
    }
    W32(c.esi + 0x4u, 0x0u);  // 005B4F93 mov dword ptr [esi+0x04], 0x00
    W32(c.esi + 0x8u, 0x0u);  // 005B4F9A mov dword ptr [esi+0x08], 0x00
    W32(c.esi + 0xCu, 0x0u);  // 005B4FA1 mov dword ptr [esi+0x0C], 0x00
    c.esi = Pop(c);  // 005B4FA8 pop esi
    return Ret(c);  // 005B4FA9 ret
}

// HashMap_Dtor_LIBEATOR (005B5020): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x0045e540) and the list head freed (an SEH frame) (the same code as HashMap_Dtor_PROLOGUE, 0x0045EBE0, of PROLOGUE)
void HashMap_Dtor_LIBEATOR(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005B5020 push 0xFFFFFFFF
    Push(c, 0x34E02Bu);  // 005B5022 push 0x34E02B
    c.eax = R32(c.fs_base);  // 005B5027 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B502D push eax
    W32(c.fs_base, c.esp);  // 005B502E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B5035 push ecx
    Push(c, c.esi);  // 005B5036 push esi
    c.esi = c.ecx;  // 005B5037 mov esi, ecx
    Push(c, c.edi);  // 005B5039 push edi
    W32(c.esp + 0x8u, c.esi);  // 005B503A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 005B503E mov eax, [esi+0x14]
    c.edi = 0u;  // 005B5041 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 005B5045 mov [esp+0x14], edi
    if (ua != ub) {  // 005B5049 jz 0x005B5054
        Push(c, c.eax);  // 005B504B push eax
        CallAt(c, 0x002F5E10, 0x005B5051);  // 005B504C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005B5051 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 005B5054 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 005B5057 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 005B505A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 005B505D add esi, 0x04
    c.ecx = c.esi;  // 005B5060 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005B5062 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x005B4C40, 0x005B506F);  // 005B506A call 0x005B4C40
    c.eax = R32(c.esi + 0x4u);  // 005B506F mov eax, [esi+0x04]
    Push(c, c.eax);  // 005B5072 push eax
    CallAt(c, 0x002F5E10, 0x005B5078);  // 005B5073 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 005B5078 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 005B507C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 005B507F mov [esi+0x04], edi
    c.edi = Pop(c);  // 005B5082 pop edi
    c.esi = Pop(c);  // 005B5083 pop esi
    W32(c.fs_base, c.ecx);  // 005B5084 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B508B add esp, 0x10
    return Ret(c);  // 005B508E ret
}

// std_list_IncSize_LIBEATOR (005B5090): (ecx list; n; ret 4) the size (+8) raised by n; when it would pass 0x05D1745D a length_error "list<T> too long" (0x831848, std_exception_CtorString) is thrown (_CxxThrowException) (an SEH frame) (the same code as std_list_IncSize_PROLOGUE, 0x0045EAD0, of PROLOGUE)
void std_list_IncSize_LIBEATOR(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005B5090 mov eax, fs:[0x00000000]
    c.edx = R32(c.esp + 0x4u);  // 005B5096 mov edx, [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 005B509A push 0xFFFFFFFF
    Push(c, 0x34E068u);  // 005B509C push 0x34E068
    Push(c, c.eax);  // 005B50A1 push eax
    W32(c.fs_base, c.esp);  // 005B50A2 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x8u);  // 005B50A9 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x44u;  // 005B50AC sub esp, 0x44
    Push(c, c.esi);  // 005B50AF push esi
    c.esi = 0x5D1745Du;  // 005B50B0 mov esi, 0x5D1745D
    c.esi = c.esi - c.eax;  // 005B50B5 sub esi, eax
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 005B50B9 pop esi
    if (ua < ub) {  // 005B50BA jnb 0x005B510D
        Push(c, 0x10u);  // 005B50BC push 0x10
        Push(c, 0x831848u);  // 005B50BE push 0x831848
        c.ecx = c.esp + 0x8u;  // 005B50C3 lea ecx, [esp+0x08]
        W32(c.esp + 0x20u, 0xFu);  // 005B50C7 mov dword ptr [esp+0x20], 0x0F
        W32(c.esp + 0x1Cu, 0x0u);  // 005B50CF mov dword ptr [esp+0x1C], 0x00
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 005B50D7 mov byte ptr [esp+0x0C], 0x00
        CallAt(c, 0x00015920, 0x005B50E1);  // 005B50DC call 0x00015920
        c.eax = c.esp;  // 005B50E1 lea eax, [esp]
        Push(c, c.eax);  // 005B50E4 push eax
        c.ecx = c.esp + 0x20u;  // 005B50E5 lea ecx, [esp+0x20]
        W32(c.esp + 0x50u, 0x0u);  // 005B50E9 mov dword ptr [esp+0x50], 0x00
        CallAt(c, 0x00013D90, 0x005B50F6);  // 005B50F1 call 0x00013D90
        Push(c, 0x895AF4u);  // 005B50F6 push 0x895AF4
        c.ecx = c.esp + 0x20u;  // 005B50FB lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 005B50FF push ecx
        W32(c.esp + 0x24u, 0x7F7784u);  // 005B5100 mov dword ptr [esp+0x24], 0x7F7784
        CallAt(c, 0x001F2302, 0x005B510D);  // 005B5108 call 0x001F2302
    }
    c.eax = c.eax + c.edx;  // 005B510D add eax, edx
    W32(c.ecx + 0x8u, c.eax);  // 005B510F mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x44u);  // 005B5112 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 005B5116 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 005B511D add esp, 0x50
    return Ret(c, 0x4);  // 005B5120 ret 0x04
}

// std_list_IncSize_LIBEATOR_5B5380 (005B5380): (ecx list; n; ret 4) the size (+8) raised by n; when it would pass 0x1FFFFFFF a length_error "list<T> too long" (0x831848, std_exception_CtorString) is thrown (_CxxThrowException) (an SEH frame) (the same code as std_list_IncSize_PROLOGUE, 0x0045EAD0, of PROLOGUE)
void std_list_IncSize_LIBEATOR_5B5380(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005B5380 mov eax, fs:[0x00000000]
    c.edx = R32(c.esp + 0x4u);  // 005B5386 mov edx, [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 005B538A push 0xFFFFFFFF
    Push(c, 0x34E068u);  // 005B538C push 0x34E068
    Push(c, c.eax);  // 005B5391 push eax
    W32(c.fs_base, c.esp);  // 005B5392 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x8u);  // 005B5399 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x44u;  // 005B539C sub esp, 0x44
    Push(c, c.esi);  // 005B539F push esi
    c.esi = 0x1FFFFFFFu;  // 005B53A0 mov esi, 0x1FFFFFFF
    c.esi = c.esi - c.eax;  // 005B53A5 sub esi, eax
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 005B53A9 pop esi
    if (ua < ub) {  // 005B53AA jnb 0x005B53FD
        Push(c, 0x10u);  // 005B53AC push 0x10
        Push(c, 0x831848u);  // 005B53AE push 0x831848
        c.ecx = c.esp + 0x8u;  // 005B53B3 lea ecx, [esp+0x08]
        W32(c.esp + 0x20u, 0xFu);  // 005B53B7 mov dword ptr [esp+0x20], 0x0F
        W32(c.esp + 0x1Cu, 0x0u);  // 005B53BF mov dword ptr [esp+0x1C], 0x00
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 005B53C7 mov byte ptr [esp+0x0C], 0x00
        CallAt(c, 0x00015920, 0x005B53D1);  // 005B53CC call 0x00015920
        c.eax = c.esp;  // 005B53D1 lea eax, [esp]
        Push(c, c.eax);  // 005B53D4 push eax
        c.ecx = c.esp + 0x20u;  // 005B53D5 lea ecx, [esp+0x20]
        W32(c.esp + 0x50u, 0x0u);  // 005B53D9 mov dword ptr [esp+0x50], 0x00
        CallAt(c, 0x00013D90, 0x005B53E6);  // 005B53E1 call 0x00013D90
        Push(c, 0x895AF4u);  // 005B53E6 push 0x895AF4
        c.ecx = c.esp + 0x20u;  // 005B53EB lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 005B53EF push ecx
        W32(c.esp + 0x24u, 0x7F7784u);  // 005B53F0 mov dword ptr [esp+0x24], 0x7F7784
        CallAt(c, 0x001F2302, 0x005B53FD);  // 005B53F8 call 0x001F2302
    }
    c.eax = c.eax + c.edx;  // 005B53FD add eax, edx
    W32(c.ecx + 0x8u, c.eax);  // 005B53FF mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x44u);  // 005B5402 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 005B5406 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 005B540D add esp, 0x50
    return Ret(c, 0x4);  // 005B5410 ret 0x04
}

// std_vector_Buy4_LIBEATOR (005B5420): (ecx vector; n; ret 4) the vector's three words zeroed; for n not 0 a block of n words from Scr_Alloc (align 4; std_vector_Xlen_PROLOGUE first when n is above 0x3FFFFFFF) set as begin, end and end of storage at +4, +8, +0xC; al 1, or 0 when n is 0 (the same code as std_vector_Buy4_PROLOGUE, 0x0045F150, of PROLOGUE)
void std_vector_Buy4_LIBEATOR(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 005B5420 mov eax, [esp+0x04]
    Push(c, c.esi);  // 005B5424 push esi
    c.esi = c.ecx;  // 005B5425 mov esi, ecx
    c.ecx = 0u;  // 005B5427 xor ecx, ecx
    ua = c.eax; ub = c.ecx;
    W32(c.esi + 0x4u, c.ecx);  // 005B542B mov [esi+0x04], ecx
    W32(c.esi + 0x8u, c.ecx);  // 005B542E mov [esi+0x08], ecx
    W32(c.esi + 0xCu, c.ecx);  // 005B5431 mov [esi+0x0C], ecx
    if (ua == ub) {  // 005B5434 jnz 0x005B543C
        SetLow8(c.eax, 0u);  // 005B5436 xor al, al
        c.esi = Pop(c);  // 005B5438 pop esi
        return Ret(c, 0x4);  // 005B5439 ret 0x04
    }
    if (c.eax > 0x3FFFFFFFu) {  // 005B5441 jbe 0x005B544A
        c.ecx = c.esi;  // 005B5443 mov ecx, esi
        CallAt(c, 0x005B4FB0, 0x005B544A);  // 005B5445 call 0x005B4FB0
    }
    Push(c, c.edi);  // 005B544A push edi
    c.edi = c.eax * 4;  // 005B544B lea edi, [eax*4]
    Push(c, 0x4u);  // 005B5452 push 0x04
    Push(c, c.edi);  // 005B5454 push edi
    CallAt(c, 0x002FB3D0, 0x005B545A);  // 005B5455 call 0x002FB3D0
    c.edi = c.edi + c.eax;  // 005B545A add edi, eax
    c.esp = c.esp + 0x8u;  // 005B545C add esp, 0x08
    W32(c.esi + 0xCu, c.edi);  // 005B545F mov [esi+0x0C], edi
    W32(c.esi + 0x4u, c.eax);  // 005B5462 mov [esi+0x04], eax
    W32(c.esi + 0x8u, c.eax);  // 005B5465 mov [esi+0x08], eax
    c.edi = Pop(c);  // 005B5468 pop edi
    SetLow8(c.eax, 0x1u);  // 005B5469 mov al, 0x01
    c.esi = Pop(c);  // 005B546B pop esi
    return Ret(c, 0x4);  // 005B546C ret 0x04
}

// WordVector_Resize_LIBEATOR (005B54A0): (ecx vector {?, begin, end}, n, value; ret 8) resize: a size under n grown by n-size copies of value at the end (0x5B5130); a size over n cut back to n (0x5B4F40) (the same code as WordVector_Resize_PROLOGUE, 0x0045F250, of PROLOGUE)
void WordVector_Resize_LIBEATOR(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x4u);  // 005B54A0 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 005B54A5 jnz 0x005B54AB
        c.eax = 0u;  // 005B54A7 xor eax, eax
        goto loc_005B54B3;  // 005B54A9 jmp 0x005B54B3
    }
    c.eax = R32(c.ecx + 0x8u);  // 005B54AB mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 005B54AE sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 005B54B0 sar eax, 0x02
loc_005B54B3:
    Push(c, c.esi);  // 005B54B3 push esi
    c.esi = R32(c.esp + 0x8u);  // 005B54B4 mov esi, [esp+0x08]
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 005B54BA push edi
    if (ua >= ub) goto loc_005B54E3;  // 005B54BB jnb 0x005B54E3
    if (c.edx == 0) {  // 005B54BF jnz 0x005B54C5
        c.eax = 0u;  // 005B54C1 xor eax, eax
        goto loc_005B54CD;  // 005B54C3 jmp 0x005B54CD
    }
    c.eax = R32(c.ecx + 0x8u);  // 005B54C5 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 005B54C8 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 005B54CA sar eax, 0x02
loc_005B54CD:
    c.edx = R32(c.ecx + 0x8u);  // 005B54CD mov edx, [ecx+0x08]
    c.edi = c.esp + 0x10u;  // 005B54D0 lea edi, [esp+0x10]
    Push(c, c.edi);  // 005B54D4 push edi
    c.esi = c.esi - c.eax;  // 005B54D5 sub esi, eax
    Push(c, c.esi);  // 005B54D7 push esi
    Push(c, c.edx);  // 005B54D8 push edx
    CallAt(c, 0x005B5130, 0x005B54DE);  // 005B54D9 call 0x005B5130
    c.edi = Pop(c);  // 005B54DE pop edi
    c.esi = Pop(c);  // 005B54DF pop esi
    return Ret(c, 0x8);  // 005B54E0 ret 0x08
loc_005B54E3:
    if (c.edx == 0) goto loc_005B5504;  // 005B54E5 jz 0x005B5504
    c.edi = R32(c.ecx + 0x8u);  // 005B54E7 mov edi, [ecx+0x08]
    c.eax = c.edi;  // 005B54EA mov eax, edi
    c.eax = c.eax - c.edx;  // 005B54EC sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 005B54EE sar eax, 0x02
    if (c.esi >= c.eax) goto loc_005B5504;  // 005B54F3 jnb 0x005B5504
    c.eax = c.edx + c.esi * 4;  // 005B54F5 lea eax, [edx+esi*4]
    Push(c, c.edi);  // 005B54F8 push edi
    Push(c, c.eax);  // 005B54F9 push eax
    c.eax = c.esp + 0x14u;  // 005B54FA lea eax, [esp+0x14]
    Push(c, c.eax);  // 005B54FE push eax
    CallAt(c, 0x005B4F40, 0x005B5504);  // 005B54FF call 0x005B4F40
loc_005B5504:
    c.edi = Pop(c);  // 005B5504 pop edi
    c.esi = Pop(c);  // 005B5505 pop esi
    return Ret(c, 0x8);  // 005B5506 ret 0x08
}

// std_vector_ConstructN4_LIBEATOR (005B5510): (ecx vector; n, value*; ret 8) storage for n words bought (0x5B5420) and, when there is any, filled with *value (std_UninitializedFillN4_PROLOGUE), the end (+8) set past the last (an exception frame on ebp) (the same code as std_vector_ConstructN4_PROLOGUE, 0x0045F2C0, of PROLOGUE)
void std_vector_ConstructN4_LIBEATOR(X86Context& c) {
    Push(c, c.ebp);  // 005B5510 push ebp
    c.ebp = c.esp;  // 005B5511 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 005B5513 push 0xFFFFFFFF
    Push(c, 0x34E0B0u);  // 005B5515 push 0x34E0B0
    c.eax = R32(c.fs_base);  // 005B551A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B5520 push eax
    W32(c.fs_base, c.esp);  // 005B5521 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005B5528 sub esp, 0x08
    Push(c, c.ebx);  // 005B552B push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 005B552C mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 005B552F push esi
    Push(c, c.edi);  // 005B5530 push edi
    W32(c.ebp - 0x10u, c.esp);  // 005B5531 mov [ebp-0x10], esp
    c.esi = c.ecx;  // 005B5534 mov esi, ecx
    Push(c, c.ebx);  // 005B5536 push ebx
    W32(c.ebp - 0x14u, c.esi);  // 005B5537 mov [ebp-0x14], esi
    CallAt(c, 0x005B5420, 0x005B553F);  // 005B553A call 0x005B5420
    if ((c.eax & 0xFF) != 0) {  // 005B5541 jz 0x005B5566
        c.eax = R32(c.ebp + 0x8u);  // 005B5543 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 005B5546 mov ecx, [ebp+0x0C]
        c.edi = R32(c.esi + 0x4u);  // 005B5549 mov edi, [esi+0x04]
        Push(c, c.eax);  // 005B554C push eax
        Push(c, c.esi);  // 005B554D push esi
        Push(c, c.ecx);  // 005B554E push ecx
        Push(c, c.ebx);  // 005B554F push ebx
        Push(c, c.edi);  // 005B5550 push edi
        W32(c.ebp - 0x4u, 0x0u);  // 005B5551 mov dword ptr [ebp-0x04], 0x00
        CallAt(c, 0x005B4E20, 0x005B555D);  // 005B5558 call 0x005B4E20
        c.edx = c.edi + c.ebx * 4;  // 005B555D lea edx, [edi+ebx*4]
        c.esp = c.esp + 0x14u;  // 005B5560 add esp, 0x14
        W32(c.esi + 0x8u, c.edx);  // 005B5563 mov [esi+0x08], edx
    }
    c.ecx = R32(c.ebp - 0xCu);  // 005B5566 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 005B5569 pop edi
    c.esi = Pop(c);  // 005B556A pop esi
    W32(c.fs_base, c.ecx);  // 005B556B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005B5572 pop ebx
    c.esp = c.ebp;  // 005B5573 mov esp, ebp
    c.ebp = Pop(c);  // 005B5575 pop ebp
    return Ret(c, 0x8);  // 005B5576 ret 0x08
}

// BroLvl_libeator_ReleaseStringC (005B5590): (ecx object) the script string at +0xC released (tail jump to ScriptString_Release) (the same code as BroLvl_prologue_ReleaseStringC, 0x0045A370, of PROLOGUE)
void BroLvl_libeator_ReleaseStringC(X86Context& c) {
    c.ecx = c.ecx + 0xCu;  // 005B5590 add ecx, 0x0C
    return Jump(c, 0x005B5020);  // 005B5593 jmp 0x005B5020
}

// BroLvl_libeator_ReleaseStringC_5B55A0 (005B55A0): (ecx object) the script string at +0xC released (tail jump to ScriptString_Release) (the same code as BroLvl_prologue_ReleaseStringC, 0x0045A370, of PROLOGUE)
void BroLvl_libeator_ReleaseStringC_5B55A0(X86Context& c) {
    c.ecx = c.ecx + 0xCu;  // 005B55A0 add ecx, 0x0C
    return Jump(c, 0x0045EBE0);  // 005B55A3 jmp 0x0045EBE0
}

// std_list_InsertRange_LIBEATOR_5B55B0 (005B55B0): (ecx list, where, first, last, ?; ret 0x10) each node from first up to last: a new node holding its value (+8) linked before where (0x5B4CA0), the size raised (0x5B5380) and the links fixed, in an SEH try frame (the same code as std_list_InsertRange_PROLOGUE_45F490, 0x0045F490, of PROLOGUE)
void std_list_InsertRange_LIBEATOR_5B55B0(X86Context& c) {
    Push(c, c.ebp);  // 005B55B0 push ebp
    c.ebp = c.esp;  // 005B55B1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 005B55B3 push 0xFFFFFFFF
    Push(c, 0x34E0C0u);  // 005B55B5 push 0x34E0C0
    c.eax = R32(c.fs_base);  // 005B55BA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B55C0 push eax
    W32(c.fs_base, c.esp);  // 005B55C1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005B55C8 sub esp, 0x0C
    Push(c, c.ebx);  // 005B55CB push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 005B55CC mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 005B55CF push esi
    c.esi = R32(c.ebp + 0xCu);  // 005B55D0 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 005B55D3 push edi
    W32(c.ebp - 0x10u, c.esp);  // 005B55D4 mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.ecx);  // 005B55D7 mov [ebp-0x14], ecx
    W32(c.ebp - 0x18u, c.esi);  // 005B55DA mov [ebp-0x18], esi
    W32(c.ebp - 0x4u, 0x0u);  // 005B55DD mov dword ptr [ebp-0x04], 0x00
loc_005B55E4:
    if (c.esi != R32(c.ebp + 0x10u)) {  // 005B55E7 jz 0x005B5643
        c.ecx = R32(c.ebp - 0x14u);  // 005B55E9 mov ecx, [ebp-0x14]
        c.eax = c.esi + 0x8u;  // 005B55EC lea eax, [esi+0x08]
        Push(c, c.eax);  // 005B55EF push eax
        c.eax = R32(c.ebx + 0x4u);  // 005B55F0 mov eax, [ebx+0x04]
        Push(c, c.eax);  // 005B55F3 push eax
        Push(c, c.ebx);  // 005B55F4 push ebx
        CallAt(c, 0x005B4CA0, 0x005B55FA);  // 005B55F5 call 0x005B4CA0
        c.ecx = R32(c.ebp - 0x14u);  // 005B55FA mov ecx, [ebp-0x14]
        Push(c, 0x1u);  // 005B55FD push 0x01
        c.edi = c.eax;  // 005B55FF mov edi, eax
        CallAt(c, 0x005B5380, 0x005B5606);  // 005B5601 call 0x005B5380
        W32(c.ebx + 0x4u, c.edi);  // 005B5606 mov [ebx+0x04], edi
        c.ecx = R32(c.edi + 0x4u);  // 005B5609 mov ecx, [edi+0x04]
        W32(c.ecx, c.edi);  // 005B560C mov [ecx], edi
        c.esi = R32(c.esi);  // 005B560E mov esi, [esi]
        W32(c.ebp + 0xCu, c.esi);  // 005B5610 mov [ebp+0x0C], esi
        goto loc_005B55E4;  // 005B5613 jmp 0x005B55E4
    }
    c.ecx = R32(c.ebp - 0xCu);  // 005B5643 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 005B5646 pop edi
    c.esi = Pop(c);  // 005B5647 pop esi
    W32(c.fs_base, c.ecx);  // 005B5648 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005B564F pop ebx
    c.esp = c.ebp;  // 005B5650 mov esp, ebp
    c.ebp = Pop(c);  // 005B5652 pop ebp
    return Ret(c, 0x10);  // 005B5653 ret 0x10
}

// HashMap_Ctor_LIBEATOR (005B5660): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (0x5B5510), +0x20 and +0x24 set to 1 (an SEH frame); returns the map (the same code as HashMap_Ctor_PROLOGUE, 0x0045F8B0, of PROLOGUE)
void HashMap_Ctor_LIBEATOR(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B5660 push 0xFFFFFFFF
    Push(c, 0x34E02Bu);  // 005B5662 push 0x34E02B
    c.eax = R32(c.fs_base);  // 005B5667 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B566D push eax
    W32(c.fs_base, c.esp);  // 005B566E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B5675 push ecx
    c.eax = R32(c.esp + 0x14u);  // 005B5676 mov eax, [esp+0x14]
    Push(c, c.esi);  // 005B567A push esi
    c.esi = c.ecx;  // 005B567B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005B567D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 005B567F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 005B5680 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 005B5682 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 005B5685 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 005B5687 mov [esp+0x08], esi
    CallAt(c, 0x005B4C80, 0x005B5690);  // 005B568B call 0x005B4C80
    W32(c.edi + 0x4u, c.eax);  // 005B5690 mov [edi+0x04], eax
    c.eax = 0u;  // 005B5693 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 005B5695 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 005B5698 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 005B569B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 005B569F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005B56A3 push eax
    Push(c, 0x9u);  // 005B56A4 push 0x09
    c.ecx = c.esi + 0x10u;  // 005B56A6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 005B56A9 mov [esp+0x24], edx
    CallAt(c, 0x005B5510, 0x005B56B2);  // 005B56AD call 0x005B5510
    c.ecx = R32(c.esp + 0xCu);  // 005B56B2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 005B56B6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 005B56BB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 005B56BE mov [esi+0x24], eax
    c.edi = Pop(c);  // 005B56C1 pop edi
    c.eax = c.esi;  // 005B56C2 mov eax, esi
    c.esi = Pop(c);  // 005B56C4 pop esi
    W32(c.fs_base, c.ecx);  // 005B56C5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B56CC add esp, 0x10
    return Ret(c, 0x8);  // 005B56CF ret 0x08
}

// HashMap_CopyCtor_LIBEATOR (005B5A40): (ecx map, src; ret 4) the traits byte copied from src, a node list head (NewListHead10), size and buckets zeroed, then HashMap_CopyFrom_PROLOGUE from src (an SEH frame); returns the map (the same code as HashMap_CopyCtor_PROLOGUE, 0x0045FF30, of PROLOGUE)
void HashMap_CopyCtor_LIBEATOR(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B5A40 push 0xFFFFFFFF
    Push(c, 0x34E0F6u);  // 005B5A42 push 0x34E0F6
    c.eax = R32(c.fs_base);  // 005B5A47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B5A4D push eax
    W32(c.fs_base, c.esp);  // 005B5A4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B5A55 push ecx
    Push(c, c.ebx);  // 005B5A56 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 005B5A57 mov ebx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 005B5A5B mov al, byte ptr [ebx]
    Push(c, c.esi);  // 005B5A5D push esi
    c.esi = c.ecx;  // 005B5A5E mov esi, ecx
    Push(c, c.edi);  // 005B5A60 push edi
    c.edi = c.esi + 0x4u;  // 005B5A61 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 005B5A64 mov ecx, edi
    W32(c.esp + 0xCu, c.esi);  // 005B5A66 mov [esp+0x0C], esi
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 005B5A6A mov byte ptr [esi], al
    CallAt(c, 0x005B4C80, 0x005B5A71);  // 005B5A6C call 0x005B4C80
    W32(c.edi + 0x4u, c.eax);  // 005B5A71 mov [edi+0x04], eax
    c.eax = 0u;  // 005B5A74 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 005B5A76 mov [edi+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 005B5A79 mov [esp+0x18], eax
    W32(c.esi + 0x14u, c.eax);  // 005B5A7D mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 005B5A80 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 005B5A83 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 005B5A86 push ebx
    c.ecx = c.esi;  // 005B5A87 mov ecx, esi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 005B5A89 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x005B56E0, 0x005B5A93);  // 005B5A8E call 0x005B56E0
    c.ecx = R32(c.esp + 0x10u);  // 005B5A93 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 005B5A97 pop edi
    c.eax = c.esi;  // 005B5A98 mov eax, esi
    c.esi = Pop(c);  // 005B5A9A pop esi
    c.ebx = Pop(c);  // 005B5A9B pop ebx
    W32(c.fs_base, c.ecx);  // 005B5A9C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B5AA3 add esp, 0x10
    return Ret(c, 0x4);  // 005B5AA6 ret 0x04
}

// std_list_Clear_LIBEATOR_5B5AB0 (005B5AB0): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (0x5B5590) and the node freed (0x2F5E10), walking until the head comes round (the same code as std_list_Clear_PROLOGUE_45E540, 0x0045E540, of PROLOGUE)
void std_list_Clear_LIBEATOR_5B5AB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 005B5AB0 push esi
    Push(c, c.edi);  // 005B5AB1 push edi
    c.edi = c.ecx;  // 005B5AB2 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 005B5AB4 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 005B5AB7 mov esi, [eax]
    W32(c.eax, c.eax);  // 005B5AB9 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 005B5ABB mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 005B5ABE mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 005B5AC4 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_005B5AEC;  // 005B5ACB jz 0x005B5AEC
    Push(c, c.ebx);  // 005B5ACD push ebx
    c.edi = c.edi;  // 005B5ACE mov edi, edi
loc_005B5AD0:
    c.ebx = R32(c.esi);  // 005B5AD0 mov ebx, [esi]
    c.ecx = c.esi;  // 005B5AD2 mov ecx, esi
    CallAt(c, 0x005B5590, 0x005B5AD9);  // 005B5AD4 call 0x005B5590
    Push(c, c.esi);  // 005B5AD9 push esi
    CallAt(c, 0x002F5E10, 0x005B5ADF);  // 005B5ADA call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 005B5ADF mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 005B5AE2 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 005B5AE7 mov esi, ebx
    if (ua != ub) goto loc_005B5AD0;  // 005B5AE9 jnz 0x005B5AD0
    c.ebx = Pop(c);  // 005B5AEB pop ebx
loc_005B5AEC:
    c.edi = Pop(c);  // 005B5AEC pop edi
    c.esi = Pop(c);  // 005B5AED pop esi
    return Ret(c);  // 005B5AEE ret
}

// std_list_Clear_LIBEATOR_5B5AF0 (005B5AF0): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (0x5B55A0) and the node freed (0x2F5E10), walking until the head comes round (the same code as std_list_Clear_PROLOGUE_45E540, 0x0045E540, of PROLOGUE)
void std_list_Clear_LIBEATOR_5B5AF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 005B5AF0 push esi
    Push(c, c.edi);  // 005B5AF1 push edi
    c.edi = c.ecx;  // 005B5AF2 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 005B5AF4 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 005B5AF7 mov esi, [eax]
    W32(c.eax, c.eax);  // 005B5AF9 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 005B5AFB mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 005B5AFE mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 005B5B04 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_005B5B2C;  // 005B5B0B jz 0x005B5B2C
    Push(c, c.ebx);  // 005B5B0D push ebx
    c.edi = c.edi;  // 005B5B0E mov edi, edi
loc_005B5B10:
    c.ebx = R32(c.esi);  // 005B5B10 mov ebx, [esi]
    c.ecx = c.esi;  // 005B5B12 mov ecx, esi
    CallAt(c, 0x005B55A0, 0x005B5B19);  // 005B5B14 call 0x005B55A0
    Push(c, c.esi);  // 005B5B19 push esi
    CallAt(c, 0x002F5E10, 0x005B5B1F);  // 005B5B1A call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 005B5B1F mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 005B5B22 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 005B5B27 mov esi, ebx
    if (ua != ub) goto loc_005B5B10;  // 005B5B29 jnz 0x005B5B10
    c.ebx = Pop(c);  // 005B5B2B pop ebx
loc_005B5B2C:
    c.edi = Pop(c);  // 005B5B2C pop edi
    c.esi = Pop(c);  // 005B5B2D pop esi
    return Ret(c);  // 005B5B2E ret
}

// std_list_BuyNodeHashMap_LIBEATOR_5B5B70 (005B5B70): (next, prev, pair*; ret 0xC) a 0x34-byte list node allocated (0x2FB3D0, in an SEH frame); when it is not null: next and prev stored, the key word copied to +8 and the hash map value copy-built at +0xC from pair+4 (0x5B5A40); returns the node (the same code as std_list_BuyNodeHashMap_PROLOGUE_461510, 0x00461510, of PROLOGUE)
void std_list_BuyNodeHashMap_LIBEATOR_5B5B70(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 005B5B70 push ebp
    c.ebp = c.esp;  // 005B5B71 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 005B5B73 push 0xFFFFFFFF
    Push(c, 0x34E111u);  // 005B5B75 push 0x34E111
    c.eax = R32(c.fs_base);  // 005B5B7A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B5B80 push eax
    W32(c.fs_base, c.esp);  // 005B5B81 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005B5B88 sub esp, 0x0C
    Push(c, c.ebx);  // 005B5B8B push ebx
    Push(c, c.esi);  // 005B5B8C push esi
    Push(c, c.edi);  // 005B5B8D push edi
    W32(c.ebp - 0x10u, c.esp);  // 005B5B8E mov [ebp-0x10], esp
    Push(c, 0x4u);  // 005B5B91 push 0x04
    Push(c, 0x34u);  // 005B5B93 push 0x34
    CallAt(c, 0x002FB3D0, 0x005B5B9A);  // 005B5B95 call 0x002FB3D0
    c.esi = c.eax;  // 005B5B9A mov esi, eax
    c.esp = c.esp + 0x8u;  // 005B5B9C add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 005B5B9F mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 005B5BA2 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 005B5BA9 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 005B5BAE mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 005B5BB2 jz 0x005B5BD3
        c.eax = R32(c.ebp + 0x8u);  // 005B5BB4 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 005B5BB7 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 005B5BBA mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 005B5BBC mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 005B5BBF mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 005B5BC2 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 005B5BC4 add eax, 0x04
        c.ecx = c.esi + 0xCu;  // 005B5BC7 lea ecx, [esi+0x0C]
        Push(c, c.eax);  // 005B5BCA push eax
        W32(c.esi + 0x8u, c.edx);  // 005B5BCB mov [esi+0x08], edx
        CallAt(c, 0x005B5A40, 0x005B5BD3);  // 005B5BCE call 0x005B5A40
    }
    c.ecx = R32(c.ebp - 0xCu);  // 005B5BD3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 005B5BD6 pop edi
    c.eax = c.esi;  // 005B5BD7 mov eax, esi
    c.esi = Pop(c);  // 005B5BD9 pop esi
    W32(c.fs_base, c.ecx);  // 005B5BDA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005B5BE1 pop ebx
    c.esp = c.ebp;  // 005B5BE2 mov esp, ebp
    c.ebp = Pop(c);  // 005B5BE4 pop ebp
    return Ret(c, 0xC);  // 005B5BE5 ret 0x0C
}

// std_list_BuyNodeHashMap_LIBEATOR_5B5C00 (005B5C00): (next, prev, pair*; ret 0xC) a 0x34-byte list node allocated (0x2FB3D0, in an SEH frame); when it is not null: next and prev stored, the key word copied to +8 and the hash map value copy-built at +0xC from pair+4 (0x460DB0); returns the node (the same code as std_list_BuyNodeHashMap_PROLOGUE_461510, 0x00461510, of PROLOGUE)
void std_list_BuyNodeHashMap_LIBEATOR_5B5C00(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 005B5C00 push ebp
    c.ebp = c.esp;  // 005B5C01 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 005B5C03 push 0xFFFFFFFF
    Push(c, 0x34E131u);  // 005B5C05 push 0x34E131
    c.eax = R32(c.fs_base);  // 005B5C0A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B5C10 push eax
    W32(c.fs_base, c.esp);  // 005B5C11 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005B5C18 sub esp, 0x0C
    Push(c, c.ebx);  // 005B5C1B push ebx
    Push(c, c.esi);  // 005B5C1C push esi
    Push(c, c.edi);  // 005B5C1D push edi
    W32(c.ebp - 0x10u, c.esp);  // 005B5C1E mov [ebp-0x10], esp
    Push(c, 0x4u);  // 005B5C21 push 0x04
    Push(c, 0x34u);  // 005B5C23 push 0x34
    CallAt(c, 0x002FB3D0, 0x005B5C2A);  // 005B5C25 call 0x002FB3D0
    c.esi = c.eax;  // 005B5C2A mov esi, eax
    c.esp = c.esp + 0x8u;  // 005B5C2C add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 005B5C2F mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 005B5C32 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 005B5C39 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 005B5C3E mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 005B5C42 jz 0x005B5C63
        c.eax = R32(c.ebp + 0x8u);  // 005B5C44 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 005B5C47 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 005B5C4A mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 005B5C4C mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 005B5C4F mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 005B5C52 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 005B5C54 add eax, 0x04
        c.ecx = c.esi + 0xCu;  // 005B5C57 lea ecx, [esi+0x0C]
        Push(c, c.eax);  // 005B5C5A push eax
        W32(c.esi + 0x8u, c.edx);  // 005B5C5B mov [esi+0x08], edx
        CallAt(c, 0x00460DB0, 0x005B5C63);  // 005B5C5E call 0x00460DB0
    }
    c.ecx = R32(c.ebp - 0xCu);  // 005B5C63 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 005B5C66 pop edi
    c.eax = c.esi;  // 005B5C67 mov eax, esi
    c.esi = Pop(c);  // 005B5C69 pop esi
    W32(c.fs_base, c.ecx);  // 005B5C6A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005B5C71 pop ebx
    c.esp = c.ebp;  // 005B5C72 mov esp, ebp
    c.ebp = Pop(c);  // 005B5C74 pop ebp
    return Ret(c, 0xC);  // 005B5C75 ret 0x0C
}

// HashMap_Dtor_LIBEATOR_5B5C90 (005B5C90): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x0045e540) and the list head freed (an SEH frame) (the same code as HashMap_Dtor_PROLOGUE, 0x0045EBE0, of PROLOGUE)
void HashMap_Dtor_LIBEATOR_5B5C90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005B5C90 push 0xFFFFFFFF
    Push(c, 0x34E14Bu);  // 005B5C92 push 0x34E14B
    c.eax = R32(c.fs_base);  // 005B5C97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B5C9D push eax
    W32(c.fs_base, c.esp);  // 005B5C9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B5CA5 push ecx
    Push(c, c.esi);  // 005B5CA6 push esi
    c.esi = c.ecx;  // 005B5CA7 mov esi, ecx
    Push(c, c.edi);  // 005B5CA9 push edi
    W32(c.esp + 0x8u, c.esi);  // 005B5CAA mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 005B5CAE mov eax, [esi+0x14]
    c.edi = 0u;  // 005B5CB1 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 005B5CB5 mov [esp+0x14], edi
    if (ua != ub) {  // 005B5CB9 jz 0x005B5CC4
        Push(c, c.eax);  // 005B5CBB push eax
        CallAt(c, 0x002F5E10, 0x005B5CC1);  // 005B5CBC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005B5CC1 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 005B5CC4 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 005B5CC7 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 005B5CCA mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 005B5CCD add esi, 0x04
    c.ecx = c.esi;  // 005B5CD0 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005B5CD2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x005B5AB0, 0x005B5CDF);  // 005B5CDA call 0x005B5AB0
    c.eax = R32(c.esi + 0x4u);  // 005B5CDF mov eax, [esi+0x04]
    Push(c, c.eax);  // 005B5CE2 push eax
    CallAt(c, 0x002F5E10, 0x005B5CE8);  // 005B5CE3 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 005B5CE8 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 005B5CEC add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 005B5CEF mov [esi+0x04], edi
    c.edi = Pop(c);  // 005B5CF2 pop edi
    c.esi = Pop(c);  // 005B5CF3 pop esi
    W32(c.fs_base, c.ecx);  // 005B5CF4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B5CFB add esp, 0x10
    return Ret(c);  // 005B5CFE ret
}

// HashMap_Dtor_LIBEATOR_5B5D00 (005B5D00): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x0045e540) and the list head freed (an SEH frame) (the same code as HashMap_Dtor_PROLOGUE, 0x0045EBE0, of PROLOGUE)
void HashMap_Dtor_LIBEATOR_5B5D00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005B5D00 push 0xFFFFFFFF
    Push(c, 0x34E16Bu);  // 005B5D02 push 0x34E16B
    c.eax = R32(c.fs_base);  // 005B5D07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B5D0D push eax
    W32(c.fs_base, c.esp);  // 005B5D0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B5D15 push ecx
    Push(c, c.esi);  // 005B5D16 push esi
    c.esi = c.ecx;  // 005B5D17 mov esi, ecx
    Push(c, c.edi);  // 005B5D19 push edi
    W32(c.esp + 0x8u, c.esi);  // 005B5D1A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 005B5D1E mov eax, [esi+0x14]
    c.edi = 0u;  // 005B5D21 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 005B5D25 mov [esp+0x14], edi
    if (ua != ub) {  // 005B5D29 jz 0x005B5D34
        Push(c, c.eax);  // 005B5D2B push eax
        CallAt(c, 0x002F5E10, 0x005B5D31);  // 005B5D2C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005B5D31 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 005B5D34 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 005B5D37 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 005B5D3A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 005B5D3D add esi, 0x04
    c.ecx = c.esi;  // 005B5D40 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005B5D42 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x005B5AF0, 0x005B5D4F);  // 005B5D4A call 0x005B5AF0
    c.eax = R32(c.esi + 0x4u);  // 005B5D4F mov eax, [esi+0x04]
    Push(c, c.eax);  // 005B5D52 push eax
    CallAt(c, 0x002F5E10, 0x005B5D58);  // 005B5D53 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 005B5D58 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 005B5D5C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 005B5D5F mov [esi+0x04], edi
    c.edi = Pop(c);  // 005B5D62 pop edi
    c.esi = Pop(c);  // 005B5D63 pop esi
    W32(c.fs_base, c.ecx);  // 005B5D64 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B5D6B add esp, 0x10
    return Ret(c);  // 005B5D6E ret
}

// HashMap_Ctor_LIBEATOR_5B5D70 (005B5D70): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (0x5B5510), +0x20 and +0x24 set to 1 (an SEH frame); returns the map (the same code as HashMap_Ctor_PROLOGUE, 0x0045F8B0, of PROLOGUE)
void HashMap_Ctor_LIBEATOR_5B5D70(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B5D70 push 0xFFFFFFFF
    Push(c, 0x34E14Bu);  // 005B5D72 push 0x34E14B
    c.eax = R32(c.fs_base);  // 005B5D77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B5D7D push eax
    W32(c.fs_base, c.esp);  // 005B5D7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B5D85 push ecx
    c.eax = R32(c.esp + 0x14u);  // 005B5D86 mov eax, [esp+0x14]
    Push(c, c.esi);  // 005B5D8A push esi
    c.esi = c.ecx;  // 005B5D8B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005B5D8D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 005B5D8F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 005B5D90 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 005B5D92 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 005B5D95 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 005B5D97 mov [esp+0x08], esi
    CallAt(c, 0x005B4BE0, 0x005B5DA0);  // 005B5D9B call 0x005B4BE0
    W32(c.edi + 0x4u, c.eax);  // 005B5DA0 mov [edi+0x04], eax
    c.eax = 0u;  // 005B5DA3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 005B5DA5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 005B5DA8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 005B5DAB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 005B5DAF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005B5DB3 push eax
    Push(c, 0x9u);  // 005B5DB4 push 0x09
    c.ecx = c.esi + 0x10u;  // 005B5DB6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 005B5DB9 mov [esp+0x24], edx
    CallAt(c, 0x005B5510, 0x005B5DC2);  // 005B5DBD call 0x005B5510
    c.ecx = R32(c.esp + 0xCu);  // 005B5DC2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 005B5DC6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 005B5DCB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 005B5DCE mov [esi+0x24], eax
    c.edi = Pop(c);  // 005B5DD1 pop edi
    c.eax = c.esi;  // 005B5DD2 mov eax, esi
    c.esi = Pop(c);  // 005B5DD4 pop esi
    W32(c.fs_base, c.ecx);  // 005B5DD5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B5DDC add esp, 0x10
    return Ret(c, 0x8);  // 005B5DDF ret 0x08
}

// HashMap_Ctor_LIBEATOR_5B5DF0 (005B5DF0): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (0x5B5510), +0x20 and +0x24 set to 1 (an SEH frame); returns the map (the same code as HashMap_Ctor_PROLOGUE, 0x0045F8B0, of PROLOGUE)
void HashMap_Ctor_LIBEATOR_5B5DF0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B5DF0 push 0xFFFFFFFF
    Push(c, 0x34E16Bu);  // 005B5DF2 push 0x34E16B
    c.eax = R32(c.fs_base);  // 005B5DF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B5DFD push eax
    W32(c.fs_base, c.esp);  // 005B5DFE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B5E05 push ecx
    c.eax = R32(c.esp + 0x14u);  // 005B5E06 mov eax, [esp+0x14]
    Push(c, c.esi);  // 005B5E0A push esi
    c.esi = c.ecx;  // 005B5E0B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005B5E0D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 005B5E0F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 005B5E10 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 005B5E12 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 005B5E15 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 005B5E17 mov [esp+0x08], esi
    CallAt(c, 0x005B4BE0, 0x005B5E20);  // 005B5E1B call 0x005B4BE0
    W32(c.edi + 0x4u, c.eax);  // 005B5E20 mov [edi+0x04], eax
    c.eax = 0u;  // 005B5E23 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 005B5E25 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 005B5E28 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 005B5E2B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 005B5E2F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005B5E33 push eax
    Push(c, 0x9u);  // 005B5E34 push 0x09
    c.ecx = c.esi + 0x10u;  // 005B5E36 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 005B5E39 mov [esp+0x24], edx
    CallAt(c, 0x005B5510, 0x005B5E42);  // 005B5E3D call 0x005B5510
    c.ecx = R32(c.esp + 0xCu);  // 005B5E42 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 005B5E46 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 005B5E4B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 005B5E4E mov [esi+0x24], eax
    c.edi = Pop(c);  // 005B5E51 pop edi
    c.eax = c.esi;  // 005B5E52 mov eax, esi
    c.esi = Pop(c);  // 005B5E54 pop esi
    W32(c.fs_base, c.ecx);  // 005B5E55 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B5E5C add esp, 0x10
    return Ret(c, 0x8);  // 005B5E5F ret 0x08
}

// HashMap_Index_LIBEATOR_5B6310 (005B6310): (ecx map, key*; ret 4) operator[]: the key looked up (0x5B4E50); when the found node is the end (+8), a pair of the key and an empty map (0x5B5660, copied with 0x5B5A40) inserted (0x5B5E70) and both temporaries destroyed (0x5B5020); returns the address of the node's value (node+0xC) (the same code as HashMap_Index_PROLOGUE_463D00, 0x00463D00, of PROLOGUE)
void HashMap_Index_LIBEATOR_5B6310(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005B6310 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005B6316 push 0xFFFFFFFF
    Push(c, 0x34E190u);  // 005B6318 push 0x34E190
    Push(c, c.eax);  // 005B631D push eax
    W32(c.fs_base, c.esp);  // 005B631E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 005B6325 sub esp, 0x5C
    Push(c, c.esi);  // 005B6328 push esi
    Push(c, c.edi);  // 005B6329 push edi
    c.edi = R32(c.esp + 0x74u);  // 005B632A mov edi, [esp+0x74]
    Push(c, c.edi);  // 005B632E push edi
    c.eax = c.esp + 0x78u;  // 005B632F lea eax, [esp+0x78]
    Push(c, c.eax);  // 005B6333 push eax
    c.esi = c.ecx;  // 005B6334 mov esi, ecx
    CallAt(c, 0x005B4E50, 0x005B633B);  // 005B6336 call 0x005B4E50
    c.eax = R32(c.esi + 0x8u);  // 005B633B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x74u);  // 005B633E mov ecx, [esp+0x74]
    if (c.ecx == c.eax) {  // 005B6344 jnz 0x005B63C2
        c.ecx = c.esp + 0x74u;  // 005B6346 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 005B634A push ecx
        c.edx = c.esp + 0x78u;  // 005B634B lea edx, [esp+0x78]
        Push(c, c.edx);  // 005B634F push edx
        c.ecx = c.esp + 0x18u;  // 005B6350 lea ecx, [esp+0x18]
        CallAt(c, 0x005B5660, 0x005B6359);  // 005B6354 call 0x005B5660
        c.eax = R32(c.edi);  // 005B6359 mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 005B635B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 005B635F push ecx
        c.ecx = c.esp + 0x40u;  // 005B6360 lea ecx, [esp+0x40]
        W32(c.esp + 0x70u, 0x0u);  // 005B6364 mov dword ptr [esp+0x70], 0x00
        W32(c.esp + 0x3Cu, c.eax);  // 005B636C mov [esp+0x3C], eax
        CallAt(c, 0x005B5A40, 0x005B6375);  // 005B6370 call 0x005B5A40
        c.edx = c.esp + 0x38u;  // 005B6375 lea edx, [esp+0x38]
        Push(c, c.edx);  // 005B6379 push edx
        c.eax = c.esp + 0xCu;  // 005B637A lea eax, [esp+0x0C]
        Push(c, c.eax);  // 005B637E push eax
        c.ecx = c.esi;  // 005B637F mov ecx, esi
        W8(c.esp + 0x74u, uint8_t(0x1u));  // 005B6381 mov byte ptr [esp+0x74], 0x01
        CallAt(c, 0x005B5E70, 0x005B638B);  // 005B6386 call 0x005B5E70
        c.esi = R32(c.eax);  // 005B638B mov esi, [eax]
        c.ecx = c.esp + 0x3Cu;  // 005B638D lea ecx, [esp+0x3C]
        W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 005B6391 mov byte ptr [esp+0x6C], 0x00
        CallAt(c, 0x005B5020, 0x005B639B);  // 005B6396 call 0x005B5020
        c.ecx = c.esp + 0x10u;  // 005B639B lea ecx, [esp+0x10]
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 005B639F mov dword ptr [esp+0x6C], 0xFFFFFFFF
        CallAt(c, 0x005B5020, 0x005B63AC);  // 005B63A7 call 0x005B5020
        c.edi = Pop(c);  // 005B63AC pop edi
        c.eax = c.esi + 0xCu;  // 005B63AD lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 005B63B0 pop esi
        c.ecx = R32(c.esp + 0x5Cu);  // 005B63B1 mov ecx, [esp+0x5C]
        W32(c.fs_base, c.ecx);  // 005B63B5 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x68u;  // 005B63BC add esp, 0x68
        return Ret(c, 0x4);  // 005B63BF ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 005B63C2 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x64u);  // 005B63C5 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 005B63C9 pop edi
    c.esi = Pop(c);  // 005B63CA pop esi
    W32(c.fs_base, c.ecx);  // 005B63CB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x68u;  // 005B63D2 add esp, 0x68
    return Ret(c, 0x4);  // 005B63D5 ret 0x04
}

// HashMap_Index_LIBEATOR_5B63E0 (005B63E0): (ecx map, key*; ret 4) operator[]: the key looked up (0x5B4E50); when the found node is the end (+8), a pair of the key and an empty map (0x45FBB0, copied with 0x460DB0) inserted (0x5B60C0) and both temporaries destroyed (0x45EBE0); returns the address of the node's value (node+0xC) (the same code as HashMap_Index_PROLOGUE_463D00, 0x00463D00, of PROLOGUE)
void HashMap_Index_LIBEATOR_5B63E0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005B63E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005B63E6 push 0xFFFFFFFF
    Push(c, 0x34E1B0u);  // 005B63E8 push 0x34E1B0
    Push(c, c.eax);  // 005B63ED push eax
    W32(c.fs_base, c.esp);  // 005B63EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 005B63F5 sub esp, 0x5C
    Push(c, c.esi);  // 005B63F8 push esi
    Push(c, c.edi);  // 005B63F9 push edi
    c.edi = R32(c.esp + 0x74u);  // 005B63FA mov edi, [esp+0x74]
    Push(c, c.edi);  // 005B63FE push edi
    c.eax = c.esp + 0x78u;  // 005B63FF lea eax, [esp+0x78]
    Push(c, c.eax);  // 005B6403 push eax
    c.esi = c.ecx;  // 005B6404 mov esi, ecx
    CallAt(c, 0x005B4E50, 0x005B640B);  // 005B6406 call 0x005B4E50
    c.eax = R32(c.esi + 0x8u);  // 005B640B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x74u);  // 005B640E mov ecx, [esp+0x74]
    if (c.ecx == c.eax) {  // 005B6414 jnz 0x005B6492
        c.ecx = c.esp + 0x74u;  // 005B6416 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 005B641A push ecx
        c.edx = c.esp + 0x78u;  // 005B641B lea edx, [esp+0x78]
        Push(c, c.edx);  // 005B641F push edx
        c.ecx = c.esp + 0x18u;  // 005B6420 lea ecx, [esp+0x18]
        CallAt(c, 0x0045FBB0, 0x005B6429);  // 005B6424 call 0x0045FBB0
        c.eax = R32(c.edi);  // 005B6429 mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 005B642B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 005B642F push ecx
        c.ecx = c.esp + 0x40u;  // 005B6430 lea ecx, [esp+0x40]
        W32(c.esp + 0x70u, 0x0u);  // 005B6434 mov dword ptr [esp+0x70], 0x00
        W32(c.esp + 0x3Cu, c.eax);  // 005B643C mov [esp+0x3C], eax
        CallAt(c, 0x00460DB0, 0x005B6445);  // 005B6440 call 0x00460DB0
        c.edx = c.esp + 0x38u;  // 005B6445 lea edx, [esp+0x38]
        Push(c, c.edx);  // 005B6449 push edx
        c.eax = c.esp + 0xCu;  // 005B644A lea eax, [esp+0x0C]
        Push(c, c.eax);  // 005B644E push eax
        c.ecx = c.esi;  // 005B644F mov ecx, esi
        W8(c.esp + 0x74u, uint8_t(0x1u));  // 005B6451 mov byte ptr [esp+0x74], 0x01
        CallAt(c, 0x005B60C0, 0x005B645B);  // 005B6456 call 0x005B60C0
        c.esi = R32(c.eax);  // 005B645B mov esi, [eax]
        c.ecx = c.esp + 0x3Cu;  // 005B645D lea ecx, [esp+0x3C]
        W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 005B6461 mov byte ptr [esp+0x6C], 0x00
        CallAt(c, 0x0045EBE0, 0x005B646B);  // 005B6466 call 0x0045EBE0
        c.ecx = c.esp + 0x10u;  // 005B646B lea ecx, [esp+0x10]
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 005B646F mov dword ptr [esp+0x6C], 0xFFFFFFFF
        CallAt(c, 0x0045EBE0, 0x005B647C);  // 005B6477 call 0x0045EBE0
        c.edi = Pop(c);  // 005B647C pop edi
        c.eax = c.esi + 0xCu;  // 005B647D lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 005B6480 pop esi
        c.ecx = R32(c.esp + 0x5Cu);  // 005B6481 mov ecx, [esp+0x5C]
        W32(c.fs_base, c.ecx);  // 005B6485 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x68u;  // 005B648C add esp, 0x68
        return Ret(c, 0x4);  // 005B648F ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 005B6492 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x64u);  // 005B6495 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 005B6499 pop edi
    c.esi = Pop(c);  // 005B649A pop esi
    W32(c.fs_base, c.ecx);  // 005B649B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x68u;  // 005B64A2 add esp, 0x68
    return Ret(c, 0x4);  // 005B64A5 ret 0x04
}

// StaticHashMap_921E84_CreateOrDestroy_LIBEATOR (005B64B0): (byte destroy) with destroy 0 and no map at [0x00921E84] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921E64] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921E84] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E84_CreateOrDestroy_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005B64B0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 005B64B6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 005B64BA push 0xFFFFFFFF
    Push(c, 0x34E1CBu);  // 005B64BC push 0x34E1CB
    Push(c, c.eax);  // 005B64C1 push eax
    c.eax = R32(0x921E84u);  // 005B64C2 mov eax, [0x00921E84]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 005B64C9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005B64D0 push esi
    if (ua == 0) {  // 005B64D1 jnz 0x005B651E
        if ((c.ecx & 0xFF) != 0) goto loc_005B6548;  // 005B64D5 jnz 0x005B6548
        Push(c, 0x4u);  // 005B64D7 push 0x04
        Push(c, 0x28u);  // 005B64D9 push 0x28
        CallAt(c, 0x002FB3D0, 0x005B64E0);  // 005B64DB call 0x002FB3D0
        c.esi = c.eax;  // 005B64E0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005B64E2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 005B64E5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 005B64EB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 005B64F3 jz 0x005B6511
            c.eax = c.esp + 0x14u;  // 005B64F5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 005B64F9 push eax
            c.ecx = c.esp + 0x18u;  // 005B64FA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 005B64FE push ecx
            c.ecx = c.esi;  // 005B64FF mov ecx, esi
            CallAt(c, 0x00461FE0, 0x005B6506);  // 005B6501 call 0x00461FE0
            c.ecx = R32(0x921E64u);  // 005B6506 mov ecx, [0x00921E64]
            c.eax = c.esi;  // 005B650C mov eax, esi
            c.ecx = c.ecx + 1u;  // 005B650E inc ecx
            goto loc_005B653D;  // 005B650F jmp 0x005B653D
        }
        c.ecx = R32(0x921E64u);  // 005B6511 mov ecx, [0x00921E64]
        c.esi = 0u;  // 005B6517 xor esi, esi
        c.eax = c.esi;  // 005B6519 mov eax, esi
        c.ecx = c.ecx + 1u;  // 005B651B inc ecx
        goto loc_005B653D;  // 005B651C jmp 0x005B653D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_005B6548;  // 005B6520 jz 0x005B6548
    c.ecx = c.eax;  // 005B6522 mov ecx, eax
    c.esi = c.eax;  // 005B6524 mov esi, eax
    CallAt(c, 0x00461DB0, 0x005B652B);  // 005B6526 call 0x00461DB0
    Push(c, c.esi);  // 005B652B push esi
    CallAt(c, 0x002F5E10, 0x005B6531);  // 005B652C call 0x002F5E10
    c.ecx = R32(0x921E64u);  // 005B6531 mov ecx, [0x00921E64]
    c.esp = c.esp + 0x4u;  // 005B6537 add esp, 0x04
    c.eax = 0u;  // 005B653A xor eax, eax
    c.ecx = c.ecx - 1u;  // 005B653C dec ecx
loc_005B653D:
    W32(0x921E84u, c.eax);  // 005B653D mov [0x00921E84], eax
    W32(0x921E64u, c.ecx);  // 005B6542 mov [0x00921E64], ecx
loc_005B6548:
    c.ecx = R32(c.esp + 0x4u);  // 005B6548 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B654C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B6553 pop esi
    c.esp = c.esp + 0xCu;  // 005B6554 add esp, 0x0C
    return Ret(c);  // 005B6557 ret
}

// StaticHashMap_921E88_CreateOrDestroy_LIBEATOR (005B6560): (byte destroy) with destroy 0 and no map at [0x00921E88] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921E64] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00921E88] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E88_CreateOrDestroy_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005B6560 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 005B6566 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 005B656A push 0xFFFFFFFF
    Push(c, 0x34E1CBu);  // 005B656C push 0x34E1CB
    Push(c, c.eax);  // 005B6571 push eax
    c.eax = R32(0x921E88u);  // 005B6572 mov eax, [0x00921E88]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 005B6579 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005B6580 push esi
    if (ua == 0) {  // 005B6581 jnz 0x005B65CE
        if ((c.ecx & 0xFF) != 0) goto loc_005B65F8;  // 005B6585 jnz 0x005B65F8
        Push(c, 0x4u);  // 005B6587 push 0x04
        Push(c, 0x28u);  // 005B6589 push 0x28
        CallAt(c, 0x002FB3D0, 0x005B6590);  // 005B658B call 0x002FB3D0
        c.esi = c.eax;  // 005B6590 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005B6592 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 005B6595 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 005B659B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 005B65A3 jz 0x005B65C1
            c.eax = c.esp + 0x14u;  // 005B65A5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 005B65A9 push eax
            c.ecx = c.esp + 0x18u;  // 005B65AA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 005B65AE push ecx
            c.ecx = c.esi;  // 005B65AF mov ecx, esi
            CallAt(c, 0x00462060, 0x005B65B6);  // 005B65B1 call 0x00462060
            c.ecx = R32(0x921E64u);  // 005B65B6 mov ecx, [0x00921E64]
            c.eax = c.esi;  // 005B65BC mov eax, esi
            c.ecx = c.ecx + 1u;  // 005B65BE inc ecx
            goto loc_005B65ED;  // 005B65BF jmp 0x005B65ED
        }
        c.ecx = R32(0x921E64u);  // 005B65C1 mov ecx, [0x00921E64]
        c.esi = 0u;  // 005B65C7 xor esi, esi
        c.eax = c.esi;  // 005B65C9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 005B65CB inc ecx
        goto loc_005B65ED;  // 005B65CC jmp 0x005B65ED
    }
    if ((c.ecx & 0xFF) == 0) goto loc_005B65F8;  // 005B65D0 jz 0x005B65F8
    c.ecx = c.eax;  // 005B65D2 mov ecx, eax
    c.esi = c.eax;  // 005B65D4 mov esi, eax
    CallAt(c, 0x00461E20, 0x005B65DB);  // 005B65D6 call 0x00461E20
    Push(c, c.esi);  // 005B65DB push esi
    CallAt(c, 0x002F5E10, 0x005B65E1);  // 005B65DC call 0x002F5E10
    c.ecx = R32(0x921E64u);  // 005B65E1 mov ecx, [0x00921E64]
    c.esp = c.esp + 0x4u;  // 005B65E7 add esp, 0x04
    c.eax = 0u;  // 005B65EA xor eax, eax
    c.ecx = c.ecx - 1u;  // 005B65EC dec ecx
loc_005B65ED:
    W32(0x921E88u, c.eax);  // 005B65ED mov [0x00921E88], eax
    W32(0x921E64u, c.ecx);  // 005B65F2 mov [0x00921E64], ecx
loc_005B65F8:
    c.ecx = R32(c.esp + 0x4u);  // 005B65F8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B65FC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B6603 pop esi
    c.esp = c.esp + 0xCu;  // 005B6604 add esp, 0x0C
    return Ret(c);  // 005B6607 ret
}

// StaticHashMap_921E8C_CreateOrDestroy_LIBEATOR (005B6610): (byte destroy) with destroy 0 and no map at [0x00921E8C] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921E64] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00921E8C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E8C_CreateOrDestroy_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005B6610 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 005B6616 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 005B661A push 0xFFFFFFFF
    Push(c, 0x34E1CBu);  // 005B661C push 0x34E1CB
    Push(c, c.eax);  // 005B6621 push eax
    c.eax = R32(0x921E8Cu);  // 005B6622 mov eax, [0x00921E8C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 005B6629 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005B6630 push esi
    if (ua == 0) {  // 005B6631 jnz 0x005B667E
        if ((c.ecx & 0xFF) != 0) goto loc_005B66A8;  // 005B6635 jnz 0x005B66A8
        Push(c, 0x4u);  // 005B6637 push 0x04
        Push(c, 0x28u);  // 005B6639 push 0x28
        CallAt(c, 0x002FB3D0, 0x005B6640);  // 005B663B call 0x002FB3D0
        c.esi = c.eax;  // 005B6640 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005B6642 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 005B6645 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 005B664B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 005B6653 jz 0x005B6671
            c.eax = c.esp + 0x14u;  // 005B6655 lea eax, [esp+0x14]
            Push(c, c.eax);  // 005B6659 push eax
            c.ecx = c.esp + 0x18u;  // 005B665A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 005B665E push ecx
            c.ecx = c.esi;  // 005B665F mov ecx, esi
            CallAt(c, 0x004620E0, 0x005B6666);  // 005B6661 call 0x004620E0
            c.ecx = R32(0x921E64u);  // 005B6666 mov ecx, [0x00921E64]
            c.eax = c.esi;  // 005B666C mov eax, esi
            c.ecx = c.ecx + 1u;  // 005B666E inc ecx
            goto loc_005B669D;  // 005B666F jmp 0x005B669D
        }
        c.ecx = R32(0x921E64u);  // 005B6671 mov ecx, [0x00921E64]
        c.esi = 0u;  // 005B6677 xor esi, esi
        c.eax = c.esi;  // 005B6679 mov eax, esi
        c.ecx = c.ecx + 1u;  // 005B667B inc ecx
        goto loc_005B669D;  // 005B667C jmp 0x005B669D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_005B66A8;  // 005B6680 jz 0x005B66A8
    c.ecx = c.eax;  // 005B6682 mov ecx, eax
    c.esi = c.eax;  // 005B6684 mov esi, eax
    CallAt(c, 0x00461E90, 0x005B668B);  // 005B6686 call 0x00461E90
    Push(c, c.esi);  // 005B668B push esi
    CallAt(c, 0x002F5E10, 0x005B6691);  // 005B668C call 0x002F5E10
    c.ecx = R32(0x921E64u);  // 005B6691 mov ecx, [0x00921E64]
    c.esp = c.esp + 0x4u;  // 005B6697 add esp, 0x04
    c.eax = 0u;  // 005B669A xor eax, eax
    c.ecx = c.ecx - 1u;  // 005B669C dec ecx
loc_005B669D:
    W32(0x921E8Cu, c.eax);  // 005B669D mov [0x00921E8C], eax
    W32(0x921E64u, c.ecx);  // 005B66A2 mov [0x00921E64], ecx
loc_005B66A8:
    c.ecx = R32(c.esp + 0x4u);  // 005B66A8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B66AC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B66B3 pop esi
    c.esp = c.esp + 0xCu;  // 005B66B4 add esp, 0x0C
    return Ret(c);  // 005B66B7 ret
}

// StaticHashMap_921E90_CreateOrDestroy_LIBEATOR (005B66C0): (byte destroy) with destroy 0 and no map at [0x00921E90] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462160) and stored there, the live count [0x921E64] raised; with destroy set and a map there: it is destroyed (0x461F00), freed (0x2F5E10), [0x00921E90] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E90_CreateOrDestroy_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005B66C0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 005B66C6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 005B66CA push 0xFFFFFFFF
    Push(c, 0x34E1CBu);  // 005B66CC push 0x34E1CB
    Push(c, c.eax);  // 005B66D1 push eax
    c.eax = R32(0x921E90u);  // 005B66D2 mov eax, [0x00921E90]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 005B66D9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005B66E0 push esi
    if (ua == 0) {  // 005B66E1 jnz 0x005B672E
        if ((c.ecx & 0xFF) != 0) goto loc_005B6758;  // 005B66E5 jnz 0x005B6758
        Push(c, 0x4u);  // 005B66E7 push 0x04
        Push(c, 0x28u);  // 005B66E9 push 0x28
        CallAt(c, 0x002FB3D0, 0x005B66F0);  // 005B66EB call 0x002FB3D0
        c.esi = c.eax;  // 005B66F0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005B66F2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 005B66F5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 005B66FB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 005B6703 jz 0x005B6721
            c.eax = c.esp + 0x14u;  // 005B6705 lea eax, [esp+0x14]
            Push(c, c.eax);  // 005B6709 push eax
            c.ecx = c.esp + 0x18u;  // 005B670A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 005B670E push ecx
            c.ecx = c.esi;  // 005B670F mov ecx, esi
            CallAt(c, 0x00462160, 0x005B6716);  // 005B6711 call 0x00462160
            c.ecx = R32(0x921E64u);  // 005B6716 mov ecx, [0x00921E64]
            c.eax = c.esi;  // 005B671C mov eax, esi
            c.ecx = c.ecx + 1u;  // 005B671E inc ecx
            goto loc_005B674D;  // 005B671F jmp 0x005B674D
        }
        c.ecx = R32(0x921E64u);  // 005B6721 mov ecx, [0x00921E64]
        c.esi = 0u;  // 005B6727 xor esi, esi
        c.eax = c.esi;  // 005B6729 mov eax, esi
        c.ecx = c.ecx + 1u;  // 005B672B inc ecx
        goto loc_005B674D;  // 005B672C jmp 0x005B674D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_005B6758;  // 005B6730 jz 0x005B6758
    c.ecx = c.eax;  // 005B6732 mov ecx, eax
    c.esi = c.eax;  // 005B6734 mov esi, eax
    CallAt(c, 0x00461F00, 0x005B673B);  // 005B6736 call 0x00461F00
    Push(c, c.esi);  // 005B673B push esi
    CallAt(c, 0x002F5E10, 0x005B6741);  // 005B673C call 0x002F5E10
    c.ecx = R32(0x921E64u);  // 005B6741 mov ecx, [0x00921E64]
    c.esp = c.esp + 0x4u;  // 005B6747 add esp, 0x04
    c.eax = 0u;  // 005B674A xor eax, eax
    c.ecx = c.ecx - 1u;  // 005B674C dec ecx
loc_005B674D:
    W32(0x921E90u, c.eax);  // 005B674D mov [0x00921E90], eax
    W32(0x921E64u, c.ecx);  // 005B6752 mov [0x00921E64], ecx
loc_005B6758:
    c.ecx = R32(c.esp + 0x4u);  // 005B6758 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B675C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B6763 pop esi
    c.esp = c.esp + 0xCu;  // 005B6764 add esp, 0x0C
    return Ret(c);  // 005B6767 ret
}

// StaticHashMap_921E94_CreateOrDestroy_LIBEATOR (005B6770): (byte destroy) with destroy 0 and no map at [0x00921E94] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921E64] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921E94] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E94_CreateOrDestroy_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005B6770 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 005B6776 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 005B677A push 0xFFFFFFFF
    Push(c, 0x34E1CBu);  // 005B677C push 0x34E1CB
    Push(c, c.eax);  // 005B6781 push eax
    c.eax = R32(0x921E94u);  // 005B6782 mov eax, [0x00921E94]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 005B6789 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005B6790 push esi
    if (ua == 0) {  // 005B6791 jnz 0x005B67DE
        if ((c.ecx & 0xFF) != 0) goto loc_005B6808;  // 005B6795 jnz 0x005B6808
        Push(c, 0x4u);  // 005B6797 push 0x04
        Push(c, 0x28u);  // 005B6799 push 0x28
        CallAt(c, 0x002FB3D0, 0x005B67A0);  // 005B679B call 0x002FB3D0
        c.esi = c.eax;  // 005B67A0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005B67A2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 005B67A5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 005B67AB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 005B67B3 jz 0x005B67D1
            c.eax = c.esp + 0x14u;  // 005B67B5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 005B67B9 push eax
            c.ecx = c.esp + 0x18u;  // 005B67BA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 005B67BE push ecx
            c.ecx = c.esi;  // 005B67BF mov ecx, esi
            CallAt(c, 0x00461FE0, 0x005B67C6);  // 005B67C1 call 0x00461FE0
            c.ecx = R32(0x921E64u);  // 005B67C6 mov ecx, [0x00921E64]
            c.eax = c.esi;  // 005B67CC mov eax, esi
            c.ecx = c.ecx + 1u;  // 005B67CE inc ecx
            goto loc_005B67FD;  // 005B67CF jmp 0x005B67FD
        }
        c.ecx = R32(0x921E64u);  // 005B67D1 mov ecx, [0x00921E64]
        c.esi = 0u;  // 005B67D7 xor esi, esi
        c.eax = c.esi;  // 005B67D9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 005B67DB inc ecx
        goto loc_005B67FD;  // 005B67DC jmp 0x005B67FD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_005B6808;  // 005B67E0 jz 0x005B6808
    c.ecx = c.eax;  // 005B67E2 mov ecx, eax
    c.esi = c.eax;  // 005B67E4 mov esi, eax
    CallAt(c, 0x00461DB0, 0x005B67EB);  // 005B67E6 call 0x00461DB0
    Push(c, c.esi);  // 005B67EB push esi
    CallAt(c, 0x002F5E10, 0x005B67F1);  // 005B67EC call 0x002F5E10
    c.ecx = R32(0x921E64u);  // 005B67F1 mov ecx, [0x00921E64]
    c.esp = c.esp + 0x4u;  // 005B67F7 add esp, 0x04
    c.eax = 0u;  // 005B67FA xor eax, eax
    c.ecx = c.ecx - 1u;  // 005B67FC dec ecx
loc_005B67FD:
    W32(0x921E94u, c.eax);  // 005B67FD mov [0x00921E94], eax
    W32(0x921E64u, c.ecx);  // 005B6802 mov [0x00921E64], ecx
loc_005B6808:
    c.ecx = R32(c.esp + 0x4u);  // 005B6808 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B680C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B6813 pop esi
    c.esp = c.esp + 0xCu;  // 005B6814 add esp, 0x0C
    return Ret(c);  // 005B6817 ret
}

// StaticHashMap_921E98_CreateOrDestroy_LIBEATOR (005B6820): (byte destroy) with destroy 0 and no map at [0x00921E98] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921E64] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00921E98] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E98_CreateOrDestroy_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005B6820 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 005B6826 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 005B682A push 0xFFFFFFFF
    Push(c, 0x34E1CBu);  // 005B682C push 0x34E1CB
    Push(c, c.eax);  // 005B6831 push eax
    c.eax = R32(0x921E98u);  // 005B6832 mov eax, [0x00921E98]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 005B6839 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005B6840 push esi
    if (ua == 0) {  // 005B6841 jnz 0x005B688E
        if ((c.ecx & 0xFF) != 0) goto loc_005B68B8;  // 005B6845 jnz 0x005B68B8
        Push(c, 0x4u);  // 005B6847 push 0x04
        Push(c, 0x28u);  // 005B6849 push 0x28
        CallAt(c, 0x002FB3D0, 0x005B6850);  // 005B684B call 0x002FB3D0
        c.esi = c.eax;  // 005B6850 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005B6852 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 005B6855 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 005B685B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 005B6863 jz 0x005B6881
            c.eax = c.esp + 0x14u;  // 005B6865 lea eax, [esp+0x14]
            Push(c, c.eax);  // 005B6869 push eax
            c.ecx = c.esp + 0x18u;  // 005B686A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 005B686E push ecx
            c.ecx = c.esi;  // 005B686F mov ecx, esi
            CallAt(c, 0x00462060, 0x005B6876);  // 005B6871 call 0x00462060
            c.ecx = R32(0x921E64u);  // 005B6876 mov ecx, [0x00921E64]
            c.eax = c.esi;  // 005B687C mov eax, esi
            c.ecx = c.ecx + 1u;  // 005B687E inc ecx
            goto loc_005B68AD;  // 005B687F jmp 0x005B68AD
        }
        c.ecx = R32(0x921E64u);  // 005B6881 mov ecx, [0x00921E64]
        c.esi = 0u;  // 005B6887 xor esi, esi
        c.eax = c.esi;  // 005B6889 mov eax, esi
        c.ecx = c.ecx + 1u;  // 005B688B inc ecx
        goto loc_005B68AD;  // 005B688C jmp 0x005B68AD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_005B68B8;  // 005B6890 jz 0x005B68B8
    c.ecx = c.eax;  // 005B6892 mov ecx, eax
    c.esi = c.eax;  // 005B6894 mov esi, eax
    CallAt(c, 0x00461E20, 0x005B689B);  // 005B6896 call 0x00461E20
    Push(c, c.esi);  // 005B689B push esi
    CallAt(c, 0x002F5E10, 0x005B68A1);  // 005B689C call 0x002F5E10
    c.ecx = R32(0x921E64u);  // 005B68A1 mov ecx, [0x00921E64]
    c.esp = c.esp + 0x4u;  // 005B68A7 add esp, 0x04
    c.eax = 0u;  // 005B68AA xor eax, eax
    c.ecx = c.ecx - 1u;  // 005B68AC dec ecx
loc_005B68AD:
    W32(0x921E98u, c.eax);  // 005B68AD mov [0x00921E98], eax
    W32(0x921E64u, c.ecx);  // 005B68B2 mov [0x00921E64], ecx
loc_005B68B8:
    c.ecx = R32(c.esp + 0x4u);  // 005B68B8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B68BC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B68C3 pop esi
    c.esp = c.esp + 0xCu;  // 005B68C4 add esp, 0x0C
    return Ret(c);  // 005B68C7 ret
}

// StaticHashMap_921E9C_CreateOrDestroy_LIBEATOR (005B68D0): (byte destroy) with destroy 0 and no map at [0x00921E9C] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921E64] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00921E9C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E9C_CreateOrDestroy_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005B68D0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 005B68D6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 005B68DA push 0xFFFFFFFF
    Push(c, 0x34E1CBu);  // 005B68DC push 0x34E1CB
    Push(c, c.eax);  // 005B68E1 push eax
    c.eax = R32(0x921E9Cu);  // 005B68E2 mov eax, [0x00921E9C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 005B68E9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005B68F0 push esi
    if (ua == 0) {  // 005B68F1 jnz 0x005B693E
        if ((c.ecx & 0xFF) != 0) goto loc_005B6968;  // 005B68F5 jnz 0x005B6968
        Push(c, 0x4u);  // 005B68F7 push 0x04
        Push(c, 0x28u);  // 005B68F9 push 0x28
        CallAt(c, 0x002FB3D0, 0x005B6900);  // 005B68FB call 0x002FB3D0
        c.esi = c.eax;  // 005B6900 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005B6902 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 005B6905 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 005B690B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 005B6913 jz 0x005B6931
            c.eax = c.esp + 0x14u;  // 005B6915 lea eax, [esp+0x14]
            Push(c, c.eax);  // 005B6919 push eax
            c.ecx = c.esp + 0x18u;  // 005B691A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 005B691E push ecx
            c.ecx = c.esi;  // 005B691F mov ecx, esi
            CallAt(c, 0x004620E0, 0x005B6926);  // 005B6921 call 0x004620E0
            c.ecx = R32(0x921E64u);  // 005B6926 mov ecx, [0x00921E64]
            c.eax = c.esi;  // 005B692C mov eax, esi
            c.ecx = c.ecx + 1u;  // 005B692E inc ecx
            goto loc_005B695D;  // 005B692F jmp 0x005B695D
        }
        c.ecx = R32(0x921E64u);  // 005B6931 mov ecx, [0x00921E64]
        c.esi = 0u;  // 005B6937 xor esi, esi
        c.eax = c.esi;  // 005B6939 mov eax, esi
        c.ecx = c.ecx + 1u;  // 005B693B inc ecx
        goto loc_005B695D;  // 005B693C jmp 0x005B695D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_005B6968;  // 005B6940 jz 0x005B6968
    c.ecx = c.eax;  // 005B6942 mov ecx, eax
    c.esi = c.eax;  // 005B6944 mov esi, eax
    CallAt(c, 0x00461E90, 0x005B694B);  // 005B6946 call 0x00461E90
    Push(c, c.esi);  // 005B694B push esi
    CallAt(c, 0x002F5E10, 0x005B6951);  // 005B694C call 0x002F5E10
    c.ecx = R32(0x921E64u);  // 005B6951 mov ecx, [0x00921E64]
    c.esp = c.esp + 0x4u;  // 005B6957 add esp, 0x04
    c.eax = 0u;  // 005B695A xor eax, eax
    c.ecx = c.ecx - 1u;  // 005B695C dec ecx
loc_005B695D:
    W32(0x921E9Cu, c.eax);  // 005B695D mov [0x00921E9C], eax
    W32(0x921E64u, c.ecx);  // 005B6962 mov [0x00921E64], ecx
loc_005B6968:
    c.ecx = R32(c.esp + 0x4u);  // 005B6968 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B696C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B6973 pop esi
    c.esp = c.esp + 0xCu;  // 005B6974 add esp, 0x0C
    return Ret(c);  // 005B6977 ret
}

// StaticHashMap_921EA0_CreateOrDestroy_LIBEATOR (005B6980): (byte destroy) with destroy 0 and no map at [0x00921EA0] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4621E0) and stored there, the live count [0x921E64] raised; with destroy set and a map there: it is destroyed (0x461F70), freed (0x2F5E10), [0x00921EA0] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921EA0_CreateOrDestroy_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005B6980 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 005B6986 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 005B698A push 0xFFFFFFFF
    Push(c, 0x34E1CBu);  // 005B698C push 0x34E1CB
    Push(c, c.eax);  // 005B6991 push eax
    c.eax = R32(0x921EA0u);  // 005B6992 mov eax, [0x00921EA0]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 005B6999 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005B69A0 push esi
    if (ua == 0) {  // 005B69A1 jnz 0x005B69EE
        if ((c.ecx & 0xFF) != 0) goto loc_005B6A18;  // 005B69A5 jnz 0x005B6A18
        Push(c, 0x4u);  // 005B69A7 push 0x04
        Push(c, 0x28u);  // 005B69A9 push 0x28
        CallAt(c, 0x002FB3D0, 0x005B69B0);  // 005B69AB call 0x002FB3D0
        c.esi = c.eax;  // 005B69B0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005B69B2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 005B69B5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 005B69BB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 005B69C3 jz 0x005B69E1
            c.eax = c.esp + 0x14u;  // 005B69C5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 005B69C9 push eax
            c.ecx = c.esp + 0x18u;  // 005B69CA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 005B69CE push ecx
            c.ecx = c.esi;  // 005B69CF mov ecx, esi
            CallAt(c, 0x004621E0, 0x005B69D6);  // 005B69D1 call 0x004621E0
            c.ecx = R32(0x921E64u);  // 005B69D6 mov ecx, [0x00921E64]
            c.eax = c.esi;  // 005B69DC mov eax, esi
            c.ecx = c.ecx + 1u;  // 005B69DE inc ecx
            goto loc_005B6A0D;  // 005B69DF jmp 0x005B6A0D
        }
        c.ecx = R32(0x921E64u);  // 005B69E1 mov ecx, [0x00921E64]
        c.esi = 0u;  // 005B69E7 xor esi, esi
        c.eax = c.esi;  // 005B69E9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 005B69EB inc ecx
        goto loc_005B6A0D;  // 005B69EC jmp 0x005B6A0D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_005B6A18;  // 005B69F0 jz 0x005B6A18
    c.ecx = c.eax;  // 005B69F2 mov ecx, eax
    c.esi = c.eax;  // 005B69F4 mov esi, eax
    CallAt(c, 0x00461F70, 0x005B69FB);  // 005B69F6 call 0x00461F70
    Push(c, c.esi);  // 005B69FB push esi
    CallAt(c, 0x002F5E10, 0x005B6A01);  // 005B69FC call 0x002F5E10
    c.ecx = R32(0x921E64u);  // 005B6A01 mov ecx, [0x00921E64]
    c.esp = c.esp + 0x4u;  // 005B6A07 add esp, 0x04
    c.eax = 0u;  // 005B6A0A xor eax, eax
    c.ecx = c.ecx - 1u;  // 005B6A0C dec ecx
loc_005B6A0D:
    W32(0x921EA0u, c.eax);  // 005B6A0D mov [0x00921EA0], eax
    W32(0x921E64u, c.ecx);  // 005B6A12 mov [0x00921E64], ecx
loc_005B6A18:
    c.ecx = R32(c.esp + 0x4u);  // 005B6A18 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B6A1C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B6A23 pop esi
    c.esp = c.esp + 0xCu;  // 005B6A24 add esp, 0x0C
    return Ret(c);  // 005B6A27 ret
}

// StaticHashMap_00921E84_SetString_LIBEATOR (005B6A30): (key0, key1, script string by value) the map at [0x921E84] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921E64] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00921E84_SetString_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005B6A30 push 0xFFFFFFFF
    Push(c, 0x34E213u);  // 005B6A32 push 0x34E213
    c.eax = R32(c.fs_base);  // 005B6A37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B6A3D push eax
    W32(c.fs_base, c.esp);  // 005B6A3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005B6A45 sub esp, 0x08
    Push(c, c.esi);  // 005B6A48 push esi
    c.eax = R32(0x921E84u);  // 005B6A49 mov eax, [0x00921E84]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 005B6A50 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_005B6AA3;  // 005B6A58 jnz 0x005B6AA3
    Push(c, 0x4u);  // 005B6A5A push 0x04
    Push(c, 0x28u);  // 005B6A5C push 0x28
    CallAt(c, 0x002FB3D0, 0x005B6A63);  // 005B6A5E call 0x002FB3D0
    c.esi = c.eax;  // 005B6A63 mov esi, eax
    c.esp = c.esp + 0x8u;  // 005B6A65 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 005B6A68 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 005B6A6E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 005B6A73 jz 0x005B6A8A
        c.eax = c.esp + 0x7u;  // 005B6A75 lea eax, [esp+0x07]
        Push(c, c.eax);  // 005B6A79 push eax
        c.ecx = c.esp + 0xBu;  // 005B6A7A lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 005B6A7E push ecx
        c.ecx = c.esi;  // 005B6A7F mov ecx, esi
        CallAt(c, 0x00461FE0, 0x005B6A86);  // 005B6A81 call 0x00461FE0
        c.eax = c.esi;  // 005B6A86 mov eax, esi
        goto loc_005B6A8C;  // 005B6A88 jmp 0x005B6A8C
    }
    c.eax = 0u;  // 005B6A8A xor eax, eax
loc_005B6A8C:
    c.ecx = R32(0x921E64u);  // 005B6A8C mov ecx, [0x00921E64]
    c.ecx = c.ecx + 1u;  // 005B6A92 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 005B6A93 mov byte ptr [esp+0x14], 0x00
    W32(0x921E84u, c.eax);  // 005B6A98 mov [0x00921E84], eax
    W32(0x921E64u, c.ecx);  // 005B6A9D mov [0x00921E64], ecx
loc_005B6AA3:
    Push(c, c.ecx);  // 005B6AA3 push ecx
    c.edx = c.esp + 0x28u;  // 005B6AA4 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 005B6AA8 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005B6AAA mov [esp+0x0C], esp
    Push(c, c.edx);  // 005B6AAE push edx
    c.esi = c.eax;  // 005B6AAF mov esi, eax
    CallAt(c, 0x0011D5E0, 0x005B6AB6);  // 005B6AB1 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 005B6AB6 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 005B6ABA mov ecx, [esp+0x20]
    Push(c, c.eax);  // 005B6ABE push eax
    Push(c, c.ecx);  // 005B6ABF push ecx
    c.ecx = c.esi;  // 005B6AC0 mov ecx, esi
    CallAt(c, 0x00464A90, 0x005B6AC7);  // 005B6AC2 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 005B6AC7 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005B6ACB mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B6AD8);  // 005B6AD3 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 005B6AD8 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005B6ADC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B6AE3 pop esi
    c.esp = c.esp + 0x14u;  // 005B6AE4 add esp, 0x14
    return Ret(c);  // 005B6AE7 ret
}

// StaticHashMap_00921E84_Get_LIBEATOR (005B6AF0): (out*, key0, key1) the map at [0x921E84] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921E64] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00921E84_Get_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005B6AF0 push 0xFFFFFFFF
    Push(c, 0x34E1EBu);  // 005B6AF2 push 0x34E1EB
    c.eax = R32(c.fs_base);  // 005B6AF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B6AFD push eax
    W32(c.fs_base, c.esp);  // 005B6AFE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B6B05 push ecx
    W32(c.esp, 0x0u);  // 005B6B06 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921E84u);  // 005B6B0D mov ecx, [0x00921E84]
    ua = c.ecx;
    Push(c, c.esi);  // 005B6B15 push esi
    if (ua != 0) goto loc_005B6B66;  // 005B6B16 jnz 0x005B6B66
    Push(c, 0x4u);  // 005B6B18 push 0x04
    Push(c, 0x28u);  // 005B6B1A push 0x28
    CallAt(c, 0x002FB3D0, 0x005B6B21);  // 005B6B1C call 0x002FB3D0
    c.esi = c.eax;  // 005B6B21 mov esi, eax
    c.esp = c.esp + 0x8u;  // 005B6B23 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 005B6B26 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 005B6B2C mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 005B6B34 jz 0x005B6B4B
        c.eax = c.esp + 0x18u;  // 005B6B36 lea eax, [esp+0x18]
        Push(c, c.eax);  // 005B6B3A push eax
        c.ecx = c.esp + 0x1Cu;  // 005B6B3B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 005B6B3F push ecx
        c.ecx = c.esi;  // 005B6B40 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x005B6B47);  // 005B6B42 call 0x00461FE0
        c.ecx = c.esi;  // 005B6B47 mov ecx, esi
        goto loc_005B6B4D;  // 005B6B49 jmp 0x005B6B4D
    }
    c.ecx = 0u;  // 005B6B4B xor ecx, ecx
loc_005B6B4D:
    c.eax = R32(0x921E64u);  // 005B6B4D mov eax, [0x00921E64]
    c.eax = c.eax + 1u;  // 005B6B52 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005B6B53 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921E84u, c.ecx);  // 005B6B5B mov [0x00921E84], ecx
    W32(0x921E64u, c.eax);  // 005B6B61 mov [0x00921E64], eax
loc_005B6B66:
    c.edx = R32(c.esp + 0x20u);  // 005B6B66 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 005B6B6A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 005B6B6E mov esi, [esp+0x18]
    Push(c, c.edx);  // 005B6B72 push edx
    Push(c, c.eax);  // 005B6B73 push eax
    Push(c, c.esi);  // 005B6B74 push esi
    CallAt(c, 0x0045E7B0, 0x005B6B7A);  // 005B6B75 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 005B6B7A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 005B6B7E mov eax, esi
    c.esi = Pop(c);  // 005B6B80 pop esi
    W32(c.fs_base, c.ecx);  // 005B6B81 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B6B88 add esp, 0x10
    return Ret(c);  // 005B6B8B ret
}

// BroLvl_libeator_VarsA_Set (005B6B90): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x5B6560(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_libeator_VarsA_Set(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 005B6B90 push 0x00
    CallAt(c, 0x005B6560, 0x005B6B97);  // 005B6B92 call 0x005B6560
    c.ecx = R32(c.esp + 0xCu);  // 005B6B97 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 005B6B9B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 005B6B9F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 005B6BA3 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 005B6BA9 mov [esp+0x04], ecx
    if (ua != ub) {  // 005B6BAD jz 0x005B6BCD
        c.edx = c.esp + 0x8u;  // 005B6BAF lea edx, [esp+0x08]
        Push(c, c.edx);  // 005B6BB3 push edx
        c.ecx = c.esp + 0x8u;  // 005B6BB4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 005B6BB8 push ecx
        c.ecx = c.eax;  // 005B6BB9 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x005B6BC0);  // 005B6BBB call 0x00463DD0
        c.ecx = c.eax;  // 005B6BC0 mov ecx, eax
        CallAt(c, 0x00460F80, 0x005B6BC7);  // 005B6BC2 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 005B6BC7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 005B6BCB mov [eax], edx
    }
    return Ret(c);  // 005B6BCD ret
}

// BroLvl_libeator_VarsA_Get (005B6BD0): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x5B6560(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_libeator_VarsA_Get(X86Context& c) {
    Push(c, c.ecx);  // 005B6BD0 push ecx
    Push(c, 0x0u);  // 005B6BD1 push 0x00
    CallAt(c, 0x005B6560, 0x005B6BD8);  // 005B6BD3 call 0x005B6560
    c.ecx = R32(c.esp + 0x10u);  // 005B6BD8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 005B6BDC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 005B6BE0 add esp, 0x04
    Push(c, c.ecx);  // 005B6BE3 push ecx
    Push(c, c.edx);  // 005B6BE4 push edx
    c.ecx = c.esp + 0x8u;  // 005B6BE5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005B6BE9 push ecx
    c.ecx = c.eax;  // 005B6BEA mov ecx, eax
    CallAt(c, 0x0045E840, 0x005B6BF1);  // 005B6BEC call 0x0045E840
    c.eax = R32(c.eax);  // 005B6BF1 mov eax, [eax]
    c.ecx = Pop(c);  // 005B6BF3 pop ecx
    return Ret(c);  // 005B6BF4 ret
}

// BroLvl_libeator_VarsB_SetFloat (005B6C00): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x5B6610(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_libeator_VarsB_SetFloat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 005B6C00 push ecx
    Push(c, 0x0u);  // 005B6C01 push 0x00
    CallAt(c, 0x005B6610, 0x005B6C08);  // 005B6C03 call 0x005B6610
    c.ecx = R32(c.esp + 0x10u);  // 005B6C08 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 005B6C0C movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 005B6C12 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 005B6C16 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 005B6C1A add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 005B6C20 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 005B6C25 mov [esp+0x0C], ecx
    if (ua != ub) {  // 005B6C29 jz 0x005B6C48
        c.edx = c.esp + 0x10u;  // 005B6C2B lea edx, [esp+0x10]
        Push(c, c.edx);  // 005B6C2F push edx
        c.ecx = c.esp + 0x10u;  // 005B6C30 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 005B6C34 push ecx
        c.ecx = c.eax;  // 005B6C35 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x005B6C3C);  // 005B6C37 call 0x00463EA0
        c.ecx = c.eax;  // 005B6C3C mov ecx, eax
        CallAt(c, 0x00460FD0, 0x005B6C43);  // 005B6C3E call 0x00460FD0
        c.edx = R32(c.esp);  // 005B6C43 mov edx, [esp]
        W32(c.eax, c.edx);  // 005B6C46 mov [eax], edx
    }
    c.ecx = Pop(c);  // 005B6C48 pop ecx
    return Ret(c);  // 005B6C49 ret
}

// BroLvl_libeator_VarsB_GetFloat (005B6C50): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x5B6610(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_libeator_VarsB_GetFloat(X86Context& c) {
    Push(c, c.ecx);  // 005B6C50 push ecx
    Push(c, 0x0u);  // 005B6C51 push 0x00
    CallAt(c, 0x005B6610, 0x005B6C58);  // 005B6C53 call 0x005B6610
    c.ecx = R32(c.esp + 0x10u);  // 005B6C58 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 005B6C5C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 005B6C60 add esp, 0x04
    Push(c, c.ecx);  // 005B6C63 push ecx
    Push(c, c.edx);  // 005B6C64 push edx
    c.ecx = c.esp + 0x8u;  // 005B6C65 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005B6C69 push ecx
    c.ecx = c.eax;  // 005B6C6A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x005B6C71);  // 005B6C6C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 005B6C71 fld [eax]
    c.ecx = Pop(c);  // 005B6C73 pop ecx
    return Ret(c);  // 005B6C74 ret
}

// BroLvl_libeator_VarsA_Set_5B6C80 (005B6C80): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x5B66C0(0) (HashMap_Index_PROLOGUE_3, then 0x461030) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_libeator_VarsA_Set_5B6C80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 005B6C80 push 0x00
    CallAt(c, 0x005B66C0, 0x005B6C87);  // 005B6C82 call 0x005B66C0
    c.ecx = R32(c.esp + 0xCu);  // 005B6C87 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 005B6C8B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 005B6C8F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 005B6C93 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 005B6C99 mov [esp+0x04], ecx
    if (ua != ub) {  // 005B6C9D jz 0x005B6CBD
        c.edx = c.esp + 0x8u;  // 005B6C9F lea edx, [esp+0x08]
        Push(c, c.edx);  // 005B6CA3 push edx
        c.ecx = c.esp + 0x8u;  // 005B6CA4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 005B6CA8 push ecx
        c.ecx = c.eax;  // 005B6CA9 mov ecx, eax
        CallAt(c, 0x00463F70, 0x005B6CB0);  // 005B6CAB call 0x00463F70
        c.ecx = c.eax;  // 005B6CB0 mov ecx, eax
        CallAt(c, 0x00461030, 0x005B6CB7);  // 005B6CB2 call 0x00461030
        c.edx = R32(c.esp + 0xCu);  // 005B6CB7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 005B6CBB mov [eax], edx
    }
    return Ret(c);  // 005B6CBD ret
}

// BroLvl_libeator_VarsC_Get (005B6CC0): level variable accessor +0x30: (result, key, default) 0x45E910 (result, key, default) on the map of 0x5B66C0(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_libeator_VarsC_Get(X86Context& c) {
    Push(c, c.esi);  // 005B6CC0 push esi
    Push(c, 0x0u);  // 005B6CC1 push 0x00
    CallAt(c, 0x005B66C0, 0x005B6CC8);  // 005B6CC3 call 0x005B66C0
    c.ecx = R32(c.esp + 0x14u);  // 005B6CC8 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 005B6CCC mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 005B6CD0 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 005B6CD4 add esp, 0x04
    Push(c, c.ecx);  // 005B6CD7 push ecx
    Push(c, c.edx);  // 005B6CD8 push edx
    Push(c, c.esi);  // 005B6CD9 push esi
    c.ecx = c.eax;  // 005B6CDA mov ecx, eax
    CallAt(c, 0x0045E910, 0x005B6CE1);  // 005B6CDC call 0x0045E910
    c.eax = c.esi;  // 005B6CE1 mov eax, esi
    c.esi = Pop(c);  // 005B6CE3 pop esi
    return Ret(c);  // 005B6CE4 ret
}

// StaticHashMap_00921E94_SetString_LIBEATOR (005B6CF0): (key0, key1, script string by value) the map at [0x921E94] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921E64] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00921E94_SetString_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005B6CF0 push 0xFFFFFFFF
    Push(c, 0x34E213u);  // 005B6CF2 push 0x34E213
    c.eax = R32(c.fs_base);  // 005B6CF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B6CFD push eax
    W32(c.fs_base, c.esp);  // 005B6CFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005B6D05 sub esp, 0x08
    Push(c, c.esi);  // 005B6D08 push esi
    c.eax = R32(0x921E94u);  // 005B6D09 mov eax, [0x00921E94]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 005B6D10 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_005B6D63;  // 005B6D18 jnz 0x005B6D63
    Push(c, 0x4u);  // 005B6D1A push 0x04
    Push(c, 0x28u);  // 005B6D1C push 0x28
    CallAt(c, 0x002FB3D0, 0x005B6D23);  // 005B6D1E call 0x002FB3D0
    c.esi = c.eax;  // 005B6D23 mov esi, eax
    c.esp = c.esp + 0x8u;  // 005B6D25 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 005B6D28 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 005B6D2E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 005B6D33 jz 0x005B6D4A
        c.eax = c.esp + 0x7u;  // 005B6D35 lea eax, [esp+0x07]
        Push(c, c.eax);  // 005B6D39 push eax
        c.ecx = c.esp + 0xBu;  // 005B6D3A lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 005B6D3E push ecx
        c.ecx = c.esi;  // 005B6D3F mov ecx, esi
        CallAt(c, 0x00461FE0, 0x005B6D46);  // 005B6D41 call 0x00461FE0
        c.eax = c.esi;  // 005B6D46 mov eax, esi
        goto loc_005B6D4C;  // 005B6D48 jmp 0x005B6D4C
    }
    c.eax = 0u;  // 005B6D4A xor eax, eax
loc_005B6D4C:
    c.ecx = R32(0x921E64u);  // 005B6D4C mov ecx, [0x00921E64]
    c.ecx = c.ecx + 1u;  // 005B6D52 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 005B6D53 mov byte ptr [esp+0x14], 0x00
    W32(0x921E94u, c.eax);  // 005B6D58 mov [0x00921E94], eax
    W32(0x921E64u, c.ecx);  // 005B6D5D mov [0x00921E64], ecx
loc_005B6D63:
    Push(c, c.ecx);  // 005B6D63 push ecx
    c.edx = c.esp + 0x28u;  // 005B6D64 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 005B6D68 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005B6D6A mov [esp+0x0C], esp
    Push(c, c.edx);  // 005B6D6E push edx
    c.esi = c.eax;  // 005B6D6F mov esi, eax
    CallAt(c, 0x0011D5E0, 0x005B6D76);  // 005B6D71 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 005B6D76 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 005B6D7A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 005B6D7E push eax
    Push(c, c.ecx);  // 005B6D7F push ecx
    c.ecx = c.esi;  // 005B6D80 mov ecx, esi
    CallAt(c, 0x00464A90, 0x005B6D87);  // 005B6D82 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 005B6D87 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005B6D8B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B6D98);  // 005B6D93 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 005B6D98 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005B6D9C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B6DA3 pop esi
    c.esp = c.esp + 0x14u;  // 005B6DA4 add esp, 0x14
    return Ret(c);  // 005B6DA7 ret
}

// StaticHashMap_00921E94_Get_LIBEATOR (005B6DB0): (out*, key0, key1) the map at [0x921E94] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921E64] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00921E94_Get_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005B6DB0 push 0xFFFFFFFF
    Push(c, 0x34E1EBu);  // 005B6DB2 push 0x34E1EB
    c.eax = R32(c.fs_base);  // 005B6DB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B6DBD push eax
    W32(c.fs_base, c.esp);  // 005B6DBE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B6DC5 push ecx
    W32(c.esp, 0x0u);  // 005B6DC6 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921E94u);  // 005B6DCD mov ecx, [0x00921E94]
    ua = c.ecx;
    Push(c, c.esi);  // 005B6DD5 push esi
    if (ua != 0) goto loc_005B6E26;  // 005B6DD6 jnz 0x005B6E26
    Push(c, 0x4u);  // 005B6DD8 push 0x04
    Push(c, 0x28u);  // 005B6DDA push 0x28
    CallAt(c, 0x002FB3D0, 0x005B6DE1);  // 005B6DDC call 0x002FB3D0
    c.esi = c.eax;  // 005B6DE1 mov esi, eax
    c.esp = c.esp + 0x8u;  // 005B6DE3 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 005B6DE6 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 005B6DEC mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 005B6DF4 jz 0x005B6E0B
        c.eax = c.esp + 0x18u;  // 005B6DF6 lea eax, [esp+0x18]
        Push(c, c.eax);  // 005B6DFA push eax
        c.ecx = c.esp + 0x1Cu;  // 005B6DFB lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 005B6DFF push ecx
        c.ecx = c.esi;  // 005B6E00 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x005B6E07);  // 005B6E02 call 0x00461FE0
        c.ecx = c.esi;  // 005B6E07 mov ecx, esi
        goto loc_005B6E0D;  // 005B6E09 jmp 0x005B6E0D
    }
    c.ecx = 0u;  // 005B6E0B xor ecx, ecx
loc_005B6E0D:
    c.eax = R32(0x921E64u);  // 005B6E0D mov eax, [0x00921E64]
    c.eax = c.eax + 1u;  // 005B6E12 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005B6E13 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921E94u, c.ecx);  // 005B6E1B mov [0x00921E94], ecx
    W32(0x921E64u, c.eax);  // 005B6E21 mov [0x00921E64], eax
loc_005B6E26:
    c.edx = R32(c.esp + 0x20u);  // 005B6E26 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 005B6E2A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 005B6E2E mov esi, [esp+0x18]
    Push(c, c.edx);  // 005B6E32 push edx
    Push(c, c.eax);  // 005B6E33 push eax
    Push(c, c.esi);  // 005B6E34 push esi
    CallAt(c, 0x0045E7B0, 0x005B6E3A);  // 005B6E35 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 005B6E3A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 005B6E3E mov eax, esi
    c.esi = Pop(c);  // 005B6E40 pop esi
    W32(c.fs_base, c.ecx);  // 005B6E41 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B6E48 add esp, 0x10
    return Ret(c);  // 005B6E4B ret
}

// BroLvl_libeator_VarsA_Set_5B6E50 (005B6E50): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x5B6820(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_libeator_VarsA_Set_5B6E50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 005B6E50 push 0x00
    CallAt(c, 0x005B6820, 0x005B6E57);  // 005B6E52 call 0x005B6820
    c.ecx = R32(c.esp + 0xCu);  // 005B6E57 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 005B6E5B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 005B6E5F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 005B6E63 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 005B6E69 mov [esp+0x04], ecx
    if (ua != ub) {  // 005B6E6D jz 0x005B6E8D
        c.edx = c.esp + 0x8u;  // 005B6E6F lea edx, [esp+0x08]
        Push(c, c.edx);  // 005B6E73 push edx
        c.ecx = c.esp + 0x8u;  // 005B6E74 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 005B6E78 push ecx
        c.ecx = c.eax;  // 005B6E79 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x005B6E80);  // 005B6E7B call 0x00463DD0
        c.ecx = c.eax;  // 005B6E80 mov ecx, eax
        CallAt(c, 0x00460F80, 0x005B6E87);  // 005B6E82 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 005B6E87 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 005B6E8B mov [eax], edx
    }
    return Ret(c);  // 005B6E8D ret
}

// BroLvl_libeator_VarsA_Get_5B6E90 (005B6E90): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x5B6820(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_libeator_VarsA_Get_5B6E90(X86Context& c) {
    Push(c, c.ecx);  // 005B6E90 push ecx
    Push(c, 0x0u);  // 005B6E91 push 0x00
    CallAt(c, 0x005B6820, 0x005B6E98);  // 005B6E93 call 0x005B6820
    c.ecx = R32(c.esp + 0x10u);  // 005B6E98 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 005B6E9C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 005B6EA0 add esp, 0x04
    Push(c, c.ecx);  // 005B6EA3 push ecx
    Push(c, c.edx);  // 005B6EA4 push edx
    c.ecx = c.esp + 0x8u;  // 005B6EA5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005B6EA9 push ecx
    c.ecx = c.eax;  // 005B6EAA mov ecx, eax
    CallAt(c, 0x0045E840, 0x005B6EB1);  // 005B6EAC call 0x0045E840
    c.eax = R32(c.eax);  // 005B6EB1 mov eax, [eax]
    c.ecx = Pop(c);  // 005B6EB3 pop ecx
    return Ret(c);  // 005B6EB4 ret
}

// BroLvl_libeator_VarsB_SetFloat_5B6EC0 (005B6EC0): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x5B68D0(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_libeator_VarsB_SetFloat_5B6EC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 005B6EC0 push ecx
    Push(c, 0x0u);  // 005B6EC1 push 0x00
    CallAt(c, 0x005B68D0, 0x005B6EC8);  // 005B6EC3 call 0x005B68D0
    c.ecx = R32(c.esp + 0x10u);  // 005B6EC8 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 005B6ECC movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 005B6ED2 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 005B6ED6 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 005B6EDA add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 005B6EE0 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 005B6EE5 mov [esp+0x0C], ecx
    if (ua != ub) {  // 005B6EE9 jz 0x005B6F08
        c.edx = c.esp + 0x10u;  // 005B6EEB lea edx, [esp+0x10]
        Push(c, c.edx);  // 005B6EEF push edx
        c.ecx = c.esp + 0x10u;  // 005B6EF0 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 005B6EF4 push ecx
        c.ecx = c.eax;  // 005B6EF5 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x005B6EFC);  // 005B6EF7 call 0x00463EA0
        c.ecx = c.eax;  // 005B6EFC mov ecx, eax
        CallAt(c, 0x00460FD0, 0x005B6F03);  // 005B6EFE call 0x00460FD0
        c.edx = R32(c.esp);  // 005B6F03 mov edx, [esp]
        W32(c.eax, c.edx);  // 005B6F06 mov [eax], edx
    }
    c.ecx = Pop(c);  // 005B6F08 pop ecx
    return Ret(c);  // 005B6F09 ret
}

// BroLvl_libeator_VarsB_GetFloat_5B6F10 (005B6F10): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x5B68D0(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_libeator_VarsB_GetFloat_5B6F10(X86Context& c) {
    Push(c, c.ecx);  // 005B6F10 push ecx
    Push(c, 0x0u);  // 005B6F11 push 0x00
    CallAt(c, 0x005B68D0, 0x005B6F18);  // 005B6F13 call 0x005B68D0
    c.ecx = R32(c.esp + 0x10u);  // 005B6F18 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 005B6F1C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 005B6F20 add esp, 0x04
    Push(c, c.ecx);  // 005B6F23 push ecx
    Push(c, c.edx);  // 005B6F24 push edx
    c.ecx = c.esp + 0x8u;  // 005B6F25 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005B6F29 push ecx
    c.ecx = c.eax;  // 005B6F2A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x005B6F31);  // 005B6F2C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 005B6F31 fld [eax]
    c.ecx = Pop(c);  // 005B6F33 pop ecx
    return Ret(c);  // 005B6F34 ret
}

// BroLvl_libeator_VarsA_Set_5B6F40 (005B6F40): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x5B6980(0) (HashMap_Index_PROLOGUE_3, then 0x461080) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_libeator_VarsA_Set_5B6F40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 005B6F40 push 0x00
    CallAt(c, 0x005B6980, 0x005B6F47);  // 005B6F42 call 0x005B6980
    c.ecx = R32(c.esp + 0xCu);  // 005B6F47 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 005B6F4B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 005B6F4F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 005B6F53 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 005B6F59 mov [esp+0x04], ecx
    if (ua != ub) {  // 005B6F5D jz 0x005B6F7D
        c.edx = c.esp + 0x8u;  // 005B6F5F lea edx, [esp+0x08]
        Push(c, c.edx);  // 005B6F63 push edx
        c.ecx = c.esp + 0x8u;  // 005B6F64 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 005B6F68 push ecx
        c.ecx = c.eax;  // 005B6F69 mov ecx, eax
        CallAt(c, 0x00464040, 0x005B6F70);  // 005B6F6B call 0x00464040
        c.ecx = c.eax;  // 005B6F70 mov ecx, eax
        CallAt(c, 0x00461080, 0x005B6F77);  // 005B6F72 call 0x00461080
        c.edx = R32(c.esp + 0xCu);  // 005B6F77 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 005B6F7B mov [eax], edx
    }
    return Ret(c);  // 005B6F7D ret
}

// BroLvl_libeator_VarsC_Get_5B6F80 (005B6F80): level variable accessor +0x30: (result, key, default) 0x45E970 (result, key, default) on the map of 0x5B6980(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_libeator_VarsC_Get_5B6F80(X86Context& c) {
    Push(c, c.esi);  // 005B6F80 push esi
    Push(c, 0x0u);  // 005B6F81 push 0x00
    CallAt(c, 0x005B6980, 0x005B6F88);  // 005B6F83 call 0x005B6980
    c.ecx = R32(c.esp + 0x14u);  // 005B6F88 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 005B6F8C mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 005B6F90 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 005B6F94 add esp, 0x04
    Push(c, c.ecx);  // 005B6F97 push ecx
    Push(c, c.edx);  // 005B6F98 push edx
    Push(c, c.esi);  // 005B6F99 push esi
    c.ecx = c.eax;  // 005B6F9A mov ecx, eax
    CallAt(c, 0x0045E970, 0x005B6FA1);  // 005B6F9C call 0x0045E970
    c.eax = c.esi;  // 005B6FA1 mov eax, esi
    c.esi = Pop(c);  // 005B6FA3 pop esi
    return Ret(c);  // 005B6FA4 ret
}

// StaticHashMap_921EA4_CreateOrDestroy_LIBEATOR (005B6FB0): (byte destroy) with destroy 0 and no map at [0x00921EA4] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921E64] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00921EA4] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921EA4_CreateOrDestroy_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005B6FB0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 005B6FB6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 005B6FBA push 0xFFFFFFFF
    Push(c, 0x34E1CBu);  // 005B6FBC push 0x34E1CB
    Push(c, c.eax);  // 005B6FC1 push eax
    c.eax = R32(0x921EA4u);  // 005B6FC2 mov eax, [0x00921EA4]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 005B6FC9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005B6FD0 push esi
    if (ua == 0) {  // 005B6FD1 jnz 0x005B701E
        if ((c.ecx & 0xFF) != 0) goto loc_005B7048;  // 005B6FD5 jnz 0x005B7048
        Push(c, 0x4u);  // 005B6FD7 push 0x04
        Push(c, 0x28u);  // 005B6FD9 push 0x28
        CallAt(c, 0x002FB3D0, 0x005B6FE0);  // 005B6FDB call 0x002FB3D0
        c.esi = c.eax;  // 005B6FE0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005B6FE2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 005B6FE5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 005B6FEB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 005B6FF3 jz 0x005B7011
            c.eax = c.esp + 0x14u;  // 005B6FF5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 005B6FF9 push eax
            c.ecx = c.esp + 0x18u;  // 005B6FFA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 005B6FFE push ecx
            c.ecx = c.esi;  // 005B6FFF mov ecx, esi
            CallAt(c, 0x00463100, 0x005B7006);  // 005B7001 call 0x00463100
            c.ecx = R32(0x921E64u);  // 005B7006 mov ecx, [0x00921E64]
            c.eax = c.esi;  // 005B700C mov eax, esi
            c.ecx = c.ecx + 1u;  // 005B700E inc ecx
            goto loc_005B703D;  // 005B700F jmp 0x005B703D
        }
        c.ecx = R32(0x921E64u);  // 005B7011 mov ecx, [0x00921E64]
        c.esi = 0u;  // 005B7017 xor esi, esi
        c.eax = c.esi;  // 005B7019 mov eax, esi
        c.ecx = c.ecx + 1u;  // 005B701B inc ecx
        goto loc_005B703D;  // 005B701C jmp 0x005B703D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_005B7048;  // 005B7020 jz 0x005B7048
    c.ecx = c.eax;  // 005B7022 mov ecx, eax
    c.esi = c.eax;  // 005B7024 mov esi, eax
    CallAt(c, 0x00462490, 0x005B702B);  // 005B7026 call 0x00462490
    Push(c, c.esi);  // 005B702B push esi
    CallAt(c, 0x002F5E10, 0x005B7031);  // 005B702C call 0x002F5E10
    c.ecx = R32(0x921E64u);  // 005B7031 mov ecx, [0x00921E64]
    c.esp = c.esp + 0x4u;  // 005B7037 add esp, 0x04
    c.eax = 0u;  // 005B703A xor eax, eax
    c.ecx = c.ecx - 1u;  // 005B703C dec ecx
loc_005B703D:
    W32(0x921EA4u, c.eax);  // 005B703D mov [0x00921EA4], eax
    W32(0x921E64u, c.ecx);  // 005B7042 mov [0x00921E64], ecx
loc_005B7048:
    c.ecx = R32(c.esp + 0x4u);  // 005B7048 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B704C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B7053 pop esi
    c.esp = c.esp + 0xCu;  // 005B7054 add esp, 0x0C
    return Ret(c);  // 005B7057 ret
}

// StaticHashMap_921EA8_CreateOrDestroy_LIBEATOR (005B7060): (byte destroy) with destroy 0 and no map at [0x00921EA8] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921E64] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00921EA8] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921EA8_CreateOrDestroy_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005B7060 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 005B7066 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 005B706A push 0xFFFFFFFF
    Push(c, 0x34E1CBu);  // 005B706C push 0x34E1CB
    Push(c, c.eax);  // 005B7071 push eax
    c.eax = R32(0x921EA8u);  // 005B7072 mov eax, [0x00921EA8]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 005B7079 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005B7080 push esi
    if (ua == 0) {  // 005B7081 jnz 0x005B70CE
        if ((c.ecx & 0xFF) != 0) goto loc_005B70F8;  // 005B7085 jnz 0x005B70F8
        Push(c, 0x4u);  // 005B7087 push 0x04
        Push(c, 0x28u);  // 005B7089 push 0x28
        CallAt(c, 0x002FB3D0, 0x005B7090);  // 005B708B call 0x002FB3D0
        c.esi = c.eax;  // 005B7090 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005B7092 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 005B7095 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 005B709B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 005B70A3 jz 0x005B70C1
            c.eax = c.esp + 0x14u;  // 005B70A5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 005B70A9 push eax
            c.ecx = c.esp + 0x18u;  // 005B70AA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 005B70AE push ecx
            c.ecx = c.esi;  // 005B70AF mov ecx, esi
            CallAt(c, 0x00463180, 0x005B70B6);  // 005B70B1 call 0x00463180
            c.ecx = R32(0x921E64u);  // 005B70B6 mov ecx, [0x00921E64]
            c.eax = c.esi;  // 005B70BC mov eax, esi
            c.ecx = c.ecx + 1u;  // 005B70BE inc ecx
            goto loc_005B70ED;  // 005B70BF jmp 0x005B70ED
        }
        c.ecx = R32(0x921E64u);  // 005B70C1 mov ecx, [0x00921E64]
        c.esi = 0u;  // 005B70C7 xor esi, esi
        c.eax = c.esi;  // 005B70C9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 005B70CB inc ecx
        goto loc_005B70ED;  // 005B70CC jmp 0x005B70ED
    }
    if ((c.ecx & 0xFF) == 0) goto loc_005B70F8;  // 005B70D0 jz 0x005B70F8
    c.ecx = c.eax;  // 005B70D2 mov ecx, eax
    c.esi = c.eax;  // 005B70D4 mov esi, eax
    CallAt(c, 0x00462500, 0x005B70DB);  // 005B70D6 call 0x00462500
    Push(c, c.esi);  // 005B70DB push esi
    CallAt(c, 0x002F5E10, 0x005B70E1);  // 005B70DC call 0x002F5E10
    c.ecx = R32(0x921E64u);  // 005B70E1 mov ecx, [0x00921E64]
    c.esp = c.esp + 0x4u;  // 005B70E7 add esp, 0x04
    c.eax = 0u;  // 005B70EA xor eax, eax
    c.ecx = c.ecx - 1u;  // 005B70EC dec ecx
loc_005B70ED:
    W32(0x921EA8u, c.eax);  // 005B70ED mov [0x00921EA8], eax
    W32(0x921E64u, c.ecx);  // 005B70F2 mov [0x00921E64], ecx
loc_005B70F8:
    c.ecx = R32(c.esp + 0x4u);  // 005B70F8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B70FC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B7103 pop esi
    c.esp = c.esp + 0xCu;  // 005B7104 add esp, 0x0C
    return Ret(c);  // 005B7107 ret
}

// StaticHashMap_921EAC_CreateOrDestroy_LIBEATOR (005B7110): (byte destroy) with destroy 0 and no map at [0x00921EAC] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921E64] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00921EAC] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921EAC_CreateOrDestroy_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005B7110 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 005B7116 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 005B711A push 0xFFFFFFFF
    Push(c, 0x34E1CBu);  // 005B711C push 0x34E1CB
    Push(c, c.eax);  // 005B7121 push eax
    c.eax = R32(0x921EACu);  // 005B7122 mov eax, [0x00921EAC]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 005B7129 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005B7130 push esi
    if (ua == 0) {  // 005B7131 jnz 0x005B717E
        if ((c.ecx & 0xFF) != 0) goto loc_005B71A8;  // 005B7135 jnz 0x005B71A8
        Push(c, 0x4u);  // 005B7137 push 0x04
        Push(c, 0x28u);  // 005B7139 push 0x28
        CallAt(c, 0x002FB3D0, 0x005B7140);  // 005B713B call 0x002FB3D0
        c.esi = c.eax;  // 005B7140 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005B7142 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 005B7145 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 005B714B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 005B7153 jz 0x005B7171
            c.eax = c.esp + 0x14u;  // 005B7155 lea eax, [esp+0x14]
            Push(c, c.eax);  // 005B7159 push eax
            c.ecx = c.esp + 0x18u;  // 005B715A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 005B715E push ecx
            c.ecx = c.esi;  // 005B715F mov ecx, esi
            CallAt(c, 0x00463100, 0x005B7166);  // 005B7161 call 0x00463100
            c.ecx = R32(0x921E64u);  // 005B7166 mov ecx, [0x00921E64]
            c.eax = c.esi;  // 005B716C mov eax, esi
            c.ecx = c.ecx + 1u;  // 005B716E inc ecx
            goto loc_005B719D;  // 005B716F jmp 0x005B719D
        }
        c.ecx = R32(0x921E64u);  // 005B7171 mov ecx, [0x00921E64]
        c.esi = 0u;  // 005B7177 xor esi, esi
        c.eax = c.esi;  // 005B7179 mov eax, esi
        c.ecx = c.ecx + 1u;  // 005B717B inc ecx
        goto loc_005B719D;  // 005B717C jmp 0x005B719D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_005B71A8;  // 005B7180 jz 0x005B71A8
    c.ecx = c.eax;  // 005B7182 mov ecx, eax
    c.esi = c.eax;  // 005B7184 mov esi, eax
    CallAt(c, 0x00462490, 0x005B718B);  // 005B7186 call 0x00462490
    Push(c, c.esi);  // 005B718B push esi
    CallAt(c, 0x002F5E10, 0x005B7191);  // 005B718C call 0x002F5E10
    c.ecx = R32(0x921E64u);  // 005B7191 mov ecx, [0x00921E64]
    c.esp = c.esp + 0x4u;  // 005B7197 add esp, 0x04
    c.eax = 0u;  // 005B719A xor eax, eax
    c.ecx = c.ecx - 1u;  // 005B719C dec ecx
loc_005B719D:
    W32(0x921EACu, c.eax);  // 005B719D mov [0x00921EAC], eax
    W32(0x921E64u, c.ecx);  // 005B71A2 mov [0x00921E64], ecx
loc_005B71A8:
    c.ecx = R32(c.esp + 0x4u);  // 005B71A8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B71AC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B71B3 pop esi
    c.esp = c.esp + 0xCu;  // 005B71B4 add esp, 0x0C
    return Ret(c);  // 005B71B7 ret
}

// StaticHashMap_921EB0_CreateOrDestroy_LIBEATOR (005B71C0): (byte destroy) with destroy 0 and no map at [0x00921EB0] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921E64] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00921EB0] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921EB0_CreateOrDestroy_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005B71C0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 005B71C6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 005B71CA push 0xFFFFFFFF
    Push(c, 0x34E1CBu);  // 005B71CC push 0x34E1CB
    Push(c, c.eax);  // 005B71D1 push eax
    c.eax = R32(0x921EB0u);  // 005B71D2 mov eax, [0x00921EB0]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 005B71D9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005B71E0 push esi
    if (ua == 0) {  // 005B71E1 jnz 0x005B722E
        if ((c.ecx & 0xFF) != 0) goto loc_005B7258;  // 005B71E5 jnz 0x005B7258
        Push(c, 0x4u);  // 005B71E7 push 0x04
        Push(c, 0x28u);  // 005B71E9 push 0x28
        CallAt(c, 0x002FB3D0, 0x005B71F0);  // 005B71EB call 0x002FB3D0
        c.esi = c.eax;  // 005B71F0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005B71F2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 005B71F5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 005B71FB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 005B7203 jz 0x005B7221
            c.eax = c.esp + 0x14u;  // 005B7205 lea eax, [esp+0x14]
            Push(c, c.eax);  // 005B7209 push eax
            c.ecx = c.esp + 0x18u;  // 005B720A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 005B720E push ecx
            c.ecx = c.esi;  // 005B720F mov ecx, esi
            CallAt(c, 0x00463180, 0x005B7216);  // 005B7211 call 0x00463180
            c.ecx = R32(0x921E64u);  // 005B7216 mov ecx, [0x00921E64]
            c.eax = c.esi;  // 005B721C mov eax, esi
            c.ecx = c.ecx + 1u;  // 005B721E inc ecx
            goto loc_005B724D;  // 005B721F jmp 0x005B724D
        }
        c.ecx = R32(0x921E64u);  // 005B7221 mov ecx, [0x00921E64]
        c.esi = 0u;  // 005B7227 xor esi, esi
        c.eax = c.esi;  // 005B7229 mov eax, esi
        c.ecx = c.ecx + 1u;  // 005B722B inc ecx
        goto loc_005B724D;  // 005B722C jmp 0x005B724D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_005B7258;  // 005B7230 jz 0x005B7258
    c.ecx = c.eax;  // 005B7232 mov ecx, eax
    c.esi = c.eax;  // 005B7234 mov esi, eax
    CallAt(c, 0x00462500, 0x005B723B);  // 005B7236 call 0x00462500
    Push(c, c.esi);  // 005B723B push esi
    CallAt(c, 0x002F5E10, 0x005B7241);  // 005B723C call 0x002F5E10
    c.ecx = R32(0x921E64u);  // 005B7241 mov ecx, [0x00921E64]
    c.esp = c.esp + 0x4u;  // 005B7247 add esp, 0x04
    c.eax = 0u;  // 005B724A xor eax, eax
    c.ecx = c.ecx - 1u;  // 005B724C dec ecx
loc_005B724D:
    W32(0x921EB0u, c.eax);  // 005B724D mov [0x00921EB0], eax
    W32(0x921E64u, c.ecx);  // 005B7252 mov [0x00921E64], ecx
loc_005B7258:
    c.ecx = R32(c.esp + 0x4u);  // 005B7258 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B725C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B7263 pop esi
    c.esp = c.esp + 0xCu;  // 005B7264 add esp, 0x0C
    return Ret(c);  // 005B7267 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00567040) { decomp::BroLvl_libeator_Nop_567040(ctx); }
DECOMP_FUNC(00567050) { decomp::BroLvl_libeator_Nop_567050(ctx); }
DECOMP_FUNC(00567080) { decomp::BroLvl_libeator_Nop_567080(ctx); }
DECOMP_FUNC(00567090) { decomp::BroLvl_libeator_Nop_567090(ctx); }
DECOMP_FUNC(00567480) { decomp::BroLvl_libeator_Nop_567480(ctx); }
DECOMP_FUNC(005678B0) { decomp::BroLvl_libeator_LevelApi_Empty74(ctx); }
DECOMP_FUNC(00567940) { decomp::BroLvl_libeator_LevelApi_Empty74_567940(ctx); }
DECOMP_FUNC(00567950) { decomp::BroLvl_libeator_LevelApi_BothTrue(ctx); }
DECOMP_FUNC(005679D0) { decomp::BroLvl_libeator_LevelApi_IsAnimType(ctx); }
DECOMP_FUNC(00567A70) { decomp::BroLvl_libeator_LevelApi_AnimHandle(ctx); }
DECOMP_FUNC(00567AA0) { decomp::BroLvl_libeator_Nop_567AA0(ctx); }
DECOMP_FUNC(00567AB0) { decomp::BroLvl_libeator_Nop_567AB0(ctx); }
DECOMP_FUNC(00567B10) { decomp::BroLvl_libeator_Nop_567B10(ctx); }
DECOMP_FUNC(0056A720) { decomp::ScrField_77C745B5_LIBEATOR(ctx); }
DECOMP_FUNC(0056A760) { decomp::ScrField_AF656855_LIBEATOR(ctx); }
DECOMP_FUNC(0056A7B0) { decomp::ScrField_AF656855_IsDefined_LIBEATOR(ctx); }
DECOMP_FUNC(0056A810) { decomp::ScrField_0035AAF3_LIBEATOR(ctx); }
DECOMP_FUNC(0056A850) { decomp::ScrField_0035AAF3_IsDefined_LIBEATOR(ctx); }
DECOMP_FUNC(0056A8B0) { decomp::BroLvl_libeator_GetEntKey27B39948(ctx); }
DECOMP_FUNC(0056A8E0) { decomp::ScrField_49AA371A_LIBEATOR(ctx); }
DECOMP_FUNC(0056A930) { decomp::ScrField_7827B39E_LIBEATOR(ctx); }
DECOMP_FUNC(0056A980) { decomp::ScrField_06ED1731_LIBEATOR(ctx); }
DECOMP_FUNC(0056A9C0) { decomp::ScrField_06ED1731_IsDefined_LIBEATOR(ctx); }
DECOMP_FUNC(0056AA20) { decomp::ScrField_071A29A7_LIBEATOR(ctx); }
DECOMP_FUNC(0056AA70) { decomp::ScrField_06ED1732_LIBEATOR(ctx); }
DECOMP_FUNC(0056AAB0) { decomp::ScrField_06ED1732_IsDefined_LIBEATOR(ctx); }
DECOMP_FUNC(0056AB60) { decomp::BroLvl_libeator_GetEntKey0CE67DD8(ctx); }
DECOMP_FUNC(0056AB90) { decomp::ScrField_6425D7EE_LIBEATOR(ctx); }
DECOMP_FUNC(0056ABD0) { decomp::ScrField_A6289AC2_LIBEATOR(ctx); }
DECOMP_FUNC(0056AD00) { decomp::ScrField_8ECBBB75_LIBEATOR(ctx); }
DECOMP_FUNC(0056AD50) { decomp::ScrField_CAA8A9A7_LIBEATOR(ctx); }
DECOMP_FUNC(0056AE00) { decomp::ScrField_003768B8_LIBEATOR(ctx); }
DECOMP_FUNC(0056AE40) { decomp::ScrField_003768B8_IsDefined_LIBEATOR(ctx); }
DECOMP_FUNC(0056AEA0) { decomp::BroLvl_libeator_GetEntKey0CD4EFD7(ctx); }
DECOMP_FUNC(0056AED0) { decomp::ScrField_C51BB6D1_LIBEATOR(ctx); }
DECOMP_FUNC(0056AF10) { decomp::ScrField_EEB54044_LIBEATOR(ctx); }
DECOMP_FUNC(0056AFB0) { decomp::ScrField_E6F61FF2_LIBEATOR(ctx); }
DECOMP_FUNC(0056B000) { decomp::BroLvl_libeator_EntFlagE6F61FF2(ctx); }
DECOMP_FUNC(0056B060) { decomp::ScrField_58D2A901_LIBEATOR(ctx); }
DECOMP_FUNC(0056B0B0) { decomp::BroLvl_libeator_EntFlag58D2A901(ctx); }
DECOMP_FUNC(0056B110) { decomp::ScrField_06ED1733_LIBEATOR(ctx); }
DECOMP_FUNC(0056B150) { decomp::ScrField_06ED1733_IsDefined_LIBEATOR(ctx); }
DECOMP_FUNC(0056B200) { decomp::ScrField_E6A020C4_LIBEATOR(ctx); }
DECOMP_FUNC(0056B250) { decomp::BroLvl_libeator_EntFlagE6A020C4(ctx); }
DECOMP_FUNC(0056B2B0) { decomp::ScrField_0036B205_LIBEATOR(ctx); }
DECOMP_FUNC(0056B300) { decomp::ScrField_E61FE49B_LIBEATOR(ctx); }
DECOMP_FUNC(0056B350) { decomp::ScrField_B4730057_LIBEATOR(ctx); }
DECOMP_FUNC(0056B3A0) { decomp::ScrField_4D751CE9_LIBEATOR(ctx); }
DECOMP_FUNC(0056B3E0) { decomp::BroLvl_libeator_InitEntKeyFD2768EA(ctx); }
DECOMP_FUNC(0056B420) { decomp::ScrField_18D2A901_LIBEATOR(ctx); }
DECOMP_FUNC(0056B470) { decomp::BroLvl_libeator_EntFlag18D2A901(ctx); }
DECOMP_FUNC(0056B4D0) { decomp::ScrField_AE2893A2_LIBEATOR(ctx); }
DECOMP_FUNC(0056B520) { decomp::ScrField_AE2893A2_IsDefined_LIBEATOR(ctx); }
DECOMP_FUNC(0056B580) { decomp::ScrField_06FA29A7_LIBEATOR(ctx); }
DECOMP_FUNC(0056B630) { decomp::ScrField_003B894C_LIBEATOR(ctx); }
DECOMP_FUNC(0056B680) { decomp::ScrField_D41BEA7E_LIBEATOR(ctx); }
DECOMP_FUNC(0056B6C0) { decomp::ScrField_D41BEA7E_IsDefined_LIBEATOR(ctx); }
DECOMP_FUNC(0056B720) { decomp::ScrField_E62840C4_LIBEATOR(ctx); }
DECOMP_FUNC(0056B770) { decomp::ScrField_9EAB50E1_LIBEATOR(ctx); }
DECOMP_FUNC(0056B7B0) { decomp::ScrField_D8D2AA25_LIBEATOR(ctx); }
DECOMP_FUNC(0056B800) { decomp::BroLvl_libeator_EntFlagD8D2AA25(ctx); }
DECOMP_FUNC(0056B860) { decomp::ScrField_07095844_LIBEATOR(ctx); }
DECOMP_FUNC(0056B8A0) { decomp::ScrField_0648B2D0_LIBEATOR(ctx); }
DECOMP_FUNC(0056B990) { decomp::ScrField_98D2A901_LIBEATOR(ctx); }
DECOMP_FUNC(0056B9E0) { decomp::BroLvl_libeator_EntFlag98D2A901(ctx); }
DECOMP_FUNC(0056BA40) { decomp::ScrField_1CC429BB_LIBEATOR(ctx); }
DECOMP_FUNC(0056BA90) { decomp::BroLvl_libeator_EntFlag1CC429BB(ctx); }
DECOMP_FUNC(0056BAF0) { decomp::ScrField_890B89DE_LIBEATOR(ctx); }
DECOMP_FUNC(0056BB30) { decomp::BroLvl_libeator_GetEntKey6229C1E2(ctx); }
DECOMP_FUNC(00574E40) { decomp::BroLvl_libeator_StartThread567B20(ctx); }
DECOMP_FUNC(00574E70) { decomp::BroLvl_libeator_StartThread567C70(ctx); }
DECOMP_FUNC(00582150) { decomp::BroLvl_libeator_GetEntKey626BBA27(ctx); }
DECOMP_FUNC(00582180) { decomp::BroLvl_libeator_GetEntKeyF9364BE7(ctx); }
DECOMP_FUNC(00583530) { decomp::BroLvl_libeator_LevelApi_Empty74_583530(ctx); }
DECOMP_FUNC(0058E0B0) { decomp::BroLvl_libeator_LevelApi_Empty74_58E0B0(ctx); }
DECOMP_FUNC(00598DC0) { decomp::BroLvl_libeator_LevelApi_Empty74_598DC0(ctx); }
DECOMP_FUNC(00599CE0) { decomp::BroLvl_libeator_SetVarAccessors(ctx); }
DECOMP_FUNC(0059D630) { decomp::BroLvl_libeator_Shutdown(ctx); }
DECOMP_FUNC(0059FD50) { decomp::BroLvl_libeator_LevelApi_Empty74_59FD50(ctx); }
DECOMP_FUNC(005ABBB0) { decomp::BroLvl_libeator_StartThread5AA0F0(ctx); }
DECOMP_FUNC(005B4200) { decomp::std_fill_u32_LIBEATOR(ctx); }
DECOMP_FUNC(005B4220) { decomp::BroLvl_libeator_SetVtable7F48C4(ctx); }
DECOMP_FUNC(005B4260) { decomp::AeThreadFunctor4_ent_u_str_u_LIBEATOR_Ctor(ctx); }
DECOMP_FUNC(005B4690) { decomp::Scr_StartThread_ent_str_f_f_LIBEATOR(ctx); }
DECOMP_FUNC(005B4A10) { decomp::std_copy_backward_u32_LIBEATOR(ctx); }
DECOMP_FUNC(005B4A60) { decomp::BroLvl_libeator_DeletingDtor7F48C4(ctx); }
DECOMP_FUNC(005B4A80) { decomp::AeThreadFunctor_LIBEATOR_DeletingDtor(ctx); }
DECOMP_FUNC(005B4AA0) { decomp::AeThreadFunctor_LIBEATOR_DeletingDtor_5B4AA0(ctx); }
DECOMP_FUNC(005B4AC0) { decomp::BroLvl_libeator_Dtor_String10(ctx); }
DECOMP_FUNC(005B4B10) { decomp::BroLvl_libeator_SetVtable7F48D4(ctx); }
DECOMP_FUNC(005B4BA0) { decomp::std_uninitialized_copy_u32_LIBEATOR(ctx); }
DECOMP_FUNC(005B4BE0) { decomp::BroLvl_libeator_NewListHead34(ctx); }
DECOMP_FUNC(005B4C00) { decomp::BroLvl_libeator_List_Erase(ctx); }
DECOMP_FUNC(005B4C40) { decomp::std_list_Clear_Plain_LIBEATOR(ctx); }
DECOMP_FUNC(005B4C80) { decomp::BroLvl_libeator_NewListHead10(ctx); }
DECOMP_FUNC(005B4CA0) { decomp::BroLvl_libeator_NewPairNode(ctx); }
DECOMP_FUNC(005B4D70) { decomp::BroLvl_libeator_DynArray_At_Resize(ctx); }
DECOMP_FUNC(005B4E20) { decomp::std_uninitialized_fill_n_u32_LIBEATOR(ctx); }
DECOMP_FUNC(005B4F10) { decomp::BroLvl_libeator_UninitFillN(ctx); }
DECOMP_FUNC(005B4F40) { decomp::PtrVector_Erase_LIBEATOR(ctx); }
DECOMP_FUNC(005B4F80) { decomp::BroLvl_libeator_DynArray_Clear(ctx); }
DECOMP_FUNC(005B5020) { decomp::HashMap_Dtor_LIBEATOR(ctx); }
DECOMP_FUNC(005B5090) { decomp::std_list_IncSize_LIBEATOR(ctx); }
DECOMP_FUNC(005B5380) { decomp::std_list_IncSize_LIBEATOR_5B5380(ctx); }
DECOMP_FUNC(005B5420) { decomp::std_vector_Buy4_LIBEATOR(ctx); }
DECOMP_FUNC(005B54A0) { decomp::WordVector_Resize_LIBEATOR(ctx); }
DECOMP_FUNC(005B5510) { decomp::std_vector_ConstructN4_LIBEATOR(ctx); }
DECOMP_FUNC(005B5590) { decomp::BroLvl_libeator_ReleaseStringC(ctx); }
DECOMP_FUNC(005B55A0) { decomp::BroLvl_libeator_ReleaseStringC_5B55A0(ctx); }
DECOMP_FUNC(005B55B0) { decomp::std_list_InsertRange_LIBEATOR_5B55B0(ctx); }
DECOMP_FUNC(005B5660) { decomp::HashMap_Ctor_LIBEATOR(ctx); }
DECOMP_FUNC(005B5A40) { decomp::HashMap_CopyCtor_LIBEATOR(ctx); }
DECOMP_FUNC(005B5AB0) { decomp::std_list_Clear_LIBEATOR_5B5AB0(ctx); }
DECOMP_FUNC(005B5AF0) { decomp::std_list_Clear_LIBEATOR_5B5AF0(ctx); }
DECOMP_FUNC(005B5B70) { decomp::std_list_BuyNodeHashMap_LIBEATOR_5B5B70(ctx); }
DECOMP_FUNC(005B5C00) { decomp::std_list_BuyNodeHashMap_LIBEATOR_5B5C00(ctx); }
DECOMP_FUNC(005B5C90) { decomp::HashMap_Dtor_LIBEATOR_5B5C90(ctx); }
DECOMP_FUNC(005B5D00) { decomp::HashMap_Dtor_LIBEATOR_5B5D00(ctx); }
DECOMP_FUNC(005B5D70) { decomp::HashMap_Ctor_LIBEATOR_5B5D70(ctx); }
DECOMP_FUNC(005B5DF0) { decomp::HashMap_Ctor_LIBEATOR_5B5DF0(ctx); }
DECOMP_FUNC(005B6310) { decomp::HashMap_Index_LIBEATOR_5B6310(ctx); }
DECOMP_FUNC(005B63E0) { decomp::HashMap_Index_LIBEATOR_5B63E0(ctx); }
DECOMP_FUNC(005B64B0) { decomp::StaticHashMap_921E84_CreateOrDestroy_LIBEATOR(ctx); }
DECOMP_FUNC(005B6560) { decomp::StaticHashMap_921E88_CreateOrDestroy_LIBEATOR(ctx); }
DECOMP_FUNC(005B6610) { decomp::StaticHashMap_921E8C_CreateOrDestroy_LIBEATOR(ctx); }
DECOMP_FUNC(005B66C0) { decomp::StaticHashMap_921E90_CreateOrDestroy_LIBEATOR(ctx); }
DECOMP_FUNC(005B6770) { decomp::StaticHashMap_921E94_CreateOrDestroy_LIBEATOR(ctx); }
DECOMP_FUNC(005B6820) { decomp::StaticHashMap_921E98_CreateOrDestroy_LIBEATOR(ctx); }
DECOMP_FUNC(005B68D0) { decomp::StaticHashMap_921E9C_CreateOrDestroy_LIBEATOR(ctx); }
DECOMP_FUNC(005B6980) { decomp::StaticHashMap_921EA0_CreateOrDestroy_LIBEATOR(ctx); }
DECOMP_FUNC(005B6A30) { decomp::StaticHashMap_00921E84_SetString_LIBEATOR(ctx); }
DECOMP_FUNC(005B6AF0) { decomp::StaticHashMap_00921E84_Get_LIBEATOR(ctx); }
DECOMP_FUNC(005B6B90) { decomp::BroLvl_libeator_VarsA_Set(ctx); }
DECOMP_FUNC(005B6BD0) { decomp::BroLvl_libeator_VarsA_Get(ctx); }
DECOMP_FUNC(005B6C00) { decomp::BroLvl_libeator_VarsB_SetFloat(ctx); }
DECOMP_FUNC(005B6C50) { decomp::BroLvl_libeator_VarsB_GetFloat(ctx); }
DECOMP_FUNC(005B6C80) { decomp::BroLvl_libeator_VarsA_Set_5B6C80(ctx); }
DECOMP_FUNC(005B6CC0) { decomp::BroLvl_libeator_VarsC_Get(ctx); }
DECOMP_FUNC(005B6CF0) { decomp::StaticHashMap_00921E94_SetString_LIBEATOR(ctx); }
DECOMP_FUNC(005B6DB0) { decomp::StaticHashMap_00921E94_Get_LIBEATOR(ctx); }
DECOMP_FUNC(005B6E50) { decomp::BroLvl_libeator_VarsA_Set_5B6E50(ctx); }
DECOMP_FUNC(005B6E90) { decomp::BroLvl_libeator_VarsA_Get_5B6E90(ctx); }
DECOMP_FUNC(005B6EC0) { decomp::BroLvl_libeator_VarsB_SetFloat_5B6EC0(ctx); }
DECOMP_FUNC(005B6F10) { decomp::BroLvl_libeator_VarsB_GetFloat_5B6F10(ctx); }
DECOMP_FUNC(005B6F40) { decomp::BroLvl_libeator_VarsA_Set_5B6F40(ctx); }
DECOMP_FUNC(005B6F80) { decomp::BroLvl_libeator_VarsC_Get_5B6F80(ctx); }
DECOMP_FUNC(005B6FB0) { decomp::StaticHashMap_921EA4_CreateOrDestroy_LIBEATOR(ctx); }
DECOMP_FUNC(005B7060) { decomp::StaticHashMap_921EA8_CreateOrDestroy_LIBEATOR(ctx); }
DECOMP_FUNC(005B7110) { decomp::StaticHashMap_921EAC_CreateOrDestroy_LIBEATOR(ctx); }
DECOMP_FUNC(005B71C0) { decomp::StaticHashMap_921EB0_CreateOrDestroy_LIBEATOR(ctx); }
