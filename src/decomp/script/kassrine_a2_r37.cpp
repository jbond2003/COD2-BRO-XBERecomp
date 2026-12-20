// script / KASSRINE mission section, agent 2 round 37: kassrine level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_kassrine_DetachEx_WaitTill_tag_weapon_right (005326B0): calls the script interface's GScr_DetachEx ("tag_weapon_right", "p_mil_med_crate"), Scr_WaitTill, the script interface's GScr_Attach ("tag_weapon_right", "p_mil_med_crate"), Scr_WaitTillArgs, the script interface's GScr_DetachEx ("tag_weapon_right", "p_mil_med_crate"); sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kassrine_DetachEx_WaitTill_tag_weapon_right(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005326B0 push 0xFFFFFFFF
    Push(c, 0x349800u);  // 005326B2 push 0x349800
    c.eax = R32(c.fs_base);  // 005326B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005326BD push eax
    W32(c.fs_base, c.esp);  // 005326BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005326C5 sub esp, 0x10
    Push(c, c.ebx);  // 005326C8 push ebx
    Push(c, c.ebp);  // 005326C9 push ebp
    Push(c, c.esi);  // 005326CA push esi
    Push(c, c.edi);  // 005326CB push edi
    Push(c, 0x831E14u);  // 005326CC push 0x831E14
    c.ecx = c.esp + 0x18u;  // 005326D1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005326DA);  // 005326D5 call 0x0011EB50
    Push(c, 0x802484u);  // 005326DA push 0x802484
    c.ecx = c.esp + 0x14u;  // 005326DF lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, 0x0u);  // 005326E3 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011EB50, 0x005326F0);  // 005326EB call 0x0011EB50
    c.esi = R32(c.esp + 0x30u);  // 005326F0 mov esi, [esp+0x30]
    Push(c, 0x0u);  // 005326F4 push 0x00
    c.eax = c.esp + 0x18u;  // 005326F6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005326FA push eax
    c.ecx = c.esp + 0x18u;  // 005326FB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005326FF push ecx
    Push(c, c.esi);  // 00532700 push esi
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00532701 mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9224D0u), 0x0053270C);  // 00532706 call [0x009224D0]
    c.esp = c.esp + 0x10u;  // 0053270C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0053270F lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 00532713 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x0053271D);  // 00532718 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0053271D lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00532721 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053272E);  // 00532729 call 0x0011D640
    c.edi = 0xD4730582u;  // 0053272E mov edi, 0xD4730582
    c.ebp = 0x199A4u;  // 00532733 mov ebp, 0x199A4
    c.ebx = 0x7C70A61Eu;  // 00532738 mov ebx, 0x7C70A61E
    c.ecx = c.ecx;  // 0053273D lea ecx, [ecx]
loc_00532740:
    Push(c, c.edi);  // 00532740 push edi
    Push(c, c.ecx);  // 00532741 push ecx
    c.eax = c.esp;  // 00532742 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00532744 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00532748 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0053274F);  // 0053274A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0053274F add esp, 0x08
    Push(c, 0x831E14u);  // 00532752 push 0x831E14
    c.ecx = c.esp + 0x18u;  // 00532757 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00532760);  // 0053275B call 0x0011EB50
    Push(c, 0x802484u);  // 00532760 push 0x802484
    c.ecx = c.esp + 0x34u;  // 00532765 lea ecx, [esp+0x34]
    W32(c.esp + 0x2Cu, 0x2u);  // 00532769 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011EB50, 0x00532776);  // 00532771 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 00532776 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0053277A push edx
    c.eax = c.esp + 0x34u;  // 0053277B lea eax, [esp+0x34]
    Push(c, c.eax);  // 0053277F push eax
    Push(c, c.esi);  // 00532780 push esi
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 00532781 mov byte ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9224D8u), 0x0053278C);  // 00532786 call [0x009224D8]
    c.esp = c.esp + 0xCu;  // 0053278C add esp, 0x0C
    c.ecx = c.esp + 0x30u;  // 0053278F lea ecx, [esp+0x30]
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 00532793 mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D640, 0x0053279D);  // 00532798 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0053279D lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005327A1 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005327AE);  // 005327A9 call 0x0011D640
    Push(c, c.ecx);  // 005327AE push ecx
    c.eax = c.esp;  // 005327AF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005327B1 mov [esp+0x14], esp
    Push(c, c.ecx);  // 005327B5 push ecx
    W32(c.eax, 0x0u);  // 005327B6 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 005327BC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005327BE mov [esp+0x18], esp
    Push(c, c.ebp);  // 005327C2 push ebp
    Push(c, c.ebx);  // 005327C3 push ebx
    Push(c, c.ecx);  // 005327C4 push ecx
    W32(c.eax, 0x0u);  // 005327C5 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 005327CB mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005327CD mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 005327D1 mov [eax], esi
    CallAt(c, 0x0011E650, 0x005327D8);  // 005327D3 call 0x0011E650
    c.esp = c.esp + 0x14u;  // 005327D8 add esp, 0x14
    Push(c, 0x831E14u);  // 005327DB push 0x831E14
    c.ecx = c.esp + 0x20u;  // 005327E0 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005327E9);  // 005327E4 call 0x0011EB50
    Push(c, 0x802484u);  // 005327E9 push 0x802484
    c.ecx = c.esp + 0x1Cu;  // 005327EE lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, 0x4u);  // 005327F2 mov dword ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011EB50, 0x005327FF);  // 005327FA call 0x0011EB50
    Push(c, 0x0u);  // 005327FF push 0x00
    c.ecx = c.esp + 0x20u;  // 00532801 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00532805 push ecx
    c.edx = c.esp + 0x20u;  // 00532806 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0053280A push edx
    Push(c, c.esi);  // 0053280B push esi
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 0053280C mov byte ptr [esp+0x38], 0x05
    CallAt(c, R32(0x9224D0u), 0x00532817);  // 00532811 call [0x009224D0]
    c.esp = c.esp + 0x10u;  // 00532817 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0053281A lea ecx, [esp+0x18]
    W8(c.esp + 0x28u, uint8_t(0x4u));  // 0053281E mov byte ptr [esp+0x28], 0x04
    CallAt(c, 0x0011D640, 0x00532828);  // 00532823 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00532828 lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0053282C mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00532839);  // 00532834 call 0x0011D640
    goto loc_00532740;  // 00532839 jmp 0x00532740
}

// BroLvl_kassrine_EndOn_GetOrigin_KAS_E05LAC_DEN_Thisway (005333B0): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, Scr_WaitFrames, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("KAS_E05LAC_DEN_Thisway"), the script interface's GScr_PlaySoundWithNotify ("KAS_E02LAA_BLO_Thisway"), Scr_Wait, the script interface's Scr_RandomIntRange, Scr_Wait (2 times); in an SEH frame, its script strings released
void BroLvl_kassrine_EndOn_GetOrigin_KAS_E05LAC_DEN_Thisway(X86Context& c) {
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 005333B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005333B6 push 0xFFFFFFFF
    Push(c, 0x3498B2u);  // 005333B8 push 0x3498B2
    Push(c, c.eax);  // 005333BD push eax
    W32(c.fs_base, c.esp);  // 005333BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 005333C5 sub esp, 0x34
    Push(c, c.ebp);  // 005333C8 push ebp
    c.ebp = R32(c.esp + 0x48u);  // 005333C9 mov ebp, [esp+0x48]
    Push(c, c.esi);  // 005333CD push esi
    Push(c, 0xA55A4C0Cu);  // 005333CE push 0xA55A4C0C
    Push(c, c.ebp);  // 005333D3 push ebp
    CallAt(c, R32(0x922188u), 0x005333DA);  // 005333D4 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 005333DA add esp, 0x08
    c.esi = c.esi | 0xFFFFFFFFu;  // 005333DD or esi, 0xFFFFFFFF
loc_005333E0:
    c.eax = R32(0x921E04u);  // 005333E0 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 005333E5 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 005333EB push ecx
    c.edx = c.esp + 0x28u;  // 005333EC lea edx, [esp+0x28]
    Push(c, c.edx);  // 005333F0 push edx
    CallAt(c, R32(0x922B20u), 0x005333F7);  // 005333F1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005333F7 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 005333F9 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 005333FD mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 00533400 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 00533404 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 00533407 lea ecx, [esp+0x38]
    Push(c, c.ebp);  // 0053340B push ebp
    Push(c, c.ecx);  // 0053340C push ecx
    W32(c.esp + 0x24u, c.eax);  // 0053340D mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x00533417);  // 00533411 call [0x00922B20]
    c.edx = R32(c.eax);  // 00533417 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00533419 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 0053341D mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00533420 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00533424 mov edx, [eax+0x08]
    c.eax = c.esp + 0x1Cu;  // 00533427 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0053342B push eax
    c.ecx = c.esp + 0x2Cu;  // 0053342C lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00533430 push ecx
    W32(c.esp + 0x38u, c.edx);  // 00533431 mov [esp+0x38], edx
    CallAt(c, R32(0x92226Cu), 0x0053343B);  // 00533435 call [0x0092226C]
    x87_push(c, double(F(0x83EFB0u)));  // 0053343B fld [0x0083EFB0]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00533441 fxch st1
    c.esp = c.esp + 0x18u;  // 00533443 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00533446 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00533448 fstp st0
    if (!(da > db)) goto loc_00533535;  // 0053344A jbe 0x00533535
    c.edx = R32(0x921E04u);  // 00533450 mov edx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x954u)));  // 00533456 mov al, byte ptr [edx+0x954]
    if ((c.eax & 0xFF) == 0) goto loc_00533479;  // 0053345E jz 0x00533479
loc_00533460:
    Push(c, 0x0u);  // 00533460 push 0x00
    CallAt(c, 0x0011E540, 0x00533467);  // 00533462 call 0x0011E540
    c.eax = R32(0x921E04u);  // 00533467 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x954u)));  // 0053346C mov cl, byte ptr [eax+0x954]
    c.esp = c.esp + 0x4u;  // 00533472 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_00533460;  // 00533477 jnz 0x00533460
loc_00533479:
    Push(c, 0x40000000u);  // 00533479 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00533483);  // 0053347E call 0x0011E4F0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x54u)));  // 00533483 mov al, byte ptr [esp+0x54]
    c.esp = c.esp + 0x4u;  // 00533487 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 0053348C jz 0x005334C6
        Push(c, 0x802560u);  // 0053348E push 0x802560
        c.ecx = c.esp + 0x50u;  // 00533493 lea ecx, [esp+0x50]
        CallAt(c, 0x0011EB50, 0x0053349C);  // 00533497 call 0x0011EB50
        c.ecx = R32(0x921E04u);  // 0053349C mov ecx, [0x00921E04]
        c.eax = R32(c.ecx + 0x934u);  // 005334A2 mov eax, [ecx+0x934]
        Push(c, 0x0u);  // 005334A8 push 0x00
        Push(c, 0x0u);  // 005334AA push 0x00
        c.edx = c.esp + 0x54u;  // 005334AC lea edx, [esp+0x54]
        Push(c, c.edx);  // 005334B0 push edx
        Push(c, c.eax);  // 005334B1 push eax
        W32(c.esp + 0x54u, 0x0u);  // 005334B2 mov dword ptr [esp+0x54], 0x00
        CallAt(c, R32(0x92220Cu), 0x005334C0);  // 005334BA call [0x0092220C]
        c.ecx = c.esp + 0x5Cu;  // 005334C0 lea ecx, [esp+0x5C]
        goto loc_005334FB;  // 005334C4 jmp 0x005334FB
    }
    Push(c, 0x802548u);  // 005334C6 push 0x802548
    c.ecx = c.esp + 0xCu;  // 005334CB lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005334D4);  // 005334CF call 0x0011EB50
    c.eax = R32(0x921E04u);  // 005334D4 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x860u);  // 005334D9 mov eax, [eax+0x860]
    Push(c, 0x0u);  // 005334DF push 0x00
    Push(c, 0x0u);  // 005334E1 push 0x00
    c.ecx = c.esp + 0x10u;  // 005334E3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005334E7 push ecx
    Push(c, c.eax);  // 005334E8 push eax
    W32(c.esp + 0x54u, 0x1u);  // 005334E9 mov dword ptr [esp+0x54], 0x01
    CallAt(c, R32(0x92220Cu), 0x005334F7);  // 005334F1 call [0x0092220C]
    c.ecx = c.esp + 0x18u;  // 005334F7 lea ecx, [esp+0x18]
loc_005334FB:
    c.esp = c.esp + 0x10u;  // 005334FB add esp, 0x10
    W32(c.esp + 0x44u, c.esi);  // 005334FE mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x00533507);  // 00533502 call 0x0011D640
    Push(c, 0x3F800000u);  // 00533507 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00533511);  // 0053350C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00533511 add esp, 0x04
    Push(c, 0xCu);  // 00533514 push 0x0C
    Push(c, 0x4u);  // 00533516 push 0x04
    CallAt(c, R32(0x922234u), 0x0053351E);  // 00533518 call [0x00922234]
    c.eax = c.eax + 0x6u;  // 0053351E add eax, 0x06
    c.esp = c.esp + 0x4u;  // 00533521 add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00533524 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00533528 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x00533532);  // 0053352D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00533532 add esp, 0x04
loc_00533535:
    Push(c, 0x3F800000u);  // 00533535 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0053353F);  // 0053353A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0053353F add esp, 0x04
    goto loc_005333E0;  // 00533542 jmp 0x005333E0
}

// BroLvl_kassrine_Wait_GetNode_targetname (00535AE0): calls Scr_Wait, the script interface's GScr_GetNode ("targetname", "ev05_end_mg_buddies_gotonode0"), the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetNode ("targetname", "ev05_end_mg_buddies_gotonode0"), the script interface's GScr_SetGoalPosFromNode; sets to 1 the byte +0x64 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kassrine_Wait_GetNode_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00535AE0 push 0xFFFFFFFF
    Push(c, 0x349B2Eu);  // 00535AE2 push 0x349B2E
    c.eax = R32(c.fs_base);  // 00535AE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00535AED push eax
    W32(c.fs_base, c.esp);  // 00535AEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00535AF5 sub esp, 0x38
    Push(c, c.esi);  // 00535AF8 push esi
    Push(c, c.edi);  // 00535AF9 push edi
    Push(c, 0x3F800000u);  // 00535AFA push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00535B04);  // 00535AFF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00535B04 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00535B07 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 00535B0C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00535B15);  // 00535B10 call 0x0011EB50
    c.esi = R32(c.esp + 0x54u);  // 00535B15 mov esi, [esp+0x54]
    Push(c, c.esi);  // 00535B19 push esi
    c.eax = c.esp + 0x18u;  // 00535B1A lea eax, [esp+0x18]
    Push(c, 0x8028A4u);  // 00535B1E push 0x8028A4
    Push(c, c.eax);  // 00535B23 push eax
    W32(c.esp + 0x54u, 0x0u);  // 00535B24 mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x0011A7D0, 0x00535B31);  // 00535B2C call 0x0011A7D0
    c.xmm[0] = X86Xmm{};  // 00535B31 xorps xmm0, xmm0
    Push(c, 0x0u);  // 00535B34 push 0x00
    Push(c, 0x0u);  // 00535B36 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00535B38 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00535B3C push ecx
    Push(c, c.eax);  // 00535B3D push eax
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 00535B3E mov byte ptr [esp+0x64], 0x01
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00535B43 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00535B49 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00535B4F movss [esp+0x40], xmm0
    CallAt(c, R32(0x9221CCu), 0x00535B5B);  // 00535B55 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 00535B5B add esp, 0x1C
    if (c.eax == 0xFFFFFFFFu) {  // 00535B61 jnz 0x00535B65
        c.eax = 0u;  // 00535B63 xor eax, eax
    }
    Push(c, c.eax);  // 00535B65 push eax
    c.edx = c.esp + 0x38u;  // 00535B66 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00535B6A push edx
    CallAt(c, R32(0x922AB8u), 0x00535B71);  // 00535B6B call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00535B71 mov ecx, [eax]
    c.edi = R32(c.esp + 0x58u);  // 00535B73 mov edi, [esp+0x58]
    W32(c.esp + 0x30u, c.ecx);  // 00535B77 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 00535B7B mov edx, [eax+0x04]
    Push(c, 0x1u);  // 00535B7E push 0x01
    W32(c.esp + 0x38u, c.edx);  // 00535B80 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00535B84 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x28u;  // 00535B87 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00535B8B push ecx
    c.edx = c.esp + 0x38u;  // 00535B8C lea edx, [esp+0x38]
    Push(c, c.edx);  // 00535B90 push edx
    Push(c, c.edi);  // 00535B91 push edi
    W32(c.esp + 0x48u, c.eax);  // 00535B92 mov [esp+0x48], eax
    CallAt(c, R32(0x9226F8u), 0x00535B9C);  // 00535B96 call [0x009226F8]
    c.esp = c.esp + 0x18u;  // 00535B9C add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00535B9F lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 00535BA3 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x00535BAD);  // 00535BA8 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00535BAD lea ecx, [esp+0x08]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00535BB1 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00535BBE);  // 00535BB9 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00535BBE push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00535BC3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00535BCC);  // 00535BC7 call 0x0011EB50
    Push(c, c.esi);  // 00535BCC push esi
    c.eax = c.esp + 0x1Cu;  // 00535BCD lea eax, [esp+0x1C]
    Push(c, 0x8028A4u);  // 00535BD1 push 0x8028A4
    Push(c, c.eax);  // 00535BD6 push eax
    W32(c.esp + 0x54u, 0x2u);  // 00535BD7 mov dword ptr [esp+0x54], 0x02
    CallAt(c, 0x0011A7D0, 0x00535BE4);  // 00535BDF call 0x0011A7D0
    Push(c, 0x0u);  // 00535BE4 push 0x00
    Push(c, 0x0u);  // 00535BE6 push 0x00
    c.ecx = c.esp + 0x24u;  // 00535BE8 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00535BEC push ecx
    Push(c, c.eax);  // 00535BED push eax
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 00535BEE mov byte ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221CCu), 0x00535BF9);  // 00535BF3 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 00535BF9 add esp, 0x1C
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0xCu, c.eax);  // 00535BFF mov [esp+0x0C], eax
    if (ua == ub) {  // 00535C03 jnz 0x00535C0D
        W32(c.esp + 0xCu, 0x0u);  // 00535C05 mov dword ptr [esp+0x0C], 0x00
    }
    c.edx = c.esp + 0xCu;  // 00535C0D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00535C11 push edx
    Push(c, c.edi);  // 00535C12 push edi
    CallAt(c, R32(0x922688u), 0x00535C19);  // 00535C13 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00535C19 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00535C1C lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 00535C20 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D640, 0x00535C2A);  // 00535C25 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00535C2A lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00535C2E mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00535C3B);  // 00535C36 call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 00535C3B mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 00535C3F pop edi
    c.esi = Pop(c);  // 00535C40 pop esi
    W32(c.fs_base, c.ecx);  // 00535C41 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x44u;  // 00535C48 add esp, 0x44
    return Ret(c);  // 00535C4B ret
}

// BroLvl_kassrine_EndOn_WaitTill_targetname (00536330): calls the script interface's Scr_EndOn, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "ev06_yappy_hawkins_node_post_snm"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "ev06_yappy_kelly_node_post_snm"), the script interface's GScr_SetGoalPosFromNode; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kassrine_EndOn_WaitTill_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00536330 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00536336 push 0xFFFFFFFF
    Push(c, 0x349BB6u);  // 00536338 push 0x349BB6
    Push(c, c.eax);  // 0053633D push eax
    c.eax = R32(0x921E04u);  // 0053633E mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 00536343 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0053634A sub esp, 0x18
    Push(c, c.ebx);  // 0053634D push ebx
    c.ebx = 0u;  // 0053634E xor ebx, ebx
    if (c.eax != c.ebx) {  // 00536352 jz 0x00536359
        c.eax = c.eax + 0x4u;  // 00536354 add eax, 0x04
        goto loc_0053635B;  // 00536357 jmp 0x0053635B
    }
    c.eax = 0u;  // 00536359 xor eax, eax
loc_0053635B:
    c.eax = R32(c.eax);  // 0053635B mov eax, [eax]
    Push(c, 0xE73BBC6Fu);  // 0053635D push 0xE73BBC6F
    Push(c, c.eax);  // 00536362 push eax
    CallAt(c, R32(0x922188u), 0x00536369);  // 00536363 call [0x00922188]
    c.eax = R32(0x921E04u);  // 00536369 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0053636E add esp, 0x08
    if (c.eax != c.ebx) {  // 00536373 jz 0x0053637A
        c.ecx = c.eax + 0x4u;  // 00536375 lea ecx, [eax+0x04]
        goto loc_0053637C;  // 00536378 jmp 0x0053637C
    }
    c.ecx = 0u;  // 0053637A xor ecx, ecx
loc_0053637C:
    c.eax = 0xF95C2FCFu;  // 0053637C mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 00536381 push eax
    Push(c, c.ecx);  // 00536382 push ecx
    c.ecx = R32(c.ecx);  // 00536383 mov ecx, [ecx]
    c.eax = c.esp;  // 00536385 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00536387 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0053638B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00536392);  // 0053638D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00536392 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00536395 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0053639A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005363A3);  // 0053639E call 0x0011EB50
    Push(c, 0x8029A0u);  // 005363A3 push 0x8029A0
    c.ecx = c.esp + 0xCu;  // 005363A8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.ebx);  // 005363AC mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x005363B5);  // 005363B0 call 0x0011EB50
    Push(c, c.ebx);  // 005363B5 push ebx
    Push(c, c.ebx);  // 005363B6 push ebx
    c.edx = c.esp + 0x14u;  // 005363B7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005363BB push edx
    c.eax = c.esp + 0x14u;  // 005363BC lea eax, [esp+0x14]
    Push(c, c.eax);  // 005363C0 push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 005363C1 mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221CCu), 0x005363CC);  // 005363C6 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005363CC add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.eax);  // 005363D2 mov [esp+0x04], eax
    if (ua == ub) {  // 005363D6 jnz 0x005363DC
        W32(c.esp + 0x4u, c.ebx);  // 005363D8 mov [esp+0x04], ebx
    }
    c.ecx = R32(0x921E04u);  // 005363DC mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x890u);  // 005363E2 mov eax, [ecx+0x890]
    c.edx = c.esp + 0x4u;  // 005363E8 lea edx, [esp+0x04]
    Push(c, c.edx);  // 005363EC push edx
    Push(c, c.eax);  // 005363ED push eax
    CallAt(c, R32(0x922688u), 0x005363F4);  // 005363EE call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005363F4 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 005363F7 lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 005363FB mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00536404);  // 005363FF call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00536404 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00536408 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00536415);  // 00536410 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00536415 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0053641A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00536423);  // 0053641E call 0x0011EB50
    Push(c, 0x802980u);  // 00536423 push 0x802980
    c.ecx = c.esp + 0x18u;  // 00536428 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, 0x2u);  // 0053642C mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011EB50, 0x00536439);  // 00536434 call 0x0011EB50
    Push(c, c.ebx);  // 00536439 push ebx
    Push(c, c.ebx);  // 0053643A push ebx
    c.eax = c.esp + 0x20u;  // 0053643B lea eax, [esp+0x20]
    Push(c, c.eax);  // 0053643F push eax
    c.ecx = c.esp + 0x20u;  // 00536440 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00536444 push ecx
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 00536445 mov byte ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221CCu), 0x00536450);  // 0053644A call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00536450 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 00536456 mov [esp+0x10], eax
    if (ua == ub) {  // 0053645A jnz 0x00536460
        W32(c.esp + 0x10u, c.ebx);  // 0053645C mov [esp+0x10], ebx
    }
    c.edx = R32(0x921E04u);  // 00536460 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 00536466 mov eax, [edx+0x848]
    c.ecx = c.esp + 0x10u;  // 0053646C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00536470 push ecx
    Push(c, c.eax);  // 00536471 push eax
    CallAt(c, R32(0x922688u), 0x00536478);  // 00536472 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00536478 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0053647B lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 0053647F mov byte ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D640, 0x00536489);  // 00536484 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00536489 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0053648D mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053649A);  // 00536495 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0053649A mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0053649E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005364A5 pop ebx
    c.esp = c.esp + 0x24u;  // 005364A6 add esp, 0x24
    return Ret(c);  // 005364A9 ret
}

// BroLvl_kasserine_OverwatchReached (00538220): calls Scr_StartThread_ent_str_f_f_KASSRINE_565410 ("overwatch0_time_or_death_count_reached", "overwatch1_time_or_death_count_reached"), Scr_StartThread_ent_str_f_KASSRINE, ScrWait_NotifyName; in an SEH frame, its script strings released
void BroLvl_kasserine_OverwatchReached(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00538220 push 0xFFFFFFFF
    Push(c, 0x349CF2u);  // 00538222 push 0x349CF2
    c.eax = R32(c.fs_base);  // 00538227 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053822D push eax
    W32(c.fs_base, c.esp);  // 0053822E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00538235 sub esp, 0x08
    Push(c, 0x0u);  // 00538238 push 0x00
    c.ecx = c.esp + 0x4u;  // 0053823A lea ecx, [esp+0x04]
    CallAt(c, 0x0011D5D0, 0x00538243);  // 0053823E call 0x0011D5D0
    c.eax = R32(c.esp + 0x18u);  // 00538243 mov eax, [esp+0x18]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 00538249 mov dword ptr [esp+0x10], 0x00
    c.ecx = c.esp;  // 00538251 lea ecx, [esp]
    if (ua == 0) {  // 00538254 jnz 0x0053825D
        Push(c, 0x802B30u);  // 00538256 push 0x802B30
        goto loc_00538262;  // 0053825B jmp 0x00538262
    }
    Push(c, 0x802B08u);  // 0053825D push 0x802B08
loc_00538262:
    CallAt(c, 0x0011DD20, 0x00538267);  // 00538262 call 0x0011DD20
    c.eax = R32(0x921E04u);  // 00538267 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0053826E jz 0x00538275
        c.ecx = c.eax + 0x4u;  // 00538270 lea ecx, [eax+0x04]
        goto loc_00538277;  // 00538273 jmp 0x00538277
    }
    c.ecx = 0u;  // 00538275 xor ecx, ecx
loc_00538277:
    c.eax = c.esp;  // 00538277 lea eax, [esp]
    Push(c, c.eax);  // 0053827A push eax
    c.edx = c.esp + 0x20u;  // 0053827B lea edx, [esp+0x20]
    Push(c, c.edx);  // 0053827F push edx
    c.eax = c.esp + 0x20u;  // 00538280 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00538284 push eax
    Push(c, c.ecx);  // 00538285 push ecx
    c.ecx = R32(c.ecx);  // 00538286 mov ecx, [ecx]
    c.eax = c.esp;  // 00538288 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0053828A mov [esp+0x14], esp
    Push(c, 0x5340B0u);  // 0053828E push 0x5340B0
    Push(c, 0x0u);  // 00538293 push 0x00
    Push(c, 0x0u);  // 00538295 push 0x00
    Push(c, 0x0u);  // 00538297 push 0x00
    Push(c, 0x0u);  // 00538299 push 0x00
    W32(c.eax, c.ecx);  // 0053829B mov [eax], ecx
    CallAt(c, 0x00565410, 0x005382A2);  // 0053829D call 0x00565410
    c.eax = R32(0x921E04u);  // 005382A2 mov eax, [0x00921E04]
    c.esp = c.esp + 0x24u;  // 005382A7 add esp, 0x24
    if (c.eax != 0) {  // 005382AC jz 0x005382B3
        c.ecx = c.eax + 0x4u;  // 005382AE lea ecx, [eax+0x04]
        goto loc_005382B5;  // 005382B1 jmp 0x005382B5
    }
    c.ecx = 0u;  // 005382B3 xor ecx, ecx
loc_005382B5:
    c.edx = c.esp;  // 005382B5 lea edx, [esp]
    Push(c, c.edx);  // 005382B8 push edx
    c.eax = c.esp + 0x1Cu;  // 005382B9 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005382BD push eax
    Push(c, c.ecx);  // 005382BE push ecx
    c.ecx = R32(c.ecx);  // 005382BF mov ecx, [ecx]
    c.eax = c.esp;  // 005382C1 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005382C3 mov [esp+0x10], esp
    Push(c, 0x534160u);  // 005382C7 push 0x534160
    Push(c, 0x0u);  // 005382CC push 0x00
    Push(c, 0x0u);  // 005382CE push 0x00
    Push(c, 0x0u);  // 005382D0 push 0x00
    Push(c, 0x0u);  // 005382D2 push 0x00
    W32(c.eax, c.ecx);  // 005382D4 mov [eax], ecx
    CallAt(c, 0x005654A0, 0x005382DB);  // 005382D6 call 0x005654A0
    c.eax = R32(0x921E04u);  // 005382DB mov eax, [0x00921E04]
    c.esp = c.esp + 0x20u;  // 005382E0 add esp, 0x20
    if (c.eax != 0) {  // 005382E5 jz 0x005382EC
        c.eax = c.eax + 0x4u;  // 005382E7 add eax, 0x04
        goto loc_005382EE;  // 005382EA jmp 0x005382EE
    }
    c.eax = 0u;  // 005382EC xor eax, eax
loc_005382EE:
    c.ecx = R32(c.esp);  // 005382EE mov ecx, [esp]
    ua = c.ecx;
    c.eax = R32(c.eax);  // 005382F3 mov eax, [eax]
    if (ua != 0) {  // 005382F5 jz 0x005382FC
        c.ecx = c.ecx + 0x6u;  // 005382F7 add ecx, 0x06
        goto loc_005382FE;  // 005382FA jmp 0x005382FE
    }
    c.ecx = 0u;  // 005382FC xor ecx, ecx
loc_005382FE:
    Push(c, c.ecx);  // 005382FE push ecx
    Push(c, c.ecx);  // 005382FF push ecx
    c.ecx = c.esp;  // 00538300 mov ecx, esp
    W32(c.ecx, c.eax);  // 00538302 mov [ecx], eax
    CallAt(c, 0x0011E750, 0x00538309);  // 00538304 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00538309 add esp, 0x08
    c.ecx = c.esp;  // 0053830C lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0053830F mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053831C);  // 00538317 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0053831C mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00538320 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00538327 add esp, 0x14
    return Ret(c);  // 0053832A ret
}

// BroLvl_kassrine_GetOrigin_ScrEnt_GetOrigin (0053A1D0): calls the script interface's ScrEnt_GetOrigin (4 times), ScrCall_ScrEnt_GetOrigin, BroLvl_kassrine_ScrIface_Jump9E8_ScriptKeyTable_Find; sets to 1 the byte +0x923 of an object it holds (the level object for a notify)
void BroLvl_kassrine_GetOrigin_ScrEnt_GetOrigin(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x18u;  // 0053A1D0 sub esp, 0x18
    c.eax = R32(0x921E04u);  // 0053A1D3 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x924u);  // 0053A1D8 mov ecx, [eax+0x924]
    Push(c, c.ecx);  // 0053A1DE push ecx
    c.edx = c.esp + 0x10u;  // 0053A1DF lea edx, [esp+0x10]
    Push(c, c.edx);  // 0053A1E3 push edx
    CallAt(c, R32(0x922B20u), 0x0053A1EA);  // 0053A1E4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0053A1EA mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0053A1EC mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0053A1EF mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x7F7BF8u));  // 0053A1F2 movss xmm0, dword ptr [0x007F7BF8]
    c.esp = c.esp + 0x8u;  // 0053A1FA add esp, 0x08
    W32(c.esp, c.ecx);  // 0053A1FD mov [esp], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp);
    W32(c.esp + 0x4u, c.edx);  // 0053A204 mov [esp+0x04], edx
    W32(c.esp + 0x8u, c.eax);  // 0053A208 mov [esp+0x08], eax
    if (fa > fb) {  // 0053A20C jbe 0x0053A21B
        c.ecx = R32(0x921E04u);  // 0053A20E mov ecx, [0x00921E04]
        W8(c.ecx + 0x923u, uint8_t(0x1u));  // 0053A214 mov byte ptr [ecx+0x923], 0x01
    }
    c.edx = R32(0x921E04u);  // 0053A21B mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x924u);  // 0053A221 mov eax, [edx+0x924]
    Push(c, c.eax);  // 0053A227 push eax
    c.ecx = c.esp + 0x10u;  // 0053A228 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0053A22C push ecx
    CallAt(c, R32(0x922B20u), 0x0053A233);  // 0053A22D call [0x00922B20]
    c.edx = R32(c.eax);  // 0053A233 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0053A235 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(0x802C64u));  // 0053A238 movss xmm0, dword ptr [0x00802C64]
    W32(c.esp + 0x8u, c.edx);  // 0053A240 mov [esp+0x08], edx
    c.edx = R32(c.eax + 0x8u);  // 0053A244 mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0053A247 add esp, 0x08
    fa = c.xmm[0].f[0]; fb = F(c.esp);
    W32(c.esp + 0x4u, c.ecx);  // 0053A24E mov [esp+0x04], ecx
    W32(c.esp + 0x8u, c.edx);  // 0053A252 mov [esp+0x08], edx
    if (fa > fb) {  // 0053A256 jbe 0x0053A26F
        Push(c, c.ecx);  // 0053A258 push ecx
        c.eax = c.esp;  // 0053A259 mov eax, esp
        W32(c.eax, 0x19u);  // 0053A25B mov dword ptr [eax], 0x19
        Push(c, c.ecx);  // 0053A261 push ecx
        c.eax = c.esp;  // 0053A262 mov eax, esp
        W32(c.eax, 0x28u);  // 0053A264 mov dword ptr [eax], 0x28
        goto loc_0053A345;  // 0053A26A jmp 0x0053A345
    }
    c.eax = R32(0x921E04u);  // 0053A26F mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x924u);  // 0053A274 mov ecx, [eax+0x924]
    Push(c, c.ecx);  // 0053A27A push ecx
    c.edx = c.esp + 0x10u;  // 0053A27B lea edx, [esp+0x10]
    Push(c, c.edx);  // 0053A27F push edx
    CallAt(c, R32(0x922B20u), 0x0053A286);  // 0053A280 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0053A286 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0053A288 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0053A28B mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x83F27Cu));  // 0053A28E movss xmm0, dword ptr [0x0083F27C]
    c.esp = c.esp + 0x8u;  // 0053A296 add esp, 0x08
    W32(c.esp, c.ecx);  // 0053A299 mov [esp], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp);
    W32(c.esp + 0x4u, c.edx);  // 0053A2A0 mov [esp+0x04], edx
    W32(c.esp + 0x8u, c.eax);  // 0053A2A4 mov [esp+0x08], eax
    if (fa > fb) {  // 0053A2A8 jbe 0x0053A2C1
        Push(c, c.ecx);  // 0053A2AA push ecx
        c.eax = c.esp;  // 0053A2AB mov eax, esp
        W32(c.eax, 0x19u);  // 0053A2AD mov dword ptr [eax], 0x19
        Push(c, c.ecx);  // 0053A2B3 push ecx
        c.eax = c.esp;  // 0053A2B4 mov eax, esp
        W32(c.eax, 0x14u);  // 0053A2B6 mov dword ptr [eax], 0x14
        goto loc_0053A345;  // 0053A2BC jmp 0x0053A345
    }
    c.eax = R32(0x921E04u);  // 0053A2C1 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x924u);  // 0053A2C6 mov ecx, [eax+0x924]
    Push(c, c.ecx);  // 0053A2CC push ecx
    c.edx = c.esp + 0x10u;  // 0053A2CD lea edx, [esp+0x10]
    Push(c, c.edx);  // 0053A2D1 push edx
    CallAt(c, R32(0x922B20u), 0x0053A2D8);  // 0053A2D2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0053A2D8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0053A2DA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0053A2DD mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x83EB9Cu));  // 0053A2E0 movss xmm0, dword ptr [0x0083EB9C]
    c.esp = c.esp + 0x8u;  // 0053A2E8 add esp, 0x08
    W32(c.esp, c.ecx);  // 0053A2EB mov [esp], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp);
    W32(c.esp + 0x4u, c.edx);  // 0053A2F2 mov [esp+0x04], edx
    W32(c.esp + 0x8u, c.eax);  // 0053A2F6 mov [esp+0x08], eax
    if (fa > fb) {  // 0053A2FA jbe 0x0053A310
        Push(c, c.ecx);  // 0053A2FC push ecx
        c.eax = c.esp;  // 0053A2FD mov eax, esp
        W32(c.eax, 0x19u);  // 0053A2FF mov dword ptr [eax], 0x19
        Push(c, c.ecx);  // 0053A305 push ecx
        c.eax = c.esp;  // 0053A306 mov eax, esp
        W32(c.eax, 0xCu);  // 0053A308 mov dword ptr [eax], 0x0C
        goto loc_0053A345;  // 0053A30E jmp 0x0053A345
    }
    c.ecx = R32(0x921E04u);  // 0053A310 mov ecx, [0x00921E04]
    c.eax = c.esp + 0xCu;  // 0053A316 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0053A31A push eax
    c.ecx = c.ecx + 0x924u;  // 0053A31B add ecx, 0x924
    CallAt(c, 0x00119DA0, 0x0053A326);  // 0053A321 call 0x00119DA0
    LoadSS(c, 0, R32(0x7F7BF8u));  // 0053A326 movss xmm0, dword ptr [0x007F7BF8]
    if (!(c.xmm[0].f[0] > F(c.eax))) goto loc_0053A35E;  // 0053A331 jbe 0x0053A35E
    Push(c, c.ecx);  // 0053A333 push ecx
    c.eax = c.esp;  // 0053A334 mov eax, esp
    W32(c.eax, 0x19u);  // 0053A336 mov dword ptr [eax], 0x19
    Push(c, c.ecx);  // 0053A33C push ecx
    c.eax = c.esp;  // 0053A33D mov eax, esp
    W32(c.eax, 0x9u);  // 0053A33F mov dword ptr [eax], 0x09
loc_0053A345:
    Push(c, c.ecx);  // 0053A345 push ecx
    c.ecx = R32(0x921E04u);  // 0053A346 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x924u);  // 0053A34C mov edx, [ecx+0x924]
    c.eax = c.esp;  // 0053A352 mov eax, esp
    W32(c.eax, c.edx);  // 0053A354 mov [eax], edx
    CallAt(c, 0x005394F0, 0x0053A35B);  // 0053A356 call 0x005394F0
    c.esp = c.esp + 0xCu;  // 0053A35B add esp, 0x0C
loc_0053A35E:
    c.esp = c.esp + 0x18u;  // 0053A35E add esp, 0x18
    return Ret(c);  // 0053A361 ret
}

// BroLvl_kassrine_GetEntArray_EndOn_ev03_first_house_raid_start (00540DD0): calls the script interface's GScr_GetEntArray ("ev03_first_house_raid_start"), the script interface's Scr_EndOn, the script interface's GScr_GetEntArray ("ev03_first_house_cleared", "axis"), 0x1A81B0, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, Scr_Free; sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kassrine_GetEntArray_EndOn_ev03_first_house_raid_start(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00540DD0 push 0xFFFFFFFF
    Push(c, 0x34A5D0u);  // 00540DD2 push 0x34A5D0
    c.eax = R32(c.fs_base);  // 00540DD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00540DDD push eax
    W32(c.fs_base, c.esp);  // 00540DDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00540DE5 sub esp, 0x1C
    Push(c, c.esi);  // 00540DE8 push esi
    Push(c, c.edi);  // 00540DE9 push edi
    c.esi = 0u;  // 00540DEA xor esi, esi
    Push(c, 0x8038C4u);  // 00540DEC push 0x8038C4
    c.ecx = c.esp + 0xCu;  // 00540DF1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.esi);  // 00540DF5 mov [esp+0x10], esi
    CallAt(c, 0x0011EB50, 0x00540DFE);  // 00540DF9 call 0x0011EB50
    Push(c, c.esi);  // 00540DFE push esi
    Push(c, c.esi);  // 00540DFF push esi
    Push(c, c.esi);  // 00540E00 push esi
    c.eax = c.esp + 0x14u;  // 00540E01 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00540E05 push 0xD786B4C
    Push(c, c.eax);  // 00540E0A push eax
    W32(c.esp + 0x40u, c.esi);  // 00540E0B mov [esp+0x40], esi
    CallAt(c, R32(0x9221C4u), 0x00540E15);  // 00540E0F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00540E15 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00540E18 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 00540E1C mov edi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00540E1E mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00540E2B);  // 00540E26 call 0x0011D640
    Push(c, 0xE2A210CFu);  // 00540E2B push 0xE2A210CF
    Push(c, c.edi);  // 00540E30 push edi
    CallAt(c, R32(0x922188u), 0x00540E37);  // 00540E31 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00540E37 add esp, 0x08
    W32(c.esp + 0x18u, c.esi);  // 00540E3A mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.esi);  // 00540E3E mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 00540E42 mov [esp+0x20], esi
    Push(c, 0x8038A8u);  // 00540E46 push 0x8038A8
    c.ecx = c.esp + 0xCu;  // 00540E4B lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, 0x1u);  // 00540E4F mov dword ptr [esp+0x30], 0x01
    CallAt(c, 0x0011EB50, 0x00540E5C);  // 00540E57 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 00540E5C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00540E60 push ecx
    Push(c, c.ecx);  // 00540E61 push ecx
    c.ecx = c.esp;  // 00540E62 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00540E64 mov [esp+0x18], esp
    Push(c, 0x83208Cu);  // 00540E68 push 0x83208C
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00540E6D mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011EB50, 0x00540E77);  // 00540E72 call 0x0011EB50
    Push(c, c.ecx);  // 00540E77 push ecx
    W32(c.esp + 0x20u, c.esp);  // 00540E78 mov [esp+0x20], esp
    c.edi = c.esp;  // 00540E7C mov edi, esp
    Push(c, c.esi);  // 00540E7E push esi
    Push(c, c.esi);  // 00540E7F push esi
    Push(c, c.esi);  // 00540E80 push esi
    c.edx = c.esp + 0x20u;  // 00540E81 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00540E85 push 0xD786B4C
    Push(c, c.edx);  // 00540E8A push edx
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 00540E8B mov byte ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x9221C4u), 0x00540E96);  // 00540E90 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00540E96 add esp, 0x14
    W32(c.edi, c.eax);  // 00540E99 mov [edi], eax
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00540E9B mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x001A81B0, 0x00540EA5);  // 00540EA0 call 0x001A81B0
    c.esp = c.esp + 0xCu;  // 00540EA5 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00540EA8 lea ecx, [esp+0x08]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00540EAC mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x00540EB6);  // 00540EB1 call 0x0011D640
    Push(c, c.ecx);  // 00540EB6 push ecx
    c.ecx = c.esp;  // 00540EB7 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00540EB9 mov [esp+0x18], esp
    Push(c, 0x8038A4u);  // 00540EBD push 0x8038A4
    CallAt(c, 0x0011EB50, 0x00540EC7);  // 00540EC2 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 00540EC7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00540ECB push eax
    CallAt(c, 0x001AA3B0, 0x00540ED1);  // 00540ECC call 0x001AA3B0
    c.ecx = R32(c.eax);  // 00540ED1 mov ecx, [eax]
    c.edx = R32(0x921E04u);  // 00540ED3 mov edx, [0x00921E04]
    W32(c.esp + 0x14u, c.ecx);  // 00540ED9 mov [esp+0x14], ecx
    c.eax = R32(c.edx + 0x7F8u);  // 00540EDD mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x14u;  // 00540EE3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00540EE7 push ecx
    Push(c, c.eax);  // 00540EE8 push eax
    CallAt(c, R32(0x922618u), 0x00540EEF);  // 00540EE9 call [0x00922618]
    c.eax = R32(c.esp + 0x28u);  // 00540EEF mov eax, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 00540EF3 add esp, 0x10
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00540EF6 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (c.eax != c.esi) {  // 00540F00 jz 0x00540F0B
        Push(c, c.eax);  // 00540F02 push eax
        CallAt(c, 0x002F5E10, 0x00540F08);  // 00540F03 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00540F08 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 00540F0B mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00540F0F pop edi
    W32(c.fs_base, c.ecx);  // 00540F10 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00540F17 pop esi
    c.esp = c.esp + 0x28u;  // 00540F18 add esp, 0x28
    return Ret(c);  // 00540F1B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005326B0) { decomp::BroLvl_kassrine_DetachEx_WaitTill_tag_weapon_right(ctx); }
DECOMP_FUNC(005333B0) { decomp::BroLvl_kassrine_EndOn_GetOrigin_KAS_E05LAC_DEN_Thisway(ctx); }
DECOMP_FUNC(00535AE0) { decomp::BroLvl_kassrine_Wait_GetNode_targetname(ctx); }
DECOMP_FUNC(00536330) { decomp::BroLvl_kassrine_EndOn_WaitTill_targetname(ctx); }
DECOMP_FUNC(00538220) { decomp::BroLvl_kasserine_OverwatchReached(ctx); }
DECOMP_FUNC(0053A1D0) { decomp::BroLvl_kassrine_GetOrigin_ScrEnt_GetOrigin(ctx); }
DECOMP_FUNC(00540DD0) { decomp::BroLvl_kassrine_GetEntArray_EndOn_ev03_first_house_raid_start(ctx); }
