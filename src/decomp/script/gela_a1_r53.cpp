// script / GELA mission section, agent 1 round 53: the gela level script's functions whose code is the same, instruction
// for instruction, as a PROLOGUE or ORAN function decompiled in rounds 38-48 (only the addresses differ: the section's own
// callees, globals, keys and vtables), drafted by tools/decomp/draft.py and reviewed against the game's listing (each
// line keeps the instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_gela_Nop_5B7DA0 (005B7DA0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_gela_Nop_5B7DA0(X86Context& c) {
    return Ret(c);  // 005B7DA0 ret
}

// BroLvl_gela_Nop_5B7DB0 (005B7DB0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_gela_Nop_5B7DB0(X86Context& c) {
    return Ret(c);  // 005B7DB0 ret
}

// BroLvl_gela_Nop_5B8710 (005B8710): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_gela_Nop_5B8710(X86Context& c) {
    return Ret(c);  // 005B8710 ret
}

// BroLvl_gela_Nop_5B8EB0 (005B8EB0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_gela_Nop_5B8EB0(X86Context& c) {
    return Ret(c);  // 005B8EB0 ret
}

// BroLvl_gela_Nop_5BAF10 (005BAF10): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_gela_Nop_5BAF10(X86Context& c) {
    return Ret(c);  // 005BAF10 ret
}

// BroLvl_gela_LevelApi_Empty74 (005BC6B0): the level callback at +0x74: a tail jump to BroScr_EmptyFunc_77 (0x124AA0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_gela_LevelApi_Empty74(X86Context& c) {
    return Jump(c, 0x00124AA0);  // 005BC6B0 jmp 0x00124AA0
}

// BroLvl_gela_LevelApi_Empty74_5BC790 (005BC790): the level callback at +0x74: a tail jump to 0x124BC0 (0x124BC0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_gela_LevelApi_Empty74_5BC790(X86Context& c) {
    return Jump(c, 0x00124BC0);  // 005BC790 jmp 0x00124BC0
}

// BroLvl_gela_LevelApi_BothTrue (005BC7A0): the level callback at +0x5C: BroScr_ReturnTrue_2 (0x124BD0) called twice, al 1 when the second answers true (its low byte not 0), else 0 (the same code as BroLvl_prologue_LevelApi_BothTrue, 0x0041B890, of PROLOGUE)
void BroLvl_gela_LevelApi_BothTrue(X86Context& c) {
    CallAt(c, 0x00124BD0, 0x005BC7A5);  // 005BC7A0 call 0x00124BD0
    CallAt(c, 0x00124BD0, 0x005BC7AA);  // 005BC7A5 call 0x00124BD0
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 005BC7AC setnz al
    return Ret(c);  // 005BC7AF ret
}

// BroLvl_gela_LevelApi_AnimHandle (005BC920): the level callback at +0x58: (a, hi, b, lo) the function at 0x5BC6C0 with (a, b, 0, hi << 16 + lo); returns what that returns (the same code as BroLvl_prologue_LevelApi_AnimHandle, 0x0041B9B0, of PROLOGUE)
void BroLvl_gela_LevelApi_AnimHandle(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 005BC920 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x10u);  // 005BC924 mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 005BC928 mov ecx, [esp+0x0C]
    c.eax = c.eax << 16u;  // 005BC92C shl eax, 0x10
    c.eax = c.eax + c.edx;  // 005BC92F add eax, edx
    c.edx = R32(c.esp + 0x4u);  // 005BC931 mov edx, [esp+0x04]
    Push(c, c.eax);  // 005BC935 push eax
    Push(c, 0x0u);  // 005BC936 push 0x00
    Push(c, c.ecx);  // 005BC938 push ecx
    Push(c, c.edx);  // 005BC939 push edx
    CallAt(c, 0x005BC6C0, 0x005BC93F);  // 005BC93A call 0x005BC6C0
    c.esp = c.esp + 0x10u;  // 005BC93F add esp, 0x10
    return Ret(c);  // 005BC942 ret
}

// BroLvl_gela_Nop_5BC950 (005BC950): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_gela_Nop_5BC950(X86Context& c) {
    return Ret(c);  // 005BC950 ret
}

// BroLvl_gela_Nop_5BC960 (005BC960): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_gela_Nop_5BC960(X86Context& c) {
    return Ret(c);  // 005BC960 ret
}

// BroLvl_gela_Nop_5BC9C0 (005BC9C0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_gela_Nop_5BC9C0(X86Context& c) {
    return Ret(c);  // 005BC9C0 ret
}

// ScrField_C8CE86D6_GELA (005C2760): (ent) key 0xC8CE86D6 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_C8CE86D6_GELA(X86Context& c) {
    Push(c, c.ecx);  // 005C2760 push ecx
    c.eax = R32(c.esp + 0x8u);  // 005C2761 mov eax, [esp+0x08]
    Push(c, c.esi);  // 005C2765 push esi
    Push(c, c.eax);  // 005C2766 push eax
    CallAt(c, 0x0011DB20, 0x005C276C);  // 005C2767 call 0x0011DB20
    c.esi = c.eax;  // 005C276C mov esi, eax
    c.esp = c.esp + 0x4u;  // 005C276E add esp, 0x04
    if (c.esi == 0) {  // 005C2773 jnz 0x005C277A
        c.esi = 0x922E94u;  // 005C2775 mov esi, 0x922E94
    }
    Push(c, 0xC8CE86D6u);  // 005C277A push 0xC8CE86D6
    c.ecx = c.esi;  // 005C277F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005C2786);  // 005C2781 call 0x0011DB70
    if (c.eax == 0) {  // 005C2788 jnz 0x005C27A5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005C278A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 005C2790 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 005C2794 mov edx, [esp+0x04]
        Push(c, c.edx);  // 005C2798 push edx
        Push(c, 0xC8CE86D6u);  // 005C2799 push 0xC8CE86D6
        c.ecx = c.esi;  // 005C279E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005C27A5);  // 005C27A0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 005C27A5 pop esi
    c.ecx = Pop(c);  // 005C27A6 pop ecx
    return Ret(c);  // 005C27A7 ret
}

// ScrField_408E5187_GELA (005C27B0): (ent) key 0x408E5187 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_408E5187_GELA(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 005C27B0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 005C27B4 push esi
    Push(c, c.eax);  // 005C27B5 push eax
    CallAt(c, 0x0011DB20, 0x005C27BB);  // 005C27B6 call 0x0011DB20
    c.esi = c.eax;  // 005C27BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 005C27BD add esp, 0x04
    if (c.esi == 0) {  // 005C27C2 jnz 0x005C27C9
        c.esi = 0x922E94u;  // 005C27C4 mov esi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 005C27C9 push 0x408E5187
    c.ecx = c.esi;  // 005C27CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005C27D5);  // 005C27D0 call 0x0011DB70
    if (c.eax == 0) {  // 005C27D7 jnz 0x005C27EB
        c.eax = R32(0x922EC0u);  // 005C27D9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005C27DE push eax
        Push(c, 0x408E5187u);  // 005C27DF push 0x408E5187
        c.ecx = c.esi;  // 005C27E4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005C27EB);  // 005C27E6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 005C27EB pop esi
    return Ret(c);  // 005C27EC ret
}

// ScrField_33227998_GELA (005C27F0): (ent) key 0x33227998 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_33227998_GELA(X86Context& c) {
    Push(c, c.ecx);  // 005C27F0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 005C27F1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 005C27F5 push esi
    Push(c, c.eax);  // 005C27F6 push eax
    CallAt(c, 0x0011DB20, 0x005C27FC);  // 005C27F7 call 0x0011DB20
    c.esi = c.eax;  // 005C27FC mov esi, eax
    c.esp = c.esp + 0x4u;  // 005C27FE add esp, 0x04
    if (c.esi == 0) {  // 005C2803 jnz 0x005C280A
        c.esi = 0x922E94u;  // 005C2805 mov esi, 0x922E94
    }
    Push(c, 0x33227998u);  // 005C280A push 0x33227998
    c.ecx = c.esi;  // 005C280F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005C2816);  // 005C2811 call 0x0011DB70
    if (c.eax == 0) {  // 005C2818 jnz 0x005C2835
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005C281A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 005C2820 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 005C2824 mov edx, [esp+0x04]
        Push(c, c.edx);  // 005C2828 push edx
        Push(c, 0x33227998u);  // 005C2829 push 0x33227998
        c.ecx = c.esi;  // 005C282E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005C2835);  // 005C2830 call 0x0011EA10
    }
    c.esi = Pop(c);  // 005C2835 pop esi
    c.ecx = Pop(c);  // 005C2836 pop ecx
    return Ret(c);  // 005C2837 ret
}

// ScrField_0B74E4E8_GELA (005C28C0): (ent) key 0x0B74E4E8 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_0B74E4E8_GELA(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 005C28C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 005C28C4 push esi
    Push(c, c.eax);  // 005C28C5 push eax
    CallAt(c, 0x0011DB20, 0x005C28CB);  // 005C28C6 call 0x0011DB20
    c.esi = c.eax;  // 005C28CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 005C28CD add esp, 0x04
    if (c.esi == 0) {  // 005C28D2 jnz 0x005C28D9
        c.esi = 0x922E94u;  // 005C28D4 mov esi, 0x922E94
    }
    Push(c, 0xB74E4E8u);  // 005C28D9 push 0xB74E4E8
    c.ecx = c.esi;  // 005C28DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005C28E5);  // 005C28E0 call 0x0011DB70
    if (c.eax == 0) {  // 005C28E7 jnz 0x005C28FB
        c.eax = R32(0x922EC0u);  // 005C28E9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005C28EE push eax
        Push(c, 0xB74E4E8u);  // 005C28EF push 0xB74E4E8
        c.ecx = c.esi;  // 005C28F4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005C28FB);  // 005C28F6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 005C28FB pop esi
    return Ret(c);  // 005C28FC ret
}

// ScrField_tank_firing_IsDefined_GELA (005C2900): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0xB74E4E8 naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_firing_IsDefined_PROLOGUE, 0x00422FD0, of PROLOGUE)
void ScrField_tank_firing_IsDefined_GELA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 005C2900 push edi
    c.edi = R32(c.esp + 0x8u);  // 005C2901 mov edi, [esp+0x08]
    Push(c, c.edi);  // 005C2905 push edi
    CallAt(c, R32(0x922214u), 0x005C290C);  // 005C2906 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 005C290C add esp, 0x04
    if (c.eax != 0) {  // 005C2911 jz 0x005C2920
        Push(c, c.edi);  // 005C2913 push edi
        CallAt(c, 0x0011DB20, 0x005C2919);  // 005C2914 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 005C2919 add esp, 0x04
        if (c.eax != 0) goto loc_005C2927;  // 005C291E jnz 0x005C2927
    }
    W8(c.esi, uint8_t(0x0u));  // 005C2920 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 005C2923 mov eax, esi
    c.edi = Pop(c);  // 005C2925 pop edi
    return Ret(c);  // 005C2926 ret
loc_005C2927:
    Push(c, 0xB74E4E8u);  // 005C2927 push 0xB74E4E8
    c.ecx = c.eax;  // 005C292C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x005C2933);  // 005C292E call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 005C2935 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 005C293B jz 0x005C294A
        c.eax = R32(c.eax);  // 005C293D mov eax, [eax]
        SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 005C2941 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 005C2944 mov byte ptr [esi], al
        c.eax = c.esi;  // 005C2946 mov eax, esi
        c.edi = Pop(c);  // 005C2948 pop edi
        return Ret(c);  // 005C2949 ret
    }
    c.eax = c.ecx;  // 005C294A mov eax, ecx
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 005C294E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 005C2951 mov byte ptr [esi], al
    c.eax = c.esi;  // 005C2953 mov eax, esi
    c.edi = Pop(c);  // 005C2955 pop edi
    return Ret(c);  // 005C2956 ret
}

// BroLvl_gela_GetEntKeyFE9BB316 (005D5490): (ent) the value of key 0xFE9BB316 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_gela_GetEntKeyFE9BB316(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 005D5490 mov eax, [esp+0x04]
    Push(c, c.eax);  // 005D5494 push eax
    CallAt(c, 0x0011DB20, 0x005D549A);  // 005D5495 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005D549A add esp, 0x04
    if (c.eax == 0) {  // 005D549F jnz 0x005D54A6
        c.eax = 0x922E94u;  // 005D54A1 mov eax, 0x922E94
    }
    Push(c, 0xFE9BB316u);  // 005D54A6 push 0xFE9BB316
    c.ecx = c.eax;  // 005D54AB mov ecx, eax
    CallAt(c, 0x0045CD50, 0x005D54B2);  // 005D54AD call 0x0045CD50
    return Ret(c);  // 005D54B2 ret
}

// ScrField_tank_targets_IsDefined_GELA (005D54C0): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0xFE9BB316 naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_targets_IsDefined_PROLOGUE, 0x00432D30, of PROLOGUE)
void ScrField_tank_targets_IsDefined_GELA(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 005D54C0 sub esp, 0x0C
    Push(c, c.edi);  // 005D54C3 push edi
    c.edi = R32(c.esp + 0x14u);  // 005D54C4 mov edi, [esp+0x14]
    Push(c, c.edi);  // 005D54C8 push edi
    CallAt(c, R32(0x922214u), 0x005D54CF);  // 005D54C9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 005D54CF add esp, 0x04
    if (c.eax != 0) {  // 005D54D4 jz 0x005D54E3
        Push(c, c.edi);  // 005D54D6 push edi
        CallAt(c, 0x0011DB20, 0x005D54DC);  // 005D54D7 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 005D54DC add esp, 0x04
        if (c.eax != 0) goto loc_005D54ED;  // 005D54E1 jnz 0x005D54ED
    }
    W8(c.esi, uint8_t(0x0u));  // 005D54E3 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 005D54E6 mov eax, esi
    c.edi = Pop(c);  // 005D54E8 pop edi
    c.esp = c.esp + 0xCu;  // 005D54E9 add esp, 0x0C
    return Ret(c);  // 005D54EC ret
loc_005D54ED:
    Push(c, 0xFE9BB316u);  // 005D54ED push 0xFE9BB316
    c.ecx = c.esp + 0x8u;  // 005D54F2 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005D54F6 push ecx
    c.ecx = c.eax;  // 005D54F7 mov ecx, eax
    CallAt(c, 0x0045CD00, 0x005D54FE);  // 005D54F9 call 0x0045CD00
    c.edi = R32(c.eax + 0x4u);  // 005D54FE mov edi, [eax+0x04]
    SetLow8(c.eax, (c.edi != 0) ? 1u : 0u);  // 005D5503 setnz al
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 005D5508 mov eax, [esp+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 005D550C setnz dl
    ua = c.eax;
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 005D5511 mov byte ptr [esi], dl
    if (ua != 0) {  // 005D5513 jz 0x005D551E
        Push(c, c.eax);  // 005D5515 push eax
        CallAt(c, 0x002F5E10, 0x005D551B);  // 005D5516 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D551B add esp, 0x04
    }
    c.eax = c.esi;  // 005D551E mov eax, esi
    c.edi = Pop(c);  // 005D5520 pop edi
    c.esp = c.esp + 0xCu;  // 005D5521 add esp, 0x0C
    return Ret(c);  // 005D5524 ret
}

// BroLvl_gela_PushEntArrayFE9BB316 (005DD310): (ent, value) value added at the end (DynArray_PushBack, from its stack slot) of the array under key 0xFE9BB316 of the entity's script object (the empty table 0x922E94 when it has none) (the same code as BroLvl_prologue_PushEntArrayFE9BB316, 0x0043D320, of PROLOGUE)
void BroLvl_gela_PushEntArrayFE9BB316(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 005DD310 mov eax, [esp+0x04]
    Push(c, c.eax);  // 005DD314 push eax
    CallAt(c, 0x0011DB20, 0x005DD31A);  // 005DD315 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005DD31A add esp, 0x04
    if (c.eax == 0) {  // 005DD31F jnz 0x005DD326
        c.eax = 0x922E94u;  // 005DD321 mov eax, 0x922E94
    }
    Push(c, 0xFE9BB316u);  // 005DD326 push 0xFE9BB316
    c.ecx = c.eax;  // 005DD32B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x005DD332);  // 005DD32D call 0x0045CD50
    c.ecx = c.esp + 0x8u;  // 005DD332 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005DD336 push ecx
    c.ecx = c.eax;  // 005DD337 mov ecx, eax
    CallAt(c, 0x00015B50, 0x005DD33E);  // 005DD339 call 0x00015B50
    return Ret(c);  // 005DD33E ret
}

// BroLvl_gela_RemoveEntArrayFE9BB316 (005DD340): (ent, value, del) value taken out of the array under key 0xFE9BB316 of the entity's script object (ScriptKeyTable_GetArray, PtrArray_RemoveValue); value deleted (0x922540) when del is set (the same code as BroLvl_prologue_RemoveEntArrayFE9BB316, 0x0043D350, of PROLOGUE)
void BroLvl_gela_RemoveEntArrayFE9BB316(X86Context& c) {
    Push(c, c.esi);  // 005DD340 push esi
    c.esi = R32(c.esp + 0xCu);  // 005DD341 mov esi, [esp+0x0C]
    Push(c, c.ecx);  // 005DD345 push ecx
    c.eax = c.esp;  // 005DD346 mov eax, esp
    W32(c.eax, c.esi);  // 005DD348 mov [eax], esi
    c.eax = R32(c.esp + 0xCu);  // 005DD34A mov eax, [esp+0x0C]
    Push(c, c.eax);  // 005DD34E push eax
    CallAt(c, 0x0011DB20, 0x005DD354);  // 005DD34F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005DD354 add esp, 0x04
    if (c.eax == 0) {  // 005DD359 jnz 0x005DD360
        c.eax = 0x922E94u;  // 005DD35B mov eax, 0x922E94
    }
    Push(c, 0xFE9BB316u);  // 005DD360 push 0xFE9BB316
    c.ecx = c.eax;  // 005DD365 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x005DD36C);  // 005DD367 call 0x0045CD50
    Push(c, c.eax);  // 005DD36C push eax
    CallAt(c, 0x0019BA60, 0x005DD372);  // 005DD36D call 0x0019BA60
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 005DD372 mov al, byte ptr [esp+0x18]
    c.esp = c.esp + 0x8u;  // 005DD376 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 005DD37B jz 0x005DD387
        Push(c, c.esi);  // 005DD37D push esi
        CallAt(c, R32(0x922540u), 0x005DD384);  // 005DD37E call [0x00922540]
        c.esp = c.esp + 0x4u;  // 005DD384 add esp, 0x04
    }
    c.esi = Pop(c);  // 005DD387 pop esi
    return Ret(c);  // 005DD388 ret
}

// BroLvl_gela_GetEntKey0001CD93 (005DD670): (ent) the value of key 0x0001CD93 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x602A40 (0x602A40) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_gela_GetEntKey0001CD93(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 005DD670 mov eax, [esp+0x04]
    Push(c, c.eax);  // 005DD674 push eax
    CallAt(c, 0x0011DB20, 0x005DD67A);  // 005DD675 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005DD67A add esp, 0x04
    if (c.eax == 0) {  // 005DD67F jnz 0x005DD686
        c.eax = 0x922E94u;  // 005DD681 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005DD686 push 0x1CD93
    c.ecx = c.eax;  // 005DD68B mov ecx, eax
    CallAt(c, 0x00602A40, 0x005DD692);  // 005DD68D call 0x00602A40
    return Ret(c);  // 005DD692 ret
}

// BroLvl_gela_SetVarAccessors (005FA8A0): (table) the level variable accessors put in the table's slots +0x14 to +0x50 (0x603360 to 0x6038B0) (the same code as BroLvl_prologue_SetVarAccessors, 0x004533D0, of PROLOGUE)
void BroLvl_gela_SetVarAccessors(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 005FA8A0 mov eax, [esp+0x04]
    W32(c.eax + 0x14u, 0x603360u);  // 005FA8A4 mov dword ptr [eax+0x14], 0x603360
    W32(c.eax + 0x18u, 0x603420u);  // 005FA8AB mov dword ptr [eax+0x18], 0x603420
    W32(c.eax + 0x1Cu, 0x6034C0u);  // 005FA8B2 mov dword ptr [eax+0x1C], 0x6034C0
    W32(c.eax + 0x20u, 0x603500u);  // 005FA8B9 mov dword ptr [eax+0x20], 0x603500
    W32(c.eax + 0x24u, 0x603530u);  // 005FA8C0 mov dword ptr [eax+0x24], 0x603530
    W32(c.eax + 0x28u, 0x603580u);  // 005FA8C7 mov dword ptr [eax+0x28], 0x603580
    W32(c.eax + 0x2Cu, 0x6035B0u);  // 005FA8CE mov dword ptr [eax+0x2C], 0x6035B0
    W32(c.eax + 0x30u, 0x6035F0u);  // 005FA8D5 mov dword ptr [eax+0x30], 0x6035F0
    W32(c.eax + 0x34u, 0x603620u);  // 005FA8DC mov dword ptr [eax+0x34], 0x603620
    W32(c.eax + 0x38u, 0x6036E0u);  // 005FA8E3 mov dword ptr [eax+0x38], 0x6036E0
    W32(c.eax + 0x3Cu, 0x603780u);  // 005FA8EA mov dword ptr [eax+0x3C], 0x603780
    W32(c.eax + 0x40u, 0x6037C0u);  // 005FA8F1 mov dword ptr [eax+0x40], 0x6037C0
    W32(c.eax + 0x44u, 0x6037F0u);  // 005FA8F8 mov dword ptr [eax+0x44], 0x6037F0
    W32(c.eax + 0x48u, 0x603840u);  // 005FA8FF mov dword ptr [eax+0x48], 0x603840
    W32(c.eax + 0x4Cu, 0x603870u);  // 005FA906 mov dword ptr [eax+0x4C], 0x603870
    W32(c.eax + 0x50u, 0x6038B0u);  // 005FA90D mov dword ptr [eax+0x50], 0x6038B0
    return Ret(c);  // 005FA914 ret
}

// BroLvl_gela_Shutdown (005FBFD0): the objects at 0x921EC4 and 0x921EC8, when there are any, deleted (their deleting destructor, flag 1); the words 0x921EBC, 0x921EC0, 0x921EC4, 0x921EC8, 0x922EE0, 0x922EE4, 0x922EF8 and 0x922EFC cleared; the twelve static hash maps destroyed (the section's StaticHashMap_..._CreateOrDestroy_GELA functions with 1) (the same code as BroLvl_oran_Shutdown, 0x004A6E10, of ORAN)
void BroLvl_gela_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x921EC4u);  // 005FBFD0 mov ecx, [0x00921EC4]
    Push(c, c.esi);  // 005FBFD6 push esi
    c.esi = 0u;  // 005FBFD7 xor esi, esi
    if (c.ecx != c.esi) {  // 005FBFDB jz 0x005FBFE3
        c.eax = R32(c.ecx);  // 005FBFDD mov eax, [ecx]
        Push(c, 0x1u);  // 005FBFDF push 0x01
        CallAt(c, R32(c.eax), 0x005FBFE3);  // 005FBFE1 call [eax]
    }
    c.ecx = R32(0x921EC8u);  // 005FBFE3 mov ecx, [0x00921EC8]
    ua = c.ecx; ub = c.esi;
    W32(0x921EC4u, c.esi);  // 005FBFEB mov [0x00921EC4], esi
    W32(0x921EBCu, c.esi);  // 005FBFF1 mov [0x00921EBC], esi
    W32(0x922EF8u, c.esi);  // 005FBFF7 mov [0x00922EF8], esi
    W32(0x922EE0u, c.esi);  // 005FBFFD mov [0x00922EE0], esi
    if (ua != ub) {  // 005FC003 jz 0x005FC00B
        c.edx = R32(c.ecx);  // 005FC005 mov edx, [ecx]
        Push(c, 0x1u);  // 005FC007 push 0x01
        CallAt(c, R32(c.edx), 0x005FC00B);  // 005FC009 call [edx]
    }
    Push(c, 0x1u);  // 005FC00B push 0x01
    W32(0x921EC8u, c.esi);  // 005FC00D mov [0x00921EC8], esi
    W32(0x921EC0u, c.esi);  // 005FC013 mov [0x00921EC0], esi
    W32(0x922EFCu, c.esi);  // 005FC019 mov [0x00922EFC], esi
    W32(0x922EE4u, c.esi);  // 005FC01F mov [0x00922EE4], esi
    CallAt(c, 0x00602DE0, 0x005FC02A);  // 005FC025 call 0x00602DE0
    Push(c, 0x1u);  // 005FC02A push 0x01
    CallAt(c, 0x006038E0, 0x005FC031);  // 005FC02C call 0x006038E0
    Push(c, 0x1u);  // 005FC031 push 0x01
    CallAt(c, 0x00603990, 0x005FC038);  // 005FC033 call 0x00603990
    Push(c, 0x1u);  // 005FC038 push 0x01
    CallAt(c, 0x00602E90, 0x005FC03F);  // 005FC03A call 0x00602E90
    Push(c, 0x1u);  // 005FC03F push 0x01
    CallAt(c, 0x00602F40, 0x005FC046);  // 005FC041 call 0x00602F40
    Push(c, 0x1u);  // 005FC046 push 0x01
    CallAt(c, 0x00602FF0, 0x005FC04D);  // 005FC048 call 0x00602FF0
    Push(c, 0x1u);  // 005FC04D push 0x01
    CallAt(c, 0x006030A0, 0x005FC054);  // 005FC04F call 0x006030A0
    Push(c, 0x1u);  // 005FC054 push 0x01
    CallAt(c, 0x00603A40, 0x005FC05B);  // 005FC056 call 0x00603A40
    Push(c, 0x1u);  // 005FC05B push 0x01
    CallAt(c, 0x00603150, 0x005FC062);  // 005FC05D call 0x00603150
    Push(c, 0x1u);  // 005FC062 push 0x01
    CallAt(c, 0x00603AF0, 0x005FC069);  // 005FC064 call 0x00603AF0
    Push(c, 0x1u);  // 005FC069 push 0x01
    CallAt(c, 0x00603200, 0x005FC070);  // 005FC06B call 0x00603200
    Push(c, 0x1u);  // 005FC070 push 0x01
    CallAt(c, 0x006032B0, 0x005FC077);  // 005FC072 call 0x006032B0
    c.esp = c.esp + 0x30u;  // 005FC077 add esp, 0x30
    c.esi = Pop(c);  // 005FC07A pop esi
    return Ret(c);  // 005FC07B ret
}

// AeThreadFunctor4_ent_ent_hash_ent_Invoke_GELA (00602260): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor4_ent_ent_hash_ent_Invoke, 0x004593C0, of PROLOGUE)
void AeThreadFunctor4_ent_ent_hash_ent_Invoke_GELA(X86Context& c) {
    c.edx = R32(c.ecx + 0x14u);  // 00602260 mov edx, [ecx+0x14]
    Push(c, c.ecx);  // 00602263 push ecx
    c.eax = c.esp;  // 00602264 mov eax, esp
    W32(c.eax, c.edx);  // 00602266 mov [eax], edx
    c.eax = R32(c.ecx + 0x10u);  // 00602268 mov eax, [ecx+0x10]
    c.edx = R32(c.ecx + 0xCu);  // 0060226B mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0060226E push eax
    Push(c, c.ecx);  // 0060226F push ecx
    c.eax = c.esp;  // 00602270 mov eax, esp
    W32(c.eax, c.edx);  // 00602272 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 00602274 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 00602277 push ecx
    c.eax = c.esp;  // 00602278 mov eax, esp
    W32(c.eax, c.edx);  // 0060227A mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0060227F);  // 0060227C call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 0060227F add esp, 0x10
    return Ret(c);  // 00602282 ret
}

// AeThreadFunctor3_ent_ent_hash_Invoke_GELA (00602310): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor3_ent_ent_hash_Invoke, 0x00459C80, of PROLOGUE)
void AeThreadFunctor3_ent_ent_hash_Invoke_GELA(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 00602310 mov eax, [ecx+0x10]
    c.edx = R32(c.ecx + 0xCu);  // 00602313 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 00602316 push eax
    Push(c, c.ecx);  // 00602317 push ecx
    c.eax = c.esp;  // 00602318 mov eax, esp
    W32(c.eax, c.edx);  // 0060231A mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0060231C mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0060231F push ecx
    c.eax = c.esp;  // 00602320 mov eax, esp
    W32(c.eax, c.edx);  // 00602322 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00602327);  // 00602324 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 00602327 add esp, 0x0C
    return Ret(c);  // 0060232A ret
}

// AeThreadFunctor2_ent_i_Invoke_GELA (00602330): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor2_ent_i_Invoke, 0x00459090, of PROLOGUE)
void AeThreadFunctor2_ent_i_Invoke_GELA(X86Context& c) {
    c.eax = R32(c.ecx + 0xCu);  // 00602330 mov eax, [ecx+0x0C]
    c.edx = R32(c.ecx + 0x8u);  // 00602333 mov edx, [ecx+0x08]
    Push(c, c.eax);  // 00602336 push eax
    Push(c, c.ecx);  // 00602337 push ecx
    c.eax = c.esp;  // 00602338 mov eax, esp
    W32(c.eax, c.edx);  // 0060233A mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0060233F);  // 0060233C call [ecx+0x04]
    c.esp = c.esp + 0x8u;  // 0060233F add esp, 0x08
    return Ret(c);  // 00602342 ret
}

// Scr_StartThread_ent_i_f_i_i_GELA (00602430): (ent, body, arguments...) a thread functor (vtable 0x808BB8) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_i_f_i_i_PROLOGUE, 0x0045A5B0, of PROLOGUE)
void Scr_StartThread_ent_i_f_i_i_GELA(X86Context& c) {
    Push(c, 0x1Cu);  // 00602430 push 0x1C
    CallAt(c, R32(0x922928u), 0x00602438);  // 00602432 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 00602438 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0060243C add esp, 0x04
    if (c.eax != 0) {  // 00602441 jz 0x00602479
        c.edx = R32(c.esp + 0x14u);  // 00602443 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 00602447 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0060244A mov edx, [esp+0x1C]
        W32(c.eax, 0x808BB8u);  // 0060244E mov dword ptr [eax], 0x808BB8
        W32(c.eax + 0x8u, c.ecx);  // 00602454 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 00602457 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 00602459 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0060245C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 00602460 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 00602462 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 00602465 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 00602469 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0060246B mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 0060246E mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 00602472 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 00602474 mov [eax+0x18], edx
        goto loc_0060247B;  // 00602477 jmp 0x0060247B
    }
    c.eax = 0u;  // 00602479 xor eax, eax
loc_0060247B:
    c.edx = R32(c.esp + 0x4u);  // 0060247B mov edx, [esp+0x04]
    Push(c, c.edx);  // 0060247F push edx
    c.edx = R32(c.esp + 0xCu);  // 00602480 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 00602484 push eax
    c.eax = R32(c.esp + 0x18u);  // 00602485 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 00602489 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0060248A mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0060248E push eax
    Push(c, c.ecx);  // 0060248F push ecx
    Push(c, c.edx);  // 00602490 push edx
    CallAt(c, R32(0x92216Cu), 0x00602497);  // 00602491 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00602497 add esp, 0x18
    return Ret(c);  // 0060249A ret
}

// Scr_StartThread_ent_ent_f_f_GELA (006024A0): (ent, body, arguments...) a thread functor (vtable 0x808BC4) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_ent_f_f_PROLOGUE, 0x0045A850, of PROLOGUE)
void Scr_StartThread_ent_ent_f_f_GELA(X86Context& c) {
    Push(c, 0x18u);  // 006024A0 push 0x18
    CallAt(c, R32(0x922928u), 0x006024A8);  // 006024A2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 006024A8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 006024AC add esp, 0x04
    if (c.eax != 0) {  // 006024B1 jz 0x006024E0
        c.edx = R32(c.esp + 0x14u);  // 006024B3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 006024B7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 006024BA mov edx, [esp+0x1C]
        W32(c.eax, 0x808BC4u);  // 006024BE mov dword ptr [eax], 0x808BC4
        W32(c.eax + 0x8u, c.ecx);  // 006024C4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 006024C7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 006024C9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 006024CC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 006024D0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 006024D2 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 006024D5 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 006024D9 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 006024DB mov [eax+0x14], edx
        goto loc_006024E2;  // 006024DE jmp 0x006024E2
    }
    c.eax = 0u;  // 006024E0 xor eax, eax
loc_006024E2:
    c.edx = R32(c.esp + 0x4u);  // 006024E2 mov edx, [esp+0x04]
    Push(c, c.edx);  // 006024E6 push edx
    c.edx = R32(c.esp + 0xCu);  // 006024E7 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 006024EB push eax
    c.eax = R32(c.esp + 0x18u);  // 006024EC mov eax, [esp+0x18]
    Push(c, c.ecx);  // 006024F0 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 006024F1 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 006024F5 push eax
    Push(c, c.ecx);  // 006024F6 push ecx
    Push(c, c.edx);  // 006024F7 push edx
    CallAt(c, R32(0x92216Cu), 0x006024FE);  // 006024F8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006024FE add esp, 0x18
    return Ret(c);  // 00602501 ret
}

// Scr_StartThread_ent_ent_hash_str_ent_ent_b_GELA (00602510): (ent, body, arguments...) a thread functor (vtable 0x808C00, built by 0x602350) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_ent_hash_str_ent_ent_b_PROLOGUE, 0x0045AA30, of PROLOGUE)
void Scr_StartThread_ent_ent_hash_str_ent_ent_b_GELA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00602510 push 0xFFFFFFFF
    Push(c, 0x352E9Bu);  // 00602512 push 0x352E9B
    c.eax = R32(c.fs_base);  // 00602517 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060251D push eax
    W32(c.fs_base, c.esp);  // 0060251E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00602525 push ecx
    Push(c, 0x24u);  // 00602526 push 0x24
    CallAt(c, R32(0x922928u), 0x0060252E);  // 00602528 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0060252E add esp, 0x04
    W32(c.esp, c.eax);  // 00602531 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00602536 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0060253E jz 0x00602571
        c.ecx = R32(c.esp + 0x40u);  // 00602540 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x3Cu);  // 00602544 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 00602548 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 00602549 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 0060254D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0060254E mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 00602552 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 00602553 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 00602557 push edx
        c.edx = R32(c.esp + 0x3Cu);  // 00602558 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0060255C push ecx
        Push(c, c.edx);  // 0060255D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0060255E mov edx, [esp+0x3C]
        c.ecx = c.esp + 0x40u;  // 00602562 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 00602566 push ecx
        Push(c, c.edx);  // 00602567 push edx
        c.ecx = c.eax;  // 00602568 mov ecx, eax
        CallAt(c, 0x00602350, 0x0060256F);  // 0060256A call 0x00602350
        goto loc_00602573;  // 0060256F jmp 0x00602573
    }
    c.eax = 0u;  // 00602571 xor eax, eax
loc_00602573:
    c.ecx = R32(c.esp + 0x14u);  // 00602573 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 00602577 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0060257B push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0060257C mov ecx, [esp+0x20]
    Push(c, c.eax);  // 00602580 push eax
    c.eax = R32(c.esp + 0x28u);  // 00602581 mov eax, [esp+0x28]
    Push(c, c.edx);  // 00602585 push edx
    c.edx = R32(c.esp + 0x24u);  // 00602586 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0060258A push eax
    Push(c, c.ecx);  // 0060258B push ecx
    Push(c, c.edx);  // 0060258C push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0060258D mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0060259B);  // 00602595 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0060259B mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0060259F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 006025A6 add esp, 0x28
    return Ret(c);  // 006025A9 ret
}

// AeThreadFunctor_GELA_DeletingDtor (00602620): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_GELA_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 00602620 push esi
    c.esi = c.ecx;  // 00602621 mov esi, ecx
    CallAt(c, 0x00602640, 0x00602628);  // 00602623 call 0x00602640
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0060262D jz 0x00602639
        Push(c, c.esi);  // 0060262F push esi
        CallAt(c, R32(0x92292Cu), 0x00602636);  // 00602630 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 00602636 add esp, 0x04
    }
    c.eax = c.esi;  // 00602639 mov eax, esi
    c.esi = Pop(c);  // 0060263B pop esi
    return Ret(c, 0x4);  // 0060263C ret 0x04
}

// BroLvl_gela_SetVtable7F48D4 (00602640): (ecx object) its vtable set to 0x7F48D4 (the same code as BroLvl_prologue_SetVtable7F48C4, 0x00458FC0, of PROLOGUE)
void BroLvl_gela_SetVtable7F48D4(X86Context& c) {
    W32(c.ecx, 0x7F48D4u);  // 00602640 mov dword ptr [ecx], 0x7F48D4
    return Ret(c);  // 00602646 ret
}

// AeThreadFunctor_GELA_DeletingDtor_602650 (00602650): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_GELA_DeletingDtor_602650(X86Context& c) {
    Push(c, c.esi);  // 00602650 push esi
    c.esi = c.ecx;  // 00602651 mov esi, ecx
    CallAt(c, 0x00602670, 0x00602658);  // 00602653 call 0x00602670
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0060265D jz 0x00602669
        Push(c, c.esi);  // 0060265F push esi
        CallAt(c, R32(0x92292Cu), 0x00602666);  // 00602660 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 00602666 add esp, 0x04
    }
    c.eax = c.esi;  // 00602669 mov eax, esi
    c.esi = Pop(c);  // 0060266B pop esi
    return Ret(c, 0x4);  // 0060266C ret 0x04
}

// BroLvl_gela_Dtor_String10 (00602670): (ecx object) the script string at +0x10 released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_String10, 0x0045C060, of PROLOGUE)
void BroLvl_gela_Dtor_String10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00602670 push 0xFFFFFFFF
    Push(c, 0x352F58u);  // 00602672 push 0x352F58
    c.eax = R32(c.fs_base);  // 00602677 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060267D push eax
    W32(c.fs_base, c.esp);  // 0060267E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00602685 push ecx
    Push(c, c.esi);  // 00602686 push esi
    c.esi = c.ecx;  // 00602687 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00602689 mov [esp+0x04], esi
    c.ecx = c.esi + 0x10u;  // 0060268D lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0x0u);  // 00602690 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0060269D);  // 00602698 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0060269D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 006026A1 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 006026A7 pop esi
    W32(c.fs_base, c.ecx);  // 006026A8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006026AF add esp, 0x10
    return Ret(c);  // 006026B2 ret
}

// BroLvl_gela_KeyTable_SetArrayCopy (006029C0): (ecx table; key, src; ret 8) a new 12-byte array (Scr_Alloc 0xC, zeroed, 0x45C410 from src; 0 when none could be had) put under key (ScriptKeyTable_Set) (an SEH frame) (the same code as BroLvl_prologue_KeyTable_SetArrayCopy, 0x0045CBA0, of PROLOGUE)
void BroLvl_gela_KeyTable_SetArrayCopy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006029C0 push 0xFFFFFFFF
    Push(c, 0x352EFBu);  // 006029C2 push 0x352EFB
    c.eax = R32(c.fs_base);  // 006029C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006029CD push eax
    W32(c.fs_base, c.esp);  // 006029CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006029D5 push ecx
    Push(c, c.esi);  // 006029D6 push esi
    Push(c, c.edi);  // 006029D7 push edi
    Push(c, 0x4u);  // 006029D8 push 0x04
    Push(c, 0xCu);  // 006029DA push 0x0C
    c.edi = c.ecx;  // 006029DC mov edi, ecx
    CallAt(c, 0x002FB3D0, 0x006029E3);  // 006029DE call 0x002FB3D0
    c.esi = c.eax;  // 006029E3 mov esi, eax
    c.esp = c.esp + 0x8u;  // 006029E5 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 006029E8 mov [esp+0x08], esi
    c.eax = 0u;  // 006029EC xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x14u, 0x1u);  // 006029F0 mov dword ptr [esp+0x14], 0x01
    if (ua != ub) {  // 006029F8 jz 0x00602A10
        W32(c.esi, c.eax);  // 006029FA mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 006029FC mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 006029FF mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x20u);  // 00602A02 mov eax, [esp+0x20]
        Push(c, c.eax);  // 00602A06 push eax
        c.ecx = c.esi;  // 00602A07 mov ecx, esi
        CallAt(c, 0x0045C410, 0x00602A0E);  // 00602A09 call 0x0045C410
        goto loc_00602A12;  // 00602A0E jmp 0x00602A12
    }
    c.esi = 0u;  // 00602A10 xor esi, esi
loc_00602A12:
    c.ecx = R32(c.esp + 0x1Cu);  // 00602A12 mov ecx, [esp+0x1C]
    Push(c, c.esi);  // 00602A16 push esi
    Push(c, c.ecx);  // 00602A17 push ecx
    c.ecx = c.edi;  // 00602A18 mov ecx, edi
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00602A1A mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011EA10, 0x00602A27);  // 00602A22 call 0x0011EA10
    c.ecx = R32(c.esp + 0xCu);  // 00602A27 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 00602A2B pop edi
    c.esi = Pop(c);  // 00602A2C pop esi
    W32(c.fs_base, c.ecx);  // 00602A2D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00602A34 add esp, 0x10
    return Ret(c, 0x8);  // 00602A37 ret 0x08
}

// BroLvl_gela_KeyTable_GetArrayOrAdd (00602A40): (ecx table; key; ret 4) the word ScriptKeyTable_Find gives for key; when it has none, an empty array put under key first (0x6029C0) (an SEH frame) (the same code as BroLvl_prologue_KeyTable_GetArrayOrAdd, 0x0045CC20, of PROLOGUE)
void BroLvl_gela_KeyTable_GetArrayOrAdd(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00602A40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00602A46 push 0xFFFFFFFF
    Push(c, 0x352F18u);  // 00602A48 push 0x352F18
    Push(c, c.eax);  // 00602A4D push eax
    W32(c.fs_base, c.esp);  // 00602A4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00602A55 sub esp, 0x0C
    Push(c, c.esi);  // 00602A58 push esi
    Push(c, c.edi);  // 00602A59 push edi
    c.edi = R32(c.esp + 0x24u);  // 00602A5A mov edi, [esp+0x24]
    Push(c, c.edi);  // 00602A5E push edi
    c.esi = c.ecx;  // 00602A5F mov esi, ecx
    CallAt(c, 0x0011DB70, 0x00602A66);  // 00602A61 call 0x0011DB70
    c.ecx = 0u;  // 00602A66 xor ecx, ecx
    if (c.eax == c.ecx) {  // 00602A6A jnz 0x00602A89
        W32(c.esp + 0x8u, c.ecx);  // 00602A6C mov [esp+0x08], ecx
        W32(c.esp + 0xCu, c.ecx);  // 00602A70 mov [esp+0x0C], ecx
        W32(c.esp + 0x10u, c.ecx);  // 00602A74 mov [esp+0x10], ecx
        c.eax = c.esp + 0x8u;  // 00602A78 lea eax, [esp+0x08]
        Push(c, c.eax);  // 00602A7C push eax
        W32(c.esp + 0x20u, c.ecx);  // 00602A7D mov [esp+0x20], ecx
        Push(c, c.edi);  // 00602A81 push edi
        c.ecx = c.esi;  // 00602A82 mov ecx, esi
        CallAt(c, 0x006029C0, 0x00602A89);  // 00602A84 call 0x006029C0
    }
    c.ecx = R32(c.esp + 0x14u);  // 00602A89 mov ecx, [esp+0x14]
    c.eax = R32(c.eax);  // 00602A8D mov eax, [eax]
    c.edi = Pop(c);  // 00602A8F pop edi
    c.esi = Pop(c);  // 00602A90 pop esi
    W32(c.fs_base, c.ecx);  // 00602A91 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00602A98 add esp, 0x18
    return Ret(c, 0x4);  // 00602A9B ret 0x04
}

// Scr_StartThread_ent_vec_f_str_GELA (00602B40): (ent, body, arguments...) a thread functor (vtable 0x80A2D8, built by 0x602750) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_vec_f_str_PROLOGUE, 0x0045B220, of PROLOGUE)
void Scr_StartThread_ent_vec_f_str_GELA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00602B40 push 0xFFFFFFFF
    Push(c, 0x352E9Bu);  // 00602B42 push 0x352E9B
    c.eax = R32(c.fs_base);  // 00602B47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00602B4D push eax
    W32(c.fs_base, c.esp);  // 00602B4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00602B55 push ecx
    Push(c, 0x20u);  // 00602B56 push 0x20
    CallAt(c, R32(0x922928u), 0x00602B5E);  // 00602B58 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00602B5E add esp, 0x04
    W32(c.esp, c.eax);  // 00602B61 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00602B66 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00602B6E jz 0x00602B92
        c.ecx = R32(c.esp + 0x34u);  // 00602B70 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 00602B74 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 00602B78 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 00602B79 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 00602B7D push edx
        Push(c, c.ecx);  // 00602B7E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 00602B7F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 00602B83 lea edx, [esp+0x34]
        Push(c, c.edx);  // 00602B87 push edx
        Push(c, c.ecx);  // 00602B88 push ecx
        c.ecx = c.eax;  // 00602B89 mov ecx, eax
        CallAt(c, 0x00602750, 0x00602B90);  // 00602B8B call 0x00602750
        goto loc_00602B94;  // 00602B90 jmp 0x00602B94
    }
    c.eax = 0u;  // 00602B92 xor eax, eax
loc_00602B94:
    c.edx = R32(c.esp + 0x14u);  // 00602B94 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 00602B98 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 00602B9C push edx
    c.edx = R32(c.esp + 0x20u);  // 00602B9D mov edx, [esp+0x20]
    Push(c, c.eax);  // 00602BA1 push eax
    c.eax = R32(c.esp + 0x30u);  // 00602BA2 mov eax, [esp+0x30]
    Push(c, c.eax);  // 00602BA6 push eax
    c.eax = R32(c.esp + 0x24u);  // 00602BA7 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 00602BAB push ecx
    Push(c, c.edx);  // 00602BAC push edx
    Push(c, c.eax);  // 00602BAD push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00602BAE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x00602BBC);  // 00602BB6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00602BBC mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00602BC0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00602BC7 add esp, 0x28
    return Ret(c);  // 00602BCA ret
}

// AeThreadFunctor_GELA_DeletingDtor_602C70 (00602C70): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_GELA_DeletingDtor_602C70(X86Context& c) {
    Push(c, c.esi);  // 00602C70 push esi
    c.esi = c.ecx;  // 00602C71 mov esi, ecx
    CallAt(c, 0x00602C90, 0x00602C78);  // 00602C73 call 0x00602C90
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00602C7D jz 0x00602C89
        Push(c, c.esi);  // 00602C7F push esi
        CallAt(c, R32(0x92292Cu), 0x00602C86);  // 00602C80 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 00602C86 add esp, 0x04
    }
    c.eax = c.esi;  // 00602C89 mov eax, esi
    c.esi = Pop(c);  // 00602C8B pop esi
    return Ret(c, 0x4);  // 00602C8C ret 0x04
}

// AeThreadFunctor_GELA_DeletingDtor_602CF0 (00602CF0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_GELA_DeletingDtor_602CF0(X86Context& c) {
    Push(c, c.esi);  // 00602CF0 push esi
    c.esi = c.ecx;  // 00602CF1 mov esi, ecx
    CallAt(c, 0x00602D10, 0x00602CF8);  // 00602CF3 call 0x00602D10
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00602CFD jz 0x00602D09
        Push(c, c.esi);  // 00602CFF push esi
        CallAt(c, R32(0x92292Cu), 0x00602D06);  // 00602D00 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 00602D06 add esp, 0x04
    }
    c.eax = c.esi;  // 00602D09 mov eax, esi
    c.esi = Pop(c);  // 00602D0B pop esi
    return Ret(c, 0x4);  // 00602D0C ret 0x04
}

// AeThreadFunctor7_ent_arrent_str_i_f_f_b_GELA_Dtor (00602D10): (ecx functor) its script string at +0x10 released and its block at +0xC freed (Scr_Free), then its vtable set to 0x7F48D4 (an SEH frame) (the same code as AeThreadFunctor7_ent_arrent_str_i_f_f_b_PROLOGUE_Dtor, 0x0045E380, of PROLOGUE)
void AeThreadFunctor7_ent_arrent_str_i_f_f_b_GELA_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00602D10 push 0xFFFFFFFF
    Push(c, 0x352F43u);  // 00602D12 push 0x352F43
    c.eax = R32(c.fs_base);  // 00602D17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00602D1D push eax
    W32(c.fs_base, c.esp);  // 00602D1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00602D25 push ecx
    Push(c, c.esi);  // 00602D26 push esi
    c.esi = c.ecx;  // 00602D27 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00602D29 mov [esp+0x04], esi
    c.ecx = c.esi + 0x18u;  // 00602D2D lea ecx, [esi+0x18]
    W32(c.esp + 0x10u, 0x1u);  // 00602D30 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x00602D3D);  // 00602D38 call 0x0011D640
    c.eax = R32(c.esi + 0xCu);  // 00602D3D mov eax, [esi+0x0C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00602D42 mov byte ptr [esp+0x10], 0x00
    if (ua != 0) {  // 00602D47 jz 0x00602D52
        Push(c, c.eax);  // 00602D49 push eax
        CallAt(c, 0x002F5E10, 0x00602D4F);  // 00602D4A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00602D4F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 00602D52 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 00602D56 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 00602D5C pop esi
    W32(c.fs_base, c.ecx);  // 00602D5D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00602D64 add esp, 0x10
    return Ret(c);  // 00602D67 ret
}

// AeThreadFunctor_GELA_DeletingDtor_602D70 (00602D70): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_GELA_DeletingDtor_602D70(X86Context& c) {
    Push(c, c.esi);  // 00602D70 push esi
    c.esi = c.ecx;  // 00602D71 mov esi, ecx
    CallAt(c, 0x00602D90, 0x00602D78);  // 00602D73 call 0x00602D90
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00602D7D jz 0x00602D89
        Push(c, c.esi);  // 00602D7F push esi
        CallAt(c, R32(0x92292Cu), 0x00602D86);  // 00602D80 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 00602D86 add esp, 0x04
    }
    c.eax = c.esi;  // 00602D89 mov eax, esi
    c.esi = Pop(c);  // 00602D8B pop esi
    return Ret(c, 0x4);  // 00602D8C ret 0x04
}

// AeThreadFunctor_GELA_Dtor_6 (00602D90): (ecx functor) its block at +0xC freed (Scr_Free) and its vtable set to 0x7F48D4 (an SEH frame) (the same code as AeThreadFunctor_PROLOGUE_Dtor_6, 0x0045E3E0, of PROLOGUE)
void AeThreadFunctor_GELA_Dtor_6(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00602D90 push 0xFFFFFFFF
    Push(c, 0x352F58u);  // 00602D92 push 0x352F58
    c.eax = R32(c.fs_base);  // 00602D97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00602D9D push eax
    W32(c.fs_base, c.esp);  // 00602D9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00602DA5 push ecx
    Push(c, c.esi);  // 00602DA6 push esi
    c.esi = c.ecx;  // 00602DA7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00602DA9 mov [esp+0x04], esi
    c.eax = R32(c.esi + 0xCu);  // 00602DAD mov eax, [esi+0x0C]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 00602DB2 mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 00602DBA jz 0x00602DC5
        Push(c, c.eax);  // 00602DBC push eax
        CallAt(c, 0x002F5E10, 0x00602DC2);  // 00602DBD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00602DC2 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 00602DC5 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 00602DC9 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 00602DCF pop esi
    W32(c.fs_base, c.ecx);  // 00602DD0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00602DD7 add esp, 0x10
    return Ret(c);  // 00602DDA ret
}

// StaticHashMap_921ED4_CreateOrDestroy_GELA (00602DE0): (byte destroy) with destroy 0 and no map at [0x00921ED4] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921ECC] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921ED4] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921ED4_CreateOrDestroy_GELA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00602DE0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00602DE6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00602DEA push 0xFFFFFFFF
    Push(c, 0x352F7Bu);  // 00602DEC push 0x352F7B
    Push(c, c.eax);  // 00602DF1 push eax
    c.eax = R32(0x921ED4u);  // 00602DF2 mov eax, [0x00921ED4]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00602DF9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00602E00 push esi
    if (ua == 0) {  // 00602E01 jnz 0x00602E4E
        if ((c.ecx & 0xFF) != 0) goto loc_00602E78;  // 00602E05 jnz 0x00602E78
        Push(c, 0x4u);  // 00602E07 push 0x04
        Push(c, 0x28u);  // 00602E09 push 0x28
        CallAt(c, 0x002FB3D0, 0x00602E10);  // 00602E0B call 0x002FB3D0
        c.esi = c.eax;  // 00602E10 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00602E12 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00602E15 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00602E1B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00602E23 jz 0x00602E41
            c.eax = c.esp + 0x14u;  // 00602E25 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00602E29 push eax
            c.ecx = c.esp + 0x18u;  // 00602E2A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00602E2E push ecx
            c.ecx = c.esi;  // 00602E2F mov ecx, esi
            CallAt(c, 0x00461FE0, 0x00602E36);  // 00602E31 call 0x00461FE0
            c.ecx = R32(0x921ECCu);  // 00602E36 mov ecx, [0x00921ECC]
            c.eax = c.esi;  // 00602E3C mov eax, esi
            c.ecx = c.ecx + 1u;  // 00602E3E inc ecx
            goto loc_00602E6D;  // 00602E3F jmp 0x00602E6D
        }
        c.ecx = R32(0x921ECCu);  // 00602E41 mov ecx, [0x00921ECC]
        c.esi = 0u;  // 00602E47 xor esi, esi
        c.eax = c.esi;  // 00602E49 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00602E4B inc ecx
        goto loc_00602E6D;  // 00602E4C jmp 0x00602E6D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00602E78;  // 00602E50 jz 0x00602E78
    c.ecx = c.eax;  // 00602E52 mov ecx, eax
    c.esi = c.eax;  // 00602E54 mov esi, eax
    CallAt(c, 0x00461DB0, 0x00602E5B);  // 00602E56 call 0x00461DB0
    Push(c, c.esi);  // 00602E5B push esi
    CallAt(c, 0x002F5E10, 0x00602E61);  // 00602E5C call 0x002F5E10
    c.ecx = R32(0x921ECCu);  // 00602E61 mov ecx, [0x00921ECC]
    c.esp = c.esp + 0x4u;  // 00602E67 add esp, 0x04
    c.eax = 0u;  // 00602E6A xor eax, eax
    c.ecx = c.ecx - 1u;  // 00602E6C dec ecx
loc_00602E6D:
    W32(0x921ED4u, c.eax);  // 00602E6D mov [0x00921ED4], eax
    W32(0x921ECCu, c.ecx);  // 00602E72 mov [0x00921ECC], ecx
loc_00602E78:
    c.ecx = R32(c.esp + 0x4u);  // 00602E78 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00602E7C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00602E83 pop esi
    c.esp = c.esp + 0xCu;  // 00602E84 add esp, 0x0C
    return Ret(c);  // 00602E87 ret
}

// StaticHashMap_921ED8_CreateOrDestroy_GELA (00602E90): (byte destroy) with destroy 0 and no map at [0x00921ED8] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921ECC] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00921ED8] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921ED8_CreateOrDestroy_GELA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00602E90 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00602E96 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00602E9A push 0xFFFFFFFF
    Push(c, 0x352F7Bu);  // 00602E9C push 0x352F7B
    Push(c, c.eax);  // 00602EA1 push eax
    c.eax = R32(0x921ED8u);  // 00602EA2 mov eax, [0x00921ED8]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00602EA9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00602EB0 push esi
    if (ua == 0) {  // 00602EB1 jnz 0x00602EFE
        if ((c.ecx & 0xFF) != 0) goto loc_00602F28;  // 00602EB5 jnz 0x00602F28
        Push(c, 0x4u);  // 00602EB7 push 0x04
        Push(c, 0x28u);  // 00602EB9 push 0x28
        CallAt(c, 0x002FB3D0, 0x00602EC0);  // 00602EBB call 0x002FB3D0
        c.esi = c.eax;  // 00602EC0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00602EC2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00602EC5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00602ECB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00602ED3 jz 0x00602EF1
            c.eax = c.esp + 0x14u;  // 00602ED5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00602ED9 push eax
            c.ecx = c.esp + 0x18u;  // 00602EDA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00602EDE push ecx
            c.ecx = c.esi;  // 00602EDF mov ecx, esi
            CallAt(c, 0x00462060, 0x00602EE6);  // 00602EE1 call 0x00462060
            c.ecx = R32(0x921ECCu);  // 00602EE6 mov ecx, [0x00921ECC]
            c.eax = c.esi;  // 00602EEC mov eax, esi
            c.ecx = c.ecx + 1u;  // 00602EEE inc ecx
            goto loc_00602F1D;  // 00602EEF jmp 0x00602F1D
        }
        c.ecx = R32(0x921ECCu);  // 00602EF1 mov ecx, [0x00921ECC]
        c.esi = 0u;  // 00602EF7 xor esi, esi
        c.eax = c.esi;  // 00602EF9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00602EFB inc ecx
        goto loc_00602F1D;  // 00602EFC jmp 0x00602F1D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00602F28;  // 00602F00 jz 0x00602F28
    c.ecx = c.eax;  // 00602F02 mov ecx, eax
    c.esi = c.eax;  // 00602F04 mov esi, eax
    CallAt(c, 0x00461E20, 0x00602F0B);  // 00602F06 call 0x00461E20
    Push(c, c.esi);  // 00602F0B push esi
    CallAt(c, 0x002F5E10, 0x00602F11);  // 00602F0C call 0x002F5E10
    c.ecx = R32(0x921ECCu);  // 00602F11 mov ecx, [0x00921ECC]
    c.esp = c.esp + 0x4u;  // 00602F17 add esp, 0x04
    c.eax = 0u;  // 00602F1A xor eax, eax
    c.ecx = c.ecx - 1u;  // 00602F1C dec ecx
loc_00602F1D:
    W32(0x921ED8u, c.eax);  // 00602F1D mov [0x00921ED8], eax
    W32(0x921ECCu, c.ecx);  // 00602F22 mov [0x00921ECC], ecx
loc_00602F28:
    c.ecx = R32(c.esp + 0x4u);  // 00602F28 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00602F2C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00602F33 pop esi
    c.esp = c.esp + 0xCu;  // 00602F34 add esp, 0x0C
    return Ret(c);  // 00602F37 ret
}

// StaticHashMap_921EDC_CreateOrDestroy_GELA (00602F40): (byte destroy) with destroy 0 and no map at [0x00921EDC] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921ECC] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00921EDC] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921EDC_CreateOrDestroy_GELA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00602F40 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00602F46 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00602F4A push 0xFFFFFFFF
    Push(c, 0x352F7Bu);  // 00602F4C push 0x352F7B
    Push(c, c.eax);  // 00602F51 push eax
    c.eax = R32(0x921EDCu);  // 00602F52 mov eax, [0x00921EDC]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00602F59 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00602F60 push esi
    if (ua == 0) {  // 00602F61 jnz 0x00602FAE
        if ((c.ecx & 0xFF) != 0) goto loc_00602FD8;  // 00602F65 jnz 0x00602FD8
        Push(c, 0x4u);  // 00602F67 push 0x04
        Push(c, 0x28u);  // 00602F69 push 0x28
        CallAt(c, 0x002FB3D0, 0x00602F70);  // 00602F6B call 0x002FB3D0
        c.esi = c.eax;  // 00602F70 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00602F72 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00602F75 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00602F7B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00602F83 jz 0x00602FA1
            c.eax = c.esp + 0x14u;  // 00602F85 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00602F89 push eax
            c.ecx = c.esp + 0x18u;  // 00602F8A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00602F8E push ecx
            c.ecx = c.esi;  // 00602F8F mov ecx, esi
            CallAt(c, 0x004620E0, 0x00602F96);  // 00602F91 call 0x004620E0
            c.ecx = R32(0x921ECCu);  // 00602F96 mov ecx, [0x00921ECC]
            c.eax = c.esi;  // 00602F9C mov eax, esi
            c.ecx = c.ecx + 1u;  // 00602F9E inc ecx
            goto loc_00602FCD;  // 00602F9F jmp 0x00602FCD
        }
        c.ecx = R32(0x921ECCu);  // 00602FA1 mov ecx, [0x00921ECC]
        c.esi = 0u;  // 00602FA7 xor esi, esi
        c.eax = c.esi;  // 00602FA9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00602FAB inc ecx
        goto loc_00602FCD;  // 00602FAC jmp 0x00602FCD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00602FD8;  // 00602FB0 jz 0x00602FD8
    c.ecx = c.eax;  // 00602FB2 mov ecx, eax
    c.esi = c.eax;  // 00602FB4 mov esi, eax
    CallAt(c, 0x00461E90, 0x00602FBB);  // 00602FB6 call 0x00461E90
    Push(c, c.esi);  // 00602FBB push esi
    CallAt(c, 0x002F5E10, 0x00602FC1);  // 00602FBC call 0x002F5E10
    c.ecx = R32(0x921ECCu);  // 00602FC1 mov ecx, [0x00921ECC]
    c.esp = c.esp + 0x4u;  // 00602FC7 add esp, 0x04
    c.eax = 0u;  // 00602FCA xor eax, eax
    c.ecx = c.ecx - 1u;  // 00602FCC dec ecx
loc_00602FCD:
    W32(0x921EDCu, c.eax);  // 00602FCD mov [0x00921EDC], eax
    W32(0x921ECCu, c.ecx);  // 00602FD2 mov [0x00921ECC], ecx
loc_00602FD8:
    c.ecx = R32(c.esp + 0x4u);  // 00602FD8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00602FDC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00602FE3 pop esi
    c.esp = c.esp + 0xCu;  // 00602FE4 add esp, 0x0C
    return Ret(c);  // 00602FE7 ret
}

// StaticHashMap_921EE0_CreateOrDestroy_GELA (00602FF0): (byte destroy) with destroy 0 and no map at [0x00921EE0] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462160) and stored there, the live count [0x921ECC] raised; with destroy set and a map there: it is destroyed (0x461F00), freed (0x2F5E10), [0x00921EE0] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921EE0_CreateOrDestroy_GELA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00602FF0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00602FF6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00602FFA push 0xFFFFFFFF
    Push(c, 0x352F7Bu);  // 00602FFC push 0x352F7B
    Push(c, c.eax);  // 00603001 push eax
    c.eax = R32(0x921EE0u);  // 00603002 mov eax, [0x00921EE0]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00603009 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00603010 push esi
    if (ua == 0) {  // 00603011 jnz 0x0060305E
        if ((c.ecx & 0xFF) != 0) goto loc_00603088;  // 00603015 jnz 0x00603088
        Push(c, 0x4u);  // 00603017 push 0x04
        Push(c, 0x28u);  // 00603019 push 0x28
        CallAt(c, 0x002FB3D0, 0x00603020);  // 0060301B call 0x002FB3D0
        c.esi = c.eax;  // 00603020 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00603022 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00603025 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0060302B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00603033 jz 0x00603051
            c.eax = c.esp + 0x14u;  // 00603035 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00603039 push eax
            c.ecx = c.esp + 0x18u;  // 0060303A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0060303E push ecx
            c.ecx = c.esi;  // 0060303F mov ecx, esi
            CallAt(c, 0x00462160, 0x00603046);  // 00603041 call 0x00462160
            c.ecx = R32(0x921ECCu);  // 00603046 mov ecx, [0x00921ECC]
            c.eax = c.esi;  // 0060304C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0060304E inc ecx
            goto loc_0060307D;  // 0060304F jmp 0x0060307D
        }
        c.ecx = R32(0x921ECCu);  // 00603051 mov ecx, [0x00921ECC]
        c.esi = 0u;  // 00603057 xor esi, esi
        c.eax = c.esi;  // 00603059 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0060305B inc ecx
        goto loc_0060307D;  // 0060305C jmp 0x0060307D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00603088;  // 00603060 jz 0x00603088
    c.ecx = c.eax;  // 00603062 mov ecx, eax
    c.esi = c.eax;  // 00603064 mov esi, eax
    CallAt(c, 0x00461F00, 0x0060306B);  // 00603066 call 0x00461F00
    Push(c, c.esi);  // 0060306B push esi
    CallAt(c, 0x002F5E10, 0x00603071);  // 0060306C call 0x002F5E10
    c.ecx = R32(0x921ECCu);  // 00603071 mov ecx, [0x00921ECC]
    c.esp = c.esp + 0x4u;  // 00603077 add esp, 0x04
    c.eax = 0u;  // 0060307A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0060307C dec ecx
loc_0060307D:
    W32(0x921EE0u, c.eax);  // 0060307D mov [0x00921EE0], eax
    W32(0x921ECCu, c.ecx);  // 00603082 mov [0x00921ECC], ecx
loc_00603088:
    c.ecx = R32(c.esp + 0x4u);  // 00603088 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0060308C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00603093 pop esi
    c.esp = c.esp + 0xCu;  // 00603094 add esp, 0x0C
    return Ret(c);  // 00603097 ret
}

// StaticHashMap_921EE4_CreateOrDestroy_GELA (006030A0): (byte destroy) with destroy 0 and no map at [0x00921EE4] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921ECC] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921EE4] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921EE4_CreateOrDestroy_GELA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006030A0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 006030A6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 006030AA push 0xFFFFFFFF
    Push(c, 0x352F7Bu);  // 006030AC push 0x352F7B
    Push(c, c.eax);  // 006030B1 push eax
    c.eax = R32(0x921EE4u);  // 006030B2 mov eax, [0x00921EE4]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006030B9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006030C0 push esi
    if (ua == 0) {  // 006030C1 jnz 0x0060310E
        if ((c.ecx & 0xFF) != 0) goto loc_00603138;  // 006030C5 jnz 0x00603138
        Push(c, 0x4u);  // 006030C7 push 0x04
        Push(c, 0x28u);  // 006030C9 push 0x28
        CallAt(c, 0x002FB3D0, 0x006030D0);  // 006030CB call 0x002FB3D0
        c.esi = c.eax;  // 006030D0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006030D2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006030D5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006030DB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006030E3 jz 0x00603101
            c.eax = c.esp + 0x14u;  // 006030E5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006030E9 push eax
            c.ecx = c.esp + 0x18u;  // 006030EA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006030EE push ecx
            c.ecx = c.esi;  // 006030EF mov ecx, esi
            CallAt(c, 0x00461FE0, 0x006030F6);  // 006030F1 call 0x00461FE0
            c.ecx = R32(0x921ECCu);  // 006030F6 mov ecx, [0x00921ECC]
            c.eax = c.esi;  // 006030FC mov eax, esi
            c.ecx = c.ecx + 1u;  // 006030FE inc ecx
            goto loc_0060312D;  // 006030FF jmp 0x0060312D
        }
        c.ecx = R32(0x921ECCu);  // 00603101 mov ecx, [0x00921ECC]
        c.esi = 0u;  // 00603107 xor esi, esi
        c.eax = c.esi;  // 00603109 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0060310B inc ecx
        goto loc_0060312D;  // 0060310C jmp 0x0060312D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00603138;  // 00603110 jz 0x00603138
    c.ecx = c.eax;  // 00603112 mov ecx, eax
    c.esi = c.eax;  // 00603114 mov esi, eax
    CallAt(c, 0x00461DB0, 0x0060311B);  // 00603116 call 0x00461DB0
    Push(c, c.esi);  // 0060311B push esi
    CallAt(c, 0x002F5E10, 0x00603121);  // 0060311C call 0x002F5E10
    c.ecx = R32(0x921ECCu);  // 00603121 mov ecx, [0x00921ECC]
    c.esp = c.esp + 0x4u;  // 00603127 add esp, 0x04
    c.eax = 0u;  // 0060312A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0060312C dec ecx
loc_0060312D:
    W32(0x921EE4u, c.eax);  // 0060312D mov [0x00921EE4], eax
    W32(0x921ECCu, c.ecx);  // 00603132 mov [0x00921ECC], ecx
loc_00603138:
    c.ecx = R32(c.esp + 0x4u);  // 00603138 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0060313C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00603143 pop esi
    c.esp = c.esp + 0xCu;  // 00603144 add esp, 0x0C
    return Ret(c);  // 00603147 ret
}

// StaticHashMap_921EE8_CreateOrDestroy_GELA (00603150): (byte destroy) with destroy 0 and no map at [0x00921EE8] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x921ECC] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x00921EE8] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921EE8_CreateOrDestroy_GELA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00603150 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00603156 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0060315A push 0xFFFFFFFF
    Push(c, 0x352F7Bu);  // 0060315C push 0x352F7B
    Push(c, c.eax);  // 00603161 push eax
    c.eax = R32(0x921EE8u);  // 00603162 mov eax, [0x00921EE8]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00603169 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00603170 push esi
    if (ua == 0) {  // 00603171 jnz 0x006031BE
        if ((c.ecx & 0xFF) != 0) goto loc_006031E8;  // 00603175 jnz 0x006031E8
        Push(c, 0x4u);  // 00603177 push 0x04
        Push(c, 0x28u);  // 00603179 push 0x28
        CallAt(c, 0x002FB3D0, 0x00603180);  // 0060317B call 0x002FB3D0
        c.esi = c.eax;  // 00603180 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00603182 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00603185 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0060318B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00603193 jz 0x006031B1
            c.eax = c.esp + 0x14u;  // 00603195 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00603199 push eax
            c.ecx = c.esp + 0x18u;  // 0060319A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0060319E push ecx
            c.ecx = c.esi;  // 0060319F mov ecx, esi
            CallAt(c, 0x00462060, 0x006031A6);  // 006031A1 call 0x00462060
            c.ecx = R32(0x921ECCu);  // 006031A6 mov ecx, [0x00921ECC]
            c.eax = c.esi;  // 006031AC mov eax, esi
            c.ecx = c.ecx + 1u;  // 006031AE inc ecx
            goto loc_006031DD;  // 006031AF jmp 0x006031DD
        }
        c.ecx = R32(0x921ECCu);  // 006031B1 mov ecx, [0x00921ECC]
        c.esi = 0u;  // 006031B7 xor esi, esi
        c.eax = c.esi;  // 006031B9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006031BB inc ecx
        goto loc_006031DD;  // 006031BC jmp 0x006031DD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_006031E8;  // 006031C0 jz 0x006031E8
    c.ecx = c.eax;  // 006031C2 mov ecx, eax
    c.esi = c.eax;  // 006031C4 mov esi, eax
    CallAt(c, 0x00461E20, 0x006031CB);  // 006031C6 call 0x00461E20
    Push(c, c.esi);  // 006031CB push esi
    CallAt(c, 0x002F5E10, 0x006031D1);  // 006031CC call 0x002F5E10
    c.ecx = R32(0x921ECCu);  // 006031D1 mov ecx, [0x00921ECC]
    c.esp = c.esp + 0x4u;  // 006031D7 add esp, 0x04
    c.eax = 0u;  // 006031DA xor eax, eax
    c.ecx = c.ecx - 1u;  // 006031DC dec ecx
loc_006031DD:
    W32(0x921EE8u, c.eax);  // 006031DD mov [0x00921EE8], eax
    W32(0x921ECCu, c.ecx);  // 006031E2 mov [0x00921ECC], ecx
loc_006031E8:
    c.ecx = R32(c.esp + 0x4u);  // 006031E8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006031EC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006031F3 pop esi
    c.esp = c.esp + 0xCu;  // 006031F4 add esp, 0x0C
    return Ret(c);  // 006031F7 ret
}

// StaticHashMap_921EEC_CreateOrDestroy_GELA (00603200): (byte destroy) with destroy 0 and no map at [0x00921EEC] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x921ECC] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00921EEC] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921EEC_CreateOrDestroy_GELA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00603200 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00603206 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0060320A push 0xFFFFFFFF
    Push(c, 0x352F7Bu);  // 0060320C push 0x352F7B
    Push(c, c.eax);  // 00603211 push eax
    c.eax = R32(0x921EECu);  // 00603212 mov eax, [0x00921EEC]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00603219 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00603220 push esi
    if (ua == 0) {  // 00603221 jnz 0x0060326E
        if ((c.ecx & 0xFF) != 0) goto loc_00603298;  // 00603225 jnz 0x00603298
        Push(c, 0x4u);  // 00603227 push 0x04
        Push(c, 0x28u);  // 00603229 push 0x28
        CallAt(c, 0x002FB3D0, 0x00603230);  // 0060322B call 0x002FB3D0
        c.esi = c.eax;  // 00603230 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00603232 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00603235 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0060323B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00603243 jz 0x00603261
            c.eax = c.esp + 0x14u;  // 00603245 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00603249 push eax
            c.ecx = c.esp + 0x18u;  // 0060324A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0060324E push ecx
            c.ecx = c.esi;  // 0060324F mov ecx, esi
            CallAt(c, 0x004620E0, 0x00603256);  // 00603251 call 0x004620E0
            c.ecx = R32(0x921ECCu);  // 00603256 mov ecx, [0x00921ECC]
            c.eax = c.esi;  // 0060325C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0060325E inc ecx
            goto loc_0060328D;  // 0060325F jmp 0x0060328D
        }
        c.ecx = R32(0x921ECCu);  // 00603261 mov ecx, [0x00921ECC]
        c.esi = 0u;  // 00603267 xor esi, esi
        c.eax = c.esi;  // 00603269 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0060326B inc ecx
        goto loc_0060328D;  // 0060326C jmp 0x0060328D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00603298;  // 00603270 jz 0x00603298
    c.ecx = c.eax;  // 00603272 mov ecx, eax
    c.esi = c.eax;  // 00603274 mov esi, eax
    CallAt(c, 0x00461E90, 0x0060327B);  // 00603276 call 0x00461E90
    Push(c, c.esi);  // 0060327B push esi
    CallAt(c, 0x002F5E10, 0x00603281);  // 0060327C call 0x002F5E10
    c.ecx = R32(0x921ECCu);  // 00603281 mov ecx, [0x00921ECC]
    c.esp = c.esp + 0x4u;  // 00603287 add esp, 0x04
    c.eax = 0u;  // 0060328A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0060328C dec ecx
loc_0060328D:
    W32(0x921EECu, c.eax);  // 0060328D mov [0x00921EEC], eax
    W32(0x921ECCu, c.ecx);  // 00603292 mov [0x00921ECC], ecx
loc_00603298:
    c.ecx = R32(c.esp + 0x4u);  // 00603298 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0060329C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006032A3 pop esi
    c.esp = c.esp + 0xCu;  // 006032A4 add esp, 0x0C
    return Ret(c);  // 006032A7 ret
}

// StaticHashMap_921EF0_CreateOrDestroy_GELA (006032B0): (byte destroy) with destroy 0 and no map at [0x00921EF0] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4621E0) and stored there, the live count [0x921ECC] raised; with destroy set and a map there: it is destroyed (0x461F70), freed (0x2F5E10), [0x00921EF0] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921EF0_CreateOrDestroy_GELA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006032B0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 006032B6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 006032BA push 0xFFFFFFFF
    Push(c, 0x352F7Bu);  // 006032BC push 0x352F7B
    Push(c, c.eax);  // 006032C1 push eax
    c.eax = R32(0x921EF0u);  // 006032C2 mov eax, [0x00921EF0]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006032C9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006032D0 push esi
    if (ua == 0) {  // 006032D1 jnz 0x0060331E
        if ((c.ecx & 0xFF) != 0) goto loc_00603348;  // 006032D5 jnz 0x00603348
        Push(c, 0x4u);  // 006032D7 push 0x04
        Push(c, 0x28u);  // 006032D9 push 0x28
        CallAt(c, 0x002FB3D0, 0x006032E0);  // 006032DB call 0x002FB3D0
        c.esi = c.eax;  // 006032E0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006032E2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006032E5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006032EB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006032F3 jz 0x00603311
            c.eax = c.esp + 0x14u;  // 006032F5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006032F9 push eax
            c.ecx = c.esp + 0x18u;  // 006032FA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006032FE push ecx
            c.ecx = c.esi;  // 006032FF mov ecx, esi
            CallAt(c, 0x004621E0, 0x00603306);  // 00603301 call 0x004621E0
            c.ecx = R32(0x921ECCu);  // 00603306 mov ecx, [0x00921ECC]
            c.eax = c.esi;  // 0060330C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0060330E inc ecx
            goto loc_0060333D;  // 0060330F jmp 0x0060333D
        }
        c.ecx = R32(0x921ECCu);  // 00603311 mov ecx, [0x00921ECC]
        c.esi = 0u;  // 00603317 xor esi, esi
        c.eax = c.esi;  // 00603319 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0060331B inc ecx
        goto loc_0060333D;  // 0060331C jmp 0x0060333D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00603348;  // 00603320 jz 0x00603348
    c.ecx = c.eax;  // 00603322 mov ecx, eax
    c.esi = c.eax;  // 00603324 mov esi, eax
    CallAt(c, 0x00461F70, 0x0060332B);  // 00603326 call 0x00461F70
    Push(c, c.esi);  // 0060332B push esi
    CallAt(c, 0x002F5E10, 0x00603331);  // 0060332C call 0x002F5E10
    c.ecx = R32(0x921ECCu);  // 00603331 mov ecx, [0x00921ECC]
    c.esp = c.esp + 0x4u;  // 00603337 add esp, 0x04
    c.eax = 0u;  // 0060333A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0060333C dec ecx
loc_0060333D:
    W32(0x921EF0u, c.eax);  // 0060333D mov [0x00921EF0], eax
    W32(0x921ECCu, c.ecx);  // 00603342 mov [0x00921ECC], ecx
loc_00603348:
    c.ecx = R32(c.esp + 0x4u);  // 00603348 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0060334C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00603353 pop esi
    c.esp = c.esp + 0xCu;  // 00603354 add esp, 0x0C
    return Ret(c);  // 00603357 ret
}

// StaticHashMap_00921ED4_SetString_GELA (00603360): (key0, key1, script string by value) the map at [0x921ED4] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921ECC] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00921ED4_SetString_GELA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00603360 push 0xFFFFFFFF
    Push(c, 0x352FC3u);  // 00603362 push 0x352FC3
    c.eax = R32(c.fs_base);  // 00603367 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060336D push eax
    W32(c.fs_base, c.esp);  // 0060336E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00603375 sub esp, 0x08
    Push(c, c.esi);  // 00603378 push esi
    c.eax = R32(0x921ED4u);  // 00603379 mov eax, [0x00921ED4]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 00603380 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_006033D3;  // 00603388 jnz 0x006033D3
    Push(c, 0x4u);  // 0060338A push 0x04
    Push(c, 0x28u);  // 0060338C push 0x28
    CallAt(c, 0x002FB3D0, 0x00603393);  // 0060338E call 0x002FB3D0
    c.esi = c.eax;  // 00603393 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00603395 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 00603398 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0060339E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 006033A3 jz 0x006033BA
        c.eax = c.esp + 0x7u;  // 006033A5 lea eax, [esp+0x07]
        Push(c, c.eax);  // 006033A9 push eax
        c.ecx = c.esp + 0xBu;  // 006033AA lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 006033AE push ecx
        c.ecx = c.esi;  // 006033AF mov ecx, esi
        CallAt(c, 0x00461FE0, 0x006033B6);  // 006033B1 call 0x00461FE0
        c.eax = c.esi;  // 006033B6 mov eax, esi
        goto loc_006033BC;  // 006033B8 jmp 0x006033BC
    }
    c.eax = 0u;  // 006033BA xor eax, eax
loc_006033BC:
    c.ecx = R32(0x921ECCu);  // 006033BC mov ecx, [0x00921ECC]
    c.ecx = c.ecx + 1u;  // 006033C2 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 006033C3 mov byte ptr [esp+0x14], 0x00
    W32(0x921ED4u, c.eax);  // 006033C8 mov [0x00921ED4], eax
    W32(0x921ECCu, c.ecx);  // 006033CD mov [0x00921ECC], ecx
loc_006033D3:
    Push(c, c.ecx);  // 006033D3 push ecx
    c.edx = c.esp + 0x28u;  // 006033D4 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 006033D8 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 006033DA mov [esp+0x0C], esp
    Push(c, c.edx);  // 006033DE push edx
    c.esi = c.eax;  // 006033DF mov esi, eax
    CallAt(c, 0x0011D5E0, 0x006033E6);  // 006033E1 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 006033E6 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 006033EA mov ecx, [esp+0x20]
    Push(c, c.eax);  // 006033EE push eax
    Push(c, c.ecx);  // 006033EF push ecx
    c.ecx = c.esi;  // 006033F0 mov ecx, esi
    CallAt(c, 0x00464A90, 0x006033F7);  // 006033F2 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 006033F7 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006033FB mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00603408);  // 00603403 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00603408 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0060340C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00603413 pop esi
    c.esp = c.esp + 0x14u;  // 00603414 add esp, 0x14
    return Ret(c);  // 00603417 ret
}

// StaticHashMap_00921ED4_Get_GELA (00603420): (out*, key0, key1) the map at [0x921ED4] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921ECC] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00921ED4_Get_GELA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00603420 push 0xFFFFFFFF
    Push(c, 0x352F9Bu);  // 00603422 push 0x352F9B
    c.eax = R32(c.fs_base);  // 00603427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060342D push eax
    W32(c.fs_base, c.esp);  // 0060342E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00603435 push ecx
    W32(c.esp, 0x0u);  // 00603436 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921ED4u);  // 0060343D mov ecx, [0x00921ED4]
    ua = c.ecx;
    Push(c, c.esi);  // 00603445 push esi
    if (ua != 0) goto loc_00603496;  // 00603446 jnz 0x00603496
    Push(c, 0x4u);  // 00603448 push 0x04
    Push(c, 0x28u);  // 0060344A push 0x28
    CallAt(c, 0x002FB3D0, 0x00603451);  // 0060344C call 0x002FB3D0
    c.esi = c.eax;  // 00603451 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00603453 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 00603456 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 0060345C mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 00603464 jz 0x0060347B
        c.eax = c.esp + 0x18u;  // 00603466 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0060346A push eax
        c.ecx = c.esp + 0x1Cu;  // 0060346B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0060346F push ecx
        c.ecx = c.esi;  // 00603470 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x00603477);  // 00603472 call 0x00461FE0
        c.ecx = c.esi;  // 00603477 mov ecx, esi
        goto loc_0060347D;  // 00603479 jmp 0x0060347D
    }
    c.ecx = 0u;  // 0060347B xor ecx, ecx
loc_0060347D:
    c.eax = R32(0x921ECCu);  // 0060347D mov eax, [0x00921ECC]
    c.eax = c.eax + 1u;  // 00603482 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00603483 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921ED4u, c.ecx);  // 0060348B mov [0x00921ED4], ecx
    W32(0x921ECCu, c.eax);  // 00603491 mov [0x00921ECC], eax
loc_00603496:
    c.edx = R32(c.esp + 0x20u);  // 00603496 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 0060349A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 0060349E mov esi, [esp+0x18]
    Push(c, c.edx);  // 006034A2 push edx
    Push(c, c.eax);  // 006034A3 push eax
    Push(c, c.esi);  // 006034A4 push esi
    CallAt(c, 0x0045E7B0, 0x006034AA);  // 006034A5 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 006034AA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 006034AE mov eax, esi
    c.esi = Pop(c);  // 006034B0 pop esi
    W32(c.fs_base, c.ecx);  // 006034B1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006034B8 add esp, 0x10
    return Ret(c);  // 006034BB ret
}

// BroLvl_gela_VarsA_Set (006034C0): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x602E90(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_gela_VarsA_Set(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 006034C0 push 0x00
    CallAt(c, 0x00602E90, 0x006034C7);  // 006034C2 call 0x00602E90
    c.ecx = R32(c.esp + 0xCu);  // 006034C7 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 006034CB mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 006034CF mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 006034D3 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 006034D9 mov [esp+0x04], ecx
    if (ua != ub) {  // 006034DD jz 0x006034FD
        c.edx = c.esp + 0x8u;  // 006034DF lea edx, [esp+0x08]
        Push(c, c.edx);  // 006034E3 push edx
        c.ecx = c.esp + 0x8u;  // 006034E4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 006034E8 push ecx
        c.ecx = c.eax;  // 006034E9 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x006034F0);  // 006034EB call 0x00463DD0
        c.ecx = c.eax;  // 006034F0 mov ecx, eax
        CallAt(c, 0x00460F80, 0x006034F7);  // 006034F2 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 006034F7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 006034FB mov [eax], edx
    }
    return Ret(c);  // 006034FD ret
}

// BroLvl_gela_VarsA_Get (00603500): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x602E90(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_gela_VarsA_Get(X86Context& c) {
    Push(c, c.ecx);  // 00603500 push ecx
    Push(c, 0x0u);  // 00603501 push 0x00
    CallAt(c, 0x00602E90, 0x00603508);  // 00603503 call 0x00602E90
    c.ecx = R32(c.esp + 0x10u);  // 00603508 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0060350C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00603510 add esp, 0x04
    Push(c, c.ecx);  // 00603513 push ecx
    Push(c, c.edx);  // 00603514 push edx
    c.ecx = c.esp + 0x8u;  // 00603515 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00603519 push ecx
    c.ecx = c.eax;  // 0060351A mov ecx, eax
    CallAt(c, 0x0045E840, 0x00603521);  // 0060351C call 0x0045E840
    c.eax = R32(c.eax);  // 00603521 mov eax, [eax]
    c.ecx = Pop(c);  // 00603523 pop ecx
    return Ret(c);  // 00603524 ret
}

// BroLvl_gela_VarsB_SetFloat (00603530): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x602F40(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_gela_VarsB_SetFloat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00603530 push ecx
    Push(c, 0x0u);  // 00603531 push 0x00
    CallAt(c, 0x00602F40, 0x00603538);  // 00603533 call 0x00602F40
    c.ecx = R32(c.esp + 0x10u);  // 00603538 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0060353C movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 00603542 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 00603546 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0060354A add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 00603550 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 00603555 mov [esp+0x0C], ecx
    if (ua != ub) {  // 00603559 jz 0x00603578
        c.edx = c.esp + 0x10u;  // 0060355B lea edx, [esp+0x10]
        Push(c, c.edx);  // 0060355F push edx
        c.ecx = c.esp + 0x10u;  // 00603560 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00603564 push ecx
        c.ecx = c.eax;  // 00603565 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x0060356C);  // 00603567 call 0x00463EA0
        c.ecx = c.eax;  // 0060356C mov ecx, eax
        CallAt(c, 0x00460FD0, 0x00603573);  // 0060356E call 0x00460FD0
        c.edx = R32(c.esp);  // 00603573 mov edx, [esp]
        W32(c.eax, c.edx);  // 00603576 mov [eax], edx
    }
    c.ecx = Pop(c);  // 00603578 pop ecx
    return Ret(c);  // 00603579 ret
}

// BroLvl_gela_VarsB_GetFloat (00603580): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x602F40(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_gela_VarsB_GetFloat(X86Context& c) {
    Push(c, c.ecx);  // 00603580 push ecx
    Push(c, 0x0u);  // 00603581 push 0x00
    CallAt(c, 0x00602F40, 0x00603588);  // 00603583 call 0x00602F40
    c.ecx = R32(c.esp + 0x10u);  // 00603588 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0060358C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00603590 add esp, 0x04
    Push(c, c.ecx);  // 00603593 push ecx
    Push(c, c.edx);  // 00603594 push edx
    c.ecx = c.esp + 0x8u;  // 00603595 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00603599 push ecx
    c.ecx = c.eax;  // 0060359A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x006035A1);  // 0060359C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 006035A1 fld [eax]
    c.ecx = Pop(c);  // 006035A3 pop ecx
    return Ret(c);  // 006035A4 ret
}

// BroLvl_gela_VarsA_Set_6035B0 (006035B0): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x602FF0(0) (HashMap_Index_PROLOGUE_3, then 0x461030) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_gela_VarsA_Set_6035B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 006035B0 push 0x00
    CallAt(c, 0x00602FF0, 0x006035B7);  // 006035B2 call 0x00602FF0
    c.ecx = R32(c.esp + 0xCu);  // 006035B7 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 006035BB mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 006035BF mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 006035C3 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 006035C9 mov [esp+0x04], ecx
    if (ua != ub) {  // 006035CD jz 0x006035ED
        c.edx = c.esp + 0x8u;  // 006035CF lea edx, [esp+0x08]
        Push(c, c.edx);  // 006035D3 push edx
        c.ecx = c.esp + 0x8u;  // 006035D4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 006035D8 push ecx
        c.ecx = c.eax;  // 006035D9 mov ecx, eax
        CallAt(c, 0x00463F70, 0x006035E0);  // 006035DB call 0x00463F70
        c.ecx = c.eax;  // 006035E0 mov ecx, eax
        CallAt(c, 0x00461030, 0x006035E7);  // 006035E2 call 0x00461030
        c.edx = R32(c.esp + 0xCu);  // 006035E7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 006035EB mov [eax], edx
    }
    return Ret(c);  // 006035ED ret
}

// BroLvl_gela_VarsC_Get (006035F0): level variable accessor +0x30: (result, key, default) 0x45E910 (result, key, default) on the map of 0x602FF0(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_gela_VarsC_Get(X86Context& c) {
    Push(c, c.esi);  // 006035F0 push esi
    Push(c, 0x0u);  // 006035F1 push 0x00
    CallAt(c, 0x00602FF0, 0x006035F8);  // 006035F3 call 0x00602FF0
    c.ecx = R32(c.esp + 0x14u);  // 006035F8 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 006035FC mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 00603600 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00603604 add esp, 0x04
    Push(c, c.ecx);  // 00603607 push ecx
    Push(c, c.edx);  // 00603608 push edx
    Push(c, c.esi);  // 00603609 push esi
    c.ecx = c.eax;  // 0060360A mov ecx, eax
    CallAt(c, 0x0045E910, 0x00603611);  // 0060360C call 0x0045E910
    c.eax = c.esi;  // 00603611 mov eax, esi
    c.esi = Pop(c);  // 00603613 pop esi
    return Ret(c);  // 00603614 ret
}

// StaticHashMap_00921EE4_SetString_GELA (00603620): (key0, key1, script string by value) the map at [0x921EE4] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921ECC] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00921EE4_SetString_GELA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00603620 push 0xFFFFFFFF
    Push(c, 0x352FC3u);  // 00603622 push 0x352FC3
    c.eax = R32(c.fs_base);  // 00603627 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060362D push eax
    W32(c.fs_base, c.esp);  // 0060362E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00603635 sub esp, 0x08
    Push(c, c.esi);  // 00603638 push esi
    c.eax = R32(0x921EE4u);  // 00603639 mov eax, [0x00921EE4]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 00603640 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_00603693;  // 00603648 jnz 0x00603693
    Push(c, 0x4u);  // 0060364A push 0x04
    Push(c, 0x28u);  // 0060364C push 0x28
    CallAt(c, 0x002FB3D0, 0x00603653);  // 0060364E call 0x002FB3D0
    c.esi = c.eax;  // 00603653 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00603655 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 00603658 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0060365E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 00603663 jz 0x0060367A
        c.eax = c.esp + 0x7u;  // 00603665 lea eax, [esp+0x07]
        Push(c, c.eax);  // 00603669 push eax
        c.ecx = c.esp + 0xBu;  // 0060366A lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 0060366E push ecx
        c.ecx = c.esi;  // 0060366F mov ecx, esi
        CallAt(c, 0x00461FE0, 0x00603676);  // 00603671 call 0x00461FE0
        c.eax = c.esi;  // 00603676 mov eax, esi
        goto loc_0060367C;  // 00603678 jmp 0x0060367C
    }
    c.eax = 0u;  // 0060367A xor eax, eax
loc_0060367C:
    c.ecx = R32(0x921ECCu);  // 0060367C mov ecx, [0x00921ECC]
    c.ecx = c.ecx + 1u;  // 00603682 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00603683 mov byte ptr [esp+0x14], 0x00
    W32(0x921EE4u, c.eax);  // 00603688 mov [0x00921EE4], eax
    W32(0x921ECCu, c.ecx);  // 0060368D mov [0x00921ECC], ecx
loc_00603693:
    Push(c, c.ecx);  // 00603693 push ecx
    c.edx = c.esp + 0x28u;  // 00603694 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 00603698 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0060369A mov [esp+0x0C], esp
    Push(c, c.edx);  // 0060369E push edx
    c.esi = c.eax;  // 0060369F mov esi, eax
    CallAt(c, 0x0011D5E0, 0x006036A6);  // 006036A1 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 006036A6 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 006036AA mov ecx, [esp+0x20]
    Push(c, c.eax);  // 006036AE push eax
    Push(c, c.ecx);  // 006036AF push ecx
    c.ecx = c.esi;  // 006036B0 mov ecx, esi
    CallAt(c, 0x00464A90, 0x006036B7);  // 006036B2 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 006036B7 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006036BB mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006036C8);  // 006036C3 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 006036C8 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006036CC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006036D3 pop esi
    c.esp = c.esp + 0x14u;  // 006036D4 add esp, 0x14
    return Ret(c);  // 006036D7 ret
}

// StaticHashMap_00921EE4_Get_GELA (006036E0): (out*, key0, key1) the map at [0x921EE4] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921ECC] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00921EE4_Get_GELA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006036E0 push 0xFFFFFFFF
    Push(c, 0x352F9Bu);  // 006036E2 push 0x352F9B
    c.eax = R32(c.fs_base);  // 006036E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006036ED push eax
    W32(c.fs_base, c.esp);  // 006036EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006036F5 push ecx
    W32(c.esp, 0x0u);  // 006036F6 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921EE4u);  // 006036FD mov ecx, [0x00921EE4]
    ua = c.ecx;
    Push(c, c.esi);  // 00603705 push esi
    if (ua != 0) goto loc_00603756;  // 00603706 jnz 0x00603756
    Push(c, 0x4u);  // 00603708 push 0x04
    Push(c, 0x28u);  // 0060370A push 0x28
    CallAt(c, 0x002FB3D0, 0x00603711);  // 0060370C call 0x002FB3D0
    c.esi = c.eax;  // 00603711 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00603713 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 00603716 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 0060371C mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 00603724 jz 0x0060373B
        c.eax = c.esp + 0x18u;  // 00603726 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0060372A push eax
        c.ecx = c.esp + 0x1Cu;  // 0060372B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0060372F push ecx
        c.ecx = c.esi;  // 00603730 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x00603737);  // 00603732 call 0x00461FE0
        c.ecx = c.esi;  // 00603737 mov ecx, esi
        goto loc_0060373D;  // 00603739 jmp 0x0060373D
    }
    c.ecx = 0u;  // 0060373B xor ecx, ecx
loc_0060373D:
    c.eax = R32(0x921ECCu);  // 0060373D mov eax, [0x00921ECC]
    c.eax = c.eax + 1u;  // 00603742 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00603743 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921EE4u, c.ecx);  // 0060374B mov [0x00921EE4], ecx
    W32(0x921ECCu, c.eax);  // 00603751 mov [0x00921ECC], eax
loc_00603756:
    c.edx = R32(c.esp + 0x20u);  // 00603756 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 0060375A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 0060375E mov esi, [esp+0x18]
    Push(c, c.edx);  // 00603762 push edx
    Push(c, c.eax);  // 00603763 push eax
    Push(c, c.esi);  // 00603764 push esi
    CallAt(c, 0x0045E7B0, 0x0060376A);  // 00603765 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 0060376A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0060376E mov eax, esi
    c.esi = Pop(c);  // 00603770 pop esi
    W32(c.fs_base, c.ecx);  // 00603771 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00603778 add esp, 0x10
    return Ret(c);  // 0060377B ret
}

// BroLvl_gela_VarsA_Set_603780 (00603780): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x603150(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_gela_VarsA_Set_603780(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00603780 push 0x00
    CallAt(c, 0x00603150, 0x00603787);  // 00603782 call 0x00603150
    c.ecx = R32(c.esp + 0xCu);  // 00603787 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0060378B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0060378F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00603793 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00603799 mov [esp+0x04], ecx
    if (ua != ub) {  // 0060379D jz 0x006037BD
        c.edx = c.esp + 0x8u;  // 0060379F lea edx, [esp+0x08]
        Push(c, c.edx);  // 006037A3 push edx
        c.ecx = c.esp + 0x8u;  // 006037A4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 006037A8 push ecx
        c.ecx = c.eax;  // 006037A9 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x006037B0);  // 006037AB call 0x00463DD0
        c.ecx = c.eax;  // 006037B0 mov ecx, eax
        CallAt(c, 0x00460F80, 0x006037B7);  // 006037B2 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 006037B7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 006037BB mov [eax], edx
    }
    return Ret(c);  // 006037BD ret
}

// BroLvl_gela_VarsA_Get_6037C0 (006037C0): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x603150(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_gela_VarsA_Get_6037C0(X86Context& c) {
    Push(c, c.ecx);  // 006037C0 push ecx
    Push(c, 0x0u);  // 006037C1 push 0x00
    CallAt(c, 0x00603150, 0x006037C8);  // 006037C3 call 0x00603150
    c.ecx = R32(c.esp + 0x10u);  // 006037C8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 006037CC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 006037D0 add esp, 0x04
    Push(c, c.ecx);  // 006037D3 push ecx
    Push(c, c.edx);  // 006037D4 push edx
    c.ecx = c.esp + 0x8u;  // 006037D5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006037D9 push ecx
    c.ecx = c.eax;  // 006037DA mov ecx, eax
    CallAt(c, 0x0045E840, 0x006037E1);  // 006037DC call 0x0045E840
    c.eax = R32(c.eax);  // 006037E1 mov eax, [eax]
    c.ecx = Pop(c);  // 006037E3 pop ecx
    return Ret(c);  // 006037E4 ret
}

// BroLvl_gela_VarsB_SetFloat_6037F0 (006037F0): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x603200(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_gela_VarsB_SetFloat_6037F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 006037F0 push ecx
    Push(c, 0x0u);  // 006037F1 push 0x00
    CallAt(c, 0x00603200, 0x006037F8);  // 006037F3 call 0x00603200
    c.ecx = R32(c.esp + 0x10u);  // 006037F8 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 006037FC movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 00603802 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 00603806 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0060380A add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 00603810 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 00603815 mov [esp+0x0C], ecx
    if (ua != ub) {  // 00603819 jz 0x00603838
        c.edx = c.esp + 0x10u;  // 0060381B lea edx, [esp+0x10]
        Push(c, c.edx);  // 0060381F push edx
        c.ecx = c.esp + 0x10u;  // 00603820 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00603824 push ecx
        c.ecx = c.eax;  // 00603825 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x0060382C);  // 00603827 call 0x00463EA0
        c.ecx = c.eax;  // 0060382C mov ecx, eax
        CallAt(c, 0x00460FD0, 0x00603833);  // 0060382E call 0x00460FD0
        c.edx = R32(c.esp);  // 00603833 mov edx, [esp]
        W32(c.eax, c.edx);  // 00603836 mov [eax], edx
    }
    c.ecx = Pop(c);  // 00603838 pop ecx
    return Ret(c);  // 00603839 ret
}

// BroLvl_gela_VarsB_GetFloat_603840 (00603840): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x603200(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_gela_VarsB_GetFloat_603840(X86Context& c) {
    Push(c, c.ecx);  // 00603840 push ecx
    Push(c, 0x0u);  // 00603841 push 0x00
    CallAt(c, 0x00603200, 0x00603848);  // 00603843 call 0x00603200
    c.ecx = R32(c.esp + 0x10u);  // 00603848 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0060384C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00603850 add esp, 0x04
    Push(c, c.ecx);  // 00603853 push ecx
    Push(c, c.edx);  // 00603854 push edx
    c.ecx = c.esp + 0x8u;  // 00603855 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00603859 push ecx
    c.ecx = c.eax;  // 0060385A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x00603861);  // 0060385C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 00603861 fld [eax]
    c.ecx = Pop(c);  // 00603863 pop ecx
    return Ret(c);  // 00603864 ret
}

// BroLvl_gela_VarsA_Set_603870 (00603870): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x6032B0(0) (HashMap_Index_PROLOGUE_3, then 0x461080) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_gela_VarsA_Set_603870(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00603870 push 0x00
    CallAt(c, 0x006032B0, 0x00603877);  // 00603872 call 0x006032B0
    c.ecx = R32(c.esp + 0xCu);  // 00603877 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0060387B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0060387F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00603883 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 00603889 mov [esp+0x04], ecx
    if (ua != ub) {  // 0060388D jz 0x006038AD
        c.edx = c.esp + 0x8u;  // 0060388F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00603893 push edx
        c.ecx = c.esp + 0x8u;  // 00603894 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00603898 push ecx
        c.ecx = c.eax;  // 00603899 mov ecx, eax
        CallAt(c, 0x00464040, 0x006038A0);  // 0060389B call 0x00464040
        c.ecx = c.eax;  // 006038A0 mov ecx, eax
        CallAt(c, 0x00461080, 0x006038A7);  // 006038A2 call 0x00461080
        c.edx = R32(c.esp + 0xCu);  // 006038A7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 006038AB mov [eax], edx
    }
    return Ret(c);  // 006038AD ret
}

// BroLvl_gela_VarsC_Get_6038B0 (006038B0): level variable accessor +0x30: (result, key, default) 0x45E970 (result, key, default) on the map of 0x6032B0(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_gela_VarsC_Get_6038B0(X86Context& c) {
    Push(c, c.esi);  // 006038B0 push esi
    Push(c, 0x0u);  // 006038B1 push 0x00
    CallAt(c, 0x006032B0, 0x006038B8);  // 006038B3 call 0x006032B0
    c.ecx = R32(c.esp + 0x14u);  // 006038B8 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 006038BC mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 006038C0 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 006038C4 add esp, 0x04
    Push(c, c.ecx);  // 006038C7 push ecx
    Push(c, c.edx);  // 006038C8 push edx
    Push(c, c.esi);  // 006038C9 push esi
    c.ecx = c.eax;  // 006038CA mov ecx, eax
    CallAt(c, 0x0045E970, 0x006038D1);  // 006038CC call 0x0045E970
    c.eax = c.esi;  // 006038D1 mov eax, esi
    c.esi = Pop(c);  // 006038D3 pop esi
    return Ret(c);  // 006038D4 ret
}

// StaticHashMap_921EF4_CreateOrDestroy_GELA (006038E0): (byte destroy) with destroy 0 and no map at [0x00921EF4] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921ECC] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00921EF4] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921EF4_CreateOrDestroy_GELA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006038E0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 006038E6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 006038EA push 0xFFFFFFFF
    Push(c, 0x352F7Bu);  // 006038EC push 0x352F7B
    Push(c, c.eax);  // 006038F1 push eax
    c.eax = R32(0x921EF4u);  // 006038F2 mov eax, [0x00921EF4]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006038F9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00603900 push esi
    if (ua == 0) {  // 00603901 jnz 0x0060394E
        if ((c.ecx & 0xFF) != 0) goto loc_00603978;  // 00603905 jnz 0x00603978
        Push(c, 0x4u);  // 00603907 push 0x04
        Push(c, 0x28u);  // 00603909 push 0x28
        CallAt(c, 0x002FB3D0, 0x00603910);  // 0060390B call 0x002FB3D0
        c.esi = c.eax;  // 00603910 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00603912 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00603915 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0060391B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00603923 jz 0x00603941
            c.eax = c.esp + 0x14u;  // 00603925 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00603929 push eax
            c.ecx = c.esp + 0x18u;  // 0060392A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0060392E push ecx
            c.ecx = c.esi;  // 0060392F mov ecx, esi
            CallAt(c, 0x00463100, 0x00603936);  // 00603931 call 0x00463100
            c.ecx = R32(0x921ECCu);  // 00603936 mov ecx, [0x00921ECC]
            c.eax = c.esi;  // 0060393C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0060393E inc ecx
            goto loc_0060396D;  // 0060393F jmp 0x0060396D
        }
        c.ecx = R32(0x921ECCu);  // 00603941 mov ecx, [0x00921ECC]
        c.esi = 0u;  // 00603947 xor esi, esi
        c.eax = c.esi;  // 00603949 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0060394B inc ecx
        goto loc_0060396D;  // 0060394C jmp 0x0060396D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00603978;  // 00603950 jz 0x00603978
    c.ecx = c.eax;  // 00603952 mov ecx, eax
    c.esi = c.eax;  // 00603954 mov esi, eax
    CallAt(c, 0x00462490, 0x0060395B);  // 00603956 call 0x00462490
    Push(c, c.esi);  // 0060395B push esi
    CallAt(c, 0x002F5E10, 0x00603961);  // 0060395C call 0x002F5E10
    c.ecx = R32(0x921ECCu);  // 00603961 mov ecx, [0x00921ECC]
    c.esp = c.esp + 0x4u;  // 00603967 add esp, 0x04
    c.eax = 0u;  // 0060396A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0060396C dec ecx
loc_0060396D:
    W32(0x921EF4u, c.eax);  // 0060396D mov [0x00921EF4], eax
    W32(0x921ECCu, c.ecx);  // 00603972 mov [0x00921ECC], ecx
loc_00603978:
    c.ecx = R32(c.esp + 0x4u);  // 00603978 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0060397C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00603983 pop esi
    c.esp = c.esp + 0xCu;  // 00603984 add esp, 0x0C
    return Ret(c);  // 00603987 ret
}

// StaticHashMap_921EF8_CreateOrDestroy_GELA (00603990): (byte destroy) with destroy 0 and no map at [0x00921EF8] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921ECC] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00921EF8] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921EF8_CreateOrDestroy_GELA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00603990 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00603996 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0060399A push 0xFFFFFFFF
    Push(c, 0x352F7Bu);  // 0060399C push 0x352F7B
    Push(c, c.eax);  // 006039A1 push eax
    c.eax = R32(0x921EF8u);  // 006039A2 mov eax, [0x00921EF8]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 006039A9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006039B0 push esi
    if (ua == 0) {  // 006039B1 jnz 0x006039FE
        if ((c.ecx & 0xFF) != 0) goto loc_00603A28;  // 006039B5 jnz 0x00603A28
        Push(c, 0x4u);  // 006039B7 push 0x04
        Push(c, 0x28u);  // 006039B9 push 0x28
        CallAt(c, 0x002FB3D0, 0x006039C0);  // 006039BB call 0x002FB3D0
        c.esi = c.eax;  // 006039C0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 006039C2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 006039C5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 006039CB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 006039D3 jz 0x006039F1
            c.eax = c.esp + 0x14u;  // 006039D5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 006039D9 push eax
            c.ecx = c.esp + 0x18u;  // 006039DA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 006039DE push ecx
            c.ecx = c.esi;  // 006039DF mov ecx, esi
            CallAt(c, 0x00463180, 0x006039E6);  // 006039E1 call 0x00463180
            c.ecx = R32(0x921ECCu);  // 006039E6 mov ecx, [0x00921ECC]
            c.eax = c.esi;  // 006039EC mov eax, esi
            c.ecx = c.ecx + 1u;  // 006039EE inc ecx
            goto loc_00603A1D;  // 006039EF jmp 0x00603A1D
        }
        c.ecx = R32(0x921ECCu);  // 006039F1 mov ecx, [0x00921ECC]
        c.esi = 0u;  // 006039F7 xor esi, esi
        c.eax = c.esi;  // 006039F9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 006039FB inc ecx
        goto loc_00603A1D;  // 006039FC jmp 0x00603A1D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00603A28;  // 00603A00 jz 0x00603A28
    c.ecx = c.eax;  // 00603A02 mov ecx, eax
    c.esi = c.eax;  // 00603A04 mov esi, eax
    CallAt(c, 0x00462500, 0x00603A0B);  // 00603A06 call 0x00462500
    Push(c, c.esi);  // 00603A0B push esi
    CallAt(c, 0x002F5E10, 0x00603A11);  // 00603A0C call 0x002F5E10
    c.ecx = R32(0x921ECCu);  // 00603A11 mov ecx, [0x00921ECC]
    c.esp = c.esp + 0x4u;  // 00603A17 add esp, 0x04
    c.eax = 0u;  // 00603A1A xor eax, eax
    c.ecx = c.ecx - 1u;  // 00603A1C dec ecx
loc_00603A1D:
    W32(0x921EF8u, c.eax);  // 00603A1D mov [0x00921EF8], eax
    W32(0x921ECCu, c.ecx);  // 00603A22 mov [0x00921ECC], ecx
loc_00603A28:
    c.ecx = R32(c.esp + 0x4u);  // 00603A28 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00603A2C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00603A33 pop esi
    c.esp = c.esp + 0xCu;  // 00603A34 add esp, 0x0C
    return Ret(c);  // 00603A37 ret
}

// StaticHashMap_921EFC_CreateOrDestroy_GELA (00603A40): (byte destroy) with destroy 0 and no map at [0x00921EFC] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x921ECC] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00921EFC] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921EFC_CreateOrDestroy_GELA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00603A40 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00603A46 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00603A4A push 0xFFFFFFFF
    Push(c, 0x352F7Bu);  // 00603A4C push 0x352F7B
    Push(c, c.eax);  // 00603A51 push eax
    c.eax = R32(0x921EFCu);  // 00603A52 mov eax, [0x00921EFC]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00603A59 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00603A60 push esi
    if (ua == 0) {  // 00603A61 jnz 0x00603AAE
        if ((c.ecx & 0xFF) != 0) goto loc_00603AD8;  // 00603A65 jnz 0x00603AD8
        Push(c, 0x4u);  // 00603A67 push 0x04
        Push(c, 0x28u);  // 00603A69 push 0x28
        CallAt(c, 0x002FB3D0, 0x00603A70);  // 00603A6B call 0x002FB3D0
        c.esi = c.eax;  // 00603A70 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00603A72 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00603A75 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00603A7B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00603A83 jz 0x00603AA1
            c.eax = c.esp + 0x14u;  // 00603A85 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00603A89 push eax
            c.ecx = c.esp + 0x18u;  // 00603A8A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00603A8E push ecx
            c.ecx = c.esi;  // 00603A8F mov ecx, esi
            CallAt(c, 0x00463100, 0x00603A96);  // 00603A91 call 0x00463100
            c.ecx = R32(0x921ECCu);  // 00603A96 mov ecx, [0x00921ECC]
            c.eax = c.esi;  // 00603A9C mov eax, esi
            c.ecx = c.ecx + 1u;  // 00603A9E inc ecx
            goto loc_00603ACD;  // 00603A9F jmp 0x00603ACD
        }
        c.ecx = R32(0x921ECCu);  // 00603AA1 mov ecx, [0x00921ECC]
        c.esi = 0u;  // 00603AA7 xor esi, esi
        c.eax = c.esi;  // 00603AA9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00603AAB inc ecx
        goto loc_00603ACD;  // 00603AAC jmp 0x00603ACD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00603AD8;  // 00603AB0 jz 0x00603AD8
    c.ecx = c.eax;  // 00603AB2 mov ecx, eax
    c.esi = c.eax;  // 00603AB4 mov esi, eax
    CallAt(c, 0x00462490, 0x00603ABB);  // 00603AB6 call 0x00462490
    Push(c, c.esi);  // 00603ABB push esi
    CallAt(c, 0x002F5E10, 0x00603AC1);  // 00603ABC call 0x002F5E10
    c.ecx = R32(0x921ECCu);  // 00603AC1 mov ecx, [0x00921ECC]
    c.esp = c.esp + 0x4u;  // 00603AC7 add esp, 0x04
    c.eax = 0u;  // 00603ACA xor eax, eax
    c.ecx = c.ecx - 1u;  // 00603ACC dec ecx
loc_00603ACD:
    W32(0x921EFCu, c.eax);  // 00603ACD mov [0x00921EFC], eax
    W32(0x921ECCu, c.ecx);  // 00603AD2 mov [0x00921ECC], ecx
loc_00603AD8:
    c.ecx = R32(c.esp + 0x4u);  // 00603AD8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00603ADC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00603AE3 pop esi
    c.esp = c.esp + 0xCu;  // 00603AE4 add esp, 0x0C
    return Ret(c);  // 00603AE7 ret
}

// StaticHashMap_921F00_CreateOrDestroy_GELA (00603AF0): (byte destroy) with destroy 0 and no map at [0x00921F00] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x921ECC] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00921F00] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_921F00_CreateOrDestroy_GELA(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00603AF0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00603AF6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 00603AFA push 0xFFFFFFFF
    Push(c, 0x352F7Bu);  // 00603AFC push 0x352F7B
    Push(c, c.eax);  // 00603B01 push eax
    c.eax = R32(0x921F00u);  // 00603B02 mov eax, [0x00921F00]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00603B09 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00603B10 push esi
    if (ua == 0) {  // 00603B11 jnz 0x00603B5E
        if ((c.ecx & 0xFF) != 0) goto loc_00603B88;  // 00603B15 jnz 0x00603B88
        Push(c, 0x4u);  // 00603B17 push 0x04
        Push(c, 0x28u);  // 00603B19 push 0x28
        CallAt(c, 0x002FB3D0, 0x00603B20);  // 00603B1B call 0x002FB3D0
        c.esi = c.eax;  // 00603B20 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00603B22 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00603B25 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 00603B2B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00603B33 jz 0x00603B51
            c.eax = c.esp + 0x14u;  // 00603B35 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00603B39 push eax
            c.ecx = c.esp + 0x18u;  // 00603B3A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00603B3E push ecx
            c.ecx = c.esi;  // 00603B3F mov ecx, esi
            CallAt(c, 0x00463180, 0x00603B46);  // 00603B41 call 0x00463180
            c.ecx = R32(0x921ECCu);  // 00603B46 mov ecx, [0x00921ECC]
            c.eax = c.esi;  // 00603B4C mov eax, esi
            c.ecx = c.ecx + 1u;  // 00603B4E inc ecx
            goto loc_00603B7D;  // 00603B4F jmp 0x00603B7D
        }
        c.ecx = R32(0x921ECCu);  // 00603B51 mov ecx, [0x00921ECC]
        c.esi = 0u;  // 00603B57 xor esi, esi
        c.eax = c.esi;  // 00603B59 mov eax, esi
        c.ecx = c.ecx + 1u;  // 00603B5B inc ecx
        goto loc_00603B7D;  // 00603B5C jmp 0x00603B7D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00603B88;  // 00603B60 jz 0x00603B88
    c.ecx = c.eax;  // 00603B62 mov ecx, eax
    c.esi = c.eax;  // 00603B64 mov esi, eax
    CallAt(c, 0x00462500, 0x00603B6B);  // 00603B66 call 0x00462500
    Push(c, c.esi);  // 00603B6B push esi
    CallAt(c, 0x002F5E10, 0x00603B71);  // 00603B6C call 0x002F5E10
    c.ecx = R32(0x921ECCu);  // 00603B71 mov ecx, [0x00921ECC]
    c.esp = c.esp + 0x4u;  // 00603B77 add esp, 0x04
    c.eax = 0u;  // 00603B7A xor eax, eax
    c.ecx = c.ecx - 1u;  // 00603B7C dec ecx
loc_00603B7D:
    W32(0x921F00u, c.eax);  // 00603B7D mov [0x00921F00], eax
    W32(0x921ECCu, c.ecx);  // 00603B82 mov [0x00921ECC], ecx
loc_00603B88:
    c.ecx = R32(c.esp + 0x4u);  // 00603B88 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00603B8C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00603B93 pop esi
    c.esp = c.esp + 0xCu;  // 00603B94 add esp, 0x0C
    return Ret(c);  // 00603B97 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005B7DA0) { decomp::BroLvl_gela_Nop_5B7DA0(ctx); }
DECOMP_FUNC(005B7DB0) { decomp::BroLvl_gela_Nop_5B7DB0(ctx); }
DECOMP_FUNC(005B8710) { decomp::BroLvl_gela_Nop_5B8710(ctx); }
DECOMP_FUNC(005B8EB0) { decomp::BroLvl_gela_Nop_5B8EB0(ctx); }
DECOMP_FUNC(005BAF10) { decomp::BroLvl_gela_Nop_5BAF10(ctx); }
DECOMP_FUNC(005BC6B0) { decomp::BroLvl_gela_LevelApi_Empty74(ctx); }
DECOMP_FUNC(005BC790) { decomp::BroLvl_gela_LevelApi_Empty74_5BC790(ctx); }
DECOMP_FUNC(005BC7A0) { decomp::BroLvl_gela_LevelApi_BothTrue(ctx); }
DECOMP_FUNC(005BC920) { decomp::BroLvl_gela_LevelApi_AnimHandle(ctx); }
DECOMP_FUNC(005BC950) { decomp::BroLvl_gela_Nop_5BC950(ctx); }
DECOMP_FUNC(005BC960) { decomp::BroLvl_gela_Nop_5BC960(ctx); }
DECOMP_FUNC(005BC9C0) { decomp::BroLvl_gela_Nop_5BC9C0(ctx); }
DECOMP_FUNC(005C2760) { decomp::ScrField_C8CE86D6_GELA(ctx); }
DECOMP_FUNC(005C27B0) { decomp::ScrField_408E5187_GELA(ctx); }
DECOMP_FUNC(005C27F0) { decomp::ScrField_33227998_GELA(ctx); }
DECOMP_FUNC(005C28C0) { decomp::ScrField_0B74E4E8_GELA(ctx); }
DECOMP_FUNC(005C2900) { decomp::ScrField_tank_firing_IsDefined_GELA(ctx); }
DECOMP_FUNC(005D5490) { decomp::BroLvl_gela_GetEntKeyFE9BB316(ctx); }
DECOMP_FUNC(005D54C0) { decomp::ScrField_tank_targets_IsDefined_GELA(ctx); }
DECOMP_FUNC(005DD310) { decomp::BroLvl_gela_PushEntArrayFE9BB316(ctx); }
DECOMP_FUNC(005DD340) { decomp::BroLvl_gela_RemoveEntArrayFE9BB316(ctx); }
DECOMP_FUNC(005DD670) { decomp::BroLvl_gela_GetEntKey0001CD93(ctx); }
DECOMP_FUNC(005FA8A0) { decomp::BroLvl_gela_SetVarAccessors(ctx); }
DECOMP_FUNC(005FBFD0) { decomp::BroLvl_gela_Shutdown(ctx); }
DECOMP_FUNC(00602260) { decomp::AeThreadFunctor4_ent_ent_hash_ent_Invoke_GELA(ctx); }
DECOMP_FUNC(00602310) { decomp::AeThreadFunctor3_ent_ent_hash_Invoke_GELA(ctx); }
DECOMP_FUNC(00602330) { decomp::AeThreadFunctor2_ent_i_Invoke_GELA(ctx); }
DECOMP_FUNC(00602430) { decomp::Scr_StartThread_ent_i_f_i_i_GELA(ctx); }
DECOMP_FUNC(006024A0) { decomp::Scr_StartThread_ent_ent_f_f_GELA(ctx); }
DECOMP_FUNC(00602510) { decomp::Scr_StartThread_ent_ent_hash_str_ent_ent_b_GELA(ctx); }
DECOMP_FUNC(00602620) { decomp::AeThreadFunctor_GELA_DeletingDtor(ctx); }
DECOMP_FUNC(00602640) { decomp::BroLvl_gela_SetVtable7F48D4(ctx); }
DECOMP_FUNC(00602650) { decomp::AeThreadFunctor_GELA_DeletingDtor_602650(ctx); }
DECOMP_FUNC(00602670) { decomp::BroLvl_gela_Dtor_String10(ctx); }
DECOMP_FUNC(006029C0) { decomp::BroLvl_gela_KeyTable_SetArrayCopy(ctx); }
DECOMP_FUNC(00602A40) { decomp::BroLvl_gela_KeyTable_GetArrayOrAdd(ctx); }
DECOMP_FUNC(00602B40) { decomp::Scr_StartThread_ent_vec_f_str_GELA(ctx); }
DECOMP_FUNC(00602C70) { decomp::AeThreadFunctor_GELA_DeletingDtor_602C70(ctx); }
DECOMP_FUNC(00602CF0) { decomp::AeThreadFunctor_GELA_DeletingDtor_602CF0(ctx); }
DECOMP_FUNC(00602D10) { decomp::AeThreadFunctor7_ent_arrent_str_i_f_f_b_GELA_Dtor(ctx); }
DECOMP_FUNC(00602D70) { decomp::AeThreadFunctor_GELA_DeletingDtor_602D70(ctx); }
DECOMP_FUNC(00602D90) { decomp::AeThreadFunctor_GELA_Dtor_6(ctx); }
DECOMP_FUNC(00602DE0) { decomp::StaticHashMap_921ED4_CreateOrDestroy_GELA(ctx); }
DECOMP_FUNC(00602E90) { decomp::StaticHashMap_921ED8_CreateOrDestroy_GELA(ctx); }
DECOMP_FUNC(00602F40) { decomp::StaticHashMap_921EDC_CreateOrDestroy_GELA(ctx); }
DECOMP_FUNC(00602FF0) { decomp::StaticHashMap_921EE0_CreateOrDestroy_GELA(ctx); }
DECOMP_FUNC(006030A0) { decomp::StaticHashMap_921EE4_CreateOrDestroy_GELA(ctx); }
DECOMP_FUNC(00603150) { decomp::StaticHashMap_921EE8_CreateOrDestroy_GELA(ctx); }
DECOMP_FUNC(00603200) { decomp::StaticHashMap_921EEC_CreateOrDestroy_GELA(ctx); }
DECOMP_FUNC(006032B0) { decomp::StaticHashMap_921EF0_CreateOrDestroy_GELA(ctx); }
DECOMP_FUNC(00603360) { decomp::StaticHashMap_00921ED4_SetString_GELA(ctx); }
DECOMP_FUNC(00603420) { decomp::StaticHashMap_00921ED4_Get_GELA(ctx); }
DECOMP_FUNC(006034C0) { decomp::BroLvl_gela_VarsA_Set(ctx); }
DECOMP_FUNC(00603500) { decomp::BroLvl_gela_VarsA_Get(ctx); }
DECOMP_FUNC(00603530) { decomp::BroLvl_gela_VarsB_SetFloat(ctx); }
DECOMP_FUNC(00603580) { decomp::BroLvl_gela_VarsB_GetFloat(ctx); }
DECOMP_FUNC(006035B0) { decomp::BroLvl_gela_VarsA_Set_6035B0(ctx); }
DECOMP_FUNC(006035F0) { decomp::BroLvl_gela_VarsC_Get(ctx); }
DECOMP_FUNC(00603620) { decomp::StaticHashMap_00921EE4_SetString_GELA(ctx); }
DECOMP_FUNC(006036E0) { decomp::StaticHashMap_00921EE4_Get_GELA(ctx); }
DECOMP_FUNC(00603780) { decomp::BroLvl_gela_VarsA_Set_603780(ctx); }
DECOMP_FUNC(006037C0) { decomp::BroLvl_gela_VarsA_Get_6037C0(ctx); }
DECOMP_FUNC(006037F0) { decomp::BroLvl_gela_VarsB_SetFloat_6037F0(ctx); }
DECOMP_FUNC(00603840) { decomp::BroLvl_gela_VarsB_GetFloat_603840(ctx); }
DECOMP_FUNC(00603870) { decomp::BroLvl_gela_VarsA_Set_603870(ctx); }
DECOMP_FUNC(006038B0) { decomp::BroLvl_gela_VarsC_Get_6038B0(ctx); }
DECOMP_FUNC(006038E0) { decomp::StaticHashMap_921EF4_CreateOrDestroy_GELA(ctx); }
DECOMP_FUNC(00603990) { decomp::StaticHashMap_921EF8_CreateOrDestroy_GELA(ctx); }
DECOMP_FUNC(00603A40) { decomp::StaticHashMap_921EFC_CreateOrDestroy_GELA(ctx); }
DECOMP_FUNC(00603AF0) { decomp::StaticHashMap_921F00_CreateOrDestroy_GELA(ctx); }
