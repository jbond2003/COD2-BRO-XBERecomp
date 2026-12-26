// anim/nal: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// Func_0007BC80 (0007BC80): not in the symbol list
void Func_0007BC80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    goto loc_0008AF60;  // 0007BC80 jmp 0x0008AF60
loc_0008AF60:
    Push(c, c.ebp);  // 0008AF60 push ebp
    c.ebp = c.esp;  // 0008AF61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0008AF63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2B4u;  // 0008AF66 sub esp, 0x2B4
    c.eax = R32(c.ebp + 0x18u);  // 0008AF6C mov eax, [ebp+0x18]
    Push(c, c.ebx);  // 0008AF6F push ebx
    c.ebx = c.ecx;  // 0008AF70 mov ebx, ecx
    c.ecx = R32(c.ebx + 0x64u);  // 0008AF72 mov ecx, [ebx+0x64]
    c.eax = c.eax + c.eax * 4;  // 0008AF75 lea eax, [eax+eax*4]
    c.eax = c.eax << 2u;  // 0008AF78 shl eax, 0x02
    c.ecx = R32(c.eax + c.ecx * 1);  // 0008AF7B mov ecx, [eax+ecx*1]
    c.ecx = c.ecx << 6u;  // 0008AF7E shl ecx, 0x06
    Push(c, c.esi);  // 0008AF81 push esi
    c.esi = R32(c.ebp + 0xCu);  // 0008AF82 mov esi, [ebp+0x0C]
    c.edx = c.ecx;  // 0008AF85 mov edx, ecx
    Push(c, c.edi);  // 0008AF87 push edi
    c.edi = R32(c.ebp + 0x10u);  // 0008AF88 mov edi, [ebp+0x10]
    c.ecx = c.ecx >> 2u;  // 0008AF8B shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 0008AF8E rep movsd
    c.ecx = c.edx;  // 0008AF90 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 0008AF92 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0008AF95 rep movsb
    c.esi = R32(c.ebp + 0x8u);  // 0008AF97 mov esi, [ebp+0x08]
    W32(c.esp + 0x24u, c.eax);  // 0008AF9A mov [esp+0x24], eax
    c.eax = R32(c.ebp + 0x14u);  // 0008AF9E mov eax, [ebp+0x14]
    Push(c, c.eax);  // 0008AFA1 push eax
    c.ecx = c.esi;  // 0008AFA2 mov ecx, esi
    W32(c.esp + 0x24u, c.ebx);  // 0008AFA4 mov [esp+0x24], ebx
    CallAt(c, 0x00086E50, 0x0008AFAD);  // 0008AFA8 call 0x00086E50
    c.ecx = R32(c.esp + 0x20u);  // 0008AFAD mov ecx, [esp+0x20]
    c.edx = R32(c.ecx + 0x64u);  // 0008AFB1 mov edx, [ecx+0x64]
    c.eax = R32(c.esp + 0x24u);  // 0008AFB4 mov eax, [esp+0x24]
    c.ebx = R32(c.ebx + 0x6Cu);  // 0008AFB8 mov ebx, [ebx+0x6C]
    c.edi = R32(c.eax + c.edx * 1 + 0x8u);  // 0008AFBB mov edi, [eax+edx*1+0x08]
    c.esi = R32(c.esi + 0x8u);  // 0008AFBF mov esi, [esi+0x08]
    c.edi = c.edi + c.ebx;  // 0008AFC2 add edi, ebx
    ua = c.ebx; ub = c.edi;
    W32(c.esp + 0x20u, c.edi);  // 0008AFC6 mov [esp+0x20], edi
    W32(c.esp + 0x18u, c.esi);  // 0008AFCA mov [esp+0x18], esi
    if (ua >= ub) goto loc_0008B448;  // 0008AFCE jnb 0x0008B448
loc_0008AFD4:
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0008AFD4 mov al, byte ptr [ebx]
    c.eax = (c.eax & 0xFF);  // 0008AFD6 movzx eax, al
    c.eax = c.eax + 0xFFFFFFFAu;  // 0008AFD9 add eax, 0xFFFFFFFA
    c.ebx = c.ebx + 1u;  // 0008AFDC inc ebx
    if (c.eax > 0x8u) goto loc_0008B440;  // 0008AFE0 jnbe 0x0008B440
    switch (R32(c.eax * 4 + 0x8B454u)) {  // 0008AFE6 jmp [eax*4+0x8B454]
    case 0x8B02Cu: goto loc_0008B02C;
    case 0x8AFEDu: goto loc_0008AFED;
    case 0x8B07Cu: goto loc_0008B07C;
    case 0x8B0F8u: goto loc_0008B0F8;
    case 0x8B440u: goto loc_0008B440;
    case 0x8B130u: goto loc_0008B130;
    case 0x8B3F4u: goto loc_0008B3F4;
    case 0x8B434u: goto loc_0008B434;
    default: return Jump(c, R32(c.eax * 4 + 0x8B454u));
    }
loc_0008AFED:
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0008AFED mov al, byte ptr [ebx]
    c.ecx = (c.eax & 0xFF);  // 0008AFEF movzx ecx, al
    c.eax = R32(c.ebp + 0x10u);  // 0008AFF2 mov eax, [ebp+0x10]
    c.ecx = c.ecx << 6u;  // 0008AFF5 shl ecx, 0x06
    c.ecx = c.ecx + c.eax;  // 0008AFF8 add ecx, eax
    Push(c, c.ecx);  // 0008AFFA push ecx
    c.edx = c.esp + 0xE4u;  // 0008AFFB lea edx, [esp+0xE4]
    Push(c, c.edx);  // 0008B002 push edx
    c.ebx = c.ebx + 1u;  // 0008B003 inc ebx
    CallAt(c, 0x000262A0, 0x0008B009);  // 0008B004 call 0x000262A0
    c.edx = R32(c.eax);  // 0008B009 mov edx, [eax]
    c.ecx = c.esi;  // 0008B00B mov ecx, esi
    W32(c.ecx, c.edx);  // 0008B00D mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0008B00F mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0008B012 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 0008B015 mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0008B018 mov [ecx+0x08], edx
    c.eax = R32(c.eax + 0xCu);  // 0008B01B mov eax, [eax+0x0C]
    c.esp = c.esp + 0x8u;  // 0008B01E add esp, 0x08
    W32(c.ecx + 0xCu, c.eax);  // 0008B021 mov [ecx+0x0C], eax
    c.esi = c.esi + 0x10u;  // 0008B024 add esi, 0x10
    goto loc_0008B43C;  // 0008B027 jmp 0x0008B43C
loc_0008B02C:
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0008B02C mov al, byte ptr [ebx]
    c.edx = R32(c.ebp + 0x10u);  // 0008B02E mov edx, [ebp+0x10]
    c.ecx = (c.eax & 0xFF);  // 0008B031 movzx ecx, al
    c.ecx = c.ecx << 6u;  // 0008B034 shl ecx, 0x06
    LoadSS(c, 0, R32(c.ecx + c.edx * 1 + 0x30u));  // 0008B037 movss xmm0, dword ptr [ecx+edx*1+0x30]
    c.eax = c.ecx + c.edx * 1 + 0x30u;  // 0008B03D lea eax, [ecx+edx*1+0x30]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0008B041 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0008B047 movss xmm0, dword ptr [eax+0x04]
    c.ecx = R32(c.esp + 0x44u);  // 0008B04C mov ecx, [esp+0x44]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0008B050 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0008B056 movss xmm0, dword ptr [eax+0x08]
    c.edx = R32(c.esp + 0x48u);  // 0008B05B mov edx, [esp+0x48]
    c.eax = c.esi;  // 0008B05F mov eax, esi
    W32(c.eax, c.ecx);  // 0008B061 mov [eax], ecx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0008B063 movss [esp+0x4C], xmm0
    c.ecx = R32(c.esp + 0x4Cu);  // 0008B069 mov ecx, [esp+0x4C]
    W32(c.eax + 0x4u, c.edx);  // 0008B06D mov [eax+0x04], edx
    c.ebx = c.ebx + 1u;  // 0008B070 inc ebx
    W32(c.eax + 0x8u, c.ecx);  // 0008B071 mov [eax+0x08], ecx
    c.esi = c.esi + 0xCu;  // 0008B074 add esi, 0x0C
    goto loc_0008B43C;  // 0008B077 jmp 0x0008B43C
loc_0008B07C:
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0008B07C mov al, byte ptr [ebx]
    c.edx = (c.eax & 0xFF);  // 0008B07E movzx edx, al
    c.eax = R32(c.ebp + 0x10u);  // 0008B081 mov eax, [ebp+0x10]
    c.edx = c.edx << 6u;  // 0008B084 shl edx, 0x06
    c.edi = c.edx + c.eax * 1;  // 0008B087 lea edi, [edx+eax*1]
    c.ecx = c.esp + 0xF0u;  // 0008B08A lea ecx, [esp+0xF0]
    Push(c, c.edi);  // 0008B091 push edi
    Push(c, c.ecx);  // 0008B092 push ecx
    c.ebx = c.ebx + 1u;  // 0008B093 inc ebx
    CallAt(c, 0x000262A0, 0x0008B099);  // 0008B094 call 0x000262A0
    c.ecx = R32(c.eax);  // 0008B099 mov ecx, [eax]
    c.edx = c.esi;  // 0008B09B mov edx, esi
    W32(c.edx, c.ecx);  // 0008B09D mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0008B09F mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 0008B0A2 mov [edx+0x04], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0008B0A5 mov ecx, [eax+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0008B0A8 mov [edx+0x08], ecx
    c.eax = R32(c.eax + 0xCu);  // 0008B0AB mov eax, [eax+0x0C]
    W32(c.edx + 0xCu, c.eax);  // 0008B0AE mov [edx+0x0C], eax
    LoadSS(c, 0, R32(c.edi + 0x30u));  // 0008B0B1 movss xmm0, dword ptr [edi+0x30]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0008B0B6 movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(c.edi + 0x34u));  // 0008B0BC movss xmm0, dword ptr [edi+0x34]
    c.edx = R32(c.esp + 0x68u);  // 0008B0C1 mov edx, [esp+0x68]
    c.ecx = c.esi + 0x10u;  // 0008B0C5 lea ecx, [esi+0x10]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0008B0C8 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(c.edi + 0x38u));  // 0008B0CE movss xmm0, dword ptr [edi+0x38]
    c.eax = R32(c.esp + 0x6Cu);  // 0008B0D3 mov eax, [esp+0x6C]
    c.edi = R32(c.esp + 0x28u);  // 0008B0D7 mov edi, [esp+0x28]
    W32(c.ecx, c.edx);  // 0008B0DB mov [ecx], edx
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0008B0DD movss [esp+0x70], xmm0
    c.edx = R32(c.esp + 0x70u);  // 0008B0E3 mov edx, [esp+0x70]
    W32(c.ecx + 0x4u, c.eax);  // 0008B0E7 mov [ecx+0x04], eax
    c.esp = c.esp + 0x8u;  // 0008B0EA add esp, 0x08
    W32(c.ecx + 0x8u, c.edx);  // 0008B0ED mov [ecx+0x08], edx
    c.esi = c.esi + 0x20u;  // 0008B0F0 add esi, 0x20
    goto loc_0008B43C;  // 0008B0F3 jmp 0x0008B43C
loc_0008B0F8:
    LoadSS(c, 0, R32(0x83EB20u));  // 0008B0F8 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0008B100 movss [esp+0x38], xmm0
    c.ecx = R32(c.esp + 0x38u);  // 0008B106 mov ecx, [esp+0x38]
    c.eax = c.esi;  // 0008B10A mov eax, esi
    W32(c.eax, c.ecx);  // 0008B10C mov [eax], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0008B10E movss [esp+0x3C], xmm0
    c.edx = R32(c.esp + 0x3Cu);  // 0008B114 mov edx, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0008B118 movss [esp+0x40], xmm0
    c.ecx = R32(c.esp + 0x40u);  // 0008B11E mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 0008B122 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0008B125 mov [eax+0x08], ecx
    c.esi = c.esi + 0xCu;  // 0008B128 add esi, 0x0C
    goto loc_0008B43C;  // 0008B12B jmp 0x0008B43C
loc_0008B130:
    SetLow8(c.edx, uint32_t(R8(c.ebx)));  // 0008B130 mov dl, byte ptr [ebx]
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x1u)));  // 0008B132 mov al, byte ptr [ebx+0x01]
    c.xmm[0] = X86Xmm{};  // 0008B135 xorps xmm0, xmm0
    c.ebx = c.ebx + 1u;  // 0008B138 inc ebx
    SetLow8(c.ecx, uint32_t(R8(c.ebx + 0x1u)));  // 0008B139 mov cl, byte ptr [ebx+0x01]
    c.ebx = c.ebx + 1u;  // 0008B13C inc ebx
    c.edi = (c.eax & 0xFF);  // 0008B13D movzx edi, al
    c.eax = R32(c.ebp + 0xCu);  // 0008B140 mov eax, [ebp+0x0C]
    c.edi = c.edi << 6u;  // 0008B143 shl edi, 0x06
    LoadSS(c, 2, R32(c.edi + c.eax * 1));  // 0008B146 movss xmm2, dword ptr [edi+eax*1]
    LoadSS(c, 3, R32(c.edi + c.eax * 1 + 0x4u));  // 0008B14B movss xmm3, dword ptr [edi+eax*1+0x04]
    LoadSS(c, 4, R32(c.edi + c.eax * 1 + 0x8u));  // 0008B151 movss xmm4, dword ptr [edi+eax*1+0x08]
    c.xmm[1] = c.xmm[0];  // 0008B157 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0008B15A subss xmm1, xmm2
    c.esi = (c.ecx & 0xFF);  // 0008B15E movzx esi, cl
    c.xmm[2] = c.xmm[0];  // 0008B161 movaps xmm2, xmm0
    c.esi = c.esi << 6u;  // 0008B164 shl esi, 0x06
    LoadSS(c, 5, R32(c.esi + c.eax * 1));  // 0008B167 movss xmm5, dword ptr [esi+eax*1]
    LoadSS(c, 6, R32(c.esi + c.eax * 1 + 0x4u));  // 0008B16C movss xmm6, dword ptr [esi+eax*1+0x04]
    LoadSS(c, 7, R32(c.esi + c.eax * 1 + 0x8u));  // 0008B172 movss xmm7, dword ptr [esi+eax*1+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 0008B178 subss xmm2, xmm3
    c.xmm[3] = c.xmm[0];  // 0008B17C movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 0008B17F subss xmm3, xmm4
    c.xmm[4] = c.xmm[0];  // 0008B183 movaps xmm4, xmm0
    W32(c.esp + 0x50u, c.esi);  // 0008B186 mov [esp+0x50], esi
    c.esi = c.esi + c.eax;  // 0008B18A add esi, eax
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[5].f[0];  // 0008B18C subss xmm4, xmm5
    c.xmm[5] = c.xmm[0];  // 0008B190 movaps xmm5, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 0008B193 subss xmm0, xmm7
    c.ebx = c.ebx + 1u;  // 0008B197 inc ebx
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[6].f[0];  // 0008B198 subss xmm5, xmm6
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0008B19C movss [esp+0x5C], xmm0
    W32(c.esp + 0x58u, c.xmm[5].u[0]);  // 0008B1A2 movss [esp+0x58], xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0008B1A8 mulss xmm0, xmm3
    W8(c.esp + 0x17u, uint8_t((c.edx & 0xFF)));  // 0008B1AC mov byte ptr [esp+0x17], dl
    SetLow8(c.edx, uint32_t(R8(c.ebx)));  // 0008B1B0 mov dl, byte ptr [ebx]
    W32(c.esp + 0x54u, c.xmm[4].u[0]);  // 0008B1B2 movss [esp+0x54], xmm4
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 0008B1B8 mulss xmm5, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0008B1BC mulss xmm4, xmm1
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0008B1C0 movss [esp+0x2C], xmm1
    LoadSS(c, 1, R32(0x83EB34u));  // 0008B1C6 movss xmm1, dword ptr [0x0083EB34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 0008B1CE addss xmm0, xmm5
    c.ebx = c.ebx + 1u;  // 0008B1D2 inc ebx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0008B1D3 addss xmm0, xmm4
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W8(c.esp + 0x1Fu, uint8_t((c.edx & 0xFF)));  // 0008B1DA mov byte ptr [esp+0x1F], dl
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 0008B1DE movss [esp+0x30], xmm2
    W32(c.esp + 0x34u, c.xmm[3].u[0]);  // 0008B1E4 movss [esp+0x34], xmm3
    if (!(fa > fb)) {  // 0008B1EA jnbe 0x0008B202
        LoadSS(c, 2, R32(0x83EB20u));  // 0008B1EC movss xmm2, dword ptr [0x0083EB20]
        fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
        c.xmm[1] = c.xmm[0];  // 0008B1F7 movaps xmm1, xmm0
        W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 0008B1FA movss [esp+0x24], xmm2
        if (fa > fb) goto loc_0008B208;  // 0008B200 jnbe 0x0008B208
    }
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0008B202 movss [esp+0x24], xmm1
loc_0008B208:
    x87_push(c, double(F(c.esp + 0x24u)));  // 0008B208 fld [esp+0x24]
    CallAt(c, 0x001F0FF4, 0x0008B211);  // 0008B20C call 0x001F0FF4
    LoadSS(c, 4, R32(c.esp + 0x5Cu));  // 0008B211 movss xmm4, dword ptr [esp+0x5C]
    LoadSS(c, 2, R32(c.esp + 0x58u));  // 0008B217 movss xmm2, dword ptr [esp+0x58]
    LoadSS(c, 3, R32(c.esp + 0x30u));  // 0008B21D movss xmm3, dword ptr [esp+0x30]
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0008B223 movss xmm1, dword ptr [esp+0x34]
    LoadSS(c, 6, R32(c.esp + 0x54u));  // 0008B229 movss xmm6, dword ptr [esp+0x54]
    c.xmm[0] = c.xmm[4];  // 0008B22F movaps xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0008B232 mulss xmm0, xmm3
    c.xmm[5] = c.xmm[2];  // 0008B236 movaps xmm5, xmm2
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 0008B239 mulss xmm5, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 0008B23D subss xmm0, xmm5
    LoadSS(c, 5, R32(c.esp + 0x2Cu));  // 0008B241 movss xmm5, dword ptr [esp+0x2C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 0008B247 mulss xmm1, xmm6
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 0008B24B mulss xmm4, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 0008B24F subss xmm1, xmm4
    c.xmm[4] = c.xmm[1];  // 0008B253 movaps xmm4, xmm1
    LoadSS(c, 1, R32(c.esi + 0x18u));  // 0008B256 movss xmm1, dword ptr [esi+0x18]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 0008B25B mulss xmm3, xmm6
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0008B25F mulss xmm2, xmm5
    LoadSS(c, 5, R32(c.esi + 0x10u));  // 0008B263 movss xmm5, dword ptr [esi+0x10]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 0008B268 subss xmm2, xmm3
    LoadSS(c, 3, R32(c.esi + 0x14u));  // 0008B26C movss xmm3, dword ptr [esi+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0008B271 mulss xmm1, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0008B275 mulss xmm3, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 0008B279 mulss xmm0, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0008B27D addss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0008B281 addss xmm1, xmm0
    c.xmm[0] = X86Xmm{};  // 0008B285 xorps xmm0, xmm0
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    FstpF(c, c.esp + 0x28u);  // 0008B28B fstp [esp+0x28]
    if (fa > fb) {  // 0008B28F jbe 0x0008B29D
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x28u);  // 0008B291 subss xmm0, [esp+0x28]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0008B297 movss [esp+0x28], xmm0
    }
    c.eax = uint32_t(R8(c.esp + 0x1Fu));  // 0008B29D movzx eax, byte ptr [esp+0x1F]
    c.ecx = R32(c.ebp + 0x10u);  // 0008B2A2 mov ecx, [ebp+0x10]
    c.eax = c.eax << 6u;  // 0008B2A5 shl eax, 0x06
    c.eax = c.eax + c.ecx;  // 0008B2A8 add eax, ecx
    c.edx = c.esp + 0x280u;  // 0008B2AA lea edx, [esp+0x280]
    Push(c, c.edx);  // 0008B2B1 push edx
    c.ecx = c.esi;  // 0008B2B2 mov ecx, esi
    W32(c.esp + 0x70u, c.eax);  // 0008B2B4 mov [esp+0x70], eax
    CallAt(c, 0x00086AE0, 0x0008B2BD);  // 0008B2B8 call 0x00086AE0
    c.esi = R32(c.esp + 0x6Cu);  // 0008B2BD mov esi, [esp+0x6C]
    Push(c, c.eax);  // 0008B2C1 push eax
    c.eax = c.esp + 0x184u;  // 0008B2C2 lea eax, [esp+0x184]
    Push(c, c.eax);  // 0008B2C9 push eax
    c.ecx = c.esi;  // 0008B2CA mov ecx, esi
    CallAt(c, 0x0001C5B0, 0x0008B2D1);  // 0008B2CC call 0x0001C5B0
    c.edx = R32(c.ebp + 0xCu);  // 0008B2D1 mov edx, [ebp+0x0C]
    c.ecx = c.esp + 0x140u;  // 0008B2D4 lea ecx, [esp+0x140]
    Push(c, c.ecx);  // 0008B2DB push ecx
    c.ecx = c.edi + c.edx * 1;  // 0008B2DC lea ecx, [edi+edx*1]
    CallAt(c, 0x00086AE0, 0x0008B2E4);  // 0008B2DF call 0x00086AE0
    c.edx = R32(c.ebp + 0x10u);  // 0008B2E4 mov edx, [ebp+0x10]
    c.ecx = R32(c.esp + 0x50u);  // 0008B2E7 mov ecx, [esp+0x50]
    Push(c, c.eax);  // 0008B2EB push eax
    c.eax = c.esp + 0x1C4u;  // 0008B2EC lea eax, [esp+0x1C4]
    Push(c, c.eax);  // 0008B2F3 push eax
    c.ecx = c.ecx + c.edx;  // 0008B2F4 add ecx, edx
    CallAt(c, 0x0001C5B0, 0x0008B2FB);  // 0008B2F6 call 0x0001C5B0
    c.eax = R32(c.ebp + 0x10u);  // 0008B2FB mov eax, [ebp+0x10]
    c.ecx = c.esp + 0x240u;  // 0008B2FE lea ecx, [esp+0x240]
    Push(c, c.ecx);  // 0008B305 push ecx
    c.ecx = uint32_t(R8(c.esp + 0x1Bu));  // 0008B306 movzx ecx, byte ptr [esp+0x1B]
    c.edi = c.edi + c.eax;  // 0008B30B add edi, eax
    c.eax = R32(c.ebp + 0xCu);  // 0008B30D mov eax, [ebp+0x0C]
    c.ecx = c.ecx << 6u;  // 0008B310 shl ecx, 0x06
    c.ecx = c.ecx + c.eax;  // 0008B313 add ecx, eax
    CallAt(c, 0x00086AE0, 0x0008B31A);  // 0008B315 call 0x00086AE0
    Push(c, c.eax);  // 0008B31A push eax
    c.edx = c.esp + 0x104u;  // 0008B31B lea edx, [esp+0x104]
    Push(c, c.edx);  // 0008B322 push edx
    c.ecx = c.edi;  // 0008B323 mov ecx, edi
    CallAt(c, 0x0001C5B0, 0x0008B32A);  // 0008B325 call 0x0001C5B0
    c.eax = c.esp + 0xC0u;  // 0008B32A lea eax, [esp+0xC0]
    Push(c, c.esi);  // 0008B331 push esi
    Push(c, c.eax);  // 0008B332 push eax
    CallAt(c, 0x000262A0, 0x0008B338);  // 0008B333 call 0x000262A0
    c.ecx = c.esp + 0xD8u;  // 0008B338 lea ecx, [esp+0xD8]
    Push(c, c.edi);  // 0008B33F push edi
    Push(c, c.ecx);  // 0008B340 push ecx
    c.esi = c.eax;  // 0008B341 mov esi, eax
    CallAt(c, 0x000262A0, 0x0008B348);  // 0008B343 call 0x000262A0
    c.edx = R32(c.eax);  // 0008B348 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0008B34A mov ecx, [eax+0x04]
    c.xmm[0] = X86Xmm{};  // 0008B34D xorps xmm0, xmm0
    c.edi = R32(c.esp + 0x28u);  // 0008B350 mov edi, [esp+0x28]
    W32(c.esp + 0x80u, c.edx);  // 0008B354 mov [esp+0x80], edx
    c.edx = R32(c.eax + 0x8u);  // 0008B35B mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0008B35E mov eax, [eax+0x0C]
    W32(c.esp + 0x84u, c.ecx);  // 0008B361 mov [esp+0x84], ecx
    c.ecx = R32(c.esi);  // 0008B368 mov ecx, [esi]
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 0008B36A movss [esp+0xBC], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0008B373 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7C3268u));  // 0008B379 mulss xmm0, [0x007C3268]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F118u));  // 0008B381 mulss xmm0, [0x0083F118]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB24u));  // 0008B389 addss xmm0, [0x0083EB24]
    W32(c.esp + 0x8Cu, c.eax);  // 0008B391 mov [esp+0x8C], eax
    c.eax = R32(c.esi + 0x8u);  // 0008B398 mov eax, [esi+0x08]
    W32(c.esp + 0x88u, c.edx);  // 0008B39B mov [esp+0x88], edx
    c.edx = R32(c.esi + 0x4u);  // 0008B3A2 mov edx, [esi+0x04]
    W32(c.esp + 0x90u, c.ecx);  // 0008B3A5 mov [esp+0x90], ecx
    c.ecx = R32(c.esi + 0xCu);  // 0008B3AC mov ecx, [esi+0x0C]
    W32(c.esp + 0x98u, c.eax);  // 0008B3AF mov [esp+0x98], eax
    c.eax = R32(c.esp + 0x28u);  // 0008B3B6 mov eax, [esp+0x28]
    W32(c.esp + 0x94u, c.edx);  // 0008B3BA mov [esp+0x94], edx
    W32(c.esp + 0x9Cu, c.ecx);  // 0008B3C1 mov [esp+0x9C], ecx
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0008B3C8 cvttss2si edx, xmm0
    c.ecx = 0x14u;  // 0008B3CC mov ecx, 0x14
    c.esi = c.esp + 0x80u;  // 0008B3D1 lea esi, [esp+0x80]
    c.esp = c.esp + 0x10u;  // 0008B3D8 add esp, 0x10
    W16(c.esp + 0xB0u, uint16_t((c.edx & 0xFFFF)));  // 0008B3DB mov word ptr [esp+0xB0], dx
    x86_rep_movs(c, kernel::g_base, 4);  // 0008B3E3 rep movsd
    c.eax = c.eax + 0x50u;  // 0008B3E5 add eax, 0x50
    c.edi = R32(c.esp + 0x20u);  // 0008B3E8 mov edi, [esp+0x20]
    W32(c.esp + 0x18u, c.eax);  // 0008B3EC mov [esp+0x18], eax
    c.esi = c.eax;  // 0008B3F0 mov esi, eax
    goto loc_0008B440;  // 0008B3F2 jmp 0x0008B440
loc_0008B3F4:
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0008B3F4 mov al, byte ptr [ebx]
    SetLow8(c.ecx, uint32_t(R8(c.ebx + 0x1u)));  // 0008B3F6 mov cl, byte ptr [ebx+0x01]
    c.ebx = c.ebx + 1u;  // 0008B3F9 inc ebx
    W8(c.esp + 0x17u, uint8_t((c.ecx & 0xFF)));  // 0008B3FA mov byte ptr [esp+0x17], cl
    c.ecx = (c.eax & 0xFF);  // 0008B3FE movzx ecx, al
    c.eax = R32(c.ebp + 0xCu);  // 0008B401 mov eax, [ebp+0x0C]
    c.edx = c.esp + 0x200u;  // 0008B404 lea edx, [esp+0x200]
    c.ecx = c.ecx << 6u;  // 0008B40B shl ecx, 0x06
    Push(c, c.edx);  // 0008B40E push edx
    c.ecx = c.ecx + c.eax;  // 0008B40F add ecx, eax
    c.ebx = c.ebx + 1u;  // 0008B411 inc ebx
    CallAt(c, 0x00086AE0, 0x0008B417);  // 0008B412 call 0x00086AE0
    c.ecx = uint32_t(R8(c.esp + 0x17u));  // 0008B417 movzx ecx, byte ptr [esp+0x17]
    Push(c, c.eax);  // 0008B41C push eax
    c.eax = c.esp + 0x104u;  // 0008B41D lea eax, [esp+0x104]
    Push(c, c.eax);  // 0008B424 push eax
    c.eax = R32(c.ebp + 0x10u);  // 0008B425 mov eax, [ebp+0x10]
    c.ecx = c.ecx << 6u;  // 0008B428 shl ecx, 0x06
    c.ecx = c.ecx + c.eax;  // 0008B42B add ecx, eax
    CallAt(c, 0x0001C5B0, 0x0008B432);  // 0008B42D call 0x0001C5B0
    goto loc_0008B440;  // 0008B432 jmp 0x0008B440
loc_0008B434:
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0008B434 mov al, byte ptr [ebx]
    c.ecx = (c.eax & 0xFF);  // 0008B436 movzx ecx, al
    c.ebx = c.ebx + 1u;  // 0008B439 inc ebx
    c.esi = c.esi + c.ecx;  // 0008B43A add esi, ecx
loc_0008B43C:
    W32(c.esp + 0x18u, c.esi);  // 0008B43C mov [esp+0x18], esi
loc_0008B440:
    if (c.ebx < c.edi) goto loc_0008AFD4;  // 0008B442 jb 0x0008AFD4
loc_0008B448:
    c.edi = Pop(c);  // 0008B448 pop edi
    c.esi = Pop(c);  // 0008B449 pop esi
    c.ebx = Pop(c);  // 0008B44A pop ebx
    c.esp = c.ebp;  // 0008B44B mov esp, ebp
    c.ebp = Pop(c);  // 0008B44D pop ebp
    return Ret(c, 0x14);  // 0008B44E ret 0x14
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0007BC80) { decomp::exact::Func_0007BC80(ctx); }
