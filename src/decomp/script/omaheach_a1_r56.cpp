// script / OMAHEACH mission section, agent 1 round 56: the omaheach level script's functions whose code is the same, instruction
// for instruction, as a PROLOGUE or ORAN function decompiled in rounds 38-48 (only the addresses differ: the section's own
// callees, globals, keys and vtables), drafted by tools/decomp/draft.py and reviewed against the game's listing (each
// line keeps the instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_omaheach_Nop_6923C0 (006923C0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_omaheach_Nop_6923C0(X86Context& c) {
    return Ret(c);  // 006923C0 ret
}

// BroLvl_omaheach_Unwind_ReleaseString8_6923D0 (006923D0): an unwind piece: the script string at [esp+0x8] released (tail jump to ScriptString_Release) (the same code as BroLvl_prologue_Unwind_ReleaseString8_41A4A0, 0x0041A4A0, of PROLOGUE)
void BroLvl_omaheach_Unwind_ReleaseString8_6923D0(X86Context& c) {
    c.ecx = c.esp + 0x8u;  // 006923D0 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 006923D4 jmp 0x0011D640
}

// BroLvl_omaheach_Unwind_ReleaseString8_692420 (00692420): an unwind piece: the script string at [esp+0x8] released (tail jump to ScriptString_Release) (the same code as BroLvl_prologue_Unwind_ReleaseString8_41A4A0, 0x0041A4A0, of PROLOGUE)
void BroLvl_omaheach_Unwind_ReleaseString8_692420(X86Context& c) {
    c.ecx = c.esp + 0x8u;  // 00692420 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 00692424 jmp 0x0011D640
}

// BroLvl_omaheach_Unwind_ReleaseString8_692430 (00692430): an unwind piece: the script string at [esp+0x8] released (tail jump to ScriptString_Release) (the same code as BroLvl_prologue_Unwind_ReleaseString8_41A4A0, 0x0041A4A0, of PROLOGUE)
void BroLvl_omaheach_Unwind_ReleaseString8_692430(X86Context& c) {
    c.ecx = c.esp + 0x8u;  // 00692430 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 00692434 jmp 0x0011D640
}

// BroLvl_omaheach_Unwind_ReleaseString14 (00692560): an unwind piece: the script string at [esp+0x14] released (tail jump to ScriptString_Release) (the same code as BroLvl_prologue_Unwind_ReleaseString14, 0x0041A3E0, of PROLOGUE)
void BroLvl_omaheach_Unwind_ReleaseString14(X86Context& c) {
    c.ecx = c.esp + 0x14u;  // 00692560 lea ecx, [esp+0x14]
    return Jump(c, 0x0011D640);  // 00692564 jmp 0x0011D640
}

// BroLvl_omaheach_Nop_6925C0 (006925C0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_omaheach_Nop_6925C0(X86Context& c) {
    return Ret(c);  // 006925C0 ret
}

// BroLvl_omaheach_Nop_692EB0 (00692EB0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_omaheach_Nop_692EB0(X86Context& c) {
    return Ret(c);  // 00692EB0 ret
}

// BroLvl_omaheach_Nop_692EC0 (00692EC0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_omaheach_Nop_692EC0(X86Context& c) {
    return Ret(c);  // 00692EC0 ret
}

// BroLvl_omaheach_Nop_692ED0 (00692ED0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_omaheach_Nop_692ED0(X86Context& c) {
    return Ret(c);  // 00692ED0 ret
}

// BroLvl_omaheach_Nop_692F40 (00692F40): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_omaheach_Nop_692F40(X86Context& c) {
    return Ret(c);  // 00692F40 ret
}

// BroLvl_omaheach_LevelApi_Empty74 (00693A60): the level callback at +0x74: a tail jump to BroScr_EmptyFunc_77 (0x124AA0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_omaheach_LevelApi_Empty74(X86Context& c) {
    return Jump(c, 0x00124AA0);  // 00693A60 jmp 0x00124AA0
}

// BroLvl_omaheach_LevelApi_Empty74_693BD0 (00693BD0): the level callback at +0x74: a tail jump to 0x124BC0 (0x124BC0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_omaheach_LevelApi_Empty74_693BD0(X86Context& c) {
    return Jump(c, 0x00124BC0);  // 00693BD0 jmp 0x00124BC0
}

// BroLvl_omaheach_LevelApi_BothTrue (00693BE0): the level callback at +0x5C: BroScr_ReturnTrue_2 (0x124BD0) called twice, al 1 when the second answers true (its low byte not 0), else 0 (the same code as BroLvl_prologue_LevelApi_BothTrue, 0x0041B890, of PROLOGUE)
void BroLvl_omaheach_LevelApi_BothTrue(X86Context& c) {
    CallAt(c, 0x00124BD0, 0x00693BE5);  // 00693BE0 call 0x00124BD0
    CallAt(c, 0x00124BD0, 0x00693BEA);  // 00693BE5 call 0x00124BD0
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 00693BEC setnz al
    return Ret(c);  // 00693BEF ret
}

// BroLvl_omaheach_LevelApi_AnimHandle (00693E30): the level callback at +0x58: (a, hi, b, lo) the function at 0x693A70 with (a, b, 0, hi << 16 + lo); returns what that returns (the same code as BroLvl_prologue_LevelApi_AnimHandle, 0x0041B9B0, of PROLOGUE)
void BroLvl_omaheach_LevelApi_AnimHandle(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00693E30 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x10u);  // 00693E34 mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 00693E38 mov ecx, [esp+0x0C]
    c.eax = c.eax << 16u;  // 00693E3C shl eax, 0x10
    c.eax = c.eax + c.edx;  // 00693E3F add eax, edx
    c.edx = R32(c.esp + 0x4u);  // 00693E41 mov edx, [esp+0x04]
    Push(c, c.eax);  // 00693E45 push eax
    Push(c, 0x0u);  // 00693E46 push 0x00
    Push(c, c.ecx);  // 00693E48 push ecx
    Push(c, c.edx);  // 00693E49 push edx
    CallAt(c, 0x00693A70, 0x00693E4F);  // 00693E4A call 0x00693A70
    c.esp = c.esp + 0x10u;  // 00693E4F add esp, 0x10
    return Ret(c);  // 00693E52 ret
}

// BroLvl_omaheach_Nop_693E60 (00693E60): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_omaheach_Nop_693E60(X86Context& c) {
    return Ret(c);  // 00693E60 ret
}

// BroLvl_omaheach_Nop_693E70 (00693E70): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_omaheach_Nop_693E70(X86Context& c) {
    return Ret(c);  // 00693E70 ret
}

// BroLvl_omaheach_Nop_693ED0 (00693ED0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_omaheach_Nop_693ED0(X86Context& c) {
    return Ret(c);  // 00693ED0 ret
}

// ScrField_8D3BA799_OMAHEACH (00699A70): (ent) key 0x8D3BA799 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_8D3BA799_OMAHEACH(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00699A70 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00699A74 push esi
    Push(c, c.eax);  // 00699A75 push eax
    CallAt(c, 0x0011DB20, 0x00699A7B);  // 00699A76 call 0x0011DB20
    c.esi = c.eax;  // 00699A7B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00699A7D add esp, 0x04
    if (c.esi == 0) {  // 00699A82 jnz 0x00699A89
        c.esi = 0x922E94u;  // 00699A84 mov esi, 0x922E94
    }
    Push(c, 0x8D3BA799u);  // 00699A89 push 0x8D3BA799
    c.ecx = c.esi;  // 00699A8E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00699A95);  // 00699A90 call 0x0011DB70
    if (c.eax == 0) {  // 00699A97 jnz 0x00699AAB
        c.eax = R32(0x922EC0u);  // 00699A99 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00699A9E push eax
        Push(c, 0x8D3BA799u);  // 00699A9F push 0x8D3BA799
        c.ecx = c.esi;  // 00699AA4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00699AAB);  // 00699AA6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00699AAB pop esi
    return Ret(c);  // 00699AAC ret
}

// ScrField_6E84457D_OMAHEACH (00699AB0): (ent) key 0x6E84457D of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_6E84457D_OMAHEACH(X86Context& c) {
    Push(c, c.ecx);  // 00699AB0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00699AB1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00699AB5 push esi
    Push(c, c.eax);  // 00699AB6 push eax
    CallAt(c, 0x0011DB20, 0x00699ABC);  // 00699AB7 call 0x0011DB20
    c.esi = c.eax;  // 00699ABC mov esi, eax
    c.esp = c.esp + 0x4u;  // 00699ABE add esp, 0x04
    if (c.esi == 0) {  // 00699AC3 jnz 0x00699ACA
        c.esi = 0x922E94u;  // 00699AC5 mov esi, 0x922E94
    }
    Push(c, 0x6E84457Du);  // 00699ACA push 0x6E84457D
    c.ecx = c.esi;  // 00699ACF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00699AD6);  // 00699AD1 call 0x0011DB70
    if (c.eax == 0) {  // 00699AD8 jnz 0x00699AEF
        c.ecx = c.esp + 0x4u;  // 00699ADA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00699ADE push ecx
        Push(c, 0x6E84457Du);  // 00699ADF push 0x6E84457D
        c.ecx = c.esi;  // 00699AE4 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 00699AE6 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x00699AEF);  // 00699AEA call 0x00458E10
    }
    c.esi = Pop(c);  // 00699AEF pop esi
    c.ecx = Pop(c);  // 00699AF0 pop ecx
    return Ret(c);  // 00699AF1 ret
}

// ScrField_6E84457D_IsDefined_OMAHEACH (00699B00): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x6E84457D naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_stuka_wing_IsDefined_PROLOGUE, 0x00422C90, of PROLOGUE)
void ScrField_6E84457D_IsDefined_OMAHEACH(X86Context& c) {
    Push(c, c.edi);  // 00699B00 push edi
    c.edi = R32(c.esp + 0x8u);  // 00699B01 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00699B05 push edi
    CallAt(c, R32(0x922214u), 0x00699B0C);  // 00699B06 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00699B0C add esp, 0x04
    if (c.eax != 0) {  // 00699B11 jz 0x00699B20
        Push(c, c.edi);  // 00699B13 push edi
        CallAt(c, 0x0011DB20, 0x00699B19);  // 00699B14 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00699B19 add esp, 0x04
        if (c.eax != 0) goto loc_00699B27;  // 00699B1E jnz 0x00699B27
    }
    W8(c.esi, uint8_t(0x0u));  // 00699B20 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00699B23 mov eax, esi
    c.edi = Pop(c);  // 00699B25 pop edi
    return Ret(c);  // 00699B26 ret
loc_00699B27:
    Push(c, 0x6E84457Du);  // 00699B27 push 0x6E84457D
    c.ecx = c.eax;  // 00699B2C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00699B33);  // 00699B2E call 0x0011DB70
    if (c.eax != 0) {  // 00699B35 jz 0x00699B3B
        c.eax = R32(c.eax);  // 00699B37 mov eax, [eax]
        goto loc_00699B3D;  // 00699B39 jmp 0x00699B3D
    }
    c.eax = 0u;  // 00699B3B xor eax, eax
loc_00699B3D:
    Push(c, c.eax);  // 00699B3D push eax
    CallAt(c, R32(0x922214u), 0x00699B44);  // 00699B3E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00699B44 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 00699B49 setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00699B4C mov byte ptr [esi], al
    c.eax = c.esi;  // 00699B4E mov eax, esi
    c.edi = Pop(c);  // 00699B50 pop edi
    return Ret(c);  // 00699B51 ret
}

// ScrField_011452C7_OMAHEACH (00699B60): (ent) key 0x011452C7 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_011452C7_OMAHEACH(X86Context& c) {
    Push(c, c.ecx);  // 00699B60 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00699B61 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00699B65 push esi
    Push(c, c.eax);  // 00699B66 push eax
    CallAt(c, 0x0011DB20, 0x00699B6C);  // 00699B67 call 0x0011DB20
    c.esi = c.eax;  // 00699B6C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00699B6E add esp, 0x04
    if (c.esi == 0) {  // 00699B73 jnz 0x00699B7A
        c.esi = 0x922E94u;  // 00699B75 mov esi, 0x922E94
    }
    Push(c, 0x11452C7u);  // 00699B7A push 0x11452C7
    c.ecx = c.esi;  // 00699B7F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00699B86);  // 00699B81 call 0x0011DB70
    if (c.eax == 0) {  // 00699B88 jnz 0x00699BA5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00699B8A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00699B90 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00699B94 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00699B98 push edx
        Push(c, 0x11452C7u);  // 00699B99 push 0x11452C7
        c.ecx = c.esi;  // 00699B9E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00699BA5);  // 00699BA0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00699BA5 pop esi
    c.ecx = Pop(c);  // 00699BA6 pop ecx
    return Ret(c);  // 00699BA7 ret
}

// ScrField_C4EE6EA9_OMAHEACH (00699BB0): (ent) key 0xC4EE6EA9 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_C4EE6EA9_OMAHEACH(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00699BB0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00699BB4 push esi
    Push(c, c.eax);  // 00699BB5 push eax
    CallAt(c, 0x0011DB20, 0x00699BBB);  // 00699BB6 call 0x0011DB20
    c.esi = c.eax;  // 00699BBB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00699BBD add esp, 0x04
    if (c.esi == 0) {  // 00699BC2 jnz 0x00699BC9
        c.esi = 0x922E94u;  // 00699BC4 mov esi, 0x922E94
    }
    Push(c, 0xC4EE6EA9u);  // 00699BC9 push 0xC4EE6EA9
    c.ecx = c.esi;  // 00699BCE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00699BD5);  // 00699BD0 call 0x0011DB70
    if (c.eax == 0) {  // 00699BD7 jnz 0x00699BEB
        c.eax = R32(0x922EC0u);  // 00699BD9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00699BDE push eax
        Push(c, 0xC4EE6EA9u);  // 00699BDF push 0xC4EE6EA9
        c.ecx = c.esi;  // 00699BE4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00699BEB);  // 00699BE6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00699BEB pop esi
    return Ret(c);  // 00699BEC ret
}

// BroLvl_omaheach_InitEntKey434381BD (00699C40): (ent) key 0x434381BD of the entity's script object (the empty table 0x922E94 when it has none) set to -1 (ScriptKeyTable_Set) when ScriptKeyTable_Find does not have it (the same code as BroLvl_prologue_InitEntKey714CEA67, 0x00422B60, of PROLOGUE)
void BroLvl_omaheach_InitEntKey434381BD(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00699C40 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00699C44 push esi
    Push(c, c.eax);  // 00699C45 push eax
    CallAt(c, 0x0011DB20, 0x00699C4B);  // 00699C46 call 0x0011DB20
    c.esi = c.eax;  // 00699C4B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00699C4D add esp, 0x04
    if (c.esi == 0) {  // 00699C52 jnz 0x00699C59
        c.esi = 0x922E94u;  // 00699C54 mov esi, 0x922E94
    }
    Push(c, 0x434381BDu);  // 00699C59 push 0x434381BD
    c.ecx = c.esi;  // 00699C5E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00699C65);  // 00699C60 call 0x0011DB70
    if (c.eax == 0) {  // 00699C67 jnz 0x00699C77
        Push(c, 0xFFFFFFFFu);  // 00699C69 push 0xFFFFFFFF
        Push(c, 0x434381BDu);  // 00699C6B push 0x434381BD
        c.ecx = c.esi;  // 00699C70 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00699C77);  // 00699C72 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00699C77 pop esi
    return Ret(c);  // 00699C78 ret
}

// ScrField_CCB4D8AB_OMAHEACH (00699C80): (ent) key 0xCCB4D8AB of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_CCB4D8AB_OMAHEACH(X86Context& c) {
    Push(c, c.ecx);  // 00699C80 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00699C81 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00699C85 push esi
    Push(c, c.eax);  // 00699C86 push eax
    CallAt(c, 0x0011DB20, 0x00699C8C);  // 00699C87 call 0x0011DB20
    c.esi = c.eax;  // 00699C8C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00699C8E add esp, 0x04
    if (c.esi == 0) {  // 00699C93 jnz 0x00699C9A
        c.esi = 0x922E94u;  // 00699C95 mov esi, 0x922E94
    }
    Push(c, 0xCCB4D8ABu);  // 00699C9A push 0xCCB4D8AB
    c.ecx = c.esi;  // 00699C9F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00699CA6);  // 00699CA1 call 0x0011DB70
    if (c.eax == 0) {  // 00699CA8 jnz 0x00699CC5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00699CAA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00699CB0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00699CB4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00699CB8 push edx
        Push(c, 0xCCB4D8ABu);  // 00699CB9 push 0xCCB4D8AB
        c.ecx = c.esi;  // 00699CBE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00699CC5);  // 00699CC0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00699CC5 pop esi
    c.ecx = Pop(c);  // 00699CC6 pop ecx
    return Ret(c);  // 00699CC7 ret
}

// BroLvl_omaheach_EntFlagCCB4D8AB (00699CD0): (esi out, ent) *out = whether the entity is valid (the script interface's 0x922214), has a key table (0x11DB20) and the table's entry CCB4D8AB (ScriptKeyTable_Find, else the byte at 0x922ED0) is not 0; out returned (the same code as BroLvl_oran_EntFlag6E4EE086, 0x004705B0, of ORAN)
void BroLvl_omaheach_EntFlagCCB4D8AB(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 00699CD0 push edi
    c.edi = R32(c.esp + 0x8u);  // 00699CD1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00699CD5 push edi
    CallAt(c, R32(0x922214u), 0x00699CDC);  // 00699CD6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00699CDC add esp, 0x04
    if (c.eax != 0) {  // 00699CE1 jz 0x00699CF0
        Push(c, c.edi);  // 00699CE3 push edi
        CallAt(c, 0x0011DB20, 0x00699CE9);  // 00699CE4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00699CE9 add esp, 0x04
        if (c.eax != 0) goto loc_00699CF7;  // 00699CEE jnz 0x00699CF7
    }
    W8(c.esi, uint8_t(0x0u));  // 00699CF0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00699CF3 mov eax, esi
    c.edi = Pop(c);  // 00699CF5 pop edi
    return Ret(c);  // 00699CF6 ret
loc_00699CF7:
    Push(c, 0xCCB4D8ABu);  // 00699CF7 push 0xCCB4D8AB
    c.ecx = c.eax;  // 00699CFC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00699D03);  // 00699CFE call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00699D05 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 00699D0B jz 0x00699D1A
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00699D0D mov al, byte ptr [eax]
        SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 00699D11 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00699D14 mov byte ptr [esi], al
        c.eax = c.esi;  // 00699D16 mov eax, esi
        c.edi = Pop(c);  // 00699D18 pop edi
        return Ret(c);  // 00699D19 ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 00699D1A mov al, cl
    SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 00699D1E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00699D21 mov byte ptr [esi], al
    c.eax = c.esi;  // 00699D23 mov eax, esi
    c.edi = Pop(c);  // 00699D25 pop edi
    return Ret(c);  // 00699D26 ret
}

// ScrField_CC9734DC_OMAHEACH (00699D30): (ent) key 0xCC9734DC of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_CC9734DC_OMAHEACH(X86Context& c) {
    Push(c, c.ecx);  // 00699D30 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00699D31 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00699D35 push esi
    Push(c, c.eax);  // 00699D36 push eax
    CallAt(c, 0x0011DB20, 0x00699D3C);  // 00699D37 call 0x0011DB20
    c.esi = c.eax;  // 00699D3C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00699D3E add esp, 0x04
    if (c.esi == 0) {  // 00699D43 jnz 0x00699D4A
        c.esi = 0x922E94u;  // 00699D45 mov esi, 0x922E94
    }
    Push(c, 0xCC9734DCu);  // 00699D4A push 0xCC9734DC
    c.ecx = c.esi;  // 00699D4F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00699D56);  // 00699D51 call 0x0011DB70
    if (c.eax == 0) {  // 00699D58 jnz 0x00699D6F
        c.ecx = c.esp + 0x4u;  // 00699D5A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00699D5E push ecx
        Push(c, 0xCC9734DCu);  // 00699D5F push 0xCC9734DC
        c.ecx = c.esi;  // 00699D64 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 00699D66 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x00699D6F);  // 00699D6A call 0x00458E10
    }
    c.esi = Pop(c);  // 00699D6F pop esi
    c.ecx = Pop(c);  // 00699D70 pop ecx
    return Ret(c);  // 00699D71 ret
}

// BroLvl_omaheach_InitEntKeyFD2768EA (00699D80): (ent) key 0xFD2768EA of the entity's script object (the empty table 0x922E94 when it has none) set to -1 (ScriptKeyTable_Set) when ScriptKeyTable_Find does not have it (the same code as BroLvl_prologue_InitEntKey714CEA67, 0x00422B60, of PROLOGUE)
void BroLvl_omaheach_InitEntKeyFD2768EA(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00699D80 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00699D84 push esi
    Push(c, c.eax);  // 00699D85 push eax
    CallAt(c, 0x0011DB20, 0x00699D8B);  // 00699D86 call 0x0011DB20
    c.esi = c.eax;  // 00699D8B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00699D8D add esp, 0x04
    if (c.esi == 0) {  // 00699D92 jnz 0x00699D99
        c.esi = 0x922E94u;  // 00699D94 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00699D99 push 0xFD2768EA
    c.ecx = c.esi;  // 00699D9E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00699DA5);  // 00699DA0 call 0x0011DB70
    if (c.eax == 0) {  // 00699DA7 jnz 0x00699DB7
        Push(c, 0xFFFFFFFFu);  // 00699DA9 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 00699DAB push 0xFD2768EA
        c.ecx = c.esi;  // 00699DB0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00699DB7);  // 00699DB2 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00699DB7 pop esi
    return Ret(c);  // 00699DB8 ret
}

// ScrField_FD2768EA_IsSet_OMAHEACH (00699DC0): (esi result; ent) *result = 1 when ent is valid (0x922214) with a script object holding key 0xFD2768EA not -1, else 0; returns result (the same code as ScrField_h714cea67_IsSet_PROLOGUE, 0x00422BA0, of PROLOGUE)
void ScrField_FD2768EA_IsSet_OMAHEACH(X86Context& c) {
    Push(c, c.edi);  // 00699DC0 push edi
    c.edi = R32(c.esp + 0x8u);  // 00699DC1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00699DC5 push edi
    CallAt(c, R32(0x922214u), 0x00699DCC);  // 00699DC6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00699DCC add esp, 0x04
    if (c.eax != 0) {  // 00699DD1 jz 0x00699DE0
        Push(c, c.edi);  // 00699DD3 push edi
        CallAt(c, 0x0011DB20, 0x00699DD9);  // 00699DD4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00699DD9 add esp, 0x04
        if (c.eax != 0) goto loc_00699DE7;  // 00699DDE jnz 0x00699DE7
    }
    W8(c.esi, uint8_t(0x0u));  // 00699DE0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00699DE3 mov eax, esi
    c.edi = Pop(c);  // 00699DE5 pop edi
    return Ret(c);  // 00699DE6 ret
loc_00699DE7:
    Push(c, 0xFD2768EAu);  // 00699DE7 push 0xFD2768EA
    c.ecx = c.eax;  // 00699DEC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00699DF3);  // 00699DEE call 0x0011DB70
    if (c.eax != 0) {  // 00699DF5 jz 0x00699E05
        c.eax = R32(c.eax);  // 00699DF7 mov eax, [eax]
        SetLow8(c.eax, (c.eax != 0xFFFFFFFFu) ? 1u : 0u);  // 00699DFC setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00699DFF mov byte ptr [esi], al
        c.eax = c.esi;  // 00699E01 mov eax, esi
        c.edi = Pop(c);  // 00699E03 pop edi
        return Ret(c);  // 00699E04 ret
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 00699E05 or eax, 0xFFFFFFFF
    SetLow8(c.eax, (c.eax != 0xFFFFFFFFu) ? 1u : 0u);  // 00699E0B setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00699E0E mov byte ptr [esi], al
    c.eax = c.esi;  // 00699E10 mov eax, esi
    c.edi = Pop(c);  // 00699E12 pop edi
    return Ret(c);  // 00699E13 ret
}

// BroLvl_omaheach_GetEntKey1B231515 (00699E20): (ent) the value of key 0x1B231515 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_omaheach_GetEntKey1B231515(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00699E20 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00699E24 push eax
    CallAt(c, 0x0011DB20, 0x00699E2A);  // 00699E25 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00699E2A add esp, 0x04
    if (c.eax == 0) {  // 00699E2F jnz 0x00699E36
        c.eax = 0x922E94u;  // 00699E31 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 00699E36 push 0x1B231515
    c.ecx = c.eax;  // 00699E3B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00699E42);  // 00699E3D call 0x00458DA0
    return Ret(c);  // 00699E42 ret
}

// ScrField_662486E7_OMAHEACH (00699E50): (ent) key 0x662486E7 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_662486E7_OMAHEACH(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00699E50 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00699E54 push esi
    Push(c, c.eax);  // 00699E55 push eax
    CallAt(c, 0x0011DB20, 0x00699E5B);  // 00699E56 call 0x0011DB20
    c.esi = c.eax;  // 00699E5B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00699E5D add esp, 0x04
    if (c.esi == 0) {  // 00699E62 jnz 0x00699E69
        c.esi = 0x922E94u;  // 00699E64 mov esi, 0x922E94
    }
    Push(c, 0x662486E7u);  // 00699E69 push 0x662486E7
    c.ecx = c.esi;  // 00699E6E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00699E75);  // 00699E70 call 0x0011DB70
    if (c.eax == 0) {  // 00699E77 jnz 0x00699E8B
        c.eax = R32(0x922EC0u);  // 00699E79 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00699E7E push eax
        Push(c, 0x662486E7u);  // 00699E7F push 0x662486E7
        c.ecx = c.esi;  // 00699E84 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00699E8B);  // 00699E86 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00699E8B pop esi
    return Ret(c);  // 00699E8C ret
}

// ScrField_0032BC4B_OMAHEACH (00699E90): (ent) key 0x032BC4B of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_0032BC4B_OMAHEACH(X86Context& c) {
    Push(c, c.ecx);  // 00699E90 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00699E91 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00699E95 push esi
    Push(c, c.eax);  // 00699E96 push eax
    CallAt(c, 0x0011DB20, 0x00699E9C);  // 00699E97 call 0x0011DB20
    c.esi = c.eax;  // 00699E9C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00699E9E add esp, 0x04
    if (c.esi == 0) {  // 00699EA3 jnz 0x00699EAA
        c.esi = 0x922E94u;  // 00699EA5 mov esi, 0x922E94
    }
    Push(c, 0x32BC4Bu);  // 00699EAA push 0x32BC4B
    c.ecx = c.esi;  // 00699EAF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00699EB6);  // 00699EB1 call 0x0011DB70
    if (c.eax == 0) {  // 00699EB8 jnz 0x00699ECF
        c.ecx = c.esp + 0x4u;  // 00699EBA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00699EBE push ecx
        Push(c, 0x32BC4Bu);  // 00699EBF push 0x32BC4B
        c.ecx = c.esi;  // 00699EC4 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 00699EC6 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x00699ECF);  // 00699ECA call 0x00458E10
    }
    c.esi = Pop(c);  // 00699ECF pop esi
    c.ecx = Pop(c);  // 00699ED0 pop ecx
    return Ret(c);  // 00699ED1 ret
}

// BroLvl_omaheach_GetEntKeyADC025B7 (006B4A50): (ent) the value of key 0xADC025B7 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_omaheach_GetEntKeyADC025B7(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006B4A50 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006B4A54 push eax
    CallAt(c, 0x0011DB20, 0x006B4A5A);  // 006B4A55 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006B4A5A add esp, 0x04
    if (c.eax == 0) {  // 006B4A5F jnz 0x006B4A66
        c.eax = 0x922E94u;  // 006B4A61 mov eax, 0x922E94
    }
    Push(c, 0xADC025B7u);  // 006B4A66 push 0xADC025B7
    c.ecx = c.eax;  // 006B4A6B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006B4A72);  // 006B4A6D call 0x0045CD50
    return Ret(c);  // 006B4A72 ret
}

// BroLvl_omaheach_GetEntKey828396C6 (006B4A80): (ent) the value of key 0x828396C6 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_omaheach_GetEntKey828396C6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006B4A80 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006B4A84 push eax
    CallAt(c, 0x0011DB20, 0x006B4A8A);  // 006B4A85 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006B4A8A add esp, 0x04
    if (c.eax == 0) {  // 006B4A8F jnz 0x006B4A96
        c.eax = 0x922E94u;  // 006B4A91 mov eax, 0x922E94
    }
    Push(c, 0x828396C6u);  // 006B4A96 push 0x828396C6
    c.ecx = c.eax;  // 006B4A9B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006B4AA2);  // 006B4A9D call 0x0045CD50
    return Ret(c);  // 006B4AA2 ret
}

// BroLvl_omaheach_GetEntKey0001CD93 (006B4AB0): (ent) the value of key 0x0001CD93 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x602A40 (0x602A40) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_omaheach_GetEntKey0001CD93(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006B4AB0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006B4AB4 push eax
    CallAt(c, 0x0011DB20, 0x006B4ABA);  // 006B4AB5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006B4ABA add esp, 0x04
    if (c.eax == 0) {  // 006B4ABF jnz 0x006B4AC6
        c.eax = 0x922E94u;  // 006B4AC1 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B4AC6 push 0x1CD93
    c.ecx = c.eax;  // 006B4ACB mov ecx, eax
    CallAt(c, 0x00602A40, 0x006B4AD2);  // 006B4ACD call 0x00602A40
    return Ret(c);  // 006B4AD2 ret
}

// BroLvl_omaheach_GetEntKey6C6AD902 (006B4AE0): (ent) the value of key 0x6C6AD902 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_omaheach_GetEntKey6C6AD902(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006B4AE0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006B4AE4 push eax
    CallAt(c, 0x0011DB20, 0x006B4AEA);  // 006B4AE5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006B4AEA add esp, 0x04
    if (c.eax == 0) {  // 006B4AEF jnz 0x006B4AF6
        c.eax = 0x922E94u;  // 006B4AF1 mov eax, 0x922E94
    }
    Push(c, 0x6C6AD902u);  // 006B4AF6 push 0x6C6AD902
    c.ecx = c.eax;  // 006B4AFB mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006B4B02);  // 006B4AFD call 0x0045CD50
    return Ret(c);  // 006B4B02 ret
}

// ScrField_6C6AD902_IsDefined_OMAHEACH (006B4B10): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x6C6AD902 naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_targets_IsDefined_PROLOGUE, 0x00432D30, of PROLOGUE)
void ScrField_6C6AD902_IsDefined_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 006B4B10 sub esp, 0x0C
    Push(c, c.edi);  // 006B4B13 push edi
    c.edi = R32(c.esp + 0x14u);  // 006B4B14 mov edi, [esp+0x14]
    Push(c, c.edi);  // 006B4B18 push edi
    CallAt(c, R32(0x922214u), 0x006B4B1F);  // 006B4B19 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006B4B1F add esp, 0x04
    if (c.eax != 0) {  // 006B4B24 jz 0x006B4B33
        Push(c, c.edi);  // 006B4B26 push edi
        CallAt(c, 0x0011DB20, 0x006B4B2C);  // 006B4B27 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006B4B2C add esp, 0x04
        if (c.eax != 0) goto loc_006B4B3D;  // 006B4B31 jnz 0x006B4B3D
    }
    W8(c.esi, uint8_t(0x0u));  // 006B4B33 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006B4B36 mov eax, esi
    c.edi = Pop(c);  // 006B4B38 pop edi
    c.esp = c.esp + 0xCu;  // 006B4B39 add esp, 0x0C
    return Ret(c);  // 006B4B3C ret
loc_006B4B3D:
    Push(c, 0x6C6AD902u);  // 006B4B3D push 0x6C6AD902
    c.ecx = c.esp + 0x8u;  // 006B4B42 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006B4B46 push ecx
    c.ecx = c.eax;  // 006B4B47 mov ecx, eax
    CallAt(c, 0x0045CD00, 0x006B4B4E);  // 006B4B49 call 0x0045CD00
    c.edi = R32(c.eax + 0x4u);  // 006B4B4E mov edi, [eax+0x04]
    SetLow8(c.eax, (c.edi != 0) ? 1u : 0u);  // 006B4B53 setnz al
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 006B4B58 mov eax, [esp+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 006B4B5C setnz dl
    ua = c.eax;
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 006B4B61 mov byte ptr [esi], dl
    if (ua != 0) {  // 006B4B63 jz 0x006B4B6E
        Push(c, c.eax);  // 006B4B65 push eax
        CallAt(c, 0x002F5E10, 0x006B4B6B);  // 006B4B66 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B4B6B add esp, 0x04
    }
    c.eax = c.esi;  // 006B4B6E mov eax, esi
    c.edi = Pop(c);  // 006B4B70 pop edi
    c.esp = c.esp + 0xCu;  // 006B4B71 add esp, 0x0C
    return Ret(c);  // 006B4B74 ret
}

// BroLvl_omaheach_GetEntKey5E241A2A (006B4B80): (ent) the value of key 0x5E241A2A in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_omaheach_GetEntKey5E241A2A(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006B4B80 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006B4B84 push eax
    CallAt(c, 0x0011DB20, 0x006B4B8A);  // 006B4B85 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006B4B8A add esp, 0x04
    if (c.eax == 0) {  // 006B4B8F jnz 0x006B4B96
        c.eax = 0x922E94u;  // 006B4B91 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 006B4B96 push 0x5E241A2A
    c.ecx = c.eax;  // 006B4B9B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006B4BA2);  // 006B4B9D call 0x0045CD50
    return Ret(c);  // 006B4BA2 ret
}

// ScrField_5E241A2A_IsDefined_OMAHEACH (006B4BB0): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x5E241A2A naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_targets_IsDefined_PROLOGUE, 0x00432D30, of PROLOGUE)
void ScrField_5E241A2A_IsDefined_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 006B4BB0 sub esp, 0x0C
    Push(c, c.edi);  // 006B4BB3 push edi
    c.edi = R32(c.esp + 0x14u);  // 006B4BB4 mov edi, [esp+0x14]
    Push(c, c.edi);  // 006B4BB8 push edi
    CallAt(c, R32(0x922214u), 0x006B4BBF);  // 006B4BB9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006B4BBF add esp, 0x04
    if (c.eax != 0) {  // 006B4BC4 jz 0x006B4BD3
        Push(c, c.edi);  // 006B4BC6 push edi
        CallAt(c, 0x0011DB20, 0x006B4BCC);  // 006B4BC7 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006B4BCC add esp, 0x04
        if (c.eax != 0) goto loc_006B4BDD;  // 006B4BD1 jnz 0x006B4BDD
    }
    W8(c.esi, uint8_t(0x0u));  // 006B4BD3 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006B4BD6 mov eax, esi
    c.edi = Pop(c);  // 006B4BD8 pop edi
    c.esp = c.esp + 0xCu;  // 006B4BD9 add esp, 0x0C
    return Ret(c);  // 006B4BDC ret
loc_006B4BDD:
    Push(c, 0x5E241A2Au);  // 006B4BDD push 0x5E241A2A
    c.ecx = c.esp + 0x8u;  // 006B4BE2 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006B4BE6 push ecx
    c.ecx = c.eax;  // 006B4BE7 mov ecx, eax
    CallAt(c, 0x0045CD00, 0x006B4BEE);  // 006B4BE9 call 0x0045CD00
    c.edi = R32(c.eax + 0x4u);  // 006B4BEE mov edi, [eax+0x04]
    SetLow8(c.eax, (c.edi != 0) ? 1u : 0u);  // 006B4BF3 setnz al
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 006B4BF8 mov eax, [esp+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 006B4BFC setnz dl
    ua = c.eax;
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 006B4C01 mov byte ptr [esi], dl
    if (ua != 0) {  // 006B4C03 jz 0x006B4C0E
        Push(c, c.eax);  // 006B4C05 push eax
        CallAt(c, 0x002F5E10, 0x006B4C0B);  // 006B4C06 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B4C0B add esp, 0x04
    }
    c.eax = c.esi;  // 006B4C0E mov eax, esi
    c.edi = Pop(c);  // 006B4C10 pop edi
    c.esp = c.esp + 0xCu;  // 006B4C11 add esp, 0x0C
    return Ret(c);  // 006B4C14 ret
}

// BroLvl_omaheach_GetEntKeyCD188953 (006B4C20): (ent) the value of key 0xCD188953 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_omaheach_GetEntKeyCD188953(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006B4C20 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006B4C24 push eax
    CallAt(c, 0x0011DB20, 0x006B4C2A);  // 006B4C25 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006B4C2A add esp, 0x04
    if (c.eax == 0) {  // 006B4C2F jnz 0x006B4C36
        c.eax = 0x922E94u;  // 006B4C31 mov eax, 0x922E94
    }
    Push(c, 0xCD188953u);  // 006B4C36 push 0xCD188953
    c.ecx = c.eax;  // 006B4C3B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006B4C42);  // 006B4C3D call 0x0045CD50
    return Ret(c);  // 006B4C42 ret
}

// ScrField_CD188953_IsDefined_OMAHEACH (006B4C50): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0xCD188953 naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_targets_IsDefined_PROLOGUE, 0x00432D30, of PROLOGUE)
void ScrField_CD188953_IsDefined_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 006B4C50 sub esp, 0x0C
    Push(c, c.edi);  // 006B4C53 push edi
    c.edi = R32(c.esp + 0x14u);  // 006B4C54 mov edi, [esp+0x14]
    Push(c, c.edi);  // 006B4C58 push edi
    CallAt(c, R32(0x922214u), 0x006B4C5F);  // 006B4C59 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006B4C5F add esp, 0x04
    if (c.eax != 0) {  // 006B4C64 jz 0x006B4C73
        Push(c, c.edi);  // 006B4C66 push edi
        CallAt(c, 0x0011DB20, 0x006B4C6C);  // 006B4C67 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006B4C6C add esp, 0x04
        if (c.eax != 0) goto loc_006B4C7D;  // 006B4C71 jnz 0x006B4C7D
    }
    W8(c.esi, uint8_t(0x0u));  // 006B4C73 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006B4C76 mov eax, esi
    c.edi = Pop(c);  // 006B4C78 pop edi
    c.esp = c.esp + 0xCu;  // 006B4C79 add esp, 0x0C
    return Ret(c);  // 006B4C7C ret
loc_006B4C7D:
    Push(c, 0xCD188953u);  // 006B4C7D push 0xCD188953
    c.ecx = c.esp + 0x8u;  // 006B4C82 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006B4C86 push ecx
    c.ecx = c.eax;  // 006B4C87 mov ecx, eax
    CallAt(c, 0x0045CD00, 0x006B4C8E);  // 006B4C89 call 0x0045CD00
    c.edi = R32(c.eax + 0x4u);  // 006B4C8E mov edi, [eax+0x04]
    SetLow8(c.eax, (c.edi != 0) ? 1u : 0u);  // 006B4C93 setnz al
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 006B4C98 mov eax, [esp+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 006B4C9C setnz dl
    ua = c.eax;
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 006B4CA1 mov byte ptr [esi], dl
    if (ua != 0) {  // 006B4CA3 jz 0x006B4CAE
        Push(c, c.eax);  // 006B4CA5 push eax
        CallAt(c, 0x002F5E10, 0x006B4CAB);  // 006B4CA6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B4CAB add esp, 0x04
    }
    c.eax = c.esi;  // 006B4CAE mov eax, esi
    c.edi = Pop(c);  // 006B4CB0 pop edi
    c.esp = c.esp + 0xCu;  // 006B4CB1 add esp, 0x0C
    return Ret(c);  // 006B4CB4 ret
}

// BroLvl_omaheach_GetEntKeyCBA2ABE2 (006C02A0): (ent) the value of key 0xCBA2ABE2 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x4E9B30 (0x4E9B30) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_omaheach_GetEntKeyCBA2ABE2(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006C02A0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006C02A4 push eax
    CallAt(c, 0x0011DB20, 0x006C02AA);  // 006C02A5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C02AA add esp, 0x04
    if (c.eax == 0) {  // 006C02AF jnz 0x006C02B6
        c.eax = 0x922E94u;  // 006C02B1 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 006C02B6 push 0xCBA2ABE2
    c.ecx = c.eax;  // 006C02BB mov ecx, eax
    CallAt(c, 0x004E9B30, 0x006C02C2);  // 006C02BD call 0x004E9B30
    return Ret(c);  // 006C02C2 ret
}

// BroLvl_omaheach_SetLevelTexts (006C5E10): three texts (0x818E30, 0x818E14, 0x818DF8) set (ScriptString_SetText) in the level object's two-key string table (+0x124, HashMap_Index_PROLOGUE_464110 then StringMap_Index_PROLOGUE_461120) under 0xCCF134C0 with 0xFFAA05BA, 0xA207319F and 0x4E33C86B (the same code as BroLvl_prologue_SetLevelTexts, 0x0044ED20, of PROLOGUE)
void BroLvl_omaheach_SetLevelTexts(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 006C5E10 sub esp, 0x08
    Push(c, 0x818E30u);  // 006C5E13 push 0x818E30
    c.eax = c.esp + 0x4u;  // 006C5E18 lea eax, [esp+0x04]
    Push(c, c.eax);  // 006C5E1C push eax
    c.ecx = c.esp + 0xCu;  // 006C5E1D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006C5E21 push ecx
    c.ecx = R32(0x921F94u);  // 006C5E22 mov ecx, [0x00921F94]
    c.ecx = c.ecx + 0x124u;  // 006C5E28 add ecx, 0x124
    W32(c.esp + 0xCu, 0xFFAA05BAu);  // 006C5E2E mov dword ptr [esp+0x0C], 0xFFAA05BA
    W32(c.esp + 0x10u, 0xCCF134C0u);  // 006C5E36 mov dword ptr [esp+0x10], 0xCCF134C0
    CallAt(c, 0x00464110, 0x006C5E43);  // 006C5E3E call 0x00464110
    c.ecx = c.eax;  // 006C5E43 mov ecx, eax
    CallAt(c, 0x00461120, 0x006C5E4A);  // 006C5E45 call 0x00461120
    c.ecx = c.eax;  // 006C5E4A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C5E51);  // 006C5E4C call 0x0011DD20
    c.ecx = R32(0x921F94u);  // 006C5E51 mov ecx, [0x00921F94]
    Push(c, 0x818E14u);  // 006C5E57 push 0x818E14
    c.edx = c.esp + 0x8u;  // 006C5E5C lea edx, [esp+0x08]
    Push(c, c.edx);  // 006C5E60 push edx
    c.eax = c.esp + 0x8u;  // 006C5E61 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006C5E65 push eax
    c.ecx = c.ecx + 0x124u;  // 006C5E66 add ecx, 0x124
    W32(c.esp + 0x10u, 0xA207319Fu);  // 006C5E6C mov dword ptr [esp+0x10], 0xA207319F
    W32(c.esp + 0xCu, 0xCCF134C0u);  // 006C5E74 mov dword ptr [esp+0x0C], 0xCCF134C0
    CallAt(c, 0x00464110, 0x006C5E81);  // 006C5E7C call 0x00464110
    c.ecx = c.eax;  // 006C5E81 mov ecx, eax
    CallAt(c, 0x00461120, 0x006C5E88);  // 006C5E83 call 0x00461120
    c.ecx = c.eax;  // 006C5E88 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C5E8F);  // 006C5E8A call 0x0011DD20
    Push(c, 0x818DF8u);  // 006C5E8F push 0x818DF8
    c.ecx = c.esp + 0x8u;  // 006C5E94 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006C5E98 push ecx
    c.ecx = R32(0x921F94u);  // 006C5E99 mov ecx, [0x00921F94]
    c.edx = c.esp + 0x8u;  // 006C5E9F lea edx, [esp+0x08]
    Push(c, c.edx);  // 006C5EA3 push edx
    c.ecx = c.ecx + 0x124u;  // 006C5EA4 add ecx, 0x124
    W32(c.esp + 0x10u, 0x4E33C86Bu);  // 006C5EAA mov dword ptr [esp+0x10], 0x4E33C86B
    W32(c.esp + 0xCu, 0xCCF134C0u);  // 006C5EB2 mov dword ptr [esp+0x0C], 0xCCF134C0
    CallAt(c, 0x00464110, 0x006C5EBF);  // 006C5EBA call 0x00464110
    c.ecx = c.eax;  // 006C5EBF mov ecx, eax
    CallAt(c, 0x00461120, 0x006C5EC6);  // 006C5EC1 call 0x00461120
    c.ecx = c.eax;  // 006C5EC6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C5ECD);  // 006C5EC8 call 0x0011DD20
    c.esp = c.esp + 0x8u;  // 006C5ECD add esp, 0x08
    return Ret(c);  // 006C5ED0 ret
}

// BroLvl_omaheach_SetVarAccessors (006CBAE0): (table) the level variable accessors put in the table's slots +0x14 to +0x50 (0x6D20A0 to 0x6D25F0) (the same code as BroLvl_prologue_SetVarAccessors, 0x004533D0, of PROLOGUE)
void BroLvl_omaheach_SetVarAccessors(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006CBAE0 mov eax, [esp+0x04]
    W32(c.eax + 0x14u, 0x6D20A0u);  // 006CBAE4 mov dword ptr [eax+0x14], 0x6D20A0
    W32(c.eax + 0x18u, 0x6D2160u);  // 006CBAEB mov dword ptr [eax+0x18], 0x6D2160
    W32(c.eax + 0x1Cu, 0x6D2200u);  // 006CBAF2 mov dword ptr [eax+0x1C], 0x6D2200
    W32(c.eax + 0x20u, 0x6D2240u);  // 006CBAF9 mov dword ptr [eax+0x20], 0x6D2240
    W32(c.eax + 0x24u, 0x6D2270u);  // 006CBB00 mov dword ptr [eax+0x24], 0x6D2270
    W32(c.eax + 0x28u, 0x6D22C0u);  // 006CBB07 mov dword ptr [eax+0x28], 0x6D22C0
    W32(c.eax + 0x2Cu, 0x6D22F0u);  // 006CBB0E mov dword ptr [eax+0x2C], 0x6D22F0
    W32(c.eax + 0x30u, 0x6D2330u);  // 006CBB15 mov dword ptr [eax+0x30], 0x6D2330
    W32(c.eax + 0x34u, 0x6D2360u);  // 006CBB1C mov dword ptr [eax+0x34], 0x6D2360
    W32(c.eax + 0x38u, 0x6D2420u);  // 006CBB23 mov dword ptr [eax+0x38], 0x6D2420
    W32(c.eax + 0x3Cu, 0x6D24C0u);  // 006CBB2A mov dword ptr [eax+0x3C], 0x6D24C0
    W32(c.eax + 0x40u, 0x6D2500u);  // 006CBB31 mov dword ptr [eax+0x40], 0x6D2500
    W32(c.eax + 0x44u, 0x6D2530u);  // 006CBB38 mov dword ptr [eax+0x44], 0x6D2530
    W32(c.eax + 0x48u, 0x6D2580u);  // 006CBB3F mov dword ptr [eax+0x48], 0x6D2580
    W32(c.eax + 0x4Cu, 0x6D25B0u);  // 006CBB46 mov dword ptr [eax+0x4C], 0x6D25B0
    W32(c.eax + 0x50u, 0x6D25F0u);  // 006CBB4D mov dword ptr [eax+0x50], 0x6D25F0
    return Ret(c);  // 006CBB54 ret
}

// BroLvl_omaheach_Shutdown (006CC5A0): the objects at 0x921F9C and 0x921FA0, when there are any, deleted (their deleting destructor, flag 1); the words 0x921F94, 0x921F98, 0x921F9C, 0x921FA0, 0x922EE0, 0x922EE4, 0x922EF8 and 0x922EFC cleared; the twelve static hash maps destroyed (the section's StaticHashMap_..._CreateOrDestroy_OMAHEACH functions with 1) (the same code as BroLvl_oran_Shutdown, 0x004A6E10, of ORAN)
void BroLvl_omaheach_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x921F9Cu);  // 006CC5A0 mov ecx, [0x00921F9C]
    Push(c, c.esi);  // 006CC5A6 push esi
    c.esi = 0u;  // 006CC5A7 xor esi, esi
    if (c.ecx != c.esi) {  // 006CC5AB jz 0x006CC5B3
        c.eax = R32(c.ecx);  // 006CC5AD mov eax, [ecx]
        Push(c, 0x1u);  // 006CC5AF push 0x01
        CallAt(c, R32(c.eax), 0x006CC5B3);  // 006CC5B1 call [eax]
    }
    c.ecx = R32(0x921FA0u);  // 006CC5B3 mov ecx, [0x00921FA0]
    ua = c.ecx; ub = c.esi;
    W32(0x921F9Cu, c.esi);  // 006CC5BB mov [0x00921F9C], esi
    W32(0x921F94u, c.esi);  // 006CC5C1 mov [0x00921F94], esi
    W32(0x922EF8u, c.esi);  // 006CC5C7 mov [0x00922EF8], esi
    W32(0x922EE0u, c.esi);  // 006CC5CD mov [0x00922EE0], esi
    if (ua != ub) {  // 006CC5D3 jz 0x006CC5DB
        c.edx = R32(c.ecx);  // 006CC5D5 mov edx, [ecx]
        Push(c, 0x1u);  // 006CC5D7 push 0x01
        CallAt(c, R32(c.edx), 0x006CC5DB);  // 006CC5D9 call [edx]
    }
    Push(c, 0x1u);  // 006CC5DB push 0x01
    W32(0x921FA0u, c.esi);  // 006CC5DD mov [0x00921FA0], esi
    W32(0x921F98u, c.esi);  // 006CC5E3 mov [0x00921F98], esi
    W32(0x922EFCu, c.esi);  // 006CC5E9 mov [0x00922EFC], esi
    W32(0x922EE4u, c.esi);  // 006CC5EF mov [0x00922EE4], esi
    CallAt(c, 0x006D1B20, 0x006CC5FA);  // 006CC5F5 call 0x006D1B20
    Push(c, 0x1u);  // 006CC5FA push 0x01
    CallAt(c, 0x006D2620, 0x006CC601);  // 006CC5FC call 0x006D2620
    Push(c, 0x1u);  // 006CC601 push 0x01
    CallAt(c, 0x006D26D0, 0x006CC608);  // 006CC603 call 0x006D26D0
    Push(c, 0x1u);  // 006CC608 push 0x01
    CallAt(c, 0x006D1BD0, 0x006CC60F);  // 006CC60A call 0x006D1BD0
    Push(c, 0x1u);  // 006CC60F push 0x01
    CallAt(c, 0x006D1C80, 0x006CC616);  // 006CC611 call 0x006D1C80
    Push(c, 0x1u);  // 006CC616 push 0x01
    CallAt(c, 0x006D1D30, 0x006CC61D);  // 006CC618 call 0x006D1D30
    Push(c, 0x1u);  // 006CC61D push 0x01
    CallAt(c, 0x006D1DE0, 0x006CC624);  // 006CC61F call 0x006D1DE0
    Push(c, 0x1u);  // 006CC624 push 0x01
    CallAt(c, 0x006D2780, 0x006CC62B);  // 006CC626 call 0x006D2780
    Push(c, 0x1u);  // 006CC62B push 0x01
    CallAt(c, 0x006D1E90, 0x006CC632);  // 006CC62D call 0x006D1E90
    Push(c, 0x1u);  // 006CC632 push 0x01
    CallAt(c, 0x006D2830, 0x006CC639);  // 006CC634 call 0x006D2830
    Push(c, 0x1u);  // 006CC639 push 0x01
    CallAt(c, 0x006D1F40, 0x006CC640);  // 006CC63B call 0x006D1F40
    Push(c, 0x1u);  // 006CC640 push 0x01
    CallAt(c, 0x006D1FF0, 0x006CC647);  // 006CC642 call 0x006D1FF0
    c.esp = c.esp + 0x30u;  // 006CC647 add esp, 0x30
    c.esi = Pop(c);  // 006CC64A pop esi
    return Ret(c);  // 006CC64B ret
}

// AeThreadFunctor3_ent_b_u_Invoke_OMAHEACH (006D0A40): runs a script functor (entity, bool, word): its function (+4) called with copies of its arguments (+8, the byte +0xC, +0x10) (the same code as AeThreadFunctor3_ent_b_u_Invoke_ORAN, 0x004B00D0, of ORAN)
void AeThreadFunctor3_ent_b_u_Invoke_OMAHEACH(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 006D0A40 mov eax, [ecx+0x10]
    c.edx = 0u;  // 006D0A43 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0xCu)));  // 006D0A45 mov dl, byte ptr [ecx+0x0C]
    Push(c, c.eax);  // 006D0A48 push eax
    Push(c, c.edx);  // 006D0A49 push edx
    c.edx = R32(c.ecx + 0x8u);  // 006D0A4A mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 006D0A4D push ecx
    c.eax = c.esp;  // 006D0A4E mov eax, esp
    W32(c.eax, c.edx);  // 006D0A50 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x006D0A55);  // 006D0A52 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 006D0A55 add esp, 0x0C
    return Ret(c);  // 006D0A58 ret
}

// AeThreadFunctor4_ent_u_str_u_OMAHEACH_Ctor (006D0A60): constructs a script functor (entity, word, string, word): vtable 0x815BB0, the function and arguments stored, the string copied (ScriptString_Copy) (ret 0x14) (the same code as AeThreadFunctor4_ent_u_str_u_ORAN_Ctor, 0x004AFC10, of ORAN)
void AeThreadFunctor4_ent_u_str_u_OMAHEACH_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D0A60 push 0xFFFFFFFF
    Push(c, 0x35F478u);  // 006D0A62 push 0x35F478
    c.eax = R32(c.fs_base);  // 006D0A67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D0A6D push eax
    W32(c.fs_base, c.esp);  // 006D0A6E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D0A75 push ecx
    Push(c, c.esi);  // 006D0A76 push esi
    c.esi = c.ecx;  // 006D0A77 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 006D0A79 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 006D0A7D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 006D0A81 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 006D0A85 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 006D0A88 mov eax, [esp+0x20]
    W32(c.esi, 0x815BB0u);  // 006D0A8C mov dword ptr [esi], 0x815BB0
    c.edx = R32(c.ecx);  // 006D0A92 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 006D0A94 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 006D0A97 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 006D0A99 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 006D0A9D mov [esi+0x0C], ecx
    Push(c, c.edx);  // 006D0AA0 push edx
    c.ecx = c.esi + 0x10u;  // 006D0AA1 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 006D0AA4 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x006D0AB1);  // 006D0AAC call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 006D0AB1 mov eax, [esp+0x28]
    c.ecx = R32(c.eax);  // 006D0AB5 mov ecx, [eax]
    W32(c.esi + 0x14u, c.ecx);  // 006D0AB7 mov [esi+0x14], ecx
    c.ecx = R32(c.esp + 0x8u);  // 006D0ABA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 006D0ABE mov eax, esi
    c.esi = Pop(c);  // 006D0AC0 pop esi
    W32(c.fs_base, c.ecx);  // 006D0AC1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D0AC8 add esp, 0x10
    return Ret(c, 0x14);  // 006D0ACB ret 0x14
}

// AeThreadFunctor3_ent_str_f_OMAHEACH_Ctor (006D0C80): (ecx functor; the thread's arguments; ret 0x10) a script thread functor made: vtable 0x815BC8, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor (the same code as AeThreadFunctor3_ent_str_f_PROLOGUE_Ctor, 0x00459440, of PROLOGUE)
void AeThreadFunctor3_ent_str_f_OMAHEACH_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D0C80 push 0xFFFFFFFF
    Push(c, 0x35F478u);  // 006D0C82 push 0x35F478
    c.eax = R32(c.fs_base);  // 006D0C87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D0C8D push eax
    W32(c.fs_base, c.esp);  // 006D0C8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D0C95 push ecx
    Push(c, c.esi);  // 006D0C96 push esi
    c.esi = c.ecx;  // 006D0C97 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 006D0C99 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 006D0C9D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 006D0CA1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 006D0CA5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 006D0CA8 mov eax, [esp+0x20]
    W32(c.esi, 0x815BC8u);  // 006D0CAC mov dword ptr [esi], 0x815BC8
    c.edx = R32(c.ecx);  // 006D0CB2 mov edx, [ecx]
    Push(c, c.eax);  // 006D0CB4 push eax
    c.ecx = c.esi + 0xCu;  // 006D0CB5 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 006D0CB8 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 006D0CC0 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x006D0CC8);  // 006D0CC3 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 006D0CC8 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 006D0CCC mov edx, [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 006D0CCE mov ecx, [esp+0x08]
    W32(c.esi + 0x10u, c.edx);  // 006D0CD2 mov [esi+0x10], edx
    c.eax = c.esi;  // 006D0CD5 mov eax, esi
    c.esi = Pop(c);  // 006D0CD7 pop esi
    W32(c.fs_base, c.ecx);  // 006D0CD8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D0CDF add esp, 0x10
    return Ret(c, 0x10);  // 006D0CE2 ret 0x10
}

// Scr_StartThread_ent_str_str_u_u_OMAHEACH (006D0EE0): a script functor (entity, string, string, word, word) made with memory from the script interface's 0x922928 (0x6D08D0; none when it gives none) and started through 0x92216C with the other arguments; in an SEH frame (the same code as Scr_StartThread_ent_str_str_u_u_ORAN, 0x004B0A50, of ORAN)
void Scr_StartThread_ent_str_str_u_u_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006D0EE0 push 0xFFFFFFFF
    Push(c, 0x35F3EBu);  // 006D0EE2 push 0x35F3EB
    c.eax = R32(c.fs_base);  // 006D0EE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D0EED push eax
    W32(c.fs_base, c.esp);  // 006D0EEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D0EF5 push ecx
    Push(c, 0x1Cu);  // 006D0EF6 push 0x1C
    CallAt(c, R32(0x922928u), 0x006D0EFE);  // 006D0EF8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006D0EFE add esp, 0x04
    W32(c.esp, c.eax);  // 006D0F01 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 006D0F06 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 006D0F0E jz 0x006D0F37
        c.ecx = R32(c.esp + 0x38u);  // 006D0F10 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 006D0F14 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 006D0F18 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 006D0F19 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 006D0F1D push edx
        c.edx = R32(c.esp + 0x34u);  // 006D0F1E mov edx, [esp+0x34]
        Push(c, c.ecx);  // 006D0F22 push ecx
        Push(c, c.edx);  // 006D0F23 push edx
        c.edx = R32(c.esp + 0x34u);  // 006D0F24 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 006D0F28 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 006D0F2C push ecx
        Push(c, c.edx);  // 006D0F2D push edx
        c.ecx = c.eax;  // 006D0F2E mov ecx, eax
        CallAt(c, 0x006D08D0, 0x006D0F35);  // 006D0F30 call 0x006D08D0
        goto loc_006D0F39;  // 006D0F35 jmp 0x006D0F39
    }
    c.eax = 0u;  // 006D0F37 xor eax, eax
loc_006D0F39:
    c.ecx = R32(c.esp + 0x14u);  // 006D0F39 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 006D0F3D mov edx, [esp+0x28]
    Push(c, c.ecx);  // 006D0F41 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 006D0F42 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 006D0F46 push eax
    c.eax = R32(c.esp + 0x28u);  // 006D0F47 mov eax, [esp+0x28]
    Push(c, c.edx);  // 006D0F4B push edx
    c.edx = R32(c.esp + 0x24u);  // 006D0F4C mov edx, [esp+0x24]
    Push(c, c.eax);  // 006D0F50 push eax
    Push(c, c.ecx);  // 006D0F51 push ecx
    Push(c, c.edx);  // 006D0F52 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006D0F53 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x006D0F61);  // 006D0F5B call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 006D0F61 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 006D0F65 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 006D0F6C add esp, 0x28
    return Ret(c);  // 006D0F6F ret
}

// Scr_StartThread_ent_str_f_f_OMAHEACH (006D0F70): (ent, body, arguments...) a thread functor (vtable 0x815B98, built by 0x6D0990) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006D0F70 push 0xFFFFFFFF
    Push(c, 0x35F3EBu);  // 006D0F72 push 0x35F3EB
    c.eax = R32(c.fs_base);  // 006D0F77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D0F7D push eax
    W32(c.fs_base, c.esp);  // 006D0F7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D0F85 push ecx
    Push(c, 0x18u);  // 006D0F86 push 0x18
    CallAt(c, R32(0x922928u), 0x006D0F8E);  // 006D0F88 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006D0F8E add esp, 0x04
    W32(c.esp, c.eax);  // 006D0F91 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 006D0F96 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 006D0F9E jz 0x006D0FC2
        c.ecx = R32(c.esp + 0x34u);  // 006D0FA0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 006D0FA4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 006D0FA8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 006D0FA9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 006D0FAD push edx
        Push(c, c.ecx);  // 006D0FAE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 006D0FAF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 006D0FB3 lea edx, [esp+0x34]
        Push(c, c.edx);  // 006D0FB7 push edx
        Push(c, c.ecx);  // 006D0FB8 push ecx
        c.ecx = c.eax;  // 006D0FB9 mov ecx, eax
        CallAt(c, 0x006D0990, 0x006D0FC0);  // 006D0FBB call 0x006D0990
        goto loc_006D0FC4;  // 006D0FC0 jmp 0x006D0FC4
    }
    c.eax = 0u;  // 006D0FC2 xor eax, eax
loc_006D0FC4:
    c.edx = R32(c.esp + 0x14u);  // 006D0FC4 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 006D0FC8 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 006D0FCC push edx
    c.edx = R32(c.esp + 0x20u);  // 006D0FCD mov edx, [esp+0x20]
    Push(c, c.eax);  // 006D0FD1 push eax
    c.eax = R32(c.esp + 0x30u);  // 006D0FD2 mov eax, [esp+0x30]
    Push(c, c.eax);  // 006D0FD6 push eax
    c.eax = R32(c.esp + 0x24u);  // 006D0FD7 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 006D0FDB push ecx
    Push(c, c.edx);  // 006D0FDC push edx
    Push(c, c.eax);  // 006D0FDD push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006D0FDE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x006D0FEC);  // 006D0FE6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 006D0FEC mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 006D0FF0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 006D0FF7 add esp, 0x28
    return Ret(c);  // 006D0FFA ret
}

// Scr_StartThread_ent_str_f_f_OMAHEACH_6D1070 (006D1070): (ent, body, arguments...) a thread functor (vtable 0x815BB0, built by 0x6D0A60) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_OMAHEACH_6D1070(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006D1070 push 0xFFFFFFFF
    Push(c, 0x35F3EBu);  // 006D1072 push 0x35F3EB
    c.eax = R32(c.fs_base);  // 006D1077 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D107D push eax
    W32(c.fs_base, c.esp);  // 006D107E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D1085 push ecx
    Push(c, 0x18u);  // 006D1086 push 0x18
    CallAt(c, R32(0x922928u), 0x006D108E);  // 006D1088 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006D108E add esp, 0x04
    W32(c.esp, c.eax);  // 006D1091 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 006D1096 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 006D109E jz 0x006D10C2
        c.ecx = R32(c.esp + 0x34u);  // 006D10A0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 006D10A4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 006D10A8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 006D10A9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 006D10AD push edx
        Push(c, c.ecx);  // 006D10AE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 006D10AF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 006D10B3 lea edx, [esp+0x34]
        Push(c, c.edx);  // 006D10B7 push edx
        Push(c, c.ecx);  // 006D10B8 push ecx
        c.ecx = c.eax;  // 006D10B9 mov ecx, eax
        CallAt(c, 0x006D0A60, 0x006D10C0);  // 006D10BB call 0x006D0A60
        goto loc_006D10C4;  // 006D10C0 jmp 0x006D10C4
    }
    c.eax = 0u;  // 006D10C2 xor eax, eax
loc_006D10C4:
    c.edx = R32(c.esp + 0x14u);  // 006D10C4 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 006D10C8 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 006D10CC push edx
    c.edx = R32(c.esp + 0x20u);  // 006D10CD mov edx, [esp+0x20]
    Push(c, c.eax);  // 006D10D1 push eax
    c.eax = R32(c.esp + 0x30u);  // 006D10D2 mov eax, [esp+0x30]
    Push(c, c.eax);  // 006D10D6 push eax
    c.eax = R32(c.esp + 0x24u);  // 006D10D7 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 006D10DB push ecx
    Push(c, c.edx);  // 006D10DC push edx
    Push(c, c.eax);  // 006D10DD push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006D10DE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x006D10EC);  // 006D10E6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 006D10EC mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 006D10F0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 006D10F7 add esp, 0x28
    return Ret(c);  // 006D10FA ret
}

// Scr_StartThread_ent_str_f_OMAHEACH (006D1250): (ent, body, arguments...) a thread functor (vtable 0x815BC8, built by 0x6D0C80) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_PROLOGUE, 0x0045AC20, of PROLOGUE)
void Scr_StartThread_ent_str_f_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006D1250 push 0xFFFFFFFF
    Push(c, 0x35F3EBu);  // 006D1252 push 0x35F3EB
    c.eax = R32(c.fs_base);  // 006D1257 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D125D push eax
    W32(c.fs_base, c.esp);  // 006D125E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D1265 push ecx
    Push(c, 0x14u);  // 006D1266 push 0x14
    CallAt(c, R32(0x922928u), 0x006D126E);  // 006D1268 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006D126E add esp, 0x04
    W32(c.esp, c.eax);  // 006D1271 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 006D1276 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 006D127E jz 0x006D129D
        c.ecx = R32(c.esp + 0x30u);  // 006D1280 mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 006D1284 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 006D1288 push ecx
        Push(c, c.edx);  // 006D1289 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 006D128A mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 006D128E lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 006D1292 push ecx
        Push(c, c.edx);  // 006D1293 push edx
        c.ecx = c.eax;  // 006D1294 mov ecx, eax
        CallAt(c, 0x006D0C80, 0x006D129B);  // 006D1296 call 0x006D0C80
        goto loc_006D129F;  // 006D129B jmp 0x006D129F
    }
    c.eax = 0u;  // 006D129D xor eax, eax
loc_006D129F:
    c.ecx = R32(c.esp + 0x14u);  // 006D129F mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 006D12A3 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 006D12A7 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 006D12A8 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 006D12AC push eax
    c.eax = R32(c.esp + 0x28u);  // 006D12AD mov eax, [esp+0x28]
    Push(c, c.edx);  // 006D12B1 push edx
    c.edx = R32(c.esp + 0x24u);  // 006D12B2 mov edx, [esp+0x24]
    Push(c, c.eax);  // 006D12B6 push eax
    Push(c, c.ecx);  // 006D12B7 push ecx
    Push(c, c.edx);  // 006D12B8 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006D12B9 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x006D12C7);  // 006D12C1 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 006D12C7 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 006D12CB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 006D12D2 add esp, 0x28
    return Ret(c);  // 006D12D5 ret
}

// Scr_StartThread_ent_str_str_u_u_OMAHEACH_6D12E0 (006D12E0): a script functor (entity, string, string, word, word) made with memory from the script interface's 0x922928 (0x6D0D30; none when it gives none) and started through 0x92216C with the other arguments; in an SEH frame (the same code as Scr_StartThread_ent_str_str_u_u_ORAN, 0x004B0A50, of ORAN)
void Scr_StartThread_ent_str_str_u_u_OMAHEACH_6D12E0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006D12E0 push 0xFFFFFFFF
    Push(c, 0x35F3EBu);  // 006D12E2 push 0x35F3EB
    c.eax = R32(c.fs_base);  // 006D12E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D12ED push eax
    W32(c.fs_base, c.esp);  // 006D12EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D12F5 push ecx
    Push(c, 0x1Cu);  // 006D12F6 push 0x1C
    CallAt(c, R32(0x922928u), 0x006D12FE);  // 006D12F8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006D12FE add esp, 0x04
    W32(c.esp, c.eax);  // 006D1301 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 006D1306 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 006D130E jz 0x006D1337
        c.ecx = R32(c.esp + 0x38u);  // 006D1310 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 006D1314 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 006D1318 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 006D1319 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 006D131D push edx
        c.edx = R32(c.esp + 0x34u);  // 006D131E mov edx, [esp+0x34]
        Push(c, c.ecx);  // 006D1322 push ecx
        Push(c, c.edx);  // 006D1323 push edx
        c.edx = R32(c.esp + 0x34u);  // 006D1324 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 006D1328 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 006D132C push ecx
        Push(c, c.edx);  // 006D132D push edx
        c.ecx = c.eax;  // 006D132E mov ecx, eax
        CallAt(c, 0x006D0D30, 0x006D1335);  // 006D1330 call 0x006D0D30
        goto loc_006D1339;  // 006D1335 jmp 0x006D1339
    }
    c.eax = 0u;  // 006D1337 xor eax, eax
loc_006D1339:
    c.ecx = R32(c.esp + 0x14u);  // 006D1339 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 006D133D mov edx, [esp+0x28]
    Push(c, c.ecx);  // 006D1341 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 006D1342 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 006D1346 push eax
    c.eax = R32(c.esp + 0x28u);  // 006D1347 mov eax, [esp+0x28]
    Push(c, c.edx);  // 006D134B push edx
    c.edx = R32(c.esp + 0x24u);  // 006D134C mov edx, [esp+0x24]
    Push(c, c.eax);  // 006D1350 push eax
    Push(c, c.ecx);  // 006D1351 push ecx
    Push(c, c.edx);  // 006D1352 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006D1353 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x006D1361);  // 006D135B call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 006D1361 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 006D1365 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 006D136C add esp, 0x28
    return Ret(c);  // 006D136F ret
}

// Scr_StartThread_ent_arrent_vec_i_OMAHEACH (006D1370): (ent, body, arguments...) a thread functor (vtable 0x815BE0, built by 0x6D0DF0) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_arrent_vec_i_PROLOGUE, 0x0045DE60, of PROLOGUE)
void Scr_StartThread_ent_arrent_vec_i_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006D1370 push 0xFFFFFFFF
    Push(c, 0x35F3EBu);  // 006D1372 push 0x35F3EB
    c.eax = R32(c.fs_base);  // 006D1377 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D137D push eax
    W32(c.fs_base, c.esp);  // 006D137E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D1385 push ecx
    Push(c, 0x28u);  // 006D1386 push 0x28
    CallAt(c, R32(0x922928u), 0x006D138E);  // 006D1388 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006D138E add esp, 0x04
    W32(c.esp, c.eax);  // 006D1391 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 006D1396 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 006D139E jz 0x006D13C2
        c.ecx = R32(c.esp + 0x34u);  // 006D13A0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 006D13A4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 006D13A8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 006D13A9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 006D13AD push edx
        Push(c, c.ecx);  // 006D13AE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 006D13AF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 006D13B3 lea edx, [esp+0x34]
        Push(c, c.edx);  // 006D13B7 push edx
        Push(c, c.ecx);  // 006D13B8 push ecx
        c.ecx = c.eax;  // 006D13B9 mov ecx, eax
        CallAt(c, 0x006D0DF0, 0x006D13C0);  // 006D13BB call 0x006D0DF0
        goto loc_006D13C4;  // 006D13C0 jmp 0x006D13C4
    }
    c.eax = 0u;  // 006D13C2 xor eax, eax
loc_006D13C4:
    c.edx = R32(c.esp + 0x14u);  // 006D13C4 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 006D13C8 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 006D13CC push edx
    c.edx = R32(c.esp + 0x20u);  // 006D13CD mov edx, [esp+0x20]
    Push(c, c.eax);  // 006D13D1 push eax
    c.eax = R32(c.esp + 0x30u);  // 006D13D2 mov eax, [esp+0x30]
    Push(c, c.eax);  // 006D13D6 push eax
    c.eax = R32(c.esp + 0x24u);  // 006D13D7 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 006D13DB push ecx
    Push(c, c.edx);  // 006D13DC push edx
    Push(c, c.eax);  // 006D13DD push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006D13DE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x006D13EC);  // 006D13E6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 006D13EC mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 006D13F0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 006D13F7 add esp, 0x28
    return Ret(c);  // 006D13FA ret
}

// BroLvl_omaheach_Dtor_StringC (006D1400): (ecx object) the script string at +0xC released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_StringC, 0x0045BF80, of PROLOGUE)
void BroLvl_omaheach_Dtor_StringC(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D1400 push 0xFFFFFFFF
    Push(c, 0x35F478u);  // 006D1402 push 0x35F478
    c.eax = R32(c.fs_base);  // 006D1407 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D140D push eax
    W32(c.fs_base, c.esp);  // 006D140E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D1415 push ecx
    Push(c, c.esi);  // 006D1416 push esi
    c.esi = c.ecx;  // 006D1417 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 006D1419 mov [esp+0x04], esi
    c.ecx = c.esi + 0xCu;  // 006D141D lea ecx, [esi+0x0C]
    W32(c.esp + 0x10u, 0x0u);  // 006D1420 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x006D142D);  // 006D1428 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006D142D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 006D1431 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 006D1437 pop esi
    W32(c.fs_base, c.ecx);  // 006D1438 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D143F add esp, 0x10
    return Ret(c);  // 006D1442 ret
}

// AeThreadFunctor_OMAHEACH_DeletingDtor (006D1450): (ecx functor, flags; ret 4) its destructor (0x6D1400) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_OMAHEACH_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 006D1450 push esi
    c.esi = c.ecx;  // 006D1451 mov esi, ecx
    CallAt(c, 0x006D1400, 0x006D1458);  // 006D1453 call 0x006D1400
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 006D145D jz 0x006D1469
        Push(c, c.esi);  // 006D145F push esi
        CallAt(c, R32(0x92292Cu), 0x006D1466);  // 006D1460 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 006D1466 add esp, 0x04
    }
    c.eax = c.esi;  // 006D1469 mov eax, esi
    c.esi = Pop(c);  // 006D146B pop esi
    return Ret(c, 0x4);  // 006D146C ret 0x04
}

// AeThreadFunctor_OMAHEACH_DeletingDtor_6D1470 (006D1470): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_OMAHEACH_DeletingDtor_6D1470(X86Context& c) {
    Push(c, c.esi);  // 006D1470 push esi
    c.esi = c.ecx;  // 006D1471 mov esi, ecx
    CallAt(c, 0x006D1490, 0x006D1478);  // 006D1473 call 0x006D1490
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 006D147D jz 0x006D1489
        Push(c, c.esi);  // 006D147F push esi
        CallAt(c, R32(0x92292Cu), 0x006D1486);  // 006D1480 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 006D1486 add esp, 0x04
    }
    c.eax = c.esi;  // 006D1489 mov eax, esi
    c.esi = Pop(c);  // 006D148B pop esi
    return Ret(c, 0x4);  // 006D148C ret 0x04
}

// BroLvl_omaheach_SetVtable7F48D4 (006D1490): (ecx object) its vtable set to 0x7F48D4 (the same code as BroLvl_prologue_SetVtable7F48C4, 0x00458FC0, of PROLOGUE)
void BroLvl_omaheach_SetVtable7F48D4(X86Context& c) {
    W32(c.ecx, 0x7F48D4u);  // 006D1490 mov dword ptr [ecx], 0x7F48D4
    return Ret(c);  // 006D1496 ret
}

// AeThreadFunctor_OMAHEACH_DeletingDtor_6D14A0 (006D14A0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_OMAHEACH_DeletingDtor_6D14A0(X86Context& c) {
    Push(c, c.esi);  // 006D14A0 push esi
    c.esi = c.ecx;  // 006D14A1 mov esi, ecx
    CallAt(c, 0x006D14C0, 0x006D14A8);  // 006D14A3 call 0x006D14C0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 006D14AD jz 0x006D14B9
        Push(c, c.esi);  // 006D14AF push esi
        CallAt(c, R32(0x92292Cu), 0x006D14B6);  // 006D14B0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 006D14B6 add esp, 0x04
    }
    c.eax = c.esi;  // 006D14B9 mov eax, esi
    c.esi = Pop(c);  // 006D14BB pop esi
    return Ret(c, 0x4);  // 006D14BC ret 0x04
}

// BroLvl_omaheach_Dtor_String10 (006D14C0): (ecx object) the script string at +0x10 released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_String10, 0x0045C060, of PROLOGUE)
void BroLvl_omaheach_Dtor_String10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D14C0 push 0xFFFFFFFF
    Push(c, 0x35F478u);  // 006D14C2 push 0x35F478
    c.eax = R32(c.fs_base);  // 006D14C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D14CD push eax
    W32(c.fs_base, c.esp);  // 006D14CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D14D5 push ecx
    Push(c, c.esi);  // 006D14D6 push esi
    c.esi = c.ecx;  // 006D14D7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 006D14D9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x10u;  // 006D14DD lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0x0u);  // 006D14E0 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x006D14ED);  // 006D14E8 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006D14ED mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 006D14F1 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 006D14F7 pop esi
    W32(c.fs_base, c.ecx);  // 006D14F8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D14FF add esp, 0x10
    return Ret(c);  // 006D1502 ret
}

// AeThreadFunctor_OMAHEACH_DeletingDtor_6D1510 (006D1510): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_OMAHEACH_DeletingDtor_6D1510(X86Context& c) {
    Push(c, c.esi);  // 006D1510 push esi
    c.esi = c.ecx;  // 006D1511 mov esi, ecx
    CallAt(c, 0x006D1530, 0x006D1518);  // 006D1513 call 0x006D1530
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 006D151D jz 0x006D1529
        Push(c, c.esi);  // 006D151F push esi
        CallAt(c, R32(0x92292Cu), 0x006D1526);  // 006D1520 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 006D1526 add esp, 0x04
    }
    c.eax = c.esi;  // 006D1529 mov eax, esi
    c.esi = Pop(c);  // 006D152B pop esi
    return Ret(c, 0x4);  // 006D152C ret 0x04
}

// AeThreadFunctor_OMAHEACH_DeletingDtor_6D1590 (006D1590): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_OMAHEACH_DeletingDtor_6D1590(X86Context& c) {
    Push(c, c.esi);  // 006D1590 push esi
    c.esi = c.ecx;  // 006D1591 mov esi, ecx
    CallAt(c, 0x006D15B0, 0x006D1598);  // 006D1593 call 0x006D15B0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 006D159D jz 0x006D15A9
        Push(c, c.esi);  // 006D159F push esi
        CallAt(c, R32(0x92292Cu), 0x006D15A6);  // 006D15A0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 006D15A6 add esp, 0x04
    }
    c.eax = c.esi;  // 006D15A9 mov eax, esi
    c.esi = Pop(c);  // 006D15AB pop esi
    return Ret(c, 0x4);  // 006D15AC ret 0x04
}

// BroLvl_omaheach_Dtor_String14 (006D15B0): (ecx object) the script string at +0x14 released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_String14, 0x0045BE00, of PROLOGUE)
void BroLvl_omaheach_Dtor_String14(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D15B0 push 0xFFFFFFFF
    Push(c, 0x35F478u);  // 006D15B2 push 0x35F478
    c.eax = R32(c.fs_base);  // 006D15B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D15BD push eax
    W32(c.fs_base, c.esp);  // 006D15BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D15C5 push ecx
    Push(c, c.esi);  // 006D15C6 push esi
    c.esi = c.ecx;  // 006D15C7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 006D15C9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x14u;  // 006D15CD lea ecx, [esi+0x14]
    W32(c.esp + 0x10u, 0x0u);  // 006D15D0 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x006D15DD);  // 006D15D8 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006D15DD mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 006D15E1 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 006D15E7 pop esi
    W32(c.fs_base, c.ecx);  // 006D15E8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D15EF add esp, 0x10
    return Ret(c);  // 006D15F2 ret
}

// AeThreadFunctor_OMAHEACH_DeletingDtor_6D1600 (006D1600): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_OMAHEACH_DeletingDtor_6D1600(X86Context& c) {
    Push(c, c.esi);  // 006D1600 push esi
    c.esi = c.ecx;  // 006D1601 mov esi, ecx
    CallAt(c, 0x006D1620, 0x006D1608);  // 006D1603 call 0x006D1620
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 006D160D jz 0x006D1619
        Push(c, c.esi);  // 006D160F push esi
        CallAt(c, R32(0x92292Cu), 0x006D1616);  // 006D1610 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 006D1616 add esp, 0x04
    }
    c.eax = c.esi;  // 006D1619 mov eax, esi
    c.esi = Pop(c);  // 006D161B pop esi
    return Ret(c, 0x4);  // 006D161C ret 0x04
}

// BroLvl_omaheach_Dtor_String18 (006D1620): (ecx object) the script string at +0x18 released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_String18, 0x0045C0D0, of PROLOGUE)
void BroLvl_omaheach_Dtor_String18(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D1620 push 0xFFFFFFFF
    Push(c, 0x35F478u);  // 006D1622 push 0x35F478
    c.eax = R32(c.fs_base);  // 006D1627 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D162D push eax
    W32(c.fs_base, c.esp);  // 006D162E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D1635 push ecx
    Push(c, c.esi);  // 006D1636 push esi
    c.esi = c.ecx;  // 006D1637 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 006D1639 mov [esp+0x04], esi
    c.ecx = c.esi + 0x18u;  // 006D163D lea ecx, [esi+0x18]
    W32(c.esp + 0x10u, 0x0u);  // 006D1640 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x006D164D);  // 006D1648 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006D164D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 006D1651 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 006D1657 pop esi
    W32(c.fs_base, c.ecx);  // 006D1658 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D165F add esp, 0x10
    return Ret(c);  // 006D1662 ret
}

// AeThreadFunctor_OMAHEACH_DeletingDtor_6D17B0 (006D17B0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_OMAHEACH_DeletingDtor_6D17B0(X86Context& c) {
    Push(c, c.esi);  // 006D17B0 push esi
    c.esi = c.ecx;  // 006D17B1 mov esi, ecx
    CallAt(c, 0x006D17D0, 0x006D17B8);  // 006D17B3 call 0x006D17D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 006D17BD jz 0x006D17C9
        Push(c, c.esi);  // 006D17BF push esi
        CallAt(c, R32(0x92292Cu), 0x006D17C6);  // 006D17C0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 006D17C6 add esp, 0x04
    }
    c.eax = c.esi;  // 006D17C9 mov eax, esi
    c.esi = Pop(c);  // 006D17CB pop esi
    return Ret(c, 0x4);  // 006D17CC ret 0x04
}

// AeThreadFunctor_OMAHEACH_DeletingDtor_6D1830 (006D1830): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_OMAHEACH_DeletingDtor_6D1830(X86Context& c) {
    Push(c, c.esi);  // 006D1830 push esi
    c.esi = c.ecx;  // 006D1831 mov esi, ecx
    CallAt(c, 0x006D1850, 0x006D1838);  // 006D1833 call 0x006D1850
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 006D183D jz 0x006D1849
        Push(c, c.esi);  // 006D183F push esi
        CallAt(c, R32(0x92292Cu), 0x006D1846);  // 006D1840 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 006D1846 add esp, 0x04
    }
    c.eax = c.esi;  // 006D1849 mov eax, esi
    c.esi = Pop(c);  // 006D184B pop esi
    return Ret(c, 0x4);  // 006D184C ret 0x04
}

// Scr_StartThread_ent_arrent_str_i_f_f_b_OMAHEACH (006D19F0): (ent, body, arguments...) a thread functor (vtable 0x817E74, built by 0x6D1670) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, 0x0045DDC0, of PROLOGUE)
void Scr_StartThread_ent_arrent_str_i_f_f_b_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006D19F0 push 0xFFFFFFFF
    Push(c, 0x35F3EBu);  // 006D19F2 push 0x35F3EB
    c.eax = R32(c.fs_base);  // 006D19F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D19FD push eax
    W32(c.fs_base, c.esp);  // 006D19FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D1A05 push ecx
    Push(c, 0x2Cu);  // 006D1A06 push 0x2C
    CallAt(c, R32(0x922928u), 0x006D1A0E);  // 006D1A08 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006D1A0E add esp, 0x04
    W32(c.esp, c.eax);  // 006D1A11 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 006D1A16 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 006D1A1E jz 0x006D1A51
        c.ecx = R32(c.esp + 0x40u);  // 006D1A20 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x3Cu);  // 006D1A24 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 006D1A28 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 006D1A29 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 006D1A2D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 006D1A2E mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 006D1A32 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 006D1A33 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 006D1A37 push edx
        c.edx = R32(c.esp + 0x3Cu);  // 006D1A38 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 006D1A3C push ecx
        Push(c, c.edx);  // 006D1A3D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 006D1A3E mov edx, [esp+0x3C]
        c.ecx = c.esp + 0x40u;  // 006D1A42 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 006D1A46 push ecx
        Push(c, c.edx);  // 006D1A47 push edx
        c.ecx = c.eax;  // 006D1A48 mov ecx, eax
        CallAt(c, 0x006D1670, 0x006D1A4F);  // 006D1A4A call 0x006D1670
        goto loc_006D1A53;  // 006D1A4F jmp 0x006D1A53
    }
    c.eax = 0u;  // 006D1A51 xor eax, eax
loc_006D1A53:
    c.ecx = R32(c.esp + 0x14u);  // 006D1A53 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 006D1A57 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 006D1A5B push ecx
    c.ecx = R32(c.esp + 0x20u);  // 006D1A5C mov ecx, [esp+0x20]
    Push(c, c.eax);  // 006D1A60 push eax
    c.eax = R32(c.esp + 0x28u);  // 006D1A61 mov eax, [esp+0x28]
    Push(c, c.edx);  // 006D1A65 push edx
    c.edx = R32(c.esp + 0x24u);  // 006D1A66 mov edx, [esp+0x24]
    Push(c, c.eax);  // 006D1A6A push eax
    Push(c, c.ecx);  // 006D1A6B push ecx
    Push(c, c.edx);  // 006D1A6C push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006D1A6D mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x006D1A7B);  // 006D1A75 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 006D1A7B mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 006D1A7F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 006D1A86 add esp, 0x28
    return Ret(c);  // 006D1A89 ret
}

// StaticHashMap_921FAC_CreateOrDestroy_OMAHEACH (006D1B20): (byte destroy) with destroy 0 and no map at [0x00921FAC] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921FA4] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921FAC] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921FAC_CreateOrDestroy_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006D1B20 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 006D1B26 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 006D1B2A push 0xFFFFFFFF
    Push(c, 0x35F52Bu);  // 006D1B2C push 0x35F52B
    Push(c, c.eax);  // 006D1B31 push eax
    c.eax = R32(0x921FACu);  // 006D1B32 mov eax, [0x00921FAC]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006D1B39 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006D1B40 push esi
    if (ua == 0) {  // 006D1B41 jnz 0x006D1B8E
        if ((c.ecx & 0xFF) != 0) goto loc_006D1BB8;  // 006D1B45 jnz 0x006D1BB8
        Push(c, 0x4u);  // 006D1B47 push 0x04
        Push(c, 0x28u);  // 006D1B49 push 0x28
        CallAt(c, 0x002FB3D0, 0x006D1B50);  // 006D1B4B call 0x002FB3D0
        c.esi = c.eax;  // 006D1B50 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006D1B52 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006D1B55 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006D1B5B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006D1B63 jz 0x006D1B81
            c.eax = c.esp + 0x14u;  // 006D1B65 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006D1B69 push eax
            c.ecx = c.esp + 0x18u;  // 006D1B6A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006D1B6E push ecx
            c.ecx = c.esi;  // 006D1B6F mov ecx, esi
            CallAt(c, 0x00461FE0, 0x006D1B76);  // 006D1B71 call 0x00461FE0
            c.ecx = R32(0x921FA4u);  // 006D1B76 mov ecx, [0x00921FA4]
            c.eax = c.esi;  // 006D1B7C mov eax, esi
            c.ecx = c.ecx + 1u;  // 006D1B7E inc ecx
            goto loc_006D1BAD;  // 006D1B7F jmp 0x006D1BAD
        }
        c.ecx = R32(0x921FA4u);  // 006D1B81 mov ecx, [0x00921FA4]
        c.esi = 0u;  // 006D1B87 xor esi, esi
        c.eax = c.esi;  // 006D1B89 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006D1B8B inc ecx
        goto loc_006D1BAD;  // 006D1B8C jmp 0x006D1BAD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006D1BB8;  // 006D1B90 jz 0x006D1BB8
    c.ecx = c.eax;  // 006D1B92 mov ecx, eax
    c.esi = c.eax;  // 006D1B94 mov esi, eax
    CallAt(c, 0x00461DB0, 0x006D1B9B);  // 006D1B96 call 0x00461DB0
    Push(c, c.esi);  // 006D1B9B push esi
    CallAt(c, 0x002F5E10, 0x006D1BA1);  // 006D1B9C call 0x002F5E10
    c.ecx = R32(0x921FA4u);  // 006D1BA1 mov ecx, [0x00921FA4]
    c.esp = c.esp + 0x4u;  // 006D1BA7 add esp, 0x04
    c.eax = 0u;  // 006D1BAA xor eax, eax
    c.ecx = c.ecx - 1u;  // 006D1BAC dec ecx
loc_006D1BAD:
    W32(0x921FACu, c.eax);  // 006D1BAD mov [0x00921FAC], eax
    W32(0x921FA4u, c.ecx);  // 006D1BB2 mov [0x00921FA4], ecx
loc_006D1BB8:
    c.ecx = R32(c.esp + 0x4u);  // 006D1BB8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006D1BBC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D1BC3 pop esi
    c.esp = c.esp + 0xCu;  // 006D1BC4 add esp, 0x0C
    return Ret(c);  // 006D1BC7 ret
}

// StaticHashMap_921FB0_CreateOrDestroy_OMAHEACH (006D1BD0): (byte destroy) with destroy 0 and no map at [0x00921FB0] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921FA4] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00921FB0] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921FB0_CreateOrDestroy_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006D1BD0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 006D1BD6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 006D1BDA push 0xFFFFFFFF
    Push(c, 0x35F52Bu);  // 006D1BDC push 0x35F52B
    Push(c, c.eax);  // 006D1BE1 push eax
    c.eax = R32(0x921FB0u);  // 006D1BE2 mov eax, [0x00921FB0]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006D1BE9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006D1BF0 push esi
    if (ua == 0) {  // 006D1BF1 jnz 0x006D1C3E
        if ((c.ecx & 0xFF) != 0) goto loc_006D1C68;  // 006D1BF5 jnz 0x006D1C68
        Push(c, 0x4u);  // 006D1BF7 push 0x04
        Push(c, 0x28u);  // 006D1BF9 push 0x28
        CallAt(c, 0x002FB3D0, 0x006D1C00);  // 006D1BFB call 0x002FB3D0
        c.esi = c.eax;  // 006D1C00 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006D1C02 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006D1C05 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006D1C0B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006D1C13 jz 0x006D1C31
            c.eax = c.esp + 0x14u;  // 006D1C15 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006D1C19 push eax
            c.ecx = c.esp + 0x18u;  // 006D1C1A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006D1C1E push ecx
            c.ecx = c.esi;  // 006D1C1F mov ecx, esi
            CallAt(c, 0x00462060, 0x006D1C26);  // 006D1C21 call 0x00462060
            c.ecx = R32(0x921FA4u);  // 006D1C26 mov ecx, [0x00921FA4]
            c.eax = c.esi;  // 006D1C2C mov eax, esi
            c.ecx = c.ecx + 1u;  // 006D1C2E inc ecx
            goto loc_006D1C5D;  // 006D1C2F jmp 0x006D1C5D
        }
        c.ecx = R32(0x921FA4u);  // 006D1C31 mov ecx, [0x00921FA4]
        c.esi = 0u;  // 006D1C37 xor esi, esi
        c.eax = c.esi;  // 006D1C39 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006D1C3B inc ecx
        goto loc_006D1C5D;  // 006D1C3C jmp 0x006D1C5D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006D1C68;  // 006D1C40 jz 0x006D1C68
    c.ecx = c.eax;  // 006D1C42 mov ecx, eax
    c.esi = c.eax;  // 006D1C44 mov esi, eax
    CallAt(c, 0x00461E20, 0x006D1C4B);  // 006D1C46 call 0x00461E20
    Push(c, c.esi);  // 006D1C4B push esi
    CallAt(c, 0x002F5E10, 0x006D1C51);  // 006D1C4C call 0x002F5E10
    c.ecx = R32(0x921FA4u);  // 006D1C51 mov ecx, [0x00921FA4]
    c.esp = c.esp + 0x4u;  // 006D1C57 add esp, 0x04
    c.eax = 0u;  // 006D1C5A xor eax, eax
    c.ecx = c.ecx - 1u;  // 006D1C5C dec ecx
loc_006D1C5D:
    W32(0x921FB0u, c.eax);  // 006D1C5D mov [0x00921FB0], eax
    W32(0x921FA4u, c.ecx);  // 006D1C62 mov [0x00921FA4], ecx
loc_006D1C68:
    c.ecx = R32(c.esp + 0x4u);  // 006D1C68 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006D1C6C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D1C73 pop esi
    c.esp = c.esp + 0xCu;  // 006D1C74 add esp, 0x0C
    return Ret(c);  // 006D1C77 ret
}

// StaticHashMap_921FB4_CreateOrDestroy_OMAHEACH (006D1C80): (byte destroy) with destroy 0 and no map at [0x00921FB4] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921FA4] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00921FB4] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921FB4_CreateOrDestroy_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006D1C80 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 006D1C86 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 006D1C8A push 0xFFFFFFFF
    Push(c, 0x35F52Bu);  // 006D1C8C push 0x35F52B
    Push(c, c.eax);  // 006D1C91 push eax
    c.eax = R32(0x921FB4u);  // 006D1C92 mov eax, [0x00921FB4]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006D1C99 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006D1CA0 push esi
    if (ua == 0) {  // 006D1CA1 jnz 0x006D1CEE
        if ((c.ecx & 0xFF) != 0) goto loc_006D1D18;  // 006D1CA5 jnz 0x006D1D18
        Push(c, 0x4u);  // 006D1CA7 push 0x04
        Push(c, 0x28u);  // 006D1CA9 push 0x28
        CallAt(c, 0x002FB3D0, 0x006D1CB0);  // 006D1CAB call 0x002FB3D0
        c.esi = c.eax;  // 006D1CB0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006D1CB2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006D1CB5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006D1CBB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006D1CC3 jz 0x006D1CE1
            c.eax = c.esp + 0x14u;  // 006D1CC5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006D1CC9 push eax
            c.ecx = c.esp + 0x18u;  // 006D1CCA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006D1CCE push ecx
            c.ecx = c.esi;  // 006D1CCF mov ecx, esi
            CallAt(c, 0x004620E0, 0x006D1CD6);  // 006D1CD1 call 0x004620E0
            c.ecx = R32(0x921FA4u);  // 006D1CD6 mov ecx, [0x00921FA4]
            c.eax = c.esi;  // 006D1CDC mov eax, esi
            c.ecx = c.ecx + 1u;  // 006D1CDE inc ecx
            goto loc_006D1D0D;  // 006D1CDF jmp 0x006D1D0D
        }
        c.ecx = R32(0x921FA4u);  // 006D1CE1 mov ecx, [0x00921FA4]
        c.esi = 0u;  // 006D1CE7 xor esi, esi
        c.eax = c.esi;  // 006D1CE9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006D1CEB inc ecx
        goto loc_006D1D0D;  // 006D1CEC jmp 0x006D1D0D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006D1D18;  // 006D1CF0 jz 0x006D1D18
    c.ecx = c.eax;  // 006D1CF2 mov ecx, eax
    c.esi = c.eax;  // 006D1CF4 mov esi, eax
    CallAt(c, 0x00461E90, 0x006D1CFB);  // 006D1CF6 call 0x00461E90
    Push(c, c.esi);  // 006D1CFB push esi
    CallAt(c, 0x002F5E10, 0x006D1D01);  // 006D1CFC call 0x002F5E10
    c.ecx = R32(0x921FA4u);  // 006D1D01 mov ecx, [0x00921FA4]
    c.esp = c.esp + 0x4u;  // 006D1D07 add esp, 0x04
    c.eax = 0u;  // 006D1D0A xor eax, eax
    c.ecx = c.ecx - 1u;  // 006D1D0C dec ecx
loc_006D1D0D:
    W32(0x921FB4u, c.eax);  // 006D1D0D mov [0x00921FB4], eax
    W32(0x921FA4u, c.ecx);  // 006D1D12 mov [0x00921FA4], ecx
loc_006D1D18:
    c.ecx = R32(c.esp + 0x4u);  // 006D1D18 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006D1D1C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D1D23 pop esi
    c.esp = c.esp + 0xCu;  // 006D1D24 add esp, 0x0C
    return Ret(c);  // 006D1D27 ret
}

// StaticHashMap_921FB8_CreateOrDestroy_OMAHEACH (006D1D30): (byte destroy) with destroy 0 and no map at [0x00921FB8] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462160) and stored there, the live count [0x921FA4] raised; with destroy set and a map there: it is destroyed (0x461F00), freed (0x2F5E10), [0x00921FB8] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921FB8_CreateOrDestroy_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006D1D30 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 006D1D36 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 006D1D3A push 0xFFFFFFFF
    Push(c, 0x35F52Bu);  // 006D1D3C push 0x35F52B
    Push(c, c.eax);  // 006D1D41 push eax
    c.eax = R32(0x921FB8u);  // 006D1D42 mov eax, [0x00921FB8]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006D1D49 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006D1D50 push esi
    if (ua == 0) {  // 006D1D51 jnz 0x006D1D9E
        if ((c.ecx & 0xFF) != 0) goto loc_006D1DC8;  // 006D1D55 jnz 0x006D1DC8
        Push(c, 0x4u);  // 006D1D57 push 0x04
        Push(c, 0x28u);  // 006D1D59 push 0x28
        CallAt(c, 0x002FB3D0, 0x006D1D60);  // 006D1D5B call 0x002FB3D0
        c.esi = c.eax;  // 006D1D60 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006D1D62 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006D1D65 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006D1D6B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006D1D73 jz 0x006D1D91
            c.eax = c.esp + 0x14u;  // 006D1D75 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006D1D79 push eax
            c.ecx = c.esp + 0x18u;  // 006D1D7A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006D1D7E push ecx
            c.ecx = c.esi;  // 006D1D7F mov ecx, esi
            CallAt(c, 0x00462160, 0x006D1D86);  // 006D1D81 call 0x00462160
            c.ecx = R32(0x921FA4u);  // 006D1D86 mov ecx, [0x00921FA4]
            c.eax = c.esi;  // 006D1D8C mov eax, esi
            c.ecx = c.ecx + 1u;  // 006D1D8E inc ecx
            goto loc_006D1DBD;  // 006D1D8F jmp 0x006D1DBD
        }
        c.ecx = R32(0x921FA4u);  // 006D1D91 mov ecx, [0x00921FA4]
        c.esi = 0u;  // 006D1D97 xor esi, esi
        c.eax = c.esi;  // 006D1D99 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006D1D9B inc ecx
        goto loc_006D1DBD;  // 006D1D9C jmp 0x006D1DBD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006D1DC8;  // 006D1DA0 jz 0x006D1DC8
    c.ecx = c.eax;  // 006D1DA2 mov ecx, eax
    c.esi = c.eax;  // 006D1DA4 mov esi, eax
    CallAt(c, 0x00461F00, 0x006D1DAB);  // 006D1DA6 call 0x00461F00
    Push(c, c.esi);  // 006D1DAB push esi
    CallAt(c, 0x002F5E10, 0x006D1DB1);  // 006D1DAC call 0x002F5E10
    c.ecx = R32(0x921FA4u);  // 006D1DB1 mov ecx, [0x00921FA4]
    c.esp = c.esp + 0x4u;  // 006D1DB7 add esp, 0x04
    c.eax = 0u;  // 006D1DBA xor eax, eax
    c.ecx = c.ecx - 1u;  // 006D1DBC dec ecx
loc_006D1DBD:
    W32(0x921FB8u, c.eax);  // 006D1DBD mov [0x00921FB8], eax
    W32(0x921FA4u, c.ecx);  // 006D1DC2 mov [0x00921FA4], ecx
loc_006D1DC8:
    c.ecx = R32(c.esp + 0x4u);  // 006D1DC8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006D1DCC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D1DD3 pop esi
    c.esp = c.esp + 0xCu;  // 006D1DD4 add esp, 0x0C
    return Ret(c);  // 006D1DD7 ret
}

// StaticHashMap_921FBC_CreateOrDestroy_OMAHEACH (006D1DE0): (byte destroy) with destroy 0 and no map at [0x00921FBC] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921FA4] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921FBC] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921FBC_CreateOrDestroy_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006D1DE0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 006D1DE6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 006D1DEA push 0xFFFFFFFF
    Push(c, 0x35F52Bu);  // 006D1DEC push 0x35F52B
    Push(c, c.eax);  // 006D1DF1 push eax
    c.eax = R32(0x921FBCu);  // 006D1DF2 mov eax, [0x00921FBC]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006D1DF9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006D1E00 push esi
    if (ua == 0) {  // 006D1E01 jnz 0x006D1E4E
        if ((c.ecx & 0xFF) != 0) goto loc_006D1E78;  // 006D1E05 jnz 0x006D1E78
        Push(c, 0x4u);  // 006D1E07 push 0x04
        Push(c, 0x28u);  // 006D1E09 push 0x28
        CallAt(c, 0x002FB3D0, 0x006D1E10);  // 006D1E0B call 0x002FB3D0
        c.esi = c.eax;  // 006D1E10 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006D1E12 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006D1E15 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006D1E1B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006D1E23 jz 0x006D1E41
            c.eax = c.esp + 0x14u;  // 006D1E25 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006D1E29 push eax
            c.ecx = c.esp + 0x18u;  // 006D1E2A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006D1E2E push ecx
            c.ecx = c.esi;  // 006D1E2F mov ecx, esi
            CallAt(c, 0x00461FE0, 0x006D1E36);  // 006D1E31 call 0x00461FE0
            c.ecx = R32(0x921FA4u);  // 006D1E36 mov ecx, [0x00921FA4]
            c.eax = c.esi;  // 006D1E3C mov eax, esi
            c.ecx = c.ecx + 1u;  // 006D1E3E inc ecx
            goto loc_006D1E6D;  // 006D1E3F jmp 0x006D1E6D
        }
        c.ecx = R32(0x921FA4u);  // 006D1E41 mov ecx, [0x00921FA4]
        c.esi = 0u;  // 006D1E47 xor esi, esi
        c.eax = c.esi;  // 006D1E49 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006D1E4B inc ecx
        goto loc_006D1E6D;  // 006D1E4C jmp 0x006D1E6D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006D1E78;  // 006D1E50 jz 0x006D1E78
    c.ecx = c.eax;  // 006D1E52 mov ecx, eax
    c.esi = c.eax;  // 006D1E54 mov esi, eax
    CallAt(c, 0x00461DB0, 0x006D1E5B);  // 006D1E56 call 0x00461DB0
    Push(c, c.esi);  // 006D1E5B push esi
    CallAt(c, 0x002F5E10, 0x006D1E61);  // 006D1E5C call 0x002F5E10
    c.ecx = R32(0x921FA4u);  // 006D1E61 mov ecx, [0x00921FA4]
    c.esp = c.esp + 0x4u;  // 006D1E67 add esp, 0x04
    c.eax = 0u;  // 006D1E6A xor eax, eax
    c.ecx = c.ecx - 1u;  // 006D1E6C dec ecx
loc_006D1E6D:
    W32(0x921FBCu, c.eax);  // 006D1E6D mov [0x00921FBC], eax
    W32(0x921FA4u, c.ecx);  // 006D1E72 mov [0x00921FA4], ecx
loc_006D1E78:
    c.ecx = R32(c.esp + 0x4u);  // 006D1E78 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006D1E7C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D1E83 pop esi
    c.esp = c.esp + 0xCu;  // 006D1E84 add esp, 0x0C
    return Ret(c);  // 006D1E87 ret
}

// StaticHashMap_921FC0_CreateOrDestroy_OMAHEACH (006D1E90): (byte destroy) with destroy 0 and no map at [0x00921FC0] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921FA4] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00921FC0] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921FC0_CreateOrDestroy_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006D1E90 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 006D1E96 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 006D1E9A push 0xFFFFFFFF
    Push(c, 0x35F52Bu);  // 006D1E9C push 0x35F52B
    Push(c, c.eax);  // 006D1EA1 push eax
    c.eax = R32(0x921FC0u);  // 006D1EA2 mov eax, [0x00921FC0]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006D1EA9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006D1EB0 push esi
    if (ua == 0) {  // 006D1EB1 jnz 0x006D1EFE
        if ((c.ecx & 0xFF) != 0) goto loc_006D1F28;  // 006D1EB5 jnz 0x006D1F28
        Push(c, 0x4u);  // 006D1EB7 push 0x04
        Push(c, 0x28u);  // 006D1EB9 push 0x28
        CallAt(c, 0x002FB3D0, 0x006D1EC0);  // 006D1EBB call 0x002FB3D0
        c.esi = c.eax;  // 006D1EC0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006D1EC2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006D1EC5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006D1ECB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006D1ED3 jz 0x006D1EF1
            c.eax = c.esp + 0x14u;  // 006D1ED5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006D1ED9 push eax
            c.ecx = c.esp + 0x18u;  // 006D1EDA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006D1EDE push ecx
            c.ecx = c.esi;  // 006D1EDF mov ecx, esi
            CallAt(c, 0x00462060, 0x006D1EE6);  // 006D1EE1 call 0x00462060
            c.ecx = R32(0x921FA4u);  // 006D1EE6 mov ecx, [0x00921FA4]
            c.eax = c.esi;  // 006D1EEC mov eax, esi
            c.ecx = c.ecx + 1u;  // 006D1EEE inc ecx
            goto loc_006D1F1D;  // 006D1EEF jmp 0x006D1F1D
        }
        c.ecx = R32(0x921FA4u);  // 006D1EF1 mov ecx, [0x00921FA4]
        c.esi = 0u;  // 006D1EF7 xor esi, esi
        c.eax = c.esi;  // 006D1EF9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006D1EFB inc ecx
        goto loc_006D1F1D;  // 006D1EFC jmp 0x006D1F1D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006D1F28;  // 006D1F00 jz 0x006D1F28
    c.ecx = c.eax;  // 006D1F02 mov ecx, eax
    c.esi = c.eax;  // 006D1F04 mov esi, eax
    CallAt(c, 0x00461E20, 0x006D1F0B);  // 006D1F06 call 0x00461E20
    Push(c, c.esi);  // 006D1F0B push esi
    CallAt(c, 0x002F5E10, 0x006D1F11);  // 006D1F0C call 0x002F5E10
    c.ecx = R32(0x921FA4u);  // 006D1F11 mov ecx, [0x00921FA4]
    c.esp = c.esp + 0x4u;  // 006D1F17 add esp, 0x04
    c.eax = 0u;  // 006D1F1A xor eax, eax
    c.ecx = c.ecx - 1u;  // 006D1F1C dec ecx
loc_006D1F1D:
    W32(0x921FC0u, c.eax);  // 006D1F1D mov [0x00921FC0], eax
    W32(0x921FA4u, c.ecx);  // 006D1F22 mov [0x00921FA4], ecx
loc_006D1F28:
    c.ecx = R32(c.esp + 0x4u);  // 006D1F28 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006D1F2C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D1F33 pop esi
    c.esp = c.esp + 0xCu;  // 006D1F34 add esp, 0x0C
    return Ret(c);  // 006D1F37 ret
}

// StaticHashMap_921FC4_CreateOrDestroy_OMAHEACH (006D1F40): (byte destroy) with destroy 0 and no map at [0x00921FC4] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921FA4] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00921FC4] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921FC4_CreateOrDestroy_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006D1F40 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 006D1F46 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 006D1F4A push 0xFFFFFFFF
    Push(c, 0x35F52Bu);  // 006D1F4C push 0x35F52B
    Push(c, c.eax);  // 006D1F51 push eax
    c.eax = R32(0x921FC4u);  // 006D1F52 mov eax, [0x00921FC4]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006D1F59 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006D1F60 push esi
    if (ua == 0) {  // 006D1F61 jnz 0x006D1FAE
        if ((c.ecx & 0xFF) != 0) goto loc_006D1FD8;  // 006D1F65 jnz 0x006D1FD8
        Push(c, 0x4u);  // 006D1F67 push 0x04
        Push(c, 0x28u);  // 006D1F69 push 0x28
        CallAt(c, 0x002FB3D0, 0x006D1F70);  // 006D1F6B call 0x002FB3D0
        c.esi = c.eax;  // 006D1F70 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006D1F72 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006D1F75 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006D1F7B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006D1F83 jz 0x006D1FA1
            c.eax = c.esp + 0x14u;  // 006D1F85 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006D1F89 push eax
            c.ecx = c.esp + 0x18u;  // 006D1F8A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006D1F8E push ecx
            c.ecx = c.esi;  // 006D1F8F mov ecx, esi
            CallAt(c, 0x004620E0, 0x006D1F96);  // 006D1F91 call 0x004620E0
            c.ecx = R32(0x921FA4u);  // 006D1F96 mov ecx, [0x00921FA4]
            c.eax = c.esi;  // 006D1F9C mov eax, esi
            c.ecx = c.ecx + 1u;  // 006D1F9E inc ecx
            goto loc_006D1FCD;  // 006D1F9F jmp 0x006D1FCD
        }
        c.ecx = R32(0x921FA4u);  // 006D1FA1 mov ecx, [0x00921FA4]
        c.esi = 0u;  // 006D1FA7 xor esi, esi
        c.eax = c.esi;  // 006D1FA9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006D1FAB inc ecx
        goto loc_006D1FCD;  // 006D1FAC jmp 0x006D1FCD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006D1FD8;  // 006D1FB0 jz 0x006D1FD8
    c.ecx = c.eax;  // 006D1FB2 mov ecx, eax
    c.esi = c.eax;  // 006D1FB4 mov esi, eax
    CallAt(c, 0x00461E90, 0x006D1FBB);  // 006D1FB6 call 0x00461E90
    Push(c, c.esi);  // 006D1FBB push esi
    CallAt(c, 0x002F5E10, 0x006D1FC1);  // 006D1FBC call 0x002F5E10
    c.ecx = R32(0x921FA4u);  // 006D1FC1 mov ecx, [0x00921FA4]
    c.esp = c.esp + 0x4u;  // 006D1FC7 add esp, 0x04
    c.eax = 0u;  // 006D1FCA xor eax, eax
    c.ecx = c.ecx - 1u;  // 006D1FCC dec ecx
loc_006D1FCD:
    W32(0x921FC4u, c.eax);  // 006D1FCD mov [0x00921FC4], eax
    W32(0x921FA4u, c.ecx);  // 006D1FD2 mov [0x00921FA4], ecx
loc_006D1FD8:
    c.ecx = R32(c.esp + 0x4u);  // 006D1FD8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006D1FDC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D1FE3 pop esi
    c.esp = c.esp + 0xCu;  // 006D1FE4 add esp, 0x0C
    return Ret(c);  // 006D1FE7 ret
}

// StaticHashMap_921FC8_CreateOrDestroy_OMAHEACH (006D1FF0): (byte destroy) with destroy 0 and no map at [0x00921FC8] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4621E0) and stored there, the live count [0x921FA4] raised; with destroy set and a map there: it is destroyed (0x461F70), freed (0x2F5E10), [0x00921FC8] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921FC8_CreateOrDestroy_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006D1FF0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 006D1FF6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 006D1FFA push 0xFFFFFFFF
    Push(c, 0x35F52Bu);  // 006D1FFC push 0x35F52B
    Push(c, c.eax);  // 006D2001 push eax
    c.eax = R32(0x921FC8u);  // 006D2002 mov eax, [0x00921FC8]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006D2009 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006D2010 push esi
    if (ua == 0) {  // 006D2011 jnz 0x006D205E
        if ((c.ecx & 0xFF) != 0) goto loc_006D2088;  // 006D2015 jnz 0x006D2088
        Push(c, 0x4u);  // 006D2017 push 0x04
        Push(c, 0x28u);  // 006D2019 push 0x28
        CallAt(c, 0x002FB3D0, 0x006D2020);  // 006D201B call 0x002FB3D0
        c.esi = c.eax;  // 006D2020 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006D2022 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006D2025 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006D202B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006D2033 jz 0x006D2051
            c.eax = c.esp + 0x14u;  // 006D2035 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006D2039 push eax
            c.ecx = c.esp + 0x18u;  // 006D203A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006D203E push ecx
            c.ecx = c.esi;  // 006D203F mov ecx, esi
            CallAt(c, 0x004621E0, 0x006D2046);  // 006D2041 call 0x004621E0
            c.ecx = R32(0x921FA4u);  // 006D2046 mov ecx, [0x00921FA4]
            c.eax = c.esi;  // 006D204C mov eax, esi
            c.ecx = c.ecx + 1u;  // 006D204E inc ecx
            goto loc_006D207D;  // 006D204F jmp 0x006D207D
        }
        c.ecx = R32(0x921FA4u);  // 006D2051 mov ecx, [0x00921FA4]
        c.esi = 0u;  // 006D2057 xor esi, esi
        c.eax = c.esi;  // 006D2059 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006D205B inc ecx
        goto loc_006D207D;  // 006D205C jmp 0x006D207D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006D2088;  // 006D2060 jz 0x006D2088
    c.ecx = c.eax;  // 006D2062 mov ecx, eax
    c.esi = c.eax;  // 006D2064 mov esi, eax
    CallAt(c, 0x00461F70, 0x006D206B);  // 006D2066 call 0x00461F70
    Push(c, c.esi);  // 006D206B push esi
    CallAt(c, 0x002F5E10, 0x006D2071);  // 006D206C call 0x002F5E10
    c.ecx = R32(0x921FA4u);  // 006D2071 mov ecx, [0x00921FA4]
    c.esp = c.esp + 0x4u;  // 006D2077 add esp, 0x04
    c.eax = 0u;  // 006D207A xor eax, eax
    c.ecx = c.ecx - 1u;  // 006D207C dec ecx
loc_006D207D:
    W32(0x921FC8u, c.eax);  // 006D207D mov [0x00921FC8], eax
    W32(0x921FA4u, c.ecx);  // 006D2082 mov [0x00921FA4], ecx
loc_006D2088:
    c.ecx = R32(c.esp + 0x4u);  // 006D2088 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006D208C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D2093 pop esi
    c.esp = c.esp + 0xCu;  // 006D2094 add esp, 0x0C
    return Ret(c);  // 006D2097 ret
}

// StaticHashMap_00921FAC_SetString_OMAHEACH (006D20A0): (key0, key1, script string by value) the map at [0x921FAC] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921FA4] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00921FAC_SetString_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006D20A0 push 0xFFFFFFFF
    Push(c, 0x35F553u);  // 006D20A2 push 0x35F553
    c.eax = R32(c.fs_base);  // 006D20A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D20AD push eax
    W32(c.fs_base, c.esp);  // 006D20AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006D20B5 sub esp, 0x08
    Push(c, c.esi);  // 006D20B8 push esi
    c.eax = R32(0x921FACu);  // 006D20B9 mov eax, [0x00921FAC]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 006D20C0 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_006D2113;  // 006D20C8 jnz 0x006D2113
    Push(c, 0x4u);  // 006D20CA push 0x04
    Push(c, 0x28u);  // 006D20CC push 0x28
    CallAt(c, 0x002FB3D0, 0x006D20D3);  // 006D20CE call 0x002FB3D0
    c.esi = c.eax;  // 006D20D3 mov esi, eax
    c.esp = c.esp + 0x8u;  // 006D20D5 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 006D20D8 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 006D20DE mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 006D20E3 jz 0x006D20FA
        c.eax = c.esp + 0x7u;  // 006D20E5 lea eax, [esp+0x07]
        Push(c, c.eax);  // 006D20E9 push eax
        c.ecx = c.esp + 0xBu;  // 006D20EA lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 006D20EE push ecx
        c.ecx = c.esi;  // 006D20EF mov ecx, esi
        CallAt(c, 0x00461FE0, 0x006D20F6);  // 006D20F1 call 0x00461FE0
        c.eax = c.esi;  // 006D20F6 mov eax, esi
        goto loc_006D20FC;  // 006D20F8 jmp 0x006D20FC
    }
    c.eax = 0u;  // 006D20FA xor eax, eax
loc_006D20FC:
    c.ecx = R32(0x921FA4u);  // 006D20FC mov ecx, [0x00921FA4]
    c.ecx = c.ecx + 1u;  // 006D2102 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 006D2103 mov byte ptr [esp+0x14], 0x00
    W32(0x921FACu, c.eax);  // 006D2108 mov [0x00921FAC], eax
    W32(0x921FA4u, c.ecx);  // 006D210D mov [0x00921FA4], ecx
loc_006D2113:
    Push(c, c.ecx);  // 006D2113 push ecx
    c.edx = c.esp + 0x28u;  // 006D2114 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 006D2118 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 006D211A mov [esp+0x0C], esp
    Push(c, c.edx);  // 006D211E push edx
    c.esi = c.eax;  // 006D211F mov esi, eax
    CallAt(c, 0x0011D5E0, 0x006D2126);  // 006D2121 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 006D2126 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 006D212A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 006D212E push eax
    Push(c, c.ecx);  // 006D212F push ecx
    c.ecx = c.esi;  // 006D2130 mov ecx, esi
    CallAt(c, 0x00464A90, 0x006D2137);  // 006D2132 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 006D2137 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006D213B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D2148);  // 006D2143 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 006D2148 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006D214C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D2153 pop esi
    c.esp = c.esp + 0x14u;  // 006D2154 add esp, 0x14
    return Ret(c);  // 006D2157 ret
}

// StaticHashMap_00921FAC_Get_OMAHEACH (006D2160): (out*, key0, key1) the map at [0x921FAC] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921FA4] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00921FAC_Get_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006D2160 push 0xFFFFFFFF
    Push(c, 0x35F56Bu);  // 006D2162 push 0x35F56B
    c.eax = R32(c.fs_base);  // 006D2167 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D216D push eax
    W32(c.fs_base, c.esp);  // 006D216E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D2175 push ecx
    W32(c.esp, 0x0u);  // 006D2176 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921FACu);  // 006D217D mov ecx, [0x00921FAC]
    ua = c.ecx;
    Push(c, c.esi);  // 006D2185 push esi
    if (ua != 0) goto loc_006D21D6;  // 006D2186 jnz 0x006D21D6
    Push(c, 0x4u);  // 006D2188 push 0x04
    Push(c, 0x28u);  // 006D218A push 0x28
    CallAt(c, 0x002FB3D0, 0x006D2191);  // 006D218C call 0x002FB3D0
    c.esi = c.eax;  // 006D2191 mov esi, eax
    c.esp = c.esp + 0x8u;  // 006D2193 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 006D2196 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 006D219C mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 006D21A4 jz 0x006D21BB
        c.eax = c.esp + 0x18u;  // 006D21A6 lea eax, [esp+0x18]
        Push(c, c.eax);  // 006D21AA push eax
        c.ecx = c.esp + 0x1Cu;  // 006D21AB lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 006D21AF push ecx
        c.ecx = c.esi;  // 006D21B0 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x006D21B7);  // 006D21B2 call 0x00461FE0
        c.ecx = c.esi;  // 006D21B7 mov ecx, esi
        goto loc_006D21BD;  // 006D21B9 jmp 0x006D21BD
    }
    c.ecx = 0u;  // 006D21BB xor ecx, ecx
loc_006D21BD:
    c.eax = R32(0x921FA4u);  // 006D21BD mov eax, [0x00921FA4]
    c.eax = c.eax + 1u;  // 006D21C2 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006D21C3 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921FACu, c.ecx);  // 006D21CB mov [0x00921FAC], ecx
    W32(0x921FA4u, c.eax);  // 006D21D1 mov [0x00921FA4], eax
loc_006D21D6:
    c.edx = R32(c.esp + 0x20u);  // 006D21D6 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 006D21DA mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 006D21DE mov esi, [esp+0x18]
    Push(c, c.edx);  // 006D21E2 push edx
    Push(c, c.eax);  // 006D21E3 push eax
    Push(c, c.esi);  // 006D21E4 push esi
    CallAt(c, 0x0045E7B0, 0x006D21EA);  // 006D21E5 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 006D21EA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 006D21EE mov eax, esi
    c.esi = Pop(c);  // 006D21F0 pop esi
    W32(c.fs_base, c.ecx);  // 006D21F1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D21F8 add esp, 0x10
    return Ret(c);  // 006D21FB ret
}

// BroLvl_omaheach_VarsA_Set (006D2200): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x6D1BD0(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_omaheach_VarsA_Set(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 006D2200 push 0x00
    CallAt(c, 0x006D1BD0, 0x006D2207);  // 006D2202 call 0x006D1BD0
    c.ecx = R32(c.esp + 0xCu);  // 006D2207 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 006D220B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 006D220F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 006D2213 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 006D2219 mov [esp+0x04], ecx
    if (ua != ub) {  // 006D221D jz 0x006D223D
        c.edx = c.esp + 0x8u;  // 006D221F lea edx, [esp+0x08]
        Push(c, c.edx);  // 006D2223 push edx
        c.ecx = c.esp + 0x8u;  // 006D2224 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 006D2228 push ecx
        c.ecx = c.eax;  // 006D2229 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x006D2230);  // 006D222B call 0x00463DD0
        c.ecx = c.eax;  // 006D2230 mov ecx, eax
        CallAt(c, 0x00460F80, 0x006D2237);  // 006D2232 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 006D2237 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 006D223B mov [eax], edx
    }
    return Ret(c);  // 006D223D ret
}

// BroLvl_omaheach_VarsA_Get (006D2240): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x6D1BD0(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_omaheach_VarsA_Get(X86Context& c) {
    Push(c, c.ecx);  // 006D2240 push ecx
    Push(c, 0x0u);  // 006D2241 push 0x00
    CallAt(c, 0x006D1BD0, 0x006D2248);  // 006D2243 call 0x006D1BD0
    c.ecx = R32(c.esp + 0x10u);  // 006D2248 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 006D224C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 006D2250 add esp, 0x04
    Push(c, c.ecx);  // 006D2253 push ecx
    Push(c, c.edx);  // 006D2254 push edx
    c.ecx = c.esp + 0x8u;  // 006D2255 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006D2259 push ecx
    c.ecx = c.eax;  // 006D225A mov ecx, eax
    CallAt(c, 0x0045E840, 0x006D2261);  // 006D225C call 0x0045E840
    c.eax = R32(c.eax);  // 006D2261 mov eax, [eax]
    c.ecx = Pop(c);  // 006D2263 pop ecx
    return Ret(c);  // 006D2264 ret
}

// BroLvl_omaheach_VarsB_SetFloat (006D2270): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x6D1C80(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_omaheach_VarsB_SetFloat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 006D2270 push ecx
    Push(c, 0x0u);  // 006D2271 push 0x00
    CallAt(c, 0x006D1C80, 0x006D2278);  // 006D2273 call 0x006D1C80
    c.ecx = R32(c.esp + 0x10u);  // 006D2278 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 006D227C movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 006D2282 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 006D2286 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 006D228A add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 006D2290 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 006D2295 mov [esp+0x0C], ecx
    if (ua != ub) {  // 006D2299 jz 0x006D22B8
        c.edx = c.esp + 0x10u;  // 006D229B lea edx, [esp+0x10]
        Push(c, c.edx);  // 006D229F push edx
        c.ecx = c.esp + 0x10u;  // 006D22A0 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 006D22A4 push ecx
        c.ecx = c.eax;  // 006D22A5 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x006D22AC);  // 006D22A7 call 0x00463EA0
        c.ecx = c.eax;  // 006D22AC mov ecx, eax
        CallAt(c, 0x00460FD0, 0x006D22B3);  // 006D22AE call 0x00460FD0
        c.edx = R32(c.esp);  // 006D22B3 mov edx, [esp]
        W32(c.eax, c.edx);  // 006D22B6 mov [eax], edx
    }
    c.ecx = Pop(c);  // 006D22B8 pop ecx
    return Ret(c);  // 006D22B9 ret
}

// BroLvl_omaheach_VarsB_GetFloat (006D22C0): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x6D1C80(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_omaheach_VarsB_GetFloat(X86Context& c) {
    Push(c, c.ecx);  // 006D22C0 push ecx
    Push(c, 0x0u);  // 006D22C1 push 0x00
    CallAt(c, 0x006D1C80, 0x006D22C8);  // 006D22C3 call 0x006D1C80
    c.ecx = R32(c.esp + 0x10u);  // 006D22C8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 006D22CC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 006D22D0 add esp, 0x04
    Push(c, c.ecx);  // 006D22D3 push ecx
    Push(c, c.edx);  // 006D22D4 push edx
    c.ecx = c.esp + 0x8u;  // 006D22D5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006D22D9 push ecx
    c.ecx = c.eax;  // 006D22DA mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x006D22E1);  // 006D22DC call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 006D22E1 fld [eax]
    c.ecx = Pop(c);  // 006D22E3 pop ecx
    return Ret(c);  // 006D22E4 ret
}

// BroLvl_omaheach_VarsA_Set_6D22F0 (006D22F0): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x6D1D30(0) (HashMap_Index_PROLOGUE_3, then 0x461030) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_omaheach_VarsA_Set_6D22F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 006D22F0 push 0x00
    CallAt(c, 0x006D1D30, 0x006D22F7);  // 006D22F2 call 0x006D1D30
    c.ecx = R32(c.esp + 0xCu);  // 006D22F7 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 006D22FB mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 006D22FF mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 006D2303 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 006D2309 mov [esp+0x04], ecx
    if (ua != ub) {  // 006D230D jz 0x006D232D
        c.edx = c.esp + 0x8u;  // 006D230F lea edx, [esp+0x08]
        Push(c, c.edx);  // 006D2313 push edx
        c.ecx = c.esp + 0x8u;  // 006D2314 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 006D2318 push ecx
        c.ecx = c.eax;  // 006D2319 mov ecx, eax
        CallAt(c, 0x00463F70, 0x006D2320);  // 006D231B call 0x00463F70
        c.ecx = c.eax;  // 006D2320 mov ecx, eax
        CallAt(c, 0x00461030, 0x006D2327);  // 006D2322 call 0x00461030
        c.edx = R32(c.esp + 0xCu);  // 006D2327 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 006D232B mov [eax], edx
    }
    return Ret(c);  // 006D232D ret
}

// BroLvl_omaheach_VarsC_Get (006D2330): level variable accessor +0x30: (result, key, default) 0x45E910 (result, key, default) on the map of 0x6D1D30(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_omaheach_VarsC_Get(X86Context& c) {
    Push(c, c.esi);  // 006D2330 push esi
    Push(c, 0x0u);  // 006D2331 push 0x00
    CallAt(c, 0x006D1D30, 0x006D2338);  // 006D2333 call 0x006D1D30
    c.ecx = R32(c.esp + 0x14u);  // 006D2338 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 006D233C mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 006D2340 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 006D2344 add esp, 0x04
    Push(c, c.ecx);  // 006D2347 push ecx
    Push(c, c.edx);  // 006D2348 push edx
    Push(c, c.esi);  // 006D2349 push esi
    c.ecx = c.eax;  // 006D234A mov ecx, eax
    CallAt(c, 0x0045E910, 0x006D2351);  // 006D234C call 0x0045E910
    c.eax = c.esi;  // 006D2351 mov eax, esi
    c.esi = Pop(c);  // 006D2353 pop esi
    return Ret(c);  // 006D2354 ret
}

// StaticHashMap_00921FBC_SetString_OMAHEACH (006D2360): (key0, key1, script string by value) the map at [0x921FBC] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921FA4] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00921FBC_SetString_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006D2360 push 0xFFFFFFFF
    Push(c, 0x35F553u);  // 006D2362 push 0x35F553
    c.eax = R32(c.fs_base);  // 006D2367 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D236D push eax
    W32(c.fs_base, c.esp);  // 006D236E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006D2375 sub esp, 0x08
    Push(c, c.esi);  // 006D2378 push esi
    c.eax = R32(0x921FBCu);  // 006D2379 mov eax, [0x00921FBC]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 006D2380 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_006D23D3;  // 006D2388 jnz 0x006D23D3
    Push(c, 0x4u);  // 006D238A push 0x04
    Push(c, 0x28u);  // 006D238C push 0x28
    CallAt(c, 0x002FB3D0, 0x006D2393);  // 006D238E call 0x002FB3D0
    c.esi = c.eax;  // 006D2393 mov esi, eax
    c.esp = c.esp + 0x8u;  // 006D2395 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 006D2398 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 006D239E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 006D23A3 jz 0x006D23BA
        c.eax = c.esp + 0x7u;  // 006D23A5 lea eax, [esp+0x07]
        Push(c, c.eax);  // 006D23A9 push eax
        c.ecx = c.esp + 0xBu;  // 006D23AA lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 006D23AE push ecx
        c.ecx = c.esi;  // 006D23AF mov ecx, esi
        CallAt(c, 0x00461FE0, 0x006D23B6);  // 006D23B1 call 0x00461FE0
        c.eax = c.esi;  // 006D23B6 mov eax, esi
        goto loc_006D23BC;  // 006D23B8 jmp 0x006D23BC
    }
    c.eax = 0u;  // 006D23BA xor eax, eax
loc_006D23BC:
    c.ecx = R32(0x921FA4u);  // 006D23BC mov ecx, [0x00921FA4]
    c.ecx = c.ecx + 1u;  // 006D23C2 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 006D23C3 mov byte ptr [esp+0x14], 0x00
    W32(0x921FBCu, c.eax);  // 006D23C8 mov [0x00921FBC], eax
    W32(0x921FA4u, c.ecx);  // 006D23CD mov [0x00921FA4], ecx
loc_006D23D3:
    Push(c, c.ecx);  // 006D23D3 push ecx
    c.edx = c.esp + 0x28u;  // 006D23D4 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 006D23D8 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 006D23DA mov [esp+0x0C], esp
    Push(c, c.edx);  // 006D23DE push edx
    c.esi = c.eax;  // 006D23DF mov esi, eax
    CallAt(c, 0x0011D5E0, 0x006D23E6);  // 006D23E1 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 006D23E6 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 006D23EA mov ecx, [esp+0x20]
    Push(c, c.eax);  // 006D23EE push eax
    Push(c, c.ecx);  // 006D23EF push ecx
    c.ecx = c.esi;  // 006D23F0 mov ecx, esi
    CallAt(c, 0x00464A90, 0x006D23F7);  // 006D23F2 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 006D23F7 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006D23FB mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D2408);  // 006D2403 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 006D2408 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006D240C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D2413 pop esi
    c.esp = c.esp + 0x14u;  // 006D2414 add esp, 0x14
    return Ret(c);  // 006D2417 ret
}

// StaticHashMap_00921FBC_Get_OMAHEACH (006D2420): (out*, key0, key1) the map at [0x921FBC] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921FA4] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00921FBC_Get_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006D2420 push 0xFFFFFFFF
    Push(c, 0x35F56Bu);  // 006D2422 push 0x35F56B
    c.eax = R32(c.fs_base);  // 006D2427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D242D push eax
    W32(c.fs_base, c.esp);  // 006D242E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D2435 push ecx
    W32(c.esp, 0x0u);  // 006D2436 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921FBCu);  // 006D243D mov ecx, [0x00921FBC]
    ua = c.ecx;
    Push(c, c.esi);  // 006D2445 push esi
    if (ua != 0) goto loc_006D2496;  // 006D2446 jnz 0x006D2496
    Push(c, 0x4u);  // 006D2448 push 0x04
    Push(c, 0x28u);  // 006D244A push 0x28
    CallAt(c, 0x002FB3D0, 0x006D2451);  // 006D244C call 0x002FB3D0
    c.esi = c.eax;  // 006D2451 mov esi, eax
    c.esp = c.esp + 0x8u;  // 006D2453 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 006D2456 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 006D245C mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 006D2464 jz 0x006D247B
        c.eax = c.esp + 0x18u;  // 006D2466 lea eax, [esp+0x18]
        Push(c, c.eax);  // 006D246A push eax
        c.ecx = c.esp + 0x1Cu;  // 006D246B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 006D246F push ecx
        c.ecx = c.esi;  // 006D2470 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x006D2477);  // 006D2472 call 0x00461FE0
        c.ecx = c.esi;  // 006D2477 mov ecx, esi
        goto loc_006D247D;  // 006D2479 jmp 0x006D247D
    }
    c.ecx = 0u;  // 006D247B xor ecx, ecx
loc_006D247D:
    c.eax = R32(0x921FA4u);  // 006D247D mov eax, [0x00921FA4]
    c.eax = c.eax + 1u;  // 006D2482 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006D2483 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921FBCu, c.ecx);  // 006D248B mov [0x00921FBC], ecx
    W32(0x921FA4u, c.eax);  // 006D2491 mov [0x00921FA4], eax
loc_006D2496:
    c.edx = R32(c.esp + 0x20u);  // 006D2496 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 006D249A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 006D249E mov esi, [esp+0x18]
    Push(c, c.edx);  // 006D24A2 push edx
    Push(c, c.eax);  // 006D24A3 push eax
    Push(c, c.esi);  // 006D24A4 push esi
    CallAt(c, 0x0045E7B0, 0x006D24AA);  // 006D24A5 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 006D24AA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 006D24AE mov eax, esi
    c.esi = Pop(c);  // 006D24B0 pop esi
    W32(c.fs_base, c.ecx);  // 006D24B1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D24B8 add esp, 0x10
    return Ret(c);  // 006D24BB ret
}

// BroLvl_omaheach_VarsA_Set_6D24C0 (006D24C0): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x6D1E90(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_omaheach_VarsA_Set_6D24C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 006D24C0 push 0x00
    CallAt(c, 0x006D1E90, 0x006D24C7);  // 006D24C2 call 0x006D1E90
    c.ecx = R32(c.esp + 0xCu);  // 006D24C7 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 006D24CB mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 006D24CF mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 006D24D3 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 006D24D9 mov [esp+0x04], ecx
    if (ua != ub) {  // 006D24DD jz 0x006D24FD
        c.edx = c.esp + 0x8u;  // 006D24DF lea edx, [esp+0x08]
        Push(c, c.edx);  // 006D24E3 push edx
        c.ecx = c.esp + 0x8u;  // 006D24E4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 006D24E8 push ecx
        c.ecx = c.eax;  // 006D24E9 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x006D24F0);  // 006D24EB call 0x00463DD0
        c.ecx = c.eax;  // 006D24F0 mov ecx, eax
        CallAt(c, 0x00460F80, 0x006D24F7);  // 006D24F2 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 006D24F7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 006D24FB mov [eax], edx
    }
    return Ret(c);  // 006D24FD ret
}

// BroLvl_omaheach_VarsA_Get_6D2500 (006D2500): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x6D1E90(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_omaheach_VarsA_Get_6D2500(X86Context& c) {
    Push(c, c.ecx);  // 006D2500 push ecx
    Push(c, 0x0u);  // 006D2501 push 0x00
    CallAt(c, 0x006D1E90, 0x006D2508);  // 006D2503 call 0x006D1E90
    c.ecx = R32(c.esp + 0x10u);  // 006D2508 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 006D250C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 006D2510 add esp, 0x04
    Push(c, c.ecx);  // 006D2513 push ecx
    Push(c, c.edx);  // 006D2514 push edx
    c.ecx = c.esp + 0x8u;  // 006D2515 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006D2519 push ecx
    c.ecx = c.eax;  // 006D251A mov ecx, eax
    CallAt(c, 0x0045E840, 0x006D2521);  // 006D251C call 0x0045E840
    c.eax = R32(c.eax);  // 006D2521 mov eax, [eax]
    c.ecx = Pop(c);  // 006D2523 pop ecx
    return Ret(c);  // 006D2524 ret
}

// BroLvl_omaheach_VarsB_SetFloat_6D2530 (006D2530): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x6D1F40(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_omaheach_VarsB_SetFloat_6D2530(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 006D2530 push ecx
    Push(c, 0x0u);  // 006D2531 push 0x00
    CallAt(c, 0x006D1F40, 0x006D2538);  // 006D2533 call 0x006D1F40
    c.ecx = R32(c.esp + 0x10u);  // 006D2538 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 006D253C movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 006D2542 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 006D2546 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 006D254A add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 006D2550 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 006D2555 mov [esp+0x0C], ecx
    if (ua != ub) {  // 006D2559 jz 0x006D2578
        c.edx = c.esp + 0x10u;  // 006D255B lea edx, [esp+0x10]
        Push(c, c.edx);  // 006D255F push edx
        c.ecx = c.esp + 0x10u;  // 006D2560 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 006D2564 push ecx
        c.ecx = c.eax;  // 006D2565 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x006D256C);  // 006D2567 call 0x00463EA0
        c.ecx = c.eax;  // 006D256C mov ecx, eax
        CallAt(c, 0x00460FD0, 0x006D2573);  // 006D256E call 0x00460FD0
        c.edx = R32(c.esp);  // 006D2573 mov edx, [esp]
        W32(c.eax, c.edx);  // 006D2576 mov [eax], edx
    }
    c.ecx = Pop(c);  // 006D2578 pop ecx
    return Ret(c);  // 006D2579 ret
}

// BroLvl_omaheach_VarsB_GetFloat_6D2580 (006D2580): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x6D1F40(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_omaheach_VarsB_GetFloat_6D2580(X86Context& c) {
    Push(c, c.ecx);  // 006D2580 push ecx
    Push(c, 0x0u);  // 006D2581 push 0x00
    CallAt(c, 0x006D1F40, 0x006D2588);  // 006D2583 call 0x006D1F40
    c.ecx = R32(c.esp + 0x10u);  // 006D2588 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 006D258C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 006D2590 add esp, 0x04
    Push(c, c.ecx);  // 006D2593 push ecx
    Push(c, c.edx);  // 006D2594 push edx
    c.ecx = c.esp + 0x8u;  // 006D2595 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006D2599 push ecx
    c.ecx = c.eax;  // 006D259A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x006D25A1);  // 006D259C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 006D25A1 fld [eax]
    c.ecx = Pop(c);  // 006D25A3 pop ecx
    return Ret(c);  // 006D25A4 ret
}

// BroLvl_omaheach_VarsA_Set_6D25B0 (006D25B0): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x6D1FF0(0) (HashMap_Index_PROLOGUE_3, then 0x461080) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_omaheach_VarsA_Set_6D25B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 006D25B0 push 0x00
    CallAt(c, 0x006D1FF0, 0x006D25B7);  // 006D25B2 call 0x006D1FF0
    c.ecx = R32(c.esp + 0xCu);  // 006D25B7 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 006D25BB mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 006D25BF mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 006D25C3 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 006D25C9 mov [esp+0x04], ecx
    if (ua != ub) {  // 006D25CD jz 0x006D25ED
        c.edx = c.esp + 0x8u;  // 006D25CF lea edx, [esp+0x08]
        Push(c, c.edx);  // 006D25D3 push edx
        c.ecx = c.esp + 0x8u;  // 006D25D4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 006D25D8 push ecx
        c.ecx = c.eax;  // 006D25D9 mov ecx, eax
        CallAt(c, 0x00464040, 0x006D25E0);  // 006D25DB call 0x00464040
        c.ecx = c.eax;  // 006D25E0 mov ecx, eax
        CallAt(c, 0x00461080, 0x006D25E7);  // 006D25E2 call 0x00461080
        c.edx = R32(c.esp + 0xCu);  // 006D25E7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 006D25EB mov [eax], edx
    }
    return Ret(c);  // 006D25ED ret
}

// BroLvl_omaheach_VarsC_Get_6D25F0 (006D25F0): level variable accessor +0x30: (result, key, default) 0x45E970 (result, key, default) on the map of 0x6D1FF0(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_omaheach_VarsC_Get_6D25F0(X86Context& c) {
    Push(c, c.esi);  // 006D25F0 push esi
    Push(c, 0x0u);  // 006D25F1 push 0x00
    CallAt(c, 0x006D1FF0, 0x006D25F8);  // 006D25F3 call 0x006D1FF0
    c.ecx = R32(c.esp + 0x14u);  // 006D25F8 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 006D25FC mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 006D2600 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 006D2604 add esp, 0x04
    Push(c, c.ecx);  // 006D2607 push ecx
    Push(c, c.edx);  // 006D2608 push edx
    Push(c, c.esi);  // 006D2609 push esi
    c.ecx = c.eax;  // 006D260A mov ecx, eax
    CallAt(c, 0x0045E970, 0x006D2611);  // 006D260C call 0x0045E970
    c.eax = c.esi;  // 006D2611 mov eax, esi
    c.esi = Pop(c);  // 006D2613 pop esi
    return Ret(c);  // 006D2614 ret
}

// StaticHashMap_921FCC_CreateOrDestroy_OMAHEACH (006D2620): (byte destroy) with destroy 0 and no map at [0x00921FCC] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921FA4] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00921FCC] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921FCC_CreateOrDestroy_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006D2620 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 006D2626 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 006D262A push 0xFFFFFFFF
    Push(c, 0x35F52Bu);  // 006D262C push 0x35F52B
    Push(c, c.eax);  // 006D2631 push eax
    c.eax = R32(0x921FCCu);  // 006D2632 mov eax, [0x00921FCC]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006D2639 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006D2640 push esi
    if (ua == 0) {  // 006D2641 jnz 0x006D268E
        if ((c.ecx & 0xFF) != 0) goto loc_006D26B8;  // 006D2645 jnz 0x006D26B8
        Push(c, 0x4u);  // 006D2647 push 0x04
        Push(c, 0x28u);  // 006D2649 push 0x28
        CallAt(c, 0x002FB3D0, 0x006D2650);  // 006D264B call 0x002FB3D0
        c.esi = c.eax;  // 006D2650 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006D2652 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006D2655 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006D265B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006D2663 jz 0x006D2681
            c.eax = c.esp + 0x14u;  // 006D2665 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006D2669 push eax
            c.ecx = c.esp + 0x18u;  // 006D266A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006D266E push ecx
            c.ecx = c.esi;  // 006D266F mov ecx, esi
            CallAt(c, 0x00463100, 0x006D2676);  // 006D2671 call 0x00463100
            c.ecx = R32(0x921FA4u);  // 006D2676 mov ecx, [0x00921FA4]
            c.eax = c.esi;  // 006D267C mov eax, esi
            c.ecx = c.ecx + 1u;  // 006D267E inc ecx
            goto loc_006D26AD;  // 006D267F jmp 0x006D26AD
        }
        c.ecx = R32(0x921FA4u);  // 006D2681 mov ecx, [0x00921FA4]
        c.esi = 0u;  // 006D2687 xor esi, esi
        c.eax = c.esi;  // 006D2689 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006D268B inc ecx
        goto loc_006D26AD;  // 006D268C jmp 0x006D26AD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006D26B8;  // 006D2690 jz 0x006D26B8
    c.ecx = c.eax;  // 006D2692 mov ecx, eax
    c.esi = c.eax;  // 006D2694 mov esi, eax
    CallAt(c, 0x00462490, 0x006D269B);  // 006D2696 call 0x00462490
    Push(c, c.esi);  // 006D269B push esi
    CallAt(c, 0x002F5E10, 0x006D26A1);  // 006D269C call 0x002F5E10
    c.ecx = R32(0x921FA4u);  // 006D26A1 mov ecx, [0x00921FA4]
    c.esp = c.esp + 0x4u;  // 006D26A7 add esp, 0x04
    c.eax = 0u;  // 006D26AA xor eax, eax
    c.ecx = c.ecx - 1u;  // 006D26AC dec ecx
loc_006D26AD:
    W32(0x921FCCu, c.eax);  // 006D26AD mov [0x00921FCC], eax
    W32(0x921FA4u, c.ecx);  // 006D26B2 mov [0x00921FA4], ecx
loc_006D26B8:
    c.ecx = R32(c.esp + 0x4u);  // 006D26B8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006D26BC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D26C3 pop esi
    c.esp = c.esp + 0xCu;  // 006D26C4 add esp, 0x0C
    return Ret(c);  // 006D26C7 ret
}

// StaticHashMap_921FD0_CreateOrDestroy_OMAHEACH (006D26D0): (byte destroy) with destroy 0 and no map at [0x00921FD0] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921FA4] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00921FD0] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921FD0_CreateOrDestroy_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006D26D0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 006D26D6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 006D26DA push 0xFFFFFFFF
    Push(c, 0x35F52Bu);  // 006D26DC push 0x35F52B
    Push(c, c.eax);  // 006D26E1 push eax
    c.eax = R32(0x921FD0u);  // 006D26E2 mov eax, [0x00921FD0]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006D26E9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006D26F0 push esi
    if (ua == 0) {  // 006D26F1 jnz 0x006D273E
        if ((c.ecx & 0xFF) != 0) goto loc_006D2768;  // 006D26F5 jnz 0x006D2768
        Push(c, 0x4u);  // 006D26F7 push 0x04
        Push(c, 0x28u);  // 006D26F9 push 0x28
        CallAt(c, 0x002FB3D0, 0x006D2700);  // 006D26FB call 0x002FB3D0
        c.esi = c.eax;  // 006D2700 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006D2702 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006D2705 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006D270B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006D2713 jz 0x006D2731
            c.eax = c.esp + 0x14u;  // 006D2715 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006D2719 push eax
            c.ecx = c.esp + 0x18u;  // 006D271A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006D271E push ecx
            c.ecx = c.esi;  // 006D271F mov ecx, esi
            CallAt(c, 0x00463180, 0x006D2726);  // 006D2721 call 0x00463180
            c.ecx = R32(0x921FA4u);  // 006D2726 mov ecx, [0x00921FA4]
            c.eax = c.esi;  // 006D272C mov eax, esi
            c.ecx = c.ecx + 1u;  // 006D272E inc ecx
            goto loc_006D275D;  // 006D272F jmp 0x006D275D
        }
        c.ecx = R32(0x921FA4u);  // 006D2731 mov ecx, [0x00921FA4]
        c.esi = 0u;  // 006D2737 xor esi, esi
        c.eax = c.esi;  // 006D2739 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006D273B inc ecx
        goto loc_006D275D;  // 006D273C jmp 0x006D275D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006D2768;  // 006D2740 jz 0x006D2768
    c.ecx = c.eax;  // 006D2742 mov ecx, eax
    c.esi = c.eax;  // 006D2744 mov esi, eax
    CallAt(c, 0x00462500, 0x006D274B);  // 006D2746 call 0x00462500
    Push(c, c.esi);  // 006D274B push esi
    CallAt(c, 0x002F5E10, 0x006D2751);  // 006D274C call 0x002F5E10
    c.ecx = R32(0x921FA4u);  // 006D2751 mov ecx, [0x00921FA4]
    c.esp = c.esp + 0x4u;  // 006D2757 add esp, 0x04
    c.eax = 0u;  // 006D275A xor eax, eax
    c.ecx = c.ecx - 1u;  // 006D275C dec ecx
loc_006D275D:
    W32(0x921FD0u, c.eax);  // 006D275D mov [0x00921FD0], eax
    W32(0x921FA4u, c.ecx);  // 006D2762 mov [0x00921FA4], ecx
loc_006D2768:
    c.ecx = R32(c.esp + 0x4u);  // 006D2768 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006D276C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D2773 pop esi
    c.esp = c.esp + 0xCu;  // 006D2774 add esp, 0x0C
    return Ret(c);  // 006D2777 ret
}

// StaticHashMap_921FD4_CreateOrDestroy_OMAHEACH (006D2780): (byte destroy) with destroy 0 and no map at [0x00921FD4] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921FA4] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00921FD4] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921FD4_CreateOrDestroy_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006D2780 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 006D2786 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 006D278A push 0xFFFFFFFF
    Push(c, 0x35F52Bu);  // 006D278C push 0x35F52B
    Push(c, c.eax);  // 006D2791 push eax
    c.eax = R32(0x921FD4u);  // 006D2792 mov eax, [0x00921FD4]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006D2799 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006D27A0 push esi
    if (ua == 0) {  // 006D27A1 jnz 0x006D27EE
        if ((c.ecx & 0xFF) != 0) goto loc_006D2818;  // 006D27A5 jnz 0x006D2818
        Push(c, 0x4u);  // 006D27A7 push 0x04
        Push(c, 0x28u);  // 006D27A9 push 0x28
        CallAt(c, 0x002FB3D0, 0x006D27B0);  // 006D27AB call 0x002FB3D0
        c.esi = c.eax;  // 006D27B0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006D27B2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006D27B5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006D27BB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006D27C3 jz 0x006D27E1
            c.eax = c.esp + 0x14u;  // 006D27C5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006D27C9 push eax
            c.ecx = c.esp + 0x18u;  // 006D27CA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006D27CE push ecx
            c.ecx = c.esi;  // 006D27CF mov ecx, esi
            CallAt(c, 0x00463100, 0x006D27D6);  // 006D27D1 call 0x00463100
            c.ecx = R32(0x921FA4u);  // 006D27D6 mov ecx, [0x00921FA4]
            c.eax = c.esi;  // 006D27DC mov eax, esi
            c.ecx = c.ecx + 1u;  // 006D27DE inc ecx
            goto loc_006D280D;  // 006D27DF jmp 0x006D280D
        }
        c.ecx = R32(0x921FA4u);  // 006D27E1 mov ecx, [0x00921FA4]
        c.esi = 0u;  // 006D27E7 xor esi, esi
        c.eax = c.esi;  // 006D27E9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006D27EB inc ecx
        goto loc_006D280D;  // 006D27EC jmp 0x006D280D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006D2818;  // 006D27F0 jz 0x006D2818
    c.ecx = c.eax;  // 006D27F2 mov ecx, eax
    c.esi = c.eax;  // 006D27F4 mov esi, eax
    CallAt(c, 0x00462490, 0x006D27FB);  // 006D27F6 call 0x00462490
    Push(c, c.esi);  // 006D27FB push esi
    CallAt(c, 0x002F5E10, 0x006D2801);  // 006D27FC call 0x002F5E10
    c.ecx = R32(0x921FA4u);  // 006D2801 mov ecx, [0x00921FA4]
    c.esp = c.esp + 0x4u;  // 006D2807 add esp, 0x04
    c.eax = 0u;  // 006D280A xor eax, eax
    c.ecx = c.ecx - 1u;  // 006D280C dec ecx
loc_006D280D:
    W32(0x921FD4u, c.eax);  // 006D280D mov [0x00921FD4], eax
    W32(0x921FA4u, c.ecx);  // 006D2812 mov [0x00921FA4], ecx
loc_006D2818:
    c.ecx = R32(c.esp + 0x4u);  // 006D2818 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006D281C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D2823 pop esi
    c.esp = c.esp + 0xCu;  // 006D2824 add esp, 0x0C
    return Ret(c);  // 006D2827 ret
}

// StaticHashMap_921FD8_CreateOrDestroy_OMAHEACH (006D2830): (byte destroy) with destroy 0 and no map at [0x00921FD8] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921FA4] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00921FD8] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921FD8_CreateOrDestroy_OMAHEACH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006D2830 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 006D2836 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 006D283A push 0xFFFFFFFF
    Push(c, 0x35F52Bu);  // 006D283C push 0x35F52B
    Push(c, c.eax);  // 006D2841 push eax
    c.eax = R32(0x921FD8u);  // 006D2842 mov eax, [0x00921FD8]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006D2849 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006D2850 push esi
    if (ua == 0) {  // 006D2851 jnz 0x006D289E
        if ((c.ecx & 0xFF) != 0) goto loc_006D28C8;  // 006D2855 jnz 0x006D28C8
        Push(c, 0x4u);  // 006D2857 push 0x04
        Push(c, 0x28u);  // 006D2859 push 0x28
        CallAt(c, 0x002FB3D0, 0x006D2860);  // 006D285B call 0x002FB3D0
        c.esi = c.eax;  // 006D2860 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006D2862 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006D2865 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006D286B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006D2873 jz 0x006D2891
            c.eax = c.esp + 0x14u;  // 006D2875 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006D2879 push eax
            c.ecx = c.esp + 0x18u;  // 006D287A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006D287E push ecx
            c.ecx = c.esi;  // 006D287F mov ecx, esi
            CallAt(c, 0x00463180, 0x006D2886);  // 006D2881 call 0x00463180
            c.ecx = R32(0x921FA4u);  // 006D2886 mov ecx, [0x00921FA4]
            c.eax = c.esi;  // 006D288C mov eax, esi
            c.ecx = c.ecx + 1u;  // 006D288E inc ecx
            goto loc_006D28BD;  // 006D288F jmp 0x006D28BD
        }
        c.ecx = R32(0x921FA4u);  // 006D2891 mov ecx, [0x00921FA4]
        c.esi = 0u;  // 006D2897 xor esi, esi
        c.eax = c.esi;  // 006D2899 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006D289B inc ecx
        goto loc_006D28BD;  // 006D289C jmp 0x006D28BD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006D28C8;  // 006D28A0 jz 0x006D28C8
    c.ecx = c.eax;  // 006D28A2 mov ecx, eax
    c.esi = c.eax;  // 006D28A4 mov esi, eax
    CallAt(c, 0x00462500, 0x006D28AB);  // 006D28A6 call 0x00462500
    Push(c, c.esi);  // 006D28AB push esi
    CallAt(c, 0x002F5E10, 0x006D28B1);  // 006D28AC call 0x002F5E10
    c.ecx = R32(0x921FA4u);  // 006D28B1 mov ecx, [0x00921FA4]
    c.esp = c.esp + 0x4u;  // 006D28B7 add esp, 0x04
    c.eax = 0u;  // 006D28BA xor eax, eax
    c.ecx = c.ecx - 1u;  // 006D28BC dec ecx
loc_006D28BD:
    W32(0x921FD8u, c.eax);  // 006D28BD mov [0x00921FD8], eax
    W32(0x921FA4u, c.ecx);  // 006D28C2 mov [0x00921FA4], ecx
loc_006D28C8:
    c.ecx = R32(c.esp + 0x4u);  // 006D28C8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006D28CC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D28D3 pop esi
    c.esp = c.esp + 0xCu;  // 006D28D4 add esp, 0x0C
    return Ret(c);  // 006D28D7 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006923C0) { decomp::BroLvl_omaheach_Nop_6923C0(ctx); }
DECOMP_FUNC(006923D0) { decomp::BroLvl_omaheach_Unwind_ReleaseString8_6923D0(ctx); }
DECOMP_FUNC(00692420) { decomp::BroLvl_omaheach_Unwind_ReleaseString8_692420(ctx); }
DECOMP_FUNC(00692430) { decomp::BroLvl_omaheach_Unwind_ReleaseString8_692430(ctx); }
DECOMP_FUNC(00692560) { decomp::BroLvl_omaheach_Unwind_ReleaseString14(ctx); }
DECOMP_FUNC(006925C0) { decomp::BroLvl_omaheach_Nop_6925C0(ctx); }
DECOMP_FUNC(00692EB0) { decomp::BroLvl_omaheach_Nop_692EB0(ctx); }
DECOMP_FUNC(00692EC0) { decomp::BroLvl_omaheach_Nop_692EC0(ctx); }
DECOMP_FUNC(00692ED0) { decomp::BroLvl_omaheach_Nop_692ED0(ctx); }
DECOMP_FUNC(00692F40) { decomp::BroLvl_omaheach_Nop_692F40(ctx); }
DECOMP_FUNC(00693A60) { decomp::BroLvl_omaheach_LevelApi_Empty74(ctx); }
DECOMP_FUNC(00693BD0) { decomp::BroLvl_omaheach_LevelApi_Empty74_693BD0(ctx); }
DECOMP_FUNC(00693BE0) { decomp::BroLvl_omaheach_LevelApi_BothTrue(ctx); }
DECOMP_FUNC(00693E30) { decomp::BroLvl_omaheach_LevelApi_AnimHandle(ctx); }
DECOMP_FUNC(00693E60) { decomp::BroLvl_omaheach_Nop_693E60(ctx); }
DECOMP_FUNC(00693E70) { decomp::BroLvl_omaheach_Nop_693E70(ctx); }
DECOMP_FUNC(00693ED0) { decomp::BroLvl_omaheach_Nop_693ED0(ctx); }
DECOMP_FUNC(00699A70) { decomp::ScrField_8D3BA799_OMAHEACH(ctx); }
DECOMP_FUNC(00699AB0) { decomp::ScrField_6E84457D_OMAHEACH(ctx); }
DECOMP_FUNC(00699B00) { decomp::ScrField_6E84457D_IsDefined_OMAHEACH(ctx); }
DECOMP_FUNC(00699B60) { decomp::ScrField_011452C7_OMAHEACH(ctx); }
DECOMP_FUNC(00699BB0) { decomp::ScrField_C4EE6EA9_OMAHEACH(ctx); }
DECOMP_FUNC(00699C40) { decomp::BroLvl_omaheach_InitEntKey434381BD(ctx); }
DECOMP_FUNC(00699C80) { decomp::ScrField_CCB4D8AB_OMAHEACH(ctx); }
DECOMP_FUNC(00699CD0) { decomp::BroLvl_omaheach_EntFlagCCB4D8AB(ctx); }
DECOMP_FUNC(00699D30) { decomp::ScrField_CC9734DC_OMAHEACH(ctx); }
DECOMP_FUNC(00699D80) { decomp::BroLvl_omaheach_InitEntKeyFD2768EA(ctx); }
DECOMP_FUNC(00699DC0) { decomp::ScrField_FD2768EA_IsSet_OMAHEACH(ctx); }
DECOMP_FUNC(00699E20) { decomp::BroLvl_omaheach_GetEntKey1B231515(ctx); }
DECOMP_FUNC(00699E50) { decomp::ScrField_662486E7_OMAHEACH(ctx); }
DECOMP_FUNC(00699E90) { decomp::ScrField_0032BC4B_OMAHEACH(ctx); }
DECOMP_FUNC(006B4A50) { decomp::BroLvl_omaheach_GetEntKeyADC025B7(ctx); }
DECOMP_FUNC(006B4A80) { decomp::BroLvl_omaheach_GetEntKey828396C6(ctx); }
DECOMP_FUNC(006B4AB0) { decomp::BroLvl_omaheach_GetEntKey0001CD93(ctx); }
DECOMP_FUNC(006B4AE0) { decomp::BroLvl_omaheach_GetEntKey6C6AD902(ctx); }
DECOMP_FUNC(006B4B10) { decomp::ScrField_6C6AD902_IsDefined_OMAHEACH(ctx); }
DECOMP_FUNC(006B4B80) { decomp::BroLvl_omaheach_GetEntKey5E241A2A(ctx); }
DECOMP_FUNC(006B4BB0) { decomp::ScrField_5E241A2A_IsDefined_OMAHEACH(ctx); }
DECOMP_FUNC(006B4C20) { decomp::BroLvl_omaheach_GetEntKeyCD188953(ctx); }
DECOMP_FUNC(006B4C50) { decomp::ScrField_CD188953_IsDefined_OMAHEACH(ctx); }
DECOMP_FUNC(006C02A0) { decomp::BroLvl_omaheach_GetEntKeyCBA2ABE2(ctx); }
DECOMP_FUNC(006C5E10) { decomp::BroLvl_omaheach_SetLevelTexts(ctx); }
DECOMP_FUNC(006CBAE0) { decomp::BroLvl_omaheach_SetVarAccessors(ctx); }
DECOMP_FUNC(006CC5A0) { decomp::BroLvl_omaheach_Shutdown(ctx); }
DECOMP_FUNC(006D0A40) { decomp::AeThreadFunctor3_ent_b_u_Invoke_OMAHEACH(ctx); }
DECOMP_FUNC(006D0A60) { decomp::AeThreadFunctor4_ent_u_str_u_OMAHEACH_Ctor(ctx); }
DECOMP_FUNC(006D0C80) { decomp::AeThreadFunctor3_ent_str_f_OMAHEACH_Ctor(ctx); }
DECOMP_FUNC(006D0EE0) { decomp::Scr_StartThread_ent_str_str_u_u_OMAHEACH(ctx); }
DECOMP_FUNC(006D0F70) { decomp::Scr_StartThread_ent_str_f_f_OMAHEACH(ctx); }
DECOMP_FUNC(006D1070) { decomp::Scr_StartThread_ent_str_f_f_OMAHEACH_6D1070(ctx); }
DECOMP_FUNC(006D1250) { decomp::Scr_StartThread_ent_str_f_OMAHEACH(ctx); }
DECOMP_FUNC(006D12E0) { decomp::Scr_StartThread_ent_str_str_u_u_OMAHEACH_6D12E0(ctx); }
DECOMP_FUNC(006D1370) { decomp::Scr_StartThread_ent_arrent_vec_i_OMAHEACH(ctx); }
DECOMP_FUNC(006D1400) { decomp::BroLvl_omaheach_Dtor_StringC(ctx); }
DECOMP_FUNC(006D1450) { decomp::AeThreadFunctor_OMAHEACH_DeletingDtor(ctx); }
DECOMP_FUNC(006D1470) { decomp::AeThreadFunctor_OMAHEACH_DeletingDtor_6D1470(ctx); }
DECOMP_FUNC(006D1490) { decomp::BroLvl_omaheach_SetVtable7F48D4(ctx); }
DECOMP_FUNC(006D14A0) { decomp::AeThreadFunctor_OMAHEACH_DeletingDtor_6D14A0(ctx); }
DECOMP_FUNC(006D14C0) { decomp::BroLvl_omaheach_Dtor_String10(ctx); }
DECOMP_FUNC(006D1510) { decomp::AeThreadFunctor_OMAHEACH_DeletingDtor_6D1510(ctx); }
DECOMP_FUNC(006D1590) { decomp::AeThreadFunctor_OMAHEACH_DeletingDtor_6D1590(ctx); }
DECOMP_FUNC(006D15B0) { decomp::BroLvl_omaheach_Dtor_String14(ctx); }
DECOMP_FUNC(006D1600) { decomp::AeThreadFunctor_OMAHEACH_DeletingDtor_6D1600(ctx); }
DECOMP_FUNC(006D1620) { decomp::BroLvl_omaheach_Dtor_String18(ctx); }
DECOMP_FUNC(006D17B0) { decomp::AeThreadFunctor_OMAHEACH_DeletingDtor_6D17B0(ctx); }
DECOMP_FUNC(006D1830) { decomp::AeThreadFunctor_OMAHEACH_DeletingDtor_6D1830(ctx); }
DECOMP_FUNC(006D19F0) { decomp::Scr_StartThread_ent_arrent_str_i_f_f_b_OMAHEACH(ctx); }
DECOMP_FUNC(006D1B20) { decomp::StaticHashMap_921FAC_CreateOrDestroy_OMAHEACH(ctx); }
DECOMP_FUNC(006D1BD0) { decomp::StaticHashMap_921FB0_CreateOrDestroy_OMAHEACH(ctx); }
DECOMP_FUNC(006D1C80) { decomp::StaticHashMap_921FB4_CreateOrDestroy_OMAHEACH(ctx); }
DECOMP_FUNC(006D1D30) { decomp::StaticHashMap_921FB8_CreateOrDestroy_OMAHEACH(ctx); }
DECOMP_FUNC(006D1DE0) { decomp::StaticHashMap_921FBC_CreateOrDestroy_OMAHEACH(ctx); }
DECOMP_FUNC(006D1E90) { decomp::StaticHashMap_921FC0_CreateOrDestroy_OMAHEACH(ctx); }
DECOMP_FUNC(006D1F40) { decomp::StaticHashMap_921FC4_CreateOrDestroy_OMAHEACH(ctx); }
DECOMP_FUNC(006D1FF0) { decomp::StaticHashMap_921FC8_CreateOrDestroy_OMAHEACH(ctx); }
DECOMP_FUNC(006D20A0) { decomp::StaticHashMap_00921FAC_SetString_OMAHEACH(ctx); }
DECOMP_FUNC(006D2160) { decomp::StaticHashMap_00921FAC_Get_OMAHEACH(ctx); }
DECOMP_FUNC(006D2200) { decomp::BroLvl_omaheach_VarsA_Set(ctx); }
DECOMP_FUNC(006D2240) { decomp::BroLvl_omaheach_VarsA_Get(ctx); }
DECOMP_FUNC(006D2270) { decomp::BroLvl_omaheach_VarsB_SetFloat(ctx); }
DECOMP_FUNC(006D22C0) { decomp::BroLvl_omaheach_VarsB_GetFloat(ctx); }
DECOMP_FUNC(006D22F0) { decomp::BroLvl_omaheach_VarsA_Set_6D22F0(ctx); }
DECOMP_FUNC(006D2330) { decomp::BroLvl_omaheach_VarsC_Get(ctx); }
DECOMP_FUNC(006D2360) { decomp::StaticHashMap_00921FBC_SetString_OMAHEACH(ctx); }
DECOMP_FUNC(006D2420) { decomp::StaticHashMap_00921FBC_Get_OMAHEACH(ctx); }
DECOMP_FUNC(006D24C0) { decomp::BroLvl_omaheach_VarsA_Set_6D24C0(ctx); }
DECOMP_FUNC(006D2500) { decomp::BroLvl_omaheach_VarsA_Get_6D2500(ctx); }
DECOMP_FUNC(006D2530) { decomp::BroLvl_omaheach_VarsB_SetFloat_6D2530(ctx); }
DECOMP_FUNC(006D2580) { decomp::BroLvl_omaheach_VarsB_GetFloat_6D2580(ctx); }
DECOMP_FUNC(006D25B0) { decomp::BroLvl_omaheach_VarsA_Set_6D25B0(ctx); }
DECOMP_FUNC(006D25F0) { decomp::BroLvl_omaheach_VarsC_Get_6D25F0(ctx); }
DECOMP_FUNC(006D2620) { decomp::StaticHashMap_921FCC_CreateOrDestroy_OMAHEACH(ctx); }
DECOMP_FUNC(006D26D0) { decomp::StaticHashMap_921FD0_CreateOrDestroy_OMAHEACH(ctx); }
DECOMP_FUNC(006D2780) { decomp::StaticHashMap_921FD4_CreateOrDestroy_OMAHEACH(ctx); }
DECOMP_FUNC(006D2830) { decomp::StaticHashMap_921FD8_CreateOrDestroy_OMAHEACH(ctx); }
