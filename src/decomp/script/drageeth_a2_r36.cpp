// script / DRAGEETH mission section, agent 2 round 36: drageeth level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_drageeth_EndOn_ScrSentient_SetFloat_18 (0078FA70): calls the script interface's Scr_EndOn, the script interface's ScrSentient_SetFloat_18, the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's GScr_PlaySound, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's GScr_IsAlive, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage
void BroLvl_drageeth_EndOn_ScrSentient_SetFloat_18(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 0078FA70 sub esp, 0x18
    Push(c, c.esi);  // 0078FA73 push esi
    c.esi = R32(c.esp + 0x20u);  // 0078FA74 mov esi, [esp+0x20]
    Push(c, 0x6730AE8u);  // 0078FA78 push 0x6730AE8
    Push(c, c.esi);  // 0078FA7D push esi
    CallAt(c, R32(0x922188u), 0x0078FA84);  // 0078FA7E call [0x00922188]
    Push(c, 0x41200000u);  // 0078FA84 push 0x41200000
    Push(c, c.esi);  // 0078FA89 push esi
    CallAt(c, R32(0x922DF4u), 0x0078FA90);  // 0078FA8A call [0x00922DF4]
    c.eax = c.esp + 0x34u;  // 0078FA90 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0078FA94 push eax
    Push(c, c.esi);  // 0078FA95 push esi
    CallAt(c, R32(0x922688u), 0x0078FA9C);  // 0078FA96 call [0x00922688]
    c.esp = c.esp + 0x18u;  // 0078FA9C add esp, 0x18
    c.eax = 0x32304Cu;  // 0078FA9F mov eax, 0x32304C
    Push(c, c.eax);  // 0078FAA4 push eax
    Push(c, c.ecx);  // 0078FAA5 push ecx
    c.eax = c.esp;  // 0078FAA6 mov eax, esp
    W32(c.eax, c.esi);  // 0078FAA8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0078FAAF);  // 0078FAAA call 0x0011E570
    c.ecx = R32(0x9220D8u);  // 0078FAAF mov ecx, [0x009220D8]
    Push(c, 0x0u);  // 0078FAB5 push 0x00
    Push(c, 0x0u);  // 0078FAB7 push 0x00
    Push(c, 0x0u);  // 0078FAB9 push 0x00
    c.ecx = c.ecx + 0x6E8u;  // 0078FABB add ecx, 0x6E8
    Push(c, c.ecx);  // 0078FAC1 push ecx
    Push(c, c.esi);  // 0078FAC2 push esi
    CallAt(c, R32(0x9221DCu), 0x0078FAC9);  // 0078FAC3 call [0x009221DC]
    c.edx = c.esp + 0x2Cu;  // 0078FAC9 lea edx, [esp+0x2C]
    Push(c, c.esi);  // 0078FACD push esi
    Push(c, c.edx);  // 0078FACE push edx
    CallAt(c, R32(0x922B20u), 0x0078FAD5);  // 0078FACF call [0x00922B20]
    c.ecx = R32(c.eax);  // 0078FAD5 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0078FAD7 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0078FADB mov edx, [eax+0x04]
    Push(c, 0x3F800000u);  // 0078FADE push 0x3F800000
    Push(c, 0x43FA8000u);  // 0078FAE3 push 0x43FA8000
    W32(c.esp + 0x34u, c.edx);  // 0078FAE8 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0078FAEC mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 0078FAEF lea ecx, [esp+0x30]
    Push(c, 0x43FA0000u);  // 0078FAF3 push 0x43FA0000
    Push(c, c.ecx);  // 0078FAF8 push ecx
    W32(c.esp + 0x40u, c.eax);  // 0078FAF9 mov [esp+0x40], eax
    CallAt(c, R32(0x922428u), 0x0078FB03);  // 0078FAFD call [0x00922428]
    Push(c, c.esi);  // 0078FB03 push esi
    CallAt(c, R32(0x922210u), 0x0078FB0A);  // 0078FB04 call [0x00922210]
    c.esp = c.esp + 0x38u;  // 0078FB0A add esp, 0x38
    if (c.eax != 0) {  // 0078FB0F jz 0x0078FB51
        LoadSS(c, 0, R32(0x922EB8u));  // 0078FB11 movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.esi);  // 0078FB19 push esi
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0078FB1A movss [esp+0x08], xmm0
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0078FB20 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0078FB26 movss [esp+0x10], xmm0
        CallAt(c, R32(0x922B90u), 0x0078FB32);  // 0078FB2C call [0x00922B90]
        c.esp = c.esp + 0x4u;  // 0078FB32 add esp, 0x04
        c.edx = c.esp + 0x4u;  // 0078FB35 lea edx, [esp+0x04]
        Push(c, c.edx);  // 0078FB39 push edx
        c.eax = c.eax + 0x64u;  // 0078FB3A add eax, 0x64
        Push(c, c.ecx);  // 0078FB3D push ecx
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0078FB3E cvtsi2ss xmm0, eax
        W32(c.esp, c.xmm[0].u[0]);  // 0078FB42 movss [esp], xmm0
        Push(c, c.esi);  // 0078FB47 push esi
        CallAt(c, R32(0x922558u), 0x0078FB4E);  // 0078FB48 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 0078FB4E add esp, 0x0C
    }
    c.esi = Pop(c);  // 0078FB51 pop esi
    c.esp = c.esp + 0x18u;  // 0078FB52 add esp, 0x18
    return Ret(c);  // 0078FB55 ret
}

// BroLvl_drageeth_EndOn_ScrSentient_SetFloat_18_78FEB0 (0078FEB0): calls the script interface's Scr_EndOn, the script interface's ScrSentient_SetFloat_18, the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's GScr_PlaySound, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's GScr_IsAlive, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage (the same code as BroLvl_drageeth_EndOn_ScrSentient_SetFloat_18, 0x0078FA70, of DRAGEETH)
void BroLvl_drageeth_EndOn_ScrSentient_SetFloat_18_78FEB0(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 0078FEB0 sub esp, 0x18
    Push(c, c.esi);  // 0078FEB3 push esi
    c.esi = R32(c.esp + 0x20u);  // 0078FEB4 mov esi, [esp+0x20]
    Push(c, 0x6730AE8u);  // 0078FEB8 push 0x6730AE8
    Push(c, c.esi);  // 0078FEBD push esi
    CallAt(c, R32(0x922188u), 0x0078FEC4);  // 0078FEBE call [0x00922188]
    Push(c, 0x41200000u);  // 0078FEC4 push 0x41200000
    Push(c, c.esi);  // 0078FEC9 push esi
    CallAt(c, R32(0x922DF4u), 0x0078FED0);  // 0078FECA call [0x00922DF4]
    c.eax = c.esp + 0x34u;  // 0078FED0 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0078FED4 push eax
    Push(c, c.esi);  // 0078FED5 push esi
    CallAt(c, R32(0x922688u), 0x0078FEDC);  // 0078FED6 call [0x00922688]
    c.esp = c.esp + 0x18u;  // 0078FEDC add esp, 0x18
    c.eax = 0x32304Cu;  // 0078FEDF mov eax, 0x32304C
    Push(c, c.eax);  // 0078FEE4 push eax
    Push(c, c.ecx);  // 0078FEE5 push ecx
    c.eax = c.esp;  // 0078FEE6 mov eax, esp
    W32(c.eax, c.esi);  // 0078FEE8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0078FEEF);  // 0078FEEA call 0x0011E570
    c.ecx = R32(0x9220D8u);  // 0078FEEF mov ecx, [0x009220D8]
    Push(c, 0x0u);  // 0078FEF5 push 0x00
    Push(c, 0x0u);  // 0078FEF7 push 0x00
    Push(c, 0x0u);  // 0078FEF9 push 0x00
    c.ecx = c.ecx + 0x6E8u;  // 0078FEFB add ecx, 0x6E8
    Push(c, c.ecx);  // 0078FF01 push ecx
    Push(c, c.esi);  // 0078FF02 push esi
    CallAt(c, R32(0x9221DCu), 0x0078FF09);  // 0078FF03 call [0x009221DC]
    c.edx = c.esp + 0x2Cu;  // 0078FF09 lea edx, [esp+0x2C]
    Push(c, c.esi);  // 0078FF0D push esi
    Push(c, c.edx);  // 0078FF0E push edx
    CallAt(c, R32(0x922B20u), 0x0078FF15);  // 0078FF0F call [0x00922B20]
    c.ecx = R32(c.eax);  // 0078FF15 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0078FF17 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0078FF1B mov edx, [eax+0x04]
    Push(c, 0x3F800000u);  // 0078FF1E push 0x3F800000
    Push(c, 0x43FA8000u);  // 0078FF23 push 0x43FA8000
    W32(c.esp + 0x34u, c.edx);  // 0078FF28 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0078FF2C mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 0078FF2F lea ecx, [esp+0x30]
    Push(c, 0x43FA0000u);  // 0078FF33 push 0x43FA0000
    Push(c, c.ecx);  // 0078FF38 push ecx
    W32(c.esp + 0x40u, c.eax);  // 0078FF39 mov [esp+0x40], eax
    CallAt(c, R32(0x922428u), 0x0078FF43);  // 0078FF3D call [0x00922428]
    Push(c, c.esi);  // 0078FF43 push esi
    CallAt(c, R32(0x922210u), 0x0078FF4A);  // 0078FF44 call [0x00922210]
    c.esp = c.esp + 0x38u;  // 0078FF4A add esp, 0x38
    if (c.eax != 0) {  // 0078FF4F jz 0x0078FF91
        LoadSS(c, 0, R32(0x922EB8u));  // 0078FF51 movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.esi);  // 0078FF59 push esi
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0078FF5A movss [esp+0x08], xmm0
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0078FF60 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0078FF66 movss [esp+0x10], xmm0
        CallAt(c, R32(0x922B90u), 0x0078FF72);  // 0078FF6C call [0x00922B90]
        c.esp = c.esp + 0x4u;  // 0078FF72 add esp, 0x04
        c.edx = c.esp + 0x4u;  // 0078FF75 lea edx, [esp+0x04]
        Push(c, c.edx);  // 0078FF79 push edx
        c.eax = c.eax + 0x64u;  // 0078FF7A add eax, 0x64
        Push(c, c.ecx);  // 0078FF7D push ecx
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0078FF7E cvtsi2ss xmm0, eax
        W32(c.esp, c.xmm[0].u[0]);  // 0078FF82 movss [esp], xmm0
        Push(c, c.esi);  // 0078FF87 push esi
        CallAt(c, R32(0x922558u), 0x0078FF8E);  // 0078FF88 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 0078FF8E add esp, 0x0C
    }
    c.esi = Pop(c);  // 0078FF91 pop esi
    c.esp = c.esp + 0x18u;  // 0078FF92 add esp, 0x18
    return Ret(c);  // 0078FF95 ret
}

// BroLvl_drageeth_ScrWait_NotifyName_PlaySound_Front_Tank_explo (007937D0): calls ScrWait_NotifyName ("Front Tank explo"), the script interface's GScr_PlaySound ("artillery_snow"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_dragons_teeth_UsPlaneFlyover; in an SEH frame, its script strings released
void BroLvl_drageeth_ScrWait_NotifyName_PlaySound_Front_Tank_explo(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007937D0 push 0xFFFFFFFF
    Push(c, 0x36A029u);  // 007937D2 push 0x36A029
    c.eax = R32(c.fs_base);  // 007937D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007937DD push eax
    W32(c.fs_base, c.esp);  // 007937DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 007937E5 push ecx
    Push(c, c.esi);  // 007937E6 push esi
    Push(c, 0x822570u);  // 007937E7 push 0x822570
    Push(c, c.ecx);  // 007937EC push ecx
    c.ecx = R32(0x9220D8u);  // 007937ED mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x914u);  // 007937F3 mov edx, [ecx+0x914]
    c.eax = c.esp;  // 007937F9 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007937FB mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 007937FF mov [eax], edx
    CallAt(c, 0x0011E750, 0x00793806);  // 00793801 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00793806 add esp, 0x08
    Push(c, 0x821284u);  // 00793809 push 0x821284
    c.ecx = c.esp + 0x8u;  // 0079380E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00793817);  // 00793812 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 00793817 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x8A4u);  // 0079381C mov eax, [eax+0x8A4]
    Push(c, 0x0u);  // 00793822 push 0x00
    Push(c, 0x0u);  // 00793824 push 0x00
    Push(c, 0x0u);  // 00793826 push 0x00
    c.ecx = c.esp + 0x10u;  // 00793828 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0079382C push ecx
    Push(c, c.eax);  // 0079382D push eax
    W32(c.esp + 0x24u, 0x0u);  // 0079382E mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221DCu), 0x0079383C);  // 00793836 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079383C add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0079383F lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00793843 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00793850);  // 0079384B call 0x0011D640
    c.edx = R32(0x9220D8u);  // 00793850 mov edx, [0x009220D8]
    c.esi = R32(c.edx + 0x8A4u);  // 00793856 mov esi, [edx+0x8A4]
    Push(c, 0xCu);  // 0079385C push 0x0C
    CallAt(c, R32(0x922928u), 0x00793864);  // 0079385E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00793864 add esp, 0x04
    if (c.eax != 0) {  // 00793869 jz 0x0079387D
        W32(c.eax, 0x7F5BA0u);  // 0079386B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x790AC0u);  // 00793871 mov dword ptr [eax+0x04], 0x790AC0
        W32(c.eax + 0x8u, c.esi);  // 00793878 mov [eax+0x08], esi
        goto loc_0079387F;  // 0079387B jmp 0x0079387F
    }
    c.eax = 0u;  // 0079387D xor eax, eax
loc_0079387F:
    Push(c, 0x0u);  // 0079387F push 0x00
    Push(c, c.eax);  // 00793881 push eax
    Push(c, c.esi);  // 00793882 push esi
    Push(c, 0x0u);  // 00793883 push 0x00
    Push(c, 0x0u);  // 00793885 push 0x00
    Push(c, 0x0u);  // 00793887 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079388F);  // 00793889 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079388F mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 00793894 add esp, 0x18
    if (c.eax != 0) {  // 00793899 jz 0x007938A0
        c.eax = c.eax + 0x4u;  // 0079389B add eax, 0x04
        goto loc_007938A2;  // 0079389E jmp 0x007938A2
    }
    c.eax = 0u;  // 007938A0 xor eax, eax
loc_007938A2:
    c.esi = R32(c.eax);  // 007938A2 mov esi, [eax]
    Push(c, 0xCu);  // 007938A4 push 0x0C
    CallAt(c, R32(0x922928u), 0x007938AC);  // 007938A6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007938AC add esp, 0x04
    if (c.eax != 0) {  // 007938B1 jz 0x007938C5
        W32(c.eax, 0x7F5BA0u);  // 007938B3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x790200u);  // 007938B9 mov dword ptr [eax+0x04], 0x790200
        W32(c.eax + 0x8u, c.esi);  // 007938C0 mov [eax+0x08], esi
        goto loc_007938C7;  // 007938C3 jmp 0x007938C7
    }
    c.eax = 0u;  // 007938C5 xor eax, eax
loc_007938C7:
    Push(c, 0x0u);  // 007938C7 push 0x00
    Push(c, c.eax);  // 007938C9 push eax
    Push(c, c.esi);  // 007938CA push esi
    Push(c, 0x0u);  // 007938CB push 0x00
    Push(c, 0x0u);  // 007938CD push 0x00
    Push(c, 0x0u);  // 007938CF push 0x00
    CallAt(c, R32(0x92216Cu), 0x007938D7);  // 007938D1 call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 007938D7 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 007938DB add esp, 0x18
    W32(c.fs_base, c.ecx);  // 007938DE mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007938E5 pop esi
    c.esp = c.esp + 0x10u;  // 007938E6 add esp, 0x10
    return Ret(c);  // 007938E9 ret
}

// BroLvl_drageeth_PrintScriptMessageB_PlaySoundWithNotify_Where_are_our_reinforcements (0079AC30): calls BroLvl_drageeth_PrintScriptMessageB ("Where are our reinforcements?!", "dialogue"), the script interface's GScr_PlaySoundWithNotify ("BUC_E17L01_KEL_WhereAreOu"), Scr_WaitTill; in an SEH frame, its script strings released
void BroLvl_drageeth_PrintScriptMessageB_PlaySoundWithNotify_Where_are_our_reinforcements(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0079AC30 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0079AC36 push 0xFFFFFFFF
    Push(c, 0x36A853u);  // 0079AC38 push 0x36A853
    Push(c, c.eax);  // 0079AC3D push eax
    c.eax = R32(0x9220D8u);  // 0079AC3E mov eax, [0x009220D8]
    W32(c.fs_base, c.esp);  // 0079AC43 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x944u);  // 0079AC4A mov ecx, [eax+0x944]
    c.esp = c.esp - 0xCu;  // 0079AC50 sub esp, 0x0C
    if (c.ecx != 0x1u) {  // 0079AC56 jz 0x0079AD38
        LoadSS(c, 0, R32(0x83EBA8u));  // 0079AC5C movss xmm0, dword ptr [0x0083EBA8]
        Push(c, c.ecx);  // 0079AC64 push ecx
        W32(c.esp + 0x8u, c.esp);  // 0079AC65 mov [esp+0x08], esp
        c.eax = c.esp;  // 0079AC69 mov eax, esp
        Push(c, c.ecx);  // 0079AC6B push ecx
        c.ecx = c.esp;  // 0079AC6C mov ecx, esp
        W32(c.esp + 0xCu, c.esp);  // 0079AC6E mov [esp+0x0C], esp
        Push(c, 0x822C10u);  // 0079AC72 push 0x822C10
        W32(c.eax, c.xmm[0].u[0]);  // 0079AC77 movss [eax], xmm0
        CallAt(c, 0x0011EB50, 0x0079AC80);  // 0079AC7B call 0x0011EB50
        Push(c, c.ecx);  // 0079AC80 push ecx
        c.ecx = c.esp;  // 0079AC81 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0079AC83 mov [esp+0x14], esp
        Push(c, 0x81093Cu);  // 0079AC87 push 0x81093C
        W32(c.esp + 0x24u, 0x0u);  // 0079AC8C mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x0011EB50, 0x0079AC99);  // 0079AC94 call 0x0011EB50
        Push(c, c.ecx);  // 0079AC99 push ecx
        c.ecx = R32(0x9220D8u);  // 0079AC9A mov ecx, [0x009220D8]
        c.edx = R32(c.ecx + 0x840u);  // 0079ACA0 mov edx, [ecx+0x840]
        c.eax = c.esp;  // 0079ACA6 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0079ACA8 mov [esp+0x18], esp
        W32(c.eax, c.edx);  // 0079ACAC mov [eax], edx
        W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0079ACAE mov dword ptr [esp+0x24], 0xFFFFFFFF
        CallAt(c, 0x00797F50, 0x0079ACBB);  // 0079ACB6 call 0x00797F50
        c.esp = c.esp + 0x10u;  // 0079ACBB add esp, 0x10
        Push(c, 0x822BF4u);  // 0079ACBE push 0x822BF4
        c.ecx = c.esp + 0x4u;  // 0079ACC3 lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x0079ACCC);  // 0079ACC7 call 0x0011EB50
        c.eax = R32(0x9220D8u);  // 0079ACCC mov eax, [0x009220D8]
        c.eax = R32(c.eax + 0x840u);  // 0079ACD1 mov eax, [eax+0x840]
        Push(c, 0x0u);  // 0079ACD7 push 0x00
        Push(c, 0xC569A492u);  // 0079ACD9 push 0xC569A492
        c.ecx = c.esp + 0x8u;  // 0079ACDE lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0079ACE2 push ecx
        Push(c, c.eax);  // 0079ACE3 push eax
        W32(c.esp + 0x24u, 0x1u);  // 0079ACE4 mov dword ptr [esp+0x24], 0x01
        CallAt(c, R32(0x92220Cu), 0x0079ACF2);  // 0079ACEC call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 0079ACF2 add esp, 0x10
        c.ecx = c.esp;  // 0079ACF5 lea ecx, [esp]
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0079ACF8 mov dword ptr [esp+0x14], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0079AD05);  // 0079AD00 call 0x0011D640
        c.edx = R32(0x9220D8u);  // 0079AD05 mov edx, [0x009220D8]
        c.eax = 0xC569A492u;  // 0079AD0B mov eax, 0xC569A492
        Push(c, c.eax);  // 0079AD10 push eax
        Push(c, c.ecx);  // 0079AD11 push ecx
        c.ecx = R32(c.edx + 0x840u);  // 0079AD12 mov ecx, [edx+0x840]
        c.eax = c.esp;  // 0079AD18 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0079AD1A mov [esp+0x10], esp
        W32(c.eax, c.ecx);  // 0079AD1E mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0079AD25);  // 0079AD20 call 0x0011E570
        c.edx = R32(0x9220D8u);  // 0079AD25 mov edx, [0x009220D8]
        c.esp = c.esp + 0x8u;  // 0079AD2B add esp, 0x08
        W32(c.edx + 0x944u, 0x1u);  // 0079AD2E mov dword ptr [edx+0x944], 0x01
    }
    c.ecx = R32(c.esp + 0xCu);  // 0079AD38 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0079AD3C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0079AD43 add esp, 0x18
    return Ret(c);  // 0079AD46 ret
}

// Bro_dragons_teeth_anim__AtBridgeBase (0079AFC0): calls Scr_HashName ("dragons_teeth_anim::AtBridgeBase"), the script interface's GScr_GetEntVar, BroLvl_drageeth_PrintScriptMessageB ("Go!  Go!  Go!", "dialogue"), the script interface's GScr_PlaySoundWithNotify ("BUC_E17L07_DEL_GoGoGo"), Scr_WaitTill; in an SEH frame, its script strings released
void Bro_dragons_teeth_anim__AtBridgeBase(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079AFC0 push 0xFFFFFFFF
    Push(c, 0x36A8A1u);  // 0079AFC2 push 0x36A8A1
    c.eax = R32(c.fs_base);  // 0079AFC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079AFCD push eax
    W32(c.fs_base, c.esp);  // 0079AFCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0079AFD5 sub esp, 0x0C
    c.eax = c.esp + 0x4u;  // 0079AFD8 lea eax, [esp+0x04]
    Push(c, 0x822CDCu);  // 0079AFDC push 0x822CDC
    Push(c, c.eax);  // 0079AFE1 push eax
    CallAt(c, 0x0011D890, 0x0079AFE7);  // 0079AFE2 call 0x0011D890
    c.eax = R32(c.eax);  // 0079AFE7 mov eax, [eax]
    c.ecx = R32(c.esp + 0x24u);  // 0079AFE9 mov ecx, [esp+0x24]
    Push(c, c.eax);  // 0079AFED push eax
    Push(c, 0xE2A210CFu);  // 0079AFEE push 0xE2A210CF
    Push(c, c.ecx);  // 0079AFF3 push ecx
    CallAt(c, R32(0x9221C0u), 0x0079AFFA);  // 0079AFF4 call [0x009221C0]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0079AFFA movss xmm0, dword ptr [0x0083EBA8]
    c.esp = c.esp + 0x10u;  // 0079B002 add esp, 0x10
    W32(c.esp + 0x8u, c.esp);  // 0079B005 mov [esp+0x08], esp
    c.eax = c.esp;  // 0079B009 mov eax, esp
    Push(c, c.ecx);  // 0079B00B push ecx
    c.ecx = c.esp;  // 0079B00C mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0079B00E mov [esp+0x0C], esp
    Push(c, 0x822CCCu);  // 0079B012 push 0x822CCC
    W32(c.eax, c.xmm[0].u[0]);  // 0079B017 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0079B020);  // 0079B01B call 0x0011EB50
    Push(c, c.ecx);  // 0079B020 push ecx
    c.ecx = c.esp;  // 0079B021 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079B023 mov [esp+0x14], esp
    Push(c, 0x81093Cu);  // 0079B027 push 0x81093C
    W32(c.esp + 0x24u, 0x0u);  // 0079B02C mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x0079B039);  // 0079B034 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 0079B039 mov edx, [0x009220D8]
    Push(c, c.ecx);  // 0079B03F push ecx
    c.ecx = R32(c.edx + 0x914u);  // 0079B040 mov ecx, [edx+0x914]
    c.eax = c.esp;  // 0079B046 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079B048 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0079B04C mov [eax], ecx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0079B04E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x00797F50, 0x0079B05B);  // 0079B056 call 0x00797F50
    c.esp = c.esp + 0x10u;  // 0079B05B add esp, 0x10
    Push(c, 0x822CB4u);  // 0079B05E push 0x822CB4
    c.ecx = c.esp + 0x4u;  // 0079B063 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0079B06C);  // 0079B067 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 0079B06C mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x914u);  // 0079B072 mov eax, [edx+0x914]
    Push(c, 0x0u);  // 0079B078 push 0x00
    Push(c, 0xC569A492u);  // 0079B07A push 0xC569A492
    c.ecx = c.esp + 0x8u;  // 0079B07F lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079B083 push ecx
    Push(c, c.eax);  // 0079B084 push eax
    W32(c.esp + 0x24u, 0x1u);  // 0079B085 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x0079B093);  // 0079B08D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0079B093 add esp, 0x10
    c.ecx = c.esp;  // 0079B096 lea ecx, [esp]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0079B099 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079B0A6);  // 0079B0A1 call 0x0011D640
    c.edx = R32(0x9220D8u);  // 0079B0A6 mov edx, [0x009220D8]
    c.eax = 0xC569A492u;  // 0079B0AC mov eax, 0xC569A492
    Push(c, c.eax);  // 0079B0B1 push eax
    Push(c, c.ecx);  // 0079B0B2 push ecx
    c.ecx = R32(c.edx + 0x914u);  // 0079B0B3 mov ecx, [edx+0x914]
    c.eax = c.esp;  // 0079B0B9 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0079B0BB mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0079B0BF mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0079B0C6);  // 0079B0C1 call 0x0011E570
    c.ecx = R32(c.esp + 0x14u);  // 0079B0C6 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0079B0CA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 0079B0D1 add esp, 0x20
    return Ret(c);  // 0079B0D4 ret
}

// BroLvl_drageeth_StartThreadFunctor1_Wait_79BAB0 (0079BAB0): calls Scr_StartThreadFunctor1, Scr_Wait, ScrField_5E241A2A_IsDefined_DRAGEETH, ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, BroLvl_drageeth_SetupScriptedActor (the same code as BroLvl_troina_StartThreadFunctor1_Wait, 0x00679940, of TROINA)
void BroLvl_drageeth_StartThreadFunctor1_Wait_79BAB0(X86Context& c) {
    Push(c, c.ebx);  // 0079BAB0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0079BAB1 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 0079BAB5 push esi
    Push(c, c.edi);  // 0079BAB6 push edi
    Push(c, c.ecx);  // 0079BAB7 push ecx
    c.eax = c.esp;  // 0079BAB8 mov eax, esp
    Push(c, 0x793D40u);  // 0079BABA push 0x793D40
    Push(c, 0x0u);  // 0079BABF push 0x00
    Push(c, 0x0u);  // 0079BAC1 push 0x00
    Push(c, 0x0u);  // 0079BAC3 push 0x00
    Push(c, 0x0u);  // 0079BAC5 push 0x00
    W32(c.eax, c.ebx);  // 0079BAC7 mov [eax], ebx
    CallAt(c, 0x0011A910, 0x0079BACE);  // 0079BAC9 call 0x0011A910
    Push(c, 0x3DCCCCCDu);  // 0079BACE push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0079BAD8);  // 0079BAD3 call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 0079BAD8 add esp, 0x18
    c.eax = c.esp;  // 0079BADB mov eax, esp
    c.esi = c.esp + 0x14u;  // 0079BADD lea esi, [esp+0x14]
    W32(c.eax, c.ebx);  // 0079BAE1 mov [eax], ebx
    CallAt(c, 0x00798020, 0x0079BAE8);  // 0079BAE3 call 0x00798020
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0079BAE8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0079BAEA add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0079BB6C;  // 0079BAEF jz 0x0079BB6C
    c.esi = 0u;  // 0079BAF1 xor esi, esi
loc_0079BAF3:
    Push(c, c.ebx);  // 0079BAF3 push ebx
    CallAt(c, 0x0011DB20, 0x0079BAF9);  // 0079BAF4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0079BAF9 add esp, 0x04
    if (c.eax == 0) {  // 0079BAFE jnz 0x0079BB05
        c.eax = 0x922E94u;  // 0079BB00 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 0079BB05 push 0x5E241A2A
    c.ecx = c.eax;  // 0079BB0A mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0079BB11);  // 0079BB0C call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 0079BB11 mov eax, [eax+0x08]
    c.ecx = 0u;  // 0079BB14 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0079BB18 setl cl
    c.eax = c.ecx;  // 0079BB1B mov eax, ecx
    if (c.eax == 0) goto loc_0079BB6C;  // 0079BB1F jz 0x0079BB6C
    Push(c, c.ebx);  // 0079BB21 push ebx
    CallAt(c, 0x0011DB20, 0x0079BB27);  // 0079BB22 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0079BB27 add esp, 0x04
    if (c.eax == 0) {  // 0079BB2C jnz 0x0079BB33
        c.eax = 0x922E94u;  // 0079BB2E mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 0079BB33 push 0x5E241A2A
    c.ecx = c.eax;  // 0079BB38 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0079BB3F);  // 0079BB3A call 0x0045CD50
    c.edi = c.eax;  // 0079BB3F mov edi, eax
    if (c.esi >= R32(c.edi + 0x8u)) {  // 0079BB44 jb 0x0079BB55
        c.eax = c.esi + 0x1u;  // 0079BB46 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0079BB49 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0079BB4C push ecx
        Push(c, c.eax);  // 0079BB4D push eax
        c.ecx = c.edi;  // 0079BB4E mov ecx, edi
        CallAt(c, 0x00015A90, 0x0079BB55);  // 0079BB50 call 0x00015A90
    }
    c.edx = R32(c.edi);  // 0079BB55 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 0079BB57 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 0079BB5A mov eax, [eax]
    Push(c, c.ecx);  // 0079BB5C push ecx
    c.ecx = c.esp;  // 0079BB5D mov ecx, esp
    W32(c.ecx, c.eax);  // 0079BB5F mov [ecx], eax
    CallAt(c, 0x00793AF0, 0x0079BB66);  // 0079BB61 call 0x00793AF0
    c.esp = c.esp + 0x4u;  // 0079BB66 add esp, 0x04
    c.esi = c.esi + 1u;  // 0079BB69 inc esi
    goto loc_0079BAF3;  // 0079BB6A jmp 0x0079BAF3
loc_0079BB6C:
    c.edi = Pop(c);  // 0079BB6C pop edi
    c.esi = Pop(c);  // 0079BB6D pop esi
    c.ebx = Pop(c);  // 0079BB6E pop ebx
    return Ret(c);  // 0079BB6F ret
}

// BroLvl_drageeth_script_sound_HashScriptString (0079F3D0): calls ScrField_script_sound, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, ScrField_script_sound, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_PlaySound, Scr_WaitTill; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_drageeth_script_sound_HashScriptString(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0079F3D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0079F3D6 push 0xFFFFFFFF
    Push(c, 0x36ABEEu);  // 0079F3D8 push 0x36ABEE
    Push(c, c.eax);  // 0079F3DD push eax
    W32(c.fs_base, c.esp);  // 0079F3DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0079F3E5 sub esp, 0x10
    Push(c, c.ebx);  // 0079F3E8 push ebx
    Push(c, c.esi);  // 0079F3E9 push esi
    c.esi = R32(c.esp + 0x28u);  // 0079F3EA mov esi, [esp+0x28]
    Push(c, c.edi);  // 0079F3EE push edi
    c.edi = 0x4DCDBD16u;  // 0079F3EF mov edi, 0x4DCDBD16
    c.ebx = 0u;  // 0079F3F4 xor ebx, ebx
loc_0079F3F6:
    Push(c, c.ecx);  // 0079F3F6 push ecx
    c.eax = c.esp;  // 0079F3F7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0079F3F9 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0079F3FD mov [eax], esi
    CallAt(c, 0x00190700, 0x0079F404);  // 0079F3FF call 0x00190700
    Push(c, c.eax);  // 0079F404 push eax
    c.eax = c.esp + 0x1Cu;  // 0079F405 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0079F409 push eax
    CallAt(c, 0x0011D8B0, 0x0079F40F);  // 0079F40A call 0x0011D8B0
    c.ecx = R32(0x9220D8u);  // 0079F40F mov ecx, [0x009220D8]
    c.esp = c.esp + 0xCu;  // 0079F415 add esp, 0x0C
    Push(c, c.eax);  // 0079F418 push eax
    c.ecx = c.ecx + 0x8ACu;  // 0079F419 add ecx, 0x8AC
    CallAt(c, 0x00461120, 0x0079F424);  // 0079F41F call 0x00461120
    Push(c, c.eax);  // 0079F424 push eax
    c.ecx = c.esp + 0x10u;  // 0079F425 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5E0, 0x0079F42E);  // 0079F429 call 0x0011D5E0
    Push(c, c.ecx);  // 0079F42E push ecx
    c.eax = c.esp;  // 0079F42F mov eax, esp
    W32(c.esp + 0x28u, c.ebx);  // 0079F431 mov [esp+0x28], ebx
    W32(c.esp + 0x14u, c.esp);  // 0079F435 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0079F439 mov [eax], esi
    CallAt(c, 0x00190700, 0x0079F440);  // 0079F43B call 0x00190700
    Push(c, c.eax);  // 0079F440 push eax
    c.ecx = c.esp + 0x20u;  // 0079F441 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0079F445 push ecx
    CallAt(c, 0x0011D8B0, 0x0079F44B);  // 0079F446 call 0x0011D8B0
    c.ecx = R32(0x9220D8u);  // 0079F44B mov ecx, [0x009220D8]
    c.esp = c.esp + 0xCu;  // 0079F451 add esp, 0x0C
    Push(c, c.eax);  // 0079F454 push eax
    c.ecx = c.ecx + 0x8ACu;  // 0079F455 add ecx, 0x8AC
    CallAt(c, 0x00461120, 0x0079F460);  // 0079F45B call 0x00461120
    Push(c, c.eax);  // 0079F460 push eax
    c.ecx = c.esp + 0x30u;  // 0079F461 lea ecx, [esp+0x30]
    CallAt(c, 0x0011D5E0, 0x0079F46A);  // 0079F465 call 0x0011D5E0
    Push(c, c.ebx);  // 0079F46A push ebx
    Push(c, c.ebx);  // 0079F46B push ebx
    Push(c, 0x4DCDBD16u);  // 0079F46C push 0x4DCDBD16
    Push(c, c.eax);  // 0079F471 push eax
    Push(c, c.esi);  // 0079F472 push esi
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0079F473 mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221DCu), 0x0079F47E);  // 0079F478 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079F47E add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 0079F481 lea ecx, [esp+0x2C]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0079F485 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0079F48E);  // 0079F489 call 0x0011D640
    Push(c, c.edi);  // 0079F48E push edi
    Push(c, c.ecx);  // 0079F48F push ecx
    c.eax = c.esp;  // 0079F490 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079F492 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0079F496 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0079F49D);  // 0079F498 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0079F49D add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0079F4A0 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0079F4A4 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079F4B1);  // 0079F4AC call 0x0011D640
    goto loc_0079F3F6;  // 0079F4B1 jmp 0x0079F3F6
}

// BroLvl_dragons_teeth_ObjectivesThrough14a (007A6B30): calls Scr_HashName ("objective_13_complete"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_HashName ("objective_14_complete"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_HashName ("objective_14a_complete"), the script interface's Scr_QueueNotify, Scr_StartThreadFunctor1 (notify hash 0x3E800000); threads of BroLvl_dragons_teeth_PillboxDoorsAndChains
void BroLvl_dragons_teeth_ObjectivesThrough14a(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 007A6B30 push ecx
    c.eax = R32(0x9220D8u);  // 007A6B31 mov eax, [0x009220D8]
    ua = c.eax;
    Push(c, c.esi);  // 007A6B38 push esi
    if (ua != 0) {  // 007A6B39 jz 0x007A6B40
        c.esi = c.eax + 0x4u;  // 007A6B3B lea esi, [eax+0x04]
        goto loc_007A6B42;  // 007A6B3E jmp 0x007A6B42
    }
    c.esi = 0u;  // 007A6B40 xor esi, esi
loc_007A6B42:
    c.eax = c.esp + 0x4u;  // 007A6B42 lea eax, [esp+0x04]
    Push(c, 0x82281Cu);  // 007A6B46 push 0x82281C
    Push(c, c.eax);  // 007A6B4B push eax
    CallAt(c, 0x0011D890, 0x007A6B51);  // 007A6B4C call 0x0011D890
    c.ecx = R32(c.eax);  // 007A6B51 mov ecx, [eax]
    c.edx = R32(c.esi);  // 007A6B53 mov edx, [esi]
    Push(c, c.ecx);  // 007A6B55 push ecx
    Push(c, c.edx);  // 007A6B56 push edx
    CallAt(c, R32(0x9221A4u), 0x007A6B5D);  // 007A6B57 call [0x009221A4]
    Push(c, 0x3E800000u);  // 007A6B5D push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007A6B67);  // 007A6B62 call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 007A6B67 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007A6B6C add esp, 0x14
    if (c.eax != 0) {  // 007A6B71 jz 0x007A6B78
        c.esi = c.eax + 0x4u;  // 007A6B73 lea esi, [eax+0x04]
        goto loc_007A6B7A;  // 007A6B76 jmp 0x007A6B7A
    }
    c.esi = 0u;  // 007A6B78 xor esi, esi
loc_007A6B7A:
    c.eax = c.esp + 0x4u;  // 007A6B7A lea eax, [esp+0x04]
    Push(c, 0x823090u);  // 007A6B7E push 0x823090
    Push(c, c.eax);  // 007A6B83 push eax
    CallAt(c, 0x0011D890, 0x007A6B89);  // 007A6B84 call 0x0011D890
    c.ecx = R32(c.eax);  // 007A6B89 mov ecx, [eax]
    c.edx = R32(c.esi);  // 007A6B8B mov edx, [esi]
    Push(c, c.ecx);  // 007A6B8D push ecx
    Push(c, c.edx);  // 007A6B8E push edx
    CallAt(c, R32(0x9221A4u), 0x007A6B95);  // 007A6B8F call [0x009221A4]
    Push(c, 0x3E800000u);  // 007A6B95 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007A6B9F);  // 007A6B9A call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 007A6B9F mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007A6BA4 add esp, 0x14
    if (c.eax != 0) {  // 007A6BA9 jz 0x007A6BB0
        c.esi = c.eax + 0x4u;  // 007A6BAB lea esi, [eax+0x04]
        goto loc_007A6BB2;  // 007A6BAE jmp 0x007A6BB2
    }
    c.esi = 0u;  // 007A6BB0 xor esi, esi
loc_007A6BB2:
    c.eax = c.esp + 0x4u;  // 007A6BB2 lea eax, [esp+0x04]
    Push(c, 0x823078u);  // 007A6BB6 push 0x823078
    Push(c, c.eax);  // 007A6BBB push eax
    CallAt(c, 0x0011D890, 0x007A6BC1);  // 007A6BBC call 0x0011D890
    c.ecx = R32(c.eax);  // 007A6BC1 mov ecx, [eax]
    c.edx = R32(c.esi);  // 007A6BC3 mov edx, [esi]
    Push(c, c.ecx);  // 007A6BC5 push ecx
    Push(c, c.edx);  // 007A6BC6 push edx
    CallAt(c, R32(0x9221A4u), 0x007A6BCD);  // 007A6BC7 call [0x009221A4]
    c.eax = R32(0x9220D8u);  // 007A6BCD mov eax, [0x009220D8]
    c.esp = c.esp + 0x10u;  // 007A6BD2 add esp, 0x10
    if (c.eax != 0) {  // 007A6BD7 jz 0x007A6BDE
        c.eax = c.eax + 0x4u;  // 007A6BD9 add eax, 0x04
        goto loc_007A6BE0;  // 007A6BDC jmp 0x007A6BE0
    }
    c.eax = 0u;  // 007A6BDE xor eax, eax
loc_007A6BE0:
    c.eax = R32(c.eax);  // 007A6BE0 mov eax, [eax]
    Push(c, c.ecx);  // 007A6BE2 push ecx
    c.ecx = c.esp;  // 007A6BE3 mov ecx, esp
    Push(c, 0x7A54A0u);  // 007A6BE5 push 0x7A54A0
    Push(c, 0x0u);  // 007A6BEA push 0x00
    Push(c, 0x0u);  // 007A6BEC push 0x00
    Push(c, 0x0u);  // 007A6BEE push 0x00
    Push(c, 0x0u);  // 007A6BF0 push 0x00
    W32(c.ecx, c.eax);  // 007A6BF2 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x007A6BF9);  // 007A6BF4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 007A6BF9 add esp, 0x18
    c.esi = Pop(c);  // 007A6BFC pop esi
    c.ecx = Pop(c);  // 007A6BFD pop ecx
    return Ret(c);  // 007A6BFE ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0078FA70) { decomp::BroLvl_drageeth_EndOn_ScrSentient_SetFloat_18(ctx); }
DECOMP_FUNC(0078FEB0) { decomp::BroLvl_drageeth_EndOn_ScrSentient_SetFloat_18_78FEB0(ctx); }
DECOMP_FUNC(007937D0) { decomp::BroLvl_drageeth_ScrWait_NotifyName_PlaySound_Front_Tank_explo(ctx); }
DECOMP_FUNC(0079AC30) { decomp::BroLvl_drageeth_PrintScriptMessageB_PlaySoundWithNotify_Where_are_our_reinforcements(ctx); }
DECOMP_FUNC(0079AFC0) { decomp::Bro_dragons_teeth_anim__AtBridgeBase(ctx); }
DECOMP_FUNC(0079BAB0) { decomp::BroLvl_drageeth_StartThreadFunctor1_Wait_79BAB0(ctx); }
DECOMP_FUNC(0079F3D0) { decomp::BroLvl_drageeth_script_sound_HashScriptString(ctx); }
DECOMP_FUNC(007A6B30) { decomp::BroLvl_dragons_teeth_ObjectivesThrough14a(ctx); }
