// Small front-end functions: menu movie panels, pictures and quads, HUD compass and weapon name, chapter menu, dialogs,
// menu items and localized text.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// UIMovie_ShowFirst: a menu's movie panel (esi): when the device (0x90259c) and its flags allow, the screen cleared (0x62fc0, 0x5e430, 0x5e4b0, 0x5e490), the first picture (+0x2c) and the second (+0x30) shown, +0x4e set by whether the second was
void UIMovie_ShowFirst(X86Context& c) {
    c.eax = R32(0x90259Cu);  // 003153D0 mov eax, [0x0090259C]
    if (c.eax == 0) goto loc_0031543C;  // 003153D7 jz 0x0031543C
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x49u)));  // 003153D9 mov al, byte ptr [esi+0x49]
    if ((c.eax & 0xFF) == 0) goto loc_0031543C;  // 003153DE jz 0x0031543C
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x3Cu)));  // 003153E0 mov al, byte ptr [esi+0x3C]
    if ((c.eax & 0xFF) == 0) goto loc_0031543C;  // 003153E5 jz 0x0031543C
    c.eax = R32(c.esi + 0x30u);  // 003153E7 mov eax, [esi+0x30]
    if (c.eax != 0) {  // 003153EC jz 0x003153F5
        c.ecx = R32(c.eax + 0xCu);  // 003153EE mov ecx, [eax+0x0C]
        if (int32_t(c.ecx) >= 0) goto loc_00315425;  // 003153F3 jnl 0x00315425
    }
    Push(c, 0x0u);  // 003153F5 push 0x00
    CallAt(c, 0x00062FC0, 0x003153FC);  // 003153F7 call 0x00062FC0
    Push(c, 0x0u);  // 003153FC push 0x00
    CallAt(c, 0x0005E430, 0x00315403);  // 003153FE call 0x0005E430
    Push(c, 0x0u);  // 00315403 push 0x00
    CallAt(c, 0x0005E4B0, 0x0031540A);  // 00315405 call 0x0005E4B0
    Push(c, 0x0u);  // 0031540A push 0x00
    CallAt(c, 0x0005E490, 0x00315411);  // 0031540C call 0x0005E490
    c.ecx = R32(c.esi + 0x2Cu);  // 00315411 mov ecx, [esi+0x2C]
    c.eax = R32(c.ecx);  // 00315414 mov eax, [ecx]
    c.esp = c.esp + 0x10u;  // 00315416 add esp, 0x10
    CallAt(c, R32(c.eax + 0x1Cu), 0x0031541C);  // 00315419 call [eax+0x1C]
    CallAt(c, 0x0005E730, 0x00315421);  // 0031541C call 0x0005E730
    W8(c.esi + 0x4Eu, uint8_t(0x0u));  // 00315421 mov byte ptr [esi+0x4E], 0x00
loc_00315425:
    c.ecx = R32(c.esi + 0x30u);  // 00315425 mov ecx, [esi+0x30]
    if (c.ecx == 0) goto loc_0031543C;  // 0031542A jz 0x0031543C
    c.eax = R32(c.ecx + 0xCu);  // 0031542C mov eax, [ecx+0x0C]
    if (int32_t(c.eax) < 0) goto loc_0031543C;  // 00315431 jl 0x0031543C
    c.edx = R32(c.ecx);  // 00315433 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x1Cu), 0x00315438);  // 00315435 call [edx+0x1C]
    W8(c.esi + 0x4Eu, uint8_t(0x1u));  // 00315438 mov byte ptr [esi+0x4E], 0x01
loc_0031543C:
    return Ret(c);  // 0031543C ret
}

// UIMovie_SetFrame: the movie panel's frame set on its pictures (+0x30, +0x28 through their +0x10 method) with the panel's flag +0x4e set by which one is shown (ret 4)
void UIMovie_SetFrame(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esi + 0x30u);  // 00315560 mov ecx, [esi+0x30]
    ua = c.ecx;
    Push(c, c.edi);  // 00315565 push edi
    c.edi = R32(c.esp + 0x8u);  // 00315566 mov edi, [esp+0x08]
    if (ua == 0) goto loc_0031559F;  // 0031556A jz 0x0031559F
    c.eax = R32(c.ecx + 0xCu);  // 0031556C mov eax, [ecx+0x0C]
    if (int32_t(c.eax) < 0) goto loc_0031559F;  // 00315571 jl 0x0031559F
    c.eax = R32(c.ecx);  // 00315573 mov eax, [ecx]
    Push(c, c.edi);  // 00315575 push edi
    CallAt(c, R32(c.eax + 0x10u), 0x00315579);  // 00315576 call [eax+0x10]
    c.eax = R32(c.esi + 0x28u);  // 00315579 mov eax, [esi+0x28]
    ua = c.eax;
    W8(c.esi + 0x4Eu, uint8_t(0x1u));  // 0031557E mov byte ptr [esi+0x4E], 0x01
    if (ua == 0) goto loc_003155C3;  // 00315582 jz 0x003155C3
    c.ecx = R32(c.eax + 0xCu);  // 00315584 mov ecx, [eax+0x0C]
    if (int32_t(c.ecx) < 0) goto loc_003155C3;  // 00315589 jl 0x003155C3
    if (int32_t(c.ecx) >= int32_t(R32(c.eax + 0x10u))) goto loc_003155C3;  // 0031558E jnl 0x003155C3
    c.edx = R32(c.eax + 0x4u);  // 00315590 mov edx, [eax+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00315593 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00315596 mov eax, [ecx]
    Push(c, 0x1u);  // 00315598 push 0x01
    CallAt(c, R32(c.eax + 0x18u), 0x0031559D);  // 0031559A call [eax+0x18]
    goto loc_003155C3;  // 0031559D jmp 0x003155C3
loc_0031559F:
    c.eax = R32(c.esi + 0x28u);  // 0031559F mov eax, [esi+0x28]
    if (c.eax == 0) goto loc_003155BF;  // 003155A4 jz 0x003155BF
    c.ecx = R32(c.eax + 0xCu);  // 003155A6 mov ecx, [eax+0x0C]
    if (int32_t(c.ecx) < 0) goto loc_003155BF;  // 003155AB jl 0x003155BF
    if (int32_t(c.ecx) >= int32_t(R32(c.eax + 0x10u))) goto loc_003155BF;  // 003155B0 jnl 0x003155BF
    c.edx = R32(c.eax + 0x4u);  // 003155B2 mov edx, [eax+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 003155B5 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 003155B8 mov eax, [ecx]
    Push(c, 0x0u);  // 003155BA push 0x00
    CallAt(c, R32(c.eax + 0x18u), 0x003155BF);  // 003155BC call [eax+0x18]
loc_003155BF:
    W8(c.esi + 0x4Eu, uint8_t(0x0u));  // 003155BF mov byte ptr [esi+0x4E], 0x00
loc_003155C3:
    c.ecx = R32(c.esi + 0x28u);  // 003155C3 mov ecx, [esi+0x28]
    if (c.ecx != 0) {  // 003155C8 jz 0x003155D0
        c.edx = R32(c.ecx);  // 003155CA mov edx, [ecx]
        Push(c, c.edi);  // 003155CC push edi
        CallAt(c, R32(c.edx + 0x10u), 0x003155D0);  // 003155CD call [edx+0x10]
    }
    c.edi = Pop(c);  // 003155D0 pop edi
    return Ret(c, 0x4);  // 003155D1 ret 0x04
}

// UIPicture_ResetQuads: each quad of a picture (ecx, +0x20 table, +0x28 count) has its positions copied from its source corners (+0x40.. to +0..)
void UIPicture_ResetQuads(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 00316740 mov eax, [ecx+0x28]
    c.edx = 0u;  // 00316743 xor edx, edx
    if (int32_t(c.eax) == 0) goto loc_00316791;  // 00316747 jbe 0x00316791
    Push(c, c.esi);  // 00316749 push esi
    c.ebx = c.ebx;  // 0031674A lea ebx, [ebx]
loc_00316750:
    c.eax = R32(c.ecx + 0x20u);  // 00316750 mov eax, [ecx+0x20]
    c.eax = R32(c.eax + c.edx * 4);  // 00316753 mov eax, [eax+edx*4]
    c.esi = R32(c.eax + 0x40u);  // 00316756 mov esi, [eax+0x40]
    W32(c.eax, c.esi);  // 00316759 mov [eax], esi
    c.esi = R32(c.eax + 0x44u);  // 0031675B mov esi, [eax+0x44]
    W32(c.eax + 0x4u, c.esi);  // 0031675E mov [eax+0x04], esi
    c.esi = R32(c.eax + 0x54u);  // 00316761 mov esi, [eax+0x54]
    W32(c.eax + 0xCu, c.esi);  // 00316764 mov [eax+0x0C], esi
    c.esi = R32(c.eax + 0x58u);  // 00316767 mov esi, [eax+0x58]
    W32(c.eax + 0x10u, c.esi);  // 0031676A mov [eax+0x10], esi
    c.esi = R32(c.eax + 0x68u);  // 0031676D mov esi, [eax+0x68]
    W32(c.eax + 0x18u, c.esi);  // 00316770 mov [eax+0x18], esi
    c.esi = R32(c.eax + 0x6Cu);  // 00316773 mov esi, [eax+0x6C]
    W32(c.eax + 0x1Cu, c.esi);  // 00316776 mov [eax+0x1C], esi
    c.esi = R32(c.eax + 0x7Cu);  // 00316779 mov esi, [eax+0x7C]
    W32(c.eax + 0x24u, c.esi);  // 0031677C mov [eax+0x24], esi
    c.esi = R32(c.eax + 0x80u);  // 0031677F mov esi, [eax+0x80]
    W32(c.eax + 0x28u, c.esi);  // 00316785 mov [eax+0x28], esi
    c.eax = R32(c.ecx + 0x28u);  // 00316788 mov eax, [ecx+0x28]
    c.edx = c.edx + 1u;  // 0031678B inc edx
    if (c.edx < c.eax) goto loc_00316750;  // 0031678E jb 0x00316750
    c.esi = Pop(c);  // 00316790 pop esi
loc_00316791:
    return Ret(c);  // 00316791 ret
}

// UIPicture_MoveBy: every vertex of each quad of a picture moved by the x and y given (0x5df30), the picture's position (+0x14, +0x18) and its child's (+0x2c) moved with it (ret 8)
void UIPicture_MoveBy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00316880 push ecx
    Push(c, c.ebp);  // 00316881 push ebp
    c.ebp = c.ecx;  // 00316882 mov ebp, ecx
    c.eax = R32(c.ebp + 0x28u);  // 00316884 mov eax, [ebp+0x28]
    ua = c.eax;
    W32(c.esp + 0x4u, 0x0u);  // 00316889 mov dword ptr [esp+0x04], 0x00
    if (int32_t(ua) == 0) goto loc_003168F9;  // 00316891 jbe 0x003168F9
    Push(c, c.ebx);  // 00316893 push ebx
    Push(c, c.esi);  // 00316894 push esi
    Push(c, c.edi);  // 00316895 push edi
loc_00316896:
    c.eax = R32(c.ebp + 0x20u);  // 00316896 mov eax, [ebp+0x20]
    c.ecx = R32(c.esp + 0x10u);  // 00316899 mov ecx, [esp+0x10]
    c.ebx = R32(c.eax + c.ecx * 4);  // 0031689D mov ebx, [eax+ecx*4]
    c.esi = 0u;  // 003168A0 xor esi, esi
    c.ebx = c.ebx + 0x40u;  // 003168A2 add ebx, 0x40
    c.edi = c.ebx;  // 003168A5 mov edi, ebx
    goto loc_003168B0;  // 003168A7 jmp 0x003168B0
loc_003168B0:
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 003168B0 movss xmm0, dword ptr [edi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x1Cu);  // 003168B5 addss xmm0, [esp+0x1C]
    c.esp = c.esp - 0x8u;  // 003168BB sub esp, 0x08
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003168BE movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.edi));  // 003168C4 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x20u);  // 003168C8 addss xmm0, [esp+0x20]
    W32(c.esp, c.xmm[0].u[0]);  // 003168CE movss [esp], xmm0
    Push(c, c.esi);  // 003168D3 push esi
    Push(c, c.ebx);  // 003168D4 push ebx
    CallAt(c, 0x0005DF30, 0x003168DA);  // 003168D5 call 0x0005DF30
    c.esp = c.esp + 0x10u;  // 003168DA add esp, 0x10
    c.esi = c.esi + 1u;  // 003168DD inc esi
    c.edi = c.edi + 0x14u;  // 003168DE add edi, 0x14
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_003168B0;  // 003168E4 jl 0x003168B0
    c.eax = R32(c.esp + 0x10u);  // 003168E6 mov eax, [esp+0x10]
    c.ecx = R32(c.ebp + 0x28u);  // 003168EA mov ecx, [ebp+0x28]
    c.eax = c.eax + 1u;  // 003168ED inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 003168F0 mov [esp+0x10], eax
    if (ua < ub) goto loc_00316896;  // 003168F4 jb 0x00316896
    c.edi = Pop(c);  // 003168F6 pop edi
    c.esi = Pop(c);  // 003168F7 pop esi
    c.ebx = Pop(c);  // 003168F8 pop ebx
loc_003168F9:
    LoadSS(c, 0, R32(c.ebp + 0x14u));  // 003168F9 movss xmm0, dword ptr [ebp+0x14]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 003168FE movss xmm1, dword ptr [esp+0x0C]
    LoadSS(c, 2, R32(c.ebp + 0x18u));  // 00316904 movss xmm2, dword ptr [ebp+0x18]
    c.eax = R32(c.ebp + 0x2Cu);  // 00316909 mov eax, [ebp+0x2C]
    ua = c.eax;
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0031690E addss xmm0, xmm1
    W32(c.ebp + 0x14u, c.xmm[0].u[0]);  // 00316912 movss [ebp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00316917 movss xmm0, dword ptr [esp+0x10]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 0031691D addss xmm2, xmm0
    W32(c.ebp + 0x18u, c.xmm[2].u[0]);  // 00316921 movss [ebp+0x18], xmm2
    if (ua != 0) {  // 00316926 jz 0x00316941
        LoadSS(c, 2, R32(c.eax));  // 00316928 movss xmm2, dword ptr [eax]
        c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 0031692C addss xmm2, xmm1
        W32(c.eax, c.xmm[2].u[0]);  // 00316930 movss [eax], xmm2
        c.ebp = R32(c.ebp + 0x2Cu);  // 00316934 mov ebp, [ebp+0x2C]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebp + 0x4u);  // 00316937 addss xmm0, [ebp+0x04]
        W32(c.ebp + 0x4u, c.xmm[0].u[0]);  // 0031693C movss [ebp+0x04], xmm0
    }
    c.ebp = Pop(c);  // 00316941 pop ebp
    c.ecx = Pop(c);  // 00316942 pop ecx
    return Ret(c, 0x8);  // 00316943 ret 0x08
}

// UIPicture_Rotate: each quad of a picture rotated (0x5dfb0) about the point given by the angle (relative to +0x30 when asked), the new angle kept (ret 0x10)
void UIPicture_Rotate(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 00316CE0 mov al, byte ptr [esp+0x10]
    ua = (c.eax & 0xFF);
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00316CE6 movss xmm0, dword ptr [esp+0x0C]
    Push(c, c.esi);  // 00316CEC push esi
    Push(c, c.edi);  // 00316CED push edi
    c.edi = c.ecx;  // 00316CEE mov edi, ecx
    if (ua != 0) {  // 00316CF0 jz 0x00316CFF
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x30u);  // 00316CF2 subss xmm0, [edi+0x30]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00316CF7 movss [esp+0x18], xmm0
        goto loc_00316D05;  // 00316CFD jmp 0x00316D05
    }
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00316CFF movss [esp+0x18], xmm0
loc_00316D05:
    c.eax = R32(c.edi + 0x28u);  // 00316D05 mov eax, [edi+0x28]
    c.esi = 0u;  // 00316D08 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_00316D49;  // 00316D0C jbe 0x00316D49
    Push(c, c.ebx);  // 00316D0E push ebx
    c.ebx = R32(c.esp + 0x14u);  // 00316D0F mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 00316D13 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00316D14 mov ebp, [esp+0x14]
    goto loc_00316D20;  // 00316D18 jmp 0x00316D20
loc_00316D20:
    c.eax = R32(c.esp + 0x20u);  // 00316D20 mov eax, [esp+0x20]
    c.ecx = R32(c.edi + 0x20u);  // 00316D24 mov ecx, [edi+0x20]
    c.edx = R32(c.ecx + c.esi * 4);  // 00316D27 mov edx, [ecx+esi*4]
    Push(c, c.eax);  // 00316D2A push eax
    Push(c, c.ebx);  // 00316D2B push ebx
    c.edx = c.edx + 0x40u;  // 00316D2C add edx, 0x40
    Push(c, c.ebp);  // 00316D2F push ebp
    Push(c, c.edx);  // 00316D30 push edx
    CallAt(c, 0x0005DFB0, 0x00316D36);  // 00316D31 call 0x0005DFB0
    c.eax = R32(c.edi + 0x28u);  // 00316D36 mov eax, [edi+0x28]
    c.esp = c.esp + 0x10u;  // 00316D39 add esp, 0x10
    c.esi = c.esi + 1u;  // 00316D3C inc esi
    if (c.esi < c.eax) goto loc_00316D20;  // 00316D3F jb 0x00316D20
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00316D41 movss xmm0, dword ptr [esp+0x20]
    c.ebp = Pop(c);  // 00316D47 pop ebp
    c.ebx = Pop(c);  // 00316D48 pop ebx
loc_00316D49:
    LoadSS(c, 1, R32(c.edi + 0x30u));  // 00316D49 movss xmm1, dword ptr [edi+0x30]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00316D4E addss xmm1, xmm0
    W32(c.edi + 0x30u, c.xmm[1].u[0]);  // 00316D52 movss [edi+0x30], xmm1
    c.edi = Pop(c);  // 00316D57 pop edi
    c.esi = Pop(c);  // 00316D58 pop esi
    return Ret(c, 0x10);  // 00316D59 ret 0x10
}

// UIQuad_Setup: a quad's four vertices set from the positions, texture coordinates and colours given (0x5df30, 0x5df60, 0x5df90, colours turned from ARGB to ABGR), its texture (0x5df20) and flags 0xc2 (0x5de30) set; the alpha of each kept as a float (ret 0xc)
void UIQuad_Setup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 003173E0 sub esp, 0x10
    c.edx = R32(c.esp + 0x14u);  // 003173E3 mov edx, [esp+0x14]
    Push(c, c.ebx);  // 003173E7 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 003173E8 mov ebx, [esp+0x18]
    Push(c, c.ebp);  // 003173EC push ebp
    Push(c, c.esi);  // 003173ED push esi
    Push(c, c.edi);  // 003173EE push edi
    c.edi = c.ecx;  // 003173EF mov edi, ecx
    c.ecx = c.eax + 0x30u;  // 003173F1 lea ecx, [eax+0x30]
    W32(c.esp + 0x10u, c.ecx);  // 003173F4 mov [esp+0x10], ecx
    c.ecx = c.edi;  // 003173F8 mov ecx, edi
    c.ecx = c.ecx - c.edx;  // 003173FA sub ecx, edx
    c.esi = 0u;  // 003173FC xor esi, esi
    c.ebp = c.eax + 0x40u;  // 003173FE lea ebp, [eax+0x40]
    c.ebx = c.ebx + 0x4u;  // 00317401 add ebx, 0x04
    c.eax = c.eax - c.edi;  // 00317404 sub eax, edi
    W32(c.esp + 0x14u, c.ecx);  // 00317406 mov [esp+0x14], ecx
    W32(c.esp + 0x24u, c.eax);  // 0031740A mov [esp+0x24], eax
    goto loc_00317420;  // 0031740E jmp 0x00317420
loc_00317410:
    c.eax = R32(c.esp + 0x24u);  // 00317410 mov eax, [esp+0x24]
    goto loc_00317420;  // 00317414 jmp 0x00317420
loc_00317420:
    c.edx = R32(c.esp + 0x28u);  // 00317420 mov edx, [esp+0x28]
    c.ecx = uint32_t(R8(c.edx + c.esi * 4 + 0x3u));  // 00317424 movzx ecx, byte ptr [edx+esi*4+0x03]
    c.edx = R32(c.esp + 0x10u);  // 00317429 mov edx, [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0031742D cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB30u);  // 00317431 mulss xmm0, [0x0083EB30]
    W32(c.edx, c.xmm[0].u[0]);  // 00317439 movss [edx], xmm0
    c.eax = c.eax + c.edi;  // 0031743D add eax, edi
    c.ecx = c.edi;  // 0031743F mov ecx, edi
    c.edx = R32(c.ecx);  // 00317441 mov edx, [ecx]
    W32(c.eax, c.edx);  // 00317443 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 00317445 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00317448 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 0031744B mov ecx, [ecx+0x08]
    c.edx = R32(c.esp + 0x14u);  // 0031744E mov edx, [esp+0x14]
    W32(c.eax + 0x8u, c.ecx);  // 00317452 mov [eax+0x08], ecx
    c.eax = R32(c.edx + c.ebx * 1);  // 00317455 mov eax, [edx+ebx*1]
    c.ecx = R32(c.edi);  // 00317458 mov ecx, [edi]
    Push(c, c.eax);  // 0031745A push eax
    Push(c, c.ecx);  // 0031745B push ecx
    Push(c, c.esi);  // 0031745C push esi
    Push(c, c.ebp);  // 0031745D push ebp
    CallAt(c, 0x0005DF30, 0x00317463);  // 0031745E call 0x0005DF30
    c.edx = R32(c.ebx);  // 00317463 mov edx, [ebx]
    c.eax = R32(c.ebx - 0x4u);  // 00317465 mov eax, [ebx-0x04]
    Push(c, c.edx);  // 00317468 push edx
    Push(c, c.eax);  // 00317469 push eax
    Push(c, c.esi);  // 0031746A push esi
    Push(c, c.ebp);  // 0031746B push ebp
    CallAt(c, 0x0005DF60, 0x00317471);  // 0031746C call 0x0005DF60
    c.ecx = R32(c.esp + 0x48u);  // 00317471 mov ecx, [esp+0x48]
    c.eax = R32(c.ecx + c.esi * 4);  // 00317475 mov eax, [ecx+esi*4]
    c.ecx = c.eax;  // 00317478 mov ecx, eax
    c.ecx = c.ecx >> 16u;  // 0031747A shr ecx, 0x10
    c.edx = ((c.ecx >> 8) & 0xFF);  // 0031747D movzx edx, ch
    c.edx = c.edx << 8u;  // 00317480 shl edx, 0x08
    c.ecx = (c.ecx & 0xFF);  // 00317483 movzx ecx, cl
    c.edx = c.edx | c.ecx;  // 00317486 or edx, ecx
    c.ecx = ((c.eax >> 8) & 0xFF);  // 00317488 movzx ecx, ah
    c.edx = c.edx << 8u;  // 0031748B shl edx, 0x08
    W32(c.esp + 0x38u, c.eax);  // 0031748E mov [esp+0x38], eax
    c.edx = c.edx | c.ecx;  // 00317492 or edx, ecx
    c.eax = (c.eax & 0xFF);  // 00317494 movzx eax, al
    c.edx = c.edx << 8u;  // 00317497 shl edx, 0x08
    c.edx = c.edx | c.eax;  // 0031749A or edx, eax
    Push(c, c.edx);  // 0031749C push edx
    Push(c, c.esi);  // 0031749D push esi
    Push(c, c.ebp);  // 0031749E push ebp
    CallAt(c, 0x0005DF90, 0x003174A4);  // 0031749F call 0x0005DF90
    c.ecx = R32(c.esp + 0x3Cu);  // 003174A4 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x2Cu;  // 003174A8 add esp, 0x2C
    c.esi = c.esi + 1u;  // 003174AB inc esi
    c.ecx = c.ecx + 0x4u;  // 003174AC add ecx, 0x04
    c.edi = c.edi + 0xCu;  // 003174AF add edi, 0x0C
    c.ebx = c.ebx + 0xCu;  // 003174B2 add ebx, 0x0C
    ua = c.esi; ub = 0x4u;
    W32(c.esp + 0x10u, c.ecx);  // 003174B8 mov [esp+0x10], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_00317410;  // 003174BC jl 0x00317410
    c.ecx = R32(c.esp + 0x2Cu);  // 003174C2 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 003174C6 push ecx
    Push(c, c.ebp);  // 003174C7 push ebp
    CallAt(c, 0x0005DF20, 0x003174CD);  // 003174C8 call 0x0005DF20
    Push(c, 0xC2u);  // 003174CD push 0xC2
    Push(c, c.ebp);  // 003174D2 push ebp
    CallAt(c, 0x0005DE30, 0x003174D8);  // 003174D3 call 0x0005DE30
    c.esp = c.esp + 0x10u;  // 003174D8 add esp, 0x10
    c.edi = Pop(c);  // 003174DB pop edi
    c.esi = Pop(c);  // 003174DC pop esi
    c.ebp = Pop(c);  // 003174DD pop ebp
    c.ebx = Pop(c);  // 003174DE pop ebx
    c.esp = c.esp + 0x10u;  // 003174DF add esp, 0x10
    return Ret(c, 0xC);  // 003174E2 ret 0x0C
}

// HudCompass_Update: the compass's needle set (+8's +0x4c method) from the yaw (+0x294 of the actor of the player's entity found by the script method at 0x95f49c+0x84) when it is shown (ret 4)
void HudCompass_Update(X86Context& c) {
    Push(c, c.ecx);  // 003184D0 push ecx
    Push(c, c.edi);  // 003184D1 push edi
    c.edi = c.ecx;  // 003184D2 mov edi, ecx
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x4u)));  // 003184D4 mov al, byte ptr [edi+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_00318569;  // 003184D9 jz 0x00318569
    Push(c, c.esi);  // 003184DF push esi
    Push(c, 0x82DD9Cu);  // 003184E0 push 0x82DD9C
    c.ecx = c.esp + 0xCu;  // 003184E5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x003184EE);  // 003184E9 call 0x0011EB50
    c.eax = R32(0x95F8C8u);  // 003184EE mov eax, [0x0095F8C8]
    c.edx = R32(0x95F49Cu);  // 003184F3 mov edx, [0x0095F49C]
    Push(c, 0x0u);  // 003184F9 push 0x00
    Push(c, 0x0u);  // 003184FB push 0x00
    Push(c, 0x0u);  // 003184FD push 0x00
    Push(c, c.eax);  // 003184FF push eax
    c.ecx = c.esp + 0x18u;  // 00318500 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00318504 push ecx
    CallAt(c, R32(c.edx + 0x84u), 0x0031850B);  // 00318505 call [edx+0x84]
    c.esp = c.esp + 0x14u;  // 0031850B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0031850E lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00318512 mov esi, eax
    CallAt(c, 0x0011D640, 0x00318519);  // 00318514 call 0x0011D640
    if (c.esi == 0) goto loc_00318568;  // 0031851B jz 0x00318568
    c.eax = c.esi;  // 0031851D mov eax, esi
    c.eax = c.eax & 0xFFFu;  // 0031851F and eax, 0xFFF
    c.edx = 0u;  // 00318524 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00318542;  // 0031852B jnl 0x00318542
    c.ecx = R32(c.eax * 8 + 0x97A96Cu);  // 0031852D mov ecx, [eax*8+0x97A96C]
    c.esi = c.esi >> 12u;  // 00318534 shr esi, 0x0C
    if (c.esi != c.ecx) goto loc_00318542;  // 00318539 jnz 0x00318542
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 0031853B mov edx, [eax*8+0x97A968]
loc_00318542:
    c.ecx = R32(c.edi + 0x8u);  // 00318542 mov ecx, [edi+0x08]
    c.edx = R32(c.edx + 0x248u);  // 00318545 mov edx, [edx+0x248]
    LoadSS(c, 0, R32(c.edx + 0x294u));  // 0031854B movss xmm0, dword ptr [edx+0x294]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDD8u);  // 00318553 mulss xmm0, [0x0083EDD8]
    c.eax = R32(c.ecx);  // 0031855B mov eax, [ecx]
    Push(c, 0x1u);  // 0031855D push 0x01
    Push(c, c.ecx);  // 0031855F push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00318560 movss [esp], xmm0
    CallAt(c, R32(c.eax + 0x4Cu), 0x00318568);  // 00318565 call [eax+0x4C]
loc_00318568:
    c.esi = Pop(c);  // 00318568 pop esi
loc_00318569:
    c.edi = Pop(c);  // 00318569 pop edi
    c.ecx = Pop(c);  // 0031856A pop ecx
    return Ret(c, 0x4);  // 0031856B ret 0x04
}

// ChapterMenu_Draw: the chapter menu drawn: its background (0x5e270), panels (0x310010) and buttons (+0x3c methods) as its flags allow, then the menu (0x314c30)
void ChapterMenu_Draw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 0031B120 push edi
    c.edi = c.ecx;  // 0031B121 mov edi, ecx
    c.eax = R32(c.edi + 0x58u);  // 0031B123 mov eax, [edi+0x58]
    if (c.eax != 0x1u) {  // 0031B129 jz 0x0031B130
        if (c.eax != 0x2u) goto loc_0031B13C;  // 0031B12E jnz 0x0031B13C
    }
    c.eax = c.edi + 0x60u;  // 0031B130 lea eax, [edi+0x60]
    Push(c, c.eax);  // 0031B133 push eax
    CallAt(c, 0x0005E270, 0x0031B139);  // 0031B134 call 0x0005E270
    c.esp = c.esp + 0x4u;  // 0031B139 add esp, 0x04
loc_0031B13C:
    Push(c, c.esi);  // 0031B13C push esi
    c.esi = R32(c.edi + 0x34u);  // 0031B13D mov esi, [edi+0x34]
    if (c.esi != 0) {  // 0031B142 jz 0x0031B149
        CallAt(c, 0x00310010, 0x0031B149);  // 0031B144 call 0x00310010
    }
    ua = R32(c.edi + 0x58u); ub = 0x2u;
    c.esi = Pop(c);  // 0031B14D pop esi
    if (ua == ub) goto loc_0031B15E;  // 0031B14E jz 0x0031B15E
    c.eax = R32(c.edi + 0x38u);  // 0031B150 mov eax, [edi+0x38]
    if (c.eax == 0) goto loc_0031B15E;  // 0031B155 jz 0x0031B15E
    c.ecx = c.eax;  // 0031B157 mov ecx, eax
    c.edx = R32(c.ecx);  // 0031B159 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x3Cu), 0x0031B15E);  // 0031B15B call [edx+0x3C]
loc_0031B15E:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x54u)));  // 0031B15E mov al, byte ptr [edi+0x54]
    if ((c.eax & 0xFF) == 0) goto loc_0031B173;  // 0031B163 jz 0x0031B173
    c.eax = R32(c.edi + 0x3Cu);  // 0031B165 mov eax, [edi+0x3C]
    if (c.eax == 0) goto loc_0031B173;  // 0031B16A jz 0x0031B173
    c.ecx = c.eax;  // 0031B16C mov ecx, eax
    c.eax = R32(c.ecx);  // 0031B16E mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x3Cu), 0x0031B173);  // 0031B170 call [eax+0x3C]
loc_0031B173:
    c.eax = R32(c.edi + 0x4Cu);  // 0031B173 mov eax, [edi+0x4C]
    if (c.eax != 0) {  // 0031B178 jz 0x0031B181
        c.ecx = c.eax;  // 0031B17A mov ecx, eax
        c.edx = R32(c.ecx);  // 0031B17C mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x3Cu), 0x0031B181);  // 0031B17E call [edx+0x3C]
    }
    c.ecx = c.edi;  // 0031B181 mov ecx, edi
    c.edi = Pop(c);  // 0031B183 pop edi
    return Jump(c, 0x00314C30);  // 0031B184 jmp 0x00314C30
}

// Dialog_Update: a dialog's update (0x314ba0): its timer (+0x54) counted down by the time given, the callback (+0x48) run when it ends, and its state set to 3 or 4 (+0xa0 method) by 0x95f8f8 (ret 4)
void Dialog_Update(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.esp + 0x4u);  // 0031F630 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0031F634 push esi
    Push(c, c.eax);  // 0031F635 push eax
    c.esi = c.ecx;  // 0031F636 mov esi, ecx
    CallAt(c, 0x00314BA0, 0x0031F63D);  // 0031F638 call 0x00314BA0
    LoadSS(c, 0, R32(c.esi + 0x54u));  // 0031F63D movss xmm0, dword ptr [esi+0x54]
    c.xmm[1] = X86Xmm{};  // 0031F642 xorps xmm1, xmm1
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_0031F663;  // 0031F648 jb 0x0031F663
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x8u);  // 0031F64A subss xmm0, [esp+0x08]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x54u, c.xmm[0].u[0]);  // 0031F653 movss [esi+0x54], xmm0
    if (!(fa > fb)) goto loc_0031F663;  // 0031F658 jbe 0x0031F663
    c.eax = R32(c.esi + 0x48u);  // 0031F65A mov eax, [esi+0x48]
    if (c.eax == 0) goto loc_0031F663;  // 0031F65F jz 0x0031F663
    CallAt(c, c.eax, 0x0031F663);  // 0031F661 call eax
loc_0031F663:
    c.eax = R32(0x95F8F8u);  // 0031F663 mov eax, [0x0095F8F8]
    ua = c.eax;
    c.ecx = c.esi;  // 0031F66A mov ecx, esi
    if (ua != 0) {  // 0031F66C jz 0x0031F67C
        c.edx = R32(c.esi);  // 0031F66E mov edx, [esi]
        Push(c, 0x3u);  // 0031F670 push 0x03
        CallAt(c, R32(c.edx + 0xA0u), 0x0031F678);  // 0031F672 call [edx+0xA0]
        c.esi = Pop(c);  // 0031F678 pop esi
        return Ret(c, 0x4);  // 0031F679 ret 0x04
    }
    c.eax = R32(c.esi);  // 0031F67C mov eax, [esi]
    Push(c, 0x4u);  // 0031F67E push 0x04
    CallAt(c, R32(c.eax + 0xA0u), 0x0031F686);  // 0031F680 call [eax+0xA0]
    c.esi = Pop(c);  // 0031F686 pop esi
    return Ret(c, 0x4);  // 0031F687 ret 0x04
}

// Panel_GetDefaultPicture: a panel's picture (+0x34 of edi) made on first use: a 0x40-byte picture (0x317050) with a grey quad over the unit square
void Panel_GetDefaultPicture(X86Context& c) {
    c.eax = R32(c.edi + 0x34u);  // 00320170 mov eax, [edi+0x34]
    c.esp = c.esp - 0x50u;  // 00320173 sub esp, 0x50
    if (c.eax != 0) goto loc_003202D4;  // 00320178 jnz 0x003202D4
    Push(c, 0x40u);  // 0032017E push 0x40
    CallAt(c, 0x00042C10, 0x00320185);  // 00320180 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00320185 add esp, 0x04
    if (c.eax != 0) {  // 0032018A jz 0x0032019C
        Push(c, c.esi);  // 0032018C push esi
        Push(c, 0x82D26Cu);  // 0032018D push 0x82D26C
        c.esi = c.eax;  // 00320192 mov esi, eax
        CallAt(c, 0x00317050, 0x00320199);  // 00320194 call 0x00317050
        c.esi = Pop(c);  // 00320199 pop esi
        goto loc_0032019E;  // 0032019A jmp 0x0032019E
    }
    c.eax = 0u;  // 0032019C xor eax, eax
loc_0032019E:
    c.xmm[0] = X86Xmm{};  // 0032019E xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB90u));  // 003201A1 movss xmm1, dword ptr [0x0083EB90]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003201A9 movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 003201AF mov edx, [esp+0x08]
    W32(c.esp + 0x24u, c.edx);  // 003201B3 mov [esp+0x24], edx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003201B7 movss [esp+0x04], xmm0
    c.ecx = R32(c.esp + 0x4u);  // 003201BD mov ecx, [esp+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 003201C1 mov [esp+0x20], ecx
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 003201C5 movss [esp+0x04], xmm1
    c.edx = R32(c.esp + 0x4u);  // 003201CB mov edx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 003201CF mov [esp+0x2C], edx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003201D3 movss [esp+0x0C], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 003201D9 mov ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 003201DD mov [esp+0x28], ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003201E1 movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 003201E7 mov edx, [esp+0x0C]
    W32(c.esp + 0x34u, c.edx);  // 003201EB mov [esp+0x34], edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003201EF movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 003201F5 mov ecx, [esp+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 003201F9 mov [esp+0x30], ecx
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 003201FD movss [esp+0x08], xmm1
    c.edx = R32(c.esp + 0x8u);  // 00320203 mov edx, [esp+0x08]
    W32(c.esp + 0x3Cu, c.edx);  // 00320207 mov [esp+0x3C], edx
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0032020B movss [esp+0x04], xmm1
    c.ecx = R32(c.esp + 0x4u);  // 00320211 mov ecx, [esp+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 00320215 mov [esp+0x38], ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00320219 movss [esp+0x0C], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 0032021F mov ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.ecx);  // 00320223 mov [esp+0x40], ecx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00320227 movss [esp+0x04], xmm0
    c.edx = R32(c.esp + 0x4u);  // 0032022D mov edx, [esp+0x04]
    W32(c.esp + 0x44u, c.edx);  // 00320231 mov [esp+0x44], edx
    Push(c, c.ebx);  // 00320235 push ebx
    SetLow8(c.ebx, 0x80u);  // 00320236 mov bl, 0x80
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00320238 movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 0032023E mov edx, [esp+0x10]
    W32(c.esp + 0x50u, c.edx);  // 00320242 mov [esp+0x50], edx
    SetLow8(c.edx, 0xFFu);  // 00320246 mov dl, 0xFF
    W8(c.esp + 0x5u, uint8_t((c.edx & 0xFF)));  // 00320248 mov byte ptr [esp+0x05], dl
    W8(c.esp + 0x7u, uint8_t((c.edx & 0xFF)));  // 0032024C mov byte ptr [esp+0x07], dl
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00320250 movss [esp+0x0C], xmm1
    c.ecx = R32(c.esp + 0xCu);  // 00320256 mov ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.ecx);  // 0032025A mov [esp+0x4C], ecx
    W8(c.esp + 0x4u, uint8_t((c.ebx & 0xFF)));  // 0032025E mov byte ptr [esp+0x04], bl
    W8(c.esp + 0x6u, uint8_t((c.ebx & 0xFF)));  // 00320262 mov byte ptr [esp+0x06], bl
    c.ecx = R32(c.esp + 0x4u);  // 00320266 mov ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 0032026A mov [esp+0x14], ecx
    W8(c.esp + 0x5u, uint8_t((c.edx & 0xFF)));  // 0032026E mov byte ptr [esp+0x05], dl
    W8(c.esp + 0x7u, uint8_t((c.edx & 0xFF)));  // 00320272 mov byte ptr [esp+0x07], dl
    W8(c.esp + 0x4u, uint8_t((c.ebx & 0xFF)));  // 00320276 mov byte ptr [esp+0x04], bl
    W8(c.esp + 0x6u, uint8_t((c.ebx & 0xFF)));  // 0032027A mov byte ptr [esp+0x06], bl
    c.ecx = R32(c.esp + 0x4u);  // 0032027E mov ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 00320282 mov [esp+0x18], ecx
    W8(c.esp + 0x5u, uint8_t((c.edx & 0xFF)));  // 00320286 mov byte ptr [esp+0x05], dl
    W8(c.esp + 0x7u, uint8_t((c.edx & 0xFF)));  // 0032028A mov byte ptr [esp+0x07], dl
    Push(c, 0x82DFEBu);  // 0032028E push 0x82DFEB
    W8(c.esp + 0x8u, uint8_t((c.ebx & 0xFF)));  // 00320293 mov byte ptr [esp+0x08], bl
    W8(c.esp + 0xAu, uint8_t((c.ebx & 0xFF)));  // 00320297 mov byte ptr [esp+0x0A], bl
    c.ecx = R32(c.esp + 0x8u);  // 0032029B mov ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.ecx);  // 0032029F mov [esp+0x20], ecx
    Push(c, 0x0u);  // 003202A3 push 0x00
    Push(c, 0x0u);  // 003202A5 push 0x00
    c.ecx = c.esp + 0x20u;  // 003202A7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 003202AB push ecx
    W8(c.esp + 0x15u, uint8_t((c.edx & 0xFF)));  // 003202AC mov byte ptr [esp+0x15], dl
    W8(c.esp + 0x17u, uint8_t((c.edx & 0xFF)));  // 003202B0 mov byte ptr [esp+0x17], dl
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 003202B4 mov byte ptr [esp+0x14], bl
    W8(c.esp + 0x16u, uint8_t((c.ebx & 0xFF)));  // 003202B8 mov byte ptr [esp+0x16], bl
    c.edx = R32(c.esp + 0x14u);  // 003202BC mov edx, [esp+0x14]
    c.ecx = c.esp + 0x34u;  // 003202C0 lea ecx, [esp+0x34]
    W32(c.edi + 0x34u, c.eax);  // 003202C4 mov [edi+0x34], eax
    W32(c.esp + 0x30u, c.edx);  // 003202C7 mov [esp+0x30], edx
    c.edx = R32(c.eax);  // 003202CB mov edx, [eax]
    Push(c, c.ecx);  // 003202CD push ecx
    c.ecx = c.eax;  // 003202CE mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x003202D3);  // 003202D0 call [edx+0x3C]
    c.ebx = Pop(c);  // 003202D3 pop ebx
loc_003202D4:
    c.eax = R32(c.edi + 0x34u);  // 003202D4 mov eax, [edi+0x34]
    c.esp = c.esp + 0x50u;  // 003202D7 add esp, 0x50
    return Ret(c);  // 003202DA ret
}

// UIPicture_SetColor: each vertex of each quad of a picture given the colour (ARGB turned to ABGR, 0x5df90) (ret 4)
void UIPicture_SetColor(X86Context& c) {
    Push(c, c.ebx);  // 003219D0 push ebx
    Push(c, c.ebp);  // 003219D1 push ebp
    c.ebp = c.ecx;  // 003219D2 mov ebp, ecx
    c.eax = R32(c.ebp + 0x28u);  // 003219D4 mov eax, [ebp+0x28]
    c.ebx = 0u;  // 003219D7 xor ebx, ebx
    if (int32_t(c.eax) == 0) goto loc_00321A36;  // 003219DB jbe 0x00321A36
    c.eax = R32(c.esp + 0xCu);  // 003219DD mov eax, [esp+0x0C]
    Push(c, c.esi);  // 003219E1 push esi
    Push(c, c.edi);  // 003219E2 push edi
    c.edi = R32(c.esp + 0x14u);  // 003219E3 mov edi, [esp+0x14]
    c.edi = c.edi >> 24u;  // 003219E7 shr edi, 0x18
    c.eax = c.eax >> 16u;  // 003219EA shr eax, 0x10
    c.edi = c.edi << 8u;  // 003219ED shl edi, 0x08
    c.eax = (c.eax & 0xFF);  // 003219F0 movzx eax, al
    c.edi = c.edi | c.eax;  // 003219F3 or edi, eax
    c.eax = R32(c.esp + 0x14u);  // 003219F5 mov eax, [esp+0x14]
    c.edi = c.edi << 8u;  // 003219F9 shl edi, 0x08
    c.ecx = ((c.eax >> 8) & 0xFF);  // 003219FC movzx ecx, ah
    c.edi = c.edi | c.ecx;  // 003219FF or edi, ecx
    c.edx = (c.eax & 0xFF);  // 00321A01 movzx edx, al
    c.edi = c.edi << 8u;  // 00321A04 shl edi, 0x08
    c.edi = c.edi | c.edx;  // 00321A07 or edi, edx
    c.esp = c.esp;  // 00321A09 lea esp, [esp]
loc_00321A10:
    c.esi = 0u;  // 00321A10 xor esi, esi
loc_00321A12:
    c.eax = R32(c.ebp + 0x20u);  // 00321A12 mov eax, [ebp+0x20]
    c.ecx = R32(c.eax + c.ebx * 4);  // 00321A15 mov ecx, [eax+ebx*4]
    Push(c, c.edi);  // 00321A18 push edi
    c.ecx = c.ecx + 0x40u;  // 00321A19 add ecx, 0x40
    Push(c, c.esi);  // 00321A1C push esi
    Push(c, c.ecx);  // 00321A1D push ecx
    CallAt(c, 0x0005DF90, 0x00321A23);  // 00321A1E call 0x0005DF90
    c.esp = c.esp + 0xCu;  // 00321A23 add esp, 0x0C
    c.esi = c.esi + 1u;  // 00321A26 inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00321A12;  // 00321A2A jl 0x00321A12
    c.eax = R32(c.ebp + 0x28u);  // 00321A2C mov eax, [ebp+0x28]
    c.ebx = c.ebx + 1u;  // 00321A2F inc ebx
    if (c.ebx < c.eax) goto loc_00321A10;  // 00321A32 jb 0x00321A10
    c.edi = Pop(c);  // 00321A34 pop edi
    c.esi = Pop(c);  // 00321A35 pop esi
loc_00321A36:
    c.ebp = Pop(c);  // 00321A36 pop ebp
    c.ebx = Pop(c);  // 00321A37 pop ebx
    return Ret(c, 0x4);  // 00321A38 ret 0x04
}

// FE_SetupWeaponPictures: the weapon pictures of a menu panel looked up by the weapons' names with '_' for spaces (0x321650), then the 0x84 pictures after them made opaque white (+0x70 method) (ret 4)
void FE_SetupWeaponPictures(X86Context& c) {
    c.esp = c.esp - 0x84u;  // 00323870 sub esp, 0x84
    Push(c, c.ebp);  // 00323876 push ebp
    c.ebp = R32(c.esp + 0x8Cu);  // 00323877 mov ebp, [esp+0x8C]
    Push(c, c.esi);  // 0032387E push esi
    c.esi = c.eax;  // 0032387F mov esi, eax
    c.eax = R32(c.esi + 0x18u);  // 00323881 mov eax, [esi+0x18]
    if (c.eax != 0) goto loc_00323960;  // 00323886 jnz 0x00323960
    c.eax = R32(0x95F4D4u);  // 0032388C mov eax, [0x0095F4D4]
    Push(c, c.ebx);  // 00323891 push ebx
    Push(c, c.edi);  // 00323892 push edi
    c.edi = 0x1u;  // 00323893 mov edi, 0x01
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_0032392C;  // 0032389A jl 0x0032392C
    SetLow8(c.ebx, 0x5Fu);  // 003238A0 mov bl, 0x5F
loc_003238A2:
    c.eax = R32(0x95F4D8u);  // 003238A2 mov eax, [0x0095F4D8]
    c.eax = R32(c.eax + c.edi * 4);  // 003238A7 mov eax, [eax+edi*4]
    c.edx = R32(c.eax + 0x584u);  // 003238AA mov edx, [eax+0x584]
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_0032391E;  // 003238B3 jz 0x0032391E
    c.eax = 0u;  // 003238B5 xor eax, eax
loc_003238B7:
    SetLow8(c.ecx, uint32_t(R8(c.edx + c.eax * 1)));  // 003238B7 mov cl, byte ptr [edx+eax*1]
    if ((c.ecx & 0xFF) == 0) goto loc_003238D5;  // 003238BC jz 0x003238D5
    if ((c.ecx & 0xFF) == 0x24u) {  // 003238C1 jnz 0x003238C9
        W8(c.esp + c.eax * 1 + 0x14u, uint8_t((c.ebx & 0xFF)));  // 003238C3 mov byte ptr [esp+eax*1+0x14], bl
        goto loc_003238CD;  // 003238C7 jmp 0x003238CD
    }
    W8(c.esp + c.eax * 1 + 0x14u, uint8_t((c.ecx & 0xFF)));  // 003238C9 mov byte ptr [esp+eax*1+0x14], cl
loc_003238CD:
    c.eax = c.eax + 1u;  // 003238CD inc eax
    if (int32_t(c.eax) < int32_t(0x7Cu)) goto loc_003238B7;  // 003238D1 jl 0x003238B7
    goto loc_003238DA;  // 003238D3 jmp 0x003238DA
loc_003238D5:
    W8(c.esp + c.eax * 1 + 0x14u, uint8_t(0x0u));  // 003238D5 mov byte ptr [esp+eax*1+0x14], 0x00
loc_003238DA:
    c.eax = c.esp + 0x14u;  // 003238DA lea eax, [esp+0x14]
    c.edx = c.eax + 0x1u;  // 003238DE lea edx, [eax+0x01]
loc_003238E1:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 003238E1 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 003238E3 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_003238E1;  // 003238E6 jnz 0x003238E1
    c.eax = c.eax - c.edx;  // 003238E8 sub eax, edx
    c.edx = R32(0x82DC0Cu);  // 003238EA mov edx, [0x0082DC0C]
    c.ecx = c.esp + c.eax * 1 + 0x14u;  // 003238F0 lea ecx, [esp+eax*1+0x14]
    SetLow8(c.eax, uint32_t(R8(0x82DC10u)));  // 003238F4 mov al, byte ptr [0x0082DC10]
    W32(c.ecx, c.edx);  // 003238F9 mov [ecx], edx
    W8(c.ecx + 0x4u, uint8_t((c.eax & 0xFF)));  // 003238FB mov byte ptr [ecx+0x04], al
    c.ecx = c.esp + 0x14u;  // 003238FE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00323902 push ecx
    c.eax = c.ebp;  // 00323903 mov eax, ebp
    CallAt(c, 0x00321650, 0x0032390A);  // 00323905 call 0x00321650
    W32(c.esi + c.edi * 4 + 0x18u, c.eax);  // 0032390A mov [esi+edi*4+0x18], eax
    if (c.eax != R32(0x95F904u)) goto loc_0032391E;  // 00323914 jnz 0x0032391E
    W32(c.esi + c.edi * 4 + 0x18u, 0x0u);  // 00323916 mov dword ptr [esi+edi*4+0x18], 0x00
loc_0032391E:
    c.eax = R32(0x95F4D4u);  // 0032391E mov eax, [0x0095F4D4]
    c.edi = c.edi + 1u;  // 00323923 inc edi
    if (int32_t(c.edi) <= int32_t(c.eax)) goto loc_003238A2;  // 00323926 jle 0x003238A2
loc_0032392C:
    c.esi = c.esi + 0x8u;  // 0032392C add esi, 0x08
    c.edi = 0x84u;  // 0032392F mov edi, 0x84
    SetLow8(c.ebx, 0xFFu);  // 00323934 mov bl, 0xFF
loc_00323936:
    c.eax = R32(c.esi);  // 00323936 mov eax, [esi]
    if (c.eax != 0) {  // 0032393A jz 0x00323958
        c.ecx = c.eax;  // 0032393C mov ecx, eax
        c.edx = R32(c.ecx);  // 0032393E mov edx, [ecx]
        W8(c.esp + 0x10u, uint8_t((c.ebx & 0xFF)));  // 00323940 mov byte ptr [esp+0x10], bl
        W8(c.esp + 0x11u, uint8_t((c.ebx & 0xFF)));  // 00323944 mov byte ptr [esp+0x11], bl
        W8(c.esp + 0x12u, uint8_t((c.ebx & 0xFF)));  // 00323948 mov byte ptr [esp+0x12], bl
        W8(c.esp + 0x13u, uint8_t((c.ebx & 0xFF)));  // 0032394C mov byte ptr [esp+0x13], bl
        c.eax = R32(c.esp + 0x10u);  // 00323950 mov eax, [esp+0x10]
        Push(c, c.eax);  // 00323954 push eax
        CallAt(c, R32(c.edx + 0x70u), 0x00323958);  // 00323955 call [edx+0x70]
    }
    c.esi = c.esi + 0x4u;  // 00323958 add esi, 0x04
    c.edi = c.edi - 1u;  // 0032395B dec edi
    if (c.edi != 0) goto loc_00323936;  // 0032395C jnz 0x00323936
    c.edi = Pop(c);  // 0032395E pop edi
    c.ebx = Pop(c);  // 0032395F pop ebx
loc_00323960:
    c.esi = Pop(c);  // 00323960 pop esi
    c.ebp = Pop(c);  // 00323961 pop ebp
    c.esp = c.esp + 0x84u;  // 00323962 add esp, 0x84
    return Ret(c, 0x4);  // 00323968 ret 0x04
}

// UIMenuItem_Init: a menu item (edi, vtable 0x8290c8) made: its text object (0x315b10 or 0x320690) with the font and string given, its owner and flags set, its handler run (+0x94) (ret 0xc)
void UIMenuItem_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0032A7E0 push ebx
    Push(c, c.ebp);  // 0032A7E1 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 0032A7E2 mov ebp, [esp+0x10]
    Push(c, c.esi);  // 0032A7E6 push esi
    c.esi = c.eax;  // 0032A7E7 mov esi, eax
    ua = c.esi; ub = 0x8u;
    W32(c.edi, 0x8290C8u);  // 0032A7EC mov dword ptr [edi], 0x8290C8
    if (ua == ub) {  // 0032A7F2 jnz 0x0032A802
        c.eax = R32(c.ebp);  // 0032A7F4 mov eax, [ebp]
        c.ecx = c.ebp;  // 0032A7F7 mov ecx, ebp
        CallAt(c, R32(c.eax + 0xA8u), 0x0032A7FF);  // 0032A7F9 call [eax+0xA8]
        c.esi = R32(c.eax + 0x8u);  // 0032A7FF mov esi, [eax+0x08]
    }
    if (R32(c.esp + 0x18u) == 0x1u) {  // 0032A807 jnz 0x0032A84F
        Push(c, 0x60u);  // 0032A809 push 0x60
        CallAt(c, 0x00042C10, 0x0032A810);  // 0032A80B call 0x00042C10
        c.ebx = 0u;  // 0032A810 xor ebx, ebx
        c.esp = c.esp + 0x4u;  // 0032A812 add esp, 0x04
        if (c.eax != c.ebx) {  // 0032A817 jz 0x0032A84B
            c.edx = R32(c.esp + 0x10u);  // 0032A819 mov edx, [esp+0x10]
            W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 0032A81D mov byte ptr [esp+0x18], bl
            W8(c.esp + 0x19u, uint8_t((c.ebx & 0xFF)));  // 0032A821 mov byte ptr [esp+0x19], bl
            W8(c.esp + 0x1Au, uint8_t((c.ebx & 0xFF)));  // 0032A825 mov byte ptr [esp+0x1A], bl
            W8(c.esp + 0x1Bu, uint8_t((c.ebx & 0xFF)));  // 0032A829 mov byte ptr [esp+0x1B], bl
            c.ecx = R32(c.esp + 0x18u);  // 0032A82D mov ecx, [esp+0x18]
            Push(c, c.ecx);  // 0032A831 push ecx
            Push(c, c.ebx);  // 0032A832 push ebx
            Push(c, c.ebx);  // 0032A833 push ebx
            Push(c, 0x3F800000u);  // 0032A834 push 0x3F800000
            Push(c, 0x2u);  // 0032A839 push 0x02
            Push(c, c.ebx);  // 0032A83B push ebx
            Push(c, c.ebx);  // 0032A83C push ebx
            Push(c, c.ebx);  // 0032A83D push ebx
            Push(c, c.edx);  // 0032A83E push edx
            Push(c, c.esi);  // 0032A83F push esi
            c.esi = c.eax;  // 0032A840 mov esi, eax
            CallAt(c, 0x00315B10, 0x0032A847);  // 0032A842 call 0x00315B10
            c.esi = c.eax;  // 0032A847 mov esi, eax
            goto loc_0032A8AD;  // 0032A849 jmp 0x0032A8AD
        }
        c.esi = 0u;  // 0032A84B xor esi, esi
        goto loc_0032A8AD;  // 0032A84D jmp 0x0032A8AD
    }
    Push(c, 0x98u);  // 0032A84F push 0x98
    CallAt(c, 0x00042C10, 0x0032A859);  // 0032A854 call 0x00042C10
    c.ebx = 0u;  // 0032A859 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0032A85B add esp, 0x04
    if (c.eax != c.ebx) {  // 0032A860 jz 0x0032A890
        W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 0032A862 mov byte ptr [esp+0x14], bl
        W8(c.esp + 0x15u, uint8_t((c.ebx & 0xFF)));  // 0032A866 mov byte ptr [esp+0x15], bl
        W8(c.esp + 0x16u, uint8_t((c.ebx & 0xFF)));  // 0032A86A mov byte ptr [esp+0x16], bl
        W8(c.esp + 0x17u, uint8_t((c.ebx & 0xFF)));  // 0032A86E mov byte ptr [esp+0x17], bl
        c.ecx = R32(c.esp + 0x14u);  // 0032A872 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 0032A876 push ecx
        Push(c, 0x3F800000u);  // 0032A877 push 0x3F800000
        Push(c, 0x2u);  // 0032A87C push 0x02
        Push(c, c.ebx);  // 0032A87E push ebx
        Push(c, c.ebx);  // 0032A87F push ebx
        Push(c, c.ebx);  // 0032A880 push ebx
        Push(c, c.esi);  // 0032A881 push esi
        Push(c, c.eax);  // 0032A882 push eax
        c.ecx = 0u;  // 0032A883 xor ecx, ecx
        c.edx = 0u;  // 0032A885 xor edx, edx
        CallAt(c, 0x00320690, 0x0032A88C);  // 0032A887 call 0x00320690
        c.esi = c.eax;  // 0032A88C mov esi, eax
        goto loc_0032A892;  // 0032A88E jmp 0x0032A892
    }
    c.esi = 0u;  // 0032A890 xor esi, esi
loc_0032A892:
    c.eax = R32(c.esp + 0x18u);  // 0032A892 mov eax, [esp+0x18]
    c.edx = R32(c.esi);  // 0032A896 mov edx, [esi]
    Push(c, c.eax);  // 0032A898 push eax
    c.ecx = c.esi;  // 0032A899 mov ecx, esi
    CallAt(c, R32(c.edx + 0x13Cu), 0x0032A8A1);  // 0032A89B call [edx+0x13C]
    c.eax = R32(c.esp + 0x10u);  // 0032A8A1 mov eax, [esp+0x10]
    c.edx = R32(c.esi);  // 0032A8A5 mov edx, [esi]
    Push(c, c.eax);  // 0032A8A7 push eax
    c.ecx = c.esi;  // 0032A8A8 mov ecx, esi
    CallAt(c, R32(c.edx + 0x78u), 0x0032A8AD);  // 0032A8AA call [edx+0x78]
loc_0032A8AD:
    W32(c.edi + 0x10u, c.esi);  // 0032A8AD mov [edi+0x10], esi
    W32(c.edi + 0x4u, c.ebp);  // 0032A8B0 mov [edi+0x04], ebp
    c.edx = R32(c.ebp);  // 0032A8B3 mov edx, [ebp]
    c.ecx = c.ebp;  // 0032A8B6 mov ecx, ebp
    CallAt(c, R32(c.edx + 0xA4u), 0x0032A8BE);  // 0032A8B8 call [edx+0xA4]
    W8(c.edi + 0x14u, uint8_t((c.eax & 0xFF)));  // 0032A8BE mov byte ptr [edi+0x14], al
    c.eax = c.eax | 0xFFFFFFFFu;  // 0032A8C1 or eax, 0xFFFFFFFF
    ua = c.esi; ub = c.ebx;
    W8(c.edi + 0x15u, uint8_t((c.ebx & 0xFF)));  // 0032A8C6 mov byte ptr [edi+0x15], bl
    W8(c.edi + 0x16u, uint8_t((c.ebx & 0xFF)));  // 0032A8C9 mov byte ptr [edi+0x16], bl
    W16(c.edi + 0x8u, uint16_t((c.eax & 0xFFFF)));  // 0032A8CC mov word ptr [edi+0x08], ax
    W16(c.edi + 0xAu, uint16_t((c.eax & 0xFFFF)));  // 0032A8D0 mov word ptr [edi+0x0A], ax
    W16(c.edi + 0xCu, uint16_t((c.eax & 0xFFFF)));  // 0032A8D4 mov word ptr [edi+0x0C], ax
    W16(c.edi + 0xEu, uint16_t((c.eax & 0xFFFF)));  // 0032A8D8 mov word ptr [edi+0x0E], ax
    if (ua != ub) {  // 0032A8DC jz 0x0032A8E7
        c.eax = R32(c.esi);  // 0032A8DE mov eax, [esi]
        Push(c, 0x1u);  // 0032A8E0 push 0x01
        c.ecx = c.esi;  // 0032A8E2 mov ecx, esi
        CallAt(c, R32(c.eax + 0x40u), 0x0032A8E7);  // 0032A8E4 call [eax+0x40]
    }
    c.edx = R32(c.edi);  // 0032A8E7 mov edx, [edi]
    c.ecx = c.edi;  // 0032A8E9 mov ecx, edi
    CallAt(c, R32(c.edx + 0x94u), 0x0032A8F1);  // 0032A8EB call [edx+0x94]
    W8(c.edi + 0x17u, uint8_t(0x1u));  // 0032A8F1 mov byte ptr [edi+0x17], 0x01
    c.eax = R32(c.esi);  // 0032A8F5 mov eax, [esi]
    Push(c, c.ebx);  // 0032A8F7 push ebx
    c.ecx = c.esi;  // 0032A8F8 mov ecx, esi
    CallAt(c, R32(c.eax + 0x40u), 0x0032A8FD);  // 0032A8FA call [eax+0x40]
    c.esi = Pop(c);  // 0032A8FD pop esi
    c.ebp = Pop(c);  // 0032A8FE pop ebp
    c.eax = c.edi;  // 0032A8FF mov eax, edi
    c.ebx = Pop(c);  // 0032A901 pop ebx
    return Ret(c, 0xC);  // 0032A902 ret 0x0C
}

// UIText_SetWrappedText: a text object's string split at its line breaks (0x82d288) into lines laid out in turn (0x320f20), the count kept (+0x78, at most +0x7c), the text set and the lines laid out (0x3202e0) (ret 4)
void UIText_SetWrappedText(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x108u;  // 0032B830 sub esp, 0x108
    Push(c, c.esi);  // 0032B836 push esi
    Push(c, c.edi);  // 0032B837 push edi
    c.edi = c.ecx;  // 0032B838 mov edi, ecx
    c.ecx = R32(c.esp + 0x114u);  // 0032B83A mov ecx, [esp+0x114]
    c.eax = R32(c.edi);  // 0032B841 mov eax, [edi]
    Push(c, c.ecx);  // 0032B843 push ecx
    c.ecx = c.edi;  // 0032B844 mov ecx, edi
    CallAt(c, R32(c.eax + 0x134u), 0x0032B84C);  // 0032B846 call [eax+0x134]
    c.ecx = c.eax;  // 0032B84C mov ecx, eax
    W32(c.esp + 0x114u, c.eax);  // 0032B84E mov [esp+0x114], eax
    c.esi = c.ecx + 0x1u;  // 0032B855 lea esi, [ecx+0x01]
loc_0032B858:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 0032B858 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 0032B85A inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_0032B858;  // 0032B85D jnz 0x0032B858
    Push(c, c.ebx);  // 0032B85F push ebx
    Push(c, c.ebp);  // 0032B860 push ebp
    c.ecx = c.ecx - c.esi;  // 0032B861 sub ecx, esi
    c.ebp = 0u;  // 0032B863 xor ebp, ebp
    c.edx = 0u;  // 0032B865 xor edx, edx
    ua = c.ecx; ub = c.ebp;
    c.esi = 0x1u;  // 0032B869 mov esi, 0x01
    if (int32_t(ua) <= int32_t(ub)) goto loc_0032B87C;  // 0032B86E jle 0x0032B87C
loc_0032B870:
    if (uint32_t(R8(c.edx + c.eax * 1)) == 0xAu) {  // 0032B874 jnz 0x0032B877
        c.esi = c.esi + 1u;  // 0032B876 inc esi
    }
    c.edx = c.edx + 1u;  // 0032B877 inc edx
    if (int32_t(c.edx) < int32_t(c.ecx)) goto loc_0032B870;  // 0032B87A jl 0x0032B870
loc_0032B87C:
    c.ecx = R32(c.edi + 0x7Cu);  // 0032B87C mov ecx, [edi+0x7C]
    c.edx = c.esi - 0x1u;  // 0032B87F lea edx, [esi-0x01]
    if (int32_t(c.edx) < int32_t(c.ecx)) {  // 0032B884 jnl 0x0032B88B
        W32(c.edi + 0x78u, c.esi);  // 0032B886 mov [edi+0x78], esi
        goto loc_0032B88E;  // 0032B889 jmp 0x0032B88E
    }
    W32(c.edi + 0x78u, c.ecx);  // 0032B88B mov [edi+0x78], ecx
loc_0032B88E:
    ua = R32(c.edi + 0x78u); ub = c.ebp;
    W32(c.esp + 0x14u, c.ebp);  // 0032B891 mov [esp+0x14], ebp
    if (int32_t(ua) <= int32_t(ub)) goto loc_0032B904;  // 0032B895 jle 0x0032B904
    W32(c.esp + 0x10u, c.ebp);  // 0032B897 mov [esp+0x10], ebp
    goto loc_0032B8A4;  // 0032B89B jmp 0x0032B8A4
loc_0032B89D:
    c.eax = R32(c.esp + 0x11Cu);  // 0032B89D mov eax, [esp+0x11C]
loc_0032B8A4:
    c.ebx = c.eax + c.ebp * 1;  // 0032B8A4 lea ebx, [eax+ebp*1]
    Push(c, 0x82D288u);  // 0032B8A7 push 0x82D288
    Push(c, c.ebx);  // 0032B8AC push ebx
    CallAt(c, 0x001EF010, 0x0032B8B2);  // 0032B8AD call 0x001EF010
    c.esi = c.eax;  // 0032B8B2 mov esi, eax
    Push(c, c.esi);  // 0032B8B4 push esi
    c.eax = c.esp + 0x24u;  // 0032B8B5 lea eax, [esp+0x24]
    Push(c, c.ebx);  // 0032B8B9 push ebx
    Push(c, c.eax);  // 0032B8BA push eax
    CallAt(c, 0x001EED80, 0x0032B8C0);  // 0032B8BB call 0x001EED80
    c.ecx = R32(c.edi + 0x64u);  // 0032B8C0 mov ecx, [edi+0x64]
    c.edx = R32(c.edi + 0x38u);  // 0032B8C3 mov edx, [edi+0x38]
    c.eax = R32(c.edi + 0x18u);  // 0032B8C6 mov eax, [edi+0x18]
    c.ebx = R32(c.esp + 0x24u);  // 0032B8C9 mov ebx, [esp+0x24]
    c.esp = c.esp + 0x14u;  // 0032B8CD add esp, 0x14
    Push(c, c.ecx);  // 0032B8D0 push ecx
    W8(c.esp + c.esi * 1 + 0x1Cu, uint8_t(0x0u));  // 0032B8D1 mov byte ptr [esp+esi*1+0x1C], 0x00
    c.ebp = c.esi + c.ebp * 1 + 0x1u;  // 0032B8D6 lea ebp, [esi+ebp*1+0x01]
    c.esi = R32(c.edi + 0x80u);  // 0032B8DA mov esi, [edi+0x80]
    Push(c, c.edx);  // 0032B8E0 push edx
    Push(c, c.eax);  // 0032B8E1 push eax
    c.esi = c.esi + c.ebx;  // 0032B8E2 add esi, ebx
    c.eax = c.esp + 0x24u;  // 0032B8E4 lea eax, [esp+0x24]
    CallAt(c, 0x00320F20, 0x0032B8ED);  // 0032B8E8 call 0x00320F20
    c.eax = R32(c.esp + 0x14u);  // 0032B8ED mov eax, [esp+0x14]
    c.ecx = R32(c.edi + 0x78u);  // 0032B8F1 mov ecx, [edi+0x78]
    c.eax = c.eax + 1u;  // 0032B8F4 inc eax
    c.ebx = c.ebx + 0x20u;  // 0032B8F5 add ebx, 0x20
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);  // 0032B8FA mov [esp+0x14], eax
    W32(c.esp + 0x10u, c.ebx);  // 0032B8FE mov [esp+0x10], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_0032B89D;  // 0032B902 jl 0x0032B89D
loc_0032B904:
    c.eax = R32(c.edi + 0x80u);  // 0032B904 mov eax, [edi+0x80]
    c.eax = c.eax + 0x14u;  // 0032B90A add eax, 0x14
    c.eax = R32(c.eax);  // 0032B90D mov eax, [eax]
    ua = c.eax;
    c.ebp = Pop(c);  // 0032B911 pop ebp
    c.ebx = Pop(c);  // 0032B912 pop ebx
    if (ua != 0) {  // 0032B913 jz 0x0032B91A
        c.eax = c.eax + 0x6u;  // 0032B915 add eax, 0x06
        goto loc_0032B91C;  // 0032B918 jmp 0x0032B91C
    }
    c.eax = 0u;  // 0032B91A xor eax, eax
loc_0032B91C:
    Push(c, c.eax);  // 0032B91C push eax
    c.ecx = c.edi + 0x1Cu;  // 0032B91D lea ecx, [edi+0x1C]
    CallAt(c, 0x0011DD20, 0x0032B925);  // 0032B920 call 0x0011DD20
    c.esi = c.edi;  // 0032B925 mov esi, edi
    CallAt(c, 0x003202E0, 0x0032B92C);  // 0032B927 call 0x003202E0
    c.edi = Pop(c);  // 0032B92C pop edi
    c.esi = Pop(c);  // 0032B92D pop esi
    c.esp = c.esp + 0x108u;  // 0032B92E add esp, 0x108
    return Ret(c, 0x4);  // 0032B934 ret 0x04
}

// UIPicture_AddQuad: a quad (0xa8 bytes) added to a picture: set up (0x3173e0) from the positions and colours given, pushed on the picture's list, and the picture's centre (+0x14) set halfway between its bounds (ret 0x14)
void UIPicture_AddQuad(X86Context& c) {
    c.esp = c.esp - 0x48u;  // 0032CBA0 sub esp, 0x48
    c.edx = R32(c.esp + 0x58u);  // 0032CBA3 mov edx, [esp+0x58]
    Push(c, c.esi);  // 0032CBA7 push esi
    Push(c, c.edi);  // 0032CBA8 push edi
    c.edi = c.ecx;  // 0032CBA9 mov edi, ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 0032CBAB mov ecx, [esp+0x5C]
    c.eax = R32(c.edi);  // 0032CBAF mov eax, [edi]
    Push(c, c.ecx);  // 0032CBB1 push ecx
    Push(c, c.edx);  // 0032CBB2 push edx
    c.ecx = c.edi;  // 0032CBB3 mov ecx, edi
    CallAt(c, R32(c.eax + 0x1Cu), 0x0032CBB8);  // 0032CBB5 call [eax+0x1C]
    c.xmm[0] = X86Xmm{};  // 0032CBB8 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 0032CBBB movss xmm1, dword ptr [0x0083EB20]
    Push(c, 0xA8u);  // 0032CBC3 push 0xA8
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0032CBC8 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0032CBCE movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0032CBD4 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0032CBDA movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0032CBE0 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0032CBE6 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0032CBEC movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0032CBF2 movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0032CBF8 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0032CBFE movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0032CC04 movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0032CC0A movss [esp+0x50], xmm0
    CallAt(c, 0x00042C10, 0x0032CC15);  // 0032CC10 call 0x00042C10
    c.esi = c.eax;  // 0032CC15 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0032CC17 add esp, 0x04
    if (c.esi != 0) {  // 0032CC1C jz 0x0032CC7E
        LoadSS(c, 0, R32(0x922EB8u));  // 0032CC1E movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esi + 0xCu;  // 0032CC26 lea eax, [esi+0x0C]
        W32(c.esi, c.xmm[0].u[0]);  // 0032CC29 movss [esi], xmm0
        W32(c.eax, c.xmm[0].u[0]);  // 0032CC2D movss [eax], xmm0
        W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 0032CC31 movss [esi+0x04], xmm0
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0032CC36 movss [eax+0x04], xmm0
        W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 0032CC3B movss [esi+0x08], xmm0
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0032CC40 movss [eax+0x08], xmm0
        c.eax = c.eax + 0xCu;  // 0032CC45 add eax, 0x0C
        W32(c.eax, c.xmm[0].u[0]);  // 0032CC48 movss [eax], xmm0
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0032CC4C movss [eax+0x04], xmm0
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0032CC51 movss [eax+0x08], xmm0
        c.eax = c.eax + 0xCu;  // 0032CC56 add eax, 0x0C
        W32(c.eax, c.xmm[0].u[0]);  // 0032CC59 movss [eax], xmm0
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0032CC5D movss [eax+0x04], xmm0
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0032CC62 movss [eax+0x08], xmm0
        c.eax = c.esi + 0x40u;  // 0032CC67 lea eax, [esi+0x40]
        Push(c, c.eax);  // 0032CC6A push eax
        CallAt(c, 0x0005DDB0, 0x0032CC70);  // 0032CC6B call 0x0005DDB0
        c.esp = c.esp + 0x4u;  // 0032CC70 add esp, 0x04
        W8(c.esi + 0xA4u, uint8_t(0x1u));  // 0032CC73 mov byte ptr [esi+0xA4], 0x01
        c.eax = c.esi;  // 0032CC7A mov eax, esi
        goto loc_0032CC80;  // 0032CC7C jmp 0x0032CC80
    }
    c.eax = 0u;  // 0032CC7E xor eax, eax
loc_0032CC80:
    c.ecx = R32(c.edi + 0x8u);  // 0032CC80 mov ecx, [edi+0x08]
    c.edx = R32(c.esp + 0x58u);  // 0032CC83 mov edx, [esp+0x58]
    Push(c, c.ecx);  // 0032CC87 push ecx
    Push(c, c.edx);  // 0032CC88 push edx
    c.ecx = c.esp + 0x28u;  // 0032CC89 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0032CC8D push ecx
    c.ecx = R32(c.esp + 0x60u);  // 0032CC8E mov ecx, [esp+0x60]
    W32(c.esp + 0x68u, c.eax);  // 0032CC92 mov [esp+0x68], eax
    CallAt(c, 0x003173E0, 0x0032CC9B);  // 0032CC96 call 0x003173E0
    c.edx = c.esp + 0x5Cu;  // 0032CC9B lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0032CC9F push edx
    c.esi = c.edi + 0x20u;  // 0032CCA0 lea esi, [edi+0x20]
    CallAt(c, 0x000138C0, 0x0032CCA8);  // 0032CCA3 call 0x000138C0
    c.esi = R32(c.esp + 0x64u);  // 0032CCA8 mov esi, [esp+0x64]
    if (c.esi == 0) goto loc_0032CCC4;  // 0032CCAE jz 0x0032CCC4
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_0032CCC4;  // 0032CCB3 jz 0x0032CCC4
    Push(c, c.ebx);  // 0032CCB5 push ebx
    c.ebx = R32(c.edi);  // 0032CCB6 mov ebx, [edi]
    CallAt(c, 0x00322B30, 0x0032CCBD);  // 0032CCB8 call 0x00322B30
    Push(c, c.eax);  // 0032CCBD push eax
    c.ecx = c.edi;  // 0032CCBE mov ecx, edi
    CallAt(c, R32(c.ebx + 0x68u), 0x0032CCC3);  // 0032CCC0 call [ebx+0x68]
    c.ebx = Pop(c);  // 0032CCC3 pop ebx
loc_0032CCC4:
    c.eax = c.esp + 0x8u;  // 0032CCC4 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0032CCC8 push eax
    c.eax = c.edi;  // 0032CCC9 mov eax, edi
    CallAt(c, 0x0032C200, 0x0032CCD0);  // 0032CCCB call 0x0032C200
    c.ecx = c.esp + 0x14u;  // 0032CCD0 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0032CCD4 push ecx
    c.eax = c.edi;  // 0032CCD5 mov eax, edi
    CallAt(c, 0x0032C430, 0x0032CCDC);  // 0032CCD7 call 0x0032C430
    LoadSS(c, 0, R32(c.eax));  // 0032CCDC movss xmm0, dword ptr [eax]
    LoadSS(c, 4, R32(c.esp + 0x8u));  // 0032CCE0 movss xmm4, dword ptr [esp+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0032CCE6 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 3, R32(0x83EB24u));  // 0032CCEB movss xmm3, dword ptr [0x0083EB24]
    LoadSS(c, 5, R32(c.esp + 0xCu));  // 0032CCF3 movss xmm5, dword ptr [esp+0x0C]
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 0032CCF9 movss xmm2, dword ptr [eax+0x08]
    LoadSS(c, 6, R32(c.esp + 0x10u));  // 0032CCFE movss xmm6, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 0032CD04 subss xmm0, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[5].f[0];  // 0032CD08 subss xmm1, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 0032CD0C mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 0032CD10 addss xmm0, xmm4
    c.edi = c.edi + 0x14u;  // 0032CD14 add edi, 0x14
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[6].f[0];  // 0032CD17 subss xmm2, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0032CD1B mulss xmm1, xmm3
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0032CD1F movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 0032CD25 mov edx, [esp+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[5].f[0];  // 0032CD29 addss xmm1, xmm5
    W32(c.edi, c.edx);  // 0032CD2D mov [edi], edx
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 0032CD2F mulss xmm2, xmm3
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0032CD33 movss [esp+0x0C], xmm1
    c.eax = R32(c.esp + 0xCu);  // 0032CD39 mov eax, [esp+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[6].f[0];  // 0032CD3D addss xmm2, xmm6
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0032CD41 movss [esp+0x10], xmm2
    c.ecx = R32(c.esp + 0x10u);  // 0032CD47 mov ecx, [esp+0x10]
    W32(c.edi + 0x4u, c.eax);  // 0032CD4B mov [edi+0x04], eax
    W32(c.edi + 0x8u, c.ecx);  // 0032CD4E mov [edi+0x08], ecx
    c.edi = Pop(c);  // 0032CD51 pop edi
    c.esi = Pop(c);  // 0032CD52 pop esi
    c.esp = c.esp + 0x48u;  // 0032CD53 add esp, 0x48
    return Ret(c, 0x14);  // 0032CD56 ret 0x14
}

// UIText_SetLocalized: a text object's string set (+0x144 method) from a localized string (0x2984f0, the missing string 0x8379b4 when absent) or the text itself, with the width given (ret 0xc)
void UIText_SetLocalized(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0032EE50 mov eax, [esp+0x04]
    ua = c.eax;
    Push(c, c.ebx);  // 0032EE56 push ebx
    Push(c, c.esi);  // 0032EE57 push esi
    Push(c, c.edi);  // 0032EE58 push edi
    c.edi = R32(0x95F5D8u);  // 0032EE59 mov edi, [0x0095F5D8]
    c.ebx = c.ecx;  // 0032EE5F mov ebx, ecx
    c.esi = c.eax;  // 0032EE61 mov esi, eax
    if (ua == 0) goto loc_0032EEA5;  // 0032EE63 jz 0x0032EEA5
    CallAt(c, 0x00024440, 0x0032EE6A);  // 0032EE65 call 0x00024440
    Push(c, c.eax);  // 0032EE6A push eax
    c.eax = c.edi;  // 0032EE6B mov eax, edi
    CallAt(c, 0x002984F0, 0x0032EE72);  // 0032EE6D call 0x002984F0
    if (c.eax == 0) goto loc_0032EE82;  // 0032EE74 jz 0x0032EE82
    c.esi = R32(c.eax + 0x8u);  // 0032EE76 mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_0032EE82;  // 0032EE7B jnz 0x0032EE82
    c.esi = 0x8379B4u;  // 0032EE7D mov esi, 0x8379B4
loc_0032EE82:
    c.eax = R32(c.esp + 0x18u);  // 0032EE82 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 0032EE86 mov ecx, [esp+0x14]
    c.edi = R32(c.ebx);  // 0032EE8A mov edi, [ebx]
    Push(c, c.eax);  // 0032EE8C push eax
    Push(c, c.ecx);  // 0032EE8D push ecx
    Push(c, c.ecx);  // 0032EE8E push ecx
    c.ecx = c.esp;  // 0032EE8F mov ecx, esp
    Push(c, c.esi);  // 0032EE91 push esi
    CallAt(c, 0x0011EB50, 0x0032EE97);  // 0032EE92 call 0x0011EB50
    c.ecx = c.ebx;  // 0032EE97 mov ecx, ebx
    CallAt(c, R32(c.edi + 0x144u), 0x0032EE9F);  // 0032EE99 call [edi+0x144]
    c.edi = Pop(c);  // 0032EE9F pop edi
    c.esi = Pop(c);  // 0032EEA0 pop esi
    c.ebx = Pop(c);  // 0032EEA1 pop ebx
    return Ret(c, 0xC);  // 0032EEA2 ret 0x0C
loc_0032EEA5:
    c.edx = R32(c.esp + 0x18u);  // 0032EEA5 mov edx, [esp+0x18]
    c.esi = R32(c.ebx);  // 0032EEA9 mov esi, [ebx]
    Push(c, c.edx);  // 0032EEAB push edx
    Push(c, 0x280u);  // 0032EEAC push 0x280
    Push(c, c.ecx);  // 0032EEB1 push ecx
    c.ecx = c.esp;  // 0032EEB2 mov ecx, esp
    Push(c, c.eax);  // 0032EEB4 push eax
    CallAt(c, 0x0011EB50, 0x0032EEBA);  // 0032EEB5 call 0x0011EB50
    c.ecx = c.ebx;  // 0032EEBA mov ecx, ebx
    CallAt(c, R32(c.esi + 0x144u), 0x0032EEC2);  // 0032EEBC call [esi+0x144]
    c.edi = Pop(c);  // 0032EEC2 pop edi
    c.esi = Pop(c);  // 0032EEC3 pop esi
    c.ebx = Pop(c);  // 0032EEC4 pop ebx
    return Ret(c, 0xC);  // 0032EEC5 ret 0x0C
}

// UIText_SetLocalizedLabel: the same through the +0x78 method (ret 4)
void UIText_SetLocalizedLabel(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0032F5B0 mov eax, [esp+0x04]
    ua = c.eax;
    Push(c, c.ebx);  // 0032F5B6 push ebx
    Push(c, c.esi);  // 0032F5B7 push esi
    Push(c, c.edi);  // 0032F5B8 push edi
    c.edi = R32(0x95F5D8u);  // 0032F5B9 mov edi, [0x0095F5D8]
    c.ebx = c.ecx;  // 0032F5BF mov ebx, ecx
    c.esi = c.eax;  // 0032F5C1 mov esi, eax
    if (ua == 0) goto loc_0032F5F0;  // 0032F5C3 jz 0x0032F5F0
    CallAt(c, 0x00024440, 0x0032F5CA);  // 0032F5C5 call 0x00024440
    Push(c, c.eax);  // 0032F5CA push eax
    c.eax = c.edi;  // 0032F5CB mov eax, edi
    CallAt(c, 0x002984F0, 0x0032F5D2);  // 0032F5CD call 0x002984F0
    if (c.eax == 0) goto loc_0032F5E2;  // 0032F5D4 jz 0x0032F5E2
    c.esi = R32(c.eax + 0x8u);  // 0032F5D6 mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_0032F5E2;  // 0032F5DB jnz 0x0032F5E2
    c.esi = 0x8379B4u;  // 0032F5DD mov esi, 0x8379B4
loc_0032F5E2:
    c.eax = R32(c.ebx);  // 0032F5E2 mov eax, [ebx]
    Push(c, c.esi);  // 0032F5E4 push esi
    c.ecx = c.ebx;  // 0032F5E5 mov ecx, ebx
    CallAt(c, R32(c.eax + 0x78u), 0x0032F5EA);  // 0032F5E7 call [eax+0x78]
    c.edi = Pop(c);  // 0032F5EA pop edi
    c.esi = Pop(c);  // 0032F5EB pop esi
    c.ebx = Pop(c);  // 0032F5EC pop ebx
    return Ret(c, 0x4);  // 0032F5ED ret 0x04
loc_0032F5F0:
    c.edx = R32(c.ebx);  // 0032F5F0 mov edx, [ebx]
    Push(c, c.eax);  // 0032F5F2 push eax
    c.ecx = c.ebx;  // 0032F5F3 mov ecx, ebx
    CallAt(c, R32(c.edx + 0x78u), 0x0032F5F8);  // 0032F5F5 call [edx+0x78]
    c.edi = Pop(c);  // 0032F5F8 pop edi
    c.esi = Pop(c);  // 0032F5F9 pop esi
    c.ebx = Pop(c);  // 0032F5FA pop ebx
    return Ret(c, 0x4);  // 0032F5FB ret 0x04
}

// UIText_SetLocalizedLabel2: the same as UIText_SetLocalizedLabel, a second copy (ret 4)
void UIText_SetLocalizedLabel2(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0032F600 mov eax, [esp+0x04]
    ua = c.eax;
    Push(c, c.ebx);  // 0032F606 push ebx
    Push(c, c.esi);  // 0032F607 push esi
    Push(c, c.edi);  // 0032F608 push edi
    c.edi = R32(0x95F5D8u);  // 0032F609 mov edi, [0x0095F5D8]
    c.ebx = c.ecx;  // 0032F60F mov ebx, ecx
    c.esi = c.eax;  // 0032F611 mov esi, eax
    if (ua == 0) goto loc_0032F640;  // 0032F613 jz 0x0032F640
    CallAt(c, 0x00024440, 0x0032F61A);  // 0032F615 call 0x00024440
    Push(c, c.eax);  // 0032F61A push eax
    c.eax = c.edi;  // 0032F61B mov eax, edi
    CallAt(c, 0x002984F0, 0x0032F622);  // 0032F61D call 0x002984F0
    if (c.eax == 0) goto loc_0032F632;  // 0032F624 jz 0x0032F632
    c.esi = R32(c.eax + 0x8u);  // 0032F626 mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_0032F632;  // 0032F62B jnz 0x0032F632
    c.esi = 0x8379B4u;  // 0032F62D mov esi, 0x8379B4
loc_0032F632:
    c.eax = R32(c.ebx);  // 0032F632 mov eax, [ebx]
    Push(c, c.esi);  // 0032F634 push esi
    c.ecx = c.ebx;  // 0032F635 mov ecx, ebx
    CallAt(c, R32(c.eax + 0x78u), 0x0032F63A);  // 0032F637 call [eax+0x78]
    c.edi = Pop(c);  // 0032F63A pop edi
    c.esi = Pop(c);  // 0032F63B pop esi
    c.ebx = Pop(c);  // 0032F63C pop ebx
    return Ret(c, 0x4);  // 0032F63D ret 0x04
loc_0032F640:
    c.edx = R32(c.ebx);  // 0032F640 mov edx, [ebx]
    Push(c, c.eax);  // 0032F642 push eax
    c.ecx = c.ebx;  // 0032F643 mov ecx, ebx
    CallAt(c, R32(c.edx + 0x78u), 0x0032F648);  // 0032F645 call [edx+0x78]
    c.edi = Pop(c);  // 0032F648 pop edi
    c.esi = Pop(c);  // 0032F649 pop esi
    c.ebx = Pop(c);  // 0032F64A pop ebx
    return Ret(c, 0x4);  // 0032F64B ret 0x04
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(003153D0) { UIMovie_ShowFirst(ctx); }
DECOMP_FUNC(00315560) { UIMovie_SetFrame(ctx); }
DECOMP_FUNC(00316740) { UIPicture_ResetQuads(ctx); }
DECOMP_FUNC(00316880) { UIPicture_MoveBy(ctx); }
DECOMP_FUNC(00316CE0) { UIPicture_Rotate(ctx); }
DECOMP_FUNC(003173E0) { UIQuad_Setup(ctx); }
DECOMP_FUNC(003184D0) { HudCompass_Update(ctx); }
DECOMP_FUNC(0031B120) { ChapterMenu_Draw(ctx); }
DECOMP_FUNC(0031F630) { Dialog_Update(ctx); }
DECOMP_FUNC(00320170) { Panel_GetDefaultPicture(ctx); }
DECOMP_FUNC(003219D0) { UIPicture_SetColor(ctx); }
DECOMP_FUNC(00323870) { FE_SetupWeaponPictures(ctx); }
DECOMP_FUNC(0032A7E0) { UIMenuItem_Init(ctx); }
DECOMP_FUNC(0032B830) { UIText_SetWrappedText(ctx); }
DECOMP_FUNC(0032CBA0) { UIPicture_AddQuad(ctx); }
DECOMP_FUNC(0032EE50) { UIText_SetLocalized(ctx); }
DECOMP_FUNC(0032F5B0) { UIText_SetLocalizedLabel(ctx); }
DECOMP_FUNC(0032F600) { UIText_SetLocalizedLabel2(ctx); }
