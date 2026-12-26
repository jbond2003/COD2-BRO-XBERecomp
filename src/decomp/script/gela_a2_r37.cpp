// script / GELA mission section, agent 2 round 37: gela level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_gela_WaitTill_HashName_stop_magic_bullet_shield (005B8720): calls Scr_WaitTill, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, Scr_WaitFrames, Scr_Wait, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, BroScr_DeathPhysicsLaunchNoForce (notify hashes 0xFFFFFFFF, 0x3DCCCCCD); in an SEH frame, its script strings released
void BroLvl_gela_WaitTill_HashName_stop_magic_bullet_shield(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005B8720 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005B8726 push 0xFFFFFFFF
    Push(c, 0x34E9D0u);  // 005B8728 push 0x34E9D0
    Push(c, c.eax);  // 005B872D push eax
    c.eax = R32(0x921EBCu);  // 005B872E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005B8733 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 005B873A sub esp, 0x28
    ua = c.eax;
    Push(c, c.esi);  // 005B873F push esi
    Push(c, c.edi);  // 005B8740 push edi
    if (ua != 0) {  // 005B8741 jz 0x005B8748
        c.ecx = c.eax + 0x4u;  // 005B8743 lea ecx, [eax+0x04]
        goto loc_005B874A;  // 005B8746 jmp 0x005B874A
    }
    c.ecx = 0u;  // 005B8748 xor ecx, ecx
loc_005B874A:
    c.eax = 0x9CADB824u;  // 005B874A mov eax, 0x9CADB824
    Push(c, c.eax);  // 005B874F push eax
    Push(c, c.ecx);  // 005B8750 push ecx
    c.ecx = R32(c.ecx);  // 005B8751 mov ecx, [ecx]
    c.eax = c.esp;  // 005B8753 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005B8755 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 005B8759 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005B8760);  // 005B875B call 0x0011E570
    c.edx = c.esp + 0x10u;  // 005B8760 lea edx, [esp+0x10]
    Push(c, 0x7F64F4u);  // 005B8764 push 0x7F64F4
    Push(c, c.edx);  // 005B8769 push edx
    CallAt(c, 0x0011D890, 0x005B876F);  // 005B876A call 0x0011D890
    c.eax = R32(c.eax);  // 005B876F mov eax, [eax]
    c.esi = R32(c.esp + 0x50u);  // 005B8771 mov esi, [esp+0x50]
    Push(c, c.eax);  // 005B8775 push eax
    Push(c, c.esi);  // 005B8776 push esi
    CallAt(c, R32(0x9221A4u), 0x005B877D);  // 005B8777 call [0x009221A4]
    Push(c, 0x1u);  // 005B877D push 0x01
    CallAt(c, 0x0011E540, 0x005B8784);  // 005B877F call 0x0011E540
    Push(c, 0x3DCCCCCDu);  // 005B8784 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005B878E);  // 005B8789 call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 005B878E add esp, 0x20
    Push(c, 0x83AB88u);  // 005B8791 push 0x83AB88
    c.ecx = c.esp + 0x44u;  // 005B8796 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x005B879F);  // 005B879A call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005B879F mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005B87A4 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 005B87AA push ecx
    c.edx = c.esp + 0x28u;  // 005B87AB lea edx, [esp+0x28]
    Push(c, c.edx);  // 005B87AF push edx
    W32(c.esp + 0x40u, 0x0u);  // 005B87B0 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x922B20u), 0x005B87BE);  // 005B87B8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005B87BE mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005B87C0 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005B87C3 mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 005B87C6 mov [esp+0x14], ecx
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 005B87CA movss xmm2, dword ptr [esp+0x14]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EBA0u));  // 005B87D0 addss xmm2, [0x0083EBA0]
    W32(c.esp + 0x18u, c.edx);  // 005B87D8 mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 005B87DC movss xmm1, dword ptr [esp+0x18]
    Push(c, 0x0u);  // 005B87E2 push 0x00
    c.ecx = c.esp + 0x24u;  // 005B87E4 lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.eax);  // 005B87E8 mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 005B87EC movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F11Cu));  // 005B87F2 addss xmm0, [0x0083F11C]
    Push(c, c.ecx);  // 005B87FA push ecx
    c.edx = c.esp + 0x50u;  // 005B87FB lea edx, [esp+0x50]
    Push(c, c.edx);  // 005B87FF push edx
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 005B8800 movss [esp+0x2C], xmm2
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 005B8806 movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005B880C movss [esp+0x34], xmm0
    CallAt(c, R32(0x9222F0u), 0x005B8818);  // 005B8812 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005B8818 add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 005B881B lea ecx, [esp+0x40]
    c.edi = c.eax;  // 005B881F mov edi, eax
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005B8821 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B882E);  // 005B8829 call 0x0011D640
    LoadSS(c, 0, R32(0x83ED04u));  // 005B882E movss xmm0, dword ptr [0x0083ED04]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 005B8836 movss [esp+0x08], xmm0
    c.eax = R32(c.esp + 0x8u);  // 005B883C mov eax, [esp+0x08]
    Push(c, c.eax);  // 005B8840 push eax
    Push(c, c.ecx);  // 005B8841 push ecx
    c.eax = c.esp;  // 005B8842 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005B8844 mov [esp+0x10], esp
    Push(c, c.ecx);  // 005B8848 push ecx
    W32(c.eax, c.edi);  // 005B8849 mov [eax], edi
    c.eax = c.esp;  // 005B884B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B884D mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005B8851 mov [eax], esi
    CallAt(c, 0x001285E0, 0x005B8858);  // 005B8853 call 0x001285E0
    c.ecx = R32(c.esp + 0x3Cu);  // 005B8858 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 005B885C add esp, 0x0C
    c.edi = Pop(c);  // 005B885F pop edi
    W32(c.fs_base, c.ecx);  // 005B8860 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B8867 pop esi
    c.esp = c.esp + 0x34u;  // 005B8868 add esp, 0x34
    return Ret(c);  // 005B886B ret
}

// BroLvl_gela_EndOn_WaitNotify_5BD690_trig_event03_fspawner330 (005C33A0): calls the script interface's Scr_EndOn, BroLvl_gela_WaitNotify_5BD690 ("trig_event03_fspawner330"), the script interface's GScr_PlaySoundWithNotify ("SQD_KEL_ENE_01_EnemyAhead"), Scr_WaitTill, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0 ("trig_evnt03_kcheck331"), BroLvl_gela_SetFriendlyChain, the script interface's GScr_PlaySoundWithNotify ("BAN_KEL_DidIgethimDidan"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_IgothimDidjasee"); in an SEH frame, its script strings released
void BroLvl_gela_EndOn_WaitNotify_5BD690_trig_event03_fspawner330(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005C33A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005C33A6 push 0xFFFFFFFF
    Push(c, 0x34F491u);  // 005C33A8 push 0x34F491
    Push(c, c.eax);  // 005C33AD push eax
    c.eax = R32(0x921EBCu);  // 005C33AE mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005C33B3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C33BA sub esp, 0x08
    if (c.eax != 0) {  // 005C33BF jz 0x005C33C6
        c.eax = c.eax + 0x4u;  // 005C33C1 add eax, 0x04
        goto loc_005C33C8;  // 005C33C4 jmp 0x005C33C8
    }
    c.eax = 0u;  // 005C33C6 xor eax, eax
loc_005C33C8:
    c.eax = R32(c.eax);  // 005C33C8 mov eax, [eax]
    Push(c, 0xE353854Bu);  // 005C33CA push 0xE353854B
    Push(c, c.eax);  // 005C33CF push eax
    CallAt(c, R32(0x922188u), 0x005C33D6);  // 005C33D0 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 005C33D6 add esp, 0x08
    c.eax = 0x93C97595u;  // 005C33D9 mov eax, 0x93C97595
    Push(c, c.eax);  // 005C33DE push eax
    Push(c, c.ecx);  // 005C33DF push ecx
    c.ecx = c.esp;  // 005C33E0 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005C33E2 mov [esp+0x08], esp
    Push(c, 0x809428u);  // 005C33E6 push 0x809428
    CallAt(c, 0x0011EB50, 0x005C33F0);  // 005C33EB call 0x0011EB50
    CallAt(c, 0x005BD690, 0x005C33F5);  // 005C33F0 call 0x005BD690
    c.esp = c.esp + 0x8u;  // 005C33F5 add esp, 0x08
    Push(c, 0x8089B0u);  // 005C33F8 push 0x8089B0
    c.ecx = c.esp + 0x4u;  // 005C33FD lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005C3406);  // 005C3401 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005C3406 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x840u);  // 005C340B mov eax, [eax+0x840]
    Push(c, 0x0u);  // 005C3411 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005C3413 push 0x9BCFE79F
    c.ecx = c.esp + 0x8u;  // 005C3418 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005C341C push ecx
    Push(c, c.eax);  // 005C341D push eax
    W32(c.esp + 0x20u, 0x0u);  // 005C341E mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x005C342C);  // 005C3426 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C342C add esp, 0x10
    c.ecx = c.esp;  // 005C342F lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005C3432 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C343F);  // 005C343A call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005C343F mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005C3445 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005C344A push eax
    Push(c, c.ecx);  // 005C344B push ecx
    c.ecx = R32(c.edx + 0x840u);  // 005C344C mov ecx, [edx+0x840]
    c.eax = c.esp;  // 005C3452 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005C3454 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 005C3458 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005C345F);  // 005C345A call 0x0011E570
    c.esp = c.esp + 0x4u;  // 005C345F add esp, 0x04
    c.ecx = c.esp;  // 005C3462 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C3464 mov [esp+0x04], esp
    Push(c, 0x809410u);  // 005C3468 push 0x809410
    CallAt(c, 0x0011EB50, 0x005C3472);  // 005C346D call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005C3477);  // 005C3472 call 0x005C30F0
    c.ecx = c.esp;  // 005C3477 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C3479 mov [esp+0x04], esp
    Push(c, 0x80940Cu);  // 005C347D push 0x80940C
    CallAt(c, 0x0011EB50, 0x005C3487);  // 005C3482 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C348C);  // 005C3487 call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005C348C add esp, 0x04
    Push(c, 0x8093F4u);  // 005C348F push 0x8093F4
    c.ecx = c.esp + 0x4u;  // 005C3494 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005C349D);  // 005C3498 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C349D mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005C34A3 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005C34A9 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005C34AB push 0x9BCFE79F
    c.ecx = c.esp + 0x8u;  // 005C34B0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005C34B4 push ecx
    Push(c, c.eax);  // 005C34B5 push eax
    W32(c.esp + 0x20u, 0x1u);  // 005C34B6 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x005C34C4);  // 005C34BE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C34C4 add esp, 0x10
    c.ecx = c.esp;  // 005C34C7 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005C34CA mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C34D7);  // 005C34D2 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005C34D7 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005C34DD mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005C34E2 push eax
    Push(c, c.ecx);  // 005C34E3 push ecx
    c.ecx = R32(c.edx + 0x840u);  // 005C34E4 mov ecx, [edx+0x840]
    c.eax = c.esp;  // 005C34EA mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005C34EC mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 005C34F0 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005C34F7);  // 005C34F2 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005C34F7 add esp, 0x08
    Push(c, 0x8093DCu);  // 005C34FA push 0x8093DC
    c.ecx = c.esp + 0x8u;  // 005C34FF lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C3508);  // 005C3503 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C3508 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005C350E mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005C3514 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005C3516 push 0x9BCFE79F
    c.ecx = c.esp + 0xCu;  // 005C351B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C351F push ecx
    Push(c, c.eax);  // 005C3520 push eax
    W32(c.esp + 0x20u, 0x2u);  // 005C3521 mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x92220Cu), 0x005C352F);  // 005C3529 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C352F add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C3532 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005C3536 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C3543);  // 005C353E call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005C3543 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005C3547 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005C354E add esp, 0x14
    return Ret(c);  // 005C3551 ret
}

// BroLvl_gela_RandomInt_DynArray_ReserveString_PROLOGUE (005C7DCD): calls the script interface's Scr_RandomInt, DynArray_ReserveString_PROLOGUE, the script interface's GScr_GetTagOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_Free; in an SEH frame, its script strings released
void BroLvl_gela_RandomInt_DynArray_ReserveString_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 005C7DCD lea ecx, [ecx]
loc_005C7DD0:
    Push(c, 0x6u);  // 005C7DD0 push 0x06
    CallAt(c, R32(0x92222Cu), 0x005C7DD8);  // 005C7DD2 call [0x0092222C]
    c.esi = c.eax;  // 005C7DD8 mov esi, eax
    c.eax = R32(c.esp + 0x1Cu);  // 005C7DDA mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 005C7DDE add esp, 0x04
    if (c.esi >= c.eax) {  // 005C7DE3 jb 0x005C7DFA
        c.edx = c.esi + 0x4u;  // 005C7DE5 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005C7DE8 push edx
        c.eax = c.esi + 0x1u;  // 005C7DE9 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005C7DEC push eax
        c.ecx = c.esp + 0x18u;  // 005C7DED lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x005C7DF6);  // 005C7DF1 call 0x0045C2E0
        c.edi = R32(c.esp + 0x10u);  // 005C7DF6 mov edi, [esp+0x10]
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 005C7DFA movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.edi + c.esi * 4;  // 005C7E02 lea eax, [edi+esi*4]
    Push(c, c.eax);  // 005C7E05 push eax
    c.ecx = c.esp + 0x20u;  // 005C7E06 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005C7E0A push ecx
    Push(c, c.ebx);  // 005C7E0B push ebx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005C7E0C movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005C7E12 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005C7E18 movss [esp+0x30], xmm0
    CallAt(c, R32(0x92261Cu), 0x005C7E24);  // 005C7E1E call [0x0092261C]
    Push(c, 0x18u);  // 005C7E24 push 0x18
    CallAt(c, R32(0x922928u), 0x005C7E2C);  // 005C7E26 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 005C7E2C add esp, 0x10
    if (c.eax != 0) {  // 005C7E31 jz 0x005C7E5C
        c.ecx = R32(c.esp + 0x1Cu);  // 005C7E33 mov ecx, [esp+0x1C]
        c.edx = c.eax + 0xCu;  // 005C7E37 lea edx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 005C7E3A mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x5BDAA0u);  // 005C7E40 mov dword ptr [eax+0x04], 0x5BDAA0
        W32(c.eax + 0x8u, c.ebx);  // 005C7E47 mov [eax+0x08], ebx
        W32(c.edx, c.ecx);  // 005C7E4A mov [edx], ecx
        c.ecx = R32(c.esp + 0x20u);  // 005C7E4C mov ecx, [esp+0x20]
        W32(c.edx + 0x4u, c.ecx);  // 005C7E50 mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x24u);  // 005C7E53 mov ecx, [esp+0x24]
        W32(c.edx + 0x8u, c.ecx);  // 005C7E57 mov [edx+0x08], ecx
        goto loc_005C7E5E;  // 005C7E5A jmp 0x005C7E5E
    }
    c.eax = 0u;  // 005C7E5C xor eax, eax
loc_005C7E5E:
    Push(c, 0x0u);  // 005C7E5E push 0x00
    Push(c, c.eax);  // 005C7E60 push eax
    Push(c, c.ebx);  // 005C7E61 push ebx
    Push(c, 0x0u);  // 005C7E62 push 0x00
    Push(c, 0x0u);  // 005C7E64 push 0x00
    Push(c, 0x0u);  // 005C7E66 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C7E6E);  // 005C7E68 call [0x0092216C]
    c.edx = R32(c.esp + 0x58u);  // 005C7E6E mov edx, [esp+0x58]
    Push(c, c.edx);  // 005C7E72 push edx
    CallAt(c, 0x0011E4F0, 0x005C7E78);  // 005C7E73 call 0x0011E4F0
    c.edx = R32(c.esp + 0x58u);  // 005C7E78 mov edx, [esp+0x58]
    c.esp = c.esp + 0x1Cu;  // 005C7E7C add esp, 0x1C
    c.ebp = c.ebp + 1u;  // 005C7E7F inc ebp
    c.eax = 0u;  // 005C7E80 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.edx)) ? 1u : 0u);  // 005C7E84 setl al
    if (c.eax != 0) goto loc_005C7DD0;  // 005C7E89 jnz 0x005C7DD0
    c.ebp = 0u;  // 005C7E8F xor ebp, ebp
    c.xmm[0] = X86Xmm{};  // 005C7E91 xorps xmm0, xmm0
    Push(c, c.ebx);  // 005C7E94 push ebx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005C7E95 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005C7E9B movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005C7EA1 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922B90u), 0x005C7EAD);  // 005C7EA7 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 005C7EAD add eax, 0x64
    W32(c.esp + 0x40u, c.eax);  // 005C7EB0 mov [esp+0x40], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 005C7EB4 fild [esp+0x40]
    c.eax = c.esp + 0x20u;  // 005C7EB8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005C7EBC push eax
    FstpF(c, c.esp + 0x44u);  // 005C7EBD fstp [esp+0x44]
    c.ecx = R32(c.esp + 0x44u);  // 005C7EC1 mov ecx, [esp+0x44]
    Push(c, c.ecx);  // 005C7EC5 push ecx
    Push(c, c.ebx);  // 005C7EC6 push ebx
    CallAt(c, R32(0x922558u), 0x005C7ECD);  // 005C7EC7 call [0x00922558]
    c.esp = c.esp + 0x10u;  // 005C7ECD add esp, 0x10
    ua = c.edi; ub = c.ebp;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 005C7ED2 mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua == ub) goto loc_005C7F07;  // 005C7EDA jz 0x005C7F07
    c.edx = R32(c.esp + 0x18u);  // 005C7EDC mov edx, [esp+0x18]
    c.ebx = c.edi + c.edx * 4;  // 005C7EE0 lea ebx, [edi+edx*4]
    ua = c.edi; ub = c.ebx;
    c.esi = c.edi;  // 005C7EE5 mov esi, edi
    if (ua == ub) goto loc_005C7EFE;  // 005C7EE7 jz 0x005C7EFE
    c.esp = c.esp;  // 005C7EE9 lea esp, [esp]
loc_005C7EF0:
    c.ecx = c.esi;  // 005C7EF0 mov ecx, esi
    CallAt(c, 0x0011D640, 0x005C7EF7);  // 005C7EF2 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 005C7EF7 add esi, 0x04
    if (c.esi != c.ebx) goto loc_005C7EF0;  // 005C7EFC jnz 0x005C7EF0
loc_005C7EFE:
    Push(c, c.edi);  // 005C7EFE push edi
    CallAt(c, 0x002F5E10, 0x005C7F04);  // 005C7EFF call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 005C7F04 add esp, 0x04
loc_005C7F07:
    c.ecx = R32(c.esp + 0x28u);  // 005C7F07 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 005C7F0B pop edi
    c.esi = Pop(c);  // 005C7F0C pop esi
    c.ebp = Pop(c);  // 005C7F0D pop ebp
    W32(c.fs_base, c.ecx);  // 005C7F0E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005C7F15 pop ebx
    c.esp = c.esp + 0x24u;  // 005C7F16 add esp, 0x24
    return Ret(c);  // 005C7F19 ret
}

// BroLvl_gela_SpawnDukwProp (005C8670): calls BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_dyn_vehicles1"), the script interface's GScr_GetEntArray, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_dukw"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_SpawnDukwProp(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C8670 push 0xFFFFFFFF
    Push(c, 0x34FA19u);  // 005C8672 push 0x34FA19
    c.eax = R32(c.fs_base);  // 005C8677 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C867D push eax
    W32(c.fs_base, c.esp);  // 005C867E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005C8685 sub esp, 0x1C
    Push(c, c.ebp);  // 005C8688 push ebp
    Push(c, c.esi);  // 005C8689 push esi
    Push(c, c.edi);  // 005C868A push edi
    Push(c, c.ecx);  // 005C868B push ecx
    c.ecx = c.esp;  // 005C868C mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005C868E mov [esp+0x10], esp
    Push(c, 0x808F48u);  // 005C8692 push 0x808F48
    W32(c.esp + 0x38u, 0x0u);  // 005C8697 mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011EB50, 0x005C86A4);  // 005C869F call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005C86A9);  // 005C86A4 call 0x005BD800
    Push(c, 0x0u);  // 005C86A9 push 0x00
    Push(c, 0x0u);  // 005C86AB push 0x00
    Push(c, 0x0u);  // 005C86AD push 0x00
    c.ebp = c.eax;  // 005C86AF mov ebp, eax
    c.eax = c.esp + 0x48u;  // 005C86B1 lea eax, [esp+0x48]
    Push(c, 0xD786B4Cu);  // 005C86B5 push 0xD786B4C
    Push(c, c.eax);  // 005C86BA push eax
    CallAt(c, R32(0x9221C4u), 0x005C86C1);  // 005C86BB call [0x009221C4]
    c.esp = c.esp + 0x18u;  // 005C86C1 add esp, 0x18
    Push(c, 0x83AB98u);  // 005C86C4 push 0x83AB98
    c.ecx = c.esp + 0x10u;  // 005C86C9 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005C86CD mov edi, eax
    CallAt(c, 0x0011EB50, 0x005C86D4);  // 005C86CF call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 005C86D4 lea ecx, [esp+0x1C]
    Push(c, c.edi);  // 005C86D8 push edi
    Push(c, c.ecx);  // 005C86D9 push ecx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005C86DA mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x922B20u), 0x005C86E5);  // 005C86DF call [0x00922B20]
    c.edx = R32(c.eax);  // 005C86E5 mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 005C86E7 mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 005C86EB mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 005C86EE mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005C86F2 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 005C86F5 push 0x00
    c.eax = c.esp + 0x1Cu;  // 005C86F7 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005C86FB push eax
    c.ecx = c.esp + 0x1Cu;  // 005C86FC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005C8700 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 005C8701 mov [esp+0x2C], edx
    CallAt(c, R32(0x9222F0u), 0x005C870B);  // 005C8705 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005C870B add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005C870E lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005C8712 mov esi, eax
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 005C8714 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x005C871E);  // 005C8719 call 0x0011D640
    Push(c, 0x80A370u);  // 005C871E push 0x80A370
    c.ecx = c.esp + 0x10u;  // 005C8723 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005C872C);  // 005C8727 call 0x0011EB50
    Push(c, c.ebp);  // 005C872C push ebp
    c.edx = c.esp + 0x10u;  // 005C872D lea edx, [esp+0x10]
    Push(c, c.edx);  // 005C8731 push edx
    Push(c, c.esi);  // 005C8732 push esi
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 005C8733 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x922548u), 0x005C873E);  // 005C8738 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005C873E add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 005C8741 lea ecx, [esp+0x0C]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 005C8745 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x005C874F);  // 005C874A call 0x0011D640
    c.eax = c.esp + 0x1Cu;  // 005C874F lea eax, [esp+0x1C]
    Push(c, c.edi);  // 005C8753 push edi
    Push(c, c.eax);  // 005C8754 push eax
    CallAt(c, R32(0x922BA0u), 0x005C875B);  // 005C8755 call [0x00922BA0]
    c.edx = R32(c.eax);  // 005C875B mov edx, [eax]
    Push(c, c.ecx);  // 005C875D push ecx
    c.ecx = c.esp;  // 005C875E mov ecx, esp
    W32(c.ecx, c.edx);  // 005C8760 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 005C8762 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005C8765 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 005C8768 mov [ecx+0x04], edx
    Push(c, c.esi);  // 005C876B push esi
    W32(c.ecx + 0x8u, c.eax);  // 005C876C mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x005C8775);  // 005C876F call [0x00922BA4]
    Push(c, 0xCu);  // 005C8775 push 0x0C
    CallAt(c, R32(0x922928u), 0x005C877D);  // 005C8777 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 005C877D add esp, 0x14
    if (c.eax != 0) {  // 005C8782 jz 0x005C8796
        W32(c.eax, 0x7F5BA0u);  // 005C8784 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BEF20u);  // 005C878A mov dword ptr [eax+0x04], 0x5BEF20
        W32(c.eax + 0x8u, c.esi);  // 005C8791 mov [eax+0x08], esi
        goto loc_005C8798;  // 005C8794 jmp 0x005C8798
    }
    c.eax = 0u;  // 005C8796 xor eax, eax
loc_005C8798:
    Push(c, 0x0u);  // 005C8798 push 0x00
    Push(c, c.eax);  // 005C879A push eax
    Push(c, c.esi);  // 005C879B push esi
    Push(c, 0x0u);  // 005C879C push 0x00
    Push(c, 0x0u);  // 005C879E push 0x00
    Push(c, 0x0u);  // 005C87A0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C87A8);  // 005C87A2 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005C87A8 add esp, 0x18
    c.ecx = c.esp + 0x38u;  // 005C87AB lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 005C87AF mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C87BC);  // 005C87B7 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 005C87BC mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 005C87C0 pop edi
    c.esi = Pop(c);  // 005C87C1 pop esi
    W32(c.fs_base, c.ecx);  // 005C87C2 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005C87C9 pop ebp
    c.esp = c.esp + 0x28u;  // 005C87CA add esp, 0x28
    return Ret(c);  // 005C87CD ret
}

// BroLvl_gela_SpawnDukwProp_5C87D0 (005C87D0): calls BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_dyn_vehicles1"), the script interface's GScr_GetEntArray, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_dukw_prop_covered"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_gela_SpawnDukwProp, 0x005C8670, of GELA)
void BroLvl_gela_SpawnDukwProp_5C87D0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C87D0 push 0xFFFFFFFF
    Push(c, 0x34FA3Bu);  // 005C87D2 push 0x34FA3B
    c.eax = R32(c.fs_base);  // 005C87D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C87DD push eax
    W32(c.fs_base, c.esp);  // 005C87DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005C87E5 sub esp, 0x1C
    Push(c, c.ebp);  // 005C87E8 push ebp
    Push(c, c.esi);  // 005C87E9 push esi
    Push(c, c.edi);  // 005C87EA push edi
    Push(c, c.ecx);  // 005C87EB push ecx
    c.ecx = c.esp;  // 005C87EC mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005C87EE mov [esp+0x10], esp
    Push(c, 0x808F48u);  // 005C87F2 push 0x808F48
    W32(c.esp + 0x38u, 0x0u);  // 005C87F7 mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011EB50, 0x005C8804);  // 005C87FF call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005C8809);  // 005C8804 call 0x005BD800
    Push(c, 0x0u);  // 005C8809 push 0x00
    Push(c, 0x0u);  // 005C880B push 0x00
    Push(c, 0x0u);  // 005C880D push 0x00
    c.ebp = c.eax;  // 005C880F mov ebp, eax
    c.eax = c.esp + 0x48u;  // 005C8811 lea eax, [esp+0x48]
    Push(c, 0xD786B4Cu);  // 005C8815 push 0xD786B4C
    Push(c, c.eax);  // 005C881A push eax
    CallAt(c, R32(0x9221C4u), 0x005C8821);  // 005C881B call [0x009221C4]
    c.esp = c.esp + 0x18u;  // 005C8821 add esp, 0x18
    Push(c, 0x83AB98u);  // 005C8824 push 0x83AB98
    c.ecx = c.esp + 0x10u;  // 005C8829 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005C882D mov edi, eax
    CallAt(c, 0x0011EB50, 0x005C8834);  // 005C882F call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 005C8834 lea ecx, [esp+0x1C]
    Push(c, c.edi);  // 005C8838 push edi
    Push(c, c.ecx);  // 005C8839 push ecx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005C883A mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x922B20u), 0x005C8845);  // 005C883F call [0x00922B20]
    c.edx = R32(c.eax);  // 005C8845 mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 005C8847 mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 005C884B mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 005C884E mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005C8852 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 005C8855 push 0x00
    c.eax = c.esp + 0x1Cu;  // 005C8857 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005C885B push eax
    c.ecx = c.esp + 0x1Cu;  // 005C885C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005C8860 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 005C8861 mov [esp+0x2C], edx
    CallAt(c, R32(0x9222F0u), 0x005C886B);  // 005C8865 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005C886B add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005C886E lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005C8872 mov esi, eax
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 005C8874 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x005C887E);  // 005C8879 call 0x0011D640
    Push(c, 0x80A378u);  // 005C887E push 0x80A378
    c.ecx = c.esp + 0x10u;  // 005C8883 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005C888C);  // 005C8887 call 0x0011EB50
    Push(c, c.ebp);  // 005C888C push ebp
    c.edx = c.esp + 0x10u;  // 005C888D lea edx, [esp+0x10]
    Push(c, c.edx);  // 005C8891 push edx
    Push(c, c.esi);  // 005C8892 push esi
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 005C8893 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x922548u), 0x005C889E);  // 005C8898 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005C889E add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 005C88A1 lea ecx, [esp+0x0C]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 005C88A5 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x005C88AF);  // 005C88AA call 0x0011D640
    c.eax = c.esp + 0x1Cu;  // 005C88AF lea eax, [esp+0x1C]
    Push(c, c.edi);  // 005C88B3 push edi
    Push(c, c.eax);  // 005C88B4 push eax
    CallAt(c, R32(0x922BA0u), 0x005C88BB);  // 005C88B5 call [0x00922BA0]
    c.edx = R32(c.eax);  // 005C88BB mov edx, [eax]
    Push(c, c.ecx);  // 005C88BD push ecx
    c.ecx = c.esp;  // 005C88BE mov ecx, esp
    W32(c.ecx, c.edx);  // 005C88C0 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 005C88C2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005C88C5 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 005C88C8 mov [ecx+0x04], edx
    Push(c, c.esi);  // 005C88CB push esi
    W32(c.ecx + 0x8u, c.eax);  // 005C88CC mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x005C88D5);  // 005C88CF call [0x00922BA4]
    Push(c, 0xCu);  // 005C88D5 push 0x0C
    CallAt(c, R32(0x922928u), 0x005C88DD);  // 005C88D7 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 005C88DD add esp, 0x14
    if (c.eax != 0) {  // 005C88E2 jz 0x005C88F6
        W32(c.eax, 0x7F5BA0u);  // 005C88E4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BEF20u);  // 005C88EA mov dword ptr [eax+0x04], 0x5BEF20
        W32(c.eax + 0x8u, c.esi);  // 005C88F1 mov [eax+0x08], esi
        goto loc_005C88F8;  // 005C88F4 jmp 0x005C88F8
    }
    c.eax = 0u;  // 005C88F6 xor eax, eax
loc_005C88F8:
    Push(c, 0x0u);  // 005C88F8 push 0x00
    Push(c, c.eax);  // 005C88FA push eax
    Push(c, c.esi);  // 005C88FB push esi
    Push(c, 0x0u);  // 005C88FC push 0x00
    Push(c, 0x0u);  // 005C88FE push 0x00
    Push(c, 0x0u);  // 005C8900 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C8908);  // 005C8902 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005C8908 add esp, 0x18
    c.ecx = c.esp + 0x38u;  // 005C890B lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 005C890F mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C891C);  // 005C8917 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 005C891C mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 005C8920 pop edi
    c.esi = Pop(c);  // 005C8921 pop esi
    W32(c.fs_base, c.ecx);  // 005C8922 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005C8929 pop ebp
    c.esp = c.esp + 0x28u;  // 005C892A add esp, 0x28
    return Ret(c);  // 005C892D ret
}

// BroLvl_gela_SpawnDukwProp_5C8930 (005C8930): calls BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_dyn_vehicles1"), the script interface's GScr_GetEntArray, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_higgins_lcvp_intro"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_gela_SpawnDukwProp, 0x005C8670, of GELA)
void BroLvl_gela_SpawnDukwProp_5C8930(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C8930 push 0xFFFFFFFF
    Push(c, 0x34FA5Du);  // 005C8932 push 0x34FA5D
    c.eax = R32(c.fs_base);  // 005C8937 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C893D push eax
    W32(c.fs_base, c.esp);  // 005C893E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005C8945 sub esp, 0x1C
    Push(c, c.ebp);  // 005C8948 push ebp
    Push(c, c.esi);  // 005C8949 push esi
    Push(c, c.edi);  // 005C894A push edi
    Push(c, c.ecx);  // 005C894B push ecx
    c.ecx = c.esp;  // 005C894C mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005C894E mov [esp+0x10], esp
    Push(c, 0x808F48u);  // 005C8952 push 0x808F48
    W32(c.esp + 0x38u, 0x0u);  // 005C8957 mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011EB50, 0x005C8964);  // 005C895F call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005C8969);  // 005C8964 call 0x005BD800
    Push(c, 0x0u);  // 005C8969 push 0x00
    Push(c, 0x0u);  // 005C896B push 0x00
    Push(c, 0x0u);  // 005C896D push 0x00
    c.ebp = c.eax;  // 005C896F mov ebp, eax
    c.eax = c.esp + 0x48u;  // 005C8971 lea eax, [esp+0x48]
    Push(c, 0xD786B4Cu);  // 005C8975 push 0xD786B4C
    Push(c, c.eax);  // 005C897A push eax
    CallAt(c, R32(0x9221C4u), 0x005C8981);  // 005C897B call [0x009221C4]
    c.esp = c.esp + 0x18u;  // 005C8981 add esp, 0x18
    Push(c, 0x83AB98u);  // 005C8984 push 0x83AB98
    c.ecx = c.esp + 0x10u;  // 005C8989 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005C898D mov edi, eax
    CallAt(c, 0x0011EB50, 0x005C8994);  // 005C898F call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 005C8994 lea ecx, [esp+0x1C]
    Push(c, c.edi);  // 005C8998 push edi
    Push(c, c.ecx);  // 005C8999 push ecx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005C899A mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x922B20u), 0x005C89A5);  // 005C899F call [0x00922B20]
    c.edx = R32(c.eax);  // 005C89A5 mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 005C89A7 mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 005C89AB mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 005C89AE mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005C89B2 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 005C89B5 push 0x00
    c.eax = c.esp + 0x1Cu;  // 005C89B7 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005C89BB push eax
    c.ecx = c.esp + 0x1Cu;  // 005C89BC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005C89C0 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 005C89C1 mov [esp+0x2C], edx
    CallAt(c, R32(0x9222F0u), 0x005C89CB);  // 005C89C5 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005C89CB add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005C89CE lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005C89D2 mov esi, eax
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 005C89D4 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x005C89DE);  // 005C89D9 call 0x0011D640
    Push(c, 0x80A38Cu);  // 005C89DE push 0x80A38C
    c.ecx = c.esp + 0x10u;  // 005C89E3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005C89EC);  // 005C89E7 call 0x0011EB50
    Push(c, c.ebp);  // 005C89EC push ebp
    c.edx = c.esp + 0x10u;  // 005C89ED lea edx, [esp+0x10]
    Push(c, c.edx);  // 005C89F1 push edx
    Push(c, c.esi);  // 005C89F2 push esi
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 005C89F3 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x922548u), 0x005C89FE);  // 005C89F8 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005C89FE add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 005C8A01 lea ecx, [esp+0x0C]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 005C8A05 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x005C8A0F);  // 005C8A0A call 0x0011D640
    c.eax = c.esp + 0x1Cu;  // 005C8A0F lea eax, [esp+0x1C]
    Push(c, c.edi);  // 005C8A13 push edi
    Push(c, c.eax);  // 005C8A14 push eax
    CallAt(c, R32(0x922BA0u), 0x005C8A1B);  // 005C8A15 call [0x00922BA0]
    c.edx = R32(c.eax);  // 005C8A1B mov edx, [eax]
    Push(c, c.ecx);  // 005C8A1D push ecx
    c.ecx = c.esp;  // 005C8A1E mov ecx, esp
    W32(c.ecx, c.edx);  // 005C8A20 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 005C8A22 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005C8A25 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 005C8A28 mov [ecx+0x04], edx
    Push(c, c.esi);  // 005C8A2B push esi
    W32(c.ecx + 0x8u, c.eax);  // 005C8A2C mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x005C8A35);  // 005C8A2F call [0x00922BA4]
    Push(c, 0xCu);  // 005C8A35 push 0x0C
    CallAt(c, R32(0x922928u), 0x005C8A3D);  // 005C8A37 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 005C8A3D add esp, 0x14
    if (c.eax != 0) {  // 005C8A42 jz 0x005C8A56
        W32(c.eax, 0x7F5BA0u);  // 005C8A44 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BEF20u);  // 005C8A4A mov dword ptr [eax+0x04], 0x5BEF20
        W32(c.eax + 0x8u, c.esi);  // 005C8A51 mov [eax+0x08], esi
        goto loc_005C8A58;  // 005C8A54 jmp 0x005C8A58
    }
    c.eax = 0u;  // 005C8A56 xor eax, eax
loc_005C8A58:
    Push(c, 0x0u);  // 005C8A58 push 0x00
    Push(c, c.eax);  // 005C8A5A push eax
    Push(c, c.esi);  // 005C8A5B push esi
    Push(c, 0x0u);  // 005C8A5C push 0x00
    Push(c, 0x0u);  // 005C8A5E push 0x00
    Push(c, 0x0u);  // 005C8A60 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C8A68);  // 005C8A62 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005C8A68 add esp, 0x18
    c.ecx = c.esp + 0x38u;  // 005C8A6B lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 005C8A6F mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C8A7C);  // 005C8A77 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 005C8A7C mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 005C8A80 pop edi
    c.esi = Pop(c);  // 005C8A81 pop esi
    W32(c.fs_base, c.ecx);  // 005C8A82 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005C8A89 pop ebp
    c.esp = c.esp + 0x28u;  // 005C8A8A add esp, 0x28
    return Ret(c);  // 005C8A8D ret
}

// BroLvl_gela_GetEntArray_FindZoneAndWait_WaitOnObject_5BD800_ent_event0_cruisers (005C8CA0): calls Scr_GetEntArray ("ent_event0_cruisers"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_bunkers"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); threads of BroLvl_gela_FarCruiser; in an SEH frame, its script strings released
void BroLvl_gela_GetEntArray_FindZoneAndWait_WaitOnObject_5BD800_ent_event0_cruisers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005C8CA0 push 0xFFFFFFFF
    Push(c, 0x34FA91u);  // 005C8CA2 push 0x34FA91
    c.eax = R32(c.fs_base);  // 005C8CA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C8CAD push eax
    W32(c.fs_base, c.esp);  // 005C8CAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005C8CB5 sub esp, 0x10
    Push(c, c.ebx);  // 005C8CB8 push ebx
    Push(c, c.ebp);  // 005C8CB9 push ebp
    c.ebx = 0u;  // 005C8CBA xor ebx, ebx
    Push(c, c.esi);  // 005C8CBC push esi
    Push(c, c.edi);  // 005C8CBD push edi
    W32(c.esp + 0x14u, c.ebx);  // 005C8CBE mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005C8CC2 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005C8CC6 mov [esp+0x1C], ebx
    Push(c, 0x80A3C0u);  // 005C8CCA push 0x80A3C0
    c.ecx = c.esp + 0x14u;  // 005C8CCF lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebx);  // 005C8CD3 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x005C8CDC);  // 005C8CD7 call 0x0011EB50
    Push(c, c.ebx);  // 005C8CDC push ebx
    c.ecx = c.esp + 0x18u;  // 005C8CDD lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005C8CE1 push ecx
    c.eax = 0x2D36ED4Eu;  // 005C8CE2 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005C8CE7 push eax
    c.edx = c.esp + 0x1Cu;  // 005C8CE8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005C8CEC push edx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005C8CED mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x005C8CF7);  // 005C8CF2 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005C8CF7 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005C8CFA lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005C8CFE mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x005C8D07);  // 005C8D02 call 0x0011D640
    Push(c, c.ecx);  // 005C8D07 push ecx
    c.ecx = c.esp;  // 005C8D08 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005C8D0A mov [esp+0x14], esp
    Push(c, 0x80A3B0u);  // 005C8D0E push 0x80A3B0
    CallAt(c, 0x0011EB50, 0x005C8D18);  // 005C8D13 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005C8D1D);  // 005C8D18 call 0x005BD800
    c.ecx = R32(c.esp + 0x20u);  // 005C8D1D mov ecx, [esp+0x20]
    c.ebp = c.eax;  // 005C8D21 mov ebp, eax
    c.eax = 0u;  // 005C8D23 xor eax, eax
    c.esp = c.esp + 0x4u;  // 005C8D25 add esp, 0x04
    c.esi = 0u;  // 005C8D28 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005C8D2C setnle al
    if (c.eax == c.ebx) goto loc_005C8D9F;  // 005C8D31 jz 0x005C8D9F
loc_005C8D33:
    if (c.esi < c.ecx) {  // 005C8D35 jnb 0x005C8D40
        c.eax = R32(c.esp + 0x14u);  // 005C8D37 mov eax, [esp+0x14]
        c.eax = c.eax + c.esi * 4;  // 005C8D3B lea eax, [eax+esi*4]
        goto loc_005C8D58;  // 005C8D3E jmp 0x005C8D58
    }
    c.eax = c.esi + 0x1u;  // 005C8D40 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005C8D43 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005C8D46 push ecx
    Push(c, c.eax);  // 005C8D47 push eax
    c.ecx = c.esp + 0x1Cu;  // 005C8D48 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005C8D51);  // 005C8D4C call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005C8D51 mov edx, [esp+0x14]
    c.eax = c.edx + c.esi * 4;  // 005C8D55 lea eax, [edx+esi*4]
loc_005C8D58:
    c.edi = R32(c.eax);  // 005C8D58 mov edi, [eax]
    Push(c, 0x10u);  // 005C8D5A push 0x10
    CallAt(c, R32(0x922928u), 0x005C8D62);  // 005C8D5C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005C8D62 add esp, 0x04
    if (c.eax != c.ebx) {  // 005C8D67 jz 0x005C8D7E
        W32(c.eax, 0x808BF4u);  // 005C8D69 mov dword ptr [eax], 0x808BF4
        W32(c.eax + 0x4u, 0x5BE3A0u);  // 005C8D6F mov dword ptr [eax+0x04], 0x5BE3A0
        W32(c.eax + 0x8u, c.edi);  // 005C8D76 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebp);  // 005C8D79 mov [eax+0x0C], ebp
        goto loc_005C8D80;  // 005C8D7C jmp 0x005C8D80
    }
    c.eax = 0u;  // 005C8D7E xor eax, eax
loc_005C8D80:
    Push(c, c.ebx);  // 005C8D80 push ebx
    Push(c, c.eax);  // 005C8D81 push eax
    Push(c, c.edi);  // 005C8D82 push edi
    Push(c, c.ebx);  // 005C8D83 push ebx
    Push(c, c.ebx);  // 005C8D84 push ebx
    Push(c, c.ebx);  // 005C8D85 push ebx
    CallAt(c, R32(0x92216Cu), 0x005C8D8C);  // 005C8D86 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 005C8D8C mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 005C8D90 add esp, 0x18
    c.esi = c.esi + 1u;  // 005C8D93 inc esi
    c.eax = 0u;  // 005C8D94 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005C8D98 setl al
    if (c.eax != c.ebx) goto loc_005C8D33;  // 005C8D9D jnz 0x005C8D33
loc_005C8D9F:
    c.eax = R32(c.esp + 0x14u);  // 005C8D9F mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005C8DA5 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 005C8DAD jz 0x005C8DB8
        Push(c, c.eax);  // 005C8DAF push eax
        CallAt(c, 0x002F5E10, 0x005C8DB5);  // 005C8DB0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005C8DB5 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 005C8DB8 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 005C8DBC pop edi
    c.esi = Pop(c);  // 005C8DBD pop esi
    c.ebp = Pop(c);  // 005C8DBE pop ebp
    W32(c.fs_base, c.ecx);  // 005C8DBF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005C8DC6 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005C8DC7 add esp, 0x1C
    return Ret(c);  // 005C8DCA ret
}

// BroLvl_gela_GetNode_ScrWait_NotifyName_targetname (005D2920): calls the script interface's GScr_GetNode ("targetname", "event9_balc3_death_node"), ScrWait_NotifyName ("goal"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), the script interface's GScr_Delete, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x28 of an object it holds (the level object for a notify); threads of BroLvl_gela_Event9ThirdBalcony; in an SEH frame, its script strings released
void BroLvl_gela_GetNode_ScrWait_NotifyName_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D2920 push 0xFFFFFFFF
    Push(c, 0x35063Bu);  // 005D2922 push 0x35063B
    c.eax = R32(c.fs_base);  // 005D2927 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D292D push eax
    W32(c.fs_base, c.esp);  // 005D292E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005D2935 sub esp, 0x0C
    Push(c, c.esi);  // 005D2938 push esi
    Push(c, 0x82DDA8u);  // 005D2939 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 005D293E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005D2947);  // 005D2942 call 0x0011EB50
    Push(c, 0x80B3CCu);  // 005D2947 push 0x80B3CC
    c.ecx = c.esp + 0x8u;  // 005D294C lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0x0u);  // 005D2950 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x005D295D);  // 005D2958 call 0x0011EB50
    Push(c, 0x0u);  // 005D295D push 0x00
    Push(c, 0x0u);  // 005D295F push 0x00
    c.eax = c.esp + 0x10u;  // 005D2961 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005D2965 push eax
    c.ecx = c.esp + 0x10u;  // 005D2966 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005D296A push ecx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 005D296B mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221CCu), 0x005D2976);  // 005D2970 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005D2976 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0xCu, c.eax);  // 005D297C mov [esp+0x0C], eax
    if (ua == ub) {  // 005D2980 jnz 0x005D298A
        W32(c.esp + 0xCu, 0x0u);  // 005D2982 mov dword ptr [esp+0x0C], 0x00
    }
    c.ecx = c.esp + 0x4u;  // 005D298A lea ecx, [esp+0x04]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 005D298E mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x005D2998);  // 005D2993 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005D2998 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005D299C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D29A9);  // 005D29A4 call 0x0011D640
    c.esi = R32(c.esp + 0x20u);  // 005D29A9 mov esi, [esp+0x20]
    Push(c, 0x83AD18u);  // 005D29AD push 0x83AD18
    Push(c, c.ecx);  // 005D29B2 push ecx
    c.eax = c.esp;  // 005D29B3 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005D29B5 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 005D29B9 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005D29C0);  // 005D29BB call 0x0011E750
    Push(c, 0x3FF33333u);  // 005D29C0 push 0x3FF33333
    CallAt(c, R32(0x922230u), 0x005D29CB);  // 005D29C5 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83F1D4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005D29CB fadd [0x0083F1D4]
    c.esp = c.esp + 0x8u;  // 005D29D1 add esp, 0x08
    FstpF(c, c.esp);  // 005D29D4 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005D29DC);  // 005D29D7 call 0x0011E4F0
    c.edx = c.esp + 0x10u;  // 005D29DC lea edx, [esp+0x10]
    Push(c, c.edx);  // 005D29E0 push edx
    Push(c, c.esi);  // 005D29E1 push esi
    CallAt(c, R32(0x922688u), 0x005D29E8);  // 005D29E2 call [0x00922688]
    c.esp = c.esp + 0xCu;  // 005D29E8 add esp, 0x0C
    Push(c, 0x83AD18u);  // 005D29EB push 0x83AD18
    Push(c, c.ecx);  // 005D29F0 push ecx
    c.eax = c.esp;  // 005D29F1 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005D29F3 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 005D29F7 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005D29FE);  // 005D29F9 call 0x0011E750
    Push(c, c.esi);  // 005D29FE push esi
    CallAt(c, R32(0x922540u), 0x005D2A05);  // 005D29FF call [0x00922540]
    c.eax = R32(0x921EBCu);  // 005D2A05 mov eax, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005D2A0A add esp, 0x0C
    if (c.eax != 0) {  // 005D2A0F jz 0x005D2A16
        c.eax = c.eax + 0x4u;  // 005D2A11 add eax, 0x04
        goto loc_005D2A18;  // 005D2A14 jmp 0x005D2A18
    }
    c.eax = 0u;  // 005D2A16 xor eax, eax
loc_005D2A18:
    c.esi = R32(c.eax);  // 005D2A18 mov esi, [eax]
    Push(c, 0xCu);  // 005D2A1A push 0x0C
    CallAt(c, R32(0x922928u), 0x005D2A22);  // 005D2A1C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D2A22 add esp, 0x04
    if (c.eax != 0) {  // 005D2A27 jz 0x005D2A3B
        W32(c.eax, 0x7F5BA0u);  // 005D2A29 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D26E0u);  // 005D2A2F mov dword ptr [eax+0x04], 0x5D26E0
        W32(c.eax + 0x8u, c.esi);  // 005D2A36 mov [eax+0x08], esi
        goto loc_005D2A3D;  // 005D2A39 jmp 0x005D2A3D
    }
    c.eax = 0u;  // 005D2A3B xor eax, eax
loc_005D2A3D:
    Push(c, 0x0u);  // 005D2A3D push 0x00
    Push(c, c.eax);  // 005D2A3F push eax
    Push(c, c.esi);  // 005D2A40 push esi
    Push(c, 0x0u);  // 005D2A41 push 0x00
    Push(c, 0x0u);  // 005D2A43 push 0x00
    Push(c, 0x0u);  // 005D2A45 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D2A4D);  // 005D2A47 call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 005D2A4D mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 005D2A51 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 005D2A54 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005D2A5B pop esi
    c.esp = c.esp + 0x18u;  // 005D2A5C add esp, 0x18
    return Ret(c);  // 005D2A5F ret
}

// BroLvl_gela_EndOnString_EndOn_reached_end_node (005D6230): calls Scr_EndOnString ("reached_end_node"), the script interface's Scr_EndOn, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_UseAnimTree ("gela_dukw"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_SetFlaggedAnimKnobAll, Scr_WaitTillArgs; threads of BroLvl_gela_DukwBowSplash; in an SEH frame, its script strings released
void BroLvl_gela_EndOnString_EndOn_reached_end_node(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005D6230 push 0xFFFFFFFF
    Push(c, 0x350A6Fu);  // 005D6232 push 0x350A6F
    c.eax = R32(c.fs_base);  // 005D6237 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D623D push eax
    W32(c.fs_base, c.esp);  // 005D623E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005D6245 push ecx
    Push(c, c.ebx);  // 005D6246 push ebx
    Push(c, c.ebp);  // 005D6247 push ebp
    Push(c, c.esi);  // 005D6248 push esi
    c.esi = R32(c.esp + 0x20u);  // 005D6249 mov esi, [esp+0x20]
    Push(c, c.edi);  // 005D624D push edi
    Push(c, 0x83ABFCu);  // 005D624E push 0x83ABFC
    Push(c, c.ecx);  // 005D6253 push ecx
    c.eax = c.esp;  // 005D6254 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005D6256 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005D625A mov [eax], esi
    CallAt(c, 0x0011D930, 0x005D6261);  // 005D625C call 0x0011D930
    Push(c, 0x25C145F6u);  // 005D6261 push 0x25C145F6
    Push(c, c.esi);  // 005D6266 push esi
    CallAt(c, R32(0x922188u), 0x005D626D);  // 005D6267 call [0x00922188]
    Push(c, 0x3F800000u);  // 005D626D push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005D6278);  // 005D6272 call [0x00922230]
    FstpF(c, c.esp + 0x10u);  // 005D6278 fstp [esp+0x10]
    c.esp = c.esp + 0x10u;  // 005D627C add esp, 0x10
    CallAt(c, 0x0011E4F0, 0x005D6284);  // 005D627F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005D6284 add esp, 0x04
    Push(c, 0x808B9Cu);  // 005D6287 push 0x808B9C
    c.ecx = c.esp + 0x28u;  // 005D628C lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005D6295);  // 005D6290 call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 005D6295 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005D6299 push eax
    Push(c, c.esi);  // 005D629A push esi
    W32(c.esp + 0x24u, 0x0u);  // 005D629B mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9225F0u), 0x005D62A9);  // 005D62A3 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005D62A9 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 005D62AC lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005D62B0 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D62BD);  // 005D62B8 call 0x0011D640
    c.ebp = R32(0x8C992Cu);  // 005D62BD mov ebp, [0x008C992C]
    Push(c, 0xCu);  // 005D62C3 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D62CB);  // 005D62C5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D62CB add esp, 0x04
    if (c.eax != 0) {  // 005D62D0 jz 0x005D62E4
        W32(c.eax, 0x7F5BA0u);  // 005D62D2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C8350u);  // 005D62D8 mov dword ptr [eax+0x04], 0x5C8350
        W32(c.eax + 0x8u, c.esi);  // 005D62DF mov [eax+0x08], esi
        goto loc_005D62E6;  // 005D62E2 jmp 0x005D62E6
    }
    c.eax = 0u;  // 005D62E4 xor eax, eax
loc_005D62E6:
    Push(c, 0x0u);  // 005D62E6 push 0x00
    Push(c, c.eax);  // 005D62E8 push eax
    Push(c, c.esi);  // 005D62E9 push esi
    Push(c, 0x0u);  // 005D62EA push 0x00
    Push(c, 0x0u);  // 005D62EC push 0x00
    Push(c, 0x0u);  // 005D62EE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D62F6);  // 005D62F0 call [0x0092216C]
    Push(c, 0xCu);  // 005D62F6 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D62FE);  // 005D62F8 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005D62FE add esp, 0x1C
    if (c.eax != 0) {  // 005D6303 jz 0x005D6317
        W32(c.eax, 0x7F5BA0u);  // 005D6305 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BDEB0u);  // 005D630B mov dword ptr [eax+0x04], 0x5BDEB0
        W32(c.eax + 0x8u, c.esi);  // 005D6312 mov [eax+0x08], esi
        goto loc_005D6319;  // 005D6315 jmp 0x005D6319
    }
    c.eax = 0u;  // 005D6317 xor eax, eax
loc_005D6319:
    Push(c, 0x0u);  // 005D6319 push 0x00
    Push(c, c.eax);  // 005D631B push eax
    Push(c, c.esi);  // 005D631C push esi
    Push(c, 0x0u);  // 005D631D push 0x00
    Push(c, 0x0u);  // 005D631F push 0x00
    Push(c, 0x0u);  // 005D6321 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D6329);  // 005D6323 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005D6329 add esp, 0x18
    c.edi = 0x199A4u;  // 005D632C mov edi, 0x199A4
    c.ebx = 0xADC1542Du;  // 005D6331 mov ebx, 0xADC1542D
    goto loc_005D6340;  // 005D6336 jmp 0x005D6340
loc_005D6340:
    c.ecx = R32(0x8C9914u);  // 005D6340 mov ecx, [0x008C9914]
    Push(c, 0x1u);  // 005D6346 push 0x01
    Push(c, 0x3F800000u);  // 005D6348 push 0x3F800000
    Push(c, 0x3F800000u);  // 005D634D push 0x3F800000
    Push(c, 0x3F800000u);  // 005D6352 push 0x3F800000
    Push(c, c.ecx);  // 005D6357 push ecx
    Push(c, c.ebp);  // 005D6358 push ebp
    Push(c, 0xADC1542Du);  // 005D6359 push 0xADC1542D
    Push(c, c.esi);  // 005D635E push esi
    CallAt(c, R32(0x9225E4u), 0x005D6365);  // 005D635F call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 005D6365 add esp, 0x1C
    c.eax = c.esp;  // 005D6368 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005D636A mov [esp+0x28], esp
    Push(c, c.ecx);  // 005D636E push ecx
    W32(c.eax, 0x0u);  // 005D636F mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 005D6375 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005D6377 mov [esp+0x2C], esp
    Push(c, c.edi);  // 005D637B push edi
    Push(c, c.ebx);  // 005D637C push ebx
    Push(c, c.ecx);  // 005D637D push ecx
    W32(c.eax, 0x0u);  // 005D637E mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 005D6384 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005D6386 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 005D638A mov [eax], esi
    CallAt(c, 0x0011E650, 0x005D6391);  // 005D638C call 0x0011E650
    c.esp = c.esp + 0x14u;  // 005D6391 add esp, 0x14
    goto loc_005D6340;  // 005D6394 jmp 0x005D6340
}

// BroLvl_gela_DynArray_Resize_Ent_SetSightFlags_trig_evnt03_trenchA (005D9A16): calls DynArray_Resize, the script interface's Ent_SetSightFlags, BroLvl_gela_WaitTriggerOff ("trig_evnt03_trenchA"), BroLvl_gela_GetEntArray_RotateTo_5BDE20 ("door_event03_1"), the script interface's Scr_QueueNotify, BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone04", "gela_zone01") (notify hashes 0x8BAA2E62, 0xFFFFFFFF); in an SEH frame, its script strings released
void BroLvl_gela_DynArray_Resize_Ent_SetSightFlags_trig_evnt03_trenchA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 005D9A16 lea esp, [esp]
    c.ecx = c.ecx;  // 005D9A1D lea ecx, [ecx]
loc_005D9A20:
    c.eax = R32(c.ecx + 0x8B4u);  // 005D9A20 mov eax, [ecx+0x8B4]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x8ACu;  // 005D9A28 lea edi, [ecx+0x8AC]
    if (ua < ub) {  // 005D9A2E jnb 0x005D9A37
        c.eax = R32(c.edi);  // 005D9A30 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005D9A32 lea eax, [eax+esi*4]
        goto loc_005D9A4B;  // 005D9A35 jmp 0x005D9A4B
    }
    c.eax = c.esi + 0x1u;  // 005D9A37 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005D9A3A lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005D9A3D push ecx
    Push(c, c.eax);  // 005D9A3E push eax
    c.ecx = c.edi;  // 005D9A3F mov ecx, edi
    CallAt(c, 0x00015A90, 0x005D9A46);  // 005D9A41 call 0x00015A90
    c.edx = R32(c.edi);  // 005D9A46 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005D9A48 lea eax, [edx+esi*4]
loc_005D9A4B:
    c.eax = R32(c.eax);  // 005D9A4B mov eax, [eax]
    Push(c, 0x0u);  // 005D9A4D push 0x00
    Push(c, 0x1u);  // 005D9A4F push 0x01
    Push(c, 0x0u);  // 005D9A51 push 0x00
    Push(c, c.eax);  // 005D9A53 push eax
    CallAt(c, R32(0x9223A0u), 0x005D9A5A);  // 005D9A54 call [0x009223A0]
    c.ecx = R32(0x921EBCu);  // 005D9A5A mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005D9A60 mov eax, [ecx+0x8B4]
    c.esp = c.esp + 0x10u;  // 005D9A66 add esp, 0x10
    c.edx = 0u;  // 005D9A69 xor edx, edx
    c.esi = c.esi + 1u;  // 005D9A6B inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005D9A6E setl dl
    c.eax = c.edx;  // 005D9A71 mov eax, edx
    if (c.eax != 0) goto loc_005D9A20;  // 005D9A75 jnz 0x005D9A20
    Push(c, c.ecx);  // 005D9A77 push ecx
    c.ecx = c.esp;  // 005D9A78 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005D9A7A mov [esp+0x0C], esp
    Push(c, 0x80BBC8u);  // 005D9A7E push 0x80BBC8
    CallAt(c, 0x0011EB50, 0x005D9A88);  // 005D9A83 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005D9A8D);  // 005D9A88 call 0x005BD600
    c.eax = R32(0x921EBCu);  // 005D9A8D mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005D9A92 add esp, 0x04
    if (c.eax != 0) {  // 005D9A97 jz 0x005D9A9E
        c.esi = c.eax + 0x4u;  // 005D9A99 lea esi, [eax+0x04]
        goto loc_005D9AA0;  // 005D9A9C jmp 0x005D9AA0
    }
    c.esi = 0u;  // 005D9A9E xor esi, esi
loc_005D9AA0:
    c.xmm[0] = X86Xmm{};  // 005D9AA0 xorps xmm0, xmm0
    c.esp = c.esp - 0xCu;  // 005D9AA3 sub esp, 0x0C
    c.eax = c.esp;  // 005D9AA6 mov eax, esp
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005D9AA8 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 005D9AAE mov ecx, [esp+0x1C]
    W32(c.eax, c.ecx);  // 005D9AB2 mov [eax], ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005D9AB4 movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 005D9ABA mov edx, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005D9ABE movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 005D9AC4 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 005D9AC8 push ecx
    W32(c.eax + 0x4u, c.edx);  // 005D9AC9 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 005D9ACC mov [eax+0x08], ecx
    c.ecx = c.esp;  // 005D9ACF mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D9AD1 mov [esp+0x18], esp
    Push(c, 0x80BBB8u);  // 005D9AD5 push 0x80BBB8
    CallAt(c, 0x0011EB50, 0x005D9ADF);  // 005D9ADA call 0x0011EB50
    c.edx = R32(c.esi);  // 005D9ADF mov edx, [esi]
    Push(c, c.ecx);  // 005D9AE1 push ecx
    c.eax = c.esp;  // 005D9AE2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D9AE4 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005D9AE8 mov [eax], edx
    CallAt(c, 0x005BDE20, 0x005D9AEF);  // 005D9AEA call 0x005BDE20
    c.eax = R32(0x921EBCu);  // 005D9AEF mov eax, [0x00921EBC]
    c.esp = c.esp + 0x14u;  // 005D9AF4 add esp, 0x14
    if (c.eax != 0) {  // 005D9AF9 jz 0x005D9B00
        c.eax = c.eax + 0x4u;  // 005D9AFB add eax, 0x04
        goto loc_005D9B02;  // 005D9AFE jmp 0x005D9B02
    }
    c.eax = 0u;  // 005D9B00 xor eax, eax
loc_005D9B02:
    c.eax = R32(c.eax);  // 005D9B02 mov eax, [eax]
    Push(c, 0x8BAA2E62u);  // 005D9B04 push 0x8BAA2E62
    Push(c, c.eax);  // 005D9B09 push eax
    CallAt(c, R32(0x9221A4u), 0x005D9B10);  // 005D9B0A call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 005D9B10 add esp, 0x04
    c.ecx = c.esp;  // 005D9B13 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005D9B15 mov [esp+0x0C], esp
    Push(c, 0x80BBACu);  // 005D9B19 push 0x80BBAC
    CallAt(c, 0x0011EB50, 0x005D9B23);  // 005D9B1E call 0x0011EB50
    Push(c, c.ecx);  // 005D9B23 push ecx
    c.ecx = c.esp;  // 005D9B24 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005D9B26 mov [esp+0x14], esp
    Push(c, 0x80BBA0u);  // 005D9B2A push 0x80BBA0
    W32(c.esp + 0x30u, 0x0u);  // 005D9B2F mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011EB50, 0x005D9B3C);  // 005D9B37 call 0x0011EB50
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 005D9B3C mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x005BD8D0, 0x005D9B49);  // 005D9B44 call 0x005BD8D0
    c.ecx = R32(c.esp + 0x24u);  // 005D9B49 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005D9B4D add esp, 0x08
    c.edi = Pop(c);  // 005D9B50 pop edi
    W32(c.fs_base, c.ecx);  // 005D9B51 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005D9B58 pop esi
    c.esp = c.esp + 0x20u;  // 005D9B59 add esp, 0x20
    return Ret(c);  // 005D9B5C ret
}

// BroLvl_gela_GetAI_RandomFloat_axis (005DC4F0): calls the script interface's GScr_GetAI ("axis"), the script interface's Scr_RandomFloat, Scr_Wait, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; sets to 1 the bytes +0x30, +0x0C of an object it holds (the level object for a notify); threads of BroLvl_gela_RandomBoneHits; in an SEH frame, its script strings released
void BroLvl_gela_GetAI_RandomFloat_axis(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005DC4F0 push 0xFFFFFFFF
    Push(c, 0x3510A8u);  // 005DC4F2 push 0x3510A8
    c.eax = R32(c.fs_base);  // 005DC4F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DC4FD push eax
    W32(c.fs_base, c.esp);  // 005DC4FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005DC505 sub esp, 0x10
    Push(c, c.ebx);  // 005DC508 push ebx
    Push(c, c.ebp);  // 005DC509 push ebp
    c.ebx = 0u;  // 005DC50A xor ebx, ebx
    Push(c, c.esi);  // 005DC50C push esi
    Push(c, c.edi);  // 005DC50D push edi
    W32(c.esp + 0x14u, c.ebx);  // 005DC50E mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005DC512 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005DC516 mov [esp+0x1C], ebx
    Push(c, 0x83208Cu);  // 005DC51A push 0x83208C
    c.ecx = c.esp + 0x14u;  // 005DC51F lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebx);  // 005DC523 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x005DC52C);  // 005DC527 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 005DC52C lea eax, [esp+0x10]
    Push(c, c.eax);  // 005DC530 push eax
    c.ecx = c.esp + 0x18u;  // 005DC531 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005DC535 push ecx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 005DC536 mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9223D0u), 0x005DC541);  // 005DC53B call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 005DC541 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005DC544 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005DC548 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x005DC551);  // 005DC54C call 0x0011D640
    c.edx = R32(c.esp + 0x1Cu);  // 005DC551 mov edx, [esp+0x1C]
    c.eax = 0u;  // 005DC555 xor eax, eax
    c.esi = 0u;  // 005DC557 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 005DC55B setnle al
    if (c.eax == c.ebx) goto loc_005DC60C;  // 005DC560 jz 0x005DC60C
    LoadSS(c, 0, R32(0x83EB20u));  // 005DC566 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005DC56E movss [esp+0x10], xmm0
    c.ebp = R32(c.esp + 0x10u);  // 005DC574 mov ebp, [esp+0x10]
    goto loc_005DC580;  // 005DC578 jmp 0x005DC580
loc_005DC580:
    Push(c, 0x3E99999Au);  // 005DC580 push 0x3E99999A
    CallAt(c, R32(0x922230u), 0x005DC58B);  // 005DC585 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC44u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005DC58B fadd [0x0083EC44]
    FstpF(c, c.esp);  // 005DC591 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005DC599);  // 005DC594 call 0x0011E4F0
    c.eax = R32(c.esp + 0x20u);  // 005DC599 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 005DC59D add esp, 0x04
    if (c.esi >= c.eax) {  // 005DC5A2 jb 0x005DC5B5
        c.eax = c.esi + 0x1u;  // 005DC5A4 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 005DC5A7 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005DC5AA push ecx
        Push(c, c.eax);  // 005DC5AB push eax
        c.ecx = c.esp + 0x1Cu;  // 005DC5AC lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005DC5B5);  // 005DC5B0 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x14u);  // 005DC5B5 mov edx, [esp+0x14]
    c.edi = R32(c.edx + c.esi * 4);  // 005DC5B9 mov edi, [edx+esi*4]
    c.eax = c.edx + c.esi * 4;  // 005DC5BC lea eax, [edx+esi*4]
    Push(c, 0x14u);  // 005DC5BF push 0x14
    CallAt(c, R32(0x922928u), 0x005DC5C7);  // 005DC5C1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DC5C7 add esp, 0x04
    if (c.eax != c.ebx) {  // 005DC5CC jz 0x005DC5E7
        W32(c.eax, 0x7F8FA0u);  // 005DC5CE mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x4u, 0x5D2020u);  // 005DC5D4 mov dword ptr [eax+0x04], 0x5D2020
        W32(c.eax + 0x8u, c.edi);  // 005DC5DB mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 005DC5DE mov byte ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, c.ebp);  // 005DC5E2 mov [eax+0x10], ebp
        goto loc_005DC5E9;  // 005DC5E5 jmp 0x005DC5E9
    }
    c.eax = 0u;  // 005DC5E7 xor eax, eax
loc_005DC5E9:
    Push(c, c.ebx);  // 005DC5E9 push ebx
    Push(c, c.eax);  // 005DC5EA push eax
    Push(c, c.edi);  // 005DC5EB push edi
    Push(c, c.ebx);  // 005DC5EC push ebx
    Push(c, c.ebx);  // 005DC5ED push ebx
    Push(c, c.ebx);  // 005DC5EE push ebx
    CallAt(c, R32(0x92216Cu), 0x005DC5F5);  // 005DC5EF call [0x0092216C]
    c.edx = R32(c.esp + 0x34u);  // 005DC5F5 mov edx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 005DC5F9 add esp, 0x18
    c.esi = c.esi + 1u;  // 005DC5FC inc esi
    c.eax = 0u;  // 005DC5FD xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 005DC601 setl al
    if (c.eax != c.ebx) goto loc_005DC580;  // 005DC606 jnz 0x005DC580
loc_005DC60C:
    c.eax = R32(c.esp + 0x14u);  // 005DC60C mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005DC612 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 005DC61A jz 0x005DC625
        Push(c, c.eax);  // 005DC61C push eax
        CallAt(c, 0x002F5E10, 0x005DC622);  // 005DC61D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005DC622 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 005DC625 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 005DC629 pop edi
    c.esi = Pop(c);  // 005DC62A pop esi
    c.ebp = Pop(c);  // 005DC62B pop ebp
    W32(c.fs_base, c.ecx);  // 005DC62C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005DC633 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005DC634 add esp, 0x1C
    return Ret(c);  // 005DC637 ret
}

// BroLvl_gela_GetAI_RandomFloat_axis_5DD1C0 (005DD1C0): calls the script interface's GScr_GetAI ("axis"), the script interface's Scr_RandomFloat, Scr_Wait, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; sets to 1 the bytes +0x30, +0x0C of an object it holds (the level object for a notify); threads of BroLvl_gela_RandomBoneHits_2; in an SEH frame, its script strings released (the same code as BroLvl_gela_GetAI_RandomFloat_axis, 0x005DC4F0, of GELA)
void BroLvl_gela_GetAI_RandomFloat_axis_5DD1C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005DD1C0 push 0xFFFFFFFF
    Push(c, 0x351150u);  // 005DD1C2 push 0x351150
    c.eax = R32(c.fs_base);  // 005DD1C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DD1CD push eax
    W32(c.fs_base, c.esp);  // 005DD1CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005DD1D5 sub esp, 0x10
    Push(c, c.ebx);  // 005DD1D8 push ebx
    Push(c, c.ebp);  // 005DD1D9 push ebp
    c.ebx = 0u;  // 005DD1DA xor ebx, ebx
    Push(c, c.esi);  // 005DD1DC push esi
    Push(c, c.edi);  // 005DD1DD push edi
    W32(c.esp + 0x14u, c.ebx);  // 005DD1DE mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005DD1E2 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005DD1E6 mov [esp+0x1C], ebx
    Push(c, 0x83208Cu);  // 005DD1EA push 0x83208C
    c.ecx = c.esp + 0x14u;  // 005DD1EF lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebx);  // 005DD1F3 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x005DD1FC);  // 005DD1F7 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 005DD1FC lea eax, [esp+0x10]
    Push(c, c.eax);  // 005DD200 push eax
    c.ecx = c.esp + 0x18u;  // 005DD201 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005DD205 push ecx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 005DD206 mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9223D0u), 0x005DD211);  // 005DD20B call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 005DD211 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005DD214 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 005DD218 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x005DD221);  // 005DD21C call 0x0011D640
    c.edx = R32(c.esp + 0x1Cu);  // 005DD221 mov edx, [esp+0x1C]
    c.eax = 0u;  // 005DD225 xor eax, eax
    c.esi = 0u;  // 005DD227 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 005DD22B setnle al
    if (c.eax == c.ebx) goto loc_005DD2DC;  // 005DD230 jz 0x005DD2DC
    LoadSS(c, 0, R32(0x83EB20u));  // 005DD236 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005DD23E movss [esp+0x10], xmm0
    c.ebp = R32(c.esp + 0x10u);  // 005DD244 mov ebp, [esp+0x10]
    goto loc_005DD250;  // 005DD248 jmp 0x005DD250
loc_005DD250:
    Push(c, 0x3E99999Au);  // 005DD250 push 0x3E99999A
    CallAt(c, R32(0x922230u), 0x005DD25B);  // 005DD255 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC44u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005DD25B fadd [0x0083EC44]
    FstpF(c, c.esp);  // 005DD261 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005DD269);  // 005DD264 call 0x0011E4F0
    c.eax = R32(c.esp + 0x20u);  // 005DD269 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 005DD26D add esp, 0x04
    if (c.esi >= c.eax) {  // 005DD272 jb 0x005DD285
        c.eax = c.esi + 0x1u;  // 005DD274 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 005DD277 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005DD27A push ecx
        Push(c, c.eax);  // 005DD27B push eax
        c.ecx = c.esp + 0x1Cu;  // 005DD27C lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005DD285);  // 005DD280 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x14u);  // 005DD285 mov edx, [esp+0x14]
    c.edi = R32(c.edx + c.esi * 4);  // 005DD289 mov edi, [edx+esi*4]
    c.eax = c.edx + c.esi * 4;  // 005DD28C lea eax, [edx+esi*4]
    Push(c, 0x14u);  // 005DD28F push 0x14
    CallAt(c, R32(0x922928u), 0x005DD297);  // 005DD291 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DD297 add esp, 0x04
    if (c.eax != c.ebx) {  // 005DD29C jz 0x005DD2B7
        W32(c.eax, 0x7F8FA0u);  // 005DD29E mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x4u, 0x5D50E0u);  // 005DD2A4 mov dword ptr [eax+0x04], 0x5D50E0
        W32(c.eax + 0x8u, c.edi);  // 005DD2AB mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 005DD2AE mov byte ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, c.ebp);  // 005DD2B2 mov [eax+0x10], ebp
        goto loc_005DD2B9;  // 005DD2B5 jmp 0x005DD2B9
    }
    c.eax = 0u;  // 005DD2B7 xor eax, eax
loc_005DD2B9:
    Push(c, c.ebx);  // 005DD2B9 push ebx
    Push(c, c.eax);  // 005DD2BA push eax
    Push(c, c.edi);  // 005DD2BB push edi
    Push(c, c.ebx);  // 005DD2BC push ebx
    Push(c, c.ebx);  // 005DD2BD push ebx
    Push(c, c.ebx);  // 005DD2BE push ebx
    CallAt(c, R32(0x92216Cu), 0x005DD2C5);  // 005DD2BF call [0x0092216C]
    c.edx = R32(c.esp + 0x34u);  // 005DD2C5 mov edx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 005DD2C9 add esp, 0x18
    c.esi = c.esi + 1u;  // 005DD2CC inc esi
    c.eax = 0u;  // 005DD2CD xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 005DD2D1 setl al
    if (c.eax != c.ebx) goto loc_005DD250;  // 005DD2D6 jnz 0x005DD250
loc_005DD2DC:
    c.eax = R32(c.esp + 0x14u);  // 005DD2DC mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005DD2E2 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 005DD2EA jz 0x005DD2F5
        Push(c, c.eax);  // 005DD2EC push eax
        CallAt(c, 0x002F5E10, 0x005DD2F2);  // 005DD2ED call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005DD2F2 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 005DD2F5 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 005DD2F9 pop edi
    c.esi = Pop(c);  // 005DD2FA pop esi
    c.ebp = Pop(c);  // 005DD2FB pop ebp
    W32(c.fs_base, c.ecx);  // 005DD2FC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005DD303 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005DD304 add esp, 0x1C
    return Ret(c);  // 005DD307 ret
}

// BroLvl_gela_DynArray_Resize_Ent_SetSightFlags_r_zfar (005EAA99): calls DynArray_Resize, the script interface's Ent_SetSightFlags, the script interface's Scr_PlayAmbient, the script interface's GScr_SetCvarInt ("r_zfar"), BroLvl_gela_ExitBeachCleanup, the script interface's GScr_FindZone ("gela_zone01"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObjectNoFlag, BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone07", "gela_zone08"); in an SEH frame, its script strings released
void BroLvl_gela_DynArray_Resize_Ent_SetSightFlags_r_zfar(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 005EAA99 lea esp, [esp]
loc_005EAAA0:
    c.eax = R32(c.ecx + 0x8B4u);  // 005EAAA0 mov eax, [ecx+0x8B4]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x8ACu;  // 005EAAA8 lea edi, [ecx+0x8AC]
    if (ua < ub) {  // 005EAAAE jnb 0x005EAAB7
        c.eax = R32(c.edi);  // 005EAAB0 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005EAAB2 lea eax, [eax+esi*4]
        goto loc_005EAACB;  // 005EAAB5 jmp 0x005EAACB
    }
    c.eax = c.esi + 0x1u;  // 005EAAB7 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005EAABA lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005EAABD push ecx
    Push(c, c.eax);  // 005EAABE push eax
    c.ecx = c.edi;  // 005EAABF mov ecx, edi
    CallAt(c, 0x00015A90, 0x005EAAC6);  // 005EAAC1 call 0x00015A90
    c.edx = R32(c.edi);  // 005EAAC6 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005EAAC8 lea eax, [edx+esi*4]
loc_005EAACB:
    c.eax = R32(c.eax);  // 005EAACB mov eax, [eax]
    Push(c, 0x0u);  // 005EAACD push 0x00
    Push(c, 0x1u);  // 005EAACF push 0x01
    Push(c, 0x0u);  // 005EAAD1 push 0x00
    Push(c, c.eax);  // 005EAAD3 push eax
    CallAt(c, R32(0x9223A0u), 0x005EAADA);  // 005EAAD4 call [0x009223A0]
    c.ecx = R32(0x921EBCu);  // 005EAADA mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005EAAE0 mov eax, [ecx+0x8B4]
    c.esp = c.esp + 0x10u;  // 005EAAE6 add esp, 0x10
    c.edx = 0u;  // 005EAAE9 xor edx, edx
    c.esi = c.esi + 1u;  // 005EAAEB inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005EAAEE setl dl
    c.eax = c.edx;  // 005EAAF1 mov eax, edx
    if (c.eax != 0) goto loc_005EAAA0;  // 005EAAF5 jnz 0x005EAAA0
    Push(c, 0x80BB3Cu);  // 005EAAF7 push 0x80BB3C
    c.ecx = c.esp + 0x10u;  // 005EAAFC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EAB05);  // 005EAB00 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 005EAB05 lea eax, [esp+0x0C]
    Push(c, 0x3F800000u);  // 005EAB09 push 0x3F800000
    Push(c, c.eax);  // 005EAB0E push eax
    W32(c.esp + 0x38u, 0x3u);  // 005EAB0F mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x922310u), 0x005EAB1D);  // 005EAB17 call [0x00922310]
    c.esp = c.esp + 0x8u;  // 005EAB1D add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005EAB20 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.ebp);  // 005EAB24 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x005EAB2D);  // 005EAB28 call 0x0011D640
    Push(c, 0x2000u);  // 005EAB2D push 0x2000
    Push(c, 0x83C34Cu);  // 005EAB32 push 0x83C34C
    CallAt(c, R32(0x9222E8u), 0x005EAB3D);  // 005EAB37 call [0x009222E8]
    c.esp = c.esp + 0x8u;  // 005EAB3D add esp, 0x08
    CallAt(c, 0x005BF920, 0x005EAB45);  // 005EAB40 call 0x005BF920
    Push(c, 0x80BBA0u);  // 005EAB45 push 0x80BBA0
    c.ecx = c.esp + 0x14u;  // 005EAB4A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005EAB53);  // 005EAB4E call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 005EAB53 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005EAB57 push ecx
    W32(c.esp + 0x34u, 0x4u);  // 005EAB58 mov dword ptr [esp+0x34], 0x04
    CallAt(c, R32(0x922494u), 0x005EAB66);  // 005EAB60 call [0x00922494]
    c.esi = c.eax;  // 005EAB66 mov esi, eax
    Push(c, 0xBF800000u);  // 005EAB68 push 0xBF800000
    Push(c, c.esi);  // 005EAB6D push esi
    CallAt(c, R32(0x9224A4u), 0x005EAB74);  // 005EAB6E call [0x009224A4]
    Push(c, c.esi);  // 005EAB74 push esi
    CallAt(c, 0x0011E7C0, 0x005EAB7A);  // 005EAB75 call 0x0011E7C0
    c.esp = c.esp + 0x10u;  // 005EAB7A add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005EAB7D lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 005EAB81 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x005EAB8A);  // 005EAB85 call 0x0011D640
    Push(c, c.ecx);  // 005EAB8A push ecx
    c.ecx = c.esp;  // 005EAB8B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EAB8D mov [esp+0x1C], esp
    Push(c, 0x80BCD4u);  // 005EAB91 push 0x80BCD4
    CallAt(c, 0x0011EB50, 0x005EAB9B);  // 005EAB96 call 0x0011EB50
    Push(c, c.ecx);  // 005EAB9B push ecx
    c.ecx = c.esp;  // 005EAB9C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EAB9E mov [esp+0x1C], esp
    Push(c, 0x808FC4u);  // 005EABA2 push 0x808FC4
    W32(c.esp + 0x3Cu, 0x5u);  // 005EABA7 mov dword ptr [esp+0x3C], 0x05
    CallAt(c, 0x0011EB50, 0x005EABB4);  // 005EABAF call 0x0011EB50
    W32(c.esp + 0x38u, c.ebp);  // 005EABB4 mov [esp+0x38], ebp
    CallAt(c, 0x005BD8D0, 0x005EABBD);  // 005EABB8 call 0x005BD8D0
    c.ecx = R32(c.esp + 0x30u);  // 005EABBD mov ecx, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 005EABC1 add esp, 0x08
    c.edi = Pop(c);  // 005EABC4 pop edi
    c.esi = Pop(c);  // 005EABC5 pop esi
    W32(c.fs_base, c.ecx);  // 005EABC6 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005EABCD pop ebp
    c.esp = c.esp + 0x28u;  // 005EABCE add esp, 0x28
    return Ret(c);  // 005EABD1 ret
}

// BroLvl_gela_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE_tag_passenger1 (005EE8B0): calls HashMap_Index_PROLOGUE_4641E0 ("tag_passenger1", "tag_passenger1"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; sets to 1 the byte +0x5C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE_tag_passenger1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005EE8B0 push 0xFFFFFFFF
    Push(c, 0x351FEDu);  // 005EE8B2 push 0x351FED
    c.eax = R32(c.fs_base);  // 005EE8B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005EE8BD push eax
    W32(c.fs_base, c.esp);  // 005EE8BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 005EE8C5 sub esp, 0x48
    Push(c, c.esi);  // 005EE8C8 push esi
    Push(c, c.edi);  // 005EE8C9 push edi
    Push(c, 0x7FC0BCu);  // 005EE8CA push 0x7FC0BC
    c.ecx = c.esp + 0x10u;  // 005EE8CF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EE8D8);  // 005EE8D3 call 0x0011EB50
    Push(c, 0x7FC0BCu);  // 005EE8D8 push 0x7FC0BC
    c.ecx = c.esp + 0xCu;  // 005EE8DD lea ecx, [esp+0x0C]
    W32(c.esp + 0x5Cu, 0x0u);  // 005EE8E1 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011EB50, 0x005EE8EE);  // 005EE8E9 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005EE8EE mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005EE8F4 lea eax, [esp+0x10]
    c.edi = 0x2D70ABC2u;  // 005EE8F8 mov edi, 0x2D70ABC2
    Push(c, c.eax);  // 005EE8FD push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EE8FE add ecx, 0x19C
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 005EE904 mov byte ptr [esp+0x5C], 0x01
    W32(c.esp + 0x1Cu, c.edi);  // 005EE909 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, 0x86206119u);  // 005EE90D mov dword ptr [esp+0x14], 0x86206119
    CallAt(c, 0x004641E0, 0x005EE91A);  // 005EE915 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 005EE91A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EE91E push ecx
    c.esi = c.eax;  // 005EE91F mov esi, eax
    c.edx = c.esp + 0x14u;  // 005EE921 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005EE925 push edx
    c.ecx = c.esi;  // 005EE926 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EE92D);  // 005EE928 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005EE92D mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005EE930 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005EE936 jnz 0x005EE957
        c.eax = c.esp + 0x18u;  // 005EE938 lea eax, [esp+0x18]
        Push(c, c.eax);  // 005EE93C push eax
        c.ecx = c.esp + 0x14u;  // 005EE93D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005EE941 push ecx
        c.ecx = c.esi;  // 005EE942 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005EE944 mov [esp+0x20], edi
        W32(c.esp + 0x24u, 0x0u);  // 005EE948 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x005EE955);  // 005EE950 call 0x004608A0
        c.eax = R32(c.eax);  // 005EE955 mov eax, [eax]
    }
    c.esi = R32(c.eax + 0xCu);  // 005EE957 mov esi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EE95A movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x60u);  // 005EE962 mov edi, [esp+0x60]
    c.edx = c.esp + 0xCu;  // 005EE966 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005EE96A push edx
    c.eax = c.esp + 0x24u;  // 005EE96B lea eax, [esp+0x24]
    Push(c, c.eax);  // 005EE96F push eax
    Push(c, c.edi);  // 005EE970 push edi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005EE971 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005EE977 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005EE97D movss [esp+0x34], xmm0
    CallAt(c, R32(0x922620u), 0x005EE989);  // 005EE983 call [0x00922620]
    c.ecx = R32(c.esp + 0x2Cu);  // 005EE989 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 005EE98D mov edx, [esp+0x30]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EE991 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x34u);  // 005EE999 mov eax, [esp+0x34]
    W32(c.esp + 0x44u, c.ecx);  // 005EE99D mov [esp+0x44], ecx
    c.ecx = c.esp + 0x14u;  // 005EE9A1 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.edx);  // 005EE9A5 mov [esp+0x48], edx
    Push(c, c.ecx);  // 005EE9A9 push ecx
    c.edx = c.esp + 0x3Cu;  // 005EE9AA lea edx, [esp+0x3C]
    Push(c, c.edx);  // 005EE9AE push edx
    Push(c, c.edi);  // 005EE9AF push edi
    W32(c.esp + 0x58u, c.eax);  // 005EE9B0 mov [esp+0x58], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005EE9B4 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005EE9BA movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005EE9C0 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x005EE9CC);  // 005EE9C6 call [0x0092261C]
    c.ecx = R32(c.esp + 0x48u);  // 005EE9CC mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 005EE9D0 mov edx, [esp+0x4C]
    c.eax = R32(c.esp + 0x44u);  // 005EE9D4 mov eax, [esp+0x44]
    W32(c.esp + 0x60u, c.ecx);  // 005EE9D8 mov [esp+0x60], ecx
    Push(c, c.esi);  // 005EE9DC push esi
    W32(c.esp + 0x68u, c.edx);  // 005EE9DD mov [esp+0x68], edx
    c.ecx = c.esp + 0x54u;  // 005EE9E1 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 005EE9E5 push ecx
    W32(c.esp + 0x64u, c.eax);  // 005EE9E6 mov [esp+0x64], eax
    c.eax = R32(0x921EBCu);  // 005EE9EA mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005EE9EF mov eax, [eax+0x864]
    c.edx = c.esp + 0x64u;  // 005EE9F5 lea edx, [esp+0x64]
    Push(c, c.edx);  // 005EE9F9 push edx
    Push(c, 0x54E3B2B6u);  // 005EE9FA push 0x54E3B2B6
    Push(c, c.eax);  // 005EE9FF push eax
    CallAt(c, R32(0x9224C0u), 0x005EEA06);  // 005EEA00 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005EEA06 add esp, 0x2C
    c.ecx = c.esp + 0x8u;  // 005EEA09 lea ecx, [esp+0x08]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 005EEA0D mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x005EEA17);  // 005EEA12 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005EEA17 lea ecx, [esp+0x0C]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005EEA1B mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005EEA28);  // 005EEA23 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005EEA28 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005EEA2D push eax
    Push(c, c.ecx);  // 005EEA2E push ecx
    c.ecx = R32(0x921EBCu);  // 005EEA2F mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005EEA35 mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005EEA3B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EEA3D mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005EEA41 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005EEA48);  // 005EEA43 call 0x0011E570
    c.ecx = R32(c.esp + 0x58u);  // 005EEA48 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x8u;  // 005EEA4C add esp, 0x08
    c.edi = Pop(c);  // 005EEA4F pop edi
    W32(c.fs_base, c.ecx);  // 005EEA50 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005EEA57 pop esi
    c.esp = c.esp + 0x54u;  // 005EEA58 add esp, 0x54
    return Ret(c);  // 005EEA5B ret
}

// BroLvl_gela_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE_tag_passenger3 (005EEC10): calls HashMap_Index_PROLOGUE_4641E0 ("tag_passenger3", "tag_passenger3"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; sets to 1 the byte +0x5C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE_tag_passenger3(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005EEC10 push 0xFFFFFFFF
    Push(c, 0x352021u);  // 005EEC12 push 0x352021
    c.eax = R32(c.fs_base);  // 005EEC17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005EEC1D push eax
    W32(c.fs_base, c.esp);  // 005EEC1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 005EEC25 sub esp, 0x48
    Push(c, c.esi);  // 005EEC28 push esi
    Push(c, c.edi);  // 005EEC29 push edi
    Push(c, 0x7FC094u);  // 005EEC2A push 0x7FC094
    c.ecx = c.esp + 0x10u;  // 005EEC2F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EEC38);  // 005EEC33 call 0x0011EB50
    Push(c, 0x7FC094u);  // 005EEC38 push 0x7FC094
    c.ecx = c.esp + 0xCu;  // 005EEC3D lea ecx, [esp+0x0C]
    W32(c.esp + 0x5Cu, 0x0u);  // 005EEC41 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011EB50, 0x005EEC4E);  // 005EEC49 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005EEC4E mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005EEC54 lea eax, [esp+0x10]
    c.edi = 0x2D70A9C2u;  // 005EEC58 mov edi, 0x2D70A9C2
    Push(c, c.eax);  // 005EEC5D push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EEC5E add ecx, 0x19C
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 005EEC64 mov byte ptr [esp+0x5C], 0x01
    W32(c.esp + 0x1Cu, c.edi);  // 005EEC69 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, 0x8620611Bu);  // 005EEC6D mov dword ptr [esp+0x14], 0x8620611B
    CallAt(c, 0x004641E0, 0x005EEC7A);  // 005EEC75 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 005EEC7A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EEC7E push ecx
    c.esi = c.eax;  // 005EEC7F mov esi, eax
    c.edx = c.esp + 0x14u;  // 005EEC81 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005EEC85 push edx
    c.ecx = c.esi;  // 005EEC86 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EEC8D);  // 005EEC88 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005EEC8D mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005EEC90 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005EEC96 jnz 0x005EECB7
        c.eax = c.esp + 0x18u;  // 005EEC98 lea eax, [esp+0x18]
        Push(c, c.eax);  // 005EEC9C push eax
        c.ecx = c.esp + 0x14u;  // 005EEC9D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005EECA1 push ecx
        c.ecx = c.esi;  // 005EECA2 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005EECA4 mov [esp+0x20], edi
        W32(c.esp + 0x24u, 0x0u);  // 005EECA8 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x005EECB5);  // 005EECB0 call 0x004608A0
        c.eax = R32(c.eax);  // 005EECB5 mov eax, [eax]
    }
    c.esi = R32(c.eax + 0xCu);  // 005EECB7 mov esi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EECBA movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x60u);  // 005EECC2 mov edi, [esp+0x60]
    c.edx = c.esp + 0xCu;  // 005EECC6 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005EECCA push edx
    c.eax = c.esp + 0x24u;  // 005EECCB lea eax, [esp+0x24]
    Push(c, c.eax);  // 005EECCF push eax
    Push(c, c.edi);  // 005EECD0 push edi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005EECD1 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005EECD7 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005EECDD movss [esp+0x34], xmm0
    CallAt(c, R32(0x922620u), 0x005EECE9);  // 005EECE3 call [0x00922620]
    c.ecx = R32(c.esp + 0x2Cu);  // 005EECE9 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 005EECED mov edx, [esp+0x30]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EECF1 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x34u);  // 005EECF9 mov eax, [esp+0x34]
    W32(c.esp + 0x44u, c.ecx);  // 005EECFD mov [esp+0x44], ecx
    c.ecx = c.esp + 0x14u;  // 005EED01 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.edx);  // 005EED05 mov [esp+0x48], edx
    Push(c, c.ecx);  // 005EED09 push ecx
    c.edx = c.esp + 0x3Cu;  // 005EED0A lea edx, [esp+0x3C]
    Push(c, c.edx);  // 005EED0E push edx
    Push(c, c.edi);  // 005EED0F push edi
    W32(c.esp + 0x58u, c.eax);  // 005EED10 mov [esp+0x58], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005EED14 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005EED1A movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005EED20 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x005EED2C);  // 005EED26 call [0x0092261C]
    c.ecx = R32(c.esp + 0x48u);  // 005EED2C mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 005EED30 mov edx, [esp+0x4C]
    c.eax = R32(c.esp + 0x44u);  // 005EED34 mov eax, [esp+0x44]
    W32(c.esp + 0x60u, c.ecx);  // 005EED38 mov [esp+0x60], ecx
    Push(c, c.esi);  // 005EED3C push esi
    W32(c.esp + 0x68u, c.edx);  // 005EED3D mov [esp+0x68], edx
    c.ecx = c.esp + 0x54u;  // 005EED41 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 005EED45 push ecx
    W32(c.esp + 0x64u, c.eax);  // 005EED46 mov [esp+0x64], eax
    c.eax = R32(0x921EBCu);  // 005EED4A mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005EED4F mov eax, [eax+0x848]
    c.edx = c.esp + 0x64u;  // 005EED55 lea edx, [esp+0x64]
    Push(c, c.edx);  // 005EED59 push edx
    Push(c, 0x54E3B2B6u);  // 005EED5A push 0x54E3B2B6
    Push(c, c.eax);  // 005EED5F push eax
    CallAt(c, R32(0x9224C0u), 0x005EED66);  // 005EED60 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005EED66 add esp, 0x2C
    c.ecx = c.esp + 0x8u;  // 005EED69 lea ecx, [esp+0x08]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 005EED6D mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x005EED77);  // 005EED72 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005EED77 lea ecx, [esp+0x0C]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005EED7B mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005EED88);  // 005EED83 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005EED88 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005EED8D push eax
    Push(c, c.ecx);  // 005EED8E push ecx
    c.ecx = R32(0x921EBCu);  // 005EED8F mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x848u);  // 005EED95 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 005EED9B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EED9D mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005EEDA1 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005EEDA8);  // 005EEDA3 call 0x0011E570
    c.ecx = R32(c.esp + 0x58u);  // 005EEDA8 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x8u;  // 005EEDAC add esp, 0x08
    c.edi = Pop(c);  // 005EEDAF pop edi
    W32(c.fs_base, c.ecx);  // 005EEDB0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005EEDB7 pop esi
    c.esp = c.esp + 0x54u;  // 005EEDB8 add esp, 0x54
    return Ret(c);  // 005EEDBB ret
}

// BroLvl_gela_UseAnimTree_ScrIface_Alloc_gela_drone (005EFF50): calls the script interface's GScr_UseAnimTree ("gela_drone"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, Scr_Wait, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; threads of BroLvl_gela_DroneGarandFire; in an SEH frame, its script strings released
void BroLvl_gela_UseAnimTree_ScrIface_Alloc_gela_drone(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005EFF50 push 0xFFFFFFFF
    Push(c, 0x35204Du);  // 005EFF52 push 0x35204D
    c.eax = R32(c.fs_base);  // 005EFF57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005EFF5D push eax
    W32(c.fs_base, c.esp);  // 005EFF5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 005EFF65 sub esp, 0x34
    Push(c, c.ebx);  // 005EFF68 push ebx
    Push(c, c.ebp);  // 005EFF69 push ebp
    Push(c, c.esi);  // 005EFF6A push esi
    Push(c, c.edi);  // 005EFF6B push edi
    Push(c, 0x808BA8u);  // 005EFF6C push 0x808BA8
    c.ecx = c.esp + 0x14u;  // 005EFF71 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005EFF7A);  // 005EFF75 call 0x0011EB50
    c.esi = R32(c.esp + 0x54u);  // 005EFF7A mov esi, [esp+0x54]
    c.eax = c.esp + 0x10u;  // 005EFF7E lea eax, [esp+0x10]
    Push(c, c.eax);  // 005EFF82 push eax
    Push(c, c.esi);  // 005EFF83 push esi
    W32(c.esp + 0x54u, 0x0u);  // 005EFF84 mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x9225F0u), 0x005EFF92);  // 005EFF8C call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005EFF92 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005EFF95 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 005EFF99 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005EFFA6);  // 005EFFA1 call 0x0011D640
    Push(c, 0x10u);  // 005EFFA6 push 0x10
    CallAt(c, R32(0x922928u), 0x005EFFAE);  // 005EFFA8 call [0x00922928]
    c.ebx = R32(c.esp + 0x5Cu);  // 005EFFAE mov ebx, [esp+0x5C]
    c.esp = c.esp + 0x4u;  // 005EFFB2 add esp, 0x04
    if (c.eax != 0) {  // 005EFFB7 jz 0x005EFFCE
        W32(c.eax, 0x7F4A28u);  // 005EFFB9 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5BDFA0u);  // 005EFFBF mov dword ptr [eax+0x04], 0x5BDFA0
        W32(c.eax + 0x8u, c.esi);  // 005EFFC6 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 005EFFC9 mov [eax+0x0C], ebx
        goto loc_005EFFD0;  // 005EFFCC jmp 0x005EFFD0
    }
    c.eax = 0u;  // 005EFFCE xor eax, eax
loc_005EFFD0:
    Push(c, 0x0u);  // 005EFFD0 push 0x00
    Push(c, c.eax);  // 005EFFD2 push eax
    Push(c, c.esi);  // 005EFFD3 push esi
    Push(c, 0x0u);  // 005EFFD4 push 0x00
    Push(c, 0x0u);  // 005EFFD6 push 0x00
    Push(c, 0x0u);  // 005EFFD8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005EFFE0);  // 005EFFDA call [0x0092216C]
    Push(c, 0x40000000u);  // 005EFFE0 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005EFFEB);  // 005EFFE5 call [0x00922230]
    FstpF(c, c.esp + 0x18u);  // 005EFFEB fstp [esp+0x18]
    c.esp = c.esp + 0x18u;  // 005EFFEF add esp, 0x18
    CallAt(c, 0x0011E4F0, 0x005EFFF7);  // 005EFFF2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005EFFF7 add esp, 0x04
    W32(c.esp + 0x54u, 0x18D8ADC8u);  // 005EFFFA mov dword ptr [esp+0x54], 0x18D8ADC8
    W32(c.esp + 0x58u, 0x79A7FE81u);  // 005F0002 mov dword ptr [esp+0x58], 0x79A7FE81
    c.ebp = 0x54E3B2B6u;  // 005F000A mov ebp, 0x54E3B2B6
loc_005F0010:
    c.ecx = c.esp + 0x54u;  // 005F0010 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 005F0014 push ecx
    c.ecx = R32(0x921EBCu);  // 005F0015 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x5Cu;  // 005F001B lea edx, [esp+0x5C]
    Push(c, c.edx);  // 005F001F push edx
    c.ecx = c.ecx + 0x744u;  // 005F0020 add ecx, 0x744
    CallAt(c, 0x00464380, 0x005F002B);  // 005F0026 call 0x00464380
    c.ecx = c.eax;  // 005F002B mov ecx, eax
    CallAt(c, 0x004612F0, 0x005F0032);  // 005F002D call 0x004612F0
    c.edi = c.eax;  // 005F0032 mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 005F0034 mov eax, [edi+0x08]
    if (int32_t(c.eax) == 0) {  // 005F0039 jnbe 0x005F0046
        Push(c, 0x4u);  // 005F003B push 0x04
        Push(c, 0x1u);  // 005F003D push 0x01
        c.ecx = c.edi;  // 005F003F mov ecx, edi
        CallAt(c, 0x0045D480, 0x005F0046);  // 005F0041 call 0x0045D480
    }
    c.edi = R32(c.edi);  // 005F0046 mov edi, [edi]
    c.edi = R32(c.edi);  // 005F0048 mov edi, [edi]
    c.eax = c.esp + 0x2Cu;  // 005F004A lea eax, [esp+0x2C]
    Push(c, c.ebx);  // 005F004E push ebx
    Push(c, c.eax);  // 005F004F push eax
    CallAt(c, R32(0x922BA0u), 0x005F0056);  // 005F0050 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005F0056 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 005F0058 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F005C mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 005F005F mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 005F0063 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 005F0066 lea ecx, [esp+0x40]
    Push(c, c.ebx);  // 005F006A push ebx
    Push(c, c.ecx);  // 005F006B push ecx
    W32(c.esp + 0x2Cu, c.eax);  // 005F006C mov [esp+0x2C], eax
    CallAt(c, R32(0x922B20u), 0x005F0076);  // 005F0070 call [0x00922B20]
    c.edx = R32(c.eax);  // 005F0076 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 005F0078 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 005F007C mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 005F007F mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 005F0083 mov edx, [eax+0x08]
    Push(c, c.edi);  // 005F0086 push edi
    c.eax = c.esp + 0x28u;  // 005F0087 lea eax, [esp+0x28]
    Push(c, c.eax);  // 005F008B push eax
    c.ecx = c.esp + 0x38u;  // 005F008C lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005F0090 push ecx
    Push(c, 0x54E3B2B6u);  // 005F0091 push 0x54E3B2B6
    Push(c, c.esi);  // 005F0096 push esi
    W32(c.esp + 0x4Cu, c.edx);  // 005F0097 mov [esp+0x4C], edx
    CallAt(c, R32(0x9224C0u), 0x005F00A1);  // 005F009B call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 005F00A1 add esp, 0x24
    Push(c, c.ebp);  // 005F00A4 push ebp
    Push(c, c.ecx);  // 005F00A5 push ecx
    c.eax = c.esp;  // 005F00A6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005F00A8 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005F00AC mov [eax], esi
    CallAt(c, 0x0011E570, 0x005F00B3);  // 005F00AE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005F00B3 add esp, 0x08
    goto loc_005F0010;  // 005F00B6 jmp 0x005F0010
}

// BroLvl_gela_DroneDriver_2 (005F0670): calls the script interface's GScr_UseAnimTree ("gela_drone"), HashMap_Index_PROLOGUE_464380 ("tag_driver", "tag_driver"), EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; in an SEH frame, its script strings released
void BroLvl_gela_DroneDriver_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005F0670 push 0xFFFFFFFF
    Push(c, 0x3520DDu);  // 005F0672 push 0x3520DD
    c.eax = R32(c.fs_base);  // 005F0677 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F067D push eax
    W32(c.fs_base, c.esp);  // 005F067E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 005F0685 sub esp, 0x40
    Push(c, c.ebx);  // 005F0688 push ebx
    Push(c, c.ebp);  // 005F0689 push ebp
    Push(c, c.esi);  // 005F068A push esi
    Push(c, c.edi);  // 005F068B push edi
    Push(c, 0x808BA8u);  // 005F068C push 0x808BA8
    c.ecx = c.esp + 0x14u;  // 005F0691 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F069A);  // 005F0695 call 0x0011EB50
    c.edi = R32(c.esp + 0x60u);  // 005F069A mov edi, [esp+0x60]
    c.eax = c.esp + 0x10u;  // 005F069E lea eax, [esp+0x10]
    Push(c, c.eax);  // 005F06A2 push eax
    Push(c, c.edi);  // 005F06A3 push edi
    W32(c.esp + 0x60u, 0x0u);  // 005F06A4 mov dword ptr [esp+0x60], 0x00
    CallAt(c, R32(0x9225F0u), 0x005F06B2);  // 005F06AC call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005F06B2 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005F06B5 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005F06B9 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F06C6);  // 005F06C1 call 0x0011D640
    c.ebp = R32(c.esp + 0x64u);  // 005F06C6 mov ebp, [esp+0x64]
    W32(c.esp + 0x10u, 0x929F13C9u);  // 005F06CA mov dword ptr [esp+0x10], 0x929F13C9
    W32(c.esp + 0x18u, 0x68892678u);  // 005F06D2 mov dword ptr [esp+0x18], 0x68892678
    c.ebx = 0x1u;  // 005F06DA mov ebx, 0x01
loc_005F06E0:
    Push(c, 0x7F5C28u);  // 005F06E0 push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 005F06E5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F06EE);  // 005F06E9 call 0x0011EB50
    Push(c, 0x7F5C28u);  // 005F06EE push 0x7F5C28
    c.ecx = c.esp + 0x64u;  // 005F06F3 lea ecx, [esp+0x64]
    W32(c.esp + 0x5Cu, c.ebx);  // 005F06F7 mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x005F0700);  // 005F06FB call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 005F0700 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005F0704 push ecx
    c.ecx = R32(0x921EBCu);  // 005F0705 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x1Cu;  // 005F070B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005F070F push edx
    c.ecx = c.ecx + 0x744u;  // 005F0710 add ecx, 0x744
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 005F0716 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x00464380, 0x005F0720);  // 005F071B call 0x00464380
    c.ecx = c.eax;  // 005F0720 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005F0727);  // 005F0722 call 0x004612F0
    c.esi = c.eax;  // 005F0727 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 005F0729 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005F072E jnbe 0x005F073A
        Push(c, 0x4u);  // 005F0730 push 0x04
        Push(c, c.ebx);  // 005F0732 push ebx
        c.ecx = c.esi;  // 005F0733 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005F073A);  // 005F0735 call 0x0045D480
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 005F073A movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esi);  // 005F0742 mov esi, [esi]
    c.esi = R32(c.esi);  // 005F0744 mov esi, [esi]
    c.eax = c.esp + 0x14u;  // 005F0746 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005F074A push eax
    c.ecx = c.esp + 0x24u;  // 005F074B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005F074F push ecx
    Push(c, c.ebp);  // 005F0750 push ebp
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005F0751 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005F0757 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005F075D movss [esp+0x34], xmm0
    CallAt(c, R32(0x922620u), 0x005F0769);  // 005F0763 call [0x00922620]
    c.edx = R32(c.esp + 0x2Cu);  // 005F0769 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 005F076D mov eax, [esp+0x30]
    LoadSS(c, 0, R32(0x922EB8u));  // 005F0771 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x34u);  // 005F0779 mov ecx, [esp+0x34]
    W32(c.esp + 0x44u, c.edx);  // 005F077D mov [esp+0x44], edx
    c.edx = c.esp + 0x6Cu;  // 005F0781 lea edx, [esp+0x6C]
    W32(c.esp + 0x48u, c.eax);  // 005F0785 mov [esp+0x48], eax
    Push(c, c.edx);  // 005F0789 push edx
    c.eax = c.esp + 0x3Cu;  // 005F078A lea eax, [esp+0x3C]
    Push(c, c.eax);  // 005F078E push eax
    Push(c, c.ebp);  // 005F078F push ebp
    W32(c.esp + 0x58u, c.ecx);  // 005F0790 mov [esp+0x58], ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F0794 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005F079A movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005F07A0 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x005F07AC);  // 005F07A6 call [0x0092261C]
    c.ecx = R32(c.esp + 0x44u);  // 005F07AC mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 005F07B0 mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 005F07B4 mov eax, [esp+0x4C]
    Push(c, c.esi);  // 005F07B8 push esi
    W32(c.esp + 0x60u, c.ecx);  // 005F07B9 mov [esp+0x60], ecx
    c.ecx = c.esp + 0x54u;  // 005F07BD lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 005F07C1 push ecx
    W32(c.esp + 0x68u, c.edx);  // 005F07C2 mov [esp+0x68], edx
    c.edx = c.esp + 0x64u;  // 005F07C6 lea edx, [esp+0x64]
    Push(c, c.edx);  // 005F07CA push edx
    Push(c, 0x54E3B2B6u);  // 005F07CB push 0x54E3B2B6
    Push(c, c.edi);  // 005F07D0 push edi
    W32(c.esp + 0x78u, c.eax);  // 005F07D1 mov [esp+0x78], eax
    CallAt(c, R32(0x9224C0u), 0x005F07DB);  // 005F07D5 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005F07DB add esp, 0x2C
    c.ecx = c.esp + 0x60u;  // 005F07DE lea ecx, [esp+0x60]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 005F07E2 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x005F07EB);  // 005F07E6 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005F07EB lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005F07EF mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F07FC);  // 005F07F7 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005F07FC mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005F0801 push eax
    Push(c, c.ecx);  // 005F0802 push ecx
    c.eax = c.esp;  // 005F0803 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005F0805 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 005F0809 mov [eax], edi
    CallAt(c, 0x0011E570, 0x005F0810);  // 005F080B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005F0810 add esp, 0x08
    goto loc_005F06E0;  // 005F0813 jmp 0x005F06E0
}

// BroLvl_gela_DroneDriver_2_5F0820 (005F0820): calls the script interface's GScr_UseAnimTree ("gela_drone"), HashMap_Index_PROLOGUE_464380 ("tag_gunner", "tag_gunner"), EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; in an SEH frame, its script strings released (the same code as BroLvl_gela_DroneDriver_2, 0x005F0670, of GELA)
void BroLvl_gela_DroneDriver_2_5F0820(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005F0820 push 0xFFFFFFFF
    Push(c, 0x3520FFu);  // 005F0822 push 0x3520FF
    c.eax = R32(c.fs_base);  // 005F0827 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F082D push eax
    W32(c.fs_base, c.esp);  // 005F082E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 005F0835 sub esp, 0x40
    Push(c, c.ebx);  // 005F0838 push ebx
    Push(c, c.ebp);  // 005F0839 push ebp
    Push(c, c.esi);  // 005F083A push esi
    Push(c, c.edi);  // 005F083B push edi
    Push(c, 0x808BA8u);  // 005F083C push 0x808BA8
    c.ecx = c.esp + 0x14u;  // 005F0841 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F084A);  // 005F0845 call 0x0011EB50
    c.edi = R32(c.esp + 0x60u);  // 005F084A mov edi, [esp+0x60]
    c.eax = c.esp + 0x10u;  // 005F084E lea eax, [esp+0x10]
    Push(c, c.eax);  // 005F0852 push eax
    Push(c, c.edi);  // 005F0853 push edi
    W32(c.esp + 0x60u, 0x0u);  // 005F0854 mov dword ptr [esp+0x60], 0x00
    CallAt(c, R32(0x9225F0u), 0x005F0862);  // 005F085C call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005F0862 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005F0865 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005F0869 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F0876);  // 005F0871 call 0x0011D640
    c.ebp = R32(c.esp + 0x64u);  // 005F0876 mov ebp, [esp+0x64]
    W32(c.esp + 0x10u, 0x9293F409u);  // 005F087A mov dword ptr [esp+0x10], 0x9293F409
    W32(c.esp + 0x18u, 0x6EFAC678u);  // 005F0882 mov dword ptr [esp+0x18], 0x6EFAC678
    c.ebx = 0x1u;  // 005F088A mov ebx, 0x01
loc_005F0890:
    Push(c, 0x7FA47Cu);  // 005F0890 push 0x7FA47C
    c.ecx = c.esp + 0x18u;  // 005F0895 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F089E);  // 005F0899 call 0x0011EB50
    Push(c, 0x7FA47Cu);  // 005F089E push 0x7FA47C
    c.ecx = c.esp + 0x64u;  // 005F08A3 lea ecx, [esp+0x64]
    W32(c.esp + 0x5Cu, c.ebx);  // 005F08A7 mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x005F08B0);  // 005F08AB call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 005F08B0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005F08B4 push ecx
    c.ecx = R32(0x921EBCu);  // 005F08B5 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x1Cu;  // 005F08BB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005F08BF push edx
    c.ecx = c.ecx + 0x744u;  // 005F08C0 add ecx, 0x744
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 005F08C6 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x00464380, 0x005F08D0);  // 005F08CB call 0x00464380
    c.ecx = c.eax;  // 005F08D0 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005F08D7);  // 005F08D2 call 0x004612F0
    c.esi = c.eax;  // 005F08D7 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 005F08D9 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005F08DE jnbe 0x005F08EA
        Push(c, 0x4u);  // 005F08E0 push 0x04
        Push(c, c.ebx);  // 005F08E2 push ebx
        c.ecx = c.esi;  // 005F08E3 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005F08EA);  // 005F08E5 call 0x0045D480
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 005F08EA movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esi);  // 005F08F2 mov esi, [esi]
    c.esi = R32(c.esi);  // 005F08F4 mov esi, [esi]
    c.eax = c.esp + 0x14u;  // 005F08F6 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005F08FA push eax
    c.ecx = c.esp + 0x24u;  // 005F08FB lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005F08FF push ecx
    Push(c, c.ebp);  // 005F0900 push ebp
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005F0901 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005F0907 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005F090D movss [esp+0x34], xmm0
    CallAt(c, R32(0x922620u), 0x005F0919);  // 005F0913 call [0x00922620]
    c.edx = R32(c.esp + 0x2Cu);  // 005F0919 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 005F091D mov eax, [esp+0x30]
    LoadSS(c, 0, R32(0x922EB8u));  // 005F0921 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x34u);  // 005F0929 mov ecx, [esp+0x34]
    W32(c.esp + 0x44u, c.edx);  // 005F092D mov [esp+0x44], edx
    c.edx = c.esp + 0x6Cu;  // 005F0931 lea edx, [esp+0x6C]
    W32(c.esp + 0x48u, c.eax);  // 005F0935 mov [esp+0x48], eax
    Push(c, c.edx);  // 005F0939 push edx
    c.eax = c.esp + 0x3Cu;  // 005F093A lea eax, [esp+0x3C]
    Push(c, c.eax);  // 005F093E push eax
    Push(c, c.ebp);  // 005F093F push ebp
    W32(c.esp + 0x58u, c.ecx);  // 005F0940 mov [esp+0x58], ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F0944 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005F094A movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005F0950 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x005F095C);  // 005F0956 call [0x0092261C]
    c.ecx = R32(c.esp + 0x44u);  // 005F095C mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 005F0960 mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 005F0964 mov eax, [esp+0x4C]
    Push(c, c.esi);  // 005F0968 push esi
    W32(c.esp + 0x60u, c.ecx);  // 005F0969 mov [esp+0x60], ecx
    c.ecx = c.esp + 0x54u;  // 005F096D lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 005F0971 push ecx
    W32(c.esp + 0x68u, c.edx);  // 005F0972 mov [esp+0x68], edx
    c.edx = c.esp + 0x64u;  // 005F0976 lea edx, [esp+0x64]
    Push(c, c.edx);  // 005F097A push edx
    Push(c, 0x54E3B2B6u);  // 005F097B push 0x54E3B2B6
    Push(c, c.edi);  // 005F0980 push edi
    W32(c.esp + 0x78u, c.eax);  // 005F0981 mov [esp+0x78], eax
    CallAt(c, R32(0x9224C0u), 0x005F098B);  // 005F0985 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005F098B add esp, 0x2C
    c.ecx = c.esp + 0x60u;  // 005F098E lea ecx, [esp+0x60]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 005F0992 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x005F099B);  // 005F0996 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005F099B lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005F099F mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F09AC);  // 005F09A7 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005F09AC mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005F09B1 push eax
    Push(c, c.ecx);  // 005F09B2 push ecx
    c.eax = c.esp;  // 005F09B3 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005F09B5 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 005F09B9 mov [eax], edi
    CallAt(c, 0x0011E570, 0x005F09C0);  // 005F09BB call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005F09C0 add esp, 0x08
    goto loc_005F0890;  // 005F09C3 jmp 0x005F0890
}

// BroLvl_gela_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE (005F6430): calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's Scr_EndOn, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill
void BroLvl_gela_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 005F6430 sub esp, 0x30
    c.ecx = R32(0x921EBCu);  // 005F6433 mov ecx, [0x00921EBC]
    Push(c, c.esi);  // 005F6439 push esi
    c.eax = c.esp + 0x4u;  // 005F643A lea eax, [esp+0x04]
    Push(c, c.eax);  // 005F643E push eax
    c.ecx = c.ecx + 0x19Cu;  // 005F643F add ecx, 0x19C
    W32(c.esp + 0x14u, 0xE827DB85u);  // 005F6445 mov dword ptr [esp+0x14], 0xE827DB85
    W32(c.esp + 0x8u, 0xD4F7B853u);  // 005F644D mov dword ptr [esp+0x08], 0xD4F7B853
    CallAt(c, 0x004641E0, 0x005F645A);  // 005F6455 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 005F645A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005F645E push ecx
    c.esi = c.eax;  // 005F645F mov esi, eax
    c.edx = c.esp + 0x8u;  // 005F6461 lea edx, [esp+0x08]
    Push(c, c.edx);  // 005F6465 push edx
    c.ecx = c.esi;  // 005F6466 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005F646D);  // 005F6468 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005F646D mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x4u);  // 005F6470 mov eax, [esp+0x04]
    if (c.eax == c.ecx) {  // 005F6476 jnz 0x005F649B
        c.eax = c.esp + 0x10u;  // 005F6478 lea eax, [esp+0x10]
        Push(c, c.eax);  // 005F647C push eax
        c.ecx = c.esp + 0x8u;  // 005F647D lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 005F6481 push ecx
        c.ecx = c.esi;  // 005F6482 mov ecx, esi
        W32(c.esp + 0x18u, 0xE827DB85u);  // 005F6484 mov dword ptr [esp+0x18], 0xE827DB85
        W32(c.esp + 0x1Cu, 0x0u);  // 005F648C mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005F6499);  // 005F6494 call 0x004608A0
        c.eax = R32(c.eax);  // 005F6499 mov eax, [eax]
    }
    c.edx = R32(0x8C9824u);  // 005F649B mov edx, [0x008C9824]
    W32(c.eax + 0xCu, c.edx);  // 005F64A1 mov [eax+0x0C], edx
    c.esi = 0x54E3B2B6u;  // 005F64A4 mov esi, 0x54E3B2B6
    c.esp = c.esp;  // 005F64A9 lea esp, [esp]
loc_005F64B0:
    c.eax = R32(0x921EBCu);  // 005F64B0 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005F64B7 jz 0x005F64BE
        c.eax = c.eax + 0x4u;  // 005F64B9 add eax, 0x04
        goto loc_005F64C0;  // 005F64BC jmp 0x005F64C0
    }
    c.eax = 0u;  // 005F64BE xor eax, eax
loc_005F64C0:
    c.eax = R32(c.eax);  // 005F64C0 mov eax, [eax]
    Push(c, 0x6B84D8C4u);  // 005F64C2 push 0x6B84D8C4
    Push(c, c.eax);  // 005F64C7 push eax
    CallAt(c, R32(0x922188u), 0x005F64CE);  // 005F64C8 call [0x00922188]
    c.eax = R32(0x921EBCu);  // 005F64CE mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x844u);  // 005F64D3 mov ecx, [eax+0x844]
    Push(c, c.ecx);  // 005F64D9 push ecx
    c.edx = c.esp + 0x28u;  // 005F64DA lea edx, [esp+0x28]
    Push(c, c.edx);  // 005F64DE push edx
    CallAt(c, R32(0x922BA0u), 0x005F64E5);  // 005F64DF call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005F64E5 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 005F64E7 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F64EB mov edx, [eax+0x04]
    c.ecx = R32(0x921EBCu);  // 005F64EE mov ecx, [0x00921EBC]
    W32(c.esp + 0x24u, c.edx);  // 005F64F4 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 005F64F8 mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.eax);  // 005F64FB mov [esp+0x28], eax
    c.edx = R32(c.ecx + 0x844u);  // 005F64FF mov edx, [ecx+0x844]
    Push(c, c.edx);  // 005F6505 push edx
    c.eax = c.esp + 0x3Cu;  // 005F6506 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 005F650A push eax
    CallAt(c, R32(0x922B20u), 0x005F6511);  // 005F650B call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F6511 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 005F6513 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F6517 mov edx, [eax+0x04]
    c.ecx = R32(0x921EBCu);  // 005F651A mov ecx, [0x00921EBC]
    W32(c.esp + 0x20u, c.edx);  // 005F6520 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 005F6524 mov eax, [eax+0x08]
    c.edx = R32(0x8C9824u);  // 005F6527 mov edx, [0x008C9824]
    Push(c, c.edx);  // 005F652D push edx
    W32(c.esp + 0x28u, c.eax);  // 005F652E mov [esp+0x28], eax
    c.eax = R32(c.ecx + 0x844u);  // 005F6532 mov eax, [ecx+0x844]
    c.ecx = c.esp + 0x2Cu;  // 005F6538 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005F653C push ecx
    c.edx = c.esp + 0x24u;  // 005F653D lea edx, [esp+0x24]
    Push(c, c.edx);  // 005F6541 push edx
    Push(c, 0x54E3B2B6u);  // 005F6542 push 0x54E3B2B6
    Push(c, c.eax);  // 005F6547 push eax
    CallAt(c, R32(0x9224C0u), 0x005F654E);  // 005F6548 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005F654E add esp, 0x2C
    Push(c, c.esi);  // 005F6551 push esi
    Push(c, c.ecx);  // 005F6552 push ecx
    c.ecx = R32(0x921EBCu);  // 005F6553 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x844u);  // 005F6559 mov edx, [ecx+0x844]
    c.eax = c.esp;  // 005F655F mov eax, esp
    W32(c.eax, c.edx);  // 005F6561 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005F6568);  // 005F6563 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005F6568 add esp, 0x08
    goto loc_005F64B0;  // 005F656B jmp 0x005F64B0
}

// BroLvl_gela_QueueNotify_WaitOnZone_WaitOnObject_5BD7B0_gela_zone01 (005FFCE0): calls the script interface's Scr_QueueNotify, BroLvl_gela_WaitOnZone_WaitOnObject_5BD7B0 ("gela_zone01"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlayerTakeAllWeapons, BroLvl_gela_Event1Dukws, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_MusicPlay ("GEL_E01_MXBG_Intro") (notify hashes 0xFFFFFFFF, 0x73E25749); threads of BroLvl_gela_Event1DukwSquad; in an SEH frame, its script strings released
void BroLvl_gela_QueueNotify_WaitOnZone_WaitOnObject_5BD7B0_gela_zone01(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005FFCE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005FFCE6 push 0xFFFFFFFF
    Push(c, 0x352D03u);  // 005FFCE8 push 0x352D03
    Push(c, c.eax);  // 005FFCED push eax
    c.eax = R32(0x921EBCu);  // 005FFCEE mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005FFCF3 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x868u)));  // 005FFCFA mov cl, byte ptr [eax+0x868]
    c.esp = c.esp - 0x8u;  // 005FFD00 sub esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.esi);  // 005FFD05 push esi
    if (ua != 0) goto loc_005FFE22;  // 005FFD06 jnz 0x005FFE22
    c.eax = R32(c.eax + 0x4u);  // 005FFD0C mov eax, [eax+0x04]
    Push(c, 0x73E25749u);  // 005FFD0F push 0x73E25749
    Push(c, c.eax);  // 005FFD14 push eax
    CallAt(c, R32(0x9221A4u), 0x005FFD1B);  // 005FFD15 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005FFD1B mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005FFD20 add esp, 0x04
    c.ecx = c.esp;  // 005FFD23 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005FFD25 mov [esp+0x0C], esp
    Push(c, 0x80BBA0u);  // 005FFD29 push 0x80BBA0
    W32(c.eax + 0x858u, 0x0u);  // 005FFD2E mov dword ptr [eax+0x858], 0x00
    CallAt(c, 0x0011EB50, 0x005FFD3D);  // 005FFD38 call 0x0011EB50
    CallAt(c, 0x005BD7B0, 0x005FFD42);  // 005FFD3D call 0x005BD7B0
    c.eax = R32(0x921EBCu);  // 005FFD42 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005FFD47 add esp, 0x04
    if (c.eax != 0) {  // 005FFD4C jz 0x005FFD53
        c.eax = c.eax + 0x4u;  // 005FFD4E add eax, 0x04
        goto loc_005FFD55;  // 005FFD51 jmp 0x005FFD55
    }
    c.eax = 0u;  // 005FFD53 xor eax, eax
loc_005FFD55:
    c.esi = R32(c.eax);  // 005FFD55 mov esi, [eax]
    Push(c, 0xCu);  // 005FFD57 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FFD5F);  // 005FFD59 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FFD5F add esp, 0x04
    if (c.eax != 0) {  // 005FFD64 jz 0x005FFD78
        W32(c.eax, 0x7F5BA0u);  // 005FFD66 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5FCCE0u);  // 005FFD6C mov dword ptr [eax+0x04], 0x5FCCE0
        W32(c.eax + 0x8u, c.esi);  // 005FFD73 mov [eax+0x08], esi
        goto loc_005FFD7A;  // 005FFD76 jmp 0x005FFD7A
    }
    c.eax = 0u;  // 005FFD78 xor eax, eax
loc_005FFD7A:
    Push(c, 0x0u);  // 005FFD7A push 0x00
    Push(c, c.eax);  // 005FFD7C push eax
    Push(c, c.esi);  // 005FFD7D push esi
    Push(c, 0x0u);  // 005FFD7E push 0x00
    Push(c, 0x0u);  // 005FFD80 push 0x00
    Push(c, 0x0u);  // 005FFD82 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FFD8A);  // 005FFD84 call [0x0092216C]
    c.ecx = R32(0x921EBCu);  // 005FFD8A mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x7F8u);  // 005FFD90 mov eax, [ecx+0x7F8]
    Push(c, c.eax);  // 005FFD96 push eax
    CallAt(c, R32(0x9227D0u), 0x005FFD9D);  // 005FFD97 call [0x009227D0]
    c.esp = c.esp + 0x1Cu;  // 005FFD9D add esp, 0x1C
    CallAt(c, 0x005F6CE0, 0x005FFDA5);  // 005FFDA0 call 0x005F6CE0
    c.eax = R32(0x921EBCu);  // 005FFDA5 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005FFDAC jz 0x005FFDB3
        c.eax = c.eax + 0x4u;  // 005FFDAE add eax, 0x04
        goto loc_005FFDB5;  // 005FFDB1 jmp 0x005FFDB5
    }
    c.eax = 0u;  // 005FFDB3 xor eax, eax
loc_005FFDB5:
    c.esi = R32(c.eax);  // 005FFDB5 mov esi, [eax]
    Push(c, 0xCu);  // 005FFDB7 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FFDBF);  // 005FFDB9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FFDBF add esp, 0x04
    if (c.eax != 0) {  // 005FFDC4 jz 0x005FFDD8
        W32(c.eax, 0x7F5BA0u);  // 005FFDC6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F1020u);  // 005FFDCC mov dword ptr [eax+0x04], 0x5F1020
        W32(c.eax + 0x8u, c.esi);  // 005FFDD3 mov [eax+0x08], esi
        goto loc_005FFDDA;  // 005FFDD6 jmp 0x005FFDDA
    }
    c.eax = 0u;  // 005FFDD8 xor eax, eax
loc_005FFDDA:
    Push(c, 0x0u);  // 005FFDDA push 0x00
    Push(c, c.eax);  // 005FFDDC push eax
    Push(c, c.esi);  // 005FFDDD push esi
    Push(c, 0x0u);  // 005FFDDE push 0x00
    Push(c, 0x0u);  // 005FFDE0 push 0x00
    Push(c, 0x0u);  // 005FFDE2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FFDEA);  // 005FFDE4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FFDEA add esp, 0x18
    Push(c, 0x80DA1Cu);  // 005FFDED push 0x80DA1C
    c.ecx = c.esp + 0x8u;  // 005FFDF2 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005FFDFB);  // 005FFDF6 call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 005FFDFB lea edx, [esp+0x04]
    Push(c, c.edx);  // 005FFDFF push edx
    W32(c.esp + 0x18u, 0x0u);  // 005FFE00 mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x922308u), 0x005FFE0E);  // 005FFE08 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 005FFE0E add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 005FFE11 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005FFE15 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005FFE22);  // 005FFE1D call 0x0011D640
loc_005FFE22:
    c.ecx = R32(c.esp + 0xCu);  // 005FFE22 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005FFE26 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005FFE2D pop esi
    c.esp = c.esp + 0x14u;  // 005FFE2E add esp, 0x14
    return Ret(c);  // 005FFE31 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005B8720) { decomp::BroLvl_gela_WaitTill_HashName_stop_magic_bullet_shield(ctx); }
DECOMP_FUNC(005C33A0) { decomp::BroLvl_gela_EndOn_WaitNotify_5BD690_trig_event03_fspawner330(ctx); }
DECOMP_FUNC(005C7DCD) { decomp::BroLvl_gela_RandomInt_DynArray_ReserveString_PROLOGUE(ctx); }
DECOMP_FUNC(005C8670) { decomp::BroLvl_gela_SpawnDukwProp(ctx); }
DECOMP_FUNC(005C87D0) { decomp::BroLvl_gela_SpawnDukwProp_5C87D0(ctx); }
DECOMP_FUNC(005C8930) { decomp::BroLvl_gela_SpawnDukwProp_5C8930(ctx); }
DECOMP_FUNC(005C8CA0) { decomp::BroLvl_gela_GetEntArray_FindZoneAndWait_WaitOnObject_5BD800_ent_event0_cruisers(ctx); }
DECOMP_FUNC(005D2920) { decomp::BroLvl_gela_GetNode_ScrWait_NotifyName_targetname(ctx); }
DECOMP_FUNC(005D6230) { decomp::BroLvl_gela_EndOnString_EndOn_reached_end_node(ctx); }
DECOMP_FUNC(005D9A16) { decomp::BroLvl_gela_DynArray_Resize_Ent_SetSightFlags_trig_evnt03_trenchA(ctx); }
DECOMP_FUNC(005DC4F0) { decomp::BroLvl_gela_GetAI_RandomFloat_axis(ctx); }
DECOMP_FUNC(005DD1C0) { decomp::BroLvl_gela_GetAI_RandomFloat_axis_5DD1C0(ctx); }
DECOMP_FUNC(005EAA99) { decomp::BroLvl_gela_DynArray_Resize_Ent_SetSightFlags_r_zfar(ctx); }
DECOMP_FUNC(005EE8B0) { decomp::BroLvl_gela_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE_tag_passenger1(ctx); }
DECOMP_FUNC(005EEC10) { decomp::BroLvl_gela_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE_tag_passenger3(ctx); }
DECOMP_FUNC(005EFF50) { decomp::BroLvl_gela_UseAnimTree_ScrIface_Alloc_gela_drone(ctx); }
DECOMP_FUNC(005F0670) { decomp::BroLvl_gela_DroneDriver_2(ctx); }
DECOMP_FUNC(005F0820) { decomp::BroLvl_gela_DroneDriver_2_5F0820(ctx); }
DECOMP_FUNC(005F6430) { decomp::BroLvl_gela_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE(ctx); }
DECOMP_FUNC(005FFCE0) { decomp::BroLvl_gela_QueueNotify_WaitOnZone_WaitOnObject_5BD7B0_gela_zone01(ctx); }
