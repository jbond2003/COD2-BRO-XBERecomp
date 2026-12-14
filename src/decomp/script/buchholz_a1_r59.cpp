// script / BUCHHOLZ mission section, agent 1 round 59: the buchholz level script's functions whose code is the same, instruction
// for instruction, as a PROLOGUE or ORAN function decompiled in rounds 38-48 (only the addresses differ: the section's own
// callees, globals, keys and vtables), drafted by tools/decomp/draft.py and reviewed against the game's listing (each
// line keeps the instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_buchholz_Nop_75FF80 (0075FF80): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_buchholz_Nop_75FF80(X86Context& c) {
    return Ret(c);  // 0075FF80 ret
}

// BroLvl_buchholz_Nop_75FF90 (0075FF90): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_buchholz_Nop_75FF90(X86Context& c) {
    return Ret(c);  // 0075FF90 ret
}

// BroLvl_buchholz_Nop_75FFF0 (0075FFF0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_buchholz_Nop_75FFF0(X86Context& c) {
    return Ret(c);  // 0075FFF0 ret
}

// BroLvl_buchholz_Nop_760000 (00760000): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_buchholz_Nop_760000(X86Context& c) {
    return Ret(c);  // 00760000 ret
}

// BroLvl_buchholz_Unwind_ReleaseString8_760010 (00760010): an unwind piece: the script string at [esp+0x8] released (tail jump to ScriptString_Release) (the same code as BroLvl_prologue_Unwind_ReleaseString8_41A4A0, 0x0041A4A0, of PROLOGUE)
void BroLvl_buchholz_Unwind_ReleaseString8_760010(X86Context& c) {
    c.ecx = c.esp + 0x8u;  // 00760010 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 00760014 jmp 0x0011D640
}

// BroLvl_buchholz_LevelApi_Empty74 (00760020): the level callback at +0x74: a tail jump to BroScr_EmptyFunc_77 (0x124AA0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_buchholz_LevelApi_Empty74(X86Context& c) {
    return Jump(c, 0x00124AA0);  // 00760020 jmp 0x00124AA0
}

// BroLvl_buchholz_LevelApi_Empty74_760030 (00760030): the level callback at +0x74: a tail jump to 0x124BC0 (0x124BC0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_buchholz_LevelApi_Empty74_760030(X86Context& c) {
    return Jump(c, 0x00124BC0);  // 00760030 jmp 0x00124BC0
}

// BroLvl_buchholz_LevelApi_BothTrue (00760040): the level callback at +0x5C: BroScr_ReturnTrue_2 (0x124BD0) called twice, al 1 when the second answers true (its low byte not 0), else 0 (the same code as BroLvl_prologue_LevelApi_BothTrue, 0x0041B890, of PROLOGUE)
void BroLvl_buchholz_LevelApi_BothTrue(X86Context& c) {
    CallAt(c, 0x00124BD0, 0x00760045);  // 00760040 call 0x00124BD0
    CallAt(c, 0x00124BD0, 0x0076004A);  // 00760045 call 0x00124BD0
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 0076004C setnz al
    return Ret(c);  // 0076004F ret
}

// BroLvl_buchholz_LevelApi_IsAnimType (00760050): the level callback at +0x60: (i, a, b) when i is below 12, the script interface's 0x922160 (a, the i-th of "flak88", "flakvierling", ..., "generic_human", ..., b) != 0; else 0 (al) (the same code as BroLvl_prologue_LevelApi_IsAnimType, 0x0041B910, of PROLOGUE)
void BroLvl_buchholz_LevelApi_IsAnimType(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x30u;  // 00760050 sub esp, 0x30
    c.eax = R32(c.esp + 0x34u);  // 00760053 mov eax, [esp+0x34]
    ua = c.eax; ub = 0xCu;
    W32(c.esp, 0x82053Cu);  // 0076005A mov dword ptr [esp], 0x82053C
    W32(c.esp + 0x4u, 0x7F49D4u);  // 00760061 mov dword ptr [esp+0x04], 0x7F49D4
    W32(c.esp + 0x8u, 0x7F49C4u);  // 00760069 mov dword ptr [esp+0x08], 0x7F49C4
    W32(c.esp + 0xCu, 0x7F49B0u);  // 00760071 mov dword ptr [esp+0x0C], 0x7F49B0
    W32(c.esp + 0x10u, 0x83A894u);  // 00760079 mov dword ptr [esp+0x10], 0x83A894
    W32(c.esp + 0x14u, 0x7F49A8u);  // 00760081 mov dword ptr [esp+0x14], 0x7F49A8
    W32(c.esp + 0x18u, 0x8134B8u);  // 00760089 mov dword ptr [esp+0x18], 0x8134B8
    W32(c.esp + 0x1Cu, 0x7F499Cu);  // 00760091 mov dword ptr [esp+0x1C], 0x7F499C
    W32(c.esp + 0x20u, 0x7F4970u);  // 00760099 mov dword ptr [esp+0x20], 0x7F4970
    W32(c.esp + 0x24u, 0x7F4960u);  // 007600A1 mov dword ptr [esp+0x24], 0x7F4960
    W32(c.esp + 0x28u, 0x7F4954u);  // 007600A9 mov dword ptr [esp+0x28], 0x7F4954
    W32(c.esp + 0x2Cu, 0x7F4948u);  // 007600B1 mov dword ptr [esp+0x2C], 0x7F4948
    if (int32_t(ua) < int32_t(ub)) {  // 007600B9 jnl 0x007600DB
        c.ecx = R32(c.esp + 0x3Cu);  // 007600BB mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + c.eax * 4);  // 007600BF mov edx, [esp+eax*4]
        c.eax = R32(c.esp + 0x38u);  // 007600C2 mov eax, [esp+0x38]
        Push(c, c.ecx);  // 007600C6 push ecx
        Push(c, c.edx);  // 007600C7 push edx
        Push(c, c.eax);  // 007600C8 push eax
        CallAt(c, R32(0x922160u), 0x007600CF);  // 007600C9 call [0x00922160]
        c.esp = c.esp + 0xCu;  // 007600CF add esp, 0x0C
        SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 007600D4 setnz al
        c.esp = c.esp + 0x30u;  // 007600D7 add esp, 0x30
        return Ret(c);  // 007600DA ret
    }
    SetLow8(c.eax, 0u);  // 007600DB xor al, al
    c.esp = c.esp + 0x30u;  // 007600DD add esp, 0x30
    return Ret(c);  // 007600E0 ret
}

// BroLvl_buchholz_Nop_7600F0 (007600F0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_buchholz_Nop_7600F0(X86Context& c) {
    return Ret(c);  // 007600F0 ret
}

// BroLvl_buchholz_Nop_760100 (00760100): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_buchholz_Nop_760100(X86Context& c) {
    return Ret(c);  // 00760100 ret
}

// BroLvl_buchholz_Nop_760110 (00760110): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_buchholz_Nop_760110(X86Context& c) {
    return Ret(c);  // 00760110 ret
}

// BroLvl_buchholz_EntDelete (007613F0): (ent) a tail jump to the script interface's 0x922540 (the entity deleted) (the same code as BroLvl_oran_EntDelete, 0x0046BA90, of ORAN)
void BroLvl_buchholz_EntDelete(X86Context& c) {
    return Jump(c, R32(0x922540u));  // 007613F0 jmp [0x00922540]
}

// BroLvl_buchholz_EntDelete_761400 (00761400): (ent) a tail jump to the script interface's 0x92250C (the entity deleted) (the same code as BroLvl_oran_EntDelete, 0x0046BA90, of ORAN)
void BroLvl_buchholz_EntDelete_761400(X86Context& c) {
    return Jump(c, R32(0x92250Cu));  // 00761400 jmp [0x0092250C]
}

// ScrField_262A34CE_BUCHHOLZ (00763400): (ent) key 0x262A34CE of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_262A34CE_BUCHHOLZ(X86Context& c) {
    Push(c, c.ecx);  // 00763400 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00763401 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00763405 push esi
    Push(c, c.eax);  // 00763406 push eax
    CallAt(c, 0x0011DB20, 0x0076340C);  // 00763407 call 0x0011DB20
    c.esi = c.eax;  // 0076340C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0076340E add esp, 0x04
    if (c.esi == 0) {  // 00763413 jnz 0x0076341A
        c.esi = 0x922E94u;  // 00763415 mov esi, 0x922E94
    }
    Push(c, 0x262A34CEu);  // 0076341A push 0x262A34CE
    c.ecx = c.esi;  // 0076341F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00763426);  // 00763421 call 0x0011DB70
    if (c.eax == 0) {  // 00763428 jnz 0x0076343F
        c.ecx = c.esp + 0x4u;  // 0076342A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0076342E push ecx
        Push(c, 0x262A34CEu);  // 0076342F push 0x262A34CE
        c.ecx = c.esi;  // 00763434 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 00763436 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0076343F);  // 0076343A call 0x00458E10
    }
    c.esi = Pop(c);  // 0076343F pop esi
    c.ecx = Pop(c);  // 00763440 pop ecx
    return Ret(c);  // 00763441 ret
}

// BroLvl_buchholz_GetEntKey555635D6 (00763450): (ent) the value of key 0x555635D6 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_buchholz_GetEntKey555635D6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00763450 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00763454 push eax
    CallAt(c, 0x0011DB20, 0x0076345A);  // 00763455 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0076345A add esp, 0x04
    if (c.eax == 0) {  // 0076345F jnz 0x00763466
        c.eax = 0x922E94u;  // 00763461 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 00763466 push 0x555635D6
    c.ecx = c.eax;  // 0076346B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00763472);  // 0076346D call 0x00458DA0
    return Ret(c);  // 00763472 ret
}

// ScrField_C8CE86D6_BUCHHOLZ (00763480): (ent) key 0xC8CE86D6 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_C8CE86D6_BUCHHOLZ(X86Context& c) {
    Push(c, c.ecx);  // 00763480 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00763481 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00763485 push esi
    Push(c, c.eax);  // 00763486 push eax
    CallAt(c, 0x0011DB20, 0x0076348C);  // 00763487 call 0x0011DB20
    c.esi = c.eax;  // 0076348C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0076348E add esp, 0x04
    if (c.esi == 0) {  // 00763493 jnz 0x0076349A
        c.esi = 0x922E94u;  // 00763495 mov esi, 0x922E94
    }
    Push(c, 0xC8CE86D6u);  // 0076349A push 0xC8CE86D6
    c.ecx = c.esi;  // 0076349F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007634A6);  // 007634A1 call 0x0011DB70
    if (c.eax == 0) {  // 007634A8 jnz 0x007634C5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 007634AA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 007634B0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 007634B4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 007634B8 push edx
        Push(c, 0xC8CE86D6u);  // 007634B9 push 0xC8CE86D6
        c.ecx = c.esi;  // 007634BE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x007634C5);  // 007634C0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 007634C5 pop esi
    c.ecx = Pop(c);  // 007634C6 pop ecx
    return Ret(c);  // 007634C7 ret
}

// BroLvl_buchholz_EntFlagC8CE86D6 (007634D0): (esi out, ent) *out = whether the entity is valid (the script interface's 0x922214), has a key table (0x11DB20) and the table's entry C8CE86D6 (ScriptKeyTable_Find, else the byte at 0x922ED0) is not 0; out returned (the same code as BroLvl_oran_EntFlag6E4EE086, 0x004705B0, of ORAN)
void BroLvl_buchholz_EntFlagC8CE86D6(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 007634D0 push edi
    c.edi = R32(c.esp + 0x8u);  // 007634D1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 007634D5 push edi
    CallAt(c, R32(0x922214u), 0x007634DC);  // 007634D6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 007634DC add esp, 0x04
    if (c.eax != 0) {  // 007634E1 jz 0x007634F0
        Push(c, c.edi);  // 007634E3 push edi
        CallAt(c, 0x0011DB20, 0x007634E9);  // 007634E4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007634E9 add esp, 0x04
        if (c.eax != 0) goto loc_007634F7;  // 007634EE jnz 0x007634F7
    }
    W8(c.esi, uint8_t(0x0u));  // 007634F0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 007634F3 mov eax, esi
    c.edi = Pop(c);  // 007634F5 pop edi
    return Ret(c);  // 007634F6 ret
loc_007634F7:
    Push(c, 0xC8CE86D6u);  // 007634F7 push 0xC8CE86D6
    c.ecx = c.eax;  // 007634FC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00763503);  // 007634FE call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00763505 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0076350B jz 0x0076351A
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0076350D mov al, byte ptr [eax]
        SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 00763511 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00763514 mov byte ptr [esi], al
        c.eax = c.esi;  // 00763516 mov eax, esi
        c.edi = Pop(c);  // 00763518 pop edi
        return Ret(c);  // 00763519 ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0076351A mov al, cl
    SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 0076351E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00763521 mov byte ptr [esi], al
    c.eax = c.esi;  // 00763523 mov eax, esi
    c.edi = Pop(c);  // 00763525 pop edi
    return Ret(c);  // 00763526 ret
}

// ScrField_D4D42A1D_BUCHHOLZ (00763530): (ent) key 0xD4D42A1D of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_D4D42A1D_BUCHHOLZ(X86Context& c) {
    Push(c, c.ecx);  // 00763530 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00763531 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00763535 push esi
    Push(c, c.eax);  // 00763536 push eax
    CallAt(c, 0x0011DB20, 0x0076353C);  // 00763537 call 0x0011DB20
    c.esi = c.eax;  // 0076353C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0076353E add esp, 0x04
    if (c.esi == 0) {  // 00763543 jnz 0x0076354A
        c.esi = 0x922E94u;  // 00763545 mov esi, 0x922E94
    }
    Push(c, 0xD4D42A1Du);  // 0076354A push 0xD4D42A1D
    c.ecx = c.esi;  // 0076354F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00763556);  // 00763551 call 0x0011DB70
    if (c.eax == 0) {  // 00763558 jnz 0x00763575
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0076355A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00763560 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00763564 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00763568 push edx
        Push(c, 0xD4D42A1Du);  // 00763569 push 0xD4D42A1D
        c.ecx = c.esi;  // 0076356E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00763575);  // 00763570 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00763575 pop esi
    c.ecx = Pop(c);  // 00763576 pop ecx
    return Ret(c);  // 00763577 ret
}

// BroLvl_buchholz_EntFlagD4D42A1D (00763580): (esi out, ent) *out = whether the entity is valid (the script interface's 0x922214), has a key table (0x11DB20) and the table's entry D4D42A1D (ScriptKeyTable_Find, else the byte at 0x922ED0) is not 0; out returned (the same code as BroLvl_oran_EntFlag6E4EE086, 0x004705B0, of ORAN)
void BroLvl_buchholz_EntFlagD4D42A1D(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 00763580 push edi
    c.edi = R32(c.esp + 0x8u);  // 00763581 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00763585 push edi
    CallAt(c, R32(0x922214u), 0x0076358C);  // 00763586 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0076358C add esp, 0x04
    if (c.eax != 0) {  // 00763591 jz 0x007635A0
        Push(c, c.edi);  // 00763593 push edi
        CallAt(c, 0x0011DB20, 0x00763599);  // 00763594 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00763599 add esp, 0x04
        if (c.eax != 0) goto loc_007635A7;  // 0076359E jnz 0x007635A7
    }
    W8(c.esi, uint8_t(0x0u));  // 007635A0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 007635A3 mov eax, esi
    c.edi = Pop(c);  // 007635A5 pop edi
    return Ret(c);  // 007635A6 ret
loc_007635A7:
    Push(c, 0xD4D42A1Du);  // 007635A7 push 0xD4D42A1D
    c.ecx = c.eax;  // 007635AC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x007635B3);  // 007635AE call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 007635B5 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 007635BB jz 0x007635CA
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 007635BD mov al, byte ptr [eax]
        SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 007635C1 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 007635C4 mov byte ptr [esi], al
        c.eax = c.esi;  // 007635C6 mov eax, esi
        c.edi = Pop(c);  // 007635C8 pop edi
        return Ret(c);  // 007635C9 ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 007635CA mov al, cl
    SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 007635CE setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 007635D1 mov byte ptr [esi], al
    c.eax = c.esi;  // 007635D3 mov eax, esi
    c.edi = Pop(c);  // 007635D5 pop edi
    return Ret(c);  // 007635D6 ret
}

// ScrField_4C202FDE_BUCHHOLZ (007635E0): (ent) key 0x4C202FDE of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_4C202FDE_BUCHHOLZ(X86Context& c) {
    Push(c, c.ecx);  // 007635E0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 007635E1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 007635E5 push esi
    Push(c, c.eax);  // 007635E6 push eax
    CallAt(c, 0x0011DB20, 0x007635EC);  // 007635E7 call 0x0011DB20
    c.esi = c.eax;  // 007635EC mov esi, eax
    c.esp = c.esp + 0x4u;  // 007635EE add esp, 0x04
    if (c.esi == 0) {  // 007635F3 jnz 0x007635FA
        c.esi = 0x922E94u;  // 007635F5 mov esi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 007635FA push 0x4C202FDE
    c.ecx = c.esi;  // 007635FF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00763606);  // 00763601 call 0x0011DB70
    if (c.eax == 0) {  // 00763608 jnz 0x00763625
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0076360A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00763610 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00763614 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00763618 push edx
        Push(c, 0x4C202FDEu);  // 00763619 push 0x4C202FDE
        c.ecx = c.esi;  // 0076361E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00763625);  // 00763620 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00763625 pop esi
    c.ecx = Pop(c);  // 00763626 pop ecx
    return Ret(c);  // 00763627 ret
}

// BroLvl_buchholz_InitEntKeyB210968E (00763690): (ent) key 0xB210968E of the entity's script object (the empty table 0x922E94 when it has none) set to -1 (ScriptKeyTable_Set) when ScriptKeyTable_Find does not have it (the same code as BroLvl_prologue_InitEntKey714CEA67, 0x00422B60, of PROLOGUE)
void BroLvl_buchholz_InitEntKeyB210968E(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00763690 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00763694 push esi
    Push(c, c.eax);  // 00763695 push eax
    CallAt(c, 0x0011DB20, 0x0076369B);  // 00763696 call 0x0011DB20
    c.esi = c.eax;  // 0076369B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0076369D add esp, 0x04
    if (c.esi == 0) {  // 007636A2 jnz 0x007636A9
        c.esi = 0x922E94u;  // 007636A4 mov esi, 0x922E94
    }
    Push(c, 0xB210968Eu);  // 007636A9 push 0xB210968E
    c.ecx = c.esi;  // 007636AE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007636B5);  // 007636B0 call 0x0011DB70
    if (c.eax == 0) {  // 007636B7 jnz 0x007636C7
        Push(c, 0xFFFFFFFFu);  // 007636B9 push 0xFFFFFFFF
        Push(c, 0xB210968Eu);  // 007636BB push 0xB210968E
        c.ecx = c.esi;  // 007636C0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x007636C7);  // 007636C2 call 0x0011EA10
    }
    c.esi = Pop(c);  // 007636C7 pop esi
    return Ret(c);  // 007636C8 ret
}

// ScrField_0F0525ED_BUCHHOLZ (007636D0): (ent) key 0x0F0525ED of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_0F0525ED_BUCHHOLZ(X86Context& c) {
    Push(c, c.ecx);  // 007636D0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 007636D1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 007636D5 push esi
    Push(c, c.eax);  // 007636D6 push eax
    CallAt(c, 0x0011DB20, 0x007636DC);  // 007636D7 call 0x0011DB20
    c.esi = c.eax;  // 007636DC mov esi, eax
    c.esp = c.esp + 0x4u;  // 007636DE add esp, 0x04
    if (c.esi == 0) {  // 007636E3 jnz 0x007636EA
        c.esi = 0x922E94u;  // 007636E5 mov esi, 0x922E94
    }
    Push(c, 0xF0525EDu);  // 007636EA push 0xF0525ED
    c.ecx = c.esi;  // 007636EF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007636F6);  // 007636F1 call 0x0011DB70
    if (c.eax == 0) {  // 007636F8 jnz 0x00763715
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 007636FA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00763700 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00763704 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00763708 push edx
        Push(c, 0xF0525EDu);  // 00763709 push 0xF0525ED
        c.ecx = c.esi;  // 0076370E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00763715);  // 00763710 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00763715 pop esi
    c.ecx = Pop(c);  // 00763716 pop ecx
    return Ret(c);  // 00763717 ret
}

// ScrField_DC26B4C4_BUCHHOLZ (00763720): (ent) key 0xDC26B4C4 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_DC26B4C4_BUCHHOLZ(X86Context& c) {
    Push(c, c.ecx);  // 00763720 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00763721 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00763725 push esi
    Push(c, c.eax);  // 00763726 push eax
    CallAt(c, 0x0011DB20, 0x0076372C);  // 00763727 call 0x0011DB20
    c.esi = c.eax;  // 0076372C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0076372E add esp, 0x04
    if (c.esi == 0) {  // 00763733 jnz 0x0076373A
        c.esi = 0x922E94u;  // 00763735 mov esi, 0x922E94
    }
    Push(c, 0xDC26B4C4u);  // 0076373A push 0xDC26B4C4
    c.ecx = c.esi;  // 0076373F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00763746);  // 00763741 call 0x0011DB70
    if (c.eax == 0) {  // 00763748 jnz 0x00763765
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0076374A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00763750 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00763754 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00763758 push edx
        Push(c, 0xDC26B4C4u);  // 00763759 push 0xDC26B4C4
        c.ecx = c.esi;  // 0076375E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00763765);  // 00763760 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00763765 pop esi
    c.ecx = Pop(c);  // 00763766 pop ecx
    return Ret(c);  // 00763767 ret
}

// ScrField_CC9734DC_BUCHHOLZ (007637C0): (ent) key 0xCC9734DC of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_CC9734DC_BUCHHOLZ(X86Context& c) {
    Push(c, c.ecx);  // 007637C0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 007637C1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 007637C5 push esi
    Push(c, c.eax);  // 007637C6 push eax
    CallAt(c, 0x0011DB20, 0x007637CC);  // 007637C7 call 0x0011DB20
    c.esi = c.eax;  // 007637CC mov esi, eax
    c.esp = c.esp + 0x4u;  // 007637CE add esp, 0x04
    if (c.esi == 0) {  // 007637D3 jnz 0x007637DA
        c.esi = 0x922E94u;  // 007637D5 mov esi, 0x922E94
    }
    Push(c, 0xCC9734DCu);  // 007637DA push 0xCC9734DC
    c.ecx = c.esi;  // 007637DF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007637E6);  // 007637E1 call 0x0011DB70
    if (c.eax == 0) {  // 007637E8 jnz 0x007637FF
        c.ecx = c.esp + 0x4u;  // 007637EA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 007637EE push ecx
        Push(c, 0xCC9734DCu);  // 007637EF push 0xCC9734DC
        c.ecx = c.esi;  // 007637F4 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 007637F6 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x007637FF);  // 007637FA call 0x00458E10
    }
    c.esi = Pop(c);  // 007637FF pop esi
    c.ecx = Pop(c);  // 00763800 pop ecx
    return Ret(c);  // 00763801 ret
}

// ScrField_DF26A293_BUCHHOLZ (00763810): (ent) key 0xDF26A293 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_DF26A293_BUCHHOLZ(X86Context& c) {
    Push(c, c.ecx);  // 00763810 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00763811 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00763815 push esi
    Push(c, c.eax);  // 00763816 push eax
    CallAt(c, 0x0011DB20, 0x0076381C);  // 00763817 call 0x0011DB20
    c.esi = c.eax;  // 0076381C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0076381E add esp, 0x04
    if (c.esi == 0) {  // 00763823 jnz 0x0076382A
        c.esi = 0x922E94u;  // 00763825 mov esi, 0x922E94
    }
    Push(c, 0xDF26A293u);  // 0076382A push 0xDF26A293
    c.ecx = c.esi;  // 0076382F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00763836);  // 00763831 call 0x0011DB70
    if (c.eax == 0) {  // 00763838 jnz 0x00763855
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0076383A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00763840 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00763844 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00763848 push edx
        Push(c, 0xDF26A293u);  // 00763849 push 0xDF26A293
        c.ecx = c.esi;  // 0076384E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00763855);  // 00763850 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00763855 pop esi
    c.ecx = Pop(c);  // 00763856 pop ecx
    return Ret(c);  // 00763857 ret
}

// ScrField_21023515_BUCHHOLZ (00763860): (ent) key 0x21023515 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_21023515_BUCHHOLZ(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00763860 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00763864 push esi
    Push(c, c.eax);  // 00763865 push eax
    CallAt(c, 0x0011DB20, 0x0076386B);  // 00763866 call 0x0011DB20
    c.esi = c.eax;  // 0076386B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0076386D add esp, 0x04
    if (c.esi == 0) {  // 00763872 jnz 0x00763879
        c.esi = 0x922E94u;  // 00763874 mov esi, 0x922E94
    }
    Push(c, 0x21023515u);  // 00763879 push 0x21023515
    c.ecx = c.esi;  // 0076387E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00763885);  // 00763880 call 0x0011DB70
    if (c.eax == 0) {  // 00763887 jnz 0x0076389B
        c.eax = R32(0x922EC0u);  // 00763889 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0076388E push eax
        Push(c, 0x21023515u);  // 0076388F push 0x21023515
        c.ecx = c.esi;  // 00763894 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0076389B);  // 00763896 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0076389B pop esi
    return Ret(c);  // 0076389C ret
}

// ScrField_21023515_IsDefined_BUCHHOLZ (007638A0): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x21023515 naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_firing_IsDefined_PROLOGUE, 0x00422FD0, of PROLOGUE)
void ScrField_21023515_IsDefined_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 007638A0 push edi
    c.edi = R32(c.esp + 0x8u);  // 007638A1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 007638A5 push edi
    CallAt(c, R32(0x922214u), 0x007638AC);  // 007638A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 007638AC add esp, 0x04
    if (c.eax != 0) {  // 007638B1 jz 0x007638C0
        Push(c, c.edi);  // 007638B3 push edi
        CallAt(c, 0x0011DB20, 0x007638B9);  // 007638B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007638B9 add esp, 0x04
        if (c.eax != 0) goto loc_007638C7;  // 007638BE jnz 0x007638C7
    }
    W8(c.esi, uint8_t(0x0u));  // 007638C0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 007638C3 mov eax, esi
    c.edi = Pop(c);  // 007638C5 pop edi
    return Ret(c);  // 007638C6 ret
loc_007638C7:
    Push(c, 0x21023515u);  // 007638C7 push 0x21023515
    c.ecx = c.eax;  // 007638CC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x007638D3);  // 007638CE call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 007638D5 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 007638DB jz 0x007638EA
        c.eax = R32(c.eax);  // 007638DD mov eax, [eax]
        SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 007638E1 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 007638E4 mov byte ptr [esi], al
        c.eax = c.esi;  // 007638E6 mov eax, esi
        c.edi = Pop(c);  // 007638E8 pop edi
        return Ret(c);  // 007638E9 ret
    }
    c.eax = c.ecx;  // 007638EA mov eax, ecx
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 007638EE setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 007638F1 mov byte ptr [esi], al
    c.eax = c.esi;  // 007638F3 mov eax, esi
    c.edi = Pop(c);  // 007638F5 pop edi
    return Ret(c);  // 007638F6 ret
}

// BroLvl_buchholz_InitEntKeyFD2768EA (00763900): (ent) key 0xFD2768EA of the entity's script object (the empty table 0x922E94 when it has none) set to -1 (ScriptKeyTable_Set) when ScriptKeyTable_Find does not have it (the same code as BroLvl_prologue_InitEntKey714CEA67, 0x00422B60, of PROLOGUE)
void BroLvl_buchholz_InitEntKeyFD2768EA(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00763900 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00763904 push esi
    Push(c, c.eax);  // 00763905 push eax
    CallAt(c, 0x0011DB20, 0x0076390B);  // 00763906 call 0x0011DB20
    c.esi = c.eax;  // 0076390B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0076390D add esp, 0x04
    if (c.esi == 0) {  // 00763912 jnz 0x00763919
        c.esi = 0x922E94u;  // 00763914 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00763919 push 0xFD2768EA
    c.ecx = c.esi;  // 0076391E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00763925);  // 00763920 call 0x0011DB70
    if (c.eax == 0) {  // 00763927 jnz 0x00763937
        Push(c, 0xFFFFFFFFu);  // 00763929 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 0076392B push 0xFD2768EA
        c.ecx = c.esi;  // 00763930 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00763937);  // 00763932 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00763937 pop esi
    return Ret(c);  // 00763938 ret
}

// ScrField_C80D9FF0_BUCHHOLZ (00763940): (ent) key 0xC80D9FF0 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_C80D9FF0_BUCHHOLZ(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00763940 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00763944 push esi
    Push(c, c.eax);  // 00763945 push eax
    CallAt(c, 0x0011DB20, 0x0076394B);  // 00763946 call 0x0011DB20
    c.esi = c.eax;  // 0076394B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0076394D add esp, 0x04
    if (c.esi == 0) {  // 00763952 jnz 0x00763959
        c.esi = 0x922E94u;  // 00763954 mov esi, 0x922E94
    }
    Push(c, 0xC80D9FF0u);  // 00763959 push 0xC80D9FF0
    c.ecx = c.esi;  // 0076395E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00763965);  // 00763960 call 0x0011DB70
    if (c.eax == 0) {  // 00763967 jnz 0x0076397B
        c.eax = R32(0x922EC0u);  // 00763969 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0076396E push eax
        Push(c, 0xC80D9FF0u);  // 0076396F push 0xC80D9FF0
        c.ecx = c.esi;  // 00763974 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0076397B);  // 00763976 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0076397B pop esi
    return Ret(c);  // 0076397C ret
}

// ScrField_65E5EDA6_BUCHHOLZ (00763980): (ent) key 0x65E5EDA6 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_65E5EDA6_BUCHHOLZ(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00763980 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00763984 push esi
    Push(c, c.eax);  // 00763985 push eax
    CallAt(c, 0x0011DB20, 0x0076398B);  // 00763986 call 0x0011DB20
    c.esi = c.eax;  // 0076398B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0076398D add esp, 0x04
    if (c.esi == 0) {  // 00763992 jnz 0x00763999
        c.esi = 0x922E94u;  // 00763994 mov esi, 0x922E94
    }
    Push(c, 0x65E5EDA6u);  // 00763999 push 0x65E5EDA6
    c.ecx = c.esi;  // 0076399E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007639A5);  // 007639A0 call 0x0011DB70
    if (c.eax == 0) {  // 007639A7 jnz 0x007639BB
        c.eax = R32(0x922EC0u);  // 007639A9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 007639AE push eax
        Push(c, 0x65E5EDA6u);  // 007639AF push 0x65E5EDA6
        c.ecx = c.esi;  // 007639B4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x007639BB);  // 007639B6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 007639BB pop esi
    return Ret(c);  // 007639BC ret
}

// ScrField_65E5EDA6_IsDefined_BUCHHOLZ (007639C0): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x65E5EDA6 naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_firing_IsDefined_PROLOGUE, 0x00422FD0, of PROLOGUE)
void ScrField_65E5EDA6_IsDefined_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 007639C0 push edi
    c.edi = R32(c.esp + 0x8u);  // 007639C1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 007639C5 push edi
    CallAt(c, R32(0x922214u), 0x007639CC);  // 007639C6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 007639CC add esp, 0x04
    if (c.eax != 0) {  // 007639D1 jz 0x007639E0
        Push(c, c.edi);  // 007639D3 push edi
        CallAt(c, 0x0011DB20, 0x007639D9);  // 007639D4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007639D9 add esp, 0x04
        if (c.eax != 0) goto loc_007639E7;  // 007639DE jnz 0x007639E7
    }
    W8(c.esi, uint8_t(0x0u));  // 007639E0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 007639E3 mov eax, esi
    c.edi = Pop(c);  // 007639E5 pop edi
    return Ret(c);  // 007639E6 ret
loc_007639E7:
    Push(c, 0x65E5EDA6u);  // 007639E7 push 0x65E5EDA6
    c.ecx = c.eax;  // 007639EC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x007639F3);  // 007639EE call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 007639F5 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 007639FB jz 0x00763A0A
        c.eax = R32(c.eax);  // 007639FD mov eax, [eax]
        SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 00763A01 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00763A04 mov byte ptr [esi], al
        c.eax = c.esi;  // 00763A06 mov eax, esi
        c.edi = Pop(c);  // 00763A08 pop edi
        return Ret(c);  // 00763A09 ret
    }
    c.eax = c.ecx;  // 00763A0A mov eax, ecx
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 00763A0E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00763A11 mov byte ptr [esi], al
    c.eax = c.esi;  // 00763A13 mov eax, esi
    c.edi = Pop(c);  // 00763A15 pop edi
    return Ret(c);  // 00763A16 ret
}

// ScrField_AA24D8BA_BUCHHOLZ (00763A20): (ent) key 0xAA24D8BA of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_AA24D8BA_BUCHHOLZ(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00763A20 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00763A24 push esi
    Push(c, c.eax);  // 00763A25 push eax
    CallAt(c, 0x0011DB20, 0x00763A2B);  // 00763A26 call 0x0011DB20
    c.esi = c.eax;  // 00763A2B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00763A2D add esp, 0x04
    if (c.esi == 0) {  // 00763A32 jnz 0x00763A39
        c.esi = 0x922E94u;  // 00763A34 mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 00763A39 push 0xAA24D8BA
    c.ecx = c.esi;  // 00763A3E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00763A45);  // 00763A40 call 0x0011DB70
    if (c.eax == 0) {  // 00763A47 jnz 0x00763A5B
        c.eax = R32(0x922EC0u);  // 00763A49 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00763A4E push eax
        Push(c, 0xAA24D8BAu);  // 00763A4F push 0xAA24D8BA
        c.ecx = c.esi;  // 00763A54 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00763A5B);  // 00763A56 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00763A5B pop esi
    return Ret(c);  // 00763A5C ret
}

// ScrField_AA24D8BA_IsDefined_BUCHHOLZ (00763A60): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0xAA24D8BA naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_firing_IsDefined_PROLOGUE, 0x00422FD0, of PROLOGUE)
void ScrField_AA24D8BA_IsDefined_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 00763A60 push edi
    c.edi = R32(c.esp + 0x8u);  // 00763A61 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00763A65 push edi
    CallAt(c, R32(0x922214u), 0x00763A6C);  // 00763A66 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00763A6C add esp, 0x04
    if (c.eax != 0) {  // 00763A71 jz 0x00763A80
        Push(c, c.edi);  // 00763A73 push edi
        CallAt(c, 0x0011DB20, 0x00763A79);  // 00763A74 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00763A79 add esp, 0x04
        if (c.eax != 0) goto loc_00763A87;  // 00763A7E jnz 0x00763A87
    }
    W8(c.esi, uint8_t(0x0u));  // 00763A80 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00763A83 mov eax, esi
    c.edi = Pop(c);  // 00763A85 pop edi
    return Ret(c);  // 00763A86 ret
loc_00763A87:
    Push(c, 0xAA24D8BAu);  // 00763A87 push 0xAA24D8BA
    c.ecx = c.eax;  // 00763A8C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00763A93);  // 00763A8E call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00763A95 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00763A9B jz 0x00763AAA
        c.eax = R32(c.eax);  // 00763A9D mov eax, [eax]
        SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 00763AA1 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00763AA4 mov byte ptr [esi], al
        c.eax = c.esi;  // 00763AA6 mov eax, esi
        c.edi = Pop(c);  // 00763AA8 pop edi
        return Ret(c);  // 00763AA9 ret
    }
    c.eax = c.ecx;  // 00763AAA mov eax, ecx
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 00763AAE setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00763AB1 mov byte ptr [esi], al
    c.eax = c.esi;  // 00763AB3 mov eax, esi
    c.edi = Pop(c);  // 00763AB5 pop edi
    return Ret(c);  // 00763AB6 ret
}

// ScrField_2E267BEB_BUCHHOLZ (00763AC0): (ent) key 0x2E267BEB of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_2E267BEB_BUCHHOLZ(X86Context& c) {
    Push(c, c.ecx);  // 00763AC0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00763AC1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00763AC5 push esi
    Push(c, c.eax);  // 00763AC6 push eax
    CallAt(c, 0x0011DB20, 0x00763ACC);  // 00763AC7 call 0x0011DB20
    c.esi = c.eax;  // 00763ACC mov esi, eax
    c.esp = c.esp + 0x4u;  // 00763ACE add esp, 0x04
    if (c.esi == 0) {  // 00763AD3 jnz 0x00763ADA
        c.esi = 0x922E94u;  // 00763AD5 mov esi, 0x922E94
    }
    Push(c, 0x2E267BEBu);  // 00763ADA push 0x2E267BEB
    c.ecx = c.esi;  // 00763ADF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00763AE6);  // 00763AE1 call 0x0011DB70
    if (c.eax == 0) {  // 00763AE8 jnz 0x00763AFF
        c.ecx = c.esp + 0x4u;  // 00763AEA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00763AEE push ecx
        Push(c, 0x2E267BEBu);  // 00763AEF push 0x2E267BEB
        c.ecx = c.esi;  // 00763AF4 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 00763AF6 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x00763AFF);  // 00763AFA call 0x00458E10
    }
    c.esi = Pop(c);  // 00763AFF pop esi
    c.ecx = Pop(c);  // 00763B00 pop ecx
    return Ret(c);  // 00763B01 ret
}

// ScrField_2E267BEB_IsDefined_BUCHHOLZ (00763B10): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x2E267BEB naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_stuka_wing_IsDefined_PROLOGUE, 0x00422C90, of PROLOGUE)
void ScrField_2E267BEB_IsDefined_BUCHHOLZ(X86Context& c) {
    Push(c, c.edi);  // 00763B10 push edi
    c.edi = R32(c.esp + 0x8u);  // 00763B11 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00763B15 push edi
    CallAt(c, R32(0x922214u), 0x00763B1C);  // 00763B16 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00763B1C add esp, 0x04
    if (c.eax != 0) {  // 00763B21 jz 0x00763B30
        Push(c, c.edi);  // 00763B23 push edi
        CallAt(c, 0x0011DB20, 0x00763B29);  // 00763B24 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00763B29 add esp, 0x04
        if (c.eax != 0) goto loc_00763B37;  // 00763B2E jnz 0x00763B37
    }
    W8(c.esi, uint8_t(0x0u));  // 00763B30 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00763B33 mov eax, esi
    c.edi = Pop(c);  // 00763B35 pop edi
    return Ret(c);  // 00763B36 ret
loc_00763B37:
    Push(c, 0x2E267BEBu);  // 00763B37 push 0x2E267BEB
    c.ecx = c.eax;  // 00763B3C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00763B43);  // 00763B3E call 0x0011DB70
    if (c.eax != 0) {  // 00763B45 jz 0x00763B4B
        c.eax = R32(c.eax);  // 00763B47 mov eax, [eax]
        goto loc_00763B4D;  // 00763B49 jmp 0x00763B4D
    }
    c.eax = 0u;  // 00763B4B xor eax, eax
loc_00763B4D:
    Push(c, c.eax);  // 00763B4D push eax
    CallAt(c, R32(0x922214u), 0x00763B54);  // 00763B4E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00763B54 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 00763B59 setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00763B5C mov byte ptr [esi], al
    c.eax = c.esi;  // 00763B5E mov eax, esi
    c.edi = Pop(c);  // 00763B60 pop edi
    return Ret(c);  // 00763B61 ret
}

// BroLvl_buchholz_GetEntKey1B231515 (00763B70): (ent) the value of key 0x1B231515 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_buchholz_GetEntKey1B231515(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00763B70 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00763B74 push eax
    CallAt(c, 0x0011DB20, 0x00763B7A);  // 00763B75 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00763B7A add esp, 0x04
    if (c.eax == 0) {  // 00763B7F jnz 0x00763B86
        c.eax = 0x922E94u;  // 00763B81 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 00763B86 push 0x1B231515
    c.ecx = c.eax;  // 00763B8B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00763B92);  // 00763B8D call 0x00458DA0
    return Ret(c);  // 00763B92 ret
}

// BroLvl_buchholz_GetEntKeyFE0595E6 (00763BA0): (ent) the value of key 0xFE0595E6 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_buchholz_GetEntKeyFE0595E6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00763BA0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00763BA4 push eax
    CallAt(c, 0x0011DB20, 0x00763BAA);  // 00763BA5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00763BAA add esp, 0x04
    if (c.eax == 0) {  // 00763BAF jnz 0x00763BB6
        c.eax = 0x922E94u;  // 00763BB1 mov eax, 0x922E94
    }
    Push(c, 0xFE0595E6u);  // 00763BB6 push 0xFE0595E6
    c.ecx = c.eax;  // 00763BBB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00763BC2);  // 00763BBD call 0x00458DA0
    return Ret(c);  // 00763BC2 ret
}

// ScrField_0032BC4B_BUCHHOLZ (00763BD0): (ent) key 0x032BC4B of the entity's script object (the empty table 0x922E94 when it has none) set to 0 (through BroLvl_prologue_KeyTable_SetFromPtr) when ScriptKeyTable_Find does not have it (the same code as ScrField_stuka_wing_PROLOGUE, 0x00422C40, of PROLOGUE)
void ScrField_0032BC4B_BUCHHOLZ(X86Context& c) {
    Push(c, c.ecx);  // 00763BD0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00763BD1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00763BD5 push esi
    Push(c, c.eax);  // 00763BD6 push eax
    CallAt(c, 0x0011DB20, 0x00763BDC);  // 00763BD7 call 0x0011DB20
    c.esi = c.eax;  // 00763BDC mov esi, eax
    c.esp = c.esp + 0x4u;  // 00763BDE add esp, 0x04
    if (c.esi == 0) {  // 00763BE3 jnz 0x00763BEA
        c.esi = 0x922E94u;  // 00763BE5 mov esi, 0x922E94
    }
    Push(c, 0x32BC4Bu);  // 00763BEA push 0x32BC4B
    c.ecx = c.esi;  // 00763BEF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00763BF6);  // 00763BF1 call 0x0011DB70
    if (c.eax == 0) {  // 00763BF8 jnz 0x00763C0F
        c.ecx = c.esp + 0x4u;  // 00763BFA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00763BFE push ecx
        Push(c, 0x32BC4Bu);  // 00763BFF push 0x32BC4B
        c.ecx = c.esi;  // 00763C04 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 00763C06 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x00763C0F);  // 00763C0A call 0x00458E10
    }
    c.esi = Pop(c);  // 00763C0F pop esi
    c.ecx = Pop(c);  // 00763C10 pop ecx
    return Ret(c);  // 00763C11 ret
}

// ScrField_0032BC4B_IsDefined_BUCHHOLZ (00763C20): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x032BC4B naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_stuka_wing_IsDefined_PROLOGUE, 0x00422C90, of PROLOGUE)
void ScrField_0032BC4B_IsDefined_BUCHHOLZ(X86Context& c) {
    Push(c, c.edi);  // 00763C20 push edi
    c.edi = R32(c.esp + 0x8u);  // 00763C21 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00763C25 push edi
    CallAt(c, R32(0x922214u), 0x00763C2C);  // 00763C26 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00763C2C add esp, 0x04
    if (c.eax != 0) {  // 00763C31 jz 0x00763C40
        Push(c, c.edi);  // 00763C33 push edi
        CallAt(c, 0x0011DB20, 0x00763C39);  // 00763C34 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00763C39 add esp, 0x04
        if (c.eax != 0) goto loc_00763C47;  // 00763C3E jnz 0x00763C47
    }
    W8(c.esi, uint8_t(0x0u));  // 00763C40 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00763C43 mov eax, esi
    c.edi = Pop(c);  // 00763C45 pop edi
    return Ret(c);  // 00763C46 ret
loc_00763C47:
    Push(c, 0x32BC4Bu);  // 00763C47 push 0x32BC4B
    c.ecx = c.eax;  // 00763C4C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00763C53);  // 00763C4E call 0x0011DB70
    if (c.eax != 0) {  // 00763C55 jz 0x00763C5B
        c.eax = R32(c.eax);  // 00763C57 mov eax, [eax]
        goto loc_00763C5D;  // 00763C59 jmp 0x00763C5D
    }
    c.eax = 0u;  // 00763C5B xor eax, eax
loc_00763C5D:
    Push(c, c.eax);  // 00763C5D push eax
    CallAt(c, R32(0x922214u), 0x00763C64);  // 00763C5E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00763C64 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 00763C69 setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00763C6C mov byte ptr [esi], al
    c.eax = c.esi;  // 00763C6E mov eax, esi
    c.edi = Pop(c);  // 00763C70 pop edi
    return Ret(c);  // 00763C71 ret
}

// BroLvl_buchholz_GetEntKey3D396AD0 (00763C80): (ent) the value of key 0x3D396AD0 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by ScriptKeyTable_GetString (0x458DA0) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_buchholz_GetEntKey3D396AD0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00763C80 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00763C84 push eax
    CallAt(c, 0x0011DB20, 0x00763C8A);  // 00763C85 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00763C8A add esp, 0x04
    if (c.eax == 0) {  // 00763C8F jnz 0x00763C96
        c.eax = 0x922E94u;  // 00763C91 mov eax, 0x922E94
    }
    Push(c, 0x3D396AD0u);  // 00763C96 push 0x3D396AD0
    c.ecx = c.eax;  // 00763C9B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00763CA2);  // 00763C9D call 0x00458DA0
    return Ret(c);  // 00763CA2 ret
}

// ScrField_1AA449DD_BUCHHOLZ (00763D60): (ent) key 0x1AA449DD of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_1AA449DD_BUCHHOLZ(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00763D60 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00763D64 push esi
    Push(c, c.eax);  // 00763D65 push eax
    CallAt(c, 0x0011DB20, 0x00763D6B);  // 00763D66 call 0x0011DB20
    c.esi = c.eax;  // 00763D6B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00763D6D add esp, 0x04
    if (c.esi == 0) {  // 00763D72 jnz 0x00763D79
        c.esi = 0x922E94u;  // 00763D74 mov esi, 0x922E94
    }
    Push(c, 0x1AA449DDu);  // 00763D79 push 0x1AA449DD
    c.ecx = c.esi;  // 00763D7E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00763D85);  // 00763D80 call 0x0011DB70
    if (c.eax == 0) {  // 00763D87 jnz 0x00763D9B
        c.eax = R32(0x922EC0u);  // 00763D89 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00763D8E push eax
        Push(c, 0x1AA449DDu);  // 00763D8F push 0x1AA449DD
        c.ecx = c.esi;  // 00763D94 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00763D9B);  // 00763D96 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00763D9B pop esi
    return Ret(c);  // 00763D9C ret
}

// ScrField_1AA449DD_IsDefined_BUCHHOLZ (00763DA0): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x1AA449DD naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_firing_IsDefined_PROLOGUE, 0x00422FD0, of PROLOGUE)
void ScrField_1AA449DD_IsDefined_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 00763DA0 push edi
    c.edi = R32(c.esp + 0x8u);  // 00763DA1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00763DA5 push edi
    CallAt(c, R32(0x922214u), 0x00763DAC);  // 00763DA6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00763DAC add esp, 0x04
    if (c.eax != 0) {  // 00763DB1 jz 0x00763DC0
        Push(c, c.edi);  // 00763DB3 push edi
        CallAt(c, 0x0011DB20, 0x00763DB9);  // 00763DB4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00763DB9 add esp, 0x04
        if (c.eax != 0) goto loc_00763DC7;  // 00763DBE jnz 0x00763DC7
    }
    W8(c.esi, uint8_t(0x0u));  // 00763DC0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00763DC3 mov eax, esi
    c.edi = Pop(c);  // 00763DC5 pop edi
    return Ret(c);  // 00763DC6 ret
loc_00763DC7:
    Push(c, 0x1AA449DDu);  // 00763DC7 push 0x1AA449DD
    c.ecx = c.eax;  // 00763DCC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00763DD3);  // 00763DCE call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00763DD5 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00763DDB jz 0x00763DEA
        c.eax = R32(c.eax);  // 00763DDD mov eax, [eax]
        SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 00763DE1 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00763DE4 mov byte ptr [esi], al
        c.eax = c.esi;  // 00763DE6 mov eax, esi
        c.edi = Pop(c);  // 00763DE8 pop edi
        return Ret(c);  // 00763DE9 ret
    }
    c.eax = c.ecx;  // 00763DEA mov eax, ecx
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 00763DEE setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00763DF1 mov byte ptr [esi], al
    c.eax = c.esi;  // 00763DF3 mov eax, esi
    c.edi = Pop(c);  // 00763DF5 pop edi
    return Ret(c);  // 00763DF6 ret
}

// ScrField_7B6F1CB4_BUCHHOLZ (00763E00): (ent) key 0x7B6F1CB4 of the entity's script object (the empty table 0x922E94 when it has none) set to the byte at 0x922ED0 when ScriptKeyTable_Find does not have it (the same code as ScrField_871ACD84_PROLOGUE, 0x00422AA0, of PROLOGUE)
void ScrField_7B6F1CB4_BUCHHOLZ(X86Context& c) {
    Push(c, c.ecx);  // 00763E00 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00763E01 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00763E05 push esi
    Push(c, c.eax);  // 00763E06 push eax
    CallAt(c, 0x0011DB20, 0x00763E0C);  // 00763E07 call 0x0011DB20
    c.esi = c.eax;  // 00763E0C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00763E0E add esp, 0x04
    if (c.esi == 0) {  // 00763E13 jnz 0x00763E1A
        c.esi = 0x922E94u;  // 00763E15 mov esi, 0x922E94
    }
    Push(c, 0x7B6F1CB4u);  // 00763E1A push 0x7B6F1CB4
    c.ecx = c.esi;  // 00763E1F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00763E26);  // 00763E21 call 0x0011DB70
    if (c.eax == 0) {  // 00763E28 jnz 0x00763E45
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00763E2A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00763E30 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00763E34 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00763E38 push edx
        Push(c, 0x7B6F1CB4u);  // 00763E39 push 0x7B6F1CB4
        c.ecx = c.esi;  // 00763E3E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00763E45);  // 00763E40 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00763E45 pop esi
    c.ecx = Pop(c);  // 00763E46 pop ecx
    return Ret(c);  // 00763E47 ret
}

// ScrField_2F258724_BUCHHOLZ (00763E50): (ent) key 0x2F258724 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_2F258724_BUCHHOLZ(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00763E50 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00763E54 push esi
    Push(c, c.eax);  // 00763E55 push eax
    CallAt(c, 0x0011DB20, 0x00763E5B);  // 00763E56 call 0x0011DB20
    c.esi = c.eax;  // 00763E5B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00763E5D add esp, 0x04
    if (c.esi == 0) {  // 00763E62 jnz 0x00763E69
        c.esi = 0x922E94u;  // 00763E64 mov esi, 0x922E94
    }
    Push(c, 0x2F258724u);  // 00763E69 push 0x2F258724
    c.ecx = c.esi;  // 00763E6E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00763E75);  // 00763E70 call 0x0011DB70
    if (c.eax == 0) {  // 00763E77 jnz 0x00763E8B
        c.eax = R32(0x922EC0u);  // 00763E79 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00763E7E push eax
        Push(c, 0x2F258724u);  // 00763E7F push 0x2F258724
        c.ecx = c.esi;  // 00763E84 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00763E8B);  // 00763E86 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00763E8B pop esi
    return Ret(c);  // 00763E8C ret
}

// ScrField_F8063D02_BUCHHOLZ (00763E90): (ent) key 0xF8063D02 of the entity's script object (the empty table 0x922E94 when it has none) set to the word at 0x922EC0 when ScriptKeyTable_Find does not have it (the same code as ScrField_drive_state_PROLOGUE, 0x00422A60, of PROLOGUE)
void ScrField_F8063D02_BUCHHOLZ(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00763E90 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00763E94 push esi
    Push(c, c.eax);  // 00763E95 push eax
    CallAt(c, 0x0011DB20, 0x00763E9B);  // 00763E96 call 0x0011DB20
    c.esi = c.eax;  // 00763E9B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00763E9D add esp, 0x04
    if (c.esi == 0) {  // 00763EA2 jnz 0x00763EA9
        c.esi = 0x922E94u;  // 00763EA4 mov esi, 0x922E94
    }
    Push(c, 0xF8063D02u);  // 00763EA9 push 0xF8063D02
    c.ecx = c.esi;  // 00763EAE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00763EB5);  // 00763EB0 call 0x0011DB70
    if (c.eax == 0) {  // 00763EB7 jnz 0x00763ECB
        c.eax = R32(0x922EC0u);  // 00763EB9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00763EBE push eax
        Push(c, 0xF8063D02u);  // 00763EBF push 0xF8063D02
        c.ecx = c.esi;  // 00763EC4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00763ECB);  // 00763EC6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00763ECB pop esi
    return Ret(c);  // 00763ECC ret
}

// BroLvl_buchholz_LevelApi_AnimHandle (00763ED0): the level callback at +0x58: (a, hi, b, lo) the function at 0x763310 with (a, b, 0, hi << 16 + lo); returns what that returns (the same code as BroLvl_prologue_LevelApi_AnimHandle, 0x0041B9B0, of PROLOGUE)
void BroLvl_buchholz_LevelApi_AnimHandle(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00763ED0 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x10u);  // 00763ED4 mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 00763ED8 mov ecx, [esp+0x0C]
    c.eax = c.eax << 16u;  // 00763EDC shl eax, 0x10
    c.eax = c.eax + c.edx;  // 00763EDF add eax, edx
    c.edx = R32(c.esp + 0x4u);  // 00763EE1 mov edx, [esp+0x04]
    Push(c, c.eax);  // 00763EE5 push eax
    Push(c, 0x0u);  // 00763EE6 push 0x00
    Push(c, c.ecx);  // 00763EE8 push ecx
    Push(c, c.edx);  // 00763EE9 push edx
    CallAt(c, 0x00763310, 0x00763EEF);  // 00763EEA call 0x00763310
    c.esp = c.esp + 0x10u;  // 00763EEF add esp, 0x10
    return Ret(c);  // 00763EF2 ret
}

// BroLvl_buchholz_StartThread766C00 (007683B0): a thread of 0x766C00 on the level object's (0x922078) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_buchholz_StartThread766C00(X86Context& c) {
    c.eax = R32(0x922078u);  // 007683B0 mov eax, [0x00922078]
    if (c.eax != 0) {  // 007683B7 jz 0x007683BE
        c.eax = c.eax + 0x4u;  // 007683B9 add eax, 0x04
        goto loc_007683C0;  // 007683BC jmp 0x007683C0
    }
    c.eax = 0u;  // 007683BE xor eax, eax
loc_007683C0:
    c.eax = R32(c.eax);  // 007683C0 mov eax, [eax]
    Push(c, c.ecx);  // 007683C2 push ecx
    c.ecx = c.esp;  // 007683C3 mov ecx, esp
    Push(c, 0x766C00u);  // 007683C5 push 0x766C00
    Push(c, 0x0u);  // 007683CA push 0x00
    Push(c, 0x0u);  // 007683CC push 0x00
    Push(c, 0x0u);  // 007683CE push 0x00
    Push(c, 0x0u);  // 007683D0 push 0x00
    W32(c.ecx, c.eax);  // 007683D2 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x007683D9);  // 007683D4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 007683D9 add esp, 0x18
    return Ret(c);  // 007683DC ret
}

// BroLvl_buchholz_GetEntKey5E241A2A (0076DB50): (ent) the value of key 0x5E241A2A in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_buchholz_GetEntKey5E241A2A(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0076DB50 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0076DB54 push eax
    CallAt(c, 0x0011DB20, 0x0076DB5A);  // 0076DB55 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0076DB5A add esp, 0x04
    if (c.eax == 0) {  // 0076DB5F jnz 0x0076DB66
        c.eax = 0x922E94u;  // 0076DB61 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 0076DB66 push 0x5E241A2A
    c.ecx = c.eax;  // 0076DB6B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0076DB72);  // 0076DB6D call 0x0045CD50
    return Ret(c);  // 0076DB72 ret
}

// ScrField_5E241A2A_IsDefined_BUCHHOLZ (0076DB80): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x5E241A2A naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_targets_IsDefined_PROLOGUE, 0x00432D30, of PROLOGUE)
void ScrField_5E241A2A_IsDefined_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 0076DB80 sub esp, 0x0C
    Push(c, c.edi);  // 0076DB83 push edi
    c.edi = R32(c.esp + 0x14u);  // 0076DB84 mov edi, [esp+0x14]
    Push(c, c.edi);  // 0076DB88 push edi
    CallAt(c, R32(0x922214u), 0x0076DB8F);  // 0076DB89 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0076DB8F add esp, 0x04
    if (c.eax != 0) {  // 0076DB94 jz 0x0076DBA3
        Push(c, c.edi);  // 0076DB96 push edi
        CallAt(c, 0x0011DB20, 0x0076DB9C);  // 0076DB97 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0076DB9C add esp, 0x04
        if (c.eax != 0) goto loc_0076DBAD;  // 0076DBA1 jnz 0x0076DBAD
    }
    W8(c.esi, uint8_t(0x0u));  // 0076DBA3 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0076DBA6 mov eax, esi
    c.edi = Pop(c);  // 0076DBA8 pop edi
    c.esp = c.esp + 0xCu;  // 0076DBA9 add esp, 0x0C
    return Ret(c);  // 0076DBAC ret
loc_0076DBAD:
    Push(c, 0x5E241A2Au);  // 0076DBAD push 0x5E241A2A
    c.ecx = c.esp + 0x8u;  // 0076DBB2 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0076DBB6 push ecx
    c.ecx = c.eax;  // 0076DBB7 mov ecx, eax
    CallAt(c, 0x0045CD00, 0x0076DBBE);  // 0076DBB9 call 0x0045CD00
    c.edi = R32(c.eax + 0x4u);  // 0076DBBE mov edi, [eax+0x04]
    SetLow8(c.eax, (c.edi != 0) ? 1u : 0u);  // 0076DBC3 setnz al
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 0076DBC8 mov eax, [esp+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 0076DBCC setnz dl
    ua = c.eax;
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0076DBD1 mov byte ptr [esi], dl
    if (ua != 0) {  // 0076DBD3 jz 0x0076DBDE
        Push(c, c.eax);  // 0076DBD5 push eax
        CallAt(c, 0x002F5E10, 0x0076DBDB);  // 0076DBD6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076DBDB add esp, 0x04
    }
    c.eax = c.esi;  // 0076DBDE mov eax, esi
    c.edi = Pop(c);  // 0076DBE0 pop edi
    c.esp = c.esp + 0xCu;  // 0076DBE1 add esp, 0x0C
    return Ret(c);  // 0076DBE4 ret
}

// BroLvl_buchholz_GetEntKeyC5121AEE (0076DBF0): (ent) the value of key 0xC5121AEE in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_buchholz_GetEntKeyC5121AEE(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0076DBF0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0076DBF4 push eax
    CallAt(c, 0x0011DB20, 0x0076DBFA);  // 0076DBF5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0076DBFA add esp, 0x04
    if (c.eax == 0) {  // 0076DBFF jnz 0x0076DC06
        c.eax = 0x922E94u;  // 0076DC01 mov eax, 0x922E94
    }
    Push(c, 0xC5121AEEu);  // 0076DC06 push 0xC5121AEE
    c.ecx = c.eax;  // 0076DC0B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0076DC12);  // 0076DC0D call 0x0045CD50
    return Ret(c);  // 0076DC12 ret
}

// BroLvl_buchholz_GetEntKeyB527D7F6 (0076DC20): (ent) the value of key 0xB527D7F6 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x45CD50 (0x45CD50) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_buchholz_GetEntKeyB527D7F6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0076DC20 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0076DC24 push eax
    CallAt(c, 0x0011DB20, 0x0076DC2A);  // 0076DC25 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0076DC2A add esp, 0x04
    if (c.eax == 0) {  // 0076DC2F jnz 0x0076DC36
        c.eax = 0x922E94u;  // 0076DC31 mov eax, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 0076DC36 push 0xB527D7F6
    c.ecx = c.eax;  // 0076DC3B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0076DC42);  // 0076DC3D call 0x0045CD50
    return Ret(c);  // 0076DC42 ret
}

// ScrField_B527D7F6_IsDefined_BUCHHOLZ (0076DC50): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0xB527D7F6 naming a valid entity (0x922214), else 0; returns result (the same code as ScrField_tank_targets_IsDefined_PROLOGUE, 0x00432D30, of PROLOGUE)
void ScrField_B527D7F6_IsDefined_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 0076DC50 sub esp, 0x0C
    Push(c, c.edi);  // 0076DC53 push edi
    c.edi = R32(c.esp + 0x14u);  // 0076DC54 mov edi, [esp+0x14]
    Push(c, c.edi);  // 0076DC58 push edi
    CallAt(c, R32(0x922214u), 0x0076DC5F);  // 0076DC59 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0076DC5F add esp, 0x04
    if (c.eax != 0) {  // 0076DC64 jz 0x0076DC73
        Push(c, c.edi);  // 0076DC66 push edi
        CallAt(c, 0x0011DB20, 0x0076DC6C);  // 0076DC67 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0076DC6C add esp, 0x04
        if (c.eax != 0) goto loc_0076DC7D;  // 0076DC71 jnz 0x0076DC7D
    }
    W8(c.esi, uint8_t(0x0u));  // 0076DC73 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0076DC76 mov eax, esi
    c.edi = Pop(c);  // 0076DC78 pop edi
    c.esp = c.esp + 0xCu;  // 0076DC79 add esp, 0x0C
    return Ret(c);  // 0076DC7C ret
loc_0076DC7D:
    Push(c, 0xB527D7F6u);  // 0076DC7D push 0xB527D7F6
    c.ecx = c.esp + 0x8u;  // 0076DC82 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0076DC86 push ecx
    c.ecx = c.eax;  // 0076DC87 mov ecx, eax
    CallAt(c, 0x0045CD00, 0x0076DC8E);  // 0076DC89 call 0x0045CD00
    c.edi = R32(c.eax + 0x4u);  // 0076DC8E mov edi, [eax+0x04]
    SetLow8(c.eax, (c.edi != 0) ? 1u : 0u);  // 0076DC93 setnz al
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 0076DC98 mov eax, [esp+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 0076DC9C setnz dl
    ua = c.eax;
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0076DCA1 mov byte ptr [esi], dl
    if (ua != 0) {  // 0076DCA3 jz 0x0076DCAE
        Push(c, c.eax);  // 0076DCA5 push eax
        CallAt(c, 0x002F5E10, 0x0076DCAB);  // 0076DCA6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076DCAB add esp, 0x04
    }
    c.eax = c.esi;  // 0076DCAE mov eax, esi
    c.edi = Pop(c);  // 0076DCB0 pop edi
    c.esp = c.esp + 0xCu;  // 0076DCB1 add esp, 0x0C
    return Ret(c);  // 0076DCB4 ret
}

// BroLvl_buchholz_GetEntKeyCBA2ABE2 (00777240): (ent) the value of key 0xCBA2ABE2 in the entity's script object (ScrCall_GScr_GetEntScriptObject; the empty table 0x922E94 when it has none), read by 0x4E9B30 (0x4E9B30) (the same code as BroLvl_prologue_GetEntKey555635D6, 0x00422AF0, of PROLOGUE)
void BroLvl_buchholz_GetEntKeyCBA2ABE2(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00777240 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00777244 push eax
    CallAt(c, 0x0011DB20, 0x0077724A);  // 00777245 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0077724A add esp, 0x04
    if (c.eax == 0) {  // 0077724F jnz 0x00777256
        c.eax = 0x922E94u;  // 00777251 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00777256 push 0xCBA2ABE2
    c.ecx = c.eax;  // 0077725B mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00777262);  // 0077725D call 0x004E9B30
    return Ret(c);  // 00777262 ret
}

// BroLvl_buchholz_StartThread77A7A0 (0077AB10): a thread of 0x77A7A0 on the level object's (0x922078) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_buchholz_StartThread77A7A0(X86Context& c) {
    c.eax = R32(0x922078u);  // 0077AB10 mov eax, [0x00922078]
    if (c.eax != 0) {  // 0077AB17 jz 0x0077AB1E
        c.eax = c.eax + 0x4u;  // 0077AB19 add eax, 0x04
        goto loc_0077AB20;  // 0077AB1C jmp 0x0077AB20
    }
    c.eax = 0u;  // 0077AB1E xor eax, eax
loc_0077AB20:
    c.eax = R32(c.eax);  // 0077AB20 mov eax, [eax]
    Push(c, c.ecx);  // 0077AB22 push ecx
    c.ecx = c.esp;  // 0077AB23 mov ecx, esp
    Push(c, 0x77A7A0u);  // 0077AB25 push 0x77A7A0
    Push(c, 0x0u);  // 0077AB2A push 0x00
    Push(c, 0x0u);  // 0077AB2C push 0x00
    Push(c, 0x0u);  // 0077AB2E push 0x00
    Push(c, 0x0u);  // 0077AB30 push 0x00
    W32(c.ecx, c.eax);  // 0077AB32 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0077AB39);  // 0077AB34 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0077AB39 add esp, 0x18
    return Ret(c);  // 0077AB3C ret
}

// BroLvl_buchholz_SetVarAccessors (0077E870): (table) the level variable accessors put in the table's slots +0x14 to +0x50 (0x78EDA0 to 0x78F2F0) (the same code as BroLvl_prologue_SetVarAccessors, 0x004533D0, of PROLOGUE)
void BroLvl_buchholz_SetVarAccessors(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0077E870 mov eax, [esp+0x04]
    W32(c.eax + 0x14u, 0x78EDA0u);  // 0077E874 mov dword ptr [eax+0x14], 0x78EDA0
    W32(c.eax + 0x18u, 0x78EE60u);  // 0077E87B mov dword ptr [eax+0x18], 0x78EE60
    W32(c.eax + 0x1Cu, 0x78EF00u);  // 0077E882 mov dword ptr [eax+0x1C], 0x78EF00
    W32(c.eax + 0x20u, 0x78EF40u);  // 0077E889 mov dword ptr [eax+0x20], 0x78EF40
    W32(c.eax + 0x24u, 0x78EF70u);  // 0077E890 mov dword ptr [eax+0x24], 0x78EF70
    W32(c.eax + 0x28u, 0x78EFC0u);  // 0077E897 mov dword ptr [eax+0x28], 0x78EFC0
    W32(c.eax + 0x2Cu, 0x78EFF0u);  // 0077E89E mov dword ptr [eax+0x2C], 0x78EFF0
    W32(c.eax + 0x30u, 0x78F030u);  // 0077E8A5 mov dword ptr [eax+0x30], 0x78F030
    W32(c.eax + 0x34u, 0x78F060u);  // 0077E8AC mov dword ptr [eax+0x34], 0x78F060
    W32(c.eax + 0x38u, 0x78F120u);  // 0077E8B3 mov dword ptr [eax+0x38], 0x78F120
    W32(c.eax + 0x3Cu, 0x78F1C0u);  // 0077E8BA mov dword ptr [eax+0x3C], 0x78F1C0
    W32(c.eax + 0x40u, 0x78F200u);  // 0077E8C1 mov dword ptr [eax+0x40], 0x78F200
    W32(c.eax + 0x44u, 0x78F230u);  // 0077E8C8 mov dword ptr [eax+0x44], 0x78F230
    W32(c.eax + 0x48u, 0x78F280u);  // 0077E8CF mov dword ptr [eax+0x48], 0x78F280
    W32(c.eax + 0x4Cu, 0x78F2B0u);  // 0077E8D6 mov dword ptr [eax+0x4C], 0x78F2B0
    W32(c.eax + 0x50u, 0x78F2F0u);  // 0077E8DD mov dword ptr [eax+0x50], 0x78F2F0
    return Ret(c);  // 0077E8E4 ret
}

// BroLvl_buchholz_Shutdown (0077F650): the objects at 0x922080 and 0x922084, when there are any, deleted (their deleting destructor, flag 1); the words 0x922078, 0x92207C, 0x922080, 0x922084, 0x922EE0, 0x922EE4, 0x922EF8 and 0x922EFC cleared; the twelve static hash maps destroyed (the section's StaticHashMap_..._CreateOrDestroy_BUCHHOLZ functions with 1) (the same code as BroLvl_oran_Shutdown, 0x004A6E10, of ORAN)
void BroLvl_buchholz_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x922080u);  // 0077F650 mov ecx, [0x00922080]
    Push(c, c.esi);  // 0077F656 push esi
    c.esi = 0u;  // 0077F657 xor esi, esi
    if (c.ecx != c.esi) {  // 0077F65B jz 0x0077F663
        c.eax = R32(c.ecx);  // 0077F65D mov eax, [ecx]
        Push(c, 0x1u);  // 0077F65F push 0x01
        CallAt(c, R32(c.eax), 0x0077F663);  // 0077F661 call [eax]
    }
    c.ecx = R32(0x922084u);  // 0077F663 mov ecx, [0x00922084]
    ua = c.ecx; ub = c.esi;
    W32(0x922080u, c.esi);  // 0077F66B mov [0x00922080], esi
    W32(0x922078u, c.esi);  // 0077F671 mov [0x00922078], esi
    W32(0x922EF8u, c.esi);  // 0077F677 mov [0x00922EF8], esi
    W32(0x922EE0u, c.esi);  // 0077F67D mov [0x00922EE0], esi
    if (ua != ub) {  // 0077F683 jz 0x0077F68B
        c.edx = R32(c.ecx);  // 0077F685 mov edx, [ecx]
        Push(c, 0x1u);  // 0077F687 push 0x01
        CallAt(c, R32(c.edx), 0x0077F68B);  // 0077F689 call [edx]
    }
    Push(c, 0x1u);  // 0077F68B push 0x01
    W32(0x922084u, c.esi);  // 0077F68D mov [0x00922084], esi
    W32(0x92207Cu, c.esi);  // 0077F693 mov [0x0092207C], esi
    W32(0x922EFCu, c.esi);  // 0077F699 mov [0x00922EFC], esi
    W32(0x922EE4u, c.esi);  // 0077F69F mov [0x00922EE4], esi
    CallAt(c, 0x0078E740, 0x0077F6AA);  // 0077F6A5 call 0x0078E740
    Push(c, 0x1u);  // 0077F6AA push 0x01
    CallAt(c, 0x0078F320, 0x0077F6B1);  // 0077F6AC call 0x0078F320
    Push(c, 0x1u);  // 0077F6B1 push 0x01
    CallAt(c, 0x0078F3D0, 0x0077F6B8);  // 0077F6B3 call 0x0078F3D0
    Push(c, 0x1u);  // 0077F6B8 push 0x01
    CallAt(c, 0x0078E7F0, 0x0077F6BF);  // 0077F6BA call 0x0078E7F0
    Push(c, 0x1u);  // 0077F6BF push 0x01
    CallAt(c, 0x0078E8A0, 0x0077F6C6);  // 0077F6C1 call 0x0078E8A0
    Push(c, 0x1u);  // 0077F6C6 push 0x01
    CallAt(c, 0x0078E950, 0x0077F6CD);  // 0077F6C8 call 0x0078E950
    Push(c, 0x1u);  // 0077F6CD push 0x01
    CallAt(c, 0x0078EA00, 0x0077F6D4);  // 0077F6CF call 0x0078EA00
    Push(c, 0x1u);  // 0077F6D4 push 0x01
    CallAt(c, 0x0078F480, 0x0077F6DB);  // 0077F6D6 call 0x0078F480
    Push(c, 0x1u);  // 0077F6DB push 0x01
    CallAt(c, 0x0078EAB0, 0x0077F6E2);  // 0077F6DD call 0x0078EAB0
    Push(c, 0x1u);  // 0077F6E2 push 0x01
    CallAt(c, 0x0078F530, 0x0077F6E9);  // 0077F6E4 call 0x0078F530
    Push(c, 0x1u);  // 0077F6E9 push 0x01
    CallAt(c, 0x0078EB60, 0x0077F6F0);  // 0077F6EB call 0x0078EB60
    Push(c, 0x1u);  // 0077F6F0 push 0x01
    CallAt(c, 0x0078EC10, 0x0077F6F7);  // 0077F6F2 call 0x0078EC10
    c.esp = c.esp + 0x30u;  // 0077F6F7 add esp, 0x30
    c.esi = Pop(c);  // 0077F6FA pop esi
    return Ret(c);  // 0077F6FB ret
}

// BroLvl_buchholz_StartThread77EC30 (0077FC90): a thread of 0x77EC30 on the level object's (0x922078) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_buchholz_StartThread77EC30(X86Context& c) {
    c.eax = R32(0x922078u);  // 0077FC90 mov eax, [0x00922078]
    if (c.eax != 0) {  // 0077FC97 jz 0x0077FC9E
        c.eax = c.eax + 0x4u;  // 0077FC99 add eax, 0x04
        goto loc_0077FCA0;  // 0077FC9C jmp 0x0077FCA0
    }
    c.eax = 0u;  // 0077FC9E xor eax, eax
loc_0077FCA0:
    c.eax = R32(c.eax);  // 0077FCA0 mov eax, [eax]
    Push(c, c.ecx);  // 0077FCA2 push ecx
    c.ecx = c.esp;  // 0077FCA3 mov ecx, esp
    Push(c, 0x77EC30u);  // 0077FCA5 push 0x77EC30
    Push(c, 0x0u);  // 0077FCAA push 0x00
    Push(c, 0x0u);  // 0077FCAC push 0x00
    Push(c, 0x0u);  // 0077FCAE push 0x00
    Push(c, 0x0u);  // 0077FCB0 push 0x00
    W32(c.ecx, c.eax);  // 0077FCB2 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0077FCB9);  // 0077FCB4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0077FCB9 add esp, 0x18
    return Ret(c);  // 0077FCBC ret
}

// BroLvl_buchholz_StartThread77EE20 (0077FE60): a thread of 0x77EE20 on the level object's (0x922078) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_buchholz_StartThread77EE20(X86Context& c) {
    c.eax = R32(0x922078u);  // 0077FE60 mov eax, [0x00922078]
    if (c.eax != 0) {  // 0077FE67 jz 0x0077FE6E
        c.eax = c.eax + 0x4u;  // 0077FE69 add eax, 0x04
        goto loc_0077FE70;  // 0077FE6C jmp 0x0077FE70
    }
    c.eax = 0u;  // 0077FE6E xor eax, eax
loc_0077FE70:
    c.eax = R32(c.eax);  // 0077FE70 mov eax, [eax]
    Push(c, c.ecx);  // 0077FE72 push ecx
    c.ecx = c.esp;  // 0077FE73 mov ecx, esp
    Push(c, 0x77EE20u);  // 0077FE75 push 0x77EE20
    Push(c, 0x0u);  // 0077FE7A push 0x00
    Push(c, 0x0u);  // 0077FE7C push 0x00
    Push(c, 0x0u);  // 0077FE7E push 0x00
    Push(c, 0x0u);  // 0077FE80 push 0x00
    W32(c.ecx, c.eax);  // 0077FE82 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0077FE89);  // 0077FE84 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0077FE89 add esp, 0x18
    return Ret(c);  // 0077FE8C ret
}

// BroLvl_buchholz_StartThread77F340 (00780D30): a thread of 0x77F340 on the level object's (0x922078) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_buchholz_StartThread77F340(X86Context& c) {
    c.eax = R32(0x922078u);  // 00780D30 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00780D37 jz 0x00780D3E
        c.eax = c.eax + 0x4u;  // 00780D39 add eax, 0x04
        goto loc_00780D40;  // 00780D3C jmp 0x00780D40
    }
    c.eax = 0u;  // 00780D3E xor eax, eax
loc_00780D40:
    c.eax = R32(c.eax);  // 00780D40 mov eax, [eax]
    Push(c, c.ecx);  // 00780D42 push ecx
    c.ecx = c.esp;  // 00780D43 mov ecx, esp
    Push(c, 0x77F340u);  // 00780D45 push 0x77F340
    Push(c, 0x0u);  // 00780D4A push 0x00
    Push(c, 0x0u);  // 00780D4C push 0x00
    Push(c, 0x0u);  // 00780D4E push 0x00
    Push(c, 0x0u);  // 00780D50 push 0x00
    W32(c.ecx, c.eax);  // 00780D52 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00780D59);  // 00780D54 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00780D59 add esp, 0x18
    return Ret(c);  // 00780D5C ret
}

// BroLvl_buchholz_StartThread77FCF0 (00781680): a thread of 0x77FCF0 on the level object's (0x922078) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_buchholz_StartThread77FCF0(X86Context& c) {
    c.eax = R32(0x922078u);  // 00781680 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00781687 jz 0x0078168E
        c.eax = c.eax + 0x4u;  // 00781689 add eax, 0x04
        goto loc_00781690;  // 0078168C jmp 0x00781690
    }
    c.eax = 0u;  // 0078168E xor eax, eax
loc_00781690:
    c.eax = R32(c.eax);  // 00781690 mov eax, [eax]
    Push(c, c.ecx);  // 00781692 push ecx
    c.ecx = c.esp;  // 00781693 mov ecx, esp
    Push(c, 0x77FCF0u);  // 00781695 push 0x77FCF0
    Push(c, 0x0u);  // 0078169A push 0x00
    Push(c, 0x0u);  // 0078169C push 0x00
    Push(c, 0x0u);  // 0078169E push 0x00
    Push(c, 0x0u);  // 007816A0 push 0x00
    W32(c.ecx, c.eax);  // 007816A2 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x007816A9);  // 007816A4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 007816A9 add esp, 0x18
    return Ret(c);  // 007816AC ret
}

// BroLvl_buchholz_StartThread7801A0 (007824B0): a thread of 0x7801A0 on the level object's (0x922078) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_buchholz_StartThread7801A0(X86Context& c) {
    c.eax = R32(0x922078u);  // 007824B0 mov eax, [0x00922078]
    if (c.eax != 0) {  // 007824B7 jz 0x007824BE
        c.eax = c.eax + 0x4u;  // 007824B9 add eax, 0x04
        goto loc_007824C0;  // 007824BC jmp 0x007824C0
    }
    c.eax = 0u;  // 007824BE xor eax, eax
loc_007824C0:
    c.eax = R32(c.eax);  // 007824C0 mov eax, [eax]
    Push(c, c.ecx);  // 007824C2 push ecx
    c.ecx = c.esp;  // 007824C3 mov ecx, esp
    Push(c, 0x7801A0u);  // 007824C5 push 0x7801A0
    Push(c, 0x0u);  // 007824CA push 0x00
    Push(c, 0x0u);  // 007824CC push 0x00
    Push(c, 0x0u);  // 007824CE push 0x00
    Push(c, 0x0u);  // 007824D0 push 0x00
    W32(c.ecx, c.eax);  // 007824D2 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x007824D9);  // 007824D4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 007824D9 add esp, 0x18
    return Ret(c);  // 007824DC ret
}

// BroLvl_buchholz_StartThread781C10 (007831E0): a thread of 0x781C10 on the level object's (0x922078) entity (+4) (Scr_AddThreadImport) (the same code as BroLvl_oran_StartThread48F5B0, 0x00491330, of ORAN)
void BroLvl_buchholz_StartThread781C10(X86Context& c) {
    c.eax = R32(0x922078u);  // 007831E0 mov eax, [0x00922078]
    if (c.eax != 0) {  // 007831E7 jz 0x007831EE
        c.eax = c.eax + 0x4u;  // 007831E9 add eax, 0x04
        goto loc_007831F0;  // 007831EC jmp 0x007831F0
    }
    c.eax = 0u;  // 007831EE xor eax, eax
loc_007831F0:
    c.eax = R32(c.eax);  // 007831F0 mov eax, [eax]
    Push(c, c.ecx);  // 007831F2 push ecx
    c.ecx = c.esp;  // 007831F3 mov ecx, esp
    Push(c, 0x781C10u);  // 007831F5 push 0x781C10
    Push(c, 0x0u);  // 007831FA push 0x00
    Push(c, 0x0u);  // 007831FC push 0x00
    Push(c, 0x0u);  // 007831FE push 0x00
    Push(c, 0x0u);  // 00783200 push 0x00
    W32(c.ecx, c.eax);  // 00783202 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00783209);  // 00783204 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00783209 add esp, 0x18
    return Ret(c);  // 0078320C ret
}

// std_fill_u32_BUCHHOLZ (0078A400): (first, last, value*) each word from first up to last set to *value; returns last (the same code as std_fill_u32_PROLOGUE, 0x00458F40, of PROLOGUE)
void std_fill_u32_BUCHHOLZ(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0078A400 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 0078A404 mov ecx, [esp+0x08]
    if (c.eax == c.ecx) goto loc_0078A41D;  // 0078A40A jz 0x0078A41D
    c.edx = R32(c.esp + 0xCu);  // 0078A40C mov edx, [esp+0x0C]
    Push(c, c.esi);  // 0078A410 push esi
loc_0078A411:
    c.esi = R32(c.edx);  // 0078A411 mov esi, [edx]
    W32(c.eax, c.esi);  // 0078A413 mov [eax], esi
    c.eax = c.eax + 0x4u;  // 0078A415 add eax, 0x04
    if (c.eax != c.ecx) goto loc_0078A411;  // 0078A41A jnz 0x0078A411
    c.esi = Pop(c);  // 0078A41C pop esi
loc_0078A41D:
    return Ret(c);  // 0078A41D ret
}

// AeThreadFunctor4_ent_i_f_f_Invoke_BUCHHOLZ (0078A690): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor4_ent_i_f_f_Invoke, 0x00459C60, of PROLOGUE)
void AeThreadFunctor4_ent_i_f_f_Invoke_BUCHHOLZ(X86Context& c) {
    c.eax = R32(c.ecx + 0x14u);  // 0078A690 mov eax, [ecx+0x14]
    c.edx = R32(c.ecx + 0x10u);  // 0078A693 mov edx, [ecx+0x10]
    Push(c, c.eax);  // 0078A696 push eax
    c.eax = R32(c.ecx + 0xCu);  // 0078A697 mov eax, [ecx+0x0C]
    Push(c, c.edx);  // 0078A69A push edx
    c.edx = R32(c.ecx + 0x8u);  // 0078A69B mov edx, [ecx+0x08]
    Push(c, c.eax);  // 0078A69E push eax
    Push(c, c.ecx);  // 0078A69F push ecx
    c.eax = c.esp;  // 0078A6A0 mov eax, esp
    W32(c.eax, c.edx);  // 0078A6A2 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0078A6A7);  // 0078A6A4 call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 0078A6A7 add esp, 0x10
    return Ret(c);  // 0078A6AA ret
}

// AeThreadFunctor5_ent_ent_f_f_f_Invoke_BUCHHOLZ (0078A6E0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor5_ent_ent_f_f_f_Invoke, 0x0045A210, of PROLOGUE)
void AeThreadFunctor5_ent_ent_f_f_f_Invoke_BUCHHOLZ(X86Context& c) {
    c.eax = R32(c.ecx + 0x18u);  // 0078A6E0 mov eax, [ecx+0x18]
    c.edx = R32(c.ecx + 0x14u);  // 0078A6E3 mov edx, [ecx+0x14]
    Push(c, c.eax);  // 0078A6E6 push eax
    c.eax = R32(c.ecx + 0x10u);  // 0078A6E7 mov eax, [ecx+0x10]
    Push(c, c.edx);  // 0078A6EA push edx
    c.edx = R32(c.ecx + 0xCu);  // 0078A6EB mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0078A6EE push eax
    Push(c, c.ecx);  // 0078A6EF push ecx
    c.eax = c.esp;  // 0078A6F0 mov eax, esp
    W32(c.eax, c.edx);  // 0078A6F2 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0078A6F4 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0078A6F7 push ecx
    c.eax = c.esp;  // 0078A6F8 mov eax, esp
    W32(c.eax, c.edx);  // 0078A6FA mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0078A6FF);  // 0078A6FC call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 0078A6FF add esp, 0x14
    return Ret(c);  // 0078A702 ret
}

// AeThreadFunctor4_ent_i_i_b_Invoke_BUCHHOLZ (0078A7F0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor4_ent_i_i_b_Invoke, 0x00459420, of PROLOGUE)
void AeThreadFunctor4_ent_i_i_b_Invoke_BUCHHOLZ(X86Context& c) {
    c.edx = R32(c.ecx + 0x10u);  // 0078A7F0 mov edx, [ecx+0x10]
    c.eax = 0u;  // 0078A7F3 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x14u)));  // 0078A7F5 mov al, byte ptr [ecx+0x14]
    Push(c, c.eax);  // 0078A7F8 push eax
    c.eax = R32(c.ecx + 0xCu);  // 0078A7F9 mov eax, [ecx+0x0C]
    Push(c, c.edx);  // 0078A7FC push edx
    c.edx = R32(c.ecx + 0x8u);  // 0078A7FD mov edx, [ecx+0x08]
    Push(c, c.eax);  // 0078A800 push eax
    Push(c, c.ecx);  // 0078A801 push ecx
    c.eax = c.esp;  // 0078A802 mov eax, esp
    W32(c.eax, c.edx);  // 0078A804 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0078A809);  // 0078A806 call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 0078A809 add esp, 0x10
    return Ret(c);  // 0078A80C ret
}

// Scr_StartThread_ent_str_str_f_f_b_BUCHHOLZ (0078A840): (ent, body, arguments...) a thread functor (vtable 0x820554, built by 0x78A420) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_str_f_f_b_PROLOGUE, 0x0045A720, of PROLOGUE)
void Scr_StartThread_ent_str_str_f_f_b_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0078A840 push 0xFFFFFFFF
    Push(c, 0x36962Bu);  // 0078A842 push 0x36962B
    c.eax = R32(c.fs_base);  // 0078A847 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078A84D push eax
    W32(c.fs_base, c.esp);  // 0078A84E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078A855 push ecx
    Push(c, 0x20u);  // 0078A856 push 0x20
    CallAt(c, R32(0x922928u), 0x0078A85E);  // 0078A858 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0078A85E add esp, 0x04
    W32(c.esp, c.eax);  // 0078A861 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0078A866 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0078A86E jz 0x0078A89C
        c.ecx = R32(c.esp + 0x3Cu);  // 0078A870 mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x38u);  // 0078A874 mov edx, [esp+0x38]
        Push(c, c.ecx);  // 0078A878 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0078A879 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 0078A87D push edx
        c.edx = R32(c.esp + 0x38u);  // 0078A87E mov edx, [esp+0x38]
        Push(c, c.ecx);  // 0078A882 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0078A883 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 0078A887 push edx
        Push(c, c.ecx);  // 0078A888 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0078A889 mov ecx, [esp+0x38]
        c.edx = c.esp + 0x3Cu;  // 0078A88D lea edx, [esp+0x3C]
        Push(c, c.edx);  // 0078A891 push edx
        Push(c, c.ecx);  // 0078A892 push ecx
        c.ecx = c.eax;  // 0078A893 mov ecx, eax
        CallAt(c, 0x0078A420, 0x0078A89A);  // 0078A895 call 0x0078A420
        goto loc_0078A89E;  // 0078A89A jmp 0x0078A89E
    }
    c.eax = 0u;  // 0078A89C xor eax, eax
loc_0078A89E:
    c.edx = R32(c.esp + 0x14u);  // 0078A89E mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0078A8A2 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0078A8A6 push edx
    c.edx = R32(c.esp + 0x20u);  // 0078A8A7 mov edx, [esp+0x20]
    Push(c, c.eax);  // 0078A8AB push eax
    c.eax = R32(c.esp + 0x30u);  // 0078A8AC mov eax, [esp+0x30]
    Push(c, c.eax);  // 0078A8B0 push eax
    c.eax = R32(c.esp + 0x24u);  // 0078A8B1 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0078A8B5 push ecx
    Push(c, c.edx);  // 0078A8B6 push edx
    Push(c, c.eax);  // 0078A8B7 push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0078A8B8 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0078A8C6);  // 0078A8C0 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0078A8C6 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0078A8CA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0078A8D1 add esp, 0x28
    return Ret(c);  // 0078A8D4 ret
}

// Scr_StartThread_ent_str_str_f_f_b_BUCHHOLZ_78A8E0 (0078A8E0): (ent, body, arguments...) a thread functor (vtable 0x82056C, built by 0x78A580) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_str_f_f_b_PROLOGUE, 0x0045A720, of PROLOGUE)
void Scr_StartThread_ent_str_str_f_f_b_BUCHHOLZ_78A8E0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0078A8E0 push 0xFFFFFFFF
    Push(c, 0x36962Bu);  // 0078A8E2 push 0x36962B
    c.eax = R32(c.fs_base);  // 0078A8E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078A8ED push eax
    W32(c.fs_base, c.esp);  // 0078A8EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078A8F5 push ecx
    Push(c, 0x20u);  // 0078A8F6 push 0x20
    CallAt(c, R32(0x922928u), 0x0078A8FE);  // 0078A8F8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0078A8FE add esp, 0x04
    W32(c.esp, c.eax);  // 0078A901 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0078A906 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0078A90E jz 0x0078A93C
        c.ecx = R32(c.esp + 0x3Cu);  // 0078A910 mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x38u);  // 0078A914 mov edx, [esp+0x38]
        Push(c, c.ecx);  // 0078A918 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0078A919 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 0078A91D push edx
        c.edx = R32(c.esp + 0x38u);  // 0078A91E mov edx, [esp+0x38]
        Push(c, c.ecx);  // 0078A922 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0078A923 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 0078A927 push edx
        Push(c, c.ecx);  // 0078A928 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0078A929 mov ecx, [esp+0x38]
        c.edx = c.esp + 0x3Cu;  // 0078A92D lea edx, [esp+0x3C]
        Push(c, c.edx);  // 0078A931 push edx
        Push(c, c.ecx);  // 0078A932 push ecx
        c.ecx = c.eax;  // 0078A933 mov ecx, eax
        CallAt(c, 0x0078A580, 0x0078A93A);  // 0078A935 call 0x0078A580
        goto loc_0078A93E;  // 0078A93A jmp 0x0078A93E
    }
    c.eax = 0u;  // 0078A93C xor eax, eax
loc_0078A93E:
    c.edx = R32(c.esp + 0x14u);  // 0078A93E mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0078A942 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0078A946 push edx
    c.edx = R32(c.esp + 0x20u);  // 0078A947 mov edx, [esp+0x20]
    Push(c, c.eax);  // 0078A94B push eax
    c.eax = R32(c.esp + 0x30u);  // 0078A94C mov eax, [esp+0x30]
    Push(c, c.eax);  // 0078A950 push eax
    c.eax = R32(c.esp + 0x24u);  // 0078A951 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0078A955 push ecx
    Push(c, c.edx);  // 0078A956 push edx
    Push(c, c.eax);  // 0078A957 push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0078A958 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0078A966);  // 0078A960 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0078A966 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0078A96A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0078A971 add esp, 0x28
    return Ret(c);  // 0078A974 ret
}

// Scr_StartThread_ent_i_i_b_BUCHHOLZ (0078AA40): (ent, body, arguments...) a thread functor (vtable 0x82059C) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_i_i_b_PROLOGUE, 0x0045ABB0, of PROLOGUE)
void Scr_StartThread_ent_i_i_b_BUCHHOLZ(X86Context& c) {
    Push(c, 0x18u);  // 0078AA40 push 0x18
    CallAt(c, R32(0x922928u), 0x0078AA48);  // 0078AA42 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0078AA48 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0078AA4C add esp, 0x04
    if (c.eax != 0) {  // 0078AA51 jz 0x0078AA80
        c.edx = R32(c.esp + 0x14u);  // 0078AA53 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0078AA57 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0078AA5A mov edx, [esp+0x1C]
        W32(c.eax, 0x82059Cu);  // 0078AA5E mov dword ptr [eax], 0x82059C
        W32(c.eax + 0x8u, c.ecx);  // 0078AA64 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0078AA67 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0078AA69 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0078AA6C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0078AA70 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0078AA72 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0078AA75 mov edx, [esp+0x24]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 0078AA79 mov dl, byte ptr [edx]
        W8(c.eax + 0x14u, uint8_t((c.edx & 0xFF)));  // 0078AA7B mov byte ptr [eax+0x14], dl
        goto loc_0078AA82;  // 0078AA7E jmp 0x0078AA82
    }
    c.eax = 0u;  // 0078AA80 xor eax, eax
loc_0078AA82:
    c.edx = R32(c.esp + 0x4u);  // 0078AA82 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0078AA86 push edx
    c.edx = R32(c.esp + 0xCu);  // 0078AA87 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0078AA8B push eax
    c.eax = R32(c.esp + 0x18u);  // 0078AA8C mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0078AA90 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0078AA91 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0078AA95 push eax
    Push(c, c.ecx);  // 0078AA96 push ecx
    Push(c, c.edx);  // 0078AA97 push edx
    CallAt(c, R32(0x92216Cu), 0x0078AA9E);  // 0078AA98 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0078AA9E add esp, 0x18
    return Ret(c);  // 0078AAA1 ret
}

// Scr_StartThread_ent_i_f_i_i_BUCHHOLZ (0078AAB0): (ent, body, arguments...) a thread functor (vtable 0x8205A8) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_i_f_i_i_PROLOGUE, 0x0045A5B0, of PROLOGUE)
void Scr_StartThread_ent_i_f_i_i_BUCHHOLZ(X86Context& c) {
    Push(c, 0x1Cu);  // 0078AAB0 push 0x1C
    CallAt(c, R32(0x922928u), 0x0078AAB8);  // 0078AAB2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0078AAB8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0078AABC add esp, 0x04
    if (c.eax != 0) {  // 0078AAC1 jz 0x0078AAF9
        c.edx = R32(c.esp + 0x14u);  // 0078AAC3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0078AAC7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0078AACA mov edx, [esp+0x1C]
        W32(c.eax, 0x8205A8u);  // 0078AACE mov dword ptr [eax], 0x8205A8
        W32(c.eax + 0x8u, c.ecx);  // 0078AAD4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0078AAD7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0078AAD9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0078AADC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0078AAE0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0078AAE2 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0078AAE5 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0078AAE9 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0078AAEB mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 0078AAEE mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0078AAF2 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0078AAF4 mov [eax+0x18], edx
        goto loc_0078AAFB;  // 0078AAF7 jmp 0x0078AAFB
    }
    c.eax = 0u;  // 0078AAF9 xor eax, eax
loc_0078AAFB:
    c.edx = R32(c.esp + 0x4u);  // 0078AAFB mov edx, [esp+0x04]
    Push(c, c.edx);  // 0078AAFF push edx
    c.edx = R32(c.esp + 0xCu);  // 0078AB00 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0078AB04 push eax
    c.eax = R32(c.esp + 0x18u);  // 0078AB05 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0078AB09 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0078AB0A mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0078AB0E push eax
    Push(c, c.ecx);  // 0078AB0F push ecx
    Push(c, c.edx);  // 0078AB10 push edx
    CallAt(c, R32(0x92216Cu), 0x0078AB17);  // 0078AB11 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0078AB17 add esp, 0x18
    return Ret(c);  // 0078AB1A ret
}

// Scr_StartThread_ent_ent_hash_str_ent_ent_b_BUCHHOLZ (0078AB20): (ent, body, arguments...) a thread functor (vtable 0x8205B4, built by 0x78A710) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_ent_hash_str_ent_ent_b_PROLOGUE, 0x0045AA30, of PROLOGUE)
void Scr_StartThread_ent_ent_hash_str_ent_ent_b_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0078AB20 push 0xFFFFFFFF
    Push(c, 0x36962Bu);  // 0078AB22 push 0x36962B
    c.eax = R32(c.fs_base);  // 0078AB27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078AB2D push eax
    W32(c.fs_base, c.esp);  // 0078AB2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078AB35 push ecx
    Push(c, 0x24u);  // 0078AB36 push 0x24
    CallAt(c, R32(0x922928u), 0x0078AB3E);  // 0078AB38 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0078AB3E add esp, 0x04
    W32(c.esp, c.eax);  // 0078AB41 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0078AB46 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0078AB4E jz 0x0078AB81
        c.ecx = R32(c.esp + 0x40u);  // 0078AB50 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x3Cu);  // 0078AB54 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0078AB58 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 0078AB59 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 0078AB5D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0078AB5E mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0078AB62 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 0078AB63 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 0078AB67 push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0078AB68 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0078AB6C push ecx
        Push(c, c.edx);  // 0078AB6D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0078AB6E mov edx, [esp+0x3C]
        c.ecx = c.esp + 0x40u;  // 0078AB72 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 0078AB76 push ecx
        Push(c, c.edx);  // 0078AB77 push edx
        c.ecx = c.eax;  // 0078AB78 mov ecx, eax
        CallAt(c, 0x0078A710, 0x0078AB7F);  // 0078AB7A call 0x0078A710
        goto loc_0078AB83;  // 0078AB7F jmp 0x0078AB83
    }
    c.eax = 0u;  // 0078AB81 xor eax, eax
loc_0078AB83:
    c.ecx = R32(c.esp + 0x14u);  // 0078AB83 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0078AB87 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0078AB8B push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0078AB8C mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0078AB90 push eax
    c.eax = R32(c.esp + 0x28u);  // 0078AB91 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0078AB95 push edx
    c.edx = R32(c.esp + 0x24u);  // 0078AB96 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0078AB9A push eax
    Push(c, c.ecx);  // 0078AB9B push ecx
    Push(c, c.edx);  // 0078AB9C push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0078AB9D mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0078ABAB);  // 0078ABA5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0078ABAB mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0078ABAF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0078ABB6 add esp, 0x28
    return Ret(c);  // 0078ABB9 ret
}

// std_copy_backward_u32_BUCHHOLZ (0078ABC0): (first, last, dest_end) the words of first..last copied backwards to end at dest_end; returns the destination's start (the same code as std_copy_backward_u32_PROLOGUE, 0x0045BCA0, of PROLOGUE)
void std_copy_backward_u32_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 0078ABC0 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0078ABC4 mov edx, [esp+0x04]
    ua = c.edx; ub = c.ecx;
    c.eax = R32(c.esp + 0xCu);  // 0078ABCA mov eax, [esp+0x0C]
    if (ua == ub) goto loc_0078ABE1;  // 0078ABCE jz 0x0078ABE1
    Push(c, c.esi);  // 0078ABD0 push esi
loc_0078ABD1:
    c.esi = R32(c.ecx - 0x4u);  // 0078ABD1 mov esi, [ecx-0x04]
    c.ecx = c.ecx - 0x4u;  // 0078ABD4 sub ecx, 0x04
    c.eax = c.eax - 0x4u;  // 0078ABD7 sub eax, 0x04
    ua = c.ecx; ub = c.edx;
    W32(c.eax, c.esi);  // 0078ABDC mov [eax], esi
    if (ua != ub) goto loc_0078ABD1;  // 0078ABDE jnz 0x0078ABD1
    c.esi = Pop(c);  // 0078ABE0 pop esi
loc_0078ABE1:
    return Ret(c);  // 0078ABE1 ret
}

// AeThreadFunctor_BUCHHOLZ_DeletingDtor (0078ABF0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_BUCHHOLZ_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0078ABF0 push esi
    c.esi = c.ecx;  // 0078ABF1 mov esi, ecx
    CallAt(c, 0x0078AC10, 0x0078ABF8);  // 0078ABF3 call 0x0078AC10
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0078ABFD jz 0x0078AC09
        Push(c, c.esi);  // 0078ABFF push esi
        CallAt(c, R32(0x92292Cu), 0x0078AC06);  // 0078AC00 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0078AC06 add esp, 0x04
    }
    c.eax = c.esi;  // 0078AC09 mov eax, esi
    c.esi = Pop(c);  // 0078AC0B pop esi
    return Ret(c, 0x4);  // 0078AC0C ret 0x04
}

// AeThreadFunctor_BUCHHOLZ_DeletingDtor_78AC70 (0078AC70): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_BUCHHOLZ_DeletingDtor_78AC70(X86Context& c) {
    Push(c, c.esi);  // 0078AC70 push esi
    c.esi = c.ecx;  // 0078AC71 mov esi, ecx
    CallAt(c, 0x0078ACB0, 0x0078AC78);  // 0078AC73 call 0x0078ACB0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0078AC7D jz 0x0078AC89
        Push(c, c.esi);  // 0078AC7F push esi
        CallAt(c, R32(0x92292Cu), 0x0078AC86);  // 0078AC80 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0078AC86 add esp, 0x04
    }
    c.eax = c.esi;  // 0078AC89 mov eax, esi
    c.esi = Pop(c);  // 0078AC8B pop esi
    return Ret(c, 0x4);  // 0078AC8C ret 0x04
}

// AeThreadFunctor_BUCHHOLZ_DeletingDtor_78AC90 (0078AC90): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_BUCHHOLZ_DeletingDtor_78AC90(X86Context& c) {
    Push(c, c.esi);  // 0078AC90 push esi
    c.esi = c.ecx;  // 0078AC91 mov esi, ecx
    CallAt(c, 0x0078ACC0, 0x0078AC98);  // 0078AC93 call 0x0078ACC0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0078AC9D jz 0x0078ACA9
        Push(c, c.esi);  // 0078AC9F push esi
        CallAt(c, R32(0x92292Cu), 0x0078ACA6);  // 0078ACA0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0078ACA6 add esp, 0x04
    }
    c.eax = c.esi;  // 0078ACA9 mov eax, esi
    c.esi = Pop(c);  // 0078ACAB pop esi
    return Ret(c, 0x4);  // 0078ACAC ret 0x04
}

// BroLvl_buchholz_SetVtable7F48D4 (0078ACB0): (ecx object) its vtable set to 0x7F48D4 (the same code as BroLvl_prologue_SetVtable7F48C4, 0x00458FC0, of PROLOGUE)
void BroLvl_buchholz_SetVtable7F48D4(X86Context& c) {
    W32(c.ecx, 0x7F48D4u);  // 0078ACB0 mov dword ptr [ecx], 0x7F48D4
    return Ret(c);  // 0078ACB6 ret
}

// BroLvl_buchholz_Dtor_String14 (0078ACC0): (ecx object) the script string at +0x14 released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_String14, 0x0045BE00, of PROLOGUE)
void BroLvl_buchholz_Dtor_String14(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078ACC0 push 0xFFFFFFFF
    Push(c, 0x369648u);  // 0078ACC2 push 0x369648
    c.eax = R32(c.fs_base);  // 0078ACC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078ACCD push eax
    W32(c.fs_base, c.esp);  // 0078ACCE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078ACD5 push ecx
    Push(c, c.esi);  // 0078ACD6 push esi
    c.esi = c.ecx;  // 0078ACD7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0078ACD9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x14u;  // 0078ACDD lea ecx, [esi+0x14]
    W32(c.esp + 0x10u, 0x0u);  // 0078ACE0 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0078ACED);  // 0078ACE8 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0078ACED mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0078ACF1 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0078ACF7 pop esi
    W32(c.fs_base, c.ecx);  // 0078ACF8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078ACFF add esp, 0x10
    return Ret(c);  // 0078AD02 ret
}

// std_uninitialized_copy_u32_BUCHHOLZ (0078ADB0): (first, last, dest) the words of first..last copied to dest, a word written only while dest is not null; returns the end of the destination (the same code as std_uninitialized_copy_u32_PROLOGUE, 0x0045C990, of PROLOGUE)
void std_uninitialized_copy_u32_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 0078ADB0 mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0x8u);  // 0078ADB4 mov edx, [esp+0x08]
    ua = c.ecx; ub = c.edx;
    c.eax = R32(c.esp + 0xCu);  // 0078ADBA mov eax, [esp+0x0C]
    if (ua == ub) goto loc_0078ADD4;  // 0078ADBE jz 0x0078ADD4
    Push(c, c.esi);  // 0078ADC0 push esi
loc_0078ADC1:
    if (c.eax != 0) {  // 0078ADC3 jz 0x0078ADC9
        c.esi = R32(c.ecx);  // 0078ADC5 mov esi, [ecx]
        W32(c.eax, c.esi);  // 0078ADC7 mov [eax], esi
    }
    c.ecx = c.ecx + 0x4u;  // 0078ADC9 add ecx, 0x04
    c.eax = c.eax + 0x4u;  // 0078ADCC add eax, 0x04
    if (c.ecx != c.edx) goto loc_0078ADC1;  // 0078ADD1 jnz 0x0078ADC1
    c.esi = Pop(c);  // 0078ADD3 pop esi
loc_0078ADD4:
    return Ret(c);  // 0078ADD4 ret
}

// std_list_Clear_Plain_BUCHHOLZ (0078ADE0): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node freed (0x2F5E10), walking until the head comes round (the same code as std_list_Clear_Plain_PROLOGUE, 0x0045CA00, of PROLOGUE)
void std_list_Clear_Plain_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0078ADE0 push esi
    c.esi = c.ecx;  // 0078ADE1 mov esi, ecx
    c.ecx = R32(c.esi + 0x4u);  // 0078ADE3 mov ecx, [esi+0x04]
    c.eax = R32(c.ecx);  // 0078ADE6 mov eax, [ecx]
    W32(c.ecx, c.ecx);  // 0078ADE8 mov [ecx], ecx
    c.ecx = R32(c.esi + 0x4u);  // 0078ADEA mov ecx, [esi+0x04]
    W32(c.ecx + 0x4u, c.ecx);  // 0078ADED mov [ecx+0x04], ecx
    ua = c.eax; ub = R32(c.esi + 0x4u);
    W32(c.esi + 0x8u, 0x0u);  // 0078ADF3 mov dword ptr [esi+0x08], 0x00
    if (ua == ub) goto loc_0078AE15;  // 0078ADFA jz 0x0078AE15
    Push(c, c.edi);  // 0078ADFC push edi
    c.ecx = c.ecx;  // 0078ADFD lea ecx, [ecx]
loc_0078AE00:
    c.edi = R32(c.eax);  // 0078AE00 mov edi, [eax]
    Push(c, c.eax);  // 0078AE02 push eax
    CallAt(c, 0x002F5E10, 0x0078AE08);  // 0078AE03 call 0x002F5E10
    c.ecx = R32(c.esi + 0x4u);  // 0078AE08 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x4u;  // 0078AE0B add esp, 0x04
    ua = c.edi; ub = c.ecx;
    c.eax = c.edi;  // 0078AE10 mov eax, edi
    if (ua != ub) goto loc_0078AE00;  // 0078AE12 jnz 0x0078AE00
    c.edi = Pop(c);  // 0078AE14 pop edi
loc_0078AE15:
    c.esi = Pop(c);  // 0078AE15 pop esi
    return Ret(c);  // 0078AE16 ret
}

// BroLvl_buchholz_NewListHead34 (0078AE20): a 0x34-byte block from Scr_Alloc (align 4) whose first two words point at itself (an empty list head); each written only when its address is not 0 (the same code as BroLvl_prologue_NewListHead34, 0x0045CA80, of PROLOGUE)
void BroLvl_buchholz_NewListHead34(X86Context& c) {
    Push(c, 0x4u);  // 0078AE20 push 0x04
    Push(c, 0x34u);  // 0078AE22 push 0x34
    CallAt(c, 0x002FB3D0, 0x0078AE29);  // 0078AE24 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0078AE29 add esp, 0x08
    if (c.eax != 0) {  // 0078AE2E jz 0x0078AE32
        W32(c.eax, c.eax);  // 0078AE30 mov [eax], eax
    }
    c.ecx = c.eax + 0x4u;  // 0078AE32 lea ecx, [eax+0x04]
    if (c.ecx != 0) {  // 0078AE37 jz 0x0078AE3B
        W32(c.ecx, c.eax);  // 0078AE39 mov [ecx], eax
    }
    return Ret(c);  // 0078AE3B ret
}

// BroLvl_buchholz_NewListHead18 (0078AE60): a 0x18-byte block from Scr_Alloc (align 4) whose first two words point at itself (an empty list head); each written only when its address is not 0 (the same code as BroLvl_prologue_NewListHead18, 0x0045CA40, of PROLOGUE)
void BroLvl_buchholz_NewListHead18(X86Context& c) {
    Push(c, 0x4u);  // 0078AE60 push 0x04
    Push(c, 0x18u);  // 0078AE62 push 0x18
    CallAt(c, 0x002FB3D0, 0x0078AE69);  // 0078AE64 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0078AE69 add esp, 0x08
    if (c.eax != 0) {  // 0078AE6E jz 0x0078AE72
        W32(c.eax, c.eax);  // 0078AE70 mov [eax], eax
    }
    c.ecx = c.eax + 0x4u;  // 0078AE72 lea ecx, [eax+0x04]
    if (c.ecx != 0) {  // 0078AE77 jz 0x0078AE7B
        W32(c.ecx, c.eax);  // 0078AE79 mov [ecx], eax
    }
    return Ret(c);  // 0078AE7B ret
}

// BroLvl_buchholz_NewListHead10 (0078AE80): a 0x10-byte block from Scr_Alloc (align 4) whose first two words point at itself (an empty list head); each written only when its address is not 0 (the same code as BroLvl_prologue_NewListHead10, 0x0045CA60, of PROLOGUE)
void BroLvl_buchholz_NewListHead10(X86Context& c) {
    Push(c, 0x4u);  // 0078AE80 push 0x04
    Push(c, 0x10u);  // 0078AE82 push 0x10
    CallAt(c, 0x002FB3D0, 0x0078AE89);  // 0078AE84 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0078AE89 add esp, 0x08
    if (c.eax != 0) {  // 0078AE8E jz 0x0078AE92
        W32(c.eax, c.eax);  // 0078AE90 mov [eax], eax
    }
    c.ecx = c.eax + 0x4u;  // 0078AE92 lea ecx, [eax+0x04]
    if (c.ecx != 0) {  // 0078AE97 jz 0x0078AE9B
        W32(c.ecx, c.eax);  // 0078AE99 mov [ecx], eax
    }
    return Ret(c);  // 0078AE9B ret
}

// BroLvl_buchholz_NewPairNode (0078AEC0): (a, b, pair*; ret 0xC) a 0x10-byte node from Scr_Alloc (align 4) holding a, b and the two words of the pair, or 0 (the same code as BroLvl_prologue_NewPairNode, 0x0045CAA0, of PROLOGUE)
void BroLvl_buchholz_NewPairNode(X86Context& c) {
    Push(c, 0x4u);  // 0078AEC0 push 0x04
    Push(c, 0x10u);  // 0078AEC2 push 0x10
    CallAt(c, 0x002FB3D0, 0x0078AEC9);  // 0078AEC4 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0078AEC9 add esp, 0x08
    if (c.eax != 0) {  // 0078AECE jz 0x0078AEEC
        c.ecx = R32(c.esp + 0x4u);  // 0078AED0 mov ecx, [esp+0x04]
        c.edx = R32(c.esp + 0x8u);  // 0078AED4 mov edx, [esp+0x08]
        W32(c.eax, c.ecx);  // 0078AED8 mov [eax], ecx
        c.ecx = R32(c.esp + 0xCu);  // 0078AEDA mov ecx, [esp+0x0C]
        W32(c.eax + 0x4u, c.edx);  // 0078AEDE mov [eax+0x04], edx
        c.edx = R32(c.ecx);  // 0078AEE1 mov edx, [ecx]
        W32(c.eax + 0x8u, c.edx);  // 0078AEE3 mov [eax+0x08], edx
        c.ecx = R32(c.ecx + 0x4u);  // 0078AEE6 mov ecx, [ecx+0x04]
        W32(c.eax + 0xCu, c.ecx);  // 0078AEE9 mov [eax+0x0C], ecx
    }
    return Ret(c, 0xC);  // 0078AEEC ret 0x0C
}

// BroLvl_buchholz_List_Erase (0078AEF0): (ecx list; result, node; ret 8) node unlinked from the list and freed (Scr_Free) and the count (+8) lowered, unless node is the list head (+4); *result = node's next; returns result (the same code as BroLvl_prologue_List_Erase, 0x0045D440, of PROLOGUE)
void BroLvl_buchholz_List_Erase(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 0078AEF0 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0078AEF4 push esi
    c.esi = c.ecx;  // 0078AEF5 mov esi, ecx
    ua = c.eax; ub = R32(c.esi + 0x4u);
    Push(c, c.edi);  // 0078AEFA push edi
    c.edi = R32(c.eax);  // 0078AEFB mov edi, [eax]
    if (ua != ub) {  // 0078AEFD jz 0x0078AF1E
        c.ecx = R32(c.eax + 0x4u);  // 0078AEFF mov ecx, [eax+0x04]
        c.edx = R32(c.eax);  // 0078AF02 mov edx, [eax]
        W32(c.ecx, c.edx);  // 0078AF04 mov [ecx], edx
        c.ecx = R32(c.eax);  // 0078AF06 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0078AF08 mov edx, [eax+0x04]
        Push(c, c.eax);  // 0078AF0B push eax
        W32(c.ecx + 0x4u, c.edx);  // 0078AF0C mov [ecx+0x04], edx
        CallAt(c, 0x002F5E10, 0x0078AF14);  // 0078AF0F call 0x002F5E10
        c.eax = R32(c.esi + 0x8u);  // 0078AF14 mov eax, [esi+0x08]
        c.esp = c.esp + 0x4u;  // 0078AF17 add esp, 0x04
        c.eax = c.eax - 1u;  // 0078AF1A dec eax
        W32(c.esi + 0x8u, c.eax);  // 0078AF1B mov [esi+0x08], eax
    }
    c.eax = R32(c.esp + 0xCu);  // 0078AF1E mov eax, [esp+0x0C]
    W32(c.eax, c.edi);  // 0078AF22 mov [eax], edi
    c.edi = Pop(c);  // 0078AF24 pop edi
    c.esi = Pop(c);  // 0078AF25 pop esi
    return Ret(c, 0x8);  // 0078AF26 ret 0x08
}

// Vec3Vector_Assign_BUCHHOLZ (0078B0A0): (ecx vector {data, capacity, count}, source*; ret 4) the old data freed (0x2F5E10) when set; when the source has entries: a buffer for its capacity (0x78AD60), the count 12-byte entries copied and data, count and capacity taken from the source; else all three zeroed (the same code as Vec3Vector_Assign_PROLOGUE, 0x0045C410, of PROLOGUE)
void Vec3Vector_Assign_BUCHHOLZ(X86Context& c) {
    Push(c, c.ebx);  // 0078B0A0 push ebx
    Push(c, c.esi);  // 0078B0A1 push esi
    Push(c, c.edi);  // 0078B0A2 push edi
    c.edi = c.ecx;  // 0078B0A3 mov edi, ecx
    c.eax = R32(c.edi);  // 0078B0A5 mov eax, [edi]
    c.ebx = 0u;  // 0078B0A7 xor ebx, ebx
    if (c.eax != c.ebx) {  // 0078B0AB jz 0x0078B0B6
        Push(c, c.eax);  // 0078B0AD push eax
        CallAt(c, 0x002F5E10, 0x0078B0B3);  // 0078B0AE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0078B0B3 add esp, 0x04
    }
    c.esi = R32(c.esp + 0x10u);  // 0078B0B6 mov esi, [esp+0x10]
    if (R32(c.esi + 0x8u) == c.ebx) goto loc_0078B11E;  // 0078B0BD jz 0x0078B11E
    c.eax = R32(c.esi + 0x4u);  // 0078B0BF mov eax, [esi+0x04]
    Push(c, c.eax);  // 0078B0C2 push eax
    c.ecx = c.edi;  // 0078B0C3 mov ecx, edi
    CallAt(c, 0x0078AD60, 0x0078B0CA);  // 0078B0C5 call 0x0078AD60
    W32(c.esp + 0x10u, c.eax);  // 0078B0CA mov [esp+0x10], eax
    c.eax = R32(c.esi + 0x8u);  // 0078B0CE mov eax, [esi+0x08]
    c.edx = 0u;  // 0078B0D1 xor edx, edx
    if (int32_t(c.eax) <= int32_t(c.ebx)) goto loc_0078B106;  // 0078B0D5 jle 0x0078B106
    c.ecx = 0u;  // 0078B0D7 xor ecx, ecx
    Push(c, c.ebp);  // 0078B0D9 push ebp
    c.ebx = c.ebx;  // 0078B0DA lea ebx, [ebx]
loc_0078B0E0:
    c.eax = R32(c.esi);  // 0078B0E0 mov eax, [esi]
    c.ebx = R32(c.esp + 0x14u);  // 0078B0E2 mov ebx, [esp+0x14]
    c.eax = c.eax + c.ecx;  // 0078B0E6 add eax, ecx
    c.ebp = R32(c.eax);  // 0078B0E8 mov ebp, [eax]
    c.ebx = c.ebx + c.ecx;  // 0078B0EA add ebx, ecx
    W32(c.ebx, c.ebp);  // 0078B0EC mov [ebx], ebp
    c.ebp = R32(c.eax + 0x4u);  // 0078B0EE mov ebp, [eax+0x04]
    W32(c.ebx + 0x4u, c.ebp);  // 0078B0F1 mov [ebx+0x04], ebp
    c.eax = R32(c.eax + 0x8u);  // 0078B0F4 mov eax, [eax+0x08]
    W32(c.ebx + 0x8u, c.eax);  // 0078B0F7 mov [ebx+0x08], eax
    c.eax = R32(c.esi + 0x8u);  // 0078B0FA mov eax, [esi+0x08]
    c.edx = c.edx + 1u;  // 0078B0FD inc edx
    c.ecx = c.ecx + 0xCu;  // 0078B0FE add ecx, 0x0C
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_0078B0E0;  // 0078B103 jl 0x0078B0E0
    c.ebp = Pop(c);  // 0078B105 pop ebp
loc_0078B106:
    c.ecx = R32(c.esp + 0x10u);  // 0078B106 mov ecx, [esp+0x10]
    W32(c.edi, c.ecx);  // 0078B10A mov [edi], ecx
    c.edx = R32(c.esi + 0x8u);  // 0078B10C mov edx, [esi+0x08]
    W32(c.edi + 0x8u, c.edx);  // 0078B10F mov [edi+0x08], edx
    c.eax = R32(c.esi + 0x4u);  // 0078B112 mov eax, [esi+0x04]
    W32(c.edi + 0x4u, c.eax);  // 0078B115 mov [edi+0x04], eax
    c.edi = Pop(c);  // 0078B118 pop edi
    c.esi = Pop(c);  // 0078B119 pop esi
    c.ebx = Pop(c);  // 0078B11A pop ebx
    return Ret(c, 0x4);  // 0078B11B ret 0x04
loc_0078B11E:
    W32(c.edi, c.ebx);  // 0078B11E mov [edi], ebx
    W32(c.edi + 0x8u, c.ebx);  // 0078B120 mov [edi+0x08], ebx
    W32(c.edi + 0x4u, c.ebx);  // 0078B123 mov [edi+0x04], ebx
    c.edi = Pop(c);  // 0078B126 pop edi
    c.esi = Pop(c);  // 0078B127 pop esi
    c.ebx = Pop(c);  // 0078B128 pop ebx
    return Ret(c, 0x4);  // 0078B129 ret 0x04
}

// std_uninitialized_fill_n_u32_BUCHHOLZ (0078B130): (dest, n, value*) n words from dest set to *value, a word written only while dest is not null (the same code as std_uninitialized_fill_n_u32_PROLOGUE, 0x0045D6E0, of PROLOGUE)
void std_uninitialized_fill_n_u32_BUCHHOLZ(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0078B130 mov eax, [esp+0x08]
    if (int32_t(c.eax) == 0) goto loc_0078B152;  // 0078B136 jbe 0x0078B152
    c.edx = R32(c.esp + 0xCu);  // 0078B138 mov edx, [esp+0x0C]
    c.ecx = c.eax;  // 0078B13C mov ecx, eax
    c.eax = R32(c.esp + 0x4u);  // 0078B13E mov eax, [esp+0x04]
    Push(c, c.esi);  // 0078B142 push esi
loc_0078B143:
    if (c.eax != 0) {  // 0078B145 jz 0x0078B14B
        c.esi = R32(c.edx);  // 0078B147 mov esi, [edx]
        W32(c.eax, c.esi);  // 0078B149 mov [eax], esi
    }
    c.eax = c.eax + 0x4u;  // 0078B14B add eax, 0x04
    c.ecx = c.ecx - 1u;  // 0078B14E dec ecx
    if (c.ecx != 0) goto loc_0078B143;  // 0078B14F jnz 0x0078B143
    c.esi = Pop(c);  // 0078B151 pop esi
loc_0078B152:
    return Ret(c);  // 0078B152 ret
}

// BroLvl_buchholz_NewArrayCopy_45C5B0 (0078B180): (src) a new 12-byte array in script memory (Scr_Alloc 0xC, align 4) zeroed and filled from src by DynArray_Assign4_PROLOGUE (an SEH frame); returns it, or 0 (the same code as BroLvl_prologue_NewArrayCopy_45C270, 0x0045CFD0, of PROLOGUE)
void BroLvl_buchholz_NewArrayCopy_45C5B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0078B180 push 0xFFFFFFFF
    Push(c, 0x36966Bu);  // 0078B182 push 0x36966B
    c.eax = R32(c.fs_base);  // 0078B187 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078B18D push eax
    W32(c.fs_base, c.esp);  // 0078B18E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078B195 push ecx
    Push(c, c.esi);  // 0078B196 push esi
    Push(c, 0x4u);  // 0078B197 push 0x04
    Push(c, 0xCu);  // 0078B199 push 0x0C
    CallAt(c, 0x002FB3D0, 0x0078B1A0);  // 0078B19B call 0x002FB3D0
    c.esi = c.eax;  // 0078B1A0 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0078B1A2 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0078B1A5 mov [esp+0x04], esi
    c.eax = 0u;  // 0078B1A9 xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x10u, 0x1u);  // 0078B1AD mov dword ptr [esp+0x10], 0x01
    if (ua != ub) {  // 0078B1B5 jz 0x0078B1CD
        W32(c.esi, c.eax);  // 0078B1B7 mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 0078B1B9 mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.eax);  // 0078B1BC mov [esi+0x08], eax
        c.eax = R32(c.esp + 0x18u);  // 0078B1BF mov eax, [esp+0x18]
        Push(c, c.eax);  // 0078B1C3 push eax
        c.ecx = c.esi;  // 0078B1C4 mov ecx, esi
        CallAt(c, 0x0045C5B0, 0x0078B1CB);  // 0078B1C6 call 0x0045C5B0
        c.eax = c.esi;  // 0078B1CB mov eax, esi
    }
    c.ecx = R32(c.esp + 0x8u);  // 0078B1CD mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0078B1D1 pop esi
    W32(c.fs_base, c.ecx);  // 0078B1D2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078B1D9 add esp, 0x10
    return Ret(c);  // 0078B1DC ret
}

// BroLvl_buchholz_FreeBoxedArray (0078B1E0): (p) when p is not 0: its data (+0) given back to the script heap when not 0, then p itself (Scr_Free) (the same code as BroLvl_prologue_FreeBoxedArray, 0x0045E330, of PROLOGUE)
void BroLvl_buchholz_FreeBoxedArray(X86Context& c) {
    Push(c, c.esi);  // 0078B1E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0078B1E1 mov esi, [esp+0x08]
    if (c.esi != 0) {  // 0078B1E7 jz 0x0078B201
        c.eax = R32(c.esi);  // 0078B1E9 mov eax, [esi]
        if (c.eax != 0) {  // 0078B1ED jz 0x0078B1F8
            Push(c, c.eax);  // 0078B1EF push eax
            CallAt(c, 0x002F5E10, 0x0078B1F5);  // 0078B1F0 call 0x002F5E10
            c.esp = c.esp + 0x4u;  // 0078B1F5 add esp, 0x04
        }
        Push(c, c.esi);  // 0078B1F8 push esi
        CallAt(c, 0x002F5E10, 0x0078B1FE);  // 0078B1F9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0078B1FE add esp, 0x04
    }
    c.esi = Pop(c);  // 0078B201 pop esi
    return Ret(c);  // 0078B202 ret
}

// AeThreadFunctor_BUCHHOLZ_DeletingDtor_78B340 (0078B340): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_BUCHHOLZ_DeletingDtor_78B340(X86Context& c) {
    Push(c, c.esi);  // 0078B340 push esi
    c.esi = c.ecx;  // 0078B341 mov esi, ecx
    CallAt(c, 0x0078B360, 0x0078B348);  // 0078B343 call 0x0078B360
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0078B34D jz 0x0078B359
        Push(c, c.esi);  // 0078B34F push esi
        CallAt(c, R32(0x92292Cu), 0x0078B356);  // 0078B350 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0078B356 add esp, 0x04
    }
    c.eax = c.esi;  // 0078B359 mov eax, esi
    c.esi = Pop(c);  // 0078B35B pop esi
    return Ret(c, 0x4);  // 0078B35C ret 0x04
}

// AeThreadFunctor_BUCHHOLZ_DeletingDtor_78B3C0 (0078B3C0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_BUCHHOLZ_DeletingDtor_78B3C0(X86Context& c) {
    Push(c, c.esi);  // 0078B3C0 push esi
    c.esi = c.ecx;  // 0078B3C1 mov esi, ecx
    CallAt(c, 0x0078B3E0, 0x0078B3C8);  // 0078B3C3 call 0x0078B3E0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0078B3CD jz 0x0078B3D9
        Push(c, c.esi);  // 0078B3CF push esi
        CallAt(c, R32(0x92292Cu), 0x0078B3D6);  // 0078B3D0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0078B3D6 add esp, 0x04
    }
    c.eax = c.esi;  // 0078B3D9 mov eax, esi
    c.esi = Pop(c);  // 0078B3DB pop esi
    return Ret(c, 0x4);  // 0078B3DC ret 0x04
}

// AeThreadFunctor7_ent_arrent_str_i_f_f_b_BUCHHOLZ_Dtor (0078B3E0): (ecx functor) its script string at +0x10 released and its block at +0xC freed (Scr_Free), then its vtable set to 0x7F48D4 (an SEH frame) (the same code as AeThreadFunctor7_ent_arrent_str_i_f_f_b_PROLOGUE_Dtor, 0x0045E380, of PROLOGUE)
void AeThreadFunctor7_ent_arrent_str_i_f_f_b_BUCHHOLZ_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0078B3E0 push 0xFFFFFFFF
    Push(c, 0x369693u);  // 0078B3E2 push 0x369693
    c.eax = R32(c.fs_base);  // 0078B3E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078B3ED push eax
    W32(c.fs_base, c.esp);  // 0078B3EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078B3F5 push ecx
    Push(c, c.esi);  // 0078B3F6 push esi
    c.esi = c.ecx;  // 0078B3F7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0078B3F9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x18u;  // 0078B3FD lea ecx, [esi+0x18]
    W32(c.esp + 0x10u, 0x1u);  // 0078B400 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0078B40D);  // 0078B408 call 0x0011D640
    c.eax = R32(c.esi + 0xCu);  // 0078B40D mov eax, [esi+0x0C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0078B412 mov byte ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0078B417 jz 0x0078B422
        Push(c, c.eax);  // 0078B419 push eax
        CallAt(c, 0x002F5E10, 0x0078B41F);  // 0078B41A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0078B41F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 0078B422 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0078B426 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0078B42C pop esi
    W32(c.fs_base, c.ecx);  // 0078B42D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078B434 add esp, 0x10
    return Ret(c);  // 0078B437 ret
}

// BroLvl_buchholz_UninitFillN (0078B6A0): (first, n, value; ret 0xC) std_UninitializedFillN4_PROLOGUE (first, n, value, ecx, value) and first + n*4 returned (the same code as BroLvl_prologue_UninitFillN, 0x0045E5D0, of PROLOGUE)
void BroLvl_buchholz_UninitFillN(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0078B6A0 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 0078B6A4 push esi
    c.esi = R32(c.esp + 0xCu);  // 0078B6A5 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 0078B6A9 push edi
    c.edi = R32(c.esp + 0xCu);  // 0078B6AA mov edi, [esp+0x0C]
    Push(c, c.eax);  // 0078B6AE push eax
    Push(c, c.ecx);  // 0078B6AF push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0078B6B0 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0078B6B4 push ecx
    Push(c, c.esi);  // 0078B6B5 push esi
    Push(c, c.edi);  // 0078B6B6 push edi
    CallAt(c, 0x0078B130, 0x0078B6BC);  // 0078B6B7 call 0x0078B130
    c.esp = c.esp + 0x14u;  // 0078B6BC add esp, 0x14
    c.eax = c.edi + c.esi * 4;  // 0078B6BF lea eax, [edi+esi*4]
    c.edi = Pop(c);  // 0078B6C2 pop edi
    c.esi = Pop(c);  // 0078B6C3 pop esi
    return Ret(c, 0xC);  // 0078B6C4 ret 0x0C
}

// Scr_StartThread_ent_arrent_str_i_f_f_b_BUCHHOLZ (0078B6D0): (ent, body, arguments...) a thread functor (vtable 0x820BD0, built by 0x78B210) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, 0x0045DDC0, of PROLOGUE)
void Scr_StartThread_ent_arrent_str_i_f_f_b_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0078B6D0 push 0xFFFFFFFF
    Push(c, 0x36962Bu);  // 0078B6D2 push 0x36962B
    c.eax = R32(c.fs_base);  // 0078B6D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078B6DD push eax
    W32(c.fs_base, c.esp);  // 0078B6DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078B6E5 push ecx
    Push(c, 0x2Cu);  // 0078B6E6 push 0x2C
    CallAt(c, R32(0x922928u), 0x0078B6EE);  // 0078B6E8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0078B6EE add esp, 0x04
    W32(c.esp, c.eax);  // 0078B6F1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0078B6F6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0078B6FE jz 0x0078B731
        c.ecx = R32(c.esp + 0x40u);  // 0078B700 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x3Cu);  // 0078B704 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0078B708 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 0078B709 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 0078B70D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0078B70E mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0078B712 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 0078B713 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 0078B717 push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0078B718 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0078B71C push ecx
        Push(c, c.edx);  // 0078B71D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0078B71E mov edx, [esp+0x3C]
        c.ecx = c.esp + 0x40u;  // 0078B722 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 0078B726 push ecx
        Push(c, c.edx);  // 0078B727 push edx
        c.ecx = c.eax;  // 0078B728 mov ecx, eax
        CallAt(c, 0x0078B210, 0x0078B72F);  // 0078B72A call 0x0078B210
        goto loc_0078B733;  // 0078B72F jmp 0x0078B733
    }
    c.eax = 0u;  // 0078B731 xor eax, eax
loc_0078B733:
    c.ecx = R32(c.esp + 0x14u);  // 0078B733 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0078B737 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0078B73B push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0078B73C mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0078B740 push eax
    c.eax = R32(c.esp + 0x28u);  // 0078B741 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0078B745 push edx
    c.edx = R32(c.esp + 0x24u);  // 0078B746 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0078B74A push eax
    Push(c, c.ecx);  // 0078B74B push ecx
    Push(c, c.edx);  // 0078B74C push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0078B74D mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0078B75B);  // 0078B755 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0078B75B mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0078B75F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0078B766 add esp, 0x28
    return Ret(c);  // 0078B769 ret
}

// Scr_StartThread_ent_vec_f_str_f_BUCHHOLZ (0078B770): (ent, body, arguments...) a thread functor (vtable 0x820BDC, built by 0x78B2B0) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_vec_f_str_f_PROLOGUE, 0x0045B100, of PROLOGUE)
void Scr_StartThread_ent_vec_f_str_f_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0078B770 push 0xFFFFFFFF
    Push(c, 0x36962Bu);  // 0078B772 push 0x36962B
    c.eax = R32(c.fs_base);  // 0078B777 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078B77D push eax
    W32(c.fs_base, c.esp);  // 0078B77E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078B785 push ecx
    Push(c, 0x24u);  // 0078B786 push 0x24
    CallAt(c, R32(0x922928u), 0x0078B78E);  // 0078B788 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0078B78E add esp, 0x04
    W32(c.esp, c.eax);  // 0078B791 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0078B796 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0078B79E jz 0x0078B7C7
        c.ecx = R32(c.esp + 0x38u);  // 0078B7A0 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 0078B7A4 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0078B7A8 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0078B7A9 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 0078B7AD push edx
        c.edx = R32(c.esp + 0x34u);  // 0078B7AE mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0078B7B2 push ecx
        Push(c, c.edx);  // 0078B7B3 push edx
        c.edx = R32(c.esp + 0x34u);  // 0078B7B4 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 0078B7B8 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0078B7BC push ecx
        Push(c, c.edx);  // 0078B7BD push edx
        c.ecx = c.eax;  // 0078B7BE mov ecx, eax
        CallAt(c, 0x0078B2B0, 0x0078B7C5);  // 0078B7C0 call 0x0078B2B0
        goto loc_0078B7C9;  // 0078B7C5 jmp 0x0078B7C9
    }
    c.eax = 0u;  // 0078B7C7 xor eax, eax
loc_0078B7C9:
    c.ecx = R32(c.esp + 0x14u);  // 0078B7C9 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0078B7CD mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0078B7D1 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0078B7D2 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0078B7D6 push eax
    c.eax = R32(c.esp + 0x28u);  // 0078B7D7 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0078B7DB push edx
    c.edx = R32(c.esp + 0x24u);  // 0078B7DC mov edx, [esp+0x24]
    Push(c, c.eax);  // 0078B7E0 push eax
    Push(c, c.ecx);  // 0078B7E1 push ecx
    Push(c, c.edx);  // 0078B7E2 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0078B7E3 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0078B7F1);  // 0078B7EB call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0078B7F1 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0078B7F5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0078B7FC add esp, 0x28
    return Ret(c);  // 0078B7FF ret
}

// PtrVector_Erase_BUCHHOLZ (0078B800): (ecx vector, out*, first, last; ret 0xC) erase: the words from last to the end (+8) moved down to first and the end set after them; *out = first; returns out (the same code as PtrVector_Erase_PROLOGUE, 0x0045E9D0, of PROLOGUE)
void PtrVector_Erase_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);  // 0078B800 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 0078B804 push edi
    c.edi = R32(c.esp + 0xCu);  // 0078B805 mov edi, [esp+0x0C]
    if (c.edi == c.eax) goto loc_0078B82B;  // 0078B80B jz 0x0078B82B
    Push(c, c.esi);  // 0078B80D push esi
    c.esi = R32(c.ecx + 0x8u);  // 0078B80E mov esi, [ecx+0x08]
    ua = c.eax; ub = c.esi;
    c.edx = c.edi;  // 0078B813 mov edx, edi
    if (ua == ub) goto loc_0078B827;  // 0078B815 jz 0x0078B827
    Push(c, c.ebx);  // 0078B817 push ebx
loc_0078B818:
    c.ebx = R32(c.eax);  // 0078B818 mov ebx, [eax]
    W32(c.edx, c.ebx);  // 0078B81A mov [edx], ebx
    c.eax = c.eax + 0x4u;  // 0078B81C add eax, 0x04
    c.edx = c.edx + 0x4u;  // 0078B81F add edx, 0x04
    if (c.eax != c.esi) goto loc_0078B818;  // 0078B824 jnz 0x0078B818
    c.ebx = Pop(c);  // 0078B826 pop ebx
loc_0078B827:
    W32(c.ecx + 0x8u, c.edx);  // 0078B827 mov [ecx+0x08], edx
    c.esi = Pop(c);  // 0078B82A pop esi
loc_0078B82B:
    c.eax = R32(c.esp + 0x8u);  // 0078B82B mov eax, [esp+0x08]
    W32(c.eax, c.edi);  // 0078B82F mov [eax], edi
    c.edi = Pop(c);  // 0078B831 pop edi
    return Ret(c, 0xC);  // 0078B832 ret 0x0C
}

// std_list_BuyNodeEntArray_BUCHHOLZ (0078B840): (next, prev, pair*; ret 0xC) a 0x18-byte list node allocated (0x2FB3D0, in an SEH frame); when it is not null: next and prev stored, the key word copied to +8 and the vector at pair+4 copied to +0xC (0x52D4A0, on a zeroed vector); returns the node (the same code as std_list_BuyNodeEntArray_PROLOGUE, 0x0045EA30, of PROLOGUE)
void std_list_BuyNodeEntArray_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0078B840 push ebp
    c.ebp = c.esp;  // 0078B841 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0078B843 push 0xFFFFFFFF
    Push(c, 0x3696D1u);  // 0078B845 push 0x3696D1
    c.eax = R32(c.fs_base);  // 0078B84A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078B850 push eax
    W32(c.fs_base, c.esp);  // 0078B851 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0078B858 sub esp, 0x0C
    Push(c, c.ebx);  // 0078B85B push ebx
    Push(c, c.esi);  // 0078B85C push esi
    Push(c, c.edi);  // 0078B85D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0078B85E mov [ebp-0x10], esp
    Push(c, 0x4u);  // 0078B861 push 0x04
    Push(c, 0x18u);  // 0078B863 push 0x18
    CallAt(c, 0x002FB3D0, 0x0078B86A);  // 0078B865 call 0x002FB3D0
    c.esi = c.eax;  // 0078B86A mov esi, eax
    c.edx = 0u;  // 0078B86C xor edx, edx
    c.esp = c.esp + 0x8u;  // 0078B86E add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0078B871 mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, c.edx);  // 0078B874 mov [ebp-0x04], edx
    W32(c.ebp - 0x18u, c.esi);  // 0078B877 mov [ebp-0x18], esi
    ua = c.esi; ub = c.edx;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0078B87C mov byte ptr [ebp-0x04], 0x01
    if (ua != ub) {  // 0078B880 jz 0x0078B8A9
        c.eax = R32(c.ebp + 0x8u);  // 0078B882 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0078B885 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0078B888 mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0078B88A mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0078B88D mov [esi+0x04], ecx
        c.ecx = R32(c.eax);  // 0078B890 mov ecx, [eax]
        W32(c.esi + 0x8u, c.ecx);  // 0078B892 mov [esi+0x08], ecx
        c.ecx = c.esi + 0xCu;  // 0078B895 lea ecx, [esi+0x0C]
        c.eax = c.eax + 0x4u;  // 0078B898 add eax, 0x04
        Push(c, c.eax);  // 0078B89B push eax
        W32(c.ecx, c.edx);  // 0078B89C mov [ecx], edx
        W32(c.ecx + 0x4u, c.edx);  // 0078B89E mov [ecx+0x04], edx
        W32(c.ecx + 0x8u, c.edx);  // 0078B8A1 mov [ecx+0x08], edx
        CallAt(c, 0x0052D4A0, 0x0078B8A9);  // 0078B8A4 call 0x0052D4A0
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0078B8A9 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0078B8AC pop edi
    c.eax = c.esi;  // 0078B8AD mov eax, esi
    c.esi = Pop(c);  // 0078B8AF pop esi
    W32(c.fs_base, c.ecx);  // 0078B8B0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078B8B7 pop ebx
    c.esp = c.ebp;  // 0078B8B8 mov esp, ebp
    c.ebp = Pop(c);  // 0078B8BA pop ebp
    return Ret(c, 0xC);  // 0078B8BB ret 0x0C
}

// BroLvl_buchholz_DynArray_Clear (0078B8E0): (ecx array) its data (+4) freed (Scr_Free) when not 0, and +4, +8 and +0xC set to 0 (the same code as BroLvl_prologue_DynArray_Clear, 0x0045E780, of PROLOGUE)
void BroLvl_buchholz_DynArray_Clear(X86Context& c) {
    Push(c, c.esi);  // 0078B8E0 push esi
    c.esi = c.ecx;  // 0078B8E1 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0078B8E3 mov eax, [esi+0x04]
    if (c.eax != 0) {  // 0078B8E8 jz 0x0078B8F3
        Push(c, c.eax);  // 0078B8EA push eax
        CallAt(c, 0x002F5E10, 0x0078B8F0);  // 0078B8EB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0078B8F0 add esp, 0x04
    }
    W32(c.esi + 0x4u, 0x0u);  // 0078B8F3 mov dword ptr [esi+0x04], 0x00
    W32(c.esi + 0x8u, 0x0u);  // 0078B8FA mov dword ptr [esi+0x08], 0x00
    W32(c.esi + 0xCu, 0x0u);  // 0078B901 mov dword ptr [esi+0x0C], 0x00
    c.esi = Pop(c);  // 0078B908 pop esi
    return Ret(c);  // 0078B909 ret
}

// BroLvl_buchholz_StringList_Erase (0078B980): (ecx list; result, node; ret 8) node unlinked, its string released (0x45E4F0) and freed (Scr_Free), the count (+8) lowered, unless node is the list head (+4); *result = node's next (the same code as BroLvl_prologue_StringList_Erase, 0x0045E580, of PROLOGUE)
void BroLvl_buchholz_StringList_Erase(X86Context& c) {
    Push(c, c.ebx);  // 0078B980 push ebx
    Push(c, c.esi);  // 0078B981 push esi
    c.esi = R32(c.esp + 0x10u);  // 0078B982 mov esi, [esp+0x10]
    c.ebx = R32(c.esi);  // 0078B986 mov ebx, [esi]
    Push(c, c.edi);  // 0078B988 push edi
    c.edi = c.ecx;  // 0078B989 mov edi, ecx
    if (c.esi != R32(c.edi + 0x4u)) {  // 0078B98E jz 0x0078B9B6
        c.eax = R32(c.esi + 0x4u);  // 0078B990 mov eax, [esi+0x04]
        c.ecx = R32(c.esi);  // 0078B993 mov ecx, [esi]
        W32(c.eax, c.ecx);  // 0078B995 mov [eax], ecx
        c.edx = R32(c.esi);  // 0078B997 mov edx, [esi]
        c.eax = R32(c.esi + 0x4u);  // 0078B999 mov eax, [esi+0x04]
        c.ecx = c.esi;  // 0078B99C mov ecx, esi
        W32(c.edx + 0x4u, c.eax);  // 0078B99E mov [edx+0x04], eax
        CallAt(c, 0x0045E4F0, 0x0078B9A6);  // 0078B9A1 call 0x0045E4F0
        Push(c, c.esi);  // 0078B9A6 push esi
        CallAt(c, 0x002F5E10, 0x0078B9AC);  // 0078B9A7 call 0x002F5E10
        c.eax = R32(c.edi + 0x8u);  // 0078B9AC mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 0078B9AF add esp, 0x04
        c.eax = c.eax - 1u;  // 0078B9B2 dec eax
        W32(c.edi + 0x8u, c.eax);  // 0078B9B3 mov [edi+0x08], eax
    }
    c.eax = R32(c.esp + 0x10u);  // 0078B9B6 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0078B9BA pop edi
    c.esi = Pop(c);  // 0078B9BB pop esi
    W32(c.eax, c.ebx);  // 0078B9BC mov [eax], ebx
    c.ebx = Pop(c);  // 0078B9BE pop ebx
    return Ret(c, 0x8);  // 0078B9BF ret 0x08
}

// HashMap_Dtor_BUCHHOLZ (0078B9D0): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x0045e540) and the list head freed (an SEH frame) (the same code as HashMap_Dtor_PROLOGUE, 0x0045EBE0, of PROLOGUE)
void HashMap_Dtor_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0078B9D0 push 0xFFFFFFFF
    Push(c, 0x3696EBu);  // 0078B9D2 push 0x3696EB
    c.eax = R32(c.fs_base);  // 0078B9D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078B9DD push eax
    W32(c.fs_base, c.esp);  // 0078B9DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078B9E5 push ecx
    Push(c, c.esi);  // 0078B9E6 push esi
    c.esi = c.ecx;  // 0078B9E7 mov esi, ecx
    Push(c, c.edi);  // 0078B9E9 push edi
    W32(c.esp + 0x8u, c.esi);  // 0078B9EA mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 0078B9EE mov eax, [esi+0x14]
    c.edi = 0u;  // 0078B9F1 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 0078B9F5 mov [esp+0x14], edi
    if (ua != ub) {  // 0078B9F9 jz 0x0078BA04
        Push(c, c.eax);  // 0078B9FB push eax
        CallAt(c, 0x002F5E10, 0x0078BA01);  // 0078B9FC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0078BA01 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 0078BA04 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 0078BA07 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 0078BA0A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 0078BA0D add esi, 0x04
    c.ecx = c.esi;  // 0078BA10 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0078BA12 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0078ADE0, 0x0078BA1F);  // 0078BA1A call 0x0078ADE0
    c.eax = R32(c.esi + 0x4u);  // 0078BA1F mov eax, [esi+0x04]
    Push(c, c.eax);  // 0078BA22 push eax
    CallAt(c, 0x002F5E10, 0x0078BA28);  // 0078BA23 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 0078BA28 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0078BA2C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 0078BA2F mov [esi+0x04], edi
    c.edi = Pop(c);  // 0078BA32 pop edi
    c.esi = Pop(c);  // 0078BA33 pop esi
    W32(c.fs_base, c.ecx);  // 0078BA34 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078BA3B add esp, 0x10
    return Ret(c);  // 0078BA3E ret
}

// std_list_IncSize_BUCHHOLZ (0078BA40): (ecx list; n; ret 4) the size (+8) raised by n; when it would pass 0x05D1745D a length_error "list<T> too long" (0x831848, std_exception_CtorString) is thrown (_CxxThrowException) (an SEH frame) (the same code as std_list_IncSize_PROLOGUE, 0x0045EAD0, of PROLOGUE)
void std_list_IncSize_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0078BA40 mov eax, fs:[0x00000000]
    c.edx = R32(c.esp + 0x4u);  // 0078BA46 mov edx, [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0078BA4A push 0xFFFFFFFF
    Push(c, 0x369788u);  // 0078BA4C push 0x369788
    Push(c, c.eax);  // 0078BA51 push eax
    W32(c.fs_base, c.esp);  // 0078BA52 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x8u);  // 0078BA59 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x44u;  // 0078BA5C sub esp, 0x44
    Push(c, c.esi);  // 0078BA5F push esi
    c.esi = 0x5D1745Du;  // 0078BA60 mov esi, 0x5D1745D
    c.esi = c.esi - c.eax;  // 0078BA65 sub esi, eax
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 0078BA69 pop esi
    if (ua < ub) {  // 0078BA6A jnb 0x0078BABD
        Push(c, 0x10u);  // 0078BA6C push 0x10
        Push(c, 0x831848u);  // 0078BA6E push 0x831848
        c.ecx = c.esp + 0x8u;  // 0078BA73 lea ecx, [esp+0x08]
        W32(c.esp + 0x20u, 0xFu);  // 0078BA77 mov dword ptr [esp+0x20], 0x0F
        W32(c.esp + 0x1Cu, 0x0u);  // 0078BA7F mov dword ptr [esp+0x1C], 0x00
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 0078BA87 mov byte ptr [esp+0x0C], 0x00
        CallAt(c, 0x00015920, 0x0078BA91);  // 0078BA8C call 0x00015920
        c.eax = c.esp;  // 0078BA91 lea eax, [esp]
        Push(c, c.eax);  // 0078BA94 push eax
        c.ecx = c.esp + 0x20u;  // 0078BA95 lea ecx, [esp+0x20]
        W32(c.esp + 0x50u, 0x0u);  // 0078BA99 mov dword ptr [esp+0x50], 0x00
        CallAt(c, 0x00013D90, 0x0078BAA6);  // 0078BAA1 call 0x00013D90
        Push(c, 0x895AF4u);  // 0078BAA6 push 0x895AF4
        c.ecx = c.esp + 0x20u;  // 0078BAAB lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0078BAAF push ecx
        W32(c.esp + 0x24u, 0x7F7784u);  // 0078BAB0 mov dword ptr [esp+0x24], 0x7F7784
        CallAt(c, 0x001F2302, 0x0078BABD);  // 0078BAB8 call 0x001F2302
    }
    c.eax = c.eax + c.edx;  // 0078BABD add eax, edx
    W32(c.ecx + 0x8u, c.eax);  // 0078BABF mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x44u);  // 0078BAC2 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 0078BAC6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 0078BACD add esp, 0x50
    return Ret(c, 0x4);  // 0078BAD0 ret 0x04
}

// std_list_IncSize_BUCHHOLZ_78BD30 (0078BD30): (ecx list; n; ret 4) the size (+8) raised by n; when it would pass 0x1FFFFFFF a length_error "list<T> too long" (0x831848, std_exception_CtorString) is thrown (_CxxThrowException) (an SEH frame) (the same code as std_list_IncSize_PROLOGUE, 0x0045EAD0, of PROLOGUE)
void std_list_IncSize_BUCHHOLZ_78BD30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0078BD30 mov eax, fs:[0x00000000]
    c.edx = R32(c.esp + 0x4u);  // 0078BD36 mov edx, [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0078BD3A push 0xFFFFFFFF
    Push(c, 0x369788u);  // 0078BD3C push 0x369788
    Push(c, c.eax);  // 0078BD41 push eax
    W32(c.fs_base, c.esp);  // 0078BD42 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x8u);  // 0078BD49 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x44u;  // 0078BD4C sub esp, 0x44
    Push(c, c.esi);  // 0078BD4F push esi
    c.esi = 0x1FFFFFFFu;  // 0078BD50 mov esi, 0x1FFFFFFF
    c.esi = c.esi - c.eax;  // 0078BD55 sub esi, eax
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 0078BD59 pop esi
    if (ua < ub) {  // 0078BD5A jnb 0x0078BDAD
        Push(c, 0x10u);  // 0078BD5C push 0x10
        Push(c, 0x831848u);  // 0078BD5E push 0x831848
        c.ecx = c.esp + 0x8u;  // 0078BD63 lea ecx, [esp+0x08]
        W32(c.esp + 0x20u, 0xFu);  // 0078BD67 mov dword ptr [esp+0x20], 0x0F
        W32(c.esp + 0x1Cu, 0x0u);  // 0078BD6F mov dword ptr [esp+0x1C], 0x00
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 0078BD77 mov byte ptr [esp+0x0C], 0x00
        CallAt(c, 0x00015920, 0x0078BD81);  // 0078BD7C call 0x00015920
        c.eax = c.esp;  // 0078BD81 lea eax, [esp]
        Push(c, c.eax);  // 0078BD84 push eax
        c.ecx = c.esp + 0x20u;  // 0078BD85 lea ecx, [esp+0x20]
        W32(c.esp + 0x50u, 0x0u);  // 0078BD89 mov dword ptr [esp+0x50], 0x00
        CallAt(c, 0x00013D90, 0x0078BD96);  // 0078BD91 call 0x00013D90
        Push(c, 0x895AF4u);  // 0078BD96 push 0x895AF4
        c.ecx = c.esp + 0x20u;  // 0078BD9B lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0078BD9F push ecx
        W32(c.esp + 0x24u, 0x7F7784u);  // 0078BDA0 mov dword ptr [esp+0x24], 0x7F7784
        CallAt(c, 0x001F2302, 0x0078BDAD);  // 0078BDA8 call 0x001F2302
    }
    c.eax = c.eax + c.edx;  // 0078BDAD add eax, edx
    W32(c.ecx + 0x8u, c.eax);  // 0078BDAF mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x44u);  // 0078BDB2 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 0078BDB6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 0078BDBD add esp, 0x50
    return Ret(c, 0x4);  // 0078BDC0 ret 0x04
}

// std_list_IncSize_BUCHHOLZ_78BDD0 (0078BDD0): (ecx list; n; ret 4) the size (+8) raised by n; when it would pass 0x04924924 a length_error "list<T> too long" (0x831848, std_exception_CtorString) is thrown (_CxxThrowException) (an SEH frame) (the same code as std_list_IncSize_PROLOGUE, 0x0045EAD0, of PROLOGUE)
void std_list_IncSize_BUCHHOLZ_78BDD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0078BDD0 mov eax, fs:[0x00000000]
    c.edx = R32(c.esp + 0x4u);  // 0078BDD6 mov edx, [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0078BDDA push 0xFFFFFFFF
    Push(c, 0x369788u);  // 0078BDDC push 0x369788
    Push(c, c.eax);  // 0078BDE1 push eax
    W32(c.fs_base, c.esp);  // 0078BDE2 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x8u);  // 0078BDE9 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x44u;  // 0078BDEC sub esp, 0x44
    Push(c, c.esi);  // 0078BDEF push esi
    c.esi = 0x4924924u;  // 0078BDF0 mov esi, 0x4924924
    c.esi = c.esi - c.eax;  // 0078BDF5 sub esi, eax
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 0078BDF9 pop esi
    if (ua < ub) {  // 0078BDFA jnb 0x0078BE4D
        Push(c, 0x10u);  // 0078BDFC push 0x10
        Push(c, 0x831848u);  // 0078BDFE push 0x831848
        c.ecx = c.esp + 0x8u;  // 0078BE03 lea ecx, [esp+0x08]
        W32(c.esp + 0x20u, 0xFu);  // 0078BE07 mov dword ptr [esp+0x20], 0x0F
        W32(c.esp + 0x1Cu, 0x0u);  // 0078BE0F mov dword ptr [esp+0x1C], 0x00
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 0078BE17 mov byte ptr [esp+0x0C], 0x00
        CallAt(c, 0x00015920, 0x0078BE21);  // 0078BE1C call 0x00015920
        c.eax = c.esp;  // 0078BE21 lea eax, [esp]
        Push(c, c.eax);  // 0078BE24 push eax
        c.ecx = c.esp + 0x20u;  // 0078BE25 lea ecx, [esp+0x20]
        W32(c.esp + 0x50u, 0x0u);  // 0078BE29 mov dword ptr [esp+0x50], 0x00
        CallAt(c, 0x00013D90, 0x0078BE36);  // 0078BE31 call 0x00013D90
        Push(c, 0x895AF4u);  // 0078BE36 push 0x895AF4
        c.ecx = c.esp + 0x20u;  // 0078BE3B lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0078BE3F push ecx
        W32(c.esp + 0x24u, 0x7F7784u);  // 0078BE40 mov dword ptr [esp+0x24], 0x7F7784
        CallAt(c, 0x001F2302, 0x0078BE4D);  // 0078BE48 call 0x001F2302
    }
    c.eax = c.eax + c.edx;  // 0078BE4D add eax, edx
    W32(c.ecx + 0x8u, c.eax);  // 0078BE4F mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x44u);  // 0078BE52 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 0078BE56 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 0078BE5D add esp, 0x50
    return Ret(c, 0x4);  // 0078BE60 ret 0x04
}

// std_list_IncSize_BUCHHOLZ_78BE70 (0078BE70): (ecx list; n; ret 4) the size (+8) raised by n; when it would pass 0x0FFFFFFF a length_error "list<T> too long" (0x831848, std_exception_CtorString) is thrown (_CxxThrowException) (an SEH frame) (the same code as std_list_IncSize_PROLOGUE, 0x0045EAD0, of PROLOGUE)
void std_list_IncSize_BUCHHOLZ_78BE70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0078BE70 mov eax, fs:[0x00000000]
    c.edx = R32(c.esp + 0x4u);  // 0078BE76 mov edx, [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0078BE7A push 0xFFFFFFFF
    Push(c, 0x369788u);  // 0078BE7C push 0x369788
    Push(c, c.eax);  // 0078BE81 push eax
    W32(c.fs_base, c.esp);  // 0078BE82 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x8u);  // 0078BE89 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x44u;  // 0078BE8C sub esp, 0x44
    Push(c, c.esi);  // 0078BE8F push esi
    c.esi = 0xFFFFFFFu;  // 0078BE90 mov esi, 0xFFFFFFF
    c.esi = c.esi - c.eax;  // 0078BE95 sub esi, eax
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 0078BE99 pop esi
    if (ua < ub) {  // 0078BE9A jnb 0x0078BEED
        Push(c, 0x10u);  // 0078BE9C push 0x10
        Push(c, 0x831848u);  // 0078BE9E push 0x831848
        c.ecx = c.esp + 0x8u;  // 0078BEA3 lea ecx, [esp+0x08]
        W32(c.esp + 0x20u, 0xFu);  // 0078BEA7 mov dword ptr [esp+0x20], 0x0F
        W32(c.esp + 0x1Cu, 0x0u);  // 0078BEAF mov dword ptr [esp+0x1C], 0x00
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 0078BEB7 mov byte ptr [esp+0x0C], 0x00
        CallAt(c, 0x00015920, 0x0078BEC1);  // 0078BEBC call 0x00015920
        c.eax = c.esp;  // 0078BEC1 lea eax, [esp]
        Push(c, c.eax);  // 0078BEC4 push eax
        c.ecx = c.esp + 0x20u;  // 0078BEC5 lea ecx, [esp+0x20]
        W32(c.esp + 0x50u, 0x0u);  // 0078BEC9 mov dword ptr [esp+0x50], 0x00
        CallAt(c, 0x00013D90, 0x0078BED6);  // 0078BED1 call 0x00013D90
        Push(c, 0x895AF4u);  // 0078BED6 push 0x895AF4
        c.ecx = c.esp + 0x20u;  // 0078BEDB lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0078BEDF push ecx
        W32(c.esp + 0x24u, 0x7F7784u);  // 0078BEE0 mov dword ptr [esp+0x24], 0x7F7784
        CallAt(c, 0x001F2302, 0x0078BEED);  // 0078BEE8 call 0x001F2302
    }
    c.eax = c.eax + c.edx;  // 0078BEED add eax, edx
    W32(c.ecx + 0x8u, c.eax);  // 0078BEEF mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x44u);  // 0078BEF2 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 0078BEF6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 0078BEFD add esp, 0x50
    return Ret(c, 0x4);  // 0078BF00 ret 0x04
}

// std_list_IncSize_BUCHHOLZ_78BF10 (0078BF10): (ecx list; n; ret 4) the size (+8) raised by n; when it would pass 0x02AAAAAA a length_error "list<T> too long" (0x831848, std_exception_CtorString) is thrown (_CxxThrowException) (an SEH frame) (the same code as std_list_IncSize_PROLOGUE, 0x0045EAD0, of PROLOGUE)
void std_list_IncSize_BUCHHOLZ_78BF10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0078BF10 mov eax, fs:[0x00000000]
    c.edx = R32(c.esp + 0x4u);  // 0078BF16 mov edx, [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0078BF1A push 0xFFFFFFFF
    Push(c, 0x369788u);  // 0078BF1C push 0x369788
    Push(c, c.eax);  // 0078BF21 push eax
    W32(c.fs_base, c.esp);  // 0078BF22 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x8u);  // 0078BF29 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x44u;  // 0078BF2C sub esp, 0x44
    Push(c, c.esi);  // 0078BF2F push esi
    c.esi = 0x2AAAAAAu;  // 0078BF30 mov esi, 0x2AAAAAA
    c.esi = c.esi - c.eax;  // 0078BF35 sub esi, eax
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 0078BF39 pop esi
    if (ua < ub) {  // 0078BF3A jnb 0x0078BF8D
        Push(c, 0x10u);  // 0078BF3C push 0x10
        Push(c, 0x831848u);  // 0078BF3E push 0x831848
        c.ecx = c.esp + 0x8u;  // 0078BF43 lea ecx, [esp+0x08]
        W32(c.esp + 0x20u, 0xFu);  // 0078BF47 mov dword ptr [esp+0x20], 0x0F
        W32(c.esp + 0x1Cu, 0x0u);  // 0078BF4F mov dword ptr [esp+0x1C], 0x00
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 0078BF57 mov byte ptr [esp+0x0C], 0x00
        CallAt(c, 0x00015920, 0x0078BF61);  // 0078BF5C call 0x00015920
        c.eax = c.esp;  // 0078BF61 lea eax, [esp]
        Push(c, c.eax);  // 0078BF64 push eax
        c.ecx = c.esp + 0x20u;  // 0078BF65 lea ecx, [esp+0x20]
        W32(c.esp + 0x50u, 0x0u);  // 0078BF69 mov dword ptr [esp+0x50], 0x00
        CallAt(c, 0x00013D90, 0x0078BF76);  // 0078BF71 call 0x00013D90
        Push(c, 0x895AF4u);  // 0078BF76 push 0x895AF4
        c.ecx = c.esp + 0x20u;  // 0078BF7B lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0078BF7F push ecx
        W32(c.esp + 0x24u, 0x7F7784u);  // 0078BF80 mov dword ptr [esp+0x24], 0x7F7784
        CallAt(c, 0x001F2302, 0x0078BF8D);  // 0078BF88 call 0x001F2302
    }
    c.eax = c.eax + c.edx;  // 0078BF8D add eax, edx
    W32(c.ecx + 0x8u, c.eax);  // 0078BF8F mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x44u);  // 0078BF92 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 0078BF96 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 0078BF9D add esp, 0x50
    return Ret(c, 0x4);  // 0078BFA0 ret 0x04
}

// std_vector_Buy4_BUCHHOLZ (0078BFB0): (ecx vector; n; ret 4) the vector's three words zeroed; for n not 0 a block of n words from Scr_Alloc (align 4; std_vector_Xlen_PROLOGUE first when n is above 0x3FFFFFFF) set as begin, end and end of storage at +4, +8, +0xC; al 1, or 0 when n is 0 (the same code as std_vector_Buy4_PROLOGUE, 0x0045F150, of PROLOGUE)
void std_vector_Buy4_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0078BFB0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0078BFB4 push esi
    c.esi = c.ecx;  // 0078BFB5 mov esi, ecx
    c.ecx = 0u;  // 0078BFB7 xor ecx, ecx
    ua = c.eax; ub = c.ecx;
    W32(c.esi + 0x4u, c.ecx);  // 0078BFBB mov [esi+0x04], ecx
    W32(c.esi + 0x8u, c.ecx);  // 0078BFBE mov [esi+0x08], ecx
    W32(c.esi + 0xCu, c.ecx);  // 0078BFC1 mov [esi+0x0C], ecx
    if (ua == ub) {  // 0078BFC4 jnz 0x0078BFCC
        SetLow8(c.eax, 0u);  // 0078BFC6 xor al, al
        c.esi = Pop(c);  // 0078BFC8 pop esi
        return Ret(c, 0x4);  // 0078BFC9 ret 0x04
    }
    if (c.eax > 0x3FFFFFFFu) {  // 0078BFD1 jbe 0x0078BFDA
        c.ecx = c.esi;  // 0078BFD3 mov ecx, esi
        CallAt(c, 0x0078B910, 0x0078BFDA);  // 0078BFD5 call 0x0078B910
    }
    Push(c, c.edi);  // 0078BFDA push edi
    c.edi = c.eax * 4;  // 0078BFDB lea edi, [eax*4]
    Push(c, 0x4u);  // 0078BFE2 push 0x04
    Push(c, c.edi);  // 0078BFE4 push edi
    CallAt(c, 0x002FB3D0, 0x0078BFEA);  // 0078BFE5 call 0x002FB3D0
    c.edi = c.edi + c.eax;  // 0078BFEA add edi, eax
    c.esp = c.esp + 0x8u;  // 0078BFEC add esp, 0x08
    W32(c.esi + 0xCu, c.edi);  // 0078BFEF mov [esi+0x0C], edi
    W32(c.esi + 0x4u, c.eax);  // 0078BFF2 mov [esi+0x04], eax
    W32(c.esi + 0x8u, c.eax);  // 0078BFF5 mov [esi+0x08], eax
    c.edi = Pop(c);  // 0078BFF8 pop edi
    SetLow8(c.eax, 0x1u);  // 0078BFF9 mov al, 0x01
    c.esi = Pop(c);  // 0078BFFB pop esi
    return Ret(c, 0x4);  // 0078BFFC ret 0x04
}

// WordVector_Resize_BUCHHOLZ (0078C0E0): (ecx vector {?, begin, end}, n, value; ret 8) resize: a size under n grown by n-size copies of value at the end (0x78BAE0); a size over n cut back to n (0x78B800) (the same code as WordVector_Resize_PROLOGUE, 0x0045F250, of PROLOGUE)
void WordVector_Resize_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x4u);  // 0078C0E0 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0078C0E5 jnz 0x0078C0EB
        c.eax = 0u;  // 0078C0E7 xor eax, eax
        goto loc_0078C0F3;  // 0078C0E9 jmp 0x0078C0F3
    }
    c.eax = R32(c.ecx + 0x8u);  // 0078C0EB mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0078C0EE sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078C0F0 sar eax, 0x02
loc_0078C0F3:
    Push(c, c.esi);  // 0078C0F3 push esi
    c.esi = R32(c.esp + 0x8u);  // 0078C0F4 mov esi, [esp+0x08]
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 0078C0FA push edi
    if (ua >= ub) goto loc_0078C123;  // 0078C0FB jnb 0x0078C123
    if (c.edx == 0) {  // 0078C0FF jnz 0x0078C105
        c.eax = 0u;  // 0078C101 xor eax, eax
        goto loc_0078C10D;  // 0078C103 jmp 0x0078C10D
    }
    c.eax = R32(c.ecx + 0x8u);  // 0078C105 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0078C108 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078C10A sar eax, 0x02
loc_0078C10D:
    c.edx = R32(c.ecx + 0x8u);  // 0078C10D mov edx, [ecx+0x08]
    c.edi = c.esp + 0x10u;  // 0078C110 lea edi, [esp+0x10]
    Push(c, c.edi);  // 0078C114 push edi
    c.esi = c.esi - c.eax;  // 0078C115 sub esi, eax
    Push(c, c.esi);  // 0078C117 push esi
    Push(c, c.edx);  // 0078C118 push edx
    CallAt(c, 0x0078BAE0, 0x0078C11E);  // 0078C119 call 0x0078BAE0
    c.edi = Pop(c);  // 0078C11E pop edi
    c.esi = Pop(c);  // 0078C11F pop esi
    return Ret(c, 0x8);  // 0078C120 ret 0x08
loc_0078C123:
    if (c.edx == 0) goto loc_0078C144;  // 0078C125 jz 0x0078C144
    c.edi = R32(c.ecx + 0x8u);  // 0078C127 mov edi, [ecx+0x08]
    c.eax = c.edi;  // 0078C12A mov eax, edi
    c.eax = c.eax - c.edx;  // 0078C12C sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078C12E sar eax, 0x02
    if (c.esi >= c.eax) goto loc_0078C144;  // 0078C133 jnb 0x0078C144
    c.eax = c.edx + c.esi * 4;  // 0078C135 lea eax, [edx+esi*4]
    Push(c, c.edi);  // 0078C138 push edi
    Push(c, c.eax);  // 0078C139 push eax
    c.eax = c.esp + 0x14u;  // 0078C13A lea eax, [esp+0x14]
    Push(c, c.eax);  // 0078C13E push eax
    CallAt(c, 0x0078B800, 0x0078C144);  // 0078C13F call 0x0078B800
loc_0078C144:
    c.edi = Pop(c);  // 0078C144 pop edi
    c.esi = Pop(c);  // 0078C145 pop esi
    return Ret(c, 0x8);  // 0078C146 ret 0x08
}

// std_vector_ConstructN4_BUCHHOLZ (0078C3A0): (ecx vector; n, value*; ret 8) storage for n words bought (0x78BFB0) and, when there is any, filled with *value (std_UninitializedFillN4_PROLOGUE), the end (+8) set past the last (an exception frame on ebp) (the same code as std_vector_ConstructN4_PROLOGUE, 0x0045F2C0, of PROLOGUE)
void std_vector_ConstructN4_BUCHHOLZ(X86Context& c) {
    Push(c, c.ebp);  // 0078C3A0 push ebp
    c.ebp = c.esp;  // 0078C3A1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0078C3A3 push 0xFFFFFFFF
    Push(c, 0x369810u);  // 0078C3A5 push 0x369810
    c.eax = R32(c.fs_base);  // 0078C3AA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078C3B0 push eax
    W32(c.fs_base, c.esp);  // 0078C3B1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0078C3B8 sub esp, 0x08
    Push(c, c.ebx);  // 0078C3BB push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0078C3BC mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0078C3BF push esi
    Push(c, c.edi);  // 0078C3C0 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0078C3C1 mov [ebp-0x10], esp
    c.esi = c.ecx;  // 0078C3C4 mov esi, ecx
    Push(c, c.ebx);  // 0078C3C6 push ebx
    W32(c.ebp - 0x14u, c.esi);  // 0078C3C7 mov [ebp-0x14], esi
    CallAt(c, 0x0078BFB0, 0x0078C3CF);  // 0078C3CA call 0x0078BFB0
    if ((c.eax & 0xFF) != 0) {  // 0078C3D1 jz 0x0078C3F6
        c.eax = R32(c.ebp + 0x8u);  // 0078C3D3 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0078C3D6 mov ecx, [ebp+0x0C]
        c.edi = R32(c.esi + 0x4u);  // 0078C3D9 mov edi, [esi+0x04]
        Push(c, c.eax);  // 0078C3DC push eax
        Push(c, c.esi);  // 0078C3DD push esi
        Push(c, c.ecx);  // 0078C3DE push ecx
        Push(c, c.ebx);  // 0078C3DF push ebx
        Push(c, c.edi);  // 0078C3E0 push edi
        W32(c.ebp - 0x4u, 0x0u);  // 0078C3E1 mov dword ptr [ebp-0x04], 0x00
        CallAt(c, 0x0078B130, 0x0078C3ED);  // 0078C3E8 call 0x0078B130
        c.edx = c.edi + c.ebx * 4;  // 0078C3ED lea edx, [edi+ebx*4]
        c.esp = c.esp + 0x14u;  // 0078C3F0 add esp, 0x14
        W32(c.esi + 0x8u, c.edx);  // 0078C3F3 mov [esi+0x08], edx
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0078C3F6 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0078C3F9 pop edi
    c.esi = Pop(c);  // 0078C3FA pop esi
    W32(c.fs_base, c.ecx);  // 0078C3FB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078C402 pop ebx
    c.esp = c.ebp;  // 0078C403 mov esp, ebp
    c.ebp = Pop(c);  // 0078C405 pop ebp
    return Ret(c, 0x8);  // 0078C406 ret 0x08
}

// std_vector_ConstructN4_BUCHHOLZ_78C420 (0078C420): (ecx vector; n, value*; ret 8) storage for n words bought (0x78BFB0) and, when there is any, filled with *value (std_UninitializedFillN4_PROLOGUE), the end (+8) set past the last (an exception frame on ebp) (the same code as std_vector_ConstructN4_PROLOGUE, 0x0045F2C0, of PROLOGUE)
void std_vector_ConstructN4_BUCHHOLZ_78C420(X86Context& c) {
    Push(c, c.ebp);  // 0078C420 push ebp
    c.ebp = c.esp;  // 0078C421 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0078C423 push 0xFFFFFFFF
    Push(c, 0x369830u);  // 0078C425 push 0x369830
    c.eax = R32(c.fs_base);  // 0078C42A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078C430 push eax
    W32(c.fs_base, c.esp);  // 0078C431 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0078C438 sub esp, 0x08
    Push(c, c.ebx);  // 0078C43B push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0078C43C mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0078C43F push esi
    Push(c, c.edi);  // 0078C440 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0078C441 mov [ebp-0x10], esp
    c.esi = c.ecx;  // 0078C444 mov esi, ecx
    Push(c, c.ebx);  // 0078C446 push ebx
    W32(c.ebp - 0x14u, c.esi);  // 0078C447 mov [ebp-0x14], esi
    CallAt(c, 0x0078BFB0, 0x0078C44F);  // 0078C44A call 0x0078BFB0
    if ((c.eax & 0xFF) != 0) {  // 0078C451 jz 0x0078C476
        c.eax = R32(c.ebp + 0x8u);  // 0078C453 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0078C456 mov ecx, [ebp+0x0C]
        c.edi = R32(c.esi + 0x4u);  // 0078C459 mov edi, [esi+0x04]
        Push(c, c.eax);  // 0078C45C push eax
        Push(c, c.esi);  // 0078C45D push esi
        Push(c, c.ecx);  // 0078C45E push ecx
        Push(c, c.ebx);  // 0078C45F push ebx
        Push(c, c.edi);  // 0078C460 push edi
        W32(c.ebp - 0x4u, 0x0u);  // 0078C461 mov dword ptr [ebp-0x04], 0x00
        CallAt(c, 0x0078B130, 0x0078C46D);  // 0078C468 call 0x0078B130
        c.edx = c.edi + c.ebx * 4;  // 0078C46D lea edx, [edi+ebx*4]
        c.esp = c.esp + 0x14u;  // 0078C470 add esp, 0x14
        W32(c.esi + 0x8u, c.edx);  // 0078C473 mov [esi+0x08], edx
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0078C476 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0078C479 pop edi
    c.esi = Pop(c);  // 0078C47A pop esi
    W32(c.fs_base, c.ecx);  // 0078C47B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078C482 pop ebx
    c.esp = c.ebp;  // 0078C483 mov esp, ebp
    c.ebp = Pop(c);  // 0078C485 pop ebp
    return Ret(c, 0x8);  // 0078C486 ret 0x08
}

// BroLvl_buchholz_ReleaseStringC (0078C4A0): (ecx object) the script string at +0xC released (tail jump to ScriptString_Release) (the same code as BroLvl_prologue_ReleaseStringC, 0x0045A370, of PROLOGUE)
void BroLvl_buchholz_ReleaseStringC(X86Context& c) {
    c.ecx = c.ecx + 0xCu;  // 0078C4A0 add ecx, 0x0C
    return Jump(c, 0x0078B9D0);  // 0078C4A3 jmp 0x0078B9D0
}

// BroLvl_buchholz_ReleaseStringC_78C4B0 (0078C4B0): (ecx object) the script string at +0xC released (tail jump to ScriptString_Release) (the same code as BroLvl_prologue_ReleaseStringC, 0x0045A370, of PROLOGUE)
void BroLvl_buchholz_ReleaseStringC_78C4B0(X86Context& c) {
    c.ecx = c.ecx + 0xCu;  // 0078C4B0 add ecx, 0x0C
    return Jump(c, 0x0078C000);  // 0078C4B3 jmp 0x0078C000
}

// BroLvl_buchholz_ReleaseStringC_78C4C0 (0078C4C0): (ecx object) the script string at +0xC released (tail jump to ScriptString_Release) (the same code as BroLvl_prologue_ReleaseStringC, 0x0045A370, of PROLOGUE)
void BroLvl_buchholz_ReleaseStringC_78C4C0(X86Context& c) {
    c.ecx = c.ecx + 0xCu;  // 0078C4C0 add ecx, 0x0C
    return Jump(c, 0x0078C060);  // 0078C4C3 jmp 0x0078C060
}

// WordVector_Resize_BUCHHOLZ_78C630 (0078C630): (ecx vector {?, begin, end}, n, value; ret 8) resize: a size under n grown by n-size copies of value at the end (0x78C150); a size over n cut back to n (0x78B800) (the same code as WordVector_Resize_PROLOGUE, 0x0045F250, of PROLOGUE)
void WordVector_Resize_BUCHHOLZ_78C630(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x4u);  // 0078C630 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0078C635 jnz 0x0078C63B
        c.eax = 0u;  // 0078C637 xor eax, eax
        goto loc_0078C643;  // 0078C639 jmp 0x0078C643
    }
    c.eax = R32(c.ecx + 0x8u);  // 0078C63B mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0078C63E sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078C640 sar eax, 0x02
loc_0078C643:
    Push(c, c.esi);  // 0078C643 push esi
    c.esi = R32(c.esp + 0x8u);  // 0078C644 mov esi, [esp+0x08]
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 0078C64A push edi
    if (ua >= ub) goto loc_0078C673;  // 0078C64B jnb 0x0078C673
    if (c.edx == 0) {  // 0078C64F jnz 0x0078C655
        c.eax = 0u;  // 0078C651 xor eax, eax
        goto loc_0078C65D;  // 0078C653 jmp 0x0078C65D
    }
    c.eax = R32(c.ecx + 0x8u);  // 0078C655 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0078C658 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078C65A sar eax, 0x02
loc_0078C65D:
    c.edx = R32(c.ecx + 0x8u);  // 0078C65D mov edx, [ecx+0x08]
    c.edi = c.esp + 0x10u;  // 0078C660 lea edi, [esp+0x10]
    Push(c, c.edi);  // 0078C664 push edi
    c.esi = c.esi - c.eax;  // 0078C665 sub esi, eax
    Push(c, c.esi);  // 0078C667 push esi
    Push(c, c.edx);  // 0078C668 push edx
    CallAt(c, 0x0078C150, 0x0078C66E);  // 0078C669 call 0x0078C150
    c.edi = Pop(c);  // 0078C66E pop edi
    c.esi = Pop(c);  // 0078C66F pop esi
    return Ret(c, 0x8);  // 0078C670 ret 0x08
loc_0078C673:
    if (c.edx == 0) goto loc_0078C694;  // 0078C675 jz 0x0078C694
    c.edi = R32(c.ecx + 0x8u);  // 0078C677 mov edi, [ecx+0x08]
    c.eax = c.edi;  // 0078C67A mov eax, edi
    c.eax = c.eax - c.edx;  // 0078C67C sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0078C67E sar eax, 0x02
    if (c.esi >= c.eax) goto loc_0078C694;  // 0078C683 jnb 0x0078C694
    c.eax = c.edx + c.esi * 4;  // 0078C685 lea eax, [edx+esi*4]
    Push(c, c.edi);  // 0078C688 push edi
    Push(c, c.eax);  // 0078C689 push eax
    c.eax = c.esp + 0x14u;  // 0078C68A lea eax, [esp+0x14]
    Push(c, c.eax);  // 0078C68E push eax
    CallAt(c, 0x0078B800, 0x0078C694);  // 0078C68F call 0x0078B800
loc_0078C694:
    c.edi = Pop(c);  // 0078C694 pop edi
    c.esi = Pop(c);  // 0078C695 pop esi
    return Ret(c, 0x8);  // 0078C696 ret 0x08
}

// HashMap_Ctor_BUCHHOLZ (0078C6A0): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (0x78C3A0), +0x20 and +0x24 set to 1 (an SEH frame); returns the map (the same code as HashMap_Ctor_PROLOGUE, 0x0045F8B0, of PROLOGUE)
void HashMap_Ctor_BUCHHOLZ(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078C6A0 push 0xFFFFFFFF
    Push(c, 0x3696EBu);  // 0078C6A2 push 0x3696EB
    c.eax = R32(c.fs_base);  // 0078C6A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078C6AD push eax
    W32(c.fs_base, c.esp);  // 0078C6AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078C6B5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0078C6B6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0078C6BA push esi
    c.esi = c.ecx;  // 0078C6BB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0078C6BD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0078C6BF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0078C6C0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0078C6C2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0078C6C5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0078C6C7 mov [esp+0x08], esi
    CallAt(c, 0x0078AE80, 0x0078C6D0);  // 0078C6CB call 0x0078AE80
    W32(c.edi + 0x4u, c.eax);  // 0078C6D0 mov [edi+0x04], eax
    c.eax = 0u;  // 0078C6D3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0078C6D5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0078C6D8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0078C6DB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0078C6DF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0078C6E3 push eax
    Push(c, 0x9u);  // 0078C6E4 push 0x09
    c.ecx = c.esi + 0x10u;  // 0078C6E6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0078C6E9 mov [esp+0x24], edx
    CallAt(c, 0x0078C3A0, 0x0078C6F2);  // 0078C6ED call 0x0078C3A0
    c.ecx = R32(c.esp + 0xCu);  // 0078C6F2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0078C6F6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0078C6FB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0078C6FE mov [esi+0x24], eax
    c.edi = Pop(c);  // 0078C701 pop edi
    c.eax = c.esi;  // 0078C702 mov eax, esi
    c.esi = Pop(c);  // 0078C704 pop esi
    W32(c.fs_base, c.ecx);  // 0078C705 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078C70C add esp, 0x10
    return Ret(c, 0x8);  // 0078C70F ret 0x08
}

// HashMap_Ctor_BUCHHOLZ_78C720 (0078C720): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (0x78C3A0), +0x20 and +0x24 set to 1 (an SEH frame); returns the map (the same code as HashMap_Ctor_PROLOGUE, 0x0045F8B0, of PROLOGUE)
void HashMap_Ctor_BUCHHOLZ_78C720(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078C720 push 0xFFFFFFFF
    Push(c, 0x36970Bu);  // 0078C722 push 0x36970B
    c.eax = R32(c.fs_base);  // 0078C727 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078C72D push eax
    W32(c.fs_base, c.esp);  // 0078C72E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078C735 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0078C736 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0078C73A push esi
    c.esi = c.ecx;  // 0078C73B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0078C73D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0078C73F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0078C740 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0078C742 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0078C745 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0078C747 mov [esp+0x08], esi
    CallAt(c, 0x0078AE80, 0x0078C750);  // 0078C74B call 0x0078AE80
    W32(c.edi + 0x4u, c.eax);  // 0078C750 mov [edi+0x04], eax
    c.eax = 0u;  // 0078C753 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0078C755 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0078C758 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0078C75B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0078C75F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0078C763 push eax
    Push(c, 0x9u);  // 0078C764 push 0x09
    c.ecx = c.esi + 0x10u;  // 0078C766 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0078C769 mov [esp+0x24], edx
    CallAt(c, 0x0078C3A0, 0x0078C772);  // 0078C76D call 0x0078C3A0
    c.ecx = R32(c.esp + 0xCu);  // 0078C772 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0078C776 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0078C77B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0078C77E mov [esi+0x24], eax
    c.edi = Pop(c);  // 0078C781 pop edi
    c.eax = c.esi;  // 0078C782 mov eax, esi
    c.esi = Pop(c);  // 0078C784 pop esi
    W32(c.fs_base, c.ecx);  // 0078C785 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078C78C add esp, 0x10
    return Ret(c, 0x8);  // 0078C78F ret 0x08
}

// HashMap_Ctor_BUCHHOLZ_78C8B0 (0078C8B0): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (0x78C420), +0x20 and +0x24 set to 1 (an SEH frame); returns the map (the same code as HashMap_Ctor_PROLOGUE, 0x0045F8B0, of PROLOGUE)
void HashMap_Ctor_BUCHHOLZ_78C8B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078C8B0 push 0xFFFFFFFF
    Push(c, 0x3698ABu);  // 0078C8B2 push 0x3698AB
    c.eax = R32(c.fs_base);  // 0078C8B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078C8BD push eax
    W32(c.fs_base, c.esp);  // 0078C8BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078C8C5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0078C8C6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0078C8CA push esi
    c.esi = c.ecx;  // 0078C8CB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0078C8CD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0078C8CF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0078C8D0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0078C8D2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0078C8D5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0078C8D7 mov [esp+0x08], esi
    CallAt(c, 0x0078AE60, 0x0078C8E0);  // 0078C8DB call 0x0078AE60
    W32(c.edi + 0x4u, c.eax);  // 0078C8E0 mov [edi+0x04], eax
    c.eax = 0u;  // 0078C8E3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0078C8E5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0078C8E8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0078C8EB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0078C8EF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0078C8F3 push eax
    Push(c, 0x9u);  // 0078C8F4 push 0x09
    c.ecx = c.esi + 0x10u;  // 0078C8F6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0078C8F9 mov [esp+0x24], edx
    CallAt(c, 0x0078C420, 0x0078C902);  // 0078C8FD call 0x0078C420
    c.ecx = R32(c.esp + 0xCu);  // 0078C902 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0078C906 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0078C90B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0078C90E mov [esi+0x24], eax
    c.edi = Pop(c);  // 0078C911 pop edi
    c.eax = c.esi;  // 0078C912 mov eax, esi
    c.esi = Pop(c);  // 0078C914 pop esi
    W32(c.fs_base, c.ecx);  // 0078C915 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078C91C add esp, 0x10
    return Ret(c, 0x8);  // 0078C91F ret 0x08
}

// HashMap_Ctor_BUCHHOLZ_78C930 (0078C930): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (0x78C420), +0x20 and +0x24 set to 1 (an SEH frame); returns the map (the same code as HashMap_Ctor_PROLOGUE, 0x0045F8B0, of PROLOGUE)
void HashMap_Ctor_BUCHHOLZ_78C930(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078C930 push 0xFFFFFFFF
    Push(c, 0x3698CBu);  // 0078C932 push 0x3698CB
    c.eax = R32(c.fs_base);  // 0078C937 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078C93D push eax
    W32(c.fs_base, c.esp);  // 0078C93E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078C945 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0078C946 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0078C94A push esi
    c.esi = c.ecx;  // 0078C94B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0078C94D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0078C94F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0078C950 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0078C952 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0078C955 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0078C957 mov [esp+0x08], esi
    CallAt(c, 0x0078AE80, 0x0078C960);  // 0078C95B call 0x0078AE80
    W32(c.edi + 0x4u, c.eax);  // 0078C960 mov [edi+0x04], eax
    c.eax = 0u;  // 0078C963 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0078C965 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0078C968 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0078C96B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0078C96F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0078C973 push eax
    Push(c, 0x9u);  // 0078C974 push 0x09
    c.ecx = c.esi + 0x10u;  // 0078C976 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0078C979 mov [esp+0x24], edx
    CallAt(c, 0x0078C420, 0x0078C982);  // 0078C97D call 0x0078C420
    c.ecx = R32(c.esp + 0xCu);  // 0078C982 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0078C986 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0078C98B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0078C98E mov [esi+0x24], eax
    c.edi = Pop(c);  // 0078C991 pop edi
    c.eax = c.esi;  // 0078C992 mov eax, esi
    c.esi = Pop(c);  // 0078C994 pop esi
    W32(c.fs_base, c.ecx);  // 0078C995 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078C99C add esp, 0x10
    return Ret(c, 0x8);  // 0078C99F ret 0x08
}

// HashMap_CopyCtor_BUCHHOLZ (0078C9B0): (ecx map, src; ret 4) the traits byte copied from src, a node list head (NewListHead10), size and buckets zeroed, then HashMap_CopyFrom_PROLOGUE from src (an SEH frame); returns the map (the same code as HashMap_CopyCtor_PROLOGUE, 0x0045FF30, of PROLOGUE)
void HashMap_CopyCtor_BUCHHOLZ(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078C9B0 push 0xFFFFFFFF
    Push(c, 0x3698F6u);  // 0078C9B2 push 0x3698F6
    c.eax = R32(c.fs_base);  // 0078C9B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078C9BD push eax
    W32(c.fs_base, c.esp);  // 0078C9BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078C9C5 push ecx
    Push(c, c.ebx);  // 0078C9C6 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0078C9C7 mov ebx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0078C9CB mov al, byte ptr [ebx]
    Push(c, c.esi);  // 0078C9CD push esi
    c.esi = c.ecx;  // 0078C9CE mov esi, ecx
    Push(c, c.edi);  // 0078C9D0 push edi
    c.edi = c.esi + 0x4u;  // 0078C9D1 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0078C9D4 mov ecx, edi
    W32(c.esp + 0xCu, c.esi);  // 0078C9D6 mov [esp+0x0C], esi
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0078C9DA mov byte ptr [esi], al
    CallAt(c, 0x0078AE80, 0x0078C9E1);  // 0078C9DC call 0x0078AE80
    W32(c.edi + 0x4u, c.eax);  // 0078C9E1 mov [edi+0x04], eax
    c.eax = 0u;  // 0078C9E4 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0078C9E6 mov [edi+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 0078C9E9 mov [esp+0x18], eax
    W32(c.esi + 0x14u, c.eax);  // 0078C9ED mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 0078C9F0 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 0078C9F3 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 0078C9F6 push ebx
    c.ecx = c.esi;  // 0078C9F7 mov ecx, esi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0078C9F9 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0078C7A0, 0x0078CA03);  // 0078C9FE call 0x0078C7A0
    c.ecx = R32(c.esp + 0x10u);  // 0078CA03 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0078CA07 pop edi
    c.eax = c.esi;  // 0078CA08 mov eax, esi
    c.esi = Pop(c);  // 0078CA0A pop esi
    c.ebx = Pop(c);  // 0078CA0B pop ebx
    W32(c.fs_base, c.ecx);  // 0078CA0C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078CA13 add esp, 0x10
    return Ret(c, 0x4);  // 0078CA16 ret 0x04
}

// HashMap_CopyCtor_BUCHHOLZ_78CB30 (0078CB30): (ecx map, src; ret 4) the traits byte copied from src, a node list head (NewListHead10), size and buckets zeroed, then HashMap_CopyFrom_PROLOGUE from src (an SEH frame); returns the map (the same code as HashMap_CopyCtor_PROLOGUE, 0x0045FF30, of PROLOGUE)
void HashMap_CopyCtor_BUCHHOLZ_78CB30(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078CB30 push 0xFFFFFFFF
    Push(c, 0x369926u);  // 0078CB32 push 0x369926
    c.eax = R32(c.fs_base);  // 0078CB37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078CB3D push eax
    W32(c.fs_base, c.esp);  // 0078CB3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078CB45 push ecx
    Push(c, c.ebx);  // 0078CB46 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0078CB47 mov ebx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0078CB4B mov al, byte ptr [ebx]
    Push(c, c.esi);  // 0078CB4D push esi
    c.esi = c.ecx;  // 0078CB4E mov esi, ecx
    Push(c, c.edi);  // 0078CB50 push edi
    c.edi = c.esi + 0x4u;  // 0078CB51 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0078CB54 mov ecx, edi
    W32(c.esp + 0xCu, c.esi);  // 0078CB56 mov [esp+0x0C], esi
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0078CB5A mov byte ptr [esi], al
    CallAt(c, 0x0078AE80, 0x0078CB61);  // 0078CB5C call 0x0078AE80
    W32(c.edi + 0x4u, c.eax);  // 0078CB61 mov [edi+0x04], eax
    c.eax = 0u;  // 0078CB64 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0078CB66 mov [edi+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 0078CB69 mov [esp+0x18], eax
    W32(c.esi + 0x14u, c.eax);  // 0078CB6D mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 0078CB70 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 0078CB73 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 0078CB76 push ebx
    c.ecx = c.esi;  // 0078CB77 mov ecx, esi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0078CB79 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0078C7A0, 0x0078CB83);  // 0078CB7E call 0x0078C7A0
    c.ecx = R32(c.esp + 0x10u);  // 0078CB83 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0078CB87 pop edi
    c.eax = c.esi;  // 0078CB88 mov eax, esi
    c.esi = Pop(c);  // 0078CB8A pop esi
    c.ebx = Pop(c);  // 0078CB8B pop ebx
    W32(c.fs_base, c.ecx);  // 0078CB8C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078CB93 add esp, 0x10
    return Ret(c, 0x4);  // 0078CB96 ret 0x04
}

// HashMap_CopyCtor_BUCHHOLZ_78D290 (0078D290): (ecx map, src; ret 4) the traits byte copied from src, a node list head (NewListHead10), size and buckets zeroed, then HashMap_CopyFrom_PROLOGUE from src (an SEH frame); returns the map (the same code as HashMap_CopyCtor_PROLOGUE, 0x0045FF30, of PROLOGUE)
void HashMap_CopyCtor_BUCHHOLZ_78D290(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078D290 push 0xFFFFFFFF
    Push(c, 0x369946u);  // 0078D292 push 0x369946
    c.eax = R32(c.fs_base);  // 0078D297 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078D29D push eax
    W32(c.fs_base, c.esp);  // 0078D29E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078D2A5 push ecx
    Push(c, c.ebx);  // 0078D2A6 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0078D2A7 mov ebx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0078D2AB mov al, byte ptr [ebx]
    Push(c, c.esi);  // 0078D2AD push esi
    c.esi = c.ecx;  // 0078D2AE mov esi, ecx
    Push(c, c.edi);  // 0078D2B0 push edi
    c.edi = c.esi + 0x4u;  // 0078D2B1 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0078D2B4 mov ecx, edi
    W32(c.esp + 0xCu, c.esi);  // 0078D2B6 mov [esp+0x0C], esi
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0078D2BA mov byte ptr [esi], al
    CallAt(c, 0x0078AE60, 0x0078D2C1);  // 0078D2BC call 0x0078AE60
    W32(c.edi + 0x4u, c.eax);  // 0078D2C1 mov [edi+0x04], eax
    c.eax = 0u;  // 0078D2C4 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0078D2C6 mov [edi+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 0078D2C9 mov [esp+0x18], eax
    W32(c.esi + 0x14u, c.eax);  // 0078D2CD mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 0078D2D0 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 0078D2D3 mov [esi+0x1C], eax
    Push(c, c.ebx);  // 0078D2D6 push ebx
    c.ecx = c.esi;  // 0078D2D7 mov ecx, esi
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0078D2D9 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0078CA20, 0x0078D2E3);  // 0078D2DE call 0x0078CA20
    c.ecx = R32(c.esp + 0x10u);  // 0078D2E3 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0078D2E7 pop edi
    c.eax = c.esi;  // 0078D2E8 mov eax, esi
    c.esi = Pop(c);  // 0078D2EA pop esi
    c.ebx = Pop(c);  // 0078D2EB pop ebx
    W32(c.fs_base, c.ecx);  // 0078D2EC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078D2F3 add esp, 0x10
    return Ret(c, 0x4);  // 0078D2F6 ret 0x04
}

// HashMap_Index_BUCHHOLZ_13 (0078D300): (ecx map; key*; ret 4) the address of the value for *key (HashMap_Find_PROLOGUE), inserted first with 0 (HashMap_Insert_PROLOGUE_2) when missing (the same code as HashMap_Index_PROLOGUE_13, 0x00461030, of PROLOGUE)
void HashMap_Index_BUCHHOLZ_13(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0078D300 sub esp, 0x10
    Push(c, c.esi);  // 0078D303 push esi
    Push(c, c.edi);  // 0078D304 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 0078D305 mov edi, [esp+0x1C]
    Push(c, c.edi);  // 0078D309 push edi
    c.eax = c.esp + 0x20u;  // 0078D30A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0078D30E push eax
    c.esi = c.ecx;  // 0078D30F mov esi, ecx
    CallAt(c, 0x0078B600, 0x0078D316);  // 0078D311 call 0x0078B600
    c.eax = R32(c.esp + 0x1Cu);  // 0078D316 mov eax, [esp+0x1C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0078D31D jnz 0x0078D340
        c.ecx = R32(c.edi);  // 0078D31F mov ecx, [edi]
        c.edx = c.esp + 0x8u;  // 0078D321 lea edx, [esp+0x08]
        Push(c, c.edx);  // 0078D325 push edx
        c.eax = c.esp + 0x14u;  // 0078D326 lea eax, [esp+0x14]
        W32(c.esp + 0xCu, c.ecx);  // 0078D32A mov [esp+0x0C], ecx
        Push(c, c.eax);  // 0078D32E push eax
        c.ecx = c.esi;  // 0078D32F mov ecx, esi
        W32(c.esp + 0x14u, 0x0u);  // 0078D331 mov dword ptr [esp+0x14], 0x00
        CallAt(c, 0x0078CBA0, 0x0078D33E);  // 0078D339 call 0x0078CBA0
        c.eax = R32(c.eax);  // 0078D33E mov eax, [eax]
    }
    c.edi = Pop(c);  // 0078D340 pop edi
    c.eax = c.eax + 0xCu;  // 0078D341 add eax, 0x0C
    c.esi = Pop(c);  // 0078D344 pop esi
    c.esp = c.esp + 0x10u;  // 0078D345 add esp, 0x10
    return Ret(c, 0x4);  // 0078D348 ret 0x04
}

// HashMap_Index_BUCHHOLZ_14 (0078D440): (ecx map; key*; ret 4) the address of the value for *key (HashMap_Find_PROLOGUE), inserted first with the default word at 0x922EB4 (HashMap_Insert_PROLOGUE_2) when missing (the same code as HashMap_Index_PROLOGUE_14, 0x00460F80, of PROLOGUE)
void HashMap_Index_BUCHHOLZ_14(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0078D440 sub esp, 0x10
    Push(c, c.esi);  // 0078D443 push esi
    Push(c, c.edi);  // 0078D444 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 0078D445 mov edi, [esp+0x1C]
    Push(c, c.edi);  // 0078D449 push edi
    c.eax = c.esp + 0x20u;  // 0078D44A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0078D44E push eax
    c.esi = c.ecx;  // 0078D44F mov esi, ecx
    CallAt(c, 0x0078B560, 0x0078D456);  // 0078D451 call 0x0078B560
    c.eax = R32(c.esp + 0x1Cu);  // 0078D456 mov eax, [esp+0x1C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0078D45D jnz 0x0078D482
        c.ecx = R32(c.edi);  // 0078D45F mov ecx, [edi]
        c.edx = R32(0x922EB4u);  // 0078D461 mov edx, [0x00922EB4]
        W32(c.esp + 0x8u, c.ecx);  // 0078D467 mov [esp+0x08], ecx
        c.eax = c.esp + 0x8u;  // 0078D46B lea eax, [esp+0x08]
        Push(c, c.eax);  // 0078D46F push eax
        c.ecx = c.esp + 0x14u;  // 0078D470 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0078D474 push ecx
        c.ecx = c.esi;  // 0078D475 mov ecx, esi
        W32(c.esp + 0x14u, c.edx);  // 0078D477 mov [esp+0x14], edx
        CallAt(c, 0x0078D040, 0x0078D480);  // 0078D47B call 0x0078D040
        c.eax = R32(c.eax);  // 0078D480 mov eax, [eax]
    }
    c.edi = Pop(c);  // 0078D482 pop edi
    c.eax = c.eax + 0xCu;  // 0078D483 add eax, 0x0C
    c.esi = Pop(c);  // 0078D486 pop esi
    c.esp = c.esp + 0x10u;  // 0078D487 add esp, 0x10
    return Ret(c, 0x4);  // 0078D48A ret 0x04
}

// std_list_Clear_BUCHHOLZ_78D500 (0078D500): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (0x78C4A0) and the node freed (0x2F5E10), walking until the head comes round (the same code as std_list_Clear_PROLOGUE_45E540, 0x0045E540, of PROLOGUE)
void std_list_Clear_BUCHHOLZ_78D500(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0078D500 push esi
    Push(c, c.edi);  // 0078D501 push edi
    c.edi = c.ecx;  // 0078D502 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 0078D504 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 0078D507 mov esi, [eax]
    W32(c.eax, c.eax);  // 0078D509 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 0078D50B mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 0078D50E mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 0078D514 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_0078D53C;  // 0078D51B jz 0x0078D53C
    Push(c, c.ebx);  // 0078D51D push ebx
    c.edi = c.edi;  // 0078D51E mov edi, edi
loc_0078D520:
    c.ebx = R32(c.esi);  // 0078D520 mov ebx, [esi]
    c.ecx = c.esi;  // 0078D522 mov ecx, esi
    CallAt(c, 0x0078C4A0, 0x0078D529);  // 0078D524 call 0x0078C4A0
    Push(c, c.esi);  // 0078D529 push esi
    CallAt(c, 0x002F5E10, 0x0078D52F);  // 0078D52A call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 0078D52F mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 0078D532 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 0078D537 mov esi, ebx
    if (ua != ub) goto loc_0078D520;  // 0078D539 jnz 0x0078D520
    c.ebx = Pop(c);  // 0078D53B pop ebx
loc_0078D53C:
    c.edi = Pop(c);  // 0078D53C pop edi
    c.esi = Pop(c);  // 0078D53D pop esi
    return Ret(c);  // 0078D53E ret
}

// std_list_Clear_BUCHHOLZ_78D540 (0078D540): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (0x78C4B0) and the node freed (0x2F5E10), walking until the head comes round (the same code as std_list_Clear_PROLOGUE_45E540, 0x0045E540, of PROLOGUE)
void std_list_Clear_BUCHHOLZ_78D540(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0078D540 push esi
    Push(c, c.edi);  // 0078D541 push edi
    c.edi = c.ecx;  // 0078D542 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 0078D544 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 0078D547 mov esi, [eax]
    W32(c.eax, c.eax);  // 0078D549 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 0078D54B mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 0078D54E mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 0078D554 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_0078D57C;  // 0078D55B jz 0x0078D57C
    Push(c, c.ebx);  // 0078D55D push ebx
    c.edi = c.edi;  // 0078D55E mov edi, edi
loc_0078D560:
    c.ebx = R32(c.esi);  // 0078D560 mov ebx, [esi]
    c.ecx = c.esi;  // 0078D562 mov ecx, esi
    CallAt(c, 0x0078C4B0, 0x0078D569);  // 0078D564 call 0x0078C4B0
    Push(c, c.esi);  // 0078D569 push esi
    CallAt(c, 0x002F5E10, 0x0078D56F);  // 0078D56A call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 0078D56F mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 0078D572 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 0078D577 mov esi, ebx
    if (ua != ub) goto loc_0078D560;  // 0078D579 jnz 0x0078D560
    c.ebx = Pop(c);  // 0078D57B pop ebx
loc_0078D57C:
    c.edi = Pop(c);  // 0078D57C pop edi
    c.esi = Pop(c);  // 0078D57D pop esi
    return Ret(c);  // 0078D57E ret
}

// std_list_Clear_BUCHHOLZ_78D580 (0078D580): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (0x78C4C0) and the node freed (0x2F5E10), walking until the head comes round (the same code as std_list_Clear_PROLOGUE_45E540, 0x0045E540, of PROLOGUE)
void std_list_Clear_BUCHHOLZ_78D580(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0078D580 push esi
    Push(c, c.edi);  // 0078D581 push edi
    c.edi = c.ecx;  // 0078D582 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 0078D584 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 0078D587 mov esi, [eax]
    W32(c.eax, c.eax);  // 0078D589 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 0078D58B mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 0078D58E mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 0078D594 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_0078D5BC;  // 0078D59B jz 0x0078D5BC
    Push(c, c.ebx);  // 0078D59D push ebx
    c.edi = c.edi;  // 0078D59E mov edi, edi
loc_0078D5A0:
    c.ebx = R32(c.esi);  // 0078D5A0 mov ebx, [esi]
    c.ecx = c.esi;  // 0078D5A2 mov ecx, esi
    CallAt(c, 0x0078C4C0, 0x0078D5A9);  // 0078D5A4 call 0x0078C4C0
    Push(c, c.esi);  // 0078D5A9 push esi
    CallAt(c, 0x002F5E10, 0x0078D5AF);  // 0078D5AA call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 0078D5AF mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 0078D5B2 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 0078D5B7 mov esi, ebx
    if (ua != ub) goto loc_0078D5A0;  // 0078D5B9 jnz 0x0078D5A0
    c.ebx = Pop(c);  // 0078D5BB pop ebx
loc_0078D5BC:
    c.edi = Pop(c);  // 0078D5BC pop edi
    c.esi = Pop(c);  // 0078D5BD pop esi
    return Ret(c);  // 0078D5BE ret
}

// std_list_BuyNodeHashMap_BUCHHOLZ_78D680 (0078D680): (next, prev, pair*; ret 0xC) a 0x34-byte list node allocated (0x2FB3D0, in an SEH frame); when it is not null: next and prev stored, the key word copied to +8 and the hash map value copy-built at +0xC from pair+4 (0x78D290); returns the node (the same code as std_list_BuyNodeHashMap_PROLOGUE_461510, 0x00461510, of PROLOGUE)
void std_list_BuyNodeHashMap_BUCHHOLZ_78D680(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0078D680 push ebp
    c.ebp = c.esp;  // 0078D681 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0078D683 push 0xFFFFFFFF
    Push(c, 0x3699A1u);  // 0078D685 push 0x3699A1
    c.eax = R32(c.fs_base);  // 0078D68A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078D690 push eax
    W32(c.fs_base, c.esp);  // 0078D691 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0078D698 sub esp, 0x0C
    Push(c, c.ebx);  // 0078D69B push ebx
    Push(c, c.esi);  // 0078D69C push esi
    Push(c, c.edi);  // 0078D69D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0078D69E mov [ebp-0x10], esp
    Push(c, 0x4u);  // 0078D6A1 push 0x04
    Push(c, 0x34u);  // 0078D6A3 push 0x34
    CallAt(c, 0x002FB3D0, 0x0078D6AA);  // 0078D6A5 call 0x002FB3D0
    c.esi = c.eax;  // 0078D6AA mov esi, eax
    c.esp = c.esp + 0x8u;  // 0078D6AC add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0078D6AF mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0078D6B2 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 0078D6B9 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0078D6BE mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 0078D6C2 jz 0x0078D6E3
        c.eax = R32(c.ebp + 0x8u);  // 0078D6C4 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0078D6C7 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0078D6CA mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0078D6CC mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0078D6CF mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 0078D6D2 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 0078D6D4 add eax, 0x04
        c.ecx = c.esi + 0xCu;  // 0078D6D7 lea ecx, [esi+0x0C]
        Push(c, c.eax);  // 0078D6DA push eax
        W32(c.esi + 0x8u, c.edx);  // 0078D6DB mov [esi+0x08], edx
        CallAt(c, 0x0078D290, 0x0078D6E3);  // 0078D6DE call 0x0078D290
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0078D6E3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0078D6E6 pop edi
    c.eax = c.esi;  // 0078D6E7 mov eax, esi
    c.esi = Pop(c);  // 0078D6E9 pop esi
    W32(c.fs_base, c.ecx);  // 0078D6EA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078D6F1 pop ebx
    c.esp = c.ebp;  // 0078D6F2 mov esp, ebp
    c.ebp = Pop(c);  // 0078D6F4 pop ebp
    return Ret(c, 0xC);  // 0078D6F5 ret 0x0C
}

// std_list_BuyNodeHashMap_BUCHHOLZ_78D710 (0078D710): (next, prev, pair*; ret 0xC) a 0x34-byte list node allocated (0x2FB3D0, in an SEH frame); when it is not null: next and prev stored, the key word copied to +8 and the hash map value copy-built at +0xC from pair+4 (0x78CB30); returns the node (the same code as std_list_BuyNodeHashMap_PROLOGUE_461510, 0x00461510, of PROLOGUE)
void std_list_BuyNodeHashMap_BUCHHOLZ_78D710(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0078D710 push ebp
    c.ebp = c.esp;  // 0078D711 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0078D713 push 0xFFFFFFFF
    Push(c, 0x3699C1u);  // 0078D715 push 0x3699C1
    c.eax = R32(c.fs_base);  // 0078D71A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078D720 push eax
    W32(c.fs_base, c.esp);  // 0078D721 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0078D728 sub esp, 0x0C
    Push(c, c.ebx);  // 0078D72B push ebx
    Push(c, c.esi);  // 0078D72C push esi
    Push(c, c.edi);  // 0078D72D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0078D72E mov [ebp-0x10], esp
    Push(c, 0x4u);  // 0078D731 push 0x04
    Push(c, 0x34u);  // 0078D733 push 0x34
    CallAt(c, 0x002FB3D0, 0x0078D73A);  // 0078D735 call 0x002FB3D0
    c.esi = c.eax;  // 0078D73A mov esi, eax
    c.esp = c.esp + 0x8u;  // 0078D73C add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0078D73F mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0078D742 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 0078D749 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0078D74E mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 0078D752 jz 0x0078D773
        c.eax = R32(c.ebp + 0x8u);  // 0078D754 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0078D757 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0078D75A mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0078D75C mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0078D75F mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 0078D762 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 0078D764 add eax, 0x04
        c.ecx = c.esi + 0xCu;  // 0078D767 lea ecx, [esi+0x0C]
        Push(c, c.eax);  // 0078D76A push eax
        W32(c.esi + 0x8u, c.edx);  // 0078D76B mov [esi+0x08], edx
        CallAt(c, 0x0078CB30, 0x0078D773);  // 0078D76E call 0x0078CB30
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0078D773 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0078D776 pop edi
    c.eax = c.esi;  // 0078D777 mov eax, esi
    c.esi = Pop(c);  // 0078D779 pop esi
    W32(c.fs_base, c.ecx);  // 0078D77A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078D781 pop ebx
    c.esp = c.ebp;  // 0078D782 mov esp, ebp
    c.ebp = Pop(c);  // 0078D784 pop ebp
    return Ret(c, 0xC);  // 0078D785 ret 0x0C
}

// HashMap_Dtor_BUCHHOLZ_78D830 (0078D830): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x0045e540) and the list head freed (an SEH frame) (the same code as HashMap_Dtor_PROLOGUE, 0x0045EBE0, of PROLOGUE)
void HashMap_Dtor_BUCHHOLZ_78D830(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0078D830 push 0xFFFFFFFF
    Push(c, 0x3699FBu);  // 0078D832 push 0x3699FB
    c.eax = R32(c.fs_base);  // 0078D837 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078D83D push eax
    W32(c.fs_base, c.esp);  // 0078D83E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078D845 push ecx
    Push(c, c.esi);  // 0078D846 push esi
    c.esi = c.ecx;  // 0078D847 mov esi, ecx
    Push(c, c.edi);  // 0078D849 push edi
    W32(c.esp + 0x8u, c.esi);  // 0078D84A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 0078D84E mov eax, [esi+0x14]
    c.edi = 0u;  // 0078D851 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 0078D855 mov [esp+0x14], edi
    if (ua != ub) {  // 0078D859 jz 0x0078D864
        Push(c, c.eax);  // 0078D85B push eax
        CallAt(c, 0x002F5E10, 0x0078D861);  // 0078D85C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0078D861 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 0078D864 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 0078D867 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 0078D86A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 0078D86D add esi, 0x04
    c.ecx = c.esi;  // 0078D870 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0078D872 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0078D500, 0x0078D87F);  // 0078D87A call 0x0078D500
    c.eax = R32(c.esi + 0x4u);  // 0078D87F mov eax, [esi+0x04]
    Push(c, c.eax);  // 0078D882 push eax
    CallAt(c, 0x002F5E10, 0x0078D888);  // 0078D883 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 0078D888 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0078D88C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 0078D88F mov [esi+0x04], edi
    c.edi = Pop(c);  // 0078D892 pop edi
    c.esi = Pop(c);  // 0078D893 pop esi
    W32(c.fs_base, c.ecx);  // 0078D894 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078D89B add esp, 0x10
    return Ret(c);  // 0078D89E ret
}

// HashMap_Dtor_BUCHHOLZ_78D8A0 (0078D8A0): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x0045e540) and the list head freed (an SEH frame) (the same code as HashMap_Dtor_PROLOGUE, 0x0045EBE0, of PROLOGUE)
void HashMap_Dtor_BUCHHOLZ_78D8A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0078D8A0 push 0xFFFFFFFF
    Push(c, 0x369A1Bu);  // 0078D8A2 push 0x369A1B
    c.eax = R32(c.fs_base);  // 0078D8A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078D8AD push eax
    W32(c.fs_base, c.esp);  // 0078D8AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078D8B5 push ecx
    Push(c, c.esi);  // 0078D8B6 push esi
    c.esi = c.ecx;  // 0078D8B7 mov esi, ecx
    Push(c, c.edi);  // 0078D8B9 push edi
    W32(c.esp + 0x8u, c.esi);  // 0078D8BA mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 0078D8BE mov eax, [esi+0x14]
    c.edi = 0u;  // 0078D8C1 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 0078D8C5 mov [esp+0x14], edi
    if (ua != ub) {  // 0078D8C9 jz 0x0078D8D4
        Push(c, c.eax);  // 0078D8CB push eax
        CallAt(c, 0x002F5E10, 0x0078D8D1);  // 0078D8CC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0078D8D1 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 0078D8D4 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 0078D8D7 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 0078D8DA mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 0078D8DD add esi, 0x04
    c.ecx = c.esi;  // 0078D8E0 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0078D8E2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0078D540, 0x0078D8EF);  // 0078D8EA call 0x0078D540
    c.eax = R32(c.esi + 0x4u);  // 0078D8EF mov eax, [esi+0x04]
    Push(c, c.eax);  // 0078D8F2 push eax
    CallAt(c, 0x002F5E10, 0x0078D8F8);  // 0078D8F3 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 0078D8F8 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0078D8FC add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 0078D8FF mov [esi+0x04], edi
    c.edi = Pop(c);  // 0078D902 pop edi
    c.esi = Pop(c);  // 0078D903 pop esi
    W32(c.fs_base, c.ecx);  // 0078D904 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078D90B add esp, 0x10
    return Ret(c);  // 0078D90E ret
}

// HashMap_Dtor_BUCHHOLZ_78D910 (0078D910): (ecx map) its bucket block (+0x14) freed (Scr_Free) and +0x14 to +0x1C zeroed, its nodes cleared (0x0045e540) and the list head freed (an SEH frame) (the same code as HashMap_Dtor_PROLOGUE, 0x0045EBE0, of PROLOGUE)
void HashMap_Dtor_BUCHHOLZ_78D910(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0078D910 push 0xFFFFFFFF
    Push(c, 0x369A3Bu);  // 0078D912 push 0x369A3B
    c.eax = R32(c.fs_base);  // 0078D917 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078D91D push eax
    W32(c.fs_base, c.esp);  // 0078D91E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078D925 push ecx
    Push(c, c.esi);  // 0078D926 push esi
    c.esi = c.ecx;  // 0078D927 mov esi, ecx
    Push(c, c.edi);  // 0078D929 push edi
    W32(c.esp + 0x8u, c.esi);  // 0078D92A mov [esp+0x08], esi
    c.eax = R32(c.esi + 0x14u);  // 0078D92E mov eax, [esi+0x14]
    c.edi = 0u;  // 0078D931 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 0078D935 mov [esp+0x14], edi
    if (ua != ub) {  // 0078D939 jz 0x0078D944
        Push(c, c.eax);  // 0078D93B push eax
        CallAt(c, 0x002F5E10, 0x0078D941);  // 0078D93C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0078D941 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 0078D944 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 0078D947 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 0078D94A mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 0078D94D add esi, 0x04
    c.ecx = c.esi;  // 0078D950 mov ecx, esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0078D952 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0078D580, 0x0078D95F);  // 0078D95A call 0x0078D580
    c.eax = R32(c.esi + 0x4u);  // 0078D95F mov eax, [esi+0x04]
    Push(c, c.eax);  // 0078D962 push eax
    CallAt(c, 0x002F5E10, 0x0078D968);  // 0078D963 call 0x002F5E10
    c.ecx = R32(c.esp + 0x10u);  // 0078D968 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0078D96C add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 0078D96F mov [esi+0x04], edi
    c.edi = Pop(c);  // 0078D972 pop edi
    c.esi = Pop(c);  // 0078D973 pop esi
    W32(c.fs_base, c.ecx);  // 0078D974 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078D97B add esp, 0x10
    return Ret(c);  // 0078D97E ret
}

// HashMap_Ctor_BUCHHOLZ_78D980 (0078D980): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (0x78C3A0), +0x20 and +0x24 set to 1 (an SEH frame); returns the map (the same code as HashMap_Ctor_PROLOGUE, 0x0045F8B0, of PROLOGUE)
void HashMap_Ctor_BUCHHOLZ_78D980(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078D980 push 0xFFFFFFFF
    Push(c, 0x3699FBu);  // 0078D982 push 0x3699FB
    c.eax = R32(c.fs_base);  // 0078D987 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078D98D push eax
    W32(c.fs_base, c.esp);  // 0078D98E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078D995 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0078D996 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0078D99A push esi
    c.esi = c.ecx;  // 0078D99B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0078D99D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0078D99F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0078D9A0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0078D9A2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0078D9A5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0078D9A7 mov [esp+0x08], esi
    CallAt(c, 0x0078AE20, 0x0078D9B0);  // 0078D9AB call 0x0078AE20
    W32(c.edi + 0x4u, c.eax);  // 0078D9B0 mov [edi+0x04], eax
    c.eax = 0u;  // 0078D9B3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0078D9B5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0078D9B8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0078D9BB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0078D9BF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0078D9C3 push eax
    Push(c, 0x9u);  // 0078D9C4 push 0x09
    c.ecx = c.esi + 0x10u;  // 0078D9C6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0078D9C9 mov [esp+0x24], edx
    CallAt(c, 0x0078C3A0, 0x0078D9D2);  // 0078D9CD call 0x0078C3A0
    c.ecx = R32(c.esp + 0xCu);  // 0078D9D2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0078D9D6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0078D9DB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0078D9DE mov [esi+0x24], eax
    c.edi = Pop(c);  // 0078D9E1 pop edi
    c.eax = c.esi;  // 0078D9E2 mov eax, esi
    c.esi = Pop(c);  // 0078D9E4 pop esi
    W32(c.fs_base, c.ecx);  // 0078D9E5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078D9EC add esp, 0x10
    return Ret(c, 0x8);  // 0078D9EF ret 0x08
}

// HashMap_Ctor_BUCHHOLZ_78DA00 (0078DA00): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (0x78C3A0), +0x20 and +0x24 set to 1 (an SEH frame); returns the map (the same code as HashMap_Ctor_PROLOGUE, 0x0045F8B0, of PROLOGUE)
void HashMap_Ctor_BUCHHOLZ_78DA00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078DA00 push 0xFFFFFFFF
    Push(c, 0x369A1Bu);  // 0078DA02 push 0x369A1B
    c.eax = R32(c.fs_base);  // 0078DA07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078DA0D push eax
    W32(c.fs_base, c.esp);  // 0078DA0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078DA15 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0078DA16 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0078DA1A push esi
    c.esi = c.ecx;  // 0078DA1B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0078DA1D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0078DA1F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0078DA20 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0078DA22 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0078DA25 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0078DA27 mov [esp+0x08], esi
    CallAt(c, 0x0078AE40, 0x0078DA30);  // 0078DA2B call 0x0078AE40
    W32(c.edi + 0x4u, c.eax);  // 0078DA30 mov [edi+0x04], eax
    c.eax = 0u;  // 0078DA33 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0078DA35 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0078DA38 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0078DA3B mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0078DA3F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0078DA43 push eax
    Push(c, 0x9u);  // 0078DA44 push 0x09
    c.ecx = c.esi + 0x10u;  // 0078DA46 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0078DA49 mov [esp+0x24], edx
    CallAt(c, 0x0078C3A0, 0x0078DA52);  // 0078DA4D call 0x0078C3A0
    c.ecx = R32(c.esp + 0xCu);  // 0078DA52 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0078DA56 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0078DA5B mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0078DA5E mov [esi+0x24], eax
    c.edi = Pop(c);  // 0078DA61 pop edi
    c.eax = c.esi;  // 0078DA62 mov eax, esi
    c.esi = Pop(c);  // 0078DA64 pop esi
    W32(c.fs_base, c.ecx);  // 0078DA65 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078DA6C add esp, 0x10
    return Ret(c, 0x8);  // 0078DA6F ret 0x08
}

// HashMap_Ctor_BUCHHOLZ_78DA80 (0078DA80): (ecx map, traits*, ...; ret 8) an empty hash map: the traits byte copied, a node list head (NewListHead10), size 0, 9 buckets each the list head (0x78C3A0), +0x20 and +0x24 set to 1 (an SEH frame); returns the map (the same code as HashMap_Ctor_PROLOGUE, 0x0045F8B0, of PROLOGUE)
void HashMap_Ctor_BUCHHOLZ_78DA80(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0078DA80 push 0xFFFFFFFF
    Push(c, 0x369A3Bu);  // 0078DA82 push 0x369A3B
    c.eax = R32(c.fs_base);  // 0078DA87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078DA8D push eax
    W32(c.fs_base, c.esp);  // 0078DA8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078DA95 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0078DA96 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0078DA9A push esi
    c.esi = c.ecx;  // 0078DA9B mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0078DA9D mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0078DA9F push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0078DAA0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0078DAA2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0078DAA5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0078DAA7 mov [esp+0x08], esi
    CallAt(c, 0x0078AEA0, 0x0078DAB0);  // 0078DAAB call 0x0078AEA0
    W32(c.edi + 0x4u, c.eax);  // 0078DAB0 mov [edi+0x04], eax
    c.eax = 0u;  // 0078DAB3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0078DAB5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0078DAB8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0078DABB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0078DABF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0078DAC3 push eax
    Push(c, 0x9u);  // 0078DAC4 push 0x09
    c.ecx = c.esi + 0x10u;  // 0078DAC6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0078DAC9 mov [esp+0x24], edx
    CallAt(c, 0x0078C3A0, 0x0078DAD2);  // 0078DACD call 0x0078C3A0
    c.ecx = R32(c.esp + 0xCu);  // 0078DAD2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0078DAD6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0078DADB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0078DADE mov [esi+0x24], eax
    c.edi = Pop(c);  // 0078DAE1 pop edi
    c.eax = c.esi;  // 0078DAE2 mov eax, esi
    c.esi = Pop(c);  // 0078DAE4 pop esi
    W32(c.fs_base, c.ecx);  // 0078DAE5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078DAEC add esp, 0x10
    return Ret(c, 0x8);  // 0078DAEF ret 0x08
}

// HashMap_Index_BUCHHOLZ_78E280 (0078E280): (ecx map, key*; ret 4) operator[]: the key looked up (0x78B600); when the found node is the end (+8), a pair of the key and an empty map (0x78C8B0, copied with 0x78D290) inserted (0x78DB90) and both temporaries destroyed (0x45FE40); returns the address of the node's value (node+0xC) (the same code as HashMap_Index_PROLOGUE_463D00, 0x00463D00, of PROLOGUE)
void HashMap_Index_BUCHHOLZ_78E280(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0078E280 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0078E286 push 0xFFFFFFFF
    Push(c, 0x369A80u);  // 0078E288 push 0x369A80
    Push(c, c.eax);  // 0078E28D push eax
    W32(c.fs_base, c.esp);  // 0078E28E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 0078E295 sub esp, 0x5C
    Push(c, c.esi);  // 0078E298 push esi
    Push(c, c.edi);  // 0078E299 push edi
    c.edi = R32(c.esp + 0x74u);  // 0078E29A mov edi, [esp+0x74]
    Push(c, c.edi);  // 0078E29E push edi
    c.eax = c.esp + 0x78u;  // 0078E29F lea eax, [esp+0x78]
    Push(c, c.eax);  // 0078E2A3 push eax
    c.esi = c.ecx;  // 0078E2A4 mov esi, ecx
    CallAt(c, 0x0078B600, 0x0078E2AB);  // 0078E2A6 call 0x0078B600
    c.eax = R32(c.esi + 0x8u);  // 0078E2AB mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x74u);  // 0078E2AE mov ecx, [esp+0x74]
    if (c.ecx == c.eax) {  // 0078E2B4 jnz 0x0078E332
        c.ecx = c.esp + 0x74u;  // 0078E2B6 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 0078E2BA push ecx
        c.edx = c.esp + 0x78u;  // 0078E2BB lea edx, [esp+0x78]
        Push(c, c.edx);  // 0078E2BF push edx
        c.ecx = c.esp + 0x18u;  // 0078E2C0 lea ecx, [esp+0x18]
        CallAt(c, 0x0078C8B0, 0x0078E2C9);  // 0078E2C4 call 0x0078C8B0
        c.eax = R32(c.edi);  // 0078E2C9 mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 0078E2CB lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0078E2CF push ecx
        c.ecx = c.esp + 0x40u;  // 0078E2D0 lea ecx, [esp+0x40]
        W32(c.esp + 0x70u, 0x0u);  // 0078E2D4 mov dword ptr [esp+0x70], 0x00
        W32(c.esp + 0x3Cu, c.eax);  // 0078E2DC mov [esp+0x3C], eax
        CallAt(c, 0x0078D290, 0x0078E2E5);  // 0078E2E0 call 0x0078D290
        c.edx = c.esp + 0x38u;  // 0078E2E5 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0078E2E9 push edx
        c.eax = c.esp + 0xCu;  // 0078E2EA lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0078E2EE push eax
        c.ecx = c.esi;  // 0078E2EF mov ecx, esi
        W8(c.esp + 0x74u, uint8_t(0x1u));  // 0078E2F1 mov byte ptr [esp+0x74], 0x01
        CallAt(c, 0x0078DB90, 0x0078E2FB);  // 0078E2F6 call 0x0078DB90
        c.esi = R32(c.eax);  // 0078E2FB mov esi, [eax]
        c.ecx = c.esp + 0x3Cu;  // 0078E2FD lea ecx, [esp+0x3C]
        W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 0078E301 mov byte ptr [esp+0x6C], 0x00
        CallAt(c, 0x0045FE40, 0x0078E30B);  // 0078E306 call 0x0045FE40
        c.ecx = c.esp + 0x10u;  // 0078E30B lea ecx, [esp+0x10]
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0078E30F mov dword ptr [esp+0x6C], 0xFFFFFFFF
        CallAt(c, 0x0045FE40, 0x0078E31C);  // 0078E317 call 0x0045FE40
        c.edi = Pop(c);  // 0078E31C pop edi
        c.eax = c.esi + 0xCu;  // 0078E31D lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 0078E320 pop esi
        c.ecx = R32(c.esp + 0x5Cu);  // 0078E321 mov ecx, [esp+0x5C]
        W32(c.fs_base, c.ecx);  // 0078E325 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x68u;  // 0078E32C add esp, 0x68
        return Ret(c, 0x4);  // 0078E32F ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 0078E332 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x64u);  // 0078E335 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 0078E339 pop edi
    c.esi = Pop(c);  // 0078E33A pop esi
    W32(c.fs_base, c.ecx);  // 0078E33B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x68u;  // 0078E342 add esp, 0x68
    return Ret(c, 0x4);  // 0078E345 ret 0x04
}

// HashMap_Index_BUCHHOLZ_78E350 (0078E350): (ecx map, key*; ret 4) operator[]: the key looked up (0x78B600); when the found node is the end (+8), a pair of the key and an empty map (0x78C6A0, copied with 0x78CB30) inserted (0x78DDE0) and both temporaries destroyed (0x78B9D0); returns the address of the node's value (node+0xC) (the same code as HashMap_Index_PROLOGUE_463D00, 0x00463D00, of PROLOGUE)
void HashMap_Index_BUCHHOLZ_78E350(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0078E350 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0078E356 push 0xFFFFFFFF
    Push(c, 0x369AA0u);  // 0078E358 push 0x369AA0
    Push(c, c.eax);  // 0078E35D push eax
    W32(c.fs_base, c.esp);  // 0078E35E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 0078E365 sub esp, 0x5C
    Push(c, c.esi);  // 0078E368 push esi
    Push(c, c.edi);  // 0078E369 push edi
    c.edi = R32(c.esp + 0x74u);  // 0078E36A mov edi, [esp+0x74]
    Push(c, c.edi);  // 0078E36E push edi
    c.eax = c.esp + 0x78u;  // 0078E36F lea eax, [esp+0x78]
    Push(c, c.eax);  // 0078E373 push eax
    c.esi = c.ecx;  // 0078E374 mov esi, ecx
    CallAt(c, 0x0078B600, 0x0078E37B);  // 0078E376 call 0x0078B600
    c.eax = R32(c.esi + 0x8u);  // 0078E37B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x74u);  // 0078E37E mov ecx, [esp+0x74]
    if (c.ecx == c.eax) {  // 0078E384 jnz 0x0078E402
        c.ecx = c.esp + 0x74u;  // 0078E386 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 0078E38A push ecx
        c.edx = c.esp + 0x78u;  // 0078E38B lea edx, [esp+0x78]
        Push(c, c.edx);  // 0078E38F push edx
        c.ecx = c.esp + 0x18u;  // 0078E390 lea ecx, [esp+0x18]
        CallAt(c, 0x0078C6A0, 0x0078E399);  // 0078E394 call 0x0078C6A0
        c.eax = R32(c.edi);  // 0078E399 mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 0078E39B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0078E39F push ecx
        c.ecx = c.esp + 0x40u;  // 0078E3A0 lea ecx, [esp+0x40]
        W32(c.esp + 0x70u, 0x0u);  // 0078E3A4 mov dword ptr [esp+0x70], 0x00
        W32(c.esp + 0x3Cu, c.eax);  // 0078E3AC mov [esp+0x3C], eax
        CallAt(c, 0x0078CB30, 0x0078E3B5);  // 0078E3B0 call 0x0078CB30
        c.edx = c.esp + 0x38u;  // 0078E3B5 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0078E3B9 push edx
        c.eax = c.esp + 0xCu;  // 0078E3BA lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0078E3BE push eax
        c.ecx = c.esi;  // 0078E3BF mov ecx, esi
        W8(c.esp + 0x74u, uint8_t(0x1u));  // 0078E3C1 mov byte ptr [esp+0x74], 0x01
        CallAt(c, 0x0078DDE0, 0x0078E3CB);  // 0078E3C6 call 0x0078DDE0
        c.esi = R32(c.eax);  // 0078E3CB mov esi, [eax]
        c.ecx = c.esp + 0x3Cu;  // 0078E3CD lea ecx, [esp+0x3C]
        W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 0078E3D1 mov byte ptr [esp+0x6C], 0x00
        CallAt(c, 0x0078B9D0, 0x0078E3DB);  // 0078E3D6 call 0x0078B9D0
        c.ecx = c.esp + 0x10u;  // 0078E3DB lea ecx, [esp+0x10]
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0078E3DF mov dword ptr [esp+0x6C], 0xFFFFFFFF
        CallAt(c, 0x0078B9D0, 0x0078E3EC);  // 0078E3E7 call 0x0078B9D0
        c.edi = Pop(c);  // 0078E3EC pop edi
        c.eax = c.esi + 0xCu;  // 0078E3ED lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 0078E3F0 pop esi
        c.ecx = R32(c.esp + 0x5Cu);  // 0078E3F1 mov ecx, [esp+0x5C]
        W32(c.fs_base, c.ecx);  // 0078E3F5 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x68u;  // 0078E3FC add esp, 0x68
        return Ret(c, 0x4);  // 0078E3FF ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 0078E402 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x64u);  // 0078E405 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 0078E409 pop edi
    c.esi = Pop(c);  // 0078E40A pop esi
    W32(c.fs_base, c.ecx);  // 0078E40B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x68u;  // 0078E412 add esp, 0x68
    return Ret(c, 0x4);  // 0078E415 ret 0x04
}

// StaticHashMap_9220A0_CreateOrDestroy_BUCHHOLZ (0078E740): (byte destroy) with destroy 0 and no map at [0x009220A0] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x922088] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x009220A0] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_9220A0_CreateOrDestroy_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0078E740 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0078E746 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0078E74A push 0xFFFFFFFF
    Push(c, 0x369B3Bu);  // 0078E74C push 0x369B3B
    Push(c, c.eax);  // 0078E751 push eax
    c.eax = R32(0x9220A0u);  // 0078E752 mov eax, [0x009220A0]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0078E759 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0078E760 push esi
    if (ua == 0) {  // 0078E761 jnz 0x0078E7AE
        if ((c.ecx & 0xFF) != 0) goto loc_0078E7D8;  // 0078E765 jnz 0x0078E7D8
        Push(c, 0x4u);  // 0078E767 push 0x04
        Push(c, 0x28u);  // 0078E769 push 0x28
        CallAt(c, 0x002FB3D0, 0x0078E770);  // 0078E76B call 0x002FB3D0
        c.esi = c.eax;  // 0078E770 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0078E772 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0078E775 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0078E77B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0078E783 jz 0x0078E7A1
            c.eax = c.esp + 0x14u;  // 0078E785 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0078E789 push eax
            c.ecx = c.esp + 0x18u;  // 0078E78A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0078E78E push ecx
            c.ecx = c.esi;  // 0078E78F mov ecx, esi
            CallAt(c, 0x00461FE0, 0x0078E796);  // 0078E791 call 0x00461FE0
            c.ecx = R32(0x922088u);  // 0078E796 mov ecx, [0x00922088]
            c.eax = c.esi;  // 0078E79C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0078E79E inc ecx
            goto loc_0078E7CD;  // 0078E79F jmp 0x0078E7CD
        }
        c.ecx = R32(0x922088u);  // 0078E7A1 mov ecx, [0x00922088]
        c.esi = 0u;  // 0078E7A7 xor esi, esi
        c.eax = c.esi;  // 0078E7A9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0078E7AB inc ecx
        goto loc_0078E7CD;  // 0078E7AC jmp 0x0078E7CD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0078E7D8;  // 0078E7B0 jz 0x0078E7D8
    c.ecx = c.eax;  // 0078E7B2 mov ecx, eax
    c.esi = c.eax;  // 0078E7B4 mov esi, eax
    CallAt(c, 0x00461DB0, 0x0078E7BB);  // 0078E7B6 call 0x00461DB0
    Push(c, c.esi);  // 0078E7BB push esi
    CallAt(c, 0x002F5E10, 0x0078E7C1);  // 0078E7BC call 0x002F5E10
    c.ecx = R32(0x922088u);  // 0078E7C1 mov ecx, [0x00922088]
    c.esp = c.esp + 0x4u;  // 0078E7C7 add esp, 0x04
    c.eax = 0u;  // 0078E7CA xor eax, eax
    c.ecx = c.ecx - 1u;  // 0078E7CC dec ecx
loc_0078E7CD:
    W32(0x9220A0u, c.eax);  // 0078E7CD mov [0x009220A0], eax
    W32(0x922088u, c.ecx);  // 0078E7D2 mov [0x00922088], ecx
loc_0078E7D8:
    c.ecx = R32(c.esp + 0x4u);  // 0078E7D8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0078E7DC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0078E7E3 pop esi
    c.esp = c.esp + 0xCu;  // 0078E7E4 add esp, 0x0C
    return Ret(c);  // 0078E7E7 ret
}

// StaticHashMap_9220A4_CreateOrDestroy_BUCHHOLZ (0078E7F0): (byte destroy) with destroy 0 and no map at [0x009220A4] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x922088] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x009220A4] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_9220A4_CreateOrDestroy_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0078E7F0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0078E7F6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0078E7FA push 0xFFFFFFFF
    Push(c, 0x369B3Bu);  // 0078E7FC push 0x369B3B
    Push(c, c.eax);  // 0078E801 push eax
    c.eax = R32(0x9220A4u);  // 0078E802 mov eax, [0x009220A4]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0078E809 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0078E810 push esi
    if (ua == 0) {  // 0078E811 jnz 0x0078E85E
        if ((c.ecx & 0xFF) != 0) goto loc_0078E888;  // 0078E815 jnz 0x0078E888
        Push(c, 0x4u);  // 0078E817 push 0x04
        Push(c, 0x28u);  // 0078E819 push 0x28
        CallAt(c, 0x002FB3D0, 0x0078E820);  // 0078E81B call 0x002FB3D0
        c.esi = c.eax;  // 0078E820 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0078E822 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0078E825 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0078E82B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0078E833 jz 0x0078E851
            c.eax = c.esp + 0x14u;  // 0078E835 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0078E839 push eax
            c.ecx = c.esp + 0x18u;  // 0078E83A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0078E83E push ecx
            c.ecx = c.esi;  // 0078E83F mov ecx, esi
            CallAt(c, 0x00462060, 0x0078E846);  // 0078E841 call 0x00462060
            c.ecx = R32(0x922088u);  // 0078E846 mov ecx, [0x00922088]
            c.eax = c.esi;  // 0078E84C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0078E84E inc ecx
            goto loc_0078E87D;  // 0078E84F jmp 0x0078E87D
        }
        c.ecx = R32(0x922088u);  // 0078E851 mov ecx, [0x00922088]
        c.esi = 0u;  // 0078E857 xor esi, esi
        c.eax = c.esi;  // 0078E859 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0078E85B inc ecx
        goto loc_0078E87D;  // 0078E85C jmp 0x0078E87D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0078E888;  // 0078E860 jz 0x0078E888
    c.ecx = c.eax;  // 0078E862 mov ecx, eax
    c.esi = c.eax;  // 0078E864 mov esi, eax
    CallAt(c, 0x00461E20, 0x0078E86B);  // 0078E866 call 0x00461E20
    Push(c, c.esi);  // 0078E86B push esi
    CallAt(c, 0x002F5E10, 0x0078E871);  // 0078E86C call 0x002F5E10
    c.ecx = R32(0x922088u);  // 0078E871 mov ecx, [0x00922088]
    c.esp = c.esp + 0x4u;  // 0078E877 add esp, 0x04
    c.eax = 0u;  // 0078E87A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0078E87C dec ecx
loc_0078E87D:
    W32(0x9220A4u, c.eax);  // 0078E87D mov [0x009220A4], eax
    W32(0x922088u, c.ecx);  // 0078E882 mov [0x00922088], ecx
loc_0078E888:
    c.ecx = R32(c.esp + 0x4u);  // 0078E888 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0078E88C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0078E893 pop esi
    c.esp = c.esp + 0xCu;  // 0078E894 add esp, 0x0C
    return Ret(c);  // 0078E897 ret
}

// StaticHashMap_9220A8_CreateOrDestroy_BUCHHOLZ (0078E8A0): (byte destroy) with destroy 0 and no map at [0x009220A8] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x922088] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x009220A8] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_9220A8_CreateOrDestroy_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0078E8A0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0078E8A6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0078E8AA push 0xFFFFFFFF
    Push(c, 0x369B3Bu);  // 0078E8AC push 0x369B3B
    Push(c, c.eax);  // 0078E8B1 push eax
    c.eax = R32(0x9220A8u);  // 0078E8B2 mov eax, [0x009220A8]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0078E8B9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0078E8C0 push esi
    if (ua == 0) {  // 0078E8C1 jnz 0x0078E90E
        if ((c.ecx & 0xFF) != 0) goto loc_0078E938;  // 0078E8C5 jnz 0x0078E938
        Push(c, 0x4u);  // 0078E8C7 push 0x04
        Push(c, 0x28u);  // 0078E8C9 push 0x28
        CallAt(c, 0x002FB3D0, 0x0078E8D0);  // 0078E8CB call 0x002FB3D0
        c.esi = c.eax;  // 0078E8D0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0078E8D2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0078E8D5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0078E8DB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0078E8E3 jz 0x0078E901
            c.eax = c.esp + 0x14u;  // 0078E8E5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0078E8E9 push eax
            c.ecx = c.esp + 0x18u;  // 0078E8EA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0078E8EE push ecx
            c.ecx = c.esi;  // 0078E8EF mov ecx, esi
            CallAt(c, 0x004620E0, 0x0078E8F6);  // 0078E8F1 call 0x004620E0
            c.ecx = R32(0x922088u);  // 0078E8F6 mov ecx, [0x00922088]
            c.eax = c.esi;  // 0078E8FC mov eax, esi
            c.ecx = c.ecx + 1u;  // 0078E8FE inc ecx
            goto loc_0078E92D;  // 0078E8FF jmp 0x0078E92D
        }
        c.ecx = R32(0x922088u);  // 0078E901 mov ecx, [0x00922088]
        c.esi = 0u;  // 0078E907 xor esi, esi
        c.eax = c.esi;  // 0078E909 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0078E90B inc ecx
        goto loc_0078E92D;  // 0078E90C jmp 0x0078E92D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0078E938;  // 0078E910 jz 0x0078E938
    c.ecx = c.eax;  // 0078E912 mov ecx, eax
    c.esi = c.eax;  // 0078E914 mov esi, eax
    CallAt(c, 0x00461E90, 0x0078E91B);  // 0078E916 call 0x00461E90
    Push(c, c.esi);  // 0078E91B push esi
    CallAt(c, 0x002F5E10, 0x0078E921);  // 0078E91C call 0x002F5E10
    c.ecx = R32(0x922088u);  // 0078E921 mov ecx, [0x00922088]
    c.esp = c.esp + 0x4u;  // 0078E927 add esp, 0x04
    c.eax = 0u;  // 0078E92A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0078E92C dec ecx
loc_0078E92D:
    W32(0x9220A8u, c.eax);  // 0078E92D mov [0x009220A8], eax
    W32(0x922088u, c.ecx);  // 0078E932 mov [0x00922088], ecx
loc_0078E938:
    c.ecx = R32(c.esp + 0x4u);  // 0078E938 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0078E93C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0078E943 pop esi
    c.esp = c.esp + 0xCu;  // 0078E944 add esp, 0x0C
    return Ret(c);  // 0078E947 ret
}

// StaticHashMap_9220AC_CreateOrDestroy_BUCHHOLZ (0078E950): (byte destroy) with destroy 0 and no map at [0x009220AC] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462160) and stored there, the live count [0x922088] raised; with destroy set and a map there: it is destroyed (0x461F00), freed (0x2F5E10), [0x009220AC] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_9220AC_CreateOrDestroy_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0078E950 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0078E956 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0078E95A push 0xFFFFFFFF
    Push(c, 0x369B3Bu);  // 0078E95C push 0x369B3B
    Push(c, c.eax);  // 0078E961 push eax
    c.eax = R32(0x9220ACu);  // 0078E962 mov eax, [0x009220AC]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0078E969 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0078E970 push esi
    if (ua == 0) {  // 0078E971 jnz 0x0078E9BE
        if ((c.ecx & 0xFF) != 0) goto loc_0078E9E8;  // 0078E975 jnz 0x0078E9E8
        Push(c, 0x4u);  // 0078E977 push 0x04
        Push(c, 0x28u);  // 0078E979 push 0x28
        CallAt(c, 0x002FB3D0, 0x0078E980);  // 0078E97B call 0x002FB3D0
        c.esi = c.eax;  // 0078E980 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0078E982 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0078E985 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0078E98B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0078E993 jz 0x0078E9B1
            c.eax = c.esp + 0x14u;  // 0078E995 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0078E999 push eax
            c.ecx = c.esp + 0x18u;  // 0078E99A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0078E99E push ecx
            c.ecx = c.esi;  // 0078E99F mov ecx, esi
            CallAt(c, 0x00462160, 0x0078E9A6);  // 0078E9A1 call 0x00462160
            c.ecx = R32(0x922088u);  // 0078E9A6 mov ecx, [0x00922088]
            c.eax = c.esi;  // 0078E9AC mov eax, esi
            c.ecx = c.ecx + 1u;  // 0078E9AE inc ecx
            goto loc_0078E9DD;  // 0078E9AF jmp 0x0078E9DD
        }
        c.ecx = R32(0x922088u);  // 0078E9B1 mov ecx, [0x00922088]
        c.esi = 0u;  // 0078E9B7 xor esi, esi
        c.eax = c.esi;  // 0078E9B9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0078E9BB inc ecx
        goto loc_0078E9DD;  // 0078E9BC jmp 0x0078E9DD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0078E9E8;  // 0078E9C0 jz 0x0078E9E8
    c.ecx = c.eax;  // 0078E9C2 mov ecx, eax
    c.esi = c.eax;  // 0078E9C4 mov esi, eax
    CallAt(c, 0x00461F00, 0x0078E9CB);  // 0078E9C6 call 0x00461F00
    Push(c, c.esi);  // 0078E9CB push esi
    CallAt(c, 0x002F5E10, 0x0078E9D1);  // 0078E9CC call 0x002F5E10
    c.ecx = R32(0x922088u);  // 0078E9D1 mov ecx, [0x00922088]
    c.esp = c.esp + 0x4u;  // 0078E9D7 add esp, 0x04
    c.eax = 0u;  // 0078E9DA xor eax, eax
    c.ecx = c.ecx - 1u;  // 0078E9DC dec ecx
loc_0078E9DD:
    W32(0x9220ACu, c.eax);  // 0078E9DD mov [0x009220AC], eax
    W32(0x922088u, c.ecx);  // 0078E9E2 mov [0x00922088], ecx
loc_0078E9E8:
    c.ecx = R32(c.esp + 0x4u);  // 0078E9E8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0078E9EC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0078E9F3 pop esi
    c.esp = c.esp + 0xCu;  // 0078E9F4 add esp, 0x0C
    return Ret(c);  // 0078E9F7 ret
}

// StaticHashMap_9220B0_CreateOrDestroy_BUCHHOLZ (0078EA00): (byte destroy) with destroy 0 and no map at [0x009220B0] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x922088] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x009220B0] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_9220B0_CreateOrDestroy_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0078EA00 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0078EA06 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0078EA0A push 0xFFFFFFFF
    Push(c, 0x369B3Bu);  // 0078EA0C push 0x369B3B
    Push(c, c.eax);  // 0078EA11 push eax
    c.eax = R32(0x9220B0u);  // 0078EA12 mov eax, [0x009220B0]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0078EA19 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0078EA20 push esi
    if (ua == 0) {  // 0078EA21 jnz 0x0078EA6E
        if ((c.ecx & 0xFF) != 0) goto loc_0078EA98;  // 0078EA25 jnz 0x0078EA98
        Push(c, 0x4u);  // 0078EA27 push 0x04
        Push(c, 0x28u);  // 0078EA29 push 0x28
        CallAt(c, 0x002FB3D0, 0x0078EA30);  // 0078EA2B call 0x002FB3D0
        c.esi = c.eax;  // 0078EA30 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0078EA32 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0078EA35 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0078EA3B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0078EA43 jz 0x0078EA61
            c.eax = c.esp + 0x14u;  // 0078EA45 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0078EA49 push eax
            c.ecx = c.esp + 0x18u;  // 0078EA4A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0078EA4E push ecx
            c.ecx = c.esi;  // 0078EA4F mov ecx, esi
            CallAt(c, 0x00461FE0, 0x0078EA56);  // 0078EA51 call 0x00461FE0
            c.ecx = R32(0x922088u);  // 0078EA56 mov ecx, [0x00922088]
            c.eax = c.esi;  // 0078EA5C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0078EA5E inc ecx
            goto loc_0078EA8D;  // 0078EA5F jmp 0x0078EA8D
        }
        c.ecx = R32(0x922088u);  // 0078EA61 mov ecx, [0x00922088]
        c.esi = 0u;  // 0078EA67 xor esi, esi
        c.eax = c.esi;  // 0078EA69 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0078EA6B inc ecx
        goto loc_0078EA8D;  // 0078EA6C jmp 0x0078EA8D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0078EA98;  // 0078EA70 jz 0x0078EA98
    c.ecx = c.eax;  // 0078EA72 mov ecx, eax
    c.esi = c.eax;  // 0078EA74 mov esi, eax
    CallAt(c, 0x00461DB0, 0x0078EA7B);  // 0078EA76 call 0x00461DB0
    Push(c, c.esi);  // 0078EA7B push esi
    CallAt(c, 0x002F5E10, 0x0078EA81);  // 0078EA7C call 0x002F5E10
    c.ecx = R32(0x922088u);  // 0078EA81 mov ecx, [0x00922088]
    c.esp = c.esp + 0x4u;  // 0078EA87 add esp, 0x04
    c.eax = 0u;  // 0078EA8A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0078EA8C dec ecx
loc_0078EA8D:
    W32(0x9220B0u, c.eax);  // 0078EA8D mov [0x009220B0], eax
    W32(0x922088u, c.ecx);  // 0078EA92 mov [0x00922088], ecx
loc_0078EA98:
    c.ecx = R32(c.esp + 0x4u);  // 0078EA98 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0078EA9C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0078EAA3 pop esi
    c.esp = c.esp + 0xCu;  // 0078EAA4 add esp, 0x0C
    return Ret(c);  // 0078EAA7 ret
}

// StaticHashMap_9220B4_CreateOrDestroy_BUCHHOLZ (0078EAB0): (byte destroy) with destroy 0 and no map at [0x009220B4] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x922088] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x009220B4] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_9220B4_CreateOrDestroy_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0078EAB0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0078EAB6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0078EABA push 0xFFFFFFFF
    Push(c, 0x369B3Bu);  // 0078EABC push 0x369B3B
    Push(c, c.eax);  // 0078EAC1 push eax
    c.eax = R32(0x9220B4u);  // 0078EAC2 mov eax, [0x009220B4]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0078EAC9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0078EAD0 push esi
    if (ua == 0) {  // 0078EAD1 jnz 0x0078EB1E
        if ((c.ecx & 0xFF) != 0) goto loc_0078EB48;  // 0078EAD5 jnz 0x0078EB48
        Push(c, 0x4u);  // 0078EAD7 push 0x04
        Push(c, 0x28u);  // 0078EAD9 push 0x28
        CallAt(c, 0x002FB3D0, 0x0078EAE0);  // 0078EADB call 0x002FB3D0
        c.esi = c.eax;  // 0078EAE0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0078EAE2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0078EAE5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0078EAEB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0078EAF3 jz 0x0078EB11
            c.eax = c.esp + 0x14u;  // 0078EAF5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0078EAF9 push eax
            c.ecx = c.esp + 0x18u;  // 0078EAFA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0078EAFE push ecx
            c.ecx = c.esi;  // 0078EAFF mov ecx, esi
            CallAt(c, 0x00462060, 0x0078EB06);  // 0078EB01 call 0x00462060
            c.ecx = R32(0x922088u);  // 0078EB06 mov ecx, [0x00922088]
            c.eax = c.esi;  // 0078EB0C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0078EB0E inc ecx
            goto loc_0078EB3D;  // 0078EB0F jmp 0x0078EB3D
        }
        c.ecx = R32(0x922088u);  // 0078EB11 mov ecx, [0x00922088]
        c.esi = 0u;  // 0078EB17 xor esi, esi
        c.eax = c.esi;  // 0078EB19 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0078EB1B inc ecx
        goto loc_0078EB3D;  // 0078EB1C jmp 0x0078EB3D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0078EB48;  // 0078EB20 jz 0x0078EB48
    c.ecx = c.eax;  // 0078EB22 mov ecx, eax
    c.esi = c.eax;  // 0078EB24 mov esi, eax
    CallAt(c, 0x00461E20, 0x0078EB2B);  // 0078EB26 call 0x00461E20
    Push(c, c.esi);  // 0078EB2B push esi
    CallAt(c, 0x002F5E10, 0x0078EB31);  // 0078EB2C call 0x002F5E10
    c.ecx = R32(0x922088u);  // 0078EB31 mov ecx, [0x00922088]
    c.esp = c.esp + 0x4u;  // 0078EB37 add esp, 0x04
    c.eax = 0u;  // 0078EB3A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0078EB3C dec ecx
loc_0078EB3D:
    W32(0x9220B4u, c.eax);  // 0078EB3D mov [0x009220B4], eax
    W32(0x922088u, c.ecx);  // 0078EB42 mov [0x00922088], ecx
loc_0078EB48:
    c.ecx = R32(c.esp + 0x4u);  // 0078EB48 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0078EB4C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0078EB53 pop esi
    c.esp = c.esp + 0xCu;  // 0078EB54 add esp, 0x0C
    return Ret(c);  // 0078EB57 ret
}

// StaticHashMap_9220B8_CreateOrDestroy_BUCHHOLZ (0078EB60): (byte destroy) with destroy 0 and no map at [0x009220B8] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x922088] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x009220B8] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_9220B8_CreateOrDestroy_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0078EB60 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0078EB66 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0078EB6A push 0xFFFFFFFF
    Push(c, 0x369B3Bu);  // 0078EB6C push 0x369B3B
    Push(c, c.eax);  // 0078EB71 push eax
    c.eax = R32(0x9220B8u);  // 0078EB72 mov eax, [0x009220B8]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0078EB79 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0078EB80 push esi
    if (ua == 0) {  // 0078EB81 jnz 0x0078EBCE
        if ((c.ecx & 0xFF) != 0) goto loc_0078EBF8;  // 0078EB85 jnz 0x0078EBF8
        Push(c, 0x4u);  // 0078EB87 push 0x04
        Push(c, 0x28u);  // 0078EB89 push 0x28
        CallAt(c, 0x002FB3D0, 0x0078EB90);  // 0078EB8B call 0x002FB3D0
        c.esi = c.eax;  // 0078EB90 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0078EB92 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0078EB95 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0078EB9B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0078EBA3 jz 0x0078EBC1
            c.eax = c.esp + 0x14u;  // 0078EBA5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0078EBA9 push eax
            c.ecx = c.esp + 0x18u;  // 0078EBAA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0078EBAE push ecx
            c.ecx = c.esi;  // 0078EBAF mov ecx, esi
            CallAt(c, 0x004620E0, 0x0078EBB6);  // 0078EBB1 call 0x004620E0
            c.ecx = R32(0x922088u);  // 0078EBB6 mov ecx, [0x00922088]
            c.eax = c.esi;  // 0078EBBC mov eax, esi
            c.ecx = c.ecx + 1u;  // 0078EBBE inc ecx
            goto loc_0078EBED;  // 0078EBBF jmp 0x0078EBED
        }
        c.ecx = R32(0x922088u);  // 0078EBC1 mov ecx, [0x00922088]
        c.esi = 0u;  // 0078EBC7 xor esi, esi
        c.eax = c.esi;  // 0078EBC9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0078EBCB inc ecx
        goto loc_0078EBED;  // 0078EBCC jmp 0x0078EBED
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0078EBF8;  // 0078EBD0 jz 0x0078EBF8
    c.ecx = c.eax;  // 0078EBD2 mov ecx, eax
    c.esi = c.eax;  // 0078EBD4 mov esi, eax
    CallAt(c, 0x00461E90, 0x0078EBDB);  // 0078EBD6 call 0x00461E90
    Push(c, c.esi);  // 0078EBDB push esi
    CallAt(c, 0x002F5E10, 0x0078EBE1);  // 0078EBDC call 0x002F5E10
    c.ecx = R32(0x922088u);  // 0078EBE1 mov ecx, [0x00922088]
    c.esp = c.esp + 0x4u;  // 0078EBE7 add esp, 0x04
    c.eax = 0u;  // 0078EBEA xor eax, eax
    c.ecx = c.ecx - 1u;  // 0078EBEC dec ecx
loc_0078EBED:
    W32(0x9220B8u, c.eax);  // 0078EBED mov [0x009220B8], eax
    W32(0x922088u, c.ecx);  // 0078EBF2 mov [0x00922088], ecx
loc_0078EBF8:
    c.ecx = R32(c.esp + 0x4u);  // 0078EBF8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0078EBFC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0078EC03 pop esi
    c.esp = c.esp + 0xCu;  // 0078EC04 add esp, 0x0C
    return Ret(c);  // 0078EC07 ret
}

// StaticHashMap_9220BC_CreateOrDestroy_BUCHHOLZ (0078EC10): (byte destroy) with destroy 0 and no map at [0x009220BC] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4621E0) and stored there, the live count [0x922088] raised; with destroy set and a map there: it is destroyed (0x461F70), freed (0x2F5E10), [0x009220BC] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_9220BC_CreateOrDestroy_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0078EC10 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0078EC16 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0078EC1A push 0xFFFFFFFF
    Push(c, 0x369B3Bu);  // 0078EC1C push 0x369B3B
    Push(c, c.eax);  // 0078EC21 push eax
    c.eax = R32(0x9220BCu);  // 0078EC22 mov eax, [0x009220BC]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0078EC29 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0078EC30 push esi
    if (ua == 0) {  // 0078EC31 jnz 0x0078EC7E
        if ((c.ecx & 0xFF) != 0) goto loc_0078ECA8;  // 0078EC35 jnz 0x0078ECA8
        Push(c, 0x4u);  // 0078EC37 push 0x04
        Push(c, 0x28u);  // 0078EC39 push 0x28
        CallAt(c, 0x002FB3D0, 0x0078EC40);  // 0078EC3B call 0x002FB3D0
        c.esi = c.eax;  // 0078EC40 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0078EC42 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0078EC45 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0078EC4B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0078EC53 jz 0x0078EC71
            c.eax = c.esp + 0x14u;  // 0078EC55 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0078EC59 push eax
            c.ecx = c.esp + 0x18u;  // 0078EC5A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0078EC5E push ecx
            c.ecx = c.esi;  // 0078EC5F mov ecx, esi
            CallAt(c, 0x004621E0, 0x0078EC66);  // 0078EC61 call 0x004621E0
            c.ecx = R32(0x922088u);  // 0078EC66 mov ecx, [0x00922088]
            c.eax = c.esi;  // 0078EC6C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0078EC6E inc ecx
            goto loc_0078EC9D;  // 0078EC6F jmp 0x0078EC9D
        }
        c.ecx = R32(0x922088u);  // 0078EC71 mov ecx, [0x00922088]
        c.esi = 0u;  // 0078EC77 xor esi, esi
        c.eax = c.esi;  // 0078EC79 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0078EC7B inc ecx
        goto loc_0078EC9D;  // 0078EC7C jmp 0x0078EC9D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0078ECA8;  // 0078EC80 jz 0x0078ECA8
    c.ecx = c.eax;  // 0078EC82 mov ecx, eax
    c.esi = c.eax;  // 0078EC84 mov esi, eax
    CallAt(c, 0x00461F70, 0x0078EC8B);  // 0078EC86 call 0x00461F70
    Push(c, c.esi);  // 0078EC8B push esi
    CallAt(c, 0x002F5E10, 0x0078EC91);  // 0078EC8C call 0x002F5E10
    c.ecx = R32(0x922088u);  // 0078EC91 mov ecx, [0x00922088]
    c.esp = c.esp + 0x4u;  // 0078EC97 add esp, 0x04
    c.eax = 0u;  // 0078EC9A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0078EC9C dec ecx
loc_0078EC9D:
    W32(0x9220BCu, c.eax);  // 0078EC9D mov [0x009220BC], eax
    W32(0x922088u, c.ecx);  // 0078ECA2 mov [0x00922088], ecx
loc_0078ECA8:
    c.ecx = R32(c.esp + 0x4u);  // 0078ECA8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0078ECAC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0078ECB3 pop esi
    c.esp = c.esp + 0xCu;  // 0078ECB4 add esp, 0x0C
    return Ret(c);  // 0078ECB7 ret
}

// StaticHashMap_009220A0_SetString_BUCHHOLZ (0078EDA0): (key0, key1, script string by value) the map at [0x9220A0] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x922088] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_009220A0_SetString_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0078EDA0 push 0xFFFFFFFF
    Push(c, 0x369B03u);  // 0078EDA2 push 0x369B03
    c.eax = R32(c.fs_base);  // 0078EDA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078EDAD push eax
    W32(c.fs_base, c.esp);  // 0078EDAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0078EDB5 sub esp, 0x08
    Push(c, c.esi);  // 0078EDB8 push esi
    c.eax = R32(0x9220A0u);  // 0078EDB9 mov eax, [0x009220A0]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 0078EDC0 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_0078EE13;  // 0078EDC8 jnz 0x0078EE13
    Push(c, 0x4u);  // 0078EDCA push 0x04
    Push(c, 0x28u);  // 0078EDCC push 0x28
    CallAt(c, 0x002FB3D0, 0x0078EDD3);  // 0078EDCE call 0x002FB3D0
    c.esi = c.eax;  // 0078EDD3 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0078EDD5 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 0078EDD8 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0078EDDE mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 0078EDE3 jz 0x0078EDFA
        c.eax = c.esp + 0x7u;  // 0078EDE5 lea eax, [esp+0x07]
        Push(c, c.eax);  // 0078EDE9 push eax
        c.ecx = c.esp + 0xBu;  // 0078EDEA lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 0078EDEE push ecx
        c.ecx = c.esi;  // 0078EDEF mov ecx, esi
        CallAt(c, 0x00461FE0, 0x0078EDF6);  // 0078EDF1 call 0x00461FE0
        c.eax = c.esi;  // 0078EDF6 mov eax, esi
        goto loc_0078EDFC;  // 0078EDF8 jmp 0x0078EDFC
    }
    c.eax = 0u;  // 0078EDFA xor eax, eax
loc_0078EDFC:
    c.ecx = R32(0x922088u);  // 0078EDFC mov ecx, [0x00922088]
    c.ecx = c.ecx + 1u;  // 0078EE02 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0078EE03 mov byte ptr [esp+0x14], 0x00
    W32(0x9220A0u, c.eax);  // 0078EE08 mov [0x009220A0], eax
    W32(0x922088u, c.ecx);  // 0078EE0D mov [0x00922088], ecx
loc_0078EE13:
    Push(c, c.ecx);  // 0078EE13 push ecx
    c.edx = c.esp + 0x28u;  // 0078EE14 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 0078EE18 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0078EE1A mov [esp+0x0C], esp
    Push(c, c.edx);  // 0078EE1E push edx
    c.esi = c.eax;  // 0078EE1F mov esi, eax
    CallAt(c, 0x0011D5E0, 0x0078EE26);  // 0078EE21 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 0078EE26 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 0078EE2A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0078EE2E push eax
    Push(c, c.ecx);  // 0078EE2F push ecx
    c.ecx = c.esi;  // 0078EE30 mov ecx, esi
    CallAt(c, 0x00464A90, 0x0078EE37);  // 0078EE32 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 0078EE37 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0078EE3B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0078EE48);  // 0078EE43 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0078EE48 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0078EE4C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0078EE53 pop esi
    c.esp = c.esp + 0x14u;  // 0078EE54 add esp, 0x14
    return Ret(c);  // 0078EE57 ret
}

// StaticHashMap_009220A0_Get_BUCHHOLZ (0078EE60): (out*, key0, key1) the map at [0x9220A0] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x922088] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_009220A0_Get_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0078EE60 push 0xFFFFFFFF
    Push(c, 0x369B1Bu);  // 0078EE62 push 0x369B1B
    c.eax = R32(c.fs_base);  // 0078EE67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078EE6D push eax
    W32(c.fs_base, c.esp);  // 0078EE6E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078EE75 push ecx
    W32(c.esp, 0x0u);  // 0078EE76 mov dword ptr [esp], 0x00
    c.ecx = R32(0x9220A0u);  // 0078EE7D mov ecx, [0x009220A0]
    ua = c.ecx;
    Push(c, c.esi);  // 0078EE85 push esi
    if (ua != 0) goto loc_0078EED6;  // 0078EE86 jnz 0x0078EED6
    Push(c, 0x4u);  // 0078EE88 push 0x04
    Push(c, 0x28u);  // 0078EE8A push 0x28
    CallAt(c, 0x002FB3D0, 0x0078EE91);  // 0078EE8C call 0x002FB3D0
    c.esi = c.eax;  // 0078EE91 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0078EE93 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0078EE96 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 0078EE9C mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0078EEA4 jz 0x0078EEBB
        c.eax = c.esp + 0x18u;  // 0078EEA6 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0078EEAA push eax
        c.ecx = c.esp + 0x1Cu;  // 0078EEAB lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0078EEAF push ecx
        c.ecx = c.esi;  // 0078EEB0 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x0078EEB7);  // 0078EEB2 call 0x00461FE0
        c.ecx = c.esi;  // 0078EEB7 mov ecx, esi
        goto loc_0078EEBD;  // 0078EEB9 jmp 0x0078EEBD
    }
    c.ecx = 0u;  // 0078EEBB xor ecx, ecx
loc_0078EEBD:
    c.eax = R32(0x922088u);  // 0078EEBD mov eax, [0x00922088]
    c.eax = c.eax + 1u;  // 0078EEC2 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0078EEC3 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x9220A0u, c.ecx);  // 0078EECB mov [0x009220A0], ecx
    W32(0x922088u, c.eax);  // 0078EED1 mov [0x00922088], eax
loc_0078EED6:
    c.edx = R32(c.esp + 0x20u);  // 0078EED6 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 0078EEDA mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 0078EEDE mov esi, [esp+0x18]
    Push(c, c.edx);  // 0078EEE2 push edx
    Push(c, c.eax);  // 0078EEE3 push eax
    Push(c, c.esi);  // 0078EEE4 push esi
    CallAt(c, 0x0045E7B0, 0x0078EEEA);  // 0078EEE5 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 0078EEEA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0078EEEE mov eax, esi
    c.esi = Pop(c);  // 0078EEF0 pop esi
    W32(c.fs_base, c.ecx);  // 0078EEF1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078EEF8 add esp, 0x10
    return Ret(c);  // 0078EEFB ret
}

// BroLvl_buchholz_VarsA_Set (0078EF00): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x78E7F0(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_buchholz_VarsA_Set(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 0078EF00 push 0x00
    CallAt(c, 0x0078E7F0, 0x0078EF07);  // 0078EF02 call 0x0078E7F0
    c.ecx = R32(c.esp + 0xCu);  // 0078EF07 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0078EF0B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0078EF0F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 0078EF13 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 0078EF19 mov [esp+0x04], ecx
    if (ua != ub) {  // 0078EF1D jz 0x0078EF3D
        c.edx = c.esp + 0x8u;  // 0078EF1F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0078EF23 push edx
        c.ecx = c.esp + 0x8u;  // 0078EF24 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0078EF28 push ecx
        c.ecx = c.eax;  // 0078EF29 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x0078EF30);  // 0078EF2B call 0x00463DD0
        c.ecx = c.eax;  // 0078EF30 mov ecx, eax
        CallAt(c, 0x00460F80, 0x0078EF37);  // 0078EF32 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 0078EF37 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0078EF3B mov [eax], edx
    }
    return Ret(c);  // 0078EF3D ret
}

// BroLvl_buchholz_VarsA_Get (0078EF40): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x78E7F0(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_buchholz_VarsA_Get(X86Context& c) {
    Push(c, c.ecx);  // 0078EF40 push ecx
    Push(c, 0x0u);  // 0078EF41 push 0x00
    CallAt(c, 0x0078E7F0, 0x0078EF48);  // 0078EF43 call 0x0078E7F0
    c.ecx = R32(c.esp + 0x10u);  // 0078EF48 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0078EF4C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0078EF50 add esp, 0x04
    Push(c, c.ecx);  // 0078EF53 push ecx
    Push(c, c.edx);  // 0078EF54 push edx
    c.ecx = c.esp + 0x8u;  // 0078EF55 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0078EF59 push ecx
    c.ecx = c.eax;  // 0078EF5A mov ecx, eax
    CallAt(c, 0x0045E840, 0x0078EF61);  // 0078EF5C call 0x0045E840
    c.eax = R32(c.eax);  // 0078EF61 mov eax, [eax]
    c.ecx = Pop(c);  // 0078EF63 pop ecx
    return Ret(c);  // 0078EF64 ret
}

// BroLvl_buchholz_VarsB_SetFloat (0078EF70): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x78E8A0(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_buchholz_VarsB_SetFloat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0078EF70 push ecx
    Push(c, 0x0u);  // 0078EF71 push 0x00
    CallAt(c, 0x0078E8A0, 0x0078EF78);  // 0078EF73 call 0x0078E8A0
    c.ecx = R32(c.esp + 0x10u);  // 0078EF78 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0078EF7C movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 0078EF82 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 0078EF86 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0078EF8A add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 0078EF90 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 0078EF95 mov [esp+0x0C], ecx
    if (ua != ub) {  // 0078EF99 jz 0x0078EFB8
        c.edx = c.esp + 0x10u;  // 0078EF9B lea edx, [esp+0x10]
        Push(c, c.edx);  // 0078EF9F push edx
        c.ecx = c.esp + 0x10u;  // 0078EFA0 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0078EFA4 push ecx
        c.ecx = c.eax;  // 0078EFA5 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x0078EFAC);  // 0078EFA7 call 0x00463EA0
        c.ecx = c.eax;  // 0078EFAC mov ecx, eax
        CallAt(c, 0x00460FD0, 0x0078EFB3);  // 0078EFAE call 0x00460FD0
        c.edx = R32(c.esp);  // 0078EFB3 mov edx, [esp]
        W32(c.eax, c.edx);  // 0078EFB6 mov [eax], edx
    }
    c.ecx = Pop(c);  // 0078EFB8 pop ecx
    return Ret(c);  // 0078EFB9 ret
}

// BroLvl_buchholz_VarsB_GetFloat (0078EFC0): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x78E8A0(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_buchholz_VarsB_GetFloat(X86Context& c) {
    Push(c, c.ecx);  // 0078EFC0 push ecx
    Push(c, 0x0u);  // 0078EFC1 push 0x00
    CallAt(c, 0x0078E8A0, 0x0078EFC8);  // 0078EFC3 call 0x0078E8A0
    c.ecx = R32(c.esp + 0x10u);  // 0078EFC8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0078EFCC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0078EFD0 add esp, 0x04
    Push(c, c.ecx);  // 0078EFD3 push ecx
    Push(c, c.edx);  // 0078EFD4 push edx
    c.ecx = c.esp + 0x8u;  // 0078EFD5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0078EFD9 push ecx
    c.ecx = c.eax;  // 0078EFDA mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x0078EFE1);  // 0078EFDC call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 0078EFE1 fld [eax]
    c.ecx = Pop(c);  // 0078EFE3 pop ecx
    return Ret(c);  // 0078EFE4 ret
}

// BroLvl_buchholz_VarsA_Set_78EFF0 (0078EFF0): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x78E950(0) (HashMap_Index_PROLOGUE_3, then 0x461030) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_buchholz_VarsA_Set_78EFF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 0078EFF0 push 0x00
    CallAt(c, 0x0078E950, 0x0078EFF7);  // 0078EFF2 call 0x0078E950
    c.ecx = R32(c.esp + 0xCu);  // 0078EFF7 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0078EFFB mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0078EFFF mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 0078F003 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 0078F009 mov [esp+0x04], ecx
    if (ua != ub) {  // 0078F00D jz 0x0078F02D
        c.edx = c.esp + 0x8u;  // 0078F00F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0078F013 push edx
        c.ecx = c.esp + 0x8u;  // 0078F014 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0078F018 push ecx
        c.ecx = c.eax;  // 0078F019 mov ecx, eax
        CallAt(c, 0x00463F70, 0x0078F020);  // 0078F01B call 0x00463F70
        c.ecx = c.eax;  // 0078F020 mov ecx, eax
        CallAt(c, 0x00461030, 0x0078F027);  // 0078F022 call 0x00461030
        c.edx = R32(c.esp + 0xCu);  // 0078F027 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0078F02B mov [eax], edx
    }
    return Ret(c);  // 0078F02D ret
}

// BroLvl_buchholz_VarsC_Get (0078F030): level variable accessor +0x30: (result, key, default) 0x45E910 (result, key, default) on the map of 0x78E950(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_buchholz_VarsC_Get(X86Context& c) {
    Push(c, c.esi);  // 0078F030 push esi
    Push(c, 0x0u);  // 0078F031 push 0x00
    CallAt(c, 0x0078E950, 0x0078F038);  // 0078F033 call 0x0078E950
    c.ecx = R32(c.esp + 0x14u);  // 0078F038 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0078F03C mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 0078F040 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0078F044 add esp, 0x04
    Push(c, c.ecx);  // 0078F047 push ecx
    Push(c, c.edx);  // 0078F048 push edx
    Push(c, c.esi);  // 0078F049 push esi
    c.ecx = c.eax;  // 0078F04A mov ecx, eax
    CallAt(c, 0x0045E910, 0x0078F051);  // 0078F04C call 0x0045E910
    c.eax = c.esi;  // 0078F051 mov eax, esi
    c.esi = Pop(c);  // 0078F053 pop esi
    return Ret(c);  // 0078F054 ret
}

// StaticHashMap_009220B0_SetString_BUCHHOLZ (0078F060): (key0, key1, script string by value) the map at [0x9220B0] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x922088] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_009220B0_SetString_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0078F060 push 0xFFFFFFFF
    Push(c, 0x369B03u);  // 0078F062 push 0x369B03
    c.eax = R32(c.fs_base);  // 0078F067 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078F06D push eax
    W32(c.fs_base, c.esp);  // 0078F06E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0078F075 sub esp, 0x08
    Push(c, c.esi);  // 0078F078 push esi
    c.eax = R32(0x9220B0u);  // 0078F079 mov eax, [0x009220B0]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 0078F080 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_0078F0D3;  // 0078F088 jnz 0x0078F0D3
    Push(c, 0x4u);  // 0078F08A push 0x04
    Push(c, 0x28u);  // 0078F08C push 0x28
    CallAt(c, 0x002FB3D0, 0x0078F093);  // 0078F08E call 0x002FB3D0
    c.esi = c.eax;  // 0078F093 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0078F095 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 0078F098 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0078F09E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 0078F0A3 jz 0x0078F0BA
        c.eax = c.esp + 0x7u;  // 0078F0A5 lea eax, [esp+0x07]
        Push(c, c.eax);  // 0078F0A9 push eax
        c.ecx = c.esp + 0xBu;  // 0078F0AA lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 0078F0AE push ecx
        c.ecx = c.esi;  // 0078F0AF mov ecx, esi
        CallAt(c, 0x00461FE0, 0x0078F0B6);  // 0078F0B1 call 0x00461FE0
        c.eax = c.esi;  // 0078F0B6 mov eax, esi
        goto loc_0078F0BC;  // 0078F0B8 jmp 0x0078F0BC
    }
    c.eax = 0u;  // 0078F0BA xor eax, eax
loc_0078F0BC:
    c.ecx = R32(0x922088u);  // 0078F0BC mov ecx, [0x00922088]
    c.ecx = c.ecx + 1u;  // 0078F0C2 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0078F0C3 mov byte ptr [esp+0x14], 0x00
    W32(0x9220B0u, c.eax);  // 0078F0C8 mov [0x009220B0], eax
    W32(0x922088u, c.ecx);  // 0078F0CD mov [0x00922088], ecx
loc_0078F0D3:
    Push(c, c.ecx);  // 0078F0D3 push ecx
    c.edx = c.esp + 0x28u;  // 0078F0D4 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 0078F0D8 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0078F0DA mov [esp+0x0C], esp
    Push(c, c.edx);  // 0078F0DE push edx
    c.esi = c.eax;  // 0078F0DF mov esi, eax
    CallAt(c, 0x0011D5E0, 0x0078F0E6);  // 0078F0E1 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 0078F0E6 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 0078F0EA mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0078F0EE push eax
    Push(c, c.ecx);  // 0078F0EF push ecx
    c.ecx = c.esi;  // 0078F0F0 mov ecx, esi
    CallAt(c, 0x00464A90, 0x0078F0F7);  // 0078F0F2 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 0078F0F7 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0078F0FB mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0078F108);  // 0078F103 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0078F108 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0078F10C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0078F113 pop esi
    c.esp = c.esp + 0x14u;  // 0078F114 add esp, 0x14
    return Ret(c);  // 0078F117 ret
}

// StaticHashMap_009220B0_Get_BUCHHOLZ (0078F120): (out*, key0, key1) the map at [0x9220B0] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x922088] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_009220B0_Get_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0078F120 push 0xFFFFFFFF
    Push(c, 0x369B1Bu);  // 0078F122 push 0x369B1B
    c.eax = R32(c.fs_base);  // 0078F127 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078F12D push eax
    W32(c.fs_base, c.esp);  // 0078F12E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0078F135 push ecx
    W32(c.esp, 0x0u);  // 0078F136 mov dword ptr [esp], 0x00
    c.ecx = R32(0x9220B0u);  // 0078F13D mov ecx, [0x009220B0]
    ua = c.ecx;
    Push(c, c.esi);  // 0078F145 push esi
    if (ua != 0) goto loc_0078F196;  // 0078F146 jnz 0x0078F196
    Push(c, 0x4u);  // 0078F148 push 0x04
    Push(c, 0x28u);  // 0078F14A push 0x28
    CallAt(c, 0x002FB3D0, 0x0078F151);  // 0078F14C call 0x002FB3D0
    c.esi = c.eax;  // 0078F151 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0078F153 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0078F156 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 0078F15C mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0078F164 jz 0x0078F17B
        c.eax = c.esp + 0x18u;  // 0078F166 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0078F16A push eax
        c.ecx = c.esp + 0x1Cu;  // 0078F16B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0078F16F push ecx
        c.ecx = c.esi;  // 0078F170 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x0078F177);  // 0078F172 call 0x00461FE0
        c.ecx = c.esi;  // 0078F177 mov ecx, esi
        goto loc_0078F17D;  // 0078F179 jmp 0x0078F17D
    }
    c.ecx = 0u;  // 0078F17B xor ecx, ecx
loc_0078F17D:
    c.eax = R32(0x922088u);  // 0078F17D mov eax, [0x00922088]
    c.eax = c.eax + 1u;  // 0078F182 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0078F183 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x9220B0u, c.ecx);  // 0078F18B mov [0x009220B0], ecx
    W32(0x922088u, c.eax);  // 0078F191 mov [0x00922088], eax
loc_0078F196:
    c.edx = R32(c.esp + 0x20u);  // 0078F196 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 0078F19A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 0078F19E mov esi, [esp+0x18]
    Push(c, c.edx);  // 0078F1A2 push edx
    Push(c, c.eax);  // 0078F1A3 push eax
    Push(c, c.esi);  // 0078F1A4 push esi
    CallAt(c, 0x0045E7B0, 0x0078F1AA);  // 0078F1A5 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 0078F1AA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0078F1AE mov eax, esi
    c.esi = Pop(c);  // 0078F1B0 pop esi
    W32(c.fs_base, c.ecx);  // 0078F1B1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0078F1B8 add esp, 0x10
    return Ret(c);  // 0078F1BB ret
}

// BroLvl_buchholz_VarsA_Set_78F1C0 (0078F1C0): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x78EAB0(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_buchholz_VarsA_Set_78F1C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 0078F1C0 push 0x00
    CallAt(c, 0x0078EAB0, 0x0078F1C7);  // 0078F1C2 call 0x0078EAB0
    c.ecx = R32(c.esp + 0xCu);  // 0078F1C7 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0078F1CB mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0078F1CF mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 0078F1D3 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 0078F1D9 mov [esp+0x04], ecx
    if (ua != ub) {  // 0078F1DD jz 0x0078F1FD
        c.edx = c.esp + 0x8u;  // 0078F1DF lea edx, [esp+0x08]
        Push(c, c.edx);  // 0078F1E3 push edx
        c.ecx = c.esp + 0x8u;  // 0078F1E4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0078F1E8 push ecx
        c.ecx = c.eax;  // 0078F1E9 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x0078F1F0);  // 0078F1EB call 0x00463DD0
        c.ecx = c.eax;  // 0078F1F0 mov ecx, eax
        CallAt(c, 0x00460F80, 0x0078F1F7);  // 0078F1F2 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 0078F1F7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0078F1FB mov [eax], edx
    }
    return Ret(c);  // 0078F1FD ret
}

// BroLvl_buchholz_VarsA_Get_78F200 (0078F200): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x78EAB0(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_buchholz_VarsA_Get_78F200(X86Context& c) {
    Push(c, c.ecx);  // 0078F200 push ecx
    Push(c, 0x0u);  // 0078F201 push 0x00
    CallAt(c, 0x0078EAB0, 0x0078F208);  // 0078F203 call 0x0078EAB0
    c.ecx = R32(c.esp + 0x10u);  // 0078F208 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0078F20C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0078F210 add esp, 0x04
    Push(c, c.ecx);  // 0078F213 push ecx
    Push(c, c.edx);  // 0078F214 push edx
    c.ecx = c.esp + 0x8u;  // 0078F215 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0078F219 push ecx
    c.ecx = c.eax;  // 0078F21A mov ecx, eax
    CallAt(c, 0x0045E840, 0x0078F221);  // 0078F21C call 0x0045E840
    c.eax = R32(c.eax);  // 0078F221 mov eax, [eax]
    c.ecx = Pop(c);  // 0078F223 pop ecx
    return Ret(c);  // 0078F224 ret
}

// BroLvl_buchholz_VarsB_SetFloat_78F230 (0078F230): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x78EB60(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_buchholz_VarsB_SetFloat_78F230(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0078F230 push ecx
    Push(c, 0x0u);  // 0078F231 push 0x00
    CallAt(c, 0x0078EB60, 0x0078F238);  // 0078F233 call 0x0078EB60
    c.ecx = R32(c.esp + 0x10u);  // 0078F238 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0078F23C movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 0078F242 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 0078F246 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0078F24A add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 0078F250 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 0078F255 mov [esp+0x0C], ecx
    if (ua != ub) {  // 0078F259 jz 0x0078F278
        c.edx = c.esp + 0x10u;  // 0078F25B lea edx, [esp+0x10]
        Push(c, c.edx);  // 0078F25F push edx
        c.ecx = c.esp + 0x10u;  // 0078F260 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0078F264 push ecx
        c.ecx = c.eax;  // 0078F265 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x0078F26C);  // 0078F267 call 0x00463EA0
        c.ecx = c.eax;  // 0078F26C mov ecx, eax
        CallAt(c, 0x00460FD0, 0x0078F273);  // 0078F26E call 0x00460FD0
        c.edx = R32(c.esp);  // 0078F273 mov edx, [esp]
        W32(c.eax, c.edx);  // 0078F276 mov [eax], edx
    }
    c.ecx = Pop(c);  // 0078F278 pop ecx
    return Ret(c);  // 0078F279 ret
}

// BroLvl_buchholz_VarsB_GetFloat_78F280 (0078F280): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x78EB60(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_buchholz_VarsB_GetFloat_78F280(X86Context& c) {
    Push(c, c.ecx);  // 0078F280 push ecx
    Push(c, 0x0u);  // 0078F281 push 0x00
    CallAt(c, 0x0078EB60, 0x0078F288);  // 0078F283 call 0x0078EB60
    c.ecx = R32(c.esp + 0x10u);  // 0078F288 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0078F28C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0078F290 add esp, 0x04
    Push(c, c.ecx);  // 0078F293 push ecx
    Push(c, c.edx);  // 0078F294 push edx
    c.ecx = c.esp + 0x8u;  // 0078F295 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0078F299 push ecx
    c.ecx = c.eax;  // 0078F29A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x0078F2A1);  // 0078F29C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 0078F2A1 fld [eax]
    c.ecx = Pop(c);  // 0078F2A3 pop ecx
    return Ret(c);  // 0078F2A4 ret
}

// BroLvl_buchholz_VarsA_Set_78F2B0 (0078F2B0): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x78EC10(0) (HashMap_Index_PROLOGUE_3, then 0x461080) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_buchholz_VarsA_Set_78F2B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 0078F2B0 push 0x00
    CallAt(c, 0x0078EC10, 0x0078F2B7);  // 0078F2B2 call 0x0078EC10
    c.ecx = R32(c.esp + 0xCu);  // 0078F2B7 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0078F2BB mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0078F2BF mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 0078F2C3 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 0078F2C9 mov [esp+0x04], ecx
    if (ua != ub) {  // 0078F2CD jz 0x0078F2ED
        c.edx = c.esp + 0x8u;  // 0078F2CF lea edx, [esp+0x08]
        Push(c, c.edx);  // 0078F2D3 push edx
        c.ecx = c.esp + 0x8u;  // 0078F2D4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0078F2D8 push ecx
        c.ecx = c.eax;  // 0078F2D9 mov ecx, eax
        CallAt(c, 0x00464040, 0x0078F2E0);  // 0078F2DB call 0x00464040
        c.ecx = c.eax;  // 0078F2E0 mov ecx, eax
        CallAt(c, 0x00461080, 0x0078F2E7);  // 0078F2E2 call 0x00461080
        c.edx = R32(c.esp + 0xCu);  // 0078F2E7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0078F2EB mov [eax], edx
    }
    return Ret(c);  // 0078F2ED ret
}

// BroLvl_buchholz_VarsC_Get_78F2F0 (0078F2F0): level variable accessor +0x30: (result, key, default) 0x45E970 (result, key, default) on the map of 0x78EC10(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_buchholz_VarsC_Get_78F2F0(X86Context& c) {
    Push(c, c.esi);  // 0078F2F0 push esi
    Push(c, 0x0u);  // 0078F2F1 push 0x00
    CallAt(c, 0x0078EC10, 0x0078F2F8);  // 0078F2F3 call 0x0078EC10
    c.ecx = R32(c.esp + 0x14u);  // 0078F2F8 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0078F2FC mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 0078F300 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0078F304 add esp, 0x04
    Push(c, c.ecx);  // 0078F307 push ecx
    Push(c, c.edx);  // 0078F308 push edx
    Push(c, c.esi);  // 0078F309 push esi
    c.ecx = c.eax;  // 0078F30A mov ecx, eax
    CallAt(c, 0x0045E970, 0x0078F311);  // 0078F30C call 0x0045E970
    c.eax = c.esi;  // 0078F311 mov eax, esi
    c.esi = Pop(c);  // 0078F313 pop esi
    return Ret(c);  // 0078F314 ret
}

// StaticHashMap_9220C8_CreateOrDestroy_BUCHHOLZ (0078F320): (byte destroy) with destroy 0 and no map at [0x009220C8] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x922088] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x009220C8] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_9220C8_CreateOrDestroy_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0078F320 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0078F326 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0078F32A push 0xFFFFFFFF
    Push(c, 0x369B3Bu);  // 0078F32C push 0x369B3B
    Push(c, c.eax);  // 0078F331 push eax
    c.eax = R32(0x9220C8u);  // 0078F332 mov eax, [0x009220C8]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0078F339 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0078F340 push esi
    if (ua == 0) {  // 0078F341 jnz 0x0078F38E
        if ((c.ecx & 0xFF) != 0) goto loc_0078F3B8;  // 0078F345 jnz 0x0078F3B8
        Push(c, 0x4u);  // 0078F347 push 0x04
        Push(c, 0x28u);  // 0078F349 push 0x28
        CallAt(c, 0x002FB3D0, 0x0078F350);  // 0078F34B call 0x002FB3D0
        c.esi = c.eax;  // 0078F350 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0078F352 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0078F355 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0078F35B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0078F363 jz 0x0078F381
            c.eax = c.esp + 0x14u;  // 0078F365 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0078F369 push eax
            c.ecx = c.esp + 0x18u;  // 0078F36A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0078F36E push ecx
            c.ecx = c.esi;  // 0078F36F mov ecx, esi
            CallAt(c, 0x00463100, 0x0078F376);  // 0078F371 call 0x00463100
            c.ecx = R32(0x922088u);  // 0078F376 mov ecx, [0x00922088]
            c.eax = c.esi;  // 0078F37C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0078F37E inc ecx
            goto loc_0078F3AD;  // 0078F37F jmp 0x0078F3AD
        }
        c.ecx = R32(0x922088u);  // 0078F381 mov ecx, [0x00922088]
        c.esi = 0u;  // 0078F387 xor esi, esi
        c.eax = c.esi;  // 0078F389 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0078F38B inc ecx
        goto loc_0078F3AD;  // 0078F38C jmp 0x0078F3AD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0078F3B8;  // 0078F390 jz 0x0078F3B8
    c.ecx = c.eax;  // 0078F392 mov ecx, eax
    c.esi = c.eax;  // 0078F394 mov esi, eax
    CallAt(c, 0x00462490, 0x0078F39B);  // 0078F396 call 0x00462490
    Push(c, c.esi);  // 0078F39B push esi
    CallAt(c, 0x002F5E10, 0x0078F3A1);  // 0078F39C call 0x002F5E10
    c.ecx = R32(0x922088u);  // 0078F3A1 mov ecx, [0x00922088]
    c.esp = c.esp + 0x4u;  // 0078F3A7 add esp, 0x04
    c.eax = 0u;  // 0078F3AA xor eax, eax
    c.ecx = c.ecx - 1u;  // 0078F3AC dec ecx
loc_0078F3AD:
    W32(0x9220C8u, c.eax);  // 0078F3AD mov [0x009220C8], eax
    W32(0x922088u, c.ecx);  // 0078F3B2 mov [0x00922088], ecx
loc_0078F3B8:
    c.ecx = R32(c.esp + 0x4u);  // 0078F3B8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0078F3BC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0078F3C3 pop esi
    c.esp = c.esp + 0xCu;  // 0078F3C4 add esp, 0x0C
    return Ret(c);  // 0078F3C7 ret
}

// StaticHashMap_9220CC_CreateOrDestroy_BUCHHOLZ (0078F3D0): (byte destroy) with destroy 0 and no map at [0x009220CC] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x922088] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x009220CC] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_9220CC_CreateOrDestroy_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0078F3D0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0078F3D6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0078F3DA push 0xFFFFFFFF
    Push(c, 0x369B3Bu);  // 0078F3DC push 0x369B3B
    Push(c, c.eax);  // 0078F3E1 push eax
    c.eax = R32(0x9220CCu);  // 0078F3E2 mov eax, [0x009220CC]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0078F3E9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0078F3F0 push esi
    if (ua == 0) {  // 0078F3F1 jnz 0x0078F43E
        if ((c.ecx & 0xFF) != 0) goto loc_0078F468;  // 0078F3F5 jnz 0x0078F468
        Push(c, 0x4u);  // 0078F3F7 push 0x04
        Push(c, 0x28u);  // 0078F3F9 push 0x28
        CallAt(c, 0x002FB3D0, 0x0078F400);  // 0078F3FB call 0x002FB3D0
        c.esi = c.eax;  // 0078F400 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0078F402 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0078F405 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0078F40B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0078F413 jz 0x0078F431
            c.eax = c.esp + 0x14u;  // 0078F415 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0078F419 push eax
            c.ecx = c.esp + 0x18u;  // 0078F41A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0078F41E push ecx
            c.ecx = c.esi;  // 0078F41F mov ecx, esi
            CallAt(c, 0x00463180, 0x0078F426);  // 0078F421 call 0x00463180
            c.ecx = R32(0x922088u);  // 0078F426 mov ecx, [0x00922088]
            c.eax = c.esi;  // 0078F42C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0078F42E inc ecx
            goto loc_0078F45D;  // 0078F42F jmp 0x0078F45D
        }
        c.ecx = R32(0x922088u);  // 0078F431 mov ecx, [0x00922088]
        c.esi = 0u;  // 0078F437 xor esi, esi
        c.eax = c.esi;  // 0078F439 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0078F43B inc ecx
        goto loc_0078F45D;  // 0078F43C jmp 0x0078F45D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0078F468;  // 0078F440 jz 0x0078F468
    c.ecx = c.eax;  // 0078F442 mov ecx, eax
    c.esi = c.eax;  // 0078F444 mov esi, eax
    CallAt(c, 0x00462500, 0x0078F44B);  // 0078F446 call 0x00462500
    Push(c, c.esi);  // 0078F44B push esi
    CallAt(c, 0x002F5E10, 0x0078F451);  // 0078F44C call 0x002F5E10
    c.ecx = R32(0x922088u);  // 0078F451 mov ecx, [0x00922088]
    c.esp = c.esp + 0x4u;  // 0078F457 add esp, 0x04
    c.eax = 0u;  // 0078F45A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0078F45C dec ecx
loc_0078F45D:
    W32(0x9220CCu, c.eax);  // 0078F45D mov [0x009220CC], eax
    W32(0x922088u, c.ecx);  // 0078F462 mov [0x00922088], ecx
loc_0078F468:
    c.ecx = R32(c.esp + 0x4u);  // 0078F468 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0078F46C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0078F473 pop esi
    c.esp = c.esp + 0xCu;  // 0078F474 add esp, 0x0C
    return Ret(c);  // 0078F477 ret
}

// StaticHashMap_9220D0_CreateOrDestroy_BUCHHOLZ (0078F480): (byte destroy) with destroy 0 and no map at [0x009220D0] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x922088] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x009220D0] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_9220D0_CreateOrDestroy_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0078F480 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0078F486 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0078F48A push 0xFFFFFFFF
    Push(c, 0x369B3Bu);  // 0078F48C push 0x369B3B
    Push(c, c.eax);  // 0078F491 push eax
    c.eax = R32(0x9220D0u);  // 0078F492 mov eax, [0x009220D0]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0078F499 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0078F4A0 push esi
    if (ua == 0) {  // 0078F4A1 jnz 0x0078F4EE
        if ((c.ecx & 0xFF) != 0) goto loc_0078F518;  // 0078F4A5 jnz 0x0078F518
        Push(c, 0x4u);  // 0078F4A7 push 0x04
        Push(c, 0x28u);  // 0078F4A9 push 0x28
        CallAt(c, 0x002FB3D0, 0x0078F4B0);  // 0078F4AB call 0x002FB3D0
        c.esi = c.eax;  // 0078F4B0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0078F4B2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0078F4B5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0078F4BB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0078F4C3 jz 0x0078F4E1
            c.eax = c.esp + 0x14u;  // 0078F4C5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0078F4C9 push eax
            c.ecx = c.esp + 0x18u;  // 0078F4CA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0078F4CE push ecx
            c.ecx = c.esi;  // 0078F4CF mov ecx, esi
            CallAt(c, 0x00463100, 0x0078F4D6);  // 0078F4D1 call 0x00463100
            c.ecx = R32(0x922088u);  // 0078F4D6 mov ecx, [0x00922088]
            c.eax = c.esi;  // 0078F4DC mov eax, esi
            c.ecx = c.ecx + 1u;  // 0078F4DE inc ecx
            goto loc_0078F50D;  // 0078F4DF jmp 0x0078F50D
        }
        c.ecx = R32(0x922088u);  // 0078F4E1 mov ecx, [0x00922088]
        c.esi = 0u;  // 0078F4E7 xor esi, esi
        c.eax = c.esi;  // 0078F4E9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0078F4EB inc ecx
        goto loc_0078F50D;  // 0078F4EC jmp 0x0078F50D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0078F518;  // 0078F4F0 jz 0x0078F518
    c.ecx = c.eax;  // 0078F4F2 mov ecx, eax
    c.esi = c.eax;  // 0078F4F4 mov esi, eax
    CallAt(c, 0x00462490, 0x0078F4FB);  // 0078F4F6 call 0x00462490
    Push(c, c.esi);  // 0078F4FB push esi
    CallAt(c, 0x002F5E10, 0x0078F501);  // 0078F4FC call 0x002F5E10
    c.ecx = R32(0x922088u);  // 0078F501 mov ecx, [0x00922088]
    c.esp = c.esp + 0x4u;  // 0078F507 add esp, 0x04
    c.eax = 0u;  // 0078F50A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0078F50C dec ecx
loc_0078F50D:
    W32(0x9220D0u, c.eax);  // 0078F50D mov [0x009220D0], eax
    W32(0x922088u, c.ecx);  // 0078F512 mov [0x00922088], ecx
loc_0078F518:
    c.ecx = R32(c.esp + 0x4u);  // 0078F518 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0078F51C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0078F523 pop esi
    c.esp = c.esp + 0xCu;  // 0078F524 add esp, 0x0C
    return Ret(c);  // 0078F527 ret
}

// StaticHashMap_9220D4_CreateOrDestroy_BUCHHOLZ (0078F530): (byte destroy) with destroy 0 and no map at [0x009220D4] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x922088] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x009220D4] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_9220D4_CreateOrDestroy_BUCHHOLZ(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0078F530 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0078F536 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0078F53A push 0xFFFFFFFF
    Push(c, 0x369B3Bu);  // 0078F53C push 0x369B3B
    Push(c, c.eax);  // 0078F541 push eax
    c.eax = R32(0x9220D4u);  // 0078F542 mov eax, [0x009220D4]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0078F549 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0078F550 push esi
    if (ua == 0) {  // 0078F551 jnz 0x0078F59E
        if ((c.ecx & 0xFF) != 0) goto loc_0078F5C8;  // 0078F555 jnz 0x0078F5C8
        Push(c, 0x4u);  // 0078F557 push 0x04
        Push(c, 0x28u);  // 0078F559 push 0x28
        CallAt(c, 0x002FB3D0, 0x0078F560);  // 0078F55B call 0x002FB3D0
        c.esi = c.eax;  // 0078F560 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0078F562 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0078F565 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0078F56B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0078F573 jz 0x0078F591
            c.eax = c.esp + 0x14u;  // 0078F575 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0078F579 push eax
            c.ecx = c.esp + 0x18u;  // 0078F57A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0078F57E push ecx
            c.ecx = c.esi;  // 0078F57F mov ecx, esi
            CallAt(c, 0x00463180, 0x0078F586);  // 0078F581 call 0x00463180
            c.ecx = R32(0x922088u);  // 0078F586 mov ecx, [0x00922088]
            c.eax = c.esi;  // 0078F58C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0078F58E inc ecx
            goto loc_0078F5BD;  // 0078F58F jmp 0x0078F5BD
        }
        c.ecx = R32(0x922088u);  // 0078F591 mov ecx, [0x00922088]
        c.esi = 0u;  // 0078F597 xor esi, esi
        c.eax = c.esi;  // 0078F599 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0078F59B inc ecx
        goto loc_0078F5BD;  // 0078F59C jmp 0x0078F5BD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0078F5C8;  // 0078F5A0 jz 0x0078F5C8
    c.ecx = c.eax;  // 0078F5A2 mov ecx, eax
    c.esi = c.eax;  // 0078F5A4 mov esi, eax
    CallAt(c, 0x00462500, 0x0078F5AB);  // 0078F5A6 call 0x00462500
    Push(c, c.esi);  // 0078F5AB push esi
    CallAt(c, 0x002F5E10, 0x0078F5B1);  // 0078F5AC call 0x002F5E10
    c.ecx = R32(0x922088u);  // 0078F5B1 mov ecx, [0x00922088]
    c.esp = c.esp + 0x4u;  // 0078F5B7 add esp, 0x04
    c.eax = 0u;  // 0078F5BA xor eax, eax
    c.ecx = c.ecx - 1u;  // 0078F5BC dec ecx
loc_0078F5BD:
    W32(0x9220D4u, c.eax);  // 0078F5BD mov [0x009220D4], eax
    W32(0x922088u, c.ecx);  // 0078F5C2 mov [0x00922088], ecx
loc_0078F5C8:
    c.ecx = R32(c.esp + 0x4u);  // 0078F5C8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0078F5CC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0078F5D3 pop esi
    c.esp = c.esp + 0xCu;  // 0078F5D4 add esp, 0x0C
    return Ret(c);  // 0078F5D7 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0075FF80) { decomp::BroLvl_buchholz_Nop_75FF80(ctx); }
DECOMP_FUNC(0075FF90) { decomp::BroLvl_buchholz_Nop_75FF90(ctx); }
DECOMP_FUNC(0075FFF0) { decomp::BroLvl_buchholz_Nop_75FFF0(ctx); }
DECOMP_FUNC(00760000) { decomp::BroLvl_buchholz_Nop_760000(ctx); }
DECOMP_FUNC(00760010) { decomp::BroLvl_buchholz_Unwind_ReleaseString8_760010(ctx); }
DECOMP_FUNC(00760020) { decomp::BroLvl_buchholz_LevelApi_Empty74(ctx); }
DECOMP_FUNC(00760030) { decomp::BroLvl_buchholz_LevelApi_Empty74_760030(ctx); }
DECOMP_FUNC(00760040) { decomp::BroLvl_buchholz_LevelApi_BothTrue(ctx); }
DECOMP_FUNC(00760050) { decomp::BroLvl_buchholz_LevelApi_IsAnimType(ctx); }
DECOMP_FUNC(007600F0) { decomp::BroLvl_buchholz_Nop_7600F0(ctx); }
DECOMP_FUNC(00760100) { decomp::BroLvl_buchholz_Nop_760100(ctx); }
DECOMP_FUNC(00760110) { decomp::BroLvl_buchholz_Nop_760110(ctx); }
DECOMP_FUNC(007613F0) { decomp::BroLvl_buchholz_EntDelete(ctx); }
DECOMP_FUNC(00761400) { decomp::BroLvl_buchholz_EntDelete_761400(ctx); }
DECOMP_FUNC(00763400) { decomp::ScrField_262A34CE_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763450) { decomp::BroLvl_buchholz_GetEntKey555635D6(ctx); }
DECOMP_FUNC(00763480) { decomp::ScrField_C8CE86D6_BUCHHOLZ(ctx); }
DECOMP_FUNC(007634D0) { decomp::BroLvl_buchholz_EntFlagC8CE86D6(ctx); }
DECOMP_FUNC(00763530) { decomp::ScrField_D4D42A1D_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763580) { decomp::BroLvl_buchholz_EntFlagD4D42A1D(ctx); }
DECOMP_FUNC(007635E0) { decomp::ScrField_4C202FDE_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763690) { decomp::BroLvl_buchholz_InitEntKeyB210968E(ctx); }
DECOMP_FUNC(007636D0) { decomp::ScrField_0F0525ED_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763720) { decomp::ScrField_DC26B4C4_BUCHHOLZ(ctx); }
DECOMP_FUNC(007637C0) { decomp::ScrField_CC9734DC_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763810) { decomp::ScrField_DF26A293_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763860) { decomp::ScrField_21023515_BUCHHOLZ(ctx); }
DECOMP_FUNC(007638A0) { decomp::ScrField_21023515_IsDefined_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763900) { decomp::BroLvl_buchholz_InitEntKeyFD2768EA(ctx); }
DECOMP_FUNC(00763940) { decomp::ScrField_C80D9FF0_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763980) { decomp::ScrField_65E5EDA6_BUCHHOLZ(ctx); }
DECOMP_FUNC(007639C0) { decomp::ScrField_65E5EDA6_IsDefined_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763A20) { decomp::ScrField_AA24D8BA_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763A60) { decomp::ScrField_AA24D8BA_IsDefined_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763AC0) { decomp::ScrField_2E267BEB_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763B10) { decomp::ScrField_2E267BEB_IsDefined_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763B70) { decomp::BroLvl_buchholz_GetEntKey1B231515(ctx); }
DECOMP_FUNC(00763BA0) { decomp::BroLvl_buchholz_GetEntKeyFE0595E6(ctx); }
DECOMP_FUNC(00763BD0) { decomp::ScrField_0032BC4B_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763C20) { decomp::ScrField_0032BC4B_IsDefined_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763C80) { decomp::BroLvl_buchholz_GetEntKey3D396AD0(ctx); }
DECOMP_FUNC(00763D60) { decomp::ScrField_1AA449DD_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763DA0) { decomp::ScrField_1AA449DD_IsDefined_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763E00) { decomp::ScrField_7B6F1CB4_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763E50) { decomp::ScrField_2F258724_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763E90) { decomp::ScrField_F8063D02_BUCHHOLZ(ctx); }
DECOMP_FUNC(00763ED0) { decomp::BroLvl_buchholz_LevelApi_AnimHandle(ctx); }
DECOMP_FUNC(007683B0) { decomp::BroLvl_buchholz_StartThread766C00(ctx); }
DECOMP_FUNC(0076DB50) { decomp::BroLvl_buchholz_GetEntKey5E241A2A(ctx); }
DECOMP_FUNC(0076DB80) { decomp::ScrField_5E241A2A_IsDefined_BUCHHOLZ(ctx); }
DECOMP_FUNC(0076DBF0) { decomp::BroLvl_buchholz_GetEntKeyC5121AEE(ctx); }
DECOMP_FUNC(0076DC20) { decomp::BroLvl_buchholz_GetEntKeyB527D7F6(ctx); }
DECOMP_FUNC(0076DC50) { decomp::ScrField_B527D7F6_IsDefined_BUCHHOLZ(ctx); }
DECOMP_FUNC(00777240) { decomp::BroLvl_buchholz_GetEntKeyCBA2ABE2(ctx); }
DECOMP_FUNC(0077AB10) { decomp::BroLvl_buchholz_StartThread77A7A0(ctx); }
DECOMP_FUNC(0077E870) { decomp::BroLvl_buchholz_SetVarAccessors(ctx); }
DECOMP_FUNC(0077F650) { decomp::BroLvl_buchholz_Shutdown(ctx); }
DECOMP_FUNC(0077FC90) { decomp::BroLvl_buchholz_StartThread77EC30(ctx); }
DECOMP_FUNC(0077FE60) { decomp::BroLvl_buchholz_StartThread77EE20(ctx); }
DECOMP_FUNC(00780D30) { decomp::BroLvl_buchholz_StartThread77F340(ctx); }
DECOMP_FUNC(00781680) { decomp::BroLvl_buchholz_StartThread77FCF0(ctx); }
DECOMP_FUNC(007824B0) { decomp::BroLvl_buchholz_StartThread7801A0(ctx); }
DECOMP_FUNC(007831E0) { decomp::BroLvl_buchholz_StartThread781C10(ctx); }
DECOMP_FUNC(0078A400) { decomp::std_fill_u32_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078A690) { decomp::AeThreadFunctor4_ent_i_f_f_Invoke_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078A6E0) { decomp::AeThreadFunctor5_ent_ent_f_f_f_Invoke_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078A7F0) { decomp::AeThreadFunctor4_ent_i_i_b_Invoke_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078A840) { decomp::Scr_StartThread_ent_str_str_f_f_b_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078A8E0) { decomp::Scr_StartThread_ent_str_str_f_f_b_BUCHHOLZ_78A8E0(ctx); }
DECOMP_FUNC(0078AA40) { decomp::Scr_StartThread_ent_i_i_b_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078AAB0) { decomp::Scr_StartThread_ent_i_f_i_i_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078AB20) { decomp::Scr_StartThread_ent_ent_hash_str_ent_ent_b_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078ABC0) { decomp::std_copy_backward_u32_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078ABF0) { decomp::AeThreadFunctor_BUCHHOLZ_DeletingDtor(ctx); }
DECOMP_FUNC(0078AC70) { decomp::AeThreadFunctor_BUCHHOLZ_DeletingDtor_78AC70(ctx); }
DECOMP_FUNC(0078AC90) { decomp::AeThreadFunctor_BUCHHOLZ_DeletingDtor_78AC90(ctx); }
DECOMP_FUNC(0078ACB0) { decomp::BroLvl_buchholz_SetVtable7F48D4(ctx); }
DECOMP_FUNC(0078ACC0) { decomp::BroLvl_buchholz_Dtor_String14(ctx); }
DECOMP_FUNC(0078ADB0) { decomp::std_uninitialized_copy_u32_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078ADE0) { decomp::std_list_Clear_Plain_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078AE20) { decomp::BroLvl_buchholz_NewListHead34(ctx); }
DECOMP_FUNC(0078AE60) { decomp::BroLvl_buchholz_NewListHead18(ctx); }
DECOMP_FUNC(0078AE80) { decomp::BroLvl_buchholz_NewListHead10(ctx); }
DECOMP_FUNC(0078AEC0) { decomp::BroLvl_buchholz_NewPairNode(ctx); }
DECOMP_FUNC(0078AEF0) { decomp::BroLvl_buchholz_List_Erase(ctx); }
DECOMP_FUNC(0078B0A0) { decomp::Vec3Vector_Assign_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078B130) { decomp::std_uninitialized_fill_n_u32_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078B180) { decomp::BroLvl_buchholz_NewArrayCopy_45C5B0(ctx); }
DECOMP_FUNC(0078B1E0) { decomp::BroLvl_buchholz_FreeBoxedArray(ctx); }
DECOMP_FUNC(0078B340) { decomp::AeThreadFunctor_BUCHHOLZ_DeletingDtor_78B340(ctx); }
DECOMP_FUNC(0078B3C0) { decomp::AeThreadFunctor_BUCHHOLZ_DeletingDtor_78B3C0(ctx); }
DECOMP_FUNC(0078B3E0) { decomp::AeThreadFunctor7_ent_arrent_str_i_f_f_b_BUCHHOLZ_Dtor(ctx); }
DECOMP_FUNC(0078B6A0) { decomp::BroLvl_buchholz_UninitFillN(ctx); }
DECOMP_FUNC(0078B6D0) { decomp::Scr_StartThread_ent_arrent_str_i_f_f_b_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078B770) { decomp::Scr_StartThread_ent_vec_f_str_f_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078B800) { decomp::PtrVector_Erase_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078B840) { decomp::std_list_BuyNodeEntArray_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078B8E0) { decomp::BroLvl_buchholz_DynArray_Clear(ctx); }
DECOMP_FUNC(0078B980) { decomp::BroLvl_buchholz_StringList_Erase(ctx); }
DECOMP_FUNC(0078B9D0) { decomp::HashMap_Dtor_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078BA40) { decomp::std_list_IncSize_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078BD30) { decomp::std_list_IncSize_BUCHHOLZ_78BD30(ctx); }
DECOMP_FUNC(0078BDD0) { decomp::std_list_IncSize_BUCHHOLZ_78BDD0(ctx); }
DECOMP_FUNC(0078BE70) { decomp::std_list_IncSize_BUCHHOLZ_78BE70(ctx); }
DECOMP_FUNC(0078BF10) { decomp::std_list_IncSize_BUCHHOLZ_78BF10(ctx); }
DECOMP_FUNC(0078BFB0) { decomp::std_vector_Buy4_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078C0E0) { decomp::WordVector_Resize_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078C3A0) { decomp::std_vector_ConstructN4_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078C420) { decomp::std_vector_ConstructN4_BUCHHOLZ_78C420(ctx); }
DECOMP_FUNC(0078C4A0) { decomp::BroLvl_buchholz_ReleaseStringC(ctx); }
DECOMP_FUNC(0078C4B0) { decomp::BroLvl_buchholz_ReleaseStringC_78C4B0(ctx); }
DECOMP_FUNC(0078C4C0) { decomp::BroLvl_buchholz_ReleaseStringC_78C4C0(ctx); }
DECOMP_FUNC(0078C630) { decomp::WordVector_Resize_BUCHHOLZ_78C630(ctx); }
DECOMP_FUNC(0078C6A0) { decomp::HashMap_Ctor_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078C720) { decomp::HashMap_Ctor_BUCHHOLZ_78C720(ctx); }
DECOMP_FUNC(0078C8B0) { decomp::HashMap_Ctor_BUCHHOLZ_78C8B0(ctx); }
DECOMP_FUNC(0078C930) { decomp::HashMap_Ctor_BUCHHOLZ_78C930(ctx); }
DECOMP_FUNC(0078C9B0) { decomp::HashMap_CopyCtor_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078CB30) { decomp::HashMap_CopyCtor_BUCHHOLZ_78CB30(ctx); }
DECOMP_FUNC(0078D290) { decomp::HashMap_CopyCtor_BUCHHOLZ_78D290(ctx); }
DECOMP_FUNC(0078D300) { decomp::HashMap_Index_BUCHHOLZ_13(ctx); }
DECOMP_FUNC(0078D440) { decomp::HashMap_Index_BUCHHOLZ_14(ctx); }
DECOMP_FUNC(0078D500) { decomp::std_list_Clear_BUCHHOLZ_78D500(ctx); }
DECOMP_FUNC(0078D540) { decomp::std_list_Clear_BUCHHOLZ_78D540(ctx); }
DECOMP_FUNC(0078D580) { decomp::std_list_Clear_BUCHHOLZ_78D580(ctx); }
DECOMP_FUNC(0078D680) { decomp::std_list_BuyNodeHashMap_BUCHHOLZ_78D680(ctx); }
DECOMP_FUNC(0078D710) { decomp::std_list_BuyNodeHashMap_BUCHHOLZ_78D710(ctx); }
DECOMP_FUNC(0078D830) { decomp::HashMap_Dtor_BUCHHOLZ_78D830(ctx); }
DECOMP_FUNC(0078D8A0) { decomp::HashMap_Dtor_BUCHHOLZ_78D8A0(ctx); }
DECOMP_FUNC(0078D910) { decomp::HashMap_Dtor_BUCHHOLZ_78D910(ctx); }
DECOMP_FUNC(0078D980) { decomp::HashMap_Ctor_BUCHHOLZ_78D980(ctx); }
DECOMP_FUNC(0078DA00) { decomp::HashMap_Ctor_BUCHHOLZ_78DA00(ctx); }
DECOMP_FUNC(0078DA80) { decomp::HashMap_Ctor_BUCHHOLZ_78DA80(ctx); }
DECOMP_FUNC(0078E280) { decomp::HashMap_Index_BUCHHOLZ_78E280(ctx); }
DECOMP_FUNC(0078E350) { decomp::HashMap_Index_BUCHHOLZ_78E350(ctx); }
DECOMP_FUNC(0078E740) { decomp::StaticHashMap_9220A0_CreateOrDestroy_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078E7F0) { decomp::StaticHashMap_9220A4_CreateOrDestroy_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078E8A0) { decomp::StaticHashMap_9220A8_CreateOrDestroy_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078E950) { decomp::StaticHashMap_9220AC_CreateOrDestroy_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078EA00) { decomp::StaticHashMap_9220B0_CreateOrDestroy_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078EAB0) { decomp::StaticHashMap_9220B4_CreateOrDestroy_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078EB60) { decomp::StaticHashMap_9220B8_CreateOrDestroy_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078EC10) { decomp::StaticHashMap_9220BC_CreateOrDestroy_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078EDA0) { decomp::StaticHashMap_009220A0_SetString_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078EE60) { decomp::StaticHashMap_009220A0_Get_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078EF00) { decomp::BroLvl_buchholz_VarsA_Set(ctx); }
DECOMP_FUNC(0078EF40) { decomp::BroLvl_buchholz_VarsA_Get(ctx); }
DECOMP_FUNC(0078EF70) { decomp::BroLvl_buchholz_VarsB_SetFloat(ctx); }
DECOMP_FUNC(0078EFC0) { decomp::BroLvl_buchholz_VarsB_GetFloat(ctx); }
DECOMP_FUNC(0078EFF0) { decomp::BroLvl_buchholz_VarsA_Set_78EFF0(ctx); }
DECOMP_FUNC(0078F030) { decomp::BroLvl_buchholz_VarsC_Get(ctx); }
DECOMP_FUNC(0078F060) { decomp::StaticHashMap_009220B0_SetString_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078F120) { decomp::StaticHashMap_009220B0_Get_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078F1C0) { decomp::BroLvl_buchholz_VarsA_Set_78F1C0(ctx); }
DECOMP_FUNC(0078F200) { decomp::BroLvl_buchholz_VarsA_Get_78F200(ctx); }
DECOMP_FUNC(0078F230) { decomp::BroLvl_buchholz_VarsB_SetFloat_78F230(ctx); }
DECOMP_FUNC(0078F280) { decomp::BroLvl_buchholz_VarsB_GetFloat_78F280(ctx); }
DECOMP_FUNC(0078F2B0) { decomp::BroLvl_buchholz_VarsA_Set_78F2B0(ctx); }
DECOMP_FUNC(0078F2F0) { decomp::BroLvl_buchholz_VarsC_Get_78F2F0(ctx); }
DECOMP_FUNC(0078F320) { decomp::StaticHashMap_9220C8_CreateOrDestroy_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078F3D0) { decomp::StaticHashMap_9220CC_CreateOrDestroy_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078F480) { decomp::StaticHashMap_9220D0_CreateOrDestroy_BUCHHOLZ(ctx); }
DECOMP_FUNC(0078F530) { decomp::StaticHashMap_9220D4_CreateOrDestroy_BUCHHOLZ(ctx); }
