// script / DRAGEETH mission section, agent 1 round 60: the drageeth level script's functions whose code is the same, instruction
// for instruction, as a PROLOGUE or ORAN function decompiled in rounds 38-48 (only the addresses differ: the section's own
// callees, globals, keys and vtables), drafted by tools/decomp/draft.py and reviewed against the game's listing (each
// line keeps the instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_drageeth_Nop_78F800 (0078F800): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_drageeth_Nop_78F800(X86Context& c) {
    return Ret(c);  // 0078F800 ret
}

// BroLvl_drageeth_Nop_78F810 (0078F810): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_drageeth_Nop_78F810(X86Context& c) {
    return Ret(c);  // 0078F810 ret
}

// BroLvl_drageeth_LevelApi_Empty74 (0078F820): the level callback at +0x74: a tail jump to BroScr_EmptyFunc_77 (0x124AA0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_drageeth_LevelApi_Empty74(X86Context& c) {
    return Jump(c, 0x00124AA0);  // 0078F820 jmp 0x00124AA0
}

// BroLvl_drageeth_LevelApi_Empty74_78F830 (0078F830): the level callback at +0x74: a tail jump to 0x124BC0 (0x124BC0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_drageeth_LevelApi_Empty74_78F830(X86Context& c) {
    return Jump(c, 0x00124BC0);  // 0078F830 jmp 0x00124BC0
}

// BroLvl_drageeth_LevelApi_BothTrue (0078F840): the level callback at +0x5C: BroScr_ReturnTrue_2 (0x124BD0) called twice, al 1 when the second answers true (its low byte not 0), else 0 (the same code as BroLvl_prologue_LevelApi_BothTrue, 0x0041B890, of PROLOGUE)
void BroLvl_drageeth_LevelApi_BothTrue(X86Context& c) {
    CallAt(c, 0x00124BD0, 0x0078F845);  // 0078F840 call 0x00124BD0
    CallAt(c, 0x00124BD0, 0x0078F84A);  // 0078F845 call 0x00124BD0
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 0078F84C setnz al
    return Ret(c);  // 0078F84F ret
}

// BroLvl_drageeth_Nop_78F8F0 (0078F8F0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_drageeth_Nop_78F8F0(X86Context& c) {
    return Ret(c);  // 0078F8F0 ret
}

// BroLvl_drageeth_Nop_78F900 (0078F900): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_drageeth_Nop_78F900(X86Context& c) {
    return Ret(c);  // 0078F900 ret
}

// BroLvl_drageeth_Nop_78F910 (0078F910): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_drageeth_Nop_78F910(X86Context& c) {
    return Ret(c);  // 0078F910 ret
}

// BroLvl_drageeth_EntDelete (00791210): (ent) a tail jump to the script interface's 0x92250C (the entity deleted) (the same code as BroLvl_oran_EntDelete, 0x0046BA90, of ORAN)
void BroLvl_drageeth_EntDelete(X86Context& c) {
    return Jump(c, R32(0x92250Cu));  // 00791210 jmp [0x0092250C]
}

// ScrField_C8CE86D6_DRAGEETH (00792730): (ent) key 0xC8CE86D6 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_C8CE86D6_DRAGEETH(X86Context& c) {
    Push(c, c.ecx);  // 00792730 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00792731 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00792735 push esi
    Push(c, c.eax);  // 00792736 push eax
    CallAt(c, 0x0011DB20, 0x0079273C);  // 00792737 call 0x0011DB20
    c.esi = c.eax;  // 0079273C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0079273E add esp, 0x04
    if (c.esi == 0) {  // 00792743 jnz 0x0079274A
        c.esi = 0x922E94u;  // 00792745 mov esi, 0x922E94
    }
    Push(c, 0xC8CE86D6u);  // 0079274A push 0xC8CE86D6
    c.ecx = c.esi;  // 0079274F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00792756);  // 00792751 call 0x0011DB70
    if (c.eax == 0) {  // 00792758 jnz 0x00792775
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0079275A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00792760 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00792764 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00792768 push edx
        Push(c, 0xC8CE86D6u);  // 00792769 push 0xC8CE86D6
        c.ecx = c.esi;  // 0079276E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00792775);  // 00792770 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00792775 pop esi
    c.ecx = Pop(c);  // 00792776 pop ecx
    return Ret(c);  // 00792777 ret
}

// ScrField_D4D42A1D_DRAGEETH (00792780): (ent) key 0xD4D42A1D of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_D4D42A1D_DRAGEETH(X86Context& c) {
    Push(c, c.ecx);  // 00792780 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00792781 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00792785 push esi
    Push(c, c.eax);  // 00792786 push eax
    CallAt(c, 0x0011DB20, 0x0079278C);  // 00792787 call 0x0011DB20
    c.esi = c.eax;  // 0079278C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0079278E add esp, 0x04
    if (c.esi == 0) {  // 00792793 jnz 0x0079279A
        c.esi = 0x922E94u;  // 00792795 mov esi, 0x922E94
    }
    Push(c, 0xD4D42A1Du);  // 0079279A push 0xD4D42A1D
    c.ecx = c.esi;  // 0079279F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007927A6);  // 007927A1 call 0x0011DB70
    if (c.eax == 0) {  // 007927A8 jnz 0x007927C5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 007927AA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 007927B0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 007927B4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 007927B8 push edx
        Push(c, 0xD4D42A1Du);  // 007927B9 push 0xD4D42A1D
        c.ecx = c.esi;  // 007927BE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x007927C5);  // 007927C0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 007927C5 pop esi
    c.ecx = Pop(c);  // 007927C6 pop ecx
    return Ret(c);  // 007927C7 ret
}

// ScrField_CC9734DC_DRAGEETH (007927D0): (ent) key 0xCC9734DC of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_CC9734DC_DRAGEETH(X86Context& c) {
    Push(c, c.ecx);  // 007927D0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 007927D1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 007927D5 push esi
    Push(c, c.eax);  // 007927D6 push eax
    CallAt(c, 0x0011DB20, 0x007927DC);  // 007927D7 call 0x0011DB20
    c.esi = c.eax;  // 007927DC mov esi, eax
    c.esp = c.esp + 0x4u;  // 007927DE add esp, 0x04
    if (c.esi == 0) {  // 007927E3 jnz 0x007927EA
        c.esi = 0x922E94u;  // 007927E5 mov esi, 0x922E94
    }
    Push(c, 0xCC9734DCu);  // 007927EA push 0xCC9734DC
    c.ecx = c.esi;  // 007927EF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007927F6);  // 007927F1 call 0x0011DB70
    if (c.eax == 0) {  // 007927F8 jnz 0x0079280F
        c.ecx = c.esp + 0x4u;  // 007927FA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 007927FE push ecx
        Push(c, 0xCC9734DCu);  // 007927FF push 0xCC9734DC
        c.ecx = c.esi;  // 00792804 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 00792806 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0079280F);  // 0079280A call 0x00458E10
    }
    c.esi = Pop(c);  // 0079280F pop esi
    c.ecx = Pop(c);  // 00792810 pop ecx
    return Ret(c);  // 00792811 ret
}

// ScrField_2E267BEB_DRAGEETH (00792820): (ent) key 0x2E267BEB of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_2E267BEB_DRAGEETH(X86Context& c) {
    Push(c, c.ecx);  // 00792820 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00792821 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00792825 push esi
    Push(c, c.eax);  // 00792826 push eax
    CallAt(c, 0x0011DB20, 0x0079282C);  // 00792827 call 0x0011DB20
    c.esi = c.eax;  // 0079282C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0079282E add esp, 0x04
    if (c.esi == 0) {  // 00792833 jnz 0x0079283A
        c.esi = 0x922E94u;  // 00792835 mov esi, 0x922E94
    }
    Push(c, 0x2E267BEBu);  // 0079283A push 0x2E267BEB
    c.ecx = c.esi;  // 0079283F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00792846);  // 00792841 call 0x0011DB70
    if (c.eax == 0) {  // 00792848 jnz 0x0079285F
        c.ecx = c.esp + 0x4u;  // 0079284A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0079284E push ecx
        Push(c, 0x2E267BEBu);  // 0079284F push 0x2E267BEB
        c.ecx = c.esi;  // 00792854 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 00792856 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0079285F);  // 0079285A call 0x00458E10
    }
    c.esi = Pop(c);  // 0079285F pop esi
    c.ecx = Pop(c);  // 00792860 pop ecx
    return Ret(c);  // 00792861 ret
}

// BroLvl_drageeth_GetEntKey1B231515 (00792870): (ent) the value of key 0x1B231515 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_drageeth_GetEntKey1B231515(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00792870 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00792874 push eax
    CallAt(c, 0x0011DB20, 0x0079287A);  // 00792875 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0079287A add esp, 0x04
    if (c.eax == 0) {  // 0079287F jnz 0x00792886
        c.eax = 0x922E94u;  // 00792881 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 00792886 push 0x1B231515
    c.ecx = c.eax;  // 0079288B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00792892);  // 0079288D call 0x00458DA0
    return Ret(c);  // 00792892 ret
}

// ScrField_0032BC4B_DRAGEETH (007928A0): (ent) key 0x032BC4B of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_0032BC4B_DRAGEETH(X86Context& c) {
    Push(c, c.ecx);  // 007928A0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 007928A1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 007928A5 push esi
    Push(c, c.eax);  // 007928A6 push eax
    CallAt(c, 0x0011DB20, 0x007928AC);  // 007928A7 call 0x0011DB20
    c.esi = c.eax;  // 007928AC mov esi, eax
    c.esp = c.esp + 0x4u;  // 007928AE add esp, 0x04
    if (c.esi == 0) {  // 007928B3 jnz 0x007928BA
        c.esi = 0x922E94u;  // 007928B5 mov esi, 0x922E94
    }
    Push(c, 0x32BC4Bu);  // 007928BA push 0x32BC4B
    c.ecx = c.esi;  // 007928BF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007928C6);  // 007928C1 call 0x0011DB70
    if (c.eax == 0) {  // 007928C8 jnz 0x007928DF
        c.ecx = c.esp + 0x4u;  // 007928CA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 007928CE push ecx
        Push(c, 0x32BC4Bu);  // 007928CF push 0x32BC4B
        c.ecx = c.esi;  // 007928D4 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 007928D6 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x007928DF);  // 007928DA call 0x00458E10
    }
    c.esi = Pop(c);  // 007928DF pop esi
    c.ecx = Pop(c);  // 007928E0 pop ecx
    return Ret(c);  // 007928E1 ret
}

// ScrField_7B6F1CB4_DRAGEETH (007928F0): (ent) key 0x7B6F1CB4 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_7B6F1CB4_DRAGEETH(X86Context& c) {
    Push(c, c.ecx);  // 007928F0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 007928F1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 007928F5 push esi
    Push(c, c.eax);  // 007928F6 push eax
    CallAt(c, 0x0011DB20, 0x007928FC);  // 007928F7 call 0x0011DB20
    c.esi = c.eax;  // 007928FC mov esi, eax
    c.esp = c.esp + 0x4u;  // 007928FE add esp, 0x04
    if (c.esi == 0) {  // 00792903 jnz 0x0079290A
        c.esi = 0x922E94u;  // 00792905 mov esi, 0x922E94
    }
    Push(c, 0x7B6F1CB4u);  // 0079290A push 0x7B6F1CB4
    c.ecx = c.esi;  // 0079290F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00792916);  // 00792911 call 0x0011DB70
    if (c.eax == 0) {  // 00792918 jnz 0x00792935
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0079291A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00792920 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00792924 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00792928 push edx
        Push(c, 0x7B6F1CB4u);  // 00792929 push 0x7B6F1CB4
        c.ecx = c.esi;  // 0079292E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00792935);  // 00792930 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00792935 pop esi
    c.ecx = Pop(c);  // 00792936 pop ecx
    return Ret(c);  // 00792937 ret
}

// ScrField_ED4F70C4_DRAGEETH (00792940): (ent) key 0xED4F70C4 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_ED4F70C4_DRAGEETH(X86Context& c) {
    Push(c, c.ecx);  // 00792940 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00792941 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00792945 push esi
    Push(c, c.eax);  // 00792946 push eax
    CallAt(c, 0x0011DB20, 0x0079294C);  // 00792947 call 0x0011DB20
    c.esi = c.eax;  // 0079294C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0079294E add esp, 0x04
    if (c.esi == 0) {  // 00792953 jnz 0x0079295A
        c.esi = 0x922E94u;  // 00792955 mov esi, 0x922E94
    }
    Push(c, 0xED4F70C4u);  // 0079295A push 0xED4F70C4
    c.ecx = c.esi;  // 0079295F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00792966);  // 00792961 call 0x0011DB70
    if (c.eax == 0) {  // 00792968 jnz 0x00792985
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0079296A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00792970 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00792974 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00792978 push edx
        Push(c, 0xED4F70C4u);  // 00792979 push 0xED4F70C4
        c.ecx = c.esi;  // 0079297E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00792985);  // 00792980 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00792985 pop esi
    c.ecx = Pop(c);  // 00792986 pop ecx
    return Ret(c);  // 00792987 ret
}

// BroLvl_drageeth_LevelApi_AnimHandle (00792990): the level callback at +0x58: (a, hi, b, lo) the function at 0x7925F0 with (a, b, 0, hi << 16 + lo); returns what that returns (the same code as BroLvl_prologue_LevelApi_AnimHandle, 0x0041B9B0, of PROLOGUE)
void BroLvl_drageeth_LevelApi_AnimHandle(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00792990 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x10u);  // 00792994 mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 00792998 mov ecx, [esp+0x0C]
    c.eax = c.eax << 16u;  // 0079299C shl eax, 0x10
    c.eax = c.eax + c.edx;  // 0079299F add eax, edx
    c.edx = R32(c.esp + 0x4u);  // 007929A1 mov edx, [esp+0x04]
    Push(c, c.eax);  // 007929A5 push eax
    Push(c, 0x0u);  // 007929A6 push 0x00
    Push(c, c.ecx);  // 007929A8 push ecx
    Push(c, c.edx);  // 007929A9 push edx
    CallAt(c, 0x007925F0, 0x007929AF);  // 007929AA call 0x007925F0
    c.esp = c.esp + 0x10u;  // 007929AF add esp, 0x10
    return Ret(c);  // 007929B2 ret
}

// BroLvl_drageeth_EntFlagD4D42A1D (00794E80): (esi out, ent) *out = whether the entity is valid (the script interface's 0x922214), has a key table (0x11DB20) and the table's entry D4D42A1D (ScriptKeyTable_Find, else the byte at 0x922ED0) is not 0; out returned (the same code as BroLvl_oran_EntFlag6E4EE086, 0x004705B0, of ORAN)
void BroLvl_drageeth_EntFlagD4D42A1D(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 00794E80 push edi
    c.edi = R32(c.esp + 0x8u);  // 00794E81 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00794E85 push edi
    CallAt(c, R32(0x922214u), 0x00794E8C);  // 00794E86 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00794E8C add esp, 0x04
    if (c.eax != 0) {  // 00794E91 jz 0x00794EA0
        Push(c, c.edi);  // 00794E93 push edi
        CallAt(c, 0x0011DB20, 0x00794E99);  // 00794E94 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00794E99 add esp, 0x04
        if (c.eax != 0) goto loc_00794EA7;  // 00794E9E jnz 0x00794EA7
    }
    W8(c.esi, uint8_t(0x0u));  // 00794EA0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00794EA3 mov eax, esi
    c.edi = Pop(c);  // 00794EA5 pop edi
    return Ret(c);  // 00794EA6 ret
loc_00794EA7:
    Push(c, 0xD4D42A1Du);  // 00794EA7 push 0xD4D42A1D
    c.ecx = c.eax;  // 00794EAC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00794EB3);  // 00794EAE call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00794EB5 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 00794EBB jz 0x00794ECA
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00794EBD mov al, byte ptr [eax]
        SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 00794EC1 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00794EC4 mov byte ptr [esi], al
        c.eax = c.esi;  // 00794EC6 mov eax, esi
        c.edi = Pop(c);  // 00794EC8 pop edi
        return Ret(c);  // 00794EC9 ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 00794ECA mov al, cl
    SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 00794ECE setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00794ED1 mov byte ptr [esi], al
    c.eax = c.esi;  // 00794ED3 mov eax, esi
    c.edi = Pop(c);  // 00794ED5 pop edi
    return Ret(c);  // 00794ED6 ret
}

// ScrField_2E267BEB_IsDefined_DRAGEETH (00794F20): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x2E267BEB naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_stuka_wing_IsDefined_PROLOGUE, 0x00422C90, of PROLOGUE)
void ScrField_2E267BEB_IsDefined_DRAGEETH(X86Context& c) {
    Push(c, c.edi);  // 00794F20 push edi
    c.edi = R32(c.esp + 0x8u);  // 00794F21 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00794F25 push edi
    CallAt(c, R32(0x922214u), 0x00794F2C);  // 00794F26 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00794F2C add esp, 0x04
    if (c.eax != 0) {  // 00794F31 jz 0x00794F40
        Push(c, c.edi);  // 00794F33 push edi
        CallAt(c, 0x0011DB20, 0x00794F39);  // 00794F34 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00794F39 add esp, 0x04
        if (c.eax != 0) goto loc_00794F47;  // 00794F3E jnz 0x00794F47
    }
    W8(c.esi, uint8_t(0x0u));  // 00794F40 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00794F43 mov eax, esi
    c.edi = Pop(c);  // 00794F45 pop edi
    return Ret(c);  // 00794F46 ret
loc_00794F47:
    Push(c, 0x2E267BEBu);  // 00794F47 push 0x2E267BEB
    c.ecx = c.eax;  // 00794F4C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00794F53);  // 00794F4E call 0x0011DB70
    if (c.eax != 0) {  // 00794F55 jz 0x00794F5B
        c.eax = R32(c.eax);  // 00794F57 mov eax, [eax]
        goto loc_00794F5D;  // 00794F59 jmp 0x00794F5D
    }
    c.eax = 0u;  // 00794F5B xor eax, eax
loc_00794F5D:
    Push(c, c.eax);  // 00794F5D push eax
    CallAt(c, R32(0x922214u), 0x00794F64);  // 00794F5E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00794F64 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 00794F69 setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00794F6C mov byte ptr [esi], al
    c.eax = c.esi;  // 00794F6E mov eax, esi
    c.edi = Pop(c);  // 00794F70 pop edi
    return Ret(c);  // 00794F71 ret
}

// ScrField_0032BC4B_IsDefined_DRAGEETH (00794F80): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x032BC4B naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_stuka_wing_IsDefined_PROLOGUE, 0x00422C90, of PROLOGUE)
void ScrField_0032BC4B_IsDefined_DRAGEETH(X86Context& c) {
    Push(c, c.edi);  // 00794F80 push edi
    c.edi = R32(c.esp + 0x8u);  // 00794F81 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00794F85 push edi
    CallAt(c, R32(0x922214u), 0x00794F8C);  // 00794F86 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00794F8C add esp, 0x04
    if (c.eax != 0) {  // 00794F91 jz 0x00794FA0
        Push(c, c.edi);  // 00794F93 push edi
        CallAt(c, 0x0011DB20, 0x00794F99);  // 00794F94 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00794F99 add esp, 0x04
        if (c.eax != 0) goto loc_00794FA7;  // 00794F9E jnz 0x00794FA7
    }
    W8(c.esi, uint8_t(0x0u));  // 00794FA0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00794FA3 mov eax, esi
    c.edi = Pop(c);  // 00794FA5 pop edi
    return Ret(c);  // 00794FA6 ret
loc_00794FA7:
    Push(c, 0x32BC4Bu);  // 00794FA7 push 0x32BC4B
    c.ecx = c.eax;  // 00794FAC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00794FB3);  // 00794FAE call 0x0011DB70
    if (c.eax != 0) {  // 00794FB5 jz 0x00794FBB
        c.eax = R32(c.eax);  // 00794FB7 mov eax, [eax]
        goto loc_00794FBD;  // 00794FB9 jmp 0x00794FBD
    }
    c.eax = 0u;  // 00794FBB xor eax, eax
loc_00794FBD:
    Push(c, c.eax);  // 00794FBD push eax
    CallAt(c, R32(0x922214u), 0x00794FC4);  // 00794FBE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00794FC4 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 00794FC9 setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00794FCC mov byte ptr [esi], al
    c.eax = c.esi;  // 00794FCE mov eax, esi
    c.edi = Pop(c);  // 00794FD0 pop edi
    return Ret(c);  // 00794FD1 ret
}

// BroLvl_drageeth_StartThread796030 (007965C0): a thread of 0x796030 on the level object's (0x9220D8) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_drageeth_StartThread796030(X86Context& c) {
    c.eax = R32(0x9220D8u);  // 007965C0 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 007965C7 jz 0x007965CE
        c.eax = c.eax + 0x4u;  // 007965C9 add eax, 0x04
        goto loc_007965D0;  // 007965CC jmp 0x007965D0
    }
    c.eax = 0u;  // 007965CE xor eax, eax
loc_007965D0:
    c.eax = R32(c.eax);  // 007965D0 mov eax, [eax]
    Push(c, c.ecx);  // 007965D2 push ecx
    c.ecx = c.esp;  // 007965D3 mov ecx, esp
    Push(c, 0x796030u);  // 007965D5 push 0x796030
    Push(c, 0x0u);  // 007965DA push 0x00
    Push(c, 0x0u);  // 007965DC push 0x00
    Push(c, 0x0u);  // 007965DE push 0x00
    Push(c, 0x0u);  // 007965E0 push 0x00
    W32(c.ecx, c.eax);  // 007965E2 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x007965E9);  // 007965E4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 007965E9 add esp, 0x18
    return Ret(c);  // 007965EC ret
}

// BroLvl_drageeth_GetEntKey5E241A2A (00797FF0): (ent) the value of key 0x5E241A2A in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_drageeth_GetEntKey5E241A2A(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00797FF0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00797FF4 push eax
    CallAt(c, 0x0011DB20, 0x00797FFA);  // 00797FF5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00797FFA add esp, 0x04
    if (c.eax == 0) {  // 00797FFF jnz 0x00798006
        c.eax = 0x922E94u;  // 00798001 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 00798006 push 0x5E241A2A
    c.ecx = c.eax;  // 0079800B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00798012);  // 0079800D call 0x0045CD50
    return Ret(c);  // 00798012 ret
}

// ScrField_5E241A2A_IsDefined_DRAGEETH (00798020): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x5E241A2A naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_targets_IsDefined_PROLOGUE, 0x00432D30, of PROLOGUE)
void ScrField_5E241A2A_IsDefined_DRAGEETH(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 00798020 sub esp, 0x0C
    Push(c, c.edi);  // 00798023 push edi
    c.edi = R32(c.esp + 0x14u);  // 00798024 mov edi, [esp+0x14]
    Push(c, c.edi);  // 00798028 push edi
    CallAt(c, R32(0x922214u), 0x0079802F);  // 00798029 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0079802F add esp, 0x04
    if (c.eax != 0) {  // 00798034 jz 0x00798043
        Push(c, c.edi);  // 00798036 push edi
        CallAt(c, 0x0011DB20, 0x0079803C);  // 00798037 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0079803C add esp, 0x04
        if (c.eax != 0) goto loc_0079804D;  // 00798041 jnz 0x0079804D
    }
    W8(c.esi, uint8_t(0x0u));  // 00798043 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00798046 mov eax, esi
    c.edi = Pop(c);  // 00798048 pop edi
    c.esp = c.esp + 0xCu;  // 00798049 add esp, 0x0C
    return Ret(c);  // 0079804C ret
loc_0079804D:
    Push(c, 0x5E241A2Au);  // 0079804D push 0x5E241A2A
    c.ecx = c.esp + 0x8u;  // 00798052 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00798056 push ecx
    c.ecx = c.eax;  // 00798057 mov ecx, eax
    CallAt(c, 0x0045CD00, 0x0079805E);  // 00798059 call 0x0045CD00
    c.edi = R32(c.eax + 0x4u);  // 0079805E mov edi, [eax+0x04]
    SetLow8(c.eax, (c.edi != 0) ? 1u : 0u);  // 00798063 setnz al
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 00798068 mov eax, [esp+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 0079806C setnz dl
    ua = c.eax;
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00798071 mov byte ptr [esi], dl
    if (ua != 0) {  // 00798073 jz 0x0079807E
        Push(c, c.eax);  // 00798075 push eax
        CallAt(c, 0x002F5E10, 0x0079807B);  // 00798076 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0079807B add esp, 0x04
    }
    c.eax = c.esi;  // 0079807E mov eax, esi
    c.edi = Pop(c);  // 00798080 pop edi
    c.esp = c.esp + 0xCu;  // 00798081 add esp, 0x0C
    return Ret(c);  // 00798084 ret
}

// BroLvl_drageeth_GetEntKeyC5121AEE (00798090): (ent) the value of key 0xC5121AEE in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_drageeth_GetEntKeyC5121AEE(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00798090 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00798094 push eax
    CallAt(c, 0x0011DB20, 0x0079809A);  // 00798095 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0079809A add esp, 0x04
    if (c.eax == 0) {  // 0079809F jnz 0x007980A6
        c.eax = 0x922E94u;  // 007980A1 mov eax, 0x922E94
    }
    Push(c, 0xC5121AEEu);  // 007980A6 push 0xC5121AEE
    c.ecx = c.eax;  // 007980AB mov ecx, eax
    CallAt(c, 0x0045CD50, 0x007980B2);  // 007980AD call 0x0045CD50
    return Ret(c);  // 007980B2 ret
}

// BroLvl_drageeth_GetEntKey0001CD93 (0079C310): (ent) the value of key 0x0001CD93 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x602A40 (0x602A40) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_drageeth_GetEntKey0001CD93(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0079C310 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0079C314 push eax
    CallAt(c, 0x0011DB20, 0x0079C31A);  // 0079C315 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0079C31A add esp, 0x04
    if (c.eax == 0) {  // 0079C31F jnz 0x0079C326
        c.eax = 0x922E94u;  // 0079C321 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 0079C326 push 0x1CD93
    c.ecx = c.eax;  // 0079C32B mov ecx, eax
    CallAt(c, 0x00602A40, 0x0079C332);  // 0079C32D call 0x00602A40
    return Ret(c);  // 0079C332 ret
}

// BroLvl_drageeth_StartThreads792D30 (0079C9B0): threads of 0x792D30 and 0x7992F0 on the level object's (0x9220D8) entity (+4, Scr_AddThreadImport) (the same code as BroLvl_oran_StartThreads4778E0, 0x0049F690, of ORAN)
void BroLvl_drageeth_StartThreads792D30(X86Context& c) {
    c.eax = R32(0x9220D8u);  // 0079C9B0 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 0079C9B7 jz 0x0079C9BE
        c.ecx = c.eax + 0x4u;  // 0079C9B9 lea ecx, [eax+0x04]
        goto loc_0079C9C0;  // 0079C9BC jmp 0x0079C9C0
    }
    c.ecx = 0u;  // 0079C9BE xor ecx, ecx
loc_0079C9C0:
    Push(c, c.ecx);  // 0079C9C0 push ecx
    c.ecx = R32(c.ecx);  // 0079C9C1 mov ecx, [ecx]
    c.eax = c.esp;  // 0079C9C3 mov eax, esp
    Push(c, 0x792D30u);  // 0079C9C5 push 0x792D30
    Push(c, 0x0u);  // 0079C9CA push 0x00
    Push(c, 0x0u);  // 0079C9CC push 0x00
    Push(c, 0x0u);  // 0079C9CE push 0x00
    Push(c, 0x0u);  // 0079C9D0 push 0x00
    W32(c.eax, c.ecx);  // 0079C9D2 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0079C9D9);  // 0079C9D4 call 0x0011A910
    c.eax = R32(0x9220D8u);  // 0079C9D9 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079C9DE add esp, 0x18
    if (c.eax != 0) {  // 0079C9E3 jz 0x0079C9EA
        c.eax = c.eax + 0x4u;  // 0079C9E5 add eax, 0x04
        goto loc_0079C9EC;  // 0079C9E8 jmp 0x0079C9EC
    }
    c.eax = 0u;  // 0079C9EA xor eax, eax
loc_0079C9EC:
    c.edx = R32(c.eax);  // 0079C9EC mov edx, [eax]
    Push(c, c.ecx);  // 0079C9EE push ecx
    c.ecx = c.esp;  // 0079C9EF mov ecx, esp
    Push(c, 0x7992F0u);  // 0079C9F1 push 0x7992F0
    Push(c, 0x0u);  // 0079C9F6 push 0x00
    Push(c, 0x0u);  // 0079C9F8 push 0x00
    Push(c, 0x0u);  // 0079C9FA push 0x00
    Push(c, 0x0u);  // 0079C9FC push 0x00
    W32(c.ecx, c.edx);  // 0079C9FE mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0079CA05);  // 0079CA00 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0079CA05 add esp, 0x18
    return Ret(c);  // 0079CA08 ret
}

// BroLvl_drageeth_StartThreads79D9A0 (0079DB70): threads of 0x79D9A0 and 0x7973E0 on the level object's (0x9220D8) entity (+4, Scr_AddThreadImport) (the same code as BroLvl_oran_StartThreads4778E0, 0x0049F690, of ORAN)
void BroLvl_drageeth_StartThreads79D9A0(X86Context& c) {
    c.eax = R32(0x9220D8u);  // 0079DB70 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 0079DB77 jz 0x0079DB7E
        c.ecx = c.eax + 0x4u;  // 0079DB79 lea ecx, [eax+0x04]
        goto loc_0079DB80;  // 0079DB7C jmp 0x0079DB80
    }
    c.ecx = 0u;  // 0079DB7E xor ecx, ecx
loc_0079DB80:
    Push(c, c.ecx);  // 0079DB80 push ecx
    c.ecx = R32(c.ecx);  // 0079DB81 mov ecx, [ecx]
    c.eax = c.esp;  // 0079DB83 mov eax, esp
    Push(c, 0x79D9A0u);  // 0079DB85 push 0x79D9A0
    Push(c, 0x0u);  // 0079DB8A push 0x00
    Push(c, 0x0u);  // 0079DB8C push 0x00
    Push(c, 0x0u);  // 0079DB8E push 0x00
    Push(c, 0x0u);  // 0079DB90 push 0x00
    W32(c.eax, c.ecx);  // 0079DB92 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0079DB99);  // 0079DB94 call 0x0011A910
    c.eax = R32(0x9220D8u);  // 0079DB99 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079DB9E add esp, 0x18
    if (c.eax != 0) {  // 0079DBA3 jz 0x0079DBAA
        c.eax = c.eax + 0x4u;  // 0079DBA5 add eax, 0x04
        goto loc_0079DBAC;  // 0079DBA8 jmp 0x0079DBAC
    }
    c.eax = 0u;  // 0079DBAA xor eax, eax
loc_0079DBAC:
    c.edx = R32(c.eax);  // 0079DBAC mov edx, [eax]
    Push(c, c.ecx);  // 0079DBAE push ecx
    c.ecx = c.esp;  // 0079DBAF mov ecx, esp
    Push(c, 0x7973E0u);  // 0079DBB1 push 0x7973E0
    Push(c, 0x0u);  // 0079DBB6 push 0x00
    Push(c, 0x0u);  // 0079DBB8 push 0x00
    Push(c, 0x0u);  // 0079DBBA push 0x00
    Push(c, 0x0u);  // 0079DBBC push 0x00
    W32(c.ecx, c.edx);  // 0079DBBE mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0079DBC5);  // 0079DBC0 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0079DBC5 add esp, 0x18
    return Ret(c);  // 0079DBC8 ret
}

// BroLvl_drageeth_StartThread799D90 (0079DBD0): a thread of 0x799D90 on the level object's (0x9220D8) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_drageeth_StartThread799D90(X86Context& c) {
    c.eax = R32(0x9220D8u);  // 0079DBD0 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 0079DBD7 jz 0x0079DBDE
        c.eax = c.eax + 0x4u;  // 0079DBD9 add eax, 0x04
        goto loc_0079DBE0;  // 0079DBDC jmp 0x0079DBE0
    }
    c.eax = 0u;  // 0079DBDE xor eax, eax
loc_0079DBE0:
    c.eax = R32(c.eax);  // 0079DBE0 mov eax, [eax]
    Push(c, c.ecx);  // 0079DBE2 push ecx
    c.ecx = c.esp;  // 0079DBE3 mov ecx, esp
    Push(c, 0x799D90u);  // 0079DBE5 push 0x799D90
    Push(c, 0x0u);  // 0079DBEA push 0x00
    Push(c, 0x0u);  // 0079DBEC push 0x00
    Push(c, 0x0u);  // 0079DBEE push 0x00
    Push(c, 0x0u);  // 0079DBF0 push 0x00
    W32(c.ecx, c.eax);  // 0079DBF2 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0079DBF9);  // 0079DBF4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0079DBF9 add esp, 0x18
    return Ret(c);  // 0079DBFC ret
}

// BroLvl_drageeth_StartThread79CF00 (0079DFB0): a thread of 0x79CF00 on the level object's (0x9220D8) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_drageeth_StartThread79CF00(X86Context& c) {
    c.eax = R32(0x9220D8u);  // 0079DFB0 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 0079DFB7 jz 0x0079DFBE
        c.eax = c.eax + 0x4u;  // 0079DFB9 add eax, 0x04
        goto loc_0079DFC0;  // 0079DFBC jmp 0x0079DFC0
    }
    c.eax = 0u;  // 0079DFBE xor eax, eax
loc_0079DFC0:
    c.eax = R32(c.eax);  // 0079DFC0 mov eax, [eax]
    Push(c, c.ecx);  // 0079DFC2 push ecx
    c.ecx = c.esp;  // 0079DFC3 mov ecx, esp
    Push(c, 0x79CF00u);  // 0079DFC5 push 0x79CF00
    Push(c, 0x0u);  // 0079DFCA push 0x00
    Push(c, 0x0u);  // 0079DFCC push 0x00
    Push(c, 0x0u);  // 0079DFCE push 0x00
    Push(c, 0x0u);  // 0079DFD0 push 0x00
    W32(c.ecx, c.eax);  // 0079DFD2 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0079DFD9);  // 0079DFD4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0079DFD9 add esp, 0x18
    return Ret(c);  // 0079DFDC ret
}

// BroLvl_drageeth_GetEntKeyCBA2ABE2 (007A1D50): (ent) the value of key 0xCBA2ABE2 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x4E9B30 (0x4E9B30) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_drageeth_GetEntKeyCBA2ABE2(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 007A1D50 mov eax, [esp+0x04]
    Push(c, c.eax);  // 007A1D54 push eax
    CallAt(c, 0x0011DB20, 0x007A1D5A);  // 007A1D55 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A1D5A add esp, 0x04
    if (c.eax == 0) {  // 007A1D5F jnz 0x007A1D66
        c.eax = 0x922E94u;  // 007A1D61 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 007A1D66 push 0xCBA2ABE2
    c.ecx = c.eax;  // 007A1D6B mov ecx, eax
    CallAt(c, 0x004E9B30, 0x007A1D72);  // 007A1D6D call 0x004E9B30
    return Ret(c);  // 007A1D72 ret
}

// BroLvl_drageeth_SetVarAccessors (007A6FB0): (table) the level variable accessors put in the table's slots +0x14 to +0x50 (0x7A9450 to 0x7A99A0) (the same code as BroLvl_prologue_SetVarAccessors, 0x004533D0, of PROLOGUE)
void BroLvl_drageeth_SetVarAccessors(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 007A6FB0 mov eax, [esp+0x04]
    W32(c.eax + 0x14u, 0x7A9450u);  // 007A6FB4 mov dword ptr [eax+0x14], 0x7A9450
    W32(c.eax + 0x18u, 0x7A9510u);  // 007A6FBB mov dword ptr [eax+0x18], 0x7A9510
    W32(c.eax + 0x1Cu, 0x7A95B0u);  // 007A6FC2 mov dword ptr [eax+0x1C], 0x7A95B0
    W32(c.eax + 0x20u, 0x7A95F0u);  // 007A6FC9 mov dword ptr [eax+0x20], 0x7A95F0
    W32(c.eax + 0x24u, 0x7A9620u);  // 007A6FD0 mov dword ptr [eax+0x24], 0x7A9620
    W32(c.eax + 0x28u, 0x7A9670u);  // 007A6FD7 mov dword ptr [eax+0x28], 0x7A9670
    W32(c.eax + 0x2Cu, 0x7A96A0u);  // 007A6FDE mov dword ptr [eax+0x2C], 0x7A96A0
    W32(c.eax + 0x30u, 0x7A96E0u);  // 007A6FE5 mov dword ptr [eax+0x30], 0x7A96E0
    W32(c.eax + 0x34u, 0x7A9710u);  // 007A6FEC mov dword ptr [eax+0x34], 0x7A9710
    W32(c.eax + 0x38u, 0x7A97D0u);  // 007A6FF3 mov dword ptr [eax+0x38], 0x7A97D0
    W32(c.eax + 0x3Cu, 0x7A9870u);  // 007A6FFA mov dword ptr [eax+0x3C], 0x7A9870
    W32(c.eax + 0x40u, 0x7A98B0u);  // 007A7001 mov dword ptr [eax+0x40], 0x7A98B0
    W32(c.eax + 0x44u, 0x7A98E0u);  // 007A7008 mov dword ptr [eax+0x44], 0x7A98E0
    W32(c.eax + 0x48u, 0x7A9930u);  // 007A700F mov dword ptr [eax+0x48], 0x7A9930
    W32(c.eax + 0x4Cu, 0x7A9960u);  // 007A7016 mov dword ptr [eax+0x4C], 0x7A9960
    W32(c.eax + 0x50u, 0x7A99A0u);  // 007A701D mov dword ptr [eax+0x50], 0x7A99A0
    return Ret(c);  // 007A7024 ret
}

// BroLvl_drageeth_Shutdown (007A72B0): the objects at 0x9220E0 and 0x9220E4, when there are any, deleted (their deleting destructor, flag 1); the words 0x9220D8, 0x9220DC, 0x9220E0, 0x9220E4, 0x922EE0, 0x922EE4, 0x922EF8 and 0x922EFC cleared; the twelve static hash maps destroyed (the section's StaticHashMap_..._CreateOrDestroy_DRAGEETH functions with 1) (the same code as BroLvl_oran_Shutdown, 0x004A6E10, of ORAN)
void BroLvl_drageeth_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x9220E0u);  // 007A72B0 mov ecx, [0x009220E0]
    Push(c, c.esi);  // 007A72B6 push esi
    c.esi = 0u;  // 007A72B7 xor esi, esi
    if (c.ecx != c.esi) {  // 007A72BB jz 0x007A72C3
        c.eax = R32(c.ecx);  // 007A72BD mov eax, [ecx]
        Push(c, 0x1u);  // 007A72BF push 0x01
        CallAt(c, R32(c.eax), 0x007A72C3);  // 007A72C1 call [eax]
    }
    c.ecx = R32(0x9220E4u);  // 007A72C3 mov ecx, [0x009220E4]
    ua = c.ecx; ub = c.esi;
    W32(0x9220E0u, c.esi);  // 007A72CB mov [0x009220E0], esi
    W32(0x9220D8u, c.esi);  // 007A72D1 mov [0x009220D8], esi
    W32(0x922EF8u, c.esi);  // 007A72D7 mov [0x00922EF8], esi
    W32(0x922EE0u, c.esi);  // 007A72DD mov [0x00922EE0], esi
    if (ua != ub) {  // 007A72E3 jz 0x007A72EB
        c.edx = R32(c.ecx);  // 007A72E5 mov edx, [ecx]
        Push(c, 0x1u);  // 007A72E7 push 0x01
        CallAt(c, R32(c.edx), 0x007A72EB);  // 007A72E9 call [edx]
    }
    Push(c, 0x1u);  // 007A72EB push 0x01
    W32(0x9220E4u, c.esi);  // 007A72ED mov [0x009220E4], esi
    W32(0x9220DCu, c.esi);  // 007A72F3 mov [0x009220DC], esi
    W32(0x922EFCu, c.esi);  // 007A72F9 mov [0x00922EFC], esi
    W32(0x922EE4u, c.esi);  // 007A72FF mov [0x00922EE4], esi
    CallAt(c, 0x007A8ED0, 0x007A730A);  // 007A7305 call 0x007A8ED0
    Push(c, 0x1u);  // 007A730A push 0x01
    CallAt(c, 0x007A99D0, 0x007A7311);  // 007A730C call 0x007A99D0
    Push(c, 0x1u);  // 007A7311 push 0x01
    CallAt(c, 0x007A9A80, 0x007A7318);  // 007A7313 call 0x007A9A80
    Push(c, 0x1u);  // 007A7318 push 0x01
    CallAt(c, 0x007A8F80, 0x007A731F);  // 007A731A call 0x007A8F80
    Push(c, 0x1u);  // 007A731F push 0x01
    CallAt(c, 0x007A9030, 0x007A7326);  // 007A7321 call 0x007A9030
    Push(c, 0x1u);  // 007A7326 push 0x01
    CallAt(c, 0x007A90E0, 0x007A732D);  // 007A7328 call 0x007A90E0
    Push(c, 0x1u);  // 007A732D push 0x01
    CallAt(c, 0x007A9190, 0x007A7334);  // 007A732F call 0x007A9190
    Push(c, 0x1u);  // 007A7334 push 0x01
    CallAt(c, 0x007A9B30, 0x007A733B);  // 007A7336 call 0x007A9B30
    Push(c, 0x1u);  // 007A733B push 0x01
    CallAt(c, 0x007A9240, 0x007A7342);  // 007A733D call 0x007A9240
    Push(c, 0x1u);  // 007A7342 push 0x01
    CallAt(c, 0x007A9BE0, 0x007A7349);  // 007A7344 call 0x007A9BE0
    Push(c, 0x1u);  // 007A7349 push 0x01
    CallAt(c, 0x007A92F0, 0x007A7350);  // 007A734B call 0x007A92F0
    Push(c, 0x1u);  // 007A7350 push 0x01
    CallAt(c, 0x007A93A0, 0x007A7357);  // 007A7352 call 0x007A93A0
    c.esp = c.esp + 0x30u;  // 007A7357 add esp, 0x30
    c.esi = Pop(c);  // 007A735A pop esi
    return Ret(c);  // 007A735B ret
}

// StaticHashMap_9220F0_CreateOrDestroy_DRAGEETH (007A8ED0): (byte destroy) with destroy 0 and no map at [0x009220F0] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x9220E8] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x009220F0] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_9220F0_CreateOrDestroy_DRAGEETH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 007A8ED0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 007A8ED6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 007A8EDA push 0xFFFFFFFF
    Push(c, 0x36AF5Bu);  // 007A8EDC push 0x36AF5B
    Push(c, c.eax);  // 007A8EE1 push eax
    c.eax = R32(0x9220F0u);  // 007A8EE2 mov eax, [0x009220F0]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 007A8EE9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 007A8EF0 push esi
    if (ua == 0) {  // 007A8EF1 jnz 0x007A8F3E
        if ((c.ecx & 0xFF) != 0) goto loc_007A8F68;  // 007A8EF5 jnz 0x007A8F68
        Push(c, 0x4u);  // 007A8EF7 push 0x04
        Push(c, 0x28u);  // 007A8EF9 push 0x28
        CallAt(c, 0x002FB3D0, 0x007A8F00);  // 007A8EFB call 0x002FB3D0
        c.esi = c.eax;  // 007A8F00 mov esi, eax
        c.esp = c.esp + 0x8u;  // 007A8F02 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 007A8F05 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 007A8F0B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 007A8F13 jz 0x007A8F31
            c.eax = c.esp + 0x14u;  // 007A8F15 lea eax, [esp+0x14]
            Push(c, c.eax);  // 007A8F19 push eax
            c.ecx = c.esp + 0x18u;  // 007A8F1A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 007A8F1E push ecx
            c.ecx = c.esi;  // 007A8F1F mov ecx, esi
            CallAt(c, 0x00461FE0, 0x007A8F26);  // 007A8F21 call 0x00461FE0
            c.ecx = R32(0x9220E8u);  // 007A8F26 mov ecx, [0x009220E8]
            c.eax = c.esi;  // 007A8F2C mov eax, esi
            c.ecx = c.ecx + 1u;  // 007A8F2E inc ecx
            goto loc_007A8F5D;  // 007A8F2F jmp 0x007A8F5D
        }
        c.ecx = R32(0x9220E8u);  // 007A8F31 mov ecx, [0x009220E8]
        c.esi = 0u;  // 007A8F37 xor esi, esi
        c.eax = c.esi;  // 007A8F39 mov eax, esi
        c.ecx = c.ecx + 1u;  // 007A8F3B inc ecx
        goto loc_007A8F5D;  // 007A8F3C jmp 0x007A8F5D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_007A8F68;  // 007A8F40 jz 0x007A8F68
    c.ecx = c.eax;  // 007A8F42 mov ecx, eax
    c.esi = c.eax;  // 007A8F44 mov esi, eax
    CallAt(c, 0x00461DB0, 0x007A8F4B);  // 007A8F46 call 0x00461DB0
    Push(c, c.esi);  // 007A8F4B push esi
    CallAt(c, 0x002F5E10, 0x007A8F51);  // 007A8F4C call 0x002F5E10
    c.ecx = R32(0x9220E8u);  // 007A8F51 mov ecx, [0x009220E8]
    c.esp = c.esp + 0x4u;  // 007A8F57 add esp, 0x04
    c.eax = 0u;  // 007A8F5A xor eax, eax
    c.ecx = c.ecx - 1u;  // 007A8F5C dec ecx
loc_007A8F5D:
    W32(0x9220F0u, c.eax);  // 007A8F5D mov [0x009220F0], eax
    W32(0x9220E8u, c.ecx);  // 007A8F62 mov [0x009220E8], ecx
loc_007A8F68:
    c.ecx = R32(c.esp + 0x4u);  // 007A8F68 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 007A8F6C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A8F73 pop esi
    c.esp = c.esp + 0xCu;  // 007A8F74 add esp, 0x0C
    return Ret(c);  // 007A8F77 ret
}

// StaticHashMap_9220F4_CreateOrDestroy_DRAGEETH (007A8F80): (byte destroy) with destroy 0 and no map at [0x009220F4] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x9220E8] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x009220F4] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_9220F4_CreateOrDestroy_DRAGEETH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 007A8F80 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 007A8F86 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 007A8F8A push 0xFFFFFFFF
    Push(c, 0x36AF5Bu);  // 007A8F8C push 0x36AF5B
    Push(c, c.eax);  // 007A8F91 push eax
    c.eax = R32(0x9220F4u);  // 007A8F92 mov eax, [0x009220F4]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 007A8F99 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 007A8FA0 push esi
    if (ua == 0) {  // 007A8FA1 jnz 0x007A8FEE
        if ((c.ecx & 0xFF) != 0) goto loc_007A9018;  // 007A8FA5 jnz 0x007A9018
        Push(c, 0x4u);  // 007A8FA7 push 0x04
        Push(c, 0x28u);  // 007A8FA9 push 0x28
        CallAt(c, 0x002FB3D0, 0x007A8FB0);  // 007A8FAB call 0x002FB3D0
        c.esi = c.eax;  // 007A8FB0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 007A8FB2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 007A8FB5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 007A8FBB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 007A8FC3 jz 0x007A8FE1
            c.eax = c.esp + 0x14u;  // 007A8FC5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 007A8FC9 push eax
            c.ecx = c.esp + 0x18u;  // 007A8FCA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 007A8FCE push ecx
            c.ecx = c.esi;  // 007A8FCF mov ecx, esi
            CallAt(c, 0x00462060, 0x007A8FD6);  // 007A8FD1 call 0x00462060
            c.ecx = R32(0x9220E8u);  // 007A8FD6 mov ecx, [0x009220E8]
            c.eax = c.esi;  // 007A8FDC mov eax, esi
            c.ecx = c.ecx + 1u;  // 007A8FDE inc ecx
            goto loc_007A900D;  // 007A8FDF jmp 0x007A900D
        }
        c.ecx = R32(0x9220E8u);  // 007A8FE1 mov ecx, [0x009220E8]
        c.esi = 0u;  // 007A8FE7 xor esi, esi
        c.eax = c.esi;  // 007A8FE9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 007A8FEB inc ecx
        goto loc_007A900D;  // 007A8FEC jmp 0x007A900D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_007A9018;  // 007A8FF0 jz 0x007A9018
    c.ecx = c.eax;  // 007A8FF2 mov ecx, eax
    c.esi = c.eax;  // 007A8FF4 mov esi, eax
    CallAt(c, 0x00461E20, 0x007A8FFB);  // 007A8FF6 call 0x00461E20
    Push(c, c.esi);  // 007A8FFB push esi
    CallAt(c, 0x002F5E10, 0x007A9001);  // 007A8FFC call 0x002F5E10
    c.ecx = R32(0x9220E8u);  // 007A9001 mov ecx, [0x009220E8]
    c.esp = c.esp + 0x4u;  // 007A9007 add esp, 0x04
    c.eax = 0u;  // 007A900A xor eax, eax
    c.ecx = c.ecx - 1u;  // 007A900C dec ecx
loc_007A900D:
    W32(0x9220F4u, c.eax);  // 007A900D mov [0x009220F4], eax
    W32(0x9220E8u, c.ecx);  // 007A9012 mov [0x009220E8], ecx
loc_007A9018:
    c.ecx = R32(c.esp + 0x4u);  // 007A9018 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 007A901C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A9023 pop esi
    c.esp = c.esp + 0xCu;  // 007A9024 add esp, 0x0C
    return Ret(c);  // 007A9027 ret
}

// StaticHashMap_9220F8_CreateOrDestroy_DRAGEETH (007A9030): (byte destroy) with destroy 0 and no map at [0x009220F8] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x9220E8] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x009220F8] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_9220F8_CreateOrDestroy_DRAGEETH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 007A9030 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 007A9036 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 007A903A push 0xFFFFFFFF
    Push(c, 0x36AF5Bu);  // 007A903C push 0x36AF5B
    Push(c, c.eax);  // 007A9041 push eax
    c.eax = R32(0x9220F8u);  // 007A9042 mov eax, [0x009220F8]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 007A9049 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 007A9050 push esi
    if (ua == 0) {  // 007A9051 jnz 0x007A909E
        if ((c.ecx & 0xFF) != 0) goto loc_007A90C8;  // 007A9055 jnz 0x007A90C8
        Push(c, 0x4u);  // 007A9057 push 0x04
        Push(c, 0x28u);  // 007A9059 push 0x28
        CallAt(c, 0x002FB3D0, 0x007A9060);  // 007A905B call 0x002FB3D0
        c.esi = c.eax;  // 007A9060 mov esi, eax
        c.esp = c.esp + 0x8u;  // 007A9062 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 007A9065 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 007A906B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 007A9073 jz 0x007A9091
            c.eax = c.esp + 0x14u;  // 007A9075 lea eax, [esp+0x14]
            Push(c, c.eax);  // 007A9079 push eax
            c.ecx = c.esp + 0x18u;  // 007A907A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 007A907E push ecx
            c.ecx = c.esi;  // 007A907F mov ecx, esi
            CallAt(c, 0x004620E0, 0x007A9086);  // 007A9081 call 0x004620E0
            c.ecx = R32(0x9220E8u);  // 007A9086 mov ecx, [0x009220E8]
            c.eax = c.esi;  // 007A908C mov eax, esi
            c.ecx = c.ecx + 1u;  // 007A908E inc ecx
            goto loc_007A90BD;  // 007A908F jmp 0x007A90BD
        }
        c.ecx = R32(0x9220E8u);  // 007A9091 mov ecx, [0x009220E8]
        c.esi = 0u;  // 007A9097 xor esi, esi
        c.eax = c.esi;  // 007A9099 mov eax, esi
        c.ecx = c.ecx + 1u;  // 007A909B inc ecx
        goto loc_007A90BD;  // 007A909C jmp 0x007A90BD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_007A90C8;  // 007A90A0 jz 0x007A90C8
    c.ecx = c.eax;  // 007A90A2 mov ecx, eax
    c.esi = c.eax;  // 007A90A4 mov esi, eax
    CallAt(c, 0x00461E90, 0x007A90AB);  // 007A90A6 call 0x00461E90
    Push(c, c.esi);  // 007A90AB push esi
    CallAt(c, 0x002F5E10, 0x007A90B1);  // 007A90AC call 0x002F5E10
    c.ecx = R32(0x9220E8u);  // 007A90B1 mov ecx, [0x009220E8]
    c.esp = c.esp + 0x4u;  // 007A90B7 add esp, 0x04
    c.eax = 0u;  // 007A90BA xor eax, eax
    c.ecx = c.ecx - 1u;  // 007A90BC dec ecx
loc_007A90BD:
    W32(0x9220F8u, c.eax);  // 007A90BD mov [0x009220F8], eax
    W32(0x9220E8u, c.ecx);  // 007A90C2 mov [0x009220E8], ecx
loc_007A90C8:
    c.ecx = R32(c.esp + 0x4u);  // 007A90C8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 007A90CC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A90D3 pop esi
    c.esp = c.esp + 0xCu;  // 007A90D4 add esp, 0x0C
    return Ret(c);  // 007A90D7 ret
}

// StaticHashMap_9220FC_CreateOrDestroy_DRAGEETH (007A90E0): (byte destroy) with destroy 0 and no map at [0x009220FC] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462160) and stored there, the live count [0x9220E8] raised; with destroy set and a map there: it is destroyed (0x461F00), freed (0x2F5E10), [0x009220FC] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_9220FC_CreateOrDestroy_DRAGEETH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 007A90E0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 007A90E6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 007A90EA push 0xFFFFFFFF
    Push(c, 0x36AF5Bu);  // 007A90EC push 0x36AF5B
    Push(c, c.eax);  // 007A90F1 push eax
    c.eax = R32(0x9220FCu);  // 007A90F2 mov eax, [0x009220FC]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 007A90F9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 007A9100 push esi
    if (ua == 0) {  // 007A9101 jnz 0x007A914E
        if ((c.ecx & 0xFF) != 0) goto loc_007A9178;  // 007A9105 jnz 0x007A9178
        Push(c, 0x4u);  // 007A9107 push 0x04
        Push(c, 0x28u);  // 007A9109 push 0x28
        CallAt(c, 0x002FB3D0, 0x007A9110);  // 007A910B call 0x002FB3D0
        c.esi = c.eax;  // 007A9110 mov esi, eax
        c.esp = c.esp + 0x8u;  // 007A9112 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 007A9115 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 007A911B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 007A9123 jz 0x007A9141
            c.eax = c.esp + 0x14u;  // 007A9125 lea eax, [esp+0x14]
            Push(c, c.eax);  // 007A9129 push eax
            c.ecx = c.esp + 0x18u;  // 007A912A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 007A912E push ecx
            c.ecx = c.esi;  // 007A912F mov ecx, esi
            CallAt(c, 0x00462160, 0x007A9136);  // 007A9131 call 0x00462160
            c.ecx = R32(0x9220E8u);  // 007A9136 mov ecx, [0x009220E8]
            c.eax = c.esi;  // 007A913C mov eax, esi
            c.ecx = c.ecx + 1u;  // 007A913E inc ecx
            goto loc_007A916D;  // 007A913F jmp 0x007A916D
        }
        c.ecx = R32(0x9220E8u);  // 007A9141 mov ecx, [0x009220E8]
        c.esi = 0u;  // 007A9147 xor esi, esi
        c.eax = c.esi;  // 007A9149 mov eax, esi
        c.ecx = c.ecx + 1u;  // 007A914B inc ecx
        goto loc_007A916D;  // 007A914C jmp 0x007A916D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_007A9178;  // 007A9150 jz 0x007A9178
    c.ecx = c.eax;  // 007A9152 mov ecx, eax
    c.esi = c.eax;  // 007A9154 mov esi, eax
    CallAt(c, 0x00461F00, 0x007A915B);  // 007A9156 call 0x00461F00
    Push(c, c.esi);  // 007A915B push esi
    CallAt(c, 0x002F5E10, 0x007A9161);  // 007A915C call 0x002F5E10
    c.ecx = R32(0x9220E8u);  // 007A9161 mov ecx, [0x009220E8]
    c.esp = c.esp + 0x4u;  // 007A9167 add esp, 0x04
    c.eax = 0u;  // 007A916A xor eax, eax
    c.ecx = c.ecx - 1u;  // 007A916C dec ecx
loc_007A916D:
    W32(0x9220FCu, c.eax);  // 007A916D mov [0x009220FC], eax
    W32(0x9220E8u, c.ecx);  // 007A9172 mov [0x009220E8], ecx
loc_007A9178:
    c.ecx = R32(c.esp + 0x4u);  // 007A9178 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 007A917C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A9183 pop esi
    c.esp = c.esp + 0xCu;  // 007A9184 add esp, 0x0C
    return Ret(c);  // 007A9187 ret
}

// StaticHashMap_922100_CreateOrDestroy_DRAGEETH (007A9190): (byte destroy) with destroy 0 and no map at [0x00922100] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x9220E8] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00922100] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922100_CreateOrDestroy_DRAGEETH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 007A9190 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 007A9196 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 007A919A push 0xFFFFFFFF
    Push(c, 0x36AF5Bu);  // 007A919C push 0x36AF5B
    Push(c, c.eax);  // 007A91A1 push eax
    c.eax = R32(0x922100u);  // 007A91A2 mov eax, [0x00922100]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 007A91A9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 007A91B0 push esi
    if (ua == 0) {  // 007A91B1 jnz 0x007A91FE
        if ((c.ecx & 0xFF) != 0) goto loc_007A9228;  // 007A91B5 jnz 0x007A9228
        Push(c, 0x4u);  // 007A91B7 push 0x04
        Push(c, 0x28u);  // 007A91B9 push 0x28
        CallAt(c, 0x002FB3D0, 0x007A91C0);  // 007A91BB call 0x002FB3D0
        c.esi = c.eax;  // 007A91C0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 007A91C2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 007A91C5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 007A91CB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 007A91D3 jz 0x007A91F1
            c.eax = c.esp + 0x14u;  // 007A91D5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 007A91D9 push eax
            c.ecx = c.esp + 0x18u;  // 007A91DA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 007A91DE push ecx
            c.ecx = c.esi;  // 007A91DF mov ecx, esi
            CallAt(c, 0x00461FE0, 0x007A91E6);  // 007A91E1 call 0x00461FE0
            c.ecx = R32(0x9220E8u);  // 007A91E6 mov ecx, [0x009220E8]
            c.eax = c.esi;  // 007A91EC mov eax, esi
            c.ecx = c.ecx + 1u;  // 007A91EE inc ecx
            goto loc_007A921D;  // 007A91EF jmp 0x007A921D
        }
        c.ecx = R32(0x9220E8u);  // 007A91F1 mov ecx, [0x009220E8]
        c.esi = 0u;  // 007A91F7 xor esi, esi
        c.eax = c.esi;  // 007A91F9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 007A91FB inc ecx
        goto loc_007A921D;  // 007A91FC jmp 0x007A921D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_007A9228;  // 007A9200 jz 0x007A9228
    c.ecx = c.eax;  // 007A9202 mov ecx, eax
    c.esi = c.eax;  // 007A9204 mov esi, eax
    CallAt(c, 0x00461DB0, 0x007A920B);  // 007A9206 call 0x00461DB0
    Push(c, c.esi);  // 007A920B push esi
    CallAt(c, 0x002F5E10, 0x007A9211);  // 007A920C call 0x002F5E10
    c.ecx = R32(0x9220E8u);  // 007A9211 mov ecx, [0x009220E8]
    c.esp = c.esp + 0x4u;  // 007A9217 add esp, 0x04
    c.eax = 0u;  // 007A921A xor eax, eax
    c.ecx = c.ecx - 1u;  // 007A921C dec ecx
loc_007A921D:
    W32(0x922100u, c.eax);  // 007A921D mov [0x00922100], eax
    W32(0x9220E8u, c.ecx);  // 007A9222 mov [0x009220E8], ecx
loc_007A9228:
    c.ecx = R32(c.esp + 0x4u);  // 007A9228 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 007A922C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A9233 pop esi
    c.esp = c.esp + 0xCu;  // 007A9234 add esp, 0x0C
    return Ret(c);  // 007A9237 ret
}

// StaticHashMap_922104_CreateOrDestroy_DRAGEETH (007A9240): (byte destroy) with destroy 0 and no map at [0x00922104] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x9220E8] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00922104] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922104_CreateOrDestroy_DRAGEETH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 007A9240 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 007A9246 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 007A924A push 0xFFFFFFFF
    Push(c, 0x36AF5Bu);  // 007A924C push 0x36AF5B
    Push(c, c.eax);  // 007A9251 push eax
    c.eax = R32(0x922104u);  // 007A9252 mov eax, [0x00922104]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 007A9259 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 007A9260 push esi
    if (ua == 0) {  // 007A9261 jnz 0x007A92AE
        if ((c.ecx & 0xFF) != 0) goto loc_007A92D8;  // 007A9265 jnz 0x007A92D8
        Push(c, 0x4u);  // 007A9267 push 0x04
        Push(c, 0x28u);  // 007A9269 push 0x28
        CallAt(c, 0x002FB3D0, 0x007A9270);  // 007A926B call 0x002FB3D0
        c.esi = c.eax;  // 007A9270 mov esi, eax
        c.esp = c.esp + 0x8u;  // 007A9272 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 007A9275 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 007A927B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 007A9283 jz 0x007A92A1
            c.eax = c.esp + 0x14u;  // 007A9285 lea eax, [esp+0x14]
            Push(c, c.eax);  // 007A9289 push eax
            c.ecx = c.esp + 0x18u;  // 007A928A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 007A928E push ecx
            c.ecx = c.esi;  // 007A928F mov ecx, esi
            CallAt(c, 0x00462060, 0x007A9296);  // 007A9291 call 0x00462060
            c.ecx = R32(0x9220E8u);  // 007A9296 mov ecx, [0x009220E8]
            c.eax = c.esi;  // 007A929C mov eax, esi
            c.ecx = c.ecx + 1u;  // 007A929E inc ecx
            goto loc_007A92CD;  // 007A929F jmp 0x007A92CD
        }
        c.ecx = R32(0x9220E8u);  // 007A92A1 mov ecx, [0x009220E8]
        c.esi = 0u;  // 007A92A7 xor esi, esi
        c.eax = c.esi;  // 007A92A9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 007A92AB inc ecx
        goto loc_007A92CD;  // 007A92AC jmp 0x007A92CD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_007A92D8;  // 007A92B0 jz 0x007A92D8
    c.ecx = c.eax;  // 007A92B2 mov ecx, eax
    c.esi = c.eax;  // 007A92B4 mov esi, eax
    CallAt(c, 0x00461E20, 0x007A92BB);  // 007A92B6 call 0x00461E20
    Push(c, c.esi);  // 007A92BB push esi
    CallAt(c, 0x002F5E10, 0x007A92C1);  // 007A92BC call 0x002F5E10
    c.ecx = R32(0x9220E8u);  // 007A92C1 mov ecx, [0x009220E8]
    c.esp = c.esp + 0x4u;  // 007A92C7 add esp, 0x04
    c.eax = 0u;  // 007A92CA xor eax, eax
    c.ecx = c.ecx - 1u;  // 007A92CC dec ecx
loc_007A92CD:
    W32(0x922104u, c.eax);  // 007A92CD mov [0x00922104], eax
    W32(0x9220E8u, c.ecx);  // 007A92D2 mov [0x009220E8], ecx
loc_007A92D8:
    c.ecx = R32(c.esp + 0x4u);  // 007A92D8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 007A92DC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A92E3 pop esi
    c.esp = c.esp + 0xCu;  // 007A92E4 add esp, 0x0C
    return Ret(c);  // 007A92E7 ret
}

// StaticHashMap_922108_CreateOrDestroy_DRAGEETH (007A92F0): (byte destroy) with destroy 0 and no map at [0x00922108] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x9220E8] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00922108] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922108_CreateOrDestroy_DRAGEETH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 007A92F0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 007A92F6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 007A92FA push 0xFFFFFFFF
    Push(c, 0x36AF5Bu);  // 007A92FC push 0x36AF5B
    Push(c, c.eax);  // 007A9301 push eax
    c.eax = R32(0x922108u);  // 007A9302 mov eax, [0x00922108]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 007A9309 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 007A9310 push esi
    if (ua == 0) {  // 007A9311 jnz 0x007A935E
        if ((c.ecx & 0xFF) != 0) goto loc_007A9388;  // 007A9315 jnz 0x007A9388
        Push(c, 0x4u);  // 007A9317 push 0x04
        Push(c, 0x28u);  // 007A9319 push 0x28
        CallAt(c, 0x002FB3D0, 0x007A9320);  // 007A931B call 0x002FB3D0
        c.esi = c.eax;  // 007A9320 mov esi, eax
        c.esp = c.esp + 0x8u;  // 007A9322 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 007A9325 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 007A932B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 007A9333 jz 0x007A9351
            c.eax = c.esp + 0x14u;  // 007A9335 lea eax, [esp+0x14]
            Push(c, c.eax);  // 007A9339 push eax
            c.ecx = c.esp + 0x18u;  // 007A933A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 007A933E push ecx
            c.ecx = c.esi;  // 007A933F mov ecx, esi
            CallAt(c, 0x004620E0, 0x007A9346);  // 007A9341 call 0x004620E0
            c.ecx = R32(0x9220E8u);  // 007A9346 mov ecx, [0x009220E8]
            c.eax = c.esi;  // 007A934C mov eax, esi
            c.ecx = c.ecx + 1u;  // 007A934E inc ecx
            goto loc_007A937D;  // 007A934F jmp 0x007A937D
        }
        c.ecx = R32(0x9220E8u);  // 007A9351 mov ecx, [0x009220E8]
        c.esi = 0u;  // 007A9357 xor esi, esi
        c.eax = c.esi;  // 007A9359 mov eax, esi
        c.ecx = c.ecx + 1u;  // 007A935B inc ecx
        goto loc_007A937D;  // 007A935C jmp 0x007A937D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_007A9388;  // 007A9360 jz 0x007A9388
    c.ecx = c.eax;  // 007A9362 mov ecx, eax
    c.esi = c.eax;  // 007A9364 mov esi, eax
    CallAt(c, 0x00461E90, 0x007A936B);  // 007A9366 call 0x00461E90
    Push(c, c.esi);  // 007A936B push esi
    CallAt(c, 0x002F5E10, 0x007A9371);  // 007A936C call 0x002F5E10
    c.ecx = R32(0x9220E8u);  // 007A9371 mov ecx, [0x009220E8]
    c.esp = c.esp + 0x4u;  // 007A9377 add esp, 0x04
    c.eax = 0u;  // 007A937A xor eax, eax
    c.ecx = c.ecx - 1u;  // 007A937C dec ecx
loc_007A937D:
    W32(0x922108u, c.eax);  // 007A937D mov [0x00922108], eax
    W32(0x9220E8u, c.ecx);  // 007A9382 mov [0x009220E8], ecx
loc_007A9388:
    c.ecx = R32(c.esp + 0x4u);  // 007A9388 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 007A938C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A9393 pop esi
    c.esp = c.esp + 0xCu;  // 007A9394 add esp, 0x0C
    return Ret(c);  // 007A9397 ret
}

// StaticHashMap_92210C_CreateOrDestroy_DRAGEETH (007A93A0): (byte destroy) with destroy 0 and no map at [0x0092210C] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4621E0) and stored there, the live count [0x9220E8] raised; with destroy set and a map there: it is destroyed (0x461F70), freed (0x2F5E10), [0x0092210C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_92210C_CreateOrDestroy_DRAGEETH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 007A93A0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 007A93A6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 007A93AA push 0xFFFFFFFF
    Push(c, 0x36AF5Bu);  // 007A93AC push 0x36AF5B
    Push(c, c.eax);  // 007A93B1 push eax
    c.eax = R32(0x92210Cu);  // 007A93B2 mov eax, [0x0092210C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 007A93B9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 007A93C0 push esi
    if (ua == 0) {  // 007A93C1 jnz 0x007A940E
        if ((c.ecx & 0xFF) != 0) goto loc_007A9438;  // 007A93C5 jnz 0x007A9438
        Push(c, 0x4u);  // 007A93C7 push 0x04
        Push(c, 0x28u);  // 007A93C9 push 0x28
        CallAt(c, 0x002FB3D0, 0x007A93D0);  // 007A93CB call 0x002FB3D0
        c.esi = c.eax;  // 007A93D0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 007A93D2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 007A93D5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 007A93DB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 007A93E3 jz 0x007A9401
            c.eax = c.esp + 0x14u;  // 007A93E5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 007A93E9 push eax
            c.ecx = c.esp + 0x18u;  // 007A93EA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 007A93EE push ecx
            c.ecx = c.esi;  // 007A93EF mov ecx, esi
            CallAt(c, 0x004621E0, 0x007A93F6);  // 007A93F1 call 0x004621E0
            c.ecx = R32(0x9220E8u);  // 007A93F6 mov ecx, [0x009220E8]
            c.eax = c.esi;  // 007A93FC mov eax, esi
            c.ecx = c.ecx + 1u;  // 007A93FE inc ecx
            goto loc_007A942D;  // 007A93FF jmp 0x007A942D
        }
        c.ecx = R32(0x9220E8u);  // 007A9401 mov ecx, [0x009220E8]
        c.esi = 0u;  // 007A9407 xor esi, esi
        c.eax = c.esi;  // 007A9409 mov eax, esi
        c.ecx = c.ecx + 1u;  // 007A940B inc ecx
        goto loc_007A942D;  // 007A940C jmp 0x007A942D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_007A9438;  // 007A9410 jz 0x007A9438
    c.ecx = c.eax;  // 007A9412 mov ecx, eax
    c.esi = c.eax;  // 007A9414 mov esi, eax
    CallAt(c, 0x00461F70, 0x007A941B);  // 007A9416 call 0x00461F70
    Push(c, c.esi);  // 007A941B push esi
    CallAt(c, 0x002F5E10, 0x007A9421);  // 007A941C call 0x002F5E10
    c.ecx = R32(0x9220E8u);  // 007A9421 mov ecx, [0x009220E8]
    c.esp = c.esp + 0x4u;  // 007A9427 add esp, 0x04
    c.eax = 0u;  // 007A942A xor eax, eax
    c.ecx = c.ecx - 1u;  // 007A942C dec ecx
loc_007A942D:
    W32(0x92210Cu, c.eax);  // 007A942D mov [0x0092210C], eax
    W32(0x9220E8u, c.ecx);  // 007A9432 mov [0x009220E8], ecx
loc_007A9438:
    c.ecx = R32(c.esp + 0x4u);  // 007A9438 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 007A943C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A9443 pop esi
    c.esp = c.esp + 0xCu;  // 007A9444 add esp, 0x0C
    return Ret(c);  // 007A9447 ret
}

// StaticHashMap_009220F0_SetString_DRAGEETH (007A9450): (key0, key1, script string by value) the map at [0x9220F0] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x9220E8] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_009220F0_SetString_DRAGEETH(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 007A9450 push 0xFFFFFFFF
    Push(c, 0x36AF23u);  // 007A9452 push 0x36AF23
    c.eax = R32(c.fs_base);  // 007A9457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A945D push eax
    W32(c.fs_base, c.esp);  // 007A945E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007A9465 sub esp, 0x08
    Push(c, c.esi);  // 007A9468 push esi
    c.eax = R32(0x9220F0u);  // 007A9469 mov eax, [0x009220F0]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 007A9470 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_007A94C3;  // 007A9478 jnz 0x007A94C3
    Push(c, 0x4u);  // 007A947A push 0x04
    Push(c, 0x28u);  // 007A947C push 0x28
    CallAt(c, 0x002FB3D0, 0x007A9483);  // 007A947E call 0x002FB3D0
    c.esi = c.eax;  // 007A9483 mov esi, eax
    c.esp = c.esp + 0x8u;  // 007A9485 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 007A9488 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 007A948E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 007A9493 jz 0x007A94AA
        c.eax = c.esp + 0x7u;  // 007A9495 lea eax, [esp+0x07]
        Push(c, c.eax);  // 007A9499 push eax
        c.ecx = c.esp + 0xBu;  // 007A949A lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 007A949E push ecx
        c.ecx = c.esi;  // 007A949F mov ecx, esi
        CallAt(c, 0x00461FE0, 0x007A94A6);  // 007A94A1 call 0x00461FE0
        c.eax = c.esi;  // 007A94A6 mov eax, esi
        goto loc_007A94AC;  // 007A94A8 jmp 0x007A94AC
    }
    c.eax = 0u;  // 007A94AA xor eax, eax
loc_007A94AC:
    c.ecx = R32(0x9220E8u);  // 007A94AC mov ecx, [0x009220E8]
    c.ecx = c.ecx + 1u;  // 007A94B2 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 007A94B3 mov byte ptr [esp+0x14], 0x00
    W32(0x9220F0u, c.eax);  // 007A94B8 mov [0x009220F0], eax
    W32(0x9220E8u, c.ecx);  // 007A94BD mov [0x009220E8], ecx
loc_007A94C3:
    Push(c, c.ecx);  // 007A94C3 push ecx
    c.edx = c.esp + 0x28u;  // 007A94C4 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 007A94C8 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 007A94CA mov [esp+0x0C], esp
    Push(c, c.edx);  // 007A94CE push edx
    c.esi = c.eax;  // 007A94CF mov esi, eax
    CallAt(c, 0x0011D5E0, 0x007A94D6);  // 007A94D1 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 007A94D6 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 007A94DA mov ecx, [esp+0x20]
    Push(c, c.eax);  // 007A94DE push eax
    Push(c, c.ecx);  // 007A94DF push ecx
    c.ecx = c.esi;  // 007A94E0 mov ecx, esi
    CallAt(c, 0x00464A90, 0x007A94E7);  // 007A94E2 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 007A94E7 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 007A94EB mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007A94F8);  // 007A94F3 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 007A94F8 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 007A94FC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A9503 pop esi
    c.esp = c.esp + 0x14u;  // 007A9504 add esp, 0x14
    return Ret(c);  // 007A9507 ret
}

// StaticHashMap_009220F0_Get_DRAGEETH (007A9510): (out*, key0, key1) the map at [0x9220F0] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x9220E8] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_009220F0_Get_DRAGEETH(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 007A9510 push 0xFFFFFFFF
    Push(c, 0x36AF3Bu);  // 007A9512 push 0x36AF3B
    c.eax = R32(c.fs_base);  // 007A9517 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A951D push eax
    W32(c.fs_base, c.esp);  // 007A951E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 007A9525 push ecx
    W32(c.esp, 0x0u);  // 007A9526 mov dword ptr [esp], 0x00
    c.ecx = R32(0x9220F0u);  // 007A952D mov ecx, [0x009220F0]
    ua = c.ecx;
    Push(c, c.esi);  // 007A9535 push esi
    if (ua != 0) goto loc_007A9586;  // 007A9536 jnz 0x007A9586
    Push(c, 0x4u);  // 007A9538 push 0x04
    Push(c, 0x28u);  // 007A953A push 0x28
    CallAt(c, 0x002FB3D0, 0x007A9541);  // 007A953C call 0x002FB3D0
    c.esi = c.eax;  // 007A9541 mov esi, eax
    c.esp = c.esp + 0x8u;  // 007A9543 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 007A9546 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 007A954C mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 007A9554 jz 0x007A956B
        c.eax = c.esp + 0x18u;  // 007A9556 lea eax, [esp+0x18]
        Push(c, c.eax);  // 007A955A push eax
        c.ecx = c.esp + 0x1Cu;  // 007A955B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 007A955F push ecx
        c.ecx = c.esi;  // 007A9560 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x007A9567);  // 007A9562 call 0x00461FE0
        c.ecx = c.esi;  // 007A9567 mov ecx, esi
        goto loc_007A956D;  // 007A9569 jmp 0x007A956D
    }
    c.ecx = 0u;  // 007A956B xor ecx, ecx
loc_007A956D:
    c.eax = R32(0x9220E8u);  // 007A956D mov eax, [0x009220E8]
    c.eax = c.eax + 1u;  // 007A9572 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 007A9573 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x9220F0u, c.ecx);  // 007A957B mov [0x009220F0], ecx
    W32(0x9220E8u, c.eax);  // 007A9581 mov [0x009220E8], eax
loc_007A9586:
    c.edx = R32(c.esp + 0x20u);  // 007A9586 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 007A958A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 007A958E mov esi, [esp+0x18]
    Push(c, c.edx);  // 007A9592 push edx
    Push(c, c.eax);  // 007A9593 push eax
    Push(c, c.esi);  // 007A9594 push esi
    CallAt(c, 0x0045E7B0, 0x007A959A);  // 007A9595 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 007A959A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 007A959E mov eax, esi
    c.esi = Pop(c);  // 007A95A0 pop esi
    W32(c.fs_base, c.ecx);  // 007A95A1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 007A95A8 add esp, 0x10
    return Ret(c);  // 007A95AB ret
}

// BroLvl_drageeth_VarsA_Set (007A95B0): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x7A8F80(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_drageeth_VarsA_Set(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 007A95B0 push 0x00
    CallAt(c, 0x007A8F80, 0x007A95B7);  // 007A95B2 call 0x007A8F80
    c.ecx = R32(c.esp + 0xCu);  // 007A95B7 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 007A95BB mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 007A95BF mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 007A95C3 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 007A95C9 mov [esp+0x04], ecx
    if (ua != ub) {  // 007A95CD jz 0x007A95ED
        c.edx = c.esp + 0x8u;  // 007A95CF lea edx, [esp+0x08]
        Push(c, c.edx);  // 007A95D3 push edx
        c.ecx = c.esp + 0x8u;  // 007A95D4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 007A95D8 push ecx
        c.ecx = c.eax;  // 007A95D9 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x007A95E0);  // 007A95DB call 0x00463DD0
        c.ecx = c.eax;  // 007A95E0 mov ecx, eax
        CallAt(c, 0x00460F80, 0x007A95E7);  // 007A95E2 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 007A95E7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 007A95EB mov [eax], edx
    }
    return Ret(c);  // 007A95ED ret
}

// BroLvl_drageeth_VarsA_Get (007A95F0): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x7A8F80(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_drageeth_VarsA_Get(X86Context& c) {
    Push(c, c.ecx);  // 007A95F0 push ecx
    Push(c, 0x0u);  // 007A95F1 push 0x00
    CallAt(c, 0x007A8F80, 0x007A95F8);  // 007A95F3 call 0x007A8F80
    c.ecx = R32(c.esp + 0x10u);  // 007A95F8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 007A95FC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 007A9600 add esp, 0x04
    Push(c, c.ecx);  // 007A9603 push ecx
    Push(c, c.edx);  // 007A9604 push edx
    c.ecx = c.esp + 0x8u;  // 007A9605 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007A9609 push ecx
    c.ecx = c.eax;  // 007A960A mov ecx, eax
    CallAt(c, 0x0045E840, 0x007A9611);  // 007A960C call 0x0045E840
    c.eax = R32(c.eax);  // 007A9611 mov eax, [eax]
    c.ecx = Pop(c);  // 007A9613 pop ecx
    return Ret(c);  // 007A9614 ret
}

// BroLvl_drageeth_VarsB_SetFloat (007A9620): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x7A9030(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_drageeth_VarsB_SetFloat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 007A9620 push ecx
    Push(c, 0x0u);  // 007A9621 push 0x00
    CallAt(c, 0x007A9030, 0x007A9628);  // 007A9623 call 0x007A9030
    c.ecx = R32(c.esp + 0x10u);  // 007A9628 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 007A962C movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 007A9632 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 007A9636 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 007A963A add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 007A9640 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 007A9645 mov [esp+0x0C], ecx
    if (ua != ub) {  // 007A9649 jz 0x007A9668
        c.edx = c.esp + 0x10u;  // 007A964B lea edx, [esp+0x10]
        Push(c, c.edx);  // 007A964F push edx
        c.ecx = c.esp + 0x10u;  // 007A9650 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 007A9654 push ecx
        c.ecx = c.eax;  // 007A9655 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x007A965C);  // 007A9657 call 0x00463EA0
        c.ecx = c.eax;  // 007A965C mov ecx, eax
        CallAt(c, 0x00460FD0, 0x007A9663);  // 007A965E call 0x00460FD0
        c.edx = R32(c.esp);  // 007A9663 mov edx, [esp]
        W32(c.eax, c.edx);  // 007A9666 mov [eax], edx
    }
    c.ecx = Pop(c);  // 007A9668 pop ecx
    return Ret(c);  // 007A9669 ret
}

// BroLvl_drageeth_VarsB_GetFloat (007A9670): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x7A9030(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_drageeth_VarsB_GetFloat(X86Context& c) {
    Push(c, c.ecx);  // 007A9670 push ecx
    Push(c, 0x0u);  // 007A9671 push 0x00
    CallAt(c, 0x007A9030, 0x007A9678);  // 007A9673 call 0x007A9030
    c.ecx = R32(c.esp + 0x10u);  // 007A9678 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 007A967C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 007A9680 add esp, 0x04
    Push(c, c.ecx);  // 007A9683 push ecx
    Push(c, c.edx);  // 007A9684 push edx
    c.ecx = c.esp + 0x8u;  // 007A9685 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007A9689 push ecx
    c.ecx = c.eax;  // 007A968A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x007A9691);  // 007A968C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 007A9691 fld [eax]
    c.ecx = Pop(c);  // 007A9693 pop ecx
    return Ret(c);  // 007A9694 ret
}

// BroLvl_drageeth_VarsA_Set_7A96A0 (007A96A0): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x7A90E0(0) (HashMap_Index_PROLOGUE_3, then 0x461030) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_drageeth_VarsA_Set_7A96A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 007A96A0 push 0x00
    CallAt(c, 0x007A90E0, 0x007A96A7);  // 007A96A2 call 0x007A90E0
    c.ecx = R32(c.esp + 0xCu);  // 007A96A7 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 007A96AB mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 007A96AF mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 007A96B3 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 007A96B9 mov [esp+0x04], ecx
    if (ua != ub) {  // 007A96BD jz 0x007A96DD
        c.edx = c.esp + 0x8u;  // 007A96BF lea edx, [esp+0x08]
        Push(c, c.edx);  // 007A96C3 push edx
        c.ecx = c.esp + 0x8u;  // 007A96C4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 007A96C8 push ecx
        c.ecx = c.eax;  // 007A96C9 mov ecx, eax
        CallAt(c, 0x00463F70, 0x007A96D0);  // 007A96CB call 0x00463F70
        c.ecx = c.eax;  // 007A96D0 mov ecx, eax
        CallAt(c, 0x00461030, 0x007A96D7);  // 007A96D2 call 0x00461030
        c.edx = R32(c.esp + 0xCu);  // 007A96D7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 007A96DB mov [eax], edx
    }
    return Ret(c);  // 007A96DD ret
}

// BroLvl_drageeth_VarsC_Get (007A96E0): level variable accessor +0x30: (result, key, default) 0x45E910 (result, key, default) on the map of 0x7A90E0(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_drageeth_VarsC_Get(X86Context& c) {
    Push(c, c.esi);  // 007A96E0 push esi
    Push(c, 0x0u);  // 007A96E1 push 0x00
    CallAt(c, 0x007A90E0, 0x007A96E8);  // 007A96E3 call 0x007A90E0
    c.ecx = R32(c.esp + 0x14u);  // 007A96E8 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 007A96EC mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 007A96F0 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 007A96F4 add esp, 0x04
    Push(c, c.ecx);  // 007A96F7 push ecx
    Push(c, c.edx);  // 007A96F8 push edx
    Push(c, c.esi);  // 007A96F9 push esi
    c.ecx = c.eax;  // 007A96FA mov ecx, eax
    CallAt(c, 0x0045E910, 0x007A9701);  // 007A96FC call 0x0045E910
    c.eax = c.esi;  // 007A9701 mov eax, esi
    c.esi = Pop(c);  // 007A9703 pop esi
    return Ret(c);  // 007A9704 ret
}

// StaticHashMap_00922100_SetString_DRAGEETH (007A9710): (key0, key1, script string by value) the map at [0x922100] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x9220E8] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00922100_SetString_DRAGEETH(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 007A9710 push 0xFFFFFFFF
    Push(c, 0x36AF23u);  // 007A9712 push 0x36AF23
    c.eax = R32(c.fs_base);  // 007A9717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A971D push eax
    W32(c.fs_base, c.esp);  // 007A971E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007A9725 sub esp, 0x08
    Push(c, c.esi);  // 007A9728 push esi
    c.eax = R32(0x922100u);  // 007A9729 mov eax, [0x00922100]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 007A9730 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_007A9783;  // 007A9738 jnz 0x007A9783
    Push(c, 0x4u);  // 007A973A push 0x04
    Push(c, 0x28u);  // 007A973C push 0x28
    CallAt(c, 0x002FB3D0, 0x007A9743);  // 007A973E call 0x002FB3D0
    c.esi = c.eax;  // 007A9743 mov esi, eax
    c.esp = c.esp + 0x8u;  // 007A9745 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 007A9748 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 007A974E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 007A9753 jz 0x007A976A
        c.eax = c.esp + 0x7u;  // 007A9755 lea eax, [esp+0x07]
        Push(c, c.eax);  // 007A9759 push eax
        c.ecx = c.esp + 0xBu;  // 007A975A lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 007A975E push ecx
        c.ecx = c.esi;  // 007A975F mov ecx, esi
        CallAt(c, 0x00461FE0, 0x007A9766);  // 007A9761 call 0x00461FE0
        c.eax = c.esi;  // 007A9766 mov eax, esi
        goto loc_007A976C;  // 007A9768 jmp 0x007A976C
    }
    c.eax = 0u;  // 007A976A xor eax, eax
loc_007A976C:
    c.ecx = R32(0x9220E8u);  // 007A976C mov ecx, [0x009220E8]
    c.ecx = c.ecx + 1u;  // 007A9772 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 007A9773 mov byte ptr [esp+0x14], 0x00
    W32(0x922100u, c.eax);  // 007A9778 mov [0x00922100], eax
    W32(0x9220E8u, c.ecx);  // 007A977D mov [0x009220E8], ecx
loc_007A9783:
    Push(c, c.ecx);  // 007A9783 push ecx
    c.edx = c.esp + 0x28u;  // 007A9784 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 007A9788 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 007A978A mov [esp+0x0C], esp
    Push(c, c.edx);  // 007A978E push edx
    c.esi = c.eax;  // 007A978F mov esi, eax
    CallAt(c, 0x0011D5E0, 0x007A9796);  // 007A9791 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 007A9796 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 007A979A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 007A979E push eax
    Push(c, c.ecx);  // 007A979F push ecx
    c.ecx = c.esi;  // 007A97A0 mov ecx, esi
    CallAt(c, 0x00464A90, 0x007A97A7);  // 007A97A2 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 007A97A7 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 007A97AB mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007A97B8);  // 007A97B3 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 007A97B8 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 007A97BC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A97C3 pop esi
    c.esp = c.esp + 0x14u;  // 007A97C4 add esp, 0x14
    return Ret(c);  // 007A97C7 ret
}

// StaticHashMap_00922100_Get_DRAGEETH (007A97D0): (out*, key0, key1) the map at [0x922100] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x9220E8] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00922100_Get_DRAGEETH(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 007A97D0 push 0xFFFFFFFF
    Push(c, 0x36AF3Bu);  // 007A97D2 push 0x36AF3B
    c.eax = R32(c.fs_base);  // 007A97D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A97DD push eax
    W32(c.fs_base, c.esp);  // 007A97DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 007A97E5 push ecx
    W32(c.esp, 0x0u);  // 007A97E6 mov dword ptr [esp], 0x00
    c.ecx = R32(0x922100u);  // 007A97ED mov ecx, [0x00922100]
    ua = c.ecx;
    Push(c, c.esi);  // 007A97F5 push esi
    if (ua != 0) goto loc_007A9846;  // 007A97F6 jnz 0x007A9846
    Push(c, 0x4u);  // 007A97F8 push 0x04
    Push(c, 0x28u);  // 007A97FA push 0x28
    CallAt(c, 0x002FB3D0, 0x007A9801);  // 007A97FC call 0x002FB3D0
    c.esi = c.eax;  // 007A9801 mov esi, eax
    c.esp = c.esp + 0x8u;  // 007A9803 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 007A9806 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 007A980C mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 007A9814 jz 0x007A982B
        c.eax = c.esp + 0x18u;  // 007A9816 lea eax, [esp+0x18]
        Push(c, c.eax);  // 007A981A push eax
        c.ecx = c.esp + 0x1Cu;  // 007A981B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 007A981F push ecx
        c.ecx = c.esi;  // 007A9820 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x007A9827);  // 007A9822 call 0x00461FE0
        c.ecx = c.esi;  // 007A9827 mov ecx, esi
        goto loc_007A982D;  // 007A9829 jmp 0x007A982D
    }
    c.ecx = 0u;  // 007A982B xor ecx, ecx
loc_007A982D:
    c.eax = R32(0x9220E8u);  // 007A982D mov eax, [0x009220E8]
    c.eax = c.eax + 1u;  // 007A9832 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 007A9833 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x922100u, c.ecx);  // 007A983B mov [0x00922100], ecx
    W32(0x9220E8u, c.eax);  // 007A9841 mov [0x009220E8], eax
loc_007A9846:
    c.edx = R32(c.esp + 0x20u);  // 007A9846 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 007A984A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 007A984E mov esi, [esp+0x18]
    Push(c, c.edx);  // 007A9852 push edx
    Push(c, c.eax);  // 007A9853 push eax
    Push(c, c.esi);  // 007A9854 push esi
    CallAt(c, 0x0045E7B0, 0x007A985A);  // 007A9855 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 007A985A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 007A985E mov eax, esi
    c.esi = Pop(c);  // 007A9860 pop esi
    W32(c.fs_base, c.ecx);  // 007A9861 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 007A9868 add esp, 0x10
    return Ret(c);  // 007A986B ret
}

// BroLvl_drageeth_VarsA_Set_7A9870 (007A9870): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x7A9240(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_drageeth_VarsA_Set_7A9870(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 007A9870 push 0x00
    CallAt(c, 0x007A9240, 0x007A9877);  // 007A9872 call 0x007A9240
    c.ecx = R32(c.esp + 0xCu);  // 007A9877 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 007A987B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 007A987F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 007A9883 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 007A9889 mov [esp+0x04], ecx
    if (ua != ub) {  // 007A988D jz 0x007A98AD
        c.edx = c.esp + 0x8u;  // 007A988F lea edx, [esp+0x08]
        Push(c, c.edx);  // 007A9893 push edx
        c.ecx = c.esp + 0x8u;  // 007A9894 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 007A9898 push ecx
        c.ecx = c.eax;  // 007A9899 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x007A98A0);  // 007A989B call 0x00463DD0
        c.ecx = c.eax;  // 007A98A0 mov ecx, eax
        CallAt(c, 0x00460F80, 0x007A98A7);  // 007A98A2 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 007A98A7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 007A98AB mov [eax], edx
    }
    return Ret(c);  // 007A98AD ret
}

// BroLvl_drageeth_VarsA_Get_7A98B0 (007A98B0): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x7A9240(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_drageeth_VarsA_Get_7A98B0(X86Context& c) {
    Push(c, c.ecx);  // 007A98B0 push ecx
    Push(c, 0x0u);  // 007A98B1 push 0x00
    CallAt(c, 0x007A9240, 0x007A98B8);  // 007A98B3 call 0x007A9240
    c.ecx = R32(c.esp + 0x10u);  // 007A98B8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 007A98BC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 007A98C0 add esp, 0x04
    Push(c, c.ecx);  // 007A98C3 push ecx
    Push(c, c.edx);  // 007A98C4 push edx
    c.ecx = c.esp + 0x8u;  // 007A98C5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007A98C9 push ecx
    c.ecx = c.eax;  // 007A98CA mov ecx, eax
    CallAt(c, 0x0045E840, 0x007A98D1);  // 007A98CC call 0x0045E840
    c.eax = R32(c.eax);  // 007A98D1 mov eax, [eax]
    c.ecx = Pop(c);  // 007A98D3 pop ecx
    return Ret(c);  // 007A98D4 ret
}

// BroLvl_drageeth_VarsB_SetFloat_7A98E0 (007A98E0): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x7A92F0(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_drageeth_VarsB_SetFloat_7A98E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 007A98E0 push ecx
    Push(c, 0x0u);  // 007A98E1 push 0x00
    CallAt(c, 0x007A92F0, 0x007A98E8);  // 007A98E3 call 0x007A92F0
    c.ecx = R32(c.esp + 0x10u);  // 007A98E8 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 007A98EC movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 007A98F2 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 007A98F6 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 007A98FA add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 007A9900 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 007A9905 mov [esp+0x0C], ecx
    if (ua != ub) {  // 007A9909 jz 0x007A9928
        c.edx = c.esp + 0x10u;  // 007A990B lea edx, [esp+0x10]
        Push(c, c.edx);  // 007A990F push edx
        c.ecx = c.esp + 0x10u;  // 007A9910 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 007A9914 push ecx
        c.ecx = c.eax;  // 007A9915 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x007A991C);  // 007A9917 call 0x00463EA0
        c.ecx = c.eax;  // 007A991C mov ecx, eax
        CallAt(c, 0x00460FD0, 0x007A9923);  // 007A991E call 0x00460FD0
        c.edx = R32(c.esp);  // 007A9923 mov edx, [esp]
        W32(c.eax, c.edx);  // 007A9926 mov [eax], edx
    }
    c.ecx = Pop(c);  // 007A9928 pop ecx
    return Ret(c);  // 007A9929 ret
}

// BroLvl_drageeth_VarsB_GetFloat_7A9930 (007A9930): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x7A92F0(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_drageeth_VarsB_GetFloat_7A9930(X86Context& c) {
    Push(c, c.ecx);  // 007A9930 push ecx
    Push(c, 0x0u);  // 007A9931 push 0x00
    CallAt(c, 0x007A92F0, 0x007A9938);  // 007A9933 call 0x007A92F0
    c.ecx = R32(c.esp + 0x10u);  // 007A9938 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 007A993C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 007A9940 add esp, 0x04
    Push(c, c.ecx);  // 007A9943 push ecx
    Push(c, c.edx);  // 007A9944 push edx
    c.ecx = c.esp + 0x8u;  // 007A9945 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007A9949 push ecx
    c.ecx = c.eax;  // 007A994A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x007A9951);  // 007A994C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 007A9951 fld [eax]
    c.ecx = Pop(c);  // 007A9953 pop ecx
    return Ret(c);  // 007A9954 ret
}

// BroLvl_drageeth_VarsA_Set_7A9960 (007A9960): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x7A93A0(0) (HashMap_Index_PROLOGUE_3, then 0x461080) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_drageeth_VarsA_Set_7A9960(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 007A9960 push 0x00
    CallAt(c, 0x007A93A0, 0x007A9967);  // 007A9962 call 0x007A93A0
    c.ecx = R32(c.esp + 0xCu);  // 007A9967 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 007A996B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 007A996F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 007A9973 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 007A9979 mov [esp+0x04], ecx
    if (ua != ub) {  // 007A997D jz 0x007A999D
        c.edx = c.esp + 0x8u;  // 007A997F lea edx, [esp+0x08]
        Push(c, c.edx);  // 007A9983 push edx
        c.ecx = c.esp + 0x8u;  // 007A9984 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 007A9988 push ecx
        c.ecx = c.eax;  // 007A9989 mov ecx, eax
        CallAt(c, 0x00464040, 0x007A9990);  // 007A998B call 0x00464040
        c.ecx = c.eax;  // 007A9990 mov ecx, eax
        CallAt(c, 0x00461080, 0x007A9997);  // 007A9992 call 0x00461080
        c.edx = R32(c.esp + 0xCu);  // 007A9997 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 007A999B mov [eax], edx
    }
    return Ret(c);  // 007A999D ret
}

// BroLvl_drageeth_VarsC_Get_7A99A0 (007A99A0): level variable accessor +0x30: (result, key, default) 0x45E970 (result, key, default) on the map of 0x7A93A0(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_drageeth_VarsC_Get_7A99A0(X86Context& c) {
    Push(c, c.esi);  // 007A99A0 push esi
    Push(c, 0x0u);  // 007A99A1 push 0x00
    CallAt(c, 0x007A93A0, 0x007A99A8);  // 007A99A3 call 0x007A93A0
    c.ecx = R32(c.esp + 0x14u);  // 007A99A8 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 007A99AC mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 007A99B0 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 007A99B4 add esp, 0x04
    Push(c, c.ecx);  // 007A99B7 push ecx
    Push(c, c.edx);  // 007A99B8 push edx
    Push(c, c.esi);  // 007A99B9 push esi
    c.ecx = c.eax;  // 007A99BA mov ecx, eax
    CallAt(c, 0x0045E970, 0x007A99C1);  // 007A99BC call 0x0045E970
    c.eax = c.esi;  // 007A99C1 mov eax, esi
    c.esi = Pop(c);  // 007A99C3 pop esi
    return Ret(c);  // 007A99C4 ret
}

// StaticHashMap_922110_CreateOrDestroy_DRAGEETH (007A99D0): (byte destroy) with destroy 0 and no map at [0x00922110] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x9220E8] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00922110] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922110_CreateOrDestroy_DRAGEETH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 007A99D0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 007A99D6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 007A99DA push 0xFFFFFFFF
    Push(c, 0x36AF5Bu);  // 007A99DC push 0x36AF5B
    Push(c, c.eax);  // 007A99E1 push eax
    c.eax = R32(0x922110u);  // 007A99E2 mov eax, [0x00922110]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 007A99E9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 007A99F0 push esi
    if (ua == 0) {  // 007A99F1 jnz 0x007A9A3E
        if ((c.ecx & 0xFF) != 0) goto loc_007A9A68;  // 007A99F5 jnz 0x007A9A68
        Push(c, 0x4u);  // 007A99F7 push 0x04
        Push(c, 0x28u);  // 007A99F9 push 0x28
        CallAt(c, 0x002FB3D0, 0x007A9A00);  // 007A99FB call 0x002FB3D0
        c.esi = c.eax;  // 007A9A00 mov esi, eax
        c.esp = c.esp + 0x8u;  // 007A9A02 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 007A9A05 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 007A9A0B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 007A9A13 jz 0x007A9A31
            c.eax = c.esp + 0x14u;  // 007A9A15 lea eax, [esp+0x14]
            Push(c, c.eax);  // 007A9A19 push eax
            c.ecx = c.esp + 0x18u;  // 007A9A1A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 007A9A1E push ecx
            c.ecx = c.esi;  // 007A9A1F mov ecx, esi
            CallAt(c, 0x00463100, 0x007A9A26);  // 007A9A21 call 0x00463100
            c.ecx = R32(0x9220E8u);  // 007A9A26 mov ecx, [0x009220E8]
            c.eax = c.esi;  // 007A9A2C mov eax, esi
            c.ecx = c.ecx + 1u;  // 007A9A2E inc ecx
            goto loc_007A9A5D;  // 007A9A2F jmp 0x007A9A5D
        }
        c.ecx = R32(0x9220E8u);  // 007A9A31 mov ecx, [0x009220E8]
        c.esi = 0u;  // 007A9A37 xor esi, esi
        c.eax = c.esi;  // 007A9A39 mov eax, esi
        c.ecx = c.ecx + 1u;  // 007A9A3B inc ecx
        goto loc_007A9A5D;  // 007A9A3C jmp 0x007A9A5D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_007A9A68;  // 007A9A40 jz 0x007A9A68
    c.ecx = c.eax;  // 007A9A42 mov ecx, eax
    c.esi = c.eax;  // 007A9A44 mov esi, eax
    CallAt(c, 0x00462490, 0x007A9A4B);  // 007A9A46 call 0x00462490
    Push(c, c.esi);  // 007A9A4B push esi
    CallAt(c, 0x002F5E10, 0x007A9A51);  // 007A9A4C call 0x002F5E10
    c.ecx = R32(0x9220E8u);  // 007A9A51 mov ecx, [0x009220E8]
    c.esp = c.esp + 0x4u;  // 007A9A57 add esp, 0x04
    c.eax = 0u;  // 007A9A5A xor eax, eax
    c.ecx = c.ecx - 1u;  // 007A9A5C dec ecx
loc_007A9A5D:
    W32(0x922110u, c.eax);  // 007A9A5D mov [0x00922110], eax
    W32(0x9220E8u, c.ecx);  // 007A9A62 mov [0x009220E8], ecx
loc_007A9A68:
    c.ecx = R32(c.esp + 0x4u);  // 007A9A68 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 007A9A6C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A9A73 pop esi
    c.esp = c.esp + 0xCu;  // 007A9A74 add esp, 0x0C
    return Ret(c);  // 007A9A77 ret
}

// StaticHashMap_922114_CreateOrDestroy_DRAGEETH (007A9A80): (byte destroy) with destroy 0 and no map at [0x00922114] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x9220E8] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00922114] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922114_CreateOrDestroy_DRAGEETH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 007A9A80 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 007A9A86 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 007A9A8A push 0xFFFFFFFF
    Push(c, 0x36AF5Bu);  // 007A9A8C push 0x36AF5B
    Push(c, c.eax);  // 007A9A91 push eax
    c.eax = R32(0x922114u);  // 007A9A92 mov eax, [0x00922114]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 007A9A99 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 007A9AA0 push esi
    if (ua == 0) {  // 007A9AA1 jnz 0x007A9AEE
        if ((c.ecx & 0xFF) != 0) goto loc_007A9B18;  // 007A9AA5 jnz 0x007A9B18
        Push(c, 0x4u);  // 007A9AA7 push 0x04
        Push(c, 0x28u);  // 007A9AA9 push 0x28
        CallAt(c, 0x002FB3D0, 0x007A9AB0);  // 007A9AAB call 0x002FB3D0
        c.esi = c.eax;  // 007A9AB0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 007A9AB2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 007A9AB5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 007A9ABB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 007A9AC3 jz 0x007A9AE1
            c.eax = c.esp + 0x14u;  // 007A9AC5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 007A9AC9 push eax
            c.ecx = c.esp + 0x18u;  // 007A9ACA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 007A9ACE push ecx
            c.ecx = c.esi;  // 007A9ACF mov ecx, esi
            CallAt(c, 0x00463180, 0x007A9AD6);  // 007A9AD1 call 0x00463180
            c.ecx = R32(0x9220E8u);  // 007A9AD6 mov ecx, [0x009220E8]
            c.eax = c.esi;  // 007A9ADC mov eax, esi
            c.ecx = c.ecx + 1u;  // 007A9ADE inc ecx
            goto loc_007A9B0D;  // 007A9ADF jmp 0x007A9B0D
        }
        c.ecx = R32(0x9220E8u);  // 007A9AE1 mov ecx, [0x009220E8]
        c.esi = 0u;  // 007A9AE7 xor esi, esi
        c.eax = c.esi;  // 007A9AE9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 007A9AEB inc ecx
        goto loc_007A9B0D;  // 007A9AEC jmp 0x007A9B0D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_007A9B18;  // 007A9AF0 jz 0x007A9B18
    c.ecx = c.eax;  // 007A9AF2 mov ecx, eax
    c.esi = c.eax;  // 007A9AF4 mov esi, eax
    CallAt(c, 0x00462500, 0x007A9AFB);  // 007A9AF6 call 0x00462500
    Push(c, c.esi);  // 007A9AFB push esi
    CallAt(c, 0x002F5E10, 0x007A9B01);  // 007A9AFC call 0x002F5E10
    c.ecx = R32(0x9220E8u);  // 007A9B01 mov ecx, [0x009220E8]
    c.esp = c.esp + 0x4u;  // 007A9B07 add esp, 0x04
    c.eax = 0u;  // 007A9B0A xor eax, eax
    c.ecx = c.ecx - 1u;  // 007A9B0C dec ecx
loc_007A9B0D:
    W32(0x922114u, c.eax);  // 007A9B0D mov [0x00922114], eax
    W32(0x9220E8u, c.ecx);  // 007A9B12 mov [0x009220E8], ecx
loc_007A9B18:
    c.ecx = R32(c.esp + 0x4u);  // 007A9B18 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 007A9B1C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A9B23 pop esi
    c.esp = c.esp + 0xCu;  // 007A9B24 add esp, 0x0C
    return Ret(c);  // 007A9B27 ret
}

// StaticHashMap_922118_CreateOrDestroy_DRAGEETH (007A9B30): (byte destroy) with destroy 0 and no map at [0x00922118] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x9220E8] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00922118] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922118_CreateOrDestroy_DRAGEETH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 007A9B30 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 007A9B36 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 007A9B3A push 0xFFFFFFFF
    Push(c, 0x36AF5Bu);  // 007A9B3C push 0x36AF5B
    Push(c, c.eax);  // 007A9B41 push eax
    c.eax = R32(0x922118u);  // 007A9B42 mov eax, [0x00922118]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 007A9B49 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 007A9B50 push esi
    if (ua == 0) {  // 007A9B51 jnz 0x007A9B9E
        if ((c.ecx & 0xFF) != 0) goto loc_007A9BC8;  // 007A9B55 jnz 0x007A9BC8
        Push(c, 0x4u);  // 007A9B57 push 0x04
        Push(c, 0x28u);  // 007A9B59 push 0x28
        CallAt(c, 0x002FB3D0, 0x007A9B60);  // 007A9B5B call 0x002FB3D0
        c.esi = c.eax;  // 007A9B60 mov esi, eax
        c.esp = c.esp + 0x8u;  // 007A9B62 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 007A9B65 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 007A9B6B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 007A9B73 jz 0x007A9B91
            c.eax = c.esp + 0x14u;  // 007A9B75 lea eax, [esp+0x14]
            Push(c, c.eax);  // 007A9B79 push eax
            c.ecx = c.esp + 0x18u;  // 007A9B7A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 007A9B7E push ecx
            c.ecx = c.esi;  // 007A9B7F mov ecx, esi
            CallAt(c, 0x00463100, 0x007A9B86);  // 007A9B81 call 0x00463100
            c.ecx = R32(0x9220E8u);  // 007A9B86 mov ecx, [0x009220E8]
            c.eax = c.esi;  // 007A9B8C mov eax, esi
            c.ecx = c.ecx + 1u;  // 007A9B8E inc ecx
            goto loc_007A9BBD;  // 007A9B8F jmp 0x007A9BBD
        }
        c.ecx = R32(0x9220E8u);  // 007A9B91 mov ecx, [0x009220E8]
        c.esi = 0u;  // 007A9B97 xor esi, esi
        c.eax = c.esi;  // 007A9B99 mov eax, esi
        c.ecx = c.ecx + 1u;  // 007A9B9B inc ecx
        goto loc_007A9BBD;  // 007A9B9C jmp 0x007A9BBD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_007A9BC8;  // 007A9BA0 jz 0x007A9BC8
    c.ecx = c.eax;  // 007A9BA2 mov ecx, eax
    c.esi = c.eax;  // 007A9BA4 mov esi, eax
    CallAt(c, 0x00462490, 0x007A9BAB);  // 007A9BA6 call 0x00462490
    Push(c, c.esi);  // 007A9BAB push esi
    CallAt(c, 0x002F5E10, 0x007A9BB1);  // 007A9BAC call 0x002F5E10
    c.ecx = R32(0x9220E8u);  // 007A9BB1 mov ecx, [0x009220E8]
    c.esp = c.esp + 0x4u;  // 007A9BB7 add esp, 0x04
    c.eax = 0u;  // 007A9BBA xor eax, eax
    c.ecx = c.ecx - 1u;  // 007A9BBC dec ecx
loc_007A9BBD:
    W32(0x922118u, c.eax);  // 007A9BBD mov [0x00922118], eax
    W32(0x9220E8u, c.ecx);  // 007A9BC2 mov [0x009220E8], ecx
loc_007A9BC8:
    c.ecx = R32(c.esp + 0x4u);  // 007A9BC8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 007A9BCC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A9BD3 pop esi
    c.esp = c.esp + 0xCu;  // 007A9BD4 add esp, 0x0C
    return Ret(c);  // 007A9BD7 ret
}

// StaticHashMap_92211C_CreateOrDestroy_DRAGEETH (007A9BE0): (byte destroy) with destroy 0 and no map at [0x0092211C] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x9220E8] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x0092211C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_92211C_CreateOrDestroy_DRAGEETH(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 007A9BE0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 007A9BE6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 007A9BEA push 0xFFFFFFFF
    Push(c, 0x36AF5Bu);  // 007A9BEC push 0x36AF5B
    Push(c, c.eax);  // 007A9BF1 push eax
    c.eax = R32(0x92211Cu);  // 007A9BF2 mov eax, [0x0092211C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 007A9BF9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 007A9C00 push esi
    if (ua == 0) {  // 007A9C01 jnz 0x007A9C4E
        if ((c.ecx & 0xFF) != 0) goto loc_007A9C78;  // 007A9C05 jnz 0x007A9C78
        Push(c, 0x4u);  // 007A9C07 push 0x04
        Push(c, 0x28u);  // 007A9C09 push 0x28
        CallAt(c, 0x002FB3D0, 0x007A9C10);  // 007A9C0B call 0x002FB3D0
        c.esi = c.eax;  // 007A9C10 mov esi, eax
        c.esp = c.esp + 0x8u;  // 007A9C12 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 007A9C15 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 007A9C1B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 007A9C23 jz 0x007A9C41
            c.eax = c.esp + 0x14u;  // 007A9C25 lea eax, [esp+0x14]
            Push(c, c.eax);  // 007A9C29 push eax
            c.ecx = c.esp + 0x18u;  // 007A9C2A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 007A9C2E push ecx
            c.ecx = c.esi;  // 007A9C2F mov ecx, esi
            CallAt(c, 0x00463180, 0x007A9C36);  // 007A9C31 call 0x00463180
            c.ecx = R32(0x9220E8u);  // 007A9C36 mov ecx, [0x009220E8]
            c.eax = c.esi;  // 007A9C3C mov eax, esi
            c.ecx = c.ecx + 1u;  // 007A9C3E inc ecx
            goto loc_007A9C6D;  // 007A9C3F jmp 0x007A9C6D
        }
        c.ecx = R32(0x9220E8u);  // 007A9C41 mov ecx, [0x009220E8]
        c.esi = 0u;  // 007A9C47 xor esi, esi
        c.eax = c.esi;  // 007A9C49 mov eax, esi
        c.ecx = c.ecx + 1u;  // 007A9C4B inc ecx
        goto loc_007A9C6D;  // 007A9C4C jmp 0x007A9C6D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_007A9C78;  // 007A9C50 jz 0x007A9C78
    c.ecx = c.eax;  // 007A9C52 mov ecx, eax
    c.esi = c.eax;  // 007A9C54 mov esi, eax
    CallAt(c, 0x00462500, 0x007A9C5B);  // 007A9C56 call 0x00462500
    Push(c, c.esi);  // 007A9C5B push esi
    CallAt(c, 0x002F5E10, 0x007A9C61);  // 007A9C5C call 0x002F5E10
    c.ecx = R32(0x9220E8u);  // 007A9C61 mov ecx, [0x009220E8]
    c.esp = c.esp + 0x4u;  // 007A9C67 add esp, 0x04
    c.eax = 0u;  // 007A9C6A xor eax, eax
    c.ecx = c.ecx - 1u;  // 007A9C6C dec ecx
loc_007A9C6D:
    W32(0x92211Cu, c.eax);  // 007A9C6D mov [0x0092211C], eax
    W32(0x9220E8u, c.ecx);  // 007A9C72 mov [0x009220E8], ecx
loc_007A9C78:
    c.ecx = R32(c.esp + 0x4u);  // 007A9C78 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 007A9C7C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A9C83 pop esi
    c.esp = c.esp + 0xCu;  // 007A9C84 add esp, 0x0C
    return Ret(c);  // 007A9C87 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0078F800) { decomp::BroLvl_drageeth_Nop_78F800(ctx); }
DECOMP_FUNC(0078F810) { decomp::BroLvl_drageeth_Nop_78F810(ctx); }
DECOMP_FUNC(0078F820) { decomp::BroLvl_drageeth_LevelApi_Empty74(ctx); }
DECOMP_FUNC(0078F830) { decomp::BroLvl_drageeth_LevelApi_Empty74_78F830(ctx); }
DECOMP_FUNC(0078F840) { decomp::BroLvl_drageeth_LevelApi_BothTrue(ctx); }
DECOMP_FUNC(0078F8F0) { decomp::BroLvl_drageeth_Nop_78F8F0(ctx); }
DECOMP_FUNC(0078F900) { decomp::BroLvl_drageeth_Nop_78F900(ctx); }
DECOMP_FUNC(0078F910) { decomp::BroLvl_drageeth_Nop_78F910(ctx); }
DECOMP_FUNC(00791210) { decomp::BroLvl_drageeth_EntDelete(ctx); }
DECOMP_FUNC(00792730) { decomp::ScrField_C8CE86D6_DRAGEETH(ctx); }
DECOMP_FUNC(00792780) { decomp::ScrField_D4D42A1D_DRAGEETH(ctx); }
DECOMP_FUNC(007927D0) { decomp::ScrField_CC9734DC_DRAGEETH(ctx); }
DECOMP_FUNC(00792820) { decomp::ScrField_2E267BEB_DRAGEETH(ctx); }
DECOMP_FUNC(00792870) { decomp::BroLvl_drageeth_GetEntKey1B231515(ctx); }
DECOMP_FUNC(007928A0) { decomp::ScrField_0032BC4B_DRAGEETH(ctx); }
DECOMP_FUNC(007928F0) { decomp::ScrField_7B6F1CB4_DRAGEETH(ctx); }
DECOMP_FUNC(00792940) { decomp::ScrField_ED4F70C4_DRAGEETH(ctx); }
DECOMP_FUNC(00792990) { decomp::BroLvl_drageeth_LevelApi_AnimHandle(ctx); }
DECOMP_FUNC(00794E80) { decomp::BroLvl_drageeth_EntFlagD4D42A1D(ctx); }
DECOMP_FUNC(00794F20) { decomp::ScrField_2E267BEB_IsDefined_DRAGEETH(ctx); }
DECOMP_FUNC(00794F80) { decomp::ScrField_0032BC4B_IsDefined_DRAGEETH(ctx); }
DECOMP_FUNC(007965C0) { decomp::BroLvl_drageeth_StartThread796030(ctx); }
DECOMP_FUNC(00797FF0) { decomp::BroLvl_drageeth_GetEntKey5E241A2A(ctx); }
DECOMP_FUNC(00798020) { decomp::ScrField_5E241A2A_IsDefined_DRAGEETH(ctx); }
DECOMP_FUNC(00798090) { decomp::BroLvl_drageeth_GetEntKeyC5121AEE(ctx); }
DECOMP_FUNC(0079C310) { decomp::BroLvl_drageeth_GetEntKey0001CD93(ctx); }
DECOMP_FUNC(0079C9B0) { decomp::BroLvl_drageeth_StartThreads792D30(ctx); }
DECOMP_FUNC(0079DB70) { decomp::BroLvl_drageeth_StartThreads79D9A0(ctx); }
DECOMP_FUNC(0079DBD0) { decomp::BroLvl_drageeth_StartThread799D90(ctx); }
DECOMP_FUNC(0079DFB0) { decomp::BroLvl_drageeth_StartThread79CF00(ctx); }
DECOMP_FUNC(007A1D50) { decomp::BroLvl_drageeth_GetEntKeyCBA2ABE2(ctx); }
DECOMP_FUNC(007A6FB0) { decomp::BroLvl_drageeth_SetVarAccessors(ctx); }
DECOMP_FUNC(007A72B0) { decomp::BroLvl_drageeth_Shutdown(ctx); }
DECOMP_FUNC(007A8ED0) { decomp::StaticHashMap_9220F0_CreateOrDestroy_DRAGEETH(ctx); }
DECOMP_FUNC(007A8F80) { decomp::StaticHashMap_9220F4_CreateOrDestroy_DRAGEETH(ctx); }
DECOMP_FUNC(007A9030) { decomp::StaticHashMap_9220F8_CreateOrDestroy_DRAGEETH(ctx); }
DECOMP_FUNC(007A90E0) { decomp::StaticHashMap_9220FC_CreateOrDestroy_DRAGEETH(ctx); }
DECOMP_FUNC(007A9190) { decomp::StaticHashMap_922100_CreateOrDestroy_DRAGEETH(ctx); }
DECOMP_FUNC(007A9240) { decomp::StaticHashMap_922104_CreateOrDestroy_DRAGEETH(ctx); }
DECOMP_FUNC(007A92F0) { decomp::StaticHashMap_922108_CreateOrDestroy_DRAGEETH(ctx); }
DECOMP_FUNC(007A93A0) { decomp::StaticHashMap_92210C_CreateOrDestroy_DRAGEETH(ctx); }
DECOMP_FUNC(007A9450) { decomp::StaticHashMap_009220F0_SetString_DRAGEETH(ctx); }
DECOMP_FUNC(007A9510) { decomp::StaticHashMap_009220F0_Get_DRAGEETH(ctx); }
DECOMP_FUNC(007A95B0) { decomp::BroLvl_drageeth_VarsA_Set(ctx); }
DECOMP_FUNC(007A95F0) { decomp::BroLvl_drageeth_VarsA_Get(ctx); }
DECOMP_FUNC(007A9620) { decomp::BroLvl_drageeth_VarsB_SetFloat(ctx); }
DECOMP_FUNC(007A9670) { decomp::BroLvl_drageeth_VarsB_GetFloat(ctx); }
DECOMP_FUNC(007A96A0) { decomp::BroLvl_drageeth_VarsA_Set_7A96A0(ctx); }
DECOMP_FUNC(007A96E0) { decomp::BroLvl_drageeth_VarsC_Get(ctx); }
DECOMP_FUNC(007A9710) { decomp::StaticHashMap_00922100_SetString_DRAGEETH(ctx); }
DECOMP_FUNC(007A97D0) { decomp::StaticHashMap_00922100_Get_DRAGEETH(ctx); }
DECOMP_FUNC(007A9870) { decomp::BroLvl_drageeth_VarsA_Set_7A9870(ctx); }
DECOMP_FUNC(007A98B0) { decomp::BroLvl_drageeth_VarsA_Get_7A98B0(ctx); }
DECOMP_FUNC(007A98E0) { decomp::BroLvl_drageeth_VarsB_SetFloat_7A98E0(ctx); }
DECOMP_FUNC(007A9930) { decomp::BroLvl_drageeth_VarsB_GetFloat_7A9930(ctx); }
DECOMP_FUNC(007A9960) { decomp::BroLvl_drageeth_VarsA_Set_7A9960(ctx); }
DECOMP_FUNC(007A99A0) { decomp::BroLvl_drageeth_VarsC_Get_7A99A0(ctx); }
DECOMP_FUNC(007A99D0) { decomp::StaticHashMap_922110_CreateOrDestroy_DRAGEETH(ctx); }
DECOMP_FUNC(007A9A80) { decomp::StaticHashMap_922114_CreateOrDestroy_DRAGEETH(ctx); }
DECOMP_FUNC(007A9B30) { decomp::StaticHashMap_922118_CreateOrDestroy_DRAGEETH(ctx); }
DECOMP_FUNC(007A9BE0) { decomp::StaticHashMap_92211C_CreateOrDestroy_DRAGEETH(ctx); }
