// script / BUCHHOLZ mission section, agent 1 round 73: buchholz level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_buchholz_WaitTill_760740 (00760740): a piece of FUN_00760710 (+0x30); calls Scr_WaitTill; the script interface's 0x9221A4
void BroLvl_buchholz_WaitTill_760740(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00760740 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00760744 push esi
    c.esi = R32(c.esp + 0x8u);  // 00760745 mov esi, [esp+0x08]
    Push(c, c.eax);  // 00760749 push eax
    Push(c, c.ecx);  // 0076074A push ecx
    c.eax = c.esp;  // 0076074B mov eax, esp
    W32(c.eax, c.esi);  // 0076074D mov [eax], esi
    CallAt(c, 0x0011E570, 0x00760754);  // 0076074F call 0x0011E570
    c.ecx = R32(c.esp + 0x18u);  // 00760754 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 00760758 push ecx
    Push(c, c.esi);  // 00760759 push esi
    CallAt(c, R32(0x9221A4u), 0x00760760);  // 0076075A call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00760760 add esp, 0x10
    c.esi = Pop(c);  // 00760763 pop esi
    return Ret(c);  // 00760764 ret
}

// BroLvl_buchholz_WaitLoop_760FB0 (00760FB0): a piece of FUN_00760e50 (+0x160); calls Scr_Wait; the script interface's 0x922188, 0x922B20, 0x9222CC; a loop; no return of its own (runs on or jumps on)
void BroLvl_buchholz_WaitLoop_760FB0(X86Context& c) {
    c.eax = R32(0x922078u);  // 00760FB0 mov eax, [0x00922078]
    c.esp = c.esp - 0x18u;  // 00760FB5 sub esp, 0x18
    if (c.eax != 0) {  // 00760FBA jz 0x00760FC1
        c.eax = c.eax + 0x4u;  // 00760FBC add eax, 0x04
        goto loc_00760FC3;  // 00760FBF jmp 0x00760FC3
    }
    c.eax = 0u;  // 00760FC1 xor eax, eax
loc_00760FC3:
    c.eax = R32(c.eax);  // 00760FC3 mov eax, [eax]
    Push(c, 0x268352CFu);  // 00760FC5 push 0x268352CF
    Push(c, c.eax);  // 00760FCA push eax
    CallAt(c, R32(0x922188u), 0x00760FD1);  // 00760FCB call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00760FD1 add esp, 0x08
loc_00760FD4:
    c.eax = R32(0x922078u);  // 00760FD4 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x878u);  // 00760FD9 mov ecx, [eax+0x878]
    Push(c, c.ecx);  // 00760FDF push ecx
    c.edx = c.esp + 0x10u;  // 00760FE0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00760FE4 push edx
    CallAt(c, R32(0x922B20u), 0x00760FEB);  // 00760FE5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00760FEB mov ecx, [eax]
    W32(c.esp + 0x8u, c.ecx);  // 00760FED mov [esp+0x08], ecx
    c.edx = R32(c.eax + 0x4u);  // 00760FF1 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x8u;  // 00760FF4 lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.edx);  // 00760FF8 mov [esp+0x0C], edx
    c.eax = R32(c.eax + 0x8u);  // 00760FFC mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00760FFF push ecx
    Push(c, 0x4u);  // 00761000 push 0x04
    W32(c.esp + 0x18u, c.eax);  // 00761002 mov [esp+0x18], eax
    CallAt(c, R32(0x9222CCu), 0x0076100C);  // 00761006 call [0x009222CC]
    Push(c, 0x3F000000u);  // 0076100C push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00761016);  // 00761011 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00761016 add esp, 0x14
    goto loc_00760FD4;  // 00761019 jmp 0x00760FD4
}

// BroLvl_buchholz_WaitLoop_762D70 (00762D70): a piece of FUN_00762b10 (+0x260); calls Scr_Wait; the script interface's 0x9221A4, 0x922188; a loop; no return of its own (runs on or jumps on)
void BroLvl_buchholz_WaitLoop_762D70(X86Context& c) {
    c.eax = R32(0x922EB4u);  // 00762D70 mov eax, [0x00922EB4]
    Push(c, c.esi);  // 00762D75 push esi
    c.esi = R32(c.esp + 0x24u);  // 00762D76 mov esi, [esp+0x24]
    if (c.esi == c.eax) goto loc_00762DB8;  // 00762D7C jz 0x00762DB8
    c.eax = R32(0x922078u);  // 00762D7E mov eax, [0x00922078]
    if (c.eax != 0) {  // 00762D85 jz 0x00762D8C
        c.eax = c.eax + 0x4u;  // 00762D87 add eax, 0x04
        goto loc_00762D8E;  // 00762D8A jmp 0x00762D8E
    }
    c.eax = 0u;  // 00762D8C xor eax, eax
loc_00762D8E:
    c.eax = R32(c.eax);  // 00762D8E mov eax, [eax]
    Push(c, c.esi);  // 00762D90 push esi
    Push(c, c.eax);  // 00762D91 push eax
    CallAt(c, R32(0x9221A4u), 0x00762D98);  // 00762D92 call [0x009221A4]
    c.eax = R32(0x922078u);  // 00762D98 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00762D9D add esp, 0x08
    if (c.eax != 0) {  // 00762DA2 jz 0x00762DA9
        c.eax = c.eax + 0x4u;  // 00762DA4 add eax, 0x04
        goto loc_00762DAB;  // 00762DA7 jmp 0x00762DAB
    }
    c.eax = 0u;  // 00762DA9 xor eax, eax
loc_00762DAB:
    c.eax = R32(c.eax);  // 00762DAB mov eax, [eax]
    Push(c, c.esi);  // 00762DAD push esi
    Push(c, c.eax);  // 00762DAE push eax
    CallAt(c, R32(0x922188u), 0x00762DB5);  // 00762DAF call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00762DB5 add esp, 0x08
loc_00762DB8:
    Push(c, 0x0u);  // 00762DB8 push 0x00
    CallAt(c, 0x0011E4F0, 0x00762DBF);  // 00762DBA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00762DBF add esp, 0x04
    goto loc_00762DB8;  // 00762DC2 jmp 0x00762DB8
}

// BroLvl_buchholz_WaitLoop_762DD0 (00762DD0): a piece of FUN_00762b10 (+0x2C0); calls Scr_Wait; the script interface's 0x922188; a loop; no return of its own (runs on or jumps on)
void BroLvl_buchholz_WaitLoop_762DD0(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00762DD0 mov eax, [esp+0x08]
    Push(c, 0x6730AE8u);  // 00762DD4 push 0x6730AE8
    Push(c, c.eax);  // 00762DD9 push eax
    CallAt(c, R32(0x922188u), 0x00762DE0);  // 00762DDA call [0x00922188]
    c.ecx = R32(c.esp + 0x20u);  // 00762DE0 mov ecx, [esp+0x20]
    c.eax = R32(0x922EB4u);  // 00762DE4 mov eax, [0x00922EB4]
    c.esp = c.esp + 0x8u;  // 00762DE9 add esp, 0x08
    if (c.ecx == c.eax) goto loc_00762E10;  // 00762DEE jz 0x00762E10
    c.eax = R32(0x922078u);  // 00762DF0 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00762DF7 jz 0x00762DFE
        c.eax = c.eax + 0x4u;  // 00762DF9 add eax, 0x04
        goto loc_00762E00;  // 00762DFC jmp 0x00762E00
    }
    c.eax = 0u;  // 00762DFE xor eax, eax
loc_00762E00:
    c.eax = R32(c.eax);  // 00762E00 mov eax, [eax]
    Push(c, c.ecx);  // 00762E02 push ecx
    Push(c, c.eax);  // 00762E03 push eax
    CallAt(c, R32(0x922188u), 0x00762E0A);  // 00762E04 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00762E0A add esp, 0x08
    c.ecx = c.ecx;  // 00762E0D lea ecx, [ecx]
loc_00762E10:
    Push(c, 0x0u);  // 00762E10 push 0x00
    CallAt(c, 0x0011E4F0, 0x00762E17);  // 00762E12 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00762E17 add esp, 0x04
    goto loc_00762E10;  // 00762E1A jmp 0x00762E10
}

// BroLvl_buchholz_RunOn_76B0F0 (0076B0F0): a piece of FUN_0076af00 (+0x1F0); calls FUN_00764fa0
void BroLvl_buchholz_RunOn_76B0F0(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 0076B0F0 mov edx, [esp+0x08]
    Push(c, c.ecx);  // 0076B0F4 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0076B0F5 mov ecx, [esp+0x10]
    c.eax = c.esp;  // 0076B0F9 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 0076B0FB mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x14u);  // 0076B0FE mov eax, [esp+0x14]
    Push(c, c.eax);  // 0076B102 push eax
    Push(c, c.ecx);  // 0076B103 push ecx
    Push(c, c.edx);  // 0076B104 push edx
    Push(c, c.ecx);  // 0076B105 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0076B106 mov ecx, [esp+0x18]
    c.eax = c.esp;  // 0076B10A mov eax, esp
    W32(c.eax, c.ecx);  // 0076B10C mov [eax], ecx
    CallAt(c, 0x00764FA0, 0x0076B113);  // 0076B10E call 0x00764FA0
    c.esp = c.esp + 0x14u;  // 0076B113 add esp, 0x14
    return Ret(c);  // 0076B116 ret
}

// BroLvl_buchholz_Ev4Mg42Nest2_RunOn_76E9B0 (0076E9B0): a piece of BroLvl_buchholz_Ev4Mg42Nest2 (+0x540); calls FUN_0076cdd0
void BroLvl_buchholz_Ev4Mg42Nest2_RunOn_76E9B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0076E9B0 push ecx
    SetLow8(c.ecx, uint32_t(R8(0x922094u)));  // 0076E9B1 mov cl, byte ptr [0x00922094]
    c.eax = 0x1u;  // 0076E9B7 mov eax, 0x01
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {  // 0076E9BE jnz 0x0076E9CA
        W32(0x922094u, R32(0x922094u) | c.eax);  // 0076E9C0 or [0x00922094], eax
        c.eax = 0u;  // 0076E9C6 xor eax, eax
        goto loc_0076E9CF;  // 0076E9C8 jmp 0x0076E9CF
    }
    c.eax = R32(0x922090u);  // 0076E9CA mov eax, [0x00922090]
loc_0076E9CF:
    c.eax = c.eax + 1u;  // 0076E9CF inc eax
    ua = c.eax; ub = 0x2u;
    W32(0x922090u, c.eax);  // 0076E9D3 mov [0x00922090], eax
    if (ua != ub) goto loc_0076E9FE;  // 0076E9D8 jnz 0x0076E9FE
    c.ecx = R32(0x922078u);  // 0076E9DA mov ecx, [0x00922078]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x908u)));  // 0076E9E0 mov al, byte ptr [ecx+0x908]
    if ((c.eax & 0xFF) == 0) goto loc_0076E9FE;  // 0076E9E8 jz 0x0076E9FE
    Push(c, c.ecx);  // 0076E9EA push ecx
    c.ecx = R32(c.ecx + 0x4u);  // 0076E9EB mov ecx, [ecx+0x04]
    c.eax = c.esp;  // 0076E9EE mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 0076E9F0 mov [esp+0x04], esp
    W32(c.eax, c.ecx);  // 0076E9F4 mov [eax], ecx
    CallAt(c, 0x0076CDD0, 0x0076E9FB);  // 0076E9F6 call 0x0076CDD0
    c.esp = c.esp + 0x4u;  // 0076E9FB add esp, 0x04
loc_0076E9FE:
    c.ecx = Pop(c);  // 0076E9FE pop ecx
    return Ret(c);  // 0076E9FF ret
}

// BroLvl_buchholz_RunOn_774440 (00774440): a piece of FUN_00773cc0 (+0x780); calls ScrField_script_team, ScriptString_Assign, FUN_007723d0; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_buchholz_RunOn_774440(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00774440 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00774446 push 0xFFFFFFFF
    Push(c, 0x368965u);  // 00774448 push 0x368965
    Push(c, c.eax);  // 0077444D push eax
    W32(c.fs_base, c.esp);  // 0077444E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00774455 push esi
    c.eax = R32(c.esp + 0x18u);  // 00774456 mov eax, [esp+0x18]
    ua = c.eax;
    c.esi = R32(c.esp + 0x14u);  // 0077445C mov esi, [esp+0x14]
    W32(c.esp + 0xCu, 0x0u);  // 00774460 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00774468 jz 0x00774487
        c.eax = c.esp + 0x18u;  // 0077446A lea eax, [esp+0x18]
        Push(c, c.eax);  // 0077446E push eax
        Push(c, c.ecx);  // 0077446F push ecx
        c.eax = c.esp;  // 00774470 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00774472 mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 00774476 mov [eax], esi
        CallAt(c, 0x001925B0, 0x0077447D);  // 00774478 call 0x001925B0
        c.esp = c.esp + 0x4u;  // 0077447D add esp, 0x04
        c.ecx = c.eax;  // 00774480 mov ecx, eax
        CallAt(c, 0x0011D600, 0x00774487);  // 00774482 call 0x0011D600
    }
    Push(c, c.ecx);  // 00774487 push ecx
    c.eax = c.esp;  // 00774488 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0077448A mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0077448E mov [eax], esi
    CallAt(c, 0x007723D0, 0x00774495);  // 00774490 call 0x007723D0
    x86_trap(c, 0x774495, "int3"); } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // 00774495 int3
}

// BroLvl_buchholz_WaitTill_77DF30 (0077DF30): a piece of FUN_0077de70 (+0xC0); calls Scr_WaitTill, BroLvl_buchholz_HashMapAssignString; the script interface's 0x9221A4
void BroLvl_buchholz_WaitTill_77DF30(X86Context& c) {
    c.ecx = R32(0x922078u);  // 0077DF30 mov ecx, [0x00922078]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x912u)));  // 0077DF36 mov al, byte ptr [ecx+0x912]
    if ((c.eax & 0xFF) == 0) {  // 0077DF3E jnz 0x0077DF56
        c.eax = 0x6E51B4F0u;  // 0077DF40 mov eax, 0x6E51B4F0
        Push(c, c.eax);  // 0077DF45 push eax
        Push(c, c.ecx);  // 0077DF46 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 0077DF47 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 0077DF4A mov eax, esp
        W32(c.eax, c.ecx);  // 0077DF4C mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0077DF53);  // 0077DF4E call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0077DF53 add esp, 0x08
    }
    c.eax = 0xE3C75D90u;  // 0077DF56 mov eax, 0xE3C75D90
    c.ecx = 0x1C593687u;  // 0077DF5B mov ecx, 0x1C593687
    Push(c, c.eax);  // 0077DF60 push eax
    Push(c, c.ecx);  // 0077DF61 push ecx
    CallAt(c, 0x0077CB10, 0x0077DF67);  // 0077DF62 call 0x0077CB10
    c.edx = R32(0x922078u);  // 0077DF67 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x918u);  // 0077DF6D mov eax, [edx+0x918]
    Push(c, 0x80FD56D5u);  // 0077DF73 push 0x80FD56D5
    Push(c, c.eax);  // 0077DF78 push eax
    CallAt(c, R32(0x9221A4u), 0x0077DF7F);  // 0077DF79 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0077DF7F add esp, 0x10
    return Ret(c);  // 0077DF82 ret
}

// BroLvl_buchholz_RunOn_77FA60 (0077FA60): the texts ev11_trainstation_guys; calls ScriptString_FromText, BroLvl_buchholz_SpawnPathFollowersCall_1, Scr_Free
void BroLvl_buchholz_RunOn_77FA60(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0077FA60 sub esp, 0x10
    Push(c, c.ecx);  // 0077FA63 push ecx
    W32(c.esp + 0x4u, c.esp);  // 0077FA64 mov [esp+0x04], esp
    c.eax = c.esp;  // 0077FA68 mov eax, esp
    Push(c, c.ecx);  // 0077FA6A push ecx
    c.ecx = c.esp;  // 0077FA6B mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0077FA6D mov [esp+0x08], esp
    Push(c, 0x8217ECu);  // 0077FA71 push 0x8217EC
    W32(c.eax, 0x38u);  // 0077FA76 mov dword ptr [eax], 0x38
    CallAt(c, 0x0011EB50, 0x0077FA81);  // 0077FA7C call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0077FA81 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0077FA85 push eax
    CallAt(c, 0x0077F700, 0x0077FA8B);  // 0077FA86 call 0x0077F700
    c.eax = R32(c.esp + 0x10u);  // 0077FA8B mov eax, [esp+0x10]
    c.esp = c.esp + 0xCu;  // 0077FA8F add esp, 0x0C
    if (c.eax != 0) {  // 0077FA94 jz 0x0077FA9F
        Push(c, c.eax);  // 0077FA96 push eax
        CallAt(c, 0x002F5E10, 0x0077FA9C);  // 0077FA97 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077FA9C add esp, 0x04
    }
    c.esp = c.esp + 0x10u;  // 0077FA9F add esp, 0x10
    return Ret(c);  // 0077FAA2 ret
}

// BroLvl_buchholz_PlayerEnteredBarn_RunOn_7802D0 (007802D0): the texts buchholz_event3::PlayerEnteredBarn; calls Scr_HashName, BroLvl_buchholz_Ev3BarnAttackersLine; the script interface's 0x9221C0, 0x922540
void BroLvl_buchholz_PlayerEnteredBarn_RunOn_7802D0(X86Context& c) {
    Push(c, c.ecx);  // 007802D0 push ecx
    Push(c, c.esi);  // 007802D1 push esi
    c.eax = c.esp + 0x4u;  // 007802D2 lea eax, [esp+0x04]
    Push(c, 0x8218D8u);  // 007802D6 push 0x8218D8
    Push(c, c.eax);  // 007802DB push eax
    CallAt(c, 0x0011D890, 0x007802E1);  // 007802DC call 0x0011D890
    c.eax = R32(c.eax);  // 007802E1 mov eax, [eax]
    c.esi = R32(c.esp + 0x14u);  // 007802E3 mov esi, [esp+0x14]
    Push(c, c.eax);  // 007802E7 push eax
    Push(c, 0xE2A210CFu);  // 007802E8 push 0xE2A210CF
    Push(c, c.esi);  // 007802ED push esi
    CallAt(c, R32(0x9221C0u), 0x007802F4);  // 007802EE call [0x009221C0]
    c.eax = R32(0x922078u);  // 007802F4 mov eax, [0x00922078]
    c.esp = c.esp + 0x14u;  // 007802F9 add esp, 0x14
    if (c.eax != 0) {  // 007802FE jz 0x00780305
        c.eax = c.eax + 0x4u;  // 00780300 add eax, 0x04
        goto loc_00780307;  // 00780303 jmp 0x00780307
    }
    c.eax = 0u;  // 00780305 xor eax, eax
loc_00780307:
    c.edx = R32(c.eax);  // 00780307 mov edx, [eax]
    Push(c, c.ecx);  // 00780309 push ecx
    c.ecx = c.esp;  // 0078030A mov ecx, esp
    W32(c.ecx, c.edx);  // 0078030C mov [ecx], edx
    CallAt(c, 0x0077F0C0, 0x00780313);  // 0078030E call 0x0077F0C0
    Push(c, c.esi);  // 00780313 push esi
    CallAt(c, R32(0x922540u), 0x0078031A);  // 00780314 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0078031A add esp, 0x08
    c.esi = Pop(c);  // 0078031D pop esi
    c.ecx = Pop(c);  // 0078031E pop ecx
    return Ret(c);  // 0078031F ret
}

// BroLvl_buchholz_RunOn_780F40 (00780F40): the texts ev4_mg42_guy2; calls ScriptString_FromText, BroLvl_buchholz_SpawnPathFollowersCall_1, Scr_Free
void BroLvl_buchholz_RunOn_780F40(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00780F40 sub esp, 0x10
    c.eax = R32(0x922078u);  // 00780F43 mov eax, [0x00922078]
    Push(c, c.ecx);  // 00780F48 push ecx
    W8(c.eax + 0x8A6u, uint8_t(0x0u));  // 00780F49 mov byte ptr [eax+0x8A6], 0x00
    W32(c.esp + 0x4u, c.esp);  // 00780F50 mov [esp+0x04], esp
    c.eax = c.esp;  // 00780F54 mov eax, esp
    Push(c, c.ecx);  // 00780F56 push ecx
    c.ecx = c.esp;  // 00780F57 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00780F59 mov [esp+0x08], esp
    Push(c, 0x820DD0u);  // 00780F5D push 0x820DD0
    W32(c.eax, 0x30u);  // 00780F62 mov dword ptr [eax], 0x30
    CallAt(c, 0x0011EB50, 0x00780F6D);  // 00780F68 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 00780F6D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00780F71 push ecx
    CallAt(c, 0x0077F700, 0x00780F77);  // 00780F72 call 0x0077F700
    c.eax = R32(c.esp + 0x10u);  // 00780F77 mov eax, [esp+0x10]
    c.esp = c.esp + 0xCu;  // 00780F7B add esp, 0x0C
    if (c.eax != 0) {  // 00780F80 jz 0x00780F8B
        Push(c, c.eax);  // 00780F82 push eax
        CallAt(c, 0x002F5E10, 0x00780F88);  // 00780F83 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00780F88 add esp, 0x04
    }
    c.esp = c.esp + 0x10u;  // 00780F8B add esp, 0x10
    return Ret(c);  // 00780F8E ret
}

// BroLvl_buchholz_WaitTill_760710 (00760710): calls Scr_WaitTill; the script interface's 0x922B94 (the same code as BroLvl_mons1_WaitTill_6D2E50, 0x006D2E50, of MONS1)
void BroLvl_buchholz_WaitTill_760710(X86Context& c) {
    Push(c, c.esi);  // 00760710 push esi
    c.esi = R32(c.esp + 0x8u);  // 00760711 mov esi, [esp+0x08]
    c.eax = 0x7CFBE451u;  // 00760715 mov eax, 0x7CFBE451
    Push(c, c.eax);  // 0076071A push eax
    Push(c, c.ecx);  // 0076071B push ecx
    c.eax = c.esp;  // 0076071C mov eax, esp
    W32(c.eax, c.esi);  // 0076071E mov [eax], esi
    CallAt(c, 0x0011E570, 0x00760725);  // 00760720 call 0x0011E570
    c.eax = R32(c.esp + 0x14u);  // 00760725 mov eax, [esp+0x14]
    Push(c, c.eax);  // 00760729 push eax
    Push(c, c.esi);  // 0076072A push esi
    CallAt(c, R32(0x922B94u), 0x00760731);  // 0076072B call [0x00922B94]
    c.esp = c.esp + 0x10u;  // 00760731 add esp, 0x10
    c.esi = Pop(c);  // 00760734 pop esi
    return Ret(c);  // 00760735 ret
}

// BroLvl_buchholz_RunOn_774820 (00774820): a piece of FUN_00773cc0 (+0x780); calls ScrField_script_team, ScriptString_Assign, FUN_007723d0; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_buchholz_RunOn_774440, 0x00774440, of BUCHHOLZ)
void BroLvl_buchholz_RunOn_774820(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00774820 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00774826 push 0xFFFFFFFF
    Push(c, 0x3689A1u);  // 00774828 push 0x3689A1
    Push(c, c.eax);  // 0077482D push eax
    W32(c.fs_base, c.esp);  // 0077482E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00774835 push esi
    c.eax = R32(c.esp + 0x18u);  // 00774836 mov eax, [esp+0x18]
    ua = c.eax;
    c.esi = R32(c.esp + 0x14u);  // 0077483C mov esi, [esp+0x14]
    W32(c.esp + 0xCu, 0x0u);  // 00774840 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00774848 jz 0x00774867
        c.eax = c.esp + 0x18u;  // 0077484A lea eax, [esp+0x18]
        Push(c, c.eax);  // 0077484E push eax
        Push(c, c.ecx);  // 0077484F push ecx
        c.eax = c.esp;  // 00774850 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00774852 mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 00774856 mov [eax], esi
        CallAt(c, 0x001925B0, 0x0077485D);  // 00774858 call 0x001925B0
        c.esp = c.esp + 0x4u;  // 0077485D add esp, 0x04
        c.ecx = c.eax;  // 00774860 mov ecx, eax
        CallAt(c, 0x0011D600, 0x00774867);  // 00774862 call 0x0011D600
    }
    Push(c, c.ecx);  // 00774867 push ecx
    c.eax = c.esp;  // 00774868 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0077486A mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0077486E mov [eax], esi
    CallAt(c, 0x00773CD0, 0x00774875);  // 00774870 call 0x00773CD0
    x86_trap(c, 0x774875, "int3"); } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // 00774875 int3
}

// BroLvl_buchholz_BroScr_SetWheelSmokeFxCall_BUCHHOLZ_2_RunOnLoop_778FFD (00778FFD): a piece of BroScr_SetWheelSmokeFxCall_TUNISIA_2 (+0x23BD); the texts end; calls Scr_WaitTillOutputStr_ORAN, ScriptString_Equals, ScriptString_Release; the script interface's 0x9221A4; a loop (the same code as BroLvl_tunisia_BroScr_SetWheelSmokeFxCall_TUNISIA_2_RunOnLoop_4DBDFD, 0x004DBDFD, of TUNISIA)
void BroLvl_buchholz_BroScr_SetWheelSmokeFxCall_BUCHHOLZ_2_RunOnLoop_778FFD(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.ecx = c.ecx;  // 00778FFD lea ecx, [ecx]
loc_00779000:
    c.edx = c.esp + 0xCu;  // 00779000 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00779004 push edx
    Push(c, c.edi);  // 00779005 push edi
    Push(c, c.ecx);  // 00779006 push ecx
    c.eax = c.esp;  // 00779007 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 00779009 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 0077900D mov [eax], esi
    CallAt(c, 0x004B14F0, 0x00779014);  // 0077900F call 0x004B14F0
    c.eax = c.esp + 0x18u;  // 00779014 lea eax, [esp+0x18]
    Push(c, 0x832B28u);  // 00779018 push 0x832B28
    Push(c, c.eax);  // 0077901D push eax
    CallAt(c, 0x0011D7C0, 0x00779023);  // 0077901E call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 00779023 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_00779000;  // 00779028 jz 0x00779000
    Push(c, 0x6EE43305u);  // 0077902A push 0x6EE43305
    Push(c, c.ebx);  // 0077902F push ebx
    CallAt(c, R32(0x9221A4u), 0x00779036);  // 00779030 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00779036 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00779039 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 0077903D mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077904A);  // 00779045 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 0077904A mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 0077904E pop edi
    c.esi = Pop(c);  // 0077904F pop esi
    W32(c.fs_base, c.ecx);  // 00779050 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00779057 pop ebx
    c.esp = c.esp + 0x44u;  // 00779058 add esp, 0x44
    return Ret(c);  // 0077905B ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00760740) { decomp::BroLvl_buchholz_WaitTill_760740(ctx); }
DECOMP_FUNC(00760FB0) { decomp::BroLvl_buchholz_WaitLoop_760FB0(ctx); }
DECOMP_FUNC(00762D70) { decomp::BroLvl_buchholz_WaitLoop_762D70(ctx); }
DECOMP_FUNC(00762DD0) { decomp::BroLvl_buchholz_WaitLoop_762DD0(ctx); }
DECOMP_FUNC(0076B0F0) { decomp::BroLvl_buchholz_RunOn_76B0F0(ctx); }
DECOMP_FUNC(0076E9B0) { decomp::BroLvl_buchholz_Ev4Mg42Nest2_RunOn_76E9B0(ctx); }
DECOMP_FUNC(00774440) { decomp::BroLvl_buchholz_RunOn_774440(ctx); }
DECOMP_FUNC(0077DF30) { decomp::BroLvl_buchholz_WaitTill_77DF30(ctx); }
DECOMP_FUNC(0077FA60) { decomp::BroLvl_buchholz_RunOn_77FA60(ctx); }
DECOMP_FUNC(007802D0) { decomp::BroLvl_buchholz_PlayerEnteredBarn_RunOn_7802D0(ctx); }
DECOMP_FUNC(00780F40) { decomp::BroLvl_buchholz_RunOn_780F40(ctx); }
DECOMP_FUNC(00760710) { decomp::BroLvl_buchholz_WaitTill_760710(ctx); }
DECOMP_FUNC(00774820) { decomp::BroLvl_buchholz_RunOn_774820(ctx); }
DECOMP_FUNC(00778FFD) { decomp::BroLvl_buchholz_BroScr_SetWheelSmokeFxCall_BUCHHOLZ_2_RunOnLoop_778FFD(ctx); }
