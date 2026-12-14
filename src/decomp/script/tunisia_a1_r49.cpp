// script / TUNISIA mission section, agent 1 round 49: the tunisia level script's functions whose code is the same, instruction
// for instruction, as a PROLOGUE or ORAN function decompiled in rounds 38-48 (only the addresses differ: the section's own
// callees, globals, keys and vtables), drafted by tools/decomp/draft.py and reviewed against the game's listing (each
// line keeps the instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_tunisia_Nop_4B3D60 (004B3D60): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_tunisia_Nop_4B3D60(X86Context& c) {
    return Ret(c);  // 004B3D60 ret
}

// BroLvl_tunisia_LevelApi_Empty74 (004B3EB0): the level callback at +0x74: a tail jump to BroScr_EmptyFunc_77 (0x124AA0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_tunisia_LevelApi_Empty74(X86Context& c) {
    return Jump(c, 0x00124AA0);  // 004B3EB0 jmp 0x00124AA0
}

// BroLvl_tunisia_LevelApi_Empty74_4B3EC0 (004B3EC0): the level callback at +0x74: a tail jump to 0x124BC0 (0x124BC0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_tunisia_LevelApi_Empty74_4B3EC0(X86Context& c) {
    return Jump(c, 0x00124BC0);  // 004B3EC0 jmp 0x00124BC0
}

// BroLvl_tunisia_LevelApi_BothTrue (004B3ED0): the level callback at +0x5C: BroScr_ReturnTrue_2 (0x124BD0) called twice, al 1 when the second answers true (its low byte not 0), else 0 (the same code as BroLvl_prologue_LevelApi_BothTrue, 0x0041B890, of PROLOGUE)
void BroLvl_tunisia_LevelApi_BothTrue(X86Context& c) {
    CallAt(c, 0x00124BD0, 0x004B3ED5);  // 004B3ED0 call 0x00124BD0
    CallAt(c, 0x00124BD0, 0x004B3EDA);  // 004B3ED5 call 0x00124BD0
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 004B3EDC setnz al
    return Ret(c);  // 004B3EDF ret
}

// BroLvl_tunisia_EntHasNamedPart (004B3EE0): (i, ent, b) when i is below 17: the script interface's 0x922160 (ent, the i-th of 17 texts (0x7F49D4 .. 0x7F4948), b) is not 0; otherwise false (the same code as BroLvl_oran_EntHasNamedPart, 0x0046A1D0, of ORAN)
void BroLvl_tunisia_EntHasNamedPart(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x44u;  // 004B3EE0 sub esp, 0x44
    c.eax = R32(c.esp + 0x48u);  // 004B3EE3 mov eax, [esp+0x48]
    ua = c.eax; ub = 0x11u;
    W32(c.esp, 0x7F49D4u);  // 004B3EEA mov dword ptr [esp], 0x7F49D4
    W32(c.esp + 0x4u, 0x7F49C4u);  // 004B3EF1 mov dword ptr [esp+0x04], 0x7F49C4
    W32(c.esp + 0x8u, 0x7F49B0u);  // 004B3EF9 mov dword ptr [esp+0x08], 0x7F49B0
    W32(c.esp + 0xCu, 0x83A894u);  // 004B3F01 mov dword ptr [esp+0x0C], 0x83A894
    W32(c.esp + 0x10u, 0x7F49A8u);  // 004B3F09 mov dword ptr [esp+0x10], 0x7F49A8
    W32(c.esp + 0x14u, 0x7F8F00u);  // 004B3F11 mov dword ptr [esp+0x14], 0x7F8F00
    W32(c.esp + 0x18u, 0x7F8EE8u);  // 004B3F19 mov dword ptr [esp+0x18], 0x7F8EE8
    W32(c.esp + 0x1Cu, 0x7F8ECCu);  // 004B3F21 mov dword ptr [esp+0x1C], 0x7F8ECC
    W32(c.esp + 0x20u, 0x7F8EB0u);  // 004B3F29 mov dword ptr [esp+0x20], 0x7F8EB0
    W32(c.esp + 0x24u, 0x7F8E94u);  // 004B3F31 mov dword ptr [esp+0x24], 0x7F8E94
    W32(c.esp + 0x28u, 0x7F8E78u);  // 004B3F39 mov dword ptr [esp+0x28], 0x7F8E78
    W32(c.esp + 0x2Cu, 0x7F8E5Cu);  // 004B3F41 mov dword ptr [esp+0x2C], 0x7F8E5C
    W32(c.esp + 0x30u, 0x7F499Cu);  // 004B3F49 mov dword ptr [esp+0x30], 0x7F499C
    W32(c.esp + 0x34u, 0x7F4970u);  // 004B3F51 mov dword ptr [esp+0x34], 0x7F4970
    W32(c.esp + 0x38u, 0x7F4960u);  // 004B3F59 mov dword ptr [esp+0x38], 0x7F4960
    W32(c.esp + 0x3Cu, 0x7F4954u);  // 004B3F61 mov dword ptr [esp+0x3C], 0x7F4954
    W32(c.esp + 0x40u, 0x7F4948u);  // 004B3F69 mov dword ptr [esp+0x40], 0x7F4948
    if (int32_t(ua) < int32_t(ub)) {  // 004B3F71 jnl 0x004B3F93
        c.ecx = R32(c.esp + 0x50u);  // 004B3F73 mov ecx, [esp+0x50]
        c.edx = R32(c.esp + c.eax * 4);  // 004B3F77 mov edx, [esp+eax*4]
        c.eax = R32(c.esp + 0x4Cu);  // 004B3F7A mov eax, [esp+0x4C]
        Push(c, c.ecx);  // 004B3F7E push ecx
        Push(c, c.edx);  // 004B3F7F push edx
        Push(c, c.eax);  // 004B3F80 push eax
        CallAt(c, R32(0x922160u), 0x004B3F87);  // 004B3F81 call [0x00922160]
        c.esp = c.esp + 0xCu;  // 004B3F87 add esp, 0x0C
        SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 004B3F8C setnz al
        c.esp = c.esp + 0x44u;  // 004B3F8F add esp, 0x44
        return Ret(c);  // 004B3F92 ret
    }
    SetLow8(c.eax, 0u);  // 004B3F93 xor al, al
    c.esp = c.esp + 0x44u;  // 004B3F95 add esp, 0x44
    return Ret(c);  // 004B3F98 ret
}

// BroLvl_tunisia_Nop_4B3FA0 (004B3FA0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_tunisia_Nop_4B3FA0(X86Context& c) {
    return Ret(c);  // 004B3FA0 ret
}

// BroLvl_tunisia_Nop_4B3FB0 (004B3FB0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_tunisia_Nop_4B3FB0(X86Context& c) {
    return Ret(c);  // 004B3FB0 ret
}

// BroLvl_tunisia_Nop_4B3FC0 (004B3FC0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_tunisia_Nop_4B3FC0(X86Context& c) {
    return Ret(c);  // 004B3FC0 ret
}

// BroLvl_tunisia_EntDelete (004B69E0): (ent) a tail jump to the script interface's 0x92250C (the entity deleted) (the same code as BroLvl_oran_EntDelete, 0x0046BA90, of ORAN)
void BroLvl_tunisia_EntDelete(X86Context& c) {
    return Jump(c, R32(0x92250Cu));  // 004B69E0 jmp [0x0092250C]
}

// ScrField_D1FFDC84_TUNISIA (004BAA90): (ent) key 0xD1FFDC84 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_D1FFDC84_TUNISIA(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004BAA90 mov eax, [esp+0x04]
    Push(c, c.esi);  // 004BAA94 push esi
    Push(c, c.eax);  // 004BAA95 push eax
    CallAt(c, 0x0011DB20, 0x004BAA9B);  // 004BAA96 call 0x0011DB20
    c.esi = c.eax;  // 004BAA9B mov esi, eax
    c.esp = c.esp + 0x4u;  // 004BAA9D add esp, 0x04
    if (c.esi == 0) {  // 004BAAA2 jnz 0x004BAAA9
        c.esi = 0x922E94u;  // 004BAAA4 mov esi, 0x922E94
    }
    Push(c, 0xD1FFDC84u);  // 004BAAA9 push 0xD1FFDC84
    c.ecx = c.esi;  // 004BAAAE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004BAAB5);  // 004BAAB0 call 0x0011DB70
    if (c.eax == 0) {  // 004BAAB7 jnz 0x004BAACB
        c.eax = R32(0x922EC0u);  // 004BAAB9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 004BAABE push eax
        Push(c, 0xD1FFDC84u);  // 004BAABF push 0xD1FFDC84
        c.ecx = c.esi;  // 004BAAC4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004BAACB);  // 004BAAC6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004BAACB pop esi
    return Ret(c);  // 004BAACC ret
}

// ScrField_D4D42A1D_TUNISIA (004BAAD0): (ent) key 0xD4D42A1D of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_D4D42A1D_TUNISIA(X86Context& c) {
    Push(c, c.ecx);  // 004BAAD0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004BAAD1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004BAAD5 push esi
    Push(c, c.eax);  // 004BAAD6 push eax
    CallAt(c, 0x0011DB20, 0x004BAADC);  // 004BAAD7 call 0x0011DB20
    c.esi = c.eax;  // 004BAADC mov esi, eax
    c.esp = c.esp + 0x4u;  // 004BAADE add esp, 0x04
    if (c.esi == 0) {  // 004BAAE3 jnz 0x004BAAEA
        c.esi = 0x922E94u;  // 004BAAE5 mov esi, 0x922E94
    }
    Push(c, 0xD4D42A1Du);  // 004BAAEA push 0xD4D42A1D
    c.ecx = c.esi;  // 004BAAEF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004BAAF6);  // 004BAAF1 call 0x0011DB70
    if (c.eax == 0) {  // 004BAAF8 jnz 0x004BAB15
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004BAAFA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 004BAB00 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 004BAB04 mov edx, [esp+0x04]
        Push(c, c.edx);  // 004BAB08 push edx
        Push(c, 0xD4D42A1Du);  // 004BAB09 push 0xD4D42A1D
        c.ecx = c.esi;  // 004BAB0E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004BAB15);  // 004BAB10 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004BAB15 pop esi
    c.ecx = Pop(c);  // 004BAB16 pop ecx
    return Ret(c);  // 004BAB17 ret
}

// BroLvl_tunisia_EntFlagD4D42A1D (004BAB20): (esi out, ent) *out = whether the entity is valid (the script interface's 0x922214), has a key table (0x11DB20) and the table's entry D4D42A1D (ScriptKeyTable_Find, else the byte at 0x922ED0) is not 0; out returned (the same code as BroLvl_oran_EntFlag6E4EE086, 0x004705B0, of ORAN)
void BroLvl_tunisia_EntFlagD4D42A1D(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 004BAB20 push edi
    c.edi = R32(c.esp + 0x8u);  // 004BAB21 mov edi, [esp+0x08]
    Push(c, c.edi);  // 004BAB25 push edi
    CallAt(c, R32(0x922214u), 0x004BAB2C);  // 004BAB26 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BAB2C add esp, 0x04
    if (c.eax != 0) {  // 004BAB31 jz 0x004BAB40
        Push(c, c.edi);  // 004BAB33 push edi
        CallAt(c, 0x0011DB20, 0x004BAB39);  // 004BAB34 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004BAB39 add esp, 0x04
        if (c.eax != 0) goto loc_004BAB47;  // 004BAB3E jnz 0x004BAB47
    }
    W8(c.esi, uint8_t(0x0u));  // 004BAB40 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 004BAB43 mov eax, esi
    c.edi = Pop(c);  // 004BAB45 pop edi
    return Ret(c);  // 004BAB46 ret
loc_004BAB47:
    Push(c, 0xD4D42A1Du);  // 004BAB47 push 0xD4D42A1D
    c.ecx = c.eax;  // 004BAB4C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x004BAB53);  // 004BAB4E call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004BAB55 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 004BAB5B jz 0x004BAB6A
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 004BAB5D mov al, byte ptr [eax]
        SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 004BAB61 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 004BAB64 mov byte ptr [esi], al
        c.eax = c.esi;  // 004BAB66 mov eax, esi
        c.edi = Pop(c);  // 004BAB68 pop edi
        return Ret(c);  // 004BAB69 ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 004BAB6A mov al, cl
    SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 004BAB6E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 004BAB71 mov byte ptr [esi], al
    c.eax = c.esi;  // 004BAB73 mov eax, esi
    c.edi = Pop(c);  // 004BAB75 pop edi
    return Ret(c);  // 004BAB76 ret
}

// ScrField_D510F90E_TUNISIA (004BAB80): (ent) key 0xD510F90E of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_D510F90E_TUNISIA(X86Context& c) {
    Push(c, c.ecx);  // 004BAB80 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004BAB81 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004BAB85 push esi
    Push(c, c.eax);  // 004BAB86 push eax
    CallAt(c, 0x0011DB20, 0x004BAB8C);  // 004BAB87 call 0x0011DB20
    c.esi = c.eax;  // 004BAB8C mov esi, eax
    c.esp = c.esp + 0x4u;  // 004BAB8E add esp, 0x04
    if (c.esi == 0) {  // 004BAB93 jnz 0x004BAB9A
        c.esi = 0x922E94u;  // 004BAB95 mov esi, 0x922E94
    }
    Push(c, 0xD510F90Eu);  // 004BAB9A push 0xD510F90E
    c.ecx = c.esi;  // 004BAB9F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004BABA6);  // 004BABA1 call 0x0011DB70
    if (c.eax == 0) {  // 004BABA8 jnz 0x004BABBF
        c.ecx = c.esp + 0x4u;  // 004BABAA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 004BABAE push ecx
        Push(c, 0xD510F90Eu);  // 004BABAF push 0xD510F90E
        c.ecx = c.esi;  // 004BABB4 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 004BABB6 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x004BABBF);  // 004BABBA call 0x00458E10
    }
    c.esi = Pop(c);  // 004BABBF pop esi
    c.ecx = Pop(c);  // 004BABC0 pop ecx
    return Ret(c);  // 004BABC1 ret
}

// ScrField_CC9734DC_TUNISIA (004BACB0): (ent) key 0xCC9734DC of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_CC9734DC_TUNISIA(X86Context& c) {
    Push(c, c.ecx);  // 004BACB0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004BACB1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004BACB5 push esi
    Push(c, c.eax);  // 004BACB6 push eax
    CallAt(c, 0x0011DB20, 0x004BACBC);  // 004BACB7 call 0x0011DB20
    c.esi = c.eax;  // 004BACBC mov esi, eax
    c.esp = c.esp + 0x4u;  // 004BACBE add esp, 0x04
    if (c.esi == 0) {  // 004BACC3 jnz 0x004BACCA
        c.esi = 0x922E94u;  // 004BACC5 mov esi, 0x922E94
    }
    Push(c, 0xCC9734DCu);  // 004BACCA push 0xCC9734DC
    c.ecx = c.esi;  // 004BACCF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004BACD6);  // 004BACD1 call 0x0011DB70
    if (c.eax == 0) {  // 004BACD8 jnz 0x004BACEF
        c.ecx = c.esp + 0x4u;  // 004BACDA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 004BACDE push ecx
        Push(c, 0xCC9734DCu);  // 004BACDF push 0xCC9734DC
        c.ecx = c.esi;  // 004BACE4 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 004BACE6 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x004BACEF);  // 004BACEA call 0x00458E10
    }
    c.esi = Pop(c);  // 004BACEF pop esi
    c.ecx = Pop(c);  // 004BACF0 pop ecx
    return Ret(c);  // 004BACF1 ret
}

// BroLvl_tunisia_InitEntKeyFD2768EA (004BAD00): (ent) key 0xFD2768EA of the entity's script object (the empty table 0x922E94 when it has none) set to -1 (ScriptKeyTable_Set) when ScriptKeyTable_Find does not have it (the same code as BroLvl_prologue_InitEntKey714CEA67, 0x00422B60, of PROLOGUE)
void BroLvl_tunisia_InitEntKeyFD2768EA(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004BAD00 mov eax, [esp+0x04]
    Push(c, c.esi);  // 004BAD04 push esi
    Push(c, c.eax);  // 004BAD05 push eax
    CallAt(c, 0x0011DB20, 0x004BAD0B);  // 004BAD06 call 0x0011DB20
    c.esi = c.eax;  // 004BAD0B mov esi, eax
    c.esp = c.esp + 0x4u;  // 004BAD0D add esp, 0x04
    if (c.esi == 0) {  // 004BAD12 jnz 0x004BAD19
        c.esi = 0x922E94u;  // 004BAD14 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004BAD19 push 0xFD2768EA
    c.ecx = c.esi;  // 004BAD1E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004BAD25);  // 004BAD20 call 0x0011DB70
    if (c.eax == 0) {  // 004BAD27 jnz 0x004BAD37
        Push(c, 0xFFFFFFFFu);  // 004BAD29 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 004BAD2B push 0xFD2768EA
        c.ecx = c.esi;  // 004BAD30 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004BAD37);  // 004BAD32 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004BAD37 pop esi
    return Ret(c);  // 004BAD38 ret
}

// ScrField_2E267BEB_TUNISIA (004BAD40): (ent) key 0x2E267BEB of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_2E267BEB_TUNISIA(X86Context& c) {
    Push(c, c.ecx);  // 004BAD40 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004BAD41 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004BAD45 push esi
    Push(c, c.eax);  // 004BAD46 push eax
    CallAt(c, 0x0011DB20, 0x004BAD4C);  // 004BAD47 call 0x0011DB20
    c.esi = c.eax;  // 004BAD4C mov esi, eax
    c.esp = c.esp + 0x4u;  // 004BAD4E add esp, 0x04
    if (c.esi == 0) {  // 004BAD53 jnz 0x004BAD5A
        c.esi = 0x922E94u;  // 004BAD55 mov esi, 0x922E94
    }
    Push(c, 0x2E267BEBu);  // 004BAD5A push 0x2E267BEB
    c.ecx = c.esi;  // 004BAD5F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004BAD66);  // 004BAD61 call 0x0011DB70
    if (c.eax == 0) {  // 004BAD68 jnz 0x004BAD7F
        c.ecx = c.esp + 0x4u;  // 004BAD6A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 004BAD6E push ecx
        Push(c, 0x2E267BEBu);  // 004BAD6F push 0x2E267BEB
        c.ecx = c.esi;  // 004BAD74 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 004BAD76 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x004BAD7F);  // 004BAD7A call 0x00458E10
    }
    c.esi = Pop(c);  // 004BAD7F pop esi
    c.ecx = Pop(c);  // 004BAD80 pop ecx
    return Ret(c);  // 004BAD81 ret
}

// ScrField_2E267BEB_IsDefined_TUNISIA (004BAD90): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x2E267BEB naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_stuka_wing_IsDefined_PROLOGUE, 0x00422C90, of PROLOGUE)
void ScrField_2E267BEB_IsDefined_TUNISIA(X86Context& c) {
    Push(c, c.edi);  // 004BAD90 push edi
    c.edi = R32(c.esp + 0x8u);  // 004BAD91 mov edi, [esp+0x08]
    Push(c, c.edi);  // 004BAD95 push edi
    CallAt(c, R32(0x922214u), 0x004BAD9C);  // 004BAD96 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BAD9C add esp, 0x04
    if (c.eax != 0) {  // 004BADA1 jz 0x004BADB0
        Push(c, c.edi);  // 004BADA3 push edi
        CallAt(c, 0x0011DB20, 0x004BADA9);  // 004BADA4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004BADA9 add esp, 0x04
        if (c.eax != 0) goto loc_004BADB7;  // 004BADAE jnz 0x004BADB7
    }
    W8(c.esi, uint8_t(0x0u));  // 004BADB0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 004BADB3 mov eax, esi
    c.edi = Pop(c);  // 004BADB5 pop edi
    return Ret(c);  // 004BADB6 ret
loc_004BADB7:
    Push(c, 0x2E267BEBu);  // 004BADB7 push 0x2E267BEB
    c.ecx = c.eax;  // 004BADBC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x004BADC3);  // 004BADBE call 0x0011DB70
    if (c.eax != 0) {  // 004BADC5 jz 0x004BADCB
        c.eax = R32(c.eax);  // 004BADC7 mov eax, [eax]
        goto loc_004BADCD;  // 004BADC9 jmp 0x004BADCD
    }
    c.eax = 0u;  // 004BADCB xor eax, eax
loc_004BADCD:
    Push(c, c.eax);  // 004BADCD push eax
    CallAt(c, R32(0x922214u), 0x004BADD4);  // 004BADCE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BADD4 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 004BADD9 setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 004BADDC mov byte ptr [esi], al
    c.eax = c.esi;  // 004BADDE mov eax, esi
    c.edi = Pop(c);  // 004BADE0 pop edi
    return Ret(c);  // 004BADE1 ret
}

// BroLvl_tunisia_GetEntKey1B231515 (004BADF0): (ent) the value of key 0x1B231515 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_tunisia_GetEntKey1B231515(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004BADF0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 004BADF4 push eax
    CallAt(c, 0x0011DB20, 0x004BADFA);  // 004BADF5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004BADFA add esp, 0x04
    if (c.eax == 0) {  // 004BADFF jnz 0x004BAE06
        c.eax = 0x922E94u;  // 004BAE01 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 004BAE06 push 0x1B231515
    c.ecx = c.eax;  // 004BAE0B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x004BAE12);  // 004BAE0D call 0x00458DA0
    return Ret(c);  // 004BAE12 ret
}

// ScrField_0032BC4B_TUNISIA (004BAE20): (ent) key 0x032BC4B of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_0032BC4B_TUNISIA(X86Context& c) {
    Push(c, c.ecx);  // 004BAE20 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004BAE21 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004BAE25 push esi
    Push(c, c.eax);  // 004BAE26 push eax
    CallAt(c, 0x0011DB20, 0x004BAE2C);  // 004BAE27 call 0x0011DB20
    c.esi = c.eax;  // 004BAE2C mov esi, eax
    c.esp = c.esp + 0x4u;  // 004BAE2E add esp, 0x04
    if (c.esi == 0) {  // 004BAE33 jnz 0x004BAE3A
        c.esi = 0x922E94u;  // 004BAE35 mov esi, 0x922E94
    }
    Push(c, 0x32BC4Bu);  // 004BAE3A push 0x32BC4B
    c.ecx = c.esi;  // 004BAE3F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004BAE46);  // 004BAE41 call 0x0011DB70
    if (c.eax == 0) {  // 004BAE48 jnz 0x004BAE5F
        c.ecx = c.esp + 0x4u;  // 004BAE4A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 004BAE4E push ecx
        Push(c, 0x32BC4Bu);  // 004BAE4F push 0x32BC4B
        c.ecx = c.esi;  // 004BAE54 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 004BAE56 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x004BAE5F);  // 004BAE5A call 0x00458E10
    }
    c.esi = Pop(c);  // 004BAE5F pop esi
    c.ecx = Pop(c);  // 004BAE60 pop ecx
    return Ret(c);  // 004BAE61 ret
}

// ScrField_0032BC4B_IsDefined_TUNISIA (004BAE70): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x032BC4B naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_stuka_wing_IsDefined_PROLOGUE, 0x00422C90, of PROLOGUE)
void ScrField_0032BC4B_IsDefined_TUNISIA(X86Context& c) {
    Push(c, c.edi);  // 004BAE70 push edi
    c.edi = R32(c.esp + 0x8u);  // 004BAE71 mov edi, [esp+0x08]
    Push(c, c.edi);  // 004BAE75 push edi
    CallAt(c, R32(0x922214u), 0x004BAE7C);  // 004BAE76 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BAE7C add esp, 0x04
    if (c.eax != 0) {  // 004BAE81 jz 0x004BAE90
        Push(c, c.edi);  // 004BAE83 push edi
        CallAt(c, 0x0011DB20, 0x004BAE89);  // 004BAE84 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004BAE89 add esp, 0x04
        if (c.eax != 0) goto loc_004BAE97;  // 004BAE8E jnz 0x004BAE97
    }
    W8(c.esi, uint8_t(0x0u));  // 004BAE90 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 004BAE93 mov eax, esi
    c.edi = Pop(c);  // 004BAE95 pop edi
    return Ret(c);  // 004BAE96 ret
loc_004BAE97:
    Push(c, 0x32BC4Bu);  // 004BAE97 push 0x32BC4B
    c.ecx = c.eax;  // 004BAE9C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x004BAEA3);  // 004BAE9E call 0x0011DB70
    if (c.eax != 0) {  // 004BAEA5 jz 0x004BAEAB
        c.eax = R32(c.eax);  // 004BAEA7 mov eax, [eax]
        goto loc_004BAEAD;  // 004BAEA9 jmp 0x004BAEAD
    }
    c.eax = 0u;  // 004BAEAB xor eax, eax
loc_004BAEAD:
    Push(c, c.eax);  // 004BAEAD push eax
    CallAt(c, R32(0x922214u), 0x004BAEB4);  // 004BAEAE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BAEB4 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 004BAEB9 setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 004BAEBC mov byte ptr [esi], al
    c.eax = c.esi;  // 004BAEBE mov eax, esi
    c.edi = Pop(c);  // 004BAEC0 pop edi
    return Ret(c);  // 004BAEC1 ret
}

// ScrField_7B6F1CB4_TUNISIA (004BAED0): (ent) key 0x7B6F1CB4 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_7B6F1CB4_TUNISIA(X86Context& c) {
    Push(c, c.ecx);  // 004BAED0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004BAED1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004BAED5 push esi
    Push(c, c.eax);  // 004BAED6 push eax
    CallAt(c, 0x0011DB20, 0x004BAEDC);  // 004BAED7 call 0x0011DB20
    c.esi = c.eax;  // 004BAEDC mov esi, eax
    c.esp = c.esp + 0x4u;  // 004BAEDE add esp, 0x04
    if (c.esi == 0) {  // 004BAEE3 jnz 0x004BAEEA
        c.esi = 0x922E94u;  // 004BAEE5 mov esi, 0x922E94
    }
    Push(c, 0x7B6F1CB4u);  // 004BAEEA push 0x7B6F1CB4
    c.ecx = c.esi;  // 004BAEEF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004BAEF6);  // 004BAEF1 call 0x0011DB70
    if (c.eax == 0) {  // 004BAEF8 jnz 0x004BAF15
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004BAEFA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 004BAF00 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 004BAF04 mov edx, [esp+0x04]
        Push(c, c.edx);  // 004BAF08 push edx
        Push(c, 0x7B6F1CB4u);  // 004BAF09 push 0x7B6F1CB4
        c.ecx = c.esi;  // 004BAF0E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004BAF15);  // 004BAF10 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004BAF15 pop esi
    c.ecx = Pop(c);  // 004BAF16 pop ecx
    return Ret(c);  // 004BAF17 ret
}

// ScrField_ED4F70C4_TUNISIA (004BAF20): (ent) key 0xED4F70C4 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_ED4F70C4_TUNISIA(X86Context& c) {
    Push(c, c.ecx);  // 004BAF20 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004BAF21 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004BAF25 push esi
    Push(c, c.eax);  // 004BAF26 push eax
    CallAt(c, 0x0011DB20, 0x004BAF2C);  // 004BAF27 call 0x0011DB20
    c.esi = c.eax;  // 004BAF2C mov esi, eax
    c.esp = c.esp + 0x4u;  // 004BAF2E add esp, 0x04
    if (c.esi == 0) {  // 004BAF33 jnz 0x004BAF3A
        c.esi = 0x922E94u;  // 004BAF35 mov esi, 0x922E94
    }
    Push(c, 0xED4F70C4u);  // 004BAF3A push 0xED4F70C4
    c.ecx = c.esi;  // 004BAF3F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004BAF46);  // 004BAF41 call 0x0011DB70
    if (c.eax == 0) {  // 004BAF48 jnz 0x004BAF65
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004BAF4A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 004BAF50 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 004BAF54 mov edx, [esp+0x04]
        Push(c, c.edx);  // 004BAF58 push edx
        Push(c, 0xED4F70C4u);  // 004BAF59 push 0xED4F70C4
        c.ecx = c.esi;  // 004BAF5E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004BAF65);  // 004BAF60 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004BAF65 pop esi
    c.ecx = Pop(c);  // 004BAF66 pop ecx
    return Ret(c);  // 004BAF67 ret
}

// BroLvl_tunisia_LevelApi_AnimHandle (004BAF70): the level callback at +0x58: (a, hi, b, lo) the function at 0x4BA8A0 with (a, b, 0, hi << 16 + lo); returns what that returns (the same code as BroLvl_prologue_LevelApi_AnimHandle, 0x0041B9B0, of PROLOGUE)
void BroLvl_tunisia_LevelApi_AnimHandle(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 004BAF70 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x10u);  // 004BAF74 mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 004BAF78 mov ecx, [esp+0x0C]
    c.eax = c.eax << 16u;  // 004BAF7C shl eax, 0x10
    c.eax = c.eax + c.edx;  // 004BAF7F add eax, edx
    c.edx = R32(c.esp + 0x4u);  // 004BAF81 mov edx, [esp+0x04]
    Push(c, c.eax);  // 004BAF85 push eax
    Push(c, 0x0u);  // 004BAF86 push 0x00
    Push(c, c.ecx);  // 004BAF88 push ecx
    Push(c, c.edx);  // 004BAF89 push edx
    CallAt(c, 0x004BA8A0, 0x004BAF8F);  // 004BAF8A call 0x004BA8A0
    c.esp = c.esp + 0x10u;  // 004BAF8F add esp, 0x10
    return Ret(c);  // 004BAF92 ret
}

// BroLvl_tunisia_SetEntHashAndRun (004C7DC0): (ent) the text at 0x7FE86C hashed (Scr_HashName), the script interface's 0x9221C0 (ent, 0xE2A210CF, the hash), then 0x4C7420 (the same code as BroLvl_oran_SetEntHashAndRun, 0x0048F580, of ORAN)
void BroLvl_tunisia_SetEntHashAndRun(X86Context& c) {
    Push(c, c.ecx);  // 004C7DC0 push ecx
    c.eax = c.esp;  // 004C7DC1 lea eax, [esp]
    Push(c, 0x7FE86Cu);  // 004C7DC4 push 0x7FE86C
    Push(c, c.eax);  // 004C7DC9 push eax
    CallAt(c, 0x0011D890, 0x004C7DCF);  // 004C7DCA call 0x0011D890
    c.eax = R32(c.eax);  // 004C7DCF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 004C7DD1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 004C7DD5 push eax
    Push(c, 0xE2A210CFu);  // 004C7DD6 push 0xE2A210CF
    Push(c, c.ecx);  // 004C7DDB push ecx
    CallAt(c, R32(0x9221C0u), 0x004C7DE2);  // 004C7DDC call [0x009221C0]
    CallAt(c, 0x004C7420, 0x004C7DE7);  // 004C7DE2 call 0x004C7420
    c.esp = c.esp + 0x18u;  // 004C7DE7 add esp, 0x18
    return Ret(c);  // 004C7DEA ret
}

// BroLvl_tunisia_GetEntKey5E241A2A (004C9B90): (ent) the value of key 0x5E241A2A in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_tunisia_GetEntKey5E241A2A(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004C9B90 mov eax, [esp+0x04]
    Push(c, c.eax);  // 004C9B94 push eax
    CallAt(c, 0x0011DB20, 0x004C9B9A);  // 004C9B95 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004C9B9A add esp, 0x04
    if (c.eax == 0) {  // 004C9B9F jnz 0x004C9BA6
        c.eax = 0x922E94u;  // 004C9BA1 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 004C9BA6 push 0x5E241A2A
    c.ecx = c.eax;  // 004C9BAB mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004C9BB2);  // 004C9BAD call 0x0045CD50
    return Ret(c);  // 004C9BB2 ret
}

// ScrField_5E241A2A_IsDefined_TUNISIA (004C9BC0): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x5E241A2A naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_targets_IsDefined_PROLOGUE, 0x00432D30, of PROLOGUE)
void ScrField_5E241A2A_IsDefined_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 004C9BC0 sub esp, 0x0C
    Push(c, c.edi);  // 004C9BC3 push edi
    c.edi = R32(c.esp + 0x14u);  // 004C9BC4 mov edi, [esp+0x14]
    Push(c, c.edi);  // 004C9BC8 push edi
    CallAt(c, R32(0x922214u), 0x004C9BCF);  // 004C9BC9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C9BCF add esp, 0x04
    if (c.eax != 0) {  // 004C9BD4 jz 0x004C9BE3
        Push(c, c.edi);  // 004C9BD6 push edi
        CallAt(c, 0x0011DB20, 0x004C9BDC);  // 004C9BD7 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004C9BDC add esp, 0x04
        if (c.eax != 0) goto loc_004C9BED;  // 004C9BE1 jnz 0x004C9BED
    }
    W8(c.esi, uint8_t(0x0u));  // 004C9BE3 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 004C9BE6 mov eax, esi
    c.edi = Pop(c);  // 004C9BE8 pop edi
    c.esp = c.esp + 0xCu;  // 004C9BE9 add esp, 0x0C
    return Ret(c);  // 004C9BEC ret
loc_004C9BED:
    Push(c, 0x5E241A2Au);  // 004C9BED push 0x5E241A2A
    c.ecx = c.esp + 0x8u;  // 004C9BF2 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004C9BF6 push ecx
    c.ecx = c.eax;  // 004C9BF7 mov ecx, eax
    CallAt(c, 0x0045CD00, 0x004C9BFE);  // 004C9BF9 call 0x0045CD00
    c.edi = R32(c.eax + 0x4u);  // 004C9BFE mov edi, [eax+0x04]
    SetLow8(c.eax, (c.edi != 0) ? 1u : 0u);  // 004C9C03 setnz al
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 004C9C08 mov eax, [esp+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 004C9C0C setnz dl
    ua = c.eax;
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 004C9C11 mov byte ptr [esi], dl
    if (ua != 0) {  // 004C9C13 jz 0x004C9C1E
        Push(c, c.eax);  // 004C9C15 push eax
        CallAt(c, 0x002F5E10, 0x004C9C1B);  // 004C9C16 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C9C1B add esp, 0x04
    }
    c.eax = c.esi;  // 004C9C1E mov eax, esi
    c.edi = Pop(c);  // 004C9C20 pop edi
    c.esp = c.esp + 0xCu;  // 004C9C21 add esp, 0x0C
    return Ret(c);  // 004C9C24 ret
}

// BroLvl_tunisia_GetEntKeyC5121AEE (004C9C30): (ent) the value of key 0xC5121AEE in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_tunisia_GetEntKeyC5121AEE(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004C9C30 mov eax, [esp+0x04]
    Push(c, c.eax);  // 004C9C34 push eax
    CallAt(c, 0x0011DB20, 0x004C9C3A);  // 004C9C35 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004C9C3A add esp, 0x04
    if (c.eax == 0) {  // 004C9C3F jnz 0x004C9C46
        c.eax = 0x922E94u;  // 004C9C41 mov eax, 0x922E94
    }
    Push(c, 0xC5121AEEu);  // 004C9C46 push 0xC5121AEE
    c.ecx = c.eax;  // 004C9C4B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004C9C52);  // 004C9C4D call 0x0045CD50
    return Ret(c);  // 004C9C52 ret
}

// BroLvl_tunisia_GetEntKeyB527D7F6 (004C9C60): (ent) the value of key 0xB527D7F6 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_tunisia_GetEntKeyB527D7F6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004C9C60 mov eax, [esp+0x04]
    Push(c, c.eax);  // 004C9C64 push eax
    CallAt(c, 0x0011DB20, 0x004C9C6A);  // 004C9C65 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004C9C6A add esp, 0x04
    if (c.eax == 0) {  // 004C9C6F jnz 0x004C9C76
        c.eax = 0x922E94u;  // 004C9C71 mov eax, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004C9C76 push 0xB527D7F6
    c.ecx = c.eax;  // 004C9C7B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004C9C82);  // 004C9C7D call 0x0045CD50
    return Ret(c);  // 004C9C82 ret
}

// ScrField_B527D7F6_IsDefined_TUNISIA (004C9C90): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0xB527D7F6 naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_targets_IsDefined_PROLOGUE, 0x00432D30, of PROLOGUE)
void ScrField_B527D7F6_IsDefined_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 004C9C90 sub esp, 0x0C
    Push(c, c.edi);  // 004C9C93 push edi
    c.edi = R32(c.esp + 0x14u);  // 004C9C94 mov edi, [esp+0x14]
    Push(c, c.edi);  // 004C9C98 push edi
    CallAt(c, R32(0x922214u), 0x004C9C9F);  // 004C9C99 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C9C9F add esp, 0x04
    if (c.eax != 0) {  // 004C9CA4 jz 0x004C9CB3
        Push(c, c.edi);  // 004C9CA6 push edi
        CallAt(c, 0x0011DB20, 0x004C9CAC);  // 004C9CA7 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004C9CAC add esp, 0x04
        if (c.eax != 0) goto loc_004C9CBD;  // 004C9CB1 jnz 0x004C9CBD
    }
    W8(c.esi, uint8_t(0x0u));  // 004C9CB3 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 004C9CB6 mov eax, esi
    c.edi = Pop(c);  // 004C9CB8 pop edi
    c.esp = c.esp + 0xCu;  // 004C9CB9 add esp, 0x0C
    return Ret(c);  // 004C9CBC ret
loc_004C9CBD:
    Push(c, 0xB527D7F6u);  // 004C9CBD push 0xB527D7F6
    c.ecx = c.esp + 0x8u;  // 004C9CC2 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004C9CC6 push ecx
    c.ecx = c.eax;  // 004C9CC7 mov ecx, eax
    CallAt(c, 0x0045CD00, 0x004C9CCE);  // 004C9CC9 call 0x0045CD00
    c.edi = R32(c.eax + 0x4u);  // 004C9CCE mov edi, [eax+0x04]
    SetLow8(c.eax, (c.edi != 0) ? 1u : 0u);  // 004C9CD3 setnz al
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 004C9CD8 mov eax, [esp+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 004C9CDC setnz dl
    ua = c.eax;
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 004C9CE1 mov byte ptr [esi], dl
    if (ua != 0) {  // 004C9CE3 jz 0x004C9CEE
        Push(c, c.eax);  // 004C9CE5 push eax
        CallAt(c, 0x002F5E10, 0x004C9CEB);  // 004C9CE6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C9CEB add esp, 0x04
    }
    c.eax = c.esi;  // 004C9CEE mov eax, esi
    c.edi = Pop(c);  // 004C9CF0 pop edi
    c.esp = c.esp + 0xCu;  // 004C9CF1 add esp, 0x0C
    return Ret(c);  // 004C9CF4 ret
}

// BroLvl_tunisia_GetEntKeyCBA2ABE2 (004DB630): (ent) the value of key 0xCBA2ABE2 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x4E9B30 (0x4E9B30) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_tunisia_GetEntKeyCBA2ABE2(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004DB630 mov eax, [esp+0x04]
    Push(c, c.eax);  // 004DB634 push eax
    CallAt(c, 0x0011DB20, 0x004DB63A);  // 004DB635 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004DB63A add esp, 0x04
    if (c.eax == 0) {  // 004DB63F jnz 0x004DB646
        c.eax = 0x922E94u;  // 004DB641 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 004DB646 push 0xCBA2ABE2
    c.ecx = c.eax;  // 004DB64B mov ecx, eax
    CallAt(c, 0x004E9B30, 0x004DB652);  // 004DB64D call 0x004E9B30
    return Ret(c);  // 004DB652 ret
}

// BroLvl_tunisia_RunSetup4E71A0 (004E71A0): 0x4E2EE0, 0x4E3510, 0x4E3B40 and 0x4E4170 called, then a tail jump to 0x4E47A0 (the same code as BroLvl_oran_RunSetup49F670, 0x0049F670, of ORAN)
void BroLvl_tunisia_RunSetup4E71A0(X86Context& c) {
    CallAt(c, 0x004E2EE0, 0x004E71A5);  // 004E71A0 call 0x004E2EE0
    CallAt(c, 0x004E3510, 0x004E71AA);  // 004E71A5 call 0x004E3510
    CallAt(c, 0x004E3B40, 0x004E71AF);  // 004E71AA call 0x004E3B40
    CallAt(c, 0x004E4170, 0x004E71B4);  // 004E71AF call 0x004E4170
    return Jump(c, 0x004E47A0);  // 004E71B4 jmp 0x004E47A0
}

// BroLvl_tunisia_SetVarAccessors (004E7520): (table) the level variable accessors put in the table's slots +0x14 to +0x50 (0x4EA1B0 to 0x4EA700) (the same code as BroLvl_prologue_SetVarAccessors, 0x004533D0, of PROLOGUE)
void BroLvl_tunisia_SetVarAccessors(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004E7520 mov eax, [esp+0x04]
    W32(c.eax + 0x14u, 0x4EA1B0u);  // 004E7524 mov dword ptr [eax+0x14], 0x4EA1B0
    W32(c.eax + 0x18u, 0x4EA270u);  // 004E752B mov dword ptr [eax+0x18], 0x4EA270
    W32(c.eax + 0x1Cu, 0x4EA310u);  // 004E7532 mov dword ptr [eax+0x1C], 0x4EA310
    W32(c.eax + 0x20u, 0x4EA350u);  // 004E7539 mov dword ptr [eax+0x20], 0x4EA350
    W32(c.eax + 0x24u, 0x4EA380u);  // 004E7540 mov dword ptr [eax+0x24], 0x4EA380
    W32(c.eax + 0x28u, 0x4EA3D0u);  // 004E7547 mov dword ptr [eax+0x28], 0x4EA3D0
    W32(c.eax + 0x2Cu, 0x4EA400u);  // 004E754E mov dword ptr [eax+0x2C], 0x4EA400
    W32(c.eax + 0x30u, 0x4EA440u);  // 004E7555 mov dword ptr [eax+0x30], 0x4EA440
    W32(c.eax + 0x34u, 0x4EA470u);  // 004E755C mov dword ptr [eax+0x34], 0x4EA470
    W32(c.eax + 0x38u, 0x4EA530u);  // 004E7563 mov dword ptr [eax+0x38], 0x4EA530
    W32(c.eax + 0x3Cu, 0x4EA5D0u);  // 004E756A mov dword ptr [eax+0x3C], 0x4EA5D0
    W32(c.eax + 0x40u, 0x4EA610u);  // 004E7571 mov dword ptr [eax+0x40], 0x4EA610
    W32(c.eax + 0x44u, 0x4EA640u);  // 004E7578 mov dword ptr [eax+0x44], 0x4EA640
    W32(c.eax + 0x48u, 0x4EA690u);  // 004E757F mov dword ptr [eax+0x48], 0x4EA690
    W32(c.eax + 0x4Cu, 0x4EA6C0u);  // 004E7586 mov dword ptr [eax+0x4C], 0x4EA6C0
    W32(c.eax + 0x50u, 0x4EA700u);  // 004E758D mov dword ptr [eax+0x50], 0x4EA700
    return Ret(c);  // 004E7594 ret
}

// BroLvl_tunisia_Shutdown (004E8A10): the objects at 0x921D74 and 0x921D78, when there are any, deleted (their deleting destructor, flag 1); the words 0x921D6C, 0x921D70, 0x921D74, 0x921D78, 0x922EE0, 0x922EE4, 0x922EF8 and 0x922EFC cleared; the twelve static hash maps destroyed (the section's StaticHashMap_..._CreateOrDestroy_TUNISIA functions with 1) (the same code as BroLvl_oran_Shutdown, 0x004A6E10, of ORAN)
void BroLvl_tunisia_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x921D74u);  // 004E8A10 mov ecx, [0x00921D74]
    Push(c, c.esi);  // 004E8A16 push esi
    c.esi = 0u;  // 004E8A17 xor esi, esi
    if (c.ecx != c.esi) {  // 004E8A1B jz 0x004E8A23
        c.eax = R32(c.ecx);  // 004E8A1D mov eax, [ecx]
        Push(c, 0x1u);  // 004E8A1F push 0x01
        CallAt(c, R32(c.eax), 0x004E8A23);  // 004E8A21 call [eax]
    }
    c.ecx = R32(0x921D78u);  // 004E8A23 mov ecx, [0x00921D78]
    ua = c.ecx; ub = c.esi;
    W32(0x921D74u, c.esi);  // 004E8A2B mov [0x00921D74], esi
    W32(0x921D6Cu, c.esi);  // 004E8A31 mov [0x00921D6C], esi
    W32(0x922EF8u, c.esi);  // 004E8A37 mov [0x00922EF8], esi
    W32(0x922EE0u, c.esi);  // 004E8A3D mov [0x00922EE0], esi
    if (ua != ub) {  // 004E8A43 jz 0x004E8A4B
        c.edx = R32(c.ecx);  // 004E8A45 mov edx, [ecx]
        Push(c, 0x1u);  // 004E8A47 push 0x01
        CallAt(c, R32(c.edx), 0x004E8A4B);  // 004E8A49 call [edx]
    }
    Push(c, 0x1u);  // 004E8A4B push 0x01
    W32(0x921D78u, c.esi);  // 004E8A4D mov [0x00921D78], esi
    W32(0x921D70u, c.esi);  // 004E8A53 mov [0x00921D70], esi
    W32(0x922EFCu, c.esi);  // 004E8A59 mov [0x00922EFC], esi
    W32(0x922EE4u, c.esi);  // 004E8A5F mov [0x00922EE4], esi
    CallAt(c, 0x004E9C30, 0x004E8A6A);  // 004E8A65 call 0x004E9C30
    Push(c, 0x1u);  // 004E8A6A push 0x01
    CallAt(c, 0x004EA730, 0x004E8A71);  // 004E8A6C call 0x004EA730
    Push(c, 0x1u);  // 004E8A71 push 0x01
    CallAt(c, 0x004EA7E0, 0x004E8A78);  // 004E8A73 call 0x004EA7E0
    Push(c, 0x1u);  // 004E8A78 push 0x01
    CallAt(c, 0x004E9CE0, 0x004E8A7F);  // 004E8A7A call 0x004E9CE0
    Push(c, 0x1u);  // 004E8A7F push 0x01
    CallAt(c, 0x004E9D90, 0x004E8A86);  // 004E8A81 call 0x004E9D90
    Push(c, 0x1u);  // 004E8A86 push 0x01
    CallAt(c, 0x004E9E40, 0x004E8A8D);  // 004E8A88 call 0x004E9E40
    Push(c, 0x1u);  // 004E8A8D push 0x01
    CallAt(c, 0x004E9EF0, 0x004E8A94);  // 004E8A8F call 0x004E9EF0
    Push(c, 0x1u);  // 004E8A94 push 0x01
    CallAt(c, 0x004EA890, 0x004E8A9B);  // 004E8A96 call 0x004EA890
    Push(c, 0x1u);  // 004E8A9B push 0x01
    CallAt(c, 0x004E9FA0, 0x004E8AA2);  // 004E8A9D call 0x004E9FA0
    Push(c, 0x1u);  // 004E8AA2 push 0x01
    CallAt(c, 0x004EA940, 0x004E8AA9);  // 004E8AA4 call 0x004EA940
    Push(c, 0x1u);  // 004E8AA9 push 0x01
    CallAt(c, 0x004EA050, 0x004E8AB0);  // 004E8AAB call 0x004EA050
    Push(c, 0x1u);  // 004E8AB0 push 0x01
    CallAt(c, 0x004EA100, 0x004E8AB7);  // 004E8AB2 call 0x004EA100
    c.esp = c.esp + 0x30u;  // 004E8AB7 add esp, 0x30
    c.esi = Pop(c);  // 004E8ABA pop esi
    return Ret(c);  // 004E8ABB ret
}

// AeThreadFunctor3_ent_i_f_Invoke_TUNISIA (004E9420): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor3_ent_i_f_Invoke, 0x00459290, of PROLOGUE)
void AeThreadFunctor3_ent_i_f_Invoke_TUNISIA(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 004E9420 mov eax, [ecx+0x10]
    c.edx = R32(c.ecx + 0xCu);  // 004E9423 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 004E9426 push eax
    Push(c, c.edx);  // 004E9427 push edx
    c.edx = R32(c.ecx + 0x8u);  // 004E9428 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 004E942B push ecx
    c.eax = c.esp;  // 004E942C mov eax, esp
    W32(c.eax, c.edx);  // 004E942E mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x004E9433);  // 004E9430 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 004E9433 add esp, 0x0C
    return Ret(c);  // 004E9436 ret
}

// Scr_StartThread_ent_str_f_f_TUNISIA (004E9500): (ent, body, arguments...) a thread functor (vtable 0x7FCED8, built by 0x4E9320) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004E9500 push 0xFFFFFFFF
    Push(c, 0x345CEBu);  // 004E9502 push 0x345CEB
    c.eax = R32(c.fs_base);  // 004E9507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004E950D push eax
    W32(c.fs_base, c.esp);  // 004E950E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004E9515 push ecx
    Push(c, 0x18u);  // 004E9516 push 0x18
    CallAt(c, R32(0x922928u), 0x004E951E);  // 004E9518 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E951E add esp, 0x04
    W32(c.esp, c.eax);  // 004E9521 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 004E9526 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 004E952E jz 0x004E9552
        c.ecx = R32(c.esp + 0x34u);  // 004E9530 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 004E9534 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 004E9538 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 004E9539 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 004E953D push edx
        Push(c, c.ecx);  // 004E953E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 004E953F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 004E9543 lea edx, [esp+0x34]
        Push(c, c.edx);  // 004E9547 push edx
        Push(c, c.ecx);  // 004E9548 push ecx
        c.ecx = c.eax;  // 004E9549 mov ecx, eax
        CallAt(c, 0x004E9320, 0x004E9550);  // 004E954B call 0x004E9320
        goto loc_004E9554;  // 004E9550 jmp 0x004E9554
    }
    c.eax = 0u;  // 004E9552 xor eax, eax
loc_004E9554:
    c.edx = R32(c.esp + 0x14u);  // 004E9554 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 004E9558 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 004E955C push edx
    c.edx = R32(c.esp + 0x20u);  // 004E955D mov edx, [esp+0x20]
    Push(c, c.eax);  // 004E9561 push eax
    c.eax = R32(c.esp + 0x30u);  // 004E9562 mov eax, [esp+0x30]
    Push(c, c.eax);  // 004E9566 push eax
    c.eax = R32(c.esp + 0x24u);  // 004E9567 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 004E956B push ecx
    Push(c, c.edx);  // 004E956C push edx
    Push(c, c.eax);  // 004E956D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004E956E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x004E957C);  // 004E9576 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 004E957C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 004E9580 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 004E9587 add esp, 0x28
    return Ret(c);  // 004E958A ret
}

// Scr_StartThread_ent_ent_ent_TUNISIA (004E9590): (ent, body, arguments...) a thread functor (vtable 0x7FCEE4) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_ent_ent_PROLOGUE, 0x0045A620, of PROLOGUE)
void Scr_StartThread_ent_ent_ent_TUNISIA(X86Context& c) {
    Push(c, 0x14u);  // 004E9590 push 0x14
    CallAt(c, R32(0x922928u), 0x004E9598);  // 004E9592 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 004E9598 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004E959C add esp, 0x04
    if (c.eax != 0) {  // 004E95A1 jz 0x004E95C7
        c.edx = R32(c.esp + 0x14u);  // 004E95A3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 004E95A7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 004E95AA mov edx, [esp+0x1C]
        W32(c.eax, 0x7FCEE4u);  // 004E95AE mov dword ptr [eax], 0x7FCEE4
        W32(c.eax + 0x8u, c.ecx);  // 004E95B4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 004E95B7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 004E95B9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 004E95BC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 004E95C0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 004E95C2 mov [eax+0x10], edx
        goto loc_004E95C9;  // 004E95C5 jmp 0x004E95C9
    }
    c.eax = 0u;  // 004E95C7 xor eax, eax
loc_004E95C9:
    c.edx = R32(c.esp + 0x4u);  // 004E95C9 mov edx, [esp+0x04]
    Push(c, c.edx);  // 004E95CD push edx
    c.edx = R32(c.esp + 0xCu);  // 004E95CE mov edx, [esp+0x0C]
    Push(c, c.eax);  // 004E95D2 push eax
    c.eax = R32(c.esp + 0x18u);  // 004E95D3 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 004E95D7 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 004E95D8 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 004E95DC push eax
    Push(c, c.ecx);  // 004E95DD push ecx
    Push(c, c.edx);  // 004E95DE push edx
    CallAt(c, R32(0x92216Cu), 0x004E95E5);  // 004E95DF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004E95E5 add esp, 0x18
    return Ret(c);  // 004E95E8 ret
}

// Scr_StartThread_ent_str_f_f_TUNISIA_4E95F0 (004E95F0): (ent, body, arguments...) a thread functor (vtable 0x7FCEF0, built by 0x4E9440) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_TUNISIA_4E95F0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004E95F0 push 0xFFFFFFFF
    Push(c, 0x345CEBu);  // 004E95F2 push 0x345CEB
    c.eax = R32(c.fs_base);  // 004E95F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004E95FD push eax
    W32(c.fs_base, c.esp);  // 004E95FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004E9605 push ecx
    Push(c, 0x18u);  // 004E9606 push 0x18
    CallAt(c, R32(0x922928u), 0x004E960E);  // 004E9608 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E960E add esp, 0x04
    W32(c.esp, c.eax);  // 004E9611 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 004E9616 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 004E961E jz 0x004E9642
        c.ecx = R32(c.esp + 0x34u);  // 004E9620 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 004E9624 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 004E9628 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 004E9629 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 004E962D push edx
        Push(c, c.ecx);  // 004E962E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 004E962F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 004E9633 lea edx, [esp+0x34]
        Push(c, c.edx);  // 004E9637 push edx
        Push(c, c.ecx);  // 004E9638 push ecx
        c.ecx = c.eax;  // 004E9639 mov ecx, eax
        CallAt(c, 0x004E9440, 0x004E9640);  // 004E963B call 0x004E9440
        goto loc_004E9644;  // 004E9640 jmp 0x004E9644
    }
    c.eax = 0u;  // 004E9642 xor eax, eax
loc_004E9644:
    c.edx = R32(c.esp + 0x14u);  // 004E9644 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 004E9648 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 004E964C push edx
    c.edx = R32(c.esp + 0x20u);  // 004E964D mov edx, [esp+0x20]
    Push(c, c.eax);  // 004E9651 push eax
    c.eax = R32(c.esp + 0x30u);  // 004E9652 mov eax, [esp+0x30]
    Push(c, c.eax);  // 004E9656 push eax
    c.eax = R32(c.esp + 0x24u);  // 004E9657 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 004E965B push ecx
    Push(c, c.edx);  // 004E965C push edx
    Push(c, c.eax);  // 004E965D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004E965E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x004E966C);  // 004E9666 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 004E966C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 004E9670 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 004E9677 add esp, 0x28
    return Ret(c);  // 004E967A ret
}

// AeThreadFunctor_TUNISIA_Dtor (004E9710): (ecx functor) its script strings at +0x10 and +0xC released (ScriptString_Release) and its vtable set to 0x7F48D4 (an SEH frame) (the same code as AeThreadFunctor_PROLOGUE_Dtor, 0x0045BF10, of PROLOGUE)
void AeThreadFunctor_TUNISIA_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004E9710 push 0xFFFFFFFF
    Push(c, 0x345C83u);  // 004E9712 push 0x345C83
    c.eax = R32(c.fs_base);  // 004E9717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004E971D push eax
    W32(c.fs_base, c.esp);  // 004E971E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004E9725 push ecx
    Push(c, c.esi);  // 004E9726 push esi
    c.esi = c.ecx;  // 004E9727 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004E9729 mov [esp+0x04], esi
    c.ecx = c.esi + 0x10u;  // 004E972D lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0x1u);  // 004E9730 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x004E973D);  // 004E9738 call 0x0011D640
    c.ecx = c.esi + 0xCu;  // 004E973D lea ecx, [esi+0x0C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 004E9740 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x004E974A);  // 004E9745 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 004E974A mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 004E974E mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 004E9754 pop esi
    W32(c.fs_base, c.ecx);  // 004E9755 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004E975C add esp, 0x10
    return Ret(c);  // 004E975F ret
}

// AeThreadFunctor_TUNISIA_DeletingDtor (004E9760): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_TUNISIA_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 004E9760 push esi
    c.esi = c.ecx;  // 004E9761 mov esi, ecx
    CallAt(c, 0x004E9780, 0x004E9768);  // 004E9763 call 0x004E9780
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 004E976D jz 0x004E9779
        Push(c, c.esi);  // 004E976F push esi
        CallAt(c, R32(0x92292Cu), 0x004E9776);  // 004E9770 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 004E9776 add esp, 0x04
    }
    c.eax = c.esi;  // 004E9779 mov eax, esi
    c.esi = Pop(c);  // 004E977B pop esi
    return Ret(c, 0x4);  // 004E977C ret 0x04
}

// BroLvl_tunisia_SetVtable7F48D4 (004E9780): (ecx object) its vtable set to 0x7F48D4 (the same code as BroLvl_prologue_SetVtable7F48C4, 0x00458FC0, of PROLOGUE)
void BroLvl_tunisia_SetVtable7F48D4(X86Context& c) {
    W32(c.ecx, 0x7F48D4u);  // 004E9780 mov dword ptr [ecx], 0x7F48D4
    return Ret(c);  // 004E9786 ret
}

// AeThreadFunctor_TUNISIA_DeletingDtor_4E9790 (004E9790): (ecx functor, flags; ret 4) its destructor (0x4E9710) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_TUNISIA_DeletingDtor_4E9790(X86Context& c) {
    Push(c, c.esi);  // 004E9790 push esi
    c.esi = c.ecx;  // 004E9791 mov esi, ecx
    CallAt(c, 0x004E9710, 0x004E9798);  // 004E9793 call 0x004E9710
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 004E979D jz 0x004E97A9
        Push(c, c.esi);  // 004E979F push esi
        CallAt(c, R32(0x92292Cu), 0x004E97A6);  // 004E97A0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 004E97A6 add esp, 0x04
    }
    c.eax = c.esi;  // 004E97A9 mov eax, esi
    c.esi = Pop(c);  // 004E97AB pop esi
    return Ret(c, 0x4);  // 004E97AC ret 0x04
}

// AeThreadFunctor_TUNISIA_DeletingDtor_4E9890 (004E9890): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_TUNISIA_DeletingDtor_4E9890(X86Context& c) {
    Push(c, c.esi);  // 004E9890 push esi
    c.esi = c.ecx;  // 004E9891 mov esi, ecx
    CallAt(c, 0x004E98B0, 0x004E9898);  // 004E9893 call 0x004E98B0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 004E989D jz 0x004E98A9
        Push(c, c.esi);  // 004E989F push esi
        CallAt(c, R32(0x92292Cu), 0x004E98A6);  // 004E98A0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 004E98A6 add esp, 0x04
    }
    c.eax = c.esi;  // 004E98A9 mov eax, esi
    c.esi = Pop(c);  // 004E98AB pop esi
    return Ret(c, 0x4);  // 004E98AC ret 0x04
}

// BroLvl_tunisia_FreeNamedValue (004E9AA0): (p) when p is not 0: its name string at +0x20 released (0x45F220, ecx p) and p given back to the script heap (Scr_Free) (the same code as BroLvl_prologue_FreeNamedValue, 0x0045BC80, of PROLOGUE)
void BroLvl_tunisia_FreeNamedValue(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 004E9AA0 mov ecx, [esp+0x04]
    ua = c.ecx;
    Push(c, c.esi);  // 004E9AA6 push esi
    c.esi = c.ecx;  // 004E9AA7 mov esi, ecx
    if (ua != 0) {  // 004E9AA9 jz 0x004E9AB9
        CallAt(c, 0x0045F220, 0x004E9AB0);  // 004E9AAB call 0x0045F220
        Push(c, c.esi);  // 004E9AB0 push esi
        CallAt(c, 0x002F5E10, 0x004E9AB6);  // 004E9AB1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004E9AB6 add esp, 0x04
    }
    c.esi = Pop(c);  // 004E9AB9 pop esi
    return Ret(c);  // 004E9ABA ret
}

// StaticHashMap_921D8C_CreateOrDestroy_TUNISIA (004E9C30): (byte destroy) with destroy 0 and no map at [0x00921D8C] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921D7C] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921D8C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921D8C_CreateOrDestroy_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004E9C30 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004E9C36 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004E9C3A push 0xFFFFFFFF
    Push(c, 0x345D8Bu);  // 004E9C3C push 0x345D8B
    Push(c, c.eax);  // 004E9C41 push eax
    c.eax = R32(0x921D8Cu);  // 004E9C42 mov eax, [0x00921D8C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004E9C49 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004E9C50 push esi
    if (ua == 0) {  // 004E9C51 jnz 0x004E9C9E
        if ((c.ecx & 0xFF) != 0) goto loc_004E9CC8;  // 004E9C55 jnz 0x004E9CC8
        Push(c, 0x4u);  // 004E9C57 push 0x04
        Push(c, 0x28u);  // 004E9C59 push 0x28
        CallAt(c, 0x002FB3D0, 0x004E9C60);  // 004E9C5B call 0x002FB3D0
        c.esi = c.eax;  // 004E9C60 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004E9C62 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004E9C65 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004E9C6B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004E9C73 jz 0x004E9C91
            c.eax = c.esp + 0x14u;  // 004E9C75 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004E9C79 push eax
            c.ecx = c.esp + 0x18u;  // 004E9C7A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004E9C7E push ecx
            c.ecx = c.esi;  // 004E9C7F mov ecx, esi
            CallAt(c, 0x00461FE0, 0x004E9C86);  // 004E9C81 call 0x00461FE0
            c.ecx = R32(0x921D7Cu);  // 004E9C86 mov ecx, [0x00921D7C]
            c.eax = c.esi;  // 004E9C8C mov eax, esi
            c.ecx = c.ecx + 1u;  // 004E9C8E inc ecx
            goto loc_004E9CBD;  // 004E9C8F jmp 0x004E9CBD
        }
        c.ecx = R32(0x921D7Cu);  // 004E9C91 mov ecx, [0x00921D7C]
        c.esi = 0u;  // 004E9C97 xor esi, esi
        c.eax = c.esi;  // 004E9C99 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004E9C9B inc ecx
        goto loc_004E9CBD;  // 004E9C9C jmp 0x004E9CBD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004E9CC8;  // 004E9CA0 jz 0x004E9CC8
    c.ecx = c.eax;  // 004E9CA2 mov ecx, eax
    c.esi = c.eax;  // 004E9CA4 mov esi, eax
    CallAt(c, 0x00461DB0, 0x004E9CAB);  // 004E9CA6 call 0x00461DB0
    Push(c, c.esi);  // 004E9CAB push esi
    CallAt(c, 0x002F5E10, 0x004E9CB1);  // 004E9CAC call 0x002F5E10
    c.ecx = R32(0x921D7Cu);  // 004E9CB1 mov ecx, [0x00921D7C]
    c.esp = c.esp + 0x4u;  // 004E9CB7 add esp, 0x04
    c.eax = 0u;  // 004E9CBA xor eax, eax
    c.ecx = c.ecx - 1u;  // 004E9CBC dec ecx
loc_004E9CBD:
    W32(0x921D8Cu, c.eax);  // 004E9CBD mov [0x00921D8C], eax
    W32(0x921D7Cu, c.ecx);  // 004E9CC2 mov [0x00921D7C], ecx
loc_004E9CC8:
    c.ecx = R32(c.esp + 0x4u);  // 004E9CC8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004E9CCC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004E9CD3 pop esi
    c.esp = c.esp + 0xCu;  // 004E9CD4 add esp, 0x0C
    return Ret(c);  // 004E9CD7 ret
}

// StaticHashMap_921D90_CreateOrDestroy_TUNISIA (004E9CE0): (byte destroy) with destroy 0 and no map at [0x00921D90] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921D7C] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00921D90] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921D90_CreateOrDestroy_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004E9CE0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004E9CE6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004E9CEA push 0xFFFFFFFF
    Push(c, 0x345D8Bu);  // 004E9CEC push 0x345D8B
    Push(c, c.eax);  // 004E9CF1 push eax
    c.eax = R32(0x921D90u);  // 004E9CF2 mov eax, [0x00921D90]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004E9CF9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004E9D00 push esi
    if (ua == 0) {  // 004E9D01 jnz 0x004E9D4E
        if ((c.ecx & 0xFF) != 0) goto loc_004E9D78;  // 004E9D05 jnz 0x004E9D78
        Push(c, 0x4u);  // 004E9D07 push 0x04
        Push(c, 0x28u);  // 004E9D09 push 0x28
        CallAt(c, 0x002FB3D0, 0x004E9D10);  // 004E9D0B call 0x002FB3D0
        c.esi = c.eax;  // 004E9D10 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004E9D12 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004E9D15 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004E9D1B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004E9D23 jz 0x004E9D41
            c.eax = c.esp + 0x14u;  // 004E9D25 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004E9D29 push eax
            c.ecx = c.esp + 0x18u;  // 004E9D2A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004E9D2E push ecx
            c.ecx = c.esi;  // 004E9D2F mov ecx, esi
            CallAt(c, 0x00462060, 0x004E9D36);  // 004E9D31 call 0x00462060
            c.ecx = R32(0x921D7Cu);  // 004E9D36 mov ecx, [0x00921D7C]
            c.eax = c.esi;  // 004E9D3C mov eax, esi
            c.ecx = c.ecx + 1u;  // 004E9D3E inc ecx
            goto loc_004E9D6D;  // 004E9D3F jmp 0x004E9D6D
        }
        c.ecx = R32(0x921D7Cu);  // 004E9D41 mov ecx, [0x00921D7C]
        c.esi = 0u;  // 004E9D47 xor esi, esi
        c.eax = c.esi;  // 004E9D49 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004E9D4B inc ecx
        goto loc_004E9D6D;  // 004E9D4C jmp 0x004E9D6D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004E9D78;  // 004E9D50 jz 0x004E9D78
    c.ecx = c.eax;  // 004E9D52 mov ecx, eax
    c.esi = c.eax;  // 004E9D54 mov esi, eax
    CallAt(c, 0x00461E20, 0x004E9D5B);  // 004E9D56 call 0x00461E20
    Push(c, c.esi);  // 004E9D5B push esi
    CallAt(c, 0x002F5E10, 0x004E9D61);  // 004E9D5C call 0x002F5E10
    c.ecx = R32(0x921D7Cu);  // 004E9D61 mov ecx, [0x00921D7C]
    c.esp = c.esp + 0x4u;  // 004E9D67 add esp, 0x04
    c.eax = 0u;  // 004E9D6A xor eax, eax
    c.ecx = c.ecx - 1u;  // 004E9D6C dec ecx
loc_004E9D6D:
    W32(0x921D90u, c.eax);  // 004E9D6D mov [0x00921D90], eax
    W32(0x921D7Cu, c.ecx);  // 004E9D72 mov [0x00921D7C], ecx
loc_004E9D78:
    c.ecx = R32(c.esp + 0x4u);  // 004E9D78 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004E9D7C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004E9D83 pop esi
    c.esp = c.esp + 0xCu;  // 004E9D84 add esp, 0x0C
    return Ret(c);  // 004E9D87 ret
}

// StaticHashMap_921D94_CreateOrDestroy_TUNISIA (004E9D90): (byte destroy) with destroy 0 and no map at [0x00921D94] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921D7C] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00921D94] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921D94_CreateOrDestroy_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004E9D90 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004E9D96 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004E9D9A push 0xFFFFFFFF
    Push(c, 0x345D8Bu);  // 004E9D9C push 0x345D8B
    Push(c, c.eax);  // 004E9DA1 push eax
    c.eax = R32(0x921D94u);  // 004E9DA2 mov eax, [0x00921D94]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004E9DA9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004E9DB0 push esi
    if (ua == 0) {  // 004E9DB1 jnz 0x004E9DFE
        if ((c.ecx & 0xFF) != 0) goto loc_004E9E28;  // 004E9DB5 jnz 0x004E9E28
        Push(c, 0x4u);  // 004E9DB7 push 0x04
        Push(c, 0x28u);  // 004E9DB9 push 0x28
        CallAt(c, 0x002FB3D0, 0x004E9DC0);  // 004E9DBB call 0x002FB3D0
        c.esi = c.eax;  // 004E9DC0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004E9DC2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004E9DC5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004E9DCB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004E9DD3 jz 0x004E9DF1
            c.eax = c.esp + 0x14u;  // 004E9DD5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004E9DD9 push eax
            c.ecx = c.esp + 0x18u;  // 004E9DDA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004E9DDE push ecx
            c.ecx = c.esi;  // 004E9DDF mov ecx, esi
            CallAt(c, 0x004620E0, 0x004E9DE6);  // 004E9DE1 call 0x004620E0
            c.ecx = R32(0x921D7Cu);  // 004E9DE6 mov ecx, [0x00921D7C]
            c.eax = c.esi;  // 004E9DEC mov eax, esi
            c.ecx = c.ecx + 1u;  // 004E9DEE inc ecx
            goto loc_004E9E1D;  // 004E9DEF jmp 0x004E9E1D
        }
        c.ecx = R32(0x921D7Cu);  // 004E9DF1 mov ecx, [0x00921D7C]
        c.esi = 0u;  // 004E9DF7 xor esi, esi
        c.eax = c.esi;  // 004E9DF9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004E9DFB inc ecx
        goto loc_004E9E1D;  // 004E9DFC jmp 0x004E9E1D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004E9E28;  // 004E9E00 jz 0x004E9E28
    c.ecx = c.eax;  // 004E9E02 mov ecx, eax
    c.esi = c.eax;  // 004E9E04 mov esi, eax
    CallAt(c, 0x00461E90, 0x004E9E0B);  // 004E9E06 call 0x00461E90
    Push(c, c.esi);  // 004E9E0B push esi
    CallAt(c, 0x002F5E10, 0x004E9E11);  // 004E9E0C call 0x002F5E10
    c.ecx = R32(0x921D7Cu);  // 004E9E11 mov ecx, [0x00921D7C]
    c.esp = c.esp + 0x4u;  // 004E9E17 add esp, 0x04
    c.eax = 0u;  // 004E9E1A xor eax, eax
    c.ecx = c.ecx - 1u;  // 004E9E1C dec ecx
loc_004E9E1D:
    W32(0x921D94u, c.eax);  // 004E9E1D mov [0x00921D94], eax
    W32(0x921D7Cu, c.ecx);  // 004E9E22 mov [0x00921D7C], ecx
loc_004E9E28:
    c.ecx = R32(c.esp + 0x4u);  // 004E9E28 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004E9E2C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004E9E33 pop esi
    c.esp = c.esp + 0xCu;  // 004E9E34 add esp, 0x0C
    return Ret(c);  // 004E9E37 ret
}

// StaticHashMap_921D98_CreateOrDestroy_TUNISIA (004E9E40): (byte destroy) with destroy 0 and no map at [0x00921D98] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462160) and stored there, the live count [0x921D7C] raised; with destroy set and a map there: it is destroyed (0x461F00), freed (0x2F5E10), [0x00921D98] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921D98_CreateOrDestroy_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004E9E40 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004E9E46 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004E9E4A push 0xFFFFFFFF
    Push(c, 0x345D8Bu);  // 004E9E4C push 0x345D8B
    Push(c, c.eax);  // 004E9E51 push eax
    c.eax = R32(0x921D98u);  // 004E9E52 mov eax, [0x00921D98]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004E9E59 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004E9E60 push esi
    if (ua == 0) {  // 004E9E61 jnz 0x004E9EAE
        if ((c.ecx & 0xFF) != 0) goto loc_004E9ED8;  // 004E9E65 jnz 0x004E9ED8
        Push(c, 0x4u);  // 004E9E67 push 0x04
        Push(c, 0x28u);  // 004E9E69 push 0x28
        CallAt(c, 0x002FB3D0, 0x004E9E70);  // 004E9E6B call 0x002FB3D0
        c.esi = c.eax;  // 004E9E70 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004E9E72 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004E9E75 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004E9E7B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004E9E83 jz 0x004E9EA1
            c.eax = c.esp + 0x14u;  // 004E9E85 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004E9E89 push eax
            c.ecx = c.esp + 0x18u;  // 004E9E8A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004E9E8E push ecx
            c.ecx = c.esi;  // 004E9E8F mov ecx, esi
            CallAt(c, 0x00462160, 0x004E9E96);  // 004E9E91 call 0x00462160
            c.ecx = R32(0x921D7Cu);  // 004E9E96 mov ecx, [0x00921D7C]
            c.eax = c.esi;  // 004E9E9C mov eax, esi
            c.ecx = c.ecx + 1u;  // 004E9E9E inc ecx
            goto loc_004E9ECD;  // 004E9E9F jmp 0x004E9ECD
        }
        c.ecx = R32(0x921D7Cu);  // 004E9EA1 mov ecx, [0x00921D7C]
        c.esi = 0u;  // 004E9EA7 xor esi, esi
        c.eax = c.esi;  // 004E9EA9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004E9EAB inc ecx
        goto loc_004E9ECD;  // 004E9EAC jmp 0x004E9ECD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004E9ED8;  // 004E9EB0 jz 0x004E9ED8
    c.ecx = c.eax;  // 004E9EB2 mov ecx, eax
    c.esi = c.eax;  // 004E9EB4 mov esi, eax
    CallAt(c, 0x00461F00, 0x004E9EBB);  // 004E9EB6 call 0x00461F00
    Push(c, c.esi);  // 004E9EBB push esi
    CallAt(c, 0x002F5E10, 0x004E9EC1);  // 004E9EBC call 0x002F5E10
    c.ecx = R32(0x921D7Cu);  // 004E9EC1 mov ecx, [0x00921D7C]
    c.esp = c.esp + 0x4u;  // 004E9EC7 add esp, 0x04
    c.eax = 0u;  // 004E9ECA xor eax, eax
    c.ecx = c.ecx - 1u;  // 004E9ECC dec ecx
loc_004E9ECD:
    W32(0x921D98u, c.eax);  // 004E9ECD mov [0x00921D98], eax
    W32(0x921D7Cu, c.ecx);  // 004E9ED2 mov [0x00921D7C], ecx
loc_004E9ED8:
    c.ecx = R32(c.esp + 0x4u);  // 004E9ED8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004E9EDC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004E9EE3 pop esi
    c.esp = c.esp + 0xCu;  // 004E9EE4 add esp, 0x0C
    return Ret(c);  // 004E9EE7 ret
}

// StaticHashMap_921D9C_CreateOrDestroy_TUNISIA (004E9EF0): (byte destroy) with destroy 0 and no map at [0x00921D9C] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921D7C] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921D9C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921D9C_CreateOrDestroy_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004E9EF0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004E9EF6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004E9EFA push 0xFFFFFFFF
    Push(c, 0x345D8Bu);  // 004E9EFC push 0x345D8B
    Push(c, c.eax);  // 004E9F01 push eax
    c.eax = R32(0x921D9Cu);  // 004E9F02 mov eax, [0x00921D9C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004E9F09 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004E9F10 push esi
    if (ua == 0) {  // 004E9F11 jnz 0x004E9F5E
        if ((c.ecx & 0xFF) != 0) goto loc_004E9F88;  // 004E9F15 jnz 0x004E9F88
        Push(c, 0x4u);  // 004E9F17 push 0x04
        Push(c, 0x28u);  // 004E9F19 push 0x28
        CallAt(c, 0x002FB3D0, 0x004E9F20);  // 004E9F1B call 0x002FB3D0
        c.esi = c.eax;  // 004E9F20 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004E9F22 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004E9F25 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004E9F2B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004E9F33 jz 0x004E9F51
            c.eax = c.esp + 0x14u;  // 004E9F35 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004E9F39 push eax
            c.ecx = c.esp + 0x18u;  // 004E9F3A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004E9F3E push ecx
            c.ecx = c.esi;  // 004E9F3F mov ecx, esi
            CallAt(c, 0x00461FE0, 0x004E9F46);  // 004E9F41 call 0x00461FE0
            c.ecx = R32(0x921D7Cu);  // 004E9F46 mov ecx, [0x00921D7C]
            c.eax = c.esi;  // 004E9F4C mov eax, esi
            c.ecx = c.ecx + 1u;  // 004E9F4E inc ecx
            goto loc_004E9F7D;  // 004E9F4F jmp 0x004E9F7D
        }
        c.ecx = R32(0x921D7Cu);  // 004E9F51 mov ecx, [0x00921D7C]
        c.esi = 0u;  // 004E9F57 xor esi, esi
        c.eax = c.esi;  // 004E9F59 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004E9F5B inc ecx
        goto loc_004E9F7D;  // 004E9F5C jmp 0x004E9F7D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004E9F88;  // 004E9F60 jz 0x004E9F88
    c.ecx = c.eax;  // 004E9F62 mov ecx, eax
    c.esi = c.eax;  // 004E9F64 mov esi, eax
    CallAt(c, 0x00461DB0, 0x004E9F6B);  // 004E9F66 call 0x00461DB0
    Push(c, c.esi);  // 004E9F6B push esi
    CallAt(c, 0x002F5E10, 0x004E9F71);  // 004E9F6C call 0x002F5E10
    c.ecx = R32(0x921D7Cu);  // 004E9F71 mov ecx, [0x00921D7C]
    c.esp = c.esp + 0x4u;  // 004E9F77 add esp, 0x04
    c.eax = 0u;  // 004E9F7A xor eax, eax
    c.ecx = c.ecx - 1u;  // 004E9F7C dec ecx
loc_004E9F7D:
    W32(0x921D9Cu, c.eax);  // 004E9F7D mov [0x00921D9C], eax
    W32(0x921D7Cu, c.ecx);  // 004E9F82 mov [0x00921D7C], ecx
loc_004E9F88:
    c.ecx = R32(c.esp + 0x4u);  // 004E9F88 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004E9F8C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004E9F93 pop esi
    c.esp = c.esp + 0xCu;  // 004E9F94 add esp, 0x0C
    return Ret(c);  // 004E9F97 ret
}

// StaticHashMap_921DA0_CreateOrDestroy_TUNISIA (004E9FA0): (byte destroy) with destroy 0 and no map at [0x00921DA0] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921D7C] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00921DA0] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921DA0_CreateOrDestroy_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004E9FA0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004E9FA6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004E9FAA push 0xFFFFFFFF
    Push(c, 0x345D8Bu);  // 004E9FAC push 0x345D8B
    Push(c, c.eax);  // 004E9FB1 push eax
    c.eax = R32(0x921DA0u);  // 004E9FB2 mov eax, [0x00921DA0]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004E9FB9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004E9FC0 push esi
    if (ua == 0) {  // 004E9FC1 jnz 0x004EA00E
        if ((c.ecx & 0xFF) != 0) goto loc_004EA038;  // 004E9FC5 jnz 0x004EA038
        Push(c, 0x4u);  // 004E9FC7 push 0x04
        Push(c, 0x28u);  // 004E9FC9 push 0x28
        CallAt(c, 0x002FB3D0, 0x004E9FD0);  // 004E9FCB call 0x002FB3D0
        c.esi = c.eax;  // 004E9FD0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004E9FD2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004E9FD5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004E9FDB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004E9FE3 jz 0x004EA001
            c.eax = c.esp + 0x14u;  // 004E9FE5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004E9FE9 push eax
            c.ecx = c.esp + 0x18u;  // 004E9FEA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004E9FEE push ecx
            c.ecx = c.esi;  // 004E9FEF mov ecx, esi
            CallAt(c, 0x00462060, 0x004E9FF6);  // 004E9FF1 call 0x00462060
            c.ecx = R32(0x921D7Cu);  // 004E9FF6 mov ecx, [0x00921D7C]
            c.eax = c.esi;  // 004E9FFC mov eax, esi
            c.ecx = c.ecx + 1u;  // 004E9FFE inc ecx
            goto loc_004EA02D;  // 004E9FFF jmp 0x004EA02D
        }
        c.ecx = R32(0x921D7Cu);  // 004EA001 mov ecx, [0x00921D7C]
        c.esi = 0u;  // 004EA007 xor esi, esi
        c.eax = c.esi;  // 004EA009 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004EA00B inc ecx
        goto loc_004EA02D;  // 004EA00C jmp 0x004EA02D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004EA038;  // 004EA010 jz 0x004EA038
    c.ecx = c.eax;  // 004EA012 mov ecx, eax
    c.esi = c.eax;  // 004EA014 mov esi, eax
    CallAt(c, 0x00461E20, 0x004EA01B);  // 004EA016 call 0x00461E20
    Push(c, c.esi);  // 004EA01B push esi
    CallAt(c, 0x002F5E10, 0x004EA021);  // 004EA01C call 0x002F5E10
    c.ecx = R32(0x921D7Cu);  // 004EA021 mov ecx, [0x00921D7C]
    c.esp = c.esp + 0x4u;  // 004EA027 add esp, 0x04
    c.eax = 0u;  // 004EA02A xor eax, eax
    c.ecx = c.ecx - 1u;  // 004EA02C dec ecx
loc_004EA02D:
    W32(0x921DA0u, c.eax);  // 004EA02D mov [0x00921DA0], eax
    W32(0x921D7Cu, c.ecx);  // 004EA032 mov [0x00921D7C], ecx
loc_004EA038:
    c.ecx = R32(c.esp + 0x4u);  // 004EA038 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004EA03C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004EA043 pop esi
    c.esp = c.esp + 0xCu;  // 004EA044 add esp, 0x0C
    return Ret(c);  // 004EA047 ret
}

// StaticHashMap_921DA4_CreateOrDestroy_TUNISIA (004EA050): (byte destroy) with destroy 0 and no map at [0x00921DA4] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921D7C] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00921DA4] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921DA4_CreateOrDestroy_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004EA050 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004EA056 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004EA05A push 0xFFFFFFFF
    Push(c, 0x345D8Bu);  // 004EA05C push 0x345D8B
    Push(c, c.eax);  // 004EA061 push eax
    c.eax = R32(0x921DA4u);  // 004EA062 mov eax, [0x00921DA4]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004EA069 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004EA070 push esi
    if (ua == 0) {  // 004EA071 jnz 0x004EA0BE
        if ((c.ecx & 0xFF) != 0) goto loc_004EA0E8;  // 004EA075 jnz 0x004EA0E8
        Push(c, 0x4u);  // 004EA077 push 0x04
        Push(c, 0x28u);  // 004EA079 push 0x28
        CallAt(c, 0x002FB3D0, 0x004EA080);  // 004EA07B call 0x002FB3D0
        c.esi = c.eax;  // 004EA080 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004EA082 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004EA085 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004EA08B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004EA093 jz 0x004EA0B1
            c.eax = c.esp + 0x14u;  // 004EA095 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004EA099 push eax
            c.ecx = c.esp + 0x18u;  // 004EA09A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004EA09E push ecx
            c.ecx = c.esi;  // 004EA09F mov ecx, esi
            CallAt(c, 0x004620E0, 0x004EA0A6);  // 004EA0A1 call 0x004620E0
            c.ecx = R32(0x921D7Cu);  // 004EA0A6 mov ecx, [0x00921D7C]
            c.eax = c.esi;  // 004EA0AC mov eax, esi
            c.ecx = c.ecx + 1u;  // 004EA0AE inc ecx
            goto loc_004EA0DD;  // 004EA0AF jmp 0x004EA0DD
        }
        c.ecx = R32(0x921D7Cu);  // 004EA0B1 mov ecx, [0x00921D7C]
        c.esi = 0u;  // 004EA0B7 xor esi, esi
        c.eax = c.esi;  // 004EA0B9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004EA0BB inc ecx
        goto loc_004EA0DD;  // 004EA0BC jmp 0x004EA0DD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004EA0E8;  // 004EA0C0 jz 0x004EA0E8
    c.ecx = c.eax;  // 004EA0C2 mov ecx, eax
    c.esi = c.eax;  // 004EA0C4 mov esi, eax
    CallAt(c, 0x00461E90, 0x004EA0CB);  // 004EA0C6 call 0x00461E90
    Push(c, c.esi);  // 004EA0CB push esi
    CallAt(c, 0x002F5E10, 0x004EA0D1);  // 004EA0CC call 0x002F5E10
    c.ecx = R32(0x921D7Cu);  // 004EA0D1 mov ecx, [0x00921D7C]
    c.esp = c.esp + 0x4u;  // 004EA0D7 add esp, 0x04
    c.eax = 0u;  // 004EA0DA xor eax, eax
    c.ecx = c.ecx - 1u;  // 004EA0DC dec ecx
loc_004EA0DD:
    W32(0x921DA4u, c.eax);  // 004EA0DD mov [0x00921DA4], eax
    W32(0x921D7Cu, c.ecx);  // 004EA0E2 mov [0x00921D7C], ecx
loc_004EA0E8:
    c.ecx = R32(c.esp + 0x4u);  // 004EA0E8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004EA0EC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004EA0F3 pop esi
    c.esp = c.esp + 0xCu;  // 004EA0F4 add esp, 0x0C
    return Ret(c);  // 004EA0F7 ret
}

// StaticHashMap_921DA8_CreateOrDestroy_TUNISIA (004EA100): (byte destroy) with destroy 0 and no map at [0x00921DA8] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4621E0) and stored there, the live count [0x921D7C] raised; with destroy set and a map there: it is destroyed (0x461F70), freed (0x2F5E10), [0x00921DA8] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921DA8_CreateOrDestroy_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004EA100 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004EA106 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004EA10A push 0xFFFFFFFF
    Push(c, 0x345D8Bu);  // 004EA10C push 0x345D8B
    Push(c, c.eax);  // 004EA111 push eax
    c.eax = R32(0x921DA8u);  // 004EA112 mov eax, [0x00921DA8]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004EA119 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004EA120 push esi
    if (ua == 0) {  // 004EA121 jnz 0x004EA16E
        if ((c.ecx & 0xFF) != 0) goto loc_004EA198;  // 004EA125 jnz 0x004EA198
        Push(c, 0x4u);  // 004EA127 push 0x04
        Push(c, 0x28u);  // 004EA129 push 0x28
        CallAt(c, 0x002FB3D0, 0x004EA130);  // 004EA12B call 0x002FB3D0
        c.esi = c.eax;  // 004EA130 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004EA132 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004EA135 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004EA13B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004EA143 jz 0x004EA161
            c.eax = c.esp + 0x14u;  // 004EA145 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004EA149 push eax
            c.ecx = c.esp + 0x18u;  // 004EA14A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004EA14E push ecx
            c.ecx = c.esi;  // 004EA14F mov ecx, esi
            CallAt(c, 0x004621E0, 0x004EA156);  // 004EA151 call 0x004621E0
            c.ecx = R32(0x921D7Cu);  // 004EA156 mov ecx, [0x00921D7C]
            c.eax = c.esi;  // 004EA15C mov eax, esi
            c.ecx = c.ecx + 1u;  // 004EA15E inc ecx
            goto loc_004EA18D;  // 004EA15F jmp 0x004EA18D
        }
        c.ecx = R32(0x921D7Cu);  // 004EA161 mov ecx, [0x00921D7C]
        c.esi = 0u;  // 004EA167 xor esi, esi
        c.eax = c.esi;  // 004EA169 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004EA16B inc ecx
        goto loc_004EA18D;  // 004EA16C jmp 0x004EA18D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004EA198;  // 004EA170 jz 0x004EA198
    c.ecx = c.eax;  // 004EA172 mov ecx, eax
    c.esi = c.eax;  // 004EA174 mov esi, eax
    CallAt(c, 0x00461F70, 0x004EA17B);  // 004EA176 call 0x00461F70
    Push(c, c.esi);  // 004EA17B push esi
    CallAt(c, 0x002F5E10, 0x004EA181);  // 004EA17C call 0x002F5E10
    c.ecx = R32(0x921D7Cu);  // 004EA181 mov ecx, [0x00921D7C]
    c.esp = c.esp + 0x4u;  // 004EA187 add esp, 0x04
    c.eax = 0u;  // 004EA18A xor eax, eax
    c.ecx = c.ecx - 1u;  // 004EA18C dec ecx
loc_004EA18D:
    W32(0x921DA8u, c.eax);  // 004EA18D mov [0x00921DA8], eax
    W32(0x921D7Cu, c.ecx);  // 004EA192 mov [0x00921D7C], ecx
loc_004EA198:
    c.ecx = R32(c.esp + 0x4u);  // 004EA198 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004EA19C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004EA1A3 pop esi
    c.esp = c.esp + 0xCu;  // 004EA1A4 add esp, 0x0C
    return Ret(c);  // 004EA1A7 ret
}

// StaticHashMap_00921D8C_SetString_TUNISIA (004EA1B0): (key0, key1, script string by value) the map at [0x921D8C] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921D7C] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00921D8C_SetString_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004EA1B0 push 0xFFFFFFFF
    Push(c, 0x345D53u);  // 004EA1B2 push 0x345D53
    c.eax = R32(c.fs_base);  // 004EA1B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EA1BD push eax
    W32(c.fs_base, c.esp);  // 004EA1BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004EA1C5 sub esp, 0x08
    Push(c, c.esi);  // 004EA1C8 push esi
    c.eax = R32(0x921D8Cu);  // 004EA1C9 mov eax, [0x00921D8C]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 004EA1D0 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_004EA223;  // 004EA1D8 jnz 0x004EA223
    Push(c, 0x4u);  // 004EA1DA push 0x04
    Push(c, 0x28u);  // 004EA1DC push 0x28
    CallAt(c, 0x002FB3D0, 0x004EA1E3);  // 004EA1DE call 0x002FB3D0
    c.esi = c.eax;  // 004EA1E3 mov esi, eax
    c.esp = c.esp + 0x8u;  // 004EA1E5 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 004EA1E8 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 004EA1EE mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 004EA1F3 jz 0x004EA20A
        c.eax = c.esp + 0x7u;  // 004EA1F5 lea eax, [esp+0x07]
        Push(c, c.eax);  // 004EA1F9 push eax
        c.ecx = c.esp + 0xBu;  // 004EA1FA lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 004EA1FE push ecx
        c.ecx = c.esi;  // 004EA1FF mov ecx, esi
        CallAt(c, 0x00461FE0, 0x004EA206);  // 004EA201 call 0x00461FE0
        c.eax = c.esi;  // 004EA206 mov eax, esi
        goto loc_004EA20C;  // 004EA208 jmp 0x004EA20C
    }
    c.eax = 0u;  // 004EA20A xor eax, eax
loc_004EA20C:
    c.ecx = R32(0x921D7Cu);  // 004EA20C mov ecx, [0x00921D7C]
    c.ecx = c.ecx + 1u;  // 004EA212 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 004EA213 mov byte ptr [esp+0x14], 0x00
    W32(0x921D8Cu, c.eax);  // 004EA218 mov [0x00921D8C], eax
    W32(0x921D7Cu, c.ecx);  // 004EA21D mov [0x00921D7C], ecx
loc_004EA223:
    Push(c, c.ecx);  // 004EA223 push ecx
    c.edx = c.esp + 0x28u;  // 004EA224 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 004EA228 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 004EA22A mov [esp+0x0C], esp
    Push(c, c.edx);  // 004EA22E push edx
    c.esi = c.eax;  // 004EA22F mov esi, eax
    CallAt(c, 0x0011D5E0, 0x004EA236);  // 004EA231 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 004EA236 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 004EA23A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 004EA23E push eax
    Push(c, c.ecx);  // 004EA23F push ecx
    c.ecx = c.esi;  // 004EA240 mov ecx, esi
    CallAt(c, 0x00464A90, 0x004EA247);  // 004EA242 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 004EA247 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004EA24B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EA258);  // 004EA253 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004EA258 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 004EA25C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004EA263 pop esi
    c.esp = c.esp + 0x14u;  // 004EA264 add esp, 0x14
    return Ret(c);  // 004EA267 ret
}

// StaticHashMap_00921D8C_Get_TUNISIA (004EA270): (out*, key0, key1) the map at [0x921D8C] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921D7C] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00921D8C_Get_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004EA270 push 0xFFFFFFFF
    Push(c, 0x345D6Bu);  // 004EA272 push 0x345D6B
    c.eax = R32(c.fs_base);  // 004EA277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EA27D push eax
    W32(c.fs_base, c.esp);  // 004EA27E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004EA285 push ecx
    W32(c.esp, 0x0u);  // 004EA286 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921D8Cu);  // 004EA28D mov ecx, [0x00921D8C]
    ua = c.ecx;
    Push(c, c.esi);  // 004EA295 push esi
    if (ua != 0) goto loc_004EA2E6;  // 004EA296 jnz 0x004EA2E6
    Push(c, 0x4u);  // 004EA298 push 0x04
    Push(c, 0x28u);  // 004EA29A push 0x28
    CallAt(c, 0x002FB3D0, 0x004EA2A1);  // 004EA29C call 0x002FB3D0
    c.esi = c.eax;  // 004EA2A1 mov esi, eax
    c.esp = c.esp + 0x8u;  // 004EA2A3 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 004EA2A6 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 004EA2AC mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 004EA2B4 jz 0x004EA2CB
        c.eax = c.esp + 0x18u;  // 004EA2B6 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004EA2BA push eax
        c.ecx = c.esp + 0x1Cu;  // 004EA2BB lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004EA2BF push ecx
        c.ecx = c.esi;  // 004EA2C0 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x004EA2C7);  // 004EA2C2 call 0x00461FE0
        c.ecx = c.esi;  // 004EA2C7 mov ecx, esi
        goto loc_004EA2CD;  // 004EA2C9 jmp 0x004EA2CD
    }
    c.ecx = 0u;  // 004EA2CB xor ecx, ecx
loc_004EA2CD:
    c.eax = R32(0x921D7Cu);  // 004EA2CD mov eax, [0x00921D7C]
    c.eax = c.eax + 1u;  // 004EA2D2 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004EA2D3 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921D8Cu, c.ecx);  // 004EA2DB mov [0x00921D8C], ecx
    W32(0x921D7Cu, c.eax);  // 004EA2E1 mov [0x00921D7C], eax
loc_004EA2E6:
    c.edx = R32(c.esp + 0x20u);  // 004EA2E6 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 004EA2EA mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 004EA2EE mov esi, [esp+0x18]
    Push(c, c.edx);  // 004EA2F2 push edx
    Push(c, c.eax);  // 004EA2F3 push eax
    Push(c, c.esi);  // 004EA2F4 push esi
    CallAt(c, 0x0045E7B0, 0x004EA2FA);  // 004EA2F5 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 004EA2FA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 004EA2FE mov eax, esi
    c.esi = Pop(c);  // 004EA300 pop esi
    W32(c.fs_base, c.ecx);  // 004EA301 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004EA308 add esp, 0x10
    return Ret(c);  // 004EA30B ret
}

// BroLvl_tunisia_VarsA_Set (004EA310): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x4E9CE0(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_tunisia_VarsA_Set(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 004EA310 push 0x00
    CallAt(c, 0x004E9CE0, 0x004EA317);  // 004EA312 call 0x004E9CE0
    c.ecx = R32(c.esp + 0xCu);  // 004EA317 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 004EA31B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 004EA31F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 004EA323 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 004EA329 mov [esp+0x04], ecx
    if (ua != ub) {  // 004EA32D jz 0x004EA34D
        c.edx = c.esp + 0x8u;  // 004EA32F lea edx, [esp+0x08]
        Push(c, c.edx);  // 004EA333 push edx
        c.ecx = c.esp + 0x8u;  // 004EA334 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 004EA338 push ecx
        c.ecx = c.eax;  // 004EA339 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x004EA340);  // 004EA33B call 0x00463DD0
        c.ecx = c.eax;  // 004EA340 mov ecx, eax
        CallAt(c, 0x00460F80, 0x004EA347);  // 004EA342 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 004EA347 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 004EA34B mov [eax], edx
    }
    return Ret(c);  // 004EA34D ret
}

// BroLvl_tunisia_VarsA_Get (004EA350): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x4E9CE0(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_tunisia_VarsA_Get(X86Context& c) {
    Push(c, c.ecx);  // 004EA350 push ecx
    Push(c, 0x0u);  // 004EA351 push 0x00
    CallAt(c, 0x004E9CE0, 0x004EA358);  // 004EA353 call 0x004E9CE0
    c.ecx = R32(c.esp + 0x10u);  // 004EA358 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 004EA35C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004EA360 add esp, 0x04
    Push(c, c.ecx);  // 004EA363 push ecx
    Push(c, c.edx);  // 004EA364 push edx
    c.ecx = c.esp + 0x8u;  // 004EA365 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004EA369 push ecx
    c.ecx = c.eax;  // 004EA36A mov ecx, eax
    CallAt(c, 0x0045E840, 0x004EA371);  // 004EA36C call 0x0045E840
    c.eax = R32(c.eax);  // 004EA371 mov eax, [eax]
    c.ecx = Pop(c);  // 004EA373 pop ecx
    return Ret(c);  // 004EA374 ret
}

// BroLvl_tunisia_VarsB_SetFloat (004EA380): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x4E9D90(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_tunisia_VarsB_SetFloat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 004EA380 push ecx
    Push(c, 0x0u);  // 004EA381 push 0x00
    CallAt(c, 0x004E9D90, 0x004EA388);  // 004EA383 call 0x004E9D90
    c.ecx = R32(c.esp + 0x10u);  // 004EA388 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 004EA38C movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 004EA392 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 004EA396 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004EA39A add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 004EA3A0 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 004EA3A5 mov [esp+0x0C], ecx
    if (ua != ub) {  // 004EA3A9 jz 0x004EA3C8
        c.edx = c.esp + 0x10u;  // 004EA3AB lea edx, [esp+0x10]
        Push(c, c.edx);  // 004EA3AF push edx
        c.ecx = c.esp + 0x10u;  // 004EA3B0 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004EA3B4 push ecx
        c.ecx = c.eax;  // 004EA3B5 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x004EA3BC);  // 004EA3B7 call 0x00463EA0
        c.ecx = c.eax;  // 004EA3BC mov ecx, eax
        CallAt(c, 0x00460FD0, 0x004EA3C3);  // 004EA3BE call 0x00460FD0
        c.edx = R32(c.esp);  // 004EA3C3 mov edx, [esp]
        W32(c.eax, c.edx);  // 004EA3C6 mov [eax], edx
    }
    c.ecx = Pop(c);  // 004EA3C8 pop ecx
    return Ret(c);  // 004EA3C9 ret
}

// BroLvl_tunisia_VarsB_GetFloat (004EA3D0): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x4E9D90(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_tunisia_VarsB_GetFloat(X86Context& c) {
    Push(c, c.ecx);  // 004EA3D0 push ecx
    Push(c, 0x0u);  // 004EA3D1 push 0x00
    CallAt(c, 0x004E9D90, 0x004EA3D8);  // 004EA3D3 call 0x004E9D90
    c.ecx = R32(c.esp + 0x10u);  // 004EA3D8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 004EA3DC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004EA3E0 add esp, 0x04
    Push(c, c.ecx);  // 004EA3E3 push ecx
    Push(c, c.edx);  // 004EA3E4 push edx
    c.ecx = c.esp + 0x8u;  // 004EA3E5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004EA3E9 push ecx
    c.ecx = c.eax;  // 004EA3EA mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x004EA3F1);  // 004EA3EC call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 004EA3F1 fld [eax]
    c.ecx = Pop(c);  // 004EA3F3 pop ecx
    return Ret(c);  // 004EA3F4 ret
}

// BroLvl_tunisia_VarsA_Set_4EA400 (004EA400): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x4E9E40(0) (HashMap_Index_PROLOGUE_3, then 0x461030) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_tunisia_VarsA_Set_4EA400(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 004EA400 push 0x00
    CallAt(c, 0x004E9E40, 0x004EA407);  // 004EA402 call 0x004E9E40
    c.ecx = R32(c.esp + 0xCu);  // 004EA407 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 004EA40B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 004EA40F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 004EA413 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 004EA419 mov [esp+0x04], ecx
    if (ua != ub) {  // 004EA41D jz 0x004EA43D
        c.edx = c.esp + 0x8u;  // 004EA41F lea edx, [esp+0x08]
        Push(c, c.edx);  // 004EA423 push edx
        c.ecx = c.esp + 0x8u;  // 004EA424 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 004EA428 push ecx
        c.ecx = c.eax;  // 004EA429 mov ecx, eax
        CallAt(c, 0x00463F70, 0x004EA430);  // 004EA42B call 0x00463F70
        c.ecx = c.eax;  // 004EA430 mov ecx, eax
        CallAt(c, 0x00461030, 0x004EA437);  // 004EA432 call 0x00461030
        c.edx = R32(c.esp + 0xCu);  // 004EA437 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 004EA43B mov [eax], edx
    }
    return Ret(c);  // 004EA43D ret
}

// BroLvl_tunisia_VarsC_Get (004EA440): level variable accessor +0x30: (result, key, default) 0x45E910 (result, key, default) on the map of 0x4E9E40(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_tunisia_VarsC_Get(X86Context& c) {
    Push(c, c.esi);  // 004EA440 push esi
    Push(c, 0x0u);  // 004EA441 push 0x00
    CallAt(c, 0x004E9E40, 0x004EA448);  // 004EA443 call 0x004E9E40
    c.ecx = R32(c.esp + 0x14u);  // 004EA448 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 004EA44C mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 004EA450 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004EA454 add esp, 0x04
    Push(c, c.ecx);  // 004EA457 push ecx
    Push(c, c.edx);  // 004EA458 push edx
    Push(c, c.esi);  // 004EA459 push esi
    c.ecx = c.eax;  // 004EA45A mov ecx, eax
    CallAt(c, 0x0045E910, 0x004EA461);  // 004EA45C call 0x0045E910
    c.eax = c.esi;  // 004EA461 mov eax, esi
    c.esi = Pop(c);  // 004EA463 pop esi
    return Ret(c);  // 004EA464 ret
}

// StaticHashMap_00921D9C_SetString_TUNISIA (004EA470): (key0, key1, script string by value) the map at [0x921D9C] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921D7C] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00921D9C_SetString_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004EA470 push 0xFFFFFFFF
    Push(c, 0x345D53u);  // 004EA472 push 0x345D53
    c.eax = R32(c.fs_base);  // 004EA477 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EA47D push eax
    W32(c.fs_base, c.esp);  // 004EA47E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004EA485 sub esp, 0x08
    Push(c, c.esi);  // 004EA488 push esi
    c.eax = R32(0x921D9Cu);  // 004EA489 mov eax, [0x00921D9C]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 004EA490 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_004EA4E3;  // 004EA498 jnz 0x004EA4E3
    Push(c, 0x4u);  // 004EA49A push 0x04
    Push(c, 0x28u);  // 004EA49C push 0x28
    CallAt(c, 0x002FB3D0, 0x004EA4A3);  // 004EA49E call 0x002FB3D0
    c.esi = c.eax;  // 004EA4A3 mov esi, eax
    c.esp = c.esp + 0x8u;  // 004EA4A5 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 004EA4A8 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 004EA4AE mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 004EA4B3 jz 0x004EA4CA
        c.eax = c.esp + 0x7u;  // 004EA4B5 lea eax, [esp+0x07]
        Push(c, c.eax);  // 004EA4B9 push eax
        c.ecx = c.esp + 0xBu;  // 004EA4BA lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 004EA4BE push ecx
        c.ecx = c.esi;  // 004EA4BF mov ecx, esi
        CallAt(c, 0x00461FE0, 0x004EA4C6);  // 004EA4C1 call 0x00461FE0
        c.eax = c.esi;  // 004EA4C6 mov eax, esi
        goto loc_004EA4CC;  // 004EA4C8 jmp 0x004EA4CC
    }
    c.eax = 0u;  // 004EA4CA xor eax, eax
loc_004EA4CC:
    c.ecx = R32(0x921D7Cu);  // 004EA4CC mov ecx, [0x00921D7C]
    c.ecx = c.ecx + 1u;  // 004EA4D2 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 004EA4D3 mov byte ptr [esp+0x14], 0x00
    W32(0x921D9Cu, c.eax);  // 004EA4D8 mov [0x00921D9C], eax
    W32(0x921D7Cu, c.ecx);  // 004EA4DD mov [0x00921D7C], ecx
loc_004EA4E3:
    Push(c, c.ecx);  // 004EA4E3 push ecx
    c.edx = c.esp + 0x28u;  // 004EA4E4 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 004EA4E8 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 004EA4EA mov [esp+0x0C], esp
    Push(c, c.edx);  // 004EA4EE push edx
    c.esi = c.eax;  // 004EA4EF mov esi, eax
    CallAt(c, 0x0011D5E0, 0x004EA4F6);  // 004EA4F1 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 004EA4F6 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 004EA4FA mov ecx, [esp+0x20]
    Push(c, c.eax);  // 004EA4FE push eax
    Push(c, c.ecx);  // 004EA4FF push ecx
    c.ecx = c.esi;  // 004EA500 mov ecx, esi
    CallAt(c, 0x00464A90, 0x004EA507);  // 004EA502 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 004EA507 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004EA50B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EA518);  // 004EA513 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004EA518 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 004EA51C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004EA523 pop esi
    c.esp = c.esp + 0x14u;  // 004EA524 add esp, 0x14
    return Ret(c);  // 004EA527 ret
}

// StaticHashMap_00921D9C_Get_TUNISIA (004EA530): (out*, key0, key1) the map at [0x921D9C] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921D7C] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00921D9C_Get_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004EA530 push 0xFFFFFFFF
    Push(c, 0x345D6Bu);  // 004EA532 push 0x345D6B
    c.eax = R32(c.fs_base);  // 004EA537 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EA53D push eax
    W32(c.fs_base, c.esp);  // 004EA53E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004EA545 push ecx
    W32(c.esp, 0x0u);  // 004EA546 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921D9Cu);  // 004EA54D mov ecx, [0x00921D9C]
    ua = c.ecx;
    Push(c, c.esi);  // 004EA555 push esi
    if (ua != 0) goto loc_004EA5A6;  // 004EA556 jnz 0x004EA5A6
    Push(c, 0x4u);  // 004EA558 push 0x04
    Push(c, 0x28u);  // 004EA55A push 0x28
    CallAt(c, 0x002FB3D0, 0x004EA561);  // 004EA55C call 0x002FB3D0
    c.esi = c.eax;  // 004EA561 mov esi, eax
    c.esp = c.esp + 0x8u;  // 004EA563 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 004EA566 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 004EA56C mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 004EA574 jz 0x004EA58B
        c.eax = c.esp + 0x18u;  // 004EA576 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004EA57A push eax
        c.ecx = c.esp + 0x1Cu;  // 004EA57B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004EA57F push ecx
        c.ecx = c.esi;  // 004EA580 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x004EA587);  // 004EA582 call 0x00461FE0
        c.ecx = c.esi;  // 004EA587 mov ecx, esi
        goto loc_004EA58D;  // 004EA589 jmp 0x004EA58D
    }
    c.ecx = 0u;  // 004EA58B xor ecx, ecx
loc_004EA58D:
    c.eax = R32(0x921D7Cu);  // 004EA58D mov eax, [0x00921D7C]
    c.eax = c.eax + 1u;  // 004EA592 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004EA593 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921D9Cu, c.ecx);  // 004EA59B mov [0x00921D9C], ecx
    W32(0x921D7Cu, c.eax);  // 004EA5A1 mov [0x00921D7C], eax
loc_004EA5A6:
    c.edx = R32(c.esp + 0x20u);  // 004EA5A6 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 004EA5AA mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 004EA5AE mov esi, [esp+0x18]
    Push(c, c.edx);  // 004EA5B2 push edx
    Push(c, c.eax);  // 004EA5B3 push eax
    Push(c, c.esi);  // 004EA5B4 push esi
    CallAt(c, 0x0045E7B0, 0x004EA5BA);  // 004EA5B5 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 004EA5BA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 004EA5BE mov eax, esi
    c.esi = Pop(c);  // 004EA5C0 pop esi
    W32(c.fs_base, c.ecx);  // 004EA5C1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004EA5C8 add esp, 0x10
    return Ret(c);  // 004EA5CB ret
}

// BroLvl_tunisia_VarsA_Set_4EA5D0 (004EA5D0): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x4E9FA0(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_tunisia_VarsA_Set_4EA5D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 004EA5D0 push 0x00
    CallAt(c, 0x004E9FA0, 0x004EA5D7);  // 004EA5D2 call 0x004E9FA0
    c.ecx = R32(c.esp + 0xCu);  // 004EA5D7 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 004EA5DB mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 004EA5DF mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 004EA5E3 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 004EA5E9 mov [esp+0x04], ecx
    if (ua != ub) {  // 004EA5ED jz 0x004EA60D
        c.edx = c.esp + 0x8u;  // 004EA5EF lea edx, [esp+0x08]
        Push(c, c.edx);  // 004EA5F3 push edx
        c.ecx = c.esp + 0x8u;  // 004EA5F4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 004EA5F8 push ecx
        c.ecx = c.eax;  // 004EA5F9 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x004EA600);  // 004EA5FB call 0x00463DD0
        c.ecx = c.eax;  // 004EA600 mov ecx, eax
        CallAt(c, 0x00460F80, 0x004EA607);  // 004EA602 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 004EA607 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 004EA60B mov [eax], edx
    }
    return Ret(c);  // 004EA60D ret
}

// BroLvl_tunisia_VarsA_Get_4EA610 (004EA610): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x4E9FA0(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_tunisia_VarsA_Get_4EA610(X86Context& c) {
    Push(c, c.ecx);  // 004EA610 push ecx
    Push(c, 0x0u);  // 004EA611 push 0x00
    CallAt(c, 0x004E9FA0, 0x004EA618);  // 004EA613 call 0x004E9FA0
    c.ecx = R32(c.esp + 0x10u);  // 004EA618 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 004EA61C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004EA620 add esp, 0x04
    Push(c, c.ecx);  // 004EA623 push ecx
    Push(c, c.edx);  // 004EA624 push edx
    c.ecx = c.esp + 0x8u;  // 004EA625 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004EA629 push ecx
    c.ecx = c.eax;  // 004EA62A mov ecx, eax
    CallAt(c, 0x0045E840, 0x004EA631);  // 004EA62C call 0x0045E840
    c.eax = R32(c.eax);  // 004EA631 mov eax, [eax]
    c.ecx = Pop(c);  // 004EA633 pop ecx
    return Ret(c);  // 004EA634 ret
}

// BroLvl_tunisia_VarsB_SetFloat_4EA640 (004EA640): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x4EA050(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_tunisia_VarsB_SetFloat_4EA640(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 004EA640 push ecx
    Push(c, 0x0u);  // 004EA641 push 0x00
    CallAt(c, 0x004EA050, 0x004EA648);  // 004EA643 call 0x004EA050
    c.ecx = R32(c.esp + 0x10u);  // 004EA648 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 004EA64C movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 004EA652 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 004EA656 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004EA65A add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 004EA660 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 004EA665 mov [esp+0x0C], ecx
    if (ua != ub) {  // 004EA669 jz 0x004EA688
        c.edx = c.esp + 0x10u;  // 004EA66B lea edx, [esp+0x10]
        Push(c, c.edx);  // 004EA66F push edx
        c.ecx = c.esp + 0x10u;  // 004EA670 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004EA674 push ecx
        c.ecx = c.eax;  // 004EA675 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x004EA67C);  // 004EA677 call 0x00463EA0
        c.ecx = c.eax;  // 004EA67C mov ecx, eax
        CallAt(c, 0x00460FD0, 0x004EA683);  // 004EA67E call 0x00460FD0
        c.edx = R32(c.esp);  // 004EA683 mov edx, [esp]
        W32(c.eax, c.edx);  // 004EA686 mov [eax], edx
    }
    c.ecx = Pop(c);  // 004EA688 pop ecx
    return Ret(c);  // 004EA689 ret
}

// BroLvl_tunisia_VarsB_GetFloat_4EA690 (004EA690): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x4EA050(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_tunisia_VarsB_GetFloat_4EA690(X86Context& c) {
    Push(c, c.ecx);  // 004EA690 push ecx
    Push(c, 0x0u);  // 004EA691 push 0x00
    CallAt(c, 0x004EA050, 0x004EA698);  // 004EA693 call 0x004EA050
    c.ecx = R32(c.esp + 0x10u);  // 004EA698 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 004EA69C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004EA6A0 add esp, 0x04
    Push(c, c.ecx);  // 004EA6A3 push ecx
    Push(c, c.edx);  // 004EA6A4 push edx
    c.ecx = c.esp + 0x8u;  // 004EA6A5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004EA6A9 push ecx
    c.ecx = c.eax;  // 004EA6AA mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x004EA6B1);  // 004EA6AC call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 004EA6B1 fld [eax]
    c.ecx = Pop(c);  // 004EA6B3 pop ecx
    return Ret(c);  // 004EA6B4 ret
}

// BroLvl_tunisia_VarsA_Set_4EA6C0 (004EA6C0): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x4EA100(0) (HashMap_Index_PROLOGUE_3, then 0x461080) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_tunisia_VarsA_Set_4EA6C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 004EA6C0 push 0x00
    CallAt(c, 0x004EA100, 0x004EA6C7);  // 004EA6C2 call 0x004EA100
    c.ecx = R32(c.esp + 0xCu);  // 004EA6C7 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 004EA6CB mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 004EA6CF mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 004EA6D3 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 004EA6D9 mov [esp+0x04], ecx
    if (ua != ub) {  // 004EA6DD jz 0x004EA6FD
        c.edx = c.esp + 0x8u;  // 004EA6DF lea edx, [esp+0x08]
        Push(c, c.edx);  // 004EA6E3 push edx
        c.ecx = c.esp + 0x8u;  // 004EA6E4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 004EA6E8 push ecx
        c.ecx = c.eax;  // 004EA6E9 mov ecx, eax
        CallAt(c, 0x00464040, 0x004EA6F0);  // 004EA6EB call 0x00464040
        c.ecx = c.eax;  // 004EA6F0 mov ecx, eax
        CallAt(c, 0x00461080, 0x004EA6F7);  // 004EA6F2 call 0x00461080
        c.edx = R32(c.esp + 0xCu);  // 004EA6F7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 004EA6FB mov [eax], edx
    }
    return Ret(c);  // 004EA6FD ret
}

// BroLvl_tunisia_VarsC_Get_4EA700 (004EA700): level variable accessor +0x30: (result, key, default) 0x45E970 (result, key, default) on the map of 0x4EA100(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_tunisia_VarsC_Get_4EA700(X86Context& c) {
    Push(c, c.esi);  // 004EA700 push esi
    Push(c, 0x0u);  // 004EA701 push 0x00
    CallAt(c, 0x004EA100, 0x004EA708);  // 004EA703 call 0x004EA100
    c.ecx = R32(c.esp + 0x14u);  // 004EA708 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 004EA70C mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 004EA710 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004EA714 add esp, 0x04
    Push(c, c.ecx);  // 004EA717 push ecx
    Push(c, c.edx);  // 004EA718 push edx
    Push(c, c.esi);  // 004EA719 push esi
    c.ecx = c.eax;  // 004EA71A mov ecx, eax
    CallAt(c, 0x0045E970, 0x004EA721);  // 004EA71C call 0x0045E970
    c.eax = c.esi;  // 004EA721 mov eax, esi
    c.esi = Pop(c);  // 004EA723 pop esi
    return Ret(c);  // 004EA724 ret
}

// StaticHashMap_921DAC_CreateOrDestroy_TUNISIA (004EA730): (byte destroy) with destroy 0 and no map at [0x00921DAC] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921D7C] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00921DAC] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921DAC_CreateOrDestroy_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004EA730 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004EA736 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004EA73A push 0xFFFFFFFF
    Push(c, 0x345D8Bu);  // 004EA73C push 0x345D8B
    Push(c, c.eax);  // 004EA741 push eax
    c.eax = R32(0x921DACu);  // 004EA742 mov eax, [0x00921DAC]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004EA749 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004EA750 push esi
    if (ua == 0) {  // 004EA751 jnz 0x004EA79E
        if ((c.ecx & 0xFF) != 0) goto loc_004EA7C8;  // 004EA755 jnz 0x004EA7C8
        Push(c, 0x4u);  // 004EA757 push 0x04
        Push(c, 0x28u);  // 004EA759 push 0x28
        CallAt(c, 0x002FB3D0, 0x004EA760);  // 004EA75B call 0x002FB3D0
        c.esi = c.eax;  // 004EA760 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004EA762 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004EA765 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004EA76B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004EA773 jz 0x004EA791
            c.eax = c.esp + 0x14u;  // 004EA775 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004EA779 push eax
            c.ecx = c.esp + 0x18u;  // 004EA77A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004EA77E push ecx
            c.ecx = c.esi;  // 004EA77F mov ecx, esi
            CallAt(c, 0x00463100, 0x004EA786);  // 004EA781 call 0x00463100
            c.ecx = R32(0x921D7Cu);  // 004EA786 mov ecx, [0x00921D7C]
            c.eax = c.esi;  // 004EA78C mov eax, esi
            c.ecx = c.ecx + 1u;  // 004EA78E inc ecx
            goto loc_004EA7BD;  // 004EA78F jmp 0x004EA7BD
        }
        c.ecx = R32(0x921D7Cu);  // 004EA791 mov ecx, [0x00921D7C]
        c.esi = 0u;  // 004EA797 xor esi, esi
        c.eax = c.esi;  // 004EA799 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004EA79B inc ecx
        goto loc_004EA7BD;  // 004EA79C jmp 0x004EA7BD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004EA7C8;  // 004EA7A0 jz 0x004EA7C8
    c.ecx = c.eax;  // 004EA7A2 mov ecx, eax
    c.esi = c.eax;  // 004EA7A4 mov esi, eax
    CallAt(c, 0x00462490, 0x004EA7AB);  // 004EA7A6 call 0x00462490
    Push(c, c.esi);  // 004EA7AB push esi
    CallAt(c, 0x002F5E10, 0x004EA7B1);  // 004EA7AC call 0x002F5E10
    c.ecx = R32(0x921D7Cu);  // 004EA7B1 mov ecx, [0x00921D7C]
    c.esp = c.esp + 0x4u;  // 004EA7B7 add esp, 0x04
    c.eax = 0u;  // 004EA7BA xor eax, eax
    c.ecx = c.ecx - 1u;  // 004EA7BC dec ecx
loc_004EA7BD:
    W32(0x921DACu, c.eax);  // 004EA7BD mov [0x00921DAC], eax
    W32(0x921D7Cu, c.ecx);  // 004EA7C2 mov [0x00921D7C], ecx
loc_004EA7C8:
    c.ecx = R32(c.esp + 0x4u);  // 004EA7C8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004EA7CC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004EA7D3 pop esi
    c.esp = c.esp + 0xCu;  // 004EA7D4 add esp, 0x0C
    return Ret(c);  // 004EA7D7 ret
}

// StaticHashMap_921DB0_CreateOrDestroy_TUNISIA (004EA7E0): (byte destroy) with destroy 0 and no map at [0x00921DB0] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921D7C] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00921DB0] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921DB0_CreateOrDestroy_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004EA7E0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004EA7E6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004EA7EA push 0xFFFFFFFF
    Push(c, 0x345D8Bu);  // 004EA7EC push 0x345D8B
    Push(c, c.eax);  // 004EA7F1 push eax
    c.eax = R32(0x921DB0u);  // 004EA7F2 mov eax, [0x00921DB0]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004EA7F9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004EA800 push esi
    if (ua == 0) {  // 004EA801 jnz 0x004EA84E
        if ((c.ecx & 0xFF) != 0) goto loc_004EA878;  // 004EA805 jnz 0x004EA878
        Push(c, 0x4u);  // 004EA807 push 0x04
        Push(c, 0x28u);  // 004EA809 push 0x28
        CallAt(c, 0x002FB3D0, 0x004EA810);  // 004EA80B call 0x002FB3D0
        c.esi = c.eax;  // 004EA810 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004EA812 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004EA815 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004EA81B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004EA823 jz 0x004EA841
            c.eax = c.esp + 0x14u;  // 004EA825 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004EA829 push eax
            c.ecx = c.esp + 0x18u;  // 004EA82A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004EA82E push ecx
            c.ecx = c.esi;  // 004EA82F mov ecx, esi
            CallAt(c, 0x00463180, 0x004EA836);  // 004EA831 call 0x00463180
            c.ecx = R32(0x921D7Cu);  // 004EA836 mov ecx, [0x00921D7C]
            c.eax = c.esi;  // 004EA83C mov eax, esi
            c.ecx = c.ecx + 1u;  // 004EA83E inc ecx
            goto loc_004EA86D;  // 004EA83F jmp 0x004EA86D
        }
        c.ecx = R32(0x921D7Cu);  // 004EA841 mov ecx, [0x00921D7C]
        c.esi = 0u;  // 004EA847 xor esi, esi
        c.eax = c.esi;  // 004EA849 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004EA84B inc ecx
        goto loc_004EA86D;  // 004EA84C jmp 0x004EA86D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004EA878;  // 004EA850 jz 0x004EA878
    c.ecx = c.eax;  // 004EA852 mov ecx, eax
    c.esi = c.eax;  // 004EA854 mov esi, eax
    CallAt(c, 0x00462500, 0x004EA85B);  // 004EA856 call 0x00462500
    Push(c, c.esi);  // 004EA85B push esi
    CallAt(c, 0x002F5E10, 0x004EA861);  // 004EA85C call 0x002F5E10
    c.ecx = R32(0x921D7Cu);  // 004EA861 mov ecx, [0x00921D7C]
    c.esp = c.esp + 0x4u;  // 004EA867 add esp, 0x04
    c.eax = 0u;  // 004EA86A xor eax, eax
    c.ecx = c.ecx - 1u;  // 004EA86C dec ecx
loc_004EA86D:
    W32(0x921DB0u, c.eax);  // 004EA86D mov [0x00921DB0], eax
    W32(0x921D7Cu, c.ecx);  // 004EA872 mov [0x00921D7C], ecx
loc_004EA878:
    c.ecx = R32(c.esp + 0x4u);  // 004EA878 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004EA87C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004EA883 pop esi
    c.esp = c.esp + 0xCu;  // 004EA884 add esp, 0x0C
    return Ret(c);  // 004EA887 ret
}

// StaticHashMap_921DB4_CreateOrDestroy_TUNISIA (004EA890): (byte destroy) with destroy 0 and no map at [0x00921DB4] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921D7C] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00921DB4] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921DB4_CreateOrDestroy_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004EA890 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004EA896 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004EA89A push 0xFFFFFFFF
    Push(c, 0x345D8Bu);  // 004EA89C push 0x345D8B
    Push(c, c.eax);  // 004EA8A1 push eax
    c.eax = R32(0x921DB4u);  // 004EA8A2 mov eax, [0x00921DB4]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004EA8A9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004EA8B0 push esi
    if (ua == 0) {  // 004EA8B1 jnz 0x004EA8FE
        if ((c.ecx & 0xFF) != 0) goto loc_004EA928;  // 004EA8B5 jnz 0x004EA928
        Push(c, 0x4u);  // 004EA8B7 push 0x04
        Push(c, 0x28u);  // 004EA8B9 push 0x28
        CallAt(c, 0x002FB3D0, 0x004EA8C0);  // 004EA8BB call 0x002FB3D0
        c.esi = c.eax;  // 004EA8C0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004EA8C2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004EA8C5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004EA8CB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004EA8D3 jz 0x004EA8F1
            c.eax = c.esp + 0x14u;  // 004EA8D5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004EA8D9 push eax
            c.ecx = c.esp + 0x18u;  // 004EA8DA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004EA8DE push ecx
            c.ecx = c.esi;  // 004EA8DF mov ecx, esi
            CallAt(c, 0x00463100, 0x004EA8E6);  // 004EA8E1 call 0x00463100
            c.ecx = R32(0x921D7Cu);  // 004EA8E6 mov ecx, [0x00921D7C]
            c.eax = c.esi;  // 004EA8EC mov eax, esi
            c.ecx = c.ecx + 1u;  // 004EA8EE inc ecx
            goto loc_004EA91D;  // 004EA8EF jmp 0x004EA91D
        }
        c.ecx = R32(0x921D7Cu);  // 004EA8F1 mov ecx, [0x00921D7C]
        c.esi = 0u;  // 004EA8F7 xor esi, esi
        c.eax = c.esi;  // 004EA8F9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004EA8FB inc ecx
        goto loc_004EA91D;  // 004EA8FC jmp 0x004EA91D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004EA928;  // 004EA900 jz 0x004EA928
    c.ecx = c.eax;  // 004EA902 mov ecx, eax
    c.esi = c.eax;  // 004EA904 mov esi, eax
    CallAt(c, 0x00462490, 0x004EA90B);  // 004EA906 call 0x00462490
    Push(c, c.esi);  // 004EA90B push esi
    CallAt(c, 0x002F5E10, 0x004EA911);  // 004EA90C call 0x002F5E10
    c.ecx = R32(0x921D7Cu);  // 004EA911 mov ecx, [0x00921D7C]
    c.esp = c.esp + 0x4u;  // 004EA917 add esp, 0x04
    c.eax = 0u;  // 004EA91A xor eax, eax
    c.ecx = c.ecx - 1u;  // 004EA91C dec ecx
loc_004EA91D:
    W32(0x921DB4u, c.eax);  // 004EA91D mov [0x00921DB4], eax
    W32(0x921D7Cu, c.ecx);  // 004EA922 mov [0x00921D7C], ecx
loc_004EA928:
    c.ecx = R32(c.esp + 0x4u);  // 004EA928 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004EA92C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004EA933 pop esi
    c.esp = c.esp + 0xCu;  // 004EA934 add esp, 0x0C
    return Ret(c);  // 004EA937 ret
}

// StaticHashMap_921DB8_CreateOrDestroy_TUNISIA (004EA940): (byte destroy) with destroy 0 and no map at [0x00921DB8] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921D7C] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00921DB8] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921DB8_CreateOrDestroy_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004EA940 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004EA946 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004EA94A push 0xFFFFFFFF
    Push(c, 0x345D8Bu);  // 004EA94C push 0x345D8B
    Push(c, c.eax);  // 004EA951 push eax
    c.eax = R32(0x921DB8u);  // 004EA952 mov eax, [0x00921DB8]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004EA959 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004EA960 push esi
    if (ua == 0) {  // 004EA961 jnz 0x004EA9AE
        if ((c.ecx & 0xFF) != 0) goto loc_004EA9D8;  // 004EA965 jnz 0x004EA9D8
        Push(c, 0x4u);  // 004EA967 push 0x04
        Push(c, 0x28u);  // 004EA969 push 0x28
        CallAt(c, 0x002FB3D0, 0x004EA970);  // 004EA96B call 0x002FB3D0
        c.esi = c.eax;  // 004EA970 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004EA972 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004EA975 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004EA97B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004EA983 jz 0x004EA9A1
            c.eax = c.esp + 0x14u;  // 004EA985 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004EA989 push eax
            c.ecx = c.esp + 0x18u;  // 004EA98A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004EA98E push ecx
            c.ecx = c.esi;  // 004EA98F mov ecx, esi
            CallAt(c, 0x00463180, 0x004EA996);  // 004EA991 call 0x00463180
            c.ecx = R32(0x921D7Cu);  // 004EA996 mov ecx, [0x00921D7C]
            c.eax = c.esi;  // 004EA99C mov eax, esi
            c.ecx = c.ecx + 1u;  // 004EA99E inc ecx
            goto loc_004EA9CD;  // 004EA99F jmp 0x004EA9CD
        }
        c.ecx = R32(0x921D7Cu);  // 004EA9A1 mov ecx, [0x00921D7C]
        c.esi = 0u;  // 004EA9A7 xor esi, esi
        c.eax = c.esi;  // 004EA9A9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004EA9AB inc ecx
        goto loc_004EA9CD;  // 004EA9AC jmp 0x004EA9CD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004EA9D8;  // 004EA9B0 jz 0x004EA9D8
    c.ecx = c.eax;  // 004EA9B2 mov ecx, eax
    c.esi = c.eax;  // 004EA9B4 mov esi, eax
    CallAt(c, 0x00462500, 0x004EA9BB);  // 004EA9B6 call 0x00462500
    Push(c, c.esi);  // 004EA9BB push esi
    CallAt(c, 0x002F5E10, 0x004EA9C1);  // 004EA9BC call 0x002F5E10
    c.ecx = R32(0x921D7Cu);  // 004EA9C1 mov ecx, [0x00921D7C]
    c.esp = c.esp + 0x4u;  // 004EA9C7 add esp, 0x04
    c.eax = 0u;  // 004EA9CA xor eax, eax
    c.ecx = c.ecx - 1u;  // 004EA9CC dec ecx
loc_004EA9CD:
    W32(0x921DB8u, c.eax);  // 004EA9CD mov [0x00921DB8], eax
    W32(0x921D7Cu, c.ecx);  // 004EA9D2 mov [0x00921D7C], ecx
loc_004EA9D8:
    c.ecx = R32(c.esp + 0x4u);  // 004EA9D8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004EA9DC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004EA9E3 pop esi
    c.esp = c.esp + 0xCu;  // 004EA9E4 add esp, 0x0C
    return Ret(c);  // 004EA9E7 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B3D60) { decomp::BroLvl_tunisia_Nop_4B3D60(ctx); }
DECOMP_FUNC(004B3EB0) { decomp::BroLvl_tunisia_LevelApi_Empty74(ctx); }
DECOMP_FUNC(004B3EC0) { decomp::BroLvl_tunisia_LevelApi_Empty74_4B3EC0(ctx); }
DECOMP_FUNC(004B3ED0) { decomp::BroLvl_tunisia_LevelApi_BothTrue(ctx); }
DECOMP_FUNC(004B3EE0) { decomp::BroLvl_tunisia_EntHasNamedPart(ctx); }
DECOMP_FUNC(004B3FA0) { decomp::BroLvl_tunisia_Nop_4B3FA0(ctx); }
DECOMP_FUNC(004B3FB0) { decomp::BroLvl_tunisia_Nop_4B3FB0(ctx); }
DECOMP_FUNC(004B3FC0) { decomp::BroLvl_tunisia_Nop_4B3FC0(ctx); }
DECOMP_FUNC(004B69E0) { decomp::BroLvl_tunisia_EntDelete(ctx); }
DECOMP_FUNC(004BAA90) { decomp::ScrField_D1FFDC84_TUNISIA(ctx); }
DECOMP_FUNC(004BAAD0) { decomp::ScrField_D4D42A1D_TUNISIA(ctx); }
DECOMP_FUNC(004BAB20) { decomp::BroLvl_tunisia_EntFlagD4D42A1D(ctx); }
DECOMP_FUNC(004BAB80) { decomp::ScrField_D510F90E_TUNISIA(ctx); }
DECOMP_FUNC(004BACB0) { decomp::ScrField_CC9734DC_TUNISIA(ctx); }
DECOMP_FUNC(004BAD00) { decomp::BroLvl_tunisia_InitEntKeyFD2768EA(ctx); }
DECOMP_FUNC(004BAD40) { decomp::ScrField_2E267BEB_TUNISIA(ctx); }
DECOMP_FUNC(004BAD90) { decomp::ScrField_2E267BEB_IsDefined_TUNISIA(ctx); }
DECOMP_FUNC(004BADF0) { decomp::BroLvl_tunisia_GetEntKey1B231515(ctx); }
DECOMP_FUNC(004BAE20) { decomp::ScrField_0032BC4B_TUNISIA(ctx); }
DECOMP_FUNC(004BAE70) { decomp::ScrField_0032BC4B_IsDefined_TUNISIA(ctx); }
DECOMP_FUNC(004BAED0) { decomp::ScrField_7B6F1CB4_TUNISIA(ctx); }
DECOMP_FUNC(004BAF20) { decomp::ScrField_ED4F70C4_TUNISIA(ctx); }
DECOMP_FUNC(004BAF70) { decomp::BroLvl_tunisia_LevelApi_AnimHandle(ctx); }
DECOMP_FUNC(004C7DC0) { decomp::BroLvl_tunisia_SetEntHashAndRun(ctx); }
DECOMP_FUNC(004C9B90) { decomp::BroLvl_tunisia_GetEntKey5E241A2A(ctx); }
DECOMP_FUNC(004C9BC0) { decomp::ScrField_5E241A2A_IsDefined_TUNISIA(ctx); }
DECOMP_FUNC(004C9C30) { decomp::BroLvl_tunisia_GetEntKeyC5121AEE(ctx); }
DECOMP_FUNC(004C9C60) { decomp::BroLvl_tunisia_GetEntKeyB527D7F6(ctx); }
DECOMP_FUNC(004C9C90) { decomp::ScrField_B527D7F6_IsDefined_TUNISIA(ctx); }
DECOMP_FUNC(004DB630) { decomp::BroLvl_tunisia_GetEntKeyCBA2ABE2(ctx); }
DECOMP_FUNC(004E71A0) { decomp::BroLvl_tunisia_RunSetup4E71A0(ctx); }
DECOMP_FUNC(004E7520) { decomp::BroLvl_tunisia_SetVarAccessors(ctx); }
DECOMP_FUNC(004E8A10) { decomp::BroLvl_tunisia_Shutdown(ctx); }
DECOMP_FUNC(004E9420) { decomp::AeThreadFunctor3_ent_i_f_Invoke_TUNISIA(ctx); }
DECOMP_FUNC(004E9500) { decomp::Scr_StartThread_ent_str_f_f_TUNISIA(ctx); }
DECOMP_FUNC(004E9590) { decomp::Scr_StartThread_ent_ent_ent_TUNISIA(ctx); }
DECOMP_FUNC(004E95F0) { decomp::Scr_StartThread_ent_str_f_f_TUNISIA_4E95F0(ctx); }
DECOMP_FUNC(004E9710) { decomp::AeThreadFunctor_TUNISIA_Dtor(ctx); }
DECOMP_FUNC(004E9760) { decomp::AeThreadFunctor_TUNISIA_DeletingDtor(ctx); }
DECOMP_FUNC(004E9780) { decomp::BroLvl_tunisia_SetVtable7F48D4(ctx); }
DECOMP_FUNC(004E9790) { decomp::AeThreadFunctor_TUNISIA_DeletingDtor_4E9790(ctx); }
DECOMP_FUNC(004E9890) { decomp::AeThreadFunctor_TUNISIA_DeletingDtor_4E9890(ctx); }
DECOMP_FUNC(004E9AA0) { decomp::BroLvl_tunisia_FreeNamedValue(ctx); }
DECOMP_FUNC(004E9C30) { decomp::StaticHashMap_921D8C_CreateOrDestroy_TUNISIA(ctx); }
DECOMP_FUNC(004E9CE0) { decomp::StaticHashMap_921D90_CreateOrDestroy_TUNISIA(ctx); }
DECOMP_FUNC(004E9D90) { decomp::StaticHashMap_921D94_CreateOrDestroy_TUNISIA(ctx); }
DECOMP_FUNC(004E9E40) { decomp::StaticHashMap_921D98_CreateOrDestroy_TUNISIA(ctx); }
DECOMP_FUNC(004E9EF0) { decomp::StaticHashMap_921D9C_CreateOrDestroy_TUNISIA(ctx); }
DECOMP_FUNC(004E9FA0) { decomp::StaticHashMap_921DA0_CreateOrDestroy_TUNISIA(ctx); }
DECOMP_FUNC(004EA050) { decomp::StaticHashMap_921DA4_CreateOrDestroy_TUNISIA(ctx); }
DECOMP_FUNC(004EA100) { decomp::StaticHashMap_921DA8_CreateOrDestroy_TUNISIA(ctx); }
DECOMP_FUNC(004EA1B0) { decomp::StaticHashMap_00921D8C_SetString_TUNISIA(ctx); }
DECOMP_FUNC(004EA270) { decomp::StaticHashMap_00921D8C_Get_TUNISIA(ctx); }
DECOMP_FUNC(004EA310) { decomp::BroLvl_tunisia_VarsA_Set(ctx); }
DECOMP_FUNC(004EA350) { decomp::BroLvl_tunisia_VarsA_Get(ctx); }
DECOMP_FUNC(004EA380) { decomp::BroLvl_tunisia_VarsB_SetFloat(ctx); }
DECOMP_FUNC(004EA3D0) { decomp::BroLvl_tunisia_VarsB_GetFloat(ctx); }
DECOMP_FUNC(004EA400) { decomp::BroLvl_tunisia_VarsA_Set_4EA400(ctx); }
DECOMP_FUNC(004EA440) { decomp::BroLvl_tunisia_VarsC_Get(ctx); }
DECOMP_FUNC(004EA470) { decomp::StaticHashMap_00921D9C_SetString_TUNISIA(ctx); }
DECOMP_FUNC(004EA530) { decomp::StaticHashMap_00921D9C_Get_TUNISIA(ctx); }
DECOMP_FUNC(004EA5D0) { decomp::BroLvl_tunisia_VarsA_Set_4EA5D0(ctx); }
DECOMP_FUNC(004EA610) { decomp::BroLvl_tunisia_VarsA_Get_4EA610(ctx); }
DECOMP_FUNC(004EA640) { decomp::BroLvl_tunisia_VarsB_SetFloat_4EA640(ctx); }
DECOMP_FUNC(004EA690) { decomp::BroLvl_tunisia_VarsB_GetFloat_4EA690(ctx); }
DECOMP_FUNC(004EA6C0) { decomp::BroLvl_tunisia_VarsA_Set_4EA6C0(ctx); }
DECOMP_FUNC(004EA700) { decomp::BroLvl_tunisia_VarsC_Get_4EA700(ctx); }
DECOMP_FUNC(004EA730) { decomp::StaticHashMap_921DAC_CreateOrDestroy_TUNISIA(ctx); }
DECOMP_FUNC(004EA7E0) { decomp::StaticHashMap_921DB0_CreateOrDestroy_TUNISIA(ctx); }
DECOMP_FUNC(004EA890) { decomp::StaticHashMap_921DB4_CreateOrDestroy_TUNISIA(ctx); }
DECOMP_FUNC(004EA940) { decomp::StaticHashMap_921DB8_CreateOrDestroy_TUNISIA(ctx); }
