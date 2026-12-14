// script / TROINA mission section, agent 1 round 55: the troina level script's functions whose code is the same, instruction
// for instruction, as a PROLOGUE or ORAN function decompiled in rounds 38-48 (only the addresses differ: the section's own
// callees, globals, keys and vtables), drafted by tools/decomp/draft.py and reviewed against the game's listing (each
// line keeps the instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_troina_Nop_6620C0 (006620C0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_troina_Nop_6620C0(X86Context& c) {
    return Ret(c);  // 006620C0 ret
}

// BroLvl_troina_Nop_6620D0 (006620D0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_troina_Nop_6620D0(X86Context& c) {
    return Ret(c);  // 006620D0 ret
}

// BroLvl_troina_Nop_6620E0 (006620E0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_troina_Nop_6620E0(X86Context& c) {
    return Ret(c);  // 006620E0 ret
}

// BroLvl_troina_Nop_6620F0 (006620F0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_troina_Nop_6620F0(X86Context& c) {
    return Ret(c);  // 006620F0 ret
}

// BroLvl_troina_Nop_662100 (00662100): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_troina_Nop_662100(X86Context& c) {
    return Ret(c);  // 00662100 ret
}

// BroLvl_troina_Nop_662110 (00662110): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_troina_Nop_662110(X86Context& c) {
    return Ret(c);  // 00662110 ret
}

// BroLvl_troina_LevelApi_Empty74 (00662150): the level callback at +0x74: a tail jump to BroScr_EmptyFunc_77 (0x124AA0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_troina_LevelApi_Empty74(X86Context& c) {
    return Jump(c, 0x00124AA0);  // 00662150 jmp 0x00124AA0
}

// BroLvl_troina_LevelApi_Empty74_662160 (00662160): the level callback at +0x74: a tail jump to 0x124BC0 (0x124BC0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_troina_LevelApi_Empty74_662160(X86Context& c) {
    return Jump(c, 0x00124BC0);  // 00662160 jmp 0x00124BC0
}

// BroLvl_troina_LevelApi_BothTrue (00662170): the level callback at +0x5C: BroScr_ReturnTrue_2 (0x124BD0) called twice, al 1 when the second answers true (its low byte not 0), else 0 (the same code as BroLvl_prologue_LevelApi_BothTrue, 0x0041B890, of PROLOGUE)
void BroLvl_troina_LevelApi_BothTrue(X86Context& c) {
    CallAt(c, 0x00124BD0, 0x00662175);  // 00662170 call 0x00124BD0
    CallAt(c, 0x00124BD0, 0x0066217A);  // 00662175 call 0x00124BD0
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 0066217C setnz al
    return Ret(c);  // 0066217F ret
}

// BroLvl_troina_LevelApi_IsAnimType (00662180): the level callback at +0x60: (i, a, b) when i is below 12, the script interface's 0x922160 (a, the i-th of "flak88", "flakvierling", ..., "generic_human", ..., b) != 0; else 0 (al) (the same code as BroLvl_prologue_LevelApi_IsAnimType, 0x0041B910, of PROLOGUE)
void BroLvl_troina_LevelApi_IsAnimType(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x30u;  // 00662180 sub esp, 0x30
    c.eax = R32(c.esp + 0x34u);  // 00662183 mov eax, [esp+0x34]
    ua = c.eax; ub = 0xCu;
    W32(c.esp, 0x7F49D4u);  // 0066218A mov dword ptr [esp], 0x7F49D4
    W32(c.esp + 0x4u, 0x7F49C4u);  // 00662191 mov dword ptr [esp+0x04], 0x7F49C4
    W32(c.esp + 0x8u, 0x7F49B0u);  // 00662199 mov dword ptr [esp+0x08], 0x7F49B0
    W32(c.esp + 0xCu, 0x83A894u);  // 006621A1 mov dword ptr [esp+0x0C], 0x83A894
    W32(c.esp + 0x10u, 0x7F49A8u);  // 006621A9 mov dword ptr [esp+0x10], 0x7F49A8
    W32(c.esp + 0x14u, 0x8134B8u);  // 006621B1 mov dword ptr [esp+0x14], 0x8134B8
    W32(c.esp + 0x18u, 0x7F499Cu);  // 006621B9 mov dword ptr [esp+0x18], 0x7F499C
    W32(c.esp + 0x1Cu, 0x7F4970u);  // 006621C1 mov dword ptr [esp+0x1C], 0x7F4970
    W32(c.esp + 0x20u, 0x7F4960u);  // 006621C9 mov dword ptr [esp+0x20], 0x7F4960
    W32(c.esp + 0x24u, 0x7F4954u);  // 006621D1 mov dword ptr [esp+0x24], 0x7F4954
    W32(c.esp + 0x28u, 0x8134A8u);  // 006621D9 mov dword ptr [esp+0x28], 0x8134A8
    W32(c.esp + 0x2Cu, 0x7F4948u);  // 006621E1 mov dword ptr [esp+0x2C], 0x7F4948
    if (int32_t(ua) < int32_t(ub)) {  // 006621E9 jnl 0x0066220B
        c.ecx = R32(c.esp + 0x3Cu);  // 006621EB mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + c.eax * 4);  // 006621EF mov edx, [esp+eax*4]
        c.eax = R32(c.esp + 0x38u);  // 006621F2 mov eax, [esp+0x38]
        Push(c, c.ecx);  // 006621F6 push ecx
        Push(c, c.edx);  // 006621F7 push edx
        Push(c, c.eax);  // 006621F8 push eax
        CallAt(c, R32(0x922160u), 0x006621FF);  // 006621F9 call [0x00922160]
        c.esp = c.esp + 0xCu;  // 006621FF add esp, 0x0C
        SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 00662204 setnz al
        c.esp = c.esp + 0x30u;  // 00662207 add esp, 0x30
        return Ret(c);  // 0066220A ret
    }
    SetLow8(c.eax, 0u);  // 0066220B xor al, al
    c.esp = c.esp + 0x30u;  // 0066220D add esp, 0x30
    return Ret(c);  // 00662210 ret
}

// BroLvl_troina_Nop_662220 (00662220): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_troina_Nop_662220(X86Context& c) {
    return Ret(c);  // 00662220 ret
}

// BroLvl_troina_Nop_662230 (00662230): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_troina_Nop_662230(X86Context& c) {
    return Ret(c);  // 00662230 ret
}

// BroLvl_troina_Nop_662240 (00662240): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_troina_Nop_662240(X86Context& c) {
    return Ret(c);  // 00662240 ret
}

// BroLvl_troina_EntDelete (00668A80): (ent) a tail jump to the script interface's 0x92250C (the entity deleted) (the same code as BroLvl_oran_EntDelete, 0x0046BA90, of ORAN)
void BroLvl_troina_EntDelete(X86Context& c) {
    return Jump(c, R32(0x92250Cu));  // 00668A80 jmp [0x0092250C]
}

// BroLvl_troina_GetEntKey555635D6 (00669D80): (ent) the value of key 0x555635D6 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_troina_GetEntKey555635D6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00669D80 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00669D84 push eax
    CallAt(c, 0x0011DB20, 0x00669D8A);  // 00669D85 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00669D8A add esp, 0x04
    if (c.eax == 0) {  // 00669D8F jnz 0x00669D96
        c.eax = 0x922E94u;  // 00669D91 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 00669D96 push 0x555635D6
    c.ecx = c.eax;  // 00669D9B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00669DA2);  // 00669D9D call 0x00458DA0
    return Ret(c);  // 00669DA2 ret
}

// ScrField_D4D42A1D_TROINA (00669DB0): (ent) key 0xD4D42A1D of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_D4D42A1D_TROINA(X86Context& c) {
    Push(c, c.ecx);  // 00669DB0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00669DB1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00669DB5 push esi
    Push(c, c.eax);  // 00669DB6 push eax
    CallAt(c, 0x0011DB20, 0x00669DBC);  // 00669DB7 call 0x0011DB20
    c.esi = c.eax;  // 00669DBC mov esi, eax
    c.esp = c.esp + 0x4u;  // 00669DBE add esp, 0x04
    if (c.esi == 0) {  // 00669DC3 jnz 0x00669DCA
        c.esi = 0x922E94u;  // 00669DC5 mov esi, 0x922E94
    }
    Push(c, 0xD4D42A1Du);  // 00669DCA push 0xD4D42A1D
    c.ecx = c.esi;  // 00669DCF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00669DD6);  // 00669DD1 call 0x0011DB70
    if (c.eax == 0) {  // 00669DD8 jnz 0x00669DF5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00669DDA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00669DE0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00669DE4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00669DE8 push edx
        Push(c, 0xD4D42A1Du);  // 00669DE9 push 0xD4D42A1D
        c.ecx = c.esi;  // 00669DEE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00669DF5);  // 00669DF0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00669DF5 pop esi
    c.ecx = Pop(c);  // 00669DF6 pop ecx
    return Ret(c);  // 00669DF7 ret
}

// BroLvl_troina_EntFlagD4D42A1D (00669E00): (esi out, ent) *out = whether the entity is valid (the script interface's 0x922214), has a key table (0x11DB20) and the table's entry D4D42A1D (ScriptKeyTable_Find, else the byte at 0x922ED0) is not 0; out returned (the same code as BroLvl_oran_EntFlag6E4EE086, 0x004705B0, of ORAN)
void BroLvl_troina_EntFlagD4D42A1D(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 00669E00 push edi
    c.edi = R32(c.esp + 0x8u);  // 00669E01 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00669E05 push edi
    CallAt(c, R32(0x922214u), 0x00669E0C);  // 00669E06 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00669E0C add esp, 0x04
    if (c.eax != 0) {  // 00669E11 jz 0x00669E20
        Push(c, c.edi);  // 00669E13 push edi
        CallAt(c, 0x0011DB20, 0x00669E19);  // 00669E14 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00669E19 add esp, 0x04
        if (c.eax != 0) goto loc_00669E27;  // 00669E1E jnz 0x00669E27
    }
    W8(c.esi, uint8_t(0x0u));  // 00669E20 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00669E23 mov eax, esi
    c.edi = Pop(c);  // 00669E25 pop edi
    return Ret(c);  // 00669E26 ret
loc_00669E27:
    Push(c, 0xD4D42A1Du);  // 00669E27 push 0xD4D42A1D
    c.ecx = c.eax;  // 00669E2C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00669E33);  // 00669E2E call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00669E35 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 00669E3B jz 0x00669E4A
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00669E3D mov al, byte ptr [eax]
        SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 00669E41 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00669E44 mov byte ptr [esi], al
        c.eax = c.esi;  // 00669E46 mov eax, esi
        c.edi = Pop(c);  // 00669E48 pop edi
        return Ret(c);  // 00669E49 ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 00669E4A mov al, cl
    SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 00669E4E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00669E51 mov byte ptr [esi], al
    c.eax = c.esi;  // 00669E53 mov eax, esi
    c.edi = Pop(c);  // 00669E55 pop edi
    return Ret(c);  // 00669E56 ret
}

// ScrField_4C202FDE_TROINA (00669E60): (ent) key 0x4C202FDE of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_4C202FDE_TROINA(X86Context& c) {
    Push(c, c.ecx);  // 00669E60 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00669E61 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00669E65 push esi
    Push(c, c.eax);  // 00669E66 push eax
    CallAt(c, 0x0011DB20, 0x00669E6C);  // 00669E67 call 0x0011DB20
    c.esi = c.eax;  // 00669E6C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00669E6E add esp, 0x04
    if (c.esi == 0) {  // 00669E73 jnz 0x00669E7A
        c.esi = 0x922E94u;  // 00669E75 mov esi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 00669E7A push 0x4C202FDE
    c.ecx = c.esi;  // 00669E7F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00669E86);  // 00669E81 call 0x0011DB70
    if (c.eax == 0) {  // 00669E88 jnz 0x00669EA5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00669E8A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00669E90 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00669E94 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00669E98 push edx
        Push(c, 0x4C202FDEu);  // 00669E99 push 0x4C202FDE
        c.ecx = c.esi;  // 00669E9E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00669EA5);  // 00669EA0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00669EA5 pop esi
    c.ecx = Pop(c);  // 00669EA6 pop ecx
    return Ret(c);  // 00669EA7 ret
}

// ScrField_CC9734DC_TROINA (00669EB0): (ent) key 0xCC9734DC of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_CC9734DC_TROINA(X86Context& c) {
    Push(c, c.ecx);  // 00669EB0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00669EB1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00669EB5 push esi
    Push(c, c.eax);  // 00669EB6 push eax
    CallAt(c, 0x0011DB20, 0x00669EBC);  // 00669EB7 call 0x0011DB20
    c.esi = c.eax;  // 00669EBC mov esi, eax
    c.esp = c.esp + 0x4u;  // 00669EBE add esp, 0x04
    if (c.esi == 0) {  // 00669EC3 jnz 0x00669ECA
        c.esi = 0x922E94u;  // 00669EC5 mov esi, 0x922E94
    }
    Push(c, 0xCC9734DCu);  // 00669ECA push 0xCC9734DC
    c.ecx = c.esi;  // 00669ECF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00669ED6);  // 00669ED1 call 0x0011DB70
    if (c.eax == 0) {  // 00669ED8 jnz 0x00669EEF
        c.ecx = c.esp + 0x4u;  // 00669EDA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00669EDE push ecx
        Push(c, 0xCC9734DCu);  // 00669EDF push 0xCC9734DC
        c.ecx = c.esi;  // 00669EE4 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 00669EE6 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x00669EEF);  // 00669EEA call 0x00458E10
    }
    c.esi = Pop(c);  // 00669EEF pop esi
    c.ecx = Pop(c);  // 00669EF0 pop ecx
    return Ret(c);  // 00669EF1 ret
}

// ScrField_2E267BEB_TROINA (00669F00): (ent) key 0x2E267BEB of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_2E267BEB_TROINA(X86Context& c) {
    Push(c, c.ecx);  // 00669F00 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00669F01 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00669F05 push esi
    Push(c, c.eax);  // 00669F06 push eax
    CallAt(c, 0x0011DB20, 0x00669F0C);  // 00669F07 call 0x0011DB20
    c.esi = c.eax;  // 00669F0C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00669F0E add esp, 0x04
    if (c.esi == 0) {  // 00669F13 jnz 0x00669F1A
        c.esi = 0x922E94u;  // 00669F15 mov esi, 0x922E94
    }
    Push(c, 0x2E267BEBu);  // 00669F1A push 0x2E267BEB
    c.ecx = c.esi;  // 00669F1F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00669F26);  // 00669F21 call 0x0011DB70
    if (c.eax == 0) {  // 00669F28 jnz 0x00669F3F
        c.ecx = c.esp + 0x4u;  // 00669F2A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00669F2E push ecx
        Push(c, 0x2E267BEBu);  // 00669F2F push 0x2E267BEB
        c.ecx = c.esi;  // 00669F34 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 00669F36 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x00669F3F);  // 00669F3A call 0x00458E10
    }
    c.esi = Pop(c);  // 00669F3F pop esi
    c.ecx = Pop(c);  // 00669F40 pop ecx
    return Ret(c);  // 00669F41 ret
}

// ScrField_2E267BEB_IsDefined_TROINA (00669F50): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x2E267BEB naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_stuka_wing_IsDefined_PROLOGUE, 0x00422C90, of PROLOGUE)
void ScrField_2E267BEB_IsDefined_TROINA(X86Context& c) {
    Push(c, c.edi);  // 00669F50 push edi
    c.edi = R32(c.esp + 0x8u);  // 00669F51 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00669F55 push edi
    CallAt(c, R32(0x922214u), 0x00669F5C);  // 00669F56 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00669F5C add esp, 0x04
    if (c.eax != 0) {  // 00669F61 jz 0x00669F70
        Push(c, c.edi);  // 00669F63 push edi
        CallAt(c, 0x0011DB20, 0x00669F69);  // 00669F64 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00669F69 add esp, 0x04
        if (c.eax != 0) goto loc_00669F77;  // 00669F6E jnz 0x00669F77
    }
    W8(c.esi, uint8_t(0x0u));  // 00669F70 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00669F73 mov eax, esi
    c.edi = Pop(c);  // 00669F75 pop edi
    return Ret(c);  // 00669F76 ret
loc_00669F77:
    Push(c, 0x2E267BEBu);  // 00669F77 push 0x2E267BEB
    c.ecx = c.eax;  // 00669F7C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00669F83);  // 00669F7E call 0x0011DB70
    if (c.eax != 0) {  // 00669F85 jz 0x00669F8B
        c.eax = R32(c.eax);  // 00669F87 mov eax, [eax]
        goto loc_00669F8D;  // 00669F89 jmp 0x00669F8D
    }
    c.eax = 0u;  // 00669F8B xor eax, eax
loc_00669F8D:
    Push(c, c.eax);  // 00669F8D push eax
    CallAt(c, R32(0x922214u), 0x00669F94);  // 00669F8E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00669F94 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 00669F99 setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00669F9C mov byte ptr [esi], al
    c.eax = c.esi;  // 00669F9E mov eax, esi
    c.edi = Pop(c);  // 00669FA0 pop edi
    return Ret(c);  // 00669FA1 ret
}

// BroLvl_troina_GetEntKey1B231515 (00669FB0): (ent) the value of key 0x1B231515 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_troina_GetEntKey1B231515(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00669FB0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00669FB4 push eax
    CallAt(c, 0x0011DB20, 0x00669FBA);  // 00669FB5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00669FBA add esp, 0x04
    if (c.eax == 0) {  // 00669FBF jnz 0x00669FC6
        c.eax = 0x922E94u;  // 00669FC1 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 00669FC6 push 0x1B231515
    c.ecx = c.eax;  // 00669FCB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00669FD2);  // 00669FCD call 0x00458DA0
    return Ret(c);  // 00669FD2 ret
}

// ScrField_0032BC4B_TROINA (00669FE0): (ent) key 0x032BC4B of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_0032BC4B_TROINA(X86Context& c) {
    Push(c, c.ecx);  // 00669FE0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00669FE1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00669FE5 push esi
    Push(c, c.eax);  // 00669FE6 push eax
    CallAt(c, 0x0011DB20, 0x00669FEC);  // 00669FE7 call 0x0011DB20
    c.esi = c.eax;  // 00669FEC mov esi, eax
    c.esp = c.esp + 0x4u;  // 00669FEE add esp, 0x04
    if (c.esi == 0) {  // 00669FF3 jnz 0x00669FFA
        c.esi = 0x922E94u;  // 00669FF5 mov esi, 0x922E94
    }
    Push(c, 0x32BC4Bu);  // 00669FFA push 0x32BC4B
    c.ecx = c.esi;  // 00669FFF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0066A006);  // 0066A001 call 0x0011DB70
    if (c.eax == 0) {  // 0066A008 jnz 0x0066A01F
        c.ecx = c.esp + 0x4u;  // 0066A00A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0066A00E push ecx
        Push(c, 0x32BC4Bu);  // 0066A00F push 0x32BC4B
        c.ecx = c.esi;  // 0066A014 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0066A016 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0066A01F);  // 0066A01A call 0x00458E10
    }
    c.esi = Pop(c);  // 0066A01F pop esi
    c.ecx = Pop(c);  // 0066A020 pop ecx
    return Ret(c);  // 0066A021 ret
}

// ScrField_0032BC4B_IsDefined_TROINA (0066A030): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x032BC4B naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_stuka_wing_IsDefined_PROLOGUE, 0x00422C90, of PROLOGUE)
void ScrField_0032BC4B_IsDefined_TROINA(X86Context& c) {
    Push(c, c.edi);  // 0066A030 push edi
    c.edi = R32(c.esp + 0x8u);  // 0066A031 mov edi, [esp+0x08]
    Push(c, c.edi);  // 0066A035 push edi
    CallAt(c, R32(0x922214u), 0x0066A03C);  // 0066A036 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0066A03C add esp, 0x04
    if (c.eax != 0) {  // 0066A041 jz 0x0066A050
        Push(c, c.edi);  // 0066A043 push edi
        CallAt(c, 0x0011DB20, 0x0066A049);  // 0066A044 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0066A049 add esp, 0x04
        if (c.eax != 0) goto loc_0066A057;  // 0066A04E jnz 0x0066A057
    }
    W8(c.esi, uint8_t(0x0u));  // 0066A050 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0066A053 mov eax, esi
    c.edi = Pop(c);  // 0066A055 pop edi
    return Ret(c);  // 0066A056 ret
loc_0066A057:
    Push(c, 0x32BC4Bu);  // 0066A057 push 0x32BC4B
    c.ecx = c.eax;  // 0066A05C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0066A063);  // 0066A05E call 0x0011DB70
    if (c.eax != 0) {  // 0066A065 jz 0x0066A06B
        c.eax = R32(c.eax);  // 0066A067 mov eax, [eax]
        goto loc_0066A06D;  // 0066A069 jmp 0x0066A06D
    }
    c.eax = 0u;  // 0066A06B xor eax, eax
loc_0066A06D:
    Push(c, c.eax);  // 0066A06D push eax
    CallAt(c, R32(0x922214u), 0x0066A074);  // 0066A06E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0066A074 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0066A079 setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0066A07C mov byte ptr [esi], al
    c.eax = c.esi;  // 0066A07E mov eax, esi
    c.edi = Pop(c);  // 0066A080 pop edi
    return Ret(c);  // 0066A081 ret
}

// ScrField_7B6F1CB4_TROINA (0066A090): (ent) key 0x7B6F1CB4 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_7B6F1CB4_TROINA(X86Context& c) {
    Push(c, c.ecx);  // 0066A090 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0066A091 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0066A095 push esi
    Push(c, c.eax);  // 0066A096 push eax
    CallAt(c, 0x0011DB20, 0x0066A09C);  // 0066A097 call 0x0011DB20
    c.esi = c.eax;  // 0066A09C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0066A09E add esp, 0x04
    if (c.esi == 0) {  // 0066A0A3 jnz 0x0066A0AA
        c.esi = 0x922E94u;  // 0066A0A5 mov esi, 0x922E94
    }
    Push(c, 0x7B6F1CB4u);  // 0066A0AA push 0x7B6F1CB4
    c.ecx = c.esi;  // 0066A0AF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0066A0B6);  // 0066A0B1 call 0x0011DB70
    if (c.eax == 0) {  // 0066A0B8 jnz 0x0066A0D5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0066A0BA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0066A0C0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0066A0C4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0066A0C8 push edx
        Push(c, 0x7B6F1CB4u);  // 0066A0C9 push 0x7B6F1CB4
        c.ecx = c.esi;  // 0066A0CE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0066A0D5);  // 0066A0D0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0066A0D5 pop esi
    c.ecx = Pop(c);  // 0066A0D6 pop ecx
    return Ret(c);  // 0066A0D7 ret
}

// ScrField_ED4F70C4_TROINA (0066A0E0): (ent) key 0xED4F70C4 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_ED4F70C4_TROINA(X86Context& c) {
    Push(c, c.ecx);  // 0066A0E0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0066A0E1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0066A0E5 push esi
    Push(c, c.eax);  // 0066A0E6 push eax
    CallAt(c, 0x0011DB20, 0x0066A0EC);  // 0066A0E7 call 0x0011DB20
    c.esi = c.eax;  // 0066A0EC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0066A0EE add esp, 0x04
    if (c.esi == 0) {  // 0066A0F3 jnz 0x0066A0FA
        c.esi = 0x922E94u;  // 0066A0F5 mov esi, 0x922E94
    }
    Push(c, 0xED4F70C4u);  // 0066A0FA push 0xED4F70C4
    c.ecx = c.esi;  // 0066A0FF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0066A106);  // 0066A101 call 0x0011DB70
    if (c.eax == 0) {  // 0066A108 jnz 0x0066A125
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0066A10A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0066A110 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0066A114 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0066A118 push edx
        Push(c, 0xED4F70C4u);  // 0066A119 push 0xED4F70C4
        c.ecx = c.esi;  // 0066A11E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0066A125);  // 0066A120 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0066A125 pop esi
    c.ecx = Pop(c);  // 0066A126 pop ecx
    return Ret(c);  // 0066A127 ret
}

// BroLvl_troina_LevelApi_AnimHandle (0066A130): the level callback at +0x58: (a, hi, b, lo) the function at 0x669C70 with (a, b, 0, hi << 16 + lo); returns what that returns (the same code as BroLvl_prologue_LevelApi_AnimHandle, 0x0041B9B0, of PROLOGUE)
void BroLvl_troina_LevelApi_AnimHandle(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0066A130 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x10u);  // 0066A134 mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 0066A138 mov ecx, [esp+0x0C]
    c.eax = c.eax << 16u;  // 0066A13C shl eax, 0x10
    c.eax = c.eax + c.edx;  // 0066A13F add eax, edx
    c.edx = R32(c.esp + 0x4u);  // 0066A141 mov edx, [esp+0x04]
    Push(c, c.eax);  // 0066A145 push eax
    Push(c, 0x0u);  // 0066A146 push 0x00
    Push(c, c.ecx);  // 0066A148 push ecx
    Push(c, c.edx);  // 0066A149 push edx
    CallAt(c, 0x00669C70, 0x0066A14F);  // 0066A14A call 0x00669C70
    c.esp = c.esp + 0x10u;  // 0066A14F add esp, 0x10
    return Ret(c);  // 0066A152 ret
}

// BroLvl_troina_GetEntKey5E241A2A (00675A50): (ent) the value of key 0x5E241A2A in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_troina_GetEntKey5E241A2A(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00675A50 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00675A54 push eax
    CallAt(c, 0x0011DB20, 0x00675A5A);  // 00675A55 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00675A5A add esp, 0x04
    if (c.eax == 0) {  // 00675A5F jnz 0x00675A66
        c.eax = 0x922E94u;  // 00675A61 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 00675A66 push 0x5E241A2A
    c.ecx = c.eax;  // 00675A6B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00675A72);  // 00675A6D call 0x0045CD50
    return Ret(c);  // 00675A72 ret
}

// ScrField_5E241A2A_IsDefined_TROINA (00675A80): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x5E241A2A naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_targets_IsDefined_PROLOGUE, 0x00432D30, of PROLOGUE)
void ScrField_5E241A2A_IsDefined_TROINA(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 00675A80 sub esp, 0x0C
    Push(c, c.edi);  // 00675A83 push edi
    c.edi = R32(c.esp + 0x14u);  // 00675A84 mov edi, [esp+0x14]
    Push(c, c.edi);  // 00675A88 push edi
    CallAt(c, R32(0x922214u), 0x00675A8F);  // 00675A89 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00675A8F add esp, 0x04
    if (c.eax != 0) {  // 00675A94 jz 0x00675AA3
        Push(c, c.edi);  // 00675A96 push edi
        CallAt(c, 0x0011DB20, 0x00675A9C);  // 00675A97 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00675A9C add esp, 0x04
        if (c.eax != 0) goto loc_00675AAD;  // 00675AA1 jnz 0x00675AAD
    }
    W8(c.esi, uint8_t(0x0u));  // 00675AA3 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00675AA6 mov eax, esi
    c.edi = Pop(c);  // 00675AA8 pop edi
    c.esp = c.esp + 0xCu;  // 00675AA9 add esp, 0x0C
    return Ret(c);  // 00675AAC ret
loc_00675AAD:
    Push(c, 0x5E241A2Au);  // 00675AAD push 0x5E241A2A
    c.ecx = c.esp + 0x8u;  // 00675AB2 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00675AB6 push ecx
    c.ecx = c.eax;  // 00675AB7 mov ecx, eax
    CallAt(c, 0x0045CD00, 0x00675ABE);  // 00675AB9 call 0x0045CD00
    c.edi = R32(c.eax + 0x4u);  // 00675ABE mov edi, [eax+0x04]
    SetLow8(c.eax, (c.edi != 0) ? 1u : 0u);  // 00675AC3 setnz al
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 00675AC8 mov eax, [esp+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 00675ACC setnz dl
    ua = c.eax;
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00675AD1 mov byte ptr [esi], dl
    if (ua != 0) {  // 00675AD3 jz 0x00675ADE
        Push(c, c.eax);  // 00675AD5 push eax
        CallAt(c, 0x002F5E10, 0x00675ADB);  // 00675AD6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00675ADB add esp, 0x04
    }
    c.eax = c.esi;  // 00675ADE mov eax, esi
    c.edi = Pop(c);  // 00675AE0 pop edi
    c.esp = c.esp + 0xCu;  // 00675AE1 add esp, 0x0C
    return Ret(c);  // 00675AE4 ret
}

// BroLvl_troina_GetEntKeyC5121AEE (00675AF0): (ent) the value of key 0xC5121AEE in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_troina_GetEntKeyC5121AEE(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00675AF0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00675AF4 push eax
    CallAt(c, 0x0011DB20, 0x00675AFA);  // 00675AF5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00675AFA add esp, 0x04
    if (c.eax == 0) {  // 00675AFF jnz 0x00675B06
        c.eax = 0x922E94u;  // 00675B01 mov eax, 0x922E94
    }
    Push(c, 0xC5121AEEu);  // 00675B06 push 0xC5121AEE
    c.ecx = c.eax;  // 00675B0B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00675B12);  // 00675B0D call 0x0045CD50
    return Ret(c);  // 00675B12 ret
}

// ScrField_C5121AEE_IsDefined_TROINA (00675B20): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0xC5121AEE naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_targets_IsDefined_PROLOGUE, 0x00432D30, of PROLOGUE)
void ScrField_C5121AEE_IsDefined_TROINA(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 00675B20 sub esp, 0x0C
    Push(c, c.edi);  // 00675B23 push edi
    c.edi = R32(c.esp + 0x14u);  // 00675B24 mov edi, [esp+0x14]
    Push(c, c.edi);  // 00675B28 push edi
    CallAt(c, R32(0x922214u), 0x00675B2F);  // 00675B29 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00675B2F add esp, 0x04
    if (c.eax != 0) {  // 00675B34 jz 0x00675B43
        Push(c, c.edi);  // 00675B36 push edi
        CallAt(c, 0x0011DB20, 0x00675B3C);  // 00675B37 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00675B3C add esp, 0x04
        if (c.eax != 0) goto loc_00675B4D;  // 00675B41 jnz 0x00675B4D
    }
    W8(c.esi, uint8_t(0x0u));  // 00675B43 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00675B46 mov eax, esi
    c.edi = Pop(c);  // 00675B48 pop edi
    c.esp = c.esp + 0xCu;  // 00675B49 add esp, 0x0C
    return Ret(c);  // 00675B4C ret
loc_00675B4D:
    Push(c, 0xC5121AEEu);  // 00675B4D push 0xC5121AEE
    c.ecx = c.esp + 0x8u;  // 00675B52 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00675B56 push ecx
    c.ecx = c.eax;  // 00675B57 mov ecx, eax
    CallAt(c, 0x0045CD00, 0x00675B5E);  // 00675B59 call 0x0045CD00
    c.edi = R32(c.eax + 0x4u);  // 00675B5E mov edi, [eax+0x04]
    SetLow8(c.eax, (c.edi != 0) ? 1u : 0u);  // 00675B63 setnz al
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 00675B68 mov eax, [esp+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 00675B6C setnz dl
    ua = c.eax;
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00675B71 mov byte ptr [esi], dl
    if (ua != 0) {  // 00675B73 jz 0x00675B7E
        Push(c, c.eax);  // 00675B75 push eax
        CallAt(c, 0x002F5E10, 0x00675B7B);  // 00675B76 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00675B7B add esp, 0x04
    }
    c.eax = c.esi;  // 00675B7E mov eax, esi
    c.edi = Pop(c);  // 00675B80 pop edi
    c.esp = c.esp + 0xCu;  // 00675B81 add esp, 0x0C
    return Ret(c);  // 00675B84 ret
}

// BroLvl_troina_GetEntKeyCBA2ABE2 (00682F80): (ent) the value of key 0xCBA2ABE2 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x4E9B30 (0x4E9B30) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_troina_GetEntKeyCBA2ABE2(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00682F80 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00682F84 push eax
    CallAt(c, 0x0011DB20, 0x00682F8A);  // 00682F85 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00682F8A add esp, 0x04
    if (c.eax == 0) {  // 00682F8F jnz 0x00682F96
        c.eax = 0x922E94u;  // 00682F91 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00682F96 push 0xCBA2ABE2
    c.ecx = c.eax;  // 00682F9B mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00682FA2);  // 00682F9D call 0x004E9B30
    return Ret(c);  // 00682FA2 ret
}

// BroLvl_troina_SetVarAccessors (006861B0): (table) the level variable accessors put in the table's slots +0x14 to +0x50 (0x6916D0 to 0x691C20) (the same code as BroLvl_prologue_SetVarAccessors, 0x004533D0, of PROLOGUE)
void BroLvl_troina_SetVarAccessors(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006861B0 mov eax, [esp+0x04]
    W32(c.eax + 0x14u, 0x6916D0u);  // 006861B4 mov dword ptr [eax+0x14], 0x6916D0
    W32(c.eax + 0x18u, 0x691790u);  // 006861BB mov dword ptr [eax+0x18], 0x691790
    W32(c.eax + 0x1Cu, 0x691830u);  // 006861C2 mov dword ptr [eax+0x1C], 0x691830
    W32(c.eax + 0x20u, 0x691870u);  // 006861C9 mov dword ptr [eax+0x20], 0x691870
    W32(c.eax + 0x24u, 0x6918A0u);  // 006861D0 mov dword ptr [eax+0x24], 0x6918A0
    W32(c.eax + 0x28u, 0x6918F0u);  // 006861D7 mov dword ptr [eax+0x28], 0x6918F0
    W32(c.eax + 0x2Cu, 0x691920u);  // 006861DE mov dword ptr [eax+0x2C], 0x691920
    W32(c.eax + 0x30u, 0x691960u);  // 006861E5 mov dword ptr [eax+0x30], 0x691960
    W32(c.eax + 0x34u, 0x691990u);  // 006861EC mov dword ptr [eax+0x34], 0x691990
    W32(c.eax + 0x38u, 0x691A50u);  // 006861F3 mov dword ptr [eax+0x38], 0x691A50
    W32(c.eax + 0x3Cu, 0x691AF0u);  // 006861FA mov dword ptr [eax+0x3C], 0x691AF0
    W32(c.eax + 0x40u, 0x691B30u);  // 00686201 mov dword ptr [eax+0x40], 0x691B30
    W32(c.eax + 0x44u, 0x691B60u);  // 00686208 mov dword ptr [eax+0x44], 0x691B60
    W32(c.eax + 0x48u, 0x691BB0u);  // 0068620F mov dword ptr [eax+0x48], 0x691BB0
    W32(c.eax + 0x4Cu, 0x691BE0u);  // 00686216 mov dword ptr [eax+0x4C], 0x691BE0
    W32(c.eax + 0x50u, 0x691C20u);  // 0068621D mov dword ptr [eax+0x50], 0x691C20
    return Ret(c);  // 00686224 ret
}

// BroLvl_troina_Shutdown (00686BE0): the objects at 0x921F54 and 0x921F58, when there are any, deleted (their deleting destructor, flag 1); the words 0x921F4C, 0x921F50, 0x921F54, 0x921F58, 0x922EE0, 0x922EE4, 0x922EF8 and 0x922EFC cleared; the twelve static hash maps destroyed (the section's StaticHashMap_..._CreateOrDestroy_TROINA functions with 1) (the same code as BroLvl_oran_Shutdown, 0x004A6E10, of ORAN)
void BroLvl_troina_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x921F54u);  // 00686BE0 mov ecx, [0x00921F54]
    Push(c, c.esi);  // 00686BE6 push esi
    c.esi = 0u;  // 00686BE7 xor esi, esi
    if (c.ecx != c.esi) {  // 00686BEB jz 0x00686BF3
        c.eax = R32(c.ecx);  // 00686BED mov eax, [ecx]
        Push(c, 0x1u);  // 00686BEF push 0x01
        CallAt(c, R32(c.eax), 0x00686BF3);  // 00686BF1 call [eax]
    }
    c.ecx = R32(0x921F58u);  // 00686BF3 mov ecx, [0x00921F58]
    ua = c.ecx; ub = c.esi;
    W32(0x921F54u, c.esi);  // 00686BFB mov [0x00921F54], esi
    W32(0x921F4Cu, c.esi);  // 00686C01 mov [0x00921F4C], esi
    W32(0x922EF8u, c.esi);  // 00686C07 mov [0x00922EF8], esi
    W32(0x922EE0u, c.esi);  // 00686C0D mov [0x00922EE0], esi
    if (ua != ub) {  // 00686C13 jz 0x00686C1B
        c.edx = R32(c.ecx);  // 00686C15 mov edx, [ecx]
        Push(c, 0x1u);  // 00686C17 push 0x01
        CallAt(c, R32(c.edx), 0x00686C1B);  // 00686C19 call [edx]
    }
    Push(c, 0x1u);  // 00686C1B push 0x01
    W32(0x921F58u, c.esi);  // 00686C1D mov [0x00921F58], esi
    W32(0x921F50u, c.esi);  // 00686C23 mov [0x00921F50], esi
    W32(0x922EFCu, c.esi);  // 00686C29 mov [0x00922EFC], esi
    W32(0x922EE4u, c.esi);  // 00686C2F mov [0x00922EE4], esi
    CallAt(c, 0x00691150, 0x00686C3A);  // 00686C35 call 0x00691150
    Push(c, 0x1u);  // 00686C3A push 0x01
    CallAt(c, 0x00691C50, 0x00686C41);  // 00686C3C call 0x00691C50
    Push(c, 0x1u);  // 00686C41 push 0x01
    CallAt(c, 0x00691D00, 0x00686C48);  // 00686C43 call 0x00691D00
    Push(c, 0x1u);  // 00686C48 push 0x01
    CallAt(c, 0x00691200, 0x00686C4F);  // 00686C4A call 0x00691200
    Push(c, 0x1u);  // 00686C4F push 0x01
    CallAt(c, 0x006912B0, 0x00686C56);  // 00686C51 call 0x006912B0
    Push(c, 0x1u);  // 00686C56 push 0x01
    CallAt(c, 0x00691360, 0x00686C5D);  // 00686C58 call 0x00691360
    Push(c, 0x1u);  // 00686C5D push 0x01
    CallAt(c, 0x00691410, 0x00686C64);  // 00686C5F call 0x00691410
    Push(c, 0x1u);  // 00686C64 push 0x01
    CallAt(c, 0x00691DB0, 0x00686C6B);  // 00686C66 call 0x00691DB0
    Push(c, 0x1u);  // 00686C6B push 0x01
    CallAt(c, 0x006914C0, 0x00686C72);  // 00686C6D call 0x006914C0
    Push(c, 0x1u);  // 00686C72 push 0x01
    CallAt(c, 0x00691E60, 0x00686C79);  // 00686C74 call 0x00691E60
    Push(c, 0x1u);  // 00686C79 push 0x01
    CallAt(c, 0x00691570, 0x00686C80);  // 00686C7B call 0x00691570
    Push(c, 0x1u);  // 00686C80 push 0x01
    CallAt(c, 0x00691620, 0x00686C87);  // 00686C82 call 0x00691620
    c.esp = c.esp + 0x30u;  // 00686C87 add esp, 0x30
    c.esi = Pop(c);  // 00686C8A pop esi
    return Ret(c);  // 00686C8B ret
}

// BroLvl_troina_DistantFlakFxOnLevel (00686C90): the function at 0x686A60 with the level object's +4 word (read through address 0 when the level object is 0, as the game does) (the same code as BroLvl_prologue_DistantFlakFxOnLevel, 0x00448F80, of PROLOGUE)
void BroLvl_troina_DistantFlakFxOnLevel(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00686C90 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00686C97 jz 0x00686CAA
        c.eax = c.eax + 0x4u;  // 00686C99 add eax, 0x04
        c.eax = R32(c.eax);  // 00686C9C mov eax, [eax]
        Push(c, c.ecx);  // 00686C9E push ecx
        c.ecx = c.esp;  // 00686C9F mov ecx, esp
        W32(c.ecx, c.eax);  // 00686CA1 mov [ecx], eax
        CallAt(c, 0x00686A60, 0x00686CA8);  // 00686CA3 call 0x00686A60
        c.ecx = Pop(c);  // 00686CA8 pop ecx
        return Ret(c);  // 00686CA9 ret
    }
    c.eax = 0u;  // 00686CAA xor eax, eax
    c.eax = R32(c.eax);  // 00686CAC mov eax, [eax]
    Push(c, c.ecx);  // 00686CAE push ecx
    c.ecx = c.esp;  // 00686CAF mov ecx, esp
    W32(c.ecx, c.eax);  // 00686CB1 mov [ecx], eax
    CallAt(c, 0x00686A60, 0x00686CB8);  // 00686CB3 call 0x00686A60
    c.ecx = Pop(c);  // 00686CB8 pop ecx
    return Ret(c);  // 00686CB9 ret
}

// BroLvl_troina_DistantFlakFxOnLevel_686CC0 (00686CC0): the function at 0x686A60 with the level object's +4 word (read through address 0 when the level object is 0, as the game does) (the same code as BroLvl_prologue_DistantFlakFxOnLevel, 0x00448F80, of PROLOGUE)
void BroLvl_troina_DistantFlakFxOnLevel_686CC0(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00686CC0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00686CC7 jz 0x00686CDA
        c.eax = c.eax + 0x4u;  // 00686CC9 add eax, 0x04
        c.eax = R32(c.eax);  // 00686CCC mov eax, [eax]
        Push(c, c.ecx);  // 00686CCE push ecx
        c.ecx = c.esp;  // 00686CCF mov ecx, esp
        W32(c.ecx, c.eax);  // 00686CD1 mov [ecx], eax
        CallAt(c, 0x00686A60, 0x00686CD8);  // 00686CD3 call 0x00686A60
        c.ecx = Pop(c);  // 00686CD8 pop ecx
        return Ret(c);  // 00686CD9 ret
    }
    c.eax = 0u;  // 00686CDA xor eax, eax
    c.eax = R32(c.eax);  // 00686CDC mov eax, [eax]
    Push(c, c.ecx);  // 00686CDE push ecx
    c.ecx = c.esp;  // 00686CDF mov ecx, esp
    W32(c.ecx, c.eax);  // 00686CE1 mov [ecx], eax
    CallAt(c, 0x00686A60, 0x00686CE8);  // 00686CE3 call 0x00686A60
    c.ecx = Pop(c);  // 00686CE8 pop ecx
    return Ret(c);  // 00686CE9 ret
}

// BroLvl_troina_DistantFlakFxOnLevel_689370 (00689370): the function at 0x689240 with the level object's +4 word (read through address 0 when the level object is 0, as the game does) (the same code as BroLvl_prologue_DistantFlakFxOnLevel, 0x00448F80, of PROLOGUE)
void BroLvl_troina_DistantFlakFxOnLevel_689370(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00689370 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00689377 jz 0x0068938A
        c.eax = c.eax + 0x4u;  // 00689379 add eax, 0x04
        c.eax = R32(c.eax);  // 0068937C mov eax, [eax]
        Push(c, c.ecx);  // 0068937E push ecx
        c.ecx = c.esp;  // 0068937F mov ecx, esp
        W32(c.ecx, c.eax);  // 00689381 mov [ecx], eax
        CallAt(c, 0x00689240, 0x00689388);  // 00689383 call 0x00689240
        c.ecx = Pop(c);  // 00689388 pop ecx
        return Ret(c);  // 00689389 ret
    }
    c.eax = 0u;  // 0068938A xor eax, eax
    c.eax = R32(c.eax);  // 0068938C mov eax, [eax]
    Push(c, c.ecx);  // 0068938E push ecx
    c.ecx = c.esp;  // 0068938F mov ecx, esp
    W32(c.ecx, c.eax);  // 00689391 mov [ecx], eax
    CallAt(c, 0x00689240, 0x00689398);  // 00689393 call 0x00689240
    c.ecx = Pop(c);  // 00689398 pop ecx
    return Ret(c);  // 00689399 ret
}

// BroLvl_troina_DistantFlakFxOnLevel_6893A0 (006893A0): the function at 0x689240 with the level object's +4 word (read through address 0 when the level object is 0, as the game does) (the same code as BroLvl_prologue_DistantFlakFxOnLevel, 0x00448F80, of PROLOGUE)
void BroLvl_troina_DistantFlakFxOnLevel_6893A0(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006893A0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006893A7 jz 0x006893BA
        c.eax = c.eax + 0x4u;  // 006893A9 add eax, 0x04
        c.eax = R32(c.eax);  // 006893AC mov eax, [eax]
        Push(c, c.ecx);  // 006893AE push ecx
        c.ecx = c.esp;  // 006893AF mov ecx, esp
        W32(c.ecx, c.eax);  // 006893B1 mov [ecx], eax
        CallAt(c, 0x00689240, 0x006893B8);  // 006893B3 call 0x00689240
        c.ecx = Pop(c);  // 006893B8 pop ecx
        return Ret(c);  // 006893B9 ret
    }
    c.eax = 0u;  // 006893BA xor eax, eax
    c.eax = R32(c.eax);  // 006893BC mov eax, [eax]
    Push(c, c.ecx);  // 006893BE push ecx
    c.ecx = c.esp;  // 006893BF mov ecx, esp
    W32(c.ecx, c.eax);  // 006893C1 mov [ecx], eax
    CallAt(c, 0x00689240, 0x006893C8);  // 006893C3 call 0x00689240
    c.ecx = Pop(c);  // 006893C8 pop ecx
    return Ret(c);  // 006893C9 ret
}

// BroLvl_troina_DistantFlakFxOnLevel_68DE50 (0068DE50): the function at 0x68DD90 with the level object's +4 word (read through address 0 when the level object is 0, as the game does) (the same code as BroLvl_prologue_DistantFlakFxOnLevel, 0x00448F80, of PROLOGUE)
void BroLvl_troina_DistantFlakFxOnLevel_68DE50(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 0068DE50 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0068DE57 jz 0x0068DE6A
        c.eax = c.eax + 0x4u;  // 0068DE59 add eax, 0x04
        c.eax = R32(c.eax);  // 0068DE5C mov eax, [eax]
        Push(c, c.ecx);  // 0068DE5E push ecx
        c.ecx = c.esp;  // 0068DE5F mov ecx, esp
        W32(c.ecx, c.eax);  // 0068DE61 mov [ecx], eax
        CallAt(c, 0x0068DD90, 0x0068DE68);  // 0068DE63 call 0x0068DD90
        c.ecx = Pop(c);  // 0068DE68 pop ecx
        return Ret(c);  // 0068DE69 ret
    }
    c.eax = 0u;  // 0068DE6A xor eax, eax
    c.eax = R32(c.eax);  // 0068DE6C mov eax, [eax]
    Push(c, c.ecx);  // 0068DE6E push ecx
    c.ecx = c.esp;  // 0068DE6F mov ecx, esp
    W32(c.ecx, c.eax);  // 0068DE71 mov [ecx], eax
    CallAt(c, 0x0068DD90, 0x0068DE78);  // 0068DE73 call 0x0068DD90
    c.ecx = Pop(c);  // 0068DE78 pop ecx
    return Ret(c);  // 0068DE79 ret
}

// AeThreadFunctor4_ent_vec_vec_f_Invoke_TROINA (00690730): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor4_ent_vec_vec_f_Invoke, 0x00459D20, of PROLOGUE)
void AeThreadFunctor4_ent_vec_vec_f_Invoke_TROINA(X86Context& c) {
    c.eax = R32(c.ecx + 0x24u);  // 00690730 mov eax, [ecx+0x24]
    Push(c, c.esi);  // 00690733 push esi
    Push(c, c.eax);  // 00690734 push eax
    c.edx = c.ecx + 0x18u;  // 00690735 lea edx, [ecx+0x18]
    c.esi = R32(c.edx);  // 00690738 mov esi, [edx]
    c.esp = c.esp - 0xCu;  // 0069073A sub esp, 0x0C
    c.eax = c.esp;  // 0069073D mov eax, esp
    W32(c.eax, c.esi);  // 0069073F mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 00690741 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 00690744 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 00690747 mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 0069074A mov [eax+0x08], edx
    c.eax = c.ecx + 0xCu;  // 0069074D lea eax, [ecx+0x0C]
    c.esi = R32(c.eax);  // 00690750 mov esi, [eax]
    c.esp = c.esp - 0xCu;  // 00690752 sub esp, 0x0C
    c.edx = c.esp;  // 00690755 mov edx, esp
    W32(c.edx, c.esi);  // 00690757 mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 00690759 mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0069075C mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 0069075F mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 00690762 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x8u);  // 00690765 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 00690768 push ecx
    c.eax = c.esp;  // 00690769 mov eax, esp
    W32(c.eax, c.edx);  // 0069076B mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00690770);  // 0069076D call [ecx+0x04]
    c.esp = c.esp + 0x20u;  // 00690770 add esp, 0x20
    c.esi = Pop(c);  // 00690773 pop esi
    return Ret(c);  // 00690774 ret
}

// Scr_StartThread_ent_vec_vec_f_TROINA (00690B90): (ent, body, arguments...) a thread functor (vtable 0x8134CC) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_vec_vec_f_PROLOGUE, 0x0045B670, of PROLOGUE)
void Scr_StartThread_ent_vec_vec_f_TROINA(X86Context& c) {
    Push(c, 0x28u);  // 00690B90 push 0x28
    CallAt(c, R32(0x922928u), 0x00690B98);  // 00690B92 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 00690B98 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00690B9C add esp, 0x04
    if (c.eax != 0) {  // 00690BA1 jz 0x00690BF0
        c.edx = R32(c.esp + 0x14u);  // 00690BA3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 00690BA7 mov [eax+0x04], edx
        Push(c, c.esi);  // 00690BAA push esi
        c.esi = R32(c.esp + 0x20u);  // 00690BAB mov esi, [esp+0x20]
        W32(c.eax, 0x8134CCu);  // 00690BAF mov dword ptr [eax], 0x8134CC
        W32(c.eax + 0x8u, c.ecx);  // 00690BB5 mov [eax+0x08], ecx
        Push(c, c.edi);  // 00690BB8 push edi
        c.edi = R32(c.esi);  // 00690BB9 mov edi, [esi]
        c.edx = c.eax + 0xCu;  // 00690BBB lea edx, [eax+0x0C]
        W32(c.edx, c.edi);  // 00690BBE mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 00690BC0 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 00690BC3 mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 00690BC6 mov esi, [esi+0x08]
        W32(c.edx + 0x8u, c.esi);  // 00690BC9 mov [edx+0x08], esi
        c.esi = R32(c.esp + 0x28u);  // 00690BCC mov esi, [esp+0x28]
        c.edi = R32(c.esi);  // 00690BD0 mov edi, [esi]
        c.edx = c.eax + 0x18u;  // 00690BD2 lea edx, [eax+0x18]
        W32(c.edx, c.edi);  // 00690BD5 mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 00690BD7 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 00690BDA mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 00690BDD mov esi, [esi+0x08]
        W32(c.edx + 0x8u, c.esi);  // 00690BE0 mov [edx+0x08], esi
        c.edx = R32(c.esp + 0x2Cu);  // 00690BE3 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 00690BE7 mov edx, [edx]
        c.edi = Pop(c);  // 00690BE9 pop edi
        W32(c.eax + 0x24u, c.edx);  // 00690BEA mov [eax+0x24], edx
        c.esi = Pop(c);  // 00690BED pop esi
        goto loc_00690BF2;  // 00690BEE jmp 0x00690BF2
    }
    c.eax = 0u;  // 00690BF0 xor eax, eax
loc_00690BF2:
    c.edx = R32(c.esp + 0x4u);  // 00690BF2 mov edx, [esp+0x04]
    Push(c, c.edx);  // 00690BF6 push edx
    c.edx = R32(c.esp + 0xCu);  // 00690BF7 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 00690BFB push eax
    c.eax = R32(c.esp + 0x18u);  // 00690BFC mov eax, [esp+0x18]
    Push(c, c.ecx);  // 00690C00 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 00690C01 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 00690C05 push eax
    Push(c, c.ecx);  // 00690C06 push ecx
    Push(c, c.edx);  // 00690C07 push edx
    CallAt(c, R32(0x92216Cu), 0x00690C0E);  // 00690C08 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00690C0E add esp, 0x18
    return Ret(c);  // 00690C11 ret
}

// Scr_StartThread_ent_str_str_u_u_TROINA (00690C90): a script functor (entity, string, string, word, word) made with memory from the script interface's 0x922928 (0x6907A0; none when it gives none) and started through 0x92216C with the other arguments; in an SEH frame (the same code as Scr_StartThread_ent_str_str_u_u_ORAN, 0x004B0A50, of ORAN)
void Scr_StartThread_ent_str_str_u_u_TROINA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00690C90 push 0xFFFFFFFF
    Push(c, 0x35B4DBu);  // 00690C92 push 0x35B4DB
    c.eax = R32(c.fs_base);  // 00690C97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00690C9D push eax
    W32(c.fs_base, c.esp);  // 00690C9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00690CA5 push ecx
    Push(c, 0x1Cu);  // 00690CA6 push 0x1C
    CallAt(c, R32(0x922928u), 0x00690CAE);  // 00690CA8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00690CAE add esp, 0x04
    W32(c.esp, c.eax);  // 00690CB1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00690CB6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00690CBE jz 0x00690CE7
        c.ecx = R32(c.esp + 0x38u);  // 00690CC0 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 00690CC4 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 00690CC8 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 00690CC9 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 00690CCD push edx
        c.edx = R32(c.esp + 0x34u);  // 00690CCE mov edx, [esp+0x34]
        Push(c, c.ecx);  // 00690CD2 push ecx
        Push(c, c.edx);  // 00690CD3 push edx
        c.edx = R32(c.esp + 0x34u);  // 00690CD4 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 00690CD8 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 00690CDC push ecx
        Push(c, c.edx);  // 00690CDD push edx
        c.ecx = c.eax;  // 00690CDE mov ecx, eax
        CallAt(c, 0x006907A0, 0x00690CE5);  // 00690CE0 call 0x006907A0
        goto loc_00690CE9;  // 00690CE5 jmp 0x00690CE9
    }
    c.eax = 0u;  // 00690CE7 xor eax, eax
loc_00690CE9:
    c.ecx = R32(c.esp + 0x14u);  // 00690CE9 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 00690CED mov edx, [esp+0x28]
    Push(c, c.ecx);  // 00690CF1 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00690CF2 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 00690CF6 push eax
    c.eax = R32(c.esp + 0x28u);  // 00690CF7 mov eax, [esp+0x28]
    Push(c, c.edx);  // 00690CFB push edx
    c.edx = R32(c.esp + 0x24u);  // 00690CFC mov edx, [esp+0x24]
    Push(c, c.eax);  // 00690D00 push eax
    Push(c, c.ecx);  // 00690D01 push ecx
    Push(c, c.edx);  // 00690D02 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00690D03 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x00690D11);  // 00690D0B call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00690D11 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00690D15 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00690D1C add esp, 0x28
    return Ret(c);  // 00690D1F ret
}

// Scr_StartThread_ent_str_str_u_u_TROINA_690D20 (00690D20): a script functor (entity, string, string, word, word) made with memory from the script interface's 0x922928 (0x690860; none when it gives none) and started through 0x92216C with the other arguments; in an SEH frame (the same code as Scr_StartThread_ent_str_str_u_u_ORAN, 0x004B0A50, of ORAN)
void Scr_StartThread_ent_str_str_u_u_TROINA_690D20(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00690D20 push 0xFFFFFFFF
    Push(c, 0x35B4DBu);  // 00690D22 push 0x35B4DB
    c.eax = R32(c.fs_base);  // 00690D27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00690D2D push eax
    W32(c.fs_base, c.esp);  // 00690D2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00690D35 push ecx
    Push(c, 0x1Cu);  // 00690D36 push 0x1C
    CallAt(c, R32(0x922928u), 0x00690D3E);  // 00690D38 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00690D3E add esp, 0x04
    W32(c.esp, c.eax);  // 00690D41 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00690D46 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00690D4E jz 0x00690D77
        c.ecx = R32(c.esp + 0x38u);  // 00690D50 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 00690D54 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 00690D58 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 00690D59 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 00690D5D push edx
        c.edx = R32(c.esp + 0x34u);  // 00690D5E mov edx, [esp+0x34]
        Push(c, c.ecx);  // 00690D62 push ecx
        Push(c, c.edx);  // 00690D63 push edx
        c.edx = R32(c.esp + 0x34u);  // 00690D64 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 00690D68 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 00690D6C push ecx
        Push(c, c.edx);  // 00690D6D push edx
        c.ecx = c.eax;  // 00690D6E mov ecx, eax
        CallAt(c, 0x00690860, 0x00690D75);  // 00690D70 call 0x00690860
        goto loc_00690D79;  // 00690D75 jmp 0x00690D79
    }
    c.eax = 0u;  // 00690D77 xor eax, eax
loc_00690D79:
    c.ecx = R32(c.esp + 0x14u);  // 00690D79 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 00690D7D mov edx, [esp+0x28]
    Push(c, c.ecx);  // 00690D81 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00690D82 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 00690D86 push eax
    c.eax = R32(c.esp + 0x28u);  // 00690D87 mov eax, [esp+0x28]
    Push(c, c.edx);  // 00690D8B push edx
    c.edx = R32(c.esp + 0x24u);  // 00690D8C mov edx, [esp+0x24]
    Push(c, c.eax);  // 00690D90 push eax
    Push(c, c.ecx);  // 00690D91 push ecx
    Push(c, c.edx);  // 00690D92 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00690D93 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x00690DA1);  // 00690D9B call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00690DA1 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00690DA5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00690DAC add esp, 0x28
    return Ret(c);  // 00690DAF ret
}

// Scr_StartThread_ent_str_str_u_u_TROINA_690DB0 (00690DB0): a script functor (entity, string, string, word, word) made with memory from the script interface's 0x922928 (0x690960; none when it gives none) and started through 0x92216C with the other arguments; in an SEH frame (the same code as Scr_StartThread_ent_str_str_u_u_ORAN, 0x004B0A50, of ORAN)
void Scr_StartThread_ent_str_str_u_u_TROINA_690DB0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00690DB0 push 0xFFFFFFFF
    Push(c, 0x35B4DBu);  // 00690DB2 push 0x35B4DB
    c.eax = R32(c.fs_base);  // 00690DB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00690DBD push eax
    W32(c.fs_base, c.esp);  // 00690DBE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00690DC5 push ecx
    Push(c, 0x1Cu);  // 00690DC6 push 0x1C
    CallAt(c, R32(0x922928u), 0x00690DCE);  // 00690DC8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00690DCE add esp, 0x04
    W32(c.esp, c.eax);  // 00690DD1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00690DD6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00690DDE jz 0x00690E07
        c.ecx = R32(c.esp + 0x38u);  // 00690DE0 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 00690DE4 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 00690DE8 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 00690DE9 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 00690DED push edx
        c.edx = R32(c.esp + 0x34u);  // 00690DEE mov edx, [esp+0x34]
        Push(c, c.ecx);  // 00690DF2 push ecx
        Push(c, c.edx);  // 00690DF3 push edx
        c.edx = R32(c.esp + 0x34u);  // 00690DF4 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 00690DF8 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 00690DFC push ecx
        Push(c, c.edx);  // 00690DFD push edx
        c.ecx = c.eax;  // 00690DFE mov ecx, eax
        CallAt(c, 0x00690960, 0x00690E05);  // 00690E00 call 0x00690960
        goto loc_00690E09;  // 00690E05 jmp 0x00690E09
    }
    c.eax = 0u;  // 00690E07 xor eax, eax
loc_00690E09:
    c.ecx = R32(c.esp + 0x14u);  // 00690E09 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 00690E0D mov edx, [esp+0x28]
    Push(c, c.ecx);  // 00690E11 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00690E12 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 00690E16 push eax
    c.eax = R32(c.esp + 0x28u);  // 00690E17 mov eax, [esp+0x28]
    Push(c, c.edx);  // 00690E1B push edx
    c.edx = R32(c.esp + 0x24u);  // 00690E1C mov edx, [esp+0x24]
    Push(c, c.eax);  // 00690E20 push eax
    Push(c, c.ecx);  // 00690E21 push ecx
    Push(c, c.edx);  // 00690E22 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00690E23 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x00690E31);  // 00690E2B call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00690E31 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00690E35 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00690E3C add esp, 0x28
    return Ret(c);  // 00690E3F ret
}

// Scr_StartThread_ent_str_str_u_u_TROINA_690EC0 (00690EC0): a script functor (entity, string, string, word, word) made with memory from the script interface's 0x922928 (0x690AC0; none when it gives none) and started through 0x92216C with the other arguments; in an SEH frame (the same code as Scr_StartThread_ent_str_str_u_u_ORAN, 0x004B0A50, of ORAN)
void Scr_StartThread_ent_str_str_u_u_TROINA_690EC0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00690EC0 push 0xFFFFFFFF
    Push(c, 0x35B4DBu);  // 00690EC2 push 0x35B4DB
    c.eax = R32(c.fs_base);  // 00690EC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00690ECD push eax
    W32(c.fs_base, c.esp);  // 00690ECE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00690ED5 push ecx
    Push(c, 0x1Cu);  // 00690ED6 push 0x1C
    CallAt(c, R32(0x922928u), 0x00690EDE);  // 00690ED8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00690EDE add esp, 0x04
    W32(c.esp, c.eax);  // 00690EE1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00690EE6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00690EEE jz 0x00690F17
        c.ecx = R32(c.esp + 0x38u);  // 00690EF0 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 00690EF4 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 00690EF8 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 00690EF9 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 00690EFD push edx
        c.edx = R32(c.esp + 0x34u);  // 00690EFE mov edx, [esp+0x34]
        Push(c, c.ecx);  // 00690F02 push ecx
        Push(c, c.edx);  // 00690F03 push edx
        c.edx = R32(c.esp + 0x34u);  // 00690F04 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 00690F08 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 00690F0C push ecx
        Push(c, c.edx);  // 00690F0D push edx
        c.ecx = c.eax;  // 00690F0E mov ecx, eax
        CallAt(c, 0x00690AC0, 0x00690F15);  // 00690F10 call 0x00690AC0
        goto loc_00690F19;  // 00690F15 jmp 0x00690F19
    }
    c.eax = 0u;  // 00690F17 xor eax, eax
loc_00690F19:
    c.ecx = R32(c.esp + 0x14u);  // 00690F19 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 00690F1D mov edx, [esp+0x28]
    Push(c, c.ecx);  // 00690F21 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00690F22 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 00690F26 push eax
    c.eax = R32(c.esp + 0x28u);  // 00690F27 mov eax, [esp+0x28]
    Push(c, c.edx);  // 00690F2B push edx
    c.edx = R32(c.esp + 0x24u);  // 00690F2C mov edx, [esp+0x24]
    Push(c, c.eax);  // 00690F30 push eax
    Push(c, c.ecx);  // 00690F31 push ecx
    Push(c, c.edx);  // 00690F32 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00690F33 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x00690F41);  // 00690F3B call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00690F41 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00690F45 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00690F4C add esp, 0x28
    return Ret(c);  // 00690F4F ret
}

// AeThreadFunctor_TROINA_DeletingDtor (00690F50): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_TROINA_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 00690F50 push esi
    c.esi = c.ecx;  // 00690F51 mov esi, ecx
    CallAt(c, 0x00690F70, 0x00690F58);  // 00690F53 call 0x00690F70
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00690F5D jz 0x00690F69
        Push(c, c.esi);  // 00690F5F push esi
        CallAt(c, R32(0x92292Cu), 0x00690F66);  // 00690F60 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 00690F66 add esp, 0x04
    }
    c.eax = c.esi;  // 00690F69 mov eax, esi
    c.esi = Pop(c);  // 00690F6B pop esi
    return Ret(c, 0x4);  // 00690F6C ret 0x04
}

// BroLvl_troina_SetVtable7F48D4 (00690F70): (ecx object) its vtable set to 0x7F48D4 (the same code as BroLvl_prologue_SetVtable7F48C4, 0x00458FC0, of PROLOGUE)
void BroLvl_troina_SetVtable7F48D4(X86Context& c) {
    W32(c.ecx, 0x7F48D4u);  // 00690F70 mov dword ptr [ecx], 0x7F48D4
    return Ret(c);  // 00690F76 ret
}

// AeThreadFunctor_TROINA_DeletingDtor_690F80 (00690F80): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_TROINA_DeletingDtor_690F80(X86Context& c) {
    Push(c, c.esi);  // 00690F80 push esi
    c.esi = c.ecx;  // 00690F81 mov esi, ecx
    CallAt(c, 0x00690FA0, 0x00690F88);  // 00690F83 call 0x00690FA0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00690F8D jz 0x00690F99
        Push(c, c.esi);  // 00690F8F push esi
        CallAt(c, R32(0x92292Cu), 0x00690F96);  // 00690F90 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 00690F96 add esp, 0x04
    }
    c.eax = c.esi;  // 00690F99 mov eax, esi
    c.esi = Pop(c);  // 00690F9B pop esi
    return Ret(c, 0x4);  // 00690F9C ret 0x04
}

// BroLvl_troina_Dtor_String10 (00690FA0): (ecx object) the script string at +0x10 released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_String10, 0x0045C060, of PROLOGUE)
void BroLvl_troina_Dtor_String10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00690FA0 push 0xFFFFFFFF
    Push(c, 0x35B548u);  // 00690FA2 push 0x35B548
    c.eax = R32(c.fs_base);  // 00690FA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00690FAD push eax
    W32(c.fs_base, c.esp);  // 00690FAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00690FB5 push ecx
    Push(c, c.esi);  // 00690FB6 push esi
    c.esi = c.ecx;  // 00690FB7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00690FB9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x10u;  // 00690FBD lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0x0u);  // 00690FC0 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x00690FCD);  // 00690FC8 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00690FCD mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 00690FD1 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 00690FD7 pop esi
    W32(c.fs_base, c.ecx);  // 00690FD8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00690FDF add esp, 0x10
    return Ret(c);  // 00690FE2 ret
}

// AeThreadFunctor_TROINA_DeletingDtor_690FF0 (00690FF0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_TROINA_DeletingDtor_690FF0(X86Context& c) {
    Push(c, c.esi);  // 00690FF0 push esi
    c.esi = c.ecx;  // 00690FF1 mov esi, ecx
    CallAt(c, 0x00691010, 0x00690FF8);  // 00690FF3 call 0x00691010
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00690FFD jz 0x00691009
        Push(c, c.esi);  // 00690FFF push esi
        CallAt(c, R32(0x92292Cu), 0x00691006);  // 00691000 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 00691006 add esp, 0x04
    }
    c.eax = c.esi;  // 00691009 mov eax, esi
    c.esi = Pop(c);  // 0069100B pop esi
    return Ret(c, 0x4);  // 0069100C ret 0x04
}

// AeThreadFunctor_TROINA_DeletingDtor_691060 (00691060): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_TROINA_DeletingDtor_691060(X86Context& c) {
    Push(c, c.esi);  // 00691060 push esi
    c.esi = c.ecx;  // 00691061 mov esi, ecx
    CallAt(c, 0x00691080, 0x00691068);  // 00691063 call 0x00691080
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0069106D jz 0x00691079
        Push(c, c.esi);  // 0069106F push esi
        CallAt(c, R32(0x92292Cu), 0x00691076);  // 00691070 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 00691076 add esp, 0x04
    }
    c.eax = c.esi;  // 00691079 mov eax, esi
    c.esi = Pop(c);  // 0069107B pop esi
    return Ret(c, 0x4);  // 0069107C ret 0x04
}

// AeThreadFunctor_TROINA_DeletingDtor_6910E0 (006910E0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_TROINA_DeletingDtor_6910E0(X86Context& c) {
    Push(c, c.esi);  // 006910E0 push esi
    c.esi = c.ecx;  // 006910E1 mov esi, ecx
    CallAt(c, 0x00691100, 0x006910E8);  // 006910E3 call 0x00691100
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 006910ED jz 0x006910F9
        Push(c, c.esi);  // 006910EF push esi
        CallAt(c, R32(0x92292Cu), 0x006910F6);  // 006910F0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 006910F6 add esp, 0x04
    }
    c.eax = c.esi;  // 006910F9 mov eax, esi
    c.esi = Pop(c);  // 006910FB pop esi
    return Ret(c, 0x4);  // 006910FC ret 0x04
}

// BroLvl_troina_Dtor_String18 (00691100): (ecx object) the script string at +0x18 released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_String18, 0x0045C0D0, of PROLOGUE)
void BroLvl_troina_Dtor_String18(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00691100 push 0xFFFFFFFF
    Push(c, 0x35B548u);  // 00691102 push 0x35B548
    c.eax = R32(c.fs_base);  // 00691107 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069110D push eax
    W32(c.fs_base, c.esp);  // 0069110E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00691115 push ecx
    Push(c, c.esi);  // 00691116 push esi
    c.esi = c.ecx;  // 00691117 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00691119 mov [esp+0x04], esi
    c.ecx = c.esi + 0x18u;  // 0069111D lea ecx, [esi+0x18]
    W32(c.esp + 0x10u, 0x0u);  // 00691120 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0069112D);  // 00691128 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0069112D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 00691131 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 00691137 pop esi
    W32(c.fs_base, c.ecx);  // 00691138 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0069113F add esp, 0x10
    return Ret(c);  // 00691142 ret
}

// StaticHashMap_921F64_CreateOrDestroy_TROINA (00691150): (byte destroy) with destroy 0 and no map at [0x00921F64] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921F5C] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921F64] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F64_CreateOrDestroy_TROINA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00691150 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00691156 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0069115A push 0xFFFFFFFF
    Push(c, 0x35B56Bu);  // 0069115C push 0x35B56B
    Push(c, c.eax);  // 00691161 push eax
    c.eax = R32(0x921F64u);  // 00691162 mov eax, [0x00921F64]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00691169 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00691170 push esi
    if (ua == 0) {  // 00691171 jnz 0x006911BE
        if ((c.ecx & 0xFF) != 0) goto loc_006911E8;  // 00691175 jnz 0x006911E8
        Push(c, 0x4u);  // 00691177 push 0x04
        Push(c, 0x28u);  // 00691179 push 0x28
        CallAt(c, 0x002FB3D0, 0x00691180);  // 0069117B call 0x002FB3D0
        c.esi = c.eax;  // 00691180 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00691182 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00691185 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0069118B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00691193 jz 0x006911B1
            c.eax = c.esp + 0x14u;  // 00691195 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00691199 push eax
            c.ecx = c.esp + 0x18u;  // 0069119A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0069119E push ecx
            c.ecx = c.esi;  // 0069119F mov ecx, esi
            CallAt(c, 0x00461FE0, 0x006911A6);  // 006911A1 call 0x00461FE0
            c.ecx = R32(0x921F5Cu);  // 006911A6 mov ecx, [0x00921F5C]
            c.eax = c.esi;  // 006911AC mov eax, esi
            c.ecx = c.ecx + 1u;  // 006911AE inc ecx
            goto loc_006911DD;  // 006911AF jmp 0x006911DD
        }
        c.ecx = R32(0x921F5Cu);  // 006911B1 mov ecx, [0x00921F5C]
        c.esi = 0u;  // 006911B7 xor esi, esi
        c.eax = c.esi;  // 006911B9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006911BB inc ecx
        goto loc_006911DD;  // 006911BC jmp 0x006911DD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006911E8;  // 006911C0 jz 0x006911E8
    c.ecx = c.eax;  // 006911C2 mov ecx, eax
    c.esi = c.eax;  // 006911C4 mov esi, eax
    CallAt(c, 0x00461DB0, 0x006911CB);  // 006911C6 call 0x00461DB0
    Push(c, c.esi);  // 006911CB push esi
    CallAt(c, 0x002F5E10, 0x006911D1);  // 006911CC call 0x002F5E10
    c.ecx = R32(0x921F5Cu);  // 006911D1 mov ecx, [0x00921F5C]
    c.esp = c.esp + 0x4u;  // 006911D7 add esp, 0x04
    c.eax = 0u;  // 006911DA xor eax, eax
    c.ecx = c.ecx - 1u;  // 006911DC dec ecx
loc_006911DD:
    W32(0x921F64u, c.eax);  // 006911DD mov [0x00921F64], eax
    W32(0x921F5Cu, c.ecx);  // 006911E2 mov [0x00921F5C], ecx
loc_006911E8:
    c.ecx = R32(c.esp + 0x4u);  // 006911E8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006911EC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006911F3 pop esi
    c.esp = c.esp + 0xCu;  // 006911F4 add esp, 0x0C
    return Ret(c);  // 006911F7 ret
}

// StaticHashMap_921F68_CreateOrDestroy_TROINA (00691200): (byte destroy) with destroy 0 and no map at [0x00921F68] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921F5C] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00921F68] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F68_CreateOrDestroy_TROINA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00691200 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00691206 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0069120A push 0xFFFFFFFF
    Push(c, 0x35B56Bu);  // 0069120C push 0x35B56B
    Push(c, c.eax);  // 00691211 push eax
    c.eax = R32(0x921F68u);  // 00691212 mov eax, [0x00921F68]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00691219 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00691220 push esi
    if (ua == 0) {  // 00691221 jnz 0x0069126E
        if ((c.ecx & 0xFF) != 0) goto loc_00691298;  // 00691225 jnz 0x00691298
        Push(c, 0x4u);  // 00691227 push 0x04
        Push(c, 0x28u);  // 00691229 push 0x28
        CallAt(c, 0x002FB3D0, 0x00691230);  // 0069122B call 0x002FB3D0
        c.esi = c.eax;  // 00691230 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00691232 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00691235 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0069123B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00691243 jz 0x00691261
            c.eax = c.esp + 0x14u;  // 00691245 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00691249 push eax
            c.ecx = c.esp + 0x18u;  // 0069124A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0069124E push ecx
            c.ecx = c.esi;  // 0069124F mov ecx, esi
            CallAt(c, 0x00462060, 0x00691256);  // 00691251 call 0x00462060
            c.ecx = R32(0x921F5Cu);  // 00691256 mov ecx, [0x00921F5C]
            c.eax = c.esi;  // 0069125C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0069125E inc ecx
            goto loc_0069128D;  // 0069125F jmp 0x0069128D
        }
        c.ecx = R32(0x921F5Cu);  // 00691261 mov ecx, [0x00921F5C]
        c.esi = 0u;  // 00691267 xor esi, esi
        c.eax = c.esi;  // 00691269 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0069126B inc ecx
        goto loc_0069128D;  // 0069126C jmp 0x0069128D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00691298;  // 00691270 jz 0x00691298
    c.ecx = c.eax;  // 00691272 mov ecx, eax
    c.esi = c.eax;  // 00691274 mov esi, eax
    CallAt(c, 0x00461E20, 0x0069127B);  // 00691276 call 0x00461E20
    Push(c, c.esi);  // 0069127B push esi
    CallAt(c, 0x002F5E10, 0x00691281);  // 0069127C call 0x002F5E10
    c.ecx = R32(0x921F5Cu);  // 00691281 mov ecx, [0x00921F5C]
    c.esp = c.esp + 0x4u;  // 00691287 add esp, 0x04
    c.eax = 0u;  // 0069128A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0069128C dec ecx
loc_0069128D:
    W32(0x921F68u, c.eax);  // 0069128D mov [0x00921F68], eax
    W32(0x921F5Cu, c.ecx);  // 00691292 mov [0x00921F5C], ecx
loc_00691298:
    c.ecx = R32(c.esp + 0x4u);  // 00691298 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0069129C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006912A3 pop esi
    c.esp = c.esp + 0xCu;  // 006912A4 add esp, 0x0C
    return Ret(c);  // 006912A7 ret
}

// StaticHashMap_921F6C_CreateOrDestroy_TROINA (006912B0): (byte destroy) with destroy 0 and no map at [0x00921F6C] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921F5C] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00921F6C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F6C_CreateOrDestroy_TROINA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006912B0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 006912B6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 006912BA push 0xFFFFFFFF
    Push(c, 0x35B56Bu);  // 006912BC push 0x35B56B
    Push(c, c.eax);  // 006912C1 push eax
    c.eax = R32(0x921F6Cu);  // 006912C2 mov eax, [0x00921F6C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006912C9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006912D0 push esi
    if (ua == 0) {  // 006912D1 jnz 0x0069131E
        if ((c.ecx & 0xFF) != 0) goto loc_00691348;  // 006912D5 jnz 0x00691348
        Push(c, 0x4u);  // 006912D7 push 0x04
        Push(c, 0x28u);  // 006912D9 push 0x28
        CallAt(c, 0x002FB3D0, 0x006912E0);  // 006912DB call 0x002FB3D0
        c.esi = c.eax;  // 006912E0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006912E2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006912E5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006912EB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006912F3 jz 0x00691311
            c.eax = c.esp + 0x14u;  // 006912F5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006912F9 push eax
            c.ecx = c.esp + 0x18u;  // 006912FA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006912FE push ecx
            c.ecx = c.esi;  // 006912FF mov ecx, esi
            CallAt(c, 0x004620E0, 0x00691306);  // 00691301 call 0x004620E0
            c.ecx = R32(0x921F5Cu);  // 00691306 mov ecx, [0x00921F5C]
            c.eax = c.esi;  // 0069130C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0069130E inc ecx
            goto loc_0069133D;  // 0069130F jmp 0x0069133D
        }
        c.ecx = R32(0x921F5Cu);  // 00691311 mov ecx, [0x00921F5C]
        c.esi = 0u;  // 00691317 xor esi, esi
        c.eax = c.esi;  // 00691319 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0069131B inc ecx
        goto loc_0069133D;  // 0069131C jmp 0x0069133D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00691348;  // 00691320 jz 0x00691348
    c.ecx = c.eax;  // 00691322 mov ecx, eax
    c.esi = c.eax;  // 00691324 mov esi, eax
    CallAt(c, 0x00461E90, 0x0069132B);  // 00691326 call 0x00461E90
    Push(c, c.esi);  // 0069132B push esi
    CallAt(c, 0x002F5E10, 0x00691331);  // 0069132C call 0x002F5E10
    c.ecx = R32(0x921F5Cu);  // 00691331 mov ecx, [0x00921F5C]
    c.esp = c.esp + 0x4u;  // 00691337 add esp, 0x04
    c.eax = 0u;  // 0069133A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0069133C dec ecx
loc_0069133D:
    W32(0x921F6Cu, c.eax);  // 0069133D mov [0x00921F6C], eax
    W32(0x921F5Cu, c.ecx);  // 00691342 mov [0x00921F5C], ecx
loc_00691348:
    c.ecx = R32(c.esp + 0x4u);  // 00691348 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0069134C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00691353 pop esi
    c.esp = c.esp + 0xCu;  // 00691354 add esp, 0x0C
    return Ret(c);  // 00691357 ret
}

// StaticHashMap_921F70_CreateOrDestroy_TROINA (00691360): (byte destroy) with destroy 0 and no map at [0x00921F70] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462160) and stored there, the live count [0x921F5C] raised; with destroy set and a map there: it is destroyed (0x461F00), freed (0x2F5E10), [0x00921F70] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F70_CreateOrDestroy_TROINA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00691360 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00691366 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0069136A push 0xFFFFFFFF
    Push(c, 0x35B56Bu);  // 0069136C push 0x35B56B
    Push(c, c.eax);  // 00691371 push eax
    c.eax = R32(0x921F70u);  // 00691372 mov eax, [0x00921F70]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00691379 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00691380 push esi
    if (ua == 0) {  // 00691381 jnz 0x006913CE
        if ((c.ecx & 0xFF) != 0) goto loc_006913F8;  // 00691385 jnz 0x006913F8
        Push(c, 0x4u);  // 00691387 push 0x04
        Push(c, 0x28u);  // 00691389 push 0x28
        CallAt(c, 0x002FB3D0, 0x00691390);  // 0069138B call 0x002FB3D0
        c.esi = c.eax;  // 00691390 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00691392 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00691395 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0069139B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006913A3 jz 0x006913C1
            c.eax = c.esp + 0x14u;  // 006913A5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006913A9 push eax
            c.ecx = c.esp + 0x18u;  // 006913AA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006913AE push ecx
            c.ecx = c.esi;  // 006913AF mov ecx, esi
            CallAt(c, 0x00462160, 0x006913B6);  // 006913B1 call 0x00462160
            c.ecx = R32(0x921F5Cu);  // 006913B6 mov ecx, [0x00921F5C]
            c.eax = c.esi;  // 006913BC mov eax, esi
            c.ecx = c.ecx + 1u;  // 006913BE inc ecx
            goto loc_006913ED;  // 006913BF jmp 0x006913ED
        }
        c.ecx = R32(0x921F5Cu);  // 006913C1 mov ecx, [0x00921F5C]
        c.esi = 0u;  // 006913C7 xor esi, esi
        c.eax = c.esi;  // 006913C9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006913CB inc ecx
        goto loc_006913ED;  // 006913CC jmp 0x006913ED
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006913F8;  // 006913D0 jz 0x006913F8
    c.ecx = c.eax;  // 006913D2 mov ecx, eax
    c.esi = c.eax;  // 006913D4 mov esi, eax
    CallAt(c, 0x00461F00, 0x006913DB);  // 006913D6 call 0x00461F00
    Push(c, c.esi);  // 006913DB push esi
    CallAt(c, 0x002F5E10, 0x006913E1);  // 006913DC call 0x002F5E10
    c.ecx = R32(0x921F5Cu);  // 006913E1 mov ecx, [0x00921F5C]
    c.esp = c.esp + 0x4u;  // 006913E7 add esp, 0x04
    c.eax = 0u;  // 006913EA xor eax, eax
    c.ecx = c.ecx - 1u;  // 006913EC dec ecx
loc_006913ED:
    W32(0x921F70u, c.eax);  // 006913ED mov [0x00921F70], eax
    W32(0x921F5Cu, c.ecx);  // 006913F2 mov [0x00921F5C], ecx
loc_006913F8:
    c.ecx = R32(c.esp + 0x4u);  // 006913F8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006913FC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00691403 pop esi
    c.esp = c.esp + 0xCu;  // 00691404 add esp, 0x0C
    return Ret(c);  // 00691407 ret
}

// StaticHashMap_921F74_CreateOrDestroy_TROINA (00691410): (byte destroy) with destroy 0 and no map at [0x00921F74] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921F5C] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921F74] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F74_CreateOrDestroy_TROINA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00691410 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00691416 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0069141A push 0xFFFFFFFF
    Push(c, 0x35B56Bu);  // 0069141C push 0x35B56B
    Push(c, c.eax);  // 00691421 push eax
    c.eax = R32(0x921F74u);  // 00691422 mov eax, [0x00921F74]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00691429 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00691430 push esi
    if (ua == 0) {  // 00691431 jnz 0x0069147E
        if ((c.ecx & 0xFF) != 0) goto loc_006914A8;  // 00691435 jnz 0x006914A8
        Push(c, 0x4u);  // 00691437 push 0x04
        Push(c, 0x28u);  // 00691439 push 0x28
        CallAt(c, 0x002FB3D0, 0x00691440);  // 0069143B call 0x002FB3D0
        c.esi = c.eax;  // 00691440 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00691442 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00691445 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0069144B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00691453 jz 0x00691471
            c.eax = c.esp + 0x14u;  // 00691455 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00691459 push eax
            c.ecx = c.esp + 0x18u;  // 0069145A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0069145E push ecx
            c.ecx = c.esi;  // 0069145F mov ecx, esi
            CallAt(c, 0x00461FE0, 0x00691466);  // 00691461 call 0x00461FE0
            c.ecx = R32(0x921F5Cu);  // 00691466 mov ecx, [0x00921F5C]
            c.eax = c.esi;  // 0069146C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0069146E inc ecx
            goto loc_0069149D;  // 0069146F jmp 0x0069149D
        }
        c.ecx = R32(0x921F5Cu);  // 00691471 mov ecx, [0x00921F5C]
        c.esi = 0u;  // 00691477 xor esi, esi
        c.eax = c.esi;  // 00691479 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0069147B inc ecx
        goto loc_0069149D;  // 0069147C jmp 0x0069149D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006914A8;  // 00691480 jz 0x006914A8
    c.ecx = c.eax;  // 00691482 mov ecx, eax
    c.esi = c.eax;  // 00691484 mov esi, eax
    CallAt(c, 0x00461DB0, 0x0069148B);  // 00691486 call 0x00461DB0
    Push(c, c.esi);  // 0069148B push esi
    CallAt(c, 0x002F5E10, 0x00691491);  // 0069148C call 0x002F5E10
    c.ecx = R32(0x921F5Cu);  // 00691491 mov ecx, [0x00921F5C]
    c.esp = c.esp + 0x4u;  // 00691497 add esp, 0x04
    c.eax = 0u;  // 0069149A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0069149C dec ecx
loc_0069149D:
    W32(0x921F74u, c.eax);  // 0069149D mov [0x00921F74], eax
    W32(0x921F5Cu, c.ecx);  // 006914A2 mov [0x00921F5C], ecx
loc_006914A8:
    c.ecx = R32(c.esp + 0x4u);  // 006914A8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006914AC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006914B3 pop esi
    c.esp = c.esp + 0xCu;  // 006914B4 add esp, 0x0C
    return Ret(c);  // 006914B7 ret
}

// StaticHashMap_921F78_CreateOrDestroy_TROINA (006914C0): (byte destroy) with destroy 0 and no map at [0x00921F78] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921F5C] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00921F78] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F78_CreateOrDestroy_TROINA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006914C0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 006914C6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 006914CA push 0xFFFFFFFF
    Push(c, 0x35B56Bu);  // 006914CC push 0x35B56B
    Push(c, c.eax);  // 006914D1 push eax
    c.eax = R32(0x921F78u);  // 006914D2 mov eax, [0x00921F78]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006914D9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006914E0 push esi
    if (ua == 0) {  // 006914E1 jnz 0x0069152E
        if ((c.ecx & 0xFF) != 0) goto loc_00691558;  // 006914E5 jnz 0x00691558
        Push(c, 0x4u);  // 006914E7 push 0x04
        Push(c, 0x28u);  // 006914E9 push 0x28
        CallAt(c, 0x002FB3D0, 0x006914F0);  // 006914EB call 0x002FB3D0
        c.esi = c.eax;  // 006914F0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006914F2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006914F5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006914FB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00691503 jz 0x00691521
            c.eax = c.esp + 0x14u;  // 00691505 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00691509 push eax
            c.ecx = c.esp + 0x18u;  // 0069150A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0069150E push ecx
            c.ecx = c.esi;  // 0069150F mov ecx, esi
            CallAt(c, 0x00462060, 0x00691516);  // 00691511 call 0x00462060
            c.ecx = R32(0x921F5Cu);  // 00691516 mov ecx, [0x00921F5C]
            c.eax = c.esi;  // 0069151C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0069151E inc ecx
            goto loc_0069154D;  // 0069151F jmp 0x0069154D
        }
        c.ecx = R32(0x921F5Cu);  // 00691521 mov ecx, [0x00921F5C]
        c.esi = 0u;  // 00691527 xor esi, esi
        c.eax = c.esi;  // 00691529 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0069152B inc ecx
        goto loc_0069154D;  // 0069152C jmp 0x0069154D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00691558;  // 00691530 jz 0x00691558
    c.ecx = c.eax;  // 00691532 mov ecx, eax
    c.esi = c.eax;  // 00691534 mov esi, eax
    CallAt(c, 0x00461E20, 0x0069153B);  // 00691536 call 0x00461E20
    Push(c, c.esi);  // 0069153B push esi
    CallAt(c, 0x002F5E10, 0x00691541);  // 0069153C call 0x002F5E10
    c.ecx = R32(0x921F5Cu);  // 00691541 mov ecx, [0x00921F5C]
    c.esp = c.esp + 0x4u;  // 00691547 add esp, 0x04
    c.eax = 0u;  // 0069154A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0069154C dec ecx
loc_0069154D:
    W32(0x921F78u, c.eax);  // 0069154D mov [0x00921F78], eax
    W32(0x921F5Cu, c.ecx);  // 00691552 mov [0x00921F5C], ecx
loc_00691558:
    c.ecx = R32(c.esp + 0x4u);  // 00691558 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0069155C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00691563 pop esi
    c.esp = c.esp + 0xCu;  // 00691564 add esp, 0x0C
    return Ret(c);  // 00691567 ret
}

// StaticHashMap_921F7C_CreateOrDestroy_TROINA (00691570): (byte destroy) with destroy 0 and no map at [0x00921F7C] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921F5C] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00921F7C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F7C_CreateOrDestroy_TROINA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00691570 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00691576 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0069157A push 0xFFFFFFFF
    Push(c, 0x35B56Bu);  // 0069157C push 0x35B56B
    Push(c, c.eax);  // 00691581 push eax
    c.eax = R32(0x921F7Cu);  // 00691582 mov eax, [0x00921F7C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00691589 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00691590 push esi
    if (ua == 0) {  // 00691591 jnz 0x006915DE
        if ((c.ecx & 0xFF) != 0) goto loc_00691608;  // 00691595 jnz 0x00691608
        Push(c, 0x4u);  // 00691597 push 0x04
        Push(c, 0x28u);  // 00691599 push 0x28
        CallAt(c, 0x002FB3D0, 0x006915A0);  // 0069159B call 0x002FB3D0
        c.esi = c.eax;  // 006915A0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006915A2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006915A5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006915AB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006915B3 jz 0x006915D1
            c.eax = c.esp + 0x14u;  // 006915B5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006915B9 push eax
            c.ecx = c.esp + 0x18u;  // 006915BA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006915BE push ecx
            c.ecx = c.esi;  // 006915BF mov ecx, esi
            CallAt(c, 0x004620E0, 0x006915C6);  // 006915C1 call 0x004620E0
            c.ecx = R32(0x921F5Cu);  // 006915C6 mov ecx, [0x00921F5C]
            c.eax = c.esi;  // 006915CC mov eax, esi
            c.ecx = c.ecx + 1u;  // 006915CE inc ecx
            goto loc_006915FD;  // 006915CF jmp 0x006915FD
        }
        c.ecx = R32(0x921F5Cu);  // 006915D1 mov ecx, [0x00921F5C]
        c.esi = 0u;  // 006915D7 xor esi, esi
        c.eax = c.esi;  // 006915D9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006915DB inc ecx
        goto loc_006915FD;  // 006915DC jmp 0x006915FD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00691608;  // 006915E0 jz 0x00691608
    c.ecx = c.eax;  // 006915E2 mov ecx, eax
    c.esi = c.eax;  // 006915E4 mov esi, eax
    CallAt(c, 0x00461E90, 0x006915EB);  // 006915E6 call 0x00461E90
    Push(c, c.esi);  // 006915EB push esi
    CallAt(c, 0x002F5E10, 0x006915F1);  // 006915EC call 0x002F5E10
    c.ecx = R32(0x921F5Cu);  // 006915F1 mov ecx, [0x00921F5C]
    c.esp = c.esp + 0x4u;  // 006915F7 add esp, 0x04
    c.eax = 0u;  // 006915FA xor eax, eax
    c.ecx = c.ecx - 1u;  // 006915FC dec ecx
loc_006915FD:
    W32(0x921F7Cu, c.eax);  // 006915FD mov [0x00921F7C], eax
    W32(0x921F5Cu, c.ecx);  // 00691602 mov [0x00921F5C], ecx
loc_00691608:
    c.ecx = R32(c.esp + 0x4u);  // 00691608 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0069160C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00691613 pop esi
    c.esp = c.esp + 0xCu;  // 00691614 add esp, 0x0C
    return Ret(c);  // 00691617 ret
}

// StaticHashMap_921F80_CreateOrDestroy_TROINA (00691620): (byte destroy) with destroy 0 and no map at [0x00921F80] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4621E0) and stored there, the live count [0x921F5C] raised; with destroy set and a map there: it is destroyed (0x461F70), freed (0x2F5E10), [0x00921F80] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F80_CreateOrDestroy_TROINA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00691620 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00691626 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0069162A push 0xFFFFFFFF
    Push(c, 0x35B56Bu);  // 0069162C push 0x35B56B
    Push(c, c.eax);  // 00691631 push eax
    c.eax = R32(0x921F80u);  // 00691632 mov eax, [0x00921F80]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00691639 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00691640 push esi
    if (ua == 0) {  // 00691641 jnz 0x0069168E
        if ((c.ecx & 0xFF) != 0) goto loc_006916B8;  // 00691645 jnz 0x006916B8
        Push(c, 0x4u);  // 00691647 push 0x04
        Push(c, 0x28u);  // 00691649 push 0x28
        CallAt(c, 0x002FB3D0, 0x00691650);  // 0069164B call 0x002FB3D0
        c.esi = c.eax;  // 00691650 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00691652 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00691655 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0069165B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00691663 jz 0x00691681
            c.eax = c.esp + 0x14u;  // 00691665 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00691669 push eax
            c.ecx = c.esp + 0x18u;  // 0069166A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0069166E push ecx
            c.ecx = c.esi;  // 0069166F mov ecx, esi
            CallAt(c, 0x004621E0, 0x00691676);  // 00691671 call 0x004621E0
            c.ecx = R32(0x921F5Cu);  // 00691676 mov ecx, [0x00921F5C]
            c.eax = c.esi;  // 0069167C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0069167E inc ecx
            goto loc_006916AD;  // 0069167F jmp 0x006916AD
        }
        c.ecx = R32(0x921F5Cu);  // 00691681 mov ecx, [0x00921F5C]
        c.esi = 0u;  // 00691687 xor esi, esi
        c.eax = c.esi;  // 00691689 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0069168B inc ecx
        goto loc_006916AD;  // 0069168C jmp 0x006916AD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006916B8;  // 00691690 jz 0x006916B8
    c.ecx = c.eax;  // 00691692 mov ecx, eax
    c.esi = c.eax;  // 00691694 mov esi, eax
    CallAt(c, 0x00461F70, 0x0069169B);  // 00691696 call 0x00461F70
    Push(c, c.esi);  // 0069169B push esi
    CallAt(c, 0x002F5E10, 0x006916A1);  // 0069169C call 0x002F5E10
    c.ecx = R32(0x921F5Cu);  // 006916A1 mov ecx, [0x00921F5C]
    c.esp = c.esp + 0x4u;  // 006916A7 add esp, 0x04
    c.eax = 0u;  // 006916AA xor eax, eax
    c.ecx = c.ecx - 1u;  // 006916AC dec ecx
loc_006916AD:
    W32(0x921F80u, c.eax);  // 006916AD mov [0x00921F80], eax
    W32(0x921F5Cu, c.ecx);  // 006916B2 mov [0x00921F5C], ecx
loc_006916B8:
    c.ecx = R32(c.esp + 0x4u);  // 006916B8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006916BC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006916C3 pop esi
    c.esp = c.esp + 0xCu;  // 006916C4 add esp, 0x0C
    return Ret(c);  // 006916C7 ret
}

// StaticHashMap_00921F64_SetString_TROINA (006916D0): (key0, key1, script string by value) the map at [0x921F64] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921F5C] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00921F64_SetString_TROINA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006916D0 push 0xFFFFFFFF
    Push(c, 0x35B593u);  // 006916D2 push 0x35B593
    c.eax = R32(c.fs_base);  // 006916D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006916DD push eax
    W32(c.fs_base, c.esp);  // 006916DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006916E5 sub esp, 0x08
    Push(c, c.esi);  // 006916E8 push esi
    c.eax = R32(0x921F64u);  // 006916E9 mov eax, [0x00921F64]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 006916F0 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_00691743;  // 006916F8 jnz 0x00691743
    Push(c, 0x4u);  // 006916FA push 0x04
    Push(c, 0x28u);  // 006916FC push 0x28
    CallAt(c, 0x002FB3D0, 0x00691703);  // 006916FE call 0x002FB3D0
    c.esi = c.eax;  // 00691703 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00691705 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 00691708 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0069170E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 00691713 jz 0x0069172A
        c.eax = c.esp + 0x7u;  // 00691715 lea eax, [esp+0x07]
        Push(c, c.eax);  // 00691719 push eax
        c.ecx = c.esp + 0xBu;  // 0069171A lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 0069171E push ecx
        c.ecx = c.esi;  // 0069171F mov ecx, esi
        CallAt(c, 0x00461FE0, 0x00691726);  // 00691721 call 0x00461FE0
        c.eax = c.esi;  // 00691726 mov eax, esi
        goto loc_0069172C;  // 00691728 jmp 0x0069172C
    }
    c.eax = 0u;  // 0069172A xor eax, eax
loc_0069172C:
    c.ecx = R32(0x921F5Cu);  // 0069172C mov ecx, [0x00921F5C]
    c.ecx = c.ecx + 1u;  // 00691732 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00691733 mov byte ptr [esp+0x14], 0x00
    W32(0x921F64u, c.eax);  // 00691738 mov [0x00921F64], eax
    W32(0x921F5Cu, c.ecx);  // 0069173D mov [0x00921F5C], ecx
loc_00691743:
    Push(c, c.ecx);  // 00691743 push ecx
    c.edx = c.esp + 0x28u;  // 00691744 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 00691748 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0069174A mov [esp+0x0C], esp
    Push(c, c.edx);  // 0069174E push edx
    c.esi = c.eax;  // 0069174F mov esi, eax
    CallAt(c, 0x0011D5E0, 0x00691756);  // 00691751 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 00691756 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 0069175A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0069175E push eax
    Push(c, c.ecx);  // 0069175F push ecx
    c.ecx = c.esi;  // 00691760 mov ecx, esi
    CallAt(c, 0x00464A90, 0x00691767);  // 00691762 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 00691767 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0069176B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00691778);  // 00691773 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00691778 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0069177C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00691783 pop esi
    c.esp = c.esp + 0x14u;  // 00691784 add esp, 0x14
    return Ret(c);  // 00691787 ret
}

// StaticHashMap_00921F64_Get_TROINA (00691790): (out*, key0, key1) the map at [0x921F64] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921F5C] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00921F64_Get_TROINA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00691790 push 0xFFFFFFFF
    Push(c, 0x35B5ABu);  // 00691792 push 0x35B5AB
    c.eax = R32(c.fs_base);  // 00691797 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069179D push eax
    W32(c.fs_base, c.esp);  // 0069179E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006917A5 push ecx
    W32(c.esp, 0x0u);  // 006917A6 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921F64u);  // 006917AD mov ecx, [0x00921F64]
    ua = c.ecx;
    Push(c, c.esi);  // 006917B5 push esi
    if (ua != 0) goto loc_00691806;  // 006917B6 jnz 0x00691806
    Push(c, 0x4u);  // 006917B8 push 0x04
    Push(c, 0x28u);  // 006917BA push 0x28
    CallAt(c, 0x002FB3D0, 0x006917C1);  // 006917BC call 0x002FB3D0
    c.esi = c.eax;  // 006917C1 mov esi, eax
    c.esp = c.esp + 0x8u;  // 006917C3 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 006917C6 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 006917CC mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 006917D4 jz 0x006917EB
        c.eax = c.esp + 0x18u;  // 006917D6 lea eax, [esp+0x18]
        Push(c, c.eax);  // 006917DA push eax
        c.ecx = c.esp + 0x1Cu;  // 006917DB lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 006917DF push ecx
        c.ecx = c.esi;  // 006917E0 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x006917E7);  // 006917E2 call 0x00461FE0
        c.ecx = c.esi;  // 006917E7 mov ecx, esi
        goto loc_006917ED;  // 006917E9 jmp 0x006917ED
    }
    c.ecx = 0u;  // 006917EB xor ecx, ecx
loc_006917ED:
    c.eax = R32(0x921F5Cu);  // 006917ED mov eax, [0x00921F5C]
    c.eax = c.eax + 1u;  // 006917F2 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006917F3 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921F64u, c.ecx);  // 006917FB mov [0x00921F64], ecx
    W32(0x921F5Cu, c.eax);  // 00691801 mov [0x00921F5C], eax
loc_00691806:
    c.edx = R32(c.esp + 0x20u);  // 00691806 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 0069180A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 0069180E mov esi, [esp+0x18]
    Push(c, c.edx);  // 00691812 push edx
    Push(c, c.eax);  // 00691813 push eax
    Push(c, c.esi);  // 00691814 push esi
    CallAt(c, 0x0045E7B0, 0x0069181A);  // 00691815 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 0069181A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0069181E mov eax, esi
    c.esi = Pop(c);  // 00691820 pop esi
    W32(c.fs_base, c.ecx);  // 00691821 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00691828 add esp, 0x10
    return Ret(c);  // 0069182B ret
}

// BroLvl_troina_VarsA_Set (00691830): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x691200(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_troina_VarsA_Set(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00691830 push 0x00
    CallAt(c, 0x00691200, 0x00691837);  // 00691832 call 0x00691200
    c.ecx = R32(c.esp + 0xCu);  // 00691837 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0069183B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0069183F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00691843 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00691849 mov [esp+0x04], ecx
    if (ua != ub) {  // 0069184D jz 0x0069186D
        c.edx = c.esp + 0x8u;  // 0069184F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00691853 push edx
        c.ecx = c.esp + 0x8u;  // 00691854 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00691858 push ecx
        c.ecx = c.eax;  // 00691859 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x00691860);  // 0069185B call 0x00463DD0
        c.ecx = c.eax;  // 00691860 mov ecx, eax
        CallAt(c, 0x00460F80, 0x00691867);  // 00691862 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 00691867 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0069186B mov [eax], edx
    }
    return Ret(c);  // 0069186D ret
}

// BroLvl_troina_VarsA_Get (00691870): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x691200(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_troina_VarsA_Get(X86Context& c) {
    Push(c, c.ecx);  // 00691870 push ecx
    Push(c, 0x0u);  // 00691871 push 0x00
    CallAt(c, 0x00691200, 0x00691878);  // 00691873 call 0x00691200
    c.ecx = R32(c.esp + 0x10u);  // 00691878 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0069187C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00691880 add esp, 0x04
    Push(c, c.ecx);  // 00691883 push ecx
    Push(c, c.edx);  // 00691884 push edx
    c.ecx = c.esp + 0x8u;  // 00691885 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00691889 push ecx
    c.ecx = c.eax;  // 0069188A mov ecx, eax
    CallAt(c, 0x0045E840, 0x00691891);  // 0069188C call 0x0045E840
    c.eax = R32(c.eax);  // 00691891 mov eax, [eax]
    c.ecx = Pop(c);  // 00691893 pop ecx
    return Ret(c);  // 00691894 ret
}

// BroLvl_troina_VarsB_SetFloat (006918A0): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x6912B0(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_troina_VarsB_SetFloat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 006918A0 push ecx
    Push(c, 0x0u);  // 006918A1 push 0x00
    CallAt(c, 0x006912B0, 0x006918A8);  // 006918A3 call 0x006912B0
    c.ecx = R32(c.esp + 0x10u);  // 006918A8 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 006918AC movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 006918B2 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 006918B6 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 006918BA add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 006918C0 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 006918C5 mov [esp+0x0C], ecx
    if (ua != ub) {  // 006918C9 jz 0x006918E8
        c.edx = c.esp + 0x10u;  // 006918CB lea edx, [esp+0x10]
        Push(c, c.edx);  // 006918CF push edx
        c.ecx = c.esp + 0x10u;  // 006918D0 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 006918D4 push ecx
        c.ecx = c.eax;  // 006918D5 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x006918DC);  // 006918D7 call 0x00463EA0
        c.ecx = c.eax;  // 006918DC mov ecx, eax
        CallAt(c, 0x00460FD0, 0x006918E3);  // 006918DE call 0x00460FD0
        c.edx = R32(c.esp);  // 006918E3 mov edx, [esp]
        W32(c.eax, c.edx);  // 006918E6 mov [eax], edx
    }
    c.ecx = Pop(c);  // 006918E8 pop ecx
    return Ret(c);  // 006918E9 ret
}

// BroLvl_troina_VarsB_GetFloat (006918F0): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x6912B0(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_troina_VarsB_GetFloat(X86Context& c) {
    Push(c, c.ecx);  // 006918F0 push ecx
    Push(c, 0x0u);  // 006918F1 push 0x00
    CallAt(c, 0x006912B0, 0x006918F8);  // 006918F3 call 0x006912B0
    c.ecx = R32(c.esp + 0x10u);  // 006918F8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 006918FC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00691900 add esp, 0x04
    Push(c, c.ecx);  // 00691903 push ecx
    Push(c, c.edx);  // 00691904 push edx
    c.ecx = c.esp + 0x8u;  // 00691905 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00691909 push ecx
    c.ecx = c.eax;  // 0069190A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x00691911);  // 0069190C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 00691911 fld [eax]
    c.ecx = Pop(c);  // 00691913 pop ecx
    return Ret(c);  // 00691914 ret
}

// BroLvl_troina_VarsA_Set_691920 (00691920): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x691360(0) (HashMap_Index_PROLOGUE_3, then 0x461030) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_troina_VarsA_Set_691920(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00691920 push 0x00
    CallAt(c, 0x00691360, 0x00691927);  // 00691922 call 0x00691360
    c.ecx = R32(c.esp + 0xCu);  // 00691927 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0069192B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0069192F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00691933 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00691939 mov [esp+0x04], ecx
    if (ua != ub) {  // 0069193D jz 0x0069195D
        c.edx = c.esp + 0x8u;  // 0069193F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00691943 push edx
        c.ecx = c.esp + 0x8u;  // 00691944 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00691948 push ecx
        c.ecx = c.eax;  // 00691949 mov ecx, eax
        CallAt(c, 0x00463F70, 0x00691950);  // 0069194B call 0x00463F70
        c.ecx = c.eax;  // 00691950 mov ecx, eax
        CallAt(c, 0x00461030, 0x00691957);  // 00691952 call 0x00461030
        c.edx = R32(c.esp + 0xCu);  // 00691957 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0069195B mov [eax], edx
    }
    return Ret(c);  // 0069195D ret
}

// BroLvl_troina_VarsC_Get (00691960): level variable accessor +0x30: (result, key, default) 0x45E910 (result, key, default) on the map of 0x691360(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_troina_VarsC_Get(X86Context& c) {
    Push(c, c.esi);  // 00691960 push esi
    Push(c, 0x0u);  // 00691961 push 0x00
    CallAt(c, 0x00691360, 0x00691968);  // 00691963 call 0x00691360
    c.ecx = R32(c.esp + 0x14u);  // 00691968 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0069196C mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 00691970 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00691974 add esp, 0x04
    Push(c, c.ecx);  // 00691977 push ecx
    Push(c, c.edx);  // 00691978 push edx
    Push(c, c.esi);  // 00691979 push esi
    c.ecx = c.eax;  // 0069197A mov ecx, eax
    CallAt(c, 0x0045E910, 0x00691981);  // 0069197C call 0x0045E910
    c.eax = c.esi;  // 00691981 mov eax, esi
    c.esi = Pop(c);  // 00691983 pop esi
    return Ret(c);  // 00691984 ret
}

// StaticHashMap_00921F74_SetString_TROINA (00691990): (key0, key1, script string by value) the map at [0x921F74] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921F5C] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00921F74_SetString_TROINA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00691990 push 0xFFFFFFFF
    Push(c, 0x35B593u);  // 00691992 push 0x35B593
    c.eax = R32(c.fs_base);  // 00691997 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069199D push eax
    W32(c.fs_base, c.esp);  // 0069199E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006919A5 sub esp, 0x08
    Push(c, c.esi);  // 006919A8 push esi
    c.eax = R32(0x921F74u);  // 006919A9 mov eax, [0x00921F74]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 006919B0 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_00691A03;  // 006919B8 jnz 0x00691A03
    Push(c, 0x4u);  // 006919BA push 0x04
    Push(c, 0x28u);  // 006919BC push 0x28
    CallAt(c, 0x002FB3D0, 0x006919C3);  // 006919BE call 0x002FB3D0
    c.esi = c.eax;  // 006919C3 mov esi, eax
    c.esp = c.esp + 0x8u;  // 006919C5 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 006919C8 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 006919CE mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 006919D3 jz 0x006919EA
        c.eax = c.esp + 0x7u;  // 006919D5 lea eax, [esp+0x07]
        Push(c, c.eax);  // 006919D9 push eax
        c.ecx = c.esp + 0xBu;  // 006919DA lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 006919DE push ecx
        c.ecx = c.esi;  // 006919DF mov ecx, esi
        CallAt(c, 0x00461FE0, 0x006919E6);  // 006919E1 call 0x00461FE0
        c.eax = c.esi;  // 006919E6 mov eax, esi
        goto loc_006919EC;  // 006919E8 jmp 0x006919EC
    }
    c.eax = 0u;  // 006919EA xor eax, eax
loc_006919EC:
    c.ecx = R32(0x921F5Cu);  // 006919EC mov ecx, [0x00921F5C]
    c.ecx = c.ecx + 1u;  // 006919F2 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 006919F3 mov byte ptr [esp+0x14], 0x00
    W32(0x921F74u, c.eax);  // 006919F8 mov [0x00921F74], eax
    W32(0x921F5Cu, c.ecx);  // 006919FD mov [0x00921F5C], ecx
loc_00691A03:
    Push(c, c.ecx);  // 00691A03 push ecx
    c.edx = c.esp + 0x28u;  // 00691A04 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 00691A08 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00691A0A mov [esp+0x0C], esp
    Push(c, c.edx);  // 00691A0E push edx
    c.esi = c.eax;  // 00691A0F mov esi, eax
    CallAt(c, 0x0011D5E0, 0x00691A16);  // 00691A11 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 00691A16 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 00691A1A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 00691A1E push eax
    Push(c, c.ecx);  // 00691A1F push ecx
    c.ecx = c.esi;  // 00691A20 mov ecx, esi
    CallAt(c, 0x00464A90, 0x00691A27);  // 00691A22 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 00691A27 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00691A2B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00691A38);  // 00691A33 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00691A38 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00691A3C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00691A43 pop esi
    c.esp = c.esp + 0x14u;  // 00691A44 add esp, 0x14
    return Ret(c);  // 00691A47 ret
}

// StaticHashMap_00921F74_Get_TROINA (00691A50): (out*, key0, key1) the map at [0x921F74] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921F5C] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00921F74_Get_TROINA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00691A50 push 0xFFFFFFFF
    Push(c, 0x35B5ABu);  // 00691A52 push 0x35B5AB
    c.eax = R32(c.fs_base);  // 00691A57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00691A5D push eax
    W32(c.fs_base, c.esp);  // 00691A5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00691A65 push ecx
    W32(c.esp, 0x0u);  // 00691A66 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921F74u);  // 00691A6D mov ecx, [0x00921F74]
    ua = c.ecx;
    Push(c, c.esi);  // 00691A75 push esi
    if (ua != 0) goto loc_00691AC6;  // 00691A76 jnz 0x00691AC6
    Push(c, 0x4u);  // 00691A78 push 0x04
    Push(c, 0x28u);  // 00691A7A push 0x28
    CallAt(c, 0x002FB3D0, 0x00691A81);  // 00691A7C call 0x002FB3D0
    c.esi = c.eax;  // 00691A81 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00691A83 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 00691A86 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 00691A8C mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 00691A94 jz 0x00691AAB
        c.eax = c.esp + 0x18u;  // 00691A96 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00691A9A push eax
        c.ecx = c.esp + 0x1Cu;  // 00691A9B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00691A9F push ecx
        c.ecx = c.esi;  // 00691AA0 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x00691AA7);  // 00691AA2 call 0x00461FE0
        c.ecx = c.esi;  // 00691AA7 mov ecx, esi
        goto loc_00691AAD;  // 00691AA9 jmp 0x00691AAD
    }
    c.ecx = 0u;  // 00691AAB xor ecx, ecx
loc_00691AAD:
    c.eax = R32(0x921F5Cu);  // 00691AAD mov eax, [0x00921F5C]
    c.eax = c.eax + 1u;  // 00691AB2 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00691AB3 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921F74u, c.ecx);  // 00691ABB mov [0x00921F74], ecx
    W32(0x921F5Cu, c.eax);  // 00691AC1 mov [0x00921F5C], eax
loc_00691AC6:
    c.edx = R32(c.esp + 0x20u);  // 00691AC6 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 00691ACA mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 00691ACE mov esi, [esp+0x18]
    Push(c, c.edx);  // 00691AD2 push edx
    Push(c, c.eax);  // 00691AD3 push eax
    Push(c, c.esi);  // 00691AD4 push esi
    CallAt(c, 0x0045E7B0, 0x00691ADA);  // 00691AD5 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 00691ADA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00691ADE mov eax, esi
    c.esi = Pop(c);  // 00691AE0 pop esi
    W32(c.fs_base, c.ecx);  // 00691AE1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00691AE8 add esp, 0x10
    return Ret(c);  // 00691AEB ret
}

// BroLvl_troina_VarsA_Set_691AF0 (00691AF0): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x6914C0(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_troina_VarsA_Set_691AF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00691AF0 push 0x00
    CallAt(c, 0x006914C0, 0x00691AF7);  // 00691AF2 call 0x006914C0
    c.ecx = R32(c.esp + 0xCu);  // 00691AF7 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 00691AFB mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 00691AFF mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00691B03 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00691B09 mov [esp+0x04], ecx
    if (ua != ub) {  // 00691B0D jz 0x00691B2D
        c.edx = c.esp + 0x8u;  // 00691B0F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00691B13 push edx
        c.ecx = c.esp + 0x8u;  // 00691B14 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00691B18 push ecx
        c.ecx = c.eax;  // 00691B19 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x00691B20);  // 00691B1B call 0x00463DD0
        c.ecx = c.eax;  // 00691B20 mov ecx, eax
        CallAt(c, 0x00460F80, 0x00691B27);  // 00691B22 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 00691B27 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 00691B2B mov [eax], edx
    }
    return Ret(c);  // 00691B2D ret
}

// BroLvl_troina_VarsA_Get_691B30 (00691B30): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x6914C0(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_troina_VarsA_Get_691B30(X86Context& c) {
    Push(c, c.ecx);  // 00691B30 push ecx
    Push(c, 0x0u);  // 00691B31 push 0x00
    CallAt(c, 0x006914C0, 0x00691B38);  // 00691B33 call 0x006914C0
    c.ecx = R32(c.esp + 0x10u);  // 00691B38 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00691B3C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00691B40 add esp, 0x04
    Push(c, c.ecx);  // 00691B43 push ecx
    Push(c, c.edx);  // 00691B44 push edx
    c.ecx = c.esp + 0x8u;  // 00691B45 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00691B49 push ecx
    c.ecx = c.eax;  // 00691B4A mov ecx, eax
    CallAt(c, 0x0045E840, 0x00691B51);  // 00691B4C call 0x0045E840
    c.eax = R32(c.eax);  // 00691B51 mov eax, [eax]
    c.ecx = Pop(c);  // 00691B53 pop ecx
    return Ret(c);  // 00691B54 ret
}

// BroLvl_troina_VarsB_SetFloat_691B60 (00691B60): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x691570(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_troina_VarsB_SetFloat_691B60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00691B60 push ecx
    Push(c, 0x0u);  // 00691B61 push 0x00
    CallAt(c, 0x00691570, 0x00691B68);  // 00691B63 call 0x00691570
    c.ecx = R32(c.esp + 0x10u);  // 00691B68 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00691B6C movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 00691B72 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 00691B76 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00691B7A add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 00691B80 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 00691B85 mov [esp+0x0C], ecx
    if (ua != ub) {  // 00691B89 jz 0x00691BA8
        c.edx = c.esp + 0x10u;  // 00691B8B lea edx, [esp+0x10]
        Push(c, c.edx);  // 00691B8F push edx
        c.ecx = c.esp + 0x10u;  // 00691B90 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00691B94 push ecx
        c.ecx = c.eax;  // 00691B95 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x00691B9C);  // 00691B97 call 0x00463EA0
        c.ecx = c.eax;  // 00691B9C mov ecx, eax
        CallAt(c, 0x00460FD0, 0x00691BA3);  // 00691B9E call 0x00460FD0
        c.edx = R32(c.esp);  // 00691BA3 mov edx, [esp]
        W32(c.eax, c.edx);  // 00691BA6 mov [eax], edx
    }
    c.ecx = Pop(c);  // 00691BA8 pop ecx
    return Ret(c);  // 00691BA9 ret
}

// BroLvl_troina_VarsB_GetFloat_691BB0 (00691BB0): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x691570(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_troina_VarsB_GetFloat_691BB0(X86Context& c) {
    Push(c, c.ecx);  // 00691BB0 push ecx
    Push(c, 0x0u);  // 00691BB1 push 0x00
    CallAt(c, 0x00691570, 0x00691BB8);  // 00691BB3 call 0x00691570
    c.ecx = R32(c.esp + 0x10u);  // 00691BB8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00691BBC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00691BC0 add esp, 0x04
    Push(c, c.ecx);  // 00691BC3 push ecx
    Push(c, c.edx);  // 00691BC4 push edx
    c.ecx = c.esp + 0x8u;  // 00691BC5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00691BC9 push ecx
    c.ecx = c.eax;  // 00691BCA mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x00691BD1);  // 00691BCC call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 00691BD1 fld [eax]
    c.ecx = Pop(c);  // 00691BD3 pop ecx
    return Ret(c);  // 00691BD4 ret
}

// BroLvl_troina_VarsA_Set_691BE0 (00691BE0): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x691620(0) (HashMap_Index_PROLOGUE_3, then 0x461080) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_troina_VarsA_Set_691BE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00691BE0 push 0x00
    CallAt(c, 0x00691620, 0x00691BE7);  // 00691BE2 call 0x00691620
    c.ecx = R32(c.esp + 0xCu);  // 00691BE7 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 00691BEB mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 00691BEF mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00691BF3 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00691BF9 mov [esp+0x04], ecx
    if (ua != ub) {  // 00691BFD jz 0x00691C1D
        c.edx = c.esp + 0x8u;  // 00691BFF lea edx, [esp+0x08]
        Push(c, c.edx);  // 00691C03 push edx
        c.ecx = c.esp + 0x8u;  // 00691C04 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00691C08 push ecx
        c.ecx = c.eax;  // 00691C09 mov ecx, eax
        CallAt(c, 0x00464040, 0x00691C10);  // 00691C0B call 0x00464040
        c.ecx = c.eax;  // 00691C10 mov ecx, eax
        CallAt(c, 0x00461080, 0x00691C17);  // 00691C12 call 0x00461080
        c.edx = R32(c.esp + 0xCu);  // 00691C17 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 00691C1B mov [eax], edx
    }
    return Ret(c);  // 00691C1D ret
}

// BroLvl_troina_VarsC_Get_691C20 (00691C20): level variable accessor +0x30: (result, key, default) 0x45E970 (result, key, default) on the map of 0x691620(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_troina_VarsC_Get_691C20(X86Context& c) {
    Push(c, c.esi);  // 00691C20 push esi
    Push(c, 0x0u);  // 00691C21 push 0x00
    CallAt(c, 0x00691620, 0x00691C28);  // 00691C23 call 0x00691620
    c.ecx = R32(c.esp + 0x14u);  // 00691C28 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 00691C2C mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 00691C30 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00691C34 add esp, 0x04
    Push(c, c.ecx);  // 00691C37 push ecx
    Push(c, c.edx);  // 00691C38 push edx
    Push(c, c.esi);  // 00691C39 push esi
    c.ecx = c.eax;  // 00691C3A mov ecx, eax
    CallAt(c, 0x0045E970, 0x00691C41);  // 00691C3C call 0x0045E970
    c.eax = c.esi;  // 00691C41 mov eax, esi
    c.esi = Pop(c);  // 00691C43 pop esi
    return Ret(c);  // 00691C44 ret
}

// StaticHashMap_921F84_CreateOrDestroy_TROINA (00691C50): (byte destroy) with destroy 0 and no map at [0x00921F84] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921F5C] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00921F84] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F84_CreateOrDestroy_TROINA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00691C50 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00691C56 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00691C5A push 0xFFFFFFFF
    Push(c, 0x35B56Bu);  // 00691C5C push 0x35B56B
    Push(c, c.eax);  // 00691C61 push eax
    c.eax = R32(0x921F84u);  // 00691C62 mov eax, [0x00921F84]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00691C69 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00691C70 push esi
    if (ua == 0) {  // 00691C71 jnz 0x00691CBE
        if ((c.ecx & 0xFF) != 0) goto loc_00691CE8;  // 00691C75 jnz 0x00691CE8
        Push(c, 0x4u);  // 00691C77 push 0x04
        Push(c, 0x28u);  // 00691C79 push 0x28
        CallAt(c, 0x002FB3D0, 0x00691C80);  // 00691C7B call 0x002FB3D0
        c.esi = c.eax;  // 00691C80 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00691C82 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00691C85 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00691C8B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00691C93 jz 0x00691CB1
            c.eax = c.esp + 0x14u;  // 00691C95 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00691C99 push eax
            c.ecx = c.esp + 0x18u;  // 00691C9A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00691C9E push ecx
            c.ecx = c.esi;  // 00691C9F mov ecx, esi
            CallAt(c, 0x00463100, 0x00691CA6);  // 00691CA1 call 0x00463100
            c.ecx = R32(0x921F5Cu);  // 00691CA6 mov ecx, [0x00921F5C]
            c.eax = c.esi;  // 00691CAC mov eax, esi
            c.ecx = c.ecx + 1u;  // 00691CAE inc ecx
            goto loc_00691CDD;  // 00691CAF jmp 0x00691CDD
        }
        c.ecx = R32(0x921F5Cu);  // 00691CB1 mov ecx, [0x00921F5C]
        c.esi = 0u;  // 00691CB7 xor esi, esi
        c.eax = c.esi;  // 00691CB9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00691CBB inc ecx
        goto loc_00691CDD;  // 00691CBC jmp 0x00691CDD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00691CE8;  // 00691CC0 jz 0x00691CE8
    c.ecx = c.eax;  // 00691CC2 mov ecx, eax
    c.esi = c.eax;  // 00691CC4 mov esi, eax
    CallAt(c, 0x00462490, 0x00691CCB);  // 00691CC6 call 0x00462490
    Push(c, c.esi);  // 00691CCB push esi
    CallAt(c, 0x002F5E10, 0x00691CD1);  // 00691CCC call 0x002F5E10
    c.ecx = R32(0x921F5Cu);  // 00691CD1 mov ecx, [0x00921F5C]
    c.esp = c.esp + 0x4u;  // 00691CD7 add esp, 0x04
    c.eax = 0u;  // 00691CDA xor eax, eax
    c.ecx = c.ecx - 1u;  // 00691CDC dec ecx
loc_00691CDD:
    W32(0x921F84u, c.eax);  // 00691CDD mov [0x00921F84], eax
    W32(0x921F5Cu, c.ecx);  // 00691CE2 mov [0x00921F5C], ecx
loc_00691CE8:
    c.ecx = R32(c.esp + 0x4u);  // 00691CE8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00691CEC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00691CF3 pop esi
    c.esp = c.esp + 0xCu;  // 00691CF4 add esp, 0x0C
    return Ret(c);  // 00691CF7 ret
}

// StaticHashMap_921F88_CreateOrDestroy_TROINA (00691D00): (byte destroy) with destroy 0 and no map at [0x00921F88] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921F5C] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00921F88] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F88_CreateOrDestroy_TROINA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00691D00 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00691D06 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00691D0A push 0xFFFFFFFF
    Push(c, 0x35B56Bu);  // 00691D0C push 0x35B56B
    Push(c, c.eax);  // 00691D11 push eax
    c.eax = R32(0x921F88u);  // 00691D12 mov eax, [0x00921F88]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00691D19 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00691D20 push esi
    if (ua == 0) {  // 00691D21 jnz 0x00691D6E
        if ((c.ecx & 0xFF) != 0) goto loc_00691D98;  // 00691D25 jnz 0x00691D98
        Push(c, 0x4u);  // 00691D27 push 0x04
        Push(c, 0x28u);  // 00691D29 push 0x28
        CallAt(c, 0x002FB3D0, 0x00691D30);  // 00691D2B call 0x002FB3D0
        c.esi = c.eax;  // 00691D30 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00691D32 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00691D35 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00691D3B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00691D43 jz 0x00691D61
            c.eax = c.esp + 0x14u;  // 00691D45 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00691D49 push eax
            c.ecx = c.esp + 0x18u;  // 00691D4A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00691D4E push ecx
            c.ecx = c.esi;  // 00691D4F mov ecx, esi
            CallAt(c, 0x00463180, 0x00691D56);  // 00691D51 call 0x00463180
            c.ecx = R32(0x921F5Cu);  // 00691D56 mov ecx, [0x00921F5C]
            c.eax = c.esi;  // 00691D5C mov eax, esi
            c.ecx = c.ecx + 1u;  // 00691D5E inc ecx
            goto loc_00691D8D;  // 00691D5F jmp 0x00691D8D
        }
        c.ecx = R32(0x921F5Cu);  // 00691D61 mov ecx, [0x00921F5C]
        c.esi = 0u;  // 00691D67 xor esi, esi
        c.eax = c.esi;  // 00691D69 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00691D6B inc ecx
        goto loc_00691D8D;  // 00691D6C jmp 0x00691D8D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00691D98;  // 00691D70 jz 0x00691D98
    c.ecx = c.eax;  // 00691D72 mov ecx, eax
    c.esi = c.eax;  // 00691D74 mov esi, eax
    CallAt(c, 0x00462500, 0x00691D7B);  // 00691D76 call 0x00462500
    Push(c, c.esi);  // 00691D7B push esi
    CallAt(c, 0x002F5E10, 0x00691D81);  // 00691D7C call 0x002F5E10
    c.ecx = R32(0x921F5Cu);  // 00691D81 mov ecx, [0x00921F5C]
    c.esp = c.esp + 0x4u;  // 00691D87 add esp, 0x04
    c.eax = 0u;  // 00691D8A xor eax, eax
    c.ecx = c.ecx - 1u;  // 00691D8C dec ecx
loc_00691D8D:
    W32(0x921F88u, c.eax);  // 00691D8D mov [0x00921F88], eax
    W32(0x921F5Cu, c.ecx);  // 00691D92 mov [0x00921F5C], ecx
loc_00691D98:
    c.ecx = R32(c.esp + 0x4u);  // 00691D98 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00691D9C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00691DA3 pop esi
    c.esp = c.esp + 0xCu;  // 00691DA4 add esp, 0x0C
    return Ret(c);  // 00691DA7 ret
}

// StaticHashMap_921F8C_CreateOrDestroy_TROINA (00691DB0): (byte destroy) with destroy 0 and no map at [0x00921F8C] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921F5C] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00921F8C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F8C_CreateOrDestroy_TROINA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00691DB0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00691DB6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00691DBA push 0xFFFFFFFF
    Push(c, 0x35B56Bu);  // 00691DBC push 0x35B56B
    Push(c, c.eax);  // 00691DC1 push eax
    c.eax = R32(0x921F8Cu);  // 00691DC2 mov eax, [0x00921F8C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00691DC9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00691DD0 push esi
    if (ua == 0) {  // 00691DD1 jnz 0x00691E1E
        if ((c.ecx & 0xFF) != 0) goto loc_00691E48;  // 00691DD5 jnz 0x00691E48
        Push(c, 0x4u);  // 00691DD7 push 0x04
        Push(c, 0x28u);  // 00691DD9 push 0x28
        CallAt(c, 0x002FB3D0, 0x00691DE0);  // 00691DDB call 0x002FB3D0
        c.esi = c.eax;  // 00691DE0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00691DE2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00691DE5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00691DEB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00691DF3 jz 0x00691E11
            c.eax = c.esp + 0x14u;  // 00691DF5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00691DF9 push eax
            c.ecx = c.esp + 0x18u;  // 00691DFA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00691DFE push ecx
            c.ecx = c.esi;  // 00691DFF mov ecx, esi
            CallAt(c, 0x00463100, 0x00691E06);  // 00691E01 call 0x00463100
            c.ecx = R32(0x921F5Cu);  // 00691E06 mov ecx, [0x00921F5C]
            c.eax = c.esi;  // 00691E0C mov eax, esi
            c.ecx = c.ecx + 1u;  // 00691E0E inc ecx
            goto loc_00691E3D;  // 00691E0F jmp 0x00691E3D
        }
        c.ecx = R32(0x921F5Cu);  // 00691E11 mov ecx, [0x00921F5C]
        c.esi = 0u;  // 00691E17 xor esi, esi
        c.eax = c.esi;  // 00691E19 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00691E1B inc ecx
        goto loc_00691E3D;  // 00691E1C jmp 0x00691E3D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00691E48;  // 00691E20 jz 0x00691E48
    c.ecx = c.eax;  // 00691E22 mov ecx, eax
    c.esi = c.eax;  // 00691E24 mov esi, eax
    CallAt(c, 0x00462490, 0x00691E2B);  // 00691E26 call 0x00462490
    Push(c, c.esi);  // 00691E2B push esi
    CallAt(c, 0x002F5E10, 0x00691E31);  // 00691E2C call 0x002F5E10
    c.ecx = R32(0x921F5Cu);  // 00691E31 mov ecx, [0x00921F5C]
    c.esp = c.esp + 0x4u;  // 00691E37 add esp, 0x04
    c.eax = 0u;  // 00691E3A xor eax, eax
    c.ecx = c.ecx - 1u;  // 00691E3C dec ecx
loc_00691E3D:
    W32(0x921F8Cu, c.eax);  // 00691E3D mov [0x00921F8C], eax
    W32(0x921F5Cu, c.ecx);  // 00691E42 mov [0x00921F5C], ecx
loc_00691E48:
    c.ecx = R32(c.esp + 0x4u);  // 00691E48 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00691E4C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00691E53 pop esi
    c.esp = c.esp + 0xCu;  // 00691E54 add esp, 0x0C
    return Ret(c);  // 00691E57 ret
}

// StaticHashMap_921F90_CreateOrDestroy_TROINA (00691E60): (byte destroy) with destroy 0 and no map at [0x00921F90] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921F5C] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00921F90] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F90_CreateOrDestroy_TROINA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00691E60 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00691E66 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00691E6A push 0xFFFFFFFF
    Push(c, 0x35B56Bu);  // 00691E6C push 0x35B56B
    Push(c, c.eax);  // 00691E71 push eax
    c.eax = R32(0x921F90u);  // 00691E72 mov eax, [0x00921F90]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00691E79 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00691E80 push esi
    if (ua == 0) {  // 00691E81 jnz 0x00691ECE
        if ((c.ecx & 0xFF) != 0) goto loc_00691EF8;  // 00691E85 jnz 0x00691EF8
        Push(c, 0x4u);  // 00691E87 push 0x04
        Push(c, 0x28u);  // 00691E89 push 0x28
        CallAt(c, 0x002FB3D0, 0x00691E90);  // 00691E8B call 0x002FB3D0
        c.esi = c.eax;  // 00691E90 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00691E92 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00691E95 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00691E9B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00691EA3 jz 0x00691EC1
            c.eax = c.esp + 0x14u;  // 00691EA5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00691EA9 push eax
            c.ecx = c.esp + 0x18u;  // 00691EAA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00691EAE push ecx
            c.ecx = c.esi;  // 00691EAF mov ecx, esi
            CallAt(c, 0x00463180, 0x00691EB6);  // 00691EB1 call 0x00463180
            c.ecx = R32(0x921F5Cu);  // 00691EB6 mov ecx, [0x00921F5C]
            c.eax = c.esi;  // 00691EBC mov eax, esi
            c.ecx = c.ecx + 1u;  // 00691EBE inc ecx
            goto loc_00691EED;  // 00691EBF jmp 0x00691EED
        }
        c.ecx = R32(0x921F5Cu);  // 00691EC1 mov ecx, [0x00921F5C]
        c.esi = 0u;  // 00691EC7 xor esi, esi
        c.eax = c.esi;  // 00691EC9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00691ECB inc ecx
        goto loc_00691EED;  // 00691ECC jmp 0x00691EED
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00691EF8;  // 00691ED0 jz 0x00691EF8
    c.ecx = c.eax;  // 00691ED2 mov ecx, eax
    c.esi = c.eax;  // 00691ED4 mov esi, eax
    CallAt(c, 0x00462500, 0x00691EDB);  // 00691ED6 call 0x00462500
    Push(c, c.esi);  // 00691EDB push esi
    CallAt(c, 0x002F5E10, 0x00691EE1);  // 00691EDC call 0x002F5E10
    c.ecx = R32(0x921F5Cu);  // 00691EE1 mov ecx, [0x00921F5C]
    c.esp = c.esp + 0x4u;  // 00691EE7 add esp, 0x04
    c.eax = 0u;  // 00691EEA xor eax, eax
    c.ecx = c.ecx - 1u;  // 00691EEC dec ecx
loc_00691EED:
    W32(0x921F90u, c.eax);  // 00691EED mov [0x00921F90], eax
    W32(0x921F5Cu, c.ecx);  // 00691EF2 mov [0x00921F5C], ecx
loc_00691EF8:
    c.ecx = R32(c.esp + 0x4u);  // 00691EF8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00691EFC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00691F03 pop esi
    c.esp = c.esp + 0xCu;  // 00691F04 add esp, 0x0C
    return Ret(c);  // 00691F07 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006620C0) { decomp::BroLvl_troina_Nop_6620C0(ctx); }
DECOMP_FUNC(006620D0) { decomp::BroLvl_troina_Nop_6620D0(ctx); }
DECOMP_FUNC(006620E0) { decomp::BroLvl_troina_Nop_6620E0(ctx); }
DECOMP_FUNC(006620F0) { decomp::BroLvl_troina_Nop_6620F0(ctx); }
DECOMP_FUNC(00662100) { decomp::BroLvl_troina_Nop_662100(ctx); }
DECOMP_FUNC(00662110) { decomp::BroLvl_troina_Nop_662110(ctx); }
DECOMP_FUNC(00662150) { decomp::BroLvl_troina_LevelApi_Empty74(ctx); }
DECOMP_FUNC(00662160) { decomp::BroLvl_troina_LevelApi_Empty74_662160(ctx); }
DECOMP_FUNC(00662170) { decomp::BroLvl_troina_LevelApi_BothTrue(ctx); }
DECOMP_FUNC(00662180) { decomp::BroLvl_troina_LevelApi_IsAnimType(ctx); }
DECOMP_FUNC(00662220) { decomp::BroLvl_troina_Nop_662220(ctx); }
DECOMP_FUNC(00662230) { decomp::BroLvl_troina_Nop_662230(ctx); }
DECOMP_FUNC(00662240) { decomp::BroLvl_troina_Nop_662240(ctx); }
DECOMP_FUNC(00668A80) { decomp::BroLvl_troina_EntDelete(ctx); }
DECOMP_FUNC(00669D80) { decomp::BroLvl_troina_GetEntKey555635D6(ctx); }
DECOMP_FUNC(00669DB0) { decomp::ScrField_D4D42A1D_TROINA(ctx); }
DECOMP_FUNC(00669E00) { decomp::BroLvl_troina_EntFlagD4D42A1D(ctx); }
DECOMP_FUNC(00669E60) { decomp::ScrField_4C202FDE_TROINA(ctx); }
DECOMP_FUNC(00669EB0) { decomp::ScrField_CC9734DC_TROINA(ctx); }
DECOMP_FUNC(00669F00) { decomp::ScrField_2E267BEB_TROINA(ctx); }
DECOMP_FUNC(00669F50) { decomp::ScrField_2E267BEB_IsDefined_TROINA(ctx); }
DECOMP_FUNC(00669FB0) { decomp::BroLvl_troina_GetEntKey1B231515(ctx); }
DECOMP_FUNC(00669FE0) { decomp::ScrField_0032BC4B_TROINA(ctx); }
DECOMP_FUNC(0066A030) { decomp::ScrField_0032BC4B_IsDefined_TROINA(ctx); }
DECOMP_FUNC(0066A090) { decomp::ScrField_7B6F1CB4_TROINA(ctx); }
DECOMP_FUNC(0066A0E0) { decomp::ScrField_ED4F70C4_TROINA(ctx); }
DECOMP_FUNC(0066A130) { decomp::BroLvl_troina_LevelApi_AnimHandle(ctx); }
DECOMP_FUNC(00675A50) { decomp::BroLvl_troina_GetEntKey5E241A2A(ctx); }
DECOMP_FUNC(00675A80) { decomp::ScrField_5E241A2A_IsDefined_TROINA(ctx); }
DECOMP_FUNC(00675AF0) { decomp::BroLvl_troina_GetEntKeyC5121AEE(ctx); }
DECOMP_FUNC(00675B20) { decomp::ScrField_C5121AEE_IsDefined_TROINA(ctx); }
DECOMP_FUNC(00682F80) { decomp::BroLvl_troina_GetEntKeyCBA2ABE2(ctx); }
DECOMP_FUNC(006861B0) { decomp::BroLvl_troina_SetVarAccessors(ctx); }
DECOMP_FUNC(00686BE0) { decomp::BroLvl_troina_Shutdown(ctx); }
DECOMP_FUNC(00686C90) { decomp::BroLvl_troina_DistantFlakFxOnLevel(ctx); }
DECOMP_FUNC(00686CC0) { decomp::BroLvl_troina_DistantFlakFxOnLevel_686CC0(ctx); }
DECOMP_FUNC(00689370) { decomp::BroLvl_troina_DistantFlakFxOnLevel_689370(ctx); }
DECOMP_FUNC(006893A0) { decomp::BroLvl_troina_DistantFlakFxOnLevel_6893A0(ctx); }
DECOMP_FUNC(0068DE50) { decomp::BroLvl_troina_DistantFlakFxOnLevel_68DE50(ctx); }
DECOMP_FUNC(00690730) { decomp::AeThreadFunctor4_ent_vec_vec_f_Invoke_TROINA(ctx); }
DECOMP_FUNC(00690B90) { decomp::Scr_StartThread_ent_vec_vec_f_TROINA(ctx); }
DECOMP_FUNC(00690C90) { decomp::Scr_StartThread_ent_str_str_u_u_TROINA(ctx); }
DECOMP_FUNC(00690D20) { decomp::Scr_StartThread_ent_str_str_u_u_TROINA_690D20(ctx); }
DECOMP_FUNC(00690DB0) { decomp::Scr_StartThread_ent_str_str_u_u_TROINA_690DB0(ctx); }
DECOMP_FUNC(00690EC0) { decomp::Scr_StartThread_ent_str_str_u_u_TROINA_690EC0(ctx); }
DECOMP_FUNC(00690F50) { decomp::AeThreadFunctor_TROINA_DeletingDtor(ctx); }
DECOMP_FUNC(00690F70) { decomp::BroLvl_troina_SetVtable7F48D4(ctx); }
DECOMP_FUNC(00690F80) { decomp::AeThreadFunctor_TROINA_DeletingDtor_690F80(ctx); }
DECOMP_FUNC(00690FA0) { decomp::BroLvl_troina_Dtor_String10(ctx); }
DECOMP_FUNC(00690FF0) { decomp::AeThreadFunctor_TROINA_DeletingDtor_690FF0(ctx); }
DECOMP_FUNC(00691060) { decomp::AeThreadFunctor_TROINA_DeletingDtor_691060(ctx); }
DECOMP_FUNC(006910E0) { decomp::AeThreadFunctor_TROINA_DeletingDtor_6910E0(ctx); }
DECOMP_FUNC(00691100) { decomp::BroLvl_troina_Dtor_String18(ctx); }
DECOMP_FUNC(00691150) { decomp::StaticHashMap_921F64_CreateOrDestroy_TROINA(ctx); }
DECOMP_FUNC(00691200) { decomp::StaticHashMap_921F68_CreateOrDestroy_TROINA(ctx); }
DECOMP_FUNC(006912B0) { decomp::StaticHashMap_921F6C_CreateOrDestroy_TROINA(ctx); }
DECOMP_FUNC(00691360) { decomp::StaticHashMap_921F70_CreateOrDestroy_TROINA(ctx); }
DECOMP_FUNC(00691410) { decomp::StaticHashMap_921F74_CreateOrDestroy_TROINA(ctx); }
DECOMP_FUNC(006914C0) { decomp::StaticHashMap_921F78_CreateOrDestroy_TROINA(ctx); }
DECOMP_FUNC(00691570) { decomp::StaticHashMap_921F7C_CreateOrDestroy_TROINA(ctx); }
DECOMP_FUNC(00691620) { decomp::StaticHashMap_921F80_CreateOrDestroy_TROINA(ctx); }
DECOMP_FUNC(006916D0) { decomp::StaticHashMap_00921F64_SetString_TROINA(ctx); }
DECOMP_FUNC(00691790) { decomp::StaticHashMap_00921F64_Get_TROINA(ctx); }
DECOMP_FUNC(00691830) { decomp::BroLvl_troina_VarsA_Set(ctx); }
DECOMP_FUNC(00691870) { decomp::BroLvl_troina_VarsA_Get(ctx); }
DECOMP_FUNC(006918A0) { decomp::BroLvl_troina_VarsB_SetFloat(ctx); }
DECOMP_FUNC(006918F0) { decomp::BroLvl_troina_VarsB_GetFloat(ctx); }
DECOMP_FUNC(00691920) { decomp::BroLvl_troina_VarsA_Set_691920(ctx); }
DECOMP_FUNC(00691960) { decomp::BroLvl_troina_VarsC_Get(ctx); }
DECOMP_FUNC(00691990) { decomp::StaticHashMap_00921F74_SetString_TROINA(ctx); }
DECOMP_FUNC(00691A50) { decomp::StaticHashMap_00921F74_Get_TROINA(ctx); }
DECOMP_FUNC(00691AF0) { decomp::BroLvl_troina_VarsA_Set_691AF0(ctx); }
DECOMP_FUNC(00691B30) { decomp::BroLvl_troina_VarsA_Get_691B30(ctx); }
DECOMP_FUNC(00691B60) { decomp::BroLvl_troina_VarsB_SetFloat_691B60(ctx); }
DECOMP_FUNC(00691BB0) { decomp::BroLvl_troina_VarsB_GetFloat_691BB0(ctx); }
DECOMP_FUNC(00691BE0) { decomp::BroLvl_troina_VarsA_Set_691BE0(ctx); }
DECOMP_FUNC(00691C20) { decomp::BroLvl_troina_VarsC_Get_691C20(ctx); }
DECOMP_FUNC(00691C50) { decomp::StaticHashMap_921F84_CreateOrDestroy_TROINA(ctx); }
DECOMP_FUNC(00691D00) { decomp::StaticHashMap_921F88_CreateOrDestroy_TROINA(ctx); }
DECOMP_FUNC(00691DB0) { decomp::StaticHashMap_921F8C_CreateOrDestroy_TROINA(ctx); }
DECOMP_FUNC(00691E60) { decomp::StaticHashMap_921F90_CreateOrDestroy_TROINA(ctx); }
