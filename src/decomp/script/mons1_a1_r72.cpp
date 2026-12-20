// script / MONS1 mission section, agent 1 round 72: mons1 level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_mons1_WaitFramesLoop_6D4ED0 (006D4ED0): a piece of FUN_006d49d0 (+0x500); calls Scr_WaitFrames; the script interface's 0x922188; a loop; no return of its own (runs on or jumps on)
void BroLvl_mons1_WaitFramesLoop_6D4ED0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006D4ED0 mov eax, [esp+0x04]
    Push(c, 0xC7C2EFDu);  // 006D4ED4 push 0xC7C2EFD
    Push(c, c.eax);  // 006D4ED9 push eax
    CallAt(c, R32(0x922188u), 0x006D4EE0);  // 006D4EDA call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006D4EE0 add esp, 0x08
loc_006D4EE3:
    Push(c, 0x0u);  // 006D4EE3 push 0x00
    CallAt(c, 0x0011E540, 0x006D4EEA);  // 006D4EE5 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 006D4EEA add esp, 0x04
    goto loc_006D4EE3;  // 006D4EED jmp 0x006D4EE3
}

// BroLvl_mons1_WaitTill_6D6720 (006D6720): a piece of FUN_006d66e0 (+0x40); calls Scr_WaitTill
void BroLvl_mons1_WaitTill_6D6720(X86Context& c) {
    c.eax = 0x32304Cu;  // 006D6720 mov eax, 0x32304C
    Push(c, c.eax);  // 006D6725 push eax
    Push(c, c.ecx);  // 006D6726 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 006D6727 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 006D672B mov eax, esp
    W32(c.eax, c.ecx);  // 006D672D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D6734);  // 006D672F call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006D6734 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA1Cu);  // 006D6739 mov ecx, [eax+0xA1C]
    c.esp = c.esp + 0x8u;  // 006D673F add esp, 0x08
    c.ecx = c.ecx + 1u;  // 006D6742 inc ecx
    W32(c.eax + 0xA1Cu, c.ecx);  // 006D6743 mov [eax+0xA1C], ecx
    return Ret(c);  // 006D6749 ret
}

// BroLvl_mons1_CheckpointRailWeapons_WaitLoop_6D6A10 (006D6A10): a piece of BroLvl_mons1_CheckpointRailWeapons (+0x1D0); calls Scr_Wait; a loop
void BroLvl_mons1_CheckpointRailWeapons_WaitLoop_6D6A10(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 006D6A10 mov eax, [esp+0x08]
    Push(c, c.esi);  // 006D6A14 push esi
    W32(c.esp + 0xCu, c.eax);  // 006D6A15 mov [esp+0x0C], eax
    c.esi = uint32_t(sse_cvtt(F(c.esp + 0xCu)));  // 006D6A19 cvttss2si esi, [esp+0x0C]
    if (int32_t(c.esi) <= 0) goto loc_006D6A33;  // 006D6A21 jle 0x006D6A33
loc_006D6A23:
    Push(c, 0x3F800000u);  // 006D6A23 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006D6A2D);  // 006D6A28 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006D6A2D add esp, 0x04
    c.esi = c.esi - 1u;  // 006D6A30 dec esi
    if (c.esi != 0) goto loc_006D6A23;  // 006D6A31 jnz 0x006D6A23
loc_006D6A33:
    c.esi = Pop(c);  // 006D6A33 pop esi
    return Ret(c);  // 006D6A34 ret
}

// BroLvl_mons1_Wait_6DA1F0 (006DA1F0): a piece of FUN_006da190 (+0x60); calls Scr_Wait; the script interface's 0x9227D0; no return of its own (runs on or jumps on)
void BroLvl_mons1_Wait_6DA1F0(X86Context& c) {
    Push(c, 0x3F000000u);  // 006DA1F0 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006DA1FA);  // 006DA1F5 call 0x0011E4F0
    c.eax = R32(0x921FFCu);  // 006DA1FA mov eax, [0x00921FFC]
    c.esp = c.esp + 0x4u;  // 006DA1FF add esp, 0x04
    W32(c.esp + 0x4u, c.eax);  // 006DA202 mov [esp+0x04], eax
    return Jump(c, R32(0x9227D0u));  // 006DA206 jmp [0x009227D0]
}

// BroLvl_mons1_Wait_6DA6D0 (006DA6D0): a piece of FUN_006da5b0 (+0x120); calls Scr_Wait; the script interface's 0x922540
void BroLvl_mons1_Wait_6DA6D0(X86Context& c) {
    Push(c, 0x40A00000u);  // 006DA6D0 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006DA6DA);  // 006DA6D5 call 0x0011E4F0
    c.eax = R32(c.esp + 0xCu);  // 006DA6DA mov eax, [esp+0x0C]
    Push(c, c.eax);  // 006DA6DE push eax
    CallAt(c, R32(0x922540u), 0x006DA6E5);  // 006DA6DF call [0x00922540]
    c.ecx = R32(c.esp + 0x14u);  // 006DA6E5 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 006DA6E9 push ecx
    CallAt(c, R32(0x922540u), 0x006DA6F0);  // 006DA6EA call [0x00922540]
    c.esp = c.esp + 0xCu;  // 006DA6F0 add esp, 0x0C
    return Ret(c);  // 006DA6F3 ret
}

// BroLvl_mons1_WaitLoop_6DAFEA (006DAFEA): a piece of FUN_006daf10 (+0xDA); calls Scr_Wait; a loop; no return of its own (runs on or jumps on)
void BroLvl_mons1_WaitLoop_6DAFEA(X86Context& c) {
    c.ebx = c.ebx;  // 006DAFEA lea ebx, [ebx]
loc_006DAFF0:
    Push(c, 0x0u);  // 006DAFF0 push 0x00
    CallAt(c, 0x0011E4F0, 0x006DAFF7);  // 006DAFF2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DAFF7 add esp, 0x04
    goto loc_006DAFF0;  // 006DAFFA jmp 0x006DAFF0
}

// BroLvl_mons1_WaitFramesLoop_6D4EF0 (006D4EF0): a piece of FUN_0041a270 (+0x70); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_WaitFramesLoop_41A2E0, 0x0041A2E0, of PROLOGUE)
void BroLvl_mons1_WaitFramesLoop_6D4EF0(X86Context& c) {
loc_006D4EF0:
    Push(c, 0x0u);  // 006D4EF0 push 0x00
    CallAt(c, 0x0011E540, 0x006D4EF7);  // 006D4EF2 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 006D4EF7 add esp, 0x04
    goto loc_006D4EF0;  // 006D4EFA jmp 0x006D4EF0
}

// BroLvl_mons1_WaitFramesLoop_6D79D0 (006D79D0): a piece of FUN_0041a270 (+0x70); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_WaitFramesLoop_41A2E0, 0x0041A2E0, of PROLOGUE)
void BroLvl_mons1_WaitFramesLoop_6D79D0(X86Context& c) {
loc_006D79D0:
    Push(c, 0x0u);  // 006D79D0 push 0x00
    CallAt(c, 0x0011E540, 0x006D79D7);  // 006D79D2 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 006D79D7 add esp, 0x04
    goto loc_006D79D0;  // 006D79DA jmp 0x006D79D0
}

// BroLvl_mons1_WaitFramesLoop_6DB000 (006DB000): a piece of FUN_0041a270 (+0x70); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_WaitFramesLoop_41A2E0, 0x0041A2E0, of PROLOGUE)
void BroLvl_mons1_WaitFramesLoop_6DB000(X86Context& c) {
loc_006DB000:
    Push(c, 0x0u);  // 006DB000 push 0x00
    CallAt(c, 0x0011E4F0, 0x006DB007);  // 006DB002 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DB007 add esp, 0x04
    goto loc_006DB000;  // 006DB00A jmp 0x006DB000
}

// BroLvl_mons1_WaitFramesLoop_6DB010 (006DB010): a piece of FUN_0041a270 (+0x70); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_WaitFramesLoop_41A2E0, 0x0041A2E0, of PROLOGUE)
void BroLvl_mons1_WaitFramesLoop_6DB010(X86Context& c) {
loc_006DB010:
    Push(c, 0x0u);  // 006DB010 push 0x00
    CallAt(c, 0x0011E4F0, 0x006DB017);  // 006DB012 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DB017 add esp, 0x04
    goto loc_006DB010;  // 006DB01A jmp 0x006DB010
}

// BroLvl_mons1_WaitFramesLoop_6E2BC0 (006E2BC0): a piece of FUN_0041a270 (+0x70); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_WaitFramesLoop_41A2E0, 0x0041A2E0, of PROLOGUE)
void BroLvl_mons1_WaitFramesLoop_6E2BC0(X86Context& c) {
loc_006E2BC0:
    Push(c, 0x0u);  // 006E2BC0 push 0x00
    CallAt(c, 0x0011E4F0, 0x006E2BC7);  // 006E2BC2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006E2BC7 add esp, 0x04
    goto loc_006E2BC0;  // 006E2BCA jmp 0x006E2BC0
}

// BroLvl_mons1_WaitFramesLoop_6E2BD0 (006E2BD0): a piece of FUN_0041a270 (+0x70); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_WaitFramesLoop_41A2E0, 0x0041A2E0, of PROLOGUE)
void BroLvl_mons1_WaitFramesLoop_6E2BD0(X86Context& c) {
loc_006E2BD0:
    Push(c, 0x0u);  // 006E2BD0 push 0x00
    CallAt(c, 0x0011E4F0, 0x006E2BD7);  // 006E2BD2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006E2BD7 add esp, 0x04
    goto loc_006E2BD0;  // 006E2BDA jmp 0x006E2BD0
}

// BroLvl_mons1_WaitFramesLoop_6E2BE0 (006E2BE0): a piece of FUN_0041a270 (+0x70); calls Scr_WaitFrames; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_WaitFramesLoop_41A2E0, 0x0041A2E0, of PROLOGUE)
void BroLvl_mons1_WaitFramesLoop_6E2BE0(X86Context& c) {
loc_006E2BE0:
    Push(c, 0x0u);  // 006E2BE0 push 0x00
    CallAt(c, 0x0011E4F0, 0x006E2BE7);  // 006E2BE2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006E2BE7 add esp, 0x04
    goto loc_006E2BE0;  // 006E2BEA jmp 0x006E2BE0
}

// BroLvl_mons1_WaitLoop_6DB66E (006DB66E): a piece of FUN_00668e60 (+0x21E); calls Scr_Wait; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_troina_WaitLoop_66907E, 0x0066907E, of TROINA)
void BroLvl_mons1_WaitLoop_6DB66E(X86Context& c) {
    c.edi = c.edi;  // 006DB66E mov edi, edi
loc_006DB670:
    Push(c, 0x3D4CCCCDu);  // 006DB670 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x006DB67A);  // 006DB675 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DB67A add esp, 0x04
    goto loc_006DB670;  // 006DB67D jmp 0x006DB670
}

// BroLvl_mons1_WaitLoop_6DB6DA (006DB6DA): a piece of FUN_00668e60 (+0x28A); calls Scr_Wait; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_troina_WaitLoop_6690EA, 0x006690EA, of TROINA)
void BroLvl_mons1_WaitLoop_6DB6DA(X86Context& c) {
    c.ebx = c.ebx;  // 006DB6DA lea ebx, [ebx]
loc_006DB6E0:
    Push(c, 0x3D4CCCCDu);  // 006DB6E0 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x006DB6EA);  // 006DB6E5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DB6EA add esp, 0x04
    goto loc_006DB6E0;  // 006DB6ED jmp 0x006DB6E0
}

// BroLvl_piano_lupo_GiveDefaultWeapons_WaitLoop_6D69ED_MONS1 (006D69ED): a piece of BroLvl_piano_lupo_GiveDefaultWeapons (+0x11D); calls Scr_Wait; a loop (the same code as BroLvl_piano_lupo_GiveDefaultWeapons_WaitLoop_608B7D, 0x00608B7D, of PIANLUPO)
void BroLvl_piano_lupo_GiveDefaultWeapons_WaitLoop_6D69ED_MONS1(X86Context& c) {
    c.ecx = c.ecx;  // 006D69ED lea ecx, [ecx]
loc_006D69F0:
    Push(c, 0x3F800000u);  // 006D69F0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006D69FA);  // 006D69F5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006D69FA add esp, 0x04
    c.esi = c.esi - 1u;  // 006D69FD dec esi
    if (c.esi != 0) goto loc_006D69F0;  // 006D69FE jnz 0x006D69F0
    c.esi = Pop(c);  // 006D6A00 pop esi
    return Ret(c);  // 006D6A01 ret
}

// BroLvl_mons1_WaitFramesLoop_6E7110 (006E7110): a piece of FUN_0041d850 (+0xD0); calls Scr_WaitFrames; a loop; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_prologue_WaitFramesLoop_41D920, 0x0041D920, of PROLOGUE)
void BroLvl_mons1_WaitFramesLoop_6E7110(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006E7110 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006E7116 push 0xFFFFFFFF
    Push(c, 0x360A27u);  // 006E7118 push 0x360A27
    Push(c, c.eax);  // 006E711D push eax
    W32(c.fs_base, c.esp);  // 006E711E mov fs:[0x00000000], esp
    W32(c.esp + 0x8u, 0x0u);  // 006E7125 mov dword ptr [esp+0x08], 0x00
    c.ecx = c.ecx;  // 006E712D lea ecx, [ecx]
loc_006E7130:
    Push(c, 0x0u);  // 006E7130 push 0x00
    CallAt(c, 0x0011E4F0, 0x006E7137);  // 006E7132 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006E7137 add esp, 0x04
    goto loc_006E7130;  // 006E713A jmp 0x006E7130
}

// BroLvl_piano_lupo_GiveDefaultWeapons_WaitLoop_6D69E0_MONS1 (006D69E0): a piece of BroLvl_piano_lupo_GiveDefaultWeapons (+0x110); calls Scr_Wait; a loop (the same code as BroLvl_piano_lupo_GiveDefaultWeapons_WaitLoop_608B70, 0x00608B70, of PIANLUPO)
void BroLvl_piano_lupo_GiveDefaultWeapons_WaitLoop_6D69E0_MONS1(X86Context& c) {
    Push(c, c.esi);  // 006D69E0 push esi
    c.esi = uint32_t(sse_cvtt(F(c.esp + 0x8u)));  // 006D69E1 cvttss2si esi, [esp+0x08]
    if (int32_t(c.esi) <= 0) goto loc_006D6A00;  // 006D69E9 jle 0x006D6A00
    goto loc_006D69F0;  // 006D69EB jmp 0x006D69F0
loc_006D69F0:
    Push(c, 0x3F800000u);  // 006D69F0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006D69FA);  // 006D69F5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006D69FA add esp, 0x04
    c.esi = c.esi - 1u;  // 006D69FD dec esi
    if (c.esi != 0) goto loc_006D69F0;  // 006D69FE jnz 0x006D69F0
loc_006D6A00:
    c.esi = Pop(c);  // 006D6A00 pop esi
    return Ret(c);  // 006D6A01 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D4ED0) { decomp::BroLvl_mons1_WaitFramesLoop_6D4ED0(ctx); }
DECOMP_FUNC(006D6720) { decomp::BroLvl_mons1_WaitTill_6D6720(ctx); }
DECOMP_FUNC(006D6A10) { decomp::BroLvl_mons1_CheckpointRailWeapons_WaitLoop_6D6A10(ctx); }
DECOMP_FUNC(006DA1F0) { decomp::BroLvl_mons1_Wait_6DA1F0(ctx); }
DECOMP_FUNC(006DA6D0) { decomp::BroLvl_mons1_Wait_6DA6D0(ctx); }
DECOMP_FUNC(006DAFEA) { decomp::BroLvl_mons1_WaitLoop_6DAFEA(ctx); }
DECOMP_FUNC(006D4EF0) { decomp::BroLvl_mons1_WaitFramesLoop_6D4EF0(ctx); }
DECOMP_FUNC(006D79D0) { decomp::BroLvl_mons1_WaitFramesLoop_6D79D0(ctx); }
DECOMP_FUNC(006DB000) { decomp::BroLvl_mons1_WaitFramesLoop_6DB000(ctx); }
DECOMP_FUNC(006DB010) { decomp::BroLvl_mons1_WaitFramesLoop_6DB010(ctx); }
DECOMP_FUNC(006E2BC0) { decomp::BroLvl_mons1_WaitFramesLoop_6E2BC0(ctx); }
DECOMP_FUNC(006E2BD0) { decomp::BroLvl_mons1_WaitFramesLoop_6E2BD0(ctx); }
DECOMP_FUNC(006E2BE0) { decomp::BroLvl_mons1_WaitFramesLoop_6E2BE0(ctx); }
DECOMP_FUNC(006DB66E) { decomp::BroLvl_mons1_WaitLoop_6DB66E(ctx); }
DECOMP_FUNC(006DB6DA) { decomp::BroLvl_mons1_WaitLoop_6DB6DA(ctx); }
DECOMP_FUNC(006D69ED) { decomp::BroLvl_piano_lupo_GiveDefaultWeapons_WaitLoop_6D69ED_MONS1(ctx); }
DECOMP_FUNC(006E7110) { decomp::BroLvl_mons1_WaitFramesLoop_6E7110(ctx); }
DECOMP_FUNC(006D69E0) { decomp::BroLvl_piano_lupo_GiveDefaultWeapons_WaitLoop_6D69E0_MONS1(ctx); }
