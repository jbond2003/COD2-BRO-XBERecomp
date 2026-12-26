// anim/dobj: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}

// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// DObj_GetBoneIndex (0023A440)
// DObj_GetBoneIndex (object in eax; stdcall: name): the index, run on through the models (+0x38, count +0x2e), of
// the first bone with that name (12-byte entries at parts +0x14, the name at +4), or -1. The game keeps its model
// pointer in the name's argument slot
void DObj_GetBoneIndex(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 0023A440 sub esp, 0x10
    c.ecx = uint32_t(R8(c.eax + 0x2Eu));  // 0023A443 movzx ecx, byte ptr [eax+0x2E]
    Push(c, c.ebx);  // 0023A447 push ebx
    Push(c, c.ebp);  // 0023A448 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 0023A449 mov ebp, [esp+0x1C]
    c.edx = 0u;  // 0023A44D xor edx, edx
    ua = c.ecx; ub = c.edx;
    Push(c, c.esi);  // 0023A451 push esi
    Push(c, c.edi);  // 0023A452 push edi
    W32(c.esp + 0x10u, c.edx);  // 0023A453 mov [esp+0x10], edx
    W32(c.esp + 0x18u, c.edx);  // 0023A457 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.ecx);  // 0023A45B mov [esp+0x1C], ecx
    if (int32_t(ua) <= int32_t(ub)) goto loc_0023A541;  // 0023A45F jle 0x0023A541
    c.ebx = c.eax + 0x38u;  // 0023A465 lea ebx, [eax+0x38]
    W32(c.esp + 0x24u, c.ebx);  // 0023A468 mov [esp+0x24], ebx
    // 0023A46C lea esp, [esp] (filler)
loc_0023A470:
    c.ecx = R32(c.ebx);  // 0023A470 mov ecx, [ebx]
    c.edi = c.ecx + 0x24u;  // 0023A472 lea edi, [ecx+0x24]
    c.ecx = R32(c.edi);  // 0023A475 mov ecx, [edi]
    c.eax = 0u;  // 0023A477 xor eax, eax
    ua = c.ecx;
    W32(c.esp + 0x14u, c.edi);  // 0023A47B mov [esp+0x14], edi
    if (ua != 0) goto loc_0023A48E;  // 0023A47F jnz 0x0023A48E
    c.ecx = c.edi;  // 0023A481 mov ecx, edi
loc_0023A483:
    c.edx = R32(c.ecx + 0x4u);  // 0023A483 mov edx, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 0023A486 add ecx, 0x04
    c.eax = c.eax + 1u;  // 0023A489 inc eax
    if (c.edx == 0) goto loc_0023A483;  // 0023A48C jz 0x0023A483
loc_0023A48E:
    c.ecx = R32(c.ebx);  // 0023A48E mov ecx, [ebx]
    c.eax = R32(c.ecx + c.eax * 4 + 0x24u);  // 0023A490 mov eax, [ecx+eax*4+0x24]
    c.edx = R32(c.eax + 0x8u);  // 0023A494 mov edx, [eax+0x08]
    c.esi = R32(c.edx + 0x10u);  // 0023A497 mov esi, [edx+0x10]
    c.eax = 0u;  // 0023A49A xor eax, eax
    if (int32_t(c.esi) == 0) goto loc_0023A4CD;  // 0023A49E jbe 0x0023A4CD
    c.edi = c.esi;  // 0023A4A0 mov edi, esi
loc_0023A4A2:
    ua = c.eax; ub = c.edi;
    c.ecx = c.eax;  // 0023A4A4 mov ecx, eax
    if (ua >= ub) {  // 0023A4A6 jb 0x0023A4AA
        c.ecx = 0u;  // 0023A4A8 xor ecx, ecx
    }
    c.ebx = R32(c.edx + 0x14u);  // 0023A4AA mov ebx, [edx+0x14]
    c.ecx = c.ecx + c.ecx * 2;  // 0023A4AD lea ecx, [ecx+ecx*2]
    if (R32(c.ebx + c.ecx * 4 + 0x4u) != c.ebp) {  // 0023A4B4 jz 0x0023A4BD
        c.eax = c.eax + 1u;  // 0023A4B6 inc eax
        if (c.eax < c.esi) goto loc_0023A4A2;  // 0023A4B9 jb 0x0023A4A2
        goto loc_0023A4C5;  // 0023A4BB jmp 0x0023A4C5
    }
    if (int32_t(c.eax) >= 0) goto loc_0023A54E;  // 0023A4BF jnl 0x0023A54E
loc_0023A4C5:
    c.edi = R32(c.esp + 0x14u);  // 0023A4C5 mov edi, [esp+0x14]
    c.ebx = R32(c.esp + 0x24u);  // 0023A4C9 mov ebx, [esp+0x24]
loc_0023A4CD:
    c.eax = R32(c.edi);  // 0023A4CD mov eax, [edi]
    c.ecx = 0u;  // 0023A4CF xor ecx, ecx
    if (c.eax != 0) goto loc_0023A4E2;  // 0023A4D3 jnz 0x0023A4E2
    c.eax = c.edi;  // 0023A4D5 mov eax, edi
loc_0023A4D7:
    c.edx = R32(c.eax + 0x4u);  // 0023A4D7 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0023A4DA add eax, 0x04
    c.ecx = c.ecx + 1u;  // 0023A4DD inc ecx
    if (c.edx == 0) goto loc_0023A4D7;  // 0023A4E0 jz 0x0023A4D7
loc_0023A4E2:
    c.eax = R32(c.ebx);  // 0023A4E2 mov eax, [ebx]
    c.edx = R32(c.eax + c.ecx * 4 + 0x24u);  // 0023A4E4 mov edx, [eax+ecx*4+0x24]
    c.eax = R32(c.edx + 0x8u);  // 0023A4E8 mov eax, [edx+0x08]
    if (c.eax == 0) goto loc_0023A519;  // 0023A4ED jz 0x0023A519
    c.eax = R32(c.edi);  // 0023A4EF mov eax, [edi]
    c.ecx = 0u;  // 0023A4F1 xor ecx, ecx
    if (c.eax != 0) goto loc_0023A50B;  // 0023A4F5 jnz 0x0023A50B
    c.eax = c.edi;  // 0023A4F7 mov eax, edi
    // 0023A4F9 lea esp, [esp] (filler)
loc_0023A500:
    c.edx = R32(c.eax + 0x4u);  // 0023A500 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0023A503 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 0023A506 inc ecx
    if (c.edx == 0) goto loc_0023A500;  // 0023A509 jz 0x0023A500
loc_0023A50B:
    c.eax = R32(c.ebx);  // 0023A50B mov eax, [ebx]
    c.eax = R32(c.eax + c.ecx * 4 + 0x24u);  // 0023A50D mov eax, [eax+ecx*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 0023A511 mov ecx, [eax+0x08]
    c.eax = R32(c.ecx + 0x10u);  // 0023A514 mov eax, [ecx+0x10]
    goto loc_0023A51B;  // 0023A517 jmp 0x0023A51B
loc_0023A519:
    c.eax = 0u;  // 0023A519 xor eax, eax
loc_0023A51B:
    c.edi = R32(c.esp + 0x10u);  // 0023A51B mov edi, [esp+0x10]
    c.ecx = R32(c.esp + 0x1Cu);  // 0023A51F mov ecx, [esp+0x1C]
    c.edi = c.edi + c.eax;  // 0023A523 add edi, eax
    c.eax = R32(c.esp + 0x18u);  // 0023A525 mov eax, [esp+0x18]
    c.eax = c.eax + 1u;  // 0023A529 inc eax
    c.ebx = c.ebx + 0x4u;  // 0023A52A add ebx, 0x04
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.edi);  // 0023A52F mov [esp+0x10], edi
    W32(c.esp + 0x18u, c.eax);  // 0023A533 mov [esp+0x18], eax
    W32(c.esp + 0x24u, c.ebx);  // 0023A537 mov [esp+0x24], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_0023A470;  // 0023A53B jl 0x0023A470
loc_0023A541:
    c.edi = Pop(c);  // 0023A541 pop edi
    c.esi = Pop(c);  // 0023A542 pop esi
    c.ebp = Pop(c);  // 0023A543 pop ebp
    c.eax = c.eax | 0xFFFFFFFFu;  // 0023A544 or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 0023A547 pop ebx
    c.esp = c.esp + 0x10u;  // 0023A548 add esp, 0x10
    return Ret(c, 0x4);  // 0023A54B ret 0x04
loc_0023A54E:
    c.edx = R32(c.esp + 0x10u);  // 0023A54E mov edx, [esp+0x10]
    c.edi = Pop(c);  // 0023A552 pop edi
    c.esi = Pop(c);  // 0023A553 pop esi
    c.ebp = Pop(c);  // 0023A554 pop ebp
    c.eax = c.eax + c.edx;  // 0023A555 add eax, edx
    c.ebx = Pop(c);  // 0023A557 pop ebx
    c.esp = c.esp + 0x10u;  // 0023A558 add esp, 0x10
    return Ret(c, 0x4);  // 0023A55B ret 0x04
}

// DObj_TraceBoneBoxes (0023A590)
// The registers the game leaves: eax, ecx and edx by exit, the xmm registers it wrote (lanes 1 to 3 zero), the x87
// stack as the priority tie's compare leaves it.
void DObj_TraceBoneBoxes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x180u;  // 0023A590 sub esp, 0x180
    c.eax = R32(c.esp + 0x18Cu);  // 0023A596 mov eax, [esp+0x18C]
    c.ecx = R32(c.esp + 0x188u);  // 0023A59D mov ecx, [esp+0x188]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0023A5A4 movss xmm1, dword ptr [eax+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x8u);  // 0023A5A9 subss xmm1, [ecx+0x08]
    LoadSS(c, 6, R32(c.eax + 0x4u));  // 0023A5AE movss xmm6, dword ptr [eax+0x04]
    c.xmm[6].f[0] = c.xmm[6].f[0] - F(c.ecx + 0x4u);  // 0023A5B3 subss xmm6, [ecx+0x04]
    LoadSS(c, 0, R32(c.eax));  // 0023A5B8 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx);  // 0023A5BC subss xmm0, [ecx]
    c.ecx = R32(c.esp + 0x184u);  // 0023A5C0 mov ecx, [esp+0x184]
    c.eax = R32(c.ecx + 0x20u);  // 0023A5C7 mov eax, [ecx+0x20]
    c.xmm[2] = c.xmm[1];  // 0023A5CA movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0023A5CD mulss xmm2, xmm1
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0023A5D1 movss [esp+0x3C], xmm1
    Push(c, c.ebx);  // 0023A5D7 push ebx
    c.ebx = R32(c.esp + 0x198u);  // 0023A5D8 mov ebx, [esp+0x198]
    c.xmm[1] = c.xmm[6];  // 0023A5DF movaps xmm1, xmm6
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 0023A5E2 mulss xmm1, xmm6
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0023A5E6 addss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0023A5EA movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0023A5ED mulss xmm1, xmm0
    Push(c, c.edi);  // 0023A5F1 push edi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0023A5F2 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0023A5F8 movss xmm0, dword ptr [0x0083EB20]
    c.edi = 0u;  // 0023A600 xor edi, edi
    ua = c.eax; ub = c.edi;
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0023A604 addss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 0023A608 divss xmm0, xmm2
    W32(c.esp + 0x40u, c.xmm[6].u[0]);  // 0023A60C movss [esp+0x40], xmm6
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0023A612 movss [esp+0x48], xmm0
    if (ua == ub) {  // 0023A618 jnz 0x0023A61E
        c.edx = 0u;  // 0023A61A xor edx, edx
        goto loc_0023A629;  // 0023A61C jmp 0x0023A629
    }
    c.edx = uint32_t(R8(c.ecx + 0x60u));  // 0023A61E movzx edx, byte ptr [ecx+0x60]
    c.edx = c.edx << 6u;  // 0023A622 shl edx, 0x06
    c.edx = c.edx + c.eax * 1 + 0x30u;  // 0023A625 lea edx, [edx+eax*1+0x30]
loc_0023A629:
    c.xmm[7] = X86Xmm{};  // 0023A629 xorps xmm7, xmm7
    W32(c.ebx + 0x4u, c.edi);  // 0023A62C mov [ebx+0x04], edi
    W8(c.ebx + 0x1Cu, uint8_t(0x0u));  // 0023A62F mov byte ptr [ebx+0x1C], 0x00
    W8(c.ebx + 0x1Du, uint8_t(0x0u));  // 0023A633 mov byte ptr [ebx+0x1D], 0x00
    W32(c.ebx + 0x14u, c.edi);  // 0023A637 mov [ebx+0x14], edi
    W32(c.ebx + 0x18u, c.edi);  // 0023A63A mov [ebx+0x18], edi
    W32(c.ebx + 0x10u, c.xmm[7].u[0]);  // 0023A63D movss [ebx+0x10], xmm7
    W32(c.ebx + 0xCu, c.xmm[7].u[0]);  // 0023A642 movss [ebx+0x0C], xmm7
    W32(c.ebx + 0x8u, c.xmm[7].u[0]);  // 0023A647 movss [ebx+0x08], xmm7
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x2Eu)));  // 0023A64C mov al, byte ptr [ecx+0x2E]
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x14u, 0x2u);  // 0023A651 mov dword ptr [esp+0x14], 0x02
    W32(c.esp + 0x1Cu, c.edi);  // 0023A659 mov [esp+0x1C], edi
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0023A65D mov dword ptr [esp+0x34], 0xFFFFFFFF
    W32(c.esp + 0x38u, c.xmm[7].u[0]);  // 0023A665 movss [esp+0x38], xmm7
    W32(c.esp + 0x28u, c.edi);  // 0023A66B mov [esp+0x28], edi
    if (int8_t(ua) == 0) goto loc_0023AC51;  // 0023A66F jbe 0x0023AC51
    c.eax = c.ecx + 0x58u;  // 0023A675 lea eax, [ecx+0x58]
    Push(c, c.ebp);  // 0023A678 push ebp
    c.ecx = c.ecx + 0x38u;  // 0023A679 add ecx, 0x38
    Push(c, c.esi);  // 0023A67C push esi
    W32(c.esp + 0x34u, c.eax);  // 0023A67D mov [esp+0x34], eax
    W32(c.esp + 0x2Cu, c.ecx);  // 0023A681 mov [esp+0x2C], ecx
    goto loc_0023A690;  // 0023A685 jmp 0x0023A690
loc_0023A687:
    c.edi = 0u;  // 0023A687 xor edi, edi
    // 0023A689 lea esp, [esp] (filler)
loc_0023A690:
    c.ecx = R32(c.esp + 0x2Cu);  // 0023A690 mov ecx, [esp+0x2C]
    c.ebp = R32(c.ecx);  // 0023A694 mov ebp, [ecx]
    c.ecx = R32(c.ebp + 0x24u);  // 0023A696 mov ecx, [ebp+0x24]
    c.esi = c.ebp + 0x24u;  // 0023A699 lea esi, [ebp+0x24]
    c.eax = 0u;  // 0023A69C xor eax, eax
    if (c.ecx != c.edi) goto loc_0023A6AD;  // 0023A6A0 jnz 0x0023A6AD
loc_0023A6A2:
    c.ecx = R32(c.esi + 0x4u);  // 0023A6A2 mov ecx, [esi+0x04]
    c.esi = c.esi + 0x4u;  // 0023A6A5 add esi, 0x04
    c.eax = c.eax + 1u;  // 0023A6A8 inc eax
    if (c.ecx == c.edi) goto loc_0023A6A2;  // 0023A6AB jz 0x0023A6A2
loc_0023A6AD:
    c.eax = R32(c.ebp + c.eax * 4 + 0x24u);  // 0023A6AD mov eax, [ebp+eax*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 0023A6B1 mov ecx, [eax+0x08]
    c.eax = c.ebp + 0x24u;  // 0023A6B4 lea eax, [ebp+0x24]
    W32(c.esp + 0x18u, c.ecx);  // 0023A6B7 mov [esp+0x18], ecx
    c.ecx = R32(c.eax);  // 0023A6BB mov ecx, [eax]
    if (c.ecx != 0) goto loc_0023A6CC;  // 0023A6BF jnz 0x0023A6CC
    c.esi = c.eax;  // 0023A6C1 mov esi, eax
loc_0023A6C3:
    c.esi = c.esi + 0x4u;  // 0023A6C3 add esi, 0x04
    c.edi = c.edi + 1u;  // 0023A6C6 inc edi
    if (R32(c.esi) == 0x0u) goto loc_0023A6C3;  // 0023A6CA jz 0x0023A6C3
loc_0023A6CC:
    c.edi = R32(c.ebp + c.edi * 4 + 0x24u);  // 0023A6CC mov edi, [ebp+edi*4+0x24]
    c.esi = 0u;  // 0023A6D0 xor esi, esi
    if (R32(c.edi + 0x8u) == c.esi) goto loc_0023A6FB;  // 0023A6D5 jz 0x0023A6FB
    if (c.ecx != 0) goto loc_0023A6EB;  // 0023A6D9 jnz 0x0023A6EB
    goto loc_0023A6E0;  // 0023A6DB jmp 0x0023A6E0
loc_0023A6E0:
    c.ecx = R32(c.eax + 0x4u);  // 0023A6E0 mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0023A6E3 add eax, 0x04
    c.esi = c.esi + 1u;  // 0023A6E6 inc esi
    if (c.ecx == 0) goto loc_0023A6E0;  // 0023A6E9 jz 0x0023A6E0
loc_0023A6EB:
    c.eax = R32(c.ebp + c.esi * 4 + 0x24u);  // 0023A6EB mov eax, [ebp+esi*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 0023A6EF mov ecx, [eax+0x08]
    c.eax = R32(c.ecx + 0x10u);  // 0023A6F2 mov eax, [ecx+0x10]
    W32(c.esp + 0x28u, c.eax);  // 0023A6F5 mov [esp+0x28], eax
    goto loc_0023A6FF;  // 0023A6F9 jmp 0x0023A6FF
loc_0023A6FB:
    W32(c.esp + 0x28u, c.esi);  // 0023A6FB mov [esp+0x28], esi
loc_0023A6FF:
    c.ecx = R32(c.esp + 0x30u);  // 0023A6FF mov ecx, [esp+0x30]
    c.eax = 0x1u;  // 0023A703 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 0023A708 shl eax, cl
    c.ecx = R32(c.esp + 0x194u);  // 0023A70A mov ecx, [esp+0x194]
    c.esi = R32(c.ecx + 0x30u);  // 0023A711 mov esi, [ecx+0x30]
    c.ecx = 0u;  // 0023A714 xor ecx, ecx
    c.eax = c.eax & c.esi;  // 0023A716 and eax, esi
    W32(c.esp + 0x5Cu, c.eax);  // 0023A718 mov [esp+0x5C], eax
    c.eax = R32(c.esp + 0x28u);  // 0023A71C mov eax, [esp+0x28]
    ua = c.eax;
    W32(c.esp + 0x14u, c.ecx);  // 0023A722 mov [esp+0x14], ecx
    if (int32_t(ua) <= 0) goto loc_0023ACF5;  // 0023A726 jle 0x0023ACF5
    // 0023A72C lea esp, [esp] (filler)
loc_0023A730:
    c.esi = R32(c.esp + 0x18u);  // 0023A730 mov esi, [esp+0x18]
    ua = c.ecx; ub = R32(c.esi + 0x18u);
    c.eax = c.ecx;  // 0023A737 mov eax, ecx
    if (ua >= ub) {  // 0023A739 jb 0x0023A73D
        c.eax = 0u;  // 0023A73B xor eax, eax
    }
    c.edi = R32(c.esi + 0x1Cu);  // 0023A73D mov edi, [esi+0x1C]
    SetLow16(c.ebp, uint32_t(R8(c.edi + c.eax * 1)));  // 0023A740 movzx bp, byte ptr [edi+eax*1]
    c.edi = R32(c.esp + 0x1A0u);  // 0023A745 mov edi, [esp+0x1A0]
    c.eax = (c.ebp & 0xFFFF);  // 0023A74C movzx eax, bp
    W32(c.esp + 0x38u, c.eax);  // 0023A74F mov [esp+0x38], eax
    c.eax = uint32_t(R8(c.eax + c.edi * 1));  // 0023A753 movzx eax, byte ptr [eax+edi*1]
    ua = c.eax; ub = 0x1u;
    W32(c.esp + 0x20u, c.eax);  // 0023A75A mov [esp+0x20], eax
    if (ua != ub) goto loc_0023A7BC;  // 0023A75E jnz 0x0023A7BC
    c.esi = R32(c.esi + 0x30u);  // 0023A760 mov esi, [esi+0x30]
    if (int32_t(c.ecx) < int32_t(c.esi)) {  // 0023A765 jnl 0x0023A782
        c.eax = R32(c.esp + 0x34u);  // 0023A767 mov eax, [esp+0x34]
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0023A76B mov al, byte ptr [eax]
        if ((c.eax & 0xFF) != 0xFFu) {  // 0023A76F jz 0x0023A77E
            c.eax = (c.eax & 0xFF);  // 0023A771 movzx eax, al
            SetLow16(c.ebp, uint32_t(R16(c.esp + c.eax * 2 + 0x90u)));  // 0023A774 mov bp, word ptr [esp+eax*2+0x90]
            goto loc_0023A7AD;  // 0023A77C jmp 0x0023A7AD
        }
        c.ebp = 0u;  // 0023A77E xor ebp, ebp
        goto loc_0023A7AD;  // 0023A780 jmp 0x0023A7AD
    }
    c.eax = c.ecx;  // 0023A782 mov eax, ecx
    c.ecx = R32(c.esp + 0x18u);  // 0023A784 mov ecx, [esp+0x18]
    c.eax = c.eax - c.esi;  // 0023A788 sub eax, esi
    if (c.eax >= R32(c.ecx + 0x10u)) {  // 0023A78D jb 0x0023A791
        c.eax = 0u;  // 0023A78F xor eax, eax
    }
    c.ecx = R32(c.ecx + 0x14u);  // 0023A791 mov ecx, [ecx+0x14]
    c.esi = R32(c.esp + 0x24u);  // 0023A794 mov esi, [esp+0x24]
    c.eax = c.eax + c.eax * 2;  // 0023A798 lea eax, [eax+eax*2]
    c.ebp = R32(c.ecx + c.eax * 4 + 0x8u);  // 0023A79B mov ebp, [ecx+eax*4+0x08]
    c.ecx = R32(c.esp + 0x14u);  // 0023A79F mov ecx, [esp+0x14]
    c.esi = c.esi - c.ebp;  // 0023A7A3 sub esi, ebp
    SetLow16(c.ebp, uint32_t(R16(c.esp + c.esi * 2 + 0x90u)));  // 0023A7A5 mov bp, word ptr [esp+esi*2+0x90]
loc_0023A7AD:
    c.eax = (c.ebp & 0xFFFF);  // 0023A7AD movzx eax, bp
    W32(c.esp + 0x38u, c.eax);  // 0023A7B0 mov [esp+0x38], eax
    c.eax = uint32_t(R8(c.eax + c.edi * 1));  // 0023A7B4 movzx eax, byte ptr [eax+edi*1]
    W32(c.esp + 0x20u, c.eax);  // 0023A7B8 mov [esp+0x20], eax
loc_0023A7BC:
    c.eax = R32(c.esp + 0x24u);  // 0023A7BC mov eax, [esp+0x24]
    W16(c.esp + c.eax * 2 + 0x90u, uint16_t((c.ebp & 0xFFFF)));  // 0023A7C0 mov word ptr [esp+eax*2+0x90], bp
    c.eax = R32(c.esp + 0x5Cu);  // 0023A7C8 mov eax, [esp+0x5C]
    if (c.eax != 0) goto loc_0023ACD2;  // 0023A7CE jnz 0x0023ACD2
    c.esi = R32(c.esp + 0x18u);  // 0023A7D4 mov esi, [esp+0x18]
    ua = c.ecx; ub = R32(c.esi + 0x8u);
    c.eax = c.ecx;  // 0023A7DB mov eax, ecx
    if (ua >= ub) {  // 0023A7DD jb 0x0023A7E1
        c.eax = 0u;  // 0023A7DF xor eax, eax
    }
    c.esi = R32(c.esi + 0xCu);  // 0023A7E1 mov esi, [esi+0x0C]
    c.eax = c.eax + c.eax * 4;  // 0023A7E4 lea eax, [eax+eax*4]
    LoadSS(c, 0, R32(c.esi + c.eax * 8 + 0x24u));  // 0023A7E7 movss xmm0, dword ptr [esi+eax*8+0x24]
    c.esi = c.esi + c.eax * 8;  // 0023A7ED lea esi, [esi+eax*8]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[7].f[0]));  // 0023A7F3 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0023ACD2;  // 0023A7F7 jnp 0x0023ACD2
    c.eax = R32(c.esp + 0x20u);  // 0023A7FD mov eax, [esp+0x20]
    if (R32(c.esp + 0x1Cu) > c.eax) goto loc_0023ACD2;  // 0023A805 jnbe 0x0023ACD2
    LoadSS(c, 5, R32(c.esi + 0x18u));  // 0023A80B movss xmm5, dword ptr [esi+0x18]
    LoadSS(c, 4, R32(c.esi + 0x20u));  // 0023A810 movss xmm4, dword ptr [esi+0x20]
    LoadSS(c, 1, R32(c.edx));  // 0023A815 movss xmm1, dword ptr [edx]
    LoadSS(c, 2, R32(c.edx + 0x20u));  // 0023A819 movss xmm2, dword ptr [edx+0x20]
    LoadSS(c, 0, R32(c.esi + 0x1Cu));  // 0023A81E movss xmm0, dword ptr [esi+0x1C]
    LoadSS(c, 3, R32(c.edx + 0x24u));  // 0023A823 movss xmm3, dword ptr [edx+0x24]
    c.eax = R32(c.esp + 0x198u);  // 0023A828 mov eax, [esp+0x198]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 0023A82F mulss xmm2, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0023A833 mulss xmm1, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0023A837 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.edx + 0x10u));  // 0023A83B movss xmm2, dword ptr [edx+0x10]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0023A840 mulss xmm2, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0023A844 mulss xmm3, xmm4
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.edx + 0x28u));  // 0023A848 mulss xmm4, [edx+0x28]
    c.ecx = R32(c.esp + 0x19Cu);  // 0023A84D mov ecx, [esp+0x19C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0023A854 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.edx + 0x4u));  // 0023A858 movss xmm2, dword ptr [edx+0x04]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.edx + 0x30u));  // 0023A85D addss xmm1, [edx+0x30]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0023A862 mulss xmm2, xmm5
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0023A866 addss xmm2, xmm3
    LoadSS(c, 3, R32(c.edx + 0x14u));  // 0023A86A movss xmm3, dword ptr [edx+0x14]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0023A86F mulss xmm3, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx + 0x18u));  // 0023A873 mulss xmm0, [edx+0x18]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0023A878 addss xmm2, xmm3
    LoadSS(c, 3, R32(c.edx + 0x8u));  // 0023A87C movss xmm3, dword ptr [edx+0x08]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.edx + 0x34u));  // 0023A881 addss xmm2, [edx+0x34]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 0023A886 mulss xmm3, xmm5
    LoadSS(c, 5, R32(c.eax + 0x4u));  // 0023A88A movss xmm5, dword ptr [eax+0x04]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0023A88F addss xmm3, xmm4
    LoadSS(c, 4, R32(c.eax));  // 0023A893 movss xmm4, dword ptr [eax]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0023A897 addss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.edx + 0x38u));  // 0023A89B addss xmm3, [edx+0x38]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0023A8A0 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0023A8A5 subss xmm0, xmm3
    c.xmm[7] = c.xmm[0];  // 0023A8A9 movaps xmm7, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x4Cu));  // 0023A8AC mulss xmm7, [esp+0x4C]
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0023A8B2 movss [esp+0x80], xmm0
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[2].f[0];  // 0023A8BB subss xmm5, xmm2
    c.xmm[0] = c.xmm[5];  // 0023A8BF movaps xmm0, xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 0023A8C2 mulss xmm0, xmm6
    LoadSS(c, 6, R32(c.esp + 0x44u));  // 0023A8C6 movss xmm6, dword ptr [esp+0x44]
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0023A8CC addss xmm7, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 0023A8D0 subss xmm4, xmm1
    c.xmm[0] = c.xmm[4];  // 0023A8D4 movaps xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 0023A8D7 mulss xmm0, xmm6
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0023A8DB addss xmm7, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x50u));  // 0023A8DF mulss xmm7, [esp+0x50]
    c.xmm[0] = X86Xmm{};  // 0023A8E5 xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 0023A8E8 subss xmm0, xmm7
    LoadSS(c, 7, R32(0x83EB20u));  // 0023A8EC movss xmm7, dword ptr [0x0083EB20]
    fa = c.xmm[7].f[0]; fb = c.xmm[0].f[0];
    c.xmm[7] = X86Xmm{};  // 0023A8F7 xorps xmm7, xmm7
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0023A8FA movss [esp+0x54], xmm0
    if (fa > fb) {  // 0023A900 jbe 0x0023A964
        if (c.xmm[0].f[0] > c.xmm[7].f[0]) {  // 0023A905 jbe 0x0023A94A
            c.xmm[2] = c.xmm[0];  // 0023A907 movaps xmm2, xmm0
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x48u));  // 0023A90A mulss xmm2, [esp+0x48]
            c.xmm[1] = c.xmm[0];  // 0023A910 movaps xmm1, xmm0
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x4Cu));  // 0023A913 mulss xmm0, [esp+0x4C]
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x80u));  // 0023A919 addss xmm0, [esp+0x80]
            c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0023A922 addss xmm2, xmm5
            c.xmm[3] = c.xmm[2];  // 0023A926 movaps xmm3, xmm2
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0023A929 mulss xmm3, xmm2
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 0023A92D mulss xmm1, xmm6
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0023A931 addss xmm1, xmm4
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 0023A935 mulss xmm0, xmm0
            c.xmm[2] = c.xmm[1];  // 0023A939 movaps xmm2, xmm1
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0023A93C addss xmm0, xmm3
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0023A940 mulss xmm2, xmm1
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0023A944 addss xmm0, xmm2
            goto loc_0023A998;  // 0023A948 jmp 0x0023A998
        }
        LoadSS(c, 0, R32(c.esp + 0x80u));  // 0023A94A movss xmm0, dword ptr [esp+0x80]
        c.xmm[1] = c.xmm[5];  // 0023A953 movaps xmm1, xmm5
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 0023A956 mulss xmm0, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0023A95A mulss xmm1, xmm5
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023A95E addss xmm0, xmm1
        goto loc_0023A98D;  // 0023A962 jmp 0x0023A98D
    }
    LoadSS(c, 4, R32(c.ecx));  // 0023A964 movss xmm4, dword ptr [ecx]
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 0023A968 movss xmm0, dword ptr [ecx+0x08]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 0023A96D subss xmm4, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 0023A971 movss xmm1, dword ptr [ecx+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0023A976 subss xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0023A97A subss xmm0, xmm3
    c.xmm[2] = c.xmm[1];  // 0023A97E movaps xmm2, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 0023A981 mulss xmm0, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0023A985 mulss xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0023A989 addss xmm0, xmm2
loc_0023A98D:
    c.xmm[1] = c.xmm[4];  // 0023A98D movaps xmm1, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0023A990 mulss xmm1, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023A994 addss xmm0, xmm1
loc_0023A998:
    LoadSS(c, 1, R32(c.esp + 0x1A8u));  // 0023A998 movss xmm1, dword ptr [esp+0x1A8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[1].f[0]);  // 0023A9A1 mulss xmm1, xmm1
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esi + 0x24u));  // 0023A9A5 addss xmm1, [esi+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0023A9AA subss xmm1, xmm0
    fa = c.xmm[7].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 0023A9B1 movss [esp+0x58], xmm1
    if (fa >= fb) goto loc_0023ACCE;  // 0023A9B7 jnb 0x0023ACCE
    c.edi = R32(c.esp + 0x20u);  // 0023A9BD mov edi, [esp+0x20]
    if (R32(c.esp + 0x1Cu) == c.edi) {  // 0023A9C5 jnz 0x0023A9E3
        x87_push(c, double(F(c.esp + 0x58u)));  // 0023A9C7 fld [esp+0x58]
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0023A9CB fmul [esp+0x50]
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0023A9CF fsqrt
        { uint32_t ea = (uint32_t)(c.esp + 0x54u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0023A9D1 fsubr [esp+0x54]
        x87_push(c, double(F(c.ebx)));  // 0023A9D5 fld [ebx]
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0023A9D7 fxch st1
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0023A9D9 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0023A9DB fstp st0
        if (da >= db) goto loc_0023ACCE;  // 0023A9DD jnb 0x0023ACCE
    }
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0023A9E3 movss xmm1, dword ptr [eax+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edx + 0x38u);  // 0023A9E8 subss xmm1, [edx+0x38]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 0023A9ED movss xmm2, dword ptr [eax+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edx + 0x34u);  // 0023A9F2 subss xmm2, [edx+0x34]
    LoadSS(c, 4, R32(c.edx + 0x4u));  // 0023A9F7 movss xmm4, dword ptr [edx+0x04]
    LoadSS(c, 0, R32(c.eax));  // 0023A9FC movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edx + 0x30u);  // 0023AA00 subss xmm0, [edx+0x30]
    LoadSS(c, 6, R32(c.edx + 0x4u));  // 0023AA05 movss xmm6, dword ptr [edx+0x04]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0023AA0A mulss xmm4, xmm2
    c.xmm[3] = c.xmm[1];  // 0023AA0E movaps xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.edx + 0x8u));  // 0023AA11 mulss xmm3, [edx+0x08]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0023AA16 addss xmm3, xmm4
    LoadSS(c, 4, R32(c.edx));  // 0023AA1A movss xmm4, dword ptr [edx]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0023AA1E mulss xmm4, xmm0
    c.xmm[5] = c.xmm[1];  // 0023AA22 movaps xmm5, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx + 0x28u));  // 0023AA25 mulss xmm1, [edx+0x28]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.edx + 0x18u));  // 0023AA2A mulss xmm5, [edx+0x18]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0023AA2F addss xmm3, xmm4
    c.xmm[4] = c.xmm[0];  // 0023AA33 movaps xmm4, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx + 0x20u));  // 0023AA36 mulss xmm0, [edx+0x20]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.edx + 0x10u));  // 0023AA3B mulss xmm4, [edx+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023AA40 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0x24u));  // 0023AA44 movss xmm1, dword ptr [edx+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0023AA49 mulss xmm1, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 0023AA4D addss xmm4, xmm5
    LoadSS(c, 5, R32(c.edx + 0x14u));  // 0023AA51 movss xmm5, dword ptr [edx+0x14]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 0023AA56 mulss xmm5, xmm2
    LoadSS(c, 2, R32(c.ecx + 0x8u));  // 0023AA5A movss xmm2, dword ptr [ecx+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edx + 0x38u);  // 0023AA5F subss xmm2, [edx+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023AA64 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx));  // 0023AA68 movss xmm1, dword ptr [ecx]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edx + 0x30u);  // 0023AA6C subss xmm1, [edx+0x30]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 0023AA71 addss xmm4, xmm5
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0023AA75 movss [esp+0x8C], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 0023AA7E movss xmm0, dword ptr [ecx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edx + 0x34u);  // 0023AA83 subss xmm0, [edx+0x34]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0023AA88 mulss xmm6, xmm0
    c.xmm[5] = c.xmm[2];  // 0023AA8C movaps xmm5, xmm2
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.edx + 0x8u));  // 0023AA8F mulss xmm5, [edx+0x08]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 0023AA94 addss xmm5, xmm6
    LoadSS(c, 6, R32(c.edx));  // 0023AA98 movss xmm6, dword ptr [edx]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 0023AA9C mulss xmm6, xmm1
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 0023AAA0 addss xmm5, xmm6
    c.xmm[6] = c.xmm[1];  // 0023AAA4 movaps xmm6, xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.edx + 0x10u));  // 0023AAA7 mulss xmm6, [edx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx + 0x20u));  // 0023AAAC mulss xmm1, [edx+0x20]
    c.xmm[7] = c.xmm[2];  // 0023AAB1 movaps xmm7, xmm2
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.edx + 0x18u));  // 0023AAB4 mulss xmm7, [edx+0x18]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.edx + 0x28u));  // 0023AAB9 mulss xmm2, [edx+0x28]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 0023AABE addss xmm6, xmm7
    LoadSS(c, 7, R32(c.edx + 0x14u));  // 0023AAC2 movss xmm7, dword ptr [edx+0x14]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0023AAC7 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.edx + 0x24u));  // 0023AACB movss xmm2, dword ptr [edx+0x24]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0023AAD0 mulss xmm7, xmm0
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 0023AAD4 addss xmm6, xmm7
    c.xmm[7] = X86Xmm{};  // 0023AAD8 xorps xmm7, xmm7
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0023AADB mulss xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 0023AADF movss xmm0, dword ptr [esp+0x8C]
    c.eax = c.esp + 0x60u;  // 0023AAE8 lea eax, [esp+0x60]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0023AAEC addss xmm1, xmm2
    W32(c.esp + 0x60u, c.xmm[3].u[0]);  // 0023AAF0 movss [esp+0x60], xmm3
    LoadSS(c, 3, R32(0x83EB34u));  // 0023AAF6 movss xmm3, dword ptr [0x0083EB34]
    W32(c.esp + 0x64u, c.xmm[4].u[0]);  // 0023AAFE movss [esp+0x64], xmm4
    W32(c.esp + 0x6Cu, c.xmm[5].u[0]);  // 0023AB04 movss [esp+0x6C], xmm5
    LoadSS(c, 5, R32(c.ebx));  // 0023AB0A movss xmm5, dword ptr [ebx]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0023AB0E movss [esp+0x68], xmm0
    W32(c.esp + 0x70u, c.xmm[6].u[0]);  // 0023AB14 movss [esp+0x70], xmm6
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0023AB1A movss [esp+0x74], xmm1
    c.xmm[4] = c.xmm[7];  // 0023AB20 movaps xmm4, xmm7
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 0023AB23 mov byte ptr [esp+0x13], 0x01
    SetLow8(c.ecx, 0x1u);  // 0023AB28 mov cl, 0x01
    c.esi = c.esi - c.eax;  // 0023AB2A sub esi, eax
    // 0023AB2C lea esp, [esp] (filler)
loc_0023AB30:
    c.xmm[6] = c.xmm[3];  // 0023AB30 movaps xmm6, xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x1A8u));  // 0023AB33 mulss xmm6, [esp+0x1A8]
    c.eax = 0u;  // 0023AB3C xor eax, eax
    // 0023AB3E mov edi, edi (filler)
loc_0023AB40:
    LoadSS(c, 0, R32(c.esp + c.eax * 4 + 0x60u));  // 0023AB40 movss xmm0, dword ptr [esp+eax*4+0x60]
    LoadSS(c, 1, R32(c.esp + c.eax * 4 + 0x6Cu));  // 0023AB46 movss xmm1, dword ptr [esp+eax*4+0x6C]
    c.edi = c.esp + c.eax * 4 + 0x60u;  // 0023AB4C lea edi, [esp+eax*4+0x60]
    LoadSS(c, 2, R32(c.esi + c.edi * 1));  // 0023AB50 movss xmm2, dword ptr [esi+edi*1]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0023AB55 addss xmm2, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0023AB59 subss xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0023AB5D mulss xmm0, xmm3
    fa = c.xmm[0].f[0]; fb = c.xmm[7].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0023AB64 subss xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0023AB68 mulss xmm1, xmm3
    if (fa > fb) {  // 0023AB6C jbe 0x0023ABB2
        if (c.xmm[1].f[0] > c.xmm[7].f[0]) goto loc_0023ACCE;  // 0023AB71 jnbe 0x0023ACCE
        c.ebx = R32(c.esp + 0x1A4u);  // 0023AB77 mov ebx, [esp+0x1A4]
        c.xmm[2] = c.xmm[0];  // 0023AB7E movaps xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0023AB81 subss xmm2, xmm1
        c.xmm[1] = c.xmm[2];  // 0023AB85 movaps xmm1, xmm2
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0023AB88 mulss xmm1, xmm4
        fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
        W8(c.esp + 0x13u, uint8_t(0x0u));  // 0023AB8F mov byte ptr [esp+0x13], 0x00
        if (!(fa > fb)) goto loc_0023ABDC;  // 0023AB94 jbe 0x0023ABDC
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 0023AB96 divss xmm0, xmm2
        c.xmm[4] = c.xmm[0];  // 0023AB9A movaps xmm4, xmm0
        if (c.xmm[4].f[0] >= c.xmm[5].f[0]) goto loc_0023ACCE;  // 0023ABA0 jnb 0x0023ACCE
        W32(c.esp + 0x40u, c.xmm[3].u[0]);  // 0023ABA6 movss [esp+0x40], xmm3
        W32(c.esp + 0x3Cu, c.eax);  // 0023ABAC mov [esp+0x3C], eax
        goto loc_0023ABDC;  // 0023ABB0 jmp 0x0023ABDC
    }
    if (!(c.xmm[1].f[0] > c.xmm[7].f[0])) goto loc_0023ABDC;  // 0023ABB5 jbe 0x0023ABDC
    c.xmm[2] = c.xmm[0];  // 0023ABB7 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0023ABBA subss xmm2, xmm1
    c.xmm[1] = c.xmm[2];  // 0023ABBE movaps xmm1, xmm2
    SetLow8(c.ecx, 0u);  // 0023ABC1 xor cl, cl
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0023ABC3 mulss xmm1, xmm5
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0023ABDC;  // 0023ABCA jbe 0x0023ABDC
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 0023ABCC divss xmm0, xmm2
    c.xmm[5] = c.xmm[0];  // 0023ABD0 movaps xmm5, xmm0
    if (c.xmm[4].f[0] >= c.xmm[5].f[0]) goto loc_0023ACCE;  // 0023ABD6 jnb 0x0023ACCE
loc_0023ABDC:
    c.eax = c.eax + 1u;  // 0023ABDC inc eax
    if (int32_t(c.eax) < int32_t(0x3u)) goto loc_0023AB40;  // 0023ABE0 jl 0x0023AB40
    LoadSS(c, 0, R32(0x83EB20u));  // 0023ABE6 movss xmm0, dword ptr [0x0083EB20]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[0].f[0]));  // 0023ABF1 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0023ABF5 jnp 0x0023AC02
        c.xmm[3] = c.xmm[0];  // 0023ABF7 movaps xmm3, xmm0
        c.esi = c.esi + 0xCu;  // 0023ABFA add esi, 0x0C
        goto loc_0023AB30;  // 0023ABFD jmp 0x0023AB30
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0023AC02 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_0023AC5A;  // 0023AC08 jz 0x0023AC5A
    ua = (c.ecx & 0xFF);
    W8(c.ebx + 0x1Cu, uint8_t(0x1u));  // 0023AC0C mov byte ptr [ebx+0x1C], 0x01
    if (ua == 0) goto loc_0023ACCE;  // 0023AC10 jz 0x0023ACCE
    c.ecx = R32(c.esp + 0x18u);  // 0023AC16 mov ecx, [esp+0x18]
    c.eax = R32(c.esp + 0x14u);  // 0023AC1A mov eax, [esp+0x14]
    W8(c.ebx + 0x1Du, uint8_t(0x1u));  // 0023AC1E mov byte ptr [ebx+0x1D], 0x01
    W32(c.ebx, c.xmm[7].u[0]);  // 0023AC22 movss [ebx], xmm7
    if (c.eax >= R32(c.ecx + 0x10u)) {  // 0023AC29 jb 0x0023AC2D
        c.eax = 0u;  // 0023AC2B xor eax, eax
    }
    c.edx = c.eax + c.eax * 2;  // 0023AC2D lea edx, [eax+eax*2]
    c.eax = R32(c.ecx + 0x14u);  // 0023AC30 mov eax, [ecx+0x14]
    c.ecx = R32(c.eax + c.edx * 4 + 0x4u);  // 0023AC33 mov ecx, [eax+edx*4+0x04]
    c.edx = (c.ebp & 0xFFFF);  // 0023AC37 movzx edx, bp
    c.esi = Pop(c);  // 0023AC3A pop esi
    W32(c.ebx + 0x14u, c.ecx);  // 0023AC3B mov [ebx+0x14], ecx
    W32(c.ebx + 0x18u, c.edx);  // 0023AC3E mov [ebx+0x18], edx
    W32(c.ebx + 0x10u, c.xmm[7].u[0]);  // 0023AC41 movss [ebx+0x10], xmm7
    W32(c.ebx + 0xCu, c.xmm[7].u[0]);  // 0023AC46 movss [ebx+0x0C], xmm7
    W32(c.ebx + 0x8u, c.xmm[7].u[0]);  // 0023AC4B movss [ebx+0x08], xmm7
    c.ebp = Pop(c);  // 0023AC50 pop ebp
loc_0023AC51:
    c.edi = Pop(c);  // 0023AC51 pop edi
    c.ebx = Pop(c);  // 0023AC52 pop ebx
    c.esp = c.esp + 0x180u;  // 0023AC53 add esp, 0x180
    return Ret(c);  // 0023AC59 ret
loc_0023AC5A:
    c.eax = R32(c.esp + 0x20u);  // 0023AC5A mov eax, [esp+0x20]
    if (R32(c.esp + 0x1Cu) == c.eax) {  // 0023AC62 jnz 0x0023AC6B
        if (c.xmm[4].f[0] >= F(c.ebx)) goto loc_0023ACCE;  // 0023AC67 jnb 0x0023ACCE
        goto loc_0023AC6F;  // 0023AC69 jmp 0x0023AC6F
    }
    W32(c.esp + 0x1Cu, c.eax);  // 0023AC6B mov [esp+0x1C], eax
loc_0023AC6F:
    c.ecx = R32(c.esp + 0x18u);  // 0023AC6F mov ecx, [esp+0x18]
    c.eax = R32(c.esp + 0x14u);  // 0023AC73 mov eax, [esp+0x14]
    W32(c.ebx, c.xmm[4].u[0]);  // 0023AC77 movss [ebx], xmm4
    if (c.eax >= R32(c.ecx + 0x10u)) {  // 0023AC7E jb 0x0023AC82
        c.eax = 0u;  // 0023AC80 xor eax, eax
    }
    c.ecx = R32(c.ecx + 0x14u);  // 0023AC82 mov ecx, [ecx+0x14]
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 0023AC85 movss xmm0, dword ptr [esp+0x40]
    c.eax = c.eax + c.eax * 2;  // 0023AC8B lea eax, [eax+eax*2]
    c.eax = R32(c.ecx + c.eax * 4 + 0x4u);  // 0023AC8E mov eax, [ecx+eax*4+0x04]
    c.ecx = R32(c.esp + 0x38u);  // 0023AC92 mov ecx, [esp+0x38]
    W32(c.ebx + 0x14u, c.eax);  // 0023AC96 mov [ebx+0x14], eax
    c.eax = R32(c.esp + 0x3Cu);  // 0023AC99 mov eax, [esp+0x3C]
    c.eax = c.eax << 4u;  // 0023AC9D shl eax, 0x04
    c.eax = c.eax + c.edx;  // 0023ACA0 add eax, edx
    W32(c.ebx + 0x18u, c.ecx);  // 0023ACA2 mov [ebx+0x18], ecx
    LoadSS(c, 1, R32(c.eax));  // 0023ACA5 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0023ACA9 mulss xmm1, xmm0
    W32(c.ebx + 0x8u, c.xmm[1].u[0]);  // 0023ACAD movss [ebx+0x08], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0023ACB2 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0023ACB7 mulss xmm1, xmm0
    W32(c.ebx + 0xCu, c.xmm[1].u[0]);  // 0023ACBB movss [ebx+0x0C], xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0023ACC0 movss xmm1, dword ptr [eax+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0023ACC5 mulss xmm1, xmm0
    W32(c.ebx + 0x10u, c.xmm[1].u[0]);  // 0023ACC9 movss [ebx+0x10], xmm1
loc_0023ACCE:
    c.ecx = R32(c.esp + 0x14u);  // 0023ACCE mov ecx, [esp+0x14]
loc_0023ACD2:
    c.esi = R32(c.esp + 0x24u);  // 0023ACD2 mov esi, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 0023ACD6 mov eax, [esp+0x28]
    LoadSS(c, 6, R32(c.esp + 0x48u));  // 0023ACDA movss xmm6, dword ptr [esp+0x48]
    c.ecx = c.ecx + 1u;  // 0023ACE0 inc ecx
    c.edx = c.edx + 0x40u;  // 0023ACE1 add edx, 0x40
    c.esi = c.esi + 1u;  // 0023ACE4 inc esi
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x14u, c.ecx);  // 0023ACE7 mov [esp+0x14], ecx
    W32(c.esp + 0x24u, c.esi);  // 0023ACEB mov [esp+0x24], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_0023A730;  // 0023ACEF jl 0x0023A730
loc_0023ACF5:
    c.ecx = R32(c.esp + 0x194u);  // 0023ACF5 mov ecx, [esp+0x194]
    c.eax = R32(c.esp + 0x30u);  // 0023ACFC mov eax, [esp+0x30]
    c.ebp = R32(c.esp + 0x2Cu);  // 0023AD00 mov ebp, [esp+0x2C]
    c.edi = R32(c.esp + 0x34u);  // 0023AD04 mov edi, [esp+0x34]
    c.ecx = uint32_t(R8(c.ecx + 0x2Eu));  // 0023AD08 movzx ecx, byte ptr [ecx+0x2E]
    c.eax = c.eax + 1u;  // 0023AD0C inc eax
    c.ebp = c.ebp + 0x4u;  // 0023AD0D add ebp, 0x04
    c.edi = c.edi + 1u;  // 0023AD10 inc edi
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x30u, c.eax);  // 0023AD13 mov [esp+0x30], eax
    W32(c.esp + 0x2Cu, c.ebp);  // 0023AD17 mov [esp+0x2C], ebp
    W32(c.esp + 0x34u, c.edi);  // 0023AD1B mov [esp+0x34], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_0023A687;  // 0023AD1F jl 0x0023A687
    c.esi = Pop(c);  // 0023AD25 pop esi
    c.ebp = Pop(c);  // 0023AD26 pop ebp
    c.edi = Pop(c);  // 0023AD27 pop edi
    c.ebx = Pop(c);  // 0023AD28 pop ebx
    c.esp = c.esp + 0x180u;  // 0023AD29 add esp, 0x180
    return Ret(c);  // 0023AD2F ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0023A440) { decomp::exact::DObj_GetBoneIndex(ctx); }
DECOMP_FUNC(0023A590) { decomp::exact::DObj_TraceBoneBoxes(ctx); }
