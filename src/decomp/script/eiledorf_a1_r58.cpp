// script / EILEDORF mission section, agent 1 round 58: the eiledorf level script's functions whose code is the same, instruction
// for instruction, as a PROLOGUE or ORAN function decompiled in rounds 38-48 (only the addresses differ: the section's own
// callees, globals, keys and vtables), drafted by tools/decomp/draft.py and reviewed against the game's listing (each
// line keeps the instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_eiledorf_LevelApi_Empty74 (0073D4C0): the level callback at +0x74: a tail jump to BroScr_EmptyFunc_77 (0x124AA0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_eiledorf_LevelApi_Empty74(X86Context& c) {
    return Jump(c, 0x00124AA0);  // 0073D4C0 jmp 0x00124AA0
}

// BroLvl_eiledorf_LevelApi_Empty74_73D4D0 (0073D4D0): the level callback at +0x74: a tail jump to 0x124BC0 (0x124BC0) (the same code as BroLvl_prologue_LevelApi_Empty74, 0x0041B7F0, of PROLOGUE)
void BroLvl_eiledorf_LevelApi_Empty74_73D4D0(X86Context& c) {
    return Jump(c, 0x00124BC0);  // 0073D4D0 jmp 0x00124BC0
}

// BroLvl_eiledorf_LevelApi_BothTrue (0073D4E0): the level callback at +0x5C: BroScr_ReturnTrue_2 (0x124BD0) called twice, al 1 when the second answers true (its low byte not 0), else 0 (the same code as BroLvl_prologue_LevelApi_BothTrue, 0x0041B890, of PROLOGUE)
void BroLvl_eiledorf_LevelApi_BothTrue(X86Context& c) {
    CallAt(c, 0x00124BD0, 0x0073D4E5);  // 0073D4E0 call 0x00124BD0
    CallAt(c, 0x00124BD0, 0x0073D4EA);  // 0073D4E5 call 0x00124BD0
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 0073D4EC setnz al
    return Ret(c);  // 0073D4EF ret
}

// BroLvl_eiledorf_Nop_73D580 (0073D580): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_eiledorf_Nop_73D580(X86Context& c) {
    return Ret(c);  // 0073D580 ret
}

// BroLvl_eiledorf_Nop_73D590 (0073D590): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_eiledorf_Nop_73D590(X86Context& c) {
    return Ret(c);  // 0073D590 ret
}

// BroLvl_eiledorf_Nop_73D5A0 (0073D5A0): returns at once (the same code as BroLvl_prologue_Nop_41A220, 0x0041A220, of PROLOGUE)
void BroLvl_eiledorf_Nop_73D5A0(X86Context& c) {
    return Ret(c);  // 0073D5A0 ret
}

// BroLvl_eiledorf_StartThreads7406C0 (00743A30): threads of 0x7406C0 and 0x740740 on the level object's (0x922030) entity (+4, Scr_AddThreadImport) (the same code as BroLvl_oran_StartThreads4778E0, 0x0049F690, of ORAN)
void BroLvl_eiledorf_StartThreads7406C0(X86Context& c) {
    c.eax = R32(0x922030u);  // 00743A30 mov eax, [0x00922030]
    if (c.eax != 0) {  // 00743A37 jz 0x00743A3E
        c.ecx = c.eax + 0x4u;  // 00743A39 lea ecx, [eax+0x04]
        goto loc_00743A40;  // 00743A3C jmp 0x00743A40
    }
    c.ecx = 0u;  // 00743A3E xor ecx, ecx
loc_00743A40:
    Push(c, c.ecx);  // 00743A40 push ecx
    c.ecx = R32(c.ecx);  // 00743A41 mov ecx, [ecx]
    c.eax = c.esp;  // 00743A43 mov eax, esp
    Push(c, 0x7406C0u);  // 00743A45 push 0x7406C0
    Push(c, 0x0u);  // 00743A4A push 0x00
    Push(c, 0x0u);  // 00743A4C push 0x00
    Push(c, 0x0u);  // 00743A4E push 0x00
    Push(c, 0x0u);  // 00743A50 push 0x00
    W32(c.eax, c.ecx);  // 00743A52 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00743A59);  // 00743A54 call 0x0011A910
    c.eax = R32(0x922030u);  // 00743A59 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 00743A5E add esp, 0x18
    if (c.eax != 0) {  // 00743A63 jz 0x00743A6A
        c.eax = c.eax + 0x4u;  // 00743A65 add eax, 0x04
        goto loc_00743A6C;  // 00743A68 jmp 0x00743A6C
    }
    c.eax = 0u;  // 00743A6A xor eax, eax
loc_00743A6C:
    c.edx = R32(c.eax);  // 00743A6C mov edx, [eax]
    Push(c, c.ecx);  // 00743A6E push ecx
    c.ecx = c.esp;  // 00743A6F mov ecx, esp
    Push(c, 0x740740u);  // 00743A71 push 0x740740
    Push(c, 0x0u);  // 00743A76 push 0x00
    Push(c, 0x0u);  // 00743A78 push 0x00
    Push(c, 0x0u);  // 00743A7A push 0x00
    Push(c, 0x0u);  // 00743A7C push 0x00
    W32(c.ecx, c.edx);  // 00743A7E mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00743A85);  // 00743A80 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00743A85 add esp, 0x18
    return Ret(c);  // 00743A88 ret
}

// BroLvl_eiledorf_StartThreads740850 (00743A90): threads of 0x740850 and 0x740960 on the level object's (0x922030) entity (+4, Scr_AddThreadImport) (the same code as BroLvl_oran_StartThreads4778E0, 0x0049F690, of ORAN)
void BroLvl_eiledorf_StartThreads740850(X86Context& c) {
    c.eax = R32(0x922030u);  // 00743A90 mov eax, [0x00922030]
    if (c.eax != 0) {  // 00743A97 jz 0x00743A9E
        c.ecx = c.eax + 0x4u;  // 00743A99 lea ecx, [eax+0x04]
        goto loc_00743AA0;  // 00743A9C jmp 0x00743AA0
    }
    c.ecx = 0u;  // 00743A9E xor ecx, ecx
loc_00743AA0:
    Push(c, c.ecx);  // 00743AA0 push ecx
    c.ecx = R32(c.ecx);  // 00743AA1 mov ecx, [ecx]
    c.eax = c.esp;  // 00743AA3 mov eax, esp
    Push(c, 0x740850u);  // 00743AA5 push 0x740850
    Push(c, 0x0u);  // 00743AAA push 0x00
    Push(c, 0x0u);  // 00743AAC push 0x00
    Push(c, 0x0u);  // 00743AAE push 0x00
    Push(c, 0x0u);  // 00743AB0 push 0x00
    W32(c.eax, c.ecx);  // 00743AB2 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00743AB9);  // 00743AB4 call 0x0011A910
    c.eax = R32(0x922030u);  // 00743AB9 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 00743ABE add esp, 0x18
    if (c.eax != 0) {  // 00743AC3 jz 0x00743ACA
        c.eax = c.eax + 0x4u;  // 00743AC5 add eax, 0x04
        goto loc_00743ACC;  // 00743AC8 jmp 0x00743ACC
    }
    c.eax = 0u;  // 00743ACA xor eax, eax
loc_00743ACC:
    c.edx = R32(c.eax);  // 00743ACC mov edx, [eax]
    Push(c, c.ecx);  // 00743ACE push ecx
    c.ecx = c.esp;  // 00743ACF mov ecx, esp
    Push(c, 0x740960u);  // 00743AD1 push 0x740960
    Push(c, 0x0u);  // 00743AD6 push 0x00
    Push(c, 0x0u);  // 00743AD8 push 0x00
    Push(c, 0x0u);  // 00743ADA push 0x00
    Push(c, 0x0u);  // 00743ADC push 0x00
    W32(c.ecx, c.edx);  // 00743ADE mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00743AE5);  // 00743AE0 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00743AE5 add esp, 0x18
    return Ret(c);  // 00743AE8 ret
}

// BroLvl_eiledorf_StartThreads7410C0 (00743B70): threads of 0x7410C0 and 0x7411D0 on the level object's (0x922030) entity (+4, Scr_AddThreadImport) (the same code as BroLvl_oran_StartThreads4778E0, 0x0049F690, of ORAN)
void BroLvl_eiledorf_StartThreads7410C0(X86Context& c) {
    c.eax = R32(0x922030u);  // 00743B70 mov eax, [0x00922030]
    if (c.eax != 0) {  // 00743B77 jz 0x00743B7E
        c.ecx = c.eax + 0x4u;  // 00743B79 lea ecx, [eax+0x04]
        goto loc_00743B80;  // 00743B7C jmp 0x00743B80
    }
    c.ecx = 0u;  // 00743B7E xor ecx, ecx
loc_00743B80:
    Push(c, c.ecx);  // 00743B80 push ecx
    c.ecx = R32(c.ecx);  // 00743B81 mov ecx, [ecx]
    c.eax = c.esp;  // 00743B83 mov eax, esp
    Push(c, 0x7410C0u);  // 00743B85 push 0x7410C0
    Push(c, 0x0u);  // 00743B8A push 0x00
    Push(c, 0x0u);  // 00743B8C push 0x00
    Push(c, 0x0u);  // 00743B8E push 0x00
    Push(c, 0x0u);  // 00743B90 push 0x00
    W32(c.eax, c.ecx);  // 00743B92 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00743B99);  // 00743B94 call 0x0011A910
    c.eax = R32(0x922030u);  // 00743B99 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 00743B9E add esp, 0x18
    if (c.eax != 0) {  // 00743BA3 jz 0x00743BAA
        c.eax = c.eax + 0x4u;  // 00743BA5 add eax, 0x04
        goto loc_00743BAC;  // 00743BA8 jmp 0x00743BAC
    }
    c.eax = 0u;  // 00743BAA xor eax, eax
loc_00743BAC:
    c.edx = R32(c.eax);  // 00743BAC mov edx, [eax]
    Push(c, c.ecx);  // 00743BAE push ecx
    c.ecx = c.esp;  // 00743BAF mov ecx, esp
    Push(c, 0x7411D0u);  // 00743BB1 push 0x7411D0
    Push(c, 0x0u);  // 00743BB6 push 0x00
    Push(c, 0x0u);  // 00743BB8 push 0x00
    Push(c, 0x0u);  // 00743BBA push 0x00
    Push(c, 0x0u);  // 00743BBC push 0x00
    W32(c.ecx, c.edx);  // 00743BBE mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00743BC5);  // 00743BC0 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00743BC5 add esp, 0x18
    return Ret(c);  // 00743BC8 ret
}

// BroLvl_eiledorf_SetVarAccessors (0075E550): (table) the level variable accessors put in the table's slots +0x14 to +0x50 (0x75F350 to 0x75F8A0) (the same code as BroLvl_prologue_SetVarAccessors, 0x004533D0, of PROLOGUE)
void BroLvl_eiledorf_SetVarAccessors(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0075E550 mov eax, [esp+0x04]
    W32(c.eax + 0x14u, 0x75F350u);  // 0075E554 mov dword ptr [eax+0x14], 0x75F350
    W32(c.eax + 0x18u, 0x75F410u);  // 0075E55B mov dword ptr [eax+0x18], 0x75F410
    W32(c.eax + 0x1Cu, 0x75F4B0u);  // 0075E562 mov dword ptr [eax+0x1C], 0x75F4B0
    W32(c.eax + 0x20u, 0x75F4F0u);  // 0075E569 mov dword ptr [eax+0x20], 0x75F4F0
    W32(c.eax + 0x24u, 0x75F520u);  // 0075E570 mov dword ptr [eax+0x24], 0x75F520
    W32(c.eax + 0x28u, 0x75F570u);  // 0075E577 mov dword ptr [eax+0x28], 0x75F570
    W32(c.eax + 0x2Cu, 0x75F5A0u);  // 0075E57E mov dword ptr [eax+0x2C], 0x75F5A0
    W32(c.eax + 0x30u, 0x75F5E0u);  // 0075E585 mov dword ptr [eax+0x30], 0x75F5E0
    W32(c.eax + 0x34u, 0x75F610u);  // 0075E58C mov dword ptr [eax+0x34], 0x75F610
    W32(c.eax + 0x38u, 0x75F6D0u);  // 0075E593 mov dword ptr [eax+0x38], 0x75F6D0
    W32(c.eax + 0x3Cu, 0x75F770u);  // 0075E59A mov dword ptr [eax+0x3C], 0x75F770
    W32(c.eax + 0x40u, 0x75F7B0u);  // 0075E5A1 mov dword ptr [eax+0x40], 0x75F7B0
    W32(c.eax + 0x44u, 0x75F7E0u);  // 0075E5A8 mov dword ptr [eax+0x44], 0x75F7E0
    W32(c.eax + 0x48u, 0x75F830u);  // 0075E5AF mov dword ptr [eax+0x48], 0x75F830
    W32(c.eax + 0x4Cu, 0x75F860u);  // 0075E5B6 mov dword ptr [eax+0x4C], 0x75F860
    W32(c.eax + 0x50u, 0x75F8A0u);  // 0075E5BD mov dword ptr [eax+0x50], 0x75F8A0
    return Ret(c);  // 0075E5C4 ret
}

// BroLvl_eiledorf_Shutdown (0075E5D0): the objects at 0x922038 and 0x92203C, when there are any, deleted (their deleting destructor, flag 1); the words 0x922030, 0x922034, 0x922038, 0x92203C, 0x922EE0, 0x922EE4, 0x922EF8 and 0x922EFC cleared; the twelve static hash maps destroyed (the section's StaticHashMap_..._CreateOrDestroy_EILEDORF functions with 1) (the same code as BroLvl_oran_Shutdown, 0x004A6E10, of ORAN)
void BroLvl_eiledorf_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x922038u);  // 0075E5D0 mov ecx, [0x00922038]
    Push(c, c.esi);  // 0075E5D6 push esi
    c.esi = 0u;  // 0075E5D7 xor esi, esi
    if (c.ecx != c.esi) {  // 0075E5DB jz 0x0075E5E3
        c.eax = R32(c.ecx);  // 0075E5DD mov eax, [ecx]
        Push(c, 0x1u);  // 0075E5DF push 0x01
        CallAt(c, R32(c.eax), 0x0075E5E3);  // 0075E5E1 call [eax]
    }
    c.ecx = R32(0x92203Cu);  // 0075E5E3 mov ecx, [0x0092203C]
    ua = c.ecx; ub = c.esi;
    W32(0x922038u, c.esi);  // 0075E5EB mov [0x00922038], esi
    W32(0x922030u, c.esi);  // 0075E5F1 mov [0x00922030], esi
    W32(0x922EF8u, c.esi);  // 0075E5F7 mov [0x00922EF8], esi
    W32(0x922EE0u, c.esi);  // 0075E5FD mov [0x00922EE0], esi
    if (ua != ub) {  // 0075E603 jz 0x0075E60B
        c.edx = R32(c.ecx);  // 0075E605 mov edx, [ecx]
        Push(c, 0x1u);  // 0075E607 push 0x01
        CallAt(c, R32(c.edx), 0x0075E60B);  // 0075E609 call [edx]
    }
    Push(c, 0x1u);  // 0075E60B push 0x01
    W32(0x92203Cu, c.esi);  // 0075E60D mov [0x0092203C], esi
    W32(0x922034u, c.esi);  // 0075E613 mov [0x00922034], esi
    W32(0x922EFCu, c.esi);  // 0075E619 mov [0x00922EFC], esi
    W32(0x922EE4u, c.esi);  // 0075E61F mov [0x00922EE4], esi
    CallAt(c, 0x0075EDD0, 0x0075E62A);  // 0075E625 call 0x0075EDD0
    Push(c, 0x1u);  // 0075E62A push 0x01
    CallAt(c, 0x0075F8D0, 0x0075E631);  // 0075E62C call 0x0075F8D0
    Push(c, 0x1u);  // 0075E631 push 0x01
    CallAt(c, 0x0075F980, 0x0075E638);  // 0075E633 call 0x0075F980
    Push(c, 0x1u);  // 0075E638 push 0x01
    CallAt(c, 0x0075EE80, 0x0075E63F);  // 0075E63A call 0x0075EE80
    Push(c, 0x1u);  // 0075E63F push 0x01
    CallAt(c, 0x0075EF30, 0x0075E646);  // 0075E641 call 0x0075EF30
    Push(c, 0x1u);  // 0075E646 push 0x01
    CallAt(c, 0x0075EFE0, 0x0075E64D);  // 0075E648 call 0x0075EFE0
    Push(c, 0x1u);  // 0075E64D push 0x01
    CallAt(c, 0x0075F090, 0x0075E654);  // 0075E64F call 0x0075F090
    Push(c, 0x1u);  // 0075E654 push 0x01
    CallAt(c, 0x0075FA30, 0x0075E65B);  // 0075E656 call 0x0075FA30
    Push(c, 0x1u);  // 0075E65B push 0x01
    CallAt(c, 0x0075F140, 0x0075E662);  // 0075E65D call 0x0075F140
    Push(c, 0x1u);  // 0075E662 push 0x01
    CallAt(c, 0x0075FAE0, 0x0075E669);  // 0075E664 call 0x0075FAE0
    Push(c, 0x1u);  // 0075E669 push 0x01
    CallAt(c, 0x0075F1F0, 0x0075E670);  // 0075E66B call 0x0075F1F0
    Push(c, 0x1u);  // 0075E670 push 0x01
    CallAt(c, 0x0075F2A0, 0x0075E677);  // 0075E672 call 0x0075F2A0
    c.esp = c.esp + 0x30u;  // 0075E677 add esp, 0x30
    c.esi = Pop(c);  // 0075E67A pop esi
    return Ret(c);  // 0075E67B ret
}

// AeThreadFunctor4_ent_str_f_f_EILEDORF_Ctor (0075EBD0): (ecx functor; the thread's arguments; ret 0x14) a script thread functor made: vtable 0x81DE0C, the method and the arguments stored after it (script strings by ScriptString_Copy, arrays by their assign); returns the functor (the same code as AeThreadFunctor4_ent_str_f_f_PROLOGUE_Ctor, 0x004599C0, of PROLOGUE)
void AeThreadFunctor4_ent_str_f_f_EILEDORF_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0075EBD0 push 0xFFFFFFFF
    Push(c, 0x367868u);  // 0075EBD2 push 0x367868
    c.eax = R32(c.fs_base);  // 0075EBD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0075EBDD push eax
    W32(c.fs_base, c.esp);  // 0075EBDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0075EBE5 push ecx
    Push(c, c.esi);  // 0075EBE6 push esi
    c.esi = c.ecx;  // 0075EBE7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0075EBE9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0075EBED mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0075EBF1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0075EBF5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0075EBF8 mov eax, [esp+0x20]
    W32(c.esi, 0x81DE0Cu);  // 0075EBFC mov dword ptr [esi], 0x81DE0C
    c.edx = R32(c.ecx);  // 0075EC02 mov edx, [ecx]
    Push(c, c.eax);  // 0075EC04 push eax
    c.ecx = c.esi + 0xCu;  // 0075EC05 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 0075EC08 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 0075EC10 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x0075EC18);  // 0075EC13 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 0075EC18 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 0075EC1C mov edx, [ecx]
    c.eax = R32(c.esp + 0x28u);  // 0075EC1E mov eax, [esp+0x28]
    W32(c.esi + 0x10u, c.edx);  // 0075EC22 mov [esi+0x10], edx
    c.ecx = R32(c.eax);  // 0075EC25 mov ecx, [eax]
    W32(c.esi + 0x14u, c.ecx);  // 0075EC27 mov [esi+0x14], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0075EC2A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0075EC2E mov eax, esi
    c.esi = Pop(c);  // 0075EC30 pop esi
    W32(c.fs_base, c.ecx);  // 0075EC31 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0075EC38 add esp, 0x10
    return Ret(c, 0x14);  // 0075EC3B ret 0x14
}

// AeThreadFunctor4_ent_str_f_f_Invoke_EILEDORF (0075EC40): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor4_ent_str_f_f_Invoke, 0x00459A30, of PROLOGUE)
void AeThreadFunctor4_ent_str_f_f_Invoke_EILEDORF(X86Context& c) {
    Push(c, c.ecx);  // 0075EC40 push ecx
    Push(c, c.esi);  // 0075EC41 push esi
    c.esi = c.ecx;  // 0075EC42 mov esi, ecx
    c.eax = R32(c.esi + 0x14u);  // 0075EC44 mov eax, [esi+0x14]
    c.ecx = R32(c.esi + 0x10u);  // 0075EC47 mov ecx, [esi+0x10]
    Push(c, c.eax);  // 0075EC4A push eax
    Push(c, c.ecx);  // 0075EC4B push ecx
    Push(c, c.ecx);  // 0075EC4C push ecx
    c.edx = c.esi + 0xCu;  // 0075EC4D lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 0075EC50 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0075EC52 mov [esp+0x10], esp
    Push(c, c.edx);  // 0075EC56 push edx
    CallAt(c, 0x0011D5E0, 0x0075EC5C);  // 0075EC57 call 0x0011D5E0
    Push(c, c.ecx);  // 0075EC5C push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0075EC5D mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0075EC60 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075EC62 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075EC66 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0075EC6B);  // 0075EC68 call [esi+0x04]
    c.esp = c.esp + 0x10u;  // 0075EC6B add esp, 0x10
    c.esi = Pop(c);  // 0075EC6E pop esi
    c.ecx = Pop(c);  // 0075EC6F pop ecx
    return Ret(c);  // 0075EC70 ret
}

// AeThreadFunctor3_ent_i_f_Invoke_EILEDORF (0075EC80): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign) (the same code as AeThreadFunctor3_ent_i_f_Invoke, 0x00459290, of PROLOGUE)
void AeThreadFunctor3_ent_i_f_Invoke_EILEDORF(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 0075EC80 mov eax, [ecx+0x10]
    c.edx = R32(c.ecx + 0xCu);  // 0075EC83 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0075EC86 push eax
    Push(c, c.edx);  // 0075EC87 push edx
    c.edx = R32(c.ecx + 0x8u);  // 0075EC88 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0075EC8B push ecx
    c.eax = c.esp;  // 0075EC8C mov eax, esp
    W32(c.eax, c.edx);  // 0075EC8E mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0075EC93);  // 0075EC90 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 0075EC93 add esp, 0x0C
    return Ret(c);  // 0075EC96 ret
}

// Scr_StartThread_ent_str_f_f_EILEDORF (0075ECA0): (ent, body, arguments...) a thread functor (vtable 0x81DE0C, built by 0x75EBD0) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C (the same code as Scr_StartThread_ent_str_f_f_PROLOGUE, 0x0045B190, of PROLOGUE)
void Scr_StartThread_ent_str_f_f_EILEDORF(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0075ECA0 push 0xFFFFFFFF
    Push(c, 0x36784Bu);  // 0075ECA2 push 0x36784B
    c.eax = R32(c.fs_base);  // 0075ECA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0075ECAD push eax
    W32(c.fs_base, c.esp);  // 0075ECAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0075ECB5 push ecx
    Push(c, 0x18u);  // 0075ECB6 push 0x18
    CallAt(c, R32(0x922928u), 0x0075ECBE);  // 0075ECB8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075ECBE add esp, 0x04
    W32(c.esp, c.eax);  // 0075ECC1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0075ECC6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0075ECCE jz 0x0075ECF2
        c.ecx = R32(c.esp + 0x34u);  // 0075ECD0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0075ECD4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0075ECD8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0075ECD9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0075ECDD push edx
        Push(c, c.ecx);  // 0075ECDE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0075ECDF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0075ECE3 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0075ECE7 push edx
        Push(c, c.ecx);  // 0075ECE8 push ecx
        c.ecx = c.eax;  // 0075ECE9 mov ecx, eax
        CallAt(c, 0x0075EBD0, 0x0075ECF0);  // 0075ECEB call 0x0075EBD0
        goto loc_0075ECF4;  // 0075ECF0 jmp 0x0075ECF4
    }
    c.eax = 0u;  // 0075ECF2 xor eax, eax
loc_0075ECF4:
    c.edx = R32(c.esp + 0x14u);  // 0075ECF4 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0075ECF8 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0075ECFC push edx
    c.edx = R32(c.esp + 0x20u);  // 0075ECFD mov edx, [esp+0x20]
    Push(c, c.eax);  // 0075ED01 push eax
    c.eax = R32(c.esp + 0x30u);  // 0075ED02 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0075ED06 push eax
    c.eax = R32(c.esp + 0x24u);  // 0075ED07 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0075ED0B push ecx
    Push(c, c.edx);  // 0075ED0C push edx
    Push(c, c.eax);  // 0075ED0D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0075ED0E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0075ED1C);  // 0075ED16 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0075ED1C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0075ED20 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0075ED27 add esp, 0x28
    return Ret(c);  // 0075ED2A ret
}

// BroLvl_eiledorf_SetVtable7F48D4 (0075ED30): (ecx object) its vtable set to 0x7F48D4 (the same code as BroLvl_prologue_SetVtable7F48C4, 0x00458FC0, of PROLOGUE)
void BroLvl_eiledorf_SetVtable7F48D4(X86Context& c) {
    W32(c.ecx, 0x7F48D4u);  // 0075ED30 mov dword ptr [ecx], 0x7F48D4
    return Ret(c);  // 0075ED36 ret
}

// AeThreadFunctor_EILEDORF_DeletingDtor (0075ED40): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_EILEDORF_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0075ED40 push esi
    c.esi = c.ecx;  // 0075ED41 mov esi, ecx
    CallAt(c, 0x0075ED60, 0x0075ED48);  // 0075ED43 call 0x0075ED60
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0075ED4D jz 0x0075ED59
        Push(c, c.esi);  // 0075ED4F push esi
        CallAt(c, R32(0x92292Cu), 0x0075ED56);  // 0075ED50 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0075ED56 add esp, 0x04
    }
    c.eax = c.esi;  // 0075ED59 mov eax, esi
    c.esi = Pop(c);  // 0075ED5B pop esi
    return Ret(c, 0x4);  // 0075ED5C ret 0x04
}

// BroLvl_eiledorf_Dtor_StringC (0075ED60): (ecx object) the script string at +0xC released (an SEH frame), then the vtable set to 0x7F48D4 (the same code as BroLvl_prologue_Dtor_StringC, 0x0045BF80, of PROLOGUE)
void BroLvl_eiledorf_Dtor_StringC(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0075ED60 push 0xFFFFFFFF
    Push(c, 0x367868u);  // 0075ED62 push 0x367868
    c.eax = R32(c.fs_base);  // 0075ED67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0075ED6D push eax
    W32(c.fs_base, c.esp);  // 0075ED6E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0075ED75 push ecx
    Push(c, c.esi);  // 0075ED76 push esi
    c.esi = c.ecx;  // 0075ED77 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0075ED79 mov [esp+0x04], esi
    c.ecx = c.esi + 0xCu;  // 0075ED7D lea ecx, [esi+0x0C]
    W32(c.esp + 0x10u, 0x0u);  // 0075ED80 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0075ED8D);  // 0075ED88 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0075ED8D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0075ED91 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0075ED97 pop esi
    W32(c.fs_base, c.ecx);  // 0075ED98 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0075ED9F add esp, 0x10
    return Ret(c);  // 0075EDA2 ret
}

// AeThreadFunctor_EILEDORF_DeletingDtor_75EDB0 (0075EDB0): (ecx functor, flags; ret 4) its destructor (0x75ED30) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor (the same code as AeThreadFunctor_PROLOGUE_DeletingDtor, 0x0045BDC0, of PROLOGUE)
void AeThreadFunctor_EILEDORF_DeletingDtor_75EDB0(X86Context& c) {
    Push(c, c.esi);  // 0075EDB0 push esi
    c.esi = c.ecx;  // 0075EDB1 mov esi, ecx
    CallAt(c, 0x0075ED30, 0x0075EDB8);  // 0075EDB3 call 0x0075ED30
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0075EDBD jz 0x0075EDC9
        Push(c, c.esi);  // 0075EDBF push esi
        CallAt(c, R32(0x92292Cu), 0x0075EDC6);  // 0075EDC0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0075EDC6 add esp, 0x04
    }
    c.eax = c.esi;  // 0075EDC9 mov eax, esi
    c.esi = Pop(c);  // 0075EDCB pop esi
    return Ret(c, 0x4);  // 0075EDCC ret 0x04
}

// StaticHashMap_922048_CreateOrDestroy_EILEDORF (0075EDD0): (byte destroy) with destroy 0 and no map at [0x00922048] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x922040] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00922048] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922048_CreateOrDestroy_EILEDORF(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0075EDD0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0075EDD6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0075EDDA push 0xFFFFFFFF
    Push(c, 0x36788Bu);  // 0075EDDC push 0x36788B
    Push(c, c.eax);  // 0075EDE1 push eax
    c.eax = R32(0x922048u);  // 0075EDE2 mov eax, [0x00922048]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0075EDE9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0075EDF0 push esi
    if (ua == 0) {  // 0075EDF1 jnz 0x0075EE3E
        if ((c.ecx & 0xFF) != 0) goto loc_0075EE68;  // 0075EDF5 jnz 0x0075EE68
        Push(c, 0x4u);  // 0075EDF7 push 0x04
        Push(c, 0x28u);  // 0075EDF9 push 0x28
        CallAt(c, 0x002FB3D0, 0x0075EE00);  // 0075EDFB call 0x002FB3D0
        c.esi = c.eax;  // 0075EE00 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0075EE02 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0075EE05 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0075EE0B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0075EE13 jz 0x0075EE31
            c.eax = c.esp + 0x14u;  // 0075EE15 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0075EE19 push eax
            c.ecx = c.esp + 0x18u;  // 0075EE1A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0075EE1E push ecx
            c.ecx = c.esi;  // 0075EE1F mov ecx, esi
            CallAt(c, 0x00461FE0, 0x0075EE26);  // 0075EE21 call 0x00461FE0
            c.ecx = R32(0x922040u);  // 0075EE26 mov ecx, [0x00922040]
            c.eax = c.esi;  // 0075EE2C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0075EE2E inc ecx
            goto loc_0075EE5D;  // 0075EE2F jmp 0x0075EE5D
        }
        c.ecx = R32(0x922040u);  // 0075EE31 mov ecx, [0x00922040]
        c.esi = 0u;  // 0075EE37 xor esi, esi
        c.eax = c.esi;  // 0075EE39 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0075EE3B inc ecx
        goto loc_0075EE5D;  // 0075EE3C jmp 0x0075EE5D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0075EE68;  // 0075EE40 jz 0x0075EE68
    c.ecx = c.eax;  // 0075EE42 mov ecx, eax
    c.esi = c.eax;  // 0075EE44 mov esi, eax
    CallAt(c, 0x00461DB0, 0x0075EE4B);  // 0075EE46 call 0x00461DB0
    Push(c, c.esi);  // 0075EE4B push esi
    CallAt(c, 0x002F5E10, 0x0075EE51);  // 0075EE4C call 0x002F5E10
    c.ecx = R32(0x922040u);  // 0075EE51 mov ecx, [0x00922040]
    c.esp = c.esp + 0x4u;  // 0075EE57 add esp, 0x04
    c.eax = 0u;  // 0075EE5A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0075EE5C dec ecx
loc_0075EE5D:
    W32(0x922048u, c.eax);  // 0075EE5D mov [0x00922048], eax
    W32(0x922040u, c.ecx);  // 0075EE62 mov [0x00922040], ecx
loc_0075EE68:
    c.ecx = R32(c.esp + 0x4u);  // 0075EE68 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0075EE6C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0075EE73 pop esi
    c.esp = c.esp + 0xCu;  // 0075EE74 add esp, 0x0C
    return Ret(c);  // 0075EE77 ret
}

// StaticHashMap_92204C_CreateOrDestroy_EILEDORF (0075EE80): (byte destroy) with destroy 0 and no map at [0x0092204C] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x922040] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x0092204C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_92204C_CreateOrDestroy_EILEDORF(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0075EE80 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0075EE86 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0075EE8A push 0xFFFFFFFF
    Push(c, 0x36788Bu);  // 0075EE8C push 0x36788B
    Push(c, c.eax);  // 0075EE91 push eax
    c.eax = R32(0x92204Cu);  // 0075EE92 mov eax, [0x0092204C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0075EE99 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0075EEA0 push esi
    if (ua == 0) {  // 0075EEA1 jnz 0x0075EEEE
        if ((c.ecx & 0xFF) != 0) goto loc_0075EF18;  // 0075EEA5 jnz 0x0075EF18
        Push(c, 0x4u);  // 0075EEA7 push 0x04
        Push(c, 0x28u);  // 0075EEA9 push 0x28
        CallAt(c, 0x002FB3D0, 0x0075EEB0);  // 0075EEAB call 0x002FB3D0
        c.esi = c.eax;  // 0075EEB0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0075EEB2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0075EEB5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0075EEBB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0075EEC3 jz 0x0075EEE1
            c.eax = c.esp + 0x14u;  // 0075EEC5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0075EEC9 push eax
            c.ecx = c.esp + 0x18u;  // 0075EECA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0075EECE push ecx
            c.ecx = c.esi;  // 0075EECF mov ecx, esi
            CallAt(c, 0x00462060, 0x0075EED6);  // 0075EED1 call 0x00462060
            c.ecx = R32(0x922040u);  // 0075EED6 mov ecx, [0x00922040]
            c.eax = c.esi;  // 0075EEDC mov eax, esi
            c.ecx = c.ecx + 1u;  // 0075EEDE inc ecx
            goto loc_0075EF0D;  // 0075EEDF jmp 0x0075EF0D
        }
        c.ecx = R32(0x922040u);  // 0075EEE1 mov ecx, [0x00922040]
        c.esi = 0u;  // 0075EEE7 xor esi, esi
        c.eax = c.esi;  // 0075EEE9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0075EEEB inc ecx
        goto loc_0075EF0D;  // 0075EEEC jmp 0x0075EF0D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0075EF18;  // 0075EEF0 jz 0x0075EF18
    c.ecx = c.eax;  // 0075EEF2 mov ecx, eax
    c.esi = c.eax;  // 0075EEF4 mov esi, eax
    CallAt(c, 0x00461E20, 0x0075EEFB);  // 0075EEF6 call 0x00461E20
    Push(c, c.esi);  // 0075EEFB push esi
    CallAt(c, 0x002F5E10, 0x0075EF01);  // 0075EEFC call 0x002F5E10
    c.ecx = R32(0x922040u);  // 0075EF01 mov ecx, [0x00922040]
    c.esp = c.esp + 0x4u;  // 0075EF07 add esp, 0x04
    c.eax = 0u;  // 0075EF0A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0075EF0C dec ecx
loc_0075EF0D:
    W32(0x92204Cu, c.eax);  // 0075EF0D mov [0x0092204C], eax
    W32(0x922040u, c.ecx);  // 0075EF12 mov [0x00922040], ecx
loc_0075EF18:
    c.ecx = R32(c.esp + 0x4u);  // 0075EF18 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0075EF1C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0075EF23 pop esi
    c.esp = c.esp + 0xCu;  // 0075EF24 add esp, 0x0C
    return Ret(c);  // 0075EF27 ret
}

// StaticHashMap_922050_CreateOrDestroy_EILEDORF (0075EF30): (byte destroy) with destroy 0 and no map at [0x00922050] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x922040] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00922050] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922050_CreateOrDestroy_EILEDORF(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0075EF30 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0075EF36 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0075EF3A push 0xFFFFFFFF
    Push(c, 0x36788Bu);  // 0075EF3C push 0x36788B
    Push(c, c.eax);  // 0075EF41 push eax
    c.eax = R32(0x922050u);  // 0075EF42 mov eax, [0x00922050]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0075EF49 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0075EF50 push esi
    if (ua == 0) {  // 0075EF51 jnz 0x0075EF9E
        if ((c.ecx & 0xFF) != 0) goto loc_0075EFC8;  // 0075EF55 jnz 0x0075EFC8
        Push(c, 0x4u);  // 0075EF57 push 0x04
        Push(c, 0x28u);  // 0075EF59 push 0x28
        CallAt(c, 0x002FB3D0, 0x0075EF60);  // 0075EF5B call 0x002FB3D0
        c.esi = c.eax;  // 0075EF60 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0075EF62 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0075EF65 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0075EF6B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0075EF73 jz 0x0075EF91
            c.eax = c.esp + 0x14u;  // 0075EF75 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0075EF79 push eax
            c.ecx = c.esp + 0x18u;  // 0075EF7A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0075EF7E push ecx
            c.ecx = c.esi;  // 0075EF7F mov ecx, esi
            CallAt(c, 0x004620E0, 0x0075EF86);  // 0075EF81 call 0x004620E0
            c.ecx = R32(0x922040u);  // 0075EF86 mov ecx, [0x00922040]
            c.eax = c.esi;  // 0075EF8C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0075EF8E inc ecx
            goto loc_0075EFBD;  // 0075EF8F jmp 0x0075EFBD
        }
        c.ecx = R32(0x922040u);  // 0075EF91 mov ecx, [0x00922040]
        c.esi = 0u;  // 0075EF97 xor esi, esi
        c.eax = c.esi;  // 0075EF99 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0075EF9B inc ecx
        goto loc_0075EFBD;  // 0075EF9C jmp 0x0075EFBD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0075EFC8;  // 0075EFA0 jz 0x0075EFC8
    c.ecx = c.eax;  // 0075EFA2 mov ecx, eax
    c.esi = c.eax;  // 0075EFA4 mov esi, eax
    CallAt(c, 0x00461E90, 0x0075EFAB);  // 0075EFA6 call 0x00461E90
    Push(c, c.esi);  // 0075EFAB push esi
    CallAt(c, 0x002F5E10, 0x0075EFB1);  // 0075EFAC call 0x002F5E10
    c.ecx = R32(0x922040u);  // 0075EFB1 mov ecx, [0x00922040]
    c.esp = c.esp + 0x4u;  // 0075EFB7 add esp, 0x04
    c.eax = 0u;  // 0075EFBA xor eax, eax
    c.ecx = c.ecx - 1u;  // 0075EFBC dec ecx
loc_0075EFBD:
    W32(0x922050u, c.eax);  // 0075EFBD mov [0x00922050], eax
    W32(0x922040u, c.ecx);  // 0075EFC2 mov [0x00922040], ecx
loc_0075EFC8:
    c.ecx = R32(c.esp + 0x4u);  // 0075EFC8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0075EFCC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0075EFD3 pop esi
    c.esp = c.esp + 0xCu;  // 0075EFD4 add esp, 0x0C
    return Ret(c);  // 0075EFD7 ret
}

// StaticHashMap_922054_CreateOrDestroy_EILEDORF (0075EFE0): (byte destroy) with destroy 0 and no map at [0x00922054] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462160) and stored there, the live count [0x922040] raised; with destroy set and a map there: it is destroyed (0x461F00), freed (0x2F5E10), [0x00922054] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922054_CreateOrDestroy_EILEDORF(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0075EFE0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0075EFE6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0075EFEA push 0xFFFFFFFF
    Push(c, 0x36788Bu);  // 0075EFEC push 0x36788B
    Push(c, c.eax);  // 0075EFF1 push eax
    c.eax = R32(0x922054u);  // 0075EFF2 mov eax, [0x00922054]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0075EFF9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0075F000 push esi
    if (ua == 0) {  // 0075F001 jnz 0x0075F04E
        if ((c.ecx & 0xFF) != 0) goto loc_0075F078;  // 0075F005 jnz 0x0075F078
        Push(c, 0x4u);  // 0075F007 push 0x04
        Push(c, 0x28u);  // 0075F009 push 0x28
        CallAt(c, 0x002FB3D0, 0x0075F010);  // 0075F00B call 0x002FB3D0
        c.esi = c.eax;  // 0075F010 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0075F012 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0075F015 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0075F01B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0075F023 jz 0x0075F041
            c.eax = c.esp + 0x14u;  // 0075F025 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0075F029 push eax
            c.ecx = c.esp + 0x18u;  // 0075F02A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0075F02E push ecx
            c.ecx = c.esi;  // 0075F02F mov ecx, esi
            CallAt(c, 0x00462160, 0x0075F036);  // 0075F031 call 0x00462160
            c.ecx = R32(0x922040u);  // 0075F036 mov ecx, [0x00922040]
            c.eax = c.esi;  // 0075F03C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0075F03E inc ecx
            goto loc_0075F06D;  // 0075F03F jmp 0x0075F06D
        }
        c.ecx = R32(0x922040u);  // 0075F041 mov ecx, [0x00922040]
        c.esi = 0u;  // 0075F047 xor esi, esi
        c.eax = c.esi;  // 0075F049 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0075F04B inc ecx
        goto loc_0075F06D;  // 0075F04C jmp 0x0075F06D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0075F078;  // 0075F050 jz 0x0075F078
    c.ecx = c.eax;  // 0075F052 mov ecx, eax
    c.esi = c.eax;  // 0075F054 mov esi, eax
    CallAt(c, 0x00461F00, 0x0075F05B);  // 0075F056 call 0x00461F00
    Push(c, c.esi);  // 0075F05B push esi
    CallAt(c, 0x002F5E10, 0x0075F061);  // 0075F05C call 0x002F5E10
    c.ecx = R32(0x922040u);  // 0075F061 mov ecx, [0x00922040]
    c.esp = c.esp + 0x4u;  // 0075F067 add esp, 0x04
    c.eax = 0u;  // 0075F06A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0075F06C dec ecx
loc_0075F06D:
    W32(0x922054u, c.eax);  // 0075F06D mov [0x00922054], eax
    W32(0x922040u, c.ecx);  // 0075F072 mov [0x00922040], ecx
loc_0075F078:
    c.ecx = R32(c.esp + 0x4u);  // 0075F078 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0075F07C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0075F083 pop esi
    c.esp = c.esp + 0xCu;  // 0075F084 add esp, 0x0C
    return Ret(c);  // 0075F087 ret
}

// StaticHashMap_922058_CreateOrDestroy_EILEDORF (0075F090): (byte destroy) with destroy 0 and no map at [0x00922058] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x922040] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00922058] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922058_CreateOrDestroy_EILEDORF(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0075F090 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0075F096 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0075F09A push 0xFFFFFFFF
    Push(c, 0x36788Bu);  // 0075F09C push 0x36788B
    Push(c, c.eax);  // 0075F0A1 push eax
    c.eax = R32(0x922058u);  // 0075F0A2 mov eax, [0x00922058]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0075F0A9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0075F0B0 push esi
    if (ua == 0) {  // 0075F0B1 jnz 0x0075F0FE
        if ((c.ecx & 0xFF) != 0) goto loc_0075F128;  // 0075F0B5 jnz 0x0075F128
        Push(c, 0x4u);  // 0075F0B7 push 0x04
        Push(c, 0x28u);  // 0075F0B9 push 0x28
        CallAt(c, 0x002FB3D0, 0x0075F0C0);  // 0075F0BB call 0x002FB3D0
        c.esi = c.eax;  // 0075F0C0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0075F0C2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0075F0C5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0075F0CB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0075F0D3 jz 0x0075F0F1
            c.eax = c.esp + 0x14u;  // 0075F0D5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0075F0D9 push eax
            c.ecx = c.esp + 0x18u;  // 0075F0DA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0075F0DE push ecx
            c.ecx = c.esi;  // 0075F0DF mov ecx, esi
            CallAt(c, 0x00461FE0, 0x0075F0E6);  // 0075F0E1 call 0x00461FE0
            c.ecx = R32(0x922040u);  // 0075F0E6 mov ecx, [0x00922040]
            c.eax = c.esi;  // 0075F0EC mov eax, esi
            c.ecx = c.ecx + 1u;  // 0075F0EE inc ecx
            goto loc_0075F11D;  // 0075F0EF jmp 0x0075F11D
        }
        c.ecx = R32(0x922040u);  // 0075F0F1 mov ecx, [0x00922040]
        c.esi = 0u;  // 0075F0F7 xor esi, esi
        c.eax = c.esi;  // 0075F0F9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0075F0FB inc ecx
        goto loc_0075F11D;  // 0075F0FC jmp 0x0075F11D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0075F128;  // 0075F100 jz 0x0075F128
    c.ecx = c.eax;  // 0075F102 mov ecx, eax
    c.esi = c.eax;  // 0075F104 mov esi, eax
    CallAt(c, 0x00461DB0, 0x0075F10B);  // 0075F106 call 0x00461DB0
    Push(c, c.esi);  // 0075F10B push esi
    CallAt(c, 0x002F5E10, 0x0075F111);  // 0075F10C call 0x002F5E10
    c.ecx = R32(0x922040u);  // 0075F111 mov ecx, [0x00922040]
    c.esp = c.esp + 0x4u;  // 0075F117 add esp, 0x04
    c.eax = 0u;  // 0075F11A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0075F11C dec ecx
loc_0075F11D:
    W32(0x922058u, c.eax);  // 0075F11D mov [0x00922058], eax
    W32(0x922040u, c.ecx);  // 0075F122 mov [0x00922040], ecx
loc_0075F128:
    c.ecx = R32(c.esp + 0x4u);  // 0075F128 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0075F12C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0075F133 pop esi
    c.esp = c.esp + 0xCu;  // 0075F134 add esp, 0x0C
    return Ret(c);  // 0075F137 ret
}

// StaticHashMap_92205C_CreateOrDestroy_EILEDORF (0075F140): (byte destroy) with destroy 0 and no map at [0x0092205C] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x462060) and stored there, the live count [0x922040] raised; with destroy set and a map there: it is destroyed (0x461E20), freed (0x2F5E10), [0x0092205C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_92205C_CreateOrDestroy_EILEDORF(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0075F140 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0075F146 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0075F14A push 0xFFFFFFFF
    Push(c, 0x36788Bu);  // 0075F14C push 0x36788B
    Push(c, c.eax);  // 0075F151 push eax
    c.eax = R32(0x92205Cu);  // 0075F152 mov eax, [0x0092205C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0075F159 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0075F160 push esi
    if (ua == 0) {  // 0075F161 jnz 0x0075F1AE
        if ((c.ecx & 0xFF) != 0) goto loc_0075F1D8;  // 0075F165 jnz 0x0075F1D8
        Push(c, 0x4u);  // 0075F167 push 0x04
        Push(c, 0x28u);  // 0075F169 push 0x28
        CallAt(c, 0x002FB3D0, 0x0075F170);  // 0075F16B call 0x002FB3D0
        c.esi = c.eax;  // 0075F170 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0075F172 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0075F175 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0075F17B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0075F183 jz 0x0075F1A1
            c.eax = c.esp + 0x14u;  // 0075F185 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0075F189 push eax
            c.ecx = c.esp + 0x18u;  // 0075F18A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0075F18E push ecx
            c.ecx = c.esi;  // 0075F18F mov ecx, esi
            CallAt(c, 0x00462060, 0x0075F196);  // 0075F191 call 0x00462060
            c.ecx = R32(0x922040u);  // 0075F196 mov ecx, [0x00922040]
            c.eax = c.esi;  // 0075F19C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0075F19E inc ecx
            goto loc_0075F1CD;  // 0075F19F jmp 0x0075F1CD
        }
        c.ecx = R32(0x922040u);  // 0075F1A1 mov ecx, [0x00922040]
        c.esi = 0u;  // 0075F1A7 xor esi, esi
        c.eax = c.esi;  // 0075F1A9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0075F1AB inc ecx
        goto loc_0075F1CD;  // 0075F1AC jmp 0x0075F1CD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0075F1D8;  // 0075F1B0 jz 0x0075F1D8
    c.ecx = c.eax;  // 0075F1B2 mov ecx, eax
    c.esi = c.eax;  // 0075F1B4 mov esi, eax
    CallAt(c, 0x00461E20, 0x0075F1BB);  // 0075F1B6 call 0x00461E20
    Push(c, c.esi);  // 0075F1BB push esi
    CallAt(c, 0x002F5E10, 0x0075F1C1);  // 0075F1BC call 0x002F5E10
    c.ecx = R32(0x922040u);  // 0075F1C1 mov ecx, [0x00922040]
    c.esp = c.esp + 0x4u;  // 0075F1C7 add esp, 0x04
    c.eax = 0u;  // 0075F1CA xor eax, eax
    c.ecx = c.ecx - 1u;  // 0075F1CC dec ecx
loc_0075F1CD:
    W32(0x92205Cu, c.eax);  // 0075F1CD mov [0x0092205C], eax
    W32(0x922040u, c.ecx);  // 0075F1D2 mov [0x00922040], ecx
loc_0075F1D8:
    c.ecx = R32(c.esp + 0x4u);  // 0075F1D8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0075F1DC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0075F1E3 pop esi
    c.esp = c.esp + 0xCu;  // 0075F1E4 add esp, 0x0C
    return Ret(c);  // 0075F1E7 ret
}

// StaticHashMap_922060_CreateOrDestroy_EILEDORF (0075F1F0): (byte destroy) with destroy 0 and no map at [0x00922060] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4620E0) and stored there, the live count [0x922040] raised; with destroy set and a map there: it is destroyed (0x461E90), freed (0x2F5E10), [0x00922060] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922060_CreateOrDestroy_EILEDORF(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0075F1F0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0075F1F6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0075F1FA push 0xFFFFFFFF
    Push(c, 0x36788Bu);  // 0075F1FC push 0x36788B
    Push(c, c.eax);  // 0075F201 push eax
    c.eax = R32(0x922060u);  // 0075F202 mov eax, [0x00922060]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0075F209 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0075F210 push esi
    if (ua == 0) {  // 0075F211 jnz 0x0075F25E
        if ((c.ecx & 0xFF) != 0) goto loc_0075F288;  // 0075F215 jnz 0x0075F288
        Push(c, 0x4u);  // 0075F217 push 0x04
        Push(c, 0x28u);  // 0075F219 push 0x28
        CallAt(c, 0x002FB3D0, 0x0075F220);  // 0075F21B call 0x002FB3D0
        c.esi = c.eax;  // 0075F220 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0075F222 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0075F225 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0075F22B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0075F233 jz 0x0075F251
            c.eax = c.esp + 0x14u;  // 0075F235 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0075F239 push eax
            c.ecx = c.esp + 0x18u;  // 0075F23A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0075F23E push ecx
            c.ecx = c.esi;  // 0075F23F mov ecx, esi
            CallAt(c, 0x004620E0, 0x0075F246);  // 0075F241 call 0x004620E0
            c.ecx = R32(0x922040u);  // 0075F246 mov ecx, [0x00922040]
            c.eax = c.esi;  // 0075F24C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0075F24E inc ecx
            goto loc_0075F27D;  // 0075F24F jmp 0x0075F27D
        }
        c.ecx = R32(0x922040u);  // 0075F251 mov ecx, [0x00922040]
        c.esi = 0u;  // 0075F257 xor esi, esi
        c.eax = c.esi;  // 0075F259 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0075F25B inc ecx
        goto loc_0075F27D;  // 0075F25C jmp 0x0075F27D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0075F288;  // 0075F260 jz 0x0075F288
    c.ecx = c.eax;  // 0075F262 mov ecx, eax
    c.esi = c.eax;  // 0075F264 mov esi, eax
    CallAt(c, 0x00461E90, 0x0075F26B);  // 0075F266 call 0x00461E90
    Push(c, c.esi);  // 0075F26B push esi
    CallAt(c, 0x002F5E10, 0x0075F271);  // 0075F26C call 0x002F5E10
    c.ecx = R32(0x922040u);  // 0075F271 mov ecx, [0x00922040]
    c.esp = c.esp + 0x4u;  // 0075F277 add esp, 0x04
    c.eax = 0u;  // 0075F27A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0075F27C dec ecx
loc_0075F27D:
    W32(0x922060u, c.eax);  // 0075F27D mov [0x00922060], eax
    W32(0x922040u, c.ecx);  // 0075F282 mov [0x00922040], ecx
loc_0075F288:
    c.ecx = R32(c.esp + 0x4u);  // 0075F288 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0075F28C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0075F293 pop esi
    c.esp = c.esp + 0xCu;  // 0075F294 add esp, 0x0C
    return Ret(c);  // 0075F297 ret
}

// StaticHashMap_922064_CreateOrDestroy_EILEDORF (0075F2A0): (byte destroy) with destroy 0 and no map at [0x00922064] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x4621E0) and stored there, the live count [0x922040] raised; with destroy set and a map there: it is destroyed (0x461F70), freed (0x2F5E10), [0x00922064] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922064_CreateOrDestroy_EILEDORF(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0075F2A0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0075F2A6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0075F2AA push 0xFFFFFFFF
    Push(c, 0x36788Bu);  // 0075F2AC push 0x36788B
    Push(c, c.eax);  // 0075F2B1 push eax
    c.eax = R32(0x922064u);  // 0075F2B2 mov eax, [0x00922064]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0075F2B9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0075F2C0 push esi
    if (ua == 0) {  // 0075F2C1 jnz 0x0075F30E
        if ((c.ecx & 0xFF) != 0) goto loc_0075F338;  // 0075F2C5 jnz 0x0075F338
        Push(c, 0x4u);  // 0075F2C7 push 0x04
        Push(c, 0x28u);  // 0075F2C9 push 0x28
        CallAt(c, 0x002FB3D0, 0x0075F2D0);  // 0075F2CB call 0x002FB3D0
        c.esi = c.eax;  // 0075F2D0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0075F2D2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0075F2D5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0075F2DB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0075F2E3 jz 0x0075F301
            c.eax = c.esp + 0x14u;  // 0075F2E5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0075F2E9 push eax
            c.ecx = c.esp + 0x18u;  // 0075F2EA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0075F2EE push ecx
            c.ecx = c.esi;  // 0075F2EF mov ecx, esi
            CallAt(c, 0x004621E0, 0x0075F2F6);  // 0075F2F1 call 0x004621E0
            c.ecx = R32(0x922040u);  // 0075F2F6 mov ecx, [0x00922040]
            c.eax = c.esi;  // 0075F2FC mov eax, esi
            c.ecx = c.ecx + 1u;  // 0075F2FE inc ecx
            goto loc_0075F32D;  // 0075F2FF jmp 0x0075F32D
        }
        c.ecx = R32(0x922040u);  // 0075F301 mov ecx, [0x00922040]
        c.esi = 0u;  // 0075F307 xor esi, esi
        c.eax = c.esi;  // 0075F309 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0075F30B inc ecx
        goto loc_0075F32D;  // 0075F30C jmp 0x0075F32D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0075F338;  // 0075F310 jz 0x0075F338
    c.ecx = c.eax;  // 0075F312 mov ecx, eax
    c.esi = c.eax;  // 0075F314 mov esi, eax
    CallAt(c, 0x00461F70, 0x0075F31B);  // 0075F316 call 0x00461F70
    Push(c, c.esi);  // 0075F31B push esi
    CallAt(c, 0x002F5E10, 0x0075F321);  // 0075F31C call 0x002F5E10
    c.ecx = R32(0x922040u);  // 0075F321 mov ecx, [0x00922040]
    c.esp = c.esp + 0x4u;  // 0075F327 add esp, 0x04
    c.eax = 0u;  // 0075F32A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0075F32C dec ecx
loc_0075F32D:
    W32(0x922064u, c.eax);  // 0075F32D mov [0x00922064], eax
    W32(0x922040u, c.ecx);  // 0075F332 mov [0x00922040], ecx
loc_0075F338:
    c.ecx = R32(c.esp + 0x4u);  // 0075F338 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0075F33C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0075F343 pop esi
    c.esp = c.esp + 0xCu;  // 0075F344 add esp, 0x0C
    return Ret(c);  // 0075F347 ret
}

// StaticHashMap_00922048_SetString_EILEDORF (0075F350): (key0, key1, script string by value) the map at [0x922048] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x922040] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00922048_SetString_EILEDORF(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0075F350 push 0xFFFFFFFF
    Push(c, 0x3678B3u);  // 0075F352 push 0x3678B3
    c.eax = R32(c.fs_base);  // 0075F357 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0075F35D push eax
    W32(c.fs_base, c.esp);  // 0075F35E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0075F365 sub esp, 0x08
    Push(c, c.esi);  // 0075F368 push esi
    c.eax = R32(0x922048u);  // 0075F369 mov eax, [0x00922048]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 0075F370 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_0075F3C3;  // 0075F378 jnz 0x0075F3C3
    Push(c, 0x4u);  // 0075F37A push 0x04
    Push(c, 0x28u);  // 0075F37C push 0x28
    CallAt(c, 0x002FB3D0, 0x0075F383);  // 0075F37E call 0x002FB3D0
    c.esi = c.eax;  // 0075F383 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0075F385 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 0075F388 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0075F38E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 0075F393 jz 0x0075F3AA
        c.eax = c.esp + 0x7u;  // 0075F395 lea eax, [esp+0x07]
        Push(c, c.eax);  // 0075F399 push eax
        c.ecx = c.esp + 0xBu;  // 0075F39A lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 0075F39E push ecx
        c.ecx = c.esi;  // 0075F39F mov ecx, esi
        CallAt(c, 0x00461FE0, 0x0075F3A6);  // 0075F3A1 call 0x00461FE0
        c.eax = c.esi;  // 0075F3A6 mov eax, esi
        goto loc_0075F3AC;  // 0075F3A8 jmp 0x0075F3AC
    }
    c.eax = 0u;  // 0075F3AA xor eax, eax
loc_0075F3AC:
    c.ecx = R32(0x922040u);  // 0075F3AC mov ecx, [0x00922040]
    c.ecx = c.ecx + 1u;  // 0075F3B2 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0075F3B3 mov byte ptr [esp+0x14], 0x00
    W32(0x922048u, c.eax);  // 0075F3B8 mov [0x00922048], eax
    W32(0x922040u, c.ecx);  // 0075F3BD mov [0x00922040], ecx
loc_0075F3C3:
    Push(c, c.ecx);  // 0075F3C3 push ecx
    c.edx = c.esp + 0x28u;  // 0075F3C4 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 0075F3C8 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0075F3CA mov [esp+0x0C], esp
    Push(c, c.edx);  // 0075F3CE push edx
    c.esi = c.eax;  // 0075F3CF mov esi, eax
    CallAt(c, 0x0011D5E0, 0x0075F3D6);  // 0075F3D1 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 0075F3D6 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 0075F3DA mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0075F3DE push eax
    Push(c, c.ecx);  // 0075F3DF push ecx
    c.ecx = c.esi;  // 0075F3E0 mov ecx, esi
    CallAt(c, 0x00464A90, 0x0075F3E7);  // 0075F3E2 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 0075F3E7 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0075F3EB mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0075F3F8);  // 0075F3F3 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0075F3F8 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0075F3FC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0075F403 pop esi
    c.esp = c.esp + 0x14u;  // 0075F404 add esp, 0x14
    return Ret(c);  // 0075F407 ret
}

// StaticHashMap_00922048_Get_EILEDORF (0075F410): (out*, key0, key1) the map at [0x922048] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x922040] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00922048_Get_EILEDORF(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0075F410 push 0xFFFFFFFF
    Push(c, 0x3678CBu);  // 0075F412 push 0x3678CB
    c.eax = R32(c.fs_base);  // 0075F417 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0075F41D push eax
    W32(c.fs_base, c.esp);  // 0075F41E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0075F425 push ecx
    W32(c.esp, 0x0u);  // 0075F426 mov dword ptr [esp], 0x00
    c.ecx = R32(0x922048u);  // 0075F42D mov ecx, [0x00922048]
    ua = c.ecx;
    Push(c, c.esi);  // 0075F435 push esi
    if (ua != 0) goto loc_0075F486;  // 0075F436 jnz 0x0075F486
    Push(c, 0x4u);  // 0075F438 push 0x04
    Push(c, 0x28u);  // 0075F43A push 0x28
    CallAt(c, 0x002FB3D0, 0x0075F441);  // 0075F43C call 0x002FB3D0
    c.esi = c.eax;  // 0075F441 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0075F443 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0075F446 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 0075F44C mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0075F454 jz 0x0075F46B
        c.eax = c.esp + 0x18u;  // 0075F456 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0075F45A push eax
        c.ecx = c.esp + 0x1Cu;  // 0075F45B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0075F45F push ecx
        c.ecx = c.esi;  // 0075F460 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x0075F467);  // 0075F462 call 0x00461FE0
        c.ecx = c.esi;  // 0075F467 mov ecx, esi
        goto loc_0075F46D;  // 0075F469 jmp 0x0075F46D
    }
    c.ecx = 0u;  // 0075F46B xor ecx, ecx
loc_0075F46D:
    c.eax = R32(0x922040u);  // 0075F46D mov eax, [0x00922040]
    c.eax = c.eax + 1u;  // 0075F472 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0075F473 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x922048u, c.ecx);  // 0075F47B mov [0x00922048], ecx
    W32(0x922040u, c.eax);  // 0075F481 mov [0x00922040], eax
loc_0075F486:
    c.edx = R32(c.esp + 0x20u);  // 0075F486 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 0075F48A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 0075F48E mov esi, [esp+0x18]
    Push(c, c.edx);  // 0075F492 push edx
    Push(c, c.eax);  // 0075F493 push eax
    Push(c, c.esi);  // 0075F494 push esi
    CallAt(c, 0x0045E7B0, 0x0075F49A);  // 0075F495 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 0075F49A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0075F49E mov eax, esi
    c.esi = Pop(c);  // 0075F4A0 pop esi
    W32(c.fs_base, c.ecx);  // 0075F4A1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0075F4A8 add esp, 0x10
    return Ret(c);  // 0075F4AB ret
}

// BroLvl_eiledorf_VarsA_Set (0075F4B0): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x75EE80(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_eiledorf_VarsA_Set(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 0075F4B0 push 0x00
    CallAt(c, 0x0075EE80, 0x0075F4B7);  // 0075F4B2 call 0x0075EE80
    c.ecx = R32(c.esp + 0xCu);  // 0075F4B7 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0075F4BB mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0075F4BF mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 0075F4C3 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 0075F4C9 mov [esp+0x04], ecx
    if (ua != ub) {  // 0075F4CD jz 0x0075F4ED
        c.edx = c.esp + 0x8u;  // 0075F4CF lea edx, [esp+0x08]
        Push(c, c.edx);  // 0075F4D3 push edx
        c.ecx = c.esp + 0x8u;  // 0075F4D4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0075F4D8 push ecx
        c.ecx = c.eax;  // 0075F4D9 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x0075F4E0);  // 0075F4DB call 0x00463DD0
        c.ecx = c.eax;  // 0075F4E0 mov ecx, eax
        CallAt(c, 0x00460F80, 0x0075F4E7);  // 0075F4E2 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 0075F4E7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0075F4EB mov [eax], edx
    }
    return Ret(c);  // 0075F4ED ret
}

// BroLvl_eiledorf_VarsA_Get (0075F4F0): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x75EE80(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_eiledorf_VarsA_Get(X86Context& c) {
    Push(c, c.ecx);  // 0075F4F0 push ecx
    Push(c, 0x0u);  // 0075F4F1 push 0x00
    CallAt(c, 0x0075EE80, 0x0075F4F8);  // 0075F4F3 call 0x0075EE80
    c.ecx = R32(c.esp + 0x10u);  // 0075F4F8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0075F4FC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0075F500 add esp, 0x04
    Push(c, c.ecx);  // 0075F503 push ecx
    Push(c, c.edx);  // 0075F504 push edx
    c.ecx = c.esp + 0x8u;  // 0075F505 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0075F509 push ecx
    c.ecx = c.eax;  // 0075F50A mov ecx, eax
    CallAt(c, 0x0045E840, 0x0075F511);  // 0075F50C call 0x0045E840
    c.eax = R32(c.eax);  // 0075F511 mov eax, [eax]
    c.ecx = Pop(c);  // 0075F513 pop ecx
    return Ret(c);  // 0075F514 ret
}

// BroLvl_eiledorf_VarsB_SetFloat (0075F520): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x75EF30(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_eiledorf_VarsB_SetFloat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0075F520 push ecx
    Push(c, 0x0u);  // 0075F521 push 0x00
    CallAt(c, 0x0075EF30, 0x0075F528);  // 0075F523 call 0x0075EF30
    c.ecx = R32(c.esp + 0x10u);  // 0075F528 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0075F52C movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 0075F532 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 0075F536 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0075F53A add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 0075F540 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 0075F545 mov [esp+0x0C], ecx
    if (ua != ub) {  // 0075F549 jz 0x0075F568
        c.edx = c.esp + 0x10u;  // 0075F54B lea edx, [esp+0x10]
        Push(c, c.edx);  // 0075F54F push edx
        c.ecx = c.esp + 0x10u;  // 0075F550 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0075F554 push ecx
        c.ecx = c.eax;  // 0075F555 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x0075F55C);  // 0075F557 call 0x00463EA0
        c.ecx = c.eax;  // 0075F55C mov ecx, eax
        CallAt(c, 0x00460FD0, 0x0075F563);  // 0075F55E call 0x00460FD0
        c.edx = R32(c.esp);  // 0075F563 mov edx, [esp]
        W32(c.eax, c.edx);  // 0075F566 mov [eax], edx
    }
    c.ecx = Pop(c);  // 0075F568 pop ecx
    return Ret(c);  // 0075F569 ret
}

// BroLvl_eiledorf_VarsB_GetFloat (0075F570): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x75EF30(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_eiledorf_VarsB_GetFloat(X86Context& c) {
    Push(c, c.ecx);  // 0075F570 push ecx
    Push(c, 0x0u);  // 0075F571 push 0x00
    CallAt(c, 0x0075EF30, 0x0075F578);  // 0075F573 call 0x0075EF30
    c.ecx = R32(c.esp + 0x10u);  // 0075F578 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0075F57C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0075F580 add esp, 0x04
    Push(c, c.ecx);  // 0075F583 push ecx
    Push(c, c.edx);  // 0075F584 push edx
    c.ecx = c.esp + 0x8u;  // 0075F585 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0075F589 push ecx
    c.ecx = c.eax;  // 0075F58A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x0075F591);  // 0075F58C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 0075F591 fld [eax]
    c.ecx = Pop(c);  // 0075F593 pop ecx
    return Ret(c);  // 0075F594 ret
}

// BroLvl_eiledorf_VarsA_Set_75F5A0 (0075F5A0): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x75EFE0(0) (HashMap_Index_PROLOGUE_3, then 0x461030) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_eiledorf_VarsA_Set_75F5A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 0075F5A0 push 0x00
    CallAt(c, 0x0075EFE0, 0x0075F5A7);  // 0075F5A2 call 0x0075EFE0
    c.ecx = R32(c.esp + 0xCu);  // 0075F5A7 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0075F5AB mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0075F5AF mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 0075F5B3 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 0075F5B9 mov [esp+0x04], ecx
    if (ua != ub) {  // 0075F5BD jz 0x0075F5DD
        c.edx = c.esp + 0x8u;  // 0075F5BF lea edx, [esp+0x08]
        Push(c, c.edx);  // 0075F5C3 push edx
        c.ecx = c.esp + 0x8u;  // 0075F5C4 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0075F5C8 push ecx
        c.ecx = c.eax;  // 0075F5C9 mov ecx, eax
        CallAt(c, 0x00463F70, 0x0075F5D0);  // 0075F5CB call 0x00463F70
        c.ecx = c.eax;  // 0075F5D0 mov ecx, eax
        CallAt(c, 0x00461030, 0x0075F5D7);  // 0075F5D2 call 0x00461030
        c.edx = R32(c.esp + 0xCu);  // 0075F5D7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0075F5DB mov [eax], edx
    }
    return Ret(c);  // 0075F5DD ret
}

// BroLvl_eiledorf_VarsC_Get (0075F5E0): level variable accessor +0x30: (result, key, default) 0x45E910 (result, key, default) on the map of 0x75EFE0(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_eiledorf_VarsC_Get(X86Context& c) {
    Push(c, c.esi);  // 0075F5E0 push esi
    Push(c, 0x0u);  // 0075F5E1 push 0x00
    CallAt(c, 0x0075EFE0, 0x0075F5E8);  // 0075F5E3 call 0x0075EFE0
    c.ecx = R32(c.esp + 0x14u);  // 0075F5E8 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0075F5EC mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 0075F5F0 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0075F5F4 add esp, 0x04
    Push(c, c.ecx);  // 0075F5F7 push ecx
    Push(c, c.edx);  // 0075F5F8 push edx
    Push(c, c.esi);  // 0075F5F9 push esi
    c.ecx = c.eax;  // 0075F5FA mov ecx, eax
    CallAt(c, 0x0045E910, 0x0075F601);  // 0075F5FC call 0x0045E910
    c.eax = c.esi;  // 0075F601 mov eax, esi
    c.esi = Pop(c);  // 0075F603 pop esi
    return Ret(c);  // 0075F604 ret
}

// StaticHashMap_00922058_SetString_EILEDORF (0075F610): (key0, key1, script string by value) the map at [0x922058] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x922040] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640) (the same code as StaticHashMap_00921CD4_SetString, 0x00464D00, of PROLOGUE)
void StaticHashMap_00922058_SetString_EILEDORF(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0075F610 push 0xFFFFFFFF
    Push(c, 0x3678B3u);  // 0075F612 push 0x3678B3
    c.eax = R32(c.fs_base);  // 0075F617 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0075F61D push eax
    W32(c.fs_base, c.esp);  // 0075F61E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0075F625 sub esp, 0x08
    Push(c, c.esi);  // 0075F628 push esi
    c.eax = R32(0x922058u);  // 0075F629 mov eax, [0x00922058]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 0075F630 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_0075F683;  // 0075F638 jnz 0x0075F683
    Push(c, 0x4u);  // 0075F63A push 0x04
    Push(c, 0x28u);  // 0075F63C push 0x28
    CallAt(c, 0x002FB3D0, 0x0075F643);  // 0075F63E call 0x002FB3D0
    c.esi = c.eax;  // 0075F643 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0075F645 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 0075F648 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0075F64E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 0075F653 jz 0x0075F66A
        c.eax = c.esp + 0x7u;  // 0075F655 lea eax, [esp+0x07]
        Push(c, c.eax);  // 0075F659 push eax
        c.ecx = c.esp + 0xBu;  // 0075F65A lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 0075F65E push ecx
        c.ecx = c.esi;  // 0075F65F mov ecx, esi
        CallAt(c, 0x00461FE0, 0x0075F666);  // 0075F661 call 0x00461FE0
        c.eax = c.esi;  // 0075F666 mov eax, esi
        goto loc_0075F66C;  // 0075F668 jmp 0x0075F66C
    }
    c.eax = 0u;  // 0075F66A xor eax, eax
loc_0075F66C:
    c.ecx = R32(0x922040u);  // 0075F66C mov ecx, [0x00922040]
    c.ecx = c.ecx + 1u;  // 0075F672 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0075F673 mov byte ptr [esp+0x14], 0x00
    W32(0x922058u, c.eax);  // 0075F678 mov [0x00922058], eax
    W32(0x922040u, c.ecx);  // 0075F67D mov [0x00922040], ecx
loc_0075F683:
    Push(c, c.ecx);  // 0075F683 push ecx
    c.edx = c.esp + 0x28u;  // 0075F684 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 0075F688 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0075F68A mov [esp+0x0C], esp
    Push(c, c.edx);  // 0075F68E push edx
    c.esi = c.eax;  // 0075F68F mov esi, eax
    CallAt(c, 0x0011D5E0, 0x0075F696);  // 0075F691 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 0075F696 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 0075F69A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0075F69E push eax
    Push(c, c.ecx);  // 0075F69F push ecx
    c.ecx = c.esi;  // 0075F6A0 mov ecx, esi
    CallAt(c, 0x00464A90, 0x0075F6A7);  // 0075F6A2 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 0075F6A7 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0075F6AB mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0075F6B8);  // 0075F6B3 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0075F6B8 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0075F6BC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0075F6C3 pop esi
    c.esp = c.esp + 0x14u;  // 0075F6C4 add esp, 0x14
    return Ret(c);  // 0075F6C7 ret
}

// StaticHashMap_00922058_Get_EILEDORF (0075F6D0): (out*, key0, key1) the map at [0x922058] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x922040] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out (the same code as StaticHashMap_00921CD4_Get, 0x00464DC0, of PROLOGUE)
void StaticHashMap_00922058_Get_EILEDORF(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0075F6D0 push 0xFFFFFFFF
    Push(c, 0x3678CBu);  // 0075F6D2 push 0x3678CB
    c.eax = R32(c.fs_base);  // 0075F6D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0075F6DD push eax
    W32(c.fs_base, c.esp);  // 0075F6DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0075F6E5 push ecx
    W32(c.esp, 0x0u);  // 0075F6E6 mov dword ptr [esp], 0x00
    c.ecx = R32(0x922058u);  // 0075F6ED mov ecx, [0x00922058]
    ua = c.ecx;
    Push(c, c.esi);  // 0075F6F5 push esi
    if (ua != 0) goto loc_0075F746;  // 0075F6F6 jnz 0x0075F746
    Push(c, 0x4u);  // 0075F6F8 push 0x04
    Push(c, 0x28u);  // 0075F6FA push 0x28
    CallAt(c, 0x002FB3D0, 0x0075F701);  // 0075F6FC call 0x002FB3D0
    c.esi = c.eax;  // 0075F701 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0075F703 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0075F706 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 0075F70C mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0075F714 jz 0x0075F72B
        c.eax = c.esp + 0x18u;  // 0075F716 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0075F71A push eax
        c.ecx = c.esp + 0x1Cu;  // 0075F71B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0075F71F push ecx
        c.ecx = c.esi;  // 0075F720 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x0075F727);  // 0075F722 call 0x00461FE0
        c.ecx = c.esi;  // 0075F727 mov ecx, esi
        goto loc_0075F72D;  // 0075F729 jmp 0x0075F72D
    }
    c.ecx = 0u;  // 0075F72B xor ecx, ecx
loc_0075F72D:
    c.eax = R32(0x922040u);  // 0075F72D mov eax, [0x00922040]
    c.eax = c.eax + 1u;  // 0075F732 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0075F733 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x922058u, c.ecx);  // 0075F73B mov [0x00922058], ecx
    W32(0x922040u, c.eax);  // 0075F741 mov [0x00922040], eax
loc_0075F746:
    c.edx = R32(c.esp + 0x20u);  // 0075F746 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 0075F74A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 0075F74E mov esi, [esp+0x18]
    Push(c, c.edx);  // 0075F752 push edx
    Push(c, c.eax);  // 0075F753 push eax
    Push(c, c.esi);  // 0075F754 push esi
    CallAt(c, 0x0045E7B0, 0x0075F75A);  // 0075F755 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 0075F75A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0075F75E mov eax, esi
    c.esi = Pop(c);  // 0075F760 pop esi
    W32(c.fs_base, c.ecx);  // 0075F761 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0075F768 add esp, 0x10
    return Ret(c);  // 0075F76B ret
}

// BroLvl_eiledorf_VarsA_Set_75F770 (0075F770): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x75F140(0) (HashMap_Index_PROLOGUE_3, then HashMap_Index_PROLOGUE_14) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_eiledorf_VarsA_Set_75F770(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 0075F770 push 0x00
    CallAt(c, 0x0075F140, 0x0075F777);  // 0075F772 call 0x0075F140
    c.ecx = R32(c.esp + 0xCu);  // 0075F777 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0075F77B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0075F77F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 0075F783 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 0075F789 mov [esp+0x04], ecx
    if (ua != ub) {  // 0075F78D jz 0x0075F7AD
        c.edx = c.esp + 0x8u;  // 0075F78F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0075F793 push edx
        c.ecx = c.esp + 0x8u;  // 0075F794 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0075F798 push ecx
        c.ecx = c.eax;  // 0075F799 mov ecx, eax
        CallAt(c, 0x00463DD0, 0x0075F7A0);  // 0075F79B call 0x00463DD0
        c.ecx = c.eax;  // 0075F7A0 mov ecx, eax
        CallAt(c, 0x00460F80, 0x0075F7A7);  // 0075F7A2 call 0x00460F80
        c.edx = R32(c.esp + 0xCu);  // 0075F7A7 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0075F7AB mov [eax], edx
    }
    return Ret(c);  // 0075F7AD ret
}

// BroLvl_eiledorf_VarsA_Get_75F7B0 (0075F7B0): level variable accessor +0x20: (key, default) the word 0x45E840 finds for key in the map of 0x75F140(0) (the same code as BroLvl_prologue_VarsA_Get, 0x00464EA0, of PROLOGUE)
void BroLvl_eiledorf_VarsA_Get_75F7B0(X86Context& c) {
    Push(c, c.ecx);  // 0075F7B0 push ecx
    Push(c, 0x0u);  // 0075F7B1 push 0x00
    CallAt(c, 0x0075F140, 0x0075F7B8);  // 0075F7B3 call 0x0075F140
    c.ecx = R32(c.esp + 0x10u);  // 0075F7B8 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0075F7BC mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0075F7C0 add esp, 0x04
    Push(c, c.ecx);  // 0075F7C3 push ecx
    Push(c, c.edx);  // 0075F7C4 push edx
    c.ecx = c.esp + 0x8u;  // 0075F7C5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0075F7C9 push ecx
    c.ecx = c.eax;  // 0075F7CA mov ecx, eax
    CallAt(c, 0x0045E840, 0x0075F7D1);  // 0075F7CC call 0x0045E840
    c.eax = R32(c.eax);  // 0075F7D1 mov eax, [eax]
    c.ecx = Pop(c);  // 0075F7D3 pop ecx
    return Ret(c);  // 0075F7D4 ret
}

// BroLvl_eiledorf_VarsB_SetFloat_75F7E0 (0075F7E0): level variable accessor +0x24: (key, f) when key is not -1, the slot for key in the map of 0x75F1F0(0) (HashMap_Index_PROLOGUE_4, then 0x460FD0) set to f (the same code as BroLvl_prologue_VarsB_SetFloat, 0x00464ED0, of PROLOGUE)
void BroLvl_eiledorf_VarsB_SetFloat_75F7E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0075F7E0 push ecx
    Push(c, 0x0u);  // 0075F7E1 push 0x00
    CallAt(c, 0x0075F1F0, 0x0075F7E8);  // 0075F7E3 call 0x0075F1F0
    c.ecx = R32(c.esp + 0x10u);  // 0075F7E8 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0075F7EC movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x14u, c.ecx);  // 0075F7F2 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0xCu);  // 0075F7F6 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0075F7FA add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp, c.xmm[0].u[0]);  // 0075F800 movss [esp], xmm0
    W32(c.esp + 0xCu, c.ecx);  // 0075F805 mov [esp+0x0C], ecx
    if (ua != ub) {  // 0075F809 jz 0x0075F828
        c.edx = c.esp + 0x10u;  // 0075F80B lea edx, [esp+0x10]
        Push(c, c.edx);  // 0075F80F push edx
        c.ecx = c.esp + 0x10u;  // 0075F810 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0075F814 push ecx
        c.ecx = c.eax;  // 0075F815 mov ecx, eax
        CallAt(c, 0x00463EA0, 0x0075F81C);  // 0075F817 call 0x00463EA0
        c.ecx = c.eax;  // 0075F81C mov ecx, eax
        CallAt(c, 0x00460FD0, 0x0075F823);  // 0075F81E call 0x00460FD0
        c.edx = R32(c.esp);  // 0075F823 mov edx, [esp]
        W32(c.eax, c.edx);  // 0075F826 mov [eax], edx
    }
    c.ecx = Pop(c);  // 0075F828 pop ecx
    return Ret(c);  // 0075F829 ret
}

// BroLvl_eiledorf_VarsB_GetFloat_75F830 (0075F830): level variable accessor +0x28: (key, default) the float 0x45E8A0 finds for key in the map of 0x75F1F0(0), on the x87 stack (the same code as BroLvl_prologue_VarsB_GetFloat, 0x00464F20, of PROLOGUE)
void BroLvl_eiledorf_VarsB_GetFloat_75F830(X86Context& c) {
    Push(c, c.ecx);  // 0075F830 push ecx
    Push(c, 0x0u);  // 0075F831 push 0x00
    CallAt(c, 0x0075F1F0, 0x0075F838);  // 0075F833 call 0x0075F1F0
    c.ecx = R32(c.esp + 0x10u);  // 0075F838 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0075F83C mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0075F840 add esp, 0x04
    Push(c, c.ecx);  // 0075F843 push ecx
    Push(c, c.edx);  // 0075F844 push edx
    c.ecx = c.esp + 0x8u;  // 0075F845 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0075F849 push ecx
    c.ecx = c.eax;  // 0075F84A mov ecx, eax
    CallAt(c, 0x0045E8A0, 0x0075F851);  // 0075F84C call 0x0045E8A0
    x87_push(c, double(F(c.eax)));  // 0075F851 fld [eax]
    c.ecx = Pop(c);  // 0075F853 pop ecx
    return Ret(c);  // 0075F854 ret
}

// BroLvl_eiledorf_VarsA_Set_75F860 (0075F860): level variable accessor +0x1C: (key, value) when key is not -1, the slot for key in the map of 0x75F2A0(0) (HashMap_Index_PROLOGUE_3, then 0x461080) set to value (the same code as BroLvl_prologue_VarsA_Set, 0x00464E60, of PROLOGUE)
void BroLvl_eiledorf_VarsA_Set_75F860(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 0075F860 push 0x00
    CallAt(c, 0x0075F2A0, 0x0075F867);  // 0075F862 call 0x0075F2A0
    c.ecx = R32(c.esp + 0xCu);  // 0075F867 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0075F86B mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0075F86F mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 0075F873 add esp, 0x04
    ua = c.ecx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);  // 0075F879 mov [esp+0x04], ecx
    if (ua != ub) {  // 0075F87D jz 0x0075F89D
        c.edx = c.esp + 0x8u;  // 0075F87F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0075F883 push edx
        c.ecx = c.esp + 0x8u;  // 0075F884 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0075F888 push ecx
        c.ecx = c.eax;  // 0075F889 mov ecx, eax
        CallAt(c, 0x00464040, 0x0075F890);  // 0075F88B call 0x00464040
        c.ecx = c.eax;  // 0075F890 mov ecx, eax
        CallAt(c, 0x00461080, 0x0075F897);  // 0075F892 call 0x00461080
        c.edx = R32(c.esp + 0xCu);  // 0075F897 mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 0075F89B mov [eax], edx
    }
    return Ret(c);  // 0075F89D ret
}

// BroLvl_eiledorf_VarsC_Get_75F8A0 (0075F8A0): level variable accessor +0x30: (result, key, default) 0x45E970 (result, key, default) on the map of 0x75F2A0(0); returns result (the same code as BroLvl_prologue_VarsC_Get, 0x00464F90, of PROLOGUE)
void BroLvl_eiledorf_VarsC_Get_75F8A0(X86Context& c) {
    Push(c, c.esi);  // 0075F8A0 push esi
    Push(c, 0x0u);  // 0075F8A1 push 0x00
    CallAt(c, 0x0075F2A0, 0x0075F8A8);  // 0075F8A3 call 0x0075F2A0
    c.ecx = R32(c.esp + 0x14u);  // 0075F8A8 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0075F8AC mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 0075F8B0 mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0075F8B4 add esp, 0x04
    Push(c, c.ecx);  // 0075F8B7 push ecx
    Push(c, c.edx);  // 0075F8B8 push edx
    Push(c, c.esi);  // 0075F8B9 push esi
    c.ecx = c.eax;  // 0075F8BA mov ecx, eax
    CallAt(c, 0x0045E970, 0x0075F8C1);  // 0075F8BC call 0x0045E970
    c.eax = c.esi;  // 0075F8C1 mov eax, esi
    c.esi = Pop(c);  // 0075F8C3 pop esi
    return Ret(c);  // 0075F8C4 ret
}

// StaticHashMap_922068_CreateOrDestroy_EILEDORF (0075F8D0): (byte destroy) with destroy 0 and no map at [0x00922068] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x922040] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00922068] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922068_CreateOrDestroy_EILEDORF(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0075F8D0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0075F8D6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0075F8DA push 0xFFFFFFFF
    Push(c, 0x36788Bu);  // 0075F8DC push 0x36788B
    Push(c, c.eax);  // 0075F8E1 push eax
    c.eax = R32(0x922068u);  // 0075F8E2 mov eax, [0x00922068]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0075F8E9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0075F8F0 push esi
    if (ua == 0) {  // 0075F8F1 jnz 0x0075F93E
        if ((c.ecx & 0xFF) != 0) goto loc_0075F968;  // 0075F8F5 jnz 0x0075F968
        Push(c, 0x4u);  // 0075F8F7 push 0x04
        Push(c, 0x28u);  // 0075F8F9 push 0x28
        CallAt(c, 0x002FB3D0, 0x0075F900);  // 0075F8FB call 0x002FB3D0
        c.esi = c.eax;  // 0075F900 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0075F902 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0075F905 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0075F90B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0075F913 jz 0x0075F931
            c.eax = c.esp + 0x14u;  // 0075F915 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0075F919 push eax
            c.ecx = c.esp + 0x18u;  // 0075F91A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0075F91E push ecx
            c.ecx = c.esi;  // 0075F91F mov ecx, esi
            CallAt(c, 0x00463100, 0x0075F926);  // 0075F921 call 0x00463100
            c.ecx = R32(0x922040u);  // 0075F926 mov ecx, [0x00922040]
            c.eax = c.esi;  // 0075F92C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0075F92E inc ecx
            goto loc_0075F95D;  // 0075F92F jmp 0x0075F95D
        }
        c.ecx = R32(0x922040u);  // 0075F931 mov ecx, [0x00922040]
        c.esi = 0u;  // 0075F937 xor esi, esi
        c.eax = c.esi;  // 0075F939 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0075F93B inc ecx
        goto loc_0075F95D;  // 0075F93C jmp 0x0075F95D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0075F968;  // 0075F940 jz 0x0075F968
    c.ecx = c.eax;  // 0075F942 mov ecx, eax
    c.esi = c.eax;  // 0075F944 mov esi, eax
    CallAt(c, 0x00462490, 0x0075F94B);  // 0075F946 call 0x00462490
    Push(c, c.esi);  // 0075F94B push esi
    CallAt(c, 0x002F5E10, 0x0075F951);  // 0075F94C call 0x002F5E10
    c.ecx = R32(0x922040u);  // 0075F951 mov ecx, [0x00922040]
    c.esp = c.esp + 0x4u;  // 0075F957 add esp, 0x04
    c.eax = 0u;  // 0075F95A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0075F95C dec ecx
loc_0075F95D:
    W32(0x922068u, c.eax);  // 0075F95D mov [0x00922068], eax
    W32(0x922040u, c.ecx);  // 0075F962 mov [0x00922040], ecx
loc_0075F968:
    c.ecx = R32(c.esp + 0x4u);  // 0075F968 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0075F96C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0075F973 pop esi
    c.esp = c.esp + 0xCu;  // 0075F974 add esp, 0x0C
    return Ret(c);  // 0075F977 ret
}

// StaticHashMap_92206C_CreateOrDestroy_EILEDORF (0075F980): (byte destroy) with destroy 0 and no map at [0x0092206C] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x922040] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x0092206C] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_92206C_CreateOrDestroy_EILEDORF(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0075F980 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0075F986 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0075F98A push 0xFFFFFFFF
    Push(c, 0x36788Bu);  // 0075F98C push 0x36788B
    Push(c, c.eax);  // 0075F991 push eax
    c.eax = R32(0x92206Cu);  // 0075F992 mov eax, [0x0092206C]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0075F999 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0075F9A0 push esi
    if (ua == 0) {  // 0075F9A1 jnz 0x0075F9EE
        if ((c.ecx & 0xFF) != 0) goto loc_0075FA18;  // 0075F9A5 jnz 0x0075FA18
        Push(c, 0x4u);  // 0075F9A7 push 0x04
        Push(c, 0x28u);  // 0075F9A9 push 0x28
        CallAt(c, 0x002FB3D0, 0x0075F9B0);  // 0075F9AB call 0x002FB3D0
        c.esi = c.eax;  // 0075F9B0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0075F9B2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0075F9B5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0075F9BB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0075F9C3 jz 0x0075F9E1
            c.eax = c.esp + 0x14u;  // 0075F9C5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0075F9C9 push eax
            c.ecx = c.esp + 0x18u;  // 0075F9CA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0075F9CE push ecx
            c.ecx = c.esi;  // 0075F9CF mov ecx, esi
            CallAt(c, 0x00463180, 0x0075F9D6);  // 0075F9D1 call 0x00463180
            c.ecx = R32(0x922040u);  // 0075F9D6 mov ecx, [0x00922040]
            c.eax = c.esi;  // 0075F9DC mov eax, esi
            c.ecx = c.ecx + 1u;  // 0075F9DE inc ecx
            goto loc_0075FA0D;  // 0075F9DF jmp 0x0075FA0D
        }
        c.ecx = R32(0x922040u);  // 0075F9E1 mov ecx, [0x00922040]
        c.esi = 0u;  // 0075F9E7 xor esi, esi
        c.eax = c.esi;  // 0075F9E9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0075F9EB inc ecx
        goto loc_0075FA0D;  // 0075F9EC jmp 0x0075FA0D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0075FA18;  // 0075F9F0 jz 0x0075FA18
    c.ecx = c.eax;  // 0075F9F2 mov ecx, eax
    c.esi = c.eax;  // 0075F9F4 mov esi, eax
    CallAt(c, 0x00462500, 0x0075F9FB);  // 0075F9F6 call 0x00462500
    Push(c, c.esi);  // 0075F9FB push esi
    CallAt(c, 0x002F5E10, 0x0075FA01);  // 0075F9FC call 0x002F5E10
    c.ecx = R32(0x922040u);  // 0075FA01 mov ecx, [0x00922040]
    c.esp = c.esp + 0x4u;  // 0075FA07 add esp, 0x04
    c.eax = 0u;  // 0075FA0A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0075FA0C dec ecx
loc_0075FA0D:
    W32(0x92206Cu, c.eax);  // 0075FA0D mov [0x0092206C], eax
    W32(0x922040u, c.ecx);  // 0075FA12 mov [0x00922040], ecx
loc_0075FA18:
    c.ecx = R32(c.esp + 0x4u);  // 0075FA18 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0075FA1C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0075FA23 pop esi
    c.esp = c.esp + 0xCu;  // 0075FA24 add esp, 0x0C
    return Ret(c);  // 0075FA27 ret
}

// StaticHashMap_922070_CreateOrDestroy_EILEDORF (0075FA30): (byte destroy) with destroy 0 and no map at [0x00922070] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463100) and stored there, the live count [0x922040] raised; with destroy set and a map there: it is destroyed (0x462490), freed (0x2F5E10), [0x00922070] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922070_CreateOrDestroy_EILEDORF(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0075FA30 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0075FA36 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0075FA3A push 0xFFFFFFFF
    Push(c, 0x36788Bu);  // 0075FA3C push 0x36788B
    Push(c, c.eax);  // 0075FA41 push eax
    c.eax = R32(0x922070u);  // 0075FA42 mov eax, [0x00922070]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0075FA49 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0075FA50 push esi
    if (ua == 0) {  // 0075FA51 jnz 0x0075FA9E
        if ((c.ecx & 0xFF) != 0) goto loc_0075FAC8;  // 0075FA55 jnz 0x0075FAC8
        Push(c, 0x4u);  // 0075FA57 push 0x04
        Push(c, 0x28u);  // 0075FA59 push 0x28
        CallAt(c, 0x002FB3D0, 0x0075FA60);  // 0075FA5B call 0x002FB3D0
        c.esi = c.eax;  // 0075FA60 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0075FA62 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0075FA65 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0075FA6B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0075FA73 jz 0x0075FA91
            c.eax = c.esp + 0x14u;  // 0075FA75 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0075FA79 push eax
            c.ecx = c.esp + 0x18u;  // 0075FA7A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0075FA7E push ecx
            c.ecx = c.esi;  // 0075FA7F mov ecx, esi
            CallAt(c, 0x00463100, 0x0075FA86);  // 0075FA81 call 0x00463100
            c.ecx = R32(0x922040u);  // 0075FA86 mov ecx, [0x00922040]
            c.eax = c.esi;  // 0075FA8C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0075FA8E inc ecx
            goto loc_0075FABD;  // 0075FA8F jmp 0x0075FABD
        }
        c.ecx = R32(0x922040u);  // 0075FA91 mov ecx, [0x00922040]
        c.esi = 0u;  // 0075FA97 xor esi, esi
        c.eax = c.esi;  // 0075FA99 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0075FA9B inc ecx
        goto loc_0075FABD;  // 0075FA9C jmp 0x0075FABD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0075FAC8;  // 0075FAA0 jz 0x0075FAC8
    c.ecx = c.eax;  // 0075FAA2 mov ecx, eax
    c.esi = c.eax;  // 0075FAA4 mov esi, eax
    CallAt(c, 0x00462490, 0x0075FAAB);  // 0075FAA6 call 0x00462490
    Push(c, c.esi);  // 0075FAAB push esi
    CallAt(c, 0x002F5E10, 0x0075FAB1);  // 0075FAAC call 0x002F5E10
    c.ecx = R32(0x922040u);  // 0075FAB1 mov ecx, [0x00922040]
    c.esp = c.esp + 0x4u;  // 0075FAB7 add esp, 0x04
    c.eax = 0u;  // 0075FABA xor eax, eax
    c.ecx = c.ecx - 1u;  // 0075FABC dec ecx
loc_0075FABD:
    W32(0x922070u, c.eax);  // 0075FABD mov [0x00922070], eax
    W32(0x922040u, c.ecx);  // 0075FAC2 mov [0x00922040], ecx
loc_0075FAC8:
    c.ecx = R32(c.esp + 0x4u);  // 0075FAC8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0075FACC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0075FAD3 pop esi
    c.esp = c.esp + 0xCu;  // 0075FAD4 add esp, 0x0C
    return Ret(c);  // 0075FAD7 ret
}

// StaticHashMap_922074_CreateOrDestroy_EILEDORF (0075FAE0): (byte destroy) with destroy 0 and no map at [0x00922074] yet: a 0x28-byte map allocated (0x2FB3D0), built (0x463180) and stored there, the live count [0x922040] raised; with destroy set and a map there: it is destroyed (0x462500), freed (0x2F5E10), [0x00922074] cleared and the count lowered; otherwise nothing (the same code as StaticHashMap_921CD4_CreateOrDestroy, 0x00464490, of PROLOGUE)
void StaticHashMap_922074_CreateOrDestroy_EILEDORF(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0075FAE0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0075FAE6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0075FAEA push 0xFFFFFFFF
    Push(c, 0x36788Bu);  // 0075FAEC push 0x36788B
    Push(c, c.eax);  // 0075FAF1 push eax
    c.eax = R32(0x922074u);  // 0075FAF2 mov eax, [0x00922074]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0075FAF9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0075FB00 push esi
    if (ua == 0) {  // 0075FB01 jnz 0x0075FB4E
        if ((c.ecx & 0xFF) != 0) goto loc_0075FB78;  // 0075FB05 jnz 0x0075FB78
        Push(c, 0x4u);  // 0075FB07 push 0x04
        Push(c, 0x28u);  // 0075FB09 push 0x28
        CallAt(c, 0x002FB3D0, 0x0075FB10);  // 0075FB0B call 0x002FB3D0
        c.esi = c.eax;  // 0075FB10 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0075FB12 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 0075FB15 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0075FB1B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 0075FB23 jz 0x0075FB41
            c.eax = c.esp + 0x14u;  // 0075FB25 lea eax, [esp+0x14]
            Push(c, c.eax);  // 0075FB29 push eax
            c.ecx = c.esp + 0x18u;  // 0075FB2A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0075FB2E push ecx
            c.ecx = c.esi;  // 0075FB2F mov ecx, esi
            CallAt(c, 0x00463180, 0x0075FB36);  // 0075FB31 call 0x00463180
            c.ecx = R32(0x922040u);  // 0075FB36 mov ecx, [0x00922040]
            c.eax = c.esi;  // 0075FB3C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0075FB3E inc ecx
            goto loc_0075FB6D;  // 0075FB3F jmp 0x0075FB6D
        }
        c.ecx = R32(0x922040u);  // 0075FB41 mov ecx, [0x00922040]
        c.esi = 0u;  // 0075FB47 xor esi, esi
        c.eax = c.esi;  // 0075FB49 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0075FB4B inc ecx
        goto loc_0075FB6D;  // 0075FB4C jmp 0x0075FB6D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_0075FB78;  // 0075FB50 jz 0x0075FB78
    c.ecx = c.eax;  // 0075FB52 mov ecx, eax
    c.esi = c.eax;  // 0075FB54 mov esi, eax
    CallAt(c, 0x00462500, 0x0075FB5B);  // 0075FB56 call 0x00462500
    Push(c, c.esi);  // 0075FB5B push esi
    CallAt(c, 0x002F5E10, 0x0075FB61);  // 0075FB5C call 0x002F5E10
    c.ecx = R32(0x922040u);  // 0075FB61 mov ecx, [0x00922040]
    c.esp = c.esp + 0x4u;  // 0075FB67 add esp, 0x04
    c.eax = 0u;  // 0075FB6A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0075FB6C dec ecx
loc_0075FB6D:
    W32(0x922074u, c.eax);  // 0075FB6D mov [0x00922074], eax
    W32(0x922040u, c.ecx);  // 0075FB72 mov [0x00922040], ecx
loc_0075FB78:
    c.ecx = R32(c.esp + 0x4u);  // 0075FB78 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0075FB7C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0075FB83 pop esi
    c.esp = c.esp + 0xCu;  // 0075FB84 add esp, 0x0C
    return Ret(c);  // 0075FB87 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0073D4C0) { decomp::BroLvl_eiledorf_LevelApi_Empty74(ctx); }
DECOMP_FUNC(0073D4D0) { decomp::BroLvl_eiledorf_LevelApi_Empty74_73D4D0(ctx); }
DECOMP_FUNC(0073D4E0) { decomp::BroLvl_eiledorf_LevelApi_BothTrue(ctx); }
DECOMP_FUNC(0073D580) { decomp::BroLvl_eiledorf_Nop_73D580(ctx); }
DECOMP_FUNC(0073D590) { decomp::BroLvl_eiledorf_Nop_73D590(ctx); }
DECOMP_FUNC(0073D5A0) { decomp::BroLvl_eiledorf_Nop_73D5A0(ctx); }
DECOMP_FUNC(00743A30) { decomp::BroLvl_eiledorf_StartThreads7406C0(ctx); }
DECOMP_FUNC(00743A90) { decomp::BroLvl_eiledorf_StartThreads740850(ctx); }
DECOMP_FUNC(00743B70) { decomp::BroLvl_eiledorf_StartThreads7410C0(ctx); }
DECOMP_FUNC(0075E550) { decomp::BroLvl_eiledorf_SetVarAccessors(ctx); }
DECOMP_FUNC(0075E5D0) { decomp::BroLvl_eiledorf_Shutdown(ctx); }
DECOMP_FUNC(0075EBD0) { decomp::AeThreadFunctor4_ent_str_f_f_EILEDORF_Ctor(ctx); }
DECOMP_FUNC(0075EC40) { decomp::AeThreadFunctor4_ent_str_f_f_Invoke_EILEDORF(ctx); }
DECOMP_FUNC(0075EC80) { decomp::AeThreadFunctor3_ent_i_f_Invoke_EILEDORF(ctx); }
DECOMP_FUNC(0075ECA0) { decomp::Scr_StartThread_ent_str_f_f_EILEDORF(ctx); }
DECOMP_FUNC(0075ED30) { decomp::BroLvl_eiledorf_SetVtable7F48D4(ctx); }
DECOMP_FUNC(0075ED40) { decomp::AeThreadFunctor_EILEDORF_DeletingDtor(ctx); }
DECOMP_FUNC(0075ED60) { decomp::BroLvl_eiledorf_Dtor_StringC(ctx); }
DECOMP_FUNC(0075EDB0) { decomp::AeThreadFunctor_EILEDORF_DeletingDtor_75EDB0(ctx); }
DECOMP_FUNC(0075EDD0) { decomp::StaticHashMap_922048_CreateOrDestroy_EILEDORF(ctx); }
DECOMP_FUNC(0075EE80) { decomp::StaticHashMap_92204C_CreateOrDestroy_EILEDORF(ctx); }
DECOMP_FUNC(0075EF30) { decomp::StaticHashMap_922050_CreateOrDestroy_EILEDORF(ctx); }
DECOMP_FUNC(0075EFE0) { decomp::StaticHashMap_922054_CreateOrDestroy_EILEDORF(ctx); }
DECOMP_FUNC(0075F090) { decomp::StaticHashMap_922058_CreateOrDestroy_EILEDORF(ctx); }
DECOMP_FUNC(0075F140) { decomp::StaticHashMap_92205C_CreateOrDestroy_EILEDORF(ctx); }
DECOMP_FUNC(0075F1F0) { decomp::StaticHashMap_922060_CreateOrDestroy_EILEDORF(ctx); }
DECOMP_FUNC(0075F2A0) { decomp::StaticHashMap_922064_CreateOrDestroy_EILEDORF(ctx); }
DECOMP_FUNC(0075F350) { decomp::StaticHashMap_00922048_SetString_EILEDORF(ctx); }
DECOMP_FUNC(0075F410) { decomp::StaticHashMap_00922048_Get_EILEDORF(ctx); }
DECOMP_FUNC(0075F4B0) { decomp::BroLvl_eiledorf_VarsA_Set(ctx); }
DECOMP_FUNC(0075F4F0) { decomp::BroLvl_eiledorf_VarsA_Get(ctx); }
DECOMP_FUNC(0075F520) { decomp::BroLvl_eiledorf_VarsB_SetFloat(ctx); }
DECOMP_FUNC(0075F570) { decomp::BroLvl_eiledorf_VarsB_GetFloat(ctx); }
DECOMP_FUNC(0075F5A0) { decomp::BroLvl_eiledorf_VarsA_Set_75F5A0(ctx); }
DECOMP_FUNC(0075F5E0) { decomp::BroLvl_eiledorf_VarsC_Get(ctx); }
DECOMP_FUNC(0075F610) { decomp::StaticHashMap_00922058_SetString_EILEDORF(ctx); }
DECOMP_FUNC(0075F6D0) { decomp::StaticHashMap_00922058_Get_EILEDORF(ctx); }
DECOMP_FUNC(0075F770) { decomp::BroLvl_eiledorf_VarsA_Set_75F770(ctx); }
DECOMP_FUNC(0075F7B0) { decomp::BroLvl_eiledorf_VarsA_Get_75F7B0(ctx); }
DECOMP_FUNC(0075F7E0) { decomp::BroLvl_eiledorf_VarsB_SetFloat_75F7E0(ctx); }
DECOMP_FUNC(0075F830) { decomp::BroLvl_eiledorf_VarsB_GetFloat_75F830(ctx); }
DECOMP_FUNC(0075F860) { decomp::BroLvl_eiledorf_VarsA_Set_75F860(ctx); }
DECOMP_FUNC(0075F8A0) { decomp::BroLvl_eiledorf_VarsC_Get_75F8A0(ctx); }
DECOMP_FUNC(0075F8D0) { decomp::StaticHashMap_922068_CreateOrDestroy_EILEDORF(ctx); }
DECOMP_FUNC(0075F980) { decomp::StaticHashMap_92206C_CreateOrDestroy_EILEDORF(ctx); }
DECOMP_FUNC(0075FA30) { decomp::StaticHashMap_922070_CreateOrDestroy_EILEDORF(ctx); }
DECOMP_FUNC(0075FAE0) { decomp::StaticHashMap_922074_CreateOrDestroy_EILEDORF(ctx); }
