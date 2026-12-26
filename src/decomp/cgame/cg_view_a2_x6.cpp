// cgame/cg_view: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// CG_DrawDamageDirectionIcons (00282340)
// the damage direction arrows: each recent hit (8 records at 0x00972f00: when, how long, from which yaw) draws the
// arrow (material 0x00975c58) around the screen's middle, or the aim point while aiming, turned towards the hit and
// fading over the second half of its time
void CG_DrawDamageDirectionIcons(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x3Cu;  // 00282340 sub esp, 0x3C
    LoadSS(c, 0, R32(0x83EB20u));  // 00282343 movss xmm0, dword ptr [0x0083EB20]
    c.eax = R32(0x971AA8u);  // 0028234B mov eax, [0x00971AA8]
    ua = c.eax;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00282352 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00282358 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0028235E movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, 0x0u);  // 00282364 mov dword ptr [esp+0x18], 0x00
    if (ua == 0) goto loc_002824E9;  // 0028236C jz 0x002824E9
    Push(c, c.esi);  // 00282372 push esi
    Push(c, c.edi);  // 00282373 push edi
    c.ecx = c.esp + 0x10u;  // 00282374 lea ecx, [esp+0x10]
    CallAt(c, 0x002765F0, 0x0028237D);  // 00282378 call 0x002765F0
    if (c.eax != 0) {  // 0028237F jz 0x002823BF
        c.eax = R32(0x94B1ECu);  // 00282381 mov eax, [0x0094B1EC]
        if (c.eax == 0) goto loc_002824E7;  // 00282388 jz 0x002824E7
        c.esi = c.esp + 0x8u;  // 0028238E lea esi, [esp+0x08]
        c.edi = c.esp + 0xCu;  // 00282392 lea edi, [esp+0x0C]
        CallAt(c, 0x0027FF20, 0x0028239B);  // 00282396 call 0x0027FF20
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 0028239B movss xmm0, dword ptr [esp+0x0C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EC64u));  // 002823A1 addss xmm0, [0x0083EC64]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002823A9 movss [esp+0x0C], xmm0
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 002823AF movss xmm0, dword ptr [esp+0x08]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EED4u));  // 002823B5 addss xmm0, [0x0083EED4]
        goto loc_002823D5;  // 002823BD jmp 0x002823D5
    }
    LoadSS(c, 0, R32(0x83EC64u));  // 002823BF movss xmm0, dword ptr [0x0083EC64]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002823C7 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EED4u));  // 002823CD movss xmm0, dword ptr [0x0083EED4]
loc_002823D5:
    c.xmm[1] = X86Xmm{};  // 002823D5 xorps xmm1, xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002823D8 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x949230u));  // 002823DE movss xmm0, dword ptr [0x00949230]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 002823E6 mulss xmm0, [0x0083EB24]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002823EE subss xmm1, xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002823F2 movss [esp+0x34], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002823F8 movss [esp+0x2C], xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 002823FE movss [esp+0x3C], xmm1
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00282404 movss [esp+0x24], xmm1
    LoadSS(c, 1, R32(0x948A50u));  // 0028240A movss xmm1, dword ptr [0x00948A50]
    c.xmm[0] = c.xmm[1];  // 00282412 movaps xmm0, xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00282415 movss [esp+0x30], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0028241B movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x948C00u));  // 00282421 movss xmm0, dword ptr [0x00948C00]
    Push(c, c.ebx);  // 00282429 push ebx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0028242A addss xmm0, xmm1
    Push(c, c.ebp);  // 0028242E push ebp
    c.ebp = R32(c.esp + 0x10u);  // 0028242F mov ebp, [esp+0x10]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00282433 movss [esp+0x48], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00282439 movss [esp+0x40], xmm0
    c.edi = 0x972F00u;  // 0028243F mov edi, 0x972F00
loc_00282444:
    c.esi = R32(0x97253Cu);  // 00282444 mov esi, [0x0097253C]
    c.ecx = R32(c.edi);  // 0028244A mov ecx, [edi]
    c.ebx = R32(c.edi + 0x4u);  // 0028244C mov ebx, [edi+0x04]
    c.esi = c.esi - c.ecx;  // 0028244F sub esi, ecx
    if (int32_t(c.esi) <= 0) goto loc_002824D6;  // 00282453 jle 0x002824D6
    if (int32_t(c.esi) >= int32_t(c.ebx)) goto loc_002824D6;  // 0028245B jnl 0x002824D6
    c.ecx = 0x972BC0u;  // 0028245D mov ecx, 0x972BC0
    CallAt(c, 0x002A1830, 0x00282467);  // 00282462 call 0x002A1830
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x8u);  // 00282467 subss xmm0, [edi+0x08]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0028246C movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 00282472 movss xmm0, dword ptr [0x0083EBA8]
    c.xmm[1].f[0] = float(int32_t(c.esi));  // 0028247A cvtsi2ss xmm1, esi
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0028247E mulss xmm1, xmm0
    c.xmm[2].f[0] = float(int32_t(c.ebx));  // 00282482 cvtsi2ss xmm2, ebx
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 00282486 divss xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0028248A subss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 0028248E movss xmm1, dword ptr [0x0083EB20]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00282499 movss [esp+0x28], xmm1
    if (!(fa > fb)) {  // 0028249F jnbe 0x002824A7
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002824A1 movss [esp+0x28], xmm0
    }
    c.eax = c.esp + 0x1Cu;  // 002824A7 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 002824AB push eax
    CallAt(c, R32(0x92852Cu), 0x002824B2);  // 002824AC call [0x0092852C]
    c.ecx = R32(0x975C58u);  // 002824B2 mov ecx, [0x00975C58]
    c.edx = R32(c.esp + 0x18u);  // 002824B8 mov edx, [esp+0x18]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002824BC movss xmm0, dword ptr [esp+0x1C]
    Push(c, c.ecx);  // 002824C2 push ecx
    Push(c, 0x839A6Cu);  // 002824C3 push 0x839A6C
    Push(c, c.ebp);  // 002824C8 push ebp
    Push(c, c.edx);  // 002824C9 push edx
    c.esi = c.esp + 0x40u;  // 002824CA lea esi, [esp+0x40]
    CallAt(c, 0x0027CDC0, 0x002824D3);  // 002824CE call 0x0027CDC0
    c.esp = c.esp + 0x14u;  // 002824D3 add esp, 0x14
loc_002824D6:
    c.edi = c.edi + 0xCu;  // 002824D6 add edi, 0x0C
    if (int32_t(c.edi) < int32_t(0x972F60u)) goto loc_00282444;  // 002824DF jl 0x00282444
    c.ebp = Pop(c);  // 002824E5 pop ebp
    c.ebx = Pop(c);  // 002824E6 pop ebx
loc_002824E7:
    c.edi = Pop(c);  // 002824E7 pop edi
    c.esi = Pop(c);  // 002824E8 pop esi
loc_002824E9:
    c.esp = c.esp + 0x3Cu;  // 002824E9 add esp, 0x3C
    return Ret(c);  // 002824EC ret
}

// CG_RotateAnglesByView (00282EF0)
// angles given relative to the view turned into world angles: their axis (forward, left, up) times the view's axis
void CG_RotateAnglesByView(X86Context& c) {
    c.esp = c.esp - 0x78u;  // 00282EF0 sub esp, 0x78
    Push(c, c.esi);  // 00282EF3 push esi
    Push(c, c.edi);  // 00282EF4 push edi
    c.eax = c.esp + 0x38u;  // 00282EF5 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00282EF9 push eax
    Push(c, c.ebx);  // 00282EFA push ebx
    c.esi = c.esp + 0x58u;  // 00282EFB lea esi, [esp+0x58]
    c.edi = c.esp + 0x10u;  // 00282EFF lea edi, [esp+0x10]
    CallAt(c, 0x002A2AF0, 0x00282F08);  // 00282F03 call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 00282F08 xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 00282F0B movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x10u);  // 00282F0E subss xmm1, [esp+0x10]
    c.ecx = c.esp + 0x1Cu;  // 00282F14 lea ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00282F18 movss [esp+0x4C], xmm1
    c.xmm[1] = c.xmm[0];  // 00282F1E movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x14u);  // 00282F21 subss xmm1, [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 00282F27 subss xmm0, [esp+0x18]
    Push(c, c.ecx);  // 00282F2D push ecx
    Push(c, 0x972BF0u);  // 00282F2E push 0x972BF0
    c.esi = c.esp + 0x3Cu;  // 00282F33 lea esi, [esp+0x3C]
    c.edi = c.esp + 0x18u;  // 00282F37 lea edi, [esp+0x18]
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 00282F3B movss [esp+0x58], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00282F41 movss [esp+0x5C], xmm0
    CallAt(c, 0x002A2AF0, 0x00282F4C);  // 00282F47 call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 00282F4C xorps xmm0, xmm0
    LoadSS(c, 3, R32(c.esp + 0x50u));  // 00282F4F movss xmm3, dword ptr [esp+0x50]
    LoadSS(c, 5, R32(c.esp + 0x3Cu));  // 00282F55 movss xmm5, dword ptr [esp+0x3C]
    LoadSS(c, 7, R32(c.esp + 0x28u));  // 00282F5B movss xmm7, dword ptr [esp+0x28]
    c.xmm[1] = c.xmm[0];  // 00282F61 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x18u);  // 00282F64 subss xmm1, [esp+0x18]
    c.xmm[2] = c.xmm[0];  // 00282F6A movaps xmm2, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 00282F6D subss xmm0, [esp+0x20]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x1Cu);  // 00282F73 subss xmm2, [esp+0x1C]
    c.xmm[4] = c.xmm[0];  // 00282F79 movaps xmm4, xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 00282F7C movss xmm0, dword ptr [esp+0x4C]
    c.xmm[6] = c.xmm[0];  // 00282F82 movaps xmm6, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 00282F85 mulss xmm6, xmm1
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 00282F89 mulss xmm5, xmm3
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 00282F8D addss xmm5, xmm6
    LoadSS(c, 6, R32(c.esp + 0x48u));  // 00282F91 movss xmm6, dword ptr [esp+0x48]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x24u));  // 00282F97 mulss xmm6, [esp+0x24]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 00282F9D addss xmm5, xmm6
    LoadSS(c, 6, R32(c.esp + 0x40u));  // 00282FA1 movss xmm6, dword ptr [esp+0x40]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 00282FA7 mulss xmm6, xmm3
    W32(c.esp + 0x6Cu, c.xmm[5].u[0]);  // 00282FAB movss [esp+0x6C], xmm5
    c.xmm[5] = c.xmm[0];  // 00282FB1 movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 00282FB4 mulss xmm5, xmm2
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 00282FB8 addss xmm6, xmm5
    LoadSS(c, 5, R32(c.esp + 0x48u));  // 00282FBC movss xmm5, dword ptr [esp+0x48]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 00282FC2 mulss xmm7, xmm5
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00282FC6 addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x24u));  // 00282FCA movss xmm7, dword ptr [esp+0x24]
    W32(c.esp + 0x70u, c.xmm[6].u[0]);  // 00282FD0 movss [esp+0x70], xmm6
    LoadSS(c, 6, R32(c.esp + 0x44u));  // 00282FD6 movss xmm6, dword ptr [esp+0x44]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 00282FDC mulss xmm6, xmm3
    LoadSS(c, 3, R32(c.esp + 0x58u));  // 00282FE0 movss xmm3, dword ptr [esp+0x58]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00282FE6 mulss xmm0, xmm4
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 00282FEA addss xmm6, xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00282FEE movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 00282FF4 mulss xmm0, xmm5
    LoadSS(c, 5, R32(c.esp + 0x5Cu));  // 00282FF8 movss xmm5, dword ptr [esp+0x5C]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 00282FFE addss xmm6, xmm0
    W32(c.esp + 0x74u, c.xmm[6].u[0]);  // 00283002 movss [esp+0x74], xmm6
    LoadSS(c, 6, R32(c.esp + 0x3Cu));  // 00283008 movss xmm6, dword ptr [esp+0x3C]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 0028300E mulss xmm6, xmm5
    c.xmm[0] = c.xmm[1];  // 00283012 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00283015 mulss xmm0, xmm3
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 00283019 addss xmm6, xmm0
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 0028301D movss xmm0, dword ptr [esp+0x54]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 00283023 mulss xmm7, xmm0
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00283027 addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x28u));  // 0028302B movss xmm7, dword ptr [esp+0x28]
    W32(c.esp + 0x78u, c.xmm[6].u[0]);  // 00283031 movss [esp+0x78], xmm6
    LoadSS(c, 6, R32(c.esp + 0x40u));  // 00283037 movss xmm6, dword ptr [esp+0x40]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0028303D mulss xmm7, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 00283041 mulss xmm6, xmm5
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00283045 addss xmm6, xmm7
    c.xmm[7] = c.xmm[2];  // 00283049 movaps xmm7, xmm2
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 0028304C mulss xmm7, xmm3
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 00283050 addss xmm6, xmm7
    c.esp = c.esp + 0x10u;  // 00283054 add esp, 0x10
    W32(c.esp + 0x6Cu, c.xmm[6].u[0]);  // 00283057 movss [esp+0x6C], xmm6
    LoadSS(c, 6, R32(c.esp + 0x34u));  // 0028305D movss xmm6, dword ptr [esp+0x34]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 00283063 mulss xmm6, xmm5
    LoadSS(c, 5, R32(c.esp + 0x1Cu));  // 00283067 movss xmm5, dword ptr [esp+0x1C]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 0028306D mulss xmm5, xmm0
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 00283071 addss xmm6, xmm5
    c.xmm[0] = c.xmm[4];  // 00283075 movaps xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00283078 mulss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + 0x54u));  // 0028307C movss xmm3, dword ptr [esp+0x54]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 00283082 addss xmm6, xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 00283086 movss xmm0, dword ptr [esp+0x58]
    W32(c.esp + 0x70u, c.xmm[6].u[0]);  // 0028308C movss [esp+0x70], xmm6
    c.xmm[5] = c.xmm[0];  // 00283092 movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x2Cu));  // 00283095 mulss xmm5, [esp+0x2C]
    c.xmm[6] = c.xmm[3];  // 0028309B movaps xmm6, xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 0028309E mulss xmm6, xmm1
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 002830A2 movss xmm1, dword ptr [esp+0x50]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 002830A8 addss xmm5, xmm6
    c.xmm[6] = c.xmm[1];  // 002830AC movaps xmm6, xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x14u));  // 002830AF mulss xmm6, [esp+0x14]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 002830B5 addss xmm5, xmm6
    W32(c.esp + 0x74u, c.xmm[5].u[0]);  // 002830B9 movss [esp+0x74], xmm5
    c.xmm[5] = c.xmm[0];  // 002830BF movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x30u));  // 002830C2 mulss xmm5, [esp+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 002830C8 mulss xmm0, [esp+0x34]
    c.xmm[6] = c.xmm[1];  // 002830CE movaps xmm6, xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x18u));  // 002830D1 mulss xmm6, [esp+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x1Cu));  // 002830D7 mulss xmm1, [esp+0x1C]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 002830DD addss xmm5, xmm6
    c.xmm[6] = c.xmm[3];  // 002830E1 movaps xmm6, xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[2].f[0]);  // 002830E4 mulss xmm6, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002830E8 addss xmm0, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002830EC mulss xmm3, xmm4
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 002830F0 addss xmm5, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002830F4 addss xmm0, xmm3
    c.eax = c.ebx;  // 002830F8 mov eax, ebx
    c.ecx = c.esp + 0x5Cu;  // 002830FA lea ecx, [esp+0x5C]
    W32(c.esp + 0x78u, c.xmm[5].u[0]);  // 002830FE movss [esp+0x78], xmm5
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00283104 movss [esp+0x7C], xmm0
    CallAt(c, 0x002A27F0, 0x0028310F);  // 0028310A call 0x002A27F0
    c.edi = Pop(c);  // 0028310F pop edi
    c.esi = Pop(c);  // 00283110 pop esi
    c.esp = c.esp + 0x78u;  // 00283111 add esp, 0x78
    return Ret(c);  // 00283114 ret
}

// CG_CalcViewValues (002880A0)
// Quake III's CG_CalcViewValues, as this game has it: the refdef (0x00972b90) cleared, then the cube map view, or the
// view of a scripted camera (0x00935538: its matrix through the renderer's helpers), or the player's: the bob cycle and
// speed, the vehicle's turn, the predicted origin and angles with the prediction error decaying, then the third person,
// tank or first person view, the view axis from the angles and the field of view; the answer is CG_CalcFov's
// (whether the view is under water)
void CG_CalcViewValues(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002880A0 push ebp
    c.ebp = c.esp;  // 002880A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002880A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x108u;  // 002880A6 sub esp, 0x108
    Push(c, c.esi);  // 002880AC push esi
    Push(c, c.edi);  // 002880AD push edi
    c.eax = 0u;  // 002880AE xor eax, eax
    c.ecx = 0x18u;  // 002880B0 mov ecx, 0x18
    c.edi = 0x972B90u;  // 002880B5 mov edi, 0x972B90
    x86_rep_stos(c, kernel::g_base, 4);  // 002880BA rep stosd
    c.eax = R32(0x971A8Cu);  // 002880BC mov eax, [0x00971A8C]
    if (c.eax != 0) {  // 002880C3 jz 0x002880D2
        CallAt(c, 0x0027B3C0, 0x002880CA);  // 002880C5 call 0x0027B3C0
        c.eax = 0u;  // 002880CA xor eax, eax
        c.edi = Pop(c);  // 002880CC pop edi
        c.esi = Pop(c);  // 002880CD pop esi
        c.esp = c.ebp;  // 002880CE mov esp, ebp
        c.ebp = Pop(c);  // 002880D0 pop ebp
        return Ret(c);  // 002880D1 ret
    }
    SetLow8(c.eax, uint32_t(R8(0x935538u)));  // 002880D2 mov al, byte ptr [0x00935538]
    if ((c.eax & 0xFF) != 0) {  // 002880D9 jz 0x00288259
        c.xmm[0] = X86Xmm{};  // 002880DF xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EB20u));  // 002880E2 movss xmm1, dword ptr [0x0083EB20]
        c.eax = c.esp + 0x10u;  // 002880EA lea eax, [esp+0x10]
        Push(c, c.eax);  // 002880EE push eax
        c.ecx = c.esp + 0x34u;  // 002880EF lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 002880F3 push ecx
        c.edx = c.esp + 0x28u;  // 002880F4 lea edx, [esp+0x28]
        Push(c, c.edx);  // 002880F8 push edx
        c.eax = c.esp + 0x4Cu;  // 002880F9 lea eax, [esp+0x4C]
        W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002880FD movss [esp+0x28], xmm1
        W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 00288103 movss [esp+0x40], xmm1
        LoadSS(c, 1, R32(0x83EB34u));  // 00288109 movss xmm1, dword ptr [0x0083EB34]
        Push(c, c.eax);  // 00288111 push eax
        c.ecx = c.esp + 0x60u;  // 00288112 lea ecx, [esp+0x60]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00288116 movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0028811C movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00288122 movss [esp+0x28], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00288128 movss [esp+0x40], xmm0
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0028812E movss [esp+0x48], xmm0
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00288134 movss [esp+0x4C], xmm0
        W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0028813A movss [esp+0x30], xmm1
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00288140 movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00288146 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0028814C movss [esp+0x3C], xmm0
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00288152 movss [esp+0x50], xmm0
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00288158 movss [esp+0x54], xmm0
        W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 0028815E movss [esp+0x58], xmm1
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00288164 movss [esp+0x5C], xmm0
        CallAt(c, 0x000260D0, 0x0028816F);  // 0028816A call 0x000260D0
        c.ecx = 0x960040u;  // 0028816F mov ecx, 0x960040
        c.eax = c.esp + 0x90u;  // 00288174 lea eax, [esp+0x90]
        CallAt(c, 0x0001CBE0, 0x00288180);  // 0028817B call 0x0001CBE0
        c.ecx = c.esp + 0x90u;  // 00288180 lea ecx, [esp+0x90]
        Push(c, c.ecx);  // 00288187 push ecx
        c.edx = c.esp + 0xD4u;  // 00288188 lea edx, [esp+0xD4]
        Push(c, c.edx);  // 0028818F push edx
        c.ecx = c.esp + 0x58u;  // 00288190 lea ecx, [esp+0x58]
        CallAt(c, 0x0001C5B0, 0x00288199);  // 00288194 call 0x0001C5B0
        LoadSS(c, 0, R32(c.esp + 0x50u));  // 00288199 movss xmm0, dword ptr [esp+0x50]
        W32(0x972BC0u, c.xmm[0].u[0]);  // 0028819F movss [0x00972BC0], xmm0
        LoadSS(c, 0, R32(c.esp + 0x54u));  // 002881A7 movss xmm0, dword ptr [esp+0x54]
        W32(0x972BC4u, c.xmm[0].u[0]);  // 002881AD movss [0x00972BC4], xmm0
        LoadSS(c, 0, R32(c.esp + 0x58u));  // 002881B5 movss xmm0, dword ptr [esp+0x58]
        W32(0x972BC8u, c.xmm[0].u[0]);  // 002881BB movss [0x00972BC8], xmm0
        LoadSS(c, 0, R32(c.esp + 0x60u));  // 002881C3 movss xmm0, dword ptr [esp+0x60]
        W32(0x972BCCu, c.xmm[0].u[0]);  // 002881C9 movss [0x00972BCC], xmm0
        LoadSS(c, 0, R32(c.esp + 0x64u));  // 002881D1 movss xmm0, dword ptr [esp+0x64]
        W32(0x972BD0u, c.xmm[0].u[0]);  // 002881D7 movss [0x00972BD0], xmm0
        LoadSS(c, 0, R32(c.esp + 0x68u));  // 002881DF movss xmm0, dword ptr [esp+0x68]
        W32(0x972BD4u, c.xmm[0].u[0]);  // 002881E5 movss [0x00972BD4], xmm0
        LoadSS(c, 0, R32(c.esp + 0x70u));  // 002881ED movss xmm0, dword ptr [esp+0x70]
        W32(0x972BD8u, c.xmm[0].u[0]);  // 002881F3 movss [0x00972BD8], xmm0
        LoadSS(c, 0, R32(c.esp + 0x74u));  // 002881FB movss xmm0, dword ptr [esp+0x74]
        W32(0x972BDCu, c.xmm[0].u[0]);  // 00288201 movss [0x00972BDC], xmm0
        LoadSS(c, 0, R32(c.esp + 0x78u));  // 00288209 movss xmm0, dword ptr [esp+0x78]
        W32(0x972BE0u, c.xmm[0].u[0]);  // 0028820F movss [0x00972BE0], xmm0
        LoadSS(c, 0, R32(c.esp + 0x80u));  // 00288217 movss xmm0, dword ptr [esp+0x80]
        W32(0x972BB0u, c.xmm[0].u[0]);  // 00288220 movss [0x00972BB0], xmm0
        LoadSS(c, 0, R32(c.esp + 0x84u));  // 00288228 movss xmm0, dword ptr [esp+0x84]
        W32(0x972BB4u, c.xmm[0].u[0]);  // 00288231 movss [0x00972BB4], xmm0
        LoadSS(c, 0, R32(c.esp + 0x88u));  // 00288239 movss xmm0, dword ptr [esp+0x88]
        c.eax = 0x972BF0u;  // 00288242 mov eax, 0x972BF0
        c.ecx = 0x972BC0u;  // 00288247 mov ecx, 0x972BC0
        W32(0x972BB8u, c.xmm[0].u[0]);  // 0028824C movss [0x00972BB8], xmm0
        CallAt(c, 0x002A27F0, 0x00288259);  // 00288254 call 0x002A27F0
    }
    CallAt(c, 0x0027C3F0, 0x0028825E);  // 00288259 call 0x0027C3F0
    c.eax = R32(0x972578u);  // 0028825E mov eax, [0x00972578]
    LoadSS(c, 0, R32(0x83EDACu));  // 00288263 movss xmm0, dword ptr [0x0083EDAC]
    c.eax = c.eax & 0xFFu;  // 0028826B and eax, 0xFF
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00288270 cvtsi2ss xmm1, eax
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(0x83EB8Cu);  // 00288274 divss xmm1, [0x0083EB8C]
    ua = uint32_t(R8(0x97257Cu)); ub = 0x10u;
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00288283 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00288287 addss xmm1, xmm0
    W32(0x973A80u, c.xmm[1].u[0]);  // 0028828B movss [0x00973A80], xmm1
    if ((ua & ub) != 0) {  // 00288293 jz 0x002882C8
        c.ecx = R32(0x97253Cu);  // 00288295 mov ecx, [0x0097253C]
        c.ecx = c.ecx - R32(0x9725C0u);  // 0028829B sub ecx, [0x009725C0]
        if (int32_t(c.ecx) < int32_t(0x1F4u)) {  // 002882A7 jnl 0x002882B6
            c.xmm[0] = X86Xmm{};  // 002882A9 xorps xmm0, xmm0
            W32(0x973A84u, c.xmm[0].u[0]);  // 002882AC movss [0x00973A84], xmm0
            goto loc_00288307;  // 002882B4 jmp 0x00288307
        }
        LoadSS(c, 0, R32(0x972568u));  // 002882B6 movss xmm0, dword ptr [0x00972568]
        W32(0x973A84u, c.xmm[0].u[0]);  // 002882BE movss [0x00973A84], xmm0
        goto loc_00288307;  // 002882C6 jmp 0x00288307
    }
    LoadSS(c, 1, R32(0x972560u));  // 002882C8 movss xmm1, dword ptr [0x00972560]
    LoadSS(c, 0, R32(0x972564u));  // 002882D0 movss xmm0, dword ptr [0x00972564]
    c.xmm[2] = c.xmm[1];  // 002882D8 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002882DB mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002882DF movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002882E2 mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002882E6 addss xmm2, xmm1
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 002882EA movss [esp+0x0C], xmm2
    x87_push(c, double(F(c.esp + 0xCu)));  // 002882F0 fld [esp+0x0C]
    CallAt(c, 0x0033ACF4, 0x002882F9);  // 002882F4 call 0x0033ACF4
    FstpF(c, c.esp + 0xCu);  // 002882F9 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002882FD fld [esp+0x0C]
    FstpF(c, 0x973A84u);  // 00288301 fstp [0x00973A84]
loc_00288307:
    CallAt(c, 0x002864A0, 0x0028830C);  // 00288307 call 0x002864A0
    CallAt(c, 0x002812D0, 0x00288311);  // 0028830C call 0x002812D0
    SetLow8(c.eax, uint32_t(R8(0x935538u)));  // 00288311 mov al, byte ptr [0x00935538]
    if ((c.eax & 0xFF) == 0) {  // 00288318 jnz 0x0028837A
        LoadSS(c, 0, R32(0x972550u));  // 0028831A movss xmm0, dword ptr [0x00972550]
        W32(0x972BB0u, c.xmm[0].u[0]);  // 00288322 movss [0x00972BB0], xmm0
        LoadSS(c, 0, R32(0x972554u));  // 0028832A movss xmm0, dword ptr [0x00972554]
        W32(0x972BB4u, c.xmm[0].u[0]);  // 00288332 movss [0x00972BB4], xmm0
        LoadSS(c, 0, R32(0x972558u));  // 0028833A movss xmm0, dword ptr [0x00972558]
        W32(0x972BB8u, c.xmm[0].u[0]);  // 00288342 movss [0x00972BB8], xmm0
        LoadSS(c, 0, R32(0x9725ECu));  // 0028834A movss xmm0, dword ptr [0x009725EC]
        W32(0x972BF0u, c.xmm[0].u[0]);  // 00288352 movss [0x00972BF0], xmm0
        LoadSS(c, 0, R32(0x9725F0u));  // 0028835A movss xmm0, dword ptr [0x009725F0]
        W32(0x972BF4u, c.xmm[0].u[0]);  // 00288362 movss [0x00972BF4], xmm0
        LoadSS(c, 0, R32(0x9725F4u));  // 0028836A movss xmm0, dword ptr [0x009725F4]
        W32(0x972BF8u, c.xmm[0].u[0]);  // 00288372 movss [0x00972BF8], xmm0
    }
    c.eax = R32(0x972574u);  // 0028837A mov eax, [0x00972574]
    if (c.eax == 0x1u) goto loc_00288432;  // 00288382 jz 0x00288432
    if (c.eax == 0x5u) goto loc_00288432;  // 0028838B jz 0x00288432
    LoadSS(c, 1, R32(0x94B9C8u));  // 00288391 movss xmm1, dword ptr [0x0094B9C8]
    c.xmm[2] = X86Xmm{};  // 00288399 xorps xmm2, xmm2
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_00288432;  // 0028839F jbe 0x00288432
    c.edx = R32(0x97253Cu);  // 002883A5 mov edx, [0x0097253C]
    c.edx = c.edx - R32(0x972AD4u);  // 002883AB sub edx, [0x00972AD4]
    c.xmm[3].f[0] = float(int32_t(c.edx));  // 002883B1 cvtsi2ss xmm3, edx
    c.xmm[0] = c.xmm[1];  // 002883B5 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002883B8 subss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002883BC divss xmm0, xmm1
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_00288428;  // 002883C3 jbe 0x00288428
    LoadSS(c, 1, R32(0x83EB20u));  // 002883C5 movss xmm1, dword ptr [0x0083EB20]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00288428;  // 002883D0 jbe 0x00288428
    LoadSS(c, 1, R32(0x972AD8u));  // 002883D2 movss xmm1, dword ptr [0x00972AD8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002883DA mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x972BB0u));  // 002883DE addss xmm1, [0x00972BB0]
    W32(0x972BB0u, c.xmm[1].u[0]);  // 002883E6 movss [0x00972BB0], xmm1
    LoadSS(c, 1, R32(0x972ADCu));  // 002883EE movss xmm1, dword ptr [0x00972ADC]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002883F6 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x972BB4u));  // 002883FA addss xmm1, [0x00972BB4]
    W32(0x972BB4u, c.xmm[1].u[0]);  // 00288402 movss [0x00972BB4], xmm1
    LoadSS(c, 1, R32(0x972AE0u));  // 0028840A movss xmm1, dword ptr [0x00972AE0]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00288412 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x972BB8u));  // 00288416 addss xmm1, [0x00972BB8]
    W32(0x972BB8u, c.xmm[1].u[0]);  // 0028841E movss [0x00972BB8], xmm1
    goto loc_00288432;  // 00288426 jmp 0x00288432
loc_00288428:
    W32(0x972AD4u, 0x0u);  // 00288428 mov dword ptr [0x00972AD4], 0x00
loc_00288432:
    CallAt(c, 0x00286340, 0x00288437);  // 00288432 call 0x00286340
    SetLow8(c.eax, uint32_t(R8(0x935538u)));  // 00288437 mov al, byte ptr [0x00935538]
    if ((c.eax & 0xFF) != 0) goto loc_00288483;  // 0028843E jnz 0x00288483
    c.eax = R32(0x972548u);  // 00288440 mov eax, [0x00972548]
    if (c.eax != 0) {  // 00288447 jz 0x00288450
        CallAt(c, 0x002873E0, 0x0028844E);  // 00288449 call 0x002873E0
        goto loc_00288483;  // 0028844E jmp 0x00288483
    }
    c.eax = R32(0x9481E4u);  // 00288450 mov eax, [0x009481E4]
    if (c.eax == 0) goto loc_0028847E;  // 00288457 jz 0x0028847E
    if (R32(0x972A38u) != 0x2u) goto loc_0028847E;  // 00288460 jnz 0x0028847E
    if ((R32(0x972610u) & 0x100000u) == 0) goto loc_0028847E;  // 0028846C jz 0x0028847E
    c.eax = R32(0x9729B8u);  // 0028846E mov eax, [0x009729B8]
    if (c.eax == 0) goto loc_0028847E;  // 00288475 jz 0x0028847E
    CallAt(c, 0x00286DA0, 0x0028847C);  // 00288477 call 0x00286DA0
    goto loc_00288483;  // 0028847C jmp 0x00288483
loc_0028847E:
    CallAt(c, 0x00281AD0, 0x00288483);  // 0028847E call 0x00281AD0
loc_00288483:
    Push(c, 0x972BC0u);  // 00288483 push 0x972BC0
    Push(c, 0x972BF0u);  // 00288488 push 0x972BF0
    c.esi = 0x972BD8u;  // 0028848D mov esi, 0x972BD8
    c.edi = c.esp + 0x18u;  // 00288492 lea edi, [esp+0x18]
    CallAt(c, 0x002A2AF0, 0x0028849B);  // 00288496 call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 0028849B xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 0028849E movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x18u);  // 002884A1 subss xmm1, [esp+0x18]
    W32(0x972BCCu, c.xmm[1].u[0]);  // 002884A7 movss [0x00972BCC], xmm1
    c.xmm[1] = c.xmm[0];  // 002884AF movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);  // 002884B2 subss xmm1, [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 002884B8 subss xmm0, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 002884BE add esp, 0x08
    W32(0x972BD0u, c.xmm[1].u[0]);  // 002884C1 movss [0x00972BD0], xmm1
    W32(0x972BD4u, c.xmm[0].u[0]);  // 002884C9 movss [0x00972BD4], xmm0
    CallAt(c, 0x002843E0, 0x002884D6);  // 002884D1 call 0x002843E0
    c.edi = Pop(c);  // 002884D6 pop edi
    c.esi = Pop(c);  // 002884D7 pop esi
    c.esp = c.ebp;  // 002884D8 mov esp, ebp
    c.ebp = Pop(c);  // 002884DA pop ebp
    return Ret(c);  // 002884DB ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00282340) { decomp::exact::CG_DrawDamageDirectionIcons(ctx); }
DECOMP_FUNC(00282EF0) { decomp::exact::CG_RotateAnglesByView(ctx); }
DECOMP_FUNC(002880A0) { decomp::exact::CG_CalcViewValues(ctx); }
