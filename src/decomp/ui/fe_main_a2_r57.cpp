// ui / fe_main, agent 2 round 57: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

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

// FE_DrawRadialGauge (00321A40): (esi the gauge, xmm1 its angle) a round gauge drawn up to the angle as quads, a quarter turn each: the corners and texture coordinates from the angle's sine and cosine
void FE_DrawRadialGauge(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.xmm[0] = X86Xmm{};  // 00321A40 xorps xmm0, xmm0
    LoadSS(c, 2, R32(0x83EDACu));  // 00321A43 movss xmm2, dword ptr [0x0083EDAC]
    c.esp = c.esp - 0x178u;  // 00321A4B sub esp, 0x178
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_00321A5F;  // 00321A54 jbe 0x00321A5F
loc_00321A56:
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00321A56 addss xmm1, xmm2
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_00321A56;  // 00321A5D jnbe 0x00321A56
loc_00321A5F:
    c.eax = R32(c.esi + 0x2Cu);  // 00321A5F mov eax, [esi+0x2C]
    LoadSS(c, 3, R32(c.eax + 0x10u));  // 00321A62 movss xmm3, dword ptr [eax+0x10]
    if (!(c.xmm[1].f[0] > c.xmm[3].f[0])) goto loc_00321A79;  // 00321A6A jbe 0x00321A79
    c.esp = c.esp;  // 00321A6C lea esp, [esp]
loc_00321A70:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00321A70 subss xmm1, xmm2
    if (c.xmm[1].f[0] > c.xmm[3].f[0]) goto loc_00321A70;  // 00321A77 jnbe 0x00321A70
loc_00321A79:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x31u)));  // 00321A79 mov cl, byte ptr [eax+0x31]
    Push(c, c.ebx);  // 00321A7C push ebx
    Push(c, c.ebp);  // 00321A7D push ebp
    c.ebp = 0u;  // 00321A7E xor ebp, ebp
    ua = (c.ecx & 0xFF);
    W32(c.esp + 0x1Cu, c.ebp);  // 00321A82 mov [esp+0x1C], ebp
    c.xmm[2] = c.xmm[1];  // 00321A86 movaps xmm2, xmm1
    if (ua == 0) {  // 00321A89 jnz 0x00321A94
        LoadSS(c, 2, R32(c.eax + 0x28u));  // 00321A8B movss xmm2, dword ptr [eax+0x28]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00321A90 addss xmm2, xmm1
    }
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00321A97 movss [esp+0x18], xmm0
    if (!(fa > fb)) goto loc_00321ACE;  // 00321A9D jbe 0x00321ACE
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_00321ACE;  // 00321AA2 jbe 0x00321ACE
    LoadSS(c, 1, R32(0x83ED0Cu));  // 00321AA4 movss xmm1, dword ptr [0x0083ED0C]
    c.esp = c.esp;  // 00321AAC lea esp, [esp]
loc_00321AB0:
    if (int32_t(c.ebp) < int32_t(0x4u)) {  // 00321AB3 jnl 0x00321ACA
        c.ebp = c.ebp + 1u;  // 00321AB5 inc ebp
        if (c.xmm[1].f[0] >= c.xmm[2].f[0]) {  // 00321AB9 jb 0x00321AC1
            W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 00321ABB movss [esp+0x18], xmm2
        }
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 00321AC1 subss xmm2, xmm1
        if (c.xmm[2].f[0] > c.xmm[0].f[0]) goto loc_00321AB0;  // 00321AC8 jnbe 0x00321AB0
    }
    W32(c.esp + 0x1Cu, c.ebp);  // 00321ACA mov [esp+0x1C], ebp
loc_00321ACE:
    LoadSS(c, 2, R32(c.eax + 0x20u));  // 00321ACE movss xmm2, dword ptr [eax+0x20]
    LoadSS(c, 3, R32(c.eax + 0x18u));  // 00321AD3 movss xmm3, dword ptr [eax+0x18]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x30u)));  // 00321AD8 mov cl, byte ptr [eax+0x30]
    ua = (c.ecx & 0xFF);
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 00321ADD movss [esp+0x30], xmm2
    LoadSS(c, 2, R32(c.eax + 0x24u));  // 00321AE3 movss xmm2, dword ptr [eax+0x24]
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 00321AE8 movss [esp+0x40], xmm2
    W32(c.esp + 0xC0u, c.xmm[3].u[0]);  // 00321AEE movss [esp+0xC0], xmm3
    LoadSS(c, 3, R32(c.eax + 0x1Cu));  // 00321AF7 movss xmm3, dword ptr [eax+0x1C]
    c.xmm[2] = c.xmm[0];  // 00321AFC movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x20u);  // 00321AFF subss xmm2, [eax+0x20]
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 00321B04 movss [esp+0x48], xmm2
    W32(c.esp + 0xD0u, c.xmm[3].u[0]);  // 00321B0A movss [esp+0xD0], xmm3
    c.xmm[1] = c.xmm[0];  // 00321B13 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x24u);  // 00321B16 subss xmm1, [eax+0x24]
    c.xmm[2] = c.xmm[0];  // 00321B1B movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x1Cu);  // 00321B1E subss xmm2, [eax+0x1C]
    c.xmm[3] = c.xmm[0];  // 00321B23 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.eax + 0x18u);  // 00321B26 subss xmm3, [eax+0x18]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00321B2B movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00321B31 movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00321B37 movss [esp+0x2C], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00321B3D movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00321B43 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00321B49 movss [esp+0x3C], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00321B4F movss [esp+0x44], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00321B55 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00321B5B movss [esp+0x50], xmm0
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 00321B61 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[2].u[0]);  // 00321B6A movss [esp+0xB8], xmm2
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 00321B73 movss [esp+0xBC], xmm0
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 00321B7C movss [esp+0xC4], xmm0
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 00321B85 movss [esp+0xC8], xmm0
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 00321B8E movss [esp+0xCC], xmm0
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 00321B97 movss [esp+0xD4], xmm0
    W32(c.esp + 0xD8u, c.xmm[3].u[0]);  // 00321BA0 movss [esp+0xD8], xmm3
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 00321BA9 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 00321BB2 movss [esp+0xE0], xmm0
    if (ua == 0) {  // 00321BBB jnz 0x00321CE4
        c.eax = R32(c.esp + 0x30u);  // 00321BC1 mov eax, [esp+0x30]
        c.ecx = R32(c.esp + 0x34u);  // 00321BC5 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x38u);  // 00321BC9 mov edx, [esp+0x38]
        W32(c.esp + 0x24u, c.eax);  // 00321BCD mov [esp+0x24], eax
        c.eax = R32(c.esp + 0xC0u);  // 00321BD1 mov eax, [esp+0xC0]
        W32(c.esp + 0x28u, c.ecx);  // 00321BD8 mov [esp+0x28], ecx
        c.ecx = R32(c.esp + 0xC4u);  // 00321BDC mov ecx, [esp+0xC4]
        W32(c.esp + 0x2Cu, c.edx);  // 00321BE3 mov [esp+0x2C], edx
        c.edx = R32(c.esp + 0xC8u);  // 00321BE7 mov edx, [esp+0xC8]
        W32(c.esp + 0xB4u, c.eax);  // 00321BEE mov [esp+0xB4], eax
        c.eax = R32(c.esp + 0x3Cu);  // 00321BF5 mov eax, [esp+0x3C]
        W32(c.esp + 0xB8u, c.ecx);  // 00321BF9 mov [esp+0xB8], ecx
        c.ecx = R32(c.esp + 0x40u);  // 00321C00 mov ecx, [esp+0x40]
        W32(c.esp + 0xBCu, c.edx);  // 00321C04 mov [esp+0xBC], edx
        c.edx = R32(c.esp + 0x44u);  // 00321C0B mov edx, [esp+0x44]
        W32(c.esp + 0x30u, c.eax);  // 00321C0F mov [esp+0x30], eax
        c.eax = R32(c.esp + 0xCCu);  // 00321C13 mov eax, [esp+0xCC]
        W32(c.esp + 0x34u, c.ecx);  // 00321C1A mov [esp+0x34], ecx
        c.ecx = R32(c.esp + 0xD0u);  // 00321C1E mov ecx, [esp+0xD0]
        W32(c.esp + 0x38u, c.edx);  // 00321C25 mov [esp+0x38], edx
        c.edx = R32(c.esp + 0xD4u);  // 00321C29 mov edx, [esp+0xD4]
        W32(c.esp + 0xC0u, c.eax);  // 00321C30 mov [esp+0xC0], eax
        c.eax = R32(c.esp + 0x48u);  // 00321C37 mov eax, [esp+0x48]
        W32(c.esp + 0xC4u, c.ecx);  // 00321C3B mov [esp+0xC4], ecx
        c.ecx = R32(c.esp + 0x4Cu);  // 00321C42 mov ecx, [esp+0x4C]
        W32(c.esp + 0xC8u, c.edx);  // 00321C46 mov [esp+0xC8], edx
        c.edx = R32(c.esp + 0x50u);  // 00321C4D mov edx, [esp+0x50]
        W32(c.esp + 0x3Cu, c.eax);  // 00321C51 mov [esp+0x3C], eax
        c.eax = R32(c.esp + 0xD8u);  // 00321C55 mov eax, [esp+0xD8]
        W32(c.esp + 0x40u, c.ecx);  // 00321C5C mov [esp+0x40], ecx
        c.ecx = R32(c.esp + 0xDCu);  // 00321C60 mov ecx, [esp+0xDC]
        W32(c.esp + 0x44u, c.edx);  // 00321C67 mov [esp+0x44], edx
        c.edx = R32(c.esp + 0xE0u);  // 00321C6B mov edx, [esp+0xE0]
        W32(c.esp + 0xCCu, c.eax);  // 00321C72 mov [esp+0xCC], eax
        W32(c.esp + 0xD0u, c.ecx);  // 00321C79 mov [esp+0xD0], ecx
        W32(c.esp + 0xD4u, c.edx);  // 00321C80 mov [esp+0xD4], edx
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00321C87 movss [esp+0x08], xmm0
        c.eax = R32(c.esp + 0x8u);  // 00321C8D mov eax, [esp+0x08]
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00321C91 movss [esp+0x0C], xmm1
        c.ecx = R32(c.esp + 0xCu);  // 00321C97 mov ecx, [esp+0x0C]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00321C9B movss [esp+0x10], xmm0
        c.edx = R32(c.esp + 0x10u);  // 00321CA1 mov edx, [esp+0x10]
        W32(c.esp + 0x48u, c.eax);  // 00321CA5 mov [esp+0x48], eax
        W32(c.esp + 0x4Cu, c.ecx);  // 00321CA9 mov [esp+0x4C], ecx
        W32(c.esp + 0x50u, c.edx);  // 00321CAD mov [esp+0x50], edx
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00321CB1 movss [esp+0x08], xmm0
        c.eax = R32(c.esp + 0x8u);  // 00321CB7 mov eax, [esp+0x08]
        W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 00321CBB movss [esp+0x0C], xmm2
        c.ecx = R32(c.esp + 0xCu);  // 00321CC1 mov ecx, [esp+0x0C]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00321CC5 movss [esp+0x10], xmm0
        c.edx = R32(c.esp + 0x10u);  // 00321CCB mov edx, [esp+0x10]
        W32(c.esp + 0xD8u, c.eax);  // 00321CCF mov [esp+0xD8], eax
        W32(c.esp + 0xDCu, c.ecx);  // 00321CD6 mov [esp+0xDC], ecx
        W32(c.esp + 0xE0u, c.edx);  // 00321CDD mov [esp+0xE0], edx
    }
    LoadSS(c, 1, R32(0x922EB8u));  // 00321CE4 movss xmm1, dword ptr [0x00922EB8]
    c.eax = R32(c.esi + 0x28u);  // 00321CEC mov eax, [esi+0x28]
    c.ebx = 0u;  // 00321CEF xor ebx, ebx
    ua = c.eax;
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00321CF3 movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 00321CF9 movss [esp+0x58], xmm1
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 00321CFF movss [esp+0x5C], xmm1
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 00321D05 movss [esp+0x60], xmm1
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 00321D0B movss [esp+0x64], xmm1
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 00321D11 movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 00321D17 movss [esp+0x6C], xmm1
    W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 00321D1D movss [esp+0x70], xmm1
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 00321D23 movss [esp+0x74], xmm1
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 00321D29 movss [esp+0x78], xmm1
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 00321D2F movss [esp+0x7C], xmm1
    W32(c.esp + 0x80u, c.xmm[1].u[0]);  // 00321D35 movss [esp+0x80], xmm1
    W32(c.esp + 0x84u, c.xmm[1].u[0]);  // 00321D3E movss [esp+0x84], xmm1
    W32(c.esp + 0x88u, c.xmm[1].u[0]);  // 00321D47 movss [esp+0x88], xmm1
    W32(c.esp + 0x8Cu, c.xmm[1].u[0]);  // 00321D50 movss [esp+0x8C], xmm1
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 00321D59 movss [esp+0x90], xmm1
    W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 00321D62 movss [esp+0x94], xmm1
    W32(c.esp + 0x98u, c.xmm[1].u[0]);  // 00321D6B movss [esp+0x98], xmm1
    W32(c.esp + 0x9Cu, c.xmm[1].u[0]);  // 00321D74 movss [esp+0x9C], xmm1
    W32(c.esp + 0xA0u, c.xmm[1].u[0]);  // 00321D7D movss [esp+0xA0], xmm1
    W32(c.esp + 0xA4u, c.xmm[1].u[0]);  // 00321D86 movss [esp+0xA4], xmm1
    W32(c.esp + 0xA8u, c.xmm[1].u[0]);  // 00321D8F movss [esp+0xA8], xmm1
    W32(c.esp + 0xACu, c.xmm[1].u[0]);  // 00321D98 movss [esp+0xAC], xmm1
    W32(c.esp + 0xB0u, c.xmm[1].u[0]);  // 00321DA1 movss [esp+0xB0], xmm1
    W32(c.esp + 0x20u, c.ebx);  // 00321DAA mov [esp+0x20], ebx
    if (int32_t(ua) == 0) goto loc_00322536;  // 00321DAE jbe 0x00322536
    Push(c, c.edi);  // 00321DB4 push edi
loc_00321DB5:
    c.eax = R32(c.esi + 0x2Cu);  // 00321DB5 mov eax, [esi+0x2C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x30u)));  // 00321DB8 mov cl, byte ptr [eax+0x30]
    ua = (c.ecx & 0xFF);
    c.eax = R32(c.eax + 0x2Cu);  // 00321DBD mov eax, [eax+0x2C]
    if (ua != 0) {  // 00321DC0 jz 0x00321DC6
        c.eax = c.eax + c.ebx;  // 00321DC2 add eax, ebx
        goto loc_00321DC8;  // 00321DC4 jmp 0x00321DC8
    }
    c.eax = c.eax - c.ebx;  // 00321DC6 sub eax, ebx
loc_00321DC8:
    c.eax = c.eax & 0x3u;  // 00321DC8 and eax, 0x03
    ua = (c.ecx & 0xFF);
    c.edx = c.eax + 0x1u;  // 00321DCD lea edx, [eax+0x01]
    if (ua == 0) {  // 00321DD0 jnz 0x00321DD5
        c.edx = c.eax + 0x3u;  // 00321DD2 lea edx, [eax+0x03]
    }
    c.edx = c.edx & 0x80000003u;  // 00321DD5 and edx, 0x80000003
    if (int32_t(c.edx) < 0) {  // 00321DDB jns 0x00321DE2
        c.edx = c.edx - 1u;  // 00321DDD dec edx
        c.edx = c.edx | 0xFFFFFFFCu;  // 00321DDE or edx, 0xFFFFFFFC
        c.edx = c.edx + 1u;  // 00321DE1 inc edx
    }
    if (c.ebx >= c.ebp) goto loc_00322518;  // 00321DE4 jnb 0x00322518
    c.ecx = R32(c.esi + 0x2Cu);  // 00321DEA mov ecx, [esi+0x2C]
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 00321DED movss xmm1, dword ptr [ecx+0x08]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00321DF2 movss [esp+0x0C], xmm1
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 00321DF8 movss xmm1, dword ptr [ecx+0x0C]
    c.ecx = R32(c.esp + 0xCu);  // 00321DFD mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00321E01 movss [esp+0x10], xmm1
    W32(c.esp + 0x58u, c.ecx);  // 00321E07 mov [esp+0x58], ecx
    c.ecx = R32(c.esp + 0x10u);  // 00321E0B mov ecx, [esp+0x10]
    LoadSS(c, 3, R32(c.esp + 0x58u));  // 00321E0F movss xmm3, dword ptr [esp+0x58]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00321E15 movss [esp+0x14], xmm0
    W32(c.esp + 0x5Cu, c.ecx);  // 00321E1B mov [esp+0x5C], ecx
    c.ecx = R32(c.esp + 0x14u);  // 00321E1F mov ecx, [esp+0x14]
    LoadSS(c, 4, R32(c.esp + 0x5Cu));  // 00321E23 movss xmm4, dword ptr [esp+0x5C]
    W32(c.esp + 0x60u, c.ecx);  // 00321E29 mov [esp+0x60], ecx
    LoadSS(c, 5, R32(c.esp + 0x60u));  // 00321E2D movss xmm5, dword ptr [esp+0x60]
    c.ecx = c.eax + c.eax * 2;  // 00321E33 lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 2u;  // 00321E36 shl ecx, 0x02
    c.eax = c.esp + c.ecx * 1 + 0x28u;  // 00321E39 lea eax, [esp+ecx*1+0x28]
    LoadSS(c, 2, R32(c.esp + c.ecx * 1 + 0xB8u));  // 00321E3D movss xmm2, dword ptr [esp+ecx*1+0xB8]
    c.xmm[1] = c.xmm[3];  // 00321E46 movaps xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax));  // 00321E49 addss xmm1, [eax]
    W32(c.esp + 0x13Cu, c.xmm[1].u[0]);  // 00321E4D movss [esp+0x13C], xmm1
    c.edi = R32(c.esp + 0x13Cu);  // 00321E56 mov edi, [esp+0x13C]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00321E5D movss xmm1, dword ptr [eax+0x04]
    W32(c.esp + 0x64u, c.edi);  // 00321E62 mov [esp+0x64], edi
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00321E66 addss xmm1, xmm4
    W32(c.esp + 0x140u, c.xmm[1].u[0]);  // 00321E6A movss [esp+0x140], xmm1
    c.edi = R32(c.esp + 0x140u);  // 00321E73 mov edi, [esp+0x140]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 00321E7A movss xmm1, dword ptr [eax+0x08]
    W32(c.esp + 0x68u, c.edi);  // 00321E7F mov [esp+0x68], edi
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00321E83 addss xmm1, xmm5
    W32(c.esp + 0x144u, c.xmm[1].u[0]);  // 00321E87 movss [esp+0x144], xmm1
    c.edi = R32(c.esp + 0x144u);  // 00321E90 mov edi, [esp+0x144]
    W32(c.esp + 0x6Cu, c.edi);  // 00321E97 mov [esp+0x6C], edi
    c.edi = R32(c.esi + 0x2Cu);  // 00321E9B mov edi, [esi+0x2C]
    LoadSS(c, 1, R32(c.edi));  // 00321E9E movss xmm1, dword ptr [edi]
    W32(c.esp + 0x130u, c.xmm[1].u[0]);  // 00321EA2 movss [esp+0x130], xmm1
    LoadSS(c, 1, R32(c.edi + 0x4u));  // 00321EAB movss xmm1, dword ptr [edi+0x04]
    c.edi = R32(c.esp + 0x130u);  // 00321EB0 mov edi, [esp+0x130]
    W32(c.esp + 0x88u, c.edi);  // 00321EB7 mov [esp+0x88], edi
    W32(c.esp + 0x134u, c.xmm[1].u[0]);  // 00321EBE movss [esp+0x134], xmm1
    c.edi = R32(c.esp + 0x134u);  // 00321EC7 mov edi, [esp+0x134]
    W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 00321ECE movss [esp+0x138], xmm0
    W32(c.esp + 0x8Cu, c.edi);  // 00321ED7 mov [esp+0x8C], edi
    c.edi = R32(c.esp + 0x138u);  // 00321EDE mov edi, [esp+0x138]
    W32(c.esp + 0x90u, c.edi);  // 00321EE5 mov [esp+0x90], edi
    c.edi = R32(c.esi + 0x2Cu);  // 00321EEC mov edi, [esi+0x2C]
    LoadSS(c, 0, R32(c.edi));  // 00321EEF movss xmm0, dword ptr [edi]
    LoadSS(c, 1, R32(c.edi + 0x4u));  // 00321EF3 movss xmm1, dword ptr [edi+0x04]
    c.ecx = c.esp + c.ecx * 1 + 0xB8u;  // 00321EF8 lea ecx, [esp+ecx*1+0xB8]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00321EFF addss xmm2, xmm0
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 00321F03 movss xmm0, dword ptr [ecx+0x04]
    W32(c.esp + 0x148u, c.xmm[2].u[0]);  // 00321F08 movss [esp+0x148], xmm2
    c.edi = R32(c.esp + 0x148u);  // 00321F11 mov edi, [esp+0x148]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00321F18 addss xmm0, xmm1
    W32(c.esp + 0x14Cu, c.xmm[0].u[0]);  // 00321F1C movss [esp+0x14C], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 00321F25 movss xmm0, dword ptr [ecx+0x08]
    W32(c.esp + 0x94u, c.edi);  // 00321F2A mov [esp+0x94], edi
    c.edi = R32(c.esp + 0x14Cu);  // 00321F31 mov edi, [esp+0x14C]
    W32(c.esp + 0x150u, c.xmm[0].u[0]);  // 00321F38 movss [esp+0x150], xmm0
    W32(c.esp + 0x98u, c.edi);  // 00321F41 mov [esp+0x98], edi
    c.edi = R32(c.esp + 0x150u);  // 00321F48 mov edi, [esp+0x150]
    c.ebp = c.ebp - 1u;  // 00321F4F dec ebp
    ua = c.ebx; ub = c.ebp;
    W32(c.esp + 0x9Cu, c.edi);  // 00321F52 mov [esp+0x9C], edi
    if (ua == ub) {  // 00321F59 jnz 0x003222DB
        LoadSS(c, 0, R32(0x83EEA0u));  // 00321F5F movss xmm0, dword ptr [0x0083EEA0]
        if (c.xmm[0].f[0] >= F(c.esp + 0x1Cu)) {  // 00321F6C jb 0x003220BB
            x87_push(c, double(F(c.esp + 0x1Cu)));  // 00321F72 fld [esp+0x1C]
            LoadSS(c, 4, R32(c.esp + 0x64u));  // 00321F76 movss xmm4, dword ptr [esp+0x64]
            { ST(c, 0) = std::tan(ST(c, 0)); x87_push(c, 1.0); c.fsw &= ~0x400; }  // 00321F7C fptan
            c.eax = c.edx + c.edx * 2;  // 00321F7E lea eax, [edx+edx*2]
            c.eax = c.eax << 2u;  // 00321F81 shl eax, 0x02
            LoadSS(c, 1, R32(c.esp + c.eax * 1 + 0x28u));  // 00321F84 movss xmm1, dword ptr [esp+eax*1+0x28]
            LoadSS(c, 2, R32(c.esp + c.eax * 1 + 0x2Cu));  // 00321F8A movss xmm2, dword ptr [esp+eax*1+0x2C]
            LoadSS(c, 3, R32(c.esp + c.eax * 1 + 0x30u));  // 00321F90 movss xmm3, dword ptr [esp+eax*1+0x30]
            c.eax = c.esp + c.eax * 1 + 0xB8u;  // 00321F96 lea eax, [esp+eax*1+0xB8]
            { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00321F9D fstp st0
            FstpF(c, c.esp + 0x18u);  // 00321F9F fstp [esp+0x18]
            LoadSS(c, 0, R32(c.esp + 0x18u));  // 00321FA3 movss xmm0, dword ptr [esp+0x18]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00321FA9 mulss xmm1, xmm0
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00321FAD mulss xmm2, xmm0
            c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00321FB1 addss xmm4, xmm1
            LoadSS(c, 1, R32(c.esp + 0x68u));  // 00321FB5 movss xmm1, dword ptr [esp+0x68]
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00321FBB mulss xmm3, xmm0
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00321FBF addss xmm1, xmm2
            LoadSS(c, 2, R32(c.eax + 0x4u));  // 00321FC3 movss xmm2, dword ptr [eax+0x04]
            W32(c.esp + 0x164u, c.xmm[1].u[0]);  // 00321FC8 movss [esp+0x164], xmm1
            LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 00321FD1 movss xmm1, dword ptr [esp+0x6C]
            c.edx = R32(c.esp + 0x164u);  // 00321FD7 mov edx, [esp+0x164]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00321FDE addss xmm1, xmm3
            LoadSS(c, 3, R32(c.eax + 0x8u));  // 00321FE2 movss xmm3, dword ptr [eax+0x08]
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00321FE7 mulss xmm2, xmm0
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00321FEB mulss xmm3, xmm0
            W32(c.esp + 0x168u, c.xmm[1].u[0]);  // 00321FEF movss [esp+0x168], xmm1
            LoadSS(c, 1, R32(c.eax));  // 00321FF8 movss xmm1, dword ptr [eax]
            c.edi = R32(c.esp + 0x168u);  // 00321FFC mov edi, [esp+0x168]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00322003 mulss xmm1, xmm0
            LoadSS(c, 0, R32(c.esp + 0x94u));  // 00322007 movss xmm0, dword ptr [esp+0x94]
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00322010 addss xmm0, xmm1
            W32(c.esp + 0x178u, c.xmm[0].u[0]);  // 00322014 movss [esp+0x178], xmm0
            LoadSS(c, 0, R32(c.esp + 0x98u));  // 0032201D movss xmm0, dword ptr [esp+0x98]
            c.eax = R32(c.esp + 0x178u);  // 00322026 mov eax, [esp+0x178]
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0032202D addss xmm0, xmm2
            W32(c.esp + 0x17Cu, c.xmm[0].u[0]);  // 00322031 movss [esp+0x17C], xmm0
            LoadSS(c, 0, R32(c.esp + 0x9Cu));  // 0032203A movss xmm0, dword ptr [esp+0x9C]
            W32(c.esp + 0x160u, c.xmm[4].u[0]);  // 00322043 movss [esp+0x160], xmm4
            c.ecx = R32(c.esp + 0x160u);  // 0032204C mov ecx, [esp+0x160]
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00322053 addss xmm0, xmm3
            W32(c.esp + 0x7Cu, c.ecx);  // 00322057 mov [esp+0x7C], ecx
            W32(c.esp + 0x80u, c.edx);  // 0032205B mov [esp+0x80], edx
            W32(c.esp + 0x70u, c.ecx);  // 00322062 mov [esp+0x70], ecx
            c.ecx = R32(c.esp + 0x17Cu);  // 00322066 mov ecx, [esp+0x17C]
            W32(c.esp + 0x74u, c.edx);  // 0032206D mov [esp+0x74], edx
            W32(c.esp + 0x180u, c.xmm[0].u[0]);  // 00322071 movss [esp+0x180], xmm0
            c.edx = R32(c.esp + 0x180u);  // 0032207A mov edx, [esp+0x180]
            W32(c.esp + 0x84u, c.edi);  // 00322081 mov [esp+0x84], edi
            W32(c.esp + 0x78u, c.edi);  // 00322088 mov [esp+0x78], edi
            W32(c.esp + 0xACu, c.eax);  // 0032208C mov [esp+0xAC], eax
            W32(c.esp + 0xB0u, c.ecx);  // 00322093 mov [esp+0xB0], ecx
            W32(c.esp + 0xB4u, c.edx);  // 0032209A mov [esp+0xB4], edx
            W32(c.esp + 0xA0u, c.eax);  // 003220A1 mov [esp+0xA0], eax
            W32(c.esp + 0xA4u, c.ecx);  // 003220A8 mov [esp+0xA4], ecx
            W32(c.esp + 0xA8u, c.edx);  // 003220AF mov [esp+0xA8], edx
            goto loc_00322495;  // 003220B6 jmp 0x00322495
        }
        x87_push(c, double(F(0x83ED0Cu)));  // 003220BB fld [0x0083ED0C]
        c.edx = c.edx + c.edx * 2;  // 003220C1 lea edx, [edx+edx*2]
        { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 003220C4 fsub [esp+0x1C]
        c.edx = c.edx << 2u;  // 003220C8 shl edx, 0x02
        LoadSS(c, 0, R32(c.esp + c.edx * 1 + 0x28u));  // 003220CB movss xmm0, dword ptr [esp+edx*1+0x28]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax));  // 003220D1 addss xmm0, [eax]
        { ST(c, 0) = std::tan(ST(c, 0)); x87_push(c, 1.0); c.fsw &= ~0x400; }  // 003220D5 fptan
        LoadSS(c, 1, R32(c.esp + c.edx * 1 + 0x2Cu));  // 003220D7 movss xmm1, dword ptr [esp+edx*1+0x2C]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 003220DD addss xmm1, [eax+0x04]
        LoadSS(c, 2, R32(c.esp + c.edx * 1 + 0x30u));  // 003220E2 movss xmm2, dword ptr [esp+edx*1+0x30]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + 0x8u));  // 003220E8 addss xmm2, [eax+0x08]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 003220ED addss xmm1, xmm4
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 003220F1 addss xmm0, xmm3
        LoadSS(c, 3, R32(c.eax + 0x8u));  // 003220F5 movss xmm3, dword ptr [eax+0x08]
        W32(c.esp + 0xECu, c.xmm[1].u[0]);  // 003220FA movss [esp+0xEC], xmm1
        LoadSS(c, 1, R32(c.eax));  // 00322103 movss xmm1, dword ptr [eax]
        W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 00322107 movss [esp+0xE8], xmm0
        c.edi = R32(c.esp + 0xE8u);  // 00322110 mov edi, [esp+0xE8]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 00322117 addss xmm2, xmm5
        W32(c.esp + 0xF0u, c.xmm[2].u[0]);  // 0032211B movss [esp+0xF0], xmm2
        LoadSS(c, 2, R32(c.eax + 0x4u));  // 00322124 movss xmm2, dword ptr [eax+0x04]
        W32(c.esp + 0x7Cu, c.edi);  // 00322129 mov [esp+0x7C], edi
        c.edi = R32(c.esp + 0xECu);  // 0032212D mov edi, [esp+0xEC]
        LoadSS(c, 4, R32(c.esp + 0x7Cu));  // 00322134 movss xmm4, dword ptr [esp+0x7C]
        W32(c.esp + 0x80u, c.edi);  // 0032213A mov [esp+0x80], edi
        c.edi = R32(c.esp + 0xF0u);  // 00322141 mov edi, [esp+0xF0]
        W32(c.esp + 0x84u, c.edi);  // 00322148 mov [esp+0x84], edi
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0032214F fstp st0
        { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00322151 fsubr [0x0083EB20]
        FstpF(c, c.esp + 0x18u);  // 00322157 fstp [esp+0x18]
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 0032215B movss xmm0, dword ptr [esp+0x18]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00322161 mulss xmm1, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 00322165 subss xmm4, xmm1
        LoadSS(c, 1, R32(c.esp + 0x80u));  // 00322169 movss xmm1, dword ptr [esp+0x80]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00322172 mulss xmm2, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00322176 subss xmm1, xmm2
        LoadSS(c, 2, R32(c.ecx + 0x4u));  // 0032217A movss xmm2, dword ptr [ecx+0x04]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + c.edx * 1 + 0xBCu));  // 0032217F addss xmm2, [esp+edx*1+0xBC]
        W32(c.esp + 0x110u, c.xmm[1].u[0]);  // 00322188 movss [esp+0x110], xmm1
        LoadSS(c, 1, R32(c.esp + 0x84u));  // 00322191 movss xmm1, dword ptr [esp+0x84]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0032219A mulss xmm3, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 0032219E subss xmm1, xmm3
        LoadSS(c, 3, R32(c.ecx + 0x8u));  // 003221A2 movss xmm3, dword ptr [ecx+0x08]
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.esp + c.edx * 1 + 0xC0u));  // 003221A7 addss xmm3, [esp+edx*1+0xC0]
        W32(c.esp + 0x10Cu, c.xmm[4].u[0]);  // 003221B0 movss [esp+0x10C], xmm4
        c.eax = R32(c.esp + 0x10Cu);  // 003221B9 mov eax, [esp+0x10C]
        W32(c.esp + 0x70u, c.eax);  // 003221C0 mov [esp+0x70], eax
        c.eax = R32(c.esp + 0x110u);  // 003221C4 mov eax, [esp+0x110]
        W32(c.esp + 0x114u, c.xmm[1].u[0]);  // 003221CB movss [esp+0x114], xmm1
        LoadSS(c, 1, R32(c.esp + c.edx * 1 + 0xB8u));  // 003221D4 movss xmm1, dword ptr [esp+edx*1+0xB8]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ecx));  // 003221DD addss xmm1, [ecx]
        W32(c.esp + 0x74u, c.eax);  // 003221E1 mov [esp+0x74], eax
        c.eax = R32(c.esp + 0x114u);  // 003221E5 mov eax, [esp+0x114]
        W32(c.esp + 0x78u, c.eax);  // 003221EC mov [esp+0x78], eax
        c.eax = R32(c.esi + 0x2Cu);  // 003221F0 mov eax, [esi+0x2C]
        LoadSS(c, 4, R32(c.eax));  // 003221F3 movss xmm4, dword ptr [eax]
        LoadSS(c, 5, R32(c.eax + 0x4u));  // 003221F7 movss xmm5, dword ptr [eax+0x04]
        c.eax = c.esp + c.edx * 1 + 0xB8u;  // 003221FC lea eax, [esp+edx*1+0xB8]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00322203 addss xmm1, xmm4
        W32(c.esp + 0x16Cu, c.xmm[1].u[0]);  // 00322207 movss [esp+0x16C], xmm1
        c.edx = R32(c.esp + 0x16Cu);  // 00322210 mov edx, [esp+0x16C]
        LoadSS(c, 1, R32(c.ecx));  // 00322217 movss xmm1, dword ptr [ecx]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0032221B addss xmm2, xmm5
        W32(c.esp + 0x170u, c.xmm[2].u[0]);  // 0032221F movss [esp+0x170], xmm2
        LoadSS(c, 2, R32(c.ecx + 0x4u));  // 00322228 movss xmm2, dword ptr [ecx+0x04]
        c.eax = R32(c.esp + 0x170u);  // 0032222D mov eax, [esp+0x170]
        W32(c.esp + 0x174u, c.xmm[3].u[0]);  // 00322234 movss [esp+0x174], xmm3
        LoadSS(c, 3, R32(c.ecx + 0x8u));  // 0032223D movss xmm3, dword ptr [ecx+0x08]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00322242 mulss xmm1, xmm0
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00322246 mulss xmm2, xmm0
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0032224A mulss xmm3, xmm0
        W32(c.esp + 0xACu, c.edx);  // 0032224E mov [esp+0xAC], edx
        LoadSS(c, 0, R32(c.esp + 0xACu));  // 00322255 movss xmm0, dword ptr [esp+0xAC]
        c.edx = R32(c.esp + 0x174u);  // 0032225E mov edx, [esp+0x174]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00322265 subss xmm0, xmm1
        W32(c.esp + 0xB0u, c.eax);  // 00322269 mov [esp+0xB0], eax
        W32(c.esp + 0x124u, c.xmm[0].u[0]);  // 00322270 movss [esp+0x124], xmm0
        LoadSS(c, 0, R32(c.esp + 0xB0u));  // 00322279 movss xmm0, dword ptr [esp+0xB0]
        W32(c.esp + 0xB4u, c.edx);  // 00322282 mov [esp+0xB4], edx
        c.eax = R32(c.esp + 0x124u);  // 00322289 mov eax, [esp+0x124]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00322290 subss xmm0, xmm2
        W32(c.esp + 0x128u, c.xmm[0].u[0]);  // 00322294 movss [esp+0x128], xmm0
        LoadSS(c, 0, R32(c.esp + 0xB4u));  // 0032229D movss xmm0, dword ptr [esp+0xB4]
        c.ecx = R32(c.esp + 0x128u);  // 003222A6 mov ecx, [esp+0x128]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 003222AD subss xmm0, xmm3
        W32(c.esp + 0x12Cu, c.xmm[0].u[0]);  // 003222B1 movss [esp+0x12C], xmm0
        c.edx = R32(c.esp + 0x12Cu);  // 003222BA mov edx, [esp+0x12C]
        W32(c.esp + 0xA0u, c.eax);  // 003222C1 mov [esp+0xA0], eax
        W32(c.esp + 0xA4u, c.ecx);  // 003222C8 mov [esp+0xA4], ecx
        W32(c.esp + 0xA8u, c.edx);  // 003222CF mov [esp+0xA8], edx
        goto loc_00322495;  // 003222D6 jmp 0x00322495
    }
    LoadSS(c, 0, R32(c.eax));  // 003222DB movss xmm0, dword ptr [eax]
    c.edx = c.edx + c.edx * 2;  // 003222DF lea edx, [edx+edx*2]
    c.edx = c.edx << 2u;  // 003222E2 shl edx, 0x02
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + c.edx * 1 + 0x28u));  // 003222E5 addss xmm0, [esp+edx*1+0x28]
    LoadSS(c, 1, R32(c.esp + c.edx * 1 + 0x2Cu));  // 003222EB movss xmm1, dword ptr [esp+edx*1+0x2C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 003222F1 addss xmm1, [eax+0x04]
    LoadSS(c, 2, R32(c.esp + c.edx * 1 + 0x30u));  // 003222F6 movss xmm2, dword ptr [esp+edx*1+0x30]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + 0x8u));  // 003222FC addss xmm2, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00322301 addss xmm0, xmm3
    W32(c.esp + 0x154u, c.xmm[0].u[0]);  // 00322305 movss [esp+0x154], xmm0
    c.eax = R32(c.esp + 0x154u);  // 0032230E mov eax, [esp+0x154]
    LoadSS(c, 0, R32(c.esp + c.edx * 1 + 0x28u));  // 00322315 movss xmm0, dword ptr [esp+edx*1+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0032231B addss xmm0, xmm3
    W32(c.esp + 0x7Cu, c.eax);  // 0032231F mov [esp+0x7C], eax
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00322323 addss xmm1, xmm4
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 00322327 movss [esp+0xF4], xmm0
    LoadSS(c, 0, R32(c.esp + c.edx * 1 + 0x2Cu));  // 00322330 movss xmm0, dword ptr [esp+edx*1+0x2C]
    W32(c.esp + 0x158u, c.xmm[1].u[0]);  // 00322336 movss [esp+0x158], xmm1
    c.eax = R32(c.esp + 0x158u);  // 0032233F mov eax, [esp+0x158]
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 00322346 movss xmm1, dword ptr [ecx+0x04]
    W32(c.esp + 0x80u, c.eax);  // 0032234B mov [esp+0x80], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00322352 addss xmm0, xmm4
    W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 00322356 movss [esp+0xF8], xmm0
    LoadSS(c, 0, R32(c.esp + c.edx * 1 + 0x30u));  // 0032235F movss xmm0, dword ptr [esp+edx*1+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + c.edx * 1 + 0xBCu));  // 00322365 addss xmm1, [esp+edx*1+0xBC]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0032236E addss xmm2, xmm5
    W32(c.esp + 0x15Cu, c.xmm[2].u[0]);  // 00322372 movss [esp+0x15C], xmm2
    c.eax = R32(c.esp + 0x15Cu);  // 0032237B mov eax, [esp+0x15C]
    LoadSS(c, 2, R32(c.ecx + 0x8u));  // 00322382 movss xmm2, dword ptr [ecx+0x08]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + c.edx * 1 + 0xC0u));  // 00322387 addss xmm2, [esp+edx*1+0xC0]
    W32(c.esp + 0x84u, c.eax);  // 00322390 mov [esp+0x84], eax
    c.eax = R32(c.esp + 0xF4u);  // 00322397 mov eax, [esp+0xF4]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 0032239E addss xmm0, xmm5
    W32(c.esp + 0xFCu, c.xmm[0].u[0]);  // 003223A2 movss [esp+0xFC], xmm0
    LoadSS(c, 0, R32(c.esp + c.edx * 1 + 0xB8u));  // 003223AB movss xmm0, dword ptr [esp+edx*1+0xB8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx));  // 003223B4 addss xmm0, [ecx]
    W32(c.esp + 0x70u, c.eax);  // 003223B8 mov [esp+0x70], eax
    c.eax = R32(c.esp + 0xF8u);  // 003223BC mov eax, [esp+0xF8]
    W32(c.esp + 0x74u, c.eax);  // 003223C3 mov [esp+0x74], eax
    c.eax = R32(c.esp + 0xFCu);  // 003223C7 mov eax, [esp+0xFC]
    W32(c.esp + 0x78u, c.eax);  // 003223CE mov [esp+0x78], eax
    c.eax = R32(c.esi + 0x2Cu);  // 003223D2 mov eax, [esi+0x2C]
    LoadSS(c, 3, R32(c.eax));  // 003223D5 movss xmm3, dword ptr [eax]
    LoadSS(c, 4, R32(c.eax + 0x4u));  // 003223D9 movss xmm4, dword ptr [eax+0x04]
    c.eax = c.esp + c.edx * 1 + 0xB8u;  // 003223DE lea eax, [esp+edx*1+0xB8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 003223E5 addss xmm0, xmm3
    W32(c.esp + 0x100u, c.xmm[0].u[0]);  // 003223E9 movss [esp+0x100], xmm0
    c.ecx = R32(c.esp + 0x100u);  // 003223F2 mov ecx, [esp+0x100]
    W32(c.esp + 0xACu, c.ecx);  // 003223F9 mov [esp+0xAC], ecx
    W32(c.esp + 0x108u, c.xmm[2].u[0]);  // 00322400 movss [esp+0x108], xmm2
    c.ecx = R32(c.esp + 0x108u);  // 00322409 mov ecx, [esp+0x108]
    W32(c.esp + 0xB4u, c.ecx);  // 00322410 mov [esp+0xB4], ecx
    c.ecx = R32(c.esi + 0x2Cu);  // 00322417 mov ecx, [esi+0x2C]
    LoadSS(c, 0, R32(c.ecx));  // 0032241A movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax));  // 0032241E addss xmm0, [eax]
    W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 00322422 movss [esp+0x118], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0032242B movss xmm0, dword ptr [eax+0x04]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00322430 addss xmm1, xmm4
    W32(c.esp + 0x104u, c.xmm[1].u[0]);  // 00322434 movss [esp+0x104], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 0032243D movss xmm1, dword ptr [ecx+0x04]
    c.edx = R32(c.esp + 0x104u);  // 00322442 mov edx, [esp+0x104]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00322449 addss xmm0, xmm1
    W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 0032244D movss [esp+0x11C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00322456 movss xmm0, dword ptr [eax+0x08]
    c.eax = R32(c.esp + 0x11Cu);  // 0032245B mov eax, [esp+0x11C]
    W32(c.esp + 0xB0u, c.edx);  // 00322462 mov [esp+0xB0], edx
    c.edx = R32(c.esp + 0x118u);  // 00322469 mov edx, [esp+0x118]
    W32(c.esp + 0x120u, c.xmm[0].u[0]);  // 00322470 movss [esp+0x120], xmm0
    c.ecx = R32(c.esp + 0x120u);  // 00322479 mov ecx, [esp+0x120]
    W32(c.esp + 0xA0u, c.edx);  // 00322480 mov [esp+0xA0], edx
    W32(c.esp + 0xA4u, c.eax);  // 00322487 mov [esp+0xA4], eax
    W32(c.esp + 0xA8u, c.ecx);  // 0032248E mov [esp+0xA8], ecx
loc_00322495:
    c.edx = R32(c.esi + 0x20u);  // 00322495 mov edx, [esi+0x20]
    c.eax = R32(c.edx + c.ebx * 4);  // 00322498 mov eax, [edx+ebx*4]
    c.edi = 0u;  // 0032249B xor edi, edi
    c.eax = c.eax + 0x40u;  // 0032249D add eax, 0x40
    W32(c.esp + 0x18u, c.eax);  // 003224A0 mov [esp+0x18], eax
    c.ebp = c.esp + 0x58u;  // 003224A4 lea ebp, [esp+0x58]
    goto loc_003224B0;  // 003224A8 jmp 0x003224B0
loc_003224B0:
    c.eax = R32(c.ebp + 0x4u);  // 003224B0 mov eax, [ebp+0x04]
    c.ecx = R32(c.ebp);  // 003224B3 mov ecx, [ebp]
    c.edx = R32(c.esp + 0x18u);  // 003224B6 mov edx, [esp+0x18]
    Push(c, c.eax);  // 003224BA push eax
    Push(c, c.ecx);  // 003224BB push ecx
    Push(c, c.edi);  // 003224BC push edi
    Push(c, c.edx);  // 003224BD push edx
    CallAt(c, 0x0005DF60, 0x003224C3);  // 003224BE call 0x0005DF60
    c.esp = c.esp + 0x10u;  // 003224C3 add esp, 0x10
    c.edi = c.edi + 1u;  // 003224C6 inc edi
    c.ebp = c.ebp + 0xCu;  // 003224C7 add ebp, 0x0C
    if (int32_t(c.edi) < int32_t(0x4u)) goto loc_003224B0;  // 003224CD jl 0x003224B0
    c.eax = R32(c.esi + 0x20u);  // 003224CF mov eax, [esi+0x20]
    c.ebx = R32(c.eax + c.ebx * 4);  // 003224D2 mov ebx, [eax+ebx*4]
    c.edi = 0u;  // 003224D5 xor edi, edi
    c.ebx = c.ebx + 0x40u;  // 003224D7 add ebx, 0x40
    c.ebp = c.esp + 0x88u;  // 003224DA lea ebp, [esp+0x88]
loc_003224E1:
    c.ecx = R32(c.ebp + 0x4u);  // 003224E1 mov ecx, [ebp+0x04]
    c.edx = R32(c.ebp);  // 003224E4 mov edx, [ebp]
    Push(c, c.ecx);  // 003224E7 push ecx
    Push(c, c.edx);  // 003224E8 push edx
    Push(c, c.edi);  // 003224E9 push edi
    Push(c, c.ebx);  // 003224EA push ebx
    CallAt(c, 0x0005DF30, 0x003224F0);  // 003224EB call 0x0005DF30
    c.esp = c.esp + 0x10u;  // 003224F0 add esp, 0x10
    c.edi = c.edi + 1u;  // 003224F3 inc edi
    c.ebp = c.ebp + 0xCu;  // 003224F4 add ebp, 0x0C
    if (int32_t(c.edi) < int32_t(0x4u)) goto loc_003224E1;  // 003224FA jl 0x003224E1
    c.eax = R32(c.esi + 0x20u);  // 003224FC mov eax, [esi+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 003224FF mov ecx, [esp+0x24]
    c.edx = R32(c.eax + c.ecx * 4);  // 00322503 mov edx, [eax+ecx*4]
    c.xmm[0] = X86Xmm{};  // 00322506 xorps xmm0, xmm0
    c.ebp = R32(c.esp + 0x20u);  // 00322509 mov ebp, [esp+0x20]
    W8(c.edx + 0xA4u, uint8_t(0x1u));  // 0032250D mov byte ptr [edx+0xA4], 0x01
    c.ebx = c.ecx;  // 00322514 mov ebx, ecx
    goto loc_00322525;  // 00322516 jmp 0x00322525
loc_00322518:
    c.eax = R32(c.esi + 0x20u);  // 00322518 mov eax, [esi+0x20]
    c.ecx = R32(c.eax + c.ebx * 4);  // 0032251B mov ecx, [eax+ebx*4]
    W8(c.ecx + 0xA4u, uint8_t(0x0u));  // 0032251E mov byte ptr [ecx+0xA4], 0x00
loc_00322525:
    c.eax = R32(c.esi + 0x28u);  // 00322525 mov eax, [esi+0x28]
    c.ebx = c.ebx + 1u;  // 00322528 inc ebx
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x24u, c.ebx);  // 0032252B mov [esp+0x24], ebx
    if (ua < ub) goto loc_00321DB5;  // 0032252F jb 0x00321DB5
    c.edi = Pop(c);  // 00322535 pop edi
loc_00322536:
    c.ebp = Pop(c);  // 00322536 pop ebp
    c.ebx = Pop(c);  // 00322537 pop ebx
    c.esp = c.esp + 0x178u;  // 00322538 add esp, 0x178
    return Ret(c);  // 0032253E ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00321A40) { decomp::FE_DrawRadialGauge(ctx); }
