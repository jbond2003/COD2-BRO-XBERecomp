// script / LIBEATOR mission section, agent 1 round 72: libeator level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_liberator_WaitFramesLoop_567060 (00567060): a piece of FUN_00566c80 (+0x3E0); calls Scr_WaitFrames; a loop
void BroLvl_liberator_WaitFramesLoop_567060(X86Context& c) {
    Push(c, c.esi);  // 00567060 push esi
    c.esi = 0x64u;  // 00567061 mov esi, 0x64
loc_00567066:
    Push(c, 0x0u);  // 00567066 push 0x00
    CallAt(c, 0x0011E540, 0x0056706D);  // 00567068 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0056706D add esp, 0x04
    c.esi = c.esi - 1u;  // 00567070 dec esi
    if (c.esi != 0) goto loc_00567066;  // 00567071 jnz 0x00567066
    c.esi = Pop(c);  // 00567073 pop esi
    return Ret(c);  // 00567074 ret
}

// BroLvl_liberator_WaitFramesLoop_5670B0 (005670B0): a piece of FUN_00566c80 (+0x430); calls Scr_WaitFrames; a loop
void BroLvl_liberator_WaitFramesLoop_5670B0(X86Context& c) {
    Push(c, c.esi);  // 005670B0 push esi
    c.esi = 0x3E8u;  // 005670B1 mov esi, 0x3E8
loc_005670B6:
    Push(c, 0x0u);  // 005670B6 push 0x00
    CallAt(c, 0x0011E540, 0x005670BD);  // 005670B8 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005670BD add esp, 0x04
    c.esi = c.esi - 1u;  // 005670C0 dec esi
    if (c.esi != 0) goto loc_005670B6;  // 005670C1 jnz 0x005670B6
    c.esi = Pop(c);  // 005670C3 pop esi
    return Ret(c);  // 005670C4 ret
}

// BroLvl_liberator_WaitFramesLoop_5670D0 (005670D0): a piece of FUN_00566c80 (+0x450); calls Scr_WaitFrames; a loop
void BroLvl_liberator_WaitFramesLoop_5670D0(X86Context& c) {
    Push(c, c.esi);  // 005670D0 push esi
    c.esi = 0x28u;  // 005670D1 mov esi, 0x28
loc_005670D6:
    Push(c, 0x0u);  // 005670D6 push 0x00
    CallAt(c, 0x0011E540, 0x005670DD);  // 005670D8 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005670DD add esp, 0x04
    c.esi = c.esi - 1u;  // 005670E0 dec esi
    if (c.esi != 0) goto loc_005670D6;  // 005670E1 jnz 0x005670D6
    c.esi = Pop(c);  // 005670E3 pop esi
    return Ret(c);  // 005670E4 ret
}

// BroLvl_liberator_WaitExactLoop_567100 (00567100): a piece of FUN_00566c80 (+0x480); calls Scr_WaitExact; a loop; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitExactLoop_567100(X86Context& c) {
loc_00567100:
    Push(c, 0x3A83126Fu);  // 00567100 push 0x3A83126F
    CallAt(c, 0x0011E4B0, 0x0056710A);  // 00567105 call 0x0011E4B0
    c.esp = c.esp + 0x4u;  // 0056710A add esp, 0x04
    goto loc_00567100;  // 0056710D jmp 0x00567100
}

// BroLvl_liberator_Wait_569710 (00569710): a piece of FUN_00569550 (+0x1C0); calls Scr_Wait; the script interface's 0x922364; no return of its own (runs on or jumps on)
void BroLvl_liberator_Wait_569710(X86Context& c) {
    Push(c, 0x4BB78307u);  // 00569710 push 0x4BB78307
    CallAt(c, R32(0x922364u), 0x0056971B);  // 00569715 call [0x00922364]
    Push(c, 0x40800000u);  // 0056971B push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00569725);  // 00569720 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00569725 add esp, 0x08
    W32(c.esp + 0x4u, 0x76F060DBu);  // 00569728 mov dword ptr [esp+0x04], 0x76F060DB
    return Jump(c, R32(0x922364u));  // 00569730 jmp [0x00922364]
}

// BroLvl_liberator_Wait_5699A0 (005699A0): a piece of FUN_00569550 (+0x450); calls Scr_Wait; the script interface's 0x922364; no return of its own (runs on or jumps on)
void BroLvl_liberator_Wait_5699A0(X86Context& c) {
    Push(c, 0x2BF17A04u);  // 005699A0 push 0x2BF17A04
    CallAt(c, R32(0x922364u), 0x005699AB);  // 005699A5 call [0x00922364]
    Push(c, 0x40800000u);  // 005699AB push 0x40800000
    CallAt(c, 0x0011E4F0, 0x005699B5);  // 005699B0 call 0x0011E4F0
    Push(c, 0x2BF17A06u);  // 005699B5 push 0x2BF17A06
    CallAt(c, R32(0x922364u), 0x005699C0);  // 005699BA call [0x00922364]
    Push(c, 0x40800000u);  // 005699C0 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x005699CA);  // 005699C5 call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 005699CA add esp, 0x10
    W32(c.esp + 0x4u, 0x2BF17A07u);  // 005699CD mov dword ptr [esp+0x04], 0x2BF17A07
    return Jump(c, R32(0x922364u));  // 005699D5 jmp [0x00922364]
}

// BroLvl_liberator_Wait_56A260 (0056A260): a piece of FUN_00569e40 (+0x420); calls Scr_Wait; the script interface's 0x9221F4
void BroLvl_liberator_Wait_56A260(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0056A260 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0056A264 push eax
    CallAt(c, 0x0011E4F0, 0x0056A26A);  // 0056A265 call 0x0011E4F0
    c.ecx = R32(c.esp + 0xCu);  // 0056A26A mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0056A26E push ecx
    CallAt(c, R32(0x9221F4u), 0x0056A275);  // 0056A26F call [0x009221F4]
    c.esp = c.esp + 0x8u;  // 0056A275 add esp, 0x08
    return Ret(c);  // 0056A278 ret
}

// BroLvl_liberator_WaitFramesLoop_56E34D (0056E34D): a piece of FUN_0056e2a0 (+0xAD); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitFramesLoop_56E34D(X86Context& c) {
    c.ecx = c.ecx;  // 0056E34D lea ecx, [ecx]
loc_0056E350:
    Push(c, 0x0u);  // 0056E350 push 0x00
    CallAt(c, 0x0011E540, 0x0056E357);  // 0056E352 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0056E357 add esp, 0x04
    goto loc_0056E350;  // 0056E35A jmp 0x0056E350
}

// BroLvl_liberator_BomberDamageZones_RunOn_597C00 (00597C00): a piece of BroLvl_liberator_BomberDamageZones (+0x2000); calls BroLvl_liberator_PlayDialogArray
void BroLvl_liberator_BomberDamageZones_RunOn_597C00(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 00597C00 mov edx, [esp+0x04]
    Push(c, c.ecx);  // 00597C04 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00597C05 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00597C09 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00597C0B mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x10u);  // 00597C0E mov eax, [esp+0x10]
    Push(c, c.eax);  // 00597C12 push eax
    Push(c, c.ecx);  // 00597C13 push ecx
    Push(c, c.ecx);  // 00597C14 push ecx
    c.eax = c.esp;  // 00597C15 mov eax, esp
    W32(c.eax, c.edx);  // 00597C17 mov [eax], edx
    CallAt(c, 0x00593690, 0x00597C1E);  // 00597C19 call 0x00593690
    c.esp = c.esp + 0x10u;  // 00597C1E add esp, 0x10
    return Ret(c);  // 00597C21 ret
}

// BroLvl_libeator_WaitFramesLoop_5670A0 (005670A0): a piece of FUN_0041a270 (+0x70); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_WaitFramesLoop_41A2E0, 0x0041A2E0, of PROLOGUE)
void BroLvl_libeator_WaitFramesLoop_5670A0(X86Context& c) {
loc_005670A0:
    Push(c, 0x0u);  // 005670A0 push 0x00
    CallAt(c, 0x0011E540, 0x005670A7);  // 005670A2 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005670A7 add esp, 0x04
    goto loc_005670A0;  // 005670AA jmp 0x005670A0
}

// BroLvl_libeator_WaitFramesLoop_5670F0 (005670F0): a piece of FUN_0041a270 (+0x70); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_WaitFramesLoop_41A2E0, 0x0041A2E0, of PROLOGUE)
void BroLvl_libeator_WaitFramesLoop_5670F0(X86Context& c) {
loc_005670F0:
    Push(c, 0x0u);  // 005670F0 push 0x00
    CallAt(c, 0x0011E4F0, 0x005670F7);  // 005670F2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005670F7 add esp, 0x04
    goto loc_005670F0;  // 005670FA jmp 0x005670F0
}

// BroLvl_libeator_WaitFramesLoop_5674F0 (005674F0): a piece of FUN_0041a270 (+0x70); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_WaitFramesLoop_41A2E0, 0x0041A2E0, of PROLOGUE)
void BroLvl_libeator_WaitFramesLoop_5674F0(X86Context& c) {
loc_005674F0:
    Push(c, 0x0u);  // 005674F0 push 0x00
    CallAt(c, 0x0011E540, 0x005674F7);  // 005674F2 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005674F7 add esp, 0x04
    goto loc_005674F0;  // 005674FA jmp 0x005674F0
}

// BroLvl_libeator_WaitFramesLoop_567500 (00567500): a piece of FUN_0041a270 (+0x70); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_WaitFramesLoop_41A2E0, 0x0041A2E0, of PROLOGUE)
void BroLvl_libeator_WaitFramesLoop_567500(X86Context& c) {
loc_00567500:
    Push(c, 0x0u);  // 00567500 push 0x00
    CallAt(c, 0x0011E540, 0x00567507);  // 00567502 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00567507 add esp, 0x04
    goto loc_00567500;  // 0056750A jmp 0x00567500
}

// BroLvl_libeator_WaitFramesLoop_568D70 (00568D70): a piece of FUN_0041a270 (+0x70); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_WaitFramesLoop_41A2E0, 0x0041A2E0, of PROLOGUE)
void BroLvl_libeator_WaitFramesLoop_568D70(X86Context& c) {
loc_00568D70:
    Push(c, 0x0u);  // 00568D70 push 0x00
    CallAt(c, 0x0011E540, 0x00568D77);  // 00568D72 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00568D77 add esp, 0x04
    goto loc_00568D70;  // 00568D7A jmp 0x00568D70
}

// BroLvl_libeator_WaitFramesLoop_568D80 (00568D80): a piece of FUN_0041a270 (+0x70); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_WaitFramesLoop_41A2E0, 0x0041A2E0, of PROLOGUE)
void BroLvl_libeator_WaitFramesLoop_568D80(X86Context& c) {
loc_00568D80:
    Push(c, 0x0u);  // 00568D80 push 0x00
    CallAt(c, 0x0011E540, 0x00568D87);  // 00568D82 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00568D87 add esp, 0x04
    goto loc_00568D80;  // 00568D8A jmp 0x00568D80
}

// BroLvl_libeator_WaitFramesLoop_568E50 (00568E50): a piece of FUN_0041a270 (+0x70); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_WaitFramesLoop_41A2E0, 0x0041A2E0, of PROLOGUE)
void BroLvl_libeator_WaitFramesLoop_568E50(X86Context& c) {
loc_00568E50:
    Push(c, 0x0u);  // 00568E50 push 0x00
    CallAt(c, 0x0011E540, 0x00568E57);  // 00568E52 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00568E57 add esp, 0x04
    goto loc_00568E50;  // 00568E5A jmp 0x00568E50
}

// BroLvl_libeator_WaitFramesLoop_569990 (00569990): a piece of FUN_0041a270 (+0x70); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_WaitFramesLoop_41A2E0, 0x0041A2E0, of PROLOGUE)
void BroLvl_libeator_WaitFramesLoop_569990(X86Context& c) {
loc_00569990:
    Push(c, 0x0u);  // 00569990 push 0x00
    CallAt(c, 0x0011E540, 0x00569997);  // 00569992 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00569997 add esp, 0x04
    goto loc_00569990;  // 0056999A jmp 0x00569990
}

// BroLvl_kasserine_pass_Wait_569060_LIBEATOR (00569060): a piece of FUN_004ed830 (+0x20); calls Scr_Wait; the script interface's 0x922540; no return of its own (runs on or jumps on) (the same code as BroLvl_kasserine_pass_Wait_4ED850, 0x004ED850, of KASSPASS)
void BroLvl_kasserine_pass_Wait_569060_LIBEATOR(X86Context& c) {
    Push(c, 0x3F800000u);  // 00569060 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0056906A);  // 00569065 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0056906A add esp, 0x04
    return Jump(c, R32(0x922540u));  // 0056906D jmp [0x00922540]
}

// BroLvl_kasserine_pass_Wait_569CC0_LIBEATOR (00569CC0): a piece of FUN_004ed830 (+0x20); calls Scr_Wait; the script interface's 0x922540; no return of its own (runs on or jumps on) (the same code as BroLvl_kasserine_pass_Wait_4ED850, 0x004ED850, of KASSPASS)
void BroLvl_kasserine_pass_Wait_569CC0_LIBEATOR(X86Context& c) {
    Push(c, 0x3F800000u);  // 00569CC0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00569CCA);  // 00569CC5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00569CCA add esp, 0x04
    return Jump(c, R32(0x922540u));  // 00569CCD jmp [0x00922540]
}

// BroLvl_liberator_WaitExactLoop_56E4F0_LIBEATOR (0056E4F0): a piece of FUN_00566c80 (+0x480); calls Scr_WaitExact; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_liberator_WaitExactLoop_567100, 0x00567100, of LIBEATOR)
void BroLvl_liberator_WaitExactLoop_56E4F0_LIBEATOR(X86Context& c) {
loc_0056E4F0:
    Push(c, 0x3F800000u);  // 0056E4F0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0056E4FA);  // 0056E4F5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0056E4FA add esp, 0x04
    goto loc_0056E4F0;  // 0056E4FD jmp 0x0056E4F0
}

// BroLvl_libeator_HandleSkipto_WaitTill_567180 (00567180): a piece of BroLvl_tunisia_HandleSkipto (+0x110); calls Scr_WaitTill; the script interface's 0x9221F4 (the same code as BroLvl_tunisia_HandleSkipto_WaitTill_4B4760, 0x004B4760, of TUNISIA)
void BroLvl_libeator_HandleSkipto_WaitTill_567180(X86Context& c) {
    c.eax = 0xE6F61FF2u;  // 00567180 mov eax, 0xE6F61FF2
    Push(c, c.eax);  // 00567185 push eax
    Push(c, c.ecx);  // 00567186 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00567187 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0056718B mov eax, esp
    W32(c.eax, c.ecx);  // 0056718D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00567194);  // 0056718F call 0x0011E570
    c.edx = R32(c.esp + 0x10u);  // 00567194 mov edx, [esp+0x10]
    Push(c, c.edx);  // 00567198 push edx
    CallAt(c, R32(0x9221F4u), 0x0056719F);  // 00567199 call [0x009221F4]
    c.esp = c.esp + 0xCu;  // 0056719F add esp, 0x0C
    return Ret(c);  // 005671A2 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00567060) { decomp::BroLvl_liberator_WaitFramesLoop_567060(ctx); }
DECOMP_FUNC(005670B0) { decomp::BroLvl_liberator_WaitFramesLoop_5670B0(ctx); }
DECOMP_FUNC(005670D0) { decomp::BroLvl_liberator_WaitFramesLoop_5670D0(ctx); }
DECOMP_FUNC(00567100) { decomp::BroLvl_liberator_WaitExactLoop_567100(ctx); }
DECOMP_FUNC(00569710) { decomp::BroLvl_liberator_Wait_569710(ctx); }
DECOMP_FUNC(005699A0) { decomp::BroLvl_liberator_Wait_5699A0(ctx); }
DECOMP_FUNC(0056A260) { decomp::BroLvl_liberator_Wait_56A260(ctx); }
DECOMP_FUNC(0056E34D) { decomp::BroLvl_liberator_WaitFramesLoop_56E34D(ctx); }
DECOMP_FUNC(00597C00) { decomp::BroLvl_liberator_BomberDamageZones_RunOn_597C00(ctx); }
DECOMP_FUNC(005670A0) { decomp::BroLvl_libeator_WaitFramesLoop_5670A0(ctx); }
DECOMP_FUNC(005670F0) { decomp::BroLvl_libeator_WaitFramesLoop_5670F0(ctx); }
DECOMP_FUNC(005674F0) { decomp::BroLvl_libeator_WaitFramesLoop_5674F0(ctx); }
DECOMP_FUNC(00567500) { decomp::BroLvl_libeator_WaitFramesLoop_567500(ctx); }
DECOMP_FUNC(00568D70) { decomp::BroLvl_libeator_WaitFramesLoop_568D70(ctx); }
DECOMP_FUNC(00568D80) { decomp::BroLvl_libeator_WaitFramesLoop_568D80(ctx); }
DECOMP_FUNC(00568E50) { decomp::BroLvl_libeator_WaitFramesLoop_568E50(ctx); }
DECOMP_FUNC(00569990) { decomp::BroLvl_libeator_WaitFramesLoop_569990(ctx); }
DECOMP_FUNC(00569060) { decomp::BroLvl_kasserine_pass_Wait_569060_LIBEATOR(ctx); }
DECOMP_FUNC(00569CC0) { decomp::BroLvl_kasserine_pass_Wait_569CC0_LIBEATOR(ctx); }
DECOMP_FUNC(0056E4F0) { decomp::BroLvl_liberator_WaitExactLoop_56E4F0_LIBEATOR(ctx); }
DECOMP_FUNC(00567180) { decomp::BroLvl_libeator_HandleSkipto_WaitTill_567180(ctx); }
