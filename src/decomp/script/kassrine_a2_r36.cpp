// script / KASSRINE mission section, agent 2 round 36: kassrine level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_kassrine_Wait_GetEntArray_trigger_of_nothing (00531400): calls Scr_Wait, the script interface's GScr_GetEntArray ("trigger_of_nothing"), BroScr_TriggerOff, Scr_Wait (2 times), BroScr_TriggerOff, Scr_Wait, BroScr_TriggerOn; in an SEH frame, its script strings released
void BroLvl_kassrine_Wait_GetEntArray_trigger_of_nothing(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00531400 push 0xFFFFFFFF
    Push(c, 0x3496F8u);  // 00531402 push 0x3496F8
    c.eax = R32(c.fs_base);  // 00531407 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053140D push eax
    W32(c.fs_base, c.esp);  // 0053140E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00531415 sub esp, 0x08
    Push(c, c.esi);  // 00531418 push esi
    Push(c, 0x3F800000u);  // 00531419 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00531423);  // 0053141E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00531423 add esp, 0x04
    Push(c, 0x802358u);  // 00531426 push 0x802358
    c.ecx = c.esp + 0x8u;  // 0053142B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00531434);  // 0053142F call 0x0011EB50
    Push(c, 0x0u);  // 00531434 push 0x00
    Push(c, 0x0u);  // 00531436 push 0x00
    Push(c, 0x0u);  // 00531438 push 0x00
    c.eax = c.esp + 0x10u;  // 0053143A lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0053143E push 0xD786B4C
    Push(c, c.eax);  // 00531443 push eax
    W32(c.esp + 0x28u, 0x0u);  // 00531444 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x00531452);  // 0053144C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00531452 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00531455 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00531459 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0053145B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00531468);  // 00531463 call 0x0011D640
    Push(c, c.ecx);  // 00531468 push ecx
    c.eax = c.esp;  // 00531469 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0053146B mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 0053146F mov [eax], esi
    CallAt(c, 0x0019B830, 0x00531476);  // 00531471 call 0x0019B830
    c.eax = R32(0x921E04u);  // 00531476 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x938u)));  // 0053147B mov cl, byte ptr [eax+0x938]
    c.esp = c.esp + 0x4u;  // 00531481 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_005314AC;  // 00531486 jnz 0x005314AC
    goto loc_00531490;  // 00531488 jmp 0x00531490
loc_00531490:
    Push(c, 0x3F800000u);  // 00531490 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0053149A);  // 00531495 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0053149A mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x938u)));  // 0053149F mov cl, byte ptr [eax+0x938]
    c.esp = c.esp + 0x4u;  // 005314A5 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00531490;  // 005314AA jz 0x00531490
loc_005314AC:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x9A4u)));  // 005314AC mov cl, byte ptr [eax+0x9A4]
    ua = (c.ecx & 0xFF);
    c.esi = R32(c.esp + 0x1Cu);  // 005314B4 mov esi, [esp+0x1C]
    if (ua != 0) goto loc_00531500;  // 005314B8 jnz 0x00531500
    Push(c, 0x3F800000u);  // 005314BA push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005314C4);  // 005314BF call 0x0011E4F0
    c.eax = c.esp;  // 005314C4 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005314C6 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 005314CA mov [eax], esi
    CallAt(c, 0x0019B830, 0x005314D1);  // 005314CC call 0x0019B830
    c.eax = R32(0x921E04u);  // 005314D1 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x9A4u)));  // 005314D6 mov cl, byte ptr [eax+0x9A4]
    c.esp = c.esp + 0x4u;  // 005314DC add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_00531500;  // 005314E1 jnz 0x00531500
loc_005314E3:
    Push(c, 0x3F800000u);  // 005314E3 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005314ED);  // 005314E8 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 005314ED mov ecx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x9A4u)));  // 005314F3 mov al, byte ptr [ecx+0x9A4]
    c.esp = c.esp + 0x4u;  // 005314F9 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_005314E3;  // 005314FE jz 0x005314E3
loc_00531500:
    Push(c, c.ecx);  // 00531500 push ecx
    c.eax = c.esp;  // 00531501 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00531503 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00531507 mov [eax], esi
    CallAt(c, 0x0019B940, 0x0053150E);  // 00531509 call 0x0019B940
    c.ecx = R32(c.esp + 0x10u);  // 0053150E mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00531512 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 00531515 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0053151C pop esi
    c.esp = c.esp + 0x14u;  // 0053151D add esp, 0x14
    return Ret(c);  // 00531520 ret
}

// BroLvl_kassrine_WaitTill_DetachEx_tag_weapon_right (00532840): calls Scr_WaitTill, the script interface's GScr_DetachEx ("tag_weapon_right", "p_mil_med_crate"), Scr_WaitTill, the script interface's GScr_Attach ("tag_weapon_right", "p_mil_med_crate"); sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kassrine_WaitTill_DetachEx_tag_weapon_right(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00532840 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00532846 push 0xFFFFFFFF
    Push(c, 0x34982Au);  // 00532848 push 0x34982A
    Push(c, c.eax);  // 0053284D push eax
    W32(c.fs_base, c.esp);  // 0053284E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00532855 sub esp, 0x10
    Push(c, c.ebx);  // 00532858 push ebx
    Push(c, c.ebp);  // 00532859 push ebp
    Push(c, c.esi);  // 0053285A push esi
    c.esi = R32(c.esp + 0x2Cu);  // 0053285B mov esi, [esp+0x2C]
    Push(c, c.edi);  // 0053285F push edi
    c.ebp = 0xC57B8808u;  // 00532860 mov ebp, 0xC57B8808
    c.edi = c.edi | 0xFFFFFFFFu;  // 00532865 or edi, 0xFFFFFFFF
    c.ebx = 0x2u;  // 00532868 mov ebx, 0x02
    c.ecx = c.ecx;  // 0053286D lea ecx, [ecx]
loc_00532870:
    Push(c, c.ebp);  // 00532870 push ebp
    Push(c, c.ecx);  // 00532871 push ecx
    c.eax = c.esp;  // 00532872 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00532874 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00532878 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0053287F);  // 0053287A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0053287F add esp, 0x08
    Push(c, 0x831E14u);  // 00532882 push 0x831E14
    c.ecx = c.esp + 0x14u;  // 00532887 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00532890);  // 0053288B call 0x0011EB50
    Push(c, 0x802484u);  // 00532890 push 0x802484
    c.ecx = c.esp + 0x34u;  // 00532895 lea ecx, [esp+0x34]
    W32(c.esp + 0x2Cu, 0x0u);  // 00532899 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011EB50, 0x005328A6);  // 005328A1 call 0x0011EB50
    Push(c, 0x0u);  // 005328A6 push 0x00
    c.eax = c.esp + 0x14u;  // 005328A8 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005328AC push eax
    c.ecx = c.esp + 0x38u;  // 005328AD lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005328B1 push ecx
    Push(c, c.esi);  // 005328B2 push esi
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005328B3 mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9224D0u), 0x005328BE);  // 005328B8 call [0x009224D0]
    c.esp = c.esp + 0x10u;  // 005328BE add esp, 0x10
    c.ecx = c.esp + 0x30u;  // 005328C1 lea ecx, [esp+0x30]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 005328C5 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x005328CF);  // 005328CA call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005328CF lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 005328D3 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x005328DC);  // 005328D7 call 0x0011D640
    c.eax = 0xCE6B8808u;  // 005328DC mov eax, 0xCE6B8808
    Push(c, c.eax);  // 005328E1 push eax
    Push(c, c.ecx);  // 005328E2 push ecx
    c.eax = c.esp;  // 005328E3 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005328E5 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 005328E9 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005328F0);  // 005328EB call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005328F0 add esp, 0x08
    Push(c, 0x831E14u);  // 005328F3 push 0x831E14
    c.ecx = c.esp + 0x1Cu;  // 005328F8 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00532901);  // 005328FC call 0x0011EB50
    Push(c, 0x802484u);  // 00532901 push 0x802484
    c.ecx = c.esp + 0x18u;  // 00532906 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0053290A mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x00532913);  // 0053290E call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 00532913 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00532917 push edx
    c.eax = c.esp + 0x18u;  // 00532918 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0053291C push eax
    Push(c, c.esi);  // 0053291D push esi
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 0053291E mov byte ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9224D8u), 0x00532929);  // 00532923 call [0x009224D8]
    c.esp = c.esp + 0xCu;  // 00532929 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 0053292C lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00532930 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00532939);  // 00532934 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00532939 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edi);  // 0053293D mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x00532946);  // 00532941 call 0x0011D640
    goto loc_00532870;  // 00532946 jmp 0x00532870
}

// BroLvl_kasserine_RealMusic (005335F0): calls Scr_HashName ("real_music"), the script interface's GScr_MusicStop, the script interface's Sound_SetFadeTarget, Scr_Wait, the script interface's GScr_MusicPlay, Scr_Wait, the script interface's GScr_MusicStop, the script interface's GScr_MusicPlay ("BG_Kasserine_Ext"), Scr_Wait, the script interface's Scr_PlayAmbient ("BG_Kasserine_Int"); sets to 1 the byte +0x10 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_RealMusic(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005335F0 push 0xFFFFFFFF
    Push(c, 0x3498E6u);  // 005335F2 push 0x3498E6
    c.eax = R32(c.fs_base);  // 005335F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005335FD push eax
    W32(c.fs_base, c.esp);  // 005335FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00533605 push ecx
    c.eax = R32(0x921E04u);  // 00533606 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x868u);  // 0053360B mov ecx, [eax+0x868]
    c.edx = c.esp;  // 00533611 lea edx, [esp]
    Push(c, 0x8025A0u);  // 00533614 push 0x8025A0
    Push(c, c.edx);  // 00533619 push edx
    W32(c.esp + 0x14u, 0x0u);  // 0053361A mov dword ptr [esp+0x14], 0x00
    W32(c.eax + 0x914u, c.ecx);  // 00533622 mov [eax+0x914], ecx
    CallAt(c, 0x0011D890, 0x0053362D);  // 00533628 call 0x0011D890
    c.eax = R32(c.eax);  // 0053362D mov eax, [eax]
    c.ecx = R32(0x921E04u);  // 0053362F mov ecx, [0x00921E04]
    Push(c, 0x0u);  // 00533635 push 0x00
    W32(c.ecx + 0x868u, c.eax);  // 00533637 mov [ecx+0x868], eax
    CallAt(c, R32(0x92230Cu), 0x00533643);  // 0053363D call [0x0092230C]
    Push(c, 0x3F800000u);  // 00533643 push 0x3F800000
    CallAt(c, R32(0x922314u), 0x0053364E);  // 00533648 call [0x00922314]
    Push(c, 0x3DCCCCCDu);  // 0053364E push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00533658);  // 00533653 call 0x0011E4F0
    c.edx = c.esp + 0x2Cu;  // 00533658 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0053365C push edx
    CallAt(c, R32(0x922308u), 0x00533663);  // 0053365D call [0x00922308]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x34u)));  // 00533663 cvtsi2ss xmm0, [esp+0x34]
    c.esp = c.esp + 0x14u;  // 00533669 add esp, 0x14
    W32(c.esp, c.xmm[0].u[0]);  // 0053366C movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x00533676);  // 00533671 call 0x0011E4F0
    Push(c, 0x0u);  // 00533676 push 0x00
    CallAt(c, R32(0x92230Cu), 0x0053367E);  // 00533678 call [0x0092230C]
    c.eax = R32(0x921E04u);  // 0053367E mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x914u);  // 00533683 mov ecx, [eax+0x914]
    c.esp = c.esp + 0x8u;  // 00533689 add esp, 0x08
    W32(c.eax + 0x868u, c.ecx);  // 0053368C mov [eax+0x868], ecx
    Push(c, 0x802578u);  // 00533692 push 0x802578
    c.ecx = c.esp + 0x20u;  // 00533697 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005336A0);  // 0053369B call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 005336A0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005336A4 push edx
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 005336A5 mov byte ptr [esp+0x10], 0x01
    CallAt(c, R32(0x922308u), 0x005336B0);  // 005336AA call [0x00922308]
    c.esp = c.esp + 0x4u;  // 005336B0 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 005336B3 lea ecx, [esp+0x1C]
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 005336B7 mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D640, 0x005336C1);  // 005336BC call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 005336C1 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005336CB);  // 005336C6 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 005336CB mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x868u);  // 005336D0 mov ecx, [eax+0x868]
    c.esp = c.esp + 0x4u;  // 005336D6 add esp, 0x04
    if (c.ecx == 0xD4D828E5u) {  // 005336DF jnz 0x00533715
        Push(c, 0x80258Cu);  // 005336E1 push 0x80258C
        c.ecx = c.esp + 0x20u;  // 005336E6 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x005336EF);  // 005336EA call 0x0011EB50
        c.ecx = c.esp + 0x1Cu;  // 005336EF lea ecx, [esp+0x1C]
        Push(c, 0x3F800000u);  // 005336F3 push 0x3F800000
        Push(c, c.ecx);  // 005336F8 push ecx
        W8(c.esp + 0x14u, uint8_t(0x2u));  // 005336F9 mov byte ptr [esp+0x14], 0x02
        CallAt(c, R32(0x922310u), 0x00533704);  // 005336FE call [0x00922310]
        c.esp = c.esp + 0x8u;  // 00533704 add esp, 0x08
        c.ecx = c.esp + 0x1Cu;  // 00533707 lea ecx, [esp+0x1C]
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 0053370B mov byte ptr [esp+0x0C], 0x00
        CallAt(c, 0x0011D640, 0x00533715);  // 00533710 call 0x0011D640
    }
    c.ecx = c.esp + 0x18u;  // 00533715 lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00533719 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00533726);  // 00533721 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00533726 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0053372A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00533731 add esp, 0x10
    return Ret(c);  // 00533734 ret
}

// BroLvl_kassrine_EndOnString_Wait (00534160): calls Scr_EndOnString, Scr_Wait, Scr_HashScriptString, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3F000000); in an SEH frame, its script strings released
void BroLvl_kassrine_EndOnString_Wait(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00534160 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00534166 push 0xFFFFFFFF
    Push(c, 0x3499AAu);  // 00534168 push 0x3499AA
    Push(c, c.eax);  // 0053416D push eax
    W32(c.fs_base, c.esp);  // 0053416E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00534175 push esi
    Push(c, c.edi);  // 00534176 push edi
    c.eax = R32(0x921E04u);  // 00534177 mov eax, [0x00921E04]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 0053417E mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 00534186 jz 0x0053418D
        c.eax = c.eax + 0x4u;  // 00534188 add eax, 0x04
        goto loc_0053418F;  // 0053418B jmp 0x0053418F
    }
    c.eax = 0u;  // 0053418D xor eax, eax
loc_0053418F:
    c.ecx = R32(c.eax);  // 0053418F mov ecx, [eax]
    c.eax = R32(c.esp + 0x20u);  // 00534191 mov eax, [esp+0x20]
    if (c.eax != 0) {  // 00534197 jz 0x0053419E
        c.eax = c.eax + 0x6u;  // 00534199 add eax, 0x06
        goto loc_005341A0;  // 0053419C jmp 0x005341A0
    }
    c.eax = 0u;  // 0053419E xor eax, eax
loc_005341A0:
    Push(c, c.eax);  // 005341A0 push eax
    Push(c, c.ecx);  // 005341A1 push ecx
    c.eax = c.esp;  // 005341A2 mov eax, esp
    W32(c.eax, c.ecx);  // 005341A4 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x005341AB);  // 005341A6 call 0x0011D930
    c.eax = R32(0x921E04u);  // 005341AB mov eax, [0x00921E04]
    c.edi = R32(c.esp + 0x24u);  // 005341B0 mov edi, [esp+0x24]
    c.ecx = R32(c.eax + 0x93Cu);  // 005341B4 mov ecx, [eax+0x93C]
    c.esi = R32(c.eax + c.edi * 4 + 0x840u);  // 005341BA mov esi, [eax+edi*4+0x840]
    c.edx = 0u;  // 005341C1 xor edx, edx
    c.esp = c.esp + 0x8u;  // 005341C3 add esp, 0x08
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005341C8 setl dl
    c.ecx = c.edx;  // 005341CB mov ecx, edx
    if (c.ecx == 0) goto loc_005341FD;  // 005341CF jz 0x005341FD
loc_005341D1:
    Push(c, 0x3F000000u);  // 005341D1 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005341DB);  // 005341D6 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 005341DB mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x93Cu);  // 005341E0 mov ecx, [eax+0x93C]
    c.esi = R32(c.eax + c.edi * 4 + 0x840u);  // 005341E6 mov esi, [eax+edi*4+0x840]
    c.edx = 0u;  // 005341ED xor edx, edx
    c.esp = c.esp + 0x4u;  // 005341EF add esp, 0x04
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005341F4 setl dl
    c.ecx = c.edx;  // 005341F7 mov ecx, edx
    if (c.ecx != 0) goto loc_005341D1;  // 005341FB jnz 0x005341D1
loc_005341FD:
    c.esi = c.eax + 0x4u;  // 005341FD lea esi, [eax+0x04]
    c.eax = c.esp + 0x20u;  // 00534200 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00534204 push eax
    c.ecx = c.esp + 0x20u;  // 00534205 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00534209 push ecx
    CallAt(c, 0x0011D8B0, 0x0053420F);  // 0053420A call 0x0011D8B0
    c.eax = R32(c.eax);  // 0053420F mov eax, [eax]
    c.esi = R32(c.esi);  // 00534211 mov esi, [esi]
    Push(c, c.eax);  // 00534213 push eax
    Push(c, c.esi);  // 00534214 push esi
    CallAt(c, R32(0x9221A4u), 0x0053421B);  // 00534215 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0053421B add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 0053421E lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00534222 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053422F);  // 0053422A call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0053422F mov ecx, [esp+0x08]
    c.edi = Pop(c);  // 00534233 pop edi
    W32(c.fs_base, c.ecx);  // 00534234 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0053423B pop esi
    c.esp = c.esp + 0xCu;  // 0053423C add esp, 0x0C
    return Ret(c);  // 0053423F ret
}

// BroLvl_kassrine_PlaySound_Wait_Nebel_incoming (00535120): calls the script interface's GScr_PlaySound ("Nebel_incoming"), Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's GScr_PlaySound ("Nebelwerfer_exp"); in an SEH frame, its script strings released
void BroLvl_kassrine_PlaySound_Wait_Nebel_incoming(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00535120 push 0xFFFFFFFF
    Push(c, 0x349A6Au);  // 00535122 push 0x349A6A
    c.eax = R32(c.fs_base);  // 00535127 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053512D push eax
    W32(c.fs_base, c.esp);  // 0053512E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00535135 sub esp, 0x1C
    Push(c, c.esi);  // 00535138 push esi
    Push(c, 0x8027B8u);  // 00535139 push 0x8027B8
    c.ecx = c.esp + 0x8u;  // 0053513E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00535147);  // 00535142 call 0x0011EB50
    c.esi = R32(c.esp + 0x30u);  // 00535147 mov esi, [esp+0x30]
    Push(c, 0x0u);  // 0053514B push 0x00
    Push(c, 0x0u);  // 0053514D push 0x00
    Push(c, 0x0u);  // 0053514F push 0x00
    c.eax = c.esp + 0x10u;  // 00535151 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00535155 push eax
    Push(c, c.esi);  // 00535156 push esi
    W32(c.esp + 0x3Cu, 0x0u);  // 00535157 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221DCu), 0x00535165);  // 0053515F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00535165 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00535168 lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0053516C mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00535179);  // 00535174 call 0x0011D640
    Push(c, 0x3FC00000u);  // 00535179 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00535183);  // 0053517E call 0x0011E4F0
    c.eax = R32(c.esp + 0x38u);  // 00535183 mov eax, [esp+0x38]
    c.edx = c.esp + 0x18u;  // 00535187 lea edx, [esp+0x18]
    c.ecx = c.eax + c.eax * 2;  // 0053518B lea ecx, [eax+eax*2]
    Push(c, c.esi);  // 0053518E push esi
    Push(c, c.edx);  // 0053518F push edx
    W32(c.esp + 0x10u, c.ecx);  // 00535190 mov [esp+0x10], ecx
    CallAt(c, R32(0x922B20u), 0x0053519A);  // 00535194 call [0x00922B20]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0053519A fild [esp+0x10]
    c.ecx = R32(c.eax);  // 0053519E mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 005351A0 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 005351A4 mov edx, [eax+0x04]
    FstpF(c, c.esp + 0x10u);  // 005351A7 fstp [esp+0x10]
    c.ecx = R32(c.esp + 0x10u);  // 005351AB mov ecx, [esp+0x10]
    Push(c, 0x41200000u);  // 005351AF push 0x41200000
    W32(c.esp + 0x1Cu, c.edx);  // 005351B4 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 005351B8 mov eax, [eax+0x08]
    Push(c, 0x42C80000u);  // 005351BB push 0x42C80000
    Push(c, c.ecx);  // 005351C0 push ecx
    c.edx = c.esp + 0x20u;  // 005351C1 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005351C5 push edx
    W32(c.esp + 0x2Cu, c.eax);  // 005351C6 mov [esp+0x2C], eax
    CallAt(c, R32(0x922428u), 0x005351D0);  // 005351CA call [0x00922428]
    c.esp = c.esp + 0x1Cu;  // 005351D0 add esp, 0x1C
    Push(c, 0x8027A8u);  // 005351D3 push 0x8027A8
    c.ecx = c.esp + 0x38u;  // 005351D8 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x005351E1);  // 005351DC call 0x0011EB50
    Push(c, 0x0u);  // 005351E1 push 0x00
    Push(c, 0x0u);  // 005351E3 push 0x00
    Push(c, 0x0u);  // 005351E5 push 0x00
    c.eax = c.esp + 0x40u;  // 005351E7 lea eax, [esp+0x40]
    Push(c, c.eax);  // 005351EB push eax
    Push(c, c.esi);  // 005351EC push esi
    W32(c.esp + 0x3Cu, 0x1u);  // 005351ED mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221DCu), 0x005351FB);  // 005351F5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005351FB add esp, 0x14
    c.ecx = c.esp + 0x34u;  // 005351FE lea ecx, [esp+0x34]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00535202 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053520F);  // 0053520A call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0053520F mov ecx, [esp+0x20]
    c.esi = Pop(c);  // 00535213 pop esi
    W32(c.fs_base, c.ecx);  // 00535214 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0053521B add esp, 0x28
    return Ret(c);  // 0053521E ret
}

// BroLvl_kassrine_GetEntArray_WaitTill_ev03_bloomfield_boasty_trigg (005411E0): calls the script interface's GScr_GetEntArray ("ev03_bloomfield_boasty_trigger"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_kasserine_Event2Dialogue; in an SEH frame, its script strings released
void BroLvl_kassrine_GetEntArray_WaitTill_ev03_bloomfield_boasty_trigg(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005411E0 push 0xFFFFFFFF
    Push(c, 0x34A614u);  // 005411E2 push 0x34A614
    c.eax = R32(c.fs_base);  // 005411E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005411ED push eax
    W32(c.fs_base, c.esp);  // 005411EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005411F5 push ecx
    Push(c, c.esi);  // 005411F6 push esi
    Push(c, c.edi);  // 005411F7 push edi
    Push(c, 0x8038E8u);  // 005411F8 push 0x8038E8
    c.ecx = c.esp + 0xCu;  // 005411FD lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00541206);  // 00541201 call 0x0011EB50
    Push(c, 0x0u);  // 00541206 push 0x00
    Push(c, 0x0u);  // 00541208 push 0x00
    Push(c, 0x0u);  // 0054120A push 0x00
    c.eax = c.esp + 0x14u;  // 0054120C lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00541210 push 0xD786B4C
    Push(c, c.eax);  // 00541215 push eax
    W32(c.esp + 0x28u, 0x0u);  // 00541216 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x00541224);  // 0054121E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00541224 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00541227 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0054122B mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0054122D mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0054123A);  // 00541235 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0054123A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0054123F push eax
    Push(c, c.ecx);  // 00541240 push ecx
    c.eax = c.esp;  // 00541241 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00541243 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00541247 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0054124E);  // 00541249 call 0x0011E570
    c.eax = R32(0x921E04u);  // 0054124E mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00541253 add esp, 0x08
    if (c.eax != 0) {  // 00541258 jz 0x0054125F
        c.ecx = c.eax + 0x4u;  // 0054125A lea ecx, [eax+0x04]
        goto loc_00541261;  // 0054125D jmp 0x00541261
    }
    c.ecx = 0u;  // 0054125F xor ecx, ecx
loc_00541261:
    c.xmm[0] = X86Xmm{};  // 00541261 xorps xmm0, xmm0
    c.esi = R32(c.ecx);  // 00541264 mov esi, [ecx]
    Push(c, 0x18u);  // 00541266 push 0x18
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00541268 movss [esp+0x0C], xmm0
    c.edi = c.eax + 0x8C0u;  // 0054126E lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x0054127A);  // 00541274 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054127A add esp, 0x04
    if (c.eax != 0) {  // 0054127F jz 0x005412A6
        c.edx = R32(c.esp + 0x8u);  // 00541281 mov edx, [esp+0x08]
        W32(c.eax, 0x8023D4u);  // 00541285 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 0054128B mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 00541292 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 00541295 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 00541297 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x29Au);  // 0054129A mov dword ptr [eax+0x10], 0x29A
        W32(c.eax + 0x14u, c.edx);  // 005412A1 mov [eax+0x14], edx
        goto loc_005412A8;  // 005412A4 jmp 0x005412A8
    }
    c.eax = 0u;  // 005412A6 xor eax, eax
loc_005412A8:
    Push(c, 0x0u);  // 005412A8 push 0x00
    Push(c, c.eax);  // 005412AA push eax
    Push(c, c.esi);  // 005412AB push esi
    Push(c, 0x0u);  // 005412AC push 0x00
    Push(c, 0x0u);  // 005412AE push 0x00
    Push(c, 0x0u);  // 005412B0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005412B8);  // 005412B2 call [0x0092216C]
    c.ecx = R32(c.esp + 0x24u);  // 005412B8 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 005412BC add esp, 0x18
    c.edi = Pop(c);  // 005412BF pop edi
    W32(c.fs_base, c.ecx);  // 005412C0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005412C7 pop esi
    c.esp = c.esp + 0x10u;  // 005412C8 add esp, 0x10
    return Ret(c);  // 005412CB ret
}

// BroLvl_kassrine_Wait_GetEntArray_ev07_delayed_baddies (00545450): calls Scr_Wait, Scr_GetEntArray ("ev07_delayed_baddies"), DynArray_Resize, the script interface's GScr_ForceSpawn, Scr_Free; sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kassrine_Wait_GetEntArray_ev07_delayed_baddies(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00545450 push 0xFFFFFFFF
    Push(c, 0x34A9D0u);  // 00545452 push 0x34A9D0
    c.eax = R32(c.fs_base);  // 00545457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054545D push eax
    W32(c.fs_base, c.esp);  // 0054545E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00545465 sub esp, 0x0C
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x20u)));  // 00545468 cvtsi2ss xmm0, [esp+0x20]
    Push(c, c.ebx);  // 0054546E push ebx
    Push(c, c.esi);  // 0054546F push esi
    Push(c, c.ecx);  // 00545470 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00545471 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0054547B);  // 00545476 call 0x0011E4F0
    c.ebx = 0u;  // 0054547B xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0054547D add esp, 0x04
    W32(c.esp + 0x8u, c.ebx);  // 00545480 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00545484 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00545488 mov [esp+0x10], ebx
    Push(c, 0x803D00u);  // 0054548C push 0x803D00
    c.ecx = c.esp + 0x2Cu;  // 00545491 lea ecx, [esp+0x2C]
    W32(c.esp + 0x20u, c.ebx);  // 00545495 mov [esp+0x20], ebx
    CallAt(c, 0x0011EB50, 0x0054549E);  // 00545499 call 0x0011EB50
    Push(c, c.ebx);  // 0054549E push ebx
    c.ecx = c.esp + 0xCu;  // 0054549F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005454A3 push ecx
    c.eax = 0xD786B4Cu;  // 005454A4 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005454A9 push eax
    c.edx = c.esp + 0x34u;  // 005454AA lea edx, [esp+0x34]
    Push(c, c.edx);  // 005454AE push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 005454AF mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x005454B9);  // 005454B4 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005454B9 add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 005454BC lea ecx, [esp+0x28]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 005454C0 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x005454C9);  // 005454C4 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 005454C9 mov ecx, [esp+0x10]
    c.eax = 0u;  // 005454CD xor eax, eax
    c.esi = 0u;  // 005454CF xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005454D3 setnle al
    if (c.eax == c.ebx) goto loc_00545522;  // 005454D8 jz 0x00545522
    c.ebx = c.ebx;  // 005454DA lea ebx, [ebx]
loc_005454E0:
    if (c.esi < c.ecx) {  // 005454E2 jnb 0x005454ED
        c.eax = R32(c.esp + 0x8u);  // 005454E4 mov eax, [esp+0x08]
        c.eax = c.eax + c.esi * 4;  // 005454E8 lea eax, [eax+esi*4]
        goto loc_00545505;  // 005454EB jmp 0x00545505
    }
    c.eax = c.esi + 0x1u;  // 005454ED lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005454F0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005454F3 push ecx
    Push(c, c.eax);  // 005454F4 push eax
    c.ecx = c.esp + 0x10u;  // 005454F5 lea ecx, [esp+0x10]
    CallAt(c, 0x00015A90, 0x005454FE);  // 005454F9 call 0x00015A90
    c.edx = R32(c.esp + 0x8u);  // 005454FE mov edx, [esp+0x08]
    c.eax = c.edx + c.esi * 4;  // 00545502 lea eax, [edx+esi*4]
loc_00545505:
    c.eax = R32(c.eax);  // 00545505 mov eax, [eax]
    Push(c, c.ebx);  // 00545507 push ebx
    Push(c, c.eax);  // 00545508 push eax
    CallAt(c, R32(0x922520u), 0x0054550F);  // 00545509 call [0x00922520]
    c.ecx = R32(c.esp + 0x18u);  // 0054550F mov ecx, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 00545513 add esp, 0x08
    c.esi = c.esi + 1u;  // 00545516 inc esi
    c.eax = 0u;  // 00545517 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0054551B setl al
    if (c.eax != c.ebx) goto loc_005454E0;  // 00545520 jnz 0x005454E0
loc_00545522:
    c.eax = R32(c.esp + 0x8u);  // 00545522 mov eax, [esp+0x08]
    c.esi = Pop(c);  // 00545526 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00545529 mov dword ptr [esp+0x18], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00545531 pop ebx
    if (ua != ub) {  // 00545532 jz 0x0054553D
        Push(c, c.eax);  // 00545534 push eax
        CallAt(c, 0x002F5E10, 0x0054553A);  // 00545535 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0054553A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xCu);  // 0054553D mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00545541 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00545548 add esp, 0x18
    return Ret(c);  // 0054554B ret
}

// BroLvl_kassrine_DynArray_Resize_GetAngles (00546D40): calls DynArray_Resize, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, PtrVector_Assign_PROLOGUE_45C270, 0x53B920, Scr_Free; sets to 1 the byte +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kassrine_DynArray_Resize_GetAngles(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00546D40 push 0xFFFFFFFF
    Push(c, 0x34AABEu);  // 00546D42 push 0x34AABE
    c.eax = R32(c.fs_base);  // 00546D47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00546D4D push eax
    W32(c.fs_base, c.esp);  // 00546D4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00546D55 sub esp, 0x1C
    Push(c, c.ebx);  // 00546D58 push ebx
    c.ebx = 0u;  // 00546D59 xor ebx, ebx
    Push(c, c.esi);  // 00546D5B push esi
    Push(c, c.edi);  // 00546D5C push edi
    W32(c.esp + 0x10u, c.ebx);  // 00546D5D mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00546D61 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00546D65 mov [esp+0x18], ebx
    Push(c, 0x4u);  // 00546D69 push 0x04
    Push(c, 0x1u);  // 00546D6B push 0x01
    c.ecx = c.esp + 0x18u;  // 00546D6D lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, c.ebx);  // 00546D71 mov [esp+0x38], ebx
    CallAt(c, 0x00015A90, 0x00546D7A);  // 00546D75 call 0x00015A90
    c.esi = R32(c.esp + 0x3Cu);  // 00546D7A mov esi, [esp+0x3C]
    c.edi = R32(c.esp + 0x10u);  // 00546D7E mov edi, [esp+0x10]
    Push(c, c.ecx);  // 00546D82 push ecx
    c.ecx = c.esp;  // 00546D83 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 00546D85 mov [esp+0x40], esp
    Push(c, 0x922E90u);  // 00546D89 push 0x922E90
    W32(c.edi, c.esi);  // 00546D8E mov [edi], esi
    CallAt(c, 0x0011D5E0, 0x00546D95);  // 00546D90 call 0x0011D5E0
    Push(c, c.ecx);  // 00546D95 push ecx
    c.eax = c.esp;  // 00546D96 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00546D98 mov [esp+0x14], esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00546D9C mov byte ptr [eax], bl
    c.eax = c.esp + 0x24u;  // 00546D9E lea eax, [esp+0x24]
    Push(c, c.esi);  // 00546DA2 push esi
    Push(c, c.eax);  // 00546DA3 push eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00546DA4 mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x922BA0u), 0x00546DAF);  // 00546DA9 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00546DAF mov edx, [eax]
    Push(c, c.ecx);  // 00546DB1 push ecx
    c.ecx = c.esp;  // 00546DB2 mov ecx, esp
    W32(c.ecx, c.edx);  // 00546DB4 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00546DB6 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00546DB9 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00546DBC mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 00546DBF mov [ecx+0x08], eax
    c.ecx = c.esp + 0x30u;  // 00546DC2 lea ecx, [esp+0x30]
    Push(c, c.esi);  // 00546DC6 push esi
    Push(c, c.ecx);  // 00546DC7 push ecx
    CallAt(c, R32(0x922B20u), 0x00546DCE);  // 00546DC8 call [0x00922B20]
    Push(c, c.ecx);  // 00546DCE push ecx
    c.ecx = R32(c.eax);  // 00546DCF mov ecx, [eax]
    c.edx = c.esp;  // 00546DD1 mov edx, esp
    W32(c.edx, c.ecx);  // 00546DD3 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00546DD5 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00546DD8 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 00546DDB mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x60u);  // 00546DDE mov ecx, [esp+0x60]
    Push(c, c.ecx);  // 00546DE2 push ecx
    c.esp = c.esp - 0xCu;  // 00546DE3 sub esp, 0x0C
    c.ecx = c.esp;  // 00546DE6 mov ecx, esp
    W32(c.edx + 0x8u, c.eax);  // 00546DE8 mov [edx+0x08], eax
    c.edx = c.esp + 0x40u;  // 00546DEB lea edx, [esp+0x40]
    W32(c.esp + 0x70u, c.esp);  // 00546DEF mov [esp+0x70], esp
    Push(c, c.edx);  // 00546DF3 push edx
    W32(c.ecx, c.ebx);  // 00546DF4 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00546DF6 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00546DF9 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00546E01);  // 00546DFC call 0x0045C270
    Push(c, c.ecx);  // 00546E01 push ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 00546E02 mov ecx, [esp+0x6C]
    c.eax = c.esp;  // 00546E06 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 00546E08 mov [esp+0x70], esp
    W32(c.eax, c.ecx);  // 00546E0C mov [eax], ecx
    W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 00546E0E mov byte ptr [esp+0x64], bl
    CallAt(c, 0x0053B920, 0x00546E17);  // 00546E12 call 0x0053B920
    Push(c, c.edi);  // 00546E17 push edi
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 00546E18 mov dword ptr [esp+0x68], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x00546E25);  // 00546E20 call 0x002F5E10
    c.ecx = R32(c.esp + 0x60u);  // 00546E25 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x38u;  // 00546E29 add esp, 0x38
    c.edi = Pop(c);  // 00546E2C pop edi
    c.esi = Pop(c);  // 00546E2D pop esi
    W32(c.fs_base, c.ecx);  // 00546E2E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00546E35 pop ebx
    c.esp = c.esp + 0x28u;  // 00546E36 add esp, 0x28
    return Ret(c);  // 00546E39 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00531400) { decomp::BroLvl_kassrine_Wait_GetEntArray_trigger_of_nothing(ctx); }
DECOMP_FUNC(00532840) { decomp::BroLvl_kassrine_WaitTill_DetachEx_tag_weapon_right(ctx); }
DECOMP_FUNC(005335F0) { decomp::BroLvl_kasserine_RealMusic(ctx); }
DECOMP_FUNC(00534160) { decomp::BroLvl_kassrine_EndOnString_Wait(ctx); }
DECOMP_FUNC(00535120) { decomp::BroLvl_kassrine_PlaySound_Wait_Nebel_incoming(ctx); }
DECOMP_FUNC(005411E0) { decomp::BroLvl_kassrine_GetEntArray_WaitTill_ev03_bloomfield_boasty_trigg(ctx); }
DECOMP_FUNC(00545450) { decomp::BroLvl_kassrine_Wait_GetEntArray_ev07_delayed_baddies(ctx); }
DECOMP_FUNC(00546D40) { decomp::BroLvl_kassrine_DynArray_Resize_GetAngles(ctx); }
