// Front end and HUD screen functions (agent 1, round 22): the HUD components' setups (use hint, tank icon, health),
// the led pulse, a profile slot made current, a localized texture lookup, the tween of an element, and the screens'
// entry, exit, update and message functions around them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses (methods
// through their vtables, as the game does), and the branches are the game's.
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

}  // namespace

// HudCompUseHint_Setup (00323970): the use hint component (ecx; the HUD panel on the stack, ret 4): its pictures hint_usable (+0xc), hint_health (+8), hud_ammo2.tga (+0x10) and hint_usable_MG (+0x14), and a copy of the panel's Press[Use] text (0x98 bytes, UIText_Construct 0x320690, sized and placed from the original's vtable getters) kept at +0x218, set to layer 3 and coloured white (its vtable +0x90, jumped to)
void HudCompUseHint_Setup(X86Context& c) {
    Push(c, c.ebx);  // 00323970 push ebx
    Push(c, c.esi);  // 00323971 push esi
    c.esi = R32(c.esp + 0xCu);  // 00323972 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00323976 push edi
    Push(c, 0x82DC4Cu);  // 00323977 push 0x82DC4C
    c.eax = c.esi;  // 0032397C mov eax, esi
    c.edi = c.ecx;  // 0032397E mov edi, ecx
    CallAt(c, 0x00321650, 0x00323985);  // 00323980 call 0x00321650
    W32(c.edi + 0xCu, c.eax);  // 00323985 mov [edi+0x0C], eax
    Push(c, 0x82DC40u);  // 00323988 push 0x82DC40
    c.eax = c.esi;  // 0032398D mov eax, esi
    CallAt(c, 0x00321650, 0x00323994);  // 0032398F call 0x00321650
    W32(c.edi + 0x8u, c.eax);  // 00323994 mov [edi+0x08], eax
    Push(c, 0x82DC30u);  // 00323997 push 0x82DC30
    c.eax = c.esi;  // 0032399C mov eax, esi
    CallAt(c, 0x00321650, 0x003239A3);  // 0032399E call 0x00321650
    W32(c.edi + 0x10u, c.eax);  // 003239A3 mov [edi+0x10], eax
    Push(c, 0x82DC20u);  // 003239A6 push 0x82DC20
    c.eax = c.esi;  // 003239AB mov eax, esi
    CallAt(c, 0x00321650, 0x003239B2);  // 003239AD call 0x00321650
    Push(c, c.esi);  // 003239B2 push esi
    c.ebx = 0x82DC14u;  // 003239B3 mov ebx, 0x82DC14
    W32(c.edi + 0x14u, c.eax);  // 003239B8 mov [edi+0x14], eax
    CallAt(c, 0x003215C0, 0x003239C0);  // 003239BB call 0x003215C0
    Push(c, 0x98u);  // 003239C0 push 0x98
    c.esi = c.eax;  // 003239C5 mov esi, eax
    CallAt(c, 0x00042C10, 0x003239CC);  // 003239C7 call 0x00042C10
    c.ebx = c.eax;  // 003239CC mov ebx, eax
    c.esp = c.esp + 0x4u;  // 003239CE add esp, 0x04
    if (c.ebx != 0) {  // 003239D3 jz 0x00323A2C
        c.eax = R32(c.esi);  // 003239D5 mov eax, [esi]
        c.ecx = c.esp + 0x10u;  // 003239D7 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 003239DB push ecx
        c.ecx = c.esi;  // 003239DC mov ecx, esi
        CallAt(c, R32(c.eax + 0xB4u), 0x003239E4);  // 003239DE call [eax+0xB4]
        c.edx = R32(c.eax);  // 003239E4 mov edx, [eax]
        c.eax = R32(c.esi);  // 003239E6 mov eax, [esi]
        Push(c, c.edx);  // 003239E8 push edx
        c.ecx = c.esi;  // 003239E9 mov ecx, esi
        CallAt(c, R32(c.eax + 0xA4u), 0x003239F1);  // 003239EB call [eax+0xA4]
        c.edx = R32(c.esi);  // 003239F1 mov edx, [esi]
        Push(c, c.ecx);  // 003239F3 push ecx
        FstpF(c, c.esp);  // 003239F4 fstp [esp]
        Push(c, 0x0u);  // 003239F7 push 0x00
        Push(c, 0x0u);  // 003239F9 push 0x00
        c.ecx = c.esi;  // 003239FB mov ecx, esi
        CallAt(c, R32(c.edx + 0xCCu), 0x00323A03);  // 003239FD call [edx+0xCC]
        c.eax = R32(c.esi);  // 00323A03 mov eax, [esi]
        Push(c, c.ecx);  // 00323A05 push ecx
        c.ecx = c.esi;  // 00323A06 mov ecx, esi
        FstpF(c, c.esp);  // 00323A08 fstp [esp]
        CallAt(c, R32(c.eax + 0xC8u), 0x00323A11);  // 00323A0B call [eax+0xC8]
        c.edx = R32(c.esi);  // 00323A11 mov edx, [esi]
        Push(c, c.ecx);  // 00323A13 push ecx
        c.ecx = c.esi;  // 00323A14 mov ecx, esi
        FstpF(c, c.esp);  // 00323A16 fstp [esp]
        CallAt(c, R32(c.edx + 0xB0u), 0x00323A1F);  // 00323A19 call [edx+0xB0]
        Push(c, c.eax);  // 00323A1F push eax
        Push(c, c.ebx);  // 00323A20 push ebx
        c.ecx = 0u;  // 00323A21 xor ecx, ecx
        c.edx = 0u;  // 00323A23 xor edx, edx
        CallAt(c, 0x00320690, 0x00323A2A);  // 00323A25 call 0x00320690
        goto loc_00323A2E;  // 00323A2A jmp 0x00323A2E
    }
    c.eax = 0u;  // 00323A2C xor eax, eax
loc_00323A2E:
    W32(c.edi + 0x218u, c.eax);  // 00323A2E mov [edi+0x218], eax
    c.edx = R32(c.eax);  // 00323A34 mov edx, [eax]
    Push(c, 0x3u);  // 00323A36 push 0x03
    c.ecx = c.eax;  // 00323A38 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x00323A40);  // 00323A3A call [edx+0x13C]
    c.ecx = R32(c.edi + 0x218u);  // 00323A40 mov ecx, [edi+0x218]
    SetLow8(c.eax, 0xFFu);  // 00323A46 mov al, 0xFF
    c.edi = Pop(c);  // 00323A48 pop edi
    W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 00323A49 mov byte ptr [esp+0x0C], al
    W8(c.esp + 0xDu, uint8_t((c.eax & 0xFF)));  // 00323A4D mov byte ptr [esp+0x0D], al
    W8(c.esp + 0xEu, uint8_t((c.eax & 0xFF)));  // 00323A51 mov byte ptr [esp+0x0E], al
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 00323A55 mov byte ptr [esp+0x0F], al
    c.eax = R32(c.ecx);  // 00323A59 mov eax, [ecx]
    c.edx = R32(c.esp + 0xCu);  // 00323A5B mov edx, [esp+0x0C]
    c.esi = Pop(c);  // 00323A5F pop esi
    c.ebx = Pop(c);  // 00323A60 pop ebx
    W32(c.esp + 0x4u, c.edx);  // 00323A61 mov [esp+0x04], edx
    return Jump(c, R32(c.eax + 0x90u));  // 00323A65 jmp [eax+0x90]
}

// HudCompLed_Update (00323730): the led1 picture of a component (ecx; dt on the stack, ret 4) while it is shown (+4) with a panel (+8): the timer +0xec run down by dt to 0, and the picture's alpha (its vtable +0x7c, jumped to) 1 at 0, else a triangle wave of the timer over the four bounds 0x83ed38, 0x83eeb8, 0x83eb10, 0x83ecb0
void HudCompLed_Update(X86Context& c) {
    double da = 0, db = 0;
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x4u)));  // 00323730 mov al, byte ptr [ecx+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_00323799;  // 00323735 jz 0x00323799
    c.edx = R32(c.ecx + 0x8u);  // 00323737 mov edx, [ecx+0x08]
    if (c.edx == 0) goto loc_00323799;  // 0032373C jz 0x00323799
    LoadSS(c, 1, R32(c.ecx + 0xECu));  // 0032373E movss xmm1, dword ptr [ecx+0xEC]
    c.xmm[0] = X86Xmm{};  // 00323746 xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0032374C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00323750 jp 0x0032376D
        Push(c, 0x82DAF4u);  // 00323752 push 0x82DAF4
        c.eax = c.edx;  // 00323757 mov eax, edx
        CallAt(c, 0x00321650, 0x0032375E);  // 00323759 call 0x00321650
        c.edx = R32(c.eax);  // 0032375E mov edx, [eax]
        W32(c.esp + 0x4u, 0x3F800000u);  // 00323760 mov dword ptr [esp+0x04], 0x3F800000
        c.ecx = c.eax;  // 00323768 mov ecx, eax
        return Jump(c, R32(c.edx + 0x7Cu));  // 0032376A jmp [edx+0x7C]
    }
    LoadSS(c, 1, R32(c.ecx + 0xECu));  // 0032376D movss xmm1, dword ptr [ecx+0xEC]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00323778 jbe 0x00323788
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x4u);  // 0032377A subss xmm1, [esp+0x04]
        W32(c.ecx + 0xECu, c.xmm[1].u[0]);  // 00323780 movss [ecx+0xEC], xmm1
    }
    if (!(c.xmm[0].f[0] > F(c.ecx + 0xECu))) goto loc_0032379C;  // 0032378F jbe 0x0032379C
    W32(c.ecx + 0xECu, c.xmm[0].u[0]);  // 00323791 movss [ecx+0xEC], xmm0
loc_00323799:
    return Ret(c, 0x4);  // 00323799 ret 0x04
loc_0032379C:
    x87_push(c, double(F(c.ecx + 0xECu)));  // 0032379C fld [ecx+0xEC]
    { uint32_t ea = (uint32_t)(0x83ED38u); x87_push(c, kernel::G<double>(ea)); }  // 003237A2 fld [0x0083ED38]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 003237A8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 003237AA fstp st0
    if (!(da >= db)) goto loc_003237D0;  // 003237AC jb 0x003237D0
    { uint32_t ea = (uint32_t)(0x83EEB8u); x87_push(c, kernel::G<double>(ea)); }  // 003237AE fld [0x0083EEB8]
    x87_push(c, double(F(c.ecx + 0xECu)));  // 003237B4 fld [ecx+0xEC]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 003237BA fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 003237BC fstp st0
    if (!(da > db)) goto loc_003237D0;  // 003237BE jbe 0x003237D0
    x87_push(c, double(F(c.ecx + 0xECu)));  // 003237C0 fld [ecx+0xEC]
    { uint32_t ea = (uint32_t)(0x83EEB8u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 003237C6 fsub [0x0083EEB8]
    { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 003237CC fadd st0, st0
    goto loc_00323844;  // 003237CE jmp 0x00323844
loc_003237D0:
    x87_push(c, double(F(c.ecx + 0xECu)));  // 003237D0 fld [ecx+0xEC]
    { uint32_t ea = (uint32_t)(0x83EEB8u); x87_push(c, kernel::G<double>(ea)); }  // 003237D6 fld [0x0083EEB8]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 003237DC fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 003237DE fstp st0
    if (!(da >= db)) goto loc_00323802;  // 003237E0 jb 0x00323802
    { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 003237E2 fld [0x0083EB10]
    x87_push(c, double(F(c.ecx + 0xECu)));  // 003237E8 fld [ecx+0xEC]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 003237EE fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 003237F0 fstp st0
    if (!(da > db)) goto loc_00323802;  // 003237F2 jbe 0x00323802
    x87_push(c, double(F(c.ecx + 0xECu)));  // 003237F4 fld [ecx+0xEC]
    { uint32_t ea = (uint32_t)(0x83EB10u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 003237FA fsub [0x0083EB10]
    goto loc_0032383C;  // 00323800 jmp 0x0032383C
loc_00323802:
    x87_push(c, double(F(c.ecx + 0xECu)));  // 00323802 fld [ecx+0xEC]
    { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 00323808 fld [0x0083EB10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0032380E fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00323810 fstp st0
    if (!(da >= db)) goto loc_00323836;  // 00323812 jb 0x00323836
    { uint32_t ea = (uint32_t)(0x83ECB0u); x87_push(c, kernel::G<double>(ea)); }  // 00323814 fld [0x0083ECB0]
    x87_push(c, double(F(c.ecx + 0xECu)));  // 0032381A fld [ecx+0xEC]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00323820 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00323822 fstp st0
    if (!(da > db)) goto loc_00323836;  // 00323824 jbe 0x00323836
    x87_push(c, double(F(c.ecx + 0xECu)));  // 00323826 fld [ecx+0xEC]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0032382C fsub [0x0083ECB0]
    { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00323832 fadd st0, st0
    goto loc_00323844;  // 00323834 jmp 0x00323844
loc_00323836:
    x87_push(c, double(F(c.ecx + 0xECu)));  // 00323836 fld [ecx+0xEC]
loc_0032383C:
    { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0032383C fadd st0, st0
    { uint32_t ea = (uint32_t)(0x83EB10u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 0032383E fsubr [0x0083EB10]
loc_00323844:
    Push(c, 0x82DAF4u);  // 00323844 push 0x82DAF4
    FstpF(c, c.esp + 0x8u);  // 00323849 fstp [esp+0x08]
    c.eax = c.edx;  // 0032384D mov eax, edx
    CallAt(c, 0x00321650, 0x00323854);  // 0032384F call 0x00321650
    c.ecx = R32(c.esp + 0x4u);  // 00323854 mov ecx, [esp+0x04]
    c.edx = R32(c.eax);  // 00323858 mov edx, [eax]
    W32(c.esp + 0x4u, c.ecx);  // 0032385A mov [esp+0x04], ecx
    c.ecx = c.eax;  // 0032385E mov ecx, eax
    return Jump(c, R32(c.edx + 0x7Cu));  // 00323860 jmp [edx+0x7C]
}

// HudCompTankIcon_Setup (00323FA0): the tank icon component (ecx; the HUD panel on the stack, ret 4): the stance_stand picture's position read, two pictures made (0x40 bytes each, 0x317050: Tank_Base at +8, Tank_Turret at +0xc), each given its texture (tankbody, tankturret: vtable +0x3c with a white colour and a unit square) and placed by the stance picture with offsets 0x83eb5c, 0x83ece8 and 0x83eed0 (vtable +0x8c)
void HudCompTankIcon_Setup(X86Context& c) {
    c.esp = c.esp - 0x44u;  // 00323FA0 sub esp, 0x44
    c.eax = R32(c.esp + 0x48u);  // 00323FA3 mov eax, [esp+0x48]
    Push(c, c.esi);  // 00323FA7 push esi
    Push(c, c.edi);  // 00323FA8 push edi
    Push(c, 0x82DF98u);  // 00323FA9 push 0x82DF98
    c.edi = c.ecx;  // 00323FAE mov edi, ecx
    CallAt(c, 0x00321650, 0x00323FB5);  // 00323FB0 call 0x00321650
    c.esi = c.eax;  // 00323FB5 mov esi, eax
    c.eax = R32(c.esi);  // 00323FB7 mov eax, [esi]
    c.ecx = c.esi;  // 00323FB9 mov ecx, esi
    CallAt(c, R32(c.eax + 0x9Cu), 0x00323FC1);  // 00323FBB call [eax+0x9C]
    FstpF(c, c.esp + 0x8u);  // 00323FC1 fstp [esp+0x08]
    c.edx = R32(c.esi);  // 00323FC5 mov edx, [esi]
    c.ecx = c.esi;  // 00323FC7 mov ecx, esi
    CallAt(c, R32(c.edx + 0xA0u), 0x00323FCF);  // 00323FC9 call [edx+0xA0]
    FstpF(c, c.esp + 0x50u);  // 00323FCF fstp [esp+0x50]
    c.xmm[0] = X86Xmm{};  // 00323FD3 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x830C1Cu));  // 00323FD6 movss xmm1, dword ptr [0x00830C1C]
    SetLow8(c.eax, 0xFFu);  // 00323FDE mov al, 0xFF
    Push(c, 0x40u);  // 00323FE0 push 0x40
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00323FE2 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00323FE8 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00323FEE movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00323FF4 movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00323FFA movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00324000 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00324006 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0032400C movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00324012 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00324018 movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0032401E movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00324024 movss [esp+0x4C], xmm0
    W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 0032402A mov byte ptr [esp+0x10], al
    W8(c.esp + 0x11u, uint8_t((c.eax & 0xFF)));  // 0032402E mov byte ptr [esp+0x11], al
    W8(c.esp + 0x12u, uint8_t((c.eax & 0xFF)));  // 00324032 mov byte ptr [esp+0x12], al
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 00324036 mov byte ptr [esp+0x13], al
    W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 0032403A mov byte ptr [esp+0x14], al
    W8(c.esp + 0x15u, uint8_t((c.eax & 0xFF)));  // 0032403E mov byte ptr [esp+0x15], al
    W8(c.esp + 0x16u, uint8_t((c.eax & 0xFF)));  // 00324042 mov byte ptr [esp+0x16], al
    W8(c.esp + 0x17u, uint8_t((c.eax & 0xFF)));  // 00324046 mov byte ptr [esp+0x17], al
    W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 0032404A mov byte ptr [esp+0x18], al
    W8(c.esp + 0x19u, uint8_t((c.eax & 0xFF)));  // 0032404E mov byte ptr [esp+0x19], al
    W8(c.esp + 0x1Au, uint8_t((c.eax & 0xFF)));  // 00324052 mov byte ptr [esp+0x1A], al
    W8(c.esp + 0x1Bu, uint8_t((c.eax & 0xFF)));  // 00324056 mov byte ptr [esp+0x1B], al
    W8(c.esp + 0x1Cu, uint8_t((c.eax & 0xFF)));  // 0032405A mov byte ptr [esp+0x1C], al
    W8(c.esp + 0x1Du, uint8_t((c.eax & 0xFF)));  // 0032405E mov byte ptr [esp+0x1D], al
    W8(c.esp + 0x1Eu, uint8_t((c.eax & 0xFF)));  // 00324062 mov byte ptr [esp+0x1E], al
    W8(c.esp + 0x1Fu, uint8_t((c.eax & 0xFF)));  // 00324066 mov byte ptr [esp+0x1F], al
    CallAt(c, 0x00042C10, 0x0032406F);  // 0032406A call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0032406F add esp, 0x04
    if (c.eax != 0) {  // 00324074 jz 0x00324084
        Push(c, 0x82DD30u);  // 00324076 push 0x82DD30
        c.esi = c.eax;  // 0032407B mov esi, eax
        CallAt(c, 0x00317050, 0x00324082);  // 0032407D call 0x00317050
        goto loc_00324086;  // 00324082 jmp 0x00324086
    }
    c.eax = 0u;  // 00324084 xor eax, eax
loc_00324086:
    Push(c, 0x40u);  // 00324086 push 0x40
    W32(c.edi + 0x8u, c.eax);  // 00324088 mov [edi+0x08], eax
    CallAt(c, 0x00042C10, 0x00324090);  // 0032408B call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00324090 add esp, 0x04
    if (c.eax != 0) {  // 00324095 jz 0x003240A5
        Push(c, 0x82DD24u);  // 00324097 push 0x82DD24
        c.esi = c.eax;  // 0032409C mov esi, eax
        CallAt(c, 0x00317050, 0x003240A3);  // 0032409E call 0x00317050
        goto loc_003240A7;  // 003240A3 jmp 0x003240A7
    }
    c.eax = 0u;  // 003240A5 xor eax, eax
loc_003240A7:
    c.ecx = R32(c.edi + 0x8u);  // 003240A7 mov ecx, [edi+0x08]
    Push(c, 0x82DD18u);  // 003240AA push 0x82DD18
    Push(c, 0x0u);  // 003240AF push 0x00
    Push(c, 0x7u);  // 003240B1 push 0x07
    c.edx = c.esp + 0x18u;  // 003240B3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 003240B7 push edx
    c.edx = c.esp + 0x2Cu;  // 003240B8 lea edx, [esp+0x2C]
    W32(c.edi + 0xCu, c.eax);  // 003240BC mov [edi+0x0C], eax
    c.eax = R32(c.ecx);  // 003240BF mov eax, [ecx]
    Push(c, c.edx);  // 003240C1 push edx
    CallAt(c, R32(c.eax + 0x3Cu), 0x003240C5);  // 003240C2 call [eax+0x3C]
    c.ecx = R32(c.edi + 0xCu);  // 003240C5 mov ecx, [edi+0x0C]
    c.eax = R32(c.ecx);  // 003240C8 mov eax, [ecx]
    Push(c, 0x82DD0Cu);  // 003240CA push 0x82DD0C
    Push(c, 0x0u);  // 003240CF push 0x00
    Push(c, 0x7u);  // 003240D1 push 0x07
    c.edx = c.esp + 0x18u;  // 003240D3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 003240D7 push edx
    c.edx = c.esp + 0x2Cu;  // 003240D8 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 003240DC push edx
    CallAt(c, R32(c.eax + 0x3Cu), 0x003240E0);  // 003240DD call [eax+0x3C]
    x87_push(c, double(F(c.esp + 0x8u)));  // 003240E0 fld [esp+0x08]
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 003240E4 movss xmm0, dword ptr [esp+0x50]
    { uint32_t ea = (uint32_t)(0x83EB5Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 003240EA fadd [0x0083EB5C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECE8u);  // 003240F0 subss xmm0, [0x0083ECE8]
    c.ecx = R32(c.edi + 0x8u);  // 003240F8 mov ecx, [edi+0x08]
    c.eax = R32(c.ecx);  // 003240FB mov eax, [ecx]
    FstpF(c, c.esp + 0x8u);  // 003240FD fstp [esp+0x08]
    c.esi = R32(c.esp + 0x8u);  // 00324101 mov esi, [esp+0x08]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00324105 movss [esp+0x50], xmm0
    c.edx = R32(c.esp + 0x50u);  // 0032410B mov edx, [esp+0x50]
    Push(c, c.edx);  // 0032410F push edx
    Push(c, c.esi);  // 00324110 push esi
    CallAt(c, R32(c.eax + 0x8Cu), 0x00324117);  // 00324111 call [eax+0x8C]
    c.ecx = R32(c.edi + 0xCu);  // 00324117 mov ecx, [edi+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 0032411A movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EED0u);  // 00324120 subss xmm0, [0x0083EED0]
    c.eax = R32(c.ecx);  // 00324128 mov eax, [ecx]
    Push(c, c.ecx);  // 0032412A push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0032412B movss [esp], xmm0
    Push(c, c.esi);  // 00324130 push esi
    CallAt(c, R32(c.eax + 0x8Cu), 0x00324137);  // 00324131 call [eax+0x8C]
    c.edi = Pop(c);  // 00324137 pop edi
    c.esi = Pop(c);  // 00324138 pop esi
    c.esp = c.esp + 0x44u;  // 00324139 add esp, 0x44
    return Ret(c, 0x4);  // 0032413C ret 0x04
}

// HudCompHealth_Setup (00324560): the health component (ecx; the HUD panel on the stack, ret 4): the hudhealthbar (+8), hudhealthback (+0xc) and hudhealthcross (+0x10) pictures, and a 0x40-byte bar object made (vtable 0x82a2c0, kept at +0x14) on the bar picture, its width set from its own width getter plus 1
void HudCompHealth_Setup(X86Context& c) {
    Push(c, c.ebx);  // 00324560 push ebx
    Push(c, c.esi);  // 00324561 push esi
    c.esi = R32(c.esp + 0xCu);  // 00324562 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00324566 push edi
    Push(c, 0x82DF1Cu);  // 00324567 push 0x82DF1C
    c.eax = c.esi;  // 0032456C mov eax, esi
    c.edi = c.ecx;  // 0032456E mov edi, ecx
    CallAt(c, 0x00321650, 0x00324575);  // 00324570 call 0x00321650
    W32(c.edi + 0x8u, c.eax);  // 00324575 mov [edi+0x08], eax
    Push(c, 0x82DF0Cu);  // 00324578 push 0x82DF0C
    c.eax = c.esi;  // 0032457D mov eax, esi
    CallAt(c, 0x00321650, 0x00324584);  // 0032457F call 0x00321650
    W32(c.edi + 0xCu, c.eax);  // 00324584 mov [edi+0x0C], eax
    Push(c, 0x82DEFCu);  // 00324587 push 0x82DEFC
    c.eax = c.esi;  // 0032458C mov eax, esi
    CallAt(c, 0x00321650, 0x00324593);  // 0032458E call 0x00321650
    Push(c, 0x40u);  // 00324593 push 0x40
    W32(c.edi + 0x10u, c.eax);  // 00324595 mov [edi+0x10], eax
    CallAt(c, 0x00042C10, 0x0032459D);  // 00324598 call 0x00042C10
    c.esi = c.eax;  // 0032459D mov esi, eax
    c.ebx = 0u;  // 0032459F xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 003245A1 add esp, 0x04
    if (c.esi != c.ebx) {  // 003245A6 jz 0x00324609
        LoadSS(c, 0, R32(0x83EB20u));  // 003245A8 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 003245B0 movss [esi+0x04], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 003245B5 movss xmm0, dword ptr [0x00922EB8]
        W8(c.esi + 0x10u, uint8_t(0x4u));  // 003245BD mov byte ptr [esi+0x10], 0x04
        W32(c.esi, 0x82A2C0u);  // 003245C1 mov dword ptr [esi], 0x82A2C0
        W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 003245C7 movss [esi+0x14], xmm0
        W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 003245CC movss [esi+0x18], xmm0
        W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 003245D1 movss [esi+0x1C], xmm0
        Push(c, c.ebx);  // 003245D6 push ebx
        c.ecx = c.esi + 0x3Cu;  // 003245D7 lea ecx, [esi+0x3C]
        W32(c.esi + 0x20u, c.ebx);  // 003245DA mov [esi+0x20], ebx
        W32(c.esi + 0x24u, c.ebx);  // 003245DD mov [esi+0x24], ebx
        W32(c.esi + 0x28u, c.ebx);  // 003245E0 mov [esi+0x28], ebx
        CallAt(c, 0x0011D5D0, 0x003245E8);  // 003245E3 call 0x0011D5D0
        c.xmm[0] = X86Xmm{};  // 003245E8 xorps xmm0, xmm0
        W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 003245EB movss [esi+0x30], xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 003245F0 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 003245F8 movss [esi+0x34], xmm0
        W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 003245FD movss [esi+0x38], xmm0
        W32(c.esi + 0x2Cu, c.ebx);  // 00324602 mov [esi+0x2C], ebx
        c.ecx = c.esi;  // 00324605 mov ecx, esi
        goto loc_0032460B;  // 00324607 jmp 0x0032460B
    }
    c.ecx = 0u;  // 00324609 xor ecx, ecx
loc_0032460B:
    c.edx = R32(c.edi + 0x8u);  // 0032460B mov edx, [edi+0x08]
    W32(c.edi + 0x14u, c.ecx);  // 0032460E mov [edi+0x14], ecx
    c.eax = R32(c.ecx);  // 00324611 mov eax, [ecx]
    Push(c, c.edx);  // 00324613 push edx
    CallAt(c, R32(c.eax + 0x38u), 0x00324617);  // 00324614 call [eax+0x38]
    c.ecx = R32(c.edi + 0x14u);  // 00324617 mov ecx, [edi+0x14]
    c.esi = R32(c.ecx);  // 0032461A mov esi, [ecx]
    CallAt(c, R32(c.esi + 0x28u), 0x0032461F);  // 0032461C call [esi+0x28]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0032461F fadd [0x0083EB20]
    Push(c, c.ecx);  // 00324625 push ecx
    c.ecx = R32(c.edi + 0x14u);  // 00324626 mov ecx, [edi+0x14]
    FstpF(c, c.esp);  // 00324629 fstp [esp]
    CallAt(c, R32(c.esi + 0x24u), 0x0032462F);  // 0032462C call [esi+0x24]
    c.edi = Pop(c);  // 0032462F pop edi
    c.esi = Pop(c);  // 00324630 pop esi
    c.ebx = Pop(c);  // 00324631 pop ebx
    return Ret(c, 0x4);  // 00324632 ret 0x04
}

// Profile_SelectSlot (00324E40): the profile slot ebx of the manager (stack argument, ret 4) made current: when the slot is in use (+0x11e7 + slot), its data (+0x11c0[slot] + 0x3cd, +0x11dc bytes) copied into the work buffer (+0x11bc, allocated by 0x42c30 when missing) twice (the second copy from the data's second half), its flag byte (+0x3cc) to +0x11e6, +0x11e5 set, +0x11e4 cleared and the slot kept at +0x11e0: 0; else -10 (0xfffffff6). The flag 0x8d50dd cleared either way
void Profile_SelectSlot(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00324E40 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00324E41 mov ebp, [esp+0x08]
    SetLow8(c.eax, uint32_t(R8(c.ebx + c.ebp * 1 + 0x11E7u)));  // 00324E45 mov al, byte ptr [ebx+ebp*1+0x11E7]
    ua = (c.eax & 0xFF);
    W8(0x8D50DDu, uint8_t(0x0u));  // 00324E4E mov byte ptr [0x008D50DD], 0x00
    if (ua != 0) {  // 00324E55 jz 0x00324F20
        c.eax = R32(c.ebp + 0x11BCu);  // 00324E5B mov eax, [ebp+0x11BC]
        ua = c.eax;
        W8(c.ebp + 0x11E4u, uint8_t(0x0u));  // 00324E63 mov byte ptr [ebp+0x11E4], 0x00
        if (ua == 0) {  // 00324E6A jnz 0x00324E81
            c.eax = R32(c.ebp + 0x11DCu);  // 00324E6C mov eax, [ebp+0x11DC]
            Push(c, c.eax);  // 00324E72 push eax
            CallAt(c, 0x00042C30, 0x00324E78);  // 00324E73 call 0x00042C30
            c.esp = c.esp + 0x4u;  // 00324E78 add esp, 0x04
            W32(c.ebp + 0x11BCu, c.eax);  // 00324E7B mov [ebp+0x11BC], eax
        }
        c.eax = R32(c.ebp + c.ebx * 4 + 0x11C0u);  // 00324E81 mov eax, [ebp+ebx*4+0x11C0]
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x3CCu)));  // 00324E88 mov cl, byte ptr [eax+0x3CC]
        c.eax = R32(c.ebp + 0x11BCu);  // 00324E8E mov eax, [ebp+0x11BC]
        ua = c.eax;
        W8(c.ebp + 0x11E6u, uint8_t((c.ecx & 0xFF)));  // 00324E96 mov byte ptr [ebp+0x11E6], cl
        if (ua == 0) {  // 00324E9C jnz 0x00324EB3
            c.eax = R32(c.ebp + 0x11DCu);  // 00324E9E mov eax, [ebp+0x11DC]
            Push(c, c.eax);  // 00324EA4 push eax
            CallAt(c, 0x00042C30, 0x00324EAA);  // 00324EA5 call 0x00042C30
            c.esp = c.esp + 0x4u;  // 00324EAA add esp, 0x04
            W32(c.ebp + 0x11BCu, c.eax);  // 00324EAD mov [ebp+0x11BC], eax
        }
        c.ecx = R32(c.ebp + 0x11DCu);  // 00324EB3 mov ecx, [ebp+0x11DC]
        Push(c, c.esi);  // 00324EB9 push esi
        c.esi = R32(c.ebp + c.ebx * 4 + 0x11C0u);  // 00324EBA mov esi, [ebp+ebx*4+0x11C0]
        c.edx = c.ecx;  // 00324EC1 mov edx, ecx
        c.ecx = c.ecx >> 2u;  // 00324EC3 shr ecx, 0x02
        Push(c, c.edi);  // 00324EC6 push edi
        c.edi = R32(c.ebp + 0x11BCu);  // 00324EC7 mov edi, [ebp+0x11BC]
        c.esi = c.esi + 0x3CDu;  // 00324ECD add esi, 0x3CD
        x86_rep_movs(c, kernel::g_base, 4);  // 00324ED3 rep movsd
        c.ecx = c.edx;  // 00324ED5 mov ecx, edx
        c.ecx = c.ecx & 0x3u;  // 00324ED7 and ecx, 0x03
        x86_rep_movs(c, kernel::g_base, 1);  // 00324EDA rep movsb
        c.eax = R32(c.ebp + c.ebx * 4 + 0x11C0u);  // 00324EDC mov eax, [ebp+ebx*4+0x11C0]
        c.ecx = R32(c.ebp + 0x11DCu);  // 00324EE3 mov ecx, [ebp+0x11DC]
        c.edi = R32(c.ebp + 0x11BCu);  // 00324EE9 mov edi, [ebp+0x11BC]
        c.esi = c.ecx + c.eax * 1 + 0x3CDu;  // 00324EEF lea esi, [ecx+eax*1+0x3CD]
        c.edx = c.ecx;  // 00324EF6 mov edx, ecx
        c.ecx = c.ecx >> 2u;  // 00324EF8 shr ecx, 0x02
        x86_rep_movs(c, kernel::g_base, 4);  // 00324EFB rep movsd
        c.ecx = c.edx;  // 00324EFD mov ecx, edx
        c.ecx = c.ecx & 0x3u;  // 00324EFF and ecx, 0x03
        x86_rep_movs(c, kernel::g_base, 1);  // 00324F02 rep movsb
        c.edi = Pop(c);  // 00324F04 pop edi
        c.esi = Pop(c);  // 00324F05 pop esi
        W8(c.ebp + 0x11E5u, uint8_t(0x1u));  // 00324F06 mov byte ptr [ebp+0x11E5], 0x01
        W8(c.ebp + 0x11E4u, uint8_t(0x0u));  // 00324F0D mov byte ptr [ebp+0x11E4], 0x00
        W32(c.ebp + 0x11E0u, c.ebx);  // 00324F14 mov [ebp+0x11E0], ebx
        c.eax = 0u;  // 00324F1A xor eax, eax
        c.ebp = Pop(c);  // 00324F1C pop ebp
        return Ret(c, 0x4);  // 00324F1D ret 0x04
    }
    c.eax = 0xFFFFFFF6u;  // 00324F20 mov eax, 0xFFFFFFF6
    c.ebp = Pop(c);  // 00324F25 pop ebp
    return Ret(c, 0x4);  // 00324F26 ret 0x04
}

// FE_FindLocalizedTexture (00322B30): a texture by name (esi) for the game's language (0x95f5dc: 1 de_, 2 fr_, 3 es_, 4 it_, by the game's jump table; else no prefix): the prefixed name made with sprintf("%s%s") into a frame string (0x11060) and found (nglFindTexture 0x63530); not found, the plain name
void FE_FindLocalizedTexture(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F5DCu);  // 00322B30 mov ecx, [0x0095F5DC]
    c.esp = c.esp - 0x120u;  // 00322B36 sub esp, 0x120
    c.ecx = c.ecx - 1u;  // 00322B3C dec ecx
    ua = c.ecx; ub = 0x3u;
    c.eax = 0x82DFEBu;  // 00322B40 mov eax, 0x82DFEB
    if (ua > ub) goto loc_00322B68;  // 00322B45 jnbe 0x00322B68
    // 00322B47 jmp [ecx*4+0x322BB8]: the game's table of the four prefixes
    switch (R32(c.ecx * 4 + 0x322BB8u)) {
        case 0x322B4Eu: c.eax = 0x82D814u; break;  // 00322B4E mov eax, 0x82D814
        case 0x322B55u: c.eax = 0x82D810u; break;  // 00322B55 mov eax, 0x82D810
        case 0x322B5Cu: c.eax = 0x82D80Cu; break;  // 00322B5C mov eax, 0x82D80C
        case 0x322B63u: c.eax = 0x82D808u; break;  // 00322B63 mov eax, 0x82D808
        default: return Jump(c, R32(c.ecx * 4 + 0x322BB8u));
    }
loc_00322B68:
    Push(c, c.esi);  // 00322B68 push esi
    Push(c, c.eax);  // 00322B69 push eax
    c.eax = c.esp + 0x28u;  // 00322B6A lea eax, [esp+0x28]
    Push(c, 0x82D800u);  // 00322B6E push 0x82D800
    Push(c, c.eax);  // 00322B73 push eax
    CallAt(c, 0x001EE901, 0x00322B79);  // 00322B74 call 0x001EE901
    c.esp = c.esp + 0x10u;  // 00322B79 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 00322B7C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00322B80 push ecx
    c.ecx = c.esp + 0x4u;  // 00322B81 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x00322B8A);  // 00322B85 call 0x00011060
    c.edx = c.esp;  // 00322B8A lea edx, [esp]
    Push(c, c.edx);  // 00322B8D push edx
    CallAt(c, 0x00063530, 0x00322B93);  // 00322B8E call 0x00063530
    c.esp = c.esp + 0x4u;  // 00322B93 add esp, 0x04
    if (c.eax == 0) {  // 00322B98 jnz 0x00322BB0
        Push(c, c.esi);  // 00322B9A push esi
        c.ecx = c.esp + 0x4u;  // 00322B9B lea ecx, [esp+0x04]
        CallAt(c, 0x00011060, 0x00322BA4);  // 00322B9F call 0x00011060
        c.eax = c.esp;  // 00322BA4 lea eax, [esp]
        Push(c, c.eax);  // 00322BA7 push eax
        CallAt(c, 0x00063530, 0x00322BAD);  // 00322BA8 call 0x00063530
        c.esp = c.esp + 0x4u;  // 00322BAD add esp, 0x04
    }
    c.esp = c.esp + 0x120u;  // 00322BB0 add esp, 0x120
    return Ret(c);  // 00322BB6 ret
}

// UIElement_SetTween (003210F0): an element's (ecx) tween: +0x50 the first argument, flags +0x5c |= 9, and its 0x10-byte tween record (+0x14, made when missing: {second argument, 0, 0, third}) given the second argument at +0 and the third (a float) at +0xc (ret 0xc)
void UIElement_SetTween(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 003210F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 003210F4 push esi
    c.esi = c.ecx;  // 003210F5 mov esi, ecx
    W32(c.esi + 0x50u, c.eax);  // 003210F7 mov [esi+0x50], eax
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x5Cu)));  // 003210FA mov dl, byte ptr [esi+0x5C]
    c.eax = R32(c.esi + 0x14u);  // 003210FD mov eax, [esi+0x14]
    SetLow8(c.edx, (c.edx & 0xFF) | 0x9u);  // 00321100 or dl, 0x09
    ua = c.eax;
    W8(c.esi + 0x5Cu, uint8_t((c.edx & 0xFF)));  // 00321105 mov byte ptr [esi+0x5C], dl
    if (ua == 0) {  // 00321108 jnz 0x00321146
        Push(c, 0x10u);  // 0032110A push 0x10
        CallAt(c, 0x00042C10, 0x00321111);  // 0032110C call 0x00042C10
        c.esp = c.esp + 0x4u;  // 00321111 add esp, 0x04
        if (c.eax != 0) {  // 00321116 jz 0x0032113D
            LoadSS(c, 0, R32(c.esp + 0x10u));  // 00321118 movss xmm0, dword ptr [esp+0x10]
            c.ecx = R32(c.esp + 0xCu);  // 0032111E mov ecx, [esp+0x0C]
            W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 00321122 movss [eax+0x0C], xmm0
            c.xmm[0] = X86Xmm{};  // 00321127 xorps xmm0, xmm0
            W32(c.eax, c.ecx);  // 0032112A mov [eax], ecx
            W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0032112C movss [eax+0x04], xmm0
            W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00321131 movss [eax+0x08], xmm0
            W32(c.esi + 0x14u, c.eax);  // 00321136 mov [esi+0x14], eax
            c.esi = Pop(c);  // 00321139 pop esi
            return Ret(c, 0xC);  // 0032113A ret 0x0C
        }
        c.eax = 0u;  // 0032113D xor eax, eax
        W32(c.esi + 0x14u, c.eax);  // 0032113F mov [esi+0x14], eax
        c.esi = Pop(c);  // 00321142 pop esi
        return Ret(c, 0xC);  // 00321143 ret 0x0C
    }
    c.edx = R32(c.esp + 0xCu);  // 00321146 mov edx, [esp+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0032114A movss xmm0, dword ptr [esp+0x10]
    W32(c.eax, c.edx);  // 00321150 mov [eax], edx
    c.eax = R32(c.esi + 0x14u);  // 00321152 mov eax, [esi+0x14]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 00321155 movss [eax+0x0C], xmm0
    c.esi = Pop(c);  // 0032115A pop esi
    return Ret(c, 0xC);  // 0032115B ret 0x0C
}

// UIScreen_UpdateFlash (0031F370): a screen's (ecx) update (dt on the stack, ret 4): the base update (0x314ba0), then while the flash timer +0xb8 runs and the item +0xb0 is 0 to 6, the timer run down by dt; reaching 0, the item's two elements (+0x54/+0x58 + item * 8) given +0xb4 (their vtable +0x70, the second jumped to)
void UIScreen_UpdateFlash(X86Context& c) {
    float fa = 0, fb = 0;
    c.eax = R32(c.esp + 0x4u);  // 0031F370 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0031F374 push esi
    Push(c, c.eax);  // 0031F375 push eax
    c.esi = c.ecx;  // 0031F376 mov esi, ecx
    CallAt(c, 0x00314BA0, 0x0031F37D);  // 0031F378 call 0x00314BA0
    LoadSS(c, 0, R32(c.esi + 0xB8u));  // 0031F37D movss xmm0, dword ptr [esi+0xB8]
    c.xmm[1] = X86Xmm{};  // 0031F385 xorps xmm1, xmm1
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0031F3D9;  // 0031F38B jbe 0x0031F3D9
    c.eax = R32(c.esi + 0xB0u);  // 0031F38D mov eax, [esi+0xB0]
    if (int32_t(c.eax) < 0) goto loc_0031F3D9;  // 0031F395 jl 0x0031F3D9
    if (int32_t(c.eax) >= int32_t(0x7u)) goto loc_0031F3D9;  // 0031F39A jnl 0x0031F3D9
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x8u);  // 0031F39C subss xmm0, [esp+0x08]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0xB8u, c.xmm[0].u[0]);  // 0031F3A5 movss [esi+0xB8], xmm0
    if (!(fa >= fb)) goto loc_0031F3D9;  // 0031F3AD jb 0x0031F3D9
    c.ecx = R32(c.esi + c.eax * 8 + 0x54u);  // 0031F3AF mov ecx, [esi+eax*8+0x54]
    c.eax = R32(c.esi + 0xB4u);  // 0031F3B3 mov eax, [esi+0xB4]
    c.edx = R32(c.ecx);  // 0031F3B9 mov edx, [ecx]
    Push(c, c.eax);  // 0031F3BB push eax
    CallAt(c, R32(c.edx + 0x70u), 0x0031F3BF);  // 0031F3BC call [edx+0x70]
    c.ecx = R32(c.esi + 0xB0u);  // 0031F3BF mov ecx, [esi+0xB0]
    c.ecx = R32(c.esi + c.ecx * 8 + 0x58u);  // 0031F3C5 mov ecx, [esi+ecx*8+0x58]
    c.eax = R32(c.esi + 0xB4u);  // 0031F3C9 mov eax, [esi+0xB4]
    c.edx = R32(c.ecx);  // 0031F3CF mov edx, [ecx]
    c.esi = Pop(c);  // 0031F3D1 pop esi
    W32(c.esp + 0x4u, c.eax);  // 0031F3D2 mov [esp+0x04], eax
    return Jump(c, R32(c.edx + 0x70u));  // 0031F3D6 jmp [edx+0x70]
loc_0031F3D9:
    c.esi = Pop(c);  // 0031F3D9 pop esi
    return Ret(c, 0x4);  // 0031F3DA ret 0x04
}

// UIScreen_ExitA (0031EC90): a screen's (ecx) exit: unless 0x95f91e is set, its two panels hidden (+0x34 by 0x310010, +0x38 by its vtable +0x3c) and the base exit (0x314c30); then unless 0x95f916 is set, the background movie (0x95f454) restarted: its vtable +8, 0x30fca0, the frame (0xcf100) into the player 0x95f458 +0x60 and 0x5e270 on it
void UIScreen_ExitA(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 0031EC90 mov al, byte ptr [0x0095F91E]
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 0031EC97 push edi
    c.edi = c.ecx;  // 0031EC98 mov edi, ecx
    if (ua == 0) {  // 0031EC9A jnz 0x0031ECBF
        Push(c, c.esi);  // 0031EC9C push esi
        c.esi = R32(c.edi + 0x34u);  // 0031EC9D mov esi, [edi+0x34]
        if (c.esi != 0) {  // 0031ECA2 jz 0x0031ECA9
            CallAt(c, 0x00310010, 0x0031ECA9);  // 0031ECA4 call 0x00310010
        }
        c.eax = R32(c.edi + 0x38u);  // 0031ECA9 mov eax, [edi+0x38]
        ua = c.eax;
        c.esi = Pop(c);  // 0031ECAE pop esi
        if (ua != 0) {  // 0031ECAF jz 0x0031ECB8
            c.ecx = c.eax;  // 0031ECB1 mov ecx, eax
            c.eax = R32(c.ecx);  // 0031ECB3 mov eax, [ecx]
            CallAt(c, R32(c.eax + 0x3Cu), 0x0031ECB8);  // 0031ECB5 call [eax+0x3C]
        }
        c.ecx = c.edi;  // 0031ECB8 mov ecx, edi
        CallAt(c, 0x00314C30, 0x0031ECBF);  // 0031ECBA call 0x00314C30
    }
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0031ECBF mov al, byte ptr [0x0095F916]
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0031ECC6 pop edi
    if (ua != 0) goto loc_0031ECF8;  // 0031ECC7 jnz 0x0031ECF8
    c.ecx = R32(0x95F454u);  // 0031ECC9 mov ecx, [0x0095F454]
    if (c.ecx == 0) goto loc_0031ECF8;  // 0031ECD1 jz 0x0031ECF8
    c.edx = R32(c.ecx);  // 0031ECD3 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x8u), 0x0031ECD8);  // 0031ECD5 call [edx+0x08]
    CallAt(c, 0x0030FCA0, 0x0031ECDD);  // 0031ECD8 call 0x0030FCA0
    c.ecx = R32(0x95F454u);  // 0031ECDD mov ecx, [0x0095F454]
    CallAt(c, 0x000CF100, 0x0031ECE8);  // 0031ECE3 call 0x000CF100
    c.ecx = R32(0x95F458u);  // 0031ECE8 mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 0031ECEE push ecx
    W32(c.ecx + 0x60u, c.eax);  // 0031ECEF mov [ecx+0x60], eax
    CallAt(c, 0x0005E270, 0x0031ECF7);  // 0031ECF2 call 0x0005E270
    c.ecx = Pop(c);  // 0031ECF7 pop ecx
loc_0031ECF8:
    return Ret(c);  // 0031ECF8 ret
}

// UIScreen_ExitB (0031ED50): the same exit with the panels the other way round: +0x38 hidden by 0x310010, the base exit, then +0x34 by its vtable +0x3c; the movie restart as UIScreen_ExitA
void UIScreen_ExitB(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 0031ED50 mov al, byte ptr [0x0095F91E]
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 0031ED57 push edi
    c.edi = c.ecx;  // 0031ED58 mov edi, ecx
    if (ua != 0) goto loc_0031ED7F;  // 0031ED5A jnz 0x0031ED7F
    Push(c, c.esi);  // 0031ED5C push esi
    c.esi = R32(c.edi + 0x38u);  // 0031ED5D mov esi, [edi+0x38]
    if (c.esi != 0) {  // 0031ED62 jz 0x0031ED69
        CallAt(c, 0x00310010, 0x0031ED69);  // 0031ED64 call 0x00310010
    }
    c.ecx = c.edi;  // 0031ED69 mov ecx, edi
    CallAt(c, 0x00314C30, 0x0031ED70);  // 0031ED6B call 0x00314C30
    c.eax = R32(c.edi + 0x34u);  // 0031ED70 mov eax, [edi+0x34]
    ua = c.eax;
    c.esi = Pop(c);  // 0031ED75 pop esi
    if (ua == 0) goto loc_0031ED7F;  // 0031ED76 jz 0x0031ED7F
    c.ecx = c.eax;  // 0031ED78 mov ecx, eax
    c.eax = R32(c.ecx);  // 0031ED7A mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x3Cu), 0x0031ED7F);  // 0031ED7C call [eax+0x3C]
loc_0031ED7F:
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0031ED7F mov al, byte ptr [0x0095F916]
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0031ED86 pop edi
    if (ua != 0) goto loc_0031EDB8;  // 0031ED87 jnz 0x0031EDB8
    c.ecx = R32(0x95F454u);  // 0031ED89 mov ecx, [0x0095F454]
    if (c.ecx == 0) goto loc_0031EDB8;  // 0031ED91 jz 0x0031EDB8
    c.edx = R32(c.ecx);  // 0031ED93 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x8u), 0x0031ED98);  // 0031ED95 call [edx+0x08]
    CallAt(c, 0x0030FCA0, 0x0031ED9D);  // 0031ED98 call 0x0030FCA0
    c.ecx = R32(0x95F454u);  // 0031ED9D mov ecx, [0x0095F454]
    CallAt(c, 0x000CF100, 0x0031EDA8);  // 0031EDA3 call 0x000CF100
    c.ecx = R32(0x95F458u);  // 0031EDA8 mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 0031EDAE push ecx
    W32(c.ecx + 0x60u, c.eax);  // 0031EDAF mov [ecx+0x60], eax
    CallAt(c, 0x0005E270, 0x0031EDB7);  // 0031EDB2 call 0x0005E270
    c.ecx = Pop(c);  // 0031EDB7 pop ecx
loc_0031EDB8:
    return Ret(c);  // 0031EDB8 ret
}

// UIScreen_UpdateFade (0031E630): a fade step: 0x8dce88 (an int) times 0x830670 given to 0x2bd140 (eax 0x95f4cc), the result clamped to 0..1 (0x83eb20) at 0x95f4c4 +0x6018, and 1 - (1 - v)^2 passed to 0xc6490; then the screen 0x95f8f8 shown in mode 3 (its vtable +0xc, jumped to)
void UIScreen_UpdateFade(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 0031E630 push ecx
    c.xmm[0].f[0] = float(int32_t(R32(0x8DCE88u)));  // 0031E631 cvtsi2ss xmm0, [0x008DCE88]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x830670u);  // 0031E639 mulss xmm0, [0x00830670]
    c.eax = R32(0x95F4CCu);  // 0031E641 mov eax, [0x0095F4CC]
    W32(c.esp, c.xmm[0].u[0]);  // 0031E646 movss [esp], xmm0
    CallAt(c, 0x002BD140, 0x0031E650);  // 0031E64B call 0x002BD140
    LoadSS(c, 0, R32(c.esp));  // 0031E650 movss xmm0, dword ptr [esp]
    c.eax = R32(0x95F4C4u);  // 0031E655 mov eax, [0x0095F4C4]
    c.xmm[1] = X86Xmm{};  // 0031E65A xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.eax + 0x6018u, c.xmm[0].u[0]);  // 0031E660 movss [eax+0x6018], xmm0
    if (fa >= fb) {  // 0031E668 jb 0x0031E672
        W32(c.eax + 0x6018u, c.xmm[1].u[0]);  // 0031E66A movss [eax+0x6018], xmm1
    }
    LoadSS(c, 0, R32(c.eax + 0x6018u));  // 0031E672 movss xmm0, dword ptr [eax+0x6018]
    LoadSS(c, 1, R32(0x83EB20u));  // 0031E67A movss xmm1, dword ptr [0x0083EB20]
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) {  // 0031E685 jb 0x0031E68F
        W32(c.eax + 0x6018u, c.xmm[1].u[0]);  // 0031E687 movss [eax+0x6018], xmm1
    }
    c.xmm[0] = c.xmm[1];  // 0031E68F movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x6018u);  // 0031E692 subss xmm0, [eax+0x6018]
    c.xmm[2] = c.xmm[0];  // 0031E69A movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0031E69D mulss xmm2, xmm0
    Push(c, c.ecx);  // 0031E6A1 push ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0031E6A2 subss xmm1, xmm2
    W32(c.esp, c.xmm[1].u[0]);  // 0031E6A6 movss [esp], xmm1
    CallAt(c, 0x000C6490, 0x0031E6B0);  // 0031E6AB call 0x000C6490
    c.ecx = R32(0x95F8F8u);  // 0031E6B0 mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx);  // 0031E6B6 mov eax, [ecx]
    c.esp = c.esp + 0x8u;  // 0031E6B8 add esp, 0x08
    W32(c.esp + 0x4u, 0x3u);  // 0031E6BB mov dword ptr [esp+0x04], 0x03
    return Jump(c, R32(c.eax + 0xCu));  // 0031E6C3 jmp [eax+0x0C]
}

// UIScreen_ExitC (0031DD90): UIScreen_ExitA's exit with the list +0x94 cleared (0x5e270) before the base exit
void UIScreen_ExitC(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 0031DD90 mov al, byte ptr [0x0095F91E]
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 0031DD97 push edi
    c.edi = c.ecx;  // 0031DD98 mov edi, ecx
    if (ua == 0) {  // 0031DD9A jnz 0x0031DDCE
        Push(c, c.esi);  // 0031DD9C push esi
        c.esi = R32(c.edi + 0x34u);  // 0031DD9D mov esi, [edi+0x34]
        if (c.esi != 0) {  // 0031DDA2 jz 0x0031DDA9
            CallAt(c, 0x00310010, 0x0031DDA9);  // 0031DDA4 call 0x00310010
        }
        c.eax = R32(c.edi + 0x38u);  // 0031DDA9 mov eax, [edi+0x38]
        ua = c.eax;
        c.esi = Pop(c);  // 0031DDAE pop esi
        if (ua != 0) {  // 0031DDAF jz 0x0031DDB8
            c.ecx = c.eax;  // 0031DDB1 mov ecx, eax
            c.eax = R32(c.ecx);  // 0031DDB3 mov eax, [ecx]
            CallAt(c, R32(c.eax + 0x3Cu), 0x0031DDB8);  // 0031DDB5 call [eax+0x3C]
        }
        c.ecx = c.edi + 0x94u;  // 0031DDB8 lea ecx, [edi+0x94]
        Push(c, c.ecx);  // 0031DDBE push ecx
        CallAt(c, 0x0005E270, 0x0031DDC4);  // 0031DDBF call 0x0005E270
        c.esp = c.esp + 0x4u;  // 0031DDC4 add esp, 0x04
        c.ecx = c.edi;  // 0031DDC7 mov ecx, edi
        CallAt(c, 0x00314C30, 0x0031DDCE);  // 0031DDC9 call 0x00314C30
    }
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0031DDCE mov al, byte ptr [0x0095F916]
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0031DDD5 pop edi
    if (ua != 0) goto loc_0031DE07;  // 0031DDD6 jnz 0x0031DE07
    c.ecx = R32(0x95F454u);  // 0031DDD8 mov ecx, [0x0095F454]
    if (c.ecx == 0) goto loc_0031DE07;  // 0031DDE0 jz 0x0031DE07
    c.edx = R32(c.ecx);  // 0031DDE2 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x8u), 0x0031DDE7);  // 0031DDE4 call [edx+0x08]
    CallAt(c, 0x0030FCA0, 0x0031DDEC);  // 0031DDE7 call 0x0030FCA0
    c.ecx = R32(0x95F454u);  // 0031DDEC mov ecx, [0x0095F454]
    CallAt(c, 0x000CF100, 0x0031DDF7);  // 0031DDF2 call 0x000CF100
    c.ecx = R32(0x95F458u);  // 0031DDF7 mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 0031DDFD push ecx
    W32(c.ecx + 0x60u, c.eax);  // 0031DDFE mov [ecx+0x60], eax
    CallAt(c, 0x0005E270, 0x0031DE06);  // 0031DE01 call 0x0005E270
    c.ecx = Pop(c);  // 0031DE06 pop ecx
loc_0031DE07:
    return Ret(c);  // 0031DE07 ret
}

// UIScreen_EnterOptions (0031DF90): a screen's (ecx) entry: the base entry (0x316320 with 0), 0x95f91a cleared, its two pictures (+0x68, +0x6c) hidden (vtable +0x7c with 0) and two texts (+0x70, +0x74) emptied (vtable +0x78 with ""), its items refreshed (0x31de10, 0x31d9d0 with the screen in eax, 0x314b20) and the item +0x80 selected (vtable +0x88 with 1)
void UIScreen_EnterOptions(X86Context& c) {
    Push(c, c.esi);  // 0031DF90 push esi
    Push(c, 0x0u);  // 0031DF91 push 0x00
    c.esi = c.ecx;  // 0031DF93 mov esi, ecx
    CallAt(c, 0x00316320, 0x0031DF9A);  // 0031DF95 call 0x00316320
    W8(0x95F91Au, uint8_t(0x0u));  // 0031DF9A mov byte ptr [0x0095F91A], 0x00
    c.ecx = R32(c.esi + 0x68u);  // 0031DFA1 mov ecx, [esi+0x68]
    c.eax = R32(c.ecx);  // 0031DFA4 mov eax, [ecx]
    c.esp = c.esp + 0x4u;  // 0031DFA6 add esp, 0x04
    Push(c, 0x0u);  // 0031DFA9 push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0031DFAE);  // 0031DFAB call [eax+0x7C]
    c.ecx = R32(c.esi + 0x6Cu);  // 0031DFAE mov ecx, [esi+0x6C]
    c.edx = R32(c.ecx);  // 0031DFB1 mov edx, [ecx]
    Push(c, 0x0u);  // 0031DFB3 push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x0031DFB8);  // 0031DFB5 call [edx+0x7C]
    c.ecx = R32(c.esi + 0x70u);  // 0031DFB8 mov ecx, [esi+0x70]
    c.eax = R32(c.ecx);  // 0031DFBB mov eax, [ecx]
    Push(c, 0x82DFEBu);  // 0031DFBD push 0x82DFEB
    CallAt(c, R32(c.eax + 0x78u), 0x0031DFC5);  // 0031DFC2 call [eax+0x78]
    c.ecx = R32(c.esi + 0x74u);  // 0031DFC5 mov ecx, [esi+0x74]
    c.edx = R32(c.ecx);  // 0031DFC8 mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 0031DFCA push 0x82DFEB
    CallAt(c, R32(c.edx + 0x78u), 0x0031DFD2);  // 0031DFCF call [edx+0x78]
    c.eax = c.esi;  // 0031DFD2 mov eax, esi
    CallAt(c, 0x0031DE10, 0x0031DFD9);  // 0031DFD4 call 0x0031DE10
    c.eax = c.esi;  // 0031DFD9 mov eax, esi
    CallAt(c, 0x0031D9D0, 0x0031DFE0);  // 0031DFDB call 0x0031D9D0
    c.ecx = c.esi;  // 0031DFE0 mov ecx, esi
    CallAt(c, 0x00314B20, 0x0031DFE7);  // 0031DFE2 call 0x00314B20
    c.ecx = R32(c.esi + 0x80u);  // 0031DFE7 mov ecx, [esi+0x80]
    c.eax = R32(c.esi);  // 0031DFED mov eax, [esi]
    Push(c, 0x1u);  // 0031DFEF push 0x01
    Push(c, c.ecx);  // 0031DFF1 push ecx
    c.ecx = c.esi;  // 0031DFF2 mov ecx, esi
    CallAt(c, R32(c.eax + 0x88u), 0x0031DFFA);  // 0031DFF4 call [eax+0x88]
    c.esi = Pop(c);  // 0031DFFA pop esi
    return Ret(c);  // 0031DFFB ret
}

// UIScreenCaption_Construct (003308A0): a screen object (ecx; eax its argument): the base constructor (0x315210 with eax, 0, 0, 8, 0), vtables 0x829e10 and (the member at +0x34) 0x829e0c, the member's string set up (0xd0cc0), +0x38 and the bytes +0x3c, +0x3d, +0x40, +0x41 cleared. Returns the object
void UIScreenCaption_Construct(X86Context& c) {
    Push(c, c.ebx);  // 003308A0 push ebx
    Push(c, c.esi);  // 003308A1 push esi
    Push(c, c.edi);  // 003308A2 push edi
    c.ebx = 0u;  // 003308A3 xor ebx, ebx
    Push(c, c.ebx);  // 003308A5 push ebx
    Push(c, 0x8u);  // 003308A6 push 0x08
    Push(c, c.ebx);  // 003308A8 push ebx
    Push(c, c.ebx);  // 003308A9 push ebx
    c.esi = c.ecx;  // 003308AA mov esi, ecx
    Push(c, c.eax);  // 003308AC push eax
    c.edi = 0u;  // 003308AD xor edi, edi
    CallAt(c, 0x00315210, 0x003308B4);  // 003308AF call 0x00315210
    c.eax = c.esi + 0x34u;  // 003308B4 lea eax, [esi+0x34]
    W32(c.eax, 0x829AB4u);  // 003308B7 mov dword ptr [eax], 0x829AB4
    Push(c, c.eax);  // 003308BD push eax
    W32(c.esi, 0x829E10u);  // 003308BE mov dword ptr [esi], 0x829E10
    W32(c.eax, 0x829E0Cu);  // 003308C4 mov dword ptr [eax], 0x829E0C
    CallAt(c, 0x000D0CC0, 0x003308CF);  // 003308CA call 0x000D0CC0
    c.esp = c.esp + 0x4u;  // 003308CF add esp, 0x04
    c.edi = Pop(c);  // 003308D2 pop edi
    W32(c.esi + 0x38u, c.ebx);  // 003308D3 mov [esi+0x38], ebx
    W8(c.esi + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 003308D6 mov byte ptr [esi+0x3C], bl
    W8(c.esi + 0x3Du, uint8_t((c.ebx & 0xFF)));  // 003308D9 mov byte ptr [esi+0x3D], bl
    W8(c.esi + 0x40u, uint8_t((c.ebx & 0xFF)));  // 003308DC mov byte ptr [esi+0x40], bl
    W8(c.esi + 0x41u, uint8_t((c.ebx & 0xFF)));  // 003308DF mov byte ptr [esi+0x41], bl
    c.eax = c.esi;  // 003308E2 mov eax, esi
    c.esi = Pop(c);  // 003308E4 pop esi
    c.ebx = Pop(c);  // 003308E5 pop ebx
    return Ret(c);  // 003308E6 ret
}

// FE_RestartMission (0032DC70): the restart: 0x95f919 cleared, the game paused state ended (0x2c8d60, 0x298b20 with 0x95f5c4, 0xc3700), cl_paused set to 0 (Cvar_Set 0x29c030 forced), 0x95f470/0x95f474 cleared, the in-game screen's text emptied and its alpha +0x60 set (0x83eb34), 0x8dce69 from the profile, and map_restart run (0x2b1eb0). al 1
void FE_RestartMission(X86Context& c) {
    Push(c, c.ebx);  // 0032DC70 push ebx
    c.ebx = R32(0x95F4C4u);  // 0032DC71 mov ebx, [0x0095F4C4]
    Push(c, c.esi);  // 0032DC77 push esi
    W8(0x95F919u, uint8_t(0x0u));  // 0032DC78 mov byte ptr [0x0095F919], 0x00
    CallAt(c, 0x002C8D60, 0x0032DC84);  // 0032DC7F call 0x002C8D60
    c.eax = R32(0x95F5C4u);  // 0032DC84 mov eax, [0x0095F5C4]
    CallAt(c, 0x00298B20, 0x0032DC8E);  // 0032DC89 call 0x00298B20
    CallAt(c, 0x000C3700, 0x0032DC93);  // 0032DC8E call 0x000C3700
    Push(c, 0x1u);  // 0032DC93 push 0x01
    Push(c, 0x82E098u);  // 0032DC95 push 0x82E098
    Push(c, 0x82CA00u);  // 0032DC9A push 0x82CA00
    CallAt(c, 0x0029C030, 0x0032DCA4);  // 0032DC9F call 0x0029C030
    c.eax = 0u;  // 0032DCA4 xor eax, eax
    W32(0x95F470u, c.eax);  // 0032DCA6 mov [0x0095F470], eax
    W32(0x95F474u, c.eax);  // 0032DCAB mov [0x0095F474], eax
    c.eax = R32(0x95F8F0u);  // 0032DCB0 mov eax, [0x0095F8F0]
    c.ecx = R32(c.eax + 0x3Cu);  // 0032DCB5 mov ecx, [eax+0x3C]
    c.esp = c.esp + 0xCu;  // 0032DCB8 add esp, 0x0C
    c.esi = c.eax;  // 0032DCBB mov esi, eax
    c.eax = R32(c.ecx);  // 0032DCBD mov eax, [ecx]
    Push(c, 0x82DFEBu);  // 0032DCBF push 0x82DFEB
    CallAt(c, R32(c.eax + 0x78u), 0x0032DCC7);  // 0032DCC4 call [eax+0x78]
    LoadSS(c, 0, R32(0x83EB34u));  // 0032DCC7 movss xmm0, dword ptr [0x0083EB34]
    W32(c.esi + 0x60u, c.xmm[0].u[0]);  // 0032DCCF movss [esi+0x60], xmm0
    c.ecx = R32(0x95F8FCu);  // 0032DCD4 mov ecx, [0x0095F8FC]
    c.edx = R32(c.ecx + 0x4u);  // 0032DCDA mov edx, [ecx+0x04]
    c.eax = R32(c.edx);  // 0032DCDD mov eax, [edx]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x40u)));  // 0032DCDF mov cl, byte ptr [eax+0x40]
    c.eax = 0x82C874u;  // 0032DCE2 mov eax, 0x82C874
    W8(0x8DCE69u, uint8_t((c.ecx & 0xFF)));  // 0032DCE7 mov byte ptr [0x008DCE69], cl
    CallAt(c, 0x002B1EB0, 0x0032DCF2);  // 0032DCED call 0x002B1EB0
    c.esi = Pop(c);  // 0032DCF2 pop esi
    SetLow8(c.eax, 0x1u);  // 0032DCF3 mov al, 0x01
    c.ebx = Pop(c);  // 0032DCF5 pop ebx
    return Ret(c);  // 0032DCF6 ret
}

// UIList_SelectPrev (0032E590): a list (ecx): the selection +0x18 moved back (wrapping to count +0x1c - 1), refreshed (0x32e310), and the text element +0x10 given the entry's name (entry +6) or nothing (its vtable +0x78); ax 0xffff
void UIList_SelectPrev(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0032E590 push ebx
    c.ebx = c.ecx;  // 0032E591 mov ebx, ecx
    W16(c.ebx + 0x18u, uint16_t(uint32_t(R16(c.ebx + 0x18u)) - 1u));  // 0032E593 dec word ptr [ebx+0x18]
    ua = uint32_t(R16(c.ebx + 0x18u));
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x18u)));  // 0032E597 mov ax, word ptr [ebx+0x18]
    if (int16_t(ua) < 0) {  // 0032E59B jns 0x0032E5A7
        SetLow16(c.eax, uint32_t(R16(c.ebx + 0x1Cu)));  // 0032E59D mov ax, word ptr [ebx+0x1C]
        SetLow16(c.eax, (c.eax & 0xFFFF) - 1u);  // 0032E5A1 dec ax
        W16(c.ebx + 0x18u, uint16_t((c.eax & 0xFFFF)));  // 0032E5A3 mov word ptr [ebx+0x18], ax
    }
    CallAt(c, 0x0032E310, 0x0032E5AC);  // 0032E5A7 call 0x0032E310
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x18u)))));  // 0032E5AC movsx ecx, word ptr [ebx+0x18]
    c.edx = R32(c.ebx + 0x20u);  // 0032E5B0 mov edx, [ebx+0x20]
    c.eax = c.edx + c.ecx * 4;  // 0032E5B3 lea eax, [edx+ecx*4]
    c.eax = R32(c.eax);  // 0032E5B6 mov eax, [eax]
    if (c.eax != 0) {  // 0032E5BA jz 0x0032E5CE
        c.ecx = R32(c.ebx + 0x10u);  // 0032E5BC mov ecx, [ebx+0x10]
        c.edx = R32(c.ecx);  // 0032E5BF mov edx, [ecx]
        c.eax = c.eax + 0x6u;  // 0032E5C1 add eax, 0x06
        Push(c, c.eax);  // 0032E5C4 push eax
        CallAt(c, R32(c.edx + 0x78u), 0x0032E5C8);  // 0032E5C5 call [edx+0x78]
        SetLow16(c.eax, (c.eax & 0xFFFF) | 0xFFFFu);  // 0032E5C8 or ax, 0xFFFF
        c.ebx = Pop(c);  // 0032E5CC pop ebx
        return Ret(c);  // 0032E5CD ret
    }
    c.ecx = R32(c.ebx + 0x10u);  // 0032E5CE mov ecx, [ebx+0x10]
    c.edx = R32(c.ecx);  // 0032E5D1 mov edx, [ecx]
    c.eax = 0u;  // 0032E5D3 xor eax, eax
    Push(c, c.eax);  // 0032E5D5 push eax
    CallAt(c, R32(c.edx + 0x78u), 0x0032E5D9);  // 0032E5D6 call [edx+0x78]
    SetLow16(c.eax, (c.eax & 0xFFFF) | 0xFFFFu);  // 0032E5D9 or ax, 0xFFFF
    c.ebx = Pop(c);  // 0032E5DD pop ebx
    return Ret(c);  // 0032E5DE ret
}

// UIScreen_ShowControllerDisconnected (0032D710): a screen's (ecx) controller message: with its text +0x38, the localized CGAME_XBOX_CONTROLLER_DISCONNECTED1 and 2 (0x24440 hash, 0x2984f0 lookup in 0x95f5d8, NO STRING when missing) and the port number (0x8d50d8 + 1) put together ("%s %d %s"), widened (0x11eb50, 0x30f4d0) and set on the text (0x11d5e0, its vtable +0x144), the text shown (+0x3c), the panel +0x34 hidden (0x310010) and the base exit (0x314c30)
void UIScreen_ShowControllerDisconnected(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x204u;  // 0032D710 sub esp, 0x204
    Push(c, c.ebx);  // 0032D716 push ebx
    Push(c, c.ebp);  // 0032D717 push ebp
    c.ebx = c.ecx;  // 0032D718 mov ebx, ecx
    c.eax = R32(c.ebx + 0x38u);  // 0032D71A mov eax, [ebx+0x38]
    ua = c.eax;
    Push(c, c.esi);  // 0032D71F push esi
    Push(c, c.edi);  // 0032D720 push edi
    if (ua == 0) goto loc_0032D7F5;  // 0032D721 jz 0x0032D7F5
    c.esi = R32(0x95F5D8u);  // 0032D727 mov esi, [0x0095F5D8]
    c.edi = 0x82B1F8u;  // 0032D72D mov edi, 0x82B1F8
    c.eax = c.edi;  // 0032D732 mov eax, edi
    CallAt(c, 0x00024440, 0x0032D739);  // 0032D734 call 0x00024440
    Push(c, c.eax);  // 0032D739 push eax
    c.eax = c.esi;  // 0032D73A mov eax, esi
    CallAt(c, 0x002984F0, 0x0032D741);  // 0032D73C call 0x002984F0
    if (c.eax == 0) goto loc_0032D751;  // 0032D743 jz 0x0032D751
    c.edi = R32(c.eax + 0x8u);  // 0032D745 mov edi, [eax+0x08]
    if (c.edi != 0) goto loc_0032D751;  // 0032D74A jnz 0x0032D751
    c.edi = 0x8379B4u;  // 0032D74C mov edi, 0x8379B4
loc_0032D751:
    c.ebp = R32(0x95F5D8u);  // 0032D751 mov ebp, [0x0095F5D8]
    c.esi = 0x82B1D4u;  // 0032D757 mov esi, 0x82B1D4
    c.eax = c.esi;  // 0032D75C mov eax, esi
    CallAt(c, 0x00024440, 0x0032D763);  // 0032D75E call 0x00024440
    Push(c, c.eax);  // 0032D763 push eax
    c.eax = c.ebp;  // 0032D764 mov eax, ebp
    CallAt(c, 0x002984F0, 0x0032D76B);  // 0032D766 call 0x002984F0
    if (c.eax == 0) goto loc_0032D77B;  // 0032D76D jz 0x0032D77B
    c.esi = R32(c.eax + 0x8u);  // 0032D76F mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_0032D77B;  // 0032D774 jnz 0x0032D77B
    c.esi = 0x8379B4u;  // 0032D776 mov esi, 0x8379B4
loc_0032D77B:
    c.eax = R32(0x8D50D8u);  // 0032D77B mov eax, [0x008D50D8]
    Push(c, c.esi);  // 0032D780 push esi
    c.eax = c.eax + 1u;  // 0032D781 inc eax
    Push(c, c.eax);  // 0032D782 push eax
    Push(c, c.edi);  // 0032D783 push edi
    c.ecx = c.esp + 0x20u;  // 0032D784 lea ecx, [esp+0x20]
    Push(c, 0x82B1C8u);  // 0032D788 push 0x82B1C8
    Push(c, c.ecx);  // 0032D78D push ecx
    CallAt(c, 0x001EE901, 0x0032D793);  // 0032D78E call 0x001EE901
    c.esp = c.esp + 0x10u;  // 0032D793 add esp, 0x10
    c.edx = c.esp + 0x18u;  // 0032D796 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0032D79A mov ecx, esp
    Push(c, c.edx);  // 0032D79C push edx
    CallAt(c, 0x0011EB50, 0x0032D7A2);  // 0032D79D call 0x0011EB50
    c.edi = c.esp + 0x14u;  // 0032D7A2 lea edi, [esp+0x14]
    CallAt(c, 0x0030F4D0, 0x0032D7AB);  // 0032D7A6 call 0x0030F4D0
    c.eax = R32(c.ebx + 0x38u);  // 0032D7AB mov eax, [ebx+0x38]
    c.esi = R32(c.eax);  // 0032D7AE mov esi, [eax]
    c.esp = c.esp + 0x4u;  // 0032D7B0 add esp, 0x04
    Push(c, 0xBF800000u);  // 0032D7B3 push 0xBF800000
    Push(c, 0x104u);  // 0032D7B8 push 0x104
    Push(c, c.ecx);  // 0032D7BD push ecx
    c.edx = c.edi;  // 0032D7BE mov edx, edi
    c.ecx = c.esp;  // 0032D7C0 mov ecx, esp
    Push(c, c.edx);  // 0032D7C2 push edx
    CallAt(c, 0x0011D5E0, 0x0032D7C8);  // 0032D7C3 call 0x0011D5E0
    c.ecx = R32(c.ebx + 0x38u);  // 0032D7C8 mov ecx, [ebx+0x38]
    CallAt(c, R32(c.esi + 0x144u), 0x0032D7D1);  // 0032D7CB call [esi+0x144]
    c.ecx = R32(c.ebx + 0x38u);  // 0032D7D1 mov ecx, [ebx+0x38]
    c.eax = R32(c.ecx);  // 0032D7D4 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x3Cu), 0x0032D7D9);  // 0032D7D6 call [eax+0x3C]
    c.esi = R32(c.ebx + 0x34u);  // 0032D7D9 mov esi, [ebx+0x34]
    if (c.esi != 0) {  // 0032D7DE jz 0x0032D7E5
        CallAt(c, 0x00310010, 0x0032D7E5);  // 0032D7E0 call 0x00310010
    }
    c.ecx = c.ebx;  // 0032D7E5 mov ecx, ebx
    CallAt(c, 0x00314C30, 0x0032D7EC);  // 0032D7E7 call 0x00314C30
    c.ecx = c.esp + 0x10u;  // 0032D7EC lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x0032D7F5);  // 0032D7F0 call 0x0011D640
loc_0032D7F5:
    c.edi = Pop(c);  // 0032D7F5 pop edi
    c.esi = Pop(c);  // 0032D7F6 pop esi
    c.ebp = Pop(c);  // 0032D7F7 pop ebp
    c.ebx = Pop(c);  // 0032D7F8 pop ebx
    c.esp = c.esp + 0x204u;  // 0032D7F9 add esp, 0x204
    return Ret(c);  // 0032D7FF ret
}

}  // namespace decomp

DECOMP_FUNC(00323970) { decomp::HudCompUseHint_Setup(ctx); }
DECOMP_FUNC(00323730) { decomp::HudCompLed_Update(ctx); }
DECOMP_FUNC(00323FA0) { decomp::HudCompTankIcon_Setup(ctx); }
DECOMP_FUNC(00324560) { decomp::HudCompHealth_Setup(ctx); }
DECOMP_FUNC(00324E40) { decomp::Profile_SelectSlot(ctx); }
DECOMP_FUNC(00322B30) { decomp::FE_FindLocalizedTexture(ctx); }
DECOMP_FUNC(003210F0) { decomp::UIElement_SetTween(ctx); }
DECOMP_FUNC(0031F370) { decomp::UIScreen_UpdateFlash(ctx); }
DECOMP_FUNC(0031EC90) { decomp::UIScreen_ExitA(ctx); }
DECOMP_FUNC(0031ED50) { decomp::UIScreen_ExitB(ctx); }
DECOMP_FUNC(0031E630) { decomp::UIScreen_UpdateFade(ctx); }
DECOMP_FUNC(0031DD90) { decomp::UIScreen_ExitC(ctx); }
DECOMP_FUNC(0031DF90) { decomp::UIScreen_EnterOptions(ctx); }
DECOMP_FUNC(003308A0) { decomp::UIScreenCaption_Construct(ctx); }
DECOMP_FUNC(0032DC70) { decomp::FE_RestartMission(ctx); }
DECOMP_FUNC(0032E590) { decomp::UIList_SelectPrev(ctx); }
DECOMP_FUNC(0032D710) { decomp::UIScreen_ShowControllerDisconnected(ctx); }
