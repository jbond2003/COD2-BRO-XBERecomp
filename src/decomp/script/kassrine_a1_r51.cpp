// script / KASSRINE mission section, agent 1 round 51: the kassrine level script's functions whose code is the same, instruction
// for instruction, as a PROLOGUE or ORAN function decompiled in rounds 38-48 (only the addresses differ: the section's own
// callees, globals, keys and vtables), drafted by tools/decomp/draft.py and reviewed against the game's listing (each
// line keeps the instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kassrine_Nop_531240 (00531240): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kassrine_Nop_531240(X86Context& c) {
    return Ret(c);  // 00531240 ret
}

// BroLvl_kassrine_Nop_531250 (00531250): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kassrine_Nop_531250(X86Context& c) {
    return Ret(c);  // 00531250 ret
}

// BroLvl_kassrine_LevelApi_Empty74 (00531560): the level callback at +0x74: a tail jump to BroScr_EmptyFunc_77 (0x124AA0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_kassrine_LevelApi_Empty74(X86Context& c) {
    return Jump(c, 0x00124AA0);  // 00531560 jmp 0x00124AA0
}

// BroLvl_kassrine_LevelApi_Empty74_531570 (00531570): the level callback at +0x74: a tail jump to 0x124BC0 (0x124BC0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_kassrine_LevelApi_Empty74_531570(X86Context& c) {
    return Jump(c, 0x00124BC0);  // 00531570 jmp 0x00124BC0
}

// BroLvl_kassrine_LevelApi_BothTrue (00531580): the level callback at +0x5C: BroScr_ReturnTrue_2 (0x124BD0) called twice, al 1 when the second answers true (its low byte not 0), else 0 (the same code as BroLvl_prologue_LevelApi_BothTrue, 0x0041B890, of PROLOGUE)
void BroLvl_kassrine_LevelApi_BothTrue(X86Context& c) {
    CallAt(c, 0x00124BD0, 0x00531585);  // 00531580 call 0x00124BD0
    CallAt(c, 0x00124BD0, 0x0053158A);  // 00531585 call 0x00124BD0
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 0053158C setnz al
    return Ret(c);  // 0053158F ret
}

// BroLvl_kassrine_Nop_531630 (00531630): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kassrine_Nop_531630(X86Context& c) {
    return Ret(c);  // 00531630 ret
}

// BroLvl_kassrine_Nop_531640 (00531640): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kassrine_Nop_531640(X86Context& c) {
    return Ret(c);  // 00531640 ret
}

// BroLvl_kassrine_Nop_531650 (00531650): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kassrine_Nop_531650(X86Context& c) {
    return Ret(c);  // 00531650 ret
}

// ScrField_3A6C2307_KASSRINE (00537580): (ent) key 0x3A6C2307 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_3A6C2307_KASSRINE(X86Context& c) {
    Push(c, c.ecx);  // 00537580 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00537581 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00537585 push esi
    Push(c, c.eax);  // 00537586 push eax
    CallAt(c, 0x0011DB20, 0x0053758C);  // 00537587 call 0x0011DB20
    c.esi = c.eax;  // 0053758C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0053758E add esp, 0x04
    if (c.esi == 0) {  // 00537593 jnz 0x0053759A
        c.esi = 0x922E94u;  // 00537595 mov esi, 0x922E94
    }
    Push(c, 0x3A6C2307u);  // 0053759A push 0x3A6C2307
    c.ecx = c.esi;  // 0053759F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005375A6);  // 005375A1 call 0x0011DB70
    if (c.eax == 0) {  // 005375A8 jnz 0x005375C5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005375AA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 005375B0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 005375B4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 005375B8 push edx
        Push(c, 0x3A6C2307u);  // 005375B9 push 0x3A6C2307
        c.ecx = c.esi;  // 005375BE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005375C5);  // 005375C0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 005375C5 pop esi
    c.ecx = Pop(c);  // 005375C6 pop ecx
    return Ret(c);  // 005375C7 ret
}

// BroLvl_kassrine_GetEntKey31A2EBC9 (005375D0): (ent) the value of key 0x31A2EBC9 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_kassrine_GetEntKey31A2EBC9(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 005375D0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 005375D4 push eax
    CallAt(c, 0x0011DB20, 0x005375DA);  // 005375D5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005375DA add esp, 0x04
    if (c.eax == 0) {  // 005375DF jnz 0x005375E6
        c.eax = 0x922E94u;  // 005375E1 mov eax, 0x922E94
    }
    Push(c, 0x31A2EBC9u);  // 005375E6 push 0x31A2EBC9
    c.ecx = c.eax;  // 005375EB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005375F2);  // 005375ED call 0x00458DA0
    return Ret(c);  // 005375F2 ret
}

// ScrField_B9CA76FB_KASSRINE (00537600): (ent) key 0xB9CA76FB of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_B9CA76FB_KASSRINE(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00537600 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00537604 push esi
    Push(c, c.eax);  // 00537605 push eax
    CallAt(c, 0x0011DB20, 0x0053760B);  // 00537606 call 0x0011DB20
    c.esi = c.eax;  // 0053760B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0053760D add esp, 0x04
    if (c.esi == 0) {  // 00537612 jnz 0x00537619
        c.esi = 0x922E94u;  // 00537614 mov esi, 0x922E94
    }
    Push(c, 0xB9CA76FBu);  // 00537619 push 0xB9CA76FB
    c.ecx = c.esi;  // 0053761E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00537625);  // 00537620 call 0x0011DB70
    if (c.eax == 0) {  // 00537627 jnz 0x0053763B
        c.eax = R32(0x922EC0u);  // 00537629 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0053762E push eax
        Push(c, 0xB9CA76FBu);  // 0053762F push 0xB9CA76FB
        c.ecx = c.esi;  // 00537634 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0053763B);  // 00537636 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0053763B pop esi
    return Ret(c);  // 0053763C ret
}

// ScrField_5597AE36_KASSRINE (00537640): (ent) key 0x5597AE36 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_5597AE36_KASSRINE(X86Context& c) {
    Push(c, c.ecx);  // 00537640 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00537641 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00537645 push esi
    Push(c, c.eax);  // 00537646 push eax
    CallAt(c, 0x0011DB20, 0x0053764C);  // 00537647 call 0x0011DB20
    c.esi = c.eax;  // 0053764C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0053764E add esp, 0x04
    if (c.esi == 0) {  // 00537653 jnz 0x0053765A
        c.esi = 0x922E94u;  // 00537655 mov esi, 0x922E94
    }
    Push(c, 0x5597AE36u);  // 0053765A push 0x5597AE36
    c.ecx = c.esi;  // 0053765F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00537666);  // 00537661 call 0x0011DB70
    if (c.eax == 0) {  // 00537668 jnz 0x00537685
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0053766A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00537670 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00537674 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00537678 push edx
        Push(c, 0x5597AE36u);  // 00537679 push 0x5597AE36
        c.ecx = c.esi;  // 0053767E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00537685);  // 00537680 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00537685 pop esi
    c.ecx = Pop(c);  // 00537686 pop ecx
    return Ret(c);  // 00537687 ret
}

// ScrField_62B73B4D_KASSRINE (00537690): (ent) key 0x62B73B4D of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_62B73B4D_KASSRINE(X86Context& c) {
    Push(c, c.ecx);  // 00537690 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00537691 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00537695 push esi
    Push(c, c.eax);  // 00537696 push eax
    CallAt(c, 0x0011DB20, 0x0053769C);  // 00537697 call 0x0011DB20
    c.esi = c.eax;  // 0053769C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0053769E add esp, 0x04
    if (c.esi == 0) {  // 005376A3 jnz 0x005376AA
        c.esi = 0x922E94u;  // 005376A5 mov esi, 0x922E94
    }
    Push(c, 0x62B73B4Du);  // 005376AA push 0x62B73B4D
    c.ecx = c.esi;  // 005376AF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005376B6);  // 005376B1 call 0x0011DB70
    if (c.eax == 0) {  // 005376B8 jnz 0x005376D5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005376BA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 005376C0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 005376C4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 005376C8 push edx
        Push(c, 0x62B73B4Du);  // 005376C9 push 0x62B73B4D
        c.ecx = c.esi;  // 005376CE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005376D5);  // 005376D0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 005376D5 pop esi
    c.ecx = Pop(c);  // 005376D6 pop ecx
    return Ret(c);  // 005376D7 ret
}

// ScrField_4A61E3FB_KASSRINE (005376E0): (ent) key 0x4A61E3FB of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_4A61E3FB_KASSRINE(X86Context& c) {
    Push(c, c.ecx);  // 005376E0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 005376E1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 005376E5 push esi
    Push(c, c.eax);  // 005376E6 push eax
    CallAt(c, 0x0011DB20, 0x005376EC);  // 005376E7 call 0x0011DB20
    c.esi = c.eax;  // 005376EC mov esi, eax
    c.esp = c.esp + 0x4u;  // 005376EE add esp, 0x04
    if (c.esi == 0) {  // 005376F3 jnz 0x005376FA
        c.esi = 0x922E94u;  // 005376F5 mov esi, 0x922E94
    }
    Push(c, 0x4A61E3FBu);  // 005376FA push 0x4A61E3FB
    c.ecx = c.esi;  // 005376FF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00537706);  // 00537701 call 0x0011DB70
    if (c.eax == 0) {  // 00537708 jnz 0x00537725
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0053770A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00537710 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00537714 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00537718 push edx
        Push(c, 0x4A61E3FBu);  // 00537719 push 0x4A61E3FB
        c.ecx = c.esi;  // 0053771E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00537725);  // 00537720 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00537725 pop esi
    c.ecx = Pop(c);  // 00537726 pop ecx
    return Ret(c);  // 00537727 ret
}

// ScrField_F928FA88_KASSRINE (00537730): (ent) key 0xF928FA88 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_F928FA88_KASSRINE(X86Context& c) {
    Push(c, c.ecx);  // 00537730 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00537731 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00537735 push esi
    Push(c, c.eax);  // 00537736 push eax
    CallAt(c, 0x0011DB20, 0x0053773C);  // 00537737 call 0x0011DB20
    c.esi = c.eax;  // 0053773C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0053773E add esp, 0x04
    if (c.esi == 0) {  // 00537743 jnz 0x0053774A
        c.esi = 0x922E94u;  // 00537745 mov esi, 0x922E94
    }
    Push(c, 0xF928FA88u);  // 0053774A push 0xF928FA88
    c.ecx = c.esi;  // 0053774F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00537756);  // 00537751 call 0x0011DB70
    if (c.eax == 0) {  // 00537758 jnz 0x00537775
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0053775A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00537760 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00537764 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00537768 push edx
        Push(c, 0xF928FA88u);  // 00537769 push 0xF928FA88
        c.ecx = c.esi;  // 0053776E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00537775);  // 00537770 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00537775 pop esi
    c.ecx = Pop(c);  // 00537776 pop ecx
    return Ret(c);  // 00537777 ret
}

// ScrField_A1635522_KASSRINE (00537780): (ent) key 0xA1635522 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_A1635522_KASSRINE(X86Context& c) {
    Push(c, c.ecx);  // 00537780 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00537781 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00537785 push esi
    Push(c, c.eax);  // 00537786 push eax
    CallAt(c, 0x0011DB20, 0x0053778C);  // 00537787 call 0x0011DB20
    c.esi = c.eax;  // 0053778C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0053778E add esp, 0x04
    if (c.esi == 0) {  // 00537793 jnz 0x0053779A
        c.esi = 0x922E94u;  // 00537795 mov esi, 0x922E94
    }
    Push(c, 0xA1635522u);  // 0053779A push 0xA1635522
    c.ecx = c.esi;  // 0053779F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005377A6);  // 005377A1 call 0x0011DB70
    if (c.eax == 0) {  // 005377A8 jnz 0x005377C5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005377AA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 005377B0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 005377B4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 005377B8 push edx
        Push(c, 0xA1635522u);  // 005377B9 push 0xA1635522
        c.ecx = c.esi;  // 005377BE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005377C5);  // 005377C0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 005377C5 pop esi
    c.ecx = Pop(c);  // 005377C6 pop ecx
    return Ret(c);  // 005377C7 ret
}

// ScrField_744FCCC2_KASSRINE (005377D0): (ent) key 0x744FCCC2 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_744FCCC2_KASSRINE(X86Context& c) {
    Push(c, c.ecx);  // 005377D0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 005377D1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 005377D5 push esi
    Push(c, c.eax);  // 005377D6 push eax
    CallAt(c, 0x0011DB20, 0x005377DC);  // 005377D7 call 0x0011DB20
    c.esi = c.eax;  // 005377DC mov esi, eax
    c.esp = c.esp + 0x4u;  // 005377DE add esp, 0x04
    if (c.esi == 0) {  // 005377E3 jnz 0x005377EA
        c.esi = 0x922E94u;  // 005377E5 mov esi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 005377EA push 0x744FCCC2
    c.ecx = c.esi;  // 005377EF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005377F6);  // 005377F1 call 0x0011DB70
    if (c.eax == 0) {  // 005377F8 jnz 0x00537815
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005377FA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00537800 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00537804 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00537808 push edx
        Push(c, 0x744FCCC2u);  // 00537809 push 0x744FCCC2
        c.ecx = c.esi;  // 0053780E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00537815);  // 00537810 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00537815 pop esi
    c.ecx = Pop(c);  // 00537816 pop ecx
    return Ret(c);  // 00537817 ret
}

// ScrField_D863C775_KASSRINE (00537820): (ent) key 0xD863C775 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_D863C775_KASSRINE(X86Context& c) {
    Push(c, c.ecx);  // 00537820 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00537821 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00537825 push esi
    Push(c, c.eax);  // 00537826 push eax
    CallAt(c, 0x0011DB20, 0x0053782C);  // 00537827 call 0x0011DB20
    c.esi = c.eax;  // 0053782C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0053782E add esp, 0x04
    if (c.esi == 0) {  // 00537833 jnz 0x0053783A
        c.esi = 0x922E94u;  // 00537835 mov esi, 0x922E94
    }
    Push(c, 0xD863C775u);  // 0053783A push 0xD863C775
    c.ecx = c.esi;  // 0053783F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00537846);  // 00537841 call 0x0011DB70
    if (c.eax == 0) {  // 00537848 jnz 0x00537865
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0053784A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00537850 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00537854 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00537858 push edx
        Push(c, 0xD863C775u);  // 00537859 push 0xD863C775
        c.ecx = c.esi;  // 0053785E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00537865);  // 00537860 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00537865 pop esi
    c.ecx = Pop(c);  // 00537866 pop ecx
    return Ret(c);  // 00537867 ret
}

// ScrField_9E1842AD_KASSRINE (00537870): (ent) key 0x9E1842AD of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_9E1842AD_KASSRINE(X86Context& c) {
    Push(c, c.ecx);  // 00537870 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00537871 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00537875 push esi
    Push(c, c.eax);  // 00537876 push eax
    CallAt(c, 0x0011DB20, 0x0053787C);  // 00537877 call 0x0011DB20
    c.esi = c.eax;  // 0053787C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0053787E add esp, 0x04
    if (c.esi == 0) {  // 00537883 jnz 0x0053788A
        c.esi = 0x922E94u;  // 00537885 mov esi, 0x922E94
    }
    Push(c, 0x9E1842ADu);  // 0053788A push 0x9E1842AD
    c.ecx = c.esi;  // 0053788F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00537896);  // 00537891 call 0x0011DB70
    if (c.eax == 0) {  // 00537898 jnz 0x005378B5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0053789A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 005378A0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 005378A4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 005378A8 push edx
        Push(c, 0x9E1842ADu);  // 005378A9 push 0x9E1842AD
        c.ecx = c.esi;  // 005378AE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005378B5);  // 005378B0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 005378B5 pop esi
    c.ecx = Pop(c);  // 005378B6 pop ecx
    return Ret(c);  // 005378B7 ret
}

// BroLvl_kassrine_LevelApi_AnimHandle (005378C0): the level callback at +0x58: (a, hi, b, lo) the function at 0x537450 with (a, b, 0, hi << 16 + lo); returns what that returns (the same code as BroLvl_prologue_LevelApi_AnimHandle, 0x0041B9B0, of PROLOGUE)
void BroLvl_kassrine_LevelApi_AnimHandle(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 005378C0 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x10u);  // 005378C4 mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 005378C8 mov ecx, [esp+0x0C]
    c.eax = c.eax << 16u;  // 005378CC shl eax, 0x10
    c.eax = c.eax + c.edx;  // 005378CF add eax, edx
    c.edx = R32(c.esp + 0x4u);  // 005378D1 mov edx, [esp+0x04]
    Push(c, c.eax);  // 005378D5 push eax
    Push(c, 0x0u);  // 005378D6 push 0x00
    Push(c, c.ecx);  // 005378D8 push ecx
    Push(c, c.edx);  // 005378D9 push edx
    CallAt(c, 0x00537450, 0x005378DF);  // 005378DA call 0x00537450
    c.esp = c.esp + 0x10u;  // 005378DF add esp, 0x10
    return Ret(c);  // 005378E2 ret
}

// BroLvl_kassrine_SetVarAccessors (00554370): (table) the level variable accessors put in the table's slots +0x14 to +0x50 (0x566440 to 0x566990) (the same code as BroLvl_prologue_SetVarAccessors, 0x004533D0, of PROLOGUE)
void BroLvl_kassrine_SetVarAccessors(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00554370 mov eax, [esp+0x04]
    W32(c.eax + 0x14u, 0x566440u);  // 00554374 mov dword ptr [eax+0x14], 0x566440
    W32(c.eax + 0x18u, 0x566500u);  // 0055437B mov dword ptr [eax+0x18], 0x566500
    W32(c.eax + 0x1Cu, 0x5665A0u);  // 00554382 mov dword ptr [eax+0x1C], 0x5665A0
    W32(c.eax + 0x20u, 0x5665E0u);  // 00554389 mov dword ptr [eax+0x20], 0x5665E0
    W32(c.eax + 0x24u, 0x566610u);  // 00554390 mov dword ptr [eax+0x24], 0x566610
    W32(c.eax + 0x28u, 0x566660u);  // 00554397 mov dword ptr [eax+0x28], 0x566660
    W32(c.eax + 0x2Cu, 0x566690u);  // 0055439E mov dword ptr [eax+0x2C], 0x566690
    W32(c.eax + 0x30u, 0x5666D0u);  // 005543A5 mov dword ptr [eax+0x30], 0x5666D0
    W32(c.eax + 0x34u, 0x566700u);  // 005543AC mov dword ptr [eax+0x34], 0x566700
    W32(c.eax + 0x38u, 0x5667C0u);  // 005543B3 mov dword ptr [eax+0x38], 0x5667C0
    W32(c.eax + 0x3Cu, 0x566860u);  // 005543BA mov dword ptr [eax+0x3C], 0x566860
    W32(c.eax + 0x40u, 0x5668A0u);  // 005543C1 mov dword ptr [eax+0x40], 0x5668A0
    W32(c.eax + 0x44u, 0x5668D0u);  // 005543C8 mov dword ptr [eax+0x44], 0x5668D0
    W32(c.eax + 0x48u, 0x566920u);  // 005543CF mov dword ptr [eax+0x48], 0x566920
    W32(c.eax + 0x4Cu, 0x566950u);  // 005543D6 mov dword ptr [eax+0x4C], 0x566950
    W32(c.eax + 0x50u, 0x566990u);  // 005543DD mov dword ptr [eax+0x50], 0x566990
    return Ret(c);  // 005543E4 ret
}

// BroLvl_kassrine_Shutdown (005545F0): the objects at 0x921E0C and 0x921E10, when there are any, deleted (their deleting destructor, flag 1); the words 0x921E04, 0x921E08, 0x921E0C, 0x921E10, 0x922EE0, 0x922EE4, 0x922EF8 and 0x922EFC cleared; the twelve static hash maps destroyed (the section's StaticHashMap_..._CreateOrDestroy_KASSRINE functions with 1) (the same code as BroLvl_oran_Shutdown, 0x004A6E10, of ORAN)
void BroLvl_kassrine_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x921E0Cu);  // 005545F0 mov ecx, [0x00921E0C]
    Push(c, c.esi);  // 005545F6 push esi
    c.esi = 0u;  // 005545F7 xor esi, esi
    if (c.ecx != c.esi) {  // 005545FB jz 0x00554603
        c.eax = R32(c.ecx);  // 005545FD mov eax, [ecx]
        Push(c, 0x1u);  // 005545FF push 0x01
        CallAt(c, R32(c.eax), 0x00554603);  // 00554601 call [eax]
    }
    c.ecx = R32(0x921E10u);  // 00554603 mov ecx, [0x00921E10]
    ua = c.ecx; ub = c.esi;
    W32(0x921E0Cu, c.esi);  // 0055460B mov [0x00921E0C], esi
    W32(0x921E04u, c.esi);  // 00554611 mov [0x00921E04], esi
    W32(0x922EF8u, c.esi);  // 00554617 mov [0x00922EF8], esi
    W32(0x922EE0u, c.esi);  // 0055461D mov [0x00922EE0], esi
    if (ua != ub) {  // 00554623 jz 0x0055462B
        c.edx = R32(c.ecx);  // 00554625 mov edx, [ecx]
        Push(c, 0x1u);  // 00554627 push 0x01
        CallAt(c, R32(c.edx), 0x0055462B);  // 00554629 call [edx]
    }
    Push(c, 0x1u);  // 0055462B push 0x01
    W32(0x921E10u, c.esi);  // 0055462D mov [0x00921E10], esi
    W32(0x921E08u, c.esi);  // 00554633 mov [0x00921E08], esi
    W32(0x922EFCu, c.esi);  // 00554639 mov [0x00922EFC], esi
    W32(0x922EE4u, c.esi);  // 0055463F mov [0x00922EE4], esi
    CallAt(c, 0x00565EC0, 0x0055464A);  // 00554645 call 0x00565EC0
    Push(c, 0x1u);  // 0055464A push 0x01
    CallAt(c, 0x005669C0, 0x00554651);  // 0055464C call 0x005669C0
    Push(c, 0x1u);  // 00554651 push 0x01
    CallAt(c, 0x00566A70, 0x00554658);  // 00554653 call 0x00566A70
    Push(c, 0x1u);  // 00554658 push 0x01
    CallAt(c, 0x00565F70, 0x0055465F);  // 0055465A call 0x00565F70
    Push(c, 0x1u);  // 0055465F push 0x01
    CallAt(c, 0x00566020, 0x00554666);  // 00554661 call 0x00566020
    Push(c, 0x1u);  // 00554666 push 0x01
    CallAt(c, 0x005660D0, 0x0055466D);  // 00554668 call 0x005660D0
    Push(c, 0x1u);  // 0055466D push 0x01
    CallAt(c, 0x00566180, 0x00554674);  // 0055466F call 0x00566180
    Push(c, 0x1u);  // 00554674 push 0x01
    CallAt(c, 0x00566B20, 0x0055467B);  // 00554676 call 0x00566B20
    Push(c, 0x1u);  // 0055467B push 0x01
    CallAt(c, 0x00566230, 0x00554682);  // 0055467D call 0x00566230
    Push(c, 0x1u);  // 00554682 push 0x01
    CallAt(c, 0x00566BD0, 0x00554689);  // 00554684 call 0x00566BD0
    Push(c, 0x1u);  // 00554689 push 0x01
    CallAt(c, 0x005662E0, 0x00554690);  // 0055468B call 0x005662E0
    Push(c, 0x1u);  // 00554690 push 0x01
    CallAt(c, 0x00566390, 0x00554697);  // 00554692 call 0x00566390
    c.esp = c.esp + 0x30u;  // 00554697 add esp, 0x30
    c.esi = Pop(c);  // 0055469A pop esi
    return Ret(c);  // 0055469B ret
}

// BroLvl_kassrine_StartThread5622D0 (005630C0): a thread of 0x5622D0 on the level object's (0x921E04) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kassrine_StartThread5622D0(X86Context& c) {
    c.eax = R32(0x921E04u);  // 005630C0 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 005630C7 jz 0x005630CE
        c.eax = c.eax + 0x4u;  // 005630C9 add eax, 0x04
        goto loc_005630D0;  // 005630CC jmp 0x005630D0
    }
    c.eax = 0u;  // 005630CE xor eax, eax
loc_005630D0:
    c.eax = R32(c.eax);  // 005630D0 mov eax, [eax]
    Push(c, c.ecx);  // 005630D2 push ecx
    c.ecx = c.esp;  // 005630D3 mov ecx, esp
    Push(c, 0x5622D0u);  // 005630D5 push 0x5622D0
    Push(c, 0x0u);  // 005630DA push 0x00
    Push(c, 0x0u);  // 005630DC push 0x00
    Push(c, 0x0u);  // 005630DE push 0x00
    Push(c, 0x0u);  // 005630E0 push 0x00
    W32(c.ecx, c.eax);  // 005630E2 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x005630E9);  // 005630E4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005630E9 add esp, 0x18
    return Ret(c);  // 005630EC ret
}

// AeThreadFunctor3_ent_i_f_Invoke_KASSRINE (00564DF0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor3_ent_i_f_Invoke, 0x00459290, of PROLOGUE)
void AeThreadFunctor3_ent_i_f_Invoke_KASSRINE(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 00564DF0 mov eax, [ecx+0x10]
    c.edx = R32(c.ecx + 0xCu);  // 00564DF3 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 00564DF6 push eax
    Push(c, c.edx);  // 00564DF7 push edx
    c.edx = R32(c.ecx + 0x8u);  // 00564DF8 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 00564DFB push ecx
    c.eax = c.esp;  // 00564DFC mov eax, esp
    W32(c.eax, c.edx);  // 00564DFE mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00564E03);  // 00564E00 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 00564E03 add esp, 0x0C
    return Ret(c);  // 00564E06 ret
}

// AeThreadFunctor3_ent_pathnode_b_Invoke_KASSRINE (00564E10): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor3_ent_pathnode_b_Invoke, 0x00459CA0, of PROLOGUE)
void AeThreadFunctor3_ent_pathnode_b_Invoke_KASSRINE(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 00564E10 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 00564E13 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x10u)));  // 00564E15 mov al, byte ptr [ecx+0x10]
    Push(c, c.eax);  // 00564E18 push eax
    Push(c, c.edx);  // 00564E19 push edx
    c.edx = R32(c.ecx + 0x8u);  // 00564E1A mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 00564E1D push ecx
    c.eax = c.esp;  // 00564E1E mov eax, esp
    W32(c.eax, c.edx);  // 00564E20 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00564E25);  // 00564E22 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 00564E25 add esp, 0x0C
    return Ret(c);  // 00564E28 ret
}

// AeThreadFunctor4_ent_i_f_f_Invoke_KASSRINE (00564E30): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor4_ent_i_f_f_Invoke, 0x00459C60, of PROLOGUE)
void AeThreadFunctor4_ent_i_f_f_Invoke_KASSRINE(X86Context& c) {
    c.eax = R32(c.ecx + 0x14u);  // 00564E30 mov eax, [ecx+0x14]
    c.edx = R32(c.ecx + 0x10u);  // 00564E33 mov edx, [ecx+0x10]
    Push(c, c.eax);  // 00564E36 push eax
    c.eax = R32(c.ecx + 0xCu);  // 00564E37 mov eax, [ecx+0x0C]
    Push(c, c.edx);  // 00564E3A push edx
    c.edx = R32(c.ecx + 0x8u);  // 00564E3B mov edx, [ecx+0x08]
    Push(c, c.eax);  // 00564E3E push eax
    Push(c, c.ecx);  // 00564E3F push ecx
    c.eax = c.esp;  // 00564E40 mov eax, esp
    W32(c.eax, c.edx);  // 00564E42 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00564E47);  // 00564E44 call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 00564E47 add esp, 0x10
    return Ret(c);  // 00564E4A ret
}

// AeThreadFunctor3_ent_ent_str_KASSRINE_Ctor (00564F00): (ecx functor; the thread's arguments; ret 0x10) a script thread functor made: vtable 0x8023F8, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor (the same code as AeThreadFunctor3_ent_ent_str_PROLOGUE_Ctor, 0x00459B70, of PROLOGUE)
void AeThreadFunctor3_ent_ent_str_KASSRINE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00564F00 push 0xFFFFFFFF
    Push(c, 0x34BEE8u);  // 00564F02 push 0x34BEE8
    c.eax = R32(c.fs_base);  // 00564F07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00564F0D push eax
    W32(c.fs_base, c.esp);  // 00564F0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00564F15 push ecx
    Push(c, c.esi);  // 00564F16 push esi
    c.esi = c.ecx;  // 00564F17 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00564F19 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 00564F1D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00564F21 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00564F25 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00564F28 mov eax, [esp+0x20]
    W32(c.esi, 0x8023F8u);  // 00564F2C mov dword ptr [esi], 0x8023F8
    c.edx = R32(c.ecx);  // 00564F32 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 00564F34 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 00564F37 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 00564F39 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 00564F3D mov [esi+0x0C], ecx
    Push(c, c.edx);  // 00564F40 push edx
    c.ecx = c.esi + 0x10u;  // 00564F41 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 00564F44 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x00564F51);  // 00564F4C call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 00564F51 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00564F55 mov eax, esi
    c.esi = Pop(c);  // 00564F57 pop esi
    W32(c.fs_base, c.ecx);  // 00564F58 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00564F5F add esp, 0x10
    return Ret(c, 0x10);  // 00564F62 ret 0x10
}

// AeThreadFunctor3_ent_u_str_Invoke_KASSRINE (00564F70): runs a script functor (entity, word, string): its function (+4) called with copies of its arguments, the string (+0x10) copied (ScriptString_Copy) (the same code as AeThreadFunctor3_ent_u_str_Invoke_ORAN, 0x004B00A0, of ORAN)
void AeThreadFunctor3_ent_u_str_Invoke_KASSRINE(X86Context& c) {
    Push(c, c.ecx);  // 00564F70 push ecx
    Push(c, c.esi);  // 00564F71 push esi
    c.esi = c.ecx;  // 00564F72 mov esi, ecx
    Push(c, c.ecx);  // 00564F74 push ecx
    c.eax = c.esi + 0x10u;  // 00564F75 lea eax, [esi+0x10]
    c.ecx = c.esp;  // 00564F78 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00564F7A mov [esp+0x08], esp
    Push(c, c.eax);  // 00564F7E push eax
    CallAt(c, 0x0011D5E0, 0x00564F84);  // 00564F7F call 0x0011D5E0
    c.ecx = R32(c.esi + 0xCu);  // 00564F84 mov ecx, [esi+0x0C]
    c.edx = R32(c.esi + 0x8u);  // 00564F87 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 00564F8A push ecx
    Push(c, c.ecx);  // 00564F8B push ecx
    c.eax = c.esp;  // 00564F8C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00564F8E mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00564F92 mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x00564F97);  // 00564F94 call [esi+0x04]
    c.esp = c.esp + 0xCu;  // 00564F97 add esp, 0x0C
    c.esi = Pop(c);  // 00564F9A pop esi
    c.ecx = Pop(c);  // 00564F9B pop ecx
    return Ret(c);  // 00564F9C ret
}

// AeThreadFunctor4_ent_u_str_u_KASSRINE_Ctor (00565160): constructs a script functor (entity, word, string, word): vtable 0x80241C, the function and arguments stored, the string copied (ScriptString_Copy) (ret 0x14) (the same code as AeThreadFunctor4_ent_u_str_u_ORAN_Ctor, 0x004AFC10, of ORAN)
void AeThreadFunctor4_ent_u_str_u_KASSRINE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00565160 push 0xFFFFFFFF
    Push(c, 0x34BEE8u);  // 00565162 push 0x34BEE8
    c.eax = R32(c.fs_base);  // 00565167 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056516D push eax
    W32(c.fs_base, c.esp);  // 0056516E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00565175 push ecx
    Push(c, c.esi);  // 00565176 push esi
    c.esi = c.ecx;  // 00565177 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00565179 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0056517D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00565181 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00565185 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00565188 mov eax, [esp+0x20]
    W32(c.esi, 0x80241Cu);  // 0056518C mov dword ptr [esi], 0x80241C
    c.edx = R32(c.ecx);  // 00565192 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 00565194 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 00565197 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 00565199 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0056519D mov [esi+0x0C], ecx
    Push(c, c.edx);  // 005651A0 push edx
    c.ecx = c.esi + 0x10u;  // 005651A1 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 005651A4 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x005651B1);  // 005651AC call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 005651B1 mov eax, [esp+0x28]
    c.ecx = R32(c.eax);  // 005651B5 mov ecx, [eax]
    W32(c.esi + 0x14u, c.ecx);  // 005651B7 mov [esi+0x14], ecx
    c.ecx = R32(c.esp + 0x8u);  // 005651BA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 005651BE mov eax, esi
    c.esi = Pop(c);  // 005651C0 pop esi
    W32(c.fs_base, c.ecx);  // 005651C1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005651C8 add esp, 0x10
    return Ret(c, 0x14);  // 005651CB ret 0x14
}

// AeThreadFunctor4_ent_i_i_b_Invoke_KASSRINE (00565210): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor4_ent_i_i_b_Invoke, 0x00459420, of PROLOGUE)
void AeThreadFunctor4_ent_i_i_b_Invoke_KASSRINE(X86Context& c) {
    c.edx = R32(c.ecx + 0x10u);  // 00565210 mov edx, [ecx+0x10]
    c.eax = 0u;  // 00565213 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x14u)));  // 00565215 mov al, byte ptr [ecx+0x14]
    Push(c, c.eax);  // 00565218 push eax
    c.eax = R32(c.ecx + 0xCu);  // 00565219 mov eax, [ecx+0x0C]
    Push(c, c.edx);  // 0056521C push edx
    c.edx = R32(c.ecx + 0x8u);  // 0056521D mov edx, [ecx+0x08]
    Push(c, c.eax);  // 00565220 push eax
    Push(c, c.ecx);  // 00565221 push ecx
    c.eax = c.esp;  // 00565222 mov eax, esp
    W32(c.eax, c.edx);  // 00565224 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00565229);  // 00565226 call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 00565229 add esp, 0x10
    return Ret(c);  // 0056522C ret
}

// Scr_StartThread_ent_str_f_f_KASSRINE (00565250): (ent, body, arguments...) a thread functor (vtable 0x8023B0, built by 0x564D40) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00565250 push 0xFFFFFFFF
    Push(c, 0x34BF4Bu);  // 00565252 push 0x34BF4B
    c.eax = R32(c.fs_base);  // 00565257 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056525D push eax
    W32(c.fs_base, c.esp);  // 0056525E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00565265 push ecx
    Push(c, 0x18u);  // 00565266 push 0x18
    CallAt(c, R32(0x922928u), 0x0056526E);  // 00565268 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0056526E add esp, 0x04
    W32(c.esp, c.eax);  // 00565271 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00565276 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0056527E jz 0x005652A2
        c.ecx = R32(c.esp + 0x34u);  // 00565280 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 00565284 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 00565288 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 00565289 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0056528D push edx
        Push(c, c.ecx);  // 0056528E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0056528F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 00565293 lea edx, [esp+0x34]
        Push(c, c.edx);  // 00565297 push edx
        Push(c, c.ecx);  // 00565298 push ecx
        c.ecx = c.eax;  // 00565299 mov ecx, eax
        CallAt(c, 0x00564D40, 0x005652A0);  // 0056529B call 0x00564D40
        goto loc_005652A4;  // 005652A0 jmp 0x005652A4
    }
    c.eax = 0u;  // 005652A2 xor eax, eax
loc_005652A4:
    c.edx = R32(c.esp + 0x14u);  // 005652A4 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 005652A8 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 005652AC push edx
    c.edx = R32(c.esp + 0x20u);  // 005652AD mov edx, [esp+0x20]
    Push(c, c.eax);  // 005652B1 push eax
    c.eax = R32(c.esp + 0x30u);  // 005652B2 mov eax, [esp+0x30]
    Push(c, c.eax);  // 005652B6 push eax
    c.eax = R32(c.esp + 0x24u);  // 005652B7 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 005652BB push ecx
    Push(c, c.edx);  // 005652BC push edx
    Push(c, c.eax);  // 005652BD push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005652BE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x005652CC);  // 005652C6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 005652CC mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 005652D0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 005652D7 add esp, 0x28
    return Ret(c);  // 005652DA ret
}

// Scr_StartThread_ent_ent_ent_KASSRINE (005652E0): (ent, body, arguments...) a thread functor (vtable 0x8023BC) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_ent_ent_PROLOGUE, 0x0045A620, of PROLOGUE)
void Scr_StartThread_ent_ent_ent_KASSRINE(X86Context& c) {
    Push(c, 0x14u);  // 005652E0 push 0x14
    CallAt(c, R32(0x922928u), 0x005652E8);  // 005652E2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 005652E8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 005652EC add esp, 0x04
    if (c.eax != 0) {  // 005652F1 jz 0x00565317
        c.edx = R32(c.esp + 0x14u);  // 005652F3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 005652F7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 005652FA mov edx, [esp+0x1C]
        W32(c.eax, 0x8023BCu);  // 005652FE mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x8u, c.ecx);  // 00565304 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 00565307 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 00565309 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0056530C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 00565310 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 00565312 mov [eax+0x10], edx
        goto loc_00565319;  // 00565315 jmp 0x00565319
    }
    c.eax = 0u;  // 00565317 xor eax, eax
loc_00565319:
    c.edx = R32(c.esp + 0x4u);  // 00565319 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0056531D push edx
    c.edx = R32(c.esp + 0xCu);  // 0056531E mov edx, [esp+0x0C]
    Push(c, c.eax);  // 00565322 push eax
    c.eax = R32(c.esp + 0x18u);  // 00565323 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 00565327 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 00565328 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0056532C push eax
    Push(c, c.ecx);  // 0056532D push ecx
    Push(c, c.edx);  // 0056532E push edx
    CallAt(c, R32(0x92216Cu), 0x00565335);  // 0056532F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00565335 add esp, 0x18
    return Ret(c);  // 00565338 ret
}

// Scr_StartThread_ent_f_b_KASSRINE (00565340): (ent, body, arguments...) a thread functor (vtable 0x8023C8) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_f_b_PROLOGUE, 0x0045B590, of PROLOGUE)
void Scr_StartThread_ent_f_b_KASSRINE(X86Context& c) {
    Push(c, 0x14u);  // 00565340 push 0x14
    CallAt(c, R32(0x922928u), 0x00565348);  // 00565342 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 00565348 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0056534C add esp, 0x04
    if (c.eax != 0) {  // 00565351 jz 0x00565377
        c.edx = R32(c.esp + 0x14u);  // 00565353 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 00565357 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0056535A mov edx, [esp+0x1C]
        W32(c.eax, 0x8023C8u);  // 0056535E mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x8u, c.ecx);  // 00565364 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 00565367 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 00565369 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0056536C mov edx, [esp+0x20]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 00565370 mov dl, byte ptr [edx]
        W8(c.eax + 0x10u, uint8_t((c.edx & 0xFF)));  // 00565372 mov byte ptr [eax+0x10], dl
        goto loc_00565379;  // 00565375 jmp 0x00565379
    }
    c.eax = 0u;  // 00565377 xor eax, eax
loc_00565379:
    c.edx = R32(c.esp + 0x4u);  // 00565379 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0056537D push edx
    c.edx = R32(c.esp + 0xCu);  // 0056537E mov edx, [esp+0x0C]
    Push(c, c.eax);  // 00565382 push eax
    c.eax = R32(c.esp + 0x18u);  // 00565383 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 00565387 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 00565388 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0056538C push eax
    Push(c, c.ecx);  // 0056538D push ecx
    Push(c, c.edx);  // 0056538E push edx
    CallAt(c, R32(0x92216Cu), 0x00565395);  // 0056538F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00565395 add esp, 0x18
    return Ret(c);  // 00565398 ret
}

// Scr_StartThread_ent_ent_f_f_KASSRINE (005653A0): (ent, body, arguments...) a thread functor (vtable 0x8023D4) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_ent_f_f_PROLOGUE, 0x0045A850, of PROLOGUE)
void Scr_StartThread_ent_ent_f_f_KASSRINE(X86Context& c) {
    Push(c, 0x18u);  // 005653A0 push 0x18
    CallAt(c, R32(0x922928u), 0x005653A8);  // 005653A2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 005653A8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 005653AC add esp, 0x04
    if (c.eax != 0) {  // 005653B1 jz 0x005653E0
        c.edx = R32(c.esp + 0x14u);  // 005653B3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 005653B7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 005653BA mov edx, [esp+0x1C]
        W32(c.eax, 0x8023D4u);  // 005653BE mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x8u, c.ecx);  // 005653C4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 005653C7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 005653C9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 005653CC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 005653D0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 005653D2 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 005653D5 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 005653D9 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 005653DB mov [eax+0x14], edx
        goto loc_005653E2;  // 005653DE jmp 0x005653E2
    }
    c.eax = 0u;  // 005653E0 xor eax, eax
loc_005653E2:
    c.edx = R32(c.esp + 0x4u);  // 005653E2 mov edx, [esp+0x04]
    Push(c, c.edx);  // 005653E6 push edx
    c.edx = R32(c.esp + 0xCu);  // 005653E7 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 005653EB push eax
    c.eax = R32(c.esp + 0x18u);  // 005653EC mov eax, [esp+0x18]
    Push(c, c.ecx);  // 005653F0 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 005653F1 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 005653F5 push eax
    Push(c, c.ecx);  // 005653F6 push ecx
    Push(c, c.edx);  // 005653F7 push edx
    CallAt(c, R32(0x92216Cu), 0x005653FE);  // 005653F8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005653FE add esp, 0x18
    return Ret(c);  // 00565401 ret
}

// Scr_StartThread_ent_str_f_f_KASSRINE_565410 (00565410): (ent, body, arguments...) a thread functor (vtable 0x8023EC, built by 0x564E50) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_KASSRINE_565410(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00565410 push 0xFFFFFFFF
    Push(c, 0x34BF4Bu);  // 00565412 push 0x34BF4B
    c.eax = R32(c.fs_base);  // 00565417 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056541D push eax
    W32(c.fs_base, c.esp);  // 0056541E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00565425 push ecx
    Push(c, 0x18u);  // 00565426 push 0x18
    CallAt(c, R32(0x922928u), 0x0056542E);  // 00565428 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0056542E add esp, 0x04
    W32(c.esp, c.eax);  // 00565431 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00565436 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0056543E jz 0x00565462
        c.ecx = R32(c.esp + 0x34u);  // 00565440 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 00565444 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 00565448 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 00565449 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0056544D push edx
        Push(c, c.ecx);  // 0056544E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0056544F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 00565453 lea edx, [esp+0x34]
        Push(c, c.edx);  // 00565457 push edx
        Push(c, c.ecx);  // 00565458 push ecx
        c.ecx = c.eax;  // 00565459 mov ecx, eax
        CallAt(c, 0x00564E50, 0x00565460);  // 0056545B call 0x00564E50
        goto loc_00565464;  // 00565460 jmp 0x00565464
    }
    c.eax = 0u;  // 00565462 xor eax, eax
loc_00565464:
    c.edx = R32(c.esp + 0x14u);  // 00565464 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 00565468 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0056546C push edx
    c.edx = R32(c.esp + 0x20u);  // 0056546D mov edx, [esp+0x20]
    Push(c, c.eax);  // 00565471 push eax
    c.eax = R32(c.esp + 0x30u);  // 00565472 mov eax, [esp+0x30]
    Push(c, c.eax);  // 00565476 push eax
    c.eax = R32(c.esp + 0x24u);  // 00565477 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0056547B push ecx
    Push(c, c.edx);  // 0056547C push edx
    Push(c, c.eax);  // 0056547D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0056547E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0056548C);  // 00565486 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0056548C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00565490 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00565497 add esp, 0x28
    return Ret(c);  // 0056549A ret
}

// Scr_StartThread_ent_str_f_KASSRINE (005654A0): (ent, body, arguments...) a thread functor (vtable 0x8023F8, built by 0x564F00) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_PROLOGUE, 0x0045AC20, of PROLOGUE)
void Scr_StartThread_ent_str_f_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005654A0 push 0xFFFFFFFF
    Push(c, 0x34BF4Bu);  // 005654A2 push 0x34BF4B
    c.eax = R32(c.fs_base);  // 005654A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005654AD push eax
    W32(c.fs_base, c.esp);  // 005654AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005654B5 push ecx
    Push(c, 0x14u);  // 005654B6 push 0x14
    CallAt(c, R32(0x922928u), 0x005654BE);  // 005654B8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005654BE add esp, 0x04
    W32(c.esp, c.eax);  // 005654C1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 005654C6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 005654CE jz 0x005654ED
        c.ecx = R32(c.esp + 0x30u);  // 005654D0 mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 005654D4 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 005654D8 push ecx
        Push(c, c.edx);  // 005654D9 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 005654DA mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 005654DE lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 005654E2 push ecx
        Push(c, c.edx);  // 005654E3 push edx
        c.ecx = c.eax;  // 005654E4 mov ecx, eax
        CallAt(c, 0x00564F00, 0x005654EB);  // 005654E6 call 0x00564F00
        goto loc_005654EF;  // 005654EB jmp 0x005654EF
    }
    c.eax = 0u;  // 005654ED xor eax, eax
loc_005654EF:
    c.ecx = R32(c.esp + 0x14u);  // 005654EF mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 005654F3 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 005654F7 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 005654F8 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 005654FC push eax
    c.eax = R32(c.esp + 0x28u);  // 005654FD mov eax, [esp+0x28]
    Push(c, c.edx);  // 00565501 push edx
    c.edx = R32(c.esp + 0x24u);  // 00565502 mov edx, [esp+0x24]
    Push(c, c.eax);  // 00565506 push eax
    Push(c, c.ecx);  // 00565507 push ecx
    Push(c, c.edx);  // 00565508 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00565509 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x00565517);  // 00565511 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00565517 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0056551B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00565522 add esp, 0x28
    return Ret(c);  // 00565525 ret
}

// Scr_StartThread_ent_arrent_str_i_f_f_b_KASSRINE (00565530): (ent, body, arguments...) a thread functor (vtable 0x802404, built by 0x564FA0) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, 0x0045DDC0, of PROLOGUE)
void Scr_StartThread_ent_arrent_str_i_f_f_b_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00565530 push 0xFFFFFFFF
    Push(c, 0x34BF4Bu);  // 00565532 push 0x34BF4B
    c.eax = R32(c.fs_base);  // 00565537 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056553D push eax
    W32(c.fs_base, c.esp);  // 0056553E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00565545 push ecx
    Push(c, 0x2Cu);  // 00565546 push 0x2C
    CallAt(c, R32(0x922928u), 0x0056554E);  // 00565548 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0056554E add esp, 0x04
    W32(c.esp, c.eax);  // 00565551 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00565556 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0056555E jz 0x00565591
        c.ecx = R32(c.esp + 0x40u);  // 00565560 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x3Cu);  // 00565564 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 00565568 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 00565569 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 0056556D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0056556E mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 00565572 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 00565573 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 00565577 push edx
        c.edx = R32(c.esp + 0x3Cu);  // 00565578 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0056557C push ecx
        Push(c, c.edx);  // 0056557D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0056557E mov edx, [esp+0x3C]
        c.ecx = c.esp + 0x40u;  // 00565582 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 00565586 push ecx
        Push(c, c.edx);  // 00565587 push edx
        c.ecx = c.eax;  // 00565588 mov ecx, eax
        CallAt(c, 0x00564FA0, 0x0056558F);  // 0056558A call 0x00564FA0
        goto loc_00565593;  // 0056558F jmp 0x00565593
    }
    c.eax = 0u;  // 00565591 xor eax, eax
loc_00565593:
    c.ecx = R32(c.esp + 0x14u);  // 00565593 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 00565597 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0056559B push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0056559C mov ecx, [esp+0x20]
    Push(c, c.eax);  // 005655A0 push eax
    c.eax = R32(c.esp + 0x28u);  // 005655A1 mov eax, [esp+0x28]
    Push(c, c.edx);  // 005655A5 push edx
    c.edx = R32(c.esp + 0x24u);  // 005655A6 mov edx, [esp+0x24]
    Push(c, c.eax);  // 005655AA push eax
    Push(c, c.ecx);  // 005655AB push ecx
    Push(c, c.edx);  // 005655AC push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005655AD mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x005655BB);  // 005655B5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 005655BB mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 005655BF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 005655C6 add esp, 0x28
    return Ret(c);  // 005655C9 ret
}

// Scr_StartThread_ent_str_str_u_u_KASSRINE (005655D0): a script functor (entity, string, string, word, word) made with memory from the script interface's 0x922928 (0x5650A0; none when it gives none) and started through 0x92216C with the other arguments; in an SEH frame (the same code as Scr_StartThread_ent_str_str_u_u_ORAN, 0x004B0A50, of ORAN)
void Scr_StartThread_ent_str_str_u_u_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005655D0 push 0xFFFFFFFF
    Push(c, 0x34BF4Bu);  // 005655D2 push 0x34BF4B
    c.eax = R32(c.fs_base);  // 005655D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005655DD push eax
    W32(c.fs_base, c.esp);  // 005655DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005655E5 push ecx
    Push(c, 0x1Cu);  // 005655E6 push 0x1C
    CallAt(c, R32(0x922928u), 0x005655EE);  // 005655E8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005655EE add esp, 0x04
    W32(c.esp, c.eax);  // 005655F1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 005655F6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 005655FE jz 0x00565627
        c.ecx = R32(c.esp + 0x38u);  // 00565600 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 00565604 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 00565608 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 00565609 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 0056560D push edx
        c.edx = R32(c.esp + 0x34u);  // 0056560E mov edx, [esp+0x34]
        Push(c, c.ecx);  // 00565612 push ecx
        Push(c, c.edx);  // 00565613 push edx
        c.edx = R32(c.esp + 0x34u);  // 00565614 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 00565618 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0056561C push ecx
        Push(c, c.edx);  // 0056561D push edx
        c.ecx = c.eax;  // 0056561E mov ecx, eax
        CallAt(c, 0x005650A0, 0x00565625);  // 00565620 call 0x005650A0
        goto loc_00565629;  // 00565625 jmp 0x00565629
    }
    c.eax = 0u;  // 00565627 xor eax, eax
loc_00565629:
    c.ecx = R32(c.esp + 0x14u);  // 00565629 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0056562D mov edx, [esp+0x28]
    Push(c, c.ecx);  // 00565631 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00565632 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 00565636 push eax
    c.eax = R32(c.esp + 0x28u);  // 00565637 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0056563B push edx
    c.edx = R32(c.esp + 0x24u);  // 0056563C mov edx, [esp+0x24]
    Push(c, c.eax);  // 00565640 push eax
    Push(c, c.ecx);  // 00565641 push ecx
    Push(c, c.edx);  // 00565642 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00565643 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x00565651);  // 0056564B call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00565651 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00565655 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0056565C add esp, 0x28
    return Ret(c);  // 0056565F ret
}

// Scr_StartThread_ent_str_f_f_KASSRINE_565660 (00565660): (ent, body, arguments...) a thread functor (vtable 0x80241C, built by 0x565160) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_KASSRINE_565660(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00565660 push 0xFFFFFFFF
    Push(c, 0x34BF4Bu);  // 00565662 push 0x34BF4B
    c.eax = R32(c.fs_base);  // 00565667 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056566D push eax
    W32(c.fs_base, c.esp);  // 0056566E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00565675 push ecx
    Push(c, 0x18u);  // 00565676 push 0x18
    CallAt(c, R32(0x922928u), 0x0056567E);  // 00565678 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0056567E add esp, 0x04
    W32(c.esp, c.eax);  // 00565681 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00565686 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0056568E jz 0x005656B2
        c.ecx = R32(c.esp + 0x34u);  // 00565690 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 00565694 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 00565698 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 00565699 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0056569D push edx
        Push(c, c.ecx);  // 0056569E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0056569F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 005656A3 lea edx, [esp+0x34]
        Push(c, c.edx);  // 005656A7 push edx
        Push(c, c.ecx);  // 005656A8 push ecx
        c.ecx = c.eax;  // 005656A9 mov ecx, eax
        CallAt(c, 0x00565160, 0x005656B0);  // 005656AB call 0x00565160
        goto loc_005656B4;  // 005656B0 jmp 0x005656B4
    }
    c.eax = 0u;  // 005656B2 xor eax, eax
loc_005656B4:
    c.edx = R32(c.esp + 0x14u);  // 005656B4 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 005656B8 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 005656BC push edx
    c.edx = R32(c.esp + 0x20u);  // 005656BD mov edx, [esp+0x20]
    Push(c, c.eax);  // 005656C1 push eax
    c.eax = R32(c.esp + 0x30u);  // 005656C2 mov eax, [esp+0x30]
    Push(c, c.eax);  // 005656C6 push eax
    c.eax = R32(c.esp + 0x24u);  // 005656C7 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 005656CB push ecx
    Push(c, c.edx);  // 005656CC push edx
    Push(c, c.eax);  // 005656CD push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005656CE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x005656DC);  // 005656D6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 005656DC mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 005656E0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 005656E7 add esp, 0x28
    return Ret(c);  // 005656EA ret
}

// Scr_StartThread_ent_f_b_KASSRINE_5656F0 (005656F0): (ent, body, arguments...) a thread functor (vtable 0x802434) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_f_b_PROLOGUE, 0x0045B590, of PROLOGUE)
void Scr_StartThread_ent_f_b_KASSRINE_5656F0(X86Context& c) {
    Push(c, 0x14u);  // 005656F0 push 0x14
    CallAt(c, R32(0x922928u), 0x005656F8);  // 005656F2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 005656F8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 005656FC add esp, 0x04
    if (c.eax != 0) {  // 00565701 jz 0x00565727
        c.edx = R32(c.esp + 0x14u);  // 00565703 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 00565707 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0056570A mov edx, [esp+0x1C]
        W32(c.eax, 0x802434u);  // 0056570E mov dword ptr [eax], 0x802434
        W32(c.eax + 0x8u, c.ecx);  // 00565714 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 00565717 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 00565719 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0056571C mov edx, [esp+0x20]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 00565720 mov dl, byte ptr [edx]
        W8(c.eax + 0x10u, uint8_t((c.edx & 0xFF)));  // 00565722 mov byte ptr [eax+0x10], dl
        goto loc_00565729;  // 00565725 jmp 0x00565729
    }
    c.eax = 0u;  // 00565727 xor eax, eax
loc_00565729:
    c.edx = R32(c.esp + 0x4u);  // 00565729 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0056572D push edx
    c.edx = R32(c.esp + 0xCu);  // 0056572E mov edx, [esp+0x0C]
    Push(c, c.eax);  // 00565732 push eax
    c.eax = R32(c.esp + 0x18u);  // 00565733 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 00565737 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 00565738 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0056573C push eax
    Push(c, c.ecx);  // 0056573D push ecx
    Push(c, c.edx);  // 0056573E push edx
    CallAt(c, R32(0x92216Cu), 0x00565745);  // 0056573F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00565745 add esp, 0x18
    return Ret(c);  // 00565748 ret
}

// BroLvl_kassrine_Dtor_String10 (00565750): (ecx object) the script string at +0x10 released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_String10, 0x0045C060, of PROLOGUE)
void BroLvl_kassrine_Dtor_String10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00565750 push 0xFFFFFFFF
    Push(c, 0x34BEE8u);  // 00565752 push 0x34BEE8
    c.eax = R32(c.fs_base);  // 00565757 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056575D push eax
    W32(c.fs_base, c.esp);  // 0056575E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00565765 push ecx
    Push(c, c.esi);  // 00565766 push esi
    c.esi = c.ecx;  // 00565767 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00565769 mov [esp+0x04], esi
    c.ecx = c.esi + 0x10u;  // 0056576D lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0x0u);  // 00565770 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0056577D);  // 00565778 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0056577D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 00565781 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 00565787 pop esi
    W32(c.fs_base, c.ecx);  // 00565788 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0056578F add esp, 0x10
    return Ret(c);  // 00565792 ret
}

// BroLvl_kassrine_SetVtable7F48D4 (005657A0): (ecx object) its vtable set to 0x7F48D4 (the same code as BroLvl_prologue_SetVtable7F48C4, 0x00458FC0, of PROLOGUE)
void BroLvl_kassrine_SetVtable7F48D4(X86Context& c) {
    W32(c.ecx, 0x7F48D4u);  // 005657A0 mov dword ptr [ecx], 0x7F48D4
    return Ret(c);  // 005657A6 ret
}

// AeThreadFunctor_KASSRINE_DeletingDtor (005657B0): (ecx functor, flags; ret 4) its destructor (0x5657A0) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_KASSRINE_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 005657B0 push esi
    c.esi = c.ecx;  // 005657B1 mov esi, ecx
    CallAt(c, 0x005657A0, 0x005657B8);  // 005657B3 call 0x005657A0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 005657BD jz 0x005657C9
        Push(c, c.esi);  // 005657BF push esi
        CallAt(c, R32(0x92292Cu), 0x005657C6);  // 005657C0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 005657C6 add esp, 0x04
    }
    c.eax = c.esi;  // 005657C9 mov eax, esi
    c.esi = Pop(c);  // 005657CB pop esi
    return Ret(c, 0x4);  // 005657CC ret 0x04
}

// AeThreadFunctor_KASSRINE_DeletingDtor_5657D0 (005657D0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_KASSRINE_DeletingDtor_5657D0(X86Context& c) {
    Push(c, c.esi);  // 005657D0 push esi
    c.esi = c.ecx;  // 005657D1 mov esi, ecx
    CallAt(c, 0x005657F0, 0x005657D8);  // 005657D3 call 0x005657F0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 005657DD jz 0x005657E9
        Push(c, c.esi);  // 005657DF push esi
        CallAt(c, R32(0x92292Cu), 0x005657E6);  // 005657E0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 005657E6 add esp, 0x04
    }
    c.eax = c.esi;  // 005657E9 mov eax, esi
    c.esi = Pop(c);  // 005657EB pop esi
    return Ret(c, 0x4);  // 005657EC ret 0x04
}

// BroLvl_kassrine_Dtor_String14 (005657F0): (ecx object) the script string at +0x14 released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_String14, 0x0045BE00, of PROLOGUE)
void BroLvl_kassrine_Dtor_String14(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005657F0 push 0xFFFFFFFF
    Push(c, 0x34BEE8u);  // 005657F2 push 0x34BEE8
    c.eax = R32(c.fs_base);  // 005657F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005657FD push eax
    W32(c.fs_base, c.esp);  // 005657FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00565805 push ecx
    Push(c, c.esi);  // 00565806 push esi
    c.esi = c.ecx;  // 00565807 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00565809 mov [esp+0x04], esi
    c.ecx = c.esi + 0x14u;  // 0056580D lea ecx, [esi+0x14]
    W32(c.esp + 0x10u, 0x0u);  // 00565810 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0056581D);  // 00565818 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0056581D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 00565821 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 00565827 pop esi
    W32(c.fs_base, c.ecx);  // 00565828 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0056582F add esp, 0x10
    return Ret(c);  // 00565832 ret
}

// AeThreadFunctor_KASSRINE_DeletingDtor_565840 (00565840): (ecx functor, flags; ret 4) its destructor (0x565750) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_KASSRINE_DeletingDtor_565840(X86Context& c) {
    Push(c, c.esi);  // 00565840 push esi
    c.esi = c.ecx;  // 00565841 mov esi, ecx
    CallAt(c, 0x00565750, 0x00565848);  // 00565843 call 0x00565750
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0056584D jz 0x00565859
        Push(c, c.esi);  // 0056584F push esi
        CallAt(c, R32(0x92292Cu), 0x00565856);  // 00565850 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 00565856 add esp, 0x04
    }
    c.eax = c.esi;  // 00565859 mov eax, esi
    c.esi = Pop(c);  // 0056585B pop esi
    return Ret(c, 0x4);  // 0056585C ret 0x04
}

// AeThreadFunctor_KASSRINE_DeletingDtor_565860 (00565860): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_KASSRINE_DeletingDtor_565860(X86Context& c) {
    Push(c, c.esi);  // 00565860 push esi
    c.esi = c.ecx;  // 00565861 mov esi, ecx
    CallAt(c, 0x00565880, 0x00565868);  // 00565863 call 0x00565880
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0056586D jz 0x00565879
        Push(c, c.esi);  // 0056586F push esi
        CallAt(c, R32(0x92292Cu), 0x00565876);  // 00565870 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 00565876 add esp, 0x04
    }
    c.eax = c.esi;  // 00565879 mov eax, esi
    c.esi = Pop(c);  // 0056587B pop esi
    return Ret(c, 0x4);  // 0056587C ret 0x04
}

// BroLvl_kassrine_Dtor_String1C (00565880): (ecx object) the script string at +0x1C released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_String1C, 0x0045BFD0, of PROLOGUE)
void BroLvl_kassrine_Dtor_String1C(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00565880 push 0xFFFFFFFF
    Push(c, 0x34BEE8u);  // 00565882 push 0x34BEE8
    c.eax = R32(c.fs_base);  // 00565887 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056588D push eax
    W32(c.fs_base, c.esp);  // 0056588E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00565895 push ecx
    Push(c, c.esi);  // 00565896 push esi
    c.esi = c.ecx;  // 00565897 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00565899 mov [esp+0x04], esi
    c.ecx = c.esi + 0x1Cu;  // 0056589D lea ecx, [esi+0x1C]
    W32(c.esp + 0x10u, 0x0u);  // 005658A0 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x005658AD);  // 005658A8 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005658AD mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 005658B1 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 005658B7 pop esi
    W32(c.fs_base, c.ecx);  // 005658B8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005658BF add esp, 0x10
    return Ret(c);  // 005658C2 ret
}

// AeThreadFunctor3_ent_arrent_i_KASSRINE_Ctor (00565970): (ecx functor; the thread's arguments; ret 0x10) a script thread functor made: vtable 0x802D6C, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor (the same code as AeThreadFunctor3_ent_arrent_i_PROLOGUE_Ctor, 0x0045D340, of PROLOGUE)
void AeThreadFunctor3_ent_arrent_i_KASSRINE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00565970 push 0xFFFFFFFF
    Push(c, 0x34BEE8u);  // 00565972 push 0x34BEE8
    c.eax = R32(c.fs_base);  // 00565977 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056597D push eax
    W32(c.fs_base, c.esp);  // 0056597E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00565985 push ecx
    Push(c, c.esi);  // 00565986 push esi
    c.esi = c.ecx;  // 00565987 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00565989 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0056598D mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 00565991 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 00565995 mov [esi+0x04], ecx
    W32(c.esi, 0x802D6Cu);  // 00565998 mov dword ptr [esi], 0x802D6C
    c.ecx = R32(c.edx);  // 0056599E mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 005659A0 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 005659A4 mov [esi+0x08], ecx
    c.eax = 0u;  // 005659A7 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 005659A9 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 005659AC push edx
    W32(c.esp + 0x14u, c.eax);  // 005659AD mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 005659B1 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 005659B3 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 005659B6 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x005659BE);  // 005659B9 call 0x0045C270
    c.eax = R32(c.esp + 0x24u);  // 005659BE mov eax, [esp+0x24]
    c.ecx = R32(c.eax);  // 005659C2 mov ecx, [eax]
    W32(c.esi + 0x18u, c.ecx);  // 005659C4 mov [esi+0x18], ecx
    c.ecx = R32(c.esp + 0x8u);  // 005659C7 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 005659CB mov eax, esi
    c.esi = Pop(c);  // 005659CD pop esi
    W32(c.fs_base, c.ecx);  // 005659CE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005659D5 add esp, 0x10
    return Ret(c, 0x10);  // 005659D8 ret 0x10
}

// AeThreadFunctor3_ent_arrent_i_Invoke_KASSRINE (00565B10): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor3_ent_arrent_i_Invoke, 0x0045DD80, of PROLOGUE)
void AeThreadFunctor3_ent_arrent_i_Invoke_KASSRINE(X86Context& c) {
    Push(c, c.ecx);  // 00565B10 push ecx
    Push(c, c.esi);  // 00565B11 push esi
    c.esi = c.ecx;  // 00565B12 mov esi, ecx
    c.eax = R32(c.esi + 0x18u);  // 00565B14 mov eax, [esi+0x18]
    Push(c, c.eax);  // 00565B17 push eax
    c.esp = c.esp - 0xCu;  // 00565B18 sub esp, 0x0C
    c.ecx = c.esp;  // 00565B1B mov ecx, esp
    c.eax = 0u;  // 00565B1D xor eax, eax
    c.edx = c.esi + 0xCu;  // 00565B1F lea edx, [esi+0x0C]
    W32(c.esp + 0x14u, c.esp);  // 00565B22 mov [esp+0x14], esp
    Push(c, c.edx);  // 00565B26 push edx
    W32(c.ecx, c.eax);  // 00565B27 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 00565B29 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 00565B2C mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x00565B34);  // 00565B2F call 0x0045C270
    Push(c, c.ecx);  // 00565B34 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00565B35 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 00565B38 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00565B3A mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00565B3E mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x00565B43);  // 00565B40 call [esi+0x04]
    c.esp = c.esp + 0x14u;  // 00565B43 add esp, 0x14
    c.esi = Pop(c);  // 00565B46 pop esi
    c.ecx = Pop(c);  // 00565B47 pop ecx
    return Ret(c);  // 00565B48 ret
}

// BroLvl_kassrine_Nop_565C00 (00565C00): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kassrine_Nop_565C00(X86Context& c) {
    return Ret(c);  // 00565C00 ret
}

// Scr_StartThread_ent_vec_str_KASSRINE (00565CA0): (ent, body, arguments...) a thread functor (vtable 0x802D6C, built by 0x565970) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_vec_str_PROLOGUE, 0x0045B780, of PROLOGUE)
void Scr_StartThread_ent_vec_str_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00565CA0 push 0xFFFFFFFF
    Push(c, 0x34BF4Bu);  // 00565CA2 push 0x34BF4B
    c.eax = R32(c.fs_base);  // 00565CA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00565CAD push eax
    W32(c.fs_base, c.esp);  // 00565CAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00565CB5 push ecx
    Push(c, 0x1Cu);  // 00565CB6 push 0x1C
    CallAt(c, R32(0x922928u), 0x00565CBE);  // 00565CB8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00565CBE add esp, 0x04
    W32(c.esp, c.eax);  // 00565CC1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00565CC6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00565CCE jz 0x00565CED
        c.ecx = R32(c.esp + 0x30u);  // 00565CD0 mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 00565CD4 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 00565CD8 push ecx
        Push(c, c.edx);  // 00565CD9 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 00565CDA mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 00565CDE lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00565CE2 push ecx
        Push(c, c.edx);  // 00565CE3 push edx
        c.ecx = c.eax;  // 00565CE4 mov ecx, eax
        CallAt(c, 0x00565970, 0x00565CEB);  // 00565CE6 call 0x00565970
        goto loc_00565CEF;  // 00565CEB jmp 0x00565CEF
    }
    c.eax = 0u;  // 00565CED xor eax, eax
loc_00565CEF:
    c.ecx = R32(c.esp + 0x14u);  // 00565CEF mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 00565CF3 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 00565CF7 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00565CF8 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 00565CFC push eax
    c.eax = R32(c.esp + 0x28u);  // 00565CFD mov eax, [esp+0x28]
    Push(c, c.edx);  // 00565D01 push edx
    c.edx = R32(c.esp + 0x24u);  // 00565D02 mov edx, [esp+0x24]
    Push(c, c.eax);  // 00565D06 push eax
    Push(c, c.ecx);  // 00565D07 push ecx
    Push(c, c.edx);  // 00565D08 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00565D09 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x00565D17);  // 00565D11 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00565D17 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00565D1B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00565D22 add esp, 0x28
    return Ret(c);  // 00565D25 ret
}

// AeThreadFunctor_KASSRINE_Dtor_6 (00565DF0): (ecx functor) its block at +0xC freed (Scr_Free) and its vtable set to 0x7F48D4 (an SEH frame) (the same code as AeThreadFunctor_PROLOGUE_Dtor_6, 0x0045E3E0, of PROLOGUE)
void AeThreadFunctor_KASSRINE_Dtor_6(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00565DF0 push 0xFFFFFFFF
    Push(c, 0x34BEE8u);  // 00565DF2 push 0x34BEE8
    c.eax = R32(c.fs_base);  // 00565DF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00565DFD push eax
    W32(c.fs_base, c.esp);  // 00565DFE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00565E05 push ecx
    Push(c, c.esi);  // 00565E06 push esi
    c.esi = c.ecx;  // 00565E07 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00565E09 mov [esp+0x04], esi
    c.eax = R32(c.esi + 0xCu);  // 00565E0D mov eax, [esi+0x0C]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 00565E12 mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 00565E1A jz 0x00565E25
        Push(c, c.eax);  // 00565E1C push eax
        CallAt(c, 0x002F5E10, 0x00565E22);  // 00565E1D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00565E22 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 00565E25 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 00565E29 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 00565E2F pop esi
    W32(c.fs_base, c.ecx);  // 00565E30 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00565E37 add esp, 0x10
    return Ret(c);  // 00565E3A ret
}

// AeThreadFunctor_KASSRINE_DeletingDtor_565E40 (00565E40): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_KASSRINE_DeletingDtor_565E40(X86Context& c) {
    Push(c, c.esi);  // 00565E40 push esi
    c.esi = c.ecx;  // 00565E41 mov esi, ecx
    CallAt(c, 0x00565E60, 0x00565E48);  // 00565E43 call 0x00565E60
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00565E4D jz 0x00565E59
        Push(c, c.esi);  // 00565E4F push esi
        CallAt(c, R32(0x92292Cu), 0x00565E56);  // 00565E50 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 00565E56 add esp, 0x04
    }
    c.eax = c.esi;  // 00565E59 mov eax, esi
    c.esi = Pop(c);  // 00565E5B pop esi
    return Ret(c, 0x4);  // 00565E5C ret 0x04
}

// StaticHashMap_921E24_CreateOrDestroy_KASSRINE (00565EC0): (byte destroy) with destroy 0 and no map at [0x00921E24] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921E14] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921E24] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E24_CreateOrDestroy_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00565EC0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00565EC6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00565ECA push 0xFFFFFFFF
    Push(c, 0x34BFABu);  // 00565ECC push 0x34BFAB
    Push(c, c.eax);  // 00565ED1 push eax
    c.eax = R32(0x921E24u);  // 00565ED2 mov eax, [0x00921E24]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00565ED9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00565EE0 push esi
    if (ua == 0) {  // 00565EE1 jnz 0x00565F2E
        if ((c.ecx & 0xFF) != 0) goto loc_00565F58;  // 00565EE5 jnz 0x00565F58
        Push(c, 0x4u);  // 00565EE7 push 0x04
        Push(c, 0x28u);  // 00565EE9 push 0x28
        CallAt(c, 0x002FB3D0, 0x00565EF0);  // 00565EEB call 0x002FB3D0
        c.esi = c.eax;  // 00565EF0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00565EF2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00565EF5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00565EFB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00565F03 jz 0x00565F21
            c.eax = c.esp + 0x14u;  // 00565F05 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00565F09 push eax
            c.ecx = c.esp + 0x18u;  // 00565F0A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00565F0E push ecx
            c.ecx = c.esi;  // 00565F0F mov ecx, esi
            CallAt(c, 0x00461FE0, 0x00565F16);  // 00565F11 call 0x00461FE0
            c.ecx = R32(0x921E14u);  // 00565F16 mov ecx, [0x00921E14]
            c.eax = c.esi;  // 00565F1C mov eax, esi
            c.ecx = c.ecx + 1u;  // 00565F1E inc ecx
            goto loc_00565F4D;  // 00565F1F jmp 0x00565F4D
        }
        c.ecx = R32(0x921E14u);  // 00565F21 mov ecx, [0x00921E14]
        c.esi = 0u;  // 00565F27 xor esi, esi
        c.eax = c.esi;  // 00565F29 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00565F2B inc ecx
        goto loc_00565F4D;  // 00565F2C jmp 0x00565F4D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00565F58;  // 00565F30 jz 0x00565F58
    c.ecx = c.eax;  // 00565F32 mov ecx, eax
    c.esi = c.eax;  // 00565F34 mov esi, eax
    CallAt(c, 0x00461DB0, 0x00565F3B);  // 00565F36 call 0x00461DB0
    Push(c, c.esi);  // 00565F3B push esi
    CallAt(c, 0x002F5E10, 0x00565F41);  // 00565F3C call 0x002F5E10
    c.ecx = R32(0x921E14u);  // 00565F41 mov ecx, [0x00921E14]
    c.esp = c.esp + 0x4u;  // 00565F47 add esp, 0x04
    c.eax = 0u;  // 00565F4A xor eax, eax
    c.ecx = c.ecx - 1u;  // 00565F4C dec ecx
loc_00565F4D:
    W32(0x921E24u, c.eax);  // 00565F4D mov [0x00921E24], eax
    W32(0x921E14u, c.ecx);  // 00565F52 mov [0x00921E14], ecx
loc_00565F58:
    c.ecx = R32(c.esp + 0x4u);  // 00565F58 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00565F5C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00565F63 pop esi
    c.esp = c.esp + 0xCu;  // 00565F64 add esp, 0x0C
    return Ret(c);  // 00565F67 ret
}

// StaticHashMap_921E28_CreateOrDestroy_KASSRINE (00565F70): (byte destroy) with destroy 0 and no map at [0x00921E28] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921E14] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00921E28] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E28_CreateOrDestroy_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00565F70 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00565F76 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00565F7A push 0xFFFFFFFF
    Push(c, 0x34BFABu);  // 00565F7C push 0x34BFAB
    Push(c, c.eax);  // 00565F81 push eax
    c.eax = R32(0x921E28u);  // 00565F82 mov eax, [0x00921E28]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00565F89 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00565F90 push esi
    if (ua == 0) {  // 00565F91 jnz 0x00565FDE
        if ((c.ecx & 0xFF) != 0) goto loc_00566008;  // 00565F95 jnz 0x00566008
        Push(c, 0x4u);  // 00565F97 push 0x04
        Push(c, 0x28u);  // 00565F99 push 0x28
        CallAt(c, 0x002FB3D0, 0x00565FA0);  // 00565F9B call 0x002FB3D0
        c.esi = c.eax;  // 00565FA0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00565FA2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00565FA5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00565FAB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00565FB3 jz 0x00565FD1
            c.eax = c.esp + 0x14u;  // 00565FB5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00565FB9 push eax
            c.ecx = c.esp + 0x18u;  // 00565FBA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00565FBE push ecx
            c.ecx = c.esi;  // 00565FBF mov ecx, esi
            CallAt(c, 0x00462060, 0x00565FC6);  // 00565FC1 call 0x00462060
            c.ecx = R32(0x921E14u);  // 00565FC6 mov ecx, [0x00921E14]
            c.eax = c.esi;  // 00565FCC mov eax, esi
            c.ecx = c.ecx + 1u;  // 00565FCE inc ecx
            goto loc_00565FFD;  // 00565FCF jmp 0x00565FFD
        }
        c.ecx = R32(0x921E14u);  // 00565FD1 mov ecx, [0x00921E14]
        c.esi = 0u;  // 00565FD7 xor esi, esi
        c.eax = c.esi;  // 00565FD9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00565FDB inc ecx
        goto loc_00565FFD;  // 00565FDC jmp 0x00565FFD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00566008;  // 00565FE0 jz 0x00566008
    c.ecx = c.eax;  // 00565FE2 mov ecx, eax
    c.esi = c.eax;  // 00565FE4 mov esi, eax
    CallAt(c, 0x00461E20, 0x00565FEB);  // 00565FE6 call 0x00461E20
    Push(c, c.esi);  // 00565FEB push esi
    CallAt(c, 0x002F5E10, 0x00565FF1);  // 00565FEC call 0x002F5E10
    c.ecx = R32(0x921E14u);  // 00565FF1 mov ecx, [0x00921E14]
    c.esp = c.esp + 0x4u;  // 00565FF7 add esp, 0x04
    c.eax = 0u;  // 00565FFA xor eax, eax
    c.ecx = c.ecx - 1u;  // 00565FFC dec ecx
loc_00565FFD:
    W32(0x921E28u, c.eax);  // 00565FFD mov [0x00921E28], eax
    W32(0x921E14u, c.ecx);  // 00566002 mov [0x00921E14], ecx
loc_00566008:
    c.ecx = R32(c.esp + 0x4u);  // 00566008 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0056600C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00566013 pop esi
    c.esp = c.esp + 0xCu;  // 00566014 add esp, 0x0C
    return Ret(c);  // 00566017 ret
}

// StaticHashMap_921E2C_CreateOrDestroy_KASSRINE (00566020): (byte destroy) with destroy 0 and no map at [0x00921E2C] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921E14] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00921E2C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E2C_CreateOrDestroy_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00566020 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00566026 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0056602A push 0xFFFFFFFF
    Push(c, 0x34BFABu);  // 0056602C push 0x34BFAB
    Push(c, c.eax);  // 00566031 push eax
    c.eax = R32(0x921E2Cu);  // 00566032 mov eax, [0x00921E2C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00566039 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00566040 push esi
    if (ua == 0) {  // 00566041 jnz 0x0056608E
        if ((c.ecx & 0xFF) != 0) goto loc_005660B8;  // 00566045 jnz 0x005660B8
        Push(c, 0x4u);  // 00566047 push 0x04
        Push(c, 0x28u);  // 00566049 push 0x28
        CallAt(c, 0x002FB3D0, 0x00566050);  // 0056604B call 0x002FB3D0
        c.esi = c.eax;  // 00566050 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00566052 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00566055 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0056605B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00566063 jz 0x00566081
            c.eax = c.esp + 0x14u;  // 00566065 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00566069 push eax
            c.ecx = c.esp + 0x18u;  // 0056606A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0056606E push ecx
            c.ecx = c.esi;  // 0056606F mov ecx, esi
            CallAt(c, 0x004620E0, 0x00566076);  // 00566071 call 0x004620E0
            c.ecx = R32(0x921E14u);  // 00566076 mov ecx, [0x00921E14]
            c.eax = c.esi;  // 0056607C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0056607E inc ecx
            goto loc_005660AD;  // 0056607F jmp 0x005660AD
        }
        c.ecx = R32(0x921E14u);  // 00566081 mov ecx, [0x00921E14]
        c.esi = 0u;  // 00566087 xor esi, esi
        c.eax = c.esi;  // 00566089 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0056608B inc ecx
        goto loc_005660AD;  // 0056608C jmp 0x005660AD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_005660B8;  // 00566090 jz 0x005660B8
    c.ecx = c.eax;  // 00566092 mov ecx, eax
    c.esi = c.eax;  // 00566094 mov esi, eax
    CallAt(c, 0x00461E90, 0x0056609B);  // 00566096 call 0x00461E90
    Push(c, c.esi);  // 0056609B push esi
    CallAt(c, 0x002F5E10, 0x005660A1);  // 0056609C call 0x002F5E10
    c.ecx = R32(0x921E14u);  // 005660A1 mov ecx, [0x00921E14]
    c.esp = c.esp + 0x4u;  // 005660A7 add esp, 0x04
    c.eax = 0u;  // 005660AA xor eax, eax
    c.ecx = c.ecx - 1u;  // 005660AC dec ecx
loc_005660AD:
    W32(0x921E2Cu, c.eax);  // 005660AD mov [0x00921E2C], eax
    W32(0x921E14u, c.ecx);  // 005660B2 mov [0x00921E14], ecx
loc_005660B8:
    c.ecx = R32(c.esp + 0x4u);  // 005660B8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005660BC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005660C3 pop esi
    c.esp = c.esp + 0xCu;  // 005660C4 add esp, 0x0C
    return Ret(c);  // 005660C7 ret
}

// StaticHashMap_921E30_CreateOrDestroy_KASSRINE (005660D0): (byte destroy) with destroy 0 and no map at [0x00921E30] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462160) and stored there, the live count [0x921E14] raised; with destroy set and a map there: it is destroyed (0x461F00), freed (0x2F5E10), [0x00921E30] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E30_CreateOrDestroy_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005660D0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 005660D6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 005660DA push 0xFFFFFFFF
    Push(c, 0x34BFABu);  // 005660DC push 0x34BFAB
    Push(c, c.eax);  // 005660E1 push eax
    c.eax = R32(0x921E30u);  // 005660E2 mov eax, [0x00921E30]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 005660E9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005660F0 push esi
    if (ua == 0) {  // 005660F1 jnz 0x0056613E
        if ((c.ecx & 0xFF) != 0) goto loc_00566168;  // 005660F5 jnz 0x00566168
        Push(c, 0x4u);  // 005660F7 push 0x04
        Push(c, 0x28u);  // 005660F9 push 0x28
        CallAt(c, 0x002FB3D0, 0x00566100);  // 005660FB call 0x002FB3D0
        c.esi = c.eax;  // 00566100 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00566102 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00566105 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0056610B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00566113 jz 0x00566131
            c.eax = c.esp + 0x14u;  // 00566115 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00566119 push eax
            c.ecx = c.esp + 0x18u;  // 0056611A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0056611E push ecx
            c.ecx = c.esi;  // 0056611F mov ecx, esi
            CallAt(c, 0x00462160, 0x00566126);  // 00566121 call 0x00462160
            c.ecx = R32(0x921E14u);  // 00566126 mov ecx, [0x00921E14]
            c.eax = c.esi;  // 0056612C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0056612E inc ecx
            goto loc_0056615D;  // 0056612F jmp 0x0056615D
        }
        c.ecx = R32(0x921E14u);  // 00566131 mov ecx, [0x00921E14]
        c.esi = 0u;  // 00566137 xor esi, esi
        c.eax = c.esi;  // 00566139 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0056613B inc ecx
        goto loc_0056615D;  // 0056613C jmp 0x0056615D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00566168;  // 00566140 jz 0x00566168
    c.ecx = c.eax;  // 00566142 mov ecx, eax
    c.esi = c.eax;  // 00566144 mov esi, eax
    CallAt(c, 0x00461F00, 0x0056614B);  // 00566146 call 0x00461F00
    Push(c, c.esi);  // 0056614B push esi
    CallAt(c, 0x002F5E10, 0x00566151);  // 0056614C call 0x002F5E10
    c.ecx = R32(0x921E14u);  // 00566151 mov ecx, [0x00921E14]
    c.esp = c.esp + 0x4u;  // 00566157 add esp, 0x04
    c.eax = 0u;  // 0056615A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0056615C dec ecx
loc_0056615D:
    W32(0x921E30u, c.eax);  // 0056615D mov [0x00921E30], eax
    W32(0x921E14u, c.ecx);  // 00566162 mov [0x00921E14], ecx
loc_00566168:
    c.ecx = R32(c.esp + 0x4u);  // 00566168 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0056616C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00566173 pop esi
    c.esp = c.esp + 0xCu;  // 00566174 add esp, 0x0C
    return Ret(c);  // 00566177 ret
}

// StaticHashMap_921E34_CreateOrDestroy_KASSRINE (00566180): (byte destroy) with destroy 0 and no map at [0x00921E34] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921E14] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921E34] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E34_CreateOrDestroy_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00566180 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00566186 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0056618A push 0xFFFFFFFF
    Push(c, 0x34BFABu);  // 0056618C push 0x34BFAB
    Push(c, c.eax);  // 00566191 push eax
    c.eax = R32(0x921E34u);  // 00566192 mov eax, [0x00921E34]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00566199 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005661A0 push esi
    if (ua == 0) {  // 005661A1 jnz 0x005661EE
        if ((c.ecx & 0xFF) != 0) goto loc_00566218;  // 005661A5 jnz 0x00566218
        Push(c, 0x4u);  // 005661A7 push 0x04
        Push(c, 0x28u);  // 005661A9 push 0x28
        CallAt(c, 0x002FB3D0, 0x005661B0);  // 005661AB call 0x002FB3D0
        c.esi = c.eax;  // 005661B0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005661B2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 005661B5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 005661BB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 005661C3 jz 0x005661E1
            c.eax = c.esp + 0x14u;  // 005661C5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 005661C9 push eax
            c.ecx = c.esp + 0x18u;  // 005661CA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 005661CE push ecx
            c.ecx = c.esi;  // 005661CF mov ecx, esi
            CallAt(c, 0x00461FE0, 0x005661D6);  // 005661D1 call 0x00461FE0
            c.ecx = R32(0x921E14u);  // 005661D6 mov ecx, [0x00921E14]
            c.eax = c.esi;  // 005661DC mov eax, esi
            c.ecx = c.ecx + 1u;  // 005661DE inc ecx
            goto loc_0056620D;  // 005661DF jmp 0x0056620D
        }
        c.ecx = R32(0x921E14u);  // 005661E1 mov ecx, [0x00921E14]
        c.esi = 0u;  // 005661E7 xor esi, esi
        c.eax = c.esi;  // 005661E9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 005661EB inc ecx
        goto loc_0056620D;  // 005661EC jmp 0x0056620D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00566218;  // 005661F0 jz 0x00566218
    c.ecx = c.eax;  // 005661F2 mov ecx, eax
    c.esi = c.eax;  // 005661F4 mov esi, eax
    CallAt(c, 0x00461DB0, 0x005661FB);  // 005661F6 call 0x00461DB0
    Push(c, c.esi);  // 005661FB push esi
    CallAt(c, 0x002F5E10, 0x00566201);  // 005661FC call 0x002F5E10
    c.ecx = R32(0x921E14u);  // 00566201 mov ecx, [0x00921E14]
    c.esp = c.esp + 0x4u;  // 00566207 add esp, 0x04
    c.eax = 0u;  // 0056620A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0056620C dec ecx
loc_0056620D:
    W32(0x921E34u, c.eax);  // 0056620D mov [0x00921E34], eax
    W32(0x921E14u, c.ecx);  // 00566212 mov [0x00921E14], ecx
loc_00566218:
    c.ecx = R32(c.esp + 0x4u);  // 00566218 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0056621C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00566223 pop esi
    c.esp = c.esp + 0xCu;  // 00566224 add esp, 0x0C
    return Ret(c);  // 00566227 ret
}

// StaticHashMap_921E38_CreateOrDestroy_KASSRINE (00566230): (byte destroy) with destroy 0 and no map at [0x00921E38] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921E14] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00921E38] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E38_CreateOrDestroy_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00566230 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00566236 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0056623A push 0xFFFFFFFF
    Push(c, 0x34BFABu);  // 0056623C push 0x34BFAB
    Push(c, c.eax);  // 00566241 push eax
    c.eax = R32(0x921E38u);  // 00566242 mov eax, [0x00921E38]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00566249 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00566250 push esi
    if (ua == 0) {  // 00566251 jnz 0x0056629E
        if ((c.ecx & 0xFF) != 0) goto loc_005662C8;  // 00566255 jnz 0x005662C8
        Push(c, 0x4u);  // 00566257 push 0x04
        Push(c, 0x28u);  // 00566259 push 0x28
        CallAt(c, 0x002FB3D0, 0x00566260);  // 0056625B call 0x002FB3D0
        c.esi = c.eax;  // 00566260 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00566262 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00566265 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0056626B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00566273 jz 0x00566291
            c.eax = c.esp + 0x14u;  // 00566275 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00566279 push eax
            c.ecx = c.esp + 0x18u;  // 0056627A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0056627E push ecx
            c.ecx = c.esi;  // 0056627F mov ecx, esi
            CallAt(c, 0x00462060, 0x00566286);  // 00566281 call 0x00462060
            c.ecx = R32(0x921E14u);  // 00566286 mov ecx, [0x00921E14]
            c.eax = c.esi;  // 0056628C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0056628E inc ecx
            goto loc_005662BD;  // 0056628F jmp 0x005662BD
        }
        c.ecx = R32(0x921E14u);  // 00566291 mov ecx, [0x00921E14]
        c.esi = 0u;  // 00566297 xor esi, esi
        c.eax = c.esi;  // 00566299 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0056629B inc ecx
        goto loc_005662BD;  // 0056629C jmp 0x005662BD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_005662C8;  // 005662A0 jz 0x005662C8
    c.ecx = c.eax;  // 005662A2 mov ecx, eax
    c.esi = c.eax;  // 005662A4 mov esi, eax
    CallAt(c, 0x00461E20, 0x005662AB);  // 005662A6 call 0x00461E20
    Push(c, c.esi);  // 005662AB push esi
    CallAt(c, 0x002F5E10, 0x005662B1);  // 005662AC call 0x002F5E10
    c.ecx = R32(0x921E14u);  // 005662B1 mov ecx, [0x00921E14]
    c.esp = c.esp + 0x4u;  // 005662B7 add esp, 0x04
    c.eax = 0u;  // 005662BA xor eax, eax
    c.ecx = c.ecx - 1u;  // 005662BC dec ecx
loc_005662BD:
    W32(0x921E38u, c.eax);  // 005662BD mov [0x00921E38], eax
    W32(0x921E14u, c.ecx);  // 005662C2 mov [0x00921E14], ecx
loc_005662C8:
    c.ecx = R32(c.esp + 0x4u);  // 005662C8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005662CC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005662D3 pop esi
    c.esp = c.esp + 0xCu;  // 005662D4 add esp, 0x0C
    return Ret(c);  // 005662D7 ret
}

// StaticHashMap_921E3C_CreateOrDestroy_KASSRINE (005662E0): (byte destroy) with destroy 0 and no map at [0x00921E3C] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921E14] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00921E3C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E3C_CreateOrDestroy_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005662E0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 005662E6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 005662EA push 0xFFFFFFFF
    Push(c, 0x34BFABu);  // 005662EC push 0x34BFAB
    Push(c, c.eax);  // 005662F1 push eax
    c.eax = R32(0x921E3Cu);  // 005662F2 mov eax, [0x00921E3C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 005662F9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00566300 push esi
    if (ua == 0) {  // 00566301 jnz 0x0056634E
        if ((c.ecx & 0xFF) != 0) goto loc_00566378;  // 00566305 jnz 0x00566378
        Push(c, 0x4u);  // 00566307 push 0x04
        Push(c, 0x28u);  // 00566309 push 0x28
        CallAt(c, 0x002FB3D0, 0x00566310);  // 0056630B call 0x002FB3D0
        c.esi = c.eax;  // 00566310 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00566312 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00566315 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0056631B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00566323 jz 0x00566341
            c.eax = c.esp + 0x14u;  // 00566325 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00566329 push eax
            c.ecx = c.esp + 0x18u;  // 0056632A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0056632E push ecx
            c.ecx = c.esi;  // 0056632F mov ecx, esi
            CallAt(c, 0x004620E0, 0x00566336);  // 00566331 call 0x004620E0
            c.ecx = R32(0x921E14u);  // 00566336 mov ecx, [0x00921E14]
            c.eax = c.esi;  // 0056633C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0056633E inc ecx
            goto loc_0056636D;  // 0056633F jmp 0x0056636D
        }
        c.ecx = R32(0x921E14u);  // 00566341 mov ecx, [0x00921E14]
        c.esi = 0u;  // 00566347 xor esi, esi
        c.eax = c.esi;  // 00566349 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0056634B inc ecx
        goto loc_0056636D;  // 0056634C jmp 0x0056636D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00566378;  // 00566350 jz 0x00566378
    c.ecx = c.eax;  // 00566352 mov ecx, eax
    c.esi = c.eax;  // 00566354 mov esi, eax
    CallAt(c, 0x00461E90, 0x0056635B);  // 00566356 call 0x00461E90
    Push(c, c.esi);  // 0056635B push esi
    CallAt(c, 0x002F5E10, 0x00566361);  // 0056635C call 0x002F5E10
    c.ecx = R32(0x921E14u);  // 00566361 mov ecx, [0x00921E14]
    c.esp = c.esp + 0x4u;  // 00566367 add esp, 0x04
    c.eax = 0u;  // 0056636A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0056636C dec ecx
loc_0056636D:
    W32(0x921E3Cu, c.eax);  // 0056636D mov [0x00921E3C], eax
    W32(0x921E14u, c.ecx);  // 00566372 mov [0x00921E14], ecx
loc_00566378:
    c.ecx = R32(c.esp + 0x4u);  // 00566378 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0056637C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00566383 pop esi
    c.esp = c.esp + 0xCu;  // 00566384 add esp, 0x0C
    return Ret(c);  // 00566387 ret
}

// StaticHashMap_921E40_CreateOrDestroy_KASSRINE (00566390): (byte destroy) with destroy 0 and no map at [0x00921E40] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4621E0) and stored there, the live count [0x921E14] raised; with destroy set and a map there: it is destroyed (0x461F70), freed (0x2F5E10), [0x00921E40] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E40_CreateOrDestroy_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00566390 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00566396 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0056639A push 0xFFFFFFFF
    Push(c, 0x34BFABu);  // 0056639C push 0x34BFAB
    Push(c, c.eax);  // 005663A1 push eax
    c.eax = R32(0x921E40u);  // 005663A2 mov eax, [0x00921E40]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 005663A9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005663B0 push esi
    if (ua == 0) {  // 005663B1 jnz 0x005663FE
        if ((c.ecx & 0xFF) != 0) goto loc_00566428;  // 005663B5 jnz 0x00566428
        Push(c, 0x4u);  // 005663B7 push 0x04
        Push(c, 0x28u);  // 005663B9 push 0x28
        CallAt(c, 0x002FB3D0, 0x005663C0);  // 005663BB call 0x002FB3D0
        c.esi = c.eax;  // 005663C0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005663C2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 005663C5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 005663CB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 005663D3 jz 0x005663F1
            c.eax = c.esp + 0x14u;  // 005663D5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 005663D9 push eax
            c.ecx = c.esp + 0x18u;  // 005663DA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 005663DE push ecx
            c.ecx = c.esi;  // 005663DF mov ecx, esi
            CallAt(c, 0x004621E0, 0x005663E6);  // 005663E1 call 0x004621E0
            c.ecx = R32(0x921E14u);  // 005663E6 mov ecx, [0x00921E14]
            c.eax = c.esi;  // 005663EC mov eax, esi
            c.ecx = c.ecx + 1u;  // 005663EE inc ecx
            goto loc_0056641D;  // 005663EF jmp 0x0056641D
        }
        c.ecx = R32(0x921E14u);  // 005663F1 mov ecx, [0x00921E14]
        c.esi = 0u;  // 005663F7 xor esi, esi
        c.eax = c.esi;  // 005663F9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 005663FB inc ecx
        goto loc_0056641D;  // 005663FC jmp 0x0056641D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00566428;  // 00566400 jz 0x00566428
    c.ecx = c.eax;  // 00566402 mov ecx, eax
    c.esi = c.eax;  // 00566404 mov esi, eax
    CallAt(c, 0x00461F70, 0x0056640B);  // 00566406 call 0x00461F70
    Push(c, c.esi);  // 0056640B push esi
    CallAt(c, 0x002F5E10, 0x00566411);  // 0056640C call 0x002F5E10
    c.ecx = R32(0x921E14u);  // 00566411 mov ecx, [0x00921E14]
    c.esp = c.esp + 0x4u;  // 00566417 add esp, 0x04
    c.eax = 0u;  // 0056641A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0056641C dec ecx
loc_0056641D:
    W32(0x921E40u, c.eax);  // 0056641D mov [0x00921E40], eax
    W32(0x921E14u, c.ecx);  // 00566422 mov [0x00921E14], ecx
loc_00566428:
    c.ecx = R32(c.esp + 0x4u);  // 00566428 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0056642C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00566433 pop esi
    c.esp = c.esp + 0xCu;  // 00566434 add esp, 0x0C
    return Ret(c);  // 00566437 ret
}

// StaticHashMap_00921E24_SetString_KASSRINE (00566440): (key0, key1, script string by value) the map at [0x921E24] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921E14] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00921E24_SetString_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00566440 push 0xFFFFFFFF
    Push(c, 0x34BF73u);  // 00566442 push 0x34BF73
    c.eax = R32(c.fs_base);  // 00566447 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056644D push eax
    W32(c.fs_base, c.esp);  // 0056644E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00566455 sub esp, 0x08
    Push(c, c.esi);  // 00566458 push esi
    c.eax = R32(0x921E24u);  // 00566459 mov eax, [0x00921E24]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 00566460 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_005664B3;  // 00566468 jnz 0x005664B3
    Push(c, 0x4u);  // 0056646A push 0x04
    Push(c, 0x28u);  // 0056646C push 0x28
    CallAt(c, 0x002FB3D0, 0x00566473);  // 0056646E call 0x002FB3D0
    c.esi = c.eax;  // 00566473 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00566475 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 00566478 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0056647E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 00566483 jz 0x0056649A
        c.eax = c.esp + 0x7u;  // 00566485 lea eax, [esp+0x07]
        Push(c, c.eax);  // 00566489 push eax
        c.ecx = c.esp + 0xBu;  // 0056648A lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 0056648E push ecx
        c.ecx = c.esi;  // 0056648F mov ecx, esi
        CallAt(c, 0x00461FE0, 0x00566496);  // 00566491 call 0x00461FE0
        c.eax = c.esi;  // 00566496 mov eax, esi
        goto loc_0056649C;  // 00566498 jmp 0x0056649C
    }
    c.eax = 0u;  // 0056649A xor eax, eax
loc_0056649C:
    c.ecx = R32(0x921E14u);  // 0056649C mov ecx, [0x00921E14]
    c.ecx = c.ecx + 1u;  // 005664A2 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 005664A3 mov byte ptr [esp+0x14], 0x00
    W32(0x921E24u, c.eax);  // 005664A8 mov [0x00921E24], eax
    W32(0x921E14u, c.ecx);  // 005664AD mov [0x00921E14], ecx
loc_005664B3:
    Push(c, c.ecx);  // 005664B3 push ecx
    c.edx = c.esp + 0x28u;  // 005664B4 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 005664B8 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005664BA mov [esp+0x0C], esp
    Push(c, c.edx);  // 005664BE push edx
    c.esi = c.eax;  // 005664BF mov esi, eax
    CallAt(c, 0x0011D5E0, 0x005664C6);  // 005664C1 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 005664C6 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 005664CA mov ecx, [esp+0x20]
    Push(c, c.eax);  // 005664CE push eax
    Push(c, c.ecx);  // 005664CF push ecx
    c.ecx = c.esi;  // 005664D0 mov ecx, esi
    CallAt(c, 0x00464A90, 0x005664D7);  // 005664D2 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 005664D7 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005664DB mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005664E8);  // 005664E3 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 005664E8 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005664EC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005664F3 pop esi
    c.esp = c.esp + 0x14u;  // 005664F4 add esp, 0x14
    return Ret(c);  // 005664F7 ret
}

// StaticHashMap_00921E24_Get_KASSRINE (00566500): (out*, key0, key1) the map at [0x921E24] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921E14] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00921E24_Get_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00566500 push 0xFFFFFFFF
    Push(c, 0x34BF8Bu);  // 00566502 push 0x34BF8B
    c.eax = R32(c.fs_base);  // 00566507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056650D push eax
    W32(c.fs_base, c.esp);  // 0056650E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00566515 push ecx
    W32(c.esp, 0x0u);  // 00566516 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921E24u);  // 0056651D mov ecx, [0x00921E24]
    ua = c.ecx;
    Push(c, c.esi);  // 00566525 push esi
    if (ua != 0) goto loc_00566576;  // 00566526 jnz 0x00566576
    Push(c, 0x4u);  // 00566528 push 0x04
    Push(c, 0x28u);  // 0056652A push 0x28
    CallAt(c, 0x002FB3D0, 0x00566531);  // 0056652C call 0x002FB3D0
    c.esi = c.eax;  // 00566531 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00566533 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 00566536 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 0056653C mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 00566544 jz 0x0056655B
        c.eax = c.esp + 0x18u;  // 00566546 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0056654A push eax
        c.ecx = c.esp + 0x1Cu;  // 0056654B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0056654F push ecx
        c.ecx = c.esi;  // 00566550 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x00566557);  // 00566552 call 0x00461FE0
        c.ecx = c.esi;  // 00566557 mov ecx, esi
        goto loc_0056655D;  // 00566559 jmp 0x0056655D
    }
    c.ecx = 0u;  // 0056655B xor ecx, ecx
loc_0056655D:
    c.eax = R32(0x921E14u);  // 0056655D mov eax, [0x00921E14]
    c.eax = c.eax + 1u;  // 00566562 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00566563 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921E24u, c.ecx);  // 0056656B mov [0x00921E24], ecx
    W32(0x921E14u, c.eax);  // 00566571 mov [0x00921E14], eax
loc_00566576:
    c.edx = R32(c.esp + 0x20u);  // 00566576 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 0056657A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 0056657E mov esi, [esp+0x18]
    Push(c, c.edx);  // 00566582 push edx
    Push(c, c.eax);  // 00566583 push eax
    Push(c, c.esi);  // 00566584 push esi
    CallAt(c, 0x0045E7B0, 0x0056658A);  // 00566585 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 0056658A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0056658E mov eax, esi
    c.esi = Pop(c);  // 00566590 pop esi
    W32(c.fs_base, c.ecx);  // 00566591 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00566598 add esp, 0x10
    return Ret(c);  // 0056659B ret
}

// BroLvl_kassrine_VarsA_Set (005665A0): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x565F70(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_kassrine_VarsA_Set(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 005665A0 push 0x00
    CallAt(c, 0x00565F70, 0x005665A7);  // 005665A2 call 0x00565F70
    c.ecx = R32(c.esp + 0xCu);  // 005665A7 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 005665AB mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 005665AF mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 005665B3 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 005665B9 mov [esp+0x04], ecx
    if (ua != ub) {  // 005665BD jz 0x005665DD
        c.edx = c.esp + 0x8u;  // 005665BF lea edx, [esp+0x08]
        Push(c, c.edx);  // 005665C3 push edx
        c.ecx = c.esp + 0x8u;  // 005665C4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 005665C8 push ecx
        c.ecx = c.eax;  // 005665C9 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x005665D0);  // 005665CB call 0x00463DD0
        c.ecx = c.eax;  // 005665D0 mov ecx, eax
        CallAt(c, 0x00460F80, 0x005665D7);  // 005665D2 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 005665D7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 005665DB mov [eax], edx
    }
    return Ret(c);  // 005665DD ret
}

// BroLvl_kassrine_VarsA_Get (005665E0): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x565F70(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_kassrine_VarsA_Get(X86Context& c) {
    Push(c, c.ecx);  // 005665E0 push ecx
    Push(c, 0x0u);  // 005665E1 push 0x00
    CallAt(c, 0x00565F70, 0x005665E8);  // 005665E3 call 0x00565F70
    c.ecx = R32(c.esp + 0x10u);  // 005665E8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 005665EC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 005665F0 add esp, 0x04
    Push(c, c.ecx);  // 005665F3 push ecx
    Push(c, c.edx);  // 005665F4 push edx
    c.ecx = c.esp + 0x8u;  // 005665F5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005665F9 push ecx
    c.ecx = c.eax;  // 005665FA mov ecx, eax
    CallAt(c, 0x0045E840, 0x00566601);  // 005665FC call 0x0045E840
    c.eax = R32(c.eax);  // 00566601 mov eax, [eax]
    c.ecx = Pop(c);  // 00566603 pop ecx
    return Ret(c);  // 00566604 ret
}

// BroLvl_kassrine_VarsB_SetFloat (00566610): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x566020(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_kassrine_VarsB_SetFloat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00566610 push ecx
    Push(c, 0x0u);  // 00566611 push 0x00
    CallAt(c, 0x00566020, 0x00566618);  // 00566613 call 0x00566020
    c.ecx = R32(c.esp + 0x10u);  // 00566618 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0056661C movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 00566622 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 00566626 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0056662A add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 00566630 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 00566635 mov [esp+0x0C], ecx
    if (ua != ub) {  // 00566639 jz 0x00566658
        c.edx = c.esp + 0x10u;  // 0056663B lea edx, [esp+0x10]
        Push(c, c.edx);  // 0056663F push edx
        c.ecx = c.esp + 0x10u;  // 00566640 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00566644 push ecx
        c.ecx = c.eax;  // 00566645 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x0056664C);  // 00566647 call 0x00463EA0
        c.ecx = c.eax;  // 0056664C mov ecx, eax
        CallAt(c, 0x00460FD0, 0x00566653);  // 0056664E call 0x00460FD0
        c.edx = R32(c.esp);  // 00566653 mov edx, [esp]
        W32(c.eax, c.edx);  // 00566656 mov [eax], edx
    }
    c.ecx = Pop(c);  // 00566658 pop ecx
    return Ret(c);  // 00566659 ret
}

// BroLvl_kassrine_VarsB_GetFloat (00566660): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x566020(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_kassrine_VarsB_GetFloat(X86Context& c) {
    Push(c, c.ecx);  // 00566660 push ecx
    Push(c, 0x0u);  // 00566661 push 0x00
    CallAt(c, 0x00566020, 0x00566668);  // 00566663 call 0x00566020
    c.ecx = R32(c.esp + 0x10u);  // 00566668 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0056666C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00566670 add esp, 0x04
    Push(c, c.ecx);  // 00566673 push ecx
    Push(c, c.edx);  // 00566674 push edx
    c.ecx = c.esp + 0x8u;  // 00566675 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00566679 push ecx
    c.ecx = c.eax;  // 0056667A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x00566681);  // 0056667C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 00566681 fld [eax]
    c.ecx = Pop(c);  // 00566683 pop ecx
    return Ret(c);  // 00566684 ret
}

// BroLvl_kassrine_VarsA_Set_566690 (00566690): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x5660D0(0) (HashMap_Index_PROLOGUE_3, then 0x461030) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_kassrine_VarsA_Set_566690(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00566690 push 0x00
    CallAt(c, 0x005660D0, 0x00566697);  // 00566692 call 0x005660D0
    c.ecx = R32(c.esp + 0xCu);  // 00566697 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0056669B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0056669F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 005666A3 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 005666A9 mov [esp+0x04], ecx
    if (ua != ub) {  // 005666AD jz 0x005666CD
        c.edx = c.esp + 0x8u;  // 005666AF lea edx, [esp+0x08]
        Push(c, c.edx);  // 005666B3 push edx
        c.ecx = c.esp + 0x8u;  // 005666B4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 005666B8 push ecx
        c.ecx = c.eax;  // 005666B9 mov ecx, eax
        CallAt(c, 0x00463F70, 0x005666C0);  // 005666BB call 0x00463F70
        c.ecx = c.eax;  // 005666C0 mov ecx, eax
        CallAt(c, 0x00461030, 0x005666C7);  // 005666C2 call 0x00461030
        c.edx = R32(c.esp + 0xCu);  // 005666C7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 005666CB mov [eax], edx
    }
    return Ret(c);  // 005666CD ret
}

// BroLvl_kassrine_VarsC_Get (005666D0): level variable accessor +0x30: (result, key, default) 0x45E910 (result, key, default) on the map of 0x5660D0(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_kassrine_VarsC_Get(X86Context& c) {
    Push(c, c.esi);  // 005666D0 push esi
    Push(c, 0x0u);  // 005666D1 push 0x00
    CallAt(c, 0x005660D0, 0x005666D8);  // 005666D3 call 0x005660D0
    c.ecx = R32(c.esp + 0x14u);  // 005666D8 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 005666DC mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 005666E0 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 005666E4 add esp, 0x04
    Push(c, c.ecx);  // 005666E7 push ecx
    Push(c, c.edx);  // 005666E8 push edx
    Push(c, c.esi);  // 005666E9 push esi
    c.ecx = c.eax;  // 005666EA mov ecx, eax
    CallAt(c, 0x0045E910, 0x005666F1);  // 005666EC call 0x0045E910
    c.eax = c.esi;  // 005666F1 mov eax, esi
    c.esi = Pop(c);  // 005666F3 pop esi
    return Ret(c);  // 005666F4 ret
}

// StaticHashMap_00921E34_SetString_KASSRINE (00566700): (key0, key1, script string by value) the map at [0x921E34] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921E14] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00921E34_SetString_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00566700 push 0xFFFFFFFF
    Push(c, 0x34BF73u);  // 00566702 push 0x34BF73
    c.eax = R32(c.fs_base);  // 00566707 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056670D push eax
    W32(c.fs_base, c.esp);  // 0056670E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00566715 sub esp, 0x08
    Push(c, c.esi);  // 00566718 push esi
    c.eax = R32(0x921E34u);  // 00566719 mov eax, [0x00921E34]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 00566720 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_00566773;  // 00566728 jnz 0x00566773
    Push(c, 0x4u);  // 0056672A push 0x04
    Push(c, 0x28u);  // 0056672C push 0x28
    CallAt(c, 0x002FB3D0, 0x00566733);  // 0056672E call 0x002FB3D0
    c.esi = c.eax;  // 00566733 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00566735 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 00566738 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0056673E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 00566743 jz 0x0056675A
        c.eax = c.esp + 0x7u;  // 00566745 lea eax, [esp+0x07]
        Push(c, c.eax);  // 00566749 push eax
        c.ecx = c.esp + 0xBu;  // 0056674A lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 0056674E push ecx
        c.ecx = c.esi;  // 0056674F mov ecx, esi
        CallAt(c, 0x00461FE0, 0x00566756);  // 00566751 call 0x00461FE0
        c.eax = c.esi;  // 00566756 mov eax, esi
        goto loc_0056675C;  // 00566758 jmp 0x0056675C
    }
    c.eax = 0u;  // 0056675A xor eax, eax
loc_0056675C:
    c.ecx = R32(0x921E14u);  // 0056675C mov ecx, [0x00921E14]
    c.ecx = c.ecx + 1u;  // 00566762 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00566763 mov byte ptr [esp+0x14], 0x00
    W32(0x921E34u, c.eax);  // 00566768 mov [0x00921E34], eax
    W32(0x921E14u, c.ecx);  // 0056676D mov [0x00921E14], ecx
loc_00566773:
    Push(c, c.ecx);  // 00566773 push ecx
    c.edx = c.esp + 0x28u;  // 00566774 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 00566778 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0056677A mov [esp+0x0C], esp
    Push(c, c.edx);  // 0056677E push edx
    c.esi = c.eax;  // 0056677F mov esi, eax
    CallAt(c, 0x0011D5E0, 0x00566786);  // 00566781 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 00566786 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 0056678A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0056678E push eax
    Push(c, c.ecx);  // 0056678F push ecx
    c.ecx = c.esi;  // 00566790 mov ecx, esi
    CallAt(c, 0x00464A90, 0x00566797);  // 00566792 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 00566797 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0056679B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005667A8);  // 005667A3 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 005667A8 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005667AC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005667B3 pop esi
    c.esp = c.esp + 0x14u;  // 005667B4 add esp, 0x14
    return Ret(c);  // 005667B7 ret
}

// StaticHashMap_00921E34_Get_KASSRINE (005667C0): (out*, key0, key1) the map at [0x921E34] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921E14] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00921E34_Get_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005667C0 push 0xFFFFFFFF
    Push(c, 0x34BF8Bu);  // 005667C2 push 0x34BF8B
    c.eax = R32(c.fs_base);  // 005667C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005667CD push eax
    W32(c.fs_base, c.esp);  // 005667CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005667D5 push ecx
    W32(c.esp, 0x0u);  // 005667D6 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921E34u);  // 005667DD mov ecx, [0x00921E34]
    ua = c.ecx;
    Push(c, c.esi);  // 005667E5 push esi
    if (ua != 0) goto loc_00566836;  // 005667E6 jnz 0x00566836
    Push(c, 0x4u);  // 005667E8 push 0x04
    Push(c, 0x28u);  // 005667EA push 0x28
    CallAt(c, 0x002FB3D0, 0x005667F1);  // 005667EC call 0x002FB3D0
    c.esi = c.eax;  // 005667F1 mov esi, eax
    c.esp = c.esp + 0x8u;  // 005667F3 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 005667F6 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 005667FC mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 00566804 jz 0x0056681B
        c.eax = c.esp + 0x18u;  // 00566806 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0056680A push eax
        c.ecx = c.esp + 0x1Cu;  // 0056680B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0056680F push ecx
        c.ecx = c.esi;  // 00566810 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x00566817);  // 00566812 call 0x00461FE0
        c.ecx = c.esi;  // 00566817 mov ecx, esi
        goto loc_0056681D;  // 00566819 jmp 0x0056681D
    }
    c.ecx = 0u;  // 0056681B xor ecx, ecx
loc_0056681D:
    c.eax = R32(0x921E14u);  // 0056681D mov eax, [0x00921E14]
    c.eax = c.eax + 1u;  // 00566822 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00566823 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921E34u, c.ecx);  // 0056682B mov [0x00921E34], ecx
    W32(0x921E14u, c.eax);  // 00566831 mov [0x00921E14], eax
loc_00566836:
    c.edx = R32(c.esp + 0x20u);  // 00566836 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 0056683A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 0056683E mov esi, [esp+0x18]
    Push(c, c.edx);  // 00566842 push edx
    Push(c, c.eax);  // 00566843 push eax
    Push(c, c.esi);  // 00566844 push esi
    CallAt(c, 0x0045E7B0, 0x0056684A);  // 00566845 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 0056684A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0056684E mov eax, esi
    c.esi = Pop(c);  // 00566850 pop esi
    W32(c.fs_base, c.ecx);  // 00566851 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00566858 add esp, 0x10
    return Ret(c);  // 0056685B ret
}

// BroLvl_kassrine_VarsA_Set_566860 (00566860): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x566230(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_kassrine_VarsA_Set_566860(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00566860 push 0x00
    CallAt(c, 0x00566230, 0x00566867);  // 00566862 call 0x00566230
    c.ecx = R32(c.esp + 0xCu);  // 00566867 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0056686B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0056686F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00566873 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00566879 mov [esp+0x04], ecx
    if (ua != ub) {  // 0056687D jz 0x0056689D
        c.edx = c.esp + 0x8u;  // 0056687F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00566883 push edx
        c.ecx = c.esp + 0x8u;  // 00566884 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00566888 push ecx
        c.ecx = c.eax;  // 00566889 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x00566890);  // 0056688B call 0x00463DD0
        c.ecx = c.eax;  // 00566890 mov ecx, eax
        CallAt(c, 0x00460F80, 0x00566897);  // 00566892 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 00566897 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0056689B mov [eax], edx
    }
    return Ret(c);  // 0056689D ret
}

// BroLvl_kassrine_VarsA_Get_5668A0 (005668A0): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x566230(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_kassrine_VarsA_Get_5668A0(X86Context& c) {
    Push(c, c.ecx);  // 005668A0 push ecx
    Push(c, 0x0u);  // 005668A1 push 0x00
    CallAt(c, 0x00566230, 0x005668A8);  // 005668A3 call 0x00566230
    c.ecx = R32(c.esp + 0x10u);  // 005668A8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 005668AC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 005668B0 add esp, 0x04
    Push(c, c.ecx);  // 005668B3 push ecx
    Push(c, c.edx);  // 005668B4 push edx
    c.ecx = c.esp + 0x8u;  // 005668B5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005668B9 push ecx
    c.ecx = c.eax;  // 005668BA mov ecx, eax
    CallAt(c, 0x0045E840, 0x005668C1);  // 005668BC call 0x0045E840
    c.eax = R32(c.eax);  // 005668C1 mov eax, [eax]
    c.ecx = Pop(c);  // 005668C3 pop ecx
    return Ret(c);  // 005668C4 ret
}

// BroLvl_kassrine_VarsB_SetFloat_5668D0 (005668D0): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x5662E0(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_kassrine_VarsB_SetFloat_5668D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 005668D0 push ecx
    Push(c, 0x0u);  // 005668D1 push 0x00
    CallAt(c, 0x005662E0, 0x005668D8);  // 005668D3 call 0x005662E0
    c.ecx = R32(c.esp + 0x10u);  // 005668D8 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 005668DC movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 005668E2 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 005668E6 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 005668EA add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 005668F0 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 005668F5 mov [esp+0x0C], ecx
    if (ua != ub) {  // 005668F9 jz 0x00566918
        c.edx = c.esp + 0x10u;  // 005668FB lea edx, [esp+0x10]
        Push(c, c.edx);  // 005668FF push edx
        c.ecx = c.esp + 0x10u;  // 00566900 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00566904 push ecx
        c.ecx = c.eax;  // 00566905 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x0056690C);  // 00566907 call 0x00463EA0
        c.ecx = c.eax;  // 0056690C mov ecx, eax
        CallAt(c, 0x00460FD0, 0x00566913);  // 0056690E call 0x00460FD0
        c.edx = R32(c.esp);  // 00566913 mov edx, [esp]
        W32(c.eax, c.edx);  // 00566916 mov [eax], edx
    }
    c.ecx = Pop(c);  // 00566918 pop ecx
    return Ret(c);  // 00566919 ret
}

// BroLvl_kassrine_VarsB_GetFloat_566920 (00566920): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x5662E0(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_kassrine_VarsB_GetFloat_566920(X86Context& c) {
    Push(c, c.ecx);  // 00566920 push ecx
    Push(c, 0x0u);  // 00566921 push 0x00
    CallAt(c, 0x005662E0, 0x00566928);  // 00566923 call 0x005662E0
    c.ecx = R32(c.esp + 0x10u);  // 00566928 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0056692C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00566930 add esp, 0x04
    Push(c, c.ecx);  // 00566933 push ecx
    Push(c, c.edx);  // 00566934 push edx
    c.ecx = c.esp + 0x8u;  // 00566935 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00566939 push ecx
    c.ecx = c.eax;  // 0056693A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x00566941);  // 0056693C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 00566941 fld [eax]
    c.ecx = Pop(c);  // 00566943 pop ecx
    return Ret(c);  // 00566944 ret
}

// BroLvl_kassrine_VarsA_Set_566950 (00566950): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x566390(0) (HashMap_Index_PROLOGUE_3, then 0x461080) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_kassrine_VarsA_Set_566950(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00566950 push 0x00
    CallAt(c, 0x00566390, 0x00566957);  // 00566952 call 0x00566390
    c.ecx = R32(c.esp + 0xCu);  // 00566957 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0056695B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0056695F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00566963 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00566969 mov [esp+0x04], ecx
    if (ua != ub) {  // 0056696D jz 0x0056698D
        c.edx = c.esp + 0x8u;  // 0056696F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00566973 push edx
        c.ecx = c.esp + 0x8u;  // 00566974 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00566978 push ecx
        c.ecx = c.eax;  // 00566979 mov ecx, eax
        CallAt(c, 0x00464040, 0x00566980);  // 0056697B call 0x00464040
        c.ecx = c.eax;  // 00566980 mov ecx, eax
        CallAt(c, 0x00461080, 0x00566987);  // 00566982 call 0x00461080
        c.edx = R32(c.esp + 0xCu);  // 00566987 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0056698B mov [eax], edx
    }
    return Ret(c);  // 0056698D ret
}

// BroLvl_kassrine_VarsC_Get_566990 (00566990): level variable accessor +0x30: (result, key, default) 0x45E970 (result, key, default) on the map of 0x566390(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_kassrine_VarsC_Get_566990(X86Context& c) {
    Push(c, c.esi);  // 00566990 push esi
    Push(c, 0x0u);  // 00566991 push 0x00
    CallAt(c, 0x00566390, 0x00566998);  // 00566993 call 0x00566390
    c.ecx = R32(c.esp + 0x14u);  // 00566998 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0056699C mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 005669A0 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 005669A4 add esp, 0x04
    Push(c, c.ecx);  // 005669A7 push ecx
    Push(c, c.edx);  // 005669A8 push edx
    Push(c, c.esi);  // 005669A9 push esi
    c.ecx = c.eax;  // 005669AA mov ecx, eax
    CallAt(c, 0x0045E970, 0x005669B1);  // 005669AC call 0x0045E970
    c.eax = c.esi;  // 005669B1 mov eax, esi
    c.esi = Pop(c);  // 005669B3 pop esi
    return Ret(c);  // 005669B4 ret
}

// StaticHashMap_921E44_CreateOrDestroy_KASSRINE (005669C0): (byte destroy) with destroy 0 and no map at [0x00921E44] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921E14] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00921E44] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E44_CreateOrDestroy_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005669C0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 005669C6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 005669CA push 0xFFFFFFFF
    Push(c, 0x34BFABu);  // 005669CC push 0x34BFAB
    Push(c, c.eax);  // 005669D1 push eax
    c.eax = R32(0x921E44u);  // 005669D2 mov eax, [0x00921E44]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 005669D9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005669E0 push esi
    if (ua == 0) {  // 005669E1 jnz 0x00566A2E
        if ((c.ecx & 0xFF) != 0) goto loc_00566A58;  // 005669E5 jnz 0x00566A58
        Push(c, 0x4u);  // 005669E7 push 0x04
        Push(c, 0x28u);  // 005669E9 push 0x28
        CallAt(c, 0x002FB3D0, 0x005669F0);  // 005669EB call 0x002FB3D0
        c.esi = c.eax;  // 005669F0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005669F2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 005669F5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 005669FB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00566A03 jz 0x00566A21
            c.eax = c.esp + 0x14u;  // 00566A05 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00566A09 push eax
            c.ecx = c.esp + 0x18u;  // 00566A0A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00566A0E push ecx
            c.ecx = c.esi;  // 00566A0F mov ecx, esi
            CallAt(c, 0x00463100, 0x00566A16);  // 00566A11 call 0x00463100
            c.ecx = R32(0x921E14u);  // 00566A16 mov ecx, [0x00921E14]
            c.eax = c.esi;  // 00566A1C mov eax, esi
            c.ecx = c.ecx + 1u;  // 00566A1E inc ecx
            goto loc_00566A4D;  // 00566A1F jmp 0x00566A4D
        }
        c.ecx = R32(0x921E14u);  // 00566A21 mov ecx, [0x00921E14]
        c.esi = 0u;  // 00566A27 xor esi, esi
        c.eax = c.esi;  // 00566A29 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00566A2B inc ecx
        goto loc_00566A4D;  // 00566A2C jmp 0x00566A4D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00566A58;  // 00566A30 jz 0x00566A58
    c.ecx = c.eax;  // 00566A32 mov ecx, eax
    c.esi = c.eax;  // 00566A34 mov esi, eax
    CallAt(c, 0x00462490, 0x00566A3B);  // 00566A36 call 0x00462490
    Push(c, c.esi);  // 00566A3B push esi
    CallAt(c, 0x002F5E10, 0x00566A41);  // 00566A3C call 0x002F5E10
    c.ecx = R32(0x921E14u);  // 00566A41 mov ecx, [0x00921E14]
    c.esp = c.esp + 0x4u;  // 00566A47 add esp, 0x04
    c.eax = 0u;  // 00566A4A xor eax, eax
    c.ecx = c.ecx - 1u;  // 00566A4C dec ecx
loc_00566A4D:
    W32(0x921E44u, c.eax);  // 00566A4D mov [0x00921E44], eax
    W32(0x921E14u, c.ecx);  // 00566A52 mov [0x00921E14], ecx
loc_00566A58:
    c.ecx = R32(c.esp + 0x4u);  // 00566A58 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00566A5C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00566A63 pop esi
    c.esp = c.esp + 0xCu;  // 00566A64 add esp, 0x0C
    return Ret(c);  // 00566A67 ret
}

// StaticHashMap_921E48_CreateOrDestroy_KASSRINE (00566A70): (byte destroy) with destroy 0 and no map at [0x00921E48] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921E14] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00921E48] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E48_CreateOrDestroy_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00566A70 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00566A76 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00566A7A push 0xFFFFFFFF
    Push(c, 0x34BFABu);  // 00566A7C push 0x34BFAB
    Push(c, c.eax);  // 00566A81 push eax
    c.eax = R32(0x921E48u);  // 00566A82 mov eax, [0x00921E48]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00566A89 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00566A90 push esi
    if (ua == 0) {  // 00566A91 jnz 0x00566ADE
        if ((c.ecx & 0xFF) != 0) goto loc_00566B08;  // 00566A95 jnz 0x00566B08
        Push(c, 0x4u);  // 00566A97 push 0x04
        Push(c, 0x28u);  // 00566A99 push 0x28
        CallAt(c, 0x002FB3D0, 0x00566AA0);  // 00566A9B call 0x002FB3D0
        c.esi = c.eax;  // 00566AA0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00566AA2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00566AA5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00566AAB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00566AB3 jz 0x00566AD1
            c.eax = c.esp + 0x14u;  // 00566AB5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00566AB9 push eax
            c.ecx = c.esp + 0x18u;  // 00566ABA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00566ABE push ecx
            c.ecx = c.esi;  // 00566ABF mov ecx, esi
            CallAt(c, 0x00463180, 0x00566AC6);  // 00566AC1 call 0x00463180
            c.ecx = R32(0x921E14u);  // 00566AC6 mov ecx, [0x00921E14]
            c.eax = c.esi;  // 00566ACC mov eax, esi
            c.ecx = c.ecx + 1u;  // 00566ACE inc ecx
            goto loc_00566AFD;  // 00566ACF jmp 0x00566AFD
        }
        c.ecx = R32(0x921E14u);  // 00566AD1 mov ecx, [0x00921E14]
        c.esi = 0u;  // 00566AD7 xor esi, esi
        c.eax = c.esi;  // 00566AD9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00566ADB inc ecx
        goto loc_00566AFD;  // 00566ADC jmp 0x00566AFD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00566B08;  // 00566AE0 jz 0x00566B08
    c.ecx = c.eax;  // 00566AE2 mov ecx, eax
    c.esi = c.eax;  // 00566AE4 mov esi, eax
    CallAt(c, 0x00462500, 0x00566AEB);  // 00566AE6 call 0x00462500
    Push(c, c.esi);  // 00566AEB push esi
    CallAt(c, 0x002F5E10, 0x00566AF1);  // 00566AEC call 0x002F5E10
    c.ecx = R32(0x921E14u);  // 00566AF1 mov ecx, [0x00921E14]
    c.esp = c.esp + 0x4u;  // 00566AF7 add esp, 0x04
    c.eax = 0u;  // 00566AFA xor eax, eax
    c.ecx = c.ecx - 1u;  // 00566AFC dec ecx
loc_00566AFD:
    W32(0x921E48u, c.eax);  // 00566AFD mov [0x00921E48], eax
    W32(0x921E14u, c.ecx);  // 00566B02 mov [0x00921E14], ecx
loc_00566B08:
    c.ecx = R32(c.esp + 0x4u);  // 00566B08 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00566B0C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00566B13 pop esi
    c.esp = c.esp + 0xCu;  // 00566B14 add esp, 0x0C
    return Ret(c);  // 00566B17 ret
}

// StaticHashMap_921E4C_CreateOrDestroy_KASSRINE (00566B20): (byte destroy) with destroy 0 and no map at [0x00921E4C] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921E14] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00921E4C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E4C_CreateOrDestroy_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00566B20 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00566B26 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00566B2A push 0xFFFFFFFF
    Push(c, 0x34BFABu);  // 00566B2C push 0x34BFAB
    Push(c, c.eax);  // 00566B31 push eax
    c.eax = R32(0x921E4Cu);  // 00566B32 mov eax, [0x00921E4C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00566B39 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00566B40 push esi
    if (ua == 0) {  // 00566B41 jnz 0x00566B8E
        if ((c.ecx & 0xFF) != 0) goto loc_00566BB8;  // 00566B45 jnz 0x00566BB8
        Push(c, 0x4u);  // 00566B47 push 0x04
        Push(c, 0x28u);  // 00566B49 push 0x28
        CallAt(c, 0x002FB3D0, 0x00566B50);  // 00566B4B call 0x002FB3D0
        c.esi = c.eax;  // 00566B50 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00566B52 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00566B55 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00566B5B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00566B63 jz 0x00566B81
            c.eax = c.esp + 0x14u;  // 00566B65 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00566B69 push eax
            c.ecx = c.esp + 0x18u;  // 00566B6A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00566B6E push ecx
            c.ecx = c.esi;  // 00566B6F mov ecx, esi
            CallAt(c, 0x00463100, 0x00566B76);  // 00566B71 call 0x00463100
            c.ecx = R32(0x921E14u);  // 00566B76 mov ecx, [0x00921E14]
            c.eax = c.esi;  // 00566B7C mov eax, esi
            c.ecx = c.ecx + 1u;  // 00566B7E inc ecx
            goto loc_00566BAD;  // 00566B7F jmp 0x00566BAD
        }
        c.ecx = R32(0x921E14u);  // 00566B81 mov ecx, [0x00921E14]
        c.esi = 0u;  // 00566B87 xor esi, esi
        c.eax = c.esi;  // 00566B89 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00566B8B inc ecx
        goto loc_00566BAD;  // 00566B8C jmp 0x00566BAD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00566BB8;  // 00566B90 jz 0x00566BB8
    c.ecx = c.eax;  // 00566B92 mov ecx, eax
    c.esi = c.eax;  // 00566B94 mov esi, eax
    CallAt(c, 0x00462490, 0x00566B9B);  // 00566B96 call 0x00462490
    Push(c, c.esi);  // 00566B9B push esi
    CallAt(c, 0x002F5E10, 0x00566BA1);  // 00566B9C call 0x002F5E10
    c.ecx = R32(0x921E14u);  // 00566BA1 mov ecx, [0x00921E14]
    c.esp = c.esp + 0x4u;  // 00566BA7 add esp, 0x04
    c.eax = 0u;  // 00566BAA xor eax, eax
    c.ecx = c.ecx - 1u;  // 00566BAC dec ecx
loc_00566BAD:
    W32(0x921E4Cu, c.eax);  // 00566BAD mov [0x00921E4C], eax
    W32(0x921E14u, c.ecx);  // 00566BB2 mov [0x00921E14], ecx
loc_00566BB8:
    c.ecx = R32(c.esp + 0x4u);  // 00566BB8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00566BBC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00566BC3 pop esi
    c.esp = c.esp + 0xCu;  // 00566BC4 add esp, 0x0C
    return Ret(c);  // 00566BC7 ret
}

// StaticHashMap_921E50_CreateOrDestroy_KASSRINE (00566BD0): (byte destroy) with destroy 0 and no map at [0x00921E50] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921E14] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00921E50] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E50_CreateOrDestroy_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00566BD0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00566BD6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00566BDA push 0xFFFFFFFF
    Push(c, 0x34BFABu);  // 00566BDC push 0x34BFAB
    Push(c, c.eax);  // 00566BE1 push eax
    c.eax = R32(0x921E50u);  // 00566BE2 mov eax, [0x00921E50]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00566BE9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00566BF0 push esi
    if (ua == 0) {  // 00566BF1 jnz 0x00566C3E
        if ((c.ecx & 0xFF) != 0) goto loc_00566C68;  // 00566BF5 jnz 0x00566C68
        Push(c, 0x4u);  // 00566BF7 push 0x04
        Push(c, 0x28u);  // 00566BF9 push 0x28
        CallAt(c, 0x002FB3D0, 0x00566C00);  // 00566BFB call 0x002FB3D0
        c.esi = c.eax;  // 00566C00 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00566C02 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00566C05 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00566C0B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00566C13 jz 0x00566C31
            c.eax = c.esp + 0x14u;  // 00566C15 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00566C19 push eax
            c.ecx = c.esp + 0x18u;  // 00566C1A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00566C1E push ecx
            c.ecx = c.esi;  // 00566C1F mov ecx, esi
            CallAt(c, 0x00463180, 0x00566C26);  // 00566C21 call 0x00463180
            c.ecx = R32(0x921E14u);  // 00566C26 mov ecx, [0x00921E14]
            c.eax = c.esi;  // 00566C2C mov eax, esi
            c.ecx = c.ecx + 1u;  // 00566C2E inc ecx
            goto loc_00566C5D;  // 00566C2F jmp 0x00566C5D
        }
        c.ecx = R32(0x921E14u);  // 00566C31 mov ecx, [0x00921E14]
        c.esi = 0u;  // 00566C37 xor esi, esi
        c.eax = c.esi;  // 00566C39 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00566C3B inc ecx
        goto loc_00566C5D;  // 00566C3C jmp 0x00566C5D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00566C68;  // 00566C40 jz 0x00566C68
    c.ecx = c.eax;  // 00566C42 mov ecx, eax
    c.esi = c.eax;  // 00566C44 mov esi, eax
    CallAt(c, 0x00462500, 0x00566C4B);  // 00566C46 call 0x00462500
    Push(c, c.esi);  // 00566C4B push esi
    CallAt(c, 0x002F5E10, 0x00566C51);  // 00566C4C call 0x002F5E10
    c.ecx = R32(0x921E14u);  // 00566C51 mov ecx, [0x00921E14]
    c.esp = c.esp + 0x4u;  // 00566C57 add esp, 0x04
    c.eax = 0u;  // 00566C5A xor eax, eax
    c.ecx = c.ecx - 1u;  // 00566C5C dec ecx
loc_00566C5D:
    W32(0x921E50u, c.eax);  // 00566C5D mov [0x00921E50], eax
    W32(0x921E14u, c.ecx);  // 00566C62 mov [0x00921E14], ecx
loc_00566C68:
    c.ecx = R32(c.esp + 0x4u);  // 00566C68 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00566C6C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00566C73 pop esi
    c.esp = c.esp + 0xCu;  // 00566C74 add esp, 0x0C
    return Ret(c);  // 00566C77 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00531240) { decomp::BroLvl_kassrine_Nop_531240(ctx); }
DECOMP_FUNC(00531250) { decomp::BroLvl_kassrine_Nop_531250(ctx); }
DECOMP_FUNC(00531560) { decomp::BroLvl_kassrine_LevelApi_Empty74(ctx); }
DECOMP_FUNC(00531570) { decomp::BroLvl_kassrine_LevelApi_Empty74_531570(ctx); }
DECOMP_FUNC(00531580) { decomp::BroLvl_kassrine_LevelApi_BothTrue(ctx); }
DECOMP_FUNC(00531630) { decomp::BroLvl_kassrine_Nop_531630(ctx); }
DECOMP_FUNC(00531640) { decomp::BroLvl_kassrine_Nop_531640(ctx); }
DECOMP_FUNC(00531650) { decomp::BroLvl_kassrine_Nop_531650(ctx); }
DECOMP_FUNC(00537580) { decomp::ScrField_3A6C2307_KASSRINE(ctx); }
DECOMP_FUNC(005375D0) { decomp::BroLvl_kassrine_GetEntKey31A2EBC9(ctx); }
DECOMP_FUNC(00537600) { decomp::ScrField_B9CA76FB_KASSRINE(ctx); }
DECOMP_FUNC(00537640) { decomp::ScrField_5597AE36_KASSRINE(ctx); }
DECOMP_FUNC(00537690) { decomp::ScrField_62B73B4D_KASSRINE(ctx); }
DECOMP_FUNC(005376E0) { decomp::ScrField_4A61E3FB_KASSRINE(ctx); }
DECOMP_FUNC(00537730) { decomp::ScrField_F928FA88_KASSRINE(ctx); }
DECOMP_FUNC(00537780) { decomp::ScrField_A1635522_KASSRINE(ctx); }
DECOMP_FUNC(005377D0) { decomp::ScrField_744FCCC2_KASSRINE(ctx); }
DECOMP_FUNC(00537820) { decomp::ScrField_D863C775_KASSRINE(ctx); }
DECOMP_FUNC(00537870) { decomp::ScrField_9E1842AD_KASSRINE(ctx); }
DECOMP_FUNC(005378C0) { decomp::BroLvl_kassrine_LevelApi_AnimHandle(ctx); }
DECOMP_FUNC(00554370) { decomp::BroLvl_kassrine_SetVarAccessors(ctx); }
DECOMP_FUNC(005545F0) { decomp::BroLvl_kassrine_Shutdown(ctx); }
DECOMP_FUNC(005630C0) { decomp::BroLvl_kassrine_StartThread5622D0(ctx); }
DECOMP_FUNC(00564DF0) { decomp::AeThreadFunctor3_ent_i_f_Invoke_KASSRINE(ctx); }
DECOMP_FUNC(00564E10) { decomp::AeThreadFunctor3_ent_pathnode_b_Invoke_KASSRINE(ctx); }
DECOMP_FUNC(00564E30) { decomp::AeThreadFunctor4_ent_i_f_f_Invoke_KASSRINE(ctx); }
DECOMP_FUNC(00564F00) { decomp::AeThreadFunctor3_ent_ent_str_KASSRINE_Ctor(ctx); }
DECOMP_FUNC(00564F70) { decomp::AeThreadFunctor3_ent_u_str_Invoke_KASSRINE(ctx); }
DECOMP_FUNC(00565160) { decomp::AeThreadFunctor4_ent_u_str_u_KASSRINE_Ctor(ctx); }
DECOMP_FUNC(00565210) { decomp::AeThreadFunctor4_ent_i_i_b_Invoke_KASSRINE(ctx); }
DECOMP_FUNC(00565250) { decomp::Scr_StartThread_ent_str_f_f_KASSRINE(ctx); }
DECOMP_FUNC(005652E0) { decomp::Scr_StartThread_ent_ent_ent_KASSRINE(ctx); }
DECOMP_FUNC(00565340) { decomp::Scr_StartThread_ent_f_b_KASSRINE(ctx); }
DECOMP_FUNC(005653A0) { decomp::Scr_StartThread_ent_ent_f_f_KASSRINE(ctx); }
DECOMP_FUNC(00565410) { decomp::Scr_StartThread_ent_str_f_f_KASSRINE_565410(ctx); }
DECOMP_FUNC(005654A0) { decomp::Scr_StartThread_ent_str_f_KASSRINE(ctx); }
DECOMP_FUNC(00565530) { decomp::Scr_StartThread_ent_arrent_str_i_f_f_b_KASSRINE(ctx); }
DECOMP_FUNC(005655D0) { decomp::Scr_StartThread_ent_str_str_u_u_KASSRINE(ctx); }
DECOMP_FUNC(00565660) { decomp::Scr_StartThread_ent_str_f_f_KASSRINE_565660(ctx); }
DECOMP_FUNC(005656F0) { decomp::Scr_StartThread_ent_f_b_KASSRINE_5656F0(ctx); }
DECOMP_FUNC(00565750) { decomp::BroLvl_kassrine_Dtor_String10(ctx); }
DECOMP_FUNC(005657A0) { decomp::BroLvl_kassrine_SetVtable7F48D4(ctx); }
DECOMP_FUNC(005657B0) { decomp::AeThreadFunctor_KASSRINE_DeletingDtor(ctx); }
DECOMP_FUNC(005657D0) { decomp::AeThreadFunctor_KASSRINE_DeletingDtor_5657D0(ctx); }
DECOMP_FUNC(005657F0) { decomp::BroLvl_kassrine_Dtor_String14(ctx); }
DECOMP_FUNC(00565840) { decomp::AeThreadFunctor_KASSRINE_DeletingDtor_565840(ctx); }
DECOMP_FUNC(00565860) { decomp::AeThreadFunctor_KASSRINE_DeletingDtor_565860(ctx); }
DECOMP_FUNC(00565880) { decomp::BroLvl_kassrine_Dtor_String1C(ctx); }
DECOMP_FUNC(00565970) { decomp::AeThreadFunctor3_ent_arrent_i_KASSRINE_Ctor(ctx); }
DECOMP_FUNC(00565B10) { decomp::AeThreadFunctor3_ent_arrent_i_Invoke_KASSRINE(ctx); }
DECOMP_FUNC(00565C00) { decomp::BroLvl_kassrine_Nop_565C00(ctx); }
DECOMP_FUNC(00565CA0) { decomp::Scr_StartThread_ent_vec_str_KASSRINE(ctx); }
DECOMP_FUNC(00565DF0) { decomp::AeThreadFunctor_KASSRINE_Dtor_6(ctx); }
DECOMP_FUNC(00565E40) { decomp::AeThreadFunctor_KASSRINE_DeletingDtor_565E40(ctx); }
DECOMP_FUNC(00565EC0) { decomp::StaticHashMap_921E24_CreateOrDestroy_KASSRINE(ctx); }
DECOMP_FUNC(00565F70) { decomp::StaticHashMap_921E28_CreateOrDestroy_KASSRINE(ctx); }
DECOMP_FUNC(00566020) { decomp::StaticHashMap_921E2C_CreateOrDestroy_KASSRINE(ctx); }
DECOMP_FUNC(005660D0) { decomp::StaticHashMap_921E30_CreateOrDestroy_KASSRINE(ctx); }
DECOMP_FUNC(00566180) { decomp::StaticHashMap_921E34_CreateOrDestroy_KASSRINE(ctx); }
DECOMP_FUNC(00566230) { decomp::StaticHashMap_921E38_CreateOrDestroy_KASSRINE(ctx); }
DECOMP_FUNC(005662E0) { decomp::StaticHashMap_921E3C_CreateOrDestroy_KASSRINE(ctx); }
DECOMP_FUNC(00566390) { decomp::StaticHashMap_921E40_CreateOrDestroy_KASSRINE(ctx); }
DECOMP_FUNC(00566440) { decomp::StaticHashMap_00921E24_SetString_KASSRINE(ctx); }
DECOMP_FUNC(00566500) { decomp::StaticHashMap_00921E24_Get_KASSRINE(ctx); }
DECOMP_FUNC(005665A0) { decomp::BroLvl_kassrine_VarsA_Set(ctx); }
DECOMP_FUNC(005665E0) { decomp::BroLvl_kassrine_VarsA_Get(ctx); }
DECOMP_FUNC(00566610) { decomp::BroLvl_kassrine_VarsB_SetFloat(ctx); }
DECOMP_FUNC(00566660) { decomp::BroLvl_kassrine_VarsB_GetFloat(ctx); }
DECOMP_FUNC(00566690) { decomp::BroLvl_kassrine_VarsA_Set_566690(ctx); }
DECOMP_FUNC(005666D0) { decomp::BroLvl_kassrine_VarsC_Get(ctx); }
DECOMP_FUNC(00566700) { decomp::StaticHashMap_00921E34_SetString_KASSRINE(ctx); }
DECOMP_FUNC(005667C0) { decomp::StaticHashMap_00921E34_Get_KASSRINE(ctx); }
DECOMP_FUNC(00566860) { decomp::BroLvl_kassrine_VarsA_Set_566860(ctx); }
DECOMP_FUNC(005668A0) { decomp::BroLvl_kassrine_VarsA_Get_5668A0(ctx); }
DECOMP_FUNC(005668D0) { decomp::BroLvl_kassrine_VarsB_SetFloat_5668D0(ctx); }
DECOMP_FUNC(00566920) { decomp::BroLvl_kassrine_VarsB_GetFloat_566920(ctx); }
DECOMP_FUNC(00566950) { decomp::BroLvl_kassrine_VarsA_Set_566950(ctx); }
DECOMP_FUNC(00566990) { decomp::BroLvl_kassrine_VarsC_Get_566990(ctx); }
DECOMP_FUNC(005669C0) { decomp::StaticHashMap_921E44_CreateOrDestroy_KASSRINE(ctx); }
DECOMP_FUNC(00566A70) { decomp::StaticHashMap_921E48_CreateOrDestroy_KASSRINE(ctx); }
DECOMP_FUNC(00566B20) { decomp::StaticHashMap_921E4C_CreateOrDestroy_KASSRINE(ctx); }
DECOMP_FUNC(00566BD0) { decomp::StaticHashMap_921E50_CreateOrDestroy_KASSRINE(ctx); }
