// script / GELA mission section, agent 2 round 38: gela level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_gela_Event11ArmorLines_2 (005BA480): calls the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's Scr_EndOn, the script interface's Scr_RandomInt, Scr_Wait, the script interface's Objective_SetOrigin, the script interface's Objective_ToggleRing, the script interface's GScr_PlaySoundWithNotify ("GEL_E11L07_HAW_YouTakeOut"), the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_SIT_01_Armor"); in an SEH frame, its script strings released
void BroLvl_gela_Event11ArmorLines_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BA480 push 0xFFFFFFFF
    Push(c, 0x34EC66u);  // 005BA482 push 0x34EC66
    c.eax = R32(c.fs_base);  // 005BA487 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BA48D push eax
    W32(c.fs_base, c.esp);  // 005BA48E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 005BA495 sub esp, 0x2C
    Push(c, c.ebx);  // 005BA498 push ebx
    Push(c, c.esi);  // 005BA499 push esi
    Push(c, c.edi);  // 005BA49A push edi
    Push(c, 0x83AB88u);  // 005BA49B push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 005BA4A0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BA4A9);  // 005BA4A4 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005BA4A9 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005BA4AE mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 005BA4B4 push ecx
    c.edx = c.esp + 0x30u;  // 005BA4B5 lea edx, [esp+0x30]
    Push(c, c.edx);  // 005BA4B9 push edx
    W32(c.esp + 0x48u, 0x0u);  // 005BA4BA mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x922B20u), 0x005BA4C8);  // 005BA4C2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005BA4C8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005BA4CA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005BA4CD mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.ecx);  // 005BA4D0 mov [esp+0x1C], ecx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 005BA4D4 movss xmm2, dword ptr [esp+0x1C]
    W32(c.esp + 0x20u, c.edx);  // 005BA4DA mov [esp+0x20], edx
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 005BA4DE movss xmm1, dword ptr [esp+0x20]
    Push(c, 0x0u);  // 005BA4E4 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 005BA4E6 lea ecx, [esp+0x2C]
    W32(c.esp + 0x28u, c.eax);  // 005BA4EA mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 005BA4EE movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ECE8u));  // 005BA4F4 addss xmm0, [0x0083ECE8]
    Push(c, c.ecx);  // 005BA4FC push ecx
    c.edx = c.esp + 0x1Cu;  // 005BA4FD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005BA501 push edx
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 005BA502 movss [esp+0x34], xmm2
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 005BA508 movss [esp+0x38], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005BA50E movss [esp+0x3C], xmm0
    CallAt(c, R32(0x9222F0u), 0x005BA51A);  // 005BA514 call [0x009222F0]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005BA51A or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005BA51D add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005BA520 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005BA524 mov esi, eax
    W32(c.esp + 0x40u, c.ebx);  // 005BA526 mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x005BA52F);  // 005BA52A call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005BA52F mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005BA534 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 005BA53A push eax
    Push(c, c.esi);  // 005BA53B push esi
    CallAt(c, R32(0x9224FCu), 0x005BA542);  // 005BA53C call [0x009224FC]
    c.eax = R32(0x921EBCu);  // 005BA542 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005BA547 add esp, 0x08
    if (c.eax != 0) {  // 005BA54C jz 0x005BA553
        c.eax = c.eax + 0x4u;  // 005BA54E add eax, 0x04
        goto loc_005BA555;  // 005BA551 jmp 0x005BA555
    }
    c.eax = 0u;  // 005BA553 xor eax, eax
loc_005BA555:
    c.eax = R32(c.eax);  // 005BA555 mov eax, [eax]
    Push(c, 0x1A5BCF25u);  // 005BA557 push 0x1A5BCF25
    Push(c, c.eax);  // 005BA55C push eax
    CallAt(c, R32(0x922188u), 0x005BA563);  // 005BA55D call [0x00922188]
    Push(c, 0x2u);  // 005BA563 push 0x02
    CallAt(c, R32(0x92222Cu), 0x005BA56B);  // 005BA565 call [0x0092222C]
    c.esp = c.esp + 0xCu;  // 005BA56B add esp, 0x0C
    c.edi = c.eax;  // 005BA56E mov edi, eax
loc_005BA570:
    Push(c, 0x41E80000u);  // 005BA570 push 0x41E80000
    CallAt(c, 0x0011E4F0, 0x005BA57A);  // 005BA575 call 0x0011E4F0
    LoadSS(c, 0, R32(0x808AA4u));  // 005BA57A movss xmm0, dword ptr [0x00808AA4]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005BA582 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x808AA0u));  // 005BA588 movss xmm0, dword ptr [0x00808AA0]
    c.ecx = c.esp + 0x24u;  // 005BA590 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005BA594 push ecx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005BA595 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x808A9Cu));  // 005BA59B movss xmm0, dword ptr [0x00808A9C]
    Push(c, 0x2u);  // 005BA5A3 push 0x02
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005BA5A5 movss [esp+0x34], xmm0
    CallAt(c, R32(0x9222CCu), 0x005BA5B1);  // 005BA5AB call [0x009222CC]
    Push(c, 0x2u);  // 005BA5B1 push 0x02
    CallAt(c, R32(0x9222D4u), 0x005BA5B9);  // 005BA5B3 call [0x009222D4]
    c.esp = c.esp + 0x10u;  // 005BA5B9 add esp, 0x10
    if (c.edi == 0) {  // 005BA5BE jnz 0x005BA5F9
        Push(c, 0x808834u);  // 005BA5C0 push 0x808834
        c.ecx = c.esp + 0x10u;  // 005BA5C5 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x005BA5CE);  // 005BA5C9 call 0x0011EB50
        Push(c, c.edi);  // 005BA5CE push edi
        Push(c, c.edi);  // 005BA5CF push edi
        c.edx = c.esp + 0x14u;  // 005BA5D0 lea edx, [esp+0x14]
        Push(c, c.edx);  // 005BA5D4 push edx
        Push(c, c.esi);  // 005BA5D5 push esi
        W32(c.esp + 0x50u, 0x1u);  // 005BA5D6 mov dword ptr [esp+0x50], 0x01
        CallAt(c, R32(0x92220Cu), 0x005BA5E4);  // 005BA5DE call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 005BA5E4 add esp, 0x10
        c.ecx = c.esp + 0xCu;  // 005BA5E7 lea ecx, [esp+0x0C]
        W32(c.esp + 0x40u, c.ebx);  // 005BA5EB mov [esp+0x40], ebx
        CallAt(c, 0x0011D640, 0x005BA5F4);  // 005BA5EF call 0x0011D640
        goto loc_005BA570;  // 005BA5F4 jmp 0x005BA570
    }
    if (c.edi != 0x1u) goto loc_005BA570;  // 005BA5FC jnz 0x005BA570
    Push(c, 0x808850u);  // 005BA602 push 0x808850
    c.ecx = c.esp + 0x14u;  // 005BA607 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005BA610);  // 005BA60B call 0x0011EB50
    Push(c, 0x0u);  // 005BA610 push 0x00
    Push(c, 0x0u);  // 005BA612 push 0x00
    c.eax = c.esp + 0x18u;  // 005BA614 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005BA618 push eax
    Push(c, c.esi);  // 005BA619 push esi
    W32(c.esp + 0x50u, 0x2u);  // 005BA61A mov dword ptr [esp+0x50], 0x02
    CallAt(c, R32(0x92220Cu), 0x005BA628);  // 005BA622 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005BA628 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005BA62B lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebx);  // 005BA62F mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x005BA638);  // 005BA633 call 0x0011D640
    goto loc_005BA570;  // 005BA638 jmp 0x005BA570
}

// BroLvl_gela_Event11BazookaSpot (005BAC90): calls the script interface's GScr_GetNode ("targetname", "event11_bazooka_spot1"), the script interface's GScr_SetGoalPosFromNode, the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetInt_7e8, ScrWait_NotifyName ("goal"), the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_PlaySound ("artillery_generic"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, BroScr_DeathPhysicsLaunchNoForce; sets to 1 the byte +0x68 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_Event11BazookaSpot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005BAC90 push 0xFFFFFFFF
    Push(c, 0x34ECFEu);  // 005BAC92 push 0x34ECFE
    c.eax = R32(c.fs_base);  // 005BAC97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BAC9D push eax
    W32(c.fs_base, c.esp);  // 005BAC9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 005BACA5 sub esp, 0x48
    Push(c, c.esi);  // 005BACA8 push esi
    Push(c, c.edi);  // 005BACA9 push edi
    Push(c, 0x82DDA8u);  // 005BACAA push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 005BACAF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BACB8);  // 005BACB3 call 0x0011EB50
    Push(c, 0x808AC8u);  // 005BACB8 push 0x808AC8
    c.ecx = c.esp + 0xCu;  // 005BACBD lea ecx, [esp+0x0C]
    W32(c.esp + 0x5Cu, 0x0u);  // 005BACC1 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011EB50, 0x005BACCE);  // 005BACC9 call 0x0011EB50
    Push(c, 0x0u);  // 005BACCE push 0x00
    Push(c, 0x0u);  // 005BACD0 push 0x00
    c.eax = c.esp + 0x14u;  // 005BACD2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005BACD6 push eax
    c.ecx = c.esp + 0x14u;  // 005BACD7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005BACDB push ecx
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 005BACDC mov byte ptr [esp+0x68], 0x01
    CallAt(c, R32(0x9221CCu), 0x005BACE7);  // 005BACE1 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005BACE7 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 005BACED mov [esp+0x10], eax
    if (ua == ub) {  // 005BACF1 jnz 0x005BACFB
        W32(c.esp + 0x10u, 0x0u);  // 005BACF3 mov dword ptr [esp+0x10], 0x00
    }
    c.ecx = c.esp + 0x8u;  // 005BACFB lea ecx, [esp+0x08]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 005BACFF mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x005BAD09);  // 005BAD04 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005BAD09 lea ecx, [esp+0x0C]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005BAD0D mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BAD1A);  // 005BAD15 call 0x0011D640
    c.esi = R32(c.esp + 0x60u);  // 005BAD1A mov esi, [esp+0x60]
    c.edx = c.esp + 0x10u;  // 005BAD1E lea edx, [esp+0x10]
    Push(c, c.edx);  // 005BAD22 push edx
    Push(c, c.esi);  // 005BAD23 push esi
    CallAt(c, R32(0x922688u), 0x005BAD2A);  // 005BAD24 call [0x00922688]
    Push(c, 0x41200000u);  // 005BAD2A push 0x41200000
    Push(c, c.esi);  // 005BAD2F push esi
    CallAt(c, R32(0x922DF4u), 0x005BAD36);  // 005BAD30 call [0x00922DF4]
    Push(c, 0x0u);  // 005BAD36 push 0x00
    Push(c, c.esi);  // 005BAD38 push esi
    CallAt(c, R32(0x922D14u), 0x005BAD3F);  // 005BAD39 call [0x00922D14]
    c.esp = c.esp + 0x18u;  // 005BAD3F add esp, 0x18
    Push(c, 0x83AD18u);  // 005BAD42 push 0x83AD18
    Push(c, c.ecx);  // 005BAD47 push ecx
    c.eax = c.esp;  // 005BAD48 mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 005BAD4A mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 005BAD4E mov [eax], esi
    CallAt(c, 0x0011E750, 0x005BAD55);  // 005BAD50 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005BAD55 add esp, 0x08
    Push(c, 0x83AB88u);  // 005BAD58 push 0x83AB88
    c.ecx = c.esp + 0x64u;  // 005BAD5D lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x005BAD66);  // 005BAD61 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005BAD66 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005BAD6B mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 005BAD71 push ecx
    c.edx = c.esp + 0x3Cu;  // 005BAD72 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 005BAD76 push edx
    W32(c.esp + 0x60u, 0x2u);  // 005BAD77 mov dword ptr [esp+0x60], 0x02
    CallAt(c, R32(0x922B20u), 0x005BAD85);  // 005BAD7F call [0x00922B20]
    c.ecx = R32(c.eax);  // 005BAD85 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005BAD87 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005BAD8A mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.ecx);  // 005BAD8D mov [esp+0x1C], ecx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 005BAD91 movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EBA0u));  // 005BAD97 addss xmm2, [0x0083EBA0]
    W32(c.esp + 0x20u, c.edx);  // 005BAD9F mov [esp+0x20], edx
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 005BADA3 movss xmm1, dword ptr [esp+0x20]
    Push(c, 0x0u);  // 005BADA9 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 005BADAB lea ecx, [esp+0x2C]
    W32(c.esp + 0x28u, c.eax);  // 005BADAF mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 005BADB3 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F11Cu));  // 005BADB9 addss xmm0, [0x0083F11C]
    Push(c, c.ecx);  // 005BADC1 push ecx
    c.edx = c.esp + 0x70u;  // 005BADC2 lea edx, [esp+0x70]
    Push(c, c.edx);  // 005BADC6 push edx
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 005BADC7 movss [esp+0x34], xmm2
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 005BADCD movss [esp+0x38], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005BADD3 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x9222F0u), 0x005BADDF);  // 005BADD9 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005BADDF add esp, 0x14
    c.ecx = c.esp + 0x60u;  // 005BADE2 lea ecx, [esp+0x60]
    c.edi = c.eax;  // 005BADE6 mov edi, eax
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005BADE8 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BADF5);  // 005BADF0 call 0x0011D640
    Push(c, 0x7F50F0u);  // 005BADF5 push 0x7F50F0
    c.ecx = c.esp + 0x64u;  // 005BADFA lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x005BAE03);  // 005BADFE call 0x0011EB50
    Push(c, 0x0u);  // 005BAE03 push 0x00
    Push(c, 0x0u);  // 005BAE05 push 0x00
    Push(c, 0x0u);  // 005BAE07 push 0x00
    c.eax = c.esp + 0x6Cu;  // 005BAE09 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 005BAE0D push eax
    Push(c, c.esi);  // 005BAE0E push esi
    W32(c.esp + 0x6Cu, 0x3u);  // 005BAE0F mov dword ptr [esp+0x6C], 0x03
    CallAt(c, R32(0x9221DCu), 0x005BAE1D);  // 005BAE17 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BAE1D add esp, 0x14
    c.ecx = c.esp + 0x60u;  // 005BAE20 lea ecx, [esp+0x60]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005BAE24 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BAE31);  // 005BAE2C call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005BAE31 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x7F8u);  // 005BAE37 mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 005BAE3D push edx
    c.eax = c.esp + 0x48u;  // 005BAE3E lea eax, [esp+0x48]
    Push(c, c.eax);  // 005BAE42 push eax
    CallAt(c, R32(0x922B20u), 0x005BAE49);  // 005BAE43 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005BAE49 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 005BAE4B mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 005BAE4F mov edx, [eax+0x04]
    Push(c, 0x42C80000u);  // 005BAE52 push 0x42C80000
    c.ecx = c.esp + 0x38u;  // 005BAE57 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005BAE5B push ecx
    W32(c.esp + 0x40u, c.edx);  // 005BAE5C mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 005BAE60 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 005BAE63 push 0x40000000
    Push(c, 0x3F0CCCCDu);  // 005BAE68 push 0x3F0CCCCD
    W32(c.esp + 0x4Cu, c.eax);  // 005BAE6D mov [esp+0x4C], eax
    CallAt(c, R32(0x922444u), 0x005BAE77);  // 005BAE71 call [0x00922444]
    LoadSS(c, 0, R32(0x83ED04u));  // 005BAE77 movss xmm0, dword ptr [0x0083ED04]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 005BAE7F movss [esp+0x78], xmm0
    c.edx = R32(c.esp + 0x78u);  // 005BAE85 mov edx, [esp+0x78]
    c.esp = c.esp + 0x18u;  // 005BAE89 add esp, 0x18
    Push(c, c.edx);  // 005BAE8C push edx
    Push(c, c.ecx);  // 005BAE8D push ecx
    c.eax = c.esp;  // 005BAE8E mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 005BAE90 mov [esp+0x68], esp
    Push(c, c.ecx);  // 005BAE94 push ecx
    W32(c.eax, c.edi);  // 005BAE95 mov [eax], edi
    c.eax = c.esp;  // 005BAE97 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 005BAE99 mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 005BAE9D mov [eax], esi
    CallAt(c, 0x001285E0, 0x005BAEA4);  // 005BAE9F call 0x001285E0
    c.ecx = R32(c.esp + 0x5Cu);  // 005BAEA4 mov ecx, [esp+0x5C]
    c.esp = c.esp + 0xCu;  // 005BAEA8 add esp, 0x0C
    c.edi = Pop(c);  // 005BAEAB pop edi
    W32(c.fs_base, c.ecx);  // 005BAEAC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005BAEB3 pop esi
    c.esp = c.esp + 0x54u;  // 005BAEB4 add esp, 0x54
    return Ret(c);  // 005BAEB7 ret
}

// BroLvl_gela_EndOn_QueueNotify_script_origin_5BB600 (005BB600): calls the script interface's Scr_EndOn, the script interface's Scr_QueueNotify, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_LinkTo, the script interface's GScr_Vehicle_SetTurretTargetEnt, Scr_WaitTill, the script interface's GScr_Vehicle_ClearTurretTarget, Scr_Wait, the script interface's GScr_Delete (notify hashes 0xFFFFFFFF, 0x24F76131, 0x3DCCCCCD); in an SEH frame, its script strings released (the same code as BroLvl_prologue_EndOn_QueueNotify_script_origin, 0x0041ABA0, of PROLOGUE)
void BroLvl_gela_EndOn_QueueNotify_script_origin_5BB600(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BB600 push 0xFFFFFFFF
    Push(c, 0x34ED78u);  // 005BB602 push 0x34ED78
    c.eax = R32(c.fs_base);  // 005BB607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BB60D push eax
    W32(c.fs_base, c.esp);  // 005BB60E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 005BB615 sub esp, 0x64
    Push(c, c.esi);  // 005BB618 push esi
    c.esi = R32(c.esp + 0x78u);  // 005BB619 mov esi, [esp+0x78]
    Push(c, c.edi);  // 005BB61D push edi
    Push(c, 0x6730AE8u);  // 005BB61E push 0x6730AE8
    Push(c, c.esi);  // 005BB623 push esi
    CallAt(c, R32(0x922188u), 0x005BB62A);  // 005BB624 call [0x00922188]
    Push(c, 0x24F76131u);  // 005BB62A push 0x24F76131
    Push(c, c.esi);  // 005BB62F push esi
    CallAt(c, R32(0x9221A4u), 0x005BB636);  // 005BB630 call [0x009221A4]
    c.eax = c.esp + 0x64u;  // 005BB636 lea eax, [esp+0x64]
    Push(c, c.esi);  // 005BB63A push esi
    Push(c, c.eax);  // 005BB63B push eax
    CallAt(c, R32(0x922BA0u), 0x005BB642);  // 005BB63C call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005BB642 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005BB644 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x3Cu, c.ecx);  // 005BB64C mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005BB650 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 005BB653 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 005BB657 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 005BB65A lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005BB65E push ecx
    c.edx = c.esp + 0x28u;  // 005BB65F lea edx, [esp+0x28]
    Push(c, c.edx);  // 005BB663 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 005BB664 mov [esp+0x4C], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005BB668 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005BB66E movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005BB674 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922290u), 0x005BB680);  // 005BB67A call [0x00922290]
    c.edx = R32(c.esp + 0x34u);  // 005BB680 mov edx, [esp+0x34]
    LoadSS(c, 0, R32(0x83EBECu));  // 005BB684 movss xmm0, dword ptr [0x0083EBEC]
    c.ecx = R32(c.esp + 0x30u);  // 005BB68C mov ecx, [esp+0x30]
    c.eax = R32(c.esp + 0x2Cu);  // 005BB690 mov eax, [esp+0x2C]
    W32(c.esp + 0x40u, c.edx);  // 005BB694 mov [esp+0x40], edx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 005BB698 movss xmm1, dword ptr [esp+0x40]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005BB69E mulss xmm1, xmm0
    W32(c.esp + 0x9Cu, c.xmm[1].u[0]);  // 005BB6A2 movss [esp+0x9C], xmm1
    W32(c.esp + 0x3Cu, c.ecx);  // 005BB6AB mov [esp+0x3C], ecx
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 005BB6AF movss xmm1, dword ptr [esp+0x3C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005BB6B5 mulss xmm1, xmm0
    W32(c.esp + 0x38u, c.eax);  // 005BB6B9 mov [esp+0x38], eax
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 005BB6BD movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 005BB6C3 movss xmm1, dword ptr [esp+0x38]
    c.eax = c.esp + 0x80u;  // 005BB6C9 lea eax, [esp+0x80]
    Push(c, c.esi);  // 005BB6D0 push esi
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005BB6D1 mulss xmm1, xmm0
    Push(c, c.eax);  // 005BB6D5 push eax
    W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 005BB6D6 movss [esp+0x70], xmm1
    CallAt(c, R32(0x922B20u), 0x005BB6E2);  // 005BB6DC call [0x00922B20]
    c.ecx = R32(c.eax);  // 005BB6E2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005BB6E4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005BB6E7 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.ecx);  // 005BB6EA mov [esp+0x40], ecx
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 005BB6EE movss xmm2, dword ptr [esp+0x40]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x70u));  // 005BB6F4 addss xmm2, [esp+0x70]
    W32(c.esp + 0x48u, c.eax);  // 005BB6FA mov [esp+0x48], eax
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 005BB6FE movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xA4u));  // 005BB704 addss xmm0, [esp+0xA4]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F058u));  // 005BB70D addss xmm0, [0x0083F058]
    W32(c.esp + 0x44u, c.edx);  // 005BB715 mov [esp+0x44], edx
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 005BB719 movss xmm1, dword ptr [esp+0x44]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x30u));  // 005BB71F addss xmm1, [esp+0x30]
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 005BB725 movss [esp+0x40], xmm2
    c.ecx = R32(c.esp + 0x40u);  // 005BB72B mov ecx, [esp+0x40]
    c.esp = c.esp + 0x28u;  // 005BB72F add esp, 0x28
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 005BB732 movss [esp+0x1C], xmm1
    c.edx = R32(c.esp + 0x1Cu);  // 005BB738 mov edx, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005BB73C movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 005BB742 mov eax, [esp+0x20]
    W32(c.esp + 0x30u, c.ecx);  // 005BB746 mov [esp+0x30], ecx
    Push(c, 0x83AB88u);  // 005BB74A push 0x83AB88
    c.ecx = c.esp + 0x80u;  // 005BB74F lea ecx, [esp+0x80]
    W32(c.esp + 0x38u, c.edx);  // 005BB756 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 005BB75A mov [esp+0x3C], eax
    CallAt(c, 0x0011EB50, 0x005BB763);  // 005BB75E call 0x0011EB50
    Push(c, 0x0u);  // 005BB763 push 0x00
    c.ecx = c.esp + 0x34u;  // 005BB765 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005BB769 push ecx
    c.edx = c.esp + 0x84u;  // 005BB76A lea edx, [esp+0x84]
    W32(c.esp + 0x7Cu, 0x0u);  // 005BB771 mov dword ptr [esp+0x7C], 0x00
    Push(c, c.edx);  // 005BB779 push edx
    CallAt(c, R32(0x9222F0u), 0x005BB780);  // 005BB77A call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005BB780 add esp, 0x0C
    c.ecx = c.esp + 0x7Cu;  // 005BB783 lea ecx, [esp+0x7C]
    c.edi = c.eax;  // 005BB787 mov edi, eax
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 005BB789 mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BB796);  // 005BB791 call 0x0011D640
    Push(c, c.esi);  // 005BB796 push esi
    Push(c, c.edi);  // 005BB797 push edi
    CallAt(c, R32(0x9224FCu), 0x005BB79E);  // 005BB798 call [0x009224FC]
    c.xmm[0] = X86Xmm{};  // 005BB79E xorps xmm0, xmm0
    c.eax = c.esp + 0x44u;  // 005BB7A1 lea eax, [esp+0x44]
    Push(c, c.eax);  // 005BB7A5 push eax
    Push(c, c.edi);  // 005BB7A6 push edi
    Push(c, c.esi);  // 005BB7A7 push esi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005BB7A8 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005BB7AE movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005BB7B4 movss [esp+0x58], xmm0
    CallAt(c, R32(0x9228CCu), 0x005BB7C0);  // 005BB7BA call [0x009228CC]
    c.esp = c.esp + 0x14u;  // 005BB7C0 add esp, 0x14
    c.eax = 0x3D70A110u;  // 005BB7C3 mov eax, 0x3D70A110
    Push(c, c.eax);  // 005BB7C8 push eax
    Push(c, c.ecx);  // 005BB7C9 push ecx
    c.eax = c.esp;  // 005BB7CA mov eax, esp
    W32(c.esp + 0x84u, c.esp);  // 005BB7CC mov [esp+0x84], esp
    W32(c.eax, c.esi);  // 005BB7D3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005BB7DA);  // 005BB7D5 call 0x0011E570
    Push(c, c.esi);  // 005BB7DA push esi
    CallAt(c, R32(0x9228D0u), 0x005BB7E1);  // 005BB7DB call [0x009228D0]
    Push(c, 0x3DCCCCCDu);  // 005BB7E1 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005BB7EB);  // 005BB7E6 call 0x0011E4F0
    Push(c, c.edi);  // 005BB7EB push edi
    CallAt(c, R32(0x922540u), 0x005BB7F2);  // 005BB7EC call [0x00922540]
    c.ecx = R32(c.esp + 0x80u);  // 005BB7F2 mov ecx, [esp+0x80]
    c.esp = c.esp + 0x14u;  // 005BB7F9 add esp, 0x14
    c.edi = Pop(c);  // 005BB7FC pop edi
    W32(c.fs_base, c.ecx);  // 005BB7FD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005BB804 pop esi
    c.esp = c.esp + 0x70u;  // 005BB805 add esp, 0x70
    return Ret(c);  // 005BB808 ret
}

// BroLvl_gela_EndOn_Wait_BAN_BLO_HAW_Icouldusea (005C12D0): calls the script interface's Scr_EndOn, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_HAW_Icouldusea"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_HAW_BLO_Watchout"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_KEL_BLO_Ineedhelpo"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_Takethatyalousy"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_HAW_KEL_Getdown"); in an SEH frame, its script strings released
void BroLvl_gela_EndOn_Wait_BAN_BLO_HAW_Icouldusea(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005C12D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005C12D6 push 0xFFFFFFFF
    Push(c, 0x34F36Bu);  // 005C12D8 push 0x34F36B
    Push(c, c.eax);  // 005C12DD push eax
    c.eax = R32(0x921EBCu);  // 005C12DE mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005C12E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C12EA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 005C12EF push esi
    if (ua != 0) {  // 005C12F0 jz 0x005C12F7
        c.eax = c.eax + 0x4u;  // 005C12F2 add eax, 0x04
        goto loc_005C12F9;  // 005C12F5 jmp 0x005C12F9
    }
    c.eax = 0u;  // 005C12F7 xor eax, eax
loc_005C12F9:
    c.eax = R32(c.eax);  // 005C12F9 mov eax, [eax]
    Push(c, 0x91BCA81Au);  // 005C12FB push 0x91BCA81A
    Push(c, c.eax);  // 005C1300 push eax
    CallAt(c, R32(0x922188u), 0x005C1307);  // 005C1301 call [0x00922188]
    Push(c, 0x40A00000u);  // 005C1307 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005C1311);  // 005C130C call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005C1311 add esp, 0x0C
    Push(c, 0x8088FCu);  // 005C1314 push 0x8088FC
    c.ecx = c.esp + 0x8u;  // 005C1319 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C1322);  // 005C131D call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005C1322 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005C1327 mov eax, [eax+0x848]
    Push(c, 0x0u);  // 005C132D push 0x00
    Push(c, 0x0u);  // 005C132F push 0x00
    c.ecx = c.esp + 0xCu;  // 005C1331 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C1335 push ecx
    Push(c, c.eax);  // 005C1336 push eax
    W32(c.esp + 0x24u, 0x0u);  // 005C1337 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x005C1345);  // 005C133F call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005C1345 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005C1348 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C134B lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C134F mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C1358);  // 005C1353 call 0x0011D640
    Push(c, 0x3F800000u);  // 005C1358 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005C1363);  // 005C135D call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C1363 fadd [0x00808880]
    FstpF(c, c.esp);  // 005C1369 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C1371);  // 005C136C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C1371 add esp, 0x04
    Push(c, 0x808868u);  // 005C1374 push 0x808868
    c.ecx = c.esp + 0x8u;  // 005C1379 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C1382);  // 005C137D call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C1382 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005C1388 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005C138E push 0x00
    Push(c, 0x0u);  // 005C1390 push 0x00
    c.ecx = c.esp + 0xCu;  // 005C1392 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C1396 push ecx
    Push(c, c.eax);  // 005C1397 push eax
    W32(c.esp + 0x24u, 0x1u);  // 005C1398 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x005C13A6);  // 005C13A0 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C13A6 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C13A9 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C13AD mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C13B6);  // 005C13B1 call 0x0011D640
    Push(c, 0x40000000u);  // 005C13B6 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005C13C1);  // 005C13BB call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C13C1 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005C13C7 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C13CF);  // 005C13CA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C13CF add esp, 0x04
    Push(c, 0x8088E4u);  // 005C13D2 push 0x8088E4
    c.ecx = c.esp + 0x8u;  // 005C13D7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C13E0);  // 005C13DB call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C13E0 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005C13E6 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005C13EC push 0x00
    Push(c, 0x0u);  // 005C13EE push 0x00
    c.ecx = c.esp + 0xCu;  // 005C13F0 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C13F4 push ecx
    Push(c, c.eax);  // 005C13F5 push eax
    W32(c.esp + 0x24u, 0x2u);  // 005C13F6 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x92220Cu), 0x005C1404);  // 005C13FE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C1404 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C1407 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C140B mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C1414);  // 005C140F call 0x0011D640
    Push(c, 0x3F800000u);  // 005C1414 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005C141F);  // 005C1419 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C141F fadd [0x00808880]
    FstpF(c, c.esp);  // 005C1425 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C142D);  // 005C1428 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C142D add esp, 0x04
    Push(c, 0x8088CCu);  // 005C1430 push 0x8088CC
    c.ecx = c.esp + 0x8u;  // 005C1435 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C143E);  // 005C1439 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C143E mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005C1444 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005C144A push 0x00
    Push(c, 0x0u);  // 005C144C push 0x00
    c.ecx = c.esp + 0xCu;  // 005C144E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C1452 push ecx
    Push(c, c.eax);  // 005C1453 push eax
    W32(c.esp + 0x24u, 0x3u);  // 005C1454 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x92220Cu), 0x005C1462);  // 005C145C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C1462 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C1465 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C1469 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C1472);  // 005C146D call 0x0011D640
    Push(c, 0x40000000u);  // 005C1472 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005C147D);  // 005C1477 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C147D fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005C1483 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C148B);  // 005C1486 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C148B add esp, 0x04
    Push(c, 0x8088B8u);  // 005C148E push 0x8088B8
    c.ecx = c.esp + 0xCu;  // 005C1493 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C149C);  // 005C1497 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C149C mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005C14A2 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005C14A8 push 0x00
    Push(c, 0x0u);  // 005C14AA push 0x00
    c.ecx = c.esp + 0x10u;  // 005C14AC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005C14B0 push ecx
    Push(c, c.eax);  // 005C14B1 push eax
    W32(c.esp + 0x24u, 0x4u);  // 005C14B2 mov dword ptr [esp+0x24], 0x04
    CallAt(c, R32(0x92220Cu), 0x005C14C0);  // 005C14BA call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C14C0 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005C14C3 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 005C14C7 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C14D0);  // 005C14CB call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 005C14D0 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005C14D4 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C14DB pop esi
    c.esp = c.esp + 0x14u;  // 005C14DC add esp, 0x14
    return Ret(c);  // 005C14DF ret
}

// BroLvl_gela_Event8TunnelTank (005C4120): calls BroLvl_gela_WaitTriggerOff ("event8_tunnel_tank_trigger"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_dyn_vehicles2"), the script interface's GScr_SpawnVehicle ("m1340", "event8_italy_tank1_ambient_background", "v_m13"), Scr_StartThread_ent_str_PROLOGUE ("no_turret"), the script interface's GScr_GetVehicleNode ("targetname", "event8_tunnel_tank"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_SetSpeed, the script interface's GScr_Vehicle_StartPath; sets to 1 the bytes +0x40, +0x3C of an object it holds (the level object for a notify); threads of BroScr_TankGunHull_5; in an SEH frame, its script strings released
void BroLvl_gela_Event8TunnelTank(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C4120 push 0xFFFFFFFF
    Push(c, 0x34F621u);  // 005C4122 push 0x34F621
    c.eax = R32(c.fs_base);  // 005C4127 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C412D push eax
    W32(c.fs_base, c.esp);  // 005C412E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 005C4135 sub esp, 0x30
    Push(c, c.esi);  // 005C4138 push esi
    Push(c, c.ecx);  // 005C4139 push ecx
    c.ecx = c.esp;  // 005C413A mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005C413C mov [esp+0x1C], esp
    Push(c, 0x8096C4u);  // 005C4140 push 0x8096C4
    CallAt(c, 0x0011EB50, 0x005C414A);  // 005C4145 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C414F);  // 005C414A call 0x005BD600
    c.ecx = c.esp;  // 005C414F mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005C4151 mov [esp+0x10], esp
    Push(c, 0x808F34u);  // 005C4155 push 0x808F34
    CallAt(c, 0x0011EB50, 0x005C415F);  // 005C415A call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005C4164);  // 005C415F call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005C4164 add esp, 0x04
    Push(c, 0x7FECD8u);  // 005C4167 push 0x7FECD8
    c.ecx = c.esp + 0x10u;  // 005C416C lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005C4170 mov esi, eax
    CallAt(c, 0x0011EB50, 0x005C4177);  // 005C4172 call 0x0011EB50
    Push(c, 0x80969Cu);  // 005C4177 push 0x80969C
    c.ecx = c.esp + 0xCu;  // 005C417C lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, 0x0u);  // 005C4180 mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0011EB50, 0x005C418D);  // 005C4188 call 0x0011EB50
    Push(c, 0x7FECC0u);  // 005C418D push 0x7FECC0
    c.ecx = c.esp + 0x8u;  // 005C4192 lea ecx, [esp+0x08]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 005C4196 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011EB50, 0x005C41A0);  // 005C419B call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005C41A0 xorps xmm0, xmm0
    Push(c, c.esi);  // 005C41A3 push esi
    c.eax = c.esp + 0x20u;  // 005C41A4 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005C41A8 push eax
    c.ecx = c.esp + 0x30u;  // 005C41A9 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005C41AD push ecx
    c.edx = c.esp + 0x18u;  // 005C41AE lea edx, [esp+0x18]
    Push(c, c.edx);  // 005C41B2 push edx
    c.eax = c.esp + 0x18u;  // 005C41B3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005C41B7 push eax
    c.ecx = c.esp + 0x18u;  // 005C41B8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005C41BC push ecx
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 005C41BD mov byte ptr [esp+0x54], 0x02
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005C41C2 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005C41C8 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005C41CE movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005C41D4 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005C41DA movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005C41E0 movss [esp+0x48], xmm0
    CallAt(c, R32(0x9222FCu), 0x005C41EC);  // 005C41E6 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 005C41EC add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 005C41EF lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005C41F3 mov esi, eax
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 005C41F5 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x005C41FF);  // 005C41FA call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005C41FF lea ecx, [esp+0x08]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 005C4203 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x005C420D);  // 005C4208 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005C420D lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005C4211 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C421E);  // 005C4219 call 0x0011D640
    Push(c, 0x7F7820u);  // 005C421E push 0x7F7820
    c.ecx = c.esp + 0x10u;  // 005C4223 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005C422C);  // 005C4227 call 0x0011EB50
    Push(c, c.eax);  // 005C422C push eax
    Push(c, c.ecx);  // 005C422D push ecx
    c.eax = c.esp;  // 005C422E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005C4230 mov [esp+0x10], esp
    Push(c, 0x168350u);  // 005C4234 push 0x168350
    Push(c, 0x0u);  // 005C4239 push 0x00
    Push(c, 0x0u);  // 005C423B push 0x00
    Push(c, 0x0u);  // 005C423D push 0x00
    Push(c, 0x0u);  // 005C423F push 0x00
    W32(c.esp + 0x58u, 0x3u);  // 005C4241 mov dword ptr [esp+0x58], 0x03
    W32(c.eax, c.esi);  // 005C4249 mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x005C4250);  // 005C424B call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005C4250 add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 005C4253 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005C4257 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C4264);  // 005C425F call 0x0011D640
    Push(c, 0x82DDA8u);  // 005C4264 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005C4269 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005C4272);  // 005C426D call 0x0011EB50
    Push(c, 0x809688u);  // 005C4272 push 0x809688
    c.ecx = c.esp + 0x14u;  // 005C4277 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0x4u);  // 005C427B mov dword ptr [esp+0x40], 0x04
    CallAt(c, 0x0011EB50, 0x005C4288);  // 005C4283 call 0x0011EB50
    Push(c, 0x0u);  // 005C4288 push 0x00
    Push(c, 0x0u);  // 005C428A push 0x00
    c.edx = c.esp + 0x1Cu;  // 005C428C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005C4290 push edx
    c.eax = c.esp + 0x1Cu;  // 005C4291 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005C4295 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 005C4296 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, R32(0x9221D0u), 0x005C42A1);  // 005C429B call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005C42A1 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005C42A4 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 005C42A8 mov [esp+0x18], eax
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 005C42AC mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011D640, 0x005C42B6);  // 005C42B1 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005C42B6 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005C42BA mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C42C7);  // 005C42C2 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005C42C7 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005C42CB push ecx
    Push(c, c.esi);  // 005C42CC push esi
    CallAt(c, R32(0x92287Cu), 0x005C42D3);  // 005C42CD call [0x0092287C]
    Push(c, 0x461C4000u);  // 005C42D3 push 0x461C4000
    Push(c, 0x40000000u);  // 005C42D8 push 0x40000000
    Push(c, c.esi);  // 005C42DD push esi
    CallAt(c, R32(0x922890u), 0x005C42E4);  // 005C42DE call [0x00922890]
    Push(c, c.esi);  // 005C42E4 push esi
    CallAt(c, R32(0x922880u), 0x005C42EB);  // 005C42E5 call [0x00922880]
    c.ecx = R32(c.esp + 0x4Cu);  // 005C42EB mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 005C42EF add esp, 0x18
    W32(c.fs_base, c.ecx);  // 005C42F2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C42F9 pop esi
    c.esp = c.esp + 0x3Cu;  // 005C42FA add esp, 0x3C
    return Ret(c);  // 005C42FD ret
}

// BroLvl_gela_WaitTill_GetEntArray_pos_objective (005C76D0): calls Scr_WaitTill, the script interface's GScr_GetEntArray ("pos_objective_"), DynArray_PushBack, DynArray_Resize ("active"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's Scr_SetObjectiveState ("current"); in an SEH frame, its script strings released
void BroLvl_gela_WaitTill_GetEntArray_pos_objective(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005C76D0 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921EBCu);  // 005C76D6 mov ecx, [0x00921EBC]
    Push(c, 0xFFFFFFFFu);  // 005C76DC push 0xFFFFFFFF
    Push(c, 0x34F8FBu);  // 005C76DE push 0x34F8FB
    Push(c, c.eax);  // 005C76E3 push eax
    W32(c.fs_base, c.esp);  // 005C76E4 mov fs:[0x00000000], esp
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8C0u)));  // 005C76EB mov al, byte ptr [ecx+0x8C0]
    c.esp = c.esp - 0x24u;  // 005C76F1 sub esp, 0x24
    ua = (c.eax & 0xFF);
    Push(c, c.ebp);  // 005C76F6 push ebp
    Push(c, c.esi);  // 005C76F7 push esi
    Push(c, c.edi);  // 005C76F8 push edi
    if (ua != 0) {  // 005C76F9 jz 0x005C7715
        c.eax = 0x73E25749u;  // 005C76FB mov eax, 0x73E25749
        Push(c, c.eax);  // 005C7700 push eax
        Push(c, c.ecx);  // 005C7701 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 005C7702 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 005C7705 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 005C7707 mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 005C770B mov [eax], ecx
        CallAt(c, 0x0011E570, 0x005C7712);  // 005C770D call 0x0011E570
        c.esp = c.esp + 0x8u;  // 005C7712 add esp, 0x08
    }
    c.edi = 0u;  // 005C7715 xor edi, edi
    c.esi = 0x1u;  // 005C7717 mov esi, 0x01
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005C771C or ebp, 0xFFFFFFFF
loc_005C7720:
    Push(c, c.esi);  // 005C7720 push esi
    c.edx = c.esp + 0x18u;  // 005C7721 lea edx, [esp+0x18]
    Push(c, 0x80A300u);  // 005C7725 push 0x80A300
    Push(c, c.edx);  // 005C772A push edx
    CallAt(c, 0x0011A7D0, 0x005C7730);  // 005C772B call 0x0011A7D0
    Push(c, 0x0u);  // 005C7730 push 0x00
    Push(c, 0x0u);  // 005C7732 push 0x00
    Push(c, 0x0u);  // 005C7734 push 0x00
    Push(c, 0xD786B4Cu);  // 005C7736 push 0xD786B4C
    Push(c, c.eax);  // 005C773B push eax
    W32(c.esp + 0x58u, 0x0u);  // 005C773C mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x9221C4u), 0x005C774A);  // 005C7744 call [0x009221C4]
    c.ecx = R32(0x921EBCu);  // 005C774A mov ecx, [0x00921EBC]
    W32(c.esp + 0x2Cu, c.eax);  // 005C7750 mov [esp+0x2C], eax
    c.esp = c.esp + 0x20u;  // 005C7754 add esp, 0x20
    c.eax = c.esp + 0xCu;  // 005C7757 lea eax, [esp+0x0C]
    c.ecx = c.ecx + 0x880u;  // 005C775B add ecx, 0x880
    Push(c, c.eax);  // 005C7761 push eax
    CallAt(c, 0x00015B50, 0x005C7767);  // 005C7762 call 0x00015B50
    c.ecx = c.esp + 0x14u;  // 005C7767 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.ebp);  // 005C776B mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x005C7774);  // 005C776F call 0x0011D640
    c.esi = c.esi + 1u;  // 005C7774 inc esi
    c.edi = c.edi + 1u;  // 005C7775 inc edi
    c.eax = 0u;  // 005C7776 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x19u)) ? 1u : 0u);  // 005C777B setl al
    if (c.eax != 0) goto loc_005C7720;  // 005C7780 jnz 0x005C7720
    Push(c, 0x83AECCu);  // 005C7782 push 0x83AECC
    c.ecx = c.esp + 0x10u;  // 005C7787 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005C7790);  // 005C778B call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005C7790 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x888u);  // 005C7796 mov eax, [esi+0x888]
    c.esi = c.esi + 0x880u;  // 005C779C add esi, 0x880
    c.edi = 0x2u;  // 005C77A2 mov edi, 0x02
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x38u, 0x1u);  // 005C77A9 mov dword ptr [esp+0x38], 0x01
    if (ua <= ub) {  // 005C77B1 jnbe 0x005C77BE
        Push(c, 0x6u);  // 005C77B3 push 0x06
        Push(c, 0x3u);  // 005C77B5 push 0x03
        c.ecx = c.esi;  // 005C77B7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005C77BE);  // 005C77B9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005C77BE mov eax, [esi]
    c.ecx = R32(c.eax + 0x8u);  // 005C77C0 mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 005C77C3 add eax, 0x08
    Push(c, c.ecx);  // 005C77C6 push ecx
    c.edx = c.esp + 0x28u;  // 005C77C7 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005C77CB push edx
    CallAt(c, R32(0x922B20u), 0x005C77D2);  // 005C77CC call [0x00922B20]
    c.ecx = R32(c.eax);  // 005C77D2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005C77D4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005C77D7 mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.ecx);  // 005C77DA mov [esp+0x20], ecx
    c.ecx = c.esp + 0x20u;  // 005C77DE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005C77E2 push ecx
    W32(c.esp + 0x28u, c.edx);  // 005C77E3 mov [esp+0x28], edx
    Push(c, 0xFD19C74Au);  // 005C77E7 push 0xFD19C74A
    c.edx = c.esp + 0x1Cu;  // 005C77EC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005C77F0 push edx
    Push(c, 0x1u);  // 005C77F1 push 0x01
    W32(c.esp + 0x38u, c.eax);  // 005C77F3 mov [esp+0x38], eax
    CallAt(c, R32(0x9222B4u), 0x005C77FD);  // 005C77F7 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 005C77FD add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 005C7800 lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.ebp);  // 005C7804 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x005C780D);  // 005C7808 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 005C780D push 0x83AE6C
    c.ecx = c.esp + 0x14u;  // 005C7812 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C781B);  // 005C7816 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 005C781B lea eax, [esp+0x10]
    Push(c, c.eax);  // 005C781F push eax
    Push(c, 0x1u);  // 005C7820 push 0x01
    W32(c.esp + 0x40u, c.edi);  // 005C7822 mov [esp+0x40], edi
    CallAt(c, R32(0x9222BCu), 0x005C782C);  // 005C7826 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005C782C add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005C782F lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebp);  // 005C7833 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x005C783C);  // 005C7837 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 005C783C mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 005C7840 pop edi
    c.esi = Pop(c);  // 005C7841 pop esi
    W32(c.fs_base, c.ecx);  // 005C7842 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005C7849 pop ebp
    c.esp = c.esp + 0x30u;  // 005C784A add esp, 0x30
    return Ret(c);  // 005C784D ret
}

// BroLvl_gela_DynArray_Resize_GetOrigin (005C7F20): calls DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's GScr_SetGoalPos, Scr_Wait, DynArray_Resize, the script interface's GScr_SetGoalEntity, Scr_Free; in an SEH frame, its script strings released
void BroLvl_gela_DynArray_Resize_GetOrigin(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005C7F20 push 0xFFFFFFFF
    Push(c, 0x34F96Du);  // 005C7F22 push 0x34F96D
    c.eax = R32(c.fs_base);  // 005C7F27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C7F2D push eax
    W32(c.fs_base, c.esp);  // 005C7F2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005C7F35 sub esp, 0x1C
    Push(c, c.ebx);  // 005C7F38 push ebx
    Push(c, c.ebp);  // 005C7F39 push ebp
    Push(c, c.esi);  // 005C7F3A push esi
    Push(c, c.edi);  // 005C7F3B push edi
    c.edi = R32(c.esp + 0x48u);  // 005C7F3C mov edi, [esp+0x48]
    c.ebp = R32(c.esp + 0x40u);  // 005C7F40 mov ebp, [esp+0x40]
    c.ebx = 0u;  // 005C7F44 xor ebx, ebx
    c.eax = 0u;  // 005C7F46 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebx)) ? 1u : 0u);  // 005C7F4A setnle al
    W32(c.esp + 0x34u, c.ebx);  // 005C7F4D mov [esp+0x34], ebx
    W32(c.esp + 0x10u, c.edi);  // 005C7F51 mov [esp+0x10], edi
    if (c.eax == c.ebx) goto loc_005C7FFA;  // 005C7F57 jz 0x005C7FFA
    c.esi = 0x1u;  // 005C7F5D mov esi, 0x01
    goto loc_005C7F68;  // 005C7F62 jmp 0x005C7F68
loc_005C7F64:
    c.edi = R32(c.esp + 0x48u);  // 005C7F64 mov edi, [esp+0x48]
loc_005C7F68:
    c.eax = c.esi - 0x1u;  // 005C7F68 lea eax, [esi-0x01]
    if (c.eax >= c.edi) {  // 005C7F6D jb 0x005C7F81
        c.eax = c.esi + 0x3u;  // 005C7F6F lea eax, [esi+0x03]
        Push(c, c.eax);  // 005C7F72 push eax
        Push(c, c.esi);  // 005C7F73 push esi
        c.ecx = c.esp + 0x48u;  // 005C7F74 lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x005C7F7D);  // 005C7F78 call 0x00015A90
        c.ebp = R32(c.esp + 0x40u);  // 005C7F7D mov ebp, [esp+0x40]
    }
    c.edi = c.ebx + c.ebp * 1;  // 005C7F81 lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 005C7F84 mov eax, edi
    c.ecx = R32(c.eax);  // 005C7F86 mov ecx, [eax]
    Push(c, c.ecx);  // 005C7F88 push ecx
    c.edx = c.esp + 0x24u;  // 005C7F89 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005C7F8D push edx
    CallAt(c, R32(0x922B20u), 0x005C7F94);  // 005C7F8E call [0x00922B20]
    c.ecx = R32(c.eax);  // 005C7F94 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 005C7F96 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005C7F9A mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x50u);  // 005C7F9D mov ecx, [esp+0x50]
    W32(c.esp + 0x20u, c.edx);  // 005C7FA1 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 005C7FA5 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.eax);  // 005C7FA8 mov [esp+0x24], eax
    c.eax = c.esi - 0x1u;  // 005C7FAC lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 005C7FAF add esp, 0x08
    if (c.eax >= c.ecx) {  // 005C7FB4 jb 0x005C7FCB
        c.ecx = c.esi + 0x3u;  // 005C7FB6 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 005C7FB9 push ecx
        Push(c, c.esi);  // 005C7FBA push esi
        c.ecx = c.esp + 0x48u;  // 005C7FBB lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x005C7FC4);  // 005C7FBF call 0x00015A90
        c.ebp = R32(c.esp + 0x40u);  // 005C7FC4 mov ebp, [esp+0x40]
        c.edi = c.ebx + c.ebp * 1;  // 005C7FC8 lea edi, [ebx+ebp*1]
    }
    c.eax = R32(c.edi);  // 005C7FCB mov eax, [edi]
    c.edx = c.esp + 0x14u;  // 005C7FCD lea edx, [esp+0x14]
    Push(c, c.edx);  // 005C7FD1 push edx
    Push(c, c.eax);  // 005C7FD2 push eax
    CallAt(c, R32(0x922684u), 0x005C7FD9);  // 005C7FD3 call [0x00922684]
    c.edx = R32(c.esp + 0x18u);  // 005C7FD9 mov edx, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 005C7FDD add esp, 0x08
    c.esi = c.esi + 1u;  // 005C7FE0 inc esi
    c.ecx = 0u;  // 005C7FE1 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 005C7FE3 lea eax, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 005C7FE6 add ebx, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 005C7FEB setl cl
    c.eax = c.ecx;  // 005C7FEE mov eax, ecx
    if (c.eax != 0) goto loc_005C7F64;  // 005C7FF2 jnz 0x005C7F64
    c.edi = c.edx;  // 005C7FF8 mov edi, edx
loc_005C7FFA:
    c.eax = 0u;  // 005C7FFA xor eax, eax
    c.esi = 0u;  // 005C7FFC xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 005C8000 setnle al
    if (c.eax == 0) goto loc_005C805C;  // 005C8005 jz 0x005C805C
    c.ebx = R32(c.esp + 0x4Cu);  // 005C8007 mov ebx, [esp+0x4C]
    goto loc_005C8010;  // 005C800B jmp 0x005C8010
loc_005C8010:
    Push(c, c.ebx);  // 005C8010 push ebx
    CallAt(c, 0x0011E4F0, 0x005C8016);  // 005C8011 call 0x0011E4F0
    c.eax = R32(c.esp + 0x4Cu);  // 005C8016 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x4u;  // 005C801A add esp, 0x04
    if (c.esi >= c.eax) {  // 005C801F jb 0x005C8036
        c.eax = c.esi + 0x1u;  // 005C8021 lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 005C8024 lea edx, [eax+0x03]
        Push(c, c.edx);  // 005C8027 push edx
        Push(c, c.eax);  // 005C8028 push eax
        c.ecx = c.esp + 0x48u;  // 005C8029 lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x005C8032);  // 005C802D call 0x00015A90
        c.ebp = R32(c.esp + 0x40u);  // 005C8032 mov ebp, [esp+0x40]
    }
    c.eax = R32(0x921EBCu);  // 005C8036 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005C803B mov eax, [eax+0x7F8]
    c.ecx = R32(c.ebp + c.esi * 4);  // 005C8041 mov ecx, [ebp+esi*4]
    Push(c, c.eax);  // 005C8045 push eax
    Push(c, c.ecx);  // 005C8046 push ecx
    CallAt(c, R32(0x92268Cu), 0x005C804D);  // 005C8047 call [0x0092268C]
    c.esp = c.esp + 0x8u;  // 005C804D add esp, 0x08
    c.esi = c.esi + 1u;  // 005C8050 inc esi
    c.eax = 0u;  // 005C8051 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 005C8055 setl al
    if (c.eax != 0) goto loc_005C8010;  // 005C805A jnz 0x005C8010
loc_005C805C:
    ua = c.ebp;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 005C805E mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != 0) {  // 005C8066 jz 0x005C8071
        Push(c, c.ebp);  // 005C8068 push ebp
        CallAt(c, 0x002F5E10, 0x005C806E);  // 005C8069 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005C806E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 005C8071 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 005C8075 pop edi
    c.esi = Pop(c);  // 005C8076 pop esi
    c.ebp = Pop(c);  // 005C8077 pop ebp
    c.ebx = Pop(c);  // 005C8078 pop ebx
    W32(c.fs_base, c.ecx);  // 005C8079 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 005C8080 add esp, 0x28
    return Ret(c);  // 005C8083 ret
}

// BroLvl_gela_WaitTill_ClearAnim_ent_event03_mortar_pit_shoot (005C8090): calls Scr_WaitTill, the script interface's GScr_ClearAnim (2 times), the script interface's Scr_QueueNotify, Scr_GetEntArray ("ent_event03_mortar_pit_shooter"), DynArray_Resize, the script interface's Scr_QueueNotify, BroScr_PutGunInHand, Scr_Free (notify hashes 0xFFFFFFFF, 0xDE7C9214); sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_WaitTill_ClearAnim_ent_event03_mortar_pit_shoot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005C8090 push 0xFFFFFFFF
    Push(c, 0x34F987u);  // 005C8092 push 0x34F987
    c.eax = R32(c.fs_base);  // 005C8097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C809D push eax
    W32(c.fs_base, c.esp);  // 005C809E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005C80A5 sub esp, 0x10
    Push(c, c.ebx);  // 005C80A8 push ebx
    Push(c, c.esi);  // 005C80A9 push esi
    Push(c, c.edi);  // 005C80AA push edi
    c.edi = R32(c.esp + 0x2Cu);  // 005C80AB mov edi, [esp+0x2C]
    c.eax = 0xCE270885u;  // 005C80AF mov eax, 0xCE270885
    Push(c, c.eax);  // 005C80B4 push eax
    Push(c, c.ecx);  // 005C80B5 push ecx
    c.eax = c.esp;  // 005C80B6 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005C80B8 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005C80BC mov [eax], edi
    CallAt(c, 0x0011E570, 0x005C80C3);  // 005C80BE call 0x0011E570
    c.eax = R32(0x8C986Cu);  // 005C80C3 mov eax, [0x008C986C]
    c.ebx = 0u;  // 005C80C8 xor ebx, ebx
    Push(c, c.ebx);  // 005C80CA push ebx
    Push(c, c.eax);  // 005C80CB push eax
    Push(c, c.edi);  // 005C80CC push edi
    CallAt(c, R32(0x9225D4u), 0x005C80D3);  // 005C80CD call [0x009225D4]
    c.ecx = R32(0x8C9860u);  // 005C80D3 mov ecx, [0x008C9860]
    Push(c, c.ebx);  // 005C80D9 push ebx
    Push(c, c.ecx);  // 005C80DA push ecx
    Push(c, c.edi);  // 005C80DB push edi
    CallAt(c, R32(0x9225D4u), 0x005C80E2);  // 005C80DC call [0x009225D4]
    c.eax = R32(0x921EBCu);  // 005C80E2 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x20u;  // 005C80E7 add esp, 0x20
    if (c.eax != c.ebx) {  // 005C80EC jz 0x005C80F3
        c.eax = c.eax + 0x4u;  // 005C80EE add eax, 0x04
        goto loc_005C80F5;  // 005C80F1 jmp 0x005C80F5
    }
    c.eax = 0u;  // 005C80F3 xor eax, eax
loc_005C80F5:
    c.eax = R32(c.eax);  // 005C80F5 mov eax, [eax]
    Push(c, 0xDE7C9214u);  // 005C80F7 push 0xDE7C9214
    Push(c, c.eax);  // 005C80FC push eax
    CallAt(c, R32(0x9221A4u), 0x005C8103);  // 005C80FD call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005C8103 add esp, 0x08
    W32(c.esp + 0x10u, c.ebx);  // 005C8106 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 005C810A mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005C810E mov [esp+0x18], ebx
    Push(c, 0x80A310u);  // 005C8112 push 0x80A310
    c.ecx = c.esp + 0x30u;  // 005C8117 lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, c.ebx);  // 005C811B mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x005C8124);  // 005C811F call 0x0011EB50
    Push(c, c.ebx);  // 005C8124 push ebx
    c.edx = c.esp + 0x14u;  // 005C8125 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005C8129 push edx
    c.eax = 0x93C97595u;  // 005C812A mov eax, 0x93C97595
    Push(c, c.eax);  // 005C812F push eax
    c.eax = c.esp + 0x38u;  // 005C8130 lea eax, [esp+0x38]
    Push(c, c.eax);  // 005C8134 push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 005C8135 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x005C813F);  // 005C813A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005C813F add esp, 0x10
    c.ecx = c.esp + 0x2Cu;  // 005C8142 lea ecx, [esp+0x2C]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 005C8146 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x005C814F);  // 005C814A call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 005C814F mov ecx, [esp+0x18]
    c.eax = 0u;  // 005C8153 xor eax, eax
    c.esi = 0u;  // 005C8155 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005C8159 setnle al
    if (c.eax == c.ebx) goto loc_005C81A6;  // 005C815E jz 0x005C81A6
loc_005C8160:
    if (c.esi < c.ecx) {  // 005C8162 jnb 0x005C816D
        c.ecx = R32(c.esp + 0x10u);  // 005C8164 mov ecx, [esp+0x10]
        c.eax = c.ecx + c.esi * 4;  // 005C8168 lea eax, [ecx+esi*4]
        goto loc_005C8185;  // 005C816B jmp 0x005C8185
    }
    c.eax = c.esi + 0x1u;  // 005C816D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005C8170 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005C8173 push edx
    Push(c, c.eax);  // 005C8174 push eax
    c.ecx = c.esp + 0x18u;  // 005C8175 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x005C817E);  // 005C8179 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 005C817E mov eax, [esp+0x10]
    c.eax = c.eax + c.esi * 4;  // 005C8182 lea eax, [eax+esi*4]
loc_005C8185:
    c.eax = R32(c.eax);  // 005C8185 mov eax, [eax]
    Push(c, 0xDE7C9214u);  // 005C8187 push 0xDE7C9214
    Push(c, c.eax);  // 005C818C push eax
    CallAt(c, R32(0x9221A4u), 0x005C8193);  // 005C818D call [0x009221A4]
    c.ecx = R32(c.esp + 0x20u);  // 005C8193 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 005C8197 add esp, 0x08
    c.esi = c.esi + 1u;  // 005C819A inc esi
    c.eax = 0u;  // 005C819B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005C819F setl al
    if (c.eax != c.ebx) goto loc_005C8160;  // 005C81A4 jnz 0x005C8160
loc_005C81A6:
    c.eax = 0x7151174u;  // 005C81A6 mov eax, 0x7151174
    Push(c, c.eax);  // 005C81AB push eax
    Push(c, c.ecx);  // 005C81AC push ecx
    c.eax = c.esp;  // 005C81AD mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005C81AF mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005C81B3 mov [eax], edi
    CallAt(c, 0x001AD3F0, 0x005C81BA);  // 005C81B5 call 0x001AD3F0
    c.eax = R32(c.esp + 0x18u);  // 005C81BA mov eax, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 005C81BE add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005C81C3 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 005C81CB jz 0x005C81D6
        Push(c, c.eax);  // 005C81CD push eax
        CallAt(c, 0x002F5E10, 0x005C81D3);  // 005C81CE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005C81D3 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 005C81D6 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 005C81DA pop edi
    c.esi = Pop(c);  // 005C81DB pop esi
    W32(c.fs_base, c.ecx);  // 005C81DC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005C81E3 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005C81E4 add esp, 0x1C
    return Ret(c);  // 005C81E7 ret
}

// BroLvl_gela_WaitTill_ClearAnim_ent_event03_mortar_pit_shoot_5C81F0 (005C81F0): calls Scr_WaitTill, the script interface's GScr_ClearAnim (2 times), the script interface's Scr_QueueNotify, Scr_GetEntArray ("ent_event03_mortar_pit_shooter"), DynArray_Resize, the script interface's Scr_QueueNotify, BroScr_PutGunInHand, Scr_Free (notify hashes 0xFFFFFFFF, 0xDE7C9214); sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_gela_WaitTill_ClearAnim_ent_event03_mortar_pit_shoot, 0x005C8090, of GELA)
void BroLvl_gela_WaitTill_ClearAnim_ent_event03_mortar_pit_shoot_5C81F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005C81F0 push 0xFFFFFFFF
    Push(c, 0x34F9A1u);  // 005C81F2 push 0x34F9A1
    c.eax = R32(c.fs_base);  // 005C81F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C81FD push eax
    W32(c.fs_base, c.esp);  // 005C81FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005C8205 sub esp, 0x10
    Push(c, c.ebx);  // 005C8208 push ebx
    Push(c, c.esi);  // 005C8209 push esi
    Push(c, c.edi);  // 005C820A push edi
    c.edi = R32(c.esp + 0x2Cu);  // 005C820B mov edi, [esp+0x2C]
    c.eax = 0xCE270885u;  // 005C820F mov eax, 0xCE270885
    Push(c, c.eax);  // 005C8214 push eax
    Push(c, c.ecx);  // 005C8215 push ecx
    c.eax = c.esp;  // 005C8216 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005C8218 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005C821C mov [eax], edi
    CallAt(c, 0x0011E570, 0x005C8223);  // 005C821E call 0x0011E570
    c.eax = R32(0x8C989Cu);  // 005C8223 mov eax, [0x008C989C]
    c.ebx = 0u;  // 005C8228 xor ebx, ebx
    Push(c, c.ebx);  // 005C822A push ebx
    Push(c, c.eax);  // 005C822B push eax
    Push(c, c.edi);  // 005C822C push edi
    CallAt(c, R32(0x9225D4u), 0x005C8233);  // 005C822D call [0x009225D4]
    c.ecx = R32(0x8C9890u);  // 005C8233 mov ecx, [0x008C9890]
    Push(c, c.ebx);  // 005C8239 push ebx
    Push(c, c.ecx);  // 005C823A push ecx
    Push(c, c.edi);  // 005C823B push edi
    CallAt(c, R32(0x9225D4u), 0x005C8242);  // 005C823C call [0x009225D4]
    c.eax = R32(0x921EBCu);  // 005C8242 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x20u;  // 005C8247 add esp, 0x20
    if (c.eax != c.ebx) {  // 005C824C jz 0x005C8253
        c.eax = c.eax + 0x4u;  // 005C824E add eax, 0x04
        goto loc_005C8255;  // 005C8251 jmp 0x005C8255
    }
    c.eax = 0u;  // 005C8253 xor eax, eax
loc_005C8255:
    c.eax = R32(c.eax);  // 005C8255 mov eax, [eax]
    Push(c, 0xDE7C9214u);  // 005C8257 push 0xDE7C9214
    Push(c, c.eax);  // 005C825C push eax
    CallAt(c, R32(0x9221A4u), 0x005C8263);  // 005C825D call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005C8263 add esp, 0x08
    W32(c.esp + 0x10u, c.ebx);  // 005C8266 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 005C826A mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005C826E mov [esp+0x18], ebx
    Push(c, 0x80A310u);  // 005C8272 push 0x80A310
    c.ecx = c.esp + 0x30u;  // 005C8277 lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, c.ebx);  // 005C827B mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x005C8284);  // 005C827F call 0x0011EB50
    Push(c, c.ebx);  // 005C8284 push ebx
    c.edx = c.esp + 0x14u;  // 005C8285 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005C8289 push edx
    c.eax = 0x93C97595u;  // 005C828A mov eax, 0x93C97595
    Push(c, c.eax);  // 005C828F push eax
    c.eax = c.esp + 0x38u;  // 005C8290 lea eax, [esp+0x38]
    Push(c, c.eax);  // 005C8294 push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 005C8295 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x005C829F);  // 005C829A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005C829F add esp, 0x10
    c.ecx = c.esp + 0x2Cu;  // 005C82A2 lea ecx, [esp+0x2C]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 005C82A6 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x005C82AF);  // 005C82AA call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 005C82AF mov ecx, [esp+0x18]
    c.eax = 0u;  // 005C82B3 xor eax, eax
    c.esi = 0u;  // 005C82B5 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005C82B9 setnle al
    if (c.eax == c.ebx) goto loc_005C8306;  // 005C82BE jz 0x005C8306
loc_005C82C0:
    if (c.esi < c.ecx) {  // 005C82C2 jnb 0x005C82CD
        c.ecx = R32(c.esp + 0x10u);  // 005C82C4 mov ecx, [esp+0x10]
        c.eax = c.ecx + c.esi * 4;  // 005C82C8 lea eax, [ecx+esi*4]
        goto loc_005C82E5;  // 005C82CB jmp 0x005C82E5
    }
    c.eax = c.esi + 0x1u;  // 005C82CD lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005C82D0 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005C82D3 push edx
    Push(c, c.eax);  // 005C82D4 push eax
    c.ecx = c.esp + 0x18u;  // 005C82D5 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x005C82DE);  // 005C82D9 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 005C82DE mov eax, [esp+0x10]
    c.eax = c.eax + c.esi * 4;  // 005C82E2 lea eax, [eax+esi*4]
loc_005C82E5:
    c.eax = R32(c.eax);  // 005C82E5 mov eax, [eax]
    Push(c, 0xDE7C9214u);  // 005C82E7 push 0xDE7C9214
    Push(c, c.eax);  // 005C82EC push eax
    CallAt(c, R32(0x9221A4u), 0x005C82F3);  // 005C82ED call [0x009221A4]
    c.ecx = R32(c.esp + 0x20u);  // 005C82F3 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 005C82F7 add esp, 0x08
    c.esi = c.esi + 1u;  // 005C82FA inc esi
    c.eax = 0u;  // 005C82FB xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005C82FF setl al
    if (c.eax != c.ebx) goto loc_005C82C0;  // 005C8304 jnz 0x005C82C0
loc_005C8306:
    c.eax = 0x7151174u;  // 005C8306 mov eax, 0x7151174
    Push(c, c.eax);  // 005C830B push eax
    Push(c, c.ecx);  // 005C830C push ecx
    c.eax = c.esp;  // 005C830D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005C830F mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005C8313 mov [eax], edi
    CallAt(c, 0x001AD3F0, 0x005C831A);  // 005C8315 call 0x001AD3F0
    c.eax = R32(c.esp + 0x18u);  // 005C831A mov eax, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 005C831E add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005C8323 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 005C832B jz 0x005C8336
        Push(c, c.eax);  // 005C832D push eax
        CallAt(c, 0x002F5E10, 0x005C8333);  // 005C832E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005C8333 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 005C8336 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 005C833A pop edi
    c.esi = Pop(c);  // 005C833B pop esi
    W32(c.fs_base, c.ecx);  // 005C833C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005C8343 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005C8344 add esp, 0x1C
    return Ret(c);  // 005C8347 ret
}

// BroLvl_gela_C47Mini (005C8B00): calls the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_c47_mini"), the script interface's ScrEnt_SetAngles, the script interface's Ent_SetInList, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName ("movedone"), the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_gela_C47Mini(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C8B00 push 0xFFFFFFFF
    Push(c, 0x34FA77u);  // 005C8B02 push 0x34FA77
    c.eax = R32(c.fs_base);  // 005C8B07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C8B0D push eax
    W32(c.fs_base, c.esp);  // 005C8B0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005C8B15 sub esp, 0x1C
    Push(c, c.esi);  // 005C8B18 push esi
    Push(c, 0x83AB98u);  // 005C8B19 push 0x83AB98
    c.ecx = c.esp + 0x8u;  // 005C8B1E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C8B27);  // 005C8B22 call 0x0011EB50
    c.eax = R32(c.esp + 0x30u);  // 005C8B27 mov eax, [esp+0x30]
    Push(c, c.eax);  // 005C8B2B push eax
    c.ecx = c.esp + 0x18u;  // 005C8B2C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005C8B30 push ecx
    W32(c.esp + 0x30u, 0x0u);  // 005C8B31 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x922B20u), 0x005C8B3F);  // 005C8B39 call [0x00922B20]
    c.edx = R32(c.eax);  // 005C8B3F mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 005C8B41 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 005C8B45 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 005C8B48 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 005C8B4C mov edx, [eax+0x08]
    Push(c, 0x0u);  // 005C8B4F push 0x00
    c.eax = c.esp + 0x14u;  // 005C8B51 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005C8B55 push eax
    c.ecx = c.esp + 0x14u;  // 005C8B56 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005C8B5A push ecx
    W32(c.esp + 0x24u, c.edx);  // 005C8B5B mov [esp+0x24], edx
    CallAt(c, R32(0x9222F0u), 0x005C8B65);  // 005C8B5F call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005C8B65 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005C8B68 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005C8B6C mov esi, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005C8B6E mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C8B7B);  // 005C8B76 call 0x0011D640
    Push(c, 0x80A3A4u);  // 005C8B7B push 0x80A3A4
    c.ecx = c.esp + 0x8u;  // 005C8B80 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C8B89);  // 005C8B84 call 0x0011EB50
    c.edx = R32(c.esp + 0x38u);  // 005C8B89 mov edx, [esp+0x38]
    Push(c, c.edx);  // 005C8B8D push edx
    c.eax = c.esp + 0x8u;  // 005C8B8E lea eax, [esp+0x08]
    Push(c, c.eax);  // 005C8B92 push eax
    Push(c, c.esi);  // 005C8B93 push esi
    W32(c.esp + 0x34u, 0x1u);  // 005C8B94 mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x922548u), 0x005C8BA2);  // 005C8B9C call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005C8BA2 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 005C8BA5 lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005C8BA9 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C8BB6);  // 005C8BB1 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005C8BB6 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 005C8BB9 movss xmm1, dword ptr [0x0083EB64]
    c.esp = c.esp - 0xCu;  // 005C8BC1 sub esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005C8BC4 movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 005C8BCA mov edx, [esp+0x14]
    c.ecx = c.esp;  // 005C8BCE mov ecx, esp
    W32(c.ecx, c.edx);  // 005C8BD0 mov [ecx], edx
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 005C8BD2 movss [esp+0x18], xmm1
    c.eax = R32(c.esp + 0x18u);  // 005C8BD8 mov eax, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005C8BDC movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 005C8BE2 mov edx, [esp+0x1C]
    W32(c.ecx + 0x4u, c.eax);  // 005C8BE6 mov [ecx+0x04], eax
    Push(c, c.esi);  // 005C8BE9 push esi
    W32(c.ecx + 0x8u, c.edx);  // 005C8BEA mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x005C8BF3);  // 005C8BED call [0x00922BA4]
    Push(c, 0x1u);  // 005C8BF3 push 0x01
    Push(c, c.esi);  // 005C8BF5 push esi
    CallAt(c, R32(0x922560u), 0x005C8BFC);  // 005C8BF6 call [0x00922560]
    c.eax = R32(c.esp + 0x4Cu);  // 005C8BFC mov eax, [esp+0x4C]
    Push(c, c.eax);  // 005C8C00 push eax
    c.ecx = c.esp + 0x30u;  // 005C8C01 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005C8C05 push ecx
    CallAt(c, R32(0x922B20u), 0x005C8C0C);  // 005C8C06 call [0x00922B20]
    c.edx = R32(c.eax);  // 005C8C0C mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 005C8C0E mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 005C8C12 mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 005C8C15 push 0x00
    Push(c, 0x0u);  // 005C8C17 push 0x00
    W32(c.esp + 0x34u, c.ecx);  // 005C8C19 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 005C8C1D mov edx, [eax+0x08]
    Push(c, 0x41F00000u);  // 005C8C20 push 0x41F00000
    c.eax = c.esp + 0x34u;  // 005C8C25 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005C8C29 push eax
    Push(c, c.esi);  // 005C8C2A push esi
    W32(c.esp + 0x44u, c.edx);  // 005C8C2B mov [esp+0x44], edx
    CallAt(c, R32(0x922794u), 0x005C8C35);  // 005C8C2F call [0x00922794]
    Push(c, 0xCu);  // 005C8C35 push 0x0C
    CallAt(c, R32(0x922928u), 0x005C8C3D);  // 005C8C37 call [0x00922928]
    c.esp = c.esp + 0x38u;  // 005C8C3D add esp, 0x38
    if (c.eax != 0) {  // 005C8C42 jz 0x005C8C56
        W32(c.eax, 0x7F5BA0u);  // 005C8C44 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE370u);  // 005C8C4A mov dword ptr [eax+0x04], 0x5BE370
        W32(c.eax + 0x8u, c.esi);  // 005C8C51 mov [eax+0x08], esi
        goto loc_005C8C58;  // 005C8C54 jmp 0x005C8C58
    }
    c.eax = 0u;  // 005C8C56 xor eax, eax
loc_005C8C58:
    Push(c, 0x0u);  // 005C8C58 push 0x00
    Push(c, c.eax);  // 005C8C5A push eax
    Push(c, c.esi);  // 005C8C5B push esi
    Push(c, 0x0u);  // 005C8C5C push 0x00
    Push(c, 0x0u);  // 005C8C5E push 0x00
    Push(c, 0x0u);  // 005C8C60 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C8C68);  // 005C8C62 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005C8C68 add esp, 0x18
    Push(c, 0x83AC7Cu);  // 005C8C6B push 0x83AC7C
    Push(c, c.ecx);  // 005C8C70 push ecx
    c.eax = c.esp;  // 005C8C71 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005C8C73 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 005C8C77 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005C8C7E);  // 005C8C79 call 0x0011E750
    Push(c, c.esi);  // 005C8C7E push esi
    CallAt(c, R32(0x922540u), 0x005C8C85);  // 005C8C7F call [0x00922540]
    c.ecx = R32(c.esp + 0x2Cu);  // 005C8C85 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0xCu;  // 005C8C89 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 005C8C8C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C8C93 pop esi
    c.esp = c.esp + 0x28u;  // 005C8C94 add esp, 0x28
    return Ret(c);  // 005C8C97 ret
}

// BroLvl_gela_Event1Flak (005C9C00): calls Scr_EndOnString ("stop flak"), Scr_GetEntArray, Scr_GetEntArray ("pos_event1_flak"), the script interface's Scr_RandomInt (2 times), DynArray_Resize ("cloud_distant_flash"), the script interface's GScr_PlaySound, DynArray_Resize ("flak_generic"), the script interface's GScr_PlaySound, the script interface's Scr_RandomFloatRange, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_gela_Event1Flak(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005C9C00 push 0xFFFFFFFF
    Push(c, 0x34FBE9u);  // 005C9C02 push 0x34FBE9
    c.eax = R32(c.fs_base);  // 005C9C07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C9C0D push eax
    W32(c.fs_base, c.esp);  // 005C9C0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005C9C15 sub esp, 0x14
    Push(c, c.ebx);  // 005C9C18 push ebx
    Push(c, c.ebp);  // 005C9C19 push ebp
    Push(c, c.esi);  // 005C9C1A push esi
    Push(c, c.edi);  // 005C9C1B push edi
    c.eax = R32(0x921EBCu);  // 005C9C1C mov eax, [0x00921EBC]
    c.ebp = 0u;  // 005C9C21 xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x2Cu, c.ebp);  // 005C9C25 mov [esp+0x2C], ebp
    if (ua != ub) {  // 005C9C29 jz 0x005C9C30
        c.ecx = c.eax + 0x4u;  // 005C9C2B lea ecx, [eax+0x04]
        goto loc_005C9C32;  // 005C9C2E jmp 0x005C9C32
    }
    c.ecx = 0u;  // 005C9C30 xor ecx, ecx
loc_005C9C32:
    Push(c, 0x808F5Cu);  // 005C9C32 push 0x808F5C
    Push(c, c.ecx);  // 005C9C37 push ecx
    c.ecx = R32(c.ecx);  // 005C9C38 mov ecx, [ecx]
    c.eax = c.esp;  // 005C9C3A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005C9C3C mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005C9C40 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x005C9C47);  // 005C9C42 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 005C9C47 add esp, 0x08
    W32(c.esp + 0x18u, c.ebp);  // 005C9C4A mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 005C9C4E mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 005C9C52 mov [esp+0x20], ebp
    ua = R32(c.esp + 0x38u); ub = c.ebp;
    SetLow8(c.ebx, 0x1u);  // 005C9C5A mov bl, 0x01
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 005C9C5C mov byte ptr [esp+0x2C], bl
    if (ua != ub) {  // 005C9C60 jz 0x005C9C7D
        Push(c, c.ebp);  // 005C9C62 push ebp
        c.edx = c.esp + 0x1Cu;  // 005C9C63 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 005C9C67 push edx
        c.eax = 0x2D36ED4Eu;  // 005C9C68 mov eax, 0x2D36ED4E
        Push(c, c.eax);  // 005C9C6D push eax
        c.eax = c.esp + 0x44u;  // 005C9C6E lea eax, [esp+0x44]
        Push(c, c.eax);  // 005C9C72 push eax
        CallAt(c, 0x0011F5D0, 0x005C9C78);  // 005C9C73 call 0x0011F5D0
        c.esp = c.esp + 0x10u;  // 005C9C78 add esp, 0x10
        goto loc_005C9CB6;  // 005C9C7B jmp 0x005C9CB6
    }
    Push(c, 0x80A540u);  // 005C9C7D push 0x80A540
    c.ecx = c.esp + 0x14u;  // 005C9C82 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C9C8B);  // 005C9C86 call 0x0011EB50
    Push(c, c.ebp);  // 005C9C8B push ebp
    c.ecx = c.esp + 0x1Cu;  // 005C9C8C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005C9C90 push ecx
    c.eax = 0x2D36ED4Eu;  // 005C9C91 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005C9C96 push eax
    c.edx = c.esp + 0x1Cu;  // 005C9C97 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005C9C9B push edx
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 005C9C9C mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011F5D0, 0x005C9CA6);  // 005C9CA1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005C9CA6 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005C9CA9 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 005C9CAD mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x005C9CB6);  // 005C9CB1 call 0x0011D640
loc_005C9CB6:
    c.edi = R32(c.esp + 0x20u);  // 005C9CB6 mov edi, [esp+0x20]
    c.ebx = c.ebx;  // 005C9CBA lea ebx, [ebx]
loc_005C9CC0:
    Push(c, c.edi);  // 005C9CC0 push edi
    CallAt(c, R32(0x92222Cu), 0x005C9CC7);  // 005C9CC1 call [0x0092222C]
    Push(c, 0x3u);  // 005C9CC7 push 0x03
    c.esi = c.eax;  // 005C9CC9 mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x005C9CD1);  // 005C9CCB call [0x0092222C]
    c.ecx = 0u;  // 005C9CD1 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 005C9CD3 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x2u)) ? 1u : 0u);  // 005C9CD9 setl cl
    c.eax = c.ecx;  // 005C9CDC mov eax, ecx
    if (c.eax != c.ebp) {  // 005C9CE0 jz 0x005C9D2A
        Push(c, 0x7F7E48u);  // 005C9CE2 push 0x7F7E48
        c.ecx = c.esp + 0x14u;  // 005C9CE7 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x005C9CF0);  // 005C9CEB call 0x0011EB50
        ua = c.esi; ub = R32(c.esp + 0x20u);
        W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 005C9CF4 mov byte ptr [esp+0x2C], 0x03
        if (ua >= ub) {  // 005C9CF9 jb 0x005C9D0C
            c.eax = c.esi + 0x4u;  // 005C9CFB lea eax, [esi+0x04]
            Push(c, c.eax);  // 005C9CFE push eax
            c.ecx = c.esi + 0x1u;  // 005C9CFF lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 005C9D02 push ecx
            c.ecx = c.esp + 0x20u;  // 005C9D03 lea ecx, [esp+0x20]
            CallAt(c, 0x00015A90, 0x005C9D0C);  // 005C9D07 call 0x00015A90
        }
        c.edx = R32(c.esp + 0x18u);  // 005C9D0C mov edx, [esp+0x18]
        Push(c, c.ebp);  // 005C9D10 push ebp
        Push(c, c.ebp);  // 005C9D11 push ebp
        c.eax = c.edx + c.esi * 4;  // 005C9D12 lea eax, [edx+esi*4]
        c.eax = R32(c.eax);  // 005C9D15 mov eax, [eax]
        Push(c, c.ebp);  // 005C9D17 push ebp
        c.ecx = c.esp + 0x1Cu;  // 005C9D18 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 005C9D1C push ecx
        Push(c, c.eax);  // 005C9D1D push eax
        CallAt(c, R32(0x9221DCu), 0x005C9D24);  // 005C9D1E call [0x009221DC]
        c.ecx = c.esp + 0x24u;  // 005C9D24 lea ecx, [esp+0x24]
        goto loc_005C9D70;  // 005C9D28 jmp 0x005C9D70
    }
    Push(c, 0x80A530u);  // 005C9D2A push 0x80A530
    c.ecx = c.esp + 0x18u;  // 005C9D2F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005C9D38);  // 005C9D33 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x20u);
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 005C9D3C mov byte ptr [esp+0x2C], 0x04
    if (ua >= ub) {  // 005C9D41 jb 0x005C9D54
        c.eax = c.esi + 0x4u;  // 005C9D43 lea eax, [esi+0x04]
        Push(c, c.eax);  // 005C9D46 push eax
        c.ecx = c.esi + 0x1u;  // 005C9D47 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005C9D4A push ecx
        c.ecx = c.esp + 0x20u;  // 005C9D4B lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005C9D54);  // 005C9D4F call 0x00015A90
    }
    c.edx = R32(c.esp + 0x18u);  // 005C9D54 mov edx, [esp+0x18]
    Push(c, c.ebp);  // 005C9D58 push ebp
    Push(c, c.ebp);  // 005C9D59 push ebp
    c.eax = c.edx + c.esi * 4;  // 005C9D5A lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 005C9D5D mov eax, [eax]
    Push(c, c.ebp);  // 005C9D5F push ebp
    c.ecx = c.esp + 0x20u;  // 005C9D60 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005C9D64 push ecx
    Push(c, c.eax);  // 005C9D65 push eax
    CallAt(c, R32(0x9221DCu), 0x005C9D6C);  // 005C9D66 call [0x009221DC]
    c.ecx = c.esp + 0x28u;  // 005C9D6C lea ecx, [esp+0x28]
loc_005C9D70:
    c.esp = c.esp + 0x14u;  // 005C9D70 add esp, 0x14
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 005C9D73 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x005C9D7C);  // 005C9D77 call 0x0011D640
    Push(c, 0x40000000u);  // 005C9D7C push 0x40000000
    Push(c, 0x3F000000u);  // 005C9D81 push 0x3F000000
    CallAt(c, R32(0x922238u), 0x005C9D8C);  // 005C9D86 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 005C9D8C fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 005C9D90 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x005C9D98);  // 005C9D93 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C9D98 add esp, 0x04
    goto loc_005C9CC0;  // 005C9D9B jmp 0x005C9CC0
}

// BroLvl_gela_Event2DronesRunning (005CCCD0): calls Scr_EndOnString ("stop event 2 drone death"), the script interface's Scr_RandomInt, DynArray_Resize ("drones_running"), Scr_StartThread_ent_ent_str_i_f_f_f_f_b_KASSPASS, the script interface's Scr_RandomFloatRange, Scr_Wait, Scr_Free; sets to 1 the byte +0x3C of an object it holds (the level object for a notify); threads of BroScr_DronePathSpawnLoop; in an SEH frame, its script strings released
void BroLvl_gela_Event2DronesRunning(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005CCCD0 push 0xFFFFFFFF
    Push(c, 0x34FF39u);  // 005CCCD2 push 0x34FF39
    c.eax = R32(c.fs_base);  // 005CCCD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CCCDD push eax
    W32(c.fs_base, c.esp);  // 005CCCDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005CCCE5 sub esp, 0x24
    Push(c, c.ebx);  // 005CCCE8 push ebx
    Push(c, c.ebp);  // 005CCCE9 push ebp
    Push(c, c.esi);  // 005CCCEA push esi
    Push(c, c.edi);  // 005CCCEB push edi
    c.eax = R32(0x921EBCu);  // 005CCCEC mov eax, [0x00921EBC]
    c.edi = 0u;  // 005CCCF1 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x3Cu, c.edi);  // 005CCCF5 mov [esp+0x3C], edi
    if (ua != ub) {  // 005CCCF9 jz 0x005CCD00
        c.ecx = c.eax + 0x4u;  // 005CCCFB lea ecx, [eax+0x04]
        goto loc_005CCD02;  // 005CCCFE jmp 0x005CCD02
    }
    c.ecx = 0u;  // 005CCD00 xor ecx, ecx
loc_005CCD02:
    Push(c, 0x808F98u);  // 005CCD02 push 0x808F98
    Push(c, c.ecx);  // 005CCD07 push ecx
    c.ecx = R32(c.ecx);  // 005CCD08 mov ecx, [ecx]
    c.eax = c.esp;  // 005CCD0A mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005CCD0C mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 005CCD10 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x005CCD17);  // 005CCD12 call 0x0011D930
    c.edx = R32(c.esp + 0x58u);  // 005CCD17 mov edx, [esp+0x58]
    W32(c.esp + 0x1Cu, c.edx);  // 005CCD1B mov [esp+0x1C], edx
    c.edx = R32(c.esp + 0x5Cu);  // 005CCD1F mov edx, [esp+0x5C]
    c.eax = 0u;  // 005CCD23 xor eax, eax
    c.esp = c.esp + 0x8u;  // 005CCD25 add esp, 0x08
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.edi)) ? 1u : 0u);  // 005CCD2A setnle al
    if (c.eax == c.edi) goto loc_005CCE54;  // 005CCD2F jz 0x005CCE54
    LoadSS(c, 0, R32(0x83EB5Cu));  // 005CCD35 movss xmm0, dword ptr [0x0083EB5C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005CCD3D movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EF10u));  // 005CCD43 movss xmm0, dword ptr [0x0083EF10]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005CCD4B movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x7FA478u));  // 005CCD51 movss xmm0, dword ptr [0x007FA478]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005CCD59 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EB94u));  // 005CCD5F movss xmm0, dword ptr [0x0083EB94]
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 005CCD67 mov byte ptr [esp+0x13], 0x00
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005CCD6C movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, 0x1u);  // 005CCD72 mov dword ptr [esp+0x28], 0x01
    c.ebx = c.ebx;  // 005CCD7A lea ebx, [ebx]
loc_005CCD80:
    c.eax = R32(c.esp + 0x14u);  // 005CCD80 mov eax, [esp+0x14]
    Push(c, c.eax);  // 005CCD84 push eax
    CallAt(c, R32(0x92222Cu), 0x005CCD8B);  // 005CCD85 call [0x0092222C]
    c.esi = c.eax;  // 005CCD8B mov esi, eax
    c.eax = R32(0x921EBCu);  // 005CCD8D mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005CCD92 add esp, 0x04
    if (c.eax != 0) {  // 005CCD97 jz 0x005CCD9E
        c.ebx = c.eax + 0x4u;  // 005CCD99 lea ebx, [eax+0x04]
        goto loc_005CCDA0;  // 005CCD9C jmp 0x005CCDA0
    }
    c.ebx = 0u;  // 005CCD9E xor ebx, ebx
loc_005CCDA0:
    Push(c, 0x809394u);  // 005CCDA0 push 0x809394
    c.ecx = c.esp + 0x30u;  // 005CCDA5 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x005CCDAE);  // 005CCDA9 call 0x0011EB50
    c.ebp = c.eax;  // 005CCDAE mov ebp, eax
    ua = c.esi; ub = R32(c.esp + 0x50u);
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 005CCDB4 mov byte ptr [esp+0x3C], 0x01
    if (ua >= ub) {  // 005CCDB9 jb 0x005CCDCC
        c.edx = c.esi + 0x4u;  // 005CCDBB lea edx, [esi+0x04]
        Push(c, c.edx);  // 005CCDBE push edx
        c.eax = c.esi + 0x1u;  // 005CCDBF lea eax, [esi+0x01]
        Push(c, c.eax);  // 005CCDC2 push eax
        c.ecx = c.esp + 0x50u;  // 005CCDC3 lea ecx, [esp+0x50]
        CallAt(c, 0x00015A90, 0x005CCDCC);  // 005CCDC7 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x48u);  // 005CCDCC mov ecx, [esp+0x48]
    c.eax = c.ecx + c.esi * 4;  // 005CCDD0 lea eax, [ecx+esi*4]
    c.edx = c.esp + 0x13u;  // 005CCDD3 lea edx, [esp+0x13]
    Push(c, c.edx);  // 005CCDD7 push edx
    c.ecx = c.esp + 0x1Cu;  // 005CCDD8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CCDDC push ecx
    c.edx = c.esp + 0x24u;  // 005CCDDD lea edx, [esp+0x24]
    Push(c, c.edx);  // 005CCDE1 push edx
    c.ecx = c.esp + 0x2Cu;  // 005CCDE2 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005CCDE6 push ecx
    c.edx = c.esp + 0x34u;  // 005CCDE7 lea edx, [esp+0x34]
    Push(c, c.edx);  // 005CCDEB push edx
    c.edx = R32(c.ebx);  // 005CCDEC mov edx, [ebx]
    c.ecx = c.esp + 0x3Cu;  // 005CCDEE lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005CCDF2 push ecx
    Push(c, c.ebp);  // 005CCDF3 push ebp
    Push(c, c.eax);  // 005CCDF4 push eax
    Push(c, c.ecx);  // 005CCDF5 push ecx
    c.eax = c.esp;  // 005CCDF6 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 005CCDF8 mov [esp+0x54], esp
    Push(c, 0x1706B0u);  // 005CCDFC push 0x1706B0
    Push(c, 0x0u);  // 005CCE01 push 0x00
    Push(c, 0x0u);  // 005CCE03 push 0x00
    Push(c, 0x0u);  // 005CCE05 push 0x00
    Push(c, 0x0u);  // 005CCE07 push 0x00
    W32(c.eax, c.edx);  // 005CCE09 mov [eax], edx
    CallAt(c, 0x0052C7F0, 0x005CCE10);  // 005CCE0B call 0x0052C7F0
    c.esp = c.esp + 0x38u;  // 005CCE10 add esp, 0x38
    c.ecx = c.esp + 0x2Cu;  // 005CCE13 lea ecx, [esp+0x2C]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 005CCE17 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x005CCE21);  // 005CCE1C call 0x0011D640
    Push(c, 0x3F800000u);  // 005CCE21 push 0x3F800000
    Push(c, 0x3E800000u);  // 005CCE26 push 0x3E800000
    CallAt(c, R32(0x922238u), 0x005CCE31);  // 005CCE2B call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 005CCE31 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 005CCE35 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x005CCE3D);  // 005CCE38 call 0x0011E4F0
    c.edx = R32(c.esp + 0x58u);  // 005CCE3D mov edx, [esp+0x58]
    c.esp = c.esp + 0x4u;  // 005CCE41 add esp, 0x04
    c.edi = c.edi + 1u;  // 005CCE44 inc edi
    c.eax = 0u;  // 005CCE45 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.edx)) ? 1u : 0u);  // 005CCE49 setl al
    if (c.eax != 0) goto loc_005CCD80;  // 005CCE4E jnz 0x005CCD80
loc_005CCE54:
    c.eax = R32(c.esp + 0x48u);  // 005CCE54 mov eax, [esp+0x48]
    ua = c.eax;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005CCE5A mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != 0) {  // 005CCE62 jz 0x005CCE6D
        Push(c, c.eax);  // 005CCE64 push eax
        CallAt(c, 0x002F5E10, 0x005CCE6A);  // 005CCE65 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CCE6A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 005CCE6D mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 005CCE71 pop edi
    c.esi = Pop(c);  // 005CCE72 pop esi
    c.ebp = Pop(c);  // 005CCE73 pop ebp
    W32(c.fs_base, c.ecx);  // 005CCE74 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CCE7B pop ebx
    c.esp = c.esp + 0x30u;  // 005CCE7C add esp, 0x30
    return Ret(c);  // 005CCE7F ret
}

// BroLvl_gela_FindZone_GameApi_SetFloat34AndBump_gela_dyn_vehicles2 (005CEB56): calls the script interface's GScr_FindZone ("gela_dyn_vehicles2"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's Scr_RandomIntRange, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait; sets to 1 the byte +0x38 of an object it holds (the level object for a notify)
void BroLvl_gela_FindZone_GameApi_SetFloat34AndBump_gela_dyn_vehicles2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 005CEB56 lea esp, [esp]
    c.ecx = c.ecx;  // 005CEB5D lea ecx, [ecx]
loc_005CEB60:
    Push(c, 0x808F34u);  // 005CEB60 push 0x808F34
    c.ecx = c.esp + 0x14u;  // 005CEB65 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CEB6E);  // 005CEB69 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 005CEB6E lea edx, [esp+0x10]
    Push(c, c.edx);  // 005CEB72 push edx
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 005CEB73 mov byte ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x922494u), 0x005CEB7E);  // 005CEB78 call [0x00922494]
    c.edi = c.eax;  // 005CEB7E mov edi, eax
    Push(c, 0x0u);  // 005CEB80 push 0x00
    Push(c, c.edi);  // 005CEB82 push edi
    CallAt(c, R32(0x9224A4u), 0x005CEB89);  // 005CEB83 call [0x009224A4]
    Push(c, c.edi);  // 005CEB89 push edi
    CallAt(c, 0x0011E780, 0x005CEB8F);  // 005CEB8A call 0x0011E780
    c.esp = c.esp + 0x10u;  // 005CEB8F add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CEB92 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005CEB96 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x005CEBA0);  // 005CEB9B call 0x0011D640
    c.eax = R32(c.esp + 0x48u);  // 005CEBA0 mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x44u);  // 005CEBA4 mov ecx, [esp+0x44]
    Push(c, c.eax);  // 005CEBA8 push eax
    Push(c, c.ecx);  // 005CEBA9 push ecx
    CallAt(c, R32(0x922234u), 0x005CEBB0);  // 005CEBAA call [0x00922234]
    c.esp = c.esp + 0x8u;  // 005CEBB0 add esp, 0x08
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 005CEBB3 sub eax, 0x00
    if (ua != ub) {  // 005CEBB6 jz 0x005CEC91
        c.eax = c.eax - 1u;  // 005CEBBC dec eax
        if (c.eax != 0) {  // 005CEBBD jz 0x005CEC2F
            c.eax = c.eax - 1u;  // 005CEBBF dec eax
            if (c.eax != 0) goto loc_005CED04;  // 005CEBC0 jnz 0x005CED04
            c.eax = R32(c.esp + 0x20u);  // 005CEBC6 mov eax, [esp+0x20]
            c.esi = 0x2u;  // 005CEBCA mov esi, 0x02
            if (c.eax <= c.esi) {  // 005CEBD1 jnbe 0x005CEBE4
                Push(c, 0x6u);  // 005CEBD3 push 0x06
                Push(c, 0x3u);  // 005CEBD5 push 0x03
                c.ecx = c.esp + 0x20u;  // 005CEBD7 lea ecx, [esp+0x20]
                CallAt(c, 0x00015A90, 0x005CEBE0);  // 005CEBDB call 0x00015A90
                c.ebp = R32(c.esp + 0x18u);  // 005CEBE0 mov ebp, [esp+0x18]
            }
            if (R32(c.esp + 0x2Cu) <= c.esi) {  // 005CEBE8 jnbe 0x005CEBFB
                Push(c, 0x6u);  // 005CEBEA push 0x06
                Push(c, 0x3u);  // 005CEBEC push 0x03
                c.ecx = c.esp + 0x2Cu;  // 005CEBEE lea ecx, [esp+0x2C]
                CallAt(c, 0x00015A90, 0x005CEBF7);  // 005CEBF2 call 0x00015A90
                c.ebx = R32(c.esp + 0x24u);  // 005CEBF7 mov ebx, [esp+0x24]
            }
            c.esi = R32(c.ebx + 0x8u);  // 005CEBFB mov esi, [ebx+0x08]
            Push(c, 0x14u);  // 005CEBFE push 0x14
            CallAt(c, R32(0x922928u), 0x005CEC06);  // 005CEC00 call [0x00922928]
            c.esp = c.esp + 0x4u;  // 005CEC06 add esp, 0x04
            if (c.eax == 0) goto loc_005CECEF;  // 005CEC0B jz 0x005CECEF
            W32(c.eax, 0x808BE8u);  // 005CEC11 mov dword ptr [eax], 0x808BE8
            W32(c.eax + 0x4u, 0x5BFE40u);  // 005CEC17 mov dword ptr [eax+0x04], 0x5BFE40
            W32(c.eax + 0x8u, c.esi);  // 005CEC1E mov [eax+0x08], esi
            c.edx = R32(c.ebp + 0x8u);  // 005CEC21 mov edx, [ebp+0x08]
            W32(c.eax + 0xCu, c.edx);  // 005CEC24 mov [eax+0x0C], edx
            W32(c.eax + 0x10u, c.edi);  // 005CEC27 mov [eax+0x10], edi
            goto loc_005CECF1;  // 005CEC2A jmp 0x005CECF1
        }
        c.eax = R32(c.esp + 0x20u);  // 005CEC2F mov eax, [esp+0x20]
        c.esi = 0x1u;  // 005CEC33 mov esi, 0x01
        if (c.eax <= c.esi) {  // 005CEC3A jnbe 0x005CEC4D
            Push(c, 0x5u);  // 005CEC3C push 0x05
            Push(c, 0x2u);  // 005CEC3E push 0x02
            c.ecx = c.esp + 0x20u;  // 005CEC40 lea ecx, [esp+0x20]
            CallAt(c, 0x00015A90, 0x005CEC49);  // 005CEC44 call 0x00015A90
            c.ebp = R32(c.esp + 0x18u);  // 005CEC49 mov ebp, [esp+0x18]
        }
        if (R32(c.esp + 0x2Cu) <= c.esi) {  // 005CEC51 jnbe 0x005CEC64
            Push(c, 0x5u);  // 005CEC53 push 0x05
            Push(c, 0x2u);  // 005CEC55 push 0x02
            c.ecx = c.esp + 0x2Cu;  // 005CEC57 lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x005CEC60);  // 005CEC5B call 0x00015A90
            c.ebx = R32(c.esp + 0x24u);  // 005CEC60 mov ebx, [esp+0x24]
        }
        c.esi = R32(c.ebx + 0x4u);  // 005CEC64 mov esi, [ebx+0x04]
        Push(c, 0x14u);  // 005CEC67 push 0x14
        CallAt(c, R32(0x922928u), 0x005CEC6F);  // 005CEC69 call [0x00922928]
        c.esp = c.esp + 0x4u;  // 005CEC6F add esp, 0x04
        if (c.eax == 0) goto loc_005CECEF;  // 005CEC74 jz 0x005CECEF
        W32(c.eax, 0x808BE8u);  // 005CEC76 mov dword ptr [eax], 0x808BE8
        W32(c.eax + 0x4u, 0x5BFE40u);  // 005CEC7C mov dword ptr [eax+0x04], 0x5BFE40
        W32(c.eax + 0x8u, c.esi);  // 005CEC83 mov [eax+0x08], esi
        c.ecx = R32(c.ebp + 0x4u);  // 005CEC86 mov ecx, [ebp+0x04]
        W32(c.eax + 0xCu, c.ecx);  // 005CEC89 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edi);  // 005CEC8C mov [eax+0x10], edi
        goto loc_005CECF1;  // 005CEC8F jmp 0x005CECF1
    }
    c.eax = R32(c.esp + 0x20u);  // 005CEC91 mov eax, [esp+0x20]
    if (int32_t(c.eax) == 0) {  // 005CEC97 jnbe 0x005CECAA
        Push(c, 0x4u);  // 005CEC99 push 0x04
        Push(c, 0x1u);  // 005CEC9B push 0x01
        c.ecx = c.esp + 0x20u;  // 005CEC9D lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005CECA6);  // 005CECA1 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 005CECA6 mov ebp, [esp+0x18]
    }
    c.eax = R32(c.esp + 0x2Cu);  // 005CECAA mov eax, [esp+0x2C]
    if (int32_t(c.eax) == 0) {  // 005CECB0 jnbe 0x005CECC3
        Push(c, 0x4u);  // 005CECB2 push 0x04
        Push(c, 0x1u);  // 005CECB4 push 0x01
        c.ecx = c.esp + 0x2Cu;  // 005CECB6 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005CECBF);  // 005CECBA call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 005CECBF mov ebx, [esp+0x24]
    }
    c.esi = R32(c.ebx);  // 005CECC3 mov esi, [ebx]
    Push(c, 0x14u);  // 005CECC5 push 0x14
    CallAt(c, R32(0x922928u), 0x005CECCD);  // 005CECC7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005CECCD add esp, 0x04
    if (c.eax == 0) goto loc_005CECEF;  // 005CECD2 jz 0x005CECEF
    W32(c.eax, 0x808BE8u);  // 005CECD4 mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5BFE40u);  // 005CECDA mov dword ptr [eax+0x04], 0x5BFE40
    W32(c.eax + 0x8u, c.esi);  // 005CECE1 mov [eax+0x08], esi
    c.edx = R32(c.ebp);  // 005CECE4 mov edx, [ebp]
    W32(c.eax + 0xCu, c.edx);  // 005CECE7 mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.edi);  // 005CECEA mov [eax+0x10], edi
    goto loc_005CECF1;  // 005CECED jmp 0x005CECF1
loc_005CECEF:
    c.eax = 0u;  // 005CECEF xor eax, eax
loc_005CECF1:
    Push(c, 0x0u);  // 005CECF1 push 0x00
    Push(c, c.eax);  // 005CECF3 push eax
    Push(c, c.esi);  // 005CECF4 push esi
    Push(c, 0x0u);  // 005CECF5 push 0x00
    Push(c, 0x0u);  // 005CECF7 push 0x00
    Push(c, 0x0u);  // 005CECF9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005CED01);  // 005CECFB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005CED01 add esp, 0x18
loc_005CED04:
    c.eax = R32(c.esp + 0x4Cu);  // 005CED04 mov eax, [esp+0x4C]
    Push(c, c.eax);  // 005CED08 push eax
    CallAt(c, 0x0011E4F0, 0x005CED0E);  // 005CED09 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005CED0E add esp, 0x04
    goto loc_005CEB60;  // 005CED11 jmp 0x005CEB60
}

// BroLvl_gela_Event2Kcheck240 (005D8DB0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0 ("trig_evnt02_kcheck240"), Scr_Wait, BroLvl_gela_SetFriendlyChain, DynArray_Resize, the script interface's Ent_SetSightFlags, the script interface's GScr_PlaySoundWithNotify ("GEL_E02L14_HAW_MoveItGetO"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("BAN_KEL_BLO_Watchout"); threads of BroLvl_gela_Event2Exit; in an SEH frame, its script strings released
void BroLvl_gela_Event2Kcheck240(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005D8DB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005D8DB6 push 0xFFFFFFFF
    Push(c, 0x350D0Fu);  // 005D8DB8 push 0x350D0F
    Push(c, c.eax);  // 005D8DBD push eax
    c.eax = R32(0x921EBCu);  // 005D8DBE mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005D8DC3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005D8DCA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 005D8DCF push esi
    Push(c, c.edi);  // 005D8DD0 push edi
    if (ua != 0) {  // 005D8DD1 jz 0x005D8DD8
        c.eax = c.eax + 0x4u;  // 005D8DD3 add eax, 0x04
        goto loc_005D8DDA;  // 005D8DD6 jmp 0x005D8DDA
    }
    c.eax = 0u;  // 005D8DD8 xor eax, eax
loc_005D8DDA:
    c.esi = R32(c.eax);  // 005D8DDA mov esi, [eax]
    Push(c, 0xCu);  // 005D8DDC push 0x0C
    CallAt(c, R32(0x922928u), 0x005D8DE4);  // 005D8DDE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D8DE4 add esp, 0x04
    if (c.eax != 0) {  // 005D8DE9 jz 0x005D8DFD
        W32(c.eax, 0x7F5BA0u);  // 005D8DEB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CC390u);  // 005D8DF1 mov dword ptr [eax+0x04], 0x5CC390
        W32(c.eax + 0x8u, c.esi);  // 005D8DF8 mov [eax+0x08], esi
        goto loc_005D8DFF;  // 005D8DFB jmp 0x005D8DFF
    }
    c.eax = 0u;  // 005D8DFD xor eax, eax
loc_005D8DFF:
    Push(c, 0x0u);  // 005D8DFF push 0x00
    Push(c, c.eax);  // 005D8E01 push eax
    Push(c, c.esi);  // 005D8E02 push esi
    Push(c, 0x0u);  // 005D8E03 push 0x00
    Push(c, 0x0u);  // 005D8E05 push 0x00
    Push(c, 0x0u);  // 005D8E07 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D8E0F);  // 005D8E09 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005D8E0F add esp, 0x14
    c.ecx = c.esp;  // 005D8E12 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005D8E14 mov [esp+0x0C], esp
    Push(c, 0x80BA78u);  // 005D8E18 push 0x80BA78
    CallAt(c, 0x0011EB50, 0x005D8E22);  // 005D8E1D call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005D8E27);  // 005D8E22 call 0x005C30F0
    Push(c, 0x3F000000u);  // 005D8E27 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005D8E31);  // 005D8E2C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005D8E31 add esp, 0x04
    c.ecx = c.esp;  // 005D8E34 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005D8E36 mov [esp+0x0C], esp
    Push(c, 0x834AE8u);  // 005D8E3A push 0x834AE8
    CallAt(c, 0x0011EB50, 0x005D8E44);  // 005D8E3F call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005D8E49);  // 005D8E44 call 0x005BD570
    c.ecx = R32(0x921EBCu);  // 005D8E49 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005D8E4F mov eax, [ecx+0x8B4]
    c.edx = 0u;  // 005D8E55 xor edx, edx
    c.esp = c.esp + 0x4u;  // 005D8E57 add esp, 0x04
    c.esi = 0u;  // 005D8E5A xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005D8E5E setnle dl
    c.eax = c.edx;  // 005D8E61 mov eax, edx
    if (c.eax == 0) goto loc_005D8EC7;  // 005D8E65 jz 0x005D8EC7
    goto loc_005D8E70;  // 005D8E67 jmp 0x005D8E70
loc_005D8E70:
    c.eax = R32(c.ecx + 0x8B4u);  // 005D8E70 mov eax, [ecx+0x8B4]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x8ACu;  // 005D8E78 lea edi, [ecx+0x8AC]
    if (ua < ub) {  // 005D8E7E jnb 0x005D8E87
        c.eax = R32(c.edi);  // 005D8E80 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005D8E82 lea eax, [eax+esi*4]
        goto loc_005D8E9B;  // 005D8E85 jmp 0x005D8E9B
    }
    c.eax = c.esi + 0x1u;  // 005D8E87 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005D8E8A lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005D8E8D push ecx
    Push(c, c.eax);  // 005D8E8E push eax
    c.ecx = c.edi;  // 005D8E8F mov ecx, edi
    CallAt(c, 0x00015A90, 0x005D8E96);  // 005D8E91 call 0x00015A90
    c.edx = R32(c.edi);  // 005D8E96 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005D8E98 lea eax, [edx+esi*4]
loc_005D8E9B:
    c.eax = R32(c.eax);  // 005D8E9B mov eax, [eax]
    Push(c, 0x0u);  // 005D8E9D push 0x00
    Push(c, 0x1u);  // 005D8E9F push 0x01
    Push(c, 0x0u);  // 005D8EA1 push 0x00
    Push(c, c.eax);  // 005D8EA3 push eax
    CallAt(c, R32(0x9223A0u), 0x005D8EAA);  // 005D8EA4 call [0x009223A0]
    c.ecx = R32(0x921EBCu);  // 005D8EAA mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005D8EB0 mov eax, [ecx+0x8B4]
    c.esp = c.esp + 0x10u;  // 005D8EB6 add esp, 0x10
    c.edx = 0u;  // 005D8EB9 xor edx, edx
    c.esi = c.esi + 1u;  // 005D8EBB inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005D8EBE setl dl
    c.eax = c.edx;  // 005D8EC1 mov eax, edx
    if (c.eax != 0) goto loc_005D8E70;  // 005D8EC5 jnz 0x005D8E70
loc_005D8EC7:
    Push(c, 0x80BA5Cu);  // 005D8EC7 push 0x80BA5C
    c.ecx = c.esp + 0xCu;  // 005D8ECC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005D8ED5);  // 005D8ED0 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005D8ED5 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005D8EDA mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005D8EE0 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005D8EE2 push 0x9BCFE79F
    c.ecx = c.esp + 0x10u;  // 005D8EE7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005D8EEB push ecx
    Push(c, c.eax);  // 005D8EEC push eax
    W32(c.esp + 0x28u, 0x0u);  // 005D8EED mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x92220Cu), 0x005D8EFB);  // 005D8EF5 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005D8EFB or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005D8EFE add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005D8F01 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 005D8F05 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x005D8F0E);  // 005D8F09 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005D8F0E mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005D8F14 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005D8F19 push eax
    Push(c, c.ecx);  // 005D8F1A push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005D8F1B mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005D8F21 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005D8F23 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 005D8F27 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005D8F2E);  // 005D8F29 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005D8F2E add esp, 0x08
    Push(c, 0x80BA44u);  // 005D8F31 push 0x80BA44
    c.ecx = c.esp + 0x10u;  // 005D8F36 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005D8F3F);  // 005D8F3A call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005D8F3F mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005D8F45 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005D8F4B push 0x00
    Push(c, 0x9BCFE79Fu);  // 005D8F4D push 0x9BCFE79F
    c.ecx = c.esp + 0x14u;  // 005D8F52 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005D8F56 push ecx
    Push(c, c.eax);  // 005D8F57 push eax
    W32(c.esp + 0x28u, 0x1u);  // 005D8F58 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x92220Cu), 0x005D8F66);  // 005D8F60 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005D8F66 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005D8F69 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 005D8F6D mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x005D8F76);  // 005D8F71 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 005D8F76 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 005D8F7A pop edi
    W32(c.fs_base, c.ecx);  // 005D8F7B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005D8F82 pop esi
    c.esp = c.esp + 0x14u;  // 005D8F83 add esp, 0x14
    return Ret(c);  // 005D8F86 ret
}

// BroLvl_gela_Event3TrenchAPosCheck (005D99C0): calls Scr_WaitFrames, BroLvl_gela_AnimGuysCall ("trig_evnt03_trenchA_pos_check"), DynArray_Resize, the script interface's Ent_SetSightFlags, BroLvl_gela_WaitTriggerOff ("trig_evnt03_trenchA"), BroLvl_gela_GetEntArray_RotateTo_5BDE20 ("door_event03_1"), the script interface's Scr_QueueNotify, BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone04", "gela_zone01") (notify hashes 0xFFFFFFFF, 0x8BAA2E62); in an SEH frame, its script strings released
void BroLvl_gela_Event3TrenchAPosCheck(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D99C0 push 0xFFFFFFFF
    Push(c, 0x350D9Fu);  // 005D99C2 push 0x350D9F
    c.eax = R32(c.fs_base);  // 005D99C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D99CD push eax
    W32(c.fs_base, c.esp);  // 005D99CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005D99D5 sub esp, 0x14
    Push(c, c.esi);  // 005D99D8 push esi
    Push(c, c.edi);  // 005D99D9 push edi
    Push(c, 0x0u);  // 005D99DA push 0x00
    CallAt(c, 0x0011E540, 0x005D99E1);  // 005D99DC call 0x0011E540
    c.ecx = c.esp;  // 005D99E1 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005D99E3 mov [esp+0x0C], esp
    Push(c, 0x80BBDCu);  // 005D99E7 push 0x80BBDC
    CallAt(c, 0x0011EB50, 0x005D99F1);  // 005D99EC call 0x0011EB50
    CallAt(c, 0x005D5570, 0x005D99F6);  // 005D99F1 call 0x005D5570
    c.ecx = R32(0x921EBCu);  // 005D99F6 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005D99FC mov eax, [ecx+0x8B4]
    c.edx = 0u;  // 005D9A02 xor edx, edx
    c.esp = c.esp + 0x4u;  // 005D9A04 add esp, 0x04
    c.esi = 0u;  // 005D9A07 xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005D9A0B setnle dl
    c.eax = c.edx;  // 005D9A0E mov eax, edx
    if (c.eax == 0) goto loc_005D9A77;  // 005D9A12 jz 0x005D9A77
    goto loc_005D9A20;  // 005D9A14 jmp 0x005D9A20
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
loc_005D9A77:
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

// BroLvl_gela_Event3PillboxAExit (005DF490): calls BroLvl_gela_SetFriendlyChain, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_gela_AnimGuysCall ("trig_evnt03_pillboxA_pos_check"), BroLvl_gela_WaitTriggerOff ("trig_evnt03_pillboxA_exit"), the script interface's GScr_PlaySoundWithNotify ("GEL_ADDL04_HAW_Openthatdo"), Scr_WaitTill, the script interface's Objective_SetOrigin, the script interface's Objective_ToggleRing, BroLvl_gela_KickDoor ("node_event03_trenchB_redshirt", "nod_door_event03_3", "door_event03_3"); in an SEH frame, its script strings released
void BroLvl_gela_Event3PillboxAExit(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005DF490 push 0xFFFFFFFF
    Push(c, 0x35135Au);  // 005DF492 push 0x35135A
    c.eax = R32(c.fs_base);  // 005DF497 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DF49D push eax
    W32(c.fs_base, c.esp);  // 005DF49E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005DF4A5 sub esp, 0x18
    Push(c, c.esi);  // 005DF4A8 push esi
    Push(c, c.ecx);  // 005DF4A9 push ecx
    c.ecx = c.esp;  // 005DF4AA mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005DF4AC mov [esp+0x08], esp
    Push(c, 0x80C58Cu);  // 005DF4B0 push 0x80C58C
    CallAt(c, 0x0011EB50, 0x005DF4BA);  // 005DF4B5 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005DF4BF);  // 005DF4BA call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005DF4BF mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005DF4C4 add esp, 0x04
    if (c.eax != 0) {  // 005DF4C9 jz 0x005DF4D0
        c.eax = c.eax + 0x4u;  // 005DF4CB add eax, 0x04
        goto loc_005DF4D2;  // 005DF4CE jmp 0x005DF4D2
    }
    c.eax = 0u;  // 005DF4D0 xor eax, eax
loc_005DF4D2:
    c.esi = R32(c.eax);  // 005DF4D2 mov esi, [eax]
    Push(c, 0xCu);  // 005DF4D4 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DF4DC);  // 005DF4D6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DF4DC add esp, 0x04
    if (c.eax != 0) {  // 005DF4E1 jz 0x005DF4F5
        W32(c.eax, 0x7F5BA0u);  // 005DF4E3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D9E80u);  // 005DF4E9 mov dword ptr [eax+0x04], 0x5D9E80
        W32(c.eax + 0x8u, c.esi);  // 005DF4F0 mov [eax+0x08], esi
        goto loc_005DF4F7;  // 005DF4F3 jmp 0x005DF4F7
    }
    c.eax = 0u;  // 005DF4F5 xor eax, eax
loc_005DF4F7:
    Push(c, 0x0u);  // 005DF4F7 push 0x00
    Push(c, c.eax);  // 005DF4F9 push eax
    Push(c, c.esi);  // 005DF4FA push esi
    Push(c, 0x0u);  // 005DF4FB push 0x00
    Push(c, 0x0u);  // 005DF4FD push 0x00
    Push(c, 0x0u);  // 005DF4FF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DF507);  // 005DF501 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005DF507 add esp, 0x14
    c.ecx = c.esp;  // 005DF50A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005DF50C mov [esp+0x08], esp
    Push(c, 0x80C56Cu);  // 005DF510 push 0x80C56C
    CallAt(c, 0x0011EB50, 0x005DF51A);  // 005DF515 call 0x0011EB50
    CallAt(c, 0x005D5570, 0x005DF51F);  // 005DF51A call 0x005D5570
    c.ecx = c.esp;  // 005DF51F mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005DF521 mov [esp+0x08], esp
    Push(c, 0x80C550u);  // 005DF525 push 0x80C550
    CallAt(c, 0x0011EB50, 0x005DF52F);  // 005DF52A call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005DF534);  // 005DF52F call 0x005BD600
    c.esp = c.esp + 0x4u;  // 005DF534 add esp, 0x04
    Push(c, 0x80C534u);  // 005DF537 push 0x80C534
    c.ecx = c.esp + 0x8u;  // 005DF53C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005DF545);  // 005DF540 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005DF545 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005DF54A mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005DF550 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005DF552 push 0x9BCFE79F
    c.ecx = c.esp + 0xCu;  // 005DF557 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005DF55B push ecx
    Push(c, c.eax);  // 005DF55C push eax
    W32(c.esp + 0x34u, 0x0u);  // 005DF55D mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x92220Cu), 0x005DF56B);  // 005DF565 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005DF56B or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005DF56E add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005DF571 lea ecx, [esp+0x04]
    W32(c.esp + 0x24u, c.esi);  // 005DF575 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x005DF57E);  // 005DF579 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005DF57E mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005DF584 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005DF589 push eax
    Push(c, c.ecx);  // 005DF58A push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005DF58B mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005DF591 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005DF593 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 005DF597 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005DF59E);  // 005DF599 call 0x0011E570
    LoadSS(c, 0, R32(0x80C530u));  // 005DF59E movss xmm0, dword ptr [0x0080C530]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005DF5A6 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x80C52Cu));  // 005DF5AC movss xmm0, dword ptr [0x0080C52C]
    c.edx = c.esp + 0x18u;  // 005DF5B4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005DF5B8 push edx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005DF5B9 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83F060u));  // 005DF5BF movss xmm0, dword ptr [0x0083F060]
    Push(c, 0x1u);  // 005DF5C7 push 0x01
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005DF5C9 movss [esp+0x28], xmm0
    CallAt(c, R32(0x9222CCu), 0x005DF5D5);  // 005DF5CF call [0x009222CC]
    Push(c, 0x1u);  // 005DF5D5 push 0x01
    CallAt(c, R32(0x9222D4u), 0x005DF5DD);  // 005DF5D7 call [0x009222D4]
    c.esp = c.esp + 0x14u;  // 005DF5DD add esp, 0x14
    c.eax = 0u;  // 005DF5E0 xor eax, eax
    Push(c, c.eax);  // 005DF5E2 push eax
    Push(c, c.ecx);  // 005DF5E3 push ecx
    c.ecx = c.esp;  // 005DF5E4 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005DF5E6 mov [esp+0x0C], esp
    Push(c, 0x80C50Cu);  // 005DF5EA push 0x80C50C
    CallAt(c, 0x0011EB50, 0x005DF5F4);  // 005DF5EF call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005DF5F4 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFCCu));  // 005DF5F7 movss xmm1, dword ptr [0x0083EFCC]
    Push(c, c.ecx);  // 005DF5FF push ecx
    c.eax = c.esp;  // 005DF600 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005DF602 mov [esp+0x14], esp
    W8(c.eax, uint8_t(0x0u));  // 005DF606 mov byte ptr [eax], 0x00
    c.esp = c.esp - 0xCu;  // 005DF609 sub esp, 0x0C
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005DF60C movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 005DF612 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 005DF616 mov eax, esp
    W32(c.esp + 0x3Cu, 0x1u);  // 005DF618 mov dword ptr [esp+0x3C], 0x01
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 005DF620 movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005DF626 movss [esp+0x30], xmm0
    W32(c.eax, c.ecx);  // 005DF62C mov [eax], ecx
    c.edx = R32(c.esp + 0x2Cu);  // 005DF62E mov edx, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 005DF632 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 005DF636 push ecx
    W32(c.eax + 0x4u, c.edx);  // 005DF637 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 005DF63A mov [eax+0x08], ecx
    c.ecx = c.esp;  // 005DF63D mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005DF63F mov [esp+0x24], esp
    Push(c, 0x80C4F8u);  // 005DF643 push 0x80C4F8
    CallAt(c, 0x0011EB50, 0x005DF64D);  // 005DF648 call 0x0011EB50
    Push(c, c.ecx);  // 005DF64D push ecx
    c.ecx = c.esp;  // 005DF64E mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005DF650 mov [esp+0x2C], esp
    Push(c, 0x80BCECu);  // 005DF654 push 0x80BCEC
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 005DF659 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011EB50, 0x005DF663);  // 005DF65E call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005DF663 mov edx, [0x00921EBC]
    Push(c, c.ecx);  // 005DF669 push ecx
    c.ecx = R32(c.edx + 0x8A4u);  // 005DF66A mov ecx, [edx+0x8A4]
    c.eax = c.esp;  // 005DF670 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005DF672 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 005DF676 mov [eax], ecx
    W32(c.esp + 0x48u, c.esi);  // 005DF678 mov [esp+0x48], esi
    CallAt(c, 0x005D5F20, 0x005DF681);  // 005DF67C call 0x005D5F20
    c.ecx = R32(c.esp + 0x40u);  // 005DF681 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x24u;  // 005DF685 add esp, 0x24
    W32(c.fs_base, c.ecx);  // 005DF688 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005DF68F pop esi
    c.esp = c.esp + 0x24u;  // 005DF690 add esp, 0x24
    return Ret(c);  // 005DF693 ret
}

// BroLvl_gela_DukwDriver (005ECD20): calls Scr_EndOnString ("reached_end_node"), the script interface's GScr_GetEntArray ("dukw_driver"), the script interface's GScr_ClearEntFlag4000000, HashMap_Index_PROLOGUE_4641E0 ("tag_driver", "tag_driver"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; sets to 1 the byte +0x74 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_DukwDriver(X86Context& c) {
    Push(c, c.ebp);  // 005ECD20 push ebp
    c.ebp = c.esp;  // 005ECD21 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 005ECD23 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 005ECD26 push 0xFFFFFFFF
    Push(c, 0x351E59u);  // 005ECD28 push 0x351E59
    c.eax = R32(c.fs_base);  // 005ECD2D mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005ECD33 push eax
    W32(c.fs_base, c.esp);  // 005ECD34 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 005ECD3B sub esp, 0x60
    Push(c, c.ebx);  // 005ECD3E push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 005ECD3F mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 005ECD42 push esi
    Push(c, c.edi);  // 005ECD43 push edi
    Push(c, 0x83ABFCu);  // 005ECD44 push 0x83ABFC
    Push(c, c.ecx);  // 005ECD49 push ecx
    c.eax = c.esp;  // 005ECD4A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005ECD4C mov [esp+0x28], esp
    W32(c.eax, c.ebx);  // 005ECD50 mov [eax], ebx
    CallAt(c, 0x0011D930, 0x005ECD57);  // 005ECD52 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 005ECD57 add esp, 0x08
    Push(c, 0x80CFB4u);  // 005ECD5A push 0x80CFB4
    c.ecx = c.esp + 0x14u;  // 005ECD5F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005ECD68);  // 005ECD63 call 0x0011EB50
    Push(c, 0x0u);  // 005ECD68 push 0x00
    Push(c, 0x0u);  // 005ECD6A push 0x00
    Push(c, 0x0u);  // 005ECD6C push 0x00
    c.eax = c.esp + 0x1Cu;  // 005ECD6E lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005ECD72 push 0xD786B4C
    Push(c, c.eax);  // 005ECD77 push eax
    W32(c.esp + 0x88u, 0x0u);  // 005ECD78 mov dword ptr [esp+0x88], 0x00
    CallAt(c, R32(0x9221C4u), 0x005ECD89);  // 005ECD83 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005ECD89 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005ECD8C lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005ECD90 mov edi, eax
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 005ECD92 mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005ECD9F);  // 005ECD9A call 0x0011D640
    Push(c, c.edi);  // 005ECD9F push edi
    CallAt(c, R32(0x922A44u), 0x005ECDA6);  // 005ECDA0 call [0x00922A44]
    c.esp = c.esp + 0x4u;  // 005ECDA6 add esp, 0x04
    W32(c.esp + 0x20u, 0x7CE15BDFu);  // 005ECDA9 mov dword ptr [esp+0x20], 0x7CE15BDF
    W32(c.esp + 0x1Cu, 0xE8B9C7Du);  // 005ECDB1 mov dword ptr [esp+0x1C], 0xE8B9C7D
    c.esp = c.esp;  // 005ECDB9 lea esp, [esp]
loc_005ECDC0:
    Push(c, 0x7F5C28u);  // 005ECDC0 push 0x7F5C28
    c.ecx = c.esp + 0x1Cu;  // 005ECDC5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005ECDCE);  // 005ECDC9 call 0x0011EB50
    Push(c, 0x7F5C28u);  // 005ECDCE push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 005ECDD3 lea ecx, [esp+0x18]
    W32(c.esp + 0x78u, 0x1u);  // 005ECDD7 mov dword ptr [esp+0x78], 0x01
    CallAt(c, 0x0011EB50, 0x005ECDE4);  // 005ECDDF call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 005ECDE4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005ECDE8 push ecx
    c.ecx = R32(0x921EBCu);  // 005ECDE9 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x19Cu;  // 005ECDEF add ecx, 0x19C
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 005ECDF5 mov byte ptr [esp+0x78], 0x02
    CallAt(c, 0x004641E0, 0x005ECDFF);  // 005ECDFA call 0x004641E0
    c.esi = c.eax;  // 005ECDFF mov esi, eax
    c.edx = c.esp + 0x20u;  // 005ECE01 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005ECE05 push edx
    c.eax = c.esp + 0x14u;  // 005ECE06 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005ECE0A push eax
    c.ecx = c.esi;  // 005ECE0B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005ECE12);  // 005ECE0D call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005ECE12 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005ECE15 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005ECE1B jnz 0x005ECE44
        c.ecx = c.esp + 0x28u;  // 005ECE1D lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 005ECE21 push ecx
        c.edx = c.esp + 0x34u;  // 005ECE22 lea edx, [esp+0x34]
        Push(c, c.edx);  // 005ECE26 push edx
        c.ecx = c.esi;  // 005ECE27 mov ecx, esi
        W32(c.esp + 0x30u, 0x7CE15BDFu);  // 005ECE29 mov dword ptr [esp+0x30], 0x7CE15BDF
        W32(c.esp + 0x34u, 0x0u);  // 005ECE31 mov dword ptr [esp+0x34], 0x00
        CallAt(c, 0x004608A0, 0x005ECE3E);  // 005ECE39 call 0x004608A0
        c.eax = R32(c.eax);  // 005ECE3E mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 005ECE40 mov [esp+0x10], eax
    }
    c.esi = R32(c.eax + 0xCu);  // 005ECE44 mov esi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005ECE47 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x18u;  // 005ECE4F lea eax, [esp+0x18]
    Push(c, c.eax);  // 005ECE53 push eax
    c.ecx = c.esp + 0x3Cu;  // 005ECE54 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005ECE58 push ecx
    Push(c, c.ebx);  // 005ECE59 push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005ECE5A movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005ECE60 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005ECE66 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922620u), 0x005ECE72);  // 005ECE6C call [0x00922620]
    c.edx = R32(c.esp + 0x44u);  // 005ECE72 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 005ECE76 mov eax, [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 005ECE7A movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x4Cu);  // 005ECE82 mov ecx, [esp+0x4C]
    W32(c.esp + 0x5Cu, c.edx);  // 005ECE86 mov [esp+0x5C], edx
    c.edx = c.esp + 0x20u;  // 005ECE8A lea edx, [esp+0x20]
    W32(c.esp + 0x60u, c.eax);  // 005ECE8E mov [esp+0x60], eax
    Push(c, c.edx);  // 005ECE92 push edx
    c.eax = c.esp + 0x54u;  // 005ECE93 lea eax, [esp+0x54]
    Push(c, c.eax);  // 005ECE97 push eax
    Push(c, c.ebx);  // 005ECE98 push ebx
    W32(c.esp + 0x70u, c.ecx);  // 005ECE99 mov [esp+0x70], ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005ECE9D movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005ECEA3 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005ECEA9 movss [esp+0x64], xmm0
    CallAt(c, R32(0x92261Cu), 0x005ECEB5);  // 005ECEAF call [0x0092261C]
    c.ecx = R32(c.esp + 0x5Cu);  // 005ECEB5 mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 005ECEB9 mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 005ECEBD mov eax, [esp+0x64]
    Push(c, c.esi);  // 005ECEC1 push esi
    W32(c.esp + 0x78u, c.ecx);  // 005ECEC2 mov [esp+0x78], ecx
    c.ecx = c.esp + 0x6Cu;  // 005ECEC6 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 005ECECA push ecx
    W32(c.esp + 0x80u, c.edx);  // 005ECECB mov [esp+0x80], edx
    c.edx = c.esp + 0x7Cu;  // 005ECED2 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 005ECED6 push edx
    Push(c, 0x54E3B2B6u);  // 005ECED7 push 0x54E3B2B6
    Push(c, c.edi);  // 005ECEDC push edi
    W32(c.esp + 0x90u, c.eax);  // 005ECEDD mov [esp+0x90], eax
    CallAt(c, R32(0x9224C0u), 0x005ECEEA);  // 005ECEE4 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005ECEEA add esp, 0x2C
    c.ecx = c.esp + 0x14u;  // 005ECEED lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 005ECEF1 mov byte ptr [esp+0x74], 0x01
    CallAt(c, 0x0011D640, 0x005ECEFB);  // 005ECEF6 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005ECEFB lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 005ECEFF mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005ECF0C);  // 005ECF07 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005ECF0C mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005ECF11 push eax
    Push(c, c.ecx);  // 005ECF12 push ecx
    c.eax = c.esp;  // 005ECF13 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005ECF15 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 005ECF19 mov [eax], edi
    CallAt(c, 0x0011E570, 0x005ECF20);  // 005ECF1B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005ECF20 add esp, 0x08
    goto loc_005ECDC0;  // 005ECF23 jmp 0x005ECDC0
}

// BroLvl_gela_DukwDriver_5ECF30 (005ECF30): calls Scr_EndOnString ("reached_end_node"), the script interface's GScr_GetEntArray ("dukw_gunner"), the script interface's GScr_ClearEntFlag4000000, HashMap_Index_PROLOGUE_4641E0 ("tag_gunner", "tag_gunner"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; sets to 1 the byte +0x74 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_gela_DukwDriver, 0x005ECD20, of GELA)
void BroLvl_gela_DukwDriver_5ECF30(X86Context& c) {
    Push(c, c.ebp);  // 005ECF30 push ebp
    c.ebp = c.esp;  // 005ECF31 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 005ECF33 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 005ECF36 push 0xFFFFFFFF
    Push(c, 0x351E7Bu);  // 005ECF38 push 0x351E7B
    c.eax = R32(c.fs_base);  // 005ECF3D mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005ECF43 push eax
    W32(c.fs_base, c.esp);  // 005ECF44 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 005ECF4B sub esp, 0x60
    Push(c, c.ebx);  // 005ECF4E push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 005ECF4F mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 005ECF52 push esi
    Push(c, c.edi);  // 005ECF53 push edi
    Push(c, 0x83ABFCu);  // 005ECF54 push 0x83ABFC
    Push(c, c.ecx);  // 005ECF59 push ecx
    c.eax = c.esp;  // 005ECF5A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005ECF5C mov [esp+0x28], esp
    W32(c.eax, c.ebx);  // 005ECF60 mov [eax], ebx
    CallAt(c, 0x0011D930, 0x005ECF67);  // 005ECF62 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 005ECF67 add esp, 0x08
    Push(c, 0x80CFC0u);  // 005ECF6A push 0x80CFC0
    c.ecx = c.esp + 0x14u;  // 005ECF6F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005ECF78);  // 005ECF73 call 0x0011EB50
    Push(c, 0x0u);  // 005ECF78 push 0x00
    Push(c, 0x0u);  // 005ECF7A push 0x00
    Push(c, 0x0u);  // 005ECF7C push 0x00
    c.eax = c.esp + 0x1Cu;  // 005ECF7E lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005ECF82 push 0xD786B4C
    Push(c, c.eax);  // 005ECF87 push eax
    W32(c.esp + 0x88u, 0x0u);  // 005ECF88 mov dword ptr [esp+0x88], 0x00
    CallAt(c, R32(0x9221C4u), 0x005ECF99);  // 005ECF93 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005ECF99 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005ECF9C lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005ECFA0 mov edi, eax
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 005ECFA2 mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005ECFAF);  // 005ECFAA call 0x0011D640
    Push(c, c.edi);  // 005ECFAF push edi
    CallAt(c, R32(0x922A44u), 0x005ECFB6);  // 005ECFB0 call [0x00922A44]
    c.esp = c.esp + 0x4u;  // 005ECFB6 add esp, 0x04
    W32(c.esp + 0x20u, 0x7D7DA3DFu);  // 005ECFB9 mov dword ptr [esp+0x20], 0x7D7DA3DF
    W32(c.esp + 0x1Cu, 0x8F87C7Du);  // 005ECFC1 mov dword ptr [esp+0x1C], 0x8F87C7D
    c.esp = c.esp;  // 005ECFC9 lea esp, [esp]
loc_005ECFD0:
    Push(c, 0x7FA47Cu);  // 005ECFD0 push 0x7FA47C
    c.ecx = c.esp + 0x1Cu;  // 005ECFD5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005ECFDE);  // 005ECFD9 call 0x0011EB50
    Push(c, 0x7FA47Cu);  // 005ECFDE push 0x7FA47C
    c.ecx = c.esp + 0x18u;  // 005ECFE3 lea ecx, [esp+0x18]
    W32(c.esp + 0x78u, 0x1u);  // 005ECFE7 mov dword ptr [esp+0x78], 0x01
    CallAt(c, 0x0011EB50, 0x005ECFF4);  // 005ECFEF call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 005ECFF4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005ECFF8 push ecx
    c.ecx = R32(0x921EBCu);  // 005ECFF9 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x19Cu;  // 005ECFFF add ecx, 0x19C
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 005ED005 mov byte ptr [esp+0x78], 0x02
    CallAt(c, 0x004641E0, 0x005ED00F);  // 005ED00A call 0x004641E0
    c.esi = c.eax;  // 005ED00F mov esi, eax
    c.edx = c.esp + 0x20u;  // 005ED011 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005ED015 push edx
    c.eax = c.esp + 0x14u;  // 005ED016 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005ED01A push eax
    c.ecx = c.esi;  // 005ED01B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005ED022);  // 005ED01D call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005ED022 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005ED025 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005ED02B jnz 0x005ED054
        c.ecx = c.esp + 0x28u;  // 005ED02D lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 005ED031 push ecx
        c.edx = c.esp + 0x34u;  // 005ED032 lea edx, [esp+0x34]
        Push(c, c.edx);  // 005ED036 push edx
        c.ecx = c.esi;  // 005ED037 mov ecx, esi
        W32(c.esp + 0x30u, 0x7D7DA3DFu);  // 005ED039 mov dword ptr [esp+0x30], 0x7D7DA3DF
        W32(c.esp + 0x34u, 0x0u);  // 005ED041 mov dword ptr [esp+0x34], 0x00
        CallAt(c, 0x004608A0, 0x005ED04E);  // 005ED049 call 0x004608A0
        c.eax = R32(c.eax);  // 005ED04E mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 005ED050 mov [esp+0x10], eax
    }
    c.esi = R32(c.eax + 0xCu);  // 005ED054 mov esi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005ED057 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x18u;  // 005ED05F lea eax, [esp+0x18]
    Push(c, c.eax);  // 005ED063 push eax
    c.ecx = c.esp + 0x3Cu;  // 005ED064 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005ED068 push ecx
    Push(c, c.ebx);  // 005ED069 push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005ED06A movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005ED070 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005ED076 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922620u), 0x005ED082);  // 005ED07C call [0x00922620]
    c.edx = R32(c.esp + 0x44u);  // 005ED082 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 005ED086 mov eax, [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 005ED08A movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x4Cu);  // 005ED092 mov ecx, [esp+0x4C]
    W32(c.esp + 0x5Cu, c.edx);  // 005ED096 mov [esp+0x5C], edx
    c.edx = c.esp + 0x20u;  // 005ED09A lea edx, [esp+0x20]
    W32(c.esp + 0x60u, c.eax);  // 005ED09E mov [esp+0x60], eax
    Push(c, c.edx);  // 005ED0A2 push edx
    c.eax = c.esp + 0x54u;  // 005ED0A3 lea eax, [esp+0x54]
    Push(c, c.eax);  // 005ED0A7 push eax
    Push(c, c.ebx);  // 005ED0A8 push ebx
    W32(c.esp + 0x70u, c.ecx);  // 005ED0A9 mov [esp+0x70], ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005ED0AD movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005ED0B3 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005ED0B9 movss [esp+0x64], xmm0
    CallAt(c, R32(0x92261Cu), 0x005ED0C5);  // 005ED0BF call [0x0092261C]
    c.ecx = R32(c.esp + 0x5Cu);  // 005ED0C5 mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 005ED0C9 mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 005ED0CD mov eax, [esp+0x64]
    Push(c, c.esi);  // 005ED0D1 push esi
    W32(c.esp + 0x78u, c.ecx);  // 005ED0D2 mov [esp+0x78], ecx
    c.ecx = c.esp + 0x6Cu;  // 005ED0D6 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 005ED0DA push ecx
    W32(c.esp + 0x80u, c.edx);  // 005ED0DB mov [esp+0x80], edx
    c.edx = c.esp + 0x7Cu;  // 005ED0E2 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 005ED0E6 push edx
    Push(c, 0x54E3B2B6u);  // 005ED0E7 push 0x54E3B2B6
    Push(c, c.edi);  // 005ED0EC push edi
    W32(c.esp + 0x90u, c.eax);  // 005ED0ED mov [esp+0x90], eax
    CallAt(c, R32(0x9224C0u), 0x005ED0FA);  // 005ED0F4 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005ED0FA add esp, 0x2C
    c.ecx = c.esp + 0x14u;  // 005ED0FD lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 005ED101 mov byte ptr [esp+0x74], 0x01
    CallAt(c, 0x0011D640, 0x005ED10B);  // 005ED106 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005ED10B lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 005ED10F mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005ED11C);  // 005ED117 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005ED11C mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005ED121 push eax
    Push(c, c.ecx);  // 005ED122 push ecx
    c.eax = c.esp;  // 005ED123 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005ED125 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 005ED129 mov [eax], edi
    CallAt(c, 0x0011E570, 0x005ED130);  // 005ED12B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005ED130 add esp, 0x08
    goto loc_005ECFD0;  // 005ED133 jmp 0x005ECFD0
}

// BroLvl_gela_DukwDriver_5ED310 (005ED310): calls Scr_EndOnString ("reached_end_node"), the script interface's GScr_GetEntArray ("dukw_gunner"), the script interface's GScr_ClearEntFlag4000000, HashMap_Index_PROLOGUE_4641E0 ("tag_gunner", "tag_gunner"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; sets to 1 the byte +0x74 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_gela_DukwDriver, 0x005ECD20, of GELA)
void BroLvl_gela_DukwDriver_5ED310(X86Context& c) {
    Push(c, c.ebp);  // 005ED310 push ebp
    c.ebp = c.esp;  // 005ED311 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 005ED313 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 005ED316 push 0xFFFFFFFF
    Push(c, 0x351EB7u);  // 005ED318 push 0x351EB7
    c.eax = R32(c.fs_base);  // 005ED31D mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005ED323 push eax
    W32(c.fs_base, c.esp);  // 005ED324 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 005ED32B sub esp, 0x60
    Push(c, c.ebx);  // 005ED32E push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 005ED32F mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 005ED332 push esi
    Push(c, c.edi);  // 005ED333 push edi
    Push(c, 0x83ABFCu);  // 005ED334 push 0x83ABFC
    Push(c, c.ecx);  // 005ED339 push ecx
    c.eax = c.esp;  // 005ED33A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005ED33C mov [esp+0x28], esp
    W32(c.eax, c.ebx);  // 005ED340 mov [eax], ebx
    CallAt(c, 0x0011D930, 0x005ED347);  // 005ED342 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 005ED347 add esp, 0x08
    Push(c, 0x80CFC0u);  // 005ED34A push 0x80CFC0
    c.ecx = c.esp + 0x14u;  // 005ED34F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005ED358);  // 005ED353 call 0x0011EB50
    Push(c, 0x0u);  // 005ED358 push 0x00
    Push(c, 0x0u);  // 005ED35A push 0x00
    Push(c, 0x0u);  // 005ED35C push 0x00
    c.eax = c.esp + 0x1Cu;  // 005ED35E lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005ED362 push 0xD786B4C
    Push(c, c.eax);  // 005ED367 push eax
    W32(c.esp + 0x88u, 0x0u);  // 005ED368 mov dword ptr [esp+0x88], 0x00
    CallAt(c, R32(0x9221C4u), 0x005ED379);  // 005ED373 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005ED379 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005ED37C lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005ED380 mov edi, eax
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 005ED382 mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005ED38F);  // 005ED38A call 0x0011D640
    Push(c, c.edi);  // 005ED38F push edi
    CallAt(c, R32(0x922A44u), 0x005ED396);  // 005ED390 call [0x00922A44]
    c.esp = c.esp + 0x4u;  // 005ED396 add esp, 0x04
    W32(c.esp + 0x20u, 0xF3EE4001u);  // 005ED399 mov dword ptr [esp+0x20], 0xF3EE4001
    W32(c.esp + 0x1Cu, 0x8F87C7Du);  // 005ED3A1 mov dword ptr [esp+0x1C], 0x8F87C7D
    c.esp = c.esp;  // 005ED3A9 lea esp, [esp]
loc_005ED3B0:
    Push(c, 0x7FA47Cu);  // 005ED3B0 push 0x7FA47C
    c.ecx = c.esp + 0x1Cu;  // 005ED3B5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005ED3BE);  // 005ED3B9 call 0x0011EB50
    Push(c, 0x7FA47Cu);  // 005ED3BE push 0x7FA47C
    c.ecx = c.esp + 0x18u;  // 005ED3C3 lea ecx, [esp+0x18]
    W32(c.esp + 0x78u, 0x1u);  // 005ED3C7 mov dword ptr [esp+0x78], 0x01
    CallAt(c, 0x0011EB50, 0x005ED3D4);  // 005ED3CF call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 005ED3D4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005ED3D8 push ecx
    c.ecx = R32(0x921EBCu);  // 005ED3D9 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x19Cu;  // 005ED3DF add ecx, 0x19C
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 005ED3E5 mov byte ptr [esp+0x78], 0x02
    CallAt(c, 0x004641E0, 0x005ED3EF);  // 005ED3EA call 0x004641E0
    c.esi = c.eax;  // 005ED3EF mov esi, eax
    c.edx = c.esp + 0x20u;  // 005ED3F1 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005ED3F5 push edx
    c.eax = c.esp + 0x14u;  // 005ED3F6 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005ED3FA push eax
    c.ecx = c.esi;  // 005ED3FB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005ED402);  // 005ED3FD call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005ED402 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005ED405 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005ED40B jnz 0x005ED434
        c.ecx = c.esp + 0x28u;  // 005ED40D lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 005ED411 push ecx
        c.edx = c.esp + 0x34u;  // 005ED412 lea edx, [esp+0x34]
        Push(c, c.edx);  // 005ED416 push edx
        c.ecx = c.esi;  // 005ED417 mov ecx, esi
        W32(c.esp + 0x30u, 0xF3EE4001u);  // 005ED419 mov dword ptr [esp+0x30], 0xF3EE4001
        W32(c.esp + 0x34u, 0x0u);  // 005ED421 mov dword ptr [esp+0x34], 0x00
        CallAt(c, 0x004608A0, 0x005ED42E);  // 005ED429 call 0x004608A0
        c.eax = R32(c.eax);  // 005ED42E mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 005ED430 mov [esp+0x10], eax
    }
    c.esi = R32(c.eax + 0xCu);  // 005ED434 mov esi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005ED437 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x18u;  // 005ED43F lea eax, [esp+0x18]
    Push(c, c.eax);  // 005ED443 push eax
    c.ecx = c.esp + 0x3Cu;  // 005ED444 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005ED448 push ecx
    Push(c, c.ebx);  // 005ED449 push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005ED44A movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005ED450 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005ED456 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922620u), 0x005ED462);  // 005ED45C call [0x00922620]
    c.edx = R32(c.esp + 0x44u);  // 005ED462 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 005ED466 mov eax, [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 005ED46A movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x4Cu);  // 005ED472 mov ecx, [esp+0x4C]
    W32(c.esp + 0x5Cu, c.edx);  // 005ED476 mov [esp+0x5C], edx
    c.edx = c.esp + 0x20u;  // 005ED47A lea edx, [esp+0x20]
    W32(c.esp + 0x60u, c.eax);  // 005ED47E mov [esp+0x60], eax
    Push(c, c.edx);  // 005ED482 push edx
    c.eax = c.esp + 0x54u;  // 005ED483 lea eax, [esp+0x54]
    Push(c, c.eax);  // 005ED487 push eax
    Push(c, c.ebx);  // 005ED488 push ebx
    W32(c.esp + 0x70u, c.ecx);  // 005ED489 mov [esp+0x70], ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005ED48D movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005ED493 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005ED499 movss [esp+0x64], xmm0
    CallAt(c, R32(0x92261Cu), 0x005ED4A5);  // 005ED49F call [0x0092261C]
    c.ecx = R32(c.esp + 0x5Cu);  // 005ED4A5 mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 005ED4A9 mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 005ED4AD mov eax, [esp+0x64]
    Push(c, c.esi);  // 005ED4B1 push esi
    W32(c.esp + 0x78u, c.ecx);  // 005ED4B2 mov [esp+0x78], ecx
    c.ecx = c.esp + 0x6Cu;  // 005ED4B6 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 005ED4BA push ecx
    W32(c.esp + 0x80u, c.edx);  // 005ED4BB mov [esp+0x80], edx
    c.edx = c.esp + 0x7Cu;  // 005ED4C2 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 005ED4C6 push edx
    Push(c, 0x54E3B2B6u);  // 005ED4C7 push 0x54E3B2B6
    Push(c, c.edi);  // 005ED4CC push edi
    W32(c.esp + 0x90u, c.eax);  // 005ED4CD mov [esp+0x90], eax
    CallAt(c, R32(0x9224C0u), 0x005ED4DA);  // 005ED4D4 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005ED4DA add esp, 0x2C
    c.ecx = c.esp + 0x14u;  // 005ED4DD lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 005ED4E1 mov byte ptr [esp+0x74], 0x01
    CallAt(c, 0x0011D640, 0x005ED4EB);  // 005ED4E6 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005ED4EB lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 005ED4EF mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005ED4FC);  // 005ED4F7 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005ED4FC mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005ED501 push eax
    Push(c, c.ecx);  // 005ED502 push ecx
    c.eax = c.esp;  // 005ED503 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005ED505 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 005ED509 mov [eax], edi
    CallAt(c, 0x0011E570, 0x005ED510);  // 005ED50B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005ED510 add esp, 0x08
    goto loc_005ED3B0;  // 005ED513 jmp 0x005ED3B0
}

// BroLvl_gela_DukwPassenger1 (005ED520): calls Scr_EndOnString ("reached_end_node"), the script interface's GScr_ClearEntFlag4000000, HashMap_Index_PROLOGUE_4641E0 ("tag_passenger1", "tag_passenger1"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; sets to 1 the byte +0x78 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_DukwPassenger1(X86Context& c) {
    Push(c, c.ebp);  // 005ED520 push ebp
    c.ebp = c.esp;  // 005ED521 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 005ED523 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 005ED526 push 0xFFFFFFFF
    Push(c, 0x351ED1u);  // 005ED528 push 0x351ED1
    c.eax = R32(c.fs_base);  // 005ED52D mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005ED533 push eax
    W32(c.fs_base, c.esp);  // 005ED534 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 005ED53B sub esp, 0x60
    Push(c, c.ebx);  // 005ED53E push ebx
    Push(c, c.esi);  // 005ED53F push esi
    Push(c, c.edi);  // 005ED540 push edi
    c.edi = R32(c.ebp + 0x8u);  // 005ED541 mov edi, [ebp+0x08]
    Push(c, 0x83ABFCu);  // 005ED544 push 0x83ABFC
    Push(c, c.ecx);  // 005ED549 push ecx
    c.eax = c.esp;  // 005ED54A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005ED54C mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 005ED550 mov [eax], edi
    CallAt(c, 0x0011D930, 0x005ED557);  // 005ED552 call 0x0011D930
    c.eax = R32(0x921EBCu);  // 005ED557 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005ED55C mov eax, [eax+0x864]
    Push(c, c.eax);  // 005ED562 push eax
    CallAt(c, R32(0x922A44u), 0x005ED569);  // 005ED563 call [0x00922A44]
    c.esp = c.esp + 0xCu;  // 005ED569 add esp, 0x0C
    W32(c.esp + 0x20u, 0xD933DA87u);  // 005ED56C mov dword ptr [esp+0x20], 0xD933DA87
    W32(c.esp + 0x1Cu, 0x86206119u);  // 005ED574 mov dword ptr [esp+0x1C], 0x86206119
    c.ebx = 0u;  // 005ED57C xor ebx, ebx
    c.edi = c.edi;  // 005ED57E mov edi, edi
loc_005ED580:
    Push(c, 0x7FC0BCu);  // 005ED580 push 0x7FC0BC
    c.ecx = c.esp + 0x1Cu;  // 005ED585 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005ED58E);  // 005ED589 call 0x0011EB50
    Push(c, 0x7FC0BCu);  // 005ED58E push 0x7FC0BC
    c.ecx = c.esp + 0x18u;  // 005ED593 lea ecx, [esp+0x18]
    W32(c.esp + 0x78u, c.ebx);  // 005ED597 mov [esp+0x78], ebx
    CallAt(c, 0x0011EB50, 0x005ED5A0);  // 005ED59B call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 005ED5A0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005ED5A4 push ecx
    c.ecx = R32(0x921EBCu);  // 005ED5A5 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x19Cu;  // 005ED5AB add ecx, 0x19C
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 005ED5B1 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x004641E0, 0x005ED5BB);  // 005ED5B6 call 0x004641E0
    c.esi = c.eax;  // 005ED5BB mov esi, eax
    c.edx = c.esp + 0x20u;  // 005ED5BD lea edx, [esp+0x20]
    Push(c, c.edx);  // 005ED5C1 push edx
    c.eax = c.esp + 0x14u;  // 005ED5C2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005ED5C6 push eax
    c.ecx = c.esi;  // 005ED5C7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005ED5CE);  // 005ED5C9 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005ED5CE mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005ED5D1 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005ED5D7 jnz 0x005ED5FC
        c.ecx = c.esp + 0x28u;  // 005ED5D9 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 005ED5DD push ecx
        c.edx = c.esp + 0x34u;  // 005ED5DE lea edx, [esp+0x34]
        Push(c, c.edx);  // 005ED5E2 push edx
        c.ecx = c.esi;  // 005ED5E3 mov ecx, esi
        W32(c.esp + 0x30u, 0xD933DA87u);  // 005ED5E5 mov dword ptr [esp+0x30], 0xD933DA87
        W32(c.esp + 0x34u, c.ebx);  // 005ED5ED mov [esp+0x34], ebx
        CallAt(c, 0x004608A0, 0x005ED5F6);  // 005ED5F1 call 0x004608A0
        c.eax = R32(c.eax);  // 005ED5F6 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 005ED5F8 mov [esp+0x10], eax
    }
    c.esi = R32(c.eax + 0xCu);  // 005ED5FC mov esi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005ED5FF movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x18u;  // 005ED607 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005ED60B push eax
    c.ecx = c.esp + 0x3Cu;  // 005ED60C lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005ED610 push ecx
    Push(c, c.edi);  // 005ED611 push edi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005ED612 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005ED618 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005ED61E movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922620u), 0x005ED62A);  // 005ED624 call [0x00922620]
    c.edx = R32(c.esp + 0x44u);  // 005ED62A mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 005ED62E mov eax, [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 005ED632 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x4Cu);  // 005ED63A mov ecx, [esp+0x4C]
    W32(c.esp + 0x5Cu, c.edx);  // 005ED63E mov [esp+0x5C], edx
    c.edx = c.esp + 0x20u;  // 005ED642 lea edx, [esp+0x20]
    W32(c.esp + 0x60u, c.eax);  // 005ED646 mov [esp+0x60], eax
    Push(c, c.edx);  // 005ED64A push edx
    c.eax = c.esp + 0x54u;  // 005ED64B lea eax, [esp+0x54]
    Push(c, c.eax);  // 005ED64F push eax
    Push(c, c.edi);  // 005ED650 push edi
    W32(c.esp + 0x70u, c.ecx);  // 005ED651 mov [esp+0x70], ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005ED655 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005ED65B movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005ED661 movss [esp+0x64], xmm0
    CallAt(c, R32(0x92261Cu), 0x005ED66D);  // 005ED667 call [0x0092261C]
    c.ecx = R32(c.esp + 0x5Cu);  // 005ED66D mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 005ED671 mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 005ED675 mov eax, [esp+0x64]
    W32(c.esp + 0x74u, c.ecx);  // 005ED679 mov [esp+0x74], ecx
    c.ecx = R32(0x921EBCu);  // 005ED67D mov ecx, [0x00921EBC]
    W32(c.esp + 0x78u, c.edx);  // 005ED683 mov [esp+0x78], edx
    Push(c, c.esi);  // 005ED687 push esi
    W32(c.esp + 0x80u, c.eax);  // 005ED688 mov [esp+0x80], eax
    c.eax = R32(c.ecx + 0x864u);  // 005ED68F mov eax, [ecx+0x864]
    c.edx = c.esp + 0x6Cu;  // 005ED695 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 005ED699 push edx
    c.ecx = c.esp + 0x7Cu;  // 005ED69A lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 005ED69E push ecx
    Push(c, 0x54E3B2B6u);  // 005ED69F push 0x54E3B2B6
    Push(c, c.eax);  // 005ED6A4 push eax
    CallAt(c, R32(0x9224C0u), 0x005ED6AB);  // 005ED6A5 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005ED6AB add esp, 0x2C
    c.ecx = c.esp + 0x14u;  // 005ED6AE lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 005ED6B2 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x005ED6BB);  // 005ED6B6 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005ED6BB lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 005ED6BF mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005ED6CC);  // 005ED6C7 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005ED6CC mov edx, [0x00921EBC]
    c.eax = 0x54E3B2B6u;  // 005ED6D2 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005ED6D7 push eax
    Push(c, c.ecx);  // 005ED6D8 push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005ED6D9 mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005ED6DF mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005ED6E1 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 005ED6E5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005ED6EC);  // 005ED6E7 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005ED6EC add esp, 0x08
    goto loc_005ED580;  // 005ED6EF jmp 0x005ED580
}

// BroLvl_gela_DukwPassenger3 (005ED8E0): calls Scr_EndOnString ("reached_end_node"), the script interface's GScr_ClearEntFlag4000000, HashMap_Index_PROLOGUE_4641E0 ("tag_passenger3", "tag_passenger3"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; sets to 1 the byte +0x78 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_DukwPassenger3(X86Context& c) {
    Push(c, c.ebp);  // 005ED8E0 push ebp
    c.ebp = c.esp;  // 005ED8E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 005ED8E3 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 005ED8E6 push 0xFFFFFFFF
    Push(c, 0x351F05u);  // 005ED8E8 push 0x351F05
    c.eax = R32(c.fs_base);  // 005ED8ED mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005ED8F3 push eax
    W32(c.fs_base, c.esp);  // 005ED8F4 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 005ED8FB sub esp, 0x60
    Push(c, c.ebx);  // 005ED8FE push ebx
    Push(c, c.esi);  // 005ED8FF push esi
    Push(c, c.edi);  // 005ED900 push edi
    c.edi = R32(c.ebp + 0x8u);  // 005ED901 mov edi, [ebp+0x08]
    Push(c, 0x83ABFCu);  // 005ED904 push 0x83ABFC
    Push(c, c.ecx);  // 005ED909 push ecx
    c.eax = c.esp;  // 005ED90A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005ED90C mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 005ED910 mov [eax], edi
    CallAt(c, 0x0011D930, 0x005ED917);  // 005ED912 call 0x0011D930
    c.eax = R32(0x921EBCu);  // 005ED917 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005ED91C mov eax, [eax+0x848]
    Push(c, c.eax);  // 005ED922 push eax
    CallAt(c, R32(0x922A44u), 0x005ED929);  // 005ED923 call [0x00922A44]
    c.esp = c.esp + 0xCu;  // 005ED929 add esp, 0x0C
    W32(c.esp + 0x20u, 0x5933DA87u);  // 005ED92C mov dword ptr [esp+0x20], 0x5933DA87
    W32(c.esp + 0x1Cu, 0x8620611Bu);  // 005ED934 mov dword ptr [esp+0x1C], 0x8620611B
    c.ebx = 0u;  // 005ED93C xor ebx, ebx
    c.edi = c.edi;  // 005ED93E mov edi, edi
loc_005ED940:
    Push(c, 0x7FC094u);  // 005ED940 push 0x7FC094
    c.ecx = c.esp + 0x1Cu;  // 005ED945 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005ED94E);  // 005ED949 call 0x0011EB50
    Push(c, 0x7FC094u);  // 005ED94E push 0x7FC094
    c.ecx = c.esp + 0x18u;  // 005ED953 lea ecx, [esp+0x18]
    W32(c.esp + 0x78u, c.ebx);  // 005ED957 mov [esp+0x78], ebx
    CallAt(c, 0x0011EB50, 0x005ED960);  // 005ED95B call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 005ED960 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005ED964 push ecx
    c.ecx = R32(0x921EBCu);  // 005ED965 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x19Cu;  // 005ED96B add ecx, 0x19C
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 005ED971 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x004641E0, 0x005ED97B);  // 005ED976 call 0x004641E0
    c.esi = c.eax;  // 005ED97B mov esi, eax
    c.edx = c.esp + 0x20u;  // 005ED97D lea edx, [esp+0x20]
    Push(c, c.edx);  // 005ED981 push edx
    c.eax = c.esp + 0x14u;  // 005ED982 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005ED986 push eax
    c.ecx = c.esi;  // 005ED987 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005ED98E);  // 005ED989 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005ED98E mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005ED991 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005ED997 jnz 0x005ED9BC
        c.ecx = c.esp + 0x28u;  // 005ED999 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 005ED99D push ecx
        c.edx = c.esp + 0x34u;  // 005ED99E lea edx, [esp+0x34]
        Push(c, c.edx);  // 005ED9A2 push edx
        c.ecx = c.esi;  // 005ED9A3 mov ecx, esi
        W32(c.esp + 0x30u, 0x5933DA87u);  // 005ED9A5 mov dword ptr [esp+0x30], 0x5933DA87
        W32(c.esp + 0x34u, c.ebx);  // 005ED9AD mov [esp+0x34], ebx
        CallAt(c, 0x004608A0, 0x005ED9B6);  // 005ED9B1 call 0x004608A0
        c.eax = R32(c.eax);  // 005ED9B6 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 005ED9B8 mov [esp+0x10], eax
    }
    c.esi = R32(c.eax + 0xCu);  // 005ED9BC mov esi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005ED9BF movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x18u;  // 005ED9C7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005ED9CB push eax
    c.ecx = c.esp + 0x3Cu;  // 005ED9CC lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005ED9D0 push ecx
    Push(c, c.edi);  // 005ED9D1 push edi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005ED9D2 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005ED9D8 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005ED9DE movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922620u), 0x005ED9EA);  // 005ED9E4 call [0x00922620]
    c.edx = R32(c.esp + 0x44u);  // 005ED9EA mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 005ED9EE mov eax, [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 005ED9F2 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x4Cu);  // 005ED9FA mov ecx, [esp+0x4C]
    W32(c.esp + 0x5Cu, c.edx);  // 005ED9FE mov [esp+0x5C], edx
    c.edx = c.esp + 0x20u;  // 005EDA02 lea edx, [esp+0x20]
    W32(c.esp + 0x60u, c.eax);  // 005EDA06 mov [esp+0x60], eax
    Push(c, c.edx);  // 005EDA0A push edx
    c.eax = c.esp + 0x54u;  // 005EDA0B lea eax, [esp+0x54]
    Push(c, c.eax);  // 005EDA0F push eax
    Push(c, c.edi);  // 005EDA10 push edi
    W32(c.esp + 0x70u, c.ecx);  // 005EDA11 mov [esp+0x70], ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005EDA15 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005EDA1B movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005EDA21 movss [esp+0x64], xmm0
    CallAt(c, R32(0x92261Cu), 0x005EDA2D);  // 005EDA27 call [0x0092261C]
    c.ecx = R32(c.esp + 0x5Cu);  // 005EDA2D mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 005EDA31 mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 005EDA35 mov eax, [esp+0x64]
    W32(c.esp + 0x74u, c.ecx);  // 005EDA39 mov [esp+0x74], ecx
    c.ecx = R32(0x921EBCu);  // 005EDA3D mov ecx, [0x00921EBC]
    W32(c.esp + 0x78u, c.edx);  // 005EDA43 mov [esp+0x78], edx
    Push(c, c.esi);  // 005EDA47 push esi
    W32(c.esp + 0x80u, c.eax);  // 005EDA48 mov [esp+0x80], eax
    c.eax = R32(c.ecx + 0x848u);  // 005EDA4F mov eax, [ecx+0x848]
    c.edx = c.esp + 0x6Cu;  // 005EDA55 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 005EDA59 push edx
    c.ecx = c.esp + 0x7Cu;  // 005EDA5A lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 005EDA5E push ecx
    Push(c, 0x54E3B2B6u);  // 005EDA5F push 0x54E3B2B6
    Push(c, c.eax);  // 005EDA64 push eax
    CallAt(c, R32(0x9224C0u), 0x005EDA6B);  // 005EDA65 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005EDA6B add esp, 0x2C
    c.ecx = c.esp + 0x14u;  // 005EDA6E lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 005EDA72 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x005EDA7B);  // 005EDA76 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005EDA7B lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 005EDA7F mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005EDA8C);  // 005EDA87 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005EDA8C mov edx, [0x00921EBC]
    c.eax = 0x54E3B2B6u;  // 005EDA92 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005EDA97 push eax
    Push(c, c.ecx);  // 005EDA98 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 005EDA99 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 005EDA9F mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005EDAA1 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 005EDAA5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005EDAAC);  // 005EDAA7 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005EDAAC add esp, 0x08
    goto loc_005ED940;  // 005EDAAF jmp 0x005ED940
}

// BroLvl_gela_DukwDriver_2 (005EDCA0): calls the script interface's GScr_GetEntArray ("dukw_driver"), HashMap_Index_PROLOGUE_4641E0 ("tag_driver", "tag_driver"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x54 of an object it holds (the level object for a notify); threads of BroLvl_gela_DukwDriver; in an SEH frame, its script strings released
void BroLvl_gela_DukwDriver_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005EDCA0 push 0xFFFFFFFF
    Push(c, 0x351F41u);  // 005EDCA2 push 0x351F41
    c.eax = R32(c.fs_base);  // 005EDCA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005EDCAD push eax
    W32(c.fs_base, c.esp);  // 005EDCAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 005EDCB5 sub esp, 0x40
    Push(c, c.ebp);  // 005EDCB8 push ebp
    Push(c, c.esi);  // 005EDCB9 push esi
    Push(c, c.edi);  // 005EDCBA push edi
    Push(c, 0x80CFB4u);  // 005EDCBB push 0x80CFB4
    c.ecx = c.esp + 0x10u;  // 005EDCC0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EDCC9);  // 005EDCC4 call 0x0011EB50
    Push(c, 0x0u);  // 005EDCC9 push 0x00
    Push(c, 0x0u);  // 005EDCCB push 0x00
    Push(c, 0x0u);  // 005EDCCD push 0x00
    c.eax = c.esp + 0x18u;  // 005EDCCF lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005EDCD3 push 0xD786B4C
    Push(c, c.eax);  // 005EDCD8 push eax
    W32(c.esp + 0x68u, 0x0u);  // 005EDCD9 mov dword ptr [esp+0x68], 0x00
    CallAt(c, R32(0x9221C4u), 0x005EDCE7);  // 005EDCE1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005EDCE7 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005EDCEA lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 005EDCEE mov edi, eax
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 005EDCF0 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005EDCFD);  // 005EDCF8 call 0x0011D640
    Push(c, 0x7F5C28u);  // 005EDCFD push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 005EDD02 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005EDD0B);  // 005EDD06 call 0x0011EB50
    Push(c, 0x7F5C28u);  // 005EDD0B push 0x7F5C28
    c.ecx = c.esp + 0x10u;  // 005EDD10 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0x1u);  // 005EDD14 mov dword ptr [esp+0x58], 0x01
    CallAt(c, 0x0011EB50, 0x005EDD21);  // 005EDD1C call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 005EDD21 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EDD25 push ecx
    c.ecx = R32(0x921EBCu);  // 005EDD26 mov ecx, [0x00921EBC]
    c.ebp = 0xF3E78EC8u;  // 005EDD2C mov ebp, 0xF3E78EC8
    c.ecx = c.ecx + 0x19Cu;  // 005EDD31 add ecx, 0x19C
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 005EDD37 mov byte ptr [esp+0x58], 0x02
    W32(c.esp + 0x20u, c.ebp);  // 005EDD3C mov [esp+0x20], ebp
    W32(c.esp + 0x18u, 0xE8B9C7Du);  // 005EDD40 mov dword ptr [esp+0x18], 0xE8B9C7D
    CallAt(c, 0x004641E0, 0x005EDD4D);  // 005EDD48 call 0x004641E0
    c.esi = c.eax;  // 005EDD4D mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 005EDD4F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005EDD53 push edx
    c.eax = c.esp + 0x18u;  // 005EDD54 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EDD58 push eax
    c.ecx = c.esi;  // 005EDD59 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EDD60);  // 005EDD5B call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005EDD60 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 005EDD63 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 005EDD69 jnz 0x005EDD8A
        c.ecx = c.esp + 0x1Cu;  // 005EDD6B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 005EDD6F push ecx
        c.edx = c.esp + 0x18u;  // 005EDD70 lea edx, [esp+0x18]
        Push(c, c.edx);  // 005EDD74 push edx
        c.ecx = c.esi;  // 005EDD75 mov ecx, esi
        W32(c.esp + 0x24u, c.ebp);  // 005EDD77 mov [esp+0x24], ebp
        W32(c.esp + 0x28u, 0x0u);  // 005EDD7B mov dword ptr [esp+0x28], 0x00
        CallAt(c, 0x004608A0, 0x005EDD88);  // 005EDD83 call 0x004608A0
        c.eax = R32(c.eax);  // 005EDD88 mov eax, [eax]
    }
    c.ebp = R32(c.eax + 0xCu);  // 005EDD8A mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EDD8D movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x5Cu);  // 005EDD95 mov esi, [esp+0x5C]
    c.eax = c.esp + 0x10u;  // 005EDD99 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005EDD9D push eax
    c.ecx = c.esp + 0x20u;  // 005EDD9E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005EDDA2 push ecx
    Push(c, c.esi);  // 005EDDA3 push esi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005EDDA4 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005EDDAA movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005EDDB0 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922620u), 0x005EDDBC);  // 005EDDB6 call [0x00922620]
    c.edx = R32(c.esp + 0x28u);  // 005EDDBC mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 005EDDC0 mov eax, [esp+0x2C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EDDC4 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x30u);  // 005EDDCC mov ecx, [esp+0x30]
    W32(c.esp + 0x40u, c.edx);  // 005EDDD0 mov [esp+0x40], edx
    c.edx = c.esp + 0x18u;  // 005EDDD4 lea edx, [esp+0x18]
    W32(c.esp + 0x44u, c.eax);  // 005EDDD8 mov [esp+0x44], eax
    Push(c, c.edx);  // 005EDDDC push edx
    c.eax = c.esp + 0x38u;  // 005EDDDD lea eax, [esp+0x38]
    Push(c, c.eax);  // 005EDDE1 push eax
    Push(c, c.esi);  // 005EDDE2 push esi
    W32(c.esp + 0x54u, c.ecx);  // 005EDDE3 mov [esp+0x54], ecx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005EDDE7 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005EDDED movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005EDDF3 movss [esp+0x48], xmm0
    CallAt(c, R32(0x92261Cu), 0x005EDDFF);  // 005EDDF9 call [0x0092261C]
    c.ecx = R32(c.esp + 0x40u);  // 005EDDFF mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 005EDE03 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 005EDE07 mov eax, [esp+0x48]
    Push(c, c.ebp);  // 005EDE0B push ebp
    W32(c.esp + 0x5Cu, c.ecx);  // 005EDE0C mov [esp+0x5C], ecx
    c.ecx = c.esp + 0x50u;  // 005EDE10 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 005EDE14 push ecx
    W32(c.esp + 0x64u, c.edx);  // 005EDE15 mov [esp+0x64], edx
    c.edx = c.esp + 0x60u;  // 005EDE19 lea edx, [esp+0x60]
    Push(c, c.edx);  // 005EDE1D push edx
    Push(c, 0x54E3B2B6u);  // 005EDE1E push 0x54E3B2B6
    Push(c, c.edi);  // 005EDE23 push edi
    W32(c.esp + 0x74u, c.eax);  // 005EDE24 mov [esp+0x74], eax
    CallAt(c, R32(0x9224C0u), 0x005EDE2E);  // 005EDE28 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005EDE2E add esp, 0x2C
    c.ecx = c.esp + 0xCu;  // 005EDE31 lea ecx, [esp+0x0C]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 005EDE35 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x005EDE3F);  // 005EDE3A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005EDE3F lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 005EDE43 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005EDE50);  // 005EDE4B call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005EDE50 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005EDE55 push eax
    Push(c, c.ecx);  // 005EDE56 push ecx
    c.eax = c.esp;  // 005EDE57 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 005EDE59 mov [esp+0x64], esp
    W32(c.eax, c.edi);  // 005EDE5D mov [eax], edi
    CallAt(c, 0x0011E570, 0x005EDE64);  // 005EDE5F call 0x0011E570
    Push(c, 0xCu);  // 005EDE64 push 0x0C
    CallAt(c, R32(0x922928u), 0x005EDE6C);  // 005EDE66 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005EDE6C add esp, 0x0C
    if (c.eax != 0) {  // 005EDE71 jz 0x005EDE85
        W32(c.eax, 0x7F5BA0u);  // 005EDE73 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ECD20u);  // 005EDE79 mov dword ptr [eax+0x04], 0x5ECD20
        W32(c.eax + 0x8u, c.esi);  // 005EDE80 mov [eax+0x08], esi
        goto loc_005EDE87;  // 005EDE83 jmp 0x005EDE87
    }
    c.eax = 0u;  // 005EDE85 xor eax, eax
loc_005EDE87:
    Push(c, 0x0u);  // 005EDE87 push 0x00
    Push(c, c.eax);  // 005EDE89 push eax
    Push(c, c.esi);  // 005EDE8A push esi
    Push(c, 0x0u);  // 005EDE8B push 0x00
    Push(c, 0x0u);  // 005EDE8D push 0x00
    Push(c, 0x0u);  // 005EDE8F push 0x00
    CallAt(c, R32(0x92216Cu), 0x005EDE97);  // 005EDE91 call [0x0092216C]
    c.ecx = R32(c.esp + 0x64u);  // 005EDE97 mov ecx, [esp+0x64]
    c.esp = c.esp + 0x18u;  // 005EDE9B add esp, 0x18
    c.edi = Pop(c);  // 005EDE9E pop edi
    c.esi = Pop(c);  // 005EDE9F pop esi
    W32(c.fs_base, c.ecx);  // 005EDEA0 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005EDEA7 pop ebp
    c.esp = c.esp + 0x4Cu;  // 005EDEA8 add esp, 0x4C
    return Ret(c);  // 005EDEAB ret
}

// BroLvl_gela_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE_tag_passenger2 (005EE310): calls HashMap_Index_PROLOGUE_4641E0 ("tag_passenger2", "tag_passenger2"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x54 of an object it holds (the level object for a notify); threads of BroLvl_gela_DukwPassenger2; in an SEH frame, its script strings released
void BroLvl_gela_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE_tag_passenger2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005EE310 push 0xFFFFFFFF
    Push(c, 0x351F9Fu);  // 005EE312 push 0x351F9F
    c.eax = R32(c.fs_base);  // 005EE317 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005EE31D push eax
    W32(c.fs_base, c.esp);  // 005EE31E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 005EE325 sub esp, 0x40
    Push(c, c.esi);  // 005EE328 push esi
    Push(c, c.edi);  // 005EE329 push edi
    Push(c, 0x7F5C08u);  // 005EE32A push 0x7F5C08
    c.ecx = c.esp + 0x10u;  // 005EE32F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EE338);  // 005EE333 call 0x0011EB50
    Push(c, 0x7F5C08u);  // 005EE338 push 0x7F5C08
    c.ecx = c.esp + 0xCu;  // 005EE33D lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, 0x0u);  // 005EE341 mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x0011EB50, 0x005EE34E);  // 005EE349 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005EE34E mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005EE354 lea eax, [esp+0x10]
    c.edi = 0x38F9FCCBu;  // 005EE358 mov edi, 0x38F9FCCB
    Push(c, c.eax);  // 005EE35D push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EE35E add ecx, 0x19C
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 005EE364 mov byte ptr [esp+0x54], 0x01
    W32(c.esp + 0x1Cu, c.edi);  // 005EE369 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, 0x8620611Au);  // 005EE36D mov dword ptr [esp+0x14], 0x8620611A
    CallAt(c, 0x004641E0, 0x005EE37A);  // 005EE375 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 005EE37A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EE37E push ecx
    c.esi = c.eax;  // 005EE37F mov esi, eax
    c.edx = c.esp + 0x14u;  // 005EE381 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005EE385 push edx
    c.ecx = c.esi;  // 005EE386 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EE38D);  // 005EE388 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005EE38D mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005EE390 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005EE396 jnz 0x005EE3B7
        c.eax = c.esp + 0x18u;  // 005EE398 lea eax, [esp+0x18]
        Push(c, c.eax);  // 005EE39C push eax
        c.ecx = c.esp + 0x14u;  // 005EE39D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005EE3A1 push ecx
        c.ecx = c.esi;  // 005EE3A2 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005EE3A4 mov [esp+0x20], edi
        W32(c.esp + 0x24u, 0x0u);  // 005EE3A8 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x005EE3B5);  // 005EE3B0 call 0x004608A0
        c.eax = R32(c.eax);  // 005EE3B5 mov eax, [eax]
    }
    c.edi = R32(c.eax + 0xCu);  // 005EE3B7 mov edi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EE3BA movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x58u);  // 005EE3C2 mov esi, [esp+0x58]
    c.edx = c.esp + 0xCu;  // 005EE3C6 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005EE3CA push edx
    c.eax = c.esp + 0x1Cu;  // 005EE3CB lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005EE3CF push eax
    Push(c, c.esi);  // 005EE3D0 push esi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005EE3D1 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005EE3D7 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005EE3DD movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x005EE3E9);  // 005EE3E3 call [0x00922620]
    c.ecx = R32(c.esp + 0x24u);  // 005EE3E9 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 005EE3ED mov edx, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EE3F1 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x2Cu);  // 005EE3F9 mov eax, [esp+0x2C]
    W32(c.esp + 0x3Cu, c.ecx);  // 005EE3FD mov [esp+0x3C], ecx
    c.ecx = c.esp + 0x14u;  // 005EE401 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.edx);  // 005EE405 mov [esp+0x40], edx
    Push(c, c.ecx);  // 005EE409 push ecx
    c.edx = c.esp + 0x34u;  // 005EE40A lea edx, [esp+0x34]
    Push(c, c.edx);  // 005EE40E push edx
    Push(c, c.esi);  // 005EE40F push esi
    W32(c.esp + 0x50u, c.eax);  // 005EE410 mov [esp+0x50], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005EE414 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005EE41A movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005EE420 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x005EE42C);  // 005EE426 call [0x0092261C]
    c.ecx = R32(c.esp + 0x40u);  // 005EE42C mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 005EE430 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x3Cu);  // 005EE434 mov eax, [esp+0x3C]
    W32(c.esp + 0x58u, c.ecx);  // 005EE438 mov [esp+0x58], ecx
    Push(c, c.edi);  // 005EE43C push edi
    W32(c.esp + 0x60u, c.edx);  // 005EE43D mov [esp+0x60], edx
    c.ecx = c.esp + 0x4Cu;  // 005EE441 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005EE445 push ecx
    W32(c.esp + 0x5Cu, c.eax);  // 005EE446 mov [esp+0x5C], eax
    c.eax = R32(0x921EBCu);  // 005EE44A mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x8B8u);  // 005EE44F mov eax, [eax+0x8B8]
    c.edx = c.esp + 0x5Cu;  // 005EE455 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 005EE459 push edx
    Push(c, 0x54E3B2B6u);  // 005EE45A push 0x54E3B2B6
    Push(c, c.eax);  // 005EE45F push eax
    CallAt(c, R32(0x9224C0u), 0x005EE466);  // 005EE460 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005EE466 add esp, 0x2C
    c.ecx = c.esp + 0x8u;  // 005EE469 lea ecx, [esp+0x08]
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 005EE46D mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x005EE477);  // 005EE472 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005EE477 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 005EE47B mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005EE488);  // 005EE483 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005EE488 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005EE48D push eax
    Push(c, c.ecx);  // 005EE48E push ecx
    c.ecx = R32(0x921EBCu);  // 005EE48F mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x8B8u);  // 005EE495 mov edx, [ecx+0x8B8]
    c.eax = c.esp;  // 005EE49B mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 005EE49D mov [esp+0x60], esp
    W32(c.eax, c.edx);  // 005EE4A1 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005EE4A8);  // 005EE4A3 call 0x0011E570
    Push(c, 0xCu);  // 005EE4A8 push 0x0C
    CallAt(c, R32(0x922928u), 0x005EE4B0);  // 005EE4AA call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005EE4B0 add esp, 0x0C
    if (c.eax != 0) {  // 005EE4B5 jz 0x005EE4C9
        W32(c.eax, 0x7F5BA0u);  // 005EE4B7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ED700u);  // 005EE4BD mov dword ptr [eax+0x04], 0x5ED700
        W32(c.eax + 0x8u, c.esi);  // 005EE4C4 mov [eax+0x08], esi
        goto loc_005EE4CB;  // 005EE4C7 jmp 0x005EE4CB
    }
    c.eax = 0u;  // 005EE4C9 xor eax, eax
loc_005EE4CB:
    Push(c, 0x0u);  // 005EE4CB push 0x00
    Push(c, c.eax);  // 005EE4CD push eax
    Push(c, c.esi);  // 005EE4CE push esi
    Push(c, 0x0u);  // 005EE4CF push 0x00
    Push(c, 0x0u);  // 005EE4D1 push 0x00
    Push(c, 0x0u);  // 005EE4D3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005EE4DB);  // 005EE4D5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x60u);  // 005EE4DB mov ecx, [esp+0x60]
    c.esp = c.esp + 0x18u;  // 005EE4DF add esp, 0x18
    c.edi = Pop(c);  // 005EE4E2 pop edi
    W32(c.fs_base, c.ecx);  // 005EE4E3 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005EE4EA pop esi
    c.esp = c.esp + 0x4Cu;  // 005EE4EB add esp, 0x4C
    return Ret(c);  // 005EE4EE ret
}

// BroLvl_gela_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE_tag_passenger4 (005EE6D0): calls HashMap_Index_PROLOGUE_4641E0 ("tag_passenger4", "tag_passenger4"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x54 of an object it holds (the level object for a notify); threads of BroLvl_gela_DukwPassenger4; in an SEH frame, its script strings released
void BroLvl_gela_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE_tag_passenger4(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005EE6D0 push 0xFFFFFFFF
    Push(c, 0x351FD3u);  // 005EE6D2 push 0x351FD3
    c.eax = R32(c.fs_base);  // 005EE6D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005EE6DD push eax
    W32(c.fs_base, c.esp);  // 005EE6DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 005EE6E5 sub esp, 0x40
    Push(c, c.esi);  // 005EE6E8 push esi
    Push(c, c.edi);  // 005EE6E9 push edi
    Push(c, 0x7F5BF8u);  // 005EE6EA push 0x7F5BF8
    c.ecx = c.esp + 0x10u;  // 005EE6EF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EE6F8);  // 005EE6F3 call 0x0011EB50
    Push(c, 0x7F5BF8u);  // 005EE6F8 push 0x7F5BF8
    c.ecx = c.esp + 0xCu;  // 005EE6FD lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, 0x0u);  // 005EE701 mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x0011EB50, 0x005EE70E);  // 005EE709 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005EE70E mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005EE714 lea eax, [esp+0x10]
    c.edi = 0x38F9FCFBu;  // 005EE718 mov edi, 0x38F9FCFB
    Push(c, c.eax);  // 005EE71D push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EE71E add ecx, 0x19C
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 005EE724 mov byte ptr [esp+0x54], 0x01
    W32(c.esp + 0x1Cu, c.edi);  // 005EE729 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, 0x8620611Cu);  // 005EE72D mov dword ptr [esp+0x14], 0x8620611C
    CallAt(c, 0x004641E0, 0x005EE73A);  // 005EE735 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 005EE73A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EE73E push ecx
    c.esi = c.eax;  // 005EE73F mov esi, eax
    c.edx = c.esp + 0x14u;  // 005EE741 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005EE745 push edx
    c.ecx = c.esi;  // 005EE746 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EE74D);  // 005EE748 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005EE74D mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005EE750 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005EE756 jnz 0x005EE777
        c.eax = c.esp + 0x18u;  // 005EE758 lea eax, [esp+0x18]
        Push(c, c.eax);  // 005EE75C push eax
        c.ecx = c.esp + 0x14u;  // 005EE75D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005EE761 push ecx
        c.ecx = c.esi;  // 005EE762 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005EE764 mov [esp+0x20], edi
        W32(c.esp + 0x24u, 0x0u);  // 005EE768 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x005EE775);  // 005EE770 call 0x004608A0
        c.eax = R32(c.eax);  // 005EE775 mov eax, [eax]
    }
    c.edi = R32(c.eax + 0xCu);  // 005EE777 mov edi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EE77A movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x58u);  // 005EE782 mov esi, [esp+0x58]
    c.edx = c.esp + 0xCu;  // 005EE786 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005EE78A push edx
    c.eax = c.esp + 0x1Cu;  // 005EE78B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005EE78F push eax
    Push(c, c.esi);  // 005EE790 push esi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005EE791 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005EE797 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005EE79D movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x005EE7A9);  // 005EE7A3 call [0x00922620]
    c.ecx = R32(c.esp + 0x24u);  // 005EE7A9 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 005EE7AD mov edx, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EE7B1 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x2Cu);  // 005EE7B9 mov eax, [esp+0x2C]
    W32(c.esp + 0x3Cu, c.ecx);  // 005EE7BD mov [esp+0x3C], ecx
    c.ecx = c.esp + 0x14u;  // 005EE7C1 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.edx);  // 005EE7C5 mov [esp+0x40], edx
    Push(c, c.ecx);  // 005EE7C9 push ecx
    c.edx = c.esp + 0x34u;  // 005EE7CA lea edx, [esp+0x34]
    Push(c, c.edx);  // 005EE7CE push edx
    Push(c, c.esi);  // 005EE7CF push esi
    W32(c.esp + 0x50u, c.eax);  // 005EE7D0 mov [esp+0x50], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005EE7D4 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005EE7DA movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005EE7E0 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x005EE7EC);  // 005EE7E6 call [0x0092261C]
    c.ecx = R32(c.esp + 0x40u);  // 005EE7EC mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 005EE7F0 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x3Cu);  // 005EE7F4 mov eax, [esp+0x3C]
    W32(c.esp + 0x58u, c.ecx);  // 005EE7F8 mov [esp+0x58], ecx
    Push(c, c.edi);  // 005EE7FC push edi
    W32(c.esp + 0x60u, c.edx);  // 005EE7FD mov [esp+0x60], edx
    c.ecx = c.esp + 0x4Cu;  // 005EE801 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005EE805 push ecx
    W32(c.esp + 0x5Cu, c.eax);  // 005EE806 mov [esp+0x5C], eax
    c.eax = R32(0x921EBCu);  // 005EE80A mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x840u);  // 005EE80F mov eax, [eax+0x840]
    c.edx = c.esp + 0x5Cu;  // 005EE815 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 005EE819 push edx
    Push(c, 0x54E3B2B6u);  // 005EE81A push 0x54E3B2B6
    Push(c, c.eax);  // 005EE81F push eax
    CallAt(c, R32(0x9224C0u), 0x005EE826);  // 005EE820 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005EE826 add esp, 0x2C
    c.ecx = c.esp + 0x8u;  // 005EE829 lea ecx, [esp+0x08]
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 005EE82D mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x005EE837);  // 005EE832 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005EE837 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 005EE83B mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005EE848);  // 005EE843 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005EE848 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005EE84D push eax
    Push(c, c.ecx);  // 005EE84E push ecx
    c.ecx = R32(0x921EBCu);  // 005EE84F mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x840u);  // 005EE855 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 005EE85B mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 005EE85D mov [esp+0x60], esp
    W32(c.eax, c.edx);  // 005EE861 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005EE868);  // 005EE863 call 0x0011E570
    Push(c, 0xCu);  // 005EE868 push 0x0C
    CallAt(c, R32(0x922928u), 0x005EE870);  // 005EE86A call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005EE870 add esp, 0x0C
    if (c.eax != 0) {  // 005EE875 jz 0x005EE889
        W32(c.eax, 0x7F5BA0u);  // 005EE877 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5EDAC0u);  // 005EE87D mov dword ptr [eax+0x04], 0x5EDAC0
        W32(c.eax + 0x8u, c.esi);  // 005EE884 mov [eax+0x08], esi
        goto loc_005EE88B;  // 005EE887 jmp 0x005EE88B
    }
    c.eax = 0u;  // 005EE889 xor eax, eax
loc_005EE88B:
    Push(c, 0x0u);  // 005EE88B push 0x00
    Push(c, c.eax);  // 005EE88D push eax
    Push(c, c.esi);  // 005EE88E push esi
    Push(c, 0x0u);  // 005EE88F push 0x00
    Push(c, 0x0u);  // 005EE891 push 0x00
    Push(c, 0x0u);  // 005EE893 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005EE89B);  // 005EE895 call [0x0092216C]
    c.ecx = R32(c.esp + 0x60u);  // 005EE89B mov ecx, [esp+0x60]
    c.esp = c.esp + 0x18u;  // 005EE89F add esp, 0x18
    c.edi = Pop(c);  // 005EE8A2 pop edi
    W32(c.fs_base, c.ecx);  // 005EE8A3 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005EE8AA pop esi
    c.esp = c.esp + 0x4Cu;  // 005EE8AB add esp, 0x4C
    return Ret(c);  // 005EE8AE ret
}

// BroLvl_gela_DroneDriver (005F02F0): calls the script interface's GScr_UseAnimTree ("gela_drone"), the script interface's GScr_ClearEntFlag4000000, HashMap_Index_PROLOGUE_464380 ("tag_driver", "tag_driver"), EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; in an SEH frame, its script strings released
void BroLvl_gela_DroneDriver(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005F02F0 push 0xFFFFFFFF
    Push(c, 0x352099u);  // 005F02F2 push 0x352099
    c.eax = R32(c.fs_base);  // 005F02F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F02FD push eax
    W32(c.fs_base, c.esp);  // 005F02FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 005F0305 sub esp, 0x40
    Push(c, c.ebx);  // 005F0308 push ebx
    Push(c, c.ebp);  // 005F0309 push ebp
    Push(c, c.esi);  // 005F030A push esi
    Push(c, c.edi);  // 005F030B push edi
    Push(c, 0x808BA8u);  // 005F030C push 0x808BA8
    c.ecx = c.esp + 0x14u;  // 005F0311 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F031A);  // 005F0315 call 0x0011EB50
    c.edi = R32(c.esp + 0x60u);  // 005F031A mov edi, [esp+0x60]
    c.eax = c.esp + 0x10u;  // 005F031E lea eax, [esp+0x10]
    Push(c, c.eax);  // 005F0322 push eax
    Push(c, c.edi);  // 005F0323 push edi
    W32(c.esp + 0x60u, 0x0u);  // 005F0324 mov dword ptr [esp+0x60], 0x00
    CallAt(c, R32(0x9225F0u), 0x005F0332);  // 005F032C call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005F0332 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005F0335 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005F0339 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F0346);  // 005F0341 call 0x0011D640
    Push(c, c.edi);  // 005F0346 push edi
    CallAt(c, R32(0x922A44u), 0x005F034D);  // 005F0347 call [0x00922A44]
    c.ebp = R32(c.esp + 0x68u);  // 005F034D mov ebp, [esp+0x68]
    c.esp = c.esp + 0x4u;  // 005F0351 add esp, 0x04
    W32(c.esp + 0x10u, 0x7CE15BDFu);  // 005F0354 mov dword ptr [esp+0x10], 0x7CE15BDF
    W32(c.esp + 0x18u, 0x716C1767u);  // 005F035C mov dword ptr [esp+0x18], 0x716C1767
    c.ebx = 0x1u;  // 005F0364 mov ebx, 0x01
    c.esp = c.esp;  // 005F0369 lea esp, [esp]
loc_005F0370:
    Push(c, 0x7F5C28u);  // 005F0370 push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 005F0375 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F037E);  // 005F0379 call 0x0011EB50
    Push(c, 0x7F5C28u);  // 005F037E push 0x7F5C28
    c.ecx = c.esp + 0x64u;  // 005F0383 lea ecx, [esp+0x64]
    W32(c.esp + 0x5Cu, c.ebx);  // 005F0387 mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x005F0390);  // 005F038B call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 005F0390 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005F0394 push ecx
    c.ecx = R32(0x921EBCu);  // 005F0395 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x1Cu;  // 005F039B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005F039F push edx
    c.ecx = c.ecx + 0x744u;  // 005F03A0 add ecx, 0x744
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 005F03A6 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x00464380, 0x005F03B0);  // 005F03AB call 0x00464380
    c.ecx = c.eax;  // 005F03B0 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005F03B7);  // 005F03B2 call 0x004612F0
    c.esi = c.eax;  // 005F03B7 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 005F03B9 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005F03BE jnbe 0x005F03CA
        Push(c, 0x4u);  // 005F03C0 push 0x04
        Push(c, c.ebx);  // 005F03C2 push ebx
        c.ecx = c.esi;  // 005F03C3 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005F03CA);  // 005F03C5 call 0x0045D480
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 005F03CA movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esi);  // 005F03D2 mov esi, [esi]
    c.esi = R32(c.esi);  // 005F03D4 mov esi, [esi]
    c.eax = c.esp + 0x14u;  // 005F03D6 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005F03DA push eax
    c.ecx = c.esp + 0x24u;  // 005F03DB lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005F03DF push ecx
    Push(c, c.ebp);  // 005F03E0 push ebp
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005F03E1 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005F03E7 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005F03ED movss [esp+0x34], xmm0
    CallAt(c, R32(0x922620u), 0x005F03F9);  // 005F03F3 call [0x00922620]
    c.edx = R32(c.esp + 0x2Cu);  // 005F03F9 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 005F03FD mov eax, [esp+0x30]
    LoadSS(c, 0, R32(0x922EB8u));  // 005F0401 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x34u);  // 005F0409 mov ecx, [esp+0x34]
    W32(c.esp + 0x44u, c.edx);  // 005F040D mov [esp+0x44], edx
    c.edx = c.esp + 0x6Cu;  // 005F0411 lea edx, [esp+0x6C]
    W32(c.esp + 0x48u, c.eax);  // 005F0415 mov [esp+0x48], eax
    Push(c, c.edx);  // 005F0419 push edx
    c.eax = c.esp + 0x3Cu;  // 005F041A lea eax, [esp+0x3C]
    Push(c, c.eax);  // 005F041E push eax
    Push(c, c.ebp);  // 005F041F push ebp
    W32(c.esp + 0x58u, c.ecx);  // 005F0420 mov [esp+0x58], ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F0424 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005F042A movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005F0430 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x005F043C);  // 005F0436 call [0x0092261C]
    c.ecx = R32(c.esp + 0x44u);  // 005F043C mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 005F0440 mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 005F0444 mov eax, [esp+0x4C]
    Push(c, c.esi);  // 005F0448 push esi
    W32(c.esp + 0x60u, c.ecx);  // 005F0449 mov [esp+0x60], ecx
    c.ecx = c.esp + 0x54u;  // 005F044D lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 005F0451 push ecx
    W32(c.esp + 0x68u, c.edx);  // 005F0452 mov [esp+0x68], edx
    c.edx = c.esp + 0x64u;  // 005F0456 lea edx, [esp+0x64]
    Push(c, c.edx);  // 005F045A push edx
    Push(c, 0x54E3B2B6u);  // 005F045B push 0x54E3B2B6
    Push(c, c.edi);  // 005F0460 push edi
    W32(c.esp + 0x78u, c.eax);  // 005F0461 mov [esp+0x78], eax
    CallAt(c, R32(0x9224C0u), 0x005F046B);  // 005F0465 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005F046B add esp, 0x2C
    c.ecx = c.esp + 0x60u;  // 005F046E lea ecx, [esp+0x60]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 005F0472 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x005F047B);  // 005F0476 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005F047B lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005F047F mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F048C);  // 005F0487 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005F048C mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005F0491 push eax
    Push(c, c.ecx);  // 005F0492 push ecx
    c.eax = c.esp;  // 005F0493 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005F0495 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 005F0499 mov [eax], edi
    CallAt(c, 0x0011E570, 0x005F04A0);  // 005F049B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005F04A0 add esp, 0x08
    goto loc_005F0370;  // 005F04A3 jmp 0x005F0370
}

// BroLvl_gela_DroneDriver_5F04B0 (005F04B0): calls the script interface's GScr_UseAnimTree ("gela_drone"), the script interface's GScr_ClearEntFlag4000000, HashMap_Index_PROLOGUE_464380 ("tag_gunner", "tag_gunner"), EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; in an SEH frame, its script strings released (the same code as BroLvl_gela_DroneDriver, 0x005F02F0, of GELA)
void BroLvl_gela_DroneDriver_5F04B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005F04B0 push 0xFFFFFFFF
    Push(c, 0x3520BBu);  // 005F04B2 push 0x3520BB
    c.eax = R32(c.fs_base);  // 005F04B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F04BD push eax
    W32(c.fs_base, c.esp);  // 005F04BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 005F04C5 sub esp, 0x40
    Push(c, c.ebx);  // 005F04C8 push ebx
    Push(c, c.ebp);  // 005F04C9 push ebp
    Push(c, c.esi);  // 005F04CA push esi
    Push(c, c.edi);  // 005F04CB push edi
    Push(c, 0x808BA8u);  // 005F04CC push 0x808BA8
    c.ecx = c.esp + 0x14u;  // 005F04D1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F04DA);  // 005F04D5 call 0x0011EB50
    c.edi = R32(c.esp + 0x60u);  // 005F04DA mov edi, [esp+0x60]
    c.eax = c.esp + 0x10u;  // 005F04DE lea eax, [esp+0x10]
    Push(c, c.eax);  // 005F04E2 push eax
    Push(c, c.edi);  // 005F04E3 push edi
    W32(c.esp + 0x60u, 0x0u);  // 005F04E4 mov dword ptr [esp+0x60], 0x00
    CallAt(c, R32(0x9225F0u), 0x005F04F2);  // 005F04EC call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005F04F2 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005F04F5 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005F04F9 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F0506);  // 005F0501 call 0x0011D640
    Push(c, c.edi);  // 005F0506 push edi
    CallAt(c, R32(0x922A44u), 0x005F050D);  // 005F0507 call [0x00922A44]
    c.ebp = R32(c.esp + 0x68u);  // 005F050D mov ebp, [esp+0x68]
    c.esp = c.esp + 0x4u;  // 005F0511 add esp, 0x04
    W32(c.esp + 0x10u, 0x7D7DA3DFu);  // 005F0514 mov dword ptr [esp+0x10], 0x7D7DA3DF
    W32(c.esp + 0x18u, 0x771FF767u);  // 005F051C mov dword ptr [esp+0x18], 0x771FF767
    c.ebx = 0x1u;  // 005F0524 mov ebx, 0x01
    c.esp = c.esp;  // 005F0529 lea esp, [esp]
loc_005F0530:
    Push(c, 0x7FA47Cu);  // 005F0530 push 0x7FA47C
    c.ecx = c.esp + 0x18u;  // 005F0535 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F053E);  // 005F0539 call 0x0011EB50
    Push(c, 0x7FA47Cu);  // 005F053E push 0x7FA47C
    c.ecx = c.esp + 0x64u;  // 005F0543 lea ecx, [esp+0x64]
    W32(c.esp + 0x5Cu, c.ebx);  // 005F0547 mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x005F0550);  // 005F054B call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 005F0550 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005F0554 push ecx
    c.ecx = R32(0x921EBCu);  // 005F0555 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x1Cu;  // 005F055B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005F055F push edx
    c.ecx = c.ecx + 0x744u;  // 005F0560 add ecx, 0x744
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 005F0566 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x00464380, 0x005F0570);  // 005F056B call 0x00464380
    c.ecx = c.eax;  // 005F0570 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005F0577);  // 005F0572 call 0x004612F0
    c.esi = c.eax;  // 005F0577 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 005F0579 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005F057E jnbe 0x005F058A
        Push(c, 0x4u);  // 005F0580 push 0x04
        Push(c, c.ebx);  // 005F0582 push ebx
        c.ecx = c.esi;  // 005F0583 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005F058A);  // 005F0585 call 0x0045D480
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 005F058A movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esi);  // 005F0592 mov esi, [esi]
    c.esi = R32(c.esi);  // 005F0594 mov esi, [esi]
    c.eax = c.esp + 0x14u;  // 005F0596 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005F059A push eax
    c.ecx = c.esp + 0x24u;  // 005F059B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005F059F push ecx
    Push(c, c.ebp);  // 005F05A0 push ebp
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005F05A1 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005F05A7 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005F05AD movss [esp+0x34], xmm0
    CallAt(c, R32(0x922620u), 0x005F05B9);  // 005F05B3 call [0x00922620]
    c.edx = R32(c.esp + 0x2Cu);  // 005F05B9 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 005F05BD mov eax, [esp+0x30]
    LoadSS(c, 0, R32(0x922EB8u));  // 005F05C1 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x34u);  // 005F05C9 mov ecx, [esp+0x34]
    W32(c.esp + 0x44u, c.edx);  // 005F05CD mov [esp+0x44], edx
    c.edx = c.esp + 0x6Cu;  // 005F05D1 lea edx, [esp+0x6C]
    W32(c.esp + 0x48u, c.eax);  // 005F05D5 mov [esp+0x48], eax
    Push(c, c.edx);  // 005F05D9 push edx
    c.eax = c.esp + 0x3Cu;  // 005F05DA lea eax, [esp+0x3C]
    Push(c, c.eax);  // 005F05DE push eax
    Push(c, c.ebp);  // 005F05DF push ebp
    W32(c.esp + 0x58u, c.ecx);  // 005F05E0 mov [esp+0x58], ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005F05E4 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005F05EA movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005F05F0 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x005F05FC);  // 005F05F6 call [0x0092261C]
    c.ecx = R32(c.esp + 0x44u);  // 005F05FC mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 005F0600 mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 005F0604 mov eax, [esp+0x4C]
    Push(c, c.esi);  // 005F0608 push esi
    W32(c.esp + 0x60u, c.ecx);  // 005F0609 mov [esp+0x60], ecx
    c.ecx = c.esp + 0x54u;  // 005F060D lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 005F0611 push ecx
    W32(c.esp + 0x68u, c.edx);  // 005F0612 mov [esp+0x68], edx
    c.edx = c.esp + 0x64u;  // 005F0616 lea edx, [esp+0x64]
    Push(c, c.edx);  // 005F061A push edx
    Push(c, 0x54E3B2B6u);  // 005F061B push 0x54E3B2B6
    Push(c, c.edi);  // 005F0620 push edi
    W32(c.esp + 0x78u, c.eax);  // 005F0621 mov [esp+0x78], eax
    CallAt(c, R32(0x9224C0u), 0x005F062B);  // 005F0625 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005F062B add esp, 0x2C
    c.ecx = c.esp + 0x60u;  // 005F062E lea ecx, [esp+0x60]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 005F0632 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x005F063B);  // 005F0636 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005F063B lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005F063F mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F064C);  // 005F0647 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005F064C mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005F0651 push eax
    Push(c, c.ecx);  // 005F0652 push ecx
    c.eax = c.esp;  // 005F0653 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005F0655 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 005F0659 mov [eax], edi
    CallAt(c, 0x0011E570, 0x005F0660);  // 005F065B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005F0660 add esp, 0x08
    goto loc_005F0530;  // 005F0663 jmp 0x005F0530
}

// BroLvl_gela_ScrWait_NotifyName_EndOn_goal (005F5BF0): calls ScrWait_NotifyName ("goal"), the script interface's Scr_EndOn, the script interface's ScrEnt_SetAnimname ("guy1"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitFrames, BroLvl_gela_Wait_5D09E0, Scr_WaitTill; in an SEH frame, its script strings released
void BroLvl_gela_ScrWait_NotifyName_EndOn_goal(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005F5BF0 push 0xFFFFFFFF
    Push(c, 0x352582u);  // 005F5BF2 push 0x352582
    c.eax = R32(c.fs_base);  // 005F5BF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F5BFD push eax
    W32(c.fs_base, c.esp);  // 005F5BFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005F5C05 sub esp, 0x10
    Push(c, c.ebx);  // 005F5C08 push ebx
    Push(c, c.ebp);  // 005F5C09 push ebp
    Push(c, c.esi);  // 005F5C0A push esi
    c.esi = R32(c.esp + 0x2Cu);  // 005F5C0B mov esi, [esp+0x2C]
    Push(c, c.edi);  // 005F5C0F push edi
    Push(c, 0x83AD18u);  // 005F5C10 push 0x83AD18
    Push(c, c.ecx);  // 005F5C15 push ecx
    c.eax = c.esp;  // 005F5C16 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005F5C18 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005F5C1C mov [eax], esi
    CallAt(c, 0x0011E750, 0x005F5C23);  // 005F5C1E call 0x0011E750
    Push(c, 0x6730AE8u);  // 005F5C23 push 0x6730AE8
    Push(c, c.esi);  // 005F5C28 push esi
    CallAt(c, R32(0x922188u), 0x005F5C2F);  // 005F5C29 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 005F5C2F add esp, 0x10
    Push(c, 0x80D41Cu);  // 005F5C32 push 0x80D41C
    c.ecx = c.esp + 0x34u;  // 005F5C37 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x005F5C40);  // 005F5C3B call 0x0011EB50
    Push(c, c.ecx);  // 005F5C40 push ecx
    c.eax = c.esp + 0x34u;  // 005F5C41 lea eax, [esp+0x34]
    c.ecx = c.esp;  // 005F5C45 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F5C47 mov [esp+0x14], esp
    c.ebp = 0u;  // 005F5C4B xor ebp, ebp
    Push(c, c.eax);  // 005F5C4D push eax
    W32(c.esp + 0x30u, c.ebp);  // 005F5C4E mov [esp+0x30], ebp
    CallAt(c, 0x0011D5E0, 0x005F5C57);  // 005F5C52 call 0x0011D5E0
    Push(c, c.esi);  // 005F5C57 push esi
    CallAt(c, R32(0x922C44u), 0x005F5C5E);  // 005F5C58 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005F5C5E add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 005F5C61 lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005F5C65 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F5C72);  // 005F5C6D call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 005F5C72 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005F5C76 push ecx
    c.ecx = R32(0x921EBCu);  // 005F5C77 mov ecx, [0x00921EBC]
    c.ebx = 0x3A0AA5u;  // 005F5C7D mov ebx, 0x3A0AA5
    c.ecx = c.ecx + 0x19Cu;  // 005F5C82 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 005F5C88 mov [esp+0x14], ebx
    W32(c.esp + 0x34u, 0x325B11u);  // 005F5C8C mov dword ptr [esp+0x34], 0x325B11
    CallAt(c, 0x004641E0, 0x005F5C99);  // 005F5C94 call 0x004641E0
    c.edi = c.eax;  // 005F5C99 mov edi, eax
    c.edx = c.esp + 0x10u;  // 005F5C9B lea edx, [esp+0x10]
    Push(c, c.edx);  // 005F5C9F push edx
    c.eax = c.esp + 0x34u;  // 005F5CA0 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005F5CA4 push eax
    c.ecx = c.edi;  // 005F5CA5 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x005F5CAC);  // 005F5CA7 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 005F5CAC mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x30u);  // 005F5CAF mov eax, [esp+0x30]
    if (c.eax == c.ecx) {  // 005F5CB5 jnz 0x005F5CD2
        c.ecx = c.esp + 0x10u;  // 005F5CB7 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 005F5CBB push ecx
        c.edx = c.esp + 0x1Cu;  // 005F5CBC lea edx, [esp+0x1C]
        Push(c, c.edx);  // 005F5CC0 push edx
        c.ecx = c.edi;  // 005F5CC1 mov ecx, edi
        W32(c.esp + 0x18u, c.ebx);  // 005F5CC3 mov [esp+0x18], ebx
        W32(c.esp + 0x1Cu, c.ebp);  // 005F5CC7 mov [esp+0x1C], ebp
        CallAt(c, 0x004608A0, 0x005F5CD0);  // 005F5CCB call 0x004608A0
        c.eax = R32(c.eax);  // 005F5CD0 mov eax, [eax]
    }
    c.ecx = R32(0x8C98E4u);  // 005F5CD2 mov ecx, [0x008C98E4]
    Push(c, 0x1u);  // 005F5CD8 push 0x01
    W32(c.eax + 0xCu, c.ecx);  // 005F5CDA mov [eax+0x0C], ecx
    CallAt(c, 0x0011E540, 0x005F5CE2);  // 005F5CDD call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005F5CE2 add esp, 0x04
loc_005F5CE5:
    c.eax = R32(0x921EBCu);  // 005F5CE5 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005F5CEC jz 0x005F5CF3
        c.eax = c.eax + 0x4u;  // 005F5CEE add eax, 0x04
        goto loc_005F5CF5;  // 005F5CF1 jmp 0x005F5CF5
    }
    c.eax = 0u;  // 005F5CF3 xor eax, eax
loc_005F5CF5:
    c.edi = R32(c.eax);  // 005F5CF5 mov edi, [eax]
    LoadSS(c, 0, R32(0x922EACu));  // 005F5CF7 movss xmm0, dword ptr [0x00922EAC]
    c.edx = 0u;  // 005F5CFF xor edx, edx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005F5D01 mov dl, byte ptr [0x00922ED0]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005F5D07 movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 005F5D0D mov eax, [esp+0x30]
    Push(c, c.edx);  // 005F5D11 push edx
    Push(c, c.eax);  // 005F5D12 push eax
    Push(c, c.ecx);  // 005F5D13 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 005F5D14 mov [esp+0x1C], esp
    c.eax = c.esp;  // 005F5D18 mov eax, esp
    Push(c, c.ebp);  // 005F5D1A push ebp
    Push(c, c.ecx);  // 005F5D1B push ecx
    c.ecx = c.esp;  // 005F5D1C mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005F5D1E mov [esp+0x24], esp
    Push(c, 0x0u);  // 005F5D22 push 0x00
    W32(c.eax, 0x0u);  // 005F5D24 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011D5D0, 0x005F5D2F);  // 005F5D2A call 0x0011D5D0
    Push(c, c.ebx);  // 005F5D2F push ebx
    Push(c, c.ecx);  // 005F5D30 push ecx
    c.eax = c.esp;  // 005F5D31 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005F5D33 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 005F5D37 push ecx
    W32(c.eax, c.esi);  // 005F5D38 mov [eax], esi
    c.eax = c.esp;  // 005F5D3A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005F5D3C mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 005F5D40 mov [eax], edi
    CallAt(c, 0x005D09E0, 0x005F5D47);  // 005F5D42 call 0x005D09E0
    c.esp = c.esp + 0x20u;  // 005F5D47 add esp, 0x20
    c.eax = 0x54E3B2B6u;  // 005F5D4A mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005F5D4F push eax
    Push(c, c.ecx);  // 005F5D50 push ecx
    c.eax = c.esp;  // 005F5D51 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005F5D53 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005F5D57 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005F5D5E);  // 005F5D59 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005F5D5E add esp, 0x08
    goto loc_005F5CE5;  // 005F5D61 jmp 0x005F5CE5
}

// BroLvl_gela_StartThread_ent_str_str_i_str_str_PROLOGUE_ScrIface_Alloc_sometimes_5F86A0 (005F86A0): calls Scr_StartThread_ent_str_str_i_str_str_PROLOGUE ("sometimes", "event6_bunker_axis"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, Scr_Wait, Scr_StartThread_ent_str_PROLOGUE ("event6_bunker_axis"), the script interface's GScr_GetEntArray ("event6_bunker_axis_stopper"), BroScr_GetFriendlyChainTriggers ("friendly_chain"); sets to 1 the byte +0x4C of an object it holds (the level object for a notify); threads of BroScr_SpawnerGroupManagerCall_3, BroLvl_gela_Event6BunkerAxis, BroScr_StopManagerEntsByName_3; in an SEH frame, its script strings released
void BroLvl_gela_StartThread_ent_str_str_i_str_str_PROLOGUE_ScrIface_Alloc_sometimes_5F86A0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005F86A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005F86A6 push 0xFFFFFFFF
    Push(c, 0x3527EBu);  // 005F86A8 push 0x3527EB
    Push(c, c.eax);  // 005F86AD push eax
    c.eax = R32(0x921EBCu);  // 005F86AE mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005F86B3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005F86BA sub esp, 0x10
    ua = c.eax;
    Push(c, c.esi);  // 005F86BF push esi
    Push(c, c.edi);  // 005F86C0 push edi
    if (ua != 0) {  // 005F86C1 jz 0x005F86C8
        c.edi = c.eax + 0x4u;  // 005F86C3 lea edi, [eax+0x04]
        goto loc_005F86CA;  // 005F86C6 jmp 0x005F86CA
    }
    c.edi = 0u;  // 005F86C8 xor edi, edi
loc_005F86CA:
    Push(c, 0x7F5CD0u);  // 005F86CA push 0x7F5CD0
    c.ecx = c.esp + 0x14u;  // 005F86CF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F86D8);  // 005F86D3 call 0x0011EB50
    c.esi = c.eax;  // 005F86D8 mov esi, eax
    Push(c, 0x80D270u);  // 005F86DA push 0x80D270
    c.ecx = c.esp + 0x10u;  // 005F86DF lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0x0u);  // 005F86E3 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x005F86F0);  // 005F86EB call 0x0011EB50
    Push(c, c.esi);  // 005F86F0 push esi
    Push(c, 0x922E90u);  // 005F86F1 push 0x922E90
    Push(c, 0x922EBCu);  // 005F86F6 push 0x922EBC
    Push(c, 0x922E90u);  // 005F86FB push 0x922E90
    Push(c, c.eax);  // 005F8700 push eax
    Push(c, c.ecx);  // 005F8701 push ecx
    c.ecx = R32(c.edi);  // 005F8702 mov ecx, [edi]
    c.eax = c.esp;  // 005F8704 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005F8706 mov [esp+0x2C], esp
    Push(c, 0x159530u);  // 005F870A push 0x159530
    Push(c, 0x0u);  // 005F870F push 0x00
    Push(c, 0x0u);  // 005F8711 push 0x00
    Push(c, 0x0u);  // 005F8713 push 0x00
    Push(c, 0x0u);  // 005F8715 push 0x00
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005F8717 mov byte ptr [esp+0x4C], 0x01
    W32(c.eax, c.ecx);  // 005F871C mov [eax], ecx
    CallAt(c, 0x0045AF50, 0x005F8723);  // 005F871E call 0x0045AF50
    c.esp = c.esp + 0x2Cu;  // 005F8723 add esp, 0x2C
    c.ecx = c.esp + 0xCu;  // 005F8726 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 005F872A mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x005F8734);  // 005F872F call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 005F8734 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 005F8737 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 005F873B mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005F8744);  // 005F873F call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005F8744 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005F874B jz 0x005F8752
        c.eax = c.eax + 0x4u;  // 005F874D add eax, 0x04
        goto loc_005F8754;  // 005F8750 jmp 0x005F8754
    }
    c.eax = 0u;  // 005F8752 xor eax, eax
loc_005F8754:
    c.esi = R32(c.eax);  // 005F8754 mov esi, [eax]
    Push(c, 0xCu);  // 005F8756 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F875E);  // 005F8758 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F875E add esp, 0x04
    if (c.eax != 0) {  // 005F8763 jz 0x005F8777
        W32(c.eax, 0x7F5BA0u);  // 005F8765 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F3800u);  // 005F876B mov dword ptr [eax+0x04], 0x5F3800
        W32(c.eax + 0x8u, c.esi);  // 005F8772 mov [eax+0x08], esi
        goto loc_005F8779;  // 005F8775 jmp 0x005F8779
    }
    c.eax = 0u;  // 005F8777 xor eax, eax
loc_005F8779:
    Push(c, 0x0u);  // 005F8779 push 0x00
    Push(c, c.eax);  // 005F877B push eax
    Push(c, c.esi);  // 005F877C push esi
    Push(c, 0x0u);  // 005F877D push 0x00
    Push(c, 0x0u);  // 005F877F push 0x00
    Push(c, 0x0u);  // 005F8781 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F8789);  // 005F8783 call [0x0092216C]
    Push(c, 0x411E6666u);  // 005F8789 push 0x411E6666
    CallAt(c, R32(0x922230u), 0x005F8794);  // 005F878E call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83F09Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005F8794 fadd [0x0083F09C]
    c.esp = c.esp + 0x18u;  // 005F879A add esp, 0x18
    FstpF(c, c.esp);  // 005F879D fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005F87A5);  // 005F87A0 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005F87A5 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F87AA add esp, 0x04
    if (c.eax != 0) {  // 005F87AF jz 0x005F87B6
        c.esi = c.eax + 0x4u;  // 005F87B1 lea esi, [eax+0x04]
        goto loc_005F87B8;  // 005F87B4 jmp 0x005F87B8
    }
    c.esi = 0u;  // 005F87B6 xor esi, esi
loc_005F87B8:
    Push(c, 0x80D270u);  // 005F87B8 push 0x80D270
    c.ecx = c.esp + 0x14u;  // 005F87BD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F87C6);  // 005F87C1 call 0x0011EB50
    c.edx = R32(c.esi);  // 005F87C6 mov edx, [esi]
    Push(c, c.eax);  // 005F87C8 push eax
    Push(c, c.ecx);  // 005F87C9 push ecx
    c.eax = c.esp;  // 005F87CA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005F87CC mov [esp+0x1C], esp
    Push(c, 0x13C0D0u);  // 005F87D0 push 0x13C0D0
    Push(c, 0x0u);  // 005F87D5 push 0x00
    Push(c, 0x0u);  // 005F87D7 push 0x00
    Push(c, 0x0u);  // 005F87D9 push 0x00
    Push(c, 0x0u);  // 005F87DB push 0x00
    W32(c.esp + 0x3Cu, 0x2u);  // 005F87DD mov dword ptr [esp+0x3C], 0x02
    W32(c.eax, c.edx);  // 005F87E5 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x005F87EC);  // 005F87E7 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005F87EC add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 005F87EF lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 005F87F3 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005F87FC);  // 005F87F7 call 0x0011D640
    Push(c, 0x80D284u);  // 005F87FC push 0x80D284
    c.ecx = c.esp + 0xCu;  // 005F8801 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005F880A);  // 005F8805 call 0x0011EB50
    Push(c, 0x0u);  // 005F880A push 0x00
    Push(c, 0x0u);  // 005F880C push 0x00
    Push(c, 0x0u);  // 005F880E push 0x00
    c.eax = c.esp + 0x14u;  // 005F8810 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005F8814 push 0xD786B4C
    Push(c, c.eax);  // 005F8819 push eax
    W32(c.esp + 0x34u, 0x3u);  // 005F881A mov dword ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221C4u), 0x005F8828);  // 005F8822 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005F8828 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005F882B lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.edi);  // 005F882F mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005F8838);  // 005F8833 call 0x0011D640
    Push(c, c.ecx);  // 005F8838 push ecx
    c.ecx = c.esp;  // 005F8839 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005F883B mov [esp+0x18], esp
    Push(c, 0x80D260u);  // 005F883F push 0x80D260
    CallAt(c, 0x0011EB50, 0x005F8849);  // 005F8844 call 0x0011EB50
    CallAt(c, 0x001A7A00, 0x005F884E);  // 005F8849 call 0x001A7A00
    c.ecx = R32(c.esp + 0x1Cu);  // 005F884E mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 005F8852 add esp, 0x04
    c.edi = Pop(c);  // 005F8855 pop edi
    W32(c.fs_base, c.ecx);  // 005F8856 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005F885D pop esi
    c.esp = c.esp + 0x1Cu;  // 005F885E add esp, 0x1C
    return Ret(c);  // 005F8861 ret
}

// BroLvl_gela_StartThread_ent_str_str_i_str_str_PROLOGUE_ScrIface_Alloc_sometimes (005F9190): calls Scr_StartThread_ent_str_str_i_str_str_PROLOGUE ("sometimes", "trig_evnt08_encounterB_guys"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, Scr_Wait, BroLvl_gela_WaitTillLoop_5B80A0, Scr_StartThread_ent_str_PROLOGUE ("trig_evnt08_encounterB_guys"); sets to 1 the byte +0x4C of an object it holds (the level object for a notify); threads of BroScr_SpawnerGroupManagerCall_3, BroLvl_gela_Event8EncounterB, BroScr_StopManagerEntsByName_3; in an SEH frame, its script strings released
void BroLvl_gela_StartThread_ent_str_str_i_str_str_PROLOGUE_ScrIface_Alloc_sometimes(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005F9190 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005F9196 push 0xFFFFFFFF
    Push(c, 0x352881u);  // 005F9198 push 0x352881
    Push(c, c.eax);  // 005F919D push eax
    c.eax = R32(0x921EBCu);  // 005F919E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005F91A3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005F91AA sub esp, 0x10
    ua = c.eax;
    Push(c, c.esi);  // 005F91AF push esi
    Push(c, c.edi);  // 005F91B0 push edi
    if (ua != 0) {  // 005F91B1 jz 0x005F91B8
        c.edi = c.eax + 0x4u;  // 005F91B3 lea edi, [eax+0x04]
        goto loc_005F91BA;  // 005F91B6 jmp 0x005F91BA
    }
    c.edi = 0u;  // 005F91B8 xor edi, edi
loc_005F91BA:
    Push(c, 0x7F5CD0u);  // 005F91BA push 0x7F5CD0
    c.ecx = c.esp + 0x10u;  // 005F91BF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005F91C8);  // 005F91C3 call 0x0011EB50
    c.esi = c.eax;  // 005F91C8 mov esi, eax
    Push(c, 0x80D2DCu);  // 005F91CA push 0x80D2DC
    c.ecx = c.esp + 0xCu;  // 005F91CF lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0x0u);  // 005F91D3 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x005F91E0);  // 005F91DB call 0x0011EB50
    Push(c, c.esi);  // 005F91E0 push esi
    Push(c, 0x922E90u);  // 005F91E1 push 0x922E90
    Push(c, 0x922EBCu);  // 005F91E6 push 0x922EBC
    Push(c, 0x922E90u);  // 005F91EB push 0x922E90
    Push(c, c.eax);  // 005F91F0 push eax
    Push(c, c.ecx);  // 005F91F1 push ecx
    c.ecx = R32(c.edi);  // 005F91F2 mov ecx, [edi]
    c.eax = c.esp;  // 005F91F4 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005F91F6 mov [esp+0x2C], esp
    Push(c, 0x159530u);  // 005F91FA push 0x159530
    Push(c, 0x0u);  // 005F91FF push 0x00
    Push(c, 0x0u);  // 005F9201 push 0x00
    Push(c, 0x0u);  // 005F9203 push 0x00
    Push(c, 0x0u);  // 005F9205 push 0x00
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005F9207 mov byte ptr [esp+0x4C], 0x01
    W32(c.eax, c.ecx);  // 005F920C mov [eax], ecx
    CallAt(c, 0x0045AF50, 0x005F9213);  // 005F920E call 0x0045AF50
    c.esp = c.esp + 0x2Cu;  // 005F9213 add esp, 0x2C
    c.ecx = c.esp + 0x8u;  // 005F9216 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 005F921A mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x005F9224);  // 005F921F call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 005F9224 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0xCu;  // 005F9227 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.edi);  // 005F922B mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005F9234);  // 005F922F call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005F9234 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005F923B jz 0x005F9242
        c.eax = c.eax + 0x4u;  // 005F923D add eax, 0x04
        goto loc_005F9244;  // 005F9240 jmp 0x005F9244
    }
    c.eax = 0u;  // 005F9242 xor eax, eax
loc_005F9244:
    c.esi = R32(c.eax);  // 005F9244 mov esi, [eax]
    Push(c, 0xCu);  // 005F9246 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F924E);  // 005F9248 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F924E add esp, 0x04
    if (c.eax != 0) {  // 005F9253 jz 0x005F9267
        W32(c.eax, 0x7F5BA0u);  // 005F9255 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F4300u);  // 005F925B mov dword ptr [eax+0x04], 0x5F4300
        W32(c.eax + 0x8u, c.esi);  // 005F9262 mov [eax+0x08], esi
        goto loc_005F9269;  // 005F9265 jmp 0x005F9269
    }
    c.eax = 0u;  // 005F9267 xor eax, eax
loc_005F9269:
    Push(c, 0x0u);  // 005F9269 push 0x00
    Push(c, c.eax);  // 005F926B push eax
    Push(c, c.esi);  // 005F926C push esi
    Push(c, 0x0u);  // 005F926D push 0x00
    Push(c, 0x0u);  // 005F926F push 0x00
    Push(c, 0x0u);  // 005F9271 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F9279);  // 005F9273 call [0x0092216C]
    Push(c, 0x40BCCCCDu);  // 005F9279 push 0x40BCCCCD
    CallAt(c, R32(0x922230u), 0x005F9284);  // 005F927E call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83F294u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005F9284 fadd [0x0083F294]
    c.esp = c.esp + 0x18u;  // 005F928A add esp, 0x18
    FstpF(c, c.esp);  // 005F928D fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005F9295);  // 005F9290 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005F9295 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F929A add esp, 0x04
    if (c.eax != 0) {  // 005F929F jz 0x005F92A6
        c.ecx = c.eax + 0x4u;  // 005F92A1 lea ecx, [eax+0x04]
        goto loc_005F92A8;  // 005F92A4 jmp 0x005F92A8
    }
    c.ecx = 0u;  // 005F92A6 xor ecx, ecx
loc_005F92A8:
    Push(c, c.ecx);  // 005F92A8 push ecx
    c.eax = c.esp;  // 005F92A9 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005F92AB mov [esp+0x18], esp
    W32(c.eax, 0x4u);  // 005F92AF mov dword ptr [eax], 0x04
    c.edx = R32(c.ecx);  // 005F92B5 mov edx, [ecx]
    Push(c, c.ecx);  // 005F92B7 push ecx
    c.eax = c.esp;  // 005F92B8 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005F92BA mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005F92BE mov [eax], edx
    CallAt(c, 0x005B80A0, 0x005F92C5);  // 005F92C0 call 0x005B80A0
    c.eax = R32(0x921EBCu);  // 005F92C5 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005F92CA add esp, 0x08
    if (c.eax != 0) {  // 005F92CF jz 0x005F92D6
        c.esi = c.eax + 0x4u;  // 005F92D1 lea esi, [eax+0x04]
        goto loc_005F92D8;  // 005F92D4 jmp 0x005F92D8
    }
    c.esi = 0u;  // 005F92D6 xor esi, esi
loc_005F92D8:
    Push(c, 0x80D2DCu);  // 005F92D8 push 0x80D2DC
    c.ecx = c.esp + 0x14u;  // 005F92DD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F92E6);  // 005F92E1 call 0x0011EB50
    Push(c, c.eax);  // 005F92E6 push eax
    Push(c, c.ecx);  // 005F92E7 push ecx
    c.ecx = R32(c.esi);  // 005F92E8 mov ecx, [esi]
    c.eax = c.esp;  // 005F92EA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005F92EC mov [esp+0x1C], esp
    Push(c, 0x13C0D0u);  // 005F92F0 push 0x13C0D0
    Push(c, 0x0u);  // 005F92F5 push 0x00
    Push(c, 0x0u);  // 005F92F7 push 0x00
    Push(c, 0x0u);  // 005F92F9 push 0x00
    Push(c, 0x0u);  // 005F92FB push 0x00
    W32(c.esp + 0x3Cu, 0x2u);  // 005F92FD mov dword ptr [esp+0x3C], 0x02
    W32(c.eax, c.ecx);  // 005F9305 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x005F930C);  // 005F9307 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005F930C add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 005F930F lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 005F9313 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005F931C);  // 005F9317 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 005F931C mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 005F9320 pop edi
    W32(c.fs_base, c.ecx);  // 005F9321 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005F9328 pop esi
    c.esp = c.esp + 0x1Cu;  // 005F9329 add esp, 0x1C
    return Ret(c);  // 005F932C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005BA480) { decomp::BroLvl_gela_Event11ArmorLines_2(ctx); }
DECOMP_FUNC(005BAC90) { decomp::BroLvl_gela_Event11BazookaSpot(ctx); }
DECOMP_FUNC(005BB600) { decomp::BroLvl_gela_EndOn_QueueNotify_script_origin_5BB600(ctx); }
DECOMP_FUNC(005C12D0) { decomp::BroLvl_gela_EndOn_Wait_BAN_BLO_HAW_Icouldusea(ctx); }
DECOMP_FUNC(005C4120) { decomp::BroLvl_gela_Event8TunnelTank(ctx); }
DECOMP_FUNC(005C76D0) { decomp::BroLvl_gela_WaitTill_GetEntArray_pos_objective(ctx); }
DECOMP_FUNC(005C7F20) { decomp::BroLvl_gela_DynArray_Resize_GetOrigin(ctx); }
DECOMP_FUNC(005C8090) { decomp::BroLvl_gela_WaitTill_ClearAnim_ent_event03_mortar_pit_shoot(ctx); }
DECOMP_FUNC(005C81F0) { decomp::BroLvl_gela_WaitTill_ClearAnim_ent_event03_mortar_pit_shoot_5C81F0(ctx); }
DECOMP_FUNC(005C8B00) { decomp::BroLvl_gela_C47Mini(ctx); }
DECOMP_FUNC(005C9C00) { decomp::BroLvl_gela_Event1Flak(ctx); }
DECOMP_FUNC(005CCCD0) { decomp::BroLvl_gela_Event2DronesRunning(ctx); }
DECOMP_FUNC(005CEB56) { decomp::BroLvl_gela_FindZone_GameApi_SetFloat34AndBump_gela_dyn_vehicles2(ctx); }
DECOMP_FUNC(005D8DB0) { decomp::BroLvl_gela_Event2Kcheck240(ctx); }
DECOMP_FUNC(005D99C0) { decomp::BroLvl_gela_Event3TrenchAPosCheck(ctx); }
DECOMP_FUNC(005DF490) { decomp::BroLvl_gela_Event3PillboxAExit(ctx); }
DECOMP_FUNC(005ECD20) { decomp::BroLvl_gela_DukwDriver(ctx); }
DECOMP_FUNC(005ECF30) { decomp::BroLvl_gela_DukwDriver_5ECF30(ctx); }
DECOMP_FUNC(005ED310) { decomp::BroLvl_gela_DukwDriver_5ED310(ctx); }
DECOMP_FUNC(005ED520) { decomp::BroLvl_gela_DukwPassenger1(ctx); }
DECOMP_FUNC(005ED8E0) { decomp::BroLvl_gela_DukwPassenger3(ctx); }
DECOMP_FUNC(005EDCA0) { decomp::BroLvl_gela_DukwDriver_2(ctx); }
DECOMP_FUNC(005EE310) { decomp::BroLvl_gela_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE_tag_passenger2(ctx); }
DECOMP_FUNC(005EE6D0) { decomp::BroLvl_gela_HashMap_Index_PROLOGUE_4641E0_HashMap_Find_PROLOGUE_tag_passenger4(ctx); }
DECOMP_FUNC(005F02F0) { decomp::BroLvl_gela_DroneDriver(ctx); }
DECOMP_FUNC(005F04B0) { decomp::BroLvl_gela_DroneDriver_5F04B0(ctx); }
DECOMP_FUNC(005F5BF0) { decomp::BroLvl_gela_ScrWait_NotifyName_EndOn_goal(ctx); }
DECOMP_FUNC(005F86A0) { decomp::BroLvl_gela_StartThread_ent_str_str_i_str_str_PROLOGUE_ScrIface_Alloc_sometimes_5F86A0(ctx); }
DECOMP_FUNC(005F9190) { decomp::BroLvl_gela_StartThread_ent_str_str_i_str_str_PROLOGUE_ScrIface_Alloc_sometimes(ctx); }
