// script / KASSPASS mission section, agent 1 round 50: the kasspass level script's functions whose code is the same, instruction
// for instruction, as a PROLOGUE or ORAN function decompiled in rounds 38-48 (only the addresses differ: the section's own
// callees, globals, keys and vtables), drafted by tools/decomp/draft.py and reviewed against the game's listing (each
// line keeps the instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kasspass_Nop_4EAC70 (004EAC70): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kasspass_Nop_4EAC70(X86Context& c) {
    return Ret(c);  // 004EAC70 ret
}

// BroLvl_kasspass_Nop_4EAC90 (004EAC90): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kasspass_Nop_4EAC90(X86Context& c) {
    return Ret(c);  // 004EAC90 ret
}

// BroLvl_kasspass_Nop_4EACA0 (004EACA0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kasspass_Nop_4EACA0(X86Context& c) {
    return Ret(c);  // 004EACA0 ret
}

// BroLvl_kasspass_Nop_4EACB0 (004EACB0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kasspass_Nop_4EACB0(X86Context& c) {
    return Ret(c);  // 004EACB0 ret
}

// BroLvl_kasspass_ReleaseArgString (004EACC0): (s) the script string argument at [esp+4] released (tail jump to ScriptString_Release) (the same code as BroLvl_prologue_ReleaseArgString, 0x0045BC10, of PROLOGUE)
void BroLvl_kasspass_ReleaseArgString(X86Context& c) {
    c.ecx = c.esp + 0x4u;  // 004EACC0 lea ecx, [esp+0x04]
    return Jump(c, 0x0011D640);  // 004EACC4 jmp 0x0011D640
}

// BroLvl_kasspass_ReleaseArgString_4EACD0 (004EACD0): (s) the script string argument at [esp+4] released (tail jump to ScriptString_Release) (the same code as BroLvl_prologue_ReleaseArgString, 0x0045BC10, of PROLOGUE)
void BroLvl_kasspass_ReleaseArgString_4EACD0(X86Context& c) {
    c.ecx = c.esp + 0x4u;  // 004EACD0 lea ecx, [esp+0x04]
    return Jump(c, 0x0011D640);  // 004EACD4 jmp 0x0011D640
}

// BroLvl_kasspass_Nop_4EACE0 (004EACE0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kasspass_Nop_4EACE0(X86Context& c) {
    return Ret(c);  // 004EACE0 ret
}

// BroLvl_kasspass_ReleaseArgString_4EACF0 (004EACF0): (s) the script string argument at [esp+4] released (tail jump to ScriptString_Release) (the same code as BroLvl_prologue_ReleaseArgString, 0x0045BC10, of PROLOGUE)
void BroLvl_kasspass_ReleaseArgString_4EACF0(X86Context& c) {
    c.ecx = c.esp + 0x4u;  // 004EACF0 lea ecx, [esp+0x04]
    return Jump(c, 0x0011D640);  // 004EACF4 jmp 0x0011D640
}

// BroLvl_kasspass_Nop_4EAD00 (004EAD00): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kasspass_Nop_4EAD00(X86Context& c) {
    return Ret(c);  // 004EAD00 ret
}

// BroLvl_kasspass_Nop_4EAD10 (004EAD10): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kasspass_Nop_4EAD10(X86Context& c) {
    return Ret(c);  // 004EAD10 ret
}

// BroLvl_kasspass_Nop_4EAD20 (004EAD20): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kasspass_Nop_4EAD20(X86Context& c) {
    return Ret(c);  // 004EAD20 ret
}

// BroLvl_kasspass_Nop_4EAD30 (004EAD30): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kasspass_Nop_4EAD30(X86Context& c) {
    return Ret(c);  // 004EAD30 ret
}

// BroLvl_kasspass_Nop_4EAD40 (004EAD40): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kasspass_Nop_4EAD40(X86Context& c) {
    return Ret(c);  // 004EAD40 ret
}

// BroLvl_kasspass_Nop_4EAFC0 (004EAFC0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kasspass_Nop_4EAFC0(X86Context& c) {
    return Ret(c);  // 004EAFC0 ret
}

// BroLvl_kasspass_Nop_4EAFD0 (004EAFD0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kasspass_Nop_4EAFD0(X86Context& c) {
    return Ret(c);  // 004EAFD0 ret
}

// BroLvl_kasspass_Nop_4EB3B0 (004EB3B0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kasspass_Nop_4EB3B0(X86Context& c) {
    return Ret(c);  // 004EB3B0 ret
}

// BroLvl_kasspass_StaticByKey (004EBFC0): (ecx key, eax out*, edx value) for the keys 0x3D02BA6A, 0x39402D4E, 0x8EE36DB4 and 0xCE6510D4 (the words at 0x8C8210, 0x8C81F8, 0x8C821C, 0x8C8204): with out, *out and the result set to the word; without, the word set to value and value returned; other keys 0 (the same code as BroLvl_oran_StaticByKey, 0x00468580, of ORAN)
void BroLvl_kasspass_StaticByKey(X86Context& c) {
    if (c.ecx <= 0xB90E5298u) {  // 004EBFC6 jnbe 0x004EC02B
        if (c.ecx != 0xB90E5298u) {  // 004EBFC8 jz 0x004EC010
            if (c.ecx != 0x60D11A2Eu) {  // 004EBFD0 jz 0x004EBFF5
                if (c.ecx != 0xA4CC148Au) goto loc_004EC033;  // 004EBFD8 jnz 0x004EC033
                if (c.eax != 0) {  // 004EBFDC jz 0x004EBFEC
                    c.ecx = R32(0x8C8210u);  // 004EBFDE mov ecx, [0x008C8210]
                    W32(c.eax, c.ecx);  // 004EBFE4 mov [eax], ecx
                    c.eax = R32(0x8C8210u);  // 004EBFE6 mov eax, [0x008C8210]
                    return Ret(c);  // 004EBFEB ret
                }
                W32(0x8C8210u, c.edx);  // 004EBFEC mov [0x008C8210], edx
                c.eax = c.edx;  // 004EBFF2 mov eax, edx
                return Ret(c);  // 004EBFF4 ret
            }
            if (c.eax != 0) {  // 004EBFF7 jz 0x004EC007
                c.edx = R32(0x8C81F8u);  // 004EBFF9 mov edx, [0x008C81F8]
                W32(c.eax, c.edx);  // 004EBFFF mov [eax], edx
                c.eax = R32(0x8C81F8u);  // 004EC001 mov eax, [0x008C81F8]
                return Ret(c);  // 004EC006 ret
            }
            W32(0x8C81F8u, c.edx);  // 004EC007 mov [0x008C81F8], edx
            c.eax = c.edx;  // 004EC00D mov eax, edx
            return Ret(c);  // 004EC00F ret
        }
        if (c.eax != 0) {  // 004EC012 jz 0x004EC022
            c.ecx = R32(0x8C821Cu);  // 004EC014 mov ecx, [0x008C821C]
            W32(c.eax, c.ecx);  // 004EC01A mov [eax], ecx
            c.eax = R32(0x8C821Cu);  // 004EC01C mov eax, [0x008C821C]
            return Ret(c);  // 004EC021 ret
        }
        W32(0x8C821Cu, c.edx);  // 004EC022 mov [0x008C821C], edx
        c.eax = c.edx;  // 004EC028 mov eax, edx
        return Ret(c);  // 004EC02A ret
    }
    if (c.ecx == 0xE1168BB9u) goto loc_004EC036;  // 004EC031 jz 0x004EC036
loc_004EC033:
    c.eax = 0u;  // 004EC033 xor eax, eax
    return Ret(c);  // 004EC035 ret
loc_004EC036:
    if (c.eax != 0) {  // 004EC038 jz 0x004EC048
        c.edx = R32(0x8C8204u);  // 004EC03A mov edx, [0x008C8204]
        W32(c.eax, c.edx);  // 004EC040 mov [eax], edx
        c.eax = R32(0x8C8204u);  // 004EC042 mov eax, [0x008C8204]
        return Ret(c);  // 004EC047 ret
    }
    W32(0x8C8204u, c.edx);  // 004EC048 mov [0x008C8204], edx
    c.eax = c.edx;  // 004EC04E mov eax, edx
    return Ret(c);  // 004EC050 ret
}

// BroLvl_kasspass_LevelApi_Empty74 (004ED350): the level callback at +0x74: a tail jump to BroScr_EmptyFunc_77 (0x124AA0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_kasspass_LevelApi_Empty74(X86Context& c) {
    return Jump(c, 0x00124AA0);  // 004ED350 jmp 0x00124AA0
}

// BroLvl_kasspass_LevelApi_Empty74_4ED4E0 (004ED4E0): the level callback at +0x74: a tail jump to 0x124BC0 (0x124BC0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_kasspass_LevelApi_Empty74_4ED4E0(X86Context& c) {
    return Jump(c, 0x00124BC0);  // 004ED4E0 jmp 0x00124BC0
}

// BroLvl_kasspass_LevelApi_BothTrue (004ED4F0): the level callback at +0x5C: BroScr_ReturnTrue_2 (0x124BD0) called twice, al 1 when the second answers true (its low byte not 0), else 0 (the same code as BroLvl_prologue_LevelApi_BothTrue, 0x0041B890, of PROLOGUE)
void BroLvl_kasspass_LevelApi_BothTrue(X86Context& c) {
    CallAt(c, 0x00124BD0, 0x004ED4F5);  // 004ED4F0 call 0x00124BD0
    CallAt(c, 0x00124BD0, 0x004ED4FA);  // 004ED4F5 call 0x00124BD0
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 004ED4FC setnz al
    return Ret(c);  // 004ED4FF ret
}

// BroLvl_kasspass_LevelApi_AnimHandle (004ED760): the level callback at +0x58: (a, hi, b, lo) the function at 0x4ED360 with (a, b, 0, hi << 16 + lo); returns what that returns (the same code as BroLvl_prologue_LevelApi_AnimHandle, 0x0041B9B0, of PROLOGUE)
void BroLvl_kasspass_LevelApi_AnimHandle(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 004ED760 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x10u);  // 004ED764 mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 004ED768 mov ecx, [esp+0x0C]
    c.eax = c.eax << 16u;  // 004ED76C shl eax, 0x10
    c.eax = c.eax + c.edx;  // 004ED76F add eax, edx
    c.edx = R32(c.esp + 0x4u);  // 004ED771 mov edx, [esp+0x04]
    Push(c, c.eax);  // 004ED775 push eax
    Push(c, 0x0u);  // 004ED776 push 0x00
    Push(c, c.ecx);  // 004ED778 push ecx
    Push(c, c.edx);  // 004ED779 push edx
    CallAt(c, 0x004ED360, 0x004ED77F);  // 004ED77A call 0x004ED360
    c.esp = c.esp + 0x10u;  // 004ED77F add esp, 0x10
    return Ret(c);  // 004ED782 ret
}

// BroLvl_kasspass_Nop_4ED790 (004ED790): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kasspass_Nop_4ED790(X86Context& c) {
    return Ret(c);  // 004ED790 ret
}

// BroLvl_kasspass_Nop_4ED7A0 (004ED7A0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kasspass_Nop_4ED7A0(X86Context& c) {
    return Ret(c);  // 004ED7A0 ret
}

// BroLvl_kasspass_Nop_4ED800 (004ED800): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_kasspass_Nop_4ED800(X86Context& c) {
    return Ret(c);  // 004ED800 ret
}

// BroLvl_kasspass_Iface428AtEntOrigin (004EDEB0): (ent) the script interface's 0x922428 at the entity's origin (0x922B20) with 128, 2000 and 1.0 (the same code as BroLvl_prologue_Iface428AtEntOrigin, 0x00420B70, of PROLOGUE)
void BroLvl_kasspass_Iface428AtEntOrigin(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 004EDEB0 sub esp, 0x18
    c.eax = R32(c.esp + 0x1Cu);  // 004EDEB3 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 004EDEB7 push eax
    c.ecx = c.esp + 0x10u;  // 004EDEB8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004EDEBC push ecx
    CallAt(c, R32(0x922B20u), 0x004EDEC3);  // 004EDEBD call [0x00922B20]
    c.edx = R32(c.eax);  // 004EDEC3 mov edx, [eax]
    W32(c.esp + 0x8u, c.edx);  // 004EDEC5 mov [esp+0x08], edx
    c.ecx = R32(c.eax + 0x4u);  // 004EDEC9 mov ecx, [eax+0x04]
    Push(c, 0x3F800000u);  // 004EDECC push 0x3F800000
    W32(c.esp + 0x10u, c.ecx);  // 004EDED1 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x8u);  // 004EDED5 mov edx, [eax+0x08]
    Push(c, 0x44FA0000u);  // 004EDED8 push 0x44FA0000
    c.eax = c.esp + 0x10u;  // 004EDEDD lea eax, [esp+0x10]
    Push(c, 0x43000000u);  // 004EDEE1 push 0x43000000
    Push(c, c.eax);  // 004EDEE6 push eax
    W32(c.esp + 0x20u, c.edx);  // 004EDEE7 mov [esp+0x20], edx
    CallAt(c, R32(0x922428u), 0x004EDEF1);  // 004EDEEB call [0x00922428]
    c.esp = c.esp + 0x30u;  // 004EDEF1 add esp, 0x30
    return Ret(c);  // 004EDEF4 ret
}

// ScrField_80B65181_KASSPASS (004F2D20): (ent) key 0x80B65181 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_80B65181_KASSPASS(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004F2D20 mov eax, [esp+0x04]
    Push(c, c.esi);  // 004F2D24 push esi
    Push(c, c.eax);  // 004F2D25 push eax
    CallAt(c, 0x0011DB20, 0x004F2D2B);  // 004F2D26 call 0x0011DB20
    c.esi = c.eax;  // 004F2D2B mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F2D2D add esp, 0x04
    if (c.esi == 0) {  // 004F2D32 jnz 0x004F2D39
        c.esi = 0x922E94u;  // 004F2D34 mov esi, 0x922E94
    }
    Push(c, 0x80B65181u);  // 004F2D39 push 0x80B65181
    c.ecx = c.esi;  // 004F2D3E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F2D45);  // 004F2D40 call 0x0011DB70
    if (c.eax == 0) {  // 004F2D47 jnz 0x004F2D5B
        c.eax = R32(0x922EC0u);  // 004F2D49 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 004F2D4E push eax
        Push(c, 0x80B65181u);  // 004F2D4F push 0x80B65181
        c.ecx = c.esi;  // 004F2D54 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F2D5B);  // 004F2D56 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004F2D5B pop esi
    return Ret(c);  // 004F2D5C ret
}

// ScrField_drive_state_KASSPASS (004F2D60): (ent) key 0xF895A04C of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EB4 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_drive_state_KASSPASS(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004F2D60 mov eax, [esp+0x04]
    Push(c, c.esi);  // 004F2D64 push esi
    Push(c, c.eax);  // 004F2D65 push eax
    CallAt(c, 0x0011DB20, 0x004F2D6B);  // 004F2D66 call 0x0011DB20
    c.esi = c.eax;  // 004F2D6B mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F2D6D add esp, 0x04
    if (c.esi == 0) {  // 004F2D72 jnz 0x004F2D79
        c.esi = 0x922E94u;  // 004F2D74 mov esi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 004F2D79 push 0xF895A04C
    c.ecx = c.esi;  // 004F2D7E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F2D85);  // 004F2D80 call 0x0011DB70
    if (c.eax == 0) {  // 004F2D87 jnz 0x004F2D9B
        c.eax = R32(0x922EB4u);  // 004F2D89 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 004F2D8E push eax
        Push(c, 0xF895A04Cu);  // 004F2D8F push 0xF895A04C
        c.ecx = c.esi;  // 004F2D94 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F2D9B);  // 004F2D96 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004F2D9B pop esi
    return Ret(c);  // 004F2D9C ret
}

// ScrField_C4F429BA_KASSPASS (004F2DA0): (ent) key 0xC4F429BA of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_C4F429BA_KASSPASS(X86Context& c) {
    Push(c, c.ecx);  // 004F2DA0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004F2DA1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004F2DA5 push esi
    Push(c, c.eax);  // 004F2DA6 push eax
    CallAt(c, 0x0011DB20, 0x004F2DAC);  // 004F2DA7 call 0x0011DB20
    c.esi = c.eax;  // 004F2DAC mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F2DAE add esp, 0x04
    if (c.esi == 0) {  // 004F2DB3 jnz 0x004F2DBA
        c.esi = 0x922E94u;  // 004F2DB5 mov esi, 0x922E94
    }
    Push(c, 0xC4F429BAu);  // 004F2DBA push 0xC4F429BA
    c.ecx = c.esi;  // 004F2DBF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F2DC6);  // 004F2DC1 call 0x0011DB70
    if (c.eax == 0) {  // 004F2DC8 jnz 0x004F2DE5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004F2DCA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 004F2DD0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 004F2DD4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 004F2DD8 push edx
        Push(c, 0xC4F429BAu);  // 004F2DD9 push 0xC4F429BA
        c.ecx = c.esi;  // 004F2DDE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F2DE5);  // 004F2DE0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004F2DE5 pop esi
    c.ecx = Pop(c);  // 004F2DE6 pop ecx
    return Ret(c);  // 004F2DE7 ret
}

// ScrField_0B086F30_KASSPASS (004F2DF0): (ent) key 0x0B086F30 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_0B086F30_KASSPASS(X86Context& c) {
    Push(c, c.ecx);  // 004F2DF0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004F2DF1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004F2DF5 push esi
    Push(c, c.eax);  // 004F2DF6 push eax
    CallAt(c, 0x0011DB20, 0x004F2DFC);  // 004F2DF7 call 0x0011DB20
    c.esi = c.eax;  // 004F2DFC mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F2DFE add esp, 0x04
    if (c.esi == 0) {  // 004F2E03 jnz 0x004F2E0A
        c.esi = 0x922E94u;  // 004F2E05 mov esi, 0x922E94
    }
    Push(c, 0xB086F30u);  // 004F2E0A push 0xB086F30
    c.ecx = c.esi;  // 004F2E0F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F2E16);  // 004F2E11 call 0x0011DB70
    if (c.eax == 0) {  // 004F2E18 jnz 0x004F2E35
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004F2E1A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 004F2E20 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 004F2E24 mov edx, [esp+0x04]
        Push(c, c.edx);  // 004F2E28 push edx
        Push(c, 0xB086F30u);  // 004F2E29 push 0xB086F30
        c.ecx = c.esi;  // 004F2E2E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F2E35);  // 004F2E30 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004F2E35 pop esi
    c.ecx = Pop(c);  // 004F2E36 pop ecx
    return Ret(c);  // 004F2E37 ret
}

// ScrField_871ACD84_KASSPASS (004F2E40): (ent) key 0x871ACD84 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_871ACD84_KASSPASS(X86Context& c) {
    Push(c, c.ecx);  // 004F2E40 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004F2E41 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004F2E45 push esi
    Push(c, c.eax);  // 004F2E46 push eax
    CallAt(c, 0x0011DB20, 0x004F2E4C);  // 004F2E47 call 0x0011DB20
    c.esi = c.eax;  // 004F2E4C mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F2E4E add esp, 0x04
    if (c.esi == 0) {  // 004F2E53 jnz 0x004F2E5A
        c.esi = 0x922E94u;  // 004F2E55 mov esi, 0x922E94
    }
    Push(c, 0x871ACD84u);  // 004F2E5A push 0x871ACD84
    c.ecx = c.esi;  // 004F2E5F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F2E66);  // 004F2E61 call 0x0011DB70
    if (c.eax == 0) {  // 004F2E68 jnz 0x004F2E85
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004F2E6A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 004F2E70 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 004F2E74 mov edx, [esp+0x04]
        Push(c, c.edx);  // 004F2E78 push edx
        Push(c, 0x871ACD84u);  // 004F2E79 push 0x871ACD84
        c.ecx = c.esi;  // 004F2E7E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F2E85);  // 004F2E80 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004F2E85 pop esi
    c.ecx = Pop(c);  // 004F2E86 pop ecx
    return Ret(c);  // 004F2E87 ret
}

// ScrField_C8CE86D6_KASSPASS (004F2E90): (ent) key 0xC8CE86D6 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_C8CE86D6_KASSPASS(X86Context& c) {
    Push(c, c.ecx);  // 004F2E90 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004F2E91 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004F2E95 push esi
    Push(c, c.eax);  // 004F2E96 push eax
    CallAt(c, 0x0011DB20, 0x004F2E9C);  // 004F2E97 call 0x0011DB20
    c.esi = c.eax;  // 004F2E9C mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F2E9E add esp, 0x04
    if (c.esi == 0) {  // 004F2EA3 jnz 0x004F2EAA
        c.esi = 0x922E94u;  // 004F2EA5 mov esi, 0x922E94
    }
    Push(c, 0xC8CE86D6u);  // 004F2EAA push 0xC8CE86D6
    c.ecx = c.esi;  // 004F2EAF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F2EB6);  // 004F2EB1 call 0x0011DB70
    if (c.eax == 0) {  // 004F2EB8 jnz 0x004F2ED5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004F2EBA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 004F2EC0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 004F2EC4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 004F2EC8 push edx
        Push(c, 0xC8CE86D6u);  // 004F2EC9 push 0xC8CE86D6
        c.ecx = c.esi;  // 004F2ECE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F2ED5);  // 004F2ED0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004F2ED5 pop esi
    c.ecx = Pop(c);  // 004F2ED6 pop ecx
    return Ret(c);  // 004F2ED7 ret
}

// ScrField_801B0287_KASSPASS (004F2EE0): (ent) key 0x801B0287 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_801B0287_KASSPASS(X86Context& c) {
    Push(c, c.ecx);  // 004F2EE0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004F2EE1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004F2EE5 push esi
    Push(c, c.eax);  // 004F2EE6 push eax
    CallAt(c, 0x0011DB20, 0x004F2EEC);  // 004F2EE7 call 0x0011DB20
    c.esi = c.eax;  // 004F2EEC mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F2EEE add esp, 0x04
    if (c.esi == 0) {  // 004F2EF3 jnz 0x004F2EFA
        c.esi = 0x922E94u;  // 004F2EF5 mov esi, 0x922E94
    }
    Push(c, 0x801B0287u);  // 004F2EFA push 0x801B0287
    c.ecx = c.esi;  // 004F2EFF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F2F06);  // 004F2F01 call 0x0011DB70
    if (c.eax == 0) {  // 004F2F08 jnz 0x004F2F25
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004F2F0A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 004F2F10 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 004F2F14 mov edx, [esp+0x04]
        Push(c, c.edx);  // 004F2F18 push edx
        Push(c, 0x801B0287u);  // 004F2F19 push 0x801B0287
        c.ecx = c.esi;  // 004F2F1E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F2F25);  // 004F2F20 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004F2F25 pop esi
    c.ecx = Pop(c);  // 004F2F26 pop ecx
    return Ret(c);  // 004F2F27 ret
}

// ScrField_DE71049D_KASSPASS (004F2F30): (ent) key 0xDE71049D of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_DE71049D_KASSPASS(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004F2F30 mov eax, [esp+0x04]
    Push(c, c.esi);  // 004F2F34 push esi
    Push(c, c.eax);  // 004F2F35 push eax
    CallAt(c, 0x0011DB20, 0x004F2F3B);  // 004F2F36 call 0x0011DB20
    c.esi = c.eax;  // 004F2F3B mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F2F3D add esp, 0x04
    if (c.esi == 0) {  // 004F2F42 jnz 0x004F2F49
        c.esi = 0x922E94u;  // 004F2F44 mov esi, 0x922E94
    }
    Push(c, 0xDE71049Du);  // 004F2F49 push 0xDE71049D
    c.ecx = c.esi;  // 004F2F4E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F2F55);  // 004F2F50 call 0x0011DB70
    if (c.eax == 0) {  // 004F2F57 jnz 0x004F2F6B
        c.eax = R32(0x922EC0u);  // 004F2F59 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 004F2F5E push eax
        Push(c, 0xDE71049Du);  // 004F2F5F push 0xDE71049D
        c.ecx = c.esi;  // 004F2F64 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F2F6B);  // 004F2F66 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004F2F6B pop esi
    return Ret(c);  // 004F2F6C ret
}

// ScrField_991CE6DC_KASSPASS (004F2F70): (ent) key 0x991CE6DC of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_991CE6DC_KASSPASS(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004F2F70 mov eax, [esp+0x04]
    Push(c, c.esi);  // 004F2F74 push esi
    Push(c, c.eax);  // 004F2F75 push eax
    CallAt(c, 0x0011DB20, 0x004F2F7B);  // 004F2F76 call 0x0011DB20
    c.esi = c.eax;  // 004F2F7B mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F2F7D add esp, 0x04
    if (c.esi == 0) {  // 004F2F82 jnz 0x004F2F89
        c.esi = 0x922E94u;  // 004F2F84 mov esi, 0x922E94
    }
    Push(c, 0x991CE6DCu);  // 004F2F89 push 0x991CE6DC
    c.ecx = c.esi;  // 004F2F8E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F2F95);  // 004F2F90 call 0x0011DB70
    if (c.eax == 0) {  // 004F2F97 jnz 0x004F2FAB
        c.eax = R32(0x922EC0u);  // 004F2F99 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 004F2F9E push eax
        Push(c, 0x991CE6DCu);  // 004F2F9F push 0x991CE6DC
        c.ecx = c.esi;  // 004F2FA4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F2FAB);  // 004F2FA6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004F2FAB pop esi
    return Ret(c);  // 004F2FAC ret
}

// ScrField_065544C4_KASSPASS (004F2FB0): (ent) key 0x065544C4 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_065544C4_KASSPASS(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004F2FB0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 004F2FB4 push esi
    Push(c, c.eax);  // 004F2FB5 push eax
    CallAt(c, 0x0011DB20, 0x004F2FBB);  // 004F2FB6 call 0x0011DB20
    c.esi = c.eax;  // 004F2FBB mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F2FBD add esp, 0x04
    if (c.esi == 0) {  // 004F2FC2 jnz 0x004F2FC9
        c.esi = 0x922E94u;  // 004F2FC4 mov esi, 0x922E94
    }
    Push(c, 0x65544C4u);  // 004F2FC9 push 0x65544C4
    c.ecx = c.esi;  // 004F2FCE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F2FD5);  // 004F2FD0 call 0x0011DB70
    if (c.eax == 0) {  // 004F2FD7 jnz 0x004F2FEB
        c.eax = R32(0x922EC0u);  // 004F2FD9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 004F2FDE push eax
        Push(c, 0x65544C4u);  // 004F2FDF push 0x65544C4
        c.ecx = c.esi;  // 004F2FE4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F2FEB);  // 004F2FE6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004F2FEB pop esi
    return Ret(c);  // 004F2FEC ret
}

// ScrField_C5DC77E2_KASSPASS (004F2FF0): (ent) key 0xC5DC77E2 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_C5DC77E2_KASSPASS(X86Context& c) {
    Push(c, c.ecx);  // 004F2FF0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004F2FF1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004F2FF5 push esi
    Push(c, c.eax);  // 004F2FF6 push eax
    CallAt(c, 0x0011DB20, 0x004F2FFC);  // 004F2FF7 call 0x0011DB20
    c.esi = c.eax;  // 004F2FFC mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F2FFE add esp, 0x04
    if (c.esi == 0) {  // 004F3003 jnz 0x004F300A
        c.esi = 0x922E94u;  // 004F3005 mov esi, 0x922E94
    }
    Push(c, 0xC5DC77E2u);  // 004F300A push 0xC5DC77E2
    c.ecx = c.esi;  // 004F300F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F3016);  // 004F3011 call 0x0011DB70
    if (c.eax == 0) {  // 004F3018 jnz 0x004F3035
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004F301A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 004F3020 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 004F3024 mov edx, [esp+0x04]
        Push(c, c.edx);  // 004F3028 push edx
        Push(c, 0xC5DC77E2u);  // 004F3029 push 0xC5DC77E2
        c.ecx = c.esi;  // 004F302E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F3035);  // 004F3030 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004F3035 pop esi
    c.ecx = Pop(c);  // 004F3036 pop ecx
    return Ret(c);  // 004F3037 ret
}

// ScrField_0D60D0AE_KASSPASS (004F3040): (ent) key 0xD60D0AE of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_0D60D0AE_KASSPASS(X86Context& c) {
    Push(c, c.ecx);  // 004F3040 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004F3041 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004F3045 push esi
    Push(c, c.eax);  // 004F3046 push eax
    CallAt(c, 0x0011DB20, 0x004F304C);  // 004F3047 call 0x0011DB20
    c.esi = c.eax;  // 004F304C mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F304E add esp, 0x04
    if (c.esi == 0) {  // 004F3053 jnz 0x004F305A
        c.esi = 0x922E94u;  // 004F3055 mov esi, 0x922E94
    }
    Push(c, 0xD60D0AEu);  // 004F305A push 0xD60D0AE
    c.ecx = c.esi;  // 004F305F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F3066);  // 004F3061 call 0x0011DB70
    if (c.eax == 0) {  // 004F3068 jnz 0x004F307F
        c.ecx = c.esp + 0x4u;  // 004F306A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 004F306E push ecx
        Push(c, 0xD60D0AEu);  // 004F306F push 0xD60D0AE
        c.ecx = c.esi;  // 004F3074 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 004F3076 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x004F307F);  // 004F307A call 0x00458E10
    }
    c.esi = Pop(c);  // 004F307F pop esi
    c.ecx = Pop(c);  // 004F3080 pop ecx
    return Ret(c);  // 004F3081 ret
}

// ScrField_D50635C7_KASSPASS (004F3090): (ent) key 0xD50635C7 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_D50635C7_KASSPASS(X86Context& c) {
    Push(c, c.ecx);  // 004F3090 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004F3091 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004F3095 push esi
    Push(c, c.eax);  // 004F3096 push eax
    CallAt(c, 0x0011DB20, 0x004F309C);  // 004F3097 call 0x0011DB20
    c.esi = c.eax;  // 004F309C mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F309E add esp, 0x04
    if (c.esi == 0) {  // 004F30A3 jnz 0x004F30AA
        c.esi = 0x922E94u;  // 004F30A5 mov esi, 0x922E94
    }
    Push(c, 0xD50635C7u);  // 004F30AA push 0xD50635C7
    c.ecx = c.esi;  // 004F30AF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F30B6);  // 004F30B1 call 0x0011DB70
    if (c.eax == 0) {  // 004F30B8 jnz 0x004F30D5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004F30BA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 004F30C0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 004F30C4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 004F30C8 push edx
        Push(c, 0xD50635C7u);  // 004F30C9 push 0xD50635C7
        c.ecx = c.esi;  // 004F30CE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F30D5);  // 004F30D0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004F30D5 pop esi
    c.ecx = Pop(c);  // 004F30D6 pop ecx
    return Ret(c);  // 004F30D7 ret
}

// BroLvl_kasspass_InitEntKeyFD2768EA (004F30E0): (ent) key 0xFD2768EA of the entity's script object (the empty table 0x922E94 when it has none) set to -1 (ScriptKeyTable_Set) when ScriptKeyTable_Find does not have it (the same code as BroLvl_prologue_InitEntKey714CEA67, 0x00422B60, of PROLOGUE)
void BroLvl_kasspass_InitEntKeyFD2768EA(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004F30E0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 004F30E4 push esi
    Push(c, c.eax);  // 004F30E5 push eax
    CallAt(c, 0x0011DB20, 0x004F30EB);  // 004F30E6 call 0x0011DB20
    c.esi = c.eax;  // 004F30EB mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F30ED add esp, 0x04
    if (c.esi == 0) {  // 004F30F2 jnz 0x004F30F9
        c.esi = 0x922E94u;  // 004F30F4 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004F30F9 push 0xFD2768EA
    c.ecx = c.esi;  // 004F30FE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F3105);  // 004F3100 call 0x0011DB70
    if (c.eax == 0) {  // 004F3107 jnz 0x004F3117
        Push(c, 0xFFFFFFFFu);  // 004F3109 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 004F310B push 0xFD2768EA
        c.ecx = c.esi;  // 004F3110 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F3117);  // 004F3112 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004F3117 pop esi
    return Ret(c);  // 004F3118 ret
}

// ScrField_FD2768EA_IsSet_KASSPASS (004F3120): (esi result; ent) *result = 1 when ent is valid (0x922214) with a script object holding key 0xFD2768EA not -1, else 0; returns result (the same code as ScrField_h714cea67_IsSet_PROLOGUE, 0x00422BA0, of PROLOGUE)
void ScrField_FD2768EA_IsSet_KASSPASS(X86Context& c) {
    Push(c, c.edi);  // 004F3120 push edi
    c.edi = R32(c.esp + 0x8u);  // 004F3121 mov edi, [esp+0x08]
    Push(c, c.edi);  // 004F3125 push edi
    CallAt(c, R32(0x922214u), 0x004F312C);  // 004F3126 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004F312C add esp, 0x04
    if (c.eax != 0) {  // 004F3131 jz 0x004F3140
        Push(c, c.edi);  // 004F3133 push edi
        CallAt(c, 0x0011DB20, 0x004F3139);  // 004F3134 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004F3139 add esp, 0x04
        if (c.eax != 0) goto loc_004F3147;  // 004F313E jnz 0x004F3147
    }
    W8(c.esi, uint8_t(0x0u));  // 004F3140 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 004F3143 mov eax, esi
    c.edi = Pop(c);  // 004F3145 pop edi
    return Ret(c);  // 004F3146 ret
loc_004F3147:
    Push(c, 0xFD2768EAu);  // 004F3147 push 0xFD2768EA
    c.ecx = c.eax;  // 004F314C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x004F3153);  // 004F314E call 0x0011DB70
    if (c.eax != 0) {  // 004F3155 jz 0x004F3165
        c.eax = R32(c.eax);  // 004F3157 mov eax, [eax]
        SetLow8(c.eax, (c.eax != 0xFFFFFFFFu) ? 1u : 0u);  // 004F315C setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 004F315F mov byte ptr [esi], al
        c.eax = c.esi;  // 004F3161 mov eax, esi
        c.edi = Pop(c);  // 004F3163 pop edi
        return Ret(c);  // 004F3164 ret
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 004F3165 or eax, 0xFFFFFFFF
    SetLow8(c.eax, (c.eax != 0xFFFFFFFFu) ? 1u : 0u);  // 004F316B setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 004F316E mov byte ptr [esi], al
    c.eax = c.esi;  // 004F3170 mov eax, esi
    c.edi = Pop(c);  // 004F3172 pop edi
    return Ret(c);  // 004F3173 ret
}

// BroLvl_kasspass_GetEntKeyF90AF32D (004F3180): (ent) the value of key 0xF90AF32D in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_kasspass_GetEntKeyF90AF32D(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004F3180 mov eax, [esp+0x04]
    Push(c, c.eax);  // 004F3184 push eax
    CallAt(c, 0x0011DB20, 0x004F318A);  // 004F3185 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004F318A add esp, 0x04
    if (c.eax == 0) {  // 004F318F jnz 0x004F3196
        c.eax = 0x922E94u;  // 004F3191 mov eax, 0x922E94
    }
    Push(c, 0xF90AF32Du);  // 004F3196 push 0xF90AF32D
    c.ecx = c.eax;  // 004F319B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x004F31A2);  // 004F319D call 0x00458DA0
    return Ret(c);  // 004F31A2 ret
}

// ScrField_65A4B507_KASSPASS (004F3200): (ent) key 0x65A4B507 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EB4 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_65A4B507_KASSPASS(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004F3200 mov eax, [esp+0x04]
    Push(c, c.esi);  // 004F3204 push esi
    Push(c, c.eax);  // 004F3205 push eax
    CallAt(c, 0x0011DB20, 0x004F320B);  // 004F3206 call 0x0011DB20
    c.esi = c.eax;  // 004F320B mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F320D add esp, 0x04
    if (c.esi == 0) {  // 004F3212 jnz 0x004F3219
        c.esi = 0x922E94u;  // 004F3214 mov esi, 0x922E94
    }
    Push(c, 0x65A4B507u);  // 004F3219 push 0x65A4B507
    c.ecx = c.esi;  // 004F321E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F3225);  // 004F3220 call 0x0011DB70
    if (c.eax == 0) {  // 004F3227 jnz 0x004F323B
        c.eax = R32(0x922EB4u);  // 004F3229 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 004F322E push eax
        Push(c, 0x65A4B507u);  // 004F322F push 0x65A4B507
        c.ecx = c.esi;  // 004F3234 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F323B);  // 004F3236 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004F323B pop esi
    return Ret(c);  // 004F323C ret
}

// ScrField_F1FEA246_KASSPASS (004F3240): (ent) key 0xF1FEA246 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_F1FEA246_KASSPASS(X86Context& c) {
    Push(c, c.ecx);  // 004F3240 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004F3241 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004F3245 push esi
    Push(c, c.eax);  // 004F3246 push eax
    CallAt(c, 0x0011DB20, 0x004F324C);  // 004F3247 call 0x0011DB20
    c.esi = c.eax;  // 004F324C mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F324E add esp, 0x04
    if (c.esi == 0) {  // 004F3253 jnz 0x004F325A
        c.esi = 0x922E94u;  // 004F3255 mov esi, 0x922E94
    }
    Push(c, 0xF1FEA246u);  // 004F325A push 0xF1FEA246
    c.ecx = c.esi;  // 004F325F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F3266);  // 004F3261 call 0x0011DB70
    if (c.eax == 0) {  // 004F3268 jnz 0x004F3285
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004F326A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 004F3270 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 004F3274 mov edx, [esp+0x04]
        Push(c, c.edx);  // 004F3278 push edx
        Push(c, 0xF1FEA246u);  // 004F3279 push 0xF1FEA246
        c.ecx = c.esi;  // 004F327E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F3285);  // 004F3280 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004F3285 pop esi
    c.ecx = Pop(c);  // 004F3286 pop ecx
    return Ret(c);  // 004F3287 ret
}

// ScrField_0B74E4E8_KASSPASS (004F3290): (ent) key 0x0B74E4E8 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_0B74E4E8_KASSPASS(X86Context& c) {
    Push(c, c.ecx);  // 004F3290 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004F3291 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004F3295 push esi
    Push(c, c.eax);  // 004F3296 push eax
    CallAt(c, 0x0011DB20, 0x004F329C);  // 004F3297 call 0x0011DB20
    c.esi = c.eax;  // 004F329C mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F329E add esp, 0x04
    if (c.esi == 0) {  // 004F32A3 jnz 0x004F32AA
        c.esi = 0x922E94u;  // 004F32A5 mov esi, 0x922E94
    }
    Push(c, 0xB74E4E8u);  // 004F32AA push 0xB74E4E8
    c.ecx = c.esi;  // 004F32AF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F32B6);  // 004F32B1 call 0x0011DB70
    if (c.eax == 0) {  // 004F32B8 jnz 0x004F32D5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004F32BA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 004F32C0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 004F32C4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 004F32C8 push edx
        Push(c, 0xB74E4E8u);  // 004F32C9 push 0xB74E4E8
        c.ecx = c.esi;  // 004F32CE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F32D5);  // 004F32D0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004F32D5 pop esi
    c.ecx = Pop(c);  // 004F32D6 pop ecx
    return Ret(c);  // 004F32D7 ret
}

// ScrField_0726AFFB_KASSPASS (004F32E0): (ent) key 0x726AFFB of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_0726AFFB_KASSPASS(X86Context& c) {
    Push(c, c.ecx);  // 004F32E0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004F32E1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004F32E5 push esi
    Push(c, c.eax);  // 004F32E6 push eax
    CallAt(c, 0x0011DB20, 0x004F32EC);  // 004F32E7 call 0x0011DB20
    c.esi = c.eax;  // 004F32EC mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F32EE add esp, 0x04
    if (c.esi == 0) {  // 004F32F3 jnz 0x004F32FA
        c.esi = 0x922E94u;  // 004F32F5 mov esi, 0x922E94
    }
    Push(c, 0x726AFFBu);  // 004F32FA push 0x726AFFB
    c.ecx = c.esi;  // 004F32FF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F3306);  // 004F3301 call 0x0011DB70
    if (c.eax == 0) {  // 004F3308 jnz 0x004F331F
        c.ecx = c.esp + 0x4u;  // 004F330A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 004F330E push ecx
        Push(c, 0x726AFFBu);  // 004F330F push 0x726AFFB
        c.ecx = c.esi;  // 004F3314 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 004F3316 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x004F331F);  // 004F331A call 0x00458E10
    }
    c.esi = Pop(c);  // 004F331F pop esi
    c.ecx = Pop(c);  // 004F3320 pop ecx
    return Ret(c);  // 004F3321 ret
}

// ScrField_3B666AE2_KASSPASS (004F3330): (ent) key 0x3B666AE2 of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_3B666AE2_KASSPASS(X86Context& c) {
    Push(c, c.ecx);  // 004F3330 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004F3331 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004F3335 push esi
    Push(c, c.eax);  // 004F3336 push eax
    CallAt(c, 0x0011DB20, 0x004F333C);  // 004F3337 call 0x0011DB20
    c.esi = c.eax;  // 004F333C mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F333E add esp, 0x04
    if (c.esi == 0) {  // 004F3343 jnz 0x004F334A
        c.esi = 0x922E94u;  // 004F3345 mov esi, 0x922E94
    }
    Push(c, 0x3B666AE2u);  // 004F334A push 0x3B666AE2
    c.ecx = c.esi;  // 004F334F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F3356);  // 004F3351 call 0x0011DB70
    if (c.eax == 0) {  // 004F3358 jnz 0x004F336F
        c.ecx = c.esp + 0x4u;  // 004F335A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 004F335E push ecx
        Push(c, 0x3B666AE2u);  // 004F335F push 0x3B666AE2
        c.ecx = c.esi;  // 004F3364 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 004F3366 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x004F336F);  // 004F336A call 0x00458E10
    }
    c.esi = Pop(c);  // 004F336F pop esi
    c.ecx = Pop(c);  // 004F3370 pop ecx
    return Ret(c);  // 004F3371 ret
}

// BroLvl_kasspass_StartThread4EDC40 (004FB550): a thread of 0x4EDC40 on the level object's (0x921DBC) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kasspass_StartThread4EDC40(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 004FB550 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004FB557 jz 0x004FB55E
        c.eax = c.eax + 0x4u;  // 004FB559 add eax, 0x04
        goto loc_004FB560;  // 004FB55C jmp 0x004FB560
    }
    c.eax = 0u;  // 004FB55E xor eax, eax
loc_004FB560:
    c.eax = R32(c.eax);  // 004FB560 mov eax, [eax]
    Push(c, c.ecx);  // 004FB562 push ecx
    c.ecx = c.esp;  // 004FB563 mov ecx, esp
    Push(c, 0x4EDC40u);  // 004FB565 push 0x4EDC40
    Push(c, 0x0u);  // 004FB56A push 0x00
    Push(c, 0x0u);  // 004FB56C push 0x00
    Push(c, 0x0u);  // 004FB56E push 0x00
    Push(c, 0x0u);  // 004FB570 push 0x00
    W32(c.ecx, c.eax);  // 004FB572 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x004FB579);  // 004FB574 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004FB579 add esp, 0x18
    return Ret(c);  // 004FB57C ret
}

// BroLvl_kasspass_StartThread4EF850 (004FEB60): a thread of 0x4EF850 on the level object's (0x921DBC) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kasspass_StartThread4EF850(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 004FEB60 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004FEB67 jz 0x004FEB6E
        c.eax = c.eax + 0x4u;  // 004FEB69 add eax, 0x04
        goto loc_004FEB70;  // 004FEB6C jmp 0x004FEB70
    }
    c.eax = 0u;  // 004FEB6E xor eax, eax
loc_004FEB70:
    c.eax = R32(c.eax);  // 004FEB70 mov eax, [eax]
    Push(c, c.ecx);  // 004FEB72 push ecx
    c.ecx = c.esp;  // 004FEB73 mov ecx, esp
    Push(c, 0x4EF850u);  // 004FEB75 push 0x4EF850
    Push(c, 0x0u);  // 004FEB7A push 0x00
    Push(c, 0x0u);  // 004FEB7C push 0x00
    Push(c, 0x0u);  // 004FEB7E push 0x00
    Push(c, 0x0u);  // 004FEB80 push 0x00
    W32(c.ecx, c.eax);  // 004FEB82 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x004FEB89);  // 004FEB84 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004FEB89 add esp, 0x18
    return Ret(c);  // 004FEB8C ret
}

// BroLvl_kasspass_StartThread4FE650 (00508800): a thread of 0x4FE650 on the level object's (0x921DBC) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kasspass_StartThread4FE650(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 00508800 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00508807 jz 0x0050880E
        c.eax = c.eax + 0x4u;  // 00508809 add eax, 0x04
        goto loc_00508810;  // 0050880C jmp 0x00508810
    }
    c.eax = 0u;  // 0050880E xor eax, eax
loc_00508810:
    c.eax = R32(c.eax);  // 00508810 mov eax, [eax]
    Push(c, c.ecx);  // 00508812 push ecx
    c.ecx = c.esp;  // 00508813 mov ecx, esp
    Push(c, 0x4FE650u);  // 00508815 push 0x4FE650
    Push(c, 0x0u);  // 0050881A push 0x00
    Push(c, 0x0u);  // 0050881C push 0x00
    Push(c, 0x0u);  // 0050881E push 0x00
    Push(c, 0x0u);  // 00508820 push 0x00
    W32(c.ecx, c.eax);  // 00508822 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00508829);  // 00508824 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00508829 add esp, 0x18
    return Ret(c);  // 0050882C ret
}

// BroLvl_kasspass_StartThread4FE710 (00508830): a thread of 0x4FE710 on the level object's (0x921DBC) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kasspass_StartThread4FE710(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 00508830 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00508837 jz 0x0050883E
        c.eax = c.eax + 0x4u;  // 00508839 add eax, 0x04
        goto loc_00508840;  // 0050883C jmp 0x00508840
    }
    c.eax = 0u;  // 0050883E xor eax, eax
loc_00508840:
    c.eax = R32(c.eax);  // 00508840 mov eax, [eax]
    Push(c, c.ecx);  // 00508842 push ecx
    c.ecx = c.esp;  // 00508843 mov ecx, esp
    Push(c, 0x4FE710u);  // 00508845 push 0x4FE710
    Push(c, 0x0u);  // 0050884A push 0x00
    Push(c, 0x0u);  // 0050884C push 0x00
    Push(c, 0x0u);  // 0050884E push 0x00
    Push(c, 0x0u);  // 00508850 push 0x00
    W32(c.ecx, c.eax);  // 00508852 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00508859);  // 00508854 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00508859 add esp, 0x18
    return Ret(c);  // 0050885C ret
}

// BroLvl_kasspass_StartThread4FEB90 (00508860): a thread of 0x4FEB90 on the level object's (0x921DBC) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kasspass_StartThread4FEB90(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 00508860 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00508867 jz 0x0050886E
        c.eax = c.eax + 0x4u;  // 00508869 add eax, 0x04
        goto loc_00508870;  // 0050886C jmp 0x00508870
    }
    c.eax = 0u;  // 0050886E xor eax, eax
loc_00508870:
    c.eax = R32(c.eax);  // 00508870 mov eax, [eax]
    Push(c, c.ecx);  // 00508872 push ecx
    c.ecx = c.esp;  // 00508873 mov ecx, esp
    Push(c, 0x4FEB90u);  // 00508875 push 0x4FEB90
    Push(c, 0x0u);  // 0050887A push 0x00
    Push(c, 0x0u);  // 0050887C push 0x00
    Push(c, 0x0u);  // 0050887E push 0x00
    Push(c, 0x0u);  // 00508880 push 0x00
    W32(c.ecx, c.eax);  // 00508882 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00508889);  // 00508884 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00508889 add esp, 0x18
    return Ret(c);  // 0050888C ret
}

// BroLvl_kasspass_StartThread501800 (005094C0): a thread of 0x501800 on the level object's (0x921DBC) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kasspass_StartThread501800(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 005094C0 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 005094C7 jz 0x005094CE
        c.eax = c.eax + 0x4u;  // 005094C9 add eax, 0x04
        goto loc_005094D0;  // 005094CC jmp 0x005094D0
    }
    c.eax = 0u;  // 005094CE xor eax, eax
loc_005094D0:
    c.eax = R32(c.eax);  // 005094D0 mov eax, [eax]
    Push(c, c.ecx);  // 005094D2 push ecx
    c.ecx = c.esp;  // 005094D3 mov ecx, esp
    Push(c, 0x501800u);  // 005094D5 push 0x501800
    Push(c, 0x0u);  // 005094DA push 0x00
    Push(c, 0x0u);  // 005094DC push 0x00
    Push(c, 0x0u);  // 005094DE push 0x00
    Push(c, 0x0u);  // 005094E0 push 0x00
    W32(c.ecx, c.eax);  // 005094E2 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x005094E9);  // 005094E4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005094E9 add esp, 0x18
    return Ret(c);  // 005094EC ret
}

// BroLvl_kasspass_StartThreads5021D0 (00509890): threads of 0x5021D0 and 0x4F5B50 on the level object's (0x921DBC) entity (+4, Scr_AddThreadImport) (the same code as BroLvl_oran_StartThreads4778E0, 0x0049F690, of ORAN)
void BroLvl_kasspass_StartThreads5021D0(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 00509890 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00509897 jz 0x0050989E
        c.ecx = c.eax + 0x4u;  // 00509899 lea ecx, [eax+0x04]
        goto loc_005098A0;  // 0050989C jmp 0x005098A0
    }
    c.ecx = 0u;  // 0050989E xor ecx, ecx
loc_005098A0:
    Push(c, c.ecx);  // 005098A0 push ecx
    c.ecx = R32(c.ecx);  // 005098A1 mov ecx, [ecx]
    c.eax = c.esp;  // 005098A3 mov eax, esp
    Push(c, 0x5021D0u);  // 005098A5 push 0x5021D0
    Push(c, 0x0u);  // 005098AA push 0x00
    Push(c, 0x0u);  // 005098AC push 0x00
    Push(c, 0x0u);  // 005098AE push 0x00
    Push(c, 0x0u);  // 005098B0 push 0x00
    W32(c.eax, c.ecx);  // 005098B2 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x005098B9);  // 005098B4 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 005098B9 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 005098BE add esp, 0x18
    if (c.eax != 0) {  // 005098C3 jz 0x005098CA
        c.eax = c.eax + 0x4u;  // 005098C5 add eax, 0x04
        goto loc_005098CC;  // 005098C8 jmp 0x005098CC
    }
    c.eax = 0u;  // 005098CA xor eax, eax
loc_005098CC:
    c.edx = R32(c.eax);  // 005098CC mov edx, [eax]
    Push(c, c.ecx);  // 005098CE push ecx
    c.ecx = c.esp;  // 005098CF mov ecx, esp
    Push(c, 0x4F5B50u);  // 005098D1 push 0x4F5B50
    Push(c, 0x0u);  // 005098D6 push 0x00
    Push(c, 0x0u);  // 005098D8 push 0x00
    Push(c, 0x0u);  // 005098DA push 0x00
    Push(c, 0x0u);  // 005098DC push 0x00
    W32(c.ecx, c.edx);  // 005098DE mov [ecx], edx
    CallAt(c, 0x0011A910, 0x005098E5);  // 005098E0 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005098E5 add esp, 0x18
    return Ret(c);  // 005098E8 ret
}

// BroLvl_kasspass_StartThread502750 (005098F0): a thread of 0x502750 on the level object's (0x921DBC) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kasspass_StartThread502750(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 005098F0 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 005098F7 jz 0x005098FE
        c.eax = c.eax + 0x4u;  // 005098F9 add eax, 0x04
        goto loc_00509900;  // 005098FC jmp 0x00509900
    }
    c.eax = 0u;  // 005098FE xor eax, eax
loc_00509900:
    c.eax = R32(c.eax);  // 00509900 mov eax, [eax]
    Push(c, c.ecx);  // 00509902 push ecx
    c.ecx = c.esp;  // 00509903 mov ecx, esp
    Push(c, 0x502750u);  // 00509905 push 0x502750
    Push(c, 0x0u);  // 0050990A push 0x00
    Push(c, 0x0u);  // 0050990C push 0x00
    Push(c, 0x0u);  // 0050990E push 0x00
    Push(c, 0x0u);  // 00509910 push 0x00
    W32(c.ecx, c.eax);  // 00509912 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00509919);  // 00509914 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00509919 add esp, 0x18
    return Ret(c);  // 0050991C ret
}

// BroLvl_kasspass_StartThread503C70 (00509EB0): a thread of 0x503C70 on the level object's (0x921DBC) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kasspass_StartThread503C70(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 00509EB0 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00509EB7 jz 0x00509EBE
        c.eax = c.eax + 0x4u;  // 00509EB9 add eax, 0x04
        goto loc_00509EC0;  // 00509EBC jmp 0x00509EC0
    }
    c.eax = 0u;  // 00509EBE xor eax, eax
loc_00509EC0:
    c.eax = R32(c.eax);  // 00509EC0 mov eax, [eax]
    Push(c, c.ecx);  // 00509EC2 push ecx
    c.ecx = c.esp;  // 00509EC3 mov ecx, esp
    Push(c, 0x503C70u);  // 00509EC5 push 0x503C70
    Push(c, 0x0u);  // 00509ECA push 0x00
    Push(c, 0x0u);  // 00509ECC push 0x00
    Push(c, 0x0u);  // 00509ECE push 0x00
    Push(c, 0x0u);  // 00509ED0 push 0x00
    W32(c.ecx, c.eax);  // 00509ED2 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00509ED9);  // 00509ED4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00509ED9 add esp, 0x18
    return Ret(c);  // 00509EDC ret
}

// BroLvl_kasspass_StartThread506400 (0050A280): a thread of 0x506400 on the level object's (0x921DBC) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kasspass_StartThread506400(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 0050A280 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 0050A287 jz 0x0050A28E
        c.eax = c.eax + 0x4u;  // 0050A289 add eax, 0x04
        goto loc_0050A290;  // 0050A28C jmp 0x0050A290
    }
    c.eax = 0u;  // 0050A28E xor eax, eax
loc_0050A290:
    c.eax = R32(c.eax);  // 0050A290 mov eax, [eax]
    Push(c, c.ecx);  // 0050A292 push ecx
    c.ecx = c.esp;  // 0050A293 mov ecx, esp
    Push(c, 0x506400u);  // 0050A295 push 0x506400
    Push(c, 0x0u);  // 0050A29A push 0x00
    Push(c, 0x0u);  // 0050A29C push 0x00
    Push(c, 0x0u);  // 0050A29E push 0x00
    Push(c, 0x0u);  // 0050A2A0 push 0x00
    W32(c.ecx, c.eax);  // 0050A2A2 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0050A2A9);  // 0050A2A4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0050A2A9 add esp, 0x18
    return Ret(c);  // 0050A2AC ret
}

// BroLvl_kasspass_StartThread506460 (0050A2B0): a thread of 0x506460 on the level object's (0x921DBC) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kasspass_StartThread506460(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 0050A2B0 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 0050A2B7 jz 0x0050A2BE
        c.eax = c.eax + 0x4u;  // 0050A2B9 add eax, 0x04
        goto loc_0050A2C0;  // 0050A2BC jmp 0x0050A2C0
    }
    c.eax = 0u;  // 0050A2BE xor eax, eax
loc_0050A2C0:
    c.eax = R32(c.eax);  // 0050A2C0 mov eax, [eax]
    Push(c, c.ecx);  // 0050A2C2 push ecx
    c.ecx = c.esp;  // 0050A2C3 mov ecx, esp
    Push(c, 0x506460u);  // 0050A2C5 push 0x506460
    Push(c, 0x0u);  // 0050A2CA push 0x00
    Push(c, 0x0u);  // 0050A2CC push 0x00
    Push(c, 0x0u);  // 0050A2CE push 0x00
    Push(c, 0x0u);  // 0050A2D0 push 0x00
    W32(c.ecx, c.eax);  // 0050A2D2 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0050A2D9);  // 0050A2D4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0050A2D9 add esp, 0x18
    return Ret(c);  // 0050A2DC ret
}

// BroLvl_kasspass_GetEntKeyE2C020D4 (0050B870): (ent) the value of key 0xE2C020D4 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_kasspass_GetEntKeyE2C020D4(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0050B870 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0050B874 push eax
    CallAt(c, 0x0011DB20, 0x0050B87A);  // 0050B875 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0050B87A add esp, 0x04
    if (c.eax == 0) {  // 0050B87F jnz 0x0050B886
        c.eax = 0x922E94u;  // 0050B881 mov eax, 0x922E94
    }
    Push(c, 0xE2C020D4u);  // 0050B886 push 0xE2C020D4
    c.ecx = c.eax;  // 0050B88B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0050B892);  // 0050B88D call 0x0045CD50
    return Ret(c);  // 0050B892 ret
}

// BroLvl_kasspass_GetEntKey2D315AF3 (0050B8A0): (ent) the value of key 0x2D315AF3 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_kasspass_GetEntKey2D315AF3(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0050B8A0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0050B8A4 push eax
    CallAt(c, 0x0011DB20, 0x0050B8AA);  // 0050B8A5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0050B8AA add esp, 0x04
    if (c.eax == 0) {  // 0050B8AF jnz 0x0050B8B6
        c.eax = 0x922E94u;  // 0050B8B1 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 0050B8B6 push 0x2D315AF3
    c.ecx = c.eax;  // 0050B8BB mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0050B8C2);  // 0050B8BD call 0x0045CD50
    return Ret(c);  // 0050B8C2 ret
}

// BroLvl_kasspass_StartThread5088F0 (0050C3F0): a thread of 0x5088F0 on the level object's (0x921DBC) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kasspass_StartThread5088F0(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 0050C3F0 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 0050C3F7 jz 0x0050C3FE
        c.eax = c.eax + 0x4u;  // 0050C3F9 add eax, 0x04
        goto loc_0050C400;  // 0050C3FC jmp 0x0050C400
    }
    c.eax = 0u;  // 0050C3FE xor eax, eax
loc_0050C400:
    c.eax = R32(c.eax);  // 0050C400 mov eax, [eax]
    Push(c, c.ecx);  // 0050C402 push ecx
    c.ecx = c.esp;  // 0050C403 mov ecx, esp
    Push(c, 0x5088F0u);  // 0050C405 push 0x5088F0
    Push(c, 0x0u);  // 0050C40A push 0x00
    Push(c, 0x0u);  // 0050C40C push 0x00
    Push(c, 0x0u);  // 0050C40E push 0x00
    Push(c, 0x0u);  // 0050C410 push 0x00
    W32(c.ecx, c.eax);  // 0050C412 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0050C419);  // 0050C414 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0050C419 add esp, 0x18
    return Ret(c);  // 0050C41C ret
}

// BroLvl_kasspass_StartThread50C420 (0050E700): a thread of 0x50C420 on the level object's (0x921DBC) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kasspass_StartThread50C420(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 0050E700 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 0050E707 jz 0x0050E70E
        c.eax = c.eax + 0x4u;  // 0050E709 add eax, 0x04
        goto loc_0050E710;  // 0050E70C jmp 0x0050E710
    }
    c.eax = 0u;  // 0050E70E xor eax, eax
loc_0050E710:
    c.eax = R32(c.eax);  // 0050E710 mov eax, [eax]
    Push(c, c.ecx);  // 0050E712 push ecx
    c.ecx = c.esp;  // 0050E713 mov ecx, esp
    Push(c, 0x50C420u);  // 0050E715 push 0x50C420
    Push(c, 0x0u);  // 0050E71A push 0x00
    Push(c, 0x0u);  // 0050E71C push 0x00
    Push(c, 0x0u);  // 0050E71E push 0x00
    Push(c, 0x0u);  // 0050E720 push 0x00
    W32(c.ecx, c.eax);  // 0050E722 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0050E729);  // 0050E724 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0050E729 add esp, 0x18
    return Ret(c);  // 0050E72C ret
}

// BroLvl_kasspass_StartThread50CAB0 (0050E730): a thread of 0x50CAB0 on the level object's (0x921DBC) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kasspass_StartThread50CAB0(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 0050E730 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 0050E737 jz 0x0050E73E
        c.eax = c.eax + 0x4u;  // 0050E739 add eax, 0x04
        goto loc_0050E740;  // 0050E73C jmp 0x0050E740
    }
    c.eax = 0u;  // 0050E73E xor eax, eax
loc_0050E740:
    c.eax = R32(c.eax);  // 0050E740 mov eax, [eax]
    Push(c, c.ecx);  // 0050E742 push ecx
    c.ecx = c.esp;  // 0050E743 mov ecx, esp
    Push(c, 0x50CAB0u);  // 0050E745 push 0x50CAB0
    Push(c, 0x0u);  // 0050E74A push 0x00
    Push(c, 0x0u);  // 0050E74C push 0x00
    Push(c, 0x0u);  // 0050E74E push 0x00
    Push(c, 0x0u);  // 0050E750 push 0x00
    W32(c.ecx, c.eax);  // 0050E752 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0050E759);  // 0050E754 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0050E759 add esp, 0x18
    return Ret(c);  // 0050E75C ret
}

// BroLvl_kasspass_StartThread510AD0 (00514300): a thread of 0x510AD0 on the level object's (0x921DBC) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kasspass_StartThread510AD0(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 00514300 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00514307 jz 0x0051430E
        c.eax = c.eax + 0x4u;  // 00514309 add eax, 0x04
        goto loc_00514310;  // 0051430C jmp 0x00514310
    }
    c.eax = 0u;  // 0051430E xor eax, eax
loc_00514310:
    c.eax = R32(c.eax);  // 00514310 mov eax, [eax]
    Push(c, c.ecx);  // 00514312 push ecx
    c.ecx = c.esp;  // 00514313 mov ecx, esp
    Push(c, 0x510AD0u);  // 00514315 push 0x510AD0
    Push(c, 0x0u);  // 0051431A push 0x00
    Push(c, 0x0u);  // 0051431C push 0x00
    Push(c, 0x0u);  // 0051431E push 0x00
    Push(c, 0x0u);  // 00514320 push 0x00
    W32(c.ecx, c.eax);  // 00514322 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00514329);  // 00514324 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00514329 add esp, 0x18
    return Ret(c);  // 0051432C ret
}

// BroLvl_kasspass_StartThread510CB0 (00514330): a thread of 0x510CB0 on the level object's (0x921DBC) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kasspass_StartThread510CB0(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 00514330 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00514337 jz 0x0051433E
        c.eax = c.eax + 0x4u;  // 00514339 add eax, 0x04
        goto loc_00514340;  // 0051433C jmp 0x00514340
    }
    c.eax = 0u;  // 0051433E xor eax, eax
loc_00514340:
    c.eax = R32(c.eax);  // 00514340 mov eax, [eax]
    Push(c, c.ecx);  // 00514342 push ecx
    c.ecx = c.esp;  // 00514343 mov ecx, esp
    Push(c, 0x510CB0u);  // 00514345 push 0x510CB0
    Push(c, 0x0u);  // 0051434A push 0x00
    Push(c, 0x0u);  // 0051434C push 0x00
    Push(c, 0x0u);  // 0051434E push 0x00
    Push(c, 0x0u);  // 00514350 push 0x00
    W32(c.ecx, c.eax);  // 00514352 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00514359);  // 00514354 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00514359 add esp, 0x18
    return Ret(c);  // 0051435C ret
}

// BroLvl_kasspass_StartThread514360 (00516070): a thread of 0x514360 on the level object's (0x921DBC) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kasspass_StartThread514360(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 00516070 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00516077 jz 0x0051607E
        c.eax = c.eax + 0x4u;  // 00516079 add eax, 0x04
        goto loc_00516080;  // 0051607C jmp 0x00516080
    }
    c.eax = 0u;  // 0051607E xor eax, eax
loc_00516080:
    c.eax = R32(c.eax);  // 00516080 mov eax, [eax]
    Push(c, c.ecx);  // 00516082 push ecx
    c.ecx = c.esp;  // 00516083 mov ecx, esp
    Push(c, 0x514360u);  // 00516085 push 0x514360
    Push(c, 0x0u);  // 0051608A push 0x00
    Push(c, 0x0u);  // 0051608C push 0x00
    Push(c, 0x0u);  // 0051608E push 0x00
    Push(c, 0x0u);  // 00516090 push 0x00
    W32(c.ecx, c.eax);  // 00516092 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00516099);  // 00516094 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00516099 add esp, 0x18
    return Ret(c);  // 0051609C ret
}

// BroLvl_kasspass_StartThread515DE0 (00516A20): a thread of 0x515DE0 on the level object's (0x921DBC) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kasspass_StartThread515DE0(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 00516A20 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00516A27 jz 0x00516A2E
        c.eax = c.eax + 0x4u;  // 00516A29 add eax, 0x04
        goto loc_00516A30;  // 00516A2C jmp 0x00516A30
    }
    c.eax = 0u;  // 00516A2E xor eax, eax
loc_00516A30:
    c.eax = R32(c.eax);  // 00516A30 mov eax, [eax]
    Push(c, c.ecx);  // 00516A32 push ecx
    c.ecx = c.esp;  // 00516A33 mov ecx, esp
    Push(c, 0x515DE0u);  // 00516A35 push 0x515DE0
    Push(c, 0x0u);  // 00516A3A push 0x00
    Push(c, 0x0u);  // 00516A3C push 0x00
    Push(c, 0x0u);  // 00516A3E push 0x00
    Push(c, 0x0u);  // 00516A40 push 0x00
    W32(c.ecx, c.eax);  // 00516A42 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00516A49);  // 00516A44 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00516A49 add esp, 0x18
    return Ret(c);  // 00516A4C ret
}

// BroLvl_kasspass_RunSetupAll (0051D700): 0x5195E0, 0x519FC0, 0x51A830, 0x51B060, 0x51B210, 0x51B3C0, 0x518F50, 0x518DD0, 0x51B570, 0x51AC40, 0x519480 and 0x51B7B0 called, then a tail jump to 0x51B700 (the same code as BroLvl_oran_RunSetupAll, 0x004A3440, of ORAN)
void BroLvl_kasspass_RunSetupAll(X86Context& c) {
    CallAt(c, 0x005195E0, 0x0051D705);  // 0051D700 call 0x005195E0
    CallAt(c, 0x00519FC0, 0x0051D70A);  // 0051D705 call 0x00519FC0
    CallAt(c, 0x0051A830, 0x0051D70F);  // 0051D70A call 0x0051A830
    CallAt(c, 0x0051B060, 0x0051D714);  // 0051D70F call 0x0051B060
    CallAt(c, 0x0051B210, 0x0051D719);  // 0051D714 call 0x0051B210
    CallAt(c, 0x0051B3C0, 0x0051D71E);  // 0051D719 call 0x0051B3C0
    CallAt(c, 0x00518F50, 0x0051D723);  // 0051D71E call 0x00518F50
    CallAt(c, 0x00518DD0, 0x0051D728);  // 0051D723 call 0x00518DD0
    CallAt(c, 0x0051B570, 0x0051D72D);  // 0051D728 call 0x0051B570
    CallAt(c, 0x0051AC40, 0x0051D732);  // 0051D72D call 0x0051AC40
    CallAt(c, 0x00519480, 0x0051D737);  // 0051D732 call 0x00519480
    CallAt(c, 0x0051B7B0, 0x0051D73C);  // 0051D737 call 0x0051B7B0
    return Jump(c, 0x0051B700);  // 0051D73C jmp 0x0051B700
}

// BroLvl_kasspass_SetVarAccessors (00520260): (table) the level variable accessors put in the table's slots +0x14 to +0x50 (0x5306E0 to 0x530C30) (the same code as BroLvl_prologue_SetVarAccessors, 0x004533D0, of PROLOGUE)
void BroLvl_kasspass_SetVarAccessors(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00520260 mov eax, [esp+0x04]
    W32(c.eax + 0x14u, 0x5306E0u);  // 00520264 mov dword ptr [eax+0x14], 0x5306E0
    W32(c.eax + 0x18u, 0x5307A0u);  // 0052026B mov dword ptr [eax+0x18], 0x5307A0
    W32(c.eax + 0x1Cu, 0x530840u);  // 00520272 mov dword ptr [eax+0x1C], 0x530840
    W32(c.eax + 0x20u, 0x530880u);  // 00520279 mov dword ptr [eax+0x20], 0x530880
    W32(c.eax + 0x24u, 0x5308B0u);  // 00520280 mov dword ptr [eax+0x24], 0x5308B0
    W32(c.eax + 0x28u, 0x530900u);  // 00520287 mov dword ptr [eax+0x28], 0x530900
    W32(c.eax + 0x2Cu, 0x530930u);  // 0052028E mov dword ptr [eax+0x2C], 0x530930
    W32(c.eax + 0x30u, 0x530970u);  // 00520295 mov dword ptr [eax+0x30], 0x530970
    W32(c.eax + 0x34u, 0x5309A0u);  // 0052029C mov dword ptr [eax+0x34], 0x5309A0
    W32(c.eax + 0x38u, 0x530A60u);  // 005202A3 mov dword ptr [eax+0x38], 0x530A60
    W32(c.eax + 0x3Cu, 0x530B00u);  // 005202AA mov dword ptr [eax+0x3C], 0x530B00
    W32(c.eax + 0x40u, 0x530B40u);  // 005202B1 mov dword ptr [eax+0x40], 0x530B40
    W32(c.eax + 0x44u, 0x530B70u);  // 005202B8 mov dword ptr [eax+0x44], 0x530B70
    W32(c.eax + 0x48u, 0x530BC0u);  // 005202BF mov dword ptr [eax+0x48], 0x530BC0
    W32(c.eax + 0x4Cu, 0x530BF0u);  // 005202C6 mov dword ptr [eax+0x4C], 0x530BF0
    W32(c.eax + 0x50u, 0x530C30u);  // 005202CD mov dword ptr [eax+0x50], 0x530C30
    return Ret(c);  // 005202D4 ret
}

// BroLvl_kasspass_Shutdown (00520D90): the objects at 0x921DC4 and 0x921DC8, when there are any, deleted (their deleting destructor, flag 1); the words 0x921DBC, 0x921DC0, 0x921DC4, 0x921DC8, 0x922EE0, 0x922EE4, 0x922EF8 and 0x922EFC cleared; the twelve static hash maps destroyed (the section's StaticHashMap_..._CreateOrDestroy_KASSPASS functions with 1) (the same code as BroLvl_oran_Shutdown, 0x004A6E10, of ORAN)
void BroLvl_kasspass_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x921DC4u);  // 00520D90 mov ecx, [0x00921DC4]
    Push(c, c.esi);  // 00520D96 push esi
    c.esi = 0u;  // 00520D97 xor esi, esi
    if (c.ecx != c.esi) {  // 00520D9B jz 0x00520DA3
        c.eax = R32(c.ecx);  // 00520D9D mov eax, [ecx]
        Push(c, 0x1u);  // 00520D9F push 0x01
        CallAt(c, R32(c.eax), 0x00520DA3);  // 00520DA1 call [eax]
    }
    c.ecx = R32(0x921DC8u);  // 00520DA3 mov ecx, [0x00921DC8]
    ua = c.ecx; ub = c.esi;
    W32(0x921DC4u, c.esi);  // 00520DAB mov [0x00921DC4], esi
    W32(0x921DBCu, c.esi);  // 00520DB1 mov [0x00921DBC], esi
    W32(0x922EF8u, c.esi);  // 00520DB7 mov [0x00922EF8], esi
    W32(0x922EE0u, c.esi);  // 00520DBD mov [0x00922EE0], esi
    if (ua != ub) {  // 00520DC3 jz 0x00520DCB
        c.edx = R32(c.ecx);  // 00520DC5 mov edx, [ecx]
        Push(c, 0x1u);  // 00520DC7 push 0x01
        CallAt(c, R32(c.edx), 0x00520DCB);  // 00520DC9 call [edx]
    }
    Push(c, 0x1u);  // 00520DCB push 0x01
    W32(0x921DC8u, c.esi);  // 00520DCD mov [0x00921DC8], esi
    W32(0x921DC0u, c.esi);  // 00520DD3 mov [0x00921DC0], esi
    W32(0x922EFCu, c.esi);  // 00520DD9 mov [0x00922EFC], esi
    W32(0x922EE4u, c.esi);  // 00520DDF mov [0x00922EE4], esi
    CallAt(c, 0x00530160, 0x00520DEA);  // 00520DE5 call 0x00530160
    Push(c, 0x1u);  // 00520DEA push 0x01
    CallAt(c, 0x00530C60, 0x00520DF1);  // 00520DEC call 0x00530C60
    Push(c, 0x1u);  // 00520DF1 push 0x01
    CallAt(c, 0x00530D10, 0x00520DF8);  // 00520DF3 call 0x00530D10
    Push(c, 0x1u);  // 00520DF8 push 0x01
    CallAt(c, 0x00530210, 0x00520DFF);  // 00520DFA call 0x00530210
    Push(c, 0x1u);  // 00520DFF push 0x01
    CallAt(c, 0x005302C0, 0x00520E06);  // 00520E01 call 0x005302C0
    Push(c, 0x1u);  // 00520E06 push 0x01
    CallAt(c, 0x00530370, 0x00520E0D);  // 00520E08 call 0x00530370
    Push(c, 0x1u);  // 00520E0D push 0x01
    CallAt(c, 0x00530420, 0x00520E14);  // 00520E0F call 0x00530420
    Push(c, 0x1u);  // 00520E14 push 0x01
    CallAt(c, 0x00530DC0, 0x00520E1B);  // 00520E16 call 0x00530DC0
    Push(c, 0x1u);  // 00520E1B push 0x01
    CallAt(c, 0x005304D0, 0x00520E22);  // 00520E1D call 0x005304D0
    Push(c, 0x1u);  // 00520E22 push 0x01
    CallAt(c, 0x00530E70, 0x00520E29);  // 00520E24 call 0x00530E70
    Push(c, 0x1u);  // 00520E29 push 0x01
    CallAt(c, 0x00530580, 0x00520E30);  // 00520E2B call 0x00530580
    Push(c, 0x1u);  // 00520E30 push 0x01
    CallAt(c, 0x00530630, 0x00520E37);  // 00520E32 call 0x00530630
    c.esp = c.esp + 0x30u;  // 00520E37 add esp, 0x30
    c.esi = Pop(c);  // 00520E3A pop esi
    return Ret(c);  // 00520E3B ret
}

// BroLvl_kasspass_StartThread5258C0 (005258E0): a thread of 0x5258C0 on the level object's (0x921DBC) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kasspass_StartThread5258C0(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 005258E0 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 005258E7 jz 0x005258EE
        c.eax = c.eax + 0x4u;  // 005258E9 add eax, 0x04
        goto loc_005258F0;  // 005258EC jmp 0x005258F0
    }
    c.eax = 0u;  // 005258EE xor eax, eax
loc_005258F0:
    c.eax = R32(c.eax);  // 005258F0 mov eax, [eax]
    Push(c, c.ecx);  // 005258F2 push ecx
    c.ecx = c.esp;  // 005258F3 mov ecx, esp
    Push(c, 0x5258C0u);  // 005258F5 push 0x5258C0
    Push(c, 0x0u);  // 005258FA push 0x00
    Push(c, 0x0u);  // 005258FC push 0x00
    Push(c, 0x0u);  // 005258FE push 0x00
    Push(c, 0x0u);  // 00525900 push 0x00
    W32(c.ecx, c.eax);  // 00525902 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00525909);  // 00525904 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00525909 add esp, 0x18
    return Ret(c);  // 0052590C ret
}

// BroLvl_kasspass_StartThread529820 (0052A440): a thread of 0x529820 on the level object's (0x921DBC) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_kasspass_StartThread529820(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 0052A440 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 0052A447 jz 0x0052A44E
        c.eax = c.eax + 0x4u;  // 0052A449 add eax, 0x04
        goto loc_0052A450;  // 0052A44C jmp 0x0052A450
    }
    c.eax = 0u;  // 0052A44E xor eax, eax
loc_0052A450:
    c.eax = R32(c.eax);  // 0052A450 mov eax, [eax]
    Push(c, c.ecx);  // 0052A452 push ecx
    c.ecx = c.esp;  // 0052A453 mov ecx, esp
    Push(c, 0x529820u);  // 0052A455 push 0x529820
    Push(c, 0x0u);  // 0052A45A push 0x00
    Push(c, 0x0u);  // 0052A45C push 0x00
    Push(c, 0x0u);  // 0052A45E push 0x00
    Push(c, 0x0u);  // 0052A460 push 0x00
    W32(c.ecx, c.eax);  // 0052A462 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0052A469);  // 0052A464 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0052A469 add esp, 0x18
    return Ret(c);  // 0052A46C ret
}

// std_fill_u32_KASSPASS (0052BD50): (first, last, value*) each word from first up to last set to *value; returns last (the same code as std_fill_u32_PROLOGUE, 0x00458F40, of PROLOGUE)
void std_fill_u32_KASSPASS(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0052BD50 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 0052BD54 mov ecx, [esp+0x08]
    if (c.eax == c.ecx) goto loc_0052BD6D;  // 0052BD5A jz 0x0052BD6D
    c.edx = R32(c.esp + 0xCu);  // 0052BD5C mov edx, [esp+0x0C]
    Push(c, c.esi);  // 0052BD60 push esi
loc_0052BD61:
    c.esi = R32(c.edx);  // 0052BD61 mov esi, [edx]
    W32(c.eax, c.esi);  // 0052BD63 mov [eax], esi
    c.eax = c.eax + 0x4u;  // 0052BD65 add eax, 0x04
    if (c.eax != c.ecx) goto loc_0052BD61;  // 0052BD6A jnz 0x0052BD61
    c.esi = Pop(c);  // 0052BD6C pop esi
loc_0052BD6D:
    return Ret(c);  // 0052BD6D ret
}

// BroLvl_kasspass_SetVtable7F48C4 (0052BD70): (ecx object) its vtable set to 0x7F48C4 (the same code as BroLvl_prologue_SetVtable7F48C4, 0x00458FC0, of PROLOGUE)
void BroLvl_kasspass_SetVtable7F48C4(X86Context& c) {
    W32(c.ecx, 0x7F48C4u);  // 0052BD70 mov dword ptr [ecx], 0x7F48C4
    return Ret(c);  // 0052BD76 ret
}

// BroLvl_kasspass_Map52BA00_At8 (0052BD80): (ecx object) 0x52BA00 on its member at +8 (tail jump) (the same code as BroLvl_prologue_Map460370_At8, 0x004610D0, of PROLOGUE)
void BroLvl_kasspass_Map52BA00_At8(X86Context& c) {
    c.ecx = c.ecx + 0x8u;  // 0052BD80 add ecx, 0x08
    return Jump(c, 0x0052BA00);  // 0052BD83 jmp 0x0052BA00
}

// AeThreadFunctor8_ent_ent_hash_i_i_i_f_f_Invoke_KASSPASS (0052BE40): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor8_ent_ent_hash_i_i_i_f_f_Invoke, 0x004593F0, of PROLOGUE)
void AeThreadFunctor8_ent_ent_hash_i_i_i_f_f_Invoke_KASSPASS(X86Context& c) {
    c.eax = R32(c.ecx + 0x24u);  // 0052BE40 mov eax, [ecx+0x24]
    c.edx = R32(c.ecx + 0x20u);  // 0052BE43 mov edx, [ecx+0x20]
    Push(c, c.eax);  // 0052BE46 push eax
    c.eax = R32(c.ecx + 0x1Cu);  // 0052BE47 mov eax, [ecx+0x1C]
    Push(c, c.edx);  // 0052BE4A push edx
    c.edx = R32(c.ecx + 0x18u);  // 0052BE4B mov edx, [ecx+0x18]
    Push(c, c.eax);  // 0052BE4E push eax
    c.eax = R32(c.ecx + 0x14u);  // 0052BE4F mov eax, [ecx+0x14]
    Push(c, c.edx);  // 0052BE52 push edx
    c.edx = R32(c.ecx + 0x10u);  // 0052BE53 mov edx, [ecx+0x10]
    Push(c, c.eax);  // 0052BE56 push eax
    Push(c, c.edx);  // 0052BE57 push edx
    c.edx = R32(c.ecx + 0xCu);  // 0052BE58 mov edx, [ecx+0x0C]
    Push(c, c.ecx);  // 0052BE5B push ecx
    c.eax = c.esp;  // 0052BE5C mov eax, esp
    W32(c.eax, c.edx);  // 0052BE5E mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0052BE60 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0052BE63 push ecx
    c.eax = c.esp;  // 0052BE64 mov eax, esp
    W32(c.eax, c.edx);  // 0052BE66 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0052BE6B);  // 0052BE68 call [ecx+0x04]
    c.esp = c.esp + 0x20u;  // 0052BE6B add esp, 0x20
    return Ret(c);  // 0052BE6E ret
}

// AeThreadFunctor5_ent_ent_f_f_f_Invoke_KASSPASS (0052BE70): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor5_ent_ent_f_f_f_Invoke, 0x0045A210, of PROLOGUE)
void AeThreadFunctor5_ent_ent_f_f_f_Invoke_KASSPASS(X86Context& c) {
    c.eax = R32(c.ecx + 0x18u);  // 0052BE70 mov eax, [ecx+0x18]
    c.edx = R32(c.ecx + 0x14u);  // 0052BE73 mov edx, [ecx+0x14]
    Push(c, c.eax);  // 0052BE76 push eax
    c.eax = R32(c.ecx + 0x10u);  // 0052BE77 mov eax, [ecx+0x10]
    Push(c, c.edx);  // 0052BE7A push edx
    c.edx = R32(c.ecx + 0xCu);  // 0052BE7B mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0052BE7E push eax
    Push(c, c.ecx);  // 0052BE7F push ecx
    c.eax = c.esp;  // 0052BE80 mov eax, esp
    W32(c.eax, c.edx);  // 0052BE82 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0052BE84 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0052BE87 push ecx
    c.eax = c.esp;  // 0052BE88 mov eax, esp
    W32(c.eax, c.edx);  // 0052BE8A mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0052BE8F);  // 0052BE8C call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 0052BE8F add esp, 0x14
    return Ret(c);  // 0052BE92 ret
}

// AeThreadFunctor4_ent_i_f_f_Invoke_KASSPASS (0052BF90): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor4_ent_i_f_f_Invoke, 0x00459C60, of PROLOGUE)
void AeThreadFunctor4_ent_i_f_f_Invoke_KASSPASS(X86Context& c) {
    c.eax = R32(c.ecx + 0x14u);  // 0052BF90 mov eax, [ecx+0x14]
    c.edx = R32(c.ecx + 0x10u);  // 0052BF93 mov edx, [ecx+0x10]
    Push(c, c.eax);  // 0052BF96 push eax
    c.eax = R32(c.ecx + 0xCu);  // 0052BF97 mov eax, [ecx+0x0C]
    Push(c, c.edx);  // 0052BF9A push edx
    c.edx = R32(c.ecx + 0x8u);  // 0052BF9B mov edx, [ecx+0x08]
    Push(c, c.eax);  // 0052BF9E push eax
    Push(c, c.ecx);  // 0052BF9F push ecx
    c.eax = c.esp;  // 0052BFA0 mov eax, esp
    W32(c.eax, c.edx);  // 0052BFA2 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0052BFA7);  // 0052BFA4 call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 0052BFA7 add esp, 0x10
    return Ret(c);  // 0052BFAA ret
}

// AeThreadFunctor2_ent_i_Invoke_KASSPASS (0052BFE0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor2_ent_i_Invoke, 0x00459090, of PROLOGUE)
void AeThreadFunctor2_ent_i_Invoke_KASSPASS(X86Context& c) {
    c.eax = R32(c.ecx + 0xCu);  // 0052BFE0 mov eax, [ecx+0x0C]
    c.edx = R32(c.ecx + 0x8u);  // 0052BFE3 mov edx, [ecx+0x08]
    Push(c, c.eax);  // 0052BFE6 push eax
    Push(c, c.ecx);  // 0052BFE7 push ecx
    c.eax = c.esp;  // 0052BFE8 mov eax, esp
    W32(c.eax, c.edx);  // 0052BFEA mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0052BFEF);  // 0052BFEC call [ecx+0x04]
    c.esp = c.esp + 0x8u;  // 0052BFEF add esp, 0x08
    return Ret(c);  // 0052BFF2 ret
}

// AeThreadFunctor4_ent_u_str_u_KASSPASS_Ctor (0052C0E0): constructs a script functor (entity, word, string, word): vtable 0x7FFB78, the function and arguments stored, the string copied (ScriptString_Copy) (ret 0x14) (the same code as AeThreadFunctor4_ent_u_str_u_ORAN_Ctor, 0x004AFC10, of ORAN)
void AeThreadFunctor4_ent_u_str_u_KASSPASS_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052C0E0 push 0xFFFFFFFF
    Push(c, 0x349128u);  // 0052C0E2 push 0x349128
    c.eax = R32(c.fs_base);  // 0052C0E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052C0ED push eax
    W32(c.fs_base, c.esp);  // 0052C0EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052C0F5 push ecx
    Push(c, c.esi);  // 0052C0F6 push esi
    c.esi = c.ecx;  // 0052C0F7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0052C0F9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0052C0FD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052C101 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0052C105 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0052C108 mov eax, [esp+0x20]
    W32(c.esi, 0x7FFB78u);  // 0052C10C mov dword ptr [esi], 0x7FFB78
    c.edx = R32(c.ecx);  // 0052C112 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0052C114 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0052C117 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 0052C119 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0052C11D mov [esi+0x0C], ecx
    Push(c, c.edx);  // 0052C120 push edx
    c.ecx = c.esi + 0x10u;  // 0052C121 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 0052C124 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x0052C131);  // 0052C12C call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 0052C131 mov eax, [esp+0x28]
    c.ecx = R32(c.eax);  // 0052C135 mov ecx, [eax]
    W32(c.esi + 0x14u, c.ecx);  // 0052C137 mov [esi+0x14], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0052C13A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0052C13E mov eax, esi
    c.esi = Pop(c);  // 0052C140 pop esi
    W32(c.fs_base, c.ecx);  // 0052C141 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052C148 add esp, 0x10
    return Ret(c, 0x14);  // 0052C14B ret 0x14
}

// AeThreadFunctor3_ent_str_str_KASSPASS_Ctor (0052C190): (ecx functor; the thread's arguments; ret 0x10) a script thread functor made: vtable 0x7FFB84, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor (the same code as AeThreadFunctor3_ent_str_str_PROLOGUE_Ctor, 0x004597C0, of PROLOGUE)
void AeThreadFunctor3_ent_str_str_KASSPASS_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052C190 push 0xFFFFFFFF
    Push(c, 0x349153u);  // 0052C192 push 0x349153
    c.eax = R32(c.fs_base);  // 0052C197 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052C19D push eax
    W32(c.fs_base, c.esp);  // 0052C19E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052C1A5 push ecx
    Push(c, c.esi);  // 0052C1A6 push esi
    c.esi = c.ecx;  // 0052C1A7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0052C1A9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0052C1AD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052C1B1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0052C1B5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0052C1B8 mov eax, [esp+0x20]
    W32(c.esi, 0x7FFB84u);  // 0052C1BC mov dword ptr [esi], 0x7FFB84
    c.edx = R32(c.ecx);  // 0052C1C2 mov edx, [ecx]
    Push(c, c.eax);  // 0052C1C4 push eax
    c.ecx = c.esi + 0xCu;  // 0052C1C5 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 0052C1C8 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 0052C1D0 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x0052C1D8);  // 0052C1D3 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 0052C1D8 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 0052C1DC push ecx
    c.ecx = c.esi + 0x10u;  // 0052C1DD lea ecx, [esi+0x10]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0052C1E0 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0052BA50, 0x0052C1EA);  // 0052C1E5 call 0x0052BA50
    c.ecx = R32(c.esp + 0x8u);  // 0052C1EA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0052C1EE mov eax, esi
    c.esi = Pop(c);  // 0052C1F0 pop esi
    W32(c.fs_base, c.ecx);  // 0052C1F1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052C1F8 add esp, 0x10
    return Ret(c, 0x10);  // 0052C1FB ret 0x10
}

// AeThreadFunctor3_ent_i_f_Invoke_KASSPASS (0052C200): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor3_ent_i_f_Invoke, 0x00459290, of PROLOGUE)
void AeThreadFunctor3_ent_i_f_Invoke_KASSPASS(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 0052C200 mov eax, [ecx+0x10]
    c.edx = R32(c.ecx + 0xCu);  // 0052C203 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0052C206 push eax
    Push(c, c.edx);  // 0052C207 push edx
    c.edx = R32(c.ecx + 0x8u);  // 0052C208 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0052C20B push ecx
    c.eax = c.esp;  // 0052C20C mov eax, esp
    W32(c.eax, c.edx);  // 0052C20E mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0052C213);  // 0052C210 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 0052C213 add esp, 0x0C
    return Ret(c);  // 0052C216 ret
}

// AeThreadFunctor5_ent_i_f_i_i_Invoke_KASSPASS (0052C400): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor5_ent_i_f_i_i_Invoke, 0x00459050, of PROLOGUE)
void AeThreadFunctor5_ent_i_f_i_i_Invoke_KASSPASS(X86Context& c) {
    c.eax = R32(c.ecx + 0x18u);  // 0052C400 mov eax, [ecx+0x18]
    c.edx = R32(c.ecx + 0x14u);  // 0052C403 mov edx, [ecx+0x14]
    Push(c, c.eax);  // 0052C406 push eax
    c.eax = R32(c.ecx + 0x10u);  // 0052C407 mov eax, [ecx+0x10]
    Push(c, c.edx);  // 0052C40A push edx
    c.edx = R32(c.ecx + 0xCu);  // 0052C40B mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0052C40E push eax
    Push(c, c.edx);  // 0052C40F push edx
    c.edx = R32(c.ecx + 0x8u);  // 0052C410 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0052C413 push ecx
    c.eax = c.esp;  // 0052C414 mov eax, esp
    W32(c.eax, c.edx);  // 0052C416 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0052C41B);  // 0052C418 call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 0052C41B add esp, 0x14
    return Ret(c);  // 0052C41E ret
}

// AeThreadFunctor4_ent_ent_f_f_Invoke_KASSPASS (0052C420): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor4_ent_ent_f_f_Invoke, 0x00459270, of PROLOGUE)
void AeThreadFunctor4_ent_ent_f_f_Invoke_KASSPASS(X86Context& c) {
    c.eax = R32(c.ecx + 0x14u);  // 0052C420 mov eax, [ecx+0x14]
    c.edx = R32(c.ecx + 0x10u);  // 0052C423 mov edx, [ecx+0x10]
    Push(c, c.eax);  // 0052C426 push eax
    Push(c, c.edx);  // 0052C427 push edx
    c.edx = R32(c.ecx + 0xCu);  // 0052C428 mov edx, [ecx+0x0C]
    Push(c, c.ecx);  // 0052C42B push ecx
    c.eax = c.esp;  // 0052C42C mov eax, esp
    W32(c.eax, c.edx);  // 0052C42E mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0052C430 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0052C433 push ecx
    c.eax = c.esp;  // 0052C434 mov eax, esp
    W32(c.eax, c.edx);  // 0052C436 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0052C43B);  // 0052C438 call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 0052C43B add esp, 0x10
    return Ret(c);  // 0052C43E ret
}

// AeThreadFunctor3_ent_vec_i_Invoke_KASSPASS (0052C440): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor3_ent_vec_i_Invoke, 0x00459B40, of PROLOGUE)
void AeThreadFunctor3_ent_vec_i_Invoke_KASSPASS(X86Context& c) {
    c.eax = R32(c.ecx + 0x18u);  // 0052C440 mov eax, [ecx+0x18]
    Push(c, c.esi);  // 0052C443 push esi
    Push(c, c.eax);  // 0052C444 push eax
    c.edx = c.ecx + 0xCu;  // 0052C445 lea edx, [ecx+0x0C]
    c.esi = R32(c.edx);  // 0052C448 mov esi, [edx]
    c.esp = c.esp - 0xCu;  // 0052C44A sub esp, 0x0C
    c.eax = c.esp;  // 0052C44D mov eax, esp
    W32(c.eax, c.esi);  // 0052C44F mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 0052C451 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 0052C454 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 0052C457 mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 0052C45A mov [eax+0x08], edx
    c.edx = R32(c.ecx + 0x8u);  // 0052C45D mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0052C460 push ecx
    c.eax = c.esp;  // 0052C461 mov eax, esp
    W32(c.eax, c.edx);  // 0052C463 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0052C468);  // 0052C465 call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 0052C468 add esp, 0x14
    c.esi = Pop(c);  // 0052C46B pop esi
    return Ret(c);  // 0052C46C ret
}

// Scr_StartThread_ent_str_f_f_KASSPASS (0052C6D0): (ent, body, arguments...) a thread functor (vtable 0x7FFB0C, built by 0x52BD90) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0052C6D0 push 0xFFFFFFFF
    Push(c, 0x34948Bu);  // 0052C6D2 push 0x34948B
    c.eax = R32(c.fs_base);  // 0052C6D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052C6DD push eax
    W32(c.fs_base, c.esp);  // 0052C6DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052C6E5 push ecx
    Push(c, 0x18u);  // 0052C6E6 push 0x18
    CallAt(c, R32(0x922928u), 0x0052C6EE);  // 0052C6E8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052C6EE add esp, 0x04
    W32(c.esp, c.eax);  // 0052C6F1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0052C6F6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0052C6FE jz 0x0052C722
        c.ecx = R32(c.esp + 0x34u);  // 0052C700 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0052C704 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0052C708 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0052C709 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0052C70D push edx
        Push(c, c.ecx);  // 0052C70E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0052C70F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0052C713 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0052C717 push edx
        Push(c, c.ecx);  // 0052C718 push ecx
        c.ecx = c.eax;  // 0052C719 mov ecx, eax
        CallAt(c, 0x0052BD90, 0x0052C720);  // 0052C71B call 0x0052BD90
        goto loc_0052C724;  // 0052C720 jmp 0x0052C724
    }
    c.eax = 0u;  // 0052C722 xor eax, eax
loc_0052C724:
    c.edx = R32(c.esp + 0x14u);  // 0052C724 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0052C728 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0052C72C push edx
    c.edx = R32(c.esp + 0x20u);  // 0052C72D mov edx, [esp+0x20]
    Push(c, c.eax);  // 0052C731 push eax
    c.eax = R32(c.esp + 0x30u);  // 0052C732 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0052C736 push eax
    c.eax = R32(c.esp + 0x24u);  // 0052C737 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0052C73B push ecx
    Push(c, c.edx);  // 0052C73C push edx
    Push(c, c.eax);  // 0052C73D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0052C73E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0052C74C);  // 0052C746 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052C74C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0052C750 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0052C757 add esp, 0x28
    return Ret(c);  // 0052C75A ret
}

// Scr_StartThread_ent_ent_hash_i_i_i_f_f_KASSPASS (0052C760): (ent, body, arguments...) a thread functor (vtable 0x7FFB18) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_ent_hash_i_i_i_f_f_PROLOGUE, 0x0045AB20, of PROLOGUE)
void Scr_StartThread_ent_ent_hash_i_i_i_f_f_KASSPASS(X86Context& c) {
    Push(c, 0x28u);  // 0052C760 push 0x28
    CallAt(c, R32(0x922928u), 0x0052C768);  // 0052C762 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052C768 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0052C76C add esp, 0x04
    if (c.eax != 0) {  // 0052C771 jz 0x0052C7C4
        c.edx = R32(c.esp + 0x14u);  // 0052C773 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0052C777 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0052C77A mov edx, [esp+0x1C]
        W32(c.eax, 0x7FFB18u);  // 0052C77E mov dword ptr [eax], 0x7FFB18
        W32(c.eax + 0x8u, c.ecx);  // 0052C784 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0052C787 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0052C789 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0052C78C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0052C790 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0052C792 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0052C795 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0052C799 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0052C79B mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 0052C79E mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0052C7A2 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0052C7A4 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0052C7A7 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 0052C7AB mov edx, [edx]
        W32(c.eax + 0x1Cu, c.edx);  // 0052C7AD mov [eax+0x1C], edx
        c.edx = R32(c.esp + 0x30u);  // 0052C7B0 mov edx, [esp+0x30]
        c.edx = R32(c.edx);  // 0052C7B4 mov edx, [edx]
        W32(c.eax + 0x20u, c.edx);  // 0052C7B6 mov [eax+0x20], edx
        c.edx = R32(c.esp + 0x34u);  // 0052C7B9 mov edx, [esp+0x34]
        c.edx = R32(c.edx);  // 0052C7BD mov edx, [edx]
        W32(c.eax + 0x24u, c.edx);  // 0052C7BF mov [eax+0x24], edx
        goto loc_0052C7C6;  // 0052C7C2 jmp 0x0052C7C6
    }
    c.eax = 0u;  // 0052C7C4 xor eax, eax
loc_0052C7C6:
    c.edx = R32(c.esp + 0x4u);  // 0052C7C6 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0052C7CA push edx
    c.edx = R32(c.esp + 0xCu);  // 0052C7CB mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0052C7CF push eax
    c.eax = R32(c.esp + 0x18u);  // 0052C7D0 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0052C7D4 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0052C7D5 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0052C7D9 push eax
    Push(c, c.ecx);  // 0052C7DA push ecx
    Push(c, c.edx);  // 0052C7DB push edx
    CallAt(c, R32(0x92216Cu), 0x0052C7E2);  // 0052C7DC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0052C7E2 add esp, 0x18
    return Ret(c);  // 0052C7E5 ret
}

// Scr_StartThread_ent_str_f_f_KASSPASS_52C9B0 (0052C9B0): (ent, body, arguments...) a thread functor (vtable 0x7FFB60, built by 0x52C000) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_KASSPASS_52C9B0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0052C9B0 push 0xFFFFFFFF
    Push(c, 0x34948Bu);  // 0052C9B2 push 0x34948B
    c.eax = R32(c.fs_base);  // 0052C9B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052C9BD push eax
    W32(c.fs_base, c.esp);  // 0052C9BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052C9C5 push ecx
    Push(c, 0x18u);  // 0052C9C6 push 0x18
    CallAt(c, R32(0x922928u), 0x0052C9CE);  // 0052C9C8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052C9CE add esp, 0x04
    W32(c.esp, c.eax);  // 0052C9D1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0052C9D6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0052C9DE jz 0x0052CA02
        c.ecx = R32(c.esp + 0x34u);  // 0052C9E0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0052C9E4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0052C9E8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0052C9E9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0052C9ED push edx
        Push(c, c.ecx);  // 0052C9EE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0052C9EF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0052C9F3 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0052C9F7 push edx
        Push(c, c.ecx);  // 0052C9F8 push ecx
        c.ecx = c.eax;  // 0052C9F9 mov ecx, eax
        CallAt(c, 0x0052C000, 0x0052CA00);  // 0052C9FB call 0x0052C000
        goto loc_0052CA04;  // 0052CA00 jmp 0x0052CA04
    }
    c.eax = 0u;  // 0052CA02 xor eax, eax
loc_0052CA04:
    c.edx = R32(c.esp + 0x14u);  // 0052CA04 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0052CA08 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0052CA0C push edx
    c.edx = R32(c.esp + 0x20u);  // 0052CA0D mov edx, [esp+0x20]
    Push(c, c.eax);  // 0052CA11 push eax
    c.eax = R32(c.esp + 0x30u);  // 0052CA12 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0052CA16 push eax
    c.eax = R32(c.esp + 0x24u);  // 0052CA17 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0052CA1B push ecx
    Push(c, c.edx);  // 0052CA1C push edx
    Push(c, c.eax);  // 0052CA1D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0052CA1E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0052CA2C);  // 0052CA26 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052CA2C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0052CA30 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0052CA37 add esp, 0x28
    return Ret(c);  // 0052CA3A ret
}

// Scr_StartThread_ent_str_f_f_KASSPASS_52CA40 (0052CA40): (ent, body, arguments...) a thread functor (vtable 0x7FFB78, built by 0x52C0E0) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_KASSPASS_52CA40(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0052CA40 push 0xFFFFFFFF
    Push(c, 0x34948Bu);  // 0052CA42 push 0x34948B
    c.eax = R32(c.fs_base);  // 0052CA47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052CA4D push eax
    W32(c.fs_base, c.esp);  // 0052CA4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052CA55 push ecx
    Push(c, 0x18u);  // 0052CA56 push 0x18
    CallAt(c, R32(0x922928u), 0x0052CA5E);  // 0052CA58 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052CA5E add esp, 0x04
    W32(c.esp, c.eax);  // 0052CA61 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0052CA66 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0052CA6E jz 0x0052CA92
        c.ecx = R32(c.esp + 0x34u);  // 0052CA70 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0052CA74 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0052CA78 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0052CA79 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0052CA7D push edx
        Push(c, c.ecx);  // 0052CA7E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0052CA7F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0052CA83 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0052CA87 push edx
        Push(c, c.ecx);  // 0052CA88 push ecx
        c.ecx = c.eax;  // 0052CA89 mov ecx, eax
        CallAt(c, 0x0052C0E0, 0x0052CA90);  // 0052CA8B call 0x0052C0E0
        goto loc_0052CA94;  // 0052CA90 jmp 0x0052CA94
    }
    c.eax = 0u;  // 0052CA92 xor eax, eax
loc_0052CA94:
    c.edx = R32(c.esp + 0x14u);  // 0052CA94 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0052CA98 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0052CA9C push edx
    c.edx = R32(c.esp + 0x20u);  // 0052CA9D mov edx, [esp+0x20]
    Push(c, c.eax);  // 0052CAA1 push eax
    c.eax = R32(c.esp + 0x30u);  // 0052CAA2 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0052CAA6 push eax
    c.eax = R32(c.esp + 0x24u);  // 0052CAA7 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0052CAAB push ecx
    Push(c, c.edx);  // 0052CAAC push edx
    Push(c, c.eax);  // 0052CAAD push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0052CAAE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0052CABC);  // 0052CAB6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052CABC mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0052CAC0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0052CAC7 add esp, 0x28
    return Ret(c);  // 0052CACA ret
}

// Scr_StartThread_ent_ent_ent_KASSPASS (0052CBD0): (ent, body, arguments...) a thread functor (vtable 0x7FFB9C) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_ent_ent_PROLOGUE, 0x0045A620, of PROLOGUE)
void Scr_StartThread_ent_ent_ent_KASSPASS(X86Context& c) {
    Push(c, 0x14u);  // 0052CBD0 push 0x14
    CallAt(c, R32(0x922928u), 0x0052CBD8);  // 0052CBD2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052CBD8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0052CBDC add esp, 0x04
    if (c.eax != 0) {  // 0052CBE1 jz 0x0052CC07
        c.edx = R32(c.esp + 0x14u);  // 0052CBE3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0052CBE7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0052CBEA mov edx, [esp+0x1C]
        W32(c.eax, 0x7FFB9Cu);  // 0052CBEE mov dword ptr [eax], 0x7FFB9C
        W32(c.eax + 0x8u, c.ecx);  // 0052CBF4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0052CBF7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0052CBF9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0052CBFC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0052CC00 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0052CC02 mov [eax+0x10], edx
        goto loc_0052CC09;  // 0052CC05 jmp 0x0052CC09
    }
    c.eax = 0u;  // 0052CC07 xor eax, eax
loc_0052CC09:
    c.edx = R32(c.esp + 0x4u);  // 0052CC09 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0052CC0D push edx
    c.edx = R32(c.esp + 0xCu);  // 0052CC0E mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0052CC12 push eax
    c.eax = R32(c.esp + 0x18u);  // 0052CC13 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0052CC17 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0052CC18 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0052CC1C push eax
    Push(c, c.ecx);  // 0052CC1D push ecx
    Push(c, c.edx);  // 0052CC1E push edx
    CallAt(c, R32(0x92216Cu), 0x0052CC25);  // 0052CC1F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0052CC25 add esp, 0x18
    return Ret(c);  // 0052CC28 ret
}

// Scr_StartThread_ent_ent_hash_str_ent_ent_b_KASSPASS (0052CC30): (ent, body, arguments...) a thread functor (vtable 0x7FFBB4, built by 0x52C250) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_ent_hash_str_ent_ent_b_PROLOGUE, 0x0045AA30, of PROLOGUE)
void Scr_StartThread_ent_ent_hash_str_ent_ent_b_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0052CC30 push 0xFFFFFFFF
    Push(c, 0x34948Bu);  // 0052CC32 push 0x34948B
    c.eax = R32(c.fs_base);  // 0052CC37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052CC3D push eax
    W32(c.fs_base, c.esp);  // 0052CC3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052CC45 push ecx
    Push(c, 0x24u);  // 0052CC46 push 0x24
    CallAt(c, R32(0x922928u), 0x0052CC4E);  // 0052CC48 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052CC4E add esp, 0x04
    W32(c.esp, c.eax);  // 0052CC51 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0052CC56 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0052CC5E jz 0x0052CC91
        c.ecx = R32(c.esp + 0x40u);  // 0052CC60 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x3Cu);  // 0052CC64 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0052CC68 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 0052CC69 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 0052CC6D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0052CC6E mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0052CC72 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 0052CC73 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 0052CC77 push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0052CC78 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0052CC7C push ecx
        Push(c, c.edx);  // 0052CC7D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0052CC7E mov edx, [esp+0x3C]
        c.ecx = c.esp + 0x40u;  // 0052CC82 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 0052CC86 push ecx
        Push(c, c.edx);  // 0052CC87 push edx
        c.ecx = c.eax;  // 0052CC88 mov ecx, eax
        CallAt(c, 0x0052C250, 0x0052CC8F);  // 0052CC8A call 0x0052C250
        goto loc_0052CC93;  // 0052CC8F jmp 0x0052CC93
    }
    c.eax = 0u;  // 0052CC91 xor eax, eax
loc_0052CC93:
    c.ecx = R32(c.esp + 0x14u);  // 0052CC93 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0052CC97 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0052CC9B push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0052CC9C mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0052CCA0 push eax
    c.eax = R32(c.esp + 0x28u);  // 0052CCA1 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0052CCA5 push edx
    c.edx = R32(c.esp + 0x24u);  // 0052CCA6 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0052CCAA push eax
    Push(c, c.ecx);  // 0052CCAB push ecx
    Push(c, c.edx);  // 0052CCAC push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0052CCAD mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0052CCBB);  // 0052CCB5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052CCBB mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0052CCBF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0052CCC6 add esp, 0x28
    return Ret(c);  // 0052CCC9 ret
}

// Scr_StartThread_ent_str_f_KASSPASS (0052CDC0): (ent, body, arguments...) a thread functor (vtable 0x7FFBCC, built by 0x52C360) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_PROLOGUE, 0x0045AC20, of PROLOGUE)
void Scr_StartThread_ent_str_f_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0052CDC0 push 0xFFFFFFFF
    Push(c, 0x34948Bu);  // 0052CDC2 push 0x34948B
    c.eax = R32(c.fs_base);  // 0052CDC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052CDCD push eax
    W32(c.fs_base, c.esp);  // 0052CDCE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052CDD5 push ecx
    Push(c, 0x14u);  // 0052CDD6 push 0x14
    CallAt(c, R32(0x922928u), 0x0052CDDE);  // 0052CDD8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052CDDE add esp, 0x04
    W32(c.esp, c.eax);  // 0052CDE1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0052CDE6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0052CDEE jz 0x0052CE0D
        c.ecx = R32(c.esp + 0x30u);  // 0052CDF0 mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 0052CDF4 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0052CDF8 push ecx
        Push(c, c.edx);  // 0052CDF9 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0052CDFA mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 0052CDFE lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0052CE02 push ecx
        Push(c, c.edx);  // 0052CE03 push edx
        c.ecx = c.eax;  // 0052CE04 mov ecx, eax
        CallAt(c, 0x0052C360, 0x0052CE0B);  // 0052CE06 call 0x0052C360
        goto loc_0052CE0F;  // 0052CE0B jmp 0x0052CE0F
    }
    c.eax = 0u;  // 0052CE0D xor eax, eax
loc_0052CE0F:
    c.ecx = R32(c.esp + 0x14u);  // 0052CE0F mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0052CE13 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0052CE17 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0052CE18 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0052CE1C push eax
    c.eax = R32(c.esp + 0x28u);  // 0052CE1D mov eax, [esp+0x28]
    Push(c, c.edx);  // 0052CE21 push edx
    c.edx = R32(c.esp + 0x24u);  // 0052CE22 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0052CE26 push eax
    Push(c, c.ecx);  // 0052CE27 push ecx
    Push(c, c.edx);  // 0052CE28 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0052CE29 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0052CE37);  // 0052CE31 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052CE37 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0052CE3B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0052CE42 add esp, 0x28
    return Ret(c);  // 0052CE45 ret
}

// std_copy_backward_u32_KASSPASS (0052D1D0): (first, last, dest_end) the words of first..last copied backwards to end at dest_end; returns the destination's start (the same code as std_copy_backward_u32_PROLOGUE, 0x0045BCA0, of PROLOGUE)
void std_copy_backward_u32_KASSPASS(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 0052D1D0 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0052D1D4 mov edx, [esp+0x04]
    ua = c.edx; ub = c.ecx;
    c.eax = R32(c.esp + 0xCu);  // 0052D1DA mov eax, [esp+0x0C]
    if (ua == ub) goto loc_0052D1F1;  // 0052D1DE jz 0x0052D1F1
    Push(c, c.esi);  // 0052D1E0 push esi
loc_0052D1E1:
    c.esi = R32(c.ecx - 0x4u);  // 0052D1E1 mov esi, [ecx-0x04]
    c.ecx = c.ecx - 0x4u;  // 0052D1E4 sub ecx, 0x04
    c.eax = c.eax - 0x4u;  // 0052D1E7 sub eax, 0x04
    ua = c.ecx; ub = c.edx;
    W32(c.eax, c.esi);  // 0052D1EC mov [eax], esi
    if (ua != ub) goto loc_0052D1E1;  // 0052D1EE jnz 0x0052D1E1
    c.esi = Pop(c);  // 0052D1F0 pop esi
loc_0052D1F1:
    return Ret(c);  // 0052D1F1 ret
}

// BroLvl_kasspass_DeletingDtor7F48C4 (0052D220): (ecx object, flags; ret 4) its vtable set back to 0x7F48C4 (0x52BD70) and the object freed (Scr_Free) when flags bit 0 is set; returns the object (the same code as BroLvl_prologue_DeletingDtor7F48C4, 0x0045BDA0, of PROLOGUE)
void BroLvl_kasspass_DeletingDtor7F48C4(X86Context& c) {
    Push(c, c.esi);  // 0052D220 push esi
    c.esi = c.ecx;  // 0052D221 mov esi, ecx
    CallAt(c, 0x0052BD70, 0x0052D228);  // 0052D223 call 0x0052BD70
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0052D22D jz 0x0052D238
        Push(c, c.esi);  // 0052D22F push esi
        CallAt(c, 0x002F5E10, 0x0052D235);  // 0052D230 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0052D235 add esp, 0x04
    }
    c.eax = c.esi;  // 0052D238 mov eax, esi
    c.esi = Pop(c);  // 0052D23A pop esi
    return Ret(c, 0x4);  // 0052D23B ret 0x04
}

// AeThreadFunctor_KASSPASS_DeletingDtor (0052D240): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_KASSPASS_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0052D240 push esi
    c.esi = c.ecx;  // 0052D241 mov esi, ecx
    CallAt(c, 0x0052D260, 0x0052D248);  // 0052D243 call 0x0052D260
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0052D24D jz 0x0052D259
        Push(c, c.esi);  // 0052D24F push esi
        CallAt(c, R32(0x92292Cu), 0x0052D256);  // 0052D250 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0052D256 add esp, 0x04
    }
    c.eax = c.esi;  // 0052D259 mov eax, esi
    c.esi = Pop(c);  // 0052D25B pop esi
    return Ret(c, 0x4);  // 0052D25C ret 0x04
}

// BroLvl_kasspass_Dtor_String14 (0052D260): (ecx object) the script string at +0x14 released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_String14, 0x0045BE00, of PROLOGUE)
void BroLvl_kasspass_Dtor_String14(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052D260 push 0xFFFFFFFF
    Push(c, 0x349128u);  // 0052D262 push 0x349128
    c.eax = R32(c.fs_base);  // 0052D267 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052D26D push eax
    W32(c.fs_base, c.esp);  // 0052D26E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052D275 push ecx
    Push(c, c.esi);  // 0052D276 push esi
    c.esi = c.ecx;  // 0052D277 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0052D279 mov [esp+0x04], esi
    c.ecx = c.esi + 0x14u;  // 0052D27D lea ecx, [esi+0x14]
    W32(c.esp + 0x10u, 0x0u);  // 0052D280 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0052D28D);  // 0052D288 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0052D28D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0052D291 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0052D297 pop esi
    W32(c.fs_base, c.ecx);  // 0052D298 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052D29F add esp, 0x10
    return Ret(c);  // 0052D2A2 ret
}

// AeThreadFunctor_KASSPASS_DeletingDtor_52D2B0 (0052D2B0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_KASSPASS_DeletingDtor_52D2B0(X86Context& c) {
    Push(c, c.esi);  // 0052D2B0 push esi
    c.esi = c.ecx;  // 0052D2B1 mov esi, ecx
    CallAt(c, 0x0052D300, 0x0052D2B8);  // 0052D2B3 call 0x0052D300
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0052D2BD jz 0x0052D2C9
        Push(c, c.esi);  // 0052D2BF push esi
        CallAt(c, R32(0x92292Cu), 0x0052D2C6);  // 0052D2C0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0052D2C6 add esp, 0x04
    }
    c.eax = c.esi;  // 0052D2C9 mov eax, esi
    c.esi = Pop(c);  // 0052D2CB pop esi
    return Ret(c, 0x4);  // 0052D2CC ret 0x04
}

// AeThreadFunctor_KASSPASS_DeletingDtor_52D2D0 (0052D2D0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_KASSPASS_DeletingDtor_52D2D0(X86Context& c) {
    Push(c, c.esi);  // 0052D2D0 push esi
    c.esi = c.ecx;  // 0052D2D1 mov esi, ecx
    CallAt(c, 0x0052D2F0, 0x0052D2D8);  // 0052D2D3 call 0x0052D2F0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0052D2DD jz 0x0052D2E9
        Push(c, c.esi);  // 0052D2DF push esi
        CallAt(c, R32(0x92292Cu), 0x0052D2E6);  // 0052D2E0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0052D2E6 add esp, 0x04
    }
    c.eax = c.esi;  // 0052D2E9 mov eax, esi
    c.esi = Pop(c);  // 0052D2EB pop esi
    return Ret(c, 0x4);  // 0052D2EC ret 0x04
}

// BroLvl_kasspass_SetVtable7F48D4 (0052D2F0): (ecx object) its vtable set to 0x7F48D4 (the same code as BroLvl_prologue_SetVtable7F48C4, 0x00458FC0, of PROLOGUE)
void BroLvl_kasspass_SetVtable7F48D4(X86Context& c) {
    W32(c.ecx, 0x7F48D4u);  // 0052D2F0 mov dword ptr [ecx], 0x7F48D4
    return Ret(c);  // 0052D2F6 ret
}

// BroLvl_kasspass_Dtor_String10 (0052D300): (ecx object) the script string at +0x10 released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_String10, 0x0045C060, of PROLOGUE)
void BroLvl_kasspass_Dtor_String10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052D300 push 0xFFFFFFFF
    Push(c, 0x349128u);  // 0052D302 push 0x349128
    c.eax = R32(c.fs_base);  // 0052D307 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052D30D push eax
    W32(c.fs_base, c.esp);  // 0052D30E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052D315 push ecx
    Push(c, c.esi);  // 0052D316 push esi
    c.esi = c.ecx;  // 0052D317 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0052D319 mov [esp+0x04], esi
    c.ecx = c.esi + 0x10u;  // 0052D31D lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0x0u);  // 0052D320 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0052D32D);  // 0052D328 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0052D32D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0052D331 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0052D337 pop esi
    W32(c.fs_base, c.ecx);  // 0052D338 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052D33F add esp, 0x10
    return Ret(c);  // 0052D342 ret
}

// AeThreadFunctor_KASSPASS_DeletingDtor_52D350 (0052D350): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_KASSPASS_DeletingDtor_52D350(X86Context& c) {
    Push(c, c.esi);  // 0052D350 push esi
    c.esi = c.ecx;  // 0052D351 mov esi, ecx
    CallAt(c, 0x0052D370, 0x0052D358);  // 0052D353 call 0x0052D370
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0052D35D jz 0x0052D369
        Push(c, c.esi);  // 0052D35F push esi
        CallAt(c, R32(0x92292Cu), 0x0052D366);  // 0052D360 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0052D366 add esp, 0x04
    }
    c.eax = c.esi;  // 0052D369 mov eax, esi
    c.esi = Pop(c);  // 0052D36B pop esi
    return Ret(c, 0x4);  // 0052D36C ret 0x04
}

// AeThreadFunctor_KASSPASS_Dtor (0052D370): (ecx functor) its script strings at +0x10 and +0xC released (ScriptString_Release) and its vtable set to 0x7F48D4 (an SEH frame) (the same code as AeThreadFunctor_PROLOGUE_Dtor, 0x0045BF10, of PROLOGUE)
void AeThreadFunctor_KASSPASS_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052D370 push 0xFFFFFFFF
    Push(c, 0x349153u);  // 0052D372 push 0x349153
    c.eax = R32(c.fs_base);  // 0052D377 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052D37D push eax
    W32(c.fs_base, c.esp);  // 0052D37E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052D385 push ecx
    Push(c, c.esi);  // 0052D386 push esi
    c.esi = c.ecx;  // 0052D387 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0052D389 mov [esp+0x04], esi
    c.ecx = c.esi + 0x10u;  // 0052D38D lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0x1u);  // 0052D390 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0052B970, 0x0052D39D);  // 0052D398 call 0x0052B970
    c.ecx = c.esi + 0xCu;  // 0052D39D lea ecx, [esi+0x0C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0052D3A0 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0052D3AA);  // 0052D3A5 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0052D3AA mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0052D3AE mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0052D3B4 pop esi
    W32(c.fs_base, c.ecx);  // 0052D3B5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052D3BC add esp, 0x10
    return Ret(c);  // 0052D3BF ret
}

// AeThreadFunctor_KASSPASS_DeletingDtor_52D3C0 (0052D3C0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_KASSPASS_DeletingDtor_52D3C0(X86Context& c) {
    Push(c, c.esi);  // 0052D3C0 push esi
    c.esi = c.ecx;  // 0052D3C1 mov esi, ecx
    CallAt(c, 0x0052D3E0, 0x0052D3C8);  // 0052D3C3 call 0x0052D3E0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0052D3CD jz 0x0052D3D9
        Push(c, c.esi);  // 0052D3CF push esi
        CallAt(c, R32(0x92292Cu), 0x0052D3D6);  // 0052D3D0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0052D3D6 add esp, 0x04
    }
    c.eax = c.esi;  // 0052D3D9 mov eax, esi
    c.esi = Pop(c);  // 0052D3DB pop esi
    return Ret(c, 0x4);  // 0052D3DC ret 0x04
}

// AeThreadFunctor_KASSPASS_DeletingDtor_52D430 (0052D430): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_KASSPASS_DeletingDtor_52D430(X86Context& c) {
    Push(c, c.esi);  // 0052D430 push esi
    c.esi = c.ecx;  // 0052D431 mov esi, ecx
    CallAt(c, 0x0052D450, 0x0052D438);  // 0052D433 call 0x0052D450
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0052D43D jz 0x0052D449
        Push(c, c.esi);  // 0052D43F push esi
        CallAt(c, R32(0x92292Cu), 0x0052D446);  // 0052D440 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0052D446 add esp, 0x04
    }
    c.eax = c.esi;  // 0052D449 mov eax, esi
    c.esi = Pop(c);  // 0052D44B pop esi
    return Ret(c, 0x4);  // 0052D44C ret 0x04
}

// BroLvl_kasspass_Dtor_StringC (0052D450): (ecx object) the script string at +0xC released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_StringC, 0x0045BF80, of PROLOGUE)
void BroLvl_kasspass_Dtor_StringC(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052D450 push 0xFFFFFFFF
    Push(c, 0x349128u);  // 0052D452 push 0x349128
    c.eax = R32(c.fs_base);  // 0052D457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052D45D push eax
    W32(c.fs_base, c.esp);  // 0052D45E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052D465 push ecx
    Push(c, c.esi);  // 0052D466 push esi
    c.esi = c.ecx;  // 0052D467 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0052D469 mov [esp+0x04], esi
    c.ecx = c.esi + 0xCu;  // 0052D46D lea ecx, [esi+0x0C]
    W32(c.esp + 0x10u, 0x0u);  // 0052D470 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0052D47D);  // 0052D478 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0052D47D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0052D481 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0052D487 pop esi
    W32(c.fs_base, c.ecx);  // 0052D488 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052D48F add esp, 0x10
    return Ret(c);  // 0052D492 ret
}

// PtrVector_Assign_KASSPASS_52D600 (0052D600): (ecx vector {data, capacity, count}, source*; ret 4) the old data freed (0x2F5E10) when set; when the source has entries: a buffer for its capacity got (0x52C470), the count words copied and data, count and capacity taken from the source; else all three zeroed (the same code as PtrVector_Assign_PROLOGUE_45C270, 0x0045C270, of PROLOGUE)
void PtrVector_Assign_KASSPASS_52D600(X86Context& c) {
    Push(c, c.esi);  // 0052D600 push esi
    Push(c, c.edi);  // 0052D601 push edi
    c.edi = c.ecx;  // 0052D602 mov edi, ecx
    c.eax = R32(c.edi);  // 0052D604 mov eax, [edi]
    if (c.eax != 0) {  // 0052D608 jz 0x0052D613
        Push(c, c.eax);  // 0052D60A push eax
        CallAt(c, 0x002F5E10, 0x0052D610);  // 0052D60B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0052D610 add esp, 0x04
    }
    c.esi = R32(c.esp + 0xCu);  // 0052D613 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x8u);  // 0052D617 mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_0052D655;  // 0052D61C jz 0x0052D655
    c.eax = R32(c.esi + 0x4u);  // 0052D61E mov eax, [esi+0x04]
    Push(c, c.eax);  // 0052D621 push eax
    c.ecx = c.edi;  // 0052D622 mov ecx, edi
    CallAt(c, 0x0052C470, 0x0052D629);  // 0052D624 call 0x0052C470
    c.edx = R32(c.esi + 0x8u);  // 0052D629 mov edx, [esi+0x08]
    c.ecx = 0u;  // 0052D62C xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_0052D642;  // 0052D630 jle 0x0052D642
loc_0052D632:
    c.edx = R32(c.esi);  // 0052D632 mov edx, [esi]
    c.edx = R32(c.edx + c.ecx * 4);  // 0052D634 mov edx, [edx+ecx*4]
    W32(c.eax + c.ecx * 4, c.edx);  // 0052D637 mov [eax+ecx*4], edx
    c.edx = R32(c.esi + 0x8u);  // 0052D63A mov edx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 0052D63D inc ecx
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_0052D632;  // 0052D640 jl 0x0052D632
loc_0052D642:
    W32(c.edi, c.eax);  // 0052D642 mov [edi], eax
    c.eax = R32(c.esi + 0x8u);  // 0052D644 mov eax, [esi+0x08]
    W32(c.edi + 0x8u, c.eax);  // 0052D647 mov [edi+0x08], eax
    c.ecx = R32(c.esi + 0x4u);  // 0052D64A mov ecx, [esi+0x04]
    W32(c.edi + 0x4u, c.ecx);  // 0052D64D mov [edi+0x04], ecx
    c.edi = Pop(c);  // 0052D650 pop edi
    c.esi = Pop(c);  // 0052D651 pop esi
    return Ret(c, 0x4);  // 0052D652 ret 0x04
loc_0052D655:
    W32(c.edi, 0x0u);  // 0052D655 mov dword ptr [edi], 0x00
    W32(c.edi + 0x8u, 0x0u);  // 0052D65B mov dword ptr [edi+0x08], 0x00
    W32(c.edi + 0x4u, 0x0u);  // 0052D662 mov dword ptr [edi+0x04], 0x00
    c.edi = Pop(c);  // 0052D669 pop edi
    c.esi = Pop(c);  // 0052D66A pop esi
    return Ret(c, 0x4);  // 0052D66B ret 0x04
}

// PtrArray_PushBack_KASSPASS (0052D670): (value*) thiscall on an array {data, capacity, count}: when full, a new block of count + 4 words (Scr_Alloc) with the old words copied and the old block freed (Scr_Free); the value appended (ret 4) (the same code as PtrArray_PushBack_ORAN, 0x004B1370, of ORAN)
void PtrArray_PushBack_KASSPASS(X86Context& c) {
    Push(c, c.esi);  // 0052D670 push esi
    c.esi = c.ecx;  // 0052D671 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 0052D673 mov eax, [esi+0x08]
    if (c.eax < R32(c.esi + 0x4u)) goto loc_0052D6C6;  // 0052D679 jb 0x0052D6C6
    Push(c, c.ebx);  // 0052D67B push ebx
    Push(c, c.edi);  // 0052D67C push edi
    c.ebx = c.eax + 0x4u;  // 0052D67D lea ebx, [eax+0x04]
    c.eax = c.ebx * 4;  // 0052D680 lea eax, [ebx*4]
    Push(c, 0x4u);  // 0052D687 push 0x04
    Push(c, c.eax);  // 0052D689 push eax
    CallAt(c, 0x002FB3D0, 0x0052D68F);  // 0052D68A call 0x002FB3D0
    c.ecx = R32(c.esi + 0x8u);  // 0052D68F mov ecx, [esi+0x08]
    c.edi = c.eax;  // 0052D692 mov edi, eax
    c.esp = c.esp + 0x8u;  // 0052D694 add esp, 0x08
    c.eax = 0u;  // 0052D697 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0052D6B0;  // 0052D69B jbe 0x0052D6B0
    c.ecx = c.ecx;  // 0052D69D lea ecx, [ecx]
loc_0052D6A0:
    c.ecx = R32(c.esi);  // 0052D6A0 mov ecx, [esi]
    c.edx = R32(c.ecx + c.eax * 4);  // 0052D6A2 mov edx, [ecx+eax*4]
    W32(c.edi + c.eax * 4, c.edx);  // 0052D6A5 mov [edi+eax*4], edx
    c.ecx = R32(c.esi + 0x8u);  // 0052D6A8 mov ecx, [esi+0x08]
    c.eax = c.eax + 1u;  // 0052D6AB inc eax
    if (c.eax < c.ecx) goto loc_0052D6A0;  // 0052D6AE jb 0x0052D6A0
loc_0052D6B0:
    c.eax = R32(c.esi);  // 0052D6B0 mov eax, [esi]
    if (c.eax != 0) {  // 0052D6B4 jz 0x0052D6BF
        Push(c, c.eax);  // 0052D6B6 push eax
        CallAt(c, 0x002F5E10, 0x0052D6BC);  // 0052D6B7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0052D6BC add esp, 0x04
    }
    W32(c.esi, c.edi);  // 0052D6BF mov [esi], edi
    c.edi = Pop(c);  // 0052D6C1 pop edi
    W32(c.esi + 0x4u, c.ebx);  // 0052D6C2 mov [esi+0x04], ebx
    c.ebx = Pop(c);  // 0052D6C5 pop ebx
loc_0052D6C6:
    c.eax = R32(c.esi + 0x8u);  // 0052D6C6 mov eax, [esi+0x08]
    c.edx = R32(c.esp + 0x8u);  // 0052D6C9 mov edx, [esp+0x08]
    c.ecx = R32(c.esi);  // 0052D6CD mov ecx, [esi]
    c.edx = R32(c.edx);  // 0052D6CF mov edx, [edx]
    W32(c.ecx + c.eax * 4, c.edx);  // 0052D6D1 mov [ecx+eax*4], edx
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 0052D6D4 inc [esi+0x08]
    c.esi = Pop(c);  // 0052D6D7 pop esi
    return Ret(c, 0x4);  // 0052D6D8 ret 0x04
}

// std_uninitialized_copy_u32_KASSPASS (0052D6E0): (first, last, dest) the words of first..last copied to dest, a word written only while dest is not null; returns the end of the destination (the same code as std_uninitialized_copy_u32_PROLOGUE, 0x0045C990, of PROLOGUE)
void std_uninitialized_copy_u32_KASSPASS(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 0052D6E0 mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0x8u);  // 0052D6E4 mov edx, [esp+0x08]
    ua = c.ecx; ub = c.edx;
    c.eax = R32(c.esp + 0xCu);  // 0052D6EA mov eax, [esp+0x0C]
    if (ua == ub) goto loc_0052D704;  // 0052D6EE jz 0x0052D704
    Push(c, c.esi);  // 0052D6F0 push esi
loc_0052D6F1:
    if (c.eax != 0) {  // 0052D6F3 jz 0x0052D6F9
        c.esi = R32(c.ecx);  // 0052D6F5 mov esi, [ecx]
        W32(c.eax, c.esi);  // 0052D6F7 mov [eax], esi
    }
    c.ecx = c.ecx + 0x4u;  // 0052D6F9 add ecx, 0x04
    c.eax = c.eax + 0x4u;  // 0052D6FC add eax, 0x04
    if (c.ecx != c.edx) goto loc_0052D6F1;  // 0052D701 jnz 0x0052D6F1
    c.esi = Pop(c);  // 0052D703 pop esi
loc_0052D704:
    return Ret(c);  // 0052D704 ret
}

// BroLvl_kasspass_NewListHead18 (0052D7A0): a 0x18-byte block from Scr_Alloc (align 4) whose first two words point at itself (an empty list head); each written only when its address is not 0 (the same code as BroLvl_prologue_NewListHead18, 0x0045CA40, of PROLOGUE)
void BroLvl_kasspass_NewListHead18(X86Context& c) {
    Push(c, 0x4u);  // 0052D7A0 push 0x04
    Push(c, 0x18u);  // 0052D7A2 push 0x18
    CallAt(c, 0x002FB3D0, 0x0052D7A9);  // 0052D7A4 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0052D7A9 add esp, 0x08
    if (c.eax != 0) {  // 0052D7AE jz 0x0052D7B2
        W32(c.eax, c.eax);  // 0052D7B0 mov [eax], eax
    }
    c.ecx = c.eax + 0x4u;  // 0052D7B2 lea ecx, [eax+0x04]
    if (c.ecx != 0) {  // 0052D7B7 jz 0x0052D7BB
        W32(c.ecx, c.eax);  // 0052D7B9 mov [ecx], eax
    }
    return Ret(c);  // 0052D7BB ret
}

// PtrVector_Assign_KASSPASS_52D850 (0052D850): (ecx vector {data, capacity, count}, source*; ret 4) the old data freed (0x2F5E10) when set; when the source has entries: a buffer for its capacity got (0x45C950), the count words copied and data, count and capacity taken from the source; else all three zeroed (the same code as PtrVector_Assign_PROLOGUE_45C270, 0x0045C270, of PROLOGUE)
void PtrVector_Assign_KASSPASS_52D850(X86Context& c) {
    Push(c, c.esi);  // 0052D850 push esi
    Push(c, c.edi);  // 0052D851 push edi
    c.edi = c.ecx;  // 0052D852 mov edi, ecx
    c.eax = R32(c.edi);  // 0052D854 mov eax, [edi]
    if (c.eax != 0) {  // 0052D858 jz 0x0052D863
        Push(c, c.eax);  // 0052D85A push eax
        CallAt(c, 0x002F5E10, 0x0052D860);  // 0052D85B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0052D860 add esp, 0x04
    }
    c.esi = R32(c.esp + 0xCu);  // 0052D863 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x8u);  // 0052D867 mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_0052D8A5;  // 0052D86C jz 0x0052D8A5
    c.eax = R32(c.esi + 0x4u);  // 0052D86E mov eax, [esi+0x04]
    Push(c, c.eax);  // 0052D871 push eax
    c.ecx = c.edi;  // 0052D872 mov ecx, edi
    CallAt(c, 0x0045C950, 0x0052D879);  // 0052D874 call 0x0045C950
    c.edx = R32(c.esi + 0x8u);  // 0052D879 mov edx, [esi+0x08]
    c.ecx = 0u;  // 0052D87C xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_0052D892;  // 0052D880 jle 0x0052D892
loc_0052D882:
    c.edx = R32(c.esi);  // 0052D882 mov edx, [esi]
    c.edx = R32(c.edx + c.ecx * 4);  // 0052D884 mov edx, [edx+ecx*4]
    W32(c.eax + c.ecx * 4, c.edx);  // 0052D887 mov [eax+ecx*4], edx
    c.edx = R32(c.esi + 0x8u);  // 0052D88A mov edx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 0052D88D inc ecx
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_0052D882;  // 0052D890 jl 0x0052D882
loc_0052D892:
    W32(c.edi, c.eax);  // 0052D892 mov [edi], eax
    c.eax = R32(c.esi + 0x8u);  // 0052D894 mov eax, [esi+0x08]
    W32(c.edi + 0x8u, c.eax);  // 0052D897 mov [edi+0x08], eax
    c.ecx = R32(c.esi + 0x4u);  // 0052D89A mov ecx, [esi+0x04]
    W32(c.edi + 0x4u, c.ecx);  // 0052D89D mov [edi+0x04], ecx
    c.edi = Pop(c);  // 0052D8A0 pop edi
    c.esi = Pop(c);  // 0052D8A1 pop esi
    return Ret(c, 0x4);  // 0052D8A2 ret 0x04
loc_0052D8A5:
    W32(c.edi, 0x0u);  // 0052D8A5 mov dword ptr [edi], 0x00
    W32(c.edi + 0x8u, 0x0u);  // 0052D8AB mov dword ptr [edi+0x08], 0x00
    W32(c.edi + 0x4u, 0x0u);  // 0052D8B2 mov dword ptr [edi+0x04], 0x00
    c.edi = Pop(c);  // 0052D8B9 pop edi
    c.esi = Pop(c);  // 0052D8BA pop esi
    return Ret(c, 0x4);  // 0052D8BB ret 0x04
}

// BroLvl_kasspass_FreeDataC (0052D940): (ecx object) its block at +0xC given back to the script heap (Scr_Free) when not 0 (the same code as BroLvl_prologue_FreeDataC, 0x0045E770, of PROLOGUE)
void BroLvl_kasspass_FreeDataC(X86Context& c) {
    c.eax = R32(c.ecx + 0xCu);  // 0052D940 mov eax, [ecx+0x0C]
    if (c.eax != 0) {  // 0052D945 jz 0x0052D94E
        Push(c, c.eax);  // 0052D947 push eax
        CallAt(c, 0x002F5E10, 0x0052D94D);  // 0052D948 call 0x002F5E10
        c.ecx = Pop(c);  // 0052D94D pop ecx
    }
    return Ret(c);  // 0052D94E ret
}

// std_uninitialized_fill_n_u32_KASSPASS (0052D950): (dest, n, value*) n words from dest set to *value, a word written only while dest is not null (the same code as std_uninitialized_fill_n_u32_PROLOGUE, 0x0045D6E0, of PROLOGUE)
void std_uninitialized_fill_n_u32_KASSPASS(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0052D950 mov eax, [esp+0x08]
    if (int32_t(c.eax) == 0) goto loc_0052D972;  // 0052D956 jbe 0x0052D972
    c.edx = R32(c.esp + 0xCu);  // 0052D958 mov edx, [esp+0x0C]
    c.ecx = c.eax;  // 0052D95C mov ecx, eax
    c.eax = R32(c.esp + 0x4u);  // 0052D95E mov eax, [esp+0x04]
    Push(c, c.esi);  // 0052D962 push esi
loc_0052D963:
    if (c.eax != 0) {  // 0052D965 jz 0x0052D96B
        c.esi = R32(c.edx);  // 0052D967 mov esi, [edx]
        W32(c.eax, c.esi);  // 0052D969 mov [eax], esi
    }
    c.eax = c.eax + 0x4u;  // 0052D96B add eax, 0x04
    c.ecx = c.ecx - 1u;  // 0052D96E dec ecx
    if (c.ecx != 0) goto loc_0052D963;  // 0052D96F jnz 0x0052D963
    c.esi = Pop(c);  // 0052D971 pop esi
loc_0052D972:
    return Ret(c);  // 0052D972 ret
}

// BroLvl_kasspass_StringList_Erase (0052D980): (ecx list; result, node; ret 8) node unlinked, its string released (0x52BD80) and freed (Scr_Free), the count (+8) lowered, unless node is the list head (+4); *result = node's next (the same code as BroLvl_prologue_StringList_Erase, 0x0045E580, of PROLOGUE)
void BroLvl_kasspass_StringList_Erase(X86Context& c) {
    Push(c, c.ebx);  // 0052D980 push ebx
    Push(c, c.esi);  // 0052D981 push esi
    c.esi = R32(c.esp + 0x10u);  // 0052D982 mov esi, [esp+0x10]
    c.ebx = R32(c.esi);  // 0052D986 mov ebx, [esi]
    Push(c, c.edi);  // 0052D988 push edi
    c.edi = c.ecx;  // 0052D989 mov edi, ecx
    if (c.esi != R32(c.edi + 0x4u)) {  // 0052D98E jz 0x0052D9B6
        c.eax = R32(c.esi + 0x4u);  // 0052D990 mov eax, [esi+0x04]
        c.ecx = R32(c.esi);  // 0052D993 mov ecx, [esi]
        W32(c.eax, c.ecx);  // 0052D995 mov [eax], ecx
        c.edx = R32(c.esi);  // 0052D997 mov edx, [esi]
        c.eax = R32(c.esi + 0x4u);  // 0052D999 mov eax, [esi+0x04]
        c.ecx = c.esi;  // 0052D99C mov ecx, esi
        W32(c.edx + 0x4u, c.eax);  // 0052D99E mov [edx+0x04], eax
        CallAt(c, 0x0052BD80, 0x0052D9A6);  // 0052D9A1 call 0x0052BD80
        Push(c, c.esi);  // 0052D9A6 push esi
        CallAt(c, 0x002F5E10, 0x0052D9AC);  // 0052D9A7 call 0x002F5E10
        c.eax = R32(c.edi + 0x8u);  // 0052D9AC mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 0052D9AF add esp, 0x04
        c.eax = c.eax - 1u;  // 0052D9B2 dec eax
        W32(c.edi + 0x8u, c.eax);  // 0052D9B3 mov [edi+0x08], eax
    }
    c.eax = R32(c.esp + 0x10u);  // 0052D9B6 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0052D9BA pop edi
    c.esi = Pop(c);  // 0052D9BB pop esi
    W32(c.eax, c.ebx);  // 0052D9BC mov [eax], ebx
    c.ebx = Pop(c);  // 0052D9BE pop ebx
    return Ret(c, 0x8);  // 0052D9BF ret 0x08
}

// AeThreadFunctor_KASSPASS_DeletingDtor_52DA80 (0052DA80): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_KASSPASS_DeletingDtor_52DA80(X86Context& c) {
    Push(c, c.esi);  // 0052DA80 push esi
    c.esi = c.ecx;  // 0052DA81 mov esi, ecx
    CallAt(c, 0x0052DAA0, 0x0052DA88);  // 0052DA83 call 0x0052DAA0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0052DA8D jz 0x0052DA99
        Push(c, c.esi);  // 0052DA8F push esi
        CallAt(c, R32(0x92292Cu), 0x0052DA96);  // 0052DA90 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0052DA96 add esp, 0x04
    }
    c.eax = c.esi;  // 0052DA99 mov eax, esi
    c.esi = Pop(c);  // 0052DA9B pop esi
    return Ret(c, 0x4);  // 0052DA9C ret 0x04
}

// AeThreadFunctor7_ent_arrent_str_i_f_f_b_KASSPASS_Dtor (0052DAA0): (ecx functor) its script string at +0x10 released and its block at +0xC freed (Scr_Free), then its vtable set to 0x7F48D4 (an SEH frame) (the same code as AeThreadFunctor7_ent_arrent_str_i_f_f_b_PROLOGUE_Dtor, 0x0045E380, of PROLOGUE)
void AeThreadFunctor7_ent_arrent_str_i_f_f_b_KASSPASS_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0052DAA0 push 0xFFFFFFFF
    Push(c, 0x3491F3u);  // 0052DAA2 push 0x3491F3
    c.eax = R32(c.fs_base);  // 0052DAA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052DAAD push eax
    W32(c.fs_base, c.esp);  // 0052DAAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052DAB5 push ecx
    Push(c, c.esi);  // 0052DAB6 push esi
    c.esi = c.ecx;  // 0052DAB7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0052DAB9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x18u;  // 0052DABD lea ecx, [esi+0x18]
    W32(c.esp + 0x10u, 0x1u);  // 0052DAC0 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0052DACD);  // 0052DAC8 call 0x0011D640
    c.eax = R32(c.esi + 0xCu);  // 0052DACD mov eax, [esi+0x0C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0052DAD2 mov byte ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0052DAD7 jz 0x0052DAE2
        Push(c, c.eax);  // 0052DAD9 push eax
        CallAt(c, 0x002F5E10, 0x0052DADF);  // 0052DADA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0052DADF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 0052DAE2 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0052DAE6 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0052DAEC pop esi
    W32(c.fs_base, c.ecx);  // 0052DAED mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052DAF4 add esp, 0x10
    return Ret(c);  // 0052DAF7 ret
}

// std_list_Clear_KASSPASS_52DC30 (0052DC30): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (0x52BD80) and the node freed (0x2F5E10), walking until the head comes round (the same code as std_list_Clear_PROLOGUE_45E540, 0x0045E540, of PROLOGUE)
void std_list_Clear_KASSPASS_52DC30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0052DC30 push esi
    Push(c, c.edi);  // 0052DC31 push edi
    c.edi = c.ecx;  // 0052DC32 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 0052DC34 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 0052DC37 mov esi, [eax]
    W32(c.eax, c.eax);  // 0052DC39 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 0052DC3B mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 0052DC3E mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 0052DC44 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_0052DC6C;  // 0052DC4B jz 0x0052DC6C
    Push(c, c.ebx);  // 0052DC4D push ebx
    c.edi = c.edi;  // 0052DC4E mov edi, edi
loc_0052DC50:
    c.ebx = R32(c.esi);  // 0052DC50 mov ebx, [esi]
    c.ecx = c.esi;  // 0052DC52 mov ecx, esi
    CallAt(c, 0x0052BD80, 0x0052DC59);  // 0052DC54 call 0x0052BD80
    Push(c, c.esi);  // 0052DC59 push esi
    CallAt(c, 0x002F5E10, 0x0052DC5F);  // 0052DC5A call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 0052DC5F mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 0052DC62 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 0052DC67 mov esi, ebx
    if (ua != ub) goto loc_0052DC50;  // 0052DC69 jnz 0x0052DC50
    c.ebx = Pop(c);  // 0052DC6B pop ebx
loc_0052DC6C:
    c.edi = Pop(c);  // 0052DC6C pop edi
    c.esi = Pop(c);  // 0052DC6D pop esi
    return Ret(c);  // 0052DC6E ret
}

// BroLvl_kasspass_UninitFillN (0052DC70): (first, n, value; ret 0xC) std_UninitializedFillN4_PROLOGUE (first, n, value, ecx, value) and first + n*4 returned (the same code as BroLvl_prologue_UninitFillN, 0x0045E5D0, of PROLOGUE)
void BroLvl_kasspass_UninitFillN(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0052DC70 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 0052DC74 push esi
    c.esi = R32(c.esp + 0xCu);  // 0052DC75 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 0052DC79 push edi
    c.edi = R32(c.esp + 0xCu);  // 0052DC7A mov edi, [esp+0x0C]
    Push(c, c.eax);  // 0052DC7E push eax
    Push(c, c.ecx);  // 0052DC7F push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0052DC80 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0052DC84 push ecx
    Push(c, c.esi);  // 0052DC85 push esi
    Push(c, c.edi);  // 0052DC86 push edi
    CallAt(c, 0x0052D950, 0x0052DC8C);  // 0052DC87 call 0x0052D950
    c.esp = c.esp + 0x14u;  // 0052DC8C add esp, 0x14
    c.eax = c.edi + c.esi * 4;  // 0052DC8F lea eax, [edi+esi*4]
    c.edi = Pop(c);  // 0052DC92 pop edi
    c.esi = Pop(c);  // 0052DC93 pop esi
    return Ret(c, 0xC);  // 0052DC94 ret 0x0C
}

// BroLvl_kasspass_DynArray_Clear (0052DD70): (ecx array) its data (+4) freed (Scr_Free) when not 0, and +4, +8 and +0xC set to 0 (the same code as BroLvl_prologue_DynArray_Clear, 0x0045E780, of PROLOGUE)
void BroLvl_kasspass_DynArray_Clear(X86Context& c) {
    Push(c, c.esi);  // 0052DD70 push esi
    c.esi = c.ecx;  // 0052DD71 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0052DD73 mov eax, [esi+0x04]
    if (c.eax != 0) {  // 0052DD78 jz 0x0052DD83
        Push(c, c.eax);  // 0052DD7A push eax
        CallAt(c, 0x002F5E10, 0x0052DD80);  // 0052DD7B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0052DD80 add esp, 0x04
    }
    W32(c.esi + 0x4u, 0x0u);  // 0052DD83 mov dword ptr [esi+0x04], 0x00
    W32(c.esi + 0x8u, 0x0u);  // 0052DD8A mov dword ptr [esi+0x08], 0x00
    W32(c.esi + 0xCu, 0x0u);  // 0052DD91 mov dword ptr [esi+0x0C], 0x00
    c.esi = Pop(c);  // 0052DD98 pop esi
    return Ret(c);  // 0052DD99 ret
}

// PtrVector_Erase_KASSPASS (0052DDA0): (ecx vector, out*, first, last; ret 0xC) erase: the words from last to the end (+8) moved down to first and the end set after them; *out = first; returns out (the same code as PtrVector_Erase_PROLOGUE, 0x0045E9D0, of PROLOGUE)
void PtrVector_Erase_KASSPASS(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);  // 0052DDA0 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 0052DDA4 push edi
    c.edi = R32(c.esp + 0xCu);  // 0052DDA5 mov edi, [esp+0x0C]
    if (c.edi == c.eax) goto loc_0052DDCB;  // 0052DDAB jz 0x0052DDCB
    Push(c, c.esi);  // 0052DDAD push esi
    c.esi = R32(c.ecx + 0x8u);  // 0052DDAE mov esi, [ecx+0x08]
    ua = c.eax; ub = c.esi;
    c.edx = c.edi;  // 0052DDB3 mov edx, edi
    if (ua == ub) goto loc_0052DDC7;  // 0052DDB5 jz 0x0052DDC7
    Push(c, c.ebx);  // 0052DDB7 push ebx
loc_0052DDB8:
    c.ebx = R32(c.eax);  // 0052DDB8 mov ebx, [eax]
    W32(c.edx, c.ebx);  // 0052DDBA mov [edx], ebx
    c.eax = c.eax + 0x4u;  // 0052DDBC add eax, 0x04
    c.edx = c.edx + 0x4u;  // 0052DDBF add edx, 0x04
    if (c.eax != c.esi) goto loc_0052DDB8;  // 0052DDC4 jnz 0x0052DDB8
    c.ebx = Pop(c);  // 0052DDC6 pop ebx
loc_0052DDC7:
    W32(c.ecx + 0x8u, c.edx);  // 0052DDC7 mov [ecx+0x08], edx
    c.esi = Pop(c);  // 0052DDCA pop esi
loc_0052DDCB:
    c.eax = R32(c.esp + 0x8u);  // 0052DDCB mov eax, [esp+0x08]
    W32(c.eax, c.edi);  // 0052DDCF mov [eax], edi
    c.edi = Pop(c);  // 0052DDD1 pop edi
    return Ret(c, 0xC);  // 0052DDD2 ret 0x0C
}

// std_list_BuyNodeEntArray_KASSPASS (0052DDE0): (next, prev, pair*; ret 0xC) a 0x18-byte list node allocated (0x2FB3D0, in an SEH frame); when it is not null: next and prev stored, the key word copied to +8 and the vector at pair+4 copied to +0xC (0x52D600, on a zeroed vector); returns the node (the same code as std_list_BuyNodeEntArray_PROLOGUE, 0x0045EA30, of PROLOGUE)
void std_list_BuyNodeEntArray_KASSPASS(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0052DDE0 push ebp
    c.ebp = c.esp;  // 0052DDE1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0052DDE3 push 0xFFFFFFFF
    Push(c, 0x349231u);  // 0052DDE5 push 0x349231
    c.eax = R32(c.fs_base);  // 0052DDEA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052DDF0 push eax
    W32(c.fs_base, c.esp);  // 0052DDF1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0052DDF8 sub esp, 0x0C
    Push(c, c.ebx);  // 0052DDFB push ebx
    Push(c, c.esi);  // 0052DDFC push esi
    Push(c, c.edi);  // 0052DDFD push edi
    W32(c.ebp - 0x10u, c.esp);  // 0052DDFE mov [ebp-0x10], esp
    Push(c, 0x4u);  // 0052DE01 push 0x04
    Push(c, 0x18u);  // 0052DE03 push 0x18
    CallAt(c, 0x002FB3D0, 0x0052DE0A);  // 0052DE05 call 0x002FB3D0
    c.esi = c.eax;  // 0052DE0A mov esi, eax
    c.edx = 0u;  // 0052DE0C xor edx, edx
    c.esp = c.esp + 0x8u;  // 0052DE0E add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0052DE11 mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, c.edx);  // 0052DE14 mov [ebp-0x04], edx
    W32(c.ebp - 0x18u, c.esi);  // 0052DE17 mov [ebp-0x18], esi
    ua = c.esi; ub = c.edx;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0052DE1C mov byte ptr [ebp-0x04], 0x01
    if (ua != ub) {  // 0052DE20 jz 0x0052DE49
        c.eax = R32(c.ebp + 0x8u);  // 0052DE22 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0052DE25 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0052DE28 mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0052DE2A mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0052DE2D mov [esi+0x04], ecx
        c.ecx = R32(c.eax);  // 0052DE30 mov ecx, [eax]
        W32(c.esi + 0x8u, c.ecx);  // 0052DE32 mov [esi+0x08], ecx
        c.ecx = c.esi + 0xCu;  // 0052DE35 lea ecx, [esi+0x0C]
        c.eax = c.eax + 0x4u;  // 0052DE38 add eax, 0x04
        Push(c, c.eax);  // 0052DE3B push eax
        W32(c.ecx, c.edx);  // 0052DE3C mov [ecx], edx
        W32(c.ecx + 0x4u, c.edx);  // 0052DE3E mov [ecx+0x04], edx
        W32(c.ecx + 0x8u, c.edx);  // 0052DE41 mov [ecx+0x08], edx
        CallAt(c, 0x0052D600, 0x0052DE49);  // 0052DE44 call 0x0052D600
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0052DE49 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0052DE4C pop edi
    c.eax = c.esi;  // 0052DE4D mov eax, esi
    c.esi = Pop(c);  // 0052DE4F pop esi
    W32(c.fs_base, c.ecx);  // 0052DE50 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052DE57 pop ebx
    c.esp = c.ebp;  // 0052DE58 mov esp, ebp
    c.ebp = Pop(c);  // 0052DE5A pop ebp
    return Ret(c, 0xC);  // 0052DE5B ret 0x0C
}

// std_list_Clear_KASSPASS_52DE80 (0052DE80): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (0x52D940) and the node freed (0x2F5E10), walking until the head comes round (the same code as std_list_Clear_PROLOGUE_45E540, 0x0045E540, of PROLOGUE)
void std_list_Clear_KASSPASS_52DE80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0052DE80 push esi
    Push(c, c.edi);  // 0052DE81 push edi
    c.edi = c.ecx;  // 0052DE82 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 0052DE84 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 0052DE87 mov esi, [eax]
    W32(c.eax, c.eax);  // 0052DE89 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 0052DE8B mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 0052DE8E mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 0052DE94 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_0052DEBC;  // 0052DE9B jz 0x0052DEBC
    Push(c, c.ebx);  // 0052DE9D push ebx
    c.edi = c.edi;  // 0052DE9E mov edi, edi
loc_0052DEA0:
    c.ebx = R32(c.esi);  // 0052DEA0 mov ebx, [esi]
    c.ecx = c.esi;  // 0052DEA2 mov ecx, esi
    CallAt(c, 0x0052D940, 0x0052DEA9);  // 0052DEA4 call 0x0052D940
    Push(c, c.esi);  // 0052DEA9 push esi
    CallAt(c, 0x002F5E10, 0x0052DEAF);  // 0052DEAA call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 0052DEAF mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 0052DEB2 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 0052DEB7 mov esi, ebx
    if (ua != ub) goto loc_0052DEA0;  // 0052DEB9 jnz 0x0052DEA0
    c.ebx = Pop(c);  // 0052DEBB pop ebx
loc_0052DEBC:
    c.edi = Pop(c);  // 0052DEBC pop edi
    c.esi = Pop(c);  // 0052DEBD pop esi
    return Ret(c);  // 0052DEBE ret
}

// std_list_BuyNodeEntArray_KASSPASS_52DEC0 (0052DEC0): (next, prev, pair*; ret 0xC) a 0x18-byte list node allocated (0x2FB3D0, in an SEH frame); when it is not null: next and prev stored, the key word copied to +8 and the vector at pair+4 copied to +0xC (0x45C270, on a zeroed vector); returns the node (the same code as std_list_BuyNodeEntArray_PROLOGUE, 0x0045EA30, of PROLOGUE)
void std_list_BuyNodeEntArray_KASSPASS_52DEC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0052DEC0 push ebp
    c.ebp = c.esp;  // 0052DEC1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0052DEC3 push 0xFFFFFFFF
    Push(c, 0x349251u);  // 0052DEC5 push 0x349251
    c.eax = R32(c.fs_base);  // 0052DECA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052DED0 push eax
    W32(c.fs_base, c.esp);  // 0052DED1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0052DED8 sub esp, 0x0C
    Push(c, c.ebx);  // 0052DEDB push ebx
    Push(c, c.esi);  // 0052DEDC push esi
    Push(c, c.edi);  // 0052DEDD push edi
    W32(c.ebp - 0x10u, c.esp);  // 0052DEDE mov [ebp-0x10], esp
    Push(c, 0x4u);  // 0052DEE1 push 0x04
    Push(c, 0x18u);  // 0052DEE3 push 0x18
    CallAt(c, 0x002FB3D0, 0x0052DEEA);  // 0052DEE5 call 0x002FB3D0
    c.esi = c.eax;  // 0052DEEA mov esi, eax
    c.edx = 0u;  // 0052DEEC xor edx, edx
    c.esp = c.esp + 0x8u;  // 0052DEEE add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0052DEF1 mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, c.edx);  // 0052DEF4 mov [ebp-0x04], edx
    W32(c.ebp - 0x18u, c.esi);  // 0052DEF7 mov [ebp-0x18], esi
    ua = c.esi; ub = c.edx;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0052DEFC mov byte ptr [ebp-0x04], 0x01
    if (ua != ub) {  // 0052DF00 jz 0x0052DF29
        c.eax = R32(c.ebp + 0x8u);  // 0052DF02 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0052DF05 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0052DF08 mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0052DF0A mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0052DF0D mov [esi+0x04], ecx
        c.ecx = R32(c.eax);  // 0052DF10 mov ecx, [eax]
        W32(c.esi + 0x8u, c.ecx);  // 0052DF12 mov [esi+0x08], ecx
        c.ecx = c.esi + 0xCu;  // 0052DF15 lea ecx, [esi+0x0C]
        c.eax = c.eax + 0x4u;  // 0052DF18 add eax, 0x04
        Push(c, c.eax);  // 0052DF1B push eax
        W32(c.ecx, c.edx);  // 0052DF1C mov [ecx], edx
        W32(c.ecx + 0x4u, c.edx);  // 0052DF1E mov [ecx+0x04], edx
        W32(c.ecx + 0x8u, c.edx);  // 0052DF21 mov [ecx+0x08], edx
        CallAt(c, 0x0045C270, 0x0052DF29);  // 0052DF24 call 0x0045C270
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0052DF29 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0052DF2C pop edi
    c.eax = c.esi;  // 0052DF2D mov eax, esi
    c.esi = Pop(c);  // 0052DF2F pop esi
    W32(c.fs_base, c.ecx);  // 0052DF30 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052DF37 pop ebx
    c.esp = c.ebp;  // 0052DF38 mov esp, ebp
    c.ebp = Pop(c);  // 0052DF3A pop ebp
    return Ret(c, 0xC);  // 0052DF3B ret 0x0C
}

// HashMap_Dtor_KASSPASS (0052DFD0): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x0045e540) and the list head freed (an SEH frame) (the same code as HashMap_Dtor_PROLOGUE, 0x0045EBE0, of PROLOGUE)
void HashMap_Dtor_KASSPASS(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0052DFD0 push 0xFFFFFFFF
    Push(c, 0x34931Bu);  // 0052DFD2 push 0x34931B
    c.eax = R32(c.fs_base);  // 0052DFD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052DFDD push eax
    W32(c.fs_base, c.esp);  // 0052DFDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052DFE5 push ecx
    Push(c, c.esi);  // 0052DFE6 push esi
    c.esi = c.ecx;  // 0052DFE7 mov esi, ecx
    Push(c, c.edi);  // 0052DFE9 push edi
    W32(c.esp + 0x8u, c.esi);  // 0052DFEA mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 0052DFEE mov eax, [esi+0x14]
    c.edi = 0u;  // 0052DFF1 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 0052DFF5 mov [esp+0x14], edi
    if (ua != ub) {  // 0052DFF9 jz 0x0052E004
        Push(c, c.eax);  // 0052DFFB push eax
        CallAt(c, 0x002F5E10, 0x0052E001);  // 0052DFFC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0052E001 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 0052E004 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 0052E007 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 0052E00A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 0052E00D add esi, 0x04
    c.ecx = c.esi;  // 0052E010 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0052E012 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0052DC30, 0x0052E01F);  // 0052E01A call 0x0052DC30
    c.eax = R32(c.esi + 0x4u);  // 0052E01F mov eax, [esi+0x04]
    Push(c, c.eax);  // 0052E022 push eax
    CallAt(c, 0x002F5E10, 0x0052E028);  // 0052E023 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 0052E028 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0052E02C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 0052E02F mov [esi+0x04], edi
    c.edi = Pop(c);  // 0052E032 pop edi
    c.esi = Pop(c);  // 0052E033 pop esi
    W32(c.fs_base, c.ecx);  // 0052E034 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052E03B add esp, 0x10
    return Ret(c);  // 0052E03E ret
}

// std_list_IncSize_KASSPASS (0052E040): (ecx list; n; ret 4) the size (+8) raised by n; when it would pass 0x05D1745D a length_error "list<T> too long" (0x831848, std_exception_CtorString) is thrown (_CxxThrowException) (an SEH frame) (the same code as std_list_IncSize_PROLOGUE, 0x0045EAD0, of PROLOGUE)
void std_list_IncSize_KASSPASS(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0052E040 mov eax, fs:[0x00000000]
    c.edx = R32(c.esp + 0x4u);  // 0052E046 mov edx, [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0052E04A push 0xFFFFFFFF
    Push(c, 0x349268u);  // 0052E04C push 0x349268
    Push(c, c.eax);  // 0052E051 push eax
    W32(c.fs_base, c.esp);  // 0052E052 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x8u);  // 0052E059 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x44u;  // 0052E05C sub esp, 0x44
    Push(c, c.esi);  // 0052E05F push esi
    c.esi = 0x5D1745Du;  // 0052E060 mov esi, 0x5D1745D
    c.esi = c.esi - c.eax;  // 0052E065 sub esi, eax
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 0052E069 pop esi
    if (ua < ub) {  // 0052E06A jnb 0x0052E0BD
        Push(c, 0x10u);  // 0052E06C push 0x10
        Push(c, 0x831848u);  // 0052E06E push 0x831848
        c.ecx = c.esp + 0x8u;  // 0052E073 lea ecx, [esp+0x08]
        W32(c.esp + 0x20u, 0xFu);  // 0052E077 mov dword ptr [esp+0x20], 0x0F
        W32(c.esp + 0x1Cu, 0x0u);  // 0052E07F mov dword ptr [esp+0x1C], 0x00
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 0052E087 mov byte ptr [esp+0x0C], 0x00
        CallAt(c, 0x00015920, 0x0052E091);  // 0052E08C call 0x00015920
        c.eax = c.esp;  // 0052E091 lea eax, [esp]
        Push(c, c.eax);  // 0052E094 push eax
        c.ecx = c.esp + 0x20u;  // 0052E095 lea ecx, [esp+0x20]
        W32(c.esp + 0x50u, 0x0u);  // 0052E099 mov dword ptr [esp+0x50], 0x00
        CallAt(c, 0x00013D90, 0x0052E0A6);  // 0052E0A1 call 0x00013D90
        Push(c, 0x895AF4u);  // 0052E0A6 push 0x895AF4
        c.ecx = c.esp + 0x20u;  // 0052E0AB lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0052E0AF push ecx
        W32(c.esp + 0x24u, 0x7F7784u);  // 0052E0B0 mov dword ptr [esp+0x24], 0x7F7784
        CallAt(c, 0x001F2302, 0x0052E0BD);  // 0052E0B8 call 0x001F2302
    }
    c.eax = c.eax + c.edx;  // 0052E0BD add eax, edx
    W32(c.ecx + 0x8u, c.eax);  // 0052E0BF mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x44u);  // 0052E0C2 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 0052E0C6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 0052E0CD add esp, 0x50
    return Ret(c, 0x4);  // 0052E0D0 ret 0x04
}

// std_list_IncSize_KASSPASS_52E330 (0052E330): (ecx list; n; ret 4) the size (+8) raised by n; when it would pass 0x0CCCCCCC a length_error "list<T> too long" (0x831848, std_exception_CtorString) is thrown (_CxxThrowException) (an SEH frame) (the same code as std_list_IncSize_PROLOGUE, 0x0045EAD0, of PROLOGUE)
void std_list_IncSize_KASSPASS_52E330(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0052E330 mov eax, fs:[0x00000000]
    c.edx = R32(c.esp + 0x4u);  // 0052E336 mov edx, [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0052E33A push 0xFFFFFFFF
    Push(c, 0x349268u);  // 0052E33C push 0x349268
    Push(c, c.eax);  // 0052E341 push eax
    W32(c.fs_base, c.esp);  // 0052E342 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x8u);  // 0052E349 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x44u;  // 0052E34C sub esp, 0x44
    Push(c, c.esi);  // 0052E34F push esi
    c.esi = 0xCCCCCCCu;  // 0052E350 mov esi, 0xCCCCCCC
    c.esi = c.esi - c.eax;  // 0052E355 sub esi, eax
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 0052E359 pop esi
    if (ua < ub) {  // 0052E35A jnb 0x0052E3AD
        Push(c, 0x10u);  // 0052E35C push 0x10
        Push(c, 0x831848u);  // 0052E35E push 0x831848
        c.ecx = c.esp + 0x8u;  // 0052E363 lea ecx, [esp+0x08]
        W32(c.esp + 0x20u, 0xFu);  // 0052E367 mov dword ptr [esp+0x20], 0x0F
        W32(c.esp + 0x1Cu, 0x0u);  // 0052E36F mov dword ptr [esp+0x1C], 0x00
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 0052E377 mov byte ptr [esp+0x0C], 0x00
        CallAt(c, 0x00015920, 0x0052E381);  // 0052E37C call 0x00015920
        c.eax = c.esp;  // 0052E381 lea eax, [esp]
        Push(c, c.eax);  // 0052E384 push eax
        c.ecx = c.esp + 0x20u;  // 0052E385 lea ecx, [esp+0x20]
        W32(c.esp + 0x50u, 0x0u);  // 0052E389 mov dword ptr [esp+0x50], 0x00
        CallAt(c, 0x00013D90, 0x0052E396);  // 0052E391 call 0x00013D90
        Push(c, 0x895AF4u);  // 0052E396 push 0x895AF4
        c.ecx = c.esp + 0x20u;  // 0052E39B lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0052E39F push ecx
        W32(c.esp + 0x24u, 0x7F7784u);  // 0052E3A0 mov dword ptr [esp+0x24], 0x7F7784
        CallAt(c, 0x001F2302, 0x0052E3AD);  // 0052E3A8 call 0x001F2302
    }
    c.eax = c.eax + c.edx;  // 0052E3AD add eax, edx
    W32(c.ecx + 0x8u, c.eax);  // 0052E3AF mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x44u);  // 0052E3B2 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 0052E3B6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 0052E3BD add esp, 0x50
    return Ret(c, 0x4);  // 0052E3C0 ret 0x04
}

// std_list_IncSize_KASSPASS_52E620 (0052E620): (ecx list; n; ret 4) the size (+8) raised by n; when it would pass 0x0FFFFFFF a length_error "list<T> too long" (0x831848, std_exception_CtorString) is thrown (_CxxThrowException) (an SEH frame) (the same code as std_list_IncSize_PROLOGUE, 0x0045EAD0, of PROLOGUE)
void std_list_IncSize_KASSPASS_52E620(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0052E620 mov eax, fs:[0x00000000]
    c.edx = R32(c.esp + 0x4u);  // 0052E626 mov edx, [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0052E62A push 0xFFFFFFFF
    Push(c, 0x349268u);  // 0052E62C push 0x349268
    Push(c, c.eax);  // 0052E631 push eax
    W32(c.fs_base, c.esp);  // 0052E632 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x8u);  // 0052E639 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x44u;  // 0052E63C sub esp, 0x44
    Push(c, c.esi);  // 0052E63F push esi
    c.esi = 0xFFFFFFFu;  // 0052E640 mov esi, 0xFFFFFFF
    c.esi = c.esi - c.eax;  // 0052E645 sub esi, eax
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 0052E649 pop esi
    if (ua < ub) {  // 0052E64A jnb 0x0052E69D
        Push(c, 0x10u);  // 0052E64C push 0x10
        Push(c, 0x831848u);  // 0052E64E push 0x831848
        c.ecx = c.esp + 0x8u;  // 0052E653 lea ecx, [esp+0x08]
        W32(c.esp + 0x20u, 0xFu);  // 0052E657 mov dword ptr [esp+0x20], 0x0F
        W32(c.esp + 0x1Cu, 0x0u);  // 0052E65F mov dword ptr [esp+0x1C], 0x00
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 0052E667 mov byte ptr [esp+0x0C], 0x00
        CallAt(c, 0x00015920, 0x0052E671);  // 0052E66C call 0x00015920
        c.eax = c.esp;  // 0052E671 lea eax, [esp]
        Push(c, c.eax);  // 0052E674 push eax
        c.ecx = c.esp + 0x20u;  // 0052E675 lea ecx, [esp+0x20]
        W32(c.esp + 0x50u, 0x0u);  // 0052E679 mov dword ptr [esp+0x50], 0x00
        CallAt(c, 0x00013D90, 0x0052E686);  // 0052E681 call 0x00013D90
        Push(c, 0x895AF4u);  // 0052E686 push 0x895AF4
        c.ecx = c.esp + 0x20u;  // 0052E68B lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0052E68F push ecx
        W32(c.esp + 0x24u, 0x7F7784u);  // 0052E690 mov dword ptr [esp+0x24], 0x7F7784
        CallAt(c, 0x001F2302, 0x0052E69D);  // 0052E698 call 0x001F2302
    }
    c.eax = c.eax + c.edx;  // 0052E69D add eax, edx
    W32(c.ecx + 0x8u, c.eax);  // 0052E69F mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x44u);  // 0052E6A2 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 0052E6A6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 0052E6AD add esp, 0x50
    return Ret(c, 0x4);  // 0052E6B0 ret 0x04
}

// BroLvl_kasspass_StringList_Erase_52E6C0 (0052E6C0): (ecx list; result, node; ret 8) node unlinked, its string released (0x45E770) and freed (Scr_Free), the count (+8) lowered, unless node is the list head (+4); *result = node's next (the same code as BroLvl_prologue_StringList_Erase, 0x0045E580, of PROLOGUE)
void BroLvl_kasspass_StringList_Erase_52E6C0(X86Context& c) {
    Push(c, c.ebx);  // 0052E6C0 push ebx
    Push(c, c.esi);  // 0052E6C1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0052E6C2 mov esi, [esp+0x10]
    c.ebx = R32(c.esi);  // 0052E6C6 mov ebx, [esi]
    Push(c, c.edi);  // 0052E6C8 push edi
    c.edi = c.ecx;  // 0052E6C9 mov edi, ecx
    if (c.esi != R32(c.edi + 0x4u)) {  // 0052E6CE jz 0x0052E6F6
        c.eax = R32(c.esi + 0x4u);  // 0052E6D0 mov eax, [esi+0x04]
        c.ecx = R32(c.esi);  // 0052E6D3 mov ecx, [esi]
        W32(c.eax, c.ecx);  // 0052E6D5 mov [eax], ecx
        c.edx = R32(c.esi);  // 0052E6D7 mov edx, [esi]
        c.eax = R32(c.esi + 0x4u);  // 0052E6D9 mov eax, [esi+0x04]
        c.ecx = c.esi;  // 0052E6DC mov ecx, esi
        W32(c.edx + 0x4u, c.eax);  // 0052E6DE mov [edx+0x04], eax
        CallAt(c, 0x0045E770, 0x0052E6E6);  // 0052E6E1 call 0x0045E770
        Push(c, c.esi);  // 0052E6E6 push esi
        CallAt(c, 0x002F5E10, 0x0052E6EC);  // 0052E6E7 call 0x002F5E10
        c.eax = R32(c.edi + 0x8u);  // 0052E6EC mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 0052E6EF add esp, 0x04
        c.eax = c.eax - 1u;  // 0052E6F2 dec eax
        W32(c.edi + 0x8u, c.eax);  // 0052E6F3 mov [edi+0x08], eax
    }
    c.eax = R32(c.esp + 0x10u);  // 0052E6F6 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0052E6FA pop edi
    c.esi = Pop(c);  // 0052E6FB pop esi
    W32(c.eax, c.ebx);  // 0052E6FC mov [eax], ebx
    c.ebx = Pop(c);  // 0052E6FE pop ebx
    return Ret(c, 0x8);  // 0052E6FF ret 0x08
}

// std_vector_Buy4_KASSPASS (0052E710): (ecx vector; n; ret 4) the vector's three words zeroed; for n not 0 a block of n words from Scr_Alloc (align 4; std_vector_Xlen_PROLOGUE first when n is above 0x3FFFFFFF) set as begin, end and end of storage at +4, +8, +0xC; al 1, or 0 when n is 0 (the same code as std_vector_Buy4_PROLOGUE, 0x0045F150, of PROLOGUE)
void std_vector_Buy4_KASSPASS(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0052E710 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0052E714 push esi
    c.esi = c.ecx;  // 0052E715 mov esi, ecx
    c.ecx = 0u;  // 0052E717 xor ecx, ecx
    ua = c.eax; ub = c.ecx;
    W32(c.esi + 0x4u, c.ecx);  // 0052E71B mov [esi+0x04], ecx
    W32(c.esi + 0x8u, c.ecx);  // 0052E71E mov [esi+0x08], ecx
    W32(c.esi + 0xCu, c.ecx);  // 0052E721 mov [esi+0x0C], ecx
    if (ua == ub) {  // 0052E724 jnz 0x0052E72C
        SetLow8(c.eax, 0u);  // 0052E726 xor al, al
        c.esi = Pop(c);  // 0052E728 pop esi
        return Ret(c, 0x4);  // 0052E729 ret 0x04
    }
    if (c.eax > 0x3FFFFFFFu) {  // 0052E731 jbe 0x0052E73A
        c.ecx = c.esi;  // 0052E733 mov ecx, esi
        CallAt(c, 0x0052DF60, 0x0052E73A);  // 0052E735 call 0x0052DF60
    }
    Push(c, c.edi);  // 0052E73A push edi
    c.edi = c.eax * 4;  // 0052E73B lea edi, [eax*4]
    Push(c, 0x4u);  // 0052E742 push 0x04
    Push(c, c.edi);  // 0052E744 push edi
    CallAt(c, 0x002FB3D0, 0x0052E74A);  // 0052E745 call 0x002FB3D0
    c.edi = c.edi + c.eax;  // 0052E74A add edi, eax
    c.esp = c.esp + 0x8u;  // 0052E74C add esp, 0x08
    W32(c.esi + 0xCu, c.edi);  // 0052E74F mov [esi+0x0C], edi
    W32(c.esi + 0x4u, c.eax);  // 0052E752 mov [esi+0x04], eax
    W32(c.esi + 0x8u, c.eax);  // 0052E755 mov [esi+0x08], eax
    c.edi = Pop(c);  // 0052E758 pop edi
    SetLow8(c.eax, 0x1u);  // 0052E759 mov al, 0x01
    c.esi = Pop(c);  // 0052E75B pop esi
    return Ret(c, 0x4);  // 0052E75C ret 0x04
}

// WordVector_Resize_KASSPASS (0052E780): (ecx vector {?, begin, end}, n, value; ret 8) resize: a size under n grown by n-size copies of value at the end (0x52E0E0); a size over n cut back to n (0x52DDA0) (the same code as WordVector_Resize_PROLOGUE, 0x0045F250, of PROLOGUE)
void WordVector_Resize_KASSPASS(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x4u);  // 0052E780 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0052E785 jnz 0x0052E78B
        c.eax = 0u;  // 0052E787 xor eax, eax
        goto loc_0052E793;  // 0052E789 jmp 0x0052E793
    }
    c.eax = R32(c.ecx + 0x8u);  // 0052E78B mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0052E78E sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052E790 sar eax, 0x02
loc_0052E793:
    Push(c, c.esi);  // 0052E793 push esi
    c.esi = R32(c.esp + 0x8u);  // 0052E794 mov esi, [esp+0x08]
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 0052E79A push edi
    if (ua >= ub) goto loc_0052E7C3;  // 0052E79B jnb 0x0052E7C3
    if (c.edx == 0) {  // 0052E79F jnz 0x0052E7A5
        c.eax = 0u;  // 0052E7A1 xor eax, eax
        goto loc_0052E7AD;  // 0052E7A3 jmp 0x0052E7AD
    }
    c.eax = R32(c.ecx + 0x8u);  // 0052E7A5 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0052E7A8 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052E7AA sar eax, 0x02
loc_0052E7AD:
    c.edx = R32(c.ecx + 0x8u);  // 0052E7AD mov edx, [ecx+0x08]
    c.edi = c.esp + 0x10u;  // 0052E7B0 lea edi, [esp+0x10]
    Push(c, c.edi);  // 0052E7B4 push edi
    c.esi = c.esi - c.eax;  // 0052E7B5 sub esi, eax
    Push(c, c.esi);  // 0052E7B7 push esi
    Push(c, c.edx);  // 0052E7B8 push edx
    CallAt(c, 0x0052E0E0, 0x0052E7BE);  // 0052E7B9 call 0x0052E0E0
    c.edi = Pop(c);  // 0052E7BE pop edi
    c.esi = Pop(c);  // 0052E7BF pop esi
    return Ret(c, 0x8);  // 0052E7C0 ret 0x08
loc_0052E7C3:
    if (c.edx == 0) goto loc_0052E7E4;  // 0052E7C5 jz 0x0052E7E4
    c.edi = R32(c.ecx + 0x8u);  // 0052E7C7 mov edi, [ecx+0x08]
    c.eax = c.edi;  // 0052E7CA mov eax, edi
    c.eax = c.eax - c.edx;  // 0052E7CC sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052E7CE sar eax, 0x02
    if (c.esi >= c.eax) goto loc_0052E7E4;  // 0052E7D3 jnb 0x0052E7E4
    c.eax = c.edx + c.esi * 4;  // 0052E7D5 lea eax, [edx+esi*4]
    Push(c, c.edi);  // 0052E7D8 push edi
    Push(c, c.eax);  // 0052E7D9 push eax
    c.eax = c.esp + 0x14u;  // 0052E7DA lea eax, [esp+0x14]
    Push(c, c.eax);  // 0052E7DE push eax
    CallAt(c, 0x0052DDA0, 0x0052E7E4);  // 0052E7DF call 0x0052DDA0
loc_0052E7E4:
    c.edi = Pop(c);  // 0052E7E4 pop edi
    c.esi = Pop(c);  // 0052E7E5 pop esi
    return Ret(c, 0x8);  // 0052E7E6 ret 0x08
}

// WordVector_Resize_KASSPASS_52E7F0 (0052E7F0): (ecx vector {?, begin, end}, n, value; ret 8) resize: a size under n grown by n-size copies of value at the end (0x52E3D0); a size over n cut back to n (0x52DDA0) (the same code as WordVector_Resize_PROLOGUE, 0x0045F250, of PROLOGUE)
void WordVector_Resize_KASSPASS_52E7F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x4u);  // 0052E7F0 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0052E7F5 jnz 0x0052E7FB
        c.eax = 0u;  // 0052E7F7 xor eax, eax
        goto loc_0052E803;  // 0052E7F9 jmp 0x0052E803
    }
    c.eax = R32(c.ecx + 0x8u);  // 0052E7FB mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0052E7FE sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052E800 sar eax, 0x02
loc_0052E803:
    Push(c, c.esi);  // 0052E803 push esi
    c.esi = R32(c.esp + 0x8u);  // 0052E804 mov esi, [esp+0x08]
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 0052E80A push edi
    if (ua >= ub) goto loc_0052E833;  // 0052E80B jnb 0x0052E833
    if (c.edx == 0) {  // 0052E80F jnz 0x0052E815
        c.eax = 0u;  // 0052E811 xor eax, eax
        goto loc_0052E81D;  // 0052E813 jmp 0x0052E81D
    }
    c.eax = R32(c.ecx + 0x8u);  // 0052E815 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0052E818 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052E81A sar eax, 0x02
loc_0052E81D:
    c.edx = R32(c.ecx + 0x8u);  // 0052E81D mov edx, [ecx+0x08]
    c.edi = c.esp + 0x10u;  // 0052E820 lea edi, [esp+0x10]
    Push(c, c.edi);  // 0052E824 push edi
    c.esi = c.esi - c.eax;  // 0052E825 sub esi, eax
    Push(c, c.esi);  // 0052E827 push esi
    Push(c, c.edx);  // 0052E828 push edx
    CallAt(c, 0x0052E3D0, 0x0052E82E);  // 0052E829 call 0x0052E3D0
    c.edi = Pop(c);  // 0052E82E pop edi
    c.esi = Pop(c);  // 0052E82F pop esi
    return Ret(c, 0x8);  // 0052E830 ret 0x08
loc_0052E833:
    if (c.edx == 0) goto loc_0052E854;  // 0052E835 jz 0x0052E854
    c.edi = R32(c.ecx + 0x8u);  // 0052E837 mov edi, [ecx+0x08]
    c.eax = c.edi;  // 0052E83A mov eax, edi
    c.eax = c.eax - c.edx;  // 0052E83C sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0052E83E sar eax, 0x02
    if (c.esi >= c.eax) goto loc_0052E854;  // 0052E843 jnb 0x0052E854
    c.eax = c.edx + c.esi * 4;  // 0052E845 lea eax, [edx+esi*4]
    Push(c, c.edi);  // 0052E848 push edi
    Push(c, c.eax);  // 0052E849 push eax
    c.eax = c.esp + 0x14u;  // 0052E84A lea eax, [esp+0x14]
    Push(c, c.eax);  // 0052E84E push eax
    CallAt(c, 0x0052DDA0, 0x0052E854);  // 0052E84F call 0x0052DDA0
loc_0052E854:
    c.edi = Pop(c);  // 0052E854 pop edi
    c.esi = Pop(c);  // 0052E855 pop esi
    return Ret(c, 0x8);  // 0052E856 ret 0x08
}

// std_vector_ConstructN4_KASSPASS (0052E860): (ecx vector; n, value*; ret 8) storage for n words bought (0x52E710) and, when there is any, filled with *value (std_UninitializedFillN4_PROLOGUE), the end (+8) set past the last (an exception frame on ebp) (the same code as std_vector_ConstructN4_PROLOGUE, 0x0045F2C0, of PROLOGUE)
void std_vector_ConstructN4_KASSPASS(X86Context& c) {
    Push(c, c.ebp);  // 0052E860 push ebp
    c.ebp = c.esp;  // 0052E861 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0052E863 push 0xFFFFFFFF
    Push(c, 0x3492D0u);  // 0052E865 push 0x3492D0
    c.eax = R32(c.fs_base);  // 0052E86A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052E870 push eax
    W32(c.fs_base, c.esp);  // 0052E871 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0052E878 sub esp, 0x08
    Push(c, c.ebx);  // 0052E87B push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0052E87C mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0052E87F push esi
    Push(c, c.edi);  // 0052E880 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0052E881 mov [ebp-0x10], esp
    c.esi = c.ecx;  // 0052E884 mov esi, ecx
    Push(c, c.ebx);  // 0052E886 push ebx
    W32(c.ebp - 0x14u, c.esi);  // 0052E887 mov [ebp-0x14], esi
    CallAt(c, 0x0052E710, 0x0052E88F);  // 0052E88A call 0x0052E710
    if ((c.eax & 0xFF) != 0) {  // 0052E891 jz 0x0052E8B6
        c.eax = R32(c.ebp + 0x8u);  // 0052E893 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0052E896 mov ecx, [ebp+0x0C]
        c.edi = R32(c.esi + 0x4u);  // 0052E899 mov edi, [esi+0x04]
        Push(c, c.eax);  // 0052E89C push eax
        Push(c, c.esi);  // 0052E89D push esi
        Push(c, c.ecx);  // 0052E89E push ecx
        Push(c, c.ebx);  // 0052E89F push ebx
        Push(c, c.edi);  // 0052E8A0 push edi
        W32(c.ebp - 0x4u, 0x0u);  // 0052E8A1 mov dword ptr [ebp-0x04], 0x00
        CallAt(c, 0x0052D950, 0x0052E8AD);  // 0052E8A8 call 0x0052D950
        c.edx = c.edi + c.ebx * 4;  // 0052E8AD lea edx, [edi+ebx*4]
        c.esp = c.esp + 0x14u;  // 0052E8B0 add esp, 0x14
        W32(c.esi + 0x8u, c.edx);  // 0052E8B3 mov [esi+0x08], edx
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0052E8B6 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0052E8B9 pop edi
    c.esi = Pop(c);  // 0052E8BA pop esi
    W32(c.fs_base, c.ecx);  // 0052E8BB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052E8C2 pop ebx
    c.esp = c.ebp;  // 0052E8C3 mov esp, ebp
    c.ebp = Pop(c);  // 0052E8C5 pop ebp
    return Ret(c, 0x8);  // 0052E8C6 ret 0x08
}

// std_vector_ConstructN4_KASSPASS_52E8E0 (0052E8E0): (ecx vector; n, value*; ret 8) storage for n words bought (0x52E710) and, when there is any, filled with *value (std_UninitializedFillN4_PROLOGUE), the end (+8) set past the last (an exception frame on ebp) (the same code as std_vector_ConstructN4_PROLOGUE, 0x0045F2C0, of PROLOGUE)
void std_vector_ConstructN4_KASSPASS_52E8E0(X86Context& c) {
    Push(c, c.ebp);  // 0052E8E0 push ebp
    c.ebp = c.esp;  // 0052E8E1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0052E8E3 push 0xFFFFFFFF
    Push(c, 0x3492E0u);  // 0052E8E5 push 0x3492E0
    c.eax = R32(c.fs_base);  // 0052E8EA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052E8F0 push eax
    W32(c.fs_base, c.esp);  // 0052E8F1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0052E8F8 sub esp, 0x08
    Push(c, c.ebx);  // 0052E8FB push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0052E8FC mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0052E8FF push esi
    Push(c, c.edi);  // 0052E900 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0052E901 mov [ebp-0x10], esp
    c.esi = c.ecx;  // 0052E904 mov esi, ecx
    Push(c, c.ebx);  // 0052E906 push ebx
    W32(c.ebp - 0x14u, c.esi);  // 0052E907 mov [ebp-0x14], esi
    CallAt(c, 0x0052E710, 0x0052E90F);  // 0052E90A call 0x0052E710
    if ((c.eax & 0xFF) != 0) {  // 0052E911 jz 0x0052E936
        c.eax = R32(c.ebp + 0x8u);  // 0052E913 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0052E916 mov ecx, [ebp+0x0C]
        c.edi = R32(c.esi + 0x4u);  // 0052E919 mov edi, [esi+0x04]
        Push(c, c.eax);  // 0052E91C push eax
        Push(c, c.esi);  // 0052E91D push esi
        Push(c, c.ecx);  // 0052E91E push ecx
        Push(c, c.ebx);  // 0052E91F push ebx
        Push(c, c.edi);  // 0052E920 push edi
        W32(c.ebp - 0x4u, 0x0u);  // 0052E921 mov dword ptr [ebp-0x04], 0x00
        CallAt(c, 0x0052D950, 0x0052E92D);  // 0052E928 call 0x0052D950
        c.edx = c.edi + c.ebx * 4;  // 0052E92D lea edx, [edi+ebx*4]
        c.esp = c.esp + 0x14u;  // 0052E930 add esp, 0x14
        W32(c.esi + 0x8u, c.edx);  // 0052E933 mov [esi+0x08], edx
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0052E936 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0052E939 pop edi
    c.esi = Pop(c);  // 0052E93A pop esi
    W32(c.fs_base, c.ecx);  // 0052E93B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052E942 pop ebx
    c.esp = c.ebp;  // 0052E943 mov esp, ebp
    c.ebp = Pop(c);  // 0052E945 pop ebp
    return Ret(c, 0x8);  // 0052E946 ret 0x08
}

// HashMap_Dtor_KASSPASS_52EAC0 (0052EAC0): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x0045e540) and the list head freed (an SEH frame) (the same code as HashMap_Dtor_PROLOGUE, 0x0045EBE0, of PROLOGUE)
void HashMap_Dtor_KASSPASS_52EAC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0052EAC0 push 0xFFFFFFFF
    Push(c, 0x34934Bu);  // 0052EAC2 push 0x34934B
    c.eax = R32(c.fs_base);  // 0052EAC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052EACD push eax
    W32(c.fs_base, c.esp);  // 0052EACE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052EAD5 push ecx
    Push(c, c.esi);  // 0052EAD6 push esi
    c.esi = c.ecx;  // 0052EAD7 mov esi, ecx
    Push(c, c.edi);  // 0052EAD9 push edi
    W32(c.esp + 0x8u, c.esi);  // 0052EADA mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 0052EADE mov eax, [esi+0x14]
    c.edi = 0u;  // 0052EAE1 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 0052EAE5 mov [esp+0x14], edi
    if (ua != ub) {  // 0052EAE9 jz 0x0052EAF4
        Push(c, c.eax);  // 0052EAEB push eax
        CallAt(c, 0x002F5E10, 0x0052EAF1);  // 0052EAEC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0052EAF1 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 0052EAF4 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 0052EAF7 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 0052EAFA mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 0052EAFD add esi, 0x04
    c.ecx = c.esi;  // 0052EB00 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0052EB02 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0052DE80, 0x0052EB0F);  // 0052EB0A call 0x0052DE80
    c.eax = R32(c.esi + 0x4u);  // 0052EB0F mov eax, [esi+0x04]
    Push(c, c.eax);  // 0052EB12 push eax
    CallAt(c, 0x002F5E10, 0x0052EB18);  // 0052EB13 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 0052EB18 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0052EB1C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 0052EB1F mov [esi+0x04], edi
    c.edi = Pop(c);  // 0052EB22 pop edi
    c.esi = Pop(c);  // 0052EB23 pop esi
    W32(c.fs_base, c.ecx);  // 0052EB24 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052EB2B add esp, 0x10
    return Ret(c);  // 0052EB2E ret
}

// HashMap_Ctor_KASSPASS (0052EB30): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (0x52E860), +0x20 and +0x24 set to 1 (an SEH frame); returns the map (the same code as HashMap_Ctor_PROLOGUE, 0x0045F8B0, of PROLOGUE)
void HashMap_Ctor_KASSPASS(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052EB30 push 0xFFFFFFFF
    Push(c, 0x34931Bu);  // 0052EB32 push 0x34931B
    c.eax = R32(c.fs_base);  // 0052EB37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052EB3D push eax
    W32(c.fs_base, c.esp);  // 0052EB3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052EB45 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0052EB46 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0052EB4A push esi
    c.esi = c.ecx;  // 0052EB4B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0052EB4D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0052EB4F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0052EB50 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0052EB52 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0052EB55 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0052EB57 mov [esp+0x08], esi
    CallAt(c, 0x0052D780, 0x0052EB60);  // 0052EB5B call 0x0052D780
    W32(c.edi + 0x4u, c.eax);  // 0052EB60 mov [edi+0x04], eax
    c.eax = 0u;  // 0052EB63 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0052EB65 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0052EB68 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0052EB6B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0052EB6F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0052EB73 push eax
    Push(c, 0x9u);  // 0052EB74 push 0x09
    c.ecx = c.esi + 0x10u;  // 0052EB76 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0052EB79 mov [esp+0x24], edx
    CallAt(c, 0x0052E860, 0x0052EB82);  // 0052EB7D call 0x0052E860
    c.ecx = R32(c.esp + 0xCu);  // 0052EB82 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0052EB86 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0052EB8B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0052EB8E mov [esi+0x24], eax
    c.edi = Pop(c);  // 0052EB91 pop edi
    c.eax = c.esi;  // 0052EB92 mov eax, esi
    c.esi = Pop(c);  // 0052EB94 pop esi
    W32(c.fs_base, c.ecx);  // 0052EB95 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052EB9C add esp, 0x10
    return Ret(c, 0x8);  // 0052EB9F ret 0x08
}

// HashMap_Ctor_KASSPASS_52ECC0 (0052ECC0): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (0x52E860), +0x20 and +0x24 set to 1 (an SEH frame); returns the map (the same code as HashMap_Ctor_PROLOGUE, 0x0045F8B0, of PROLOGUE)
void HashMap_Ctor_KASSPASS_52ECC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052ECC0 push 0xFFFFFFFF
    Push(c, 0x34934Bu);  // 0052ECC2 push 0x34934B
    c.eax = R32(c.fs_base);  // 0052ECC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052ECCD push eax
    W32(c.fs_base, c.esp);  // 0052ECCE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052ECD5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0052ECD6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0052ECDA push esi
    c.esi = c.ecx;  // 0052ECDB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0052ECDD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0052ECDF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0052ECE0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0052ECE2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0052ECE5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0052ECE7 mov [esp+0x08], esi
    CallAt(c, 0x0052D7A0, 0x0052ECF0);  // 0052ECEB call 0x0052D7A0
    W32(c.edi + 0x4u, c.eax);  // 0052ECF0 mov [edi+0x04], eax
    c.eax = 0u;  // 0052ECF3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0052ECF5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0052ECF8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0052ECFB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0052ECFF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0052ED03 push eax
    Push(c, 0x9u);  // 0052ED04 push 0x09
    c.ecx = c.esi + 0x10u;  // 0052ED06 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0052ED09 mov [esp+0x24], edx
    CallAt(c, 0x0052E860, 0x0052ED12);  // 0052ED0D call 0x0052E860
    c.ecx = R32(c.esp + 0xCu);  // 0052ED12 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0052ED16 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0052ED1B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0052ED1E mov [esi+0x24], eax
    c.edi = Pop(c);  // 0052ED21 pop edi
    c.eax = c.esi;  // 0052ED22 mov eax, esi
    c.esi = Pop(c);  // 0052ED24 pop esi
    W32(c.fs_base, c.ecx);  // 0052ED25 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052ED2C add esp, 0x10
    return Ret(c, 0x8);  // 0052ED2F ret 0x08
}

// HashMap_Ctor_KASSPASS_52ED40 (0052ED40): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (0x52E8E0), +0x20 and +0x24 set to 1 (an SEH frame); returns the map (the same code as HashMap_Ctor_PROLOGUE, 0x0045F8B0, of PROLOGUE)
void HashMap_Ctor_KASSPASS_52ED40(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052ED40 push 0xFFFFFFFF
    Push(c, 0x34936Bu);  // 0052ED42 push 0x34936B
    c.eax = R32(c.fs_base);  // 0052ED47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052ED4D push eax
    W32(c.fs_base, c.esp);  // 0052ED4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052ED55 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0052ED56 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0052ED5A push esi
    c.esi = c.ecx;  // 0052ED5B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0052ED5D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0052ED5F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0052ED60 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0052ED62 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0052ED65 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0052ED67 mov [esp+0x08], esi
    CallAt(c, 0x0052D7A0, 0x0052ED70);  // 0052ED6B call 0x0052D7A0
    W32(c.edi + 0x4u, c.eax);  // 0052ED70 mov [edi+0x04], eax
    c.eax = 0u;  // 0052ED73 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0052ED75 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0052ED78 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0052ED7B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0052ED7F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0052ED83 push eax
    Push(c, 0x9u);  // 0052ED84 push 0x09
    c.ecx = c.esi + 0x10u;  // 0052ED86 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0052ED89 mov [esp+0x24], edx
    CallAt(c, 0x0052E8E0, 0x0052ED92);  // 0052ED8D call 0x0052E8E0
    c.ecx = R32(c.esp + 0xCu);  // 0052ED92 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0052ED96 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0052ED9B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0052ED9E mov [esi+0x24], eax
    c.edi = Pop(c);  // 0052EDA1 pop edi
    c.eax = c.esi;  // 0052EDA2 mov eax, esi
    c.esi = Pop(c);  // 0052EDA4 pop esi
    W32(c.fs_base, c.ecx);  // 0052EDA5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052EDAC add esp, 0x10
    return Ret(c, 0x8);  // 0052EDAF ret 0x08
}

// HashMap_CopyCtor_KASSPASS (0052EED0): (ecx map, src; ret 4) the traits byte copied from src, a node list head (NewListHead10), size and buckets zeroed, then HashMap_CopyFrom_PROLOGUE from src (an SEH frame); returns the map (the same code as HashMap_CopyCtor_PROLOGUE, 0x0045FF30, of PROLOGUE)
void HashMap_CopyCtor_KASSPASS(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052EED0 push 0xFFFFFFFF
    Push(c, 0x3493A6u);  // 0052EED2 push 0x3493A6
    c.eax = R32(c.fs_base);  // 0052EED7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052EEDD push eax
    W32(c.fs_base, c.esp);  // 0052EEDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052EEE5 push ecx
    Push(c, c.ebx);  // 0052EEE6 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0052EEE7 mov ebx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0052EEEB mov al, byte ptr [ebx]
    Push(c, c.esi);  // 0052EEED push esi
    c.esi = c.ecx;  // 0052EEEE mov esi, ecx
    Push(c, c.edi);  // 0052EEF0 push edi
    c.edi = c.esi + 0x4u;  // 0052EEF1 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0052EEF4 mov ecx, edi
    W32(c.esp + 0xCu, c.esi);  // 0052EEF6 mov [esp+0x0C], esi
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0052EEFA mov byte ptr [esi], al
    CallAt(c, 0x0052D780, 0x0052EF01);  // 0052EEFC call 0x0052D780
    W32(c.edi + 0x4u, c.eax);  // 0052EF01 mov [edi+0x04], eax
    c.eax = 0u;  // 0052EF04 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0052EF06 mov [edi+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 0052EF09 mov [esp+0x18], eax
    W32(c.esi + 0x14u, c.eax);  // 0052EF0D mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 0052EF10 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 0052EF13 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 0052EF16 push ebx
    c.ecx = c.esi;  // 0052EF17 mov ecx, esi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0052EF19 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0052EBB0, 0x0052EF23);  // 0052EF1E call 0x0052EBB0
    c.ecx = R32(c.esp + 0x10u);  // 0052EF23 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0052EF27 pop edi
    c.eax = c.esi;  // 0052EF28 mov eax, esi
    c.esi = Pop(c);  // 0052EF2A pop esi
    c.ebx = Pop(c);  // 0052EF2B pop ebx
    W32(c.fs_base, c.ecx);  // 0052EF2C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052EF33 add esp, 0x10
    return Ret(c, 0x4);  // 0052EF36 ret 0x04
}

// HashMap_CopyCtor_KASSPASS_52F630 (0052F630): (ecx map, src; ret 4) the traits byte copied from src, a node list head (NewListHead10), size and buckets zeroed, then HashMap_CopyFrom_PROLOGUE from src (an SEH frame); returns the map (the same code as HashMap_CopyCtor_PROLOGUE, 0x0045FF30, of PROLOGUE)
void HashMap_CopyCtor_KASSPASS_52F630(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052F630 push 0xFFFFFFFF
    Push(c, 0x3493C6u);  // 0052F632 push 0x3493C6
    c.eax = R32(c.fs_base);  // 0052F637 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052F63D push eax
    W32(c.fs_base, c.esp);  // 0052F63E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052F645 push ecx
    Push(c, c.ebx);  // 0052F646 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0052F647 mov ebx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0052F64B mov al, byte ptr [ebx]
    Push(c, c.esi);  // 0052F64D push esi
    c.esi = c.ecx;  // 0052F64E mov esi, ecx
    Push(c, c.edi);  // 0052F650 push edi
    c.edi = c.esi + 0x4u;  // 0052F651 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0052F654 mov ecx, edi
    W32(c.esp + 0xCu, c.esi);  // 0052F656 mov [esp+0x0C], esi
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0052F65A mov byte ptr [esi], al
    CallAt(c, 0x0052D7A0, 0x0052F661);  // 0052F65C call 0x0052D7A0
    W32(c.edi + 0x4u, c.eax);  // 0052F661 mov [edi+0x04], eax
    c.eax = 0u;  // 0052F664 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0052F666 mov [edi+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 0052F669 mov [esp+0x18], eax
    W32(c.esi + 0x14u, c.eax);  // 0052F66D mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 0052F670 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 0052F673 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 0052F676 push ebx
    c.ecx = c.esi;  // 0052F677 mov ecx, esi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0052F679 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0052EDC0, 0x0052F683);  // 0052F67E call 0x0052EDC0
    c.ecx = R32(c.esp + 0x10u);  // 0052F683 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0052F687 pop edi
    c.eax = c.esi;  // 0052F688 mov eax, esi
    c.esi = Pop(c);  // 0052F68A pop esi
    c.ebx = Pop(c);  // 0052F68B pop ebx
    W32(c.fs_base, c.ecx);  // 0052F68C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052F693 add esp, 0x10
    return Ret(c, 0x4);  // 0052F696 ret 0x04
}

// EntArrayMap_Index_KASSPASS (0052F760): (ecx map, key*; ret 4) operator[] of a key-to-entity-array map: the key looked up (0x52DB90); when the node found is the end (+8), a pair of the key and an empty array (copied with 0x45C270) inserted (0x52F190) and the temporaries' data freed (0x2F5E10); returns the address of the node's value (node+0xC) (the same code as EntArrayMap_Index_PROLOGUE, 0x004612F0, of PROLOGUE)
void EntArrayMap_Index_KASSPASS(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0052F760 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0052F766 push 0xFFFFFFFF
    Push(c, 0x349400u);  // 0052F768 push 0x349400
    Push(c, c.eax);  // 0052F76D push eax
    W32(c.fs_base, c.esp);  // 0052F76E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0052F775 sub esp, 0x24
    Push(c, c.esi);  // 0052F778 push esi
    Push(c, c.edi);  // 0052F779 push edi
    c.edi = R32(c.esp + 0x3Cu);  // 0052F77A mov edi, [esp+0x3C]
    Push(c, c.edi);  // 0052F77E push edi
    c.eax = c.esp + 0x40u;  // 0052F77F lea eax, [esp+0x40]
    Push(c, c.eax);  // 0052F783 push eax
    c.esi = c.ecx;  // 0052F784 mov esi, ecx
    CallAt(c, 0x0052DB90, 0x0052F78B);  // 0052F786 call 0x0052DB90
    c.eax = R32(c.esi + 0x8u);  // 0052F78B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x3Cu);  // 0052F78E mov ecx, [esp+0x3C]
    if (c.ecx == c.eax) {  // 0052F794 jnz 0x0052F80D
        Push(c, c.ebx);  // 0052F796 push ebx
        c.ebx = 0u;  // 0052F797 xor ebx, ebx
        W32(c.esp + 0x14u, c.ebx);  // 0052F799 mov [esp+0x14], ebx
        W32(c.esp + 0x18u, c.ebx);  // 0052F79D mov [esp+0x18], ebx
        W32(c.esp + 0x1Cu, c.ebx);  // 0052F7A1 mov [esp+0x1C], ebx
        c.ecx = R32(c.edi);  // 0052F7A5 mov ecx, [edi]
        c.edx = c.esp + 0x14u;  // 0052F7A7 lea edx, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 0052F7AB mov [esp+0x20], ecx
        Push(c, c.edx);  // 0052F7AF push edx
        c.ecx = c.esp + 0x28u;  // 0052F7B0 lea ecx, [esp+0x28]
        W32(c.esp + 0x3Cu, c.ebx);  // 0052F7B4 mov [esp+0x3C], ebx
        W32(c.esp + 0x28u, c.ebx);  // 0052F7B8 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.ebx);  // 0052F7BC mov [esp+0x2C], ebx
        W32(c.esp + 0x30u, c.ebx);  // 0052F7C0 mov [esp+0x30], ebx
        CallAt(c, 0x0045C270, 0x0052F7C9);  // 0052F7C4 call 0x0045C270
        c.eax = c.esp + 0x20u;  // 0052F7C9 lea eax, [esp+0x20]
        Push(c, c.eax);  // 0052F7CD push eax
        c.ecx = c.esp + 0x10u;  // 0052F7CE lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0052F7D2 push ecx
        c.ecx = c.esi;  // 0052F7D3 mov ecx, esi
        W8(c.esp + 0x40u, uint8_t(0x1u));  // 0052F7D5 mov byte ptr [esp+0x40], 0x01
        CallAt(c, 0x0052F190, 0x0052F7DF);  // 0052F7DA call 0x0052F190
        c.esi = R32(c.eax);  // 0052F7DF mov esi, [eax]
        c.eax = R32(c.esp + 0x24u);  // 0052F7E1 mov eax, [esp+0x24]
        W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0052F7E5 mov byte ptr [esp+0x38], bl
        ua = c.eax; ub = c.ebx;
        c.ebx = Pop(c);  // 0052F7EB pop ebx
        if (ua != ub) {  // 0052F7EC jz 0x0052F7F7
            Push(c, c.eax);  // 0052F7EE push eax
            CallAt(c, 0x002F5E10, 0x0052F7F4);  // 0052F7EF call 0x002F5E10
            c.esp = c.esp + 0x4u;  // 0052F7F4 add esp, 0x04
        }
        c.edi = Pop(c);  // 0052F7F7 pop edi
        c.eax = c.esi + 0xCu;  // 0052F7F8 lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 0052F7FB pop esi
        c.ecx = R32(c.esp + 0x24u);  // 0052F7FC mov ecx, [esp+0x24]
        W32(c.fs_base, c.ecx);  // 0052F800 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x30u;  // 0052F807 add esp, 0x30
        return Ret(c, 0x4);  // 0052F80A ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 0052F80D lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x2Cu);  // 0052F810 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 0052F814 pop edi
    c.esi = Pop(c);  // 0052F815 pop esi
    W32(c.fs_base, c.ecx);  // 0052F816 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x30u;  // 0052F81D add esp, 0x30
    return Ret(c, 0x4);  // 0052F820 ret 0x04
}

// EntArrayMap_Index_KASSPASS_52F830 (0052F830): (ecx map, key*; ret 4) operator[] of a key-to-entity-array map: the key looked up (0x52DB90); when the node found is the end (+8), a pair of the key and an empty array (copied with 0x52D600) inserted (0x52F3E0) and the temporaries' data freed (0x2F5E10); returns the address of the node's value (node+0xC) (the same code as EntArrayMap_Index_PROLOGUE, 0x004612F0, of PROLOGUE)
void EntArrayMap_Index_KASSPASS_52F830(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0052F830 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0052F836 push 0xFFFFFFFF
    Push(c, 0x349420u);  // 0052F838 push 0x349420
    Push(c, c.eax);  // 0052F83D push eax
    W32(c.fs_base, c.esp);  // 0052F83E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0052F845 sub esp, 0x24
    Push(c, c.esi);  // 0052F848 push esi
    Push(c, c.edi);  // 0052F849 push edi
    c.edi = R32(c.esp + 0x3Cu);  // 0052F84A mov edi, [esp+0x3C]
    Push(c, c.edi);  // 0052F84E push edi
    c.eax = c.esp + 0x40u;  // 0052F84F lea eax, [esp+0x40]
    Push(c, c.eax);  // 0052F853 push eax
    c.esi = c.ecx;  // 0052F854 mov esi, ecx
    CallAt(c, 0x0052DB90, 0x0052F85B);  // 0052F856 call 0x0052DB90
    c.eax = R32(c.esi + 0x8u);  // 0052F85B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x3Cu);  // 0052F85E mov ecx, [esp+0x3C]
    if (c.ecx == c.eax) {  // 0052F864 jnz 0x0052F8DD
        Push(c, c.ebx);  // 0052F866 push ebx
        c.ebx = 0u;  // 0052F867 xor ebx, ebx
        W32(c.esp + 0x14u, c.ebx);  // 0052F869 mov [esp+0x14], ebx
        W32(c.esp + 0x18u, c.ebx);  // 0052F86D mov [esp+0x18], ebx
        W32(c.esp + 0x1Cu, c.ebx);  // 0052F871 mov [esp+0x1C], ebx
        c.ecx = R32(c.edi);  // 0052F875 mov ecx, [edi]
        c.edx = c.esp + 0x14u;  // 0052F877 lea edx, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 0052F87B mov [esp+0x20], ecx
        Push(c, c.edx);  // 0052F87F push edx
        c.ecx = c.esp + 0x28u;  // 0052F880 lea ecx, [esp+0x28]
        W32(c.esp + 0x3Cu, c.ebx);  // 0052F884 mov [esp+0x3C], ebx
        W32(c.esp + 0x28u, c.ebx);  // 0052F888 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.ebx);  // 0052F88C mov [esp+0x2C], ebx
        W32(c.esp + 0x30u, c.ebx);  // 0052F890 mov [esp+0x30], ebx
        CallAt(c, 0x0052D600, 0x0052F899);  // 0052F894 call 0x0052D600
        c.eax = c.esp + 0x20u;  // 0052F899 lea eax, [esp+0x20]
        Push(c, c.eax);  // 0052F89D push eax
        c.ecx = c.esp + 0x10u;  // 0052F89E lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0052F8A2 push ecx
        c.ecx = c.esi;  // 0052F8A3 mov ecx, esi
        W8(c.esp + 0x40u, uint8_t(0x1u));  // 0052F8A5 mov byte ptr [esp+0x40], 0x01
        CallAt(c, 0x0052F3E0, 0x0052F8AF);  // 0052F8AA call 0x0052F3E0
        c.esi = R32(c.eax);  // 0052F8AF mov esi, [eax]
        c.eax = R32(c.esp + 0x24u);  // 0052F8B1 mov eax, [esp+0x24]
        W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0052F8B5 mov byte ptr [esp+0x38], bl
        ua = c.eax; ub = c.ebx;
        c.ebx = Pop(c);  // 0052F8BB pop ebx
        if (ua != ub) {  // 0052F8BC jz 0x0052F8C7
            Push(c, c.eax);  // 0052F8BE push eax
            CallAt(c, 0x002F5E10, 0x0052F8C4);  // 0052F8BF call 0x002F5E10
            c.esp = c.esp + 0x4u;  // 0052F8C4 add esp, 0x04
        }
        c.edi = Pop(c);  // 0052F8C7 pop edi
        c.eax = c.esi + 0xCu;  // 0052F8C8 lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 0052F8CB pop esi
        c.ecx = R32(c.esp + 0x24u);  // 0052F8CC mov ecx, [esp+0x24]
        W32(c.fs_base, c.ecx);  // 0052F8D0 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x30u;  // 0052F8D7 add esp, 0x30
        return Ret(c, 0x4);  // 0052F8DA ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 0052F8DD lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x2Cu);  // 0052F8E0 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 0052F8E4 pop edi
    c.esi = Pop(c);  // 0052F8E5 pop esi
    W32(c.fs_base, c.ecx);  // 0052F8E6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x30u;  // 0052F8ED add esp, 0x30
    return Ret(c, 0x4);  // 0052F8F0 ret 0x04
}

// AeThreadFunctor_KASSPASS_DeletingDtor_52FBC0 (0052FBC0): (ecx functor, flags; ret 4) its destructor (0x52F9F0) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_KASSPASS_DeletingDtor_52FBC0(X86Context& c) {
    Push(c, c.esi);  // 0052FBC0 push esi
    c.esi = c.ecx;  // 0052FBC1 mov esi, ecx
    CallAt(c, 0x0052F9F0, 0x0052FBC8);  // 0052FBC3 call 0x0052F9F0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0052FBCD jz 0x0052FBD9
        Push(c, c.esi);  // 0052FBCF push esi
        CallAt(c, R32(0x92292Cu), 0x0052FBD6);  // 0052FBD0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0052FBD6 add esp, 0x04
    }
    c.eax = c.esi;  // 0052FBD9 mov eax, esi
    c.esi = Pop(c);  // 0052FBDB pop esi
    return Ret(c, 0x4);  // 0052FBDC ret 0x04
}

// std_list_BuyNodeHashMap_KASSPASS_52FDB0 (0052FDB0): (next, prev, pair*; ret 0xC) a 0x34-byte list node allocated (0x2FB3D0, in an SEH frame); when it is not null: next and prev stored, the key word copied to +8 and the hash map value copy-built at +0xC from pair+4 (0x52F630); returns the node (the same code as std_list_BuyNodeHashMap_PROLOGUE_461510, 0x00461510, of PROLOGUE)
void std_list_BuyNodeHashMap_KASSPASS_52FDB0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0052FDB0 push ebp
    c.ebp = c.esp;  // 0052FDB1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0052FDB3 push 0xFFFFFFFF
    Push(c, 0x3494B1u);  // 0052FDB5 push 0x3494B1
    c.eax = R32(c.fs_base);  // 0052FDBA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052FDC0 push eax
    W32(c.fs_base, c.esp);  // 0052FDC1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0052FDC8 sub esp, 0x0C
    Push(c, c.ebx);  // 0052FDCB push ebx
    Push(c, c.esi);  // 0052FDCC push esi
    Push(c, c.edi);  // 0052FDCD push edi
    W32(c.ebp - 0x10u, c.esp);  // 0052FDCE mov [ebp-0x10], esp
    Push(c, 0x4u);  // 0052FDD1 push 0x04
    Push(c, 0x34u);  // 0052FDD3 push 0x34
    CallAt(c, 0x002FB3D0, 0x0052FDDA);  // 0052FDD5 call 0x002FB3D0
    c.esi = c.eax;  // 0052FDDA mov esi, eax
    c.esp = c.esp + 0x8u;  // 0052FDDC add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0052FDDF mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0052FDE2 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 0052FDE9 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0052FDEE mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 0052FDF2 jz 0x0052FE13
        c.eax = R32(c.ebp + 0x8u);  // 0052FDF4 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0052FDF7 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0052FDFA mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0052FDFC mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0052FDFF mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 0052FE02 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 0052FE04 add eax, 0x04
        c.ecx = c.esi + 0xCu;  // 0052FE07 lea ecx, [esi+0x0C]
        Push(c, c.eax);  // 0052FE0A push eax
        W32(c.esi + 0x8u, c.edx);  // 0052FE0B mov [esi+0x08], edx
        CallAt(c, 0x0052F630, 0x0052FE13);  // 0052FE0E call 0x0052F630
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0052FE13 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0052FE16 pop edi
    c.eax = c.esi;  // 0052FE17 mov eax, esi
    c.esi = Pop(c);  // 0052FE19 pop esi
    W32(c.fs_base, c.ecx);  // 0052FE1A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052FE21 pop ebx
    c.esp = c.ebp;  // 0052FE22 mov esp, ebp
    c.ebp = Pop(c);  // 0052FE24 pop ebp
    return Ret(c, 0xC);  // 0052FE25 ret 0x0C
}

// HashMap_Index_KASSPASS_530090 (00530090): (ecx map, key*; ret 4) operator[]: the key looked up (0x52DB90); when the found node is the end (+8), a pair of the key and an empty map (0x52ED40, copied with 0x52F630) inserted (0x52FE40) and both temporaries destroyed (0x460F10); returns the address of the node's value (node+0xC) (the same code as HashMap_Index_PROLOGUE_463D00, 0x00463D00, of PROLOGUE)
void HashMap_Index_KASSPASS_530090(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00530090 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00530096 push 0xFFFFFFFF
    Push(c, 0x3494D0u);  // 00530098 push 0x3494D0
    Push(c, c.eax);  // 0053009D push eax
    W32(c.fs_base, c.esp);  // 0053009E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 005300A5 sub esp, 0x5C
    Push(c, c.esi);  // 005300A8 push esi
    Push(c, c.edi);  // 005300A9 push edi
    c.edi = R32(c.esp + 0x74u);  // 005300AA mov edi, [esp+0x74]
    Push(c, c.edi);  // 005300AE push edi
    c.eax = c.esp + 0x78u;  // 005300AF lea eax, [esp+0x78]
    Push(c, c.eax);  // 005300B3 push eax
    c.esi = c.ecx;  // 005300B4 mov esi, ecx
    CallAt(c, 0x0052DB90, 0x005300BB);  // 005300B6 call 0x0052DB90
    c.eax = R32(c.esi + 0x8u);  // 005300BB mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x74u);  // 005300BE mov ecx, [esp+0x74]
    if (c.ecx == c.eax) {  // 005300C4 jnz 0x00530142
        c.ecx = c.esp + 0x74u;  // 005300C6 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 005300CA push ecx
        c.edx = c.esp + 0x78u;  // 005300CB lea edx, [esp+0x78]
        Push(c, c.edx);  // 005300CF push edx
        c.ecx = c.esp + 0x18u;  // 005300D0 lea ecx, [esp+0x18]
        CallAt(c, 0x0052ED40, 0x005300D9);  // 005300D4 call 0x0052ED40
        c.eax = R32(c.edi);  // 005300D9 mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 005300DB lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 005300DF push ecx
        c.ecx = c.esp + 0x40u;  // 005300E0 lea ecx, [esp+0x40]
        W32(c.esp + 0x70u, 0x0u);  // 005300E4 mov dword ptr [esp+0x70], 0x00
        W32(c.esp + 0x3Cu, c.eax);  // 005300EC mov [esp+0x3C], eax
        CallAt(c, 0x0052F630, 0x005300F5);  // 005300F0 call 0x0052F630
        c.edx = c.esp + 0x38u;  // 005300F5 lea edx, [esp+0x38]
        Push(c, c.edx);  // 005300F9 push edx
        c.eax = c.esp + 0xCu;  // 005300FA lea eax, [esp+0x0C]
        Push(c, c.eax);  // 005300FE push eax
        c.ecx = c.esi;  // 005300FF mov ecx, esi
        W8(c.esp + 0x74u, uint8_t(0x1u));  // 00530101 mov byte ptr [esp+0x74], 0x01
        CallAt(c, 0x0052FE40, 0x0053010B);  // 00530106 call 0x0052FE40
        c.esi = R32(c.eax);  // 0053010B mov esi, [eax]
        c.ecx = c.esp + 0x3Cu;  // 0053010D lea ecx, [esp+0x3C]
        W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 00530111 mov byte ptr [esp+0x6C], 0x00
        CallAt(c, 0x00460F10, 0x0053011B);  // 00530116 call 0x00460F10
        c.ecx = c.esp + 0x10u;  // 0053011B lea ecx, [esp+0x10]
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0053011F mov dword ptr [esp+0x6C], 0xFFFFFFFF
        CallAt(c, 0x00460F10, 0x0053012C);  // 00530127 call 0x00460F10
        c.edi = Pop(c);  // 0053012C pop edi
        c.eax = c.esi + 0xCu;  // 0053012D lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 00530130 pop esi
        c.ecx = R32(c.esp + 0x5Cu);  // 00530131 mov ecx, [esp+0x5C]
        W32(c.fs_base, c.ecx);  // 00530135 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x68u;  // 0053013C add esp, 0x68
        return Ret(c, 0x4);  // 0053013F ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 00530142 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x64u);  // 00530145 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 00530149 pop edi
    c.esi = Pop(c);  // 0053014A pop esi
    W32(c.fs_base, c.ecx);  // 0053014B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x68u;  // 00530152 add esp, 0x68
    return Ret(c, 0x4);  // 00530155 ret 0x04
}

// StaticHashMap_921DD4_CreateOrDestroy_KASSPASS (00530160): (byte destroy) with destroy 0 and no map at [0x00921DD4] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921DCC] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921DD4] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921DD4_CreateOrDestroy_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00530160 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00530166 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0053016A push 0xFFFFFFFF
    Push(c, 0x34952Bu);  // 0053016C push 0x34952B
    Push(c, c.eax);  // 00530171 push eax
    c.eax = R32(0x921DD4u);  // 00530172 mov eax, [0x00921DD4]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00530179 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00530180 push esi
    if (ua == 0) {  // 00530181 jnz 0x005301CE
        if ((c.ecx & 0xFF) != 0) goto loc_005301F8;  // 00530185 jnz 0x005301F8
        Push(c, 0x4u);  // 00530187 push 0x04
        Push(c, 0x28u);  // 00530189 push 0x28
        CallAt(c, 0x002FB3D0, 0x00530190);  // 0053018B call 0x002FB3D0
        c.esi = c.eax;  // 00530190 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00530192 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00530195 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0053019B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 005301A3 jz 0x005301C1
            c.eax = c.esp + 0x14u;  // 005301A5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 005301A9 push eax
            c.ecx = c.esp + 0x18u;  // 005301AA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 005301AE push ecx
            c.ecx = c.esi;  // 005301AF mov ecx, esi
            CallAt(c, 0x00461FE0, 0x005301B6);  // 005301B1 call 0x00461FE0
            c.ecx = R32(0x921DCCu);  // 005301B6 mov ecx, [0x00921DCC]
            c.eax = c.esi;  // 005301BC mov eax, esi
            c.ecx = c.ecx + 1u;  // 005301BE inc ecx
            goto loc_005301ED;  // 005301BF jmp 0x005301ED
        }
        c.ecx = R32(0x921DCCu);  // 005301C1 mov ecx, [0x00921DCC]
        c.esi = 0u;  // 005301C7 xor esi, esi
        c.eax = c.esi;  // 005301C9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 005301CB inc ecx
        goto loc_005301ED;  // 005301CC jmp 0x005301ED
    }
    if ((c.ecx & 0xFF) == 0) goto loc_005301F8;  // 005301D0 jz 0x005301F8
    c.ecx = c.eax;  // 005301D2 mov ecx, eax
    c.esi = c.eax;  // 005301D4 mov esi, eax
    CallAt(c, 0x00461DB0, 0x005301DB);  // 005301D6 call 0x00461DB0
    Push(c, c.esi);  // 005301DB push esi
    CallAt(c, 0x002F5E10, 0x005301E1);  // 005301DC call 0x002F5E10
    c.ecx = R32(0x921DCCu);  // 005301E1 mov ecx, [0x00921DCC]
    c.esp = c.esp + 0x4u;  // 005301E7 add esp, 0x04
    c.eax = 0u;  // 005301EA xor eax, eax
    c.ecx = c.ecx - 1u;  // 005301EC dec ecx
loc_005301ED:
    W32(0x921DD4u, c.eax);  // 005301ED mov [0x00921DD4], eax
    W32(0x921DCCu, c.ecx);  // 005301F2 mov [0x00921DCC], ecx
loc_005301F8:
    c.ecx = R32(c.esp + 0x4u);  // 005301F8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005301FC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00530203 pop esi
    c.esp = c.esp + 0xCu;  // 00530204 add esp, 0x0C
    return Ret(c);  // 00530207 ret
}

// StaticHashMap_921DD8_CreateOrDestroy_KASSPASS (00530210): (byte destroy) with destroy 0 and no map at [0x00921DD8] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921DCC] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00921DD8] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921DD8_CreateOrDestroy_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00530210 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00530216 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0053021A push 0xFFFFFFFF
    Push(c, 0x34952Bu);  // 0053021C push 0x34952B
    Push(c, c.eax);  // 00530221 push eax
    c.eax = R32(0x921DD8u);  // 00530222 mov eax, [0x00921DD8]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00530229 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00530230 push esi
    if (ua == 0) {  // 00530231 jnz 0x0053027E
        if ((c.ecx & 0xFF) != 0) goto loc_005302A8;  // 00530235 jnz 0x005302A8
        Push(c, 0x4u);  // 00530237 push 0x04
        Push(c, 0x28u);  // 00530239 push 0x28
        CallAt(c, 0x002FB3D0, 0x00530240);  // 0053023B call 0x002FB3D0
        c.esi = c.eax;  // 00530240 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00530242 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00530245 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0053024B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00530253 jz 0x00530271
            c.eax = c.esp + 0x14u;  // 00530255 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00530259 push eax
            c.ecx = c.esp + 0x18u;  // 0053025A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0053025E push ecx
            c.ecx = c.esi;  // 0053025F mov ecx, esi
            CallAt(c, 0x00462060, 0x00530266);  // 00530261 call 0x00462060
            c.ecx = R32(0x921DCCu);  // 00530266 mov ecx, [0x00921DCC]
            c.eax = c.esi;  // 0053026C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0053026E inc ecx
            goto loc_0053029D;  // 0053026F jmp 0x0053029D
        }
        c.ecx = R32(0x921DCCu);  // 00530271 mov ecx, [0x00921DCC]
        c.esi = 0u;  // 00530277 xor esi, esi
        c.eax = c.esi;  // 00530279 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0053027B inc ecx
        goto loc_0053029D;  // 0053027C jmp 0x0053029D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_005302A8;  // 00530280 jz 0x005302A8
    c.ecx = c.eax;  // 00530282 mov ecx, eax
    c.esi = c.eax;  // 00530284 mov esi, eax
    CallAt(c, 0x00461E20, 0x0053028B);  // 00530286 call 0x00461E20
    Push(c, c.esi);  // 0053028B push esi
    CallAt(c, 0x002F5E10, 0x00530291);  // 0053028C call 0x002F5E10
    c.ecx = R32(0x921DCCu);  // 00530291 mov ecx, [0x00921DCC]
    c.esp = c.esp + 0x4u;  // 00530297 add esp, 0x04
    c.eax = 0u;  // 0053029A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0053029C dec ecx
loc_0053029D:
    W32(0x921DD8u, c.eax);  // 0053029D mov [0x00921DD8], eax
    W32(0x921DCCu, c.ecx);  // 005302A2 mov [0x00921DCC], ecx
loc_005302A8:
    c.ecx = R32(c.esp + 0x4u);  // 005302A8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005302AC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005302B3 pop esi
    c.esp = c.esp + 0xCu;  // 005302B4 add esp, 0x0C
    return Ret(c);  // 005302B7 ret
}

// StaticHashMap_921DDC_CreateOrDestroy_KASSPASS (005302C0): (byte destroy) with destroy 0 and no map at [0x00921DDC] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921DCC] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00921DDC] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921DDC_CreateOrDestroy_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005302C0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 005302C6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 005302CA push 0xFFFFFFFF
    Push(c, 0x34952Bu);  // 005302CC push 0x34952B
    Push(c, c.eax);  // 005302D1 push eax
    c.eax = R32(0x921DDCu);  // 005302D2 mov eax, [0x00921DDC]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 005302D9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005302E0 push esi
    if (ua == 0) {  // 005302E1 jnz 0x0053032E
        if ((c.ecx & 0xFF) != 0) goto loc_00530358;  // 005302E5 jnz 0x00530358
        Push(c, 0x4u);  // 005302E7 push 0x04
        Push(c, 0x28u);  // 005302E9 push 0x28
        CallAt(c, 0x002FB3D0, 0x005302F0);  // 005302EB call 0x002FB3D0
        c.esi = c.eax;  // 005302F0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005302F2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 005302F5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 005302FB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00530303 jz 0x00530321
            c.eax = c.esp + 0x14u;  // 00530305 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00530309 push eax
            c.ecx = c.esp + 0x18u;  // 0053030A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0053030E push ecx
            c.ecx = c.esi;  // 0053030F mov ecx, esi
            CallAt(c, 0x004620E0, 0x00530316);  // 00530311 call 0x004620E0
            c.ecx = R32(0x921DCCu);  // 00530316 mov ecx, [0x00921DCC]
            c.eax = c.esi;  // 0053031C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0053031E inc ecx
            goto loc_0053034D;  // 0053031F jmp 0x0053034D
        }
        c.ecx = R32(0x921DCCu);  // 00530321 mov ecx, [0x00921DCC]
        c.esi = 0u;  // 00530327 xor esi, esi
        c.eax = c.esi;  // 00530329 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0053032B inc ecx
        goto loc_0053034D;  // 0053032C jmp 0x0053034D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00530358;  // 00530330 jz 0x00530358
    c.ecx = c.eax;  // 00530332 mov ecx, eax
    c.esi = c.eax;  // 00530334 mov esi, eax
    CallAt(c, 0x00461E90, 0x0053033B);  // 00530336 call 0x00461E90
    Push(c, c.esi);  // 0053033B push esi
    CallAt(c, 0x002F5E10, 0x00530341);  // 0053033C call 0x002F5E10
    c.ecx = R32(0x921DCCu);  // 00530341 mov ecx, [0x00921DCC]
    c.esp = c.esp + 0x4u;  // 00530347 add esp, 0x04
    c.eax = 0u;  // 0053034A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0053034C dec ecx
loc_0053034D:
    W32(0x921DDCu, c.eax);  // 0053034D mov [0x00921DDC], eax
    W32(0x921DCCu, c.ecx);  // 00530352 mov [0x00921DCC], ecx
loc_00530358:
    c.ecx = R32(c.esp + 0x4u);  // 00530358 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0053035C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00530363 pop esi
    c.esp = c.esp + 0xCu;  // 00530364 add esp, 0x0C
    return Ret(c);  // 00530367 ret
}

// StaticHashMap_921DE0_CreateOrDestroy_KASSPASS (00530370): (byte destroy) with destroy 0 and no map at [0x00921DE0] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462160) and stored there, the live count [0x921DCC] raised; with destroy set and a map there: it is destroyed (0x461F00), freed (0x2F5E10), [0x00921DE0] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921DE0_CreateOrDestroy_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00530370 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00530376 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0053037A push 0xFFFFFFFF
    Push(c, 0x34952Bu);  // 0053037C push 0x34952B
    Push(c, c.eax);  // 00530381 push eax
    c.eax = R32(0x921DE0u);  // 00530382 mov eax, [0x00921DE0]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00530389 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00530390 push esi
    if (ua == 0) {  // 00530391 jnz 0x005303DE
        if ((c.ecx & 0xFF) != 0) goto loc_00530408;  // 00530395 jnz 0x00530408
        Push(c, 0x4u);  // 00530397 push 0x04
        Push(c, 0x28u);  // 00530399 push 0x28
        CallAt(c, 0x002FB3D0, 0x005303A0);  // 0053039B call 0x002FB3D0
        c.esi = c.eax;  // 005303A0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005303A2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 005303A5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 005303AB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 005303B3 jz 0x005303D1
            c.eax = c.esp + 0x14u;  // 005303B5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 005303B9 push eax
            c.ecx = c.esp + 0x18u;  // 005303BA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 005303BE push ecx
            c.ecx = c.esi;  // 005303BF mov ecx, esi
            CallAt(c, 0x00462160, 0x005303C6);  // 005303C1 call 0x00462160
            c.ecx = R32(0x921DCCu);  // 005303C6 mov ecx, [0x00921DCC]
            c.eax = c.esi;  // 005303CC mov eax, esi
            c.ecx = c.ecx + 1u;  // 005303CE inc ecx
            goto loc_005303FD;  // 005303CF jmp 0x005303FD
        }
        c.ecx = R32(0x921DCCu);  // 005303D1 mov ecx, [0x00921DCC]
        c.esi = 0u;  // 005303D7 xor esi, esi
        c.eax = c.esi;  // 005303D9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 005303DB inc ecx
        goto loc_005303FD;  // 005303DC jmp 0x005303FD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00530408;  // 005303E0 jz 0x00530408
    c.ecx = c.eax;  // 005303E2 mov ecx, eax
    c.esi = c.eax;  // 005303E4 mov esi, eax
    CallAt(c, 0x00461F00, 0x005303EB);  // 005303E6 call 0x00461F00
    Push(c, c.esi);  // 005303EB push esi
    CallAt(c, 0x002F5E10, 0x005303F1);  // 005303EC call 0x002F5E10
    c.ecx = R32(0x921DCCu);  // 005303F1 mov ecx, [0x00921DCC]
    c.esp = c.esp + 0x4u;  // 005303F7 add esp, 0x04
    c.eax = 0u;  // 005303FA xor eax, eax
    c.ecx = c.ecx - 1u;  // 005303FC dec ecx
loc_005303FD:
    W32(0x921DE0u, c.eax);  // 005303FD mov [0x00921DE0], eax
    W32(0x921DCCu, c.ecx);  // 00530402 mov [0x00921DCC], ecx
loc_00530408:
    c.ecx = R32(c.esp + 0x4u);  // 00530408 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0053040C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00530413 pop esi
    c.esp = c.esp + 0xCu;  // 00530414 add esp, 0x0C
    return Ret(c);  // 00530417 ret
}

// StaticHashMap_921DE4_CreateOrDestroy_KASSPASS (00530420): (byte destroy) with destroy 0 and no map at [0x00921DE4] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921DCC] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921DE4] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921DE4_CreateOrDestroy_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00530420 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00530426 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0053042A push 0xFFFFFFFF
    Push(c, 0x34952Bu);  // 0053042C push 0x34952B
    Push(c, c.eax);  // 00530431 push eax
    c.eax = R32(0x921DE4u);  // 00530432 mov eax, [0x00921DE4]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00530439 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00530440 push esi
    if (ua == 0) {  // 00530441 jnz 0x0053048E
        if ((c.ecx & 0xFF) != 0) goto loc_005304B8;  // 00530445 jnz 0x005304B8
        Push(c, 0x4u);  // 00530447 push 0x04
        Push(c, 0x28u);  // 00530449 push 0x28
        CallAt(c, 0x002FB3D0, 0x00530450);  // 0053044B call 0x002FB3D0
        c.esi = c.eax;  // 00530450 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00530452 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00530455 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0053045B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00530463 jz 0x00530481
            c.eax = c.esp + 0x14u;  // 00530465 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00530469 push eax
            c.ecx = c.esp + 0x18u;  // 0053046A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0053046E push ecx
            c.ecx = c.esi;  // 0053046F mov ecx, esi
            CallAt(c, 0x00461FE0, 0x00530476);  // 00530471 call 0x00461FE0
            c.ecx = R32(0x921DCCu);  // 00530476 mov ecx, [0x00921DCC]
            c.eax = c.esi;  // 0053047C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0053047E inc ecx
            goto loc_005304AD;  // 0053047F jmp 0x005304AD
        }
        c.ecx = R32(0x921DCCu);  // 00530481 mov ecx, [0x00921DCC]
        c.esi = 0u;  // 00530487 xor esi, esi
        c.eax = c.esi;  // 00530489 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0053048B inc ecx
        goto loc_005304AD;  // 0053048C jmp 0x005304AD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_005304B8;  // 00530490 jz 0x005304B8
    c.ecx = c.eax;  // 00530492 mov ecx, eax
    c.esi = c.eax;  // 00530494 mov esi, eax
    CallAt(c, 0x00461DB0, 0x0053049B);  // 00530496 call 0x00461DB0
    Push(c, c.esi);  // 0053049B push esi
    CallAt(c, 0x002F5E10, 0x005304A1);  // 0053049C call 0x002F5E10
    c.ecx = R32(0x921DCCu);  // 005304A1 mov ecx, [0x00921DCC]
    c.esp = c.esp + 0x4u;  // 005304A7 add esp, 0x04
    c.eax = 0u;  // 005304AA xor eax, eax
    c.ecx = c.ecx - 1u;  // 005304AC dec ecx
loc_005304AD:
    W32(0x921DE4u, c.eax);  // 005304AD mov [0x00921DE4], eax
    W32(0x921DCCu, c.ecx);  // 005304B2 mov [0x00921DCC], ecx
loc_005304B8:
    c.ecx = R32(c.esp + 0x4u);  // 005304B8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005304BC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005304C3 pop esi
    c.esp = c.esp + 0xCu;  // 005304C4 add esp, 0x0C
    return Ret(c);  // 005304C7 ret
}

// StaticHashMap_921DE8_CreateOrDestroy_KASSPASS (005304D0): (byte destroy) with destroy 0 and no map at [0x00921DE8] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921DCC] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00921DE8] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921DE8_CreateOrDestroy_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005304D0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 005304D6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 005304DA push 0xFFFFFFFF
    Push(c, 0x34952Bu);  // 005304DC push 0x34952B
    Push(c, c.eax);  // 005304E1 push eax
    c.eax = R32(0x921DE8u);  // 005304E2 mov eax, [0x00921DE8]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 005304E9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005304F0 push esi
    if (ua == 0) {  // 005304F1 jnz 0x0053053E
        if ((c.ecx & 0xFF) != 0) goto loc_00530568;  // 005304F5 jnz 0x00530568
        Push(c, 0x4u);  // 005304F7 push 0x04
        Push(c, 0x28u);  // 005304F9 push 0x28
        CallAt(c, 0x002FB3D0, 0x00530500);  // 005304FB call 0x002FB3D0
        c.esi = c.eax;  // 00530500 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00530502 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00530505 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0053050B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00530513 jz 0x00530531
            c.eax = c.esp + 0x14u;  // 00530515 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00530519 push eax
            c.ecx = c.esp + 0x18u;  // 0053051A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0053051E push ecx
            c.ecx = c.esi;  // 0053051F mov ecx, esi
            CallAt(c, 0x00462060, 0x00530526);  // 00530521 call 0x00462060
            c.ecx = R32(0x921DCCu);  // 00530526 mov ecx, [0x00921DCC]
            c.eax = c.esi;  // 0053052C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0053052E inc ecx
            goto loc_0053055D;  // 0053052F jmp 0x0053055D
        }
        c.ecx = R32(0x921DCCu);  // 00530531 mov ecx, [0x00921DCC]
        c.esi = 0u;  // 00530537 xor esi, esi
        c.eax = c.esi;  // 00530539 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0053053B inc ecx
        goto loc_0053055D;  // 0053053C jmp 0x0053055D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00530568;  // 00530540 jz 0x00530568
    c.ecx = c.eax;  // 00530542 mov ecx, eax
    c.esi = c.eax;  // 00530544 mov esi, eax
    CallAt(c, 0x00461E20, 0x0053054B);  // 00530546 call 0x00461E20
    Push(c, c.esi);  // 0053054B push esi
    CallAt(c, 0x002F5E10, 0x00530551);  // 0053054C call 0x002F5E10
    c.ecx = R32(0x921DCCu);  // 00530551 mov ecx, [0x00921DCC]
    c.esp = c.esp + 0x4u;  // 00530557 add esp, 0x04
    c.eax = 0u;  // 0053055A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0053055C dec ecx
loc_0053055D:
    W32(0x921DE8u, c.eax);  // 0053055D mov [0x00921DE8], eax
    W32(0x921DCCu, c.ecx);  // 00530562 mov [0x00921DCC], ecx
loc_00530568:
    c.ecx = R32(c.esp + 0x4u);  // 00530568 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0053056C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00530573 pop esi
    c.esp = c.esp + 0xCu;  // 00530574 add esp, 0x0C
    return Ret(c);  // 00530577 ret
}

// StaticHashMap_921DEC_CreateOrDestroy_KASSPASS (00530580): (byte destroy) with destroy 0 and no map at [0x00921DEC] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921DCC] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00921DEC] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921DEC_CreateOrDestroy_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00530580 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00530586 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0053058A push 0xFFFFFFFF
    Push(c, 0x34952Bu);  // 0053058C push 0x34952B
    Push(c, c.eax);  // 00530591 push eax
    c.eax = R32(0x921DECu);  // 00530592 mov eax, [0x00921DEC]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00530599 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005305A0 push esi
    if (ua == 0) {  // 005305A1 jnz 0x005305EE
        if ((c.ecx & 0xFF) != 0) goto loc_00530618;  // 005305A5 jnz 0x00530618
        Push(c, 0x4u);  // 005305A7 push 0x04
        Push(c, 0x28u);  // 005305A9 push 0x28
        CallAt(c, 0x002FB3D0, 0x005305B0);  // 005305AB call 0x002FB3D0
        c.esi = c.eax;  // 005305B0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 005305B2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 005305B5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 005305BB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 005305C3 jz 0x005305E1
            c.eax = c.esp + 0x14u;  // 005305C5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 005305C9 push eax
            c.ecx = c.esp + 0x18u;  // 005305CA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 005305CE push ecx
            c.ecx = c.esi;  // 005305CF mov ecx, esi
            CallAt(c, 0x004620E0, 0x005305D6);  // 005305D1 call 0x004620E0
            c.ecx = R32(0x921DCCu);  // 005305D6 mov ecx, [0x00921DCC]
            c.eax = c.esi;  // 005305DC mov eax, esi
            c.ecx = c.ecx + 1u;  // 005305DE inc ecx
            goto loc_0053060D;  // 005305DF jmp 0x0053060D
        }
        c.ecx = R32(0x921DCCu);  // 005305E1 mov ecx, [0x00921DCC]
        c.esi = 0u;  // 005305E7 xor esi, esi
        c.eax = c.esi;  // 005305E9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 005305EB inc ecx
        goto loc_0053060D;  // 005305EC jmp 0x0053060D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00530618;  // 005305F0 jz 0x00530618
    c.ecx = c.eax;  // 005305F2 mov ecx, eax
    c.esi = c.eax;  // 005305F4 mov esi, eax
    CallAt(c, 0x00461E90, 0x005305FB);  // 005305F6 call 0x00461E90
    Push(c, c.esi);  // 005305FB push esi
    CallAt(c, 0x002F5E10, 0x00530601);  // 005305FC call 0x002F5E10
    c.ecx = R32(0x921DCCu);  // 00530601 mov ecx, [0x00921DCC]
    c.esp = c.esp + 0x4u;  // 00530607 add esp, 0x04
    c.eax = 0u;  // 0053060A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0053060C dec ecx
loc_0053060D:
    W32(0x921DECu, c.eax);  // 0053060D mov [0x00921DEC], eax
    W32(0x921DCCu, c.ecx);  // 00530612 mov [0x00921DCC], ecx
loc_00530618:
    c.ecx = R32(c.esp + 0x4u);  // 00530618 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0053061C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00530623 pop esi
    c.esp = c.esp + 0xCu;  // 00530624 add esp, 0x0C
    return Ret(c);  // 00530627 ret
}

// StaticHashMap_921DF0_CreateOrDestroy_KASSPASS (00530630): (byte destroy) with destroy 0 and no map at [0x00921DF0] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4621E0) and stored there, the live count [0x921DCC] raised; with destroy set and a map there: it is destroyed (0x461F70), freed (0x2F5E10), [0x00921DF0] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921DF0_CreateOrDestroy_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00530630 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00530636 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0053063A push 0xFFFFFFFF
    Push(c, 0x34952Bu);  // 0053063C push 0x34952B
    Push(c, c.eax);  // 00530641 push eax
    c.eax = R32(0x921DF0u);  // 00530642 mov eax, [0x00921DF0]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00530649 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00530650 push esi
    if (ua == 0) {  // 00530651 jnz 0x0053069E
        if ((c.ecx & 0xFF) != 0) goto loc_005306C8;  // 00530655 jnz 0x005306C8
        Push(c, 0x4u);  // 00530657 push 0x04
        Push(c, 0x28u);  // 00530659 push 0x28
        CallAt(c, 0x002FB3D0, 0x00530660);  // 0053065B call 0x002FB3D0
        c.esi = c.eax;  // 00530660 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00530662 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00530665 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0053066B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00530673 jz 0x00530691
            c.eax = c.esp + 0x14u;  // 00530675 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00530679 push eax
            c.ecx = c.esp + 0x18u;  // 0053067A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0053067E push ecx
            c.ecx = c.esi;  // 0053067F mov ecx, esi
            CallAt(c, 0x004621E0, 0x00530686);  // 00530681 call 0x004621E0
            c.ecx = R32(0x921DCCu);  // 00530686 mov ecx, [0x00921DCC]
            c.eax = c.esi;  // 0053068C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0053068E inc ecx
            goto loc_005306BD;  // 0053068F jmp 0x005306BD
        }
        c.ecx = R32(0x921DCCu);  // 00530691 mov ecx, [0x00921DCC]
        c.esi = 0u;  // 00530697 xor esi, esi
        c.eax = c.esi;  // 00530699 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0053069B inc ecx
        goto loc_005306BD;  // 0053069C jmp 0x005306BD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_005306C8;  // 005306A0 jz 0x005306C8
    c.ecx = c.eax;  // 005306A2 mov ecx, eax
    c.esi = c.eax;  // 005306A4 mov esi, eax
    CallAt(c, 0x00461F70, 0x005306AB);  // 005306A6 call 0x00461F70
    Push(c, c.esi);  // 005306AB push esi
    CallAt(c, 0x002F5E10, 0x005306B1);  // 005306AC call 0x002F5E10
    c.ecx = R32(0x921DCCu);  // 005306B1 mov ecx, [0x00921DCC]
    c.esp = c.esp + 0x4u;  // 005306B7 add esp, 0x04
    c.eax = 0u;  // 005306BA xor eax, eax
    c.ecx = c.ecx - 1u;  // 005306BC dec ecx
loc_005306BD:
    W32(0x921DF0u, c.eax);  // 005306BD mov [0x00921DF0], eax
    W32(0x921DCCu, c.ecx);  // 005306C2 mov [0x00921DCC], ecx
loc_005306C8:
    c.ecx = R32(c.esp + 0x4u);  // 005306C8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005306CC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005306D3 pop esi
    c.esp = c.esp + 0xCu;  // 005306D4 add esp, 0x0C
    return Ret(c);  // 005306D7 ret
}

// StaticHashMap_00921DD4_SetString_KASSPASS (005306E0): (key0, key1, script string by value) the map at [0x921DD4] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921DCC] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00921DD4_SetString_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005306E0 push 0xFFFFFFFF
    Push(c, 0x3494F3u);  // 005306E2 push 0x3494F3
    c.eax = R32(c.fs_base);  // 005306E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005306ED push eax
    W32(c.fs_base, c.esp);  // 005306EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005306F5 sub esp, 0x08
    Push(c, c.esi);  // 005306F8 push esi
    c.eax = R32(0x921DD4u);  // 005306F9 mov eax, [0x00921DD4]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 00530700 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_00530753;  // 00530708 jnz 0x00530753
    Push(c, 0x4u);  // 0053070A push 0x04
    Push(c, 0x28u);  // 0053070C push 0x28
    CallAt(c, 0x002FB3D0, 0x00530713);  // 0053070E call 0x002FB3D0
    c.esi = c.eax;  // 00530713 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00530715 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 00530718 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0053071E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 00530723 jz 0x0053073A
        c.eax = c.esp + 0x7u;  // 00530725 lea eax, [esp+0x07]
        Push(c, c.eax);  // 00530729 push eax
        c.ecx = c.esp + 0xBu;  // 0053072A lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 0053072E push ecx
        c.ecx = c.esi;  // 0053072F mov ecx, esi
        CallAt(c, 0x00461FE0, 0x00530736);  // 00530731 call 0x00461FE0
        c.eax = c.esi;  // 00530736 mov eax, esi
        goto loc_0053073C;  // 00530738 jmp 0x0053073C
    }
    c.eax = 0u;  // 0053073A xor eax, eax
loc_0053073C:
    c.ecx = R32(0x921DCCu);  // 0053073C mov ecx, [0x00921DCC]
    c.ecx = c.ecx + 1u;  // 00530742 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00530743 mov byte ptr [esp+0x14], 0x00
    W32(0x921DD4u, c.eax);  // 00530748 mov [0x00921DD4], eax
    W32(0x921DCCu, c.ecx);  // 0053074D mov [0x00921DCC], ecx
loc_00530753:
    Push(c, c.ecx);  // 00530753 push ecx
    c.edx = c.esp + 0x28u;  // 00530754 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 00530758 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0053075A mov [esp+0x0C], esp
    Push(c, c.edx);  // 0053075E push edx
    c.esi = c.eax;  // 0053075F mov esi, eax
    CallAt(c, 0x0011D5E0, 0x00530766);  // 00530761 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 00530766 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 0053076A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0053076E push eax
    Push(c, c.ecx);  // 0053076F push ecx
    c.ecx = c.esi;  // 00530770 mov ecx, esi
    CallAt(c, 0x00464A90, 0x00530777);  // 00530772 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 00530777 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0053077B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00530788);  // 00530783 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00530788 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0053078C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00530793 pop esi
    c.esp = c.esp + 0x14u;  // 00530794 add esp, 0x14
    return Ret(c);  // 00530797 ret
}

// StaticHashMap_00921DD4_Get_KASSPASS (005307A0): (out*, key0, key1) the map at [0x921DD4] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921DCC] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00921DD4_Get_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005307A0 push 0xFFFFFFFF
    Push(c, 0x34950Bu);  // 005307A2 push 0x34950B
    c.eax = R32(c.fs_base);  // 005307A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005307AD push eax
    W32(c.fs_base, c.esp);  // 005307AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005307B5 push ecx
    W32(c.esp, 0x0u);  // 005307B6 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921DD4u);  // 005307BD mov ecx, [0x00921DD4]
    ua = c.ecx;
    Push(c, c.esi);  // 005307C5 push esi
    if (ua != 0) goto loc_00530816;  // 005307C6 jnz 0x00530816
    Push(c, 0x4u);  // 005307C8 push 0x04
    Push(c, 0x28u);  // 005307CA push 0x28
    CallAt(c, 0x002FB3D0, 0x005307D1);  // 005307CC call 0x002FB3D0
    c.esi = c.eax;  // 005307D1 mov esi, eax
    c.esp = c.esp + 0x8u;  // 005307D3 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 005307D6 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 005307DC mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 005307E4 jz 0x005307FB
        c.eax = c.esp + 0x18u;  // 005307E6 lea eax, [esp+0x18]
        Push(c, c.eax);  // 005307EA push eax
        c.ecx = c.esp + 0x1Cu;  // 005307EB lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 005307EF push ecx
        c.ecx = c.esi;  // 005307F0 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x005307F7);  // 005307F2 call 0x00461FE0
        c.ecx = c.esi;  // 005307F7 mov ecx, esi
        goto loc_005307FD;  // 005307F9 jmp 0x005307FD
    }
    c.ecx = 0u;  // 005307FB xor ecx, ecx
loc_005307FD:
    c.eax = R32(0x921DCCu);  // 005307FD mov eax, [0x00921DCC]
    c.eax = c.eax + 1u;  // 00530802 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00530803 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921DD4u, c.ecx);  // 0053080B mov [0x00921DD4], ecx
    W32(0x921DCCu, c.eax);  // 00530811 mov [0x00921DCC], eax
loc_00530816:
    c.edx = R32(c.esp + 0x20u);  // 00530816 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 0053081A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 0053081E mov esi, [esp+0x18]
    Push(c, c.edx);  // 00530822 push edx
    Push(c, c.eax);  // 00530823 push eax
    Push(c, c.esi);  // 00530824 push esi
    CallAt(c, 0x0045E7B0, 0x0053082A);  // 00530825 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 0053082A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0053082E mov eax, esi
    c.esi = Pop(c);  // 00530830 pop esi
    W32(c.fs_base, c.ecx);  // 00530831 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00530838 add esp, 0x10
    return Ret(c);  // 0053083B ret
}

// BroLvl_kasspass_VarsA_Set (00530840): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x530210(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_kasspass_VarsA_Set(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00530840 push 0x00
    CallAt(c, 0x00530210, 0x00530847);  // 00530842 call 0x00530210
    c.ecx = R32(c.esp + 0xCu);  // 00530847 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0053084B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0053084F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00530853 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00530859 mov [esp+0x04], ecx
    if (ua != ub) {  // 0053085D jz 0x0053087D
        c.edx = c.esp + 0x8u;  // 0053085F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00530863 push edx
        c.ecx = c.esp + 0x8u;  // 00530864 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00530868 push ecx
        c.ecx = c.eax;  // 00530869 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x00530870);  // 0053086B call 0x00463DD0
        c.ecx = c.eax;  // 00530870 mov ecx, eax
        CallAt(c, 0x00460F80, 0x00530877);  // 00530872 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 00530877 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0053087B mov [eax], edx
    }
    return Ret(c);  // 0053087D ret
}

// BroLvl_kasspass_VarsA_Get (00530880): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x530210(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_kasspass_VarsA_Get(X86Context& c) {
    Push(c, c.ecx);  // 00530880 push ecx
    Push(c, 0x0u);  // 00530881 push 0x00
    CallAt(c, 0x00530210, 0x00530888);  // 00530883 call 0x00530210
    c.ecx = R32(c.esp + 0x10u);  // 00530888 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0053088C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00530890 add esp, 0x04
    Push(c, c.ecx);  // 00530893 push ecx
    Push(c, c.edx);  // 00530894 push edx
    c.ecx = c.esp + 0x8u;  // 00530895 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00530899 push ecx
    c.ecx = c.eax;  // 0053089A mov ecx, eax
    CallAt(c, 0x0045E840, 0x005308A1);  // 0053089C call 0x0045E840
    c.eax = R32(c.eax);  // 005308A1 mov eax, [eax]
    c.ecx = Pop(c);  // 005308A3 pop ecx
    return Ret(c);  // 005308A4 ret
}

// BroLvl_kasspass_VarsB_SetFloat (005308B0): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x5302C0(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_kasspass_VarsB_SetFloat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 005308B0 push ecx
    Push(c, 0x0u);  // 005308B1 push 0x00
    CallAt(c, 0x005302C0, 0x005308B8);  // 005308B3 call 0x005302C0
    c.ecx = R32(c.esp + 0x10u);  // 005308B8 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 005308BC movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 005308C2 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 005308C6 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 005308CA add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 005308D0 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 005308D5 mov [esp+0x0C], ecx
    if (ua != ub) {  // 005308D9 jz 0x005308F8
        c.edx = c.esp + 0x10u;  // 005308DB lea edx, [esp+0x10]
        Push(c, c.edx);  // 005308DF push edx
        c.ecx = c.esp + 0x10u;  // 005308E0 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 005308E4 push ecx
        c.ecx = c.eax;  // 005308E5 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x005308EC);  // 005308E7 call 0x00463EA0
        c.ecx = c.eax;  // 005308EC mov ecx, eax
        CallAt(c, 0x00460FD0, 0x005308F3);  // 005308EE call 0x00460FD0
        c.edx = R32(c.esp);  // 005308F3 mov edx, [esp]
        W32(c.eax, c.edx);  // 005308F6 mov [eax], edx
    }
    c.ecx = Pop(c);  // 005308F8 pop ecx
    return Ret(c);  // 005308F9 ret
}

// BroLvl_kasspass_VarsB_GetFloat (00530900): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x5302C0(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_kasspass_VarsB_GetFloat(X86Context& c) {
    Push(c, c.ecx);  // 00530900 push ecx
    Push(c, 0x0u);  // 00530901 push 0x00
    CallAt(c, 0x005302C0, 0x00530908);  // 00530903 call 0x005302C0
    c.ecx = R32(c.esp + 0x10u);  // 00530908 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0053090C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00530910 add esp, 0x04
    Push(c, c.ecx);  // 00530913 push ecx
    Push(c, c.edx);  // 00530914 push edx
    c.ecx = c.esp + 0x8u;  // 00530915 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00530919 push ecx
    c.ecx = c.eax;  // 0053091A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x00530921);  // 0053091C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 00530921 fld [eax]
    c.ecx = Pop(c);  // 00530923 pop ecx
    return Ret(c);  // 00530924 ret
}

// BroLvl_kasspass_VarsA_Set_530930 (00530930): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x530370(0) (HashMap_Index_PROLOGUE_3, then 0x461030) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_kasspass_VarsA_Set_530930(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00530930 push 0x00
    CallAt(c, 0x00530370, 0x00530937);  // 00530932 call 0x00530370
    c.ecx = R32(c.esp + 0xCu);  // 00530937 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0053093B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0053093F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00530943 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00530949 mov [esp+0x04], ecx
    if (ua != ub) {  // 0053094D jz 0x0053096D
        c.edx = c.esp + 0x8u;  // 0053094F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00530953 push edx
        c.ecx = c.esp + 0x8u;  // 00530954 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00530958 push ecx
        c.ecx = c.eax;  // 00530959 mov ecx, eax
        CallAt(c, 0x00463F70, 0x00530960);  // 0053095B call 0x00463F70
        c.ecx = c.eax;  // 00530960 mov ecx, eax
        CallAt(c, 0x00461030, 0x00530967);  // 00530962 call 0x00461030
        c.edx = R32(c.esp + 0xCu);  // 00530967 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0053096B mov [eax], edx
    }
    return Ret(c);  // 0053096D ret
}

// BroLvl_kasspass_VarsC_Get (00530970): level variable accessor +0x30: (result, key, default) 0x45E910 (result, key, default) on the map of 0x530370(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_kasspass_VarsC_Get(X86Context& c) {
    Push(c, c.esi);  // 00530970 push esi
    Push(c, 0x0u);  // 00530971 push 0x00
    CallAt(c, 0x00530370, 0x00530978);  // 00530973 call 0x00530370
    c.ecx = R32(c.esp + 0x14u);  // 00530978 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0053097C mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 00530980 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00530984 add esp, 0x04
    Push(c, c.ecx);  // 00530987 push ecx
    Push(c, c.edx);  // 00530988 push edx
    Push(c, c.esi);  // 00530989 push esi
    c.ecx = c.eax;  // 0053098A mov ecx, eax
    CallAt(c, 0x0045E910, 0x00530991);  // 0053098C call 0x0045E910
    c.eax = c.esi;  // 00530991 mov eax, esi
    c.esi = Pop(c);  // 00530993 pop esi
    return Ret(c);  // 00530994 ret
}

// StaticHashMap_00921DE4_SetString_KASSPASS (005309A0): (key0, key1, script string by value) the map at [0x921DE4] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921DCC] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00921DE4_SetString_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005309A0 push 0xFFFFFFFF
    Push(c, 0x3494F3u);  // 005309A2 push 0x3494F3
    c.eax = R32(c.fs_base);  // 005309A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005309AD push eax
    W32(c.fs_base, c.esp);  // 005309AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005309B5 sub esp, 0x08
    Push(c, c.esi);  // 005309B8 push esi
    c.eax = R32(0x921DE4u);  // 005309B9 mov eax, [0x00921DE4]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 005309C0 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_00530A13;  // 005309C8 jnz 0x00530A13
    Push(c, 0x4u);  // 005309CA push 0x04
    Push(c, 0x28u);  // 005309CC push 0x28
    CallAt(c, 0x002FB3D0, 0x005309D3);  // 005309CE call 0x002FB3D0
    c.esi = c.eax;  // 005309D3 mov esi, eax
    c.esp = c.esp + 0x8u;  // 005309D5 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 005309D8 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 005309DE mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 005309E3 jz 0x005309FA
        c.eax = c.esp + 0x7u;  // 005309E5 lea eax, [esp+0x07]
        Push(c, c.eax);  // 005309E9 push eax
        c.ecx = c.esp + 0xBu;  // 005309EA lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 005309EE push ecx
        c.ecx = c.esi;  // 005309EF mov ecx, esi
        CallAt(c, 0x00461FE0, 0x005309F6);  // 005309F1 call 0x00461FE0
        c.eax = c.esi;  // 005309F6 mov eax, esi
        goto loc_005309FC;  // 005309F8 jmp 0x005309FC
    }
    c.eax = 0u;  // 005309FA xor eax, eax
loc_005309FC:
    c.ecx = R32(0x921DCCu);  // 005309FC mov ecx, [0x00921DCC]
    c.ecx = c.ecx + 1u;  // 00530A02 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00530A03 mov byte ptr [esp+0x14], 0x00
    W32(0x921DE4u, c.eax);  // 00530A08 mov [0x00921DE4], eax
    W32(0x921DCCu, c.ecx);  // 00530A0D mov [0x00921DCC], ecx
loc_00530A13:
    Push(c, c.ecx);  // 00530A13 push ecx
    c.edx = c.esp + 0x28u;  // 00530A14 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 00530A18 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00530A1A mov [esp+0x0C], esp
    Push(c, c.edx);  // 00530A1E push edx
    c.esi = c.eax;  // 00530A1F mov esi, eax
    CallAt(c, 0x0011D5E0, 0x00530A26);  // 00530A21 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 00530A26 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 00530A2A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 00530A2E push eax
    Push(c, c.ecx);  // 00530A2F push ecx
    c.ecx = c.esi;  // 00530A30 mov ecx, esi
    CallAt(c, 0x00464A90, 0x00530A37);  // 00530A32 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 00530A37 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00530A3B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00530A48);  // 00530A43 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00530A48 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00530A4C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00530A53 pop esi
    c.esp = c.esp + 0x14u;  // 00530A54 add esp, 0x14
    return Ret(c);  // 00530A57 ret
}

// StaticHashMap_00921DE4_Get_KASSPASS (00530A60): (out*, key0, key1) the map at [0x921DE4] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921DCC] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00921DE4_Get_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00530A60 push 0xFFFFFFFF
    Push(c, 0x34950Bu);  // 00530A62 push 0x34950B
    c.eax = R32(c.fs_base);  // 00530A67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00530A6D push eax
    W32(c.fs_base, c.esp);  // 00530A6E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00530A75 push ecx
    W32(c.esp, 0x0u);  // 00530A76 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921DE4u);  // 00530A7D mov ecx, [0x00921DE4]
    ua = c.ecx;
    Push(c, c.esi);  // 00530A85 push esi
    if (ua != 0) goto loc_00530AD6;  // 00530A86 jnz 0x00530AD6
    Push(c, 0x4u);  // 00530A88 push 0x04
    Push(c, 0x28u);  // 00530A8A push 0x28
    CallAt(c, 0x002FB3D0, 0x00530A91);  // 00530A8C call 0x002FB3D0
    c.esi = c.eax;  // 00530A91 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00530A93 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 00530A96 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 00530A9C mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 00530AA4 jz 0x00530ABB
        c.eax = c.esp + 0x18u;  // 00530AA6 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00530AAA push eax
        c.ecx = c.esp + 0x1Cu;  // 00530AAB lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00530AAF push ecx
        c.ecx = c.esi;  // 00530AB0 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x00530AB7);  // 00530AB2 call 0x00461FE0
        c.ecx = c.esi;  // 00530AB7 mov ecx, esi
        goto loc_00530ABD;  // 00530AB9 jmp 0x00530ABD
    }
    c.ecx = 0u;  // 00530ABB xor ecx, ecx
loc_00530ABD:
    c.eax = R32(0x921DCCu);  // 00530ABD mov eax, [0x00921DCC]
    c.eax = c.eax + 1u;  // 00530AC2 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00530AC3 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921DE4u, c.ecx);  // 00530ACB mov [0x00921DE4], ecx
    W32(0x921DCCu, c.eax);  // 00530AD1 mov [0x00921DCC], eax
loc_00530AD6:
    c.edx = R32(c.esp + 0x20u);  // 00530AD6 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 00530ADA mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 00530ADE mov esi, [esp+0x18]
    Push(c, c.edx);  // 00530AE2 push edx
    Push(c, c.eax);  // 00530AE3 push eax
    Push(c, c.esi);  // 00530AE4 push esi
    CallAt(c, 0x0045E7B0, 0x00530AEA);  // 00530AE5 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 00530AEA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00530AEE mov eax, esi
    c.esi = Pop(c);  // 00530AF0 pop esi
    W32(c.fs_base, c.ecx);  // 00530AF1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00530AF8 add esp, 0x10
    return Ret(c);  // 00530AFB ret
}

// BroLvl_kasspass_VarsA_Set_530B00 (00530B00): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x5304D0(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_kasspass_VarsA_Set_530B00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00530B00 push 0x00
    CallAt(c, 0x005304D0, 0x00530B07);  // 00530B02 call 0x005304D0
    c.ecx = R32(c.esp + 0xCu);  // 00530B07 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 00530B0B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 00530B0F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00530B13 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00530B19 mov [esp+0x04], ecx
    if (ua != ub) {  // 00530B1D jz 0x00530B3D
        c.edx = c.esp + 0x8u;  // 00530B1F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00530B23 push edx
        c.ecx = c.esp + 0x8u;  // 00530B24 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00530B28 push ecx
        c.ecx = c.eax;  // 00530B29 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x00530B30);  // 00530B2B call 0x00463DD0
        c.ecx = c.eax;  // 00530B30 mov ecx, eax
        CallAt(c, 0x00460F80, 0x00530B37);  // 00530B32 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 00530B37 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 00530B3B mov [eax], edx
    }
    return Ret(c);  // 00530B3D ret
}

// BroLvl_kasspass_VarsA_Get_530B40 (00530B40): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x5304D0(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_kasspass_VarsA_Get_530B40(X86Context& c) {
    Push(c, c.ecx);  // 00530B40 push ecx
    Push(c, 0x0u);  // 00530B41 push 0x00
    CallAt(c, 0x005304D0, 0x00530B48);  // 00530B43 call 0x005304D0
    c.ecx = R32(c.esp + 0x10u);  // 00530B48 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00530B4C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00530B50 add esp, 0x04
    Push(c, c.ecx);  // 00530B53 push ecx
    Push(c, c.edx);  // 00530B54 push edx
    c.ecx = c.esp + 0x8u;  // 00530B55 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00530B59 push ecx
    c.ecx = c.eax;  // 00530B5A mov ecx, eax
    CallAt(c, 0x0045E840, 0x00530B61);  // 00530B5C call 0x0045E840
    c.eax = R32(c.eax);  // 00530B61 mov eax, [eax]
    c.ecx = Pop(c);  // 00530B63 pop ecx
    return Ret(c);  // 00530B64 ret
}

// BroLvl_kasspass_VarsB_SetFloat_530B70 (00530B70): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x530580(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_kasspass_VarsB_SetFloat_530B70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00530B70 push ecx
    Push(c, 0x0u);  // 00530B71 push 0x00
    CallAt(c, 0x00530580, 0x00530B78);  // 00530B73 call 0x00530580
    c.ecx = R32(c.esp + 0x10u);  // 00530B78 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00530B7C movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 00530B82 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 00530B86 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00530B8A add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 00530B90 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 00530B95 mov [esp+0x0C], ecx
    if (ua != ub) {  // 00530B99 jz 0x00530BB8
        c.edx = c.esp + 0x10u;  // 00530B9B lea edx, [esp+0x10]
        Push(c, c.edx);  // 00530B9F push edx
        c.ecx = c.esp + 0x10u;  // 00530BA0 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00530BA4 push ecx
        c.ecx = c.eax;  // 00530BA5 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x00530BAC);  // 00530BA7 call 0x00463EA0
        c.ecx = c.eax;  // 00530BAC mov ecx, eax
        CallAt(c, 0x00460FD0, 0x00530BB3);  // 00530BAE call 0x00460FD0
        c.edx = R32(c.esp);  // 00530BB3 mov edx, [esp]
        W32(c.eax, c.edx);  // 00530BB6 mov [eax], edx
    }
    c.ecx = Pop(c);  // 00530BB8 pop ecx
    return Ret(c);  // 00530BB9 ret
}

// BroLvl_kasspass_VarsB_GetFloat_530BC0 (00530BC0): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x530580(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_kasspass_VarsB_GetFloat_530BC0(X86Context& c) {
    Push(c, c.ecx);  // 00530BC0 push ecx
    Push(c, 0x0u);  // 00530BC1 push 0x00
    CallAt(c, 0x00530580, 0x00530BC8);  // 00530BC3 call 0x00530580
    c.ecx = R32(c.esp + 0x10u);  // 00530BC8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00530BCC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00530BD0 add esp, 0x04
    Push(c, c.ecx);  // 00530BD3 push ecx
    Push(c, c.edx);  // 00530BD4 push edx
    c.ecx = c.esp + 0x8u;  // 00530BD5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00530BD9 push ecx
    c.ecx = c.eax;  // 00530BDA mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x00530BE1);  // 00530BDC call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 00530BE1 fld [eax]
    c.ecx = Pop(c);  // 00530BE3 pop ecx
    return Ret(c);  // 00530BE4 ret
}

// BroLvl_kasspass_VarsA_Set_530BF0 (00530BF0): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x530630(0) (HashMap_Index_PROLOGUE_3, then 0x461080) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_kasspass_VarsA_Set_530BF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00530BF0 push 0x00
    CallAt(c, 0x00530630, 0x00530BF7);  // 00530BF2 call 0x00530630
    c.ecx = R32(c.esp + 0xCu);  // 00530BF7 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 00530BFB mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 00530BFF mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00530C03 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00530C09 mov [esp+0x04], ecx
    if (ua != ub) {  // 00530C0D jz 0x00530C2D
        c.edx = c.esp + 0x8u;  // 00530C0F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00530C13 push edx
        c.ecx = c.esp + 0x8u;  // 00530C14 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00530C18 push ecx
        c.ecx = c.eax;  // 00530C19 mov ecx, eax
        CallAt(c, 0x00464040, 0x00530C20);  // 00530C1B call 0x00464040
        c.ecx = c.eax;  // 00530C20 mov ecx, eax
        CallAt(c, 0x00461080, 0x00530C27);  // 00530C22 call 0x00461080
        c.edx = R32(c.esp + 0xCu);  // 00530C27 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 00530C2B mov [eax], edx
    }
    return Ret(c);  // 00530C2D ret
}

// BroLvl_kasspass_VarsC_Get_530C30 (00530C30): level variable accessor +0x30: (result, key, default) 0x45E970 (result, key, default) on the map of 0x530630(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_kasspass_VarsC_Get_530C30(X86Context& c) {
    Push(c, c.esi);  // 00530C30 push esi
    Push(c, 0x0u);  // 00530C31 push 0x00
    CallAt(c, 0x00530630, 0x00530C38);  // 00530C33 call 0x00530630
    c.ecx = R32(c.esp + 0x14u);  // 00530C38 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 00530C3C mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 00530C40 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00530C44 add esp, 0x04
    Push(c, c.ecx);  // 00530C47 push ecx
    Push(c, c.edx);  // 00530C48 push edx
    Push(c, c.esi);  // 00530C49 push esi
    c.ecx = c.eax;  // 00530C4A mov ecx, eax
    CallAt(c, 0x0045E970, 0x00530C51);  // 00530C4C call 0x0045E970
    c.eax = c.esi;  // 00530C51 mov eax, esi
    c.esi = Pop(c);  // 00530C53 pop esi
    return Ret(c);  // 00530C54 ret
}

// StaticHashMap_921DF4_CreateOrDestroy_KASSPASS (00530C60): (byte destroy) with destroy 0 and no map at [0x00921DF4] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921DCC] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00921DF4] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921DF4_CreateOrDestroy_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00530C60 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00530C66 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00530C6A push 0xFFFFFFFF
    Push(c, 0x34952Bu);  // 00530C6C push 0x34952B
    Push(c, c.eax);  // 00530C71 push eax
    c.eax = R32(0x921DF4u);  // 00530C72 mov eax, [0x00921DF4]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00530C79 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00530C80 push esi
    if (ua == 0) {  // 00530C81 jnz 0x00530CCE
        if ((c.ecx & 0xFF) != 0) goto loc_00530CF8;  // 00530C85 jnz 0x00530CF8
        Push(c, 0x4u);  // 00530C87 push 0x04
        Push(c, 0x28u);  // 00530C89 push 0x28
        CallAt(c, 0x002FB3D0, 0x00530C90);  // 00530C8B call 0x002FB3D0
        c.esi = c.eax;  // 00530C90 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00530C92 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00530C95 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00530C9B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00530CA3 jz 0x00530CC1
            c.eax = c.esp + 0x14u;  // 00530CA5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00530CA9 push eax
            c.ecx = c.esp + 0x18u;  // 00530CAA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00530CAE push ecx
            c.ecx = c.esi;  // 00530CAF mov ecx, esi
            CallAt(c, 0x00463100, 0x00530CB6);  // 00530CB1 call 0x00463100
            c.ecx = R32(0x921DCCu);  // 00530CB6 mov ecx, [0x00921DCC]
            c.eax = c.esi;  // 00530CBC mov eax, esi
            c.ecx = c.ecx + 1u;  // 00530CBE inc ecx
            goto loc_00530CED;  // 00530CBF jmp 0x00530CED
        }
        c.ecx = R32(0x921DCCu);  // 00530CC1 mov ecx, [0x00921DCC]
        c.esi = 0u;  // 00530CC7 xor esi, esi
        c.eax = c.esi;  // 00530CC9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00530CCB inc ecx
        goto loc_00530CED;  // 00530CCC jmp 0x00530CED
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00530CF8;  // 00530CD0 jz 0x00530CF8
    c.ecx = c.eax;  // 00530CD2 mov ecx, eax
    c.esi = c.eax;  // 00530CD4 mov esi, eax
    CallAt(c, 0x00462490, 0x00530CDB);  // 00530CD6 call 0x00462490
    Push(c, c.esi);  // 00530CDB push esi
    CallAt(c, 0x002F5E10, 0x00530CE1);  // 00530CDC call 0x002F5E10
    c.ecx = R32(0x921DCCu);  // 00530CE1 mov ecx, [0x00921DCC]
    c.esp = c.esp + 0x4u;  // 00530CE7 add esp, 0x04
    c.eax = 0u;  // 00530CEA xor eax, eax
    c.ecx = c.ecx - 1u;  // 00530CEC dec ecx
loc_00530CED:
    W32(0x921DF4u, c.eax);  // 00530CED mov [0x00921DF4], eax
    W32(0x921DCCu, c.ecx);  // 00530CF2 mov [0x00921DCC], ecx
loc_00530CF8:
    c.ecx = R32(c.esp + 0x4u);  // 00530CF8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00530CFC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00530D03 pop esi
    c.esp = c.esp + 0xCu;  // 00530D04 add esp, 0x0C
    return Ret(c);  // 00530D07 ret
}

// StaticHashMap_921DF8_CreateOrDestroy_KASSPASS (00530D10): (byte destroy) with destroy 0 and no map at [0x00921DF8] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921DCC] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00921DF8] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921DF8_CreateOrDestroy_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00530D10 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00530D16 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00530D1A push 0xFFFFFFFF
    Push(c, 0x34952Bu);  // 00530D1C push 0x34952B
    Push(c, c.eax);  // 00530D21 push eax
    c.eax = R32(0x921DF8u);  // 00530D22 mov eax, [0x00921DF8]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00530D29 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00530D30 push esi
    if (ua == 0) {  // 00530D31 jnz 0x00530D7E
        if ((c.ecx & 0xFF) != 0) goto loc_00530DA8;  // 00530D35 jnz 0x00530DA8
        Push(c, 0x4u);  // 00530D37 push 0x04
        Push(c, 0x28u);  // 00530D39 push 0x28
        CallAt(c, 0x002FB3D0, 0x00530D40);  // 00530D3B call 0x002FB3D0
        c.esi = c.eax;  // 00530D40 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00530D42 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00530D45 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00530D4B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00530D53 jz 0x00530D71
            c.eax = c.esp + 0x14u;  // 00530D55 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00530D59 push eax
            c.ecx = c.esp + 0x18u;  // 00530D5A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00530D5E push ecx
            c.ecx = c.esi;  // 00530D5F mov ecx, esi
            CallAt(c, 0x00463180, 0x00530D66);  // 00530D61 call 0x00463180
            c.ecx = R32(0x921DCCu);  // 00530D66 mov ecx, [0x00921DCC]
            c.eax = c.esi;  // 00530D6C mov eax, esi
            c.ecx = c.ecx + 1u;  // 00530D6E inc ecx
            goto loc_00530D9D;  // 00530D6F jmp 0x00530D9D
        }
        c.ecx = R32(0x921DCCu);  // 00530D71 mov ecx, [0x00921DCC]
        c.esi = 0u;  // 00530D77 xor esi, esi
        c.eax = c.esi;  // 00530D79 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00530D7B inc ecx
        goto loc_00530D9D;  // 00530D7C jmp 0x00530D9D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00530DA8;  // 00530D80 jz 0x00530DA8
    c.ecx = c.eax;  // 00530D82 mov ecx, eax
    c.esi = c.eax;  // 00530D84 mov esi, eax
    CallAt(c, 0x00462500, 0x00530D8B);  // 00530D86 call 0x00462500
    Push(c, c.esi);  // 00530D8B push esi
    CallAt(c, 0x002F5E10, 0x00530D91);  // 00530D8C call 0x002F5E10
    c.ecx = R32(0x921DCCu);  // 00530D91 mov ecx, [0x00921DCC]
    c.esp = c.esp + 0x4u;  // 00530D97 add esp, 0x04
    c.eax = 0u;  // 00530D9A xor eax, eax
    c.ecx = c.ecx - 1u;  // 00530D9C dec ecx
loc_00530D9D:
    W32(0x921DF8u, c.eax);  // 00530D9D mov [0x00921DF8], eax
    W32(0x921DCCu, c.ecx);  // 00530DA2 mov [0x00921DCC], ecx
loc_00530DA8:
    c.ecx = R32(c.esp + 0x4u);  // 00530DA8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00530DAC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00530DB3 pop esi
    c.esp = c.esp + 0xCu;  // 00530DB4 add esp, 0x0C
    return Ret(c);  // 00530DB7 ret
}

// StaticHashMap_921DFC_CreateOrDestroy_KASSPASS (00530DC0): (byte destroy) with destroy 0 and no map at [0x00921DFC] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921DCC] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00921DFC] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921DFC_CreateOrDestroy_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00530DC0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00530DC6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00530DCA push 0xFFFFFFFF
    Push(c, 0x34952Bu);  // 00530DCC push 0x34952B
    Push(c, c.eax);  // 00530DD1 push eax
    c.eax = R32(0x921DFCu);  // 00530DD2 mov eax, [0x00921DFC]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00530DD9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00530DE0 push esi
    if (ua == 0) {  // 00530DE1 jnz 0x00530E2E
        if ((c.ecx & 0xFF) != 0) goto loc_00530E58;  // 00530DE5 jnz 0x00530E58
        Push(c, 0x4u);  // 00530DE7 push 0x04
        Push(c, 0x28u);  // 00530DE9 push 0x28
        CallAt(c, 0x002FB3D0, 0x00530DF0);  // 00530DEB call 0x002FB3D0
        c.esi = c.eax;  // 00530DF0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00530DF2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00530DF5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00530DFB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00530E03 jz 0x00530E21
            c.eax = c.esp + 0x14u;  // 00530E05 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00530E09 push eax
            c.ecx = c.esp + 0x18u;  // 00530E0A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00530E0E push ecx
            c.ecx = c.esi;  // 00530E0F mov ecx, esi
            CallAt(c, 0x00463100, 0x00530E16);  // 00530E11 call 0x00463100
            c.ecx = R32(0x921DCCu);  // 00530E16 mov ecx, [0x00921DCC]
            c.eax = c.esi;  // 00530E1C mov eax, esi
            c.ecx = c.ecx + 1u;  // 00530E1E inc ecx
            goto loc_00530E4D;  // 00530E1F jmp 0x00530E4D
        }
        c.ecx = R32(0x921DCCu);  // 00530E21 mov ecx, [0x00921DCC]
        c.esi = 0u;  // 00530E27 xor esi, esi
        c.eax = c.esi;  // 00530E29 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00530E2B inc ecx
        goto loc_00530E4D;  // 00530E2C jmp 0x00530E4D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00530E58;  // 00530E30 jz 0x00530E58
    c.ecx = c.eax;  // 00530E32 mov ecx, eax
    c.esi = c.eax;  // 00530E34 mov esi, eax
    CallAt(c, 0x00462490, 0x00530E3B);  // 00530E36 call 0x00462490
    Push(c, c.esi);  // 00530E3B push esi
    CallAt(c, 0x002F5E10, 0x00530E41);  // 00530E3C call 0x002F5E10
    c.ecx = R32(0x921DCCu);  // 00530E41 mov ecx, [0x00921DCC]
    c.esp = c.esp + 0x4u;  // 00530E47 add esp, 0x04
    c.eax = 0u;  // 00530E4A xor eax, eax
    c.ecx = c.ecx - 1u;  // 00530E4C dec ecx
loc_00530E4D:
    W32(0x921DFCu, c.eax);  // 00530E4D mov [0x00921DFC], eax
    W32(0x921DCCu, c.ecx);  // 00530E52 mov [0x00921DCC], ecx
loc_00530E58:
    c.ecx = R32(c.esp + 0x4u);  // 00530E58 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00530E5C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00530E63 pop esi
    c.esp = c.esp + 0xCu;  // 00530E64 add esp, 0x0C
    return Ret(c);  // 00530E67 ret
}

// StaticHashMap_921E00_CreateOrDestroy_KASSPASS (00530E70): (byte destroy) with destroy 0 and no map at [0x00921E00] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921DCC] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00921E00] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921E00_CreateOrDestroy_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00530E70 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00530E76 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00530E7A push 0xFFFFFFFF
    Push(c, 0x34952Bu);  // 00530E7C push 0x34952B
    Push(c, c.eax);  // 00530E81 push eax
    c.eax = R32(0x921E00u);  // 00530E82 mov eax, [0x00921E00]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00530E89 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00530E90 push esi
    if (ua == 0) {  // 00530E91 jnz 0x00530EDE
        if ((c.ecx & 0xFF) != 0) goto loc_00530F08;  // 00530E95 jnz 0x00530F08
        Push(c, 0x4u);  // 00530E97 push 0x04
        Push(c, 0x28u);  // 00530E99 push 0x28
        CallAt(c, 0x002FB3D0, 0x00530EA0);  // 00530E9B call 0x002FB3D0
        c.esi = c.eax;  // 00530EA0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00530EA2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00530EA5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00530EAB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00530EB3 jz 0x00530ED1
            c.eax = c.esp + 0x14u;  // 00530EB5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00530EB9 push eax
            c.ecx = c.esp + 0x18u;  // 00530EBA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00530EBE push ecx
            c.ecx = c.esi;  // 00530EBF mov ecx, esi
            CallAt(c, 0x00463180, 0x00530EC6);  // 00530EC1 call 0x00463180
            c.ecx = R32(0x921DCCu);  // 00530EC6 mov ecx, [0x00921DCC]
            c.eax = c.esi;  // 00530ECC mov eax, esi
            c.ecx = c.ecx + 1u;  // 00530ECE inc ecx
            goto loc_00530EFD;  // 00530ECF jmp 0x00530EFD
        }
        c.ecx = R32(0x921DCCu);  // 00530ED1 mov ecx, [0x00921DCC]
        c.esi = 0u;  // 00530ED7 xor esi, esi
        c.eax = c.esi;  // 00530ED9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00530EDB inc ecx
        goto loc_00530EFD;  // 00530EDC jmp 0x00530EFD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00530F08;  // 00530EE0 jz 0x00530F08
    c.ecx = c.eax;  // 00530EE2 mov ecx, eax
    c.esi = c.eax;  // 00530EE4 mov esi, eax
    CallAt(c, 0x00462500, 0x00530EEB);  // 00530EE6 call 0x00462500
    Push(c, c.esi);  // 00530EEB push esi
    CallAt(c, 0x002F5E10, 0x00530EF1);  // 00530EEC call 0x002F5E10
    c.ecx = R32(0x921DCCu);  // 00530EF1 mov ecx, [0x00921DCC]
    c.esp = c.esp + 0x4u;  // 00530EF7 add esp, 0x04
    c.eax = 0u;  // 00530EFA xor eax, eax
    c.ecx = c.ecx - 1u;  // 00530EFC dec ecx
loc_00530EFD:
    W32(0x921E00u, c.eax);  // 00530EFD mov [0x00921E00], eax
    W32(0x921DCCu, c.ecx);  // 00530F02 mov [0x00921DCC], ecx
loc_00530F08:
    c.ecx = R32(c.esp + 0x4u);  // 00530F08 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00530F0C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00530F13 pop esi
    c.esp = c.esp + 0xCu;  // 00530F14 add esp, 0x0C
    return Ret(c);  // 00530F17 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004EAC70) { decomp::BroLvl_kasspass_Nop_4EAC70(ctx); }
DECOMP_FUNC(004EAC90) { decomp::BroLvl_kasspass_Nop_4EAC90(ctx); }
DECOMP_FUNC(004EACA0) { decomp::BroLvl_kasspass_Nop_4EACA0(ctx); }
DECOMP_FUNC(004EACB0) { decomp::BroLvl_kasspass_Nop_4EACB0(ctx); }
DECOMP_FUNC(004EACC0) { decomp::BroLvl_kasspass_ReleaseArgString(ctx); }
DECOMP_FUNC(004EACD0) { decomp::BroLvl_kasspass_ReleaseArgString_4EACD0(ctx); }
DECOMP_FUNC(004EACE0) { decomp::BroLvl_kasspass_Nop_4EACE0(ctx); }
DECOMP_FUNC(004EACF0) { decomp::BroLvl_kasspass_ReleaseArgString_4EACF0(ctx); }
DECOMP_FUNC(004EAD00) { decomp::BroLvl_kasspass_Nop_4EAD00(ctx); }
DECOMP_FUNC(004EAD10) { decomp::BroLvl_kasspass_Nop_4EAD10(ctx); }
DECOMP_FUNC(004EAD20) { decomp::BroLvl_kasspass_Nop_4EAD20(ctx); }
DECOMP_FUNC(004EAD30) { decomp::BroLvl_kasspass_Nop_4EAD30(ctx); }
DECOMP_FUNC(004EAD40) { decomp::BroLvl_kasspass_Nop_4EAD40(ctx); }
DECOMP_FUNC(004EAFC0) { decomp::BroLvl_kasspass_Nop_4EAFC0(ctx); }
DECOMP_FUNC(004EAFD0) { decomp::BroLvl_kasspass_Nop_4EAFD0(ctx); }
DECOMP_FUNC(004EB3B0) { decomp::BroLvl_kasspass_Nop_4EB3B0(ctx); }
DECOMP_FUNC(004EBFC0) { decomp::BroLvl_kasspass_StaticByKey(ctx); }
DECOMP_FUNC(004ED350) { decomp::BroLvl_kasspass_LevelApi_Empty74(ctx); }
DECOMP_FUNC(004ED4E0) { decomp::BroLvl_kasspass_LevelApi_Empty74_4ED4E0(ctx); }
DECOMP_FUNC(004ED4F0) { decomp::BroLvl_kasspass_LevelApi_BothTrue(ctx); }
DECOMP_FUNC(004ED760) { decomp::BroLvl_kasspass_LevelApi_AnimHandle(ctx); }
DECOMP_FUNC(004ED790) { decomp::BroLvl_kasspass_Nop_4ED790(ctx); }
DECOMP_FUNC(004ED7A0) { decomp::BroLvl_kasspass_Nop_4ED7A0(ctx); }
DECOMP_FUNC(004ED800) { decomp::BroLvl_kasspass_Nop_4ED800(ctx); }
DECOMP_FUNC(004EDEB0) { decomp::BroLvl_kasspass_Iface428AtEntOrigin(ctx); }
DECOMP_FUNC(004F2D20) { decomp::ScrField_80B65181_KASSPASS(ctx); }
DECOMP_FUNC(004F2D60) { decomp::ScrField_drive_state_KASSPASS(ctx); }
DECOMP_FUNC(004F2DA0) { decomp::ScrField_C4F429BA_KASSPASS(ctx); }
DECOMP_FUNC(004F2DF0) { decomp::ScrField_0B086F30_KASSPASS(ctx); }
DECOMP_FUNC(004F2E40) { decomp::ScrField_871ACD84_KASSPASS(ctx); }
DECOMP_FUNC(004F2E90) { decomp::ScrField_C8CE86D6_KASSPASS(ctx); }
DECOMP_FUNC(004F2EE0) { decomp::ScrField_801B0287_KASSPASS(ctx); }
DECOMP_FUNC(004F2F30) { decomp::ScrField_DE71049D_KASSPASS(ctx); }
DECOMP_FUNC(004F2F70) { decomp::ScrField_991CE6DC_KASSPASS(ctx); }
DECOMP_FUNC(004F2FB0) { decomp::ScrField_065544C4_KASSPASS(ctx); }
DECOMP_FUNC(004F2FF0) { decomp::ScrField_C5DC77E2_KASSPASS(ctx); }
DECOMP_FUNC(004F3040) { decomp::ScrField_0D60D0AE_KASSPASS(ctx); }
DECOMP_FUNC(004F3090) { decomp::ScrField_D50635C7_KASSPASS(ctx); }
DECOMP_FUNC(004F30E0) { decomp::BroLvl_kasspass_InitEntKeyFD2768EA(ctx); }
DECOMP_FUNC(004F3120) { decomp::ScrField_FD2768EA_IsSet_KASSPASS(ctx); }
DECOMP_FUNC(004F3180) { decomp::BroLvl_kasspass_GetEntKeyF90AF32D(ctx); }
DECOMP_FUNC(004F3200) { decomp::ScrField_65A4B507_KASSPASS(ctx); }
DECOMP_FUNC(004F3240) { decomp::ScrField_F1FEA246_KASSPASS(ctx); }
DECOMP_FUNC(004F3290) { decomp::ScrField_0B74E4E8_KASSPASS(ctx); }
DECOMP_FUNC(004F32E0) { decomp::ScrField_0726AFFB_KASSPASS(ctx); }
DECOMP_FUNC(004F3330) { decomp::ScrField_3B666AE2_KASSPASS(ctx); }
DECOMP_FUNC(004FB550) { decomp::BroLvl_kasspass_StartThread4EDC40(ctx); }
DECOMP_FUNC(004FEB60) { decomp::BroLvl_kasspass_StartThread4EF850(ctx); }
DECOMP_FUNC(00508800) { decomp::BroLvl_kasspass_StartThread4FE650(ctx); }
DECOMP_FUNC(00508830) { decomp::BroLvl_kasspass_StartThread4FE710(ctx); }
DECOMP_FUNC(00508860) { decomp::BroLvl_kasspass_StartThread4FEB90(ctx); }
DECOMP_FUNC(005094C0) { decomp::BroLvl_kasspass_StartThread501800(ctx); }
DECOMP_FUNC(00509890) { decomp::BroLvl_kasspass_StartThreads5021D0(ctx); }
DECOMP_FUNC(005098F0) { decomp::BroLvl_kasspass_StartThread502750(ctx); }
DECOMP_FUNC(00509EB0) { decomp::BroLvl_kasspass_StartThread503C70(ctx); }
DECOMP_FUNC(0050A280) { decomp::BroLvl_kasspass_StartThread506400(ctx); }
DECOMP_FUNC(0050A2B0) { decomp::BroLvl_kasspass_StartThread506460(ctx); }
DECOMP_FUNC(0050B870) { decomp::BroLvl_kasspass_GetEntKeyE2C020D4(ctx); }
DECOMP_FUNC(0050B8A0) { decomp::BroLvl_kasspass_GetEntKey2D315AF3(ctx); }
DECOMP_FUNC(0050C3F0) { decomp::BroLvl_kasspass_StartThread5088F0(ctx); }
DECOMP_FUNC(0050E700) { decomp::BroLvl_kasspass_StartThread50C420(ctx); }
DECOMP_FUNC(0050E730) { decomp::BroLvl_kasspass_StartThread50CAB0(ctx); }
DECOMP_FUNC(00514300) { decomp::BroLvl_kasspass_StartThread510AD0(ctx); }
DECOMP_FUNC(00514330) { decomp::BroLvl_kasspass_StartThread510CB0(ctx); }
DECOMP_FUNC(00516070) { decomp::BroLvl_kasspass_StartThread514360(ctx); }
DECOMP_FUNC(00516A20) { decomp::BroLvl_kasspass_StartThread515DE0(ctx); }
DECOMP_FUNC(0051D700) { decomp::BroLvl_kasspass_RunSetupAll(ctx); }
DECOMP_FUNC(00520260) { decomp::BroLvl_kasspass_SetVarAccessors(ctx); }
DECOMP_FUNC(00520D90) { decomp::BroLvl_kasspass_Shutdown(ctx); }
DECOMP_FUNC(005258E0) { decomp::BroLvl_kasspass_StartThread5258C0(ctx); }
DECOMP_FUNC(0052A440) { decomp::BroLvl_kasspass_StartThread529820(ctx); }
DECOMP_FUNC(0052BD50) { decomp::std_fill_u32_KASSPASS(ctx); }
DECOMP_FUNC(0052BD70) { decomp::BroLvl_kasspass_SetVtable7F48C4(ctx); }
DECOMP_FUNC(0052BD80) { decomp::BroLvl_kasspass_Map52BA00_At8(ctx); }
DECOMP_FUNC(0052BE40) { decomp::AeThreadFunctor8_ent_ent_hash_i_i_i_f_f_Invoke_KASSPASS(ctx); }
DECOMP_FUNC(0052BE70) { decomp::AeThreadFunctor5_ent_ent_f_f_f_Invoke_KASSPASS(ctx); }
DECOMP_FUNC(0052BF90) { decomp::AeThreadFunctor4_ent_i_f_f_Invoke_KASSPASS(ctx); }
DECOMP_FUNC(0052BFE0) { decomp::AeThreadFunctor2_ent_i_Invoke_KASSPASS(ctx); }
DECOMP_FUNC(0052C0E0) { decomp::AeThreadFunctor4_ent_u_str_u_KASSPASS_Ctor(ctx); }
DECOMP_FUNC(0052C190) { decomp::AeThreadFunctor3_ent_str_str_KASSPASS_Ctor(ctx); }
DECOMP_FUNC(0052C200) { decomp::AeThreadFunctor3_ent_i_f_Invoke_KASSPASS(ctx); }
DECOMP_FUNC(0052C400) { decomp::AeThreadFunctor5_ent_i_f_i_i_Invoke_KASSPASS(ctx); }
DECOMP_FUNC(0052C420) { decomp::AeThreadFunctor4_ent_ent_f_f_Invoke_KASSPASS(ctx); }
DECOMP_FUNC(0052C440) { decomp::AeThreadFunctor3_ent_vec_i_Invoke_KASSPASS(ctx); }
DECOMP_FUNC(0052C6D0) { decomp::Scr_StartThread_ent_str_f_f_KASSPASS(ctx); }
DECOMP_FUNC(0052C760) { decomp::Scr_StartThread_ent_ent_hash_i_i_i_f_f_KASSPASS(ctx); }
DECOMP_FUNC(0052C9B0) { decomp::Scr_StartThread_ent_str_f_f_KASSPASS_52C9B0(ctx); }
DECOMP_FUNC(0052CA40) { decomp::Scr_StartThread_ent_str_f_f_KASSPASS_52CA40(ctx); }
DECOMP_FUNC(0052CBD0) { decomp::Scr_StartThread_ent_ent_ent_KASSPASS(ctx); }
DECOMP_FUNC(0052CC30) { decomp::Scr_StartThread_ent_ent_hash_str_ent_ent_b_KASSPASS(ctx); }
DECOMP_FUNC(0052CDC0) { decomp::Scr_StartThread_ent_str_f_KASSPASS(ctx); }
DECOMP_FUNC(0052D1D0) { decomp::std_copy_backward_u32_KASSPASS(ctx); }
DECOMP_FUNC(0052D220) { decomp::BroLvl_kasspass_DeletingDtor7F48C4(ctx); }
DECOMP_FUNC(0052D240) { decomp::AeThreadFunctor_KASSPASS_DeletingDtor(ctx); }
DECOMP_FUNC(0052D260) { decomp::BroLvl_kasspass_Dtor_String14(ctx); }
DECOMP_FUNC(0052D2B0) { decomp::AeThreadFunctor_KASSPASS_DeletingDtor_52D2B0(ctx); }
DECOMP_FUNC(0052D2D0) { decomp::AeThreadFunctor_KASSPASS_DeletingDtor_52D2D0(ctx); }
DECOMP_FUNC(0052D2F0) { decomp::BroLvl_kasspass_SetVtable7F48D4(ctx); }
DECOMP_FUNC(0052D300) { decomp::BroLvl_kasspass_Dtor_String10(ctx); }
DECOMP_FUNC(0052D350) { decomp::AeThreadFunctor_KASSPASS_DeletingDtor_52D350(ctx); }
DECOMP_FUNC(0052D370) { decomp::AeThreadFunctor_KASSPASS_Dtor(ctx); }
DECOMP_FUNC(0052D3C0) { decomp::AeThreadFunctor_KASSPASS_DeletingDtor_52D3C0(ctx); }
DECOMP_FUNC(0052D430) { decomp::AeThreadFunctor_KASSPASS_DeletingDtor_52D430(ctx); }
DECOMP_FUNC(0052D450) { decomp::BroLvl_kasspass_Dtor_StringC(ctx); }
DECOMP_FUNC(0052D600) { decomp::PtrVector_Assign_KASSPASS_52D600(ctx); }
DECOMP_FUNC(0052D670) { decomp::PtrArray_PushBack_KASSPASS(ctx); }
DECOMP_FUNC(0052D6E0) { decomp::std_uninitialized_copy_u32_KASSPASS(ctx); }
DECOMP_FUNC(0052D7A0) { decomp::BroLvl_kasspass_NewListHead18(ctx); }
DECOMP_FUNC(0052D850) { decomp::PtrVector_Assign_KASSPASS_52D850(ctx); }
DECOMP_FUNC(0052D940) { decomp::BroLvl_kasspass_FreeDataC(ctx); }
DECOMP_FUNC(0052D950) { decomp::std_uninitialized_fill_n_u32_KASSPASS(ctx); }
DECOMP_FUNC(0052D980) { decomp::BroLvl_kasspass_StringList_Erase(ctx); }
DECOMP_FUNC(0052DA80) { decomp::AeThreadFunctor_KASSPASS_DeletingDtor_52DA80(ctx); }
DECOMP_FUNC(0052DAA0) { decomp::AeThreadFunctor7_ent_arrent_str_i_f_f_b_KASSPASS_Dtor(ctx); }
DECOMP_FUNC(0052DC30) { decomp::std_list_Clear_KASSPASS_52DC30(ctx); }
DECOMP_FUNC(0052DC70) { decomp::BroLvl_kasspass_UninitFillN(ctx); }
DECOMP_FUNC(0052DD70) { decomp::BroLvl_kasspass_DynArray_Clear(ctx); }
DECOMP_FUNC(0052DDA0) { decomp::PtrVector_Erase_KASSPASS(ctx); }
DECOMP_FUNC(0052DDE0) { decomp::std_list_BuyNodeEntArray_KASSPASS(ctx); }
DECOMP_FUNC(0052DE80) { decomp::std_list_Clear_KASSPASS_52DE80(ctx); }
DECOMP_FUNC(0052DEC0) { decomp::std_list_BuyNodeEntArray_KASSPASS_52DEC0(ctx); }
DECOMP_FUNC(0052DFD0) { decomp::HashMap_Dtor_KASSPASS(ctx); }
DECOMP_FUNC(0052E040) { decomp::std_list_IncSize_KASSPASS(ctx); }
DECOMP_FUNC(0052E330) { decomp::std_list_IncSize_KASSPASS_52E330(ctx); }
DECOMP_FUNC(0052E620) { decomp::std_list_IncSize_KASSPASS_52E620(ctx); }
DECOMP_FUNC(0052E6C0) { decomp::BroLvl_kasspass_StringList_Erase_52E6C0(ctx); }
DECOMP_FUNC(0052E710) { decomp::std_vector_Buy4_KASSPASS(ctx); }
DECOMP_FUNC(0052E780) { decomp::WordVector_Resize_KASSPASS(ctx); }
DECOMP_FUNC(0052E7F0) { decomp::WordVector_Resize_KASSPASS_52E7F0(ctx); }
DECOMP_FUNC(0052E860) { decomp::std_vector_ConstructN4_KASSPASS(ctx); }
DECOMP_FUNC(0052E8E0) { decomp::std_vector_ConstructN4_KASSPASS_52E8E0(ctx); }
DECOMP_FUNC(0052EAC0) { decomp::HashMap_Dtor_KASSPASS_52EAC0(ctx); }
DECOMP_FUNC(0052EB30) { decomp::HashMap_Ctor_KASSPASS(ctx); }
DECOMP_FUNC(0052ECC0) { decomp::HashMap_Ctor_KASSPASS_52ECC0(ctx); }
DECOMP_FUNC(0052ED40) { decomp::HashMap_Ctor_KASSPASS_52ED40(ctx); }
DECOMP_FUNC(0052EED0) { decomp::HashMap_CopyCtor_KASSPASS(ctx); }
DECOMP_FUNC(0052F630) { decomp::HashMap_CopyCtor_KASSPASS_52F630(ctx); }
DECOMP_FUNC(0052F760) { decomp::EntArrayMap_Index_KASSPASS(ctx); }
DECOMP_FUNC(0052F830) { decomp::EntArrayMap_Index_KASSPASS_52F830(ctx); }
DECOMP_FUNC(0052FBC0) { decomp::AeThreadFunctor_KASSPASS_DeletingDtor_52FBC0(ctx); }
DECOMP_FUNC(0052FDB0) { decomp::std_list_BuyNodeHashMap_KASSPASS_52FDB0(ctx); }
DECOMP_FUNC(00530090) { decomp::HashMap_Index_KASSPASS_530090(ctx); }
DECOMP_FUNC(00530160) { decomp::StaticHashMap_921DD4_CreateOrDestroy_KASSPASS(ctx); }
DECOMP_FUNC(00530210) { decomp::StaticHashMap_921DD8_CreateOrDestroy_KASSPASS(ctx); }
DECOMP_FUNC(005302C0) { decomp::StaticHashMap_921DDC_CreateOrDestroy_KASSPASS(ctx); }
DECOMP_FUNC(00530370) { decomp::StaticHashMap_921DE0_CreateOrDestroy_KASSPASS(ctx); }
DECOMP_FUNC(00530420) { decomp::StaticHashMap_921DE4_CreateOrDestroy_KASSPASS(ctx); }
DECOMP_FUNC(005304D0) { decomp::StaticHashMap_921DE8_CreateOrDestroy_KASSPASS(ctx); }
DECOMP_FUNC(00530580) { decomp::StaticHashMap_921DEC_CreateOrDestroy_KASSPASS(ctx); }
DECOMP_FUNC(00530630) { decomp::StaticHashMap_921DF0_CreateOrDestroy_KASSPASS(ctx); }
DECOMP_FUNC(005306E0) { decomp::StaticHashMap_00921DD4_SetString_KASSPASS(ctx); }
DECOMP_FUNC(005307A0) { decomp::StaticHashMap_00921DD4_Get_KASSPASS(ctx); }
DECOMP_FUNC(00530840) { decomp::BroLvl_kasspass_VarsA_Set(ctx); }
DECOMP_FUNC(00530880) { decomp::BroLvl_kasspass_VarsA_Get(ctx); }
DECOMP_FUNC(005308B0) { decomp::BroLvl_kasspass_VarsB_SetFloat(ctx); }
DECOMP_FUNC(00530900) { decomp::BroLvl_kasspass_VarsB_GetFloat(ctx); }
DECOMP_FUNC(00530930) { decomp::BroLvl_kasspass_VarsA_Set_530930(ctx); }
DECOMP_FUNC(00530970) { decomp::BroLvl_kasspass_VarsC_Get(ctx); }
DECOMP_FUNC(005309A0) { decomp::StaticHashMap_00921DE4_SetString_KASSPASS(ctx); }
DECOMP_FUNC(00530A60) { decomp::StaticHashMap_00921DE4_Get_KASSPASS(ctx); }
DECOMP_FUNC(00530B00) { decomp::BroLvl_kasspass_VarsA_Set_530B00(ctx); }
DECOMP_FUNC(00530B40) { decomp::BroLvl_kasspass_VarsA_Get_530B40(ctx); }
DECOMP_FUNC(00530B70) { decomp::BroLvl_kasspass_VarsB_SetFloat_530B70(ctx); }
DECOMP_FUNC(00530BC0) { decomp::BroLvl_kasspass_VarsB_GetFloat_530BC0(ctx); }
DECOMP_FUNC(00530BF0) { decomp::BroLvl_kasspass_VarsA_Set_530BF0(ctx); }
DECOMP_FUNC(00530C30) { decomp::BroLvl_kasspass_VarsC_Get_530C30(ctx); }
DECOMP_FUNC(00530C60) { decomp::StaticHashMap_921DF4_CreateOrDestroy_KASSPASS(ctx); }
DECOMP_FUNC(00530D10) { decomp::StaticHashMap_921DF8_CreateOrDestroy_KASSPASS(ctx); }
DECOMP_FUNC(00530DC0) { decomp::StaticHashMap_921DFC_CreateOrDestroy_KASSPASS(ctx); }
DECOMP_FUNC(00530E70) { decomp::StaticHashMap_921E00_CreateOrDestroy_KASSPASS(ctx); }
