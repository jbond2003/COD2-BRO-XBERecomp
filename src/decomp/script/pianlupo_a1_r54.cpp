// script / PIANLUPO mission section, agent 1 round 54: the pianlupo level script's functions whose code is the same, instruction
// for instruction, as a PROLOGUE or ORAN function decompiled in rounds 38-48 (only the addresses differ: the section's own
// callees, globals, keys and vtables), drafted by tools/decomp/draft.py and reviewed against the game's listing (each
// line keeps the instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_pianlupo_Nop_603E10 (00603E10): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_pianlupo_Nop_603E10(X86Context& c) {
    return Ret(c);  // 00603E10 ret
}

// BroLvl_pianlupo_Nop_607530 (00607530): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_pianlupo_Nop_607530(X86Context& c) {
    return Ret(c);  // 00607530 ret
}

// BroLvl_pianlupo_EntDelete (00607700): (ent) a tail jump to the script interface's 0x922540 (the entity deleted) (the same code as BroLvl_oran_EntDelete, 0x0046BA90, of ORAN)
void BroLvl_pianlupo_EntDelete(X86Context& c) {
    return Jump(c, R32(0x922540u));  // 00607700 jmp [0x00922540]
}

// BroLvl_pianlupo_Nop_608560 (00608560): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_pianlupo_Nop_608560(X86Context& c) {
    return Ret(c);  // 00608560 ret
}

// BroLvl_pianlupo_StaticByKey (00608F10): (ecx key, eax out*, edx value) for the keys 0x3D02BA6A, 0x39402D4E, 0x8EE36DB4 and 0xCE6510D4 (the words at 0x8C9E3C, 0x8C9E24, 0x8C9E30, 0x8C9E18): with out, *out and the result set to the word; without, the word set to value and value returned; other keys 0 (the same code as BroLvl_oran_StaticByKey, 0x00468580, of ORAN)
void BroLvl_pianlupo_StaticByKey(X86Context& c) {
    if (c.ecx <= 0xB30011DBu) {  // 00608F16 jnbe 0x00608F7B
        if (c.ecx != 0xB30011DBu) {  // 00608F18 jz 0x00608F60
            if (c.ecx != 0x4BCAA2BFu) {  // 00608F20 jz 0x00608F45
                if (c.ecx != 0x4D9C5D07u) goto loc_00608F83;  // 00608F28 jnz 0x00608F83
                if (c.eax != 0) {  // 00608F2C jz 0x00608F3C
                    c.ecx = R32(0x8C9E3Cu);  // 00608F2E mov ecx, [0x008C9E3C]
                    W32(c.eax, c.ecx);  // 00608F34 mov [eax], ecx
                    c.eax = R32(0x8C9E3Cu);  // 00608F36 mov eax, [0x008C9E3C]
                    return Ret(c);  // 00608F3B ret
                }
                W32(0x8C9E3Cu, c.edx);  // 00608F3C mov [0x008C9E3C], edx
                c.eax = c.edx;  // 00608F42 mov eax, edx
                return Ret(c);  // 00608F44 ret
            }
            if (c.eax != 0) {  // 00608F47 jz 0x00608F57
                c.edx = R32(0x8C9E24u);  // 00608F49 mov edx, [0x008C9E24]
                W32(c.eax, c.edx);  // 00608F4F mov [eax], edx
                c.eax = R32(0x8C9E24u);  // 00608F51 mov eax, [0x008C9E24]
                return Ret(c);  // 00608F56 ret
            }
            W32(0x8C9E24u, c.edx);  // 00608F57 mov [0x008C9E24], edx
            c.eax = c.edx;  // 00608F5D mov eax, edx
            return Ret(c);  // 00608F5F ret
        }
        if (c.eax != 0) {  // 00608F62 jz 0x00608F72
            c.ecx = R32(0x8C9E30u);  // 00608F64 mov ecx, [0x008C9E30]
            W32(c.eax, c.ecx);  // 00608F6A mov [eax], ecx
            c.eax = R32(0x8C9E30u);  // 00608F6C mov eax, [0x008C9E30]
            return Ret(c);  // 00608F71 ret
        }
        W32(0x8C9E30u, c.edx);  // 00608F72 mov [0x008C9E30], edx
        c.eax = c.edx;  // 00608F78 mov eax, edx
        return Ret(c);  // 00608F7A ret
    }
    if (c.ecx == 0xF36B76DEu) goto loc_00608F86;  // 00608F81 jz 0x00608F86
loc_00608F83:
    c.eax = 0u;  // 00608F83 xor eax, eax
    return Ret(c);  // 00608F85 ret
loc_00608F86:
    if (c.eax != 0) {  // 00608F88 jz 0x00608F98
        c.edx = R32(0x8C9E18u);  // 00608F8A mov edx, [0x008C9E18]
        W32(c.eax, c.edx);  // 00608F90 mov [eax], edx
        c.eax = R32(0x8C9E18u);  // 00608F92 mov eax, [0x008C9E18]
        return Ret(c);  // 00608F97 ret
    }
    W32(0x8C9E18u, c.edx);  // 00608F98 mov [0x008C9E18], edx
    c.eax = c.edx;  // 00608F9E mov eax, edx
    return Ret(c);  // 00608FA0 ret
}

// BroLvl_pianlupo_LevelApi_Empty74 (00609CC0): the level callback at +0x74: a tail jump to BroScr_EmptyFunc_77 (0x124AA0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_pianlupo_LevelApi_Empty74(X86Context& c) {
    return Jump(c, 0x00124AA0);  // 00609CC0 jmp 0x00124AA0
}

// BroLvl_pianlupo_LevelApi_Empty74_609E60 (00609E60): the level callback at +0x74: a tail jump to 0x124BC0 (0x124BC0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_pianlupo_LevelApi_Empty74_609E60(X86Context& c) {
    return Jump(c, 0x00124BC0);  // 00609E60 jmp 0x00124BC0
}

// BroLvl_pianlupo_LevelApi_BothTrue (00609E70): the level callback at +0x5C: BroScr_ReturnTrue_2 (0x124BD0) called twice, al 1 when the second answers true (its low byte not 0), else 0 (the same code as BroLvl_prologue_LevelApi_BothTrue, 0x0041B890, of PROLOGUE)
void BroLvl_pianlupo_LevelApi_BothTrue(X86Context& c) {
    CallAt(c, 0x00124BD0, 0x00609E75);  // 00609E70 call 0x00124BD0
    CallAt(c, 0x00124BD0, 0x00609E7A);  // 00609E75 call 0x00124BD0
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 00609E7C setnz al
    return Ret(c);  // 00609E7F ret
}

// BroLvl_pianlupo_LevelApi_AnimHandle (0060A100): the level callback at +0x58: (a, hi, b, lo) the function at 0x609CD0 with (a, b, 0, hi << 16 + lo); returns what that returns (the same code as BroLvl_prologue_LevelApi_AnimHandle, 0x0041B9B0, of PROLOGUE)
void BroLvl_pianlupo_LevelApi_AnimHandle(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0060A100 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x10u);  // 0060A104 mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 0060A108 mov ecx, [esp+0x0C]
    c.eax = c.eax << 16u;  // 0060A10C shl eax, 0x10
    c.eax = c.eax + c.edx;  // 0060A10F add eax, edx
    c.edx = R32(c.esp + 0x4u);  // 0060A111 mov edx, [esp+0x04]
    Push(c, c.eax);  // 0060A115 push eax
    Push(c, 0x0u);  // 0060A116 push 0x00
    Push(c, c.ecx);  // 0060A118 push ecx
    Push(c, c.edx);  // 0060A119 push edx
    CallAt(c, 0x00609CD0, 0x0060A11F);  // 0060A11A call 0x00609CD0
    c.esp = c.esp + 0x10u;  // 0060A11F add esp, 0x10
    return Ret(c);  // 0060A122 ret
}

// BroLvl_pianlupo_Nop_60A130 (0060A130): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_pianlupo_Nop_60A130(X86Context& c) {
    return Ret(c);  // 0060A130 ret
}

// BroLvl_pianlupo_Nop_60A140 (0060A140): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_pianlupo_Nop_60A140(X86Context& c) {
    return Ret(c);  // 0060A140 ret
}

// BroLvl_pianlupo_Nop_60A1A0 (0060A1A0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_pianlupo_Nop_60A1A0(X86Context& c) {
    return Ret(c);  // 0060A1A0 ret
}

// ScrField_drive_state_PIANLUPO (006121C0): (ent) key 0xF895A04C of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_drive_state_PIANLUPO(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006121C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006121C4 push esi
    Push(c, c.eax);  // 006121C5 push eax
    CallAt(c, 0x0011DB20, 0x006121CB);  // 006121C6 call 0x0011DB20
    c.esi = c.eax;  // 006121CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 006121CD add esp, 0x04
    if (c.esi == 0) {  // 006121D2 jnz 0x006121D9
        c.esi = 0x922E94u;  // 006121D4 mov esi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 006121D9 push 0xF895A04C
    c.ecx = c.esi;  // 006121DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006121E5);  // 006121E0 call 0x0011DB70
    if (c.eax == 0) {  // 006121E7 jnz 0x006121FB
        c.eax = R32(0x922EC0u);  // 006121E9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006121EE push eax
        Push(c, 0xF895A04Cu);  // 006121EF push 0xF895A04C
        c.ecx = c.esi;  // 006121F4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006121FB);  // 006121F6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006121FB pop esi
    return Ret(c);  // 006121FC ret
}

// BroLvl_pianlupo_GetEntKey8DC89B75 (00612200): (ent) the value of key 0x8DC89B75 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_pianlupo_GetEntKey8DC89B75(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00612200 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00612204 push eax
    CallAt(c, 0x0011DB20, 0x0061220A);  // 00612205 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0061220A add esp, 0x04
    if (c.eax == 0) {  // 0061220F jnz 0x00612216
        c.eax = 0x922E94u;  // 00612211 mov eax, 0x922E94
    }
    Push(c, 0x8DC89B75u);  // 00612216 push 0x8DC89B75
    c.ecx = c.eax;  // 0061221B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00612222);  // 0061221D call 0x00458DA0
    return Ret(c);  // 00612222 ret
}

// ScrField_8D3BA799_PIANLUPO (00612280): (ent) key 0x8D3BA799 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_8D3BA799_PIANLUPO(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00612280 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00612284 push esi
    Push(c, c.eax);  // 00612285 push eax
    CallAt(c, 0x0011DB20, 0x0061228B);  // 00612286 call 0x0011DB20
    c.esi = c.eax;  // 0061228B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0061228D add esp, 0x04
    if (c.esi == 0) {  // 00612292 jnz 0x00612299
        c.esi = 0x922E94u;  // 00612294 mov esi, 0x922E94
    }
    Push(c, 0x8D3BA799u);  // 00612299 push 0x8D3BA799
    c.ecx = c.esi;  // 0061229E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006122A5);  // 006122A0 call 0x0011DB70
    if (c.eax == 0) {  // 006122A7 jnz 0x006122BB
        c.eax = R32(0x922EC0u);  // 006122A9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006122AE push eax
        Push(c, 0x8D3BA799u);  // 006122AF push 0x8D3BA799
        c.ecx = c.esi;  // 006122B4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006122BB);  // 006122B6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006122BB pop esi
    return Ret(c);  // 006122BC ret
}

// ScrField_0B086F30_PIANLUPO (006122C0): (ent) key 0x0B086F30 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_0B086F30_PIANLUPO(X86Context& c) {
    Push(c, c.ecx);  // 006122C0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006122C1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006122C5 push esi
    Push(c, c.eax);  // 006122C6 push eax
    CallAt(c, 0x0011DB20, 0x006122CC);  // 006122C7 call 0x0011DB20
    c.esi = c.eax;  // 006122CC mov esi, eax
    c.esp = c.esp + 0x4u;  // 006122CE add esp, 0x04
    if (c.esi == 0) {  // 006122D3 jnz 0x006122DA
        c.esi = 0x922E94u;  // 006122D5 mov esi, 0x922E94
    }
    Push(c, 0xB086F30u);  // 006122DA push 0xB086F30
    c.ecx = c.esi;  // 006122DF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006122E6);  // 006122E1 call 0x0011DB70
    if (c.eax == 0) {  // 006122E8 jnz 0x00612305
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006122EA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 006122F0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 006122F4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 006122F8 push edx
        Push(c, 0xB086F30u);  // 006122F9 push 0xB086F30
        c.ecx = c.esi;  // 006122FE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00612305);  // 00612300 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00612305 pop esi
    c.ecx = Pop(c);  // 00612306 pop ecx
    return Ret(c);  // 00612307 ret
}

// ScrField_003B40C4_PIANLUPO (00612310): (ent) key 0x003B40C4 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_003B40C4_PIANLUPO(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00612310 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00612314 push esi
    Push(c, c.eax);  // 00612315 push eax
    CallAt(c, 0x0011DB20, 0x0061231B);  // 00612316 call 0x0011DB20
    c.esi = c.eax;  // 0061231B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0061231D add esp, 0x04
    if (c.esi == 0) {  // 00612322 jnz 0x00612329
        c.esi = 0x922E94u;  // 00612324 mov esi, 0x922E94
    }
    Push(c, 0x3B40C4u);  // 00612329 push 0x3B40C4
    c.ecx = c.esi;  // 0061232E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00612335);  // 00612330 call 0x0011DB70
    if (c.eax == 0) {  // 00612337 jnz 0x0061234B
        c.eax = R32(0x922EC0u);  // 00612339 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0061233E push eax
        Push(c, 0x3B40C4u);  // 0061233F push 0x3B40C4
        c.ecx = c.esi;  // 00612344 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0061234B);  // 00612346 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0061234B pop esi
    return Ret(c);  // 0061234C ret
}

// ScrField_011452C7_PIANLUPO (006123F0): (ent) key 0x011452C7 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_011452C7_PIANLUPO(X86Context& c) {
    Push(c, c.ecx);  // 006123F0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006123F1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006123F5 push esi
    Push(c, c.eax);  // 006123F6 push eax
    CallAt(c, 0x0011DB20, 0x006123FC);  // 006123F7 call 0x0011DB20
    c.esi = c.eax;  // 006123FC mov esi, eax
    c.esp = c.esp + 0x4u;  // 006123FE add esp, 0x04
    if (c.esi == 0) {  // 00612403 jnz 0x0061240A
        c.esi = 0x922E94u;  // 00612405 mov esi, 0x922E94
    }
    Push(c, 0x11452C7u);  // 0061240A push 0x11452C7
    c.ecx = c.esi;  // 0061240F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00612416);  // 00612411 call 0x0011DB70
    if (c.eax == 0) {  // 00612418 jnz 0x00612435
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0061241A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00612420 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00612424 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00612428 push edx
        Push(c, 0x11452C7u);  // 00612429 push 0x11452C7
        c.ecx = c.esi;  // 0061242E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00612435);  // 00612430 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00612435 pop esi
    c.ecx = Pop(c);  // 00612436 pop ecx
    return Ret(c);  // 00612437 ret
}

// ScrField_E0854EEF_PIANLUPO (00612440): (ent) key 0xE0854EEF of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_E0854EEF_PIANLUPO(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00612440 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00612444 push esi
    Push(c, c.eax);  // 00612445 push eax
    CallAt(c, 0x0011DB20, 0x0061244B);  // 00612446 call 0x0011DB20
    c.esi = c.eax;  // 0061244B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0061244D add esp, 0x04
    if (c.esi == 0) {  // 00612452 jnz 0x00612459
        c.esi = 0x922E94u;  // 00612454 mov esi, 0x922E94
    }
    Push(c, 0xE0854EEFu);  // 00612459 push 0xE0854EEF
    c.ecx = c.esi;  // 0061245E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00612465);  // 00612460 call 0x0011DB70
    if (c.eax == 0) {  // 00612467 jnz 0x0061247B
        c.eax = R32(0x922EC0u);  // 00612469 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0061246E push eax
        Push(c, 0xE0854EEFu);  // 0061246F push 0xE0854EEF
        c.ecx = c.esi;  // 00612474 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0061247B);  // 00612476 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0061247B pop esi
    return Ret(c);  // 0061247C ret
}

// ScrField_E0854EEF_IsDefined_PIANLUPO (00612480): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0xE0854EEF naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_firing_IsDefined_PROLOGUE, 0x00422FD0, of PROLOGUE)
void ScrField_E0854EEF_IsDefined_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 00612480 push edi
    c.edi = R32(c.esp + 0x8u);  // 00612481 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00612485 push edi
    CallAt(c, R32(0x922214u), 0x0061248C);  // 00612486 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0061248C add esp, 0x04
    if (c.eax != 0) {  // 00612491 jz 0x006124A0
        Push(c, c.edi);  // 00612493 push edi
        CallAt(c, 0x0011DB20, 0x00612499);  // 00612494 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00612499 add esp, 0x04
        if (c.eax != 0) goto loc_006124A7;  // 0061249E jnz 0x006124A7
    }
    W8(c.esi, uint8_t(0x0u));  // 006124A0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006124A3 mov eax, esi
    c.edi = Pop(c);  // 006124A5 pop edi
    return Ret(c);  // 006124A6 ret
loc_006124A7:
    Push(c, 0xE0854EEFu);  // 006124A7 push 0xE0854EEF
    c.ecx = c.eax;  // 006124AC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x006124B3);  // 006124AE call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 006124B5 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 006124BB jz 0x006124CA
        c.eax = R32(c.eax);  // 006124BD mov eax, [eax]
        SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 006124C1 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006124C4 mov byte ptr [esi], al
        c.eax = c.esi;  // 006124C6 mov eax, esi
        c.edi = Pop(c);  // 006124C8 pop edi
        return Ret(c);  // 006124C9 ret
    }
    c.eax = c.ecx;  // 006124CA mov eax, ecx
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 006124CE setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006124D1 mov byte ptr [esi], al
    c.eax = c.esi;  // 006124D3 mov eax, esi
    c.edi = Pop(c);  // 006124D5 pop edi
    return Ret(c);  // 006124D6 ret
}

// BroLvl_pianlupo_GetEntKey555635D6 (006124E0): (ent) the value of key 0x555635D6 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_pianlupo_GetEntKey555635D6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006124E0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 006124E4 push eax
    CallAt(c, 0x0011DB20, 0x006124EA);  // 006124E5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006124EA add esp, 0x04
    if (c.eax == 0) {  // 006124EF jnz 0x006124F6
        c.eax = 0x922E94u;  // 006124F1 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 006124F6 push 0x555635D6
    c.ecx = c.eax;  // 006124FB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00612502);  // 006124FD call 0x00458DA0
    return Ret(c);  // 00612502 ret
}

// ScrField_4C202FDE_PIANLUPO (006125A0): (ent) key 0x4C202FDE of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_4C202FDE_PIANLUPO(X86Context& c) {
    Push(c, c.ecx);  // 006125A0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006125A1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006125A5 push esi
    Push(c, c.eax);  // 006125A6 push eax
    CallAt(c, 0x0011DB20, 0x006125AC);  // 006125A7 call 0x0011DB20
    c.esi = c.eax;  // 006125AC mov esi, eax
    c.esp = c.esp + 0x4u;  // 006125AE add esp, 0x04
    if (c.esi == 0) {  // 006125B3 jnz 0x006125BA
        c.esi = 0x922E94u;  // 006125B5 mov esi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 006125BA push 0x4C202FDE
    c.ecx = c.esi;  // 006125BF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006125C6);  // 006125C1 call 0x0011DB70
    if (c.eax == 0) {  // 006125C8 jnz 0x006125E5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006125CA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 006125D0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 006125D4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 006125D8 push edx
        Push(c, 0x4C202FDEu);  // 006125D9 push 0x4C202FDE
        c.ecx = c.esi;  // 006125DE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006125E5);  // 006125E0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006125E5 pop esi
    c.ecx = Pop(c);  // 006125E6 pop ecx
    return Ret(c);  // 006125E7 ret
}

// ScrField_8ECBBB75_PIANLUPO (006125F0): (ent) key 0x8ECBBB75 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_8ECBBB75_PIANLUPO(X86Context& c) {
    Push(c, c.ecx);  // 006125F0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006125F1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006125F5 push esi
    Push(c, c.eax);  // 006125F6 push eax
    CallAt(c, 0x0011DB20, 0x006125FC);  // 006125F7 call 0x0011DB20
    c.esi = c.eax;  // 006125FC mov esi, eax
    c.esp = c.esp + 0x4u;  // 006125FE add esp, 0x04
    if (c.esi == 0) {  // 00612603 jnz 0x0061260A
        c.esi = 0x922E94u;  // 00612605 mov esi, 0x922E94
    }
    Push(c, 0x8ECBBB75u);  // 0061260A push 0x8ECBBB75
    c.ecx = c.esi;  // 0061260F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00612616);  // 00612611 call 0x0011DB70
    if (c.eax == 0) {  // 00612618 jnz 0x00612635
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0061261A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00612620 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00612624 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00612628 push edx
        Push(c, 0x8ECBBB75u);  // 00612629 push 0x8ECBBB75
        c.ecx = c.esi;  // 0061262E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00612635);  // 00612630 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00612635 pop esi
    c.ecx = Pop(c);  // 00612636 pop ecx
    return Ret(c);  // 00612637 ret
}

// BroLvl_pianlupo_EntFlag8ECBBB75 (00612640): (esi out, ent) *out = whether the entity is valid (the script interface's 0x922214), has a key table (0x11DB20) and the table's entry 8ECBBB75 (ScriptKeyTable_Find, else the byte at 0x922ED0) is not 0; out returned (the same code as BroLvl_oran_EntFlag6E4EE086, 0x004705B0, of ORAN)
void BroLvl_pianlupo_EntFlag8ECBBB75(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 00612640 push edi
    c.edi = R32(c.esp + 0x8u);  // 00612641 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00612645 push edi
    CallAt(c, R32(0x922214u), 0x0061264C);  // 00612646 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0061264C add esp, 0x04
    if (c.eax != 0) {  // 00612651 jz 0x00612660
        Push(c, c.edi);  // 00612653 push edi
        CallAt(c, 0x0011DB20, 0x00612659);  // 00612654 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00612659 add esp, 0x04
        if (c.eax != 0) goto loc_00612667;  // 0061265E jnz 0x00612667
    }
    W8(c.esi, uint8_t(0x0u));  // 00612660 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00612663 mov eax, esi
    c.edi = Pop(c);  // 00612665 pop edi
    return Ret(c);  // 00612666 ret
loc_00612667:
    Push(c, 0x8ECBBB75u);  // 00612667 push 0x8ECBBB75
    c.ecx = c.eax;  // 0061266C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00612673);  // 0061266E call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00612675 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0061267B jz 0x0061268A
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0061267D mov al, byte ptr [eax]
        SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 00612681 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00612684 mov byte ptr [esi], al
        c.eax = c.esi;  // 00612686 mov eax, esi
        c.edi = Pop(c);  // 00612688 pop edi
        return Ret(c);  // 00612689 ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0061268A mov al, cl
    SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 0061268E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00612691 mov byte ptr [esi], al
    c.eax = c.esi;  // 00612693 mov eax, esi
    c.edi = Pop(c);  // 00612695 pop edi
    return Ret(c);  // 00612696 ret
}

// ScrField_E3659D25_PIANLUPO (006126A0): (ent) key 0xE3659D25 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_E3659D25_PIANLUPO(X86Context& c) {
    Push(c, c.ecx);  // 006126A0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 006126A1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006126A5 push esi
    Push(c, c.eax);  // 006126A6 push eax
    CallAt(c, 0x0011DB20, 0x006126AC);  // 006126A7 call 0x0011DB20
    c.esi = c.eax;  // 006126AC mov esi, eax
    c.esp = c.esp + 0x4u;  // 006126AE add esp, 0x04
    if (c.esi == 0) {  // 006126B3 jnz 0x006126BA
        c.esi = 0x922E94u;  // 006126B5 mov esi, 0x922E94
    }
    Push(c, 0xE3659D25u);  // 006126BA push 0xE3659D25
    c.ecx = c.esi;  // 006126BF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006126C6);  // 006126C1 call 0x0011DB70
    if (c.eax == 0) {  // 006126C8 jnz 0x006126E5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006126CA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 006126D0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 006126D4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 006126D8 push edx
        Push(c, 0xE3659D25u);  // 006126D9 push 0xE3659D25
        c.ecx = c.esi;  // 006126DE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006126E5);  // 006126E0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006126E5 pop esi
    c.ecx = Pop(c);  // 006126E6 pop ecx
    return Ret(c);  // 006126E7 ret
}

// ScrField_33227998_PIANLUPO (00612730): (ent) key 0x33227998 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_33227998_PIANLUPO(X86Context& c) {
    Push(c, c.ecx);  // 00612730 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00612731 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00612735 push esi
    Push(c, c.eax);  // 00612736 push eax
    CallAt(c, 0x0011DB20, 0x0061273C);  // 00612737 call 0x0011DB20
    c.esi = c.eax;  // 0061273C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0061273E add esp, 0x04
    if (c.esi == 0) {  // 00612743 jnz 0x0061274A
        c.esi = 0x922E94u;  // 00612745 mov esi, 0x922E94
    }
    Push(c, 0x33227998u);  // 0061274A push 0x33227998
    c.ecx = c.esi;  // 0061274F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00612756);  // 00612751 call 0x0011DB70
    if (c.eax == 0) {  // 00612758 jnz 0x00612775
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0061275A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00612760 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00612764 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00612768 push edx
        Push(c, 0x33227998u);  // 00612769 push 0x33227998
        c.ecx = c.esi;  // 0061276E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00612775);  // 00612770 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00612775 pop esi
    c.ecx = Pop(c);  // 00612776 pop ecx
    return Ret(c);  // 00612777 ret
}

// BroLvl_pianlupo_InitEntKeyFD2768EA (006127C0): (ent) key 0xFD2768EA of the entity's script object (the empty table 0x922E94 when it has none) set to -1 (ScriptKeyTable_Set) when ScriptKeyTable_Find does not have it (the same code as BroLvl_prologue_InitEntKey714CEA67, 0x00422B60, of PROLOGUE)
void BroLvl_pianlupo_InitEntKeyFD2768EA(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006127C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006127C4 push esi
    Push(c, c.eax);  // 006127C5 push eax
    CallAt(c, 0x0011DB20, 0x006127CB);  // 006127C6 call 0x0011DB20
    c.esi = c.eax;  // 006127CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 006127CD add esp, 0x04
    if (c.esi == 0) {  // 006127D2 jnz 0x006127D9
        c.esi = 0x922E94u;  // 006127D4 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 006127D9 push 0xFD2768EA
    c.ecx = c.esi;  // 006127DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006127E5);  // 006127E0 call 0x0011DB70
    if (c.eax == 0) {  // 006127E7 jnz 0x006127F7
        Push(c, 0xFFFFFFFFu);  // 006127E9 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 006127EB push 0xFD2768EA
        c.ecx = c.esi;  // 006127F0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006127F7);  // 006127F2 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006127F7 pop esi
    return Ret(c);  // 006127F8 ret
}

// ScrField_FD2768EA_IsSet_PIANLUPO (00612800): (esi result; ent) *result = 1 when ent is valid (0x922214) with a script object holding key 0xFD2768EA not -1, else 0; returns result (the same code as ScrField_h714cea67_IsSet_PROLOGUE, 0x00422BA0, of PROLOGUE)
void ScrField_FD2768EA_IsSet_PIANLUPO(X86Context& c) {
    Push(c, c.edi);  // 00612800 push edi
    c.edi = R32(c.esp + 0x8u);  // 00612801 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00612805 push edi
    CallAt(c, R32(0x922214u), 0x0061280C);  // 00612806 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0061280C add esp, 0x04
    if (c.eax != 0) {  // 00612811 jz 0x00612820
        Push(c, c.edi);  // 00612813 push edi
        CallAt(c, 0x0011DB20, 0x00612819);  // 00612814 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00612819 add esp, 0x04
        if (c.eax != 0) goto loc_00612827;  // 0061281E jnz 0x00612827
    }
    W8(c.esi, uint8_t(0x0u));  // 00612820 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00612823 mov eax, esi
    c.edi = Pop(c);  // 00612825 pop edi
    return Ret(c);  // 00612826 ret
loc_00612827:
    Push(c, 0xFD2768EAu);  // 00612827 push 0xFD2768EA
    c.ecx = c.eax;  // 0061282C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00612833);  // 0061282E call 0x0011DB70
    if (c.eax != 0) {  // 00612835 jz 0x00612845
        c.eax = R32(c.eax);  // 00612837 mov eax, [eax]
        SetLow8(c.eax, (c.eax != 0xFFFFFFFFu) ? 1u : 0u);  // 0061283C setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0061283F mov byte ptr [esi], al
        c.eax = c.esi;  // 00612841 mov eax, esi
        c.edi = Pop(c);  // 00612843 pop edi
        return Ret(c);  // 00612844 ret
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 00612845 or eax, 0xFFFFFFFF
    SetLow8(c.eax, (c.eax != 0xFFFFFFFFu) ? 1u : 0u);  // 0061284B setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0061284E mov byte ptr [esi], al
    c.eax = c.esi;  // 00612850 mov eax, esi
    c.edi = Pop(c);  // 00612852 pop edi
    return Ret(c);  // 00612853 ret
}

// ScrField_09D222D1_PIANLUPO (006128A0): (ent) key 0x09D222D1 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_09D222D1_PIANLUPO(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006128A0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006128A4 push esi
    Push(c, c.eax);  // 006128A5 push eax
    CallAt(c, 0x0011DB20, 0x006128AB);  // 006128A6 call 0x0011DB20
    c.esi = c.eax;  // 006128AB mov esi, eax
    c.esp = c.esp + 0x4u;  // 006128AD add esp, 0x04
    if (c.esi == 0) {  // 006128B2 jnz 0x006128B9
        c.esi = 0x922E94u;  // 006128B4 mov esi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 006128B9 push 0x9D222D1
    c.ecx = c.esi;  // 006128BE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006128C5);  // 006128C0 call 0x0011DB70
    if (c.eax == 0) {  // 006128C7 jnz 0x006128DB
        c.eax = R32(0x922EC0u);  // 006128C9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006128CE push eax
        Push(c, 0x9D222D1u);  // 006128CF push 0x9D222D1
        c.ecx = c.esi;  // 006128D4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006128DB);  // 006128D6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006128DB pop esi
    return Ret(c);  // 006128DC ret
}

// ScrField_662486E7_PIANLUPO (006128E0): (ent) key 0x662486E7 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_662486E7_PIANLUPO(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006128E0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006128E4 push esi
    Push(c, c.eax);  // 006128E5 push eax
    CallAt(c, 0x0011DB20, 0x006128EB);  // 006128E6 call 0x0011DB20
    c.esi = c.eax;  // 006128EB mov esi, eax
    c.esp = c.esp + 0x4u;  // 006128ED add esp, 0x04
    if (c.esi == 0) {  // 006128F2 jnz 0x006128F9
        c.esi = 0x922E94u;  // 006128F4 mov esi, 0x922E94
    }
    Push(c, 0x662486E7u);  // 006128F9 push 0x662486E7
    c.ecx = c.esi;  // 006128FE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00612905);  // 00612900 call 0x0011DB70
    if (c.eax == 0) {  // 00612907 jnz 0x0061291B
        c.eax = R32(0x922EC0u);  // 00612909 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0061290E push eax
        Push(c, 0x662486E7u);  // 0061290F push 0x662486E7
        c.ecx = c.esi;  // 00612914 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0061291B);  // 00612916 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0061291B pop esi
    return Ret(c);  // 0061291C ret
}

// ScrField_028E36D6_PIANLUPO (00612920): (ent) key 0x028E36D6 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_028E36D6_PIANLUPO(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00612920 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00612924 push esi
    Push(c, c.eax);  // 00612925 push eax
    CallAt(c, 0x0011DB20, 0x0061292B);  // 00612926 call 0x0011DB20
    c.esi = c.eax;  // 0061292B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0061292D add esp, 0x04
    if (c.esi == 0) {  // 00612932 jnz 0x00612939
        c.esi = 0x922E94u;  // 00612934 mov esi, 0x922E94
    }
    Push(c, 0x28E36D6u);  // 00612939 push 0x28E36D6
    c.ecx = c.esi;  // 0061293E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00612945);  // 00612940 call 0x0011DB70
    if (c.eax == 0) {  // 00612947 jnz 0x0061295B
        c.eax = R32(0x922EC0u);  // 00612949 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0061294E push eax
        Push(c, 0x28E36D6u);  // 0061294F push 0x28E36D6
        c.ecx = c.esi;  // 00612954 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0061295B);  // 00612956 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0061295B pop esi
    return Ret(c);  // 0061295C ret
}

// BroLvl_pianlupo_StartThread611E40 (00619B60): (ent) unless field CE29C482 is set and the entity's noteworthy string is empty: a thread of 0x611E40 on ent started (AeThreadFunctor1 0x7F5BA0 from the interface's new 0x922928, started by 0x92216C) (the same code as BroLvl_prologue_StartThread41FBE0, 0x0042F8B0, of PROLOGUE)
void BroLvl_pianlupo_StartThread611E40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00619B60 sub esp, 0x08
    Push(c, c.ebx);  // 00619B63 push ebx
    Push(c, c.esi);  // 00619B64 push esi
    c.esi = R32(c.esp + 0x14u);  // 00619B65 mov esi, [esp+0x14]
    Push(c, c.ecx);  // 00619B69 push ecx
    c.eax = c.esp;  // 00619B6A mov eax, esp
    W32(c.eax, c.esi);  // 00619B6C mov [eax], esi
    c.eax = c.esp + 0xFu;  // 00619B6E lea eax, [esp+0x0F]
    W32(c.esp + 0x10u, c.esp);  // 00619B72 mov [esp+0x10], esp
    Push(c, c.eax);  // 00619B76 push eax
    CallAt(c, 0x0018F8D0, 0x00619B7C);  // 00619B77 call 0x0018F8D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00619B7C mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00619B7E add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 00619B83 jnz 0x00619BA6
        c.ecx = c.esp + 0xCu;  // 00619B85 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00619B89 push ecx
        c.ecx = c.esp + 0x18u;  // 00619B8A lea ecx, [esp+0x18]
        CallAt(c, 0x0011A0D0, 0x00619B93);  // 00619B8E call 0x0011A0D0
        ua = R32(c.eax); ub = 0x0u;
        c.ecx = c.esp + 0xCu;  // 00619B96 lea ecx, [esp+0x0C]
        SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00619B9A setnz bl
        CallAt(c, 0x0011D640, 0x00619BA2);  // 00619B9D call 0x0011D640
        if ((c.ebx & 0xFF) == 0) goto loc_00619BDC;  // 00619BA4 jz 0x00619BDC
    }
    Push(c, 0xCu);  // 00619BA6 push 0x0C
    CallAt(c, R32(0x922928u), 0x00619BAE);  // 00619BA8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00619BAE add esp, 0x04
    if (c.eax != 0) {  // 00619BB3 jz 0x00619BC7
        W32(c.eax, 0x7F5BA0u);  // 00619BB5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x611E40u);  // 00619BBB mov dword ptr [eax+0x04], 0x611E40
        W32(c.eax + 0x8u, c.esi);  // 00619BC2 mov [eax+0x08], esi
        goto loc_00619BC9;  // 00619BC5 jmp 0x00619BC9
    }
    c.eax = 0u;  // 00619BC7 xor eax, eax
loc_00619BC9:
    Push(c, 0x0u);  // 00619BC9 push 0x00
    Push(c, c.eax);  // 00619BCB push eax
    Push(c, c.esi);  // 00619BCC push esi
    Push(c, 0x0u);  // 00619BCD push 0x00
    Push(c, 0x0u);  // 00619BCF push 0x00
    Push(c, 0x0u);  // 00619BD1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00619BD9);  // 00619BD3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00619BD9 add esp, 0x18
loc_00619BDC:
    c.esi = Pop(c);  // 00619BDC pop esi
    c.ebx = Pop(c);  // 00619BDD pop ebx
    c.esp = c.esp + 0x8u;  // 00619BDE add esp, 0x08
    return Ret(c);  // 00619BE1 ret
}

// BroLvl_pianlupo_GetEntKey0001CD93 (00627B10): (ent) the value of key 0x0001CD93 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x602A40 (0x602A40) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_pianlupo_GetEntKey0001CD93(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00627B10 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00627B14 push eax
    CallAt(c, 0x0011DB20, 0x00627B1A);  // 00627B15 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00627B1A add esp, 0x04
    if (c.eax == 0) {  // 00627B1F jnz 0x00627B26
        c.eax = 0x922E94u;  // 00627B21 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 00627B26 push 0x1CD93
    c.ecx = c.eax;  // 00627B2B mov ecx, eax
    CallAt(c, 0x00602A40, 0x00627B32);  // 00627B2D call 0x00602A40
    return Ret(c);  // 00627B32 ret
}

// BroLvl_pianlupo_GetEntKeyB910AEBA (00627B40): (ent) the value of key 0xB910AEBA in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x660960 (0x660960) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_pianlupo_GetEntKeyB910AEBA(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00627B40 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00627B44 push eax
    CallAt(c, 0x0011DB20, 0x00627B4A);  // 00627B45 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00627B4A add esp, 0x04
    if (c.eax == 0) {  // 00627B4F jnz 0x00627B56
        c.eax = 0x922E94u;  // 00627B51 mov eax, 0x922E94
    }
    Push(c, 0xB910AEBAu);  // 00627B56 push 0xB910AEBA
    c.ecx = c.eax;  // 00627B5B mov ecx, eax
    CallAt(c, 0x00660960, 0x00627B62);  // 00627B5D call 0x00660960
    return Ret(c);  // 00627B62 ret
}

// BroLvl_pianlupo_GetEntKey828396C6 (0062FBB0): (ent) the value of key 0x828396C6 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_pianlupo_GetEntKey828396C6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0062FBB0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0062FBB4 push eax
    CallAt(c, 0x0011DB20, 0x0062FBBA);  // 0062FBB5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0062FBBA add esp, 0x04
    if (c.eax == 0) {  // 0062FBBF jnz 0x0062FBC6
        c.eax = 0x922E94u;  // 0062FBC1 mov eax, 0x922E94
    }
    Push(c, 0x828396C6u);  // 0062FBC6 push 0x828396C6
    c.ecx = c.eax;  // 0062FBCB mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0062FBD2);  // 0062FBCD call 0x0045CD50
    return Ret(c);  // 0062FBD2 ret
}

// BroLvl_pianlupo_GetEntKey6C6AD902 (0062FBE0): (ent) the value of key 0x6C6AD902 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_pianlupo_GetEntKey6C6AD902(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0062FBE0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0062FBE4 push eax
    CallAt(c, 0x0011DB20, 0x0062FBEA);  // 0062FBE5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0062FBEA add esp, 0x04
    if (c.eax == 0) {  // 0062FBEF jnz 0x0062FBF6
        c.eax = 0x922E94u;  // 0062FBF1 mov eax, 0x922E94
    }
    Push(c, 0x6C6AD902u);  // 0062FBF6 push 0x6C6AD902
    c.ecx = c.eax;  // 0062FBFB mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0062FC02);  // 0062FBFD call 0x0045CD50
    return Ret(c);  // 0062FC02 ret
}

// ScrField_6C6AD902_IsDefined_PIANLUPO (0062FC10): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x6C6AD902 naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_targets_IsDefined_PROLOGUE, 0x00432D30, of PROLOGUE)
void ScrField_6C6AD902_IsDefined_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 0062FC10 sub esp, 0x0C
    Push(c, c.edi);  // 0062FC13 push edi
    c.edi = R32(c.esp + 0x14u);  // 0062FC14 mov edi, [esp+0x14]
    Push(c, c.edi);  // 0062FC18 push edi
    CallAt(c, R32(0x922214u), 0x0062FC1F);  // 0062FC19 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0062FC1F add esp, 0x04
    if (c.eax != 0) {  // 0062FC24 jz 0x0062FC33
        Push(c, c.edi);  // 0062FC26 push edi
        CallAt(c, 0x0011DB20, 0x0062FC2C);  // 0062FC27 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0062FC2C add esp, 0x04
        if (c.eax != 0) goto loc_0062FC3D;  // 0062FC31 jnz 0x0062FC3D
    }
    W8(c.esi, uint8_t(0x0u));  // 0062FC33 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0062FC36 mov eax, esi
    c.edi = Pop(c);  // 0062FC38 pop edi
    c.esp = c.esp + 0xCu;  // 0062FC39 add esp, 0x0C
    return Ret(c);  // 0062FC3C ret
loc_0062FC3D:
    Push(c, 0x6C6AD902u);  // 0062FC3D push 0x6C6AD902
    c.ecx = c.esp + 0x8u;  // 0062FC42 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0062FC46 push ecx
    c.ecx = c.eax;  // 0062FC47 mov ecx, eax
    CallAt(c, 0x0045CD00, 0x0062FC4E);  // 0062FC49 call 0x0045CD00
    c.edi = R32(c.eax + 0x4u);  // 0062FC4E mov edi, [eax+0x04]
    SetLow8(c.eax, (c.edi != 0) ? 1u : 0u);  // 0062FC53 setnz al
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 0062FC58 mov eax, [esp+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 0062FC5C setnz dl
    ua = c.eax;
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0062FC61 mov byte ptr [esi], dl
    if (ua != 0) {  // 0062FC63 jz 0x0062FC6E
        Push(c, c.eax);  // 0062FC65 push eax
        CallAt(c, 0x002F5E10, 0x0062FC6B);  // 0062FC66 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062FC6B add esp, 0x04
    }
    c.eax = c.esi;  // 0062FC6E mov eax, esi
    c.edi = Pop(c);  // 0062FC70 pop edi
    c.esp = c.esp + 0xCu;  // 0062FC71 add esp, 0x0C
    return Ret(c);  // 0062FC74 ret
}

// BroLvl_pianlupo_GetEntKey17930C9C (0062FC80): (ent) the value of key 0x17930C9C in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_pianlupo_GetEntKey17930C9C(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0062FC80 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0062FC84 push eax
    CallAt(c, 0x0011DB20, 0x0062FC8A);  // 0062FC85 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0062FC8A add esp, 0x04
    if (c.eax == 0) {  // 0062FC8F jnz 0x0062FC96
        c.eax = 0x922E94u;  // 0062FC91 mov eax, 0x922E94
    }
    Push(c, 0x17930C9Cu);  // 0062FC96 push 0x17930C9C
    c.ecx = c.eax;  // 0062FC9B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0062FCA2);  // 0062FC9D call 0x0045CD50
    return Ret(c);  // 0062FCA2 ret
}

// BroLvl_pianlupo_StartThread643240 (006443D0): a thread of 0x643240 on the level object's (0x921F04) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_pianlupo_StartThread643240(X86Context& c) {
    c.eax = R32(0x921F04u);  // 006443D0 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 006443D7 jz 0x006443DE
        c.eax = c.eax + 0x4u;  // 006443D9 add eax, 0x04
        goto loc_006443E0;  // 006443DC jmp 0x006443E0
    }
    c.eax = 0u;  // 006443DE xor eax, eax
loc_006443E0:
    c.eax = R32(c.eax);  // 006443E0 mov eax, [eax]
    Push(c, c.ecx);  // 006443E2 push ecx
    c.ecx = c.esp;  // 006443E3 mov ecx, esp
    Push(c, 0x643240u);  // 006443E5 push 0x643240
    Push(c, 0x0u);  // 006443EA push 0x00
    Push(c, 0x0u);  // 006443EC push 0x00
    Push(c, 0x0u);  // 006443EE push 0x00
    Push(c, 0x0u);  // 006443F0 push 0x00
    W32(c.ecx, c.eax);  // 006443F2 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x006443F9);  // 006443F4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006443F9 add esp, 0x18
    return Ret(c);  // 006443FC ret
}

// BroLvl_pianlupo_SetVarAccessors (0065A090): (table) the level variable accessors put in the table's slots +0x14 to +0x50 (0x661520 to 0x661A70) (the same code as BroLvl_prologue_SetVarAccessors, 0x004533D0, of PROLOGUE)
void BroLvl_pianlupo_SetVarAccessors(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0065A090 mov eax, [esp+0x04]
    W32(c.eax + 0x14u, 0x661520u);  // 0065A094 mov dword ptr [eax+0x14], 0x661520
    W32(c.eax + 0x18u, 0x6615E0u);  // 0065A09B mov dword ptr [eax+0x18], 0x6615E0
    W32(c.eax + 0x1Cu, 0x661680u);  // 0065A0A2 mov dword ptr [eax+0x1C], 0x661680
    W32(c.eax + 0x20u, 0x6616C0u);  // 0065A0A9 mov dword ptr [eax+0x20], 0x6616C0
    W32(c.eax + 0x24u, 0x6616F0u);  // 0065A0B0 mov dword ptr [eax+0x24], 0x6616F0
    W32(c.eax + 0x28u, 0x661740u);  // 0065A0B7 mov dword ptr [eax+0x28], 0x661740
    W32(c.eax + 0x2Cu, 0x661770u);  // 0065A0BE mov dword ptr [eax+0x2C], 0x661770
    W32(c.eax + 0x30u, 0x6617B0u);  // 0065A0C5 mov dword ptr [eax+0x30], 0x6617B0
    W32(c.eax + 0x34u, 0x6617E0u);  // 0065A0CC mov dword ptr [eax+0x34], 0x6617E0
    W32(c.eax + 0x38u, 0x6618A0u);  // 0065A0D3 mov dword ptr [eax+0x38], 0x6618A0
    W32(c.eax + 0x3Cu, 0x661940u);  // 0065A0DA mov dword ptr [eax+0x3C], 0x661940
    W32(c.eax + 0x40u, 0x661980u);  // 0065A0E1 mov dword ptr [eax+0x40], 0x661980
    W32(c.eax + 0x44u, 0x6619B0u);  // 0065A0E8 mov dword ptr [eax+0x44], 0x6619B0
    W32(c.eax + 0x48u, 0x661A00u);  // 0065A0EF mov dword ptr [eax+0x48], 0x661A00
    W32(c.eax + 0x4Cu, 0x661A30u);  // 0065A0F6 mov dword ptr [eax+0x4C], 0x661A30
    W32(c.eax + 0x50u, 0x661A70u);  // 0065A0FD mov dword ptr [eax+0x50], 0x661A70
    return Ret(c);  // 0065A104 ret
}

// BroLvl_pianlupo_Shutdown (0065BB30): the objects at 0x921F0C and 0x921F10, when there are any, deleted (their deleting destructor, flag 1); the words 0x921F04, 0x921F08, 0x921F0C, 0x921F10, 0x922EE0, 0x922EE4, 0x922EF8 and 0x922EFC cleared; the twelve static hash maps destroyed (the section's StaticHashMap_..._CreateOrDestroy_PIANLUPO functions with 1) (the same code as BroLvl_oran_Shutdown, 0x004A6E10, of ORAN)
void BroLvl_pianlupo_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x921F0Cu);  // 0065BB30 mov ecx, [0x00921F0C]
    Push(c, c.esi);  // 0065BB36 push esi
    c.esi = 0u;  // 0065BB37 xor esi, esi
    if (c.ecx != c.esi) {  // 0065BB3B jz 0x0065BB43
        c.eax = R32(c.ecx);  // 0065BB3D mov eax, [ecx]
        Push(c, 0x1u);  // 0065BB3F push 0x01
        CallAt(c, R32(c.eax), 0x0065BB43);  // 0065BB41 call [eax]
    }
    c.ecx = R32(0x921F10u);  // 0065BB43 mov ecx, [0x00921F10]
    ua = c.ecx; ub = c.esi;
    W32(0x921F0Cu, c.esi);  // 0065BB4B mov [0x00921F0C], esi
    W32(0x921F04u, c.esi);  // 0065BB51 mov [0x00921F04], esi
    W32(0x922EF8u, c.esi);  // 0065BB57 mov [0x00922EF8], esi
    W32(0x922EE0u, c.esi);  // 0065BB5D mov [0x00922EE0], esi
    if (ua != ub) {  // 0065BB63 jz 0x0065BB6B
        c.edx = R32(c.ecx);  // 0065BB65 mov edx, [ecx]
        Push(c, 0x1u);  // 0065BB67 push 0x01
        CallAt(c, R32(c.edx), 0x0065BB6B);  // 0065BB69 call [edx]
    }
    Push(c, 0x1u);  // 0065BB6B push 0x01
    W32(0x921F10u, c.esi);  // 0065BB6D mov [0x00921F10], esi
    W32(0x921F08u, c.esi);  // 0065BB73 mov [0x00921F08], esi
    W32(0x922EFCu, c.esi);  // 0065BB79 mov [0x00922EFC], esi
    W32(0x922EE4u, c.esi);  // 0065BB7F mov [0x00922EE4], esi
    CallAt(c, 0x00660FA0, 0x0065BB8A);  // 0065BB85 call 0x00660FA0
    Push(c, 0x1u);  // 0065BB8A push 0x01
    CallAt(c, 0x00661AA0, 0x0065BB91);  // 0065BB8C call 0x00661AA0
    Push(c, 0x1u);  // 0065BB91 push 0x01
    CallAt(c, 0x00661B50, 0x0065BB98);  // 0065BB93 call 0x00661B50
    Push(c, 0x1u);  // 0065BB98 push 0x01
    CallAt(c, 0x00661050, 0x0065BB9F);  // 0065BB9A call 0x00661050
    Push(c, 0x1u);  // 0065BB9F push 0x01
    CallAt(c, 0x00661100, 0x0065BBA6);  // 0065BBA1 call 0x00661100
    Push(c, 0x1u);  // 0065BBA6 push 0x01
    CallAt(c, 0x006611B0, 0x0065BBAD);  // 0065BBA8 call 0x006611B0
    Push(c, 0x1u);  // 0065BBAD push 0x01
    CallAt(c, 0x00661260, 0x0065BBB4);  // 0065BBAF call 0x00661260
    Push(c, 0x1u);  // 0065BBB4 push 0x01
    CallAt(c, 0x00661C00, 0x0065BBBB);  // 0065BBB6 call 0x00661C00
    Push(c, 0x1u);  // 0065BBBB push 0x01
    CallAt(c, 0x00661310, 0x0065BBC2);  // 0065BBBD call 0x00661310
    Push(c, 0x1u);  // 0065BBC2 push 0x01
    CallAt(c, 0x00661CB0, 0x0065BBC9);  // 0065BBC4 call 0x00661CB0
    Push(c, 0x1u);  // 0065BBC9 push 0x01
    CallAt(c, 0x006613C0, 0x0065BBD0);  // 0065BBCB call 0x006613C0
    Push(c, 0x1u);  // 0065BBD0 push 0x01
    CallAt(c, 0x00661470, 0x0065BBD7);  // 0065BBD2 call 0x00661470
    c.esp = c.esp + 0x30u;  // 0065BBD7 add esp, 0x30
    c.esi = Pop(c);  // 0065BBDA pop esi
    return Ret(c);  // 0065BBDB ret
}

// BroLvl_pianlupo_SetVtable7F48C4 (0065FA70): (ecx object) its vtable set to 0x7F48C4 (the same code as BroLvl_prologue_SetVtable7F48C4, 0x00458FC0, of PROLOGUE)
void BroLvl_pianlupo_SetVtable7F48C4(X86Context& c) {
    W32(c.ecx, 0x7F48C4u);  // 0065FA70 mov dword ptr [ecx], 0x7F48C4
    return Ret(c);  // 0065FA76 ret
}

// AeThreadFunctor4_ent_u_str_u_PIANLUPO_Ctor (0065FB80): constructs a script functor (entity, word, string, word): vtable 0x80E524, the function and arguments stored, the string copied (ScriptString_Copy) (ret 0x14) (the same code as AeThreadFunctor4_ent_u_str_u_ORAN_Ctor, 0x004AFC10, of ORAN)
void AeThreadFunctor4_ent_u_str_u_PIANLUPO_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0065FB80 push 0xFFFFFFFF
    Push(c, 0x358808u);  // 0065FB82 push 0x358808
    c.eax = R32(c.fs_base);  // 0065FB87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065FB8D push eax
    W32(c.fs_base, c.esp);  // 0065FB8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0065FB95 push ecx
    Push(c, c.esi);  // 0065FB96 push esi
    c.esi = c.ecx;  // 0065FB97 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0065FB99 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0065FB9D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0065FBA1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0065FBA5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0065FBA8 mov eax, [esp+0x20]
    W32(c.esi, 0x80E524u);  // 0065FBAC mov dword ptr [esi], 0x80E524
    c.edx = R32(c.ecx);  // 0065FBB2 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0065FBB4 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0065FBB7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 0065FBB9 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0065FBBD mov [esi+0x0C], ecx
    Push(c, c.edx);  // 0065FBC0 push edx
    c.ecx = c.esi + 0x10u;  // 0065FBC1 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 0065FBC4 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x0065FBD1);  // 0065FBCC call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 0065FBD1 mov eax, [esp+0x28]
    c.ecx = R32(c.eax);  // 0065FBD5 mov ecx, [eax]
    W32(c.esi + 0x14u, c.ecx);  // 0065FBD7 mov [esi+0x14], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0065FBDA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0065FBDE mov eax, esi
    c.esi = Pop(c);  // 0065FBE0 pop esi
    W32(c.fs_base, c.ecx);  // 0065FBE1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0065FBE8 add esp, 0x10
    return Ret(c, 0x14);  // 0065FBEB ret 0x14
}

// AeThreadFunctor3_ent_i_f_Invoke_PIANLUPO (0065FF50): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor3_ent_i_f_Invoke, 0x00459290, of PROLOGUE)
void AeThreadFunctor3_ent_i_f_Invoke_PIANLUPO(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 0065FF50 mov eax, [ecx+0x10]
    c.edx = R32(c.ecx + 0xCu);  // 0065FF53 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0065FF56 push eax
    Push(c, c.edx);  // 0065FF57 push edx
    c.edx = R32(c.ecx + 0x8u);  // 0065FF58 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0065FF5B push ecx
    c.eax = c.esp;  // 0065FF5C mov eax, esp
    W32(c.eax, c.edx);  // 0065FF5E mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0065FF63);  // 0065FF60 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 0065FF63 add esp, 0x0C
    return Ret(c);  // 0065FF66 ret
}

// Scr_StartThread_ent_str_f_f_PIANLUPO (00660090): (ent, body, arguments...) a thread functor (vtable 0x80E518, built by 0x65FA80) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00660090 push 0xFFFFFFFF
    Push(c, 0x3586FBu);  // 00660092 push 0x3586FB
    c.eax = R32(c.fs_base);  // 00660097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066009D push eax
    W32(c.fs_base, c.esp);  // 0066009E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006600A5 push ecx
    Push(c, 0x18u);  // 006600A6 push 0x18
    CallAt(c, R32(0x922928u), 0x006600AE);  // 006600A8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006600AE add esp, 0x04
    W32(c.esp, c.eax);  // 006600B1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 006600B6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 006600BE jz 0x006600E2
        c.ecx = R32(c.esp + 0x34u);  // 006600C0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 006600C4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 006600C8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 006600C9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 006600CD push edx
        Push(c, c.ecx);  // 006600CE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 006600CF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 006600D3 lea edx, [esp+0x34]
        Push(c, c.edx);  // 006600D7 push edx
        Push(c, c.ecx);  // 006600D8 push ecx
        c.ecx = c.eax;  // 006600D9 mov ecx, eax
        CallAt(c, 0x0065FA80, 0x006600E0);  // 006600DB call 0x0065FA80
        goto loc_006600E4;  // 006600E0 jmp 0x006600E4
    }
    c.eax = 0u;  // 006600E2 xor eax, eax
loc_006600E4:
    c.edx = R32(c.esp + 0x14u);  // 006600E4 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 006600E8 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 006600EC push edx
    c.edx = R32(c.esp + 0x20u);  // 006600ED mov edx, [esp+0x20]
    Push(c, c.eax);  // 006600F1 push eax
    c.eax = R32(c.esp + 0x30u);  // 006600F2 mov eax, [esp+0x30]
    Push(c, c.eax);  // 006600F6 push eax
    c.eax = R32(c.esp + 0x24u);  // 006600F7 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 006600FB push ecx
    Push(c, c.edx);  // 006600FC push edx
    Push(c, c.eax);  // 006600FD push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006600FE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0066010C);  // 00660106 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0066010C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00660110 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00660117 add esp, 0x28
    return Ret(c);  // 0066011A ret
}

// Scr_StartThread_ent_str_f_f_PIANLUPO_660120 (00660120): (ent, body, arguments...) a thread functor (vtable 0x80E524, built by 0x65FB80) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_PIANLUPO_660120(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00660120 push 0xFFFFFFFF
    Push(c, 0x3586FBu);  // 00660122 push 0x3586FB
    c.eax = R32(c.fs_base);  // 00660127 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066012D push eax
    W32(c.fs_base, c.esp);  // 0066012E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00660135 push ecx
    Push(c, 0x18u);  // 00660136 push 0x18
    CallAt(c, R32(0x922928u), 0x0066013E);  // 00660138 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0066013E add esp, 0x04
    W32(c.esp, c.eax);  // 00660141 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00660146 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0066014E jz 0x00660172
        c.ecx = R32(c.esp + 0x34u);  // 00660150 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 00660154 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 00660158 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 00660159 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0066015D push edx
        Push(c, c.ecx);  // 0066015E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0066015F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 00660163 lea edx, [esp+0x34]
        Push(c, c.edx);  // 00660167 push edx
        Push(c, c.ecx);  // 00660168 push ecx
        c.ecx = c.eax;  // 00660169 mov ecx, eax
        CallAt(c, 0x0065FB80, 0x00660170);  // 0066016B call 0x0065FB80
        goto loc_00660174;  // 00660170 jmp 0x00660174
    }
    c.eax = 0u;  // 00660172 xor eax, eax
loc_00660174:
    c.edx = R32(c.esp + 0x14u);  // 00660174 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 00660178 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0066017C push edx
    c.edx = R32(c.esp + 0x20u);  // 0066017D mov edx, [esp+0x20]
    Push(c, c.eax);  // 00660181 push eax
    c.eax = R32(c.esp + 0x30u);  // 00660182 mov eax, [esp+0x30]
    Push(c, c.eax);  // 00660186 push eax
    c.eax = R32(c.esp + 0x24u);  // 00660187 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0066018B push ecx
    Push(c, c.edx);  // 0066018C push edx
    Push(c, c.eax);  // 0066018D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0066018E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0066019C);  // 00660196 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0066019C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 006601A0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 006601A7 add esp, 0x28
    return Ret(c);  // 006601AA ret
}

// Scr_StartThread_ent_str_f_f_PIANLUPO_6601B0 (006601B0): (ent, body, arguments...) a thread functor (vtable 0x80E530, built by 0x65FC30) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_PIANLUPO_6601B0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006601B0 push 0xFFFFFFFF
    Push(c, 0x3586FBu);  // 006601B2 push 0x3586FB
    c.eax = R32(c.fs_base);  // 006601B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006601BD push eax
    W32(c.fs_base, c.esp);  // 006601BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006601C5 push ecx
    Push(c, 0x18u);  // 006601C6 push 0x18
    CallAt(c, R32(0x922928u), 0x006601CE);  // 006601C8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006601CE add esp, 0x04
    W32(c.esp, c.eax);  // 006601D1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 006601D6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 006601DE jz 0x00660202
        c.ecx = R32(c.esp + 0x34u);  // 006601E0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 006601E4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 006601E8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 006601E9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 006601ED push edx
        Push(c, c.ecx);  // 006601EE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 006601EF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 006601F3 lea edx, [esp+0x34]
        Push(c, c.edx);  // 006601F7 push edx
        Push(c, c.ecx);  // 006601F8 push ecx
        c.ecx = c.eax;  // 006601F9 mov ecx, eax
        CallAt(c, 0x0065FC30, 0x00660200);  // 006601FB call 0x0065FC30
        goto loc_00660204;  // 00660200 jmp 0x00660204
    }
    c.eax = 0u;  // 00660202 xor eax, eax
loc_00660204:
    c.edx = R32(c.esp + 0x14u);  // 00660204 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 00660208 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0066020C push edx
    c.edx = R32(c.esp + 0x20u);  // 0066020D mov edx, [esp+0x20]
    Push(c, c.eax);  // 00660211 push eax
    c.eax = R32(c.esp + 0x30u);  // 00660212 mov eax, [esp+0x30]
    Push(c, c.eax);  // 00660216 push eax
    c.eax = R32(c.esp + 0x24u);  // 00660217 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0066021B push ecx
    Push(c, c.edx);  // 0066021C push edx
    Push(c, c.eax);  // 0066021D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0066021E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0066022C);  // 00660226 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0066022C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00660230 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00660237 add esp, 0x28
    return Ret(c);  // 0066023A ret
}

// Scr_StartThread_ent_ent_f_f_PIANLUPO (00660240): (ent, body, arguments...) a thread functor (vtable 0x7FFBE4) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_ent_f_f_PROLOGUE, 0x0045A850, of PROLOGUE)
void Scr_StartThread_ent_ent_f_f_PIANLUPO(X86Context& c) {
    Push(c, 0x18u);  // 00660240 push 0x18
    CallAt(c, R32(0x922928u), 0x00660248);  // 00660242 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 00660248 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0066024C add esp, 0x04
    if (c.eax != 0) {  // 00660251 jz 0x00660280
        c.edx = R32(c.esp + 0x14u);  // 00660253 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 00660257 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0066025A mov edx, [esp+0x1C]
        W32(c.eax, 0x7FFBE4u);  // 0066025E mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x8u, c.ecx);  // 00660264 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 00660267 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 00660269 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0066026C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 00660270 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 00660272 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 00660275 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 00660279 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0066027B mov [eax+0x14], edx
        goto loc_00660282;  // 0066027E jmp 0x00660282
    }
    c.eax = 0u;  // 00660280 xor eax, eax
loc_00660282:
    c.edx = R32(c.esp + 0x4u);  // 00660282 mov edx, [esp+0x04]
    Push(c, c.edx);  // 00660286 push edx
    c.edx = R32(c.esp + 0xCu);  // 00660287 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0066028B push eax
    c.eax = R32(c.esp + 0x18u);  // 0066028C mov eax, [esp+0x18]
    Push(c, c.ecx);  // 00660290 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 00660291 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 00660295 push eax
    Push(c, c.ecx);  // 00660296 push ecx
    Push(c, c.edx);  // 00660297 push edx
    CallAt(c, R32(0x92216Cu), 0x0066029E);  // 00660298 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0066029E add esp, 0x18
    return Ret(c);  // 006602A1 ret
}

// Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO (00660320): (ent, body, arguments...) a thread functor (vtable 0x80E53C, built by 0x65FD30) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_ent_hash_str_ent_ent_b_PROLOGUE, 0x0045AA30, of PROLOGUE)
void Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00660320 push 0xFFFFFFFF
    Push(c, 0x3586FBu);  // 00660322 push 0x3586FB
    c.eax = R32(c.fs_base);  // 00660327 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066032D push eax
    W32(c.fs_base, c.esp);  // 0066032E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00660335 push ecx
    Push(c, 0x24u);  // 00660336 push 0x24
    CallAt(c, R32(0x922928u), 0x0066033E);  // 00660338 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0066033E add esp, 0x04
    W32(c.esp, c.eax);  // 00660341 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00660346 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0066034E jz 0x00660381
        c.ecx = R32(c.esp + 0x40u);  // 00660350 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x3Cu);  // 00660354 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 00660358 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 00660359 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 0066035D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0066035E mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 00660362 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 00660363 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 00660367 push edx
        c.edx = R32(c.esp + 0x3Cu);  // 00660368 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0066036C push ecx
        Push(c, c.edx);  // 0066036D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0066036E mov edx, [esp+0x3C]
        c.ecx = c.esp + 0x40u;  // 00660372 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 00660376 push ecx
        Push(c, c.edx);  // 00660377 push edx
        c.ecx = c.eax;  // 00660378 mov ecx, eax
        CallAt(c, 0x0065FD30, 0x0066037F);  // 0066037A call 0x0065FD30
        goto loc_00660383;  // 0066037F jmp 0x00660383
    }
    c.eax = 0u;  // 00660381 xor eax, eax
loc_00660383:
    c.ecx = R32(c.esp + 0x14u);  // 00660383 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 00660387 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0066038B push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0066038C mov ecx, [esp+0x20]
    Push(c, c.eax);  // 00660390 push eax
    c.eax = R32(c.esp + 0x28u);  // 00660391 mov eax, [esp+0x28]
    Push(c, c.edx);  // 00660395 push edx
    c.edx = R32(c.esp + 0x24u);  // 00660396 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0066039A push eax
    Push(c, c.ecx);  // 0066039B push ecx
    Push(c, c.edx);  // 0066039C push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0066039D mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x006603AB);  // 006603A5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 006603AB mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 006603AF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 006603B6 add esp, 0x28
    return Ret(c);  // 006603B9 ret
}

// Scr_StartThread_ent_str_f_f_PIANLUPO_6603C0 (006603C0): (ent, body, arguments...) a thread functor (vtable 0x80E548, built by 0x65FE50) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_PIANLUPO_6603C0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006603C0 push 0xFFFFFFFF
    Push(c, 0x3586FBu);  // 006603C2 push 0x3586FB
    c.eax = R32(c.fs_base);  // 006603C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006603CD push eax
    W32(c.fs_base, c.esp);  // 006603CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006603D5 push ecx
    Push(c, 0x18u);  // 006603D6 push 0x18
    CallAt(c, R32(0x922928u), 0x006603DE);  // 006603D8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006603DE add esp, 0x04
    W32(c.esp, c.eax);  // 006603E1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 006603E6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 006603EE jz 0x00660412
        c.ecx = R32(c.esp + 0x34u);  // 006603F0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 006603F4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 006603F8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 006603F9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 006603FD push edx
        Push(c, c.ecx);  // 006603FE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 006603FF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 00660403 lea edx, [esp+0x34]
        Push(c, c.edx);  // 00660407 push edx
        Push(c, c.ecx);  // 00660408 push ecx
        c.ecx = c.eax;  // 00660409 mov ecx, eax
        CallAt(c, 0x0065FE50, 0x00660410);  // 0066040B call 0x0065FE50
        goto loc_00660414;  // 00660410 jmp 0x00660414
    }
    c.eax = 0u;  // 00660412 xor eax, eax
loc_00660414:
    c.edx = R32(c.esp + 0x14u);  // 00660414 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 00660418 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0066041C push edx
    c.edx = R32(c.esp + 0x20u);  // 0066041D mov edx, [esp+0x20]
    Push(c, c.eax);  // 00660421 push eax
    c.eax = R32(c.esp + 0x30u);  // 00660422 mov eax, [esp+0x30]
    Push(c, c.eax);  // 00660426 push eax
    c.eax = R32(c.esp + 0x24u);  // 00660427 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0066042B push ecx
    Push(c, c.edx);  // 0066042C push edx
    Push(c, c.eax);  // 0066042D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0066042E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0066043C);  // 00660436 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0066043C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00660440 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00660447 add esp, 0x28
    return Ret(c);  // 0066044A ret
}

// Scr_StartThread_ent_ent_ent_PIANLUPO (00660450): (ent, body, arguments...) a thread functor (vtable 0x80E554) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_ent_ent_PROLOGUE, 0x0045A620, of PROLOGUE)
void Scr_StartThread_ent_ent_ent_PIANLUPO(X86Context& c) {
    Push(c, 0x14u);  // 00660450 push 0x14
    CallAt(c, R32(0x922928u), 0x00660458);  // 00660452 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 00660458 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0066045C add esp, 0x04
    if (c.eax != 0) {  // 00660461 jz 0x00660487
        c.edx = R32(c.esp + 0x14u);  // 00660463 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 00660467 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0066046A mov edx, [esp+0x1C]
        W32(c.eax, 0x80E554u);  // 0066046E mov dword ptr [eax], 0x80E554
        W32(c.eax + 0x8u, c.ecx);  // 00660474 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 00660477 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 00660479 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0066047C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 00660480 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 00660482 mov [eax+0x10], edx
        goto loc_00660489;  // 00660485 jmp 0x00660489
    }
    c.eax = 0u;  // 00660487 xor eax, eax
loc_00660489:
    c.edx = R32(c.esp + 0x4u);  // 00660489 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0066048D push edx
    c.edx = R32(c.esp + 0xCu);  // 0066048E mov edx, [esp+0x0C]
    Push(c, c.eax);  // 00660492 push eax
    c.eax = R32(c.esp + 0x18u);  // 00660493 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 00660497 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 00660498 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0066049C push eax
    Push(c, c.ecx);  // 0066049D push ecx
    Push(c, c.edx);  // 0066049E push edx
    CallAt(c, R32(0x92216Cu), 0x006604A5);  // 0066049F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006604A5 add esp, 0x18
    return Ret(c);  // 006604A8 ret
}

// Scr_StartThread_ent_ent_ent_PIANLUPO_6604B0 (006604B0): (ent, body, arguments...) a thread functor (vtable 0x80E560) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_ent_ent_PROLOGUE, 0x0045A620, of PROLOGUE)
void Scr_StartThread_ent_ent_ent_PIANLUPO_6604B0(X86Context& c) {
    Push(c, 0x14u);  // 006604B0 push 0x14
    CallAt(c, R32(0x922928u), 0x006604B8);  // 006604B2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 006604B8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 006604BC add esp, 0x04
    if (c.eax != 0) {  // 006604C1 jz 0x006604E7
        c.edx = R32(c.esp + 0x14u);  // 006604C3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 006604C7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 006604CA mov edx, [esp+0x1C]
        W32(c.eax, 0x80E560u);  // 006604CE mov dword ptr [eax], 0x80E560
        W32(c.eax + 0x8u, c.ecx);  // 006604D4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 006604D7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 006604D9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 006604DC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 006604E0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 006604E2 mov [eax+0x10], edx
        goto loc_006604E9;  // 006604E5 jmp 0x006604E9
    }
    c.eax = 0u;  // 006604E7 xor eax, eax
loc_006604E9:
    c.edx = R32(c.esp + 0x4u);  // 006604E9 mov edx, [esp+0x04]
    Push(c, c.edx);  // 006604ED push edx
    c.edx = R32(c.esp + 0xCu);  // 006604EE mov edx, [esp+0x0C]
    Push(c, c.eax);  // 006604F2 push eax
    c.eax = R32(c.esp + 0x18u);  // 006604F3 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 006604F7 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 006604F8 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 006604FC push eax
    Push(c, c.ecx);  // 006604FD push ecx
    Push(c, c.edx);  // 006604FE push edx
    CallAt(c, R32(0x92216Cu), 0x00660505);  // 006604FF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00660505 add esp, 0x18
    return Ret(c);  // 00660508 ret
}

// BroLvl_pianlupo_Return2 (00660650): returns 2 (the same code as BroLvl_prologue_Return2, 0x0045BD90, of PROLOGUE)
void BroLvl_pianlupo_Return2(X86Context& c) {
    c.eax = 0x2u;  // 00660650 mov eax, 0x02
    return Ret(c);  // 00660655 ret
}

// BroLvl_pianlupo_DeletingDtor7F48C4 (00660660): (ecx object, flags; ret 4) its vtable set back to 0x7F48C4 (0x65FA70) and the object freed (Scr_Free) when flags bit 0 is set; returns the object (the same code as BroLvl_prologue_DeletingDtor7F48C4, 0x0045BDA0, of PROLOGUE)
void BroLvl_pianlupo_DeletingDtor7F48C4(X86Context& c) {
    Push(c, c.esi);  // 00660660 push esi
    c.esi = c.ecx;  // 00660661 mov esi, ecx
    CallAt(c, 0x0065FA70, 0x00660668);  // 00660663 call 0x0065FA70
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0066066D jz 0x00660678
        Push(c, c.esi);  // 0066066F push esi
        CallAt(c, 0x002F5E10, 0x00660675);  // 00660670 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00660675 add esp, 0x04
    }
    c.eax = c.esi;  // 00660678 mov eax, esi
    c.esi = Pop(c);  // 0066067A pop esi
    return Ret(c, 0x4);  // 0066067B ret 0x04
}

// AeThreadFunctor_PIANLUPO_DeletingDtor (00660680): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_PIANLUPO_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 00660680 push esi
    c.esi = c.ecx;  // 00660681 mov esi, ecx
    CallAt(c, 0x006606A0, 0x00660688);  // 00660683 call 0x006606A0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0066068D jz 0x00660699
        Push(c, c.esi);  // 0066068F push esi
        CallAt(c, R32(0x92292Cu), 0x00660696);  // 00660690 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 00660696 add esp, 0x04
    }
    c.eax = c.esi;  // 00660699 mov eax, esi
    c.esi = Pop(c);  // 0066069B pop esi
    return Ret(c, 0x4);  // 0066069C ret 0x04
}

// AeThreadFunctor_PIANLUPO_Dtor (006606A0): (ecx functor) its script strings at +0x10 and +0xC released (ScriptString_Release) and its vtable set to 0x7F48D4 (an SEH frame) (the same code as AeThreadFunctor_PROLOGUE_Dtor, 0x0045BF10, of PROLOGUE)
void AeThreadFunctor_PIANLUPO_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006606A0 push 0xFFFFFFFF
    Push(c, 0x358763u);  // 006606A2 push 0x358763
    c.eax = R32(c.fs_base);  // 006606A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006606AD push eax
    W32(c.fs_base, c.esp);  // 006606AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006606B5 push ecx
    Push(c, c.esi);  // 006606B6 push esi
    c.esi = c.ecx;  // 006606B7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 006606B9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x10u;  // 006606BD lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0x1u);  // 006606C0 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x006606CD);  // 006606C8 call 0x0011D640
    c.ecx = c.esi + 0xCu;  // 006606CD lea ecx, [esi+0x0C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 006606D0 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x006606DA);  // 006606D5 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006606DA mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 006606DE mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 006606E4 pop esi
    W32(c.fs_base, c.ecx);  // 006606E5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006606EC add esp, 0x10
    return Ret(c);  // 006606EF ret
}

// AeThreadFunctor_PIANLUPO_DeletingDtor_6606F0 (006606F0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_PIANLUPO_DeletingDtor_6606F0(X86Context& c) {
    Push(c, c.esi);  // 006606F0 push esi
    c.esi = c.ecx;  // 006606F1 mov esi, ecx
    CallAt(c, 0x00660710, 0x006606F8);  // 006606F3 call 0x00660710
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 006606FD jz 0x00660709
        Push(c, c.esi);  // 006606FF push esi
        CallAt(c, R32(0x92292Cu), 0x00660706);  // 00660700 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 00660706 add esp, 0x04
    }
    c.eax = c.esi;  // 00660709 mov eax, esi
    c.esi = Pop(c);  // 0066070B pop esi
    return Ret(c, 0x4);  // 0066070C ret 0x04
}

// BroLvl_pianlupo_Dtor_String10 (00660710): (ecx object) the script string at +0x10 released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_String10, 0x0045C060, of PROLOGUE)
void BroLvl_pianlupo_Dtor_String10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00660710 push 0xFFFFFFFF
    Push(c, 0x358808u);  // 00660712 push 0x358808
    c.eax = R32(c.fs_base);  // 00660717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066071D push eax
    W32(c.fs_base, c.esp);  // 0066071E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00660725 push ecx
    Push(c, c.esi);  // 00660726 push esi
    c.esi = c.ecx;  // 00660727 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00660729 mov [esp+0x04], esi
    c.ecx = c.esi + 0x10u;  // 0066072D lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0x0u);  // 00660730 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0066073D);  // 00660738 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0066073D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 00660741 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 00660747 pop esi
    W32(c.fs_base, c.ecx);  // 00660748 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0066074F add esp, 0x10
    return Ret(c);  // 00660752 ret
}

// AeThreadFunctor_PIANLUPO_DeletingDtor_660760 (00660760): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_PIANLUPO_DeletingDtor_660760(X86Context& c) {
    Push(c, c.esi);  // 00660760 push esi
    c.esi = c.ecx;  // 00660761 mov esi, ecx
    CallAt(c, 0x00660780, 0x00660768);  // 00660763 call 0x00660780
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0066076D jz 0x00660779
        Push(c, c.esi);  // 0066076F push esi
        CallAt(c, R32(0x92292Cu), 0x00660776);  // 00660770 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 00660776 add esp, 0x04
    }
    c.eax = c.esi;  // 00660779 mov eax, esi
    c.esi = Pop(c);  // 0066077B pop esi
    return Ret(c, 0x4);  // 0066077C ret 0x04
}

// AeThreadFunctor_PIANLUPO_DeletingDtor_6607D0 (006607D0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_PIANLUPO_DeletingDtor_6607D0(X86Context& c) {
    Push(c, c.esi);  // 006607D0 push esi
    c.esi = c.ecx;  // 006607D1 mov esi, ecx
    CallAt(c, 0x006607F0, 0x006607D8);  // 006607D3 call 0x006607F0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 006607DD jz 0x006607E9
        Push(c, c.esi);  // 006607DF push esi
        CallAt(c, R32(0x92292Cu), 0x006607E6);  // 006607E0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 006607E6 add esp, 0x04
    }
    c.eax = c.esi;  // 006607E9 mov eax, esi
    c.esi = Pop(c);  // 006607EB pop esi
    return Ret(c, 0x4);  // 006607EC ret 0x04
}

// AeThreadFunctor_PIANLUPO_DeletingDtor_660840 (00660840): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_PIANLUPO_DeletingDtor_660840(X86Context& c) {
    Push(c, c.esi);  // 00660840 push esi
    c.esi = c.ecx;  // 00660841 mov esi, ecx
    CallAt(c, 0x00660860, 0x00660848);  // 00660843 call 0x00660860
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0066084D jz 0x00660859
        Push(c, c.esi);  // 0066084F push esi
        CallAt(c, R32(0x92292Cu), 0x00660856);  // 00660850 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 00660856 add esp, 0x04
    }
    c.eax = c.esi;  // 00660859 mov eax, esi
    c.esi = Pop(c);  // 0066085B pop esi
    return Ret(c, 0x4);  // 0066085C ret 0x04
}

// AeThreadFunctor_PIANLUPO_DeletingDtor_6608B0 (006608B0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_PIANLUPO_DeletingDtor_6608B0(X86Context& c) {
    Push(c, c.esi);  // 006608B0 push esi
    c.esi = c.ecx;  // 006608B1 mov esi, ecx
    CallAt(c, 0x006608D0, 0x006608B8);  // 006608B3 call 0x006608D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 006608BD jz 0x006608C9
        Push(c, c.esi);  // 006608BF push esi
        CallAt(c, R32(0x92292Cu), 0x006608C6);  // 006608C0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 006608C6 add esp, 0x04
    }
    c.eax = c.esi;  // 006608C9 mov eax, esi
    c.esi = Pop(c);  // 006608CB pop esi
    return Ret(c, 0x4);  // 006608CC ret 0x04
}

// BroLvl_pianlupo_SetVtable7F48D4 (006608D0): (ecx object) its vtable set to 0x7F48D4 (the same code as BroLvl_prologue_SetVtable7F48C4, 0x00458FC0, of PROLOGUE)
void BroLvl_pianlupo_SetVtable7F48D4(X86Context& c) {
    W32(c.ecx, 0x7F48D4u);  // 006608D0 mov dword ptr [ecx], 0x7F48D4
    return Ret(c);  // 006608D6 ret
}

// BroLvl_pianlupo_KeyTable_SetArrayCopy (006608E0): (ecx table; key, src; ret 8) a new 12-byte array (Scr_Alloc 0xC, zeroed, 0x52D4A0 from src; 0 when none could be had) put under key (ScriptKeyTable_Set) (an SEH frame) (the same code as BroLvl_prologue_KeyTable_SetArrayCopy, 0x0045CBA0, of PROLOGUE)
void BroLvl_pianlupo_KeyTable_SetArrayCopy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006608E0 push 0xFFFFFFFF
    Push(c, 0x35877Bu);  // 006608E2 push 0x35877B
    c.eax = R32(c.fs_base);  // 006608E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006608ED push eax
    W32(c.fs_base, c.esp);  // 006608EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006608F5 push ecx
    Push(c, c.esi);  // 006608F6 push esi
    Push(c, c.edi);  // 006608F7 push edi
    Push(c, 0x4u);  // 006608F8 push 0x04
    Push(c, 0xCu);  // 006608FA push 0x0C
    c.edi = c.ecx;  // 006608FC mov edi, ecx
    CallAt(c, 0x002FB3D0, 0x00660903);  // 006608FE call 0x002FB3D0
    c.esi = c.eax;  // 00660903 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00660905 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 00660908 mov [esp+0x08], esi
    c.eax = 0u;  // 0066090C xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x14u, 0x1u);  // 00660910 mov dword ptr [esp+0x14], 0x01
    if (ua != ub) {  // 00660918 jz 0x00660930
        W32(c.esi, c.eax);  // 0066091A mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 0066091C mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 0066091F mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x20u);  // 00660922 mov eax, [esp+0x20]
        Push(c, c.eax);  // 00660926 push eax
        c.ecx = c.esi;  // 00660927 mov ecx, esi
        CallAt(c, 0x0052D4A0, 0x0066092E);  // 00660929 call 0x0052D4A0
        goto loc_00660932;  // 0066092E jmp 0x00660932
    }
    c.esi = 0u;  // 00660930 xor esi, esi
loc_00660932:
    c.ecx = R32(c.esp + 0x1Cu);  // 00660932 mov ecx, [esp+0x1C]
    Push(c, c.esi);  // 00660936 push esi
    Push(c, c.ecx);  // 00660937 push ecx
    c.ecx = c.edi;  // 00660938 mov ecx, edi
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0066093A mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011EA10, 0x00660947);  // 00660942 call 0x0011EA10
    c.ecx = R32(c.esp + 0xCu);  // 00660947 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0066094B pop edi
    c.esi = Pop(c);  // 0066094C pop esi
    W32(c.fs_base, c.ecx);  // 0066094D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00660954 add esp, 0x10
    return Ret(c, 0x8);  // 00660957 ret 0x08
}

// BroLvl_pianlupo_KeyTable_GetArrayOrAdd (00660960): (ecx table; key; ret 4) the word ScriptKeyTable_Find gives for key; when it has none, an empty array put under key first (0x6608E0) (an SEH frame) (the same code as BroLvl_prologue_KeyTable_GetArrayOrAdd, 0x0045CC20, of PROLOGUE)
void BroLvl_pianlupo_KeyTable_GetArrayOrAdd(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00660960 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00660966 push 0xFFFFFFFF
    Push(c, 0x358798u);  // 00660968 push 0x358798
    Push(c, c.eax);  // 0066096D push eax
    W32(c.fs_base, c.esp);  // 0066096E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00660975 sub esp, 0x0C
    Push(c, c.esi);  // 00660978 push esi
    Push(c, c.edi);  // 00660979 push edi
    c.edi = R32(c.esp + 0x24u);  // 0066097A mov edi, [esp+0x24]
    Push(c, c.edi);  // 0066097E push edi
    c.esi = c.ecx;  // 0066097F mov esi, ecx
    CallAt(c, 0x0011DB70, 0x00660986);  // 00660981 call 0x0011DB70
    c.ecx = 0u;  // 00660986 xor ecx, ecx
    if (c.eax == c.ecx) {  // 0066098A jnz 0x006609A9
        W32(c.esp + 0x8u, c.ecx);  // 0066098C mov [esp+0x08], ecx
        W32(c.esp + 0xCu, c.ecx);  // 00660990 mov [esp+0x0C], ecx
        W32(c.esp + 0x10u, c.ecx);  // 00660994 mov [esp+0x10], ecx
        c.eax = c.esp + 0x8u;  // 00660998 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0066099C push eax
        W32(c.esp + 0x20u, c.ecx);  // 0066099D mov [esp+0x20], ecx
        Push(c, c.edi);  // 006609A1 push edi
        c.ecx = c.esi;  // 006609A2 mov ecx, esi
        CallAt(c, 0x006608E0, 0x006609A9);  // 006609A4 call 0x006608E0
    }
    c.ecx = R32(c.esp + 0x14u);  // 006609A9 mov ecx, [esp+0x14]
    c.eax = R32(c.eax);  // 006609AD mov eax, [eax]
    c.edi = Pop(c);  // 006609AF pop edi
    c.esi = Pop(c);  // 006609B0 pop esi
    W32(c.fs_base, c.ecx);  // 006609B1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 006609B8 add esp, 0x18
    return Ret(c, 0x4);  // 006609BB ret 0x04
}

// BroLvl_pianlupo_NewArrayCopy_52D4A0 (00660A50): (src) a new 12-byte array in script memory (Scr_Alloc 0xC, align 4) zeroed and filled from src by DynArray_Assign4_PROLOGUE (an SEH frame); returns it, or 0 (the same code as BroLvl_prologue_NewArrayCopy_45C270, 0x0045CFD0, of PROLOGUE)
void BroLvl_pianlupo_NewArrayCopy_52D4A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00660A50 push 0xFFFFFFFF
    Push(c, 0x35877Bu);  // 00660A52 push 0x35877B
    c.eax = R32(c.fs_base);  // 00660A57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00660A5D push eax
    W32(c.fs_base, c.esp);  // 00660A5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00660A65 push ecx
    Push(c, c.esi);  // 00660A66 push esi
    Push(c, 0x4u);  // 00660A67 push 0x04
    Push(c, 0xCu);  // 00660A69 push 0x0C
    CallAt(c, 0x002FB3D0, 0x00660A70);  // 00660A6B call 0x002FB3D0
    c.esi = c.eax;  // 00660A70 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00660A72 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 00660A75 mov [esp+0x04], esi
    c.eax = 0u;  // 00660A79 xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x10u, 0x1u);  // 00660A7D mov dword ptr [esp+0x10], 0x01
    if (ua != ub) {  // 00660A85 jz 0x00660A9D
        W32(c.esi, c.eax);  // 00660A87 mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 00660A89 mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 00660A8C mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x18u);  // 00660A8F mov eax, [esp+0x18]
        Push(c, c.eax);  // 00660A93 push eax
        c.ecx = c.esi;  // 00660A94 mov ecx, esi
        CallAt(c, 0x0052D4A0, 0x00660A9B);  // 00660A96 call 0x0052D4A0
        c.eax = c.esi;  // 00660A9B mov eax, esi
    }
    c.ecx = R32(c.esp + 0x8u);  // 00660A9D mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 00660AA1 pop esi
    W32(c.fs_base, c.ecx);  // 00660AA2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00660AA9 add esp, 0x10
    return Ret(c);  // 00660AAC ret
}

// AeThreadFunctor_PIANLUPO_DeletingDtor_660D50 (00660D50): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_PIANLUPO_DeletingDtor_660D50(X86Context& c) {
    Push(c, c.esi);  // 00660D50 push esi
    c.esi = c.ecx;  // 00660D51 mov esi, ecx
    CallAt(c, 0x00660D70, 0x00660D58);  // 00660D53 call 0x00660D70
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00660D5D jz 0x00660D69
        Push(c, c.esi);  // 00660D5F push esi
        CallAt(c, R32(0x92292Cu), 0x00660D66);  // 00660D60 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 00660D66 add esp, 0x04
    }
    c.eax = c.esi;  // 00660D69 mov eax, esi
    c.esi = Pop(c);  // 00660D6B pop esi
    return Ret(c, 0x4);  // 00660D6C ret 0x04
}

// AeThreadFunctor_PIANLUPO_Dtor_6 (00660D70): (ecx functor) its block at +0xC freed (Scr_Free) and its vtable set to 0x7F48D4 (an SEH frame) (the same code as AeThreadFunctor_PROLOGUE_Dtor_6, 0x0045E3E0, of PROLOGUE)
void AeThreadFunctor_PIANLUPO_Dtor_6(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00660D70 push 0xFFFFFFFF
    Push(c, 0x358808u);  // 00660D72 push 0x358808
    c.eax = R32(c.fs_base);  // 00660D77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00660D7D push eax
    W32(c.fs_base, c.esp);  // 00660D7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00660D85 push ecx
    Push(c, c.esi);  // 00660D86 push esi
    c.esi = c.ecx;  // 00660D87 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00660D89 mov [esp+0x04], esi
    c.eax = R32(c.esi + 0xCu);  // 00660D8D mov eax, [esi+0x0C]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 00660D92 mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 00660D9A jz 0x00660DA5
        Push(c, c.eax);  // 00660D9C push eax
        CallAt(c, 0x002F5E10, 0x00660DA2);  // 00660D9D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00660DA2 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 00660DA5 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 00660DA9 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 00660DAF pop esi
    W32(c.fs_base, c.ecx);  // 00660DB0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00660DB7 add esp, 0x10
    return Ret(c);  // 00660DBA ret
}

// AeThreadFunctor_PIANLUPO_DeletingDtor_660DC0 (00660DC0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_PIANLUPO_DeletingDtor_660DC0(X86Context& c) {
    Push(c, c.esi);  // 00660DC0 push esi
    c.esi = c.ecx;  // 00660DC1 mov esi, ecx
    CallAt(c, 0x00660DE0, 0x00660DC8);  // 00660DC3 call 0x00660DE0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00660DCD jz 0x00660DD9
        Push(c, c.esi);  // 00660DCF push esi
        CallAt(c, R32(0x92292Cu), 0x00660DD6);  // 00660DD0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 00660DD6 add esp, 0x04
    }
    c.eax = c.esi;  // 00660DD9 mov eax, esi
    c.esi = Pop(c);  // 00660DDB pop esi
    return Ret(c, 0x4);  // 00660DDC ret 0x04
}

// StaticHashMap_921F1C_CreateOrDestroy_PIANLUPO (00660FA0): (byte destroy) with destroy 0 and no map at [0x00921F1C] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921F14] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921F1C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F1C_CreateOrDestroy_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00660FA0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00660FA6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00660FAA push 0xFFFFFFFF
    Push(c, 0x35884Bu);  // 00660FAC push 0x35884B
    Push(c, c.eax);  // 00660FB1 push eax
    c.eax = R32(0x921F1Cu);  // 00660FB2 mov eax, [0x00921F1C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00660FB9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00660FC0 push esi
    if (ua == 0) {  // 00660FC1 jnz 0x0066100E
        if ((c.ecx & 0xFF) != 0) goto loc_00661038;  // 00660FC5 jnz 0x00661038
        Push(c, 0x4u);  // 00660FC7 push 0x04
        Push(c, 0x28u);  // 00660FC9 push 0x28
        CallAt(c, 0x002FB3D0, 0x00660FD0);  // 00660FCB call 0x002FB3D0
        c.esi = c.eax;  // 00660FD0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00660FD2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00660FD5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00660FDB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00660FE3 jz 0x00661001
            c.eax = c.esp + 0x14u;  // 00660FE5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00660FE9 push eax
            c.ecx = c.esp + 0x18u;  // 00660FEA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00660FEE push ecx
            c.ecx = c.esi;  // 00660FEF mov ecx, esi
            CallAt(c, 0x00461FE0, 0x00660FF6);  // 00660FF1 call 0x00461FE0
            c.ecx = R32(0x921F14u);  // 00660FF6 mov ecx, [0x00921F14]
            c.eax = c.esi;  // 00660FFC mov eax, esi
            c.ecx = c.ecx + 1u;  // 00660FFE inc ecx
            goto loc_0066102D;  // 00660FFF jmp 0x0066102D
        }
        c.ecx = R32(0x921F14u);  // 00661001 mov ecx, [0x00921F14]
        c.esi = 0u;  // 00661007 xor esi, esi
        c.eax = c.esi;  // 00661009 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0066100B inc ecx
        goto loc_0066102D;  // 0066100C jmp 0x0066102D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00661038;  // 00661010 jz 0x00661038
    c.ecx = c.eax;  // 00661012 mov ecx, eax
    c.esi = c.eax;  // 00661014 mov esi, eax
    CallAt(c, 0x00461DB0, 0x0066101B);  // 00661016 call 0x00461DB0
    Push(c, c.esi);  // 0066101B push esi
    CallAt(c, 0x002F5E10, 0x00661021);  // 0066101C call 0x002F5E10
    c.ecx = R32(0x921F14u);  // 00661021 mov ecx, [0x00921F14]
    c.esp = c.esp + 0x4u;  // 00661027 add esp, 0x04
    c.eax = 0u;  // 0066102A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0066102C dec ecx
loc_0066102D:
    W32(0x921F1Cu, c.eax);  // 0066102D mov [0x00921F1C], eax
    W32(0x921F14u, c.ecx);  // 00661032 mov [0x00921F14], ecx
loc_00661038:
    c.ecx = R32(c.esp + 0x4u);  // 00661038 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0066103C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00661043 pop esi
    c.esp = c.esp + 0xCu;  // 00661044 add esp, 0x0C
    return Ret(c);  // 00661047 ret
}

// StaticHashMap_921F20_CreateOrDestroy_PIANLUPO (00661050): (byte destroy) with destroy 0 and no map at [0x00921F20] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921F14] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00921F20] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F20_CreateOrDestroy_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00661050 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00661056 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0066105A push 0xFFFFFFFF
    Push(c, 0x35884Bu);  // 0066105C push 0x35884B
    Push(c, c.eax);  // 00661061 push eax
    c.eax = R32(0x921F20u);  // 00661062 mov eax, [0x00921F20]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00661069 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00661070 push esi
    if (ua == 0) {  // 00661071 jnz 0x006610BE
        if ((c.ecx & 0xFF) != 0) goto loc_006610E8;  // 00661075 jnz 0x006610E8
        Push(c, 0x4u);  // 00661077 push 0x04
        Push(c, 0x28u);  // 00661079 push 0x28
        CallAt(c, 0x002FB3D0, 0x00661080);  // 0066107B call 0x002FB3D0
        c.esi = c.eax;  // 00661080 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00661082 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00661085 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0066108B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00661093 jz 0x006610B1
            c.eax = c.esp + 0x14u;  // 00661095 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00661099 push eax
            c.ecx = c.esp + 0x18u;  // 0066109A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0066109E push ecx
            c.ecx = c.esi;  // 0066109F mov ecx, esi
            CallAt(c, 0x00462060, 0x006610A6);  // 006610A1 call 0x00462060
            c.ecx = R32(0x921F14u);  // 006610A6 mov ecx, [0x00921F14]
            c.eax = c.esi;  // 006610AC mov eax, esi
            c.ecx = c.ecx + 1u;  // 006610AE inc ecx
            goto loc_006610DD;  // 006610AF jmp 0x006610DD
        }
        c.ecx = R32(0x921F14u);  // 006610B1 mov ecx, [0x00921F14]
        c.esi = 0u;  // 006610B7 xor esi, esi
        c.eax = c.esi;  // 006610B9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006610BB inc ecx
        goto loc_006610DD;  // 006610BC jmp 0x006610DD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006610E8;  // 006610C0 jz 0x006610E8
    c.ecx = c.eax;  // 006610C2 mov ecx, eax
    c.esi = c.eax;  // 006610C4 mov esi, eax
    CallAt(c, 0x00461E20, 0x006610CB);  // 006610C6 call 0x00461E20
    Push(c, c.esi);  // 006610CB push esi
    CallAt(c, 0x002F5E10, 0x006610D1);  // 006610CC call 0x002F5E10
    c.ecx = R32(0x921F14u);  // 006610D1 mov ecx, [0x00921F14]
    c.esp = c.esp + 0x4u;  // 006610D7 add esp, 0x04
    c.eax = 0u;  // 006610DA xor eax, eax
    c.ecx = c.ecx - 1u;  // 006610DC dec ecx
loc_006610DD:
    W32(0x921F20u, c.eax);  // 006610DD mov [0x00921F20], eax
    W32(0x921F14u, c.ecx);  // 006610E2 mov [0x00921F14], ecx
loc_006610E8:
    c.ecx = R32(c.esp + 0x4u);  // 006610E8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006610EC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006610F3 pop esi
    c.esp = c.esp + 0xCu;  // 006610F4 add esp, 0x0C
    return Ret(c);  // 006610F7 ret
}

// StaticHashMap_921F24_CreateOrDestroy_PIANLUPO (00661100): (byte destroy) with destroy 0 and no map at [0x00921F24] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921F14] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00921F24] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F24_CreateOrDestroy_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00661100 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00661106 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0066110A push 0xFFFFFFFF
    Push(c, 0x35884Bu);  // 0066110C push 0x35884B
    Push(c, c.eax);  // 00661111 push eax
    c.eax = R32(0x921F24u);  // 00661112 mov eax, [0x00921F24]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00661119 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00661120 push esi
    if (ua == 0) {  // 00661121 jnz 0x0066116E
        if ((c.ecx & 0xFF) != 0) goto loc_00661198;  // 00661125 jnz 0x00661198
        Push(c, 0x4u);  // 00661127 push 0x04
        Push(c, 0x28u);  // 00661129 push 0x28
        CallAt(c, 0x002FB3D0, 0x00661130);  // 0066112B call 0x002FB3D0
        c.esi = c.eax;  // 00661130 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00661132 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00661135 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0066113B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00661143 jz 0x00661161
            c.eax = c.esp + 0x14u;  // 00661145 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00661149 push eax
            c.ecx = c.esp + 0x18u;  // 0066114A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0066114E push ecx
            c.ecx = c.esi;  // 0066114F mov ecx, esi
            CallAt(c, 0x004620E0, 0x00661156);  // 00661151 call 0x004620E0
            c.ecx = R32(0x921F14u);  // 00661156 mov ecx, [0x00921F14]
            c.eax = c.esi;  // 0066115C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0066115E inc ecx
            goto loc_0066118D;  // 0066115F jmp 0x0066118D
        }
        c.ecx = R32(0x921F14u);  // 00661161 mov ecx, [0x00921F14]
        c.esi = 0u;  // 00661167 xor esi, esi
        c.eax = c.esi;  // 00661169 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0066116B inc ecx
        goto loc_0066118D;  // 0066116C jmp 0x0066118D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00661198;  // 00661170 jz 0x00661198
    c.ecx = c.eax;  // 00661172 mov ecx, eax
    c.esi = c.eax;  // 00661174 mov esi, eax
    CallAt(c, 0x00461E90, 0x0066117B);  // 00661176 call 0x00461E90
    Push(c, c.esi);  // 0066117B push esi
    CallAt(c, 0x002F5E10, 0x00661181);  // 0066117C call 0x002F5E10
    c.ecx = R32(0x921F14u);  // 00661181 mov ecx, [0x00921F14]
    c.esp = c.esp + 0x4u;  // 00661187 add esp, 0x04
    c.eax = 0u;  // 0066118A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0066118C dec ecx
loc_0066118D:
    W32(0x921F24u, c.eax);  // 0066118D mov [0x00921F24], eax
    W32(0x921F14u, c.ecx);  // 00661192 mov [0x00921F14], ecx
loc_00661198:
    c.ecx = R32(c.esp + 0x4u);  // 00661198 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0066119C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006611A3 pop esi
    c.esp = c.esp + 0xCu;  // 006611A4 add esp, 0x0C
    return Ret(c);  // 006611A7 ret
}

// StaticHashMap_921F28_CreateOrDestroy_PIANLUPO (006611B0): (byte destroy) with destroy 0 and no map at [0x00921F28] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462160) and stored there, the live count [0x921F14] raised; with destroy set and a map there: it is destroyed (0x461F00), freed (0x2F5E10), [0x00921F28] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F28_CreateOrDestroy_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006611B0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 006611B6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 006611BA push 0xFFFFFFFF
    Push(c, 0x35884Bu);  // 006611BC push 0x35884B
    Push(c, c.eax);  // 006611C1 push eax
    c.eax = R32(0x921F28u);  // 006611C2 mov eax, [0x00921F28]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006611C9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006611D0 push esi
    if (ua == 0) {  // 006611D1 jnz 0x0066121E
        if ((c.ecx & 0xFF) != 0) goto loc_00661248;  // 006611D5 jnz 0x00661248
        Push(c, 0x4u);  // 006611D7 push 0x04
        Push(c, 0x28u);  // 006611D9 push 0x28
        CallAt(c, 0x002FB3D0, 0x006611E0);  // 006611DB call 0x002FB3D0
        c.esi = c.eax;  // 006611E0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006611E2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006611E5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006611EB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006611F3 jz 0x00661211
            c.eax = c.esp + 0x14u;  // 006611F5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006611F9 push eax
            c.ecx = c.esp + 0x18u;  // 006611FA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006611FE push ecx
            c.ecx = c.esi;  // 006611FF mov ecx, esi
            CallAt(c, 0x00462160, 0x00661206);  // 00661201 call 0x00462160
            c.ecx = R32(0x921F14u);  // 00661206 mov ecx, [0x00921F14]
            c.eax = c.esi;  // 0066120C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0066120E inc ecx
            goto loc_0066123D;  // 0066120F jmp 0x0066123D
        }
        c.ecx = R32(0x921F14u);  // 00661211 mov ecx, [0x00921F14]
        c.esi = 0u;  // 00661217 xor esi, esi
        c.eax = c.esi;  // 00661219 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0066121B inc ecx
        goto loc_0066123D;  // 0066121C jmp 0x0066123D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00661248;  // 00661220 jz 0x00661248
    c.ecx = c.eax;  // 00661222 mov ecx, eax
    c.esi = c.eax;  // 00661224 mov esi, eax
    CallAt(c, 0x00461F00, 0x0066122B);  // 00661226 call 0x00461F00
    Push(c, c.esi);  // 0066122B push esi
    CallAt(c, 0x002F5E10, 0x00661231);  // 0066122C call 0x002F5E10
    c.ecx = R32(0x921F14u);  // 00661231 mov ecx, [0x00921F14]
    c.esp = c.esp + 0x4u;  // 00661237 add esp, 0x04
    c.eax = 0u;  // 0066123A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0066123C dec ecx
loc_0066123D:
    W32(0x921F28u, c.eax);  // 0066123D mov [0x00921F28], eax
    W32(0x921F14u, c.ecx);  // 00661242 mov [0x00921F14], ecx
loc_00661248:
    c.ecx = R32(c.esp + 0x4u);  // 00661248 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0066124C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00661253 pop esi
    c.esp = c.esp + 0xCu;  // 00661254 add esp, 0x0C
    return Ret(c);  // 00661257 ret
}

// StaticHashMap_921F2C_CreateOrDestroy_PIANLUPO (00661260): (byte destroy) with destroy 0 and no map at [0x00921F2C] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921F14] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921F2C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F2C_CreateOrDestroy_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00661260 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00661266 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0066126A push 0xFFFFFFFF
    Push(c, 0x35884Bu);  // 0066126C push 0x35884B
    Push(c, c.eax);  // 00661271 push eax
    c.eax = R32(0x921F2Cu);  // 00661272 mov eax, [0x00921F2C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00661279 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00661280 push esi
    if (ua == 0) {  // 00661281 jnz 0x006612CE
        if ((c.ecx & 0xFF) != 0) goto loc_006612F8;  // 00661285 jnz 0x006612F8
        Push(c, 0x4u);  // 00661287 push 0x04
        Push(c, 0x28u);  // 00661289 push 0x28
        CallAt(c, 0x002FB3D0, 0x00661290);  // 0066128B call 0x002FB3D0
        c.esi = c.eax;  // 00661290 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00661292 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00661295 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0066129B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006612A3 jz 0x006612C1
            c.eax = c.esp + 0x14u;  // 006612A5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006612A9 push eax
            c.ecx = c.esp + 0x18u;  // 006612AA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006612AE push ecx
            c.ecx = c.esi;  // 006612AF mov ecx, esi
            CallAt(c, 0x00461FE0, 0x006612B6);  // 006612B1 call 0x00461FE0
            c.ecx = R32(0x921F14u);  // 006612B6 mov ecx, [0x00921F14]
            c.eax = c.esi;  // 006612BC mov eax, esi
            c.ecx = c.ecx + 1u;  // 006612BE inc ecx
            goto loc_006612ED;  // 006612BF jmp 0x006612ED
        }
        c.ecx = R32(0x921F14u);  // 006612C1 mov ecx, [0x00921F14]
        c.esi = 0u;  // 006612C7 xor esi, esi
        c.eax = c.esi;  // 006612C9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006612CB inc ecx
        goto loc_006612ED;  // 006612CC jmp 0x006612ED
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006612F8;  // 006612D0 jz 0x006612F8
    c.ecx = c.eax;  // 006612D2 mov ecx, eax
    c.esi = c.eax;  // 006612D4 mov esi, eax
    CallAt(c, 0x00461DB0, 0x006612DB);  // 006612D6 call 0x00461DB0
    Push(c, c.esi);  // 006612DB push esi
    CallAt(c, 0x002F5E10, 0x006612E1);  // 006612DC call 0x002F5E10
    c.ecx = R32(0x921F14u);  // 006612E1 mov ecx, [0x00921F14]
    c.esp = c.esp + 0x4u;  // 006612E7 add esp, 0x04
    c.eax = 0u;  // 006612EA xor eax, eax
    c.ecx = c.ecx - 1u;  // 006612EC dec ecx
loc_006612ED:
    W32(0x921F2Cu, c.eax);  // 006612ED mov [0x00921F2C], eax
    W32(0x921F14u, c.ecx);  // 006612F2 mov [0x00921F14], ecx
loc_006612F8:
    c.ecx = R32(c.esp + 0x4u);  // 006612F8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006612FC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00661303 pop esi
    c.esp = c.esp + 0xCu;  // 00661304 add esp, 0x0C
    return Ret(c);  // 00661307 ret
}

// StaticHashMap_921F30_CreateOrDestroy_PIANLUPO (00661310): (byte destroy) with destroy 0 and no map at [0x00921F30] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921F14] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00921F30] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F30_CreateOrDestroy_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00661310 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00661316 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0066131A push 0xFFFFFFFF
    Push(c, 0x35884Bu);  // 0066131C push 0x35884B
    Push(c, c.eax);  // 00661321 push eax
    c.eax = R32(0x921F30u);  // 00661322 mov eax, [0x00921F30]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00661329 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00661330 push esi
    if (ua == 0) {  // 00661331 jnz 0x0066137E
        if ((c.ecx & 0xFF) != 0) goto loc_006613A8;  // 00661335 jnz 0x006613A8
        Push(c, 0x4u);  // 00661337 push 0x04
        Push(c, 0x28u);  // 00661339 push 0x28
        CallAt(c, 0x002FB3D0, 0x00661340);  // 0066133B call 0x002FB3D0
        c.esi = c.eax;  // 00661340 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00661342 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00661345 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0066134B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00661353 jz 0x00661371
            c.eax = c.esp + 0x14u;  // 00661355 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00661359 push eax
            c.ecx = c.esp + 0x18u;  // 0066135A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0066135E push ecx
            c.ecx = c.esi;  // 0066135F mov ecx, esi
            CallAt(c, 0x00462060, 0x00661366);  // 00661361 call 0x00462060
            c.ecx = R32(0x921F14u);  // 00661366 mov ecx, [0x00921F14]
            c.eax = c.esi;  // 0066136C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0066136E inc ecx
            goto loc_0066139D;  // 0066136F jmp 0x0066139D
        }
        c.ecx = R32(0x921F14u);  // 00661371 mov ecx, [0x00921F14]
        c.esi = 0u;  // 00661377 xor esi, esi
        c.eax = c.esi;  // 00661379 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0066137B inc ecx
        goto loc_0066139D;  // 0066137C jmp 0x0066139D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006613A8;  // 00661380 jz 0x006613A8
    c.ecx = c.eax;  // 00661382 mov ecx, eax
    c.esi = c.eax;  // 00661384 mov esi, eax
    CallAt(c, 0x00461E20, 0x0066138B);  // 00661386 call 0x00461E20
    Push(c, c.esi);  // 0066138B push esi
    CallAt(c, 0x002F5E10, 0x00661391);  // 0066138C call 0x002F5E10
    c.ecx = R32(0x921F14u);  // 00661391 mov ecx, [0x00921F14]
    c.esp = c.esp + 0x4u;  // 00661397 add esp, 0x04
    c.eax = 0u;  // 0066139A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0066139C dec ecx
loc_0066139D:
    W32(0x921F30u, c.eax);  // 0066139D mov [0x00921F30], eax
    W32(0x921F14u, c.ecx);  // 006613A2 mov [0x00921F14], ecx
loc_006613A8:
    c.ecx = R32(c.esp + 0x4u);  // 006613A8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006613AC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006613B3 pop esi
    c.esp = c.esp + 0xCu;  // 006613B4 add esp, 0x0C
    return Ret(c);  // 006613B7 ret
}

// StaticHashMap_921F34_CreateOrDestroy_PIANLUPO (006613C0): (byte destroy) with destroy 0 and no map at [0x00921F34] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921F14] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00921F34] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F34_CreateOrDestroy_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006613C0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 006613C6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 006613CA push 0xFFFFFFFF
    Push(c, 0x35884Bu);  // 006613CC push 0x35884B
    Push(c, c.eax);  // 006613D1 push eax
    c.eax = R32(0x921F34u);  // 006613D2 mov eax, [0x00921F34]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006613D9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006613E0 push esi
    if (ua == 0) {  // 006613E1 jnz 0x0066142E
        if ((c.ecx & 0xFF) != 0) goto loc_00661458;  // 006613E5 jnz 0x00661458
        Push(c, 0x4u);  // 006613E7 push 0x04
        Push(c, 0x28u);  // 006613E9 push 0x28
        CallAt(c, 0x002FB3D0, 0x006613F0);  // 006613EB call 0x002FB3D0
        c.esi = c.eax;  // 006613F0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006613F2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006613F5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006613FB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00661403 jz 0x00661421
            c.eax = c.esp + 0x14u;  // 00661405 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00661409 push eax
            c.ecx = c.esp + 0x18u;  // 0066140A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0066140E push ecx
            c.ecx = c.esi;  // 0066140F mov ecx, esi
            CallAt(c, 0x004620E0, 0x00661416);  // 00661411 call 0x004620E0
            c.ecx = R32(0x921F14u);  // 00661416 mov ecx, [0x00921F14]
            c.eax = c.esi;  // 0066141C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0066141E inc ecx
            goto loc_0066144D;  // 0066141F jmp 0x0066144D
        }
        c.ecx = R32(0x921F14u);  // 00661421 mov ecx, [0x00921F14]
        c.esi = 0u;  // 00661427 xor esi, esi
        c.eax = c.esi;  // 00661429 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0066142B inc ecx
        goto loc_0066144D;  // 0066142C jmp 0x0066144D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00661458;  // 00661430 jz 0x00661458
    c.ecx = c.eax;  // 00661432 mov ecx, eax
    c.esi = c.eax;  // 00661434 mov esi, eax
    CallAt(c, 0x00461E90, 0x0066143B);  // 00661436 call 0x00461E90
    Push(c, c.esi);  // 0066143B push esi
    CallAt(c, 0x002F5E10, 0x00661441);  // 0066143C call 0x002F5E10
    c.ecx = R32(0x921F14u);  // 00661441 mov ecx, [0x00921F14]
    c.esp = c.esp + 0x4u;  // 00661447 add esp, 0x04
    c.eax = 0u;  // 0066144A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0066144C dec ecx
loc_0066144D:
    W32(0x921F34u, c.eax);  // 0066144D mov [0x00921F34], eax
    W32(0x921F14u, c.ecx);  // 00661452 mov [0x00921F14], ecx
loc_00661458:
    c.ecx = R32(c.esp + 0x4u);  // 00661458 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0066145C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00661463 pop esi
    c.esp = c.esp + 0xCu;  // 00661464 add esp, 0x0C
    return Ret(c);  // 00661467 ret
}

// StaticHashMap_921F38_CreateOrDestroy_PIANLUPO (00661470): (byte destroy) with destroy 0 and no map at [0x00921F38] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4621E0) and stored there, the live count [0x921F14] raised; with destroy set and a map there: it is destroyed (0x461F70), freed (0x2F5E10), [0x00921F38] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F38_CreateOrDestroy_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00661470 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00661476 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0066147A push 0xFFFFFFFF
    Push(c, 0x35884Bu);  // 0066147C push 0x35884B
    Push(c, c.eax);  // 00661481 push eax
    c.eax = R32(0x921F38u);  // 00661482 mov eax, [0x00921F38]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00661489 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00661490 push esi
    if (ua == 0) {  // 00661491 jnz 0x006614DE
        if ((c.ecx & 0xFF) != 0) goto loc_00661508;  // 00661495 jnz 0x00661508
        Push(c, 0x4u);  // 00661497 push 0x04
        Push(c, 0x28u);  // 00661499 push 0x28
        CallAt(c, 0x002FB3D0, 0x006614A0);  // 0066149B call 0x002FB3D0
        c.esi = c.eax;  // 006614A0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006614A2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006614A5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006614AB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006614B3 jz 0x006614D1
            c.eax = c.esp + 0x14u;  // 006614B5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006614B9 push eax
            c.ecx = c.esp + 0x18u;  // 006614BA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006614BE push ecx
            c.ecx = c.esi;  // 006614BF mov ecx, esi
            CallAt(c, 0x004621E0, 0x006614C6);  // 006614C1 call 0x004621E0
            c.ecx = R32(0x921F14u);  // 006614C6 mov ecx, [0x00921F14]
            c.eax = c.esi;  // 006614CC mov eax, esi
            c.ecx = c.ecx + 1u;  // 006614CE inc ecx
            goto loc_006614FD;  // 006614CF jmp 0x006614FD
        }
        c.ecx = R32(0x921F14u);  // 006614D1 mov ecx, [0x00921F14]
        c.esi = 0u;  // 006614D7 xor esi, esi
        c.eax = c.esi;  // 006614D9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006614DB inc ecx
        goto loc_006614FD;  // 006614DC jmp 0x006614FD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00661508;  // 006614E0 jz 0x00661508
    c.ecx = c.eax;  // 006614E2 mov ecx, eax
    c.esi = c.eax;  // 006614E4 mov esi, eax
    CallAt(c, 0x00461F70, 0x006614EB);  // 006614E6 call 0x00461F70
    Push(c, c.esi);  // 006614EB push esi
    CallAt(c, 0x002F5E10, 0x006614F1);  // 006614EC call 0x002F5E10
    c.ecx = R32(0x921F14u);  // 006614F1 mov ecx, [0x00921F14]
    c.esp = c.esp + 0x4u;  // 006614F7 add esp, 0x04
    c.eax = 0u;  // 006614FA xor eax, eax
    c.ecx = c.ecx - 1u;  // 006614FC dec ecx
loc_006614FD:
    W32(0x921F38u, c.eax);  // 006614FD mov [0x00921F38], eax
    W32(0x921F14u, c.ecx);  // 00661502 mov [0x00921F14], ecx
loc_00661508:
    c.ecx = R32(c.esp + 0x4u);  // 00661508 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0066150C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00661513 pop esi
    c.esp = c.esp + 0xCu;  // 00661514 add esp, 0x0C
    return Ret(c);  // 00661517 ret
}

// StaticHashMap_00921F1C_SetString_PIANLUPO (00661520): (key0, key1, script string by value) the map at [0x921F1C] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921F14] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00921F1C_SetString_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00661520 push 0xFFFFFFFF
    Push(c, 0x358873u);  // 00661522 push 0x358873
    c.eax = R32(c.fs_base);  // 00661527 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066152D push eax
    W32(c.fs_base, c.esp);  // 0066152E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00661535 sub esp, 0x08
    Push(c, c.esi);  // 00661538 push esi
    c.eax = R32(0x921F1Cu);  // 00661539 mov eax, [0x00921F1C]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 00661540 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_00661593;  // 00661548 jnz 0x00661593
    Push(c, 0x4u);  // 0066154A push 0x04
    Push(c, 0x28u);  // 0066154C push 0x28
    CallAt(c, 0x002FB3D0, 0x00661553);  // 0066154E call 0x002FB3D0
    c.esi = c.eax;  // 00661553 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00661555 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 00661558 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0066155E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 00661563 jz 0x0066157A
        c.eax = c.esp + 0x7u;  // 00661565 lea eax, [esp+0x07]
        Push(c, c.eax);  // 00661569 push eax
        c.ecx = c.esp + 0xBu;  // 0066156A lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 0066156E push ecx
        c.ecx = c.esi;  // 0066156F mov ecx, esi
        CallAt(c, 0x00461FE0, 0x00661576);  // 00661571 call 0x00461FE0
        c.eax = c.esi;  // 00661576 mov eax, esi
        goto loc_0066157C;  // 00661578 jmp 0x0066157C
    }
    c.eax = 0u;  // 0066157A xor eax, eax
loc_0066157C:
    c.ecx = R32(0x921F14u);  // 0066157C mov ecx, [0x00921F14]
    c.ecx = c.ecx + 1u;  // 00661582 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00661583 mov byte ptr [esp+0x14], 0x00
    W32(0x921F1Cu, c.eax);  // 00661588 mov [0x00921F1C], eax
    W32(0x921F14u, c.ecx);  // 0066158D mov [0x00921F14], ecx
loc_00661593:
    Push(c, c.ecx);  // 00661593 push ecx
    c.edx = c.esp + 0x28u;  // 00661594 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 00661598 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0066159A mov [esp+0x0C], esp
    Push(c, c.edx);  // 0066159E push edx
    c.esi = c.eax;  // 0066159F mov esi, eax
    CallAt(c, 0x0011D5E0, 0x006615A6);  // 006615A1 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 006615A6 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 006615AA mov ecx, [esp+0x20]
    Push(c, c.eax);  // 006615AE push eax
    Push(c, c.ecx);  // 006615AF push ecx
    c.ecx = c.esi;  // 006615B0 mov ecx, esi
    CallAt(c, 0x00464A90, 0x006615B7);  // 006615B2 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 006615B7 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006615BB mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006615C8);  // 006615C3 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 006615C8 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006615CC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006615D3 pop esi
    c.esp = c.esp + 0x14u;  // 006615D4 add esp, 0x14
    return Ret(c);  // 006615D7 ret
}

// StaticHashMap_00921F1C_Get_PIANLUPO (006615E0): (out*, key0, key1) the map at [0x921F1C] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921F14] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00921F1C_Get_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006615E0 push 0xFFFFFFFF
    Push(c, 0x35888Bu);  // 006615E2 push 0x35888B
    c.eax = R32(c.fs_base);  // 006615E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006615ED push eax
    W32(c.fs_base, c.esp);  // 006615EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006615F5 push ecx
    W32(c.esp, 0x0u);  // 006615F6 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921F1Cu);  // 006615FD mov ecx, [0x00921F1C]
    ua = c.ecx;
    Push(c, c.esi);  // 00661605 push esi
    if (ua != 0) goto loc_00661656;  // 00661606 jnz 0x00661656
    Push(c, 0x4u);  // 00661608 push 0x04
    Push(c, 0x28u);  // 0066160A push 0x28
    CallAt(c, 0x002FB3D0, 0x00661611);  // 0066160C call 0x002FB3D0
    c.esi = c.eax;  // 00661611 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00661613 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 00661616 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 0066161C mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 00661624 jz 0x0066163B
        c.eax = c.esp + 0x18u;  // 00661626 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0066162A push eax
        c.ecx = c.esp + 0x1Cu;  // 0066162B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0066162F push ecx
        c.ecx = c.esi;  // 00661630 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x00661637);  // 00661632 call 0x00461FE0
        c.ecx = c.esi;  // 00661637 mov ecx, esi
        goto loc_0066163D;  // 00661639 jmp 0x0066163D
    }
    c.ecx = 0u;  // 0066163B xor ecx, ecx
loc_0066163D:
    c.eax = R32(0x921F14u);  // 0066163D mov eax, [0x00921F14]
    c.eax = c.eax + 1u;  // 00661642 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00661643 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921F1Cu, c.ecx);  // 0066164B mov [0x00921F1C], ecx
    W32(0x921F14u, c.eax);  // 00661651 mov [0x00921F14], eax
loc_00661656:
    c.edx = R32(c.esp + 0x20u);  // 00661656 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 0066165A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 0066165E mov esi, [esp+0x18]
    Push(c, c.edx);  // 00661662 push edx
    Push(c, c.eax);  // 00661663 push eax
    Push(c, c.esi);  // 00661664 push esi
    CallAt(c, 0x0045E7B0, 0x0066166A);  // 00661665 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 0066166A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0066166E mov eax, esi
    c.esi = Pop(c);  // 00661670 pop esi
    W32(c.fs_base, c.ecx);  // 00661671 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00661678 add esp, 0x10
    return Ret(c);  // 0066167B ret
}

// BroLvl_pianlupo_VarsA_Set (00661680): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x661050(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_pianlupo_VarsA_Set(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00661680 push 0x00
    CallAt(c, 0x00661050, 0x00661687);  // 00661682 call 0x00661050
    c.ecx = R32(c.esp + 0xCu);  // 00661687 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0066168B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0066168F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00661693 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00661699 mov [esp+0x04], ecx
    if (ua != ub) {  // 0066169D jz 0x006616BD
        c.edx = c.esp + 0x8u;  // 0066169F lea edx, [esp+0x08]
        Push(c, c.edx);  // 006616A3 push edx
        c.ecx = c.esp + 0x8u;  // 006616A4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 006616A8 push ecx
        c.ecx = c.eax;  // 006616A9 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x006616B0);  // 006616AB call 0x00463DD0
        c.ecx = c.eax;  // 006616B0 mov ecx, eax
        CallAt(c, 0x00460F80, 0x006616B7);  // 006616B2 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 006616B7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 006616BB mov [eax], edx
    }
    return Ret(c);  // 006616BD ret
}

// BroLvl_pianlupo_VarsA_Get (006616C0): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x661050(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_pianlupo_VarsA_Get(X86Context& c) {
    Push(c, c.ecx);  // 006616C0 push ecx
    Push(c, 0x0u);  // 006616C1 push 0x00
    CallAt(c, 0x00661050, 0x006616C8);  // 006616C3 call 0x00661050
    c.ecx = R32(c.esp + 0x10u);  // 006616C8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 006616CC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 006616D0 add esp, 0x04
    Push(c, c.ecx);  // 006616D3 push ecx
    Push(c, c.edx);  // 006616D4 push edx
    c.ecx = c.esp + 0x8u;  // 006616D5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006616D9 push ecx
    c.ecx = c.eax;  // 006616DA mov ecx, eax
    CallAt(c, 0x0045E840, 0x006616E1);  // 006616DC call 0x0045E840
    c.eax = R32(c.eax);  // 006616E1 mov eax, [eax]
    c.ecx = Pop(c);  // 006616E3 pop ecx
    return Ret(c);  // 006616E4 ret
}

// BroLvl_pianlupo_VarsB_SetFloat (006616F0): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x661100(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_pianlupo_VarsB_SetFloat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 006616F0 push ecx
    Push(c, 0x0u);  // 006616F1 push 0x00
    CallAt(c, 0x00661100, 0x006616F8);  // 006616F3 call 0x00661100
    c.ecx = R32(c.esp + 0x10u);  // 006616F8 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 006616FC movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 00661702 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 00661706 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0066170A add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 00661710 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 00661715 mov [esp+0x0C], ecx
    if (ua != ub) {  // 00661719 jz 0x00661738
        c.edx = c.esp + 0x10u;  // 0066171B lea edx, [esp+0x10]
        Push(c, c.edx);  // 0066171F push edx
        c.ecx = c.esp + 0x10u;  // 00661720 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00661724 push ecx
        c.ecx = c.eax;  // 00661725 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x0066172C);  // 00661727 call 0x00463EA0
        c.ecx = c.eax;  // 0066172C mov ecx, eax
        CallAt(c, 0x00460FD0, 0x00661733);  // 0066172E call 0x00460FD0
        c.edx = R32(c.esp);  // 00661733 mov edx, [esp]
        W32(c.eax, c.edx);  // 00661736 mov [eax], edx
    }
    c.ecx = Pop(c);  // 00661738 pop ecx
    return Ret(c);  // 00661739 ret
}

// BroLvl_pianlupo_VarsB_GetFloat (00661740): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x661100(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_pianlupo_VarsB_GetFloat(X86Context& c) {
    Push(c, c.ecx);  // 00661740 push ecx
    Push(c, 0x0u);  // 00661741 push 0x00
    CallAt(c, 0x00661100, 0x00661748);  // 00661743 call 0x00661100
    c.ecx = R32(c.esp + 0x10u);  // 00661748 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0066174C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00661750 add esp, 0x04
    Push(c, c.ecx);  // 00661753 push ecx
    Push(c, c.edx);  // 00661754 push edx
    c.ecx = c.esp + 0x8u;  // 00661755 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00661759 push ecx
    c.ecx = c.eax;  // 0066175A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x00661761);  // 0066175C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 00661761 fld [eax]
    c.ecx = Pop(c);  // 00661763 pop ecx
    return Ret(c);  // 00661764 ret
}

// BroLvl_pianlupo_VarsA_Set_661770 (00661770): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x6611B0(0) (HashMap_Index_PROLOGUE_3, then 0x461030) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_pianlupo_VarsA_Set_661770(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00661770 push 0x00
    CallAt(c, 0x006611B0, 0x00661777);  // 00661772 call 0x006611B0
    c.ecx = R32(c.esp + 0xCu);  // 00661777 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0066177B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0066177F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00661783 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00661789 mov [esp+0x04], ecx
    if (ua != ub) {  // 0066178D jz 0x006617AD
        c.edx = c.esp + 0x8u;  // 0066178F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00661793 push edx
        c.ecx = c.esp + 0x8u;  // 00661794 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00661798 push ecx
        c.ecx = c.eax;  // 00661799 mov ecx, eax
        CallAt(c, 0x00463F70, 0x006617A0);  // 0066179B call 0x00463F70
        c.ecx = c.eax;  // 006617A0 mov ecx, eax
        CallAt(c, 0x00461030, 0x006617A7);  // 006617A2 call 0x00461030
        c.edx = R32(c.esp + 0xCu);  // 006617A7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 006617AB mov [eax], edx
    }
    return Ret(c);  // 006617AD ret
}

// BroLvl_pianlupo_VarsC_Get (006617B0): level variable accessor +0x30: (result, key, default) 0x45E910 (result, key, default) on the map of 0x6611B0(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_pianlupo_VarsC_Get(X86Context& c) {
    Push(c, c.esi);  // 006617B0 push esi
    Push(c, 0x0u);  // 006617B1 push 0x00
    CallAt(c, 0x006611B0, 0x006617B8);  // 006617B3 call 0x006611B0
    c.ecx = R32(c.esp + 0x14u);  // 006617B8 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 006617BC mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 006617C0 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 006617C4 add esp, 0x04
    Push(c, c.ecx);  // 006617C7 push ecx
    Push(c, c.edx);  // 006617C8 push edx
    Push(c, c.esi);  // 006617C9 push esi
    c.ecx = c.eax;  // 006617CA mov ecx, eax
    CallAt(c, 0x0045E910, 0x006617D1);  // 006617CC call 0x0045E910
    c.eax = c.esi;  // 006617D1 mov eax, esi
    c.esi = Pop(c);  // 006617D3 pop esi
    return Ret(c);  // 006617D4 ret
}

// StaticHashMap_00921F2C_SetString_PIANLUPO (006617E0): (key0, key1, script string by value) the map at [0x921F2C] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921F14] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00921F2C_SetString_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006617E0 push 0xFFFFFFFF
    Push(c, 0x358873u);  // 006617E2 push 0x358873
    c.eax = R32(c.fs_base);  // 006617E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006617ED push eax
    W32(c.fs_base, c.esp);  // 006617EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006617F5 sub esp, 0x08
    Push(c, c.esi);  // 006617F8 push esi
    c.eax = R32(0x921F2Cu);  // 006617F9 mov eax, [0x00921F2C]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 00661800 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_00661853;  // 00661808 jnz 0x00661853
    Push(c, 0x4u);  // 0066180A push 0x04
    Push(c, 0x28u);  // 0066180C push 0x28
    CallAt(c, 0x002FB3D0, 0x00661813);  // 0066180E call 0x002FB3D0
    c.esi = c.eax;  // 00661813 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00661815 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 00661818 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0066181E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 00661823 jz 0x0066183A
        c.eax = c.esp + 0x7u;  // 00661825 lea eax, [esp+0x07]
        Push(c, c.eax);  // 00661829 push eax
        c.ecx = c.esp + 0xBu;  // 0066182A lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 0066182E push ecx
        c.ecx = c.esi;  // 0066182F mov ecx, esi
        CallAt(c, 0x00461FE0, 0x00661836);  // 00661831 call 0x00461FE0
        c.eax = c.esi;  // 00661836 mov eax, esi
        goto loc_0066183C;  // 00661838 jmp 0x0066183C
    }
    c.eax = 0u;  // 0066183A xor eax, eax
loc_0066183C:
    c.ecx = R32(0x921F14u);  // 0066183C mov ecx, [0x00921F14]
    c.ecx = c.ecx + 1u;  // 00661842 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00661843 mov byte ptr [esp+0x14], 0x00
    W32(0x921F2Cu, c.eax);  // 00661848 mov [0x00921F2C], eax
    W32(0x921F14u, c.ecx);  // 0066184D mov [0x00921F14], ecx
loc_00661853:
    Push(c, c.ecx);  // 00661853 push ecx
    c.edx = c.esp + 0x28u;  // 00661854 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 00661858 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0066185A mov [esp+0x0C], esp
    Push(c, c.edx);  // 0066185E push edx
    c.esi = c.eax;  // 0066185F mov esi, eax
    CallAt(c, 0x0011D5E0, 0x00661866);  // 00661861 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 00661866 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 0066186A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0066186E push eax
    Push(c, c.ecx);  // 0066186F push ecx
    c.ecx = c.esi;  // 00661870 mov ecx, esi
    CallAt(c, 0x00464A90, 0x00661877);  // 00661872 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 00661877 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0066187B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00661888);  // 00661883 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00661888 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0066188C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00661893 pop esi
    c.esp = c.esp + 0x14u;  // 00661894 add esp, 0x14
    return Ret(c);  // 00661897 ret
}

// StaticHashMap_00921F2C_Get_PIANLUPO (006618A0): (out*, key0, key1) the map at [0x921F2C] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921F14] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00921F2C_Get_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006618A0 push 0xFFFFFFFF
    Push(c, 0x35888Bu);  // 006618A2 push 0x35888B
    c.eax = R32(c.fs_base);  // 006618A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006618AD push eax
    W32(c.fs_base, c.esp);  // 006618AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006618B5 push ecx
    W32(c.esp, 0x0u);  // 006618B6 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921F2Cu);  // 006618BD mov ecx, [0x00921F2C]
    ua = c.ecx;
    Push(c, c.esi);  // 006618C5 push esi
    if (ua != 0) goto loc_00661916;  // 006618C6 jnz 0x00661916
    Push(c, 0x4u);  // 006618C8 push 0x04
    Push(c, 0x28u);  // 006618CA push 0x28
    CallAt(c, 0x002FB3D0, 0x006618D1);  // 006618CC call 0x002FB3D0
    c.esi = c.eax;  // 006618D1 mov esi, eax
    c.esp = c.esp + 0x8u;  // 006618D3 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 006618D6 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 006618DC mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 006618E4 jz 0x006618FB
        c.eax = c.esp + 0x18u;  // 006618E6 lea eax, [esp+0x18]
        Push(c, c.eax);  // 006618EA push eax
        c.ecx = c.esp + 0x1Cu;  // 006618EB lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 006618EF push ecx
        c.ecx = c.esi;  // 006618F0 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x006618F7);  // 006618F2 call 0x00461FE0
        c.ecx = c.esi;  // 006618F7 mov ecx, esi
        goto loc_006618FD;  // 006618F9 jmp 0x006618FD
    }
    c.ecx = 0u;  // 006618FB xor ecx, ecx
loc_006618FD:
    c.eax = R32(0x921F14u);  // 006618FD mov eax, [0x00921F14]
    c.eax = c.eax + 1u;  // 00661902 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00661903 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921F2Cu, c.ecx);  // 0066190B mov [0x00921F2C], ecx
    W32(0x921F14u, c.eax);  // 00661911 mov [0x00921F14], eax
loc_00661916:
    c.edx = R32(c.esp + 0x20u);  // 00661916 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 0066191A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 0066191E mov esi, [esp+0x18]
    Push(c, c.edx);  // 00661922 push edx
    Push(c, c.eax);  // 00661923 push eax
    Push(c, c.esi);  // 00661924 push esi
    CallAt(c, 0x0045E7B0, 0x0066192A);  // 00661925 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 0066192A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0066192E mov eax, esi
    c.esi = Pop(c);  // 00661930 pop esi
    W32(c.fs_base, c.ecx);  // 00661931 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00661938 add esp, 0x10
    return Ret(c);  // 0066193B ret
}

// BroLvl_pianlupo_VarsA_Set_661940 (00661940): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x661310(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_pianlupo_VarsA_Set_661940(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00661940 push 0x00
    CallAt(c, 0x00661310, 0x00661947);  // 00661942 call 0x00661310
    c.ecx = R32(c.esp + 0xCu);  // 00661947 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0066194B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0066194F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00661953 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00661959 mov [esp+0x04], ecx
    if (ua != ub) {  // 0066195D jz 0x0066197D
        c.edx = c.esp + 0x8u;  // 0066195F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00661963 push edx
        c.ecx = c.esp + 0x8u;  // 00661964 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00661968 push ecx
        c.ecx = c.eax;  // 00661969 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x00661970);  // 0066196B call 0x00463DD0
        c.ecx = c.eax;  // 00661970 mov ecx, eax
        CallAt(c, 0x00460F80, 0x00661977);  // 00661972 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 00661977 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0066197B mov [eax], edx
    }
    return Ret(c);  // 0066197D ret
}

// BroLvl_pianlupo_VarsA_Get_661980 (00661980): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x661310(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_pianlupo_VarsA_Get_661980(X86Context& c) {
    Push(c, c.ecx);  // 00661980 push ecx
    Push(c, 0x0u);  // 00661981 push 0x00
    CallAt(c, 0x00661310, 0x00661988);  // 00661983 call 0x00661310
    c.ecx = R32(c.esp + 0x10u);  // 00661988 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0066198C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00661990 add esp, 0x04
    Push(c, c.ecx);  // 00661993 push ecx
    Push(c, c.edx);  // 00661994 push edx
    c.ecx = c.esp + 0x8u;  // 00661995 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00661999 push ecx
    c.ecx = c.eax;  // 0066199A mov ecx, eax
    CallAt(c, 0x0045E840, 0x006619A1);  // 0066199C call 0x0045E840
    c.eax = R32(c.eax);  // 006619A1 mov eax, [eax]
    c.ecx = Pop(c);  // 006619A3 pop ecx
    return Ret(c);  // 006619A4 ret
}

// BroLvl_pianlupo_VarsB_SetFloat_6619B0 (006619B0): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x6613C0(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_pianlupo_VarsB_SetFloat_6619B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 006619B0 push ecx
    Push(c, 0x0u);  // 006619B1 push 0x00
    CallAt(c, 0x006613C0, 0x006619B8);  // 006619B3 call 0x006613C0
    c.ecx = R32(c.esp + 0x10u);  // 006619B8 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 006619BC movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 006619C2 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 006619C6 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 006619CA add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 006619D0 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 006619D5 mov [esp+0x0C], ecx
    if (ua != ub) {  // 006619D9 jz 0x006619F8
        c.edx = c.esp + 0x10u;  // 006619DB lea edx, [esp+0x10]
        Push(c, c.edx);  // 006619DF push edx
        c.ecx = c.esp + 0x10u;  // 006619E0 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 006619E4 push ecx
        c.ecx = c.eax;  // 006619E5 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x006619EC);  // 006619E7 call 0x00463EA0
        c.ecx = c.eax;  // 006619EC mov ecx, eax
        CallAt(c, 0x00460FD0, 0x006619F3);  // 006619EE call 0x00460FD0
        c.edx = R32(c.esp);  // 006619F3 mov edx, [esp]
        W32(c.eax, c.edx);  // 006619F6 mov [eax], edx
    }
    c.ecx = Pop(c);  // 006619F8 pop ecx
    return Ret(c);  // 006619F9 ret
}

// BroLvl_pianlupo_VarsB_GetFloat_661A00 (00661A00): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x6613C0(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_pianlupo_VarsB_GetFloat_661A00(X86Context& c) {
    Push(c, c.ecx);  // 00661A00 push ecx
    Push(c, 0x0u);  // 00661A01 push 0x00
    CallAt(c, 0x006613C0, 0x00661A08);  // 00661A03 call 0x006613C0
    c.ecx = R32(c.esp + 0x10u);  // 00661A08 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00661A0C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00661A10 add esp, 0x04
    Push(c, c.ecx);  // 00661A13 push ecx
    Push(c, c.edx);  // 00661A14 push edx
    c.ecx = c.esp + 0x8u;  // 00661A15 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00661A19 push ecx
    c.ecx = c.eax;  // 00661A1A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x00661A21);  // 00661A1C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 00661A21 fld [eax]
    c.ecx = Pop(c);  // 00661A23 pop ecx
    return Ret(c);  // 00661A24 ret
}

// BroLvl_pianlupo_VarsA_Set_661A30 (00661A30): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x661470(0) (HashMap_Index_PROLOGUE_3, then 0x461080) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_pianlupo_VarsA_Set_661A30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00661A30 push 0x00
    CallAt(c, 0x00661470, 0x00661A37);  // 00661A32 call 0x00661470
    c.ecx = R32(c.esp + 0xCu);  // 00661A37 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 00661A3B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 00661A3F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00661A43 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00661A49 mov [esp+0x04], ecx
    if (ua != ub) {  // 00661A4D jz 0x00661A6D
        c.edx = c.esp + 0x8u;  // 00661A4F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00661A53 push edx
        c.ecx = c.esp + 0x8u;  // 00661A54 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00661A58 push ecx
        c.ecx = c.eax;  // 00661A59 mov ecx, eax
        CallAt(c, 0x00464040, 0x00661A60);  // 00661A5B call 0x00464040
        c.ecx = c.eax;  // 00661A60 mov ecx, eax
        CallAt(c, 0x00461080, 0x00661A67);  // 00661A62 call 0x00461080
        c.edx = R32(c.esp + 0xCu);  // 00661A67 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 00661A6B mov [eax], edx
    }
    return Ret(c);  // 00661A6D ret
}

// BroLvl_pianlupo_VarsC_Get_661A70 (00661A70): level variable accessor +0x30: (result, key, default) 0x45E970 (result, key, default) on the map of 0x661470(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_pianlupo_VarsC_Get_661A70(X86Context& c) {
    Push(c, c.esi);  // 00661A70 push esi
    Push(c, 0x0u);  // 00661A71 push 0x00
    CallAt(c, 0x00661470, 0x00661A78);  // 00661A73 call 0x00661470
    c.ecx = R32(c.esp + 0x14u);  // 00661A78 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 00661A7C mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 00661A80 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00661A84 add esp, 0x04
    Push(c, c.ecx);  // 00661A87 push ecx
    Push(c, c.edx);  // 00661A88 push edx
    Push(c, c.esi);  // 00661A89 push esi
    c.ecx = c.eax;  // 00661A8A mov ecx, eax
    CallAt(c, 0x0045E970, 0x00661A91);  // 00661A8C call 0x0045E970
    c.eax = c.esi;  // 00661A91 mov eax, esi
    c.esi = Pop(c);  // 00661A93 pop esi
    return Ret(c);  // 00661A94 ret
}

// StaticHashMap_921F3C_CreateOrDestroy_PIANLUPO (00661AA0): (byte destroy) with destroy 0 and no map at [0x00921F3C] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921F14] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00921F3C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F3C_CreateOrDestroy_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00661AA0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00661AA6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00661AAA push 0xFFFFFFFF
    Push(c, 0x35884Bu);  // 00661AAC push 0x35884B
    Push(c, c.eax);  // 00661AB1 push eax
    c.eax = R32(0x921F3Cu);  // 00661AB2 mov eax, [0x00921F3C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00661AB9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00661AC0 push esi
    if (ua == 0) {  // 00661AC1 jnz 0x00661B0E
        if ((c.ecx & 0xFF) != 0) goto loc_00661B38;  // 00661AC5 jnz 0x00661B38
        Push(c, 0x4u);  // 00661AC7 push 0x04
        Push(c, 0x28u);  // 00661AC9 push 0x28
        CallAt(c, 0x002FB3D0, 0x00661AD0);  // 00661ACB call 0x002FB3D0
        c.esi = c.eax;  // 00661AD0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00661AD2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00661AD5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00661ADB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00661AE3 jz 0x00661B01
            c.eax = c.esp + 0x14u;  // 00661AE5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00661AE9 push eax
            c.ecx = c.esp + 0x18u;  // 00661AEA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00661AEE push ecx
            c.ecx = c.esi;  // 00661AEF mov ecx, esi
            CallAt(c, 0x00463100, 0x00661AF6);  // 00661AF1 call 0x00463100
            c.ecx = R32(0x921F14u);  // 00661AF6 mov ecx, [0x00921F14]
            c.eax = c.esi;  // 00661AFC mov eax, esi
            c.ecx = c.ecx + 1u;  // 00661AFE inc ecx
            goto loc_00661B2D;  // 00661AFF jmp 0x00661B2D
        }
        c.ecx = R32(0x921F14u);  // 00661B01 mov ecx, [0x00921F14]
        c.esi = 0u;  // 00661B07 xor esi, esi
        c.eax = c.esi;  // 00661B09 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00661B0B inc ecx
        goto loc_00661B2D;  // 00661B0C jmp 0x00661B2D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00661B38;  // 00661B10 jz 0x00661B38
    c.ecx = c.eax;  // 00661B12 mov ecx, eax
    c.esi = c.eax;  // 00661B14 mov esi, eax
    CallAt(c, 0x00462490, 0x00661B1B);  // 00661B16 call 0x00462490
    Push(c, c.esi);  // 00661B1B push esi
    CallAt(c, 0x002F5E10, 0x00661B21);  // 00661B1C call 0x002F5E10
    c.ecx = R32(0x921F14u);  // 00661B21 mov ecx, [0x00921F14]
    c.esp = c.esp + 0x4u;  // 00661B27 add esp, 0x04
    c.eax = 0u;  // 00661B2A xor eax, eax
    c.ecx = c.ecx - 1u;  // 00661B2C dec ecx
loc_00661B2D:
    W32(0x921F3Cu, c.eax);  // 00661B2D mov [0x00921F3C], eax
    W32(0x921F14u, c.ecx);  // 00661B32 mov [0x00921F14], ecx
loc_00661B38:
    c.ecx = R32(c.esp + 0x4u);  // 00661B38 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00661B3C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00661B43 pop esi
    c.esp = c.esp + 0xCu;  // 00661B44 add esp, 0x0C
    return Ret(c);  // 00661B47 ret
}

// StaticHashMap_921F40_CreateOrDestroy_PIANLUPO (00661B50): (byte destroy) with destroy 0 and no map at [0x00921F40] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921F14] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00921F40] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F40_CreateOrDestroy_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00661B50 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00661B56 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00661B5A push 0xFFFFFFFF
    Push(c, 0x35884Bu);  // 00661B5C push 0x35884B
    Push(c, c.eax);  // 00661B61 push eax
    c.eax = R32(0x921F40u);  // 00661B62 mov eax, [0x00921F40]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00661B69 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00661B70 push esi
    if (ua == 0) {  // 00661B71 jnz 0x00661BBE
        if ((c.ecx & 0xFF) != 0) goto loc_00661BE8;  // 00661B75 jnz 0x00661BE8
        Push(c, 0x4u);  // 00661B77 push 0x04
        Push(c, 0x28u);  // 00661B79 push 0x28
        CallAt(c, 0x002FB3D0, 0x00661B80);  // 00661B7B call 0x002FB3D0
        c.esi = c.eax;  // 00661B80 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00661B82 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00661B85 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00661B8B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00661B93 jz 0x00661BB1
            c.eax = c.esp + 0x14u;  // 00661B95 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00661B99 push eax
            c.ecx = c.esp + 0x18u;  // 00661B9A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00661B9E push ecx
            c.ecx = c.esi;  // 00661B9F mov ecx, esi
            CallAt(c, 0x00463180, 0x00661BA6);  // 00661BA1 call 0x00463180
            c.ecx = R32(0x921F14u);  // 00661BA6 mov ecx, [0x00921F14]
            c.eax = c.esi;  // 00661BAC mov eax, esi
            c.ecx = c.ecx + 1u;  // 00661BAE inc ecx
            goto loc_00661BDD;  // 00661BAF jmp 0x00661BDD
        }
        c.ecx = R32(0x921F14u);  // 00661BB1 mov ecx, [0x00921F14]
        c.esi = 0u;  // 00661BB7 xor esi, esi
        c.eax = c.esi;  // 00661BB9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00661BBB inc ecx
        goto loc_00661BDD;  // 00661BBC jmp 0x00661BDD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00661BE8;  // 00661BC0 jz 0x00661BE8
    c.ecx = c.eax;  // 00661BC2 mov ecx, eax
    c.esi = c.eax;  // 00661BC4 mov esi, eax
    CallAt(c, 0x00462500, 0x00661BCB);  // 00661BC6 call 0x00462500
    Push(c, c.esi);  // 00661BCB push esi
    CallAt(c, 0x002F5E10, 0x00661BD1);  // 00661BCC call 0x002F5E10
    c.ecx = R32(0x921F14u);  // 00661BD1 mov ecx, [0x00921F14]
    c.esp = c.esp + 0x4u;  // 00661BD7 add esp, 0x04
    c.eax = 0u;  // 00661BDA xor eax, eax
    c.ecx = c.ecx - 1u;  // 00661BDC dec ecx
loc_00661BDD:
    W32(0x921F40u, c.eax);  // 00661BDD mov [0x00921F40], eax
    W32(0x921F14u, c.ecx);  // 00661BE2 mov [0x00921F14], ecx
loc_00661BE8:
    c.ecx = R32(c.esp + 0x4u);  // 00661BE8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00661BEC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00661BF3 pop esi
    c.esp = c.esp + 0xCu;  // 00661BF4 add esp, 0x0C
    return Ret(c);  // 00661BF7 ret
}

// StaticHashMap_921F44_CreateOrDestroy_PIANLUPO (00661C00): (byte destroy) with destroy 0 and no map at [0x00921F44] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921F14] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00921F44] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F44_CreateOrDestroy_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00661C00 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00661C06 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00661C0A push 0xFFFFFFFF
    Push(c, 0x35884Bu);  // 00661C0C push 0x35884B
    Push(c, c.eax);  // 00661C11 push eax
    c.eax = R32(0x921F44u);  // 00661C12 mov eax, [0x00921F44]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00661C19 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00661C20 push esi
    if (ua == 0) {  // 00661C21 jnz 0x00661C6E
        if ((c.ecx & 0xFF) != 0) goto loc_00661C98;  // 00661C25 jnz 0x00661C98
        Push(c, 0x4u);  // 00661C27 push 0x04
        Push(c, 0x28u);  // 00661C29 push 0x28
        CallAt(c, 0x002FB3D0, 0x00661C30);  // 00661C2B call 0x002FB3D0
        c.esi = c.eax;  // 00661C30 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00661C32 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00661C35 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00661C3B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00661C43 jz 0x00661C61
            c.eax = c.esp + 0x14u;  // 00661C45 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00661C49 push eax
            c.ecx = c.esp + 0x18u;  // 00661C4A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00661C4E push ecx
            c.ecx = c.esi;  // 00661C4F mov ecx, esi
            CallAt(c, 0x00463100, 0x00661C56);  // 00661C51 call 0x00463100
            c.ecx = R32(0x921F14u);  // 00661C56 mov ecx, [0x00921F14]
            c.eax = c.esi;  // 00661C5C mov eax, esi
            c.ecx = c.ecx + 1u;  // 00661C5E inc ecx
            goto loc_00661C8D;  // 00661C5F jmp 0x00661C8D
        }
        c.ecx = R32(0x921F14u);  // 00661C61 mov ecx, [0x00921F14]
        c.esi = 0u;  // 00661C67 xor esi, esi
        c.eax = c.esi;  // 00661C69 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00661C6B inc ecx
        goto loc_00661C8D;  // 00661C6C jmp 0x00661C8D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00661C98;  // 00661C70 jz 0x00661C98
    c.ecx = c.eax;  // 00661C72 mov ecx, eax
    c.esi = c.eax;  // 00661C74 mov esi, eax
    CallAt(c, 0x00462490, 0x00661C7B);  // 00661C76 call 0x00462490
    Push(c, c.esi);  // 00661C7B push esi
    CallAt(c, 0x002F5E10, 0x00661C81);  // 00661C7C call 0x002F5E10
    c.ecx = R32(0x921F14u);  // 00661C81 mov ecx, [0x00921F14]
    c.esp = c.esp + 0x4u;  // 00661C87 add esp, 0x04
    c.eax = 0u;  // 00661C8A xor eax, eax
    c.ecx = c.ecx - 1u;  // 00661C8C dec ecx
loc_00661C8D:
    W32(0x921F44u, c.eax);  // 00661C8D mov [0x00921F44], eax
    W32(0x921F14u, c.ecx);  // 00661C92 mov [0x00921F14], ecx
loc_00661C98:
    c.ecx = R32(c.esp + 0x4u);  // 00661C98 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00661C9C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00661CA3 pop esi
    c.esp = c.esp + 0xCu;  // 00661CA4 add esp, 0x0C
    return Ret(c);  // 00661CA7 ret
}

// StaticHashMap_921F48_CreateOrDestroy_PIANLUPO (00661CB0): (byte destroy) with destroy 0 and no map at [0x00921F48] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921F14] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00921F48] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F48_CreateOrDestroy_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00661CB0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00661CB6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00661CBA push 0xFFFFFFFF
    Push(c, 0x35884Bu);  // 00661CBC push 0x35884B
    Push(c, c.eax);  // 00661CC1 push eax
    c.eax = R32(0x921F48u);  // 00661CC2 mov eax, [0x00921F48]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00661CC9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00661CD0 push esi
    if (ua == 0) {  // 00661CD1 jnz 0x00661D1E
        if ((c.ecx & 0xFF) != 0) goto loc_00661D48;  // 00661CD5 jnz 0x00661D48
        Push(c, 0x4u);  // 00661CD7 push 0x04
        Push(c, 0x28u);  // 00661CD9 push 0x28
        CallAt(c, 0x002FB3D0, 0x00661CE0);  // 00661CDB call 0x002FB3D0
        c.esi = c.eax;  // 00661CE0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00661CE2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00661CE5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00661CEB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00661CF3 jz 0x00661D11
            c.eax = c.esp + 0x14u;  // 00661CF5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00661CF9 push eax
            c.ecx = c.esp + 0x18u;  // 00661CFA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00661CFE push ecx
            c.ecx = c.esi;  // 00661CFF mov ecx, esi
            CallAt(c, 0x00463180, 0x00661D06);  // 00661D01 call 0x00463180
            c.ecx = R32(0x921F14u);  // 00661D06 mov ecx, [0x00921F14]
            c.eax = c.esi;  // 00661D0C mov eax, esi
            c.ecx = c.ecx + 1u;  // 00661D0E inc ecx
            goto loc_00661D3D;  // 00661D0F jmp 0x00661D3D
        }
        c.ecx = R32(0x921F14u);  // 00661D11 mov ecx, [0x00921F14]
        c.esi = 0u;  // 00661D17 xor esi, esi
        c.eax = c.esi;  // 00661D19 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00661D1B inc ecx
        goto loc_00661D3D;  // 00661D1C jmp 0x00661D3D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00661D48;  // 00661D20 jz 0x00661D48
    c.ecx = c.eax;  // 00661D22 mov ecx, eax
    c.esi = c.eax;  // 00661D24 mov esi, eax
    CallAt(c, 0x00462500, 0x00661D2B);  // 00661D26 call 0x00462500
    Push(c, c.esi);  // 00661D2B push esi
    CallAt(c, 0x002F5E10, 0x00661D31);  // 00661D2C call 0x002F5E10
    c.ecx = R32(0x921F14u);  // 00661D31 mov ecx, [0x00921F14]
    c.esp = c.esp + 0x4u;  // 00661D37 add esp, 0x04
    c.eax = 0u;  // 00661D3A xor eax, eax
    c.ecx = c.ecx - 1u;  // 00661D3C dec ecx
loc_00661D3D:
    W32(0x921F48u, c.eax);  // 00661D3D mov [0x00921F48], eax
    W32(0x921F14u, c.ecx);  // 00661D42 mov [0x00921F14], ecx
loc_00661D48:
    c.ecx = R32(c.esp + 0x4u);  // 00661D48 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00661D4C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00661D53 pop esi
    c.esp = c.esp + 0xCu;  // 00661D54 add esp, 0x0C
    return Ret(c);  // 00661D57 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00603E10) { decomp::BroLvl_pianlupo_Nop_603E10(ctx); }
DECOMP_FUNC(00607530) { decomp::BroLvl_pianlupo_Nop_607530(ctx); }
DECOMP_FUNC(00607700) { decomp::BroLvl_pianlupo_EntDelete(ctx); }
DECOMP_FUNC(00608560) { decomp::BroLvl_pianlupo_Nop_608560(ctx); }
DECOMP_FUNC(00608F10) { decomp::BroLvl_pianlupo_StaticByKey(ctx); }
DECOMP_FUNC(00609CC0) { decomp::BroLvl_pianlupo_LevelApi_Empty74(ctx); }
DECOMP_FUNC(00609E60) { decomp::BroLvl_pianlupo_LevelApi_Empty74_609E60(ctx); }
DECOMP_FUNC(00609E70) { decomp::BroLvl_pianlupo_LevelApi_BothTrue(ctx); }
DECOMP_FUNC(0060A100) { decomp::BroLvl_pianlupo_LevelApi_AnimHandle(ctx); }
DECOMP_FUNC(0060A130) { decomp::BroLvl_pianlupo_Nop_60A130(ctx); }
DECOMP_FUNC(0060A140) { decomp::BroLvl_pianlupo_Nop_60A140(ctx); }
DECOMP_FUNC(0060A1A0) { decomp::BroLvl_pianlupo_Nop_60A1A0(ctx); }
DECOMP_FUNC(006121C0) { decomp::ScrField_drive_state_PIANLUPO(ctx); }
DECOMP_FUNC(00612200) { decomp::BroLvl_pianlupo_GetEntKey8DC89B75(ctx); }
DECOMP_FUNC(00612280) { decomp::ScrField_8D3BA799_PIANLUPO(ctx); }
DECOMP_FUNC(006122C0) { decomp::ScrField_0B086F30_PIANLUPO(ctx); }
DECOMP_FUNC(00612310) { decomp::ScrField_003B40C4_PIANLUPO(ctx); }
DECOMP_FUNC(006123F0) { decomp::ScrField_011452C7_PIANLUPO(ctx); }
DECOMP_FUNC(00612440) { decomp::ScrField_E0854EEF_PIANLUPO(ctx); }
DECOMP_FUNC(00612480) { decomp::ScrField_E0854EEF_IsDefined_PIANLUPO(ctx); }
DECOMP_FUNC(006124E0) { decomp::BroLvl_pianlupo_GetEntKey555635D6(ctx); }
DECOMP_FUNC(006125A0) { decomp::ScrField_4C202FDE_PIANLUPO(ctx); }
DECOMP_FUNC(006125F0) { decomp::ScrField_8ECBBB75_PIANLUPO(ctx); }
DECOMP_FUNC(00612640) { decomp::BroLvl_pianlupo_EntFlag8ECBBB75(ctx); }
DECOMP_FUNC(006126A0) { decomp::ScrField_E3659D25_PIANLUPO(ctx); }
DECOMP_FUNC(00612730) { decomp::ScrField_33227998_PIANLUPO(ctx); }
DECOMP_FUNC(006127C0) { decomp::BroLvl_pianlupo_InitEntKeyFD2768EA(ctx); }
DECOMP_FUNC(00612800) { decomp::ScrField_FD2768EA_IsSet_PIANLUPO(ctx); }
DECOMP_FUNC(006128A0) { decomp::ScrField_09D222D1_PIANLUPO(ctx); }
DECOMP_FUNC(006128E0) { decomp::ScrField_662486E7_PIANLUPO(ctx); }
DECOMP_FUNC(00612920) { decomp::ScrField_028E36D6_PIANLUPO(ctx); }
DECOMP_FUNC(00619B60) { decomp::BroLvl_pianlupo_StartThread611E40(ctx); }
DECOMP_FUNC(00627B10) { decomp::BroLvl_pianlupo_GetEntKey0001CD93(ctx); }
DECOMP_FUNC(00627B40) { decomp::BroLvl_pianlupo_GetEntKeyB910AEBA(ctx); }
DECOMP_FUNC(0062FBB0) { decomp::BroLvl_pianlupo_GetEntKey828396C6(ctx); }
DECOMP_FUNC(0062FBE0) { decomp::BroLvl_pianlupo_GetEntKey6C6AD902(ctx); }
DECOMP_FUNC(0062FC10) { decomp::ScrField_6C6AD902_IsDefined_PIANLUPO(ctx); }
DECOMP_FUNC(0062FC80) { decomp::BroLvl_pianlupo_GetEntKey17930C9C(ctx); }
DECOMP_FUNC(006443D0) { decomp::BroLvl_pianlupo_StartThread643240(ctx); }
DECOMP_FUNC(0065A090) { decomp::BroLvl_pianlupo_SetVarAccessors(ctx); }
DECOMP_FUNC(0065BB30) { decomp::BroLvl_pianlupo_Shutdown(ctx); }
DECOMP_FUNC(0065FA70) { decomp::BroLvl_pianlupo_SetVtable7F48C4(ctx); }
DECOMP_FUNC(0065FB80) { decomp::AeThreadFunctor4_ent_u_str_u_PIANLUPO_Ctor(ctx); }
DECOMP_FUNC(0065FF50) { decomp::AeThreadFunctor3_ent_i_f_Invoke_PIANLUPO(ctx); }
DECOMP_FUNC(00660090) { decomp::Scr_StartThread_ent_str_f_f_PIANLUPO(ctx); }
DECOMP_FUNC(00660120) { decomp::Scr_StartThread_ent_str_f_f_PIANLUPO_660120(ctx); }
DECOMP_FUNC(006601B0) { decomp::Scr_StartThread_ent_str_f_f_PIANLUPO_6601B0(ctx); }
DECOMP_FUNC(00660240) { decomp::Scr_StartThread_ent_ent_f_f_PIANLUPO(ctx); }
DECOMP_FUNC(00660320) { decomp::Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO(ctx); }
DECOMP_FUNC(006603C0) { decomp::Scr_StartThread_ent_str_f_f_PIANLUPO_6603C0(ctx); }
DECOMP_FUNC(00660450) { decomp::Scr_StartThread_ent_ent_ent_PIANLUPO(ctx); }
DECOMP_FUNC(006604B0) { decomp::Scr_StartThread_ent_ent_ent_PIANLUPO_6604B0(ctx); }
DECOMP_FUNC(00660650) { decomp::BroLvl_pianlupo_Return2(ctx); }
DECOMP_FUNC(00660660) { decomp::BroLvl_pianlupo_DeletingDtor7F48C4(ctx); }
DECOMP_FUNC(00660680) { decomp::AeThreadFunctor_PIANLUPO_DeletingDtor(ctx); }
DECOMP_FUNC(006606A0) { decomp::AeThreadFunctor_PIANLUPO_Dtor(ctx); }
DECOMP_FUNC(006606F0) { decomp::AeThreadFunctor_PIANLUPO_DeletingDtor_6606F0(ctx); }
DECOMP_FUNC(00660710) { decomp::BroLvl_pianlupo_Dtor_String10(ctx); }
DECOMP_FUNC(00660760) { decomp::AeThreadFunctor_PIANLUPO_DeletingDtor_660760(ctx); }
DECOMP_FUNC(006607D0) { decomp::AeThreadFunctor_PIANLUPO_DeletingDtor_6607D0(ctx); }
DECOMP_FUNC(00660840) { decomp::AeThreadFunctor_PIANLUPO_DeletingDtor_660840(ctx); }
DECOMP_FUNC(006608B0) { decomp::AeThreadFunctor_PIANLUPO_DeletingDtor_6608B0(ctx); }
DECOMP_FUNC(006608D0) { decomp::BroLvl_pianlupo_SetVtable7F48D4(ctx); }
DECOMP_FUNC(006608E0) { decomp::BroLvl_pianlupo_KeyTable_SetArrayCopy(ctx); }
DECOMP_FUNC(00660960) { decomp::BroLvl_pianlupo_KeyTable_GetArrayOrAdd(ctx); }
DECOMP_FUNC(00660A50) { decomp::BroLvl_pianlupo_NewArrayCopy_52D4A0(ctx); }
DECOMP_FUNC(00660D50) { decomp::AeThreadFunctor_PIANLUPO_DeletingDtor_660D50(ctx); }
DECOMP_FUNC(00660D70) { decomp::AeThreadFunctor_PIANLUPO_Dtor_6(ctx); }
DECOMP_FUNC(00660DC0) { decomp::AeThreadFunctor_PIANLUPO_DeletingDtor_660DC0(ctx); }
DECOMP_FUNC(00660FA0) { decomp::StaticHashMap_921F1C_CreateOrDestroy_PIANLUPO(ctx); }
DECOMP_FUNC(00661050) { decomp::StaticHashMap_921F20_CreateOrDestroy_PIANLUPO(ctx); }
DECOMP_FUNC(00661100) { decomp::StaticHashMap_921F24_CreateOrDestroy_PIANLUPO(ctx); }
DECOMP_FUNC(006611B0) { decomp::StaticHashMap_921F28_CreateOrDestroy_PIANLUPO(ctx); }
DECOMP_FUNC(00661260) { decomp::StaticHashMap_921F2C_CreateOrDestroy_PIANLUPO(ctx); }
DECOMP_FUNC(00661310) { decomp::StaticHashMap_921F30_CreateOrDestroy_PIANLUPO(ctx); }
DECOMP_FUNC(006613C0) { decomp::StaticHashMap_921F34_CreateOrDestroy_PIANLUPO(ctx); }
DECOMP_FUNC(00661470) { decomp::StaticHashMap_921F38_CreateOrDestroy_PIANLUPO(ctx); }
DECOMP_FUNC(00661520) { decomp::StaticHashMap_00921F1C_SetString_PIANLUPO(ctx); }
DECOMP_FUNC(006615E0) { decomp::StaticHashMap_00921F1C_Get_PIANLUPO(ctx); }
DECOMP_FUNC(00661680) { decomp::BroLvl_pianlupo_VarsA_Set(ctx); }
DECOMP_FUNC(006616C0) { decomp::BroLvl_pianlupo_VarsA_Get(ctx); }
DECOMP_FUNC(006616F0) { decomp::BroLvl_pianlupo_VarsB_SetFloat(ctx); }
DECOMP_FUNC(00661740) { decomp::BroLvl_pianlupo_VarsB_GetFloat(ctx); }
DECOMP_FUNC(00661770) { decomp::BroLvl_pianlupo_VarsA_Set_661770(ctx); }
DECOMP_FUNC(006617B0) { decomp::BroLvl_pianlupo_VarsC_Get(ctx); }
DECOMP_FUNC(006617E0) { decomp::StaticHashMap_00921F2C_SetString_PIANLUPO(ctx); }
DECOMP_FUNC(006618A0) { decomp::StaticHashMap_00921F2C_Get_PIANLUPO(ctx); }
DECOMP_FUNC(00661940) { decomp::BroLvl_pianlupo_VarsA_Set_661940(ctx); }
DECOMP_FUNC(00661980) { decomp::BroLvl_pianlupo_VarsA_Get_661980(ctx); }
DECOMP_FUNC(006619B0) { decomp::BroLvl_pianlupo_VarsB_SetFloat_6619B0(ctx); }
DECOMP_FUNC(00661A00) { decomp::BroLvl_pianlupo_VarsB_GetFloat_661A00(ctx); }
DECOMP_FUNC(00661A30) { decomp::BroLvl_pianlupo_VarsA_Set_661A30(ctx); }
DECOMP_FUNC(00661A70) { decomp::BroLvl_pianlupo_VarsC_Get_661A70(ctx); }
DECOMP_FUNC(00661AA0) { decomp::StaticHashMap_921F3C_CreateOrDestroy_PIANLUPO(ctx); }
DECOMP_FUNC(00661B50) { decomp::StaticHashMap_921F40_CreateOrDestroy_PIANLUPO(ctx); }
DECOMP_FUNC(00661C00) { decomp::StaticHashMap_921F44_CreateOrDestroy_PIANLUPO(ctx); }
DECOMP_FUNC(00661CB0) { decomp::StaticHashMap_921F48_CreateOrDestroy_PIANLUPO(ctx); }
