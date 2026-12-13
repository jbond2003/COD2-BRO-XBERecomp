// script / PROLOGUE mission section, agent 1 round 40: functions of 21 to 40 instructions of the prologue level
// script that never wait, drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each
// line keeps the instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game.
// The section's own hash maps (made, copied, freed, indexed), script thread functors, key table helpers, the default
// fields of entities and the level variable accessors.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_prologue_Call41A600WithStrings (00421620): (s) 0x41A600 called with two script strings copied from the empty string (0x922E90) and from s, and the level word at [esp+0x24] (an SEH frame), then the argument string s released
void BroLvl_prologue_Call41A600WithStrings(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00421620 push 0xFFFFFFFF
    Push(c, 0x33B626u);  // 00421622 push 0x33B626
    c.eax = R32(c.fs_base);  // 00421627 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042162D push eax
    W32(c.fs_base, c.esp);  // 0042162E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00421635 sub esp, 0x08
    Push(c, c.ecx);  // 00421638 push ecx
    c.ecx = c.esp;  // 00421639 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0042163B mov [esp+0x04], esp
    Push(c, 0x922E90u);  // 0042163F push 0x922E90
    W32(c.esp + 0x18u, 0x0u);  // 00421644 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x00421651);  // 0042164C call 0x0011D5E0
    Push(c, c.ecx);  // 00421651 push ecx
    c.eax = c.esp + 0x24u;  // 00421652 lea eax, [esp+0x24]
    c.ecx = c.esp;  // 00421656 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00421658 mov [esp+0x0C], esp
    Push(c, c.eax);  // 0042165C push eax
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0042165D mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x00421667);  // 00421662 call 0x0011D5E0
    Push(c, c.ecx);  // 00421667 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 00421668 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 0042166C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0042166E mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00421672 mov [eax], ecx
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00421674 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0041A600, 0x0042167E);  // 00421679 call 0x0041A600
    c.esp = c.esp + 0xCu;  // 0042167E add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 00421681 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00421685 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00421692);  // 0042168D call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00421692 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00421696 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0042169D add esp, 0x14
    return Ret(c);  // 004216A0 ret
}

// ScrField_drive_state_PROLOGUE (00422A60): (ent) key 0xF895A04C of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EB4 when ScriptKeyTable_Find does not have it
void ScrField_drive_state_PROLOGUE(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00422A60 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00422A64 push esi
    Push(c, c.eax);  // 00422A65 push eax
    CallAt(c, 0x0011DB20, 0x00422A6B);  // 00422A66 call 0x0011DB20
    c.esi = c.eax;  // 00422A6B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00422A6D add esp, 0x04
    if (c.esi == 0) {  // 00422A72 jnz 0x00422A79
        c.esi = 0x922E94u;  // 00422A74 mov esi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00422A79 push 0xF895A04C
    c.ecx = c.esi;  // 00422A7E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00422A85);  // 00422A80 call 0x0011DB70
    if (c.eax == 0) {  // 00422A87 jnz 0x00422A9B
        c.eax = R32(0x922EB4u);  // 00422A89 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00422A8E push eax
        Push(c, 0xF895A04Cu);  // 00422A8F push 0xF895A04C
        c.ecx = c.esi;  // 00422A94 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00422A9B);  // 00422A96 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00422A9B pop esi
    return Ret(c);  // 00422A9C ret
}

// ScrField_871ACD84_PROLOGUE (00422AA0): (ent) key 0x871ACD84 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it
void ScrField_871ACD84_PROLOGUE(X86Context& c) {
    Push(c, c.ecx);  // 00422AA0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00422AA1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00422AA5 push esi
    Push(c, c.eax);  // 00422AA6 push eax
    CallAt(c, 0x0011DB20, 0x00422AAC);  // 00422AA7 call 0x0011DB20
    c.esi = c.eax;  // 00422AAC mov esi, eax
    c.esp = c.esp + 0x4u;  // 00422AAE add esp, 0x04
    if (c.esi == 0) {  // 00422AB3 jnz 0x00422ABA
        c.esi = 0x922E94u;  // 00422AB5 mov esi, 0x922E94
    }
    Push(c, 0x871ACD84u);  // 00422ABA push 0x871ACD84
    c.ecx = c.esi;  // 00422ABF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00422AC6);  // 00422AC1 call 0x0011DB70
    if (c.eax == 0) {  // 00422AC8 jnz 0x00422AE5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00422ACA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00422AD0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00422AD4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00422AD8 push edx
        Push(c, 0x871ACD84u);  // 00422AD9 push 0x871ACD84
        c.ecx = c.esi;  // 00422ADE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00422AE5);  // 00422AE0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00422AE5 pop esi
    c.ecx = Pop(c);  // 00422AE6 pop ecx
    return Ret(c);  // 00422AE7 ret
}

// ScrField_166CB1DF_PROLOGUE (00422B20): (ent) key 0x166CB1DF of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it
void ScrField_166CB1DF_PROLOGUE(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00422B20 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00422B24 push esi
    Push(c, c.eax);  // 00422B25 push eax
    CallAt(c, 0x0011DB20, 0x00422B2B);  // 00422B26 call 0x0011DB20
    c.esi = c.eax;  // 00422B2B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00422B2D add esp, 0x04
    if (c.esi == 0) {  // 00422B32 jnz 0x00422B39
        c.esi = 0x922E94u;  // 00422B34 mov esi, 0x922E94
    }
    Push(c, 0x166CB1DFu);  // 00422B39 push 0x166CB1DF
    c.ecx = c.esi;  // 00422B3E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00422B45);  // 00422B40 call 0x0011DB70
    if (c.eax == 0) {  // 00422B47 jnz 0x00422B5B
        c.eax = R32(0x922EC0u);  // 00422B49 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00422B4E push eax
        Push(c, 0x166CB1DFu);  // 00422B4F push 0x166CB1DF
        c.ecx = c.esi;  // 00422B54 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00422B5B);  // 00422B56 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00422B5B pop esi
    return Ret(c);  // 00422B5C ret
}

// ScrField_stuka_wing_PROLOGUE (00422C40): (ent) key 0x7C43E15 of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it
void ScrField_stuka_wing_PROLOGUE(X86Context& c) {
    Push(c, c.ecx);  // 00422C40 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00422C41 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00422C45 push esi
    Push(c, c.eax);  // 00422C46 push eax
    CallAt(c, 0x0011DB20, 0x00422C4C);  // 00422C47 call 0x0011DB20
    c.esi = c.eax;  // 00422C4C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00422C4E add esp, 0x04
    if (c.esi == 0) {  // 00422C53 jnz 0x00422C5A
        c.esi = 0x922E94u;  // 00422C55 mov esi, 0x922E94
    }
    Push(c, 0x7C43E15u);  // 00422C5A push 0x7C43E15
    c.ecx = c.esi;  // 00422C5F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00422C66);  // 00422C61 call 0x0011DB70
    if (c.eax == 0) {  // 00422C68 jnz 0x00422C7F
        c.ecx = c.esp + 0x4u;  // 00422C6A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00422C6E push ecx
        Push(c, 0x7C43E15u);  // 00422C6F push 0x7C43E15
        c.ecx = c.esi;  // 00422C74 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 00422C76 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x00422C7F);  // 00422C7A call 0x00458E10
    }
    c.esi = Pop(c);  // 00422C7F pop esi
    c.ecx = Pop(c);  // 00422C80 pop ecx
    return Ret(c);  // 00422C81 ret
}

// ScrField_A58909FB_PROLOGUE (00422CF0): (ent) key 0xA58909FB of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it
void ScrField_A58909FB_PROLOGUE(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00422CF0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00422CF4 push esi
    Push(c, c.eax);  // 00422CF5 push eax
    CallAt(c, 0x0011DB20, 0x00422CFB);  // 00422CF6 call 0x0011DB20
    c.esi = c.eax;  // 00422CFB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00422CFD add esp, 0x04
    if (c.esi == 0) {  // 00422D02 jnz 0x00422D09
        c.esi = 0x922E94u;  // 00422D04 mov esi, 0x922E94
    }
    Push(c, 0xA58909FBu);  // 00422D09 push 0xA58909FB
    c.ecx = c.esi;  // 00422D0E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00422D15);  // 00422D10 call 0x0011DB70
    if (c.eax == 0) {  // 00422D17 jnz 0x00422D2B
        c.eax = R32(0x922EC0u);  // 00422D19 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00422D1E push eax
        Push(c, 0xA58909FBu);  // 00422D1F push 0xA58909FB
        c.ecx = c.esi;  // 00422D24 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00422D2B);  // 00422D26 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00422D2B pop esi
    return Ret(c);  // 00422D2C ret
}

// ScrField_DBC2AA3C_PROLOGUE (00422D30): (ent) key 0xDBC2AA3C of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it
void ScrField_DBC2AA3C_PROLOGUE(X86Context& c) {
    Push(c, c.ecx);  // 00422D30 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00422D31 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00422D35 push esi
    Push(c, c.eax);  // 00422D36 push eax
    CallAt(c, 0x0011DB20, 0x00422D3C);  // 00422D37 call 0x0011DB20
    c.esi = c.eax;  // 00422D3C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00422D3E add esp, 0x04
    if (c.esi == 0) {  // 00422D43 jnz 0x00422D4A
        c.esi = 0x922E94u;  // 00422D45 mov esi, 0x922E94
    }
    Push(c, 0xDBC2AA3Cu);  // 00422D4A push 0xDBC2AA3C
    c.ecx = c.esi;  // 00422D4F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00422D56);  // 00422D51 call 0x0011DB70
    if (c.eax == 0) {  // 00422D58 jnz 0x00422D75
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00422D5A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00422D60 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00422D64 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00422D68 push edx
        Push(c, 0xDBC2AA3Cu);  // 00422D69 push 0xDBC2AA3C
        c.ecx = c.esi;  // 00422D6E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00422D75);  // 00422D70 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00422D75 pop esi
    c.ecx = Pop(c);  // 00422D76 pop ecx
    return Ret(c);  // 00422D77 ret
}

// ScrField_408E5187_PROLOGUE (00422D80): (ent) key 0x408E5187 of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it
void ScrField_408E5187_PROLOGUE(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00422D80 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00422D84 push esi
    Push(c, c.eax);  // 00422D85 push eax
    CallAt(c, 0x0011DB20, 0x00422D8B);  // 00422D86 call 0x0011DB20
    c.esi = c.eax;  // 00422D8B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00422D8D add esp, 0x04
    if (c.esi == 0) {  // 00422D92 jnz 0x00422D99
        c.esi = 0x922E94u;  // 00422D94 mov esi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 00422D99 push 0x408E5187
    c.ecx = c.esi;  // 00422D9E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00422DA5);  // 00422DA0 call 0x0011DB70
    if (c.eax == 0) {  // 00422DA7 jnz 0x00422DBB
        c.eax = R32(0x922EC0u);  // 00422DA9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00422DAE push eax
        Push(c, 0x408E5187u);  // 00422DAF push 0x408E5187
        c.ecx = c.esi;  // 00422DB4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00422DBB);  // 00422DB6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00422DBB pop esi
    return Ret(c);  // 00422DBC ret
}

// ScrField_D60D0AE_PROLOGUE (00422DC0): (ent) key 0xD60D0AE of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it
void ScrField_D60D0AE_PROLOGUE(X86Context& c) {
    Push(c, c.ecx);  // 00422DC0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00422DC1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00422DC5 push esi
    Push(c, c.eax);  // 00422DC6 push eax
    CallAt(c, 0x0011DB20, 0x00422DCC);  // 00422DC7 call 0x0011DB20
    c.esi = c.eax;  // 00422DCC mov esi, eax
    c.esp = c.esp + 0x4u;  // 00422DCE add esp, 0x04
    if (c.esi == 0) {  // 00422DD3 jnz 0x00422DDA
        c.esi = 0x922E94u;  // 00422DD5 mov esi, 0x922E94
    }
    Push(c, 0xD60D0AEu);  // 00422DDA push 0xD60D0AE
    c.ecx = c.esi;  // 00422DDF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00422DE6);  // 00422DE1 call 0x0011DB70
    if (c.eax == 0) {  // 00422DE8 jnz 0x00422DFF
        c.ecx = c.esp + 0x4u;  // 00422DEA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00422DEE push ecx
        Push(c, 0xD60D0AEu);  // 00422DEF push 0xD60D0AE
        c.ecx = c.esi;  // 00422DF4 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 00422DF6 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x00422DFF);  // 00422DFA call 0x00458E10
    }
    c.esi = Pop(c);  // 00422DFF pop esi
    c.ecx = Pop(c);  // 00422E00 pop ecx
    return Ret(c);  // 00422E01 ret
}

// ScrField_B6525DF_PROLOGUE (00422E10): (ent) key 0xB6525DF of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it
void ScrField_B6525DF_PROLOGUE(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00422E10 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00422E14 push esi
    Push(c, c.eax);  // 00422E15 push eax
    CallAt(c, 0x0011DB20, 0x00422E1B);  // 00422E16 call 0x0011DB20
    c.esi = c.eax;  // 00422E1B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00422E1D add esp, 0x04
    if (c.esi == 0) {  // 00422E22 jnz 0x00422E29
        c.esi = 0x922E94u;  // 00422E24 mov esi, 0x922E94
    }
    Push(c, 0xB6525DFu);  // 00422E29 push 0xB6525DF
    c.ecx = c.esi;  // 00422E2E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00422E35);  // 00422E30 call 0x0011DB70
    if (c.eax == 0) {  // 00422E37 jnz 0x00422E4B
        c.eax = R32(0x922EC0u);  // 00422E39 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00422E3E push eax
        Push(c, 0xB6525DFu);  // 00422E3F push 0xB6525DF
        c.ecx = c.esi;  // 00422E44 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00422E4B);  // 00422E46 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00422E4B pop esi
    return Ret(c);  // 00422E4C ret
}

// ScrField_AFF1238_PROLOGUE (00422EF0): (ent) key 0xAFF1238 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it
void ScrField_AFF1238_PROLOGUE(X86Context& c) {
    Push(c, c.ecx);  // 00422EF0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00422EF1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00422EF5 push esi
    Push(c, c.eax);  // 00422EF6 push eax
    CallAt(c, 0x0011DB20, 0x00422EFC);  // 00422EF7 call 0x0011DB20
    c.esi = c.eax;  // 00422EFC mov esi, eax
    c.esp = c.esp + 0x4u;  // 00422EFE add esp, 0x04
    if (c.esi == 0) {  // 00422F03 jnz 0x00422F0A
        c.esi = 0x922E94u;  // 00422F05 mov esi, 0x922E94
    }
    Push(c, 0xAFF1238u);  // 00422F0A push 0xAFF1238
    c.ecx = c.esi;  // 00422F0F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00422F16);  // 00422F11 call 0x0011DB70
    if (c.eax == 0) {  // 00422F18 jnz 0x00422F35
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00422F1A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00422F20 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00422F24 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00422F28 push edx
        Push(c, 0xAFF1238u);  // 00422F29 push 0xAFF1238
        c.ecx = c.esi;  // 00422F2E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00422F35);  // 00422F30 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00422F35 pop esi
    c.ecx = Pop(c);  // 00422F36 pop ecx
    return Ret(c);  // 00422F37 ret
}

// ScrField_F1FEA246_PROLOGUE (00422F40): (ent) key 0xF1FEA246 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it
void ScrField_F1FEA246_PROLOGUE(X86Context& c) {
    Push(c, c.ecx);  // 00422F40 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00422F41 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00422F45 push esi
    Push(c, c.eax);  // 00422F46 push eax
    CallAt(c, 0x0011DB20, 0x00422F4C);  // 00422F47 call 0x0011DB20
    c.esi = c.eax;  // 00422F4C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00422F4E add esp, 0x04
    if (c.esi == 0) {  // 00422F53 jnz 0x00422F5A
        c.esi = 0x922E94u;  // 00422F55 mov esi, 0x922E94
    }
    Push(c, 0xF1FEA246u);  // 00422F5A push 0xF1FEA246
    c.ecx = c.esi;  // 00422F5F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00422F66);  // 00422F61 call 0x0011DB70
    if (c.eax == 0) {  // 00422F68 jnz 0x00422F85
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00422F6A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00422F70 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00422F74 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00422F78 push edx
        Push(c, 0xF1FEA246u);  // 00422F79 push 0xF1FEA246
        c.ecx = c.esi;  // 00422F7E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00422F85);  // 00422F80 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00422F85 pop esi
    c.ecx = Pop(c);  // 00422F86 pop ecx
    return Ret(c);  // 00422F87 ret
}

// ScrField_tank_firing_PROLOGUE (00422F90): (ent) key 0xB74E4E8 of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it
void ScrField_tank_firing_PROLOGUE(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00422F90 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00422F94 push esi
    Push(c, c.eax);  // 00422F95 push eax
    CallAt(c, 0x0011DB20, 0x00422F9B);  // 00422F96 call 0x0011DB20
    c.esi = c.eax;  // 00422F9B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00422F9D add esp, 0x04
    if (c.esi == 0) {  // 00422FA2 jnz 0x00422FA9
        c.esi = 0x922E94u;  // 00422FA4 mov esi, 0x922E94
    }
    Push(c, 0xB74E4E8u);  // 00422FA9 push 0xB74E4E8
    c.ecx = c.esi;  // 00422FAE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00422FB5);  // 00422FB0 call 0x0011DB70
    if (c.eax == 0) {  // 00422FB7 jnz 0x00422FCB
        c.eax = R32(0x922EC0u);  // 00422FB9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00422FBE push eax
        Push(c, 0xB74E4E8u);  // 00422FBF push 0xB74E4E8
        c.ecx = c.esi;  // 00422FC4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00422FCB);  // 00422FC6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00422FCB pop esi
    return Ret(c);  // 00422FCC ret
}

// ScrField_726AFFB_PROLOGUE (00423030): (ent) key 0x726AFFB of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it
void ScrField_726AFFB_PROLOGUE(X86Context& c) {
    Push(c, c.ecx);  // 00423030 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00423031 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00423035 push esi
    Push(c, c.eax);  // 00423036 push eax
    CallAt(c, 0x0011DB20, 0x0042303C);  // 00423037 call 0x0011DB20
    c.esi = c.eax;  // 0042303C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0042303E add esp, 0x04
    if (c.esi == 0) {  // 00423043 jnz 0x0042304A
        c.esi = 0x922E94u;  // 00423045 mov esi, 0x922E94
    }
    Push(c, 0x726AFFBu);  // 0042304A push 0x726AFFB
    c.ecx = c.esi;  // 0042304F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00423056);  // 00423051 call 0x0011DB70
    if (c.eax == 0) {  // 00423058 jnz 0x0042306F
        c.ecx = c.esp + 0x4u;  // 0042305A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0042305E push ecx
        Push(c, 0x726AFFBu);  // 0042305F push 0x726AFFB
        c.ecx = c.esi;  // 00423064 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 00423066 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0042306F);  // 0042306A call 0x00458E10
    }
    c.esi = Pop(c);  // 0042306F pop esi
    c.ecx = Pop(c);  // 00423070 pop ecx
    return Ret(c);  // 00423071 ret
}

// ScrField_5D927CA7_PROLOGUE (00423080): (ent) key 0x5D927CA7 of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it
void ScrField_5D927CA7_PROLOGUE(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00423080 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00423084 push esi
    Push(c, c.eax);  // 00423085 push eax
    CallAt(c, 0x0011DB20, 0x0042308B);  // 00423086 call 0x0011DB20
    c.esi = c.eax;  // 0042308B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0042308D add esp, 0x04
    if (c.esi == 0) {  // 00423092 jnz 0x00423099
        c.esi = 0x922E94u;  // 00423094 mov esi, 0x922E94
    }
    Push(c, 0x5D927CA7u);  // 00423099 push 0x5D927CA7
    c.ecx = c.esi;  // 0042309E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004230A5);  // 004230A0 call 0x0011DB70
    if (c.eax == 0) {  // 004230A7 jnz 0x004230BB
        c.eax = R32(0x922EC0u);  // 004230A9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 004230AE push eax
        Push(c, 0x5D927CA7u);  // 004230AF push 0x5D927CA7
        c.ecx = c.esi;  // 004230B4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004230BB);  // 004230B6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004230BB pop esi
    return Ret(c);  // 004230BC ret
}

// BroLvl_prologue_ReturnEmptyArray (0042FCF0): (result, s) the 12-byte array result zeroed (an SEH frame), the argument string s released (ScriptString_Release); returns result
void BroLvl_prologue_ReturnEmptyArray(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0042FCF0 push 0xFFFFFFFF
    Push(c, 0x33C011u);  // 0042FCF2 push 0x33C011
    c.eax = R32(c.fs_base);  // 0042FCF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042FCFD push eax
    W32(c.fs_base, c.esp);  // 0042FCFE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0042FD05 push ecx
    c.eax = 0u;  // 0042FD06 xor eax, eax
    W32(c.esp, c.eax);  // 0042FD08 mov [esp], eax
    Push(c, c.esi);  // 0042FD0B push esi
    c.esi = R32(c.esp + 0x18u);  // 0042FD0C mov esi, [esp+0x18]
    W32(c.esi, c.eax);  // 0042FD10 mov [esi], eax
    W32(c.esi + 0x4u, c.eax);  // 0042FD12 mov [esi+0x04], eax
    W32(c.esi + 0x8u, c.eax);  // 0042FD15 mov [esi+0x08], eax
    c.ecx = c.esp + 0x24u;  // 0042FD18 lea ecx, [esp+0x24]
    W32(c.esp + 0x4u, 0x1u);  // 0042FD1C mov dword ptr [esp+0x04], 0x01
    CallAt(c, 0x0011D640, 0x0042FD29);  // 0042FD24 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0042FD29 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0042FD2D mov eax, esi
    c.esi = Pop(c);  // 0042FD2F pop esi
    W32(c.fs_base, c.ecx);  // 0042FD30 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0042FD37 add esp, 0x10
    return Ret(c);  // 0042FD3A ret
}

// BroLvl_prologue_Call437BB0WithStrings (0043FB40): (s) 0x437BB0 called with two script strings copied from the empty string (0x922E90) and from s, and a word of the frame (an SEH frame), then the argument string s released
void BroLvl_prologue_Call437BB0WithStrings(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0043FB40 push 0xFFFFFFFF
    Push(c, 0x33CA21u);  // 0043FB42 push 0x33CA21
    c.eax = R32(c.fs_base);  // 0043FB47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043FB4D push eax
    W32(c.fs_base, c.esp);  // 0043FB4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0043FB55 sub esp, 0x08
    Push(c, c.ecx);  // 0043FB58 push ecx
    c.ecx = c.esp;  // 0043FB59 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0043FB5B mov [esp+0x04], esp
    Push(c, 0x922E90u);  // 0043FB5F push 0x922E90
    W32(c.esp + 0x18u, 0x0u);  // 0043FB64 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x0043FB71);  // 0043FB6C call 0x0011D5E0
    Push(c, c.ecx);  // 0043FB71 push ecx
    c.eax = c.esp + 0x24u;  // 0043FB72 lea eax, [esp+0x24]
    c.ecx = c.esp;  // 0043FB76 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0043FB78 mov [esp+0x0C], esp
    Push(c, c.eax);  // 0043FB7C push eax
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0043FB7D mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x0043FB87);  // 0043FB82 call 0x0011D5E0
    Push(c, c.ecx);  // 0043FB87 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0043FB88 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 0043FB8C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0043FB8E mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0043FB92 mov [eax], ecx
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0043FB94 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x00437BB0, 0x0043FB9E);  // 0043FB99 call 0x00437BB0
    c.esp = c.esp + 0xCu;  // 0043FB9E add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 0043FBA1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0043FBA5 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0043FBB2);  // 0043FBAD call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0043FBB2 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0043FBB6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0043FBBD add esp, 0x14
    return Ret(c);  // 0043FBC0 ret
}

// BroLvl_prologue_DistantFlakFxThen4217B0 (00448F30): BroLvl_prologue_DistantFlakFx (0x448880) then 0x4217B0, each with the level object's +4 word (read through address 0 / 4 when the level object is 0, as the game does)
void BroLvl_prologue_DistantFlakFxThen4217B0(X86Context& c) {
    c.eax = R32(0x921CBCu);  // 00448F30 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00448F37 jz 0x00448F3E
        c.ecx = c.eax + 0x4u;  // 00448F39 lea ecx, [eax+0x04]
        goto loc_00448F40;  // 00448F3C jmp 0x00448F40
    }
    c.ecx = 0u;  // 00448F3E xor ecx, ecx
loc_00448F40:
    Push(c, c.ecx);  // 00448F40 push ecx
    c.ecx = R32(c.ecx);  // 00448F41 mov ecx, [ecx]
    c.eax = c.esp;  // 00448F43 mov eax, esp
    W32(c.eax, c.ecx);  // 00448F45 mov [eax], ecx
    CallAt(c, 0x00448880, 0x00448F4C);  // 00448F47 call 0x00448880
    c.eax = R32(0x921CBCu);  // 00448F4C mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 00448F51 add esp, 0x04
    if (c.eax != 0) {  // 00448F56 jz 0x00448F6A
        c.edx = R32(c.eax + 0x4u);  // 00448F58 mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 00448F5B add eax, 0x04
        Push(c, c.ecx);  // 00448F5E push ecx
        c.ecx = c.esp;  // 00448F5F mov ecx, esp
        W32(c.ecx, c.edx);  // 00448F61 mov [ecx], edx
        CallAt(c, 0x004217B0, 0x00448F68);  // 00448F63 call 0x004217B0
        c.ecx = Pop(c);  // 00448F68 pop ecx
        return Ret(c);  // 00448F69 ret
    }
    c.eax = 0u;  // 00448F6A xor eax, eax
    c.edx = R32(c.eax);  // 00448F6C mov edx, [eax]
    Push(c, c.ecx);  // 00448F6E push ecx
    c.ecx = c.esp;  // 00448F6F mov ecx, esp
    W32(c.ecx, c.edx);  // 00448F71 mov [ecx], edx
    CallAt(c, 0x004217B0, 0x00448F78);  // 00448F73 call 0x004217B0
    c.ecx = Pop(c);  // 00448F78 pop ecx
    return Ret(c);  // 00448F79 ret
}

// ScriptKeyTable_SetString (00458D40): (ecx table; key, s; ret 8) key set (ScriptKeyTable_Set) to a copy of the script string argument s (ScriptString_Copy into a stack slot); returns what Set returns
void ScriptKeyTable_SetString(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00458D40 push 0xFFFFFFFF
    Push(c, 0x33DD61u);  // 00458D42 push 0x33DD61
    c.eax = R32(c.fs_base);  // 00458D47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00458D4D push eax
    W32(c.fs_base, c.esp);  // 00458D4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00458D55 push ecx
    c.eax = c.esp + 0x18u;  // 00458D56 lea eax, [esp+0x18]
    Push(c, c.esi);  // 00458D5A push esi
    c.esi = c.ecx;  // 00458D5B mov esi, ecx
    W32(c.esp + 0x4u, c.eax);  // 00458D5D mov [esp+0x04], eax
    c.ecx = R32(c.esp + 0x1Cu);  // 00458D61 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00458D65 push ecx
    c.ecx = c.eax;  // 00458D66 mov ecx, eax
    W32(c.esp + 0x14u, 0x0u);  // 00458D68 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x00458D75);  // 00458D70 call 0x0011D5E0
    c.edx = R32(c.esp + 0x1Cu);  // 00458D75 mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x18u);  // 00458D79 mov eax, [esp+0x18]
    Push(c, c.edx);  // 00458D7D push edx
    Push(c, c.eax);  // 00458D7E push eax
    c.ecx = c.esi;  // 00458D7F mov ecx, esi
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00458D81 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011EA10, 0x00458D8E);  // 00458D89 call 0x0011EA10
    c.ecx = R32(c.esp + 0x8u);  // 00458D8E mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 00458D92 pop esi
    W32(c.fs_base, c.ecx);  // 00458D93 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00458D9A add esp, 0x10
    return Ret(c, 0x8);  // 00458D9D ret 0x08
}

// ScriptKeyTable_GetString (00458DA0): (ecx table; key; ret 4) the word ScriptKeyTable_Find gives for key; when it has none, key set to an empty string first (ScriptString_FromRep 0, ScriptKeyTable_SetString, then the temporary released) and what that returns given
void ScriptKeyTable_GetString(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00458DA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00458DA6 push 0xFFFFFFFF
    Push(c, 0x33DD78u);  // 00458DA8 push 0x33DD78
    Push(c, c.eax);  // 00458DAD push eax
    W32(c.fs_base, c.esp);  // 00458DAE mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00458DB5 push esi
    Push(c, c.edi);  // 00458DB6 push edi
    c.edi = R32(c.esp + 0x18u);  // 00458DB7 mov edi, [esp+0x18]
    Push(c, c.edi);  // 00458DBB push edi
    c.esi = c.ecx;  // 00458DBC mov esi, ecx
    CallAt(c, 0x0011DB70, 0x00458DC3);  // 00458DBE call 0x0011DB70
    if (c.eax == 0) {  // 00458DC5 jnz 0x00458DF7
        Push(c, c.eax);  // 00458DC7 push eax
        c.ecx = c.esp + 0x1Cu;  // 00458DC8 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011D5D0, 0x00458DD1);  // 00458DCC call 0x0011D5D0
        Push(c, c.eax);  // 00458DD1 push eax
        Push(c, c.edi);  // 00458DD2 push edi
        c.ecx = c.esi;  // 00458DD3 mov ecx, esi
        W32(c.esp + 0x18u, 0x0u);  // 00458DD5 mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x00458D40, 0x00458DE2);  // 00458DDD call 0x00458D40
        c.ecx = c.esp + 0x18u;  // 00458DE2 lea ecx, [esp+0x18]
        c.esi = c.eax;  // 00458DE6 mov esi, eax
        W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00458DE8 mov dword ptr [esp+0x10], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00458DF5);  // 00458DF0 call 0x0011D640
        c.eax = c.esi;  // 00458DF5 mov eax, esi
    }
    c.ecx = R32(c.esp + 0x8u);  // 00458DF7 mov ecx, [esp+0x08]
    c.edi = Pop(c);  // 00458DFB pop edi
    W32(c.fs_base, c.ecx);  // 00458DFC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00458E03 pop esi
    c.esp = c.esp + 0xCu;  // 00458E04 add esp, 0x0C
    return Ret(c, 0x4);  // 00458E07 ret 0x04
}

// BroLvl_prologue_Value28_CopyCtor (00458F60): (ecx dst, src; ret 4) a 0x28-byte value copied from src: words +0 to +0x1C, the script string at +0x20 by ScriptString_Copy, and +0x24; returns dst
void BroLvl_prologue_Value28_CopyCtor(X86Context& c) {
    Push(c, c.esi);  // 00458F60 push esi
    c.esi = c.ecx;  // 00458F61 mov esi, ecx
    Push(c, c.edi);  // 00458F63 push edi
    c.edi = R32(c.esp + 0xCu);  // 00458F64 mov edi, [esp+0x0C]
    c.eax = R32(c.edi);  // 00458F68 mov eax, [edi]
    W32(c.esi, c.eax);  // 00458F6A mov [esi], eax
    c.ecx = c.edi + 0x4u;  // 00458F6C lea ecx, [edi+0x04]
    c.eax = R32(c.ecx);  // 00458F6F mov eax, [ecx]
    c.edx = c.esi + 0x4u;  // 00458F71 lea edx, [esi+0x04]
    W32(c.edx, c.eax);  // 00458F74 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 00458F76 mov eax, [ecx+0x04]
    W32(c.edx + 0x4u, c.eax);  // 00458F79 mov [edx+0x04], eax
    c.ecx = R32(c.ecx + 0x8u);  // 00458F7C mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00458F7F mov [edx+0x08], ecx
    c.edx = c.edi + 0x10u;  // 00458F82 lea edx, [edi+0x10]
    c.ecx = R32(c.edx);  // 00458F85 mov ecx, [edx]
    c.eax = c.esi + 0x10u;  // 00458F87 lea eax, [esi+0x10]
    W32(c.eax, c.ecx);  // 00458F8A mov [eax], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00458F8C mov ecx, [edx+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 00458F8F mov [eax+0x04], ecx
    c.edx = R32(c.edx + 0x8u);  // 00458F92 mov edx, [edx+0x08]
    c.ecx = c.edi + 0x20u;  // 00458F95 lea ecx, [edi+0x20]
    W32(c.eax + 0x8u, c.edx);  // 00458F98 mov [eax+0x08], edx
    c.eax = R32(c.edi + 0x1Cu);  // 00458F9B mov eax, [edi+0x1C]
    Push(c, c.ecx);  // 00458F9E push ecx
    c.ecx = c.esi + 0x20u;  // 00458F9F lea ecx, [esi+0x20]
    W32(c.esi + 0x1Cu, c.eax);  // 00458FA2 mov [esi+0x1C], eax
    CallAt(c, 0x0011D5E0, 0x00458FAA);  // 00458FA5 call 0x0011D5E0
    c.edx = R32(c.edi + 0x24u);  // 00458FAA mov edx, [edi+0x24]
    c.edi = Pop(c);  // 00458FAD pop edi
    W32(c.esi + 0x24u, c.edx);  // 00458FAE mov [esi+0x24], edx
    c.eax = c.esi;  // 00458FB1 mov eax, esi
    c.esi = Pop(c);  // 00458FB3 pop esi
    return Ret(c, 0x4);  // 00458FB4 ret 0x04
}

// AeThreadFunctor6_ent_str_str_f_f_b_PROLOGUE_Ctor (004590D0): (ecx functor; the thread's arguments; ret 0x1C) a script thread functor made: vtable 0x7F4A34, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor
void AeThreadFunctor6_ent_str_str_f_f_b_PROLOGUE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004590D0 push 0xFFFFFFFF
    Push(c, 0x33DE53u);  // 004590D2 push 0x33DE53
    c.eax = R32(c.fs_base);  // 004590D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004590DD push eax
    W32(c.fs_base, c.esp);  // 004590DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004590E5 push ecx
    Push(c, c.esi);  // 004590E6 push esi
    c.esi = c.ecx;  // 004590E7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004590E9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 004590ED mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 004590F1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 004590F5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 004590F8 mov eax, [esp+0x20]
    W32(c.esi, 0x7F4A34u);  // 004590FC mov dword ptr [esi], 0x7F4A34
    c.edx = R32(c.ecx);  // 00459102 mov edx, [ecx]
    Push(c, c.eax);  // 00459104 push eax
    c.ecx = c.esi + 0xCu;  // 00459105 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 00459108 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 00459110 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x00459118);  // 00459113 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 00459118 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 0045911C push ecx
    c.ecx = c.esi + 0x10u;  // 0045911D lea ecx, [esi+0x10]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 00459120 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x0045912A);  // 00459125 call 0x0011D5E0
    c.edx = R32(c.esp + 0x28u);  // 0045912A mov edx, [esp+0x28]
    c.eax = R32(c.edx);  // 0045912E mov eax, [edx]
    c.ecx = R32(c.esp + 0x2Cu);  // 00459130 mov ecx, [esp+0x2C]
    W32(c.esi + 0x14u, c.eax);  // 00459134 mov [esi+0x14], eax
    c.edx = R32(c.ecx);  // 00459137 mov edx, [ecx]
    c.eax = R32(c.esp + 0x30u);  // 00459139 mov eax, [esp+0x30]
    W32(c.esi + 0x18u, c.edx);  // 0045913D mov [esi+0x18], edx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00459140 mov cl, byte ptr [eax]
    W8(c.esi + 0x1Cu, uint8_t((c.ecx & 0xFF)));  // 00459142 mov byte ptr [esi+0x1C], cl
    c.ecx = R32(c.esp + 0x8u);  // 00459145 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00459149 mov eax, esi
    c.esi = Pop(c);  // 0045914B pop esi
    W32(c.fs_base, c.ecx);  // 0045914C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00459153 add esp, 0x10
    return Ret(c, 0x1C);  // 00459156 ret 0x1C
}

// AeThreadFunctor2_ent_str_PROLOGUE_Ctor (004591E0): (ecx functor; the thread's arguments; ret 0xC) a script thread functor made: vtable 0x7F4A40, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor
void AeThreadFunctor2_ent_str_PROLOGUE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004591E0 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 004591E2 push 0x33E018
    c.eax = R32(c.fs_base);  // 004591E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004591ED push eax
    W32(c.fs_base, c.esp);  // 004591EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004591F5 push ecx
    Push(c, c.esi);  // 004591F6 push esi
    c.esi = c.ecx;  // 004591F7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004591F9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 004591FD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00459201 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00459205 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00459208 mov eax, [esp+0x20]
    W32(c.esi, 0x7F4A40u);  // 0045920C mov dword ptr [esi], 0x7F4A40
    c.edx = R32(c.ecx);  // 00459212 mov edx, [ecx]
    Push(c, c.eax);  // 00459214 push eax
    c.ecx = c.esi + 0xCu;  // 00459215 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 00459218 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 00459220 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x00459228);  // 00459223 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 00459228 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0045922C mov eax, esi
    c.esi = Pop(c);  // 0045922E pop esi
    W32(c.fs_base, c.ecx);  // 0045922F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00459236 add esp, 0x10
    return Ret(c, 0xC);  // 00459239 ret 0x0C
}

// AeThreadFunctor3_ent_str_f_PROLOGUE_Ctor (00459440): (ecx functor; the thread's arguments; ret 0x10) a script thread functor made: vtable 0x7F4AD0, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor
void AeThreadFunctor3_ent_str_f_PROLOGUE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00459440 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 00459442 push 0x33E018
    c.eax = R32(c.fs_base);  // 00459447 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045944D push eax
    W32(c.fs_base, c.esp);  // 0045944E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00459455 push ecx
    Push(c, c.esi);  // 00459456 push esi
    c.esi = c.ecx;  // 00459457 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00459459 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0045945D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00459461 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00459465 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00459468 mov eax, [esp+0x20]
    W32(c.esi, 0x7F4AD0u);  // 0045946C mov dword ptr [esi], 0x7F4AD0
    c.edx = R32(c.ecx);  // 00459472 mov edx, [ecx]
    Push(c, c.eax);  // 00459474 push eax
    c.ecx = c.esi + 0xCu;  // 00459475 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 00459478 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 00459480 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x00459488);  // 00459483 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 00459488 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 0045948C mov edx, [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 0045948E mov ecx, [esp+0x08]
    W32(c.esi + 0x10u, c.edx);  // 00459492 mov [esi+0x10], edx
    c.eax = c.esi;  // 00459495 mov eax, esi
    c.esi = Pop(c);  // 00459497 pop esi
    W32(c.fs_base, c.ecx);  // 00459498 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045949F add esp, 0x10
    return Ret(c, 0x10);  // 004594A2 ret 0x10
}

// AeThreadFunctor4_ent_vec_vec_vec_PROLOGUE_Ctor (00459540): (ecx functor; the thread's arguments; ret 0x14) a script thread functor made: vtable 0x7F4B0C, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor
void AeThreadFunctor4_ent_vec_vec_vec_PROLOGUE_Ctor(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 00459540 mov edx, [esp+0x08]
    c.eax = c.ecx;  // 00459544 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 00459546 mov ecx, [esp+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 0045954A mov [eax+0x04], ecx
    W32(c.eax, 0x7F4B0Cu);  // 0045954D mov dword ptr [eax], 0x7F4B0C
    c.ecx = R32(c.edx);  // 00459553 mov ecx, [edx]
    W32(c.eax + 0x8u, c.ecx);  // 00459555 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0xCu);  // 00459558 mov ecx, [esp+0x0C]
    Push(c, c.esi);  // 0045955C push esi
    c.esi = R32(c.ecx);  // 0045955D mov esi, [ecx]
    c.edx = c.eax + 0xCu;  // 0045955F lea edx, [eax+0x0C]
    W32(c.edx, c.esi);  // 00459562 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00459564 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00459567 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 0045956A mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0045956D mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x14u);  // 00459570 mov ecx, [esp+0x14]
    c.esi = R32(c.ecx);  // 00459574 mov esi, [ecx]
    c.edx = c.eax + 0x18u;  // 00459576 lea edx, [eax+0x18]
    W32(c.edx, c.esi);  // 00459579 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 0045957B mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0045957E mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00459581 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00459584 mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x18u);  // 00459587 mov ecx, [esp+0x18]
    c.esi = R32(c.ecx);  // 0045958B mov esi, [ecx]
    c.edx = c.eax + 0x24u;  // 0045958D lea edx, [eax+0x24]
    W32(c.edx, c.esi);  // 00459590 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00459592 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00459595 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00459598 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0045959B mov [edx+0x08], ecx
    c.esi = Pop(c);  // 0045959E pop esi
    return Ret(c, 0x14);  // 0045959F ret 0x14
}

// AeThreadFunctor3_ent_str_str_PROLOGUE_Ctor (004597C0): (ecx functor; the thread's arguments; ret 0x10) a script thread functor made: vtable 0x7F4B3C, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor
void AeThreadFunctor3_ent_str_str_PROLOGUE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004597C0 push 0xFFFFFFFF
    Push(c, 0x33DE53u);  // 004597C2 push 0x33DE53
    c.eax = R32(c.fs_base);  // 004597C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004597CD push eax
    W32(c.fs_base, c.esp);  // 004597CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004597D5 push ecx
    Push(c, c.esi);  // 004597D6 push esi
    c.esi = c.ecx;  // 004597D7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004597D9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 004597DD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 004597E1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 004597E5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 004597E8 mov eax, [esp+0x20]
    W32(c.esi, 0x7F4B3Cu);  // 004597EC mov dword ptr [esi], 0x7F4B3C
    c.edx = R32(c.ecx);  // 004597F2 mov edx, [ecx]
    Push(c, c.eax);  // 004597F4 push eax
    c.ecx = c.esi + 0xCu;  // 004597F5 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 004597F8 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 00459800 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x00459808);  // 00459803 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 00459808 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 0045980C push ecx
    c.ecx = c.esi + 0x10u;  // 0045980D lea ecx, [esi+0x10]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 00459810 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x0045981A);  // 00459815 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 0045981A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0045981E mov eax, esi
    c.esi = Pop(c);  // 00459820 pop esi
    W32(c.fs_base, c.ecx);  // 00459821 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00459828 add esp, 0x10
    return Ret(c, 0x10);  // 0045982B ret 0x10
}

// AeThreadFunctor5_ent_vec_f_str_f_PROLOGUE_Ctor (004598E0): (ecx functor; the thread's arguments; ret 0x18) a script thread functor made: vtable 0x7F4B54, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor
void AeThreadFunctor5_ent_vec_f_str_f_PROLOGUE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004598E0 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 004598E2 push 0x33E018
    c.eax = R32(c.fs_base);  // 004598E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004598ED push eax
    W32(c.fs_base, c.esp);  // 004598EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004598F5 push ecx
    Push(c, c.esi);  // 004598F6 push esi
    c.esi = c.ecx;  // 004598F7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004598F9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 004598FD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00459901 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00459905 mov [esi+0x04], eax
    W32(c.esi, 0x7F4B54u);  // 00459908 mov dword ptr [esi], 0x7F4B54
    c.edx = R32(c.ecx);  // 0045990E mov edx, [ecx]
    c.ecx = R32(c.esp + 0x20u);  // 00459910 mov ecx, [esp+0x20]
    W32(c.esi + 0x8u, c.edx);  // 00459914 mov [esi+0x08], edx
    c.edx = R32(c.ecx);  // 00459917 mov edx, [ecx]
    c.eax = c.esi + 0xCu;  // 00459919 lea eax, [esi+0x0C]
    W32(c.eax, c.edx);  // 0045991C mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 0045991E mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00459921 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 00459924 mov ecx, [ecx+0x08]
    c.edx = R32(c.esp + 0x24u);  // 00459927 mov edx, [esp+0x24]
    W32(c.eax + 0x8u, c.ecx);  // 0045992B mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x28u);  // 0045992E mov ecx, [esp+0x28]
    c.eax = R32(c.edx);  // 00459932 mov eax, [edx]
    Push(c, c.ecx);  // 00459934 push ecx
    c.ecx = c.esi + 0x1Cu;  // 00459935 lea ecx, [esi+0x1C]
    W32(c.esp + 0x14u, 0x0u);  // 00459938 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x18u, c.eax);  // 00459940 mov [esi+0x18], eax
    CallAt(c, 0x0011D5E0, 0x00459948);  // 00459943 call 0x0011D5E0
    c.edx = R32(c.esp + 0x2Cu);  // 00459948 mov edx, [esp+0x2C]
    c.eax = R32(c.edx);  // 0045994C mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 0045994E mov ecx, [esp+0x08]
    W32(c.esi + 0x20u, c.eax);  // 00459952 mov [esi+0x20], eax
    c.eax = c.esi;  // 00459955 mov eax, esi
    c.esi = Pop(c);  // 00459957 pop esi
    W32(c.fs_base, c.ecx);  // 00459958 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045995F add esp, 0x10
    return Ret(c, 0x18);  // 00459962 ret 0x18
}

// AeThreadFunctor4_ent_str_f_f_PROLOGUE_Ctor (004599C0): (ecx functor; the thread's arguments; ret 0x14) a script thread functor made: vtable 0x7F4B60, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor
void AeThreadFunctor4_ent_str_f_f_PROLOGUE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004599C0 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 004599C2 push 0x33E018
    c.eax = R32(c.fs_base);  // 004599C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004599CD push eax
    W32(c.fs_base, c.esp);  // 004599CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004599D5 push ecx
    Push(c, c.esi);  // 004599D6 push esi
    c.esi = c.ecx;  // 004599D7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004599D9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 004599DD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 004599E1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 004599E5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 004599E8 mov eax, [esp+0x20]
    W32(c.esi, 0x7F4B60u);  // 004599EC mov dword ptr [esi], 0x7F4B60
    c.edx = R32(c.ecx);  // 004599F2 mov edx, [ecx]
    Push(c, c.eax);  // 004599F4 push eax
    c.ecx = c.esi + 0xCu;  // 004599F5 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 004599F8 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 00459A00 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x00459A08);  // 00459A03 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 00459A08 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 00459A0C mov edx, [ecx]
    c.eax = R32(c.esp + 0x28u);  // 00459A0E mov eax, [esp+0x28]
    W32(c.esi + 0x10u, c.edx);  // 00459A12 mov [esi+0x10], edx
    c.ecx = R32(c.eax);  // 00459A15 mov ecx, [eax]
    W32(c.esi + 0x14u, c.ecx);  // 00459A17 mov [esi+0x14], ecx
    c.ecx = R32(c.esp + 0x8u);  // 00459A1A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00459A1E mov eax, esi
    c.esi = Pop(c);  // 00459A20 pop esi
    W32(c.fs_base, c.ecx);  // 00459A21 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00459A28 add esp, 0x10
    return Ret(c, 0x14);  // 00459A2B ret 0x14
}

// AeThreadFunctor4_ent_vec_f_str_PROLOGUE_Ctor (00459A70): (ecx functor; the thread's arguments; ret 0x14) a script thread functor made: vtable 0x7F4B6C, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor
void AeThreadFunctor4_ent_vec_f_str_PROLOGUE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00459A70 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 00459A72 push 0x33E018
    c.eax = R32(c.fs_base);  // 00459A77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00459A7D push eax
    W32(c.fs_base, c.esp);  // 00459A7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00459A85 push ecx
    Push(c, c.esi);  // 00459A86 push esi
    c.esi = c.ecx;  // 00459A87 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00459A89 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 00459A8D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00459A91 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00459A95 mov [esi+0x04], eax
    W32(c.esi, 0x7F4B6Cu);  // 00459A98 mov dword ptr [esi], 0x7F4B6C
    c.edx = R32(c.ecx);  // 00459A9E mov edx, [ecx]
    c.ecx = R32(c.esp + 0x20u);  // 00459AA0 mov ecx, [esp+0x20]
    W32(c.esi + 0x8u, c.edx);  // 00459AA4 mov [esi+0x08], edx
    c.edx = R32(c.ecx);  // 00459AA7 mov edx, [ecx]
    c.eax = c.esi + 0xCu;  // 00459AA9 lea eax, [esi+0x0C]
    W32(c.eax, c.edx);  // 00459AAC mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 00459AAE mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00459AB1 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 00459AB4 mov ecx, [ecx+0x08]
    c.edx = R32(c.esp + 0x24u);  // 00459AB7 mov edx, [esp+0x24]
    W32(c.eax + 0x8u, c.ecx);  // 00459ABB mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x28u);  // 00459ABE mov ecx, [esp+0x28]
    c.eax = R32(c.edx);  // 00459AC2 mov eax, [edx]
    Push(c, c.ecx);  // 00459AC4 push ecx
    c.ecx = c.esi + 0x1Cu;  // 00459AC5 lea ecx, [esi+0x1C]
    W32(c.esp + 0x14u, 0x0u);  // 00459AC8 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x18u, c.eax);  // 00459AD0 mov [esi+0x18], eax
    CallAt(c, 0x0011D5E0, 0x00459AD8);  // 00459AD3 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 00459AD8 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00459ADC mov eax, esi
    c.esi = Pop(c);  // 00459ADE pop esi
    W32(c.fs_base, c.ecx);  // 00459ADF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00459AE6 add esp, 0x10
    return Ret(c, 0x14);  // 00459AE9 ret 0x14
}

// AeThreadFunctor3_ent_ent_str_PROLOGUE_Ctor (00459B70): (ecx functor; the thread's arguments; ret 0x10) a script thread functor made: vtable 0x7F4B9C, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor
void AeThreadFunctor3_ent_ent_str_PROLOGUE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00459B70 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 00459B72 push 0x33E018
    c.eax = R32(c.fs_base);  // 00459B77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00459B7D push eax
    W32(c.fs_base, c.esp);  // 00459B7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00459B85 push ecx
    Push(c, c.esi);  // 00459B86 push esi
    c.esi = c.ecx;  // 00459B87 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00459B89 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 00459B8D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00459B91 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00459B95 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00459B98 mov eax, [esp+0x20]
    W32(c.esi, 0x7F4B9Cu);  // 00459B9C mov dword ptr [esi], 0x7F4B9C
    c.edx = R32(c.ecx);  // 00459BA2 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 00459BA4 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 00459BA7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 00459BA9 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 00459BAD mov [esi+0x0C], ecx
    Push(c, c.edx);  // 00459BB0 push edx
    c.ecx = c.esi + 0x10u;  // 00459BB1 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 00459BB4 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x00459BC1);  // 00459BBC call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 00459BC1 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00459BC5 mov eax, esi
    c.esi = Pop(c);  // 00459BC7 pop esi
    W32(c.fs_base, c.ecx);  // 00459BC8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00459BCF add esp, 0x10
    return Ret(c, 0x10);  // 00459BD2 ret 0x10
}

// AeThreadFunctor3_ent_vec_str_PROLOGUE_Ctor (00459DC0): (ecx functor; the thread's arguments; ret 0x10) a script thread functor made: vtable 0x7F4C2C, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor
void AeThreadFunctor3_ent_vec_str_PROLOGUE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00459DC0 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 00459DC2 push 0x33E018
    c.eax = R32(c.fs_base);  // 00459DC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00459DCD push eax
    W32(c.fs_base, c.esp);  // 00459DCE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00459DD5 push ecx
    Push(c, c.esi);  // 00459DD6 push esi
    c.esi = c.ecx;  // 00459DD7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00459DD9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 00459DDD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00459DE1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00459DE5 mov [esi+0x04], eax
    W32(c.esi, 0x7F4C2Cu);  // 00459DE8 mov dword ptr [esi], 0x7F4C2C
    c.edx = R32(c.ecx);  // 00459DEE mov edx, [ecx]
    c.ecx = R32(c.esp + 0x20u);  // 00459DF0 mov ecx, [esp+0x20]
    W32(c.esi + 0x8u, c.edx);  // 00459DF4 mov [esi+0x08], edx
    c.edx = R32(c.ecx);  // 00459DF7 mov edx, [ecx]
    c.eax = c.esi + 0xCu;  // 00459DF9 lea eax, [esi+0x0C]
    W32(c.eax, c.edx);  // 00459DFC mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 00459DFE mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00459E01 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 00459E04 mov ecx, [ecx+0x08]
    c.edx = R32(c.esp + 0x24u);  // 00459E07 mov edx, [esp+0x24]
    W32(c.eax + 0x8u, c.ecx);  // 00459E0B mov [eax+0x08], ecx
    Push(c, c.edx);  // 00459E0E push edx
    c.ecx = c.esi + 0x18u;  // 00459E0F lea ecx, [esi+0x18]
    W32(c.esp + 0x14u, 0x0u);  // 00459E12 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x00459E1F);  // 00459E1A call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 00459E1F mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00459E23 mov eax, esi
    c.esi = Pop(c);  // 00459E25 pop esi
    W32(c.fs_base, c.ecx);  // 00459E26 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00459E2D add esp, 0x10
    return Ret(c, 0x10);  // 00459E30 ret 0x10
}

// AeThreadFunctor3_ent_b_str_PROLOGUE_Ctor (00459E90): (ecx functor; the thread's arguments; ret 0x10) a script thread functor made: vtable 0x7F4C38, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor
void AeThreadFunctor3_ent_b_str_PROLOGUE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00459E90 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 00459E92 push 0x33E018
    c.eax = R32(c.fs_base);  // 00459E97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00459E9D push eax
    W32(c.fs_base, c.esp);  // 00459E9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00459EA5 push ecx
    Push(c, c.esi);  // 00459EA6 push esi
    c.esi = c.ecx;  // 00459EA7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00459EA9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 00459EAD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00459EB1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00459EB5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00459EB8 mov eax, [esp+0x20]
    W32(c.esi, 0x7F4C38u);  // 00459EBC mov dword ptr [esi], 0x7F4C38
    c.edx = R32(c.ecx);  // 00459EC2 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 00459EC4 mov [esi+0x08], edx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00459EC7 mov cl, byte ptr [eax]
    c.edx = R32(c.esp + 0x24u);  // 00459EC9 mov edx, [esp+0x24]
    W8(c.esi + 0xCu, uint8_t((c.ecx & 0xFF)));  // 00459ECD mov byte ptr [esi+0x0C], cl
    Push(c, c.edx);  // 00459ED0 push edx
    c.ecx = c.esi + 0x10u;  // 00459ED1 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 00459ED4 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x00459EE1);  // 00459EDC call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 00459EE1 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00459EE5 mov eax, esi
    c.esi = Pop(c);  // 00459EE7 pop esi
    W32(c.fs_base, c.ecx);  // 00459EE8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00459EEF add esp, 0x10
    return Ret(c, 0x10);  // 00459EF2 ret 0x10
}

// AeThreadFunctor7_ent_hash_vec_vec_hash_f_f_PROLOGUE_Ctor (0045A070): (ecx functor; the thread's arguments; ret 0x20) a script thread functor made: vtable 0x7F4C5C, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor
void AeThreadFunctor7_ent_hash_vec_vec_hash_f_f_PROLOGUE_Ctor(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 0045A070 mov edx, [esp+0x08]
    c.eax = c.ecx;  // 0045A074 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 0045A076 mov ecx, [esp+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 0045A07A mov [eax+0x04], ecx
    W32(c.eax, 0x7F4C5Cu);  // 0045A07D mov dword ptr [eax], 0x7F4C5C
    c.ecx = R32(c.edx);  // 0045A083 mov ecx, [edx]
    c.edx = R32(c.esp + 0xCu);  // 0045A085 mov edx, [esp+0x0C]
    W32(c.eax + 0x8u, c.ecx);  // 0045A089 mov [eax+0x08], ecx
    c.ecx = R32(c.edx);  // 0045A08C mov ecx, [edx]
    W32(c.eax + 0xCu, c.ecx);  // 0045A08E mov [eax+0x0C], ecx
    c.ecx = R32(c.esp + 0x10u);  // 0045A091 mov ecx, [esp+0x10]
    Push(c, c.esi);  // 0045A095 push esi
    c.esi = R32(c.ecx);  // 0045A096 mov esi, [ecx]
    c.edx = c.eax + 0x10u;  // 0045A098 lea edx, [eax+0x10]
    W32(c.edx, c.esi);  // 0045A09B mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 0045A09D mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0045A0A0 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 0045A0A3 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0045A0A6 mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045A0A9 mov ecx, [esp+0x18]
    c.esi = R32(c.ecx);  // 0045A0AD mov esi, [ecx]
    c.edx = c.eax + 0x1Cu;  // 0045A0AF lea edx, [eax+0x1C]
    W32(c.edx, c.esi);  // 0045A0B2 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 0045A0B4 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0045A0B7 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 0045A0BA mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0045A0BD mov [edx+0x08], ecx
    c.edx = R32(c.esp + 0x1Cu);  // 0045A0C0 mov edx, [esp+0x1C]
    c.ecx = R32(c.edx);  // 0045A0C4 mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0045A0C6 mov edx, [esp+0x20]
    W32(c.eax + 0x28u, c.ecx);  // 0045A0CA mov [eax+0x28], ecx
    c.ecx = R32(c.edx);  // 0045A0CD mov ecx, [edx]
    c.edx = R32(c.esp + 0x24u);  // 0045A0CF mov edx, [esp+0x24]
    W32(c.eax + 0x2Cu, c.ecx);  // 0045A0D3 mov [eax+0x2C], ecx
    c.ecx = R32(c.edx);  // 0045A0D6 mov ecx, [edx]
    W32(c.eax + 0x30u, c.ecx);  // 0045A0D8 mov [eax+0x30], ecx
    c.esi = Pop(c);  // 0045A0DB pop esi
    return Ret(c, 0x20);  // 0045A0DC ret 0x20
}

// AeThreadFunctor9_ent_hash_vec_i_i_f_f_f_f_PROLOGUE_Ctor (0045A140): (ecx functor; the thread's arguments; ret 0x28) a script thread functor made: vtable 0x7F4C68, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor
void AeThreadFunctor9_ent_hash_vec_i_i_f_f_f_f_PROLOGUE_Ctor(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 0045A140 mov edx, [esp+0x08]
    c.eax = c.ecx;  // 0045A144 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 0045A146 mov ecx, [esp+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 0045A14A mov [eax+0x04], ecx
    W32(c.eax, 0x7F4C68u);  // 0045A14D mov dword ptr [eax], 0x7F4C68
    c.ecx = R32(c.edx);  // 0045A153 mov ecx, [edx]
    c.edx = R32(c.esp + 0xCu);  // 0045A155 mov edx, [esp+0x0C]
    W32(c.eax + 0x8u, c.ecx);  // 0045A159 mov [eax+0x08], ecx
    c.ecx = R32(c.edx);  // 0045A15C mov ecx, [edx]
    W32(c.eax + 0xCu, c.ecx);  // 0045A15E mov [eax+0x0C], ecx
    c.ecx = R32(c.esp + 0x10u);  // 0045A161 mov ecx, [esp+0x10]
    Push(c, c.esi);  // 0045A165 push esi
    c.esi = R32(c.ecx);  // 0045A166 mov esi, [ecx]
    c.edx = c.eax + 0x10u;  // 0045A168 lea edx, [eax+0x10]
    W32(c.edx, c.esi);  // 0045A16B mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 0045A16D mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0045A170 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 0045A173 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0045A176 mov [edx+0x08], ecx
    c.edx = R32(c.esp + 0x18u);  // 0045A179 mov edx, [esp+0x18]
    c.ecx = R32(c.edx);  // 0045A17D mov ecx, [edx]
    c.edx = R32(c.esp + 0x1Cu);  // 0045A17F mov edx, [esp+0x1C]
    W32(c.eax + 0x1Cu, c.ecx);  // 0045A183 mov [eax+0x1C], ecx
    c.ecx = R32(c.edx);  // 0045A186 mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0045A188 mov edx, [esp+0x20]
    W32(c.eax + 0x20u, c.ecx);  // 0045A18C mov [eax+0x20], ecx
    c.ecx = R32(c.edx);  // 0045A18F mov ecx, [edx]
    c.edx = R32(c.esp + 0x24u);  // 0045A191 mov edx, [esp+0x24]
    W32(c.eax + 0x24u, c.ecx);  // 0045A195 mov [eax+0x24], ecx
    c.ecx = R32(c.edx);  // 0045A198 mov ecx, [edx]
    c.edx = R32(c.esp + 0x28u);  // 0045A19A mov edx, [esp+0x28]
    W32(c.eax + 0x28u, c.ecx);  // 0045A19E mov [eax+0x28], ecx
    c.ecx = R32(c.edx);  // 0045A1A1 mov ecx, [edx]
    c.edx = R32(c.esp + 0x2Cu);  // 0045A1A3 mov edx, [esp+0x2C]
    W32(c.eax + 0x2Cu, c.ecx);  // 0045A1A7 mov [eax+0x2C], ecx
    c.ecx = R32(c.edx);  // 0045A1AA mov ecx, [edx]
    W32(c.eax + 0x30u, c.ecx);  // 0045A1AC mov [eax+0x30], ecx
    c.esi = Pop(c);  // 0045A1AF pop esi
    return Ret(c, 0x28);  // 0045A1B0 ret 0x28
}

// BroLvl_prologue_Value28_Clone (0045BC20): (src) a 0x28-byte value in script memory (Scr_Alloc 0x28, align 4) copied from src by 0x458F60 (an SEH frame), or 0
void BroLvl_prologue_Value28_Clone(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045BC20 push 0xFFFFFFFF
    Push(c, 0x33DE8Bu);  // 0045BC22 push 0x33DE8B
    c.eax = R32(c.fs_base);  // 0045BC27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045BC2D push eax
    W32(c.fs_base, c.esp);  // 0045BC2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045BC35 push ecx
    Push(c, 0x4u);  // 0045BC36 push 0x04
    Push(c, 0x28u);  // 0045BC38 push 0x28
    CallAt(c, 0x002FB3D0, 0x0045BC3F);  // 0045BC3A call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0045BC3F add esp, 0x08
    W32(c.esp, c.eax);  // 0045BC42 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x1u);  // 0045BC47 mov dword ptr [esp+0x0C], 0x01
    if (ua != 0) {  // 0045BC4F jz 0x0045BC6C
        c.ecx = R32(c.esp + 0x14u);  // 0045BC51 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 0045BC55 push ecx
        c.ecx = c.eax;  // 0045BC56 mov ecx, eax
        CallAt(c, 0x00458F60, 0x0045BC5D);  // 0045BC58 call 0x00458F60
        c.ecx = R32(c.esp + 0x4u);  // 0045BC5D mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 0045BC61 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 0045BC68 add esp, 0x10
        return Ret(c);  // 0045BC6B ret
    }
    c.ecx = R32(c.esp + 0x4u);  // 0045BC6C mov ecx, [esp+0x04]
    c.eax = 0u;  // 0045BC70 xor eax, eax
    W32(c.fs_base, c.ecx);  // 0045BC72 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045BC79 add esp, 0x10
    return Ret(c);  // 0045BC7C ret
}

// BroLvl_prologue_Value28_Ctor (0045BCD0): (ecx v) a 0x28-byte value set to its defaults: +0 = 0, the script strings at +4 and +0xC empty (ScriptString_FromRep 0), +8 the word at 0x922EB4, +0x10 and +0x14 the word at 0x922EC0, +0x18 the float at 0x922EAC (an SEH frame); returns v
void BroLvl_prologue_Value28_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045BCD0 push 0xFFFFFFFF
    Push(c, 0x33DDBBu);  // 0045BCD2 push 0x33DDBB
    c.eax = R32(c.fs_base);  // 0045BCD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045BCDD push eax
    W32(c.fs_base, c.esp);  // 0045BCDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045BCE5 push ecx
    Push(c, c.esi);  // 0045BCE6 push esi
    c.esi = c.ecx;  // 0045BCE7 mov esi, ecx
    Push(c, 0x0u);  // 0045BCE9 push 0x00
    c.ecx = c.esi + 0x4u;  // 0045BCEB lea ecx, [esi+0x04]
    W32(c.esp + 0x8u, c.esi);  // 0045BCEE mov [esp+0x08], esi
    W32(c.esi, 0x0u);  // 0045BCF2 mov dword ptr [esi], 0x00
    CallAt(c, 0x0011D5D0, 0x0045BCFD);  // 0045BCF8 call 0x0011D5D0
    c.eax = R32(0x922EB4u);  // 0045BCFD mov eax, [0x00922EB4]
    Push(c, 0x0u);  // 0045BD02 push 0x00
    c.ecx = c.esi + 0xCu;  // 0045BD04 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 0045BD07 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.eax);  // 0045BD0F mov [esi+0x08], eax
    CallAt(c, 0x0011D5D0, 0x0045BD17);  // 0045BD12 call 0x0011D5D0
    c.ecx = R32(0x922EC0u);  // 0045BD17 mov ecx, [0x00922EC0]
    W32(c.esi + 0x10u, c.ecx);  // 0045BD1D mov [esi+0x10], ecx
    c.edx = R32(0x922EC0u);  // 0045BD20 mov edx, [0x00922EC0]
    c.ecx = R32(c.esp + 0x8u);  // 0045BD26 mov ecx, [esp+0x08]
    W32(c.esi + 0x14u, c.edx);  // 0045BD2A mov [esi+0x14], edx
    LoadSS(c, 0, R32(0x922EACu));  // 0045BD2D movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 0045BD35 movss [esi+0x18], xmm0
    c.eax = c.esi;  // 0045BD3A mov eax, esi
    c.esi = Pop(c);  // 0045BD3C pop esi
    W32(c.fs_base, c.ecx);  // 0045BD3D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045BD44 add esp, 0x10
    return Ret(c);  // 0045BD47 ret
}

// AeThreadFunctor6_ent_str_str_i_str_str_PROLOGUE_Dtor (0045BEA0): (ecx functor) its script strings at +0x1C, +0x18, +0x10 and +0xC released in turn (ScriptString_Release) and its vtable set to 0x7F48D4 (an SEH frame)
void AeThreadFunctor6_ent_str_str_i_str_str_PROLOGUE_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045BEA0 push 0xFFFFFFFF
    Push(c, 0x33DDF9u);  // 0045BEA2 push 0x33DDF9
    c.eax = R32(c.fs_base);  // 0045BEA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045BEAD push eax
    W32(c.fs_base, c.esp);  // 0045BEAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045BEB5 push ecx
    Push(c, c.esi);  // 0045BEB6 push esi
    c.esi = c.ecx;  // 0045BEB7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0045BEB9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x1Cu;  // 0045BEBD lea ecx, [esi+0x1C]
    W32(c.esp + 0x10u, 0x3u);  // 0045BEC0 mov dword ptr [esp+0x10], 0x03
    CallAt(c, 0x0011D640, 0x0045BECD);  // 0045BEC8 call 0x0011D640
    c.ecx = c.esi + 0x18u;  // 0045BECD lea ecx, [esi+0x18]
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0045BED0 mov byte ptr [esp+0x10], 0x02
    CallAt(c, 0x0011D640, 0x0045BEDA);  // 0045BED5 call 0x0011D640
    c.ecx = c.esi + 0x10u;  // 0045BEDA lea ecx, [esi+0x10]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0045BEDD mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0045BEE7);  // 0045BEE2 call 0x0011D640
    c.ecx = c.esi + 0xCu;  // 0045BEE7 lea ecx, [esi+0x0C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0045BEEA mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0045BEF4);  // 0045BEEF call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0045BEF4 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0045BEF8 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0045BEFE pop esi
    W32(c.fs_base, c.ecx);  // 0045BEFF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045BF06 add esp, 0x10
    return Ret(c);  // 0045BF09 ret
}

// AeThreadFunctor_PROLOGUE_Dtor (0045BF10): (ecx functor) its script strings at +0x10 and +0xC released (ScriptString_Release) and its vtable set to 0x7F48D4 (an SEH frame)
void AeThreadFunctor_PROLOGUE_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045BF10 push 0xFFFFFFFF
    Push(c, 0x33DE53u);  // 0045BF12 push 0x33DE53
    c.eax = R32(c.fs_base);  // 0045BF17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045BF1D push eax
    W32(c.fs_base, c.esp);  // 0045BF1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045BF25 push ecx
    Push(c, c.esi);  // 0045BF26 push esi
    c.esi = c.ecx;  // 0045BF27 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0045BF29 mov [esp+0x04], esi
    c.ecx = c.esi + 0x10u;  // 0045BF2D lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0x1u);  // 0045BF30 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0045BF3D);  // 0045BF38 call 0x0011D640
    c.ecx = c.esi + 0xCu;  // 0045BF3D lea ecx, [esi+0x0C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0045BF40 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0045BF4A);  // 0045BF45 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0045BF4A mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0045BF4E mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0045BF54 pop esi
    W32(c.fs_base, c.ecx);  // 0045BF55 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045BF5C add esp, 0x10
    return Ret(c);  // 0045BF5F ret
}

// BroLvl_prologue_KeyTable_SetArrayCopy (0045CBA0): (ecx table; key, src; ret 8) a new 12-byte array (Scr_Alloc 0xC, zeroed, 0x45C740 from src; 0 when none could be had) put under key (ScriptKeyTable_Set) (an SEH frame)
void BroLvl_prologue_KeyTable_SetArrayCopy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0045CBA0 push 0xFFFFFFFF
    Push(c, 0x33DE8Bu);  // 0045CBA2 push 0x33DE8B
    c.eax = R32(c.fs_base);  // 0045CBA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045CBAD push eax
    W32(c.fs_base, c.esp);  // 0045CBAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045CBB5 push ecx
    Push(c, c.esi);  // 0045CBB6 push esi
    Push(c, c.edi);  // 0045CBB7 push edi
    Push(c, 0x4u);  // 0045CBB8 push 0x04
    Push(c, 0xCu);  // 0045CBBA push 0x0C
    c.edi = c.ecx;  // 0045CBBC mov edi, ecx
    CallAt(c, 0x002FB3D0, 0x0045CBC3);  // 0045CBBE call 0x002FB3D0
    c.esi = c.eax;  // 0045CBC3 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0045CBC5 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 0045CBC8 mov [esp+0x08], esi
    c.eax = 0u;  // 0045CBCC xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x14u, 0x1u);  // 0045CBD0 mov dword ptr [esp+0x14], 0x01
    if (ua != ub) {  // 0045CBD8 jz 0x0045CBF0
        W32(c.esi, c.eax);  // 0045CBDA mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 0045CBDC mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 0045CBDF mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x20u);  // 0045CBE2 mov eax, [esp+0x20]
        Push(c, c.eax);  // 0045CBE6 push eax
        c.ecx = c.esi;  // 0045CBE7 mov ecx, esi
        CallAt(c, 0x0045C740, 0x0045CBEE);  // 0045CBE9 call 0x0045C740
        goto loc_0045CBF2;  // 0045CBEE jmp 0x0045CBF2
    }
    c.esi = 0u;  // 0045CBF0 xor esi, esi
loc_0045CBF2:
    c.ecx = R32(c.esp + 0x1Cu);  // 0045CBF2 mov ecx, [esp+0x1C]
    Push(c, c.esi);  // 0045CBF6 push esi
    Push(c, c.ecx);  // 0045CBF7 push ecx
    c.ecx = c.edi;  // 0045CBF8 mov ecx, edi
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0045CBFA mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011EA10, 0x0045CC07);  // 0045CC02 call 0x0011EA10
    c.ecx = R32(c.esp + 0xCu);  // 0045CC07 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0045CC0B pop edi
    c.esi = Pop(c);  // 0045CC0C pop esi
    W32(c.fs_base, c.ecx);  // 0045CC0D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045CC14 add esp, 0x10
    return Ret(c, 0x8);  // 0045CC17 ret 0x08
}

// BroLvl_prologue_KeyTable_GetArrayOrAdd (0045CC20): (ecx table; key; ret 4) the word ScriptKeyTable_Find gives for key; when it has none, an empty array put under key first (0x45CBA0) (an SEH frame)
void BroLvl_prologue_KeyTable_GetArrayOrAdd(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0045CC20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0045CC26 push 0xFFFFFFFF
    Push(c, 0x33DF08u);  // 0045CC28 push 0x33DF08
    Push(c, c.eax);  // 0045CC2D push eax
    W32(c.fs_base, c.esp);  // 0045CC2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0045CC35 sub esp, 0x0C
    Push(c, c.esi);  // 0045CC38 push esi
    Push(c, c.edi);  // 0045CC39 push edi
    c.edi = R32(c.esp + 0x24u);  // 0045CC3A mov edi, [esp+0x24]
    Push(c, c.edi);  // 0045CC3E push edi
    c.esi = c.ecx;  // 0045CC3F mov esi, ecx
    CallAt(c, 0x0011DB70, 0x0045CC46);  // 0045CC41 call 0x0011DB70
    c.ecx = 0u;  // 0045CC46 xor ecx, ecx
    if (c.eax == c.ecx) {  // 0045CC4A jnz 0x0045CC69
        W32(c.esp + 0x8u, c.ecx);  // 0045CC4C mov [esp+0x08], ecx
        W32(c.esp + 0xCu, c.ecx);  // 0045CC50 mov [esp+0x0C], ecx
        W32(c.esp + 0x10u, c.ecx);  // 0045CC54 mov [esp+0x10], ecx
        c.eax = c.esp + 0x8u;  // 0045CC58 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0045CC5C push eax
        W32(c.esp + 0x20u, c.ecx);  // 0045CC5D mov [esp+0x20], ecx
        Push(c, c.edi);  // 0045CC61 push edi
        c.ecx = c.esi;  // 0045CC62 mov ecx, esi
        CallAt(c, 0x0045CBA0, 0x0045CC69);  // 0045CC64 call 0x0045CBA0
    }
    c.ecx = R32(c.esp + 0x14u);  // 0045CC69 mov ecx, [esp+0x14]
    c.eax = R32(c.eax);  // 0045CC6D mov eax, [eax]
    c.edi = Pop(c);  // 0045CC6F pop edi
    c.esi = Pop(c);  // 0045CC70 pop esi
    W32(c.fs_base, c.ecx);  // 0045CC71 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0045CC78 add esp, 0x18
    return Ret(c, 0x4);  // 0045CC7B ret 0x04
}

// ScriptKeyTable_SetArray (0045CC80): (ecx table; key, src; ret 8) a new 12-byte array (Scr_Alloc 0xC, zeroed, DynArray_Assign4_PROLOGUE from src; 0 when none could be had) put under key (ScriptKeyTable_Set) (an SEH frame)
void ScriptKeyTable_SetArray(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0045CC80 push 0xFFFFFFFF
    Push(c, 0x33DE8Bu);  // 0045CC82 push 0x33DE8B
    c.eax = R32(c.fs_base);  // 0045CC87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045CC8D push eax
    W32(c.fs_base, c.esp);  // 0045CC8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045CC95 push ecx
    Push(c, c.esi);  // 0045CC96 push esi
    Push(c, c.edi);  // 0045CC97 push edi
    Push(c, 0x4u);  // 0045CC98 push 0x04
    Push(c, 0xCu);  // 0045CC9A push 0x0C
    c.edi = c.ecx;  // 0045CC9C mov edi, ecx
    CallAt(c, 0x002FB3D0, 0x0045CCA3);  // 0045CC9E call 0x002FB3D0
    c.esi = c.eax;  // 0045CCA3 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0045CCA5 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 0045CCA8 mov [esp+0x08], esi
    c.eax = 0u;  // 0045CCAC xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x14u, 0x1u);  // 0045CCB0 mov dword ptr [esp+0x14], 0x01
    if (ua != ub) {  // 0045CCB8 jz 0x0045CCD0
        W32(c.esi, c.eax);  // 0045CCBA mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 0045CCBC mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 0045CCBF mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x20u);  // 0045CCC2 mov eax, [esp+0x20]
        Push(c, c.eax);  // 0045CCC6 push eax
        c.ecx = c.esi;  // 0045CCC7 mov ecx, esi
        CallAt(c, 0x0045C270, 0x0045CCCE);  // 0045CCC9 call 0x0045C270
        goto loc_0045CCD2;  // 0045CCCE jmp 0x0045CCD2
    }
    c.esi = 0u;  // 0045CCD0 xor esi, esi
loc_0045CCD2:
    c.ecx = R32(c.esp + 0x1Cu);  // 0045CCD2 mov ecx, [esp+0x1C]
    Push(c, c.esi);  // 0045CCD6 push esi
    Push(c, c.ecx);  // 0045CCD7 push ecx
    c.ecx = c.edi;  // 0045CCD8 mov ecx, edi
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0045CCDA mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011EA10, 0x0045CCE7);  // 0045CCE2 call 0x0011EA10
    c.ecx = R32(c.esp + 0xCu);  // 0045CCE7 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0045CCEB pop edi
    c.esi = Pop(c);  // 0045CCEC pop esi
    W32(c.fs_base, c.ecx);  // 0045CCED mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045CCF4 add esp, 0x10
    return Ret(c, 0x8);  // 0045CCF7 ret 0x08
}

// ScriptKeyTable_GetArrayCopy (0045CD00): (ecx table; result, key; ret 8) result = a copy (DynArray_Assign4_PROLOGUE) of the array under key, or an empty array when the key is missing (ScriptKeyTable_Find); returns result
void ScriptKeyTable_GetArrayCopy(X86Context& c) {
    Push(c, c.ecx);  // 0045CD00 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0045CD01 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 0045CD05 push edi
    c.edi = 0u;  // 0045CD06 xor edi, edi
    Push(c, c.eax);  // 0045CD08 push eax
    W32(c.esp + 0x8u, c.edi);  // 0045CD09 mov [esp+0x08], edi
    CallAt(c, 0x0011DB70, 0x0045CD12);  // 0045CD0D call 0x0011DB70
    if (c.eax != c.edi) {  // 0045CD14 jz 0x0045CD35
        c.eax = R32(c.eax);  // 0045CD16 mov eax, [eax]
        Push(c, c.esi);  // 0045CD18 push esi
        c.esi = R32(c.esp + 0x10u);  // 0045CD19 mov esi, [esp+0x10]
        Push(c, c.eax);  // 0045CD1D push eax
        c.ecx = c.esi;  // 0045CD1E mov ecx, esi
        W32(c.esi, c.edi);  // 0045CD20 mov [esi], edi
        W32(c.esi + 0x4u, c.edi);  // 0045CD22 mov [esi+0x04], edi
        W32(c.esi + 0x8u, c.edi);  // 0045CD25 mov [esi+0x08], edi
        CallAt(c, 0x0045C270, 0x0045CD2D);  // 0045CD28 call 0x0045C270
        c.eax = c.esi;  // 0045CD2D mov eax, esi
        c.esi = Pop(c);  // 0045CD2F pop esi
        c.edi = Pop(c);  // 0045CD30 pop edi
        c.ecx = Pop(c);  // 0045CD31 pop ecx
        return Ret(c, 0x8);  // 0045CD32 ret 0x08
    }
    c.eax = R32(c.esp + 0xCu);  // 0045CD35 mov eax, [esp+0x0C]
    W32(c.eax, c.edi);  // 0045CD39 mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 0045CD3B mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 0045CD3E mov [eax+0x08], edi
    c.edi = Pop(c);  // 0045CD41 pop edi
    c.ecx = Pop(c);  // 0045CD42 pop ecx
    return Ret(c, 0x8);  // 0045CD43 ret 0x08
}

// ScriptKeyTable_GetArray (0045CD50): (ecx table; key; ret 4) the array under key: the word ScriptKeyTable_Find gives, an empty array put under key first (ScriptKeyTable_SetArray) when missing (an SEH frame)
void ScriptKeyTable_GetArray(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0045CD50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0045CD56 push 0xFFFFFFFF
    Push(c, 0x33DF28u);  // 0045CD58 push 0x33DF28
    Push(c, c.eax);  // 0045CD5D push eax
    W32(c.fs_base, c.esp);  // 0045CD5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0045CD65 sub esp, 0x0C
    Push(c, c.esi);  // 0045CD68 push esi
    Push(c, c.edi);  // 0045CD69 push edi
    c.edi = R32(c.esp + 0x24u);  // 0045CD6A mov edi, [esp+0x24]
    Push(c, c.edi);  // 0045CD6E push edi
    c.esi = c.ecx;  // 0045CD6F mov esi, ecx
    CallAt(c, 0x0011DB70, 0x0045CD76);  // 0045CD71 call 0x0011DB70
    c.ecx = 0u;  // 0045CD76 xor ecx, ecx
    if (c.eax == c.ecx) {  // 0045CD7A jnz 0x0045CD99
        W32(c.esp + 0x8u, c.ecx);  // 0045CD7C mov [esp+0x08], ecx
        W32(c.esp + 0xCu, c.ecx);  // 0045CD80 mov [esp+0x0C], ecx
        W32(c.esp + 0x10u, c.ecx);  // 0045CD84 mov [esp+0x10], ecx
        c.eax = c.esp + 0x8u;  // 0045CD88 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0045CD8C push eax
        W32(c.esp + 0x20u, c.ecx);  // 0045CD8D mov [esp+0x20], ecx
        Push(c, c.edi);  // 0045CD91 push edi
        c.ecx = c.esi;  // 0045CD92 mov ecx, esi
        CallAt(c, 0x0045CC80, 0x0045CD99);  // 0045CD94 call 0x0045CC80
    }
    c.ecx = R32(c.esp + 0x14u);  // 0045CD99 mov ecx, [esp+0x14]
    c.eax = R32(c.eax);  // 0045CD9D mov eax, [eax]
    c.edi = Pop(c);  // 0045CD9F pop edi
    c.esi = Pop(c);  // 0045CDA0 pop esi
    W32(c.fs_base, c.ecx);  // 0045CDA1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0045CDA8 add esp, 0x18
    return Ret(c, 0x4);  // 0045CDAB ret 0x04
}

// BroLvl_prologue_NewArrayCopy_45C270 (0045CFD0): (src) a new 12-byte array in script memory (Scr_Alloc 0xC, align 4) zeroed and filled from src by DynArray_Assign4_PROLOGUE (an SEH frame); returns it, or 0
void BroLvl_prologue_NewArrayCopy_45C270(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0045CFD0 push 0xFFFFFFFF
    Push(c, 0x33DE8Bu);  // 0045CFD2 push 0x33DE8B
    c.eax = R32(c.fs_base);  // 0045CFD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045CFDD push eax
    W32(c.fs_base, c.esp);  // 0045CFDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045CFE5 push ecx
    Push(c, c.esi);  // 0045CFE6 push esi
    Push(c, 0x4u);  // 0045CFE7 push 0x04
    Push(c, 0xCu);  // 0045CFE9 push 0x0C
    CallAt(c, 0x002FB3D0, 0x0045CFF0);  // 0045CFEB call 0x002FB3D0
    c.esi = c.eax;  // 0045CFF0 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0045CFF2 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0045CFF5 mov [esp+0x04], esi
    c.eax = 0u;  // 0045CFF9 xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x10u, 0x1u);  // 0045CFFD mov dword ptr [esp+0x10], 0x01
    if (ua != ub) {  // 0045D005 jz 0x0045D01D
        W32(c.esi, c.eax);  // 0045D007 mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 0045D009 mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 0045D00C mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x18u);  // 0045D00F mov eax, [esp+0x18]
        Push(c, c.eax);  // 0045D013 push eax
        c.ecx = c.esi;  // 0045D014 mov ecx, esi
        CallAt(c, 0x0045C270, 0x0045D01B);  // 0045D016 call 0x0045C270
        c.eax = c.esi;  // 0045D01B mov eax, esi
    }
    c.ecx = R32(c.esp + 0x8u);  // 0045D01D mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0045D021 pop esi
    W32(c.fs_base, c.ecx);  // 0045D022 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045D029 add esp, 0x10
    return Ret(c);  // 0045D02C ret
}

// BroLvl_prologue_NewArrayCopy_45C410 (0045D030): (src) a new 12-byte array in script memory (Scr_Alloc 0xC, align 4) zeroed and filled from src by DynArray_Assign12_PROLOGUE (an SEH frame); returns it, or 0
void BroLvl_prologue_NewArrayCopy_45C410(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0045D030 push 0xFFFFFFFF
    Push(c, 0x33DE8Bu);  // 0045D032 push 0x33DE8B
    c.eax = R32(c.fs_base);  // 0045D037 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045D03D push eax
    W32(c.fs_base, c.esp);  // 0045D03E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045D045 push ecx
    Push(c, c.esi);  // 0045D046 push esi
    Push(c, 0x4u);  // 0045D047 push 0x04
    Push(c, 0xCu);  // 0045D049 push 0x0C
    CallAt(c, 0x002FB3D0, 0x0045D050);  // 0045D04B call 0x002FB3D0
    c.esi = c.eax;  // 0045D050 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0045D052 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0045D055 mov [esp+0x04], esi
    c.eax = 0u;  // 0045D059 xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x10u, 0x1u);  // 0045D05D mov dword ptr [esp+0x10], 0x01
    if (ua != ub) {  // 0045D065 jz 0x0045D07D
        W32(c.esi, c.eax);  // 0045D067 mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 0045D069 mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 0045D06C mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x18u);  // 0045D06F mov eax, [esp+0x18]
        Push(c, c.eax);  // 0045D073 push eax
        c.ecx = c.esi;  // 0045D074 mov ecx, esi
        CallAt(c, 0x0045C410, 0x0045D07B);  // 0045D076 call 0x0045C410
        c.eax = c.esi;  // 0045D07B mov eax, esi
    }
    c.ecx = R32(c.esp + 0x8u);  // 0045D07D mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0045D081 pop esi
    W32(c.fs_base, c.ecx);  // 0045D082 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045D089 add esp, 0x10
    return Ret(c);  // 0045D08C ret
}

// AeThreadFunctor4_ent_arrent_hash_hash_PROLOGUE_Ctor (0045D1C0): (ecx functor; the thread's arguments; ret 0x14) a script thread functor made: vtable 0x7F5F6C, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor
void AeThreadFunctor4_ent_arrent_hash_hash_PROLOGUE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045D1C0 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 0045D1C2 push 0x33E018
    c.eax = R32(c.fs_base);  // 0045D1C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045D1CD push eax
    W32(c.fs_base, c.esp);  // 0045D1CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045D1D5 push ecx
    Push(c, c.esi);  // 0045D1D6 push esi
    c.esi = c.ecx;  // 0045D1D7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0045D1D9 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0045D1DD mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0045D1E1 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 0045D1E5 mov [esi+0x04], ecx
    W32(c.esi, 0x7F5F6Cu);  // 0045D1E8 mov dword ptr [esi], 0x7F5F6C
    c.ecx = R32(c.edx);  // 0045D1EE mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0045D1F0 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 0045D1F4 mov [esi+0x08], ecx
    c.eax = 0u;  // 0045D1F7 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 0045D1F9 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 0045D1FC push edx
    W32(c.esp + 0x14u, c.eax);  // 0045D1FD mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 0045D201 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0045D203 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0045D206 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0045D20E);  // 0045D209 call 0x0045C270
    c.eax = R32(c.esp + 0x24u);  // 0045D20E mov eax, [esp+0x24]
    c.ecx = R32(c.eax);  // 0045D212 mov ecx, [eax]
    c.edx = R32(c.esp + 0x28u);  // 0045D214 mov edx, [esp+0x28]
    W32(c.esi + 0x18u, c.ecx);  // 0045D218 mov [esi+0x18], ecx
    c.eax = R32(c.edx);  // 0045D21B mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 0045D21D mov ecx, [esp+0x08]
    W32(c.esi + 0x1Cu, c.eax);  // 0045D221 mov [esi+0x1C], eax
    c.eax = c.esi;  // 0045D224 mov eax, esi
    c.esi = Pop(c);  // 0045D226 pop esi
    W32(c.fs_base, c.ecx);  // 0045D227 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045D22E add esp, 0x10
    return Ret(c, 0x14);  // 0045D231 ret 0x14
}

// AeThreadFunctor4_ent_arrvec_hash_hash_PROLOGUE_Ctor (0045D240): (ecx functor; the thread's arguments; ret 0x14) a script thread functor made: vtable 0x7F5F78, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor
void AeThreadFunctor4_ent_arrvec_hash_hash_PROLOGUE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045D240 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 0045D242 push 0x33E018
    c.eax = R32(c.fs_base);  // 0045D247 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045D24D push eax
    W32(c.fs_base, c.esp);  // 0045D24E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045D255 push ecx
    Push(c, c.esi);  // 0045D256 push esi
    c.esi = c.ecx;  // 0045D257 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0045D259 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0045D25D mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0045D261 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 0045D265 mov [esi+0x04], ecx
    W32(c.esi, 0x7F5F78u);  // 0045D268 mov dword ptr [esi], 0x7F5F78
    c.ecx = R32(c.edx);  // 0045D26E mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0045D270 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 0045D274 mov [esi+0x08], ecx
    c.eax = 0u;  // 0045D277 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 0045D279 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 0045D27C push edx
    W32(c.esp + 0x14u, c.eax);  // 0045D27D mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 0045D281 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0045D283 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0045D286 mov [ecx+0x08], eax
    CallAt(c, 0x0045C410, 0x0045D28E);  // 0045D289 call 0x0045C410
    c.eax = R32(c.esp + 0x24u);  // 0045D28E mov eax, [esp+0x24]
    c.ecx = R32(c.eax);  // 0045D292 mov ecx, [eax]
    c.edx = R32(c.esp + 0x28u);  // 0045D294 mov edx, [esp+0x28]
    W32(c.esi + 0x18u, c.ecx);  // 0045D298 mov [esi+0x18], ecx
    c.eax = R32(c.edx);  // 0045D29B mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 0045D29D mov ecx, [esp+0x08]
    W32(c.esi + 0x1Cu, c.eax);  // 0045D2A1 mov [esi+0x1C], eax
    c.eax = c.esi;  // 0045D2A4 mov eax, esi
    c.esi = Pop(c);  // 0045D2A6 pop esi
    W32(c.fs_base, c.ecx);  // 0045D2A7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045D2AE add esp, 0x10
    return Ret(c, 0x14);  // 0045D2B1 ret 0x14
}

// AeThreadFunctor5_ent_arrvehiclenode_f_f_hash_PROLOGUE_Ctor (0045D2C0): (ecx functor; the thread's arguments; ret 0x18) a script thread functor made: vtable 0x7F5F84, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor
void AeThreadFunctor5_ent_arrvehiclenode_f_f_hash_PROLOGUE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045D2C0 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 0045D2C2 push 0x33E018
    c.eax = R32(c.fs_base);  // 0045D2C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045D2CD push eax
    W32(c.fs_base, c.esp);  // 0045D2CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045D2D5 push ecx
    Push(c, c.esi);  // 0045D2D6 push esi
    c.esi = c.ecx;  // 0045D2D7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0045D2D9 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0045D2DD mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0045D2E1 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 0045D2E5 mov [esi+0x04], ecx
    W32(c.esi, 0x7F5F84u);  // 0045D2E8 mov dword ptr [esi], 0x7F5F84
    c.ecx = R32(c.edx);  // 0045D2EE mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0045D2F0 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 0045D2F4 mov [esi+0x08], ecx
    c.eax = 0u;  // 0045D2F7 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 0045D2F9 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 0045D2FC push edx
    W32(c.esp + 0x14u, c.eax);  // 0045D2FD mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 0045D301 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0045D303 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0045D306 mov [ecx+0x08], eax
    CallAt(c, 0x0045C5B0, 0x0045D30E);  // 0045D309 call 0x0045C5B0
    c.eax = R32(c.esp + 0x24u);  // 0045D30E mov eax, [esp+0x24]
    c.ecx = R32(c.eax);  // 0045D312 mov ecx, [eax]
    c.edx = R32(c.esp + 0x28u);  // 0045D314 mov edx, [esp+0x28]
    W32(c.esi + 0x18u, c.ecx);  // 0045D318 mov [esi+0x18], ecx
    c.eax = R32(c.edx);  // 0045D31B mov eax, [edx]
    c.ecx = R32(c.esp + 0x2Cu);  // 0045D31D mov ecx, [esp+0x2C]
    W32(c.esi + 0x1Cu, c.eax);  // 0045D321 mov [esi+0x1C], eax
    c.edx = R32(c.ecx);  // 0045D324 mov edx, [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 0045D326 mov ecx, [esp+0x08]
    W32(c.esi + 0x20u, c.edx);  // 0045D32A mov [esi+0x20], edx
    c.eax = c.esi;  // 0045D32D mov eax, esi
    c.esi = Pop(c);  // 0045D32F pop esi
    W32(c.fs_base, c.ecx);  // 0045D330 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045D337 add esp, 0x10
    return Ret(c, 0x18);  // 0045D33A ret 0x18
}

// AeThreadFunctor3_ent_arrent_i_PROLOGUE_Ctor (0045D340): (ecx functor; the thread's arguments; ret 0x10) a script thread functor made: vtable 0x7F5F90, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor
void AeThreadFunctor3_ent_arrent_i_PROLOGUE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045D340 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 0045D342 push 0x33E018
    c.eax = R32(c.fs_base);  // 0045D347 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045D34D push eax
    W32(c.fs_base, c.esp);  // 0045D34E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045D355 push ecx
    Push(c, c.esi);  // 0045D356 push esi
    c.esi = c.ecx;  // 0045D357 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0045D359 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0045D35D mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0045D361 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 0045D365 mov [esi+0x04], ecx
    W32(c.esi, 0x7F5F90u);  // 0045D368 mov dword ptr [esi], 0x7F5F90
    c.ecx = R32(c.edx);  // 0045D36E mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0045D370 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 0045D374 mov [esi+0x08], ecx
    c.eax = 0u;  // 0045D377 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 0045D379 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 0045D37C push edx
    W32(c.esp + 0x14u, c.eax);  // 0045D37D mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 0045D381 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0045D383 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0045D386 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0045D38E);  // 0045D389 call 0x0045C270
    c.eax = R32(c.esp + 0x24u);  // 0045D38E mov eax, [esp+0x24]
    c.ecx = R32(c.eax);  // 0045D392 mov ecx, [eax]
    W32(c.esi + 0x18u, c.ecx);  // 0045D394 mov [esi+0x18], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0045D397 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0045D39B mov eax, esi
    c.esi = Pop(c);  // 0045D39D pop esi
    W32(c.fs_base, c.ecx);  // 0045D39E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045D3A5 add esp, 0x10
    return Ret(c, 0x10);  // 0045D3A8 ret 0x10
}

// BroLvl_prologue_List_Erase (0045D440): (ecx list; result, node; ret 8) node unlinked from the list and freed (Scr_Free) and the count (+8) lowered, unless node is the list head (+4); *result = node's next; returns result
void BroLvl_prologue_List_Erase(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 0045D440 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0045D444 push esi
    c.esi = c.ecx;  // 0045D445 mov esi, ecx
    ua = c.eax; ub = R32(c.esi + 0x4u);
    Push(c, c.edi);  // 0045D44A push edi
    c.edi = R32(c.eax);  // 0045D44B mov edi, [eax]
    if (ua != ub) {  // 0045D44D jz 0x0045D46E
        c.ecx = R32(c.eax + 0x4u);  // 0045D44F mov ecx, [eax+0x04]
        c.edx = R32(c.eax);  // 0045D452 mov edx, [eax]
        W32(c.ecx, c.edx);  // 0045D454 mov [ecx], edx
        c.ecx = R32(c.eax);  // 0045D456 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0045D458 mov edx, [eax+0x04]
        Push(c, c.eax);  // 0045D45B push eax
        W32(c.ecx + 0x4u, c.edx);  // 0045D45C mov [ecx+0x04], edx
        CallAt(c, 0x002F5E10, 0x0045D464);  // 0045D45F call 0x002F5E10
        c.eax = R32(c.esi + 0x8u);  // 0045D464 mov eax, [esi+0x08]
        c.esp = c.esp + 0x4u;  // 0045D467 add esp, 0x04
        c.eax = c.eax - 1u;  // 0045D46A dec eax
        W32(c.esi + 0x8u, c.eax);  // 0045D46B mov [esi+0x08], eax
    }
    c.eax = R32(c.esp + 0xCu);  // 0045D46E mov eax, [esp+0x0C]
    W32(c.eax, c.edi);  // 0045D472 mov [eax], edi
    c.edi = Pop(c);  // 0045D474 pop edi
    c.esi = Pop(c);  // 0045D475 pop esi
    return Ret(c, 0x8);  // 0045D476 ret 0x08
}

// BroLvl_prologue_NewArrayCopy_45C6B0 (0045E150): (src) a new 12-byte array in script memory (Scr_Alloc 0xC, align 4) zeroed and filled from src by 0x0045c6b0 (an SEH frame); returns it, or 0
void BroLvl_prologue_NewArrayCopy_45C6B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0045E150 push 0xFFFFFFFF
    Push(c, 0x33DE8Bu);  // 0045E152 push 0x33DE8B
    c.eax = R32(c.fs_base);  // 0045E157 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045E15D push eax
    W32(c.fs_base, c.esp);  // 0045E15E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045E165 push ecx
    Push(c, c.esi);  // 0045E166 push esi
    Push(c, 0x4u);  // 0045E167 push 0x04
    Push(c, 0xCu);  // 0045E169 push 0x0C
    CallAt(c, 0x002FB3D0, 0x0045E170);  // 0045E16B call 0x002FB3D0
    c.esi = c.eax;  // 0045E170 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0045E172 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0045E175 mov [esp+0x04], esi
    c.eax = 0u;  // 0045E179 xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x10u, 0x1u);  // 0045E17D mov dword ptr [esp+0x10], 0x01
    if (ua != ub) {  // 0045E185 jz 0x0045E19D
        W32(c.esi, c.eax);  // 0045E187 mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 0045E189 mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 0045E18C mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x18u);  // 0045E18F mov eax, [esp+0x18]
        Push(c, c.eax);  // 0045E193 push eax
        c.ecx = c.esi;  // 0045E194 mov ecx, esi
        CallAt(c, 0x0045C6B0, 0x0045E19B);  // 0045E196 call 0x0045C6B0
        c.eax = c.esi;  // 0045E19B mov eax, esi
    }
    c.ecx = R32(c.esp + 0x8u);  // 0045E19D mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0045E1A1 pop esi
    W32(c.fs_base, c.ecx);  // 0045E1A2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045E1A9 add esp, 0x10
    return Ret(c);  // 0045E1AC ret
}

// BroLvl_prologue_NewArrayCopy_45C740 (0045E1B0): (src) a new 12-byte array in script memory (Scr_Alloc 0xC, align 4) zeroed and filled from src by 0x0045c740 (an SEH frame); returns it, or 0
void BroLvl_prologue_NewArrayCopy_45C740(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0045E1B0 push 0xFFFFFFFF
    Push(c, 0x33DE8Bu);  // 0045E1B2 push 0x33DE8B
    c.eax = R32(c.fs_base);  // 0045E1B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045E1BD push eax
    W32(c.fs_base, c.esp);  // 0045E1BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045E1C5 push ecx
    Push(c, c.esi);  // 0045E1C6 push esi
    Push(c, 0x4u);  // 0045E1C7 push 0x04
    Push(c, 0xCu);  // 0045E1C9 push 0x0C
    CallAt(c, 0x002FB3D0, 0x0045E1D0);  // 0045E1CB call 0x002FB3D0
    c.esi = c.eax;  // 0045E1D0 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0045E1D2 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0045E1D5 mov [esp+0x04], esi
    c.eax = 0u;  // 0045E1D9 xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x10u, 0x1u);  // 0045E1DD mov dword ptr [esp+0x10], 0x01
    if (ua != ub) {  // 0045E1E5 jz 0x0045E1FD
        W32(c.esi, c.eax);  // 0045E1E7 mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 0045E1E9 mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 0045E1EC mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x18u);  // 0045E1EF mov eax, [esp+0x18]
        Push(c, c.eax);  // 0045E1F3 push eax
        c.ecx = c.esi;  // 0045E1F4 mov ecx, esi
        CallAt(c, 0x0045C740, 0x0045E1FB);  // 0045E1F6 call 0x0045C740
        c.eax = c.esi;  // 0045E1FB mov eax, esi
    }
    c.ecx = R32(c.esp + 0x8u);  // 0045E1FD mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0045E201 pop esi
    W32(c.fs_base, c.ecx);  // 0045E202 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045E209 add esp, 0x10
    return Ret(c);  // 0045E20C ret
}

// BroLvl_prologue_NewArrayCopy_45C860 (0045E210): (src) a new 12-byte array in script memory (Scr_Alloc 0xC, align 4) zeroed and filled from src by 0x0045c860 (an SEH frame); returns it, or 0
void BroLvl_prologue_NewArrayCopy_45C860(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0045E210 push 0xFFFFFFFF
    Push(c, 0x33DE8Bu);  // 0045E212 push 0x33DE8B
    c.eax = R32(c.fs_base);  // 0045E217 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045E21D push eax
    W32(c.fs_base, c.esp);  // 0045E21E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045E225 push ecx
    Push(c, c.esi);  // 0045E226 push esi
    Push(c, 0x4u);  // 0045E227 push 0x04
    Push(c, 0xCu);  // 0045E229 push 0x0C
    CallAt(c, 0x002FB3D0, 0x0045E230);  // 0045E22B call 0x002FB3D0
    c.esi = c.eax;  // 0045E230 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0045E232 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0045E235 mov [esp+0x04], esi
    c.eax = 0u;  // 0045E239 xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x10u, 0x1u);  // 0045E23D mov dword ptr [esp+0x10], 0x01
    if (ua != ub) {  // 0045E245 jz 0x0045E25D
        W32(c.esi, c.eax);  // 0045E247 mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 0045E249 mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 0045E24C mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x18u);  // 0045E24F mov eax, [esp+0x18]
        Push(c, c.eax);  // 0045E253 push eax
        c.ecx = c.esi;  // 0045E254 mov ecx, esi
        CallAt(c, 0x0045C860, 0x0045E25B);  // 0045E256 call 0x0045C860
        c.eax = c.esi;  // 0045E25B mov eax, esi
    }
    c.ecx = R32(c.esp + 0x8u);  // 0045E25D mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0045E261 pop esi
    W32(c.fs_base, c.ecx);  // 0045E262 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045E269 add esp, 0x10
    return Ret(c);  // 0045E26C ret
}

// BroLvl_prologue_NewArrayCopy_45C8E0 (0045E270): (src) a new 12-byte array in script memory (Scr_Alloc 0xC, align 4) zeroed and filled from src by 0x0045c8e0 (an SEH frame); returns it, or 0
void BroLvl_prologue_NewArrayCopy_45C8E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0045E270 push 0xFFFFFFFF
    Push(c, 0x33DE8Bu);  // 0045E272 push 0x33DE8B
    c.eax = R32(c.fs_base);  // 0045E277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045E27D push eax
    W32(c.fs_base, c.esp);  // 0045E27E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045E285 push ecx
    Push(c, c.esi);  // 0045E286 push esi
    Push(c, 0x4u);  // 0045E287 push 0x04
    Push(c, 0xCu);  // 0045E289 push 0x0C
    CallAt(c, 0x002FB3D0, 0x0045E290);  // 0045E28B call 0x002FB3D0
    c.esi = c.eax;  // 0045E290 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0045E292 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0045E295 mov [esp+0x04], esi
    c.eax = 0u;  // 0045E299 xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x10u, 0x1u);  // 0045E29D mov dword ptr [esp+0x10], 0x01
    if (ua != ub) {  // 0045E2A5 jz 0x0045E2BD
        W32(c.esi, c.eax);  // 0045E2A7 mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 0045E2A9 mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 0045E2AC mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x18u);  // 0045E2AF mov eax, [esp+0x18]
        Push(c, c.eax);  // 0045E2B3 push eax
        c.ecx = c.esi;  // 0045E2B4 mov ecx, esi
        CallAt(c, 0x0045C8E0, 0x0045E2BB);  // 0045E2B6 call 0x0045C8E0
        c.eax = c.esi;  // 0045E2BB mov eax, esi
    }
    c.ecx = R32(c.esp + 0x8u);  // 0045E2BD mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0045E2C1 pop esi
    W32(c.fs_base, c.ecx);  // 0045E2C2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045E2C9 add esp, 0x10
    return Ret(c);  // 0045E2CC ret
}

// BroLvl_prologue_NewArrayCopy_45C7C0 (0045E2D0): (src) a new 12-byte array in script memory (Scr_Alloc 0xC, align 4) zeroed and filled from src by 0x0045c7c0 (an SEH frame); returns it, or 0
void BroLvl_prologue_NewArrayCopy_45C7C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0045E2D0 push 0xFFFFFFFF
    Push(c, 0x33DE8Bu);  // 0045E2D2 push 0x33DE8B
    c.eax = R32(c.fs_base);  // 0045E2D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045E2DD push eax
    W32(c.fs_base, c.esp);  // 0045E2DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045E2E5 push ecx
    Push(c, c.esi);  // 0045E2E6 push esi
    Push(c, 0x4u);  // 0045E2E7 push 0x04
    Push(c, 0xCu);  // 0045E2E9 push 0x0C
    CallAt(c, 0x002FB3D0, 0x0045E2F0);  // 0045E2EB call 0x002FB3D0
    c.esi = c.eax;  // 0045E2F0 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0045E2F2 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0045E2F5 mov [esp+0x04], esi
    c.eax = 0u;  // 0045E2F9 xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x10u, 0x1u);  // 0045E2FD mov dword ptr [esp+0x10], 0x01
    if (ua != ub) {  // 0045E305 jz 0x0045E31D
        W32(c.esi, c.eax);  // 0045E307 mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 0045E309 mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 0045E30C mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x18u);  // 0045E30F mov eax, [esp+0x18]
        Push(c, c.eax);  // 0045E313 push eax
        c.ecx = c.esi;  // 0045E314 mov ecx, esi
        CallAt(c, 0x0045C7C0, 0x0045E31B);  // 0045E316 call 0x0045C7C0
        c.eax = c.esi;  // 0045E31B mov eax, esi
    }
    c.ecx = R32(c.esp + 0x8u);  // 0045E31D mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0045E321 pop esi
    W32(c.fs_base, c.ecx);  // 0045E322 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045E329 add esp, 0x10
    return Ret(c);  // 0045E32C ret
}

// AeThreadFunctor7_ent_arrent_str_i_f_f_b_PROLOGUE_Dtor (0045E380): (ecx functor) its script string at +0x10 released and its block at +0xC freed (Scr_Free), then its vtable set to 0x7F48D4 (an SEH frame)
void AeThreadFunctor7_ent_arrent_str_i_f_f_b_PROLOGUE_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045E380 push 0xFFFFFFFF
    Push(c, 0x33DF73u);  // 0045E382 push 0x33DF73
    c.eax = R32(c.fs_base);  // 0045E387 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045E38D push eax
    W32(c.fs_base, c.esp);  // 0045E38E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045E395 push ecx
    Push(c, c.esi);  // 0045E396 push esi
    c.esi = c.ecx;  // 0045E397 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0045E399 mov [esp+0x04], esi
    c.ecx = c.esi + 0x18u;  // 0045E39D lea ecx, [esi+0x18]
    W32(c.esp + 0x10u, 0x1u);  // 0045E3A0 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0045E3AD);  // 0045E3A8 call 0x0011D640
    c.eax = R32(c.esi + 0xCu);  // 0045E3AD mov eax, [esi+0x0C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0045E3B2 mov byte ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0045E3B7 jz 0x0045E3C2
        Push(c, c.eax);  // 0045E3B9 push eax
        CallAt(c, 0x002F5E10, 0x0045E3BF);  // 0045E3BA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045E3BF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 0045E3C2 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0045E3C6 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0045E3CC pop esi
    W32(c.fs_base, c.ecx);  // 0045E3CD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045E3D4 add esp, 0x10
    return Ret(c);  // 0045E3D7 ret
}

// AeThreadFunctor_PROLOGUE_Dtor_6 (0045E3E0): (ecx functor) its block at +0xC freed (Scr_Free) and its vtable set to 0x7F48D4 (an SEH frame)
void AeThreadFunctor_PROLOGUE_Dtor_6(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045E3E0 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 0045E3E2 push 0x33E018
    c.eax = R32(c.fs_base);  // 0045E3E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045E3ED push eax
    W32(c.fs_base, c.esp);  // 0045E3EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045E3F5 push ecx
    Push(c, c.esi);  // 0045E3F6 push esi
    c.esi = c.ecx;  // 0045E3F7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0045E3F9 mov [esp+0x04], esi
    c.eax = R32(c.esi + 0xCu);  // 0045E3FD mov eax, [esi+0x0C]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 0045E402 mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0045E40A jz 0x0045E415
        Push(c, c.eax);  // 0045E40C push eax
        CallAt(c, 0x002F5E10, 0x0045E412);  // 0045E40D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045E412 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 0045E415 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0045E419 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0045E41F pop esi
    W32(c.fs_base, c.ecx);  // 0045E420 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045E427 add esp, 0x10
    return Ret(c);  // 0045E42A ret
}

// BroLvl_prologue_StringList_Erase (0045E580): (ecx list; result, node; ret 8) node unlinked, its string released (0x45A370) and freed (Scr_Free), the count (+8) lowered, unless node is the list head (+4); *result = node's next
void BroLvl_prologue_StringList_Erase(X86Context& c) {
    Push(c, c.ebx);  // 0045E580 push ebx
    Push(c, c.esi);  // 0045E581 push esi
    c.esi = R32(c.esp + 0x10u);  // 0045E582 mov esi, [esp+0x10]
    c.ebx = R32(c.esi);  // 0045E586 mov ebx, [esi]
    Push(c, c.edi);  // 0045E588 push edi
    c.edi = c.ecx;  // 0045E589 mov edi, ecx
    if (c.esi != R32(c.edi + 0x4u)) {  // 0045E58E jz 0x0045E5B6
        c.eax = R32(c.esi + 0x4u);  // 0045E590 mov eax, [esi+0x04]
        c.ecx = R32(c.esi);  // 0045E593 mov ecx, [esi]
        W32(c.eax, c.ecx);  // 0045E595 mov [eax], ecx
        c.edx = R32(c.esi);  // 0045E597 mov edx, [esi]
        c.eax = R32(c.esi + 0x4u);  // 0045E599 mov eax, [esi+0x04]
        c.ecx = c.esi;  // 0045E59C mov ecx, esi
        W32(c.edx + 0x4u, c.eax);  // 0045E59E mov [edx+0x04], eax
        CallAt(c, 0x0045A370, 0x0045E5A6);  // 0045E5A1 call 0x0045A370
        Push(c, c.esi);  // 0045E5A6 push esi
        CallAt(c, 0x002F5E10, 0x0045E5AC);  // 0045E5A7 call 0x002F5E10
        c.eax = R32(c.edi + 0x8u);  // 0045E5AC mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 0045E5AF add esp, 0x04
        c.eax = c.eax - 1u;  // 0045E5B2 dec eax
        W32(c.edi + 0x8u, c.eax);  // 0045E5B3 mov [edi+0x08], eax
    }
    c.eax = R32(c.esp + 0x10u);  // 0045E5B6 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0045E5BA pop edi
    c.esi = Pop(c);  // 0045E5BB pop esi
    W32(c.eax, c.ebx);  // 0045E5BC mov [eax], ebx
    c.ebx = Pop(c);  // 0045E5BE pop ebx
    return Ret(c, 0x8);  // 0045E5BF ret 0x08
}

// BroLvl_prologue_NewArrayCopy_45D5F0 (0045E600): (src) a new 12-byte array in script memory (Scr_Alloc 0xC, align 4) zeroed and filled from src by 0x0045d5f0 (an SEH frame); returns it, or 0
void BroLvl_prologue_NewArrayCopy_45D5F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0045E600 push 0xFFFFFFFF
    Push(c, 0x33DE8Bu);  // 0045E602 push 0x33DE8B
    c.eax = R32(c.fs_base);  // 0045E607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045E60D push eax
    W32(c.fs_base, c.esp);  // 0045E60E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045E615 push ecx
    Push(c, c.esi);  // 0045E616 push esi
    Push(c, 0x4u);  // 0045E617 push 0x04
    Push(c, 0xCu);  // 0045E619 push 0x0C
    CallAt(c, 0x002FB3D0, 0x0045E620);  // 0045E61B call 0x002FB3D0
    c.esi = c.eax;  // 0045E620 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0045E622 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0045E625 mov [esp+0x04], esi
    c.eax = 0u;  // 0045E629 xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x10u, 0x1u);  // 0045E62D mov dword ptr [esp+0x10], 0x01
    if (ua != ub) {  // 0045E635 jz 0x0045E64D
        W32(c.esi, c.eax);  // 0045E637 mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 0045E639 mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 0045E63C mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x18u);  // 0045E63F mov eax, [esp+0x18]
        Push(c, c.eax);  // 0045E643 push eax
        c.ecx = c.esi;  // 0045E644 mov ecx, esi
        CallAt(c, 0x0045D5F0, 0x0045E64B);  // 0045E646 call 0x0045D5F0
        c.eax = c.esi;  // 0045E64B mov eax, esi
    }
    c.ecx = R32(c.esp + 0x8u);  // 0045E64D mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0045E651 pop esi
    W32(c.fs_base, c.ecx);  // 0045E652 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045E659 add esp, 0x10
    return Ret(c);  // 0045E65C ret
}

// BroLvl_prologue_HashMap_GetInt (0045E840): (ecx map; result, key, ...; ret 0xC) *result = the word stored for key (HashMap_LowerBound_PROLOGUE, then HashMap_Find_PROLOGUE in the bucket's map), or the word at 0x922EC0 when key is -1 or not found
void BroLvl_prologue_HashMap_GetInt(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0045E840 push ecx
    ua = R32(c.esp + 0xCu); ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 0045E846 push esi
    c.esi = c.ecx;  // 0045E847 mov esi, ecx
    if (ua == ub) goto loc_0045E880;  // 0045E849 jz 0x0045E880
    c.edx = c.esp + 0x10u;  // 0045E84B lea edx, [esp+0x10]
    Push(c, c.edx);  // 0045E84F push edx
    c.eax = c.esp + 0x8u;  // 0045E850 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0045E854 push eax
    CallAt(c, 0x0045E450, 0x0045E85A);  // 0045E855 call 0x0045E450
    c.eax = R32(c.esp + 0x4u);  // 0045E85A mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) goto loc_0045E880;  // 0045E861 jz 0x0045E880
    c.esi = c.eax + 0xCu;  // 0045E863 lea esi, [eax+0x0C]
    c.edx = c.esp + 0x14u;  // 0045E866 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0045E86A push edx
    c.eax = c.esp + 0x14u;  // 0045E86B lea eax, [esp+0x14]
    Push(c, c.eax);  // 0045E86F push eax
    c.ecx = c.esi;  // 0045E870 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0045E877);  // 0045E872 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0045E877 mov eax, [esp+0x10]
    if (c.eax != R32(c.esi + 0x8u)) goto loc_0045E891;  // 0045E87E jnz 0x0045E891
loc_0045E880:
    c.eax = R32(c.esp + 0xCu);  // 0045E880 mov eax, [esp+0x0C]
    c.ecx = R32(0x922EC0u);  // 0045E884 mov ecx, [0x00922EC0]
    W32(c.eax, c.ecx);  // 0045E88A mov [eax], ecx
    c.esi = Pop(c);  // 0045E88C pop esi
    c.ecx = Pop(c);  // 0045E88D pop ecx
    return Ret(c, 0xC);  // 0045E88E ret 0x0C
loc_0045E891:
    c.edx = R32(c.eax + 0xCu);  // 0045E891 mov edx, [eax+0x0C]
    c.eax = R32(c.esp + 0xCu);  // 0045E894 mov eax, [esp+0x0C]
    W32(c.eax, c.edx);  // 0045E898 mov [eax], edx
    c.esi = Pop(c);  // 0045E89A pop esi
    c.ecx = Pop(c);  // 0045E89B pop ecx
    return Ret(c, 0xC);  // 0045E89C ret 0x0C
}

// BroLvl_prologue_HashMap_GetFloat (0045E8A0): (ecx map; result, key, ...; ret 0xC) as 0x45E840 for a float: the value stored for key, or the default float (HashMap_LowerBound_PROLOGUE, HashMap_Find_PROLOGUE)
void BroLvl_prologue_HashMap_GetFloat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0045E8A0 push ecx
    ua = R32(c.esp + 0xCu); ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 0045E8A6 push esi
    c.esi = c.ecx;  // 0045E8A7 mov esi, ecx
    if (ua == ub) goto loc_0045E8E2;  // 0045E8A9 jz 0x0045E8E2
    c.eax = c.esp + 0x10u;  // 0045E8AB lea eax, [esp+0x10]
    Push(c, c.eax);  // 0045E8AF push eax
    c.ecx = c.esp + 0x8u;  // 0045E8B0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0045E8B4 push ecx
    c.ecx = c.esi;  // 0045E8B5 mov ecx, esi
    CallAt(c, 0x0045E450, 0x0045E8BC);  // 0045E8B7 call 0x0045E450
    c.eax = R32(c.esp + 0x4u);  // 0045E8BC mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) goto loc_0045E8E2;  // 0045E8C3 jz 0x0045E8E2
    c.esi = c.eax + 0xCu;  // 0045E8C5 lea esi, [eax+0x0C]
    c.edx = c.esp + 0x14u;  // 0045E8C8 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0045E8CC push edx
    c.eax = c.esp + 0x14u;  // 0045E8CD lea eax, [esp+0x14]
    Push(c, c.eax);  // 0045E8D1 push eax
    c.ecx = c.esi;  // 0045E8D2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0045E8D9);  // 0045E8D4 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0045E8D9 mov eax, [esp+0x10]
    if (c.eax != R32(c.esi + 0x8u)) goto loc_0045E8F7;  // 0045E8E0 jnz 0x0045E8F7
loc_0045E8E2:
    c.eax = R32(c.esp + 0xCu);  // 0045E8E2 mov eax, [esp+0x0C]
    LoadSS(c, 0, R32(0x922EACu));  // 0045E8E6 movss xmm0, dword ptr [0x00922EAC]
    W32(c.eax, c.xmm[0].u[0]);  // 0045E8EE movss [eax], xmm0
    c.esi = Pop(c);  // 0045E8F2 pop esi
    c.ecx = Pop(c);  // 0045E8F3 pop ecx
    return Ret(c, 0xC);  // 0045E8F4 ret 0x0C
loc_0045E8F7:
    c.ecx = R32(c.eax + 0xCu);  // 0045E8F7 mov ecx, [eax+0x0C]
    c.eax = R32(c.esp + 0xCu);  // 0045E8FA mov eax, [esp+0x0C]
    W32(c.eax, c.ecx);  // 0045E8FE mov [eax], ecx
    c.esi = Pop(c);  // 0045E900 pop esi
    c.ecx = Pop(c);  // 0045E901 pop ecx
    return Ret(c, 0xC);  // 0045E902 ret 0x0C
}

// BroLvl_prologue_HashMap_GetWord0 (0045E910): (ecx map; result, key, ...; ret 0xC) *result = the word stored for key (HashMap_LowerBound_PROLOGUE, then HashMap_Find_PROLOGUE in the bucket's map), or 0 when key is -1 or not found
void BroLvl_prologue_HashMap_GetWord0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0045E910 push ecx
    ua = R32(c.esp + 0xCu); ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 0045E916 push esi
    c.esi = c.ecx;  // 0045E917 mov esi, ecx
    if (ua == ub) goto loc_0045E952;  // 0045E919 jz 0x0045E952
    c.eax = c.esp + 0x10u;  // 0045E91B lea eax, [esp+0x10]
    Push(c, c.eax);  // 0045E91F push eax
    c.ecx = c.esp + 0x8u;  // 0045E920 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0045E924 push ecx
    c.ecx = c.esi;  // 0045E925 mov ecx, esi
    CallAt(c, 0x0045E450, 0x0045E92C);  // 0045E927 call 0x0045E450
    c.eax = R32(c.esp + 0x4u);  // 0045E92C mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) goto loc_0045E952;  // 0045E933 jz 0x0045E952
    c.esi = c.eax + 0xCu;  // 0045E935 lea esi, [eax+0x0C]
    c.edx = c.esp + 0x14u;  // 0045E938 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0045E93C push edx
    c.eax = c.esp + 0x14u;  // 0045E93D lea eax, [esp+0x14]
    Push(c, c.eax);  // 0045E941 push eax
    c.ecx = c.esi;  // 0045E942 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0045E949);  // 0045E944 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0045E949 mov eax, [esp+0x10]
    if (c.eax != R32(c.esi + 0x8u)) goto loc_0045E961;  // 0045E950 jnz 0x0045E961
loc_0045E952:
    c.eax = R32(c.esp + 0xCu);  // 0045E952 mov eax, [esp+0x0C]
    W32(c.eax, 0x0u);  // 0045E956 mov dword ptr [eax], 0x00
    c.esi = Pop(c);  // 0045E95C pop esi
    c.ecx = Pop(c);  // 0045E95D pop ecx
    return Ret(c, 0xC);  // 0045E95E ret 0x0C
loc_0045E961:
    c.ecx = R32(c.eax + 0xCu);  // 0045E961 mov ecx, [eax+0x0C]
    c.eax = R32(c.esp + 0xCu);  // 0045E964 mov eax, [esp+0x0C]
    W32(c.eax, c.ecx);  // 0045E968 mov [eax], ecx
    c.esi = Pop(c);  // 0045E96A pop esi
    c.ecx = Pop(c);  // 0045E96B pop ecx
    return Ret(c, 0xC);  // 0045E96C ret 0x0C
}

// BroLvl_prologue_HashMap_GetWord0_2 (0045E970): (ecx map; result, key, ...; ret 0xC) the same lookup as 0x45E910 for the second value map: the word stored for key or 0
void BroLvl_prologue_HashMap_GetWord0_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0045E970 push ecx
    ua = R32(c.esp + 0xCu); ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 0045E976 push esi
    c.esi = c.ecx;  // 0045E977 mov esi, ecx
    if (ua == ub) goto loc_0045E9B2;  // 0045E979 jz 0x0045E9B2
    c.eax = c.esp + 0x10u;  // 0045E97B lea eax, [esp+0x10]
    Push(c, c.eax);  // 0045E97F push eax
    c.ecx = c.esp + 0x8u;  // 0045E980 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0045E984 push ecx
    c.ecx = c.esi;  // 0045E985 mov ecx, esi
    CallAt(c, 0x0045E450, 0x0045E98C);  // 0045E987 call 0x0045E450
    c.eax = R32(c.esp + 0x4u);  // 0045E98C mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) goto loc_0045E9B2;  // 0045E993 jz 0x0045E9B2
    c.esi = c.eax + 0xCu;  // 0045E995 lea esi, [eax+0x0C]
    c.edx = c.esp + 0x14u;  // 0045E998 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0045E99C push edx
    c.eax = c.esp + 0x14u;  // 0045E99D lea eax, [esp+0x14]
    Push(c, c.eax);  // 0045E9A1 push eax
    c.ecx = c.esi;  // 0045E9A2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0045E9A9);  // 0045E9A4 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0045E9A9 mov eax, [esp+0x10]
    if (c.eax != R32(c.esi + 0x8u)) goto loc_0045E9C1;  // 0045E9B0 jnz 0x0045E9C1
loc_0045E9B2:
    c.eax = R32(c.esp + 0xCu);  // 0045E9B2 mov eax, [esp+0x0C]
    W32(c.eax, 0xFFFFFFFFu);  // 0045E9B6 mov dword ptr [eax], 0xFFFFFFFF
    c.esi = Pop(c);  // 0045E9BC pop esi
    c.ecx = Pop(c);  // 0045E9BD pop ecx
    return Ret(c, 0xC);  // 0045E9BE ret 0x0C
loc_0045E9C1:
    c.ecx = R32(c.eax + 0xCu);  // 0045E9C1 mov ecx, [eax+0x0C]
    c.eax = R32(c.esp + 0xCu);  // 0045E9C4 mov eax, [esp+0x0C]
    W32(c.eax, c.ecx);  // 0045E9C8 mov [eax], ecx
    c.esi = Pop(c);  // 0045E9CA pop esi
    c.ecx = Pop(c);  // 0045E9CB pop ecx
    return Ret(c, 0xC);  // 0045E9CC ret 0x0C
}

// std_list_IncSize_PROLOGUE (0045EAD0): (ecx list; n; ret 4) the size (+8) raised by n; when it would pass 0x1FFFFFFF a length_error "list<T> too long" (0x831848, std_exception_CtorString) is thrown (_CxxThrowException) (an SEH frame)
void std_list_IncSize_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0045EAD0 mov eax, fs:[0x00000000]
    c.edx = R32(c.esp + 0x4u);  // 0045EAD6 mov edx, [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0045EADA push 0xFFFFFFFF
    Push(c, 0x33E0E8u);  // 0045EADC push 0x33E0E8
    Push(c, c.eax);  // 0045EAE1 push eax
    W32(c.fs_base, c.esp);  // 0045EAE2 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x8u);  // 0045EAE9 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x44u;  // 0045EAEC sub esp, 0x44
    Push(c, c.esi);  // 0045EAEF push esi
    c.esi = 0x1FFFFFFFu;  // 0045EAF0 mov esi, 0x1FFFFFFF
    c.esi = c.esi - c.eax;  // 0045EAF5 sub esi, eax
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 0045EAF9 pop esi
    if (ua < ub) {  // 0045EAFA jnb 0x0045EB4D
        Push(c, 0x10u);  // 0045EAFC push 0x10
        Push(c, 0x831848u);  // 0045EAFE push 0x831848
        c.ecx = c.esp + 0x8u;  // 0045EB03 lea ecx, [esp+0x08]
        W32(c.esp + 0x20u, 0xFu);  // 0045EB07 mov dword ptr [esp+0x20], 0x0F
        W32(c.esp + 0x1Cu, 0x0u);  // 0045EB0F mov dword ptr [esp+0x1C], 0x00
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 0045EB17 mov byte ptr [esp+0x0C], 0x00
        CallAt(c, 0x00015920, 0x0045EB21);  // 0045EB1C call 0x00015920
        c.eax = c.esp;  // 0045EB21 lea eax, [esp]
        Push(c, c.eax);  // 0045EB24 push eax
        c.ecx = c.esp + 0x20u;  // 0045EB25 lea ecx, [esp+0x20]
        W32(c.esp + 0x50u, 0x0u);  // 0045EB29 mov dword ptr [esp+0x50], 0x00
        CallAt(c, 0x00013D90, 0x0045EB36);  // 0045EB31 call 0x00013D90
        Push(c, 0x895AF4u);  // 0045EB36 push 0x895AF4
        c.ecx = c.esp + 0x20u;  // 0045EB3B lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0045EB3F push ecx
        W32(c.esp + 0x24u, 0x7F7784u);  // 0045EB40 mov dword ptr [esp+0x24], 0x7F7784
        CallAt(c, 0x001F2302, 0x0045EB4D);  // 0045EB48 call 0x001F2302
    }
    c.eax = c.eax + c.edx;  // 0045EB4D add eax, edx
    W32(c.ecx + 0x8u, c.eax);  // 0045EB4F mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x44u);  // 0045EB52 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 0045EB56 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 0045EB5D add esp, 0x50
    return Ret(c, 0x4);  // 0045EB60 ret 0x04
}

// HashMap_Dtor_PROLOGUE (0045EBE0): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x0045e540) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0045EBE0 push 0xFFFFFFFF
    Push(c, 0x33E58Bu);  // 0045EBE2 push 0x33E58B
    c.eax = R32(c.fs_base);  // 0045EBE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045EBED push eax
    W32(c.fs_base, c.esp);  // 0045EBEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045EBF5 push ecx
    Push(c, c.esi);  // 0045EBF6 push esi
    c.esi = c.ecx;  // 0045EBF7 mov esi, ecx
    Push(c, c.edi);  // 0045EBF9 push edi
    W32(c.esp + 0x8u, c.esi);  // 0045EBFA mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 0045EBFE mov eax, [esi+0x14]
    c.edi = 0u;  // 0045EC01 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 0045EC05 mov [esp+0x14], edi
    if (ua != ub) {  // 0045EC09 jz 0x0045EC14
        Push(c, c.eax);  // 0045EC0B push eax
        CallAt(c, 0x002F5E10, 0x0045EC11);  // 0045EC0C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045EC11 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 0045EC14 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 0045EC17 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 0045EC1A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 0045EC1D add esi, 0x04
    c.ecx = c.esi;  // 0045EC20 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0045EC22 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0045E540, 0x0045EC2F);  // 0045EC2A call 0x0045E540
    c.eax = R32(c.esi + 0x4u);  // 0045EC2F mov eax, [esi+0x04]
    Push(c, c.eax);  // 0045EC32 push eax
    CallAt(c, 0x002F5E10, 0x0045EC38);  // 0045EC33 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 0045EC38 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0045EC3C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 0045EC3F mov [esi+0x04], edi
    c.edi = Pop(c);  // 0045EC42 pop edi
    c.esi = Pop(c);  // 0045EC43 pop esi
    W32(c.fs_base, c.ecx);  // 0045EC44 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045EC4B add esp, 0x10
    return Ret(c);  // 0045EC4E ret
}

// HashMap_Dtor_PROLOGUE_2 (0045EC50): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x0045ca00) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0045EC50 push 0xFFFFFFFF
    Push(c, 0x33E5ABu);  // 0045EC52 push 0x33E5AB
    c.eax = R32(c.fs_base);  // 0045EC57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045EC5D push eax
    W32(c.fs_base, c.esp);  // 0045EC5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045EC65 push ecx
    Push(c, c.esi);  // 0045EC66 push esi
    c.esi = c.ecx;  // 0045EC67 mov esi, ecx
    Push(c, c.edi);  // 0045EC69 push edi
    W32(c.esp + 0x8u, c.esi);  // 0045EC6A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 0045EC6E mov eax, [esi+0x14]
    c.edi = 0u;  // 0045EC71 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 0045EC75 mov [esp+0x14], edi
    if (ua != ub) {  // 0045EC79 jz 0x0045EC84
        Push(c, c.eax);  // 0045EC7B push eax
        CallAt(c, 0x002F5E10, 0x0045EC81);  // 0045EC7C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045EC81 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 0045EC84 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 0045EC87 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 0045EC8A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 0045EC8D add esi, 0x04
    c.ecx = c.esi;  // 0045EC90 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0045EC92 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0045CA00, 0x0045EC9F);  // 0045EC9A call 0x0045CA00
    c.eax = R32(c.esi + 0x4u);  // 0045EC9F mov eax, [esi+0x04]
    Push(c, c.eax);  // 0045ECA2 push eax
    CallAt(c, 0x002F5E10, 0x0045ECA8);  // 0045ECA3 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 0045ECA8 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0045ECAC add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 0045ECAF mov [esi+0x04], edi
    c.edi = Pop(c);  // 0045ECB2 pop edi
    c.esi = Pop(c);  // 0045ECB3 pop esi
    W32(c.fs_base, c.ecx);  // 0045ECB4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045ECBB add esp, 0x10
    return Ret(c);  // 0045ECBE ret
}

// std_list_IncSize_PROLOGUE_2 (0045EF10): (ecx list; n; ret 4) the size (+8) raised by n; when it would pass 0x1FFFFFFF a length_error "list<T> too long" (0x831848, std_exception_CtorString) is thrown (_CxxThrowException) (an SEH frame)
void std_list_IncSize_PROLOGUE_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0045EF10 mov eax, fs:[0x00000000]
    c.edx = R32(c.esp + 0x4u);  // 0045EF16 mov edx, [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0045EF1A push 0xFFFFFFFF
    Push(c, 0x33E0E8u);  // 0045EF1C push 0x33E0E8
    Push(c, c.eax);  // 0045EF21 push eax
    W32(c.fs_base, c.esp);  // 0045EF22 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x8u);  // 0045EF29 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x44u;  // 0045EF2C sub esp, 0x44
    Push(c, c.esi);  // 0045EF2F push esi
    c.esi = 0x5D1745Du;  // 0045EF30 mov esi, 0x5D1745D
    c.esi = c.esi - c.eax;  // 0045EF35 sub esi, eax
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 0045EF39 pop esi
    if (ua < ub) {  // 0045EF3A jnb 0x0045EF8D
        Push(c, 0x10u);  // 0045EF3C push 0x10
        Push(c, 0x831848u);  // 0045EF3E push 0x831848
        c.ecx = c.esp + 0x8u;  // 0045EF43 lea ecx, [esp+0x08]
        W32(c.esp + 0x20u, 0xFu);  // 0045EF47 mov dword ptr [esp+0x20], 0x0F
        W32(c.esp + 0x1Cu, 0x0u);  // 0045EF4F mov dword ptr [esp+0x1C], 0x00
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 0045EF57 mov byte ptr [esp+0x0C], 0x00
        CallAt(c, 0x00015920, 0x0045EF61);  // 0045EF5C call 0x00015920
        c.eax = c.esp;  // 0045EF61 lea eax, [esp]
        Push(c, c.eax);  // 0045EF64 push eax
        c.ecx = c.esp + 0x20u;  // 0045EF65 lea ecx, [esp+0x20]
        W32(c.esp + 0x50u, 0x0u);  // 0045EF69 mov dword ptr [esp+0x50], 0x00
        CallAt(c, 0x00013D90, 0x0045EF76);  // 0045EF71 call 0x00013D90
        Push(c, 0x895AF4u);  // 0045EF76 push 0x895AF4
        c.ecx = c.esp + 0x20u;  // 0045EF7B lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0045EF7F push ecx
        W32(c.esp + 0x24u, 0x7F7784u);  // 0045EF80 mov dword ptr [esp+0x24], 0x7F7784
        CallAt(c, 0x001F2302, 0x0045EF8D);  // 0045EF88 call 0x001F2302
    }
    c.eax = c.eax + c.edx;  // 0045EF8D add eax, edx
    W32(c.ecx + 0x8u, c.eax);  // 0045EF8F mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x44u);  // 0045EF92 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 0045EF96 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 0045EF9D add esp, 0x50
    return Ret(c, 0x4);  // 0045EFA0 ret 0x04
}

// std_list_IncSize_PROLOGUE_3 (0045EFB0): (ecx list; n; ret 4) the size (+8) raised by n; when it would pass 0x1FFFFFFF a length_error "list<T> too long" (0x831848, std_exception_CtorString) is thrown (_CxxThrowException) (an SEH frame)
void std_list_IncSize_PROLOGUE_3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0045EFB0 mov eax, fs:[0x00000000]
    c.edx = R32(c.esp + 0x4u);  // 0045EFB6 mov edx, [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0045EFBA push 0xFFFFFFFF
    Push(c, 0x33E0E8u);  // 0045EFBC push 0x33E0E8
    Push(c, c.eax);  // 0045EFC1 push eax
    W32(c.fs_base, c.esp);  // 0045EFC2 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x8u);  // 0045EFC9 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x44u;  // 0045EFCC sub esp, 0x44
    Push(c, c.esi);  // 0045EFCF push esi
    c.esi = 0xFFFFFFFu;  // 0045EFD0 mov esi, 0xFFFFFFF
    c.esi = c.esi - c.eax;  // 0045EFD5 sub esi, eax
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 0045EFD9 pop esi
    if (ua < ub) {  // 0045EFDA jnb 0x0045F02D
        Push(c, 0x10u);  // 0045EFDC push 0x10
        Push(c, 0x831848u);  // 0045EFDE push 0x831848
        c.ecx = c.esp + 0x8u;  // 0045EFE3 lea ecx, [esp+0x08]
        W32(c.esp + 0x20u, 0xFu);  // 0045EFE7 mov dword ptr [esp+0x20], 0x0F
        W32(c.esp + 0x1Cu, 0x0u);  // 0045EFEF mov dword ptr [esp+0x1C], 0x00
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 0045EFF7 mov byte ptr [esp+0x0C], 0x00
        CallAt(c, 0x00015920, 0x0045F001);  // 0045EFFC call 0x00015920
        c.eax = c.esp;  // 0045F001 lea eax, [esp]
        Push(c, c.eax);  // 0045F004 push eax
        c.ecx = c.esp + 0x20u;  // 0045F005 lea ecx, [esp+0x20]
        W32(c.esp + 0x50u, 0x0u);  // 0045F009 mov dword ptr [esp+0x50], 0x00
        CallAt(c, 0x00013D90, 0x0045F016);  // 0045F011 call 0x00013D90
        Push(c, 0x895AF4u);  // 0045F016 push 0x895AF4
        c.ecx = c.esp + 0x20u;  // 0045F01B lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0045F01F push ecx
        W32(c.esp + 0x24u, 0x7F7784u);  // 0045F020 mov dword ptr [esp+0x24], 0x7F7784
        CallAt(c, 0x001F2302, 0x0045F02D);  // 0045F028 call 0x001F2302
    }
    c.eax = c.eax + c.edx;  // 0045F02D add eax, edx
    W32(c.ecx + 0x8u, c.eax);  // 0045F02F mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x44u);  // 0045F032 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 0045F036 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 0045F03D add esp, 0x50
    return Ret(c, 0x4);  // 0045F040 ret 0x04
}

// BroLvl_prologue_BlockList_Erase (0045F050): (ecx list; result, node; ret 8) node unlinked, its block freed (0x45E770) and the node freed (Scr_Free), the count (+8) lowered, unless node is the list head (+4); *result = node's next
void BroLvl_prologue_BlockList_Erase(X86Context& c) {
    Push(c, c.ebx);  // 0045F050 push ebx
    Push(c, c.esi);  // 0045F051 push esi
    c.esi = R32(c.esp + 0x10u);  // 0045F052 mov esi, [esp+0x10]
    c.ebx = R32(c.esi);  // 0045F056 mov ebx, [esi]
    Push(c, c.edi);  // 0045F058 push edi
    c.edi = c.ecx;  // 0045F059 mov edi, ecx
    if (c.esi != R32(c.edi + 0x4u)) {  // 0045F05E jz 0x0045F086
        c.eax = R32(c.esi + 0x4u);  // 0045F060 mov eax, [esi+0x04]
        c.ecx = R32(c.esi);  // 0045F063 mov ecx, [esi]
        W32(c.eax, c.ecx);  // 0045F065 mov [eax], ecx
        c.edx = R32(c.esi);  // 0045F067 mov edx, [esi]
        c.eax = R32(c.esi + 0x4u);  // 0045F069 mov eax, [esi+0x04]
        c.ecx = c.esi;  // 0045F06C mov ecx, esi
        W32(c.edx + 0x4u, c.eax);  // 0045F06E mov [edx+0x04], eax
        CallAt(c, 0x0045E770, 0x0045F076);  // 0045F071 call 0x0045E770
        Push(c, c.esi);  // 0045F076 push esi
        CallAt(c, 0x002F5E10, 0x0045F07C);  // 0045F077 call 0x002F5E10
        c.eax = R32(c.edi + 0x8u);  // 0045F07C mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 0045F07F add esp, 0x04
        c.eax = c.eax - 1u;  // 0045F082 dec eax
        W32(c.edi + 0x8u, c.eax);  // 0045F083 mov [edi+0x08], eax
    }
    c.eax = R32(c.esp + 0x10u);  // 0045F086 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0045F08A pop edi
    c.esi = Pop(c);  // 0045F08B pop esi
    W32(c.eax, c.ebx);  // 0045F08C mov [eax], ebx
    c.ebx = Pop(c);  // 0045F08E pop ebx
    return Ret(c, 0x8);  // 0045F08F ret 0x08
}

// HashMap_Dtor_PROLOGUE_3 (0045F0A0): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x0045e540) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0045F0A0 push 0xFFFFFFFF
    Push(c, 0x33E13Bu);  // 0045F0A2 push 0x33E13B
    c.eax = R32(c.fs_base);  // 0045F0A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045F0AD push eax
    W32(c.fs_base, c.esp);  // 0045F0AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045F0B5 push ecx
    Push(c, c.esi);  // 0045F0B6 push esi
    c.esi = c.ecx;  // 0045F0B7 mov esi, ecx
    Push(c, c.edi);  // 0045F0B9 push edi
    W32(c.esp + 0x8u, c.esi);  // 0045F0BA mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 0045F0BE mov eax, [esi+0x14]
    c.edi = 0u;  // 0045F0C1 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 0045F0C5 mov [esp+0x14], edi
    if (ua != ub) {  // 0045F0C9 jz 0x0045F0D4
        Push(c, c.eax);  // 0045F0CB push eax
        CallAt(c, 0x002F5E10, 0x0045F0D1);  // 0045F0CC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045F0D1 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 0045F0D4 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 0045F0D7 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 0045F0DA mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 0045F0DD add esi, 0x04
    c.ecx = c.esi;  // 0045F0E0 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0045F0E2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0045E540, 0x0045F0EF);  // 0045F0EA call 0x0045E540
    c.eax = R32(c.esi + 0x4u);  // 0045F0EF mov eax, [esi+0x04]
    Push(c, c.eax);  // 0045F0F2 push eax
    CallAt(c, 0x002F5E10, 0x0045F0F8);  // 0045F0F3 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 0045F0F8 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0045F0FC add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 0045F0FF mov [esi+0x04], edi
    c.edi = Pop(c);  // 0045F102 pop edi
    c.esi = Pop(c);  // 0045F103 pop esi
    W32(c.fs_base, c.ecx);  // 0045F104 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045F10B add esp, 0x10
    return Ret(c);  // 0045F10E ret
}

// std_vector_Buy4_PROLOGUE (0045F150): (ecx vector; n; ret 4) the vector's three words zeroed; for n not 0 a block of n words from Scr_Alloc (align 4; std_vector_Xlen_PROLOGUE first when n is above 0x3FFFFFFF) set as begin, end and end of storage at +4, +8, +0xC; al 1, or 0 when n is 0
void std_vector_Buy4_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0045F150 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0045F154 push esi
    c.esi = c.ecx;  // 0045F155 mov esi, ecx
    c.ecx = 0u;  // 0045F157 xor ecx, ecx
    ua = c.eax; ub = c.ecx;
    W32(c.esi + 0x4u, c.ecx);  // 0045F15B mov [esi+0x04], ecx
    W32(c.esi + 0x8u, c.ecx);  // 0045F15E mov [esi+0x08], ecx
    W32(c.esi + 0xCu, c.ecx);  // 0045F161 mov [esi+0x0C], ecx
    if (ua == ub) {  // 0045F164 jnz 0x0045F16C
        SetLow8(c.eax, 0u);  // 0045F166 xor al, al
        c.esi = Pop(c);  // 0045F168 pop esi
        return Ret(c, 0x4);  // 0045F169 ret 0x04
    }
    if (c.eax > 0x3FFFFFFFu) {  // 0045F171 jbe 0x0045F17A
        c.ecx = c.esi;  // 0045F173 mov ecx, esi
        CallAt(c, 0x0045EB70, 0x0045F17A);  // 0045F175 call 0x0045EB70
    }
    Push(c, c.edi);  // 0045F17A push edi
    c.edi = c.eax * 4;  // 0045F17B lea edi, [eax*4]
    Push(c, 0x4u);  // 0045F182 push 0x04
    Push(c, c.edi);  // 0045F184 push edi
    CallAt(c, 0x002FB3D0, 0x0045F18A);  // 0045F185 call 0x002FB3D0
    c.edi = c.edi + c.eax;  // 0045F18A add edi, eax
    c.esp = c.esp + 0x8u;  // 0045F18C add esp, 0x08
    W32(c.esi + 0xCu, c.edi);  // 0045F18F mov [esi+0x0C], edi
    W32(c.esi + 0x4u, c.eax);  // 0045F192 mov [esi+0x04], eax
    W32(c.esi + 0x8u, c.eax);  // 0045F195 mov [esi+0x08], eax
    c.edi = Pop(c);  // 0045F198 pop edi
    SetLow8(c.eax, 0x1u);  // 0045F199 mov al, 0x01
    c.esi = Pop(c);  // 0045F19B pop esi
    return Ret(c, 0x4);  // 0045F19C ret 0x04
}

// HashMap_Dtor_PROLOGUE_4 (0045F1A0): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x0045ca00) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0045F1A0 push 0xFFFFFFFF
    Push(c, 0x33E27Bu);  // 0045F1A2 push 0x33E27B
    c.eax = R32(c.fs_base);  // 0045F1A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045F1AD push eax
    W32(c.fs_base, c.esp);  // 0045F1AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045F1B5 push ecx
    Push(c, c.esi);  // 0045F1B6 push esi
    c.esi = c.ecx;  // 0045F1B7 mov esi, ecx
    Push(c, c.edi);  // 0045F1B9 push edi
    W32(c.esp + 0x8u, c.esi);  // 0045F1BA mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 0045F1BE mov eax, [esi+0x14]
    c.edi = 0u;  // 0045F1C1 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 0045F1C5 mov [esp+0x14], edi
    if (ua != ub) {  // 0045F1C9 jz 0x0045F1D4
        Push(c, c.eax);  // 0045F1CB push eax
        CallAt(c, 0x002F5E10, 0x0045F1D1);  // 0045F1CC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045F1D1 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 0045F1D4 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 0045F1D7 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 0045F1DA mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 0045F1DD add esi, 0x04
    c.ecx = c.esi;  // 0045F1E0 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0045F1E2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0045CA00, 0x0045F1EF);  // 0045F1EA call 0x0045CA00
    c.eax = R32(c.esi + 0x4u);  // 0045F1EF mov eax, [esi+0x04]
    Push(c, c.eax);  // 0045F1F2 push eax
    CallAt(c, 0x002F5E10, 0x0045F1F8);  // 0045F1F3 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 0045F1F8 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0045F1FC add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 0045F1FF mov [esi+0x04], edi
    c.edi = Pop(c);  // 0045F202 pop edi
    c.esi = Pop(c);  // 0045F203 pop esi
    W32(c.fs_base, c.ecx);  // 0045F204 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045F20B add esp, 0x10
    return Ret(c);  // 0045F20E ret
}

// std_vector_ConstructN4_PROLOGUE (0045F2C0): (ecx vector; n, value*; ret 8) storage for n words bought (std_vector_Buy4_PROLOGUE) and, when there is any, filled with *value (std_UninitializedFillN4_PROLOGUE), the end (+8) set past the last (an exception frame on ebp)
void std_vector_ConstructN4_PROLOGUE(X86Context& c) {
    Push(c, c.ebp);  // 0045F2C0 push ebp
    c.ebp = c.esp;  // 0045F2C1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0045F2C3 push 0xFFFFFFFF
    Push(c, 0x33E380u);  // 0045F2C5 push 0x33E380
    c.eax = R32(c.fs_base);  // 0045F2CA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045F2D0 push eax
    W32(c.fs_base, c.esp);  // 0045F2D1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0045F2D8 sub esp, 0x08
    Push(c, c.ebx);  // 0045F2DB push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0045F2DC mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0045F2DF push esi
    Push(c, c.edi);  // 0045F2E0 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0045F2E1 mov [ebp-0x10], esp
    c.esi = c.ecx;  // 0045F2E4 mov esi, ecx
    Push(c, c.ebx);  // 0045F2E6 push ebx
    W32(c.ebp - 0x14u, c.esi);  // 0045F2E7 mov [ebp-0x14], esi
    CallAt(c, 0x0045F150, 0x0045F2EF);  // 0045F2EA call 0x0045F150
    if ((c.eax & 0xFF) != 0) {  // 0045F2F1 jz 0x0045F316
        c.eax = R32(c.ebp + 0x8u);  // 0045F2F3 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0045F2F6 mov ecx, [ebp+0x0C]
        c.edi = R32(c.esi + 0x4u);  // 0045F2F9 mov edi, [esi+0x04]
        Push(c, c.eax);  // 0045F2FC push eax
        Push(c, c.esi);  // 0045F2FD push esi
        Push(c, c.ecx);  // 0045F2FE push ecx
        Push(c, c.ebx);  // 0045F2FF push ebx
        Push(c, c.edi);  // 0045F300 push edi
        W32(c.ebp - 0x4u, 0x0u);  // 0045F301 mov dword ptr [ebp-0x04], 0x00
        CallAt(c, 0x0045D6E0, 0x0045F30D);  // 0045F308 call 0x0045D6E0
        c.edx = c.edi + c.ebx * 4;  // 0045F30D lea edx, [edi+ebx*4]
        c.esp = c.esp + 0x14u;  // 0045F310 add esp, 0x14
        W32(c.esi + 0x8u, c.edx);  // 0045F313 mov [esi+0x08], edx
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0045F316 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0045F319 pop edi
    c.esi = Pop(c);  // 0045F31A pop esi
    W32(c.fs_base, c.ecx);  // 0045F31B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045F322 pop ebx
    c.esp = c.ebp;  // 0045F323 mov esp, ebp
    c.ebp = Pop(c);  // 0045F325 pop ebp
    return Ret(c, 0x8);  // 0045F326 ret 0x08
}

// HashMap_Ctor_PROLOGUE (0045F8B0): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045F8B0 push 0xFFFFFFFF
    Push(c, 0x33E58Bu);  // 0045F8B2 push 0x33E58B
    c.eax = R32(c.fs_base);  // 0045F8B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045F8BD push eax
    W32(c.fs_base, c.esp);  // 0045F8BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045F8C5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0045F8C6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0045F8CA push esi
    c.esi = c.ecx;  // 0045F8CB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0045F8CD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0045F8CF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0045F8D0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0045F8D2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0045F8D5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0045F8D7 mov [esp+0x08], esi
    CallAt(c, 0x0045CA60, 0x0045F8E0);  // 0045F8DB call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 0045F8E0 mov [edi+0x04], eax
    c.eax = 0u;  // 0045F8E3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0045F8E5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0045F8E8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0045F8EB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0045F8EF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0045F8F3 push eax
    Push(c, 0x9u);  // 0045F8F4 push 0x09
    c.ecx = c.esi + 0x10u;  // 0045F8F6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0045F8F9 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x0045F902);  // 0045F8FD call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 0045F902 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0045F906 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0045F90B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0045F90E mov [esi+0x24], eax
    c.edi = Pop(c);  // 0045F911 pop edi
    c.eax = c.esi;  // 0045F912 mov eax, esi
    c.esi = Pop(c);  // 0045F914 pop esi
    W32(c.fs_base, c.ecx);  // 0045F915 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045F91C add esp, 0x10
    return Ret(c, 0x8);  // 0045F91F ret 0x08
}

// HashMap_Ctor_PROLOGUE_2 (0045F930): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead18), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045F930 push 0xFFFFFFFF
    Push(c, 0x33E56Bu);  // 0045F932 push 0x33E56B
    c.eax = R32(c.fs_base);  // 0045F937 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045F93D push eax
    W32(c.fs_base, c.esp);  // 0045F93E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045F945 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0045F946 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0045F94A push esi
    c.esi = c.ecx;  // 0045F94B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0045F94D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0045F94F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0045F950 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0045F952 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0045F955 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0045F957 mov [esp+0x08], esi
    CallAt(c, 0x0045CA40, 0x0045F960);  // 0045F95B call 0x0045CA40
    W32(c.edi + 0x4u, c.eax);  // 0045F960 mov [edi+0x04], eax
    c.eax = 0u;  // 0045F963 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0045F965 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0045F968 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0045F96B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0045F96F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0045F973 push eax
    Push(c, 0x9u);  // 0045F974 push 0x09
    c.ecx = c.esi + 0x10u;  // 0045F976 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0045F979 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x0045F982);  // 0045F97D call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 0045F982 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0045F986 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0045F98B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0045F98E mov [esi+0x24], eax
    c.edi = Pop(c);  // 0045F991 pop edi
    c.eax = c.esi;  // 0045F992 mov eax, esi
    c.esi = Pop(c);  // 0045F994 pop esi
    W32(c.fs_base, c.ecx);  // 0045F995 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045F99C add esp, 0x10
    return Ret(c, 0x8);  // 0045F99F ret 0x08
}

// HashMap_Ctor_PROLOGUE_3 (0045F9B0): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_3(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045F9B0 push 0xFFFFFFFF
    Push(c, 0x33E5ABu);  // 0045F9B2 push 0x33E5AB
    c.eax = R32(c.fs_base);  // 0045F9B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045F9BD push eax
    W32(c.fs_base, c.esp);  // 0045F9BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045F9C5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0045F9C6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0045F9CA push esi
    c.esi = c.ecx;  // 0045F9CB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0045F9CD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0045F9CF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0045F9D0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0045F9D2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0045F9D5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0045F9D7 mov [esp+0x08], esi
    CallAt(c, 0x0045CA60, 0x0045F9E0);  // 0045F9DB call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 0045F9E0 mov [edi+0x04], eax
    c.eax = 0u;  // 0045F9E3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0045F9E5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0045F9E8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0045F9EB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0045F9EF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0045F9F3 push eax
    Push(c, 0x9u);  // 0045F9F4 push 0x09
    c.ecx = c.esi + 0x10u;  // 0045F9F6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0045F9F9 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x0045FA02);  // 0045F9FD call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 0045FA02 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0045FA06 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0045FA0B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0045FA0E mov [esi+0x24], eax
    c.edi = Pop(c);  // 0045FA11 pop edi
    c.eax = c.esi;  // 0045FA12 mov eax, esi
    c.esi = Pop(c);  // 0045FA14 pop esi
    W32(c.fs_base, c.ecx);  // 0045FA15 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045FA1C add esp, 0x10
    return Ret(c, 0x8);  // 0045FA1F ret 0x08
}

// HashMap_Ctor_PROLOGUE_4 (0045FA30): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_4(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045FA30 push 0xFFFFFFFF
    Push(c, 0x33E5CBu);  // 0045FA32 push 0x33E5CB
    c.eax = R32(c.fs_base);  // 0045FA37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045FA3D push eax
    W32(c.fs_base, c.esp);  // 0045FA3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045FA45 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0045FA46 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0045FA4A push esi
    c.esi = c.ecx;  // 0045FA4B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0045FA4D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0045FA4F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0045FA50 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0045FA52 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0045FA55 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0045FA57 mov [esp+0x08], esi
    CallAt(c, 0x0045CA60, 0x0045FA60);  // 0045FA5B call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 0045FA60 mov [edi+0x04], eax
    c.eax = 0u;  // 0045FA63 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0045FA65 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0045FA68 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0045FA6B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0045FA6F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0045FA73 push eax
    Push(c, 0x9u);  // 0045FA74 push 0x09
    c.ecx = c.esi + 0x10u;  // 0045FA76 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0045FA79 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x0045FA82);  // 0045FA7D call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 0045FA82 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0045FA86 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0045FA8B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0045FA8E mov [esi+0x24], eax
    c.edi = Pop(c);  // 0045FA91 pop edi
    c.eax = c.esi;  // 0045FA92 mov eax, esi
    c.esi = Pop(c);  // 0045FA94 pop esi
    W32(c.fs_base, c.ecx);  // 0045FA95 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045FA9C add esp, 0x10
    return Ret(c, 0x8);  // 0045FA9F ret 0x08
}

// HashMap_Ctor_PROLOGUE_5 (0045FAB0): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead18), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_5(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045FAB0 push 0xFFFFFFFF
    Push(c, 0x33E5EBu);  // 0045FAB2 push 0x33E5EB
    c.eax = R32(c.fs_base);  // 0045FAB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045FABD push eax
    W32(c.fs_base, c.esp);  // 0045FABE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045FAC5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0045FAC6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0045FACA push esi
    c.esi = c.ecx;  // 0045FACB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0045FACD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0045FACF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0045FAD0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0045FAD2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0045FAD5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0045FAD7 mov [esp+0x08], esi
    CallAt(c, 0x0045CA40, 0x0045FAE0);  // 0045FADB call 0x0045CA40
    W32(c.edi + 0x4u, c.eax);  // 0045FAE0 mov [edi+0x04], eax
    c.eax = 0u;  // 0045FAE3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0045FAE5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0045FAE8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0045FAEB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0045FAEF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0045FAF3 push eax
    Push(c, 0x9u);  // 0045FAF4 push 0x09
    c.ecx = c.esi + 0x10u;  // 0045FAF6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0045FAF9 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x0045FB02);  // 0045FAFD call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 0045FB02 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0045FB06 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0045FB0B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0045FB0E mov [esi+0x24], eax
    c.edi = Pop(c);  // 0045FB11 pop edi
    c.eax = c.esi;  // 0045FB12 mov eax, esi
    c.esi = Pop(c);  // 0045FB14 pop esi
    W32(c.fs_base, c.ecx);  // 0045FB15 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045FB1C add esp, 0x10
    return Ret(c, 0x8);  // 0045FB1F ret 0x08
}

// HashMap_Ctor_PROLOGUE_6 (0045FB30): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_6(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045FB30 push 0xFFFFFFFF
    Push(c, 0x33E60Bu);  // 0045FB32 push 0x33E60B
    c.eax = R32(c.fs_base);  // 0045FB37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045FB3D push eax
    W32(c.fs_base, c.esp);  // 0045FB3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045FB45 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0045FB46 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0045FB4A push esi
    c.esi = c.ecx;  // 0045FB4B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0045FB4D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0045FB4F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0045FB50 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0045FB52 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0045FB55 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0045FB57 mov [esp+0x08], esi
    CallAt(c, 0x0045CA60, 0x0045FB60);  // 0045FB5B call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 0045FB60 mov [edi+0x04], eax
    c.eax = 0u;  // 0045FB63 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0045FB65 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0045FB68 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0045FB6B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0045FB6F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0045FB73 push eax
    Push(c, 0x9u);  // 0045FB74 push 0x09
    c.ecx = c.esi + 0x10u;  // 0045FB76 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0045FB79 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x0045FB82);  // 0045FB7D call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 0045FB82 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0045FB86 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0045FB8B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0045FB8E mov [esi+0x24], eax
    c.edi = Pop(c);  // 0045FB91 pop edi
    c.eax = c.esi;  // 0045FB92 mov eax, esi
    c.esi = Pop(c);  // 0045FB94 pop esi
    W32(c.fs_base, c.ecx);  // 0045FB95 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045FB9C add esp, 0x10
    return Ret(c, 0x8);  // 0045FB9F ret 0x08
}

// HashMap_Ctor_PROLOGUE_7 (0045FBB0): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_7(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045FBB0 push 0xFFFFFFFF
    Push(c, 0x33E64Bu);  // 0045FBB2 push 0x33E64B
    c.eax = R32(c.fs_base);  // 0045FBB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045FBBD push eax
    W32(c.fs_base, c.esp);  // 0045FBBE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045FBC5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0045FBC6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0045FBCA push esi
    c.esi = c.ecx;  // 0045FBCB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0045FBCD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0045FBCF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0045FBD0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0045FBD2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0045FBD5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0045FBD7 mov [esp+0x08], esi
    CallAt(c, 0x0045CA60, 0x0045FBE0);  // 0045FBDB call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 0045FBE0 mov [edi+0x04], eax
    c.eax = 0u;  // 0045FBE3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0045FBE5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0045FBE8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0045FBEB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0045FBEF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0045FBF3 push eax
    Push(c, 0x9u);  // 0045FBF4 push 0x09
    c.ecx = c.esi + 0x10u;  // 0045FBF6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0045FBF9 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x0045FC02);  // 0045FBFD call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 0045FC02 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0045FC06 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0045FC0B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0045FC0E mov [esi+0x24], eax
    c.edi = Pop(c);  // 0045FC11 pop edi
    c.eax = c.esi;  // 0045FC12 mov eax, esi
    c.esi = Pop(c);  // 0045FC14 pop esi
    W32(c.fs_base, c.ecx);  // 0045FC15 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045FC1C add esp, 0x10
    return Ret(c, 0x8);  // 0045FC1F ret 0x08
}

// HashMap_Ctor_PROLOGUE_8 (0045FC30): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_8(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045FC30 push 0xFFFFFFFF
    Push(c, 0x33E66Bu);  // 0045FC32 push 0x33E66B
    c.eax = R32(c.fs_base);  // 0045FC37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045FC3D push eax
    W32(c.fs_base, c.esp);  // 0045FC3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045FC45 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0045FC46 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0045FC4A push esi
    c.esi = c.ecx;  // 0045FC4B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0045FC4D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0045FC4F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0045FC50 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0045FC52 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0045FC55 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0045FC57 mov [esp+0x08], esi
    CallAt(c, 0x0045CA60, 0x0045FC60);  // 0045FC5B call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 0045FC60 mov [edi+0x04], eax
    c.eax = 0u;  // 0045FC63 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0045FC65 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0045FC68 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0045FC6B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0045FC6F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0045FC73 push eax
    Push(c, 0x9u);  // 0045FC74 push 0x09
    c.ecx = c.esi + 0x10u;  // 0045FC76 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0045FC79 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x0045FC82);  // 0045FC7D call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 0045FC82 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0045FC86 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0045FC8B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0045FC8E mov [esi+0x24], eax
    c.edi = Pop(c);  // 0045FC91 pop edi
    c.eax = c.esi;  // 0045FC92 mov eax, esi
    c.esi = Pop(c);  // 0045FC94 pop esi
    W32(c.fs_base, c.ecx);  // 0045FC95 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045FC9C add esp, 0x10
    return Ret(c, 0x8);  // 0045FC9F ret 0x08
}

// HashMap_Ctor_PROLOGUE_9 (0045FCB0): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead18), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_9(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045FCB0 push 0xFFFFFFFF
    Push(c, 0x33E62Bu);  // 0045FCB2 push 0x33E62B
    c.eax = R32(c.fs_base);  // 0045FCB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045FCBD push eax
    W32(c.fs_base, c.esp);  // 0045FCBE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045FCC5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0045FCC6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0045FCCA push esi
    c.esi = c.ecx;  // 0045FCCB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0045FCCD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0045FCCF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0045FCD0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0045FCD2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0045FCD5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0045FCD7 mov [esp+0x08], esi
    CallAt(c, 0x0045CA40, 0x0045FCE0);  // 0045FCDB call 0x0045CA40
    W32(c.edi + 0x4u, c.eax);  // 0045FCE0 mov [edi+0x04], eax
    c.eax = 0u;  // 0045FCE3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0045FCE5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0045FCE8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0045FCEB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0045FCEF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0045FCF3 push eax
    Push(c, 0x9u);  // 0045FCF4 push 0x09
    c.ecx = c.esi + 0x10u;  // 0045FCF6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0045FCF9 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x0045FD02);  // 0045FCFD call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 0045FD02 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0045FD06 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0045FD0B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0045FD0E mov [esi+0x24], eax
    c.edi = Pop(c);  // 0045FD11 pop edi
    c.eax = c.esi;  // 0045FD12 mov eax, esi
    c.esi = Pop(c);  // 0045FD14 pop esi
    W32(c.fs_base, c.ecx);  // 0045FD15 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045FD1C add esp, 0x10
    return Ret(c, 0x8);  // 0045FD1F ret 0x08
}

// HashMap_Dtor_PROLOGUE_5 (0045FE40): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x0045f110) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_5(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0045FE40 push 0xFFFFFFFF
    Push(c, 0x33E6EBu);  // 0045FE42 push 0x33E6EB
    c.eax = R32(c.fs_base);  // 0045FE47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045FE4D push eax
    W32(c.fs_base, c.esp);  // 0045FE4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045FE55 push ecx
    Push(c, c.esi);  // 0045FE56 push esi
    c.esi = c.ecx;  // 0045FE57 mov esi, ecx
    Push(c, c.edi);  // 0045FE59 push edi
    W32(c.esp + 0x8u, c.esi);  // 0045FE5A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 0045FE5E mov eax, [esi+0x14]
    c.edi = 0u;  // 0045FE61 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 0045FE65 mov [esp+0x14], edi
    if (ua != ub) {  // 0045FE69 jz 0x0045FE74
        Push(c, c.eax);  // 0045FE6B push eax
        CallAt(c, 0x002F5E10, 0x0045FE71);  // 0045FE6C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045FE71 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 0045FE74 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 0045FE77 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 0045FE7A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 0045FE7D add esi, 0x04
    c.ecx = c.esi;  // 0045FE80 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0045FE82 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0045F110, 0x0045FE8F);  // 0045FE8A call 0x0045F110
    c.eax = R32(c.esi + 0x4u);  // 0045FE8F mov eax, [esi+0x04]
    Push(c, c.eax);  // 0045FE92 push eax
    CallAt(c, 0x002F5E10, 0x0045FE98);  // 0045FE93 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 0045FE98 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0045FE9C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 0045FE9F mov [esi+0x04], edi
    c.edi = Pop(c);  // 0045FEA2 pop edi
    c.esi = Pop(c);  // 0045FEA3 pop esi
    W32(c.fs_base, c.ecx);  // 0045FEA4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045FEAB add esp, 0x10
    return Ret(c);  // 0045FEAE ret
}

// HashMap_Ctor_PROLOGUE_10 (0045FEB0): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045FEB0 push 0xFFFFFFFF
    Push(c, 0x33E13Bu);  // 0045FEB2 push 0x33E13B
    c.eax = R32(c.fs_base);  // 0045FEB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045FEBD push eax
    W32(c.fs_base, c.esp);  // 0045FEBE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045FEC5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0045FEC6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0045FECA push esi
    c.esi = c.ecx;  // 0045FECB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0045FECD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0045FECF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0045FED0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0045FED2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0045FED5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0045FED7 mov [esp+0x08], esi
    CallAt(c, 0x0045CA60, 0x0045FEE0);  // 0045FEDB call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 0045FEE0 mov [edi+0x04], eax
    c.eax = 0u;  // 0045FEE3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0045FEE5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0045FEE8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0045FEEB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0045FEEF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0045FEF3 push eax
    Push(c, 0x9u);  // 0045FEF4 push 0x09
    c.ecx = c.esi + 0x10u;  // 0045FEF6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0045FEF9 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x0045FF02);  // 0045FEFD call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 0045FF02 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0045FF06 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0045FF0B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0045FF0E mov [esi+0x24], eax
    c.edi = Pop(c);  // 0045FF11 pop edi
    c.eax = c.esi;  // 0045FF12 mov eax, esi
    c.esi = Pop(c);  // 0045FF14 pop esi
    W32(c.fs_base, c.ecx);  // 0045FF15 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045FF1C add esp, 0x10
    return Ret(c, 0x8);  // 0045FF1F ret 0x08
}

// HashMap_CopyCtor_PROLOGUE (0045FF30): (ecx map, src; ret 4) the traits byte copied from src, a node list head (NewListHead10), size and buckets zeroed, then HashMap_CopyFrom_PROLOGUE from src (an SEH frame); returns the map
void HashMap_CopyCtor_PROLOGUE(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045FF30 push 0xFFFFFFFF
    Push(c, 0x33E716u);  // 0045FF32 push 0x33E716
    c.eax = R32(c.fs_base);  // 0045FF37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045FF3D push eax
    W32(c.fs_base, c.esp);  // 0045FF3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045FF45 push ecx
    Push(c, c.ebx);  // 0045FF46 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0045FF47 mov ebx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0045FF4B mov al, byte ptr [ebx]
    Push(c, c.esi);  // 0045FF4D push esi
    c.esi = c.ecx;  // 0045FF4E mov esi, ecx
    Push(c, c.edi);  // 0045FF50 push edi
    c.edi = c.esi + 0x4u;  // 0045FF51 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0045FF54 mov ecx, edi
    W32(c.esp + 0xCu, c.esi);  // 0045FF56 mov [esp+0x0C], esi
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0045FF5A mov byte ptr [esi], al
    CallAt(c, 0x0045CA60, 0x0045FF61);  // 0045FF5C call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 0045FF61 mov [edi+0x04], eax
    c.eax = 0u;  // 0045FF64 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0045FF66 mov [edi+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 0045FF69 mov [esp+0x18], eax
    W32(c.esi + 0x14u, c.eax);  // 0045FF6D mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 0045FF70 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 0045FF73 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 0045FF76 push ebx
    c.ecx = c.esi;  // 0045FF77 mov ecx, esi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0045FF79 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0045F650, 0x0045FF83);  // 0045FF7E call 0x0045F650
    c.ecx = R32(c.esp + 0x10u);  // 0045FF83 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0045FF87 pop edi
    c.eax = c.esi;  // 0045FF88 mov eax, esi
    c.esi = Pop(c);  // 0045FF8A pop esi
    c.ebx = Pop(c);  // 0045FF8B pop ebx
    W32(c.fs_base, c.ecx);  // 0045FF8C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045FF93 add esp, 0x10
    return Ret(c, 0x4);  // 0045FF96 ret 0x04
}

// HashMap_Ctor_PROLOGUE_11 (0045FFA0): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_11(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045FFA0 push 0xFFFFFFFF
    Push(c, 0x33E15Bu);  // 0045FFA2 push 0x33E15B
    c.eax = R32(c.fs_base);  // 0045FFA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045FFAD push eax
    W32(c.fs_base, c.esp);  // 0045FFAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045FFB5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0045FFB6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0045FFBA push esi
    c.esi = c.ecx;  // 0045FFBB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0045FFBD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0045FFBF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0045FFC0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0045FFC2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0045FFC5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0045FFC7 mov [esp+0x08], esi
    CallAt(c, 0x0045CA60, 0x0045FFD0);  // 0045FFCB call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 0045FFD0 mov [edi+0x04], eax
    c.eax = 0u;  // 0045FFD3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0045FFD5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0045FFD8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0045FFDB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0045FFDF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0045FFE3 push eax
    Push(c, 0x9u);  // 0045FFE4 push 0x09
    c.ecx = c.esi + 0x10u;  // 0045FFE6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0045FFE9 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x0045FFF2);  // 0045FFED call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 0045FFF2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0045FFF6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0045FFFB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0045FFFE mov [esi+0x24], eax
    c.edi = Pop(c);  // 00460001 pop edi
    c.eax = c.esi;  // 00460002 mov eax, esi
    c.esi = Pop(c);  // 00460004 pop esi
    W32(c.fs_base, c.ecx);  // 00460005 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0046000C add esp, 0x10
    return Ret(c, 0x8);  // 0046000F ret 0x08
}

// HashMap_CopyCtor_PROLOGUE_2 (00460020): (ecx map, src; ret 4) the traits byte copied from src, a node list head (NewListHead10), size and buckets zeroed, then HashMap_CopyFrom_PROLOGUE_2 from src (an SEH frame); returns the map
void HashMap_CopyCtor_PROLOGUE_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00460020 push 0xFFFFFFFF
    Push(c, 0x33E736u);  // 00460022 push 0x33E736
    c.eax = R32(c.fs_base);  // 00460027 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046002D push eax
    W32(c.fs_base, c.esp);  // 0046002E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00460035 push ecx
    Push(c, c.ebx);  // 00460036 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00460037 mov ebx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0046003B mov al, byte ptr [ebx]
    Push(c, c.esi);  // 0046003D push esi
    c.esi = c.ecx;  // 0046003E mov esi, ecx
    Push(c, c.edi);  // 00460040 push edi
    c.edi = c.esi + 0x4u;  // 00460041 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00460044 mov ecx, edi
    W32(c.esp + 0xCu, c.esi);  // 00460046 mov [esp+0x0C], esi
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0046004A mov byte ptr [esi], al
    CallAt(c, 0x0045CA60, 0x00460051);  // 0046004C call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 00460051 mov [edi+0x04], eax
    c.eax = 0u;  // 00460054 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00460056 mov [edi+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 00460059 mov [esp+0x18], eax
    W32(c.esi + 0x14u, c.eax);  // 0046005D mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 00460060 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 00460063 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 00460066 push ebx
    c.ecx = c.esi;  // 00460067 mov ecx, esi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00460069 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0045F760, 0x00460073);  // 0046006E call 0x0045F760
    c.ecx = R32(c.esp + 0x10u);  // 00460073 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00460077 pop edi
    c.eax = c.esi;  // 00460078 mov eax, esi
    c.esi = Pop(c);  // 0046007A pop esi
    c.ebx = Pop(c);  // 0046007B pop ebx
    W32(c.fs_base, c.ecx);  // 0046007C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00460083 add esp, 0x10
    return Ret(c, 0x4);  // 00460086 ret 0x04
}

// HashMap_Ctor_PROLOGUE_12 (00460090): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_12(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00460090 push 0xFFFFFFFF
    Push(c, 0x33E17Bu);  // 00460092 push 0x33E17B
    c.eax = R32(c.fs_base);  // 00460097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046009D push eax
    W32(c.fs_base, c.esp);  // 0046009E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004600A5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 004600A6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 004600AA push esi
    c.esi = c.ecx;  // 004600AB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004600AD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 004600AF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 004600B0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 004600B2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 004600B5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 004600B7 mov [esp+0x08], esi
    CallAt(c, 0x0045CA60, 0x004600C0);  // 004600BB call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 004600C0 mov [edi+0x04], eax
    c.eax = 0u;  // 004600C3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 004600C5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 004600C8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 004600CB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 004600CF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004600D3 push eax
    Push(c, 0x9u);  // 004600D4 push 0x09
    c.ecx = c.esi + 0x10u;  // 004600D6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 004600D9 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x004600E2);  // 004600DD call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 004600E2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 004600E6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 004600EB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 004600EE mov [esi+0x24], eax
    c.edi = Pop(c);  // 004600F1 pop edi
    c.eax = c.esi;  // 004600F2 mov eax, esi
    c.esi = Pop(c);  // 004600F4 pop esi
    W32(c.fs_base, c.ecx);  // 004600F5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004600FC add esp, 0x10
    return Ret(c, 0x8);  // 004600FF ret 0x08
}

// HashMap_CopyCtor_PROLOGUE_3 (00460110): (ecx map, src; ret 4) the traits byte copied from src, a node list head (NewListHead10), size and buckets zeroed, then HashMap_CopyFrom_PROLOGUE_2 from src (an SEH frame); returns the map
void HashMap_CopyCtor_PROLOGUE_3(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00460110 push 0xFFFFFFFF
    Push(c, 0x33E756u);  // 00460112 push 0x33E756
    c.eax = R32(c.fs_base);  // 00460117 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046011D push eax
    W32(c.fs_base, c.esp);  // 0046011E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00460125 push ecx
    Push(c, c.ebx);  // 00460126 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00460127 mov ebx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0046012B mov al, byte ptr [ebx]
    Push(c, c.esi);  // 0046012D push esi
    c.esi = c.ecx;  // 0046012E mov esi, ecx
    Push(c, c.edi);  // 00460130 push edi
    c.edi = c.esi + 0x4u;  // 00460131 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00460134 mov ecx, edi
    W32(c.esp + 0xCu, c.esi);  // 00460136 mov [esp+0x0C], esi
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0046013A mov byte ptr [esi], al
    CallAt(c, 0x0045CA60, 0x00460141);  // 0046013C call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 00460141 mov [edi+0x04], eax
    c.eax = 0u;  // 00460144 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00460146 mov [edi+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 00460149 mov [esp+0x18], eax
    W32(c.esi + 0x14u, c.eax);  // 0046014D mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 00460150 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 00460153 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 00460156 push ebx
    c.ecx = c.esi;  // 00460157 mov ecx, esi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00460159 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0045F760, 0x00460163);  // 0046015E call 0x0045F760
    c.ecx = R32(c.esp + 0x10u);  // 00460163 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00460167 pop edi
    c.eax = c.esi;  // 00460168 mov eax, esi
    c.esi = Pop(c);  // 0046016A pop esi
    c.ebx = Pop(c);  // 0046016B pop ebx
    W32(c.fs_base, c.ecx);  // 0046016C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00460173 add esp, 0x10
    return Ret(c, 0x4);  // 00460176 ret 0x04
}

// HashMap_Ctor_PROLOGUE_13 (00460180): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_13(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00460180 push 0xFFFFFFFF
    Push(c, 0x33E19Bu);  // 00460182 push 0x33E19B
    c.eax = R32(c.fs_base);  // 00460187 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046018D push eax
    W32(c.fs_base, c.esp);  // 0046018E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00460195 push ecx
    c.eax = R32(c.esp + 0x14u);  // 00460196 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0046019A push esi
    c.esi = c.ecx;  // 0046019B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0046019D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0046019F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 004601A0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 004601A2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 004601A5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 004601A7 mov [esp+0x08], esi
    CallAt(c, 0x0045CA60, 0x004601B0);  // 004601AB call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 004601B0 mov [edi+0x04], eax
    c.eax = 0u;  // 004601B3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 004601B5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 004601B8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 004601BB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 004601BF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004601C3 push eax
    Push(c, 0x9u);  // 004601C4 push 0x09
    c.ecx = c.esi + 0x10u;  // 004601C6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 004601C9 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x004601D2);  // 004601CD call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 004601D2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 004601D6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 004601DB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 004601DE mov [esi+0x24], eax
    c.edi = Pop(c);  // 004601E1 pop edi
    c.eax = c.esi;  // 004601E2 mov eax, esi
    c.esi = Pop(c);  // 004601E4 pop esi
    W32(c.fs_base, c.ecx);  // 004601E5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004601EC add esp, 0x10
    return Ret(c, 0x8);  // 004601EF ret 0x08
}

// HashMap_CopyCtor_PROLOGUE_4 (00460200): (ecx map, src; ret 4) the traits byte copied from src, a node list head (NewListHead10), size and buckets zeroed, then HashMap_CopyFrom_PROLOGUE_2 from src (an SEH frame); returns the map
void HashMap_CopyCtor_PROLOGUE_4(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00460200 push 0xFFFFFFFF
    Push(c, 0x33E776u);  // 00460202 push 0x33E776
    c.eax = R32(c.fs_base);  // 00460207 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046020D push eax
    W32(c.fs_base, c.esp);  // 0046020E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00460215 push ecx
    Push(c, c.ebx);  // 00460216 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00460217 mov ebx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0046021B mov al, byte ptr [ebx]
    Push(c, c.esi);  // 0046021D push esi
    c.esi = c.ecx;  // 0046021E mov esi, ecx
    Push(c, c.edi);  // 00460220 push edi
    c.edi = c.esi + 0x4u;  // 00460221 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00460224 mov ecx, edi
    W32(c.esp + 0xCu, c.esi);  // 00460226 mov [esp+0x0C], esi
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0046022A mov byte ptr [esi], al
    CallAt(c, 0x0045CA60, 0x00460231);  // 0046022C call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 00460231 mov [edi+0x04], eax
    c.eax = 0u;  // 00460234 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00460236 mov [edi+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 00460239 mov [esp+0x18], eax
    W32(c.esi + 0x14u, c.eax);  // 0046023D mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 00460240 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 00460243 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 00460246 push ebx
    c.ecx = c.esi;  // 00460247 mov ecx, esi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00460249 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0045F760, 0x00460253);  // 0046024E call 0x0045F760
    c.ecx = R32(c.esp + 0x10u);  // 00460253 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00460257 pop edi
    c.eax = c.esi;  // 00460258 mov eax, esi
    c.esi = Pop(c);  // 0046025A pop esi
    c.ebx = Pop(c);  // 0046025B pop ebx
    W32(c.fs_base, c.ecx);  // 0046025C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00460263 add esp, 0x10
    return Ret(c, 0x4);  // 00460266 ret 0x04
}

// HashMap_Ctor_PROLOGUE_14 (00460270): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_14(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00460270 push 0xFFFFFFFF
    Push(c, 0x33E1BBu);  // 00460272 push 0x33E1BB
    c.eax = R32(c.fs_base);  // 00460277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046027D push eax
    W32(c.fs_base, c.esp);  // 0046027E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00460285 push ecx
    c.eax = R32(c.esp + 0x14u);  // 00460286 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0046028A push esi
    c.esi = c.ecx;  // 0046028B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0046028D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0046028F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 00460290 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 00460292 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00460295 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 00460297 mov [esp+0x08], esi
    CallAt(c, 0x0045CA60, 0x004602A0);  // 0046029B call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 004602A0 mov [edi+0x04], eax
    c.eax = 0u;  // 004602A3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 004602A5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 004602A8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 004602AB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 004602AF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004602B3 push eax
    Push(c, 0x9u);  // 004602B4 push 0x09
    c.ecx = c.esi + 0x10u;  // 004602B6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 004602B9 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x004602C2);  // 004602BD call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 004602C2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 004602C6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 004602CB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 004602CE mov [esi+0x24], eax
    c.edi = Pop(c);  // 004602D1 pop edi
    c.eax = c.esi;  // 004602D2 mov eax, esi
    c.esi = Pop(c);  // 004602D4 pop esi
    W32(c.fs_base, c.ecx);  // 004602D5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004602DC add esp, 0x10
    return Ret(c, 0x8);  // 004602DF ret 0x08
}

// HashMap_CopyCtor_PROLOGUE_5 (004602F0): (ecx map, src; ret 4) the traits byte copied from src, a node list head (NewListHead10), size and buckets zeroed, then HashMap_CopyFrom_PROLOGUE_2 from src (an SEH frame); returns the map
void HashMap_CopyCtor_PROLOGUE_5(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004602F0 push 0xFFFFFFFF
    Push(c, 0x33E796u);  // 004602F2 push 0x33E796
    c.eax = R32(c.fs_base);  // 004602F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004602FD push eax
    W32(c.fs_base, c.esp);  // 004602FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00460305 push ecx
    Push(c, c.ebx);  // 00460306 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00460307 mov ebx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0046030B mov al, byte ptr [ebx]
    Push(c, c.esi);  // 0046030D push esi
    c.esi = c.ecx;  // 0046030E mov esi, ecx
    Push(c, c.edi);  // 00460310 push edi
    c.edi = c.esi + 0x4u;  // 00460311 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00460314 mov ecx, edi
    W32(c.esp + 0xCu, c.esi);  // 00460316 mov [esp+0x0C], esi
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0046031A mov byte ptr [esi], al
    CallAt(c, 0x0045CA60, 0x00460321);  // 0046031C call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 00460321 mov [edi+0x04], eax
    c.eax = 0u;  // 00460324 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00460326 mov [edi+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 00460329 mov [esp+0x18], eax
    W32(c.esi + 0x14u, c.eax);  // 0046032D mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 00460330 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 00460333 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 00460336 push ebx
    c.ecx = c.esi;  // 00460337 mov ecx, esi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00460339 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0045F760, 0x00460343);  // 0046033E call 0x0045F760
    c.ecx = R32(c.esp + 0x10u);  // 00460343 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00460347 pop edi
    c.eax = c.esi;  // 00460348 mov eax, esi
    c.esi = Pop(c);  // 0046034A pop esi
    c.ebx = Pop(c);  // 0046034B pop ebx
    W32(c.fs_base, c.ecx);  // 0046034C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00460353 add esp, 0x10
    return Ret(c, 0x4);  // 00460356 ret 0x04
}

// HashMap_CopyCtor_PROLOGUE_6 (00460D40): (ecx map, src; ret 4) the traits byte copied from src, a node list head (NewListHead10), size and buckets zeroed, then HashMap_CopyFrom_PROLOGUE from src (an SEH frame); returns the map
void HashMap_CopyCtor_PROLOGUE_6(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00460D40 push 0xFFFFFFFF
    Push(c, 0x33E7B6u);  // 00460D42 push 0x33E7B6
    c.eax = R32(c.fs_base);  // 00460D47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00460D4D push eax
    W32(c.fs_base, c.esp);  // 00460D4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00460D55 push ecx
    Push(c, c.ebx);  // 00460D56 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00460D57 mov ebx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 00460D5B mov al, byte ptr [ebx]
    Push(c, c.esi);  // 00460D5D push esi
    c.esi = c.ecx;  // 00460D5E mov esi, ecx
    Push(c, c.edi);  // 00460D60 push edi
    c.edi = c.esi + 0x4u;  // 00460D61 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00460D64 mov ecx, edi
    W32(c.esp + 0xCu, c.esi);  // 00460D66 mov [esp+0x0C], esi
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00460D6A mov byte ptr [esi], al
    CallAt(c, 0x0045CA60, 0x00460D71);  // 00460D6C call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 00460D71 mov [edi+0x04], eax
    c.eax = 0u;  // 00460D74 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00460D76 mov [edi+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 00460D79 mov [esp+0x18], eax
    W32(c.esi + 0x14u, c.eax);  // 00460D7D mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 00460D80 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 00460D83 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 00460D86 push ebx
    c.ecx = c.esi;  // 00460D87 mov ecx, esi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00460D89 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0045F650, 0x00460D93);  // 00460D8E call 0x0045F650
    c.ecx = R32(c.esp + 0x10u);  // 00460D93 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00460D97 pop edi
    c.eax = c.esi;  // 00460D98 mov eax, esi
    c.esi = Pop(c);  // 00460D9A pop esi
    c.ebx = Pop(c);  // 00460D9B pop ebx
    W32(c.fs_base, c.ecx);  // 00460D9C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00460DA3 add esp, 0x10
    return Ret(c, 0x4);  // 00460DA6 ret 0x04
}

// HashMap_CopyCtor_PROLOGUE_7 (00460DB0): (ecx map, src; ret 4) the traits byte copied from src, a node list head (NewListHead10), size and buckets zeroed, then HashMap_CopyFrom_PROLOGUE from src (an SEH frame); returns the map
void HashMap_CopyCtor_PROLOGUE_7(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00460DB0 push 0xFFFFFFFF
    Push(c, 0x33E7D6u);  // 00460DB2 push 0x33E7D6
    c.eax = R32(c.fs_base);  // 00460DB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00460DBD push eax
    W32(c.fs_base, c.esp);  // 00460DBE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00460DC5 push ecx
    Push(c, c.ebx);  // 00460DC6 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00460DC7 mov ebx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 00460DCB mov al, byte ptr [ebx]
    Push(c, c.esi);  // 00460DCD push esi
    c.esi = c.ecx;  // 00460DCE mov esi, ecx
    Push(c, c.edi);  // 00460DD0 push edi
    c.edi = c.esi + 0x4u;  // 00460DD1 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00460DD4 mov ecx, edi
    W32(c.esp + 0xCu, c.esi);  // 00460DD6 mov [esp+0x0C], esi
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00460DDA mov byte ptr [esi], al
    CallAt(c, 0x0045CA60, 0x00460DE1);  // 00460DDC call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 00460DE1 mov [edi+0x04], eax
    c.eax = 0u;  // 00460DE4 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00460DE6 mov [edi+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 00460DE9 mov [esp+0x18], eax
    W32(c.esi + 0x14u, c.eax);  // 00460DED mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 00460DF0 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 00460DF3 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 00460DF6 push ebx
    c.ecx = c.esi;  // 00460DF7 mov ecx, esi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00460DF9 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0045F650, 0x00460E03);  // 00460DFE call 0x0045F650
    c.ecx = R32(c.esp + 0x10u);  // 00460E03 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00460E07 pop edi
    c.eax = c.esi;  // 00460E08 mov eax, esi
    c.esi = Pop(c);  // 00460E0A pop esi
    c.ebx = Pop(c);  // 00460E0B pop ebx
    W32(c.fs_base, c.ecx);  // 00460E0C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00460E13 add esp, 0x10
    return Ret(c, 0x4);  // 00460E16 ret 0x04
}

// HashMap_CopyCtor_PROLOGUE_8 (00460E20): (ecx map, src; ret 4) the traits byte copied from src, a node list head (NewListHead10), size and buckets zeroed, then HashMap_CopyFrom_PROLOGUE_2 from src (an SEH frame); returns the map
void HashMap_CopyCtor_PROLOGUE_8(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00460E20 push 0xFFFFFFFF
    Push(c, 0x33E7F6u);  // 00460E22 push 0x33E7F6
    c.eax = R32(c.fs_base);  // 00460E27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00460E2D push eax
    W32(c.fs_base, c.esp);  // 00460E2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00460E35 push ecx
    Push(c, c.ebx);  // 00460E36 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00460E37 mov ebx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 00460E3B mov al, byte ptr [ebx]
    Push(c, c.esi);  // 00460E3D push esi
    c.esi = c.ecx;  // 00460E3E mov esi, ecx
    Push(c, c.edi);  // 00460E40 push edi
    c.edi = c.esi + 0x4u;  // 00460E41 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00460E44 mov ecx, edi
    W32(c.esp + 0xCu, c.esi);  // 00460E46 mov [esp+0x0C], esi
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00460E4A mov byte ptr [esi], al
    CallAt(c, 0x0045CA60, 0x00460E51);  // 00460E4C call 0x0045CA60
    W32(c.edi + 0x4u, c.eax);  // 00460E51 mov [edi+0x04], eax
    c.eax = 0u;  // 00460E54 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00460E56 mov [edi+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 00460E59 mov [esp+0x18], eax
    W32(c.esi + 0x14u, c.eax);  // 00460E5D mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 00460E60 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 00460E63 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 00460E66 push ebx
    c.ecx = c.esi;  // 00460E67 mov ecx, esi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00460E69 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0045F760, 0x00460E73);  // 00460E6E call 0x0045F760
    c.ecx = R32(c.esp + 0x10u);  // 00460E73 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00460E77 pop edi
    c.eax = c.esi;  // 00460E78 mov eax, esi
    c.esi = Pop(c);  // 00460E7A pop esi
    c.ebx = Pop(c);  // 00460E7B pop ebx
    W32(c.fs_base, c.ecx);  // 00460E7C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00460E83 add esp, 0x10
    return Ret(c, 0x4);  // 00460E86 ret 0x04
}

// HashMap_CopyCtor_PROLOGUE_9 (00460E90): (ecx map, src; ret 4) the traits byte copied from src, a node list head (NewListHead18), size and buckets zeroed, then HashMap_CopyFrom_PROLOGUE_3 from src (an SEH frame); returns the map
void HashMap_CopyCtor_PROLOGUE_9(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00460E90 push 0xFFFFFFFF
    Push(c, 0x33E816u);  // 00460E92 push 0x33E816
    c.eax = R32(c.fs_base);  // 00460E97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00460E9D push eax
    W32(c.fs_base, c.esp);  // 00460E9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00460EA5 push ecx
    Push(c, c.ebx);  // 00460EA6 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00460EA7 mov ebx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 00460EAB mov al, byte ptr [ebx]
    Push(c, c.esi);  // 00460EAD push esi
    c.esi = c.ecx;  // 00460EAE mov esi, ecx
    Push(c, c.edi);  // 00460EB0 push edi
    c.edi = c.esi + 0x4u;  // 00460EB1 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00460EB4 mov ecx, edi
    W32(c.esp + 0xCu, c.esi);  // 00460EB6 mov [esp+0x0C], esi
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00460EBA mov byte ptr [esi], al
    CallAt(c, 0x0045CA40, 0x00460EC1);  // 00460EBC call 0x0045CA40
    W32(c.edi + 0x4u, c.eax);  // 00460EC1 mov [edi+0x04], eax
    c.eax = 0u;  // 00460EC4 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00460EC6 mov [edi+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 00460EC9 mov [esp+0x18], eax
    W32(c.esi + 0x14u, c.eax);  // 00460ECD mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 00460ED0 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 00460ED3 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 00460ED6 push ebx
    c.ecx = c.esi;  // 00460ED7 mov ecx, esi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00460ED9 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0045FD30, 0x00460EE3);  // 00460EDE call 0x0045FD30
    c.ecx = R32(c.esp + 0x10u);  // 00460EE3 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00460EE7 pop edi
    c.eax = c.esi;  // 00460EE8 mov eax, esi
    c.esi = Pop(c);  // 00460EEA pop esi
    c.ebx = Pop(c);  // 00460EEB pop ebx
    W32(c.fs_base, c.ecx);  // 00460EEC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00460EF3 add esp, 0x10
    return Ret(c, 0x4);  // 00460EF6 ret 0x04
}

// HashMap_Dtor_PROLOGUE_6 (00460F10): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x0045f3a0) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_6(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00460F10 push 0xFFFFFFFF
    Push(c, 0x33E82Bu);  // 00460F12 push 0x33E82B
    c.eax = R32(c.fs_base);  // 00460F17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00460F1D push eax
    W32(c.fs_base, c.esp);  // 00460F1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00460F25 push ecx
    Push(c, c.esi);  // 00460F26 push esi
    c.esi = c.ecx;  // 00460F27 mov esi, ecx
    Push(c, c.edi);  // 00460F29 push edi
    W32(c.esp + 0x8u, c.esi);  // 00460F2A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 00460F2E mov eax, [esi+0x14]
    c.edi = 0u;  // 00460F31 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 00460F35 mov [esp+0x14], edi
    if (ua != ub) {  // 00460F39 jz 0x00460F44
        Push(c, c.eax);  // 00460F3B push eax
        CallAt(c, 0x002F5E10, 0x00460F41);  // 00460F3C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00460F41 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 00460F44 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 00460F47 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 00460F4A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 00460F4D add esi, 0x04
    c.ecx = c.esi;  // 00460F50 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00460F52 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0045F3A0, 0x00460F5F);  // 00460F5A call 0x0045F3A0
    c.eax = R32(c.esi + 0x4u);  // 00460F5F mov eax, [esi+0x04]
    Push(c, c.eax);  // 00460F62 push eax
    CallAt(c, 0x002F5E10, 0x00460F68);  // 00460F63 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 00460F68 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00460F6C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 00460F6F mov [esi+0x04], edi
    c.edi = Pop(c);  // 00460F72 pop edi
    c.esi = Pop(c);  // 00460F73 pop esi
    W32(c.fs_base, c.ecx);  // 00460F74 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00460F7B add esp, 0x10
    return Ret(c);  // 00460F7E ret
}

// HashMap_Index_PROLOGUE_14 (00460F80): (ecx map; key*; ret 4) the address of the value for *key (HashMap_Find_PROLOGUE), inserted first with the default word at 0x922EC0 (HashMap_Insert_PROLOGUE_2) when missing
void HashMap_Index_PROLOGUE_14(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00460F80 sub esp, 0x10
    Push(c, c.esi);  // 00460F83 push esi
    Push(c, c.edi);  // 00460F84 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 00460F85 mov edi, [esp+0x1C]
    Push(c, c.edi);  // 00460F89 push edi
    c.eax = c.esp + 0x20u;  // 00460F8A lea eax, [esp+0x20]
    Push(c, c.eax);  // 00460F8E push eax
    c.esi = c.ecx;  // 00460F8F mov esi, ecx
    CallAt(c, 0x0045E6D0, 0x00460F96);  // 00460F91 call 0x0045E6D0
    c.eax = R32(c.esp + 0x1Cu);  // 00460F96 mov eax, [esp+0x1C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00460F9D jnz 0x00460FC2
        c.ecx = R32(c.edi);  // 00460F9F mov ecx, [edi]
        c.edx = R32(0x922EC0u);  // 00460FA1 mov edx, [0x00922EC0]
        W32(c.esp + 0x8u, c.ecx);  // 00460FA7 mov [esp+0x08], ecx
        c.eax = c.esp + 0x8u;  // 00460FAB lea eax, [esp+0x08]
        Push(c, c.eax);  // 00460FAF push eax
        c.ecx = c.esp + 0x14u;  // 00460FB0 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00460FB4 push ecx
        c.ecx = c.esi;  // 00460FB5 mov ecx, esi
        W32(c.esp + 0x14u, c.edx);  // 00460FB7 mov [esp+0x14], edx
        CallAt(c, 0x004608A0, 0x00460FC0);  // 00460FBB call 0x004608A0
        c.eax = R32(c.eax);  // 00460FC0 mov eax, [eax]
    }
    c.edi = Pop(c);  // 00460FC2 pop edi
    c.eax = c.eax + 0xCu;  // 00460FC3 add eax, 0x0C
    c.esi = Pop(c);  // 00460FC6 pop esi
    c.esp = c.esp + 0x10u;  // 00460FC7 add esp, 0x10
    return Ret(c, 0x4);  // 00460FCA ret 0x04
}

// BroLvl_prologue_FloatMap_Index (00460FD0): (ecx map; key*; ret 4) the address of the value for *key (HashMap_Find_PROLOGUE), inserted first with the default float at 0x922EAC (HashMap_Insert_PROLOGUE_2) when missing
void BroLvl_prologue_FloatMap_Index(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00460FD0 sub esp, 0x10
    Push(c, c.esi);  // 00460FD3 push esi
    Push(c, c.edi);  // 00460FD4 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 00460FD5 mov edi, [esp+0x1C]
    Push(c, c.edi);  // 00460FD9 push edi
    c.eax = c.esp + 0x20u;  // 00460FDA lea eax, [esp+0x20]
    Push(c, c.eax);  // 00460FDE push eax
    c.esi = c.ecx;  // 00460FDF mov esi, ecx
    CallAt(c, 0x0045E6D0, 0x00460FE6);  // 00460FE1 call 0x0045E6D0
    c.eax = R32(c.esp + 0x1Cu);  // 00460FE6 mov eax, [esp+0x1C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00460FED jnz 0x0046101E
        c.ecx = R32(c.edi);  // 00460FEF mov ecx, [edi]
        LoadSS(c, 0, R32(0x922EACu));  // 00460FF1 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x8u, c.ecx);  // 00460FF9 mov [esp+0x08], ecx
        c.eax = c.esp + 0x8u;  // 00460FFD lea eax, [esp+0x08]
        Push(c, c.eax);  // 00461001 push eax
        c.ecx = c.esp + 0x14u;  // 00461002 lea ecx, [esp+0x14]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00461006 movss [esp+0x20], xmm0
        c.edx = R32(c.esp + 0x20u);  // 0046100C mov edx, [esp+0x20]
        Push(c, c.ecx);  // 00461010 push ecx
        c.ecx = c.esi;  // 00461011 mov ecx, esi
        W32(c.esp + 0x14u, c.edx);  // 00461013 mov [esp+0x14], edx
        CallAt(c, 0x004608A0, 0x0046101C);  // 00461017 call 0x004608A0
        c.eax = R32(c.eax);  // 0046101C mov eax, [eax]
    }
    c.edi = Pop(c);  // 0046101E pop edi
    c.eax = c.eax + 0xCu;  // 0046101F add eax, 0x0C
    c.esi = Pop(c);  // 00461022 pop esi
    c.esp = c.esp + 0x10u;  // 00461023 add esp, 0x10
    return Ret(c, 0x4);  // 00461026 ret 0x04
}

// HashMap_Index_PROLOGUE_13 (00461030): (ecx map; key*; ret 4) the address of the value for *key (HashMap_Find_PROLOGUE), inserted first with 0 (HashMap_Insert_PROLOGUE_2) when missing
void HashMap_Index_PROLOGUE_13(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00461030 sub esp, 0x10
    Push(c, c.esi);  // 00461033 push esi
    Push(c, c.edi);  // 00461034 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 00461035 mov edi, [esp+0x1C]
    Push(c, c.edi);  // 00461039 push edi
    c.eax = c.esp + 0x20u;  // 0046103A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0046103E push eax
    c.esi = c.ecx;  // 0046103F mov esi, ecx
    CallAt(c, 0x0045E6D0, 0x00461046);  // 00461041 call 0x0045E6D0
    c.eax = R32(c.esp + 0x1Cu);  // 00461046 mov eax, [esp+0x1C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0046104D jnz 0x00461070
        c.ecx = R32(c.edi);  // 0046104F mov ecx, [edi]
        c.edx = c.esp + 0x8u;  // 00461051 lea edx, [esp+0x08]
        Push(c, c.edx);  // 00461055 push edx
        c.eax = c.esp + 0x14u;  // 00461056 lea eax, [esp+0x14]
        W32(c.esp + 0xCu, c.ecx);  // 0046105A mov [esp+0x0C], ecx
        Push(c, c.eax);  // 0046105E push eax
        c.ecx = c.esi;  // 0046105F mov ecx, esi
        W32(c.esp + 0x14u, 0x0u);  // 00461061 mov dword ptr [esp+0x14], 0x00
        CallAt(c, 0x004608A0, 0x0046106E);  // 00461069 call 0x004608A0
        c.eax = R32(c.eax);  // 0046106E mov eax, [eax]
    }
    c.edi = Pop(c);  // 00461070 pop edi
    c.eax = c.eax + 0xCu;  // 00461071 add eax, 0x0C
    c.esi = Pop(c);  // 00461074 pop esi
    c.esp = c.esp + 0x10u;  // 00461075 add esp, 0x10
    return Ret(c, 0x4);  // 00461078 ret 0x04
}

// BroLvl_prologue_IntNeg1Map_Index (00461080): (ecx map; key*; ret 4) the address of the value for *key (HashMap_Find_PROLOGUE), inserted first with -1 (HashMap_Insert_PROLOGUE_2) when missing
void BroLvl_prologue_IntNeg1Map_Index(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00461080 sub esp, 0x10
    Push(c, c.esi);  // 00461083 push esi
    Push(c, c.edi);  // 00461084 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 00461085 mov edi, [esp+0x1C]
    Push(c, c.edi);  // 00461089 push edi
    c.eax = c.esp + 0x20u;  // 0046108A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0046108E push eax
    c.esi = c.ecx;  // 0046108F mov esi, ecx
    CallAt(c, 0x0045E6D0, 0x00461096);  // 00461091 call 0x0045E6D0
    c.eax = R32(c.esp + 0x1Cu);  // 00461096 mov eax, [esp+0x1C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0046109D jnz 0x004610C0
        c.ecx = R32(c.edi);  // 0046109F mov ecx, [edi]
        c.edx = c.esp + 0x8u;  // 004610A1 lea edx, [esp+0x08]
        Push(c, c.edx);  // 004610A5 push edx
        c.eax = c.esp + 0x14u;  // 004610A6 lea eax, [esp+0x14]
        W32(c.esp + 0xCu, c.ecx);  // 004610AA mov [esp+0x0C], ecx
        Push(c, c.eax);  // 004610AE push eax
        c.ecx = c.esi;  // 004610AF mov ecx, esi
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004610B1 mov dword ptr [esp+0x14], 0xFFFFFFFF
        CallAt(c, 0x004608A0, 0x004610BE);  // 004610B9 call 0x004608A0
        c.eax = R32(c.eax);  // 004610BE mov eax, [eax]
    }
    c.edi = Pop(c);  // 004610C0 pop edi
    c.eax = c.eax + 0xCu;  // 004610C1 add eax, 0x0C
    c.esi = Pop(c);  // 004610C4 pop esi
    c.esp = c.esp + 0x10u;  // 004610C5 add esp, 0x10
    return Ret(c, 0x4);  // 004610C8 ret 0x04
}

// BroLvl_prologue_BoolMap_Index (004611E0): (ecx map; key*; ret 4) the address of the value for *key (HashMap_Find_PROLOGUE), inserted first with the default byte at 0x922ED0 (HashMap_Insert_PROLOGUE_2) when missing
void BroLvl_prologue_BoolMap_Index(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 004611E0 sub esp, 0x10
    Push(c, c.esi);  // 004611E3 push esi
    Push(c, c.edi);  // 004611E4 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 004611E5 mov edi, [esp+0x1C]
    Push(c, c.edi);  // 004611E9 push edi
    c.eax = c.esp + 0x20u;  // 004611EA lea eax, [esp+0x20]
    Push(c, c.eax);  // 004611EE push eax
    c.esi = c.ecx;  // 004611EF mov esi, ecx
    CallAt(c, 0x0045E6D0, 0x004611F6);  // 004611F1 call 0x0045E6D0
    c.eax = R32(c.esp + 0x1Cu);  // 004611F6 mov eax, [esp+0x1C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004611FD jnz 0x00461222
        c.ecx = R32(c.edi);  // 004611FF mov ecx, [edi]
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00461201 mov dl, byte ptr [0x00922ED0]
        W32(c.esp + 0x8u, c.ecx);  // 00461207 mov [esp+0x08], ecx
        c.eax = c.esp + 0x8u;  // 0046120B lea eax, [esp+0x08]
        Push(c, c.eax);  // 0046120F push eax
        c.ecx = c.esp + 0x14u;  // 00461210 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00461214 push ecx
        c.ecx = c.esi;  // 00461215 mov ecx, esi
        W8(c.esp + 0x14u, uint8_t((c.edx & 0xFF)));  // 00461217 mov byte ptr [esp+0x14], dl
        CallAt(c, 0x004608A0, 0x00461220);  // 0046121B call 0x004608A0
        c.eax = R32(c.eax);  // 00461220 mov eax, [eax]
    }
    c.edi = Pop(c);  // 00461222 pop edi
    c.eax = c.eax + 0xCu;  // 00461223 add eax, 0x0C
    c.esi = Pop(c);  // 00461226 pop esi
    c.esp = c.esp + 0x10u;  // 00461227 add esp, 0x10
    return Ret(c, 0x4);  // 0046122A ret 0x04
}

// HashMap_Dtor_PROLOGUE_7 (00461AE0): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x004613c0) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_7(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00461AE0 push 0xFFFFFFFF
    Push(c, 0x33E9EBu);  // 00461AE2 push 0x33E9EB
    c.eax = R32(c.fs_base);  // 00461AE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00461AED push eax
    W32(c.fs_base, c.esp);  // 00461AEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00461AF5 push ecx
    Push(c, c.esi);  // 00461AF6 push esi
    c.esi = c.ecx;  // 00461AF7 mov esi, ecx
    Push(c, c.edi);  // 00461AF9 push edi
    W32(c.esp + 0x8u, c.esi);  // 00461AFA mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 00461AFE mov eax, [esi+0x14]
    c.edi = 0u;  // 00461B01 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 00461B05 mov [esp+0x14], edi
    if (ua != ub) {  // 00461B09 jz 0x00461B14
        Push(c, c.eax);  // 00461B0B push eax
        CallAt(c, 0x002F5E10, 0x00461B11);  // 00461B0C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00461B11 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 00461B14 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 00461B17 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 00461B1A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 00461B1D add esi, 0x04
    c.ecx = c.esi;  // 00461B20 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00461B22 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x004613C0, 0x00461B2F);  // 00461B2A call 0x004613C0
    c.eax = R32(c.esi + 0x4u);  // 00461B2F mov eax, [esi+0x04]
    Push(c, c.eax);  // 00461B32 push eax
    CallAt(c, 0x002F5E10, 0x00461B38);  // 00461B33 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 00461B38 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00461B3C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 00461B3F mov [esi+0x04], edi
    c.edi = Pop(c);  // 00461B42 pop edi
    c.esi = Pop(c);  // 00461B43 pop esi
    W32(c.fs_base, c.ecx);  // 00461B44 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00461B4B add esp, 0x10
    return Ret(c);  // 00461B4E ret
}

// HashMap_Dtor_PROLOGUE_8 (00461B50): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x00461400) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00461B50 push 0xFFFFFFFF
    Push(c, 0x33EA0Bu);  // 00461B52 push 0x33EA0B
    c.eax = R32(c.fs_base);  // 00461B57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00461B5D push eax
    W32(c.fs_base, c.esp);  // 00461B5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00461B65 push ecx
    Push(c, c.esi);  // 00461B66 push esi
    c.esi = c.ecx;  // 00461B67 mov esi, ecx
    Push(c, c.edi);  // 00461B69 push edi
    W32(c.esp + 0x8u, c.esi);  // 00461B6A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 00461B6E mov eax, [esi+0x14]
    c.edi = 0u;  // 00461B71 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 00461B75 mov [esp+0x14], edi
    if (ua != ub) {  // 00461B79 jz 0x00461B84
        Push(c, c.eax);  // 00461B7B push eax
        CallAt(c, 0x002F5E10, 0x00461B81);  // 00461B7C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00461B81 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 00461B84 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 00461B87 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 00461B8A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 00461B8D add esi, 0x04
    c.ecx = c.esi;  // 00461B90 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00461B92 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x00461400, 0x00461B9F);  // 00461B9A call 0x00461400
    c.eax = R32(c.esi + 0x4u);  // 00461B9F mov eax, [esi+0x04]
    Push(c, c.eax);  // 00461BA2 push eax
    CallAt(c, 0x002F5E10, 0x00461BA8);  // 00461BA3 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 00461BA8 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00461BAC add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 00461BAF mov [esi+0x04], edi
    c.edi = Pop(c);  // 00461BB2 pop edi
    c.esi = Pop(c);  // 00461BB3 pop esi
    W32(c.fs_base, c.ecx);  // 00461BB4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00461BBB add esp, 0x10
    return Ret(c);  // 00461BBE ret
}

// HashMap_Dtor_PROLOGUE_9 (00461BC0): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x004613c0) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_9(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00461BC0 push 0xFFFFFFFF
    Push(c, 0x33EA2Bu);  // 00461BC2 push 0x33EA2B
    c.eax = R32(c.fs_base);  // 00461BC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00461BCD push eax
    W32(c.fs_base, c.esp);  // 00461BCE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00461BD5 push ecx
    Push(c, c.esi);  // 00461BD6 push esi
    c.esi = c.ecx;  // 00461BD7 mov esi, ecx
    Push(c, c.edi);  // 00461BD9 push edi
    W32(c.esp + 0x8u, c.esi);  // 00461BDA mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 00461BDE mov eax, [esi+0x14]
    c.edi = 0u;  // 00461BE1 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 00461BE5 mov [esp+0x14], edi
    if (ua != ub) {  // 00461BE9 jz 0x00461BF4
        Push(c, c.eax);  // 00461BEB push eax
        CallAt(c, 0x002F5E10, 0x00461BF1);  // 00461BEC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00461BF1 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 00461BF4 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 00461BF7 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 00461BFA mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 00461BFD add esi, 0x04
    c.ecx = c.esi;  // 00461C00 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00461C02 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x004613C0, 0x00461C0F);  // 00461C0A call 0x004613C0
    c.eax = R32(c.esi + 0x4u);  // 00461C0F mov eax, [esi+0x04]
    Push(c, c.eax);  // 00461C12 push eax
    CallAt(c, 0x002F5E10, 0x00461C18);  // 00461C13 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 00461C18 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00461C1C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 00461C1F mov [esi+0x04], edi
    c.edi = Pop(c);  // 00461C22 pop edi
    c.esi = Pop(c);  // 00461C23 pop esi
    W32(c.fs_base, c.ecx);  // 00461C24 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00461C2B add esp, 0x10
    return Ret(c);  // 00461C2E ret
}

// HashMap_Ctor_PROLOGUE_15 (00461C30): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead34), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_15(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00461C30 push 0xFFFFFFFF
    Push(c, 0x33E9EBu);  // 00461C32 push 0x33E9EB
    c.eax = R32(c.fs_base);  // 00461C37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00461C3D push eax
    W32(c.fs_base, c.esp);  // 00461C3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00461C45 push ecx
    c.eax = R32(c.esp + 0x14u);  // 00461C46 mov eax, [esp+0x14]
    Push(c, c.esi);  // 00461C4A push esi
    c.esi = c.ecx;  // 00461C4B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00461C4D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 00461C4F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 00461C50 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 00461C52 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00461C55 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 00461C57 mov [esp+0x08], esi
    CallAt(c, 0x0045CA80, 0x00461C60);  // 00461C5B call 0x0045CA80
    W32(c.edi + 0x4u, c.eax);  // 00461C60 mov [edi+0x04], eax
    c.eax = 0u;  // 00461C63 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00461C65 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 00461C68 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 00461C6B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 00461C6F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00461C73 push eax
    Push(c, 0x9u);  // 00461C74 push 0x09
    c.ecx = c.esi + 0x10u;  // 00461C76 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 00461C79 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x00461C82);  // 00461C7D call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 00461C82 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 00461C86 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 00461C8B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 00461C8E mov [esi+0x24], eax
    c.edi = Pop(c);  // 00461C91 pop edi
    c.eax = c.esi;  // 00461C92 mov eax, esi
    c.esi = Pop(c);  // 00461C94 pop esi
    W32(c.fs_base, c.ecx);  // 00461C95 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00461C9C add esp, 0x10
    return Ret(c, 0x8);  // 00461C9F ret 0x08
}

// HashMap_Ctor_PROLOGUE_16 (00461CB0): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead34), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_16(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00461CB0 push 0xFFFFFFFF
    Push(c, 0x33EA0Bu);  // 00461CB2 push 0x33EA0B
    c.eax = R32(c.fs_base);  // 00461CB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00461CBD push eax
    W32(c.fs_base, c.esp);  // 00461CBE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00461CC5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 00461CC6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 00461CCA push esi
    c.esi = c.ecx;  // 00461CCB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00461CCD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 00461CCF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 00461CD0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 00461CD2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00461CD5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 00461CD7 mov [esp+0x08], esi
    CallAt(c, 0x0045CA80, 0x00461CE0);  // 00461CDB call 0x0045CA80
    W32(c.edi + 0x4u, c.eax);  // 00461CE0 mov [edi+0x04], eax
    c.eax = 0u;  // 00461CE3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00461CE5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 00461CE8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 00461CEB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 00461CEF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00461CF3 push eax
    Push(c, 0x9u);  // 00461CF4 push 0x09
    c.ecx = c.esi + 0x10u;  // 00461CF6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 00461CF9 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x00461D02);  // 00461CFD call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 00461D02 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 00461D06 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 00461D0B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 00461D0E mov [esi+0x24], eax
    c.edi = Pop(c);  // 00461D11 pop edi
    c.eax = c.esi;  // 00461D12 mov eax, esi
    c.esi = Pop(c);  // 00461D14 pop esi
    W32(c.fs_base, c.ecx);  // 00461D15 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00461D1C add esp, 0x10
    return Ret(c, 0x8);  // 00461D1F ret 0x08
}

// HashMap_Ctor_PROLOGUE_17 (00461D30): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead34), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_17(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00461D30 push 0xFFFFFFFF
    Push(c, 0x33EA2Bu);  // 00461D32 push 0x33EA2B
    c.eax = R32(c.fs_base);  // 00461D37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00461D3D push eax
    W32(c.fs_base, c.esp);  // 00461D3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00461D45 push ecx
    c.eax = R32(c.esp + 0x14u);  // 00461D46 mov eax, [esp+0x14]
    Push(c, c.esi);  // 00461D4A push esi
    c.esi = c.ecx;  // 00461D4B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00461D4D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 00461D4F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 00461D50 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 00461D52 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00461D55 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 00461D57 mov [esp+0x08], esi
    CallAt(c, 0x0045CA80, 0x00461D60);  // 00461D5B call 0x0045CA80
    W32(c.edi + 0x4u, c.eax);  // 00461D60 mov [edi+0x04], eax
    c.eax = 0u;  // 00461D63 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00461D65 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 00461D68 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 00461D6B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 00461D6F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00461D73 push eax
    Push(c, 0x9u);  // 00461D74 push 0x09
    c.ecx = c.esi + 0x10u;  // 00461D76 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 00461D79 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x00461D82);  // 00461D7D call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 00461D82 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 00461D86 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 00461D8B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 00461D8E mov [esi+0x24], eax
    c.edi = Pop(c);  // 00461D91 pop edi
    c.eax = c.esi;  // 00461D92 mov eax, esi
    c.esi = Pop(c);  // 00461D94 pop esi
    W32(c.fs_base, c.ecx);  // 00461D95 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00461D9C add esp, 0x10
    return Ret(c, 0x8);  // 00461D9F ret 0x08
}

// HashMap_Dtor_PROLOGUE_10 (00461DB0): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x00461450) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00461DB0 push 0xFFFFFFFF
    Push(c, 0x33EA4Bu);  // 00461DB2 push 0x33EA4B
    c.eax = R32(c.fs_base);  // 00461DB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00461DBD push eax
    W32(c.fs_base, c.esp);  // 00461DBE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00461DC5 push ecx
    Push(c, c.esi);  // 00461DC6 push esi
    c.esi = c.ecx;  // 00461DC7 mov esi, ecx
    Push(c, c.edi);  // 00461DC9 push edi
    W32(c.esp + 0x8u, c.esi);  // 00461DCA mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 00461DCE mov eax, [esi+0x14]
    c.edi = 0u;  // 00461DD1 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 00461DD5 mov [esp+0x14], edi
    if (ua != ub) {  // 00461DD9 jz 0x00461DE4
        Push(c, c.eax);  // 00461DDB push eax
        CallAt(c, 0x002F5E10, 0x00461DE1);  // 00461DDC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00461DE1 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 00461DE4 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 00461DE7 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 00461DEA mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 00461DED add esi, 0x04
    c.ecx = c.esi;  // 00461DF0 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00461DF2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x00461450, 0x00461DFF);  // 00461DFA call 0x00461450
    c.eax = R32(c.esi + 0x4u);  // 00461DFF mov eax, [esi+0x04]
    Push(c, c.eax);  // 00461E02 push eax
    CallAt(c, 0x002F5E10, 0x00461E08);  // 00461E03 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 00461E08 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00461E0C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 00461E0F mov [esi+0x04], edi
    c.edi = Pop(c);  // 00461E12 pop edi
    c.esi = Pop(c);  // 00461E13 pop esi
    W32(c.fs_base, c.ecx);  // 00461E14 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00461E1B add esp, 0x10
    return Ret(c);  // 00461E1E ret
}

// HashMap_Dtor_PROLOGUE_11 (00461E20): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (std_list_Clear_PROLOGUE) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_11(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00461E20 push 0xFFFFFFFF
    Push(c, 0x33EA6Bu);  // 00461E22 push 0x33EA6B
    c.eax = R32(c.fs_base);  // 00461E27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00461E2D push eax
    W32(c.fs_base, c.esp);  // 00461E2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00461E35 push ecx
    Push(c, c.esi);  // 00461E36 push esi
    c.esi = c.ecx;  // 00461E37 mov esi, ecx
    Push(c, c.edi);  // 00461E39 push edi
    W32(c.esp + 0x8u, c.esi);  // 00461E3A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 00461E3E mov eax, [esi+0x14]
    c.edi = 0u;  // 00461E41 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 00461E45 mov [esp+0x14], edi
    if (ua != ub) {  // 00461E49 jz 0x00461E54
        Push(c, c.eax);  // 00461E4B push eax
        CallAt(c, 0x002F5E10, 0x00461E51);  // 00461E4C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00461E51 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 00461E54 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 00461E57 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 00461E5A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 00461E5D add esi, 0x04
    c.ecx = c.esi;  // 00461E60 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00461E62 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x00461490, 0x00461E6F);  // 00461E6A call 0x00461490
    c.eax = R32(c.esi + 0x4u);  // 00461E6F mov eax, [esi+0x04]
    Push(c, c.eax);  // 00461E72 push eax
    CallAt(c, 0x002F5E10, 0x00461E78);  // 00461E73 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 00461E78 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00461E7C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 00461E7F mov [esi+0x04], edi
    c.edi = Pop(c);  // 00461E82 pop edi
    c.esi = Pop(c);  // 00461E83 pop esi
    W32(c.fs_base, c.ecx);  // 00461E84 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00461E8B add esp, 0x10
    return Ret(c);  // 00461E8E ret
}

// HashMap_Dtor_PROLOGUE_12 (00461E90): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (std_list_Clear_PROLOGUE) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_12(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00461E90 push 0xFFFFFFFF
    Push(c, 0x33EA8Bu);  // 00461E92 push 0x33EA8B
    c.eax = R32(c.fs_base);  // 00461E97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00461E9D push eax
    W32(c.fs_base, c.esp);  // 00461E9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00461EA5 push ecx
    Push(c, c.esi);  // 00461EA6 push esi
    c.esi = c.ecx;  // 00461EA7 mov esi, ecx
    Push(c, c.edi);  // 00461EA9 push edi
    W32(c.esp + 0x8u, c.esi);  // 00461EAA mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 00461EAE mov eax, [esi+0x14]
    c.edi = 0u;  // 00461EB1 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 00461EB5 mov [esp+0x14], edi
    if (ua != ub) {  // 00461EB9 jz 0x00461EC4
        Push(c, c.eax);  // 00461EBB push eax
        CallAt(c, 0x002F5E10, 0x00461EC1);  // 00461EBC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00461EC1 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 00461EC4 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 00461EC7 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 00461ECA mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 00461ECD add esi, 0x04
    c.ecx = c.esi;  // 00461ED0 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00461ED2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x00461490, 0x00461EDF);  // 00461EDA call 0x00461490
    c.eax = R32(c.esi + 0x4u);  // 00461EDF mov eax, [esi+0x04]
    Push(c, c.eax);  // 00461EE2 push eax
    CallAt(c, 0x002F5E10, 0x00461EE8);  // 00461EE3 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 00461EE8 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00461EEC add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 00461EEF mov [esi+0x04], edi
    c.edi = Pop(c);  // 00461EF2 pop edi
    c.esi = Pop(c);  // 00461EF3 pop esi
    W32(c.fs_base, c.ecx);  // 00461EF4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00461EFB add esp, 0x10
    return Ret(c);  // 00461EFE ret
}

// HashMap_Dtor_PROLOGUE_13 (00461F00): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (std_list_Clear_PROLOGUE) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_13(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00461F00 push 0xFFFFFFFF
    Push(c, 0x33EAABu);  // 00461F02 push 0x33EAAB
    c.eax = R32(c.fs_base);  // 00461F07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00461F0D push eax
    W32(c.fs_base, c.esp);  // 00461F0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00461F15 push ecx
    Push(c, c.esi);  // 00461F16 push esi
    c.esi = c.ecx;  // 00461F17 mov esi, ecx
    Push(c, c.edi);  // 00461F19 push edi
    W32(c.esp + 0x8u, c.esi);  // 00461F1A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 00461F1E mov eax, [esi+0x14]
    c.edi = 0u;  // 00461F21 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 00461F25 mov [esp+0x14], edi
    if (ua != ub) {  // 00461F29 jz 0x00461F34
        Push(c, c.eax);  // 00461F2B push eax
        CallAt(c, 0x002F5E10, 0x00461F31);  // 00461F2C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00461F31 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 00461F34 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 00461F37 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 00461F3A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 00461F3D add esi, 0x04
    c.ecx = c.esi;  // 00461F40 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00461F42 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x00461490, 0x00461F4F);  // 00461F4A call 0x00461490
    c.eax = R32(c.esi + 0x4u);  // 00461F4F mov eax, [esi+0x04]
    Push(c, c.eax);  // 00461F52 push eax
    CallAt(c, 0x002F5E10, 0x00461F58);  // 00461F53 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 00461F58 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00461F5C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 00461F5F mov [esi+0x04], edi
    c.edi = Pop(c);  // 00461F62 pop edi
    c.esi = Pop(c);  // 00461F63 pop esi
    W32(c.fs_base, c.ecx);  // 00461F64 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00461F6B add esp, 0x10
    return Ret(c);  // 00461F6E ret
}

// HashMap_Dtor_PROLOGUE_14 (00461F70): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (std_list_Clear_PROLOGUE) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_14(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00461F70 push 0xFFFFFFFF
    Push(c, 0x33EACBu);  // 00461F72 push 0x33EACB
    c.eax = R32(c.fs_base);  // 00461F77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00461F7D push eax
    W32(c.fs_base, c.esp);  // 00461F7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00461F85 push ecx
    Push(c, c.esi);  // 00461F86 push esi
    c.esi = c.ecx;  // 00461F87 mov esi, ecx
    Push(c, c.edi);  // 00461F89 push edi
    W32(c.esp + 0x8u, c.esi);  // 00461F8A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 00461F8E mov eax, [esi+0x14]
    c.edi = 0u;  // 00461F91 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 00461F95 mov [esp+0x14], edi
    if (ua != ub) {  // 00461F99 jz 0x00461FA4
        Push(c, c.eax);  // 00461F9B push eax
        CallAt(c, 0x002F5E10, 0x00461FA1);  // 00461F9C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00461FA1 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 00461FA4 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 00461FA7 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 00461FAA mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 00461FAD add esi, 0x04
    c.ecx = c.esi;  // 00461FB0 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00461FB2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x00461490, 0x00461FBF);  // 00461FBA call 0x00461490
    c.eax = R32(c.esi + 0x4u);  // 00461FBF mov eax, [esi+0x04]
    Push(c, c.eax);  // 00461FC2 push eax
    CallAt(c, 0x002F5E10, 0x00461FC8);  // 00461FC3 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 00461FC8 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00461FCC add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 00461FCF mov [esi+0x04], edi
    c.edi = Pop(c);  // 00461FD2 pop edi
    c.esi = Pop(c);  // 00461FD3 pop esi
    W32(c.fs_base, c.ecx);  // 00461FD4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00461FDB add esp, 0x10
    return Ret(c);  // 00461FDE ret
}

// HashMap_Ctor_PROLOGUE_18 (00461FE0): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead34), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_18(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00461FE0 push 0xFFFFFFFF
    Push(c, 0x33EA4Bu);  // 00461FE2 push 0x33EA4B
    c.eax = R32(c.fs_base);  // 00461FE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00461FED push eax
    W32(c.fs_base, c.esp);  // 00461FEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00461FF5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 00461FF6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 00461FFA push esi
    c.esi = c.ecx;  // 00461FFB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00461FFD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 00461FFF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 00462000 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 00462002 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00462005 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 00462007 mov [esp+0x08], esi
    CallAt(c, 0x0045CA80, 0x00462010);  // 0046200B call 0x0045CA80
    W32(c.edi + 0x4u, c.eax);  // 00462010 mov [edi+0x04], eax
    c.eax = 0u;  // 00462013 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00462015 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 00462018 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0046201B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0046201F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00462023 push eax
    Push(c, 0x9u);  // 00462024 push 0x09
    c.ecx = c.esi + 0x10u;  // 00462026 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 00462029 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x00462032);  // 0046202D call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 00462032 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 00462036 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0046203B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0046203E mov [esi+0x24], eax
    c.edi = Pop(c);  // 00462041 pop edi
    c.eax = c.esi;  // 00462042 mov eax, esi
    c.esi = Pop(c);  // 00462044 pop esi
    W32(c.fs_base, c.ecx);  // 00462045 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0046204C add esp, 0x10
    return Ret(c, 0x8);  // 0046204F ret 0x08
}

// HashMap_Ctor_PROLOGUE_19 (00462060): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead34), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_19(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00462060 push 0xFFFFFFFF
    Push(c, 0x33EA6Bu);  // 00462062 push 0x33EA6B
    c.eax = R32(c.fs_base);  // 00462067 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046206D push eax
    W32(c.fs_base, c.esp);  // 0046206E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00462075 push ecx
    c.eax = R32(c.esp + 0x14u);  // 00462076 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0046207A push esi
    c.esi = c.ecx;  // 0046207B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0046207D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0046207F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 00462080 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 00462082 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00462085 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 00462087 mov [esp+0x08], esi
    CallAt(c, 0x0045CA80, 0x00462090);  // 0046208B call 0x0045CA80
    W32(c.edi + 0x4u, c.eax);  // 00462090 mov [edi+0x04], eax
    c.eax = 0u;  // 00462093 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00462095 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 00462098 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0046209B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0046209F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004620A3 push eax
    Push(c, 0x9u);  // 004620A4 push 0x09
    c.ecx = c.esi + 0x10u;  // 004620A6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 004620A9 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x004620B2);  // 004620AD call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 004620B2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 004620B6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 004620BB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 004620BE mov [esi+0x24], eax
    c.edi = Pop(c);  // 004620C1 pop edi
    c.eax = c.esi;  // 004620C2 mov eax, esi
    c.esi = Pop(c);  // 004620C4 pop esi
    W32(c.fs_base, c.ecx);  // 004620C5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004620CC add esp, 0x10
    return Ret(c, 0x8);  // 004620CF ret 0x08
}

// HashMap_Ctor_PROLOGUE_20 (004620E0): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead34), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_20(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004620E0 push 0xFFFFFFFF
    Push(c, 0x33EA8Bu);  // 004620E2 push 0x33EA8B
    c.eax = R32(c.fs_base);  // 004620E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004620ED push eax
    W32(c.fs_base, c.esp);  // 004620EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004620F5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 004620F6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 004620FA push esi
    c.esi = c.ecx;  // 004620FB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004620FD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 004620FF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 00462100 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 00462102 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00462105 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 00462107 mov [esp+0x08], esi
    CallAt(c, 0x0045CA80, 0x00462110);  // 0046210B call 0x0045CA80
    W32(c.edi + 0x4u, c.eax);  // 00462110 mov [edi+0x04], eax
    c.eax = 0u;  // 00462113 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00462115 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 00462118 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0046211B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0046211F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00462123 push eax
    Push(c, 0x9u);  // 00462124 push 0x09
    c.ecx = c.esi + 0x10u;  // 00462126 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 00462129 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x00462132);  // 0046212D call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 00462132 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 00462136 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0046213B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0046213E mov [esi+0x24], eax
    c.edi = Pop(c);  // 00462141 pop edi
    c.eax = c.esi;  // 00462142 mov eax, esi
    c.esi = Pop(c);  // 00462144 pop esi
    W32(c.fs_base, c.ecx);  // 00462145 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0046214C add esp, 0x10
    return Ret(c, 0x8);  // 0046214F ret 0x08
}

// HashMap_Ctor_PROLOGUE_21 (00462160): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead34), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_21(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00462160 push 0xFFFFFFFF
    Push(c, 0x33EAABu);  // 00462162 push 0x33EAAB
    c.eax = R32(c.fs_base);  // 00462167 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046216D push eax
    W32(c.fs_base, c.esp);  // 0046216E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00462175 push ecx
    c.eax = R32(c.esp + 0x14u);  // 00462176 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0046217A push esi
    c.esi = c.ecx;  // 0046217B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0046217D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0046217F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 00462180 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 00462182 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00462185 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 00462187 mov [esp+0x08], esi
    CallAt(c, 0x0045CA80, 0x00462190);  // 0046218B call 0x0045CA80
    W32(c.edi + 0x4u, c.eax);  // 00462190 mov [edi+0x04], eax
    c.eax = 0u;  // 00462193 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00462195 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 00462198 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0046219B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0046219F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004621A3 push eax
    Push(c, 0x9u);  // 004621A4 push 0x09
    c.ecx = c.esi + 0x10u;  // 004621A6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 004621A9 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x004621B2);  // 004621AD call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 004621B2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 004621B6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 004621BB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 004621BE mov [esi+0x24], eax
    c.edi = Pop(c);  // 004621C1 pop edi
    c.eax = c.esi;  // 004621C2 mov eax, esi
    c.esi = Pop(c);  // 004621C4 pop esi
    W32(c.fs_base, c.ecx);  // 004621C5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004621CC add esp, 0x10
    return Ret(c, 0x8);  // 004621CF ret 0x08
}

// HashMap_Ctor_PROLOGUE_22 (004621E0): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead34), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_22(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004621E0 push 0xFFFFFFFF
    Push(c, 0x33EACBu);  // 004621E2 push 0x33EACB
    c.eax = R32(c.fs_base);  // 004621E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004621ED push eax
    W32(c.fs_base, c.esp);  // 004621EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004621F5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 004621F6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 004621FA push esi
    c.esi = c.ecx;  // 004621FB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004621FD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 004621FF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 00462200 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 00462202 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00462205 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 00462207 mov [esp+0x08], esi
    CallAt(c, 0x0045CA80, 0x00462210);  // 0046220B call 0x0045CA80
    W32(c.edi + 0x4u, c.eax);  // 00462210 mov [edi+0x04], eax
    c.eax = 0u;  // 00462213 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00462215 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 00462218 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0046221B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0046221F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00462223 push eax
    Push(c, 0x9u);  // 00462224 push 0x09
    c.ecx = c.esi + 0x10u;  // 00462226 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 00462229 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x00462232);  // 0046222D call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 00462232 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 00462236 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0046223B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0046223E mov [esi+0x24], eax
    c.edi = Pop(c);  // 00462241 pop edi
    c.eax = c.esi;  // 00462242 mov eax, esi
    c.esi = Pop(c);  // 00462244 pop esi
    W32(c.fs_base, c.ecx);  // 00462245 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0046224C add esp, 0x10
    return Ret(c, 0x8);  // 0046224F ret 0x08
}

// HashMap_Dtor_PROLOGUE_15 (00462320): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (std_list_Clear_PROLOGUE) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_15(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00462320 push 0xFFFFFFFF
    Push(c, 0x33EAEBu);  // 00462322 push 0x33EAEB
    c.eax = R32(c.fs_base);  // 00462327 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046232D push eax
    W32(c.fs_base, c.esp);  // 0046232E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00462335 push ecx
    Push(c, c.esi);  // 00462336 push esi
    c.esi = c.ecx;  // 00462337 mov esi, ecx
    Push(c, c.edi);  // 00462339 push edi
    W32(c.esp + 0x8u, c.esi);  // 0046233A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 0046233E mov eax, [esi+0x14]
    c.edi = 0u;  // 00462341 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 00462345 mov [esp+0x14], edi
    if (ua != ub) {  // 00462349 jz 0x00462354
        Push(c, c.eax);  // 0046234B push eax
        CallAt(c, 0x002F5E10, 0x00462351);  // 0046234C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00462351 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 00462354 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 00462357 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 0046235A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 0046235D add esi, 0x04
    c.ecx = c.esi;  // 00462360 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00462362 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x00461490, 0x0046236F);  // 0046236A call 0x00461490
    c.eax = R32(c.esi + 0x4u);  // 0046236F mov eax, [esi+0x04]
    Push(c, c.eax);  // 00462372 push eax
    CallAt(c, 0x002F5E10, 0x00462378);  // 00462373 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 00462378 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0046237C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 0046237F mov [esi+0x04], edi
    c.edi = Pop(c);  // 00462382 pop edi
    c.esi = Pop(c);  // 00462383 pop esi
    W32(c.fs_base, c.ecx);  // 00462384 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0046238B add esp, 0x10
    return Ret(c);  // 0046238E ret
}

// HashMap_Ctor_PROLOGUE_23 (00462390): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead34), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_23(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00462390 push 0xFFFFFFFF
    Push(c, 0x33EAEBu);  // 00462392 push 0x33EAEB
    c.eax = R32(c.fs_base);  // 00462397 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046239D push eax
    W32(c.fs_base, c.esp);  // 0046239E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004623A5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 004623A6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 004623AA push esi
    c.esi = c.ecx;  // 004623AB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004623AD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 004623AF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 004623B0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 004623B2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 004623B5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 004623B7 mov [esp+0x08], esi
    CallAt(c, 0x0045CA80, 0x004623C0);  // 004623BB call 0x0045CA80
    W32(c.edi + 0x4u, c.eax);  // 004623C0 mov [edi+0x04], eax
    c.eax = 0u;  // 004623C3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 004623C5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 004623C8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 004623CB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 004623CF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004623D3 push eax
    Push(c, 0x9u);  // 004623D4 push 0x09
    c.ecx = c.esi + 0x10u;  // 004623D6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 004623D9 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x004623E2);  // 004623DD call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 004623E2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 004623E6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 004623EB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 004623EE mov [esi+0x24], eax
    c.edi = Pop(c);  // 004623F1 pop edi
    c.eax = c.esi;  // 004623F2 mov eax, esi
    c.esi = Pop(c);  // 004623F4 pop esi
    W32(c.fs_base, c.ecx);  // 004623F5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004623FC add esp, 0x10
    return Ret(c, 0x8);  // 004623FF ret 0x08
}

// HashMap_Dtor_PROLOGUE_16 (00462490): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x00461aa0) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_16(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00462490 push 0xFFFFFFFF
    Push(c, 0x33EB0Bu);  // 00462492 push 0x33EB0B
    c.eax = R32(c.fs_base);  // 00462497 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046249D push eax
    W32(c.fs_base, c.esp);  // 0046249E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004624A5 push ecx
    Push(c, c.esi);  // 004624A6 push esi
    c.esi = c.ecx;  // 004624A7 mov esi, ecx
    Push(c, c.edi);  // 004624A9 push edi
    W32(c.esp + 0x8u, c.esi);  // 004624AA mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 004624AE mov eax, [esi+0x14]
    c.edi = 0u;  // 004624B1 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 004624B5 mov [esp+0x14], edi
    if (ua != ub) {  // 004624B9 jz 0x004624C4
        Push(c, c.eax);  // 004624BB push eax
        CallAt(c, 0x002F5E10, 0x004624C1);  // 004624BC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004624C1 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 004624C4 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 004624C7 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 004624CA mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 004624CD add esi, 0x04
    c.ecx = c.esi;  // 004624D0 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004624D2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x00461AA0, 0x004624DF);  // 004624DA call 0x00461AA0
    c.eax = R32(c.esi + 0x4u);  // 004624DF mov eax, [esi+0x04]
    Push(c, c.eax);  // 004624E2 push eax
    CallAt(c, 0x002F5E10, 0x004624E8);  // 004624E3 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 004624E8 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 004624EC add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 004624EF mov [esi+0x04], edi
    c.edi = Pop(c);  // 004624F2 pop edi
    c.esi = Pop(c);  // 004624F3 pop esi
    W32(c.fs_base, c.ecx);  // 004624F4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004624FB add esp, 0x10
    return Ret(c);  // 004624FE ret
}

// HashMap_Dtor_PROLOGUE_17 (00462500): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (std_list_Clear_PROLOGUE) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_17(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00462500 push 0xFFFFFFFF
    Push(c, 0x33EB2Bu);  // 00462502 push 0x33EB2B
    c.eax = R32(c.fs_base);  // 00462507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046250D push eax
    W32(c.fs_base, c.esp);  // 0046250E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00462515 push ecx
    Push(c, c.esi);  // 00462516 push esi
    c.esi = c.ecx;  // 00462517 mov esi, ecx
    Push(c, c.edi);  // 00462519 push edi
    W32(c.esp + 0x8u, c.esi);  // 0046251A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 0046251E mov eax, [esi+0x14]
    c.edi = 0u;  // 00462521 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 00462525 mov [esp+0x14], edi
    if (ua != ub) {  // 00462529 jz 0x00462534
        Push(c, c.eax);  // 0046252B push eax
        CallAt(c, 0x002F5E10, 0x00462531);  // 0046252C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00462531 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 00462534 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 00462537 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 0046253A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 0046253D add esi, 0x04
    c.ecx = c.esi;  // 00462540 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00462542 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x00461490, 0x0046254F);  // 0046254A call 0x00461490
    c.eax = R32(c.esi + 0x4u);  // 0046254F mov eax, [esi+0x04]
    Push(c, c.eax);  // 00462552 push eax
    CallAt(c, 0x002F5E10, 0x00462558);  // 00462553 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 00462558 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0046255C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 0046255F mov [esi+0x04], edi
    c.edi = Pop(c);  // 00462562 pop edi
    c.esi = Pop(c);  // 00462563 pop esi
    W32(c.fs_base, c.ecx);  // 00462564 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0046256B add esp, 0x10
    return Ret(c);  // 0046256E ret
}

// HashMap_Ctor_PROLOGUE_24 (00463100): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead34), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_24(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00463100 push 0xFFFFFFFF
    Push(c, 0x33EB0Bu);  // 00463102 push 0x33EB0B
    c.eax = R32(c.fs_base);  // 00463107 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046310D push eax
    W32(c.fs_base, c.esp);  // 0046310E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00463115 push ecx
    c.eax = R32(c.esp + 0x14u);  // 00463116 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0046311A push esi
    c.esi = c.ecx;  // 0046311B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0046311D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0046311F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 00463120 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 00463122 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00463125 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 00463127 mov [esp+0x08], esi
    CallAt(c, 0x0045CA80, 0x00463130);  // 0046312B call 0x0045CA80
    W32(c.edi + 0x4u, c.eax);  // 00463130 mov [edi+0x04], eax
    c.eax = 0u;  // 00463133 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00463135 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 00463138 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0046313B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0046313F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00463143 push eax
    Push(c, 0x9u);  // 00463144 push 0x09
    c.ecx = c.esi + 0x10u;  // 00463146 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 00463149 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x00463152);  // 0046314D call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 00463152 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 00463156 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0046315B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0046315E mov [esi+0x24], eax
    c.edi = Pop(c);  // 00463161 pop edi
    c.eax = c.esi;  // 00463162 mov eax, esi
    c.esi = Pop(c);  // 00463164 pop esi
    W32(c.fs_base, c.ecx);  // 00463165 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0046316C add esp, 0x10
    return Ret(c, 0x8);  // 0046316F ret 0x08
}

// HashMap_Ctor_PROLOGUE_25 (00463180): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead34), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_25(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00463180 push 0xFFFFFFFF
    Push(c, 0x33EB2Bu);  // 00463182 push 0x33EB2B
    c.eax = R32(c.fs_base);  // 00463187 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046318D push eax
    W32(c.fs_base, c.esp);  // 0046318E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00463195 push ecx
    c.eax = R32(c.esp + 0x14u);  // 00463196 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0046319A push esi
    c.esi = c.ecx;  // 0046319B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0046319D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0046319F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 004631A0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 004631A2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 004631A5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 004631A7 mov [esp+0x08], esi
    CallAt(c, 0x0045CA80, 0x004631B0);  // 004631AB call 0x0045CA80
    W32(c.edi + 0x4u, c.eax);  // 004631B0 mov [edi+0x04], eax
    c.eax = 0u;  // 004631B3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 004631B5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 004631B8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 004631BB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 004631BF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004631C3 push eax
    Push(c, 0x9u);  // 004631C4 push 0x09
    c.ecx = c.esi + 0x10u;  // 004631C6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 004631C9 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x004631D2);  // 004631CD call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 004631D2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 004631D6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 004631DB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 004631DE mov [esi+0x24], eax
    c.edi = Pop(c);  // 004631E1 pop edi
    c.eax = c.esi;  // 004631E2 mov eax, esi
    c.esi = Pop(c);  // 004631E4 pop esi
    W32(c.fs_base, c.ecx);  // 004631E5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004631EC add esp, 0x10
    return Ret(c, 0x8);  // 004631EF ret 0x08
}

// HashMap_Dtor_PROLOGUE_18 (00463200): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x00463c30) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_18(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00463200 push 0xFFFFFFFF
    Push(c, 0x33EB4Bu);  // 00463202 push 0x33EB4B
    c.eax = R32(c.fs_base);  // 00463207 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046320D push eax
    W32(c.fs_base, c.esp);  // 0046320E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00463215 push ecx
    Push(c, c.esi);  // 00463216 push esi
    c.esi = c.ecx;  // 00463217 mov esi, ecx
    Push(c, c.edi);  // 00463219 push edi
    W32(c.esp + 0x8u, c.esi);  // 0046321A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 0046321E mov eax, [esi+0x14]
    c.edi = 0u;  // 00463221 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 00463225 mov [esp+0x14], edi
    if (ua != ub) {  // 00463229 jz 0x00463234
        Push(c, c.eax);  // 0046322B push eax
        CallAt(c, 0x002F5E10, 0x00463231);  // 0046322C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00463231 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 00463234 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 00463237 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 0046323A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 0046323D add esi, 0x04
    c.ecx = c.esi;  // 00463240 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00463242 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x00463C30, 0x0046324F);  // 0046324A call 0x00463C30
    c.eax = R32(c.esi + 0x4u);  // 0046324F mov eax, [esi+0x04]
    Push(c, c.eax);  // 00463252 push eax
    CallAt(c, 0x002F5E10, 0x00463258);  // 00463253 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 00463258 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0046325C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 0046325F mov [esi+0x04], edi
    c.edi = Pop(c);  // 00463262 pop edi
    c.esi = Pop(c);  // 00463263 pop esi
    W32(c.fs_base, c.ecx);  // 00463264 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0046326B add esp, 0x10
    return Ret(c);  // 0046326E ret
}

// HashMap_Ctor_PROLOGUE_26 (00463960): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead34), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_26(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00463960 push 0xFFFFFFFF
    Push(c, 0x33EB4Bu);  // 00463962 push 0x33EB4B
    c.eax = R32(c.fs_base);  // 00463967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046396D push eax
    W32(c.fs_base, c.esp);  // 0046396E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00463975 push ecx
    c.eax = R32(c.esp + 0x14u);  // 00463976 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0046397A push esi
    c.esi = c.ecx;  // 0046397B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0046397D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0046397F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 00463980 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 00463982 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00463985 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 00463987 mov [esp+0x08], esi
    CallAt(c, 0x0045CA80, 0x00463990);  // 0046398B call 0x0045CA80
    W32(c.edi + 0x4u, c.eax);  // 00463990 mov [edi+0x04], eax
    c.eax = 0u;  // 00463993 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00463995 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 00463998 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0046399B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0046399F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004639A3 push eax
    Push(c, 0x9u);  // 004639A4 push 0x09
    c.ecx = c.esi + 0x10u;  // 004639A6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 004639A9 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x004639B2);  // 004639AD call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 004639B2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 004639B6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 004639BB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 004639BE mov [esi+0x24], eax
    c.edi = Pop(c);  // 004639C1 pop edi
    c.eax = c.esi;  // 004639C2 mov eax, esi
    c.esi = Pop(c);  // 004639C4 pop esi
    W32(c.fs_base, c.ecx);  // 004639C5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004639CC add esp, 0x10
    return Ret(c, 0x8);  // 004639CF ret 0x08
}

// HashMap_Dtor_PROLOGUE_19 (00463C70): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x00462260) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_19(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00463C70 push 0xFFFFFFFF
    Push(c, 0x33EB6Bu);  // 00463C72 push 0x33EB6B
    c.eax = R32(c.fs_base);  // 00463C77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00463C7D push eax
    W32(c.fs_base, c.esp);  // 00463C7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00463C85 push ecx
    Push(c, c.esi);  // 00463C86 push esi
    c.esi = c.ecx;  // 00463C87 mov esi, ecx
    Push(c, c.edi);  // 00463C89 push edi
    W32(c.esp + 0x8u, c.esi);  // 00463C8A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 00463C8E mov eax, [esi+0x14]
    c.edi = 0u;  // 00463C91 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 00463C95 mov [esp+0x14], edi
    if (ua != ub) {  // 00463C99 jz 0x00463CA4
        Push(c, c.eax);  // 00463C9B push eax
        CallAt(c, 0x002F5E10, 0x00463CA1);  // 00463C9C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00463CA1 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 00463CA4 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 00463CA7 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 00463CAA mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 00463CAD add esi, 0x04
    c.ecx = c.esi;  // 00463CB0 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00463CB2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x00462260, 0x00463CBF);  // 00463CBA call 0x00462260
    c.eax = R32(c.esi + 0x4u);  // 00463CBF mov eax, [esi+0x04]
    Push(c, c.eax);  // 00463CC2 push eax
    CallAt(c, 0x002F5E10, 0x00463CC8);  // 00463CC3 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 00463CC8 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00463CCC add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 00463CCF mov [esi+0x04], edi
    c.edi = Pop(c);  // 00463CD2 pop edi
    c.esi = Pop(c);  // 00463CD3 pop esi
    W32(c.fs_base, c.ecx);  // 00463CD4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00463CDB add esp, 0x10
    return Ret(c);  // 00463CDE ret
}

// HashMap_Dtor_PROLOGUE_20 (00464A20): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x004622e0) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00464A20 push 0xFFFFFFFF
    Push(c, 0x33ECABu);  // 00464A22 push 0x33ECAB
    c.eax = R32(c.fs_base);  // 00464A27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00464A2D push eax
    W32(c.fs_base, c.esp);  // 00464A2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00464A35 push ecx
    Push(c, c.esi);  // 00464A36 push esi
    c.esi = c.ecx;  // 00464A37 mov esi, ecx
    Push(c, c.edi);  // 00464A39 push edi
    W32(c.esp + 0x8u, c.esi);  // 00464A3A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 00464A3E mov eax, [esi+0x14]
    c.edi = 0u;  // 00464A41 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 00464A45 mov [esp+0x14], edi
    if (ua != ub) {  // 00464A49 jz 0x00464A54
        Push(c, c.eax);  // 00464A4B push eax
        CallAt(c, 0x002F5E10, 0x00464A51);  // 00464A4C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00464A51 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 00464A54 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 00464A57 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 00464A5A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 00464A5D add esi, 0x04
    c.ecx = c.esi;  // 00464A60 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00464A62 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x004622E0, 0x00464A6F);  // 00464A6A call 0x004622E0
    c.eax = R32(c.esi + 0x4u);  // 00464A6F mov eax, [esi+0x04]
    Push(c, c.eax);  // 00464A72 push eax
    CallAt(c, 0x002F5E10, 0x00464A78);  // 00464A73 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 00464A78 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00464A7C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 00464A7F mov [esi+0x04], edi
    c.edi = Pop(c);  // 00464A82 pop edi
    c.esi = Pop(c);  // 00464A83 pop esi
    W32(c.fs_base, c.ecx);  // 00464A84 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00464A8B add esp, 0x10
    return Ret(c);  // 00464A8E ret
}

// HashMap_SetString_PROLOGUE (00464A90): level variable accessor: (map?, key, s; ret 0xC) when key is not -1, the string slot for key (0x463D00, then 0x461120) assigned from the script string argument s (0x11D600); s released afterwards (an SEH frame)
void HashMap_SetString_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00464A90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00464A96 push 0xFFFFFFFF
    Push(c, 0x33ECC8u);  // 00464A98 push 0x33ECC8
    Push(c, c.eax);  // 00464A9D push eax
    W32(c.fs_base, c.esp);  // 00464A9E mov fs:[0x00000000], esp
    ua = R32(c.esp + 0x10u); ub = 0xFFFFFFFFu;
    W32(c.esp + 0x8u, 0x0u);  // 00464AAA mov dword ptr [esp+0x08], 0x00
    if (ua != ub) {  // 00464AB2 jz 0x00464AD6
        c.eax = c.esp + 0x18u;  // 00464AB4 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00464AB8 push eax
        c.edx = c.esp + 0x18u;  // 00464AB9 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00464ABD push edx
        c.eax = c.esp + 0x18u;  // 00464ABE lea eax, [esp+0x18]
        Push(c, c.eax);  // 00464AC2 push eax
        CallAt(c, 0x00463D00, 0x00464AC8);  // 00464AC3 call 0x00463D00
        c.ecx = c.eax;  // 00464AC8 mov ecx, eax
        CallAt(c, 0x00461120, 0x00464ACF);  // 00464ACA call 0x00461120
        c.ecx = c.eax;  // 00464ACF mov ecx, eax
        CallAt(c, 0x0011D600, 0x00464AD6);  // 00464AD1 call 0x0011D600
    }
    c.ecx = c.esp + 0x18u;  // 00464AD6 lea ecx, [esp+0x18]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 00464ADA mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00464AE7);  // 00464AE2 call 0x0011D640
    c.ecx = R32(c.esp);  // 00464AE7 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 00464AEA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 00464AF1 add esp, 0x0C
    return Ret(c, 0xC);  // 00464AF4 ret 0x0C
}

// HashMap_Dtor_PROLOGUE_21 (00464B00): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x00463c30) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_21(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00464B00 push 0xFFFFFFFF
    Push(c, 0x33ECEBu);  // 00464B02 push 0x33ECEB
    c.eax = R32(c.fs_base);  // 00464B07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00464B0D push eax
    W32(c.fs_base, c.esp);  // 00464B0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00464B15 push ecx
    Push(c, c.esi);  // 00464B16 push esi
    c.esi = c.ecx;  // 00464B17 mov esi, ecx
    Push(c, c.edi);  // 00464B19 push edi
    W32(c.esp + 0x8u, c.esi);  // 00464B1A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 00464B1E mov eax, [esi+0x14]
    c.edi = 0u;  // 00464B21 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 00464B25 mov [esp+0x14], edi
    if (ua != ub) {  // 00464B29 jz 0x00464B34
        Push(c, c.eax);  // 00464B2B push eax
        CallAt(c, 0x002F5E10, 0x00464B31);  // 00464B2C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00464B31 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 00464B34 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 00464B37 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 00464B3A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 00464B3D add esi, 0x04
    c.ecx = c.esi;  // 00464B40 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00464B42 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x00463C30, 0x00464B4F);  // 00464B4A call 0x00463C30
    c.eax = R32(c.esi + 0x4u);  // 00464B4F mov eax, [esi+0x04]
    Push(c, c.eax);  // 00464B52 push eax
    CallAt(c, 0x002F5E10, 0x00464B58);  // 00464B53 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 00464B58 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00464B5C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 00464B5F mov [esi+0x04], edi
    c.edi = Pop(c);  // 00464B62 pop edi
    c.esi = Pop(c);  // 00464B63 pop esi
    W32(c.fs_base, c.ecx);  // 00464B64 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00464B6B add esp, 0x10
    return Ret(c);  // 00464B6E ret
}

// HashMap_Dtor_PROLOGUE_22 (00464B70): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x00462430) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_22(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00464B70 push 0xFFFFFFFF
    Push(c, 0x33ED0Bu);  // 00464B72 push 0x33ED0B
    c.eax = R32(c.fs_base);  // 00464B77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00464B7D push eax
    W32(c.fs_base, c.esp);  // 00464B7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00464B85 push ecx
    Push(c, c.esi);  // 00464B86 push esi
    c.esi = c.ecx;  // 00464B87 mov esi, ecx
    Push(c, c.edi);  // 00464B89 push edi
    W32(c.esp + 0x8u, c.esi);  // 00464B8A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 00464B8E mov eax, [esi+0x14]
    c.edi = 0u;  // 00464B91 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 00464B95 mov [esp+0x14], edi
    if (ua != ub) {  // 00464B99 jz 0x00464BA4
        Push(c, c.eax);  // 00464B9B push eax
        CallAt(c, 0x002F5E10, 0x00464BA1);  // 00464B9C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00464BA1 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 00464BA4 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 00464BA7 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 00464BAA mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 00464BAD add esi, 0x04
    c.ecx = c.esi;  // 00464BB0 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00464BB2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x00462430, 0x00464BBF);  // 00464BBA call 0x00462430
    c.eax = R32(c.esi + 0x4u);  // 00464BBF mov eax, [esi+0x04]
    Push(c, c.eax);  // 00464BC2 push eax
    CallAt(c, 0x002F5E10, 0x00464BC8);  // 00464BC3 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 00464BC8 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00464BCC add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 00464BCF mov [esi+0x04], edi
    c.edi = Pop(c);  // 00464BD2 pop edi
    c.esi = Pop(c);  // 00464BD3 pop esi
    W32(c.fs_base, c.ecx);  // 00464BD4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00464BDB add esp, 0x10
    return Ret(c);  // 00464BDE ret
}

// HashMap_Ctor_PROLOGUE_27 (00464C00): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead34), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_27(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00464C00 push 0xFFFFFFFF
    Push(c, 0x33ECEBu);  // 00464C02 push 0x33ECEB
    c.eax = R32(c.fs_base);  // 00464C07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00464C0D push eax
    W32(c.fs_base, c.esp);  // 00464C0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00464C15 push ecx
    c.eax = R32(c.esp + 0x14u);  // 00464C16 mov eax, [esp+0x14]
    Push(c, c.esi);  // 00464C1A push esi
    c.esi = c.ecx;  // 00464C1B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00464C1D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 00464C1F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 00464C20 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 00464C22 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00464C25 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 00464C27 mov [esp+0x08], esi
    CallAt(c, 0x0045CA80, 0x00464C30);  // 00464C2B call 0x0045CA80
    W32(c.edi + 0x4u, c.eax);  // 00464C30 mov [edi+0x04], eax
    c.eax = 0u;  // 00464C33 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00464C35 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 00464C38 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 00464C3B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 00464C3F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00464C43 push eax
    Push(c, 0x9u);  // 00464C44 push 0x09
    c.ecx = c.esi + 0x10u;  // 00464C46 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 00464C49 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x00464C52);  // 00464C4D call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 00464C52 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 00464C56 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 00464C5B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 00464C5E mov [esi+0x24], eax
    c.edi = Pop(c);  // 00464C61 pop edi
    c.eax = c.esi;  // 00464C62 mov eax, esi
    c.esi = Pop(c);  // 00464C64 pop esi
    W32(c.fs_base, c.ecx);  // 00464C65 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00464C6C add esp, 0x10
    return Ret(c, 0x8);  // 00464C6F ret 0x08
}

// HashMap_Ctor_PROLOGUE_28 (00464C80): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead34), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_28(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00464C80 push 0xFFFFFFFF
    Push(c, 0x33ED0Bu);  // 00464C82 push 0x33ED0B
    c.eax = R32(c.fs_base);  // 00464C87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00464C8D push eax
    W32(c.fs_base, c.esp);  // 00464C8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00464C95 push ecx
    c.eax = R32(c.esp + 0x14u);  // 00464C96 mov eax, [esp+0x14]
    Push(c, c.esi);  // 00464C9A push esi
    c.esi = c.ecx;  // 00464C9B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00464C9D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 00464C9F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 00464CA0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 00464CA2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00464CA5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 00464CA7 mov [esp+0x08], esi
    CallAt(c, 0x0045CA80, 0x00464CB0);  // 00464CAB call 0x0045CA80
    W32(c.edi + 0x4u, c.eax);  // 00464CB0 mov [edi+0x04], eax
    c.eax = 0u;  // 00464CB3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00464CB5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 00464CB8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 00464CBB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 00464CBF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00464CC3 push eax
    Push(c, 0x9u);  // 00464CC4 push 0x09
    c.ecx = c.esi + 0x10u;  // 00464CC6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 00464CC9 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x00464CD2);  // 00464CCD call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 00464CD2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 00464CD6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 00464CDB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 00464CDE mov [esi+0x24], eax
    c.edi = Pop(c);  // 00464CE1 pop edi
    c.eax = c.esi;  // 00464CE2 mov eax, esi
    c.esi = Pop(c);  // 00464CE4 pop esi
    W32(c.fs_base, c.ecx);  // 00464CE5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00464CEC add esp, 0x10
    return Ret(c, 0x8);  // 00464CEF ret 0x08
}

// BroLvl_prologue_VarsB_SetFloat (00464ED0): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x4645F0(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f
void BroLvl_prologue_VarsB_SetFloat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00464ED0 push ecx
    Push(c, 0x0u);  // 00464ED1 push 0x00
    CallAt(c, 0x004645F0, 0x00464ED8);  // 00464ED3 call 0x004645F0
    c.ecx = R32(c.esp + 0x10u);  // 00464ED8 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00464EDC movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 00464EE2 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 00464EE6 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00464EEA add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 00464EF0 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 00464EF5 mov [esp+0x0C], ecx
    if (ua != ub) {  // 00464EF9 jz 0x00464F18
        c.edx = c.esp + 0x10u;  // 00464EFB lea edx, [esp+0x10]
        Push(c, c.edx);  // 00464EFF push edx
        c.ecx = c.esp + 0x10u;  // 00464F00 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00464F04 push ecx
        c.ecx = c.eax;  // 00464F05 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x00464F0C);  // 00464F07 call 0x00463EA0
        c.ecx = c.eax;  // 00464F0C mov ecx, eax
        CallAt(c, 0x00460FD0, 0x00464F13);  // 00464F0E call 0x00460FD0
        c.edx = R32(c.esp);  // 00464F13 mov edx, [esp]
        W32(c.eax, c.edx);  // 00464F16 mov [eax], edx
    }
    c.ecx = Pop(c);  // 00464F18 pop ecx
    return Ret(c);  // 00464F19 ret
}

// BroLvl_prologue_VarsE_SetFloat (00465190): level variable accessor +0x44: (key, f) when key is not -1, the slot for key in the map of 0x4648B0(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f
void BroLvl_prologue_VarsE_SetFloat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00465190 push ecx
    Push(c, 0x0u);  // 00465191 push 0x00
    CallAt(c, 0x004648B0, 0x00465198);  // 00465193 call 0x004648B0
    c.ecx = R32(c.esp + 0x10u);  // 00465198 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0046519C movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 004651A2 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 004651A6 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004651AA add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 004651B0 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 004651B5 mov [esp+0x0C], ecx
    if (ua != ub) {  // 004651B9 jz 0x004651D8
        c.edx = c.esp + 0x10u;  // 004651BB lea edx, [esp+0x10]
        Push(c, c.edx);  // 004651BF push edx
        c.ecx = c.esp + 0x10u;  // 004651C0 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004651C4 push ecx
        c.ecx = c.eax;  // 004651C5 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x004651CC);  // 004651C7 call 0x00463EA0
        c.ecx = c.eax;  // 004651CC mov ecx, eax
        CallAt(c, 0x00460FD0, 0x004651D3);  // 004651CE call 0x00460FD0
        c.edx = R32(c.esp);  // 004651D3 mov edx, [esp]
        W32(c.eax, c.edx);  // 004651D6 mov [eax], edx
    }
    c.ecx = Pop(c);  // 004651D8 pop ecx
    return Ret(c);  // 004651D9 ret
}

// HashMap_Dtor_PROLOGUE_23 (004652A0): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x00463c30) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_23(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004652A0 push 0xFFFFFFFF
    Push(c, 0x33ED6Bu);  // 004652A2 push 0x33ED6B
    c.eax = R32(c.fs_base);  // 004652A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004652AD push eax
    W32(c.fs_base, c.esp);  // 004652AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004652B5 push ecx
    Push(c, c.esi);  // 004652B6 push esi
    c.esi = c.ecx;  // 004652B7 mov esi, ecx
    Push(c, c.edi);  // 004652B9 push edi
    W32(c.esp + 0x8u, c.esi);  // 004652BA mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 004652BE mov eax, [esi+0x14]
    c.edi = 0u;  // 004652C1 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 004652C5 mov [esp+0x14], edi
    if (ua != ub) {  // 004652C9 jz 0x004652D4
        Push(c, c.eax);  // 004652CB push eax
        CallAt(c, 0x002F5E10, 0x004652D1);  // 004652CC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004652D1 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 004652D4 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 004652D7 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 004652DA mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 004652DD add esi, 0x04
    c.ecx = c.esi;  // 004652E0 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004652E2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x00463C30, 0x004652EF);  // 004652EA call 0x00463C30
    c.eax = R32(c.esi + 0x4u);  // 004652EF mov eax, [esi+0x04]
    Push(c, c.eax);  // 004652F2 push eax
    CallAt(c, 0x002F5E10, 0x004652F8);  // 004652F3 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 004652F8 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 004652FC add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 004652FF mov [esi+0x04], edi
    c.edi = Pop(c);  // 00465302 pop edi
    c.esi = Pop(c);  // 00465303 pop esi
    W32(c.fs_base, c.ecx);  // 00465304 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0046530B add esp, 0x10
    return Ret(c);  // 0046530E ret
}

// HashMap_Ctor_PROLOGUE_29 (00465310): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead34), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_29(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00465310 push 0xFFFFFFFF
    Push(c, 0x33ED6Bu);  // 00465312 push 0x33ED6B
    c.eax = R32(c.fs_base);  // 00465317 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046531D push eax
    W32(c.fs_base, c.esp);  // 0046531E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00465325 push ecx
    c.eax = R32(c.esp + 0x14u);  // 00465326 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0046532A push esi
    c.esi = c.ecx;  // 0046532B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0046532D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0046532F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 00465330 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 00465332 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 00465335 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 00465337 mov [esp+0x08], esi
    CallAt(c, 0x0045CA80, 0x00465340);  // 0046533B call 0x0045CA80
    W32(c.edi + 0x4u, c.eax);  // 00465340 mov [edi+0x04], eax
    c.eax = 0u;  // 00465343 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 00465345 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 00465348 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0046534B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0046534F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00465353 push eax
    Push(c, 0x9u);  // 00465354 push 0x09
    c.ecx = c.esi + 0x10u;  // 00465356 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 00465359 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x00465362);  // 0046535D call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 00465362 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 00465366 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0046536B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0046536E mov [esi+0x24], eax
    c.edi = Pop(c);  // 00465371 pop edi
    c.eax = c.esi;  // 00465372 mov eax, esi
    c.esi = Pop(c);  // 00465374 pop esi
    W32(c.fs_base, c.ecx);  // 00465375 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0046537C add esp, 0x10
    return Ret(c, 0x8);  // 0046537F ret 0x08
}

// HashMap_Dtor_PROLOGUE_24 (00465720): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x00465680) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_24(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00465720 push 0xFFFFFFFF
    Push(c, 0x33EDABu);  // 00465722 push 0x33EDAB
    c.eax = R32(c.fs_base);  // 00465727 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046572D push eax
    W32(c.fs_base, c.esp);  // 0046572E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00465735 push ecx
    Push(c, c.esi);  // 00465736 push esi
    c.esi = c.ecx;  // 00465737 mov esi, ecx
    Push(c, c.edi);  // 00465739 push edi
    W32(c.esp + 0x8u, c.esi);  // 0046573A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 0046573E mov eax, [esi+0x14]
    c.edi = 0u;  // 00465741 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 00465745 mov [esp+0x14], edi
    if (ua != ub) {  // 00465749 jz 0x00465754
        Push(c, c.eax);  // 0046574B push eax
        CallAt(c, 0x002F5E10, 0x00465751);  // 0046574C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00465751 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 00465754 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 00465757 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 0046575A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 0046575D add esi, 0x04
    c.ecx = c.esi;  // 00465760 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00465762 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x00465680, 0x0046576F);  // 0046576A call 0x00465680
    c.eax = R32(c.esi + 0x4u);  // 0046576F mov eax, [esi+0x04]
    Push(c, c.eax);  // 00465772 push eax
    CallAt(c, 0x002F5E10, 0x00465778);  // 00465773 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 00465778 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0046577C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 0046577F mov [esi+0x04], edi
    c.edi = Pop(c);  // 00465782 pop edi
    c.esi = Pop(c);  // 00465783 pop esi
    W32(c.fs_base, c.ecx);  // 00465784 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0046578B add esp, 0x10
    return Ret(c);  // 0046578E ret
}

// HashMap_Ctor_PROLOGUE_30 (00465790): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead34), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_30(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00465790 push 0xFFFFFFFF
    Push(c, 0x33EDABu);  // 00465792 push 0x33EDAB
    c.eax = R32(c.fs_base);  // 00465797 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046579D push eax
    W32(c.fs_base, c.esp);  // 0046579E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004657A5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 004657A6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 004657AA push esi
    c.esi = c.ecx;  // 004657AB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004657AD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 004657AF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 004657B0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 004657B2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 004657B5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 004657B7 mov [esp+0x08], esi
    CallAt(c, 0x0045CA80, 0x004657C0);  // 004657BB call 0x0045CA80
    W32(c.edi + 0x4u, c.eax);  // 004657C0 mov [edi+0x04], eax
    c.eax = 0u;  // 004657C3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 004657C5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 004657C8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 004657CB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 004657CF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004657D3 push eax
    Push(c, 0x9u);  // 004657D4 push 0x09
    c.ecx = c.esi + 0x10u;  // 004657D6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 004657D9 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x004657E2);  // 004657DD call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 004657E2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 004657E6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 004657EB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 004657EE mov [esi+0x24], eax
    c.edi = Pop(c);  // 004657F1 pop edi
    c.eax = c.esi;  // 004657F2 mov eax, esi
    c.esi = Pop(c);  // 004657F4 pop esi
    W32(c.fs_base, c.ecx);  // 004657F5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004657FC add esp, 0x10
    return Ret(c, 0x8);  // 004657FF ret 0x08
}

// HashMap_Dtor_PROLOGUE_25 (00465830): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x004656c0) and the list head freed (an SEH frame)
void HashMap_Dtor_PROLOGUE_25(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00465830 push 0xFFFFFFFF
    Push(c, 0x33EDCBu);  // 00465832 push 0x33EDCB
    c.eax = R32(c.fs_base);  // 00465837 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046583D push eax
    W32(c.fs_base, c.esp);  // 0046583E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00465845 push ecx
    Push(c, c.esi);  // 00465846 push esi
    c.esi = c.ecx;  // 00465847 mov esi, ecx
    Push(c, c.edi);  // 00465849 push edi
    W32(c.esp + 0x8u, c.esi);  // 0046584A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 0046584E mov eax, [esi+0x14]
    c.edi = 0u;  // 00465851 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 00465855 mov [esp+0x14], edi
    if (ua != ub) {  // 00465859 jz 0x00465864
        Push(c, c.eax);  // 0046585B push eax
        CallAt(c, 0x002F5E10, 0x00465861);  // 0046585C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00465861 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 00465864 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 00465867 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 0046586A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 0046586D add esi, 0x04
    c.ecx = c.esi;  // 00465870 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00465872 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x004656C0, 0x0046587F);  // 0046587A call 0x004656C0
    c.eax = R32(c.esi + 0x4u);  // 0046587F mov eax, [esi+0x04]
    Push(c, c.eax);  // 00465882 push eax
    CallAt(c, 0x002F5E10, 0x00465888);  // 00465883 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 00465888 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0046588C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 0046588F mov [esi+0x04], edi
    c.edi = Pop(c);  // 00465892 pop edi
    c.esi = Pop(c);  // 00465893 pop esi
    W32(c.fs_base, c.ecx);  // 00465894 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0046589B add esp, 0x10
    return Ret(c);  // 0046589E ret
}

// HashMap_Ctor_PROLOGUE_31 (004658A0): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead34), size 0, 9 buckets each the list head (std_vector_ConstructN4_PROLOGUE), +0x20 and +0x24 set to 1 (an SEH frame); returns the map
void HashMap_Ctor_PROLOGUE_31(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004658A0 push 0xFFFFFFFF
    Push(c, 0x33EDCBu);  // 004658A2 push 0x33EDCB
    c.eax = R32(c.fs_base);  // 004658A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004658AD push eax
    W32(c.fs_base, c.esp);  // 004658AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004658B5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 004658B6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 004658BA push esi
    c.esi = c.ecx;  // 004658BB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004658BD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 004658BF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 004658C0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 004658C2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 004658C5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 004658C7 mov [esp+0x08], esi
    CallAt(c, 0x0045CA80, 0x004658D0);  // 004658CB call 0x0045CA80
    W32(c.edi + 0x4u, c.eax);  // 004658D0 mov [edi+0x04], eax
    c.eax = 0u;  // 004658D3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 004658D5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 004658D8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 004658DB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 004658DF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004658E3 push eax
    Push(c, 0x9u);  // 004658E4 push 0x09
    c.ecx = c.esi + 0x10u;  // 004658E6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 004658E9 mov [esp+0x24], edx
    CallAt(c, 0x0045F2C0, 0x004658F2);  // 004658ED call 0x0045F2C0
    c.ecx = R32(c.esp + 0xCu);  // 004658F2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 004658F6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 004658FB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 004658FE mov [esi+0x24], eax
    c.edi = Pop(c);  // 00465901 pop edi
    c.eax = c.esi;  // 00465902 mov eax, esi
    c.esi = Pop(c);  // 00465904 pop esi
    W32(c.fs_base, c.ecx);  // 00465905 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0046590C add esp, 0x10
    return Ret(c, 0x8);  // 0046590F ret 0x08
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00421620) { decomp::BroLvl_prologue_Call41A600WithStrings(ctx); }
DECOMP_FUNC(00422A60) { decomp::ScrField_drive_state_PROLOGUE(ctx); }
DECOMP_FUNC(00422AA0) { decomp::ScrField_871ACD84_PROLOGUE(ctx); }
DECOMP_FUNC(00422B20) { decomp::ScrField_166CB1DF_PROLOGUE(ctx); }
DECOMP_FUNC(00422C40) { decomp::ScrField_stuka_wing_PROLOGUE(ctx); }
DECOMP_FUNC(00422CF0) { decomp::ScrField_A58909FB_PROLOGUE(ctx); }
DECOMP_FUNC(00422D30) { decomp::ScrField_DBC2AA3C_PROLOGUE(ctx); }
DECOMP_FUNC(00422D80) { decomp::ScrField_408E5187_PROLOGUE(ctx); }
DECOMP_FUNC(00422DC0) { decomp::ScrField_D60D0AE_PROLOGUE(ctx); }
DECOMP_FUNC(00422E10) { decomp::ScrField_B6525DF_PROLOGUE(ctx); }
DECOMP_FUNC(00422EF0) { decomp::ScrField_AFF1238_PROLOGUE(ctx); }
DECOMP_FUNC(00422F40) { decomp::ScrField_F1FEA246_PROLOGUE(ctx); }
DECOMP_FUNC(00422F90) { decomp::ScrField_tank_firing_PROLOGUE(ctx); }
DECOMP_FUNC(00423030) { decomp::ScrField_726AFFB_PROLOGUE(ctx); }
DECOMP_FUNC(00423080) { decomp::ScrField_5D927CA7_PROLOGUE(ctx); }
DECOMP_FUNC(0042FCF0) { decomp::BroLvl_prologue_ReturnEmptyArray(ctx); }
DECOMP_FUNC(0043FB40) { decomp::BroLvl_prologue_Call437BB0WithStrings(ctx); }
DECOMP_FUNC(00448F30) { decomp::BroLvl_prologue_DistantFlakFxThen4217B0(ctx); }
DECOMP_FUNC(00458D40) { decomp::ScriptKeyTable_SetString(ctx); }
DECOMP_FUNC(00458DA0) { decomp::ScriptKeyTable_GetString(ctx); }
DECOMP_FUNC(00458F60) { decomp::BroLvl_prologue_Value28_CopyCtor(ctx); }
DECOMP_FUNC(004590D0) { decomp::AeThreadFunctor6_ent_str_str_f_f_b_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(004591E0) { decomp::AeThreadFunctor2_ent_str_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(00459440) { decomp::AeThreadFunctor3_ent_str_f_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(00459540) { decomp::AeThreadFunctor4_ent_vec_vec_vec_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(004597C0) { decomp::AeThreadFunctor3_ent_str_str_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(004598E0) { decomp::AeThreadFunctor5_ent_vec_f_str_f_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(004599C0) { decomp::AeThreadFunctor4_ent_str_f_f_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(00459A70) { decomp::AeThreadFunctor4_ent_vec_f_str_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(00459B70) { decomp::AeThreadFunctor3_ent_ent_str_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(00459DC0) { decomp::AeThreadFunctor3_ent_vec_str_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(00459E90) { decomp::AeThreadFunctor3_ent_b_str_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(0045A070) { decomp::AeThreadFunctor7_ent_hash_vec_vec_hash_f_f_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(0045A140) { decomp::AeThreadFunctor9_ent_hash_vec_i_i_f_f_f_f_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(0045BC20) { decomp::BroLvl_prologue_Value28_Clone(ctx); }
DECOMP_FUNC(0045BCD0) { decomp::BroLvl_prologue_Value28_Ctor(ctx); }
DECOMP_FUNC(0045BEA0) { decomp::AeThreadFunctor6_ent_str_str_i_str_str_PROLOGUE_Dtor(ctx); }
DECOMP_FUNC(0045BF10) { decomp::AeThreadFunctor_PROLOGUE_Dtor(ctx); }
DECOMP_FUNC(0045CBA0) { decomp::BroLvl_prologue_KeyTable_SetArrayCopy(ctx); }
DECOMP_FUNC(0045CC20) { decomp::BroLvl_prologue_KeyTable_GetArrayOrAdd(ctx); }
DECOMP_FUNC(0045CC80) { decomp::ScriptKeyTable_SetArray(ctx); }
DECOMP_FUNC(0045CD00) { decomp::ScriptKeyTable_GetArrayCopy(ctx); }
DECOMP_FUNC(0045CD50) { decomp::ScriptKeyTable_GetArray(ctx); }
DECOMP_FUNC(0045CFD0) { decomp::BroLvl_prologue_NewArrayCopy_45C270(ctx); }
DECOMP_FUNC(0045D030) { decomp::BroLvl_prologue_NewArrayCopy_45C410(ctx); }
DECOMP_FUNC(0045D1C0) { decomp::AeThreadFunctor4_ent_arrent_hash_hash_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(0045D240) { decomp::AeThreadFunctor4_ent_arrvec_hash_hash_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(0045D2C0) { decomp::AeThreadFunctor5_ent_arrvehiclenode_f_f_hash_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(0045D340) { decomp::AeThreadFunctor3_ent_arrent_i_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(0045D440) { decomp::BroLvl_prologue_List_Erase(ctx); }
DECOMP_FUNC(0045E150) { decomp::BroLvl_prologue_NewArrayCopy_45C6B0(ctx); }
DECOMP_FUNC(0045E1B0) { decomp::BroLvl_prologue_NewArrayCopy_45C740(ctx); }
DECOMP_FUNC(0045E210) { decomp::BroLvl_prologue_NewArrayCopy_45C860(ctx); }
DECOMP_FUNC(0045E270) { decomp::BroLvl_prologue_NewArrayCopy_45C8E0(ctx); }
DECOMP_FUNC(0045E2D0) { decomp::BroLvl_prologue_NewArrayCopy_45C7C0(ctx); }
DECOMP_FUNC(0045E380) { decomp::AeThreadFunctor7_ent_arrent_str_i_f_f_b_PROLOGUE_Dtor(ctx); }
DECOMP_FUNC(0045E3E0) { decomp::AeThreadFunctor_PROLOGUE_Dtor_6(ctx); }
DECOMP_FUNC(0045E580) { decomp::BroLvl_prologue_StringList_Erase(ctx); }
DECOMP_FUNC(0045E600) { decomp::BroLvl_prologue_NewArrayCopy_45D5F0(ctx); }
DECOMP_FUNC(0045E840) { decomp::BroLvl_prologue_HashMap_GetInt(ctx); }
DECOMP_FUNC(0045E8A0) { decomp::BroLvl_prologue_HashMap_GetFloat(ctx); }
DECOMP_FUNC(0045E910) { decomp::BroLvl_prologue_HashMap_GetWord0(ctx); }
DECOMP_FUNC(0045E970) { decomp::BroLvl_prologue_HashMap_GetWord0_2(ctx); }
DECOMP_FUNC(0045EAD0) { decomp::std_list_IncSize_PROLOGUE(ctx); }
DECOMP_FUNC(0045EBE0) { decomp::HashMap_Dtor_PROLOGUE(ctx); }
DECOMP_FUNC(0045EC50) { decomp::HashMap_Dtor_PROLOGUE_2(ctx); }
DECOMP_FUNC(0045EF10) { decomp::std_list_IncSize_PROLOGUE_2(ctx); }
DECOMP_FUNC(0045EFB0) { decomp::std_list_IncSize_PROLOGUE_3(ctx); }
DECOMP_FUNC(0045F050) { decomp::BroLvl_prologue_BlockList_Erase(ctx); }
DECOMP_FUNC(0045F0A0) { decomp::HashMap_Dtor_PROLOGUE_3(ctx); }
DECOMP_FUNC(0045F150) { decomp::std_vector_Buy4_PROLOGUE(ctx); }
DECOMP_FUNC(0045F1A0) { decomp::HashMap_Dtor_PROLOGUE_4(ctx); }
DECOMP_FUNC(0045F2C0) { decomp::std_vector_ConstructN4_PROLOGUE(ctx); }
DECOMP_FUNC(0045F8B0) { decomp::HashMap_Ctor_PROLOGUE(ctx); }
DECOMP_FUNC(0045F930) { decomp::HashMap_Ctor_PROLOGUE_2(ctx); }
DECOMP_FUNC(0045F9B0) { decomp::HashMap_Ctor_PROLOGUE_3(ctx); }
DECOMP_FUNC(0045FA30) { decomp::HashMap_Ctor_PROLOGUE_4(ctx); }
DECOMP_FUNC(0045FAB0) { decomp::HashMap_Ctor_PROLOGUE_5(ctx); }
DECOMP_FUNC(0045FB30) { decomp::HashMap_Ctor_PROLOGUE_6(ctx); }
DECOMP_FUNC(0045FBB0) { decomp::HashMap_Ctor_PROLOGUE_7(ctx); }
DECOMP_FUNC(0045FC30) { decomp::HashMap_Ctor_PROLOGUE_8(ctx); }
DECOMP_FUNC(0045FCB0) { decomp::HashMap_Ctor_PROLOGUE_9(ctx); }
DECOMP_FUNC(0045FE40) { decomp::HashMap_Dtor_PROLOGUE_5(ctx); }
DECOMP_FUNC(0045FEB0) { decomp::HashMap_Ctor_PROLOGUE_10(ctx); }
DECOMP_FUNC(0045FF30) { decomp::HashMap_CopyCtor_PROLOGUE(ctx); }
DECOMP_FUNC(0045FFA0) { decomp::HashMap_Ctor_PROLOGUE_11(ctx); }
DECOMP_FUNC(00460020) { decomp::HashMap_CopyCtor_PROLOGUE_2(ctx); }
DECOMP_FUNC(00460090) { decomp::HashMap_Ctor_PROLOGUE_12(ctx); }
DECOMP_FUNC(00460110) { decomp::HashMap_CopyCtor_PROLOGUE_3(ctx); }
DECOMP_FUNC(00460180) { decomp::HashMap_Ctor_PROLOGUE_13(ctx); }
DECOMP_FUNC(00460200) { decomp::HashMap_CopyCtor_PROLOGUE_4(ctx); }
DECOMP_FUNC(00460270) { decomp::HashMap_Ctor_PROLOGUE_14(ctx); }
DECOMP_FUNC(004602F0) { decomp::HashMap_CopyCtor_PROLOGUE_5(ctx); }
DECOMP_FUNC(00460D40) { decomp::HashMap_CopyCtor_PROLOGUE_6(ctx); }
DECOMP_FUNC(00460DB0) { decomp::HashMap_CopyCtor_PROLOGUE_7(ctx); }
DECOMP_FUNC(00460E20) { decomp::HashMap_CopyCtor_PROLOGUE_8(ctx); }
DECOMP_FUNC(00460E90) { decomp::HashMap_CopyCtor_PROLOGUE_9(ctx); }
DECOMP_FUNC(00460F10) { decomp::HashMap_Dtor_PROLOGUE_6(ctx); }
DECOMP_FUNC(00460F80) { decomp::HashMap_Index_PROLOGUE_14(ctx); }
DECOMP_FUNC(00460FD0) { decomp::BroLvl_prologue_FloatMap_Index(ctx); }
DECOMP_FUNC(00461030) { decomp::HashMap_Index_PROLOGUE_13(ctx); }
DECOMP_FUNC(00461080) { decomp::BroLvl_prologue_IntNeg1Map_Index(ctx); }
DECOMP_FUNC(004611E0) { decomp::BroLvl_prologue_BoolMap_Index(ctx); }
DECOMP_FUNC(00461AE0) { decomp::HashMap_Dtor_PROLOGUE_7(ctx); }
DECOMP_FUNC(00461B50) { decomp::HashMap_Dtor_PROLOGUE_8(ctx); }
DECOMP_FUNC(00461BC0) { decomp::HashMap_Dtor_PROLOGUE_9(ctx); }
DECOMP_FUNC(00461C30) { decomp::HashMap_Ctor_PROLOGUE_15(ctx); }
DECOMP_FUNC(00461CB0) { decomp::HashMap_Ctor_PROLOGUE_16(ctx); }
DECOMP_FUNC(00461D30) { decomp::HashMap_Ctor_PROLOGUE_17(ctx); }
DECOMP_FUNC(00461DB0) { decomp::HashMap_Dtor_PROLOGUE_10(ctx); }
DECOMP_FUNC(00461E20) { decomp::HashMap_Dtor_PROLOGUE_11(ctx); }
DECOMP_FUNC(00461E90) { decomp::HashMap_Dtor_PROLOGUE_12(ctx); }
DECOMP_FUNC(00461F00) { decomp::HashMap_Dtor_PROLOGUE_13(ctx); }
DECOMP_FUNC(00461F70) { decomp::HashMap_Dtor_PROLOGUE_14(ctx); }
DECOMP_FUNC(00461FE0) { decomp::HashMap_Ctor_PROLOGUE_18(ctx); }
DECOMP_FUNC(00462060) { decomp::HashMap_Ctor_PROLOGUE_19(ctx); }
DECOMP_FUNC(004620E0) { decomp::HashMap_Ctor_PROLOGUE_20(ctx); }
DECOMP_FUNC(00462160) { decomp::HashMap_Ctor_PROLOGUE_21(ctx); }
DECOMP_FUNC(004621E0) { decomp::HashMap_Ctor_PROLOGUE_22(ctx); }
DECOMP_FUNC(00462320) { decomp::HashMap_Dtor_PROLOGUE_15(ctx); }
DECOMP_FUNC(00462390) { decomp::HashMap_Ctor_PROLOGUE_23(ctx); }
DECOMP_FUNC(00462490) { decomp::HashMap_Dtor_PROLOGUE_16(ctx); }
DECOMP_FUNC(00462500) { decomp::HashMap_Dtor_PROLOGUE_17(ctx); }
DECOMP_FUNC(00463100) { decomp::HashMap_Ctor_PROLOGUE_24(ctx); }
DECOMP_FUNC(00463180) { decomp::HashMap_Ctor_PROLOGUE_25(ctx); }
DECOMP_FUNC(00463200) { decomp::HashMap_Dtor_PROLOGUE_18(ctx); }
DECOMP_FUNC(00463960) { decomp::HashMap_Ctor_PROLOGUE_26(ctx); }
DECOMP_FUNC(00463C70) { decomp::HashMap_Dtor_PROLOGUE_19(ctx); }
DECOMP_FUNC(00464A20) { decomp::HashMap_Dtor_PROLOGUE_20(ctx); }
DECOMP_FUNC(00464A90) { decomp::HashMap_SetString_PROLOGUE(ctx); }
DECOMP_FUNC(00464B00) { decomp::HashMap_Dtor_PROLOGUE_21(ctx); }
DECOMP_FUNC(00464B70) { decomp::HashMap_Dtor_PROLOGUE_22(ctx); }
DECOMP_FUNC(00464C00) { decomp::HashMap_Ctor_PROLOGUE_27(ctx); }
DECOMP_FUNC(00464C80) { decomp::HashMap_Ctor_PROLOGUE_28(ctx); }
DECOMP_FUNC(00464ED0) { decomp::BroLvl_prologue_VarsB_SetFloat(ctx); }
DECOMP_FUNC(00465190) { decomp::BroLvl_prologue_VarsE_SetFloat(ctx); }
DECOMP_FUNC(004652A0) { decomp::HashMap_Dtor_PROLOGUE_23(ctx); }
DECOMP_FUNC(00465310) { decomp::HashMap_Ctor_PROLOGUE_29(ctx); }
DECOMP_FUNC(00465720) { decomp::HashMap_Dtor_PROLOGUE_24(ctx); }
DECOMP_FUNC(00465790) { decomp::HashMap_Ctor_PROLOGUE_30(ctx); }
DECOMP_FUNC(00465830) { decomp::HashMap_Dtor_PROLOGUE_25(ctx); }
DECOMP_FUNC(004658A0) { decomp::HashMap_Ctor_PROLOGUE_31(ctx); }
