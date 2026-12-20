// script / TROINA mission section, agent 2 round 38: troina level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_troina_EndOn_GetEntArray_event4_door (006664A0): calls the script interface's Scr_EndOn, the script interface's GScr_GetEntArray ("event4_door"), the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_VectorToAngles, the script interface's Client_GetVelocity, the script interface's ScrEnt_GetAngles (2 times), the script interface's Player_Call24EBF0, Scr_WaitFrames; in an SEH frame, its script strings released
void BroLvl_troina_EndOn_GetEntArray_event4_door(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 006664A0 push 0xFFFFFFFF
    Push(c, 0x358E9Eu);  // 006664A2 push 0x358E9E
    c.eax = R32(c.fs_base);  // 006664A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006664AD push eax
    W32(c.fs_base, c.esp);  // 006664AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 006664B5 sub esp, 0x58
    c.eax = R32(0x921F4Cu);  // 006664B8 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x7F8u);  // 006664BD mov eax, [eax+0x7F8]
    Push(c, c.esi);  // 006664C3 push esi
    Push(c, 0xD439C2A1u);  // 006664C4 push 0xD439C2A1
    Push(c, c.eax);  // 006664C9 push eax
    CallAt(c, R32(0x922188u), 0x006664D0);  // 006664CA call [0x00922188]
    LoadSS(c, 0, R32(0x922EB8u));  // 006664D0 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x8u;  // 006664D8 add esp, 0x08
    Push(c, 0x813B28u);  // 006664DB push 0x813B28
    c.ecx = c.esp + 0x8u;  // 006664E0 lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006664E4 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006664EA movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006664F0 movss [esp+0x14], xmm0
    CallAt(c, 0x0011EB50, 0x006664FB);  // 006664F6 call 0x0011EB50
    Push(c, 0x0u);  // 006664FB push 0x00
    Push(c, 0x0u);  // 006664FD push 0x00
    Push(c, 0x0u);  // 006664FF push 0x00
    c.ecx = c.esp + 0x10u;  // 00666501 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00666505 push 0xD786B4C
    Push(c, c.ecx);  // 0066650A push ecx
    W32(c.esp + 0x78u, 0x0u);  // 0066650B mov dword ptr [esp+0x78], 0x00
    CallAt(c, R32(0x9221C4u), 0x00666519);  // 00666513 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00666519 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0066651C lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00666520 mov esi, eax
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 00666522 mov dword ptr [esp+0x64], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066652F);  // 0066652A call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 0066652F mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x7F8u);  // 00666535 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 0066653B push eax
    c.ecx = c.esp + 0x3Cu;  // 0066653C lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00666540 push ecx
    CallAt(c, R32(0x922B20u), 0x00666547);  // 00666541 call [0x00922B20]
    c.edx = R32(c.eax);  // 00666547 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00666549 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0066654C mov [esp+0x28], edx
    c.edx = R32(c.eax + 0x8u);  // 00666550 mov edx, [eax+0x08]
    c.eax = c.esp + 0x4Cu;  // 00666553 lea eax, [esp+0x4C]
    Push(c, c.esi);  // 00666557 push esi
    Push(c, c.eax);  // 00666558 push eax
    W32(c.esp + 0x34u, c.ecx);  // 00666559 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 0066655D mov [esp+0x38], edx
    CallAt(c, R32(0x922B20u), 0x00666567);  // 00666561 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00666567 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00666569 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0066656C mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 0066656F mov [esp+0x24], ecx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00666573 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x30u);  // 00666579 subss xmm0, [esp+0x30]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0066657F movss [esp+0x3C], xmm0
    W32(c.esp + 0x28u, c.edx);  // 00666585 mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00666589 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 0066658F subss xmm0, [esp+0x34]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00666595 movss [esp+0x40], xmm0
    W32(c.esp + 0x2Cu, c.eax);  // 0066659B mov [esp+0x2C], eax
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0066659F movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 006665A5 subss xmm0, [esp+0x38]
    c.ecx = c.esp + 0x3Cu;  // 006665AB lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 006665AF push ecx
    c.edx = c.esp + 0x28u;  // 006665B0 lea edx, [esp+0x28]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006665B4 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006665BA movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 006665C2 push edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006665C3 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006665C9 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006665CF movss [esp+0x34], xmm0
    CallAt(c, R32(0x922284u), 0x006665DB);  // 006665D5 call [0x00922284]
    c.eax = R32(c.esp + 0x2Cu);  // 006665DB mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 006665DF mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 006665E3 mov edx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 006665E7 add esp, 0x18
    W32(c.esp + 0x8u, c.eax);  // 006665EA mov [esp+0x08], eax
    W32(c.esp + 0xCu, c.ecx);  // 006665EE mov [esp+0x0C], ecx
    W32(c.esp + 0x10u, c.edx);  // 006665F2 mov [esp+0x10], edx
    goto loc_00666600;  // 006665F6 jmp 0x00666600
loc_00666600:
    c.eax = R32(0x921F4Cu);  // 00666600 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x7F8u);  // 00666605 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 0066660B push eax
    c.ecx = c.esp + 0x48u;  // 0066660C lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00666610 push ecx
    CallAt(c, R32(0x922800u), 0x00666617);  // 00666611 call [0x00922800]
    c.edx = R32(c.eax);  // 00666617 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 00666619 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 0066661D mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 00666620 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 00666624 mov edx, [eax+0x08]
    c.eax = R32(0x921F4Cu);  // 00666627 mov eax, [0x00921F4C]
    W32(c.esp + 0x18u, c.edx);  // 0066662C mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x7F8u);  // 00666630 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 00666636 push ecx
    c.edx = c.esp + 0x44u;  // 00666637 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0066663B push edx
    CallAt(c, R32(0x922BA0u), 0x00666642);  // 0066663C call [0x00922BA0]
    c.edx = R32(c.eax + 0x4u);  // 00666642 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 00666645 mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 00666647 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x83EE38u));  // 0066664A movss xmm0, dword ptr [0x0083EE38]
    c.esp = c.esp + 0x10u;  // 00666652 add esp, 0x10
    W32(c.esp + 0x30u, c.edx);  // 00666655 mov [esp+0x30], edx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x30u);
    W32(c.esp + 0x2Cu, c.ecx);  // 0066665E mov [esp+0x2C], ecx
    W32(c.esp + 0x34u, c.eax);  // 00666662 mov [esp+0x34], eax
    if (!(fa > fb)) {  // 00666666 jnbe 0x006666AA
        c.ecx = R32(0x921F4Cu);  // 00666668 mov ecx, [0x00921F4C]
        c.edx = R32(c.ecx + 0x7F8u);  // 0066666E mov edx, [ecx+0x7F8]
        Push(c, c.edx);  // 00666674 push edx
        c.eax = c.esp + 0x54u;  // 00666675 lea eax, [esp+0x54]
        Push(c, c.eax);  // 00666679 push eax
        CallAt(c, R32(0x922BA0u), 0x00666680);  // 0066667A call [0x00922BA0]
        c.edx = R32(c.eax + 0x4u);  // 00666680 mov edx, [eax+0x04]
        c.ecx = R32(c.eax);  // 00666683 mov ecx, [eax]
        c.eax = R32(c.eax + 0x8u);  // 00666685 mov eax, [eax+0x08]
        LoadSS(c, 0, R32(0x83EB64u));  // 00666688 movss xmm0, dword ptr [0x0083EB64]
        W32(c.esp + 0x2Cu, c.edx);  // 00666690 mov [esp+0x2C], edx
        LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00666694 movss xmm1, dword ptr [esp+0x2C]
        c.esp = c.esp + 0x8u;  // 0066669A add esp, 0x08
        fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
        W32(c.esp + 0x20u, c.ecx);  // 006666A0 mov [esp+0x20], ecx
        W32(c.esp + 0x28u, c.eax);  // 006666A4 mov [esp+0x28], eax
        if (!(fa > fb)) goto loc_006666CB;  // 006666A8 jbe 0x006666CB
    }
    c.edx = R32(0x921F4Cu);  // 006666AA mov edx, [0x00921F4C]
    c.ecx = c.esp + 0x8u;  // 006666B0 lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006666B4 movss [esp+0x0C], xmm0
    c.eax = R32(c.edx + 0x7F8u);  // 006666BA mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 006666C0 push ecx
    Push(c, c.eax);  // 006666C1 push eax
    CallAt(c, R32(0x9227FCu), 0x006666C8);  // 006666C2 call [0x009227FC]
    c.esp = c.esp + 0x8u;  // 006666C8 add esp, 0x08
loc_006666CB:
    Push(c, 0x0u);  // 006666CB push 0x00
    CallAt(c, 0x0011E540, 0x006666D2);  // 006666CD call 0x0011E540
    c.esp = c.esp + 0x4u;  // 006666D2 add esp, 0x04
    goto loc_00666600;  // 006666D5 jmp 0x00666600
}

// BroLvl_troina_Wait_ConnectPaths_Door_Kick_wood (0066DE70): calls Scr_Wait, the script interface's GScr_ConnectPaths ("Door_Kick_wood"), the script interface's GScr_ConnectPaths, the script interface's Ent_RotateYaw, the script interface's GScr_PlaySound, the script interface's Ent_RotateYaw, the script interface's GScr_PlaySound, ScrWait_NotifyName ("rotatedone", "rotatedone"); in an SEH frame, its script strings released
void BroLvl_troina_Wait_ConnectPaths_Door_Kick_wood(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0066DE70 push 0xFFFFFFFF
    Push(c, 0x359634u);  // 0066DE72 push 0x359634
    c.eax = R32(c.fs_base);  // 0066DE77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066DE7D push eax
    W32(c.fs_base, c.esp);  // 0066DE7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0066DE85 sub esp, 0x08
    Push(c, c.esi);  // 0066DE88 push esi
    Push(c, c.edi);  // 0066DE89 push edi
    Push(c, 0x40A4CCCDu);  // 0066DE8A push 0x40A4CCCD
    CallAt(c, 0x0011E4F0, 0x0066DE94);  // 0066DE8F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0066DE94 add esp, 0x04
    Push(c, 0x7F62BCu);  // 0066DE97 push 0x7F62BC
    c.ecx = c.esp + 0xCu;  // 0066DE9C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066DEA5);  // 0066DEA0 call 0x0011EB50
    c.esi = R32(c.esp + 0x2Cu);  // 0066DEA5 mov esi, [esp+0x2C]
    Push(c, c.esi);  // 0066DEA9 push esi
    W32(c.esp + 0x1Cu, 0x0u);  // 0066DEAA mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x922214u), 0x0066DEB8);  // 0066DEB2 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0066DEB8 add esp, 0x04
    if (c.eax != 0) {  // 0066DEBD jz 0x0066DEC9
        Push(c, c.esi);  // 0066DEBF push esi
        CallAt(c, R32(0x922574u), 0x0066DEC6);  // 0066DEC0 call [0x00922574]
        c.esp = c.esp + 0x4u;  // 0066DEC6 add esp, 0x04
    }
    c.edi = R32(c.esp + 0x28u);  // 0066DEC9 mov edi, [esp+0x28]
    Push(c, c.edi);  // 0066DECD push edi
    CallAt(c, R32(0x922214u), 0x0066DED4);  // 0066DECE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0066DED4 add esp, 0x04
    if (c.eax != 0) {  // 0066DED9 jz 0x0066DEE5
        Push(c, c.edi);  // 0066DEDB push edi
        CallAt(c, R32(0x922574u), 0x0066DEE2);  // 0066DEDC call [0x00922574]
        c.esp = c.esp + 0x4u;  // 0066DEE2 add esp, 0x04
    }
    Push(c, c.esi);  // 0066DEE5 push esi
    CallAt(c, R32(0x922214u), 0x0066DEEC);  // 0066DEE6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0066DEEC add esp, 0x04
    if (c.eax != 0) {  // 0066DEF1 jz 0x0066DF1D
        Push(c, 0x0u);  // 0066DEF3 push 0x00
        Push(c, 0x0u);  // 0066DEF5 push 0x00
        Push(c, 0x3E800000u);  // 0066DEF7 push 0x3E800000
        Push(c, 0xC2B40000u);  // 0066DEFC push 0xC2B40000
        Push(c, c.esi);  // 0066DF01 push esi
        CallAt(c, R32(0x9227B0u), 0x0066DF08);  // 0066DF02 call [0x009227B0]
        Push(c, 0x0u);  // 0066DF08 push 0x00
        Push(c, 0x0u);  // 0066DF0A push 0x00
        Push(c, 0x0u);  // 0066DF0C push 0x00
        c.eax = c.esp + 0x28u;  // 0066DF0E lea eax, [esp+0x28]
        Push(c, c.eax);  // 0066DF12 push eax
        Push(c, c.esi);  // 0066DF13 push esi
        CallAt(c, R32(0x9221DCu), 0x0066DF1A);  // 0066DF14 call [0x009221DC]
        c.esp = c.esp + 0x28u;  // 0066DF1A add esp, 0x28
    }
    Push(c, c.edi);  // 0066DF1D push edi
    CallAt(c, R32(0x922214u), 0x0066DF24);  // 0066DF1E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0066DF24 add esp, 0x04
    if (c.eax != 0) {  // 0066DF29 jz 0x0066DF55
        Push(c, 0x0u);  // 0066DF2B push 0x00
        Push(c, 0x0u);  // 0066DF2D push 0x00
        Push(c, 0x3E800000u);  // 0066DF2F push 0x3E800000
        Push(c, 0x42B40000u);  // 0066DF34 push 0x42B40000
        Push(c, c.edi);  // 0066DF39 push edi
        CallAt(c, R32(0x9227B0u), 0x0066DF40);  // 0066DF3A call [0x009227B0]
        Push(c, 0x0u);  // 0066DF40 push 0x00
        Push(c, 0x0u);  // 0066DF42 push 0x00
        Push(c, 0x0u);  // 0066DF44 push 0x00
        c.ecx = c.esp + 0x28u;  // 0066DF46 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0066DF4A push ecx
        Push(c, c.edi);  // 0066DF4B push edi
        CallAt(c, R32(0x9221DCu), 0x0066DF52);  // 0066DF4C call [0x009221DC]
        c.esp = c.esp + 0x28u;  // 0066DF52 add esp, 0x28
    }
    Push(c, c.esi);  // 0066DF55 push esi
    CallAt(c, R32(0x922214u), 0x0066DF5C);  // 0066DF56 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0066DF5C add esp, 0x04
    if (c.eax != 0) {  // 0066DF61 jz 0x0066DF71
        Push(c, c.edi);  // 0066DF63 push edi
        CallAt(c, R32(0x922214u), 0x0066DF6A);  // 0066DF64 call [0x00922214]
        c.esp = c.esp + 0x4u;  // 0066DF6A add esp, 0x04
        if (c.eax != 0) goto loc_0066DF7F;  // 0066DF6F jnz 0x0066DF7F
    }
    Push(c, c.esi);  // 0066DF71 push esi
    CallAt(c, R32(0x922214u), 0x0066DF78);  // 0066DF72 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0066DF78 add esp, 0x04
    if (c.eax == 0) goto loc_0066DF8B;  // 0066DF7D jz 0x0066DF8B
loc_0066DF7F:
    Push(c, 0x83ABC8u);  // 0066DF7F push 0x83ABC8
    Push(c, c.ecx);  // 0066DF84 push ecx
    c.eax = c.esp;  // 0066DF85 mov eax, esp
    W32(c.eax, c.esi);  // 0066DF87 mov [eax], esi
    goto loc_0066DFA3;  // 0066DF89 jmp 0x0066DFA3
loc_0066DF8B:
    Push(c, c.edi);  // 0066DF8B push edi
    CallAt(c, R32(0x922214u), 0x0066DF92);  // 0066DF8C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0066DF92 add esp, 0x04
    if (c.eax == 0) goto loc_0066DFAF;  // 0066DF97 jz 0x0066DFAF
    Push(c, 0x83ABC8u);  // 0066DF99 push 0x83ABC8
    Push(c, c.ecx);  // 0066DF9E push ecx
    c.eax = c.esp;  // 0066DF9F mov eax, esp
    W32(c.eax, c.edi);  // 0066DFA1 mov [eax], edi
loc_0066DFA3:
    W32(c.esp + 0x14u, c.esp);  // 0066DFA3 mov [esp+0x14], esp
    CallAt(c, 0x0011E750, 0x0066DFAC);  // 0066DFA7 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0066DFAC add esp, 0x08
loc_0066DFAF:
    c.ecx = c.esp + 0x8u;  // 0066DFAF lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0066DFB3 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066DFC0);  // 0066DFBB call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0066DFC0 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0066DFC4 pop edi
    W32(c.fs_base, c.ecx);  // 0066DFC5 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0066DFCC pop esi
    c.esp = c.esp + 0x14u;  // 0066DFCD add esp, 0x14
    return Ret(c);  // 0066DFD0 ret
}

// BroLvl_troina_SetupEvent1AllyDummies (0066E090): calls Scr_Wait, DynArray_ReserveString_PROLOGUE, DynArray_ReserveString_PROLOGUE ("event1_ally_dummy_a"), DynArray_ReserveString_PROLOGUE ("event1_ally_dummy_b"), DynArray_ReserveString_PROLOGUE ("event1_ally_dummy_c"), DynArray_ReserveString_PROLOGUE ("event1_ally_dummy_d"), DynArray_AssignString_KASSPASS ("event1_ally_dummy_e", "troina"), Array_ReleaseStrings, Scr_Free; sets to 1 the byte +0x3C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_SetupEvent1AllyDummies(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0066E090 push 0xFFFFFFFF
    Push(c, 0x359660u);  // 0066E092 push 0x359660
    c.eax = R32(c.fs_base);  // 0066E097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066E09D push eax
    W32(c.fs_base, c.esp);  // 0066E09E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0066E0A5 sub esp, 0x14
    Push(c, c.ebx);  // 0066E0A8 push ebx
    Push(c, c.esi);  // 0066E0A9 push esi
    Push(c, c.edi);  // 0066E0AA push edi
    Push(c, 0x3F800000u);  // 0066E0AB push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0066E0B5);  // 0066E0B0 call 0x0011E4F0
    c.ebx = 0u;  // 0066E0B5 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0066E0B7 add esp, 0x04
    W32(c.esp + 0x14u, c.ebx);  // 0066E0BA mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0066E0BE mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0066E0C2 mov [esp+0x1C], ebx
    Push(c, 0x4u);  // 0066E0C6 push 0x04
    Push(c, 0x1u);  // 0066E0C8 push 0x01
    c.ecx = c.esp + 0x1Cu;  // 0066E0CA lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.ebx);  // 0066E0CE mov [esp+0x30], ebx
    CallAt(c, 0x0045C2E0, 0x0066E0D7);  // 0066E0D2 call 0x0045C2E0
    c.esi = R32(c.esp + 0x14u);  // 0066E0D7 mov esi, [esp+0x14]
    Push(c, 0x813F68u);  // 0066E0DB push 0x813F68
    c.ecx = c.esi;  // 0066E0E0 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x0066E0E7);  // 0066E0E2 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x1u) {  // 0066E0EC jnbe 0x0066E0FF
        Push(c, 0x5u);  // 0066E0EE push 0x05
        Push(c, 0x2u);  // 0066E0F0 push 0x02
        c.ecx = c.esp + 0x1Cu;  // 0066E0F2 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0066E0FB);  // 0066E0F6 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 0066E0FB mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x4u;  // 0066E0FF lea ecx, [esi+0x04]
    Push(c, 0x813F54u);  // 0066E102 push 0x813F54
    CallAt(c, 0x0011DD20, 0x0066E10C);  // 0066E107 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x2u) {  // 0066E111 jnbe 0x0066E124
        Push(c, 0x6u);  // 0066E113 push 0x06
        Push(c, 0x3u);  // 0066E115 push 0x03
        c.ecx = c.esp + 0x1Cu;  // 0066E117 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0066E120);  // 0066E11B call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 0066E120 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x8u;  // 0066E124 lea ecx, [esi+0x08]
    Push(c, 0x813F40u);  // 0066E127 push 0x813F40
    CallAt(c, 0x0011DD20, 0x0066E131);  // 0066E12C call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x3u) {  // 0066E136 jnbe 0x0066E149
        Push(c, 0x7u);  // 0066E138 push 0x07
        Push(c, 0x4u);  // 0066E13A push 0x04
        c.ecx = c.esp + 0x1Cu;  // 0066E13C lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0066E145);  // 0066E140 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 0066E145 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0xCu;  // 0066E149 lea ecx, [esi+0x0C]
    Push(c, 0x813F2Cu);  // 0066E14C push 0x813F2C
    CallAt(c, 0x0011DD20, 0x0066E156);  // 0066E151 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x4u) {  // 0066E15B jnbe 0x0066E16E
        Push(c, 0x8u);  // 0066E15D push 0x08
        Push(c, 0x5u);  // 0066E15F push 0x05
        c.ecx = c.esp + 0x1Cu;  // 0066E161 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0066E16A);  // 0066E165 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 0066E16A mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x10u;  // 0066E16E lea ecx, [esi+0x10]
    Push(c, 0x813F18u);  // 0066E171 push 0x813F18
    CallAt(c, 0x0011DD20, 0x0066E17B);  // 0066E176 call 0x0011DD20
    c.eax = R32(0x921F4Cu);  // 0066E17B mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 0066E182 jz 0x0066E189
        c.edi = c.eax + 0x4u;  // 0066E184 lea edi, [eax+0x04]
        goto loc_0066E18B;  // 0066E187 jmp 0x0066E18B
    }
    c.edi = 0u;  // 0066E189 xor edi, edi
loc_0066E18B:
    Push(c, c.ecx);  // 0066E18B push ecx
    c.ecx = c.esp;  // 0066E18C mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0066E18E mov [esp+0x10], esp
    Push(c, 0x82BC20u);  // 0066E192 push 0x82BC20
    CallAt(c, 0x0011EB50, 0x0066E19C);  // 0066E197 call 0x0011EB50
    c.esp = c.esp - 0xCu;  // 0066E19C sub esp, 0x0C
    c.ecx = c.esp;  // 0066E19F mov ecx, esp
    c.eax = c.esp + 0x24u;  // 0066E1A1 lea eax, [esp+0x24]
    W32(c.esp + 0x20u, c.esp);  // 0066E1A5 mov [esp+0x20], esp
    Push(c, c.eax);  // 0066E1A9 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0066E1AA mov byte ptr [esp+0x3C], 0x01
    W32(c.ecx, c.ebx);  // 0066E1AF mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0066E1B1 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0066E1B4 mov [ecx+0x08], ebx
    CallAt(c, 0x0052D4A0, 0x0066E1BC);  // 0066E1B7 call 0x0052D4A0
    Push(c, c.ecx);  // 0066E1BC push ecx
    c.ecx = R32(c.edi);  // 0066E1BD mov ecx, [edi]
    c.eax = c.esp;  // 0066E1BF mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0066E1C1 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0066E1C5 mov [eax], ecx
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0066E1C7 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x00135FB0, 0x0066E1D0);  // 0066E1CB call 0x00135FB0
    c.esp = c.esp + 0x14u;  // 0066E1D0 add esp, 0x14
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0066E1D5 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua == ub) goto loc_0066E207;  // 0066E1DD jz 0x0066E207
    c.edx = R32(c.esp + 0x1Cu);  // 0066E1DF mov edx, [esp+0x1C]
    c.ebx = c.esi + c.edx * 4;  // 0066E1E3 lea ebx, [esi+edx*4]
    ua = c.esi; ub = c.ebx;
    c.edi = c.esi;  // 0066E1E8 mov edi, esi
    if (ua == ub) goto loc_0066E1FE;  // 0066E1EA jz 0x0066E1FE
    c.esp = c.esp;  // 0066E1EC lea esp, [esp]
loc_0066E1F0:
    c.ecx = c.edi;  // 0066E1F0 mov ecx, edi
    CallAt(c, 0x0011D640, 0x0066E1F7);  // 0066E1F2 call 0x0011D640
    c.edi = c.edi + 0x4u;  // 0066E1F7 add edi, 0x04
    if (c.edi != c.ebx) goto loc_0066E1F0;  // 0066E1FC jnz 0x0066E1F0
loc_0066E1FE:
    Push(c, c.esi);  // 0066E1FE push esi
    CallAt(c, 0x002F5E10, 0x0066E204);  // 0066E1FF call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0066E204 add esp, 0x04
loc_0066E207:
    c.ecx = R32(c.esp + 0x20u);  // 0066E207 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0066E20B pop edi
    c.esi = Pop(c);  // 0066E20C pop esi
    W32(c.fs_base, c.ecx);  // 0066E20D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0066E214 pop ebx
    c.esp = c.esp + 0x20u;  // 0066E215 add esp, 0x20
    return Ret(c);  // 0066E218 ret
}

// BroLvl_troina_EndOn_EntFlagD4D42A1D (00685FF0): calls the script interface's Scr_EndOn (3 times), BroLvl_troina_EntFlagD4D42A1D, ScrField_D4D42A1D_TROINA, the script interface's Scr_QueueNotify, the script interface's GScr_Vehicle_SetTurretTargetEnt, Scr_WaitTill, BroLvl_troina_MuzzleFlashShot, Scr_Wait, the script interface's ScrEnt_SetHealth, 0x684E20, the script interface's ScrEnt_GetOrigin, the script interface's GScr_DoDamage, the script interface's Scr_QueueNotify, Scr_WaitTill (notify hashes 0xA79D83C5, 0xBC55CF1E, 0x3E4CCCCD, 0x42480000, 0x2F89DFA3)
void BroLvl_troina_EndOn_EntFlagD4D42A1D(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00685FF0 sub esp, 0x18
    Push(c, c.ebx);  // 00685FF3 push ebx
    Push(c, c.ebp);  // 00685FF4 push ebp
    Push(c, c.esi);  // 00685FF5 push esi
    Push(c, c.edi);  // 00685FF6 push edi
    c.edi = R32(c.esp + 0x2Cu);  // 00685FF7 mov edi, [esp+0x2C]
    Push(c, 0x6730AE8u);  // 00685FFB push 0x6730AE8
    Push(c, c.edi);  // 00686000 push edi
    CallAt(c, R32(0x922188u), 0x00686007);  // 00686001 call [0x00922188]
    Push(c, 0xA79D83C5u);  // 00686007 push 0xA79D83C5
    Push(c, c.edi);  // 0068600C push edi
    CallAt(c, R32(0x922188u), 0x00686013);  // 0068600D call [0x00922188]
    Push(c, 0xBC55CF1Eu);  // 00686013 push 0xBC55CF1E
    Push(c, c.edi);  // 00686018 push edi
    CallAt(c, R32(0x922188u), 0x0068601F);  // 00686019 call [0x00922188]
    c.esp = c.esp + 0x14u;  // 0068601F add esp, 0x14
    c.eax = c.esp;  // 00686022 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00686024 mov [esp+0x30], esp
    c.esi = c.esp + 0x30u;  // 00686028 lea esi, [esp+0x30]
    W32(c.eax, c.edi);  // 0068602C mov [eax], edi
    CallAt(c, 0x00669E00, 0x00686033);  // 0068602E call 0x00669E00
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00686033 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00686035 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00686062;  // 0068603A jz 0x00686062
    Push(c, c.ecx);  // 0068603C push ecx
    c.eax = c.esp;  // 0068603D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0068603F mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 00686043 mov [eax], edi
    CallAt(c, 0x00669DB0, 0x0068604A);  // 00686045 call 0x00669DB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0068604A mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0068604C add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00686062;  // 00686051 jz 0x00686062
    Push(c, 0xA79D83C5u);  // 00686053 push 0xA79D83C5
    Push(c, c.edi);  // 00686058 push edi
    CallAt(c, R32(0x9221A4u), 0x0068605F);  // 00686059 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0068605F add esp, 0x08
loc_00686062:
    c.xmm[0] = X86Xmm{};  // 00686062 xorps xmm0, xmm0
    c.esi = R32(c.esp + 0x30u);  // 00686065 mov esi, [esp+0x30]
    c.eax = c.esp + 0x10u;  // 00686069 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0068606D push eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0068606E movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00686074 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 0068607A movss xmm0, dword ptr [0x0083ECD8]
    Push(c, c.esi);  // 00686082 push esi
    Push(c, c.edi);  // 00686083 push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00686084 movss [esp+0x24], xmm0
    CallAt(c, R32(0x9228CCu), 0x00686090);  // 0068608A call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 00686090 add esp, 0x0C
    c.eax = 0x3D70A110u;  // 00686093 mov eax, 0x3D70A110
    Push(c, c.eax);  // 00686098 push eax
    Push(c, c.ecx);  // 00686099 push ecx
    c.eax = c.esp;  // 0068609A mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0068609C mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 006860A0 mov [eax], edi
    CallAt(c, 0x0011E570, 0x006860A7);  // 006860A2 call 0x0011E570
    c.xmm[0] = X86Xmm{};  // 006860A7 xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006860AA movss [esp+0x18], xmm0
    c.ebp = R32(c.esp + 0x18u);  // 006860B0 mov ebp, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006860B4 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 006860BA movss xmm0, dword ptr [0x0083ECD8]
    c.ebx = R32(c.esp + 0x1Cu);  // 006860C2 mov ebx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 006860C6 add esp, 0x08
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006860C9 movss [esp+0x18], xmm0
loc_006860D0:
    c.edx = R32(c.esp + 0x18u);  // 006860D0 mov edx, [esp+0x18]
    c.esp = c.esp - 0xCu;  // 006860D4 sub esp, 0x0C
    c.ecx = c.esp;  // 006860D7 mov ecx, esp
    W32(c.ecx, c.ebp);  // 006860D9 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebx);  // 006860DB mov [ecx+0x04], ebx
    Push(c, c.ecx);  // 006860DE push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006860DF mov [ecx+0x08], edx
    c.ecx = c.esp;  // 006860E2 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 006860E4 mov [esp+0x40], esp
    Push(c, 0x922E90u);  // 006860E8 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x006860F2);  // 006860ED call 0x0011D5E0
    Push(c, c.ecx);  // 006860F2 push ecx
    c.eax = c.esp;  // 006860F3 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006860F5 mov [esp+0x44], esp
    Push(c, c.ecx);  // 006860F9 push ecx
    W32(c.eax, c.esi);  // 006860FA mov [eax], esi
    c.eax = c.esp;  // 006860FC mov eax, esp
    W32(c.eax, c.edi);  // 006860FE mov [eax], edi
    c.eax = c.esp + 0x44u;  // 00686100 lea eax, [esp+0x44]
    W32(c.esp + 0x48u, c.esp);  // 00686104 mov [esp+0x48], esp
    Push(c, c.eax);  // 00686108 push eax
    CallAt(c, 0x00668A90, 0x0068610E);  // 00686109 call 0x00668A90
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0068610E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x1Cu;  // 00686110 add esp, 0x1C
    if ((c.ecx & 0xFF) == 0) {  // 00686115 jnz 0x00686126
        Push(c, 0x3E4CCCCDu);  // 00686117 push 0x3E4CCCCD
        CallAt(c, 0x0011E4F0, 0x00686121);  // 0068611C call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00686121 add esp, 0x04
        goto loc_006860D0;  // 00686124 jmp 0x006860D0
    }
    Push(c, 0x1u);  // 00686126 push 0x01
    Push(c, c.esi);  // 00686128 push esi
    CallAt(c, R32(0x922B94u), 0x0068612F);  // 00686129 call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 0068612F add esp, 0x04
    W32(c.esp + 0x30u, c.esp);  // 00686132 mov [esp+0x30], esp
    c.eax = c.esp;  // 00686136 mov eax, esp
    Push(c, c.ecx);  // 00686138 push ecx
    W32(c.eax, c.esi);  // 00686139 mov [eax], esi
    c.eax = c.esp;  // 0068613B mov eax, esp
    c.ecx = c.esp + 0x34u;  // 0068613D lea ecx, [esp+0x34]
    W32(c.esp + 0x34u, c.esp);  // 00686141 mov [esp+0x34], esp
    Push(c, c.ecx);  // 00686145 push ecx
    W32(c.eax, c.edi);  // 00686146 mov [eax], edi
    CallAt(c, 0x00684E20, 0x0068614D);  // 00686148 call 0x00684E20
    c.edx = c.esp + 0x28u;  // 0068614D lea edx, [esp+0x28]
    Push(c, c.esi);  // 00686151 push esi
    Push(c, c.edx);  // 00686152 push edx
    CallAt(c, R32(0x922B20u), 0x00686159);  // 00686153 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00686159 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0068615B mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0068615F mov edx, [eax+0x04]
    c.ecx = c.esp + 0x24u;  // 00686162 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00686166 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 00686167 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0068616B mov eax, [eax+0x08]
    Push(c, 0x42480000u);  // 0068616E push 0x42480000
    Push(c, c.esi);  // 00686173 push esi
    W32(c.esp + 0x38u, c.eax);  // 00686174 mov [esp+0x38], eax
    CallAt(c, R32(0x922558u), 0x0068617E);  // 00686178 call [0x00922558]
    Push(c, 0x2F89DFA3u);  // 0068617E push 0x2F89DFA3
    Push(c, c.edi);  // 00686183 push edi
    CallAt(c, R32(0x9221A4u), 0x0068618A);  // 00686184 call [0x009221A4]
    c.esp = c.esp + 0x28u;  // 0068618A add esp, 0x28
    c.eax = 0x6EE43305u;  // 0068618D mov eax, 0x6EE43305
    Push(c, c.eax);  // 00686192 push eax
    Push(c, c.ecx);  // 00686193 push ecx
    c.eax = c.esp;  // 00686194 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00686196 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 0068619A mov [eax], edi
    CallAt(c, 0x0011E570, 0x006861A1);  // 0068619C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006861A1 add esp, 0x08
    c.edi = Pop(c);  // 006861A4 pop edi
    c.esi = Pop(c);  // 006861A5 pop esi
    c.ebp = Pop(c);  // 006861A6 pop ebp
    c.ebx = Pop(c);  // 006861A7 pop ebx
    c.esp = c.esp + 0x18u;  // 006861A8 add esp, 0x18
    return Ret(c);  // 006861AB ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006664A0) { decomp::BroLvl_troina_EndOn_GetEntArray_event4_door(ctx); }
DECOMP_FUNC(0066DE70) { decomp::BroLvl_troina_Wait_ConnectPaths_Door_Kick_wood(ctx); }
DECOMP_FUNC(0066E090) { decomp::BroLvl_troina_SetupEvent1AllyDummies(ctx); }
DECOMP_FUNC(00685FF0) { decomp::BroLvl_troina_EndOn_EntFlagD4D42A1D(ctx); }
