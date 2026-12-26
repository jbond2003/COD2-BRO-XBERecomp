// sound/snd: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// SoundMenu_UpdateSliders (0031E3B0)
// a sound menu's (eax) volume slider updated: the volume (+0x40, 0..50) as a fraction (times 0x830670, clamped to
// 0..1 for the slider; the knob's quad (slider +0x3c, its +0x20 -> quad) moved along the track by the slider's
// length (+0x34), its corners (0x5df30) and texture coordinates (0x5df60) set the way round the track runs; then the
// music volume (S_SetHandleVolume on 0x95f4cc, unclamped), the game's music level (0x95f4c4 +0x6018, clamped) and
// the master volume (S_SetMasterVolume, 1 - (1 - level)^2). eax as S_SetMasterVolume leaves it
void SoundMenu_UpdateSliders(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x28u;  // 0031E3B0 sub esp, 0x28
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x40u)));  // 0031E3B3 cvtsi2ss xmm0, [eax+0x40]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x830670u));  // 0031E3B8 mulss xmm0, [0x00830670]
    c.xmm[1] = X86Xmm{};  // 0031E3C0 xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.eax = R32(c.eax + 0x3Cu);  // 0031E3C6 mov eax, [eax+0x3C]
    LoadSS(c, 2, R32(0x83EB20u));  // 0031E3C9 movss xmm2, dword ptr [0x0083EB20]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0031E3D1 movss [esp+0x04], xmm0
    if (fa > fb) {  // 0031E3D7 jbe 0x0031E3DE
        c.xmm[0] = c.xmm[1];  // 0031E3D9 movaps xmm0, xmm1
        goto loc_0031E3E6;  // 0031E3DC jmp 0x0031E3E6
    }
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_0031E3E6;  // 0031E3E1 jbe 0x0031E3E6
    c.xmm[0] = c.xmm[2];  // 0031E3E3 movaps xmm0, xmm2
loc_0031E3E6:
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    LoadSS(c, 1, R32(c.eax + 0x34u));  // 0031E3E9 movss xmm1, dword ptr [eax+0x34]
    c.eax = R32(c.eax + 0x20u);  // 0031E3EE mov eax, [eax+0x20]
    Push(c, c.ebx);  // 0031E3F1 push ebx
    Push(c, c.ebp);  // 0031E3F2 push ebp
    Push(c, c.esi);  // 0031E3F3 push esi
    Push(c, c.edi);  // 0031E3F4 push edi
    c.edi = R32(c.eax);  // 0031E3F5 mov edi, [eax]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0031E3F7 movss [esp+0x10], xmm0
    if (fa > fb) {  // 0031E3FD jbe 0x0031E411
        LoadSS(c, 2, R32(0x83EBA8u));  // 0031E3FF movss xmm2, dword ptr [0x0083EBA8]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0031E407 subss xmm2, xmm0
        W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0031E40B movss [esp+0x10], xmm2
    }
    LoadSS(c, 0, R32(c.edi + 0x24u));  // 0031E411 movss xmm0, dword ptr [edi+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);  // 0031E416 subss xmm0, [edi]
    LoadSS(c, 3, R32(c.edi + 0x40u));  // 0031E41A movss xmm3, dword ptr [edi+0x40]
    LoadSS(c, 2, R32(c.edi + 0x48u));  // 0031E41F movss xmm2, dword ptr [edi+0x48]
    LoadSS(c, 4, R32(c.edi + 0x44u));  // 0031E424 movss xmm4, dword ptr [edi+0x44]
    LoadSS(c, 5, R32(c.edi + 0x80u));  // 0031E429 movss xmm5, dword ptr [edi+0x80]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0031E431 mulss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0031E435 mulss xmm0, [esp+0x10]
    LoadSS(c, 1, R32(c.edi + 0x5Cu));  // 0031E43B movss xmm1, dword ptr [edi+0x5C]
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    c.ebp = c.edi + 0x40u;  // 0031E443 lea ebp, [edi+0x40]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0031E446 addss xmm0, xmm3
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 0031E44A movss [esp+0x28], xmm3
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0031E450 movss [esp+0x34], xmm0
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0031E456 movss [esp+0x18], xmm4
    W32(c.esp + 0x24u, c.xmm[5].u[0]);  // 0031E45C movss [esp+0x24], xmm5
    if (!(fa >= fb)) goto loc_0031E491;  // 0031E462 jb 0x0031E491
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0031E464 subss xmm2, xmm1
    LoadSS(c, 1, R32(0x83EB4Cu));  // 0031E468 movss xmm1, dword ptr [0x0083EB4C]
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_0031E4A2;  // 0031E473 jbe 0x0031E4A2
loc_0031E475:
    SetLow8(c.ebx, 0x1u);  // 0031E475 mov bl, 0x01
    W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 0031E477 movss [esp+0x2C], xmm3
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0031E47D movss [esp+0x30], xmm0
    W32(c.esp + 0x20u, c.xmm[4].u[0]);  // 0031E483 movss [esp+0x20], xmm4
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0031E489 movss [esp+0x1C], xmm5
    goto loc_0031E4BC;  // 0031E48F jmp 0x0031E4BC
loc_0031E491:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0031E491 subss xmm1, xmm2
    LoadSS(c, 2, R32(0x83EB4Cu));  // 0031E495 movss xmm2, dword ptr [0x0083EB4C]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) goto loc_0031E475;  // 0031E4A0 jnbe 0x0031E475
loc_0031E4A2:
    SetLow8(c.ebx, 0u);  // 0031E4A2 xor bl, bl
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0031E4A4 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 0031E4AA movss [esp+0x30], xmm3
    W32(c.esp + 0x20u, c.xmm[5].u[0]);  // 0031E4B0 movss [esp+0x20], xmm5
    W32(c.esp + 0x1Cu, c.xmm[4].u[0]);  // 0031E4B6 movss [esp+0x1C], xmm4
loc_0031E4BC:
    c.esi = 0u;  // 0031E4BC xor esi, esi
    // 0031E4BE mov edi, edi (filler)
loc_0031E4C0:
    c.ecx = R32(c.esp + c.esi * 4 + 0x18u);  // 0031E4C0 mov ecx, [esp+esi*4+0x18]
    c.edx = R32(c.esp + c.esi * 4 + 0x28u);  // 0031E4C4 mov edx, [esp+esi*4+0x28]
    Push(c, c.ecx);  // 0031E4C8 push ecx
    Push(c, c.edx);  // 0031E4C9 push edx
    Push(c, c.esi);  // 0031E4CA push esi
    Push(c, c.ebp);  // 0031E4CB push ebp
    CallAt(c, 0x0005DF30, 0x0031E4D1);  // 0031E4CC call 0x0005DF30
    c.esp = c.esp + 0x10u;  // 0031E4D1 add esp, 0x10
    c.esi = c.esi + 1u;  // 0031E4D4 inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_0031E4C0;  // 0031E4D8 jl 0x0031E4C0
    ua = (c.ebx & 0xFF);
    LoadSS(c, 1, R32(c.edi + 0x48u));  // 0031E4DC movss xmm1, dword ptr [edi+0x48]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0031E4E1 movss xmm0, dword ptr [esp+0x10]
    LoadSS(c, 2, R32(c.edi + 0x4Cu));  // 0031E4E7 movss xmm2, dword ptr [edi+0x4C]
    LoadSS(c, 3, R32(c.edi + 0x88u));  // 0031E4EC movss xmm3, dword ptr [edi+0x88]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0031E4F4 addss xmm0, xmm1
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0031E4F8 movss [esp+0x18], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0031E4FE movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 0031E504 movss [esp+0x28], xmm2
    W32(c.esp + 0x34u, c.xmm[3].u[0]);  // 0031E50A movss [esp+0x34], xmm3
    if (ua != 0) {  // 0031E510 jz 0x0031E52C
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0031E512 movss [esp+0x1C], xmm1
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0031E518 movss [esp+0x20], xmm0
        W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 0031E51E movss [esp+0x30], xmm2
        W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 0031E524 movss [esp+0x2C], xmm3
        goto loc_0031E544;  // 0031E52A jmp 0x0031E544
    }
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0031E52C movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0031E532 movss [esp+0x20], xmm1
    W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 0031E538 movss [esp+0x30], xmm3
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0031E53E movss [esp+0x2C], xmm2
loc_0031E544:
    c.esi = 0u;  // 0031E544 xor esi, esi
loc_0031E546:
    c.eax = R32(c.esp + c.esi * 4 + 0x28u);  // 0031E546 mov eax, [esp+esi*4+0x28]
    c.ecx = R32(c.esp + c.esi * 4 + 0x18u);  // 0031E54A mov ecx, [esp+esi*4+0x18]
    Push(c, c.eax);  // 0031E54E push eax
    Push(c, c.ecx);  // 0031E54F push ecx
    Push(c, c.esi);  // 0031E550 push esi
    Push(c, c.ebp);  // 0031E551 push ebp
    CallAt(c, 0x0005DF60, 0x0031E557);  // 0031E552 call 0x0005DF60
    c.esp = c.esp + 0x10u;  // 0031E557 add esp, 0x10
    c.esi = c.esi + 1u;  // 0031E55A inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_0031E546;  // 0031E55E jl 0x0031E546
    c.eax = R32(0x95F4CCu);  // 0031E560 mov eax, [0x0095F4CC]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0031E565 movss xmm0, dword ptr [esp+0x14]
    CallAt(c, 0x002BD140, 0x0031E570);  // 0031E56B call 0x002BD140
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0031E570 movss xmm0, dword ptr [esp+0x14]
    c.eax = R32(0x95F4C4u);  // 0031E576 mov eax, [0x0095F4C4]
    c.xmm[1] = X86Xmm{};  // 0031E57B xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.edi = Pop(c);  // 0031E581 pop edi
    c.esi = Pop(c);  // 0031E582 pop esi
    c.ebp = Pop(c);  // 0031E583 pop ebp
    W32(c.eax + 0x6018u, c.xmm[0].u[0]);  // 0031E584 movss [eax+0x6018], xmm0
    c.ebx = Pop(c);  // 0031E58C pop ebx
    if (fa >= fb) {  // 0031E58D jb 0x0031E597
        W32(c.eax + 0x6018u, c.xmm[1].u[0]);  // 0031E58F movss [eax+0x6018], xmm1
    }
    LoadSS(c, 0, R32(c.eax + 0x6018u));  // 0031E597 movss xmm0, dword ptr [eax+0x6018]
    LoadSS(c, 1, R32(0x83EB20u));  // 0031E59F movss xmm1, dword ptr [0x0083EB20]
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) {  // 0031E5AA jb 0x0031E5B4
        W32(c.eax + 0x6018u, c.xmm[1].u[0]);  // 0031E5AC movss [eax+0x6018], xmm1
    }
    c.xmm[0] = c.xmm[1];  // 0031E5B4 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x6018u);  // 0031E5B7 subss xmm0, [eax+0x6018]
    c.xmm[2] = c.xmm[0];  // 0031E5BF movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0031E5C2 mulss xmm2, xmm0
    Push(c, c.ecx);  // 0031E5C6 push ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0031E5C7 subss xmm1, xmm2
    W32(c.esp, c.xmm[1].u[0]);  // 0031E5CB movss [esp], xmm1
    CallAt(c, 0x000C6490, 0x0031E5D5);  // 0031E5D0 call 0x000C6490
    c.esp = c.esp + 0x2Cu;  // 0031E5D5 add esp, 0x2C
    return Ret(c);  // 0031E5D8 ret
}

// SoundMenu_Draw (0031E710)
// the sound menu (ecx) drawn: its slider list (+0x34, esi) updated (0x310010), its title (+0x38, vtable +0x6c) set to
// the sound or the music string by the selection (+0x22 below 1), the title drawn (+0x3c), the menu's items drawn
// (0x314c30); then, unless the menu is hidden (0x95f916), the menu background (0x95f454, vtable +8) and the cursor
// (0x30fca0) drawn and the background's colour (+0x30, 0xcf100) given to the overlay (0x95f458 +0x60) queued with
// 0x5e270. eax as the code leaves it
void SoundMenu_Draw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0031E710 push esi
    Push(c, c.edi);  // 0031E711 push edi
    c.edi = c.ecx;  // 0031E712 mov edi, ecx
    c.esi = R32(c.edi + 0x34u);  // 0031E714 mov esi, [edi+0x34]
    if (c.esi != 0) {  // 0031E719 jz 0x0031E720
        CallAt(c, 0x00310010, 0x0031E720);  // 0031E71B call 0x00310010
    }
    ua = uint32_t(R16(c.edi + 0x22u)); ub = 0x1u;
    c.ecx = R32(c.edi + 0x38u);  // 0031E725 mov ecx, [edi+0x38]
    if (int16_t(ua) < int16_t(ub)) {  // 0031E728 jnl 0x0031E736
        c.eax = R32(c.ecx);  // 0031E72A mov eax, [ecx]
        Push(c, 0x82C560u);  // 0031E72C push 0x82C560
        CallAt(c, R32(c.eax + 0x6Cu), 0x0031E734);  // 0031E731 call [eax+0x6C]
        goto loc_0031E740;  // 0031E734 jmp 0x0031E740
    }
    c.edx = R32(c.ecx);  // 0031E736 mov edx, [ecx]
    Push(c, 0x82C37Cu);  // 0031E738 push 0x82C37C
    CallAt(c, R32(c.edx + 0x6Cu), 0x0031E740);  // 0031E73D call [edx+0x6C]
loc_0031E740:
    c.ecx = R32(c.edi + 0x38u);  // 0031E740 mov ecx, [edi+0x38]
    c.eax = R32(c.ecx);  // 0031E743 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x3Cu), 0x0031E748);  // 0031E745 call [eax+0x3C]
    c.ecx = c.edi;  // 0031E748 mov ecx, edi
    CallAt(c, 0x00314C30, 0x0031E74F);  // 0031E74A call 0x00314C30
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0031E74F mov al, byte ptr [0x0095F916]
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0031E756 pop edi
    c.esi = Pop(c);  // 0031E757 pop esi
    if (ua != 0) goto loc_0031E789;  // 0031E758 jnz 0x0031E789
    c.ecx = R32(0x95F454u);  // 0031E75A mov ecx, [0x0095F454]
    if (c.ecx == 0) goto loc_0031E789;  // 0031E762 jz 0x0031E789
    c.edx = R32(c.ecx);  // 0031E764 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x8u), 0x0031E769);  // 0031E766 call [edx+0x08]
    CallAt(c, 0x0030FCA0, 0x0031E76E);  // 0031E769 call 0x0030FCA0
    c.ecx = R32(0x95F454u);  // 0031E76E mov ecx, [0x0095F454]
    CallAt(c, 0x000CF100, 0x0031E779);  // 0031E774 call 0x000CF100
    c.ecx = R32(0x95F458u);  // 0031E779 mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 0031E77F push ecx
    W32(c.ecx + 0x60u, c.eax);  // 0031E780 mov [ecx+0x60], eax
    CallAt(c, 0x0005E270, 0x0031E788);  // 0031E783 call 0x0005E270
    c.ecx = Pop(c);  // 0031E788 pop ecx
loc_0031E789:
    return Ret(c);  // 0031E789 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0031E3B0) { decomp::exact::SoundMenu_UpdateSliders(ctx); }
DECOMP_FUNC(0031E710) { decomp::exact::SoundMenu_Draw(ctx); }
