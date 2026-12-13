// script / ORAN mission section, agent 1 round 46: the oran level script's functions whose code is the same, instruction
// for instruction, as a PROLOGUE function decompiled in rounds 38-45 (only the addresses differ: the section's own
// callees, globals, keys and vtables), drafted by tools/decomp/draft.py and reviewed against the game's listing (each
// line keeps the instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_oran_Nop_466490 (00466490): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_oran_Nop_466490(X86Context& c) {
    return Ret(c);  // 00466490 ret
}

// BroLvl_oran_Nop_466A10 (00466A10): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_oran_Nop_466A10(X86Context& c) {
    return Ret(c);  // 00466A10 ret
}

// BroLvl_oran_LevelApi_Empty74 (00469FB0): the level callback at +0x74: a tail jump to BroScr_EmptyFunc_77 (0x124AA0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_oran_LevelApi_Empty74(X86Context& c) {
    return Jump(c, 0x00124AA0);  // 00469FB0 jmp 0x00124AA0
}

// BroLvl_oran_LevelApi_Empty74_46A0C0 (0046A0C0): the level callback at +0x74: a tail jump to 0x124BC0 (0x124BC0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_oran_LevelApi_Empty74_46A0C0(X86Context& c) {
    return Jump(c, 0x00124BC0);  // 0046A0C0 jmp 0x00124BC0
}

// BroLvl_oran_LevelApi_BothTrue (0046A0D0): the level callback at +0x5C: BroScr_ReturnTrue_2 (0x124BD0) called twice, al 1 when the second answers true (its low byte not 0), else 0 (the same code as BroLvl_prologue_LevelApi_BothTrue, 0x0041B890, of PROLOGUE)
void BroLvl_oran_LevelApi_BothTrue(X86Context& c) {
    CallAt(c, 0x00124BD0, 0x0046A0D5);  // 0046A0D0 call 0x00124BD0
    CallAt(c, 0x00124BD0, 0x0046A0DA);  // 0046A0D5 call 0x00124BD0
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 0046A0DC setnz al
    return Ret(c);  // 0046A0DF ret
}

// BroLvl_oran_LevelApi_AnimHandle (0046A290): the level callback at +0x58: (a, hi, b, lo) the function at 0x469FC0 with (a, b, 0, hi << 16 + lo); returns what that returns (the same code as BroLvl_prologue_LevelApi_AnimHandle, 0x0041B9B0, of PROLOGUE)
void BroLvl_oran_LevelApi_AnimHandle(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0046A290 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x10u);  // 0046A294 mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 0046A298 mov ecx, [esp+0x0C]
    c.eax = c.eax << 16u;  // 0046A29C shl eax, 0x10
    c.eax = c.eax + c.edx;  // 0046A29F add eax, edx
    c.edx = R32(c.esp + 0x4u);  // 0046A2A1 mov edx, [esp+0x04]
    Push(c, c.eax);  // 0046A2A5 push eax
    Push(c, 0x0u);  // 0046A2A6 push 0x00
    Push(c, c.ecx);  // 0046A2A8 push ecx
    Push(c, c.edx);  // 0046A2A9 push edx
    CallAt(c, 0x00469FC0, 0x0046A2AF);  // 0046A2AA call 0x00469FC0
    c.esp = c.esp + 0x10u;  // 0046A2AF add esp, 0x10
    return Ret(c);  // 0046A2B2 ret
}

// BroLvl_oran_Nop_46A2C0 (0046A2C0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_oran_Nop_46A2C0(X86Context& c) {
    return Ret(c);  // 0046A2C0 ret
}

// BroLvl_oran_Nop_46A2D0 (0046A2D0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_oran_Nop_46A2D0(X86Context& c) {
    return Ret(c);  // 0046A2D0 ret
}

// BroLvl_oran_Nop_46A330 (0046A330): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_oran_Nop_46A330(X86Context& c) {
    return Ret(c);  // 0046A330 ret
}

// BroLvl_oran_LevelApi_Empty74_46BFB0 (0046BFB0): the level callback at +0x74: a tail jump to 0x46BE50 (0x46BE50) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_oran_LevelApi_Empty74_46BFB0(X86Context& c) {
    return Jump(c, 0x0046BE50);  // 0046BFB0 jmp 0x0046BE50
}

// BroLvl_oran_GetEntKey555635D6 (0046FF60): (ent) the value of key 0x555635D6 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_oran_GetEntKey555635D6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0046FF60 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0046FF64 push eax
    CallAt(c, 0x0011DB20, 0x0046FF6A);  // 0046FF65 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0046FF6A add esp, 0x04
    if (c.eax == 0) {  // 0046FF6F jnz 0x0046FF76
        c.eax = 0x922E94u;  // 0046FF71 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 0046FF76 push 0x555635D6
    c.ecx = c.eax;  // 0046FF7B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0046FF82);  // 0046FF7D call 0x00458DA0
    return Ret(c);  // 0046FF82 ret
}

// ScrField_003BEA65_ORAN (0046FF90): (ent) key 0x003BEA65 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_003BEA65_ORAN(X86Context& c) {
    Push(c, c.ecx);  // 0046FF90 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0046FF91 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0046FF95 push esi
    Push(c, c.eax);  // 0046FF96 push eax
    CallAt(c, 0x0011DB20, 0x0046FF9C);  // 0046FF97 call 0x0011DB20
    c.esi = c.eax;  // 0046FF9C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0046FF9E add esp, 0x04
    if (c.esi == 0) {  // 0046FFA3 jnz 0x0046FFAA
        c.esi = 0x922E94u;  // 0046FFA5 mov esi, 0x922E94
    }
    Push(c, 0x3BEA65u);  // 0046FFAA push 0x3BEA65
    c.ecx = c.esi;  // 0046FFAF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0046FFB6);  // 0046FFB1 call 0x0011DB70
    if (c.eax == 0) {  // 0046FFB8 jnz 0x0046FFD5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0046FFBA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0046FFC0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0046FFC4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0046FFC8 push edx
        Push(c, 0x3BEA65u);  // 0046FFC9 push 0x3BEA65
        c.ecx = c.esi;  // 0046FFCE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0046FFD5);  // 0046FFD0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0046FFD5 pop esi
    c.ecx = Pop(c);  // 0046FFD6 pop ecx
    return Ret(c);  // 0046FFD7 ret
}

// BroLvl_oran_GetEntKeyD5C6FAD0 (0046FFE0): (ent) the value of key 0xD5C6FAD0 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_oran_GetEntKeyD5C6FAD0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0046FFE0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0046FFE4 push eax
    CallAt(c, 0x0011DB20, 0x0046FFEA);  // 0046FFE5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0046FFEA add esp, 0x04
    if (c.eax == 0) {  // 0046FFEF jnz 0x0046FFF6
        c.eax = 0x922E94u;  // 0046FFF1 mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0046FFF6 push 0xD5C6FAD0
    c.ecx = c.eax;  // 0046FFFB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00470002);  // 0046FFFD call 0x00458DA0
    return Ret(c);  // 00470002 ret
}

// ScrField_1E04C0EB_ORAN (00470010): (ent) key 0x1E04C0EB of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_1E04C0EB_ORAN(X86Context& c) {
    Push(c, c.ecx);  // 00470010 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00470011 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00470015 push esi
    Push(c, c.eax);  // 00470016 push eax
    CallAt(c, 0x0011DB20, 0x0047001C);  // 00470017 call 0x0011DB20
    c.esi = c.eax;  // 0047001C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0047001E add esp, 0x04
    if (c.esi == 0) {  // 00470023 jnz 0x0047002A
        c.esi = 0x922E94u;  // 00470025 mov esi, 0x922E94
    }
    Push(c, 0x1E04C0EBu);  // 0047002A push 0x1E04C0EB
    c.ecx = c.esi;  // 0047002F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00470036);  // 00470031 call 0x0011DB70
    if (c.eax == 0) {  // 00470038 jnz 0x0047004F
        c.ecx = c.esp + 0x4u;  // 0047003A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0047003E push ecx
        Push(c, 0x1E04C0EBu);  // 0047003F push 0x1E04C0EB
        c.ecx = c.esi;  // 00470044 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 00470046 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0047004F);  // 0047004A call 0x00458E10
    }
    c.esi = Pop(c);  // 0047004F pop esi
    c.ecx = Pop(c);  // 00470050 pop ecx
    return Ret(c);  // 00470051 ret
}

// ScrField_1E04C0EB_IsDefined_ORAN (00470060): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x1E04C0EB naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_stuka_wing_IsDefined_PROLOGUE, 0x00422C90, of PROLOGUE)
void ScrField_1E04C0EB_IsDefined_ORAN(X86Context& c) {
    Push(c, c.edi);  // 00470060 push edi
    c.edi = R32(c.esp + 0x8u);  // 00470061 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00470065 push edi
    CallAt(c, R32(0x922214u), 0x0047006C);  // 00470066 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0047006C add esp, 0x04
    if (c.eax != 0) {  // 00470071 jz 0x00470080
        Push(c, c.edi);  // 00470073 push edi
        CallAt(c, 0x0011DB20, 0x00470079);  // 00470074 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00470079 add esp, 0x04
        if (c.eax != 0) goto loc_00470087;  // 0047007E jnz 0x00470087
    }
    W8(c.esi, uint8_t(0x0u));  // 00470080 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00470083 mov eax, esi
    c.edi = Pop(c);  // 00470085 pop edi
    return Ret(c);  // 00470086 ret
loc_00470087:
    Push(c, 0x1E04C0EBu);  // 00470087 push 0x1E04C0EB
    c.ecx = c.eax;  // 0047008C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00470093);  // 0047008E call 0x0011DB70
    if (c.eax != 0) {  // 00470095 jz 0x0047009B
        c.eax = R32(c.eax);  // 00470097 mov eax, [eax]
        goto loc_0047009D;  // 00470099 jmp 0x0047009D
    }
    c.eax = 0u;  // 0047009B xor eax, eax
loc_0047009D:
    Push(c, c.eax);  // 0047009D push eax
    CallAt(c, R32(0x922214u), 0x004700A4);  // 0047009E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004700A4 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 004700A9 setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 004700AC mov byte ptr [esi], al
    c.eax = c.esi;  // 004700AE mov eax, esi
    c.edi = Pop(c);  // 004700B0 pop edi
    return Ret(c);  // 004700B1 ret
}

// ScrField_0001B6CD_ORAN (004700C0): (ent) key 0x0001B6CD of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_0001B6CD_ORAN(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004700C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 004700C4 push esi
    Push(c, c.eax);  // 004700C5 push eax
    CallAt(c, 0x0011DB20, 0x004700CB);  // 004700C6 call 0x0011DB20
    c.esi = c.eax;  // 004700CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 004700CD add esp, 0x04
    if (c.esi == 0) {  // 004700D2 jnz 0x004700D9
        c.esi = 0x922E94u;  // 004700D4 mov esi, 0x922E94
    }
    Push(c, 0x1B6CDu);  // 004700D9 push 0x1B6CD
    c.ecx = c.esi;  // 004700DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004700E5);  // 004700E0 call 0x0011DB70
    if (c.eax == 0) {  // 004700E7 jnz 0x004700FB
        c.eax = R32(0x922EC0u);  // 004700E9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 004700EE push eax
        Push(c, 0x1B6CDu);  // 004700EF push 0x1B6CD
        c.ecx = c.esi;  // 004700F4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004700FB);  // 004700F6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004700FB pop esi
    return Ret(c);  // 004700FC ret
}

// ScrField_85AE1DDC_ORAN (00470100): (ent) key 0x85AE1DDC of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_85AE1DDC_ORAN(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00470100 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00470104 push esi
    Push(c, c.eax);  // 00470105 push eax
    CallAt(c, 0x0011DB20, 0x0047010B);  // 00470106 call 0x0011DB20
    c.esi = c.eax;  // 0047010B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0047010D add esp, 0x04
    if (c.esi == 0) {  // 00470112 jnz 0x00470119
        c.esi = 0x922E94u;  // 00470114 mov esi, 0x922E94
    }
    Push(c, 0x85AE1DDCu);  // 00470119 push 0x85AE1DDC
    c.ecx = c.esi;  // 0047011E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00470125);  // 00470120 call 0x0011DB70
    if (c.eax == 0) {  // 00470127 jnz 0x0047013B
        c.eax = R32(0x922EC0u);  // 00470129 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0047012E push eax
        Push(c, 0x85AE1DDCu);  // 0047012F push 0x85AE1DDC
        c.ecx = c.esi;  // 00470134 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0047013B);  // 00470136 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0047013B pop esi
    return Ret(c);  // 0047013C ret
}

// ScrField_85AE1DDC_IsDefined_ORAN (00470140): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x85AE1DDC naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_firing_IsDefined_PROLOGUE, 0x00422FD0, of PROLOGUE)
void ScrField_85AE1DDC_IsDefined_ORAN(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 00470140 push edi
    c.edi = R32(c.esp + 0x8u);  // 00470141 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00470145 push edi
    CallAt(c, R32(0x922214u), 0x0047014C);  // 00470146 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0047014C add esp, 0x04
    if (c.eax != 0) {  // 00470151 jz 0x00470160
        Push(c, c.edi);  // 00470153 push edi
        CallAt(c, 0x0011DB20, 0x00470159);  // 00470154 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00470159 add esp, 0x04
        if (c.eax != 0) goto loc_00470167;  // 0047015E jnz 0x00470167
    }
    W8(c.esi, uint8_t(0x0u));  // 00470160 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00470163 mov eax, esi
    c.edi = Pop(c);  // 00470165 pop edi
    return Ret(c);  // 00470166 ret
loc_00470167:
    Push(c, 0x85AE1DDCu);  // 00470167 push 0x85AE1DDC
    c.ecx = c.eax;  // 0047016C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00470173);  // 0047016E call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00470175 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0047017B jz 0x0047018A
        c.eax = R32(c.eax);  // 0047017D mov eax, [eax]
        SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 00470181 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00470184 mov byte ptr [esi], al
        c.eax = c.esi;  // 00470186 mov eax, esi
        c.edi = Pop(c);  // 00470188 pop edi
        return Ret(c);  // 00470189 ret
    }
    c.eax = c.ecx;  // 0047018A mov eax, ecx
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0047018E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00470191 mov byte ptr [esi], al
    c.eax = c.esi;  // 00470193 mov eax, esi
    c.edi = Pop(c);  // 00470195 pop edi
    return Ret(c);  // 00470196 ret
}

// ScrField_2DEF95A4_ORAN (004701A0): (ent) key 0x2DEF95A4 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_2DEF95A4_ORAN(X86Context& c) {
    Push(c, c.ecx);  // 004701A0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004701A1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004701A5 push esi
    Push(c, c.eax);  // 004701A6 push eax
    CallAt(c, 0x0011DB20, 0x004701AC);  // 004701A7 call 0x0011DB20
    c.esi = c.eax;  // 004701AC mov esi, eax
    c.esp = c.esp + 0x4u;  // 004701AE add esp, 0x04
    if (c.esi == 0) {  // 004701B3 jnz 0x004701BA
        c.esi = 0x922E94u;  // 004701B5 mov esi, 0x922E94
    }
    Push(c, 0x2DEF95A4u);  // 004701BA push 0x2DEF95A4
    c.ecx = c.esi;  // 004701BF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004701C6);  // 004701C1 call 0x0011DB70
    if (c.eax == 0) {  // 004701C8 jnz 0x004701E5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004701CA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 004701D0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 004701D4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 004701D8 push edx
        Push(c, 0x2DEF95A4u);  // 004701D9 push 0x2DEF95A4
        c.ecx = c.esi;  // 004701DE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004701E5);  // 004701E0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004701E5 pop esi
    c.ecx = Pop(c);  // 004701E6 pop ecx
    return Ret(c);  // 004701E7 ret
}

// BroLvl_oran_InitEntKeyFD2768EA (004701F0): (ent) key 0xFD2768EA of the entity's script object (the empty table 0x922E94 when it has none) set to -1 (ScriptKeyTable_Set) when ScriptKeyTable_Find does not have it (the same code as BroLvl_prologue_InitEntKey714CEA67, 0x00422B60, of PROLOGUE)
void BroLvl_oran_InitEntKeyFD2768EA(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004701F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 004701F4 push esi
    Push(c, c.eax);  // 004701F5 push eax
    CallAt(c, 0x0011DB20, 0x004701FB);  // 004701F6 call 0x0011DB20
    c.esi = c.eax;  // 004701FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 004701FD add esp, 0x04
    if (c.esi == 0) {  // 00470202 jnz 0x00470209
        c.esi = 0x922E94u;  // 00470204 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00470209 push 0xFD2768EA
    c.ecx = c.esi;  // 0047020E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00470215);  // 00470210 call 0x0011DB70
    if (c.eax == 0) {  // 00470217 jnz 0x00470227
        Push(c, 0xFFFFFFFFu);  // 00470219 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 0047021B push 0xFD2768EA
        c.ecx = c.esi;  // 00470220 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00470227);  // 00470222 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00470227 pop esi
    return Ret(c);  // 00470228 ret
}

// ScrField_FD2768EA_IsSet_ORAN (00470230): (esi result; ent) *result = 1 when ent is valid (0x922214) with a script object holding key 0xFD2768EA not -1, else 0; returns result (the same code as ScrField_h714cea67_IsSet_PROLOGUE, 0x00422BA0, of PROLOGUE)
void ScrField_FD2768EA_IsSet_ORAN(X86Context& c) {
    Push(c, c.edi);  // 00470230 push edi
    c.edi = R32(c.esp + 0x8u);  // 00470231 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00470235 push edi
    CallAt(c, R32(0x922214u), 0x0047023C);  // 00470236 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0047023C add esp, 0x04
    if (c.eax != 0) {  // 00470241 jz 0x00470250
        Push(c, c.edi);  // 00470243 push edi
        CallAt(c, 0x0011DB20, 0x00470249);  // 00470244 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00470249 add esp, 0x04
        if (c.eax != 0) goto loc_00470257;  // 0047024E jnz 0x00470257
    }
    W8(c.esi, uint8_t(0x0u));  // 00470250 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00470253 mov eax, esi
    c.edi = Pop(c);  // 00470255 pop edi
    return Ret(c);  // 00470256 ret
loc_00470257:
    Push(c, 0xFD2768EAu);  // 00470257 push 0xFD2768EA
    c.ecx = c.eax;  // 0047025C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00470263);  // 0047025E call 0x0011DB70
    if (c.eax != 0) {  // 00470265 jz 0x00470275
        c.eax = R32(c.eax);  // 00470267 mov eax, [eax]
        SetLow8(c.eax, (c.eax != 0xFFFFFFFFu) ? 1u : 0u);  // 0047026C setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0047026F mov byte ptr [esi], al
        c.eax = c.esi;  // 00470271 mov eax, esi
        c.edi = Pop(c);  // 00470273 pop edi
        return Ret(c);  // 00470274 ret
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 00470275 or eax, 0xFFFFFFFF
    SetLow8(c.eax, (c.eax != 0xFFFFFFFFu) ? 1u : 0u);  // 0047027B setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0047027E mov byte ptr [esi], al
    c.eax = c.esi;  // 00470280 mov eax, esi
    c.edi = Pop(c);  // 00470282 pop edi
    return Ret(c);  // 00470283 ret
}

// ScrField_44AF95A3_ORAN (00470290): (ent) key 0x44AF95A3 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_44AF95A3_ORAN(X86Context& c) {
    Push(c, c.ecx);  // 00470290 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00470291 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00470295 push esi
    Push(c, c.eax);  // 00470296 push eax
    CallAt(c, 0x0011DB20, 0x0047029C);  // 00470297 call 0x0011DB20
    c.esi = c.eax;  // 0047029C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0047029E add esp, 0x04
    if (c.esi == 0) {  // 004702A3 jnz 0x004702AA
        c.esi = 0x922E94u;  // 004702A5 mov esi, 0x922E94
    }
    Push(c, 0x44AF95A3u);  // 004702AA push 0x44AF95A3
    c.ecx = c.esi;  // 004702AF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004702B6);  // 004702B1 call 0x0011DB70
    if (c.eax == 0) {  // 004702B8 jnz 0x004702D5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004702BA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 004702C0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 004702C4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 004702C8 push edx
        Push(c, 0x44AF95A3u);  // 004702C9 push 0x44AF95A3
        c.ecx = c.esi;  // 004702CE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004702D5);  // 004702D0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004702D5 pop esi
    c.ecx = Pop(c);  // 004702D6 pop ecx
    return Ret(c);  // 004702D7 ret
}

// ScrField_19C98AF3_ORAN (004702E0): (ent) key 0x19C98AF3 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_19C98AF3_ORAN(X86Context& c) {
    Push(c, c.ecx);  // 004702E0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004702E1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004702E5 push esi
    Push(c, c.eax);  // 004702E6 push eax
    CallAt(c, 0x0011DB20, 0x004702EC);  // 004702E7 call 0x0011DB20
    c.esi = c.eax;  // 004702EC mov esi, eax
    c.esp = c.esp + 0x4u;  // 004702EE add esp, 0x04
    if (c.esi == 0) {  // 004702F3 jnz 0x004702FA
        c.esi = 0x922E94u;  // 004702F5 mov esi, 0x922E94
    }
    Push(c, 0x19C98AF3u);  // 004702FA push 0x19C98AF3
    c.ecx = c.esi;  // 004702FF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00470306);  // 00470301 call 0x0011DB70
    if (c.eax == 0) {  // 00470308 jnz 0x00470325
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0047030A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00470310 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00470314 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00470318 push edx
        Push(c, 0x19C98AF3u);  // 00470319 push 0x19C98AF3
        c.ecx = c.esi;  // 0047031E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00470325);  // 00470320 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00470325 pop esi
    c.ecx = Pop(c);  // 00470326 pop ecx
    return Ret(c);  // 00470327 ret
}

// ScrField_94CE1DDC_ORAN (00470330): (ent) key 0x94CE1DDC of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_94CE1DDC_ORAN(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00470330 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00470334 push esi
    Push(c, c.eax);  // 00470335 push eax
    CallAt(c, 0x0011DB20, 0x0047033B);  // 00470336 call 0x0011DB20
    c.esi = c.eax;  // 0047033B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0047033D add esp, 0x04
    if (c.esi == 0) {  // 00470342 jnz 0x00470349
        c.esi = 0x922E94u;  // 00470344 mov esi, 0x922E94
    }
    Push(c, 0x94CE1DDCu);  // 00470349 push 0x94CE1DDC
    c.ecx = c.esi;  // 0047034E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00470355);  // 00470350 call 0x0011DB70
    if (c.eax == 0) {  // 00470357 jnz 0x0047036B
        c.eax = R32(0x922EC0u);  // 00470359 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0047035E push eax
        Push(c, 0x94CE1DDCu);  // 0047035F push 0x94CE1DDC
        c.ecx = c.esi;  // 00470364 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0047036B);  // 00470366 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0047036B pop esi
    return Ret(c);  // 0047036C ret
}

// ScrField_94CE1DDC_IsDefined_ORAN (00470370): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x94CE1DDC naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_firing_IsDefined_PROLOGUE, 0x00422FD0, of PROLOGUE)
void ScrField_94CE1DDC_IsDefined_ORAN(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 00470370 push edi
    c.edi = R32(c.esp + 0x8u);  // 00470371 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00470375 push edi
    CallAt(c, R32(0x922214u), 0x0047037C);  // 00470376 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0047037C add esp, 0x04
    if (c.eax != 0) {  // 00470381 jz 0x00470390
        Push(c, c.edi);  // 00470383 push edi
        CallAt(c, 0x0011DB20, 0x00470389);  // 00470384 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00470389 add esp, 0x04
        if (c.eax != 0) goto loc_00470397;  // 0047038E jnz 0x00470397
    }
    W8(c.esi, uint8_t(0x0u));  // 00470390 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00470393 mov eax, esi
    c.edi = Pop(c);  // 00470395 pop edi
    return Ret(c);  // 00470396 ret
loc_00470397:
    Push(c, 0x94CE1DDCu);  // 00470397 push 0x94CE1DDC
    c.ecx = c.eax;  // 0047039C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x004703A3);  // 0047039E call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 004703A5 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 004703AB jz 0x004703BA
        c.eax = R32(c.eax);  // 004703AD mov eax, [eax]
        SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 004703B1 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 004703B4 mov byte ptr [esi], al
        c.eax = c.esi;  // 004703B6 mov eax, esi
        c.edi = Pop(c);  // 004703B8 pop edi
        return Ret(c);  // 004703B9 ret
    }
    c.eax = c.ecx;  // 004703BA mov eax, ecx
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 004703BE setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 004703C1 mov byte ptr [esi], al
    c.eax = c.esi;  // 004703C3 mov eax, esi
    c.edi = Pop(c);  // 004703C5 pop edi
    return Ret(c);  // 004703C6 ret
}

// ScrField_B9F3D493_ORAN (004703D0): (ent) key 0xB9F3D493 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_B9F3D493_ORAN(X86Context& c) {
    Push(c, c.ecx);  // 004703D0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004703D1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004703D5 push esi
    Push(c, c.eax);  // 004703D6 push eax
    CallAt(c, 0x0011DB20, 0x004703DC);  // 004703D7 call 0x0011DB20
    c.esi = c.eax;  // 004703DC mov esi, eax
    c.esp = c.esp + 0x4u;  // 004703DE add esp, 0x04
    if (c.esi == 0) {  // 004703E3 jnz 0x004703EA
        c.esi = 0x922E94u;  // 004703E5 mov esi, 0x922E94
    }
    Push(c, 0xB9F3D493u);  // 004703EA push 0xB9F3D493
    c.ecx = c.esi;  // 004703EF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004703F6);  // 004703F1 call 0x0011DB70
    if (c.eax == 0) {  // 004703F8 jnz 0x00470415
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004703FA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00470400 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00470404 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00470408 push edx
        Push(c, 0xB9F3D493u);  // 00470409 push 0xB9F3D493
        c.ecx = c.esi;  // 0047040E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00470415);  // 00470410 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00470415 pop esi
    c.ecx = Pop(c);  // 00470416 pop ecx
    return Ret(c);  // 00470417 ret
}

// ScrField_E3889522_ORAN (00470420): (ent) key 0xE3889522 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_E3889522_ORAN(X86Context& c) {
    Push(c, c.ecx);  // 00470420 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00470421 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00470425 push esi
    Push(c, c.eax);  // 00470426 push eax
    CallAt(c, 0x0011DB20, 0x0047042C);  // 00470427 call 0x0011DB20
    c.esi = c.eax;  // 0047042C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0047042E add esp, 0x04
    if (c.esi == 0) {  // 00470433 jnz 0x0047043A
        c.esi = 0x922E94u;  // 00470435 mov esi, 0x922E94
    }
    Push(c, 0xE3889522u);  // 0047043A push 0xE3889522
    c.ecx = c.esi;  // 0047043F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00470446);  // 00470441 call 0x0011DB70
    if (c.eax == 0) {  // 00470448 jnz 0x00470465
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0047044A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00470450 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00470454 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00470458 push edx
        Push(c, 0xE3889522u);  // 00470459 push 0xE3889522
        c.ecx = c.esi;  // 0047045E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00470465);  // 00470460 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00470465 pop esi
    c.ecx = Pop(c);  // 00470466 pop ecx
    return Ret(c);  // 00470467 ret
}

// ScrField_A3E9607C_ORAN (00470470): (ent) key 0xA3E9607C of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_A3E9607C_ORAN(X86Context& c) {
    Push(c, c.ecx);  // 00470470 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00470471 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00470475 push esi
    Push(c, c.eax);  // 00470476 push eax
    CallAt(c, 0x0011DB20, 0x0047047C);  // 00470477 call 0x0011DB20
    c.esi = c.eax;  // 0047047C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0047047E add esp, 0x04
    if (c.esi == 0) {  // 00470483 jnz 0x0047048A
        c.esi = 0x922E94u;  // 00470485 mov esi, 0x922E94
    }
    Push(c, 0xA3E9607Cu);  // 0047048A push 0xA3E9607C
    c.ecx = c.esi;  // 0047048F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00470496);  // 00470491 call 0x0011DB70
    if (c.eax == 0) {  // 00470498 jnz 0x004704B5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0047049A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 004704A0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 004704A4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 004704A8 push edx
        Push(c, 0xA3E9607Cu);  // 004704A9 push 0xA3E9607C
        c.ecx = c.esi;  // 004704AE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004704B5);  // 004704B0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004704B5 pop esi
    c.ecx = Pop(c);  // 004704B6 pop ecx
    return Ret(c);  // 004704B7 ret
}

// ScrField_553B0140_ORAN (004704C0): (ent) key 0x553B0140 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_553B0140_ORAN(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004704C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 004704C4 push esi
    Push(c, c.eax);  // 004704C5 push eax
    CallAt(c, 0x0011DB20, 0x004704CB);  // 004704C6 call 0x0011DB20
    c.esi = c.eax;  // 004704CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 004704CD add esp, 0x04
    if (c.esi == 0) {  // 004704D2 jnz 0x004704D9
        c.esi = 0x922E94u;  // 004704D4 mov esi, 0x922E94
    }
    Push(c, 0x553B0140u);  // 004704D9 push 0x553B0140
    c.ecx = c.esi;  // 004704DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004704E5);  // 004704E0 call 0x0011DB70
    if (c.eax == 0) {  // 004704E7 jnz 0x004704FB
        c.eax = R32(0x922EC0u);  // 004704E9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 004704EE push eax
        Push(c, 0x553B0140u);  // 004704EF push 0x553B0140
        c.ecx = c.esi;  // 004704F4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004704FB);  // 004704F6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004704FB pop esi
    return Ret(c);  // 004704FC ret
}

// ScrField_553B0140_IsDefined_ORAN (00470500): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x553B0140 naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_firing_IsDefined_PROLOGUE, 0x00422FD0, of PROLOGUE)
void ScrField_553B0140_IsDefined_ORAN(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 00470500 push edi
    c.edi = R32(c.esp + 0x8u);  // 00470501 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00470505 push edi
    CallAt(c, R32(0x922214u), 0x0047050C);  // 00470506 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0047050C add esp, 0x04
    if (c.eax != 0) {  // 00470511 jz 0x00470520
        Push(c, c.edi);  // 00470513 push edi
        CallAt(c, 0x0011DB20, 0x00470519);  // 00470514 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00470519 add esp, 0x04
        if (c.eax != 0) goto loc_00470527;  // 0047051E jnz 0x00470527
    }
    W8(c.esi, uint8_t(0x0u));  // 00470520 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00470523 mov eax, esi
    c.edi = Pop(c);  // 00470525 pop edi
    return Ret(c);  // 00470526 ret
loc_00470527:
    Push(c, 0x553B0140u);  // 00470527 push 0x553B0140
    c.ecx = c.eax;  // 0047052C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00470533);  // 0047052E call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00470535 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0047053B jz 0x0047054A
        c.eax = R32(c.eax);  // 0047053D mov eax, [eax]
        SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 00470541 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00470544 mov byte ptr [esi], al
        c.eax = c.esi;  // 00470546 mov eax, esi
        c.edi = Pop(c);  // 00470548 pop edi
        return Ret(c);  // 00470549 ret
    }
    c.eax = c.ecx;  // 0047054A mov eax, ecx
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0047054E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00470551 mov byte ptr [esi], al
    c.eax = c.esi;  // 00470553 mov eax, esi
    c.edi = Pop(c);  // 00470555 pop edi
    return Ret(c);  // 00470556 ret
}

// ScrField_6E4EE086_ORAN (00470560): (ent) key 0x6E4EE086 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_6E4EE086_ORAN(X86Context& c) {
    Push(c, c.ecx);  // 00470560 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00470561 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00470565 push esi
    Push(c, c.eax);  // 00470566 push eax
    CallAt(c, 0x0011DB20, 0x0047056C);  // 00470567 call 0x0011DB20
    c.esi = c.eax;  // 0047056C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0047056E add esp, 0x04
    if (c.esi == 0) {  // 00470573 jnz 0x0047057A
        c.esi = 0x922E94u;  // 00470575 mov esi, 0x922E94
    }
    Push(c, 0x6E4EE086u);  // 0047057A push 0x6E4EE086
    c.ecx = c.esi;  // 0047057F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00470586);  // 00470581 call 0x0011DB70
    if (c.eax == 0) {  // 00470588 jnz 0x004705A5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0047058A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00470590 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00470594 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00470598 push edx
        Push(c, 0x6E4EE086u);  // 00470599 push 0x6E4EE086
        c.ecx = c.esi;  // 0047059E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004705A5);  // 004705A0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004705A5 pop esi
    c.ecx = Pop(c);  // 004705A6 pop ecx
    return Ret(c);  // 004705A7 ret
}

// ScrField_16257847_ORAN (00470610): (ent) key 0x16257847 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_16257847_ORAN(X86Context& c) {
    Push(c, c.ecx);  // 00470610 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00470611 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00470615 push esi
    Push(c, c.eax);  // 00470616 push eax
    CallAt(c, 0x0011DB20, 0x0047061C);  // 00470617 call 0x0011DB20
    c.esi = c.eax;  // 0047061C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0047061E add esp, 0x04
    if (c.esi == 0) {  // 00470623 jnz 0x0047062A
        c.esi = 0x922E94u;  // 00470625 mov esi, 0x922E94
    }
    Push(c, 0x16257847u);  // 0047062A push 0x16257847
    c.ecx = c.esi;  // 0047062F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00470636);  // 00470631 call 0x0011DB70
    if (c.eax == 0) {  // 00470638 jnz 0x00470655
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0047063A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00470640 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00470644 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00470648 push edx
        Push(c, 0x16257847u);  // 00470649 push 0x16257847
        c.ecx = c.esi;  // 0047064E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00470655);  // 00470650 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00470655 pop esi
    c.ecx = Pop(c);  // 00470656 pop ecx
    return Ret(c);  // 00470657 ret
}

// ScrField_C4DEF844_ORAN (00470660): (ent) key 0xC4DEF844 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_C4DEF844_ORAN(X86Context& c) {
    Push(c, c.ecx);  // 00470660 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00470661 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00470665 push esi
    Push(c, c.eax);  // 00470666 push eax
    CallAt(c, 0x0011DB20, 0x0047066C);  // 00470667 call 0x0011DB20
    c.esi = c.eax;  // 0047066C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0047066E add esp, 0x04
    if (c.esi == 0) {  // 00470673 jnz 0x0047067A
        c.esi = 0x922E94u;  // 00470675 mov esi, 0x922E94
    }
    Push(c, 0xC4DEF844u);  // 0047067A push 0xC4DEF844
    c.ecx = c.esi;  // 0047067F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00470686);  // 00470681 call 0x0011DB70
    if (c.eax == 0) {  // 00470688 jnz 0x004706A5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0047068A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00470690 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00470694 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00470698 push edx
        Push(c, 0xC4DEF844u);  // 00470699 push 0xC4DEF844
        c.ecx = c.esi;  // 0047069E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004706A5);  // 004706A0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004706A5 pop esi
    c.ecx = Pop(c);  // 004706A6 pop ecx
    return Ret(c);  // 004706A7 ret
}

// BroLvl_oran_LevelApi_Empty74_4890F0 (004890F0): the level callback at +0x74: a tail jump to 0x4885B0 (0x4885B0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_oran_LevelApi_Empty74_4890F0(X86Context& c) {
    return Jump(c, 0x004885B0);  // 004890F0 jmp 0x004885B0
}

// BroLvl_oran_SetVarAccessors (004A33C0): (table) the level variable accessors put in the table's slots +0x14 to +0x50 (0x4B3110 to 0x4B3660) (the same code as BroLvl_prologue_SetVarAccessors, 0x004533D0, of PROLOGUE)
void BroLvl_oran_SetVarAccessors(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004A33C0 mov eax, [esp+0x04]
    W32(c.eax + 0x14u, 0x4B3110u);  // 004A33C4 mov dword ptr [eax+0x14], 0x4B3110
    W32(c.eax + 0x18u, 0x4B31D0u);  // 004A33CB mov dword ptr [eax+0x18], 0x4B31D0
    W32(c.eax + 0x1Cu, 0x4B3270u);  // 004A33D2 mov dword ptr [eax+0x1C], 0x4B3270
    W32(c.eax + 0x20u, 0x4B32B0u);  // 004A33D9 mov dword ptr [eax+0x20], 0x4B32B0
    W32(c.eax + 0x24u, 0x4B32E0u);  // 004A33E0 mov dword ptr [eax+0x24], 0x4B32E0
    W32(c.eax + 0x28u, 0x4B3330u);  // 004A33E7 mov dword ptr [eax+0x28], 0x4B3330
    W32(c.eax + 0x2Cu, 0x4B3360u);  // 004A33EE mov dword ptr [eax+0x2C], 0x4B3360
    W32(c.eax + 0x30u, 0x4B33A0u);  // 004A33F5 mov dword ptr [eax+0x30], 0x4B33A0
    W32(c.eax + 0x34u, 0x4B33D0u);  // 004A33FC mov dword ptr [eax+0x34], 0x4B33D0
    W32(c.eax + 0x38u, 0x4B3490u);  // 004A3403 mov dword ptr [eax+0x38], 0x4B3490
    W32(c.eax + 0x3Cu, 0x4B3530u);  // 004A340A mov dword ptr [eax+0x3C], 0x4B3530
    W32(c.eax + 0x40u, 0x4B3570u);  // 004A3411 mov dword ptr [eax+0x40], 0x4B3570
    W32(c.eax + 0x44u, 0x4B35A0u);  // 004A3418 mov dword ptr [eax+0x44], 0x4B35A0
    W32(c.eax + 0x48u, 0x4B35F0u);  // 004A341F mov dword ptr [eax+0x48], 0x4B35F0
    W32(c.eax + 0x4Cu, 0x4B3620u);  // 004A3426 mov dword ptr [eax+0x4C], 0x4B3620
    W32(c.eax + 0x50u, 0x4B3660u);  // 004A342D mov dword ptr [eax+0x50], 0x4B3660
    return Ret(c);  // 004A3434 ret
}

// std_fill_u32_ORAN (004AFBA0): (first, last, value*) each word from first up to last set to *value; returns last (the same code as std_fill_u32_PROLOGUE, 0x00458F40, of PROLOGUE)
void std_fill_u32_ORAN(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004AFBA0 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 004AFBA4 mov ecx, [esp+0x08]
    if (c.eax == c.ecx) goto loc_004AFBBD;  // 004AFBAA jz 0x004AFBBD
    c.edx = R32(c.esp + 0xCu);  // 004AFBAC mov edx, [esp+0x0C]
    Push(c, c.esi);  // 004AFBB0 push esi
loc_004AFBB1:
    c.esi = R32(c.edx);  // 004AFBB1 mov esi, [edx]
    W32(c.eax, c.esi);  // 004AFBB3 mov [eax], esi
    c.eax = c.eax + 0x4u;  // 004AFBB5 add eax, 0x04
    if (c.eax != c.ecx) goto loc_004AFBB1;  // 004AFBBA jnz 0x004AFBB1
    c.esi = Pop(c);  // 004AFBBC pop esi
loc_004AFBBD:
    return Ret(c);  // 004AFBBD ret
}

// AeThreadFunctor2_ent_i_Invoke_ORAN (004AFBC0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor2_ent_i_Invoke, 0x00459090, of PROLOGUE)
void AeThreadFunctor2_ent_i_Invoke_ORAN(X86Context& c) {
    c.eax = R32(c.ecx + 0xCu);  // 004AFBC0 mov eax, [ecx+0x0C]
    c.edx = R32(c.ecx + 0x8u);  // 004AFBC3 mov edx, [ecx+0x08]
    Push(c, c.eax);  // 004AFBC6 push eax
    Push(c, c.ecx);  // 004AFBC7 push ecx
    c.eax = c.esp;  // 004AFBC8 mov eax, esp
    W32(c.eax, c.edx);  // 004AFBCA mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x004AFBCF);  // 004AFBCC call [ecx+0x04]
    c.esp = c.esp + 0x8u;  // 004AFBCF add esp, 0x08
    return Ret(c);  // 004AFBD2 ret
}

// AeThreadFunctor3_ent_str_f_ORAN_Ctor (004AFE20): (ecx functor; the thread's arguments; ret 0x10) a script thread functor made: vtable 0x7F8F70, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor (the same code as AeThreadFunctor3_ent_str_f_PROLOGUE_Ctor, 0x00459440, of PROLOGUE)
void AeThreadFunctor3_ent_str_f_ORAN_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004AFE20 push 0xFFFFFFFF
    Push(c, 0x343138u);  // 004AFE22 push 0x343138
    c.eax = R32(c.fs_base);  // 004AFE27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004AFE2D push eax
    W32(c.fs_base, c.esp);  // 004AFE2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004AFE35 push ecx
    Push(c, c.esi);  // 004AFE36 push esi
    c.esi = c.ecx;  // 004AFE37 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004AFE39 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 004AFE3D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 004AFE41 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 004AFE45 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 004AFE48 mov eax, [esp+0x20]
    W32(c.esi, 0x7F8F70u);  // 004AFE4C mov dword ptr [esi], 0x7F8F70
    c.edx = R32(c.ecx);  // 004AFE52 mov edx, [ecx]
    Push(c, c.eax);  // 004AFE54 push eax
    c.ecx = c.esi + 0xCu;  // 004AFE55 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 004AFE58 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 004AFE60 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x004AFE68);  // 004AFE63 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 004AFE68 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 004AFE6C mov edx, [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 004AFE6E mov ecx, [esp+0x08]
    W32(c.esi + 0x10u, c.edx);  // 004AFE72 mov [esi+0x10], edx
    c.eax = c.esi;  // 004AFE75 mov eax, esi
    c.esi = Pop(c);  // 004AFE77 pop esi
    W32(c.fs_base, c.ecx);  // 004AFE78 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004AFE7F add esp, 0x10
    return Ret(c, 0x10);  // 004AFE82 ret 0x10
}

// AeThreadFunctor3_ent_str_f_ORAN_Ctor_4AFE90 (004AFE90): (ecx functor; the thread's arguments; ret 0x10) a script thread functor made: vtable 0x7F8F7C, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor (the same code as AeThreadFunctor3_ent_str_f_PROLOGUE_Ctor, 0x00459440, of PROLOGUE)
void AeThreadFunctor3_ent_str_f_ORAN_Ctor_4AFE90(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004AFE90 push 0xFFFFFFFF
    Push(c, 0x343138u);  // 004AFE92 push 0x343138
    c.eax = R32(c.fs_base);  // 004AFE97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004AFE9D push eax
    W32(c.fs_base, c.esp);  // 004AFE9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004AFEA5 push ecx
    Push(c, c.esi);  // 004AFEA6 push esi
    c.esi = c.ecx;  // 004AFEA7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004AFEA9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 004AFEAD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 004AFEB1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 004AFEB5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 004AFEB8 mov eax, [esp+0x20]
    W32(c.esi, 0x7F8F7Cu);  // 004AFEBC mov dword ptr [esi], 0x7F8F7C
    c.edx = R32(c.ecx);  // 004AFEC2 mov edx, [ecx]
    Push(c, c.eax);  // 004AFEC4 push eax
    c.ecx = c.esi + 0xCu;  // 004AFEC5 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 004AFEC8 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 004AFED0 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x004AFED8);  // 004AFED3 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 004AFED8 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 004AFEDC mov edx, [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 004AFEDE mov ecx, [esp+0x08]
    W32(c.esi + 0x10u, c.edx);  // 004AFEE2 mov [esi+0x10], edx
    c.eax = c.esi;  // 004AFEE5 mov eax, esi
    c.esi = Pop(c);  // 004AFEE7 pop esi
    W32(c.fs_base, c.ecx);  // 004AFEE8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004AFEEF add esp, 0x10
    return Ret(c, 0x10);  // 004AFEF2 ret 0x10
}

// AeThreadFunctor3_ent_str_f_Invoke_ORAN (004AFF00): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor3_ent_str_f_Invoke, 0x004594B0, of PROLOGUE)
void AeThreadFunctor3_ent_str_f_Invoke_ORAN(X86Context& c) {
    Push(c, c.ecx);  // 004AFF00 push ecx
    Push(c, c.esi);  // 004AFF01 push esi
    c.esi = c.ecx;  // 004AFF02 mov esi, ecx
    c.eax = R32(c.esi + 0x10u);  // 004AFF04 mov eax, [esi+0x10]
    Push(c, c.eax);  // 004AFF07 push eax
    Push(c, c.ecx);  // 004AFF08 push ecx
    c.edx = c.esi + 0xCu;  // 004AFF09 lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 004AFF0C mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 004AFF0E mov [esp+0x0C], esp
    Push(c, c.edx);  // 004AFF12 push edx
    CallAt(c, 0x0011D5E0, 0x004AFF18);  // 004AFF13 call 0x0011D5E0
    Push(c, c.ecx);  // 004AFF18 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 004AFF19 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 004AFF1C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004AFF1E mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004AFF22 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x004AFF27);  // 004AFF24 call [esi+0x04]
    c.esp = c.esp + 0xCu;  // 004AFF27 add esp, 0x0C
    c.esi = Pop(c);  // 004AFF2A pop esi
    c.ecx = Pop(c);  // 004AFF2B pop ecx
    return Ret(c);  // 004AFF2C ret
}

// AeThreadFunctor3_ent_ent_str_ORAN_Ctor (004B0030): (ecx functor; the thread's arguments; ret 0x10) a script thread functor made: vtable 0x7F8F94, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor (the same code as AeThreadFunctor3_ent_ent_str_PROLOGUE_Ctor, 0x00459B70, of PROLOGUE)
void AeThreadFunctor3_ent_ent_str_ORAN_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B0030 push 0xFFFFFFFF
    Push(c, 0x343138u);  // 004B0032 push 0x343138
    c.eax = R32(c.fs_base);  // 004B0037 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B003D push eax
    W32(c.fs_base, c.esp);  // 004B003E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B0045 push ecx
    Push(c, c.esi);  // 004B0046 push esi
    c.esi = c.ecx;  // 004B0047 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004B0049 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 004B004D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B0051 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 004B0055 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 004B0058 mov eax, [esp+0x20]
    W32(c.esi, 0x7F8F94u);  // 004B005C mov dword ptr [esi], 0x7F8F94
    c.edx = R32(c.ecx);  // 004B0062 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 004B0064 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 004B0067 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 004B0069 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 004B006D mov [esi+0x0C], ecx
    Push(c, c.edx);  // 004B0070 push edx
    c.ecx = c.esi + 0x10u;  // 004B0071 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 004B0074 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x004B0081);  // 004B007C call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 004B0081 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 004B0085 mov eax, esi
    c.esi = Pop(c);  // 004B0087 pop esi
    W32(c.fs_base, c.ecx);  // 004B0088 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004B008F add esp, 0x10
    return Ret(c, 0x10);  // 004B0092 ret 0x10
}

// AeThreadFunctor3_ent_f_ent_Invoke_ORAN (004B0120): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor3_ent_f_ent_Invoke, 0x00459CC0, of PROLOGUE)
void AeThreadFunctor3_ent_f_ent_Invoke_ORAN(X86Context& c) {
    c.edx = R32(c.ecx + 0x10u);  // 004B0120 mov edx, [ecx+0x10]
    Push(c, c.ecx);  // 004B0123 push ecx
    c.eax = c.esp;  // 004B0124 mov eax, esp
    W32(c.eax, c.edx);  // 004B0126 mov [eax], edx
    c.eax = R32(c.ecx + 0xCu);  // 004B0128 mov eax, [ecx+0x0C]
    c.edx = R32(c.ecx + 0x8u);  // 004B012B mov edx, [ecx+0x08]
    Push(c, c.eax);  // 004B012E push eax
    Push(c, c.ecx);  // 004B012F push ecx
    c.eax = c.esp;  // 004B0130 mov eax, esp
    W32(c.eax, c.edx);  // 004B0132 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x004B0137);  // 004B0134 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 004B0137 add esp, 0x0C
    return Ret(c);  // 004B013A ret
}

// AeThreadFunctor4_ent_str_f_f_ORAN_Ctor (004B0140): (ecx functor; the thread's arguments; ret 0x14) a script thread functor made: vtable 0x7F8FC4, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor (the same code as AeThreadFunctor4_ent_str_f_f_PROLOGUE_Ctor, 0x004599C0, of PROLOGUE)
void AeThreadFunctor4_ent_str_f_f_ORAN_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B0140 push 0xFFFFFFFF
    Push(c, 0x343138u);  // 004B0142 push 0x343138
    c.eax = R32(c.fs_base);  // 004B0147 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B014D push eax
    W32(c.fs_base, c.esp);  // 004B014E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B0155 push ecx
    Push(c, c.esi);  // 004B0156 push esi
    c.esi = c.ecx;  // 004B0157 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004B0159 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 004B015D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B0161 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 004B0165 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 004B0168 mov eax, [esp+0x20]
    W32(c.esi, 0x7F8FC4u);  // 004B016C mov dword ptr [esi], 0x7F8FC4
    c.edx = R32(c.ecx);  // 004B0172 mov edx, [ecx]
    Push(c, c.eax);  // 004B0174 push eax
    c.ecx = c.esi + 0xCu;  // 004B0175 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 004B0178 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 004B0180 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x004B0188);  // 004B0183 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 004B0188 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 004B018C mov edx, [ecx]
    c.eax = R32(c.esp + 0x28u);  // 004B018E mov eax, [esp+0x28]
    W32(c.esi + 0x10u, c.edx);  // 004B0192 mov [esi+0x10], edx
    c.ecx = R32(c.eax);  // 004B0195 mov ecx, [eax]
    W32(c.esi + 0x14u, c.ecx);  // 004B0197 mov [esi+0x14], ecx
    c.ecx = R32(c.esp + 0x8u);  // 004B019A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 004B019E mov eax, esi
    c.esi = Pop(c);  // 004B01A0 pop esi
    W32(c.fs_base, c.ecx);  // 004B01A1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004B01A8 add esp, 0x10
    return Ret(c, 0x14);  // 004B01AB ret 0x14
}

// AeThreadFunctor4_ent_str_f_f_Invoke_ORAN (004B01B0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor4_ent_str_f_f_Invoke, 0x00459A30, of PROLOGUE)
void AeThreadFunctor4_ent_str_f_f_Invoke_ORAN(X86Context& c) {
    Push(c, c.ecx);  // 004B01B0 push ecx
    Push(c, c.esi);  // 004B01B1 push esi
    c.esi = c.ecx;  // 004B01B2 mov esi, ecx
    c.eax = R32(c.esi + 0x14u);  // 004B01B4 mov eax, [esi+0x14]
    c.ecx = R32(c.esi + 0x10u);  // 004B01B7 mov ecx, [esi+0x10]
    Push(c, c.eax);  // 004B01BA push eax
    Push(c, c.ecx);  // 004B01BB push ecx
    Push(c, c.ecx);  // 004B01BC push ecx
    c.edx = c.esi + 0xCu;  // 004B01BD lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 004B01C0 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004B01C2 mov [esp+0x10], esp
    Push(c, c.edx);  // 004B01C6 push edx
    CallAt(c, 0x0011D5E0, 0x004B01CC);  // 004B01C7 call 0x0011D5E0
    Push(c, c.ecx);  // 004B01CC push ecx
    c.ecx = R32(c.esi + 0x8u);  // 004B01CD mov ecx, [esi+0x08]
    c.eax = c.esp;  // 004B01D0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004B01D2 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 004B01D6 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x004B01DB);  // 004B01D8 call [esi+0x04]
    c.esp = c.esp + 0x10u;  // 004B01DB add esp, 0x10
    c.esi = Pop(c);  // 004B01DE pop esi
    c.ecx = Pop(c);  // 004B01DF pop ecx
    return Ret(c);  // 004B01E0 ret
}

// AeThreadFunctor3_ent_i_f_Invoke_ORAN (004B0320): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor3_ent_i_f_Invoke, 0x00459290, of PROLOGUE)
void AeThreadFunctor3_ent_i_f_Invoke_ORAN(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 004B0320 mov eax, [ecx+0x10]
    c.edx = R32(c.ecx + 0xCu);  // 004B0323 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 004B0326 push eax
    Push(c, c.edx);  // 004B0327 push edx
    c.edx = R32(c.ecx + 0x8u);  // 004B0328 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 004B032B push ecx
    c.eax = c.esp;  // 004B032C mov eax, esp
    W32(c.eax, c.edx);  // 004B032E mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x004B0333);  // 004B0330 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 004B0333 add esp, 0x0C
    return Ret(c);  // 004B0336 ret
}

// Scr_StartThread_ent_i_ORAN (004B04F0): (ent, body, arguments...) a thread functor (vtable 0x7F8F1C) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_i_PROLOGUE, 0x0045A680, of PROLOGUE)
void Scr_StartThread_ent_i_ORAN(X86Context& c) {
    Push(c, 0x10u);  // 004B04F0 push 0x10
    CallAt(c, R32(0x922928u), 0x004B04F8);  // 004B04F2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B04F8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004B04FC add esp, 0x04
    if (c.eax != 0) {  // 004B0501 jz 0x004B051E
        c.edx = R32(c.esp + 0x14u);  // 004B0503 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 004B0507 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 004B050A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F8F1Cu);  // 004B050E mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x8u, c.ecx);  // 004B0514 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 004B0517 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 004B0519 mov [eax+0x0C], edx
        goto loc_004B0520;  // 004B051C jmp 0x004B0520
    }
    c.eax = 0u;  // 004B051E xor eax, eax
loc_004B0520:
    c.edx = R32(c.esp + 0x4u);  // 004B0520 mov edx, [esp+0x04]
    Push(c, c.edx);  // 004B0524 push edx
    c.edx = R32(c.esp + 0xCu);  // 004B0525 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 004B0529 push eax
    c.eax = R32(c.esp + 0x18u);  // 004B052A mov eax, [esp+0x18]
    Push(c, c.ecx);  // 004B052E push ecx
    c.ecx = R32(c.esp + 0x18u);  // 004B052F mov ecx, [esp+0x18]
    Push(c, c.eax);  // 004B0533 push eax
    Push(c, c.ecx);  // 004B0534 push ecx
    Push(c, c.edx);  // 004B0535 push edx
    CallAt(c, R32(0x92216Cu), 0x004B053C);  // 004B0536 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004B053C add esp, 0x18
    return Ret(c);  // 004B053F ret
}

// Scr_StartThread_ent_i_f_f_i_i_i_ORAN (004B0540): (ent, body, arguments...) a thread functor (vtable 0x7F8F28) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_i_f_f_i_i_i_PROLOGUE, 0x0045B8F0, of PROLOGUE)
void Scr_StartThread_ent_i_f_f_i_i_i_ORAN(X86Context& c) {
    Push(c, 0x24u);  // 004B0540 push 0x24
    CallAt(c, R32(0x922928u), 0x004B0548);  // 004B0542 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B0548 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004B054C add esp, 0x04
    if (c.eax != 0) {  // 004B0551 jz 0x004B059B
        c.edx = R32(c.esp + 0x14u);  // 004B0553 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 004B0557 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 004B055A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F8F28u);  // 004B055E mov dword ptr [eax], 0x7F8F28
        W32(c.eax + 0x8u, c.ecx);  // 004B0564 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 004B0567 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 004B0569 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 004B056C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 004B0570 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 004B0572 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 004B0575 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 004B0579 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 004B057B mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 004B057E mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 004B0582 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 004B0584 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 004B0587 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 004B058B mov edx, [edx]
        W32(c.eax + 0x1Cu, c.edx);  // 004B058D mov [eax+0x1C], edx
        c.edx = R32(c.esp + 0x30u);  // 004B0590 mov edx, [esp+0x30]
        c.edx = R32(c.edx);  // 004B0594 mov edx, [edx]
        W32(c.eax + 0x20u, c.edx);  // 004B0596 mov [eax+0x20], edx
        goto loc_004B059D;  // 004B0599 jmp 0x004B059D
    }
    c.eax = 0u;  // 004B059B xor eax, eax
loc_004B059D:
    c.edx = R32(c.esp + 0x4u);  // 004B059D mov edx, [esp+0x04]
    Push(c, c.edx);  // 004B05A1 push edx
    c.edx = R32(c.esp + 0xCu);  // 004B05A2 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 004B05A6 push eax
    c.eax = R32(c.esp + 0x18u);  // 004B05A7 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 004B05AB push ecx
    c.ecx = R32(c.esp + 0x18u);  // 004B05AC mov ecx, [esp+0x18]
    Push(c, c.eax);  // 004B05B0 push eax
    Push(c, c.ecx);  // 004B05B1 push ecx
    Push(c, c.edx);  // 004B05B2 push edx
    CallAt(c, R32(0x92216Cu), 0x004B05B9);  // 004B05B3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004B05B9 add esp, 0x18
    return Ret(c);  // 004B05BC ret
}

// Scr_StartThread_ent_str_f_f_ORAN (004B05C0): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_ORAN(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004B05C0 push 0xFFFFFFFF
    Push(c, 0x34322Bu);  // 004B05C2 push 0x34322B
    c.eax = R32(c.fs_base);  // 004B05C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B05CD push eax
    W32(c.fs_base, c.esp);  // 004B05CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B05D5 push ecx
    Push(c, 0x18u);  // 004B05D6 push 0x18
    CallAt(c, R32(0x922928u), 0x004B05DE);  // 004B05D8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004B05DE add esp, 0x04
    W32(c.esp, c.eax);  // 004B05E1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 004B05E6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 004B05EE jz 0x004B0612
        c.ecx = R32(c.esp + 0x34u);  // 004B05F0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 004B05F4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 004B05F8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 004B05F9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 004B05FD push edx
        Push(c, c.ecx);  // 004B05FE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 004B05FF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 004B0603 lea edx, [esp+0x34]
        Push(c, c.edx);  // 004B0607 push edx
        Push(c, c.ecx);  // 004B0608 push ecx
        c.ecx = c.eax;  // 004B0609 mov ecx, eax
        CallAt(c, 0x004AFC10, 0x004B0610);  // 004B060B call 0x004AFC10
        goto loc_004B0614;  // 004B0610 jmp 0x004B0614
    }
    c.eax = 0u;  // 004B0612 xor eax, eax
loc_004B0614:
    c.edx = R32(c.esp + 0x14u);  // 004B0614 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 004B0618 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 004B061C push edx
    c.edx = R32(c.esp + 0x20u);  // 004B061D mov edx, [esp+0x20]
    Push(c, c.eax);  // 004B0621 push eax
    c.eax = R32(c.esp + 0x30u);  // 004B0622 mov eax, [esp+0x30]
    Push(c, c.eax);  // 004B0626 push eax
    c.eax = R32(c.esp + 0x24u);  // 004B0627 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 004B062B push ecx
    Push(c, c.edx);  // 004B062C push edx
    Push(c, c.eax);  // 004B062D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004B062E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x004B063C);  // 004B0636 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B063C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 004B0640 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 004B0647 add esp, 0x28
    return Ret(c);  // 004B064A ret
}

// Scr_StartThread_ent_i_i_b_ORAN (004B0650): (ent, body, arguments...) a thread functor (vtable 0x7F8F40) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_i_i_b_PROLOGUE, 0x0045ABB0, of PROLOGUE)
void Scr_StartThread_ent_i_i_b_ORAN(X86Context& c) {
    Push(c, 0x18u);  // 004B0650 push 0x18
    CallAt(c, R32(0x922928u), 0x004B0658);  // 004B0652 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B0658 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004B065C add esp, 0x04
    if (c.eax != 0) {  // 004B0661 jz 0x004B0690
        c.edx = R32(c.esp + 0x14u);  // 004B0663 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 004B0667 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 004B066A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F8F40u);  // 004B066E mov dword ptr [eax], 0x7F8F40
        W32(c.eax + 0x8u, c.ecx);  // 004B0674 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 004B0677 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 004B0679 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 004B067C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 004B0680 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 004B0682 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 004B0685 mov edx, [esp+0x24]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 004B0689 mov dl, byte ptr [edx]
        W8(c.eax + 0x14u, uint8_t((c.edx & 0xFF)));  // 004B068B mov byte ptr [eax+0x14], dl
        goto loc_004B0692;  // 004B068E jmp 0x004B0692
    }
    c.eax = 0u;  // 004B0690 xor eax, eax
loc_004B0692:
    c.edx = R32(c.esp + 0x4u);  // 004B0692 mov edx, [esp+0x04]
    Push(c, c.edx);  // 004B0696 push edx
    c.edx = R32(c.esp + 0xCu);  // 004B0697 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 004B069B push eax
    c.eax = R32(c.esp + 0x18u);  // 004B069C mov eax, [esp+0x18]
    Push(c, c.ecx);  // 004B06A0 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 004B06A1 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 004B06A5 push eax
    Push(c, c.ecx);  // 004B06A6 push ecx
    Push(c, c.edx);  // 004B06A7 push edx
    CallAt(c, R32(0x92216Cu), 0x004B06AE);  // 004B06A8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004B06AE add esp, 0x18
    return Ret(c);  // 004B06B1 ret
}

// Scr_StartThread_ent_ent_hash_str_ent_ent_b_ORAN (004B07B0): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_ent_hash_str_ent_ent_b_PROLOGUE, 0x0045AA30, of PROLOGUE)
void Scr_StartThread_ent_ent_hash_str_ent_ent_b_ORAN(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004B07B0 push 0xFFFFFFFF
    Push(c, 0x34322Bu);  // 004B07B2 push 0x34322B
    c.eax = R32(c.fs_base);  // 004B07B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B07BD push eax
    W32(c.fs_base, c.esp);  // 004B07BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B07C5 push ecx
    Push(c, 0x24u);  // 004B07C6 push 0x24
    CallAt(c, R32(0x922928u), 0x004B07CE);  // 004B07C8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004B07CE add esp, 0x04
    W32(c.esp, c.eax);  // 004B07D1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 004B07D6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 004B07DE jz 0x004B0811
        c.ecx = R32(c.esp + 0x40u);  // 004B07E0 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x3Cu);  // 004B07E4 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 004B07E8 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 004B07E9 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 004B07ED push edx
        c.edx = R32(c.esp + 0x3Cu);  // 004B07EE mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 004B07F2 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 004B07F3 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 004B07F7 push edx
        c.edx = R32(c.esp + 0x3Cu);  // 004B07F8 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 004B07FC push ecx
        Push(c, c.edx);  // 004B07FD push edx
        c.edx = R32(c.esp + 0x3Cu);  // 004B07FE mov edx, [esp+0x3C]
        c.ecx = c.esp + 0x40u;  // 004B0802 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 004B0806 push ecx
        Push(c, c.edx);  // 004B0807 push edx
        c.ecx = c.eax;  // 004B0808 mov ecx, eax
        CallAt(c, 0x004AFD50, 0x004B080F);  // 004B080A call 0x004AFD50
        goto loc_004B0813;  // 004B080F jmp 0x004B0813
    }
    c.eax = 0u;  // 004B0811 xor eax, eax
loc_004B0813:
    c.ecx = R32(c.esp + 0x14u);  // 004B0813 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 004B0817 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 004B081B push ecx
    c.ecx = R32(c.esp + 0x20u);  // 004B081C mov ecx, [esp+0x20]
    Push(c, c.eax);  // 004B0820 push eax
    c.eax = R32(c.esp + 0x28u);  // 004B0821 mov eax, [esp+0x28]
    Push(c, c.edx);  // 004B0825 push edx
    c.edx = R32(c.esp + 0x24u);  // 004B0826 mov edx, [esp+0x24]
    Push(c, c.eax);  // 004B082A push eax
    Push(c, c.ecx);  // 004B082B push ecx
    Push(c, c.edx);  // 004B082C push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004B082D mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x004B083B);  // 004B0835 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B083B mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 004B083F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 004B0846 add esp, 0x28
    return Ret(c);  // 004B0849 ret
}

// Scr_StartThread_ent_str_f_ORAN (004B0850): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_PROLOGUE, 0x0045AC20, of PROLOGUE)
void Scr_StartThread_ent_str_f_ORAN(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004B0850 push 0xFFFFFFFF
    Push(c, 0x34322Bu);  // 004B0852 push 0x34322B
    c.eax = R32(c.fs_base);  // 004B0857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B085D push eax
    W32(c.fs_base, c.esp);  // 004B085E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B0865 push ecx
    Push(c, 0x14u);  // 004B0866 push 0x14
    CallAt(c, R32(0x922928u), 0x004B086E);  // 004B0868 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004B086E add esp, 0x04
    W32(c.esp, c.eax);  // 004B0871 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 004B0876 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 004B087E jz 0x004B089D
        c.ecx = R32(c.esp + 0x30u);  // 004B0880 mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 004B0884 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 004B0888 push ecx
        Push(c, c.edx);  // 004B0889 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 004B088A mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 004B088E lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 004B0892 push ecx
        Push(c, c.edx);  // 004B0893 push edx
        c.ecx = c.eax;  // 004B0894 mov ecx, eax
        CallAt(c, 0x004AFE20, 0x004B089B);  // 004B0896 call 0x004AFE20
        goto loc_004B089F;  // 004B089B jmp 0x004B089F
    }
    c.eax = 0u;  // 004B089D xor eax, eax
loc_004B089F:
    c.ecx = R32(c.esp + 0x14u);  // 004B089F mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 004B08A3 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 004B08A7 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 004B08A8 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 004B08AC push eax
    c.eax = R32(c.esp + 0x28u);  // 004B08AD mov eax, [esp+0x28]
    Push(c, c.edx);  // 004B08B1 push edx
    c.edx = R32(c.esp + 0x24u);  // 004B08B2 mov edx, [esp+0x24]
    Push(c, c.eax);  // 004B08B6 push eax
    Push(c, c.ecx);  // 004B08B7 push ecx
    Push(c, c.edx);  // 004B08B8 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004B08B9 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x004B08C7);  // 004B08C1 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B08C7 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 004B08CB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 004B08D2 add esp, 0x28
    return Ret(c);  // 004B08D5 ret
}

// Scr_StartThread_ent_str_f_ORAN_4B0950 (004B0950): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_PROLOGUE, 0x0045AC20, of PROLOGUE)
void Scr_StartThread_ent_str_f_ORAN_4B0950(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004B0950 push 0xFFFFFFFF
    Push(c, 0x34322Bu);  // 004B0952 push 0x34322B
    c.eax = R32(c.fs_base);  // 004B0957 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B095D push eax
    W32(c.fs_base, c.esp);  // 004B095E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B0965 push ecx
    Push(c, 0x14u);  // 004B0966 push 0x14
    CallAt(c, R32(0x922928u), 0x004B096E);  // 004B0968 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004B096E add esp, 0x04
    W32(c.esp, c.eax);  // 004B0971 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 004B0976 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 004B097E jz 0x004B099D
        c.ecx = R32(c.esp + 0x30u);  // 004B0980 mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 004B0984 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 004B0988 push ecx
        Push(c, c.edx);  // 004B0989 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 004B098A mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 004B098E lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 004B0992 push ecx
        Push(c, c.edx);  // 004B0993 push edx
        c.ecx = c.eax;  // 004B0994 mov ecx, eax
        CallAt(c, 0x004AFE90, 0x004B099B);  // 004B0996 call 0x004AFE90
        goto loc_004B099F;  // 004B099B jmp 0x004B099F
    }
    c.eax = 0u;  // 004B099D xor eax, eax
loc_004B099F:
    c.ecx = R32(c.esp + 0x14u);  // 004B099F mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 004B09A3 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 004B09A7 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 004B09A8 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 004B09AC push eax
    c.eax = R32(c.esp + 0x28u);  // 004B09AD mov eax, [esp+0x28]
    Push(c, c.edx);  // 004B09B1 push edx
    c.edx = R32(c.esp + 0x24u);  // 004B09B2 mov edx, [esp+0x24]
    Push(c, c.eax);  // 004B09B6 push eax
    Push(c, c.ecx);  // 004B09B7 push ecx
    Push(c, c.edx);  // 004B09B8 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004B09B9 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x004B09C7);  // 004B09C1 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B09C7 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 004B09CB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 004B09D2 add esp, 0x28
    return Ret(c);  // 004B09D5 ret
}

// Scr_StartThread_ent_str_f_ORAN_4B0AE0 (004B0AE0): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_PROLOGUE, 0x0045AC20, of PROLOGUE)
void Scr_StartThread_ent_str_f_ORAN_4B0AE0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004B0AE0 push 0xFFFFFFFF
    Push(c, 0x34322Bu);  // 004B0AE2 push 0x34322B
    c.eax = R32(c.fs_base);  // 004B0AE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B0AED push eax
    W32(c.fs_base, c.esp);  // 004B0AEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B0AF5 push ecx
    Push(c, 0x14u);  // 004B0AF6 push 0x14
    CallAt(c, R32(0x922928u), 0x004B0AFE);  // 004B0AF8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004B0AFE add esp, 0x04
    W32(c.esp, c.eax);  // 004B0B01 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 004B0B06 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 004B0B0E jz 0x004B0B2D
        c.ecx = R32(c.esp + 0x30u);  // 004B0B10 mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 004B0B14 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 004B0B18 push ecx
        Push(c, c.edx);  // 004B0B19 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 004B0B1A mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 004B0B1E lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 004B0B22 push ecx
        Push(c, c.edx);  // 004B0B23 push edx
        c.ecx = c.eax;  // 004B0B24 mov ecx, eax
        CallAt(c, 0x004B0030, 0x004B0B2B);  // 004B0B26 call 0x004B0030
        goto loc_004B0B2F;  // 004B0B2B jmp 0x004B0B2F
    }
    c.eax = 0u;  // 004B0B2D xor eax, eax
loc_004B0B2F:
    c.ecx = R32(c.esp + 0x14u);  // 004B0B2F mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 004B0B33 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 004B0B37 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 004B0B38 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 004B0B3C push eax
    c.eax = R32(c.esp + 0x28u);  // 004B0B3D mov eax, [esp+0x28]
    Push(c, c.edx);  // 004B0B41 push edx
    c.edx = R32(c.esp + 0x24u);  // 004B0B42 mov edx, [esp+0x24]
    Push(c, c.eax);  // 004B0B46 push eax
    Push(c, c.ecx);  // 004B0B47 push ecx
    Push(c, c.edx);  // 004B0B48 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004B0B49 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x004B0B57);  // 004B0B51 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B0B57 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 004B0B5B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 004B0B62 add esp, 0x28
    return Ret(c);  // 004B0B65 ret
}

// Scr_StartThread_ent_str_f_f_ORAN_4B0C40 (004B0C40): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_ORAN_4B0C40(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004B0C40 push 0xFFFFFFFF
    Push(c, 0x34322Bu);  // 004B0C42 push 0x34322B
    c.eax = R32(c.fs_base);  // 004B0C47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B0C4D push eax
    W32(c.fs_base, c.esp);  // 004B0C4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B0C55 push ecx
    Push(c, 0x18u);  // 004B0C56 push 0x18
    CallAt(c, R32(0x922928u), 0x004B0C5E);  // 004B0C58 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004B0C5E add esp, 0x04
    W32(c.esp, c.eax);  // 004B0C61 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 004B0C66 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 004B0C6E jz 0x004B0C92
        c.ecx = R32(c.esp + 0x34u);  // 004B0C70 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 004B0C74 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 004B0C78 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 004B0C79 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 004B0C7D push edx
        Push(c, c.ecx);  // 004B0C7E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 004B0C7F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 004B0C83 lea edx, [esp+0x34]
        Push(c, c.edx);  // 004B0C87 push edx
        Push(c, c.ecx);  // 004B0C88 push ecx
        c.ecx = c.eax;  // 004B0C89 mov ecx, eax
        CallAt(c, 0x004B0140, 0x004B0C90);  // 004B0C8B call 0x004B0140
        goto loc_004B0C94;  // 004B0C90 jmp 0x004B0C94
    }
    c.eax = 0u;  // 004B0C92 xor eax, eax
loc_004B0C94:
    c.edx = R32(c.esp + 0x14u);  // 004B0C94 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 004B0C98 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 004B0C9C push edx
    c.edx = R32(c.esp + 0x20u);  // 004B0C9D mov edx, [esp+0x20]
    Push(c, c.eax);  // 004B0CA1 push eax
    c.eax = R32(c.esp + 0x30u);  // 004B0CA2 mov eax, [esp+0x30]
    Push(c, c.eax);  // 004B0CA6 push eax
    c.eax = R32(c.esp + 0x24u);  // 004B0CA7 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 004B0CAB push ecx
    Push(c, c.edx);  // 004B0CAC push edx
    Push(c, c.eax);  // 004B0CAD push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004B0CAE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x004B0CBC);  // 004B0CB6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B0CBC mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 004B0CC0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 004B0CC7 add esp, 0x28
    return Ret(c);  // 004B0CCA ret
}

// Scr_StartThread_ent_ent_ent_ORAN (004B0D60): (ent, body, arguments...) a thread functor (vtable 0x7F8FE8) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_ent_ent_PROLOGUE, 0x0045A620, of PROLOGUE)
void Scr_StartThread_ent_ent_ent_ORAN(X86Context& c) {
    Push(c, 0x14u);  // 004B0D60 push 0x14
    CallAt(c, R32(0x922928u), 0x004B0D68);  // 004B0D62 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B0D68 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004B0D6C add esp, 0x04
    if (c.eax != 0) {  // 004B0D71 jz 0x004B0D97
        c.edx = R32(c.esp + 0x14u);  // 004B0D73 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 004B0D77 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 004B0D7A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F8FE8u);  // 004B0D7E mov dword ptr [eax], 0x7F8FE8
        W32(c.eax + 0x8u, c.ecx);  // 004B0D84 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 004B0D87 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 004B0D89 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 004B0D8C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 004B0D90 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 004B0D92 mov [eax+0x10], edx
        goto loc_004B0D99;  // 004B0D95 jmp 0x004B0D99
    }
    c.eax = 0u;  // 004B0D97 xor eax, eax
loc_004B0D99:
    c.edx = R32(c.esp + 0x4u);  // 004B0D99 mov edx, [esp+0x04]
    Push(c, c.edx);  // 004B0D9D push edx
    c.edx = R32(c.esp + 0xCu);  // 004B0D9E mov edx, [esp+0x0C]
    Push(c, c.eax);  // 004B0DA2 push eax
    c.eax = R32(c.esp + 0x18u);  // 004B0DA3 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 004B0DA7 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 004B0DA8 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 004B0DAC push eax
    Push(c, c.ecx);  // 004B0DAD push ecx
    Push(c, c.edx);  // 004B0DAE push edx
    CallAt(c, R32(0x92216Cu), 0x004B0DB5);  // 004B0DAF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004B0DB5 add esp, 0x18
    return Ret(c);  // 004B0DB8 ret
}

// std_copy_backward_u32_ORAN (004B0DC0): (first, last, dest_end) the words of first..last copied backwards to end at dest_end; returns the destination's start (the same code as std_copy_backward_u32_PROLOGUE, 0x0045BCA0, of PROLOGUE)
void std_copy_backward_u32_ORAN(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 004B0DC0 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 004B0DC4 mov edx, [esp+0x04]
    ua = c.edx; ub = c.ecx;
    c.eax = R32(c.esp + 0xCu);  // 004B0DCA mov eax, [esp+0x0C]
    if (ua == ub) goto loc_004B0DE1;  // 004B0DCE jz 0x004B0DE1
    Push(c, c.esi);  // 004B0DD0 push esi
loc_004B0DD1:
    c.esi = R32(c.ecx - 0x4u);  // 004B0DD1 mov esi, [ecx-0x04]
    c.ecx = c.ecx - 0x4u;  // 004B0DD4 sub ecx, 0x04
    c.eax = c.eax - 0x4u;  // 004B0DD7 sub eax, 0x04
    ua = c.ecx; ub = c.edx;
    W32(c.eax, c.esi);  // 004B0DDC mov [eax], esi
    if (ua != ub) goto loc_004B0DD1;  // 004B0DDE jnz 0x004B0DD1
    c.esi = Pop(c);  // 004B0DE0 pop esi
loc_004B0DE1:
    return Ret(c);  // 004B0DE1 ret
}

// BroLvl_oran_SetVtable7F48D4 (004B0DF0): (ecx object) its vtable set to 0x7F48D4 (the same code as BroLvl_prologue_SetVtable7F48C4, 0x00458FC0, of PROLOGUE)
void BroLvl_oran_SetVtable7F48D4(X86Context& c) {
    W32(c.ecx, 0x7F48D4u);  // 004B0DF0 mov dword ptr [ecx], 0x7F48D4
    return Ret(c);  // 004B0DF6 ret
}

// BroLvl_oran_Dtor_StringC (004B0E00): (ecx object) the script string at +0xC released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_StringC, 0x0045BF80, of PROLOGUE)
void BroLvl_oran_Dtor_StringC(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B0E00 push 0xFFFFFFFF
    Push(c, 0x343138u);  // 004B0E02 push 0x343138
    c.eax = R32(c.fs_base);  // 004B0E07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B0E0D push eax
    W32(c.fs_base, c.esp);  // 004B0E0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B0E15 push ecx
    Push(c, c.esi);  // 004B0E16 push esi
    c.esi = c.ecx;  // 004B0E17 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004B0E19 mov [esp+0x04], esi
    c.ecx = c.esi + 0xCu;  // 004B0E1D lea ecx, [esi+0x0C]
    W32(c.esp + 0x10u, 0x0u);  // 004B0E20 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x004B0E2D);  // 004B0E28 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 004B0E2D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 004B0E31 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 004B0E37 pop esi
    W32(c.fs_base, c.ecx);  // 004B0E38 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004B0E3F add esp, 0x10
    return Ret(c);  // 004B0E42 ret
}

// AeThreadFunctor_ORAN_DeletingDtor (004B0E50): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_ORAN_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 004B0E50 push esi
    c.esi = c.ecx;  // 004B0E51 mov esi, ecx
    CallAt(c, 0x004B0E70, 0x004B0E58);  // 004B0E53 call 0x004B0E70
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 004B0E5D jz 0x004B0E69
        Push(c, c.esi);  // 004B0E5F push esi
        CallAt(c, R32(0x92292Cu), 0x004B0E66);  // 004B0E60 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 004B0E66 add esp, 0x04
    }
    c.eax = c.esi;  // 004B0E69 mov eax, esi
    c.esi = Pop(c);  // 004B0E6B pop esi
    return Ret(c, 0x4);  // 004B0E6C ret 0x04
}

// AeThreadFunctor_ORAN_Dtor (004B0E70): (ecx functor) its script strings at +0x10 and +0xC released (ScriptString_Release) and its vtable set to 0x7F48D4 (an SEH frame) (the same code as AeThreadFunctor_PROLOGUE_Dtor, 0x0045BF10, of PROLOGUE)
void AeThreadFunctor_ORAN_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B0E70 push 0xFFFFFFFF
    Push(c, 0x3431A3u);  // 004B0E72 push 0x3431A3
    c.eax = R32(c.fs_base);  // 004B0E77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B0E7D push eax
    W32(c.fs_base, c.esp);  // 004B0E7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B0E85 push ecx
    Push(c, c.esi);  // 004B0E86 push esi
    c.esi = c.ecx;  // 004B0E87 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004B0E89 mov [esp+0x04], esi
    c.ecx = c.esi + 0x10u;  // 004B0E8D lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0x1u);  // 004B0E90 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x004B0E9D);  // 004B0E98 call 0x0011D640
    c.ecx = c.esi + 0xCu;  // 004B0E9D lea ecx, [esi+0x0C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 004B0EA0 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x004B0EAA);  // 004B0EA5 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 004B0EAA mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 004B0EAE mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 004B0EB4 pop esi
    W32(c.fs_base, c.ecx);  // 004B0EB5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004B0EBC add esp, 0x10
    return Ret(c);  // 004B0EBF ret
}

// AeThreadFunctor_ORAN_DeletingDtor_4B0EC0 (004B0EC0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_ORAN_DeletingDtor_4B0EC0(X86Context& c) {
    Push(c, c.esi);  // 004B0EC0 push esi
    c.esi = c.ecx;  // 004B0EC1 mov esi, ecx
    CallAt(c, 0x004B0EE0, 0x004B0EC8);  // 004B0EC3 call 0x004B0EE0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 004B0ECD jz 0x004B0ED9
        Push(c, c.esi);  // 004B0ECF push esi
        CallAt(c, R32(0x92292Cu), 0x004B0ED6);  // 004B0ED0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 004B0ED6 add esp, 0x04
    }
    c.eax = c.esi;  // 004B0ED9 mov eax, esi
    c.esi = Pop(c);  // 004B0EDB pop esi
    return Ret(c, 0x4);  // 004B0EDC ret 0x04
}

// BroLvl_oran_Dtor_String10 (004B0EE0): (ecx object) the script string at +0x10 released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_String10, 0x0045C060, of PROLOGUE)
void BroLvl_oran_Dtor_String10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B0EE0 push 0xFFFFFFFF
    Push(c, 0x343138u);  // 004B0EE2 push 0x343138
    c.eax = R32(c.fs_base);  // 004B0EE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B0EED push eax
    W32(c.fs_base, c.esp);  // 004B0EEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B0EF5 push ecx
    Push(c, c.esi);  // 004B0EF6 push esi
    c.esi = c.ecx;  // 004B0EF7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004B0EF9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x10u;  // 004B0EFD lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0x0u);  // 004B0F00 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x004B0F0D);  // 004B0F08 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 004B0F0D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 004B0F11 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 004B0F17 pop esi
    W32(c.fs_base, c.ecx);  // 004B0F18 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004B0F1F add esp, 0x10
    return Ret(c);  // 004B0F22 ret
}

// AeThreadFunctor_ORAN_DeletingDtor_4B0F30 (004B0F30): (ecx functor, flags; ret 4) its destructor (0x4B0E00) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_ORAN_DeletingDtor_4B0F30(X86Context& c) {
    Push(c, c.esi);  // 004B0F30 push esi
    c.esi = c.ecx;  // 004B0F31 mov esi, ecx
    CallAt(c, 0x004B0E00, 0x004B0F38);  // 004B0F33 call 0x004B0E00
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 004B0F3D jz 0x004B0F49
        Push(c, c.esi);  // 004B0F3F push esi
        CallAt(c, R32(0x92292Cu), 0x004B0F46);  // 004B0F40 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 004B0F46 add esp, 0x04
    }
    c.eax = c.esi;  // 004B0F49 mov eax, esi
    c.esi = Pop(c);  // 004B0F4B pop esi
    return Ret(c, 0x4);  // 004B0F4C ret 0x04
}

// AeThreadFunctor_ORAN_DeletingDtor_4B0F50 (004B0F50): (ecx functor, flags; ret 4) its destructor (0x4B0DF0) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_ORAN_DeletingDtor_4B0F50(X86Context& c) {
    Push(c, c.esi);  // 004B0F50 push esi
    c.esi = c.ecx;  // 004B0F51 mov esi, ecx
    CallAt(c, 0x004B0DF0, 0x004B0F58);  // 004B0F53 call 0x004B0DF0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 004B0F5D jz 0x004B0F69
        Push(c, c.esi);  // 004B0F5F push esi
        CallAt(c, R32(0x92292Cu), 0x004B0F66);  // 004B0F60 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 004B0F66 add esp, 0x04
    }
    c.eax = c.esi;  // 004B0F69 mov eax, esi
    c.esi = Pop(c);  // 004B0F6B pop esi
    return Ret(c, 0x4);  // 004B0F6C ret 0x04
}

// std_uninitialized_copy_u32_ORAN (004B1230): (first, last, dest) the words of first..last copied to dest, a word written only while dest is not null; returns the end of the destination (the same code as std_uninitialized_copy_u32_PROLOGUE, 0x0045C990, of PROLOGUE)
void std_uninitialized_copy_u32_ORAN(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 004B1230 mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0x8u);  // 004B1234 mov edx, [esp+0x08]
    ua = c.ecx; ub = c.edx;
    c.eax = R32(c.esp + 0xCu);  // 004B123A mov eax, [esp+0x0C]
    if (ua == ub) goto loc_004B1254;  // 004B123E jz 0x004B1254
    Push(c, c.esi);  // 004B1240 push esi
loc_004B1241:
    if (c.eax != 0) {  // 004B1243 jz 0x004B1249
        c.esi = R32(c.ecx);  // 004B1245 mov esi, [ecx]
        W32(c.eax, c.esi);  // 004B1247 mov [eax], esi
    }
    c.ecx = c.ecx + 0x4u;  // 004B1249 add ecx, 0x04
    c.eax = c.eax + 0x4u;  // 004B124C add eax, 0x04
    if (c.ecx != c.edx) goto loc_004B1241;  // 004B1251 jnz 0x004B1241
    c.esi = Pop(c);  // 004B1253 pop esi
loc_004B1254:
    return Ret(c);  // 004B1254 ret
}

// std_list_Clear_Plain_ORAN (004B12A0): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node freed (0x2F5E10), walking until the head comes round (the same code as std_list_Clear_Plain_PROLOGUE, 0x0045CA00, of PROLOGUE)
void std_list_Clear_Plain_ORAN(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 004B12A0 push esi
    c.esi = c.ecx;  // 004B12A1 mov esi, ecx
    c.ecx = R32(c.esi + 0x4u);  // 004B12A3 mov ecx, [esi+0x04]
    c.eax = R32(c.ecx);  // 004B12A6 mov eax, [ecx]
    W32(c.ecx, c.ecx);  // 004B12A8 mov [ecx], ecx
    c.ecx = R32(c.esi + 0x4u);  // 004B12AA mov ecx, [esi+0x04]
    W32(c.ecx + 0x4u, c.ecx);  // 004B12AD mov [ecx+0x04], ecx
    ua = c.eax; ub = R32(c.esi + 0x4u);
    W32(c.esi + 0x8u, 0x0u);  // 004B12B3 mov dword ptr [esi+0x08], 0x00
    if (ua == ub) goto loc_004B12D5;  // 004B12BA jz 0x004B12D5
    Push(c, c.edi);  // 004B12BC push edi
    c.ecx = c.ecx;  // 004B12BD lea ecx, [ecx]
loc_004B12C0:
    c.edi = R32(c.eax);  // 004B12C0 mov edi, [eax]
    Push(c, c.eax);  // 004B12C2 push eax
    CallAt(c, 0x002F5E10, 0x004B12C8);  // 004B12C3 call 0x002F5E10
    c.ecx = R32(c.esi + 0x4u);  // 004B12C8 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x4u;  // 004B12CB add esp, 0x04
    ua = c.edi; ub = c.ecx;
    c.eax = c.edi;  // 004B12D0 mov eax, edi
    if (ua != ub) goto loc_004B12C0;  // 004B12D2 jnz 0x004B12C0
    c.edi = Pop(c);  // 004B12D4 pop edi
loc_004B12D5:
    c.esi = Pop(c);  // 004B12D5 pop esi
    return Ret(c);  // 004B12D6 ret
}

// BroLvl_oran_NewPairNode (004B1300): (a, b, pair*; ret 0xC) a 0x10-byte node from Scr_Alloc (align 4) holding a, b and the two words of the pair, or 0 (the same code as BroLvl_prologue_NewPairNode, 0x0045CAA0, of PROLOGUE)
void BroLvl_oran_NewPairNode(X86Context& c) {
    Push(c, 0x4u);  // 004B1300 push 0x04
    Push(c, 0x10u);  // 004B1302 push 0x10
    CallAt(c, 0x002FB3D0, 0x004B1309);  // 004B1304 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 004B1309 add esp, 0x08
    if (c.eax != 0) {  // 004B130E jz 0x004B132C
        c.ecx = R32(c.esp + 0x4u);  // 004B1310 mov ecx, [esp+0x04]
        c.edx = R32(c.esp + 0x8u);  // 004B1314 mov edx, [esp+0x08]
        W32(c.eax, c.ecx);  // 004B1318 mov [eax], ecx
        c.ecx = R32(c.esp + 0xCu);  // 004B131A mov ecx, [esp+0x0C]
        W32(c.eax + 0x4u, c.edx);  // 004B131E mov [eax+0x04], edx
        c.edx = R32(c.ecx);  // 004B1321 mov edx, [ecx]
        W32(c.eax + 0x8u, c.edx);  // 004B1323 mov [eax+0x08], edx
        c.ecx = R32(c.ecx + 0x4u);  // 004B1326 mov ecx, [ecx+0x04]
        W32(c.eax + 0xCu, c.ecx);  // 004B1329 mov [eax+0x0C], ecx
    }
    return Ret(c, 0xC);  // 004B132C ret 0x0C
}

// AeThreadFunctor4_ent_arrent_hash_hash_ORAN_Ctor (004B16D0): (ecx functor; the thread's arguments; ret 0x14) a script thread functor made: vtable 0x7F9A84, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor (the same code as AeThreadFunctor4_ent_arrent_hash_hash_PROLOGUE_Ctor, 0x0045D1C0, of PROLOGUE)
void AeThreadFunctor4_ent_arrent_hash_hash_ORAN_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B16D0 push 0xFFFFFFFF
    Push(c, 0x343138u);  // 004B16D2 push 0x343138
    c.eax = R32(c.fs_base);  // 004B16D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B16DD push eax
    W32(c.fs_base, c.esp);  // 004B16DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B16E5 push ecx
    Push(c, c.esi);  // 004B16E6 push esi
    c.esi = c.ecx;  // 004B16E7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004B16E9 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 004B16ED mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 004B16F1 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 004B16F5 mov [esi+0x04], ecx
    W32(c.esi, 0x7F9A84u);  // 004B16F8 mov dword ptr [esi], 0x7F9A84
    c.ecx = R32(c.edx);  // 004B16FE mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 004B1700 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 004B1704 mov [esi+0x08], ecx
    c.eax = 0u;  // 004B1707 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 004B1709 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 004B170C push edx
    W32(c.esp + 0x14u, c.eax);  // 004B170D mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 004B1711 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 004B1713 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 004B1716 mov [ecx+0x08], eax
    CallAt(c, 0x0045C410, 0x004B171E);  // 004B1719 call 0x0045C410
    c.eax = R32(c.esp + 0x24u);  // 004B171E mov eax, [esp+0x24]
    c.ecx = R32(c.eax);  // 004B1722 mov ecx, [eax]
    c.edx = R32(c.esp + 0x28u);  // 004B1724 mov edx, [esp+0x28]
    W32(c.esi + 0x18u, c.ecx);  // 004B1728 mov [esi+0x18], ecx
    c.eax = R32(c.edx);  // 004B172B mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 004B172D mov ecx, [esp+0x08]
    W32(c.esi + 0x1Cu, c.eax);  // 004B1731 mov [esi+0x1C], eax
    c.eax = c.esi;  // 004B1734 mov eax, esi
    c.esi = Pop(c);  // 004B1736 pop esi
    W32(c.fs_base, c.ecx);  // 004B1737 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004B173E add esp, 0x10
    return Ret(c, 0x14);  // 004B1741 ret 0x14
}

// std_uninitialized_fill_n_u32_ORAN (004B1750): (dest, n, value*) n words from dest set to *value, a word written only while dest is not null (the same code as std_uninitialized_fill_n_u32_PROLOGUE, 0x0045D6E0, of PROLOGUE)
void std_uninitialized_fill_n_u32_ORAN(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 004B1750 mov eax, [esp+0x08]
    if (int32_t(c.eax) == 0) goto loc_004B1772;  // 004B1756 jbe 0x004B1772
    c.edx = R32(c.esp + 0xCu);  // 004B1758 mov edx, [esp+0x0C]
    c.ecx = c.eax;  // 004B175C mov ecx, eax
    c.eax = R32(c.esp + 0x4u);  // 004B175E mov eax, [esp+0x04]
    Push(c, c.esi);  // 004B1762 push esi
loc_004B1763:
    if (c.eax != 0) {  // 004B1765 jz 0x004B176B
        c.esi = R32(c.edx);  // 004B1767 mov esi, [edx]
        W32(c.eax, c.esi);  // 004B1769 mov [eax], esi
    }
    c.eax = c.eax + 0x4u;  // 004B176B add eax, 0x04
    c.ecx = c.ecx - 1u;  // 004B176E dec ecx
    if (c.ecx != 0) goto loc_004B1763;  // 004B176F jnz 0x004B1763
    c.esi = Pop(c);  // 004B1771 pop esi
loc_004B1772:
    return Ret(c);  // 004B1772 ret
}

// AeThreadFunctor4_ent_arrent_hash_hash_Invoke_ORAN (004B1810): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor4_ent_arrent_hash_hash_Invoke, 0x0045DCB0, of PROLOGUE)
void AeThreadFunctor4_ent_arrent_hash_hash_Invoke_ORAN(X86Context& c) {
    Push(c, c.ecx);  // 004B1810 push ecx
    Push(c, c.esi);  // 004B1811 push esi
    c.esi = c.ecx;  // 004B1812 mov esi, ecx
    c.eax = R32(c.esi + 0x1Cu);  // 004B1814 mov eax, [esi+0x1C]
    c.ecx = R32(c.esi + 0x18u);  // 004B1817 mov ecx, [esi+0x18]
    Push(c, c.eax);  // 004B181A push eax
    Push(c, c.ecx);  // 004B181B push ecx
    c.esp = c.esp - 0xCu;  // 004B181C sub esp, 0x0C
    c.ecx = c.esp;  // 004B181F mov ecx, esp
    c.eax = 0u;  // 004B1821 xor eax, eax
    c.edx = c.esi + 0xCu;  // 004B1823 lea edx, [esi+0x0C]
    W32(c.esp + 0x18u, c.esp);  // 004B1826 mov [esp+0x18], esp
    Push(c, c.edx);  // 004B182A push edx
    W32(c.ecx, c.eax);  // 004B182B mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 004B182D mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 004B1830 mov [ecx+0x08], eax
    CallAt(c, 0x0045C410, 0x004B1838);  // 004B1833 call 0x0045C410
    Push(c, c.ecx);  // 004B1838 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 004B1839 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 004B183C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004B183E mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004B1842 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x004B1847);  // 004B1844 call [esi+0x04]
    c.esp = c.esp + 0x18u;  // 004B1847 add esp, 0x18
    c.esi = Pop(c);  // 004B184A pop esi
    c.ecx = Pop(c);  // 004B184B pop ecx
    return Ret(c);  // 004B184C ret
}

// Scr_StartThread_ent_vec_f_str_ORAN (004B18E0): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_vec_f_str_PROLOGUE, 0x0045B220, of PROLOGUE)
void Scr_StartThread_ent_vec_f_str_ORAN(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004B18E0 push 0xFFFFFFFF
    Push(c, 0x34322Bu);  // 004B18E2 push 0x34322B
    c.eax = R32(c.fs_base);  // 004B18E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B18ED push eax
    W32(c.fs_base, c.esp);  // 004B18EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B18F5 push ecx
    Push(c, 0x20u);  // 004B18F6 push 0x20
    CallAt(c, R32(0x922928u), 0x004B18FE);  // 004B18F8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004B18FE add esp, 0x04
    W32(c.esp, c.eax);  // 004B1901 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 004B1906 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 004B190E jz 0x004B1932
        c.ecx = R32(c.esp + 0x34u);  // 004B1910 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 004B1914 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 004B1918 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 004B1919 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 004B191D push edx
        Push(c, c.ecx);  // 004B191E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 004B191F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 004B1923 lea edx, [esp+0x34]
        Push(c, c.edx);  // 004B1927 push edx
        Push(c, c.ecx);  // 004B1928 push ecx
        c.ecx = c.eax;  // 004B1929 mov ecx, eax
        CallAt(c, 0x004B16D0, 0x004B1930);  // 004B192B call 0x004B16D0
        goto loc_004B1934;  // 004B1930 jmp 0x004B1934
    }
    c.eax = 0u;  // 004B1932 xor eax, eax
loc_004B1934:
    c.edx = R32(c.esp + 0x14u);  // 004B1934 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 004B1938 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 004B193C push edx
    c.edx = R32(c.esp + 0x20u);  // 004B193D mov edx, [esp+0x20]
    Push(c, c.eax);  // 004B1941 push eax
    c.eax = R32(c.esp + 0x30u);  // 004B1942 mov eax, [esp+0x30]
    Push(c, c.eax);  // 004B1946 push eax
    c.eax = R32(c.esp + 0x24u);  // 004B1947 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 004B194B push ecx
    Push(c, c.edx);  // 004B194C push edx
    Push(c, c.eax);  // 004B194D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004B194E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x004B195C);  // 004B1956 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B195C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 004B1960 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 004B1967 add esp, 0x28
    return Ret(c);  // 004B196A ret
}

// AeThreadFunctor_ORAN_DeletingDtor_4B1970 (004B1970): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_ORAN_DeletingDtor_4B1970(X86Context& c) {
    Push(c, c.esi);  // 004B1970 push esi
    c.esi = c.ecx;  // 004B1971 mov esi, ecx
    CallAt(c, 0x004B1990, 0x004B1978);  // 004B1973 call 0x004B1990
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 004B197D jz 0x004B1989
        Push(c, c.esi);  // 004B197F push esi
        CallAt(c, R32(0x92292Cu), 0x004B1986);  // 004B1980 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 004B1986 add esp, 0x04
    }
    c.eax = c.esi;  // 004B1989 mov eax, esi
    c.esi = Pop(c);  // 004B198B pop esi
    return Ret(c, 0x4);  // 004B198C ret 0x04
}

// AeThreadFunctor_ORAN_Dtor_6 (004B1990): (ecx functor) its block at +0xC freed (Scr_Free) and its vtable set to 0x7F48D4 (an SEH frame) (the same code as AeThreadFunctor_PROLOGUE_Dtor_6, 0x0045E3E0, of PROLOGUE)
void AeThreadFunctor_ORAN_Dtor_6(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004B1990 push 0xFFFFFFFF
    Push(c, 0x343138u);  // 004B1992 push 0x343138
    c.eax = R32(c.fs_base);  // 004B1997 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B199D push eax
    W32(c.fs_base, c.esp);  // 004B199E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B19A5 push ecx
    Push(c, c.esi);  // 004B19A6 push esi
    c.esi = c.ecx;  // 004B19A7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004B19A9 mov [esp+0x04], esi
    c.eax = R32(c.esi + 0xCu);  // 004B19AD mov eax, [esi+0x0C]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 004B19B2 mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 004B19BA jz 0x004B19C5
        Push(c, c.eax);  // 004B19BC push eax
        CallAt(c, 0x002F5E10, 0x004B19C2);  // 004B19BD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004B19C2 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 004B19C5 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 004B19C9 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 004B19CF pop esi
    W32(c.fs_base, c.ecx);  // 004B19D0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004B19D7 add esp, 0x10
    return Ret(c);  // 004B19DA ret
}

// BroLvl_oran_UninitFillN (004B1AA0): (first, n, value; ret 0xC) std_UninitializedFillN4_PROLOGUE (first, n, value, ecx, value) and first + n*4 returned (the same code as BroLvl_prologue_UninitFillN, 0x0045E5D0, of PROLOGUE)
void BroLvl_oran_UninitFillN(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 004B1AA0 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 004B1AA4 push esi
    c.esi = R32(c.esp + 0xCu);  // 004B1AA5 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 004B1AA9 push edi
    c.edi = R32(c.esp + 0xCu);  // 004B1AAA mov edi, [esp+0x0C]
    Push(c, c.eax);  // 004B1AAE push eax
    Push(c, c.ecx);  // 004B1AAF push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 004B1AB0 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004B1AB4 push ecx
    Push(c, c.esi);  // 004B1AB5 push esi
    Push(c, c.edi);  // 004B1AB6 push edi
    CallAt(c, 0x004B1750, 0x004B1ABC);  // 004B1AB7 call 0x004B1750
    c.esp = c.esp + 0x14u;  // 004B1ABC add esp, 0x14
    c.eax = c.edi + c.esi * 4;  // 004B1ABF lea eax, [edi+esi*4]
    c.edi = Pop(c);  // 004B1AC2 pop edi
    c.esi = Pop(c);  // 004B1AC3 pop esi
    return Ret(c, 0xC);  // 004B1AC4 ret 0x0C
}

// BroLvl_oran_DynArray_Clear (004B1C80): (ecx array) its data (+4) freed (Scr_Free) when not 0, and +4, +8 and +0xC set to 0 (the same code as BroLvl_prologue_DynArray_Clear, 0x0045E780, of PROLOGUE)
void BroLvl_oran_DynArray_Clear(X86Context& c) {
    Push(c, c.esi);  // 004B1C80 push esi
    c.esi = c.ecx;  // 004B1C81 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 004B1C83 mov eax, [esi+0x04]
    if (c.eax != 0) {  // 004B1C88 jz 0x004B1C93
        Push(c, c.eax);  // 004B1C8A push eax
        CallAt(c, 0x002F5E10, 0x004B1C90);  // 004B1C8B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004B1C90 add esp, 0x04
    }
    W32(c.esi + 0x4u, 0x0u);  // 004B1C93 mov dword ptr [esi+0x04], 0x00
    W32(c.esi + 0x8u, 0x0u);  // 004B1C9A mov dword ptr [esi+0x08], 0x00
    W32(c.esi + 0xCu, 0x0u);  // 004B1CA1 mov dword ptr [esi+0x0C], 0x00
    c.esi = Pop(c);  // 004B1CA8 pop esi
    return Ret(c);  // 004B1CA9 ret
}

// PtrVector_Erase_ORAN (004B1CB0): (ecx vector, out*, first, last; ret 0xC) erase: the words from last to the end (+8) moved down to first and the end set after them; *out = first; returns out (the same code as PtrVector_Erase_PROLOGUE, 0x0045E9D0, of PROLOGUE)
void PtrVector_Erase_ORAN(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);  // 004B1CB0 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 004B1CB4 push edi
    c.edi = R32(c.esp + 0xCu);  // 004B1CB5 mov edi, [esp+0x0C]
    if (c.edi == c.eax) goto loc_004B1CDB;  // 004B1CBB jz 0x004B1CDB
    Push(c, c.esi);  // 004B1CBD push esi
    c.esi = R32(c.ecx + 0x8u);  // 004B1CBE mov esi, [ecx+0x08]
    ua = c.eax; ub = c.esi;
    c.edx = c.edi;  // 004B1CC3 mov edx, edi
    if (ua == ub) goto loc_004B1CD7;  // 004B1CC5 jz 0x004B1CD7
    Push(c, c.ebx);  // 004B1CC7 push ebx
loc_004B1CC8:
    c.ebx = R32(c.eax);  // 004B1CC8 mov ebx, [eax]
    W32(c.edx, c.ebx);  // 004B1CCA mov [edx], ebx
    c.eax = c.eax + 0x4u;  // 004B1CCC add eax, 0x04
    c.edx = c.edx + 0x4u;  // 004B1CCF add edx, 0x04
    if (c.eax != c.esi) goto loc_004B1CC8;  // 004B1CD4 jnz 0x004B1CC8
    c.ebx = Pop(c);  // 004B1CD6 pop ebx
loc_004B1CD7:
    W32(c.ecx + 0x8u, c.edx);  // 004B1CD7 mov [ecx+0x08], edx
    c.esi = Pop(c);  // 004B1CDA pop esi
loc_004B1CDB:
    c.eax = R32(c.esp + 0x8u);  // 004B1CDB mov eax, [esp+0x08]
    W32(c.eax, c.edi);  // 004B1CDF mov [eax], edi
    c.edi = Pop(c);  // 004B1CE1 pop edi
    return Ret(c, 0xC);  // 004B1CE2 ret 0x0C
}

// HashMap_Dtor_ORAN (004B1DA0): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x0045e540) and the list head freed (an SEH frame) (the same code as HashMap_Dtor_PROLOGUE, 0x0045EBE0, of PROLOGUE)
void HashMap_Dtor_ORAN(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004B1DA0 push 0xFFFFFFFF
    Push(c, 0x34329Bu);  // 004B1DA2 push 0x34329B
    c.eax = R32(c.fs_base);  // 004B1DA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B1DAD push eax
    W32(c.fs_base, c.esp);  // 004B1DAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B1DB5 push ecx
    Push(c, c.esi);  // 004B1DB6 push esi
    c.esi = c.ecx;  // 004B1DB7 mov esi, ecx
    Push(c, c.edi);  // 004B1DB9 push edi
    W32(c.esp + 0x8u, c.esi);  // 004B1DBA mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 004B1DBE mov eax, [esi+0x14]
    c.edi = 0u;  // 004B1DC1 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 004B1DC5 mov [esp+0x14], edi
    if (ua != ub) {  // 004B1DC9 jz 0x004B1DD4
        Push(c, c.eax);  // 004B1DCB push eax
        CallAt(c, 0x002F5E10, 0x004B1DD1);  // 004B1DCC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004B1DD1 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 004B1DD4 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 004B1DD7 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 004B1DDA mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 004B1DDD add esi, 0x04
    c.ecx = c.esi;  // 004B1DE0 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B1DE2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x004B12A0, 0x004B1DEF);  // 004B1DEA call 0x004B12A0
    c.eax = R32(c.esi + 0x4u);  // 004B1DEF mov eax, [esi+0x04]
    Push(c, c.eax);  // 004B1DF2 push eax
    CallAt(c, 0x002F5E10, 0x004B1DF8);  // 004B1DF3 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 004B1DF8 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 004B1DFC add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 004B1DFF mov [esi+0x04], edi
    c.edi = Pop(c);  // 004B1E02 pop edi
    c.esi = Pop(c);  // 004B1E03 pop esi
    W32(c.fs_base, c.ecx);  // 004B1E04 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004B1E0B add esp, 0x10
    return Ret(c);  // 004B1E0E ret
}

// std_list_IncSize_ORAN (004B1E10): (ecx list; n; ret 4) the size (+8) raised by n; when it would pass 0x1FFFFFFF a length_error "list<T> too long" (0x831848, std_exception_CtorString) is thrown (_CxxThrowException) (an SEH frame) (the same code as std_list_IncSize_PROLOGUE, 0x0045EAD0, of PROLOGUE)
void std_list_IncSize_ORAN(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004B1E10 mov eax, fs:[0x00000000]
    c.edx = R32(c.esp + 0x4u);  // 004B1E16 mov edx, [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004B1E1A push 0xFFFFFFFF
    Push(c, 0x343248u);  // 004B1E1C push 0x343248
    Push(c, c.eax);  // 004B1E21 push eax
    W32(c.fs_base, c.esp);  // 004B1E22 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x8u);  // 004B1E29 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x44u;  // 004B1E2C sub esp, 0x44
    Push(c, c.esi);  // 004B1E2F push esi
    c.esi = 0x1FFFFFFFu;  // 004B1E30 mov esi, 0x1FFFFFFF
    c.esi = c.esi - c.eax;  // 004B1E35 sub esi, eax
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 004B1E39 pop esi
    if (ua < ub) {  // 004B1E3A jnb 0x004B1E8D
        Push(c, 0x10u);  // 004B1E3C push 0x10
        Push(c, 0x831848u);  // 004B1E3E push 0x831848
        c.ecx = c.esp + 0x8u;  // 004B1E43 lea ecx, [esp+0x08]
        W32(c.esp + 0x20u, 0xFu);  // 004B1E47 mov dword ptr [esp+0x20], 0x0F
        W32(c.esp + 0x1Cu, 0x0u);  // 004B1E4F mov dword ptr [esp+0x1C], 0x00
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 004B1E57 mov byte ptr [esp+0x0C], 0x00
        CallAt(c, 0x00015920, 0x004B1E61);  // 004B1E5C call 0x00015920
        c.eax = c.esp;  // 004B1E61 lea eax, [esp]
        Push(c, c.eax);  // 004B1E64 push eax
        c.ecx = c.esp + 0x20u;  // 004B1E65 lea ecx, [esp+0x20]
        W32(c.esp + 0x50u, 0x0u);  // 004B1E69 mov dword ptr [esp+0x50], 0x00
        CallAt(c, 0x00013D90, 0x004B1E76);  // 004B1E71 call 0x00013D90
        Push(c, 0x895AF4u);  // 004B1E76 push 0x895AF4
        c.ecx = c.esp + 0x20u;  // 004B1E7B lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 004B1E7F push ecx
        W32(c.esp + 0x24u, 0x7F7784u);  // 004B1E80 mov dword ptr [esp+0x24], 0x7F7784
        CallAt(c, 0x001F2302, 0x004B1E8D);  // 004B1E88 call 0x001F2302
    }
    c.eax = c.eax + c.edx;  // 004B1E8D add eax, edx
    W32(c.ecx + 0x8u, c.eax);  // 004B1E8F mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x44u);  // 004B1E92 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 004B1E96 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 004B1E9D add esp, 0x50
    return Ret(c, 0x4);  // 004B1EA0 ret 0x04
}

// std_list_IncSize_ORAN_4B2100 (004B2100): (ecx list; n; ret 4) the size (+8) raised by n; when it would pass 0x15555555 a length_error "list<T> too long" (0x831848, std_exception_CtorString) is thrown (_CxxThrowException) (an SEH frame) (the same code as std_list_IncSize_PROLOGUE, 0x0045EAD0, of PROLOGUE)
void std_list_IncSize_ORAN_4B2100(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004B2100 mov eax, fs:[0x00000000]
    c.edx = R32(c.esp + 0x4u);  // 004B2106 mov edx, [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004B210A push 0xFFFFFFFF
    Push(c, 0x343248u);  // 004B210C push 0x343248
    Push(c, c.eax);  // 004B2111 push eax
    W32(c.fs_base, c.esp);  // 004B2112 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x8u);  // 004B2119 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x44u;  // 004B211C sub esp, 0x44
    Push(c, c.esi);  // 004B211F push esi
    c.esi = 0x15555555u;  // 004B2120 mov esi, 0x15555555
    c.esi = c.esi - c.eax;  // 004B2125 sub esi, eax
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 004B2129 pop esi
    if (ua < ub) {  // 004B212A jnb 0x004B217D
        Push(c, 0x10u);  // 004B212C push 0x10
        Push(c, 0x831848u);  // 004B212E push 0x831848
        c.ecx = c.esp + 0x8u;  // 004B2133 lea ecx, [esp+0x08]
        W32(c.esp + 0x20u, 0xFu);  // 004B2137 mov dword ptr [esp+0x20], 0x0F
        W32(c.esp + 0x1Cu, 0x0u);  // 004B213F mov dword ptr [esp+0x1C], 0x00
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 004B2147 mov byte ptr [esp+0x0C], 0x00
        CallAt(c, 0x00015920, 0x004B2151);  // 004B214C call 0x00015920
        c.eax = c.esp;  // 004B2151 lea eax, [esp]
        Push(c, c.eax);  // 004B2154 push eax
        c.ecx = c.esp + 0x20u;  // 004B2155 lea ecx, [esp+0x20]
        W32(c.esp + 0x50u, 0x0u);  // 004B2159 mov dword ptr [esp+0x50], 0x00
        CallAt(c, 0x00013D90, 0x004B2166);  // 004B2161 call 0x00013D90
        Push(c, 0x895AF4u);  // 004B2166 push 0x895AF4
        c.ecx = c.esp + 0x20u;  // 004B216B lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 004B216F push ecx
        W32(c.esp + 0x24u, 0x7F7784u);  // 004B2170 mov dword ptr [esp+0x24], 0x7F7784
        CallAt(c, 0x001F2302, 0x004B217D);  // 004B2178 call 0x001F2302
    }
    c.eax = c.eax + c.edx;  // 004B217D add eax, edx
    W32(c.ecx + 0x8u, c.eax);  // 004B217F mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x44u);  // 004B2182 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 004B2186 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 004B218D add esp, 0x50
    return Ret(c, 0x4);  // 004B2190 ret 0x04
}

// std_vector_Buy4_ORAN (004B23F0): (ecx vector; n; ret 4) the vector's three words zeroed; for n not 0 a block of n words from Scr_Alloc (align 4; std_vector_Xlen_PROLOGUE first when n is above 0x3FFFFFFF) set as begin, end and end of storage at +4, +8, +0xC; al 1, or 0 when n is 0 (the same code as std_vector_Buy4_PROLOGUE, 0x0045F150, of PROLOGUE)
void std_vector_Buy4_ORAN(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 004B23F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 004B23F4 push esi
    c.esi = c.ecx;  // 004B23F5 mov esi, ecx
    c.ecx = 0u;  // 004B23F7 xor ecx, ecx
    ua = c.eax; ub = c.ecx;
    W32(c.esi + 0x4u, c.ecx);  // 004B23FB mov [esi+0x04], ecx
    W32(c.esi + 0x8u, c.ecx);  // 004B23FE mov [esi+0x08], ecx
    W32(c.esi + 0xCu, c.ecx);  // 004B2401 mov [esi+0x0C], ecx
    if (ua == ub) {  // 004B2404 jnz 0x004B240C
        SetLow8(c.eax, 0u);  // 004B2406 xor al, al
        c.esi = Pop(c);  // 004B2408 pop esi
        return Ret(c, 0x4);  // 004B2409 ret 0x04
    }
    if (c.eax > 0x3FFFFFFFu) {  // 004B2411 jbe 0x004B241A
        c.ecx = c.esi;  // 004B2413 mov ecx, esi
        CallAt(c, 0x004B1D30, 0x004B241A);  // 004B2415 call 0x004B1D30
    }
    Push(c, c.edi);  // 004B241A push edi
    c.edi = c.eax * 4;  // 004B241B lea edi, [eax*4]
    Push(c, 0x4u);  // 004B2422 push 0x04
    Push(c, c.edi);  // 004B2424 push edi
    CallAt(c, 0x002FB3D0, 0x004B242A);  // 004B2425 call 0x002FB3D0
    c.edi = c.edi + c.eax;  // 004B242A add edi, eax
    c.esp = c.esp + 0x8u;  // 004B242C add esp, 0x08
    W32(c.esi + 0xCu, c.edi);  // 004B242F mov [esi+0x0C], edi
    W32(c.esi + 0x4u, c.eax);  // 004B2432 mov [esi+0x04], eax
    W32(c.esi + 0x8u, c.eax);  // 004B2435 mov [esi+0x08], eax
    c.edi = Pop(c);  // 004B2438 pop edi
    SetLow8(c.eax, 0x1u);  // 004B2439 mov al, 0x01
    c.esi = Pop(c);  // 004B243B pop esi
    return Ret(c, 0x4);  // 004B243C ret 0x04
}

// WordVector_Resize_ORAN (004B2440): (ecx vector {?, begin, end}, n, value; ret 8) resize: a size under n grown by n-size copies of value at the end (0x4B1EB0); a size over n cut back to n (0x4B1CB0) (the same code as WordVector_Resize_PROLOGUE, 0x0045F250, of PROLOGUE)
void WordVector_Resize_ORAN(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x4u);  // 004B2440 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 004B2445 jnz 0x004B244B
        c.eax = 0u;  // 004B2447 xor eax, eax
        goto loc_004B2453;  // 004B2449 jmp 0x004B2453
    }
    c.eax = R32(c.ecx + 0x8u);  // 004B244B mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 004B244E sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004B2450 sar eax, 0x02
loc_004B2453:
    Push(c, c.esi);  // 004B2453 push esi
    c.esi = R32(c.esp + 0x8u);  // 004B2454 mov esi, [esp+0x08]
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 004B245A push edi
    if (ua >= ub) goto loc_004B2483;  // 004B245B jnb 0x004B2483
    if (c.edx == 0) {  // 004B245F jnz 0x004B2465
        c.eax = 0u;  // 004B2461 xor eax, eax
        goto loc_004B246D;  // 004B2463 jmp 0x004B246D
    }
    c.eax = R32(c.ecx + 0x8u);  // 004B2465 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 004B2468 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004B246A sar eax, 0x02
loc_004B246D:
    c.edx = R32(c.ecx + 0x8u);  // 004B246D mov edx, [ecx+0x08]
    c.edi = c.esp + 0x10u;  // 004B2470 lea edi, [esp+0x10]
    Push(c, c.edi);  // 004B2474 push edi
    c.esi = c.esi - c.eax;  // 004B2475 sub esi, eax
    Push(c, c.esi);  // 004B2477 push esi
    Push(c, c.edx);  // 004B2478 push edx
    CallAt(c, 0x004B1EB0, 0x004B247E);  // 004B2479 call 0x004B1EB0
    c.edi = Pop(c);  // 004B247E pop edi
    c.esi = Pop(c);  // 004B247F pop esi
    return Ret(c, 0x8);  // 004B2480 ret 0x08
loc_004B2483:
    if (c.edx == 0) goto loc_004B24A4;  // 004B2485 jz 0x004B24A4
    c.edi = R32(c.ecx + 0x8u);  // 004B2487 mov edi, [ecx+0x08]
    c.eax = c.edi;  // 004B248A mov eax, edi
    c.eax = c.eax - c.edx;  // 004B248C sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004B248E sar eax, 0x02
    if (c.esi >= c.eax) goto loc_004B24A4;  // 004B2493 jnb 0x004B24A4
    c.eax = c.edx + c.esi * 4;  // 004B2495 lea eax, [edx+esi*4]
    Push(c, c.edi);  // 004B2498 push edi
    Push(c, c.eax);  // 004B2499 push eax
    c.eax = c.esp + 0x14u;  // 004B249A lea eax, [esp+0x14]
    Push(c, c.eax);  // 004B249E push eax
    CallAt(c, 0x004B1CB0, 0x004B24A4);  // 004B249F call 0x004B1CB0
loc_004B24A4:
    c.edi = Pop(c);  // 004B24A4 pop edi
    c.esi = Pop(c);  // 004B24A5 pop esi
    return Ret(c, 0x8);  // 004B24A6 ret 0x08
}

// WordVector_Resize_ORAN_4B24B0 (004B24B0): (ecx vector {?, begin, end}, n, value; ret 8) resize: a size under n grown by n-size copies of value at the end (0x4B21A0); a size over n cut back to n (0x4B1CB0) (the same code as WordVector_Resize_PROLOGUE, 0x0045F250, of PROLOGUE)
void WordVector_Resize_ORAN_4B24B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x4u);  // 004B24B0 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 004B24B5 jnz 0x004B24BB
        c.eax = 0u;  // 004B24B7 xor eax, eax
        goto loc_004B24C3;  // 004B24B9 jmp 0x004B24C3
    }
    c.eax = R32(c.ecx + 0x8u);  // 004B24BB mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 004B24BE sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004B24C0 sar eax, 0x02
loc_004B24C3:
    Push(c, c.esi);  // 004B24C3 push esi
    c.esi = R32(c.esp + 0x8u);  // 004B24C4 mov esi, [esp+0x08]
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 004B24CA push edi
    if (ua >= ub) goto loc_004B24F3;  // 004B24CB jnb 0x004B24F3
    if (c.edx == 0) {  // 004B24CF jnz 0x004B24D5
        c.eax = 0u;  // 004B24D1 xor eax, eax
        goto loc_004B24DD;  // 004B24D3 jmp 0x004B24DD
    }
    c.eax = R32(c.ecx + 0x8u);  // 004B24D5 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 004B24D8 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004B24DA sar eax, 0x02
loc_004B24DD:
    c.edx = R32(c.ecx + 0x8u);  // 004B24DD mov edx, [ecx+0x08]
    c.edi = c.esp + 0x10u;  // 004B24E0 lea edi, [esp+0x10]
    Push(c, c.edi);  // 004B24E4 push edi
    c.esi = c.esi - c.eax;  // 004B24E5 sub esi, eax
    Push(c, c.esi);  // 004B24E7 push esi
    Push(c, c.edx);  // 004B24E8 push edx
    CallAt(c, 0x004B21A0, 0x004B24EE);  // 004B24E9 call 0x004B21A0
    c.edi = Pop(c);  // 004B24EE pop edi
    c.esi = Pop(c);  // 004B24EF pop esi
    return Ret(c, 0x8);  // 004B24F0 ret 0x08
loc_004B24F3:
    if (c.edx == 0) goto loc_004B2514;  // 004B24F5 jz 0x004B2514
    c.edi = R32(c.ecx + 0x8u);  // 004B24F7 mov edi, [ecx+0x08]
    c.eax = c.edi;  // 004B24FA mov eax, edi
    c.eax = c.eax - c.edx;  // 004B24FC sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 004B24FE sar eax, 0x02
    if (c.esi >= c.eax) goto loc_004B2514;  // 004B2503 jnb 0x004B2514
    c.eax = c.edx + c.esi * 4;  // 004B2505 lea eax, [edx+esi*4]
    Push(c, c.edi);  // 004B2508 push edi
    Push(c, c.eax);  // 004B2509 push eax
    c.eax = c.esp + 0x14u;  // 004B250A lea eax, [esp+0x14]
    Push(c, c.eax);  // 004B250E push eax
    CallAt(c, 0x004B1CB0, 0x004B2514);  // 004B250F call 0x004B1CB0
loc_004B2514:
    c.edi = Pop(c);  // 004B2514 pop edi
    c.esi = Pop(c);  // 004B2515 pop esi
    return Ret(c, 0x8);  // 004B2516 ret 0x08
}

// std_vector_ConstructN4_ORAN (004B2520): (ecx vector; n, value*; ret 8) storage for n words bought (0x4B23F0) and, when there is any, filled with *value (std_UninitializedFillN4_PROLOGUE), the end (+8) set past the last (an exception frame on ebp) (the same code as std_vector_ConstructN4_PROLOGUE, 0x0045F2C0, of PROLOGUE)
void std_vector_ConstructN4_ORAN(X86Context& c) {
    Push(c, c.ebp);  // 004B2520 push ebp
    c.ebp = c.esp;  // 004B2521 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 004B2523 push 0xFFFFFFFF
    Push(c, 0x343280u);  // 004B2525 push 0x343280
    c.eax = R32(c.fs_base);  // 004B252A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B2530 push eax
    W32(c.fs_base, c.esp);  // 004B2531 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B2538 sub esp, 0x08
    Push(c, c.ebx);  // 004B253B push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 004B253C mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 004B253F push esi
    Push(c, c.edi);  // 004B2540 push edi
    W32(c.ebp - 0x10u, c.esp);  // 004B2541 mov [ebp-0x10], esp
    c.esi = c.ecx;  // 004B2544 mov esi, ecx
    Push(c, c.ebx);  // 004B2546 push ebx
    W32(c.ebp - 0x14u, c.esi);  // 004B2547 mov [ebp-0x14], esi
    CallAt(c, 0x004B23F0, 0x004B254F);  // 004B254A call 0x004B23F0
    if ((c.eax & 0xFF) != 0) {  // 004B2551 jz 0x004B2576
        c.eax = R32(c.ebp + 0x8u);  // 004B2553 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 004B2556 mov ecx, [ebp+0x0C]
        c.edi = R32(c.esi + 0x4u);  // 004B2559 mov edi, [esi+0x04]
        Push(c, c.eax);  // 004B255C push eax
        Push(c, c.esi);  // 004B255D push esi
        Push(c, c.ecx);  // 004B255E push ecx
        Push(c, c.ebx);  // 004B255F push ebx
        Push(c, c.edi);  // 004B2560 push edi
        W32(c.ebp - 0x4u, 0x0u);  // 004B2561 mov dword ptr [ebp-0x04], 0x00
        CallAt(c, 0x004B1750, 0x004B256D);  // 004B2568 call 0x004B1750
        c.edx = c.edi + c.ebx * 4;  // 004B256D lea edx, [edi+ebx*4]
        c.esp = c.esp + 0x14u;  // 004B2570 add esp, 0x14
        W32(c.esi + 0x8u, c.edx);  // 004B2573 mov [esi+0x08], edx
    }
    c.ecx = R32(c.ebp - 0xCu);  // 004B2576 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 004B2579 pop edi
    c.esi = Pop(c);  // 004B257A pop esi
    W32(c.fs_base, c.ecx);  // 004B257B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B2582 pop ebx
    c.esp = c.ebp;  // 004B2583 mov esp, ebp
    c.ebp = Pop(c);  // 004B2585 pop ebp
    return Ret(c, 0x8);  // 004B2586 ret 0x08
}

// HashMap_Ctor_ORAN (004B25A0): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (0x4B2520), +0x20 and +0x24 set to 1 (an SEH frame); returns the map (the same code as HashMap_Ctor_PROLOGUE, 0x0045F8B0, of PROLOGUE)
void HashMap_Ctor_ORAN(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B25A0 push 0xFFFFFFFF
    Push(c, 0x34329Bu);  // 004B25A2 push 0x34329B
    c.eax = R32(c.fs_base);  // 004B25A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B25AD push eax
    W32(c.fs_base, c.esp);  // 004B25AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B25B5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 004B25B6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 004B25BA push esi
    c.esi = c.ecx;  // 004B25BB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004B25BD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 004B25BF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 004B25C0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 004B25C2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 004B25C5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 004B25C7 mov [esp+0x08], esi
    CallAt(c, 0x004B12E0, 0x004B25D0);  // 004B25CB call 0x004B12E0
    W32(c.edi + 0x4u, c.eax);  // 004B25D0 mov [edi+0x04], eax
    c.eax = 0u;  // 004B25D3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 004B25D5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 004B25D8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 004B25DB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 004B25DF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004B25E3 push eax
    Push(c, 0x9u);  // 004B25E4 push 0x09
    c.ecx = c.esi + 0x10u;  // 004B25E6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 004B25E9 mov [esp+0x24], edx
    CallAt(c, 0x004B2520, 0x004B25F2);  // 004B25ED call 0x004B2520
    c.ecx = R32(c.esp + 0xCu);  // 004B25F2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 004B25F6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 004B25FB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 004B25FE mov [esi+0x24], eax
    c.edi = Pop(c);  // 004B2601 pop edi
    c.eax = c.esi;  // 004B2602 mov eax, esi
    c.esi = Pop(c);  // 004B2604 pop esi
    W32(c.fs_base, c.ecx);  // 004B2605 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004B260C add esp, 0x10
    return Ret(c, 0x8);  // 004B260F ret 0x08
}

// BroLvl_oran_FloatMap_Index (004B2AC0): (ecx map; key*; ret 4) the address of the value for *key (HashMap_Find_PROLOGUE), inserted first with the default float at 0x922EAC (HashMap_Insert_PROLOGUE_2) when missing (the same code as BroLvl_prologue_FloatMap_Index, 0x00460FD0, of PROLOGUE)
void BroLvl_oran_FloatMap_Index(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 004B2AC0 sub esp, 0x10
    Push(c, c.esi);  // 004B2AC3 push esi
    Push(c, c.edi);  // 004B2AC4 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 004B2AC5 mov edi, [esp+0x1C]
    Push(c, c.edi);  // 004B2AC9 push edi
    c.eax = c.esp + 0x20u;  // 004B2ACA lea eax, [esp+0x20]
    Push(c, c.eax);  // 004B2ACE push eax
    c.esi = c.ecx;  // 004B2ACF mov esi, ecx
    CallAt(c, 0x004B19E0, 0x004B2AD6);  // 004B2AD1 call 0x004B19E0
    c.eax = R32(c.esp + 0x1Cu);  // 004B2AD6 mov eax, [esp+0x1C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004B2ADD jnz 0x004B2B0E
        c.ecx = R32(c.edi);  // 004B2ADF mov ecx, [edi]
        LoadSS(c, 0, R32(0x922EACu));  // 004B2AE1 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x8u, c.ecx);  // 004B2AE9 mov [esp+0x08], ecx
        c.eax = c.esp + 0x8u;  // 004B2AED lea eax, [esp+0x08]
        Push(c, c.eax);  // 004B2AF1 push eax
        c.ecx = c.esp + 0x14u;  // 004B2AF2 lea ecx, [esp+0x14]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004B2AF6 movss [esp+0x20], xmm0
        c.edx = R32(c.esp + 0x20u);  // 004B2AFC mov edx, [esp+0x20]
        Push(c, c.ecx);  // 004B2B00 push ecx
        c.ecx = c.esi;  // 004B2B01 mov ecx, esi
        W32(c.esp + 0x14u, c.edx);  // 004B2B03 mov [esp+0x14], edx
        CallAt(c, 0x004B2620, 0x004B2B0C);  // 004B2B07 call 0x004B2620
        c.eax = R32(c.eax);  // 004B2B0C mov eax, [eax]
    }
    c.edi = Pop(c);  // 004B2B0E pop edi
    c.eax = c.eax + 0xCu;  // 004B2B0F add eax, 0x0C
    c.esi = Pop(c);  // 004B2B12 pop esi
    c.esp = c.esp + 0x10u;  // 004B2B13 add esp, 0x10
    return Ret(c, 0x4);  // 004B2B16 ret 0x04
}

// StaticHashMap_921D3C_CreateOrDestroy_ORAN (004B2B90): (byte destroy) with destroy 0 and no map at [0x00921D3C] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921D14] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921D3C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921D3C_CreateOrDestroy_ORAN(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004B2B90 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004B2B96 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004B2B9A push 0xFFFFFFFF
    Push(c, 0x3432FBu);  // 004B2B9C push 0x3432FB
    Push(c, c.eax);  // 004B2BA1 push eax
    c.eax = R32(0x921D3Cu);  // 004B2BA2 mov eax, [0x00921D3C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004B2BA9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004B2BB0 push esi
    if (ua == 0) {  // 004B2BB1 jnz 0x004B2BFE
        if ((c.ecx & 0xFF) != 0) goto loc_004B2C28;  // 004B2BB5 jnz 0x004B2C28
        Push(c, 0x4u);  // 004B2BB7 push 0x04
        Push(c, 0x28u);  // 004B2BB9 push 0x28
        CallAt(c, 0x002FB3D0, 0x004B2BC0);  // 004B2BBB call 0x002FB3D0
        c.esi = c.eax;  // 004B2BC0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004B2BC2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004B2BC5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004B2BCB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004B2BD3 jz 0x004B2BF1
            c.eax = c.esp + 0x14u;  // 004B2BD5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004B2BD9 push eax
            c.ecx = c.esp + 0x18u;  // 004B2BDA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004B2BDE push ecx
            c.ecx = c.esi;  // 004B2BDF mov ecx, esi
            CallAt(c, 0x00461FE0, 0x004B2BE6);  // 004B2BE1 call 0x00461FE0
            c.ecx = R32(0x921D14u);  // 004B2BE6 mov ecx, [0x00921D14]
            c.eax = c.esi;  // 004B2BEC mov eax, esi
            c.ecx = c.ecx + 1u;  // 004B2BEE inc ecx
            goto loc_004B2C1D;  // 004B2BEF jmp 0x004B2C1D
        }
        c.ecx = R32(0x921D14u);  // 004B2BF1 mov ecx, [0x00921D14]
        c.esi = 0u;  // 004B2BF7 xor esi, esi
        c.eax = c.esi;  // 004B2BF9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004B2BFB inc ecx
        goto loc_004B2C1D;  // 004B2BFC jmp 0x004B2C1D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004B2C28;  // 004B2C00 jz 0x004B2C28
    c.ecx = c.eax;  // 004B2C02 mov ecx, eax
    c.esi = c.eax;  // 004B2C04 mov esi, eax
    CallAt(c, 0x00461DB0, 0x004B2C0B);  // 004B2C06 call 0x00461DB0
    Push(c, c.esi);  // 004B2C0B push esi
    CallAt(c, 0x002F5E10, 0x004B2C11);  // 004B2C0C call 0x002F5E10
    c.ecx = R32(0x921D14u);  // 004B2C11 mov ecx, [0x00921D14]
    c.esp = c.esp + 0x4u;  // 004B2C17 add esp, 0x04
    c.eax = 0u;  // 004B2C1A xor eax, eax
    c.ecx = c.ecx - 1u;  // 004B2C1C dec ecx
loc_004B2C1D:
    W32(0x921D3Cu, c.eax);  // 004B2C1D mov [0x00921D3C], eax
    W32(0x921D14u, c.ecx);  // 004B2C22 mov [0x00921D14], ecx
loc_004B2C28:
    c.ecx = R32(c.esp + 0x4u);  // 004B2C28 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004B2C2C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B2C33 pop esi
    c.esp = c.esp + 0xCu;  // 004B2C34 add esp, 0x0C
    return Ret(c);  // 004B2C37 ret
}

// StaticHashMap_921D40_CreateOrDestroy_ORAN (004B2C40): (byte destroy) with destroy 0 and no map at [0x00921D40] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921D14] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00921D40] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921D40_CreateOrDestroy_ORAN(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004B2C40 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004B2C46 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004B2C4A push 0xFFFFFFFF
    Push(c, 0x3432FBu);  // 004B2C4C push 0x3432FB
    Push(c, c.eax);  // 004B2C51 push eax
    c.eax = R32(0x921D40u);  // 004B2C52 mov eax, [0x00921D40]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004B2C59 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004B2C60 push esi
    if (ua == 0) {  // 004B2C61 jnz 0x004B2CAE
        if ((c.ecx & 0xFF) != 0) goto loc_004B2CD8;  // 004B2C65 jnz 0x004B2CD8
        Push(c, 0x4u);  // 004B2C67 push 0x04
        Push(c, 0x28u);  // 004B2C69 push 0x28
        CallAt(c, 0x002FB3D0, 0x004B2C70);  // 004B2C6B call 0x002FB3D0
        c.esi = c.eax;  // 004B2C70 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004B2C72 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004B2C75 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004B2C7B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004B2C83 jz 0x004B2CA1
            c.eax = c.esp + 0x14u;  // 004B2C85 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004B2C89 push eax
            c.ecx = c.esp + 0x18u;  // 004B2C8A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004B2C8E push ecx
            c.ecx = c.esi;  // 004B2C8F mov ecx, esi
            CallAt(c, 0x00462060, 0x004B2C96);  // 004B2C91 call 0x00462060
            c.ecx = R32(0x921D14u);  // 004B2C96 mov ecx, [0x00921D14]
            c.eax = c.esi;  // 004B2C9C mov eax, esi
            c.ecx = c.ecx + 1u;  // 004B2C9E inc ecx
            goto loc_004B2CCD;  // 004B2C9F jmp 0x004B2CCD
        }
        c.ecx = R32(0x921D14u);  // 004B2CA1 mov ecx, [0x00921D14]
        c.esi = 0u;  // 004B2CA7 xor esi, esi
        c.eax = c.esi;  // 004B2CA9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004B2CAB inc ecx
        goto loc_004B2CCD;  // 004B2CAC jmp 0x004B2CCD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004B2CD8;  // 004B2CB0 jz 0x004B2CD8
    c.ecx = c.eax;  // 004B2CB2 mov ecx, eax
    c.esi = c.eax;  // 004B2CB4 mov esi, eax
    CallAt(c, 0x00461E20, 0x004B2CBB);  // 004B2CB6 call 0x00461E20
    Push(c, c.esi);  // 004B2CBB push esi
    CallAt(c, 0x002F5E10, 0x004B2CC1);  // 004B2CBC call 0x002F5E10
    c.ecx = R32(0x921D14u);  // 004B2CC1 mov ecx, [0x00921D14]
    c.esp = c.esp + 0x4u;  // 004B2CC7 add esp, 0x04
    c.eax = 0u;  // 004B2CCA xor eax, eax
    c.ecx = c.ecx - 1u;  // 004B2CCC dec ecx
loc_004B2CCD:
    W32(0x921D40u, c.eax);  // 004B2CCD mov [0x00921D40], eax
    W32(0x921D14u, c.ecx);  // 004B2CD2 mov [0x00921D14], ecx
loc_004B2CD8:
    c.ecx = R32(c.esp + 0x4u);  // 004B2CD8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004B2CDC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B2CE3 pop esi
    c.esp = c.esp + 0xCu;  // 004B2CE4 add esp, 0x0C
    return Ret(c);  // 004B2CE7 ret
}

// StaticHashMap_921D44_CreateOrDestroy_ORAN (004B2CF0): (byte destroy) with destroy 0 and no map at [0x00921D44] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921D14] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00921D44] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921D44_CreateOrDestroy_ORAN(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004B2CF0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004B2CF6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004B2CFA push 0xFFFFFFFF
    Push(c, 0x3432FBu);  // 004B2CFC push 0x3432FB
    Push(c, c.eax);  // 004B2D01 push eax
    c.eax = R32(0x921D44u);  // 004B2D02 mov eax, [0x00921D44]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004B2D09 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004B2D10 push esi
    if (ua == 0) {  // 004B2D11 jnz 0x004B2D5E
        if ((c.ecx & 0xFF) != 0) goto loc_004B2D88;  // 004B2D15 jnz 0x004B2D88
        Push(c, 0x4u);  // 004B2D17 push 0x04
        Push(c, 0x28u);  // 004B2D19 push 0x28
        CallAt(c, 0x002FB3D0, 0x004B2D20);  // 004B2D1B call 0x002FB3D0
        c.esi = c.eax;  // 004B2D20 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004B2D22 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004B2D25 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004B2D2B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004B2D33 jz 0x004B2D51
            c.eax = c.esp + 0x14u;  // 004B2D35 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004B2D39 push eax
            c.ecx = c.esp + 0x18u;  // 004B2D3A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004B2D3E push ecx
            c.ecx = c.esi;  // 004B2D3F mov ecx, esi
            CallAt(c, 0x004620E0, 0x004B2D46);  // 004B2D41 call 0x004620E0
            c.ecx = R32(0x921D14u);  // 004B2D46 mov ecx, [0x00921D14]
            c.eax = c.esi;  // 004B2D4C mov eax, esi
            c.ecx = c.ecx + 1u;  // 004B2D4E inc ecx
            goto loc_004B2D7D;  // 004B2D4F jmp 0x004B2D7D
        }
        c.ecx = R32(0x921D14u);  // 004B2D51 mov ecx, [0x00921D14]
        c.esi = 0u;  // 004B2D57 xor esi, esi
        c.eax = c.esi;  // 004B2D59 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004B2D5B inc ecx
        goto loc_004B2D7D;  // 004B2D5C jmp 0x004B2D7D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004B2D88;  // 004B2D60 jz 0x004B2D88
    c.ecx = c.eax;  // 004B2D62 mov ecx, eax
    c.esi = c.eax;  // 004B2D64 mov esi, eax
    CallAt(c, 0x00461E90, 0x004B2D6B);  // 004B2D66 call 0x00461E90
    Push(c, c.esi);  // 004B2D6B push esi
    CallAt(c, 0x002F5E10, 0x004B2D71);  // 004B2D6C call 0x002F5E10
    c.ecx = R32(0x921D14u);  // 004B2D71 mov ecx, [0x00921D14]
    c.esp = c.esp + 0x4u;  // 004B2D77 add esp, 0x04
    c.eax = 0u;  // 004B2D7A xor eax, eax
    c.ecx = c.ecx - 1u;  // 004B2D7C dec ecx
loc_004B2D7D:
    W32(0x921D44u, c.eax);  // 004B2D7D mov [0x00921D44], eax
    W32(0x921D14u, c.ecx);  // 004B2D82 mov [0x00921D14], ecx
loc_004B2D88:
    c.ecx = R32(c.esp + 0x4u);  // 004B2D88 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004B2D8C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B2D93 pop esi
    c.esp = c.esp + 0xCu;  // 004B2D94 add esp, 0x0C
    return Ret(c);  // 004B2D97 ret
}

// StaticHashMap_921D48_CreateOrDestroy_ORAN (004B2DA0): (byte destroy) with destroy 0 and no map at [0x00921D48] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462160) and stored there, the live count [0x921D14] raised; with destroy set and a map there: it is destroyed (0x461F00), freed (0x2F5E10), [0x00921D48] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921D48_CreateOrDestroy_ORAN(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004B2DA0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004B2DA6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004B2DAA push 0xFFFFFFFF
    Push(c, 0x3432FBu);  // 004B2DAC push 0x3432FB
    Push(c, c.eax);  // 004B2DB1 push eax
    c.eax = R32(0x921D48u);  // 004B2DB2 mov eax, [0x00921D48]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004B2DB9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004B2DC0 push esi
    if (ua == 0) {  // 004B2DC1 jnz 0x004B2E0E
        if ((c.ecx & 0xFF) != 0) goto loc_004B2E38;  // 004B2DC5 jnz 0x004B2E38
        Push(c, 0x4u);  // 004B2DC7 push 0x04
        Push(c, 0x28u);  // 004B2DC9 push 0x28
        CallAt(c, 0x002FB3D0, 0x004B2DD0);  // 004B2DCB call 0x002FB3D0
        c.esi = c.eax;  // 004B2DD0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004B2DD2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004B2DD5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004B2DDB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004B2DE3 jz 0x004B2E01
            c.eax = c.esp + 0x14u;  // 004B2DE5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004B2DE9 push eax
            c.ecx = c.esp + 0x18u;  // 004B2DEA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004B2DEE push ecx
            c.ecx = c.esi;  // 004B2DEF mov ecx, esi
            CallAt(c, 0x00462160, 0x004B2DF6);  // 004B2DF1 call 0x00462160
            c.ecx = R32(0x921D14u);  // 004B2DF6 mov ecx, [0x00921D14]
            c.eax = c.esi;  // 004B2DFC mov eax, esi
            c.ecx = c.ecx + 1u;  // 004B2DFE inc ecx
            goto loc_004B2E2D;  // 004B2DFF jmp 0x004B2E2D
        }
        c.ecx = R32(0x921D14u);  // 004B2E01 mov ecx, [0x00921D14]
        c.esi = 0u;  // 004B2E07 xor esi, esi
        c.eax = c.esi;  // 004B2E09 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004B2E0B inc ecx
        goto loc_004B2E2D;  // 004B2E0C jmp 0x004B2E2D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004B2E38;  // 004B2E10 jz 0x004B2E38
    c.ecx = c.eax;  // 004B2E12 mov ecx, eax
    c.esi = c.eax;  // 004B2E14 mov esi, eax
    CallAt(c, 0x00461F00, 0x004B2E1B);  // 004B2E16 call 0x00461F00
    Push(c, c.esi);  // 004B2E1B push esi
    CallAt(c, 0x002F5E10, 0x004B2E21);  // 004B2E1C call 0x002F5E10
    c.ecx = R32(0x921D14u);  // 004B2E21 mov ecx, [0x00921D14]
    c.esp = c.esp + 0x4u;  // 004B2E27 add esp, 0x04
    c.eax = 0u;  // 004B2E2A xor eax, eax
    c.ecx = c.ecx - 1u;  // 004B2E2C dec ecx
loc_004B2E2D:
    W32(0x921D48u, c.eax);  // 004B2E2D mov [0x00921D48], eax
    W32(0x921D14u, c.ecx);  // 004B2E32 mov [0x00921D14], ecx
loc_004B2E38:
    c.ecx = R32(c.esp + 0x4u);  // 004B2E38 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004B2E3C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B2E43 pop esi
    c.esp = c.esp + 0xCu;  // 004B2E44 add esp, 0x0C
    return Ret(c);  // 004B2E47 ret
}

// StaticHashMap_921D4C_CreateOrDestroy_ORAN (004B2E50): (byte destroy) with destroy 0 and no map at [0x00921D4C] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921D14] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921D4C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921D4C_CreateOrDestroy_ORAN(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004B2E50 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004B2E56 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004B2E5A push 0xFFFFFFFF
    Push(c, 0x3432FBu);  // 004B2E5C push 0x3432FB
    Push(c, c.eax);  // 004B2E61 push eax
    c.eax = R32(0x921D4Cu);  // 004B2E62 mov eax, [0x00921D4C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004B2E69 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004B2E70 push esi
    if (ua == 0) {  // 004B2E71 jnz 0x004B2EBE
        if ((c.ecx & 0xFF) != 0) goto loc_004B2EE8;  // 004B2E75 jnz 0x004B2EE8
        Push(c, 0x4u);  // 004B2E77 push 0x04
        Push(c, 0x28u);  // 004B2E79 push 0x28
        CallAt(c, 0x002FB3D0, 0x004B2E80);  // 004B2E7B call 0x002FB3D0
        c.esi = c.eax;  // 004B2E80 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004B2E82 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004B2E85 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004B2E8B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004B2E93 jz 0x004B2EB1
            c.eax = c.esp + 0x14u;  // 004B2E95 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004B2E99 push eax
            c.ecx = c.esp + 0x18u;  // 004B2E9A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004B2E9E push ecx
            c.ecx = c.esi;  // 004B2E9F mov ecx, esi
            CallAt(c, 0x00461FE0, 0x004B2EA6);  // 004B2EA1 call 0x00461FE0
            c.ecx = R32(0x921D14u);  // 004B2EA6 mov ecx, [0x00921D14]
            c.eax = c.esi;  // 004B2EAC mov eax, esi
            c.ecx = c.ecx + 1u;  // 004B2EAE inc ecx
            goto loc_004B2EDD;  // 004B2EAF jmp 0x004B2EDD
        }
        c.ecx = R32(0x921D14u);  // 004B2EB1 mov ecx, [0x00921D14]
        c.esi = 0u;  // 004B2EB7 xor esi, esi
        c.eax = c.esi;  // 004B2EB9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004B2EBB inc ecx
        goto loc_004B2EDD;  // 004B2EBC jmp 0x004B2EDD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004B2EE8;  // 004B2EC0 jz 0x004B2EE8
    c.ecx = c.eax;  // 004B2EC2 mov ecx, eax
    c.esi = c.eax;  // 004B2EC4 mov esi, eax
    CallAt(c, 0x00461DB0, 0x004B2ECB);  // 004B2EC6 call 0x00461DB0
    Push(c, c.esi);  // 004B2ECB push esi
    CallAt(c, 0x002F5E10, 0x004B2ED1);  // 004B2ECC call 0x002F5E10
    c.ecx = R32(0x921D14u);  // 004B2ED1 mov ecx, [0x00921D14]
    c.esp = c.esp + 0x4u;  // 004B2ED7 add esp, 0x04
    c.eax = 0u;  // 004B2EDA xor eax, eax
    c.ecx = c.ecx - 1u;  // 004B2EDC dec ecx
loc_004B2EDD:
    W32(0x921D4Cu, c.eax);  // 004B2EDD mov [0x00921D4C], eax
    W32(0x921D14u, c.ecx);  // 004B2EE2 mov [0x00921D14], ecx
loc_004B2EE8:
    c.ecx = R32(c.esp + 0x4u);  // 004B2EE8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004B2EEC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B2EF3 pop esi
    c.esp = c.esp + 0xCu;  // 004B2EF4 add esp, 0x0C
    return Ret(c);  // 004B2EF7 ret
}

// StaticHashMap_921D50_CreateOrDestroy_ORAN (004B2F00): (byte destroy) with destroy 0 and no map at [0x00921D50] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921D14] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00921D50] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921D50_CreateOrDestroy_ORAN(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004B2F00 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004B2F06 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004B2F0A push 0xFFFFFFFF
    Push(c, 0x3432FBu);  // 004B2F0C push 0x3432FB
    Push(c, c.eax);  // 004B2F11 push eax
    c.eax = R32(0x921D50u);  // 004B2F12 mov eax, [0x00921D50]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004B2F19 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004B2F20 push esi
    if (ua == 0) {  // 004B2F21 jnz 0x004B2F6E
        if ((c.ecx & 0xFF) != 0) goto loc_004B2F98;  // 004B2F25 jnz 0x004B2F98
        Push(c, 0x4u);  // 004B2F27 push 0x04
        Push(c, 0x28u);  // 004B2F29 push 0x28
        CallAt(c, 0x002FB3D0, 0x004B2F30);  // 004B2F2B call 0x002FB3D0
        c.esi = c.eax;  // 004B2F30 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004B2F32 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004B2F35 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004B2F3B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004B2F43 jz 0x004B2F61
            c.eax = c.esp + 0x14u;  // 004B2F45 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004B2F49 push eax
            c.ecx = c.esp + 0x18u;  // 004B2F4A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004B2F4E push ecx
            c.ecx = c.esi;  // 004B2F4F mov ecx, esi
            CallAt(c, 0x00462060, 0x004B2F56);  // 004B2F51 call 0x00462060
            c.ecx = R32(0x921D14u);  // 004B2F56 mov ecx, [0x00921D14]
            c.eax = c.esi;  // 004B2F5C mov eax, esi
            c.ecx = c.ecx + 1u;  // 004B2F5E inc ecx
            goto loc_004B2F8D;  // 004B2F5F jmp 0x004B2F8D
        }
        c.ecx = R32(0x921D14u);  // 004B2F61 mov ecx, [0x00921D14]
        c.esi = 0u;  // 004B2F67 xor esi, esi
        c.eax = c.esi;  // 004B2F69 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004B2F6B inc ecx
        goto loc_004B2F8D;  // 004B2F6C jmp 0x004B2F8D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004B2F98;  // 004B2F70 jz 0x004B2F98
    c.ecx = c.eax;  // 004B2F72 mov ecx, eax
    c.esi = c.eax;  // 004B2F74 mov esi, eax
    CallAt(c, 0x00461E20, 0x004B2F7B);  // 004B2F76 call 0x00461E20
    Push(c, c.esi);  // 004B2F7B push esi
    CallAt(c, 0x002F5E10, 0x004B2F81);  // 004B2F7C call 0x002F5E10
    c.ecx = R32(0x921D14u);  // 004B2F81 mov ecx, [0x00921D14]
    c.esp = c.esp + 0x4u;  // 004B2F87 add esp, 0x04
    c.eax = 0u;  // 004B2F8A xor eax, eax
    c.ecx = c.ecx - 1u;  // 004B2F8C dec ecx
loc_004B2F8D:
    W32(0x921D50u, c.eax);  // 004B2F8D mov [0x00921D50], eax
    W32(0x921D14u, c.ecx);  // 004B2F92 mov [0x00921D14], ecx
loc_004B2F98:
    c.ecx = R32(c.esp + 0x4u);  // 004B2F98 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004B2F9C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B2FA3 pop esi
    c.esp = c.esp + 0xCu;  // 004B2FA4 add esp, 0x0C
    return Ret(c);  // 004B2FA7 ret
}

// StaticHashMap_921D54_CreateOrDestroy_ORAN (004B2FB0): (byte destroy) with destroy 0 and no map at [0x00921D54] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921D14] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00921D54] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921D54_CreateOrDestroy_ORAN(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004B2FB0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004B2FB6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004B2FBA push 0xFFFFFFFF
    Push(c, 0x3432FBu);  // 004B2FBC push 0x3432FB
    Push(c, c.eax);  // 004B2FC1 push eax
    c.eax = R32(0x921D54u);  // 004B2FC2 mov eax, [0x00921D54]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004B2FC9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004B2FD0 push esi
    if (ua == 0) {  // 004B2FD1 jnz 0x004B301E
        if ((c.ecx & 0xFF) != 0) goto loc_004B3048;  // 004B2FD5 jnz 0x004B3048
        Push(c, 0x4u);  // 004B2FD7 push 0x04
        Push(c, 0x28u);  // 004B2FD9 push 0x28
        CallAt(c, 0x002FB3D0, 0x004B2FE0);  // 004B2FDB call 0x002FB3D0
        c.esi = c.eax;  // 004B2FE0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004B2FE2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004B2FE5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004B2FEB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004B2FF3 jz 0x004B3011
            c.eax = c.esp + 0x14u;  // 004B2FF5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004B2FF9 push eax
            c.ecx = c.esp + 0x18u;  // 004B2FFA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004B2FFE push ecx
            c.ecx = c.esi;  // 004B2FFF mov ecx, esi
            CallAt(c, 0x004620E0, 0x004B3006);  // 004B3001 call 0x004620E0
            c.ecx = R32(0x921D14u);  // 004B3006 mov ecx, [0x00921D14]
            c.eax = c.esi;  // 004B300C mov eax, esi
            c.ecx = c.ecx + 1u;  // 004B300E inc ecx
            goto loc_004B303D;  // 004B300F jmp 0x004B303D
        }
        c.ecx = R32(0x921D14u);  // 004B3011 mov ecx, [0x00921D14]
        c.esi = 0u;  // 004B3017 xor esi, esi
        c.eax = c.esi;  // 004B3019 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004B301B inc ecx
        goto loc_004B303D;  // 004B301C jmp 0x004B303D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004B3048;  // 004B3020 jz 0x004B3048
    c.ecx = c.eax;  // 004B3022 mov ecx, eax
    c.esi = c.eax;  // 004B3024 mov esi, eax
    CallAt(c, 0x00461E90, 0x004B302B);  // 004B3026 call 0x00461E90
    Push(c, c.esi);  // 004B302B push esi
    CallAt(c, 0x002F5E10, 0x004B3031);  // 004B302C call 0x002F5E10
    c.ecx = R32(0x921D14u);  // 004B3031 mov ecx, [0x00921D14]
    c.esp = c.esp + 0x4u;  // 004B3037 add esp, 0x04
    c.eax = 0u;  // 004B303A xor eax, eax
    c.ecx = c.ecx - 1u;  // 004B303C dec ecx
loc_004B303D:
    W32(0x921D54u, c.eax);  // 004B303D mov [0x00921D54], eax
    W32(0x921D14u, c.ecx);  // 004B3042 mov [0x00921D14], ecx
loc_004B3048:
    c.ecx = R32(c.esp + 0x4u);  // 004B3048 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004B304C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B3053 pop esi
    c.esp = c.esp + 0xCu;  // 004B3054 add esp, 0x0C
    return Ret(c);  // 004B3057 ret
}

// StaticHashMap_921D58_CreateOrDestroy_ORAN (004B3060): (byte destroy) with destroy 0 and no map at [0x00921D58] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4621E0) and stored there, the live count [0x921D14] raised; with destroy set and a map there: it is destroyed (0x461F70), freed (0x2F5E10), [0x00921D58] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921D58_CreateOrDestroy_ORAN(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004B3060 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004B3066 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004B306A push 0xFFFFFFFF
    Push(c, 0x3432FBu);  // 004B306C push 0x3432FB
    Push(c, c.eax);  // 004B3071 push eax
    c.eax = R32(0x921D58u);  // 004B3072 mov eax, [0x00921D58]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004B3079 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004B3080 push esi
    if (ua == 0) {  // 004B3081 jnz 0x004B30CE
        if ((c.ecx & 0xFF) != 0) goto loc_004B30F8;  // 004B3085 jnz 0x004B30F8
        Push(c, 0x4u);  // 004B3087 push 0x04
        Push(c, 0x28u);  // 004B3089 push 0x28
        CallAt(c, 0x002FB3D0, 0x004B3090);  // 004B308B call 0x002FB3D0
        c.esi = c.eax;  // 004B3090 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004B3092 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004B3095 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004B309B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004B30A3 jz 0x004B30C1
            c.eax = c.esp + 0x14u;  // 004B30A5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004B30A9 push eax
            c.ecx = c.esp + 0x18u;  // 004B30AA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004B30AE push ecx
            c.ecx = c.esi;  // 004B30AF mov ecx, esi
            CallAt(c, 0x004621E0, 0x004B30B6);  // 004B30B1 call 0x004621E0
            c.ecx = R32(0x921D14u);  // 004B30B6 mov ecx, [0x00921D14]
            c.eax = c.esi;  // 004B30BC mov eax, esi
            c.ecx = c.ecx + 1u;  // 004B30BE inc ecx
            goto loc_004B30ED;  // 004B30BF jmp 0x004B30ED
        }
        c.ecx = R32(0x921D14u);  // 004B30C1 mov ecx, [0x00921D14]
        c.esi = 0u;  // 004B30C7 xor esi, esi
        c.eax = c.esi;  // 004B30C9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004B30CB inc ecx
        goto loc_004B30ED;  // 004B30CC jmp 0x004B30ED
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004B30F8;  // 004B30D0 jz 0x004B30F8
    c.ecx = c.eax;  // 004B30D2 mov ecx, eax
    c.esi = c.eax;  // 004B30D4 mov esi, eax
    CallAt(c, 0x00461F70, 0x004B30DB);  // 004B30D6 call 0x00461F70
    Push(c, c.esi);  // 004B30DB push esi
    CallAt(c, 0x002F5E10, 0x004B30E1);  // 004B30DC call 0x002F5E10
    c.ecx = R32(0x921D14u);  // 004B30E1 mov ecx, [0x00921D14]
    c.esp = c.esp + 0x4u;  // 004B30E7 add esp, 0x04
    c.eax = 0u;  // 004B30EA xor eax, eax
    c.ecx = c.ecx - 1u;  // 004B30EC dec ecx
loc_004B30ED:
    W32(0x921D58u, c.eax);  // 004B30ED mov [0x00921D58], eax
    W32(0x921D14u, c.ecx);  // 004B30F2 mov [0x00921D14], ecx
loc_004B30F8:
    c.ecx = R32(c.esp + 0x4u);  // 004B30F8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004B30FC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B3103 pop esi
    c.esp = c.esp + 0xCu;  // 004B3104 add esp, 0x0C
    return Ret(c);  // 004B3107 ret
}

// StaticHashMap_00921D3C_SetString_ORAN (004B3110): (key0, key1, script string by value) the map at [0x921D3C] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921D14] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00921D3C_SetString_ORAN(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004B3110 push 0xFFFFFFFF
    Push(c, 0x3432C3u);  // 004B3112 push 0x3432C3
    c.eax = R32(c.fs_base);  // 004B3117 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B311D push eax
    W32(c.fs_base, c.esp);  // 004B311E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B3125 sub esp, 0x08
    Push(c, c.esi);  // 004B3128 push esi
    c.eax = R32(0x921D3Cu);  // 004B3129 mov eax, [0x00921D3C]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 004B3130 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_004B3183;  // 004B3138 jnz 0x004B3183
    Push(c, 0x4u);  // 004B313A push 0x04
    Push(c, 0x28u);  // 004B313C push 0x28
    CallAt(c, 0x002FB3D0, 0x004B3143);  // 004B313E call 0x002FB3D0
    c.esi = c.eax;  // 004B3143 mov esi, eax
    c.esp = c.esp + 0x8u;  // 004B3145 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 004B3148 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 004B314E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 004B3153 jz 0x004B316A
        c.eax = c.esp + 0x7u;  // 004B3155 lea eax, [esp+0x07]
        Push(c, c.eax);  // 004B3159 push eax
        c.ecx = c.esp + 0xBu;  // 004B315A lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 004B315E push ecx
        c.ecx = c.esi;  // 004B315F mov ecx, esi
        CallAt(c, 0x00461FE0, 0x004B3166);  // 004B3161 call 0x00461FE0
        c.eax = c.esi;  // 004B3166 mov eax, esi
        goto loc_004B316C;  // 004B3168 jmp 0x004B316C
    }
    c.eax = 0u;  // 004B316A xor eax, eax
loc_004B316C:
    c.ecx = R32(0x921D14u);  // 004B316C mov ecx, [0x00921D14]
    c.ecx = c.ecx + 1u;  // 004B3172 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 004B3173 mov byte ptr [esp+0x14], 0x00
    W32(0x921D3Cu, c.eax);  // 004B3178 mov [0x00921D3C], eax
    W32(0x921D14u, c.ecx);  // 004B317D mov [0x00921D14], ecx
loc_004B3183:
    Push(c, c.ecx);  // 004B3183 push ecx
    c.edx = c.esp + 0x28u;  // 004B3184 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 004B3188 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 004B318A mov [esp+0x0C], esp
    Push(c, c.edx);  // 004B318E push edx
    c.esi = c.eax;  // 004B318F mov esi, eax
    CallAt(c, 0x0011D5E0, 0x004B3196);  // 004B3191 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 004B3196 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 004B319A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 004B319E push eax
    Push(c, c.ecx);  // 004B319F push ecx
    c.ecx = c.esi;  // 004B31A0 mov ecx, esi
    CallAt(c, 0x00464A90, 0x004B31A7);  // 004B31A2 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 004B31A7 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B31AB mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B31B8);  // 004B31B3 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004B31B8 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 004B31BC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B31C3 pop esi
    c.esp = c.esp + 0x14u;  // 004B31C4 add esp, 0x14
    return Ret(c);  // 004B31C7 ret
}

// StaticHashMap_00921D3C_Get_ORAN (004B31D0): (out*, key0, key1) the map at [0x921D3C] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921D14] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00921D3C_Get_ORAN(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004B31D0 push 0xFFFFFFFF
    Push(c, 0x3432DBu);  // 004B31D2 push 0x3432DB
    c.eax = R32(c.fs_base);  // 004B31D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B31DD push eax
    W32(c.fs_base, c.esp);  // 004B31DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B31E5 push ecx
    W32(c.esp, 0x0u);  // 004B31E6 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921D3Cu);  // 004B31ED mov ecx, [0x00921D3C]
    ua = c.ecx;
    Push(c, c.esi);  // 004B31F5 push esi
    if (ua != 0) goto loc_004B3246;  // 004B31F6 jnz 0x004B3246
    Push(c, 0x4u);  // 004B31F8 push 0x04
    Push(c, 0x28u);  // 004B31FA push 0x28
    CallAt(c, 0x002FB3D0, 0x004B3201);  // 004B31FC call 0x002FB3D0
    c.esi = c.eax;  // 004B3201 mov esi, eax
    c.esp = c.esp + 0x8u;  // 004B3203 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 004B3206 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 004B320C mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 004B3214 jz 0x004B322B
        c.eax = c.esp + 0x18u;  // 004B3216 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004B321A push eax
        c.ecx = c.esp + 0x1Cu;  // 004B321B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004B321F push ecx
        c.ecx = c.esi;  // 004B3220 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x004B3227);  // 004B3222 call 0x00461FE0
        c.ecx = c.esi;  // 004B3227 mov ecx, esi
        goto loc_004B322D;  // 004B3229 jmp 0x004B322D
    }
    c.ecx = 0u;  // 004B322B xor ecx, ecx
loc_004B322D:
    c.eax = R32(0x921D14u);  // 004B322D mov eax, [0x00921D14]
    c.eax = c.eax + 1u;  // 004B3232 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004B3233 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921D3Cu, c.ecx);  // 004B323B mov [0x00921D3C], ecx
    W32(0x921D14u, c.eax);  // 004B3241 mov [0x00921D14], eax
loc_004B3246:
    c.edx = R32(c.esp + 0x20u);  // 004B3246 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 004B324A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 004B324E mov esi, [esp+0x18]
    Push(c, c.edx);  // 004B3252 push edx
    Push(c, c.eax);  // 004B3253 push eax
    Push(c, c.esi);  // 004B3254 push esi
    CallAt(c, 0x0045E7B0, 0x004B325A);  // 004B3255 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 004B325A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 004B325E mov eax, esi
    c.esi = Pop(c);  // 004B3260 pop esi
    W32(c.fs_base, c.ecx);  // 004B3261 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004B3268 add esp, 0x10
    return Ret(c);  // 004B326B ret
}

// BroLvl_oran_VarsA_Set (004B3270): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x4B2C40(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_oran_VarsA_Set(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 004B3270 push 0x00
    CallAt(c, 0x004B2C40, 0x004B3277);  // 004B3272 call 0x004B2C40
    c.ecx = R32(c.esp + 0xCu);  // 004B3277 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 004B327B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 004B327F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 004B3283 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 004B3289 mov [esp+0x04], ecx
    if (ua != ub) {  // 004B328D jz 0x004B32AD
        c.edx = c.esp + 0x8u;  // 004B328F lea edx, [esp+0x08]
        Push(c, c.edx);  // 004B3293 push edx
        c.ecx = c.esp + 0x8u;  // 004B3294 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 004B3298 push ecx
        c.ecx = c.eax;  // 004B3299 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x004B32A0);  // 004B329B call 0x00463DD0
        c.ecx = c.eax;  // 004B32A0 mov ecx, eax
        CallAt(c, 0x00460F80, 0x004B32A7);  // 004B32A2 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 004B32A7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 004B32AB mov [eax], edx
    }
    return Ret(c);  // 004B32AD ret
}

// BroLvl_oran_VarsA_Get (004B32B0): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x4B2C40(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_oran_VarsA_Get(X86Context& c) {
    Push(c, c.ecx);  // 004B32B0 push ecx
    Push(c, 0x0u);  // 004B32B1 push 0x00
    CallAt(c, 0x004B2C40, 0x004B32B8);  // 004B32B3 call 0x004B2C40
    c.ecx = R32(c.esp + 0x10u);  // 004B32B8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 004B32BC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004B32C0 add esp, 0x04
    Push(c, c.ecx);  // 004B32C3 push ecx
    Push(c, c.edx);  // 004B32C4 push edx
    c.ecx = c.esp + 0x8u;  // 004B32C5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004B32C9 push ecx
    c.ecx = c.eax;  // 004B32CA mov ecx, eax
    CallAt(c, 0x0045E840, 0x004B32D1);  // 004B32CC call 0x0045E840
    c.eax = R32(c.eax);  // 004B32D1 mov eax, [eax]
    c.ecx = Pop(c);  // 004B32D3 pop ecx
    return Ret(c);  // 004B32D4 ret
}

// BroLvl_oran_VarsB_SetFloat (004B32E0): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x4B2CF0(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_oran_VarsB_SetFloat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 004B32E0 push ecx
    Push(c, 0x0u);  // 004B32E1 push 0x00
    CallAt(c, 0x004B2CF0, 0x004B32E8);  // 004B32E3 call 0x004B2CF0
    c.ecx = R32(c.esp + 0x10u);  // 004B32E8 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 004B32EC movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 004B32F2 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 004B32F6 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004B32FA add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 004B3300 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 004B3305 mov [esp+0x0C], ecx
    if (ua != ub) {  // 004B3309 jz 0x004B3328
        c.edx = c.esp + 0x10u;  // 004B330B lea edx, [esp+0x10]
        Push(c, c.edx);  // 004B330F push edx
        c.ecx = c.esp + 0x10u;  // 004B3310 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004B3314 push ecx
        c.ecx = c.eax;  // 004B3315 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x004B331C);  // 004B3317 call 0x00463EA0
        c.ecx = c.eax;  // 004B331C mov ecx, eax
        CallAt(c, 0x00460FD0, 0x004B3323);  // 004B331E call 0x00460FD0
        c.edx = R32(c.esp);  // 004B3323 mov edx, [esp]
        W32(c.eax, c.edx);  // 004B3326 mov [eax], edx
    }
    c.ecx = Pop(c);  // 004B3328 pop ecx
    return Ret(c);  // 004B3329 ret
}

// BroLvl_oran_VarsB_GetFloat (004B3330): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x4B2CF0(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_oran_VarsB_GetFloat(X86Context& c) {
    Push(c, c.ecx);  // 004B3330 push ecx
    Push(c, 0x0u);  // 004B3331 push 0x00
    CallAt(c, 0x004B2CF0, 0x004B3338);  // 004B3333 call 0x004B2CF0
    c.ecx = R32(c.esp + 0x10u);  // 004B3338 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 004B333C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004B3340 add esp, 0x04
    Push(c, c.ecx);  // 004B3343 push ecx
    Push(c, c.edx);  // 004B3344 push edx
    c.ecx = c.esp + 0x8u;  // 004B3345 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004B3349 push ecx
    c.ecx = c.eax;  // 004B334A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x004B3351);  // 004B334C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 004B3351 fld [eax]
    c.ecx = Pop(c);  // 004B3353 pop ecx
    return Ret(c);  // 004B3354 ret
}

// BroLvl_oran_VarsA_Set_4B3360 (004B3360): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x4B2DA0(0) (HashMap_Index_PROLOGUE_3, then 0x461030) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_oran_VarsA_Set_4B3360(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 004B3360 push 0x00
    CallAt(c, 0x004B2DA0, 0x004B3367);  // 004B3362 call 0x004B2DA0
    c.ecx = R32(c.esp + 0xCu);  // 004B3367 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 004B336B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 004B336F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 004B3373 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 004B3379 mov [esp+0x04], ecx
    if (ua != ub) {  // 004B337D jz 0x004B339D
        c.edx = c.esp + 0x8u;  // 004B337F lea edx, [esp+0x08]
        Push(c, c.edx);  // 004B3383 push edx
        c.ecx = c.esp + 0x8u;  // 004B3384 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 004B3388 push ecx
        c.ecx = c.eax;  // 004B3389 mov ecx, eax
        CallAt(c, 0x00463F70, 0x004B3390);  // 004B338B call 0x00463F70
        c.ecx = c.eax;  // 004B3390 mov ecx, eax
        CallAt(c, 0x00461030, 0x004B3397);  // 004B3392 call 0x00461030
        c.edx = R32(c.esp + 0xCu);  // 004B3397 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 004B339B mov [eax], edx
    }
    return Ret(c);  // 004B339D ret
}

// BroLvl_oran_VarsC_Get (004B33A0): level variable accessor +0x30: (result, key, default) 0x45E910 (result, key, default) on the map of 0x4B2DA0(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_oran_VarsC_Get(X86Context& c) {
    Push(c, c.esi);  // 004B33A0 push esi
    Push(c, 0x0u);  // 004B33A1 push 0x00
    CallAt(c, 0x004B2DA0, 0x004B33A8);  // 004B33A3 call 0x004B2DA0
    c.ecx = R32(c.esp + 0x14u);  // 004B33A8 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 004B33AC mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 004B33B0 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004B33B4 add esp, 0x04
    Push(c, c.ecx);  // 004B33B7 push ecx
    Push(c, c.edx);  // 004B33B8 push edx
    Push(c, c.esi);  // 004B33B9 push esi
    c.ecx = c.eax;  // 004B33BA mov ecx, eax
    CallAt(c, 0x0045E910, 0x004B33C1);  // 004B33BC call 0x0045E910
    c.eax = c.esi;  // 004B33C1 mov eax, esi
    c.esi = Pop(c);  // 004B33C3 pop esi
    return Ret(c);  // 004B33C4 ret
}

// StaticHashMap_00921D4C_SetString_ORAN (004B33D0): (key0, key1, script string by value) the map at [0x921D4C] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921D14] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00921D4C_SetString_ORAN(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004B33D0 push 0xFFFFFFFF
    Push(c, 0x3432C3u);  // 004B33D2 push 0x3432C3
    c.eax = R32(c.fs_base);  // 004B33D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B33DD push eax
    W32(c.fs_base, c.esp);  // 004B33DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B33E5 sub esp, 0x08
    Push(c, c.esi);  // 004B33E8 push esi
    c.eax = R32(0x921D4Cu);  // 004B33E9 mov eax, [0x00921D4C]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 004B33F0 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_004B3443;  // 004B33F8 jnz 0x004B3443
    Push(c, 0x4u);  // 004B33FA push 0x04
    Push(c, 0x28u);  // 004B33FC push 0x28
    CallAt(c, 0x002FB3D0, 0x004B3403);  // 004B33FE call 0x002FB3D0
    c.esi = c.eax;  // 004B3403 mov esi, eax
    c.esp = c.esp + 0x8u;  // 004B3405 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 004B3408 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 004B340E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 004B3413 jz 0x004B342A
        c.eax = c.esp + 0x7u;  // 004B3415 lea eax, [esp+0x07]
        Push(c, c.eax);  // 004B3419 push eax
        c.ecx = c.esp + 0xBu;  // 004B341A lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 004B341E push ecx
        c.ecx = c.esi;  // 004B341F mov ecx, esi
        CallAt(c, 0x00461FE0, 0x004B3426);  // 004B3421 call 0x00461FE0
        c.eax = c.esi;  // 004B3426 mov eax, esi
        goto loc_004B342C;  // 004B3428 jmp 0x004B342C
    }
    c.eax = 0u;  // 004B342A xor eax, eax
loc_004B342C:
    c.ecx = R32(0x921D14u);  // 004B342C mov ecx, [0x00921D14]
    c.ecx = c.ecx + 1u;  // 004B3432 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 004B3433 mov byte ptr [esp+0x14], 0x00
    W32(0x921D4Cu, c.eax);  // 004B3438 mov [0x00921D4C], eax
    W32(0x921D14u, c.ecx);  // 004B343D mov [0x00921D14], ecx
loc_004B3443:
    Push(c, c.ecx);  // 004B3443 push ecx
    c.edx = c.esp + 0x28u;  // 004B3444 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 004B3448 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 004B344A mov [esp+0x0C], esp
    Push(c, c.edx);  // 004B344E push edx
    c.esi = c.eax;  // 004B344F mov esi, eax
    CallAt(c, 0x0011D5E0, 0x004B3456);  // 004B3451 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 004B3456 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 004B345A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 004B345E push eax
    Push(c, c.ecx);  // 004B345F push ecx
    c.ecx = c.esi;  // 004B3460 mov ecx, esi
    CallAt(c, 0x00464A90, 0x004B3467);  // 004B3462 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 004B3467 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B346B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B3478);  // 004B3473 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004B3478 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 004B347C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B3483 pop esi
    c.esp = c.esp + 0x14u;  // 004B3484 add esp, 0x14
    return Ret(c);  // 004B3487 ret
}

// StaticHashMap_00921D4C_Get_ORAN (004B3490): (out*, key0, key1) the map at [0x921D4C] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921D14] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00921D4C_Get_ORAN(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004B3490 push 0xFFFFFFFF
    Push(c, 0x3432DBu);  // 004B3492 push 0x3432DB
    c.eax = R32(c.fs_base);  // 004B3497 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B349D push eax
    W32(c.fs_base, c.esp);  // 004B349E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B34A5 push ecx
    W32(c.esp, 0x0u);  // 004B34A6 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921D4Cu);  // 004B34AD mov ecx, [0x00921D4C]
    ua = c.ecx;
    Push(c, c.esi);  // 004B34B5 push esi
    if (ua != 0) goto loc_004B3506;  // 004B34B6 jnz 0x004B3506
    Push(c, 0x4u);  // 004B34B8 push 0x04
    Push(c, 0x28u);  // 004B34BA push 0x28
    CallAt(c, 0x002FB3D0, 0x004B34C1);  // 004B34BC call 0x002FB3D0
    c.esi = c.eax;  // 004B34C1 mov esi, eax
    c.esp = c.esp + 0x8u;  // 004B34C3 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 004B34C6 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 004B34CC mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 004B34D4 jz 0x004B34EB
        c.eax = c.esp + 0x18u;  // 004B34D6 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004B34DA push eax
        c.ecx = c.esp + 0x1Cu;  // 004B34DB lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004B34DF push ecx
        c.ecx = c.esi;  // 004B34E0 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x004B34E7);  // 004B34E2 call 0x00461FE0
        c.ecx = c.esi;  // 004B34E7 mov ecx, esi
        goto loc_004B34ED;  // 004B34E9 jmp 0x004B34ED
    }
    c.ecx = 0u;  // 004B34EB xor ecx, ecx
loc_004B34ED:
    c.eax = R32(0x921D14u);  // 004B34ED mov eax, [0x00921D14]
    c.eax = c.eax + 1u;  // 004B34F2 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004B34F3 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921D4Cu, c.ecx);  // 004B34FB mov [0x00921D4C], ecx
    W32(0x921D14u, c.eax);  // 004B3501 mov [0x00921D14], eax
loc_004B3506:
    c.edx = R32(c.esp + 0x20u);  // 004B3506 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 004B350A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 004B350E mov esi, [esp+0x18]
    Push(c, c.edx);  // 004B3512 push edx
    Push(c, c.eax);  // 004B3513 push eax
    Push(c, c.esi);  // 004B3514 push esi
    CallAt(c, 0x0045E7B0, 0x004B351A);  // 004B3515 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 004B351A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 004B351E mov eax, esi
    c.esi = Pop(c);  // 004B3520 pop esi
    W32(c.fs_base, c.ecx);  // 004B3521 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004B3528 add esp, 0x10
    return Ret(c);  // 004B352B ret
}

// BroLvl_oran_VarsA_Set_4B3530 (004B3530): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x4B2F00(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_oran_VarsA_Set_4B3530(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 004B3530 push 0x00
    CallAt(c, 0x004B2F00, 0x004B3537);  // 004B3532 call 0x004B2F00
    c.ecx = R32(c.esp + 0xCu);  // 004B3537 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 004B353B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 004B353F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 004B3543 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 004B3549 mov [esp+0x04], ecx
    if (ua != ub) {  // 004B354D jz 0x004B356D
        c.edx = c.esp + 0x8u;  // 004B354F lea edx, [esp+0x08]
        Push(c, c.edx);  // 004B3553 push edx
        c.ecx = c.esp + 0x8u;  // 004B3554 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 004B3558 push ecx
        c.ecx = c.eax;  // 004B3559 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x004B3560);  // 004B355B call 0x00463DD0
        c.ecx = c.eax;  // 004B3560 mov ecx, eax
        CallAt(c, 0x00460F80, 0x004B3567);  // 004B3562 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 004B3567 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 004B356B mov [eax], edx
    }
    return Ret(c);  // 004B356D ret
}

// BroLvl_oran_VarsA_Get_4B3570 (004B3570): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x4B2F00(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_oran_VarsA_Get_4B3570(X86Context& c) {
    Push(c, c.ecx);  // 004B3570 push ecx
    Push(c, 0x0u);  // 004B3571 push 0x00
    CallAt(c, 0x004B2F00, 0x004B3578);  // 004B3573 call 0x004B2F00
    c.ecx = R32(c.esp + 0x10u);  // 004B3578 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 004B357C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004B3580 add esp, 0x04
    Push(c, c.ecx);  // 004B3583 push ecx
    Push(c, c.edx);  // 004B3584 push edx
    c.ecx = c.esp + 0x8u;  // 004B3585 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004B3589 push ecx
    c.ecx = c.eax;  // 004B358A mov ecx, eax
    CallAt(c, 0x0045E840, 0x004B3591);  // 004B358C call 0x0045E840
    c.eax = R32(c.eax);  // 004B3591 mov eax, [eax]
    c.ecx = Pop(c);  // 004B3593 pop ecx
    return Ret(c);  // 004B3594 ret
}

// BroLvl_oran_VarsB_SetFloat_4B35A0 (004B35A0): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x4B2FB0(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_oran_VarsB_SetFloat_4B35A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 004B35A0 push ecx
    Push(c, 0x0u);  // 004B35A1 push 0x00
    CallAt(c, 0x004B2FB0, 0x004B35A8);  // 004B35A3 call 0x004B2FB0
    c.ecx = R32(c.esp + 0x10u);  // 004B35A8 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 004B35AC movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 004B35B2 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 004B35B6 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004B35BA add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 004B35C0 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 004B35C5 mov [esp+0x0C], ecx
    if (ua != ub) {  // 004B35C9 jz 0x004B35E8
        c.edx = c.esp + 0x10u;  // 004B35CB lea edx, [esp+0x10]
        Push(c, c.edx);  // 004B35CF push edx
        c.ecx = c.esp + 0x10u;  // 004B35D0 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004B35D4 push ecx
        c.ecx = c.eax;  // 004B35D5 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x004B35DC);  // 004B35D7 call 0x00463EA0
        c.ecx = c.eax;  // 004B35DC mov ecx, eax
        CallAt(c, 0x00460FD0, 0x004B35E3);  // 004B35DE call 0x00460FD0
        c.edx = R32(c.esp);  // 004B35E3 mov edx, [esp]
        W32(c.eax, c.edx);  // 004B35E6 mov [eax], edx
    }
    c.ecx = Pop(c);  // 004B35E8 pop ecx
    return Ret(c);  // 004B35E9 ret
}

// BroLvl_oran_VarsB_GetFloat_4B35F0 (004B35F0): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x4B2FB0(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_oran_VarsB_GetFloat_4B35F0(X86Context& c) {
    Push(c, c.ecx);  // 004B35F0 push ecx
    Push(c, 0x0u);  // 004B35F1 push 0x00
    CallAt(c, 0x004B2FB0, 0x004B35F8);  // 004B35F3 call 0x004B2FB0
    c.ecx = R32(c.esp + 0x10u);  // 004B35F8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 004B35FC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004B3600 add esp, 0x04
    Push(c, c.ecx);  // 004B3603 push ecx
    Push(c, c.edx);  // 004B3604 push edx
    c.ecx = c.esp + 0x8u;  // 004B3605 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004B3609 push ecx
    c.ecx = c.eax;  // 004B360A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x004B3611);  // 004B360C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 004B3611 fld [eax]
    c.ecx = Pop(c);  // 004B3613 pop ecx
    return Ret(c);  // 004B3614 ret
}

// BroLvl_oran_VarsA_Set_4B3620 (004B3620): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x4B3060(0) (HashMap_Index_PROLOGUE_3, then 0x461080) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_oran_VarsA_Set_4B3620(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 004B3620 push 0x00
    CallAt(c, 0x004B3060, 0x004B3627);  // 004B3622 call 0x004B3060
    c.ecx = R32(c.esp + 0xCu);  // 004B3627 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 004B362B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 004B362F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 004B3633 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 004B3639 mov [esp+0x04], ecx
    if (ua != ub) {  // 004B363D jz 0x004B365D
        c.edx = c.esp + 0x8u;  // 004B363F lea edx, [esp+0x08]
        Push(c, c.edx);  // 004B3643 push edx
        c.ecx = c.esp + 0x8u;  // 004B3644 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 004B3648 push ecx
        c.ecx = c.eax;  // 004B3649 mov ecx, eax
        CallAt(c, 0x00464040, 0x004B3650);  // 004B364B call 0x00464040
        c.ecx = c.eax;  // 004B3650 mov ecx, eax
        CallAt(c, 0x00461080, 0x004B3657);  // 004B3652 call 0x00461080
        c.edx = R32(c.esp + 0xCu);  // 004B3657 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 004B365B mov [eax], edx
    }
    return Ret(c);  // 004B365D ret
}

// BroLvl_oran_VarsC_Get_4B3660 (004B3660): level variable accessor +0x30: (result, key, default) 0x45E970 (result, key, default) on the map of 0x4B3060(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_oran_VarsC_Get_4B3660(X86Context& c) {
    Push(c, c.esi);  // 004B3660 push esi
    Push(c, 0x0u);  // 004B3661 push 0x00
    CallAt(c, 0x004B3060, 0x004B3668);  // 004B3663 call 0x004B3060
    c.ecx = R32(c.esp + 0x14u);  // 004B3668 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 004B366C mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 004B3670 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004B3674 add esp, 0x04
    Push(c, c.ecx);  // 004B3677 push ecx
    Push(c, c.edx);  // 004B3678 push edx
    Push(c, c.esi);  // 004B3679 push esi
    c.ecx = c.eax;  // 004B367A mov ecx, eax
    CallAt(c, 0x0045E970, 0x004B3681);  // 004B367C call 0x0045E970
    c.eax = c.esi;  // 004B3681 mov eax, esi
    c.esi = Pop(c);  // 004B3683 pop esi
    return Ret(c);  // 004B3684 ret
}

// StaticHashMap_921D5C_CreateOrDestroy_ORAN (004B3690): (byte destroy) with destroy 0 and no map at [0x00921D5C] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921D14] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00921D5C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921D5C_CreateOrDestroy_ORAN(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004B3690 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004B3696 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004B369A push 0xFFFFFFFF
    Push(c, 0x3432FBu);  // 004B369C push 0x3432FB
    Push(c, c.eax);  // 004B36A1 push eax
    c.eax = R32(0x921D5Cu);  // 004B36A2 mov eax, [0x00921D5C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004B36A9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004B36B0 push esi
    if (ua == 0) {  // 004B36B1 jnz 0x004B36FE
        if ((c.ecx & 0xFF) != 0) goto loc_004B3728;  // 004B36B5 jnz 0x004B3728
        Push(c, 0x4u);  // 004B36B7 push 0x04
        Push(c, 0x28u);  // 004B36B9 push 0x28
        CallAt(c, 0x002FB3D0, 0x004B36C0);  // 004B36BB call 0x002FB3D0
        c.esi = c.eax;  // 004B36C0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004B36C2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004B36C5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004B36CB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004B36D3 jz 0x004B36F1
            c.eax = c.esp + 0x14u;  // 004B36D5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004B36D9 push eax
            c.ecx = c.esp + 0x18u;  // 004B36DA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004B36DE push ecx
            c.ecx = c.esi;  // 004B36DF mov ecx, esi
            CallAt(c, 0x00463100, 0x004B36E6);  // 004B36E1 call 0x00463100
            c.ecx = R32(0x921D14u);  // 004B36E6 mov ecx, [0x00921D14]
            c.eax = c.esi;  // 004B36EC mov eax, esi
            c.ecx = c.ecx + 1u;  // 004B36EE inc ecx
            goto loc_004B371D;  // 004B36EF jmp 0x004B371D
        }
        c.ecx = R32(0x921D14u);  // 004B36F1 mov ecx, [0x00921D14]
        c.esi = 0u;  // 004B36F7 xor esi, esi
        c.eax = c.esi;  // 004B36F9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004B36FB inc ecx
        goto loc_004B371D;  // 004B36FC jmp 0x004B371D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004B3728;  // 004B3700 jz 0x004B3728
    c.ecx = c.eax;  // 004B3702 mov ecx, eax
    c.esi = c.eax;  // 004B3704 mov esi, eax
    CallAt(c, 0x00462490, 0x004B370B);  // 004B3706 call 0x00462490
    Push(c, c.esi);  // 004B370B push esi
    CallAt(c, 0x002F5E10, 0x004B3711);  // 004B370C call 0x002F5E10
    c.ecx = R32(0x921D14u);  // 004B3711 mov ecx, [0x00921D14]
    c.esp = c.esp + 0x4u;  // 004B3717 add esp, 0x04
    c.eax = 0u;  // 004B371A xor eax, eax
    c.ecx = c.ecx - 1u;  // 004B371C dec ecx
loc_004B371D:
    W32(0x921D5Cu, c.eax);  // 004B371D mov [0x00921D5C], eax
    W32(0x921D14u, c.ecx);  // 004B3722 mov [0x00921D14], ecx
loc_004B3728:
    c.ecx = R32(c.esp + 0x4u);  // 004B3728 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004B372C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B3733 pop esi
    c.esp = c.esp + 0xCu;  // 004B3734 add esp, 0x0C
    return Ret(c);  // 004B3737 ret
}

// StaticHashMap_921D60_CreateOrDestroy_ORAN (004B3740): (byte destroy) with destroy 0 and no map at [0x00921D60] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921D14] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00921D60] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921D60_CreateOrDestroy_ORAN(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004B3740 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004B3746 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004B374A push 0xFFFFFFFF
    Push(c, 0x3432FBu);  // 004B374C push 0x3432FB
    Push(c, c.eax);  // 004B3751 push eax
    c.eax = R32(0x921D60u);  // 004B3752 mov eax, [0x00921D60]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004B3759 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004B3760 push esi
    if (ua == 0) {  // 004B3761 jnz 0x004B37AE
        if ((c.ecx & 0xFF) != 0) goto loc_004B37D8;  // 004B3765 jnz 0x004B37D8
        Push(c, 0x4u);  // 004B3767 push 0x04
        Push(c, 0x28u);  // 004B3769 push 0x28
        CallAt(c, 0x002FB3D0, 0x004B3770);  // 004B376B call 0x002FB3D0
        c.esi = c.eax;  // 004B3770 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004B3772 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004B3775 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004B377B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004B3783 jz 0x004B37A1
            c.eax = c.esp + 0x14u;  // 004B3785 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004B3789 push eax
            c.ecx = c.esp + 0x18u;  // 004B378A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004B378E push ecx
            c.ecx = c.esi;  // 004B378F mov ecx, esi
            CallAt(c, 0x00463180, 0x004B3796);  // 004B3791 call 0x00463180
            c.ecx = R32(0x921D14u);  // 004B3796 mov ecx, [0x00921D14]
            c.eax = c.esi;  // 004B379C mov eax, esi
            c.ecx = c.ecx + 1u;  // 004B379E inc ecx
            goto loc_004B37CD;  // 004B379F jmp 0x004B37CD
        }
        c.ecx = R32(0x921D14u);  // 004B37A1 mov ecx, [0x00921D14]
        c.esi = 0u;  // 004B37A7 xor esi, esi
        c.eax = c.esi;  // 004B37A9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004B37AB inc ecx
        goto loc_004B37CD;  // 004B37AC jmp 0x004B37CD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004B37D8;  // 004B37B0 jz 0x004B37D8
    c.ecx = c.eax;  // 004B37B2 mov ecx, eax
    c.esi = c.eax;  // 004B37B4 mov esi, eax
    CallAt(c, 0x00462500, 0x004B37BB);  // 004B37B6 call 0x00462500
    Push(c, c.esi);  // 004B37BB push esi
    CallAt(c, 0x002F5E10, 0x004B37C1);  // 004B37BC call 0x002F5E10
    c.ecx = R32(0x921D14u);  // 004B37C1 mov ecx, [0x00921D14]
    c.esp = c.esp + 0x4u;  // 004B37C7 add esp, 0x04
    c.eax = 0u;  // 004B37CA xor eax, eax
    c.ecx = c.ecx - 1u;  // 004B37CC dec ecx
loc_004B37CD:
    W32(0x921D60u, c.eax);  // 004B37CD mov [0x00921D60], eax
    W32(0x921D14u, c.ecx);  // 004B37D2 mov [0x00921D14], ecx
loc_004B37D8:
    c.ecx = R32(c.esp + 0x4u);  // 004B37D8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004B37DC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B37E3 pop esi
    c.esp = c.esp + 0xCu;  // 004B37E4 add esp, 0x0C
    return Ret(c);  // 004B37E7 ret
}

// StaticHashMap_921D64_CreateOrDestroy_ORAN (004B37F0): (byte destroy) with destroy 0 and no map at [0x00921D64] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921D14] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00921D64] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921D64_CreateOrDestroy_ORAN(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004B37F0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004B37F6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004B37FA push 0xFFFFFFFF
    Push(c, 0x3432FBu);  // 004B37FC push 0x3432FB
    Push(c, c.eax);  // 004B3801 push eax
    c.eax = R32(0x921D64u);  // 004B3802 mov eax, [0x00921D64]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004B3809 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004B3810 push esi
    if (ua == 0) {  // 004B3811 jnz 0x004B385E
        if ((c.ecx & 0xFF) != 0) goto loc_004B3888;  // 004B3815 jnz 0x004B3888
        Push(c, 0x4u);  // 004B3817 push 0x04
        Push(c, 0x28u);  // 004B3819 push 0x28
        CallAt(c, 0x002FB3D0, 0x004B3820);  // 004B381B call 0x002FB3D0
        c.esi = c.eax;  // 004B3820 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004B3822 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004B3825 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004B382B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004B3833 jz 0x004B3851
            c.eax = c.esp + 0x14u;  // 004B3835 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004B3839 push eax
            c.ecx = c.esp + 0x18u;  // 004B383A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004B383E push ecx
            c.ecx = c.esi;  // 004B383F mov ecx, esi
            CallAt(c, 0x00463100, 0x004B3846);  // 004B3841 call 0x00463100
            c.ecx = R32(0x921D14u);  // 004B3846 mov ecx, [0x00921D14]
            c.eax = c.esi;  // 004B384C mov eax, esi
            c.ecx = c.ecx + 1u;  // 004B384E inc ecx
            goto loc_004B387D;  // 004B384F jmp 0x004B387D
        }
        c.ecx = R32(0x921D14u);  // 004B3851 mov ecx, [0x00921D14]
        c.esi = 0u;  // 004B3857 xor esi, esi
        c.eax = c.esi;  // 004B3859 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004B385B inc ecx
        goto loc_004B387D;  // 004B385C jmp 0x004B387D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004B3888;  // 004B3860 jz 0x004B3888
    c.ecx = c.eax;  // 004B3862 mov ecx, eax
    c.esi = c.eax;  // 004B3864 mov esi, eax
    CallAt(c, 0x00462490, 0x004B386B);  // 004B3866 call 0x00462490
    Push(c, c.esi);  // 004B386B push esi
    CallAt(c, 0x002F5E10, 0x004B3871);  // 004B386C call 0x002F5E10
    c.ecx = R32(0x921D14u);  // 004B3871 mov ecx, [0x00921D14]
    c.esp = c.esp + 0x4u;  // 004B3877 add esp, 0x04
    c.eax = 0u;  // 004B387A xor eax, eax
    c.ecx = c.ecx - 1u;  // 004B387C dec ecx
loc_004B387D:
    W32(0x921D64u, c.eax);  // 004B387D mov [0x00921D64], eax
    W32(0x921D14u, c.ecx);  // 004B3882 mov [0x00921D14], ecx
loc_004B3888:
    c.ecx = R32(c.esp + 0x4u);  // 004B3888 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004B388C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B3893 pop esi
    c.esp = c.esp + 0xCu;  // 004B3894 add esp, 0x0C
    return Ret(c);  // 004B3897 ret
}

// StaticHashMap_921D68_CreateOrDestroy_ORAN (004B38A0): (byte destroy) with destroy 0 and no map at [0x00921D68] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921D14] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00921D68] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921D68_CreateOrDestroy_ORAN(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004B38A0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004B38A6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004B38AA push 0xFFFFFFFF
    Push(c, 0x3432FBu);  // 004B38AC push 0x3432FB
    Push(c, c.eax);  // 004B38B1 push eax
    c.eax = R32(0x921D68u);  // 004B38B2 mov eax, [0x00921D68]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004B38B9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004B38C0 push esi
    if (ua == 0) {  // 004B38C1 jnz 0x004B390E
        if ((c.ecx & 0xFF) != 0) goto loc_004B3938;  // 004B38C5 jnz 0x004B3938
        Push(c, 0x4u);  // 004B38C7 push 0x04
        Push(c, 0x28u);  // 004B38C9 push 0x28
        CallAt(c, 0x002FB3D0, 0x004B38D0);  // 004B38CB call 0x002FB3D0
        c.esi = c.eax;  // 004B38D0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004B38D2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004B38D5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004B38DB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004B38E3 jz 0x004B3901
            c.eax = c.esp + 0x14u;  // 004B38E5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004B38E9 push eax
            c.ecx = c.esp + 0x18u;  // 004B38EA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004B38EE push ecx
            c.ecx = c.esi;  // 004B38EF mov ecx, esi
            CallAt(c, 0x00463180, 0x004B38F6);  // 004B38F1 call 0x00463180
            c.ecx = R32(0x921D14u);  // 004B38F6 mov ecx, [0x00921D14]
            c.eax = c.esi;  // 004B38FC mov eax, esi
            c.ecx = c.ecx + 1u;  // 004B38FE inc ecx
            goto loc_004B392D;  // 004B38FF jmp 0x004B392D
        }
        c.ecx = R32(0x921D14u);  // 004B3901 mov ecx, [0x00921D14]
        c.esi = 0u;  // 004B3907 xor esi, esi
        c.eax = c.esi;  // 004B3909 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004B390B inc ecx
        goto loc_004B392D;  // 004B390C jmp 0x004B392D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004B3938;  // 004B3910 jz 0x004B3938
    c.ecx = c.eax;  // 004B3912 mov ecx, eax
    c.esi = c.eax;  // 004B3914 mov esi, eax
    CallAt(c, 0x00462500, 0x004B391B);  // 004B3916 call 0x00462500
    Push(c, c.esi);  // 004B391B push esi
    CallAt(c, 0x002F5E10, 0x004B3921);  // 004B391C call 0x002F5E10
    c.ecx = R32(0x921D14u);  // 004B3921 mov ecx, [0x00921D14]
    c.esp = c.esp + 0x4u;  // 004B3927 add esp, 0x04
    c.eax = 0u;  // 004B392A xor eax, eax
    c.ecx = c.ecx - 1u;  // 004B392C dec ecx
loc_004B392D:
    W32(0x921D68u, c.eax);  // 004B392D mov [0x00921D68], eax
    W32(0x921D14u, c.ecx);  // 004B3932 mov [0x00921D14], ecx
loc_004B3938:
    c.ecx = R32(c.esp + 0x4u);  // 004B3938 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004B393C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B3943 pop esi
    c.esp = c.esp + 0xCu;  // 004B3944 add esp, 0x0C
    return Ret(c);  // 004B3947 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00466490) { decomp::BroLvl_oran_Nop_466490(ctx); }
DECOMP_FUNC(00466A10) { decomp::BroLvl_oran_Nop_466A10(ctx); }
DECOMP_FUNC(00469FB0) { decomp::BroLvl_oran_LevelApi_Empty74(ctx); }
DECOMP_FUNC(0046A0C0) { decomp::BroLvl_oran_LevelApi_Empty74_46A0C0(ctx); }
DECOMP_FUNC(0046A0D0) { decomp::BroLvl_oran_LevelApi_BothTrue(ctx); }
DECOMP_FUNC(0046A290) { decomp::BroLvl_oran_LevelApi_AnimHandle(ctx); }
DECOMP_FUNC(0046A2C0) { decomp::BroLvl_oran_Nop_46A2C0(ctx); }
DECOMP_FUNC(0046A2D0) { decomp::BroLvl_oran_Nop_46A2D0(ctx); }
DECOMP_FUNC(0046A330) { decomp::BroLvl_oran_Nop_46A330(ctx); }
DECOMP_FUNC(0046BFB0) { decomp::BroLvl_oran_LevelApi_Empty74_46BFB0(ctx); }
DECOMP_FUNC(0046FF60) { decomp::BroLvl_oran_GetEntKey555635D6(ctx); }
DECOMP_FUNC(0046FF90) { decomp::ScrField_003BEA65_ORAN(ctx); }
DECOMP_FUNC(0046FFE0) { decomp::BroLvl_oran_GetEntKeyD5C6FAD0(ctx); }
DECOMP_FUNC(00470010) { decomp::ScrField_1E04C0EB_ORAN(ctx); }
DECOMP_FUNC(00470060) { decomp::ScrField_1E04C0EB_IsDefined_ORAN(ctx); }
DECOMP_FUNC(004700C0) { decomp::ScrField_0001B6CD_ORAN(ctx); }
DECOMP_FUNC(00470100) { decomp::ScrField_85AE1DDC_ORAN(ctx); }
DECOMP_FUNC(00470140) { decomp::ScrField_85AE1DDC_IsDefined_ORAN(ctx); }
DECOMP_FUNC(004701A0) { decomp::ScrField_2DEF95A4_ORAN(ctx); }
DECOMP_FUNC(004701F0) { decomp::BroLvl_oran_InitEntKeyFD2768EA(ctx); }
DECOMP_FUNC(00470230) { decomp::ScrField_FD2768EA_IsSet_ORAN(ctx); }
DECOMP_FUNC(00470290) { decomp::ScrField_44AF95A3_ORAN(ctx); }
DECOMP_FUNC(004702E0) { decomp::ScrField_19C98AF3_ORAN(ctx); }
DECOMP_FUNC(00470330) { decomp::ScrField_94CE1DDC_ORAN(ctx); }
DECOMP_FUNC(00470370) { decomp::ScrField_94CE1DDC_IsDefined_ORAN(ctx); }
DECOMP_FUNC(004703D0) { decomp::ScrField_B9F3D493_ORAN(ctx); }
DECOMP_FUNC(00470420) { decomp::ScrField_E3889522_ORAN(ctx); }
DECOMP_FUNC(00470470) { decomp::ScrField_A3E9607C_ORAN(ctx); }
DECOMP_FUNC(004704C0) { decomp::ScrField_553B0140_ORAN(ctx); }
DECOMP_FUNC(00470500) { decomp::ScrField_553B0140_IsDefined_ORAN(ctx); }
DECOMP_FUNC(00470560) { decomp::ScrField_6E4EE086_ORAN(ctx); }
DECOMP_FUNC(00470610) { decomp::ScrField_16257847_ORAN(ctx); }
DECOMP_FUNC(00470660) { decomp::ScrField_C4DEF844_ORAN(ctx); }
DECOMP_FUNC(004890F0) { decomp::BroLvl_oran_LevelApi_Empty74_4890F0(ctx); }
DECOMP_FUNC(004A33C0) { decomp::BroLvl_oran_SetVarAccessors(ctx); }
DECOMP_FUNC(004AFBA0) { decomp::std_fill_u32_ORAN(ctx); }
DECOMP_FUNC(004AFBC0) { decomp::AeThreadFunctor2_ent_i_Invoke_ORAN(ctx); }
DECOMP_FUNC(004AFE20) { decomp::AeThreadFunctor3_ent_str_f_ORAN_Ctor(ctx); }
DECOMP_FUNC(004AFE90) { decomp::AeThreadFunctor3_ent_str_f_ORAN_Ctor_4AFE90(ctx); }
DECOMP_FUNC(004AFF00) { decomp::AeThreadFunctor3_ent_str_f_Invoke_ORAN(ctx); }
DECOMP_FUNC(004B0030) { decomp::AeThreadFunctor3_ent_ent_str_ORAN_Ctor(ctx); }
DECOMP_FUNC(004B0120) { decomp::AeThreadFunctor3_ent_f_ent_Invoke_ORAN(ctx); }
DECOMP_FUNC(004B0140) { decomp::AeThreadFunctor4_ent_str_f_f_ORAN_Ctor(ctx); }
DECOMP_FUNC(004B01B0) { decomp::AeThreadFunctor4_ent_str_f_f_Invoke_ORAN(ctx); }
DECOMP_FUNC(004B0320) { decomp::AeThreadFunctor3_ent_i_f_Invoke_ORAN(ctx); }
DECOMP_FUNC(004B04F0) { decomp::Scr_StartThread_ent_i_ORAN(ctx); }
DECOMP_FUNC(004B0540) { decomp::Scr_StartThread_ent_i_f_f_i_i_i_ORAN(ctx); }
DECOMP_FUNC(004B05C0) { decomp::Scr_StartThread_ent_str_f_f_ORAN(ctx); }
DECOMP_FUNC(004B0650) { decomp::Scr_StartThread_ent_i_i_b_ORAN(ctx); }
DECOMP_FUNC(004B07B0) { decomp::Scr_StartThread_ent_ent_hash_str_ent_ent_b_ORAN(ctx); }
DECOMP_FUNC(004B0850) { decomp::Scr_StartThread_ent_str_f_ORAN(ctx); }
DECOMP_FUNC(004B0950) { decomp::Scr_StartThread_ent_str_f_ORAN_4B0950(ctx); }
DECOMP_FUNC(004B0AE0) { decomp::Scr_StartThread_ent_str_f_ORAN_4B0AE0(ctx); }
DECOMP_FUNC(004B0C40) { decomp::Scr_StartThread_ent_str_f_f_ORAN_4B0C40(ctx); }
DECOMP_FUNC(004B0D60) { decomp::Scr_StartThread_ent_ent_ent_ORAN(ctx); }
DECOMP_FUNC(004B0DC0) { decomp::std_copy_backward_u32_ORAN(ctx); }
DECOMP_FUNC(004B0DF0) { decomp::BroLvl_oran_SetVtable7F48D4(ctx); }
DECOMP_FUNC(004B0E00) { decomp::BroLvl_oran_Dtor_StringC(ctx); }
DECOMP_FUNC(004B0E50) { decomp::AeThreadFunctor_ORAN_DeletingDtor(ctx); }
DECOMP_FUNC(004B0E70) { decomp::AeThreadFunctor_ORAN_Dtor(ctx); }
DECOMP_FUNC(004B0EC0) { decomp::AeThreadFunctor_ORAN_DeletingDtor_4B0EC0(ctx); }
DECOMP_FUNC(004B0EE0) { decomp::BroLvl_oran_Dtor_String10(ctx); }
DECOMP_FUNC(004B0F30) { decomp::AeThreadFunctor_ORAN_DeletingDtor_4B0F30(ctx); }
DECOMP_FUNC(004B0F50) { decomp::AeThreadFunctor_ORAN_DeletingDtor_4B0F50(ctx); }
DECOMP_FUNC(004B1230) { decomp::std_uninitialized_copy_u32_ORAN(ctx); }
DECOMP_FUNC(004B12A0) { decomp::std_list_Clear_Plain_ORAN(ctx); }
DECOMP_FUNC(004B1300) { decomp::BroLvl_oran_NewPairNode(ctx); }
DECOMP_FUNC(004B16D0) { decomp::AeThreadFunctor4_ent_arrent_hash_hash_ORAN_Ctor(ctx); }
DECOMP_FUNC(004B1750) { decomp::std_uninitialized_fill_n_u32_ORAN(ctx); }
DECOMP_FUNC(004B1810) { decomp::AeThreadFunctor4_ent_arrent_hash_hash_Invoke_ORAN(ctx); }
DECOMP_FUNC(004B18E0) { decomp::Scr_StartThread_ent_vec_f_str_ORAN(ctx); }
DECOMP_FUNC(004B1970) { decomp::AeThreadFunctor_ORAN_DeletingDtor_4B1970(ctx); }
DECOMP_FUNC(004B1990) { decomp::AeThreadFunctor_ORAN_Dtor_6(ctx); }
DECOMP_FUNC(004B1AA0) { decomp::BroLvl_oran_UninitFillN(ctx); }
DECOMP_FUNC(004B1C80) { decomp::BroLvl_oran_DynArray_Clear(ctx); }
DECOMP_FUNC(004B1CB0) { decomp::PtrVector_Erase_ORAN(ctx); }
DECOMP_FUNC(004B1DA0) { decomp::HashMap_Dtor_ORAN(ctx); }
DECOMP_FUNC(004B1E10) { decomp::std_list_IncSize_ORAN(ctx); }
DECOMP_FUNC(004B2100) { decomp::std_list_IncSize_ORAN_4B2100(ctx); }
DECOMP_FUNC(004B23F0) { decomp::std_vector_Buy4_ORAN(ctx); }
DECOMP_FUNC(004B2440) { decomp::WordVector_Resize_ORAN(ctx); }
DECOMP_FUNC(004B24B0) { decomp::WordVector_Resize_ORAN_4B24B0(ctx); }
DECOMP_FUNC(004B2520) { decomp::std_vector_ConstructN4_ORAN(ctx); }
DECOMP_FUNC(004B25A0) { decomp::HashMap_Ctor_ORAN(ctx); }
DECOMP_FUNC(004B2AC0) { decomp::BroLvl_oran_FloatMap_Index(ctx); }
DECOMP_FUNC(004B2B90) { decomp::StaticHashMap_921D3C_CreateOrDestroy_ORAN(ctx); }
DECOMP_FUNC(004B2C40) { decomp::StaticHashMap_921D40_CreateOrDestroy_ORAN(ctx); }
DECOMP_FUNC(004B2CF0) { decomp::StaticHashMap_921D44_CreateOrDestroy_ORAN(ctx); }
DECOMP_FUNC(004B2DA0) { decomp::StaticHashMap_921D48_CreateOrDestroy_ORAN(ctx); }
DECOMP_FUNC(004B2E50) { decomp::StaticHashMap_921D4C_CreateOrDestroy_ORAN(ctx); }
DECOMP_FUNC(004B2F00) { decomp::StaticHashMap_921D50_CreateOrDestroy_ORAN(ctx); }
DECOMP_FUNC(004B2FB0) { decomp::StaticHashMap_921D54_CreateOrDestroy_ORAN(ctx); }
DECOMP_FUNC(004B3060) { decomp::StaticHashMap_921D58_CreateOrDestroy_ORAN(ctx); }
DECOMP_FUNC(004B3110) { decomp::StaticHashMap_00921D3C_SetString_ORAN(ctx); }
DECOMP_FUNC(004B31D0) { decomp::StaticHashMap_00921D3C_Get_ORAN(ctx); }
DECOMP_FUNC(004B3270) { decomp::BroLvl_oran_VarsA_Set(ctx); }
DECOMP_FUNC(004B32B0) { decomp::BroLvl_oran_VarsA_Get(ctx); }
DECOMP_FUNC(004B32E0) { decomp::BroLvl_oran_VarsB_SetFloat(ctx); }
DECOMP_FUNC(004B3330) { decomp::BroLvl_oran_VarsB_GetFloat(ctx); }
DECOMP_FUNC(004B3360) { decomp::BroLvl_oran_VarsA_Set_4B3360(ctx); }
DECOMP_FUNC(004B33A0) { decomp::BroLvl_oran_VarsC_Get(ctx); }
DECOMP_FUNC(004B33D0) { decomp::StaticHashMap_00921D4C_SetString_ORAN(ctx); }
DECOMP_FUNC(004B3490) { decomp::StaticHashMap_00921D4C_Get_ORAN(ctx); }
DECOMP_FUNC(004B3530) { decomp::BroLvl_oran_VarsA_Set_4B3530(ctx); }
DECOMP_FUNC(004B3570) { decomp::BroLvl_oran_VarsA_Get_4B3570(ctx); }
DECOMP_FUNC(004B35A0) { decomp::BroLvl_oran_VarsB_SetFloat_4B35A0(ctx); }
DECOMP_FUNC(004B35F0) { decomp::BroLvl_oran_VarsB_GetFloat_4B35F0(ctx); }
DECOMP_FUNC(004B3620) { decomp::BroLvl_oran_VarsA_Set_4B3620(ctx); }
DECOMP_FUNC(004B3660) { decomp::BroLvl_oran_VarsC_Get_4B3660(ctx); }
DECOMP_FUNC(004B3690) { decomp::StaticHashMap_921D5C_CreateOrDestroy_ORAN(ctx); }
DECOMP_FUNC(004B3740) { decomp::StaticHashMap_921D60_CreateOrDestroy_ORAN(ctx); }
DECOMP_FUNC(004B37F0) { decomp::StaticHashMap_921D64_CreateOrDestroy_ORAN(ctx); }
DECOMP_FUNC(004B38A0) { decomp::StaticHashMap_921D68_CreateOrDestroy_ORAN(ctx); }
