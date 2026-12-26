// cgame/cg_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// CG_OffsetThirdPersonView (002873E0)
// Quake III's CG_OffsetThirdPersonView, as this game has it: the eye raised by the view height, a focus point 512
// ahead (pitch at most 45; a dead player looks along the stat at 0x00972654), the view pulled back by
// cg_thirdPersonRange at cg_thirdPersonAngle and traced against the world (a 0x98ee80..0x98ee70 box; on a hit traced
// again, a little higher), the pitch made to look at the focus point (the game's inlined atan2) and the yaw turned
void CG_OffsetThirdPersonView(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002873E0 push ebp
    c.ebp = c.esp;  // 002873E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002873E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA8u;  // 002873E6 sub esp, 0xA8
    c.eax = R32(0x98EE90u);  // 002873EC mov eax, [0x0098EE90]
    ua = (c.eax & 0xFF); ub = 0x1u;
    Push(c, c.esi);  // 002873F3 push esi
    Push(c, c.edi);  // 002873F4 push edi
    if ((ua & ub) == 0) {  // 002873F5 jnz 0x0028742B
        LoadSS(c, 0, R32(0x83F184u));  // 002873F7 movss xmm0, dword ptr [0x0083F184]
        c.eax = c.eax | 0x1u;  // 002873FF or eax, 0x01
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00287402 movss [esp+0x2C], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00287408 movss [esp+0x28], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0028740E movss [esp+0x24], xmm0
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00287414 movss [esp+0x20], xmm0
        c.xmm[0] = M128(c.esp + 0x20u);  // 0028741A movaps xmm0, [esp+0x20]
        W32(0x98EE90u, c.eax);  // 0028741F mov [0x0098EE90], eax
        M128(0x98EE80u) = c.xmm[0];  // 00287424 movaps [0x0098EE80], xmm0
    }
    if (((c.eax & 0xFF) & 0x2u) == 0) {  // 0028742D jnz 0x00287463
        LoadSS(c, 0, R32(0x83100Cu));  // 0028742F movss xmm0, dword ptr [0x0083100C]
        c.eax = c.eax | 0x2u;  // 00287437 or eax, 0x02
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0028743A movss [esp+0x2C], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00287440 movss [esp+0x28], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00287446 movss [esp+0x24], xmm0
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0028744C movss [esp+0x20], xmm0
        c.xmm[0] = M128(c.esp + 0x20u);  // 00287452 movaps xmm0, [esp+0x20]
        W32(0x98EE90u, c.eax);  // 00287457 mov [0x0098EE90], eax
        M128(0x98EE70u) = c.xmm[0];  // 0028745C movaps [0x0098EE70], xmm0
    }
    LoadSS(c, 0, R32(0x972BB8u));  // 00287463 movss xmm0, dword ptr [0x00972BB8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x9725FCu));  // 0028746B addss xmm0, [0x009725FC]
    ua = R32(0x972574u); ub = 0x4u;
    LoadSS(c, 1, R32(0x972BF0u));  // 0028747A movss xmm1, dword ptr [0x00972BF0]
    W32(0x972BB8u, c.xmm[0].u[0]);  // 00287482 movss [0x00972BB8], xmm0
    LoadSS(c, 0, R32(0x972BF4u));  // 0028748A movss xmm0, dword ptr [0x00972BF4]
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 00287492 movss [esp+0x48], xmm1
    if (int32_t(ua) >= int32_t(ub)) {  // 00287498 jl 0x002874AA
        c.xmm[0].f[0] = float(int32_t(R32(0x972654u)));  // 0028749A cvtsi2ss xmm0, [0x00972654]
        W32(0x972BF4u, c.xmm[0].u[0]);  // 002874A2 movss [0x00972BF4], xmm0
    }
    LoadSS(c, 2, R32(0x83EF1Cu));  // 002874AA movss xmm2, dword ptr [0x0083EF1C]
    if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 002874B5 jbe 0x002874BD
        W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 002874B7 movss [esp+0x48], xmm2
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 002874BD mulss xmm0, [0x0083EDD8]
    Push(c, c.ecx);  // 002874C5 push ecx
    c.ecx = c.esp + 0x3Cu;  // 002874C6 lea ecx, [esp+0x3C]
    c.eax = c.esp + 0x1Cu;  // 002874CA lea eax, [esp+0x1C]
    W32(c.esp, c.xmm[0].u[0]);  // 002874CE movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x002874D8);  // 002874D3 call 0x000110F0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 002874D8 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 002874DE mulss xmm0, [0x0083EDD8]
    c.ecx = c.esp + 0x18u;  // 002874E6 lea ecx, [esp+0x18]
    c.eax = c.esp + 0x20u;  // 002874EA lea eax, [esp+0x20]
    W32(c.esp, c.xmm[0].u[0]);  // 002874EE movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x002874F8);  // 002874F3 call 0x000110F0
    x87_push(c, double(F(0x972BF0u)));  // 002874F8 fld [0x00972BF0]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 002874FE movss xmm2, dword ptr [esp+0x18]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 00287504 fmul [0x0083ECB0]
    LoadSS(c, 3, R32(0x83EBF4u));  // 0028750A movss xmm3, dword ptr [0x0083EBF4]
    LoadSS(c, 4, R32(0x972BB0u));  // 00287512 movss xmm4, dword ptr [0x00972BB0]
    c.xmm[1] = X86Xmm{};  // 0028751A xorps xmm1, xmm1
    FstpF(c, 0x972BF0u);  // 0028751D fstp [0x00972BF0]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x20u);  // 00287523 subss xmm1, [esp+0x20]
    LoadSS(c, 5, R32(0x972BB4u));  // 00287529 movss xmm5, dword ptr [0x00972BB4]
    c.xmm[0] = c.xmm[2];  // 00287531 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 00287534 mulss xmm0, [esp+0x3C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x1Cu));  // 0028753A mulss xmm2, [esp+0x1C]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00287540 movss [esp+0x58], xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00287546 mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0028754A addss xmm0, xmm4
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 0028754E movss [esp+0x60], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00287554 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x972BB8u));  // 0028755A movss xmm0, dword ptr [0x00972BB8]
    c.eax = c.esp + 0x58u;  // 00287562 lea eax, [esp+0x58]
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 00287566 movss [esp+0x5C], xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0028756C mulss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00287570 addss xmm1, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ED78u));  // 00287574 addss xmm0, [0x0083ED78]
    Push(c, c.eax);  // 0028757C push eax
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0028757D mulss xmm2, xmm3
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 00287581 addss xmm2, xmm5
    Push(c, 0x972BF0u);  // 00287585 push 0x972BF0
    c.esi = c.esp + 0xB0u;  // 0028758A lea esi, [esp+0xB0]
    c.edi = c.esp + 0x54u;  // 00287591 lea edi, [esp+0x54]
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 00287595 movss [esp+0x4C], xmm2
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 0028759B movss [esp+0x50], xmm1
    W32(c.esp + 0x2Cu, c.xmm[4].u[0]);  // 002875A1 movss [esp+0x2C], xmm4
    W32(c.esp + 0x30u, c.xmm[5].u[0]);  // 002875A7 movss [esp+0x30], xmm5
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002875AD movss [esp+0x34], xmm0
    CallAt(c, 0x002A2AF0, 0x002875B8);  // 002875B3 call 0x002A2AF0
    LoadSS(c, 0, R32(0x94C8C0u));  // 002875B8 movss xmm0, dword ptr [0x0094C8C0]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EB60u);  // 002875C0 divss xmm0, [0x0083EB60]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED00u));  // 002875C8 mulss xmm0, [0x0083ED00]
    c.esp = c.esp + 0x8u;  // 002875D0 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 002875D3 lea ecx, [esp+0x18]
    c.eax = c.esp + 0x3Cu;  // 002875D7 lea eax, [esp+0x3C]
    W32(c.esp, c.xmm[0].u[0]);  // 002875DB movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x002875E5);  // 002875E0 call 0x000110F0
    LoadSS(c, 4, R32(0x94ADF0u));  // 002875E5 movss xmm4, dword ptr [0x0094ADF0]
    c.xmm[1] = X86Xmm{};  // 002875ED xorps xmm1, xmm1
    c.xmm[2] = c.xmm[4];  // 002875F0 movaps xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x18u));  // 002875F3 mulss xmm2, [esp+0x18]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x3Cu));  // 002875F9 mulss xmm4, [esp+0x3C]
    c.xmm[0] = c.xmm[1];  // 002875FF movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00287602 subss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 00287606 subss xmm1, xmm4
    c.xmm[2] = c.xmm[0];  // 0028760A movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x58u));  // 0028760D mulss xmm2, [esp+0x58]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x24u));  // 00287613 addss xmm2, [esp+0x24]
    c.xmm[4] = c.xmm[1];  // 00287619 movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x4Cu));  // 0028761C mulss xmm4, [esp+0x4C]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00287622 addss xmm4, xmm2
    c.xmm[3] = c.xmm[0];  // 00287626 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x5Cu));  // 00287629 mulss xmm3, [esp+0x5C]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.esp + 0x28u));  // 0028762F addss xmm3, [esp+0x28]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x60u));  // 00287635 mulss xmm0, [esp+0x60]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 0028763B addss xmm0, [esp+0x2C]
    c.xmm[2] = c.xmm[1];  // 00287641 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x50u));  // 00287644 mulss xmm2, [esp+0x50]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x54u));  // 0028764A mulss xmm1, [esp+0x54]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00287650 addss xmm2, xmm3
    W32(c.esp + 0x24u, c.xmm[4].u[0]);  // 00287654 movss [esp+0x24], xmm4
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 0028765A movss [esp+0x28], xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00287660 addss xmm1, xmm0
    c.ecx = R32(0x9725CCu);  // 00287664 mov ecx, [0x009725CC]
    Push(c, c.ecx);  // 0028766A push ecx
    Push(c, 0x98EE70u);  // 0028766B push 0x98EE70
    Push(c, 0x98EE80u);  // 00287670 push 0x98EE80
    c.edx = c.esp + 0x70u;  // 00287675 lea edx, [esp+0x70]
    Push(c, 0x972BB0u);  // 00287679 push 0x972BB0
    Push(c, c.edx);  // 0028767E push edx
    c.eax = 0x11u;  // 0028767F mov eax, 0x11
    c.ecx = c.esp + 0x38u;  // 00287684 lea ecx, [esp+0x38]
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 00287688 movss [esp+0x40], xmm1
    CallAt(c, 0x00286D00, 0x00287693);  // 0028768E call 0x00286D00
    x87_push(c, double(F(c.esp + 0x98u)));  // 00287693 fld [esp+0x98]
    { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 0028769A fld [0x0083EB10]
    c.esp = c.esp + 0x18u;  // 002876A0 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002876A3 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002876A5 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002876A7 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002876AB jnp 0x00287739
        c.eax = R32(0x9725CCu);  // 002876B1 mov eax, [0x009725CC]
        LoadSS(c, 0, R32(c.esp + 0x60u));  // 002876B6 movss xmm0, dword ptr [esp+0x60]
        Push(c, c.eax);  // 002876BC push eax
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002876BD movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(c.esp + 0x68u));  // 002876C3 movss xmm0, dword ptr [esp+0x68]
        Push(c, 0x98EE70u);  // 002876C9 push 0x98EE70
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002876CE movss [esp+0x2C], xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 002876D4 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x88u);  // 002876DC subss xmm0, [esp+0x88]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EEACu));  // 002876E5 mulss xmm0, [0x0083EEAC]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x70u));  // 002876ED addss xmm0, [esp+0x70]
        Push(c, 0x98EE80u);  // 002876F3 push 0x98EE80
        c.ecx = c.esp + 0x6Cu;  // 002876F8 lea ecx, [esp+0x6C]
        Push(c, 0x972BB0u);  // 002876FC push 0x972BB0
        Push(c, c.ecx);  // 00287701 push ecx
        c.eax = 0x11u;  // 00287702 mov eax, 0x11
        c.ecx = c.esp + 0x34u;  // 00287707 lea ecx, [esp+0x34]
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0028770B movss [esp+0x3C], xmm0
        CallAt(c, 0x00286D00, 0x00287716);  // 00287711 call 0x00286D00
        LoadSS(c, 0, R32(c.esp + 0x74u));  // 00287716 movss xmm0, dword ptr [esp+0x74]
        LoadSS(c, 1, R32(c.esp + 0x7Cu));  // 0028771C movss xmm1, dword ptr [esp+0x7C]
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00287722 movss [esp+0x34], xmm0
        LoadSS(c, 0, R32(c.esp + 0x78u));  // 00287728 movss xmm0, dword ptr [esp+0x78]
        c.esp = c.esp + 0x14u;  // 0028772E add esp, 0x14
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00287731 movss [esp+0x24], xmm0
        goto loc_0028773F;  // 00287737 jmp 0x0028773F
    }
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00287739 movss xmm1, dword ptr [esp+0x28]
loc_0028773F:
    x87_push(c, double(F(c.esp + 0x3Cu)));  // 0028773F fld [esp+0x3C]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00287743 movss xmm0, dword ptr [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00287749 fsub [esp+0x20]
    W32(0x972BB0u, c.xmm[0].u[0]);  // 0028774D movss [0x00972BB0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00287755 movss xmm0, dword ptr [esp+0x24]
    W32(0x972BB4u, c.xmm[0].u[0]);  // 0028775B movss [0x00972BB4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00287763 movss xmm0, dword ptr [esp+0x44]
    FstpF(c, c.esp + 0x3Cu);  // 00287769 fstp [esp+0x3C]
    x87_push(c, double(F(c.esp + 0x40u)));  // 0028776D fld [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00287771 subss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00287775 fsub [esp+0x24]
    W32(0x972BB8u, c.xmm[1].u[0]);  // 00287779 movss [0x00972BB8], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00287781 movss [esp+0x44], xmm0
    FstpF(c, c.esp + 0x40u);  // 00287787 fstp [esp+0x40]
    x87_push(c, double(F(c.esp + 0x40u)));  // 0028778B fld [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0028778F fmul [esp+0x40]
    x87_push(c, double(F(c.esp + 0x3Cu)));  // 00287793 fld [esp+0x3C]
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00287797 fmul [esp+0x3C]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0028779B faddp st1, st0
    CallAt(c, 0x0033ACF4, 0x002877A2);  // 0028779D call 0x0033ACF4
    FstpF(c, c.esp + 0x14u);  // 002877A2 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002877A6 fld [esp+0x14]
    FstpF(c, c.esp + 0x1Cu);  // 002877AA fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 002877AE fld [esp+0x1C]
    x87_push(c, double(F(0x83EB20u)));  // 002877B2 fld [0x0083EB20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002877B8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002877BA fstp st0
    if (da > db) {  // 002877BC jbe 0x002877CC
        LoadSS(c, 0, R32(0x83EB20u));  // 002877BE movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002877C6 movss [esp+0x1C], xmm0
    }
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 002877CC fld [esp+0x1C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002877D0 fabs
    FstpF(c, c.esp + 0x14u);  // 002877D2 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002877D6 fld [esp+0x14]
    FstpF(c, c.esp + 0x38u);  // 002877DA fstp [esp+0x38]
    x87_push(c, double(F(c.esp + 0x44u)));  // 002877DE fld [esp+0x44]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002877E2 fabs
    FstpF(c, c.esp + 0x14u);  // 002877E4 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002877E8 fld [esp+0x14]
    FstpF(c, c.esp + 0x18u);  // 002877EC fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 002877F0 fld [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002877F4 fadd [esp+0x38]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 002877F8 fld [0x0083ED20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002877FE fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00287800 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00287802 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00287806 jp 0x00287810
        c.xmm[0] = X86Xmm{};  // 00287808 xorps xmm0, xmm0
        goto loc_00287A78;  // 0028780B jmp 0x00287A78
    }
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 00287810 fld [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00287814 fmul [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x44u)));  // 00287818 fld [esp+0x44]
    { uint32_t ea = (uint32_t)(c.esp + 0x44u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0028781C fmul [esp+0x44]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00287820 faddp st1, st0
    CallAt(c, 0x0033ACF4, 0x00287827);  // 00287822 call 0x0033ACF4
    FstpF(c, c.esp + 0x14u);  // 00287827 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 0028782B fld [esp+0x14]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0028782F movss xmm0, dword ptr [esp+0x18]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00287835 fdivr [0x0083EB20]
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0028783B movss xmm1, dword ptr [esp+0x38]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    FstpF(c, c.esp + 0x14u);  // 00287844 fstp [esp+0x14]
    LoadSS(c, 4, R32(c.esp + 0x14u));  // 00287848 movss xmm4, dword ptr [esp+0x14]
    if (fa > fb) {  // 0028784E jbe 0x00287961
        LoadSS(c, 0, R32(0x83EB24u));  // 00287854 movss xmm0, dword ptr [0x0083EB24]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0028785C mulss xmm4, xmm1
        fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
        W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 00287863 movss [esp+0x18], xmm4
        if (fa > fb) {  // 00287869 jbe 0x002878BF
            c.xmm[2] = c.xmm[4];  // 0028786B movaps xmm2, xmm4
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 0028786E mulss xmm2, xmm4
            c.xmm[0] = c.xmm[2];  // 00287872 movaps xmm0, xmm2
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00287875 mulss xmm0, xmm4
            c.xmm[1] = c.xmm[0];  // 00287879 movaps xmm1, xmm0
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 0028787C mulss xmm0, [0x0083EE9C]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00287884 mulss xmm1, xmm2
            c.xmm[3] = c.xmm[1];  // 00287888 movaps xmm3, xmm1
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 0028788B mulss xmm1, [0x0083EE98]
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00287893 mulss xmm3, xmm2
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 00287897 mulss xmm3, [0x0083EE94]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0028789F addss xmm1, xmm3
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002878A3 addss xmm0, xmm1
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002878A7 addss xmm0, xmm4
            c.xmm[4] = c.xmm[0];  // 002878AB movaps xmm4, xmm0
            LoadSS(c, 0, R32(0x83ED0Cu));  // 002878AE movss xmm0, dword ptr [0x0083ED0C]
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002878B6 subss xmm0, xmm4
            goto loc_00287A51;  // 002878BA jmp 0x00287A51
        }
        x87_push(c, double(F(0x83EB20u)));  // 002878BF fld [0x0083EB20]
        { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002878C5 fsub [esp+0x18]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002878C9 fmul [0x0083EB24]
        FstpF(c, c.esp + 0x14u);  // 002878CF fstp [esp+0x14]
        x87_push(c, double(F(c.esp + 0x14u)));  // 002878D3 fld [esp+0x14]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002878D7 fabs
        FstpF(c, c.esp + 0x14u);  // 002878D9 fstp [esp+0x14]
        x87_push(c, double(F(c.esp + 0x14u)));  // 002878DD fld [esp+0x14]
        FstpF(c, c.esp + 0x14u);  // 002878E1 fstp [esp+0x14]
        x87_push(c, double(F(c.esp + 0x14u)));  // 002878E5 fld [esp+0x14]
        CallAt(c, 0x0033ACF4, 0x002878EE);  // 002878E9 call 0x0033ACF4
        FstpF(c, c.esp + 0x14u);  // 002878EE fstp [esp+0x14]
        x87_push(c, double(F(c.esp + 0x14u)));  // 002878F2 fld [esp+0x14]
        FstpF(c, c.esp + 0x18u);  // 002878F6 fstp [esp+0x18]
        LoadSS(c, 2, R32(c.esp + 0x18u));  // 002878FA movss xmm2, dword ptr [esp+0x18]
        c.xmm[3] = c.xmm[2];  // 00287900 movaps xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00287903 mulss xmm3, xmm2
        c.xmm[0] = c.xmm[3];  // 00287907 movaps xmm0, xmm3
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0028790A mulss xmm0, xmm2
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 0028790E mulss xmm2, [0x0083EBA8]
        c.xmm[1] = c.xmm[0];  // 00287916 movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 00287919 mulss xmm0, [0x0083EE90]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00287921 mulss xmm1, xmm3
        c.xmm[4] = c.xmm[1];  // 00287925 movaps xmm4, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 00287928 mulss xmm1, [0x0083ED2C]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 00287930 mulss xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 00287934 mulss xmm4, [0x0083EE8C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 0028793C subss xmm4, xmm1
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00287940 subss xmm4, xmm0
        LoadSS(c, 0, R32(0x83ED0Cu));  // 00287944 movss xmm0, dword ptr [0x0083ED0C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 0028794C subss xmm4, xmm2
        c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 00287950 addss xmm4, [0x0083EE88]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 00287958 subss xmm0, xmm4
        goto loc_00287A51;  // 0028795C jmp 0x00287A51
    }
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00287961 mulss xmm4, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 00287965 movss xmm0, dword ptr [0x0083EB24]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 00287970 movss [esp+0x18], xmm4
    if (fa > fb) {  // 00287976 jbe 0x002879BD
        c.xmm[2] = c.xmm[4];  // 00287978 movaps xmm2, xmm4
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 0028797B mulss xmm2, xmm4
        c.xmm[0] = c.xmm[2];  // 0028797F movaps xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00287982 mulss xmm0, xmm4
        c.xmm[1] = c.xmm[0];  // 00287986 movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 00287989 mulss xmm0, [0x0083EE9C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00287991 mulss xmm1, xmm2
        c.xmm[3] = c.xmm[1];  // 00287995 movaps xmm3, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 00287998 mulss xmm1, [0x0083EE98]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002879A0 mulss xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 002879A4 mulss xmm3, [0x0083EE94]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002879AC addss xmm1, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002879B0 addss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002879B4 addss xmm0, xmm4
        goto loc_00287A51;  // 002879B8 jmp 0x00287A51
    }
    x87_push(c, double(F(0x83EB20u)));  // 002879BD fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002879C3 fsub [esp+0x18]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002879C7 fmul [0x0083EB24]
    FstpF(c, c.esp + 0x14u);  // 002879CD fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002879D1 fld [esp+0x14]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002879D5 fabs
    FstpF(c, c.esp + 0x14u);  // 002879D7 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002879DB fld [esp+0x14]
    FstpF(c, c.esp + 0x14u);  // 002879DF fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002879E3 fld [esp+0x14]
    CallAt(c, 0x0033ACF4, 0x002879EC);  // 002879E7 call 0x0033ACF4
    FstpF(c, c.esp + 0x14u);  // 002879EC fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002879F0 fld [esp+0x14]
    FstpF(c, c.esp + 0x18u);  // 002879F4 fstp [esp+0x18]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 002879F8 movss xmm2, dword ptr [esp+0x18]
    c.xmm[3] = c.xmm[2];  // 002879FE movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00287A01 mulss xmm3, xmm2
    c.xmm[0] = c.xmm[3];  // 00287A05 movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00287A08 mulss xmm0, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 00287A0C mulss xmm2, [0x0083EBA8]
    c.xmm[1] = c.xmm[0];  // 00287A14 movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 00287A17 mulss xmm0, [0x0083EE90]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00287A1F mulss xmm1, xmm3
    c.xmm[4] = c.xmm[1];  // 00287A23 movaps xmm4, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 00287A26 mulss xmm1, [0x0083ED2C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 00287A2E mulss xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 00287A32 mulss xmm4, [0x0083EE8C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 00287A3A subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00287A3E subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 00287A42 subss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 00287A46 addss xmm4, [0x0083EE88]
    c.xmm[0] = c.xmm[4];  // 00287A4E movaps xmm0, xmm4
loc_00287A51:
    c.xmm[1] = X86Xmm{};  // 00287A51 xorps xmm1, xmm1
    if (c.xmm[1].f[0] > F(c.esp + 0x1Cu)) {  // 00287A59 jbe 0x00287A6A
        LoadSS(c, 2, R32(0x83ED00u));  // 00287A5B movss xmm2, dword ptr [0x0083ED00]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00287A63 subss xmm2, xmm0
        c.xmm[0] = c.xmm[2];  // 00287A67 movaps xmm0, xmm2
    }
    if (!(c.xmm[1].f[0] > F(c.esp + 0x44u))) goto loc_00287A78;  // 00287A6F jbe 0x00287A78
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00287A71 subss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 00287A75 movaps xmm0, xmm1
loc_00287A78:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F0E0u));  // 00287A78 mulss xmm0, [0x0083F0E0]
    W32(0x972BF0u, c.xmm[0].u[0]);  // 00287A80 movss [0x00972BF0], xmm0
    LoadSS(c, 0, R32(0x972BF4u));  // 00287A88 movss xmm0, dword ptr [0x00972BF4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x94C8C0u);  // 00287A90 subss xmm0, [0x0094C8C0]
    c.edi = Pop(c);  // 00287A98 pop edi
    W32(0x972BF4u, c.xmm[0].u[0]);  // 00287A99 movss [0x00972BF4], xmm0
    c.esi = Pop(c);  // 00287AA1 pop esi
    c.esp = c.ebp;  // 00287AA2 mov esp, ebp
    c.ebp = Pop(c);  // 00287AA4 pop ebp
    return Ret(c);  // 00287AA5 ret
}

// CG_ExecuteNewServerCommands (002884E0)
// the server commands up to the latest one (cgs.serverCommandSequence 0x971a94 counts them) run in turn
void CG_ExecuteNewServerCommands(X86Context& c) {
    c.eax = R32(0x971A94u);  // 002884E0 mov eax, [0x00971A94]
    if (int32_t(c.eax) >= int32_t(c.esi)) goto loc_0028850D;  // 002884E7 jnl 0x0028850D
    // 002884E9 lea esp, [esp] (filler)
loc_002884F0:
    c.eax = c.eax + 1u;  // 002884F0 inc eax
    W32(0x971A94u, c.eax);  // 002884F1 mov [0x00971A94], eax
    CallAt(c, 0x002D59F0, 0x002884FB);  // 002884F6 call 0x002D59F0
    if (c.eax != 0) {  // 002884FD jz 0x00288504
        CallAt(c, 0x00287AB0, 0x00288504);  // 002884FF call 0x00287AB0
    }
    c.eax = R32(0x971A94u);  // 00288504 mov eax, [0x00971A94]
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_002884F0;  // 0028850B jl 0x002884F0
loc_0028850D:
    return Ret(c);  // 0028850D ret
}

// CG_RegisterGraphics (0028B6A0)
// the graphics of a level: the renderer's world and shaders, seven models (0x975c4c..0x975c64), the items (cg_items
// 0x949a98 and 0x975fa8 cleared first) and the models named in config strings 0x21.. until an empty one (0x975948),
// with the loading screen updated (0x2f1e60) between the steps
void CG_RegisterGraphics(X86Context& c) {
    Push(c, c.ecx);  // 0028B6A0 push ecx
    Push(c, c.esi);  // 0028B6A1 push esi
    Push(c, c.edi);  // 0028B6A2 push edi
    CallAt(c, 0x0023B800, 0x0028B6A8);  // 0028B6A3 call 0x0023B800
    CallAt(c, 0x0023B6D0, 0x0028B6AD);  // 0028B6A8 call 0x0023B6D0
    CallAt(c, 0x00094170, 0x0028B6B2);  // 0028B6AD call 0x00094170
    CallAt(c, 0x00236AA0, 0x0028B6B7);  // 0028B6B2 call 0x00236AA0
    CallAt(c, 0x002F1E60, 0x0028B6BC);  // 0028B6B7 call 0x002F1E60
    c.edx = 0x838DACu;  // 0028B6BC mov edx, 0x838DAC
    CallAt(c, 0x0023EC30, 0x0028B6C6);  // 0028B6C1 call 0x0023EC30
    c.edx = 0x838D9Cu;  // 0028B6C6 mov edx, 0x838D9C
    W32(0x975C4Cu, c.eax);  // 0028B6CB mov [0x00975C4C], eax
    CallAt(c, 0x0023EC30, 0x0028B6D5);  // 0028B6D0 call 0x0023EC30
    c.edx = 0x838D80u;  // 0028B6D5 mov edx, 0x838D80
    W32(0x975C58u, c.eax);  // 0028B6DA mov [0x00975C58], eax
    CallAt(c, 0x0023EC30, 0x0028B6E4);  // 0028B6DF call 0x0023EC30
    c.edx = 0x838D64u;  // 0028B6E4 mov edx, 0x838D64
    W32(0x975C5Cu, c.eax);  // 0028B6E9 mov [0x00975C5C], eax
    CallAt(c, 0x0023EC30, 0x0028B6F3);  // 0028B6EE call 0x0023EC30
    c.edx = 0x838D4Cu;  // 0028B6F3 mov edx, 0x838D4C
    W32(0x975C60u, c.eax);  // 0028B6F8 mov [0x00975C60], eax
    CallAt(c, 0x0023EC30, 0x0028B702);  // 0028B6FD call 0x0023EC30
    c.edx = 0x838D3Cu;  // 0028B702 mov edx, 0x838D3C
    W32(0x975C64u, c.eax);  // 0028B707 mov [0x00975C64], eax
    CallAt(c, 0x0023EC30, 0x0028B711);  // 0028B70C call 0x0023EC30
    c.edx = 0x838D30u;  // 0028B711 mov edx, 0x838D30
    W32(0x975C50u, c.eax);  // 0028B716 mov [0x00975C50], eax
    CallAt(c, 0x0023EC30, 0x0028B720);  // 0028B71B call 0x0023EC30
    W32(0x975C54u, c.eax);  // 0028B720 mov [0x00975C54], eax
    CallAt(c, 0x002F1E60, 0x0028B72A);  // 0028B725 call 0x002F1E60
    c.eax = 0u;  // 0028B72A xor eax, eax
    c.ecx = 0x200u;  // 0028B72C mov ecx, 0x200
    c.edi = 0x949A98u;  // 0028B731 mov edi, 0x949A98
    x86_rep_stos(c, kernel::g_base, 4);  // 0028B736 rep stosd
    c.ecx = 0x119Cu;  // 0028B738 mov ecx, 0x119C
    c.edi = 0x975FA8u;  // 0028B73D mov edi, 0x975FA8
    x86_rep_stos(c, kernel::g_base, 4);  // 0028B742 rep stosd
    CallAt(c, 0x002F1E60, 0x0028B749);  // 0028B744 call 0x002F1E60
    CallAt(c, 0x00286290, 0x0028B74E);  // 0028B749 call 0x00286290
    CallAt(c, 0x002F1E60, 0x0028B753);  // 0028B74E call 0x002F1E60
    CallAt(c, 0x002F1E60, 0x0028B758);  // 0028B753 call 0x002F1E60
    c.esi = 0x21u;  // 0028B758 mov esi, 0x21
    c.edi = 0u;  // 0028B75D xor edi, edi
loc_0028B760:
    if (int32_t(c.esi) < 0) goto loc_0028B77B;  // 0028B762 jl 0x0028B77B
    if (int32_t(c.esi) >= int32_t(0x400u)) goto loc_0028B77B;  // 0028B76A jnl 0x0028B77B
    c.eax = R32(c.edi + 0x96073Cu);  // 0028B76C mov eax, [edi+0x96073C]
    if (c.eax == 0) goto loc_0028B77B;  // 0028B774 jz 0x0028B77B
    c.eax = c.eax + 0x6u;  // 0028B776 add eax, 0x06
    goto loc_0028B77D;  // 0028B779 jmp 0x0028B77D
loc_0028B77B:
    c.eax = 0u;  // 0028B77B xor eax, eax
loc_0028B77D:
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 0028B780 jz 0x0028B7B6
        c.ecx = R32(0x95F638u);  // 0028B782 mov ecx, [0x0095F638]
        c.edx = R32(c.ecx + 0x34u);  // 0028B788 mov edx, [ecx+0x34]
        Push(c, c.edx);  // 0028B78B push edx
        c.edx = R32(0x95F6ACu);  // 0028B78C mov edx, [0x0095F6AC]
        c.ecx = c.esp + 0xCu;  // 0028B792 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0028B796 push ecx
        Push(c, c.edx);  // 0028B797 push edx
        CallAt(c, 0x00241F40, 0x0028B79D);  // 0028B798 call 0x00241F40
        c.eax = R32(c.esp + 0x8u);  // 0028B79D mov eax, [esp+0x08]
        c.esi = c.esi + 1u;  // 0028B7A1 inc esi
        W32(c.edi + 0x975948u, c.eax);  // 0028B7A2 mov [edi+0x975948], eax
        c.ecx = c.esi - 0x20u;  // 0028B7A8 lea ecx, [esi-0x20]
        c.edi = c.edi + 0x4u;  // 0028B7AB add edi, 0x04
        if (int32_t(c.ecx) < int32_t(0x80u)) goto loc_0028B760;  // 0028B7B4 jl 0x0028B760
    }
    CallAt(c, 0x002F1E60, 0x0028B7BB);  // 0028B7B6 call 0x002F1E60
    c.edi = Pop(c);  // 0028B7BB pop edi
    c.esi = Pop(c);  // 0028B7BC pop esi
    c.ecx = Pop(c);  // 0028B7BD pop ecx
    return Ret(c);  // 0028B7BE ret
}

// CG_vmMain (0028B960)
// vmMain: the client game's entry from the engine, a command and up to six arguments
void CG_vmMain(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0028B960 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0028B964 push esi
    c.esi = 0u;  // 0028B965 xor esi, esi
    if (c.eax > 0x18u) goto loc_0028BA9E;  // 0028B96A jnbe 0x0028BA9E
    switch (R32(c.eax * 4 + 0x28BAB4u)) {  // 0028B970 jmp [eax*4+0x28BAB4]
    case 0x28B99Au: goto loc_0028B99A;
    case 0x28B9A3u: goto loc_0028B9A3;
    case 0x28B9ACu: goto loc_0028B9AC;
    case 0x28B977u: goto loc_0028B977;
    case 0x28BAAFu: goto loc_0028BAAF;
    case 0x28BA9Eu: goto loc_0028BA9E;
    case 0x28B9B5u: goto loc_0028B9B5;
    case 0x28B9CCu: goto loc_0028B9CC;
    case 0x28B9E7u: goto loc_0028B9E7;
    case 0x28BA10u: goto loc_0028BA10;
    case 0x28BA19u: goto loc_0028BA19;
    case 0x28BA22u: goto loc_0028BA22;
    case 0x28BA2Bu: goto loc_0028BA2B;
    case 0x28BA34u: goto loc_0028BA34;
    case 0x28BA3Du: goto loc_0028BA3D;
    case 0x28BA43u: goto loc_0028BA43;
    case 0x28BA71u: goto loc_0028BA71;
    case 0x28BA7Fu: goto loc_0028BA7F;
    case 0x28BA8Cu: goto loc_0028BA8C;
    default: return Jump(c, R32(c.eax * 4 + 0x28BAB4u));
    }
loc_0028B977:
    c.eax = R32(c.esp + 0x20u);  // 0028B977 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x1Cu);  // 0028B97B mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x18u);  // 0028B97F mov edx, [esp+0x18]
    Push(c, c.eax);  // 0028B983 push eax
    c.eax = R32(c.esp + 0x14u);  // 0028B984 mov eax, [esp+0x14]
    Push(c, c.ecx);  // 0028B988 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0028B989 mov ecx, [esp+0x14]
    Push(c, c.edx);  // 0028B98D push edx
    CallAt(c, 0x0028B340, 0x0028B993);  // 0028B98E call 0x0028B340
    c.esp = c.esp + 0xCu;  // 0028B993 add esp, 0x0C
    c.eax = c.esi;  // 0028B996 mov eax, esi
    c.esi = Pop(c);  // 0028B998 pop esi
    return Ret(c);  // 0028B999 ret
loc_0028B99A:
    CallAt(c, 0x0028B7C0, 0x0028B99F);  // 0028B99A call 0x0028B7C0
    c.eax = c.esi;  // 0028B99F mov eax, esi
    c.esi = Pop(c);  // 0028B9A1 pop esi
    return Ret(c);  // 0028B9A2 ret
loc_0028B9A3:
    CallAt(c, 0x0027CC30, 0x0028B9A8);  // 0028B9A3 call 0x0027CC30
    c.eax = c.esi;  // 0028B9A8 mov eax, esi
    c.esi = Pop(c);  // 0028B9AA pop esi
    return Ret(c);  // 0028B9AB ret
loc_0028B9AC:
    CallAt(c, 0x00279DD0, 0x0028B9B1);  // 0028B9AC call 0x00279DD0
    c.esi = c.eax;  // 0028B9B1 mov esi, eax
    c.esi = Pop(c);  // 0028B9B3 pop esi
    return Ret(c);  // 0028B9B4 ret
loc_0028B9B5:
    c.eax = R32(c.esp + 0xCu);  // 0028B9B5 mov eax, [esp+0x0C]
    c.ecx = R32(c.eax * 4 + 0x975944u);  // 0028B9B9 mov ecx, [eax*4+0x975944]
    SetLow8(c.ecx, (c.ecx != 0) ? 1u : 0u);  // 0028B9C2 setnz cl
    c.esi = (c.ecx & 0xFF);  // 0028B9C5 movzx esi, cl
    c.eax = c.esi;  // 0028B9C8 mov eax, esi
    c.esi = Pop(c);  // 0028B9CA pop esi
    return Ret(c);  // 0028B9CB ret
loc_0028B9CC:
    c.edx = R32(c.esp + 0x14u);  // 0028B9CC mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x10u);  // 0028B9D0 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 0028B9D4 mov ecx, [esp+0x0C]
    Push(c, c.edx);  // 0028B9D8 push edx
    Push(c, c.eax);  // 0028B9D9 push eax
    Push(c, c.ecx);  // 0028B9DA push ecx
    CallAt(c, 0x0027F8E0, 0x0028B9E0);  // 0028B9DB call 0x0027F8E0
    c.esp = c.esp + 0xCu;  // 0028B9E0 add esp, 0x0C
    c.eax = c.esi;  // 0028B9E3 mov eax, esi
    c.esi = Pop(c);  // 0028B9E5 pop esi
    return Ret(c);  // 0028B9E6 ret
loc_0028B9E7:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x18u)));  // 0028B9E7 cvtsi2ss xmm0, [esp+0x18]
    c.edx = R32(c.esp + 0x10u);  // 0028B9ED mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 0028B9F1 mov eax, [esp+0x14]
    Push(c, c.ecx);  // 0028B9F5 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0028B9F6 mov ecx, [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 0028B9FA movss [esp], xmm0
    LoadSS(c, 0, R32(c.ecx));  // 0028B9FF movss xmm0, dword ptr [ecx]
    Push(c, c.edx);  // 0028BA03 push edx
    CallAt(c, 0x0027FE10, 0x0028BA09);  // 0028BA04 call 0x0027FE10
    c.esp = c.esp + 0x8u;  // 0028BA09 add esp, 0x08
    c.eax = c.esi;  // 0028BA0C mov eax, esi
    c.esi = Pop(c);  // 0028BA0E pop esi
    return Ret(c);  // 0028BA0F ret
loc_0028BA10:
    c.esi = 0x1u;  // 0028BA10 mov esi, 0x01
    c.eax = c.esi;  // 0028BA15 mov eax, esi
    c.esi = Pop(c);  // 0028BA17 pop esi
    return Ret(c);  // 0028BA18 ret
loc_0028BA19:
    CallAt(c, 0x00276B90, 0x0028BA1E);  // 0028BA19 call 0x00276B90
    c.eax = c.esi;  // 0028BA1E mov eax, esi
    c.esi = Pop(c);  // 0028BA20 pop esi
    return Ret(c);  // 0028BA21 ret
loc_0028BA22:
    CallAt(c, 0x00285DA0, 0x0028BA27);  // 0028BA22 call 0x00285DA0
    c.eax = c.esi;  // 0028BA27 mov eax, esi
    c.esi = Pop(c);  // 0028BA29 pop esi
    return Ret(c);  // 0028BA2A ret
loc_0028BA2B:
    CallAt(c, 0x00278CB0, 0x0028BA30);  // 0028BA2B call 0x00278CB0
    c.eax = c.esi;  // 0028BA30 mov eax, esi
    c.esi = Pop(c);  // 0028BA32 pop esi
    return Ret(c);  // 0028BA33 ret
loc_0028BA34:
    CallAt(c, 0x00276B10, 0x0028BA39);  // 0028BA34 call 0x00276B10
    c.eax = c.esi;  // 0028BA39 mov eax, esi
    c.esi = Pop(c);  // 0028BA3B pop esi
    return Ret(c);  // 0028BA3C ret
loc_0028BA3D:
    c.esi = 0u;  // 0028BA3D xor esi, esi
    c.eax = c.esi;  // 0028BA3F mov eax, esi
    c.esi = Pop(c);  // 0028BA41 pop esi
    return Ret(c);  // 0028BA42 ret
loc_0028BA43:
    c.eax = R32(c.esp + 0xCu);  // 0028BA43 mov eax, [esp+0x0C]
    LoadSS(c, 0, R32(0x972BB0u));  // 0028BA47 movss xmm0, dword ptr [0x00972BB0]
    W32(c.eax, c.xmm[0].u[0]);  // 0028BA4F movss [eax], xmm0
    LoadSS(c, 0, R32(0x972BB4u));  // 0028BA53 movss xmm0, dword ptr [0x00972BB4]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0028BA5B movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(0x972BB8u));  // 0028BA60 movss xmm0, dword ptr [0x00972BB8]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0028BA68 movss [eax+0x08], xmm0
    c.eax = c.esi;  // 0028BA6D mov eax, esi
    c.esi = Pop(c);  // 0028BA6F pop esi
    return Ret(c);  // 0028BA70 ret
loc_0028BA71:
    c.eax = 0x1u;  // 0028BA71 mov eax, 0x01
    CallAt(c, 0x0027CAD0, 0x0028BA7B);  // 0028BA76 call 0x0027CAD0
    c.eax = c.esi;  // 0028BA7B mov eax, esi
    c.esi = Pop(c);  // 0028BA7D pop esi
    return Ret(c);  // 0028BA7E ret
loc_0028BA7F:
    c.eax = R32(c.esp + 0xCu);  // 0028BA7F mov eax, [esp+0x0C]
    CallAt(c, 0x002867A0, 0x0028BA88);  // 0028BA83 call 0x002867A0
    c.eax = c.esi;  // 0028BA88 mov eax, esi
    c.esi = Pop(c);  // 0028BA8A pop esi
    return Ret(c);  // 0028BA8B ret
loc_0028BA8C:
    c.eax = R32(c.esp + 0xCu);  // 0028BA8C mov eax, [esp+0x0C]
    W32(0x97253Cu, c.eax);  // 0028BA90 mov [0x0097253C], eax
    W32(0x972540u, c.eax);  // 0028BA95 mov [0x00972540], eax
    c.eax = c.esi;  // 0028BA9A mov eax, esi
    c.esi = Pop(c);  // 0028BA9C pop esi
    return Ret(c);  // 0028BA9D ret
loc_0028BA9E:
    Push(c, c.eax);  // 0028BA9E push eax
    Push(c, 0x838DBCu);  // 0028BA9F push 0x838DBC
    CallAt(c, 0x00277630, 0x0028BAA9);  // 0028BAA4 call 0x00277630
    c.esp = c.esp + 0x8u;  // 0028BAA9 add esp, 0x08
    c.esi = c.esi | 0xFFFFFFFFu;  // 0028BAAC or esi, 0xFFFFFFFF
loc_0028BAAF:
    c.eax = c.esi;  // 0028BAAF mov eax, esi
    c.esi = Pop(c);  // 0028BAB1 pop esi
    return Ret(c);  // 0028BAB2 ret
}

// HudElem_SetDefaults (002F6080)
// a HUD element's defaults: in use, colour white (+0xc 1.0), font -1 (+0x1c), everything else that is drawn cleared
void HudElem_SetDefaults(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB20u));  // 002F6080 movss xmm0, dword ptr [0x0083EB20]
    c.ecx = 0u;  // 002F6088 xor ecx, ecx
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 002F608A movss [eax+0x0C], xmm0
    c.xmm[0] = X86Xmm{};  // 002F608F xorps xmm0, xmm0
    W32(c.eax, 0x1u);  // 002F6092 mov dword ptr [eax], 0x01
    W32(c.eax + 0x4u, c.ecx);  // 002F6098 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 002F609B mov [eax+0x08], ecx
    W32(c.eax + 0x10u, c.ecx);  // 002F609E mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 002F60A1 mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.ecx);  // 002F60A4 mov [eax+0x18], ecx
    W32(c.eax + 0x1Cu, 0xFFFFFFFFu);  // 002F60A7 mov dword ptr [eax+0x1C], 0xFFFFFFFF
    W32(c.eax + 0x20u, c.ecx);  // 002F60AE mov [eax+0x20], ecx
    W32(c.eax + 0x24u, c.ecx);  // 002F60B1 mov [eax+0x24], ecx
    W32(c.eax + 0x28u, c.ecx);  // 002F60B4 mov [eax+0x28], ecx
    W32(c.eax + 0x2Cu, c.ecx);  // 002F60B7 mov [eax+0x2C], ecx
    W32(c.eax + 0x6Cu, c.xmm[0].u[0]);  // 002F60BA movss [eax+0x6C], xmm0
    W32(c.eax + 0x30u, c.ecx);  // 002F60BF mov [eax+0x30], ecx
    W32(c.eax + 0x34u, c.ecx);  // 002F60C2 mov [eax+0x34], ecx
    W32(c.eax + 0x38u, c.ecx);  // 002F60C5 mov [eax+0x38], ecx
    W32(c.eax + 0x3Cu, c.ecx);  // 002F60C8 mov [eax+0x3C], ecx
    W32(c.eax + 0x40u, c.ecx);  // 002F60CB mov [eax+0x40], ecx
    W32(c.eax + 0x44u, c.ecx);  // 002F60CE mov [eax+0x44], ecx
    W32(c.eax + 0x48u, c.ecx);  // 002F60D1 mov [eax+0x48], ecx
    W32(c.eax + 0x5Cu, c.ecx);  // 002F60D4 mov [eax+0x5C], ecx
    W32(c.eax + 0x60u, c.ecx);  // 002F60D7 mov [eax+0x60], ecx
    W32(c.eax + 0x64u, c.xmm[0].u[0]);  // 002F60DA movss [eax+0x64], xmm0
    W32(c.eax + 0x68u, c.ecx);  // 002F60DF mov [eax+0x68], ecx
    return Ret(c);  // 002F60E2 ret
}

// CG_R_DrawStretchPic (00234B50)
// CG_R_DrawStretchPic (the material in eax, eight stack words): the renderer's stretch pic with the words, then the
// material
void CG_R_DrawStretchPic(X86Context& c) {
    c.ecx = R32(c.esp + 0x20u);  // 00234B50 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x1Cu);  // 00234B54 mov edx, [esp+0x1C]
    Push(c, c.eax);  // 00234B58 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 00234B59 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 00234B5D push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00234B5E mov ecx, [esp+0x1C]
    Push(c, c.edx);  // 00234B62 push edx
    c.edx = R32(c.esp + 0x1Cu);  // 00234B63 mov edx, [esp+0x1C]
    Push(c, c.eax);  // 00234B67 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 00234B68 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 00234B6C push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00234B6D mov ecx, [esp+0x1C]
    Push(c, c.edx);  // 00234B71 push edx
    c.edx = R32(c.esp + 0x1Cu);  // 00234B72 mov edx, [esp+0x1C]
    Push(c, c.eax);  // 00234B76 push eax
    Push(c, c.ecx);  // 00234B77 push ecx
    Push(c, c.edx);  // 00234B78 push edx
    CallAt(c, R32(0x928530u), 0x00234B7F);  // 00234B79 call [0x00928530]
    c.esp = c.esp + 0x24u;  // 00234B7F add esp, 0x24
    return Ret(c);  // 00234B82 ret
}

// CG_EmptyUnused_275780 (00275780)
void CG_EmptyUnused_275780(X86Context& c) {
    return Ret(c);  // 00275780 ret
}

// CG_ReturnOne_275790 (00275790): returns 1
void CG_ReturnOne_275790(X86Context& c) {
    c.eax = 0x1u;  // 00275790 mov eax, 0x01
    return Ret(c);  // 00275795 ret
}

// CG_StretchPicRotate (002757D0)
// CG_StretchPicRotate (the material in eax, nine stack words): the renderer's rotated pic with the words, then the
// material
void CG_StretchPicRotate(X86Context& c) {
    c.ecx = R32(c.esp + 0x24u);  // 002757D0 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x20u);  // 002757D4 mov edx, [esp+0x20]
    Push(c, c.eax);  // 002757D8 push eax
    c.eax = R32(c.esp + 0x20u);  // 002757D9 mov eax, [esp+0x20]
    Push(c, c.ecx);  // 002757DD push ecx
    c.ecx = R32(c.esp + 0x20u);  // 002757DE mov ecx, [esp+0x20]
    Push(c, c.edx);  // 002757E2 push edx
    c.edx = R32(c.esp + 0x20u);  // 002757E3 mov edx, [esp+0x20]
    Push(c, c.eax);  // 002757E7 push eax
    c.eax = R32(c.esp + 0x20u);  // 002757E8 mov eax, [esp+0x20]
    Push(c, c.ecx);  // 002757EC push ecx
    c.ecx = R32(c.esp + 0x20u);  // 002757ED mov ecx, [esp+0x20]
    Push(c, c.edx);  // 002757F1 push edx
    c.edx = R32(c.esp + 0x20u);  // 002757F2 mov edx, [esp+0x20]
    Push(c, c.eax);  // 002757F6 push eax
    c.eax = R32(c.esp + 0x20u);  // 002757F7 mov eax, [esp+0x20]
    Push(c, c.ecx);  // 002757FB push ecx
    Push(c, c.edx);  // 002757FC push edx
    Push(c, c.eax);  // 002757FD push eax
    CallAt(c, R32(0x928538u), 0x00275804);  // 002757FE call [0x00928538]
    c.esp = c.esp + 0x28u;  // 00275804 add esp, 0x28
    return Ret(c);  // 00275807 ret
}

// CG_CallRendererExport1A (00275850): a jump through renderer export slot 0x1A (0x928550; an empty function in this
// game)
void CG_CallRendererExport1A(X86Context& c) {
    return Jump(c, R32(0x928550u));  // 00275850 jmp [0x00928550]
}

// CG_CallSetFarCullDist (00275860): a jump to the renderer's SetFarCullDist through its export table (0x928520, slot
// 0xE)
void CG_CallSetFarCullDist(X86Context& c) {
    return Jump(c, R32(0x928520u));  // 00275860 jmp [0x00928520]
}

// CG_SetGlobal8DA6D0 (00275870): eax stored at 0x8DA6D0 (in: EAX)
void CG_SetGlobal8DA6D0(X86Context& c) {
    W32(0x8DA6D0u, c.eax);  // 00275870 mov [0x008DA6D0], eax
    return Ret(c);  // 00275875 ret
}

// CG_EmptyUnused_275880 (00275880)
void CG_EmptyUnused_275880(X86Context& c) {
    return Ret(c);  // 00275880 ret
}

// CG_EmptyUnused_275890 (00275890)
void CG_EmptyUnused_275890(X86Context& c) {
    return Ret(c);  // 00275890 ret
}

// CG_ClearSceneCallback (002758A0): the scene callback 2 cleared and the two blend values (0x973A5C, 0x973A60)
// zeroed
void CG_ClearSceneCallback(X86Context& c) {
    Push(c, 0x0u);  // 002758A0 push 0x00
    Push(c, 0x0u);  // 002758A2 push 0x00
    Push(c, 0x2u);  // 002758A4 push 0x02
    CallAt(c, 0x0005E5C0, 0x002758AB);  // 002758A6 call 0x0005E5C0
    c.xmm[0] = X86Xmm{};  // 002758AB xorps xmm0, xmm0
    c.esp = c.esp + 0xCu;  // 002758AE add esp, 0x0C
    W32(0x973A5Cu, c.xmm[0].u[0]);  // 002758B1 movss [0x00973A5C], xmm0
    W32(0x973A60u, c.xmm[0].u[0]);  // 002758B9 movss [0x00973A60], xmm0
    return Ret(c);  // 002758C1 ret
}

// CubicInterpolate (002758D0): the cubic interpolation of xmm1..xmm4 by xmm5 (in: XMM1, XMM2, XMM3, XMM4, XMM5)
void CubicInterpolate(X86Context& c) {
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002758D0 subss xmm1, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002758D4 addss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 002758D8 subss xmm1, xmm4
    c.xmm[0] = c.xmm[4];  // 002758DC movaps xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002758DF subss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002758E3 subss xmm0, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002758E7 mulss xmm1, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002758EB addss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002758EF mulss xmm0, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 002758F3 subss xmm2, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002758F7 addss xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002758FB mulss xmm0, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002758FF addss xmm0, xmm3
    return Ret(c);  // 00275903 ret
}

// CG_EmptyUnused_275910 (00275910)
void CG_EmptyUnused_275910(X86Context& c) {
    return Ret(c);  // 00275910 ret
}

// CG_EmptyUnused_275920 (00275920)
void CG_EmptyUnused_275920(X86Context& c) {
    return Ret(c);  // 00275920 ret
}

// CG_EmptyUnused_275930 (00275930)
void CG_EmptyUnused_275930(X86Context& c) {
    return Ret(c);  // 00275930 ret
}

// CG_EmptyUnused_275940 (00275940)
void CG_EmptyUnused_275940(X86Context& c) {
    return Ret(c);  // 00275940 ret
}

// CG_ResetHudIndexes (00275950): 0x972AF4 and 0x972AEC set to -1 and 0x972C40 to 1 (in: EAX)
void CG_ResetHudIndexes(X86Context& c) {
    c.eax = c.eax | 0xFFFFFFFFu;  // 00275950 or eax, 0xFFFFFFFF
    W32(0x972AF4u, c.eax);  // 00275953 mov [0x00972AF4], eax
    W32(0x972AECu, c.eax);  // 00275958 mov [0x00972AEC], eax
    W32(0x972C40u, 0x1u);  // 0027595D mov dword ptr [0x00972C40], 0x01
    return Ret(c);  // 00275967 ret
}

// CG_ReturnOne_275970 (00275970): returns 1
void CG_ReturnOne_275970(X86Context& c) {
    c.eax = 0x1u;  // 00275970 mov eax, 0x01
    return Ret(c);  // 00275975 ret
}

// CG_EmptyUnused_275980 (00275980)
void CG_EmptyUnused_275980(X86Context& c) {
    return Ret(c);  // 00275980 ret
}

// CG_EmptyUnused_275990 (00275990)
void CG_EmptyUnused_275990(X86Context& c) {
    return Ret(c);  // 00275990 ret
}

// CG_ReturnZero_2759A0 (002759A0): returns 0
void CG_ReturnZero_2759A0(X86Context& c) {
    c.eax = 0u;  // 002759A0 xor eax, eax
    return Ret(c);  // 002759A2 ret
}

// CG_EmptyUnused_2759B0 (002759B0)
void CG_EmptyUnused_2759B0(X86Context& c) {
    return Ret(c);  // 002759B0 ret
}

// CG_ReturnZero_2759C0 (002759C0): returns 0
void CG_ReturnZero_2759C0(X86Context& c) {
    c.eax = 0u;  // 002759C0 xor eax, eax
    return Ret(c);  // 002759C2 ret
}

// CG_ReturnZero_2759D0 (002759D0): returns 0
void CG_ReturnZero_2759D0(X86Context& c) {
    c.eax = 0u;  // 002759D0 xor eax, eax
    return Ret(c);  // 002759D2 ret
}

// CG_EmptyUnused_2759E0 (002759E0)
void CG_EmptyUnused_2759E0(X86Context& c) {
    return Ret(c);  // 002759E0 ret
}

// CG_EmptyUnused_2759F0 (002759F0)
void CG_EmptyUnused_2759F0(X86Context& c) {
    return Ret(c);  // 002759F0 ret
}

// CG_SetTime (00275A00): the client time (0x97253C) and its copy (0x972540) set to eax (in: EAX)
void CG_SetTime(X86Context& c) {
    W32(0x97253Cu, c.eax);  // 00275A00 mov [0x0097253C], eax
    W32(0x972540u, c.eax);  // 00275A05 mov [0x00972540], eax
    return Ret(c);  // 00275A0A ret
}

// CG_ReturnZero_275A10 (00275A10): returns 0
void CG_ReturnZero_275A10(X86Context& c) {
    c.eax = 0u;  // 00275A10 xor eax, eax
    return Ret(c);  // 00275A12 ret
}

// CG_ReturnZero_275A20 (00275A20): returns 0
void CG_ReturnZero_275A20(X86Context& c) {
    c.eax = 0u;  // 00275A20 xor eax, eax
    return Ret(c);  // 00275A22 ret
}

// CG_InitLocalEntities (00275A30)
// the local entities (0x973a90, 20 of 0x9c bytes) zeroed and chained on the free list (0x94c9d8, the link at +4); the
// active list (0x95f748) empty
void CG_InitLocalEntities(X86Context& c) {
    Push(c, c.edi);  // 00275A30 push edi
    c.eax = 0u;  // 00275A31 xor eax, eax
    c.ecx = 0x30Cu;  // 00275A33 mov ecx, 0x30C
    c.edi = 0x973A90u;  // 00275A38 mov edi, 0x973A90
    x86_rep_stos(c, kernel::g_base, 4);  // 00275A3D rep stosd
    c.eax = 0x95F748u;  // 00275A3F mov eax, 0x95F748
    W32(0x95F74Cu, c.eax);  // 00275A44 mov [0x0095F74C], eax
    W32(0x95F748u, c.eax);  // 00275A49 mov [0x0095F748], eax
    W32(0x94C9D8u, 0x973A90u);  // 00275A4E mov dword ptr [0x0094C9D8], 0x973A90
    c.eax = 0x973A94u;  // 00275A58 mov eax, 0x973A94
    c.edi = Pop(c);  // 00275A5D pop edi
    // 00275A5E mov edi, edi (filler)
loc_00275A60:
    c.ecx = c.eax + 0x98u;  // 00275A60 lea ecx, [eax+0x98]
    W32(c.eax, c.ecx);  // 00275A66 mov [eax], ecx
    c.eax = c.eax + 0x9Cu;  // 00275A68 add eax, 0x9C
    if (int32_t(c.eax) < int32_t(0x974628u)) goto loc_00275A60;  // 00275A72 jl 0x00275A60
    return Ret(c);  // 00275A74 ret
}

// CG_CompareByDistance (00275AB0): a sort compare of two entries by their float +0x6C (0x83EBB4 read as 0): -1, 1 or
// 0
void CG_CompareByDistance(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00275AB0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax);  // 00275AB4 mov ecx, [eax]
    c.edx = R32(c.esp + 0x8u);  // 00275AB6 mov edx, [esp+0x08]
    c.eax = R32(c.edx);  // 00275ABA mov eax, [edx]
    LoadSS(c, 0, R32(c.ecx + 0x6Cu));  // 00275ABC movss xmm0, dword ptr [ecx+0x6C]
    LoadSS(c, 3, R32(0x83EBB4u));  // 00275AC1 movss xmm3, dword ptr [0x0083EBB4]
    LoadSS(c, 1, R32(c.eax + 0x6Cu));  // 00275AC9 movss xmm1, dword ptr [eax+0x6C]
    c.xmm[2] = X86Xmm{};  // 00275ACE xorps xmm2, xmm2
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 00275AD4 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00275AD8 jp 0x00275ADD
        c.xmm[0] = c.xmm[2];  // 00275ADA movaps xmm0, xmm2
    }
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[3].f[0]));  // 00275AE0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00275AE4 jp 0x00275AE9
        c.xmm[1] = c.xmm[2];  // 00275AE6 movaps xmm1, xmm2
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00275AE9 subss xmm0, xmm1
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 00275AF0 jbe 0x00275AF8
        c.eax = 0xFFFFFFFFu;  // 00275AF2 mov eax, 0xFFFFFFFF
        return Ret(c);  // 00275AF7 ret
    }
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 00275AFB jbe 0x00275B03
        c.eax = 0x1u;  // 00275AFD mov eax, 0x01
        return Ret(c);  // 00275B02 ret
    }
    c.eax = 0u;  // 00275B03 xor eax, eax
    return Ret(c);  // 00275B05 ret
}

// CG_HudAlignX (00275B10): the x position of a HUD element by its alignment (+0x18): left, centre (half the width
// less the argument) or right (in: EAX, ECX)
void CG_HudAlignX(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.eax + 0x18u);  // 00275B10 mov eax, [eax+0x18]
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 00275B13 sub eax, 0x00
    if (ua != ub) {  // 00275B16 jz 0x00275B4C
        c.eax = c.eax - 1u;  // 00275B18 dec eax
        if (c.eax != 0) {  // 00275B19 jz 0x00275B33
            c.eax = c.eax - 1u;  // 00275B1B dec eax
            if (c.eax != 0) {  // 00275B1C jz 0x00275B22
                c.xmm[0] = X86Xmm{};  // 00275B1E xorps xmm0, xmm0
                return Ret(c);  // 00275B21 ret
            }
            LoadSS(c, 0, R32(c.ecx + 0xCu));  // 00275B22 movss xmm0, dword ptr [ecx+0x0C]
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + 0x4u));  // 00275B27 addss xmm0, [ecx+0x04]
            c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x4u);  // 00275B2C subss xmm0, [esp+0x04]
            return Ret(c);  // 00275B32 ret
        }
        LoadSS(c, 0, R32(c.ecx + 0xCu));  // 00275B33 movss xmm0, dword ptr [ecx+0x0C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x4u);  // 00275B38 subss xmm0, [esp+0x04]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 00275B3E mulss xmm0, [0x0083EB24]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + 0x4u));  // 00275B46 addss xmm0, [ecx+0x04]
        return Ret(c);  // 00275B4B ret
    }
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 00275B4C movss xmm0, dword ptr [ecx+0x04]
    return Ret(c);  // 00275B51 ret
}

// CG_HudLerpY (00275C00): the element's y lerped over its move time (+0x54, +0x58) from +0x50 to +8, then aligned by
// +0x18 against the height (edi+0xC) (in: EAX, EDI)
void CG_HudLerpY(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.eax + 0x58u);  // 00275C00 mov edx, [eax+0x58]
    ua = c.edx;
    Push(c, c.ebx);  // 00275C05 push ebx
    if (int32_t(ua) <= 0) goto loc_00275C44;  // 00275C06 jle 0x00275C44
    c.ecx = R32(0x97253Cu);  // 00275C08 mov ecx, [0x0097253C]
    c.ecx = c.ecx - R32(c.eax + 0x54u);  // 00275C0E sub ecx, [eax+0x54]
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_00275C44;  // 00275C13 jnl 0x00275C44
    c.ebx = R32(c.eax + 0x8u);  // 00275C15 mov ebx, [eax+0x08]
    LoadSS(c, 2, R32(0x83EB20u));  // 00275C18 movss xmm2, dword ptr [0x0083EB20]
    Push(c, c.esi);  // 00275C20 push esi
    c.esi = R32(c.eax + 0x50u);  // 00275C21 mov esi, [eax+0x50]
    c.ebx = c.ebx - c.esi;  // 00275C24 sub ebx, esi
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(c.ecx));  // 00275C26 imul ebx, ecx
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 00275C29 cvtsi2ss xmm1, edx
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];  // 00275C2D divss xmm2, xmm1
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 00275C31 cvtsi2ss xmm0, ebx
    c.xmm[1].f[0] = float(int32_t(c.esi));  // 00275C35 cvtsi2ss xmm1, esi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00275C39 mulss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00275C3D addss xmm0, xmm1
    c.esi = Pop(c);  // 00275C41 pop esi
    goto loc_00275C49;  // 00275C42 jmp 0x00275C49
loc_00275C44:
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x8u)));  // 00275C44 cvtsi2ss xmm0, [eax+0x08]
loc_00275C49:
    c.eax = R32(c.eax + 0x18u);  // 00275C49 mov eax, [eax+0x18]
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 00275C4C sub eax, 0x00
    c.ebx = Pop(c);  // 00275C4F pop ebx
    if (ua == ub) goto loc_00275C6F;  // 00275C50 jz 0x00275C6F
    c.eax = c.eax - 1u;  // 00275C52 dec eax
    if (c.eax != 0) {  // 00275C53 jz 0x00275C5E
        c.eax = c.eax - 1u;  // 00275C55 dec eax
        if (c.eax != 0) goto loc_00275C6F;  // 00275C56 jnz 0x00275C6F
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0xCu);  // 00275C58 subss xmm0, [edi+0x0C]
        return Ret(c);  // 00275C5D ret
    }
    LoadSS(c, 1, R32(c.edi + 0xCu));  // 00275C5E movss xmm1, dword ptr [edi+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB24u));  // 00275C63 mulss xmm1, [0x0083EB24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00275C6B subss xmm0, xmm1
loc_00275C6F:
    return Ret(c);  // 00275C6F ret
}

// CG_HudLerpX (00275C70): the element's x lerped over its move time from +0x4C to +4, then aligned by +0x14 against
// the width (edi+8) (in: EAX, EDI)
void CG_HudLerpX(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.eax + 0x58u);  // 00275C70 mov edx, [eax+0x58]
    ua = c.edx;
    Push(c, c.ebx);  // 00275C75 push ebx
    if (int32_t(ua) <= 0) goto loc_00275CB4;  // 00275C76 jle 0x00275CB4
    c.ecx = R32(0x97253Cu);  // 00275C78 mov ecx, [0x0097253C]
    c.ecx = c.ecx - R32(c.eax + 0x54u);  // 00275C7E sub ecx, [eax+0x54]
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_00275CB4;  // 00275C83 jnl 0x00275CB4
    c.ebx = R32(c.eax + 0x4u);  // 00275C85 mov ebx, [eax+0x04]
    LoadSS(c, 2, R32(0x83EB20u));  // 00275C88 movss xmm2, dword ptr [0x0083EB20]
    Push(c, c.esi);  // 00275C90 push esi
    c.esi = R32(c.eax + 0x4Cu);  // 00275C91 mov esi, [eax+0x4C]
    c.ebx = c.ebx - c.esi;  // 00275C94 sub ebx, esi
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(c.ecx));  // 00275C96 imul ebx, ecx
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 00275C99 cvtsi2ss xmm1, edx
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];  // 00275C9D divss xmm2, xmm1
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 00275CA1 cvtsi2ss xmm0, ebx
    c.xmm[1].f[0] = float(int32_t(c.esi));  // 00275CA5 cvtsi2ss xmm1, esi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00275CA9 mulss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00275CAD addss xmm0, xmm1
    c.esi = Pop(c);  // 00275CB1 pop esi
    goto loc_00275CB9;  // 00275CB2 jmp 0x00275CB9
loc_00275CB4:
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x4u)));  // 00275CB4 cvtsi2ss xmm0, [eax+0x04]
loc_00275CB9:
    c.eax = R32(c.eax + 0x14u);  // 00275CB9 mov eax, [eax+0x14]
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 00275CBC sub eax, 0x00
    c.ebx = Pop(c);  // 00275CBF pop ebx
    if (ua == ub) goto loc_00275CDF;  // 00275CC0 jz 0x00275CDF
    c.eax = c.eax - 1u;  // 00275CC2 dec eax
    if (c.eax != 0) {  // 00275CC3 jz 0x00275CCE
        c.eax = c.eax - 1u;  // 00275CC5 dec eax
        if (c.eax != 0) goto loc_00275CDF;  // 00275CC6 jnz 0x00275CDF
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x8u);  // 00275CC8 subss xmm0, [edi+0x08]
        return Ret(c);  // 00275CCD ret
    }
    LoadSS(c, 1, R32(c.edi + 0x8u));  // 00275CCE movss xmm1, dword ptr [edi+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB24u));  // 00275CD3 mulss xmm1, [0x0083EB24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00275CDB subss xmm0, xmm1
loc_00275CDF:
    return Ret(c);  // 00275CDF ret
}

// CG_HudWidthOrDefault (00275CE0): eax as a float, or the argument's +0x28 when 0 (in: EAX)
void CG_HudWidthOrDefault(X86Context& c) {
    if (c.eax != 0) {  // 00275CE2 jz 0x00275CE9
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 00275CE4 cvtsi2ss xmm0, eax
        return Ret(c);  // 00275CE8 ret
    }
    c.eax = R32(c.esp + 0x4u);  // 00275CE9 mov eax, [esp+0x04]
    LoadSS(c, 0, R32(c.eax + 0x28u));  // 00275CED movss xmm0, dword ptr [eax+0x28]
    return Ret(c);  // 00275CF2 ret
}

// CG_EmptyUnused_275D70 (00275D70)
void CG_EmptyUnused_275D70(X86Context& c) {
    return Ret(c);  // 00275D70 ret
}

// CG_EmptyUnused_275D80 (00275D80)
void CG_EmptyUnused_275D80(X86Context& c) {
    return Ret(c);  // 00275D80 ret
}

// CG_EmptyUnused_275D90 (00275D90)
void CG_EmptyUnused_275D90(X86Context& c) {
    return Ret(c);  // 00275D90 ret
}

// CG_EmptyUnused_275DA0 (00275DA0)
void CG_EmptyUnused_275DA0(X86Context& c) {
    return Ret(c);  // 00275DA0 ret
}

// CG_UpdateFrameInterpolation (00275DB0): the interpolation fraction (0x972530) of the time between the two
// snapshots, 0 when they match, never below 0
void CG_UpdateFrameInterpolation(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(0x971AA8u);  // 00275DB0 mov eax, [0x00971AA8]
    c.ecx = R32(c.eax + 0x4u);  // 00275DB5 mov ecx, [eax+0x04]
    c.edx = R32(0x971AACu);  // 00275DB8 mov edx, [0x00971AAC]
    c.eax = R32(c.edx + 0x4u);  // 00275DBE mov eax, [edx+0x04]
    ua = c.eax; ub = c.ecx;
    c.eax = c.eax - c.ecx;  // 00275DC1 sub eax, ecx
    if (ua == ub) {  // 00275DC3 jnz 0x00275DD1
        c.xmm[0] = X86Xmm{};  // 00275DC5 xorps xmm0, xmm0
        W32(0x972530u, c.xmm[0].u[0]);  // 00275DC8 movss [0x00972530], xmm0
        return Ret(c);  // 00275DD0 ret
    }
    c.edx = R32(0x97253Cu);  // 00275DD1 mov edx, [0x0097253C]
    c.edx = c.edx - c.ecx;  // 00275DD7 sub edx, ecx
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00275DD9 cvtsi2ss xmm1, eax
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00275DDD cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00275DE1 divss xmm0, xmm1
    c.xmm[1] = X86Xmm{};  // 00275DE5 xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(0x972530u, c.xmm[0].u[0]);  // 00275DEB movss [0x00972530], xmm0
    if (fa > fb) {  // 00275DF3 jbe 0x00275DFD
        W32(0x972530u, c.xmm[1].u[0]);  // 00275DF5 movss [0x00972530], xmm1
    }
    return Ret(c);  // 00275DFD ret
}

// CG_EmptyUnused_275E00 (00275E00)
void CG_EmptyUnused_275E00(X86Context& c) {
    return Ret(c);  // 00275E00 ret
}

// CG_EmptyUnused_275E10 (00275E10)
void CG_EmptyUnused_275E10(X86Context& c) {
    return Ret(c);  // 00275E10 ret
}

// CG_EmptyUnused_275E20 (00275E20)
void CG_EmptyUnused_275E20(X86Context& c) {
    return Ret(c);  // 00275E20 ret
}

// CG_EmptyUnused_275E30 (00275E30)
void CG_EmptyUnused_275E30(X86Context& c) {
    return Ret(c);  // 00275E30 ret
}

// CG_EmptyUnused_275E40 (00275E40)
void CG_EmptyUnused_275E40(X86Context& c) {
    return Ret(c);  // 00275E40 ret
}

// CG_EmptyUnused_275EC0 (00275EC0)
void CG_EmptyUnused_275EC0(X86Context& c) {
    return Ret(c);  // 00275EC0 ret
}

// CG_ScaleXY (00276130): the x (ecx) and y (eax) scaled by the screen scales 0x9758B8 and 0x9758BC (in: ECX, EAX)
void CG_ScaleXY(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx));  // 00276130 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x9758B8u));  // 00276134 mulss xmm0, [0x009758B8]
    W32(c.ecx, c.xmm[0].u[0]);  // 0027613C movss [ecx], xmm0
    LoadSS(c, 0, R32(c.eax));  // 00276140 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x9758BCu));  // 00276144 mulss xmm0, [0x009758BC]
    W32(c.eax, c.xmm[0].u[0]);  // 0027614C movss [eax], xmm0
    return Ret(c);  // 00276150 ret
}

// CG_ScaleRect (00276160): x, y, width and height (esi, edx, ecx, eax) scaled by the screen scales (in: ESI, EDX,
// ECX, EAX)
void CG_ScaleRect(X86Context& c) {
    LoadSS(c, 0, R32(c.esi));  // 00276160 movss xmm0, dword ptr [esi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x9758B8u));  // 00276164 mulss xmm0, [0x009758B8]
    W32(c.esi, c.xmm[0].u[0]);  // 0027616C movss [esi], xmm0
    LoadSS(c, 0, R32(c.edx));  // 00276170 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x9758BCu));  // 00276174 mulss xmm0, [0x009758BC]
    W32(c.edx, c.xmm[0].u[0]);  // 0027617C movss [edx], xmm0
    LoadSS(c, 0, R32(c.ecx));  // 00276180 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x9758B8u));  // 00276184 mulss xmm0, [0x009758B8]
    W32(c.ecx, c.xmm[0].u[0]);  // 0027618C movss [ecx], xmm0
    LoadSS(c, 0, R32(c.eax));  // 00276190 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x9758BCu));  // 00276194 mulss xmm0, [0x009758BC]
    W32(c.eax, c.xmm[0].u[0]);  // 0027619C movss [eax], xmm0
    return Ret(c);  // 002761A0 ret
}

// CG_EmptyUnused_276490 (00276490)
void CG_EmptyUnused_276490(X86Context& c) {
    return Ret(c);  // 00276490 ret
}

// CG_EmptyUnused_2764A0 (002764A0)
void CG_EmptyUnused_2764A0(X86Context& c) {
    return Ret(c);  // 002764A0 ret
}

// CG_EmptyUnused_2764B0 (002764B0)
void CG_EmptyUnused_2764B0(X86Context& c) {
    return Ret(c);  // 002764B0 ret
}

// CG_UpdateWhiteFlashColor (002764C0)
// CG_UpdateWhiteFlashColor (and its copy): while a flash (0x973a78 on, started at 0x973a7c) is in its first 100 ms,
// the white fade colour 0x98ad68 with the alpha falling over them. eax as the game leaves it
void CG_UpdateWhiteFlashColor(X86Context& c) {
    c.eax = R32(0x973A78u);  // 002764C0 mov eax, [0x00973A78]
    if (c.eax == 0) goto loc_0027652C;  // 002764C7 jz 0x0027652C
    c.ecx = R32(0x973A7Cu);  // 002764C9 mov ecx, [0x00973A7C]
    if (c.ecx == 0) goto loc_0027652C;  // 002764D1 jz 0x0027652C
    c.eax = R32(0x97253Cu);  // 002764D3 mov eax, [0x0097253C]
    c.eax = c.eax - c.ecx;  // 002764D8 sub eax, ecx
    if (int32_t(c.eax) >= int32_t(0x64u)) goto loc_0027652C;  // 002764DD jnl 0x0027652C
    LoadSS(c, 1, R32(0x83EB20u));  // 002764DF movss xmm1, dword ptr [0x0083EB20]
    c.ecx = 0x64u;  // 002764E7 mov ecx, 0x64
    c.ecx = c.ecx - c.eax;  // 002764EC sub ecx, eax
    if (int32_t(c.ecx) < int32_t(0x64u)) {  // 002764F1 jnl 0x00276501
        c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002764F3 cvtsi2ss xmm0, ecx
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB94u));  // 002764F7 mulss xmm0, [0x0083EB94]
        goto loc_00276504;  // 002764FF jmp 0x00276504
    }
    c.xmm[0] = c.xmm[1];  // 00276501 movaps xmm0, xmm1
loc_00276504:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x94B5D8u));  // 00276504 mulss xmm0, [0x0094B5D8]
    W32(0x98AD70u, c.xmm[1].u[0]);  // 0027650C movss [0x0098AD70], xmm1
    W32(0x98AD6Cu, c.xmm[1].u[0]);  // 00276514 movss [0x0098AD6C], xmm1
    W32(0x98AD68u, c.xmm[1].u[0]);  // 0027651C movss [0x0098AD68], xmm1
    W32(0x98AD74u, c.xmm[0].u[0]);  // 00276524 movss [0x0098AD74], xmm0
loc_0027652C:
    return Ret(c);  // 0027652C ret
}

// CG_UpdateWhiteFlashColor_00276530 (00276530)
// CG_UpdateWhiteFlashColor (and its copy): while a flash (0x973a78 on, started at 0x973a7c) is in its first 100 ms,
// the white fade colour 0x98ad68 with the alpha falling over them. eax as the game leaves it
void CG_UpdateWhiteFlashColor_00276530(X86Context& c) {
    c.eax = R32(0x973A78u);  // 00276530 mov eax, [0x00973A78]
    if (c.eax == 0) goto loc_0027659C;  // 00276537 jz 0x0027659C
    c.ecx = R32(0x973A7Cu);  // 00276539 mov ecx, [0x00973A7C]
    if (c.ecx == 0) goto loc_0027659C;  // 00276541 jz 0x0027659C
    c.eax = R32(0x97253Cu);  // 00276543 mov eax, [0x0097253C]
    c.eax = c.eax - c.ecx;  // 00276548 sub eax, ecx
    if (int32_t(c.eax) >= int32_t(0x64u)) goto loc_0027659C;  // 0027654D jnl 0x0027659C
    LoadSS(c, 1, R32(0x83EB20u));  // 0027654F movss xmm1, dword ptr [0x0083EB20]
    c.ecx = 0x64u;  // 00276557 mov ecx, 0x64
    c.ecx = c.ecx - c.eax;  // 0027655C sub ecx, eax
    if (int32_t(c.ecx) < int32_t(0x64u)) {  // 00276561 jnl 0x00276571
        c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00276563 cvtsi2ss xmm0, ecx
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB94u));  // 00276567 mulss xmm0, [0x0083EB94]
        goto loc_00276574;  // 0027656F jmp 0x00276574
    }
    c.xmm[0] = c.xmm[1];  // 00276571 movaps xmm0, xmm1
loc_00276574:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x94B5D8u));  // 00276574 mulss xmm0, [0x0094B5D8]
    W32(0x98AD70u, c.xmm[1].u[0]);  // 0027657C movss [0x0098AD70], xmm1
    W32(0x98AD6Cu, c.xmm[1].u[0]);  // 00276584 movss [0x0098AD6C], xmm1
    W32(0x98AD68u, c.xmm[1].u[0]);  // 0027658C movss [0x0098AD68], xmm1
    W32(0x98AD74u, c.xmm[0].u[0]);  // 00276594 movss [0x0098AD74], xmm0
loc_0027659C:
    return Ret(c);  // 0027659C ret
}

// CG_EmptyUnused_2765A0 (002765A0)
void CG_EmptyUnused_2765A0(X86Context& c) {
    return Ret(c);  // 002765A0 ret
}

// CG_SetFade (002765B0)
// the fade (CG_SetFade; ecx start time, eax duration, the target alpha in 1/255 on the stack): times kept at
// 0x9730c0/0x9730c4, the target alpha (x 0x83eb30) at 0x9730b8 and, when the fade is already over, at 0x9730bc too
void CG_SetFade(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x4u)));  // 002765B0 cvtsi2ss xmm0, [esp+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB30u));  // 002765B6 mulss xmm0, [0x0083EB30]
    W32(0x9730C0u, c.ecx);  // 002765BE mov [0x009730C0], ecx
    c.ecx = c.ecx + c.eax;  // 002765C4 add ecx, eax
    W32(0x9730C4u, c.eax);  // 002765C6 mov [0x009730C4], eax
    ua = c.ecx; ub = R32(0x97253Cu);
    W32(0x9730B8u, c.xmm[0].u[0]);  // 002765D1 movss [0x009730B8], xmm0
    if (int32_t(ua) <= int32_t(ub)) {  // 002765D9 jnle 0x002765E3
        W32(0x9730BCu, c.xmm[0].u[0]);  // 002765DB movss [0x009730BC], xmm0
    }
    return Ret(c);  // 002765E3 ret
}

// CG_GetAdsOverlayFraction (002765F0)
// how far the ADS overlay shows (into *out): the ADS fraction (0x009725d8) past the weapon's (0x00972acc) overlay
// start, over its length (+0x62c zoomed in 0x00972a74, else +0x630); 1 when that is over 0.01. Only for a weapon
// with an overlay (+0x634 text or +0x638 material) and while aiming
void CG_GetAdsOverlayFraction(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(0x9725D8u));  // 002765F0 movss xmm0, dword ptr [0x009725D8]
    c.xmm[1] = X86Xmm{};  // 002765F8 xorps xmm1, xmm1
    W32(c.ecx, c.xmm[1].u[0]);  // 002765FB movss [ecx], xmm1
    c.edx = R32(0x972ACCu);  // 002765FF mov edx, [0x00972ACC]
    c.eax = R32(c.edx + 0x634u);  // 00276605 mov eax, [edx+0x634]
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 0027660E jnz 0x0027661A
        c.eax = R32(c.edx + 0x638u);  // 00276610 mov eax, [edx+0x638]
        if (c.eax == 0) goto loc_0027668C;  // 00276618 jz 0x0027668C
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0027661D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0027668C;  // 00276621 jnp 0x0027668C
    c.eax = R32(0x972A74u);  // 00276623 mov eax, [0x00972A74]
    ua = c.eax;
    LoadSS(c, 2, R32(0x83EB20u));  // 0027662A movss xmm2, dword ptr [0x0083EB20]
    if (ua != 0) {  // 00276632 jz 0x00276659
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edx + 0x62Cu);  // 00276634 subss xmm2, [edx+0x62C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0027663C subss xmm0, xmm2
        fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
        W32(c.ecx, c.xmm[0].u[0]);  // 00276643 movss [ecx], xmm0
        if (!(fa > fb)) goto loc_0027667F;  // 00276647 jbe 0x0027667F
        c.edx = R32(0x972ACCu);  // 00276649 mov edx, [0x00972ACC]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.edx + 0x62Cu);  // 0027664F divss xmm0, [edx+0x62C]
        goto loc_0027667B;  // 00276657 jmp 0x0027667B
    }
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edx + 0x630u);  // 00276659 subss xmm2, [edx+0x630]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00276661 subss xmm0, xmm2
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.ecx, c.xmm[0].u[0]);  // 00276668 movss [ecx], xmm0
    if (!(fa > fb)) goto loc_0027667F;  // 0027666C jbe 0x0027667F
    c.eax = R32(0x972ACCu);  // 0027666E mov eax, [0x00972ACC]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.eax + 0x630u);  // 00276673 divss xmm0, [eax+0x630]
loc_0027667B:
    W32(c.ecx, c.xmm[0].u[0]);  // 0027667B movss [ecx], xmm0
loc_0027667F:
    LoadSS(c, 0, R32(0x83EB94u));  // 0027667F movss xmm0, dword ptr [0x0083EB94]
    if (!(c.xmm[0].f[0] >= F(c.ecx))) goto loc_0027668F;  // 0027668A jb 0x0027668F
loc_0027668C:
    c.eax = 0u;  // 0027668C xor eax, eax
    return Ret(c);  // 0027668E ret
loc_0027668F:
    c.eax = 0x1u;  // 0027668F mov eax, 0x01
    return Ret(c);  // 00276694 ret
}

// CG_EmptyUnused_2766C0 (002766C0)
void CG_EmptyUnused_2766C0(X86Context& c) {
    return Ret(c);  // 002766C0 ret
}

// CG_ScaleTowards (00276AB0): a value moved from xmm3 towards xmm0 by the frame time (0x972534 times 0x83EB4C) and
// the argument, kept when the step overshoots the gap (x87 compare against 0x83EB88) (in: XMM0, XMM3)
void CG_ScaleTowards(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ecx);  // 00276AB0 push ecx
    c.xmm[1].f[0] = float(int32_t(R32(0x972534u)));  // 00276AB1 cvtsi2ss xmm1, [0x00972534]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB4Cu));  // 00276AB9 mulss xmm1, [0x0083EB4C]
    c.xmm[2] = c.xmm[0];  // 00276AC1 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 00276AC4 subss xmm2, xmm3
    W32(c.esp, c.xmm[2].u[0]);  // 00276AC8 movss [esp], xmm2
    x87_push(c, double(F(c.esp)));  // 00276ACD fld [esp]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00276AD0 mulss xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x8u));  // 00276AD4 mulss xmm1, [esp+0x08]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00276ADA fabs
    x87_push(c, double(F(0x83EB88u)));  // 00276ADC fld [0x0083EB88]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00276AE2 movss [esp+0x08], xmm1
    { double v = ST(c, 1); x87_push(c, v); }  // 00276AE8 fld st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00276AEA fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00276AEC fstp st0
    if (da > db) {  // 00276AEE jbe 0x00276B05
        x87_push(c, double(F(c.esp + 0x8u)));  // 00276AF0 fld [esp+0x08]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00276AF4 fabs
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00276AF6 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00276AF8 fstp st0
        if (da > db) goto loc_00276B07;  // 00276AFA jnbe 0x00276B07
        c.xmm[0] = c.xmm[1];  // 00276AFC movaps xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00276AFF addss xmm0, xmm3
        c.ecx = Pop(c);  // 00276B03 pop ecx
        return Ret(c);  // 00276B04 ret
    }
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00276B05 fstp st0
loc_00276B07:
    c.ecx = Pop(c);  // 00276B07 pop ecx
    return Ret(c);  // 00276B08 ret
}

// CG_ViewWeaponAnimsInactive (00276BD0)
// whether none of the view weapon's four blend anims (the tree's indices +0x2a, +0x2c, +0x30, +0x2e) has weight
// (anim +0x14, 0x00965d00 + index * 0x30). eax: as the game's code leaves it, the answer in its low byte (the high word
// from the eax it was given until an index is read, lahf's flags in its second byte); xmm1 the last weight read
void CG_ViewWeaponAnimsInactive(X86Context& c) {
    uint32_t ua = 0;
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x2Au)));  // 00276BD0 mov ax, word ptr [ecx+0x2A]
    ua = (c.eax & 0xFFFF);
    c.xmm[0] = X86Xmm{};  // 00276BD7 xorps xmm0, xmm0
    if (ua != 0) {  // 00276BDA jz 0x00276BF6
        c.eax = (c.eax & 0xFFFF);  // 00276BDC movzx eax, ax
        c.eax = c.eax + c.eax * 2;  // 00276BDF lea eax, [eax+eax*2]
        c.eax = c.eax << 4u;  // 00276BE2 shl eax, 0x04
        LoadSS(c, 1, R32(c.eax + 0x965D14u));  // 00276BE5 movss xmm1, dword ptr [eax+0x965D14]
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00276BF0 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00276C62;  // 00276BF4 jp 0x00276C62
    }
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x2Cu)));  // 00276BF6 mov ax, word ptr [ecx+0x2C]
    if ((c.eax & 0xFFFF) != 0) {  // 00276BFD jz 0x00276C19
        c.eax = (c.eax & 0xFFFF);  // 00276BFF movzx eax, ax
        c.edx = c.eax + c.eax * 2;  // 00276C02 lea edx, [eax+eax*2]
        c.edx = c.edx << 4u;  // 00276C05 shl edx, 0x04
        LoadSS(c, 1, R32(c.edx + 0x965D14u));  // 00276C08 movss xmm1, dword ptr [edx+0x965D14]
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00276C13 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00276C62;  // 00276C17 jp 0x00276C62
    }
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x30u)));  // 00276C19 mov ax, word ptr [ecx+0x30]
    if ((c.eax & 0xFFFF) != 0) {  // 00276C20 jz 0x00276C3C
        c.eax = (c.eax & 0xFFFF);  // 00276C22 movzx eax, ax
        c.eax = c.eax + c.eax * 2;  // 00276C25 lea eax, [eax+eax*2]
        c.eax = c.eax << 4u;  // 00276C28 shl eax, 0x04
        LoadSS(c, 1, R32(c.eax + 0x965D14u));  // 00276C2B movss xmm1, dword ptr [eax+0x965D14]
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00276C36 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00276C62;  // 00276C3A jp 0x00276C62
    }
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x2Eu)));  // 00276C3C mov ax, word ptr [ecx+0x2E]
    if ((c.eax & 0xFFFF) != 0) {  // 00276C43 jz 0x00276C5F
        c.eax = (c.eax & 0xFFFF);  // 00276C45 movzx eax, ax
        c.ecx = c.eax + c.eax * 2;  // 00276C48 lea ecx, [eax+eax*2]
        c.ecx = c.ecx << 4u;  // 00276C4B shl ecx, 0x04
        LoadSS(c, 1, R32(c.ecx + 0x965D14u));  // 00276C4E movss xmm1, dword ptr [ecx+0x965D14]
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00276C59 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00276C62;  // 00276C5D jp 0x00276C62
    }
    SetLow8(c.eax, 0x1u);  // 00276C5F mov al, 0x01
    return Ret(c);  // 00276C61 ret
loc_00276C62:
    SetLow8(c.eax, 0u);  // 00276C62 xor al, al
    return Ret(c);  // 00276C64 ret
}

// CG_ViewWeaponAnimsFinished (00276C70)
// whether the view weapon's anims 4..22 (the tree's anim indices, esi +0x18) are all done and the ADS fraction
// (0x009725d8) is not between 0.01 and 0.99: an anim (0x00965d00 + index * 0x30) still runs when its time +0 has not
// passed +4, is not 1 and its frame +8 is not past +0xa. Not done: the weapon's +0x80 (edi) set to -1. eax: the
// last anim index read with the answer in its low byte (as the game's code leaves it); ecx and edx as well
void CG_ViewWeaponAnimsFinished(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB20u));  // 00276C70 movss xmm0, dword ptr [0x0083EB20]
    c.edx = 0x4u;  // 00276C78 mov edx, 0x04
    // 00276C7D lea ecx, [ecx] (filler)
loc_00276C80:
    c.eax = (c.edx & 0xFFFF);  // 00276C80 movzx eax, dx
    SetLow16(c.eax, uint32_t(R16(c.esi + c.eax * 2 + 0x18u)));  // 00276C83 mov ax, word ptr [esi+eax*2+0x18]
    if ((c.eax & 0xFFFF) == 0) goto loc_00276CBD;  // 00276C8B jz 0x00276CBD
    c.eax = (c.eax & 0xFFFF);  // 00276C8D movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 00276C90 lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 00276C93 shl ecx, 0x04
    c.ecx = c.ecx + 0x965D00u;  // 00276C96 add ecx, 0x965D00
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 00276C9C movss xmm1, dword ptr [ecx+0x04]
    if (c.xmm[1].f[0] > F(c.ecx)) goto loc_00276CBD;  // 00276CA4 jnbe 0x00276CBD
    LoadSS(c, 1, R32(c.ecx));  // 00276CA6 movss xmm1, dword ptr [ecx]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00276CAD lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00276CBD;  // 00276CB1 jnp 0x00276CBD
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x8u)));  // 00276CB3 mov ax, word ptr [ecx+0x08]
    if (int16_t((c.eax & 0xFFFF)) <= int16_t(uint32_t(R16(c.ecx + 0xAu)))) goto loc_00276CE1;  // 00276CBB jle 0x00276CE1
loc_00276CBD:
    c.edx = c.edx + 1u;  // 00276CBD inc edx
    if (int32_t(c.edx) < int32_t(0x17u)) goto loc_00276C80;  // 00276CC1 jl 0x00276C80
    LoadSS(c, 0, R32(0x9725D8u));  // 00276CC3 movss xmm0, dword ptr [0x009725D8]
    if (!(c.xmm[0].f[0] > F(0x83EB94u))) goto loc_00276CEE;  // 00276CD2 jbe 0x00276CEE
    LoadSS(c, 1, R32(0x83ED08u));  // 00276CD4 movss xmm1, dword ptr [0x0083ED08]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00276CEE;  // 00276CDF jbe 0x00276CEE
loc_00276CE1:
    W32(c.edi + 0x80u, 0xFFFFFFFFu);  // 00276CE1 mov dword ptr [edi+0x80], 0xFFFFFFFF
    SetLow8(c.eax, 0u);  // 00276CEB xor al, al
    return Ret(c);  // 00276CED ret
loc_00276CEE:
    SetLow8(c.eax, 0x1u);  // 00276CEE mov al, 0x01
    return Ret(c);  // 00276CF0 ret
}

// CG_TimeSeconds (002A7D80): the client time (0x97253C) in seconds, in xmm0
void CG_TimeSeconds(X86Context& c) {
    c.xmm[0].f[0] = float(int32_t(R32(0x97253Cu)));  // 002A7D80 cvtsi2ss xmm0, [0x0097253C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 002A7D88 mulss xmm0, [0x0083EB4C]
    return Ret(c);  // 002A7D90 ret
}

// CG_VMCall14 (002AC5B0): the client game VM (0x95F50C) called (VM_Call 0x14) with ecx and eax
void CG_VMCall14(X86Context& c) {
    c.edx = R32(0x95F50Cu);  // 002AC5B0 mov edx, [0x0095F50C]
    Push(c, c.eax);  // 002AC5B6 push eax
    Push(c, c.ecx);  // 002AC5B7 push ecx
    Push(c, 0x14u);  // 002AC5B8 push 0x14
    CallAt(c, 0x002A84E0, 0x002AC5BF);  // 002AC5BA call 0x002A84E0
    c.esp = c.esp + 0xCu;  // 002AC5BF add esp, 0x0C
    return Ret(c);  // 002AC5C2 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002873E0) { decomp::exact::CG_OffsetThirdPersonView(ctx); }
DECOMP_FUNC(002884E0) { decomp::exact::CG_ExecuteNewServerCommands(ctx); }
DECOMP_FUNC(0028B6A0) { decomp::exact::CG_RegisterGraphics(ctx); }
DECOMP_FUNC(0028B960) { decomp::exact::CG_vmMain(ctx); }
DECOMP_FUNC(002F6080) { decomp::exact::HudElem_SetDefaults(ctx); }
DECOMP_FUNC(00234B50) { decomp::exact::CG_R_DrawStretchPic(ctx); }
DECOMP_FUNC(00275780) { decomp::exact::CG_EmptyUnused_275780(ctx); }
DECOMP_FUNC(00275790) { decomp::exact::CG_ReturnOne_275790(ctx); }
DECOMP_FUNC(002757D0) { decomp::exact::CG_StretchPicRotate(ctx); }
DECOMP_FUNC(00275850) { decomp::exact::CG_CallRendererExport1A(ctx); }
DECOMP_FUNC(00275860) { decomp::exact::CG_CallSetFarCullDist(ctx); }
DECOMP_FUNC(00275870) { decomp::exact::CG_SetGlobal8DA6D0(ctx); }
DECOMP_FUNC(00275880) { decomp::exact::CG_EmptyUnused_275880(ctx); }
DECOMP_FUNC(00275890) { decomp::exact::CG_EmptyUnused_275890(ctx); }
DECOMP_FUNC(002758A0) { decomp::exact::CG_ClearSceneCallback(ctx); }
DECOMP_FUNC(002758D0) { decomp::exact::CubicInterpolate(ctx); }
DECOMP_FUNC(00275910) { decomp::exact::CG_EmptyUnused_275910(ctx); }
DECOMP_FUNC(00275920) { decomp::exact::CG_EmptyUnused_275920(ctx); }
DECOMP_FUNC(00275930) { decomp::exact::CG_EmptyUnused_275930(ctx); }
DECOMP_FUNC(00275940) { decomp::exact::CG_EmptyUnused_275940(ctx); }
DECOMP_FUNC(00275950) { decomp::exact::CG_ResetHudIndexes(ctx); }
DECOMP_FUNC(00275970) { decomp::exact::CG_ReturnOne_275970(ctx); }
DECOMP_FUNC(00275980) { decomp::exact::CG_EmptyUnused_275980(ctx); }
DECOMP_FUNC(00275990) { decomp::exact::CG_EmptyUnused_275990(ctx); }
DECOMP_FUNC(002759A0) { decomp::exact::CG_ReturnZero_2759A0(ctx); }
DECOMP_FUNC(002759B0) { decomp::exact::CG_EmptyUnused_2759B0(ctx); }
DECOMP_FUNC(002759C0) { decomp::exact::CG_ReturnZero_2759C0(ctx); }
DECOMP_FUNC(002759D0) { decomp::exact::CG_ReturnZero_2759D0(ctx); }
DECOMP_FUNC(002759E0) { decomp::exact::CG_EmptyUnused_2759E0(ctx); }
DECOMP_FUNC(002759F0) { decomp::exact::CG_EmptyUnused_2759F0(ctx); }
DECOMP_FUNC(00275A00) { decomp::exact::CG_SetTime(ctx); }
DECOMP_FUNC(00275A10) { decomp::exact::CG_ReturnZero_275A10(ctx); }
DECOMP_FUNC(00275A20) { decomp::exact::CG_ReturnZero_275A20(ctx); }
DECOMP_FUNC(00275A30) { decomp::exact::CG_InitLocalEntities(ctx); }
DECOMP_FUNC(00275AB0) { decomp::exact::CG_CompareByDistance(ctx); }
DECOMP_FUNC(00275B10) { decomp::exact::CG_HudAlignX(ctx); }
DECOMP_FUNC(00275C00) { decomp::exact::CG_HudLerpY(ctx); }
DECOMP_FUNC(00275C70) { decomp::exact::CG_HudLerpX(ctx); }
DECOMP_FUNC(00275CE0) { decomp::exact::CG_HudWidthOrDefault(ctx); }
DECOMP_FUNC(00275D70) { decomp::exact::CG_EmptyUnused_275D70(ctx); }
DECOMP_FUNC(00275D80) { decomp::exact::CG_EmptyUnused_275D80(ctx); }
DECOMP_FUNC(00275D90) { decomp::exact::CG_EmptyUnused_275D90(ctx); }
DECOMP_FUNC(00275DA0) { decomp::exact::CG_EmptyUnused_275DA0(ctx); }
DECOMP_FUNC(00275DB0) { decomp::exact::CG_UpdateFrameInterpolation(ctx); }
DECOMP_FUNC(00275E00) { decomp::exact::CG_EmptyUnused_275E00(ctx); }
DECOMP_FUNC(00275E10) { decomp::exact::CG_EmptyUnused_275E10(ctx); }
DECOMP_FUNC(00275E20) { decomp::exact::CG_EmptyUnused_275E20(ctx); }
DECOMP_FUNC(00275E30) { decomp::exact::CG_EmptyUnused_275E30(ctx); }
DECOMP_FUNC(00275E40) { decomp::exact::CG_EmptyUnused_275E40(ctx); }
DECOMP_FUNC(00275EC0) { decomp::exact::CG_EmptyUnused_275EC0(ctx); }
DECOMP_FUNC(00276130) { decomp::exact::CG_ScaleXY(ctx); }
DECOMP_FUNC(00276160) { decomp::exact::CG_ScaleRect(ctx); }
DECOMP_FUNC(00276490) { decomp::exact::CG_EmptyUnused_276490(ctx); }
DECOMP_FUNC(002764A0) { decomp::exact::CG_EmptyUnused_2764A0(ctx); }
DECOMP_FUNC(002764B0) { decomp::exact::CG_EmptyUnused_2764B0(ctx); }
DECOMP_FUNC(002764C0) { decomp::exact::CG_UpdateWhiteFlashColor(ctx); }
DECOMP_FUNC(00276530) { decomp::exact::CG_UpdateWhiteFlashColor_00276530(ctx); }
DECOMP_FUNC(002765A0) { decomp::exact::CG_EmptyUnused_2765A0(ctx); }
DECOMP_FUNC(002765B0) { decomp::exact::CG_SetFade(ctx); }
DECOMP_FUNC(002765F0) { decomp::exact::CG_GetAdsOverlayFraction(ctx); }
DECOMP_FUNC(002766C0) { decomp::exact::CG_EmptyUnused_2766C0(ctx); }
DECOMP_FUNC(00276AB0) { decomp::exact::CG_ScaleTowards(ctx); }
DECOMP_FUNC(00276BD0) { decomp::exact::CG_ViewWeaponAnimsInactive(ctx); }
DECOMP_FUNC(00276C70) { decomp::exact::CG_ViewWeaponAnimsFinished(ctx); }
DECOMP_FUNC(002A7D80) { decomp::exact::CG_TimeSeconds(ctx); }
DECOMP_FUNC(002AC5B0) { decomp::exact::CG_VMCall14(ctx); }
