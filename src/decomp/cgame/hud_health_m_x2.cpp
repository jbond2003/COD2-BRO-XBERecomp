// cgame/hud_health: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// HudCompHealth_Update (00319370)
void HudCompHealth_Update(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x30u;  // 00319370 sub esp, 0x30
    Push(c, c.edi);  // 00319373 push edi
    c.edi = c.ecx;  // 00319374 mov edi, ecx
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x4u)));  // 00319376 mov al, byte ptr [edi+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_0031986F;  // 0031937B jz 0x0031986F
    c.eax = R32(0x971AA8u);  // 00319381 mov eax, [0x00971AA8]
    if (c.eax == 0) goto loc_0031986F;  // 00319388 jz 0x0031986F
    c.eax = c.eax + 0x10u;  // 0031938E add eax, 0x10
    if (c.eax == 0) goto loc_0031986F;  // 00319391 jz 0x0031986F
    c.ecx = R32(c.eax + 0x100u);  // 00319397 mov ecx, [eax+0x100]
    if (c.ecx == 0) goto loc_003193DF;  // 0031939F jz 0x003193DF
    c.eax = R32(c.eax + 0x108u);  // 003193A1 mov eax, [eax+0x108]
    if (c.eax == 0) goto loc_003193DF;  // 003193A9 jz 0x003193DF
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 003193AB cvtsi2ss xmm1, eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 003193AF cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 003193B3 divss xmm0, xmm1
    c.xmm[1] = X86Xmm{};  // 003193B7 xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.edi + 0x18u, c.xmm[0].u[0]);  // 003193BD movss [edi+0x18], xmm0
    if (fa > fb) {  // 003193C2 jbe 0x003193CB
        W32(c.edi + 0x18u, c.xmm[1].u[0]);  // 003193C4 movss [edi+0x18], xmm1
        goto loc_003193EA;  // 003193C9 jmp 0x003193EA
    }
    LoadSS(c, 2, R32(0x83EB20u));  // 003193CB movss xmm2, dword ptr [0x0083EB20]
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_003193EA;  // 003193D6 jbe 0x003193EA
    W32(c.edi + 0x18u, c.xmm[2].u[0]);  // 003193D8 movss [edi+0x18], xmm2
    goto loc_003193EA;  // 003193DD jmp 0x003193EA
loc_003193DF:
    c.xmm[0] = X86Xmm{};  // 003193DF xorps xmm0, xmm0
    W32(c.edi + 0x18u, c.xmm[0].u[0]);  // 003193E2 movss [edi+0x18], xmm0
    c.xmm[1] = c.xmm[0];  // 003193E7 movaps xmm1, xmm0
loc_003193EA:
    LoadSS(c, 0, R32(c.edi + 0x18u));  // 003193EA movss xmm0, dword ptr [edi+0x18]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    Push(c, c.ebx);  // 003193F2 push ebx
    Push(c, c.ebp);  // 003193F3 push ebp
    Push(c, c.esi);  // 003193F4 push esi
    if (!(fa > fb)) goto loc_0031964A;  // 003193F5 jbe 0x0031964A
    LoadSS(c, 0, R32(0x83ED28u));  // 003193FB movss xmm0, dword ptr [0x0083ED28]
    LoadSS(c, 1, R32(c.edi + 0x18u));  // 00319403 movss xmm1, dword ptr [edi+0x18]
    fa = c.xmm[1].f[0]; fb = F(0x83EB24u);
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0031940F movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EC44u));  // 00319415 movss xmm0, dword ptr [0x0083EC44]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0031941D movss [esp+0x18], xmm0
    if (fa > fb) {  // 00319423 jbe 0x00319441
        LoadSS(c, 0, R32(0x83EB20u));  // 00319425 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0031942D subss xmm0, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE1Cu));  // 00319431 mulss xmm0, [0x0083EE1C]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00319439 movss [esp+0x1C], xmm0
        goto loc_00319460;  // 0031943F jmp 0x00319460
    }
    LoadSS(c, 1, R32(c.edi + 0x18u));  // 00319441 movss xmm1, dword ptr [edi+0x18]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83ECA0u));  // 00319446 addss xmm1, [0x0083ECA0]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0031944E mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83066Cu));  // 00319452 addss xmm1, [0x0083066C]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0031945A movss [esp+0x18], xmm1
loc_00319460:
    x87_push(c, double(F(c.esp + 0x18u)));  // 00319460 fld [esp+0x18]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00319464 mov byte ptr [esp+0x14], 0x00
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00319469 fmul [0x0083EB8C]
    CallAt(c, 0x001F0BF4, 0x00319474);  // 0031946F call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 00319474 fld [esp+0x1C]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00319478 fmul [0x0083EB8C]
    W8(c.esp + 0x15u, uint8_t((c.eax & 0xFF)));  // 0031947E mov byte ptr [esp+0x15], al
    CallAt(c, 0x001F0BF4, 0x00319487);  // 00319482 call 0x001F0BF4
    c.ecx = R32(c.edi + 0x8u);  // 00319487 mov ecx, [edi+0x08]
    W8(c.esp + 0x16u, uint8_t((c.eax & 0xFF)));  // 0031948A mov byte ptr [esp+0x16], al
    c.eax = R32(c.ecx);  // 0031948E mov eax, [ecx]
    W8(c.esp + 0x17u, uint8_t(0xFFu));  // 00319490 mov byte ptr [esp+0x17], 0xFF
    c.edx = R32(c.esp + 0x14u);  // 00319495 mov edx, [esp+0x14]
    Push(c, c.edx);  // 00319499 push edx
    CallAt(c, R32(c.eax + 0x70u), 0x0031949D);  // 0031949A call [eax+0x70]
    LoadSS(c, 0, R32(c.edi + 0x18u));  // 0031949D movss xmm0, dword ptr [edi+0x18]
    c.xmm[1] = X86Xmm{};  // 003194A2 xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.eax = R32(c.edi + 0x8u);  // 003194A8 mov eax, [edi+0x08]
    LoadSS(c, 2, R32(0x83EB20u));  // 003194AB movss xmm2, dword ptr [0x0083EB20]
    if (fa > fb) {  // 003194B3 jbe 0x003194BA
        c.xmm[0] = c.xmm[1];  // 003194B5 movaps xmm0, xmm1
        goto loc_003194C2;  // 003194B8 jmp 0x003194C2
    }
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_003194C2;  // 003194BD jbe 0x003194C2
    c.xmm[0] = c.xmm[2];  // 003194BF movaps xmm0, xmm2
loc_003194C2:
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    LoadSS(c, 1, R32(c.eax + 0x34u));  // 003194C5 movss xmm1, dword ptr [eax+0x34]
    c.eax = R32(c.eax + 0x20u);  // 003194CA mov eax, [eax+0x20]
    c.ebp = R32(c.eax);  // 003194CD mov ebp, [eax]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 003194CF movss [esp+0x14], xmm0
    if (fa > fb) {  // 003194D5 jbe 0x003194E9
        LoadSS(c, 2, R32(0x83EBA8u));  // 003194D7 movss xmm2, dword ptr [0x0083EBA8]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 003194DF subss xmm2, xmm0
        W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 003194E3 movss [esp+0x14], xmm2
    }
    LoadSS(c, 0, R32(c.ebp + 0x24u));  // 003194E9 movss xmm0, dword ptr [ebp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp);  // 003194EE subss xmm0, [ebp]
    LoadSS(c, 3, R32(c.ebp + 0x40u));  // 003194F3 movss xmm3, dword ptr [ebp+0x40]
    LoadSS(c, 2, R32(c.ebp + 0x48u));  // 003194F8 movss xmm2, dword ptr [ebp+0x48]
    LoadSS(c, 4, R32(c.ebp + 0x44u));  // 003194FD movss xmm4, dword ptr [ebp+0x44]
    LoadSS(c, 5, R32(c.ebp + 0x80u));  // 00319502 movss xmm5, dword ptr [ebp+0x80]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0031950A mulss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0031950E mulss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(c.ebp + 0x5Cu));  // 00319514 movss xmm1, dword ptr [ebp+0x5C]
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    c.ebx = c.ebp + 0x40u;  // 0031951C lea ebx, [ebp+0x40]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0031951F addss xmm0, xmm3
    W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 00319523 movss [esp+0x30], xmm3
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00319529 movss [esp+0x3C], xmm0
    W32(c.esp + 0x20u, c.xmm[4].u[0]);  // 0031952F movss [esp+0x20], xmm4
    W32(c.esp + 0x2Cu, c.xmm[5].u[0]);  // 00319535 movss [esp+0x2C], xmm5
    if (!(fa >= fb)) goto loc_0031956D;  // 0031953B jb 0x0031956D
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0031953D subss xmm2, xmm1
    LoadSS(c, 1, R32(0x83EB4Cu));  // 00319541 movss xmm1, dword ptr [0x0083EB4C]
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_0031957E;  // 0031954C jbe 0x0031957E
loc_0031954E:
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 0031954E mov byte ptr [esp+0x13], 0x01
    W32(c.esp + 0x34u, c.xmm[3].u[0]);  // 00319553 movss [esp+0x34], xmm3
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00319559 movss [esp+0x38], xmm0
    W32(c.esp + 0x28u, c.xmm[4].u[0]);  // 0031955F movss [esp+0x28], xmm4
    W32(c.esp + 0x24u, c.xmm[5].u[0]);  // 00319565 movss [esp+0x24], xmm5
    goto loc_0031959B;  // 0031956B jmp 0x0031959B
loc_0031956D:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0031956D subss xmm1, xmm2
    LoadSS(c, 2, R32(0x83EB4Cu));  // 00319571 movss xmm2, dword ptr [0x0083EB4C]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) goto loc_0031954E;  // 0031957C jnbe 0x0031954E
loc_0031957E:
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 0031957E mov byte ptr [esp+0x13], 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00319583 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[3].u[0]);  // 00319589 movss [esp+0x38], xmm3
    W32(c.esp + 0x28u, c.xmm[5].u[0]);  // 0031958F movss [esp+0x28], xmm5
    W32(c.esp + 0x24u, c.xmm[4].u[0]);  // 00319595 movss [esp+0x24], xmm4
loc_0031959B:
    c.esi = 0u;  // 0031959B xor esi, esi
    // 0031959D lea ecx, [ecx] (filler)
loc_003195A0:
    c.ecx = R32(c.esp + c.esi * 4 + 0x20u);  // 003195A0 mov ecx, [esp+esi*4+0x20]
    c.edx = R32(c.esp + c.esi * 4 + 0x30u);  // 003195A4 mov edx, [esp+esi*4+0x30]
    Push(c, c.ecx);  // 003195A8 push ecx
    Push(c, c.edx);  // 003195A9 push edx
    Push(c, c.esi);  // 003195AA push esi
    Push(c, c.ebx);  // 003195AB push ebx
    CallAt(c, 0x0005DF30, 0x003195B1);  // 003195AC call 0x0005DF30
    c.esp = c.esp + 0x10u;  // 003195B1 add esp, 0x10
    c.esi = c.esi + 1u;  // 003195B4 inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_003195A0;  // 003195B8 jl 0x003195A0
    LoadSS(c, 1, R32(c.ebp + 0x48u));  // 003195BA movss xmm1, dword ptr [ebp+0x48]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 003195BF mov al, byte ptr [esp+0x13]
    ua = (c.eax & 0xFF);
    LoadSS(c, 2, R32(c.ebp + 0x4Cu));  // 003195C5 movss xmm2, dword ptr [ebp+0x4C]
    LoadSS(c, 3, R32(c.ebp + 0x88u));  // 003195CA movss xmm3, dword ptr [ebp+0x88]
    c.xmm[0] = c.xmm[1];  // 003195D2 movaps xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 003195D5 addss xmm0, [esp+0x14]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 003195DB movss [esp+0x20], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 003195E1 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 003195E7 movss [esp+0x30], xmm2
    W32(c.esp + 0x3Cu, c.xmm[3].u[0]);  // 003195ED movss [esp+0x3C], xmm3
    if (ua != 0) {  // 003195F3 jz 0x0031960F
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 003195F5 movss [esp+0x24], xmm1
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 003195FB movss [esp+0x28], xmm0
        W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 00319601 movss [esp+0x38], xmm2
        W32(c.esp + 0x34u, c.xmm[3].u[0]);  // 00319607 movss [esp+0x34], xmm3
        goto loc_00319627;  // 0031960D jmp 0x00319627
    }
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0031960F movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00319615 movss [esp+0x28], xmm1
    W32(c.esp + 0x38u, c.xmm[3].u[0]);  // 0031961B movss [esp+0x38], xmm3
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 00319621 movss [esp+0x34], xmm2
loc_00319627:
    c.esi = 0u;  // 00319627 xor esi, esi
    // 00319629 lea esp, [esp] (filler)
loc_00319630:
    c.eax = R32(c.esp + c.esi * 4 + 0x30u);  // 00319630 mov eax, [esp+esi*4+0x30]
    c.ecx = R32(c.esp + c.esi * 4 + 0x20u);  // 00319634 mov ecx, [esp+esi*4+0x20]
    Push(c, c.eax);  // 00319638 push eax
    Push(c, c.ecx);  // 00319639 push ecx
    Push(c, c.esi);  // 0031963A push esi
    Push(c, c.ebx);  // 0031963B push ebx
    CallAt(c, 0x0005DF60, 0x00319641);  // 0031963C call 0x0005DF60
    c.esp = c.esp + 0x10u;  // 00319641 add esp, 0x10
    c.esi = c.esi + 1u;  // 00319644 inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00319630;  // 00319648 jl 0x00319630
loc_0031964A:
    LoadSS(c, 0, R32(c.edi + 0x1Cu));  // 0031964A movss xmm0, dword ptr [edi+0x1C]
    if (c.xmm[0].f[0] > F(c.edi + 0x18u)) {  // 00319653 jbe 0x00319680
        c.xmm[1].f[0] = float(int32_t(R32(0x972534u)));  // 00319655 cvtsi2ss xmm1, [0x00972534]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE18u));  // 0031965D mulss xmm1, [0x0083EE18]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00319665 subss xmm0, xmm1
        LoadSS(c, 1, R32(c.edi + 0x18u));  // 00319669 movss xmm1, dword ptr [edi+0x18]
        fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
        W32(c.edi + 0x1Cu, c.xmm[0].u[0]);  // 00319671 movss [edi+0x1C], xmm0
        if (!(fa >= fb)) goto loc_00319686;  // 00319676 jb 0x00319686
        c.edx = R32(c.edi + 0x18u);  // 00319678 mov edx, [edi+0x18]
        W32(c.edi + 0x1Cu, c.edx);  // 0031967B mov [edi+0x1C], edx
        goto loc_00319686;  // 0031967E jmp 0x00319686
    }
    c.eax = R32(c.edi + 0x18u);  // 00319680 mov eax, [edi+0x18]
    W32(c.edi + 0x1Cu, c.eax);  // 00319683 mov [edi+0x1C], eax
loc_00319686:
    LoadSS(c, 0, R32(c.edi + 0x1Cu));  // 00319686 movss xmm0, dword ptr [edi+0x1C]
    if (!(c.xmm[0].f[0] > F(c.edi + 0x18u))) goto loc_00319868;  // 0031968F jbe 0x00319868
    c.ecx = R32(c.edi + 0x14u);  // 00319695 mov ecx, [edi+0x14]
    c.edx = R32(c.ecx);  // 00319698 mov edx, [ecx]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0031969A mov byte ptr [esp+0x14], 0x00
    W8(c.esp + 0x15u, uint8_t(0x0u));  // 0031969F mov byte ptr [esp+0x15], 0x00
    W8(c.esp + 0x16u, uint8_t(0xFFu));  // 003196A4 mov byte ptr [esp+0x16], 0xFF
    W8(c.esp + 0x17u, uint8_t(0xFFu));  // 003196A9 mov byte ptr [esp+0x17], 0xFF
    c.eax = R32(c.esp + 0x14u);  // 003196AE mov eax, [esp+0x14]
    Push(c, c.eax);  // 003196B2 push eax
    CallAt(c, R32(c.edx + 0x70u), 0x003196B6);  // 003196B3 call [edx+0x70]
    LoadSS(c, 0, R32(c.edi + 0x1Cu));  // 003196B6 movss xmm0, dword ptr [edi+0x1C]
    c.xmm[1] = X86Xmm{};  // 003196BB xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.eax = R32(c.edi + 0x14u);  // 003196C1 mov eax, [edi+0x14]
    LoadSS(c, 2, R32(0x83EB20u));  // 003196C4 movss xmm2, dword ptr [0x0083EB20]
    if (fa > fb) {  // 003196CC jbe 0x003196D3
        c.xmm[0] = c.xmm[1];  // 003196CE movaps xmm0, xmm1
        goto loc_003196DB;  // 003196D1 jmp 0x003196DB
    }
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_003196DB;  // 003196D6 jbe 0x003196DB
    c.xmm[0] = c.xmm[2];  // 003196D8 movaps xmm0, xmm2
loc_003196DB:
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    c.ecx = R32(c.eax + 0x20u);  // 003196DE mov ecx, [eax+0x20]
    LoadSS(c, 1, R32(c.eax + 0x34u));  // 003196E1 movss xmm1, dword ptr [eax+0x34]
    c.ebp = R32(c.ecx);  // 003196E6 mov ebp, [ecx]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 003196E8 movss [esp+0x14], xmm0
    if (fa > fb) {  // 003196EE jbe 0x00319702
        LoadSS(c, 2, R32(0x83EBA8u));  // 003196F0 movss xmm2, dword ptr [0x0083EBA8]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 003196F8 subss xmm2, xmm0
        W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 003196FC movss [esp+0x14], xmm2
    }
    LoadSS(c, 0, R32(c.ebp + 0x24u));  // 00319702 movss xmm0, dword ptr [ebp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp);  // 00319707 subss xmm0, [ebp]
    LoadSS(c, 3, R32(c.ebp + 0x40u));  // 0031970C movss xmm3, dword ptr [ebp+0x40]
    LoadSS(c, 2, R32(c.ebp + 0x48u));  // 00319711 movss xmm2, dword ptr [ebp+0x48]
    LoadSS(c, 4, R32(c.ebp + 0x44u));  // 00319716 movss xmm4, dword ptr [ebp+0x44]
    LoadSS(c, 5, R32(c.ebp + 0x80u));  // 0031971B movss xmm5, dword ptr [ebp+0x80]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00319723 mulss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 00319727 mulss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(c.ebp + 0x5Cu));  // 0031972D movss xmm1, dword ptr [ebp+0x5C]
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    c.ebx = c.ebp + 0x40u;  // 00319735 lea ebx, [ebp+0x40]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00319738 addss xmm0, xmm3
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 0031973C movss [esp+0x20], xmm3
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00319742 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[4].u[0]);  // 00319748 movss [esp+0x30], xmm4
    W32(c.esp + 0x3Cu, c.xmm[5].u[0]);  // 0031974E movss [esp+0x3C], xmm5
    if (!(fa >= fb)) goto loc_00319786;  // 00319754 jb 0x00319786
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 00319756 subss xmm2, xmm1
    LoadSS(c, 1, R32(0x83EB4Cu));  // 0031975A movss xmm1, dword ptr [0x0083EB4C]
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_00319797;  // 00319765 jbe 0x00319797
loc_00319767:
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 00319767 mov byte ptr [esp+0x13], 0x01
    W32(c.esp + 0x24u, c.xmm[3].u[0]);  // 0031976C movss [esp+0x24], xmm3
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00319772 movss [esp+0x28], xmm0
    W32(c.esp + 0x38u, c.xmm[4].u[0]);  // 00319778 movss [esp+0x38], xmm4
    W32(c.esp + 0x34u, c.xmm[5].u[0]);  // 0031977E movss [esp+0x34], xmm5
    goto loc_003197B4;  // 00319784 jmp 0x003197B4
loc_00319786:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00319786 subss xmm1, xmm2
    LoadSS(c, 2, R32(0x83EB4Cu));  // 0031978A movss xmm2, dword ptr [0x0083EB4C]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) goto loc_00319767;  // 00319795 jnbe 0x00319767
loc_00319797:
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 00319797 mov byte ptr [esp+0x13], 0x00
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0031979C movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 003197A2 movss [esp+0x28], xmm3
    W32(c.esp + 0x38u, c.xmm[5].u[0]);  // 003197A8 movss [esp+0x38], xmm5
    W32(c.esp + 0x34u, c.xmm[4].u[0]);  // 003197AE movss [esp+0x34], xmm4
loc_003197B4:
    c.esi = 0u;  // 003197B4 xor esi, esi
loc_003197B6:
    c.edx = R32(c.esp + c.esi * 4 + 0x30u);  // 003197B6 mov edx, [esp+esi*4+0x30]
    c.eax = R32(c.esp + c.esi * 4 + 0x20u);  // 003197BA mov eax, [esp+esi*4+0x20]
    Push(c, c.edx);  // 003197BE push edx
    Push(c, c.eax);  // 003197BF push eax
    Push(c, c.esi);  // 003197C0 push esi
    Push(c, c.ebx);  // 003197C1 push ebx
    CallAt(c, 0x0005DF30, 0x003197C7);  // 003197C2 call 0x0005DF30
    c.esp = c.esp + 0x10u;  // 003197C7 add esp, 0x10
    c.esi = c.esi + 1u;  // 003197CA inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_003197B6;  // 003197CE jl 0x003197B6
    LoadSS(c, 1, R32(c.ebp + 0x48u));  // 003197D0 movss xmm1, dword ptr [ebp+0x48]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 003197D5 mov al, byte ptr [esp+0x13]
    ua = (c.eax & 0xFF);
    LoadSS(c, 2, R32(c.ebp + 0x4Cu));  // 003197DB movss xmm2, dword ptr [ebp+0x4C]
    LoadSS(c, 3, R32(c.ebp + 0x88u));  // 003197E0 movss xmm3, dword ptr [ebp+0x88]
    c.xmm[0] = c.xmm[1];  // 003197E8 movaps xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 003197EB addss xmm0, [esp+0x14]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 003197F1 movss [esp+0x20], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 003197F7 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 003197FD movss [esp+0x30], xmm2
    W32(c.esp + 0x3Cu, c.xmm[3].u[0]);  // 00319803 movss [esp+0x3C], xmm3
    if (ua != 0) {  // 00319809 jz 0x00319825
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0031980B movss [esp+0x24], xmm1
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00319811 movss [esp+0x28], xmm0
        W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 00319817 movss [esp+0x38], xmm2
        W32(c.esp + 0x34u, c.xmm[3].u[0]);  // 0031981D movss [esp+0x34], xmm3
        goto loc_0031983D;  // 00319823 jmp 0x0031983D
    }
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00319825 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0031982B movss [esp+0x28], xmm1
    W32(c.esp + 0x38u, c.xmm[3].u[0]);  // 00319831 movss [esp+0x38], xmm3
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 00319837 movss [esp+0x34], xmm2
loc_0031983D:
    c.esi = 0u;  // 0031983D xor esi, esi
loc_00319840:
    c.ecx = R32(c.esp + c.esi * 4 + 0x30u);  // 00319840 mov ecx, [esp+esi*4+0x30]
    c.edx = R32(c.esp + c.esi * 4 + 0x20u);  // 00319844 mov edx, [esp+esi*4+0x20]
    Push(c, c.ecx);  // 00319848 push ecx
    Push(c, c.edx);  // 00319849 push edx
    Push(c, c.esi);  // 0031984A push esi
    Push(c, c.ebx);  // 0031984B push ebx
    CallAt(c, 0x0005DF60, 0x00319851);  // 0031984C call 0x0005DF60
    c.esp = c.esp + 0x10u;  // 00319851 add esp, 0x10
    c.esi = c.esi + 1u;  // 00319854 inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00319840;  // 00319858 jl 0x00319840
    c.esi = Pop(c);  // 0031985A pop esi
    c.ebp = Pop(c);  // 0031985B pop ebp
    c.ebx = Pop(c);  // 0031985C pop ebx
    W8(c.edi + 0x20u, uint8_t(0x1u));  // 0031985D mov byte ptr [edi+0x20], 0x01
    c.edi = Pop(c);  // 00319861 pop edi
    c.esp = c.esp + 0x30u;  // 00319862 add esp, 0x30
    return Ret(c, 0x4);  // 00319865 ret 0x04
loc_00319868:
    c.esi = Pop(c);  // 00319868 pop esi
    c.ebp = Pop(c);  // 00319869 pop ebp
    W8(c.edi + 0x20u, uint8_t(0x0u));  // 0031986A mov byte ptr [edi+0x20], 0x00
    c.ebx = Pop(c);  // 0031986E pop ebx
loc_0031986F:
    c.edi = Pop(c);  // 0031986F pop edi
    c.esp = c.esp + 0x30u;  // 00319870 add esp, 0x30
    return Ret(c, 0x4);  // 00319873 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00319370) { decomp::exact::HudCompHealth_Update(ctx); }
