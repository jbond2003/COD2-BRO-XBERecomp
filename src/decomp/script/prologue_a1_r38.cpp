// script / PROLOGUE mission section, agent 1 round 38 (pilot): small functions of the prologue level script (the
// PROLOGUE section at 0x41A220, loaded with the image), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and return
// addresses as the game. The level object is [0x921CBC]; the level's callbacks table is filled at 0x4588D0. None of
// these waits (no Scr_Wait / Scr_WaitTill / Scr_WaitOnObject in them), so each can be run twice by the checker.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_prologue_Nop_41A220 (0041A220): returns at once
void BroLvl_prologue_Nop_41A220(X86Context& c) {
    return Ret(c);  // 0041A220 ret
}

// BroLvl_prologue_EmptyThread_41A230 (0041A230): the body of a script thread functor (AeThreadFunctor1 0x7F5BA0, made at 0x449C59) that returns at once
void BroLvl_prologue_EmptyThread_41A230(X86Context& c) {
    return Ret(c);  // 0041A230 ret
}

// BroLvl_prologue_Nop_41A3B0 (0041A3B0): returns at once
void BroLvl_prologue_Nop_41A3B0(X86Context& c) {
    return Ret(c);  // 0041A3B0 ret
}

// BroLvl_prologue_Unwind_ReleaseString14 (0041A3E0): an unwind piece: the script string at [esp+0x14] released (tail jump to ScriptString_Release)
void BroLvl_prologue_Unwind_ReleaseString14(X86Context& c) {
    c.ecx = c.esp + 0x14u;  // 0041A3E0 lea ecx, [esp+0x14]
    return Jump(c, 0x0011D640);  // 0041A3E4 jmp 0x0011D640
}

// BroLvl_prologue_Unwind_ReleaseStringC (0041A470): an unwind piece: the script string at [esp+0xC] released (tail jump to ScriptString_Release)
void BroLvl_prologue_Unwind_ReleaseStringC(X86Context& c) {
    c.ecx = c.esp + 0xCu;  // 0041A470 lea ecx, [esp+0x0C]
    return Jump(c, 0x0011D640);  // 0041A474 jmp 0x0011D640
}

// BroLvl_prologue_Iface4AC_Level894 (0041AB00): the level object's handle at +0x894 passed to the script interface's 0x9224AC; returns what that returns
void BroLvl_prologue_Iface4AC_Level894(X86Context& c) {
    c.eax = R32(0x921CBCu);  // 0041AB00 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x894u);  // 0041AB05 mov ecx, [eax+0x894]
    Push(c, c.ecx);  // 0041AB0B push ecx
    CallAt(c, R32(0x9224ACu), 0x0041AB12);  // 0041AB0C call [0x009224AC]
    c.ecx = Pop(c);  // 0041AB12 pop ecx
    return Ret(c);  // 0041AB13 ret
}

// BroLvl_prologue_Iface4A8_Level894 (0041AB20): the level object's handle at +0x894 passed to the script interface's 0x9224A8; returns what that returns
void BroLvl_prologue_Iface4A8_Level894(X86Context& c) {
    c.eax = R32(0x921CBCu);  // 0041AB20 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x894u);  // 0041AB25 mov ecx, [eax+0x894]
    Push(c, c.ecx);  // 0041AB2B push ecx
    CallAt(c, R32(0x9224A8u), 0x0041AB32);  // 0041AB2C call [0x009224A8]
    c.ecx = Pop(c);  // 0041AB32 pop ecx
    return Ret(c);  // 0041AB33 ret
}

// BroLvl_prologue_ReplaceWithScriptModel894 (0041AB40): (result, a) BroScr_ReplaceWithScriptModel (0x134100) with (result, a, the level object's handle at +0x894); returns result
void BroLvl_prologue_ReplaceWithScriptModel894(X86Context& c) {
    c.eax = R32(0x921CBCu);  // 0041AB40 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x894u);  // 0041AB45 mov ecx, [eax+0x894]
    c.edx = R32(c.esp + 0x8u);  // 0041AB4B mov edx, [esp+0x08]
    Push(c, c.esi);  // 0041AB4F push esi
    c.esi = R32(c.esp + 0x8u);  // 0041AB50 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 0041AB54 push ecx
    Push(c, c.ecx);  // 0041AB55 push ecx
    c.eax = c.esp;  // 0041AB56 mov eax, esp
    Push(c, c.esi);  // 0041AB58 push esi
    W32(c.eax, c.edx);  // 0041AB59 mov [eax], edx
    CallAt(c, 0x00134100, 0x0041AB60);  // 0041AB5B call 0x00134100
    c.esp = c.esp + 0xCu;  // 0041AB60 add esp, 0x0C
    c.eax = c.esi;  // 0041AB63 mov eax, esi
    c.esi = Pop(c);  // 0041AB65 pop esi
    return Ret(c);  // 0041AB66 ret
}

// BroLvl_prologue_LevelApi_BothTrue (0041B890): the level callback at +0x5C: BroScr_ReturnTrue_2 (0x124BD0) called twice, al 1 when the second answers true (its low byte not 0), else 0
void BroLvl_prologue_LevelApi_BothTrue(X86Context& c) {
    CallAt(c, 0x00124BD0, 0x0041B895);  // 0041B890 call 0x00124BD0
    CallAt(c, 0x00124BD0, 0x0041B89A);  // 0041B895 call 0x00124BD0
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 0041B89A test al, al / 0041B89C setnz al
    return Ret(c);  // 0041B89F ret
}

// BroLvl_prologue_LevelApi_AnimHandle (0041B9B0): the level callback at +0x58: (a, hi, b, lo) LevelScript_prologue_AnimHandle_GetSet (0x41B800) with (a, b, 0, hi << 16 + lo); returns what that returns
void BroLvl_prologue_LevelApi_AnimHandle(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0041B9B0 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x10u);  // 0041B9B4 mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 0041B9B8 mov ecx, [esp+0x0C]
    c.eax = c.eax << 16u;  // 0041B9BC shl eax, 0x10
    c.eax = c.eax + c.edx;  // 0041B9BF add eax, edx
    c.edx = R32(c.esp + 0x4u);  // 0041B9C1 mov edx, [esp+0x04]
    Push(c, c.eax);  // 0041B9C5 push eax
    Push(c, 0x0u);  // 0041B9C6 push 0x00
    Push(c, c.ecx);  // 0041B9C8 push ecx
    Push(c, c.edx);  // 0041B9C9 push edx
    CallAt(c, 0x0041B800, 0x0041B9CF);  // 0041B9CA call 0x0041B800
    c.esp = c.esp + 0x10u;  // 0041B9CF add esp, 0x10
    return Ret(c);  // 0041B9D2 ret
}

// BroLvl_prologue_GetEntKey555635D6 (00422AF0): (ent) the value of key 0x555635D6 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0)
void BroLvl_prologue_GetEntKey555635D6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00422AF0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00422AF4 push eax
    CallAt(c, 0x0011DB20, 0x00422AFA);  // 00422AF5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00422AFA add esp, 0x04
    if (c.eax == 0) {  // 00422AFD test eax, eax / 00422AFF jnz 0x00422B06
        c.eax = 0x922E94u;  // 00422B01 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 00422B06 push 0x555635D6
    c.ecx = c.eax;  // 00422B0B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00422B12);  // 00422B0D call 0x00458DA0
    return Ret(c);  // 00422B12 ret
}

// BroLvl_prologue_InitEntKey714CEA67 (00422B60): (ent) key 0x714CEA67 of the entity's script object (the empty table 0x922E94 when it has none) set to -1 (ScriptKeyTable_Set) when ScriptKeyTable_Find does not have it
void BroLvl_prologue_InitEntKey714CEA67(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00422B60 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00422B64 push esi
    Push(c, c.eax);  // 00422B65 push eax
    CallAt(c, 0x0011DB20, 0x00422B6B);  // 00422B66 call 0x0011DB20
    c.esi = c.eax;  // 00422B6B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00422B6D add esp, 0x04
    if (c.esi == 0) {  // 00422B70 test esi, esi / 00422B72 jnz 0x00422B79
        c.esi = 0x922E94u;  // 00422B74 mov esi, 0x922E94
    }
    Push(c, 0x714CEA67u);  // 00422B79 push 0x714CEA67
    c.ecx = c.esi;  // 00422B7E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00422B85);  // 00422B80 call 0x0011DB70
    if (c.eax == 0) {  // 00422B85 test eax, eax / 00422B87 jnz 0x00422B97
        Push(c, 0xFFFFFFFFu);  // 00422B89 push 0xFFFFFFFF
        Push(c, 0x714CEA67u);  // 00422B8B push 0x714CEA67
        c.ecx = c.esi;  // 00422B90 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00422B97);  // 00422B92 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00422B97 pop esi
    return Ret(c);  // 00422B98 ret
}

// BroLvl_prologue_FreeSecondArg (00431E20): (a, p) p given back to the script heap (Scr_Free) when not 0
void BroLvl_prologue_FreeSecondArg(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00431E20 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00431E24 test eax, eax / 00431E26 jz 0x00431E2F
        Push(c, c.eax);  // 00431E28 push eax
        CallAt(c, 0x002F5E10, 0x00431E2E);  // 00431E29 call 0x002F5E10
        c.ecx = Pop(c);  // 00431E2E pop ecx
    }
    return Ret(c);  // 00431E2F ret
}

// BroLvl_prologue_InitDialogue (004533A0): the level's dialogue and drone set-up in turn: InitDialogueMisc, InitDialogueBloomfield, InitDialogueKelly, 0x44F4B0, 0x44F5D0, SetupDrones, then a tail jump to 0x44FC20
void BroLvl_prologue_InitDialogue(X86Context& c) {
    CallAt(c, 0x0044ED20, 0x004533A5);  // 004533A0 call 0x0044ED20
    CallAt(c, 0x0044EDF0, 0x004533AA);  // 004533A5 call 0x0044EDF0
    CallAt(c, 0x0044F1E0, 0x004533AF);  // 004533AA call 0x0044F1E0
    CallAt(c, 0x0044F4B0, 0x004533B4);  // 004533AF call 0x0044F4B0
    CallAt(c, 0x0044F5D0, 0x004533B9);  // 004533B4 call 0x0044F5D0
    CallAt(c, 0x0044F690, 0x004533BE);  // 004533B9 call 0x0044F690
    return Jump(c, 0x0044FC20);  // 004533BE jmp 0x0044FC20
}

// BroLvl_prologue_ReleaseString20 (00458CC0): (ecx object) the script string at +0x20 released (tail jump to ScriptString_Release)
void BroLvl_prologue_ReleaseString20(X86Context& c) {
    c.ecx = c.ecx + 0x20u;  // 00458CC0 add ecx, 0x20
    return Jump(c, 0x0011D640);  // 00458CC3 jmp 0x0011D640
}

// BroLvl_prologue_KeyTable_SetFromPtr (00458E10): (ecx table; key, pointer to the value) the value read through the pointer put in place of it, then a tail jump to ScriptKeyTable_Set (key, value)
void BroLvl_prologue_KeyTable_SetFromPtr(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00458E10 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 00458E14 mov eax, [eax]
    W32(c.esp + 0x8u, c.eax);  // 00458E16 mov [esp+0x08], eax
    return Jump(c, 0x0011EA10);  // 00458E1A jmp 0x0011EA10
}

// BroLvl_prologue_ByteToInt (00458E20): (b) the low byte of b, zero-extended, in eax (through a zeroed stack word); ecx kept
void BroLvl_prologue_ByteToInt(X86Context& c) {
    Push(c, c.ecx);  // 00458E20 push ecx
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));  // 00458E21 mov al, byte ptr [esp+0x08]
    W32(c.esp, 0x0u);  // 00458E25 mov dword ptr [esp], 0x00
    W8(c.esp, uint8_t((c.eax & 0xFF)));  // 00458E2C mov byte ptr [esp], al
    c.eax = R32(c.esp);  // 00458E2F mov eax, [esp]
    c.ecx = Pop(c);  // 00458E32 pop ecx
    return Ret(c);  // 00458E33 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041A220) { decomp::BroLvl_prologue_Nop_41A220(ctx); }
DECOMP_FUNC(0041A230) { decomp::BroLvl_prologue_EmptyThread_41A230(ctx); }
DECOMP_FUNC(0041A3B0) { decomp::BroLvl_prologue_Nop_41A3B0(ctx); }
DECOMP_FUNC(0041A3E0) { decomp::BroLvl_prologue_Unwind_ReleaseString14(ctx); }
DECOMP_FUNC(0041A470) { decomp::BroLvl_prologue_Unwind_ReleaseStringC(ctx); }
DECOMP_FUNC(0041AB00) { decomp::BroLvl_prologue_Iface4AC_Level894(ctx); }
DECOMP_FUNC(0041AB20) { decomp::BroLvl_prologue_Iface4A8_Level894(ctx); }
DECOMP_FUNC(0041AB40) { decomp::BroLvl_prologue_ReplaceWithScriptModel894(ctx); }
DECOMP_FUNC(0041B890) { decomp::BroLvl_prologue_LevelApi_BothTrue(ctx); }
DECOMP_FUNC(0041B9B0) { decomp::BroLvl_prologue_LevelApi_AnimHandle(ctx); }
DECOMP_FUNC(00422AF0) { decomp::BroLvl_prologue_GetEntKey555635D6(ctx); }
DECOMP_FUNC(00422B60) { decomp::BroLvl_prologue_InitEntKey714CEA67(ctx); }
DECOMP_FUNC(00431E20) { decomp::BroLvl_prologue_FreeSecondArg(ctx); }
DECOMP_FUNC(004533A0) { decomp::BroLvl_prologue_InitDialogue(ctx); }
DECOMP_FUNC(00458CC0) { decomp::BroLvl_prologue_ReleaseString20(ctx); }
DECOMP_FUNC(00458E10) { decomp::BroLvl_prologue_KeyTable_SetFromPtr(ctx); }
DECOMP_FUNC(00458E20) { decomp::BroLvl_prologue_ByteToInt(ctx); }
