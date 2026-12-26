// cgame/cg_hud: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// HudCompCompass_DrawTankMarkers (00317D90)
// the tank markers (+0xe28, 25 of 0x28 bytes, the same fields and their own picture at +0x24), turned a further 90
// degrees (0x83eb64)
void HudCompCompass_DrawTankMarkers(X86Context& c) {
    Push(c, c.ecx);  // 00317D90 push ecx
    Push(c, c.esi);  // 00317D91 push esi
    c.esi = c.eax;  // 00317D92 mov esi, eax
    Push(c, c.edi);  // 00317D94 push edi
    c.esi = c.esi + 0xE4Cu;  // 00317D95 add esi, 0xE4C
    c.edi = 0x19u;  // 00317D9B mov edi, 0x19
loc_00317DA0:
    SetLow8(c.eax, uint32_t(R8(c.esi - 0x18u)));  // 00317DA0 mov al, byte ptr [esi-0x18]
    if ((c.eax & 0xFF) == 0) goto loc_00317E3F;  // 00317DA5 jz 0x00317E3F
    if (R32(c.esi) == 0x0u) goto loc_00317E3F;  // 00317DAE jz 0x00317E3F
    LoadSS(c, 0, R32(0x972BF4u));  // 00317DB4 movss xmm0, dword ptr [0x00972BF4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi - 0x10u);  // 00317DBC subss xmm0, [esi-0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 00317DC1 mulss xmm0, [0x0083EBD8]
    c.ecx = R32(c.esi);  // 00317DC9 mov ecx, [esi]
    c.edx = R32(c.ecx);  // 00317DCB mov edx, [ecx]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00317DCD cvttss2si eax, xmm0
    c.eax = c.eax & 0xFFFFu;  // 00317DD1 and eax, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00317DD6 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 00317DDA mulss xmm0, [0x0083EBD4]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00317DE2 movss [esp+0x08], xmm0
    CallAt(c, R32(c.edx + 0x90u), 0x00317DEE);  // 00317DE8 call [edx+0x90]
    c.edx = R32(c.esi - 0x20u);  // 00317DEE mov edx, [esi-0x20]
    c.ecx = R32(c.esi);  // 00317DF1 mov ecx, [esi]
    c.eax = R32(c.ecx);  // 00317DF3 mov eax, [ecx]
    Push(c, c.edx);  // 00317DF5 push edx
    c.edx = R32(c.esi - 0x24u);  // 00317DF6 mov edx, [esi-0x24]
    Push(c, c.edx);  // 00317DF9 push edx
    CallAt(c, R32(c.eax + 0x8Cu), 0x00317E00);  // 00317DFA call [eax+0x8C]
    c.ecx = R32(c.esi);  // 00317E00 mov ecx, [esi]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00317E02 movss xmm0, dword ptr [esp+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB64u));  // 00317E08 addss xmm0, [0x0083EB64]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED00u));  // 00317E10 mulss xmm0, [0x0083ED00]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EB60u);  // 00317E18 divss xmm0, [0x0083EB60]
    c.eax = R32(c.ecx);  // 00317E20 mov eax, [ecx]
    Push(c, 0x1u);  // 00317E22 push 0x01
    Push(c, c.ecx);  // 00317E24 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00317E25 movss [esp], xmm0
    CallAt(c, R32(c.eax + 0x4Cu), 0x00317E2D);  // 00317E2A call [eax+0x4C]
    c.ecx = R32(c.esi);  // 00317E2D mov ecx, [esi]
    c.eax = R32(c.esi - 0x1Cu);  // 00317E2F mov eax, [esi-0x1C]
    c.edx = R32(c.ecx);  // 00317E32 mov edx, [ecx]
    Push(c, c.eax);  // 00317E34 push eax
    CallAt(c, R32(c.edx + 0x78u), 0x00317E38);  // 00317E35 call [edx+0x78]
    c.ecx = R32(c.esi);  // 00317E38 mov ecx, [esi]
    c.edx = R32(c.ecx);  // 00317E3A mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x00317E3F);  // 00317E3C call [edx+0x44]
loc_00317E3F:
    c.esi = c.esi + 0x28u;  // 00317E3F add esi, 0x28
    c.edi = c.edi - 1u;  // 00317E42 dec edi
    if (c.edi != 0) goto loc_00317DA0;  // 00317E43 jnz 0x00317DA0
    c.edi = Pop(c);  // 00317E49 pop edi
    c.esi = Pop(c);  // 00317E4A pop esi
    c.ecx = Pop(c);  // 00317E4B pop ecx
    return Ret(c);  // 00317E4C ret
}

// HudCompCompass_DrawMarkers (00317E50)
// the actor markers (+0x40) or the firing enemies (+0x540), 32 of 0x28 bytes (+0 x, +4 y, +8 alpha, +0xc shown, +0x14
// yaw), each drawn with the list's picture (+0x14 or +0x2c)
void HudCompCompass_DrawMarkers(X86Context& c) {
    Push(c, c.ecx);  // 00317E50 push ecx
    Push(c, c.ebp);  // 00317E51 push ebp
    Push(c, c.esi);  // 00317E52 push esi
    Push(c, c.edi);  // 00317E53 push edi
    c.edi = c.ebx + 0x54u;  // 00317E54 lea edi, [ebx+0x54]
    c.ebp = 0x20u;  // 00317E57 mov ebp, 0x20
    // 00317E5C lea esp, [esp] (filler)
loc_00317E60:
    SetLow8(c.eax, uint32_t(R8(c.edi - 0x8u)));  // 00317E60 mov al, byte ptr [edi-0x08]
    if ((c.eax & 0xFF) != 0) {  // 00317E65 jz 0x00317EF1
        c.esi = R32(c.ebx + 0x14u);  // 00317E6B mov esi, [ebx+0x14]
        c.eax = R32(c.esi);  // 00317E6E mov eax, [esi]
        c.ecx = c.esi;  // 00317E70 mov ecx, esi
        CallAt(c, R32(c.eax + 0x90u), 0x00317E78);  // 00317E72 call [eax+0x90]
        LoadSS(c, 0, R32(0x972BF4u));  // 00317E78 movss xmm0, dword ptr [0x00972BF4]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);  // 00317E80 subss xmm0, [edi]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 00317E84 mulss xmm0, [0x0083EBD8]
        c.eax = R32(c.edi - 0x10u);  // 00317E8C mov eax, [edi-0x10]
        c.edx = R32(c.esi);  // 00317E8F mov edx, [esi]
        c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00317E91 cvttss2si ecx, xmm0
        c.ecx = c.ecx & 0xFFFFu;  // 00317E95 and ecx, 0xFFFF
        c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00317E9B cvtsi2ss xmm0, ecx
        c.ecx = R32(c.edi - 0x14u);  // 00317E9F mov ecx, [edi-0x14]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 00317EA2 mulss xmm0, [0x0083EBD4]
        Push(c, c.eax);  // 00317EAA push eax
        Push(c, c.ecx);  // 00317EAB push ecx
        c.ecx = c.esi;  // 00317EAC mov ecx, esi
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00317EAE movss [esp+0x14], xmm0
        CallAt(c, R32(c.edx + 0x8Cu), 0x00317EBA);  // 00317EB4 call [edx+0x8C]
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 00317EBA movss xmm0, dword ptr [esp+0x0C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED00u));  // 00317EC0 mulss xmm0, [0x0083ED00]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EB60u);  // 00317EC8 divss xmm0, [0x0083EB60]
        c.edx = R32(c.esi);  // 00317ED0 mov edx, [esi]
        Push(c, 0x1u);  // 00317ED2 push 0x01
        Push(c, c.ecx);  // 00317ED4 push ecx
        c.ecx = c.esi;  // 00317ED5 mov ecx, esi
        W32(c.esp, c.xmm[0].u[0]);  // 00317ED7 movss [esp], xmm0
        CallAt(c, R32(c.edx + 0x4Cu), 0x00317EDF);  // 00317EDC call [edx+0x4C]
        c.ecx = R32(c.edi - 0xCu);  // 00317EDF mov ecx, [edi-0x0C]
        c.eax = R32(c.esi);  // 00317EE2 mov eax, [esi]
        Push(c, c.ecx);  // 00317EE4 push ecx
        c.ecx = c.esi;  // 00317EE5 mov ecx, esi
        CallAt(c, R32(c.eax + 0x78u), 0x00317EEA);  // 00317EE7 call [eax+0x78]
        c.edx = R32(c.esi);  // 00317EEA mov edx, [esi]
        c.ecx = c.esi;  // 00317EEC mov ecx, esi
        CallAt(c, R32(c.edx + 0x44u), 0x00317EF1);  // 00317EEE call [edx+0x44]
    }
    c.edi = c.edi + 0x28u;  // 00317EF1 add edi, 0x28
    c.ebp = c.ebp - 1u;  // 00317EF4 dec ebp
    if (c.ebp != 0) goto loc_00317E60;  // 00317EF5 jnz 0x00317E60
    c.edi = Pop(c);  // 00317EFB pop edi
    c.esi = Pop(c);  // 00317EFC pop esi
    c.ebp = Pop(c);  // 00317EFD pop ebp
    c.ecx = Pop(c);  // 00317EFE pop ecx
    return Ret(c);  // 00317EFF ret
}

// HudCompCompass_DrawMarkers_00317F00 (00317F00)
// the actor markers (+0x40) or the firing enemies (+0x540), 32 of 0x28 bytes (+0 x, +4 y, +8 alpha, +0xc shown, +0x14
// yaw), each drawn with the list's picture (+0x14 or +0x2c)
void HudCompCompass_DrawMarkers_00317F00(X86Context& c) {
    Push(c, c.ecx);  // 00317F00 push ecx
    Push(c, c.ebp);  // 00317F01 push ebp
    Push(c, c.esi);  // 00317F02 push esi
    Push(c, c.edi);  // 00317F03 push edi
    c.edi = c.ebx + 0x554u;  // 00317F04 lea edi, [ebx+0x554]
    c.ebp = 0x20u;  // 00317F0A mov ebp, 0x20
loc_00317F10:
    SetLow8(c.eax, uint32_t(R8(c.edi - 0x8u)));  // 00317F10 mov al, byte ptr [edi-0x08]
    if ((c.eax & 0xFF) != 0) {  // 00317F15 jz 0x00317FA1
        c.esi = R32(c.ebx + 0x2Cu);  // 00317F1B mov esi, [ebx+0x2C]
        c.eax = R32(c.esi);  // 00317F1E mov eax, [esi]
        c.ecx = c.esi;  // 00317F20 mov ecx, esi
        CallAt(c, R32(c.eax + 0x90u), 0x00317F28);  // 00317F22 call [eax+0x90]
        LoadSS(c, 0, R32(0x972BF4u));  // 00317F28 movss xmm0, dword ptr [0x00972BF4]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);  // 00317F30 subss xmm0, [edi]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 00317F34 mulss xmm0, [0x0083EBD8]
        c.eax = R32(c.edi - 0x10u);  // 00317F3C mov eax, [edi-0x10]
        c.edx = R32(c.esi);  // 00317F3F mov edx, [esi]
        c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00317F41 cvttss2si ecx, xmm0
        c.ecx = c.ecx & 0xFFFFu;  // 00317F45 and ecx, 0xFFFF
        c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00317F4B cvtsi2ss xmm0, ecx
        c.ecx = R32(c.edi - 0x14u);  // 00317F4F mov ecx, [edi-0x14]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 00317F52 mulss xmm0, [0x0083EBD4]
        Push(c, c.eax);  // 00317F5A push eax
        Push(c, c.ecx);  // 00317F5B push ecx
        c.ecx = c.esi;  // 00317F5C mov ecx, esi
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00317F5E movss [esp+0x14], xmm0
        CallAt(c, R32(c.edx + 0x8Cu), 0x00317F6A);  // 00317F64 call [edx+0x8C]
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 00317F6A movss xmm0, dword ptr [esp+0x0C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED00u));  // 00317F70 mulss xmm0, [0x0083ED00]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EB60u);  // 00317F78 divss xmm0, [0x0083EB60]
        c.edx = R32(c.esi);  // 00317F80 mov edx, [esi]
        Push(c, 0x1u);  // 00317F82 push 0x01
        Push(c, c.ecx);  // 00317F84 push ecx
        c.ecx = c.esi;  // 00317F85 mov ecx, esi
        W32(c.esp, c.xmm[0].u[0]);  // 00317F87 movss [esp], xmm0
        CallAt(c, R32(c.edx + 0x4Cu), 0x00317F8F);  // 00317F8C call [edx+0x4C]
        c.ecx = R32(c.edi - 0xCu);  // 00317F8F mov ecx, [edi-0x0C]
        c.eax = R32(c.esi);  // 00317F92 mov eax, [esi]
        Push(c, c.ecx);  // 00317F94 push ecx
        c.ecx = c.esi;  // 00317F95 mov ecx, esi
        CallAt(c, R32(c.eax + 0x78u), 0x00317F9A);  // 00317F97 call [eax+0x78]
        c.edx = R32(c.esi);  // 00317F9A mov edx, [esi]
        c.ecx = c.esi;  // 00317F9C mov ecx, esi
        CallAt(c, R32(c.edx + 0x44u), 0x00317FA1);  // 00317F9E call [edx+0x44]
    }
    c.edi = c.edi + 0x28u;  // 00317FA1 add edi, 0x28
    c.ebp = c.ebp - 1u;  // 00317FA4 dec ebp
    if (c.ebp != 0) goto loc_00317F10;  // 00317FA5 jnz 0x00317F10
    c.edi = Pop(c);  // 00317FAB pop edi
    c.esi = Pop(c);  // 00317FAC pop esi
    c.ebp = Pop(c);  // 00317FAD pop ebp
    c.ecx = Pop(c);  // 00317FAE pop ecx
    return Ret(c);  // 00317FAF ret
}

// HudCompCompass_SetWidescreen (00317FB0)
// the compass for a wide screen or not: the needle (+8) reset (+0x90) and turned to the heading (+0x38, degrees to
// radians by 0x83edd8; +0x4c with 1); on a wide screen it is scaled about (50, its y) (+0xa0 gives the y on the x87
// stack; +0x50 with 50, y, 0.75, 1, 1); then both pictures (+0xc, +0x10) about the centre x
void HudCompCompass_SetWidescreen(X86Context& c) {
    Push(c, c.ebx);  // 00317FB0 push ebx
    Push(c, c.esi);  // 00317FB1 push esi
    c.esi = c.ecx;  // 00317FB2 mov esi, ecx
    c.ecx = R32(c.esi + 0x8u);  // 00317FB4 mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 00317FB7 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x90u), 0x00317FBF);  // 00317FB9 call [eax+0x90]
    c.ecx = R32(c.esi + 0x8u);  // 00317FBF mov ecx, [esi+0x08]
    LoadSS(c, 0, R32(c.esi + 0x38u));  // 00317FC2 movss xmm0, dword ptr [esi+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 00317FC7 mulss xmm0, [0x0083EDD8]
    c.edx = R32(c.ecx);  // 00317FCF mov edx, [ecx]
    Push(c, 0x1u);  // 00317FD1 push 0x01
    Push(c, c.ecx);  // 00317FD3 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00317FD4 movss [esp], xmm0
    CallAt(c, R32(c.edx + 0x4Cu), 0x00317FDC);  // 00317FD9 call [edx+0x4C]
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xCu)));  // 00317FDC mov bl, byte ptr [esp+0x0C]
    if ((c.ebx & 0xFF) != 0) {  // 00317FE2 jz 0x00318010
        c.ecx = R32(c.esi + 0x8u);  // 00317FE4 mov ecx, [esi+0x08]
        c.edx = R32(c.ecx);  // 00317FE7 mov edx, [ecx]
        Push(c, c.edi);  // 00317FE9 push edi
        Push(c, 0x1u);  // 00317FEA push 0x01
        Push(c, 0x3F800000u);  // 00317FEC push 0x3F800000
        c.eax = c.ecx;  // 00317FF1 mov eax, ecx
        c.edi = R32(c.eax);  // 00317FF3 mov edi, [eax]
        Push(c, 0x3F400000u);  // 00317FF5 push 0x3F400000
        CallAt(c, R32(c.edx + 0xA0u), 0x00318000);  // 00317FFA call [edx+0xA0]
        Push(c, c.ecx);  // 00318000 push ecx
        c.ecx = R32(c.esi + 0x8u);  // 00318001 mov ecx, [esi+0x08]
        FstpF(c, c.esp);  // 00318004 fstp [esp]
        Push(c, 0x42480000u);  // 00318007 push 0x42480000
        CallAt(c, R32(c.edi + 0x50u), 0x0031800F);  // 0031800C call [edi+0x50]
        c.edi = Pop(c);  // 0031800F pop edi
    }
    LoadSS(c, 3, R32(c.esp + 0x10u));  // 00318010 movss xmm3, dword ptr [esp+0x10]
    c.edx = R32(c.esi + 0xCu);  // 00318016 mov edx, [esi+0x0C]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 00318019 mov al, bl
    c.xmm[0] = c.xmm[3];  // 0031801B movaps xmm0, xmm3
    CallAt(c, 0x003166A0, 0x00318023);  // 0031801E call 0x003166A0
    c.edx = R32(c.esi + 0x10u);  // 00318023 mov edx, [esi+0x10]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 00318026 mov al, bl
    CallAt(c, 0x003166A0, 0x0031802D);  // 00318028 call 0x003166A0
    c.esi = Pop(c);  // 0031802D pop esi
    c.ebx = Pop(c);  // 0031802E pop ebx
    return Ret(c, 0x8);  // 0031802F ret 0x08
}

// HudCompCompass_Draw (00318040)
// the compass: with only the objectives shown (+0x3c) their markers alone (0x311270, edi the compass); else its three
// pictures (+8, +0xc, +0x10), the actors' markers (0x317e50, ebx), the firing enemies' (0x317f00, ebx; while
// 0x94d7d4 == 1), the tanks' (0x317d90, eax) and the objectives'
void HudCompCompass_Draw(X86Context& c) {
    Push(c, c.edi);  // 00318040 push edi
    c.edi = c.ecx;  // 00318041 mov edi, ecx
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x4u)));  // 00318043 mov al, byte ptr [edi+0x04]
    if ((c.eax & 0xFF) != 0) {  // 00318048 jz 0x00318093
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x3Cu)));  // 0031804A mov al, byte ptr [edi+0x3C]
        if ((c.eax & 0xFF) != 0) {  // 0031804F jz 0x00318058
            CallAt(c, 0x00311270, 0x00318056);  // 00318051 call 0x00311270
            c.edi = Pop(c);  // 00318056 pop edi
            return Ret(c);  // 00318057 ret
        }
        c.ecx = R32(c.edi + 0x8u);  // 00318058 mov ecx, [edi+0x08]
        c.eax = R32(c.ecx);  // 0031805B mov eax, [ecx]
        Push(c, c.ebx);  // 0031805D push ebx
        CallAt(c, R32(c.eax + 0x44u), 0x00318061);  // 0031805E call [eax+0x44]
        c.ecx = R32(c.edi + 0xCu);  // 00318061 mov ecx, [edi+0x0C]
        c.edx = R32(c.ecx);  // 00318064 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x44u), 0x00318069);  // 00318066 call [edx+0x44]
        c.ecx = R32(c.edi + 0x10u);  // 00318069 mov ecx, [edi+0x10]
        c.eax = R32(c.ecx);  // 0031806C mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x44u), 0x00318071);  // 0031806E call [eax+0x44]
        c.ebx = c.edi;  // 00318071 mov ebx, edi
        CallAt(c, 0x00317E50, 0x00318078);  // 00318073 call 0x00317E50
        if (R32(0x94D7D4u) == 0x1u) {  // 0031807F jnz 0x00318086
            CallAt(c, 0x00317F00, 0x00318086);  // 00318081 call 0x00317F00
        }
        c.eax = c.edi;  // 00318086 mov eax, edi
        CallAt(c, 0x00317D90, 0x0031808D);  // 00318088 call 0x00317D90
        CallAt(c, 0x00311270, 0x00318092);  // 0031808D call 0x00311270
        c.ebx = Pop(c);  // 00318092 pop ebx
    }
    c.edi = Pop(c);  // 00318093 pop edi
    return Ret(c);  // 00318094 ret
}

// HudCompTankShells_SetWidescreen (00318750)
// the tank's shells for a wide screen or not: both pictures (+8, +0xc) about the centre x
void HudCompTankShells_SetWidescreen(X86Context& c) {
    LoadSS(c, 3, R32(c.esp + 0x8u));  // 00318750 movss xmm3, dword ptr [esp+0x08]
    Push(c, c.ebx);  // 00318756 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));  // 00318757 mov bl, byte ptr [esp+0x08]
    Push(c, c.esi);  // 0031875B push esi
    c.esi = c.ecx;  // 0031875C mov esi, ecx
    c.edx = R32(c.esi + 0x8u);  // 0031875E mov edx, [esi+0x08]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 00318761 mov al, bl
    c.xmm[0] = c.xmm[3];  // 00318763 movaps xmm0, xmm3
    CallAt(c, 0x003166A0, 0x0031876B);  // 00318766 call 0x003166A0
    c.edx = R32(c.esi + 0xCu);  // 0031876B mov edx, [esi+0x0C]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 0031876E mov al, bl
    CallAt(c, 0x003166A0, 0x00318775);  // 00318770 call 0x003166A0
    c.esi = Pop(c);  // 00318775 pop esi
    c.ebx = Pop(c);  // 00318776 pop ebx
    return Ret(c, 0x8);  // 00318777 ret 0x08
}

// HudCompTankShells_Update (00318780)
// the tank shells count's frame: while shown (+4) with an element (+8), the "tankshells" ammo (the game's ammo lookup,
// the interface 0x0095f49c +0x84, for the player 0x0095f8c8, by a script string made of 0x0082dd9c) and, when there
// is one, its count (+0x798) into +0x10
void HudCompTankShells_Update(X86Context& c) {
    Push(c, c.ecx);  // 00318780 push ecx
    Push(c, c.esi);  // 00318781 push esi
    c.esi = c.ecx;  // 00318782 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 00318784 mov al, byte ptr [esi+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_003187E3;  // 00318789 jz 0x003187E3
    c.eax = R32(c.esi + 0x8u);  // 0031878B mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_003187E3;  // 00318790 jz 0x003187E3
    Push(c, c.edi);  // 00318792 push edi
    Push(c, 0x82DD9Cu);  // 00318793 push 0x82DD9C
    c.ecx = c.esp + 0xCu;  // 00318798 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x003187A1);  // 0031879C call 0x0011EB50
    c.eax = R32(0x95F8C8u);  // 003187A1 mov eax, [0x0095F8C8]
    c.edx = R32(0x95F49Cu);  // 003187A6 mov edx, [0x0095F49C]
    Push(c, 0x0u);  // 003187AC push 0x00
    Push(c, 0x0u);  // 003187AE push 0x00
    Push(c, 0x0u);  // 003187B0 push 0x00
    Push(c, c.eax);  // 003187B2 push eax
    c.ecx = c.esp + 0x18u;  // 003187B3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 003187B7 push ecx
    CallAt(c, R32(c.edx + 0x84u), 0x003187BE);  // 003187B8 call [edx+0x84]
    c.esp = c.esp + 0x14u;  // 003187BE add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 003187C1 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 003187C5 mov edi, eax
    CallAt(c, 0x0011D640, 0x003187CC);  // 003187C7 call 0x0011D640
    if (c.edi != 0) {  // 003187CE jz 0x003187E2
        c.eax = R32(0x95F49Cu);  // 003187D0 mov eax, [0x0095F49C]
        Push(c, c.edi);  // 003187D5 push edi
        CallAt(c, R32(c.eax + 0x798u), 0x003187DC);  // 003187D6 call [eax+0x798]
        c.esp = c.esp + 0x4u;  // 003187DC add esp, 0x04
        W8(c.esi + 0x10u, uint8_t((c.eax & 0xFF)));  // 003187DF mov byte ptr [esi+0x10], al
    }
    c.edi = Pop(c);  // 003187E2 pop edi
loc_003187E3:
    c.esi = Pop(c);  // 003187E3 pop esi
    c.ecx = Pop(c);  // 003187E4 pop ecx
    return Ret(c, 0x4);  // 003187E5 ret 0x04
}

// HudCompWeaponName_Setup (00318B30)
// the weapon name text's style (this +0x0c, its virtual +0x3c): white (four 0xff bytes, four times over), font 7,
// scale 10, the shader 0x0082dde0 and the vectors (0, 0, 0, 1), (0, 0, 0, 1), (0, 1, 1, 0), all in the game's frame
// below the return address (esp, at entry) since the call takes their addresses. eax: the call's answer
void HudCompWeaponName_Setup(X86Context& c) {
    c.esp = c.esp - 0x40u;  // 00318B30 sub esp, 0x40
    c.xmm[0] = X86Xmm{};  // 00318B33 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 00318B36 movss xmm1, dword ptr [0x0083EB20]
    c.ecx = R32(c.ecx + 0xCu);  // 00318B3E mov ecx, [ecx+0x0C]
    SetLow8(c.eax, 0xFFu);  // 00318B41 mov al, 0xFF
    Push(c, 0x82DDE0u);  // 00318B43 push 0x82DDE0
    Push(c, 0x41200000u);  // 00318B48 push 0x41200000
    Push(c, 0x7u);  // 00318B4D push 0x07
    c.edx = c.esp + 0xCu;  // 00318B4F lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00318B53 push edx
    c.edx = c.esp + 0x20u;  // 00318B54 lea edx, [esp+0x20]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00318B58 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00318B5E movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00318B64 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00318B6A movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00318B70 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00318B76 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00318B7C movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 00318B82 movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00318B88 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00318B8E movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 00318B94 movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00318B9A movss [esp+0x4C], xmm0
    W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 00318BA0 mov byte ptr [esp+0x10], al
    W8(c.esp + 0x11u, uint8_t((c.eax & 0xFF)));  // 00318BA4 mov byte ptr [esp+0x11], al
    W8(c.esp + 0x12u, uint8_t((c.eax & 0xFF)));  // 00318BA8 mov byte ptr [esp+0x12], al
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 00318BAC mov byte ptr [esp+0x13], al
    W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 00318BB0 mov byte ptr [esp+0x14], al
    W8(c.esp + 0x15u, uint8_t((c.eax & 0xFF)));  // 00318BB4 mov byte ptr [esp+0x15], al
    W8(c.esp + 0x16u, uint8_t((c.eax & 0xFF)));  // 00318BB8 mov byte ptr [esp+0x16], al
    W8(c.esp + 0x17u, uint8_t((c.eax & 0xFF)));  // 00318BBC mov byte ptr [esp+0x17], al
    W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 00318BC0 mov byte ptr [esp+0x18], al
    W8(c.esp + 0x19u, uint8_t((c.eax & 0xFF)));  // 00318BC4 mov byte ptr [esp+0x19], al
    W8(c.esp + 0x1Au, uint8_t((c.eax & 0xFF)));  // 00318BC8 mov byte ptr [esp+0x1A], al
    W8(c.esp + 0x1Bu, uint8_t((c.eax & 0xFF)));  // 00318BCC mov byte ptr [esp+0x1B], al
    W8(c.esp + 0x1Cu, uint8_t((c.eax & 0xFF)));  // 00318BD0 mov byte ptr [esp+0x1C], al
    W8(c.esp + 0x1Du, uint8_t((c.eax & 0xFF)));  // 00318BD4 mov byte ptr [esp+0x1D], al
    W8(c.esp + 0x1Eu, uint8_t((c.eax & 0xFF)));  // 00318BD8 mov byte ptr [esp+0x1E], al
    W8(c.esp + 0x1Fu, uint8_t((c.eax & 0xFF)));  // 00318BDC mov byte ptr [esp+0x1F], al
    c.eax = R32(c.ecx);  // 00318BE0 mov eax, [ecx]
    Push(c, c.edx);  // 00318BE2 push edx
    CallAt(c, R32(c.eax + 0x3Cu), 0x00318BE6);  // 00318BE3 call [eax+0x3C]
    c.esp = c.esp + 0x40u;  // 00318BE6 add esp, 0x40
    return Ret(c, 0x4);  // 00318BE9 ret 0x04
}

// HudCompWeaponName_Ctor (00318BF0)
// HudCompWeaponName_Ctor (edi the component): its vtable 0x829d28 and visible flag set, its text made (0x60 bytes,
// UIText_Construct 0x315b10: at 538, 362, depth 7, scale 0x3f0a3d71, 0x20 by 0x40, the colour b2 cf d2 ff) and its
// icon picture (0x40 bytes, 0x317050 with 0x82ddf0); the weapon -1, the shown flag 0. Answers the component
void HudCompWeaponName_Ctor(X86Context& c) {
    Push(c, c.ecx);  // 00318BF0 push ecx
    Push(c, c.esi);  // 00318BF1 push esi
    Push(c, 0x60u);  // 00318BF2 push 0x60
    W8(c.edi + 0x4u, uint8_t(0x1u));  // 00318BF4 mov byte ptr [edi+0x04], 0x01
    W32(c.edi, 0x829D28u);  // 00318BF8 mov dword ptr [edi], 0x829D28
    CallAt(c, 0x00042C10, 0x00318C03);  // 00318BFE call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00318C03 add esp, 0x04
    if (c.eax != 0) {  // 00318C08 jz 0x00318C4A
        W8(c.esp + 0x4u, uint8_t(0xB2u));  // 00318C0A mov byte ptr [esp+0x04], 0xB2
        W8(c.esp + 0x5u, uint8_t(0xCFu));  // 00318C0F mov byte ptr [esp+0x05], 0xCF
        W8(c.esp + 0x6u, uint8_t(0xD2u));  // 00318C14 mov byte ptr [esp+0x06], 0xD2
        W8(c.esp + 0x7u, uint8_t(0xFFu));  // 00318C19 mov byte ptr [esp+0x07], 0xFF
        c.ecx = R32(c.esp + 0x4u);  // 00318C1E mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 00318C22 push ecx
        Push(c, 0x40u);  // 00318C23 push 0x40
        Push(c, 0x20u);  // 00318C25 push 0x20
        Push(c, 0x3F0A3D71u);  // 00318C27 push 0x3F0A3D71
        Push(c, 0x7u);  // 00318C2C push 0x07
        Push(c, 0x0u);  // 00318C2E push 0x00
        Push(c, 0x43B50000u);  // 00318C30 push 0x43B50000
        Push(c, 0x44064000u);  // 00318C35 push 0x44064000
        Push(c, 0x82DFEBu);  // 00318C3A push 0x82DFEB
        Push(c, 0x0u);  // 00318C3F push 0x00
        c.esi = c.eax;  // 00318C41 mov esi, eax
        CallAt(c, 0x00315B10, 0x00318C48);  // 00318C43 call 0x00315B10
        goto loc_00318C4C;  // 00318C48 jmp 0x00318C4C
    }
    c.eax = 0u;  // 00318C4A xor eax, eax
loc_00318C4C:
    Push(c, 0x40u);  // 00318C4C push 0x40
    W32(c.edi + 0x8u, c.eax);  // 00318C4E mov [edi+0x08], eax
    W8(c.edi + 0x14u, uint8_t(0x0u));  // 00318C51 mov byte ptr [edi+0x14], 0x00
    W32(c.edi + 0x10u, 0xFFFFFFFFu);  // 00318C55 mov dword ptr [edi+0x10], 0xFFFFFFFF
    CallAt(c, 0x00042C10, 0x00318C61);  // 00318C5C call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00318C61 add esp, 0x04
    if (c.eax != 0) {  // 00318C66 jz 0x00318C7C
        Push(c, 0x82DDF0u);  // 00318C68 push 0x82DDF0
        c.esi = c.eax;  // 00318C6D mov esi, eax
        CallAt(c, 0x00317050, 0x00318C74);  // 00318C6F call 0x00317050
        W32(c.edi + 0xCu, c.eax);  // 00318C74 mov [edi+0x0C], eax
        c.eax = c.edi;  // 00318C77 mov eax, edi
        c.esi = Pop(c);  // 00318C79 pop esi
        c.ecx = Pop(c);  // 00318C7A pop ecx
        return Ret(c);  // 00318C7B ret
    }
    c.eax = 0u;  // 00318C7C xor eax, eax
    W32(c.edi + 0xCu, c.eax);  // 00318C7E mov [edi+0x0C], eax
    c.eax = c.edi;  // 00318C81 mov eax, edi
    c.esi = Pop(c);  // 00318C83 pop esi
    c.ecx = Pop(c);  // 00318C84 pop ecx
    return Ret(c);  // 00318C85 ret
}

// HudCompAmmo_Update (00319110)
// HudCompAmmo_Update: the ammo counter's texts: nothing while hidden (+4); none (+0x1c set) in a vehicle (pm_flags
// 0x972610 bit 0x100000), without a player (0x971AA8) or a weapon. The weapon is the selected one (0x947FA4) when the
// player owns it (bit set 0x972940, below the weapon count 0x95F4D4), else the player state's (via 0x13860, byte 3).
// A grenade type (+0x98 == 5) is left as it was; else the clip (+0x14: the weapon's +0x5a0 ammo slot 0x9727D0, -1
// when it has +0x6ec) and the reserve (+0x18: BG_GetAmmoNotInClip 0x2B4FD0) capped at 999 and written with "%i"
// formats (0x82DED8, 0x82DED4) into the two texts (+0xc, +0x10); a weapon of type 8 shows no clip, and no reserve
// unless it has +0x6f4
void HudCompAmmo_Update(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x24u;  // 00319110 sub esp, 0x24
    Push(c, c.esi);  // 00319113 push esi
    c.esi = c.ecx;  // 00319114 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 00319116 mov al, byte ptr [esi+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_003192DA;  // 0031911B jz 0x003192DA
    if ((R32(0x972610u) & 0x100000u) != 0) goto loc_003192E1;  // 0031912B jnz 0x003192E1
    c.eax = R32(0x971AA8u);  // 00319131 mov eax, [0x00971AA8]
    if (c.eax == 0) goto loc_003192E1;  // 00319138 jz 0x003192E1
    Push(c, c.ebx);  // 0031913E push ebx
    Push(c, c.edi);  // 0031913F push edi
    c.edi = R32(0x947FA4u);  // 00319140 mov edi, [0x00947FA4]
    if (int32_t(c.edi) < 0) goto loc_0031916C;  // 00319148 jl 0x0031916C
    if (int32_t(c.edi) >= int32_t(R32(0x95F4D4u))) goto loc_0031916C;  // 00319150 jnl 0x0031916C
    c.ecx = c.edi;  // 00319152 mov ecx, edi
    c.ecx = c.ecx & 0x1Fu;  // 00319154 and ecx, 0x1F
    c.edx = 0x1u;  // 00319157 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0031915C shl edx, cl
    c.ecx = c.edi;  // 0031915E mov ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 00319160 sar ecx, 0x05
    if ((R32(c.ecx * 4 + 0x972940u) & c.edx) != 0) goto loc_0031917A;  // 0031916A jnz 0x0031917A
loc_0031916C:
    c.eax = c.eax + 0x8Cu;  // 0031916C add eax, 0x8C
    CallAt(c, 0x00013860, 0x00319176);  // 00319171 call 0x00013860
    c.edi = uint32_t(R8(c.eax + 0x3u));  // 00319176 movzx edi, byte ptr [eax+0x03]
loc_0031917A:
    if (c.edi == 0) {  // 0031917C jnz 0x0031918B
        c.edi = Pop(c);  // 0031917E pop edi
        c.ebx = Pop(c);  // 0031917F pop ebx
        W8(c.esi + 0x1Cu, uint8_t(0x1u));  // 00319180 mov byte ptr [esi+0x1C], 0x01
        c.esi = Pop(c);  // 00319184 pop esi
        c.esp = c.esp + 0x24u;  // 00319185 add esp, 0x24
        return Ret(c, 0x4);  // 00319188 ret 0x04
    }
    Push(c, c.ebp);  // 0031918B push ebp
    c.ebp = R32(0x95F4D8u);  // 0031918C mov ebp, [0x0095F4D8]
    c.eax = R32(c.ebp + c.edi * 4);  // 00319192 mov eax, [ebp+edi*4]
    ua = R32(c.eax + 0x98u); ub = 0x5u;
    W32(c.esp + 0x10u, c.eax);  // 0031919D mov [esp+0x10], eax
    if (ua == ub) goto loc_003192D7;  // 003191A1 jz 0x003192D7
    Push(c, 0x972550u);  // 003191A7 push 0x972550
    c.eax = c.edi;  // 003191AC mov eax, edi
    CallAt(c, 0x002B4FD0, 0x003191B3);  // 003191AE call 0x002B4FD0
    W32(c.esi + 0x18u, c.eax);  // 003191B3 mov [esi+0x18], eax
    W32(c.esi + 0x14u, 0xFFFFFFFFu);  // 003191B6 mov dword ptr [esi+0x14], 0xFFFFFFFF
    c.edi = R32(c.ebp + c.edi * 4);  // 003191BD mov edi, [ebp+edi*4]
    c.ecx = R32(c.edi + 0x6ECu);  // 003191C1 mov ecx, [edi+0x6EC]
    c.esp = c.esp + 0x4u;  // 003191C7 add esp, 0x04
    if (c.ecx == 0) {  // 003191CC jnz 0x003191DE
        c.edx = R32(c.edi + 0x5A0u);  // 003191CE mov edx, [edi+0x5A0]
        c.ecx = R32(c.edx * 4 + 0x9727D0u);  // 003191D4 mov ecx, [edx*4+0x9727D0]
        W32(c.esi + 0x14u, c.ecx);  // 003191DB mov [esi+0x14], ecx
    }
    c.ecx = R32(c.esi + 0x14u);  // 003191DE mov ecx, [esi+0x14]
    SetLow8(c.edx, (int32_t(c.ecx) >= 0) ? 1u : 0u);  // 003191E3 setnl dl
    ua = c.eax;
    c.edi = 0x3E7u;  // 003191E8 mov edi, 0x3E7
    SetLow8(c.ebx, (int32_t(ua) >= 0) ? 1u : 0u);  // 003191ED setnl bl
    if (int32_t(c.ecx) > int32_t(c.edi)) {  // 003191F2 jle 0x003191F7
        W32(c.esi + 0x14u, c.edi);  // 003191F4 mov [esi+0x14], edi
    }
    if (int32_t(c.eax) > int32_t(c.edi)) {  // 003191F9 jle 0x003191FE
        W32(c.esi + 0x18u, c.edi);  // 003191FB mov [esi+0x18], edi
    }
    c.eax = R32(c.esp + 0x10u);  // 003191FE mov eax, [esp+0x10]
    if (R32(c.eax + 0x98u) != 0x8u) goto loc_00319219;  // 00319209 jnz 0x00319219
    c.ecx = R32(c.eax + 0x6F4u);  // 0031920B mov ecx, [eax+0x6F4]
    SetLow8(c.edx, 0u);  // 00319211 xor dl, dl
    if (c.ecx != 0) goto loc_00319219;  // 00319215 jnz 0x00319219
    SetLow8(c.ebx, 0u);  // 00319217 xor bl, bl
loc_00319219:
    ua = (c.edx & 0xFF);
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0031921B mov byte ptr [esp+0x14], 0x00
    if (ua != 0) {  // 00319220 jz 0x0031929F
        if ((c.ebx & 0xFF) != 0) {  // 00319224 jz 0x00319261
            c.edx = R32(c.esi + 0x14u);  // 00319226 mov edx, [esi+0x14]
            Push(c, c.edx);  // 00319229 push edx
            c.eax = c.esp + 0x18u;  // 0031922A lea eax, [esp+0x18]
            Push(c, 0x82DED8u);  // 0031922E push 0x82DED8
            Push(c, c.eax);  // 00319233 push eax
            CallAt(c, 0x001EE901, 0x00319239);  // 00319234 call 0x001EE901
            c.ecx = R32(c.esi + 0xCu);  // 00319239 mov ecx, [esi+0x0C]
            c.edx = R32(c.ecx);  // 0031923C mov edx, [ecx]
            c.esp = c.esp + 0xCu;  // 0031923E add esp, 0x0C
            c.eax = c.esp + 0x14u;  // 00319241 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00319245 push eax
            CallAt(c, R32(c.edx + 0x78u), 0x00319249);  // 00319246 call [edx+0x78]
            c.ecx = R32(c.esi + 0x18u);  // 00319249 mov ecx, [esi+0x18]
            Push(c, c.ecx);  // 0031924C push ecx
            c.edx = c.esp + 0x18u;  // 0031924D lea edx, [esp+0x18]
            Push(c, 0x82DED4u);  // 00319251 push 0x82DED4
            Push(c, c.edx);  // 00319256 push edx
            CallAt(c, 0x001EE901, 0x0031925C);  // 00319257 call 0x001EE901
            c.esp = c.esp + 0xCu;  // 0031925C add esp, 0x0C
            goto loc_003192C6;  // 0031925F jmp 0x003192C6
        }
        c.eax = R32(c.esi + 0x14u);  // 00319261 mov eax, [esi+0x14]
        Push(c, c.eax);  // 00319264 push eax
        c.ecx = c.esp + 0x18u;  // 00319265 lea ecx, [esp+0x18]
        Push(c, 0x82DED8u);  // 00319269 push 0x82DED8
        Push(c, c.ecx);  // 0031926E push ecx
        CallAt(c, 0x001EE901, 0x00319274);  // 0031926F call 0x001EE901
        c.ecx = R32(c.esi + 0xCu);  // 00319274 mov ecx, [esi+0x0C]
        c.edx = R32(c.ecx);  // 00319277 mov edx, [ecx]
        c.esp = c.esp + 0xCu;  // 00319279 add esp, 0x0C
        c.eax = c.esp + 0x14u;  // 0031927C lea eax, [esp+0x14]
        Push(c, c.eax);  // 00319280 push eax
        CallAt(c, R32(c.edx + 0x78u), 0x00319284);  // 00319281 call [edx+0x78]
        c.ecx = R32(c.esi + 0x10u);  // 00319284 mov ecx, [esi+0x10]
        c.edx = R32(c.ecx);  // 00319287 mov edx, [ecx]
        Push(c, 0x82DFEBu);  // 00319289 push 0x82DFEB
        CallAt(c, R32(c.edx + 0x78u), 0x00319291);  // 0031928E call [edx+0x78]
        c.ebp = Pop(c);  // 00319291 pop ebp
        c.edi = Pop(c);  // 00319292 pop edi
        c.ebx = Pop(c);  // 00319293 pop ebx
        W8(c.esi + 0x1Cu, uint8_t(0x0u));  // 00319294 mov byte ptr [esi+0x1C], 0x00
        c.esi = Pop(c);  // 00319298 pop esi
        c.esp = c.esp + 0x24u;  // 00319299 add esp, 0x24
        return Ret(c, 0x4);  // 0031929C ret 0x04
    }
    if ((c.ebx & 0xFF) == 0) goto loc_003192D3;  // 003192A1 jz 0x003192D3
    c.eax = R32(c.esi + 0x18u);  // 003192A3 mov eax, [esi+0x18]
    Push(c, c.eax);  // 003192A6 push eax
    c.ecx = c.esp + 0x18u;  // 003192A7 lea ecx, [esp+0x18]
    Push(c, 0x82DED4u);  // 003192AB push 0x82DED4
    Push(c, c.ecx);  // 003192B0 push ecx
    CallAt(c, 0x001EE901, 0x003192B6);  // 003192B1 call 0x001EE901
    c.ecx = R32(c.esi + 0xCu);  // 003192B6 mov ecx, [esi+0x0C]
    c.edx = R32(c.ecx);  // 003192B9 mov edx, [ecx]
    c.esp = c.esp + 0xCu;  // 003192BB add esp, 0x0C
    Push(c, 0x82DFEBu);  // 003192BE push 0x82DFEB
    CallAt(c, R32(c.edx + 0x78u), 0x003192C6);  // 003192C3 call [edx+0x78]
loc_003192C6:
    c.ecx = R32(c.esi + 0x10u);  // 003192C6 mov ecx, [esi+0x10]
    c.eax = R32(c.ecx);  // 003192C9 mov eax, [ecx]
    c.edx = c.esp + 0x14u;  // 003192CB lea edx, [esp+0x14]
    Push(c, c.edx);  // 003192CF push edx
    CallAt(c, R32(c.eax + 0x78u), 0x003192D3);  // 003192D0 call [eax+0x78]
loc_003192D3:
    W8(c.esi + 0x1Cu, uint8_t(0x0u));  // 003192D3 mov byte ptr [esi+0x1C], 0x00
loc_003192D7:
    c.ebp = Pop(c);  // 003192D7 pop ebp
    c.edi = Pop(c);  // 003192D8 pop edi
    c.ebx = Pop(c);  // 003192D9 pop ebx
loc_003192DA:
    c.esi = Pop(c);  // 003192DA pop esi
    c.esp = c.esp + 0x24u;  // 003192DB add esp, 0x24
    return Ret(c, 0x4);  // 003192DE ret 0x04
loc_003192E1:
    W8(c.esi + 0x1Cu, uint8_t(0x1u));  // 003192E1 mov byte ptr [esi+0x1C], 0x01
    c.esi = Pop(c);  // 003192E5 pop esi
    c.esp = c.esp + 0x24u;  // 003192E6 add esp, 0x24
    return Ret(c, 0x4);  // 003192E9 ret 0x04
}

// HudManager_Layout2 (00319C20)
// the second layout: the compass (its flag set) and +0x08, +0x0c, +0x18, +0x1c, +0x20 shown, the rest hidden
void HudManager_Layout2(X86Context& c) {
    c.ecx = R32(c.esi + 0x4u);  // 00319C20 mov ecx, [esi+0x04]
    c.eax = R32(c.ecx);  // 00319C23 mov eax, [ecx]
    Push(c, 0x1u);  // 00319C25 push 0x01
    CallAt(c, R32(c.eax + 0x14u), 0x00319C2A);  // 00319C27 call [eax+0x14]
    c.ecx = R32(c.esi + 0x4u);  // 00319C2A mov ecx, [esi+0x04]
    W8(c.ecx + 0x3Cu, uint8_t(0x1u));  // 00319C2D mov byte ptr [ecx+0x3C], 0x01
    c.ecx = R32(c.esi + 0x8u);  // 00319C31 mov ecx, [esi+0x08]
    c.edx = R32(c.ecx);  // 00319C34 mov edx, [ecx]
    Push(c, 0x1u);  // 00319C36 push 0x01
    CallAt(c, R32(c.edx + 0x14u), 0x00319C3B);  // 00319C38 call [edx+0x14]
    c.ecx = R32(c.esi + 0xCu);  // 00319C3B mov ecx, [esi+0x0C]
    c.eax = R32(c.ecx);  // 00319C3E mov eax, [ecx]
    Push(c, 0x1u);  // 00319C40 push 0x01
    CallAt(c, R32(c.eax + 0x14u), 0x00319C45);  // 00319C42 call [eax+0x14]
    c.ecx = R32(c.esi + 0x10u);  // 00319C45 mov ecx, [esi+0x10]
    c.edx = R32(c.ecx);  // 00319C48 mov edx, [ecx]
    Push(c, 0x0u);  // 00319C4A push 0x00
    CallAt(c, R32(c.edx + 0x14u), 0x00319C4F);  // 00319C4C call [edx+0x14]
    c.ecx = R32(c.esi + 0x14u);  // 00319C4F mov ecx, [esi+0x14]
    c.eax = R32(c.ecx);  // 00319C52 mov eax, [ecx]
    Push(c, 0x0u);  // 00319C54 push 0x00
    CallAt(c, R32(c.eax + 0x14u), 0x00319C59);  // 00319C56 call [eax+0x14]
    c.ecx = R32(c.esi + 0x18u);  // 00319C59 mov ecx, [esi+0x18]
    c.edx = R32(c.ecx);  // 00319C5C mov edx, [ecx]
    Push(c, 0x1u);  // 00319C5E push 0x01
    CallAt(c, R32(c.edx + 0x14u), 0x00319C63);  // 00319C60 call [edx+0x14]
    c.ecx = R32(c.esi + 0x1Cu);  // 00319C63 mov ecx, [esi+0x1C]
    c.eax = R32(c.ecx);  // 00319C66 mov eax, [ecx]
    Push(c, 0x1u);  // 00319C68 push 0x01
    CallAt(c, R32(c.eax + 0x14u), 0x00319C6D);  // 00319C6A call [eax+0x14]
    c.ecx = R32(c.esi + 0x20u);  // 00319C6D mov ecx, [esi+0x20]
    c.edx = R32(c.ecx);  // 00319C70 mov edx, [ecx]
    Push(c, 0x1u);  // 00319C72 push 0x01
    CallAt(c, R32(c.edx + 0x14u), 0x00319C77);  // 00319C74 call [edx+0x14]
    c.ecx = R32(c.esi + 0x28u);  // 00319C77 mov ecx, [esi+0x28]
    c.eax = R32(c.ecx);  // 00319C7A mov eax, [ecx]
    Push(c, 0x0u);  // 00319C7C push 0x00
    CallAt(c, R32(c.eax + 0x14u), 0x00319C81);  // 00319C7E call [eax+0x14]
    c.ecx = R32(c.esi + 0x2Cu);  // 00319C81 mov ecx, [esi+0x2C]
    c.edx = R32(c.ecx);  // 00319C84 mov edx, [ecx]
    Push(c, 0x0u);  // 00319C86 push 0x00
    CallAt(c, R32(c.edx + 0x14u), 0x00319C8B);  // 00319C88 call [edx+0x14]
    c.ecx = R32(c.esi + 0x30u);  // 00319C8B mov ecx, [esi+0x30]
    c.eax = R32(c.ecx);  // 00319C8E mov eax, [ecx]
    Push(c, 0x0u);  // 00319C90 push 0x00
    CallAt(c, R32(c.eax + 0x14u), 0x00319C95);  // 00319C92 call [eax+0x14]
    c.ecx = R32(c.esi + 0x34u);  // 00319C95 mov ecx, [esi+0x34]
    c.edx = R32(c.ecx);  // 00319C98 mov edx, [ecx]
    Push(c, 0x0u);  // 00319C9A push 0x00
    CallAt(c, R32(c.edx + 0x14u), 0x00319C9F);  // 00319C9C call [edx+0x14]
    c.ecx = R32(c.esi + 0x38u);  // 00319C9F mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 00319CA2 mov eax, [ecx]
    Push(c, 0x0u);  // 00319CA4 push 0x00
    CallAt(c, R32(c.eax + 0x14u), 0x00319CA9);  // 00319CA6 call [eax+0x14]
    return Ret(c);  // 00319CA9 ret
}

// HudManager_Update (00319DF0)
// HudManager_Update: the key names looked up once (+0x54 clear), each component updated with the frame time
// (+4..+0x18, +0x30..+0x38), the widescreen placement redone when the setting changed (+0x58 the last one), the
// layout's own components (+0x5c: 1 the +0x24 one, 2 the +0x1c one, 3 the +0x28 and +0x2c ones), the fade timer
// +0x60 run up to 0x83ED78 and back to 0 (0x83EB34) once there, and the +0x40 component last
void HudManager_Update(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.esi);  // 00319DF0 push esi
    c.esi = c.ecx;  // 00319DF1 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x54u)));  // 00319DF3 mov al, byte ptr [esi+0x54]
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 00319DF8 push edi
    if (ua == 0) {  // 00319DF9 jnz 0x00319E04
        Push(c, c.ebx);  // 00319DFB push ebx
        c.ebx = c.esi;  // 00319DFC mov ebx, esi
        CallAt(c, 0x00319B40, 0x00319E03);  // 00319DFE call 0x00319B40
        c.ebx = Pop(c);  // 00319E03 pop ebx
    }
    c.ecx = R32(c.esi + 0x4u);  // 00319E04 mov ecx, [esi+0x04]
    ua = c.ecx;
    c.edi = R32(c.esp + 0xCu);  // 00319E09 mov edi, [esp+0x0C]
    if (ua != 0) {  // 00319E0D jz 0x00319E15
        c.eax = R32(c.ecx);  // 00319E0F mov eax, [ecx]
        Push(c, c.edi);  // 00319E11 push edi
        CallAt(c, R32(c.eax + 0x8u), 0x00319E15);  // 00319E12 call [eax+0x08]
    }
    c.ecx = R32(c.esi + 0x8u);  // 00319E15 mov ecx, [esi+0x08]
    if (c.ecx != 0) {  // 00319E1A jz 0x00319E22
        c.edx = R32(c.ecx);  // 00319E1C mov edx, [ecx]
        Push(c, c.edi);  // 00319E1E push edi
        CallAt(c, R32(c.edx + 0x8u), 0x00319E22);  // 00319E1F call [edx+0x08]
    }
    c.ecx = R32(c.esi + 0xCu);  // 00319E22 mov ecx, [esi+0x0C]
    if (c.ecx != 0) {  // 00319E27 jz 0x00319E2F
        c.eax = R32(c.ecx);  // 00319E29 mov eax, [ecx]
        Push(c, c.edi);  // 00319E2B push edi
        CallAt(c, R32(c.eax + 0x8u), 0x00319E2F);  // 00319E2C call [eax+0x08]
    }
    c.ecx = R32(c.esi + 0x10u);  // 00319E2F mov ecx, [esi+0x10]
    if (c.ecx != 0) {  // 00319E34 jz 0x00319E3C
        c.edx = R32(c.ecx);  // 00319E36 mov edx, [ecx]
        Push(c, c.edi);  // 00319E38 push edi
        CallAt(c, R32(c.edx + 0x8u), 0x00319E3C);  // 00319E39 call [edx+0x08]
    }
    c.ecx = R32(c.esi + 0x14u);  // 00319E3C mov ecx, [esi+0x14]
    if (c.ecx != 0) {  // 00319E41 jz 0x00319E49
        c.eax = R32(c.ecx);  // 00319E43 mov eax, [ecx]
        Push(c, c.edi);  // 00319E45 push edi
        CallAt(c, R32(c.eax + 0x8u), 0x00319E49);  // 00319E46 call [eax+0x08]
    }
    c.ecx = R32(c.esi + 0x18u);  // 00319E49 mov ecx, [esi+0x18]
    if (c.ecx != 0) {  // 00319E4E jz 0x00319E56
        c.edx = R32(c.ecx);  // 00319E50 mov edx, [ecx]
        Push(c, c.edi);  // 00319E52 push edi
        CallAt(c, R32(c.edx + 0x8u), 0x00319E56);  // 00319E53 call [edx+0x08]
    }
    c.ecx = R32(c.esi + 0x30u);  // 00319E56 mov ecx, [esi+0x30]
    if (c.ecx != 0) {  // 00319E5B jz 0x00319E63
        c.eax = R32(c.ecx);  // 00319E5D mov eax, [ecx]
        Push(c, c.edi);  // 00319E5F push edi
        CallAt(c, R32(c.eax + 0x8u), 0x00319E63);  // 00319E60 call [eax+0x08]
    }
    c.ecx = R32(c.esi + 0x34u);  // 00319E63 mov ecx, [esi+0x34]
    if (c.ecx != 0) {  // 00319E68 jz 0x00319E70
        c.edx = R32(c.ecx);  // 00319E6A mov edx, [ecx]
        Push(c, c.edi);  // 00319E6C push edi
        CallAt(c, R32(c.edx + 0x8u), 0x00319E70);  // 00319E6D call [edx+0x08]
    }
    c.ecx = R32(c.esi + 0x38u);  // 00319E70 mov ecx, [esi+0x38]
    if (c.ecx != 0) {  // 00319E75 jz 0x00319E7D
        c.eax = R32(c.ecx);  // 00319E77 mov eax, [ecx]
        Push(c, c.edi);  // 00319E79 push edi
        CallAt(c, R32(c.eax + 0x8u), 0x00319E7D);  // 00319E7A call [eax+0x08]
    }
    c.eax = R32(0x948F64u);  // 00319E7D mov eax, [0x00948F64]
    if (R32(c.esi + 0x58u) != c.eax) {  // 00319E85 jz 0x00319E9B
        SetLow8(c.ecx, (c.eax != 0) ? 1u : 0u);  // 00319E89 setnz cl
        Push(c, c.ecx);  // 00319E8C push ecx
        CallAt(c, 0x00311800, 0x00319E92);  // 00319E8D call 0x00311800
        c.edx = R32(0x948F64u);  // 00319E92 mov edx, [0x00948F64]
        W32(c.esi + 0x58u, c.edx);  // 00319E98 mov [esi+0x58], edx
    }
    if (R32(c.esi + 0x5Cu) == 0x1u) {  // 00319E9F jnz 0x00319EAA
        c.ecx = R32(c.esi + 0x24u);  // 00319EA1 mov ecx, [esi+0x24]
        c.eax = R32(c.ecx);  // 00319EA4 mov eax, [ecx]
        Push(c, c.edi);  // 00319EA6 push edi
        CallAt(c, R32(c.eax + 0x8u), 0x00319EAA);  // 00319EA7 call [eax+0x08]
    }
    c.ecx = R32(c.esi + 0x1Cu);  // 00319EAA mov ecx, [esi+0x1C]
    if (c.ecx == 0) goto loc_00319EBD;  // 00319EAF jz 0x00319EBD
    if (R32(c.esi + 0x5Cu) != 0x2u) goto loc_00319EBD;  // 00319EB5 jnz 0x00319EBD
    c.edx = R32(c.ecx);  // 00319EB7 mov edx, [ecx]
    Push(c, c.edi);  // 00319EB9 push edi
    CallAt(c, R32(c.edx + 0x8u), 0x00319EBD);  // 00319EBA call [edx+0x08]
loc_00319EBD:
    if (R32(c.esi + 0x5Cu) != 0x3u) goto loc_00319EDD;  // 00319EC1 jnz 0x00319EDD
    c.ecx = R32(c.esi + 0x28u);  // 00319EC3 mov ecx, [esi+0x28]
    if (c.ecx != 0) {  // 00319EC8 jz 0x00319ED0
        c.eax = R32(c.ecx);  // 00319ECA mov eax, [ecx]
        Push(c, c.edi);  // 00319ECC push edi
        CallAt(c, R32(c.eax + 0x8u), 0x00319ED0);  // 00319ECD call [eax+0x08]
    }
    c.ecx = R32(c.esi + 0x2Cu);  // 00319ED0 mov ecx, [esi+0x2C]
    if (c.ecx == 0) goto loc_00319EDD;  // 00319ED5 jz 0x00319EDD
    c.edx = R32(c.ecx);  // 00319ED7 mov edx, [ecx]
    Push(c, c.edi);  // 00319ED9 push edi
    CallAt(c, R32(c.edx + 0x8u), 0x00319EDD);  // 00319EDA call [edx+0x08]
loc_00319EDD:
    LoadSS(c, 0, R32(c.esi + 0x60u));  // 00319EDD movss xmm0, dword ptr [esi+0x60]
    LoadSS(c, 1, R32(0x83EB34u));  // 00319EE2 movss xmm1, dword ptr [0x0083EB34]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_00319F08;  // 00319EED jbe 0x00319F08
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 00319EEF addss xmm0, [esp+0x0C]
    fa = c.xmm[0].f[0]; fb = F(0x83ED78u);
    W32(c.esi + 0x60u, c.xmm[0].u[0]);  // 00319EFC movss [esi+0x60], xmm0
    if (!(fa >= fb)) goto loc_00319F08;  // 00319F01 jb 0x00319F08
    W32(c.esi + 0x60u, c.xmm[1].u[0]);  // 00319F03 movss [esi+0x60], xmm1
loc_00319F08:
    c.ecx = R32(c.esi + 0x40u);  // 00319F08 mov ecx, [esi+0x40]
    if (c.ecx != 0) {  // 00319F0D jz 0x00319F15
        c.eax = R32(c.ecx);  // 00319F0F mov eax, [ecx]
        Push(c, c.edi);  // 00319F11 push edi
        CallAt(c, R32(c.eax + 0x8u), 0x00319F15);  // 00319F12 call [eax+0x08]
    }
    c.edi = Pop(c);  // 00319F15 pop edi
    c.esi = Pop(c);  // 00319F16 pop esi
    return Ret(c, 0x4);  // 00319F17 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00317D90) { decomp::exact::HudCompCompass_DrawTankMarkers(ctx); }
DECOMP_FUNC(00317E50) { decomp::exact::HudCompCompass_DrawMarkers(ctx); }
DECOMP_FUNC(00317F00) { decomp::exact::HudCompCompass_DrawMarkers_00317F00(ctx); }
DECOMP_FUNC(00317FB0) { decomp::exact::HudCompCompass_SetWidescreen(ctx); }
DECOMP_FUNC(00318040) { decomp::exact::HudCompCompass_Draw(ctx); }
DECOMP_FUNC(00318750) { decomp::exact::HudCompTankShells_SetWidescreen(ctx); }
DECOMP_FUNC(00318780) { decomp::exact::HudCompTankShells_Update(ctx); }
DECOMP_FUNC(00318B30) { decomp::exact::HudCompWeaponName_Setup(ctx); }
DECOMP_FUNC(00318BF0) { decomp::exact::HudCompWeaponName_Ctor(ctx); }
DECOMP_FUNC(00319110) { decomp::exact::HudCompAmmo_Update(ctx); }
DECOMP_FUNC(00319C20) { decomp::exact::HudManager_Layout2(ctx); }
DECOMP_FUNC(00319DF0) { decomp::exact::HudManager_Update(ctx); }
