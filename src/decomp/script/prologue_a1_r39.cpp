// script / PROLOGUE mission section, agent 1 round 39: small functions of the prologue level script that never
// wait (no path to Scr_Wait, Scr_WaitFrames, Scr_WaitTill, Scr_WaitOnObject or the suspend slots), drafted by
// tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the instruction it
// comes from): the same registers, pushes and return addresses as the game. Empty entries, unwind pieces, the level's
// callbacks and variable accessors, the section's own copies of the dynamic array, hash map and value-type helpers.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_prologue_Nop_41A240 (0041A240): returns at once
void BroLvl_prologue_Nop_41A240(X86Context& c) {
    return Ret(c);  // 0041A240 ret
}

// BroLvl_prologue_Nop_41A250 (0041A250): returns at once
void BroLvl_prologue_Nop_41A250(X86Context& c) {
    return Ret(c);  // 0041A250 ret
}

// BroLvl_prologue_EmptyCallback_41A260 (0041A260): a callback passed to 0x45B670 by the level script (at 0x4255FF) that returns at once
void BroLvl_prologue_EmptyCallback_41A260(X86Context& c) {
    return Ret(c);  // 0041A260 ret
}

// BroLvl_prologue_Nop_41A2C0 (0041A2C0): returns at once
void BroLvl_prologue_Nop_41A2C0(X86Context& c) {
    return Ret(c);  // 0041A2C0 ret
}

// BroLvl_prologue_Nop_41A2D0 (0041A2D0): returns at once
void BroLvl_prologue_Nop_41A2D0(X86Context& c) {
    return Ret(c);  // 0041A2D0 ret
}

// BroLvl_prologue_Nop_41A3C0 (0041A3C0): returns at once
void BroLvl_prologue_Nop_41A3C0(X86Context& c) {
    return Ret(c);  // 0041A3C0 ret
}

// BroLvl_prologue_Nop_41A3D0 (0041A3D0): returns at once
void BroLvl_prologue_Nop_41A3D0(X86Context& c) {
    return Ret(c);  // 0041A3D0 ret
}

// BroLvl_prologue_Unwind_ReleaseString14_41A3F0 (0041A3F0): an unwind piece: the script string at [esp+0x14] released (tail jump to ScriptString_Release)
void BroLvl_prologue_Unwind_ReleaseString14_41A3F0(X86Context& c) {
    c.ecx = c.esp + 0x14u;  // 0041A3F0 lea ecx, [esp+0x14]
    return Jump(c, 0x0011D640);  // 0041A3F4 jmp 0x0011D640
}

// BroLvl_prologue_Unwind_ReleaseString14_41A400 (0041A400): an unwind piece: the script string at [esp+0x14] released (tail jump to ScriptString_Release)
void BroLvl_prologue_Unwind_ReleaseString14_41A400(X86Context& c) {
    c.ecx = c.esp + 0x14u;  // 0041A400 lea ecx, [esp+0x14]
    return Jump(c, 0x0011D640);  // 0041A404 jmp 0x0011D640
}

// BroLvl_prologue_Nop_41A410 (0041A410): returns at once
void BroLvl_prologue_Nop_41A410(X86Context& c) {
    return Ret(c);  // 0041A410 ret
}

// BroLvl_prologue_Nop_41A420 (0041A420): returns at once
void BroLvl_prologue_Nop_41A420(X86Context& c) {
    return Ret(c);  // 0041A420 ret
}

// BroLvl_prologue_Nop_41A430 (0041A430): returns at once
void BroLvl_prologue_Nop_41A430(X86Context& c) {
    return Ret(c);  // 0041A430 ret
}

// BroLvl_prologue_Nop_41A440 (0041A440): returns at once
void BroLvl_prologue_Nop_41A440(X86Context& c) {
    return Ret(c);  // 0041A440 ret
}

// BroLvl_prologue_Nop_41A450 (0041A450): returns at once
void BroLvl_prologue_Nop_41A450(X86Context& c) {
    return Ret(c);  // 0041A450 ret
}

// BroLvl_prologue_Nop_41A460 (0041A460): returns at once
void BroLvl_prologue_Nop_41A460(X86Context& c) {
    return Ret(c);  // 0041A460 ret
}

// BroLvl_prologue_Unwind_ReleaseStringC_41A480 (0041A480): an unwind piece: the script string at [esp+0xC] released (tail jump to ScriptString_Release)
void BroLvl_prologue_Unwind_ReleaseStringC_41A480(X86Context& c) {
    c.ecx = c.esp + 0xCu;  // 0041A480 lea ecx, [esp+0x0C]
    return Jump(c, 0x0011D640);  // 0041A484 jmp 0x0011D640
}

// BroLvl_prologue_Unwind_ReleaseStringC_41A490 (0041A490): an unwind piece: the script string at [esp+0xC] released (tail jump to ScriptString_Release)
void BroLvl_prologue_Unwind_ReleaseStringC_41A490(X86Context& c) {
    c.ecx = c.esp + 0xCu;  // 0041A490 lea ecx, [esp+0x0C]
    return Jump(c, 0x0011D640);  // 0041A494 jmp 0x0011D640
}

// BroLvl_prologue_Unwind_ReleaseString8_41A4A0 (0041A4A0): an unwind piece: the script string at [esp+0x8] released (tail jump to ScriptString_Release)
void BroLvl_prologue_Unwind_ReleaseString8_41A4A0(X86Context& c) {
    c.ecx = c.esp + 0x8u;  // 0041A4A0 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 0041A4A4 jmp 0x0011D640
}

// BroLvl_prologue_Nop_41A4B0 (0041A4B0): returns at once
void BroLvl_prologue_Nop_41A4B0(X86Context& c) {
    return Ret(c);  // 0041A4B0 ret
}

// BroLvl_prologue_Unwind_ReleaseString14_41A4C0 (0041A4C0): an unwind piece: the script string at [esp+0x14] released (tail jump to ScriptString_Release)
void BroLvl_prologue_Unwind_ReleaseString14_41A4C0(X86Context& c) {
    c.ecx = c.esp + 0x14u;  // 0041A4C0 lea ecx, [esp+0x14]
    return Jump(c, 0x0011D640);  // 0041A4C4 jmp 0x0011D640
}

// BroLvl_prologue_Unwind_ReleaseString14_41A4D0 (0041A4D0): an unwind piece: the script string at [esp+0x14] released (tail jump to ScriptString_Release)
void BroLvl_prologue_Unwind_ReleaseString14_41A4D0(X86Context& c) {
    c.ecx = c.esp + 0x14u;  // 0041A4D0 lea ecx, [esp+0x14]
    return Jump(c, 0x0011D640);  // 0041A4D4 jmp 0x0011D640
}

// BroLvl_prologue_Unwind_ReleaseString14_41A4E0 (0041A4E0): an unwind piece: the script string at [esp+0x14] released (tail jump to ScriptString_Release)
void BroLvl_prologue_Unwind_ReleaseString14_41A4E0(X86Context& c) {
    c.ecx = c.esp + 0x14u;  // 0041A4E0 lea ecx, [esp+0x14]
    return Jump(c, 0x0011D640);  // 0041A4E4 jmp 0x0011D640
}

// BroLvl_prologue_Unwind_ReleaseString14_41A4F0 (0041A4F0): an unwind piece: the script string at [esp+0x14] released (tail jump to ScriptString_Release)
void BroLvl_prologue_Unwind_ReleaseString14_41A4F0(X86Context& c) {
    c.ecx = c.esp + 0x14u;  // 0041A4F0 lea ecx, [esp+0x14]
    return Jump(c, 0x0011D640);  // 0041A4F4 jmp 0x0011D640
}

// BroLvl_prologue_Unwind_ReleaseString14_41A500 (0041A500): an unwind piece: the script string at [esp+0x14] released (tail jump to ScriptString_Release)
void BroLvl_prologue_Unwind_ReleaseString14_41A500(X86Context& c) {
    c.ecx = c.esp + 0x14u;  // 0041A500 lea ecx, [esp+0x14]
    return Jump(c, 0x0011D640);  // 0041A504 jmp 0x0011D640
}

// BroLvl_prologue_Nop_41A510 (0041A510): returns at once
void BroLvl_prologue_Nop_41A510(X86Context& c) {
    return Ret(c);  // 0041A510 ret
}

// BroLvl_prologue_Nop_41A520 (0041A520): returns at once
void BroLvl_prologue_Nop_41A520(X86Context& c) {
    return Ret(c);  // 0041A520 ret
}

// BroLvl_prologue_Nop_41A530 (0041A530): returns at once
void BroLvl_prologue_Nop_41A530(X86Context& c) {
    return Ret(c);  // 0041A530 ret
}

// BroLvl_prologue_Nop_41A540 (0041A540): returns at once
void BroLvl_prologue_Nop_41A540(X86Context& c) {
    return Ret(c);  // 0041A540 ret
}

// BroLvl_prologue_Nop_41A550 (0041A550): returns at once
void BroLvl_prologue_Nop_41A550(X86Context& c) {
    return Ret(c);  // 0041A550 ret
}

// BroLvl_prologue_Nop_41A560 (0041A560): returns at once
void BroLvl_prologue_Nop_41A560(X86Context& c) {
    return Ret(c);  // 0041A560 ret
}

// BroLvl_prologue_Nop_41A6D0 (0041A6D0): returns at once
void BroLvl_prologue_Nop_41A6D0(X86Context& c) {
    return Ret(c);  // 0041A6D0 ret
}

// BroLvl_prologue_Nop_41A6E0 (0041A6E0): returns at once
void BroLvl_prologue_Nop_41A6E0(X86Context& c) {
    return Ret(c);  // 0041A6E0 ret
}

// BroLvl_prologue_Nop_41A6F0 (0041A6F0): returns at once
void BroLvl_prologue_Nop_41A6F0(X86Context& c) {
    return Ret(c);  // 0041A6F0 ret
}

// BroLvl_prologue_Nop_41A760 (0041A760): returns at once
void BroLvl_prologue_Nop_41A760(X86Context& c) {
    return Ret(c);  // 0041A760 ret
}

// BroLvl_prologue_Nop_41A770 (0041A770): returns at once
void BroLvl_prologue_Nop_41A770(X86Context& c) {
    return Ret(c);  // 0041A770 ret
}

// BroLvl_prologue_EmptyThread_41A780 (0041A780): the body of a script thread functor (method pointer at +4) that returns at once
void BroLvl_prologue_EmptyThread_41A780(X86Context& c) {
    return Ret(c);  // 0041A780 ret
}

// BroLvl_prologue_Nop_41A790 (0041A790): returns at once
void BroLvl_prologue_Nop_41A790(X86Context& c) {
    return Ret(c);  // 0041A790 ret
}

// BroLvl_prologue_Nop_41A7A0 (0041A7A0): returns at once
void BroLvl_prologue_Nop_41A7A0(X86Context& c) {
    return Ret(c);  // 0041A7A0 ret
}

// BroLvl_prologue_Nop_41A9E0 (0041A9E0): returns at once
void BroLvl_prologue_Nop_41A9E0(X86Context& c) {
    return Ret(c);  // 0041A9E0 ret
}

// BroLvl_prologue_Nop_41A9F0 (0041A9F0): returns at once
void BroLvl_prologue_Nop_41A9F0(X86Context& c) {
    return Ret(c);  // 0041A9F0 ret
}

// BroLvl_prologue_LevelApi_Empty74 (0041B7F0): the level callback at +0x74: a tail jump to BroScr_EmptyFunc_77 (0x124AA0)
void BroLvl_prologue_LevelApi_Empty74(X86Context& c) {
    return Jump(c, 0x00124AA0);  // 0041B7F0 jmp 0x00124AA0
}

// BroLvl_prologue_LevelApi_False70 (0041B880): the level callback at +0x70: a tail jump to BroScr_ReturnFalse (0x124BC0)
void BroLvl_prologue_LevelApi_False70(X86Context& c) {
    return Jump(c, 0x00124BC0);  // 0041B880 jmp 0x00124BC0
}

// BroLvl_prologue_LevelApi_Nop68 (0041B9E0): the level callback at +0x68: returns at once
void BroLvl_prologue_LevelApi_Nop68(X86Context& c) {
    return Ret(c);  // 0041B9E0 ret
}

// BroLvl_prologue_LevelApi_Nop64 (0041B9F0): the level callback at +0x64: returns at once
void BroLvl_prologue_LevelApi_Nop64(X86Context& c) {
    return Ret(c);  // 0041B9F0 ret
}

// BroLvl_prologue_LevelApi_Nop88 (0041BA50): the level callback at +0x88: returns at once
void BroLvl_prologue_LevelApi_Nop88(X86Context& c) {
    return Ret(c);  // 0041BA50 ret
}

// BroLvl_prologue_InitEntKey434381BD (00422C00): (ent) key 0x434381BD of the entity's script object (the empty table 0x922E94 when it has none) set to -1 (ScriptKeyTable_Set) when ScriptKeyTable_Find does not have it
void BroLvl_prologue_InitEntKey434381BD(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00422C00 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00422C04 push esi
    Push(c, c.eax);  // 00422C05 push eax
    CallAt(c, 0x0011DB20, 0x00422C0B);  // 00422C06 call 0x0011DB20
    c.esi = c.eax;  // 00422C0B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00422C0D add esp, 0x04
    if (c.esi == 0) {  // 00422C12 jnz 0x00422C19
        c.esi = 0x922E94u;  // 00422C14 mov esi, 0x922E94
    }
    Push(c, 0x434381BDu);  // 00422C19 push 0x434381BD
    c.ecx = c.esi;  // 00422C1E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00422C25);  // 00422C20 call 0x0011DB70
    if (c.eax == 0) {  // 00422C27 jnz 0x00422C37
        Push(c, 0xFFFFFFFFu);  // 00422C29 push 0xFFFFFFFF
        Push(c, 0x434381BDu);  // 00422C2B push 0x434381BD
        c.ecx = c.esi;  // 00422C30 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00422C37);  // 00422C32 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00422C37 pop esi
    return Ret(c);  // 00422C38 ret
}

// BroLvl_prologue_InitEntKeyFD2768EA (00422E50): (ent) key 0xFD2768EA of the entity's script object (the empty table 0x922E94 when it has none) set to -1 (ScriptKeyTable_Set) when ScriptKeyTable_Find does not have it
void BroLvl_prologue_InitEntKeyFD2768EA(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00422E50 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00422E54 push esi
    Push(c, c.eax);  // 00422E55 push eax
    CallAt(c, 0x0011DB20, 0x00422E5B);  // 00422E56 call 0x0011DB20
    c.esi = c.eax;  // 00422E5B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00422E5D add esp, 0x04
    if (c.esi == 0) {  // 00422E62 jnz 0x00422E69
        c.esi = 0x922E94u;  // 00422E64 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00422E69 push 0xFD2768EA
    c.ecx = c.esi;  // 00422E6E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00422E75);  // 00422E70 call 0x0011DB70
    if (c.eax == 0) {  // 00422E77 jnz 0x00422E87
        Push(c, 0xFFFFFFFFu);  // 00422E79 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 00422E7B push 0xFD2768EA
        c.ecx = c.esi;  // 00422E80 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00422E87);  // 00422E82 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00422E87 pop esi
    return Ret(c);  // 00422E88 ret
}

// BroLvl_prologue_GetEntKey78250ED9 (00432CD0): (ent) key 0x78250ED9 of the entity's script object (the empty table 0x922E94 when it has none) read by 0x45CC20; returns what that returns
void BroLvl_prologue_GetEntKey78250ED9(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00432CD0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00432CD4 push eax
    CallAt(c, 0x0011DB20, 0x00432CDA);  // 00432CD5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00432CDA add esp, 0x04
    if (c.eax == 0) {  // 00432CDF jnz 0x00432CE6
        c.eax = 0x922E94u;  // 00432CE1 mov eax, 0x922E94
    }
    Push(c, 0x78250ED9u);  // 00432CE6 push 0x78250ED9
    c.ecx = c.eax;  // 00432CEB mov ecx, eax
    CallAt(c, 0x0045CC20, 0x00432CF2);  // 00432CED call 0x0045CC20
    return Ret(c);  // 00432CF2 ret
}

// BroLvl_prologue_GetEntArrayFE9BB316 (00432D00): (ent) the array under key 0xFE9BB316 of the entity's script object (the empty table 0x922E94 when it has none), from ScriptKeyTable_GetArray
void BroLvl_prologue_GetEntArrayFE9BB316(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00432D00 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00432D04 push eax
    CallAt(c, 0x0011DB20, 0x00432D0A);  // 00432D05 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00432D0A add esp, 0x04
    if (c.eax == 0) {  // 00432D0F jnz 0x00432D16
        c.eax = 0x922E94u;  // 00432D11 mov eax, 0x922E94
    }
    Push(c, 0xFE9BB316u);  // 00432D16 push 0xFE9BB316
    c.ecx = c.eax;  // 00432D1B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00432D22);  // 00432D1D call 0x0045CD50
    return Ret(c);  // 00432D22 ret
}

// BroLvl_prologue_PushEntArrayFE9BB316 (0043D320): (ent, value) value added at the end (DynArray_PushBack, from its stack slot) of the array under key 0xFE9BB316 of the entity's script object (the empty table 0x922E94 when it has none)
void BroLvl_prologue_PushEntArrayFE9BB316(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0043D320 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0043D324 push eax
    CallAt(c, 0x0011DB20, 0x0043D32A);  // 0043D325 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0043D32A add esp, 0x04
    if (c.eax == 0) {  // 0043D32F jnz 0x0043D336
        c.eax = 0x922E94u;  // 0043D331 mov eax, 0x922E94
    }
    Push(c, 0xFE9BB316u);  // 0043D336 push 0xFE9BB316
    c.ecx = c.eax;  // 0043D33B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0043D342);  // 0043D33D call 0x0045CD50
    c.ecx = c.esp + 0x8u;  // 0043D342 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0043D346 push ecx
    c.ecx = c.eax;  // 0043D347 mov ecx, eax
    CallAt(c, 0x00015B50, 0x0043D34E);  // 0043D349 call 0x00015B50
    return Ret(c);  // 0043D34E ret
}

// BroLvl_prologue_SwapLodModelDefault (00441860): (a, b) BroLvl_prologue_SwapLodModel (0x43D730) with (a, b, the word at 0x922EB4)
void BroLvl_prologue_SwapLodModelDefault(X86Context& c) {
    c.eax = R32(0x922EB4u);  // 00441860 mov eax, [0x00922EB4]
    c.ecx = R32(c.esp + 0x8u);  // 00441865 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 00441869 mov edx, [esp+0x04]
    Push(c, c.eax);  // 0044186D push eax
    Push(c, c.ecx);  // 0044186E push ecx
    Push(c, c.ecx);  // 0044186F push ecx
    c.eax = c.esp;  // 00441870 mov eax, esp
    W32(c.eax, c.edx);  // 00441872 mov [eax], edx
    CallAt(c, 0x0043D730, 0x00441879);  // 00441874 call 0x0043D730
    c.esp = c.esp + 0xCu;  // 00441879 add esp, 0x0C
    return Ret(c);  // 0044187C ret
}

// BroLvl_prologue_DistantFlakFxOnLevel (00448F80): BroLvl_prologue_DistantFlakFx (0x448880) with the level object's +4 word (read through address 0 when the level object is 0, as the game does)
void BroLvl_prologue_DistantFlakFxOnLevel(X86Context& c) {
    c.eax = R32(0x921CBCu);  // 00448F80 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00448F87 jz 0x00448F9A
        c.eax = c.eax + 0x4u;  // 00448F89 add eax, 0x04
        c.eax = R32(c.eax);  // 00448F8C mov eax, [eax]
        Push(c, c.ecx);  // 00448F8E push ecx
        c.ecx = c.esp;  // 00448F8F mov ecx, esp
        W32(c.ecx, c.eax);  // 00448F91 mov [ecx], eax
        CallAt(c, 0x00448880, 0x00448F98);  // 00448F93 call 0x00448880
        c.ecx = Pop(c);  // 00448F98 pop ecx
        return Ret(c);  // 00448F99 ret
    }
    c.eax = 0u;  // 00448F9A xor eax, eax
    c.eax = R32(c.eax);  // 00448F9C mov eax, [eax]
    Push(c, c.ecx);  // 00448F9E push ecx
    c.ecx = c.esp;  // 00448F9F mov ecx, esp
    W32(c.ecx, c.eax);  // 00448FA1 mov [ecx], eax
    CallAt(c, 0x00448880, 0x00448FA8);  // 00448FA3 call 0x00448880
    c.ecx = Pop(c);  // 00448FA8 pop ecx
    return Ret(c);  // 00448FA9 ret
}

// BroLvl_prologue_SetVarAccessors (004533D0): (table) the level variable accessors put in the table's slots +0x14 to +0x50 (0x464D00 to 0x465250)
void BroLvl_prologue_SetVarAccessors(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004533D0 mov eax, [esp+0x04]
    W32(c.eax + 0x14u, 0x464D00u);  // 004533D4 mov dword ptr [eax+0x14], 0x464D00
    W32(c.eax + 0x18u, 0x464DC0u);  // 004533DB mov dword ptr [eax+0x18], 0x464DC0
    W32(c.eax + 0x1Cu, 0x464E60u);  // 004533E2 mov dword ptr [eax+0x1C], 0x464E60
    W32(c.eax + 0x20u, 0x464EA0u);  // 004533E9 mov dword ptr [eax+0x20], 0x464EA0
    W32(c.eax + 0x24u, 0x464ED0u);  // 004533F0 mov dword ptr [eax+0x24], 0x464ED0
    W32(c.eax + 0x28u, 0x464F20u);  // 004533F7 mov dword ptr [eax+0x28], 0x464F20
    W32(c.eax + 0x2Cu, 0x464F50u);  // 004533FE mov dword ptr [eax+0x2C], 0x464F50
    W32(c.eax + 0x30u, 0x464F90u);  // 00453405 mov dword ptr [eax+0x30], 0x464F90
    W32(c.eax + 0x34u, 0x464FC0u);  // 0045340C mov dword ptr [eax+0x34], 0x464FC0
    W32(c.eax + 0x38u, 0x465080u);  // 00453413 mov dword ptr [eax+0x38], 0x465080
    W32(c.eax + 0x3Cu, 0x465120u);  // 0045341A mov dword ptr [eax+0x3C], 0x465120
    W32(c.eax + 0x40u, 0x465160u);  // 00453421 mov dword ptr [eax+0x40], 0x465160
    W32(c.eax + 0x44u, 0x465190u);  // 00453428 mov dword ptr [eax+0x44], 0x465190
    W32(c.eax + 0x48u, 0x4651E0u);  // 0045342F mov dword ptr [eax+0x48], 0x4651E0
    W32(c.eax + 0x4Cu, 0x465210u);  // 00453436 mov dword ptr [eax+0x4C], 0x465210
    W32(c.eax + 0x50u, 0x465250u);  // 0045343D mov dword ptr [eax+0x50], 0x465250
    return Ret(c);  // 00453444 ret
}

// BroLvl_prologue_Value12_Clone (00458E40): (src) a 12-byte copy of src in script memory (Scr_Alloc 0xC, align 4), or 0 when none could be had
void BroLvl_prologue_Value12_Clone(X86Context& c) {
    Push(c, 0x4u);  // 00458E40 push 0x04
    Push(c, 0xCu);  // 00458E42 push 0x0C
    CallAt(c, 0x002FB3D0, 0x00458E49);  // 00458E44 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 00458E49 add esp, 0x08
    if (c.eax != 0) {  // 00458E4E jz 0x00458E69
        c.ecx = R32(c.esp + 0x4u);  // 00458E50 mov ecx, [esp+0x04]
        Push(c, c.esi);  // 00458E54 push esi
        c.esi = R32(c.ecx);  // 00458E55 mov esi, [ecx]
        c.edx = c.eax;  // 00458E57 mov edx, eax
        W32(c.edx, c.esi);  // 00458E59 mov [edx], esi
        c.esi = R32(c.ecx + 0x4u);  // 00458E5B mov esi, [ecx+0x04]
        W32(c.edx + 0x4u, c.esi);  // 00458E5E mov [edx+0x04], esi
        c.ecx = R32(c.ecx + 0x8u);  // 00458E61 mov ecx, [ecx+0x08]
        W32(c.edx + 0x8u, c.ecx);  // 00458E64 mov [edx+0x08], ecx
        c.esi = Pop(c);  // 00458E67 pop esi
        return Ret(c);  // 00458E68 ret
    }
    c.eax = 0u;  // 00458E69 xor eax, eax
    return Ret(c);  // 00458E6B ret
}

// BroLvl_prologue_String_Clone (00458E70): (src) a script string copied from src (ScriptString_Copy) into a fresh one, which is returned (an SEH frame around it)
void BroLvl_prologue_String_Clone(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00458E70 push 0xFFFFFFFF
    Push(c, 0x33DDA1u);  // 00458E72 push 0x33DDA1
    c.eax = R32(c.fs_base);  // 00458E77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00458E7D push eax
    W32(c.fs_base, c.esp);  // 00458E7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00458E85 sub esp, 0x08
    c.eax = 0u;  // 00458E88 xor eax, eax
    c.ecx = c.esp;  // 00458E8A lea ecx, [esp]
    W32(c.esp, c.eax);  // 00458E8D mov [esp], eax
    W32(c.esp + 0x4u, c.ecx);  // 00458E90 mov [esp+0x04], ecx
    c.edx = c.esp + 0x18u;  // 00458E94 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00458E98 push edx
    W32(c.esp + 0x14u, c.eax);  // 00458E99 mov [esp+0x14], eax
    CallAt(c, 0x0011D5E0, 0x00458EA2);  // 00458E9D call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 00458EA2 mov ecx, [esp+0x08]
    c.eax = R32(c.esp);  // 00458EA6 mov eax, [esp]
    W32(c.fs_base, c.ecx);  // 00458EA9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00458EB0 add esp, 0x14
    return Ret(c);  // 00458EB3 ret
}

// BroLvl_prologue_Value_Nop (00458EC0): returns at once (a value type's empty free)
void BroLvl_prologue_Value_Nop(X86Context& c) {
    return Ret(c);  // 00458EC0 ret
}

// BroLvl_prologue_FloatBits (00458ED0): (f) the bits of the float f in eax (through a stack word); ecx kept
void BroLvl_prologue_FloatBits(X86Context& c) {
    Push(c, c.ecx);  // 00458ED0 push ecx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00458ED1 movss xmm0, dword ptr [esp+0x08]
    W32(c.esp, c.xmm[0].u[0]);  // 00458ED7 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00458EDC mov eax, [esp]
    c.ecx = Pop(c);  // 00458EDF pop ecx
    return Ret(c);  // 00458EE0 ret
}

// BroLvl_prologue_Value28_Clone (00458EF0): (src) a 0x1C-byte copy of src in script memory (Scr_Alloc 0x1C, align 4, rep movsd 7), or 0 when none could be had
void BroLvl_prologue_Value28_Clone(X86Context& c) {
    Push(c, 0x4u);  // 00458EF0 push 0x04
    Push(c, 0x1Cu);  // 00458EF2 push 0x1C
    CallAt(c, 0x002FB3D0, 0x00458EF9);  // 00458EF4 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 00458EF9 add esp, 0x08
    if (c.eax != 0) {  // 00458EFE jz 0x00458F12
        Push(c, c.esi);  // 00458F00 push esi
        c.esi = R32(c.esp + 0x8u);  // 00458F01 mov esi, [esp+0x08]
        Push(c, c.edi);  // 00458F05 push edi
        c.ecx = 0x7u;  // 00458F06 mov ecx, 0x07
        c.edi = c.eax;  // 00458F0B mov edi, eax
        x86_rep_movs(c, kernel::g_base, 4);  // 00458F0D rep movsd
        c.edi = Pop(c);  // 00458F0F pop edi
        c.esi = Pop(c);  // 00458F10 pop esi
        return Ret(c);  // 00458F11 ret
    }
    c.eax = 0u;  // 00458F12 xor eax, eax
    return Ret(c);  // 00458F14 ret
}

// BroLvl_prologue_Value_Free (00458F20): a tail jump to Scr_Free
void BroLvl_prologue_Value_Free(X86Context& c) {
    return Jump(c, 0x002F5E10);  // 00458F20 jmp 0x002F5E10
}

// BroLvl_prologue_Value_Identity (00458F30): (v) returns v
void BroLvl_prologue_Value_Identity(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00458F30 mov eax, [esp+0x04]
    return Ret(c);  // 00458F34 ret
}

// BroLvl_prologue_SetVtable7F48C4 (00458FC0): (ecx object) its vtable set to 0x7F48C4
void BroLvl_prologue_SetVtable7F48C4(X86Context& c) {
    W32(c.ecx, 0x7F48C4u);  // 00458FC0 mov dword ptr [ecx], 0x7F48C4
    return Ret(c);  // 00458FC6 ret
}

// BroLvl_prologue_ReleaseStrings4C (00458FD0): (ecx object) the script strings at +0xC and +4 released in turn (ScriptString_Release; an SEH frame with state 0 then -1)
void BroLvl_prologue_ReleaseStrings4C(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00458FD0 push 0xFFFFFFFF
    Push(c, 0x33DDBBu);  // 00458FD2 push 0x33DDBB
    c.eax = R32(c.fs_base);  // 00458FD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00458FDD push eax
    W32(c.fs_base, c.esp);  // 00458FDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00458FE5 push ecx
    Push(c, c.esi);  // 00458FE6 push esi
    c.esi = c.ecx;  // 00458FE7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00458FE9 mov [esp+0x04], esi
    c.ecx = c.esi + 0xCu;  // 00458FED lea ecx, [esi+0x0C]
    W32(c.esp + 0x10u, 0x0u);  // 00458FF0 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x00458FFD);  // 00458FF8 call 0x0011D640
    c.ecx = c.esi + 0x4u;  // 00458FFD lea ecx, [esi+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00459000 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0045900D);  // 00459008 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0045900D mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 00459011 pop esi
    W32(c.fs_base, c.ecx);  // 00459012 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00459019 add esp, 0x10
    return Ret(c);  // 0045901C ret
}

// BroLvl_prologue_ReleaseStringC (0045A370): (ecx object) the script string at +0xC released (tail jump to ScriptString_Release)
void BroLvl_prologue_ReleaseStringC(X86Context& c) {
    c.ecx = c.ecx + 0xCu;  // 0045A370 add ecx, 0x0C
    return Jump(c, 0x0011D640);  // 0045A373 jmp 0x0011D640
}

// BroLvl_prologue_ZeroTenWords (0045A4E0): (ecx object) its ten words at +0 to +0x24 set to 0, returned in eax
void BroLvl_prologue_ZeroTenWords(X86Context& c) {
    c.eax = c.ecx;  // 0045A4E0 mov eax, ecx
    W32(c.eax, 0x0u);  // 0045A4E2 mov dword ptr [eax], 0x00
    W32(c.eax + 0x4u, 0x0u);  // 0045A4E8 mov dword ptr [eax+0x04], 0x00
    c.edx = c.eax + 0x4u;  // 0045A4EF lea edx, [eax+0x04]
    W32(c.edx + 0x4u, 0x0u);  // 0045A4F2 mov dword ptr [edx+0x04], 0x00
    c.edx = c.edx + 0x4u;  // 0045A4F9 add edx, 0x04
    W32(c.edx + 0x4u, 0x0u);  // 0045A4FC mov dword ptr [edx+0x04], 0x00
    c.edx = c.edx + 0x4u;  // 0045A503 add edx, 0x04
    W32(c.edx + 0x4u, 0x0u);  // 0045A506 mov dword ptr [edx+0x04], 0x00
    c.edx = c.edx + 0x4u;  // 0045A50D add edx, 0x04
    W32(c.edx + 0x4u, 0x0u);  // 0045A510 mov dword ptr [edx+0x04], 0x00
    c.edx = c.edx + 0x4u;  // 0045A517 add edx, 0x04
    c.edx = c.edx + 0x4u;  // 0045A51A add edx, 0x04
    W32(c.edx, 0x0u);  // 0045A51D mov dword ptr [edx], 0x00
    c.edx = c.edx + 0x4u;  // 0045A523 add edx, 0x04
    W32(c.edx, 0x0u);  // 0045A526 mov dword ptr [edx], 0x00
    c.edx = c.edx + 0x4u;  // 0045A52C add edx, 0x04
    W32(c.edx, 0x0u);  // 0045A52F mov dword ptr [edx], 0x00
    W32(c.edx + 0x4u, 0x0u);  // 0045A535 mov dword ptr [edx+0x04], 0x00
    return Ret(c);  // 0045A53C ret
}

// BroLvl_prologue_ReleaseArgString (0045BC10): (s) the script string argument at [esp+4] released (tail jump to ScriptString_Release)
void BroLvl_prologue_ReleaseArgString(X86Context& c) {
    c.ecx = c.esp + 0x4u;  // 0045BC10 lea ecx, [esp+0x04]
    return Jump(c, 0x0011D640);  // 0045BC14 jmp 0x0011D640
}

// BroLvl_prologue_FreeNamedValue (0045BC80): (p) when p is not 0: its name string at +0x20 released (0x11A850, ecx p) and p given back to the script heap (Scr_Free)
void BroLvl_prologue_FreeNamedValue(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 0045BC80 mov ecx, [esp+0x04]
    ua = c.ecx;
    Push(c, c.esi);  // 0045BC86 push esi
    c.esi = c.ecx;  // 0045BC87 mov esi, ecx
    if (ua != 0) {  // 0045BC89 jz 0x0045BC99
        CallAt(c, 0x0011A850, 0x0045BC90);  // 0045BC8B call 0x0011A850
        Push(c, c.esi);  // 0045BC90 push esi
        CallAt(c, 0x002F5E10, 0x0045BC96);  // 0045BC91 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045BC96 add esp, 0x04
    }
    c.esi = Pop(c);  // 0045BC99 pop esi
    return Ret(c);  // 0045BC9A ret
}

// BroLvl_prologue_Return2 (0045BD90): returns 2
void BroLvl_prologue_Return2(X86Context& c) {
    c.eax = 0x2u;  // 0045BD90 mov eax, 0x02
    return Ret(c);  // 0045BD95 ret
}

// BroLvl_prologue_DeletingDtor7F48C4 (0045BDA0): (ecx object, flags; ret 4) its vtable set back to 0x7F48C4 (0x458FC0) and the object freed (Scr_Free) when flags bit 0 is set; returns the object
void BroLvl_prologue_DeletingDtor7F48C4(X86Context& c) {
    Push(c, c.esi);  // 0045BDA0 push esi
    c.esi = c.ecx;  // 0045BDA1 mov esi, ecx
    CallAt(c, 0x00458FC0, 0x0045BDA8);  // 0045BDA3 call 0x00458FC0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0045BDAD jz 0x0045BDB8
        Push(c, c.esi);  // 0045BDAF push esi
        CallAt(c, 0x002F5E10, 0x0045BDB5);  // 0045BDB0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045BDB5 add esp, 0x04
    }
    c.eax = c.esi;  // 0045BDB8 mov eax, esi
    c.esi = Pop(c);  // 0045BDBA pop esi
    return Ret(c, 0x4);  // 0045BDBB ret 0x04
}

// BroLvl_prologue_Dtor_String14 (0045BE00): (ecx object) the script string at +0x14 released (an SEH frame), then the vtable set to 0x7F48D4
void BroLvl_prologue_Dtor_String14(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045BE00 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 0045BE02 push 0x33E018
    c.eax = R32(c.fs_base);  // 0045BE07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045BE0D push eax
    W32(c.fs_base, c.esp);  // 0045BE0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045BE15 push ecx
    Push(c, c.esi);  // 0045BE16 push esi
    c.esi = c.ecx;  // 0045BE17 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0045BE19 mov [esp+0x04], esi
    c.ecx = c.esi + 0x14u;  // 0045BE1D lea ecx, [esi+0x14]
    W32(c.esp + 0x10u, 0x0u);  // 0045BE20 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0045BE2D);  // 0045BE28 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0045BE2D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0045BE31 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0045BE37 pop esi
    W32(c.fs_base, c.ecx);  // 0045BE38 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045BE3F add esp, 0x10
    return Ret(c);  // 0045BE42 ret
}

// BroLvl_prologue_SetVtable7F48D4 (0045BE50): (ecx object) its vtable set to 0x7F48D4
void BroLvl_prologue_SetVtable7F48D4(X86Context& c) {
    W32(c.ecx, 0x7F48D4u);  // 0045BE50 mov dword ptr [ecx], 0x7F48D4
    return Ret(c);  // 0045BE56 ret
}

// BroLvl_prologue_Dtor_StringC (0045BF80): (ecx object) the script string at +0xC released (an SEH frame), then the vtable set to 0x7F48D4
void BroLvl_prologue_Dtor_StringC(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045BF80 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 0045BF82 push 0x33E018
    c.eax = R32(c.fs_base);  // 0045BF87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045BF8D push eax
    W32(c.fs_base, c.esp);  // 0045BF8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045BF95 push ecx
    Push(c, c.esi);  // 0045BF96 push esi
    c.esi = c.ecx;  // 0045BF97 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0045BF99 mov [esp+0x04], esi
    c.ecx = c.esi + 0xCu;  // 0045BF9D lea ecx, [esi+0x0C]
    W32(c.esp + 0x10u, 0x0u);  // 0045BFA0 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0045BFAD);  // 0045BFA8 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0045BFAD mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0045BFB1 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0045BFB7 pop esi
    W32(c.fs_base, c.ecx);  // 0045BFB8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045BFBF add esp, 0x10
    return Ret(c);  // 0045BFC2 ret
}

// BroLvl_prologue_Dtor_String1C (0045BFD0): (ecx object) the script string at +0x1C released (an SEH frame), then the vtable set to 0x7F48D4
void BroLvl_prologue_Dtor_String1C(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045BFD0 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 0045BFD2 push 0x33E018
    c.eax = R32(c.fs_base);  // 0045BFD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045BFDD push eax
    W32(c.fs_base, c.esp);  // 0045BFDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045BFE5 push ecx
    Push(c, c.esi);  // 0045BFE6 push esi
    c.esi = c.ecx;  // 0045BFE7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0045BFE9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x1Cu;  // 0045BFED lea ecx, [esi+0x1C]
    W32(c.esp + 0x10u, 0x0u);  // 0045BFF0 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0045BFFD);  // 0045BFF8 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0045BFFD mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0045C001 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0045C007 pop esi
    W32(c.fs_base, c.ecx);  // 0045C008 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045C00F add esp, 0x10
    return Ret(c);  // 0045C012 ret
}

// BroLvl_prologue_Dtor_String10 (0045C060): (ecx object) the script string at +0x10 released (an SEH frame), then the vtable set to 0x7F48D4
void BroLvl_prologue_Dtor_String10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045C060 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 0045C062 push 0x33E018
    c.eax = R32(c.fs_base);  // 0045C067 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045C06D push eax
    W32(c.fs_base, c.esp);  // 0045C06E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045C075 push ecx
    Push(c, c.esi);  // 0045C076 push esi
    c.esi = c.ecx;  // 0045C077 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0045C079 mov [esp+0x04], esi
    c.ecx = c.esi + 0x10u;  // 0045C07D lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0x0u);  // 0045C080 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0045C08D);  // 0045C088 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0045C08D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0045C091 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0045C097 pop esi
    W32(c.fs_base, c.ecx);  // 0045C098 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045C09F add esp, 0x10
    return Ret(c);  // 0045C0A2 ret
}

// BroLvl_prologue_Dtor_String18 (0045C0D0): (ecx object) the script string at +0x18 released (an SEH frame), then the vtable set to 0x7F48D4
void BroLvl_prologue_Dtor_String18(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045C0D0 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 0045C0D2 push 0x33E018
    c.eax = R32(c.fs_base);  // 0045C0D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045C0DD push eax
    W32(c.fs_base, c.esp);  // 0045C0DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045C0E5 push ecx
    Push(c, c.esi);  // 0045C0E6 push esi
    c.esi = c.ecx;  // 0045C0E7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0045C0E9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x18u;  // 0045C0ED lea ecx, [esi+0x18]
    W32(c.esp + 0x10u, 0x0u);  // 0045C0F0 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0045C0FD);  // 0045C0F8 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0045C0FD mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0045C101 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0045C107 pop esi
    W32(c.fs_base, c.ecx);  // 0045C108 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045C10F add esp, 0x10
    return Ret(c);  // 0045C112 ret
}

// BroLvl_prologue_NewListHead18 (0045CA40): a 0x18-byte block from Scr_Alloc (align 4) whose first two words point at itself (an empty list head); each written only when its address is not 0
void BroLvl_prologue_NewListHead18(X86Context& c) {
    Push(c, 0x4u);  // 0045CA40 push 0x04
    Push(c, 0x18u);  // 0045CA42 push 0x18
    CallAt(c, 0x002FB3D0, 0x0045CA49);  // 0045CA44 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0045CA49 add esp, 0x08
    if (c.eax != 0) {  // 0045CA4E jz 0x0045CA52
        W32(c.eax, c.eax);  // 0045CA50 mov [eax], eax
    }
    c.ecx = c.eax + 0x4u;  // 0045CA52 lea ecx, [eax+0x04]
    if (c.ecx != 0) {  // 0045CA57 jz 0x0045CA5B
        W32(c.ecx, c.eax);  // 0045CA59 mov [ecx], eax
    }
    return Ret(c);  // 0045CA5B ret
}

// BroLvl_prologue_NewListHead10 (0045CA60): a 0x10-byte block from Scr_Alloc (align 4) whose first two words point at itself (an empty list head); each written only when its address is not 0
void BroLvl_prologue_NewListHead10(X86Context& c) {
    Push(c, 0x4u);  // 0045CA60 push 0x04
    Push(c, 0x10u);  // 0045CA62 push 0x10
    CallAt(c, 0x002FB3D0, 0x0045CA69);  // 0045CA64 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0045CA69 add esp, 0x08
    if (c.eax != 0) {  // 0045CA6E jz 0x0045CA72
        W32(c.eax, c.eax);  // 0045CA70 mov [eax], eax
    }
    c.ecx = c.eax + 0x4u;  // 0045CA72 lea ecx, [eax+0x04]
    if (c.ecx != 0) {  // 0045CA77 jz 0x0045CA7B
        W32(c.ecx, c.eax);  // 0045CA79 mov [ecx], eax
    }
    return Ret(c);  // 0045CA7B ret
}

// BroLvl_prologue_NewListHead34 (0045CA80): a 0x34-byte block from Scr_Alloc (align 4) whose first two words point at itself (an empty list head); each written only when its address is not 0
void BroLvl_prologue_NewListHead34(X86Context& c) {
    Push(c, 0x4u);  // 0045CA80 push 0x04
    Push(c, 0x34u);  // 0045CA82 push 0x34
    CallAt(c, 0x002FB3D0, 0x0045CA89);  // 0045CA84 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0045CA89 add esp, 0x08
    if (c.eax != 0) {  // 0045CA8E jz 0x0045CA92
        W32(c.eax, c.eax);  // 0045CA90 mov [eax], eax
    }
    c.ecx = c.eax + 0x4u;  // 0045CA92 lea ecx, [eax+0x04]
    if (c.ecx != 0) {  // 0045CA97 jz 0x0045CA9B
        W32(c.ecx, c.eax);  // 0045CA99 mov [ecx], eax
    }
    return Ret(c);  // 0045CA9B ret
}

// BroLvl_prologue_NewPairNode (0045CAA0): (a, b, pair*; ret 0xC) a 0x10-byte node from Scr_Alloc (align 4) holding a, b and the two words of the pair, or 0
void BroLvl_prologue_NewPairNode(X86Context& c) {
    Push(c, 0x4u);  // 0045CAA0 push 0x04
    Push(c, 0x10u);  // 0045CAA2 push 0x10
    CallAt(c, 0x002FB3D0, 0x0045CAA9);  // 0045CAA4 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0045CAA9 add esp, 0x08
    if (c.eax != 0) {  // 0045CAAE jz 0x0045CACC
        c.ecx = R32(c.esp + 0x4u);  // 0045CAB0 mov ecx, [esp+0x04]
        c.edx = R32(c.esp + 0x8u);  // 0045CAB4 mov edx, [esp+0x08]
        W32(c.eax, c.ecx);  // 0045CAB8 mov [eax], ecx
        c.ecx = R32(c.esp + 0xCu);  // 0045CABA mov ecx, [esp+0x0C]
        W32(c.eax + 0x4u, c.edx);  // 0045CABE mov [eax+0x04], edx
        c.edx = R32(c.ecx);  // 0045CAC1 mov edx, [ecx]
        W32(c.eax + 0x8u, c.edx);  // 0045CAC3 mov [eax+0x08], edx
        c.ecx = R32(c.ecx + 0x4u);  // 0045CAC6 mov ecx, [ecx+0x04]
        W32(c.eax + 0xCu, c.ecx);  // 0045CAC9 mov [eax+0x0C], ecx
    }
    return Ret(c, 0xC);  // 0045CACC ret 0x0C
}

// BroLvl_prologue_DynArray_CopyCtor (0045CB50): (ecx array, src; ret 4) the array's three words zeroed, then DynArray_Assign4_PROLOGUE (0x45C270) from src; returns the array
void BroLvl_prologue_DynArray_CopyCtor(X86Context& c) {
    c.eax = 0u;  // 0045CB50 xor eax, eax
    Push(c, c.esi);  // 0045CB52 push esi
    c.esi = c.ecx;  // 0045CB53 mov esi, ecx
    W32(c.esi, c.eax);  // 0045CB55 mov [esi], eax
    W32(c.esi + 0x4u, c.eax);  // 0045CB57 mov [esi+0x04], eax
    W32(c.esi + 0x8u, c.eax);  // 0045CB5A mov [esi+0x08], eax
    c.eax = R32(c.esp + 0x8u);  // 0045CB5D mov eax, [esp+0x08]
    Push(c, c.eax);  // 0045CB61 push eax
    CallAt(c, 0x0045C270, 0x0045CB67);  // 0045CB62 call 0x0045C270
    c.eax = c.esi;  // 0045CB67 mov eax, esi
    c.esi = Pop(c);  // 0045CB69 pop esi
    return Ret(c, 0x4);  // 0045CB6A ret 0x04
}

// BroLvl_prologue_DynArray_At_Resize (0045CB70): (ecx array, i; ret 4) the address of element i, the array first grown to i+1 (capacity i+4, DynArray_Resize) when i is not below its count (+8)
void BroLvl_prologue_DynArray_At_Resize(X86Context& c) {
    Push(c, c.esi);  // 0045CB70 push esi
    c.esi = c.ecx;  // 0045CB71 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 0045CB73 mov eax, [esi+0x08]
    Push(c, c.edi);  // 0045CB76 push edi
    c.edi = R32(c.esp + 0xCu);  // 0045CB77 mov edi, [esp+0x0C]
    if (c.edi >= c.eax) {  // 0045CB7D jb 0x0045CB8E
        c.ecx = c.edi + 0x4u;  // 0045CB7F lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0045CB82 push ecx
        c.edx = c.edi + 0x1u;  // 0045CB83 lea edx, [edi+0x01]
        Push(c, c.edx);  // 0045CB86 push edx
        c.ecx = c.esi;  // 0045CB87 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0045CB8E);  // 0045CB89 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0045CB8E mov eax, [esi]
    c.eax = c.eax + c.edi * 4;  // 0045CB90 lea eax, [eax+edi*4]
    c.edi = Pop(c);  // 0045CB93 pop edi
    c.esi = Pop(c);  // 0045CB94 pop esi
    return Ret(c, 0x4);  // 0045CB95 ret 0x04
}

// BroLvl_prologue_DynArrayString_At (0045CDB0): (ecx array, i; ret 4) the address of element i, the array first grown to i+1 (capacity i+4, DynArray_ReserveString_PROLOGUE) when i is not below its count (+8)
void BroLvl_prologue_DynArrayString_At(X86Context& c) {
    Push(c, c.esi);  // 0045CDB0 push esi
    c.esi = c.ecx;  // 0045CDB1 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 0045CDB3 mov eax, [esi+0x08]
    Push(c, c.edi);  // 0045CDB6 push edi
    c.edi = R32(c.esp + 0xCu);  // 0045CDB7 mov edi, [esp+0x0C]
    if (c.edi >= c.eax) {  // 0045CDBD jb 0x0045CDCE
        c.ecx = c.edi + 0x4u;  // 0045CDBF lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0045CDC2 push ecx
        c.edx = c.edi + 0x1u;  // 0045CDC3 lea edx, [edi+0x01]
        Push(c, c.edx);  // 0045CDC6 push edx
        c.ecx = c.esi;  // 0045CDC7 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0045CDCE);  // 0045CDC9 call 0x0045C2E0
    }
    c.eax = R32(c.esi);  // 0045CDCE mov eax, [esi]
    c.eax = c.eax + c.edi * 4;  // 0045CDD0 lea eax, [eax+edi*4]
    c.edi = Pop(c);  // 0045CDD3 pop edi
    c.esi = Pop(c);  // 0045CDD4 pop esi
    return Ret(c, 0x4);  // 0045CDD5 ret 0x04
}

// BroLvl_prologue_DynArrayInt0_At (0045CEB0): (ecx array, i; ret 4) the address of element i, the array first grown to i+1 (capacity i+4, DynArray_ReserveInt0_PROLOGUE) when i is not below its count (+8)
void BroLvl_prologue_DynArrayInt0_At(X86Context& c) {
    Push(c, c.esi);  // 0045CEB0 push esi
    c.esi = c.ecx;  // 0045CEB1 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 0045CEB3 mov eax, [esi+0x08]
    Push(c, c.edi);  // 0045CEB6 push edi
    c.edi = R32(c.esp + 0xCu);  // 0045CEB7 mov edi, [esp+0x0C]
    if (c.edi >= c.eax) {  // 0045CEBD jb 0x0045CECE
        c.ecx = c.edi + 0x4u;  // 0045CEBF lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0045CEC2 push ecx
        c.edx = c.edi + 0x1u;  // 0045CEC3 lea edx, [edi+0x01]
        Push(c, c.edx);  // 0045CEC6 push edx
        c.ecx = c.esi;  // 0045CEC7 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0045CECE);  // 0045CEC9 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0045CECE mov eax, [esi]
    c.eax = c.eax + c.edi * 4;  // 0045CED0 lea eax, [eax+edi*4]
    c.edi = Pop(c);  // 0045CED3 pop edi
    c.esi = Pop(c);  // 0045CED4 pop esi
    return Ret(c, 0x4);  // 0045CED5 ret 0x04
}

// BroLvl_prologue_DynArrayIntNeg1_At (0045CEE0): (ecx array, i; ret 4) the address of element i, the array first grown to i+1 (capacity i+4, DynArray_ReserveIntNeg1_PROLOGUE) when i is not below its count (+8)
void BroLvl_prologue_DynArrayIntNeg1_At(X86Context& c) {
    Push(c, c.esi);  // 0045CEE0 push esi
    c.esi = c.ecx;  // 0045CEE1 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 0045CEE3 mov eax, [esi+0x08]
    Push(c, c.edi);  // 0045CEE6 push edi
    c.edi = R32(c.esp + 0xCu);  // 0045CEE7 mov edi, [esp+0x0C]
    if (c.edi >= c.eax) {  // 0045CEED jb 0x0045CEFE
        c.ecx = c.edi + 0x4u;  // 0045CEEF lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0045CEF2 push ecx
        c.edx = c.edi + 0x1u;  // 0045CEF3 lea edx, [edi+0x01]
        Push(c, c.edx);  // 0045CEF6 push edx
        c.ecx = c.esi;  // 0045CEF7 mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x0045CEFE);  // 0045CEF9 call 0x0045C4A0
    }
    c.eax = R32(c.esi);  // 0045CEFE mov eax, [esi]
    c.eax = c.eax + c.edi * 4;  // 0045CF00 lea eax, [eax+edi*4]
    c.edi = Pop(c);  // 0045CF03 pop edi
    c.esi = Pop(c);  // 0045CF04 pop esi
    return Ret(c, 0x4);  // 0045CF05 ret 0x04
}

// BroLvl_prologue_DynArray4_At (0045CF10): (ecx array, i; ret 4) the address of element i, the array first grown to i+1 (capacity i+4, DynArray_Resize4_PROLOGUE) when i is not below its count (+8)
void BroLvl_prologue_DynArray4_At(X86Context& c) {
    Push(c, c.esi);  // 0045CF10 push esi
    c.esi = c.ecx;  // 0045CF11 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 0045CF13 mov eax, [esi+0x08]
    Push(c, c.edi);  // 0045CF16 push edi
    c.edi = R32(c.esp + 0xCu);  // 0045CF17 mov edi, [esp+0x0C]
    if (c.edi >= c.eax) {  // 0045CF1D jb 0x0045CF2E
        c.ecx = c.edi + 0x4u;  // 0045CF1F lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0045CF22 push ecx
        c.edx = c.edi + 0x1u;  // 0045CF23 lea edx, [edi+0x01]
        Push(c, c.edx);  // 0045CF26 push edx
        c.ecx = c.esi;  // 0045CF27 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0045CF2E);  // 0045CF29 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0045CF2E mov eax, [esi]
    c.eax = c.eax + c.edi * 4;  // 0045CF30 lea eax, [eax+edi*4]
    c.edi = Pop(c);  // 0045CF33 pop edi
    c.esi = Pop(c);  // 0045CF34 pop esi
    return Ret(c, 0x4);  // 0045CF35 ret 0x04
}

// BroLvl_prologue_FreeBoxedArray (0045E330): (p) when p is not 0: its data (+0) given back to the script heap when not 0, then p itself (Scr_Free)
void BroLvl_prologue_FreeBoxedArray(X86Context& c) {
    Push(c, c.esi);  // 0045E330 push esi
    c.esi = R32(c.esp + 0x8u);  // 0045E331 mov esi, [esp+0x08]
    if (c.esi != 0) {  // 0045E337 jz 0x0045E351
        c.eax = R32(c.esi);  // 0045E339 mov eax, [esi]
        if (c.eax != 0) {  // 0045E33D jz 0x0045E348
            Push(c, c.eax);  // 0045E33F push eax
            CallAt(c, 0x002F5E10, 0x0045E345);  // 0045E340 call 0x002F5E10
            c.esp = c.esp + 0x4u;  // 0045E345 add esp, 0x04
        }
        Push(c, c.esi);  // 0045E348 push esi
        CallAt(c, 0x002F5E10, 0x0045E34E);  // 0045E349 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045E34E add esp, 0x04
    }
    c.esi = Pop(c);  // 0045E351 pop esi
    return Ret(c);  // 0045E352 ret
}

// BroLvl_prologue_UninitFillN (0045E5D0): (first, n, value; ret 0xC) std_UninitializedFillN4_PROLOGUE (first, n, value, ecx, value) and first + n*4 returned
void BroLvl_prologue_UninitFillN(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0045E5D0 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 0045E5D4 push esi
    c.esi = R32(c.esp + 0xCu);  // 0045E5D5 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 0045E5D9 push edi
    c.edi = R32(c.esp + 0xCu);  // 0045E5DA mov edi, [esp+0x0C]
    Push(c, c.eax);  // 0045E5DE push eax
    Push(c, c.ecx);  // 0045E5DF push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0045E5E0 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0045E5E4 push ecx
    Push(c, c.esi);  // 0045E5E5 push esi
    Push(c, c.edi);  // 0045E5E6 push edi
    CallAt(c, 0x0045D6E0, 0x0045E5EC);  // 0045E5E7 call 0x0045D6E0
    c.esp = c.esp + 0x14u;  // 0045E5EC add esp, 0x14
    c.eax = c.edi + c.esi * 4;  // 0045E5EF lea eax, [edi+esi*4]
    c.edi = Pop(c);  // 0045E5F2 pop edi
    c.esi = Pop(c);  // 0045E5F3 pop esi
    return Ret(c, 0xC);  // 0045E5F4 ret 0x0C
}

// BroLvl_prologue_FreeDataC (0045E770): (ecx object) its block at +0xC given back to the script heap (Scr_Free) when not 0
void BroLvl_prologue_FreeDataC(X86Context& c) {
    c.eax = R32(c.ecx + 0xCu);  // 0045E770 mov eax, [ecx+0x0C]
    if (c.eax != 0) {  // 0045E775 jz 0x0045E77E
        Push(c, c.eax);  // 0045E777 push eax
        CallAt(c, 0x002F5E10, 0x0045E77D);  // 0045E778 call 0x002F5E10
        c.ecx = Pop(c);  // 0045E77D pop ecx
    }
    return Ret(c);  // 0045E77E ret
}

// BroLvl_prologue_DynArray_Clear (0045E780): (ecx array) its data (+4) freed (Scr_Free) when not 0, and +4, +8 and +0xC set to 0
void BroLvl_prologue_DynArray_Clear(X86Context& c) {
    Push(c, c.esi);  // 0045E780 push esi
    c.esi = c.ecx;  // 0045E781 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0045E783 mov eax, [esi+0x04]
    if (c.eax != 0) {  // 0045E788 jz 0x0045E793
        Push(c, c.eax);  // 0045E78A push eax
        CallAt(c, 0x002F5E10, 0x0045E790);  // 0045E78B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045E790 add esp, 0x04
    }
    W32(c.esi + 0x4u, 0x0u);  // 0045E793 mov dword ptr [esi+0x04], 0x00
    W32(c.esi + 0x8u, 0x0u);  // 0045E79A mov dword ptr [esi+0x08], 0x00
    W32(c.esi + 0xCu, 0x0u);  // 0045E7A1 mov dword ptr [esi+0x0C], 0x00
    c.esi = Pop(c);  // 0045E7A8 pop esi
    return Ret(c);  // 0045E7A9 ret
}

// BroLvl_prologue_HashMap2_Dtor (0045F220): a tail jump to HashMap_Dtor_PROLOGUE_2 (0x45EC50)
void BroLvl_prologue_HashMap2_Dtor(X86Context& c) {
    return Jump(c, 0x0045EC50);  // 0045F220 jmp 0x0045EC50
}

// BroLvl_prologue_HashMap2_DtorAtC (0045F340): (ecx object) HashMap_Dtor_PROLOGUE_2 on its map at +0xC (tail jump)
void BroLvl_prologue_HashMap2_DtorAtC(X86Context& c) {
    c.ecx = c.ecx + 0xCu;  // 0045F340 add ecx, 0x0C
    return Jump(c, 0x0045EC50);  // 0045F343 jmp 0x0045EC50
}

// BroLvl_prologue_HashMap1_DtorAtC (0045F350): (ecx object) HashMap_Dtor_PROLOGUE on its map at +0xC (tail jump)
void BroLvl_prologue_HashMap1_DtorAtC(X86Context& c) {
    c.ecx = c.ecx + 0xCu;  // 0045F350 add ecx, 0x0C
    return Jump(c, 0x0045EBE0);  // 0045F353 jmp 0x0045EBE0
}

// BroLvl_prologue_HashMap3_DtorAtC (0045F5F0): (ecx object) HashMap_Dtor_PROLOGUE_3 on its map at +0xC (tail jump)
void BroLvl_prologue_HashMap3_DtorAtC(X86Context& c) {
    c.ecx = c.ecx + 0xCu;  // 0045F5F0 add ecx, 0x0C
    return Jump(c, 0x0045F0A0);  // 0045F5F3 jmp 0x0045F0A0
}

// BroLvl_prologue_HashMap4_DtorAtC (0045F600): (ecx object) HashMap_Dtor_PROLOGUE_4 on its map at +0xC (tail jump)
void BroLvl_prologue_HashMap4_DtorAtC(X86Context& c) {
    c.ecx = c.ecx + 0xCu;  // 0045F600 add ecx, 0x0C
    return Jump(c, 0x0045F1A0);  // 0045F603 jmp 0x0045F1A0
}

// BroLvl_prologue_Map460370_At8 (004610D0): (ecx object) 0x460370 on its member at +8 (tail jump)
void BroLvl_prologue_Map460370_At8(X86Context& c) {
    c.ecx = c.ecx + 0x8u;  // 004610D0 add ecx, 0x08
    return Jump(c, 0x00460370);  // 004610D3 jmp 0x00460370
}

// BroLvl_prologue_Map4610E0_At8 (004614D0): (ecx object) 0x4610E0 on its member at +8 (tail jump)
void BroLvl_prologue_Map4610E0_At8(X86Context& c) {
    c.ecx = c.ecx + 0x8u;  // 004614D0 add ecx, 0x08
    return Jump(c, 0x004610E0);  // 004614D3 jmp 0x004610E0
}

// BroLvl_prologue_HashMap6_DtorAtC (004614E0): (ecx object) HashMap_Dtor_PROLOGUE_6 on its map at +0xC (tail jump)
void BroLvl_prologue_HashMap6_DtorAtC(X86Context& c) {
    c.ecx = c.ecx + 0xCu;  // 004614E0 add ecx, 0x0C
    return Jump(c, 0x00460F10);  // 004614E3 jmp 0x00460F10
}

// BroLvl_prologue_HashMap5_DtorAtC (004614F0): (ecx object) HashMap_Dtor_PROLOGUE_5 on its map at +0xC (tail jump)
void BroLvl_prologue_HashMap5_DtorAtC(X86Context& c) {
    c.ecx = c.ecx + 0xCu;  // 004614F0 add ecx, 0x0C
    return Jump(c, 0x0045FE40);  // 004614F3 jmp 0x0045FE40
}

// BroLvl_prologue_VarsA_Set (00464E60): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x464540(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value
void BroLvl_prologue_VarsA_Set(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00464E60 push 0x00
    CallAt(c, 0x00464540, 0x00464E67);  // 00464E62 call 0x00464540
    c.ecx = R32(c.esp + 0xCu);  // 00464E67 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 00464E6B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 00464E6F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00464E73 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00464E79 mov [esp+0x04], ecx
    if (ua != ub) {  // 00464E7D jz 0x00464E9D
        c.edx = c.esp + 0x8u;  // 00464E7F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00464E83 push edx
        c.ecx = c.esp + 0x8u;  // 00464E84 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00464E88 push ecx
        c.ecx = c.eax;  // 00464E89 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x00464E90);  // 00464E8B call 0x00463DD0
        c.ecx = c.eax;  // 00464E90 mov ecx, eax
        CallAt(c, 0x00460F80, 0x00464E97);  // 00464E92 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 00464E97 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 00464E9B mov [eax], edx
    }
    return Ret(c);  // 00464E9D ret
}

// BroLvl_prologue_VarsA_Get (00464EA0): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x464540(0)
void BroLvl_prologue_VarsA_Get(X86Context& c) {
    Push(c, c.ecx);  // 00464EA0 push ecx
    Push(c, 0x0u);  // 00464EA1 push 0x00
    CallAt(c, 0x00464540, 0x00464EA8);  // 00464EA3 call 0x00464540
    c.ecx = R32(c.esp + 0x10u);  // 00464EA8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00464EAC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00464EB0 add esp, 0x04
    Push(c, c.ecx);  // 00464EB3 push ecx
    Push(c, c.edx);  // 00464EB4 push edx
    c.ecx = c.esp + 0x8u;  // 00464EB5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00464EB9 push ecx
    c.ecx = c.eax;  // 00464EBA mov ecx, eax
    CallAt(c, 0x0045E840, 0x00464EC1);  // 00464EBC call 0x0045E840
    c.eax = R32(c.eax);  // 00464EC1 mov eax, [eax]
    c.ecx = Pop(c);  // 00464EC3 pop ecx
    return Ret(c);  // 00464EC4 ret
}

// BroLvl_prologue_VarsB_GetFloat (00464F20): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x4645F0(0), on the x87 stack
void BroLvl_prologue_VarsB_GetFloat(X86Context& c) {
    Push(c, c.ecx);  // 00464F20 push ecx
    Push(c, 0x0u);  // 00464F21 push 0x00
    CallAt(c, 0x004645F0, 0x00464F28);  // 00464F23 call 0x004645F0
    c.ecx = R32(c.esp + 0x10u);  // 00464F28 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00464F2C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00464F30 add esp, 0x04
    Push(c, c.ecx);  // 00464F33 push ecx
    Push(c, c.edx);  // 00464F34 push edx
    c.ecx = c.esp + 0x8u;  // 00464F35 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00464F39 push ecx
    c.ecx = c.eax;  // 00464F3A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x00464F41);  // 00464F3C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 00464F41 fld [eax]
    c.ecx = Pop(c);  // 00464F43 pop ecx
    return Ret(c);  // 00464F44 ret
}

// BroLvl_prologue_VarsC_Set (00464F50): level variable accessor +0x2C: (key, value) when key is not -1, the slot for key in the map of 0x4646A0(0) (HashMap_Index_PROLOGUE_5, then HashMap_Index_PROLOGUE_13) set to value
void BroLvl_prologue_VarsC_Set(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00464F50 push 0x00
    CallAt(c, 0x004646A0, 0x00464F57);  // 00464F52 call 0x004646A0
    c.ecx = R32(c.esp + 0xCu);  // 00464F57 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 00464F5B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 00464F5F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00464F63 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00464F69 mov [esp+0x04], ecx
    if (ua != ub) {  // 00464F6D jz 0x00464F8D
        c.edx = c.esp + 0x8u;  // 00464F6F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00464F73 push edx
        c.ecx = c.esp + 0x8u;  // 00464F74 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00464F78 push ecx
        c.ecx = c.eax;  // 00464F79 mov ecx, eax
        CallAt(c, 0x00463F70, 0x00464F80);  // 00464F7B call 0x00463F70
        c.ecx = c.eax;  // 00464F80 mov ecx, eax
        CallAt(c, 0x00461030, 0x00464F87);  // 00464F82 call 0x00461030
        c.edx = R32(c.esp + 0xCu);  // 00464F87 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 00464F8B mov [eax], edx
    }
    return Ret(c);  // 00464F8D ret
}

// BroLvl_prologue_VarsC_Get (00464F90): level variable accessor +0x30: (result, key, default) 0x45E910 (result, key, default) on the map of 0x4646A0(0); returns result
void BroLvl_prologue_VarsC_Get(X86Context& c) {
    Push(c, c.esi);  // 00464F90 push esi
    Push(c, 0x0u);  // 00464F91 push 0x00
    CallAt(c, 0x004646A0, 0x00464F98);  // 00464F93 call 0x004646A0
    c.ecx = R32(c.esp + 0x14u);  // 00464F98 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 00464F9C mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 00464FA0 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00464FA4 add esp, 0x04
    Push(c, c.ecx);  // 00464FA7 push ecx
    Push(c, c.edx);  // 00464FA8 push edx
    Push(c, c.esi);  // 00464FA9 push esi
    c.ecx = c.eax;  // 00464FAA mov ecx, eax
    CallAt(c, 0x0045E910, 0x00464FB1);  // 00464FAC call 0x0045E910
    c.eax = c.esi;  // 00464FB1 mov eax, esi
    c.esi = Pop(c);  // 00464FB3 pop esi
    return Ret(c);  // 00464FB4 ret
}

// BroLvl_prologue_VarsD_Set (00465120): level variable accessor +0x3C: (key, value) when key is not -1, the slot for key in the map of 0x464800(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value
void BroLvl_prologue_VarsD_Set(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00465120 push 0x00
    CallAt(c, 0x00464800, 0x00465127);  // 00465122 call 0x00464800
    c.ecx = R32(c.esp + 0xCu);  // 00465127 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0046512B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0046512F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00465133 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00465139 mov [esp+0x04], ecx
    if (ua != ub) {  // 0046513D jz 0x0046515D
        c.edx = c.esp + 0x8u;  // 0046513F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00465143 push edx
        c.ecx = c.esp + 0x8u;  // 00465144 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00465148 push ecx
        c.ecx = c.eax;  // 00465149 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x00465150);  // 0046514B call 0x00463DD0
        c.ecx = c.eax;  // 00465150 mov ecx, eax
        CallAt(c, 0x00460F80, 0x00465157);  // 00465152 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 00465157 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0046515B mov [eax], edx
    }
    return Ret(c);  // 0046515D ret
}

// BroLvl_prologue_VarsD_Get (00465160): level variable accessor +0x40: (key, default) the word 0x45E840 finds for key in the map of 0x464800(0)
void BroLvl_prologue_VarsD_Get(X86Context& c) {
    Push(c, c.ecx);  // 00465160 push ecx
    Push(c, 0x0u);  // 00465161 push 0x00
    CallAt(c, 0x00464800, 0x00465168);  // 00465163 call 0x00464800
    c.ecx = R32(c.esp + 0x10u);  // 00465168 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0046516C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00465170 add esp, 0x04
    Push(c, c.ecx);  // 00465173 push ecx
    Push(c, c.edx);  // 00465174 push edx
    c.ecx = c.esp + 0x8u;  // 00465175 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00465179 push ecx
    c.ecx = c.eax;  // 0046517A mov ecx, eax
    CallAt(c, 0x0045E840, 0x00465181);  // 0046517C call 0x0045E840
    c.eax = R32(c.eax);  // 00465181 mov eax, [eax]
    c.ecx = Pop(c);  // 00465183 pop ecx
    return Ret(c);  // 00465184 ret
}

// BroLvl_prologue_VarsE_GetFloat (004651E0): level variable accessor +0x48: (key, default) the float 0x45E8A0 finds for key in the map of 0x4648B0(0), on the x87 stack
void BroLvl_prologue_VarsE_GetFloat(X86Context& c) {
    Push(c, c.ecx);  // 004651E0 push ecx
    Push(c, 0x0u);  // 004651E1 push 0x00
    CallAt(c, 0x004648B0, 0x004651E8);  // 004651E3 call 0x004648B0
    c.ecx = R32(c.esp + 0x10u);  // 004651E8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 004651EC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004651F0 add esp, 0x04
    Push(c, c.ecx);  // 004651F3 push ecx
    Push(c, c.edx);  // 004651F4 push edx
    c.ecx = c.esp + 0x8u;  // 004651F5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004651F9 push ecx
    c.ecx = c.eax;  // 004651FA mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x00465201);  // 004651FC call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 00465201 fld [eax]
    c.ecx = Pop(c);  // 00465203 pop ecx
    return Ret(c);  // 00465204 ret
}

// BroLvl_prologue_VarsF_Set (00465210): level variable accessor +0x4C: (key, value) when key is not -1, the slot for key in the map of 0x464960(0) (HashMap_Index_PROLOGUE_6, then 0x461080) set to value
void BroLvl_prologue_VarsF_Set(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00465210 push 0x00
    CallAt(c, 0x00464960, 0x00465217);  // 00465212 call 0x00464960
    c.ecx = R32(c.esp + 0xCu);  // 00465217 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0046521B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0046521F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00465223 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00465229 mov [esp+0x04], ecx
    if (ua != ub) {  // 0046522D jz 0x0046524D
        c.edx = c.esp + 0x8u;  // 0046522F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00465233 push edx
        c.ecx = c.esp + 0x8u;  // 00465234 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00465238 push ecx
        c.ecx = c.eax;  // 00465239 mov ecx, eax
        CallAt(c, 0x00464040, 0x00465240);  // 0046523B call 0x00464040
        c.ecx = c.eax;  // 00465240 mov ecx, eax
        CallAt(c, 0x00461080, 0x00465247);  // 00465242 call 0x00461080
        c.edx = R32(c.esp + 0xCu);  // 00465247 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0046524B mov [eax], edx
    }
    return Ret(c);  // 0046524D ret
}

// BroLvl_prologue_VarsF_Get (00465250): level variable accessor +0x50: (result, key, default) 0x45E970 (result, key, default) on the map of 0x464960(0); returns result
void BroLvl_prologue_VarsF_Get(X86Context& c) {
    Push(c, c.esi);  // 00465250 push esi
    Push(c, 0x0u);  // 00465251 push 0x00
    CallAt(c, 0x00464960, 0x00465258);  // 00465253 call 0x00464960
    c.ecx = R32(c.esp + 0x14u);  // 00465258 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0046525C mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 00465260 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00465264 add esp, 0x04
    Push(c, c.ecx);  // 00465267 push ecx
    Push(c, c.edx);  // 00465268 push edx
    Push(c, c.esi);  // 00465269 push esi
    c.ecx = c.eax;  // 0046526A mov ecx, eax
    CallAt(c, 0x0045E970, 0x00465271);  // 0046526C call 0x0045E970
    c.eax = c.esi;  // 00465271 mov eax, esi
    c.esi = Pop(c);  // 00465273 pop esi
    return Ret(c);  // 00465274 ret
}

// BroLvl_prologue_HashMap19_DtorAtC (00465650): (ecx object) HashMap_Dtor_PROLOGUE_19 on its map at +0xC (tail jump)
void BroLvl_prologue_HashMap19_DtorAtC(X86Context& c) {
    c.ecx = c.ecx + 0xCu;  // 00465650 add ecx, 0x0C
    return Jump(c, 0x00463C70);  // 00465653 jmp 0x00463C70
}

// BroLvl_prologue_HashMap20_DtorAtC (00465670): (ecx object) HashMap_Dtor_PROLOGUE_20 on its map at +0xC (tail jump)
void BroLvl_prologue_HashMap20_DtorAtC(X86Context& c) {
    c.ecx = c.ecx + 0xCu;  // 00465670 add ecx, 0x0C
    return Jump(c, 0x00464A20);  // 00465673 jmp 0x00464A20
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041A240) { decomp::BroLvl_prologue_Nop_41A240(ctx); }
DECOMP_FUNC(0041A250) { decomp::BroLvl_prologue_Nop_41A250(ctx); }
DECOMP_FUNC(0041A260) { decomp::BroLvl_prologue_EmptyCallback_41A260(ctx); }
DECOMP_FUNC(0041A2C0) { decomp::BroLvl_prologue_Nop_41A2C0(ctx); }
DECOMP_FUNC(0041A2D0) { decomp::BroLvl_prologue_Nop_41A2D0(ctx); }
DECOMP_FUNC(0041A3C0) { decomp::BroLvl_prologue_Nop_41A3C0(ctx); }
DECOMP_FUNC(0041A3D0) { decomp::BroLvl_prologue_Nop_41A3D0(ctx); }
DECOMP_FUNC(0041A3F0) { decomp::BroLvl_prologue_Unwind_ReleaseString14_41A3F0(ctx); }
DECOMP_FUNC(0041A400) { decomp::BroLvl_prologue_Unwind_ReleaseString14_41A400(ctx); }
DECOMP_FUNC(0041A410) { decomp::BroLvl_prologue_Nop_41A410(ctx); }
DECOMP_FUNC(0041A420) { decomp::BroLvl_prologue_Nop_41A420(ctx); }
DECOMP_FUNC(0041A430) { decomp::BroLvl_prologue_Nop_41A430(ctx); }
DECOMP_FUNC(0041A440) { decomp::BroLvl_prologue_Nop_41A440(ctx); }
DECOMP_FUNC(0041A450) { decomp::BroLvl_prologue_Nop_41A450(ctx); }
DECOMP_FUNC(0041A460) { decomp::BroLvl_prologue_Nop_41A460(ctx); }
DECOMP_FUNC(0041A480) { decomp::BroLvl_prologue_Unwind_ReleaseStringC_41A480(ctx); }
DECOMP_FUNC(0041A490) { decomp::BroLvl_prologue_Unwind_ReleaseStringC_41A490(ctx); }
DECOMP_FUNC(0041A4A0) { decomp::BroLvl_prologue_Unwind_ReleaseString8_41A4A0(ctx); }
DECOMP_FUNC(0041A4B0) { decomp::BroLvl_prologue_Nop_41A4B0(ctx); }
DECOMP_FUNC(0041A4C0) { decomp::BroLvl_prologue_Unwind_ReleaseString14_41A4C0(ctx); }
DECOMP_FUNC(0041A4D0) { decomp::BroLvl_prologue_Unwind_ReleaseString14_41A4D0(ctx); }
DECOMP_FUNC(0041A4E0) { decomp::BroLvl_prologue_Unwind_ReleaseString14_41A4E0(ctx); }
DECOMP_FUNC(0041A4F0) { decomp::BroLvl_prologue_Unwind_ReleaseString14_41A4F0(ctx); }
DECOMP_FUNC(0041A500) { decomp::BroLvl_prologue_Unwind_ReleaseString14_41A500(ctx); }
DECOMP_FUNC(0041A510) { decomp::BroLvl_prologue_Nop_41A510(ctx); }
DECOMP_FUNC(0041A520) { decomp::BroLvl_prologue_Nop_41A520(ctx); }
DECOMP_FUNC(0041A530) { decomp::BroLvl_prologue_Nop_41A530(ctx); }
DECOMP_FUNC(0041A540) { decomp::BroLvl_prologue_Nop_41A540(ctx); }
DECOMP_FUNC(0041A550) { decomp::BroLvl_prologue_Nop_41A550(ctx); }
DECOMP_FUNC(0041A560) { decomp::BroLvl_prologue_Nop_41A560(ctx); }
DECOMP_FUNC(0041A6D0) { decomp::BroLvl_prologue_Nop_41A6D0(ctx); }
DECOMP_FUNC(0041A6E0) { decomp::BroLvl_prologue_Nop_41A6E0(ctx); }
DECOMP_FUNC(0041A6F0) { decomp::BroLvl_prologue_Nop_41A6F0(ctx); }
DECOMP_FUNC(0041A760) { decomp::BroLvl_prologue_Nop_41A760(ctx); }
DECOMP_FUNC(0041A770) { decomp::BroLvl_prologue_Nop_41A770(ctx); }
DECOMP_FUNC(0041A780) { decomp::BroLvl_prologue_EmptyThread_41A780(ctx); }
DECOMP_FUNC(0041A790) { decomp::BroLvl_prologue_Nop_41A790(ctx); }
DECOMP_FUNC(0041A7A0) { decomp::BroLvl_prologue_Nop_41A7A0(ctx); }
DECOMP_FUNC(0041A9E0) { decomp::BroLvl_prologue_Nop_41A9E0(ctx); }
DECOMP_FUNC(0041A9F0) { decomp::BroLvl_prologue_Nop_41A9F0(ctx); }
DECOMP_FUNC(0041B7F0) { decomp::BroLvl_prologue_LevelApi_Empty74(ctx); }
DECOMP_FUNC(0041B880) { decomp::BroLvl_prologue_LevelApi_False70(ctx); }
DECOMP_FUNC(0041B9E0) { decomp::BroLvl_prologue_LevelApi_Nop68(ctx); }
DECOMP_FUNC(0041B9F0) { decomp::BroLvl_prologue_LevelApi_Nop64(ctx); }
DECOMP_FUNC(0041BA50) { decomp::BroLvl_prologue_LevelApi_Nop88(ctx); }
DECOMP_FUNC(00422C00) { decomp::BroLvl_prologue_InitEntKey434381BD(ctx); }
DECOMP_FUNC(00422E50) { decomp::BroLvl_prologue_InitEntKeyFD2768EA(ctx); }
DECOMP_FUNC(00432CD0) { decomp::BroLvl_prologue_GetEntKey78250ED9(ctx); }
DECOMP_FUNC(00432D00) { decomp::BroLvl_prologue_GetEntArrayFE9BB316(ctx); }
DECOMP_FUNC(0043D320) { decomp::BroLvl_prologue_PushEntArrayFE9BB316(ctx); }
DECOMP_FUNC(00441860) { decomp::BroLvl_prologue_SwapLodModelDefault(ctx); }
DECOMP_FUNC(00448F80) { decomp::BroLvl_prologue_DistantFlakFxOnLevel(ctx); }
DECOMP_FUNC(004533D0) { decomp::BroLvl_prologue_SetVarAccessors(ctx); }
DECOMP_FUNC(00458E40) { decomp::BroLvl_prologue_Value12_Clone(ctx); }
DECOMP_FUNC(00458E70) { decomp::BroLvl_prologue_String_Clone(ctx); }
DECOMP_FUNC(00458EC0) { decomp::BroLvl_prologue_Value_Nop(ctx); }
DECOMP_FUNC(00458ED0) { decomp::BroLvl_prologue_FloatBits(ctx); }
DECOMP_FUNC(00458EF0) { decomp::BroLvl_prologue_Value28_Clone(ctx); }
DECOMP_FUNC(00458F20) { decomp::BroLvl_prologue_Value_Free(ctx); }
DECOMP_FUNC(00458F30) { decomp::BroLvl_prologue_Value_Identity(ctx); }
DECOMP_FUNC(00458FC0) { decomp::BroLvl_prologue_SetVtable7F48C4(ctx); }
DECOMP_FUNC(00458FD0) { decomp::BroLvl_prologue_ReleaseStrings4C(ctx); }
DECOMP_FUNC(0045A370) { decomp::BroLvl_prologue_ReleaseStringC(ctx); }
DECOMP_FUNC(0045A4E0) { decomp::BroLvl_prologue_ZeroTenWords(ctx); }
DECOMP_FUNC(0045BC10) { decomp::BroLvl_prologue_ReleaseArgString(ctx); }
DECOMP_FUNC(0045BC80) { decomp::BroLvl_prologue_FreeNamedValue(ctx); }
DECOMP_FUNC(0045BD90) { decomp::BroLvl_prologue_Return2(ctx); }
DECOMP_FUNC(0045BDA0) { decomp::BroLvl_prologue_DeletingDtor7F48C4(ctx); }
DECOMP_FUNC(0045BE00) { decomp::BroLvl_prologue_Dtor_String14(ctx); }
DECOMP_FUNC(0045BE50) { decomp::BroLvl_prologue_SetVtable7F48D4(ctx); }
DECOMP_FUNC(0045BF80) { decomp::BroLvl_prologue_Dtor_StringC(ctx); }
DECOMP_FUNC(0045BFD0) { decomp::BroLvl_prologue_Dtor_String1C(ctx); }
DECOMP_FUNC(0045C060) { decomp::BroLvl_prologue_Dtor_String10(ctx); }
DECOMP_FUNC(0045C0D0) { decomp::BroLvl_prologue_Dtor_String18(ctx); }
DECOMP_FUNC(0045CA40) { decomp::BroLvl_prologue_NewListHead18(ctx); }
DECOMP_FUNC(0045CA60) { decomp::BroLvl_prologue_NewListHead10(ctx); }
DECOMP_FUNC(0045CA80) { decomp::BroLvl_prologue_NewListHead34(ctx); }
DECOMP_FUNC(0045CAA0) { decomp::BroLvl_prologue_NewPairNode(ctx); }
DECOMP_FUNC(0045CB50) { decomp::BroLvl_prologue_DynArray_CopyCtor(ctx); }
DECOMP_FUNC(0045CB70) { decomp::BroLvl_prologue_DynArray_At_Resize(ctx); }
DECOMP_FUNC(0045CDB0) { decomp::BroLvl_prologue_DynArrayString_At(ctx); }
DECOMP_FUNC(0045CEB0) { decomp::BroLvl_prologue_DynArrayInt0_At(ctx); }
DECOMP_FUNC(0045CEE0) { decomp::BroLvl_prologue_DynArrayIntNeg1_At(ctx); }
DECOMP_FUNC(0045CF10) { decomp::BroLvl_prologue_DynArray4_At(ctx); }
DECOMP_FUNC(0045E330) { decomp::BroLvl_prologue_FreeBoxedArray(ctx); }
DECOMP_FUNC(0045E5D0) { decomp::BroLvl_prologue_UninitFillN(ctx); }
DECOMP_FUNC(0045E770) { decomp::BroLvl_prologue_FreeDataC(ctx); }
DECOMP_FUNC(0045E780) { decomp::BroLvl_prologue_DynArray_Clear(ctx); }
DECOMP_FUNC(0045F220) { decomp::BroLvl_prologue_HashMap2_Dtor(ctx); }
DECOMP_FUNC(0045F340) { decomp::BroLvl_prologue_HashMap2_DtorAtC(ctx); }
DECOMP_FUNC(0045F350) { decomp::BroLvl_prologue_HashMap1_DtorAtC(ctx); }
DECOMP_FUNC(0045F5F0) { decomp::BroLvl_prologue_HashMap3_DtorAtC(ctx); }
DECOMP_FUNC(0045F600) { decomp::BroLvl_prologue_HashMap4_DtorAtC(ctx); }
DECOMP_FUNC(004610D0) { decomp::BroLvl_prologue_Map460370_At8(ctx); }
DECOMP_FUNC(004614D0) { decomp::BroLvl_prologue_Map4610E0_At8(ctx); }
DECOMP_FUNC(004614E0) { decomp::BroLvl_prologue_HashMap6_DtorAtC(ctx); }
DECOMP_FUNC(004614F0) { decomp::BroLvl_prologue_HashMap5_DtorAtC(ctx); }
DECOMP_FUNC(00464E60) { decomp::BroLvl_prologue_VarsA_Set(ctx); }
DECOMP_FUNC(00464EA0) { decomp::BroLvl_prologue_VarsA_Get(ctx); }
DECOMP_FUNC(00464F20) { decomp::BroLvl_prologue_VarsB_GetFloat(ctx); }
DECOMP_FUNC(00464F50) { decomp::BroLvl_prologue_VarsC_Set(ctx); }
DECOMP_FUNC(00464F90) { decomp::BroLvl_prologue_VarsC_Get(ctx); }
DECOMP_FUNC(00465120) { decomp::BroLvl_prologue_VarsD_Set(ctx); }
DECOMP_FUNC(00465160) { decomp::BroLvl_prologue_VarsD_Get(ctx); }
DECOMP_FUNC(004651E0) { decomp::BroLvl_prologue_VarsE_GetFloat(ctx); }
DECOMP_FUNC(00465210) { decomp::BroLvl_prologue_VarsF_Set(ctx); }
DECOMP_FUNC(00465250) { decomp::BroLvl_prologue_VarsF_Get(ctx); }
DECOMP_FUNC(00465650) { decomp::BroLvl_prologue_HashMap19_DtorAtC(ctx); }
DECOMP_FUNC(00465670) { decomp::BroLvl_prologue_HashMap20_DtorAtC(ctx); }
