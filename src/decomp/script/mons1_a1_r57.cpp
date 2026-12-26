// script / MONS1 mission section, agent 1 round 57: the mons1 level script's functions whose code is the same, instruction
// for instruction, as a PROLOGUE or ORAN function decompiled in rounds 38-48 (only the addresses differ: the section's own
// callees, globals, keys and vtables), drafted by tools/decomp/draft.py and reviewed against the game's listing (each
// line keeps the instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_mons1_Nop_6D2D00 (006D2D00): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_mons1_Nop_6D2D00(X86Context& c) {
    return Ret(c);  // 006D2D00 ret
}

// BroLvl_mons1_Unwind_ReleaseString8_6D2D10 (006D2D10): an unwind piece: the script string at [esp+0x8] released (tail jump to ScriptString_Release) (the same code as BroLvl_prologue_Unwind_ReleaseString8_41A4A0, 0x0041A4A0, of PROLOGUE)
void BroLvl_mons1_Unwind_ReleaseString8_6D2D10(X86Context& c) {
    c.ecx = c.esp + 0x8u;  // 006D2D10 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 006D2D14 jmp 0x0011D640
}

// BroLvl_mons1_Nop_6D2D20 (006D2D20): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_mons1_Nop_6D2D20(X86Context& c) {
    return Ret(c);  // 006D2D20 ret
}

// BroLvl_mons1_Nop_6D2D30 (006D2D30): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_mons1_Nop_6D2D30(X86Context& c) {
    return Ret(c);  // 006D2D30 ret
}

// BroLvl_mons1_Nop_6D2D40 (006D2D40): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_mons1_Nop_6D2D40(X86Context& c) {
    return Ret(c);  // 006D2D40 ret
}

// BroLvl_mons1_Nop_6D2F40 (006D2F40): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_mons1_Nop_6D2F40(X86Context& c) {
    return Ret(c);  // 006D2F40 ret
}

// BroLvl_mons1_Unwind_ReleaseString8_6D2F50 (006D2F50): an unwind piece: the script string at [esp+0x8] released (tail jump to ScriptString_Release) (the same code as BroLvl_prologue_Unwind_ReleaseString8_41A4A0, 0x0041A4A0, of PROLOGUE)
void BroLvl_mons1_Unwind_ReleaseString8_6D2F50(X86Context& c) {
    c.ecx = c.esp + 0x8u;  // 006D2F50 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 006D2F54 jmp 0x0011D640
}

// BroLvl_mons1_EntDelete (006D6BD0): (ent) a tail jump to the script interface's 0x922570 (the entity deleted) (the same code as BroLvl_oran_EntDelete, 0x0046BA90, of ORAN)
void BroLvl_mons1_EntDelete(X86Context& c) {
    return Jump(c, R32(0x922570u));  // 006D6BD0 jmp [0x00922570]
}

// BroLvl_mons1_Nop_6D6BE0 (006D6BE0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_mons1_Nop_6D6BE0(X86Context& c) {
    return Ret(c);  // 006D6BE0 ret
}

// BroLvl_mons1_LevelApi_Empty74 (006D9CC0): the level callback at +0x74: a tail jump to BroScr_EmptyFunc_77 (0x124AA0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_mons1_LevelApi_Empty74(X86Context& c) {
    return Jump(c, 0x00124AA0);  // 006D9CC0 jmp 0x00124AA0
}

// BroLvl_mons1_LevelApi_Empty74_6D9E80 (006D9E80): the level callback at +0x74: a tail jump to 0x124BC0 (0x124BC0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_mons1_LevelApi_Empty74_6D9E80(X86Context& c) {
    return Jump(c, 0x00124BC0);  // 006D9E80 jmp 0x00124BC0
}

// BroLvl_mons1_LevelApi_BothTrue (006D9E90): the level callback at +0x5C: BroScr_ReturnTrue_2 (0x124BD0) called twice, al 1 when the second answers true (its low byte not 0), else 0 (the same code as BroLvl_prologue_LevelApi_BothTrue, 0x0041B890, of PROLOGUE)
void BroLvl_mons1_LevelApi_BothTrue(X86Context& c) {
    CallAt(c, 0x00124BD0, 0x006D9E95);  // 006D9E90 call 0x00124BD0
    CallAt(c, 0x00124BD0, 0x006D9E9A);  // 006D9E95 call 0x00124BD0
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 006D9E9C setnz al
    return Ret(c);  // 006D9E9F ret
}

// BroLvl_mons1_LevelApi_AnimHandle (006DA140): the level callback at +0x58: (a, hi, b, lo) the function at 0x6D9CD0 with (a, b, 0, hi << 16 + lo); returns what that returns (the same code as BroLvl_prologue_LevelApi_AnimHandle, 0x0041B9B0, of PROLOGUE)
void BroLvl_mons1_LevelApi_AnimHandle(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 006DA140 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x10u);  // 006DA144 mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 006DA148 mov ecx, [esp+0x0C]
    c.eax = c.eax << 16u;  // 006DA14C shl eax, 0x10
    c.eax = c.eax + c.edx;  // 006DA14F add eax, edx
    c.edx = R32(c.esp + 0x4u);  // 006DA151 mov edx, [esp+0x04]
    Push(c, c.eax);  // 006DA155 push eax
    Push(c, 0x0u);  // 006DA156 push 0x00
    Push(c, c.ecx);  // 006DA158 push ecx
    Push(c, c.edx);  // 006DA159 push edx
    CallAt(c, 0x006D9CD0, 0x006DA15F);  // 006DA15A call 0x006D9CD0
    c.esp = c.esp + 0x10u;  // 006DA15F add esp, 0x10
    return Ret(c);  // 006DA162 ret
}

// BroLvl_mons1_Nop_6DA170 (006DA170): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_mons1_Nop_6DA170(X86Context& c) {
    return Ret(c);  // 006DA170 ret
}

// BroLvl_mons1_Nop_6DA180 (006DA180): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_mons1_Nop_6DA180(X86Context& c) {
    return Ret(c);  // 006DA180 ret
}

// BroLvl_mons1_Nop_6DA1E0 (006DA1E0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_mons1_Nop_6DA1E0(X86Context& c) {
    return Ret(c);  // 006DA1E0 ret
}

// BroLvl_mons1_EntDelete_6DB020 (006DB020): (ent) a tail jump to the script interface's 0x92250C (the entity deleted) (the same code as BroLvl_oran_EntDelete, 0x0046BA90, of ORAN)
void BroLvl_mons1_EntDelete_6DB020(X86Context& c) {
    return Jump(c, R32(0x92250Cu));  // 006DB020 jmp [0x0092250C]
}

// ScrField_drive_state_MONS1 (006DF9C0): (ent) key 0xF895A04C of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_drive_state_MONS1(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006DF9C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006DF9C4 push esi
    Push(c, c.eax);  // 006DF9C5 push eax
    CallAt(c, 0x0011DB20, 0x006DF9CB);  // 006DF9C6 call 0x0011DB20
    c.esi = c.eax;  // 006DF9CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 006DF9CD add esp, 0x04
    if (c.esi == 0) {  // 006DF9D2 jnz 0x006DF9D9
        c.esi = 0x922E94u;  // 006DF9D4 mov esi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 006DF9D9 push 0xF895A04C
    c.ecx = c.esi;  // 006DF9DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006DF9E5);  // 006DF9E0 call 0x0011DB70
    if (c.eax == 0) {  // 006DF9E7 jnz 0x006DF9FB
        c.eax = R32(0x922EC0u);  // 006DF9E9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006DF9EE push eax
        Push(c, 0xF895A04Cu);  // 006DF9EF push 0xF895A04C
        c.ecx = c.esi;  // 006DF9F4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006DF9FB);  // 006DF9F6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006DF9FB pop esi
    return Ret(c);  // 006DF9FC ret
}

// BroLvl_mons1_GetEntKey8DC89B75 (006DFA00): (ent) the value of key 0x8DC89B75 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_mons1_GetEntKey8DC89B75(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006DFA00 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006DFA04 push eax
    CallAt(c, 0x0011DB20, 0x006DFA0A);  // 006DFA05 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006DFA0A add esp, 0x04
    if (c.eax == 0) {  // 006DFA0F jnz 0x006DFA16
        c.eax = 0x922E94u;  // 006DFA11 mov eax, 0x922E94
    }
    Push(c, 0x8DC89B75u);  // 006DFA16 push 0x8DC89B75
    c.ecx = c.eax;  // 006DFA1B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006DFA22);  // 006DFA1D call 0x00458DA0
    return Ret(c);  // 006DFA22 ret
}

// ScrField_E0854EEF_MONS1 (006DFB60): (ent) key 0xE0854EEF of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_E0854EEF_MONS1(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006DFB60 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006DFB64 push esi
    Push(c, c.eax);  // 006DFB65 push eax
    CallAt(c, 0x0011DB20, 0x006DFB6B);  // 006DFB66 call 0x0011DB20
    c.esi = c.eax;  // 006DFB6B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006DFB6D add esp, 0x04
    if (c.esi == 0) {  // 006DFB72 jnz 0x006DFB79
        c.esi = 0x922E94u;  // 006DFB74 mov esi, 0x922E94
    }
    Push(c, 0xE0854EEFu);  // 006DFB79 push 0xE0854EEF
    c.ecx = c.esi;  // 006DFB7E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006DFB85);  // 006DFB80 call 0x0011DB70
    if (c.eax == 0) {  // 006DFB87 jnz 0x006DFB9B
        c.eax = R32(0x922EC0u);  // 006DFB89 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006DFB8E push eax
        Push(c, 0xE0854EEFu);  // 006DFB8F push 0xE0854EEF
        c.ecx = c.esi;  // 006DFB94 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006DFB9B);  // 006DFB96 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006DFB9B pop esi
    return Ret(c);  // 006DFB9C ret
}

// ScrField_E0854EEF_IsDefined_MONS1 (006DFBA0): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0xE0854EEF naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_firing_IsDefined_PROLOGUE, 0x00422FD0, of PROLOGUE)
void ScrField_E0854EEF_IsDefined_MONS1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 006DFBA0 push edi
    c.edi = R32(c.esp + 0x8u);  // 006DFBA1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 006DFBA5 push edi
    CallAt(c, R32(0x922214u), 0x006DFBAC);  // 006DFBA6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DFBAC add esp, 0x04
    if (c.eax != 0) {  // 006DFBB1 jz 0x006DFBC0
        Push(c, c.edi);  // 006DFBB3 push edi
        CallAt(c, 0x0011DB20, 0x006DFBB9);  // 006DFBB4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006DFBB9 add esp, 0x04
        if (c.eax != 0) goto loc_006DFBC7;  // 006DFBBE jnz 0x006DFBC7
    }
    W8(c.esi, uint8_t(0x0u));  // 006DFBC0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006DFBC3 mov eax, esi
    c.edi = Pop(c);  // 006DFBC5 pop edi
    return Ret(c);  // 006DFBC6 ret
loc_006DFBC7:
    Push(c, 0xE0854EEFu);  // 006DFBC7 push 0xE0854EEF
    c.ecx = c.eax;  // 006DFBCC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x006DFBD3);  // 006DFBCE call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 006DFBD5 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 006DFBDB jz 0x006DFBEA
        c.eax = R32(c.eax);  // 006DFBDD mov eax, [eax]
        SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 006DFBE1 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006DFBE4 mov byte ptr [esi], al
        c.eax = c.esi;  // 006DFBE6 mov eax, esi
        c.edi = Pop(c);  // 006DFBE8 pop edi
        return Ret(c);  // 006DFBE9 ret
    }
    c.eax = c.ecx;  // 006DFBEA mov eax, ecx
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 006DFBEE setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006DFBF1 mov byte ptr [esi], al
    c.eax = c.esi;  // 006DFBF3 mov eax, esi
    c.edi = Pop(c);  // 006DFBF5 pop edi
    return Ret(c);  // 006DFBF6 ret
}

// BroLvl_mons1_GetEntKey555635D6 (006DFC00): (ent) the value of key 0x555635D6 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_mons1_GetEntKey555635D6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006DFC00 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006DFC04 push eax
    CallAt(c, 0x0011DB20, 0x006DFC0A);  // 006DFC05 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006DFC0A add esp, 0x04
    if (c.eax == 0) {  // 006DFC0F jnz 0x006DFC16
        c.eax = 0x922E94u;  // 006DFC11 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 006DFC16 push 0x555635D6
    c.ecx = c.eax;  // 006DFC1B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006DFC22);  // 006DFC1D call 0x00458DA0
    return Ret(c);  // 006DFC22 ret
}

// ScrField_CF1554D2_MONS1 (006DFC30): (ent) key 0xCF1554D2 of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_CF1554D2_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 006DFC30 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006DFC31 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006DFC35 push esi
    Push(c, c.eax);  // 006DFC36 push eax
    CallAt(c, 0x0011DB20, 0x006DFC3C);  // 006DFC37 call 0x0011DB20
    c.esi = c.eax;  // 006DFC3C mov esi, eax
    c.esp = c.esp + 0x4u;  // 006DFC3E add esp, 0x04
    if (c.esi == 0) {  // 006DFC43 jnz 0x006DFC4A
        c.esi = 0x922E94u;  // 006DFC45 mov esi, 0x922E94
    }
    Push(c, 0xCF1554D2u);  // 006DFC4A push 0xCF1554D2
    c.ecx = c.esi;  // 006DFC4F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006DFC56);  // 006DFC51 call 0x0011DB70
    if (c.eax == 0) {  // 006DFC58 jnz 0x006DFC6F
        c.ecx = c.esp + 0x4u;  // 006DFC5A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 006DFC5E push ecx
        Push(c, 0xCF1554D2u);  // 006DFC5F push 0xCF1554D2
        c.ecx = c.esi;  // 006DFC64 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 006DFC66 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x006DFC6F);  // 006DFC6A call 0x00458E10
    }
    c.esi = Pop(c);  // 006DFC6F pop esi
    c.ecx = Pop(c);  // 006DFC70 pop ecx
    return Ret(c);  // 006DFC71 ret
}

// ScrField_CF1554D2_IsDefined_MONS1 (006DFC80): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0xCF1554D2 naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_stuka_wing_IsDefined_PROLOGUE, 0x00422C90, of PROLOGUE)
void ScrField_CF1554D2_IsDefined_MONS1(X86Context& c) {
    Push(c, c.edi);  // 006DFC80 push edi
    c.edi = R32(c.esp + 0x8u);  // 006DFC81 mov edi, [esp+0x08]
    Push(c, c.edi);  // 006DFC85 push edi
    CallAt(c, R32(0x922214u), 0x006DFC8C);  // 006DFC86 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DFC8C add esp, 0x04
    if (c.eax != 0) {  // 006DFC91 jz 0x006DFCA0
        Push(c, c.edi);  // 006DFC93 push edi
        CallAt(c, 0x0011DB20, 0x006DFC99);  // 006DFC94 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006DFC99 add esp, 0x04
        if (c.eax != 0) goto loc_006DFCA7;  // 006DFC9E jnz 0x006DFCA7
    }
    W8(c.esi, uint8_t(0x0u));  // 006DFCA0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006DFCA3 mov eax, esi
    c.edi = Pop(c);  // 006DFCA5 pop edi
    return Ret(c);  // 006DFCA6 ret
loc_006DFCA7:
    Push(c, 0xCF1554D2u);  // 006DFCA7 push 0xCF1554D2
    c.ecx = c.eax;  // 006DFCAC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x006DFCB3);  // 006DFCAE call 0x0011DB70
    if (c.eax != 0) {  // 006DFCB5 jz 0x006DFCBB
        c.eax = R32(c.eax);  // 006DFCB7 mov eax, [eax]
        goto loc_006DFCBD;  // 006DFCB9 jmp 0x006DFCBD
    }
    c.eax = 0u;  // 006DFCBB xor eax, eax
loc_006DFCBD:
    Push(c, c.eax);  // 006DFCBD push eax
    CallAt(c, R32(0x922214u), 0x006DFCC4);  // 006DFCBE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DFCC4 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 006DFCC9 setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006DFCCC mov byte ptr [esi], al
    c.eax = c.esi;  // 006DFCCE mov eax, esi
    c.edi = Pop(c);  // 006DFCD0 pop edi
    return Ret(c);  // 006DFCD1 ret
}

// ScrField_F866EE80_MONS1 (006DFDD0): (ent) key 0xF866EE80 of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_F866EE80_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 006DFDD0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006DFDD1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006DFDD5 push esi
    Push(c, c.eax);  // 006DFDD6 push eax
    CallAt(c, 0x0011DB20, 0x006DFDDC);  // 006DFDD7 call 0x0011DB20
    c.esi = c.eax;  // 006DFDDC mov esi, eax
    c.esp = c.esp + 0x4u;  // 006DFDDE add esp, 0x04
    if (c.esi == 0) {  // 006DFDE3 jnz 0x006DFDEA
        c.esi = 0x922E94u;  // 006DFDE5 mov esi, 0x922E94
    }
    Push(c, 0xF866EE80u);  // 006DFDEA push 0xF866EE80
    c.ecx = c.esi;  // 006DFDEF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006DFDF6);  // 006DFDF1 call 0x0011DB70
    if (c.eax == 0) {  // 006DFDF8 jnz 0x006DFE0F
        c.ecx = c.esp + 0x4u;  // 006DFDFA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 006DFDFE push ecx
        Push(c, 0xF866EE80u);  // 006DFDFF push 0xF866EE80
        c.ecx = c.esi;  // 006DFE04 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 006DFE06 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x006DFE0F);  // 006DFE0A call 0x00458E10
    }
    c.esi = Pop(c);  // 006DFE0F pop esi
    c.ecx = Pop(c);  // 006DFE10 pop ecx
    return Ret(c);  // 006DFE11 ret
}

// ScrField_F866EE80_IsDefined_MONS1 (006DFE20): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0xF866EE80 naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_stuka_wing_IsDefined_PROLOGUE, 0x00422C90, of PROLOGUE)
void ScrField_F866EE80_IsDefined_MONS1(X86Context& c) {
    Push(c, c.edi);  // 006DFE20 push edi
    c.edi = R32(c.esp + 0x8u);  // 006DFE21 mov edi, [esp+0x08]
    Push(c, c.edi);  // 006DFE25 push edi
    CallAt(c, R32(0x922214u), 0x006DFE2C);  // 006DFE26 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DFE2C add esp, 0x04
    if (c.eax != 0) {  // 006DFE31 jz 0x006DFE40
        Push(c, c.edi);  // 006DFE33 push edi
        CallAt(c, 0x0011DB20, 0x006DFE39);  // 006DFE34 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006DFE39 add esp, 0x04
        if (c.eax != 0) goto loc_006DFE47;  // 006DFE3E jnz 0x006DFE47
    }
    W8(c.esi, uint8_t(0x0u));  // 006DFE40 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006DFE43 mov eax, esi
    c.edi = Pop(c);  // 006DFE45 pop edi
    return Ret(c);  // 006DFE46 ret
loc_006DFE47:
    Push(c, 0xF866EE80u);  // 006DFE47 push 0xF866EE80
    c.ecx = c.eax;  // 006DFE4C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x006DFE53);  // 006DFE4E call 0x0011DB70
    if (c.eax != 0) {  // 006DFE55 jz 0x006DFE5B
        c.eax = R32(c.eax);  // 006DFE57 mov eax, [eax]
        goto loc_006DFE5D;  // 006DFE59 jmp 0x006DFE5D
    }
    c.eax = 0u;  // 006DFE5B xor eax, eax
loc_006DFE5D:
    Push(c, c.eax);  // 006DFE5D push eax
    CallAt(c, R32(0x922214u), 0x006DFE64);  // 006DFE5E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DFE64 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 006DFE69 setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006DFE6C mov byte ptr [esi], al
    c.eax = c.esi;  // 006DFE6E mov eax, esi
    c.edi = Pop(c);  // 006DFE70 pop edi
    return Ret(c);  // 006DFE71 ret
}

// BroLvl_mons1_GetEntKey8D368A8C (006DFE80): (ent) the value of key 0x8D368A8C in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_mons1_GetEntKey8D368A8C(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006DFE80 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006DFE84 push eax
    CallAt(c, 0x0011DB20, 0x006DFE8A);  // 006DFE85 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006DFE8A add esp, 0x04
    if (c.eax == 0) {  // 006DFE8F jnz 0x006DFE96
        c.eax = 0x922E94u;  // 006DFE91 mov eax, 0x922E94
    }
    Push(c, 0x8D368A8Cu);  // 006DFE96 push 0x8D368A8C
    c.ecx = c.eax;  // 006DFE9B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006DFEA2);  // 006DFE9D call 0x00458DA0
    return Ret(c);  // 006DFEA2 ret
}

// ScrField_C8CE86D6_MONS1 (006DFEB0): (ent) key 0xC8CE86D6 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_C8CE86D6_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 006DFEB0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006DFEB1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006DFEB5 push esi
    Push(c, c.eax);  // 006DFEB6 push eax
    CallAt(c, 0x0011DB20, 0x006DFEBC);  // 006DFEB7 call 0x0011DB20
    c.esi = c.eax;  // 006DFEBC mov esi, eax
    c.esp = c.esp + 0x4u;  // 006DFEBE add esp, 0x04
    if (c.esi == 0) {  // 006DFEC3 jnz 0x006DFECA
        c.esi = 0x922E94u;  // 006DFEC5 mov esi, 0x922E94
    }
    Push(c, 0xC8CE86D6u);  // 006DFECA push 0xC8CE86D6
    c.ecx = c.esi;  // 006DFECF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006DFED6);  // 006DFED1 call 0x0011DB70
    if (c.eax == 0) {  // 006DFED8 jnz 0x006DFEF5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006DFEDA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 006DFEE0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 006DFEE4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 006DFEE8 push edx
        Push(c, 0xC8CE86D6u);  // 006DFEE9 push 0xC8CE86D6
        c.ecx = c.esi;  // 006DFEEE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006DFEF5);  // 006DFEF0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006DFEF5 pop esi
    c.ecx = Pop(c);  // 006DFEF6 pop ecx
    return Ret(c);  // 006DFEF7 ret
}

// ScrField_D4D42A1D_MONS1 (006DFF90): (ent) key 0xD4D42A1D of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_D4D42A1D_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 006DFF90 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006DFF91 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006DFF95 push esi
    Push(c, c.eax);  // 006DFF96 push eax
    CallAt(c, 0x0011DB20, 0x006DFF9C);  // 006DFF97 call 0x0011DB20
    c.esi = c.eax;  // 006DFF9C mov esi, eax
    c.esp = c.esp + 0x4u;  // 006DFF9E add esp, 0x04
    if (c.esi == 0) {  // 006DFFA3 jnz 0x006DFFAA
        c.esi = 0x922E94u;  // 006DFFA5 mov esi, 0x922E94
    }
    Push(c, 0xD4D42A1Du);  // 006DFFAA push 0xD4D42A1D
    c.ecx = c.esi;  // 006DFFAF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006DFFB6);  // 006DFFB1 call 0x0011DB70
    if (c.eax == 0) {  // 006DFFB8 jnz 0x006DFFD5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006DFFBA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 006DFFC0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 006DFFC4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 006DFFC8 push edx
        Push(c, 0xD4D42A1Du);  // 006DFFC9 push 0xD4D42A1D
        c.ecx = c.esi;  // 006DFFCE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006DFFD5);  // 006DFFD0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006DFFD5 pop esi
    c.ecx = Pop(c);  // 006DFFD6 pop ecx
    return Ret(c);  // 006DFFD7 ret
}

// BroLvl_mons1_EntFlagD4D42A1D (006DFFE0): (esi out, ent) *out = whether the entity is valid (the script interface's 0x922214), has a key table (0x11DB20) and the table's entry D4D42A1D (ScriptKeyTable_Find, else the byte at 0x922ED0) is not 0; out returned (the same code as BroLvl_oran_EntFlag6E4EE086, 0x004705B0, of ORAN)
void BroLvl_mons1_EntFlagD4D42A1D(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 006DFFE0 push edi
    c.edi = R32(c.esp + 0x8u);  // 006DFFE1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 006DFFE5 push edi
    CallAt(c, R32(0x922214u), 0x006DFFEC);  // 006DFFE6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006DFFEC add esp, 0x04
    if (c.eax != 0) {  // 006DFFF1 jz 0x006E0000
        Push(c, c.edi);  // 006DFFF3 push edi
        CallAt(c, 0x0011DB20, 0x006DFFF9);  // 006DFFF4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006DFFF9 add esp, 0x04
        if (c.eax != 0) goto loc_006E0007;  // 006DFFFE jnz 0x006E0007
    }
    W8(c.esi, uint8_t(0x0u));  // 006E0000 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006E0003 mov eax, esi
    c.edi = Pop(c);  // 006E0005 pop edi
    return Ret(c);  // 006E0006 ret
loc_006E0007:
    Push(c, 0xD4D42A1Du);  // 006E0007 push 0xD4D42A1D
    c.ecx = c.eax;  // 006E000C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x006E0013);  // 006E000E call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006E0015 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 006E001B jz 0x006E002A
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 006E001D mov al, byte ptr [eax]
        SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 006E0021 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006E0024 mov byte ptr [esi], al
        c.eax = c.esi;  // 006E0026 mov eax, esi
        c.edi = Pop(c);  // 006E0028 pop edi
        return Ret(c);  // 006E0029 ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 006E002A mov al, cl
    SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 006E002E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006E0031 mov byte ptr [esi], al
    c.eax = c.esi;  // 006E0033 mov eax, esi
    c.edi = Pop(c);  // 006E0035 pop edi
    return Ret(c);  // 006E0036 ret
}

// BroLvl_mons1_GetEntKey7F382E03 (006E0040): (ent) the value of key 0x7F382E03 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_mons1_GetEntKey7F382E03(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006E0040 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006E0044 push eax
    CallAt(c, 0x0011DB20, 0x006E004A);  // 006E0045 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E004A add esp, 0x04
    if (c.eax == 0) {  // 006E004F jnz 0x006E0056
        c.eax = 0x922E94u;  // 006E0051 mov eax, 0x922E94
    }
    Push(c, 0x7F382E03u);  // 006E0056 push 0x7F382E03
    c.ecx = c.eax;  // 006E005B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006E0062);  // 006E005D call 0x00458DA0
    return Ret(c);  // 006E0062 ret
}

// BroLvl_mons1_InitEntKey434381BD (006E0070): (ent) key 0x434381BD of the entity's script object (the empty table 0x922E94 when it has none) set to -1 (ScriptKeyTable_Set) when ScriptKeyTable_Find does not have it (the same code as BroLvl_prologue_InitEntKey714CEA67, 0x00422B60, of PROLOGUE)
void BroLvl_mons1_InitEntKey434381BD(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006E0070 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006E0074 push esi
    Push(c, c.eax);  // 006E0075 push eax
    CallAt(c, 0x0011DB20, 0x006E007B);  // 006E0076 call 0x0011DB20
    c.esi = c.eax;  // 006E007B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E007D add esp, 0x04
    if (c.esi == 0) {  // 006E0082 jnz 0x006E0089
        c.esi = 0x922E94u;  // 006E0084 mov esi, 0x922E94
    }
    Push(c, 0x434381BDu);  // 006E0089 push 0x434381BD
    c.ecx = c.esi;  // 006E008E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E0095);  // 006E0090 call 0x0011DB70
    if (c.eax == 0) {  // 006E0097 jnz 0x006E00A7
        Push(c, 0xFFFFFFFFu);  // 006E0099 push 0xFFFFFFFF
        Push(c, 0x434381BDu);  // 006E009B push 0x434381BD
        c.ecx = c.esi;  // 006E00A0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E00A7);  // 006E00A2 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006E00A7 pop esi
    return Ret(c);  // 006E00A8 ret
}

// BroLvl_mons1_GetEntKey62DA55D6 (006E00B0): (ent) the value of key 0x62DA55D6 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_mons1_GetEntKey62DA55D6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006E00B0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006E00B4 push eax
    CallAt(c, 0x0011DB20, 0x006E00BA);  // 006E00B5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E00BA add esp, 0x04
    if (c.eax == 0) {  // 006E00BF jnz 0x006E00C6
        c.eax = 0x922E94u;  // 006E00C1 mov eax, 0x922E94
    }
    Push(c, 0x62DA55D6u);  // 006E00C6 push 0x62DA55D6
    c.ecx = c.eax;  // 006E00CB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006E00D2);  // 006E00CD call 0x00458DA0
    return Ret(c);  // 006E00D2 ret
}

// ScrField_B8CA1C8C_MONS1 (006E00E0): (ent) key 0xB8CA1C8C of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_B8CA1C8C_MONS1(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006E00E0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006E00E4 push esi
    Push(c, c.eax);  // 006E00E5 push eax
    CallAt(c, 0x0011DB20, 0x006E00EB);  // 006E00E6 call 0x0011DB20
    c.esi = c.eax;  // 006E00EB mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E00ED add esp, 0x04
    if (c.esi == 0) {  // 006E00F2 jnz 0x006E00F9
        c.esi = 0x922E94u;  // 006E00F4 mov esi, 0x922E94
    }
    Push(c, 0xB8CA1C8Cu);  // 006E00F9 push 0xB8CA1C8C
    c.ecx = c.esi;  // 006E00FE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E0105);  // 006E0100 call 0x0011DB70
    if (c.eax == 0) {  // 006E0107 jnz 0x006E011B
        c.eax = R32(0x922EC0u);  // 006E0109 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006E010E push eax
        Push(c, 0xB8CA1C8Cu);  // 006E010F push 0xB8CA1C8C
        c.ecx = c.esi;  // 006E0114 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E011B);  // 006E0116 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006E011B pop esi
    return Ret(c);  // 006E011C ret
}

// ScrField_4C202FDE_MONS1 (006E0120): (ent) key 0x4C202FDE of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_4C202FDE_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 006E0120 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006E0121 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006E0125 push esi
    Push(c, c.eax);  // 006E0126 push eax
    CallAt(c, 0x0011DB20, 0x006E012C);  // 006E0127 call 0x0011DB20
    c.esi = c.eax;  // 006E012C mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E012E add esp, 0x04
    if (c.esi == 0) {  // 006E0133 jnz 0x006E013A
        c.esi = 0x922E94u;  // 006E0135 mov esi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 006E013A push 0x4C202FDE
    c.ecx = c.esi;  // 006E013F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E0146);  // 006E0141 call 0x0011DB70
    if (c.eax == 0) {  // 006E0148 jnz 0x006E0165
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006E014A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 006E0150 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 006E0154 mov edx, [esp+0x04]
        Push(c, c.edx);  // 006E0158 push edx
        Push(c, 0x4C202FDEu);  // 006E0159 push 0x4C202FDE
        c.ecx = c.esi;  // 006E015E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E0165);  // 006E0160 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006E0165 pop esi
    c.ecx = Pop(c);  // 006E0166 pop ecx
    return Ret(c);  // 006E0167 ret
}

// ScrField_A58909FB_MONS1 (006E0170): (ent) key 0xA58909FB of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_A58909FB_MONS1(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006E0170 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006E0174 push esi
    Push(c, c.eax);  // 006E0175 push eax
    CallAt(c, 0x0011DB20, 0x006E017B);  // 006E0176 call 0x0011DB20
    c.esi = c.eax;  // 006E017B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E017D add esp, 0x04
    if (c.esi == 0) {  // 006E0182 jnz 0x006E0189
        c.esi = 0x922E94u;  // 006E0184 mov esi, 0x922E94
    }
    Push(c, 0xA58909FBu);  // 006E0189 push 0xA58909FB
    c.ecx = c.esi;  // 006E018E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E0195);  // 006E0190 call 0x0011DB70
    if (c.eax == 0) {  // 006E0197 jnz 0x006E01AB
        c.eax = R32(0x922EC0u);  // 006E0199 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006E019E push eax
        Push(c, 0xA58909FBu);  // 006E019F push 0xA58909FB
        c.ecx = c.esi;  // 006E01A4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E01AB);  // 006E01A6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006E01AB pop esi
    return Ret(c);  // 006E01AC ret
}

// BroLvl_mons1_InitEntKey0D2773E1 (006E0240): (ent) key 0x0D2773E1 of the entity's script object (the empty table 0x922E94 when it has none) set to -1 (ScriptKeyTable_Set) when ScriptKeyTable_Find does not have it (the same code as BroLvl_prologue_InitEntKey714CEA67, 0x00422B60, of PROLOGUE)
void BroLvl_mons1_InitEntKey0D2773E1(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006E0240 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006E0244 push esi
    Push(c, c.eax);  // 006E0245 push eax
    CallAt(c, 0x0011DB20, 0x006E024B);  // 006E0246 call 0x0011DB20
    c.esi = c.eax;  // 006E024B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E024D add esp, 0x04
    if (c.esi == 0) {  // 006E0252 jnz 0x006E0259
        c.esi = 0x922E94u;  // 006E0254 mov esi, 0x922E94
    }
    Push(c, 0xD2773E1u);  // 006E0259 push 0xD2773E1
    c.ecx = c.esi;  // 006E025E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E0265);  // 006E0260 call 0x0011DB70
    if (c.eax == 0) {  // 006E0267 jnz 0x006E0277
        Push(c, 0xFFFFFFFFu);  // 006E0269 push 0xFFFFFFFF
        Push(c, 0xD2773E1u);  // 006E026B push 0xD2773E1
        c.ecx = c.esi;  // 006E0270 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E0277);  // 006E0272 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006E0277 pop esi
    return Ret(c);  // 006E0278 ret
}

// ScrField_CC9734DC_MONS1 (006E02D0): (ent) key 0xCC9734DC of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_CC9734DC_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 006E02D0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006E02D1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006E02D5 push esi
    Push(c, c.eax);  // 006E02D6 push eax
    CallAt(c, 0x0011DB20, 0x006E02DC);  // 006E02D7 call 0x0011DB20
    c.esi = c.eax;  // 006E02DC mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E02DE add esp, 0x04
    if (c.esi == 0) {  // 006E02E3 jnz 0x006E02EA
        c.esi = 0x922E94u;  // 006E02E5 mov esi, 0x922E94
    }
    Push(c, 0xCC9734DCu);  // 006E02EA push 0xCC9734DC
    c.ecx = c.esi;  // 006E02EF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E02F6);  // 006E02F1 call 0x0011DB70
    if (c.eax == 0) {  // 006E02F8 jnz 0x006E030F
        c.ecx = c.esp + 0x4u;  // 006E02FA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 006E02FE push ecx
        Push(c, 0xCC9734DCu);  // 006E02FF push 0xCC9734DC
        c.ecx = c.esi;  // 006E0304 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 006E0306 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x006E030F);  // 006E030A call 0x00458E10
    }
    c.esi = Pop(c);  // 006E030F pop esi
    c.ecx = Pop(c);  // 006E0310 pop ecx
    return Ret(c);  // 006E0311 ret
}

// ScrField_D50635C7_MONS1 (006E0320): (ent) key 0xD50635C7 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_D50635C7_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 006E0320 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006E0321 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006E0325 push esi
    Push(c, c.eax);  // 006E0326 push eax
    CallAt(c, 0x0011DB20, 0x006E032C);  // 006E0327 call 0x0011DB20
    c.esi = c.eax;  // 006E032C mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E032E add esp, 0x04
    if (c.esi == 0) {  // 006E0333 jnz 0x006E033A
        c.esi = 0x922E94u;  // 006E0335 mov esi, 0x922E94
    }
    Push(c, 0xD50635C7u);  // 006E033A push 0xD50635C7
    c.ecx = c.esi;  // 006E033F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E0346);  // 006E0341 call 0x0011DB70
    if (c.eax == 0) {  // 006E0348 jnz 0x006E0365
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006E034A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 006E0350 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 006E0354 mov edx, [esp+0x04]
        Push(c, c.edx);  // 006E0358 push edx
        Push(c, 0xD50635C7u);  // 006E0359 push 0xD50635C7
        c.ecx = c.esi;  // 006E035E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E0365);  // 006E0360 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006E0365 pop esi
    c.ecx = Pop(c);  // 006E0366 pop ecx
    return Ret(c);  // 006E0367 ret
}

// BroLvl_mons1_InitEntKeyFD2768EA (006E0370): (ent) key 0xFD2768EA of the entity's script object (the empty table 0x922E94 when it has none) set to -1 (ScriptKeyTable_Set) when ScriptKeyTable_Find does not have it (the same code as BroLvl_prologue_InitEntKey714CEA67, 0x00422B60, of PROLOGUE)
void BroLvl_mons1_InitEntKeyFD2768EA(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006E0370 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006E0374 push esi
    Push(c, c.eax);  // 006E0375 push eax
    CallAt(c, 0x0011DB20, 0x006E037B);  // 006E0376 call 0x0011DB20
    c.esi = c.eax;  // 006E037B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E037D add esp, 0x04
    if (c.esi == 0) {  // 006E0382 jnz 0x006E0389
        c.esi = 0x922E94u;  // 006E0384 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 006E0389 push 0xFD2768EA
    c.ecx = c.esi;  // 006E038E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E0395);  // 006E0390 call 0x0011DB70
    if (c.eax == 0) {  // 006E0397 jnz 0x006E03A7
        Push(c, 0xFFFFFFFFu);  // 006E0399 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 006E039B push 0xFD2768EA
        c.ecx = c.esi;  // 006E03A0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E03A7);  // 006E03A2 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006E03A7 pop esi
    return Ret(c);  // 006E03A8 ret
}

// ScrField_FD2768EA_IsSet_MONS1 (006E03B0): (esi result; ent) *result = 1 when ent is valid (0x922214) with a script object holding key 0xFD2768EA not -1, else 0; returns result (the same code as ScrField_h714cea67_IsSet_PROLOGUE, 0x00422BA0, of PROLOGUE)
void ScrField_FD2768EA_IsSet_MONS1(X86Context& c) {
    Push(c, c.edi);  // 006E03B0 push edi
    c.edi = R32(c.esp + 0x8u);  // 006E03B1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 006E03B5 push edi
    CallAt(c, R32(0x922214u), 0x006E03BC);  // 006E03B6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E03BC add esp, 0x04
    if (c.eax != 0) {  // 006E03C1 jz 0x006E03D0
        Push(c, c.edi);  // 006E03C3 push edi
        CallAt(c, 0x0011DB20, 0x006E03C9);  // 006E03C4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006E03C9 add esp, 0x04
        if (c.eax != 0) goto loc_006E03D7;  // 006E03CE jnz 0x006E03D7
    }
    W8(c.esi, uint8_t(0x0u));  // 006E03D0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006E03D3 mov eax, esi
    c.edi = Pop(c);  // 006E03D5 pop edi
    return Ret(c);  // 006E03D6 ret
loc_006E03D7:
    Push(c, 0xFD2768EAu);  // 006E03D7 push 0xFD2768EA
    c.ecx = c.eax;  // 006E03DC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x006E03E3);  // 006E03DE call 0x0011DB70
    if (c.eax != 0) {  // 006E03E5 jz 0x006E03F5
        c.eax = R32(c.eax);  // 006E03E7 mov eax, [eax]
        SetLow8(c.eax, (c.eax != 0xFFFFFFFFu) ? 1u : 0u);  // 006E03EC setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006E03EF mov byte ptr [esi], al
        c.eax = c.esi;  // 006E03F1 mov eax, esi
        c.edi = Pop(c);  // 006E03F3 pop edi
        return Ret(c);  // 006E03F4 ret
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 006E03F5 or eax, 0xFFFFFFFF
    SetLow8(c.eax, (c.eax != 0xFFFFFFFFu) ? 1u : 0u);  // 006E03FB setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006E03FE mov byte ptr [esi], al
    c.eax = c.esi;  // 006E0400 mov eax, esi
    c.edi = Pop(c);  // 006E0402 pop edi
    return Ret(c);  // 006E0403 ret
}

// ScrField_D5039844_MONS1 (006E0410): (ent) key 0xD5039844 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_D5039844_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 006E0410 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006E0411 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006E0415 push esi
    Push(c, c.eax);  // 006E0416 push eax
    CallAt(c, 0x0011DB20, 0x006E041C);  // 006E0417 call 0x0011DB20
    c.esi = c.eax;  // 006E041C mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E041E add esp, 0x04
    if (c.esi == 0) {  // 006E0423 jnz 0x006E042A
        c.esi = 0x922E94u;  // 006E0425 mov esi, 0x922E94
    }
    Push(c, 0xD5039844u);  // 006E042A push 0xD5039844
    c.ecx = c.esi;  // 006E042F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E0436);  // 006E0431 call 0x0011DB70
    if (c.eax == 0) {  // 006E0438 jnz 0x006E0455
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006E043A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 006E0440 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 006E0444 mov edx, [esp+0x04]
        Push(c, c.edx);  // 006E0448 push edx
        Push(c, 0xD5039844u);  // 006E0449 push 0xD5039844
        c.ecx = c.esi;  // 006E044E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E0455);  // 006E0450 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006E0455 pop esi
    c.ecx = Pop(c);  // 006E0456 pop ecx
    return Ret(c);  // 006E0457 ret
}

// ScrField_2E267BEB_MONS1 (006E04A0): (ent) key 0x2E267BEB of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_2E267BEB_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 006E04A0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006E04A1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006E04A5 push esi
    Push(c, c.eax);  // 006E04A6 push eax
    CallAt(c, 0x0011DB20, 0x006E04AC);  // 006E04A7 call 0x0011DB20
    c.esi = c.eax;  // 006E04AC mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E04AE add esp, 0x04
    if (c.esi == 0) {  // 006E04B3 jnz 0x006E04BA
        c.esi = 0x922E94u;  // 006E04B5 mov esi, 0x922E94
    }
    Push(c, 0x2E267BEBu);  // 006E04BA push 0x2E267BEB
    c.ecx = c.esi;  // 006E04BF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E04C6);  // 006E04C1 call 0x0011DB70
    if (c.eax == 0) {  // 006E04C8 jnz 0x006E04DF
        c.ecx = c.esp + 0x4u;  // 006E04CA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 006E04CE push ecx
        Push(c, 0x2E267BEBu);  // 006E04CF push 0x2E267BEB
        c.ecx = c.esi;  // 006E04D4 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 006E04D6 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x006E04DF);  // 006E04DA call 0x00458E10
    }
    c.esi = Pop(c);  // 006E04DF pop esi
    c.ecx = Pop(c);  // 006E04E0 pop ecx
    return Ret(c);  // 006E04E1 ret
}

// ScrField_2E267BEB_IsDefined_MONS1 (006E04F0): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x2E267BEB naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_stuka_wing_IsDefined_PROLOGUE, 0x00422C90, of PROLOGUE)
void ScrField_2E267BEB_IsDefined_MONS1(X86Context& c) {
    Push(c, c.edi);  // 006E04F0 push edi
    c.edi = R32(c.esp + 0x8u);  // 006E04F1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 006E04F5 push edi
    CallAt(c, R32(0x922214u), 0x006E04FC);  // 006E04F6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E04FC add esp, 0x04
    if (c.eax != 0) {  // 006E0501 jz 0x006E0510
        Push(c, c.edi);  // 006E0503 push edi
        CallAt(c, 0x0011DB20, 0x006E0509);  // 006E0504 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006E0509 add esp, 0x04
        if (c.eax != 0) goto loc_006E0517;  // 006E050E jnz 0x006E0517
    }
    W8(c.esi, uint8_t(0x0u));  // 006E0510 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006E0513 mov eax, esi
    c.edi = Pop(c);  // 006E0515 pop edi
    return Ret(c);  // 006E0516 ret
loc_006E0517:
    Push(c, 0x2E267BEBu);  // 006E0517 push 0x2E267BEB
    c.ecx = c.eax;  // 006E051C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x006E0523);  // 006E051E call 0x0011DB70
    if (c.eax != 0) {  // 006E0525 jz 0x006E052B
        c.eax = R32(c.eax);  // 006E0527 mov eax, [eax]
        goto loc_006E052D;  // 006E0529 jmp 0x006E052D
    }
    c.eax = 0u;  // 006E052B xor eax, eax
loc_006E052D:
    Push(c, c.eax);  // 006E052D push eax
    CallAt(c, R32(0x922214u), 0x006E0534);  // 006E052E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E0534 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 006E0539 setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006E053C mov byte ptr [esi], al
    c.eax = c.esi;  // 006E053E mov eax, esi
    c.edi = Pop(c);  // 006E0540 pop edi
    return Ret(c);  // 006E0541 ret
}

// BroLvl_mons1_GetEntKey4CDB7271 (006E0550): (ent) the value of key 0x4CDB7271 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_mons1_GetEntKey4CDB7271(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006E0550 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006E0554 push eax
    CallAt(c, 0x0011DB20, 0x006E055A);  // 006E0555 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E055A add esp, 0x04
    if (c.eax == 0) {  // 006E055F jnz 0x006E0566
        c.eax = 0x922E94u;  // 006E0561 mov eax, 0x922E94
    }
    Push(c, 0x4CDB7271u);  // 006E0566 push 0x4CDB7271
    c.ecx = c.eax;  // 006E056B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006E0572);  // 006E056D call 0x00458DA0
    return Ret(c);  // 006E0572 ret
}

// BroLvl_mons1_GetEntKey1B231515 (006E05D0): (ent) the value of key 0x1B231515 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_mons1_GetEntKey1B231515(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006E05D0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006E05D4 push eax
    CallAt(c, 0x0011DB20, 0x006E05DA);  // 006E05D5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E05DA add esp, 0x04
    if (c.eax == 0) {  // 006E05DF jnz 0x006E05E6
        c.eax = 0x922E94u;  // 006E05E1 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 006E05E6 push 0x1B231515
    c.ecx = c.eax;  // 006E05EB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006E05F2);  // 006E05ED call 0x00458DA0
    return Ret(c);  // 006E05F2 ret
}

// ScrField_AC9B3DFB_MONS1 (006E0600): (ent) key 0xAC9B3DFB of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_AC9B3DFB_MONS1(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006E0600 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006E0604 push esi
    Push(c, c.eax);  // 006E0605 push eax
    CallAt(c, 0x0011DB20, 0x006E060B);  // 006E0606 call 0x0011DB20
    c.esi = c.eax;  // 006E060B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E060D add esp, 0x04
    if (c.esi == 0) {  // 006E0612 jnz 0x006E0619
        c.esi = 0x922E94u;  // 006E0614 mov esi, 0x922E94
    }
    Push(c, 0xAC9B3DFBu);  // 006E0619 push 0xAC9B3DFB
    c.ecx = c.esi;  // 006E061E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E0625);  // 006E0620 call 0x0011DB70
    if (c.eax == 0) {  // 006E0627 jnz 0x006E063B
        c.eax = R32(0x922EC0u);  // 006E0629 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006E062E push eax
        Push(c, 0xAC9B3DFBu);  // 006E062F push 0xAC9B3DFB
        c.ecx = c.esi;  // 006E0634 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E063B);  // 006E0636 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006E063B pop esi
    return Ret(c);  // 006E063C ret
}

// ScrField_AC9B3DFB_IsDefined_MONS1 (006E0640): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0xAC9B3DFB naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_firing_IsDefined_PROLOGUE, 0x00422FD0, of PROLOGUE)
void ScrField_AC9B3DFB_IsDefined_MONS1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 006E0640 push edi
    c.edi = R32(c.esp + 0x8u);  // 006E0641 mov edi, [esp+0x08]
    Push(c, c.edi);  // 006E0645 push edi
    CallAt(c, R32(0x922214u), 0x006E064C);  // 006E0646 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E064C add esp, 0x04
    if (c.eax != 0) {  // 006E0651 jz 0x006E0660
        Push(c, c.edi);  // 006E0653 push edi
        CallAt(c, 0x0011DB20, 0x006E0659);  // 006E0654 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006E0659 add esp, 0x04
        if (c.eax != 0) goto loc_006E0667;  // 006E065E jnz 0x006E0667
    }
    W8(c.esi, uint8_t(0x0u));  // 006E0660 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006E0663 mov eax, esi
    c.edi = Pop(c);  // 006E0665 pop edi
    return Ret(c);  // 006E0666 ret
loc_006E0667:
    Push(c, 0xAC9B3DFBu);  // 006E0667 push 0xAC9B3DFB
    c.ecx = c.eax;  // 006E066C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x006E0673);  // 006E066E call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 006E0675 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 006E067B jz 0x006E068A
        c.eax = R32(c.eax);  // 006E067D mov eax, [eax]
        SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 006E0681 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006E0684 mov byte ptr [esi], al
        c.eax = c.esi;  // 006E0686 mov eax, esi
        c.edi = Pop(c);  // 006E0688 pop edi
        return Ret(c);  // 006E0689 ret
    }
    c.eax = c.ecx;  // 006E068A mov eax, ecx
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 006E068E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006E0691 mov byte ptr [esi], al
    c.eax = c.esi;  // 006E0693 mov eax, esi
    c.edi = Pop(c);  // 006E0695 pop edi
    return Ret(c);  // 006E0696 ret
}

// BroLvl_mons1_GetEntKey6DCBAFF1 (006E06A0): (ent) the value of key 0x6DCBAFF1 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_mons1_GetEntKey6DCBAFF1(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006E06A0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006E06A4 push eax
    CallAt(c, 0x0011DB20, 0x006E06AA);  // 006E06A5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E06AA add esp, 0x04
    if (c.eax == 0) {  // 006E06AF jnz 0x006E06B6
        c.eax = 0x922E94u;  // 006E06B1 mov eax, 0x922E94
    }
    Push(c, 0x6DCBAFF1u);  // 006E06B6 push 0x6DCBAFF1
    c.ecx = c.eax;  // 006E06BB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006E06C2);  // 006E06BD call 0x00458DA0
    return Ret(c);  // 006E06C2 ret
}

// ScrField_0032BC4B_MONS1 (006E06D0): (ent) key 0x032BC4B of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_0032BC4B_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 006E06D0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006E06D1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006E06D5 push esi
    Push(c, c.eax);  // 006E06D6 push eax
    CallAt(c, 0x0011DB20, 0x006E06DC);  // 006E06D7 call 0x0011DB20
    c.esi = c.eax;  // 006E06DC mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E06DE add esp, 0x04
    if (c.esi == 0) {  // 006E06E3 jnz 0x006E06EA
        c.esi = 0x922E94u;  // 006E06E5 mov esi, 0x922E94
    }
    Push(c, 0x32BC4Bu);  // 006E06EA push 0x32BC4B
    c.ecx = c.esi;  // 006E06EF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E06F6);  // 006E06F1 call 0x0011DB70
    if (c.eax == 0) {  // 006E06F8 jnz 0x006E070F
        c.ecx = c.esp + 0x4u;  // 006E06FA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 006E06FE push ecx
        Push(c, 0x32BC4Bu);  // 006E06FF push 0x32BC4B
        c.ecx = c.esi;  // 006E0704 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 006E0706 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x006E070F);  // 006E070A call 0x00458E10
    }
    c.esi = Pop(c);  // 006E070F pop esi
    c.ecx = Pop(c);  // 006E0710 pop ecx
    return Ret(c);  // 006E0711 ret
}

// ScrField_0032BC4B_IsDefined_MONS1 (006E0720): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x032BC4B naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_stuka_wing_IsDefined_PROLOGUE, 0x00422C90, of PROLOGUE)
void ScrField_0032BC4B_IsDefined_MONS1(X86Context& c) {
    Push(c, c.edi);  // 006E0720 push edi
    c.edi = R32(c.esp + 0x8u);  // 006E0721 mov edi, [esp+0x08]
    Push(c, c.edi);  // 006E0725 push edi
    CallAt(c, R32(0x922214u), 0x006E072C);  // 006E0726 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E072C add esp, 0x04
    if (c.eax != 0) {  // 006E0731 jz 0x006E0740
        Push(c, c.edi);  // 006E0733 push edi
        CallAt(c, 0x0011DB20, 0x006E0739);  // 006E0734 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006E0739 add esp, 0x04
        if (c.eax != 0) goto loc_006E0747;  // 006E073E jnz 0x006E0747
    }
    W8(c.esi, uint8_t(0x0u));  // 006E0740 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006E0743 mov eax, esi
    c.edi = Pop(c);  // 006E0745 pop edi
    return Ret(c);  // 006E0746 ret
loc_006E0747:
    Push(c, 0x32BC4Bu);  // 006E0747 push 0x32BC4B
    c.ecx = c.eax;  // 006E074C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x006E0753);  // 006E074E call 0x0011DB70
    if (c.eax != 0) {  // 006E0755 jz 0x006E075B
        c.eax = R32(c.eax);  // 006E0757 mov eax, [eax]
        goto loc_006E075D;  // 006E0759 jmp 0x006E075D
    }
    c.eax = 0u;  // 006E075B xor eax, eax
loc_006E075D:
    Push(c, c.eax);  // 006E075D push eax
    CallAt(c, R32(0x922214u), 0x006E0764);  // 006E075E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E0764 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 006E0769 setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006E076C mov byte ptr [esi], al
    c.eax = c.esi;  // 006E076E mov eax, esi
    c.edi = Pop(c);  // 006E0770 pop edi
    return Ret(c);  // 006E0771 ret
}

// BroLvl_mons1_GetEntKeyCF846B4A (006E0780): (ent) the value of key 0xCF846B4A in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_mons1_GetEntKeyCF846B4A(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006E0780 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006E0784 push eax
    CallAt(c, 0x0011DB20, 0x006E078A);  // 006E0785 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E078A add esp, 0x04
    if (c.eax == 0) {  // 006E078F jnz 0x006E0796
        c.eax = 0x922E94u;  // 006E0791 mov eax, 0x922E94
    }
    Push(c, 0xCF846B4Au);  // 006E0796 push 0xCF846B4A
    c.ecx = c.eax;  // 006E079B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006E07A2);  // 006E079D call 0x00458DA0
    return Ret(c);  // 006E07A2 ret
}

// ScrField_5D927CA7_MONS1 (006E07B0): (ent) key 0x5D927CA7 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_5D927CA7_MONS1(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006E07B0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006E07B4 push esi
    Push(c, c.eax);  // 006E07B5 push eax
    CallAt(c, 0x0011DB20, 0x006E07BB);  // 006E07B6 call 0x0011DB20
    c.esi = c.eax;  // 006E07BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E07BD add esp, 0x04
    if (c.esi == 0) {  // 006E07C2 jnz 0x006E07C9
        c.esi = 0x922E94u;  // 006E07C4 mov esi, 0x922E94
    }
    Push(c, 0x5D927CA7u);  // 006E07C9 push 0x5D927CA7
    c.ecx = c.esi;  // 006E07CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E07D5);  // 006E07D0 call 0x0011DB70
    if (c.eax == 0) {  // 006E07D7 jnz 0x006E07EB
        c.eax = R32(0x922EC0u);  // 006E07D9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006E07DE push eax
        Push(c, 0x5D927CA7u);  // 006E07DF push 0x5D927CA7
        c.ecx = c.esi;  // 006E07E4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E07EB);  // 006E07E6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006E07EB pop esi
    return Ret(c);  // 006E07EC ret
}

// ScrField_7B6F1CB4_MONS1 (006E07F0): (ent) key 0x7B6F1CB4 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_7B6F1CB4_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 006E07F0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006E07F1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006E07F5 push esi
    Push(c, c.eax);  // 006E07F6 push eax
    CallAt(c, 0x0011DB20, 0x006E07FC);  // 006E07F7 call 0x0011DB20
    c.esi = c.eax;  // 006E07FC mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E07FE add esp, 0x04
    if (c.esi == 0) {  // 006E0803 jnz 0x006E080A
        c.esi = 0x922E94u;  // 006E0805 mov esi, 0x922E94
    }
    Push(c, 0x7B6F1CB4u);  // 006E080A push 0x7B6F1CB4
    c.ecx = c.esi;  // 006E080F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E0816);  // 006E0811 call 0x0011DB70
    if (c.eax == 0) {  // 006E0818 jnz 0x006E0835
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006E081A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 006E0820 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 006E0824 mov edx, [esp+0x04]
        Push(c, c.edx);  // 006E0828 push edx
        Push(c, 0x7B6F1CB4u);  // 006E0829 push 0x7B6F1CB4
        c.ecx = c.esi;  // 006E082E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E0835);  // 006E0830 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006E0835 pop esi
    c.ecx = Pop(c);  // 006E0836 pop ecx
    return Ret(c);  // 006E0837 ret
}

// BroLvl_mons1_GetEntKey9FCB880F (006E0840): (ent) the value of key 0x9FCB880F in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_mons1_GetEntKey9FCB880F(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006E0840 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006E0844 push eax
    CallAt(c, 0x0011DB20, 0x006E084A);  // 006E0845 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E084A add esp, 0x04
    if (c.eax == 0) {  // 006E084F jnz 0x006E0856
        c.eax = 0x922E94u;  // 006E0851 mov eax, 0x922E94
    }
    Push(c, 0x9FCB880Fu);  // 006E0856 push 0x9FCB880F
    c.ecx = c.eax;  // 006E085B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006E0862);  // 006E085D call 0x00458DA0
    return Ret(c);  // 006E0862 ret
}

// ScrField_ED4F70C4_MONS1 (006E08C0): (ent) key 0xED4F70C4 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_ED4F70C4_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 006E08C0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006E08C1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006E08C5 push esi
    Push(c, c.eax);  // 006E08C6 push eax
    CallAt(c, 0x0011DB20, 0x006E08CC);  // 006E08C7 call 0x0011DB20
    c.esi = c.eax;  // 006E08CC mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E08CE add esp, 0x04
    if (c.esi == 0) {  // 006E08D3 jnz 0x006E08DA
        c.esi = 0x922E94u;  // 006E08D5 mov esi, 0x922E94
    }
    Push(c, 0xED4F70C4u);  // 006E08DA push 0xED4F70C4
    c.ecx = c.esi;  // 006E08DF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E08E6);  // 006E08E1 call 0x0011DB70
    if (c.eax == 0) {  // 006E08E8 jnz 0x006E0905
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006E08EA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 006E08F0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 006E08F4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 006E08F8 push edx
        Push(c, 0xED4F70C4u);  // 006E08F9 push 0xED4F70C4
        c.ecx = c.esi;  // 006E08FE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E0905);  // 006E0900 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006E0905 pop esi
    c.ecx = Pop(c);  // 006E0906 pop ecx
    return Ret(c);  // 006E0907 ret
}

// BroLvl_mons1_GetEntKey0001CD93 (006EEFF0): (ent) the value of key 0x0001CD93 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x602A40 (0x602A40) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_mons1_GetEntKey0001CD93(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006EEFF0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006EEFF4 push eax
    CallAt(c, 0x0011DB20, 0x006EEFFA);  // 006EEFF5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006EEFFA add esp, 0x04
    if (c.eax == 0) {  // 006EEFFF jnz 0x006EF006
        c.eax = 0x922E94u;  // 006EF001 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006EF006 push 0x1CD93
    c.ecx = c.eax;  // 006EF00B mov ecx, eax
    CallAt(c, 0x00602A40, 0x006EF012);  // 006EF00D call 0x00602A40
    return Ret(c);  // 006EF012 ret
}

// BroLvl_mons1_GetEntKey2D315AF3 (006F31C0): (ent) the value of key 0x2D315AF3 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_mons1_GetEntKey2D315AF3(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006F31C0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006F31C4 push eax
    CallAt(c, 0x0011DB20, 0x006F31CA);  // 006F31C5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F31CA add esp, 0x04
    if (c.eax == 0) {  // 006F31CF jnz 0x006F31D6
        c.eax = 0x922E94u;  // 006F31D1 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F31D6 push 0x2D315AF3
    c.ecx = c.eax;  // 006F31DB mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F31E2);  // 006F31DD call 0x0045CD50
    return Ret(c);  // 006F31E2 ret
}

// BroLvl_mons1_GetEntKey5E241A2A (006F31F0): (ent) the value of key 0x5E241A2A in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_mons1_GetEntKey5E241A2A(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006F31F0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006F31F4 push eax
    CallAt(c, 0x0011DB20, 0x006F31FA);  // 006F31F5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F31FA add esp, 0x04
    if (c.eax == 0) {  // 006F31FF jnz 0x006F3206
        c.eax = 0x922E94u;  // 006F3201 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 006F3206 push 0x5E241A2A
    c.ecx = c.eax;  // 006F320B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F3212);  // 006F320D call 0x0045CD50
    return Ret(c);  // 006F3212 ret
}

// ScrField_5E241A2A_IsDefined_MONS1 (006F3220): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x5E241A2A naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_targets_IsDefined_PROLOGUE, 0x00432D30, of PROLOGUE)
void ScrField_5E241A2A_IsDefined_MONS1(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 006F3220 sub esp, 0x0C
    Push(c, c.edi);  // 006F3223 push edi
    c.edi = R32(c.esp + 0x14u);  // 006F3224 mov edi, [esp+0x14]
    Push(c, c.edi);  // 006F3228 push edi
    CallAt(c, R32(0x922214u), 0x006F322F);  // 006F3229 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F322F add esp, 0x04
    if (c.eax != 0) {  // 006F3234 jz 0x006F3243
        Push(c, c.edi);  // 006F3236 push edi
        CallAt(c, 0x0011DB20, 0x006F323C);  // 006F3237 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006F323C add esp, 0x04
        if (c.eax != 0) goto loc_006F324D;  // 006F3241 jnz 0x006F324D
    }
    W8(c.esi, uint8_t(0x0u));  // 006F3243 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006F3246 mov eax, esi
    c.edi = Pop(c);  // 006F3248 pop edi
    c.esp = c.esp + 0xCu;  // 006F3249 add esp, 0x0C
    return Ret(c);  // 006F324C ret
loc_006F324D:
    Push(c, 0x5E241A2Au);  // 006F324D push 0x5E241A2A
    c.ecx = c.esp + 0x8u;  // 006F3252 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006F3256 push ecx
    c.ecx = c.eax;  // 006F3257 mov ecx, eax
    CallAt(c, 0x0045CD00, 0x006F325E);  // 006F3259 call 0x0045CD00
    c.edi = R32(c.eax + 0x4u);  // 006F325E mov edi, [eax+0x04]
    SetLow8(c.eax, (c.edi != 0) ? 1u : 0u);  // 006F3263 setnz al
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 006F3268 mov eax, [esp+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 006F326C setnz dl
    ua = c.eax;
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 006F3271 mov byte ptr [esi], dl
    if (ua != 0) {  // 006F3273 jz 0x006F327E
        Push(c, c.eax);  // 006F3275 push eax
        CallAt(c, 0x002F5E10, 0x006F327B);  // 006F3276 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F327B add esp, 0x04
    }
    c.eax = c.esi;  // 006F327E mov eax, esi
    c.edi = Pop(c);  // 006F3280 pop edi
    c.esp = c.esp + 0xCu;  // 006F3281 add esp, 0x0C
    return Ret(c);  // 006F3284 ret
}

// BroLvl_mons1_GetEntKeyC5121AEE (006F3290): (ent) the value of key 0xC5121AEE in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_mons1_GetEntKeyC5121AEE(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006F3290 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006F3294 push eax
    CallAt(c, 0x0011DB20, 0x006F329A);  // 006F3295 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F329A add esp, 0x04
    if (c.eax == 0) {  // 006F329F jnz 0x006F32A6
        c.eax = 0x922E94u;  // 006F32A1 mov eax, 0x922E94
    }
    Push(c, 0xC5121AEEu);  // 006F32A6 push 0xC5121AEE
    c.ecx = c.eax;  // 006F32AB mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F32B2);  // 006F32AD call 0x0045CD50
    return Ret(c);  // 006F32B2 ret
}

// ScrField_C5121AEE_IsDefined_MONS1 (006F32C0): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0xC5121AEE naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_targets_IsDefined_PROLOGUE, 0x00432D30, of PROLOGUE)
void ScrField_C5121AEE_IsDefined_MONS1(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 006F32C0 sub esp, 0x0C
    Push(c, c.edi);  // 006F32C3 push edi
    c.edi = R32(c.esp + 0x14u);  // 006F32C4 mov edi, [esp+0x14]
    Push(c, c.edi);  // 006F32C8 push edi
    CallAt(c, R32(0x922214u), 0x006F32CF);  // 006F32C9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F32CF add esp, 0x04
    if (c.eax != 0) {  // 006F32D4 jz 0x006F32E3
        Push(c, c.edi);  // 006F32D6 push edi
        CallAt(c, 0x0011DB20, 0x006F32DC);  // 006F32D7 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006F32DC add esp, 0x04
        if (c.eax != 0) goto loc_006F32ED;  // 006F32E1 jnz 0x006F32ED
    }
    W8(c.esi, uint8_t(0x0u));  // 006F32E3 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006F32E6 mov eax, esi
    c.edi = Pop(c);  // 006F32E8 pop edi
    c.esp = c.esp + 0xCu;  // 006F32E9 add esp, 0x0C
    return Ret(c);  // 006F32EC ret
loc_006F32ED:
    Push(c, 0xC5121AEEu);  // 006F32ED push 0xC5121AEE
    c.ecx = c.esp + 0x8u;  // 006F32F2 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006F32F6 push ecx
    c.ecx = c.eax;  // 006F32F7 mov ecx, eax
    CallAt(c, 0x0045CD00, 0x006F32FE);  // 006F32F9 call 0x0045CD00
    c.edi = R32(c.eax + 0x4u);  // 006F32FE mov edi, [eax+0x04]
    SetLow8(c.eax, (c.edi != 0) ? 1u : 0u);  // 006F3303 setnz al
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 006F3308 mov eax, [esp+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 006F330C setnz dl
    ua = c.eax;
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 006F3311 mov byte ptr [esi], dl
    if (ua != 0) {  // 006F3313 jz 0x006F331E
        Push(c, c.eax);  // 006F3315 push eax
        CallAt(c, 0x002F5E10, 0x006F331B);  // 006F3316 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F331B add esp, 0x04
    }
    c.eax = c.esi;  // 006F331E mov eax, esi
    c.edi = Pop(c);  // 006F3320 pop edi
    c.esp = c.esp + 0xCu;  // 006F3321 add esp, 0x0C
    return Ret(c);  // 006F3324 ret
}

// BroLvl_mons1_GetEntKeyCBA2ABE2 (00702690): (ent) the value of key 0xCBA2ABE2 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x4E9B30 (0x4E9B30) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_mons1_GetEntKeyCBA2ABE2(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00702690 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00702694 push eax
    CallAt(c, 0x0011DB20, 0x0070269A);  // 00702695 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0070269A add esp, 0x04
    if (c.eax == 0) {  // 0070269F jnz 0x007026A6
        c.eax = 0x922E94u;  // 007026A1 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 007026A6 push 0xCBA2ABE2
    c.ecx = c.eax;  // 007026AB mov ecx, eax
    CallAt(c, 0x004E9B30, 0x007026B2);  // 007026AD call 0x004E9B30
    return Ret(c);  // 007026B2 ret
}

// BroLvl_mons1_SetVarAccessors (00721CB0): (table) the level variable accessors put in the table's slots +0x14 to +0x50 (0x73C740 to 0x73CC90) (the same code as BroLvl_prologue_SetVarAccessors, 0x004533D0, of PROLOGUE)
void BroLvl_mons1_SetVarAccessors(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00721CB0 mov eax, [esp+0x04]
    W32(c.eax + 0x14u, 0x73C740u);  // 00721CB4 mov dword ptr [eax+0x14], 0x73C740
    W32(c.eax + 0x18u, 0x73C800u);  // 00721CBB mov dword ptr [eax+0x18], 0x73C800
    W32(c.eax + 0x1Cu, 0x73C8A0u);  // 00721CC2 mov dword ptr [eax+0x1C], 0x73C8A0
    W32(c.eax + 0x20u, 0x73C8E0u);  // 00721CC9 mov dword ptr [eax+0x20], 0x73C8E0
    W32(c.eax + 0x24u, 0x73C910u);  // 00721CD0 mov dword ptr [eax+0x24], 0x73C910
    W32(c.eax + 0x28u, 0x73C960u);  // 00721CD7 mov dword ptr [eax+0x28], 0x73C960
    W32(c.eax + 0x2Cu, 0x73C990u);  // 00721CDE mov dword ptr [eax+0x2C], 0x73C990
    W32(c.eax + 0x30u, 0x73C9D0u);  // 00721CE5 mov dword ptr [eax+0x30], 0x73C9D0
    W32(c.eax + 0x34u, 0x73CA00u);  // 00721CEC mov dword ptr [eax+0x34], 0x73CA00
    W32(c.eax + 0x38u, 0x73CAC0u);  // 00721CF3 mov dword ptr [eax+0x38], 0x73CAC0
    W32(c.eax + 0x3Cu, 0x73CB60u);  // 00721CFA mov dword ptr [eax+0x3C], 0x73CB60
    W32(c.eax + 0x40u, 0x73CBA0u);  // 00721D01 mov dword ptr [eax+0x40], 0x73CBA0
    W32(c.eax + 0x44u, 0x73CBD0u);  // 00721D08 mov dword ptr [eax+0x44], 0x73CBD0
    W32(c.eax + 0x48u, 0x73CC20u);  // 00721D0F mov dword ptr [eax+0x48], 0x73CC20
    W32(c.eax + 0x4Cu, 0x73CC50u);  // 00721D16 mov dword ptr [eax+0x4C], 0x73CC50
    W32(c.eax + 0x50u, 0x73CC90u);  // 00721D1D mov dword ptr [eax+0x50], 0x73CC90
    return Ret(c);  // 00721D24 ret
}

// BroLvl_mons1_Shutdown (007245A0): the objects at 0x921FE4 and 0x921FE8, when there are any, deleted (their deleting destructor, flag 1); the words 0x921FDC, 0x921FE0, 0x921FE4, 0x921FE8, 0x922EE0, 0x922EE4, 0x922EF8 and 0x922EFC cleared; the twelve static hash maps destroyed (the section's StaticHashMap_..._CreateOrDestroy_MONS1 functions with 1) (the same code as BroLvl_oran_Shutdown, 0x004A6E10, of ORAN)
void BroLvl_mons1_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x921FE4u);  // 007245A0 mov ecx, [0x00921FE4]
    Push(c, c.esi);  // 007245A6 push esi
    c.esi = 0u;  // 007245A7 xor esi, esi
    if (c.ecx != c.esi) {  // 007245AB jz 0x007245B3
        c.eax = R32(c.ecx);  // 007245AD mov eax, [ecx]
        Push(c, 0x1u);  // 007245AF push 0x01
        CallAt(c, R32(c.eax), 0x007245B3);  // 007245B1 call [eax]
    }
    c.ecx = R32(0x921FE8u);  // 007245B3 mov ecx, [0x00921FE8]
    ua = c.ecx; ub = c.esi;
    W32(0x921FE4u, c.esi);  // 007245BB mov [0x00921FE4], esi
    W32(0x921FDCu, c.esi);  // 007245C1 mov [0x00921FDC], esi
    W32(0x922EF8u, c.esi);  // 007245C7 mov [0x00922EF8], esi
    W32(0x922EE0u, c.esi);  // 007245CD mov [0x00922EE0], esi
    if (ua != ub) {  // 007245D3 jz 0x007245DB
        c.edx = R32(c.ecx);  // 007245D5 mov edx, [ecx]
        Push(c, 0x1u);  // 007245D7 push 0x01
        CallAt(c, R32(c.edx), 0x007245DB);  // 007245D9 call [edx]
    }
    Push(c, 0x1u);  // 007245DB push 0x01
    W32(0x921FE8u, c.esi);  // 007245DD mov [0x00921FE8], esi
    W32(0x921FE0u, c.esi);  // 007245E3 mov [0x00921FE0], esi
    W32(0x922EFCu, c.esi);  // 007245E9 mov [0x00922EFC], esi
    W32(0x922EE4u, c.esi);  // 007245EF mov [0x00922EE4], esi
    CallAt(c, 0x0073C1C0, 0x007245FA);  // 007245F5 call 0x0073C1C0
    Push(c, 0x1u);  // 007245FA push 0x01
    CallAt(c, 0x0073CCC0, 0x00724601);  // 007245FC call 0x0073CCC0
    Push(c, 0x1u);  // 00724601 push 0x01
    CallAt(c, 0x0073CD70, 0x00724608);  // 00724603 call 0x0073CD70
    Push(c, 0x1u);  // 00724608 push 0x01
    CallAt(c, 0x0073C270, 0x0072460F);  // 0072460A call 0x0073C270
    Push(c, 0x1u);  // 0072460F push 0x01
    CallAt(c, 0x0073C320, 0x00724616);  // 00724611 call 0x0073C320
    Push(c, 0x1u);  // 00724616 push 0x01
    CallAt(c, 0x0073C3D0, 0x0072461D);  // 00724618 call 0x0073C3D0
    Push(c, 0x1u);  // 0072461D push 0x01
    CallAt(c, 0x0073C480, 0x00724624);  // 0072461F call 0x0073C480
    Push(c, 0x1u);  // 00724624 push 0x01
    CallAt(c, 0x0073CE20, 0x0072462B);  // 00724626 call 0x0073CE20
    Push(c, 0x1u);  // 0072462B push 0x01
    CallAt(c, 0x0073C530, 0x00724632);  // 0072462D call 0x0073C530
    Push(c, 0x1u);  // 00724632 push 0x01
    CallAt(c, 0x0073CED0, 0x00724639);  // 00724634 call 0x0073CED0
    Push(c, 0x1u);  // 00724639 push 0x01
    CallAt(c, 0x0073C5E0, 0x00724640);  // 0072463B call 0x0073C5E0
    Push(c, 0x1u);  // 00724640 push 0x01
    CallAt(c, 0x0073C690, 0x00724647);  // 00724642 call 0x0073C690
    c.esp = c.esp + 0x30u;  // 00724647 add esp, 0x30
    c.esi = Pop(c);  // 0072464A pop esi
    return Ret(c);  // 0072464B ret
}

// AeThreadFunctor3_ent_ent_hash_Invoke_MONS1 (0073A160): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor3_ent_ent_hash_Invoke, 0x00459C80, of PROLOGUE)
void AeThreadFunctor3_ent_ent_hash_Invoke_MONS1(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 0073A160 mov eax, [ecx+0x10]
    c.edx = R32(c.ecx + 0xCu);  // 0073A163 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0073A166 push eax
    Push(c, c.ecx);  // 0073A167 push ecx
    c.eax = c.esp;  // 0073A168 mov eax, esp
    W32(c.eax, c.edx);  // 0073A16A mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0073A16C mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0073A16F push ecx
    c.eax = c.esp;  // 0073A170 mov eax, esp
    W32(c.eax, c.edx);  // 0073A172 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0073A177);  // 0073A174 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 0073A177 add esp, 0x0C
    return Ret(c);  // 0073A17A ret
}

// AeThreadFunctor4_ent_ent_f_f_Invoke_MONS1 (0073A180): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor4_ent_ent_f_f_Invoke, 0x00459270, of PROLOGUE)
void AeThreadFunctor4_ent_ent_f_f_Invoke_MONS1(X86Context& c) {
    c.eax = R32(c.ecx + 0x14u);  // 0073A180 mov eax, [ecx+0x14]
    c.edx = R32(c.ecx + 0x10u);  // 0073A183 mov edx, [ecx+0x10]
    Push(c, c.eax);  // 0073A186 push eax
    Push(c, c.edx);  // 0073A187 push edx
    c.edx = R32(c.ecx + 0xCu);  // 0073A188 mov edx, [ecx+0x0C]
    Push(c, c.ecx);  // 0073A18B push ecx
    c.eax = c.esp;  // 0073A18C mov eax, esp
    W32(c.eax, c.edx);  // 0073A18E mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0073A190 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0073A193 push ecx
    c.eax = c.esp;  // 0073A194 mov eax, esp
    W32(c.eax, c.edx);  // 0073A196 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0073A19B);  // 0073A198 call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 0073A19B add esp, 0x10
    return Ret(c);  // 0073A19E ret
}

// AeThreadFunctor4_ent_i_f_f_Invoke_MONS1 (0073A730): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor4_ent_i_f_f_Invoke, 0x00459C60, of PROLOGUE)
void AeThreadFunctor4_ent_i_f_f_Invoke_MONS1(X86Context& c) {
    c.eax = R32(c.ecx + 0x14u);  // 0073A730 mov eax, [ecx+0x14]
    c.edx = R32(c.ecx + 0x10u);  // 0073A733 mov edx, [ecx+0x10]
    Push(c, c.eax);  // 0073A736 push eax
    c.eax = R32(c.ecx + 0xCu);  // 0073A737 mov eax, [ecx+0x0C]
    Push(c, c.edx);  // 0073A73A push edx
    c.edx = R32(c.ecx + 0x8u);  // 0073A73B mov edx, [ecx+0x08]
    Push(c, c.eax);  // 0073A73E push eax
    Push(c, c.ecx);  // 0073A73F push ecx
    c.eax = c.esp;  // 0073A740 mov eax, esp
    W32(c.eax, c.edx);  // 0073A742 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0073A747);  // 0073A744 call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 0073A747 add esp, 0x10
    return Ret(c);  // 0073A74A ret
}

// AeThreadFunctor3_ent_i_f_Invoke_MONS1 (0073A840): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor3_ent_i_f_Invoke, 0x00459290, of PROLOGUE)
void AeThreadFunctor3_ent_i_f_Invoke_MONS1(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 0073A840 mov eax, [ecx+0x10]
    c.edx = R32(c.ecx + 0xCu);  // 0073A843 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0073A846 push eax
    Push(c, c.edx);  // 0073A847 push edx
    c.edx = R32(c.ecx + 0x8u);  // 0073A848 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0073A84B push ecx
    c.eax = c.esp;  // 0073A84C mov eax, esp
    W32(c.eax, c.edx);  // 0073A84E mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0073A853);  // 0073A850 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 0073A853 add esp, 0x0C
    return Ret(c);  // 0073A856 ret
}

// Scr_StartThread_ent_str_str_f_f_b_MONS1 (0073A940): (ent, body, arguments...) a thread functor (vtable 0x81A348, built by 0x739950) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_str_f_f_b_PROLOGUE, 0x0045A720, of PROLOGUE)
void Scr_StartThread_ent_str_str_f_f_b_MONS1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073A940 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073A942 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073A947 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073A94D push eax
    W32(c.fs_base, c.esp);  // 0073A94E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073A955 push ecx
    Push(c, 0x20u);  // 0073A956 push 0x20
    CallAt(c, R32(0x922928u), 0x0073A95E);  // 0073A958 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073A95E add esp, 0x04
    W32(c.esp, c.eax);  // 0073A961 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073A966 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073A96E jz 0x0073A99C
        c.ecx = R32(c.esp + 0x3Cu);  // 0073A970 mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x38u);  // 0073A974 mov edx, [esp+0x38]
        Push(c, c.ecx);  // 0073A978 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0073A979 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 0073A97D push edx
        c.edx = R32(c.esp + 0x38u);  // 0073A97E mov edx, [esp+0x38]
        Push(c, c.ecx);  // 0073A982 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0073A983 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 0073A987 push edx
        Push(c, c.ecx);  // 0073A988 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0073A989 mov ecx, [esp+0x38]
        c.edx = c.esp + 0x3Cu;  // 0073A98D lea edx, [esp+0x3C]
        Push(c, c.edx);  // 0073A991 push edx
        Push(c, c.ecx);  // 0073A992 push ecx
        c.ecx = c.eax;  // 0073A993 mov ecx, eax
        CallAt(c, 0x00739950, 0x0073A99A);  // 0073A995 call 0x00739950
        goto loc_0073A99E;  // 0073A99A jmp 0x0073A99E
    }
    c.eax = 0u;  // 0073A99C xor eax, eax
loc_0073A99E:
    c.edx = R32(c.esp + 0x14u);  // 0073A99E mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0073A9A2 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0073A9A6 push edx
    c.edx = R32(c.esp + 0x20u);  // 0073A9A7 mov edx, [esp+0x20]
    Push(c, c.eax);  // 0073A9AB push eax
    c.eax = R32(c.esp + 0x30u);  // 0073A9AC mov eax, [esp+0x30]
    Push(c, c.eax);  // 0073A9B0 push eax
    c.eax = R32(c.esp + 0x24u);  // 0073A9B1 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0073A9B5 push ecx
    Push(c, c.edx);  // 0073A9B6 push edx
    Push(c, c.eax);  // 0073A9B7 push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073A9B8 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073A9C6);  // 0073A9C0 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073A9C6 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073A9CA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073A9D1 add esp, 0x28
    return Ret(c);  // 0073A9D4 ret
}

// Scr_StartThread_ent_str_f_f_MONS1 (0073A9E0): (ent, body, arguments...) a thread functor (vtable 0x81A354, built by 0x739A70) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_MONS1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073A9E0 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073A9E2 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073A9E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073A9ED push eax
    W32(c.fs_base, c.esp);  // 0073A9EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073A9F5 push ecx
    Push(c, 0x18u);  // 0073A9F6 push 0x18
    CallAt(c, R32(0x922928u), 0x0073A9FE);  // 0073A9F8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073A9FE add esp, 0x04
    W32(c.esp, c.eax);  // 0073AA01 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073AA06 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073AA0E jz 0x0073AA32
        c.ecx = R32(c.esp + 0x34u);  // 0073AA10 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0073AA14 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0073AA18 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0073AA19 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0073AA1D push edx
        Push(c, c.ecx);  // 0073AA1E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0073AA1F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0073AA23 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0073AA27 push edx
        Push(c, c.ecx);  // 0073AA28 push ecx
        c.ecx = c.eax;  // 0073AA29 mov ecx, eax
        CallAt(c, 0x00739A70, 0x0073AA30);  // 0073AA2B call 0x00739A70
        goto loc_0073AA34;  // 0073AA30 jmp 0x0073AA34
    }
    c.eax = 0u;  // 0073AA32 xor eax, eax
loc_0073AA34:
    c.edx = R32(c.esp + 0x14u);  // 0073AA34 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0073AA38 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0073AA3C push edx
    c.edx = R32(c.esp + 0x20u);  // 0073AA3D mov edx, [esp+0x20]
    Push(c, c.eax);  // 0073AA41 push eax
    c.eax = R32(c.esp + 0x30u);  // 0073AA42 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0073AA46 push eax
    c.eax = R32(c.esp + 0x24u);  // 0073AA47 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0073AA4B push ecx
    Push(c, c.edx);  // 0073AA4C push edx
    Push(c, c.eax);  // 0073AA4D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073AA4E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073AA5C);  // 0073AA56 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073AA5C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073AA60 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073AA67 add esp, 0x28
    return Ret(c);  // 0073AA6A ret
}

// Scr_StartThread_ent_str_str_u_u_MONS1 (0073AB20): a script functor (entity, string, string, word, word) made with memory from the script interface's 0x922928 (0x739CA0; none when it gives none) and started through 0x92216C with the other arguments; in an SEH frame (the same code as Scr_StartThread_ent_str_str_u_u_ORAN, 0x004B0A50, of ORAN)
void Scr_StartThread_ent_str_str_u_u_MONS1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073AB20 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073AB22 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073AB27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073AB2D push eax
    W32(c.fs_base, c.esp);  // 0073AB2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073AB35 push ecx
    Push(c, 0x1Cu);  // 0073AB36 push 0x1C
    CallAt(c, R32(0x922928u), 0x0073AB3E);  // 0073AB38 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073AB3E add esp, 0x04
    W32(c.esp, c.eax);  // 0073AB41 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073AB46 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073AB4E jz 0x0073AB77
        c.ecx = R32(c.esp + 0x38u);  // 0073AB50 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 0073AB54 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0073AB58 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0073AB59 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 0073AB5D push edx
        c.edx = R32(c.esp + 0x34u);  // 0073AB5E mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0073AB62 push ecx
        Push(c, c.edx);  // 0073AB63 push edx
        c.edx = R32(c.esp + 0x34u);  // 0073AB64 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 0073AB68 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0073AB6C push ecx
        Push(c, c.edx);  // 0073AB6D push edx
        c.ecx = c.eax;  // 0073AB6E mov ecx, eax
        CallAt(c, 0x00739CA0, 0x0073AB75);  // 0073AB70 call 0x00739CA0
        goto loc_0073AB79;  // 0073AB75 jmp 0x0073AB79
    }
    c.eax = 0u;  // 0073AB77 xor eax, eax
loc_0073AB79:
    c.ecx = R32(c.esp + 0x14u);  // 0073AB79 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0073AB7D mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0073AB81 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0073AB82 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0073AB86 push eax
    c.eax = R32(c.esp + 0x28u);  // 0073AB87 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0073AB8B push edx
    c.edx = R32(c.esp + 0x24u);  // 0073AB8C mov edx, [esp+0x24]
    Push(c, c.eax);  // 0073AB90 push eax
    Push(c, c.ecx);  // 0073AB91 push ecx
    Push(c, c.edx);  // 0073AB92 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073AB93 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073ABA1);  // 0073AB9B call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073ABA1 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073ABA5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073ABAC add esp, 0x28
    return Ret(c);  // 0073ABAF ret
}

// Scr_StartThread_ent_str_str_f_f_b_MONS1_73ABB0 (0073ABB0): (ent, body, arguments...) a thread functor (vtable 0x81A378, built by 0x739D60) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_str_f_f_b_PROLOGUE, 0x0045A720, of PROLOGUE)
void Scr_StartThread_ent_str_str_f_f_b_MONS1_73ABB0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073ABB0 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073ABB2 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073ABB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073ABBD push eax
    W32(c.fs_base, c.esp);  // 0073ABBE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073ABC5 push ecx
    Push(c, 0x20u);  // 0073ABC6 push 0x20
    CallAt(c, R32(0x922928u), 0x0073ABCE);  // 0073ABC8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073ABCE add esp, 0x04
    W32(c.esp, c.eax);  // 0073ABD1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073ABD6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073ABDE jz 0x0073AC0C
        c.ecx = R32(c.esp + 0x3Cu);  // 0073ABE0 mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x38u);  // 0073ABE4 mov edx, [esp+0x38]
        Push(c, c.ecx);  // 0073ABE8 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0073ABE9 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 0073ABED push edx
        c.edx = R32(c.esp + 0x38u);  // 0073ABEE mov edx, [esp+0x38]
        Push(c, c.ecx);  // 0073ABF2 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0073ABF3 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 0073ABF7 push edx
        Push(c, c.ecx);  // 0073ABF8 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0073ABF9 mov ecx, [esp+0x38]
        c.edx = c.esp + 0x3Cu;  // 0073ABFD lea edx, [esp+0x3C]
        Push(c, c.edx);  // 0073AC01 push edx
        Push(c, c.ecx);  // 0073AC02 push ecx
        c.ecx = c.eax;  // 0073AC03 mov ecx, eax
        CallAt(c, 0x00739D60, 0x0073AC0A);  // 0073AC05 call 0x00739D60
        goto loc_0073AC0E;  // 0073AC0A jmp 0x0073AC0E
    }
    c.eax = 0u;  // 0073AC0C xor eax, eax
loc_0073AC0E:
    c.edx = R32(c.esp + 0x14u);  // 0073AC0E mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0073AC12 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0073AC16 push edx
    c.edx = R32(c.esp + 0x20u);  // 0073AC17 mov edx, [esp+0x20]
    Push(c, c.eax);  // 0073AC1B push eax
    c.eax = R32(c.esp + 0x30u);  // 0073AC1C mov eax, [esp+0x30]
    Push(c, c.eax);  // 0073AC20 push eax
    c.eax = R32(c.esp + 0x24u);  // 0073AC21 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0073AC25 push ecx
    Push(c, c.edx);  // 0073AC26 push edx
    Push(c, c.eax);  // 0073AC27 push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073AC28 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073AC36);  // 0073AC30 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073AC36 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073AC3A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073AC41 add esp, 0x28
    return Ret(c);  // 0073AC44 ret
}

// Scr_StartThread_ent_ent_hash_str_ent_ent_b_MONS1 (0073ACE0): (ent, body, arguments...) a thread functor (vtable 0x81A390, built by 0x739F80) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_ent_hash_str_ent_ent_b_PROLOGUE, 0x0045AA30, of PROLOGUE)
void Scr_StartThread_ent_ent_hash_str_ent_ent_b_MONS1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073ACE0 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073ACE2 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073ACE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073ACED push eax
    W32(c.fs_base, c.esp);  // 0073ACEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073ACF5 push ecx
    Push(c, 0x24u);  // 0073ACF6 push 0x24
    CallAt(c, R32(0x922928u), 0x0073ACFE);  // 0073ACF8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073ACFE add esp, 0x04
    W32(c.esp, c.eax);  // 0073AD01 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073AD06 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073AD0E jz 0x0073AD41
        c.ecx = R32(c.esp + 0x40u);  // 0073AD10 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x3Cu);  // 0073AD14 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0073AD18 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 0073AD19 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 0073AD1D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0073AD1E mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0073AD22 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 0073AD23 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 0073AD27 push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0073AD28 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0073AD2C push ecx
        Push(c, c.edx);  // 0073AD2D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0073AD2E mov edx, [esp+0x3C]
        c.ecx = c.esp + 0x40u;  // 0073AD32 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 0073AD36 push ecx
        Push(c, c.edx);  // 0073AD37 push edx
        c.ecx = c.eax;  // 0073AD38 mov ecx, eax
        CallAt(c, 0x00739F80, 0x0073AD3F);  // 0073AD3A call 0x00739F80
        goto loc_0073AD43;  // 0073AD3F jmp 0x0073AD43
    }
    c.eax = 0u;  // 0073AD41 xor eax, eax
loc_0073AD43:
    c.ecx = R32(c.esp + 0x14u);  // 0073AD43 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0073AD47 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0073AD4B push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0073AD4C mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0073AD50 push eax
    c.eax = R32(c.esp + 0x28u);  // 0073AD51 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0073AD55 push edx
    c.edx = R32(c.esp + 0x24u);  // 0073AD56 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0073AD5A push eax
    Push(c, c.ecx);  // 0073AD5B push ecx
    Push(c, c.edx);  // 0073AD5C push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073AD5D mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073AD6B);  // 0073AD65 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073AD6B mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073AD6F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073AD76 add esp, 0x28
    return Ret(c);  // 0073AD79 ret
}

// Scr_StartThread_ent_str_f_f_MONS1_73AD80 (0073AD80): (ent, body, arguments...) a thread functor (vtable 0x81A39C, built by 0x73A0B0) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_MONS1_73AD80(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073AD80 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073AD82 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073AD87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073AD8D push eax
    W32(c.fs_base, c.esp);  // 0073AD8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073AD95 push ecx
    Push(c, 0x18u);  // 0073AD96 push 0x18
    CallAt(c, R32(0x922928u), 0x0073AD9E);  // 0073AD98 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073AD9E add esp, 0x04
    W32(c.esp, c.eax);  // 0073ADA1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073ADA6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073ADAE jz 0x0073ADD2
        c.ecx = R32(c.esp + 0x34u);  // 0073ADB0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0073ADB4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0073ADB8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0073ADB9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0073ADBD push edx
        Push(c, c.ecx);  // 0073ADBE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0073ADBF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0073ADC3 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0073ADC7 push edx
        Push(c, c.ecx);  // 0073ADC8 push ecx
        c.ecx = c.eax;  // 0073ADC9 mov ecx, eax
        CallAt(c, 0x0073A0B0, 0x0073ADD0);  // 0073ADCB call 0x0073A0B0
        goto loc_0073ADD4;  // 0073ADD0 jmp 0x0073ADD4
    }
    c.eax = 0u;  // 0073ADD2 xor eax, eax
loc_0073ADD4:
    c.edx = R32(c.esp + 0x14u);  // 0073ADD4 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0073ADD8 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0073ADDC push edx
    c.edx = R32(c.esp + 0x20u);  // 0073ADDD mov edx, [esp+0x20]
    Push(c, c.eax);  // 0073ADE1 push eax
    c.eax = R32(c.esp + 0x30u);  // 0073ADE2 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0073ADE6 push eax
    c.eax = R32(c.esp + 0x24u);  // 0073ADE7 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0073ADEB push ecx
    Push(c, c.edx);  // 0073ADEC push edx
    Push(c, c.eax);  // 0073ADED push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073ADEE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073ADFC);  // 0073ADF6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073ADFC mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073AE00 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073AE07 add esp, 0x28
    return Ret(c);  // 0073AE0A ret
}

// Scr_StartThread_ent_str_str_u_u_MONS1_73AE10 (0073AE10): a script functor (entity, string, string, word, word) made with memory from the script interface's 0x922928 (0x73A1A0; none when it gives none) and started through 0x92216C with the other arguments; in an SEH frame (the same code as Scr_StartThread_ent_str_str_u_u_ORAN, 0x004B0A50, of ORAN)
void Scr_StartThread_ent_str_str_u_u_MONS1_73AE10(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073AE10 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073AE12 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073AE17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073AE1D push eax
    W32(c.fs_base, c.esp);  // 0073AE1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073AE25 push ecx
    Push(c, 0x1Cu);  // 0073AE26 push 0x1C
    CallAt(c, R32(0x922928u), 0x0073AE2E);  // 0073AE28 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073AE2E add esp, 0x04
    W32(c.esp, c.eax);  // 0073AE31 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073AE36 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073AE3E jz 0x0073AE67
        c.ecx = R32(c.esp + 0x38u);  // 0073AE40 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 0073AE44 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0073AE48 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0073AE49 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 0073AE4D push edx
        c.edx = R32(c.esp + 0x34u);  // 0073AE4E mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0073AE52 push ecx
        Push(c, c.edx);  // 0073AE53 push edx
        c.edx = R32(c.esp + 0x34u);  // 0073AE54 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 0073AE58 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0073AE5C push ecx
        Push(c, c.edx);  // 0073AE5D push edx
        c.ecx = c.eax;  // 0073AE5E mov ecx, eax
        CallAt(c, 0x0073A1A0, 0x0073AE65);  // 0073AE60 call 0x0073A1A0
        goto loc_0073AE69;  // 0073AE65 jmp 0x0073AE69
    }
    c.eax = 0u;  // 0073AE67 xor eax, eax
loc_0073AE69:
    c.ecx = R32(c.esp + 0x14u);  // 0073AE69 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0073AE6D mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0073AE71 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0073AE72 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0073AE76 push eax
    c.eax = R32(c.esp + 0x28u);  // 0073AE77 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0073AE7B push edx
    c.edx = R32(c.esp + 0x24u);  // 0073AE7C mov edx, [esp+0x24]
    Push(c, c.eax);  // 0073AE80 push eax
    Push(c, c.ecx);  // 0073AE81 push ecx
    Push(c, c.edx);  // 0073AE82 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073AE83 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073AE91);  // 0073AE8B call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073AE91 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073AE95 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073AE9C add esp, 0x28
    return Ret(c);  // 0073AE9F ret
}

// Scr_StartThread_ent_str_f_f_MONS1_73AF40 (0073AF40): (ent, body, arguments...) a thread functor (vtable 0x81A3E4, built by 0x73A3E0) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_MONS1_73AF40(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073AF40 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073AF42 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073AF47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073AF4D push eax
    W32(c.fs_base, c.esp);  // 0073AF4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073AF55 push ecx
    Push(c, 0x18u);  // 0073AF56 push 0x18
    CallAt(c, R32(0x922928u), 0x0073AF5E);  // 0073AF58 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073AF5E add esp, 0x04
    W32(c.esp, c.eax);  // 0073AF61 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073AF66 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073AF6E jz 0x0073AF92
        c.ecx = R32(c.esp + 0x34u);  // 0073AF70 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0073AF74 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0073AF78 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0073AF79 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0073AF7D push edx
        Push(c, c.ecx);  // 0073AF7E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0073AF7F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0073AF83 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0073AF87 push edx
        Push(c, c.ecx);  // 0073AF88 push ecx
        c.ecx = c.eax;  // 0073AF89 mov ecx, eax
        CallAt(c, 0x0073A3E0, 0x0073AF90);  // 0073AF8B call 0x0073A3E0
        goto loc_0073AF94;  // 0073AF90 jmp 0x0073AF94
    }
    c.eax = 0u;  // 0073AF92 xor eax, eax
loc_0073AF94:
    c.edx = R32(c.esp + 0x14u);  // 0073AF94 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0073AF98 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0073AF9C push edx
    c.edx = R32(c.esp + 0x20u);  // 0073AF9D mov edx, [esp+0x20]
    Push(c, c.eax);  // 0073AFA1 push eax
    c.eax = R32(c.esp + 0x30u);  // 0073AFA2 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0073AFA6 push eax
    c.eax = R32(c.esp + 0x24u);  // 0073AFA7 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0073AFAB push ecx
    Push(c, c.edx);  // 0073AFAC push edx
    Push(c, c.eax);  // 0073AFAD push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073AFAE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073AFBC);  // 0073AFB6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073AFBC mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073AFC0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073AFC7 add esp, 0x28
    return Ret(c);  // 0073AFCA ret
}

// Scr_StartThread_ent_str_str_f_f_b_MONS1_73B060 (0073B060): (ent, body, arguments...) a thread functor (vtable 0x81A3FC, built by 0x73A610) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_str_f_f_b_PROLOGUE, 0x0045A720, of PROLOGUE)
void Scr_StartThread_ent_str_str_f_f_b_MONS1_73B060(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073B060 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073B062 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073B067 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073B06D push eax
    W32(c.fs_base, c.esp);  // 0073B06E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073B075 push ecx
    Push(c, 0x20u);  // 0073B076 push 0x20
    CallAt(c, R32(0x922928u), 0x0073B07E);  // 0073B078 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073B07E add esp, 0x04
    W32(c.esp, c.eax);  // 0073B081 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073B086 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073B08E jz 0x0073B0BC
        c.ecx = R32(c.esp + 0x3Cu);  // 0073B090 mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x38u);  // 0073B094 mov edx, [esp+0x38]
        Push(c, c.ecx);  // 0073B098 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0073B099 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 0073B09D push edx
        c.edx = R32(c.esp + 0x38u);  // 0073B09E mov edx, [esp+0x38]
        Push(c, c.ecx);  // 0073B0A2 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0073B0A3 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 0073B0A7 push edx
        Push(c, c.ecx);  // 0073B0A8 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0073B0A9 mov ecx, [esp+0x38]
        c.edx = c.esp + 0x3Cu;  // 0073B0AD lea edx, [esp+0x3C]
        Push(c, c.edx);  // 0073B0B1 push edx
        Push(c, c.ecx);  // 0073B0B2 push ecx
        c.ecx = c.eax;  // 0073B0B3 mov ecx, eax
        CallAt(c, 0x0073A610, 0x0073B0BA);  // 0073B0B5 call 0x0073A610
        goto loc_0073B0BE;  // 0073B0BA jmp 0x0073B0BE
    }
    c.eax = 0u;  // 0073B0BC xor eax, eax
loc_0073B0BE:
    c.edx = R32(c.esp + 0x14u);  // 0073B0BE mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0073B0C2 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0073B0C6 push edx
    c.edx = R32(c.esp + 0x20u);  // 0073B0C7 mov edx, [esp+0x20]
    Push(c, c.eax);  // 0073B0CB push eax
    c.eax = R32(c.esp + 0x30u);  // 0073B0CC mov eax, [esp+0x30]
    Push(c, c.eax);  // 0073B0D0 push eax
    c.eax = R32(c.esp + 0x24u);  // 0073B0D1 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0073B0D5 push ecx
    Push(c, c.edx);  // 0073B0D6 push edx
    Push(c, c.eax);  // 0073B0D7 push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073B0D8 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073B0E6);  // 0073B0E0 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073B0E6 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073B0EA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073B0F1 add esp, 0x28
    return Ret(c);  // 0073B0F4 ret
}

// Scr_StartThread_ent_ent_f_f_MONS1 (0073B100): (ent, body, arguments...) a thread functor (vtable 0x81A408) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_ent_f_f_PROLOGUE, 0x0045A850, of PROLOGUE)
void Scr_StartThread_ent_ent_f_f_MONS1(X86Context& c) {
    Push(c, 0x18u);  // 0073B100 push 0x18
    CallAt(c, R32(0x922928u), 0x0073B108);  // 0073B102 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073B108 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0073B10C add esp, 0x04
    if (c.eax != 0) {  // 0073B111 jz 0x0073B140
        c.edx = R32(c.esp + 0x14u);  // 0073B113 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0073B117 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0073B11A mov edx, [esp+0x1C]
        W32(c.eax, 0x81A408u);  // 0073B11E mov dword ptr [eax], 0x81A408
        W32(c.eax + 0x8u, c.ecx);  // 0073B124 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0073B127 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0073B129 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0073B12C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0073B130 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0073B132 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0073B135 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0073B139 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0073B13B mov [eax+0x14], edx
        goto loc_0073B142;  // 0073B13E jmp 0x0073B142
    }
    c.eax = 0u;  // 0073B140 xor eax, eax
loc_0073B142:
    c.edx = R32(c.esp + 0x4u);  // 0073B142 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0073B146 push edx
    c.edx = R32(c.esp + 0xCu);  // 0073B147 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0073B14B push eax
    c.eax = R32(c.esp + 0x18u);  // 0073B14C mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0073B150 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0073B151 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0073B155 push eax
    Push(c, c.ecx);  // 0073B156 push ecx
    Push(c, c.edx);  // 0073B157 push edx
    CallAt(c, R32(0x92216Cu), 0x0073B15E);  // 0073B158 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0073B15E add esp, 0x18
    return Ret(c);  // 0073B161 ret
}

// Scr_StartThread_ent_str_str_u_u_MONS1_73B170 (0073B170): a script functor (entity, string, string, word, word) made with memory from the script interface's 0x922928 (0x73A750; none when it gives none) and started through 0x92216C with the other arguments; in an SEH frame (the same code as Scr_StartThread_ent_str_str_u_u_ORAN, 0x004B0A50, of ORAN)
void Scr_StartThread_ent_str_str_u_u_MONS1_73B170(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073B170 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073B172 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073B177 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073B17D push eax
    W32(c.fs_base, c.esp);  // 0073B17E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073B185 push ecx
    Push(c, 0x1Cu);  // 0073B186 push 0x1C
    CallAt(c, R32(0x922928u), 0x0073B18E);  // 0073B188 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073B18E add esp, 0x04
    W32(c.esp, c.eax);  // 0073B191 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073B196 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073B19E jz 0x0073B1C7
        c.ecx = R32(c.esp + 0x38u);  // 0073B1A0 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 0073B1A4 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0073B1A8 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0073B1A9 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 0073B1AD push edx
        c.edx = R32(c.esp + 0x34u);  // 0073B1AE mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0073B1B2 push ecx
        Push(c, c.edx);  // 0073B1B3 push edx
        c.edx = R32(c.esp + 0x34u);  // 0073B1B4 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 0073B1B8 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0073B1BC push ecx
        Push(c, c.edx);  // 0073B1BD push edx
        c.ecx = c.eax;  // 0073B1BE mov ecx, eax
        CallAt(c, 0x0073A750, 0x0073B1C5);  // 0073B1C0 call 0x0073A750
        goto loc_0073B1C9;  // 0073B1C5 jmp 0x0073B1C9
    }
    c.eax = 0u;  // 0073B1C7 xor eax, eax
loc_0073B1C9:
    c.ecx = R32(c.esp + 0x14u);  // 0073B1C9 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0073B1CD mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0073B1D1 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0073B1D2 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0073B1D6 push eax
    c.eax = R32(c.esp + 0x28u);  // 0073B1D7 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0073B1DB push edx
    c.edx = R32(c.esp + 0x24u);  // 0073B1DC mov edx, [esp+0x24]
    Push(c, c.eax);  // 0073B1E0 push eax
    Push(c, c.ecx);  // 0073B1E1 push ecx
    Push(c, c.edx);  // 0073B1E2 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073B1E3 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073B1F1);  // 0073B1EB call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073B1F1 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073B1F5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073B1FC add esp, 0x28
    return Ret(c);  // 0073B1FF ret
}

// Scr_StartThread_ent_ent_ent_MONS1 (0073B200): (ent, body, arguments...) a thread functor (vtable 0x81A42C) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_ent_ent_PROLOGUE, 0x0045A620, of PROLOGUE)
void Scr_StartThread_ent_ent_ent_MONS1(X86Context& c) {
    Push(c, 0x14u);  // 0073B200 push 0x14
    CallAt(c, R32(0x922928u), 0x0073B208);  // 0073B202 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073B208 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0073B20C add esp, 0x04
    if (c.eax != 0) {  // 0073B211 jz 0x0073B237
        c.edx = R32(c.esp + 0x14u);  // 0073B213 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0073B217 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0073B21A mov edx, [esp+0x1C]
        W32(c.eax, 0x81A42Cu);  // 0073B21E mov dword ptr [eax], 0x81A42C
        W32(c.eax + 0x8u, c.ecx);  // 0073B224 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0073B227 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0073B229 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0073B22C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0073B230 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0073B232 mov [eax+0x10], edx
        goto loc_0073B239;  // 0073B235 jmp 0x0073B239
    }
    c.eax = 0u;  // 0073B237 xor eax, eax
loc_0073B239:
    c.edx = R32(c.esp + 0x4u);  // 0073B239 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0073B23D push edx
    c.edx = R32(c.esp + 0xCu);  // 0073B23E mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0073B242 push eax
    c.eax = R32(c.esp + 0x18u);  // 0073B243 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0073B247 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0073B248 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0073B24C push eax
    Push(c, c.ecx);  // 0073B24D push ecx
    Push(c, c.edx);  // 0073B24E push edx
    CallAt(c, R32(0x92216Cu), 0x0073B255);  // 0073B24F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0073B255 add esp, 0x18
    return Ret(c);  // 0073B258 ret
}

// AeThreadFunctor_MONS1_DeletingDtor (0073B260): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_MONS1_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0073B260 push esi
    c.esi = c.ecx;  // 0073B261 mov esi, ecx
    CallAt(c, 0x0073B280, 0x0073B268);  // 0073B263 call 0x0073B280
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0073B26D jz 0x0073B279
        Push(c, c.esi);  // 0073B26F push esi
        CallAt(c, R32(0x92292Cu), 0x0073B276);  // 0073B270 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0073B276 add esp, 0x04
    }
    c.eax = c.esi;  // 0073B279 mov eax, esi
    c.esi = Pop(c);  // 0073B27B pop esi
    return Ret(c, 0x4);  // 0073B27C ret 0x04
}

// AeThreadFunctor_MONS1_DeletingDtor_73B2D0 (0073B2D0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_MONS1_DeletingDtor_73B2D0(X86Context& c) {
    Push(c, c.esi);  // 0073B2D0 push esi
    c.esi = c.ecx;  // 0073B2D1 mov esi, ecx
    CallAt(c, 0x0073B4E0, 0x0073B2D8);  // 0073B2D3 call 0x0073B4E0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0073B2DD jz 0x0073B2E9
        Push(c, c.esi);  // 0073B2DF push esi
        CallAt(c, R32(0x92292Cu), 0x0073B2E6);  // 0073B2E0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0073B2E6 add esp, 0x04
    }
    c.eax = c.esi;  // 0073B2E9 mov eax, esi
    c.esi = Pop(c);  // 0073B2EB pop esi
    return Ret(c, 0x4);  // 0073B2EC ret 0x04
}

// AeThreadFunctor_MONS1_DeletingDtor_73B2F0 (0073B2F0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_MONS1_DeletingDtor_73B2F0(X86Context& c) {
    Push(c, c.esi);  // 0073B2F0 push esi
    c.esi = c.ecx;  // 0073B2F1 mov esi, ecx
    CallAt(c, 0x0073B310, 0x0073B2F8);  // 0073B2F3 call 0x0073B310
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0073B2FD jz 0x0073B309
        Push(c, c.esi);  // 0073B2FF push esi
        CallAt(c, R32(0x92292Cu), 0x0073B306);  // 0073B300 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0073B306 add esp, 0x04
    }
    c.eax = c.esi;  // 0073B309 mov eax, esi
    c.esi = Pop(c);  // 0073B30B pop esi
    return Ret(c, 0x4);  // 0073B30C ret 0x04
}

// BroLvl_mons1_Dtor_StringC (0073B380): (ecx object) the script string at +0xC released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_StringC, 0x0045BF80, of PROLOGUE)
void BroLvl_mons1_Dtor_StringC(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073B380 push 0xFFFFFFFF
    Push(c, 0x365378u);  // 0073B382 push 0x365378
    c.eax = R32(c.fs_base);  // 0073B387 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073B38D push eax
    W32(c.fs_base, c.esp);  // 0073B38E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073B395 push ecx
    Push(c, c.esi);  // 0073B396 push esi
    c.esi = c.ecx;  // 0073B397 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073B399 mov [esp+0x04], esi
    c.ecx = c.esi + 0xCu;  // 0073B39D lea ecx, [esi+0x0C]
    W32(c.esp + 0x10u, 0x0u);  // 0073B3A0 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0073B3AD);  // 0073B3A8 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0073B3AD mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0073B3B1 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0073B3B7 pop esi
    W32(c.fs_base, c.ecx);  // 0073B3B8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073B3BF add esp, 0x10
    return Ret(c);  // 0073B3C2 ret
}

// AeThreadFunctor_MONS1_DeletingDtor_73B3D0 (0073B3D0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_MONS1_DeletingDtor_73B3D0(X86Context& c) {
    Push(c, c.esi);  // 0073B3D0 push esi
    c.esi = c.ecx;  // 0073B3D1 mov esi, ecx
    CallAt(c, 0x0073B3F0, 0x0073B3D8);  // 0073B3D3 call 0x0073B3F0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0073B3DD jz 0x0073B3E9
        Push(c, c.esi);  // 0073B3DF push esi
        CallAt(c, R32(0x92292Cu), 0x0073B3E6);  // 0073B3E0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0073B3E6 add esp, 0x04
    }
    c.eax = c.esi;  // 0073B3E9 mov eax, esi
    c.esi = Pop(c);  // 0073B3EB pop esi
    return Ret(c, 0x4);  // 0073B3EC ret 0x04
}

// AeThreadFunctor_MONS1_DeletingDtor_73B450 (0073B450): (ecx functor, flags; ret 4) its destructor (0x73B380) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_MONS1_DeletingDtor_73B450(X86Context& c) {
    Push(c, c.esi);  // 0073B450 push esi
    c.esi = c.ecx;  // 0073B451 mov esi, ecx
    CallAt(c, 0x0073B380, 0x0073B458);  // 0073B453 call 0x0073B380
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0073B45D jz 0x0073B469
        Push(c, c.esi);  // 0073B45F push esi
        CallAt(c, R32(0x92292Cu), 0x0073B466);  // 0073B460 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0073B466 add esp, 0x04
    }
    c.eax = c.esi;  // 0073B469 mov eax, esi
    c.esi = Pop(c);  // 0073B46B pop esi
    return Ret(c, 0x4);  // 0073B46C ret 0x04
}

// AeThreadFunctor_MONS1_DeletingDtor_73B470 (0073B470): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_MONS1_DeletingDtor_73B470(X86Context& c) {
    Push(c, c.esi);  // 0073B470 push esi
    c.esi = c.ecx;  // 0073B471 mov esi, ecx
    CallAt(c, 0x0073B490, 0x0073B478);  // 0073B473 call 0x0073B490
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0073B47D jz 0x0073B489
        Push(c, c.esi);  // 0073B47F push esi
        CallAt(c, R32(0x92292Cu), 0x0073B486);  // 0073B480 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0073B486 add esp, 0x04
    }
    c.eax = c.esi;  // 0073B489 mov eax, esi
    c.esi = Pop(c);  // 0073B48B pop esi
    return Ret(c, 0x4);  // 0073B48C ret 0x04
}

// AeThreadFunctor_MONS1_Dtor (0073B490): (ecx functor) its script strings at +0x10 and +0xC released (ScriptString_Release) and its vtable set to 0x7F48D4 (an SEH frame) (the same code as AeThreadFunctor_PROLOGUE_Dtor, 0x0045BF10, of PROLOGUE)
void AeThreadFunctor_MONS1_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073B490 push 0xFFFFFFFF
    Push(c, 0x365243u);  // 0073B492 push 0x365243
    c.eax = R32(c.fs_base);  // 0073B497 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073B49D push eax
    W32(c.fs_base, c.esp);  // 0073B49E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073B4A5 push ecx
    Push(c, c.esi);  // 0073B4A6 push esi
    c.esi = c.ecx;  // 0073B4A7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073B4A9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x10u;  // 0073B4AD lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0x1u);  // 0073B4B0 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0073B4BD);  // 0073B4B8 call 0x0011D640
    c.ecx = c.esi + 0xCu;  // 0073B4BD lea ecx, [esi+0x0C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0073B4C0 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0073B4CA);  // 0073B4C5 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0073B4CA mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0073B4CE mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0073B4D4 pop esi
    W32(c.fs_base, c.ecx);  // 0073B4D5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073B4DC add esp, 0x10
    return Ret(c);  // 0073B4DF ret
}

// BroLvl_mons1_Dtor_String14 (0073B4E0): (ecx object) the script string at +0x14 released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_String14, 0x0045BE00, of PROLOGUE)
void BroLvl_mons1_Dtor_String14(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073B4E0 push 0xFFFFFFFF
    Push(c, 0x365378u);  // 0073B4E2 push 0x365378
    c.eax = R32(c.fs_base);  // 0073B4E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073B4ED push eax
    W32(c.fs_base, c.esp);  // 0073B4EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073B4F5 push ecx
    Push(c, c.esi);  // 0073B4F6 push esi
    c.esi = c.ecx;  // 0073B4F7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073B4F9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x14u;  // 0073B4FD lea ecx, [esi+0x14]
    W32(c.esp + 0x10u, 0x0u);  // 0073B500 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0073B50D);  // 0073B508 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0073B50D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0073B511 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0073B517 pop esi
    W32(c.fs_base, c.ecx);  // 0073B518 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073B51F add esp, 0x10
    return Ret(c);  // 0073B522 ret
}

// BroLvl_mons1_Dtor_String10 (0073B530): (ecx object) the script string at +0x10 released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_String10, 0x0045C060, of PROLOGUE)
void BroLvl_mons1_Dtor_String10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073B530 push 0xFFFFFFFF
    Push(c, 0x365378u);  // 0073B532 push 0x365378
    c.eax = R32(c.fs_base);  // 0073B537 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073B53D push eax
    W32(c.fs_base, c.esp);  // 0073B53E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073B545 push ecx
    Push(c, c.esi);  // 0073B546 push esi
    c.esi = c.ecx;  // 0073B547 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073B549 mov [esp+0x04], esi
    c.ecx = c.esi + 0x10u;  // 0073B54D lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0x0u);  // 0073B550 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0073B55D);  // 0073B558 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0073B55D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0073B561 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0073B567 pop esi
    W32(c.fs_base, c.ecx);  // 0073B568 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073B56F add esp, 0x10
    return Ret(c);  // 0073B572 ret
}

// AeThreadFunctor_MONS1_DeletingDtor_73B580 (0073B580): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_MONS1_DeletingDtor_73B580(X86Context& c) {
    Push(c, c.esi);  // 0073B580 push esi
    c.esi = c.ecx;  // 0073B581 mov esi, ecx
    CallAt(c, 0x0073B7B0, 0x0073B588);  // 0073B583 call 0x0073B7B0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0073B58D jz 0x0073B599
        Push(c, c.esi);  // 0073B58F push esi
        CallAt(c, R32(0x92292Cu), 0x0073B596);  // 0073B590 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0073B596 add esp, 0x04
    }
    c.eax = c.esi;  // 0073B599 mov eax, esi
    c.esi = Pop(c);  // 0073B59B pop esi
    return Ret(c, 0x4);  // 0073B59C ret 0x04
}

// AeThreadFunctor_MONS1_DeletingDtor_73B5A0 (0073B5A0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_MONS1_DeletingDtor_73B5A0(X86Context& c) {
    Push(c, c.esi);  // 0073B5A0 push esi
    c.esi = c.ecx;  // 0073B5A1 mov esi, ecx
    CallAt(c, 0x0073B5C0, 0x0073B5A8);  // 0073B5A3 call 0x0073B5C0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0073B5AD jz 0x0073B5B9
        Push(c, c.esi);  // 0073B5AF push esi
        CallAt(c, R32(0x92292Cu), 0x0073B5B6);  // 0073B5B0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0073B5B6 add esp, 0x04
    }
    c.eax = c.esi;  // 0073B5B9 mov eax, esi
    c.esi = Pop(c);  // 0073B5BB pop esi
    return Ret(c, 0x4);  // 0073B5BC ret 0x04
}

// AeThreadFunctor_MONS1_DeletingDtor_73B640 (0073B640): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_MONS1_DeletingDtor_73B640(X86Context& c) {
    Push(c, c.esi);  // 0073B640 push esi
    c.esi = c.ecx;  // 0073B641 mov esi, ecx
    CallAt(c, 0x0073B660, 0x0073B648);  // 0073B643 call 0x0073B660
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0073B64D jz 0x0073B659
        Push(c, c.esi);  // 0073B64F push esi
        CallAt(c, R32(0x92292Cu), 0x0073B656);  // 0073B650 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0073B656 add esp, 0x04
    }
    c.eax = c.esi;  // 0073B659 mov eax, esi
    c.esi = Pop(c);  // 0073B65B pop esi
    return Ret(c, 0x4);  // 0073B65C ret 0x04
}

// AeThreadFunctor_MONS1_DeletingDtor_73B6B0 (0073B6B0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_MONS1_DeletingDtor_73B6B0(X86Context& c) {
    Push(c, c.esi);  // 0073B6B0 push esi
    c.esi = c.ecx;  // 0073B6B1 mov esi, ecx
    CallAt(c, 0x0073B6D0, 0x0073B6B8);  // 0073B6B3 call 0x0073B6D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0073B6BD jz 0x0073B6C9
        Push(c, c.esi);  // 0073B6BF push esi
        CallAt(c, R32(0x92292Cu), 0x0073B6C6);  // 0073B6C0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0073B6C6 add esp, 0x04
    }
    c.eax = c.esi;  // 0073B6C9 mov eax, esi
    c.esi = Pop(c);  // 0073B6CB pop esi
    return Ret(c, 0x4);  // 0073B6CC ret 0x04
}

// AeThreadFunctor_MONS1_DeletingDtor_73B720 (0073B720): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_MONS1_DeletingDtor_73B720(X86Context& c) {
    Push(c, c.esi);  // 0073B720 push esi
    c.esi = c.ecx;  // 0073B721 mov esi, ecx
    CallAt(c, 0x0073B740, 0x0073B728);  // 0073B723 call 0x0073B740
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0073B72D jz 0x0073B739
        Push(c, c.esi);  // 0073B72F push esi
        CallAt(c, R32(0x92292Cu), 0x0073B736);  // 0073B730 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0073B736 add esp, 0x04
    }
    c.eax = c.esi;  // 0073B739 mov eax, esi
    c.esi = Pop(c);  // 0073B73B pop esi
    return Ret(c, 0x4);  // 0073B73C ret 0x04
}

// AeThreadFunctor_MONS1_DeletingDtor_73B790 (0073B790): (ecx functor, flags; ret 4) its destructor (0x73B530) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_MONS1_DeletingDtor_73B790(X86Context& c) {
    Push(c, c.esi);  // 0073B790 push esi
    c.esi = c.ecx;  // 0073B791 mov esi, ecx
    CallAt(c, 0x0073B530, 0x0073B798);  // 0073B793 call 0x0073B530
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0073B79D jz 0x0073B7A9
        Push(c, c.esi);  // 0073B79F push esi
        CallAt(c, R32(0x92292Cu), 0x0073B7A6);  // 0073B7A0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0073B7A6 add esp, 0x04
    }
    c.eax = c.esi;  // 0073B7A9 mov eax, esi
    c.esi = Pop(c);  // 0073B7AB pop esi
    return Ret(c, 0x4);  // 0073B7AC ret 0x04
}

// BroLvl_mons1_SetVtable7F48D4 (0073B7B0): (ecx object) its vtable set to 0x7F48D4 (the same code as BroLvl_prologue_SetVtable7F48C4, 0x00458FC0, of PROLOGUE)
void BroLvl_mons1_SetVtable7F48D4(X86Context& c) {
    W32(c.ecx, 0x7F48D4u);  // 0073B7B0 mov dword ptr [ecx], 0x7F48D4
    return Ret(c);  // 0073B7B6 ret
}

// AeThreadFunctor5_ent_arrvehiclenode_f_f_hash_MONS1_Ctor (0073B960): (ecx functor; the thread's arguments; ret 0x18) a script thread functor made: vtable 0x81B0E8, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor (the same code as AeThreadFunctor5_ent_arrvehiclenode_f_f_hash_PROLOGUE_Ctor, 0x0045D2C0, of PROLOGUE)
void AeThreadFunctor5_ent_arrvehiclenode_f_f_hash_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073B960 push 0xFFFFFFFF
    Push(c, 0x365378u);  // 0073B962 push 0x365378
    c.eax = R32(c.fs_base);  // 0073B967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073B96D push eax
    W32(c.fs_base, c.esp);  // 0073B96E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073B975 push ecx
    Push(c, c.esi);  // 0073B976 push esi
    c.esi = c.ecx;  // 0073B977 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073B979 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0073B97D mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0073B981 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 0073B985 mov [esi+0x04], ecx
    W32(c.esi, 0x81B0E8u);  // 0073B988 mov dword ptr [esi], 0x81B0E8
    c.ecx = R32(c.edx);  // 0073B98E mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0073B990 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 0073B994 mov [esi+0x08], ecx
    c.eax = 0u;  // 0073B997 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 0073B999 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 0073B99C push edx
    W32(c.esp + 0x14u, c.eax);  // 0073B99D mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 0073B9A1 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0073B9A3 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0073B9A6 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0073B9AE);  // 0073B9A9 call 0x0045C270
    c.eax = R32(c.esp + 0x24u);  // 0073B9AE mov eax, [esp+0x24]
    c.ecx = R32(c.eax);  // 0073B9B2 mov ecx, [eax]
    c.edx = R32(c.esp + 0x28u);  // 0073B9B4 mov edx, [esp+0x28]
    W32(c.esi + 0x18u, c.ecx);  // 0073B9B8 mov [esi+0x18], ecx
    c.eax = R32(c.edx);  // 0073B9BB mov eax, [edx]
    c.ecx = R32(c.esp + 0x2Cu);  // 0073B9BD mov ecx, [esp+0x2C]
    W32(c.esi + 0x1Cu, c.eax);  // 0073B9C1 mov [esi+0x1C], eax
    c.edx = R32(c.ecx);  // 0073B9C4 mov edx, [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 0073B9C6 mov ecx, [esp+0x08]
    W32(c.esi + 0x20u, c.edx);  // 0073B9CA mov [esi+0x20], edx
    c.eax = c.esi;  // 0073B9CD mov eax, esi
    c.esi = Pop(c);  // 0073B9CF pop esi
    W32(c.fs_base, c.ecx);  // 0073B9D0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073B9D7 add esp, 0x10
    return Ret(c, 0x18);  // 0073B9DA ret 0x18
}

// AeThreadFunctor4_ent_arrent_hash_hash_MONS1_Ctor (0073B9E0): (ecx functor; the thread's arguments; ret 0x14) a script thread functor made: vtable 0x81B0F4, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor (the same code as AeThreadFunctor4_ent_arrent_hash_hash_PROLOGUE_Ctor, 0x0045D1C0, of PROLOGUE)
void AeThreadFunctor4_ent_arrent_hash_hash_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073B9E0 push 0xFFFFFFFF
    Push(c, 0x365378u);  // 0073B9E2 push 0x365378
    c.eax = R32(c.fs_base);  // 0073B9E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073B9ED push eax
    W32(c.fs_base, c.esp);  // 0073B9EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073B9F5 push ecx
    Push(c, c.esi);  // 0073B9F6 push esi
    c.esi = c.ecx;  // 0073B9F7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073B9F9 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0073B9FD mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0073BA01 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 0073BA05 mov [esi+0x04], ecx
    W32(c.esi, 0x81B0F4u);  // 0073BA08 mov dword ptr [esi], 0x81B0F4
    c.ecx = R32(c.edx);  // 0073BA0E mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0073BA10 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 0073BA14 mov [esi+0x08], ecx
    c.eax = 0u;  // 0073BA17 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 0073BA19 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 0073BA1C push edx
    W32(c.esp + 0x14u, c.eax);  // 0073BA1D mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 0073BA21 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0073BA23 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0073BA26 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0073BA2E);  // 0073BA29 call 0x0045C270
    c.eax = R32(c.esp + 0x24u);  // 0073BA2E mov eax, [esp+0x24]
    c.ecx = R32(c.eax);  // 0073BA32 mov ecx, [eax]
    c.edx = R32(c.esp + 0x28u);  // 0073BA34 mov edx, [esp+0x28]
    W32(c.esi + 0x18u, c.ecx);  // 0073BA38 mov [esi+0x18], ecx
    c.eax = R32(c.edx);  // 0073BA3B mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 0073BA3D mov ecx, [esp+0x08]
    W32(c.esi + 0x1Cu, c.eax);  // 0073BA41 mov [esi+0x1C], eax
    c.eax = c.esi;  // 0073BA44 mov eax, esi
    c.esi = Pop(c);  // 0073BA46 pop esi
    W32(c.fs_base, c.ecx);  // 0073BA47 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073BA4E add esp, 0x10
    return Ret(c, 0x14);  // 0073BA51 ret 0x14
}

// AeThreadFunctor3_ent_arrent_i_MONS1_Ctor (0073BBD0): (ecx functor; the thread's arguments; ret 0x10) a script thread functor made: vtable 0x81B124, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor (the same code as AeThreadFunctor3_ent_arrent_i_PROLOGUE_Ctor, 0x0045D340, of PROLOGUE)
void AeThreadFunctor3_ent_arrent_i_MONS1_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073BBD0 push 0xFFFFFFFF
    Push(c, 0x365378u);  // 0073BBD2 push 0x365378
    c.eax = R32(c.fs_base);  // 0073BBD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073BBDD push eax
    W32(c.fs_base, c.esp);  // 0073BBDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073BBE5 push ecx
    Push(c, c.esi);  // 0073BBE6 push esi
    c.esi = c.ecx;  // 0073BBE7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073BBE9 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0073BBED mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0073BBF1 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 0073BBF5 mov [esi+0x04], ecx
    W32(c.esi, 0x81B124u);  // 0073BBF8 mov dword ptr [esi], 0x81B124
    c.ecx = R32(c.edx);  // 0073BBFE mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0073BC00 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 0073BC04 mov [esi+0x08], ecx
    c.eax = 0u;  // 0073BC07 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 0073BC09 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 0073BC0C push edx
    W32(c.esp + 0x14u, c.eax);  // 0073BC0D mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 0073BC11 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0073BC13 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0073BC16 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0073BC1E);  // 0073BC19 call 0x0045C270
    c.eax = R32(c.esp + 0x24u);  // 0073BC1E mov eax, [esp+0x24]
    c.ecx = R32(c.eax);  // 0073BC22 mov ecx, [eax]
    W32(c.esi + 0x18u, c.ecx);  // 0073BC24 mov [esi+0x18], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0073BC27 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0073BC2B mov eax, esi
    c.esi = Pop(c);  // 0073BC2D pop esi
    W32(c.fs_base, c.ecx);  // 0073BC2E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073BC35 add esp, 0x10
    return Ret(c, 0x10);  // 0073BC38 ret 0x10
}

// AeThreadFunctor_MONS1_Dtor_6 (0073BC40): (ecx functor) its block at +0xC freed (Scr_Free) and its vtable set to 0x7F48D4 (an SEH frame) (the same code as AeThreadFunctor_PROLOGUE_Dtor_6, 0x0045E3E0, of PROLOGUE)
void AeThreadFunctor_MONS1_Dtor_6(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073BC40 push 0xFFFFFFFF
    Push(c, 0x365378u);  // 0073BC42 push 0x365378
    c.eax = R32(c.fs_base);  // 0073BC47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073BC4D push eax
    W32(c.fs_base, c.esp);  // 0073BC4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073BC55 push ecx
    Push(c, c.esi);  // 0073BC56 push esi
    c.esi = c.ecx;  // 0073BC57 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0073BC59 mov [esp+0x04], esi
    c.eax = R32(c.esi + 0xCu);  // 0073BC5D mov eax, [esi+0x0C]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 0073BC62 mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0073BC6A jz 0x0073BC75
        Push(c, c.eax);  // 0073BC6C push eax
        CallAt(c, 0x002F5E10, 0x0073BC72);  // 0073BC6D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0073BC72 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 0073BC75 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0073BC79 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0073BC7F pop esi
    W32(c.fs_base, c.ecx);  // 0073BC80 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073BC87 add esp, 0x10
    return Ret(c);  // 0073BC8A ret
}

// AeThreadFunctor_MONS1_DeletingDtor_73BC90 (0073BC90): (ecx functor, flags; ret 4) its destructor (0x73BC40) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_MONS1_DeletingDtor_73BC90(X86Context& c) {
    Push(c, c.esi);  // 0073BC90 push esi
    c.esi = c.ecx;  // 0073BC91 mov esi, ecx
    CallAt(c, 0x0073BC40, 0x0073BC98);  // 0073BC93 call 0x0073BC40
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0073BC9D jz 0x0073BCA9
        Push(c, c.esi);  // 0073BC9F push esi
        CallAt(c, R32(0x92292Cu), 0x0073BCA6);  // 0073BCA0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0073BCA6 add esp, 0x04
    }
    c.eax = c.esi;  // 0073BCA9 mov eax, esi
    c.esi = Pop(c);  // 0073BCAB pop esi
    return Ret(c, 0x4);  // 0073BCAC ret 0x04
}

// AeThreadFunctor5_ent_arrvehiclenode_f_f_hash_Invoke_MONS1 (0073BCB0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor5_ent_arrvehiclenode_f_f_hash_Invoke, 0x0045DD30, of PROLOGUE)
void AeThreadFunctor5_ent_arrvehiclenode_f_f_hash_Invoke_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 0073BCB0 push ecx
    Push(c, c.esi);  // 0073BCB1 push esi
    c.esi = c.ecx;  // 0073BCB2 mov esi, ecx
    c.eax = R32(c.esi + 0x20u);  // 0073BCB4 mov eax, [esi+0x20]
    c.ecx = R32(c.esi + 0x1Cu);  // 0073BCB7 mov ecx, [esi+0x1C]
    c.edx = R32(c.esi + 0x18u);  // 0073BCBA mov edx, [esi+0x18]
    Push(c, c.eax);  // 0073BCBD push eax
    Push(c, c.ecx);  // 0073BCBE push ecx
    Push(c, c.edx);  // 0073BCBF push edx
    c.esp = c.esp - 0xCu;  // 0073BCC0 sub esp, 0x0C
    c.ecx = c.esp;  // 0073BCC3 mov ecx, esp
    c.eax = 0u;  // 0073BCC5 xor eax, eax
    W32(c.ecx, c.eax);  // 0073BCC7 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0073BCC9 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0073BCCC mov [ecx+0x08], eax
    c.eax = c.esi + 0xCu;  // 0073BCCF lea eax, [esi+0x0C]
    W32(c.esp + 0x1Cu, c.esp);  // 0073BCD2 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0073BCD6 push eax
    CallAt(c, 0x0045C270, 0x0073BCDC);  // 0073BCD7 call 0x0045C270
    Push(c, c.ecx);  // 0073BCDC push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0073BCDD mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0073BCE0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0073BCE2 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0073BCE6 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0073BCEB);  // 0073BCE8 call [esi+0x04]
    c.esp = c.esp + 0x1Cu;  // 0073BCEB add esp, 0x1C
    c.esi = Pop(c);  // 0073BCEE pop esi
    c.ecx = Pop(c);  // 0073BCEF pop ecx
    return Ret(c);  // 0073BCF0 ret
}

// AeThreadFunctor3_ent_arrent_i_Invoke_MONS1 (0073BE20): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor3_ent_arrent_i_Invoke, 0x0045DD80, of PROLOGUE)
void AeThreadFunctor3_ent_arrent_i_Invoke_MONS1(X86Context& c) {
    Push(c, c.ecx);  // 0073BE20 push ecx
    Push(c, c.esi);  // 0073BE21 push esi
    c.esi = c.ecx;  // 0073BE22 mov esi, ecx
    c.eax = R32(c.esi + 0x18u);  // 0073BE24 mov eax, [esi+0x18]
    Push(c, c.eax);  // 0073BE27 push eax
    c.esp = c.esp - 0xCu;  // 0073BE28 sub esp, 0x0C
    c.ecx = c.esp;  // 0073BE2B mov ecx, esp
    c.eax = 0u;  // 0073BE2D xor eax, eax
    c.edx = c.esi + 0xCu;  // 0073BE2F lea edx, [esi+0x0C]
    W32(c.esp + 0x14u, c.esp);  // 0073BE32 mov [esp+0x14], esp
    Push(c, c.edx);  // 0073BE36 push edx
    W32(c.ecx, c.eax);  // 0073BE37 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0073BE39 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0073BE3C mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0073BE44);  // 0073BE3F call 0x0045C270
    Push(c, c.ecx);  // 0073BE44 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0073BE45 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0073BE48 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0073BE4A mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0073BE4E mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0073BE53);  // 0073BE50 call [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0073BE53 add esp, 0x14
    c.esi = Pop(c);  // 0073BE56 pop esi
    c.ecx = Pop(c);  // 0073BE57 pop ecx
    return Ret(c);  // 0073BE58 ret
}

// Scr_StartThread_ent_vec_f_str_f_MONS1 (0073BE60): (ent, body, arguments...) a thread functor (vtable 0x81B0E8, built by 0x73B960) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_vec_f_str_f_PROLOGUE, 0x0045B100, of PROLOGUE)
void Scr_StartThread_ent_vec_f_str_f_MONS1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073BE60 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073BE62 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073BE67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073BE6D push eax
    W32(c.fs_base, c.esp);  // 0073BE6E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073BE75 push ecx
    Push(c, 0x24u);  // 0073BE76 push 0x24
    CallAt(c, R32(0x922928u), 0x0073BE7E);  // 0073BE78 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073BE7E add esp, 0x04
    W32(c.esp, c.eax);  // 0073BE81 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073BE86 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073BE8E jz 0x0073BEB7
        c.ecx = R32(c.esp + 0x38u);  // 0073BE90 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 0073BE94 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0073BE98 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0073BE99 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 0073BE9D push edx
        c.edx = R32(c.esp + 0x34u);  // 0073BE9E mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0073BEA2 push ecx
        Push(c, c.edx);  // 0073BEA3 push edx
        c.edx = R32(c.esp + 0x34u);  // 0073BEA4 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 0073BEA8 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0073BEAC push ecx
        Push(c, c.edx);  // 0073BEAD push edx
        c.ecx = c.eax;  // 0073BEAE mov ecx, eax
        CallAt(c, 0x0073B960, 0x0073BEB5);  // 0073BEB0 call 0x0073B960
        goto loc_0073BEB9;  // 0073BEB5 jmp 0x0073BEB9
    }
    c.eax = 0u;  // 0073BEB7 xor eax, eax
loc_0073BEB9:
    c.ecx = R32(c.esp + 0x14u);  // 0073BEB9 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0073BEBD mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0073BEC1 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0073BEC2 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0073BEC6 push eax
    c.eax = R32(c.esp + 0x28u);  // 0073BEC7 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0073BECB push edx
    c.edx = R32(c.esp + 0x24u);  // 0073BECC mov edx, [esp+0x24]
    Push(c, c.eax);  // 0073BED0 push eax
    Push(c, c.ecx);  // 0073BED1 push ecx
    Push(c, c.edx);  // 0073BED2 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073BED3 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073BEE1);  // 0073BEDB call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073BEE1 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073BEE5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073BEEC add esp, 0x28
    return Ret(c);  // 0073BEEF ret
}

// Scr_StartThread_ent_vec_f_str_MONS1 (0073BEF0): (ent, body, arguments...) a thread functor (vtable 0x81B0F4, built by 0x73B9E0) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_vec_f_str_PROLOGUE, 0x0045B220, of PROLOGUE)
void Scr_StartThread_ent_vec_f_str_MONS1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073BEF0 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073BEF2 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073BEF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073BEFD push eax
    W32(c.fs_base, c.esp);  // 0073BEFE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073BF05 push ecx
    Push(c, 0x20u);  // 0073BF06 push 0x20
    CallAt(c, R32(0x922928u), 0x0073BF0E);  // 0073BF08 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073BF0E add esp, 0x04
    W32(c.esp, c.eax);  // 0073BF11 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073BF16 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073BF1E jz 0x0073BF42
        c.ecx = R32(c.esp + 0x34u);  // 0073BF20 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0073BF24 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0073BF28 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0073BF29 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0073BF2D push edx
        Push(c, c.ecx);  // 0073BF2E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0073BF2F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0073BF33 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0073BF37 push edx
        Push(c, c.ecx);  // 0073BF38 push ecx
        c.ecx = c.eax;  // 0073BF39 mov ecx, eax
        CallAt(c, 0x0073B9E0, 0x0073BF40);  // 0073BF3B call 0x0073B9E0
        goto loc_0073BF44;  // 0073BF40 jmp 0x0073BF44
    }
    c.eax = 0u;  // 0073BF42 xor eax, eax
loc_0073BF44:
    c.edx = R32(c.esp + 0x14u);  // 0073BF44 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0073BF48 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0073BF4C push edx
    c.edx = R32(c.esp + 0x20u);  // 0073BF4D mov edx, [esp+0x20]
    Push(c, c.eax);  // 0073BF51 push eax
    c.eax = R32(c.esp + 0x30u);  // 0073BF52 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0073BF56 push eax
    c.eax = R32(c.esp + 0x24u);  // 0073BF57 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0073BF5B push ecx
    Push(c, c.edx);  // 0073BF5C push edx
    Push(c, c.eax);  // 0073BF5D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073BF5E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073BF6C);  // 0073BF66 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073BF6C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073BF70 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073BF77 add esp, 0x28
    return Ret(c);  // 0073BF7A ret
}

// Scr_StartThread_ent_vec_str_MONS1 (0073BF80): (ent, body, arguments...) a thread functor (vtable 0x81B100, built by 0x73BA60) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_vec_str_PROLOGUE, 0x0045B780, of PROLOGUE)
void Scr_StartThread_ent_vec_str_MONS1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073BF80 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073BF82 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073BF87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073BF8D push eax
    W32(c.fs_base, c.esp);  // 0073BF8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073BF95 push ecx
    Push(c, 0x1Cu);  // 0073BF96 push 0x1C
    CallAt(c, R32(0x922928u), 0x0073BF9E);  // 0073BF98 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073BF9E add esp, 0x04
    W32(c.esp, c.eax);  // 0073BFA1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073BFA6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073BFAE jz 0x0073BFCD
        c.ecx = R32(c.esp + 0x30u);  // 0073BFB0 mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 0073BFB4 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0073BFB8 push ecx
        Push(c, c.edx);  // 0073BFB9 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0073BFBA mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 0073BFBE lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0073BFC2 push ecx
        Push(c, c.edx);  // 0073BFC3 push edx
        c.ecx = c.eax;  // 0073BFC4 mov ecx, eax
        CallAt(c, 0x0073BA60, 0x0073BFCB);  // 0073BFC6 call 0x0073BA60
        goto loc_0073BFCF;  // 0073BFCB jmp 0x0073BFCF
    }
    c.eax = 0u;  // 0073BFCD xor eax, eax
loc_0073BFCF:
    c.ecx = R32(c.esp + 0x14u);  // 0073BFCF mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0073BFD3 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0073BFD7 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0073BFD8 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0073BFDC push eax
    c.eax = R32(c.esp + 0x28u);  // 0073BFDD mov eax, [esp+0x28]
    Push(c, c.edx);  // 0073BFE1 push edx
    c.edx = R32(c.esp + 0x24u);  // 0073BFE2 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0073BFE6 push eax
    Push(c, c.ecx);  // 0073BFE7 push ecx
    Push(c, c.edx);  // 0073BFE8 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073BFE9 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073BFF7);  // 0073BFF1 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073BFF7 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073BFFB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073C002 add esp, 0x28
    return Ret(c);  // 0073C005 ret
}

// Scr_StartThread_ent_vec_f_str_f_MONS1_73C010 (0073C010): (ent, body, arguments...) a thread functor (vtable 0x81B10C, built by 0x73BAD0) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_vec_f_str_f_PROLOGUE, 0x0045B100, of PROLOGUE)
void Scr_StartThread_ent_vec_f_str_f_MONS1_73C010(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073C010 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073C012 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073C017 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073C01D push eax
    W32(c.fs_base, c.esp);  // 0073C01E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073C025 push ecx
    Push(c, 0x24u);  // 0073C026 push 0x24
    CallAt(c, R32(0x922928u), 0x0073C02E);  // 0073C028 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073C02E add esp, 0x04
    W32(c.esp, c.eax);  // 0073C031 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073C036 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073C03E jz 0x0073C067
        c.ecx = R32(c.esp + 0x38u);  // 0073C040 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 0073C044 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0073C048 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0073C049 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 0073C04D push edx
        c.edx = R32(c.esp + 0x34u);  // 0073C04E mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0073C052 push ecx
        Push(c, c.edx);  // 0073C053 push edx
        c.edx = R32(c.esp + 0x34u);  // 0073C054 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 0073C058 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0073C05C push ecx
        Push(c, c.edx);  // 0073C05D push edx
        c.ecx = c.eax;  // 0073C05E mov ecx, eax
        CallAt(c, 0x0073BAD0, 0x0073C065);  // 0073C060 call 0x0073BAD0
        goto loc_0073C069;  // 0073C065 jmp 0x0073C069
    }
    c.eax = 0u;  // 0073C067 xor eax, eax
loc_0073C069:
    c.ecx = R32(c.esp + 0x14u);  // 0073C069 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0073C06D mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0073C071 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0073C072 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0073C076 push eax
    c.eax = R32(c.esp + 0x28u);  // 0073C077 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0073C07B push edx
    c.edx = R32(c.esp + 0x24u);  // 0073C07C mov edx, [esp+0x24]
    Push(c, c.eax);  // 0073C080 push eax
    Push(c, c.ecx);  // 0073C081 push ecx
    Push(c, c.edx);  // 0073C082 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073C083 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073C091);  // 0073C08B call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073C091 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073C095 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073C09C add esp, 0x28
    return Ret(c);  // 0073C09F ret
}

// Scr_StartThread_ent_vec_f_str_MONS1_73C0A0 (0073C0A0): (ent, body, arguments...) a thread functor (vtable 0x81B118, built by 0x73BB50) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_vec_f_str_PROLOGUE, 0x0045B220, of PROLOGUE)
void Scr_StartThread_ent_vec_f_str_MONS1_73C0A0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073C0A0 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073C0A2 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073C0A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073C0AD push eax
    W32(c.fs_base, c.esp);  // 0073C0AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073C0B5 push ecx
    Push(c, 0x20u);  // 0073C0B6 push 0x20
    CallAt(c, R32(0x922928u), 0x0073C0BE);  // 0073C0B8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073C0BE add esp, 0x04
    W32(c.esp, c.eax);  // 0073C0C1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073C0C6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073C0CE jz 0x0073C0F2
        c.ecx = R32(c.esp + 0x34u);  // 0073C0D0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0073C0D4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0073C0D8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0073C0D9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0073C0DD push edx
        Push(c, c.ecx);  // 0073C0DE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0073C0DF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0073C0E3 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0073C0E7 push edx
        Push(c, c.ecx);  // 0073C0E8 push ecx
        c.ecx = c.eax;  // 0073C0E9 mov ecx, eax
        CallAt(c, 0x0073BB50, 0x0073C0F0);  // 0073C0EB call 0x0073BB50
        goto loc_0073C0F4;  // 0073C0F0 jmp 0x0073C0F4
    }
    c.eax = 0u;  // 0073C0F2 xor eax, eax
loc_0073C0F4:
    c.edx = R32(c.esp + 0x14u);  // 0073C0F4 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0073C0F8 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0073C0FC push edx
    c.edx = R32(c.esp + 0x20u);  // 0073C0FD mov edx, [esp+0x20]
    Push(c, c.eax);  // 0073C101 push eax
    c.eax = R32(c.esp + 0x30u);  // 0073C102 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0073C106 push eax
    c.eax = R32(c.esp + 0x24u);  // 0073C107 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0073C10B push ecx
    Push(c, c.edx);  // 0073C10C push edx
    Push(c, c.eax);  // 0073C10D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073C10E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073C11C);  // 0073C116 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073C11C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073C120 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073C127 add esp, 0x28
    return Ret(c);  // 0073C12A ret
}

// Scr_StartThread_ent_vec_str_MONS1_73C130 (0073C130): (ent, body, arguments...) a thread functor (vtable 0x81B124, built by 0x73BBD0) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_vec_str_PROLOGUE, 0x0045B780, of PROLOGUE)
void Scr_StartThread_ent_vec_str_MONS1_73C130(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073C130 push 0xFFFFFFFF
    Push(c, 0x36531Bu);  // 0073C132 push 0x36531B
    c.eax = R32(c.fs_base);  // 0073C137 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073C13D push eax
    W32(c.fs_base, c.esp);  // 0073C13E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073C145 push ecx
    Push(c, 0x1Cu);  // 0073C146 push 0x1C
    CallAt(c, R32(0x922928u), 0x0073C14E);  // 0073C148 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073C14E add esp, 0x04
    W32(c.esp, c.eax);  // 0073C151 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0073C156 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0073C15E jz 0x0073C17D
        c.ecx = R32(c.esp + 0x30u);  // 0073C160 mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 0073C164 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0073C168 push ecx
        Push(c, c.edx);  // 0073C169 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0073C16A mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 0073C16E lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0073C172 push ecx
        Push(c, c.edx);  // 0073C173 push edx
        c.ecx = c.eax;  // 0073C174 mov ecx, eax
        CallAt(c, 0x0073BBD0, 0x0073C17B);  // 0073C176 call 0x0073BBD0
        goto loc_0073C17F;  // 0073C17B jmp 0x0073C17F
    }
    c.eax = 0u;  // 0073C17D xor eax, eax
loc_0073C17F:
    c.ecx = R32(c.esp + 0x14u);  // 0073C17F mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0073C183 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0073C187 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0073C188 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0073C18C push eax
    c.eax = R32(c.esp + 0x28u);  // 0073C18D mov eax, [esp+0x28]
    Push(c, c.edx);  // 0073C191 push edx
    c.edx = R32(c.esp + 0x24u);  // 0073C192 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0073C196 push eax
    Push(c, c.ecx);  // 0073C197 push ecx
    Push(c, c.edx);  // 0073C198 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0073C199 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0073C1A7);  // 0073C1A1 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0073C1A7 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0073C1AB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0073C1B2 add esp, 0x28
    return Ret(c);  // 0073C1B5 ret
}

// StaticHashMap_922000_CreateOrDestroy_MONS1 (0073C1C0): (byte destroy) with destroy 0 and no map at [0x00922000] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921FEC] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00922000] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922000_CreateOrDestroy_MONS1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0073C1C0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0073C1C6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0073C1CA push 0xFFFFFFFF
    Push(c, 0x36539Bu);  // 0073C1CC push 0x36539B
    Push(c, c.eax);  // 0073C1D1 push eax
    c.eax = R32(0x922000u);  // 0073C1D2 mov eax, [0x00922000]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0073C1D9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0073C1E0 push esi
    if (ua == 0) {  // 0073C1E1 jnz 0x0073C22E
        if ((c.ecx & 0xFF) != 0) goto loc_0073C258;  // 0073C1E5 jnz 0x0073C258
        Push(c, 0x4u);  // 0073C1E7 push 0x04
        Push(c, 0x28u);  // 0073C1E9 push 0x28
        CallAt(c, 0x002FB3D0, 0x0073C1F0);  // 0073C1EB call 0x002FB3D0
        c.esi = c.eax;  // 0073C1F0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0073C1F2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0073C1F5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0073C1FB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0073C203 jz 0x0073C221
            c.eax = c.esp + 0x14u;  // 0073C205 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0073C209 push eax
            c.ecx = c.esp + 0x18u;  // 0073C20A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0073C20E push ecx
            c.ecx = c.esi;  // 0073C20F mov ecx, esi
            CallAt(c, 0x00461FE0, 0x0073C216);  // 0073C211 call 0x00461FE0
            c.ecx = R32(0x921FECu);  // 0073C216 mov ecx, [0x00921FEC]
            c.eax = c.esi;  // 0073C21C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0073C21E inc ecx
            goto loc_0073C24D;  // 0073C21F jmp 0x0073C24D
        }
        c.ecx = R32(0x921FECu);  // 0073C221 mov ecx, [0x00921FEC]
        c.esi = 0u;  // 0073C227 xor esi, esi
        c.eax = c.esi;  // 0073C229 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0073C22B inc ecx
        goto loc_0073C24D;  // 0073C22C jmp 0x0073C24D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0073C258;  // 0073C230 jz 0x0073C258
    c.ecx = c.eax;  // 0073C232 mov ecx, eax
    c.esi = c.eax;  // 0073C234 mov esi, eax
    CallAt(c, 0x00461DB0, 0x0073C23B);  // 0073C236 call 0x00461DB0
    Push(c, c.esi);  // 0073C23B push esi
    CallAt(c, 0x002F5E10, 0x0073C241);  // 0073C23C call 0x002F5E10
    c.ecx = R32(0x921FECu);  // 0073C241 mov ecx, [0x00921FEC]
    c.esp = c.esp + 0x4u;  // 0073C247 add esp, 0x04
    c.eax = 0u;  // 0073C24A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0073C24C dec ecx
loc_0073C24D:
    W32(0x922000u, c.eax);  // 0073C24D mov [0x00922000], eax
    W32(0x921FECu, c.ecx);  // 0073C252 mov [0x00921FEC], ecx
loc_0073C258:
    c.ecx = R32(c.esp + 0x4u);  // 0073C258 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0073C25C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073C263 pop esi
    c.esp = c.esp + 0xCu;  // 0073C264 add esp, 0x0C
    return Ret(c);  // 0073C267 ret
}

// StaticHashMap_922004_CreateOrDestroy_MONS1 (0073C270): (byte destroy) with destroy 0 and no map at [0x00922004] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921FEC] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00922004] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922004_CreateOrDestroy_MONS1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0073C270 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0073C276 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0073C27A push 0xFFFFFFFF
    Push(c, 0x36539Bu);  // 0073C27C push 0x36539B
    Push(c, c.eax);  // 0073C281 push eax
    c.eax = R32(0x922004u);  // 0073C282 mov eax, [0x00922004]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0073C289 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0073C290 push esi
    if (ua == 0) {  // 0073C291 jnz 0x0073C2DE
        if ((c.ecx & 0xFF) != 0) goto loc_0073C308;  // 0073C295 jnz 0x0073C308
        Push(c, 0x4u);  // 0073C297 push 0x04
        Push(c, 0x28u);  // 0073C299 push 0x28
        CallAt(c, 0x002FB3D0, 0x0073C2A0);  // 0073C29B call 0x002FB3D0
        c.esi = c.eax;  // 0073C2A0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0073C2A2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0073C2A5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0073C2AB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0073C2B3 jz 0x0073C2D1
            c.eax = c.esp + 0x14u;  // 0073C2B5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0073C2B9 push eax
            c.ecx = c.esp + 0x18u;  // 0073C2BA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0073C2BE push ecx
            c.ecx = c.esi;  // 0073C2BF mov ecx, esi
            CallAt(c, 0x00462060, 0x0073C2C6);  // 0073C2C1 call 0x00462060
            c.ecx = R32(0x921FECu);  // 0073C2C6 mov ecx, [0x00921FEC]
            c.eax = c.esi;  // 0073C2CC mov eax, esi
            c.ecx = c.ecx + 1u;  // 0073C2CE inc ecx
            goto loc_0073C2FD;  // 0073C2CF jmp 0x0073C2FD
        }
        c.ecx = R32(0x921FECu);  // 0073C2D1 mov ecx, [0x00921FEC]
        c.esi = 0u;  // 0073C2D7 xor esi, esi
        c.eax = c.esi;  // 0073C2D9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0073C2DB inc ecx
        goto loc_0073C2FD;  // 0073C2DC jmp 0x0073C2FD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0073C308;  // 0073C2E0 jz 0x0073C308
    c.ecx = c.eax;  // 0073C2E2 mov ecx, eax
    c.esi = c.eax;  // 0073C2E4 mov esi, eax
    CallAt(c, 0x00461E20, 0x0073C2EB);  // 0073C2E6 call 0x00461E20
    Push(c, c.esi);  // 0073C2EB push esi
    CallAt(c, 0x002F5E10, 0x0073C2F1);  // 0073C2EC call 0x002F5E10
    c.ecx = R32(0x921FECu);  // 0073C2F1 mov ecx, [0x00921FEC]
    c.esp = c.esp + 0x4u;  // 0073C2F7 add esp, 0x04
    c.eax = 0u;  // 0073C2FA xor eax, eax
    c.ecx = c.ecx - 1u;  // 0073C2FC dec ecx
loc_0073C2FD:
    W32(0x922004u, c.eax);  // 0073C2FD mov [0x00922004], eax
    W32(0x921FECu, c.ecx);  // 0073C302 mov [0x00921FEC], ecx
loc_0073C308:
    c.ecx = R32(c.esp + 0x4u);  // 0073C308 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0073C30C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073C313 pop esi
    c.esp = c.esp + 0xCu;  // 0073C314 add esp, 0x0C
    return Ret(c);  // 0073C317 ret
}

// StaticHashMap_922008_CreateOrDestroy_MONS1 (0073C320): (byte destroy) with destroy 0 and no map at [0x00922008] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921FEC] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00922008] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922008_CreateOrDestroy_MONS1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0073C320 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0073C326 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0073C32A push 0xFFFFFFFF
    Push(c, 0x36539Bu);  // 0073C32C push 0x36539B
    Push(c, c.eax);  // 0073C331 push eax
    c.eax = R32(0x922008u);  // 0073C332 mov eax, [0x00922008]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0073C339 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0073C340 push esi
    if (ua == 0) {  // 0073C341 jnz 0x0073C38E
        if ((c.ecx & 0xFF) != 0) goto loc_0073C3B8;  // 0073C345 jnz 0x0073C3B8
        Push(c, 0x4u);  // 0073C347 push 0x04
        Push(c, 0x28u);  // 0073C349 push 0x28
        CallAt(c, 0x002FB3D0, 0x0073C350);  // 0073C34B call 0x002FB3D0
        c.esi = c.eax;  // 0073C350 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0073C352 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0073C355 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0073C35B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0073C363 jz 0x0073C381
            c.eax = c.esp + 0x14u;  // 0073C365 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0073C369 push eax
            c.ecx = c.esp + 0x18u;  // 0073C36A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0073C36E push ecx
            c.ecx = c.esi;  // 0073C36F mov ecx, esi
            CallAt(c, 0x004620E0, 0x0073C376);  // 0073C371 call 0x004620E0
            c.ecx = R32(0x921FECu);  // 0073C376 mov ecx, [0x00921FEC]
            c.eax = c.esi;  // 0073C37C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0073C37E inc ecx
            goto loc_0073C3AD;  // 0073C37F jmp 0x0073C3AD
        }
        c.ecx = R32(0x921FECu);  // 0073C381 mov ecx, [0x00921FEC]
        c.esi = 0u;  // 0073C387 xor esi, esi
        c.eax = c.esi;  // 0073C389 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0073C38B inc ecx
        goto loc_0073C3AD;  // 0073C38C jmp 0x0073C3AD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0073C3B8;  // 0073C390 jz 0x0073C3B8
    c.ecx = c.eax;  // 0073C392 mov ecx, eax
    c.esi = c.eax;  // 0073C394 mov esi, eax
    CallAt(c, 0x00461E90, 0x0073C39B);  // 0073C396 call 0x00461E90
    Push(c, c.esi);  // 0073C39B push esi
    CallAt(c, 0x002F5E10, 0x0073C3A1);  // 0073C39C call 0x002F5E10
    c.ecx = R32(0x921FECu);  // 0073C3A1 mov ecx, [0x00921FEC]
    c.esp = c.esp + 0x4u;  // 0073C3A7 add esp, 0x04
    c.eax = 0u;  // 0073C3AA xor eax, eax
    c.ecx = c.ecx - 1u;  // 0073C3AC dec ecx
loc_0073C3AD:
    W32(0x922008u, c.eax);  // 0073C3AD mov [0x00922008], eax
    W32(0x921FECu, c.ecx);  // 0073C3B2 mov [0x00921FEC], ecx
loc_0073C3B8:
    c.ecx = R32(c.esp + 0x4u);  // 0073C3B8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0073C3BC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073C3C3 pop esi
    c.esp = c.esp + 0xCu;  // 0073C3C4 add esp, 0x0C
    return Ret(c);  // 0073C3C7 ret
}

// StaticHashMap_92200C_CreateOrDestroy_MONS1 (0073C3D0): (byte destroy) with destroy 0 and no map at [0x0092200C] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462160) and stored there, the live count [0x921FEC] raised; with destroy set and a map there: it is destroyed (0x461F00), freed (0x2F5E10), [0x0092200C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_92200C_CreateOrDestroy_MONS1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0073C3D0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0073C3D6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0073C3DA push 0xFFFFFFFF
    Push(c, 0x36539Bu);  // 0073C3DC push 0x36539B
    Push(c, c.eax);  // 0073C3E1 push eax
    c.eax = R32(0x92200Cu);  // 0073C3E2 mov eax, [0x0092200C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0073C3E9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0073C3F0 push esi
    if (ua == 0) {  // 0073C3F1 jnz 0x0073C43E
        if ((c.ecx & 0xFF) != 0) goto loc_0073C468;  // 0073C3F5 jnz 0x0073C468
        Push(c, 0x4u);  // 0073C3F7 push 0x04
        Push(c, 0x28u);  // 0073C3F9 push 0x28
        CallAt(c, 0x002FB3D0, 0x0073C400);  // 0073C3FB call 0x002FB3D0
        c.esi = c.eax;  // 0073C400 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0073C402 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0073C405 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0073C40B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0073C413 jz 0x0073C431
            c.eax = c.esp + 0x14u;  // 0073C415 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0073C419 push eax
            c.ecx = c.esp + 0x18u;  // 0073C41A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0073C41E push ecx
            c.ecx = c.esi;  // 0073C41F mov ecx, esi
            CallAt(c, 0x00462160, 0x0073C426);  // 0073C421 call 0x00462160
            c.ecx = R32(0x921FECu);  // 0073C426 mov ecx, [0x00921FEC]
            c.eax = c.esi;  // 0073C42C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0073C42E inc ecx
            goto loc_0073C45D;  // 0073C42F jmp 0x0073C45D
        }
        c.ecx = R32(0x921FECu);  // 0073C431 mov ecx, [0x00921FEC]
        c.esi = 0u;  // 0073C437 xor esi, esi
        c.eax = c.esi;  // 0073C439 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0073C43B inc ecx
        goto loc_0073C45D;  // 0073C43C jmp 0x0073C45D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0073C468;  // 0073C440 jz 0x0073C468
    c.ecx = c.eax;  // 0073C442 mov ecx, eax
    c.esi = c.eax;  // 0073C444 mov esi, eax
    CallAt(c, 0x00461F00, 0x0073C44B);  // 0073C446 call 0x00461F00
    Push(c, c.esi);  // 0073C44B push esi
    CallAt(c, 0x002F5E10, 0x0073C451);  // 0073C44C call 0x002F5E10
    c.ecx = R32(0x921FECu);  // 0073C451 mov ecx, [0x00921FEC]
    c.esp = c.esp + 0x4u;  // 0073C457 add esp, 0x04
    c.eax = 0u;  // 0073C45A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0073C45C dec ecx
loc_0073C45D:
    W32(0x92200Cu, c.eax);  // 0073C45D mov [0x0092200C], eax
    W32(0x921FECu, c.ecx);  // 0073C462 mov [0x00921FEC], ecx
loc_0073C468:
    c.ecx = R32(c.esp + 0x4u);  // 0073C468 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0073C46C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073C473 pop esi
    c.esp = c.esp + 0xCu;  // 0073C474 add esp, 0x0C
    return Ret(c);  // 0073C477 ret
}

// StaticHashMap_922010_CreateOrDestroy_MONS1 (0073C480): (byte destroy) with destroy 0 and no map at [0x00922010] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921FEC] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00922010] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922010_CreateOrDestroy_MONS1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0073C480 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0073C486 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0073C48A push 0xFFFFFFFF
    Push(c, 0x36539Bu);  // 0073C48C push 0x36539B
    Push(c, c.eax);  // 0073C491 push eax
    c.eax = R32(0x922010u);  // 0073C492 mov eax, [0x00922010]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0073C499 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0073C4A0 push esi
    if (ua == 0) {  // 0073C4A1 jnz 0x0073C4EE
        if ((c.ecx & 0xFF) != 0) goto loc_0073C518;  // 0073C4A5 jnz 0x0073C518
        Push(c, 0x4u);  // 0073C4A7 push 0x04
        Push(c, 0x28u);  // 0073C4A9 push 0x28
        CallAt(c, 0x002FB3D0, 0x0073C4B0);  // 0073C4AB call 0x002FB3D0
        c.esi = c.eax;  // 0073C4B0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0073C4B2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0073C4B5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0073C4BB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0073C4C3 jz 0x0073C4E1
            c.eax = c.esp + 0x14u;  // 0073C4C5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0073C4C9 push eax
            c.ecx = c.esp + 0x18u;  // 0073C4CA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0073C4CE push ecx
            c.ecx = c.esi;  // 0073C4CF mov ecx, esi
            CallAt(c, 0x00461FE0, 0x0073C4D6);  // 0073C4D1 call 0x00461FE0
            c.ecx = R32(0x921FECu);  // 0073C4D6 mov ecx, [0x00921FEC]
            c.eax = c.esi;  // 0073C4DC mov eax, esi
            c.ecx = c.ecx + 1u;  // 0073C4DE inc ecx
            goto loc_0073C50D;  // 0073C4DF jmp 0x0073C50D
        }
        c.ecx = R32(0x921FECu);  // 0073C4E1 mov ecx, [0x00921FEC]
        c.esi = 0u;  // 0073C4E7 xor esi, esi
        c.eax = c.esi;  // 0073C4E9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0073C4EB inc ecx
        goto loc_0073C50D;  // 0073C4EC jmp 0x0073C50D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0073C518;  // 0073C4F0 jz 0x0073C518
    c.ecx = c.eax;  // 0073C4F2 mov ecx, eax
    c.esi = c.eax;  // 0073C4F4 mov esi, eax
    CallAt(c, 0x00461DB0, 0x0073C4FB);  // 0073C4F6 call 0x00461DB0
    Push(c, c.esi);  // 0073C4FB push esi
    CallAt(c, 0x002F5E10, 0x0073C501);  // 0073C4FC call 0x002F5E10
    c.ecx = R32(0x921FECu);  // 0073C501 mov ecx, [0x00921FEC]
    c.esp = c.esp + 0x4u;  // 0073C507 add esp, 0x04
    c.eax = 0u;  // 0073C50A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0073C50C dec ecx
loc_0073C50D:
    W32(0x922010u, c.eax);  // 0073C50D mov [0x00922010], eax
    W32(0x921FECu, c.ecx);  // 0073C512 mov [0x00921FEC], ecx
loc_0073C518:
    c.ecx = R32(c.esp + 0x4u);  // 0073C518 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0073C51C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073C523 pop esi
    c.esp = c.esp + 0xCu;  // 0073C524 add esp, 0x0C
    return Ret(c);  // 0073C527 ret
}

// StaticHashMap_922014_CreateOrDestroy_MONS1 (0073C530): (byte destroy) with destroy 0 and no map at [0x00922014] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921FEC] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00922014] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922014_CreateOrDestroy_MONS1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0073C530 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0073C536 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0073C53A push 0xFFFFFFFF
    Push(c, 0x36539Bu);  // 0073C53C push 0x36539B
    Push(c, c.eax);  // 0073C541 push eax
    c.eax = R32(0x922014u);  // 0073C542 mov eax, [0x00922014]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0073C549 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0073C550 push esi
    if (ua == 0) {  // 0073C551 jnz 0x0073C59E
        if ((c.ecx & 0xFF) != 0) goto loc_0073C5C8;  // 0073C555 jnz 0x0073C5C8
        Push(c, 0x4u);  // 0073C557 push 0x04
        Push(c, 0x28u);  // 0073C559 push 0x28
        CallAt(c, 0x002FB3D0, 0x0073C560);  // 0073C55B call 0x002FB3D0
        c.esi = c.eax;  // 0073C560 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0073C562 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0073C565 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0073C56B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0073C573 jz 0x0073C591
            c.eax = c.esp + 0x14u;  // 0073C575 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0073C579 push eax
            c.ecx = c.esp + 0x18u;  // 0073C57A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0073C57E push ecx
            c.ecx = c.esi;  // 0073C57F mov ecx, esi
            CallAt(c, 0x00462060, 0x0073C586);  // 0073C581 call 0x00462060
            c.ecx = R32(0x921FECu);  // 0073C586 mov ecx, [0x00921FEC]
            c.eax = c.esi;  // 0073C58C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0073C58E inc ecx
            goto loc_0073C5BD;  // 0073C58F jmp 0x0073C5BD
        }
        c.ecx = R32(0x921FECu);  // 0073C591 mov ecx, [0x00921FEC]
        c.esi = 0u;  // 0073C597 xor esi, esi
        c.eax = c.esi;  // 0073C599 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0073C59B inc ecx
        goto loc_0073C5BD;  // 0073C59C jmp 0x0073C5BD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0073C5C8;  // 0073C5A0 jz 0x0073C5C8
    c.ecx = c.eax;  // 0073C5A2 mov ecx, eax
    c.esi = c.eax;  // 0073C5A4 mov esi, eax
    CallAt(c, 0x00461E20, 0x0073C5AB);  // 0073C5A6 call 0x00461E20
    Push(c, c.esi);  // 0073C5AB push esi
    CallAt(c, 0x002F5E10, 0x0073C5B1);  // 0073C5AC call 0x002F5E10
    c.ecx = R32(0x921FECu);  // 0073C5B1 mov ecx, [0x00921FEC]
    c.esp = c.esp + 0x4u;  // 0073C5B7 add esp, 0x04
    c.eax = 0u;  // 0073C5BA xor eax, eax
    c.ecx = c.ecx - 1u;  // 0073C5BC dec ecx
loc_0073C5BD:
    W32(0x922014u, c.eax);  // 0073C5BD mov [0x00922014], eax
    W32(0x921FECu, c.ecx);  // 0073C5C2 mov [0x00921FEC], ecx
loc_0073C5C8:
    c.ecx = R32(c.esp + 0x4u);  // 0073C5C8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0073C5CC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073C5D3 pop esi
    c.esp = c.esp + 0xCu;  // 0073C5D4 add esp, 0x0C
    return Ret(c);  // 0073C5D7 ret
}

// StaticHashMap_922018_CreateOrDestroy_MONS1 (0073C5E0): (byte destroy) with destroy 0 and no map at [0x00922018] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921FEC] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00922018] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922018_CreateOrDestroy_MONS1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0073C5E0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0073C5E6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0073C5EA push 0xFFFFFFFF
    Push(c, 0x36539Bu);  // 0073C5EC push 0x36539B
    Push(c, c.eax);  // 0073C5F1 push eax
    c.eax = R32(0x922018u);  // 0073C5F2 mov eax, [0x00922018]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0073C5F9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0073C600 push esi
    if (ua == 0) {  // 0073C601 jnz 0x0073C64E
        if ((c.ecx & 0xFF) != 0) goto loc_0073C678;  // 0073C605 jnz 0x0073C678
        Push(c, 0x4u);  // 0073C607 push 0x04
        Push(c, 0x28u);  // 0073C609 push 0x28
        CallAt(c, 0x002FB3D0, 0x0073C610);  // 0073C60B call 0x002FB3D0
        c.esi = c.eax;  // 0073C610 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0073C612 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0073C615 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0073C61B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0073C623 jz 0x0073C641
            c.eax = c.esp + 0x14u;  // 0073C625 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0073C629 push eax
            c.ecx = c.esp + 0x18u;  // 0073C62A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0073C62E push ecx
            c.ecx = c.esi;  // 0073C62F mov ecx, esi
            CallAt(c, 0x004620E0, 0x0073C636);  // 0073C631 call 0x004620E0
            c.ecx = R32(0x921FECu);  // 0073C636 mov ecx, [0x00921FEC]
            c.eax = c.esi;  // 0073C63C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0073C63E inc ecx
            goto loc_0073C66D;  // 0073C63F jmp 0x0073C66D
        }
        c.ecx = R32(0x921FECu);  // 0073C641 mov ecx, [0x00921FEC]
        c.esi = 0u;  // 0073C647 xor esi, esi
        c.eax = c.esi;  // 0073C649 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0073C64B inc ecx
        goto loc_0073C66D;  // 0073C64C jmp 0x0073C66D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0073C678;  // 0073C650 jz 0x0073C678
    c.ecx = c.eax;  // 0073C652 mov ecx, eax
    c.esi = c.eax;  // 0073C654 mov esi, eax
    CallAt(c, 0x00461E90, 0x0073C65B);  // 0073C656 call 0x00461E90
    Push(c, c.esi);  // 0073C65B push esi
    CallAt(c, 0x002F5E10, 0x0073C661);  // 0073C65C call 0x002F5E10
    c.ecx = R32(0x921FECu);  // 0073C661 mov ecx, [0x00921FEC]
    c.esp = c.esp + 0x4u;  // 0073C667 add esp, 0x04
    c.eax = 0u;  // 0073C66A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0073C66C dec ecx
loc_0073C66D:
    W32(0x922018u, c.eax);  // 0073C66D mov [0x00922018], eax
    W32(0x921FECu, c.ecx);  // 0073C672 mov [0x00921FEC], ecx
loc_0073C678:
    c.ecx = R32(c.esp + 0x4u);  // 0073C678 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0073C67C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073C683 pop esi
    c.esp = c.esp + 0xCu;  // 0073C684 add esp, 0x0C
    return Ret(c);  // 0073C687 ret
}

// StaticHashMap_92201C_CreateOrDestroy_MONS1 (0073C690): (byte destroy) with destroy 0 and no map at [0x0092201C] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4621E0) and stored there, the live count [0x921FEC] raised; with destroy set and a map there: it is destroyed (0x461F70), freed (0x2F5E10), [0x0092201C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_92201C_CreateOrDestroy_MONS1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0073C690 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0073C696 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0073C69A push 0xFFFFFFFF
    Push(c, 0x36539Bu);  // 0073C69C push 0x36539B
    Push(c, c.eax);  // 0073C6A1 push eax
    c.eax = R32(0x92201Cu);  // 0073C6A2 mov eax, [0x0092201C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0073C6A9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0073C6B0 push esi
    if (ua == 0) {  // 0073C6B1 jnz 0x0073C6FE
        if ((c.ecx & 0xFF) != 0) goto loc_0073C728;  // 0073C6B5 jnz 0x0073C728
        Push(c, 0x4u);  // 0073C6B7 push 0x04
        Push(c, 0x28u);  // 0073C6B9 push 0x28
        CallAt(c, 0x002FB3D0, 0x0073C6C0);  // 0073C6BB call 0x002FB3D0
        c.esi = c.eax;  // 0073C6C0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0073C6C2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0073C6C5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0073C6CB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0073C6D3 jz 0x0073C6F1
            c.eax = c.esp + 0x14u;  // 0073C6D5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0073C6D9 push eax
            c.ecx = c.esp + 0x18u;  // 0073C6DA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0073C6DE push ecx
            c.ecx = c.esi;  // 0073C6DF mov ecx, esi
            CallAt(c, 0x004621E0, 0x0073C6E6);  // 0073C6E1 call 0x004621E0
            c.ecx = R32(0x921FECu);  // 0073C6E6 mov ecx, [0x00921FEC]
            c.eax = c.esi;  // 0073C6EC mov eax, esi
            c.ecx = c.ecx + 1u;  // 0073C6EE inc ecx
            goto loc_0073C71D;  // 0073C6EF jmp 0x0073C71D
        }
        c.ecx = R32(0x921FECu);  // 0073C6F1 mov ecx, [0x00921FEC]
        c.esi = 0u;  // 0073C6F7 xor esi, esi
        c.eax = c.esi;  // 0073C6F9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0073C6FB inc ecx
        goto loc_0073C71D;  // 0073C6FC jmp 0x0073C71D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0073C728;  // 0073C700 jz 0x0073C728
    c.ecx = c.eax;  // 0073C702 mov ecx, eax
    c.esi = c.eax;  // 0073C704 mov esi, eax
    CallAt(c, 0x00461F70, 0x0073C70B);  // 0073C706 call 0x00461F70
    Push(c, c.esi);  // 0073C70B push esi
    CallAt(c, 0x002F5E10, 0x0073C711);  // 0073C70C call 0x002F5E10
    c.ecx = R32(0x921FECu);  // 0073C711 mov ecx, [0x00921FEC]
    c.esp = c.esp + 0x4u;  // 0073C717 add esp, 0x04
    c.eax = 0u;  // 0073C71A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0073C71C dec ecx
loc_0073C71D:
    W32(0x92201Cu, c.eax);  // 0073C71D mov [0x0092201C], eax
    W32(0x921FECu, c.ecx);  // 0073C722 mov [0x00921FEC], ecx
loc_0073C728:
    c.ecx = R32(c.esp + 0x4u);  // 0073C728 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0073C72C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073C733 pop esi
    c.esp = c.esp + 0xCu;  // 0073C734 add esp, 0x0C
    return Ret(c);  // 0073C737 ret
}

// StaticHashMap_00922000_SetString_MONS1 (0073C740): (key0, key1, script string by value) the map at [0x922000] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921FEC] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00922000_SetString_MONS1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073C740 push 0xFFFFFFFF
    Push(c, 0x3653C3u);  // 0073C742 push 0x3653C3
    c.eax = R32(c.fs_base);  // 0073C747 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073C74D push eax
    W32(c.fs_base, c.esp);  // 0073C74E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0073C755 sub esp, 0x08
    Push(c, c.esi);  // 0073C758 push esi
    c.eax = R32(0x922000u);  // 0073C759 mov eax, [0x00922000]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 0073C760 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_0073C7B3;  // 0073C768 jnz 0x0073C7B3
    Push(c, 0x4u);  // 0073C76A push 0x04
    Push(c, 0x28u);  // 0073C76C push 0x28
    CallAt(c, 0x002FB3D0, 0x0073C773);  // 0073C76E call 0x002FB3D0
    c.esi = c.eax;  // 0073C773 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0073C775 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 0073C778 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0073C77E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 0073C783 jz 0x0073C79A
        c.eax = c.esp + 0x7u;  // 0073C785 lea eax, [esp+0x07]
        Push(c, c.eax);  // 0073C789 push eax
        c.ecx = c.esp + 0xBu;  // 0073C78A lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 0073C78E push ecx
        c.ecx = c.esi;  // 0073C78F mov ecx, esi
        CallAt(c, 0x00461FE0, 0x0073C796);  // 0073C791 call 0x00461FE0
        c.eax = c.esi;  // 0073C796 mov eax, esi
        goto loc_0073C79C;  // 0073C798 jmp 0x0073C79C
    }
    c.eax = 0u;  // 0073C79A xor eax, eax
loc_0073C79C:
    c.ecx = R32(0x921FECu);  // 0073C79C mov ecx, [0x00921FEC]
    c.ecx = c.ecx + 1u;  // 0073C7A2 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0073C7A3 mov byte ptr [esp+0x14], 0x00
    W32(0x922000u, c.eax);  // 0073C7A8 mov [0x00922000], eax
    W32(0x921FECu, c.ecx);  // 0073C7AD mov [0x00921FEC], ecx
loc_0073C7B3:
    Push(c, c.ecx);  // 0073C7B3 push ecx
    c.edx = c.esp + 0x28u;  // 0073C7B4 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 0073C7B8 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0073C7BA mov [esp+0x0C], esp
    Push(c, c.edx);  // 0073C7BE push edx
    c.esi = c.eax;  // 0073C7BF mov esi, eax
    CallAt(c, 0x0011D5E0, 0x0073C7C6);  // 0073C7C1 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 0073C7C6 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 0073C7CA mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0073C7CE push eax
    Push(c, c.ecx);  // 0073C7CF push ecx
    c.ecx = c.esi;  // 0073C7D0 mov ecx, esi
    CallAt(c, 0x00464A90, 0x0073C7D7);  // 0073C7D2 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 0073C7D7 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0073C7DB mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073C7E8);  // 0073C7E3 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0073C7E8 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0073C7EC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073C7F3 pop esi
    c.esp = c.esp + 0x14u;  // 0073C7F4 add esp, 0x14
    return Ret(c);  // 0073C7F7 ret
}

// StaticHashMap_00922000_Get_MONS1 (0073C800): (out*, key0, key1) the map at [0x922000] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921FEC] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00922000_Get_MONS1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073C800 push 0xFFFFFFFF
    Push(c, 0x3653DBu);  // 0073C802 push 0x3653DB
    c.eax = R32(c.fs_base);  // 0073C807 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073C80D push eax
    W32(c.fs_base, c.esp);  // 0073C80E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073C815 push ecx
    W32(c.esp, 0x0u);  // 0073C816 mov dword ptr [esp], 0x00
    c.ecx = R32(0x922000u);  // 0073C81D mov ecx, [0x00922000]
    ua = c.ecx;
    Push(c, c.esi);  // 0073C825 push esi
    if (ua != 0) goto loc_0073C876;  // 0073C826 jnz 0x0073C876
    Push(c, 0x4u);  // 0073C828 push 0x04
    Push(c, 0x28u);  // 0073C82A push 0x28
    CallAt(c, 0x002FB3D0, 0x0073C831);  // 0073C82C call 0x002FB3D0
    c.esi = c.eax;  // 0073C831 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0073C833 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0073C836 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 0073C83C mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0073C844 jz 0x0073C85B
        c.eax = c.esp + 0x18u;  // 0073C846 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0073C84A push eax
        c.ecx = c.esp + 0x1Cu;  // 0073C84B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0073C84F push ecx
        c.ecx = c.esi;  // 0073C850 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x0073C857);  // 0073C852 call 0x00461FE0
        c.ecx = c.esi;  // 0073C857 mov ecx, esi
        goto loc_0073C85D;  // 0073C859 jmp 0x0073C85D
    }
    c.ecx = 0u;  // 0073C85B xor ecx, ecx
loc_0073C85D:
    c.eax = R32(0x921FECu);  // 0073C85D mov eax, [0x00921FEC]
    c.eax = c.eax + 1u;  // 0073C862 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0073C863 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x922000u, c.ecx);  // 0073C86B mov [0x00922000], ecx
    W32(0x921FECu, c.eax);  // 0073C871 mov [0x00921FEC], eax
loc_0073C876:
    c.edx = R32(c.esp + 0x20u);  // 0073C876 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 0073C87A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 0073C87E mov esi, [esp+0x18]
    Push(c, c.edx);  // 0073C882 push edx
    Push(c, c.eax);  // 0073C883 push eax
    Push(c, c.esi);  // 0073C884 push esi
    CallAt(c, 0x0045E7B0, 0x0073C88A);  // 0073C885 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 0073C88A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0073C88E mov eax, esi
    c.esi = Pop(c);  // 0073C890 pop esi
    W32(c.fs_base, c.ecx);  // 0073C891 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073C898 add esp, 0x10
    return Ret(c);  // 0073C89B ret
}

// BroLvl_mons1_VarsA_Set (0073C8A0): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x73C270(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_mons1_VarsA_Set(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 0073C8A0 push 0x00
    CallAt(c, 0x0073C270, 0x0073C8A7);  // 0073C8A2 call 0x0073C270
    c.ecx = R32(c.esp + 0xCu);  // 0073C8A7 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0073C8AB mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0073C8AF mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 0073C8B3 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 0073C8B9 mov [esp+0x04], ecx
    if (ua != ub) {  // 0073C8BD jz 0x0073C8DD
        c.edx = c.esp + 0x8u;  // 0073C8BF lea edx, [esp+0x08]
        Push(c, c.edx);  // 0073C8C3 push edx
        c.ecx = c.esp + 0x8u;  // 0073C8C4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0073C8C8 push ecx
        c.ecx = c.eax;  // 0073C8C9 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x0073C8D0);  // 0073C8CB call 0x00463DD0
        c.ecx = c.eax;  // 0073C8D0 mov ecx, eax
        CallAt(c, 0x00460F80, 0x0073C8D7);  // 0073C8D2 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 0073C8D7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0073C8DB mov [eax], edx
    }
    return Ret(c);  // 0073C8DD ret
}

// BroLvl_mons1_VarsA_Get (0073C8E0): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x73C270(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_mons1_VarsA_Get(X86Context& c) {
    Push(c, c.ecx);  // 0073C8E0 push ecx
    Push(c, 0x0u);  // 0073C8E1 push 0x00
    CallAt(c, 0x0073C270, 0x0073C8E8);  // 0073C8E3 call 0x0073C270
    c.ecx = R32(c.esp + 0x10u);  // 0073C8E8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0073C8EC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0073C8F0 add esp, 0x04
    Push(c, c.ecx);  // 0073C8F3 push ecx
    Push(c, c.edx);  // 0073C8F4 push edx
    c.ecx = c.esp + 0x8u;  // 0073C8F5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0073C8F9 push ecx
    c.ecx = c.eax;  // 0073C8FA mov ecx, eax
    CallAt(c, 0x0045E840, 0x0073C901);  // 0073C8FC call 0x0045E840
    c.eax = R32(c.eax);  // 0073C901 mov eax, [eax]
    c.ecx = Pop(c);  // 0073C903 pop ecx
    return Ret(c);  // 0073C904 ret
}

// BroLvl_mons1_VarsB_SetFloat (0073C910): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x73C320(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_mons1_VarsB_SetFloat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0073C910 push ecx
    Push(c, 0x0u);  // 0073C911 push 0x00
    CallAt(c, 0x0073C320, 0x0073C918);  // 0073C913 call 0x0073C320
    c.ecx = R32(c.esp + 0x10u);  // 0073C918 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0073C91C movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 0073C922 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 0073C926 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0073C92A add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 0073C930 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 0073C935 mov [esp+0x0C], ecx
    if (ua != ub) {  // 0073C939 jz 0x0073C958
        c.edx = c.esp + 0x10u;  // 0073C93B lea edx, [esp+0x10]
        Push(c, c.edx);  // 0073C93F push edx
        c.ecx = c.esp + 0x10u;  // 0073C940 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0073C944 push ecx
        c.ecx = c.eax;  // 0073C945 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x0073C94C);  // 0073C947 call 0x00463EA0
        c.ecx = c.eax;  // 0073C94C mov ecx, eax
        CallAt(c, 0x00460FD0, 0x0073C953);  // 0073C94E call 0x00460FD0
        c.edx = R32(c.esp);  // 0073C953 mov edx, [esp]
        W32(c.eax, c.edx);  // 0073C956 mov [eax], edx
    }
    c.ecx = Pop(c);  // 0073C958 pop ecx
    return Ret(c);  // 0073C959 ret
}

// BroLvl_mons1_VarsB_GetFloat (0073C960): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x73C320(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_mons1_VarsB_GetFloat(X86Context& c) {
    Push(c, c.ecx);  // 0073C960 push ecx
    Push(c, 0x0u);  // 0073C961 push 0x00
    CallAt(c, 0x0073C320, 0x0073C968);  // 0073C963 call 0x0073C320
    c.ecx = R32(c.esp + 0x10u);  // 0073C968 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0073C96C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0073C970 add esp, 0x04
    Push(c, c.ecx);  // 0073C973 push ecx
    Push(c, c.edx);  // 0073C974 push edx
    c.ecx = c.esp + 0x8u;  // 0073C975 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0073C979 push ecx
    c.ecx = c.eax;  // 0073C97A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x0073C981);  // 0073C97C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 0073C981 fld [eax]
    c.ecx = Pop(c);  // 0073C983 pop ecx
    return Ret(c);  // 0073C984 ret
}

// BroLvl_mons1_VarsA_Set_73C990 (0073C990): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x73C3D0(0) (HashMap_Index_PROLOGUE_3, then 0x461030) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_mons1_VarsA_Set_73C990(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 0073C990 push 0x00
    CallAt(c, 0x0073C3D0, 0x0073C997);  // 0073C992 call 0x0073C3D0
    c.ecx = R32(c.esp + 0xCu);  // 0073C997 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0073C99B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0073C99F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 0073C9A3 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 0073C9A9 mov [esp+0x04], ecx
    if (ua != ub) {  // 0073C9AD jz 0x0073C9CD
        c.edx = c.esp + 0x8u;  // 0073C9AF lea edx, [esp+0x08]
        Push(c, c.edx);  // 0073C9B3 push edx
        c.ecx = c.esp + 0x8u;  // 0073C9B4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0073C9B8 push ecx
        c.ecx = c.eax;  // 0073C9B9 mov ecx, eax
        CallAt(c, 0x00463F70, 0x0073C9C0);  // 0073C9BB call 0x00463F70
        c.ecx = c.eax;  // 0073C9C0 mov ecx, eax
        CallAt(c, 0x00461030, 0x0073C9C7);  // 0073C9C2 call 0x00461030
        c.edx = R32(c.esp + 0xCu);  // 0073C9C7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0073C9CB mov [eax], edx
    }
    return Ret(c);  // 0073C9CD ret
}

// BroLvl_mons1_VarsC_Get (0073C9D0): level variable accessor +0x30: (result, key, default) 0x45E910 (result, key, default) on the map of 0x73C3D0(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_mons1_VarsC_Get(X86Context& c) {
    Push(c, c.esi);  // 0073C9D0 push esi
    Push(c, 0x0u);  // 0073C9D1 push 0x00
    CallAt(c, 0x0073C3D0, 0x0073C9D8);  // 0073C9D3 call 0x0073C3D0
    c.ecx = R32(c.esp + 0x14u);  // 0073C9D8 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0073C9DC mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 0073C9E0 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0073C9E4 add esp, 0x04
    Push(c, c.ecx);  // 0073C9E7 push ecx
    Push(c, c.edx);  // 0073C9E8 push edx
    Push(c, c.esi);  // 0073C9E9 push esi
    c.ecx = c.eax;  // 0073C9EA mov ecx, eax
    CallAt(c, 0x0045E910, 0x0073C9F1);  // 0073C9EC call 0x0045E910
    c.eax = c.esi;  // 0073C9F1 mov eax, esi
    c.esi = Pop(c);  // 0073C9F3 pop esi
    return Ret(c);  // 0073C9F4 ret
}

// StaticHashMap_00922010_SetString_MONS1 (0073CA00): (key0, key1, script string by value) the map at [0x922010] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921FEC] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00922010_SetString_MONS1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073CA00 push 0xFFFFFFFF
    Push(c, 0x3653C3u);  // 0073CA02 push 0x3653C3
    c.eax = R32(c.fs_base);  // 0073CA07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073CA0D push eax
    W32(c.fs_base, c.esp);  // 0073CA0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0073CA15 sub esp, 0x08
    Push(c, c.esi);  // 0073CA18 push esi
    c.eax = R32(0x922010u);  // 0073CA19 mov eax, [0x00922010]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 0073CA20 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_0073CA73;  // 0073CA28 jnz 0x0073CA73
    Push(c, 0x4u);  // 0073CA2A push 0x04
    Push(c, 0x28u);  // 0073CA2C push 0x28
    CallAt(c, 0x002FB3D0, 0x0073CA33);  // 0073CA2E call 0x002FB3D0
    c.esi = c.eax;  // 0073CA33 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0073CA35 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 0073CA38 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0073CA3E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 0073CA43 jz 0x0073CA5A
        c.eax = c.esp + 0x7u;  // 0073CA45 lea eax, [esp+0x07]
        Push(c, c.eax);  // 0073CA49 push eax
        c.ecx = c.esp + 0xBu;  // 0073CA4A lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 0073CA4E push ecx
        c.ecx = c.esi;  // 0073CA4F mov ecx, esi
        CallAt(c, 0x00461FE0, 0x0073CA56);  // 0073CA51 call 0x00461FE0
        c.eax = c.esi;  // 0073CA56 mov eax, esi
        goto loc_0073CA5C;  // 0073CA58 jmp 0x0073CA5C
    }
    c.eax = 0u;  // 0073CA5A xor eax, eax
loc_0073CA5C:
    c.ecx = R32(0x921FECu);  // 0073CA5C mov ecx, [0x00921FEC]
    c.ecx = c.ecx + 1u;  // 0073CA62 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0073CA63 mov byte ptr [esp+0x14], 0x00
    W32(0x922010u, c.eax);  // 0073CA68 mov [0x00922010], eax
    W32(0x921FECu, c.ecx);  // 0073CA6D mov [0x00921FEC], ecx
loc_0073CA73:
    Push(c, c.ecx);  // 0073CA73 push ecx
    c.edx = c.esp + 0x28u;  // 0073CA74 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 0073CA78 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0073CA7A mov [esp+0x0C], esp
    Push(c, c.edx);  // 0073CA7E push edx
    c.esi = c.eax;  // 0073CA7F mov esi, eax
    CallAt(c, 0x0011D5E0, 0x0073CA86);  // 0073CA81 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 0073CA86 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 0073CA8A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0073CA8E push eax
    Push(c, c.ecx);  // 0073CA8F push ecx
    c.ecx = c.esi;  // 0073CA90 mov ecx, esi
    CallAt(c, 0x00464A90, 0x0073CA97);  // 0073CA92 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 0073CA97 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0073CA9B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073CAA8);  // 0073CAA3 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0073CAA8 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0073CAAC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073CAB3 pop esi
    c.esp = c.esp + 0x14u;  // 0073CAB4 add esp, 0x14
    return Ret(c);  // 0073CAB7 ret
}

// StaticHashMap_00922010_Get_MONS1 (0073CAC0): (out*, key0, key1) the map at [0x922010] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921FEC] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00922010_Get_MONS1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0073CAC0 push 0xFFFFFFFF
    Push(c, 0x3653DBu);  // 0073CAC2 push 0x3653DB
    c.eax = R32(c.fs_base);  // 0073CAC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073CACD push eax
    W32(c.fs_base, c.esp);  // 0073CACE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0073CAD5 push ecx
    W32(c.esp, 0x0u);  // 0073CAD6 mov dword ptr [esp], 0x00
    c.ecx = R32(0x922010u);  // 0073CADD mov ecx, [0x00922010]
    ua = c.ecx;
    Push(c, c.esi);  // 0073CAE5 push esi
    if (ua != 0) goto loc_0073CB36;  // 0073CAE6 jnz 0x0073CB36
    Push(c, 0x4u);  // 0073CAE8 push 0x04
    Push(c, 0x28u);  // 0073CAEA push 0x28
    CallAt(c, 0x002FB3D0, 0x0073CAF1);  // 0073CAEC call 0x002FB3D0
    c.esi = c.eax;  // 0073CAF1 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0073CAF3 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0073CAF6 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 0073CAFC mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0073CB04 jz 0x0073CB1B
        c.eax = c.esp + 0x18u;  // 0073CB06 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0073CB0A push eax
        c.ecx = c.esp + 0x1Cu;  // 0073CB0B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0073CB0F push ecx
        c.ecx = c.esi;  // 0073CB10 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x0073CB17);  // 0073CB12 call 0x00461FE0
        c.ecx = c.esi;  // 0073CB17 mov ecx, esi
        goto loc_0073CB1D;  // 0073CB19 jmp 0x0073CB1D
    }
    c.ecx = 0u;  // 0073CB1B xor ecx, ecx
loc_0073CB1D:
    c.eax = R32(0x921FECu);  // 0073CB1D mov eax, [0x00921FEC]
    c.eax = c.eax + 1u;  // 0073CB22 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0073CB23 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x922010u, c.ecx);  // 0073CB2B mov [0x00922010], ecx
    W32(0x921FECu, c.eax);  // 0073CB31 mov [0x00921FEC], eax
loc_0073CB36:
    c.edx = R32(c.esp + 0x20u);  // 0073CB36 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 0073CB3A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 0073CB3E mov esi, [esp+0x18]
    Push(c, c.edx);  // 0073CB42 push edx
    Push(c, c.eax);  // 0073CB43 push eax
    Push(c, c.esi);  // 0073CB44 push esi
    CallAt(c, 0x0045E7B0, 0x0073CB4A);  // 0073CB45 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 0073CB4A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0073CB4E mov eax, esi
    c.esi = Pop(c);  // 0073CB50 pop esi
    W32(c.fs_base, c.ecx);  // 0073CB51 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0073CB58 add esp, 0x10
    return Ret(c);  // 0073CB5B ret
}

// BroLvl_mons1_VarsA_Set_73CB60 (0073CB60): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x73C530(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_mons1_VarsA_Set_73CB60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 0073CB60 push 0x00
    CallAt(c, 0x0073C530, 0x0073CB67);  // 0073CB62 call 0x0073C530
    c.ecx = R32(c.esp + 0xCu);  // 0073CB67 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0073CB6B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0073CB6F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 0073CB73 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 0073CB79 mov [esp+0x04], ecx
    if (ua != ub) {  // 0073CB7D jz 0x0073CB9D
        c.edx = c.esp + 0x8u;  // 0073CB7F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0073CB83 push edx
        c.ecx = c.esp + 0x8u;  // 0073CB84 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0073CB88 push ecx
        c.ecx = c.eax;  // 0073CB89 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x0073CB90);  // 0073CB8B call 0x00463DD0
        c.ecx = c.eax;  // 0073CB90 mov ecx, eax
        CallAt(c, 0x00460F80, 0x0073CB97);  // 0073CB92 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 0073CB97 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0073CB9B mov [eax], edx
    }
    return Ret(c);  // 0073CB9D ret
}

// BroLvl_mons1_VarsA_Get_73CBA0 (0073CBA0): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x73C530(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_mons1_VarsA_Get_73CBA0(X86Context& c) {
    Push(c, c.ecx);  // 0073CBA0 push ecx
    Push(c, 0x0u);  // 0073CBA1 push 0x00
    CallAt(c, 0x0073C530, 0x0073CBA8);  // 0073CBA3 call 0x0073C530
    c.ecx = R32(c.esp + 0x10u);  // 0073CBA8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0073CBAC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0073CBB0 add esp, 0x04
    Push(c, c.ecx);  // 0073CBB3 push ecx
    Push(c, c.edx);  // 0073CBB4 push edx
    c.ecx = c.esp + 0x8u;  // 0073CBB5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0073CBB9 push ecx
    c.ecx = c.eax;  // 0073CBBA mov ecx, eax
    CallAt(c, 0x0045E840, 0x0073CBC1);  // 0073CBBC call 0x0045E840
    c.eax = R32(c.eax);  // 0073CBC1 mov eax, [eax]
    c.ecx = Pop(c);  // 0073CBC3 pop ecx
    return Ret(c);  // 0073CBC4 ret
}

// BroLvl_mons1_VarsB_SetFloat_73CBD0 (0073CBD0): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x73C5E0(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_mons1_VarsB_SetFloat_73CBD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0073CBD0 push ecx
    Push(c, 0x0u);  // 0073CBD1 push 0x00
    CallAt(c, 0x0073C5E0, 0x0073CBD8);  // 0073CBD3 call 0x0073C5E0
    c.ecx = R32(c.esp + 0x10u);  // 0073CBD8 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0073CBDC movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 0073CBE2 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 0073CBE6 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0073CBEA add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 0073CBF0 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 0073CBF5 mov [esp+0x0C], ecx
    if (ua != ub) {  // 0073CBF9 jz 0x0073CC18
        c.edx = c.esp + 0x10u;  // 0073CBFB lea edx, [esp+0x10]
        Push(c, c.edx);  // 0073CBFF push edx
        c.ecx = c.esp + 0x10u;  // 0073CC00 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0073CC04 push ecx
        c.ecx = c.eax;  // 0073CC05 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x0073CC0C);  // 0073CC07 call 0x00463EA0
        c.ecx = c.eax;  // 0073CC0C mov ecx, eax
        CallAt(c, 0x00460FD0, 0x0073CC13);  // 0073CC0E call 0x00460FD0
        c.edx = R32(c.esp);  // 0073CC13 mov edx, [esp]
        W32(c.eax, c.edx);  // 0073CC16 mov [eax], edx
    }
    c.ecx = Pop(c);  // 0073CC18 pop ecx
    return Ret(c);  // 0073CC19 ret
}

// BroLvl_mons1_VarsB_GetFloat_73CC20 (0073CC20): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x73C5E0(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_mons1_VarsB_GetFloat_73CC20(X86Context& c) {
    Push(c, c.ecx);  // 0073CC20 push ecx
    Push(c, 0x0u);  // 0073CC21 push 0x00
    CallAt(c, 0x0073C5E0, 0x0073CC28);  // 0073CC23 call 0x0073C5E0
    c.ecx = R32(c.esp + 0x10u);  // 0073CC28 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0073CC2C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0073CC30 add esp, 0x04
    Push(c, c.ecx);  // 0073CC33 push ecx
    Push(c, c.edx);  // 0073CC34 push edx
    c.ecx = c.esp + 0x8u;  // 0073CC35 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0073CC39 push ecx
    c.ecx = c.eax;  // 0073CC3A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x0073CC41);  // 0073CC3C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 0073CC41 fld [eax]
    c.ecx = Pop(c);  // 0073CC43 pop ecx
    return Ret(c);  // 0073CC44 ret
}

// BroLvl_mons1_VarsA_Set_73CC50 (0073CC50): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x73C690(0) (HashMap_Index_PROLOGUE_3, then 0x461080) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_mons1_VarsA_Set_73CC50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 0073CC50 push 0x00
    CallAt(c, 0x0073C690, 0x0073CC57);  // 0073CC52 call 0x0073C690
    c.ecx = R32(c.esp + 0xCu);  // 0073CC57 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0073CC5B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0073CC5F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 0073CC63 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 0073CC69 mov [esp+0x04], ecx
    if (ua != ub) {  // 0073CC6D jz 0x0073CC8D
        c.edx = c.esp + 0x8u;  // 0073CC6F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0073CC73 push edx
        c.ecx = c.esp + 0x8u;  // 0073CC74 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0073CC78 push ecx
        c.ecx = c.eax;  // 0073CC79 mov ecx, eax
        CallAt(c, 0x00464040, 0x0073CC80);  // 0073CC7B call 0x00464040
        c.ecx = c.eax;  // 0073CC80 mov ecx, eax
        CallAt(c, 0x00461080, 0x0073CC87);  // 0073CC82 call 0x00461080
        c.edx = R32(c.esp + 0xCu);  // 0073CC87 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0073CC8B mov [eax], edx
    }
    return Ret(c);  // 0073CC8D ret
}

// BroLvl_mons1_VarsC_Get_73CC90 (0073CC90): level variable accessor +0x30: (result, key, default) 0x45E970 (result, key, default) on the map of 0x73C690(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_mons1_VarsC_Get_73CC90(X86Context& c) {
    Push(c, c.esi);  // 0073CC90 push esi
    Push(c, 0x0u);  // 0073CC91 push 0x00
    CallAt(c, 0x0073C690, 0x0073CC98);  // 0073CC93 call 0x0073C690
    c.ecx = R32(c.esp + 0x14u);  // 0073CC98 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0073CC9C mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 0073CCA0 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0073CCA4 add esp, 0x04
    Push(c, c.ecx);  // 0073CCA7 push ecx
    Push(c, c.edx);  // 0073CCA8 push edx
    Push(c, c.esi);  // 0073CCA9 push esi
    c.ecx = c.eax;  // 0073CCAA mov ecx, eax
    CallAt(c, 0x0045E970, 0x0073CCB1);  // 0073CCAC call 0x0045E970
    c.eax = c.esi;  // 0073CCB1 mov eax, esi
    c.esi = Pop(c);  // 0073CCB3 pop esi
    return Ret(c);  // 0073CCB4 ret
}

// StaticHashMap_922020_CreateOrDestroy_MONS1 (0073CCC0): (byte destroy) with destroy 0 and no map at [0x00922020] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921FEC] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00922020] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922020_CreateOrDestroy_MONS1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0073CCC0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0073CCC6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0073CCCA push 0xFFFFFFFF
    Push(c, 0x36539Bu);  // 0073CCCC push 0x36539B
    Push(c, c.eax);  // 0073CCD1 push eax
    c.eax = R32(0x922020u);  // 0073CCD2 mov eax, [0x00922020]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0073CCD9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0073CCE0 push esi
    if (ua == 0) {  // 0073CCE1 jnz 0x0073CD2E
        if ((c.ecx & 0xFF) != 0) goto loc_0073CD58;  // 0073CCE5 jnz 0x0073CD58
        Push(c, 0x4u);  // 0073CCE7 push 0x04
        Push(c, 0x28u);  // 0073CCE9 push 0x28
        CallAt(c, 0x002FB3D0, 0x0073CCF0);  // 0073CCEB call 0x002FB3D0
        c.esi = c.eax;  // 0073CCF0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0073CCF2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0073CCF5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0073CCFB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0073CD03 jz 0x0073CD21
            c.eax = c.esp + 0x14u;  // 0073CD05 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0073CD09 push eax
            c.ecx = c.esp + 0x18u;  // 0073CD0A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0073CD0E push ecx
            c.ecx = c.esi;  // 0073CD0F mov ecx, esi
            CallAt(c, 0x00463100, 0x0073CD16);  // 0073CD11 call 0x00463100
            c.ecx = R32(0x921FECu);  // 0073CD16 mov ecx, [0x00921FEC]
            c.eax = c.esi;  // 0073CD1C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0073CD1E inc ecx
            goto loc_0073CD4D;  // 0073CD1F jmp 0x0073CD4D
        }
        c.ecx = R32(0x921FECu);  // 0073CD21 mov ecx, [0x00921FEC]
        c.esi = 0u;  // 0073CD27 xor esi, esi
        c.eax = c.esi;  // 0073CD29 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0073CD2B inc ecx
        goto loc_0073CD4D;  // 0073CD2C jmp 0x0073CD4D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0073CD58;  // 0073CD30 jz 0x0073CD58
    c.ecx = c.eax;  // 0073CD32 mov ecx, eax
    c.esi = c.eax;  // 0073CD34 mov esi, eax
    CallAt(c, 0x00462490, 0x0073CD3B);  // 0073CD36 call 0x00462490
    Push(c, c.esi);  // 0073CD3B push esi
    CallAt(c, 0x002F5E10, 0x0073CD41);  // 0073CD3C call 0x002F5E10
    c.ecx = R32(0x921FECu);  // 0073CD41 mov ecx, [0x00921FEC]
    c.esp = c.esp + 0x4u;  // 0073CD47 add esp, 0x04
    c.eax = 0u;  // 0073CD4A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0073CD4C dec ecx
loc_0073CD4D:
    W32(0x922020u, c.eax);  // 0073CD4D mov [0x00922020], eax
    W32(0x921FECu, c.ecx);  // 0073CD52 mov [0x00921FEC], ecx
loc_0073CD58:
    c.ecx = R32(c.esp + 0x4u);  // 0073CD58 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0073CD5C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073CD63 pop esi
    c.esp = c.esp + 0xCu;  // 0073CD64 add esp, 0x0C
    return Ret(c);  // 0073CD67 ret
}

// StaticHashMap_922024_CreateOrDestroy_MONS1 (0073CD70): (byte destroy) with destroy 0 and no map at [0x00922024] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921FEC] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00922024] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922024_CreateOrDestroy_MONS1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0073CD70 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0073CD76 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0073CD7A push 0xFFFFFFFF
    Push(c, 0x36539Bu);  // 0073CD7C push 0x36539B
    Push(c, c.eax);  // 0073CD81 push eax
    c.eax = R32(0x922024u);  // 0073CD82 mov eax, [0x00922024]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0073CD89 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0073CD90 push esi
    if (ua == 0) {  // 0073CD91 jnz 0x0073CDDE
        if ((c.ecx & 0xFF) != 0) goto loc_0073CE08;  // 0073CD95 jnz 0x0073CE08
        Push(c, 0x4u);  // 0073CD97 push 0x04
        Push(c, 0x28u);  // 0073CD99 push 0x28
        CallAt(c, 0x002FB3D0, 0x0073CDA0);  // 0073CD9B call 0x002FB3D0
        c.esi = c.eax;  // 0073CDA0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0073CDA2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0073CDA5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0073CDAB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0073CDB3 jz 0x0073CDD1
            c.eax = c.esp + 0x14u;  // 0073CDB5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0073CDB9 push eax
            c.ecx = c.esp + 0x18u;  // 0073CDBA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0073CDBE push ecx
            c.ecx = c.esi;  // 0073CDBF mov ecx, esi
            CallAt(c, 0x00463180, 0x0073CDC6);  // 0073CDC1 call 0x00463180
            c.ecx = R32(0x921FECu);  // 0073CDC6 mov ecx, [0x00921FEC]
            c.eax = c.esi;  // 0073CDCC mov eax, esi
            c.ecx = c.ecx + 1u;  // 0073CDCE inc ecx
            goto loc_0073CDFD;  // 0073CDCF jmp 0x0073CDFD
        }
        c.ecx = R32(0x921FECu);  // 0073CDD1 mov ecx, [0x00921FEC]
        c.esi = 0u;  // 0073CDD7 xor esi, esi
        c.eax = c.esi;  // 0073CDD9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0073CDDB inc ecx
        goto loc_0073CDFD;  // 0073CDDC jmp 0x0073CDFD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0073CE08;  // 0073CDE0 jz 0x0073CE08
    c.ecx = c.eax;  // 0073CDE2 mov ecx, eax
    c.esi = c.eax;  // 0073CDE4 mov esi, eax
    CallAt(c, 0x00462500, 0x0073CDEB);  // 0073CDE6 call 0x00462500
    Push(c, c.esi);  // 0073CDEB push esi
    CallAt(c, 0x002F5E10, 0x0073CDF1);  // 0073CDEC call 0x002F5E10
    c.ecx = R32(0x921FECu);  // 0073CDF1 mov ecx, [0x00921FEC]
    c.esp = c.esp + 0x4u;  // 0073CDF7 add esp, 0x04
    c.eax = 0u;  // 0073CDFA xor eax, eax
    c.ecx = c.ecx - 1u;  // 0073CDFC dec ecx
loc_0073CDFD:
    W32(0x922024u, c.eax);  // 0073CDFD mov [0x00922024], eax
    W32(0x921FECu, c.ecx);  // 0073CE02 mov [0x00921FEC], ecx
loc_0073CE08:
    c.ecx = R32(c.esp + 0x4u);  // 0073CE08 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0073CE0C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073CE13 pop esi
    c.esp = c.esp + 0xCu;  // 0073CE14 add esp, 0x0C
    return Ret(c);  // 0073CE17 ret
}

// StaticHashMap_922028_CreateOrDestroy_MONS1 (0073CE20): (byte destroy) with destroy 0 and no map at [0x00922028] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921FEC] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00922028] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922028_CreateOrDestroy_MONS1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0073CE20 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0073CE26 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0073CE2A push 0xFFFFFFFF
    Push(c, 0x36539Bu);  // 0073CE2C push 0x36539B
    Push(c, c.eax);  // 0073CE31 push eax
    c.eax = R32(0x922028u);  // 0073CE32 mov eax, [0x00922028]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0073CE39 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0073CE40 push esi
    if (ua == 0) {  // 0073CE41 jnz 0x0073CE8E
        if ((c.ecx & 0xFF) != 0) goto loc_0073CEB8;  // 0073CE45 jnz 0x0073CEB8
        Push(c, 0x4u);  // 0073CE47 push 0x04
        Push(c, 0x28u);  // 0073CE49 push 0x28
        CallAt(c, 0x002FB3D0, 0x0073CE50);  // 0073CE4B call 0x002FB3D0
        c.esi = c.eax;  // 0073CE50 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0073CE52 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0073CE55 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0073CE5B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0073CE63 jz 0x0073CE81
            c.eax = c.esp + 0x14u;  // 0073CE65 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0073CE69 push eax
            c.ecx = c.esp + 0x18u;  // 0073CE6A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0073CE6E push ecx
            c.ecx = c.esi;  // 0073CE6F mov ecx, esi
            CallAt(c, 0x00463100, 0x0073CE76);  // 0073CE71 call 0x00463100
            c.ecx = R32(0x921FECu);  // 0073CE76 mov ecx, [0x00921FEC]
            c.eax = c.esi;  // 0073CE7C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0073CE7E inc ecx
            goto loc_0073CEAD;  // 0073CE7F jmp 0x0073CEAD
        }
        c.ecx = R32(0x921FECu);  // 0073CE81 mov ecx, [0x00921FEC]
        c.esi = 0u;  // 0073CE87 xor esi, esi
        c.eax = c.esi;  // 0073CE89 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0073CE8B inc ecx
        goto loc_0073CEAD;  // 0073CE8C jmp 0x0073CEAD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0073CEB8;  // 0073CE90 jz 0x0073CEB8
    c.ecx = c.eax;  // 0073CE92 mov ecx, eax
    c.esi = c.eax;  // 0073CE94 mov esi, eax
    CallAt(c, 0x00462490, 0x0073CE9B);  // 0073CE96 call 0x00462490
    Push(c, c.esi);  // 0073CE9B push esi
    CallAt(c, 0x002F5E10, 0x0073CEA1);  // 0073CE9C call 0x002F5E10
    c.ecx = R32(0x921FECu);  // 0073CEA1 mov ecx, [0x00921FEC]
    c.esp = c.esp + 0x4u;  // 0073CEA7 add esp, 0x04
    c.eax = 0u;  // 0073CEAA xor eax, eax
    c.ecx = c.ecx - 1u;  // 0073CEAC dec ecx
loc_0073CEAD:
    W32(0x922028u, c.eax);  // 0073CEAD mov [0x00922028], eax
    W32(0x921FECu, c.ecx);  // 0073CEB2 mov [0x00921FEC], ecx
loc_0073CEB8:
    c.ecx = R32(c.esp + 0x4u);  // 0073CEB8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0073CEBC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073CEC3 pop esi
    c.esp = c.esp + 0xCu;  // 0073CEC4 add esp, 0x0C
    return Ret(c);  // 0073CEC7 ret
}

// StaticHashMap_92202C_CreateOrDestroy_MONS1 (0073CED0): (byte destroy) with destroy 0 and no map at [0x0092202C] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921FEC] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x0092202C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_92202C_CreateOrDestroy_MONS1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0073CED0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0073CED6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0073CEDA push 0xFFFFFFFF
    Push(c, 0x36539Bu);  // 0073CEDC push 0x36539B
    Push(c, c.eax);  // 0073CEE1 push eax
    c.eax = R32(0x92202Cu);  // 0073CEE2 mov eax, [0x0092202C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0073CEE9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0073CEF0 push esi
    if (ua == 0) {  // 0073CEF1 jnz 0x0073CF3E
        if ((c.ecx & 0xFF) != 0) goto loc_0073CF68;  // 0073CEF5 jnz 0x0073CF68
        Push(c, 0x4u);  // 0073CEF7 push 0x04
        Push(c, 0x28u);  // 0073CEF9 push 0x28
        CallAt(c, 0x002FB3D0, 0x0073CF00);  // 0073CEFB call 0x002FB3D0
        c.esi = c.eax;  // 0073CF00 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0073CF02 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0073CF05 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0073CF0B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0073CF13 jz 0x0073CF31
            c.eax = c.esp + 0x14u;  // 0073CF15 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0073CF19 push eax
            c.ecx = c.esp + 0x18u;  // 0073CF1A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0073CF1E push ecx
            c.ecx = c.esi;  // 0073CF1F mov ecx, esi
            CallAt(c, 0x00463180, 0x0073CF26);  // 0073CF21 call 0x00463180
            c.ecx = R32(0x921FECu);  // 0073CF26 mov ecx, [0x00921FEC]
            c.eax = c.esi;  // 0073CF2C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0073CF2E inc ecx
            goto loc_0073CF5D;  // 0073CF2F jmp 0x0073CF5D
        }
        c.ecx = R32(0x921FECu);  // 0073CF31 mov ecx, [0x00921FEC]
        c.esi = 0u;  // 0073CF37 xor esi, esi
        c.eax = c.esi;  // 0073CF39 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0073CF3B inc ecx
        goto loc_0073CF5D;  // 0073CF3C jmp 0x0073CF5D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0073CF68;  // 0073CF40 jz 0x0073CF68
    c.ecx = c.eax;  // 0073CF42 mov ecx, eax
    c.esi = c.eax;  // 0073CF44 mov esi, eax
    CallAt(c, 0x00462500, 0x0073CF4B);  // 0073CF46 call 0x00462500
    Push(c, c.esi);  // 0073CF4B push esi
    CallAt(c, 0x002F5E10, 0x0073CF51);  // 0073CF4C call 0x002F5E10
    c.ecx = R32(0x921FECu);  // 0073CF51 mov ecx, [0x00921FEC]
    c.esp = c.esp + 0x4u;  // 0073CF57 add esp, 0x04
    c.eax = 0u;  // 0073CF5A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0073CF5C dec ecx
loc_0073CF5D:
    W32(0x92202Cu, c.eax);  // 0073CF5D mov [0x0092202C], eax
    W32(0x921FECu, c.ecx);  // 0073CF62 mov [0x00921FEC], ecx
loc_0073CF68:
    c.ecx = R32(c.esp + 0x4u);  // 0073CF68 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0073CF6C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073CF73 pop esi
    c.esp = c.esp + 0xCu;  // 0073CF74 add esp, 0x0C
    return Ret(c);  // 0073CF77 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D2D00) { decomp::BroLvl_mons1_Nop_6D2D00(ctx); }
DECOMP_FUNC(006D2D10) { decomp::BroLvl_mons1_Unwind_ReleaseString8_6D2D10(ctx); }
DECOMP_FUNC(006D2D20) { decomp::BroLvl_mons1_Nop_6D2D20(ctx); }
DECOMP_FUNC(006D2D30) { decomp::BroLvl_mons1_Nop_6D2D30(ctx); }
DECOMP_FUNC(006D2D40) { decomp::BroLvl_mons1_Nop_6D2D40(ctx); }
DECOMP_FUNC(006D2F40) { decomp::BroLvl_mons1_Nop_6D2F40(ctx); }
DECOMP_FUNC(006D2F50) { decomp::BroLvl_mons1_Unwind_ReleaseString8_6D2F50(ctx); }
DECOMP_FUNC(006D6BD0) { decomp::BroLvl_mons1_EntDelete(ctx); }
DECOMP_FUNC(006D6BE0) { decomp::BroLvl_mons1_Nop_6D6BE0(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// BroLvl_mons1_StaticByKey (006D80F0): (ecx key, eax out*, edx value) for the keys 0x3D02BA6A, 0x39402D4E, 0x8EE36DB4 and 0xCE6510D4 (the words at 0x8CB954, 0x8CB948, 0x8CB960, 0x8CB93C): with out, *out and the result set to the word; without, the word set to value and value returned; other keys 0 (the same code as BroLvl_oran_StaticByKey, 0x00468580, of ORAN)
static void BroLvl_mons1_StaticByKey(X86Context& c) {
    if (c.ecx <= 0x6E82942Fu) {  // 006D80F6 jnbe 0x006D815B
        if (c.ecx != 0x6E82942Fu) {  // 006D80F8 jz 0x006D8140
            if (c.ecx != 0x41980071u) {  // 006D8100 jz 0x006D8125
                if (c.ecx != 0x6B7414A2u) goto loc_006D8163;  // 006D8108 jnz 0x006D8163
                if (c.eax != 0) {  // 006D810C jz 0x006D811C
                    c.ecx = R32(0x8CB954u);  // 006D810E mov ecx, [0x008CB954]
                    W32(c.eax, c.ecx);  // 006D8114 mov [eax], ecx
                    c.eax = R32(0x8CB954u);  // 006D8116 mov eax, [0x008CB954]
                    return Ret(c);  // 006D811B ret
                }
                W32(0x8CB954u, c.edx);  // 006D811C mov [0x008CB954], edx
                c.eax = c.edx;  // 006D8122 mov eax, edx
                return Ret(c);  // 006D8124 ret
            }
            if (c.eax != 0) {  // 006D8127 jz 0x006D8137
                c.edx = R32(0x8CB948u);  // 006D8129 mov edx, [0x008CB948]
                W32(c.eax, c.edx);  // 006D812F mov [eax], edx
                c.eax = R32(0x8CB948u);  // 006D8131 mov eax, [0x008CB948]
                return Ret(c);  // 006D8136 ret
            }
            W32(0x8CB948u, c.edx);  // 006D8137 mov [0x008CB948], edx
            c.eax = c.edx;  // 006D813D mov eax, edx
            return Ret(c);  // 006D813F ret
        }
        if (c.eax != 0) {  // 006D8142 jz 0x006D8152
            c.ecx = R32(0x8CB960u);  // 006D8144 mov ecx, [0x008CB960]
            W32(c.eax, c.ecx);  // 006D814A mov [eax], ecx
            c.eax = R32(0x8CB960u);  // 006D814C mov eax, [0x008CB960]
            return Ret(c);  // 006D8151 ret
        }
        W32(0x8CB960u, c.edx);  // 006D8152 mov [0x008CB960], edx
        c.eax = c.edx;  // 006D8158 mov eax, edx
        return Ret(c);  // 006D815A ret
    }
    if (c.ecx == 0x9A0CC000u) goto loc_006D8166;  // 006D8161 jz 0x006D8166
loc_006D8163:
    c.eax = 0u;  // 006D8163 xor eax, eax
    return Ret(c);  // 006D8165 ret
loc_006D8166:
    if (c.eax != 0) {  // 006D8168 jz 0x006D8178
        c.edx = R32(0x8CB93Cu);  // 006D816A mov edx, [0x008CB93C]
        W32(c.eax, c.edx);  // 006D8170 mov [eax], edx
        c.eax = R32(0x8CB93Cu);  // 006D8172 mov eax, [0x008CB93C]
        return Ret(c);  // 006D8177 ret
    }
    W32(0x8CB93Cu, c.edx);  // 006D8178 mov [0x008CB93C], edx
    c.eax = c.edx;  // 006D817E mov eax, edx
    return Ret(c);  // 006D8180 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(006D80F0) { decomp::exact::BroLvl_mons1_StaticByKey(ctx); }
DECOMP_FUNC(006D9CC0) { decomp::BroLvl_mons1_LevelApi_Empty74(ctx); }
DECOMP_FUNC(006D9E80) { decomp::BroLvl_mons1_LevelApi_Empty74_6D9E80(ctx); }
DECOMP_FUNC(006D9E90) { decomp::BroLvl_mons1_LevelApi_BothTrue(ctx); }
DECOMP_FUNC(006DA140) { decomp::BroLvl_mons1_LevelApi_AnimHandle(ctx); }
DECOMP_FUNC(006DA170) { decomp::BroLvl_mons1_Nop_6DA170(ctx); }
DECOMP_FUNC(006DA180) { decomp::BroLvl_mons1_Nop_6DA180(ctx); }
DECOMP_FUNC(006DA1E0) { decomp::BroLvl_mons1_Nop_6DA1E0(ctx); }
DECOMP_FUNC(006DB020) { decomp::BroLvl_mons1_EntDelete_6DB020(ctx); }
DECOMP_FUNC(006DF9C0) { decomp::ScrField_drive_state_MONS1(ctx); }
DECOMP_FUNC(006DFA00) { decomp::BroLvl_mons1_GetEntKey8DC89B75(ctx); }
DECOMP_FUNC(006DFB60) { decomp::ScrField_E0854EEF_MONS1(ctx); }
DECOMP_FUNC(006DFBA0) { decomp::ScrField_E0854EEF_IsDefined_MONS1(ctx); }
DECOMP_FUNC(006DFC00) { decomp::BroLvl_mons1_GetEntKey555635D6(ctx); }
DECOMP_FUNC(006DFC30) { decomp::ScrField_CF1554D2_MONS1(ctx); }
DECOMP_FUNC(006DFC80) { decomp::ScrField_CF1554D2_IsDefined_MONS1(ctx); }
DECOMP_FUNC(006DFDD0) { decomp::ScrField_F866EE80_MONS1(ctx); }
DECOMP_FUNC(006DFE20) { decomp::ScrField_F866EE80_IsDefined_MONS1(ctx); }
DECOMP_FUNC(006DFE80) { decomp::BroLvl_mons1_GetEntKey8D368A8C(ctx); }
DECOMP_FUNC(006DFEB0) { decomp::ScrField_C8CE86D6_MONS1(ctx); }
DECOMP_FUNC(006DFF90) { decomp::ScrField_D4D42A1D_MONS1(ctx); }
DECOMP_FUNC(006DFFE0) { decomp::BroLvl_mons1_EntFlagD4D42A1D(ctx); }
DECOMP_FUNC(006E0040) { decomp::BroLvl_mons1_GetEntKey7F382E03(ctx); }
DECOMP_FUNC(006E0070) { decomp::BroLvl_mons1_InitEntKey434381BD(ctx); }
DECOMP_FUNC(006E00B0) { decomp::BroLvl_mons1_GetEntKey62DA55D6(ctx); }
DECOMP_FUNC(006E00E0) { decomp::ScrField_B8CA1C8C_MONS1(ctx); }
DECOMP_FUNC(006E0120) { decomp::ScrField_4C202FDE_MONS1(ctx); }
DECOMP_FUNC(006E0170) { decomp::ScrField_A58909FB_MONS1(ctx); }
DECOMP_FUNC(006E0240) { decomp::BroLvl_mons1_InitEntKey0D2773E1(ctx); }
DECOMP_FUNC(006E02D0) { decomp::ScrField_CC9734DC_MONS1(ctx); }
DECOMP_FUNC(006E0320) { decomp::ScrField_D50635C7_MONS1(ctx); }
DECOMP_FUNC(006E0370) { decomp::BroLvl_mons1_InitEntKeyFD2768EA(ctx); }
DECOMP_FUNC(006E03B0) { decomp::ScrField_FD2768EA_IsSet_MONS1(ctx); }
DECOMP_FUNC(006E0410) { decomp::ScrField_D5039844_MONS1(ctx); }
DECOMP_FUNC(006E04A0) { decomp::ScrField_2E267BEB_MONS1(ctx); }
DECOMP_FUNC(006E04F0) { decomp::ScrField_2E267BEB_IsDefined_MONS1(ctx); }
DECOMP_FUNC(006E0550) { decomp::BroLvl_mons1_GetEntKey4CDB7271(ctx); }
DECOMP_FUNC(006E05D0) { decomp::BroLvl_mons1_GetEntKey1B231515(ctx); }
DECOMP_FUNC(006E0600) { decomp::ScrField_AC9B3DFB_MONS1(ctx); }
DECOMP_FUNC(006E0640) { decomp::ScrField_AC9B3DFB_IsDefined_MONS1(ctx); }
DECOMP_FUNC(006E06A0) { decomp::BroLvl_mons1_GetEntKey6DCBAFF1(ctx); }
DECOMP_FUNC(006E06D0) { decomp::ScrField_0032BC4B_MONS1(ctx); }
DECOMP_FUNC(006E0720) { decomp::ScrField_0032BC4B_IsDefined_MONS1(ctx); }
DECOMP_FUNC(006E0780) { decomp::BroLvl_mons1_GetEntKeyCF846B4A(ctx); }
DECOMP_FUNC(006E07B0) { decomp::ScrField_5D927CA7_MONS1(ctx); }
DECOMP_FUNC(006E07F0) { decomp::ScrField_7B6F1CB4_MONS1(ctx); }
DECOMP_FUNC(006E0840) { decomp::BroLvl_mons1_GetEntKey9FCB880F(ctx); }
DECOMP_FUNC(006E08C0) { decomp::ScrField_ED4F70C4_MONS1(ctx); }
DECOMP_FUNC(006EEFF0) { decomp::BroLvl_mons1_GetEntKey0001CD93(ctx); }
DECOMP_FUNC(006F31C0) { decomp::BroLvl_mons1_GetEntKey2D315AF3(ctx); }
DECOMP_FUNC(006F31F0) { decomp::BroLvl_mons1_GetEntKey5E241A2A(ctx); }
DECOMP_FUNC(006F3220) { decomp::ScrField_5E241A2A_IsDefined_MONS1(ctx); }
DECOMP_FUNC(006F3290) { decomp::BroLvl_mons1_GetEntKeyC5121AEE(ctx); }
DECOMP_FUNC(006F32C0) { decomp::ScrField_C5121AEE_IsDefined_MONS1(ctx); }
DECOMP_FUNC(00702690) { decomp::BroLvl_mons1_GetEntKeyCBA2ABE2(ctx); }
DECOMP_FUNC(00721CB0) { decomp::BroLvl_mons1_SetVarAccessors(ctx); }
DECOMP_FUNC(007245A0) { decomp::BroLvl_mons1_Shutdown(ctx); }
DECOMP_FUNC(0073A160) { decomp::AeThreadFunctor3_ent_ent_hash_Invoke_MONS1(ctx); }
DECOMP_FUNC(0073A180) { decomp::AeThreadFunctor4_ent_ent_f_f_Invoke_MONS1(ctx); }
DECOMP_FUNC(0073A730) { decomp::AeThreadFunctor4_ent_i_f_f_Invoke_MONS1(ctx); }
DECOMP_FUNC(0073A840) { decomp::AeThreadFunctor3_ent_i_f_Invoke_MONS1(ctx); }
DECOMP_FUNC(0073A940) { decomp::Scr_StartThread_ent_str_str_f_f_b_MONS1(ctx); }
DECOMP_FUNC(0073A9E0) { decomp::Scr_StartThread_ent_str_f_f_MONS1(ctx); }
DECOMP_FUNC(0073AB20) { decomp::Scr_StartThread_ent_str_str_u_u_MONS1(ctx); }
DECOMP_FUNC(0073ABB0) { decomp::Scr_StartThread_ent_str_str_f_f_b_MONS1_73ABB0(ctx); }
DECOMP_FUNC(0073ACE0) { decomp::Scr_StartThread_ent_ent_hash_str_ent_ent_b_MONS1(ctx); }
DECOMP_FUNC(0073AD80) { decomp::Scr_StartThread_ent_str_f_f_MONS1_73AD80(ctx); }
DECOMP_FUNC(0073AE10) { decomp::Scr_StartThread_ent_str_str_u_u_MONS1_73AE10(ctx); }
DECOMP_FUNC(0073AF40) { decomp::Scr_StartThread_ent_str_f_f_MONS1_73AF40(ctx); }
DECOMP_FUNC(0073B060) { decomp::Scr_StartThread_ent_str_str_f_f_b_MONS1_73B060(ctx); }
DECOMP_FUNC(0073B100) { decomp::Scr_StartThread_ent_ent_f_f_MONS1(ctx); }
DECOMP_FUNC(0073B170) { decomp::Scr_StartThread_ent_str_str_u_u_MONS1_73B170(ctx); }
DECOMP_FUNC(0073B200) { decomp::Scr_StartThread_ent_ent_ent_MONS1(ctx); }
DECOMP_FUNC(0073B260) { decomp::AeThreadFunctor_MONS1_DeletingDtor(ctx); }
DECOMP_FUNC(0073B2D0) { decomp::AeThreadFunctor_MONS1_DeletingDtor_73B2D0(ctx); }
DECOMP_FUNC(0073B2F0) { decomp::AeThreadFunctor_MONS1_DeletingDtor_73B2F0(ctx); }
DECOMP_FUNC(0073B380) { decomp::BroLvl_mons1_Dtor_StringC(ctx); }
DECOMP_FUNC(0073B3D0) { decomp::AeThreadFunctor_MONS1_DeletingDtor_73B3D0(ctx); }
DECOMP_FUNC(0073B450) { decomp::AeThreadFunctor_MONS1_DeletingDtor_73B450(ctx); }
DECOMP_FUNC(0073B470) { decomp::AeThreadFunctor_MONS1_DeletingDtor_73B470(ctx); }
DECOMP_FUNC(0073B490) { decomp::AeThreadFunctor_MONS1_Dtor(ctx); }
DECOMP_FUNC(0073B4E0) { decomp::BroLvl_mons1_Dtor_String14(ctx); }
DECOMP_FUNC(0073B530) { decomp::BroLvl_mons1_Dtor_String10(ctx); }
DECOMP_FUNC(0073B580) { decomp::AeThreadFunctor_MONS1_DeletingDtor_73B580(ctx); }
DECOMP_FUNC(0073B5A0) { decomp::AeThreadFunctor_MONS1_DeletingDtor_73B5A0(ctx); }
DECOMP_FUNC(0073B640) { decomp::AeThreadFunctor_MONS1_DeletingDtor_73B640(ctx); }
DECOMP_FUNC(0073B6B0) { decomp::AeThreadFunctor_MONS1_DeletingDtor_73B6B0(ctx); }
DECOMP_FUNC(0073B720) { decomp::AeThreadFunctor_MONS1_DeletingDtor_73B720(ctx); }
DECOMP_FUNC(0073B790) { decomp::AeThreadFunctor_MONS1_DeletingDtor_73B790(ctx); }
DECOMP_FUNC(0073B7B0) { decomp::BroLvl_mons1_SetVtable7F48D4(ctx); }
DECOMP_FUNC(0073B960) { decomp::AeThreadFunctor5_ent_arrvehiclenode_f_f_hash_MONS1_Ctor(ctx); }
DECOMP_FUNC(0073B9E0) { decomp::AeThreadFunctor4_ent_arrent_hash_hash_MONS1_Ctor(ctx); }
DECOMP_FUNC(0073BBD0) { decomp::AeThreadFunctor3_ent_arrent_i_MONS1_Ctor(ctx); }
DECOMP_FUNC(0073BC40) { decomp::AeThreadFunctor_MONS1_Dtor_6(ctx); }
DECOMP_FUNC(0073BC90) { decomp::AeThreadFunctor_MONS1_DeletingDtor_73BC90(ctx); }
DECOMP_FUNC(0073BCB0) { decomp::AeThreadFunctor5_ent_arrvehiclenode_f_f_hash_Invoke_MONS1(ctx); }
DECOMP_FUNC(0073BE20) { decomp::AeThreadFunctor3_ent_arrent_i_Invoke_MONS1(ctx); }
DECOMP_FUNC(0073BE60) { decomp::Scr_StartThread_ent_vec_f_str_f_MONS1(ctx); }
DECOMP_FUNC(0073BEF0) { decomp::Scr_StartThread_ent_vec_f_str_MONS1(ctx); }
DECOMP_FUNC(0073BF80) { decomp::Scr_StartThread_ent_vec_str_MONS1(ctx); }
DECOMP_FUNC(0073C010) { decomp::Scr_StartThread_ent_vec_f_str_f_MONS1_73C010(ctx); }
DECOMP_FUNC(0073C0A0) { decomp::Scr_StartThread_ent_vec_f_str_MONS1_73C0A0(ctx); }
DECOMP_FUNC(0073C130) { decomp::Scr_StartThread_ent_vec_str_MONS1_73C130(ctx); }
DECOMP_FUNC(0073C1C0) { decomp::StaticHashMap_922000_CreateOrDestroy_MONS1(ctx); }
DECOMP_FUNC(0073C270) { decomp::StaticHashMap_922004_CreateOrDestroy_MONS1(ctx); }
DECOMP_FUNC(0073C320) { decomp::StaticHashMap_922008_CreateOrDestroy_MONS1(ctx); }
DECOMP_FUNC(0073C3D0) { decomp::StaticHashMap_92200C_CreateOrDestroy_MONS1(ctx); }
DECOMP_FUNC(0073C480) { decomp::StaticHashMap_922010_CreateOrDestroy_MONS1(ctx); }
DECOMP_FUNC(0073C530) { decomp::StaticHashMap_922014_CreateOrDestroy_MONS1(ctx); }
DECOMP_FUNC(0073C5E0) { decomp::StaticHashMap_922018_CreateOrDestroy_MONS1(ctx); }
DECOMP_FUNC(0073C690) { decomp::StaticHashMap_92201C_CreateOrDestroy_MONS1(ctx); }
DECOMP_FUNC(0073C740) { decomp::StaticHashMap_00922000_SetString_MONS1(ctx); }
DECOMP_FUNC(0073C800) { decomp::StaticHashMap_00922000_Get_MONS1(ctx); }
DECOMP_FUNC(0073C8A0) { decomp::BroLvl_mons1_VarsA_Set(ctx); }
DECOMP_FUNC(0073C8E0) { decomp::BroLvl_mons1_VarsA_Get(ctx); }
DECOMP_FUNC(0073C910) { decomp::BroLvl_mons1_VarsB_SetFloat(ctx); }
DECOMP_FUNC(0073C960) { decomp::BroLvl_mons1_VarsB_GetFloat(ctx); }
DECOMP_FUNC(0073C990) { decomp::BroLvl_mons1_VarsA_Set_73C990(ctx); }
DECOMP_FUNC(0073C9D0) { decomp::BroLvl_mons1_VarsC_Get(ctx); }
DECOMP_FUNC(0073CA00) { decomp::StaticHashMap_00922010_SetString_MONS1(ctx); }
DECOMP_FUNC(0073CAC0) { decomp::StaticHashMap_00922010_Get_MONS1(ctx); }
DECOMP_FUNC(0073CB60) { decomp::BroLvl_mons1_VarsA_Set_73CB60(ctx); }
DECOMP_FUNC(0073CBA0) { decomp::BroLvl_mons1_VarsA_Get_73CBA0(ctx); }
DECOMP_FUNC(0073CBD0) { decomp::BroLvl_mons1_VarsB_SetFloat_73CBD0(ctx); }
DECOMP_FUNC(0073CC20) { decomp::BroLvl_mons1_VarsB_GetFloat_73CC20(ctx); }
DECOMP_FUNC(0073CC50) { decomp::BroLvl_mons1_VarsA_Set_73CC50(ctx); }
DECOMP_FUNC(0073CC90) { decomp::BroLvl_mons1_VarsC_Get_73CC90(ctx); }
DECOMP_FUNC(0073CCC0) { decomp::StaticHashMap_922020_CreateOrDestroy_MONS1(ctx); }
DECOMP_FUNC(0073CD70) { decomp::StaticHashMap_922024_CreateOrDestroy_MONS1(ctx); }
DECOMP_FUNC(0073CE20) { decomp::StaticHashMap_922028_CreateOrDestroy_MONS1(ctx); }
DECOMP_FUNC(0073CED0) { decomp::StaticHashMap_92202C_CreateOrDestroy_MONS1(ctx); }
