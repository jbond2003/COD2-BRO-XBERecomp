// game / actor, agent 2 round 53: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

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

// Actor_UpdateAimBlend (0020D430): the yaw between the actor and its aim point turned into the weights of the left, straight and right aim anims, moved there by no more than a step per frame, with the debug text
void Actor_UpdateAimBlend(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 0020D430 push ebp
    c.ebp = c.esp;  // 0020D431 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0020D433 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 0020D436 sub esp, 0x34
    ua = c.eax;
    Push(c, c.ebx);  // 0020D43B push ebx
    Push(c, c.esi);  // 0020D43C push esi
    Push(c, c.edi);  // 0020D43D push edi
    c.edi = c.ecx;  // 0020D43E mov edi, ecx
    if (ua != 0) {  // 0020D440 jz 0x0020D4D0
        c.edx = R32(0x82E118u);  // 0020D446 mov edx, [0x0082E118]
        c.eax = R32(0x82E110u);  // 0020D44C mov eax, [0x0082E110]
        c.ecx = R32(0x82E114u);  // 0020D451 mov ecx, [0x0082E114]
        Push(c, 0x42340000u);  // 0020D457 push 0x42340000
        Push(c, 0x1u);  // 0020D45C push 0x01
        Push(c, 0x2601E0u);  // 0020D45E push 0x2601E0
        Push(c, 0x2601A0u);  // 0020D463 push 0x2601A0
        W32(c.esp + 0x48u, c.edx);  // 0020D468 mov [esp+0x48], edx
        c.edx = c.esp + 0x40u;  // 0020D46C lea edx, [esp+0x40]
        Push(c, c.edx);  // 0020D470 push edx
        Push(c, 0x1u);  // 0020D471 push 0x01
        c.edx = c.edi + 0x1ACu;  // 0020D473 lea edx, [edi+0x1AC]
        Push(c, c.edx);  // 0020D479 push edx
        W32(c.esp + 0x4Cu, c.eax);  // 0020D47A mov [esp+0x4C], eax
        c.eax = R32(0x82E11Cu);  // 0020D47E mov eax, [0x0082E11C]
        c.edx = c.edi + 0x1A8u;  // 0020D483 lea edx, [edi+0x1A8]
        Push(c, c.edx);  // 0020D489 push edx
        W32(c.esp + 0x5Cu, c.eax);  // 0020D48A mov [esp+0x5C], eax
        c.eax = R32(c.edi);  // 0020D48E mov eax, [edi]
        c.edx = c.edi + 0x1A4u;  // 0020D490 lea edx, [edi+0x1A4]
        Push(c, c.edx);  // 0020D496 push edx
        c.edx = R32(c.eax + 0x154u);  // 0020D497 mov edx, [eax+0x154]
        Push(c, c.edx);  // 0020D49D push edx
        c.edx = R32(0x98A550u);  // 0020D49E mov edx, [0x0098A550]
        W32(c.esp + 0x5Cu, c.ecx);  // 0020D4A4 mov [esp+0x5C], ecx
        c.ecx = R32(c.eax + 0x224u);  // 0020D4A8 mov ecx, [eax+0x224]
        Push(c, 0x41C00000u);  // 0020D4AE push 0x41C00000
        Push(c, c.edx);  // 0020D4B3 push edx
        c.eax = c.eax + 0x140u;  // 0020D4B4 add eax, 0x140
        Push(c, c.eax);  // 0020D4B9 push eax
        Push(c, c.ecx);  // 0020D4BA push ecx
        c.ecx = 0x1u;  // 0020D4BB mov ecx, 0x01
        CallAt(c, 0x002DCC60, 0x0020D4C5);  // 0020D4C0 call 0x002DCC60
        c.esp = c.esp + 0x38u;  // 0020D4C5 add esp, 0x38
        W32(c.edi + 0x194u, c.eax);  // 0020D4C8 mov [edi+0x194], eax
        goto loc_0020D4E0;  // 0020D4CE jmp 0x0020D4E0
    }
    LoadSS(c, 0, R32(0x83EBCCu));  // 0020D4D0 movss xmm0, dword ptr [0x0083EBCC]
    W32(c.edi + 0x190u, c.xmm[0].u[0]);  // 0020D4D8 movss [edi+0x190], xmm0
loc_0020D4E0:
    c.ecx = R32(c.edi + 0x1ACu);  // 0020D4E0 mov ecx, [edi+0x1AC]
    c.eax = R32(c.edi + 0x1A8u);  // 0020D4E6 mov eax, [edi+0x1A8]
    W32(c.esp + 0x2Cu, c.ecx);  // 0020D4EC mov [esp+0x2C], ecx
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 0020D4F0 fld [esp+0x2C]
    W32(c.esp + 0x28u, c.eax);  // 0020D4F4 mov [esp+0x28], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0020D4F8 fsub [esp+0x28]
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 0020D4FC fld [0x0083ED40]
    CallAt(c, 0x0033ACDA, 0x0020D507);  // 0020D502 call 0x0033ACDA
    FstpF(c, c.esp + 0x2Cu);  // 0020D507 fstp [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 0020D50B fld [esp+0x2C]
    FstpF(c, c.esp + 0x18u);  // 0020D50F fstp [esp+0x18]
    x87_push(c, double(F(0x83EB60u)));  // 0020D513 fld [0x0083EB60]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0020D519 movss xmm0, dword ptr [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 0020D51F fld [esp+0x18]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0020D523 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0020D525 fstp st0
    if (da > db) {  // 0020D527 jbe 0x0020D537
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 0020D529 subss xmm0, [0x0083EBCC]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0020D531 movss [esp+0x18], xmm0
    }
    LoadSS(c, 1, R32(0x83EBD0u));  // 0020D537 movss xmm1, dword ptr [0x0083EBD0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0020D542 jbe 0x0020D552
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBCCu);  // 0020D544 addss xmm0, [0x0083EBCC]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0020D54C movss [esp+0x18], xmm0
    }
    LoadSS(c, 1, R32(c.edi + 0x190u));  // 0020D552 movss xmm1, dword ptr [edi+0x190]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0020D55D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020DA1D;  // 0020D561 jnp 0x0020DA1D
    c.eax = R32(c.edi);  // 0020D567 mov eax, [edi]
    c.ecx = R32(c.eax + 0x254u);  // 0020D569 mov ecx, [eax+0x254]
    ua = c.ecx;
    c.xmm[2] = X86Xmm{};  // 0020D571 xorps xmm2, xmm2
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0020D574 movss [esp+0x20], xmm2
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 0020D57A movss [esp+0x1C], xmm2
    if (ua == 0) {  // 0020D580 jnz 0x0020D5A3
        c.edx = R32(0x987A90u);  // 0020D582 mov edx, [0x00987A90]
        Push(c, c.edx);  // 0020D588 push edx
        Push(c, c.eax);  // 0020D589 push eax
        CallAt(c, 0x002C4A00, 0x0020D58F);  // 0020D58A call 0x002C4A00
        c.ecx = R32(c.edi);  // 0020D58F mov ecx, [edi]
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 0020D591 movss xmm0, dword ptr [esp+0x20]
        c.xmm[2] = X86Xmm{};  // 0020D597 xorps xmm2, xmm2
        c.esp = c.esp + 0x8u;  // 0020D59A add esp, 0x08
        W32(c.ecx + 0x254u, c.eax);  // 0020D59D mov [ecx+0x254], eax
    }
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    c.edx = R32(c.edi);  // 0020D5A6 mov edx, [edi]
    c.ebx = R32(c.edx + 0x254u);  // 0020D5A8 mov ebx, [edx+0x254]
    if (fa > fb) {  // 0020D5AE jbe 0x0020D5DA
        LoadSS(c, 1, R32(c.edi + 0x188u));  // 0020D5B0 movss xmm1, dword ptr [edi+0x188]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0020D5B8 mulss xmm1, xmm0
        LoadSS(c, 0, R32(0x83ED08u));  // 0020D5BC movss xmm0, dword ptr [0x0083ED08]
        fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
        W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0020D5C7 movss [esp+0x20], xmm1
        if (!(fa > fb)) goto loc_0020D602;  // 0020D5CD jbe 0x0020D602
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0020D5CF movss [esp+0x20], xmm0
        c.xmm[1] = c.xmm[0];  // 0020D5D5 movaps xmm1, xmm0
        goto loc_0020D602;  // 0020D5D8 jmp 0x0020D602
    }
    LoadSS(c, 1, R32(c.edi + 0x18Cu));  // 0020D5DA movss xmm1, dword ptr [edi+0x18C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0020D5E2 mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x83ED08u));  // 0020D5E6 movss xmm0, dword ptr [0x0083ED08]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0020D5F1 movss [esp+0x1C], xmm1
    if (!(fa > fb)) goto loc_0020D602;  // 0020D5F7 jbe 0x0020D602
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0020D5F9 movss [esp+0x1C], xmm0
    c.xmm[1] = c.xmm[0];  // 0020D5FF movaps xmm1, xmm0
loc_0020D602:
    LoadSS(c, 0, R32(0x83EB20u));  // 0020D602 movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 3, R32(0x83EB4Cu));  // 0020D60A movss xmm3, dword ptr [0x0083EB4C]
    c.esi = uint32_t(R16(c.edi + 0x178u));  // 0020D612 movzx esi, word ptr [edi+0x178]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0020D619 subss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0020D61D movss xmm1, dword ptr [esp+0x20]
    fa = c.xmm[3].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0020D626 movss [esp+0x28], xmm0
    W32(0x928588u, c.ebx);  // 0020D62C mov [0x00928588], ebx
    if (fa > fb) {  // 0020D632 jbe 0x0020D637
        c.xmm[1] = c.xmm[2];  // 0020D634 movaps xmm1, xmm2
    }
    SetLow16(c.eax, uint32_t(R16(c.ebx + c.esi * 2 + 0x18u)));  // 0020D637 mov ax, word ptr [ebx+esi*2+0x18]
    ua = (c.eax & 0xFFFF);
    LoadSS(c, 0, R32(0x83EDC8u));  // 0020D63F movss xmm0, dword ptr [0x0083EDC8]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0020D647 movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0020D64D movss [esp+0x24], xmm1
    if (ua == 0) {  // 0020D653 jnz 0x0020D682
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 0020D658 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020D718;  // 0020D65C jnp 0x0020D718
        Push(c, c.ebx);  // 0020D662 push ebx
        c.eax = c.esi;  // 0020D663 mov eax, esi
        CallAt(c, 0x002C3ED0, 0x0020D66A);  // 0020D665 call 0x002C3ED0
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 0020D66A movss xmm1, dword ptr [esp+0x28]
        c.xmm[2] = X86Xmm{};  // 0020D670 xorps xmm2, xmm2
        LoadSS(c, 3, R32(0x83EB4Cu));  // 0020D673 movss xmm3, dword ptr [0x0083EB4C]
        c.esp = c.esp + 0x4u;  // 0020D67B add esp, 0x04
        c.ecx = c.eax;  // 0020D67E mov ecx, eax
        goto loc_0020D691;  // 0020D680 jmp 0x0020D691
    }
    c.ecx = (c.eax & 0xFFFF);  // 0020D682 movzx ecx, ax
    c.ecx = c.ecx + c.ecx * 2;  // 0020D685 lea ecx, [ecx+ecx*2]
    c.ecx = c.ecx << 4u;  // 0020D688 shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 0020D68B add ecx, 0x965CF0
loc_0020D691:
    if (c.esi == 0) {  // 0020D693 jnz 0x0020D6AC
        LoadSS(c, 0, R32(0x83EB20u));  // 0020D695 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0020D69D movss [esp+0x24], xmm0
        W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0020D6A3 movss [esp+0x2C], xmm2
        c.xmm[1] = c.xmm[0];  // 0020D6A9 movaps xmm1, xmm0
    }
    c.xmm[0] = c.xmm[1];  // 0020D6AC movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x24u);  // 0020D6AF subss xmm0, [ecx+0x24]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0020D6B4 movss [esp+0x24], xmm0
    c.eax = R32(c.esp + 0x24u);  // 0020D6BA mov eax, [esp+0x24]
    c.eax = c.eax & 0x7FFFFFFFu;  // 0020D6BE and eax, 0x7FFFFFFF
    W32(c.esp + 0x24u, c.eax);  // 0020D6C3 mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0020D6C7 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x2Cu);  // 0020D6CD mulss xmm0, [esp+0x2C]
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);  // 0020D6D6 movss [ecx+0x20], xmm1
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 0020D6DB movss [ecx+0x1C], xmm0
    if (fa > fb) {  // 0020D6E0 jbe 0x0020D6E9
        W32(c.ecx + 0x1Cu, c.xmm[2].u[0]);  // 0020D6E2 movss [ecx+0x1C], xmm2
        goto loc_0020D6FB;  // 0020D6E7 jmp 0x0020D6FB
    }
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 0020D6E9 movss xmm0, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 0020D6F1 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020D700;  // 0020D6F5 jp 0x0020D700
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0020D6F7 mulss xmm1, xmm3
loc_0020D6FB:
    W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 0020D6FB movss [ecx+0x24], xmm1
loc_0020D700:
    LoadSS(c, 0, R32(0x83EB20u));  // 0020D700 movss xmm0, dword ptr [0x0083EB20]
    W32(c.ecx + 0x28u, c.xmm[0].u[0]);  // 0020D708 movss [ecx+0x28], xmm0
    W16(c.ecx + 0x2u, uint16_t(0xFFFFu));  // 0020D70D mov word ptr [ecx+0x02], 0xFFFF
    W16(c.ecx, uint16_t(0x0u));  // 0020D713 mov word ptr [ecx], 0x00
loc_0020D718:
    Push(c, 0x3D4CCCCDu);  // 0020D718 push 0x3D4CCCCD
    c.eax = c.esi;  // 0020D71D mov eax, esi
    CallAt(c, 0x002CF220, 0x0020D724);  // 0020D71F call 0x002CF220
    Push(c, 0x0u);  // 0020D724 push 0x00
    Push(c, c.esi);  // 0020D726 push esi
    CallAt(c, 0x002BE5A0, 0x0020D72C);  // 0020D727 call 0x002BE5A0
    c.esp = c.esp + 0xCu;  // 0020D72C add esp, 0x0C
    c.edx = c.esi;  // 0020D72F mov edx, esi
    CallAt(c, 0x002AEBF0, 0x0020D736);  // 0020D731 call 0x002AEBF0
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0020D736 movss xmm1, dword ptr [esp+0x28]
    LoadSS(c, 3, R32(0x83EB4Cu));  // 0020D73C movss xmm3, dword ptr [0x0083EB4C]
    fa = c.xmm[3].f[0]; fb = c.xmm[1].f[0];
    c.esi = uint32_t(R16(c.edi + 0x17Cu));  // 0020D747 movzx esi, word ptr [edi+0x17C]
    c.xmm[2] = X86Xmm{};  // 0020D74E xorps xmm2, xmm2
    W32(0x928588u, c.ebx);  // 0020D751 mov [0x00928588], ebx
    if (fa > fb) {  // 0020D757 jbe 0x0020D75C
        c.xmm[1] = c.xmm[2];  // 0020D759 movaps xmm1, xmm2
    }
    SetLow16(c.eax, uint32_t(R16(c.ebx + c.esi * 2 + 0x18u)));  // 0020D75C mov ax, word ptr [ebx+esi*2+0x18]
    ua = (c.eax & 0xFFFF);
    LoadSS(c, 0, R32(0x83EDC8u));  // 0020D764 movss xmm0, dword ptr [0x0083EDC8]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0020D76C movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0020D772 movss [esp+0x24], xmm1
    if (ua == 0) {  // 0020D778 jnz 0x0020D7A7
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 0020D77D lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020D83E;  // 0020D781 jnp 0x0020D83E
        Push(c, c.ebx);  // 0020D787 push ebx
        c.eax = c.esi;  // 0020D788 mov eax, esi
        CallAt(c, 0x002C3ED0, 0x0020D78F);  // 0020D78A call 0x002C3ED0
        c.xmm[2] = X86Xmm{};  // 0020D78F xorps xmm2, xmm2
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 0020D792 movss xmm1, dword ptr [esp+0x28]
        LoadSS(c, 3, R32(0x83EB4Cu));  // 0020D798 movss xmm3, dword ptr [0x0083EB4C]
        c.esp = c.esp + 0x4u;  // 0020D7A0 add esp, 0x04
        c.ecx = c.eax;  // 0020D7A3 mov ecx, eax
        goto loc_0020D7B6;  // 0020D7A5 jmp 0x0020D7B6
    }
    c.ecx = (c.eax & 0xFFFF);  // 0020D7A7 movzx ecx, ax
    c.ecx = c.ecx + c.ecx * 2;  // 0020D7AA lea ecx, [ecx+ecx*2]
    c.ecx = c.ecx << 4u;  // 0020D7AD shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 0020D7B0 add ecx, 0x965CF0
loc_0020D7B6:
    if (c.esi == 0) {  // 0020D7B8 jnz 0x0020D7D1
        LoadSS(c, 0, R32(0x83EB20u));  // 0020D7BA movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0020D7C2 movss [esp+0x24], xmm0
        W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0020D7C8 movss [esp+0x2C], xmm2
        c.xmm[1] = c.xmm[0];  // 0020D7CE movaps xmm1, xmm0
    }
    c.xmm[0] = c.xmm[1];  // 0020D7D1 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x24u);  // 0020D7D4 subss xmm0, [ecx+0x24]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0020D7D9 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 0020D7DF mov edx, [esp+0x24]
    c.edx = c.edx & 0x7FFFFFFFu;  // 0020D7E3 and edx, 0x7FFFFFFF
    W32(c.esp + 0x24u, c.edx);  // 0020D7E9 mov [esp+0x24], edx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0020D7ED movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x2Cu);  // 0020D7F3 mulss xmm0, [esp+0x2C]
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);  // 0020D7FC movss [ecx+0x20], xmm1
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 0020D801 movss [ecx+0x1C], xmm0
    if (fa > fb) {  // 0020D806 jbe 0x0020D80F
        W32(c.ecx + 0x1Cu, c.xmm[2].u[0]);  // 0020D808 movss [ecx+0x1C], xmm2
        goto loc_0020D821;  // 0020D80D jmp 0x0020D821
    }
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 0020D80F movss xmm0, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 0020D817 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020D826;  // 0020D81B jp 0x0020D826
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0020D81D mulss xmm1, xmm3
loc_0020D821:
    W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 0020D821 movss [ecx+0x24], xmm1
loc_0020D826:
    LoadSS(c, 0, R32(0x83EB20u));  // 0020D826 movss xmm0, dword ptr [0x0083EB20]
    W32(c.ecx + 0x28u, c.xmm[0].u[0]);  // 0020D82E movss [ecx+0x28], xmm0
    W16(c.ecx + 0x2u, uint16_t(0xFFFFu));  // 0020D833 mov word ptr [ecx+0x02], 0xFFFF
    W16(c.ecx, uint16_t(0x0u));  // 0020D839 mov word ptr [ecx], 0x00
loc_0020D83E:
    Push(c, 0x3D4CCCCDu);  // 0020D83E push 0x3D4CCCCD
    c.eax = c.esi;  // 0020D843 mov eax, esi
    CallAt(c, 0x002CF220, 0x0020D84A);  // 0020D845 call 0x002CF220
    Push(c, 0x0u);  // 0020D84A push 0x00
    Push(c, c.esi);  // 0020D84C push esi
    CallAt(c, 0x002BE5A0, 0x0020D852);  // 0020D84D call 0x002BE5A0
    c.esp = c.esp + 0xCu;  // 0020D852 add esp, 0x0C
    c.edx = c.esi;  // 0020D855 mov edx, esi
    CallAt(c, 0x002AEBF0, 0x0020D85C);  // 0020D857 call 0x002AEBF0
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0020D85C movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 3, R32(0x83EB4Cu));  // 0020D862 movss xmm3, dword ptr [0x0083EB4C]
    fa = c.xmm[3].f[0]; fb = c.xmm[1].f[0];
    c.esi = uint32_t(R16(c.edi + 0x180u));  // 0020D86D movzx esi, word ptr [edi+0x180]
    c.xmm[2] = X86Xmm{};  // 0020D874 xorps xmm2, xmm2
    W32(0x928588u, c.ebx);  // 0020D877 mov [0x00928588], ebx
    if (fa > fb) {  // 0020D87D jbe 0x0020D882
        c.xmm[1] = c.xmm[2];  // 0020D87F movaps xmm1, xmm2
    }
    SetLow16(c.eax, uint32_t(R16(c.ebx + c.esi * 2 + 0x18u)));  // 0020D882 mov ax, word ptr [ebx+esi*2+0x18]
    ua = (c.eax & 0xFFFF);
    LoadSS(c, 0, R32(0x83EDC8u));  // 0020D88A movss xmm0, dword ptr [0x0083EDC8]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0020D892 movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0020D898 movss [esp+0x24], xmm1
    if (ua == 0) {  // 0020D89E jnz 0x0020D8CD
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 0020D8A3 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020D963;  // 0020D8A7 jnp 0x0020D963
        Push(c, c.ebx);  // 0020D8AD push ebx
        c.eax = c.esi;  // 0020D8AE mov eax, esi
        CallAt(c, 0x002C3ED0, 0x0020D8B5);  // 0020D8B0 call 0x002C3ED0
        c.xmm[2] = X86Xmm{};  // 0020D8B5 xorps xmm2, xmm2
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 0020D8B8 movss xmm1, dword ptr [esp+0x28]
        LoadSS(c, 3, R32(0x83EB4Cu));  // 0020D8BE movss xmm3, dword ptr [0x0083EB4C]
        c.esp = c.esp + 0x4u;  // 0020D8C6 add esp, 0x04
        c.ecx = c.eax;  // 0020D8C9 mov ecx, eax
        goto loc_0020D8DC;  // 0020D8CB jmp 0x0020D8DC
    }
    c.ecx = (c.eax & 0xFFFF);  // 0020D8CD movzx ecx, ax
    c.ecx = c.ecx + c.ecx * 2;  // 0020D8D0 lea ecx, [ecx+ecx*2]
    c.ecx = c.ecx << 4u;  // 0020D8D3 shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 0020D8D6 add ecx, 0x965CF0
loc_0020D8DC:
    if (c.esi == 0) {  // 0020D8DE jnz 0x0020D8F7
        LoadSS(c, 0, R32(0x83EB20u));  // 0020D8E0 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0020D8E8 movss [esp+0x24], xmm0
        W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0020D8EE movss [esp+0x2C], xmm2
        c.xmm[1] = c.xmm[0];  // 0020D8F4 movaps xmm1, xmm0
    }
    c.xmm[0] = c.xmm[1];  // 0020D8F7 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x24u);  // 0020D8FA subss xmm0, [ecx+0x24]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0020D8FF movss [esp+0x24], xmm0
    c.eax = R32(c.esp + 0x24u);  // 0020D905 mov eax, [esp+0x24]
    c.eax = c.eax & 0x7FFFFFFFu;  // 0020D909 and eax, 0x7FFFFFFF
    W32(c.esp + 0x24u, c.eax);  // 0020D90E mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0020D912 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x2Cu);  // 0020D918 mulss xmm0, [esp+0x2C]
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);  // 0020D921 movss [ecx+0x20], xmm1
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 0020D926 movss [ecx+0x1C], xmm0
    if (fa > fb) {  // 0020D92B jbe 0x0020D934
        W32(c.ecx + 0x1Cu, c.xmm[2].u[0]);  // 0020D92D movss [ecx+0x1C], xmm2
        goto loc_0020D946;  // 0020D932 jmp 0x0020D946
    }
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 0020D934 movss xmm0, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 0020D93C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020D94B;  // 0020D940 jp 0x0020D94B
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0020D942 mulss xmm1, xmm3
loc_0020D946:
    W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 0020D946 movss [ecx+0x24], xmm1
loc_0020D94B:
    LoadSS(c, 0, R32(0x83EB20u));  // 0020D94B movss xmm0, dword ptr [0x0083EB20]
    W32(c.ecx + 0x28u, c.xmm[0].u[0]);  // 0020D953 movss [ecx+0x28], xmm0
    W16(c.ecx + 0x2u, uint16_t(0xFFFFu));  // 0020D958 mov word ptr [ecx+0x02], 0xFFFF
    W16(c.ecx, uint16_t(0x0u));  // 0020D95E mov word ptr [ecx], 0x00
loc_0020D963:
    Push(c, 0x3D4CCCCDu);  // 0020D963 push 0x3D4CCCCD
    c.eax = c.esi;  // 0020D968 mov eax, esi
    CallAt(c, 0x002CF220, 0x0020D96F);  // 0020D96A call 0x002CF220
    Push(c, 0x0u);  // 0020D96F push 0x00
    Push(c, c.esi);  // 0020D971 push esi
    CallAt(c, 0x002BE5A0, 0x0020D977);  // 0020D972 call 0x002BE5A0
    c.esp = c.esp + 0xCu;  // 0020D977 add esp, 0x0C
    c.edx = c.esi;  // 0020D97A mov edx, esi
    CallAt(c, 0x002AEBF0, 0x0020D981);  // 0020D97C call 0x002AEBF0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0020D981 movss xmm0, dword ptr [esp+0x18]
    W32(c.edi + 0x190u, c.xmm[0].u[0]);  // 0020D987 movss [edi+0x190], xmm0
    c.eax = R32(0x950BCCu);  // 0020D98F mov eax, [0x00950BCC]
    if (c.eax == 0) goto loc_0020DA88;  // 0020D996 jz 0x0020DA88
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0020D99C fld [esp+0x1C]
    c.edi = R32(c.edi);  // 0020D9A0 mov edi, [edi]
    LoadSS(c, 0, R32(c.edi + 0x140u));  // 0020D9A2 movss xmm0, dword ptr [edi+0x140]
    c.esp = c.esp - 0x20u;  // 0020D9AA sub esp, 0x20
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0020D9AD fstp [esp+0x18]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0020D9B1 movss [esp+0x50], xmm0
    x87_push(c, double(F(c.esp + 0x48u)));  // 0020D9B7 fld [esp+0x48]
    LoadSS(c, 0, R32(c.edi + 0x144u));  // 0020D9BB movss xmm0, dword ptr [edi+0x144]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0020D9C3 fstp [esp+0x10]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0020D9C7 movss [esp+0x54], xmm0
    x87_push(c, double(F(c.esp + 0x40u)));  // 0020D9CD fld [esp+0x40]
    LoadSS(c, 0, R32(c.edi + 0x148u));  // 0020D9D1 movss xmm0, dword ptr [edi+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EEACu);  // 0020D9D9 addss xmm0, [0x0083EEAC]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0020D9E1 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x38u)));  // 0020D9E5 fld [esp+0x38]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0020D9E9 movss [esp+0x58], xmm0
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0020D9EF fstp [esp]
    Push(c, 0x83D3D0u);  // 0020D9F2 push 0x83D3D0
    CallAt(c, 0x002A93D0, 0x0020D9FC);  // 0020D9F7 call 0x002A93D0
    Push(c, 0x1u);  // 0020D9FC push 0x01
    Push(c, c.eax);  // 0020D9FE push eax
    c.ecx = c.esp + 0x5Cu;  // 0020D9FF lea ecx, [esp+0x5C]
    Push(c, 0x3ECCCCCDu);  // 0020DA03 push 0x3ECCCCCD
    Push(c, c.ecx);  // 0020DA08 push ecx
    c.edi = 0x82EB9Cu;  // 0020DA09 mov edi, 0x82EB9C
    CallAt(c, 0x002B30D0, 0x0020DA13);  // 0020DA0E call 0x002B30D0
    c.esp = c.esp + 0x34u;  // 0020DA13 add esp, 0x34
    c.edi = Pop(c);  // 0020DA16 pop edi
    c.esi = Pop(c);  // 0020DA17 pop esi
    c.ebx = Pop(c);  // 0020DA18 pop ebx
    c.esp = c.ebp;  // 0020DA19 mov esp, ebp
    c.ebp = Pop(c);  // 0020DA1B pop ebp
    return Ret(c);  // 0020DA1C ret
loc_0020DA1D:
    c.eax = R32(0x950BCCu);  // 0020DA1D mov eax, [0x00950BCC]
    if (c.eax == 0) goto loc_0020DA88;  // 0020DA24 jz 0x0020DA88
    c.edi = R32(c.edi);  // 0020DA26 mov edi, [edi]
    x87_push(c, double(F(c.esp + 0x18u)));  // 0020DA28 fld [esp+0x18]
    LoadSS(c, 0, R32(c.edi + 0x140u));  // 0020DA2C movss xmm0, dword ptr [edi+0x140]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0020DA34 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.edi + 0x144u));  // 0020DA3A movss xmm0, dword ptr [edi+0x144]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0020DA42 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.edi + 0x148u));  // 0020DA48 movss xmm0, dword ptr [edi+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EEACu);  // 0020DA50 addss xmm0, [0x0083EEAC]
    c.esp = c.esp - 0x8u;  // 0020DA58 sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0020DA5B fstp [esp]
    Push(c, 0x83D3C8u);  // 0020DA5E push 0x83D3C8
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0020DA63 movss [esp+0x44], xmm0
    CallAt(c, 0x002A93D0, 0x0020DA6E);  // 0020DA69 call 0x002A93D0
    Push(c, 0x1u);  // 0020DA6E push 0x01
    Push(c, c.eax);  // 0020DA70 push eax
    c.edx = c.esp + 0x44u;  // 0020DA71 lea edx, [esp+0x44]
    Push(c, 0x3ECCCCCDu);  // 0020DA75 push 0x3ECCCCCD
    Push(c, c.edx);  // 0020DA7A push edx
    c.edi = 0x82EB9Cu;  // 0020DA7B mov edi, 0x82EB9C
    CallAt(c, 0x002B30D0, 0x0020DA85);  // 0020DA80 call 0x002B30D0
    c.esp = c.esp + 0x1Cu;  // 0020DA85 add esp, 0x1C
loc_0020DA88:
    c.edi = Pop(c);  // 0020DA88 pop edi
    c.esi = Pop(c);  // 0020DA89 pop esi
    c.ebx = Pop(c);  // 0020DA8A pop ebx
    c.esp = c.ebp;  // 0020DA8B mov esp, ebp
    c.ebp = Pop(c);  // 0020DA8D pop ebp
    return Ret(c);  // 0020DA8E ret
}

// ActorMove_StepSlideMove (0020ED10): the actor's slide move with a step up: the move tried on the ground, then from a step (18) higher and down again; the better one kept, the velocity laid on the ground's plane
void ActorMove_StepSlideMove(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 0020ED10 push ebp
    c.ebp = c.esp;  // 0020ED11 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0020ED13 and esp, 0xFFFFFFF0
    c.eax = 0x18E4u;  // 0020ED16 mov eax, 0x18E4
    CallAt(c, 0x001F0FB0, 0x0020ED20);  // 0020ED1B call 0x001F0FB0
    c.eax = R32(0x95F450u);  // 0020ED20 mov eax, [0x0095F450]
    LoadSS(c, 0, R32(c.eax));  // 0020ED25 movss xmm0, dword ptr [eax]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0020ED29 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0020ED2F movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0020ED34 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0020ED3A movss xmm0, dword ptr [eax+0x08]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0020ED3F movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 0020ED45 movss xmm0, dword ptr [eax+0x10]
    Push(c, c.ebx);  // 0020ED4A push ebx
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0020ED4B movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 0020ED51 movss xmm0, dword ptr [eax+0x14]
    Push(c, c.esi);  // 0020ED56 push esi
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0020ED57 movss [esp+0x80], xmm0
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 0020ED60 movss xmm0, dword ptr [eax+0x18]
    c.eax = R32(c.ebp + 0x8u);  // 0020ED65 mov eax, [ebp+0x08]
    Push(c, c.edi);  // 0020ED68 push edi
    c.edi = 0u;  // 0020ED69 xor edi, edi
    Push(c, c.eax);  // 0020ED6B push eax
    W32(c.esp + 0xC4u, c.edi);  // 0020ED6C mov [esp+0xC4], edi
    W32(c.esp + 0xC8u, c.edi);  // 0020ED73 mov [esp+0xC8], edi
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0020ED7A movss [esp+0x8C], xmm0
    CallAt(c, 0x0020AE40, 0x0020ED88);  // 0020ED83 call 0x0020AE40
    c.esp = c.esp + 0x4u;  // 0020ED88 add esp, 0x04
    if (c.eax == c.edi) goto loc_0020F39B;  // 0020ED8D jz 0x0020F39B
    if (c.eax == 0x2u) goto loc_0020F17D;  // 0020ED96 jz 0x0020F17D
    c.edx = R32(0x95F450u);  // 0020ED9C mov edx, [0x0095F450]
    LoadSS(c, 0, R32(c.edx + 0x18u));  // 0020EDA2 movss xmm0, dword ptr [edx+0x18]
    if (!(c.xmm[0].f[0] > F(0x83EAFCu))) goto loc_0020EE4F;  // 0020EDAE jbe 0x0020EE4F
    if (R32(0x98A4E4u) != c.edi) goto loc_0020EE4F;  // 0020EDBA jnz 0x0020EE4F
    c.ecx = R32(0x98A54Cu);  // 0020EDC0 mov ecx, [0x0098A54C]
    c.eax = R32(c.edx + 0x44u);  // 0020EDC6 mov eax, [edx+0x44]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0020EDC9 movss xmm0, dword ptr [esp+0x30]
    Push(c, c.ecx);  // 0020EDCF push ecx
    Push(c, c.eax);  // 0020EDD0 push eax
    c.ecx = c.esp + 0x48u;  // 0020EDD1 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0020EDD5 push ecx
    c.eax = c.edx + 0x70u;  // 0020EDD6 lea eax, [edx+0x70]
    Push(c, c.eax);  // 0020EDD9 push eax
    c.edx = c.edx + 0x60u;  // 0020EDDA add edx, 0x60
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0020EDDD movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0020EDE3 movss xmm0, dword ptr [esp+0x44]
    Push(c, c.edx);  // 0020EDE9 push edx
    c.ecx = c.esp + 0x44u;  // 0020EDEA lea ecx, [esp+0x44]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0020EDEE movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0020EDF4 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB00u);  // 0020EDFA subss xmm0, [0x0083EB00]
    Push(c, c.ecx);  // 0020EE02 push ecx
    c.edx = c.esp + 0xA8u;  // 0020EE03 lea edx, [esp+0xA8]
    Push(c, c.edx);  // 0020EE0A push edx
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0020EE0B movss [esp+0x64], xmm0
    CallAt(c, 0x002601A0, 0x0020EE16);  // 0020EE11 call 0x002601A0
    LoadSS(c, 0, R32(c.esp + 0xCCu));  // 0020EE16 movss xmm0, dword ptr [esp+0xCC]
    c.esp = c.esp + 0x1Cu;  // 0020EE1F add esp, 0x1C
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 0020EE29 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020F39B;  // 0020EE2D jnp 0x0020F39B
    LoadSS(c, 0, R32(0x83ED28u));  // 0020EE33 movss xmm0, dword ptr [0x0083ED28]
    if (c.xmm[0].f[0] > F(c.esp + 0xA8u)) goto loc_0020F39B;  // 0020EE43 jnbe 0x0020F39B
    c.edx = R32(0x95F450u);  // 0020EE49 mov edx, [0x0095F450]
loc_0020EE4F:
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0020EE4F movss xmm0, dword ptr [esp+0x30]
    c.ecx = R32(c.edx + 0x44u);  // 0020EE55 mov ecx, [edx+0x44]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0020EE58 movss [esp+0x70], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0020EE5E movss xmm0, dword ptr [esp+0x34]
    c.eax = c.ecx;  // 0020EE64 mov eax, ecx
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0020EE66 movss [esp+0x74], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0020EE6C movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB00u);  // 0020EE72 addss xmm0, [0x0083EB00]
    c.eax = c.eax & 0xFFFu;  // 0020EE7A and eax, 0xFFF
    c.esi = 0u;  // 0020EE7F xor esi, esi
    ua = c.eax; ub = 0x540u;
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0020EE86 movss [esp+0x78], xmm0
    if (int32_t(ua) >= int32_t(ub)) goto loc_0020F0CA;  // 0020EE8C jnl 0x0020F0CA
    c.ebx = c.ecx;  // 0020EE92 mov ebx, ecx
    c.ebx = c.ebx >> 12u;  // 0020EE94 shr ebx, 0x0C
    if (c.ebx != R32(c.eax * 8 + 0x97A96Cu)) goto loc_0020F0CA;  // 0020EE9E jnz 0x0020F0CA
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 0020EEA4 mov esi, [eax*8+0x97A968]
    if (c.esi == c.edi) goto loc_0020F0CA;  // 0020EEAD jz 0x0020F0CA
    if (R32(c.esi + 0x450u) == c.edi) goto loc_0020F0CA;  // 0020EEB9 jz 0x0020F0CA
    if (R32(c.esi + 0x454u) == c.edi) goto loc_0020F0CA;  // 0020EEC5 jz 0x0020F0CA
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0020EECB movaps xmm2, [esp+0x70]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0020EED0 movaps xmm0, [esp+0x30]
    c.edi = c.edx + 0x70u;  // 0020EED5 lea edi, [edx+0x70]
    c.eax = c.edi;  // 0020EED8 mov eax, edi
    c.ecx = R32(c.eax);  // 0020EEDA mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 0020EEDC mov [esp+0x50], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0020EEE0 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 0020EEE3 mov [esp+0x54], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0020EEE7 mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0020EEEA mov eax, [eax+0x0C]
    W32(c.esp + 0x58u, c.ecx);  // 0020EEED mov [esp+0x58], ecx
    c.ebx = c.edx + 0x60u;  // 0020EEF1 lea ebx, [edx+0x60]
    W32(c.esp + 0x5Cu, c.eax);  // 0020EEF4 mov [esp+0x5C], eax
    c.ecx = c.ebx;  // 0020EEF8 mov ecx, ebx
    c.eax = R32(c.ecx);  // 0020EEFA mov eax, [ecx]
    W32(c.esp + 0x10u, c.eax);  // 0020EEFC mov [esp+0x10], eax
    c.eax = R32(c.ecx + 0x4u);  // 0020EF00 mov eax, [ecx+0x04]
    c.xmm[1] = c.xmm[0];  // 0020EF03 movaps xmm1, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 0020EF06 maxps xmm0, xmm2
    W32(c.esp + 0x14u, c.eax);  // 0020EF09 mov [esp+0x14], eax
    c.eax = R32(c.ecx + 0x8u);  // 0020EF0D mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0020EF10 mov ecx, [ecx+0x0C]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 0020EF13 minps xmm1, xmm2
    LoadSS(c, 2, R32(0x83EB24u));  // 0020EF16 movss xmm2, dword ptr [0x0083EB24]
    c.xmm[3] = c.xmm[0];  // 0020EF1E movaps xmm3, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0020EF21 movaps xmm0, [esp+0x50]
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0020EF26 shufps xmm2, xmm2, 0x00
    W32(c.esp + 0x18u, c.eax);  // 0020EF2A mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.ecx);  // 0020EF2E mov [esp+0x1C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0020EF32 movaps xmm4, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a + b; } }  // 0020EF37 addps xmm4, xmm0
    c.xmm[0] = c.xmm[4];  // 0020EF3A movaps xmm0, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0020EF3D mulps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.ebx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0020EF40 movaps xmm2, [ebx]
    c.xmm[4] = c.xmm[0];  // 0020EF43 movaps xmm4, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 0020EF46 subps xmm4, xmm2
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0020EF49 movaps xmm2, [edi]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 0020EF4C subps xmm2, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 0020EF4F maxps xmm2, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0020EF52 movaps [esp+0x60], xmm2
    LoadSS(c, 2, R32(c.esp + 0x60u));  // 0020EF57 movss xmm2, dword ptr [esp+0x60]
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 0020EF5D movss xmm0, dword ptr [esp+0x68]
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 0020EF66 jbe 0x0020EF70
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0020EF68 movss [esp+0x2C], xmm0
        goto loc_0020EF79;  // 0020EF6E jmp 0x0020EF79
    }
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0020EF70 movss [esp+0x2C], xmm2
    c.xmm[0] = c.xmm[2];  // 0020EF76 movaps xmm0, xmm2
loc_0020EF79:
    c.xmm[2] = X86Xmm{};  // 0020EF79 xorps xmm2, xmm2
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0020EF7C movss [esp+0x18], xmm2
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0020EF82 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0020EF88 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0020EF8E movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0020EF94 movaps xmm2, [esp+0x10]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 0020EF99 subps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0020EF9C movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EBA8u);  // 0020EF9F mulss xmm2, [0x0083EBA8]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0020EFA7 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0020EFAD movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0020EFB3 movss [esp+0x10], xmm0
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0020EFB9 movss [esp+0x18], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0020EFBF movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(0x82E3C0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0020EFC4 movaps xmm2, [0x0082E3C0]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 0020EFCB addps xmm3, xmm0
    c.xmm[0] = c.xmm[3];  // 0020EFCE movaps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esi + 0x440u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0020EFD1 movaps xmm3, [esi+0x440]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0020EFD8 movaps [esp+0x50], xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0020EFDD subps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esi + 0x430u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0020EFE0 movaps xmm3, [esi+0x430]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 0020EFE7 subps xmm3, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 0020EFEA maxps xmm3, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) c.xmm[3].u[i] = sse_cmp(c.xmm[3].f[i], v.f[i], 1); }  // 0020EFED cmpps xmm3, xmm2, 0x01
    { c.eax = (uint32_t)((c.xmm[3].u[0] >> 31) | (c.xmm[3].u[1] >> 31) << 1 | (c.xmm[3].u[2] >> 31) << 2 | (c.xmm[3].u[3] >> 31) << 3); }  // 0020EFF1 movmskps eax, xmm3
    c.eax = c.eax & 0x7u;  // 0020EFF4 and eax, 0x07
    ua = (c.eax & 0xFF); ub = 0x7u;
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0020EFF9 movaps [esp+0x60], xmm1
    if (ua == ub) {  // 0020EFFE jnz 0x0020F0A1
        c.eax = 0u;  // 0020F004 xor eax, eax
        W32(c.esp + 0x18E4u, c.eax);  // 0020F006 mov [esp+0x18E4], eax
        W32(c.esp + 0x8D4u, c.eax);  // 0020F00D mov [esp+0x8D4], eax
        c.eax = c.esp + 0x8E0u;  // 0020F014 lea eax, [esp+0x8E0]
        Push(c, c.eax);  // 0020F01B push eax
        c.eax = R32(c.esi + 0x450u);  // 0020F01C mov eax, [esi+0x450]
        Push(c, c.eax);  // 0020F022 push eax
        c.ecx = c.esp + 0x8E8u;  // 0020F023 lea ecx, [esp+0x8E8]
        W32(c.esp + 0x18E8u, c.ecx);  // 0020F02A mov [esp+0x18E8], ecx
        c.ecx = R32(0x98A54Cu);  // 0020F031 mov ecx, [0x0098A54C]
        c.edx = c.esp + 0xD8u;  // 0020F037 lea edx, [esp+0xD8]
        Push(c, c.ecx);  // 0020F03E push ecx
        c.ecx = R32(c.esi + 0x454u);  // 0020F03F mov ecx, [esi+0x454]
        W32(c.esp + 0x8DCu, c.edx);  // 0020F045 mov [esp+0x8DC], edx
        c.edx = c.esp + 0x5Cu;  // 0020F04C lea edx, [esp+0x5C]
        Push(c, c.edx);  // 0020F050 push edx
        c.eax = c.esp + 0x70u;  // 0020F051 lea eax, [esp+0x70]
        Push(c, c.eax);  // 0020F055 push eax
        c.eax = c.esp + 0xE4u;  // 0020F056 lea eax, [esp+0xE4]
        CallAt(c, 0x002C6630, 0x0020F062);  // 0020F05D call 0x002C6630
        c.ecx = R32(0x98A54Cu);  // 0020F062 mov ecx, [0x0098A54C]
        c.eax = R32(c.esi + 0x224u);  // 0020F068 mov eax, [esi+0x224]
        Push(c, c.ecx);  // 0020F06E push ecx
        Push(c, c.eax);  // 0020F06F push eax
        c.edx = c.esp + 0x8Cu;  // 0020F070 lea edx, [esp+0x8C]
        Push(c, c.edx);  // 0020F077 push edx
        Push(c, c.edi);  // 0020F078 push edi
        Push(c, c.ebx);  // 0020F079 push ebx
        c.eax = c.esp + 0x58u;  // 0020F07A lea eax, [esp+0x58]
        Push(c, c.eax);  // 0020F07E push eax
        c.ecx = c.esp + 0xBCu;  // 0020F07F lea ecx, [esp+0xBC]
        Push(c, c.ecx);  // 0020F086 push ecx
        c.edx = c.esp + 0x100u;  // 0020F087 lea edx, [esp+0x100]
        Push(c, c.edx);  // 0020F08E push edx
        c.eax = c.esp + 0x914u;  // 0020F08F lea eax, [esp+0x914]
        Push(c, c.eax);  // 0020F096 push eax
        CallAt(c, 0x002E95B0, 0x0020F09C);  // 0020F097 call 0x002E95B0
        c.esp = c.esp + 0x38u;  // 0020F09C add esp, 0x38
        goto loc_0020F0FB;  // 0020F09F jmp 0x0020F0FB
    }
    c.ecx = R32(0x98A54Cu);  // 0020F0A1 mov ecx, [0x0098A54C]
    c.edx = R32(c.edx + 0x44u);  // 0020F0A7 mov edx, [edx+0x44]
    Push(c, c.ecx);  // 0020F0AA push ecx
    Push(c, c.edx);  // 0020F0AB push edx
    c.eax = c.esp + 0x78u;  // 0020F0AC lea eax, [esp+0x78]
    Push(c, c.eax);  // 0020F0B0 push eax
    Push(c, c.edi);  // 0020F0B1 push edi
    Push(c, c.ebx);  // 0020F0B2 push ebx
    c.ecx = c.esp + 0x44u;  // 0020F0B3 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0020F0B7 push ecx
    c.edx = c.esp + 0xA8u;  // 0020F0B8 lea edx, [esp+0xA8]
    Push(c, c.edx);  // 0020F0BF push edx
    CallAt(c, 0x002601A0, 0x0020F0C5);  // 0020F0C0 call 0x002601A0
    c.esp = c.esp + 0x1Cu;  // 0020F0C5 add esp, 0x1C
    goto loc_0020F0FB;  // 0020F0C8 jmp 0x0020F0FB
loc_0020F0CA:
    c.eax = R32(0x98A54Cu);  // 0020F0CA mov eax, [0x0098A54C]
    Push(c, c.edi);  // 0020F0CF push edi
    Push(c, c.edi);  // 0020F0D0 push edi
    Push(c, c.edi);  // 0020F0D1 push edi
    Push(c, c.edi);  // 0020F0D2 push edi
    Push(c, 0x1u);  // 0020F0D3 push 0x01
    Push(c, c.eax);  // 0020F0D5 push eax
    Push(c, c.ecx);  // 0020F0D6 push ecx
    c.ecx = c.esp + 0x8Cu;  // 0020F0D7 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 0020F0DE push ecx
    c.eax = c.edx + 0x70u;  // 0020F0DF lea eax, [edx+0x70]
    Push(c, c.eax);  // 0020F0E2 push eax
    c.edx = c.edx + 0x60u;  // 0020F0E3 add edx, 0x60
    Push(c, c.edx);  // 0020F0E6 push edx
    c.ecx = c.esp + 0xB8u;  // 0020F0E7 lea ecx, [esp+0xB8]
    Push(c, c.ecx);  // 0020F0EE push ecx
    c.ebx = c.esp + 0x5Cu;  // 0020F0EF lea ebx, [esp+0x5C]
    CallAt(c, 0x002E9AF0, 0x0020F0F8);  // 0020F0F3 call 0x002E9AF0
    c.esp = c.esp + 0x2Cu;  // 0020F0F8 add esp, 0x2C
loc_0020F0FB:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xCCu)));  // 0020F0FB mov al, byte ptr [esp+0xCC]
    if ((c.eax & 0xFF) != 0) goto loc_0020F39B;  // 0020F104 jnz 0x0020F39B
    c.eax = R32(0x95F450u);  // 0020F10A mov eax, [0x0095F450]
    LoadSS(c, 0, R32(c.esp + 0x90u));  // 0020F10F movss xmm0, dword ptr [esp+0x90]
    c.edx = R32(c.ebp + 0x8u);  // 0020F118 mov edx, [ebp+0x08]
    W32(c.eax + 0x10Cu, 0x0u);  // 0020F11B mov dword ptr [eax+0x10C], 0x00
    W32(c.eax, c.xmm[0].u[0]);  // 0020F125 movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x94u));  // 0020F129 movss xmm0, dword ptr [esp+0x94]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0020F132 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x98u));  // 0020F137 movss xmm0, dword ptr [esp+0x98]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0020F140 movss [eax+0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x80u));  // 0020F145 movss xmm0, dword ptr [esp+0x80]
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 0020F14E movss [eax+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 0020F153 movss xmm0, dword ptr [esp+0x84]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 0020F15C movss [eax+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 0020F161 movss xmm0, dword ptr [esp+0x88]
    Push(c, c.edx);  // 0020F16A push edx
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 0020F16B movss [eax+0x18], xmm0
    CallAt(c, 0x0020AE40, 0x0020F175);  // 0020F170 call 0x0020AE40
    c.esp = c.esp + 0x4u;  // 0020F175 add esp, 0x04
    if (c.eax != 0x2u) goto loc_0020F186;  // 0020F17B jnz 0x0020F186
loc_0020F17D:
    c.eax = 0u;  // 0020F17D xor eax, eax
    c.edi = Pop(c);  // 0020F17F pop edi
    c.esi = Pop(c);  // 0020F180 pop esi
    c.ebx = Pop(c);  // 0020F181 pop ebx
    c.esp = c.ebp;  // 0020F182 mov esp, ebp
    c.ebp = Pop(c);  // 0020F184 pop ebp
    return Ret(c);  // 0020F185 ret
loc_0020F186:
    c.edi = R32(0x95F450u);  // 0020F186 mov edi, [0x0095F450]
    LoadSS(c, 0, R32(c.edi));  // 0020F18C movss xmm0, dword ptr [edi]
    LoadSS(c, 1, R32(c.edi + 0x8u));  // 0020F190 movss xmm1, dword ptr [edi+0x08]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0020F195 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 0020F19B movss xmm0, dword ptr [edi+0x04]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0020F1A0 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0020F1A6 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x98u);  // 0020F1AC subss xmm0, [esp+0x98]
    c.edx = 0u;  // 0020F1B5 xor edx, edx
    ua = c.esi; ub = c.edx;
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0020F1B9 addss xmm0, xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0020F1BD movss [esp+0x48], xmm0
    if (ua == ub) goto loc_0020F30F;  // 0020F1C3 jz 0x0020F30F
    c.eax = R32(c.esi + 0x450u);  // 0020F1C9 mov eax, [esi+0x450]
    if (c.eax == c.edx) goto loc_0020F30F;  // 0020F1D1 jz 0x0020F30F
    c.ecx = R32(c.esi + 0x454u);  // 0020F1D7 mov ecx, [esi+0x454]
    if (c.ecx == c.edx) goto loc_0020F30F;  // 0020F1DF jz 0x0020F30F
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0020F1E5 movss xmm1, dword ptr [esp+0x2C]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0020F1EB movaps xmm3, [esp+0x40]
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0020F1F0 movaps xmm2, [edi]
    c.xmm[4] = X86Xmm{};  // 0020F1F3 xorps xmm4, xmm4
    c.xmm[0] = c.xmm[2];  // 0020F1F6 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 0020F1F9 maxps xmm0, xmm3
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 0020F1FC minps xmm2, xmm3
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0020F1FF movss [esp+0x1C], xmm1
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0020F205 movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0020F20B movss [esp+0x10], xmm1
    c.xmm[3] = c.xmm[1];  // 0020F211 movaps xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83EBA8u);  // 0020F214 mulss xmm3, [0x0083EBA8]
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0020F21C movss [esp+0x18], xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0020F222 movaps xmm4, [esp+0x10]
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 0020F227 movss [esp+0x18], xmm3
    { uint32_t ea = (uint32_t)(c.esi + 0x440u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0020F22D movaps xmm3, [esi+0x440]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0020F234 movss [esp+0x1C], xmm1
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0020F23A movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0020F240 movss [esp+0x10], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0020F246 movaps xmm1, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0020F24B addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x82E3C0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0020F24E movaps xmm1, [0x0082E3C0]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0020F255 movaps [esp+0x50], xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0020F25A subps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esi + 0x430u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0020F25D movaps xmm3, [esi+0x430]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 0020F264 subps xmm2, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 0020F267 subps xmm3, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 0020F26A maxps xmm3, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[3].u[i] = sse_cmp(c.xmm[3].f[i], v.f[i], 1); }  // 0020F26D cmpps xmm3, xmm1, 0x01
    { c.ebx = (uint32_t)((c.xmm[3].u[0] >> 31) | (c.xmm[3].u[1] >> 31) << 1 | (c.xmm[3].u[2] >> 31) << 2 | (c.xmm[3].u[3] >> 31) << 3); }  // 0020F271 movmskps ebx, xmm3
    c.ebx = c.ebx & 0x7u;  // 0020F274 and ebx, 0x07
    ua = (c.ebx & 0xFF); ub = 0x7u;
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0020F27A movaps [esp+0x60], xmm2
    if (ua != ub) goto loc_0020F30F;  // 0020F27F jnz 0x0020F30F
    W32(c.esp + 0x18E4u, c.edx);  // 0020F285 mov [esp+0x18E4], edx
    W32(c.esp + 0x8D4u, c.edx);  // 0020F28C mov [esp+0x8D4], edx
    c.edx = c.esp + 0x8E0u;  // 0020F293 lea edx, [esp+0x8E0]
    Push(c, c.edx);  // 0020F29A push edx
    Push(c, c.eax);  // 0020F29B push eax
    c.eax = R32(0x98A54Cu);  // 0020F29C mov eax, [0x0098A54C]
    Push(c, c.eax);  // 0020F2A1 push eax
    c.edx = c.esp + 0x5Cu;  // 0020F2A2 lea edx, [esp+0x5C]
    c.esi = c.esp + 0x8ECu;  // 0020F2A6 lea esi, [esp+0x8EC]
    Push(c, c.edx);  // 0020F2AD push edx
    c.eax = c.esp + 0x70u;  // 0020F2AE lea eax, [esp+0x70]
    W32(c.esp + 0x18F0u, c.esi);  // 0020F2B2 mov [esp+0x18F0], esi
    Push(c, c.eax);  // 0020F2B9 push eax
    c.esi = c.esp + 0xE4u;  // 0020F2BA lea esi, [esp+0xE4]
    c.eax = c.esp + 0xE4u;  // 0020F2C1 lea eax, [esp+0xE4]
    W32(c.esp + 0x8E4u, c.esi);  // 0020F2C8 mov [esp+0x8E4], esi
    CallAt(c, 0x002C6630, 0x0020F2D4);  // 0020F2CF call 0x002C6630
    c.ecx = R32(0x98A54Cu);  // 0020F2D4 mov ecx, [0x0098A54C]
    c.edx = R32(c.edi + 0x44u);  // 0020F2DA mov edx, [edi+0x44]
    Push(c, c.ecx);  // 0020F2DD push ecx
    Push(c, c.edx);  // 0020F2DE push edx
    c.eax = c.esp + 0x5Cu;  // 0020F2DF lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0020F2E3 push eax
    c.ecx = c.edi + 0x70u;  // 0020F2E4 lea ecx, [edi+0x70]
    Push(c, c.ecx);  // 0020F2E7 push ecx
    c.edx = c.edi + 0x60u;  // 0020F2E8 lea edx, [edi+0x60]
    Push(c, c.edx);  // 0020F2EB push edx
    Push(c, c.edi);  // 0020F2EC push edi
    c.eax = c.esp + 0xBCu;  // 0020F2ED lea eax, [esp+0xBC]
    Push(c, c.eax);  // 0020F2F4 push eax
    c.ecx = c.esp + 0x100u;  // 0020F2F5 lea ecx, [esp+0x100]
    Push(c, c.ecx);  // 0020F2FC push ecx
    c.edx = c.esp + 0x914u;  // 0020F2FD lea edx, [esp+0x914]
    Push(c, c.edx);  // 0020F304 push edx
    CallAt(c, 0x002E95B0, 0x0020F30A);  // 0020F305 call 0x002E95B0
    c.esp = c.esp + 0x38u;  // 0020F30A add esp, 0x38
    goto loc_0020F337;  // 0020F30D jmp 0x0020F337
loc_0020F30F:
    c.eax = R32(0x98A54Cu);  // 0020F30F mov eax, [0x0098A54C]
    c.ecx = R32(c.edi + 0x44u);  // 0020F314 mov ecx, [edi+0x44]
    Push(c, c.eax);  // 0020F317 push eax
    Push(c, c.ecx);  // 0020F318 push ecx
    c.edx = c.esp + 0x48u;  // 0020F319 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0020F31D push edx
    c.eax = c.edi + 0x70u;  // 0020F31E lea eax, [edi+0x70]
    Push(c, c.eax);  // 0020F321 push eax
    c.ecx = c.edi + 0x60u;  // 0020F322 lea ecx, [edi+0x60]
    Push(c, c.ecx);  // 0020F325 push ecx
    c.edx = c.esp + 0xA4u;  // 0020F326 lea edx, [esp+0xA4]
    Push(c, c.edi);  // 0020F32D push edi
    Push(c, c.edx);  // 0020F32E push edx
    CallAt(c, 0x002601A0, 0x0020F334);  // 0020F32F call 0x002601A0
    c.esp = c.esp + 0x1Cu;  // 0020F334 add esp, 0x1C
loc_0020F337:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xCDu)));  // 0020F337 mov al, byte ptr [esp+0xCD]
    ua = (c.eax & 0xFF);
    c.eax = R32(0x95F450u);  // 0020F340 mov eax, [0x0095F450]
    if (ua == 0) {  // 0020F345 jnz 0x0020F370
        LoadSS(c, 0, R32(c.esp + 0x90u));  // 0020F347 movss xmm0, dword ptr [esp+0x90]
        W32(c.eax, c.xmm[0].u[0]);  // 0020F350 movss [eax], xmm0
        LoadSS(c, 0, R32(c.esp + 0x94u));  // 0020F354 movss xmm0, dword ptr [esp+0x94]
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0020F35D movss [eax+0x04], xmm0
        LoadSS(c, 0, R32(c.esp + 0x98u));  // 0020F362 movss xmm0, dword ptr [esp+0x98]
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0020F36B movss [eax+0x08], xmm0
    }
    x87_push(c, double(F(c.esp + 0xB0u)));  // 0020F370 fld [esp+0xB0]
    { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 0020F377 fld [0x0083EB10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0020F37D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0020F37F fstp st0
    if (!(da > db)) goto loc_0020F39B;  // 0020F381 jbe 0x0020F39B
    c.edx = c.eax + 0x10u;  // 0020F383 lea edx, [eax+0x10]
    Push(c, 0x3F8020C5u);  // 0020F386 push 0x3F8020C5
    Push(c, c.edx);  // 0020F38B push edx
    c.ecx = c.esp + 0xA8u;  // 0020F38C lea ecx, [esp+0xA8]
    CallAt(c, 0x001FE270, 0x0020F398);  // 0020F393 call 0x001FE270
    c.esp = c.esp + 0x8u;  // 0020F398 add esp, 0x08
loc_0020F39B:
    c.edi = Pop(c);  // 0020F39B pop edi
    c.esi = Pop(c);  // 0020F39C pop esi
    c.eax = 0x1u;  // 0020F39D mov eax, 0x01
    c.ebx = Pop(c);  // 0020F3A2 pop ebx
    c.esp = c.ebp;  // 0020F3A3 mov esp, ebp
    c.ebp = Pop(c);  // 0020F3A5 pop ebp
    return Ret(c);  // 0020F3A6 ret
}

// Actor_ProbeGroundSlope (0020DA90): (an actor, a yaw) the ground's height 10.9 units ahead of and behind the actor found by a trace down of 30, each tried twice, and from the two the pitch of the ground under it, a third of it given back
void Actor_ProbeGroundSlope(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0020DA90 push ebp
    c.ebp = c.esp;  // 0020DA91 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0020DA93 and esp, 0xFFFFFFF0
    c.eax = 0x18C4u;  // 0020DA96 mov eax, 0x18C4
    CallAt(c, 0x001F0FB0, 0x0020DAA0);  // 0020DA9B call 0x001F0FB0
    Push(c, c.ebx);  // 0020DAA0 push ebx
    Push(c, c.esi);  // 0020DAA1 push esi
    Push(c, c.edi);  // 0020DAA2 push edi
    c.edi = c.ecx;  // 0020DAA3 mov edi, ecx
    c.esi = c.edx;  // 0020DAA5 mov esi, edx
    LoadSS(c, 0, R32(0x83F184u));  // 0020DAA7 movss xmm0, dword ptr [0x0083F184]
    c.xmm[1] = X86Xmm{};  // 0020DAAF xorps xmm1, xmm1
    c.ebx = R32(c.ebp + 0x8u);  // 0020DAB2 mov ebx, [ebp+0x08]
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0020DAB5 movss [esp+0x48], xmm1
    LoadSS(c, 1, R32(0x83ED78u));  // 0020DABB movss xmm1, dword ptr [0x0083ED78]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0020DAC3 movss [esp+0x4C], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0020DAC9 movss [esp+0x44], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0020DACF movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83100Cu));  // 0020DAD5 movss xmm0, dword ptr [0x0083100C]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0020DADD movaps xmm3, [esp+0x40]
    c.eax = c.ebx;  // 0020DAE2 mov eax, ebx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0020DAE4 movss [esp+0x5C], xmm0
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 0020DAEA movss [esp+0x58], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0020DAF0 movss [esp+0x54], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0020DAF6 movss [esp+0x50], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0020DAFC movaps xmm1, [esp+0x50]
    c.ecx = 0u;  // 0020DB01 xor ecx, ecx
    c.eax = c.eax & 0xFFFu;  // 0020DB03 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 0020DB0D movaps [esp+0x40], xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0020DB12 movaps [esp+0x50], xmm1
    W32(c.esp + 0x38u, c.ecx);  // 0020DB17 mov [esp+0x38], ecx
    if (int32_t(ua) >= int32_t(ub)) goto loc_0020DB36;  // 0020DB1B jnl 0x0020DB36
    c.edx = c.ebx;  // 0020DB1D mov edx, ebx
    c.edx = c.edx >> 12u;  // 0020DB1F shr edx, 0x0C
    if (c.edx != R32(c.eax * 8 + 0x97A96Cu)) goto loc_0020DB36;  // 0020DB29 jnz 0x0020DB36
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0020DB2B mov eax, [eax*8+0x97A968]
    W32(c.esp + 0x38u, c.eax);  // 0020DB32 mov [esp+0x38], eax
loc_0020DB36:
    LoadSS(c, 2, R32(0x83EB24u));  // 0020DB36 movss xmm2, dword ptr [0x0083EB24]
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0020DB3E shufps xmm2, xmm2, 0x00
    c.xmm[0] = c.xmm[3];  // 0020DB42 movaps xmm0, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0020DB45 addps xmm0, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0020DB48 mulps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 0020DB4B movaps xmm2, xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 0020DB4E subps xmm1, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 0020DB51 subps xmm2, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 0020DB54 maxps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0020DB57 movaps [esp+0x60], xmm1
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 0020DB5C movss xmm1, dword ptr [esp+0x68]
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0020DB62 movss xmm0, dword ptr [esp+0x60]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    c.edx = c.esp + 0x8C0u;  // 0020DB6B lea edx, [esp+0x8C0]
    c.eax = c.esp + 0xB0u;  // 0020DB72 lea eax, [esp+0xB0]
    W32(c.esp + 0x18C0u, c.edx);  // 0020DB79 mov [esp+0x18C0], edx
    W32(c.esp + 0x18C4u, c.ecx);  // 0020DB80 mov [esp+0x18C4], ecx
    W32(c.esp + 0x8B0u, c.eax);  // 0020DB87 mov [esp+0x8B0], eax
    W32(c.esp + 0x8B4u, c.ecx);  // 0020DB8E mov [esp+0x8B4], ecx
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0020DB95 movss [esp+0x3C], xmm1
    if (!(fa > fb)) {  // 0020DB9B jnbe 0x0020DBA3
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0020DB9D movss [esp+0x3C], xmm0
    }
    c.eax = R32(c.ebp + 0x10u);  // 0020DBA3 mov eax, [ebp+0x10]
    LoadSS(c, 4, R32(c.eax));  // 0020DBA6 movss xmm4, dword ptr [eax]
    LoadSS(c, 1, R32(0x83F1D4u));  // 0020DBAA movss xmm1, dword ptr [0x0083F1D4]
    LoadSS(c, 2, R32(c.edi));  // 0020DBB2 movss xmm2, dword ptr [edi]
    LoadSS(c, 3, R32(c.edi + 0x4u));  // 0020DBB6 movss xmm3, dword ptr [edi+0x04]
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 0020DBBB movss xmm0, dword ptr [edi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EE38u);  // 0020DBC0 addss xmm0, [0x0083EE38]
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0020DBC8 movss [esp+0x20], xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0020DBCE mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[2].f[0];  // 0020DBD2 addss xmm4, xmm2
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 0020DBD6 movss xmm2, dword ptr [eax+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0020DBDB mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[3].f[0];  // 0020DBDF addss xmm2, xmm3
    c.ecx = c.esp + 0xB0u;  // 0020DBE3 lea ecx, [esp+0xB0]
    Push(c, c.ecx);  // 0020DBEA push ecx
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0020DBEB movss [esp+0x18], xmm2
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 0020DBF1 movss xmm2, dword ptr [eax+0x08]
    c.eax = R32(c.esp + 0x40u);  // 0020DBF6 mov eax, [esp+0x40]
    c.edx = c.esp + 0x8C4u;  // 0020DBFA lea edx, [esp+0x8C4]
    Push(c, c.edx);  // 0020DC01 push edx
    Push(c, c.esi);  // 0020DC02 push esi
    Push(c, c.eax);  // 0020DC03 push eax
    c.eax = R32(c.esp + 0x48u);  // 0020DC04 mov eax, [esp+0x48]
    c.ecx = c.esp + 0x20u;  // 0020DC08 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0020DC0C push ecx
    c.edx = c.esp + 0x34u;  // 0020DC0D lea edx, [esp+0x34]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0020DC11 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 0020DC15 addss xmm2, xmm0
    Push(c, c.edx);  // 0020DC19 push edx
    W32(c.esp + 0x3Cu, c.xmm[3].u[0]);  // 0020DC1A movss [esp+0x3C], xmm3
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0020DC20 movss [esp+0x40], xmm0
    W32(c.esp + 0x28u, c.xmm[4].u[0]);  // 0020DC26 movss [esp+0x28], xmm4
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 0020DC2C movss [esp+0x30], xmm2
    CallAt(c, 0x00203F60, 0x0020DC37);  // 0020DC32 call 0x00203F60
    c.esp = c.esp + 0x18u;  // 0020DC37 add esp, 0x18
    if ((c.eax & 0xFF) != 0) {  // 0020DC3C jz 0x0020DC76
        Push(c, c.esi);  // 0020DC3E push esi
        Push(c, c.ebx);  // 0020DC3F push ebx
        c.eax = c.esp + 0x18u;  // 0020DC40 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0020DC44 push eax
        c.ecx = c.esp + 0x5Cu;  // 0020DC45 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 0020DC49 push ecx
        c.edx = c.esp + 0x50u;  // 0020DC4A lea edx, [esp+0x50]
        Push(c, c.edx);  // 0020DC4E push edx
        c.eax = c.esp + 0x34u;  // 0020DC4F lea eax, [esp+0x34]
        Push(c, c.eax);  // 0020DC53 push eax
        c.ecx = c.esp + 0x88u;  // 0020DC54 lea ecx, [esp+0x88]
        Push(c, c.ecx);  // 0020DC5B push ecx
        c.edx = c.esp + 0xCCu;  // 0020DC5C lea edx, [esp+0xCC]
        Push(c, c.edx);  // 0020DC63 push edx
        c.eax = c.esp + 0x8E0u;  // 0020DC64 lea eax, [esp+0x8E0]
        Push(c, c.eax);  // 0020DC6B push eax
        CallAt(c, 0x002E95B0, 0x0020DC71);  // 0020DC6C call 0x002E95B0
        c.esp = c.esp + 0x24u;  // 0020DC71 add esp, 0x24
        goto loc_0020DCA8;  // 0020DC74 jmp 0x0020DCA8
    }
    Push(c, 0x0u);  // 0020DC76 push 0x00
    Push(c, 0x0u);  // 0020DC78 push 0x00
    Push(c, 0x0u);  // 0020DC7A push 0x00
    Push(c, 0x0u);  // 0020DC7C push 0x00
    Push(c, 0x1u);  // 0020DC7E push 0x01
    Push(c, c.esi);  // 0020DC80 push esi
    Push(c, c.ebx);  // 0020DC81 push ebx
    c.ecx = c.esp + 0x2Cu;  // 0020DC82 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0020DC86 push ecx
    c.edx = c.esp + 0x70u;  // 0020DC87 lea edx, [esp+0x70]
    Push(c, c.edx);  // 0020DC8B push edx
    c.eax = c.esp + 0x64u;  // 0020DC8C lea eax, [esp+0x64]
    Push(c, c.eax);  // 0020DC90 push eax
    c.ecx = c.esp + 0x98u;  // 0020DC91 lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 0020DC98 push ecx
    c.ebx = c.esp + 0x4Cu;  // 0020DC99 lea ebx, [esp+0x4C]
    CallAt(c, 0x002E9AF0, 0x0020DCA2);  // 0020DC9D call 0x002E9AF0
    c.ebx = R32(c.ebp + 0x8u);  // 0020DCA2 mov ebx, [ebp+0x08]
    c.esp = c.esp + 0x2Cu;  // 0020DCA5 add esp, 0x2C
loc_0020DCA8:
    c.ecx = R32(c.esp + 0x3Cu);  // 0020DCA8 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 0020DCAC movss xmm0, dword ptr [esp+0x70]
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 0020DCB2 movss xmm1, dword ptr [esp+0x74]
    LoadSS(c, 2, R32(c.esp + 0x78u));  // 0020DCB8 movss xmm2, dword ptr [esp+0x78]
    c.edx = c.esp + 0xB0u;  // 0020DCBE lea edx, [esp+0xB0]
    Push(c, c.edx);  // 0020DCC5 push edx
    c.eax = c.esp + 0x8C4u;  // 0020DCC6 lea eax, [esp+0x8C4]
    Push(c, c.eax);  // 0020DCCD push eax
    Push(c, c.esi);  // 0020DCCE push esi
    Push(c, c.ecx);  // 0020DCCF push ecx
    c.edx = c.esp + 0x20u;  // 0020DCD0 lea edx, [esp+0x20]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0020DCD4 movss [esp+0x30], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0020DCDA movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 0020DCE0 movss xmm0, dword ptr [edi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EE38u);  // 0020DCE5 subss xmm0, [0x0083EE38]
    Push(c, c.edx);  // 0020DCED push edx
    c.eax = c.esp + 0x34u;  // 0020DCEE lea eax, [esp+0x34]
    Push(c, c.eax);  // 0020DCF2 push eax
    c.eax = R32(c.esp + 0x50u);  // 0020DCF3 mov eax, [esp+0x50]
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0020DCF7 movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0020DCFD movss [esp+0x40], xmm2
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0020DD03 movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0020DD09 movss [esp+0x30], xmm0
    CallAt(c, 0x00203F60, 0x0020DD14);  // 0020DD0F call 0x00203F60
    c.esp = c.esp + 0x18u;  // 0020DD14 add esp, 0x18
    if ((c.eax & 0xFF) != 0) {  // 0020DD19 jz 0x0020DD53
        Push(c, c.esi);  // 0020DD1B push esi
        Push(c, c.ebx);  // 0020DD1C push ebx
        c.ecx = c.esp + 0x18u;  // 0020DD1D lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0020DD21 push ecx
        c.edx = c.esp + 0x5Cu;  // 0020DD22 lea edx, [esp+0x5C]
        Push(c, c.edx);  // 0020DD26 push edx
        c.eax = c.esp + 0x50u;  // 0020DD27 lea eax, [esp+0x50]
        Push(c, c.eax);  // 0020DD2B push eax
        c.ecx = c.esp + 0x34u;  // 0020DD2C lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0020DD30 push ecx
        c.edx = c.esp + 0x88u;  // 0020DD31 lea edx, [esp+0x88]
        Push(c, c.edx);  // 0020DD38 push edx
        c.eax = c.esp + 0xCCu;  // 0020DD39 lea eax, [esp+0xCC]
        Push(c, c.eax);  // 0020DD40 push eax
        c.ecx = c.esp + 0x8E0u;  // 0020DD41 lea ecx, [esp+0x8E0]
        Push(c, c.ecx);  // 0020DD48 push ecx
        CallAt(c, 0x002E95B0, 0x0020DD4E);  // 0020DD49 call 0x002E95B0
        c.esp = c.esp + 0x24u;  // 0020DD4E add esp, 0x24
        goto loc_0020DD85;  // 0020DD51 jmp 0x0020DD85
    }
    Push(c, 0x0u);  // 0020DD53 push 0x00
    Push(c, 0x0u);  // 0020DD55 push 0x00
    Push(c, 0x0u);  // 0020DD57 push 0x00
    Push(c, 0x0u);  // 0020DD59 push 0x00
    Push(c, 0x1u);  // 0020DD5B push 0x01
    Push(c, c.esi);  // 0020DD5D push esi
    Push(c, c.ebx);  // 0020DD5E push ebx
    c.edx = c.esp + 0x2Cu;  // 0020DD5F lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0020DD63 push edx
    c.eax = c.esp + 0x70u;  // 0020DD64 lea eax, [esp+0x70]
    Push(c, c.eax);  // 0020DD68 push eax
    c.ecx = c.esp + 0x64u;  // 0020DD69 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 0020DD6D push ecx
    c.edx = c.esp + 0x98u;  // 0020DD6E lea edx, [esp+0x98]
    Push(c, c.edx);  // 0020DD75 push edx
    c.ebx = c.esp + 0x4Cu;  // 0020DD76 lea ebx, [esp+0x4C]
    CallAt(c, 0x002E9AF0, 0x0020DD7F);  // 0020DD7A call 0x002E9AF0
    c.ebx = R32(c.ebp + 0x8u);  // 0020DD7F mov ebx, [ebp+0x08]
    c.esp = c.esp + 0x2Cu;  // 0020DD82 add esp, 0x2C
loc_0020DD85:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xADu)));  // 0020DD85 mov al, byte ptr [esp+0xAD]
    if ((c.eax & 0xFF) != 0) goto loc_0020DDC2;  // 0020DD8E jnz 0x0020DDC2
    LoadSS(c, 0, R32(0x83EB20u));  // 0020DD90 movss xmm0, dword ptr [0x0083EB20]
    if (!(c.xmm[0].f[0] > F(c.esp + 0x90u))) goto loc_0020DDC2;  // 0020DDA0 jbe 0x0020DDC2
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 0020DDA2 movss xmm0, dword ptr [esp+0x70]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0020DDA8 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 0020DDAE movss xmm0, dword ptr [esp+0x74]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0020DDB4 movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 0020DDBA movss xmm0, dword ptr [esp+0x78]
    goto loc_0020DDDF;  // 0020DDC0 jmp 0x0020DDDF
loc_0020DDC2:
    c.eax = R32(c.ebp + 0xCu);  // 0020DDC2 mov eax, [ebp+0x0C]
    LoadSS(c, 0, R32(c.eax));  // 0020DDC5 movss xmm0, dword ptr [eax]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0020DDC9 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0020DDCF movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0020DDD4 movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0020DDDA movss xmm0, dword ptr [eax+0x08]
loc_0020DDDF:
    c.eax = R32(c.ebp + 0x10u);  // 0020DDDF mov eax, [ebp+0x10]
    LoadSS(c, 4, R32(c.eax));  // 0020DDE2 movss xmm4, dword ptr [eax]
    LoadSS(c, 3, R32(0x83F1D4u));  // 0020DDE6 movss xmm3, dword ptr [0x0083F1D4]
    LoadSS(c, 1, R32(c.edi + 0x4u));  // 0020DDEE movss xmm1, dword ptr [edi+0x04]
    c.edx = R32(c.esp + 0x3Cu);  // 0020DDF3 mov edx, [esp+0x3C]
    LoadSS(c, 2, R32(c.edi + 0x8u));  // 0020DDF7 movss xmm2, dword ptr [edi+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(0x83EE38u);  // 0020DDFC addss xmm2, [0x0083EE38]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0020DE04 movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(c.edi));  // 0020DE0A movss xmm0, dword ptr [edi]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0020DE0E movss [esp+0x20], xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 0020DE14 mulss xmm4, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 0020DE18 subss xmm0, xmm4
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0020DE1C movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0020DE22 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 0020DE27 mulss xmm0, xmm3
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0020DE2B movss [esp+0x24], xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0020DE31 subss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0020DE35 movss xmm0, dword ptr [eax+0x08]
    c.eax = c.esp + 0xB0u;  // 0020DE3A lea eax, [esp+0xB0]
    Push(c, c.eax);  // 0020DE41 push eax
    c.ecx = c.esp + 0x8C4u;  // 0020DE42 lea ecx, [esp+0x8C4]
    Push(c, c.ecx);  // 0020DE49 push ecx
    Push(c, c.esi);  // 0020DE4A push esi
    Push(c, c.edx);  // 0020DE4B push edx
    c.eax = c.esp + 0x20u;  // 0020DE4C lea eax, [esp+0x20]
    Push(c, c.eax);  // 0020DE50 push eax
    c.eax = R32(c.esp + 0x4Cu);  // 0020DE51 mov eax, [esp+0x4C]
    c.ecx = c.esp + 0x34u;  // 0020DE55 lea ecx, [esp+0x34]
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 0020DE59 movss [esp+0x3C], xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 0020DE5F mulss xmm0, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0020DE63 subss xmm2, xmm0
    Push(c, c.ecx);  // 0020DE67 push ecx
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0020DE68 movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 0020DE6E movss [esp+0x30], xmm2
    CallAt(c, 0x00203F60, 0x0020DE79);  // 0020DE74 call 0x00203F60
    c.esp = c.esp + 0x18u;  // 0020DE79 add esp, 0x18
    if ((c.eax & 0xFF) != 0) {  // 0020DE7E jz 0x0020DEB8
        Push(c, c.esi);  // 0020DE80 push esi
        Push(c, c.ebx);  // 0020DE81 push ebx
        c.edx = c.esp + 0x18u;  // 0020DE82 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0020DE86 push edx
        c.eax = c.esp + 0x5Cu;  // 0020DE87 lea eax, [esp+0x5C]
        Push(c, c.eax);  // 0020DE8B push eax
        c.ecx = c.esp + 0x50u;  // 0020DE8C lea ecx, [esp+0x50]
        Push(c, c.ecx);  // 0020DE90 push ecx
        c.edx = c.esp + 0x34u;  // 0020DE91 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0020DE95 push edx
        c.eax = c.esp + 0x88u;  // 0020DE96 lea eax, [esp+0x88]
        Push(c, c.eax);  // 0020DE9D push eax
        c.ecx = c.esp + 0xCCu;  // 0020DE9E lea ecx, [esp+0xCC]
        Push(c, c.ecx);  // 0020DEA5 push ecx
        c.edx = c.esp + 0x8E0u;  // 0020DEA6 lea edx, [esp+0x8E0]
        Push(c, c.edx);  // 0020DEAD push edx
        CallAt(c, 0x002E95B0, 0x0020DEB3);  // 0020DEAE call 0x002E95B0
        c.esp = c.esp + 0x24u;  // 0020DEB3 add esp, 0x24
        goto loc_0020DEEA;  // 0020DEB6 jmp 0x0020DEEA
    }
    Push(c, 0x0u);  // 0020DEB8 push 0x00
    Push(c, 0x0u);  // 0020DEBA push 0x00
    Push(c, 0x0u);  // 0020DEBC push 0x00
    Push(c, 0x0u);  // 0020DEBE push 0x00
    Push(c, 0x1u);  // 0020DEC0 push 0x01
    Push(c, c.esi);  // 0020DEC2 push esi
    Push(c, c.ebx);  // 0020DEC3 push ebx
    c.eax = c.esp + 0x2Cu;  // 0020DEC4 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0020DEC8 push eax
    c.ecx = c.esp + 0x70u;  // 0020DEC9 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 0020DECD push ecx
    c.edx = c.esp + 0x64u;  // 0020DECE lea edx, [esp+0x64]
    Push(c, c.edx);  // 0020DED2 push edx
    c.eax = c.esp + 0x98u;  // 0020DED3 lea eax, [esp+0x98]
    Push(c, c.eax);  // 0020DEDA push eax
    c.ebx = c.esp + 0x4Cu;  // 0020DEDB lea ebx, [esp+0x4C]
    CallAt(c, 0x002E9AF0, 0x0020DEE4);  // 0020DEDF call 0x002E9AF0
    c.ebx = R32(c.ebp + 0x8u);  // 0020DEE4 mov ebx, [ebp+0x08]
    c.esp = c.esp + 0x2Cu;  // 0020DEE7 add esp, 0x2C
loc_0020DEEA:
    c.eax = R32(c.esp + 0x3Cu);  // 0020DEEA mov eax, [esp+0x3C]
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 0020DEEE movss xmm0, dword ptr [esp+0x70]
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 0020DEF4 movss xmm1, dword ptr [esp+0x74]
    LoadSS(c, 2, R32(c.esp + 0x78u));  // 0020DEFA movss xmm2, dword ptr [esp+0x78]
    c.ecx = c.esp + 0xB0u;  // 0020DF00 lea ecx, [esp+0xB0]
    Push(c, c.ecx);  // 0020DF07 push ecx
    c.edx = c.esp + 0x8C4u;  // 0020DF08 lea edx, [esp+0x8C4]
    Push(c, c.edx);  // 0020DF0F push edx
    Push(c, c.esi);  // 0020DF10 push esi
    Push(c, c.eax);  // 0020DF11 push eax
    c.eax = R32(c.esp + 0x48u);  // 0020DF12 mov eax, [esp+0x48]
    c.ecx = c.esp + 0x20u;  // 0020DF16 lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0020DF1A movss [esp+0x30], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0020DF20 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 0020DF26 movss xmm0, dword ptr [edi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EE38u);  // 0020DF2B subss xmm0, [0x0083EE38]
    Push(c, c.ecx);  // 0020DF33 push ecx
    c.edx = c.esp + 0x34u;  // 0020DF34 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0020DF38 push edx
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0020DF39 movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0020DF3F movss [esp+0x40], xmm2
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0020DF45 movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0020DF4B movss [esp+0x30], xmm0
    CallAt(c, 0x00203F60, 0x0020DF56);  // 0020DF51 call 0x00203F60
    c.esp = c.esp + 0x18u;  // 0020DF56 add esp, 0x18
    if ((c.eax & 0xFF) != 0) {  // 0020DF5B jz 0x0020DF95
        Push(c, c.esi);  // 0020DF5D push esi
        Push(c, c.ebx);  // 0020DF5E push ebx
        c.eax = c.esp + 0x18u;  // 0020DF5F lea eax, [esp+0x18]
        Push(c, c.eax);  // 0020DF63 push eax
        c.ecx = c.esp + 0x5Cu;  // 0020DF64 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 0020DF68 push ecx
        c.edx = c.esp + 0x50u;  // 0020DF69 lea edx, [esp+0x50]
        Push(c, c.edx);  // 0020DF6D push edx
        c.eax = c.esp + 0x34u;  // 0020DF6E lea eax, [esp+0x34]
        Push(c, c.eax);  // 0020DF72 push eax
        c.ecx = c.esp + 0x88u;  // 0020DF73 lea ecx, [esp+0x88]
        Push(c, c.ecx);  // 0020DF7A push ecx
        c.edx = c.esp + 0xCCu;  // 0020DF7B lea edx, [esp+0xCC]
        Push(c, c.edx);  // 0020DF82 push edx
        c.eax = c.esp + 0x8E0u;  // 0020DF83 lea eax, [esp+0x8E0]
        Push(c, c.eax);  // 0020DF8A push eax
        CallAt(c, 0x002E95B0, 0x0020DF90);  // 0020DF8B call 0x002E95B0
        c.esp = c.esp + 0x24u;  // 0020DF90 add esp, 0x24
        goto loc_0020DFC4;  // 0020DF93 jmp 0x0020DFC4
    }
    Push(c, 0x0u);  // 0020DF95 push 0x00
    Push(c, 0x0u);  // 0020DF97 push 0x00
    Push(c, 0x0u);  // 0020DF99 push 0x00
    Push(c, 0x0u);  // 0020DF9B push 0x00
    Push(c, 0x1u);  // 0020DF9D push 0x01
    Push(c, c.esi);  // 0020DF9F push esi
    Push(c, c.ebx);  // 0020DFA0 push ebx
    c.ecx = c.esp + 0x2Cu;  // 0020DFA1 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0020DFA5 push ecx
    c.edx = c.esp + 0x70u;  // 0020DFA6 lea edx, [esp+0x70]
    Push(c, c.edx);  // 0020DFAA push edx
    c.eax = c.esp + 0x64u;  // 0020DFAB lea eax, [esp+0x64]
    Push(c, c.eax);  // 0020DFAF push eax
    c.ecx = c.esp + 0x98u;  // 0020DFB0 lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 0020DFB7 push ecx
    c.ebx = c.esp + 0x4Cu;  // 0020DFB8 lea ebx, [esp+0x4C]
    CallAt(c, 0x002E9AF0, 0x0020DFC1);  // 0020DFBC call 0x002E9AF0
    c.esp = c.esp + 0x2Cu;  // 0020DFC1 add esp, 0x2C
loc_0020DFC4:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xADu)));  // 0020DFC4 mov al, byte ptr [esp+0xAD]
    if ((c.eax & 0xFF) != 0) goto loc_0020DFFE;  // 0020DFCD jnz 0x0020DFFE
    LoadSS(c, 0, R32(0x83EB20u));  // 0020DFCF movss xmm0, dword ptr [0x0083EB20]
    if (!(c.xmm[0].f[0] > F(c.esp + 0x90u))) goto loc_0020DFFE;  // 0020DFDF jbe 0x0020DFFE
    LoadSS(c, 4, R32(c.esp + 0x78u));  // 0020DFE1 movss xmm4, dword ptr [esp+0x78]
    LoadSS(c, 2, R32(c.esp + 0x70u));  // 0020DFE7 movss xmm2, dword ptr [esp+0x70]
    LoadSS(c, 3, R32(c.esp + 0x74u));  // 0020DFED movss xmm3, dword ptr [esp+0x74]
    c.edi = R32(c.ebp + 0xCu);  // 0020DFF3 mov edi, [ebp+0x0C]
    W32(c.esp + 0x58u, c.xmm[4].u[0]);  // 0020DFF6 movss [esp+0x58], xmm4
    goto loc_0020E018;  // 0020DFFC jmp 0x0020E018
loc_0020DFFE:
    c.edi = R32(c.ebp + 0xCu);  // 0020DFFE mov edi, [ebp+0x0C]
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 0020E001 movss xmm0, dword ptr [edi+0x08]
    LoadSS(c, 2, R32(c.edi));  // 0020E006 movss xmm2, dword ptr [edi]
    LoadSS(c, 3, R32(c.edi + 0x4u));  // 0020E00A movss xmm3, dword ptr [edi+0x04]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0020E00F movss [esp+0x58], xmm0
    c.xmm[4] = c.xmm[0];  // 0020E015 movaps xmm4, xmm0
loc_0020E018:
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 0020E018 movss xmm1, dword ptr [esp+0x60]
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 0020E01E movss xmm0, dword ptr [esp+0x64]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 0020E027 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020E051;  // 0020E02B jp 0x0020E051
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 0020E030 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020E051;  // 0020E034 jp 0x0020E051
    LoadSS(c, 5, R32(c.esp + 0x68u));  // 0020E036 movss xmm5, dword ptr [esp+0x68]
    SetHigh8(c.eax, LahfOf(c.xmm[5].f[0], c.xmm[4].f[0]));  // 0020E03F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020E051;  // 0020E043 jp 0x0020E051
    c.edx = R32(c.ebp + 0x14u);  // 0020E045 mov edx, [ebp+0x14]
    c.xmm[0] = X86Xmm{};  // 0020E048 xorps xmm0, xmm0
    W32(c.edx, c.xmm[0].u[0]);  // 0020E04B movss [edx], xmm0
    goto loc_0020E0B9;  // 0020E04F jmp 0x0020E0B9
loc_0020E051:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0020E051 subss xmm0, xmm3
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0020E055 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 0020E05B movss xmm0, dword ptr [esp+0x68]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0020E061 subss xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 0020E065 subss xmm0, xmm4
    c.esi = c.esp + 0x40u;  // 0020E069 lea esi, [esp+0x40]
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0020E06D movss [esp+0x40], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0020E073 movss [esp+0x48], xmm0
    CallAt(c, 0x002A11F0, 0x0020E07E);  // 0020E079 call 0x002A11F0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);  // 0020E07E mulss xmm0, [0x0083EBD8]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0020E086 cvttss2si eax, xmm0
    c.eax = c.eax & 0xFFFFu;  // 0020E08A and eax, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0020E08F cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);  // 0020E093 mulss xmm0, [0x0083EBD4]
    if (c.xmm[0].f[0] > F(0x83EB60u)) {  // 0020E0A2 jbe 0x0020E0AC
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 0020E0A4 subss xmm0, [0x0083EBCC]
    }
    c.ecx = R32(c.ebp + 0x14u);  // 0020E0AC mov ecx, [ebp+0x14]
    LoadSS(c, 4, R32(c.esp + 0x58u));  // 0020E0AF movss xmm4, dword ptr [esp+0x58]
    W32(c.ecx, c.xmm[0].u[0]);  // 0020E0B5 movss [ecx], xmm0
loc_0020E0B9:
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 0020E0B9 movss xmm0, dword ptr [edi+0x08]
    c.edi = Pop(c);  // 0020E0BE pop edi
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 0020E0BF addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x64u);  // 0020E0C3 addss xmm0, [esp+0x64]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EC9Cu);  // 0020E0C9 divss xmm0, [0x0083EC9C]
    c.esi = Pop(c);  // 0020E0D1 pop esi
    c.ebx = Pop(c);  // 0020E0D2 pop ebx
    c.esp = c.ebp;  // 0020E0D3 mov esp, ebp
    c.ebp = Pop(c);  // 0020E0D5 pop ebp
    return Ret(c);  // 0020E0D6 ret
}

// Actor_MoveAlongPath (0021A260): the actor's move on its path for one frame: Actor_RunMovement tried up to three times with the direction turned away from the player in front, then a new path looked for when blocked by an entity or near the end
void Actor_MoveAlongPath(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x38u;  // 0021A260 sub esp, 0x38
    Push(c, c.esi);  // 0021A263 push esi
    Push(c, c.edi);  // 0021A264 push edi
    c.edi = c.eax;  // 0021A265 mov edi, eax
    c.eax = R32(c.edi + 0x2B0u);  // 0021A267 mov eax, [edi+0x2B0]
    LoadSS(c, 0, R32(c.edi + 0x2A0u));  // 0021A26D movss xmm0, dword ptr [edi+0x2A0]
    c.ecx = R32(c.edi + 0x2B8u);  // 0021A275 mov ecx, [edi+0x2B8]
    c.edx = R32(c.edi + 0x2B4u);  // 0021A27B mov edx, [edi+0x2B4]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0021A281 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.edi + 0x2A4u));  // 0021A287 movss xmm0, dword ptr [edi+0x2A4]
    W32(c.esp + 0x14u, c.eax);  // 0021A28F mov [esp+0x14], eax
    c.eax = R32(c.edi);  // 0021A293 mov eax, [edi]
    W32(c.esp + 0x18u, c.ecx);  // 0021A295 mov [esp+0x18], ecx
    c.ecx = R32(c.eax + 0x140u);  // 0021A299 mov ecx, [eax+0x140]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0021A29F movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.edi + 0x2A8u));  // 0021A2A5 movss xmm0, dword ptr [edi+0x2A8]
    W32(c.edi + 0x290u, c.ecx);  // 0021A2AD mov [edi+0x290], ecx
    c.esi = c.edi + 0x290u;  // 0021A2B3 lea esi, [edi+0x290]
    W32(c.esp + 0x20u, c.edx);  // 0021A2B9 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x144u);  // 0021A2BD mov edx, [eax+0x144]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0021A2C3 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.edi + 0x2BCu));  // 0021A2C9 movss xmm0, dword ptr [edi+0x2BC]
    W32(c.edi + 0x294u, c.edx);  // 0021A2D1 mov [edi+0x294], edx
    c.eax = R32(c.edi);  // 0021A2D7 mov eax, [edi]
    c.ecx = R32(c.eax + 0x148u);  // 0021A2D9 mov ecx, [eax+0x148]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0021A2DF movss [esp+0x1C], xmm0
    W32(c.edi + 0x298u, c.ecx);  // 0021A2E5 mov [edi+0x298], ecx
    CallAt(c, 0x00212200, 0x0021A2F0);  // 0021A2EB call 0x00212200
    if (c.eax == 0) {  // 0021A2F2 jnz 0x0021A305
        c.edi = R32(c.edi);  // 0021A2F4 mov edi, [edi]
        W32(c.edi + 0x2A4u, R32(c.edi + 0x2A4u) & 0xFFFFFFF3u);  // 0021A2F6 and dword ptr [edi+0x2A4], 0xFFFFFFF3
        c.edi = Pop(c);  // 0021A2FD pop edi
        c.eax = 0u;  // 0021A2FE xor eax, eax
        c.esi = Pop(c);  // 0021A300 pop esi
        c.esp = c.esp + 0x38u;  // 0021A301 add esp, 0x38
        return Ret(c);  // 0021A304 ret
    }
    c.eax = R32(c.edi + 0x39Cu);  // 0021A305 mov eax, [edi+0x39C]
    ua = c.eax;
    Push(c, c.ebx);  // 0021A30D push ebx
    c.ebx = c.edi + 0x39Cu;  // 0021A30E lea ebx, [edi+0x39C]
    W32(c.esp + 0x14u, c.ebx);  // 0021A314 mov [esp+0x14], ebx
    if (ua == 0) {  // 0021A318 jnz 0x0021A337
        c.edi = R32(c.edi);  // 0021A31A mov edi, [edi]
        c.eax = R32(c.edi + 0x2A4u);  // 0021A31C mov eax, [edi+0x2A4]
        c.eax = c.eax & 0xFFFFFFF3u;  // 0021A322 and eax, 0xFFFFFFF3
        c.ebx = Pop(c);  // 0021A325 pop ebx
        W32(c.edi + 0x2A4u, c.eax);  // 0021A326 mov [edi+0x2A4], eax
        c.edi = Pop(c);  // 0021A32C pop edi
        c.eax = 0x1u;  // 0021A32D mov eax, 0x01
        c.esi = Pop(c);  // 0021A332 pop esi
        c.esp = c.esp + 0x38u;  // 0021A333 add esp, 0x38
        return Ret(c);  // 0021A336 ret
    }
    W32(c.esp + 0x10u, c.eax);  // 0021A337 mov [esp+0x10], eax
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x3B0u)));  // 0021A33B mov al, byte ptr [edi+0x3B0]
    Push(c, c.ebp);  // 0021A341 push ebp
    c.ebp = 0u;  // 0021A342 xor ebp, ebp
    if ((c.eax & 0xFF) != 0) goto loc_0021A7FD;  // 0021A346 jnz 0x0021A7FD
    c.edx = R32(c.ebx);  // 0021A34C mov edx, [ebx]
    Push(c, c.edx);  // 0021A34E push edx
    c.edx = c.edi;  // 0021A34F mov edx, edi
    CallAt(c, 0x0002BDC0, 0x0021A356);  // 0021A351 call 0x0002BDC0
    c.esp = c.esp + 0x4u;  // 0021A356 add esp, 0x04
    if (c.eax == 0) goto loc_0021A7FD;  // 0021A35B jz 0x0021A7FD
    c.ecx = c.edi + 0x3C0u;  // 0021A361 lea ecx, [edi+0x3C0]
    CallAt(c, 0x001FCB40, 0x0021A36C);  // 0021A367 call 0x001FCB40
    if (c.eax == 0) goto loc_0021A7FD;  // 0021A36E jz 0x0021A7FD
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x740u)))));  // 0021A374 movsx eax, word ptr [edi+0x740]
    LoadSS(c, 0, R32(c.edi + 0x78Cu));  // 0021A37B movss xmm0, dword ptr [edi+0x78C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1Cu));  // 0021A383 imul eax, eax, 0x1C
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x3A0u);  // 0021A386 subss xmm0, [edi+0x3A0]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0021A38E movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.edi + 0x790u));  // 0021A394 movss xmm0, dword ptr [edi+0x790]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x3A4u);  // 0021A39C subss xmm0, [edi+0x3A4]
    c.ebp = c.eax + c.edi * 1 + 0x394u;  // 0021A3A4 lea ebp, [eax+edi*1+0x394]
    c.ebx = c.edi + 0x3A8u;  // 0021A3AB lea ebx, [edi+0x3A8]
    c.esi = c.ebx;  // 0021A3B1 mov esi, ebx
    W32(c.esp + 0x2Cu, c.ebp);  // 0021A3B3 mov [esp+0x2C], ebp
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0021A3B7 movss [esp+0x34], xmm0
    CallAt(c, 0x00297700, 0x0021A3C2);  // 0021A3BD call 0x00297700
    LoadSS(c, 1, R32(c.edi + 0x2C4u));  // 0021A3C2 movss xmm1, dword ptr [edi+0x2C4]
    LoadSS(c, 0, R32(c.edi + 0x2C8u));  // 0021A3CA movss xmm0, dword ptr [edi+0x2C8]
    c.xmm[2] = c.xmm[1];  // 0021A3D2 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0021A3D5 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0021A3D9 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0021A3DC mulss xmm1, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 0021A3E0 addss xmm2, xmm1
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0021A3E4 movss [esp+0x10], xmm2
    x87_push(c, double(F(c.esp + 0x10u)));  // 0021A3EA fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x0021A3F3);  // 0021A3EE call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 0021A3F3 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0021A3F7 fld [esp+0x10]
    LoadSS(c, 0, R32(c.ebp + 0x4u));  // 0021A3FB movss xmm0, dword ptr [ebp+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x30u);  // 0021A400 mulss xmm0, [esp+0x30]
    LoadSS(c, 1, R32(c.ebp));  // 0021A406 movss xmm1, dword ptr [ebp]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x34u);  // 0021A40B mulss xmm1, [esp+0x34]
    { uint32_t ea = (uint32_t)(0x83EB58u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0021A411 fmul [0x0083EB58]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    FstpF(c, c.esp + 0x10u);  // 0021A41A fstp [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0021A41E movss xmm0, dword ptr [esp+0x10]
    if (fa >= fb) {  // 0021A424 jb 0x0021A4B9
        c.ecx = R32(c.edi);  // 0021A42A mov ecx, [edi]
        if ((uint32_t(R8(c.ecx + 0x2A4u)) & 0x4u) == 0) {  // 0021A433 jnz 0x0021A46A
            LoadSS(c, 1, R32(c.edi + 0x3ACu));  // 0021A435 movss xmm1, dword ptr [edi+0x3AC]
            c.xmm[2] = X86Xmm{};  // 0021A43D xorps xmm2, xmm2
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0021A440 mulss xmm1, xmm0
            c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0021A444 subss xmm2, xmm1
            LoadSS(c, 1, R32(c.ebx));  // 0021A448 movss xmm1, dword ptr [ebx]
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0021A44C mulss xmm1, xmm0
            W32(c.edi + 0x2C4u, c.xmm[2].u[0]);  // 0021A450 movss [edi+0x2C4], xmm2
            W32(c.edi + 0x2C8u, c.xmm[1].u[0]);  // 0021A458 movss [edi+0x2C8], xmm1
            c.ebp = 0x8u;  // 0021A460 mov ebp, 0x08
            goto loc_0021A536;  // 0021A465 jmp 0x0021A536
        }
        LoadSS(c, 2, R32(c.edi + 0x3ACu));  // 0021A46A movss xmm2, dword ptr [edi+0x3AC]
        LoadSS(c, 1, R32(0x83ECA4u));  // 0021A472 movss xmm1, dword ptr [0x0083ECA4]
        LoadSS(c, 3, R32(c.edi + 0x2C4u));  // 0021A47A movss xmm3, dword ptr [edi+0x2C4]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0021A482 mulss xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0021A486 mulss xmm2, xmm1
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 0021A48A subss xmm3, xmm2
        LoadSS(c, 2, R32(c.ebx));  // 0021A48E movss xmm2, dword ptr [ebx]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0021A492 mulss xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0021A496 mulss xmm2, xmm1
        c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.edi + 0x2C8u);  // 0021A49A addss xmm2, [edi+0x2C8]
        W32(c.edi + 0x2C4u, c.xmm[3].u[0]);  // 0021A4A2 movss [edi+0x2C4], xmm3
        W32(c.edi + 0x2C8u, c.xmm[2].u[0]);  // 0021A4AA movss [edi+0x2C8], xmm2
        c.ebp = 0x8u;  // 0021A4B2 mov ebp, 0x08
        goto loc_0021A536;  // 0021A4B7 jmp 0x0021A536
    }
    c.edx = R32(c.edi);  // 0021A4B9 mov edx, [edi]
    if ((uint32_t(R8(c.edx + 0x2A4u)) & 0x8u) == 0) {  // 0021A4C2 jnz 0x0021A4E9
        LoadSS(c, 1, R32(c.edi + 0x3ACu));  // 0021A4C4 movss xmm1, dword ptr [edi+0x3AC]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0021A4CC mulss xmm1, xmm0
        W32(c.edi + 0x2C4u, c.xmm[1].u[0]);  // 0021A4D0 movss [edi+0x2C4], xmm1
        LoadSS(c, 1, R32(c.ebx));  // 0021A4D8 movss xmm1, dword ptr [ebx]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0021A4DC mulss xmm1, xmm0
        c.xmm[0] = X86Xmm{};  // 0021A4E0 xorps xmm0, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0021A4E3 subss xmm0, xmm1
        goto loc_0021A529;  // 0021A4E7 jmp 0x0021A529
    }
    LoadSS(c, 2, R32(c.edi + 0x3ACu));  // 0021A4E9 movss xmm2, dword ptr [edi+0x3AC]
    LoadSS(c, 1, R32(0x83ECA4u));  // 0021A4F1 movss xmm1, dword ptr [0x0083ECA4]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0021A4F9 mulss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0021A4FD mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.edi + 0x2C4u);  // 0021A501 addss xmm2, [edi+0x2C4]
    W32(c.edi + 0x2C4u, c.xmm[2].u[0]);  // 0021A509 movss [edi+0x2C4], xmm2
    LoadSS(c, 2, R32(c.ebx));  // 0021A511 movss xmm2, dword ptr [ebx]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0021A515 mulss xmm2, xmm0
    LoadSS(c, 0, R32(c.edi + 0x2C8u));  // 0021A519 movss xmm0, dword ptr [edi+0x2C8]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0021A521 mulss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0021A525 subss xmm0, xmm2
loc_0021A529:
    W32(c.edi + 0x2C8u, c.xmm[0].u[0]);  // 0021A529 movss [edi+0x2C8], xmm0
    c.ebp = 0x4u;  // 0021A531 mov ebp, 0x04
loc_0021A536:
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0021A536 movss xmm0, dword ptr [esp+0x3C]
    c.eax = R32(c.esp + 0x1Cu);  // 0021A53C mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 0021A540 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x28u);  // 0021A544 mov edx, [esp+0x28]
    W32(c.edi + 0x2A0u, c.xmm[0].u[0]);  // 0021A548 movss [edi+0x2A0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 0021A550 movss xmm0, dword ptr [esp+0x40]
    W32(c.edi + 0x2A4u, c.xmm[0].u[0]);  // 0021A556 movss [edi+0x2A4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0021A55E movss xmm0, dword ptr [esp+0x44]
    W32(c.edi + 0x2A8u, c.xmm[0].u[0]);  // 0021A564 movss [edi+0x2A8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0021A56C movss xmm0, dword ptr [esp+0x24]
    W32(c.edi + 0x2B0u, c.eax);  // 0021A572 mov [edi+0x2B0], eax
    c.eax = R32(c.edi);  // 0021A578 mov eax, [edi]
    W32(c.edi + 0x2B8u, c.ecx);  // 0021A57A mov [edi+0x2B8], ecx
    W32(c.edi + 0x2BCu, c.xmm[0].u[0]);  // 0021A580 movss [edi+0x2BC], xmm0
    W32(c.edi + 0x2B4u, c.edx);  // 0021A588 mov [edi+0x2B4], edx
    c.ecx = R32(c.eax + 0x140u);  // 0021A58E mov ecx, [eax+0x140]
    W32(c.edi + 0x290u, c.ecx);  // 0021A594 mov [edi+0x290], ecx
    c.edx = R32(c.eax + 0x144u);  // 0021A59A mov edx, [eax+0x144]
    c.esi = c.edi + 0x290u;  // 0021A5A0 lea esi, [edi+0x290]
    W32(c.edi + 0x294u, c.edx);  // 0021A5A6 mov [edi+0x294], edx
    c.eax = R32(c.edi);  // 0021A5AC mov eax, [edi]
    c.ecx = R32(c.eax + 0x148u);  // 0021A5AE mov ecx, [eax+0x148]
    W32(c.edi + 0x298u, c.ecx);  // 0021A5B4 mov [edi+0x298], ecx
    CallAt(c, 0x00212200, 0x0021A5BF);  // 0021A5BA call 0x00212200
    if (c.eax != 0) goto loc_0021A5DE;  // 0021A5C1 jnz 0x0021A5DE
loc_0021A5C3:
    c.edi = R32(c.edi);  // 0021A5C3 mov edi, [edi]
    c.eax = R32(c.edi + 0x2A4u);  // 0021A5C5 mov eax, [edi+0x2A4]
    c.ebp = Pop(c);  // 0021A5CB pop ebp
    c.eax = c.eax & 0xFFFFFFF3u;  // 0021A5CC and eax, 0xFFFFFFF3
    c.ebx = Pop(c);  // 0021A5CF pop ebx
    W32(c.edi + 0x2A4u, c.eax);  // 0021A5D0 mov [edi+0x2A4], eax
    c.edi = Pop(c);  // 0021A5D6 pop edi
    c.eax = 0u;  // 0021A5D7 xor eax, eax
    c.esi = Pop(c);  // 0021A5D9 pop esi
    c.esp = c.esp + 0x38u;  // 0021A5DA add esp, 0x38
    return Ret(c);  // 0021A5DD ret
loc_0021A5DE:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x3B0u)));  // 0021A5DE mov al, byte ptr [edi+0x3B0]
    if ((c.eax & 0xFF) != 0) goto loc_0021A7F9;  // 0021A5E6 jnz 0x0021A7F9
    c.edx = R32(c.esp + 0x18u);  // 0021A5EC mov edx, [esp+0x18]
    c.eax = R32(c.edx);  // 0021A5F0 mov eax, [edx]
    Push(c, c.eax);  // 0021A5F2 push eax
    c.edx = c.edi;  // 0021A5F3 mov edx, edi
    CallAt(c, 0x0002BDC0, 0x0021A5FA);  // 0021A5F5 call 0x0002BDC0
    c.esp = c.esp + 0x4u;  // 0021A5FA add esp, 0x04
    if (c.eax == 0) goto loc_0021A7F9;  // 0021A5FF jz 0x0021A7F9
    LoadSS(c, 0, R32(c.edi + 0x78Cu));  // 0021A605 movss xmm0, dword ptr [edi+0x78C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x3A0u);  // 0021A60D subss xmm0, [edi+0x3A0]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0021A615 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.edi + 0x790u));  // 0021A61B movss xmm0, dword ptr [edi+0x790]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x3A4u);  // 0021A623 subss xmm0, [edi+0x3A4]
    c.esi = c.ebx;  // 0021A62B mov esi, ebx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0021A62D movss [esp+0x34], xmm0
    CallAt(c, 0x00297700, 0x0021A638);  // 0021A633 call 0x00297700
    c.eax = R32(c.esp + 0x2Cu);  // 0021A638 mov eax, [esp+0x2C]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0021A63C movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 0021A641 movss xmm2, dword ptr [eax]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x30u);  // 0021A645 mulss xmm1, [esp+0x30]
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x34u);  // 0021A64B mulss xmm2, [esp+0x34]
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0021A654 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB58u);  // 0021A65A mulss xmm0, [0x0083EB58]
    if (fa >= fb) {  // 0021A662 jb 0x0021A6EB
        c.ecx = R32(c.edi);  // 0021A668 mov ecx, [edi]
        ua = uint32_t(R8(c.ecx + 0x2A4u)); ub = 0x4u;
        LoadSS(c, 2, R32(c.edi + 0x3ACu));  // 0021A671 movss xmm2, dword ptr [edi+0x3AC]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0021A679 mulss xmm2, xmm0
        if ((ua & ub) == 0) {  // 0021A67D jnz 0x0021A6A8
            c.xmm[1] = X86Xmm{};  // 0021A67F xorps xmm1, xmm1
            c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0021A682 subss xmm1, xmm2
            W32(c.edi + 0x2C4u, c.xmm[1].u[0]);  // 0021A686 movss [edi+0x2C4], xmm1
            LoadSS(c, 1, R32(c.ebx));  // 0021A68E movss xmm1, dword ptr [ebx]
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0021A692 mulss xmm1, xmm0
            W32(c.edi + 0x2C8u, c.xmm[1].u[0]);  // 0021A696 movss [edi+0x2C8], xmm1
            c.ebp = 0x8u;  // 0021A69E mov ebp, 0x08
            goto loc_0021A768;  // 0021A6A3 jmp 0x0021A768
        }
        LoadSS(c, 1, R32(0x83ECA4u));  // 0021A6A8 movss xmm1, dword ptr [0x0083ECA4]
        LoadSS(c, 3, R32(c.edi + 0x2C4u));  // 0021A6B0 movss xmm3, dword ptr [edi+0x2C4]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0021A6B8 mulss xmm2, xmm1
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 0021A6BC subss xmm3, xmm2
        LoadSS(c, 2, R32(c.ebx));  // 0021A6C0 movss xmm2, dword ptr [ebx]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0021A6C4 mulss xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0021A6C8 mulss xmm2, xmm1
        c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.edi + 0x2C8u);  // 0021A6CC addss xmm2, [edi+0x2C8]
        W32(c.edi + 0x2C4u, c.xmm[3].u[0]);  // 0021A6D4 movss [edi+0x2C4], xmm3
        W32(c.edi + 0x2C8u, c.xmm[2].u[0]);  // 0021A6DC movss [edi+0x2C8], xmm2
        c.ebp = 0x8u;  // 0021A6E4 mov ebp, 0x08
        goto loc_0021A768;  // 0021A6E9 jmp 0x0021A768
    }
    c.edx = R32(c.edi);  // 0021A6EB mov edx, [edi]
    if ((uint32_t(R8(c.edx + 0x2A4u)) & 0x8u) == 0) {  // 0021A6F4 jnz 0x0021A71B
        LoadSS(c, 1, R32(c.edi + 0x3ACu));  // 0021A6F6 movss xmm1, dword ptr [edi+0x3AC]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0021A6FE mulss xmm1, xmm0
        W32(c.edi + 0x2C4u, c.xmm[1].u[0]);  // 0021A702 movss [edi+0x2C4], xmm1
        LoadSS(c, 1, R32(c.ebx));  // 0021A70A movss xmm1, dword ptr [ebx]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0021A70E mulss xmm1, xmm0
        c.xmm[0] = X86Xmm{};  // 0021A712 xorps xmm0, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0021A715 subss xmm0, xmm1
        goto loc_0021A75B;  // 0021A719 jmp 0x0021A75B
    }
    LoadSS(c, 2, R32(c.edi + 0x3ACu));  // 0021A71B movss xmm2, dword ptr [edi+0x3AC]
    LoadSS(c, 1, R32(0x83ECA4u));  // 0021A723 movss xmm1, dword ptr [0x0083ECA4]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0021A72B mulss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0021A72F mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.edi + 0x2C4u);  // 0021A733 addss xmm2, [edi+0x2C4]
    W32(c.edi + 0x2C4u, c.xmm[2].u[0]);  // 0021A73B movss [edi+0x2C4], xmm2
    LoadSS(c, 2, R32(c.ebx));  // 0021A743 movss xmm2, dword ptr [ebx]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0021A747 mulss xmm2, xmm0
    LoadSS(c, 0, R32(c.edi + 0x2C8u));  // 0021A74B movss xmm0, dword ptr [edi+0x2C8]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0021A753 mulss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0021A757 subss xmm0, xmm2
loc_0021A75B:
    W32(c.edi + 0x2C8u, c.xmm[0].u[0]);  // 0021A75B movss [edi+0x2C8], xmm0
    c.ebp = 0x4u;  // 0021A763 mov ebp, 0x04
loc_0021A768:
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0021A768 movss xmm0, dword ptr [esp+0x3C]
    c.eax = R32(c.esp + 0x1Cu);  // 0021A76E mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 0021A772 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x28u);  // 0021A776 mov edx, [esp+0x28]
    W32(c.edi + 0x2A0u, c.xmm[0].u[0]);  // 0021A77A movss [edi+0x2A0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 0021A782 movss xmm0, dword ptr [esp+0x40]
    W32(c.edi + 0x2A4u, c.xmm[0].u[0]);  // 0021A788 movss [edi+0x2A4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0021A790 movss xmm0, dword ptr [esp+0x44]
    W32(c.edi + 0x2A8u, c.xmm[0].u[0]);  // 0021A796 movss [edi+0x2A8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0021A79E movss xmm0, dword ptr [esp+0x24]
    W32(c.edi + 0x2B0u, c.eax);  // 0021A7A4 mov [edi+0x2B0], eax
    c.eax = R32(c.edi);  // 0021A7AA mov eax, [edi]
    W32(c.edi + 0x2B8u, c.ecx);  // 0021A7AC mov [edi+0x2B8], ecx
    W32(c.edi + 0x2BCu, c.xmm[0].u[0]);  // 0021A7B2 movss [edi+0x2BC], xmm0
    W32(c.edi + 0x2B4u, c.edx);  // 0021A7BA mov [edi+0x2B4], edx
    c.ecx = R32(c.eax + 0x140u);  // 0021A7C0 mov ecx, [eax+0x140]
    W32(c.edi + 0x290u, c.ecx);  // 0021A7C6 mov [edi+0x290], ecx
    c.edx = R32(c.eax + 0x144u);  // 0021A7CC mov edx, [eax+0x144]
    c.esi = c.edi + 0x290u;  // 0021A7D2 lea esi, [edi+0x290]
    W32(c.edi + 0x294u, c.edx);  // 0021A7D8 mov [edi+0x294], edx
    c.eax = R32(c.edi);  // 0021A7DE mov eax, [edi]
    c.ecx = R32(c.eax + 0x148u);  // 0021A7E0 mov ecx, [eax+0x148]
    W32(c.edi + 0x298u, c.ecx);  // 0021A7E6 mov [edi+0x298], ecx
    CallAt(c, 0x00212200, 0x0021A7F1);  // 0021A7EC call 0x00212200
    if (c.eax == 0) goto loc_0021A5C3;  // 0021A7F3 jz 0x0021A5C3
loc_0021A7F9:
    c.ebx = R32(c.esp + 0x18u);  // 0021A7F9 mov ebx, [esp+0x18]
loc_0021A7FD:
    c.ecx = R32(c.edi);  // 0021A7FD mov ecx, [edi]
    c.eax = R32(c.ecx + 0x2A4u);  // 0021A7FF mov eax, [ecx+0x2A4]
    c.eax = c.eax & 0xCu;  // 0021A805 and eax, 0x0C
    if (c.eax == 0) goto loc_0021A83B;  // 0021A808 jz 0x0021A83B
    if (c.ebp == 0) goto loc_0021A828;  // 0021A80C jz 0x0021A828
    if (c.ebp == c.eax) goto loc_0021A828;  // 0021A810 jz 0x0021A828
    c.eax = R32(c.ecx + 0x2A4u);  // 0021A812 mov eax, [ecx+0x2A4]
    c.eax = c.eax & 0xFFFFFFF3u;  // 0021A818 and eax, 0xFFFFFFF3
    c.esi = 0x1u;  // 0021A81B mov esi, 0x01
    W32(c.ecx + 0x2A4u, c.eax);  // 0021A820 mov [ecx+0x2A4], eax
    goto loc_0021A83D;  // 0021A826 jmp 0x0021A83D
loc_0021A828:
    c.eax = R32(c.ecx + 0x2A4u);  // 0021A828 mov eax, [ecx+0x2A4]
    c.esi = 0u;  // 0021A82E xor esi, esi
    c.eax = c.eax & 0xFFFFFFF3u;  // 0021A830 and eax, 0xFFFFFFF3
    W32(c.ecx + 0x2A4u, c.eax);  // 0021A833 mov [ecx+0x2A4], eax
    goto loc_0021A83D;  // 0021A839 jmp 0x0021A83D
loc_0021A83B:
    c.esi = 0u;  // 0021A83B xor esi, esi
loc_0021A83D:
    c.eax = R32(c.edi);  // 0021A83D mov eax, [edi]
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) | c.ebp);  // 0021A83F or [eax+0x2A4], ebp
    if (R32(c.ebx) == 0x0u) goto loc_0021AA3D;  // 0021A848 jz 0x0021AA3D
    c.eax = c.ebx;  // 0021A84E mov eax, ebx
    CallAt(c, 0x00013860, 0x0021A855);  // 0021A850 call 0x00013860
    if (c.eax == 0) goto loc_0021AA3D;  // 0021A857 jz 0x0021AA3D
    if (c.esi != 0) goto loc_0021A8DD;  // 0021A85F jnz 0x0021A8DD
    c.eax = c.edi + 0x3C0u;  // 0021A861 lea eax, [edi+0x3C0]
    CallAt(c, 0x001FAEC0, 0x0021A86C);  // 0021A867 call 0x001FAEC0
    c.esi = c.eax;  // 0021A86C mov esi, eax
    if (c.esi != 0) goto loc_0021A8DD;  // 0021A870 jnz 0x0021A8DD
    c.eax = R32(c.edi);  // 0021A872 mov eax, [edi]
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 0021A874 movss xmm0, dword ptr [eax+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x290u);  // 0021A87C subss xmm0, [edi+0x290]
    LoadSS(c, 1, R32(c.eax + 0x144u));  // 0021A884 movss xmm1, dword ptr [eax+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x294u);  // 0021A88C subss xmm1, [edi+0x294]
    c.eax = c.eax + 0x140u;  // 0021A894 add eax, 0x140
    c.xmm[2] = c.xmm[0];  // 0021A899 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0021A89C mulss xmm2, xmm0
    LoadSS(c, 0, R32(c.edi + 0x2C4u));  // 0021A8A0 movss xmm0, dword ptr [edi+0x2C4]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[1].f[0];  // 0021A8A8 mulss xmm1, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 0021A8AC addss xmm1, xmm2
    LoadSS(c, 2, R32(c.edi + 0x2C8u));  // 0021A8B0 movss xmm2, dword ptr [edi+0x2C8]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];  // 0021A8B8 mulss xmm0, xmm0
    c.xmm[3] = c.xmm[2];  // 0021A8BC movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 0021A8BF mulss xmm3, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0021A8C3 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F028u);  // 0021A8C7 mulss xmm0, [0x0083F028]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0021A8D2 jbe 0x0021A8DB
        c.esi = 0x1u;  // 0021A8D4 mov esi, 0x01
        goto loc_0021A8DD;  // 0021A8D9 jmp 0x0021A8DD
    }
    c.esi = 0u;  // 0021A8DB xor esi, esi
loc_0021A8DD:
    c.eax = c.esp + 0x14u;  // 0021A8DD lea eax, [esp+0x14]
    CallAt(c, 0x00013860, 0x0021A8E6);  // 0021A8E1 call 0x00013860
    c.ecx = R32(c.eax + 0x244u);  // 0021A8E6 mov ecx, [eax+0x244]
    if (c.ecx != 0) goto loc_0021A9CE;  // 0021A8EE jnz 0x0021A9CE
    c.eax = c.ebx;  // 0021A8F4 mov eax, ebx
    CallAt(c, 0x00013860, 0x0021A8FB);  // 0021A8F6 call 0x00013860
    c.ecx = R32(c.eax + 0x244u);  // 0021A8FB mov ecx, [eax+0x244]
    if (c.ecx != 0) goto loc_0021A9CE;  // 0021A903 jnz 0x0021A9CE
    if (c.esi == 0) goto loc_0021AA3D;  // 0021A90B jz 0x0021AA3D
    LoadSS(c, 0, R32(c.edi + 0x3C0u));  // 0021A911 movss xmm0, dword ptr [edi+0x3C0]
    c.esi = R32(c.edi + 0x77Cu);  // 0021A919 mov esi, [edi+0x77C]
    c.ebx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x740u)))));  // 0021A91F movsx ebx, word ptr [edi+0x740]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0021A926 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.edi + 0x3C4u));  // 0021A92C movss xmm0, dword ptr [edi+0x3C4]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0021A934 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.edi + 0x3C8u));  // 0021A93A movss xmm0, dword ptr [edi+0x3C8]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0021A942 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.edi + 0x750u));  // 0021A948 movss xmm0, dword ptr [edi+0x750]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0021A950 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.edi + 0x754u));  // 0021A956 movss xmm0, dword ptr [edi+0x754]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0021A95E movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.edi + 0x758u));  // 0021A964 movss xmm0, dword ptr [edi+0x758]
    c.esi = c.esi >> 4u;  // 0021A96C shr esi, 0x04
    c.esi = c.esi & 0x1u;  // 0021A96F and esi, 0x01
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0021A972 movss [esp+0x44], xmm0
    CallAt(c, 0x001FFDB0, 0x0021A97D);  // 0021A978 call 0x001FFDB0
    Push(c, c.esi);  // 0021A97D push esi
    Push(c, 0x0u);  // 0021A97E push 0x00
    Push(c, 0x0u);  // 0021A980 push 0x00
    c.edx = c.esp + 0x3Cu;  // 0021A982 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0021A986 push edx
    Push(c, c.edi);  // 0021A987 push edi
    c.eax = 0u;  // 0021A988 xor eax, eax
    CallAt(c, 0x0021A030, 0x0021A98F);  // 0021A98A call 0x0021A030
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0021A98F movss xmm0, dword ptr [esp+0x3C]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x740u)))));  // 0021A995 movsx eax, word ptr [edi+0x740]
    ua = c.ebx; ub = c.eax;
    W32(c.edi + 0x750u, c.xmm[0].u[0]);  // 0021A99E movss [edi+0x750], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 0021A9A6 movss xmm0, dword ptr [esp+0x40]
    W32(c.edi + 0x754u, c.xmm[0].u[0]);  // 0021A9AC movss [edi+0x754], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0021A9B4 movss xmm0, dword ptr [esp+0x44]
    W32(c.edi + 0x758u, c.xmm[0].u[0]);  // 0021A9BA movss [edi+0x758], xmm0
    if (ua != ub) goto loc_0021AA39;  // 0021A9C2 jnz 0x0021AA39
    c.ebp = Pop(c);  // 0021A9C4 pop ebp
    c.ebx = Pop(c);  // 0021A9C5 pop ebx
    c.edi = Pop(c);  // 0021A9C6 pop edi
    c.eax = 0u;  // 0021A9C7 xor eax, eax
    c.esi = Pop(c);  // 0021A9C9 pop esi
    c.esp = c.esp + 0x38u;  // 0021A9CA add esp, 0x38
    return Ret(c);  // 0021A9CD ret
loc_0021A9CE:
    c.eax = c.esp + 0x14u;  // 0021A9CE lea eax, [esp+0x14]
    CallAt(c, 0x00013860, 0x0021A9D7);  // 0021A9D2 call 0x00013860
    c.ecx = R32(c.eax + 0x244u);  // 0021A9D7 mov ecx, [eax+0x244]
    ua = c.ecx;
    c.eax = c.esp + 0x14u;  // 0021A9DF lea eax, [esp+0x14]
    if (ua == 0) {  // 0021A9E3 jnz 0x0021A9E7
        c.eax = c.ebx;  // 0021A9E5 mov eax, ebx
    }
    ua = uint32_t(R16(c.edi + 0x744u)); ub = 0x0u;
    c.ecx = R32(c.eax);  // 0021A9EF mov ecx, [eax]
    W32(c.edi + 0x74Cu, c.ecx);  // 0021A9F1 mov [edi+0x74C], ecx
    if (ua == ub) {  // 0021A9F7 jnz 0x0021AA02
        W16(c.edi + 0x744u, uint16_t(0xFFFFu));  // 0021A9F9 mov word ptr [edi+0x744], 0xFFFF
    }
    if (c.esi != 0) {  // 0021AA04 jz 0x0021AA26
        c.eax = c.esp + 0x14u;  // 0021AA06 lea eax, [esp+0x14]
        CallAt(c, 0x00013860, 0x0021AA0F);  // 0021AA0A call 0x00013860
        c.ecx = R32(c.eax + 0x244u);  // 0021AA0F mov ecx, [eax+0x244]
        if (c.ecx != 0) goto loc_0021AA3D;  // 0021AA17 jnz 0x0021AA3D
        c.ebp = Pop(c);  // 0021AA19 pop ebp
        c.ebx = Pop(c);  // 0021AA1A pop ebx
        c.edi = Pop(c);  // 0021AA1B pop edi
        c.eax = 0x1u;  // 0021AA1C mov eax, 0x01
        c.esi = Pop(c);  // 0021AA21 pop esi
        c.esp = c.esp + 0x38u;  // 0021AA22 add esp, 0x38
        return Ret(c);  // 0021AA25 ret
    }
    c.ebp = Pop(c);  // 0021AA26 pop ebp
    W32(c.ebx, 0x0u);  // 0021AA27 mov dword ptr [ebx], 0x00
    c.ebx = Pop(c);  // 0021AA2D pop ebx
    c.edi = Pop(c);  // 0021AA2E pop edi
    c.eax = 0x1u;  // 0021AA2F mov eax, 0x01
    c.esi = Pop(c);  // 0021AA34 pop esi
    c.esp = c.esp + 0x38u;  // 0021AA35 add esp, 0x38
    return Ret(c);  // 0021AA38 ret
loc_0021AA39:
    c.ebx = R32(c.esp + 0x18u);  // 0021AA39 mov ebx, [esp+0x18]
loc_0021AA3D:
    c.edx = R32(c.esp + 0x14u);  // 0021AA3D mov edx, [esp+0x14]
    c.ebp = Pop(c);  // 0021AA41 pop ebp
    W32(c.ebx, c.edx);  // 0021AA42 mov [ebx], edx
    c.ebx = Pop(c);  // 0021AA44 pop ebx
    c.edi = Pop(c);  // 0021AA45 pop edi
    c.eax = 0x1u;  // 0021AA46 mov eax, 0x01
    c.esi = Pop(c);  // 0021AA4B pop esi
    c.esp = c.esp + 0x38u;  // 0021AA4C add esp, 0x38
    return Ret(c);  // 0021AA4F ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0020D430) { decomp::Actor_UpdateAimBlend(ctx); }
DECOMP_FUNC(0020ED10) { decomp::ActorMove_StepSlideMove(ctx); }
DECOMP_FUNC(0020DA90) { decomp::Actor_ProbeGroundSlope(ctx); }
DECOMP_FUNC(0021A260) { decomp::Actor_MoveAlongPath(ctx); }
