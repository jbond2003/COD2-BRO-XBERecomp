// script / PROLOGUE mission section, agent 1 round 61: prologue level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_prologue_AnimCallByNames (0041BA00): (a, b) both names hashed (Scr_HashName) and passed with 0 to BroLvl_prologue_AnimCallByType; the result made a mask (-1 when it is not 0) and anded with the first hash
void BroLvl_prologue_AnimCallByNames(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0041BA00 sub esp, 0x08
    c.eax = R32(c.esp + 0xCu);  // 0041BA03 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 0041BA07 push esi
    Push(c, c.eax);  // 0041BA08 push eax
    c.ecx = c.esp + 0xCu;  // 0041BA09 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0041BA0D push ecx
    W32(c.esp + 0xCu, 0x0u);  // 0041BA0E mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D890, 0x0041BA1B);  // 0041BA16 call 0x0011D890
    c.edx = R32(c.esp + 0x1Cu);  // 0041BA1B mov edx, [esp+0x1C]
    c.esi = R32(c.eax);  // 0041BA1F mov esi, [eax]
    Push(c, c.edx);  // 0041BA21 push edx
    c.eax = c.esp + 0x14u;  // 0041BA22 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0041BA26 push eax
    CallAt(c, 0x0011D890, 0x0041BA2C);  // 0041BA27 call 0x0011D890
    c.eax = R32(c.eax);  // 0041BA2C mov eax, [eax]
    Push(c, 0x0u);  // 0041BA2E push 0x00
    c.ecx = c.esp + 0x18u;  // 0041BA30 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0041BA34 push ecx
    Push(c, c.eax);  // 0041BA35 push eax
    Push(c, c.esi);  // 0041BA36 push esi
    CallAt(c, 0x0041B800, 0x0041BA3C);  // 0041BA37 call 0x0041B800
    c.ecx = R32(c.esp + 0x24u);  // 0041BA3C mov ecx, [esp+0x24]
    c.esp = c.esp + 0x20u;  // 0041BA40 add esp, 0x20
    c.eax = 0u - c.eax;  // 0041BA43 neg eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 0041BA45 sbb eax, eax (the carry of the neg: the value was not 0)
    c.eax = c.eax & c.ecx;  // 0041BA47 and eax, ecx
    c.esi = Pop(c);  // 0041BA49 pop esi
    c.esp = c.esp + 0x8u;  // 0041BA4A add esp, 0x08
    return Ret(c);  // 0041BA4D ret
}

// BroLvl_prologue_UpdatePitchField (0041EAC0): (?, ent) ends on "death" (Scr_EndOnString); when the entity's pitch field is not defined it is set from 0x922BA0 and 0x922230 (5.0); then while it is past the float at 0x83EF1C it is moved by a scaled step (ScrField_pitch)
void BroLvl_prologue_UpdatePitchField(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 0041EAC0 sub esp, 0x1C
    Push(c, c.esi);  // 0041EAC3 push esi
    c.esi = R32(c.esp + 0x24u);  // 0041EAC4 mov esi, [esp+0x24]
    Push(c, 0x831F60u);  // 0041EAC8 push 0x831F60
    Push(c, c.ecx);  // 0041EACD push ecx
    c.eax = c.esp;  // 0041EACE mov eax, esp
    W32(c.eax, c.esi);  // 0041EAD0 mov [eax], esi
    CallAt(c, 0x0011D930, 0x0041EAD7);  // 0041EAD2 call 0x0011D930
    c.esp = c.esp + 0x4u;  // 0041EAD7 add esp, 0x04
    c.eax = c.esp;  // 0041EADA mov eax, esp
    W32(c.eax, c.esi);  // 0041EADC mov [eax], esi
    c.eax = c.esp + 0x28u;  // 0041EADE lea eax, [esp+0x28]
    Push(c, c.eax);  // 0041EAE2 push eax
    CallAt(c, 0x0012BBD0, 0x0041EAE8);  // 0041EAE3 call 0x0012BBD0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0041EAE8 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0041EAEA add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0041EAEF jnz 0x0041EB37
        c.ecx = c.esp + 0x14u;  // 0041EAF1 lea ecx, [esp+0x14]
        Push(c, c.esi);  // 0041EAF5 push esi
        Push(c, c.ecx);  // 0041EAF6 push ecx
        CallAt(c, R32(0x922BA0u), 0x0041EAFD);  // 0041EAF7 call [0x00922BA0]
        c.edx = R32(c.eax);  // 0041EAFD mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 0041EAFF mov ecx, [eax+0x04]
        W32(c.esp + 0x10u, c.edx);  // 0041EB02 mov [esp+0x10], edx
        c.edx = R32(c.eax + 0x8u);  // 0041EB06 mov edx, [eax+0x08]
        c.esp = c.esp + 0x4u;  // 0041EB09 add esp, 0x04
        c.eax = c.esp;  // 0041EB0C mov eax, esp
        W32(c.esp + 0x10u, c.ecx);  // 0041EB0E mov [esp+0x10], ecx
        W32(c.esp + 0x14u, c.edx);  // 0041EB12 mov [esp+0x14], edx
        W32(c.eax, c.esi);  // 0041EB16 mov [eax], esi
        CallAt(c, 0x0012BB80, 0x0041EB1D);  // 0041EB18 call 0x0012BB80
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 0041EB1D movss xmm0, dword ptr [esp+0x0C]
        Push(c, 0x40A00000u);  // 0041EB23 push 0x40A00000
        W32(c.eax, c.xmm[0].u[0]);  // 0041EB28 movss [eax], xmm0
        CallAt(c, R32(0x922230u), 0x0041EB32);  // 0041EB2C call [0x00922230]
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0041EB32 fstp st0
        c.esp = c.esp + 0x8u;  // 0041EB34 add esp, 0x08
    }
    Push(c, c.ecx);  // 0041EB37 push ecx
    c.eax = c.esp;  // 0041EB38 mov eax, esp
    W32(c.eax, c.esi);  // 0041EB3A mov [eax], esi
    CallAt(c, 0x0012BB80, 0x0041EB41);  // 0041EB3C call 0x0012BB80
    c.eax = R32(c.eax);  // 0041EB41 mov eax, [eax]
    LoadSS(c, 0, R32(0x83EF1Cu));  // 0041EB43 movss xmm0, dword ptr [0x0083EF1C]
    c.esp = c.esp + 0x4u;  // 0041EB4B add esp, 0x04
    W32(c.esp + 0x24u, c.eax);  // 0041EB4E mov [esp+0x24], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x24u)) {  // 0041EB57 jbe 0x0041EB60
        c.eax = 0x1u;  // 0041EB59 mov eax, 0x01
        goto loc_0041EB62;  // 0041EB5E jmp 0x0041EB62
    }
    c.eax = 0u;  // 0041EB60 xor eax, eax
loc_0041EB62:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0041EB62 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0041EB6D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0041EC20;  // 0041EB71 jnp 0x0041EC20
    c.ecx = R32(c.esp + 0x28u);  // 0041EB77 mov ecx, [esp+0x28]
    W32(c.esp + 0x24u, c.ecx);  // 0041EB7B mov [esp+0x24], ecx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0041EB7F movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECE8u));  // 0041EB85 mulss xmm0, [0x0083ECE8]
    Push(c, c.ecx);  // 0041EB8D push ecx
    c.eax = c.esp;  // 0041EB8E mov eax, esp
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0041EB90 movss [esp+0x28], xmm0
    W32(c.eax, c.esi);  // 0041EB96 mov [eax], esi
    CallAt(c, 0x0012BB80, 0x0041EB9D);  // 0041EB98 call 0x0012BB80
    c.eax = R32(c.eax);  // 0041EB9D mov eax, [eax]
    c.edx = R32(c.esp + 0x28u);  // 0041EB9F mov edx, [esp+0x28]
    W32(c.esp + 0x28u, c.edx);  // 0041EBA3 mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0041EBA7 movss xmm0, dword ptr [esp+0x28]
    W32(c.esp + 0x8u, c.eax);  // 0041EBAD mov [esp+0x08], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x8u));  // 0041EBB1 addss xmm0, [esp+0x08]
    c.eax = c.esp;  // 0041EBB7 mov eax, esp
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0041EBB9 movss [esp+0x28], xmm0
    W32(c.eax, c.esi);  // 0041EBBF mov [eax], esi
    CallAt(c, 0x0012BB80, 0x0041EBC6);  // 0041EBC1 call 0x0012BB80
    c.ecx = R32(c.esp + 0x28u);  // 0041EBC6 mov ecx, [esp+0x28]
    W32(c.eax, c.ecx);  // 0041EBCA mov [eax], ecx
    c.eax = c.esp;  // 0041EBCC mov eax, esp
    W32(c.eax, c.esi);  // 0041EBCE mov [eax], esi
    CallAt(c, 0x0012BB80, 0x0041EBD5);  // 0041EBD0 call 0x0012BB80
    c.edx = R32(c.eax);  // 0041EBD5 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0041EBD7 mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0041EBDB movss xmm0, dword ptr [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0041EBE1 add esp, 0x04
    if (c.xmm[0].f[0] > F(0x83EF1Cu)) {  // 0041EBEB jbe 0x0041EBF4
        c.eax = 0x1u;  // 0041EBED mov eax, 0x01
        goto loc_0041EBF6;  // 0041EBF2 jmp 0x0041EBF6
    }
    c.eax = 0u;  // 0041EBF4 xor eax, eax
loc_0041EBF6:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0041EBF6 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0041EC01 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0041EC20;  // 0041EC05 jnp 0x0041EC20
    Push(c, c.ecx);  // 0041EC07 push ecx
    c.eax = c.esp;  // 0041EC08 mov eax, esp
    W32(c.eax, c.esi);  // 0041EC0A mov [eax], esi
    CallAt(c, 0x0012BB80, 0x0041EC11);  // 0041EC0C call 0x0012BB80
    LoadSS(c, 0, R32(0x83EF1Cu));  // 0041EC11 movss xmm0, dword ptr [0x0083EF1C]
    c.esp = c.esp + 0x4u;  // 0041EC19 add esp, 0x04
    W32(c.eax, c.xmm[0].u[0]);  // 0041EC1C movss [eax], xmm0
loc_0041EC20:
    c.esi = Pop(c);  // 0041EC20 pop esi
    c.esp = c.esp + 0x1Cu;  // 0041EC21 add esp, 0x1C
    return Ret(c);  // 0041EC24 ret
}

// BroLvl_prologue_CallE30Setters (004217B0): the script interface's 0x922E30 to 0x922E58 called in a fixed order with constant float and integer arguments
void BroLvl_prologue_CallE30Setters(X86Context& c) {
    Push(c, 0xC2480000u);  // 004217B0 push 0xC2480000
    Push(c, 0x0u);  // 004217B5 push 0x00
    CallAt(c, R32(0x922E30u), 0x004217BD);  // 004217B7 call [0x00922E30]
    Push(c, 0x3F800000u);  // 004217BD push 0x3F800000
    Push(c, 0x3F000000u);  // 004217C2 push 0x3F000000
    Push(c, 0x0u);  // 004217C7 push 0x00
    CallAt(c, R32(0x922E34u), 0x004217CF);  // 004217C9 call [0x00922E34]
    Push(c, 0xBDCCCCCDu);  // 004217CF push 0xBDCCCCCD
    Push(c, 0x0u);  // 004217D4 push 0x00
    Push(c, 0x0u);  // 004217D6 push 0x00
    Push(c, 0x0u);  // 004217D8 push 0x00
    CallAt(c, R32(0x922E3Cu), 0x004217E0);  // 004217DA call [0x00922E3C]
    Push(c, 0x44480000u);  // 004217E0 push 0x44480000
    Push(c, 0x44480000u);  // 004217E5 push 0x44480000
    Push(c, 0x0u);  // 004217EA push 0x00
    Push(c, 0x0u);  // 004217EC push 0x00
    CallAt(c, R32(0x922E38u), 0x004217F4);  // 004217EE call [0x00922E38]
    Push(c, 0x0u);  // 004217F4 push 0x00
    Push(c, 0x0u);  // 004217F6 push 0x00
    Push(c, 0x1u);  // 004217F8 push 0x01
    Push(c, 0x0u);  // 004217FA push 0x00
    CallAt(c, R32(0x922E3Cu), 0x00421802);  // 004217FC call [0x00922E3C]
    c.esp = c.esp + 0x44u;  // 00421802 add esp, 0x44
    Push(c, 0x44480000u);  // 00421805 push 0x44480000
    Push(c, 0x44480000u);  // 0042180A push 0x44480000
    Push(c, 0x1u);  // 0042180F push 0x01
    Push(c, 0x0u);  // 00421811 push 0x00
    CallAt(c, R32(0x922E38u), 0x00421819);  // 00421813 call [0x00922E38]
    Push(c, 0xBDEB851Fu);  // 00421819 push 0xBDEB851F
    Push(c, 0x0u);  // 0042181E push 0x00
    Push(c, 0x2u);  // 00421820 push 0x02
    Push(c, 0x0u);  // 00421822 push 0x00
    CallAt(c, R32(0x922E3Cu), 0x0042182A);  // 00421824 call [0x00922E3C]
    Push(c, 0x44480000u);  // 0042182A push 0x44480000
    Push(c, 0x44480000u);  // 0042182F push 0x44480000
    Push(c, 0x2u);  // 00421834 push 0x02
    Push(c, 0x0u);  // 00421836 push 0x00
    CallAt(c, R32(0x922E38u), 0x0042183E);  // 00421838 call [0x00922E38]
    Push(c, 0xC52F0000u);  // 0042183E push 0xC52F0000
    Push(c, 0x0u);  // 00421843 push 0x00
    Push(c, 0x0u);  // 00421845 push 0x00
    Push(c, 0x0u);  // 00421847 push 0x00
    CallAt(c, R32(0x922E40u), 0x0042184F);  // 00421849 call [0x00922E40]
    c.esp = c.esp + 0x40u;  // 0042184F add esp, 0x40
    Push(c, 0x0u);  // 00421852 push 0x00
    Push(c, 0x0u);  // 00421854 push 0x00
    Push(c, 0x0u);  // 00421856 push 0x00
    CallAt(c, R32(0x922E44u), 0x0042185E);  // 00421858 call [0x00922E44]
    Push(c, 0x469C4200u);  // 0042185E push 0x469C4200
    Push(c, 0x0u);  // 00421863 push 0x00
    Push(c, 0x0u);  // 00421865 push 0x00
    CallAt(c, R32(0x922E48u), 0x0042186D);  // 00421867 call [0x00922E48]
    Push(c, 0x43E17FF7u);  // 0042186D push 0x43E17FF7
    Push(c, 0x0u);  // 00421872 push 0x00
    Push(c, 0x0u);  // 00421874 push 0x00
    CallAt(c, R32(0x922E4Cu), 0x0042187C);  // 00421876 call [0x00922E4C]
    Push(c, 0x40400000u);  // 0042187C push 0x40400000
    Push(c, 0x0u);  // 00421881 push 0x00
    Push(c, 0x0u);  // 00421883 push 0x00
    CallAt(c, R32(0x922E50u), 0x0042188B);  // 00421885 call [0x00922E50]
    Push(c, 0x0u);  // 0042188B push 0x00
    Push(c, 0x0u);  // 0042188D push 0x00
    Push(c, 0x0u);  // 0042188F push 0x00
    CallAt(c, R32(0x922E54u), 0x00421897);  // 00421891 call [0x00922E54]
    Push(c, 0x3DCCCCCDu);  // 00421897 push 0x3DCCCCCD
    Push(c, 0x0u);  // 0042189C push 0x00
    Push(c, 0x0u);  // 0042189E push 0x00
    CallAt(c, R32(0x922E58u), 0x004218A6);  // 004218A0 call [0x00922E58]
    c.esp = c.esp + 0x48u;  // 004218A6 add esp, 0x48
    Push(c, 0x43C80000u);  // 004218A9 push 0x43C80000
    Push(c, 0x45FA0000u);  // 004218AE push 0x45FA0000
    Push(c, 0x1u);  // 004218B3 push 0x01
    Push(c, 0x0u);  // 004218B5 push 0x00
    CallAt(c, R32(0x922E40u), 0x004218BD);  // 004218B7 call [0x00922E40]
    Push(c, 0x43880000u);  // 004218BD push 0x43880000
    Push(c, 0x1u);  // 004218C2 push 0x01
    Push(c, 0x0u);  // 004218C4 push 0x00
    CallAt(c, R32(0x922E44u), 0x004218CC);  // 004218C6 call [0x00922E44]
    Push(c, 0x471C4100u);  // 004218CC push 0x471C4100
    Push(c, 0x1u);  // 004218D1 push 0x01
    Push(c, 0x0u);  // 004218D3 push 0x00
    CallAt(c, R32(0x922E48u), 0x004218DB);  // 004218D5 call [0x00922E48]
    Push(c, 0x42D20000u);  // 004218DB push 0x42D20000
    Push(c, 0x1u);  // 004218E0 push 0x01
    Push(c, 0x0u);  // 004218E2 push 0x00
    CallAt(c, R32(0x922E4Cu), 0x004218EA);  // 004218E4 call [0x00922E4C]
    Push(c, 0x4003332Bu);  // 004218EA push 0x4003332B
    Push(c, 0x1u);  // 004218EF push 0x01
    Push(c, 0x0u);  // 004218F1 push 0x00
    CallAt(c, R32(0x922E50u), 0x004218F9);  // 004218F3 call [0x00922E50]
    c.esp = c.esp + 0x40u;  // 004218F9 add esp, 0x40
    Push(c, 0x0u);  // 004218FC push 0x00
    Push(c, 0x1u);  // 004218FE push 0x01
    Push(c, 0x0u);  // 00421900 push 0x00
    CallAt(c, R32(0x922E54u), 0x00421908);  // 00421902 call [0x00922E54]
    Push(c, 0x3E51EB85u);  // 00421908 push 0x3E51EB85
    Push(c, 0x1u);  // 0042190D push 0x01
    Push(c, 0x0u);  // 0042190F push 0x00
    CallAt(c, R32(0x922E58u), 0x00421917);  // 00421911 call [0x00922E58]
    Push(c, 0x0u);  // 00421917 push 0x00
    Push(c, 0x0u);  // 00421919 push 0x00
    Push(c, 0x2u);  // 0042191B push 0x02
    Push(c, 0x0u);  // 0042191D push 0x00
    CallAt(c, R32(0x922E40u), 0x00421925);  // 0042191F call [0x00922E40]
    Push(c, 0x0u);  // 00421925 push 0x00
    Push(c, 0x2u);  // 00421927 push 0x02
    Push(c, 0x0u);  // 00421929 push 0x00
    CallAt(c, R32(0x922E44u), 0x00421931);  // 0042192B call [0x00922E44]
    Push(c, 0x3F800000u);  // 00421931 push 0x3F800000
    Push(c, 0x2u);  // 00421936 push 0x02
    Push(c, 0x0u);  // 00421938 push 0x00
    CallAt(c, R32(0x922E48u), 0x00421940);  // 0042193A call [0x00922E48]
    c.esp = c.esp + 0x40u;  // 00421940 add esp, 0x40
    Push(c, 0x3F800000u);  // 00421943 push 0x3F800000
    Push(c, 0x2u);  // 00421948 push 0x02
    Push(c, 0x0u);  // 0042194A push 0x00
    CallAt(c, R32(0x922E4Cu), 0x00421952);  // 0042194C call [0x00922E4C]
    Push(c, 0x0u);  // 00421952 push 0x00
    Push(c, 0x2u);  // 00421954 push 0x02
    Push(c, 0x0u);  // 00421956 push 0x00
    CallAt(c, R32(0x922E50u), 0x0042195E);  // 00421958 call [0x00922E50]
    Push(c, 0x0u);  // 0042195E push 0x00
    Push(c, 0x2u);  // 00421960 push 0x02
    Push(c, 0x0u);  // 00421962 push 0x00
    CallAt(c, R32(0x922E54u), 0x0042196A);  // 00421964 call [0x00922E54]
    Push(c, 0x0u);  // 0042196A push 0x00
    Push(c, 0x2u);  // 0042196C push 0x02
    Push(c, 0x0u);  // 0042196E push 0x00
    CallAt(c, R32(0x922E58u), 0x00421976);  // 00421970 call [0x00922E58]
    Push(c, 0x0u);  // 00421976 push 0x00
    Push(c, 0x0u);  // 00421978 push 0x00
    Push(c, 0x3u);  // 0042197A push 0x03
    Push(c, 0x0u);  // 0042197C push 0x00
    CallAt(c, R32(0x922E40u), 0x00421984);  // 0042197E call [0x00922E40]
    c.esp = c.esp + 0x40u;  // 00421984 add esp, 0x40
    Push(c, 0x0u);  // 00421987 push 0x00
    Push(c, 0x3u);  // 00421989 push 0x03
    Push(c, 0x0u);  // 0042198B push 0x00
    CallAt(c, R32(0x922E44u), 0x00421993);  // 0042198D call [0x00922E44]
    Push(c, 0x3F800000u);  // 00421993 push 0x3F800000
    Push(c, 0x3u);  // 00421998 push 0x03
    Push(c, 0x0u);  // 0042199A push 0x00
    CallAt(c, R32(0x922E48u), 0x004219A2);  // 0042199C call [0x00922E48]
    Push(c, 0x3F800000u);  // 004219A2 push 0x3F800000
    Push(c, 0x3u);  // 004219A7 push 0x03
    Push(c, 0x0u);  // 004219A9 push 0x00
    CallAt(c, R32(0x922E4Cu), 0x004219B1);  // 004219AB call [0x00922E4C]
    Push(c, 0x0u);  // 004219B1 push 0x00
    Push(c, 0x3u);  // 004219B3 push 0x03
    Push(c, 0x0u);  // 004219B5 push 0x00
    CallAt(c, R32(0x922E50u), 0x004219BD);  // 004219B7 call [0x00922E50]
    Push(c, 0x0u);  // 004219BD push 0x00
    Push(c, 0x3u);  // 004219BF push 0x03
    Push(c, 0x0u);  // 004219C1 push 0x00
    CallAt(c, R32(0x922E54u), 0x004219C9);  // 004219C3 call [0x00922E54]
    Push(c, 0x0u);  // 004219C9 push 0x00
    Push(c, 0x3u);  // 004219CB push 0x03
    Push(c, 0x0u);  // 004219CD push 0x00
    CallAt(c, R32(0x922E58u), 0x004219D5);  // 004219CF call [0x00922E58]
    c.esp = c.esp + 0x48u;  // 004219D5 add esp, 0x48
    return Ret(c);  // 004219D8 ret
}

// BroLvl_prologue_KellyAllClearLines (00422250): (out, kind, ...) by kind (0xB807FA29 all clear, otherwise incoming grenade or the defaults at 0x922EC0) one of Kelly's SQD_KEL_ALC_* / SQD_KEL_ING_* lines picked at random and copied to out (ScriptString_FromText, ScriptString_Copy); man-down kinds go to BroLvl_prologue_RandomManDownMedicLine
void BroLvl_prologue_KellyAllClearLines(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00422250 push ecx
    c.ecx = R32(0x922EC0u);  // 00422251 mov ecx, [0x00922EC0]
    c.edx = R32(c.esp + 0x14u);  // 00422257 mov edx, [esp+0x14]
    Push(c, c.esi);  // 0042225D push esi
    c.esi = R32(c.esp + 0x14u);  // 0042225E mov esi, [esp+0x14]
    c.eax = c.ecx;  // 00422262 mov eax, ecx
    if (c.edx != c.ecx) c.eax = c.edx;  // 00422264 cmovnz eax, edx (flags of 0042225B cmp edx, ecx)
    ua = c.esi; ub = 0xB807FA29u;
    W32(c.esp + 0x4u, 0x0u);  // 0042226D mov dword ptr [esp+0x04], 0x00
    if (ua == ub) {  // 00422275 jnz 0x004222D4
        if (c.edx == c.ecx) {  // 00422279 jnz 0x00422286
            Push(c, 0x3u);  // 0042227B push 0x03
            CallAt(c, R32(0x92222Cu), 0x00422283);  // 0042227D call [0x0092222C]
            c.esp = c.esp + 0x4u;  // 00422283 add esp, 0x04
        }
        ua = c.eax; ub = 0x0u;
        c.eax = c.eax - 0x0u;  // 00422286 sub eax, 0x00
        if (ua != ub) {  // 00422289 jz 0x004222BF
            c.eax = c.eax - 1u;  // 0042228B dec eax
            if (c.eax != 0) {  // 0042228C jz 0x004222AA
                c.eax = c.eax - 1u;  // 0042228E dec eax
                if (c.eax != 0) goto loc_0042245C;  // 0042228F jnz 0x0042245C
                c.esi = R32(c.esp + 0xCu);  // 00422295 mov esi, [esp+0x0C]
                Push(c, 0x7F5764u);  // 00422299 push 0x7F5764
                c.ecx = c.esi;  // 0042229E mov ecx, esi
                CallAt(c, 0x0011EB50, 0x004222A5);  // 004222A0 call 0x0011EB50
                c.eax = c.esi;  // 004222A5 mov eax, esi
                c.esi = Pop(c);  // 004222A7 pop esi
                c.ecx = Pop(c);  // 004222A8 pop ecx
                return Ret(c);  // 004222A9 ret
            }
            c.esi = R32(c.esp + 0xCu);  // 004222AA mov esi, [esp+0x0C]
            Push(c, 0x7F5748u);  // 004222AE push 0x7F5748
            c.ecx = c.esi;  // 004222B3 mov ecx, esi
            CallAt(c, 0x0011EB50, 0x004222BA);  // 004222B5 call 0x0011EB50
            c.eax = c.esi;  // 004222BA mov eax, esi
            c.esi = Pop(c);  // 004222BC pop esi
            c.ecx = Pop(c);  // 004222BD pop ecx
            return Ret(c);  // 004222BE ret
        }
        c.esi = R32(c.esp + 0xCu);  // 004222BF mov esi, [esp+0x0C]
        Push(c, 0x7F572Cu);  // 004222C3 push 0x7F572C
        c.ecx = c.esi;  // 004222C8 mov ecx, esi
        CallAt(c, 0x0011EB50, 0x004222CF);  // 004222CA call 0x0011EB50
        c.eax = c.esi;  // 004222CF mov eax, esi
        c.esi = Pop(c);  // 004222D1 pop esi
        c.ecx = Pop(c);  // 004222D2 pop ecx
        return Ret(c);  // 004222D3 ret
    }
    if (c.esi == 0xCC2871D3u) {  // 004222DA jnz 0x004222F1
        c.esi = R32(c.esp + 0xCu);  // 004222DC mov esi, [esp+0x0C]
        Push(c, 0x7F5714u);  // 004222E0 push 0x7F5714
        c.ecx = c.esi;  // 004222E5 mov ecx, esi
        CallAt(c, 0x0011EB50, 0x004222EC);  // 004222E7 call 0x0011EB50
        c.eax = c.esi;  // 004222EC mov eax, esi
        c.esi = Pop(c);  // 004222EE pop esi
        c.ecx = Pop(c);  // 004222EF pop ecx
        return Ret(c);  // 004222F0 ret
    }
    if (c.esi == 0xA1CFBDBEu) {  // 004222F7 jnz 0x0042230E
        c.esi = R32(c.esp + 0xCu);  // 004222F9 mov esi, [esp+0x0C]
        Push(c, 0x7F56F8u);  // 004222FD push 0x7F56F8
        c.ecx = c.esi;  // 00422302 mov ecx, esi
        CallAt(c, 0x0011EB50, 0x00422309);  // 00422304 call 0x0011EB50
        c.eax = c.esi;  // 00422309 mov eax, esi
        c.esi = Pop(c);  // 0042230B pop esi
        c.ecx = Pop(c);  // 0042230C pop ecx
        return Ret(c);  // 0042230D ret
    }
    if (c.esi == 0x6079852u) {  // 00422314 jnz 0x0042232B
        c.esi = R32(c.esp + 0xCu);  // 00422316 mov esi, [esp+0x0C]
        Push(c, 0x7F56E0u);  // 0042231A push 0x7F56E0
        c.ecx = c.esi;  // 0042231F mov ecx, esi
        CallAt(c, 0x0011EB50, 0x00422326);  // 00422321 call 0x0011EB50
        c.eax = c.esi;  // 00422326 mov eax, esi
        c.esi = Pop(c);  // 00422328 pop esi
        c.ecx = Pop(c);  // 00422329 pop ecx
        return Ret(c);  // 0042232A ret
    }
    if (c.esi != 0x226688FCu) goto loc_004223D4;  // 00422331 jnz 0x004223D4
    if (c.edx == c.ecx) {  // 00422339 jnz 0x00422346
        Push(c, 0x6u);  // 0042233B push 0x06
        CallAt(c, R32(0x92222Cu), 0x00422343);  // 0042233D call [0x0092222C]
        c.esp = c.esp + 0x4u;  // 00422343 add esp, 0x04
    }
    if (c.eax > 0x5u) goto loc_0042245C;  // 00422349 jnbe 0x0042245C
    switch (R32(c.eax * 4 + 0x422474u)) {  // 0042234F jmp [eax*4+0x422474]
    case 0x422356u: goto loc_00422356;
    case 0x42236Bu: goto loc_0042236B;
    case 0x422380u: goto loc_00422380;
    case 0x422395u: goto loc_00422395;
    case 0x4223AAu: goto loc_004223AA;
    case 0x4223BFu: goto loc_004223BF;
    default: return Jump(c, R32(c.eax * 4 + 0x422474u));
    }
loc_00422356:
    c.esi = R32(c.esp + 0xCu);  // 00422356 mov esi, [esp+0x0C]
    Push(c, 0x7F56C4u);  // 0042235A push 0x7F56C4
    c.ecx = c.esi;  // 0042235F mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422366);  // 00422361 call 0x0011EB50
    c.eax = c.esi;  // 00422366 mov eax, esi
    c.esi = Pop(c);  // 00422368 pop esi
    c.ecx = Pop(c);  // 00422369 pop ecx
    return Ret(c);  // 0042236A ret
loc_0042236B:
    c.esi = R32(c.esp + 0xCu);  // 0042236B mov esi, [esp+0x0C]
    Push(c, 0x7F56ACu);  // 0042236F push 0x7F56AC
    c.ecx = c.esi;  // 00422374 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x0042237B);  // 00422376 call 0x0011EB50
    c.eax = c.esi;  // 0042237B mov eax, esi
    c.esi = Pop(c);  // 0042237D pop esi
    c.ecx = Pop(c);  // 0042237E pop ecx
    return Ret(c);  // 0042237F ret
loc_00422380:
    c.esi = R32(c.esp + 0xCu);  // 00422380 mov esi, [esp+0x0C]
    Push(c, 0x7F5690u);  // 00422384 push 0x7F5690
    c.ecx = c.esi;  // 00422389 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x00422390);  // 0042238B call 0x0011EB50
    c.eax = c.esi;  // 00422390 mov eax, esi
    c.esi = Pop(c);  // 00422392 pop esi
    c.ecx = Pop(c);  // 00422393 pop ecx
    return Ret(c);  // 00422394 ret
loc_00422395:
    c.esi = R32(c.esp + 0xCu);  // 00422395 mov esi, [esp+0x0C]
    Push(c, 0x7F5674u);  // 00422399 push 0x7F5674
    c.ecx = c.esi;  // 0042239E mov ecx, esi
    CallAt(c, 0x0011EB50, 0x004223A5);  // 004223A0 call 0x0011EB50
    c.eax = c.esi;  // 004223A5 mov eax, esi
    c.esi = Pop(c);  // 004223A7 pop esi
    c.ecx = Pop(c);  // 004223A8 pop ecx
    return Ret(c);  // 004223A9 ret
loc_004223AA:
    c.esi = R32(c.esp + 0xCu);  // 004223AA mov esi, [esp+0x0C]
    Push(c, 0x7F5658u);  // 004223AE push 0x7F5658
    c.ecx = c.esi;  // 004223B3 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x004223BA);  // 004223B5 call 0x0011EB50
    c.eax = c.esi;  // 004223BA mov eax, esi
    c.esi = Pop(c);  // 004223BC pop esi
    c.ecx = Pop(c);  // 004223BD pop ecx
    return Ret(c);  // 004223BE ret
loc_004223BF:
    c.esi = R32(c.esp + 0xCu);  // 004223BF mov esi, [esp+0x0C]
    Push(c, 0x7F563Cu);  // 004223C3 push 0x7F563C
    c.ecx = c.esi;  // 004223C8 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x004223CF);  // 004223CA call 0x0011EB50
    c.eax = c.esi;  // 004223CF mov eax, esi
    c.esi = Pop(c);  // 004223D1 pop esi
    c.ecx = Pop(c);  // 004223D2 pop ecx
    return Ret(c);  // 004223D3 ret
loc_004223D4:
    if (c.esi == 0xF90D48F4u) {  // 004223DA jnz 0x00422435
        if (c.edx == c.ecx) {  // 004223DE jnz 0x004223EB
            Push(c, 0x3u);  // 004223E0 push 0x03
            CallAt(c, R32(0x92222Cu), 0x004223E8);  // 004223E2 call [0x0092222C]
            c.esp = c.esp + 0x4u;  // 004223E8 add esp, 0x04
        }
        ua = c.eax; ub = 0x0u;
        c.eax = c.eax - 0x0u;  // 004223EB sub eax, 0x00
        if (ua != ub) {  // 004223EE jz 0x00422420
            c.eax = c.eax - 1u;  // 004223F0 dec eax
            if (c.eax != 0) {  // 004223F1 jz 0x0042240B
                c.eax = c.eax - 1u;  // 004223F3 dec eax
                if (c.eax != 0) goto loc_0042245C;  // 004223F4 jnz 0x0042245C
                c.esi = R32(c.esp + 0xCu);  // 004223F6 mov esi, [esp+0x0C]
                Push(c, 0x7F5620u);  // 004223FA push 0x7F5620
                c.ecx = c.esi;  // 004223FF mov ecx, esi
                CallAt(c, 0x0011EB50, 0x00422406);  // 00422401 call 0x0011EB50
                c.eax = c.esi;  // 00422406 mov eax, esi
                c.esi = Pop(c);  // 00422408 pop esi
                c.ecx = Pop(c);  // 00422409 pop ecx
                return Ret(c);  // 0042240A ret
            }
            c.esi = R32(c.esp + 0xCu);  // 0042240B mov esi, [esp+0x0C]
            Push(c, 0x7F5604u);  // 0042240F push 0x7F5604
            c.ecx = c.esi;  // 00422414 mov ecx, esi
            CallAt(c, 0x0011EB50, 0x0042241B);  // 00422416 call 0x0011EB50
            c.eax = c.esi;  // 0042241B mov eax, esi
            c.esi = Pop(c);  // 0042241D pop esi
            c.ecx = Pop(c);  // 0042241E pop ecx
            return Ret(c);  // 0042241F ret
        }
        c.esi = R32(c.esp + 0xCu);  // 00422420 mov esi, [esp+0x0C]
        Push(c, 0x7F55E8u);  // 00422424 push 0x7F55E8
        c.ecx = c.esi;  // 00422429 mov ecx, esi
        CallAt(c, 0x0011EB50, 0x00422430);  // 0042242B call 0x0011EB50
        c.eax = c.esi;  // 00422430 mov eax, esi
        c.esi = Pop(c);  // 00422432 pop esi
        c.ecx = Pop(c);  // 00422433 pop ecx
        return Ret(c);  // 00422434 ret
    }
    if (c.esi != 0x6E31D43u) goto loc_0042245C;  // 0042243B jnz 0x0042245C
    c.esi = R32(c.esp + 0xCu);  // 0042243D mov esi, [esp+0x0C]
    Push(c, c.ecx);  // 00422441 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00422442 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 00422446 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00422448 mov [esp+0x1C], esp
    Push(c, c.esi);  // 0042244C push esi
    W32(c.eax, c.ecx);  // 0042244D mov [eax], ecx
    CallAt(c, 0x0041AA00, 0x00422454);  // 0042244F call 0x0041AA00
    c.esp = c.esp + 0x8u;  // 00422454 add esp, 0x08
    c.eax = c.esi;  // 00422457 mov eax, esi
    c.esi = Pop(c);  // 00422459 pop esi
    c.ecx = Pop(c);  // 0042245A pop ecx
    return Ret(c);  // 0042245B ret
loc_0042245C:
    c.esi = R32(c.esp + 0xCu);  // 0042245C mov esi, [esp+0x0C]
    Push(c, 0x922E90u);  // 00422460 push 0x922E90
    c.ecx = c.esi;  // 00422465 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x0042246C);  // 00422467 call 0x0011D5E0
    c.eax = c.esi;  // 0042246C mov eax, esi
    c.esi = Pop(c);  // 0042246E pop esi
    c.ecx = Pop(c);  // 0042246F pop ecx
    return Ret(c);  // 00422470 ret
}

// BroLvl_prologue_AllenCallLines (00422490): (out, kind, ...) for kind 0xF90D48F4 one of Allen's PRO_ADDL04-06 "Sarge" lines picked at random, other kinds through BroLvl_prologue_RedshirtCallLines or BroLvl_prologue_RandomManDownMedicLine; the result copied to out
void BroLvl_prologue_AllenCallLines(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00422490 push ecx
    c.edx = R32(0x922EC0u);  // 00422491 mov edx, [0x00922EC0]
    c.ecx = R32(c.esp + 0x14u);  // 00422497 mov ecx, [esp+0x14]
    Push(c, c.esi);  // 0042249D push esi
    c.esi = R32(c.esp + 0x14u);  // 0042249E mov esi, [esp+0x14]
    c.eax = c.edx;  // 004224A2 mov eax, edx
    if (c.ecx != c.edx) c.eax = c.ecx;  // 004224A4 cmovnz eax, ecx (flags of 0042249B cmp ecx, edx)
    ua = c.esi; ub = 0xF90D48F4u;
    W32(c.esp + 0x4u, 0x0u);  // 004224AD mov dword ptr [esp+0x04], 0x00
    if (ua == ub) {  // 004224B5 jnz 0x00422514
        if (c.ecx == c.edx) {  // 004224B9 jnz 0x004224C6
            Push(c, 0x3u);  // 004224BB push 0x03
            CallAt(c, R32(0x92222Cu), 0x004224C3);  // 004224BD call [0x0092222C]
            c.esp = c.esp + 0x4u;  // 004224C3 add esp, 0x04
        }
        ua = c.eax; ub = 0x0u;
        c.eax = c.eax - 0x0u;  // 004224C6 sub eax, 0x00
        if (ua != ub) {  // 004224C9 jz 0x004224FF
            c.eax = c.eax - 1u;  // 004224CB dec eax
            if (c.eax != 0) {  // 004224CC jz 0x004224EA
                c.eax = c.eax - 1u;  // 004224CE dec eax
                if (c.eax != 0) goto loc_00422564;  // 004224CF jnz 0x00422564
                c.esi = R32(c.esp + 0xCu);  // 004224D5 mov esi, [esp+0x0C]
                Push(c, 0x7F57B8u);  // 004224D9 push 0x7F57B8
                c.ecx = c.esi;  // 004224DE mov ecx, esi
                CallAt(c, 0x0011EB50, 0x004224E5);  // 004224E0 call 0x0011EB50
                c.eax = c.esi;  // 004224E5 mov eax, esi
                c.esi = Pop(c);  // 004224E7 pop esi
                c.ecx = Pop(c);  // 004224E8 pop ecx
                return Ret(c);  // 004224E9 ret
            }
            c.esi = R32(c.esp + 0xCu);  // 004224EA mov esi, [esp+0x0C]
            Push(c, 0x7F579Cu);  // 004224EE push 0x7F579C
            c.ecx = c.esi;  // 004224F3 mov ecx, esi
            CallAt(c, 0x0011EB50, 0x004224FA);  // 004224F5 call 0x0011EB50
            c.eax = c.esi;  // 004224FA mov eax, esi
            c.esi = Pop(c);  // 004224FC pop esi
            c.ecx = Pop(c);  // 004224FD pop ecx
            return Ret(c);  // 004224FE ret
        }
        c.esi = R32(c.esp + 0xCu);  // 004224FF mov esi, [esp+0x0C]
        Push(c, 0x7F5780u);  // 00422503 push 0x7F5780
        c.ecx = c.esi;  // 00422508 mov ecx, esi
        CallAt(c, 0x0011EB50, 0x0042250F);  // 0042250A call 0x0011EB50
        c.eax = c.esi;  // 0042250F mov eax, esi
        c.esi = Pop(c);  // 00422511 pop esi
        c.ecx = Pop(c);  // 00422512 pop ecx
        return Ret(c);  // 00422513 ret
    }
    if (c.esi == 0x226688FCu) {  // 0042251A jnz 0x0042253D
        Push(c, c.ecx);  // 0042251C push ecx
        Push(c, c.esi);  // 0042251D push esi
        c.esi = R32(c.esp + 0x14u);  // 0042251E mov esi, [esp+0x14]
        Push(c, c.ecx);  // 00422522 push ecx
        c.ecx = R32(c.esp + 0x1Cu);  // 00422523 mov ecx, [esp+0x1C]
        c.eax = c.esp;  // 00422527 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00422529 mov [esp+0x24], esp
        Push(c, c.esi);  // 0042252D push esi
        W32(c.eax, c.ecx);  // 0042252E mov [eax], ecx
        CallAt(c, 0x00421CE0, 0x00422535);  // 00422530 call 0x00421CE0
        c.esp = c.esp + 0x10u;  // 00422535 add esp, 0x10
        c.eax = c.esi;  // 00422538 mov eax, esi
        c.esi = Pop(c);  // 0042253A pop esi
        c.ecx = Pop(c);  // 0042253B pop ecx
        return Ret(c);  // 0042253C ret
    }
    if (c.esi != 0x6E31D43u) goto loc_00422564;  // 00422543 jnz 0x00422564
    c.edx = R32(c.esp + 0x10u);  // 00422545 mov edx, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 00422549 mov esi, [esp+0x0C]
    Push(c, c.ecx);  // 0042254D push ecx
    c.eax = c.esp;  // 0042254E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00422550 mov [esp+0x1C], esp
    Push(c, c.esi);  // 00422554 push esi
    W32(c.eax, c.edx);  // 00422555 mov [eax], edx
    CallAt(c, 0x0041AA00, 0x0042255C);  // 00422557 call 0x0041AA00
    c.esp = c.esp + 0x8u;  // 0042255C add esp, 0x08
    c.eax = c.esi;  // 0042255F mov eax, esi
    c.esi = Pop(c);  // 00422561 pop esi
    c.ecx = Pop(c);  // 00422562 pop ecx
    return Ret(c);  // 00422563 ret
loc_00422564:
    c.esi = R32(c.esp + 0xCu);  // 00422564 mov esi, [esp+0x0C]
    Push(c, 0x922E90u);  // 00422568 push 0x922E90
    c.ecx = c.esi;  // 0042256D mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x00422574);  // 0042256F call 0x0011D5E0
    c.eax = c.esi;  // 00422574 mov eax, esi
    c.esi = Pop(c);  // 00422576 pop esi
    c.ecx = Pop(c);  // 00422577 pop ecx
    return Ret(c);  // 00422578 ret
}

// BroLvl_prologue_LaunchTowards (00425510): (ent, from, to, time) a launch velocity from the two points, the time and the g_gravity dvar (0x9222DC, 0x922268) computed and a thread 0x41A260 on the level entity started with it (0x45B670); the velocity copied out
void BroLvl_prologue_LaunchTowards(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x14u;  // 00425510 sub esp, 0x14
    Push(c, c.esi);  // 00425513 push esi
    Push(c, 0x83365Cu);  // 00425514 push 0x83365C
    CallAt(c, R32(0x9222DCu), 0x0042551F);  // 00425519 call [0x009222DC]
    c.esi = c.eax;  // 0042551F mov esi, eax
    c.eax = c.esp + 0x34u;  // 00425521 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00425525 push eax
    c.ecx = c.esp + 0x2Cu;  // 00425526 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0042552A push ecx
    c.esi = 0u - c.esi;  // 0042552B neg esi
    CallAt(c, R32(0x922268u), 0x00425533);  // 0042552D call [0x00922268]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00425533 fstp st0
    c.eax = R32(c.esp + 0x48u);  // 00425535 mov eax, [esp+0x48]
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 00425539 movss xmm1, dword ptr [esp+0x44]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x38u);  // 0042553F subss xmm1, [esp+0x38]
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 00425545 movss xmm2, dword ptr [esp+0x40]
    LoadSS(c, 3, R32(c.esp + 0x3Cu));  // 0042554B movss xmm3, dword ptr [esp+0x3C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x34u);  // 00425551 subss xmm2, [esp+0x34]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esp + 0x30u);  // 00425557 subss xmm3, [esp+0x30]
    W32(c.esp + 0x10u, c.eax);  // 0042555D mov [esp+0x10], eax
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00425561 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 00425567 mov [esp+0x14], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0042556B mulss xmm0, [esp+0x14]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00425571 movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 00425577 mov edx, [esp+0x14]
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 0042557B cvtsi2ss xmm0, esi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 0042557F mulss xmm0, [0x0083EB24]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00425587 movss [esp+0x10], xmm0
    c.eax = R32(c.esp + 0x10u);  // 0042558D mov eax, [esp+0x10]
    LoadSS(c, 0, R32(0x83EB20u));  // 00425591 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x48u);  // 00425599 divss xmm0, [esp+0x48]
    W32(c.esp + 0x14u, c.edx);  // 0042559F mov [esp+0x14], edx
    LoadSS(c, 4, R32(c.esp + 0x14u));  // 004255A3 movss xmm4, dword ptr [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 004255A9 mov [esp+0x10], eax
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x10u));  // 004255AD mulss xmm4, [esp+0x10]
    c.eax = R32(0x921CBCu);  // 004255B3 mov eax, [0x00921CBC]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 004255B8 subss xmm1, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 004255BC mulss xmm1, xmm0
    c.xmm[4] = c.xmm[0];  // 004255C0 movaps xmm4, xmm0
    c.esp = c.esp + 0xCu;  // 004255C3 add esp, 0x0C
    ua = c.eax;
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 004255C8 mulss xmm4, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 004255CC mulss xmm0, xmm3
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 004255D0 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[4].u[0]);  // 004255D6 movss [esp+0x10], xmm4
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 004255DC movss [esp+0x14], xmm1
    if (ua != 0) {  // 004255E2 jz 0x004255E9
        c.ecx = c.eax + 0x4u;  // 004255E4 lea ecx, [eax+0x04]
        goto loc_004255EB;  // 004255E7 jmp 0x004255EB
    }
    c.ecx = 0u;  // 004255E9 xor ecx, ecx
loc_004255EB:
    c.edx = c.esp + 0x3Cu;  // 004255EB lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004255EF push edx
    c.eax = c.esp + 0x10u;  // 004255F0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004255F4 push eax
    c.edx = c.esp + 0x2Cu;  // 004255F5 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004255F9 push edx
    Push(c, c.ecx);  // 004255FA push ecx
    c.ecx = R32(c.ecx);  // 004255FB mov ecx, [ecx]
    c.eax = c.esp;  // 004255FD mov eax, esp
    Push(c, 0x41A260u);  // 004255FF push 0x41A260
    Push(c, 0x0u);  // 00425604 push 0x00
    Push(c, 0x0u);  // 00425606 push 0x00
    Push(c, 0x0u);  // 00425608 push 0x00
    Push(c, 0x0u);  // 0042560A push 0x00
    W32(c.eax, c.ecx);  // 0042560C mov [eax], ecx
    CallAt(c, 0x0045B670, 0x00425613);  // 0042560E call 0x0045B670
    c.eax = R32(c.esp + 0x40u);  // 00425613 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x30u);  // 00425617 mov ecx, [esp+0x30]
    c.edx = c.eax;  // 0042561B mov edx, eax
    W32(c.edx, c.ecx);  // 0042561D mov [edx], ecx
    c.ecx = R32(c.esp + 0x34u);  // 0042561F mov ecx, [esp+0x34]
    W32(c.edx + 0x4u, c.ecx);  // 00425623 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x38u);  // 00425626 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x24u;  // 0042562A add esp, 0x24
    W32(c.edx + 0x8u, c.ecx);  // 0042562D mov [edx+0x08], ecx
    c.esi = Pop(c);  // 00425630 pop esi
    c.esp = c.esp + 0x14u;  // 00425631 add esp, 0x14
    return Ret(c);  // 00425634 ret
}

// BroLvl_prologue_Event3BloomfieldHoldUp (004273D0): Bloomfield's "hold up" line in event 3: the entity event3_bloomfield_spot1 found by targetname (0x9221CC, the level entity when not found) and the line PRO_E03L04_BLO_HoldUpHold set up on it, in an SEH frame
void BroLvl_prologue_Event3BloomfieldHoldUp(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 004273D0 push 0xFFFFFFFF
    Push(c, 0x33B8B4u);  // 004273D2 push 0x33B8B4
    c.eax = R32(c.fs_base);  // 004273D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004273DD push eax
    W32(c.fs_base, c.esp);  // 004273DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 004273E5 sub esp, 0x58
    Push(c, c.ebx);  // 004273E8 push ebx
    c.ebx = 0u;  // 004273E9 xor ebx, ebx
    Push(c, c.esi);  // 004273EB push esi
    W32(c.esp + 0x10u, c.ebx);  // 004273EC mov [esp+0x10], ebx
    Push(c, c.ebx);  // 004273F0 push ebx
    c.ecx = c.esp + 0x54u;  // 004273F1 lea ecx, [esp+0x54]
    W32(c.esp + 0x48u, c.ebx);  // 004273F5 mov [esp+0x48], ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 004273F9 mov [esp+0x4C], ebx
    W32(c.esp + 0x50u, c.ebx);  // 004273FD mov [esp+0x50], ebx
    CallAt(c, 0x0011D5D0, 0x00427406);  // 00427401 call 0x0011D5D0
    LoadSS(c, 0, R32(0x922EB8u));  // 00427406 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0042740E movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00427414 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0042741A movss [esp+0x5C], xmm0
    c.eax = R32(0x921CBCu);  // 00427420 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x848u);  // 00427425 mov ecx, [eax+0x848]
    W32(c.esp + 0x44u, c.ecx);  // 0042742B mov [esp+0x44], ecx
    Push(c, 0x82DDA8u);  // 0042742F push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00427434 lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, 0x1u);  // 00427438 mov dword ptr [esp+0x6C], 0x01
    CallAt(c, 0x0011EB50, 0x00427445);  // 00427440 call 0x0011EB50
    Push(c, 0x7F5ED0u);  // 00427445 push 0x7F5ED0
    c.ecx = c.esp + 0xCu;  // 0042744A lea ecx, [esp+0x0C]
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 0042744E mov byte ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011EB50, 0x00427458);  // 00427453 call 0x0011EB50
    Push(c, c.ebx);  // 00427458 push ebx
    Push(c, c.ebx);  // 00427459 push ebx
    c.edx = c.esp + 0x14u;  // 0042745A lea edx, [esp+0x14]
    Push(c, c.edx);  // 0042745E push edx
    c.eax = c.esp + 0x14u;  // 0042745F lea eax, [esp+0x14]
    Push(c, c.eax);  // 00427463 push eax
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 00427464 mov byte ptr [esp+0x78], 0x03
    CallAt(c, R32(0x9221CCu), 0x0042746F);  // 00427469 call [0x009221CC]
    c.esi = c.eax;  // 0042746F mov esi, eax
    c.esp = c.esp + 0x10u;  // 00427471 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00427477 lea ecx, [esp+0x08]
    if (c.esi == 0xFFFFFFFFu) c.esi = c.ebx;  // 0042747B cmovz esi, ebx (flags of 00427474 cmp esi, 0xFFFFFFFF)
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 0042747E mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011D640, 0x00427488);  // 00427483 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00427488 lea ecx, [esp+0x0C]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 0042748C mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x00427496);  // 00427491 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 00427496 lea ecx, [esp+0x2C]
    Push(c, c.esi);  // 0042749A push esi
    Push(c, c.ecx);  // 0042749B push ecx
    CallAt(c, R32(0x922AB8u), 0x004274A2);  // 0042749C call [0x00922AB8]
    c.edx = R32(c.eax);  // 004274A2 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 004274A4 mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004274A8 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 004274AB mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 004274AF mov edx, [eax+0x08]
    c.eax = R32(0x921CBCu);  // 004274B2 mov eax, [0x00921CBC]
    W32(c.esp + 0x24u, c.edx);  // 004274B7 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x848u);  // 004274BB mov ecx, [eax+0x848]
    Push(c, c.ecx);  // 004274C1 push ecx
    c.edx = c.esp + 0x44u;  // 004274C2 lea edx, [esp+0x44]
    Push(c, c.edx);  // 004274C6 push edx
    CallAt(c, R32(0x922B20u), 0x004274CD);  // 004274C7 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004274CD mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 004274CF mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 004274D3 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 004274D6 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 004274DA mov eax, [eax+0x08]
    c.ecx = c.esp + 0x24u;  // 004274DD lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004274E1 push ecx
    c.edx = c.esp + 0x34u;  // 004274E2 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004274E6 push edx
    W32(c.esp + 0x40u, c.eax);  // 004274E7 mov [esp+0x40], eax
    CallAt(c, R32(0x92226Cu), 0x004274F1);  // 004274EB call [0x0092226C]
    x87_push(c, double(F(0x83EF28u)));  // 004274F1 fld [0x0083EF28]
    c.esp = c.esp + 0x18u;  // 004274F7 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004274FA fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004274FC fstp st0
    if (!(da > db)) goto loc_00427531;  // 004274FE jbe 0x00427531
    c.eax = R32(0x921CBCu);  // 00427500 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x848u);  // 00427505 mov ecx, [eax+0x848]
    Push(c, c.ecx);  // 0042750B push ecx
    CallAt(c, R32(0x922DC0u), 0x00427512);  // 0042750C call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 00427512 add esp, 0x04
    if (c.eax == 0x70B89A4u) {  // 0042751A jnz 0x00427528
        c.edx = R32(0x8C5A58u);  // 0042751C mov edx, [0x008C5A58]
        W32(c.esp + 0x48u, c.edx);  // 00427522 mov [esp+0x48], edx
        goto loc_00427531;  // 00427526 jmp 0x00427531
    }
    c.eax = R32(0x8C58C0u);  // 00427528 mov eax, [0x008C58C0]
    W32(c.esp + 0x48u, c.eax);  // 0042752D mov [esp+0x48], eax
loc_00427531:
    c.ecx = R32(0x8C5AACu);  // 00427531 mov ecx, [0x008C5AAC]
    W32(c.esp + 0x4Cu, c.ecx);  // 00427537 mov [esp+0x4C], ecx
    Push(c, 0x7F5EB4u);  // 0042753B push 0x7F5EB4
    c.ecx = c.esp + 0x54u;  // 00427540 lea ecx, [esp+0x54]
    CallAt(c, 0x0011DD20, 0x00427549);  // 00427544 call 0x0011DD20
    c.xmm[0] = X86Xmm{};  // 00427549 xorps xmm0, xmm0
    c.esi = R32(c.esp + 0x70u);  // 0042754C mov esi, [esp+0x70]
    LoadSS(c, 1, R32(0x83EB60u));  // 00427550 movss xmm1, dword ptr [0x0083EB60]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00427558 movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 0042755E mov edx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00427562 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 00427568 mov ecx, [esp+0x1C]
    W32(c.esp + 0x54u, c.edx);  // 0042756C mov [esp+0x54], edx
    c.edx = R32(c.esp + 0x44u);  // 00427570 mov edx, [esp+0x44]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00427574 movss [esp+0x18], xmm1
    c.eax = R32(c.esp + 0x18u);  // 0042757A mov eax, [esp+0x18]
    W32(c.esp + 0x5Cu, c.ecx);  // 0042757E mov [esp+0x5C], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 00427582 mov ecx, [esp+0x4C]
    W32(c.esi, c.edx);  // 00427586 mov [esi], edx
    W32(c.esp + 0x58u, c.eax);  // 00427588 mov [esp+0x58], eax
    c.eax = R32(c.esp + 0x48u);  // 0042758C mov eax, [esp+0x48]
    c.edx = c.esp + 0x50u;  // 00427590 lea edx, [esp+0x50]
    W32(c.esi + 0x8u, c.ecx);  // 00427594 mov [esi+0x08], ecx
    Push(c, c.edx);  // 00427597 push edx
    c.ecx = c.esi + 0xCu;  // 00427598 lea ecx, [esi+0x0C]
    W32(c.esi + 0x4u, c.eax);  // 0042759B mov [esi+0x04], eax
    CallAt(c, 0x0011D5E0, 0x004275A3);  // 0042759E call 0x0011D5E0
    c.ecx = R32(c.esp + 0x54u);  // 004275A3 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 004275A7 mov edx, [esp+0x58]
    c.eax = c.esi + 0x10u;  // 004275AB lea eax, [esi+0x10]
    W32(c.eax, c.ecx);  // 004275AE mov [eax], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 004275B0 mov ecx, [esp+0x5C]
    W32(c.eax + 0x4u, c.edx);  // 004275B4 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 004275B7 mov [eax+0x08], ecx
    c.ecx = c.esp + 0x50u;  // 004275BA lea ecx, [esp+0x50]
    W32(c.esp + 0x10u, 0x1u);  // 004275BE mov dword ptr [esp+0x10], 0x01
    W8(c.esp + 0x68u, uint8_t((c.ebx & 0xFF)));  // 004275C6 mov byte ptr [esp+0x68], bl
    CallAt(c, 0x0011D640, 0x004275CF);  // 004275CA call 0x0011D640
    c.ecx = R32(c.esp + 0x60u);  // 004275CF mov ecx, [esp+0x60]
    c.eax = c.esi;  // 004275D3 mov eax, esi
    c.esi = Pop(c);  // 004275D5 pop esi
    c.ebx = Pop(c);  // 004275D6 pop ebx
    W32(c.fs_base, c.ecx);  // 004275D7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x64u;  // 004275DE add esp, 0x64
    return Ret(c);  // 004275E1 ret
}

// BroLvl_prologue_SpawnEvent1AI (00429C20): event 1's AI: the spots targetnamed event1_ai_spot gathered, the event1_ai spawners read, each spawned (0x922220, 0x922210) and a thread started for each (0x922928, 0x92216C); the arrays freed
void BroLvl_prologue_SpawnEvent1AI(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00429C20 push 0xFFFFFFFF
    Push(c, 0x33BAE2u);  // 00429C22 push 0x33BAE2
    c.eax = R32(c.fs_base);  // 00429C27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00429C2D push eax
    W32(c.fs_base, c.esp);  // 00429C2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00429C35 sub esp, 0x20
    Push(c, c.ebx);  // 00429C38 push ebx
    Push(c, c.ebp);  // 00429C39 push ebp
    c.ebp = 0u;  // 00429C3A xor ebp, ebp
    Push(c, c.esi);  // 00429C3C push esi
    Push(c, c.edi);  // 00429C3D push edi
    W32(c.esp + 0x24u, c.ebp);  // 00429C3E mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 00429C42 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00429C46 mov [esp+0x2C], ebp
    Push(c, 0x82DDA8u);  // 00429C4A push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00429C4F lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.ebp);  // 00429C53 mov [esp+0x3C], ebp
    CallAt(c, 0x0011EB50, 0x00429C5C);  // 00429C57 call 0x0011EB50
    Push(c, 0x7F607Cu);  // 00429C5C push 0x7F607C
    c.ecx = c.esp + 0x14u;  // 00429C61 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00429C65 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011EB50, 0x00429C6F);  // 00429C6A call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 00429C6F lea eax, [esp+0x24]
    Push(c, c.eax);  // 00429C73 push eax
    c.ecx = c.esp + 0x18u;  // 00429C74 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00429C78 push ecx
    c.edx = c.esp + 0x18u;  // 00429C79 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00429C7D push edx
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 00429C7E mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011F1B0, 0x00429C88);  // 00429C83 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 00429C88 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00429C8B lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00429C8F mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x00429C99);  // 00429C94 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00429C99 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00429C9D mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00429CA7);  // 00429CA2 call 0x0011D640
    W32(c.esp + 0x18u, c.ebp);  // 00429CA7 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 00429CAB mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 00429CAF mov [esp+0x20], ebp
    SetLow8(c.ebx, 0x3u);  // 00429CB3 mov bl, 0x03
    Push(c, 0x7F6070u);  // 00429CB5 push 0x7F6070
    c.ecx = c.esp + 0x18u;  // 00429CBA lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00429CBE mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x00429CC7);  // 00429CC2 call 0x0011EB50
    Push(c, c.ebp);  // 00429CC7 push ebp
    c.ecx = c.esp + 0x1Cu;  // 00429CC8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00429CCC push ecx
    c.eax = 0x2D36ED4Eu;  // 00429CCD mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00429CD2 push eax
    c.edx = c.esp + 0x20u;  // 00429CD3 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00429CD7 push edx
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 00429CD8 mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011F5D0, 0x00429CE2);  // 00429CDD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00429CE2 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00429CE5 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00429CE9 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00429CF2);  // 00429CED call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00429CF2 mov ecx, [esp+0x20]
    c.eax = 0u;  // 00429CF6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00429CFA setnle al
    if (c.eax == c.ebp) goto loc_00429E24;  // 00429CFF jz 0x00429E24
    c.edi = 0u;  // 00429D05 xor edi, edi
    c.esi = 0x1u;  // 00429D07 mov esi, 0x01
    c.esp = c.esp;  // 00429D0C lea esp, [esp]
loc_00429D10:
    c.ebx = c.esi - 0x1u;  // 00429D10 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00429D15 jnb 0x00429D1F
        c.eax = R32(c.esp + 0x18u);  // 00429D17 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 00429D1B add eax, edi
        goto loc_00429D34;  // 00429D1D jmp 0x00429D34
    }
    c.ecx = c.esi + 0x3u;  // 00429D1F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00429D22 push ecx
    Push(c, c.esi);  // 00429D23 push esi
    c.ecx = c.esp + 0x20u;  // 00429D24 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00429D2D);  // 00429D28 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00429D2D mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00429D31 lea eax, [edi+edx*1]
loc_00429D34:
    c.eax = R32(c.eax);  // 00429D34 mov eax, [eax]
    Push(c, c.eax);  // 00429D36 push eax
    CallAt(c, R32(0x922220u), 0x00429D3D);  // 00429D37 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 00429D3D add esp, 0x04
    if (c.eax == 0) goto loc_00429E0A;  // 00429D42 jz 0x00429E0A
    if (c.ebx < R32(c.esp + 0x20u)) {  // 00429D4C jnb 0x00429D56
        c.eax = R32(c.esp + 0x18u);  // 00429D4E mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 00429D52 add eax, edi
        goto loc_00429D6B;  // 00429D54 jmp 0x00429D6B
    }
    c.ecx = c.esi + 0x3u;  // 00429D56 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00429D59 push ecx
    Push(c, c.esi);  // 00429D5A push esi
    c.ecx = c.esp + 0x20u;  // 00429D5B lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00429D64);  // 00429D5F call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00429D64 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00429D68 lea eax, [edi+edx*1]
loc_00429D6B:
    c.eax = R32(c.eax);  // 00429D6B mov eax, [eax]
    Push(c, c.eax);  // 00429D6D push eax
    CallAt(c, R32(0x922210u), 0x00429D74);  // 00429D6E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00429D74 add esp, 0x04
    if (c.eax == 0) goto loc_00429E0A;  // 00429D79 jz 0x00429E0A
    if (c.ebx < R32(c.esp + 0x2Cu)) {  // 00429D83 jnb 0x00429D8E
        c.eax = R32(c.esp + 0x24u);  // 00429D85 mov eax, [esp+0x24]
        c.ebx = c.edi + c.eax * 1;  // 00429D89 lea ebx, [edi+eax*1]
        goto loc_00429DA3;  // 00429D8C jmp 0x00429DA3
    }
    c.ecx = c.esi + 0x3u;  // 00429D8E lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00429D91 push ecx
    Push(c, c.esi);  // 00429D92 push esi
    c.ecx = c.esp + 0x2Cu;  // 00429D93 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045D480, 0x00429D9C);  // 00429D97 call 0x0045D480
    c.edx = R32(c.esp + 0x24u);  // 00429D9C mov edx, [esp+0x24]
    c.ebx = c.edi + c.edx * 1;  // 00429DA0 lea ebx, [edi+edx*1]
loc_00429DA3:
    c.ecx = R32(c.esp + 0x20u);  // 00429DA3 mov ecx, [esp+0x20]
    c.eax = c.esi - 0x1u;  // 00429DA7 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00429DAC jnb 0x00429DB6
        c.eax = R32(c.esp + 0x18u);  // 00429DAE mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 00429DB2 add eax, edi
        goto loc_00429DCB;  // 00429DB4 jmp 0x00429DCB
    }
    c.ecx = c.esi + 0x3u;  // 00429DB6 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00429DB9 push ecx
    Push(c, c.esi);  // 00429DBA push esi
    c.ecx = c.esp + 0x20u;  // 00429DBB lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00429DC4);  // 00429DBF call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00429DC4 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00429DC8 lea eax, [edi+edx*1]
loc_00429DCB:
    c.ebp = R32(c.eax);  // 00429DCB mov ebp, [eax]
    Push(c, 0x10u);  // 00429DCD push 0x10
    CallAt(c, R32(0x922928u), 0x00429DD5);  // 00429DCF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00429DD5 add esp, 0x04
    if (c.eax != 0) {  // 00429DDA jz 0x00429DF3
        W32(c.eax, 0x7F4AACu);  // 00429DDC mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x41CF80u);  // 00429DE2 mov dword ptr [eax+0x04], 0x41CF80
        W32(c.eax + 0x8u, c.ebp);  // 00429DE9 mov [eax+0x08], ebp
        c.ecx = R32(c.ebx);  // 00429DEC mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 00429DEE mov [eax+0x0C], ecx
        goto loc_00429DF5;  // 00429DF1 jmp 0x00429DF5
    }
    c.eax = 0u;  // 00429DF3 xor eax, eax
loc_00429DF5:
    Push(c, 0x0u);  // 00429DF5 push 0x00
    Push(c, c.eax);  // 00429DF7 push eax
    Push(c, c.ebp);  // 00429DF8 push ebp
    Push(c, 0x0u);  // 00429DF9 push 0x00
    Push(c, 0x0u);  // 00429DFB push 0x00
    Push(c, 0x0u);  // 00429DFD push 0x00
    CallAt(c, R32(0x92216Cu), 0x00429E05);  // 00429DFF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00429E05 add esp, 0x18
    c.ebp = 0u;  // 00429E08 xor ebp, ebp
loc_00429E0A:
    c.ecx = R32(c.esp + 0x20u);  // 00429E0A mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 00429E0E inc esi
    c.eax = 0u;  // 00429E0F xor eax, eax
    c.edi = c.edi + 0x4u;  // 00429E11 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00429E14 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00429E19 setl al
    if (c.eax != c.ebp) goto loc_00429D10;  // 00429E1E jnz 0x00429D10
loc_00429E24:
    c.eax = R32(c.esp + 0x18u);  // 00429E24 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00429E2A mov byte ptr [esp+0x38], 0x00
    if (ua != ub) {  // 00429E2F jz 0x00429E3A
        Push(c, c.eax);  // 00429E31 push eax
        CallAt(c, 0x002F5E10, 0x00429E37);  // 00429E32 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00429E37 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 00429E3A mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00429E40 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 00429E48 jz 0x00429E53
        Push(c, c.eax);  // 00429E4A push eax
        CallAt(c, 0x002F5E10, 0x00429E50);  // 00429E4B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00429E50 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 00429E53 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00429E57 pop edi
    c.esi = Pop(c);  // 00429E58 pop esi
    c.ebp = Pop(c);  // 00429E59 pop ebp
    W32(c.fs_base, c.ecx);  // 00429E5A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00429E61 pop ebx
    c.esp = c.esp + 0x2Cu;  // 00429E62 add esp, 0x2C
    return Ret(c);  // 00429E65 ret
}

// BroLvl_prologue_CeilingDust_DeleteLoop (0042C19D): the tail of BroLvl_prologue_CeilingDust: each entity of its array deleted (0x922540) and the arrays freed (Scr_Free)
void BroLvl_prologue_CeilingDust_DeleteLoop(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx;  // 0042C19D lea ecx, [ecx]
loc_0042C1A0:
    if (c.esi < R32(c.esp + 0x28u)) {  // 0042C1A4 jnb 0x0042C1AB
        c.eax = c.edi + c.esi * 4;  // 0042C1A6 lea eax, [edi+esi*4]
        goto loc_0042C1C5;  // 0042C1A9 jmp 0x0042C1C5
    }
    c.eax = c.esi + 0x1u;  // 0042C1AB lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0042C1AE lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0042C1B1 push ecx
    Push(c, c.eax);  // 0042C1B2 push eax
    c.ecx = c.esp + 0x28u;  // 0042C1B3 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0042C1BC);  // 0042C1B7 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 0042C1BC mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 0042C1C0 lea eax, [edx+esi*4]
    c.edi = c.edx;  // 0042C1C3 mov edi, edx
loc_0042C1C5:
    c.eax = R32(c.eax);  // 0042C1C5 mov eax, [eax]
    Push(c, c.eax);  // 0042C1C7 push eax
    CallAt(c, R32(0x922540u), 0x0042C1CE);  // 0042C1C8 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0042C1CE add esp, 0x04
    c.esi = c.esi + 1u;  // 0042C1D1 inc esi
    c.eax = 0u;  // 0042C1D2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x3u)) ? 1u : 0u);  // 0042C1D7 setl al
    if (c.eax != 0) goto loc_0042C1A0;  // 0042C1DC jnz 0x0042C1A0
    W8(c.esp + 0x4Cu, uint8_t((c.eax & 0xFF)));  // 0042C1DE mov byte ptr [esp+0x4C], al
    c.eax = R32(c.esp + 0x2Cu);  // 0042C1E2 mov eax, [esp+0x2C]
    if (c.eax != 0) {  // 0042C1E8 jz 0x0042C1F3
        Push(c, c.eax);  // 0042C1EA push eax
        CallAt(c, 0x002F5E10, 0x0042C1F0);  // 0042C1EB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042C1F0 add esp, 0x04
    }
    ua = c.edi;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 0042C1F5 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != 0) {  // 0042C1FD jz 0x0042C208
        Push(c, c.edi);  // 0042C1FF push edi
        CallAt(c, 0x002F5E10, 0x0042C205);  // 0042C200 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042C205 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 0042C208 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 0042C20C pop edi
    c.esi = Pop(c);  // 0042C20D pop esi
    c.ebp = Pop(c);  // 0042C20E pop ebp
    W32(c.fs_base, c.ecx);  // 0042C20F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0042C216 pop ebx
    c.esp = c.esp + 0x40u;  // 0042C217 add esp, 0x40
    return Ret(c);  // 0042C21A ret
}

// BroLvl_prologue_AllSquadBelowHeight (0042C220): (out) *out = 1 when the first component of the 0x922B20 vector of every entity of the level object's array (+0x880, count +0x888) is below the float at 0x7F6234, else 0
void BroLvl_prologue_AllSquadBelowHeight(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(0x921CBCu);  // 0042C220 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x888u);  // 0042C225 mov ecx, [eax+0x888]
    c.esp = c.esp - 0x18u;  // 0042C22B sub esp, 0x18
    Push(c, c.ebx);  // 0042C22E push ebx
    Push(c, c.esi);  // 0042C22F push esi
    c.ebx = 0u;  // 0042C230 xor ebx, ebx
    c.esi = 0u;  // 0042C232 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_0042C2AC;  // 0042C236 jle 0x0042C2AC
    Push(c, c.edi);  // 0042C238 push edi
    c.esp = c.esp;  // 0042C239 lea esp, [esp]
loc_0042C240:
    c.edi = c.eax + 0x880u;  // 0042C240 lea edi, [eax+0x880]
    if (c.esi < R32(c.edi + 0x8u)) {  // 0042C249 jnb 0x0042C252
        c.eax = R32(c.edi);  // 0042C24B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 0042C24D lea eax, [eax+esi*4]
        goto loc_0042C266;  // 0042C250 jmp 0x0042C266
    }
    c.eax = c.esi + 0x1u;  // 0042C252 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0042C255 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0042C258 push ecx
    Push(c, c.eax);  // 0042C259 push eax
    c.ecx = c.edi;  // 0042C25A mov ecx, edi
    CallAt(c, 0x00015A90, 0x0042C261);  // 0042C25C call 0x00015A90
    c.edx = R32(c.edi);  // 0042C261 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 0042C263 lea eax, [edx+esi*4]
loc_0042C266:
    c.eax = R32(c.eax);  // 0042C266 mov eax, [eax]
    Push(c, c.eax);  // 0042C268 push eax
    c.ecx = c.esp + 0x1Cu;  // 0042C269 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0042C26D push ecx
    CallAt(c, R32(0x922B20u), 0x0042C274);  // 0042C26E call [0x00922B20]
    c.edx = R32(c.eax);  // 0042C274 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0042C276 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(0x7F6234u));  // 0042C279 movss xmm0, dword ptr [0x007F6234]
    W32(c.esp + 0x14u, c.edx);  // 0042C281 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 0042C285 mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0042C288 add esp, 0x08
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0xCu);
    W32(c.esp + 0x10u, c.ecx);  // 0042C290 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 0042C294 mov [esp+0x14], edx
    if (fa > fb) {  // 0042C298 jbe 0x0042C29B
        c.ebx = c.ebx + 1u;  // 0042C29A inc ebx
    }
    c.eax = R32(0x921CBCu);  // 0042C29B mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x888u);  // 0042C2A0 mov ecx, [eax+0x888]
    c.esi = c.esi + 1u;  // 0042C2A6 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_0042C240;  // 0042C2A9 jl 0x0042C240
    c.edi = Pop(c);  // 0042C2AB pop edi
loc_0042C2AC:
    c.ecx = R32(c.eax + 0x888u);  // 0042C2AC mov ecx, [eax+0x888]
    c.eax = R32(c.esp + 0x24u);  // 0042C2B2 mov eax, [esp+0x24]
    c.esi = Pop(c);  // 0042C2B6 pop esi
    ua = c.ebx; ub = c.ecx;
    c.ebx = Pop(c);  // 0042C2B9 pop ebx
    if (ua == ub) {  // 0042C2BA jnz 0x0042C2C3
        W8(c.eax, uint8_t(0x1u));  // 0042C2BC mov byte ptr [eax], 0x01
        c.esp = c.esp + 0x18u;  // 0042C2BF add esp, 0x18
        return Ret(c);  // 0042C2C2 ret
    }
    W8(c.eax, uint8_t(0x0u));  // 0042C2C3 mov byte ptr [eax], 0x00
    c.esp = c.esp + 0x18u;  // 0042C2C6 add esp, 0x18
    return Ret(c);  // 0042C2C9 ret
}

// BroLvl_prologue_StartFxThreads (0042C2D0): for each argument entity with a script_fxid field (ScrField_script_fxid_IsDefined), its fx name hashed: 0x9E6B9AFC and 0xB8F3F315 start one of two fx threads (0x922928, 0x92216C)
void BroLvl_prologue_StartFxThreads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0042C2D0 push 0xFFFFFFFF
    Push(c, 0x33BD37u);  // 0042C2D2 push 0x33BD37
    c.eax = R32(c.fs_base);  // 0042C2D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042C2DD push eax
    W32(c.fs_base, c.esp);  // 0042C2DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0042C2E5 sub esp, 0x24
    Push(c, c.ebx);  // 0042C2E8 push ebx
    Push(c, c.ebp);  // 0042C2E9 push ebp
    Push(c, c.esi);  // 0042C2EA push esi
    Push(c, c.edi);  // 0042C2EB push edi
    c.ebx = 0u;  // 0042C2EC xor ebx, ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 0042C2EE mov [esp+0x3C], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0042C2F2 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0042C2F6 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 0042C2FA mov [esp+0x30], ebx
    Push(c, c.ebx);  // 0042C2FE push ebx
    c.ecx = c.esp + 0x2Cu;  // 0042C2FF lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0042C303 push ecx
    c.eax = 0xD786B4Cu;  // 0042C304 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0042C309 push eax
    c.edx = c.esp + 0x54u;  // 0042C30A lea edx, [esp+0x54]
    Push(c, c.edx);  // 0042C30E push edx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0042C30F mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011F5D0, 0x0042C319);  // 0042C314 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x40u);  // 0042C319 mov ecx, [esp+0x40]
    c.eax = 0u;  // 0042C31D xor eax, eax
    c.esp = c.esp + 0x10u;  // 0042C31F add esp, 0x10
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0042C324 setnle al
    if (c.eax == c.ebx) goto loc_0042C573;  // 0042C329 jz 0x0042C573
    c.edi = 0x1u;  // 0042C32F mov edi, 0x01
loc_0042C334:
    c.ebp = c.edi - 0x1u;  // 0042C334 lea ebp, [edi-0x01]
    if (c.ebp < c.ecx) {  // 0042C339 jnb 0x0042C343
        c.eax = R32(c.esp + 0x28u);  // 0042C33B mov eax, [esp+0x28]
        c.eax = c.eax + c.ebx;  // 0042C33F add eax, ebx
        goto loc_0042C358;  // 0042C341 jmp 0x0042C358
    }
    c.ecx = c.edi + 0x3u;  // 0042C343 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0042C346 push ecx
    Push(c, c.edi);  // 0042C347 push edi
    c.ecx = c.esp + 0x30u;  // 0042C348 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0042C351);  // 0042C34C call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 0042C351 mov edx, [esp+0x28]
    c.eax = c.ebx + c.edx * 1;  // 0042C355 lea eax, [ebx+edx*1]
loc_0042C358:
    c.eax = R32(c.eax);  // 0042C358 mov eax, [eax]
    Push(c, c.ecx);  // 0042C35A push ecx
    c.ecx = c.esp;  // 0042C35B mov ecx, esp
    W32(c.ecx, c.eax);  // 0042C35D mov [ecx], eax
    c.ecx = c.esp + 0x17u;  // 0042C35F lea ecx, [esp+0x17]
    W32(c.esp + 0x24u, c.esp);  // 0042C363 mov [esp+0x24], esp
    Push(c, c.ecx);  // 0042C367 push ecx
    CallAt(c, 0x00197550, 0x0042C36D);  // 0042C368 call 0x00197550
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0042C36D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0042C36F add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0042C3E8;  // 0042C374 jz 0x0042C3E8
    c.eax = R32(0x921CBCu);  // 0042C376 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0042C37D jz 0x0042C384
        c.esi = c.eax + 0x4u;  // 0042C37F lea esi, [eax+0x04]
        goto loc_0042C386;  // 0042C382 jmp 0x0042C386
    }
    c.esi = 0u;  // 0042C384 xor esi, esi
loc_0042C386:
    if (c.ebp < R32(c.esp + 0x30u)) {  // 0042C38A jnb 0x0042C395
        c.edx = R32(c.esp + 0x28u);  // 0042C38C mov edx, [esp+0x28]
        c.ebp = c.ebx + c.edx * 1;  // 0042C390 lea ebp, [ebx+edx*1]
        goto loc_0042C3AA;  // 0042C393 jmp 0x0042C3AA
    }
    c.eax = c.edi + 0x3u;  // 0042C395 lea eax, [edi+0x03]
    Push(c, c.eax);  // 0042C398 push eax
    Push(c, c.edi);  // 0042C399 push edi
    c.ecx = c.esp + 0x30u;  // 0042C39A lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0042C3A3);  // 0042C39E call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 0042C3A3 mov ecx, [esp+0x28]
    c.ebp = c.ebx + c.ecx * 1;  // 0042C3A7 lea ebp, [ebx+ecx*1]
loc_0042C3AA:
    c.esi = R32(c.esi);  // 0042C3AA mov esi, [esi]
    Push(c, 0x10u);  // 0042C3AC push 0x10
    CallAt(c, R32(0x922928u), 0x0042C3B4);  // 0042C3AE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0042C3B4 add esp, 0x04
    if (c.eax != 0) {  // 0042C3B9 jz 0x0042C3D3
        W32(c.eax, 0x7F4A28u);  // 0042C3BB mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x19BF80u);  // 0042C3C1 mov dword ptr [eax+0x04], 0x19BF80
        W32(c.eax + 0x8u, c.esi);  // 0042C3C8 mov [eax+0x08], esi
        c.edx = R32(c.ebp);  // 0042C3CB mov edx, [ebp]
        W32(c.eax + 0xCu, c.edx);  // 0042C3CE mov [eax+0x0C], edx
        goto loc_0042C3D5;  // 0042C3D1 jmp 0x0042C3D5
    }
    c.eax = 0u;  // 0042C3D3 xor eax, eax
loc_0042C3D5:
    Push(c, 0x0u);  // 0042C3D5 push 0x00
    Push(c, c.eax);  // 0042C3D7 push eax
    Push(c, c.esi);  // 0042C3D8 push esi
    Push(c, 0x0u);  // 0042C3D9 push 0x00
    Push(c, 0x0u);  // 0042C3DB push 0x00
    Push(c, 0x0u);  // 0042C3DD push 0x00
    CallAt(c, R32(0x92216Cu), 0x0042C3E5);  // 0042C3DF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0042C3E5 add esp, 0x18
loc_0042C3E8:
    c.eax = R32(c.esp + 0x30u);  // 0042C3E8 mov eax, [esp+0x30]
    c.esi = c.edi - 0x1u;  // 0042C3EC lea esi, [edi-0x01]
    if (c.esi < c.eax) {  // 0042C3F1 jnb 0x0042C3FC
        c.eax = R32(c.esp + 0x28u);  // 0042C3F3 mov eax, [esp+0x28]
        c.ecx = c.ebx + c.eax * 1;  // 0042C3F7 lea ecx, [ebx+eax*1]
        goto loc_0042C411;  // 0042C3FA jmp 0x0042C411
    }
    c.ecx = c.edi + 0x3u;  // 0042C3FC lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0042C3FF push ecx
    Push(c, c.edi);  // 0042C400 push edi
    c.ecx = c.esp + 0x30u;  // 0042C401 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0042C40A);  // 0042C405 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 0042C40A mov edx, [esp+0x28]
    c.ecx = c.ebx + c.edx * 1;  // 0042C40E lea ecx, [ebx+edx*1]
loc_0042C411:
    c.eax = c.esp + 0x14u;  // 0042C411 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0042C415 push eax
    CallAt(c, 0x0011A0D0, 0x0042C41B);  // 0042C416 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 0042C41E lea ecx, [esp+0x14]
    W8(c.esp + 0x12u, uint8_t((ua != ub) ? 1u : 0u));  // 0042C422 setnz byte ptr [esp+0x12]
    CallAt(c, 0x0011D640, 0x0042C42C);  // 0042C427 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x12u)));  // 0042C42C mov al, byte ptr [esp+0x12]
    if ((c.eax & 0xFF) == 0) goto loc_0042C559;  // 0042C432 jz 0x0042C559
    if (c.esi < R32(c.esp + 0x30u)) {  // 0042C43C jnb 0x0042C446
        c.ecx = R32(c.esp + 0x28u);  // 0042C43E mov ecx, [esp+0x28]
        c.ecx = c.ecx + c.ebx;  // 0042C442 add ecx, ebx
        goto loc_0042C45B;  // 0042C444 jmp 0x0042C45B
    }
    c.edx = c.edi + 0x3u;  // 0042C446 lea edx, [edi+0x03]
    Push(c, c.edx);  // 0042C449 push edx
    Push(c, c.edi);  // 0042C44A push edi
    c.ecx = c.esp + 0x30u;  // 0042C44B lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0042C454);  // 0042C44F call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0042C454 mov eax, [esp+0x28]
    c.ecx = c.ebx + c.eax * 1;  // 0042C458 lea ecx, [ebx+eax*1]
loc_0042C45B:
    c.edx = c.esp + 0x18u;  // 0042C45B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0042C45F push edx
    CallAt(c, 0x0011A0D0, 0x0042C465);  // 0042C460 call 0x0011A0D0
    Push(c, c.eax);  // 0042C465 push eax
    c.eax = c.esp + 0x28u;  // 0042C466 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0042C46A push eax
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0042C46B mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D8B0, 0x0042C475);  // 0042C470 call 0x0011D8B0
    c.esi = R32(c.eax);  // 0042C475 mov esi, [eax]
    c.esp = c.esp + 0x8u;  // 0042C477 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0042C47A lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0042C47E mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x0042C488);  // 0042C483 call 0x0011D640
    if (c.esi != 0x9E6B9AFCu) goto loc_0042C4F0;  // 0042C48E jnz 0x0042C4F0
    c.ecx = R32(c.esp + 0x30u);  // 0042C490 mov ecx, [esp+0x30]
    LoadSS(c, 0, R32(0x83EB98u));  // 0042C494 movss xmm0, dword ptr [0x0083EB98]
    c.eax = c.edi - 0x1u;  // 0042C49C lea eax, [edi-0x01]
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0042C4A1 movss [esp+0x1C], xmm0
    if (ua < ub) {  // 0042C4A7 jnb 0x0042C4B2
        c.ecx = R32(c.esp + 0x28u);  // 0042C4A9 mov ecx, [esp+0x28]
        c.eax = c.ebx + c.ecx * 1;  // 0042C4AD lea eax, [ebx+ecx*1]
        goto loc_0042C4C6;  // 0042C4B0 jmp 0x0042C4C6
    }
    c.edx = c.edi + 0x3u;  // 0042C4B2 lea edx, [edi+0x03]
    Push(c, c.edx);  // 0042C4B5 push edx
    Push(c, c.edi);  // 0042C4B6 push edi
    c.ecx = c.esp + 0x30u;  // 0042C4B7 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0042C4C0);  // 0042C4BB call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0042C4C0 mov eax, [esp+0x28]
    c.eax = c.eax + c.ebx;  // 0042C4C4 add eax, ebx
loc_0042C4C6:
    c.esi = R32(c.eax);  // 0042C4C6 mov esi, [eax]
    Push(c, 0x10u);  // 0042C4C8 push 0x10
    CallAt(c, R32(0x922928u), 0x0042C4D0);  // 0042C4CA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0042C4D0 add esp, 0x04
    if (c.eax == 0) goto loc_0042C544;  // 0042C4D5 jz 0x0042C544
    c.ecx = R32(c.esp + 0x1Cu);  // 0042C4D7 mov ecx, [esp+0x1C]
    W32(c.eax, 0x7F4A70u);  // 0042C4DB mov dword ptr [eax], 0x7F4A70
    W32(c.eax + 0x4u, 0x420640u);  // 0042C4E1 mov dword ptr [eax+0x04], 0x420640
    W32(c.eax + 0x8u, c.esi);  // 0042C4E8 mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.ecx);  // 0042C4EB mov [eax+0x0C], ecx
    goto loc_0042C546;  // 0042C4EE jmp 0x0042C546
loc_0042C4F0:
    if (c.esi != 0xB8F3F315u) goto loc_0042C559;  // 0042C4F6 jnz 0x0042C559
    c.ecx = R32(c.esp + 0x30u);  // 0042C4F8 mov ecx, [esp+0x30]
    c.eax = c.edi - 0x1u;  // 0042C4FC lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 0042C501 jnb 0x0042C50C
        c.edx = R32(c.esp + 0x28u);  // 0042C503 mov edx, [esp+0x28]
        c.eax = c.ebx + c.edx * 1;  // 0042C507 lea eax, [ebx+edx*1]
        goto loc_0042C521;  // 0042C50A jmp 0x0042C521
    }
    c.eax = c.edi + 0x3u;  // 0042C50C lea eax, [edi+0x03]
    Push(c, c.eax);  // 0042C50F push eax
    Push(c, c.edi);  // 0042C510 push edi
    c.ecx = c.esp + 0x30u;  // 0042C511 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0042C51A);  // 0042C515 call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 0042C51A mov ecx, [esp+0x28]
    c.eax = c.ebx + c.ecx * 1;  // 0042C51E lea eax, [ebx+ecx*1]
loc_0042C521:
    c.esi = R32(c.eax);  // 0042C521 mov esi, [eax]
    Push(c, 0xCu);  // 0042C523 push 0x0C
    CallAt(c, R32(0x922928u), 0x0042C52B);  // 0042C525 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0042C52B add esp, 0x04
    if (c.eax == 0) goto loc_0042C544;  // 0042C530 jz 0x0042C544
    W32(c.eax, 0x7F5BA0u);  // 0042C532 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x19C800u);  // 0042C538 mov dword ptr [eax+0x04], 0x19C800
    W32(c.eax + 0x8u, c.esi);  // 0042C53F mov [eax+0x08], esi
    goto loc_0042C546;  // 0042C542 jmp 0x0042C546
loc_0042C544:
    c.eax = 0u;  // 0042C544 xor eax, eax
loc_0042C546:
    Push(c, 0x0u);  // 0042C546 push 0x00
    Push(c, c.eax);  // 0042C548 push eax
    Push(c, c.esi);  // 0042C549 push esi
    Push(c, 0x0u);  // 0042C54A push 0x00
    Push(c, 0x0u);  // 0042C54C push 0x00
    Push(c, 0x0u);  // 0042C54E push 0x00
    CallAt(c, R32(0x92216Cu), 0x0042C556);  // 0042C550 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0042C556 add esp, 0x18
loc_0042C559:
    c.ecx = R32(c.esp + 0x30u);  // 0042C559 mov ecx, [esp+0x30]
    c.edi = c.edi + 1u;  // 0042C55D inc edi
    c.eax = 0u;  // 0042C55E xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 0042C560 add ebx, 0x04
    c.edx = c.edi - 0x1u;  // 0042C563 lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0042C568 setl al
    if (c.eax != 0) goto loc_0042C334;  // 0042C56D jnz 0x0042C334
loc_0042C573:
    c.eax = R32(c.esp + 0x28u);  // 0042C573 mov eax, [esp+0x28]
    ua = c.eax;
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0042C579 mov byte ptr [esp+0x3C], 0x00
    if (ua != 0) {  // 0042C57E jz 0x0042C589
        Push(c, c.eax);  // 0042C580 push eax
        CallAt(c, 0x002F5E10, 0x0042C586);  // 0042C581 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042C586 add esp, 0x04
    }
    c.ecx = c.esp + 0x48u;  // 0042C589 lea ecx, [esp+0x48]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0042C58D mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042C59A);  // 0042C595 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 0042C59A mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 0042C59E pop edi
    c.esi = Pop(c);  // 0042C59F pop esi
    c.ebp = Pop(c);  // 0042C5A0 pop ebp
    W32(c.fs_base, c.ecx);  // 0042C5A1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0042C5A8 pop ebx
    c.esp = c.esp + 0x30u;  // 0042C5A9 add esp, 0x30
    return Ret(c);  // 0042C5AC ret
}

// BroLvl_prologue_Event3MgRoute (0042C6D0): the event3_mg_route nodes found by targetname with an index appended (ScrString_AppendInt, 0x9221CC) until one is missing, gathered in an array and a thread started on them (0x922928, 0x92216C)
void BroLvl_prologue_Event3MgRoute(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0042C6D0 push 0xFFFFFFFF
    Push(c, 0x33BD73u);  // 0042C6D2 push 0x33BD73
    c.eax = R32(c.fs_base);  // 0042C6D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042C6DD push eax
    W32(c.fs_base, c.esp);  // 0042C6DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0042C6E5 sub esp, 0x08
    Push(c, c.ebx);  // 0042C6E8 push ebx
    Push(c, c.ebp);  // 0042C6E9 push ebp
    Push(c, c.esi);  // 0042C6EA push esi
    Push(c, c.edi);  // 0042C6EB push edi
    c.ebp = R32(c.esp + 0x34u);  // 0042C6EC mov ebp, [esp+0x34]
    c.ebx = 0u;  // 0042C6F0 xor ebx, ebx
    c.eax = 0u;  // 0042C6F2 xor eax, eax
    c.esi = 0u;  // 0042C6F4 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.ebx)) ? 1u : 0u);  // 0042C6F8 setnle al
    W32(c.esp + 0x20u, c.ebx);  // 0042C6FB mov [esp+0x20], ebx
    if (c.eax == c.ebx) goto loc_0042C842;  // 0042C701 jz 0x0042C842
    goto loc_0042C710;  // 0042C707 jmp 0x0042C710
loc_0042C709:
    c.ebp = R32(c.esp + 0x34u);  // 0042C709 mov ebp, [esp+0x34]
    c.ecx = c.ecx;  // 0042C70D lea ecx, [ecx]
loc_0042C710:
    Push(c, 0x82DDA8u);  // 0042C710 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0042C715 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0042C71E);  // 0042C719 call 0x0011EB50
    c.eax = R32(c.esp + 0x38u);  // 0042C71E mov eax, [esp+0x38]
    Push(c, c.eax);  // 0042C722 push eax
    c.ecx = c.esp + 0x18u;  // 0042C723 lea ecx, [esp+0x18]
    Push(c, 0x7F6250u);  // 0042C727 push 0x7F6250
    Push(c, c.ecx);  // 0042C72C push ecx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0042C72D mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011A7D0, 0x0042C737);  // 0042C732 call 0x0011A7D0
    Push(c, c.ebx);  // 0042C737 push ebx
    Push(c, c.ebx);  // 0042C738 push ebx
    c.edx = c.esp + 0x24u;  // 0042C739 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0042C73D push edx
    Push(c, c.eax);  // 0042C73E push eax
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 0042C73F mov byte ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9221CCu), 0x0042C74A);  // 0042C744 call [0x009221CC]
    c.edi = c.eax;  // 0042C74A mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 0042C74C add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 0042C752 lea ecx, [esp+0x14]
    if (c.edi == 0xFFFFFFFFu) c.edi = c.ebx;  // 0042C756 cmovz edi, ebx (flags of 0042C74F cmp edi, 0xFFFFFFFF)
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0042C759 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D640, 0x0042C763);  // 0042C75E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0042C763 lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0042C767 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0042C770);  // 0042C76B call 0x0011D640
    c.eax = c.ebp - 0x1u;  // 0042C770 lea eax, [ebp-0x01]
    if (c.esi != c.eax) goto loc_0042C7C6;  // 0042C775 jnz 0x0042C7C6
    if (c.esi < c.ebp) {  // 0042C779 jnb 0x0042C784
        c.ecx = R32(c.esp + 0x2Cu);  // 0042C77B mov ecx, [esp+0x2C]
        c.eax = c.ecx + c.esi * 4;  // 0042C77F lea eax, [ecx+esi*4]
        goto loc_0042C79C;  // 0042C782 jmp 0x0042C79C
    }
    c.eax = c.esi + 0x1u;  // 0042C784 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0042C787 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0042C78A push edx
    Push(c, c.eax);  // 0042C78B push eax
    c.ecx = c.esp + 0x34u;  // 0042C78C lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0042C795);  // 0042C790 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 0042C795 mov eax, [esp+0x2C]
    c.eax = c.eax + c.esi * 4;  // 0042C799 lea eax, [eax+esi*4]
loc_0042C79C:
    c.ebp = R32(c.eax);  // 0042C79C mov ebp, [eax]
    Push(c, 0x14u);  // 0042C79E push 0x14
    CallAt(c, R32(0x922928u), 0x0042C7A6);  // 0042C7A0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0042C7A6 add esp, 0x04
    if (c.eax == c.ebx) goto loc_0042C814;  // 0042C7AB jz 0x0042C814
    W32(c.eax, 0x7F4B78u);  // 0042C7AD mov dword ptr [eax], 0x7F4B78
    W32(c.eax + 0x4u, 0x41D4A0u);  // 0042C7B3 mov dword ptr [eax+0x04], 0x41D4A0
    W32(c.eax + 0x8u, c.ebp);  // 0042C7BA mov [eax+0x08], ebp
    W32(c.eax + 0xCu, c.edi);  // 0042C7BD mov [eax+0x0C], edi
    W8(c.eax + 0x10u, uint8_t(0x1u));  // 0042C7C0 mov byte ptr [eax+0x10], 0x01
    goto loc_0042C816;  // 0042C7C4 jmp 0x0042C816
loc_0042C7C6:
    if (c.esi < c.ebp) {  // 0042C7C8 jnb 0x0042C7D3
        c.ecx = R32(c.esp + 0x2Cu);  // 0042C7CA mov ecx, [esp+0x2C]
        c.eax = c.ecx + c.esi * 4;  // 0042C7CE lea eax, [ecx+esi*4]
        goto loc_0042C7EB;  // 0042C7D1 jmp 0x0042C7EB
    }
    c.eax = c.esi + 0x1u;  // 0042C7D3 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0042C7D6 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0042C7D9 push edx
    Push(c, c.eax);  // 0042C7DA push eax
    c.ecx = c.esp + 0x34u;  // 0042C7DB lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0042C7E4);  // 0042C7DF call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 0042C7E4 mov eax, [esp+0x2C]
    c.eax = c.eax + c.esi * 4;  // 0042C7E8 lea eax, [eax+esi*4]
loc_0042C7EB:
    c.ebp = R32(c.eax);  // 0042C7EB mov ebp, [eax]
    Push(c, 0x14u);  // 0042C7ED push 0x14
    CallAt(c, R32(0x922928u), 0x0042C7F5);  // 0042C7EF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0042C7F5 add esp, 0x04
    if (c.eax == c.ebx) goto loc_0042C814;  // 0042C7FA jz 0x0042C814
    W32(c.eax, 0x7F4B78u);  // 0042C7FC mov dword ptr [eax], 0x7F4B78
    W32(c.eax + 0x4u, 0x41D4A0u);  // 0042C802 mov dword ptr [eax+0x04], 0x41D4A0
    W32(c.eax + 0x8u, c.ebp);  // 0042C809 mov [eax+0x08], ebp
    W32(c.eax + 0xCu, c.edi);  // 0042C80C mov [eax+0x0C], edi
    W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 0042C80F mov byte ptr [eax+0x10], bl
    goto loc_0042C816;  // 0042C812 jmp 0x0042C816
loc_0042C814:
    c.eax = 0u;  // 0042C814 xor eax, eax
loc_0042C816:
    Push(c, c.ebx);  // 0042C816 push ebx
    Push(c, c.eax);  // 0042C817 push eax
    Push(c, c.ebp);  // 0042C818 push ebp
    Push(c, c.ebx);  // 0042C819 push ebx
    Push(c, c.ebx);  // 0042C81A push ebx
    Push(c, c.ebx);  // 0042C81B push ebx
    CallAt(c, R32(0x92216Cu), 0x0042C822);  // 0042C81C call [0x0092216C]
    c.ebp = R32(c.esp + 0x50u);  // 0042C822 mov ebp, [esp+0x50]
    c.edx = R32(c.esp + 0x4Cu);  // 0042C826 mov edx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 0042C82A add esp, 0x18
    c.ebp = c.ebp + 1u;  // 0042C82D inc ebp
    c.esi = c.esi + 1u;  // 0042C82E inc esi
    c.eax = 0u;  // 0042C82F xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0042C833 setl al
    W32(c.esp + 0x38u, c.ebp);  // 0042C836 mov [esp+0x38], ebp
    if (c.eax != c.ebx) goto loc_0042C709;  // 0042C83C jnz 0x0042C709
loc_0042C842:
    c.eax = R32(c.esp + 0x2Cu);  // 0042C842 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0042C848 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 0042C850 jz 0x0042C85B
        Push(c, c.eax);  // 0042C852 push eax
        CallAt(c, 0x002F5E10, 0x0042C858);  // 0042C853 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042C858 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 0042C85B mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 0042C85F pop edi
    c.esi = Pop(c);  // 0042C860 pop esi
    c.ebp = Pop(c);  // 0042C861 pop ebp
    W32(c.fs_base, c.ecx);  // 0042C862 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0042C869 pop ebx
    c.esp = c.esp + 0x14u;  // 0042C86A add esp, 0x14
    return Ret(c);  // 0042C86D ret
}

// BroLvl_prologue_Event3MgHideTrigger (0042D1A0): the event3_mg_hidetrigger entities read (Scr_GetArgStrings) and a thread started on each (0x922928, 0x92216C)
void BroLvl_prologue_Event3MgHideTrigger(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0042D1A0 push 0xFFFFFFFF
    Push(c, 0x33BDB8u);  // 0042D1A2 push 0x33BDB8
    c.eax = R32(c.fs_base);  // 0042D1A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042D1AD push eax
    W32(c.fs_base, c.esp);  // 0042D1AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0042D1B5 sub esp, 0x10
    Push(c, c.ebx);  // 0042D1B8 push ebx
    c.ebx = 0u;  // 0042D1B9 xor ebx, ebx
    Push(c, c.esi);  // 0042D1BB push esi
    W32(c.esp + 0xCu, c.ebx);  // 0042D1BC mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0042D1C0 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0042D1C4 mov [esp+0x14], ebx
    Push(c, 0x7F6274u);  // 0042D1C8 push 0x7F6274
    c.ecx = c.esp + 0xCu;  // 0042D1CD lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 0042D1D1 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x0042D1DA);  // 0042D1D5 call 0x0011EB50
    Push(c, c.ebx);  // 0042D1DA push ebx
    c.ecx = c.esp + 0x10u;  // 0042D1DB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0042D1DF push ecx
    c.eax = 0xD786B4Cu;  // 0042D1E0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0042D1E5 push eax
    c.edx = c.esp + 0x14u;  // 0042D1E6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0042D1EA push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0042D1EB mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x0042D1F5);  // 0042D1F0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0042D1F5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0042D1F8 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0042D1FC mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0042D205);  // 0042D200 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0042D205 mov ecx, [esp+0x14]
    c.eax = 0u;  // 0042D209 xor eax, eax
    c.esi = 0u;  // 0042D20B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0042D20F setnle al
    if (c.eax == c.ebx) goto loc_0042D281;  // 0042D214 jz 0x0042D281
    Push(c, c.edi);  // 0042D216 push edi
loc_0042D217:
    if (c.esi < c.ecx) {  // 0042D219 jnb 0x0042D224
        c.eax = R32(c.esp + 0x10u);  // 0042D21B mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 0042D21F lea eax, [eax+esi*4]
        goto loc_0042D23C;  // 0042D222 jmp 0x0042D23C
    }
    c.eax = c.esi + 0x1u;  // 0042D224 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0042D227 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0042D22A push ecx
    Push(c, c.eax);  // 0042D22B push eax
    c.ecx = c.esp + 0x18u;  // 0042D22C lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0042D235);  // 0042D230 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 0042D235 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 0042D239 lea eax, [edx+esi*4]
loc_0042D23C:
    c.edi = R32(c.eax);  // 0042D23C mov edi, [eax]
    Push(c, 0xCu);  // 0042D23E push 0x0C
    CallAt(c, R32(0x922928u), 0x0042D246);  // 0042D240 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0042D246 add esp, 0x04
    if (c.eax != c.ebx) {  // 0042D24B jz 0x0042D25F
        W32(c.eax, 0x7F5BA0u);  // 0042D24D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4244E0u);  // 0042D253 mov dword ptr [eax+0x04], 0x4244E0
        W32(c.eax + 0x8u, c.edi);  // 0042D25A mov [eax+0x08], edi
        goto loc_0042D261;  // 0042D25D jmp 0x0042D261
    }
    c.eax = 0u;  // 0042D25F xor eax, eax
loc_0042D261:
    Push(c, c.ebx);  // 0042D261 push ebx
    Push(c, c.eax);  // 0042D262 push eax
    Push(c, c.edi);  // 0042D263 push edi
    Push(c, c.ebx);  // 0042D264 push ebx
    Push(c, c.ebx);  // 0042D265 push ebx
    Push(c, c.ebx);  // 0042D266 push ebx
    CallAt(c, R32(0x92216Cu), 0x0042D26D);  // 0042D267 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 0042D26D mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 0042D271 add esp, 0x18
    c.esi = c.esi + 1u;  // 0042D274 inc esi
    c.eax = 0u;  // 0042D275 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0042D279 setl al
    if (c.eax != c.ebx) goto loc_0042D217;  // 0042D27E jnz 0x0042D217
    c.edi = Pop(c);  // 0042D280 pop edi
loc_0042D281:
    c.eax = R32(c.esp + 0xCu);  // 0042D281 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 0042D285 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0042D288 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 0042D290 pop ebx
    if (ua != ub) {  // 0042D291 jz 0x0042D29C
        Push(c, c.eax);  // 0042D293 push eax
        CallAt(c, 0x002F5E10, 0x0042D299);  // 0042D294 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042D299 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0042D29C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0042D2A0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0042D2A7 add esp, 0x1C
    return Ret(c);  // 0042D2AA ret
}

// DynArray_Shuffle12Pair (0042EC30): (array of 12-byte entries, array of words) both shuffled together: for each index i a random index (0x92222C) and the entries at i and there swapped in both arrays (DynArray_Reserve12_PROLOGUE and DynArray_Resize4_PROLOGUE grow them when short)
void DynArray_Shuffle12Pair(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;  // 0042EC30 sub esp, 0x1C
    Push(c, c.edi);  // 0042EC33 push edi
    c.edi = R32(c.esp + 0x24u);  // 0042EC34 mov edi, [esp+0x24]
    c.eax = R32(c.edi + 0x8u);  // 0042EC38 mov eax, [edi+0x08]
    c.ecx = 0u;  // 0042EC3B xor ecx, ecx
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_0042EE15;  // 0042EC3F jle 0x0042EE15
    Push(c, c.ebx);  // 0042EC45 push ebx
    Push(c, c.ebp);  // 0042EC46 push ebp
    c.ebp = R32(c.esp + 0x30u);  // 0042EC47 mov ebp, [esp+0x30]
    c.ebx = 0x1u;  // 0042EC4B mov ebx, 0x01
    Push(c, c.esi);  // 0042EC50 push esi
    W32(c.esp + 0x14u, c.ecx);  // 0042EC51 mov [esp+0x14], ecx
    W32(c.esp + 0x30u, c.ebx);  // 0042EC55 mov [esp+0x30], ebx
    W32(c.esp + 0x10u, c.ecx);  // 0042EC59 mov [esp+0x10], ecx
    goto loc_0042EC63;  // 0042EC5D jmp 0x0042EC63
loc_0042EC5F:
    c.ebx = R32(c.esp + 0x30u);  // 0042EC5F mov ebx, [esp+0x30]
loc_0042EC63:
    Push(c, c.eax);  // 0042EC63 push eax
    CallAt(c, R32(0x92222Cu), 0x0042EC6A);  // 0042EC64 call [0x0092222C]
    c.ecx = R32(c.edi + 0x8u);  // 0042EC6A mov ecx, [edi+0x08]
    c.esi = c.eax;  // 0042EC6D mov esi, eax
    c.eax = c.ebx - 0x1u;  // 0042EC6F lea eax, [ebx-0x01]
    c.esp = c.esp + 0x4u;  // 0042EC72 add esp, 0x04
    if (c.eax >= c.ecx) {  // 0042EC77 jb 0x0042EC85
        c.edx = c.ebx + 0x3u;  // 0042EC79 lea edx, [ebx+0x03]
        Push(c, c.edx);  // 0042EC7C push edx
        Push(c, c.ebx);  // 0042EC7D push ebx
        c.ecx = c.edi;  // 0042EC7E mov ecx, edi
        CallAt(c, 0x0045CDE0, 0x0042EC85);  // 0042EC80 call 0x0045CDE0
    }
    c.ecx = R32(c.esp + 0x10u);  // 0042EC85 mov ecx, [esp+0x10]
    c.eax = R32(c.edi);  // 0042EC89 mov eax, [edi]
    c.edx = R32(c.ecx + c.eax * 1);  // 0042EC8B mov edx, [ecx+eax*1]
    c.ecx = c.ecx + c.eax;  // 0042EC8E add ecx, eax
    W32(c.esp + 0x20u, c.edx);  // 0042EC90 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 0042EC94 mov edx, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 0042EC97 mov ecx, [ecx+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 0042EC9A mov [esp+0x28], ecx
    ua = c.esi; ub = R32(c.edi + 0x8u);
    W32(c.esp + 0x24u, c.edx);  // 0042ECA1 mov [esp+0x24], edx
    if (ua < ub) {  // 0042ECA5 jnb 0x0042ECB6
        c.ebx = c.esi + c.esi * 2;  // 0042ECA7 lea ebx, [esi+esi*2]
        c.ebx = c.ebx << 2u;  // 0042ECAA shl ebx, 0x02
        c.ecx = c.ebx + c.eax * 1;  // 0042ECAD lea ecx, [ebx+eax*1]
        W32(c.esp + 0x18u, c.ecx);  // 0042ECB0 mov [esp+0x18], ecx
        goto loc_0042ECD4;  // 0042ECB4 jmp 0x0042ECD4
    }
    c.edx = c.esi + 0x4u;  // 0042ECB6 lea edx, [esi+0x04]
    Push(c, c.edx);  // 0042ECB9 push edx
    c.eax = c.esi + 0x1u;  // 0042ECBA lea eax, [esi+0x01]
    Push(c, c.eax);  // 0042ECBD push eax
    c.ecx = c.edi;  // 0042ECBE mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x0042ECC5);  // 0042ECC0 call 0x0045CDE0
    c.eax = R32(c.edi);  // 0042ECC5 mov eax, [edi]
    c.ebx = c.esi + c.esi * 2;  // 0042ECC7 lea ebx, [esi+esi*2]
    c.ebx = c.ebx << 2u;  // 0042ECCA shl ebx, 0x02
    c.ecx = c.ebx + c.eax * 1;  // 0042ECCD lea ecx, [ebx+eax*1]
    W32(c.esp + 0x18u, c.ecx);  // 0042ECD0 mov [esp+0x18], ecx
loc_0042ECD4:
    c.edx = R32(c.esp + 0x30u);  // 0042ECD4 mov edx, [esp+0x30]
    c.edx = c.edx - 1u;  // 0042ECD8 dec edx
    if (c.edx < R32(c.edi + 0x8u)) {  // 0042ECDC jnb 0x0042ECE6
        c.edx = R32(c.esp + 0x10u);  // 0042ECDE mov edx, [esp+0x10]
        c.eax = c.eax + c.edx;  // 0042ECE2 add eax, edx
        goto loc_0042ED02;  // 0042ECE4 jmp 0x0042ED02
    }
    c.eax = R32(c.esp + 0x30u);  // 0042ECE6 mov eax, [esp+0x30]
    c.ecx = c.eax + 0x3u;  // 0042ECEA lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0042ECED push ecx
    Push(c, c.eax);  // 0042ECEE push eax
    c.ecx = c.edi;  // 0042ECEF mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x0042ECF6);  // 0042ECF1 call 0x0045CDE0
    c.ecx = R32(c.esp + 0x10u);  // 0042ECF6 mov ecx, [esp+0x10]
    c.eax = R32(c.edi);  // 0042ECFA mov eax, [edi]
    c.eax = c.eax + c.ecx;  // 0042ECFC add eax, ecx
    c.ecx = R32(c.esp + 0x18u);  // 0042ECFE mov ecx, [esp+0x18]
loc_0042ED02:
    c.edx = R32(c.ecx);  // 0042ED02 mov edx, [ecx]
    W32(c.eax, c.edx);  // 0042ED04 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 0042ED06 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0042ED09 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 0042ED0C mov ecx, [ecx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 0042ED0F mov [eax+0x08], ecx
    if (c.esi >= R32(c.edi + 0x8u)) {  // 0042ED15 jb 0x0042ED26
        c.edx = c.esi + 0x4u;  // 0042ED17 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0042ED1A push edx
        c.eax = c.esi + 0x1u;  // 0042ED1B lea eax, [esi+0x01]
        Push(c, c.eax);  // 0042ED1E push eax
        c.ecx = c.edi;  // 0042ED1F mov ecx, edi
        CallAt(c, 0x0045CDE0, 0x0042ED26);  // 0042ED21 call 0x0045CDE0
    }
    c.eax = R32(c.edi);  // 0042ED26 mov eax, [edi]
    c.ecx = R32(c.esp + 0x20u);  // 0042ED28 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 0042ED2C mov edx, [esp+0x24]
    c.eax = c.eax + c.ebx;  // 0042ED30 add eax, ebx
    c.ebx = R32(c.esp + 0x30u);  // 0042ED32 mov ebx, [esp+0x30]
    W32(c.eax, c.ecx);  // 0042ED36 mov [eax], ecx
    c.ecx = R32(c.esp + 0x28u);  // 0042ED38 mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 0042ED3C mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0042ED3F mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x30u);  // 0042ED42 mov eax, [esp+0x30]
    c.ecx = R32(c.ebp + 0x8u);  // 0042ED46 mov ecx, [ebp+0x08]
    c.eax = c.eax - 1u;  // 0042ED49 dec eax
    if (c.eax < c.ecx) {  // 0042ED4C jnb 0x0042ED5A
        c.eax = R32(c.ebp);  // 0042ED4E mov eax, [ebp]
        c.edx = R32(c.esp + 0x14u);  // 0042ED51 mov edx, [esp+0x14]
        c.ecx = c.edx + c.eax * 1;  // 0042ED55 lea ecx, [edx+eax*1]
        goto loc_0042ED6F;  // 0042ED58 jmp 0x0042ED6F
    }
    c.eax = c.ebx + 0x3u;  // 0042ED5A lea eax, [ebx+0x03]
    Push(c, c.eax);  // 0042ED5D push eax
    Push(c, c.ebx);  // 0042ED5E push ebx
    c.ecx = c.ebp;  // 0042ED5F mov ecx, ebp
    CallAt(c, 0x0045CAD0, 0x0042ED66);  // 0042ED61 call 0x0045CAD0
    c.eax = R32(c.ebp);  // 0042ED66 mov eax, [ebp]
    c.ecx = R32(c.esp + 0x14u);  // 0042ED69 mov ecx, [esp+0x14]
    c.ecx = c.ecx + c.eax;  // 0042ED6D add ecx, eax
loc_0042ED6F:
    c.edx = R32(c.ecx);  // 0042ED6F mov edx, [ecx]
    ua = c.esi; ub = R32(c.ebp + 0x8u);
    W32(c.esp + 0x1Cu, c.edx);  // 0042ED74 mov [esp+0x1C], edx
    if (ua >= ub) {  // 0042ED78 jb 0x0042ED8C
        c.eax = c.esi + 0x4u;  // 0042ED7A lea eax, [esi+0x04]
        Push(c, c.eax);  // 0042ED7D push eax
        c.ecx = c.esi + 0x1u;  // 0042ED7E lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0042ED81 push ecx
        c.ecx = c.ebp;  // 0042ED82 mov ecx, ebp
        CallAt(c, 0x0045CAD0, 0x0042ED89);  // 0042ED84 call 0x0045CAD0
        c.eax = R32(c.ebp);  // 0042ED89 mov eax, [ebp]
    }
    c.edx = R32(c.ebp + 0x8u);  // 0042ED8C mov edx, [ebp+0x08]
    c.ecx = c.esi * 4;  // 0042ED8F lea ecx, [esi*4]
    W32(c.esp + 0x30u, c.ecx);  // 0042ED96 mov [esp+0x30], ecx
    c.ecx = c.ecx + c.eax;  // 0042ED9A add ecx, eax
    W32(c.esp + 0x18u, c.ecx);  // 0042ED9C mov [esp+0x18], ecx
    c.ecx = c.ebx - 0x1u;  // 0042EDA0 lea ecx, [ebx-0x01]
    if (c.ecx < c.edx) {  // 0042EDA5 jnb 0x0042EDAF
        c.edx = R32(c.esp + 0x14u);  // 0042EDA7 mov edx, [esp+0x14]
        c.eax = c.eax + c.edx;  // 0042EDAB add eax, edx
        goto loc_0042EDC2;  // 0042EDAD jmp 0x0042EDC2
    }
    c.eax = c.ebx + 0x3u;  // 0042EDAF lea eax, [ebx+0x03]
    Push(c, c.eax);  // 0042EDB2 push eax
    Push(c, c.ebx);  // 0042EDB3 push ebx
    c.ecx = c.ebp;  // 0042EDB4 mov ecx, ebp
    CallAt(c, 0x0045CAD0, 0x0042EDBB);  // 0042EDB6 call 0x0045CAD0
    c.eax = R32(c.ebp);  // 0042EDBB mov eax, [ebp]
    c.eax = c.eax + R32(c.esp + 0x14u);  // 0042EDBE add eax, [esp+0x14]
loc_0042EDC2:
    c.ecx = R32(c.esp + 0x18u);  // 0042EDC2 mov ecx, [esp+0x18]
    c.edx = R32(c.ecx);  // 0042EDC6 mov edx, [ecx]
    W32(c.eax, c.edx);  // 0042EDC8 mov [eax], edx
    if (c.esi >= R32(c.ebp + 0x8u)) {  // 0042EDCD jb 0x0042EDDC
        c.eax = c.esi + 0x4u;  // 0042EDCF lea eax, [esi+0x04]
        Push(c, c.eax);  // 0042EDD2 push eax
        c.esi = c.esi + 1u;  // 0042EDD3 inc esi
        Push(c, c.esi);  // 0042EDD4 push esi
        c.ecx = c.ebp;  // 0042EDD5 mov ecx, ebp
        CallAt(c, 0x0045CAD0, 0x0042EDDC);  // 0042EDD7 call 0x0045CAD0
    }
    c.ecx = R32(c.esp + 0x30u);  // 0042EDDC mov ecx, [esp+0x30]
    c.eax = R32(c.ebp);  // 0042EDE0 mov eax, [ebp]
    c.edx = R32(c.esp + 0x14u);  // 0042EDE3 mov edx, [esp+0x14]
    c.eax = c.eax + c.ecx;  // 0042EDE7 add eax, ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0042EDE9 mov ecx, [esp+0x1C]
    W32(c.eax, c.ecx);  // 0042EDED mov [eax], ecx
    c.eax = R32(c.esp + 0x10u);  // 0042EDEF mov eax, [esp+0x10]
    c.eax = c.eax + 0xCu;  // 0042EDF3 add eax, 0x0C
    c.ebx = c.ebx + 1u;  // 0042EDF6 inc ebx
    c.edx = c.edx + 0x4u;  // 0042EDF7 add edx, 0x04
    W32(c.esp + 0x10u, c.eax);  // 0042EDFA mov [esp+0x10], eax
    c.eax = R32(c.edi + 0x8u);  // 0042EDFE mov eax, [edi+0x08]
    W32(c.esp + 0x30u, c.ebx);  // 0042EE01 mov [esp+0x30], ebx
    c.ebx = c.ebx - 1u;  // 0042EE05 dec ebx
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x14u, c.edx);  // 0042EE08 mov [esp+0x14], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0042EC5F;  // 0042EE0C jl 0x0042EC5F
    c.esi = Pop(c);  // 0042EE12 pop esi
    c.ebp = Pop(c);  // 0042EE13 pop ebp
    c.ebx = Pop(c);  // 0042EE14 pop ebx
loc_0042EE15:
    c.edi = Pop(c);  // 0042EE15 pop edi
    c.esp = c.esp + 0x1Cu;  // 0042EE16 add esp, 0x1C
    return Ret(c);  // 0042EE19 ret
}

// BroLvl_prologue_ApplyFieldToEntities (00430170): for each entity of an array with the field 0x02D62A20 defined, its value read and passed to the script interface's 0x922520 and 0x922518 (BroLvl_prologue_DynArray_At_Resize)
void BroLvl_prologue_ApplyFieldToEntities(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00430170 push 0xFFFFFFFF
    Push(c, 0x33C055u);  // 00430172 push 0x33C055
    c.eax = R32(c.fs_base);  // 00430177 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043017D push eax
    W32(c.fs_base, c.esp);  // 0043017E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00430185 sub esp, 0x08
    Push(c, c.ebx);  // 00430188 push ebx
    Push(c, c.ebp);  // 00430189 push ebp
    Push(c, c.esi);  // 0043018A push esi
    Push(c, c.edi);  // 0043018B push edi
    c.eax = R32(c.esp + 0x34u);  // 0043018C mov eax, [esp+0x34]
    c.ebx = 0u;  // 00430190 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, c.ebx);  // 00430194 mov [esp+0x20], ebx
    if (ua == ub) goto loc_004302EB;  // 00430198 jz 0x004302EB
    c.edx = R32(c.esp + 0x38u);  // 0043019E mov edx, [esp+0x38]
    c.eax = 0u;  // 004301A2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 004301A6 setnle al
    if (c.eax == c.ebx) goto loc_00430337;  // 004301AB jz 0x00430337
    c.edi = 0x1u;  // 004301B1 mov edi, 0x01
loc_004301B6:
    c.eax = R32(c.esp + 0x38u);  // 004301B6 mov eax, [esp+0x38]
    c.ebp = c.edi - 0x1u;  // 004301BA lea ebp, [edi-0x01]
    if (c.ebp < c.eax) {  // 004301BF jnb 0x004301CA
        c.eax = R32(c.esp + 0x30u);  // 004301C1 mov eax, [esp+0x30]
        c.esi = c.ebx + c.eax * 1;  // 004301C5 lea esi, [ebx+eax*1]
        goto loc_004301DF;  // 004301C8 jmp 0x004301DF
    }
    c.ecx = c.edi + 0x3u;  // 004301CA lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 004301CD push ecx
    Push(c, c.edi);  // 004301CE push edi
    c.ecx = c.esp + 0x38u;  // 004301CF lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x004301D8);  // 004301D3 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 004301D8 mov edx, [esp+0x30]
    c.esi = c.ebx + c.edx * 1;  // 004301DC lea esi, [ebx+edx*1]
loc_004301DF:
    c.eax = R32(c.esi);  // 004301DF mov eax, [esi]
    Push(c, c.eax);  // 004301E1 push eax
    CallAt(c, R32(0x922220u), 0x004301E8);  // 004301E2 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 004301E8 add esp, 0x04
    if (c.eax != 0) goto loc_004302CF;  // 004301ED jnz 0x004302CF
    if (c.ebp >= R32(c.esp + 0x38u)) {  // 004301F7 jb 0x0043020E
        c.eax = c.edi + 0x3u;  // 004301F9 lea eax, [edi+0x03]
        Push(c, c.eax);  // 004301FC push eax
        Push(c, c.edi);  // 004301FD push edi
        c.ecx = c.esp + 0x38u;  // 004301FE lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x00430207);  // 00430202 call 0x00015A90
        c.ecx = R32(c.esp + 0x30u);  // 00430207 mov ecx, [esp+0x30]
        c.esi = c.ebx + c.ecx * 1;  // 0043020B lea esi, [ebx+ecx*1]
    }
    c.eax = R32(c.esi);  // 0043020E mov eax, [esi]
    Push(c, c.eax);  // 00430210 push eax
    CallAt(c, R32(0x92221Cu), 0x00430217);  // 00430211 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 00430217 add esp, 0x04
    if (c.eax != 0) goto loc_004302CF;  // 0043021C jnz 0x004302CF
    if (c.ebp >= R32(c.esp + 0x38u)) {  // 00430226 jb 0x0043023D
        c.edx = c.edi + 0x3u;  // 00430228 lea edx, [edi+0x03]
        Push(c, c.edx);  // 0043022B push edx
        Push(c, c.edi);  // 0043022C push edi
        c.ecx = c.esp + 0x38u;  // 0043022D lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x00430236);  // 00430231 call 0x00015A90
        c.eax = R32(c.esp + 0x30u);  // 00430236 mov eax, [esp+0x30]
        c.esi = c.ebx + c.eax * 1;  // 0043023A lea esi, [ebx+eax*1]
    }
    Push(c, c.ecx);  // 0043023D push ecx
    c.ecx = R32(c.esi);  // 0043023E mov ecx, [esi]
    c.eax = c.esp;  // 00430240 mov eax, esp
    c.edx = c.esp + 0x17u;  // 00430242 lea edx, [esp+0x17]
    W32(c.esp + 0x18u, c.esp);  // 00430246 mov [esp+0x18], esp
    Push(c, c.edx);  // 0043024A push edx
    W32(c.eax, c.ecx);  // 0043024B mov [eax], ecx
    CallAt(c, 0x00191380, 0x00430252);  // 0043024D call 0x00191380
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00430252 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00430254 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_004302A6;  // 00430259 jz 0x004302A6
    if (c.ebp >= R32(c.esp + 0x38u)) {  // 0043025F jb 0x00430276
        c.eax = c.edi + 0x3u;  // 00430261 lea eax, [edi+0x03]
        Push(c, c.eax);  // 00430264 push eax
        Push(c, c.edi);  // 00430265 push edi
        c.ecx = c.esp + 0x38u;  // 00430266 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x0043026F);  // 0043026A call 0x00015A90
        c.ecx = R32(c.esp + 0x30u);  // 0043026F mov ecx, [esp+0x30]
        c.esi = c.ebx + c.ecx * 1;  // 00430273 lea esi, [ebx+ecx*1]
    }
    c.edx = R32(c.esi);  // 00430276 mov edx, [esi]
    Push(c, c.ecx);  // 00430278 push ecx
    c.eax = c.esp;  // 00430279 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0043027B mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0043027F mov [eax], edx
    CallAt(c, 0x00191340, 0x00430286);  // 00430281 call 0x00191340
    c.ecx = R32(c.eax);  // 00430286 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00430288 add esp, 0x04
    if (c.ecx == 0) goto loc_004302A6;  // 0043028D jz 0x004302A6
    Push(c, c.ebp);  // 0043028F push ebp
    c.ecx = c.esp + 0x34u;  // 00430290 lea ecx, [esp+0x34]
    CallAt(c, 0x0045CB70, 0x00430299);  // 00430294 call 0x0045CB70
    c.eax = R32(c.eax);  // 00430299 mov eax, [eax]
    Push(c, 0x0u);  // 0043029B push 0x00
    Push(c, c.eax);  // 0043029D push eax
    CallAt(c, R32(0x922520u), 0x004302A4);  // 0043029E call [0x00922520]
    goto loc_004302CC;  // 004302A4 jmp 0x004302CC
loc_004302A6:
    if (c.ebp >= R32(c.esp + 0x38u)) {  // 004302AA jb 0x004302C1
        c.eax = c.edi + 0x3u;  // 004302AC lea eax, [edi+0x03]
        Push(c, c.eax);  // 004302AF push eax
        Push(c, c.edi);  // 004302B0 push edi
        c.ecx = c.esp + 0x38u;  // 004302B1 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x004302BA);  // 004302B5 call 0x00015A90
        c.ecx = R32(c.esp + 0x30u);  // 004302BA mov ecx, [esp+0x30]
        c.esi = c.ebx + c.ecx * 1;  // 004302BE lea esi, [ebx+ecx*1]
    }
    c.esi = R32(c.esi);  // 004302C1 mov esi, [esi]
    Push(c, 0x0u);  // 004302C3 push 0x00
    Push(c, c.esi);  // 004302C5 push esi
    CallAt(c, R32(0x922518u), 0x004302CC);  // 004302C6 call [0x00922518]
loc_004302CC:
    c.esp = c.esp + 0x8u;  // 004302CC add esp, 0x08
loc_004302CF:
    c.esi = R32(c.esp + 0x38u);  // 004302CF mov esi, [esp+0x38]
    c.edi = c.edi + 1u;  // 004302D3 inc edi
    c.eax = 0u;  // 004302D4 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 004302D6 add ebx, 0x04
    c.edx = c.edi - 0x1u;  // 004302D9 lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.esi)) ? 1u : 0u);  // 004302DE setl al
    if (c.eax != 0) goto loc_004301B6;  // 004302E3 jnz 0x004301B6
    goto loc_00430337;  // 004302E9 jmp 0x00430337
loc_004302EB:
    c.esi = R32(c.esp + 0x2Cu);  // 004302EB mov esi, [esp+0x2C]
    Push(c, c.ecx);  // 004302EF push ecx
    c.eax = c.esp;  // 004302F0 mov eax, esp
    W32(c.eax, c.esi);  // 004302F2 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 004302F4 lea eax, [esp+0x17]
    W32(c.esp + 0x18u, c.esp);  // 004302F8 mov [esp+0x18], esp
    Push(c, c.eax);  // 004302FC push eax
    CallAt(c, 0x00191380, 0x00430302);  // 004302FD call 0x00191380
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00430302 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00430304 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0043032C;  // 00430309 jz 0x0043032C
    Push(c, c.ecx);  // 0043030B push ecx
    c.eax = c.esp;  // 0043030C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0043030E mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00430312 mov [eax], esi
    CallAt(c, 0x00191340, 0x00430319);  // 00430314 call 0x00191340
    c.ecx = R32(c.eax);  // 00430319 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0043031B add esp, 0x04
    if (c.ecx == c.ebx) goto loc_0043032C;  // 00430320 jz 0x0043032C
    Push(c, c.ebx);  // 00430322 push ebx
    Push(c, c.esi);  // 00430323 push esi
    CallAt(c, R32(0x922520u), 0x0043032A);  // 00430324 call [0x00922520]
    goto loc_00430334;  // 0043032A jmp 0x00430334
loc_0043032C:
    Push(c, c.ebx);  // 0043032C push ebx
    Push(c, c.esi);  // 0043032D push esi
    CallAt(c, R32(0x922518u), 0x00430334);  // 0043032E call [0x00922518]
loc_00430334:
    c.esp = c.esp + 0x8u;  // 00430334 add esp, 0x08
loc_00430337:
    c.eax = R32(c.esp + 0x30u);  // 00430337 mov eax, [esp+0x30]
    ua = c.eax;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0043033D mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != 0) {  // 00430345 jz 0x00430350
        Push(c, c.eax);  // 00430347 push eax
        CallAt(c, 0x002F5E10, 0x0043034D);  // 00430348 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0043034D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 00430350 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00430354 pop edi
    c.esi = Pop(c);  // 00430355 pop esi
    c.ebp = Pop(c);  // 00430356 pop ebp
    W32(c.fs_base, c.ecx);  // 00430357 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0043035E pop ebx
    c.esp = c.esp + 0x14u;  // 0043035F add esp, 0x14
    return Ret(c);  // 00430362 ret
}

// BroLvl_prologue_StartThreadsOnArgs (004309B0): the argument entities read (Scr_GetArgStrings), 0x922230 on each and a thread started on each (0x922928, 0x92216C)
void BroLvl_prologue_StartThreadsOnArgs(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004309B0 push 0xFFFFFFFF
    Push(c, 0x33C084u);  // 004309B2 push 0x33C084
    c.eax = R32(c.fs_base);  // 004309B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004309BD push eax
    W32(c.fs_base, c.esp);  // 004309BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004309C5 sub esp, 0x14
    Push(c, c.ebx);  // 004309C8 push ebx
    Push(c, c.esi);  // 004309C9 push esi
    Push(c, c.edi);  // 004309CA push edi
    c.ebx = 0u;  // 004309CB xor ebx, ebx
    W32(c.esp + 0x28u, c.ebx);  // 004309CD mov [esp+0x28], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004309D1 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 004309D5 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 004309D9 mov [esp+0x1C], ebx
    Push(c, c.ebx);  // 004309DD push ebx
    c.ecx = c.esp + 0x18u;  // 004309DE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004309E2 push ecx
    c.eax = 0xD786B4Cu;  // 004309E3 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004309E8 push eax
    c.edx = c.esp + 0x40u;  // 004309E9 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004309ED push edx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 004309EE mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x004309F8);  // 004309F3 call 0x0011F5D0
    c.eax = R32(c.esp + 0x2Cu);  // 004309F8 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 004309FC add esp, 0x10
    if (c.eax == c.ebx) goto loc_00430AC6;  // 00430A01 jz 0x00430AC6
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00430A07 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 00430A0D subss xmm0, [esp+0x38]
    c.ecx = 0u;  // 00430A13 xor ecx, ecx
    c.esi = 0u;  // 00430A15 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00430A19 setnle cl
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00430A1C movss [esp+0x3C], xmm0
    c.eax = c.ecx;  // 00430A22 mov eax, ecx
    if (c.eax == c.ebx) goto loc_00430AC6;  // 00430A26 jz 0x00430AC6
    c.edx = R32(c.esp + 0x38u);  // 00430A2C mov edx, [esp+0x38]
    W32(c.esp + 0xCu, c.edx);  // 00430A30 mov [esp+0x0C], edx
loc_00430A34:
    c.eax = R32(c.esp + 0x3Cu);  // 00430A34 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 00430A38 push eax
    CallAt(c, R32(0x922230u), 0x00430A3F);  // 00430A39 call [0x00922230]
    x87_push(c, double(F(c.esp + 0x10u)));  // 00430A3F fld [esp+0x10]
    c.eax = R32(c.esp + 0x20u);  // 00430A43 mov eax, [esp+0x20]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00430A47 fadd st0, st1
    c.esp = c.esp + 0x4u;  // 00430A49 add esp, 0x04
    ua = c.esi; ub = c.eax;
    FstpF(c, c.esp + 0x10u);  // 00430A4E fstp [esp+0x10]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00430A52 fstp st0
    if (ua < ub) {  // 00430A54 jnb 0x00430A5F
        c.ecx = R32(c.esp + 0x14u);  // 00430A56 mov ecx, [esp+0x14]
        c.eax = c.ecx + c.esi * 4;  // 00430A5A lea eax, [ecx+esi*4]
        goto loc_00430A77;  // 00430A5D jmp 0x00430A77
    }
    c.eax = c.esi + 0x1u;  // 00430A5F lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00430A62 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00430A65 push edx
    Push(c, c.eax);  // 00430A66 push eax
    c.ecx = c.esp + 0x1Cu;  // 00430A67 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00430A70);  // 00430A6B call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 00430A70 mov eax, [esp+0x14]
    c.eax = c.eax + c.esi * 4;  // 00430A74 lea eax, [eax+esi*4]
loc_00430A77:
    c.edi = R32(c.eax);  // 00430A77 mov edi, [eax]
    Push(c, 0x10u);  // 00430A79 push 0x10
    CallAt(c, R32(0x922928u), 0x00430A81);  // 00430A7B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00430A81 add esp, 0x04
    if (c.eax != c.ebx) {  // 00430A86 jz 0x00430AA1
        c.ecx = R32(c.esp + 0x10u);  // 00430A88 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4A70u);  // 00430A8C mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x420740u);  // 00430A92 mov dword ptr [eax+0x04], 0x420740
        W32(c.eax + 0x8u, c.edi);  // 00430A99 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 00430A9C mov [eax+0x0C], ecx
        goto loc_00430AA3;  // 00430A9F jmp 0x00430AA3
    }
    c.eax = 0u;  // 00430AA1 xor eax, eax
loc_00430AA3:
    Push(c, c.ebx);  // 00430AA3 push ebx
    Push(c, c.eax);  // 00430AA4 push eax
    Push(c, c.edi);  // 00430AA5 push edi
    Push(c, c.ebx);  // 00430AA6 push ebx
    Push(c, c.ebx);  // 00430AA7 push ebx
    Push(c, c.ebx);  // 00430AA8 push ebx
    CallAt(c, R32(0x92216Cu), 0x00430AAF);  // 00430AA9 call [0x0092216C]
    c.edx = R32(c.esp + 0x34u);  // 00430AAF mov edx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00430AB3 add esp, 0x18
    c.esi = c.esi + 1u;  // 00430AB6 inc esi
    c.eax = 0u;  // 00430AB7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00430ABB setl al
    if (c.eax != c.ebx) goto loc_00430A34;  // 00430AC0 jnz 0x00430A34
loc_00430AC6:
    c.eax = R32(c.esp + 0x14u);  // 00430AC6 mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00430ACC mov byte ptr [esp+0x28], bl
    if (ua != ub) {  // 00430AD0 jz 0x00430ADB
        Push(c, c.eax);  // 00430AD2 push eax
        CallAt(c, 0x002F5E10, 0x00430AD8);  // 00430AD3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00430AD8 add esp, 0x04
    }
    c.ecx = c.esp + 0x34u;  // 00430ADB lea ecx, [esp+0x34]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00430ADF mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00430AEC);  // 00430AE7 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00430AEC mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00430AF0 pop edi
    c.esi = Pop(c);  // 00430AF1 pop esi
    W32(c.fs_base, c.ecx);  // 00430AF2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00430AF9 pop ebx
    c.esp = c.esp + 0x20u;  // 00430AFA add esp, 0x20
    return Ret(c);  // 00430AFD ret
}

// BroLvl_prologue_CheckAxisAgainstPlayer (00431230): the axis team's entities (0x9223D0 on "axis") each compared with the player (0x921CD0): their positions (0x922B20), 0x922284 and the angles of 0x922BA0 against float limits; in an SEH frame
void BroLvl_prologue_CheckAxisAgainstPlayer(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00431230 push 0xFFFFFFFF
    Push(c, 0x33C19Eu);  // 00431232 push 0x33C19E
    c.eax = R32(c.fs_base);  // 00431237 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043123D push eax
    W32(c.fs_base, c.esp);  // 0043123E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x98u;  // 00431245 sub esp, 0x98
    Push(c, c.ebx);  // 0043124B push ebx
    c.ebx = 0u;  // 0043124C xor ebx, ebx
    Push(c, c.esi);  // 0043124E push esi
    W32(c.esp + 0xCu, c.ebx);  // 0043124F mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00431253 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00431257 mov [esp+0x14], ebx
    Push(c, 0x83208Cu);  // 0043125B push 0x83208C
    c.ecx = c.esp + 0xCu;  // 00431260 lea ecx, [esp+0x0C]
    W32(c.esp + 0xACu, c.ebx);  // 00431264 mov [esp+0xAC], ebx
    CallAt(c, 0x0011EB50, 0x00431270);  // 0043126B call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00431270 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00431274 push eax
    c.ecx = c.esp + 0x10u;  // 00431275 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00431279 push ecx
    W8(c.esp + 0xB0u, uint8_t(0x1u));  // 0043127A mov byte ptr [esp+0xB0], 0x01
    CallAt(c, R32(0x9223D0u), 0x00431288);  // 00431282 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00431288 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0043128B lea ecx, [esp+0x08]
    W8(c.esp + 0xA8u, uint8_t((c.ebx & 0xFF)));  // 0043128F mov byte ptr [esp+0xA8], bl
    CallAt(c, 0x0011D640, 0x0043129B);  // 00431296 call 0x0011D640
    c.edx = R32(c.esp + 0x14u);  // 0043129B mov edx, [esp+0x14]
    c.eax = 0u;  // 0043129F xor eax, eax
    c.esi = 0u;  // 004312A1 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 004312A5 setnle al
    if (c.eax == c.ebx) goto loc_0043146B;  // 004312AA jz 0x0043146B
loc_004312B0:
    c.edx = R32(0x921CD0u);  // 004312B0 mov edx, [0x00921CD0]
    Push(c, c.edx);  // 004312B6 push edx
    c.eax = c.esp + 0x74u;  // 004312B7 lea eax, [esp+0x74]
    Push(c, c.eax);  // 004312BB push eax
    CallAt(c, R32(0x922B20u), 0x004312C2);  // 004312BC call [0x00922B20]
    c.ecx = R32(c.eax);  // 004312C2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004312C4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004312C7 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.eax);  // 004312CA mov [esp+0x44], eax
    c.eax = R32(c.esp + 0x1Cu);  // 004312CE mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 004312D2 add esp, 0x08
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x34u, c.ecx);  // 004312D7 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 004312DB mov [esp+0x38], edx
    if (ua < ub) {  // 004312DF jnb 0x004312EA
        c.ecx = R32(c.esp + 0xCu);  // 004312E1 mov ecx, [esp+0x0C]
        c.eax = c.ecx + c.esi * 4;  // 004312E5 lea eax, [ecx+esi*4]
        goto loc_00431302;  // 004312E8 jmp 0x00431302
    }
    c.eax = c.esi + 0x1u;  // 004312EA lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 004312ED lea edx, [eax+0x03]
    Push(c, c.edx);  // 004312F0 push edx
    Push(c, c.eax);  // 004312F1 push eax
    c.ecx = c.esp + 0x14u;  // 004312F2 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004312FB);  // 004312F6 call 0x00015A90
    c.eax = R32(c.esp + 0xCu);  // 004312FB mov eax, [esp+0x0C]
    c.eax = c.eax + c.esi * 4;  // 004312FF lea eax, [eax+esi*4]
loc_00431302:
    c.ecx = R32(c.eax);  // 00431302 mov ecx, [eax]
    Push(c, c.ecx);  // 00431304 push ecx
    c.edx = c.esp + 0x8Cu;  // 00431305 lea edx, [esp+0x8C]
    Push(c, c.edx);  // 0043130C push edx
    CallAt(c, R32(0x922B20u), 0x00431313);  // 0043130D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00431313 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00431315 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00431318 mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 0043131B mov [esp+0x2C], ecx
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 0043131F movss xmm2, dword ptr [esp+0x2C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x3Cu);  // 00431325 subss xmm2, [esp+0x3C]
    W32(c.esp + 0x30u, c.edx);  // 0043132B mov [esp+0x30], edx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0043132F movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x40u);  // 00431335 subss xmm1, [esp+0x40]
    W32(c.esp + 0x34u, c.eax);  // 0043133B mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0043133F movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);  // 00431345 subss xmm0, [esp+0x44]
    c.ecx = c.esp + 0x48u;  // 0043134B lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0043134F push ecx
    c.edx = c.esp + 0x24u;  // 00431350 lea edx, [esp+0x24]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00431354 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0043135A movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 00431362 push edx
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 00431363 movss [esp+0x50], xmm2
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00431369 movss [esp+0x54], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0043136F movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00431375 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0043137B movss [esp+0x30], xmm0
    CallAt(c, R32(0x922284u), 0x00431387);  // 00431381 call [0x00922284]
    c.eax = R32(c.esp + 0x28u);  // 00431387 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 0043138B mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 0043138F mov edx, [esp+0x30]
    W32(c.esp + 0x74u, c.eax);  // 00431393 mov [esp+0x74], eax
    c.eax = R32(0x921CD0u);  // 00431397 mov eax, [0x00921CD0]
    W32(c.esp + 0x78u, c.ecx);  // 0043139C mov [esp+0x78], ecx
    Push(c, c.eax);  // 004313A0 push eax
    c.ecx = c.esp + 0x90u;  // 004313A1 lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 004313A8 push ecx
    W32(c.esp + 0x84u, c.edx);  // 004313A9 mov [esp+0x84], edx
    CallAt(c, R32(0x922BA0u), 0x004313B6);  // 004313B0 call [0x00922BA0]
    c.edx = R32(c.eax);  // 004313B6 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 004313B8 mov ecx, [eax+0x04]
    W32(c.esp + 0x74u, c.ecx);  // 004313BB mov [esp+0x74], ecx
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 004313BF movss xmm0, dword ptr [esp+0x74]
    W32(c.esp + 0x70u, c.edx);  // 004313C5 mov [esp+0x70], edx
    c.edx = R32(c.eax + 0x8u);  // 004313C9 mov edx, [eax+0x08]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004313CC movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 004313D2 mov eax, [esp+0x20]
    c.xmm[0] = X86Xmm{};  // 004313D6 xorps xmm0, xmm0
    c.esp = c.esp + 0x18u;  // 004313D9 add esp, 0x18
    W32(c.esp + 0x30u, c.eax);  // 004313DC mov [esp+0x30], eax
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x30u);
    W32(c.esp + 0x60u, c.edx);  // 004313E5 mov [esp+0x60], edx
    if (fa > fb) {  // 004313E9 jbe 0x004313F2
        c.eax = 0x1u;  // 004313EB mov eax, 0x01
        goto loc_004313F4;  // 004313F0 jmp 0x004313F4
    }
    c.eax = 0u;  // 004313F2 xor eax, eax
loc_004313F4:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 004313F4 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004313FB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004313FF jnp 0x00431441
        c.ecx = R32(0x921CD0u);  // 00431401 mov ecx, [0x00921CD0]
        Push(c, c.ecx);  // 00431407 push ecx
        c.edx = c.esp + 0x98u;  // 00431408 lea edx, [esp+0x98]
        Push(c, c.edx);  // 0043140F push edx
        CallAt(c, R32(0x922BA0u), 0x00431416);  // 00431410 call [0x00922BA0]
        c.edx = R32(c.eax + 0x4u);  // 00431416 mov edx, [eax+0x04]
        c.ecx = R32(c.eax);  // 00431419 mov ecx, [eax]
        c.eax = R32(c.eax + 0x8u);  // 0043141B mov eax, [eax+0x08]
        W32(c.esp + 0x58u, c.edx);  // 0043141E mov [esp+0x58], edx
        LoadSS(c, 0, R32(c.esp + 0x58u));  // 00431422 movss xmm0, dword ptr [esp+0x58]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBCCu));  // 00431428 addss xmm0, [0x0083EBCC]
        c.esp = c.esp + 0x8u;  // 00431430 add esp, 0x08
        W32(c.esp + 0x4Cu, c.ecx);  // 00431433 mov [esp+0x4C], ecx
        W32(c.esp + 0x54u, c.eax);  // 00431437 mov [esp+0x54], eax
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0043143B movss [esp+0x08], xmm0
    }
    x87_push(c, double(F(c.esp + 0x68u)));  // 00431441 fld [esp+0x68]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00431445 fsub [esp+0x08]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00431449 fabs
    x87_push(c, double(F(0x83ECE8u)));  // 0043144B fld [0x0083ECE8]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00431451 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00431453 fstp st0
    if (da > db) goto loc_004314A9;  // 00431455 jnbe 0x004314A9
    c.edx = R32(c.esp + 0x14u);  // 00431457 mov edx, [esp+0x14]
    c.esi = c.esi + 1u;  // 0043145B inc esi
    c.eax = 0u;  // 0043145C xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00431460 setl al
    if (c.eax != c.ebx) goto loc_004312B0;  // 00431465 jnz 0x004312B0
loc_0043146B:
    c.esi = R32(c.esp + 0xB0u);  // 0043146B mov esi, [esp+0xB0]
    c.eax = R32(c.esp + 0xCu);  // 00431472 mov eax, [esp+0x0C]
    W32(c.esi, c.ebx);  // 00431476 mov [esi], ebx
loc_00431478:
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0xA8u, 0xFFFFFFFFu);  // 0043147A mov dword ptr [esp+0xA8], 0xFFFFFFFF
    if (ua != ub) {  // 00431485 jz 0x00431490
        Push(c, c.eax);  // 00431487 push eax
        CallAt(c, 0x002F5E10, 0x0043148D);  // 00431488 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0043148D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xA0u);  // 00431490 mov ecx, [esp+0xA0]
    c.eax = c.esi;  // 00431497 mov eax, esi
    c.esi = Pop(c);  // 00431499 pop esi
    c.ebx = Pop(c);  // 0043149A pop ebx
    W32(c.fs_base, c.ecx);  // 0043149B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xA4u;  // 004314A2 add esp, 0xA4
    return Ret(c);  // 004314A8 ret
loc_004314A9:
    if (c.esi >= R32(c.esp + 0x14u)) {  // 004314AD jb 0x004314C0
        c.ecx = c.esi + 0x4u;  // 004314AF lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004314B2 push ecx
        c.edx = c.esi + 0x1u;  // 004314B3 lea edx, [esi+0x01]
        Push(c, c.edx);  // 004314B6 push edx
        c.ecx = c.esp + 0x14u;  // 004314B7 lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x004314C0);  // 004314BB call 0x00015A90
    }
    c.eax = R32(c.esp + 0xCu);  // 004314C0 mov eax, [esp+0x0C]
    c.ecx = c.eax + c.esi * 4;  // 004314C4 lea ecx, [eax+esi*4]
    c.ecx = R32(c.ecx);  // 004314C7 mov ecx, [ecx]
    c.esi = R32(c.esp + 0xB0u);  // 004314C9 mov esi, [esp+0xB0]
    W32(c.esi, c.ecx);  // 004314D0 mov [esi], ecx
    goto loc_00431478;  // 004314D2 jmp 0x00431478
}

// BroLvl_prologue_TriggerByTargetname (00431600): (name) the entity of that targetname found (0x9221CC); when found, 0x922618 on it and each of its linked entities passed to 0x92268C
void BroLvl_prologue_TriggerByTargetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00431600 push 0xFFFFFFFF
    Push(c, 0x33C1CAu);  // 00431602 push 0x33C1CA
    c.eax = R32(c.fs_base);  // 00431607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043160D push eax
    W32(c.fs_base, c.esp);  // 0043160E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00431615 sub esp, 0x08
    Push(c, 0x82DDA8u);  // 00431618 push 0x82DDA8
    c.ecx = c.esp + 0x4u;  // 0043161D lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0x0u);  // 00431621 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011EB50, 0x0043162E);  // 00431629 call 0x0011EB50
    Push(c, 0x0u);  // 0043162E push 0x00
    Push(c, 0x0u);  // 00431630 push 0x00
    c.eax = c.esp + 0x8u;  // 00431632 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00431636 push eax
    c.ecx = c.esp + 0x28u;  // 00431637 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0043163B push ecx
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0043163C mov byte ptr [esp+0x20], 0x01
    CallAt(c, R32(0x9221CCu), 0x00431647);  // 00431641 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00431647 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.eax);  // 0043164D mov [esp+0x04], eax
    if (ua == ub) {  // 00431651 jnz 0x0043165B
        W32(c.esp + 0x4u, 0x0u);  // 00431653 mov dword ptr [esp+0x04], 0x00
    }
    Push(c, c.esi);  // 0043165B push esi
    c.ecx = c.esp + 0x4u;  // 0043165C lea ecx, [esp+0x04]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00431660 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0043166A);  // 00431665 call 0x0011D640
    c.eax = R32(0x921CD0u);  // 0043166A mov eax, [0x00921CD0]
    c.edx = c.esp + 0x8u;  // 0043166F lea edx, [esp+0x08]
    Push(c, c.edx);  // 00431673 push edx
    Push(c, c.eax);  // 00431674 push eax
    CallAt(c, R32(0x922618u), 0x0043167B);  // 00431675 call [0x00922618]
    c.ecx = R32(0x921CBCu);  // 0043167B mov ecx, [0x00921CBC]
    c.eax = R32(c.ecx + 0x888u);  // 00431681 mov eax, [ecx+0x888]
    c.edx = 0u;  // 00431687 xor edx, edx
    c.esp = c.esp + 0x8u;  // 00431689 add esp, 0x08
    c.esi = 0u;  // 0043168C xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00431690 setnle dl
    c.eax = c.edx;  // 00431693 mov eax, edx
    if (c.eax == 0) goto loc_004316F9;  // 00431697 jz 0x004316F9
    Push(c, c.edi);  // 00431699 push edi
    c.ebx = c.ebx;  // 0043169A lea ebx, [ebx]
loc_004316A0:
    c.eax = R32(c.ecx + 0x888u);  // 004316A0 mov eax, [ecx+0x888]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x880u;  // 004316A8 lea edi, [ecx+0x880]
    if (ua < ub) {  // 004316AE jnb 0x004316B7
        c.eax = R32(c.edi);  // 004316B0 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 004316B2 lea eax, [eax+esi*4]
        goto loc_004316CB;  // 004316B5 jmp 0x004316CB
    }
    c.eax = c.esi + 0x1u;  // 004316B7 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004316BA lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004316BD push ecx
    Push(c, c.eax);  // 004316BE push eax
    c.ecx = c.edi;  // 004316BF mov ecx, edi
    CallAt(c, 0x00015A90, 0x004316C6);  // 004316C1 call 0x00015A90
    c.edx = R32(c.edi);  // 004316C6 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 004316C8 lea eax, [edx+esi*4]
loc_004316CB:
    c.ecx = R32(0x921CD0u);  // 004316CB mov ecx, [0x00921CD0]
    c.eax = R32(c.eax);  // 004316D1 mov eax, [eax]
    Push(c, c.ecx);  // 004316D3 push ecx
    Push(c, c.eax);  // 004316D4 push eax
    CallAt(c, R32(0x92268Cu), 0x004316DB);  // 004316D5 call [0x0092268C]
    c.ecx = R32(0x921CBCu);  // 004316DB mov ecx, [0x00921CBC]
    c.eax = R32(c.ecx + 0x888u);  // 004316E1 mov eax, [ecx+0x888]
    c.esp = c.esp + 0x8u;  // 004316E7 add esp, 0x08
    c.edx = 0u;  // 004316EA xor edx, edx
    c.esi = c.esi + 1u;  // 004316EC inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004316EF setl dl
    c.eax = c.edx;  // 004316F2 mov eax, edx
    if (c.eax != 0) goto loc_004316A0;  // 004316F6 jnz 0x004316A0
    c.edi = Pop(c);  // 004316F8 pop edi
loc_004316F9:
    c.ecx = c.esp + 0x20u;  // 004316F9 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004316FD mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0043170A);  // 00431705 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0043170A mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 0043170E pop esi
    W32(c.fs_base, c.ecx);  // 0043170F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00431716 add esp, 0x14
    return Ret(c);  // 00431719 ret
}

// DynArray_Shuffle12_PROLOGUE (00431720): (array of 12-byte entries) shuffled: for each index i a random index (0x92222C) and the entries at i and there swapped (DynArray_Reserve12_PROLOGUE grows it when short)
void DynArray_Shuffle12_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 00431720 sub esp, 0x10
    Push(c, c.esi);  // 00431723 push esi
    c.esi = R32(c.esp + 0x18u);  // 00431724 mov esi, [esp+0x18]
    c.eax = R32(c.esi + 0x8u);  // 00431728 mov eax, [esi+0x08]
    if (int32_t(c.eax) <= 0) goto loc_00431834;  // 0043172D jle 0x00431834
    Push(c, c.ebx);  // 00431733 push ebx
    Push(c, c.ebp);  // 00431734 push ebp
    c.ebx = 0u;  // 00431735 xor ebx, ebx
    Push(c, c.edi);  // 00431737 push edi
    W32(c.esp + 0x24u, c.ebx);  // 00431738 mov [esp+0x24], ebx
    c.ebp = 0x1u;  // 0043173C mov ebp, 0x01
    goto loc_00431747;  // 00431741 jmp 0x00431747
loc_00431743:
    c.ebx = R32(c.esp + 0x24u);  // 00431743 mov ebx, [esp+0x24]
loc_00431747:
    Push(c, c.eax);  // 00431747 push eax
    CallAt(c, R32(0x92222Cu), 0x0043174E);  // 00431748 call [0x0092222C]
    c.ecx = R32(c.esi + 0x8u);  // 0043174E mov ecx, [esi+0x08]
    c.edi = c.eax;  // 00431751 mov edi, eax
    c.eax = c.ebp - 0x1u;  // 00431753 lea eax, [ebp-0x01]
    c.esp = c.esp + 0x4u;  // 00431756 add esp, 0x04
    if (c.eax >= c.ecx) {  // 0043175B jb 0x00431769
        c.eax = c.ebp + 0x3u;  // 0043175D lea eax, [ebp+0x03]
        Push(c, c.eax);  // 00431760 push eax
        Push(c, c.ebp);  // 00431761 push ebp
        c.ecx = c.esi;  // 00431762 mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x00431769);  // 00431764 call 0x0045CDE0
    }
    c.eax = R32(c.esi);  // 00431769 mov eax, [esi]
    c.edx = R32(c.ebx + c.eax * 1);  // 0043176B mov edx, [ebx+eax*1]
    c.ecx = c.ebx + c.eax * 1;  // 0043176E lea ecx, [ebx+eax*1]
    W32(c.esp + 0x14u, c.edx);  // 00431771 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x4u);  // 00431775 mov edx, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 00431778 mov ecx, [ecx+0x08]
    W32(c.esp + 0x1Cu, c.ecx);  // 0043177B mov [esp+0x1C], ecx
    ua = c.edi; ub = R32(c.esi + 0x8u);
    W32(c.esp + 0x18u, c.edx);  // 00431782 mov [esp+0x18], edx
    if (ua < ub) {  // 00431786 jnb 0x00431797
        c.ebx = c.edi + c.edi * 2;  // 00431788 lea ebx, [edi+edi*2]
        c.ebx = c.ebx << 2u;  // 0043178B shl ebx, 0x02
        c.ecx = c.ebx + c.eax * 1;  // 0043178E lea ecx, [ebx+eax*1]
        W32(c.esp + 0x10u, c.ecx);  // 00431791 mov [esp+0x10], ecx
        goto loc_004317B5;  // 00431795 jmp 0x004317B5
    }
    c.edx = c.edi + 0x4u;  // 00431797 lea edx, [edi+0x04]
    Push(c, c.edx);  // 0043179A push edx
    c.eax = c.edi + 0x1u;  // 0043179B lea eax, [edi+0x01]
    Push(c, c.eax);  // 0043179E push eax
    c.ecx = c.esi;  // 0043179F mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x004317A6);  // 004317A1 call 0x0045CDE0
    c.eax = R32(c.esi);  // 004317A6 mov eax, [esi]
    c.ebx = c.edi + c.edi * 2;  // 004317A8 lea ebx, [edi+edi*2]
    c.ebx = c.ebx << 2u;  // 004317AB shl ebx, 0x02
    c.ecx = c.ebx + c.eax * 1;  // 004317AE lea ecx, [ebx+eax*1]
    W32(c.esp + 0x10u, c.ecx);  // 004317B1 mov [esp+0x10], ecx
loc_004317B5:
    c.edx = c.ebp - 0x1u;  // 004317B5 lea edx, [ebp-0x01]
    if (c.edx < R32(c.esi + 0x8u)) {  // 004317BB jnb 0x004317C5
        c.edx = R32(c.esp + 0x24u);  // 004317BD mov edx, [esp+0x24]
        c.eax = c.eax + c.edx;  // 004317C1 add eax, edx
        goto loc_004317DD;  // 004317C3 jmp 0x004317DD
    }
    c.eax = c.ebp + 0x3u;  // 004317C5 lea eax, [ebp+0x03]
    Push(c, c.eax);  // 004317C8 push eax
    Push(c, c.ebp);  // 004317C9 push ebp
    c.ecx = c.esi;  // 004317CA mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x004317D1);  // 004317CC call 0x0045CDE0
    c.ecx = R32(c.esp + 0x24u);  // 004317D1 mov ecx, [esp+0x24]
    c.eax = R32(c.esi);  // 004317D5 mov eax, [esi]
    c.eax = c.eax + c.ecx;  // 004317D7 add eax, ecx
    c.ecx = R32(c.esp + 0x10u);  // 004317D9 mov ecx, [esp+0x10]
loc_004317DD:
    c.edx = R32(c.ecx);  // 004317DD mov edx, [ecx]
    W32(c.eax, c.edx);  // 004317DF mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 004317E1 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 004317E4 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 004317E7 mov ecx, [ecx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 004317EA mov [eax+0x08], ecx
    if (c.edi >= R32(c.esi + 0x8u)) {  // 004317F0 jb 0x004317FF
        c.edx = c.edi + 0x4u;  // 004317F2 lea edx, [edi+0x04]
        Push(c, c.edx);  // 004317F5 push edx
        c.edi = c.edi + 1u;  // 004317F6 inc edi
        Push(c, c.edi);  // 004317F7 push edi
        c.ecx = c.esi;  // 004317F8 mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x004317FF);  // 004317FA call 0x0045CDE0
    }
    c.eax = R32(c.esi);  // 004317FF mov eax, [esi]
    c.ecx = R32(c.esp + 0x14u);  // 00431801 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x18u);  // 00431805 mov edx, [esp+0x18]
    c.eax = c.eax + c.ebx;  // 00431809 add eax, ebx
    W32(c.eax, c.ecx);  // 0043180B mov [eax], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0043180D mov ecx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edx);  // 00431811 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x24u);  // 00431814 mov edx, [esp+0x24]
    c.edx = c.edx + 0xCu;  // 00431818 add edx, 0x0C
    c.ebp = c.ebp + 1u;  // 0043181B inc ebp
    W32(c.eax + 0x8u, c.ecx);  // 0043181C mov [eax+0x08], ecx
    c.eax = R32(c.esi + 0x8u);  // 0043181F mov eax, [esi+0x08]
    W32(c.esp + 0x24u, c.edx);  // 00431822 mov [esp+0x24], edx
    c.edx = c.ebp - 0x1u;  // 00431826 lea edx, [ebp-0x01]
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_00431743;  // 0043182B jl 0x00431743
    c.edi = Pop(c);  // 00431831 pop edi
    c.ebp = Pop(c);  // 00431832 pop ebp
    c.ebx = Pop(c);  // 00431833 pop ebx
loc_00431834:
    c.esi = Pop(c);  // 00431834 pop esi
    c.esp = c.esp + 0x10u;  // 00431835 add esp, 0x10
    return Ret(c);  // 00431838 ret
}

// BroLvl_prologue_NearestAllyLine (00432010): of the allies team (0x9223D0 on "allies") the one nearest the player (0x921CD0) by 0x92226C within the float at 0x83EE84 picked, and 0x92220C called on it with the key 0xFACA5D86
void BroLvl_prologue_NearestAllyLine(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00432010 push 0xFFFFFFFF
    Push(c, 0x33C238u);  // 00432012 push 0x33C238
    c.eax = R32(c.fs_base);  // 00432017 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043201D push eax
    W32(c.fs_base, c.esp);  // 0043201E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 00432025 sub esp, 0x48
    LoadSS(c, 0, R32(0x83EE84u));  // 00432028 movss xmm0, dword ptr [0x0083EE84]
    Push(c, c.ebx);  // 00432030 push ebx
    c.ebx = 0u;  // 00432031 xor ebx, ebx
    Push(c, c.esi);  // 00432033 push esi
    Push(c, c.edi);  // 00432034 push edi
    c.edi = R32(0x922EC0u);  // 00432035 mov edi, [0x00922EC0]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0043203B movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.ebx);  // 00432041 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00432045 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00432049 mov [esp+0x20], ebx
    Push(c, 0x832084u);  // 0043204D push 0x832084
    c.ecx = c.esp + 0x14u;  // 00432052 lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.ebx);  // 00432056 mov [esp+0x60], ebx
    CallAt(c, 0x0011EB50, 0x0043205F);  // 0043205A call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0043205F lea eax, [esp+0x10]
    Push(c, c.eax);  // 00432063 push eax
    c.ecx = c.esp + 0x1Cu;  // 00432064 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00432068 push ecx
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 00432069 mov byte ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9223D0u), 0x00432074);  // 0043206E call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00432074 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00432077 lea ecx, [esp+0x10]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0043207B mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x00432084);  // 0043207F call 0x0011D640
    c.edx = R32(c.esp + 0x20u);  // 00432084 mov edx, [esp+0x20]
    c.eax = 0u;  // 00432088 xor eax, eax
    c.esi = 0u;  // 0043208A xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 0043208E setnle al
    if (c.eax == c.ebx) goto loc_00432160;  // 00432093 jz 0x00432160
    c.edx = R32(c.esp + 0x14u);  // 00432099 mov edx, [esp+0x14]
    W32(c.esp + 0x14u, c.edx);  // 0043209D mov [esp+0x14], edx
loc_004320A1:
    c.eax = R32(0x921CD0u);  // 004320A1 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 004320A6 push eax
    c.ecx = c.esp + 0x40u;  // 004320A7 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 004320AB push ecx
    CallAt(c, R32(0x922B20u), 0x004320B2);  // 004320AC call [0x00922B20]
    c.edx = R32(c.eax);  // 004320B2 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 004320B4 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004320B8 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 004320BB mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 004320BF mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x28u);  // 004320C2 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 004320C6 add esp, 0x08
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x2Cu, c.edx);  // 004320CB mov [esp+0x2C], edx
    if (ua < ub) {  // 004320CF jnb 0x004320DA
        c.eax = R32(c.esp + 0x18u);  // 004320D1 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 004320D5 lea eax, [eax+esi*4]
        goto loc_004320F2;  // 004320D8 jmp 0x004320F2
    }
    c.eax = c.esi + 0x1u;  // 004320DA lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004320DD lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004320E0 push ecx
    Push(c, c.eax);  // 004320E1 push eax
    c.ecx = c.esp + 0x20u;  // 004320E2 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004320EB);  // 004320E6 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004320EB mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 004320EF lea eax, [edx+esi*4]
loc_004320F2:
    c.eax = R32(c.eax);  // 004320F2 mov eax, [eax]
    Push(c, c.eax);  // 004320F4 push eax
    c.ecx = c.esp + 0x4Cu;  // 004320F5 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 004320F9 push ecx
    CallAt(c, R32(0x922B20u), 0x00432100);  // 004320FA call [0x00922B20]
    c.edx = R32(c.eax);  // 00432100 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00432102 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00432106 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00432109 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0043210D mov edx, [eax+0x08]
    c.eax = c.esp + 0x2Cu;  // 00432110 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00432114 push eax
    c.ecx = c.esp + 0x3Cu;  // 00432115 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00432119 push ecx
    W32(c.esp + 0x48u, c.edx);  // 0043211A mov [esp+0x48], edx
    CallAt(c, R32(0x92226Cu), 0x00432124);  // 0043211E call [0x0092226C]
    x87_push(c, double(F(c.esp + 0x24u)));  // 00432124 fld [esp+0x24]
    c.esp = c.esp + 0x10u;  // 00432128 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0043212B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0043212D fstp st0
    if (da > db) {  // 0043212F jbe 0x00432138
        c.eax = 0x1u;  // 00432131 mov eax, 0x01
        goto loc_0043213A;  // 00432136 jmp 0x0043213A
    }
    c.eax = 0u;  // 00432138 xor eax, eax
loc_0043213A:
    c.edx = R32(c.esp + 0x20u);  // 0043213A mov edx, [esp+0x20]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0043213E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00432149 lahf
    if (EvenParity((c.eax >> 8) & 0x44u)) c.edi = c.esi;  // 0043214D cmovp edi, esi
    c.esi = c.esi + 1u;  // 00432150 inc esi
    c.eax = 0u;  // 00432151 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00432155 setl al
    if (c.eax != c.ebx) goto loc_004320A1;  // 0043215A jnz 0x004320A1
loc_00432160:
    c.eax = R32(0x921CBCu);  // 00432160 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00432167 jz 0x0043216E
        c.eax = c.eax + 0x4u;  // 00432169 add eax, 0x04
        goto loc_00432170;  // 0043216C jmp 0x00432170
    }
    c.eax = 0u;  // 0043216E xor eax, eax
loc_00432170:
    c.edx = R32(c.eax);  // 00432170 mov edx, [eax]
    Push(c, c.ecx);  // 00432172 push ecx
    c.ecx = c.esp;  // 00432173 mov ecx, esp
    c.eax = c.esp + 0x10u;  // 00432175 lea eax, [esp+0x10]
    W32(c.esp + 0x18u, c.esp);  // 00432179 mov [esp+0x18], esp
    Push(c, c.eax);  // 0043217D push eax
    W32(c.ecx, c.edx);  // 0043217E mov [ecx], edx
    CallAt(c, 0x0041AA00, 0x00432185);  // 00432180 call 0x0041AA00
    c.esp = c.esp + 0x8u;  // 00432185 add esp, 0x08
    ua = R32(c.esp + 0xCu); ub = c.ebx;
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 0043218C mov byte ptr [esp+0x5C], 0x02
    if (ua != ub) {  // 00432191 jz 0x004321C8
        if (c.edi >= R32(c.esp + 0x20u)) {  // 00432197 jb 0x004321AA
            c.edx = c.edi + 0x4u;  // 00432199 lea edx, [edi+0x04]
            Push(c, c.edx);  // 0043219C push edx
            c.eax = c.edi + 0x1u;  // 0043219D lea eax, [edi+0x01]
            Push(c, c.eax);  // 004321A0 push eax
            c.ecx = c.esp + 0x20u;  // 004321A1 lea ecx, [esp+0x20]
            CallAt(c, 0x00015A90, 0x004321AA);  // 004321A5 call 0x00015A90
        }
        c.ecx = R32(c.esp + 0x18u);  // 004321AA mov ecx, [esp+0x18]
        Push(c, c.ebx);  // 004321AE push ebx
        c.eax = c.ecx + c.edi * 4;  // 004321AF lea eax, [ecx+edi*4]
        c.eax = R32(c.eax);  // 004321B2 mov eax, [eax]
        Push(c, 0xFACA5D86u);  // 004321B4 push 0xFACA5D86
        c.edx = c.esp + 0x14u;  // 004321B9 lea edx, [esp+0x14]
        Push(c, c.edx);  // 004321BD push edx
        Push(c, c.eax);  // 004321BE push eax
        CallAt(c, R32(0x92220Cu), 0x004321C5);  // 004321BF call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 004321C5 add esp, 0x10
    }
    c.ecx = c.esp + 0xCu;  // 004321C8 lea ecx, [esp+0x0C]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 004321CC mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x004321D5);  // 004321D0 call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 004321D5 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 004321DB mov dword ptr [esp+0x5C], 0xFFFFFFFF
    if (ua != ub) {  // 004321E3 jz 0x004321EE
        Push(c, c.eax);  // 004321E5 push eax
        CallAt(c, 0x002F5E10, 0x004321EB);  // 004321E6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004321EB add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x54u);  // 004321EE mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 004321F2 pop edi
    c.esi = Pop(c);  // 004321F3 pop esi
    W32(c.fs_base, c.ecx);  // 004321F4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004321FB pop ebx
    c.esp = c.esp + 0x54u;  // 004321FC add esp, 0x54
    return Ret(c);  // 004321FF ret
}

// BroLvl_prologue_Event1JeepAndAA_PanzerIV (00432960): the tail of BroLvl_prologue_Event1JeepAndAA: the argument entities read and each named PanzerIV (ScrNative_CallWithString3EB0); 0x9224A0 first
void BroLvl_prologue_Event1JeepAndAA_PanzerIV(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00432960 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00432966 push 0xFFFFFFFF
    Push(c, 0x33C2CCu);  // 00432968 push 0x33C2CC
    Push(c, c.eax);  // 0043296D push eax
    c.eax = R32(0x921CBCu);  // 0043296E mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 00432973 mov fs:[0x00000000], esp
    c.eax = R32(c.eax + 0x864u);  // 0043297A mov eax, [eax+0x864]
    c.esp = c.esp - 0x14u;  // 00432980 sub esp, 0x14
    Push(c, c.ebx);  // 00432983 push ebx
    Push(c, c.esi);  // 00432984 push esi
    Push(c, c.eax);  // 00432985 push eax
    CallAt(c, R32(0x9224A0u), 0x0043298C);  // 00432986 call [0x009224A0]
    c.esp = c.esp + 0x4u;  // 0043298C add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00432A66;  // 00432991 jz 0x00432A66
    c.ebx = 0u;  // 00432997 xor ebx, ebx
    W32(c.esp + 0x10u, c.ebx);  // 00432999 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0043299D mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 004329A1 mov [esp+0x18], ebx
    Push(c, 0x7F6638u);  // 004329A5 push 0x7F6638
    c.ecx = c.esp + 0xCu;  // 004329AA lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.ebx);  // 004329AE mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x004329B7);  // 004329B2 call 0x0011EB50
    Push(c, c.ebx);  // 004329B7 push ebx
    c.ecx = c.esp + 0x14u;  // 004329B8 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004329BC push ecx
    c.eax = 0x1FBF2135u;  // 004329BD mov eax, 0x1FBF2135
    Push(c, c.eax);  // 004329C2 push eax
    c.edx = c.esp + 0x14u;  // 004329C3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004329C7 push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 004329C8 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x004329D2);  // 004329CD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004329D2 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004329D5 lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 004329D9 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x004329E2);  // 004329DD call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 004329E2 mov ecx, [esp+0x18]
    c.eax = 0u;  // 004329E6 xor eax, eax
    c.esi = 0u;  // 004329E8 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004329EC setnle al
    if (c.eax == c.ebx) goto loc_00432A4D;  // 004329F1 jz 0x00432A4D
loc_004329F3:
    if (c.esi < c.ecx) {  // 004329F5 jnb 0x00432A00
        c.eax = R32(c.esp + 0x10u);  // 004329F7 mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 004329FB lea eax, [eax+esi*4]
        goto loc_00432A18;  // 004329FE jmp 0x00432A18
    }
    c.eax = c.esi + 0x1u;  // 00432A00 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00432A03 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00432A06 push ecx
    Push(c, c.eax);  // 00432A07 push eax
    c.ecx = c.esp + 0x18u;  // 00432A08 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00432A11);  // 00432A0C call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00432A11 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 00432A15 lea eax, [edx+esi*4]
loc_00432A18:
    c.ecx = R32(0x921CBCu);  // 00432A18 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x864u);  // 00432A1E mov edx, [ecx+0x864]
    c.eax = R32(c.eax);  // 00432A24 mov eax, [eax]
    Push(c, c.edx);  // 00432A26 push edx
    Push(c, c.ecx);  // 00432A27 push ecx
    c.ecx = c.esp;  // 00432A28 mov ecx, esp
    W32(c.ecx, c.eax);  // 00432A2A mov [ecx], eax
    c.ecx = c.esp + 0x14u;  // 00432A2C lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.esp);  // 00432A30 mov [esp+0x10], esp
    Push(c, c.ecx);  // 00432A34 push ecx
    CallAt(c, 0x00133FC0, 0x00432A3A);  // 00432A35 call 0x00133FC0
    c.ecx = R32(c.esp + 0x24u);  // 00432A3A mov ecx, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 00432A3E add esp, 0x0C
    c.esi = c.esi + 1u;  // 00432A41 inc esi
    c.eax = 0u;  // 00432A42 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00432A46 setl al
    if (c.eax != c.ebx) goto loc_004329F3;  // 00432A4B jnz 0x004329F3
loc_00432A4D:
    c.eax = R32(c.esp + 0x10u);  // 00432A4D mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00432A53 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua == ub) goto loc_00432A66;  // 00432A5B jz 0x00432A66
    Push(c, c.eax);  // 00432A5D push eax
    CallAt(c, 0x002F5E10, 0x00432A63);  // 00432A5E call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00432A63 add esp, 0x04
loc_00432A66:
    c.ecx = R32(c.esp + 0x1Cu);  // 00432A66 mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 00432A6A pop esi
    W32(c.fs_base, c.ecx);  // 00432A6B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00432A72 pop ebx
    c.esp = c.esp + 0x20u;  // 00432A73 add esp, 0x20
    return Ret(c);  // 00432A76 ret
}

// BroLvl_prologue_StartEvent1Drones (00432DA0): the event1_drones3d entities read and a drone thread started on them with event1_drones (Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE)
void BroLvl_prologue_StartEvent1Drones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00432DA0 push 0xFFFFFFFF
    Push(c, 0x33C2EEu);  // 00432DA2 push 0x33C2EE
    c.eax = R32(c.fs_base);  // 00432DA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00432DAD push eax
    W32(c.fs_base, c.esp);  // 00432DAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00432DB5 sub esp, 0x24
    Push(c, c.ebx);  // 00432DB8 push ebx
    c.ebx = 0u;  // 00432DB9 xor ebx, ebx
    Push(c, c.esi);  // 00432DBB push esi
    W32(c.esp + 0x20u, c.ebx);  // 00432DBC mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00432DC0 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00432DC4 mov [esp+0x28], ebx
    Push(c, 0x7F6654u);  // 00432DC8 push 0x7F6654
    c.ecx = c.esp + 0x10u;  // 00432DCD lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebx);  // 00432DD1 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x00432DDA);  // 00432DD5 call 0x0011EB50
    Push(c, c.ebx);  // 00432DDA push ebx
    c.ecx = c.esp + 0x24u;  // 00432DDB lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00432DDF push ecx
    c.eax = 0xD786B4Cu;  // 00432DE0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00432DE5 push eax
    c.edx = c.esp + 0x18u;  // 00432DE6 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00432DEA push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 00432DEB mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x00432DF5);  // 00432DF0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00432DF5 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00432DF8 lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00432DFC mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00432E05);  // 00432E00 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00432E05 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00432E0C jz 0x00432E13
        c.esi = c.eax + 0x4u;  // 00432E0E lea esi, [eax+0x04]
        goto loc_00432E15;  // 00432E11 jmp 0x00432E15
    }
    c.esi = 0u;  // 00432E13 xor esi, esi
loc_00432E15:
    Push(c, 0x7F6644u);  // 00432E15 push 0x7F6644
    c.ecx = c.esp + 0x1Cu;  // 00432E1A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00432E23);  // 00432E1E call 0x0011EB50
    LoadSS(c, 0, R32(0x83ECE8u));  // 00432E23 movss xmm0, dword ptr [0x0083ECE8]
    c.ecx = c.esp + 0xBu;  // 00432E2B lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 00432E2F push ecx
    c.edx = c.esp + 0x10u;  // 00432E30 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00432E34 push edx
    c.ecx = c.esp + 0x18u;  // 00432E35 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00432E39 push ecx
    c.edx = c.esp + 0x20u;  // 00432E3A lea edx, [esp+0x20]
    Push(c, c.edx);  // 00432E3E push edx
    Push(c, c.eax);  // 00432E3F push eax
    c.eax = c.esp + 0x34u;  // 00432E40 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00432E44 push eax
    Push(c, c.ecx);  // 00432E45 push ecx
    c.ecx = R32(c.esi);  // 00432E46 mov ecx, [esi]
    c.eax = c.esp;  // 00432E48 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00432E4A mov [esp+0x38], esp
    Push(c, 0x173710u);  // 00432E4E push 0x173710
    Push(c, c.ebx);  // 00432E53 push ebx
    Push(c, c.ebx);  // 00432E54 push ebx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00432E55 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00432E5B movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ebx);  // 00432E63 push ebx
    Push(c, c.ebx);  // 00432E64 push ebx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 00432E65 mov byte ptr [esp+0x64], 0x02
    W8(c.esp + 0x3Bu, uint8_t((c.ebx & 0xFF)));  // 00432E6A mov byte ptr [esp+0x3B], bl
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00432E6E movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.ebx);  // 00432E74 mov [esp+0x44], ebx
    W32(c.eax, c.ecx);  // 00432E78 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00432E7F);  // 00432E7A call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00432E7F add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 00432E82 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00432E86 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00432E8F);  // 00432E8A call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 00432E8F mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00432E95 mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 00432E9D jz 0x00432EA8
        Push(c, c.eax);  // 00432E9F push eax
        CallAt(c, 0x002F5E10, 0x00432EA5);  // 00432EA0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00432EA5 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 00432EA8 mov ecx, [esp+0x2C]
    c.esi = Pop(c);  // 00432EAC pop esi
    W32(c.fs_base, c.ecx);  // 00432EAD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00432EB4 pop ebx
    c.esp = c.esp + 0x30u;  // 00432EB5 add esp, 0x30
    return Ret(c);  // 00432EB8 ret
}

// BroLvl_prologue_RemoveFromKeyArrays (0043D3A0): the tail of FUN_0043c390: the entity removed from three key table arrays (ScriptKeyTable_GetArray, PtrArray_RemoveValue) and deleted (0x922540)
void BroLvl_prologue_RemoveFromKeyArrays(X86Context& c) {
    Push(c, c.ebx);  // 0043D3A0 push ebx
    Push(c, c.ebp);  // 0043D3A1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0043D3A2 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0043D3A6 push esi
    Push(c, c.edi);  // 0043D3A7 push edi
    c.ebx = 0u;  // 0043D3A8 xor ebx, ebx
    c.edi = 0x1u;  // 0043D3AA mov edi, 0x01
loc_0043D3B0:
    Push(c, c.ebp);  // 0043D3B0 push ebp
    CallAt(c, 0x0011DB20, 0x0043D3B6);  // 0043D3B1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0043D3B6 add esp, 0x04
    if (c.eax == 0) {  // 0043D3BB jnz 0x0043D3C2
        c.eax = 0x922E94u;  // 0043D3BD mov eax, 0x922E94
    }
    Push(c, 0xFE9BB316u);  // 0043D3C2 push 0xFE9BB316
    c.ecx = c.eax;  // 0043D3C7 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0043D3CE);  // 0043D3C9 call 0x0045CD50
    c.ecx = R32(c.eax + 0x8u);  // 0043D3CE mov ecx, [eax+0x08]
    if (c.ecx != 0) {  // 0043D3D3 jz 0x0043D45D
        Push(c, c.ebp);  // 0043D3D9 push ebp
        CallAt(c, 0x0011DB20, 0x0043D3DF);  // 0043D3DA call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0043D3DF add esp, 0x04
        if (c.eax == 0) {  // 0043D3E4 jnz 0x0043D3EB
            c.eax = 0x922E94u;  // 0043D3E6 mov eax, 0x922E94
        }
        Push(c, 0xFE9BB316u);  // 0043D3EB push 0xFE9BB316
        c.ecx = c.eax;  // 0043D3F0 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0043D3F7);  // 0043D3F2 call 0x0045CD50
        c.esi = c.eax;  // 0043D3F7 mov esi, eax
        c.ecx = R32(c.esi + 0x8u);  // 0043D3F9 mov ecx, [esi+0x08]
        c.eax = c.edi - 0x1u;  // 0043D3FC lea eax, [edi-0x01]
        if (c.eax >= c.ecx) {  // 0043D401 jb 0x0043D40F
            c.ecx = c.edi + 0x3u;  // 0043D403 lea ecx, [edi+0x03]
            Push(c, c.ecx);  // 0043D406 push ecx
            Push(c, c.edi);  // 0043D407 push edi
            c.ecx = c.esi;  // 0043D408 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0043D40F);  // 0043D40A call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0043D40F mov eax, [esi]
        c.esi = R32(c.eax + c.ebx * 1);  // 0043D411 mov esi, [eax+ebx*1]
        c.eax = c.eax + c.ebx;  // 0043D414 add eax, ebx
        Push(c, c.ecx);  // 0043D416 push ecx
        c.eax = c.esp;  // 0043D417 mov eax, esp
        Push(c, c.ebp);  // 0043D419 push ebp
        W32(c.eax, c.esi);  // 0043D41A mov [eax], esi
        CallAt(c, 0x0011DB20, 0x0043D421);  // 0043D41C call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0043D421 add esp, 0x04
        if (c.eax == 0) {  // 0043D426 jnz 0x0043D42D
            c.eax = 0x922E94u;  // 0043D428 mov eax, 0x922E94
        }
        Push(c, 0xFE9BB316u);  // 0043D42D push 0xFE9BB316
        c.ecx = c.eax;  // 0043D432 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0043D439);  // 0043D434 call 0x0045CD50
        Push(c, c.eax);  // 0043D439 push eax
        CallAt(c, 0x0019BA60, 0x0043D43F);  // 0043D43A call 0x0019BA60
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x20u)));  // 0043D43F mov al, byte ptr [esp+0x20]
        c.esp = c.esp + 0x8u;  // 0043D443 add esp, 0x08
        if ((c.eax & 0xFF) != 0) {  // 0043D448 jz 0x0043D454
            Push(c, c.esi);  // 0043D44A push esi
            CallAt(c, R32(0x922540u), 0x0043D451);  // 0043D44B call [0x00922540]
            c.esp = c.esp + 0x4u;  // 0043D451 add esp, 0x04
        }
        c.edi = c.edi + 1u;  // 0043D454 inc edi
        c.ebx = c.ebx + 0x4u;  // 0043D455 add ebx, 0x04
        goto loc_0043D3B0;  // 0043D458 jmp 0x0043D3B0
    }
    c.edi = Pop(c);  // 0043D45D pop edi
    c.esi = Pop(c);  // 0043D45E pop esi
    c.ebp = Pop(c);  // 0043D45F pop ebp
    c.ebx = Pop(c);  // 0043D460 pop ebx
    return Ret(c);  // 0043D461 ret
}

// BroLvl_prologue_SwapLodModel (0043D730): (ent, lod) each attached model name hashed and swapped between its LOD0/LOD1 and full name (c_1stInffall, c_brookeur1, c_kellyeur1, c_delaneur1) by ScriptString_SetText
void BroLvl_prologue_SwapLodModel(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0043D730 push 0xFFFFFFFF
    Push(c, 0x33C90Du);  // 0043D732 push 0x33C90D
    c.eax = R32(c.fs_base);  // 0043D737 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043D73D push eax
    W32(c.fs_base, c.esp);  // 0043D73E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0043D745 sub esp, 0x08
    Push(c, c.ebp);  // 0043D748 push ebp
    Push(c, c.esi);  // 0043D749 push esi
    c.ebp = 0u;  // 0043D74A xor ebp, ebp
    Push(c, c.ebp);  // 0043D74C push ebp
    c.ecx = c.esp + 0xCu;  // 0043D74D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5D0, 0x0043D756);  // 0043D751 call 0x0011D5D0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x24u)));  // 0043D756 mov al, byte ptr [esp+0x24]
    ua = (c.eax & 0xFF);
    c.esi = R32(c.esp + 0x20u);  // 0043D75C mov esi, [esp+0x20]
    c.ecx = R32(0x921CBCu);  // 0043D760 mov ecx, [0x00921CBC]
    W32(c.esp + 0x18u, c.ebp);  // 0043D766 mov [esp+0x18], ebp
    if (ua != 0) {  // 0043D76A jz 0x0043D7FB
        c.eax = c.esp + 0x20u;  // 0043D770 lea eax, [esp+0x20]
        c.ecx = c.ecx + 0x874u;  // 0043D774 add ecx, 0x874
        Push(c, c.eax);  // 0043D77A push eax
        CallAt(c, 0x00015B50, 0x0043D780);  // 0043D77B call 0x00015B50
        c.ecx = c.esp + 0x24u;  // 0043D780 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0043D784 push ecx
        c.ecx = c.esp + 0x24u;  // 0043D785 lea ecx, [esp+0x24]
        CallAt(c, 0x00119DE0, 0x0043D78E);  // 0043D789 call 0x00119DE0
        Push(c, c.eax);  // 0043D78E push eax
        c.edx = c.esp + 0x10u;  // 0043D78F lea edx, [esp+0x10]
        Push(c, c.edx);  // 0043D793 push edx
        W8(c.esp + 0x20u, uint8_t(0x1u));  // 0043D794 mov byte ptr [esp+0x20], 0x01
        CallAt(c, 0x0011D8B0, 0x0043D79E);  // 0043D799 call 0x0011D8B0
        c.esp = c.esp + 0x8u;  // 0043D79E add esp, 0x08
        c.ecx = c.esp + 0x24u;  // 0043D7A1 lea ecx, [esp+0x24]
        W8(c.esp + 0x18u, uint8_t(0x0u));  // 0043D7A5 mov byte ptr [esp+0x18], 0x00
        CallAt(c, 0x0011D640, 0x0043D7AF);  // 0043D7AA call 0x0011D640
        c.eax = R32(c.esp + 0xCu);  // 0043D7AF mov eax, [esp+0x0C]
        if (c.eax == 0x845F7321u) {  // 0043D7B8 jnz 0x0043D7C4
            Push(c, 0x7F5FD8u);  // 0043D7BA push 0x7F5FD8
            goto loc_0043D99F;  // 0043D7BF jmp 0x0043D99F
        }
        if (c.eax == 0x1904DBFAu) {  // 0043D7C9 jnz 0x0043D7D5
            Push(c, 0x7F7284u);  // 0043D7CB push 0x7F7284
            goto loc_0043D99F;  // 0043D7D0 jmp 0x0043D99F
        }
        if (c.eax == 0xDE24D242u) {  // 0043D7DA jnz 0x0043D7E6
            Push(c, 0x7F7270u);  // 0043D7DC push 0x7F7270
            goto loc_0043D99F;  // 0043D7E1 jmp 0x0043D99F
        }
        if (c.eax != 0xC554DD42u) goto loc_0043D9A8;  // 0043D7EB jnz 0x0043D9A8
        Push(c, 0x7F725Cu);  // 0043D7F1 push 0x7F725C
        goto loc_0043D99F;  // 0043D7F6 jmp 0x0043D99F
    }
    if (c.ecx != c.ebp) {  // 0043D7FD jz 0x0043D804
        c.eax = c.ecx + 0x4u;  // 0043D7FF lea eax, [ecx+0x04]
        goto loc_0043D806;  // 0043D802 jmp 0x0043D806
    }
    c.eax = 0u;  // 0043D804 xor eax, eax
loc_0043D806:
    if (c.esi != R32(c.eax)) goto loc_0043D936;  // 0043D808 jnz 0x0043D936
    c.eax = R32(c.ecx + 0x87Cu);  // 0043D80E mov eax, [ecx+0x87C]
    c.edx = 0u;  // 0043D814 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0043D818 setnle dl
    c.eax = c.edx;  // 0043D81B mov eax, edx
    if (c.eax == c.ebp) goto loc_0043D922;  // 0043D81F jz 0x0043D922
    Push(c, c.ebx);  // 0043D825 push ebx
    c.esi = 0x1u;  // 0043D826 mov esi, 0x01
    Push(c, c.edi);  // 0043D82B push edi
    c.esp = c.esp;  // 0043D82C lea esp, [esp]
loc_0043D830:
    c.eax = R32(c.ecx + 0x87Cu);  // 0043D830 mov eax, [ecx+0x87C]
    c.edi = c.ecx + 0x874u;  // 0043D836 lea edi, [ecx+0x874]
    c.ebx = c.esi - 0x1u;  // 0043D83C lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 0043D841 jb 0x0043D84F
        c.eax = c.esi + 0x3u;  // 0043D843 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0043D846 push eax
        Push(c, c.esi);  // 0043D847 push esi
        c.ecx = c.edi;  // 0043D848 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0043D84F);  // 0043D84A call 0x00015A90
    }
    c.ecx = R32(c.edi);  // 0043D84F mov ecx, [edi]
    c.edx = c.esp + 0x2Cu;  // 0043D851 lea edx, [esp+0x2C]
    c.ecx = c.ecx + c.ebp;  // 0043D855 add ecx, ebp
    Push(c, c.edx);  // 0043D857 push edx
    CallAt(c, 0x00119DE0, 0x0043D85D);  // 0043D858 call 0x00119DE0
    Push(c, c.eax);  // 0043D85D push eax
    c.eax = c.esp + 0x18u;  // 0043D85E lea eax, [esp+0x18]
    Push(c, c.eax);  // 0043D862 push eax
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 0043D863 mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D8B0, 0x0043D86D);  // 0043D868 call 0x0011D8B0
    c.edi = R32(c.eax);  // 0043D86D mov edi, [eax]
    c.esp = c.esp + 0x8u;  // 0043D86F add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0043D872 lea ecx, [esp+0x2C]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0043D876 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x0043D880);  // 0043D87B call 0x0011D640
    if (c.edi == 0xC355D366u) {  // 0043D886 jnz 0x0043D88F
        Push(c, 0x7F7244u);  // 0043D888 push 0x7F7244
        goto loc_0043D8BA;  // 0043D88D jmp 0x0043D8BA
    }
    if (c.edi == 0xF1F5B907u) {  // 0043D895 jnz 0x0043D89E
        Push(c, 0x7F7238u);  // 0043D897 push 0x7F7238
        goto loc_0043D8BA;  // 0043D89C jmp 0x0043D8BA
    }
    if (c.edi == 0x807BF914u) {  // 0043D8A4 jnz 0x0043D8AD
        Push(c, 0x7F722Cu);  // 0043D8A6 push 0x7F722C
        goto loc_0043D8BA;  // 0043D8AB jmp 0x0043D8BA
    }
    if (c.edi != 0x804D190Au) goto loc_0043D8C3;  // 0043D8B3 jnz 0x0043D8C3
    Push(c, 0x7F7220u);  // 0043D8B5 push 0x7F7220
loc_0043D8BA:
    c.ecx = c.esp + 0x14u;  // 0043D8BA lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x0043D8C3);  // 0043D8BE call 0x0011DD20
loc_0043D8C3:
    c.edi = R32(0x921CBCu);  // 0043D8C3 mov edi, [0x00921CBC]
    c.eax = R32(c.edi + 0x87Cu);  // 0043D8C9 mov eax, [edi+0x87C]
    c.edi = c.edi + 0x874u;  // 0043D8CF add edi, 0x874
    if (c.ebx >= c.eax) {  // 0043D8D7 jb 0x0043D8E5
        c.ecx = c.esi + 0x3u;  // 0043D8D9 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0043D8DC push ecx
        Push(c, c.esi);  // 0043D8DD push esi
        c.ecx = c.edi;  // 0043D8DE mov ecx, edi
        CallAt(c, 0x00015A90, 0x0043D8E5);  // 0043D8E0 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0043D8E5 mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 0043D8E7 add eax, ebp
    c.eax = R32(c.eax);  // 0043D8E9 mov eax, [eax]
    Push(c, 0x0u);  // 0043D8EB push 0x00
    c.edx = c.esp + 0x14u;  // 0043D8ED lea edx, [esp+0x14]
    Push(c, c.edx);  // 0043D8F1 push edx
    Push(c, c.eax);  // 0043D8F2 push eax
    CallAt(c, R32(0x922548u), 0x0043D8F9);  // 0043D8F3 call [0x00922548]
    c.ecx = R32(0x921CBCu);  // 0043D8F9 mov ecx, [0x00921CBC]
    c.eax = R32(c.ecx + 0x87Cu);  // 0043D8FF mov eax, [ecx+0x87C]
    c.esp = c.esp + 0xCu;  // 0043D905 add esp, 0x0C
    c.esi = c.esi + 1u;  // 0043D908 inc esi
    c.ebx = 0u;  // 0043D909 xor ebx, ebx
    c.ebp = c.ebp + 0x4u;  // 0043D90B add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 0043D90E lea edx, [esi-0x01]
    SetLow8(c.ebx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 0043D913 setl bl
    c.eax = c.ebx;  // 0043D916 mov eax, ebx
    if (c.eax != 0) goto loc_0043D830;  // 0043D91A jnz 0x0043D830
    c.edi = Pop(c);  // 0043D920 pop edi
    c.ebx = Pop(c);  // 0043D921 pop ebx
loc_0043D922:
    Push(c, 0x0u);  // 0043D922 push 0x00
    c.ecx = c.ecx + 0x874u;  // 0043D924 add ecx, 0x874
    Push(c, 0x0u);  // 0043D92A push 0x00
    CallAt(c, 0x00015A90, 0x0043D931);  // 0043D92C call 0x00015A90
    goto loc_0043D9DF;  // 0043D931 jmp 0x0043D9DF
loc_0043D936:
    c.eax = c.esp + 0x24u;  // 0043D936 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0043D93A push eax
    c.ecx = c.esp + 0x24u;  // 0043D93B lea ecx, [esp+0x24]
    CallAt(c, 0x00119DE0, 0x0043D944);  // 0043D93F call 0x00119DE0
    Push(c, c.eax);  // 0043D944 push eax
    c.ecx = c.esp + 0x10u;  // 0043D945 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0043D949 push ecx
    W8(c.esp + 0x20u, uint8_t(0x3u));  // 0043D94A mov byte ptr [esp+0x20], 0x03
    CallAt(c, 0x0011D8B0, 0x0043D954);  // 0043D94F call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 0043D954 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 0043D957 lea ecx, [esp+0x24]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0043D95B mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x0043D965);  // 0043D960 call 0x0011D640
    c.eax = R32(c.esp + 0xCu);  // 0043D965 mov eax, [esp+0x0C]
    if (c.eax == 0xC355D366u) {  // 0043D96E jnz 0x0043D977
        Push(c, 0x7F7244u);  // 0043D970 push 0x7F7244
        goto loc_0043D99F;  // 0043D975 jmp 0x0043D99F
    }
    if (c.eax == 0xF1F5B907u) {  // 0043D97C jnz 0x0043D985
        Push(c, 0x7F7238u);  // 0043D97E push 0x7F7238
        goto loc_0043D99F;  // 0043D983 jmp 0x0043D99F
    }
    if (c.eax == 0x807BF914u) {  // 0043D98A jnz 0x0043D993
        Push(c, 0x7F722Cu);  // 0043D98C push 0x7F722C
        goto loc_0043D99F;  // 0043D991 jmp 0x0043D99F
    }
    if (c.eax != 0x804D190Au) goto loc_0043D9A8;  // 0043D998 jnz 0x0043D9A8
    Push(c, 0x7F7220u);  // 0043D99A push 0x7F7220
loc_0043D99F:
    c.ecx = c.esp + 0xCu;  // 0043D99F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011DD20, 0x0043D9A8);  // 0043D9A3 call 0x0011DD20
loc_0043D9A8:
    c.eax = R32(c.esp + 0x28u);  // 0043D9A8 mov eax, [esp+0x28]
    if (c.eax == R32(0x922EB4u)) goto loc_0043D9CF;  // 0043D9B2 jz 0x0043D9CF
    if (c.eax != 0xE2DE2626u) goto loc_0043D9CF;  // 0043D9B9 jnz 0x0043D9CF
    c.edx = R32(0x921CBCu);  // 0043D9BB mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x854u);  // 0043D9C1 mov eax, [edx+0x854]
    Push(c, c.eax);  // 0043D9C7 push eax
    c.eax = c.esp + 0xCu;  // 0043D9C8 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0043D9CC push eax
    goto loc_0043D9D5;  // 0043D9CD jmp 0x0043D9D5
loc_0043D9CF:
    Push(c, c.ebp);  // 0043D9CF push ebp
    c.ecx = c.esp + 0xCu;  // 0043D9D0 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0043D9D4 push ecx
loc_0043D9D5:
    Push(c, c.esi);  // 0043D9D5 push esi
    CallAt(c, R32(0x922548u), 0x0043D9DC);  // 0043D9D6 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0043D9DC add esp, 0x0C
loc_0043D9DF:
    c.ecx = c.esp + 0x8u;  // 0043D9DF lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0043D9E3 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0043D9F0);  // 0043D9EB call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0043D9F0 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 0043D9F4 pop esi
    c.ebp = Pop(c);  // 0043D9F5 pop ebp
    W32(c.fs_base, c.ecx);  // 0043D9F6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0043D9FD add esp, 0x14
    return Ret(c);  // 0043DA00 ret
}

// BroLvl_prologue_AddToKeyArray (0043FBD0): (key, ent) the key table array of key found (ScriptKeyTable_Find) and the entity appended (DynArray_PushBack, ScriptKeyTable_SetArray)
void BroLvl_prologue_AddToKeyArray(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0043FBD0 push 0xFFFFFFFF
    Push(c, 0x33CA3Bu);  // 0043FBD2 push 0x33CA3B
    c.eax = R32(c.fs_base);  // 0043FBD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043FBDD push eax
    W32(c.fs_base, c.esp);  // 0043FBDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0043FBE5 sub esp, 0x10
    Push(c, c.ebx);  // 0043FBE8 push ebx
    Push(c, c.ebp);  // 0043FBE9 push ebp
    Push(c, c.esi);  // 0043FBEA push esi
    Push(c, c.edi);  // 0043FBEB push edi
    c.ebp = R32(c.esp + 0x3Cu);  // 0043FBEC mov ebp, [esp+0x3C]
    c.ebx = 0u;  // 0043FBF0 xor ebx, ebx
    c.eax = 0u;  // 0043FBF2 xor eax, eax
    c.esi = 0u;  // 0043FBF4 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.ebx)) ? 1u : 0u);  // 0043FBF8 setnle al
    W32(c.esp + 0x28u, c.ebx);  // 0043FBFB mov [esp+0x28], ebx
    if (c.eax == c.ebx) goto loc_0043FCA2;  // 0043FC01 jz 0x0043FCA2
loc_0043FC07:
    if (c.esi < c.ebp) {  // 0043FC09 jnb 0x0043FC14
        c.eax = R32(c.esp + 0x34u);  // 0043FC0B mov eax, [esp+0x34]
        c.eax = c.eax + c.esi * 4;  // 0043FC0F lea eax, [eax+esi*4]
        goto loc_0043FC30;  // 0043FC12 jmp 0x0043FC30
    }
    c.eax = c.esi + 0x1u;  // 0043FC14 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0043FC17 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0043FC1A push ecx
    Push(c, c.eax);  // 0043FC1B push eax
    c.ecx = c.esp + 0x3Cu;  // 0043FC1C lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x0043FC25);  // 0043FC20 call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 0043FC25 mov edx, [esp+0x34]
    c.ebp = R32(c.esp + 0x3Cu);  // 0043FC29 mov ebp, [esp+0x3C]
    c.eax = c.edx + c.esi * 4;  // 0043FC2D lea eax, [edx+esi*4]
loc_0043FC30:
    c.ecx = R32(c.esp + 0x30u);  // 0043FC30 mov ecx, [esp+0x30]
    c.eax = R32(c.eax);  // 0043FC34 mov eax, [eax]
    Push(c, c.ecx);  // 0043FC36 push ecx
    W32(c.esp + 0x14u, c.eax);  // 0043FC37 mov [esp+0x14], eax
    CallAt(c, 0x0011DB20, 0x0043FC40);  // 0043FC3B call 0x0011DB20
    c.edi = c.eax;  // 0043FC40 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0043FC42 add esp, 0x04
    if (c.edi == c.ebx) {  // 0043FC47 jnz 0x0043FC4E
        c.edi = 0x922E94u;  // 0043FC49 mov edi, 0x922E94
    }
    Push(c, 0xFE9BB316u);  // 0043FC4E push 0xFE9BB316
    c.ecx = c.edi;  // 0043FC53 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0043FC5A);  // 0043FC55 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0043FC5C jnz 0x0043FC84
        W32(c.esp + 0x14u, c.ebx);  // 0043FC5E mov [esp+0x14], ebx
        W32(c.esp + 0x18u, c.ebx);  // 0043FC62 mov [esp+0x18], ebx
        W32(c.esp + 0x1Cu, c.ebx);  // 0043FC66 mov [esp+0x1C], ebx
        c.edx = c.esp + 0x14u;  // 0043FC6A lea edx, [esp+0x14]
        Push(c, c.edx);  // 0043FC6E push edx
        Push(c, 0xFE9BB316u);  // 0043FC6F push 0xFE9BB316
        c.ecx = c.edi;  // 0043FC74 mov ecx, edi
        W8(c.esp + 0x30u, uint8_t(0x1u));  // 0043FC76 mov byte ptr [esp+0x30], 0x01
        CallAt(c, 0x0045CC80, 0x0043FC80);  // 0043FC7B call 0x0045CC80
        W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0043FC80 mov byte ptr [esp+0x28], bl
    }
    c.eax = R32(c.eax);  // 0043FC84 mov eax, [eax]
    c.ecx = c.esp + 0x10u;  // 0043FC86 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0043FC8A push ecx
    c.ecx = c.eax;  // 0043FC8B mov ecx, eax
    CallAt(c, 0x00015B50, 0x0043FC92);  // 0043FC8D call 0x00015B50
    c.esi = c.esi + 1u;  // 0043FC92 inc esi
    c.eax = 0u;  // 0043FC93 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 0043FC97 setl al
    if (c.eax != c.ebx) goto loc_0043FC07;  // 0043FC9C jnz 0x0043FC07
loc_0043FCA2:
    c.eax = R32(c.esp + 0x34u);  // 0043FCA2 mov eax, [esp+0x34]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0043FCA8 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 0043FCB0 jz 0x0043FCBB
        Push(c, c.eax);  // 0043FCB2 push eax
        CallAt(c, 0x002F5E10, 0x0043FCB8);  // 0043FCB3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0043FCB8 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 0043FCBB mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0043FCBF pop edi
    c.esi = Pop(c);  // 0043FCC0 pop esi
    c.ebp = Pop(c);  // 0043FCC1 pop ebp
    W32(c.fs_base, c.ecx);  // 0043FCC2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0043FCC9 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0043FCCA add esp, 0x1C
    return Ret(c);  // 0043FCCD ret
}

// BroLvl_prologue_Event3Mortars (00446530): event 3's mortars: the fx artillery_dirt_low and artillery_water registered in the level's maps (HashMap_Find/Insert_PROLOGUE) and mortar threads started on event3_mortars_hilltop and event3_mortars1_canal
void BroLvl_prologue_Event3Mortars(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00446530 push 0xFFFFFFFF
    Push(c, 0x33CF08u);  // 00446532 push 0x33CF08
    c.eax = R32(c.fs_base);  // 00446537 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0044653D push eax
    W32(c.fs_base, c.esp);  // 0044653E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00446545 sub esp, 0x20
    Push(c, c.ebx);  // 00446548 push ebx
    Push(c, c.esi);  // 00446549 push esi
    c.esi = R32(0x921CBCu);  // 0044654A mov esi, [0x00921CBC]
    Push(c, c.edi);  // 00446550 push edi
    c.eax = c.esp + 0xCu;  // 00446551 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00446555 push eax
    c.ecx = c.esp + 0x14u;  // 00446556 lea ecx, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 0044655A add esi, 0x2E8
    Push(c, c.ecx);  // 00446560 push ecx
    c.edi = 0x5C78FB33u;  // 00446561 mov edi, 0x5C78FB33
    c.ecx = c.esi;  // 00446566 mov ecx, esi
    W32(c.esp + 0x14u, c.edi);  // 00446568 mov [esp+0x14], edi
    CallAt(c, 0x0045E6D0, 0x00446571);  // 0044656C call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00446571 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00446574 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0044657A jnz 0x0044659D
        c.edx = R32(0x922EC0u);  // 0044657C mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 00446582 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00446586 push eax
        c.ecx = c.esp + 0x14u;  // 00446587 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0044658B push ecx
        c.ecx = c.esi;  // 0044658C mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0044658E mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edx);  // 00446592 mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x0044659B);  // 00446596 call 0x004608A0
        c.eax = R32(c.eax);  // 0044659B mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x3u);  // 0044659D mov dword ptr [eax+0x0C], 0x03
    c.esi = R32(0x921CBCu);  // 004465A4 mov esi, [0x00921CBC]
    c.edx = c.esp + 0x10u;  // 004465AA lea edx, [esp+0x10]
    Push(c, c.edx);  // 004465AE push edx
    c.eax = c.esp + 0x10u;  // 004465AF lea eax, [esp+0x10]
    c.esi = c.esi + 0x208u;  // 004465B3 add esi, 0x208
    Push(c, c.eax);  // 004465B9 push eax
    c.ecx = c.esi;  // 004465BA mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 004465BC mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x004465C5);  // 004465C0 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 004465C5 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 004465C8 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 004465CE jnz 0x004465F1
        c.ecx = R32(0x922EC0u);  // 004465D0 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 004465D6 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004465DA push edx
        c.eax = c.esp + 0x14u;  // 004465DB lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 004465DF mov [esp+0x20], ecx
        Push(c, c.eax);  // 004465E3 push eax
        c.ecx = c.esi;  // 004465E4 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 004465E6 mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x004465EF);  // 004465EA call 0x004608A0
        c.eax = R32(c.eax);  // 004465EF mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x9u);  // 004465F1 mov dword ptr [eax+0x0C], 0x09
    c.esi = R32(0x921CBCu);  // 004465F8 mov esi, [0x00921CBC]
    c.ecx = c.esp + 0x10u;  // 004465FE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00446602 push ecx
    c.edx = c.esp + 0x10u;  // 00446603 lea edx, [esp+0x10]
    c.esi = c.esi + 0x71Cu;  // 00446607 add esi, 0x71C
    Push(c, c.edx);  // 0044660D push edx
    c.ecx = c.esi;  // 0044660E mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 00446610 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x00446619);  // 00446614 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00446619 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0044661C mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 00446622 jnz 0x00446644
        c.eax = R32(0x922EC0u);  // 00446624 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 00446629 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0044662D push ecx
        c.edx = c.esp + 0x14u;  // 0044662E lea edx, [esp+0x14]
        Push(c, c.edx);  // 00446632 push edx
        c.ecx = c.esi;  // 00446633 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00446635 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.eax);  // 00446639 mov [esp+0x24], eax
        CallAt(c, 0x004608A0, 0x00446642);  // 0044663D call 0x004608A0
        c.eax = R32(c.eax);  // 00446642 mov eax, [eax]
    }
    c.ebx = 0u;  // 00446644 xor ebx, ebx
    W32(c.eax + 0xCu, c.ebx);  // 00446646 mov [eax+0x0C], ebx
    c.ecx = R32(0x921CBCu);  // 00446649 mov ecx, [0x00921CBC]
    Push(c, 0x7F7D00u);  // 0044664F push 0x7F7D00
    c.eax = c.esp + 0x14u;  // 00446654 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00446658 push eax
    c.ecx = c.ecx + 0x488u;  // 00446659 add ecx, 0x488
    W32(c.esp + 0x18u, c.edi);  // 0044665F mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x00446668);  // 00446663 call 0x00461120
    c.ecx = c.eax;  // 00446668 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044666F);  // 0044666A call 0x0011DD20
    W32(c.esp + 0x20u, c.ebx);  // 0044666F mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00446673 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00446677 mov [esp+0x28], ebx
    Push(c, 0x7F7CE8u);  // 0044667B push 0x7F7CE8
    c.ecx = c.esp + 0x10u;  // 00446680 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebx);  // 00446684 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x0044668D);  // 00446688 call 0x0011EB50
    Push(c, c.ebx);  // 0044668D push ebx
    c.ecx = c.esp + 0x24u;  // 0044668E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00446692 push ecx
    c.eax = 0xD786B4Cu;  // 00446693 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00446698 push eax
    c.edx = c.esp + 0x18u;  // 00446699 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0044669D push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0044669E mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x004466A8);  // 004466A3 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004466A8 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004466AB lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 004466AF mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x004466B8);  // 004466B3 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 004466B8 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 004466BF jz 0x004466C6
        c.ecx = c.eax + 0x4u;  // 004466C1 lea ecx, [eax+0x04]
        goto loc_004466C8;  // 004466C4 jmp 0x004466C8
    }
    c.ecx = 0u;  // 004466C6 xor ecx, ecx
loc_004466C8:
    c.eax = c.esp + 0x10u;  // 004466C8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004466CC push eax
    c.edx = c.esp + 0x10u;  // 004466CD lea edx, [esp+0x10]
    Push(c, c.edx);  // 004466D1 push edx
    c.eax = c.esp + 0x28u;  // 004466D2 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004466D6 push eax
    Push(c, c.ecx);  // 004466D7 push ecx
    c.ecx = R32(c.ecx);  // 004466D8 mov ecx, [ecx]
    c.eax = c.esp;  // 004466DA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004466DC mov [esp+0x28], esp
    Push(c, 0x170A90u);  // 004466E0 push 0x170A90
    Push(c, c.ebx);  // 004466E5 push ebx
    Push(c, c.ebx);  // 004466E6 push ebx
    Push(c, c.ebx);  // 004466E7 push ebx
    Push(c, c.ebx);  // 004466E8 push ebx
    W32(c.esp + 0x34u, c.edi);  // 004466E9 mov [esp+0x34], edi
    W32(c.esp + 0x30u, 0x743BC415u);  // 004466ED mov dword ptr [esp+0x30], 0x743BC415
    W32(c.eax, c.ecx);  // 004466F5 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x004466FC);  // 004466F7 call 0x0045DEF0
    c.esi = R32(0x921CBCu);  // 004466FC mov esi, [0x00921CBC]
    c.esp = c.esp + 0x24u;  // 00446702 add esp, 0x24
    c.edx = c.esp + 0x10u;  // 00446705 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00446709 push edx
    c.eax = c.esp + 0x10u;  // 0044670A lea eax, [esp+0x10]
    c.esi = c.esi + 0x2E8u;  // 0044670E add esi, 0x2E8
    c.edi = 0x8C7CA2FFu;  // 00446714 mov edi, 0x8C7CA2FF
    Push(c, c.eax);  // 00446719 push eax
    c.ecx = c.esi;  // 0044671A mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 0044671C mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x00446725);  // 00446720 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00446725 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 00446728 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 0044672E jnz 0x00446751
        c.ecx = R32(0x922EC0u);  // 00446730 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 00446736 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0044673A push edx
        c.eax = c.esp + 0x14u;  // 0044673B lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 0044673F mov [esp+0x20], ecx
        Push(c, c.eax);  // 00446743 push eax
        c.ecx = c.esi;  // 00446744 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00446746 mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x0044674F);  // 0044674A call 0x004608A0
        c.eax = R32(c.eax);  // 0044674F mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x5u);  // 00446751 mov dword ptr [eax+0x0C], 0x05
    c.esi = R32(0x921CBCu);  // 00446758 mov esi, [0x00921CBC]
    c.ecx = c.esp + 0x10u;  // 0044675E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00446762 push ecx
    c.edx = c.esp + 0x10u;  // 00446763 lea edx, [esp+0x10]
    c.esi = c.esi + 0x208u;  // 00446767 add esi, 0x208
    Push(c, c.edx);  // 0044676D push edx
    c.ecx = c.esi;  // 0044676E mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 00446770 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x00446779);  // 00446774 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00446779 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0044677C mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 00446782 jnz 0x004467A4
        c.eax = R32(0x922EC0u);  // 00446784 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 00446789 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0044678D push ecx
        c.edx = c.esp + 0x14u;  // 0044678E lea edx, [esp+0x14]
        Push(c, c.edx);  // 00446792 push edx
        c.ecx = c.esi;  // 00446793 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00446795 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.eax);  // 00446799 mov [esp+0x24], eax
        CallAt(c, 0x004608A0, 0x004467A2);  // 0044679D call 0x004608A0
        c.eax = R32(c.eax);  // 004467A2 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x9u);  // 004467A4 mov dword ptr [eax+0x0C], 0x09
    c.esi = R32(0x921CBCu);  // 004467AB mov esi, [0x00921CBC]
    c.eax = c.esp + 0x10u;  // 004467B1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004467B5 push eax
    c.ecx = c.esp + 0x10u;  // 004467B6 lea ecx, [esp+0x10]
    c.esi = c.esi + 0x71Cu;  // 004467BA add esi, 0x71C
    Push(c, c.ecx);  // 004467C0 push ecx
    c.ecx = c.esi;  // 004467C1 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 004467C3 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x004467CC);  // 004467C7 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 004467CC mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 004467CF mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 004467D5 jnz 0x004467F8
        c.edx = R32(0x922EC0u);  // 004467D7 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 004467DD lea eax, [esp+0x18]
        Push(c, c.eax);  // 004467E1 push eax
        c.ecx = c.esp + 0x14u;  // 004467E2 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004467E6 push ecx
        c.ecx = c.esi;  // 004467E7 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 004467E9 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edx);  // 004467ED mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x004467F6);  // 004467F1 call 0x004608A0
        c.eax = R32(c.eax);  // 004467F6 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 004467F8 mov [eax+0x0C], ebx
    c.ecx = R32(0x921CBCu);  // 004467FB mov ecx, [0x00921CBC]
    Push(c, 0x7F7ABCu);  // 00446801 push 0x7F7ABC
    c.edx = c.esp + 0x14u;  // 00446806 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0044680A push edx
    c.ecx = c.ecx + 0x488u;  // 0044680B add ecx, 0x488
    W32(c.esp + 0x18u, c.edi);  // 00446811 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x0044681A);  // 00446815 call 0x00461120
    c.ecx = c.eax;  // 0044681A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00446821);  // 0044681C call 0x0011DD20
    Push(c, 0x7F7CD0u);  // 00446821 push 0x7F7CD0
    c.ecx = c.esp + 0x10u;  // 00446826 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0044682F);  // 0044682A call 0x0011EB50
    Push(c, c.ebx);  // 0044682F push ebx
    c.ecx = c.esp + 0x24u;  // 00446830 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00446834 push ecx
    c.eax = 0xD786B4Cu;  // 00446835 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0044683A push eax
    c.edx = c.esp + 0x18u;  // 0044683B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0044683F push edx
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 00446840 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011F5D0, 0x0044684A);  // 00446845 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0044684A add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0044684D lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00446851 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0044685A);  // 00446855 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0044685A mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00446861 jz 0x00446868
        c.ecx = c.eax + 0x4u;  // 00446863 lea ecx, [eax+0x04]
        goto loc_0044686A;  // 00446866 jmp 0x0044686A
    }
    c.ecx = 0u;  // 00446868 xor ecx, ecx
loc_0044686A:
    c.eax = c.esp + 0x10u;  // 0044686A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0044686E push eax
    c.edx = c.esp + 0x10u;  // 0044686F lea edx, [esp+0x10]
    Push(c, c.edx);  // 00446873 push edx
    c.eax = c.esp + 0x28u;  // 00446874 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00446878 push eax
    Push(c, c.ecx);  // 00446879 push ecx
    c.ecx = R32(c.ecx);  // 0044687A mov ecx, [ecx]
    c.eax = c.esp;  // 0044687C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0044687E mov [esp+0x28], esp
    Push(c, 0x170A90u);  // 00446882 push 0x170A90
    Push(c, c.ebx);  // 00446887 push ebx
    Push(c, c.ebx);  // 00446888 push ebx
    Push(c, c.ebx);  // 00446889 push ebx
    Push(c, c.ebx);  // 0044688A push ebx
    W32(c.esp + 0x34u, c.edi);  // 0044688B mov [esp+0x34], edi
    W32(c.esp + 0x30u, 0x3E5C07E6u);  // 0044688F mov dword ptr [esp+0x30], 0x3E5C07E6
    W32(c.eax, c.ecx);  // 00446897 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x0044689E);  // 00446899 call 0x0045DEF0
    c.eax = R32(c.esp + 0x44u);  // 0044689E mov eax, [esp+0x44]
    c.esp = c.esp + 0x24u;  // 004468A2 add esp, 0x24
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 004468A7 mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 004468AF jz 0x004468BA
        Push(c, c.eax);  // 004468B1 push eax
        CallAt(c, 0x002F5E10, 0x004468B7);  // 004468B2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004468B7 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 004468BA mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 004468BE pop edi
    c.esi = Pop(c);  // 004468BF pop esi
    W32(c.fs_base, c.ecx);  // 004468C0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004468C7 pop ebx
    c.esp = c.esp + 0x2Cu;  // 004468C8 add esp, 0x2C
    return Ret(c);  // 004468CB ret
}

// BroLvl_prologue_DistantFlakFx (00448880): the distant flak: cloud_distant_flash and tracer_flak_distant registered in the level's fx maps and the fx threads started (Scr_StartThread_ent_hash_vec_vec_hash_f_f / _ent_hash_vec_i_i_f_f_f_f_PROLOGUE)
void BroLvl_prologue_DistantFlakFx(X86Context& c) {
    c.esp = c.esp - 0x38u;  // 00448880 sub esp, 0x38
    c.ecx = R32(0x921CBCu);  // 00448883 mov ecx, [0x00921CBC]
    Push(c, c.esi);  // 00448889 push esi
    Push(c, c.edi);  // 0044888A push edi
    Push(c, 0x7F7E48u);  // 0044888B push 0x7F7E48
    c.eax = c.esp + 0xCu;  // 00448890 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00448894 push eax
    c.ecx = c.ecx + 0x57Cu;  // 00448895 add ecx, 0x57C
    W32(c.esp + 0x10u, 0x3457898Au);  // 0044889B mov dword ptr [esp+0x10], 0x3457898A
    CallAt(c, 0x00461120, 0x004488A8);  // 004488A3 call 0x00461120
    c.ecx = c.eax;  // 004488A8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004488AF);  // 004488AA call 0x0011DD20
    c.esi = R32(0x921CBCu);  // 004488AF mov esi, [0x00921CBC]
    c.ecx = c.esp + 0x8u;  // 004488B5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004488B9 push ecx
    c.edx = c.esp + 0x10u;  // 004488BA lea edx, [esp+0x10]
    c.esi = c.esi + 0x898u;  // 004488BE add esi, 0x898
    c.edi = 0x48D9776Du;  // 004488C4 mov edi, 0x48D9776D
    Push(c, c.edx);  // 004488C9 push edx
    c.ecx = c.esi;  // 004488CA mov ecx, esi
    W32(c.esp + 0x10u, c.edi);  // 004488CC mov [esp+0x10], edi
    CallAt(c, 0x0045E6D0, 0x004488D5);  // 004488D0 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 004488D5 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 004488D8 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 004488DE jnz 0x00448900
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004488E0 mov al, byte ptr [0x00922ED0]
        c.ecx = c.esp + 0x28u;  // 004488E5 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 004488E9 push ecx
        c.edx = c.esp + 0x20u;  // 004488EA lea edx, [esp+0x20]
        Push(c, c.edx);  // 004488EE push edx
        c.ecx = c.esi;  // 004488EF mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 004488F1 mov [esp+0x30], edi
        W8(c.esp + 0x34u, uint8_t((c.eax & 0xFF)));  // 004488F5 mov byte ptr [esp+0x34], al
        CallAt(c, 0x004608A0, 0x004488FE);  // 004488F9 call 0x004608A0
        c.eax = R32(c.eax);  // 004488FE mov eax, [eax]
    }
    W8(c.eax + 0xCu, uint8_t(0x1u));  // 00448900 mov byte ptr [eax+0x0C], 0x01
    c.eax = R32(0x921CBCu);  // 00448904 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0044890B jz 0x00448912
        c.ecx = c.eax + 0x4u;  // 0044890D lea ecx, [eax+0x04]
        goto loc_00448914;  // 00448910 jmp 0x00448914
    }
    c.ecx = 0u;  // 00448912 xor ecx, ecx
loc_00448914:
    LoadSS(c, 0, R32(0x83EAF4u));  // 00448914 movss xmm0, dword ptr [0x0083EAF4]
    c.eax = c.esp + 0xCu;  // 0044891C lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00448920 push eax
    c.edx = c.esp + 0xCu;  // 00448921 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00448925 push edx
    c.eax = c.esp + 0x18u;  // 00448926 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0044892A push eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0044892B movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EBF8u));  // 00448931 movss xmm0, dword ptr [0x0083EBF8]
    c.edx = c.esp + 0x34u;  // 00448939 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0044893D push edx
    c.eax = c.esp + 0x2Cu;  // 0044893E lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00448942 push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00448943 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x7F7E44u));  // 00448949 movss xmm0, dword ptr [0x007F7E44]
    c.edx = c.esp + 0x28u;  // 00448951 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00448955 push edx
    Push(c, c.ecx);  // 00448956 push ecx
    c.ecx = R32(c.ecx);  // 00448957 mov ecx, [ecx]
    c.eax = c.esp;  // 00448959 mov eax, esp
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0044895B movss [esp+0x44], xmm0
    c.xmm[0] = X86Xmm{};  // 00448961 xorps xmm0, xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00448964 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83EBECu));  // 0044896A movss xmm0, dword ptr [0x0083EBEC]
    Push(c, 0x447B10u);  // 00448972 push 0x447B10
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00448977 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x7F4EE8u));  // 0044897D movss xmm0, dword ptr [0x007F4EE8]
    Push(c, 0x0u);  // 00448985 push 0x00
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00448987 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EC74u));  // 0044898D movss xmm0, dword ptr [0x0083EC74]
    Push(c, 0x0u);  // 00448995 push 0x00
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00448997 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83EF08u));  // 0044899D movss xmm0, dword ptr [0x0083EF08]
    Push(c, 0x0u);  // 004489A5 push 0x00
    Push(c, 0x0u);  // 004489A7 push 0x00
    W32(c.esp + 0x40u, c.edi);  // 004489A9 mov [esp+0x40], edi
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004489AD movss [esp+0x54], xmm0
    W32(c.esp + 0x44u, 0x3457898Au);  // 004489B3 mov dword ptr [esp+0x44], 0x3457898A
    W32(c.eax, c.ecx);  // 004489BB mov [eax], ecx
    CallAt(c, 0x0045B9E0, 0x004489C2);  // 004489BD call 0x0045B9E0
    c.ecx = R32(0x921CBCu);  // 004489C2 mov ecx, [0x00921CBC]
    c.esp = c.esp + 0x30u;  // 004489C8 add esp, 0x30
    Push(c, 0x7F7E30u);  // 004489CB push 0x7F7E30
    c.edx = c.esp + 0x18u;  // 004489D0 lea edx, [esp+0x18]
    c.esi = 0x9AEFECF3u;  // 004489D4 mov esi, 0x9AEFECF3
    Push(c, c.edx);  // 004489D9 push edx
    c.ecx = c.ecx + 0x57Cu;  // 004489DA add ecx, 0x57C
    W32(c.esp + 0x1Cu, c.esi);  // 004489E0 mov [esp+0x1C], esi
    CallAt(c, 0x00461120, 0x004489E9);  // 004489E4 call 0x00461120
    c.ecx = c.eax;  // 004489E9 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004489F0);  // 004489EB call 0x0011DD20
    c.eax = R32(0x921CBCu);  // 004489F0 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 004489F7 jz 0x004489FE
        c.ecx = c.eax + 0x4u;  // 004489F9 lea ecx, [eax+0x04]
        goto loc_00448A00;  // 004489FC jmp 0x00448A00
    }
    c.ecx = 0u;  // 004489FE xor ecx, ecx
loc_00448A00:
    LoadSS(c, 0, R32(0x83EB24u));  // 00448A00 movss xmm0, dword ptr [0x0083EB24]
    LoadSS(c, 1, R32(0x83EBF8u));  // 00448A08 movss xmm1, dword ptr [0x0083EBF8]
    c.eax = c.esp + 0x14u;  // 00448A10 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00448A14 push eax
    c.edx = c.esp + 0x14u;  // 00448A15 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00448A19 push edx
    c.eax = c.esp + 0x14u;  // 00448A1A lea eax, [esp+0x14]
    Push(c, c.eax);  // 00448A1E push eax
    c.edx = c.esp + 0x14u;  // 00448A1F lea edx, [esp+0x14]
    Push(c, c.edx);  // 00448A23 push edx
    c.eax = c.esp + 0x28u;  // 00448A24 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00448A28 push eax
    c.edx = c.esp + 0x30u;  // 00448A29 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00448A2D push edx
    c.eax = c.esp + 0x4Cu;  // 00448A2E lea eax, [esp+0x4C]
    Push(c, c.eax);  // 00448A32 push eax
    c.edx = c.esp + 0x44u;  // 00448A33 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00448A37 push edx
    Push(c, c.ecx);  // 00448A38 push ecx
    c.ecx = R32(c.ecx);  // 00448A39 mov ecx, [ecx]
    c.eax = c.esp;  // 00448A3B mov eax, esp
    Push(c, 0x1665C0u);  // 00448A3D push 0x1665C0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00448A42 movss [esp+0x3C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00448A48 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7F7E2Cu));  // 00448A4E movss xmm0, dword ptr [0x007F7E2C]
    Push(c, 0x0u);  // 00448A56 push 0x00
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00448A58 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x7F4DE0u));  // 00448A5E movss xmm0, dword ptr [0x007F4DE0]
    Push(c, 0x0u);  // 00448A66 push 0x00
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 00448A68 movss [esp+0x40], xmm1
    LoadSS(c, 1, R32(0x83ECE8u));  // 00448A6E movss xmm1, dword ptr [0x0083ECE8]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00448A76 movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x7F7E28u));  // 00448A7C movss xmm0, dword ptr [0x007F7E28]
    Push(c, 0x0u);  // 00448A84 push 0x00
    c.edi = 0x3u;  // 00448A86 mov edi, 0x03
    Push(c, 0x0u);  // 00448A8B push 0x00
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00448A8D movss [esp+0x44], xmm1
    W32(c.esp + 0x50u, 0x9u);  // 00448A93 mov dword ptr [esp+0x50], 0x09
    W32(c.esp + 0x54u, c.edi);  // 00448A9B mov [esp+0x54], edi
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00448A9F movss [esp+0x74], xmm0
    W32(c.esp + 0x60u, c.esi);  // 00448AA5 mov [esp+0x60], esi
    W32(c.eax, c.ecx);  // 00448AA9 mov [eax], ecx
    CallAt(c, 0x0045BA50, 0x00448AB0);  // 00448AAB call 0x0045BA50
    c.eax = R32(0x921CBCu);  // 00448AB0 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x38u;  // 00448AB5 add esp, 0x38
    if (c.eax != 0) {  // 00448ABA jz 0x00448AC1
        c.ecx = c.eax + 0x4u;  // 00448ABC lea ecx, [eax+0x04]
        goto loc_00448AC3;  // 00448ABF jmp 0x00448AC3
    }
    c.ecx = 0u;  // 00448AC1 xor ecx, ecx
loc_00448AC3:
    LoadSS(c, 0, R32(0x83EB24u));  // 00448AC3 movss xmm0, dword ptr [0x0083EB24]
    LoadSS(c, 1, R32(0x83EBF8u));  // 00448ACB movss xmm1, dword ptr [0x0083EBF8]
    c.edx = c.esp + 0x28u;  // 00448AD3 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00448AD7 push edx
    c.eax = c.esp + 0x20u;  // 00448AD8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00448ADC push eax
    c.edx = c.esp + 0x20u;  // 00448ADD lea edx, [esp+0x20]
    Push(c, c.edx);  // 00448AE1 push edx
    c.eax = c.esp + 0x20u;  // 00448AE2 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00448AE6 push eax
    c.edx = c.esp + 0x20u;  // 00448AE7 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00448AEB push edx
    c.eax = c.esp + 0x20u;  // 00448AEC lea eax, [esp+0x20]
    Push(c, c.eax);  // 00448AF0 push eax
    c.edx = c.esp + 0x4Cu;  // 00448AF1 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00448AF5 push edx
    c.eax = c.esp + 0x24u;  // 00448AF6 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00448AFA push eax
    Push(c, c.ecx);  // 00448AFB push ecx
    c.ecx = R32(c.ecx);  // 00448AFC mov ecx, [ecx]
    c.eax = c.esp;  // 00448AFE mov eax, esp
    Push(c, 0x1665C0u);  // 00448B00 push 0x1665C0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00448B05 movss [esp+0x50], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00448B0B movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x7F7E24u));  // 00448B11 movss xmm0, dword ptr [0x007F7E24]
    Push(c, 0x0u);  // 00448B19 push 0x00
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00448B1B movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x7F7800u));  // 00448B21 movss xmm0, dword ptr [0x007F7800]
    Push(c, 0x0u);  // 00448B29 push 0x00
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00448B2B movss [esp+0x4C], xmm1
    LoadSS(c, 1, R32(0x83ECE8u));  // 00448B31 movss xmm1, dword ptr [0x0083ECE8]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00448B39 movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x83EBA0u));  // 00448B3F movss xmm0, dword ptr [0x0083EBA0]
    Push(c, 0x0u);  // 00448B47 push 0x00
    Push(c, 0x0u);  // 00448B49 push 0x00
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 00448B4B movss [esp+0x50], xmm1
    W32(c.esp + 0x48u, 0xDu);  // 00448B51 mov dword ptr [esp+0x48], 0x0D
    W32(c.esp + 0x44u, c.edi);  // 00448B59 mov [esp+0x44], edi
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00448B5D movss [esp+0x74], xmm0
    W32(c.esp + 0x40u, c.esi);  // 00448B63 mov [esp+0x40], esi
    W32(c.eax, c.ecx);  // 00448B67 mov [eax], ecx
    CallAt(c, 0x0045BA50, 0x00448B6E);  // 00448B69 call 0x0045BA50
    c.eax = R32(0x921CBCu);  // 00448B6E mov eax, [0x00921CBC]
    c.esp = c.esp + 0x38u;  // 00448B73 add esp, 0x38
    if (c.eax != 0) {  // 00448B78 jz 0x00448B7F
        c.ecx = c.eax + 0x4u;  // 00448B7A lea ecx, [eax+0x04]
        goto loc_00448B81;  // 00448B7D jmp 0x00448B81
    }
    c.ecx = 0u;  // 00448B7F xor ecx, ecx
loc_00448B81:
    LoadSS(c, 0, R32(0x83EB24u));  // 00448B81 movss xmm0, dword ptr [0x0083EB24]
    LoadSS(c, 1, R32(0x83EBF8u));  // 00448B89 movss xmm1, dword ptr [0x0083EBF8]
    c.edx = c.esp + 0x28u;  // 00448B91 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00448B95 push edx
    c.eax = c.esp + 0x20u;  // 00448B96 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00448B9A push eax
    c.edx = c.esp + 0x20u;  // 00448B9B lea edx, [esp+0x20]
    Push(c, c.edx);  // 00448B9F push edx
    c.eax = c.esp + 0x20u;  // 00448BA0 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00448BA4 push eax
    c.edx = c.esp + 0x20u;  // 00448BA5 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00448BA9 push edx
    c.eax = c.esp + 0x20u;  // 00448BAA lea eax, [esp+0x20]
    Push(c, c.eax);  // 00448BAE push eax
    c.edx = c.esp + 0x4Cu;  // 00448BAF lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00448BB3 push edx
    c.eax = c.esp + 0x24u;  // 00448BB4 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00448BB8 push eax
    Push(c, c.ecx);  // 00448BB9 push ecx
    c.ecx = R32(c.ecx);  // 00448BBA mov ecx, [ecx]
    c.eax = c.esp;  // 00448BBC mov eax, esp
    Push(c, 0x1665C0u);  // 00448BBE push 0x1665C0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00448BC3 movss [esp+0x50], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00448BC9 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x7F7E20u));  // 00448BCF movss xmm0, dword ptr [0x007F7E20]
    Push(c, 0x0u);  // 00448BD7 push 0x00
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00448BD9 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x7F7E1Cu));  // 00448BDF movss xmm0, dword ptr [0x007F7E1C]
    Push(c, 0x0u);  // 00448BE7 push 0x00
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00448BE9 movss [esp+0x4C], xmm1
    LoadSS(c, 1, R32(0x83ECE8u));  // 00448BEF movss xmm1, dword ptr [0x0083ECE8]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00448BF7 movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x7F7E18u));  // 00448BFD movss xmm0, dword ptr [0x007F7E18]
    Push(c, 0x0u);  // 00448C05 push 0x00
    Push(c, 0x0u);  // 00448C07 push 0x00
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 00448C09 movss [esp+0x50], xmm1
    W32(c.esp + 0x48u, 0xDu);  // 00448C0F mov dword ptr [esp+0x48], 0x0D
    W32(c.esp + 0x44u, c.edi);  // 00448C17 mov [esp+0x44], edi
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00448C1B movss [esp+0x74], xmm0
    W32(c.esp + 0x40u, c.esi);  // 00448C21 mov [esp+0x40], esi
    W32(c.eax, c.ecx);  // 00448C25 mov [eax], ecx
    CallAt(c, 0x0045BA50, 0x00448C2C);  // 00448C27 call 0x0045BA50
    c.esp = c.esp + 0x38u;  // 00448C2C add esp, 0x38
    c.edi = Pop(c);  // 00448C2F pop edi
    c.esi = Pop(c);  // 00448C30 pop esi
    c.esp = c.esp + 0x38u;  // 00448C31 add esp, 0x38
    return Ret(c);  // 00448C34 ret
}

// BroLvl_prologue_TruckDrones (0044CFB0): event 1's truck drones: the script_model entities named event1_drones found and each given its model (HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230); runs on into its loop at 0x44D145
void BroLvl_prologue_TruckDrones(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0044CFB0 push 0xFFFFFFFF
    Push(c, 0x33D398u);  // 0044CFB2 push 0x33D398
    c.eax = R32(c.fs_base);  // 0044CFB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0044CFBD push eax
    W32(c.fs_base, c.esp);  // 0044CFBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x70u;  // 0044CFC5 sub esp, 0x70
    Push(c, c.ebx);  // 0044CFC8 push ebx
    Push(c, c.ebp);  // 0044CFC9 push ebp
    Push(c, c.esi);  // 0044CFCA push esi
    Push(c, c.edi);  // 0044CFCB push edi
    c.ebx = 0u;  // 0044CFCC xor ebx, ebx
    Push(c, c.ebx);  // 0044CFCE push ebx
    c.ecx = c.esp + 0x18u;  // 0044CFCF lea ecx, [esp+0x18]
    c.edi = 0x2u;  // 0044CFD3 mov edi, 0x02
    CallAt(c, 0x0011D5D0, 0x0044CFDD);  // 0044CFD8 call 0x0011D5D0
    c.ebp = R32(c.esp + 0x94u);  // 0044CFDD mov ebp, [esp+0x94]
    W32(c.esp + 0x88u, c.ebx);  // 0044CFE4 mov [esp+0x88], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0044CFEB mov [esp+0x28], ebx
    if (c.edi != 0x3u) {  // 0044CFF3 jz 0x0044CFFA
        if (c.edi != 0x8u) goto loc_0044CFFB;  // 0044CFF8 jnz 0x0044CFFB
    }
    c.edi = c.edi + 1u;  // 0044CFFA inc edi
loc_0044CFFB:
    Push(c, 0x83AB98u);  // 0044CFFB push 0x83AB98
    c.ecx = c.esp + 0x20u;  // 0044D000 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0044D009);  // 0044D004 call 0x0011EB50
    c.eax = c.esp + 0x74u;  // 0044D009 lea eax, [esp+0x74]
    Push(c, c.ebp);  // 0044D00D push ebp
    Push(c, c.eax);  // 0044D00E push eax
    W8(c.esp + 0x90u, uint8_t(0x1u));  // 0044D00F mov byte ptr [esp+0x90], 0x01
    CallAt(c, R32(0x922B20u), 0x0044D01D);  // 0044D017 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0044D01D mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 0044D01F mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 0044D023 mov edx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.edx);  // 0044D026 mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 0044D02A mov eax, [eax+0x08]
    Push(c, c.ebx);  // 0044D02D push ebx
    c.ecx = c.esp + 0x5Cu;  // 0044D02E lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0044D032 push ecx
    c.edx = c.esp + 0x2Cu;  // 0044D033 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0044D037 push edx
    W32(c.esp + 0x6Cu, c.eax);  // 0044D038 mov [esp+0x6C], eax
    CallAt(c, R32(0x9222F0u), 0x0044D042);  // 0044D03C call [0x009222F0]
    c.esi = c.eax;  // 0044D042 mov esi, eax
    c.esp = c.esp + 0x14u;  // 0044D044 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0044D047 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.esi);  // 0044D04B mov [esp+0x10], esi
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0044D04F mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011D640, 0x0044D05B);  // 0044D056 call 0x0011D640
    Push(c, 0x7F6644u);  // 0044D05B push 0x7F6644
    c.ecx = c.esp + 0x24u;  // 0044D060 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0044D069);  // 0044D064 call 0x0011EB50
    Push(c, c.ecx);  // 0044D069 push ecx
    c.eax = c.esp + 0x24u;  // 0044D06A lea eax, [esp+0x24]
    c.ecx = c.esp;  // 0044D06E mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044D070 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0044D074 push eax
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 0044D075 mov byte ptr [esp+0x90], 0x02
    CallAt(c, 0x0011D5E0, 0x0044D082);  // 0044D07D call 0x0011D5E0
    Push(c, c.esi);  // 0044D082 push esi
    CallAt(c, R32(0x922C44u), 0x0044D089);  // 0044D083 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0044D089 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0044D08C lea ecx, [esp+0x20]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0044D090 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011D640, 0x0044D09C);  // 0044D097 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 0044D09C lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0044D0A0 push ecx
    c.ecx = c.esp + 0x14u;  // 0044D0A1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011A170, 0x0044D0AA);  // 0044D0A5 call 0x0011A170
    Push(c, c.eax);  // 0044D0AA push eax
    c.edx = c.esp + 0x44u;  // 0044D0AB lea edx, [esp+0x44]
    Push(c, c.edx);  // 0044D0AF push edx
    W8(c.esp + 0x90u, uint8_t(0x3u));  // 0044D0B0 mov byte ptr [esp+0x90], 0x03
    CallAt(c, 0x0011D8B0, 0x0044D0BD);  // 0044D0B8 call 0x0011D8B0
    c.ecx = R32(0x921CBCu);  // 0044D0BD mov ecx, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0044D0C3 add esp, 0x08
    Push(c, c.eax);  // 0044D0C6 push eax
    c.ecx = c.ecx + 0x814u;  // 0044D0C7 add ecx, 0x814
    CallAt(c, 0x004642B0, 0x0044D0D2);  // 0044D0CD call 0x004642B0
    c.eax = R32(c.eax + 0xCu);  // 0044D0D2 mov eax, [eax+0x0C]
    Push(c, c.eax);  // 0044D0D5 push eax
    CallAt(c, R32(0x92222Cu), 0x0044D0DC);  // 0044D0D6 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0044D0DC add esp, 0x04
    c.ecx = c.esp + 0x2Cu;  // 0044D0DF lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, c.eax);  // 0044D0E3 mov [esp+0x18], eax
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0044D0E7 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011D640, 0x0044D0F3);  // 0044D0EE call 0x0011D640
    c.eax = c.esp + 0x30u;  // 0044D0F3 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0044D0F7 push eax
    c.ecx = c.esp + 0x14u;  // 0044D0F8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011A170, 0x0044D101);  // 0044D0FC call 0x0011A170
    c.ecx = c.esp + 0x18u;  // 0044D101 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0044D105 push ecx
    Push(c, c.eax);  // 0044D106 push eax
    c.edx = c.esp + 0x4Cu;  // 0044D107 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0044D10B push edx
    W8(c.esp + 0x94u, uint8_t(0x4u));  // 0044D10C mov byte ptr [esp+0x94], 0x04
    CallAt(c, 0x0011D8B0, 0x0044D119);  // 0044D114 call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 0044D119 add esp, 0x08
    Push(c, c.eax);  // 0044D11C push eax
    c.ecx = R32(0x921CBCu);  // 0044D11D mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x814u;  // 0044D123 add ecx, 0x814
    CallAt(c, 0x004642B0, 0x0044D12E);  // 0044D129 call 0x004642B0
    c.ecx = c.eax;  // 0044D12E mov ecx, eax
    CallAt(c, 0x00461230, 0x0044D135);  // 0044D130 call 0x00461230
    Push(c, c.ebx);  // 0044D135 push ebx
    Push(c, c.eax);  // 0044D136 push eax
    Push(c, c.esi);  // 0044D137 push esi
    CallAt(c, R32(0x922548u), 0x0044D13E);  // 0044D138 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0044D13E add esp, 0x0C
    c.ecx = c.esp + 0x30u;  // 0044D141 lea ecx, [esp+0x30]
    return Jump(c, 0x0044D145);  // 0044D141 runs on into 0044D145
}

// BroLvl_prologue_TruckDrones_Model (0044D100): a piece of BroLvl_prologue_TruckDrones: the drone's model name looked up (Scr_HashScriptString, HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230) and set (0x922548)
void BroLvl_prologue_TruckDrones_Model(X86Context& c) {
    W32(c.ebp + 0x5118244Cu, R32(c.ebp + 0x5118244Cu) - 1u);  // 0044D100 dec [ebp+0x5118244C]
    Push(c, c.eax);  // 0044D106 push eax
    c.edx = c.esp + 0x4Cu;  // 0044D107 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0044D10B push edx
    W8(c.esp + 0x94u, uint8_t(0x4u));  // 0044D10C mov byte ptr [esp+0x94], 0x04
    CallAt(c, 0x0011D8B0, 0x0044D119);  // 0044D114 call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 0044D119 add esp, 0x08
    Push(c, c.eax);  // 0044D11C push eax
    c.ecx = R32(0x921CBCu);  // 0044D11D mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x814u;  // 0044D123 add ecx, 0x814
    CallAt(c, 0x004642B0, 0x0044D12E);  // 0044D129 call 0x004642B0
    c.ecx = c.eax;  // 0044D12E mov ecx, eax
    CallAt(c, 0x00461230, 0x0044D135);  // 0044D130 call 0x00461230
    Push(c, c.ebx);  // 0044D135 push ebx
    Push(c, c.eax);  // 0044D136 push eax
    Push(c, c.esi);  // 0044D137 push esi
    CallAt(c, R32(0x922548u), 0x0044D13E);  // 0044D138 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0044D13E add esp, 0x0C
    c.ecx = c.esp + 0x30u;  // 0044D141 lea ecx, [esp+0x30]
    return Jump(c, 0x0044D145);  // 0044D141 runs on into 0044D145
}

// BroLvl_prologue_TruckDrones_Loop (0044D145): the loop of BroLvl_prologue_TruckDrones: each drone given its model, its gun (ScrField_drone_gun, tag_weapon_right) and a seat (tag_passenger with an index) and a thread (Scr_StartThread_ent_str_PROLOGUE)
void BroLvl_prologue_TruckDrones_Loop(X86Context& c) {
    goto loc_0044D145;
loc_0044CFF0:
    if (c.edi != 0x3u) {  // 0044CFF3 jz 0x0044CFFA
        if (c.edi != 0x8u) goto loc_0044CFFB;  // 0044CFF8 jnz 0x0044CFFB
    }
    c.edi = c.edi + 1u;  // 0044CFFA inc edi
loc_0044CFFB:
    Push(c, 0x83AB98u);  // 0044CFFB push 0x83AB98
    c.ecx = c.esp + 0x20u;  // 0044D000 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0044D009);  // 0044D004 call 0x0011EB50
    c.eax = c.esp + 0x74u;  // 0044D009 lea eax, [esp+0x74]
    Push(c, c.ebp);  // 0044D00D push ebp
    Push(c, c.eax);  // 0044D00E push eax
    W8(c.esp + 0x90u, uint8_t(0x1u));  // 0044D00F mov byte ptr [esp+0x90], 0x01
    CallAt(c, R32(0x922B20u), 0x0044D01D);  // 0044D017 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0044D01D mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 0044D01F mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 0044D023 mov edx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.edx);  // 0044D026 mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 0044D02A mov eax, [eax+0x08]
    Push(c, c.ebx);  // 0044D02D push ebx
    c.ecx = c.esp + 0x5Cu;  // 0044D02E lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0044D032 push ecx
    c.edx = c.esp + 0x2Cu;  // 0044D033 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0044D037 push edx
    W32(c.esp + 0x6Cu, c.eax);  // 0044D038 mov [esp+0x6C], eax
    CallAt(c, R32(0x9222F0u), 0x0044D042);  // 0044D03C call [0x009222F0]
    c.esi = c.eax;  // 0044D042 mov esi, eax
    c.esp = c.esp + 0x14u;  // 0044D044 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0044D047 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.esi);  // 0044D04B mov [esp+0x10], esi
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0044D04F mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011D640, 0x0044D05B);  // 0044D056 call 0x0011D640
    Push(c, 0x7F6644u);  // 0044D05B push 0x7F6644
    c.ecx = c.esp + 0x24u;  // 0044D060 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0044D069);  // 0044D064 call 0x0011EB50
    Push(c, c.ecx);  // 0044D069 push ecx
    c.eax = c.esp + 0x24u;  // 0044D06A lea eax, [esp+0x24]
    c.ecx = c.esp;  // 0044D06E mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044D070 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0044D074 push eax
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 0044D075 mov byte ptr [esp+0x90], 0x02
    CallAt(c, 0x0011D5E0, 0x0044D082);  // 0044D07D call 0x0011D5E0
    Push(c, c.esi);  // 0044D082 push esi
    CallAt(c, R32(0x922C44u), 0x0044D089);  // 0044D083 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0044D089 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0044D08C lea ecx, [esp+0x20]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0044D090 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011D640, 0x0044D09C);  // 0044D097 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 0044D09C lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0044D0A0 push ecx
    c.ecx = c.esp + 0x14u;  // 0044D0A1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011A170, 0x0044D0AA);  // 0044D0A5 call 0x0011A170
    Push(c, c.eax);  // 0044D0AA push eax
    c.edx = c.esp + 0x44u;  // 0044D0AB lea edx, [esp+0x44]
    Push(c, c.edx);  // 0044D0AF push edx
    W8(c.esp + 0x90u, uint8_t(0x3u));  // 0044D0B0 mov byte ptr [esp+0x90], 0x03
    CallAt(c, 0x0011D8B0, 0x0044D0BD);  // 0044D0B8 call 0x0011D8B0
    c.ecx = R32(0x921CBCu);  // 0044D0BD mov ecx, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0044D0C3 add esp, 0x08
    Push(c, c.eax);  // 0044D0C6 push eax
    c.ecx = c.ecx + 0x814u;  // 0044D0C7 add ecx, 0x814
    CallAt(c, 0x004642B0, 0x0044D0D2);  // 0044D0CD call 0x004642B0
    c.eax = R32(c.eax + 0xCu);  // 0044D0D2 mov eax, [eax+0x0C]
    Push(c, c.eax);  // 0044D0D5 push eax
    CallAt(c, R32(0x92222Cu), 0x0044D0DC);  // 0044D0D6 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0044D0DC add esp, 0x04
    c.ecx = c.esp + 0x2Cu;  // 0044D0DF lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, c.eax);  // 0044D0E3 mov [esp+0x18], eax
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0044D0E7 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011D640, 0x0044D0F3);  // 0044D0EE call 0x0011D640
    c.eax = c.esp + 0x30u;  // 0044D0F3 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0044D0F7 push eax
    c.ecx = c.esp + 0x14u;  // 0044D0F8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011A170, 0x0044D101);  // 0044D0FC call 0x0011A170
    c.ecx = c.esp + 0x18u;  // 0044D101 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0044D105 push ecx
    Push(c, c.eax);  // 0044D106 push eax
    c.edx = c.esp + 0x4Cu;  // 0044D107 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0044D10B push edx
    W8(c.esp + 0x94u, uint8_t(0x4u));  // 0044D10C mov byte ptr [esp+0x94], 0x04
    CallAt(c, 0x0011D8B0, 0x0044D119);  // 0044D114 call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 0044D119 add esp, 0x08
    Push(c, c.eax);  // 0044D11C push eax
    c.ecx = R32(0x921CBCu);  // 0044D11D mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x814u;  // 0044D123 add ecx, 0x814
    CallAt(c, 0x004642B0, 0x0044D12E);  // 0044D129 call 0x004642B0
    c.ecx = c.eax;  // 0044D12E mov ecx, eax
    CallAt(c, 0x00461230, 0x0044D135);  // 0044D130 call 0x00461230
    Push(c, c.ebx);  // 0044D135 push ebx
    Push(c, c.eax);  // 0044D136 push eax
    Push(c, c.esi);  // 0044D137 push esi
    CallAt(c, R32(0x922548u), 0x0044D13E);  // 0044D138 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0044D13E add esp, 0x0C
    c.ecx = c.esp + 0x30u;  // 0044D141 lea ecx, [esp+0x30]
loc_0044D145:
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0044D145 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011D640, 0x0044D151);  // 0044D14C call 0x0011D640
    Push(c, 0x4u);  // 0044D151 push 0x04
    Push(c, c.esi);  // 0044D153 push esi
    CallAt(c, R32(0x922348u), 0x0044D15A);  // 0044D154 call [0x00922348]
    c.eax = R32(0x921CBCu);  // 0044D15A mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x508u);  // 0044D15F mov ecx, [eax+0x508]
    c.edx = R32(0x922EC0u);  // 0044D165 mov edx, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 0044D16B add esp, 0x08
    if (c.ecx == c.edx) {  // 0044D170 jnz 0x0044D17D
        W32(c.eax + 0x508u, c.ebx);  // 0044D172 mov [eax+0x508], ebx
        c.eax = R32(0x921CBCu);  // 0044D178 mov eax, [0x00921CBC]
    }
    W32(c.eax + 0x508u, R32(c.eax + 0x508u) + 1u);  // 0044D17D inc [eax+0x508]
    c.eax = c.esp + 0x34u;  // 0044D183 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0044D187 push eax
    c.ecx = c.esp + 0x14u;  // 0044D188 lea ecx, [esp+0x14]
    CallAt(c, 0x0011A170, 0x0044D191);  // 0044D18C call 0x0011A170
    Push(c, c.eax);  // 0044D191 push eax
    c.ecx = c.esp + 0x4Cu;  // 0044D192 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0044D196 push ecx
    W8(c.esp + 0x90u, uint8_t(0x5u));  // 0044D197 mov byte ptr [esp+0x90], 0x05
    CallAt(c, 0x0011D8B0, 0x0044D1A4);  // 0044D19F call 0x0011D8B0
    c.ecx = R32(0x921CBCu);  // 0044D1A4 mov ecx, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0044D1AA add esp, 0x08
    Push(c, c.eax);  // 0044D1AD push eax
    c.ecx = c.ecx + 0x274u;  // 0044D1AE add ecx, 0x274
    CallAt(c, 0x004642B0, 0x0044D1B9);  // 0044D1B4 call 0x004642B0
    c.eax = R32(c.eax + 0xCu);  // 0044D1B9 mov eax, [eax+0x0C]
    Push(c, c.eax);  // 0044D1BC push eax
    CallAt(c, R32(0x92222Cu), 0x0044D1C3);  // 0044D1BD call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0044D1C3 add esp, 0x04
    c.ecx = c.esp + 0x34u;  // 0044D1C6 lea ecx, [esp+0x34]
    W32(c.esp + 0x18u, c.eax);  // 0044D1CA mov [esp+0x18], eax
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0044D1CE mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011D640, 0x0044D1DA);  // 0044D1D5 call 0x0011D640
    c.edx = c.esp + 0x38u;  // 0044D1DA lea edx, [esp+0x38]
    Push(c, c.edx);  // 0044D1DE push edx
    c.ecx = c.esp + 0x14u;  // 0044D1DF lea ecx, [esp+0x14]
    CallAt(c, 0x0011A170, 0x0044D1E8);  // 0044D1E3 call 0x0011A170
    c.ecx = c.esp + 0x18u;  // 0044D1E8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0044D1EC push ecx
    Push(c, c.eax);  // 0044D1ED push eax
    c.edx = c.esp + 0x54u;  // 0044D1EE lea edx, [esp+0x54]
    Push(c, c.edx);  // 0044D1F2 push edx
    W8(c.esp + 0x94u, uint8_t(0x6u));  // 0044D1F3 mov byte ptr [esp+0x94], 0x06
    CallAt(c, 0x0011D8B0, 0x0044D200);  // 0044D1FB call 0x0011D8B0
    c.ecx = R32(0x921CBCu);  // 0044D200 mov ecx, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0044D206 add esp, 0x08
    Push(c, c.eax);  // 0044D209 push eax
    c.ecx = c.ecx + 0x274u;  // 0044D20A add ecx, 0x274
    CallAt(c, 0x004642B0, 0x0044D215);  // 0044D210 call 0x004642B0
    c.ecx = c.eax;  // 0044D215 mov ecx, eax
    CallAt(c, 0x00461230, 0x0044D21C);  // 0044D217 call 0x00461230
    Push(c, c.eax);  // 0044D21C push eax
    Push(c, c.ecx);  // 0044D21D push ecx
    c.eax = c.esp;  // 0044D21E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0044D220 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0044D224 mov [eax], esi
    CallAt(c, 0x0012B660, 0x0044D22B);  // 0044D226 call 0x0012B660
    c.esp = c.esp + 0x4u;  // 0044D22B add esp, 0x04
    c.ecx = c.eax;  // 0044D22E mov ecx, eax
    CallAt(c, 0x0011D600, 0x0044D235);  // 0044D230 call 0x0011D600
    c.ecx = c.esp + 0x38u;  // 0044D235 lea ecx, [esp+0x38]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0044D239 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011D640, 0x0044D245);  // 0044D240 call 0x0011D640
    Push(c, 0x831E14u);  // 0044D245 push 0x831E14
    c.ecx = c.esp + 0x28u;  // 0044D24A lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0044D253);  // 0044D24E call 0x0011EB50
    Push(c, c.ecx);  // 0044D253 push ecx
    c.eax = c.esp;  // 0044D254 mov eax, esp
    W8(c.esp + 0x8Cu, uint8_t(0x7u));  // 0044D256 mov byte ptr [esp+0x8C], 0x07
    W32(c.esp + 0x1Cu, c.esp);  // 0044D25E mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0044D262 mov [eax], esi
    CallAt(c, 0x0012B660, 0x0044D269);  // 0044D264 call 0x0012B660
    Push(c, c.ebx);  // 0044D269 push ebx
    c.ecx = c.esp + 0x2Cu;  // 0044D26A lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0044D26E push ecx
    Push(c, c.eax);  // 0044D26F push eax
    Push(c, c.esi);  // 0044D270 push esi
    CallAt(c, R32(0x9224D0u), 0x0044D277);  // 0044D271 call [0x009224D0]
    c.esp = c.esp + 0x14u;  // 0044D277 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0044D27A lea ecx, [esp+0x24]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0044D27E mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011D640, 0x0044D28A);  // 0044D285 call 0x0011D640
    c.ecx = R32(0x921CBCu);  // 0044D28A mov ecx, [0x00921CBC]
    c.edx = c.esp + 0x10u;  // 0044D290 lea edx, [esp+0x10]
    c.ecx = c.ecx + 0x770u;  // 0044D294 add ecx, 0x770
    Push(c, c.edx);  // 0044D29A push edx
    CallAt(c, 0x00015B50, 0x0044D2A0);  // 0044D29B call 0x00015B50
    Push(c, c.edi);  // 0044D2A0 push edi
    c.eax = c.esp + 0x40u;  // 0044D2A1 lea eax, [esp+0x40]
    Push(c, 0x7F5C18u);  // 0044D2A5 push 0x7F5C18
    Push(c, c.eax);  // 0044D2AA push eax
    CallAt(c, 0x0011A7D0, 0x0044D2B0);  // 0044D2AB call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 0044D2B0 add esp, 0x0C
    Push(c, c.eax);  // 0044D2B3 push eax
    c.ecx = c.esp + 0x18u;  // 0044D2B4 lea ecx, [esp+0x18]
    W8(c.esp + 0x8Cu, uint8_t(0x8u));  // 0044D2B8 mov byte ptr [esp+0x8C], 0x08
    CallAt(c, 0x0011D600, 0x0044D2C5);  // 0044D2C0 call 0x0011D600
    c.ecx = c.esp + 0x3Cu;  // 0044D2C5 lea ecx, [esp+0x3C]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0044D2C9 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011D640, 0x0044D2D5);  // 0044D2D0 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 0044D2D5 xorps xmm0, xmm0
    Push(c, 0x1u);  // 0044D2D8 push 0x01
    c.ecx = c.esp + 0x60u;  // 0044D2DA lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0044D2DE push ecx
    c.edx = c.esp + 0x70u;  // 0044D2DF lea edx, [esp+0x70]
    Push(c, c.edx);  // 0044D2E3 push edx
    c.eax = c.esp + 0x20u;  // 0044D2E4 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0044D2E8 push eax
    Push(c, c.ebp);  // 0044D2E9 push ebp
    Push(c, c.esi);  // 0044D2EA push esi
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0044D2EB movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0044D2F1 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0044D2F7 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0044D2FD movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0044D306 movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0044D30F movss [esp+0x88], xmm0
    CallAt(c, R32(0x9224F4u), 0x0044D31E);  // 0044D318 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 0044D31E add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0044D321 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0044D325 push ecx
    Push(c, c.ecx);  // 0044D326 push ecx
    c.eax = c.esp;  // 0044D327 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0044D329 mov [esp+0x20], esp
    Push(c, 0x4230E0u);  // 0044D32D push 0x4230E0
    Push(c, c.ebx);  // 0044D332 push ebx
    Push(c, c.ebx);  // 0044D333 push ebx
    Push(c, c.ebx);  // 0044D334 push ebx
    Push(c, c.ebx);  // 0044D335 push ebx
    W32(c.eax, c.esi);  // 0044D336 mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x0044D33D);  // 0044D338 call 0x0045A7C0
    c.eax = R32(c.esp + 0x44u);  // 0044D33D mov eax, [esp+0x44]
    c.esp = c.esp + 0x1Cu;  // 0044D341 add esp, 0x1C
    c.edi = c.edi + 1u;  // 0044D344 inc edi
    c.eax = c.eax + 1u;  // 0044D345 inc eax
    c.edx = 0u;  // 0044D346 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(0x6u)) ? 1u : 0u);  // 0044D34B setl dl
    W32(c.esp + 0x28u, c.eax);  // 0044D34E mov [esp+0x28], eax
    c.eax = c.edx;  // 0044D352 mov eax, edx
    if (c.eax != c.ebx) goto loc_0044CFF0;  // 0044D356 jnz 0x0044CFF0
    c.ecx = c.esp + 0x14u;  // 0044D35C lea ecx, [esp+0x14]
    W32(c.esp + 0x88u, 0xFFFFFFFFu);  // 0044D360 mov dword ptr [esp+0x88], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0044D370);  // 0044D36B call 0x0011D640
    c.ecx = R32(c.esp + 0x80u);  // 0044D370 mov ecx, [esp+0x80]
    c.edi = Pop(c);  // 0044D377 pop edi
    c.esi = Pop(c);  // 0044D378 pop esi
    c.ebp = Pop(c);  // 0044D379 pop ebp
    W32(c.fs_base, c.ecx);  // 0044D37A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0044D381 pop ebx
    c.esp = c.esp + 0x7Cu;  // 0044D382 add esp, 0x7C
    return Ret(c);  // 0044D385 ret
}

// BroLvl_prologue_InitDialogueBloomfield (0044EDF0): Bloomfield's dialogue table: each line name (PRO_E02L03_BLO_* to PRO_E05*) stored under its key in the level's dialogue maps (HashMap_Index_PROLOGUE_464110, StringMap_Index_PROLOGUE_461120)
void BroLvl_prologue_InitDialogueBloomfield(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0044EDF0 sub esp, 0x08
    Push(c, c.esi);  // 0044EDF3 push esi
    Push(c, 0x7F8414u);  // 0044EDF4 push 0x7F8414
    c.eax = c.esp + 0x8u;  // 0044EDF9 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0044EDFD push eax
    c.ecx = c.esp + 0x10u;  // 0044EDFE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0044EE02 push ecx
    c.ecx = R32(0x921CBCu);  // 0044EE03 mov ecx, [0x00921CBC]
    c.esi = 0x1C593687u;  // 0044EE09 mov esi, 0x1C593687
    c.ecx = c.ecx + 0x124u;  // 0044EE0E add ecx, 0x124
    W32(c.esp + 0x10u, 0x8662E417u);  // 0044EE14 mov dword ptr [esp+0x10], 0x8662E417
    W32(c.esp + 0x14u, c.esi);  // 0044EE1C mov [esp+0x14], esi
    CallAt(c, 0x00464110, 0x0044EE25);  // 0044EE20 call 0x00464110
    c.ecx = c.eax;  // 0044EE25 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044EE2C);  // 0044EE27 call 0x00461120
    c.ecx = c.eax;  // 0044EE2C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044EE33);  // 0044EE2E call 0x0011DD20
    c.ecx = R32(0x921CBCu);  // 0044EE33 mov ecx, [0x00921CBC]
    Push(c, 0x7F83F8u);  // 0044EE39 push 0x7F83F8
    c.edx = c.esp + 0xCu;  // 0044EE3E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0044EE42 push edx
    c.eax = c.esp + 0xCu;  // 0044EE43 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0044EE47 push eax
    c.ecx = c.ecx + 0x124u;  // 0044EE48 add ecx, 0x124
    W32(c.esp + 0x14u, 0x839AAB5Bu);  // 0044EE4E mov dword ptr [esp+0x14], 0x839AAB5B
    W32(c.esp + 0x10u, c.esi);  // 0044EE56 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044EE5F);  // 0044EE5A call 0x00464110
    c.ecx = c.eax;  // 0044EE5F mov ecx, eax
    CallAt(c, 0x00461120, 0x0044EE66);  // 0044EE61 call 0x00461120
    c.ecx = c.eax;  // 0044EE66 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044EE6D);  // 0044EE68 call 0x0011DD20
    Push(c, 0x7F7B2Cu);  // 0044EE6D push 0x7F7B2C
    c.ecx = c.esp + 0xCu;  // 0044EE72 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044EE76 push ecx
    c.ecx = R32(0x921CBCu);  // 0044EE77 mov ecx, [0x00921CBC]
    c.edx = c.esp + 0xCu;  // 0044EE7D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0044EE81 push edx
    c.ecx = c.ecx + 0x124u;  // 0044EE82 add ecx, 0x124
    W32(c.esp + 0x14u, 0x48177856u);  // 0044EE88 mov dword ptr [esp+0x14], 0x48177856
    W32(c.esp + 0x10u, c.esi);  // 0044EE90 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044EE99);  // 0044EE94 call 0x00464110
    c.ecx = c.eax;  // 0044EE99 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044EEA0);  // 0044EE9B call 0x00461120
    c.ecx = c.eax;  // 0044EEA0 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044EEA7);  // 0044EEA2 call 0x0011DD20
    Push(c, 0x7F83E0u);  // 0044EEA7 push 0x7F83E0
    c.eax = c.esp + 0xCu;  // 0044EEAC lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0044EEB0 push eax
    c.ecx = c.esp + 0xCu;  // 0044EEB1 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044EEB5 push ecx
    c.ecx = R32(0x921CBCu);  // 0044EEB6 mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x124u;  // 0044EEBC add ecx, 0x124
    W32(c.esp + 0x14u, 0xD8F372CAu);  // 0044EEC2 mov dword ptr [esp+0x14], 0xD8F372CA
    W32(c.esp + 0x10u, c.esi);  // 0044EECA mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044EED3);  // 0044EECE call 0x00464110
    c.ecx = c.eax;  // 0044EED3 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044EEDA);  // 0044EED5 call 0x00461120
    c.ecx = c.eax;  // 0044EEDA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044EEE1);  // 0044EEDC call 0x0011DD20
    c.ecx = R32(0x921CBCu);  // 0044EEE1 mov ecx, [0x00921CBC]
    Push(c, 0x7F5EE8u);  // 0044EEE7 push 0x7F5EE8
    c.edx = c.esp + 0xCu;  // 0044EEEC lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0044EEF0 push edx
    c.eax = c.esp + 0xCu;  // 0044EEF1 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0044EEF5 push eax
    c.ecx = c.ecx + 0x124u;  // 0044EEF6 add ecx, 0x124
    W32(c.esp + 0x14u, 0xD8F372CAu);  // 0044EEFC mov dword ptr [esp+0x14], 0xD8F372CA
    W32(c.esp + 0x10u, c.esi);  // 0044EF04 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044EF0D);  // 0044EF08 call 0x00464110
    c.ecx = c.eax;  // 0044EF0D mov ecx, eax
    CallAt(c, 0x00461120, 0x0044EF14);  // 0044EF0F call 0x00461120
    c.ecx = c.eax;  // 0044EF14 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044EF1B);  // 0044EF16 call 0x0011DD20
    Push(c, 0x7F83C4u);  // 0044EF1B push 0x7F83C4
    c.ecx = c.esp + 0xCu;  // 0044EF20 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044EF24 push ecx
    c.ecx = R32(0x921CBCu);  // 0044EF25 mov ecx, [0x00921CBC]
    c.edx = c.esp + 0xCu;  // 0044EF2B lea edx, [esp+0x0C]
    W32(c.esp + 0x10u, 0xD13F2CDu);  // 0044EF2F mov dword ptr [esp+0x10], 0xD13F2CD
    W32(c.esp + 0xCu, c.esi);  // 0044EF37 mov [esp+0x0C], esi
    Push(c, c.edx);  // 0044EF3B push edx
    c.ecx = c.ecx + 0x124u;  // 0044EF3C add ecx, 0x124
    CallAt(c, 0x00464110, 0x0044EF47);  // 0044EF42 call 0x00464110
    c.ecx = c.eax;  // 0044EF47 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044EF4E);  // 0044EF49 call 0x00461120
    c.ecx = c.eax;  // 0044EF4E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044EF55);  // 0044EF50 call 0x0011DD20
    Push(c, 0x7F83ACu);  // 0044EF55 push 0x7F83AC
    c.eax = c.esp + 0xCu;  // 0044EF5A lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0044EF5E push eax
    c.ecx = c.esp + 0xCu;  // 0044EF5F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044EF63 push ecx
    c.ecx = R32(0x921CBCu);  // 0044EF64 mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x124u;  // 0044EF6A add ecx, 0x124
    W32(c.esp + 0x14u, 0x77510D2u);  // 0044EF70 mov dword ptr [esp+0x14], 0x77510D2
    W32(c.esp + 0x10u, c.esi);  // 0044EF78 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044EF81);  // 0044EF7C call 0x00464110
    c.ecx = c.eax;  // 0044EF81 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044EF88);  // 0044EF83 call 0x00461120
    c.ecx = c.eax;  // 0044EF88 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044EF8F);  // 0044EF8A call 0x0011DD20
    c.ecx = R32(0x921CBCu);  // 0044EF8F mov ecx, [0x00921CBC]
    Push(c, 0x7F696Cu);  // 0044EF95 push 0x7F696C
    c.edx = c.esp + 0xCu;  // 0044EF9A lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0044EF9E push edx
    c.eax = c.esp + 0xCu;  // 0044EF9F lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0044EFA3 push eax
    c.ecx = c.ecx + 0x124u;  // 0044EFA4 add ecx, 0x124
    W32(c.esp + 0x14u, 0x97475490u);  // 0044EFAA mov dword ptr [esp+0x14], 0x97475490
    W32(c.esp + 0x10u, c.esi);  // 0044EFB2 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044EFBB);  // 0044EFB6 call 0x00464110
    c.ecx = c.eax;  // 0044EFBB mov ecx, eax
    CallAt(c, 0x00461120, 0x0044EFC2);  // 0044EFBD call 0x00461120
    c.ecx = c.eax;  // 0044EFC2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044EFC9);  // 0044EFC4 call 0x0011DD20
    Push(c, 0x7F6384u);  // 0044EFC9 push 0x7F6384
    c.ecx = c.esp + 0xCu;  // 0044EFCE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044EFD2 push ecx
    c.ecx = R32(0x921CBCu);  // 0044EFD3 mov ecx, [0x00921CBC]
    c.edx = c.esp + 0xCu;  // 0044EFD9 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0044EFDD push edx
    c.ecx = c.ecx + 0x124u;  // 0044EFDE add ecx, 0x124
    W32(c.esp + 0x14u, 0xDDC0ED18u);  // 0044EFE4 mov dword ptr [esp+0x14], 0xDDC0ED18
    W32(c.esp + 0x10u, c.esi);  // 0044EFEC mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044EFF5);  // 0044EFF0 call 0x00464110
    c.ecx = c.eax;  // 0044EFF5 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044EFFC);  // 0044EFF7 call 0x00461120
    c.ecx = c.eax;  // 0044EFFC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F003);  // 0044EFFE call 0x0011DD20
    Push(c, 0x7F8390u);  // 0044F003 push 0x7F8390
    c.eax = c.esp + 0xCu;  // 0044F008 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0044F00C push eax
    c.ecx = c.esp + 0xCu;  // 0044F00D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044F011 push ecx
    c.ecx = R32(0x921CBCu);  // 0044F012 mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x124u;  // 0044F018 add ecx, 0x124
    W32(c.esp + 0x14u, 0x29718B2Eu);  // 0044F01E mov dword ptr [esp+0x14], 0x29718B2E
    W32(c.esp + 0x10u, c.esi);  // 0044F026 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044F02F);  // 0044F02A call 0x00464110
    c.ecx = c.eax;  // 0044F02F mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F036);  // 0044F031 call 0x00461120
    c.ecx = c.eax;  // 0044F036 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F03D);  // 0044F038 call 0x0011DD20
    c.ecx = R32(0x921CBCu);  // 0044F03D mov ecx, [0x00921CBC]
    Push(c, 0x7F8374u);  // 0044F043 push 0x7F8374
    c.edx = c.esp + 0xCu;  // 0044F048 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0044F04C push edx
    c.eax = c.esp + 0xCu;  // 0044F04D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0044F051 push eax
    c.ecx = c.ecx + 0x124u;  // 0044F052 add ecx, 0x124
    W32(c.esp + 0x14u, 0x210C8695u);  // 0044F058 mov dword ptr [esp+0x14], 0x210C8695
    W32(c.esp + 0x10u, c.esi);  // 0044F060 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044F069);  // 0044F064 call 0x00464110
    c.ecx = c.eax;  // 0044F069 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F070);  // 0044F06B call 0x00461120
    c.ecx = c.eax;  // 0044F070 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F077);  // 0044F072 call 0x0011DD20
    Push(c, 0x7F8358u);  // 0044F077 push 0x7F8358
    c.ecx = c.esp + 0xCu;  // 0044F07C lea ecx, [esp+0x0C]
    W32(c.esp + 0xCu, 0xC8C2DF73u);  // 0044F080 mov dword ptr [esp+0x0C], 0xC8C2DF73
    W32(c.esp + 0x8u, c.esi);  // 0044F088 mov [esp+0x08], esi
    Push(c, c.ecx);  // 0044F08C push ecx
    c.edx = c.esp + 0xCu;  // 0044F08D lea edx, [esp+0x0C]
    c.ecx = R32(0x921CBCu);  // 0044F091 mov ecx, [0x00921CBC]
    Push(c, c.edx);  // 0044F097 push edx
    c.ecx = c.ecx + 0x124u;  // 0044F098 add ecx, 0x124
    CallAt(c, 0x00464110, 0x0044F0A3);  // 0044F09E call 0x00464110
    c.ecx = c.eax;  // 0044F0A3 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F0AA);  // 0044F0A5 call 0x00461120
    c.ecx = c.eax;  // 0044F0AA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F0B1);  // 0044F0AC call 0x0011DD20
    Push(c, 0x7F833Cu);  // 0044F0B1 push 0x7F833C
    c.eax = c.esp + 0xCu;  // 0044F0B6 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0044F0BA push eax
    c.ecx = c.esp + 0xCu;  // 0044F0BB lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044F0BF push ecx
    c.ecx = R32(0x921CBCu);  // 0044F0C0 mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x124u;  // 0044F0C6 add ecx, 0x124
    W32(c.esp + 0x14u, 0x2873ACE1u);  // 0044F0CC mov dword ptr [esp+0x14], 0x2873ACE1
    W32(c.esp + 0x10u, c.esi);  // 0044F0D4 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044F0DD);  // 0044F0D8 call 0x00464110
    c.ecx = c.eax;  // 0044F0DD mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F0E4);  // 0044F0DF call 0x00461120
    c.ecx = c.eax;  // 0044F0E4 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F0EB);  // 0044F0E6 call 0x0011DD20
    c.ecx = R32(0x921CBCu);  // 0044F0EB mov ecx, [0x00921CBC]
    Push(c, 0x7F8320u);  // 0044F0F1 push 0x7F8320
    c.edx = c.esp + 0xCu;  // 0044F0F6 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0044F0FA push edx
    c.eax = c.esp + 0xCu;  // 0044F0FB lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0044F0FF push eax
    c.ecx = c.ecx + 0x124u;  // 0044F100 add ecx, 0x124
    W32(c.esp + 0x14u, 0xF808B693u);  // 0044F106 mov dword ptr [esp+0x14], 0xF808B693
    W32(c.esp + 0x10u, c.esi);  // 0044F10E mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044F117);  // 0044F112 call 0x00464110
    c.ecx = c.eax;  // 0044F117 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F11E);  // 0044F119 call 0x00461120
    c.ecx = c.eax;  // 0044F11E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F125);  // 0044F120 call 0x0011DD20
    Push(c, 0x7F8304u);  // 0044F125 push 0x7F8304
    c.ecx = c.esp + 0xCu;  // 0044F12A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044F12E push ecx
    c.ecx = R32(0x921CBCu);  // 0044F12F mov ecx, [0x00921CBC]
    c.edx = c.esp + 0xCu;  // 0044F135 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0044F139 push edx
    c.ecx = c.ecx + 0x124u;  // 0044F13A add ecx, 0x124
    W32(c.esp + 0x14u, 0xF9827CE3u);  // 0044F140 mov dword ptr [esp+0x14], 0xF9827CE3
    W32(c.esp + 0x10u, c.esi);  // 0044F148 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044F151);  // 0044F14C call 0x00464110
    c.ecx = c.eax;  // 0044F151 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F158);  // 0044F153 call 0x00461120
    c.ecx = c.eax;  // 0044F158 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F15F);  // 0044F15A call 0x0011DD20
    Push(c, 0x7F82ECu);  // 0044F15F push 0x7F82EC
    c.eax = c.esp + 0xCu;  // 0044F164 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0044F168 push eax
    c.ecx = c.esp + 0xCu;  // 0044F169 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044F16D push ecx
    c.ecx = R32(0x921CBCu);  // 0044F16E mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x124u;  // 0044F174 add ecx, 0x124
    W32(c.esp + 0x14u, 0x6E31D43u);  // 0044F17A mov dword ptr [esp+0x14], 0x6E31D43
    W32(c.esp + 0x10u, c.esi);  // 0044F182 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044F18B);  // 0044F186 call 0x00464110
    c.ecx = c.eax;  // 0044F18B mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F192);  // 0044F18D call 0x00461120
    c.ecx = c.eax;  // 0044F192 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F199);  // 0044F194 call 0x0011DD20
    c.ecx = R32(0x921CBCu);  // 0044F199 mov ecx, [0x00921CBC]
    Push(c, 0x7F82D0u);  // 0044F19F push 0x7F82D0
    c.edx = c.esp + 0xCu;  // 0044F1A4 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0044F1A8 push edx
    c.eax = c.esp + 0xCu;  // 0044F1A9 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0044F1AD push eax
    c.ecx = c.ecx + 0x124u;  // 0044F1AE add ecx, 0x124
    W32(c.esp + 0x14u, 0xECDCFB44u);  // 0044F1B4 mov dword ptr [esp+0x14], 0xECDCFB44
    W32(c.esp + 0x10u, c.esi);  // 0044F1BC mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044F1C5);  // 0044F1C0 call 0x00464110
    c.ecx = c.eax;  // 0044F1C5 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F1CC);  // 0044F1C7 call 0x00461120
    c.ecx = c.eax;  // 0044F1CC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F1D3);  // 0044F1CE call 0x0011DD20
    c.esi = Pop(c);  // 0044F1D3 pop esi
    c.esp = c.esp + 0x8u;  // 0044F1D4 add esp, 0x08
    return Ret(c);  // 0044F1D7 ret
}

// BroLvl_prologue_InitDialogueKelly (0044F1E0): Kelly's dialogue table: each line name (PRO_E02L01_KEL_* to PRO_E05*) stored under its key in the level's dialogue maps
void BroLvl_prologue_InitDialogueKelly(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0044F1E0 sub esp, 0x08
    Push(c, c.esi);  // 0044F1E3 push esi
    Push(c, 0x7F853Cu);  // 0044F1E4 push 0x7F853C
    c.eax = c.esp + 0x8u;  // 0044F1E9 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0044F1ED push eax
    c.ecx = c.esp + 0x10u;  // 0044F1EE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0044F1F2 push ecx
    c.ecx = R32(0x921CBCu);  // 0044F1F3 mov ecx, [0x00921CBC]
    c.esi = 0x6833DF9u;  // 0044F1F9 mov esi, 0x6833DF9
    c.ecx = c.ecx + 0x124u;  // 0044F1FE add ecx, 0x124
    W32(c.esp + 0x10u, 0x31BF7BAu);  // 0044F204 mov dword ptr [esp+0x10], 0x31BF7BA
    W32(c.esp + 0x14u, c.esi);  // 0044F20C mov [esp+0x14], esi
    CallAt(c, 0x00464110, 0x0044F215);  // 0044F210 call 0x00464110
    c.ecx = c.eax;  // 0044F215 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F21C);  // 0044F217 call 0x00461120
    c.ecx = c.eax;  // 0044F21C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F223);  // 0044F21E call 0x0011DD20
    c.ecx = R32(0x921CBCu);  // 0044F223 mov ecx, [0x00921CBC]
    Push(c, 0x7F8520u);  // 0044F229 push 0x7F8520
    c.edx = c.esp + 0xCu;  // 0044F22E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0044F232 push edx
    c.eax = c.esp + 0xCu;  // 0044F233 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0044F237 push eax
    c.ecx = c.ecx + 0x124u;  // 0044F238 add ecx, 0x124
    W32(c.esp + 0x14u, 0x231FF3Au);  // 0044F23E mov dword ptr [esp+0x14], 0x231FF3A
    W32(c.esp + 0x10u, c.esi);  // 0044F246 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044F24F);  // 0044F24A call 0x00464110
    c.ecx = c.eax;  // 0044F24F mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F256);  // 0044F251 call 0x00461120
    c.ecx = c.eax;  // 0044F256 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F25D);  // 0044F258 call 0x0011DD20
    Push(c, 0x7F8504u);  // 0044F25D push 0x7F8504
    c.ecx = c.esp + 0xCu;  // 0044F262 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044F266 push ecx
    c.ecx = R32(0x921CBCu);  // 0044F267 mov ecx, [0x00921CBC]
    c.edx = c.esp + 0xCu;  // 0044F26D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0044F271 push edx
    c.ecx = c.ecx + 0x124u;  // 0044F272 add ecx, 0x124
    W32(c.esp + 0x14u, 0xEBE9E618u);  // 0044F278 mov dword ptr [esp+0x14], 0xEBE9E618
    W32(c.esp + 0x10u, c.esi);  // 0044F280 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044F289);  // 0044F284 call 0x00464110
    c.ecx = c.eax;  // 0044F289 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F290);  // 0044F28B call 0x00461120
    c.ecx = c.eax;  // 0044F290 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F297);  // 0044F292 call 0x0011DD20
    Push(c, 0x7F84ECu);  // 0044F297 push 0x7F84EC
    c.eax = c.esp + 0xCu;  // 0044F29C lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0044F2A0 push eax
    c.ecx = c.esp + 0xCu;  // 0044F2A1 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044F2A5 push ecx
    c.ecx = R32(0x921CBCu);  // 0044F2A6 mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x124u;  // 0044F2AC add ecx, 0x124
    W32(c.esp + 0x14u, 0x4C1C08C1u);  // 0044F2B2 mov dword ptr [esp+0x14], 0x4C1C08C1
    W32(c.esp + 0x10u, c.esi);  // 0044F2BA mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044F2C3);  // 0044F2BE call 0x00464110
    c.ecx = c.eax;  // 0044F2C3 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F2CA);  // 0044F2C5 call 0x00461120
    c.ecx = c.eax;  // 0044F2CA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F2D1);  // 0044F2CC call 0x0011DD20
    c.ecx = R32(0x921CBCu);  // 0044F2D1 mov ecx, [0x00921CBC]
    Push(c, 0x7F84D0u);  // 0044F2D7 push 0x7F84D0
    c.edx = c.esp + 0xCu;  // 0044F2DC lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0044F2E0 push edx
    c.eax = c.esp + 0xCu;  // 0044F2E1 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0044F2E5 push eax
    c.ecx = c.ecx + 0x124u;  // 0044F2E6 add ecx, 0x124
    W32(c.esp + 0x14u, 0x3D689A30u);  // 0044F2EC mov dword ptr [esp+0x14], 0x3D689A30
    W32(c.esp + 0x10u, c.esi);  // 0044F2F4 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044F2FD);  // 0044F2F8 call 0x00464110
    c.ecx = c.eax;  // 0044F2FD mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F304);  // 0044F2FF call 0x00461120
    c.ecx = c.eax;  // 0044F304 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F30B);  // 0044F306 call 0x0011DD20
    Push(c, 0x7F84B4u);  // 0044F30B push 0x7F84B4
    c.ecx = c.esp + 0xCu;  // 0044F310 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044F314 push ecx
    c.ecx = R32(0x921CBCu);  // 0044F315 mov ecx, [0x00921CBC]
    c.edx = c.esp + 0xCu;  // 0044F31B lea edx, [esp+0x0C]
    W32(c.esp + 0x10u, 0x7B57F5DFu);  // 0044F31F mov dword ptr [esp+0x10], 0x7B57F5DF
    W32(c.esp + 0xCu, c.esi);  // 0044F327 mov [esp+0x0C], esi
    Push(c, c.edx);  // 0044F32B push edx
    c.ecx = c.ecx + 0x124u;  // 0044F32C add ecx, 0x124
    CallAt(c, 0x00464110, 0x0044F337);  // 0044F332 call 0x00464110
    c.ecx = c.eax;  // 0044F337 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F33E);  // 0044F339 call 0x00461120
    c.ecx = c.eax;  // 0044F33E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F345);  // 0044F340 call 0x0011DD20
    Push(c, 0x7F8498u);  // 0044F345 push 0x7F8498
    c.eax = c.esp + 0xCu;  // 0044F34A lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0044F34E push eax
    c.ecx = c.esp + 0xCu;  // 0044F34F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044F353 push ecx
    c.ecx = R32(0x921CBCu);  // 0044F354 mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x124u;  // 0044F35A add ecx, 0x124
    W32(c.esp + 0x14u, 0x17539D89u);  // 0044F360 mov dword ptr [esp+0x14], 0x17539D89
    W32(c.esp + 0x10u, c.esi);  // 0044F368 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044F371);  // 0044F36C call 0x00464110
    c.ecx = c.eax;  // 0044F371 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F378);  // 0044F373 call 0x00461120
    c.ecx = c.eax;  // 0044F378 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F37F);  // 0044F37A call 0x0011DD20
    c.ecx = R32(0x921CBCu);  // 0044F37F mov ecx, [0x00921CBC]
    Push(c, 0x7F847Cu);  // 0044F385 push 0x7F847C
    c.edx = c.esp + 0xCu;  // 0044F38A lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0044F38E push edx
    c.eax = c.esp + 0xCu;  // 0044F38F lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0044F393 push eax
    c.ecx = c.ecx + 0x124u;  // 0044F394 add ecx, 0x124
    W32(c.esp + 0x14u, 0x66044236u);  // 0044F39A mov dword ptr [esp+0x14], 0x66044236
    W32(c.esp + 0x10u, c.esi);  // 0044F3A2 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044F3AB);  // 0044F3A6 call 0x00464110
    c.ecx = c.eax;  // 0044F3AB mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F3B2);  // 0044F3AD call 0x00461120
    c.ecx = c.eax;  // 0044F3B2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F3B9);  // 0044F3B4 call 0x0011DD20
    Push(c, 0x7F6310u);  // 0044F3B9 push 0x7F6310
    c.ecx = c.esp + 0xCu;  // 0044F3BE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044F3C2 push ecx
    c.ecx = R32(0x921CBCu);  // 0044F3C3 mov ecx, [0x00921CBC]
    c.edx = c.esp + 0xCu;  // 0044F3C9 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0044F3CD push edx
    c.ecx = c.ecx + 0x124u;  // 0044F3CE add ecx, 0x124
    W32(c.esp + 0x14u, 0x15D74C43u);  // 0044F3D4 mov dword ptr [esp+0x14], 0x15D74C43
    W32(c.esp + 0x10u, c.esi);  // 0044F3DC mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044F3E5);  // 0044F3E0 call 0x00464110
    c.ecx = c.eax;  // 0044F3E5 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F3EC);  // 0044F3E7 call 0x00461120
    c.ecx = c.eax;  // 0044F3EC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F3F3);  // 0044F3EE call 0x0011DD20
    Push(c, 0x7F8460u);  // 0044F3F3 push 0x7F8460
    c.eax = c.esp + 0xCu;  // 0044F3F8 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0044F3FC push eax
    c.ecx = c.esp + 0xCu;  // 0044F3FD lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044F401 push ecx
    c.ecx = R32(0x921CBCu);  // 0044F402 mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x124u;  // 0044F408 add ecx, 0x124
    W32(c.esp + 0x14u, 0xE17B2053u);  // 0044F40E mov dword ptr [esp+0x14], 0xE17B2053
    W32(c.esp + 0x10u, c.esi);  // 0044F416 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044F41F);  // 0044F41A call 0x00464110
    c.ecx = c.eax;  // 0044F41F mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F426);  // 0044F421 call 0x00461120
    c.ecx = c.eax;  // 0044F426 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F42D);  // 0044F428 call 0x0011DD20
    c.ecx = R32(0x921CBCu);  // 0044F42D mov ecx, [0x00921CBC]
    Push(c, 0x7F8448u);  // 0044F433 push 0x7F8448
    c.edx = c.esp + 0xCu;  // 0044F438 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0044F43C push edx
    c.eax = c.esp + 0xCu;  // 0044F43D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0044F441 push eax
    c.ecx = c.ecx + 0x124u;  // 0044F442 add ecx, 0x124
    W32(c.esp + 0x14u, 0x40C72AF4u);  // 0044F448 mov dword ptr [esp+0x14], 0x40C72AF4
    W32(c.esp + 0x10u, c.esi);  // 0044F450 mov [esp+0x10], esi
    CallAt(c, 0x00464110, 0x0044F459);  // 0044F454 call 0x00464110
    c.ecx = c.eax;  // 0044F459 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F460);  // 0044F45B call 0x00461120
    c.ecx = c.eax;  // 0044F460 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F467);  // 0044F462 call 0x0011DD20
    Push(c, 0x7F8430u);  // 0044F467 push 0x7F8430
    c.ecx = c.esp + 0xCu;  // 0044F46C lea ecx, [esp+0x0C]
    W32(c.esp + 0xCu, 0x627BCCEu);  // 0044F470 mov dword ptr [esp+0x0C], 0x627BCCE
    W32(c.esp + 0x8u, c.esi);  // 0044F478 mov [esp+0x08], esi
    Push(c, c.ecx);  // 0044F47C push ecx
    c.edx = c.esp + 0xCu;  // 0044F47D lea edx, [esp+0x0C]
    c.ecx = R32(0x921CBCu);  // 0044F481 mov ecx, [0x00921CBC]
    Push(c, c.edx);  // 0044F487 push edx
    c.ecx = c.ecx + 0x124u;  // 0044F488 add ecx, 0x124
    CallAt(c, 0x00464110, 0x0044F493);  // 0044F48E call 0x00464110
    c.ecx = c.eax;  // 0044F493 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F49A);  // 0044F495 call 0x00461120
    c.ecx = c.eax;  // 0044F49A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F4A1);  // 0044F49C call 0x0011DD20
    c.esi = Pop(c);  // 0044F4A1 pop esi
    c.esp = c.esp + 0x8u;  // 0044F4A2 add esp, 0x08
    return Ret(c);  // 0044F4A5 ret
}

// BroLvl_prologue_SetupDrones (0044F690): the prologue_drones set-up: its model c_1stInffall_Multi_3A, worldmodel_m1 and G_TOMP_world weapon stored in the level's maps and the drone arrays reserved (EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE)
void BroLvl_prologue_SetupDrones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 0044F690 sub esp, 0x10
    c.ecx = R32(0x921CBCu);  // 0044F693 mov ecx, [0x00921CBC]
    Push(c, c.esi);  // 0044F699 push esi
    Push(c, c.edi);  // 0044F69A push edi
    Push(c, 0x7F498Cu);  // 0044F69B push 0x7F498C
    c.eax = c.esp + 0xCu;  // 0044F6A0 lea eax, [esp+0x0C]
    c.edi = 0x658F814Au;  // 0044F6A4 mov edi, 0x658F814A
    Push(c, c.eax);  // 0044F6A9 push eax
    c.ecx = c.ecx + 0x238u;  // 0044F6AA add ecx, 0x238
    W32(c.esp + 0x10u, c.edi);  // 0044F6B0 mov [esp+0x10], edi
    CallAt(c, 0x00461120, 0x0044F6B9);  // 0044F6B4 call 0x00461120
    c.ecx = c.eax;  // 0044F6B9 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F6C0);  // 0044F6BB call 0x0011DD20
    Push(c, 0x7F7244u);  // 0044F6C0 push 0x7F7244
    c.ecx = c.esp + 0xCu;  // 0044F6C5 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044F6C9 push ecx
    c.ecx = R32(0x921CBCu);  // 0044F6CA mov ecx, [0x00921CBC]
    c.edx = c.esp + 0x18u;  // 0044F6D0 lea edx, [esp+0x18]
    c.esi = 0u;  // 0044F6D4 xor esi, esi
    Push(c, c.edx);  // 0044F6D6 push edx
    c.ecx = c.ecx + 0x814u;  // 0044F6D7 add ecx, 0x814
    W32(c.esp + 0x14u, c.esi);  // 0044F6DD mov [esp+0x14], esi
    W32(c.esp + 0x1Cu, c.edi);  // 0044F6E1 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x0044F6EA);  // 0044F6E5 call 0x004642B0
    c.ecx = c.eax;  // 0044F6EA mov ecx, eax
    CallAt(c, 0x00461230, 0x0044F6F1);  // 0044F6EC call 0x00461230
    c.ecx = c.eax;  // 0044F6F1 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F6F8);  // 0044F6F3 call 0x0011DD20
    Push(c, 0x7F8584u);  // 0044F6F8 push 0x7F8584
    c.eax = c.esp + 0x14u;  // 0044F6FD lea eax, [esp+0x14]
    Push(c, c.eax);  // 0044F701 push eax
    c.ecx = c.esp + 0x10u;  // 0044F702 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0044F706 push ecx
    c.ecx = R32(0x921CBCu);  // 0044F707 mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x274u;  // 0044F70D add ecx, 0x274
    W32(c.esp + 0x1Cu, c.esi);  // 0044F713 mov [esp+0x1C], esi
    W32(c.esp + 0x14u, c.edi);  // 0044F717 mov [esp+0x14], edi
    CallAt(c, 0x004642B0, 0x0044F720);  // 0044F71B call 0x004642B0
    c.ecx = c.eax;  // 0044F720 mov ecx, eax
    CallAt(c, 0x00461230, 0x0044F727);  // 0044F722 call 0x00461230
    c.ecx = c.eax;  // 0044F727 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F72E);  // 0044F729 call 0x0011DD20
    c.ecx = R32(0x921CBCu);  // 0044F72E mov ecx, [0x00921CBC]
    Push(c, 0x7F8574u);  // 0044F734 push 0x7F8574
    c.edx = c.esp + 0x14u;  // 0044F739 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0044F73D push edx
    c.eax = c.esp + 0x10u;  // 0044F73E lea eax, [esp+0x10]
    Push(c, c.eax);  // 0044F742 push eax
    c.ecx = c.ecx + 0x274u;  // 0044F743 add ecx, 0x274
    W32(c.esp + 0x1Cu, 0x1u);  // 0044F749 mov dword ptr [esp+0x1C], 0x01
    W32(c.esp + 0x14u, c.edi);  // 0044F751 mov [esp+0x14], edi
    CallAt(c, 0x004642B0, 0x0044F75A);  // 0044F755 call 0x004642B0
    c.ecx = c.eax;  // 0044F75A mov ecx, eax
    CallAt(c, 0x00461230, 0x0044F761);  // 0044F75C call 0x00461230
    c.ecx = c.eax;  // 0044F761 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F768);  // 0044F763 call 0x0011DD20
    c.esi = R32(0x921CBCu);  // 0044F768 mov esi, [0x00921CBC]
    c.ecx = c.esp + 0x10u;  // 0044F76E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0044F772 push ecx
    c.edx = c.esp + 0xCu;  // 0044F773 lea edx, [esp+0x0C]
    c.esi = c.esi + 0x7C8u;  // 0044F777 add esi, 0x7C8
    Push(c, c.edx);  // 0044F77D push edx
    c.ecx = c.esi;  // 0044F77E mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 0044F780 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x0044F789);  // 0044F784 call 0x0045E6D0
    c.eax = R32(c.esp + 0x8u);  // 0044F789 mov eax, [esp+0x08]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0044F790 jnz 0x0044F7B2
        c.eax = R32(0x922EC0u);  // 0044F792 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x10u;  // 0044F797 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0044F79B push ecx
        c.edx = c.esp + 0xCu;  // 0044F79C lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0044F7A0 push edx
        c.ecx = c.esi;  // 0044F7A1 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 0044F7A3 mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, c.eax);  // 0044F7A7 mov [esp+0x1C], eax
        CallAt(c, 0x004608A0, 0x0044F7B0);  // 0044F7AB call 0x004608A0
        c.eax = R32(c.eax);  // 0044F7B0 mov eax, [eax]
    }
    c.ecx = R32(0x8C58B4u);  // 0044F7B2 mov ecx, [0x008C58B4]
    Push(c, c.ebx);  // 0044F7B8 push ebx
    W32(c.eax + 0xCu, c.ecx);  // 0044F7B9 mov [eax+0x0C], ecx
    c.ecx = R32(0x921CBCu);  // 0044F7BC mov ecx, [0x00921CBC]
    c.edx = c.esp + 0x14u;  // 0044F7C2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0044F7C6 push edx
    c.eax = c.esp + 0x10u;  // 0044F7C7 lea eax, [esp+0x10]
    c.ebx = 0x6E28ADC5u;  // 0044F7CB mov ebx, 0x6E28ADC5
    Push(c, c.eax);  // 0044F7D0 push eax
    c.ecx = c.ecx + 0x744u;  // 0044F7D1 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 0044F7D7 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0044F7DB mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x0044F7E4);  // 0044F7DF call 0x00464380
    c.ecx = c.eax;  // 0044F7E4 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0044F7EB);  // 0044F7E6 call 0x004612F0
    c.esi = c.eax;  // 0044F7EB mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0044F7ED mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0044F7F2 jnbe 0x0044F7FF
        Push(c, 0x4u);  // 0044F7F4 push 0x04
        Push(c, 0x1u);  // 0044F7F6 push 0x01
        c.ecx = c.esi;  // 0044F7F8 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0044F7FF);  // 0044F7FA call 0x0045D480
    }
    c.ecx = R32(0x8C5848u);  // 0044F7FF mov ecx, [0x008C5848]
    c.esi = R32(c.esi);  // 0044F805 mov esi, [esi]
    W32(c.esi, c.ecx);  // 0044F807 mov [esi], ecx
    c.ecx = R32(0x921CBCu);  // 0044F809 mov ecx, [0x00921CBC]
    c.edx = c.esp + 0x14u;  // 0044F80F lea edx, [esp+0x14]
    Push(c, c.edx);  // 0044F813 push edx
    c.eax = c.esp + 0x10u;  // 0044F814 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0044F818 push eax
    c.ecx = c.ecx + 0x744u;  // 0044F819 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 0044F81F mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0044F823 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x0044F82C);  // 0044F827 call 0x00464380
    c.ecx = c.eax;  // 0044F82C mov ecx, eax
    CallAt(c, 0x004612F0, 0x0044F833);  // 0044F82E call 0x004612F0
    c.esi = c.eax;  // 0044F833 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0044F839 jnbe 0x0044F846
        Push(c, 0x5u);  // 0044F83B push 0x05
        Push(c, 0x2u);  // 0044F83D push 0x02
        c.ecx = c.esi;  // 0044F83F mov ecx, esi
        CallAt(c, 0x0045D480, 0x0044F846);  // 0044F841 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0044F846 mov eax, [esi]
    c.ecx = R32(0x8C5854u);  // 0044F848 mov ecx, [0x008C5854]
    c.eax = c.eax + 0x4u;  // 0044F84E add eax, 0x04
    W32(c.eax, c.ecx);  // 0044F851 mov [eax], ecx
    c.ecx = R32(0x921CBCu);  // 0044F853 mov ecx, [0x00921CBC]
    c.edx = c.esp + 0x14u;  // 0044F859 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0044F85D push edx
    c.eax = c.esp + 0x10u;  // 0044F85E lea eax, [esp+0x10]
    Push(c, c.eax);  // 0044F862 push eax
    c.ecx = c.ecx + 0x744u;  // 0044F863 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 0044F869 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0044F86D mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x0044F876);  // 0044F871 call 0x00464380
    c.ecx = c.eax;  // 0044F876 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0044F87D);  // 0044F878 call 0x004612F0
    c.esi = c.eax;  // 0044F87D mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 0044F883 jnbe 0x0044F890
        Push(c, 0x6u);  // 0044F885 push 0x06
        Push(c, 0x3u);  // 0044F887 push 0x03
        c.ecx = c.esi;  // 0044F889 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0044F890);  // 0044F88B call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0044F890 mov eax, [esi]
    c.ecx = R32(0x8C58A8u);  // 0044F892 mov ecx, [0x008C58A8]
    c.eax = c.eax + 0x8u;  // 0044F898 add eax, 0x08
    W32(c.eax, c.ecx);  // 0044F89B mov [eax], ecx
    c.ecx = R32(0x921CBCu);  // 0044F89D mov ecx, [0x00921CBC]
    c.edx = c.esp + 0x14u;  // 0044F8A3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0044F8A7 push edx
    c.eax = c.esp + 0x10u;  // 0044F8A8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0044F8AC push eax
    c.ecx = c.ecx + 0x744u;  // 0044F8AD add ecx, 0x744
    W32(c.esp + 0x1Cu, 0xD5CDD358u);  // 0044F8B3 mov dword ptr [esp+0x1C], 0xD5CDD358
    W32(c.esp + 0x14u, c.edi);  // 0044F8BB mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x0044F8C4);  // 0044F8BF call 0x00464380
    c.ecx = c.eax;  // 0044F8C4 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0044F8CB);  // 0044F8C6 call 0x004612F0
    c.esi = c.eax;  // 0044F8CB mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0044F8CD mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0044F8D2 jnbe 0x0044F8DF
        Push(c, 0x4u);  // 0044F8D4 push 0x04
        Push(c, 0x1u);  // 0044F8D6 push 0x01
        c.ecx = c.esi;  // 0044F8D8 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0044F8DF);  // 0044F8DA call 0x0045D480
    }
    c.ecx = R32(0x8C589Cu);  // 0044F8DF mov ecx, [0x008C589C]
    c.esi = R32(c.esi);  // 0044F8E5 mov esi, [esi]
    W32(c.esi, c.ecx);  // 0044F8E7 mov [esi], ecx
    c.ecx = R32(0x921CBCu);  // 0044F8E9 mov ecx, [0x00921CBC]
    c.edx = c.esp + 0x14u;  // 0044F8EF lea edx, [esp+0x14]
    Push(c, c.edx);  // 0044F8F3 push edx
    c.eax = c.esp + 0x10u;  // 0044F8F4 lea eax, [esp+0x10]
    c.ebx = 0xFC1193Cu;  // 0044F8F8 mov ebx, 0xFC1193C
    Push(c, c.eax);  // 0044F8FD push eax
    c.ecx = c.ecx + 0x744u;  // 0044F8FE add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 0044F904 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0044F908 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x0044F911);  // 0044F90C call 0x00464380
    c.ecx = c.eax;  // 0044F911 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0044F918);  // 0044F913 call 0x004612F0
    c.esi = c.eax;  // 0044F918 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0044F91A mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0044F91F jnbe 0x0044F92C
        Push(c, 0x4u);  // 0044F921 push 0x04
        Push(c, 0x1u);  // 0044F923 push 0x01
        c.ecx = c.esi;  // 0044F925 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0044F92C);  // 0044F927 call 0x0045D480
    }
    c.ecx = R32(0x8C5890u);  // 0044F92C mov ecx, [0x008C5890]
    c.esi = R32(c.esi);  // 0044F932 mov esi, [esi]
    W32(c.esi, c.ecx);  // 0044F934 mov [esi], ecx
    c.ecx = R32(0x921CBCu);  // 0044F936 mov ecx, [0x00921CBC]
    c.edx = c.esp + 0x14u;  // 0044F93C lea edx, [esp+0x14]
    Push(c, c.edx);  // 0044F940 push edx
    c.eax = c.esp + 0x10u;  // 0044F941 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0044F945 push eax
    c.ecx = c.ecx + 0x744u;  // 0044F946 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 0044F94C mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0044F950 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x0044F959);  // 0044F954 call 0x00464380
    c.ecx = c.eax;  // 0044F959 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0044F960);  // 0044F95B call 0x004612F0
    c.esi = c.eax;  // 0044F960 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0044F966 jnbe 0x0044F973
        Push(c, 0x5u);  // 0044F968 push 0x05
        Push(c, 0x2u);  // 0044F96A push 0x02
        c.ecx = c.esi;  // 0044F96C mov ecx, esi
        CallAt(c, 0x0045D480, 0x0044F973);  // 0044F96E call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0044F973 mov eax, [esi]
    c.ecx = R32(0x8C5860u);  // 0044F975 mov ecx, [0x008C5860]
    c.eax = c.eax + 0x4u;  // 0044F97B add eax, 0x04
    W32(c.eax, c.ecx);  // 0044F97E mov [eax], ecx
    c.ecx = R32(0x921CBCu);  // 0044F980 mov ecx, [0x00921CBC]
    c.edx = c.esp + 0x14u;  // 0044F986 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0044F98A push edx
    c.eax = c.esp + 0x10u;  // 0044F98B lea eax, [esp+0x10]
    Push(c, c.eax);  // 0044F98F push eax
    c.ecx = c.ecx + 0x744u;  // 0044F990 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 0044F996 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0044F99A mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x0044F9A3);  // 0044F99E call 0x00464380
    c.ecx = c.eax;  // 0044F9A3 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0044F9AA);  // 0044F9A5 call 0x004612F0
    c.esi = c.eax;  // 0044F9AA mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 0044F9B0 jnbe 0x0044F9BD
        Push(c, 0x6u);  // 0044F9B2 push 0x06
        Push(c, 0x3u);  // 0044F9B4 push 0x03
        c.ecx = c.esi;  // 0044F9B6 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0044F9BD);  // 0044F9B8 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0044F9BD mov eax, [esi]
    c.ecx = R32(0x8C586Cu);  // 0044F9BF mov ecx, [0x008C586C]
    c.eax = c.eax + 0x8u;  // 0044F9C5 add eax, 0x08
    W32(c.eax, c.ecx);  // 0044F9C8 mov [eax], ecx
    c.ecx = R32(0x921CBCu);  // 0044F9CA mov ecx, [0x00921CBC]
    c.edx = c.esp + 0x14u;  // 0044F9D0 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0044F9D4 push edx
    c.eax = c.esp + 0x10u;  // 0044F9D5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0044F9D9 push eax
    c.ecx = c.ecx + 0x744u;  // 0044F9DA add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 0044F9E0 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0044F9E4 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x0044F9ED);  // 0044F9E8 call 0x00464380
    c.ecx = c.eax;  // 0044F9ED mov ecx, eax
    CallAt(c, 0x004612F0, 0x0044F9F4);  // 0044F9EF call 0x004612F0
    c.esi = c.eax;  // 0044F9F4 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x3u) {  // 0044F9FA jnbe 0x0044FA07
        Push(c, 0x7u);  // 0044F9FC push 0x07
        Push(c, 0x4u);  // 0044F9FE push 0x04
        c.ecx = c.esi;  // 0044FA00 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0044FA07);  // 0044FA02 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0044FA07 mov eax, [esi]
    c.ecx = R32(0x8C5878u);  // 0044FA09 mov ecx, [0x008C5878]
    c.eax = c.eax + 0xCu;  // 0044FA0F add eax, 0x0C
    W32(c.eax, c.ecx);  // 0044FA12 mov [eax], ecx
    c.ecx = R32(0x921CBCu);  // 0044FA14 mov ecx, [0x00921CBC]
    c.edx = c.esp + 0x14u;  // 0044FA1A lea edx, [esp+0x14]
    Push(c, c.edx);  // 0044FA1E push edx
    c.eax = c.esp + 0x10u;  // 0044FA1F lea eax, [esp+0x10]
    Push(c, c.eax);  // 0044FA23 push eax
    c.ecx = c.ecx + 0x744u;  // 0044FA24 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 0044FA2A mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0044FA2E mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x0044FA37);  // 0044FA32 call 0x00464380
    c.ecx = c.eax;  // 0044FA37 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0044FA3E);  // 0044FA39 call 0x004612F0
    c.esi = c.eax;  // 0044FA3E mov esi, eax
    ua = R32(c.esi + 0x8u); ub = 0x4u;
    c.ebx = Pop(c);  // 0044FA44 pop ebx
    if (ua > ub) {  // 0044FA45 jbe 0x0044FA5A
        c.esi = R32(c.esi);  // 0044FA47 mov esi, [esi]
        c.ecx = R32(0x8C5884u);  // 0044FA49 mov ecx, [0x008C5884]
        c.esi = c.esi + 0x10u;  // 0044FA4F add esi, 0x10
        c.edi = Pop(c);  // 0044FA52 pop edi
        W32(c.esi, c.ecx);  // 0044FA53 mov [esi], ecx
        c.esi = Pop(c);  // 0044FA55 pop esi
        c.esp = c.esp + 0x10u;  // 0044FA56 add esp, 0x10
        return Ret(c);  // 0044FA59 ret
    }
    Push(c, 0x8u);  // 0044FA5A push 0x08
    Push(c, 0x5u);  // 0044FA5C push 0x05
    c.ecx = c.esi;  // 0044FA5E mov ecx, esi
    CallAt(c, 0x0045D480, 0x0044FA65);  // 0044FA60 call 0x0045D480
    c.esi = R32(c.esi);  // 0044FA65 mov esi, [esi]
    c.edx = R32(0x8C5884u);  // 0044FA67 mov edx, [0x008C5884]
    c.esi = c.esi + 0x10u;  // 0044FA6D add esi, 0x10
    c.edi = Pop(c);  // 0044FA70 pop edi
    W32(c.esi, c.edx);  // 0044FA71 mov [esi], edx
    c.esi = Pop(c);  // 0044FA73 pop esi
    c.esp = c.esp + 0x10u;  // 0044FA74 add esp, 0x10
    return Ret(c);  // 0044FA77 ret
}

// BroLvl_prologue_ReserveDroneArrays (0044FA80): five drone entity arrays of the level (HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE) each reserved (DynArray_ReserveInt0_PROLOGUE)
void BroLvl_prologue_ReserveDroneArrays(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0044FA80 sub esp, 0x08
    Push(c, c.ebx);  // 0044FA83 push ebx
    Push(c, c.esi);  // 0044FA84 push esi
    Push(c, c.edi);  // 0044FA85 push edi
    c.eax = c.esp + 0xCu;  // 0044FA86 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0044FA8A push eax
    c.ecx = c.esp + 0x14u;  // 0044FA8B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0044FA8F push ecx
    c.ecx = R32(0x921CBCu);  // 0044FA90 mov ecx, [0x00921CBC]
    c.ebx = 0xFC1193Cu;  // 0044FA96 mov ebx, 0xFC1193C
    c.edi = 0x658F814Au;  // 0044FA9B mov edi, 0x658F814A
    c.ecx = c.ecx + 0x744u;  // 0044FAA0 add ecx, 0x744
    W32(c.esp + 0x14u, c.ebx);  // 0044FAA6 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.edi);  // 0044FAAA mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0044FAB3);  // 0044FAAE call 0x00464380
    c.ecx = c.eax;  // 0044FAB3 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0044FABA);  // 0044FAB5 call 0x004612F0
    c.esi = c.eax;  // 0044FABA mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0044FABC mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0044FAC1 jnbe 0x0044FACE
        Push(c, 0x4u);  // 0044FAC3 push 0x04
        Push(c, 0x1u);  // 0044FAC5 push 0x01
        c.ecx = c.esi;  // 0044FAC7 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0044FACE);  // 0044FAC9 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 0044FACE mov esi, [esi]
    c.edx = R32(0x8C5890u);  // 0044FAD0 mov edx, [0x008C5890]
    c.eax = c.esp + 0x10u;  // 0044FAD6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0044FADA push eax
    c.ecx = c.esp + 0x10u;  // 0044FADB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0044FADF push ecx
    W32(c.esi, c.edx);  // 0044FAE0 mov [esi], edx
    c.ecx = R32(0x921CBCu);  // 0044FAE2 mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x744u;  // 0044FAE8 add ecx, 0x744
    W32(c.esp + 0x18u, c.ebx);  // 0044FAEE mov [esp+0x18], ebx
    W32(c.esp + 0x14u, c.edi);  // 0044FAF2 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x0044FAFB);  // 0044FAF6 call 0x00464380
    c.ecx = c.eax;  // 0044FAFB mov ecx, eax
    CallAt(c, 0x004612F0, 0x0044FB02);  // 0044FAFD call 0x004612F0
    c.esi = c.eax;  // 0044FB02 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0044FB08 jnbe 0x0044FB15
        Push(c, 0x5u);  // 0044FB0A push 0x05
        Push(c, 0x2u);  // 0044FB0C push 0x02
        c.ecx = c.esi;  // 0044FB0E mov ecx, esi
        CallAt(c, 0x0045D480, 0x0044FB15);  // 0044FB10 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0044FB15 mov eax, [esi]
    c.edx = R32(0x8C5860u);  // 0044FB17 mov edx, [0x008C5860]
    c.eax = c.eax + 0x4u;  // 0044FB1D add eax, 0x04
    W32(c.eax, c.edx);  // 0044FB20 mov [eax], edx
    c.eax = c.esp + 0x10u;  // 0044FB22 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0044FB26 push eax
    c.ecx = c.esp + 0x10u;  // 0044FB27 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0044FB2B push ecx
    c.ecx = R32(0x921CBCu);  // 0044FB2C mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x744u;  // 0044FB32 add ecx, 0x744
    W32(c.esp + 0x18u, c.ebx);  // 0044FB38 mov [esp+0x18], ebx
    W32(c.esp + 0x14u, c.edi);  // 0044FB3C mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x0044FB45);  // 0044FB40 call 0x00464380
    c.ecx = c.eax;  // 0044FB45 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0044FB4C);  // 0044FB47 call 0x004612F0
    c.esi = c.eax;  // 0044FB4C mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 0044FB52 jnbe 0x0044FB5F
        Push(c, 0x6u);  // 0044FB54 push 0x06
        Push(c, 0x3u);  // 0044FB56 push 0x03
        c.ecx = c.esi;  // 0044FB58 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0044FB5F);  // 0044FB5A call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0044FB5F mov eax, [esi]
    c.edx = R32(0x8C586Cu);  // 0044FB61 mov edx, [0x008C586C]
    c.eax = c.eax + 0x8u;  // 0044FB67 add eax, 0x08
    W32(c.eax, c.edx);  // 0044FB6A mov [eax], edx
    c.eax = c.esp + 0x10u;  // 0044FB6C lea eax, [esp+0x10]
    Push(c, c.eax);  // 0044FB70 push eax
    c.ecx = c.esp + 0x10u;  // 0044FB71 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0044FB75 push ecx
    c.ecx = R32(0x921CBCu);  // 0044FB76 mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x744u;  // 0044FB7C add ecx, 0x744
    W32(c.esp + 0x18u, c.ebx);  // 0044FB82 mov [esp+0x18], ebx
    W32(c.esp + 0x14u, c.edi);  // 0044FB86 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x0044FB8F);  // 0044FB8A call 0x00464380
    c.ecx = c.eax;  // 0044FB8F mov ecx, eax
    CallAt(c, 0x004612F0, 0x0044FB96);  // 0044FB91 call 0x004612F0
    c.esi = c.eax;  // 0044FB96 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x3u) {  // 0044FB9C jnbe 0x0044FBA9
        Push(c, 0x7u);  // 0044FB9E push 0x07
        Push(c, 0x4u);  // 0044FBA0 push 0x04
        c.ecx = c.esi;  // 0044FBA2 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0044FBA9);  // 0044FBA4 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0044FBA9 mov eax, [esi]
    c.edx = R32(0x8C5878u);  // 0044FBAB mov edx, [0x008C5878]
    c.eax = c.eax + 0xCu;  // 0044FBB1 add eax, 0x0C
    W32(c.eax, c.edx);  // 0044FBB4 mov [eax], edx
    c.eax = c.esp + 0x10u;  // 0044FBB6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0044FBBA push eax
    c.ecx = c.esp + 0x10u;  // 0044FBBB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0044FBBF push ecx
    c.ecx = R32(0x921CBCu);  // 0044FBC0 mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x744u;  // 0044FBC6 add ecx, 0x744
    W32(c.esp + 0x18u, c.ebx);  // 0044FBCC mov [esp+0x18], ebx
    W32(c.esp + 0x14u, c.edi);  // 0044FBD0 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x0044FBD9);  // 0044FBD4 call 0x00464380
    c.ecx = c.eax;  // 0044FBD9 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0044FBE0);  // 0044FBDB call 0x004612F0
    c.esi = c.eax;  // 0044FBE0 mov esi, eax
    if (R32(c.esi + 0x8u) > 0x4u) {  // 0044FBE6 jbe 0x0044FBFC
        c.esi = R32(c.esi);  // 0044FBE8 mov esi, [esi]
        c.edx = R32(0x8C5884u);  // 0044FBEA mov edx, [0x008C5884]
        c.esi = c.esi + 0x10u;  // 0044FBF0 add esi, 0x10
        c.edi = Pop(c);  // 0044FBF3 pop edi
        W32(c.esi, c.edx);  // 0044FBF4 mov [esi], edx
        c.esi = Pop(c);  // 0044FBF6 pop esi
        c.ebx = Pop(c);  // 0044FBF7 pop ebx
        c.esp = c.esp + 0x8u;  // 0044FBF8 add esp, 0x08
        return Ret(c);  // 0044FBFB ret
    }
    Push(c, 0x8u);  // 0044FBFC push 0x08
    Push(c, 0x5u);  // 0044FBFE push 0x05
    c.ecx = c.esi;  // 0044FC00 mov ecx, esi
    CallAt(c, 0x0045D480, 0x0044FC07);  // 0044FC02 call 0x0045D480
    c.esi = R32(c.esi);  // 0044FC07 mov esi, [esi]
    c.eax = R32(0x8C5884u);  // 0044FC09 mov eax, [0x008C5884]
    c.esi = c.esi + 0x10u;  // 0044FC0E add esi, 0x10
    c.edi = Pop(c);  // 0044FC11 pop edi
    W32(c.esi, c.eax);  // 0044FC12 mov [esi], eax
    c.esi = Pop(c);  // 0044FC14 pop esi
    c.ebx = Pop(c);  // 0044FC15 pop ebx
    c.esp = c.esp + 0x8u;  // 0044FC16 add esp, 0x08
    return Ret(c);  // 0044FC19 ret
}

// BroLvl_prologue_RegisterFourKeys (0044FC20): four keys of the level's map (HashMap_Index_PROLOGUE_4641E0) each found or inserted (HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2)
void BroLvl_prologue_RegisterFourKeys(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0044FC20 sub esp, 0x10
    c.ecx = R32(0x921CBCu);  // 0044FC23 mov ecx, [0x00921CBC]
    Push(c, c.ebp);  // 0044FC29 push ebp
    Push(c, c.esi);  // 0044FC2A push esi
    Push(c, c.edi);  // 0044FC2B push edi
    c.eax = c.esp + 0xCu;  // 0044FC2C lea eax, [esp+0x0C]
    c.edi = 0x5B019DA9u;  // 0044FC30 mov edi, 0x5B019DA9
    Push(c, c.eax);  // 0044FC35 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0044FC36 add ecx, 0x19C
    W32(c.esp + 0x18u, c.edi);  // 0044FC3C mov [esp+0x18], edi
    W32(c.esp + 0x10u, 0xA1CCB130u);  // 0044FC40 mov dword ptr [esp+0x10], 0xA1CCB130
    CallAt(c, 0x004641E0, 0x0044FC4D);  // 0044FC48 call 0x004641E0
    c.ecx = c.esp + 0x14u;  // 0044FC4D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0044FC51 push ecx
    c.esi = c.eax;  // 0044FC52 mov esi, eax
    c.edx = c.esp + 0x10u;  // 0044FC54 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0044FC58 push edx
    c.ecx = c.esi;  // 0044FC59 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0044FC60);  // 0044FC5B call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 0044FC60 mov eax, [esp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 0044FC64 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 0044FC67 xor ebp, ebp
    if (c.eax == c.ecx) {  // 0044FC6B jnz 0x0044FC88
        c.eax = c.esp + 0x14u;  // 0044FC6D lea eax, [esp+0x14]
        Push(c, c.eax);  // 0044FC71 push eax
        c.ecx = c.esp + 0x10u;  // 0044FC72 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0044FC76 push ecx
        c.ecx = c.esi;  // 0044FC77 mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 0044FC79 mov [esp+0x1C], edi
        W32(c.esp + 0x20u, c.ebp);  // 0044FC7D mov [esp+0x20], ebp
        CallAt(c, 0x004608A0, 0x0044FC86);  // 0044FC81 call 0x004608A0
        c.eax = R32(c.eax);  // 0044FC86 mov eax, [eax]
    }
    c.edx = R32(0x8C5A1Cu);  // 0044FC88 mov edx, [0x008C5A1C]
    W32(c.eax + 0xCu, c.edx);  // 0044FC8E mov [eax+0x0C], edx
    c.ecx = R32(0x921CBCu);  // 0044FC91 mov ecx, [0x00921CBC]
    c.eax = c.esp + 0x14u;  // 0044FC97 lea eax, [esp+0x14]
    c.edi = 0x5B019DAAu;  // 0044FC9B mov edi, 0x5B019DAA
    Push(c, c.eax);  // 0044FCA0 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0044FCA1 add ecx, 0x19C
    W32(c.esp + 0x10u, c.edi);  // 0044FCA7 mov [esp+0x10], edi
    W32(c.esp + 0x18u, 0xA1CCB130u);  // 0044FCAB mov dword ptr [esp+0x18], 0xA1CCB130
    CallAt(c, 0x004641E0, 0x0044FCB8);  // 0044FCB3 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 0044FCB8 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044FCBC push ecx
    c.esi = c.eax;  // 0044FCBD mov esi, eax
    c.edx = c.esp + 0x18u;  // 0044FCBF lea edx, [esp+0x18]
    Push(c, c.edx);  // 0044FCC3 push edx
    c.ecx = c.esi;  // 0044FCC4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0044FCCB);  // 0044FCC6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 0044FCCB mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0044FCD2 jnz 0x0044FCEF
        c.eax = c.esp + 0x14u;  // 0044FCD4 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0044FCD8 push eax
        c.ecx = c.esp + 0x10u;  // 0044FCD9 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0044FCDD push ecx
        c.ecx = c.esi;  // 0044FCDE mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 0044FCE0 mov [esp+0x1C], edi
        W32(c.esp + 0x20u, c.ebp);  // 0044FCE4 mov [esp+0x20], ebp
        CallAt(c, 0x004608A0, 0x0044FCED);  // 0044FCE8 call 0x004608A0
        c.eax = R32(c.eax);  // 0044FCED mov eax, [eax]
    }
    c.edx = R32(0x8C5A28u);  // 0044FCEF mov edx, [0x008C5A28]
    W32(c.eax + 0xCu, c.edx);  // 0044FCF5 mov [eax+0x0C], edx
    c.ecx = R32(0x921CBCu);  // 0044FCF8 mov ecx, [0x00921CBC]
    c.eax = c.esp + 0x14u;  // 0044FCFE lea eax, [esp+0x14]
    c.edi = 0xC2D86CECu;  // 0044FD02 mov edi, 0xC2D86CEC
    Push(c, c.eax);  // 0044FD07 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0044FD08 add ecx, 0x19C
    W32(c.esp + 0x10u, c.edi);  // 0044FD0E mov [esp+0x10], edi
    W32(c.esp + 0x18u, 0xA1CCB133u);  // 0044FD12 mov dword ptr [esp+0x18], 0xA1CCB133
    CallAt(c, 0x004641E0, 0x0044FD1F);  // 0044FD1A call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 0044FD1F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044FD23 push ecx
    c.esi = c.eax;  // 0044FD24 mov esi, eax
    c.edx = c.esp + 0x18u;  // 0044FD26 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0044FD2A push edx
    c.ecx = c.esi;  // 0044FD2B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0044FD32);  // 0044FD2D call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 0044FD32 mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0044FD39 jnz 0x0044FD56
        c.eax = c.esp + 0x14u;  // 0044FD3B lea eax, [esp+0x14]
        Push(c, c.eax);  // 0044FD3F push eax
        c.ecx = c.esp + 0x10u;  // 0044FD40 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0044FD44 push ecx
        c.ecx = c.esi;  // 0044FD45 mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 0044FD47 mov [esp+0x1C], edi
        W32(c.esp + 0x20u, c.ebp);  // 0044FD4B mov [esp+0x20], ebp
        CallAt(c, 0x004608A0, 0x0044FD54);  // 0044FD4F call 0x004608A0
        c.eax = R32(c.eax);  // 0044FD54 mov eax, [eax]
    }
    c.edx = R32(0x8C5A34u);  // 0044FD56 mov edx, [0x008C5A34]
    W32(c.eax + 0xCu, c.edx);  // 0044FD5C mov [eax+0x0C], edx
    c.ecx = R32(0x921CBCu);  // 0044FD5F mov ecx, [0x00921CBC]
    c.eax = c.esp + 0x14u;  // 0044FD65 lea eax, [esp+0x14]
    c.edi = 0xC2D84CECu;  // 0044FD69 mov edi, 0xC2D84CEC
    Push(c, c.eax);  // 0044FD6E push eax
    c.ecx = c.ecx + 0x19Cu;  // 0044FD6F add ecx, 0x19C
    W32(c.esp + 0x10u, c.edi);  // 0044FD75 mov [esp+0x10], edi
    W32(c.esp + 0x18u, 0xA1CCB132u);  // 0044FD79 mov dword ptr [esp+0x18], 0xA1CCB132
    CallAt(c, 0x004641E0, 0x0044FD86);  // 0044FD81 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 0044FD86 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044FD8A push ecx
    c.esi = c.eax;  // 0044FD8B mov esi, eax
    c.edx = c.esp + 0x18u;  // 0044FD8D lea edx, [esp+0x18]
    Push(c, c.edx);  // 0044FD91 push edx
    c.ecx = c.esi;  // 0044FD92 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0044FD99);  // 0044FD94 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 0044FD99 mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0044FDA0 jnz 0x0044FDCD
        c.eax = c.esp + 0x14u;  // 0044FDA2 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0044FDA6 push eax
        c.ecx = c.esp + 0x10u;  // 0044FDA7 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0044FDAB push ecx
        c.ecx = c.esi;  // 0044FDAC mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 0044FDAE mov [esp+0x1C], edi
        W32(c.esp + 0x20u, c.ebp);  // 0044FDB2 mov [esp+0x20], ebp
        CallAt(c, 0x004608A0, 0x0044FDBB);  // 0044FDB6 call 0x004608A0
        c.eax = R32(c.eax);  // 0044FDBB mov eax, [eax]
        c.edx = R32(0x8C5A40u);  // 0044FDBD mov edx, [0x008C5A40]
        c.edi = Pop(c);  // 0044FDC3 pop edi
        c.esi = Pop(c);  // 0044FDC4 pop esi
        W32(c.eax + 0xCu, c.edx);  // 0044FDC5 mov [eax+0x0C], edx
        c.ebp = Pop(c);  // 0044FDC8 pop ebp
        c.esp = c.esp + 0x10u;  // 0044FDC9 add esp, 0x10
        return Ret(c);  // 0044FDCC ret
    }
    c.ecx = R32(0x8C5A40u);  // 0044FDCD mov ecx, [0x008C5A40]
    c.edi = Pop(c);  // 0044FDD3 pop edi
    c.esi = Pop(c);  // 0044FDD4 pop esi
    W32(c.eax + 0xCu, c.ecx);  // 0044FDD5 mov [eax+0x0C], ecx
    c.ebp = Pop(c);  // 0044FDD8 pop ebp
    c.esp = c.esp + 0x10u;  // 0044FDD9 add esp, 0x10
    return Ret(c);  // 0044FDDC ret
}

// BroLvl_prologue_StartCheckpointThread (00457FD0): the level's "checkpoint" value read (ScrValue_GetString22D8) and compared; by its hash (0x392E691B) and the stage words 0x4E43DFD6, 0x3DE9E600, 0x3DE9E603 a checkpoint thread started (0x922928, 0x92216C, Scr_AddThreadImport, 0x922324)
void BroLvl_prologue_StartCheckpointThread(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00457FD0 push 0xFFFFFFFF
    Push(c, 0x33DCA8u);  // 00457FD2 push 0x33DCA8
    c.eax = R32(c.fs_base);  // 00457FD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00457FDD push eax
    W32(c.fs_base, c.esp);  // 00457FDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00457FE5 sub esp, 0x14
    Push(c, c.ebx);  // 00457FE8 push ebx
    Push(c, c.esi);  // 00457FE9 push esi
    c.eax = c.esp + 0x14u;  // 00457FEA lea eax, [esp+0x14]
    Push(c, 0x8353B8u);  // 00457FEE push 0x8353B8
    Push(c, c.eax);  // 00457FF3 push eax
    W32(c.esp + 0x14u, 0x0u);  // 00457FF4 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011A6B0, 0x00458001);  // 00457FFC call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00458001 push 0x82DFEB
    c.ebx = 0x1u;  // 00458006 mov ebx, 0x01
    Push(c, c.eax);  // 0045800B push eax
    W32(c.esp + 0x34u, 0x0u);  // 0045800C mov dword ptr [esp+0x34], 0x00
    W32(c.esp + 0x1Cu, c.ebx);  // 00458014 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x0045801D);  // 00458018 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0045801D add esp, 0x10
    if ((c.eax & 0xFF) == 0) {  // 00458022 jnz 0x00458057
        c.ecx = c.esp + 0x10u;  // 00458024 lea ecx, [esp+0x10]
        Push(c, 0x8353B8u);  // 00458028 push 0x8353B8
        Push(c, c.ecx);  // 0045802D push ecx
        CallAt(c, 0x0011A6B0, 0x00458033);  // 0045802E call 0x0011A6B0
        W32(c.esp + 0x2Cu, c.ebx);  // 00458033 mov [esp+0x2C], ebx
        Push(c, 0x82E098u);  // 00458037 push 0x82E098
        c.ebx = 0x3u;  // 0045803C mov ebx, 0x03
        Push(c, c.eax);  // 00458041 push eax
        W32(c.esp + 0x1Cu, c.ebx);  // 00458042 mov [esp+0x1C], ebx
        CallAt(c, 0x0011D7C0, 0x0045804B);  // 00458046 call 0x0011D7C0
        c.esp = c.esp + 0x10u;  // 0045804B add esp, 0x10
        ua = (c.eax & 0xFF);
        W8(c.esp + 0xBu, uint8_t(0x1u));  // 00458050 mov byte ptr [esp+0x0B], 0x01
        if (ua == 0) goto loc_0045805C;  // 00458055 jz 0x0045805C
    }
    W8(c.esp + 0xBu, uint8_t(0x0u));  // 00458057 mov byte ptr [esp+0x0B], 0x00
loc_0045805C:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x24u, 0x0u);  // 0045805F mov dword ptr [esp+0x24], 0x00
    if ((ua & ub) != 0) {  // 00458067 jz 0x00458079
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 00458069 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x10u;  // 0045806C lea ecx, [esp+0x10]
        W32(c.esp + 0xCu, c.ebx);  // 00458070 mov [esp+0x0C], ebx
        CallAt(c, 0x0011D640, 0x00458079);  // 00458074 call 0x0011D640
    }
    c.esi = c.esi | 0xFFFFFFFFu;  // 00458079 or esi, 0xFFFFFFFF
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x24u, c.esi);  // 0045807F mov [esp+0x24], esi
    if ((ua & ub) != 0) {  // 00458083 jz 0x0045808E
        c.ecx = c.esp + 0x14u;  // 00458085 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D640, 0x0045808E);  // 00458089 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xBu)));  // 0045808E mov al, byte ptr [esp+0x0B]
    if ((c.eax & 0xFF) == 0) goto loc_004581C0;  // 00458094 jz 0x004581C0
    c.edx = c.esp + 0x14u;  // 0045809A lea edx, [esp+0x14]
    Push(c, 0x8353B8u);  // 0045809E push 0x8353B8
    Push(c, c.edx);  // 004580A3 push edx
    CallAt(c, 0x0011A6B0, 0x004580A9);  // 004580A4 call 0x0011A6B0
    Push(c, c.eax);  // 004580A9 push eax
    c.eax = c.esp + 0x24u;  // 004580AA lea eax, [esp+0x24]
    Push(c, c.eax);  // 004580AE push eax
    W32(c.esp + 0x34u, 0x2u);  // 004580AF mov dword ptr [esp+0x34], 0x02
    CallAt(c, 0x0011D8B0, 0x004580BC);  // 004580B7 call 0x0011D8B0
    c.esp = c.esp + 0x10u;  // 004580BC add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004580BF lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.esi);  // 004580C3 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004580CC);  // 004580C7 call 0x0011D640
    c.ecx = R32(0x921CBCu);  // 004580CC mov ecx, [0x00921CBC]
    W8(c.ecx + 0x260u, uint8_t(0x1u));  // 004580D2 mov byte ptr [ecx+0x260], 0x01
    c.eax = R32(c.esp + 0x18u);  // 004580D9 mov eax, [esp+0x18]
    if (c.eax != 0x392E691Bu) goto loc_00458130;  // 004580E2 jnz 0x00458130
    c.edx = R32(0x921CBCu);  // 004580E4 mov edx, [0x00921CBC]
    W32(c.edx + 0x844u, c.eax);  // 004580EA mov [edx+0x844], eax
    c.eax = R32(0x921CBCu);  // 004580F0 mov eax, [0x00921CBC]
    c.esi = R32(c.eax + 0x4u);  // 004580F5 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 004580F8 push 0x0C
    CallAt(c, R32(0x922928u), 0x00458100);  // 004580FA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00458100 add esp, 0x04
    if (c.eax != 0) {  // 00458105 jz 0x00458119
        W32(c.eax, 0x7F5BA0u);  // 00458107 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4571B0u);  // 0045810D mov dword ptr [eax+0x04], 0x4571B0
        W32(c.eax + 0x8u, c.esi);  // 00458114 mov [eax+0x08], esi
        goto loc_0045811B;  // 00458117 jmp 0x0045811B
    }
    c.eax = 0u;  // 00458119 xor eax, eax
loc_0045811B:
    Push(c, 0x0u);  // 0045811B push 0x00
    Push(c, c.eax);  // 0045811D push eax
    Push(c, c.esi);  // 0045811E push esi
    Push(c, 0x0u);  // 0045811F push 0x00
    Push(c, 0x0u);  // 00458121 push 0x00
    Push(c, 0x0u);  // 00458123 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0045812B);  // 00458125 call [0x0092216C]
    goto loc_004581B7;  // 0045812B jmp 0x004581B7
loc_00458130:
    if (c.eax == 0x3DE9E603u) {  // 00458135 jnz 0x0045815C
        c.ecx = R32(0x921CBCu);  // 00458137 mov ecx, [0x00921CBC]
        W32(c.ecx + 0x844u, c.eax);  // 0045813D mov [ecx+0x844], eax
        c.edx = R32(0x921CBCu);  // 00458143 mov edx, [0x00921CBC]
        Push(c, c.ecx);  // 00458149 push ecx
        c.ecx = R32(c.edx + 0x4u);  // 0045814A mov ecx, [edx+0x04]
        c.eax = c.esp;  // 0045814D mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0045814F mov [esp+0x18], esp
        W32(c.eax, c.ecx);  // 00458153 mov [eax], ecx
        Push(c, 0x456050u);  // 00458155 push 0x456050
        goto loc_004581AA;  // 0045815A jmp 0x004581AA
    }
    if (c.eax == 0x3DE9E600u) {  // 00458161 jnz 0x0045817D
        c.edx = R32(0x921CBCu);  // 00458163 mov edx, [0x00921CBC]
        Push(c, c.ecx);  // 00458169 push ecx
        W32(c.edx + 0x844u, c.eax);  // 0045816A mov [edx+0x844], eax
        W32(c.esp + 0x18u, c.esp);  // 00458170 mov [esp+0x18], esp
        c.eax = c.esp;  // 00458174 mov eax, esp
        Push(c, 0x44A8D0u);  // 00458176 push 0x44A8D0
        goto loc_0045819F;  // 0045817B jmp 0x0045819F
    }
    if (c.eax != 0x4E43DFD6u) goto loc_004581BA;  // 00458182 jnz 0x004581BA
    c.eax = R32(0x921CBCu);  // 00458184 mov eax, [0x00921CBC]
    Push(c, c.ecx);  // 00458189 push ecx
    W32(c.eax + 0x844u, 0x4E43DFD6u);  // 0045818A mov dword ptr [eax+0x844], 0x4E43DFD6
    W32(c.esp + 0x18u, c.esp);  // 00458194 mov [esp+0x18], esp
    c.eax = c.esp;  // 00458198 mov eax, esp
    Push(c, 0x44FDE0u);  // 0045819A push 0x44FDE0
loc_0045819F:
    c.ecx = R32(0x921CBCu);  // 0045819F mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x4u);  // 004581A5 mov edx, [ecx+0x04]
    W32(c.eax, c.edx);  // 004581A8 mov [eax], edx
loc_004581AA:
    Push(c, 0x0u);  // 004581AA push 0x00
    Push(c, 0x0u);  // 004581AC push 0x00
    Push(c, 0x0u);  // 004581AE push 0x00
    Push(c, 0x0u);  // 004581B0 push 0x00
    CallAt(c, 0x0011A910, 0x004581B7);  // 004581B2 call 0x0011A910
loc_004581B7:
    c.esp = c.esp + 0x18u;  // 004581B7 add esp, 0x18
loc_004581BA:
    CallAt(c, R32(0x922324u), 0x004581C0);  // 004581BA call [0x00922324]
loc_004581C0:
    c.ecx = R32(c.esp + 0x1Cu);  // 004581C0 mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 004581C4 pop esi
    W32(c.fs_base, c.ecx);  // 004581C5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004581CC pop ebx
    c.esp = c.esp + 0x20u;  // 004581CD add esp, 0x20
    return Ret(c);  // 004581D0 ret
}

// LevelScript_prologue_ModuleEntry (004588D0): the level module's entry: the engine's interface table (the second argument) called to register it, the script interface slots (0x922140) and the object callbacks set (Scr_SetObjectCallbacks), the level's functions stored in the table and the anim names (anim_main_*) registered
void LevelScript_prologue_ModuleEntry(X86Context& c) {
    Push(c, c.esi);  // 004588D0 push esi
    c.esi = R32(c.esp + 0xCu);  // 004588D1 mov esi, [esp+0x0C]
    CallAt(c, R32(c.esi + 0x90u), 0x004588DB);  // 004588D5 call [esi+0x90]
    c.eax = R32(c.esp + 0x8u);  // 004588DB mov eax, [esp+0x08]
    Push(c, 0x9Cu);  // 004588DF push 0x9C
    W32(c.eax, 0x922140u);  // 004588E4 mov dword ptr [eax], 0x922140
    Push(c, 0xD1Cu);  // 004588EA push 0xD1C
    W8(0x922164u, uint8_t(0x0u));  // 004588EF mov byte ptr [0x00922164], 0x00
    CallAt(c, R32(c.esi), 0x004588F8);  // 004588F6 call [esi]
    Push(c, c.esi);  // 004588F8 push esi
    W32(0x922E70u, 0x43FCD0u);  // 004588F9 mov dword ptr [0x00922E70], 0x43FCD0
    CallAt(c, 0x0011F180, 0x00458908);  // 00458903 call 0x0011F180
    Push(c, c.esi);  // 00458908 push esi
    CallAt(c, 0x004533D0, 0x0045890E);  // 00458909 call 0x004533D0
    Push(c, 0x1DCCA0u);  // 0045890E push 0x1DCCA0
    Push(c, 0x83A884u);  // 00458913 push 0x83A884
    W32(c.esi + 0x74u, 0x41B7F0u);  // 00458918 mov dword ptr [esi+0x74], 0x41B7F0
    W32(c.esi + 0x58u, 0x41B9B0u);  // 0045891F mov dword ptr [esi+0x58], 0x41B9B0
    W32(c.esi + 0x5Cu, 0x41B890u);  // 00458926 mov dword ptr [esi+0x5C], 0x41B890
    W32(c.esi + 0x60u, 0x41B910u);  // 0045892D mov dword ptr [esi+0x60], 0x41B910
    W32(c.esi + 0x54u, 0x41B8A0u);  // 00458934 mov dword ptr [esi+0x54], 0x41B8A0
    W32(c.esi + 0x68u, 0x41B9E0u);  // 0045893B mov dword ptr [esi+0x68], 0x41B9E0
    W32(c.esi + 0x64u, 0x41B9F0u);  // 00458942 mov dword ptr [esi+0x64], 0x41B9F0
    W32(c.esi + 0x6Cu, 0x41BA00u);  // 00458949 mov dword ptr [esi+0x6C], 0x41BA00
    W32(c.esi + 0x70u, 0x41B880u);  // 00458950 mov dword ptr [esi+0x70], 0x41B880
    W32(c.esi + 0x88u, 0x41BA50u);  // 00458957 mov dword ptr [esi+0x88], 0x41BA50
    W32(c.esi + 0x8Cu, 0x455CC0u);  // 00458961 mov dword ptr [esi+0x8C], 0x455CC0
    W32(c.esi + 0x84u, 0x1ACC10u);  // 0045896B mov dword ptr [esi+0x84], 0x1ACC10
    W32(c.esi + 0x80u, 0x4558F0u);  // 00458975 mov dword ptr [esi+0x80], 0x4558F0
    CallAt(c, R32(c.esi + 0x94u), 0x00458985);  // 0045897F call [esi+0x94]
    Push(c, 0x1DD850u);  // 00458985 push 0x1DD850
    Push(c, 0x83A870u);  // 0045898A push 0x83A870
    CallAt(c, R32(c.esi + 0x94u), 0x00458995);  // 0045898F call [esi+0x94]
    Push(c, 0x1DCCD0u);  // 00458995 push 0x1DCCD0
    Push(c, 0x83A850u);  // 0045899A push 0x83A850
    CallAt(c, R32(c.esi + 0x94u), 0x004589A5);  // 0045899F call [esi+0x94]
    Push(c, 0x1DE940u);  // 004589A5 push 0x1DE940
    Push(c, 0x83A834u);  // 004589AA push 0x83A834
    CallAt(c, R32(c.esi + 0x94u), 0x004589B5);  // 004589AF call [esi+0x94]
    Push(c, 0x1D96D0u);  // 004589B5 push 0x1D96D0
    Push(c, 0x83A818u);  // 004589BA push 0x83A818
    CallAt(c, R32(c.esi + 0x94u), 0x004589C5);  // 004589BF call [esi+0x94]
    Push(c, 0x1DCCF0u);  // 004589C5 push 0x1DCCF0
    Push(c, 0x83A800u);  // 004589CA push 0x83A800
    CallAt(c, R32(c.esi + 0x94u), 0x004589D5);  // 004589CF call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 004589D5 add esp, 0x40
    Push(c, 0x1DD870u);  // 004589D8 push 0x1DD870
    Push(c, 0x83A7E8u);  // 004589DD push 0x83A7E8
    CallAt(c, R32(c.esi + 0x94u), 0x004589E8);  // 004589E2 call [esi+0x94]
    Push(c, 0x1DE960u);  // 004589E8 push 0x1DE960
    Push(c, 0x83A7D0u);  // 004589ED push 0x83A7D0
    CallAt(c, R32(c.esi + 0x94u), 0x004589F8);  // 004589F2 call [esi+0x94]
    Push(c, 0x1DD890u);  // 004589F8 push 0x1DD890
    Push(c, 0x83A7B8u);  // 004589FD push 0x83A7B8
    CallAt(c, R32(c.esi + 0x94u), 0x00458A08);  // 00458A02 call [esi+0x94]
    Push(c, 0x1DD8B0u);  // 00458A08 push 0x1DD8B0
    Push(c, 0x83A7A0u);  // 00458A0D push 0x83A7A0
    CallAt(c, R32(c.esi + 0x94u), 0x00458A18);  // 00458A12 call [esi+0x94]
    Push(c, 0x1D96F0u);  // 00458A18 push 0x1D96F0
    Push(c, 0x83A784u);  // 00458A1D push 0x83A784
    CallAt(c, R32(c.esi + 0x94u), 0x00458A28);  // 00458A22 call [esi+0x94]
    Push(c, 0x1D9710u);  // 00458A28 push 0x1D9710
    Push(c, 0x83A768u);  // 00458A2D push 0x83A768
    CallAt(c, R32(c.esi + 0x94u), 0x00458A38);  // 00458A32 call [esi+0x94]
    Push(c, 0x1D9730u);  // 00458A38 push 0x1D9730
    Push(c, 0x83A758u);  // 00458A3D push 0x83A758
    CallAt(c, R32(c.esi + 0x94u), 0x00458A48);  // 00458A42 call [esi+0x94]
    Push(c, 0x1C79E0u);  // 00458A48 push 0x1C79E0
    Push(c, 0x83A738u);  // 00458A4D push 0x83A738
    CallAt(c, R32(c.esi + 0x94u), 0x00458A58);  // 00458A52 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 00458A58 add esp, 0x40
    Push(c, 0x1CDB10u);  // 00458A5B push 0x1CDB10
    Push(c, 0x83A728u);  // 00458A60 push 0x83A728
    CallAt(c, R32(c.esi + 0x94u), 0x00458A6B);  // 00458A65 call [esi+0x94]
    Push(c, 0x1E3DA0u);  // 00458A6B push 0x1E3DA0
    Push(c, 0x83A714u);  // 00458A70 push 0x83A714
    CallAt(c, R32(c.esi + 0x94u), 0x00458A7B);  // 00458A75 call [esi+0x94]
    Push(c, 0x1E3C60u);  // 00458A7B push 0x1E3C60
    Push(c, 0x83A704u);  // 00458A80 push 0x83A704
    CallAt(c, R32(c.esi + 0x94u), 0x00458A8B);  // 00458A85 call [esi+0x94]
    Push(c, 0x1DCD10u);  // 00458A8B push 0x1DCD10
    Push(c, 0x83A6F4u);  // 00458A90 push 0x83A6F4
    CallAt(c, R32(c.esi + 0x94u), 0x00458A9B);  // 00458A95 call [esi+0x94]
    Push(c, 0x1CDB30u);  // 00458A9B push 0x1CDB30
    Push(c, 0x83A6E0u);  // 00458AA0 push 0x83A6E0
    CallAt(c, R32(c.esi + 0x94u), 0x00458AAB);  // 00458AA5 call [esi+0x94]
    Push(c, 0x1C25F0u);  // 00458AAB push 0x1C25F0
    Push(c, 0x83A6C8u);  // 00458AB0 push 0x83A6C8
    CallAt(c, R32(c.esi + 0x94u), 0x00458ABB);  // 00458AB5 call [esi+0x94]
    Push(c, 0x1ACAC0u);  // 00458ABB push 0x1ACAC0
    Push(c, 0x83A6ACu);  // 00458AC0 push 0x83A6AC
    CallAt(c, R32(c.esi + 0x94u), 0x00458ACB);  // 00458AC5 call [esi+0x94]
    Push(c, 0x1C7A00u);  // 00458ACB push 0x1C7A00
    Push(c, 0x83A69Cu);  // 00458AD0 push 0x83A69C
    CallAt(c, R32(c.esi + 0x94u), 0x00458ADB);  // 00458AD5 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 00458ADB add esp, 0x40
    Push(c, 0x1C7A40u);  // 00458ADE push 0x1C7A40
    Push(c, 0x7F8C78u);  // 00458AE3 push 0x7F8C78
    CallAt(c, R32(c.esi + 0x94u), 0x00458AEE);  // 00458AE8 call [esi+0x94]
    Push(c, 0x1C7A70u);  // 00458AEE push 0x1C7A70
    Push(c, 0x7F8C6Cu);  // 00458AF3 push 0x7F8C6C
    CallAt(c, R32(c.esi + 0x94u), 0x00458AFE);  // 00458AF8 call [esi+0x94]
    Push(c, 0x1C2610u);  // 00458AFE push 0x1C2610
    Push(c, 0x7F8C5Cu);  // 00458B03 push 0x7F8C5C
    CallAt(c, R32(c.esi + 0x94u), 0x00458B0E);  // 00458B08 call [esi+0x94]
    Push(c, 0x1C2640u);  // 00458B0E push 0x1C2640
    Push(c, 0x7F8C4Cu);  // 00458B13 push 0x7F8C4C
    CallAt(c, R32(c.esi + 0x94u), 0x00458B1E);  // 00458B18 call [esi+0x94]
    Push(c, 0x1C7AA0u);  // 00458B1E push 0x1C7AA0
    Push(c, 0x7F8C3Cu);  // 00458B23 push 0x7F8C3C
    CallAt(c, R32(c.esi + 0x94u), 0x00458B2E);  // 00458B28 call [esi+0x94]
    Push(c, 0x1836A0u);  // 00458B2E push 0x1836A0
    Push(c, 0x83A5F0u);  // 00458B33 push 0x83A5F0
    CallAt(c, R32(c.esi + 0x94u), 0x00458B3E);  // 00458B38 call [esi+0x94]
    Push(c, 0x1836C0u);  // 00458B3E push 0x1836C0
    Push(c, 0x83A5C0u);  // 00458B43 push 0x83A5C0
    CallAt(c, R32(c.esi + 0x94u), 0x00458B4E);  // 00458B48 call [esi+0x94]
    Push(c, 0x1836E0u);  // 00458B4E push 0x1836E0
    Push(c, 0x83A4FCu);  // 00458B53 push 0x83A4FC
    CallAt(c, R32(c.esi + 0x94u), 0x00458B5E);  // 00458B58 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 00458B5E add esp, 0x40
    Push(c, 0x1B8D80u);  // 00458B61 push 0x1B8D80
    Push(c, 0x7F8C30u);  // 00458B66 push 0x7F8C30
    CallAt(c, R32(c.esi + 0x94u), 0x00458B71);  // 00458B6B call [esi+0x94]
    Push(c, 0x1B8D60u);  // 00458B71 push 0x1B8D60
    Push(c, 0x7F8C24u);  // 00458B76 push 0x7F8C24
    CallAt(c, R32(c.esi + 0x94u), 0x00458B81);  // 00458B7B call [esi+0x94]
    Push(c, 0x1B8C80u);  // 00458B81 push 0x1B8C80
    Push(c, 0x7F8C18u);  // 00458B86 push 0x7F8C18
    CallAt(c, R32(c.esi + 0x94u), 0x00458B91);  // 00458B8B call [esi+0x94]
    Push(c, 0x1B8CA0u);  // 00458B91 push 0x1B8CA0
    Push(c, 0x7F8C08u);  // 00458B96 push 0x7F8C08
    CallAt(c, R32(c.esi + 0x94u), 0x00458BA1);  // 00458B9B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 00458BA1 push 0x1B8D00
    Push(c, 0x7F8BFCu);  // 00458BA6 push 0x7F8BFC
    CallAt(c, R32(c.esi + 0x94u), 0x00458BB1);  // 00458BAB call [esi+0x94]
    Push(c, 0x1B8D00u);  // 00458BB1 push 0x1B8D00
    Push(c, 0x7F8BECu);  // 00458BB6 push 0x7F8BEC
    CallAt(c, R32(c.esi + 0x94u), 0x00458BC1);  // 00458BBB call [esi+0x94]
    Push(c, 0x1B8D20u);  // 00458BC1 push 0x1B8D20
    Push(c, 0x7F8BDCu);  // 00458BC6 push 0x7F8BDC
    CallAt(c, R32(c.esi + 0x94u), 0x00458BD1);  // 00458BCB call [esi+0x94]
    Push(c, 0x1B8D40u);  // 00458BD1 push 0x1B8D40
    Push(c, 0x7F8BC8u);  // 00458BD6 push 0x7F8BC8
    CallAt(c, R32(c.esi + 0x94u), 0x00458BE1);  // 00458BDB call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 00458BE1 add esp, 0x40
    Push(c, 0x1B8E00u);  // 00458BE4 push 0x1B8E00
    Push(c, 0x7F8BBCu);  // 00458BE9 push 0x7F8BBC
    CallAt(c, R32(c.esi + 0x94u), 0x00458BF4);  // 00458BEE call [esi+0x94]
    Push(c, 0x1B8C60u);  // 00458BF4 push 0x1B8C60
    Push(c, 0x7F8BACu);  // 00458BF9 push 0x7F8BAC
    CallAt(c, R32(c.esi + 0x94u), 0x00458C04);  // 00458BFE call [esi+0x94]
    Push(c, 0x1B8E80u);  // 00458C04 push 0x1B8E80
    Push(c, 0x7F8BA0u);  // 00458C09 push 0x7F8BA0
    CallAt(c, R32(c.esi + 0x94u), 0x00458C14);  // 00458C0E call [esi+0x94]
    Push(c, 0x1B8CC0u);  // 00458C14 push 0x1B8CC0
    Push(c, 0x7F8B90u);  // 00458C19 push 0x7F8B90
    CallAt(c, R32(c.esi + 0x94u), 0x00458C24);  // 00458C1E call [esi+0x94]
    Push(c, 0x1B8CE0u);  // 00458C24 push 0x1B8CE0
    Push(c, 0x7F8B80u);  // 00458C29 push 0x7F8B80
    CallAt(c, R32(c.esi + 0x94u), 0x00458C34);  // 00458C2E call [esi+0x94]
    Push(c, 0x1B8DC0u);  // 00458C34 push 0x1B8DC0
    Push(c, 0x7F8B74u);  // 00458C39 push 0x7F8B74
    CallAt(c, R32(c.esi + 0x94u), 0x00458C44);  // 00458C3E call [esi+0x94]
    Push(c, 0x1B8DE0u);  // 00458C44 push 0x1B8DE0
    Push(c, 0x7F8B68u);  // 00458C49 push 0x7F8B68
    CallAt(c, R32(c.esi + 0x94u), 0x00458C54);  // 00458C4E call [esi+0x94]
    Push(c, 0x1B8E60u);  // 00458C54 push 0x1B8E60
    Push(c, 0x7F8B5Cu);  // 00458C59 push 0x7F8B5C
    CallAt(c, R32(c.esi + 0x94u), 0x00458C64);  // 00458C5E call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 00458C64 add esp, 0x40
    Push(c, 0x1B8E20u);  // 00458C67 push 0x1B8E20
    Push(c, 0x7F8B54u);  // 00458C6C push 0x7F8B54
    CallAt(c, R32(c.esi + 0x94u), 0x00458C77);  // 00458C71 call [esi+0x94]
    Push(c, 0x1B8DA0u);  // 00458C77 push 0x1B8DA0
    Push(c, 0x7F8B44u);  // 00458C7C push 0x7F8B44
    CallAt(c, R32(c.esi + 0x94u), 0x00458C87);  // 00458C81 call [esi+0x94]
    Push(c, 0x1B8E40u);  // 00458C87 push 0x1B8E40
    Push(c, 0x7F8B38u);  // 00458C8C push 0x7F8B38
    CallAt(c, R32(c.esi + 0x94u), 0x00458C97);  // 00458C91 call [esi+0x94]
    Push(c, 0x1B8EA0u);  // 00458C97 push 0x1B8EA0
    Push(c, 0x7F8B2Cu);  // 00458C9C push 0x7F8B2C
    CallAt(c, R32(c.esi + 0x94u), 0x00458CA7);  // 00458CA1 call [esi+0x94]
    c.esp = c.esp + 0x20u;  // 00458CA7 add esp, 0x20
    c.eax = 0x458790u;  // 00458CAA mov eax, 0x458790
    c.esi = Pop(c);  // 00458CAF pop esi
    return Ret(c);  // 00458CB0 ret
}

// BroLvl_prologue_FillPairs8_Loop (0045A34D): the loop of FUN_0045a330: each 8-byte entry from ecx to esi set to {0, the byte at 0x922ED0} (null entries skipped); ret 4
void BroLvl_prologue_FillPairs8_Loop(X86Context& c) {
    c.ecx = c.ecx;  // 0045A34D lea ecx, [ecx]
loc_0045A350:
    if (c.ecx != 0) {  // 0045A352 jz 0x0045A363
        W32(c.ecx, 0x0u);  // 0045A354 mov dword ptr [ecx], 0x00
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0045A35A mov dl, byte ptr [0x00922ED0]
        W8(c.ecx + 0x4u, uint8_t((c.edx & 0xFF)));  // 0045A360 mov byte ptr [ecx+0x04], dl
    }
    c.ecx = c.ecx + 0x8u;  // 0045A363 add ecx, 0x08
    if (c.ecx != c.esi) goto loc_0045A350;  // 0045A368 jnz 0x0045A350
    c.esi = Pop(c);  // 0045A36A pop esi
    return Ret(c, 0x4);  // 0045A36B ret 0x04
}

// WaitTilOutputInst2_i_ent_PROLOGUE_VFunc1 (0045BD50): (ecx this, other) by other's kind (its vtable's +8): kind 1 copies the int (+0xC), kind 2 copies the int and the entity (+0xC, +0x10) to other; ret 4
void WaitTilOutputInst2_i_ent_PROLOGUE_VFunc1(X86Context& c) {
    Push(c, c.esi);  // 0045BD50 push esi
    c.esi = R32(c.esp + 0x8u);  // 0045BD51 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0045BD55 mov eax, [esi]
    Push(c, c.edi);  // 0045BD57 push edi
    c.edi = c.ecx;  // 0045BD58 mov edi, ecx
    c.ecx = c.esi;  // 0045BD5A mov ecx, esi
    CallAt(c, R32(c.eax + 0x8u), 0x0045BD5F);  // 0045BD5C call [eax+0x08]
    if (c.eax == 0x1u) {  // 0045BD62 jnz 0x0045BD6F
        c.ecx = R32(c.edi + 0xCu);  // 0045BD64 mov ecx, [edi+0x0C]
        c.edi = Pop(c);  // 0045BD67 pop edi
        W32(c.esi + 0xCu, c.ecx);  // 0045BD68 mov [esi+0x0C], ecx
        c.esi = Pop(c);  // 0045BD6B pop esi
        return Ret(c, 0x4);  // 0045BD6C ret 0x04
    }
    c.edx = R32(c.esi);  // 0045BD6F mov edx, [esi]
    c.ecx = c.esi;  // 0045BD71 mov ecx, esi
    CallAt(c, R32(c.edx + 0x8u), 0x0045BD76);  // 0045BD73 call [edx+0x08]
    if (c.eax == 0x2u) {  // 0045BD79 jnz 0x0045BD87
        c.eax = R32(c.edi + 0xCu);  // 0045BD7B mov eax, [edi+0x0C]
        W32(c.esi + 0xCu, c.eax);  // 0045BD7E mov [esi+0x0C], eax
        c.ecx = R32(c.edi + 0x10u);  // 0045BD81 mov ecx, [edi+0x10]
        W32(c.esi + 0x10u, c.ecx);  // 0045BD84 mov [esi+0x10], ecx
    }
    c.edi = Pop(c);  // 0045BD87 pop edi
    c.esi = Pop(c);  // 0045BD88 pop esi
    return Ret(c, 0x4);  // 0045BD89 ret 0x04
}

// DynArray_ReserveString_PROLOGUE (0045C2E0): (ecx array of script strings, n, capacity) the count set to n: new strings constructed or the extra ones released, the block regrown (AllocScrStrings_PROLOGUE) when n passes the capacity; in an SEH frame
void DynArray_ReserveString_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0045C2E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0045C2E6 push 0xFFFFFFFF
    Push(c, 0x33DED1u);  // 0045C2E8 push 0x33DED1
    Push(c, c.eax);  // 0045C2ED push eax
    W32(c.fs_base, c.esp);  // 0045C2EE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 0045C2F5 push ebx
    Push(c, c.ebp);  // 0045C2F6 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0045C2F7 mov ebp, [esp+0x18]
    Push(c, c.esi);  // 0045C2FB push esi
    Push(c, c.edi);  // 0045C2FC push edi
    c.edi = c.ecx;  // 0045C2FD mov edi, ecx
    if (c.ebp > R32(c.edi + 0x4u)) goto loc_0045C377;  // 0045C302 jnbe 0x0045C377
    c.eax = R32(c.edi + 0x8u);  // 0045C304 mov eax, [edi+0x08]
    if (c.ebp <= c.eax) goto loc_0045C351;  // 0045C309 jbe 0x0045C351
    c.ecx = R32(c.edi);  // 0045C30B mov ecx, [edi]
    c.esi = c.ecx + c.eax * 4;  // 0045C30D lea esi, [ecx+eax*4]
    c.ebx = c.ecx + c.ebp * 4;  // 0045C310 lea ebx, [ecx+ebp*4]
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x24u, c.esi);  // 0045C315 mov [esp+0x24], esi
    if (ua == ub) goto loc_0045C3E9;  // 0045C319 jz 0x0045C3E9
loc_0045C320:
    W32(c.esp + 0x20u, c.esi);  // 0045C320 mov [esp+0x20], esi
    ua = c.esi;
    W32(c.esp + 0x18u, 0x0u);  // 0045C326 mov dword ptr [esp+0x18], 0x00
    if (ua != 0) {  // 0045C32E jz 0x0045C339
        Push(c, 0x0u);  // 0045C330 push 0x00
        c.ecx = c.esi;  // 0045C332 mov ecx, esi
        CallAt(c, 0x0011D5D0, 0x0045C339);  // 0045C334 call 0x0011D5D0
    }
    c.esi = c.esi + 0x4u;  // 0045C339 add esi, 0x04
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0045C33E mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(c.esp + 0x24u, c.esi);  // 0045C346 mov [esp+0x24], esi
    if (ua != ub) goto loc_0045C320;  // 0045C34A jnz 0x0045C320
    goto loc_0045C3E9;  // 0045C34C jmp 0x0045C3E9
loc_0045C351:
    if (c.ebp >= c.eax) goto loc_0045C3E9;  // 0045C351 jnb 0x0045C3E9 (reached only from 0045C309 jbe 0x0045C351 after cmp ebp, eax)
    c.ecx = R32(c.edi);  // 0045C357 mov ecx, [edi]
    c.esi = c.ecx + c.ebp * 4;  // 0045C359 lea esi, [ecx+ebp*4]
    c.ebx = c.ecx + c.eax * 4;  // 0045C35C lea ebx, [ecx+eax*4]
    if (c.esi == c.ebx) goto loc_0045C3E9;  // 0045C361 jz 0x0045C3E9
loc_0045C367:
    c.ecx = c.esi;  // 0045C367 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0045C36E);  // 0045C369 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0045C36E add esi, 0x04
    if (c.esi != c.ebx) goto loc_0045C367;  // 0045C373 jnz 0x0045C367
    goto loc_0045C3E9;  // 0045C375 jmp 0x0045C3E9
loc_0045C377:
    c.eax = R32(c.esp + 0x24u);  // 0045C377 mov eax, [esp+0x24]
    Push(c, c.eax);  // 0045C37B push eax
    c.ecx = c.edi;  // 0045C37C mov ecx, edi
    CallAt(c, 0x0045A380, 0x0045C383);  // 0045C37E call 0x0045A380
    c.ebx = c.eax;  // 0045C383 mov ebx, eax
    W32(c.esp + 0x20u, c.ebx);  // 0045C385 mov [esp+0x20], ebx
    c.esi = 0u;  // 0045C389 xor esi, esi
    goto loc_0045C390;  // 0045C38B jmp 0x0045C390
loc_0045C390:
    c.eax = R32(c.edi + 0x8u);  // 0045C390 mov eax, [edi+0x08]
    if (c.eax >= c.ebp) c.eax = c.ebp;  // 0045C395 cmovnb eax, ebp (flags of 0045C393 cmp eax, ebp)
    if (c.esi < c.eax) {  // 0045C39A jnb 0x0045C3B3
        c.ecx = R32(c.edi);  // 0045C39C mov ecx, [edi]
        c.eax = c.esi * 4;  // 0045C39E lea eax, [esi*4]
        c.ecx = c.ecx + c.eax;  // 0045C3A5 add ecx, eax
        Push(c, c.ecx);  // 0045C3A7 push ecx
        c.ecx = c.eax + c.ebx * 1;  // 0045C3A8 lea ecx, [eax+ebx*1]
        CallAt(c, 0x0011D600, 0x0045C3B0);  // 0045C3AB call 0x0011D600
        c.esi = c.esi + 1u;  // 0045C3B0 inc esi
        goto loc_0045C390;  // 0045C3B1 jmp 0x0045C390
    }
    c.esi = R32(c.edi);  // 0045C3B3 mov esi, [edi]
    if (c.esi == 0) goto loc_0045C3E0;  // 0045C3B7 jz 0x0045C3E0
    c.edx = R32(c.edi + 0x8u);  // 0045C3B9 mov edx, [edi+0x08]
    c.ebx = c.esi + c.edx * 4;  // 0045C3BC lea ebx, [esi+edx*4]
    if (c.esi == c.ebx) goto loc_0045C3D1;  // 0045C3C1 jz 0x0045C3D1
loc_0045C3C3:
    c.ecx = c.esi;  // 0045C3C3 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0045C3CA);  // 0045C3C5 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0045C3CA add esi, 0x04
    if (c.esi != c.ebx) goto loc_0045C3C3;  // 0045C3CF jnz 0x0045C3C3
loc_0045C3D1:
    c.eax = R32(c.edi);  // 0045C3D1 mov eax, [edi]
    Push(c, c.eax);  // 0045C3D3 push eax
    CallAt(c, 0x002F5E10, 0x0045C3D9);  // 0045C3D4 call 0x002F5E10
    c.ebx = R32(c.esp + 0x24u);  // 0045C3D9 mov ebx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0045C3DD add esp, 0x04
loc_0045C3E0:
    c.ecx = R32(c.esp + 0x24u);  // 0045C3E0 mov ecx, [esp+0x24]
    W32(c.edi, c.ebx);  // 0045C3E4 mov [edi], ebx
    W32(c.edi + 0x4u, c.ecx);  // 0045C3E6 mov [edi+0x04], ecx
loc_0045C3E9:
    c.ecx = R32(c.esp + 0x10u);  // 0045C3E9 mov ecx, [esp+0x10]
    W32(c.edi + 0x8u, c.ebp);  // 0045C3ED mov [edi+0x08], ebp
    c.edi = Pop(c);  // 0045C3F0 pop edi
    c.esi = Pop(c);  // 0045C3F1 pop esi
    c.ebp = Pop(c);  // 0045C3F2 pop ebp
    W32(c.fs_base, c.ecx);  // 0045C3F3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045C3FA pop ebx
    c.esp = c.esp + 0xCu;  // 0045C3FB add esp, 0x0C
    return Ret(c, 0x8);  // 0045C3FE ret 0x08
}

// DynArray_ReserveString_PROLOGUE_Copy (0045C38D): the copy loop of DynArray_ReserveString_PROLOGUE: the old strings assigned into the new block (ScriptString_Assign), released and the old block freed
void DynArray_ReserveString_PROLOGUE_Copy(X86Context& c) {
    c.ecx = c.ecx;  // 0045C38D lea ecx, [ecx]
loc_0045C390:
    c.eax = R32(c.edi + 0x8u);  // 0045C390 mov eax, [edi+0x08]
    if (c.eax >= c.ebp) c.eax = c.ebp;  // 0045C395 cmovnb eax, ebp (flags of 0045C393 cmp eax, ebp)
    if (c.esi < c.eax) {  // 0045C39A jnb 0x0045C3B3
        c.ecx = R32(c.edi);  // 0045C39C mov ecx, [edi]
        c.eax = c.esi * 4;  // 0045C39E lea eax, [esi*4]
        c.ecx = c.ecx + c.eax;  // 0045C3A5 add ecx, eax
        Push(c, c.ecx);  // 0045C3A7 push ecx
        c.ecx = c.eax + c.ebx * 1;  // 0045C3A8 lea ecx, [eax+ebx*1]
        CallAt(c, 0x0011D600, 0x0045C3B0);  // 0045C3AB call 0x0011D600
        c.esi = c.esi + 1u;  // 0045C3B0 inc esi
        goto loc_0045C390;  // 0045C3B1 jmp 0x0045C390
    }
    c.esi = R32(c.edi);  // 0045C3B3 mov esi, [edi]
    if (c.esi == 0) goto loc_0045C3E0;  // 0045C3B7 jz 0x0045C3E0
    c.edx = R32(c.edi + 0x8u);  // 0045C3B9 mov edx, [edi+0x08]
    c.ebx = c.esi + c.edx * 4;  // 0045C3BC lea ebx, [esi+edx*4]
    if (c.esi == c.ebx) goto loc_0045C3D1;  // 0045C3C1 jz 0x0045C3D1
loc_0045C3C3:
    c.ecx = c.esi;  // 0045C3C3 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0045C3CA);  // 0045C3C5 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0045C3CA add esi, 0x04
    if (c.esi != c.ebx) goto loc_0045C3C3;  // 0045C3CF jnz 0x0045C3C3
loc_0045C3D1:
    c.eax = R32(c.edi);  // 0045C3D1 mov eax, [edi]
    Push(c, c.eax);  // 0045C3D3 push eax
    CallAt(c, 0x002F5E10, 0x0045C3D9);  // 0045C3D4 call 0x002F5E10
    c.ebx = R32(c.esp + 0x24u);  // 0045C3D9 mov ebx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0045C3DD add esp, 0x04
loc_0045C3E0:
    c.ecx = R32(c.esp + 0x24u);  // 0045C3E0 mov ecx, [esp+0x24]
    W32(c.edi, c.ebx);  // 0045C3E4 mov [edi], ebx
    W32(c.edi + 0x4u, c.ecx);  // 0045C3E6 mov [edi+0x04], ecx
    c.ecx = R32(c.esp + 0x10u);  // 0045C3E9 mov ecx, [esp+0x10]
    W32(c.edi + 0x8u, c.ebp);  // 0045C3ED mov [edi+0x08], ebp
    c.edi = Pop(c);  // 0045C3F0 pop edi
    c.esi = Pop(c);  // 0045C3F1 pop esi
    c.ebp = Pop(c);  // 0045C3F2 pop ebp
    W32(c.fs_base, c.ecx);  // 0045C3F3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045C3FA pop ebx
    c.esp = c.esp + 0xCu;  // 0045C3FB add esp, 0x0C
    return Ret(c, 0x8);  // 0045C3FE ret 0x08
}

// DynArray_ReserveIntNeg1_PROLOGUE (0045C4A0): (ecx array of words, n, capacity) the count set to n with new words -1, the block regrown (Scr_Alloc) when n passes the capacity
void DynArray_ReserveIntNeg1_PROLOGUE(X86Context& c) {
    Push(c, c.ebx);  // 0045C4A0 push ebx
    c.ebx = c.ecx;  // 0045C4A1 mov ebx, ecx
    c.eax = R32(c.ebx + 0x4u);  // 0045C4A3 mov eax, [ebx+0x04]
    Push(c, c.ebp);  // 0045C4A6 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0045C4A7 mov ebp, [esp+0x0C]
    if (c.ebp > c.eax) goto loc_0045C4DF;  // 0045C4AD jnbe 0x0045C4DF
    c.eax = R32(c.ebx + 0x8u);  // 0045C4AF mov eax, [ebx+0x08]
    if (c.ebp <= c.eax) goto loc_0045C544;  // 0045C4B4 jbe 0x0045C544
    c.ecx = R32(c.ebx);  // 0045C4BA mov ecx, [ebx]
    c.eax = c.ecx + c.eax * 4;  // 0045C4BC lea eax, [ecx+eax*4]
    c.ecx = c.ecx + c.ebp * 4;  // 0045C4BF lea ecx, [ecx+ebp*4]
    if (c.eax == c.ecx) goto loc_0045C544;  // 0045C4C4 jz 0x0045C544
loc_0045C4C6:
    if (c.eax != 0) {  // 0045C4C8 jz 0x0045C4D0
        W32(c.eax, 0xFFFFFFFFu);  // 0045C4CA mov dword ptr [eax], 0xFFFFFFFF
    }
    c.eax = c.eax + 0x4u;  // 0045C4D0 add eax, 0x04
    if (c.eax != c.ecx) goto loc_0045C4C6;  // 0045C4D5 jnz 0x0045C4C6
    W32(c.ebx + 0x8u, c.ebp);  // 0045C4D7 mov [ebx+0x08], ebp
    c.ebp = Pop(c);  // 0045C4DA pop ebp
    c.ebx = Pop(c);  // 0045C4DB pop ebx
    return Ret(c, 0x8);  // 0045C4DC ret 0x08
loc_0045C4DF:
    Push(c, c.esi);  // 0045C4DF push esi
    c.esi = R32(c.esp + 0x14u);  // 0045C4E0 mov esi, [esp+0x14]
    Push(c, c.edi);  // 0045C4E4 push edi
    c.esi = c.esi << 2u;  // 0045C4E5 shl esi, 0x02
    Push(c, 0x4u);  // 0045C4E8 push 0x04
    Push(c, c.esi);  // 0045C4EA push esi
    CallAt(c, 0x002FB3D0, 0x0045C4F0);  // 0045C4EB call 0x002FB3D0
    c.edi = c.eax;  // 0045C4F0 mov edi, eax
    c.ecx = c.esi + c.edi * 1;  // 0045C4F2 lea ecx, [esi+edi*1]
    c.esp = c.esp + 0x8u;  // 0045C4F5 add esp, 0x08
    if (c.edi == c.ecx) goto loc_0045C511;  // 0045C4FA jz 0x0045C511
    c.esp = c.esp;  // 0045C4FC lea esp, [esp]
loc_0045C500:
    if (c.eax != 0) {  // 0045C502 jz 0x0045C50A
        W32(c.eax, 0xFFFFFFFFu);  // 0045C504 mov dword ptr [eax], 0xFFFFFFFF
    }
    c.eax = c.eax + 0x4u;  // 0045C50A add eax, 0x04
    if (c.eax != c.ecx) goto loc_0045C500;  // 0045C50F jnz 0x0045C500
loc_0045C511:
    c.eax = 0u;  // 0045C511 xor eax, eax
loc_0045C513:
    c.ecx = R32(c.ebx + 0x8u);  // 0045C513 mov ecx, [ebx+0x08]
    if (c.ecx >= c.ebp) c.ecx = c.ebp;  // 0045C518 cmovnb ecx, ebp (flags of 0045C516 cmp ecx, ebp)
    if (c.eax < c.ecx) {  // 0045C51D jnb 0x0045C52A
        c.ecx = R32(c.ebx);  // 0045C51F mov ecx, [ebx]
        c.edx = R32(c.ecx + c.eax * 4);  // 0045C521 mov edx, [ecx+eax*4]
        W32(c.edi + c.eax * 4, c.edx);  // 0045C524 mov [edi+eax*4], edx
        c.eax = c.eax + 1u;  // 0045C527 inc eax
        goto loc_0045C513;  // 0045C528 jmp 0x0045C513
    }
    c.eax = R32(c.ebx);  // 0045C52A mov eax, [ebx]
    if (c.eax != 0) {  // 0045C52E jz 0x0045C539
        Push(c, c.eax);  // 0045C530 push eax
        CallAt(c, 0x002F5E10, 0x0045C536);  // 0045C531 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045C536 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 0045C539 mov eax, [esp+0x18]
    W32(c.ebx, c.edi);  // 0045C53D mov [ebx], edi
    c.edi = Pop(c);  // 0045C53F pop edi
    W32(c.ebx + 0x4u, c.eax);  // 0045C540 mov [ebx+0x04], eax
    c.esi = Pop(c);  // 0045C543 pop esi
loc_0045C544:
    W32(c.ebx + 0x8u, c.ebp);  // 0045C544 mov [ebx+0x08], ebp
    c.ebp = Pop(c);  // 0045C547 pop ebp
    c.ebx = Pop(c);  // 0045C548 pop ebx
    return Ret(c, 0x8);  // 0045C549 ret 0x08
}

// DynArray_ResizeInt_PROLOGUE (0045C620): (ecx array of words, n, capacity) the count set to n with new words from 0x922EB4, the block regrown (AllocWords_Filled922EB4_PROLOGUE) when n passes the capacity
void DynArray_ResizeInt_PROLOGUE(X86Context& c) {
    Push(c, c.esi);  // 0045C620 push esi
    c.esi = c.ecx;  // 0045C621 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0045C623 mov eax, [esi+0x04]
    Push(c, c.edi);  // 0045C626 push edi
    c.edi = R32(c.esp + 0xCu);  // 0045C627 mov edi, [esp+0x0C]
    if (c.edi > c.eax) goto loc_0045C65D;  // 0045C62D jnbe 0x0045C65D
    c.eax = R32(c.esi + 0x8u);  // 0045C62F mov eax, [esi+0x08]
    if (c.edi <= c.eax) goto loc_0045C69D;  // 0045C634 jbe 0x0045C69D
    c.ecx = R32(c.esi);  // 0045C636 mov ecx, [esi]
    c.eax = c.ecx + c.eax * 4;  // 0045C638 lea eax, [ecx+eax*4]
    c.ecx = c.ecx + c.edi * 4;  // 0045C63B lea ecx, [ecx+edi*4]
    if (c.eax == c.ecx) goto loc_0045C69D;  // 0045C640 jz 0x0045C69D
loc_0045C642:
    if (c.eax != 0) {  // 0045C644 jz 0x0045C64E
        c.edx = R32(0x922EB4u);  // 0045C646 mov edx, [0x00922EB4]
        W32(c.eax, c.edx);  // 0045C64C mov [eax], edx
    }
    c.eax = c.eax + 0x4u;  // 0045C64E add eax, 0x04
    if (c.eax != c.ecx) goto loc_0045C642;  // 0045C653 jnz 0x0045C642
    W32(c.esi + 0x8u, c.edi);  // 0045C655 mov [esi+0x08], edi
    c.edi = Pop(c);  // 0045C658 pop edi
    c.esi = Pop(c);  // 0045C659 pop esi
    return Ret(c, 0x8);  // 0045C65A ret 0x08
loc_0045C65D:
    Push(c, c.ebx);  // 0045C65D push ebx
    Push(c, c.ebp);  // 0045C65E push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0045C65F mov ebp, [esp+0x18]
    Push(c, c.ebp);  // 0045C663 push ebp
    c.ecx = c.esi;  // 0045C664 mov ecx, esi
    CallAt(c, 0x0045A490, 0x0045C66B);  // 0045C666 call 0x0045A490
    c.ebx = c.eax;  // 0045C66B mov ebx, eax
    c.eax = 0u;  // 0045C66D xor eax, eax
loc_0045C670:
    c.ecx = R32(c.esi + 0x8u);  // 0045C670 mov ecx, [esi+0x08]
    if (c.ecx >= c.edi) c.ecx = c.edi;  // 0045C675 cmovnb ecx, edi (flags of 0045C673 cmp ecx, edi)
    if (c.eax < c.ecx) {  // 0045C67A jnb 0x0045C687
        c.ecx = R32(c.esi);  // 0045C67C mov ecx, [esi]
        c.edx = R32(c.ecx + c.eax * 4);  // 0045C67E mov edx, [ecx+eax*4]
        W32(c.ebx + c.eax * 4, c.edx);  // 0045C681 mov [ebx+eax*4], edx
        c.eax = c.eax + 1u;  // 0045C684 inc eax
        goto loc_0045C670;  // 0045C685 jmp 0x0045C670
    }
    c.eax = R32(c.esi);  // 0045C687 mov eax, [esi]
    if (c.eax != 0) {  // 0045C68B jz 0x0045C696
        Push(c, c.eax);  // 0045C68D push eax
        CallAt(c, 0x002F5E10, 0x0045C693);  // 0045C68E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045C693 add esp, 0x04
    }
    W32(c.esi + 0x4u, c.ebp);  // 0045C696 mov [esi+0x04], ebp
    c.ebp = Pop(c);  // 0045C699 pop ebp
    W32(c.esi, c.ebx);  // 0045C69A mov [esi], ebx
    c.ebx = Pop(c);  // 0045C69C pop ebx
loc_0045C69D:
    W32(c.esi + 0x8u, c.edi);  // 0045C69D mov [esi+0x08], edi
    c.edi = Pop(c);  // 0045C6A0 pop edi
    c.esi = Pop(c);  // 0045C6A1 pop esi
    return Ret(c, 0x8);  // 0045C6A2 ret 0x08
}

// DynArray_Resize4_PROLOGUE (0045CAD0): (ecx array of words, n, capacity) the count set to n, the block regrown (Scr_Alloc, the old words copied) when n passes the capacity
void DynArray_Resize4_PROLOGUE(X86Context& c) {
    Push(c, c.esi);  // 0045CAD0 push esi
    c.esi = c.ecx;  // 0045CAD1 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0045CAD3 mov eax, [esi+0x04]
    Push(c, c.edi);  // 0045CAD6 push edi
    c.edi = R32(c.esp + 0xCu);  // 0045CAD7 mov edi, [esp+0x0C]
    if (c.edi <= c.eax) {  // 0045CADD jnbe 0x0045CAEE
        c.eax = R32(c.esi + 0x8u);  // 0045CADF mov eax, [esi+0x08]
        W32(c.esi + 0x8u, c.edi);  // 0045CAE2 mov [esi+0x08], edi
        c.edi = Pop(c);  // 0045CAE5 pop edi
        W32(c.esp + 0x8u, c.eax);  // 0045CAE6 mov [esp+0x08], eax
        c.esi = Pop(c);  // 0045CAEA pop esi
        return Ret(c, 0x8);  // 0045CAEB ret 0x08
    }
    Push(c, c.ebx);  // 0045CAEE push ebx
    Push(c, c.ebp);  // 0045CAEF push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0045CAF0 mov ebp, [esp+0x18]
    c.ecx = c.ebp * 4;  // 0045CAF4 lea ecx, [ebp*4]
    Push(c, 0x4u);  // 0045CAFB push 0x04
    Push(c, c.ecx);  // 0045CAFD push ecx
    CallAt(c, 0x002FB3D0, 0x0045CB03);  // 0045CAFE call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0045CB03 add esp, 0x08
    c.ebx = c.eax;  // 0045CB06 mov ebx, eax
    c.eax = 0u;  // 0045CB08 xor eax, eax
    c.ebx = c.ebx;  // 0045CB0A lea ebx, [ebx]
loc_0045CB10:
    c.ecx = R32(c.esi + 0x8u);  // 0045CB10 mov ecx, [esi+0x08]
    if (c.ecx >= c.edi) c.ecx = c.edi;  // 0045CB15 cmovnb ecx, edi (flags of 0045CB13 cmp ecx, edi)
    if (c.eax < c.ecx) {  // 0045CB1A jnb 0x0045CB27
        c.edx = R32(c.esi);  // 0045CB1C mov edx, [esi]
        c.ecx = R32(c.edx + c.eax * 4);  // 0045CB1E mov ecx, [edx+eax*4]
        W32(c.ebx + c.eax * 4, c.ecx);  // 0045CB21 mov [ebx+eax*4], ecx
        c.eax = c.eax + 1u;  // 0045CB24 inc eax
        goto loc_0045CB10;  // 0045CB25 jmp 0x0045CB10
    }
    c.eax = R32(c.esi);  // 0045CB27 mov eax, [esi]
    if (c.eax != 0) {  // 0045CB2B jz 0x0045CB36
        Push(c, c.eax);  // 0045CB2D push eax
        CallAt(c, 0x002F5E10, 0x0045CB33);  // 0045CB2E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045CB33 add esp, 0x04
    }
    W32(c.esi + 0x4u, c.ebp);  // 0045CB36 mov [esi+0x04], ebp
    c.ebp = Pop(c);  // 0045CB39 pop ebp
    W32(c.esi, c.ebx);  // 0045CB3A mov [esi], ebx
    c.ebx = Pop(c);  // 0045CB3C pop ebx
    W32(c.esi + 0x8u, c.edi);  // 0045CB3D mov [esi+0x08], edi
    c.edi = Pop(c);  // 0045CB40 pop edi
    c.esi = Pop(c);  // 0045CB41 pop esi
    return Ret(c, 0x8);  // 0045CB42 ret 0x08
}

// DynArray_Reserve12_PROLOGUE (0045CDE0): (ecx array of 12-byte entries, n, capacity) the count set to n with new entries from the defaults, the block regrown (AllocVec3s_PROLOGUE) when n passes the capacity
void DynArray_Reserve12_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0045CDE0 push esi
    c.esi = c.ecx;  // 0045CDE1 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0045CDE3 mov eax, [esi+0x04]
    Push(c, c.edi);  // 0045CDE6 push edi
    c.edi = R32(c.esp + 0xCu);  // 0045CDE7 mov edi, [esp+0x0C]
    if (c.edi > c.eax) goto loc_0045CE49;  // 0045CDED jnbe 0x0045CE49
    c.eax = R32(c.esi + 0x8u);  // 0045CDEF mov eax, [esi+0x08]
    if (c.edi <= c.eax) goto loc_0045CEA7;  // 0045CDF4 jbe 0x0045CEA7
    c.ecx = R32(c.esi);  // 0045CDFA mov ecx, [esi]
    c.eax = c.eax + c.eax * 2;  // 0045CDFC lea eax, [eax+eax*2]
    c.eax = c.ecx + c.eax * 4;  // 0045CDFF lea eax, [ecx+eax*4]
    c.edx = c.edi + c.edi * 2;  // 0045CE02 lea edx, [edi+edi*2]
    c.ecx = c.ecx + c.edx * 4;  // 0045CE05 lea ecx, [ecx+edx*4]
    if (c.eax == c.ecx) goto loc_0045CEA7;  // 0045CE0A jz 0x0045CEA7
loc_0045CE10:
    if (c.eax != 0) {  // 0045CE12 jz 0x0045CE3A
        LoadSS(c, 0, R32(0x922EB8u));  // 0045CE14 movss xmm0, dword ptr [0x00922EB8]
        W32(c.eax, c.xmm[0].u[0]);  // 0045CE1C movss [eax], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0045CE20 movss xmm0, dword ptr [0x00922EB8]
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0045CE28 movss [eax+0x04], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0045CE2D movss xmm0, dword ptr [0x00922EB8]
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0045CE35 movss [eax+0x08], xmm0
    }
    c.eax = c.eax + 0xCu;  // 0045CE3A add eax, 0x0C
    if (c.eax != c.ecx) goto loc_0045CE10;  // 0045CE3F jnz 0x0045CE10
    W32(c.esi + 0x8u, c.edi);  // 0045CE41 mov [esi+0x08], edi
    c.edi = Pop(c);  // 0045CE44 pop edi
    c.esi = Pop(c);  // 0045CE45 pop esi
    return Ret(c, 0x8);  // 0045CE46 ret 0x08
loc_0045CE49:
    c.eax = R32(c.esp + 0x10u);  // 0045CE49 mov eax, [esp+0x10]
    Push(c, c.ebx);  // 0045CE4D push ebx
    Push(c, c.eax);  // 0045CE4E push eax
    c.ecx = c.esi;  // 0045CE4F mov ecx, esi
    CallAt(c, 0x0045A240, 0x0045CE56);  // 0045CE51 call 0x0045A240
    c.ebx = c.eax;  // 0045CE56 mov ebx, eax
    c.edx = 0u;  // 0045CE58 xor edx, edx
    W32(c.esp + 0x10u, c.ebx);  // 0045CE5A mov [esp+0x10], ebx
    c.eax = 0u;  // 0045CE5E xor eax, eax
    Push(c, c.ebp);  // 0045CE60 push ebp
loc_0045CE61:
    c.ecx = R32(c.esi + 0x8u);  // 0045CE61 mov ecx, [esi+0x08]
    if (c.ecx >= c.edi) c.ecx = c.edi;  // 0045CE66 cmovnb ecx, edi (flags of 0045CE64 cmp ecx, edi)
    if (c.edx < c.ecx) {  // 0045CE6B jnb 0x0045CE8D
        c.ecx = R32(c.esi);  // 0045CE6D mov ecx, [esi]
        c.ecx = c.ecx + c.eax;  // 0045CE6F add ecx, eax
        c.ebp = R32(c.ecx);  // 0045CE71 mov ebp, [ecx]
        c.ebx = c.ebx + c.eax;  // 0045CE73 add ebx, eax
        W32(c.ebx, c.ebp);  // 0045CE75 mov [ebx], ebp
        c.ebp = R32(c.ecx + 0x4u);  // 0045CE77 mov ebp, [ecx+0x04]
        W32(c.ebx + 0x4u, c.ebp);  // 0045CE7A mov [ebx+0x04], ebp
        c.ecx = R32(c.ecx + 0x8u);  // 0045CE7D mov ecx, [ecx+0x08]
        W32(c.ebx + 0x8u, c.ecx);  // 0045CE80 mov [ebx+0x08], ecx
        c.ebx = R32(c.esp + 0x14u);  // 0045CE83 mov ebx, [esp+0x14]
        c.edx = c.edx + 1u;  // 0045CE87 inc edx
        c.eax = c.eax + 0xCu;  // 0045CE88 add eax, 0x0C
        goto loc_0045CE61;  // 0045CE8B jmp 0x0045CE61
    }
    c.eax = R32(c.esi);  // 0045CE8D mov eax, [esi]
    ua = c.eax;
    c.ebp = Pop(c);  // 0045CE91 pop ebp
    if (ua != 0) {  // 0045CE92 jz 0x0045CE9D
        Push(c, c.eax);  // 0045CE94 push eax
        CallAt(c, 0x002F5E10, 0x0045CE9A);  // 0045CE95 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045CE9A add esp, 0x04
    }
    c.edx = R32(c.esp + 0x14u);  // 0045CE9D mov edx, [esp+0x14]
    W32(c.esi, c.ebx);  // 0045CEA1 mov [esi], ebx
    W32(c.esi + 0x4u, c.edx);  // 0045CEA3 mov [esi+0x04], edx
    c.ebx = Pop(c);  // 0045CEA6 pop ebx
loc_0045CEA7:
    W32(c.esi + 0x8u, c.edi);  // 0045CEA7 mov [esi+0x08], edi
    c.edi = Pop(c);  // 0045CEAA pop edi
    c.esi = Pop(c);  // 0045CEAB pop esi
    return Ret(c, 0x8);  // 0045CEAC ret 0x08
}

// AllocAndConstruct_Catch (0045D428): a catch block of FUN_0045d3b0: the block freed (Scr_Free) and the exception thrown on (_CxxThrowException)
void AllocAndConstruct_Catch(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 0045D428 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 0045D42B push eax
    CallAt(c, 0x002F5E10, 0x0045D431);  // 0045D42C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0045D431 add esp, 0x04
    Push(c, 0x0u);  // 0045D434 push 0x00
    Push(c, 0x0u);  // 0045D436 push 0x00
    CallAt(c, 0x001F2302, 0x0045D43D);  // 0045D438 call 0x001F2302
    x86_trap(c, 0x45D43D, "int3");  // 0045D43D int3
}

// DynArray_ReserveInt0_PROLOGUE (0045D480): (ecx array of words, n, capacity) the count set to n with new words 0, the block regrown (Scr_Alloc) when n passes the capacity
void DynArray_ReserveInt0_PROLOGUE(X86Context& c) {
    Push(c, c.ebx);  // 0045D480 push ebx
    c.ebx = c.ecx;  // 0045D481 mov ebx, ecx
    c.eax = R32(c.ebx + 0x4u);  // 0045D483 mov eax, [ebx+0x04]
    Push(c, c.ebp);  // 0045D486 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0045D487 mov ebp, [esp+0x0C]
    if (c.ebp > c.eax) goto loc_0045D4BF;  // 0045D48D jnbe 0x0045D4BF
    c.eax = R32(c.ebx + 0x8u);  // 0045D48F mov eax, [ebx+0x08]
    if (c.ebp <= c.eax) goto loc_0045D524;  // 0045D494 jbe 0x0045D524
    c.ecx = R32(c.ebx);  // 0045D49A mov ecx, [ebx]
    c.eax = c.ecx + c.eax * 4;  // 0045D49C lea eax, [ecx+eax*4]
    c.ecx = c.ecx + c.ebp * 4;  // 0045D49F lea ecx, [ecx+ebp*4]
    if (c.eax == c.ecx) goto loc_0045D524;  // 0045D4A4 jz 0x0045D524
loc_0045D4A6:
    if (c.eax != 0) {  // 0045D4A8 jz 0x0045D4B0
        W32(c.eax, 0x0u);  // 0045D4AA mov dword ptr [eax], 0x00
    }
    c.eax = c.eax + 0x4u;  // 0045D4B0 add eax, 0x04
    if (c.eax != c.ecx) goto loc_0045D4A6;  // 0045D4B5 jnz 0x0045D4A6
    W32(c.ebx + 0x8u, c.ebp);  // 0045D4B7 mov [ebx+0x08], ebp
    c.ebp = Pop(c);  // 0045D4BA pop ebp
    c.ebx = Pop(c);  // 0045D4BB pop ebx
    return Ret(c, 0x8);  // 0045D4BC ret 0x08
loc_0045D4BF:
    Push(c, c.esi);  // 0045D4BF push esi
    c.esi = R32(c.esp + 0x14u);  // 0045D4C0 mov esi, [esp+0x14]
    Push(c, c.edi);  // 0045D4C4 push edi
    c.esi = c.esi << 2u;  // 0045D4C5 shl esi, 0x02
    Push(c, 0x4u);  // 0045D4C8 push 0x04
    Push(c, c.esi);  // 0045D4CA push esi
    CallAt(c, 0x002FB3D0, 0x0045D4D0);  // 0045D4CB call 0x002FB3D0
    c.edi = c.eax;  // 0045D4D0 mov edi, eax
    c.ecx = c.esi + c.edi * 1;  // 0045D4D2 lea ecx, [esi+edi*1]
    c.esp = c.esp + 0x8u;  // 0045D4D5 add esp, 0x08
    if (c.edi == c.ecx) goto loc_0045D4F1;  // 0045D4DA jz 0x0045D4F1
    c.esp = c.esp;  // 0045D4DC lea esp, [esp]
loc_0045D4E0:
    if (c.eax != 0) {  // 0045D4E2 jz 0x0045D4EA
        W32(c.eax, 0x0u);  // 0045D4E4 mov dword ptr [eax], 0x00
    }
    c.eax = c.eax + 0x4u;  // 0045D4EA add eax, 0x04
    if (c.eax != c.ecx) goto loc_0045D4E0;  // 0045D4EF jnz 0x0045D4E0
loc_0045D4F1:
    c.eax = 0u;  // 0045D4F1 xor eax, eax
loc_0045D4F3:
    c.ecx = R32(c.ebx + 0x8u);  // 0045D4F3 mov ecx, [ebx+0x08]
    if (c.ecx >= c.ebp) c.ecx = c.ebp;  // 0045D4F8 cmovnb ecx, ebp (flags of 0045D4F6 cmp ecx, ebp)
    if (c.eax < c.ecx) {  // 0045D4FD jnb 0x0045D50A
        c.ecx = R32(c.ebx);  // 0045D4FF mov ecx, [ebx]
        c.edx = R32(c.ecx + c.eax * 4);  // 0045D501 mov edx, [ecx+eax*4]
        W32(c.edi + c.eax * 4, c.edx);  // 0045D504 mov [edi+eax*4], edx
        c.eax = c.eax + 1u;  // 0045D507 inc eax
        goto loc_0045D4F3;  // 0045D508 jmp 0x0045D4F3
    }
    c.eax = R32(c.ebx);  // 0045D50A mov eax, [ebx]
    if (c.eax != 0) {  // 0045D50E jz 0x0045D519
        Push(c, c.eax);  // 0045D510 push eax
        CallAt(c, 0x002F5E10, 0x0045D516);  // 0045D511 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045D516 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 0045D519 mov eax, [esp+0x18]
    W32(c.ebx, c.edi);  // 0045D51D mov [ebx], edi
    c.edi = Pop(c);  // 0045D51F pop edi
    W32(c.ebx + 0x4u, c.eax);  // 0045D520 mov [ebx+0x04], eax
    c.esi = Pop(c);  // 0045D523 pop esi
loc_0045D524:
    W32(c.ebx + 0x8u, c.ebp);  // 0045D524 mov [ebx+0x08], ebp
    c.ebp = Pop(c);  // 0045D527 pop ebp
    c.ebx = Pop(c);  // 0045D528 pop ebx
    return Ret(c, 0x8);  // 0045D529 ret 0x08
}

// DynArray_Assign1C (0045D5F0): (ecx array of 28-byte entries, other) the entries' strings released (BroLvl_prologue_ReleaseStrings4C), the block freed, and other's entries copied into a new block (AllocAndConstruct1C_PROLOGUE, ScriptString_Assign); ret 4
void DynArray_Assign1C(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 0045D5F0 sub esp, 0x08
    Push(c, c.ebx);  // 0045D5F3 push ebx
    Push(c, c.ebp);  // 0045D5F4 push ebp
    c.ebp = c.ecx;  // 0045D5F5 mov ebp, ecx
    Push(c, c.esi);  // 0045D5F7 push esi
    c.esi = R32(c.ebp);  // 0045D5F8 mov esi, [ebp]
    ua = c.esi;
    Push(c, c.edi);  // 0045D5FD push edi
    W32(c.esp + 0x14u, c.ebp);  // 0045D5FE mov [esp+0x14], ebp
    if (ua == 0) goto loc_0045D62A;  // 0045D602 jz 0x0045D62A
    c.edi = R32(c.ebp + 0x8u);  // 0045D604 mov edi, [ebp+0x08]
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0x1Cu));  // 0045D607 imul edi, edi, 0x1C
    c.edi = c.edi + c.esi;  // 0045D60A add edi, esi
    if (c.esi == c.edi) goto loc_0045D61E;  // 0045D60E jz 0x0045D61E
loc_0045D610:
    c.ecx = c.esi;  // 0045D610 mov ecx, esi
    CallAt(c, 0x00458FD0, 0x0045D617);  // 0045D612 call 0x00458FD0
    c.esi = c.esi + 0x1Cu;  // 0045D617 add esi, 0x1C
    if (c.esi != c.edi) goto loc_0045D610;  // 0045D61C jnz 0x0045D610
loc_0045D61E:
    c.eax = R32(c.ebp);  // 0045D61E mov eax, [ebp]
    Push(c, c.eax);  // 0045D621 push eax
    CallAt(c, 0x002F5E10, 0x0045D627);  // 0045D622 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0045D627 add esp, 0x04
loc_0045D62A:
    c.ebx = R32(c.esp + 0x1Cu);  // 0045D62A mov ebx, [esp+0x1C]
    c.ecx = R32(c.ebx + 0x8u);  // 0045D62E mov ecx, [ebx+0x08]
    c.eax = 0u;  // 0045D631 xor eax, eax
    if (c.ecx == c.eax) goto loc_0045D6CD;  // 0045D635 jz 0x0045D6CD
    c.eax = R32(c.ebx + 0x4u);  // 0045D63B mov eax, [ebx+0x04]
    Push(c, c.eax);  // 0045D63E push eax
    c.ecx = c.ebp;  // 0045D63F mov ecx, ebp
    CallAt(c, 0x0045C120, 0x0045D646);  // 0045D641 call 0x0045C120
    c.ecx = R32(c.ebx + 0x8u);  // 0045D646 mov ecx, [ebx+0x08]
    c.ebp = 0u;  // 0045D649 xor ebp, ebp
    ua = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 0045D64D mov [esp+0x10], eax
    if (int32_t(ua) <= 0) goto loc_0045D6B1;  // 0045D651 jle 0x0045D6B1
    c.esi = 0xFFFFFFF8u;  // 0045D653 mov esi, 0xFFFFFFF8
    c.esi = c.esi - c.eax;  // 0045D658 sub esi, eax
    c.edi = c.eax + 0x8u;  // 0045D65A lea edi, [eax+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 0045D65D mov [esp+0x1C], esi
    goto loc_0045D667;  // 0045D661 jmp 0x0045D667
loc_0045D663:
    c.esi = R32(c.esp + 0x1Cu);  // 0045D663 mov esi, [esp+0x1C]
loc_0045D667:
    c.edx = R32(c.ebx);  // 0045D667 mov edx, [ebx]
    c.esi = c.esi + c.edi;  // 0045D669 add esi, edi
    c.ecx = R32(c.esi + c.edx * 1);  // 0045D66B mov ecx, [esi+edx*1]
    c.esi = c.esi + c.edx;  // 0045D66E add esi, edx
    c.edx = c.esi + 0x4u;  // 0045D670 lea edx, [esi+0x04]
    W32(c.edi - 0x8u, c.ecx);  // 0045D673 mov [edi-0x08], ecx
    Push(c, c.edx);  // 0045D676 push edx
    c.ecx = c.edi - 0x4u;  // 0045D677 lea ecx, [edi-0x04]
    CallAt(c, 0x0011D600, 0x0045D67F);  // 0045D67A call 0x0011D600
    c.eax = R32(c.esi + 0x8u);  // 0045D67F mov eax, [esi+0x08]
    c.ecx = c.esi + 0xCu;  // 0045D682 lea ecx, [esi+0x0C]
    Push(c, c.ecx);  // 0045D685 push ecx
    c.ecx = c.edi + 0x4u;  // 0045D686 lea ecx, [edi+0x04]
    W32(c.edi, c.eax);  // 0045D689 mov [edi], eax
    CallAt(c, 0x0011D600, 0x0045D690);  // 0045D68B call 0x0011D600
    c.edx = R32(c.esi + 0x10u);  // 0045D690 mov edx, [esi+0x10]
    W32(c.edi + 0x8u, c.edx);  // 0045D693 mov [edi+0x08], edx
    c.eax = R32(c.esi + 0x14u);  // 0045D696 mov eax, [esi+0x14]
    W32(c.edi + 0xCu, c.eax);  // 0045D699 mov [edi+0x0C], eax
    c.ecx = R32(c.esi + 0x18u);  // 0045D69C mov ecx, [esi+0x18]
    W32(c.edi + 0x10u, c.ecx);  // 0045D69F mov [edi+0x10], ecx
    c.eax = R32(c.ebx + 0x8u);  // 0045D6A2 mov eax, [ebx+0x08]
    c.ebp = c.ebp + 1u;  // 0045D6A5 inc ebp
    c.edi = c.edi + 0x1Cu;  // 0045D6A6 add edi, 0x1C
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_0045D663;  // 0045D6AB jl 0x0045D663
    c.eax = R32(c.esp + 0x10u);  // 0045D6AD mov eax, [esp+0x10]
loc_0045D6B1:
    c.ecx = R32(c.esp + 0x14u);  // 0045D6B1 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0045D6B5 pop edi
    W32(c.ecx, c.eax);  // 0045D6B6 mov [ecx], eax
    c.edx = R32(c.ebx + 0x8u);  // 0045D6B8 mov edx, [ebx+0x08]
    c.esi = Pop(c);  // 0045D6BB pop esi
    W32(c.ecx + 0x8u, c.edx);  // 0045D6BC mov [ecx+0x08], edx
    c.eax = R32(c.ebx + 0x4u);  // 0045D6BF mov eax, [ebx+0x04]
    c.ebp = Pop(c);  // 0045D6C2 pop ebp
    W32(c.ecx + 0x4u, c.eax);  // 0045D6C3 mov [ecx+0x04], eax
    c.ebx = Pop(c);  // 0045D6C6 pop ebx
    c.esp = c.esp + 0x8u;  // 0045D6C7 add esp, 0x08
    return Ret(c, 0x4);  // 0045D6CA ret 0x04
loc_0045D6CD:
    c.edi = Pop(c);  // 0045D6CD pop edi
    c.esi = Pop(c);  // 0045D6CE pop esi
    W32(c.ebp, c.eax);  // 0045D6CF mov [ebp], eax
    W32(c.ebp + 0x8u, c.eax);  // 0045D6D2 mov [ebp+0x08], eax
    W32(c.ebp + 0x4u, c.eax);  // 0045D6D5 mov [ebp+0x04], eax
    c.ebp = Pop(c);  // 0045D6D8 pop ebp
    c.ebx = Pop(c);  // 0045D6D9 pop ebx
    c.esp = c.esp + 0x8u;  // 0045D6DA add esp, 0x08
    return Ret(c, 0x4);  // 0045D6DD ret 0x04
}

// anim_wad_Anim_Ctor_PROLOGUE (0045D710): an anim wad object's constructor: its name strings made (ScriptString_FromRep) and its ten-word tables zeroed (BroLvl_prologue_ZeroTenWords)
void anim_wad_Anim_Ctor_PROLOGUE(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045D710 push 0xFFFFFFFF
    Push(c, 0x33DFDCu);  // 0045D712 push 0x33DFDC
    c.eax = R32(c.fs_base);  // 0045D717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045D71D push eax
    W32(c.fs_base, c.esp);  // 0045D71E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045D725 push ecx
    Push(c, c.esi);  // 0045D726 push esi
    c.esi = c.ecx;  // 0045D727 mov esi, ecx
    Push(c, c.edi);  // 0045D729 push edi
    c.edi = 0u;  // 0045D72A xor edi, edi
    W32(c.esi + 0x4u, c.edi);  // 0045D72C mov [esi+0x04], edi
    W32(c.esi, 0x7F5F4Cu);  // 0045D72F mov dword ptr [esi], 0x7F5F4C
    c.eax = R32(0x922EC0u);  // 0045D735 mov eax, [0x00922EC0]
    W32(c.esi + 0x8u, c.eax);  // 0045D73A mov [esi+0x08], eax
    c.ecx = R32(0x922EC0u);  // 0045D73D mov ecx, [0x00922EC0]
    W32(c.esi + 0xCu, c.ecx);  // 0045D743 mov [esi+0x0C], ecx
    Push(c, c.edi);  // 0045D746 push edi
    c.ecx = c.esi + 0x10u;  // 0045D747 lea ecx, [esi+0x10]
    W32(c.esp + 0xCu, c.esi);  // 0045D74A mov [esp+0x0C], esi
    CallAt(c, 0x0011D5D0, 0x0045D753);  // 0045D74E call 0x0011D5D0
    c.edx = R32(0x922EC0u);  // 0045D753 mov edx, [0x00922EC0]
    W32(c.esi + 0x14u, c.edx);  // 0045D759 mov [esi+0x14], edx
    c.eax = R32(0x922EC0u);  // 0045D75C mov eax, [0x00922EC0]
    W32(c.esi + 0x18u, c.eax);  // 0045D761 mov [esi+0x18], eax
    c.ecx = R32(0x922EC0u);  // 0045D764 mov ecx, [0x00922EC0]
    W32(c.esi + 0x1Cu, c.ecx);  // 0045D76A mov [esi+0x1C], ecx
    c.edx = R32(0x922EC0u);  // 0045D76D mov edx, [0x00922EC0]
    W32(c.esi + 0x20u, c.edx);  // 0045D773 mov [esi+0x20], edx
    c.eax = R32(0x922EC0u);  // 0045D776 mov eax, [0x00922EC0]
    W32(c.esi + 0x24u, c.eax);  // 0045D77B mov [esi+0x24], eax
    c.ecx = R32(0x922EC0u);  // 0045D77E mov ecx, [0x00922EC0]
    W32(c.esi + 0x28u, c.ecx);  // 0045D784 mov [esi+0x28], ecx
    c.edx = R32(0x922EC0u);  // 0045D787 mov edx, [0x00922EC0]
    W32(c.esi + 0x2Cu, c.edx);  // 0045D78D mov [esi+0x2C], edx
    c.eax = R32(0x922EC0u);  // 0045D790 mov eax, [0x00922EC0]
    W32(c.esi + 0x30u, c.eax);  // 0045D795 mov [esi+0x30], eax
    c.ecx = R32(0x922EC0u);  // 0045D798 mov ecx, [0x00922EC0]
    W32(c.esi + 0x34u, c.ecx);  // 0045D79E mov [esi+0x34], ecx
    c.edx = R32(0x922EC0u);  // 0045D7A1 mov edx, [0x00922EC0]
    W32(c.esi + 0x38u, c.edx);  // 0045D7A7 mov [esi+0x38], edx
    c.eax = R32(0x922EC0u);  // 0045D7AA mov eax, [0x00922EC0]
    W32(c.esi + 0x3Cu, c.eax);  // 0045D7AF mov [esi+0x3C], eax
    c.ecx = R32(0x922EC0u);  // 0045D7B2 mov ecx, [0x00922EC0]
    W32(c.esi + 0x40u, c.ecx);  // 0045D7B8 mov [esi+0x40], ecx
    c.edx = R32(0x922EC0u);  // 0045D7BB mov edx, [0x00922EC0]
    W32(c.esi + 0x44u, c.edx);  // 0045D7C1 mov [esi+0x44], edx
    c.eax = R32(0x922EC0u);  // 0045D7C4 mov eax, [0x00922EC0]
    W32(c.esi + 0x48u, c.eax);  // 0045D7C9 mov [esi+0x48], eax
    c.ecx = R32(0x922EC0u);  // 0045D7CC mov ecx, [0x00922EC0]
    W32(c.esi + 0x4Cu, c.ecx);  // 0045D7D2 mov [esi+0x4C], ecx
    c.edx = R32(0x922EC0u);  // 0045D7D5 mov edx, [0x00922EC0]
    W32(c.esi + 0x50u, c.edx);  // 0045D7DB mov [esi+0x50], edx
    LoadSS(c, 0, R32(0x922EACu));  // 0045D7DE movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x54u, c.xmm[0].u[0]);  // 0045D7E6 movss [esi+0x54], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 0045D7EB movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x58u, c.xmm[0].u[0]);  // 0045D7F3 movss [esi+0x58], xmm0
    c.eax = R32(0x922EC0u);  // 0045D7F8 mov eax, [0x00922EC0]
    W32(c.esi + 0x5Cu, c.eax);  // 0045D7FD mov [esi+0x5C], eax
    LoadSS(c, 0, R32(0x922EACu));  // 0045D800 movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.edi);  // 0045D808 push edi
    c.ecx = c.esi + 0x64u;  // 0045D809 lea ecx, [esi+0x64]
    W32(c.esp + 0x18u, c.edi);  // 0045D80C mov [esp+0x18], edi
    W32(c.esi + 0x60u, c.xmm[0].u[0]);  // 0045D810 movss [esi+0x60], xmm0
    CallAt(c, 0x0011D5D0, 0x0045D81A);  // 0045D815 call 0x0011D5D0
    LoadSS(c, 0, R32(0x922EACu));  // 0045D81A movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x68u, c.xmm[0].u[0]);  // 0045D822 movss [esi+0x68], xmm0
    c.ecx = R32(0x922EC0u);  // 0045D827 mov ecx, [0x00922EC0]
    W32(c.esi + 0x6Cu, c.ecx);  // 0045D82D mov [esi+0x6C], ecx
    c.edx = R32(0x922EC0u);  // 0045D830 mov edx, [0x00922EC0]
    W32(c.esi + 0x70u, c.edx);  // 0045D836 mov [esi+0x70], edx
    c.eax = R32(0x922EC0u);  // 0045D839 mov eax, [0x00922EC0]
    W32(c.esi + 0x74u, c.eax);  // 0045D83E mov [esi+0x74], eax
    c.ecx = R32(0x922EC0u);  // 0045D841 mov ecx, [0x00922EC0]
    W32(c.esi + 0x78u, c.ecx);  // 0045D847 mov [esi+0x78], ecx
    c.edx = R32(0x922EC0u);  // 0045D84A mov edx, [0x00922EC0]
    W32(c.esi + 0x7Cu, c.edx);  // 0045D850 mov [esi+0x7C], edx
    c.eax = R32(0x922EC0u);  // 0045D853 mov eax, [0x00922EC0]
    W32(c.esi + 0x80u, c.eax);  // 0045D858 mov [esi+0x80], eax
    c.ecx = R32(0x922EC0u);  // 0045D85E mov ecx, [0x00922EC0]
    W32(c.esi + 0x84u, c.ecx);  // 0045D864 mov [esi+0x84], ecx
    c.edx = R32(0x922EC0u);  // 0045D86A mov edx, [0x00922EC0]
    W32(c.esi + 0x88u, c.edx);  // 0045D870 mov [esi+0x88], edx
    c.eax = R32(0x922EC0u);  // 0045D876 mov eax, [0x00922EC0]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0045D87B mov byte ptr [esp+0x14], 0x01
    W32(c.esi + 0x8Cu, c.eax);  // 0045D880 mov [esi+0x8C], eax
    LoadSS(c, 0, R32(0x922EACu));  // 0045D886 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x90u, c.xmm[0].u[0]);  // 0045D88E movss [esi+0x90], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 0045D896 movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.edi);  // 0045D89E push edi
    c.ecx = c.esi + 0x98u;  // 0045D89F lea ecx, [esi+0x98]
    W32(c.esi + 0x94u, c.xmm[0].u[0]);  // 0045D8A5 movss [esi+0x94], xmm0
    CallAt(c, 0x0011D5D0, 0x0045D8B2);  // 0045D8AD call 0x0011D5D0
    LoadSS(c, 0, R32(0x922EACu));  // 0045D8B2 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x9Cu, c.xmm[0].u[0]);  // 0045D8BA movss [esi+0x9C], xmm0
    c.ecx = R32(0x922EC0u);  // 0045D8C2 mov ecx, [0x00922EC0]
    W32(c.esi + 0xA0u, c.ecx);  // 0045D8C8 mov [esi+0xA0], ecx
    Push(c, c.edi);  // 0045D8CE push edi
    c.ecx = c.esi + 0xA4u;  // 0045D8CF lea ecx, [esi+0xA4]
    W8(c.esp + 0x18u, uint8_t(0x2u));  // 0045D8D5 mov byte ptr [esp+0x18], 0x02
    CallAt(c, 0x0011D5D0, 0x0045D8DF);  // 0045D8DA call 0x0011D5D0
    c.edx = R32(0x922EB4u);  // 0045D8DF mov edx, [0x00922EB4]
    W32(c.esi + 0xA8u, c.edx);  // 0045D8E5 mov [esi+0xA8], edx
    c.eax = R32(0x922EB4u);  // 0045D8EB mov eax, [0x00922EB4]
    W32(c.esi + 0xACu, c.eax);  // 0045D8F0 mov [esi+0xAC], eax
    c.ecx = R32(0x922EB4u);  // 0045D8F6 mov ecx, [0x00922EB4]
    W32(c.esi + 0xB0u, c.ecx);  // 0045D8FC mov [esi+0xB0], ecx
    c.edx = R32(0x922EB4u);  // 0045D902 mov edx, [0x00922EB4]
    W32(c.esi + 0xB4u, c.edx);  // 0045D908 mov [esi+0xB4], edx
    c.eax = R32(0x922EB4u);  // 0045D90E mov eax, [0x00922EB4]
    W32(c.esi + 0xB8u, c.eax);  // 0045D913 mov [esi+0xB8], eax
    c.ecx = R32(0x922EB4u);  // 0045D919 mov ecx, [0x00922EB4]
    W32(c.esi + 0xBCu, c.ecx);  // 0045D91F mov [esi+0xBC], ecx
    LoadSS(c, 0, R32(0x922EACu));  // 0045D925 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0xC0u, c.xmm[0].u[0]);  // 0045D92D movss [esi+0xC0], xmm0
    c.edx = R32(0x922EC0u);  // 0045D935 mov edx, [0x00922EC0]
    W32(c.esi + 0xC4u, c.edx);  // 0045D93B mov [esi+0xC4], edx
    c.eax = R32(0x922EC0u);  // 0045D941 mov eax, [0x00922EC0]
    W32(c.esi + 0xC8u, c.eax);  // 0045D946 mov [esi+0xC8], eax
    c.ecx = R32(0x922EC0u);  // 0045D94C mov ecx, [0x00922EC0]
    W32(c.esi + 0xCCu, c.ecx);  // 0045D952 mov [esi+0xCC], ecx
    c.edx = R32(0x922EC0u);  // 0045D958 mov edx, [0x00922EC0]
    W32(c.esi + 0xD0u, c.edx);  // 0045D95E mov [esi+0xD0], edx
    c.eax = R32(0x922EC0u);  // 0045D964 mov eax, [0x00922EC0]
    W32(c.esi + 0xD4u, c.eax);  // 0045D969 mov [esi+0xD4], eax
    c.ecx = R32(0x922EC0u);  // 0045D96F mov ecx, [0x00922EC0]
    W32(c.esi + 0xD8u, c.ecx);  // 0045D975 mov [esi+0xD8], ecx
    c.edx = R32(0x922EC0u);  // 0045D97B mov edx, [0x00922EC0]
    W32(c.esi + 0xDCu, c.edx);  // 0045D981 mov [esi+0xDC], edx
    c.eax = R32(0x922EC0u);  // 0045D987 mov eax, [0x00922EC0]
    W32(c.esi + 0xE0u, c.eax);  // 0045D98C mov [esi+0xE0], eax
    c.ecx = R32(0x922EC0u);  // 0045D992 mov ecx, [0x00922EC0]
    W32(c.esi + 0xE4u, c.ecx);  // 0045D998 mov [esi+0xE4], ecx
    c.edx = R32(0x922EC0u);  // 0045D99E mov edx, [0x00922EC0]
    W32(c.esi + 0xE8u, c.edx);  // 0045D9A4 mov [esi+0xE8], edx
    c.eax = R32(0x922EC0u);  // 0045D9AA mov eax, [0x00922EC0]
    W32(c.esi + 0xECu, c.eax);  // 0045D9AF mov [esi+0xEC], eax
    c.ecx = R32(0x922EC0u);  // 0045D9B5 mov ecx, [0x00922EC0]
    W32(c.esi + 0xF0u, c.ecx);  // 0045D9BB mov [esi+0xF0], ecx
    c.edx = R32(0x922EC0u);  // 0045D9C1 mov edx, [0x00922EC0]
    W32(c.esi + 0xF4u, c.edx);  // 0045D9C7 mov [esi+0xF4], edx
    c.eax = R32(0x922EC0u);  // 0045D9CD mov eax, [0x00922EC0]
    W32(c.esi + 0xF8u, c.eax);  // 0045D9D2 mov [esi+0xF8], eax
    c.ecx = R32(0x922EC0u);  // 0045D9D8 mov ecx, [0x00922EC0]
    W32(c.esi + 0xFCu, c.ecx);  // 0045D9DE mov [esi+0xFC], ecx
    c.edx = R32(0x922EC0u);  // 0045D9E4 mov edx, [0x00922EC0]
    W32(c.esi + 0x100u, c.edx);  // 0045D9EA mov [esi+0x100], edx
    c.eax = R32(0x922EC0u);  // 0045D9F0 mov eax, [0x00922EC0]
    W32(c.esi + 0x104u, c.eax);  // 0045D9F5 mov [esi+0x104], eax
    c.ecx = R32(0x922EC0u);  // 0045D9FB mov ecx, [0x00922EC0]
    W32(c.esi + 0x108u, c.ecx);  // 0045DA01 mov [esi+0x108], ecx
    c.edx = R32(0x922EC0u);  // 0045DA07 mov edx, [0x00922EC0]
    W32(c.esi + 0x10Cu, c.edx);  // 0045DA0D mov [esi+0x10C], edx
    c.eax = R32(0x922EC0u);  // 0045DA13 mov eax, [0x00922EC0]
    Push(c, c.edi);  // 0045DA18 push edi
    c.ecx = c.esi + 0x114u;  // 0045DA19 lea ecx, [esi+0x114]
    W8(c.esp + 0x18u, uint8_t(0x3u));  // 0045DA1F mov byte ptr [esp+0x18], 0x03
    W32(c.esi + 0x110u, c.eax);  // 0045DA24 mov [esi+0x110], eax
    CallAt(c, 0x0011D5D0, 0x0045DA2F);  // 0045DA2A call 0x0011D5D0
    LoadSS(c, 0, R32(0x922EACu));  // 0045DA2F movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x118u, c.xmm[0].u[0]);  // 0045DA37 movss [esi+0x118], xmm0
    c.ecx = R32(0x922EB4u);  // 0045DA3F mov ecx, [0x00922EB4]
    W32(c.esi + 0x11Cu, c.ecx);  // 0045DA45 mov [esi+0x11C], ecx
    c.edx = R32(0x922EB4u);  // 0045DA4B mov edx, [0x00922EB4]
    W32(c.esi + 0x120u, c.edx);  // 0045DA51 mov [esi+0x120], edx
    c.eax = R32(0x922EB4u);  // 0045DA57 mov eax, [0x00922EB4]
    W32(c.esi + 0x124u, c.eax);  // 0045DA5C mov [esi+0x124], eax
    W32(c.esi + 0x128u, c.edi);  // 0045DA62 mov [esi+0x128], edi
    c.ecx = R32(0x922EC0u);  // 0045DA68 mov ecx, [0x00922EC0]
    W32(c.esi + 0x12Cu, c.ecx);  // 0045DA6E mov [esi+0x12C], ecx
    W32(c.esi + 0x130u, c.edi);  // 0045DA74 mov [esi+0x130], edi
    W32(c.esi + 0x134u, c.edi);  // 0045DA7A mov [esi+0x134], edi
    W32(c.esi + 0x138u, c.edi);  // 0045DA80 mov [esi+0x138], edi
    LoadSS(c, 0, R32(0x922EACu));  // 0045DA86 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x13Cu, c.xmm[0].u[0]);  // 0045DA8E movss [esi+0x13C], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 0045DA96 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x140u, c.xmm[0].u[0]);  // 0045DA9E movss [esi+0x140], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 0045DAA6 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x144u, c.xmm[0].u[0]);  // 0045DAAE movss [esi+0x144], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 0045DAB6 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x148u, c.xmm[0].u[0]);  // 0045DABE movss [esi+0x148], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 0045DAC6 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x14Cu, c.xmm[0].u[0]);  // 0045DACE movss [esi+0x14C], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 0045DAD6 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x150u, c.xmm[0].u[0]);  // 0045DADE movss [esi+0x150], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 0045DAE6 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x154u, c.xmm[0].u[0]);  // 0045DAEE movss [esi+0x154], xmm0
    c.edx = R32(0x922EC0u);  // 0045DAF6 mov edx, [0x00922EC0]
    W32(c.esi + 0x158u, c.edx);  // 0045DAFC mov [esi+0x158], edx
    LoadSS(c, 0, R32(0x922EACu));  // 0045DB02 movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.edi);  // 0045DB0A push edi
    c.ecx = c.esi + 0x160u;  // 0045DB0B lea ecx, [esi+0x160]
    W8(c.esp + 0x18u, uint8_t(0x5u));  // 0045DB11 mov byte ptr [esp+0x18], 0x05
    W32(c.esi + 0x15Cu, c.xmm[0].u[0]);  // 0045DB16 movss [esi+0x15C], xmm0
    CallAt(c, 0x0011D5D0, 0x0045DB23);  // 0045DB1E call 0x0011D5D0
    c.ecx = c.esi + 0x164u;  // 0045DB23 lea ecx, [esi+0x164]
    W8(c.esp + 0x14u, uint8_t(0x6u));  // 0045DB29 mov byte ptr [esp+0x14], 0x06
    CallAt(c, 0x0045A4E0, 0x0045DB33);  // 0045DB2E call 0x0045A4E0
    c.eax = R32(0x922EC0u);  // 0045DB33 mov eax, [0x00922EC0]
    W32(c.esi + 0x18Cu, c.eax);  // 0045DB38 mov [esi+0x18C], eax
    c.ecx = R32(0x922EC0u);  // 0045DB3E mov ecx, [0x00922EC0]
    W32(c.esi + 0x190u, c.ecx);  // 0045DB44 mov [esi+0x190], ecx
    Push(c, c.edi);  // 0045DB4A push edi
    c.ecx = c.esi + 0x194u;  // 0045DB4B lea ecx, [esi+0x194]
    CallAt(c, 0x0011D5D0, 0x0045DB56);  // 0045DB51 call 0x0011D5D0
    LoadSS(c, 0, R32(0x922EACu));  // 0045DB56 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(c.esp + 0xCu);  // 0045DB5E mov ecx, [esp+0x0C]
    W32(c.esi + 0x198u, c.xmm[0].u[0]);  // 0045DB62 movss [esi+0x198], xmm0
    c.edi = Pop(c);  // 0045DB6A pop edi
    c.eax = c.esi;  // 0045DB6B mov eax, esi
    c.esi = Pop(c);  // 0045DB6D pop esi
    W32(c.fs_base, c.ecx);  // 0045DB6E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045DB75 add esp, 0x10
    return Ret(c);  // 0045DB78 ret
}

// HashMap_LowerBound_PROLOGUE (0045E450): (ecx map, out, key; ret 8) the first node of the key's bucket whose key is not less than key, or the end
void HashMap_LowerBound_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0045E450 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0045E451 mov eax, [esp+0x0C]
    c.edx = R32(c.ecx + 0x20u);  // 0045E455 mov edx, [ecx+0x20]
    Push(c, c.esi);  // 0045E458 push esi
    c.esi = R32(c.eax);  // 0045E459 mov esi, [eax]
    c.eax = c.esi;  // 0045E45B mov eax, esi
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0045E45D xor eax, 0xDEADBEEF
    Push(c, c.edi);  // 0045E462 push edi
    c.edi = R32(c.ecx + 0x24u);  // 0045E463 mov edi, [ecx+0x24]
    c.eax = c.eax & c.edx;  // 0045E466 and eax, edx
    if (c.edi <= c.eax) {  // 0045E46A jnbe 0x0045E475
        c.edx = c.edx >> 1u;  // 0045E46C shr edx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0045E46E or edi, 0xFFFFFFFF
        c.edi = c.edi - c.edx;  // 0045E471 sub edi, edx
        c.eax = c.eax + c.edi;  // 0045E473 add eax, edi
    }
    c.edx = R32(c.ecx + 0x14u);  // 0045E475 mov edx, [ecx+0x14]
    c.edi = R32(c.edx + c.eax * 4 + 0x4u);  // 0045E478 mov edi, [edx+eax*4+0x04]
    c.edx = c.edx + c.eax * 4;  // 0045E47C lea edx, [edx+eax*4]
    c.eax = R32(c.edx);  // 0045E47F mov eax, [edx]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 0045E483 mov [esp+0x14], eax
    if (ua == ub) goto loc_0045E49F;  // 0045E487 jz 0x0045E49F
    c.edx = c.edi;  // 0045E489 mov edx, edi
    goto loc_0045E490;  // 0045E48B jmp 0x0045E490
loc_0045E490:
    if (int32_t(R32(c.eax + 0x8u)) >= int32_t(c.esi)) goto loc_0045E4AE;  // 0045E493 jnl 0x0045E4AE
    c.eax = R32(c.eax);  // 0045E495 mov eax, [eax]
    if (c.eax != c.edx) goto loc_0045E490;  // 0045E499 jnz 0x0045E490
    W32(c.esp + 0x14u, c.eax);  // 0045E49B mov [esp+0x14], eax
loc_0045E49F:
    c.edx = R32(c.ecx + 0x8u);  // 0045E49F mov edx, [ecx+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0045E4A2 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0045E4A6 pop edi
    W32(c.eax, c.edx);  // 0045E4A7 mov [eax], edx
    c.esi = Pop(c);  // 0045E4A9 pop esi
    c.ecx = Pop(c);  // 0045E4AA pop ecx
    return Ret(c, 0x8);  // 0045E4AB ret 0x08
loc_0045E4AE:
    ua = c.esi; ub = R32(c.eax + 0x8u);
    W32(c.esp + 0x14u, c.eax);  // 0045E4B1 mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) {  // 0045E4B5 jnl 0x0045E4D0
        c.eax = R32(c.ecx + 0x8u);  // 0045E4B7 mov eax, [ecx+0x08]
        W32(c.esp + 0x8u, c.eax);  // 0045E4BA mov [esp+0x08], eax
        c.eax = c.esp + 0x8u;  // 0045E4BE lea eax, [esp+0x08]
        c.ecx = R32(c.eax);  // 0045E4C2 mov ecx, [eax]
        c.eax = R32(c.esp + 0x10u);  // 0045E4C4 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 0045E4C8 pop edi
        W32(c.eax, c.ecx);  // 0045E4C9 mov [eax], ecx
        c.esi = Pop(c);  // 0045E4CB pop esi
        c.ecx = Pop(c);  // 0045E4CC pop ecx
        return Ret(c, 0x8);  // 0045E4CD ret 0x08
    }
    c.eax = c.esp + 0x14u;  // 0045E4D0 lea eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 0045E4D4 mov ecx, [eax]
    c.eax = R32(c.esp + 0x10u);  // 0045E4D6 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0045E4DA pop edi
    W32(c.eax, c.ecx);  // 0045E4DB mov [eax], ecx
    c.esi = Pop(c);  // 0045E4DD pop esi
    c.ecx = Pop(c);  // 0045E4DE pop ecx
    return Ret(c, 0x8);  // 0045E4DF ret 0x08
}

// HashMap_LowerBound_PROLOGUE_Loop (0045E48D): the loop of HashMap_LowerBound_PROLOGUE: the bucket's nodes walked while their key is less than esi
void HashMap_LowerBound_PROLOGUE_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0045E48D lea ecx, [ecx]
loc_0045E490:
    if (int32_t(R32(c.eax + 0x8u)) < int32_t(c.esi)) {  // 0045E493 jnl 0x0045E4AE
        c.eax = R32(c.eax);  // 0045E495 mov eax, [eax]
        if (c.eax != c.edx) goto loc_0045E490;  // 0045E499 jnz 0x0045E490
        W32(c.esp + 0x14u, c.eax);  // 0045E49B mov [esp+0x14], eax
        c.edx = R32(c.ecx + 0x8u);  // 0045E49F mov edx, [ecx+0x08]
        c.eax = R32(c.esp + 0x10u);  // 0045E4A2 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 0045E4A6 pop edi
        W32(c.eax, c.edx);  // 0045E4A7 mov [eax], edx
        c.esi = Pop(c);  // 0045E4A9 pop esi
        c.ecx = Pop(c);  // 0045E4AA pop ecx
        return Ret(c, 0x8);  // 0045E4AB ret 0x08
    }
    ua = c.esi; ub = R32(c.eax + 0x8u);
    W32(c.esp + 0x14u, c.eax);  // 0045E4B1 mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) {  // 0045E4B5 jnl 0x0045E4D0
        c.eax = R32(c.ecx + 0x8u);  // 0045E4B7 mov eax, [ecx+0x08]
        W32(c.esp + 0x8u, c.eax);  // 0045E4BA mov [esp+0x08], eax
        c.eax = c.esp + 0x8u;  // 0045E4BE lea eax, [esp+0x08]
        c.ecx = R32(c.eax);  // 0045E4C2 mov ecx, [eax]
        c.eax = R32(c.esp + 0x10u);  // 0045E4C4 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 0045E4C8 pop edi
        W32(c.eax, c.ecx);  // 0045E4C9 mov [eax], ecx
        c.esi = Pop(c);  // 0045E4CB pop esi
        c.ecx = Pop(c);  // 0045E4CC pop ecx
        return Ret(c, 0x8);  // 0045E4CD ret 0x08
    }
    c.eax = c.esp + 0x14u;  // 0045E4D0 lea eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 0045E4D4 mov ecx, [eax]
    c.eax = R32(c.esp + 0x10u);  // 0045E4D6 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0045E4DA pop edi
    W32(c.eax, c.ecx);  // 0045E4DB mov [eax], ecx
    c.esi = Pop(c);  // 0045E4DD pop esi
    c.ecx = Pop(c);  // 0045E4DE pop ecx
    return Ret(c, 0x8);  // 0045E4DF ret 0x08
}

// HashMap_Find_PROLOGUE (0045E6D0): (ecx map, out, key; ret 8) the node holding key, or the end when there is none
void HashMap_Find_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0045E6D0 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0045E6D1 mov eax, [esp+0x0C]
    c.edx = R32(c.ecx + 0x20u);  // 0045E6D5 mov edx, [ecx+0x20]
    Push(c, c.esi);  // 0045E6D8 push esi
    c.esi = R32(c.eax);  // 0045E6D9 mov esi, [eax]
    c.eax = c.esi;  // 0045E6DB mov eax, esi
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0045E6DD xor eax, 0xDEADBEEF
    Push(c, c.edi);  // 0045E6E2 push edi
    c.edi = R32(c.ecx + 0x24u);  // 0045E6E3 mov edi, [ecx+0x24]
    c.eax = c.eax & c.edx;  // 0045E6E6 and eax, edx
    if (c.edi <= c.eax) {  // 0045E6EA jnbe 0x0045E6F5
        c.edx = c.edx >> 1u;  // 0045E6EC shr edx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0045E6EE or edi, 0xFFFFFFFF
        c.edi = c.edi - c.edx;  // 0045E6F1 sub edi, edx
        c.eax = c.eax + c.edi;  // 0045E6F3 add eax, edi
    }
    c.edx = R32(c.ecx + 0x14u);  // 0045E6F5 mov edx, [ecx+0x14]
    c.edi = R32(c.edx + c.eax * 4 + 0x4u);  // 0045E6F8 mov edi, [edx+eax*4+0x04]
    c.edx = c.edx + c.eax * 4;  // 0045E6FC lea edx, [edx+eax*4]
    c.eax = R32(c.edx);  // 0045E6FF mov eax, [edx]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 0045E703 mov [esp+0x14], eax
    if (ua == ub) goto loc_0045E71F;  // 0045E707 jz 0x0045E71F
    c.edx = c.edi;  // 0045E709 mov edx, edi
    goto loc_0045E710;  // 0045E70B jmp 0x0045E710
loc_0045E710:
    if (R32(c.eax + 0x8u) >= c.esi) goto loc_0045E72E;  // 0045E713 jnb 0x0045E72E
    c.eax = R32(c.eax);  // 0045E715 mov eax, [eax]
    if (c.eax != c.edx) goto loc_0045E710;  // 0045E719 jnz 0x0045E710
    W32(c.esp + 0x14u, c.eax);  // 0045E71B mov [esp+0x14], eax
loc_0045E71F:
    c.edx = R32(c.ecx + 0x8u);  // 0045E71F mov edx, [ecx+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0045E722 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0045E726 pop edi
    W32(c.eax, c.edx);  // 0045E727 mov [eax], edx
    c.esi = Pop(c);  // 0045E729 pop esi
    c.ecx = Pop(c);  // 0045E72A pop ecx
    return Ret(c, 0x8);  // 0045E72B ret 0x08
loc_0045E72E:
    ua = c.esi; ub = R32(c.eax + 0x8u);
    W32(c.esp + 0x14u, c.eax);  // 0045E731 mov [esp+0x14], eax
    if (ua < ub) {  // 0045E735 jnb 0x0045E750
        c.eax = R32(c.ecx + 0x8u);  // 0045E737 mov eax, [ecx+0x08]
        W32(c.esp + 0x8u, c.eax);  // 0045E73A mov [esp+0x08], eax
        c.eax = c.esp + 0x8u;  // 0045E73E lea eax, [esp+0x08]
        c.ecx = R32(c.eax);  // 0045E742 mov ecx, [eax]
        c.eax = R32(c.esp + 0x10u);  // 0045E744 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 0045E748 pop edi
        W32(c.eax, c.ecx);  // 0045E749 mov [eax], ecx
        c.esi = Pop(c);  // 0045E74B pop esi
        c.ecx = Pop(c);  // 0045E74C pop ecx
        return Ret(c, 0x8);  // 0045E74D ret 0x08
    }
    c.eax = c.esp + 0x14u;  // 0045E750 lea eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 0045E754 mov ecx, [eax]
    c.eax = R32(c.esp + 0x10u);  // 0045E756 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0045E75A pop edi
    W32(c.eax, c.ecx);  // 0045E75B mov [eax], ecx
    c.esi = Pop(c);  // 0045E75D pop esi
    c.ecx = Pop(c);  // 0045E75E pop ecx
    return Ret(c, 0x8);  // 0045E75F ret 0x08
}

// HashMap_Find_PROLOGUE_Loop (0045E70D): the loop of HashMap_Find_PROLOGUE: the bucket's nodes walked while their key is less than esi, then the key checked
void HashMap_Find_PROLOGUE_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0045E70D lea ecx, [ecx]
loc_0045E710:
    if (R32(c.eax + 0x8u) < c.esi) {  // 0045E713 jnb 0x0045E72E
        c.eax = R32(c.eax);  // 0045E715 mov eax, [eax]
        if (c.eax != c.edx) goto loc_0045E710;  // 0045E719 jnz 0x0045E710
        W32(c.esp + 0x14u, c.eax);  // 0045E71B mov [esp+0x14], eax
        c.edx = R32(c.ecx + 0x8u);  // 0045E71F mov edx, [ecx+0x08]
        c.eax = R32(c.esp + 0x10u);  // 0045E722 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 0045E726 pop edi
        W32(c.eax, c.edx);  // 0045E727 mov [eax], edx
        c.esi = Pop(c);  // 0045E729 pop esi
        c.ecx = Pop(c);  // 0045E72A pop ecx
        return Ret(c, 0x8);  // 0045E72B ret 0x08
    }
    ua = c.esi; ub = R32(c.eax + 0x8u);
    W32(c.esp + 0x14u, c.eax);  // 0045E731 mov [esp+0x14], eax
    if (ua < ub) {  // 0045E735 jnb 0x0045E750
        c.eax = R32(c.ecx + 0x8u);  // 0045E737 mov eax, [ecx+0x08]
        W32(c.esp + 0x8u, c.eax);  // 0045E73A mov [esp+0x08], eax
        c.eax = c.esp + 0x8u;  // 0045E73E lea eax, [esp+0x08]
        c.ecx = R32(c.eax);  // 0045E742 mov ecx, [eax]
        c.eax = R32(c.esp + 0x10u);  // 0045E744 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 0045E748 pop edi
        W32(c.eax, c.ecx);  // 0045E749 mov [eax], ecx
        c.esi = Pop(c);  // 0045E74B pop esi
        c.ecx = Pop(c);  // 0045E74C pop ecx
        return Ret(c, 0x8);  // 0045E74D ret 0x08
    }
    c.eax = c.esp + 0x14u;  // 0045E750 lea eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 0045E754 mov ecx, [eax]
    c.eax = R32(c.esp + 0x10u);  // 0045E756 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0045E75A pop edi
    W32(c.eax, c.ecx);  // 0045E75B mov [eax], ecx
    c.esi = Pop(c);  // 0045E75D pop esi
    c.ecx = Pop(c);  // 0045E75E pop ecx
    return Ret(c, 0x8);  // 0045E75F ret 0x08
}

// std_list_BuyNodeKeyArray_Catch (0045EAAE): a catch block of std_list_BuyNodeKeyArray_PROLOGUE: the node freed (Scr_Free) and the exception thrown on
void std_list_BuyNodeKeyArray_Catch(X86Context& c) {
    c.edx = R32(c.ebp - 0x14u);  // 0045EAAE mov edx, [ebp-0x14]
    Push(c, c.edx);  // 0045EAB1 push edx
    CallAt(c, 0x002F5E10, 0x0045EAB7);  // 0045EAB2 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0045EAB7 add esp, 0x04
    c.edx = 0u;  // 0045EABA xor edx, edx
    Push(c, c.edx);  // 0045EABC push edx
    Push(c, c.edx);  // 0045EABD push edx
    CallAt(c, 0x001F2302, 0x0045EAC3);  // 0045EABE call 0x001F2302
    x86_trap(c, 0x45EAC3, "int3");  // 0045EAC3 int3
}

// std_vector_InsertN4_PROLOGUE (0045ECC0): (ecx vector of words, where, n, value*; ret 0xC) n copies of the value inserted at where, the block regrown when needed (std_vector_Xlen_PROLOGUE past the maximum)
void std_vector_InsertN4_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0045ECC0 push ebp
    c.ebp = c.esp;  // 0045ECC1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0045ECC3 push 0xFFFFFFFF
    Push(c, 0x33E050u);  // 0045ECC5 push 0x33E050
    c.eax = R32(c.fs_base);  // 0045ECCA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045ECD0 push eax
    W32(c.fs_base, c.esp);  // 0045ECD1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0045ECD8 sub esp, 0x0C
    c.eax = R32(c.ebp + 0x10u);  // 0045ECDB mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 0045ECDE push ebx
    Push(c, c.esi);  // 0045ECDF push esi
    c.esi = c.ecx;  // 0045ECE0 mov esi, ecx
    c.edx = R32(c.esi + 0x4u);  // 0045ECE2 mov edx, [esi+0x04]
    ua = c.edx;
    c.ecx = R32(c.eax);  // 0045ECE7 mov ecx, [eax]
    Push(c, c.edi);  // 0045ECE9 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0045ECEA mov [ebp-0x10], esp
    W32(c.ebp + 0x10u, c.ecx);  // 0045ECED mov [ebp+0x10], ecx
    if (ua == 0) {  // 0045ECF0 jnz 0x0045ECF6
        c.eax = 0u;  // 0045ECF2 xor eax, eax
        goto loc_0045ECFE;  // 0045ECF4 jmp 0x0045ECFE
    }
    c.eax = R32(c.esi + 0xCu);  // 0045ECF6 mov eax, [esi+0x0C]
    c.eax = c.eax - c.edx;  // 0045ECF9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0045ECFB sar eax, 0x02
loc_0045ECFE:
    c.ebx = R32(c.ebp + 0xCu);  // 0045ECFE mov ebx, [ebp+0x0C]
    if (c.ebx == 0) goto loc_0045EEF3;  // 0045ED03 jz 0x0045EEF3
    if (c.edx == 0) {  // 0045ED0B jnz 0x0045ED11
        c.ecx = 0u;  // 0045ED0D xor ecx, ecx
        goto loc_0045ED19;  // 0045ED0F jmp 0x0045ED19
    }
    c.ecx = R32(c.esi + 0x8u);  // 0045ED11 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0045ED14 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0045ED16 sar ecx, 0x02
loc_0045ED19:
    c.edi = 0x3FFFFFFFu;  // 0045ED19 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0045ED1E sub edi, ecx
    if (c.edi < c.ebx) {  // 0045ED22 jnb 0x0045ED2B
        c.ecx = c.esi;  // 0045ED24 mov ecx, esi
        CallAt(c, 0x0045EB70, 0x0045ED2B);  // 0045ED26 call 0x0045EB70
    }
    if (c.edx == 0) {  // 0045ED2D jnz 0x0045ED33
        c.ecx = 0u;  // 0045ED2F xor ecx, ecx
        goto loc_0045ED3B;  // 0045ED31 jmp 0x0045ED3B
    }
    c.ecx = R32(c.esi + 0x8u);  // 0045ED33 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0045ED36 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0045ED38 sar ecx, 0x02
loc_0045ED3B:
    c.ecx = c.ecx + c.ebx;  // 0045ED3B add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0045EE46;  // 0045ED3F jnb 0x0045EE46
    c.ecx = c.eax;  // 0045ED45 mov ecx, eax
    c.ecx = c.ecx >> 1u;  // 0045ED47 shr ecx, 0x01
    c.edi = 0x3FFFFFFFu;  // 0045ED49 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0045ED4E sub edi, ecx
    if (c.edi < c.eax) {  // 0045ED52 jnb 0x0045ED58
        c.eax = 0u;  // 0045ED54 xor eax, eax
        goto loc_0045ED5A;  // 0045ED56 jmp 0x0045ED5A
    }
    c.eax = c.eax + c.ecx;  // 0045ED58 add eax, ecx
loc_0045ED5A:
    if (c.edx == 0) {  // 0045ED5C jnz 0x0045ED62
        c.ecx = 0u;  // 0045ED5E xor ecx, ecx
        goto loc_0045ED6A;  // 0045ED60 jmp 0x0045ED6A
    }
    c.ecx = R32(c.esi + 0x8u);  // 0045ED62 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0045ED65 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0045ED67 sar ecx, 0x02
loc_0045ED6A:
    c.ecx = c.ecx + c.ebx;  // 0045ED6A add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0045ED82;  // 0045ED6E jnb 0x0045ED82
    if (c.edx == 0) {  // 0045ED72 jnz 0x0045ED78
        c.eax = 0u;  // 0045ED74 xor eax, eax
        goto loc_0045ED80;  // 0045ED76 jmp 0x0045ED80
    }
    c.eax = R32(c.esi + 0x8u);  // 0045ED78 mov eax, [esi+0x08]
    c.eax = c.eax - c.edx;  // 0045ED7B sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0045ED7D sar eax, 0x02
loc_0045ED80:
    c.eax = c.eax + c.ebx;  // 0045ED80 add eax, ebx
loc_0045ED82:
    c.eax = c.eax << 2u;  // 0045ED82 shl eax, 0x02
    Push(c, 0x4u);  // 0045ED85 push 0x04
    Push(c, c.eax);  // 0045ED87 push eax
    W32(c.ebp - 0x14u, c.eax);  // 0045ED88 mov [ebp-0x14], eax
    CallAt(c, 0x002FB3D0, 0x0045ED90);  // 0045ED8B call 0x002FB3D0
    c.edx = R32(c.ebp + 0x8u);  // 0045ED90 mov edx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0x8u);  // 0045ED93 mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 0045ED96 push edx
    c.edi = c.eax;  // 0045ED97 mov edi, eax
    c.eax = R32(c.esi + 0x4u);  // 0045ED99 mov eax, [esi+0x04]
    Push(c, c.esi);  // 0045ED9C push esi
    Push(c, c.edi);  // 0045ED9D push edi
    Push(c, c.ecx);  // 0045ED9E push ecx
    Push(c, c.eax);  // 0045ED9F push eax
    W32(c.ebp - 0x18u, c.edi);  // 0045EDA0 mov [ebp-0x18], edi
    W32(c.ebp - 0x4u, 0x0u);  // 0045EDA3 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0045C990, 0x0045EDAF);  // 0045EDAA call 0x0045C990
    c.edx = R32(c.ebp + 0x8u);  // 0045EDAF mov edx, [ebp+0x08]
    c.esp = c.esp + 0x1Cu;  // 0045EDB2 add esp, 0x1C
    Push(c, c.edx);  // 0045EDB5 push edx
    Push(c, c.esi);  // 0045EDB6 push esi
    c.ecx = c.ebp + 0x10u;  // 0045EDB7 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0045EDBA push ecx
    Push(c, c.ebx);  // 0045EDBB push ebx
    Push(c, c.eax);  // 0045EDBC push eax
    W32(c.ebp + 0xCu, c.eax);  // 0045EDBD mov [ebp+0x0C], eax
    CallAt(c, 0x0045D6E0, 0x0045EDC5);  // 0045EDC0 call 0x0045D6E0
    c.edx = R32(c.ebp + 0xCu);  // 0045EDC5 mov edx, [ebp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 0045EDC8 mov ecx, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 0045EDCB add esp, 0x14
    c.eax = c.edx + c.ebx * 4;  // 0045EDCE lea eax, [edx+ebx*4]
    c.edx = R32(c.ebp + 0x8u);  // 0045EDD1 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0045EDD4 push edx
    Push(c, c.esi);  // 0045EDD5 push esi
    Push(c, c.eax);  // 0045EDD6 push eax
    c.eax = R32(c.ebp + 0x8u);  // 0045EDD7 mov eax, [ebp+0x08]
    Push(c, c.ecx);  // 0045EDDA push ecx
    Push(c, c.eax);  // 0045EDDB push eax
    CallAt(c, 0x0045C990, 0x0045EDE1);  // 0045EDDC call 0x0045C990
    c.ecx = R32(c.esi + 0x4u);  // 0045EDE1 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0045EDE4 add esp, 0x14
    ua = c.ecx;
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 0045EDE9 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    if (ua == 0) {  // 0045EDF0 jnz 0x0045EDF6
        c.eax = 0u;  // 0045EDF2 xor eax, eax
        goto loc_0045EDFE;  // 0045EDF4 jmp 0x0045EDFE
    }
    c.eax = R32(c.esi + 0x8u);  // 0045EDF6 mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 0045EDF9 sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0045EDFB sar eax, 0x02
loc_0045EDFE:
    c.ebx = c.ebx + c.eax;  // 0045EDFE add ebx, eax
    if (c.ecx != 0) {  // 0045EE02 jz 0x0045EE0D
        Push(c, c.ecx);  // 0045EE04 push ecx
        CallAt(c, 0x002F5E10, 0x0045EE0A);  // 0045EE05 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045EE0A add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0x14u);  // 0045EE0D mov ecx, [ebp-0x14]
    c.ecx = c.ecx + c.edi;  // 0045EE10 add ecx, edi
    c.edx = c.edi + c.ebx * 4;  // 0045EE12 lea edx, [edi+ebx*4]
    W32(c.esi + 0xCu, c.ecx);  // 0045EE15 mov [esi+0x0C], ecx
    W32(c.esi + 0x8u, c.edx);  // 0045EE18 mov [esi+0x08], edx
    W32(c.esi + 0x4u, c.edi);  // 0045EE1B mov [esi+0x04], edi
    c.ecx = R32(c.ebp - 0xCu);  // 0045EE1E mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 0045EE21 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0045EE28 pop edi
    c.esi = Pop(c);  // 0045EE29 pop esi
    c.ebx = Pop(c);  // 0045EE2A pop ebx
    c.esp = c.ebp;  // 0045EE2B mov esp, ebp
    c.ebp = Pop(c);  // 0045EE2D pop ebp
    return Ret(c, 0xC);  // 0045EE2E ret 0x0C
loc_0045EE46:
    c.eax = R32(c.esi + 0x8u);  // 0045EE46 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0045EE49 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0045EE4C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0045EE4E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0045EE50 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0045EE55 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0045EE5C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0045EE5F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0045EE62 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0045EE63 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0045EE66 push esi
    if (ua < ub) {  // 0045EE67 jnb 0x0045EEC6
        c.ecx = c.ecx + c.edi;  // 0045EE69 add ecx, edi
        Push(c, c.ecx);  // 0045EE6B push ecx
        Push(c, c.eax);  // 0045EE6C push eax
        Push(c, c.edi);  // 0045EE6D push edi
        CallAt(c, 0x0045C990, 0x0045EE73);  // 0045EE6E call 0x0045C990
        c.eax = R32(c.esi + 0x8u);  // 0045EE73 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0045EE76 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0045EE78 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0045EE7B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0045EE7D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0045EE80 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0045EE81 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0045EE84 sub ebx, edx
        Push(c, c.ebx);  // 0045EE86 push ebx
        Push(c, c.eax);  // 0045EE87 push eax
        c.ecx = c.esi;  // 0045EE88 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0045EE8A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x0045EE96);  // 0045EE91 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 0045EE96 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0045EE99 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0045EE9C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0045EE9E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0045EEA1 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0045EEA4 mov esi, ebx
        Push(c, c.ecx);  // 0045EEA6 push ecx
        c.esi = c.esi - c.eax;  // 0045EEA7 sub esi, eax
        Push(c, c.esi);  // 0045EEA9 push esi
        Push(c, c.edi);  // 0045EEAA push edi
        CallAt(c, 0x00458F40, 0x0045EEB0);  // 0045EEAB call 0x00458F40
        c.esp = c.esp + 0xCu;  // 0045EEB0 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0045EEB3 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0045EEB6 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0045EEBD pop edi
        c.esi = Pop(c);  // 0045EEBE pop esi
        c.ebx = Pop(c);  // 0045EEBF pop ebx
        c.esp = c.ebp;  // 0045EEC0 mov esp, ebp
        c.ebp = Pop(c);  // 0045EEC2 pop ebp
        return Ret(c, 0xC);  // 0045EEC3 ret 0x0C
    }
    Push(c, c.eax);  // 0045EEC6 push eax
    c.ebx = c.eax;  // 0045EEC7 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0045EEC9 sub ebx, ecx
    Push(c, c.eax);  // 0045EECB push eax
    Push(c, c.ebx);  // 0045EECC push ebx
    CallAt(c, 0x0045C990, 0x0045EED2);  // 0045EECD call 0x0045C990
    W32(c.esi + 0x8u, c.eax);  // 0045EED2 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0045EED5 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0045EED8 push eax
    Push(c, c.ebx);  // 0045EED9 push ebx
    Push(c, c.edi);  // 0045EEDA push edi
    CallAt(c, 0x0045BCA0, 0x0045EEE0);  // 0045EEDB call 0x0045BCA0
    c.edx = R32(c.ebp + 0x8u);  // 0045EEE0 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0045EEE3 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0045EEE6 push ecx
    c.edx = c.edx + c.edi;  // 0045EEE7 add edx, edi
    Push(c, c.edx);  // 0045EEE9 push edx
    Push(c, c.edi);  // 0045EEEA push edi
    CallAt(c, 0x00458F40, 0x0045EEF0);  // 0045EEEB call 0x00458F40
    c.esp = c.esp + 0x2Cu;  // 0045EEF0 add esp, 0x2C
loc_0045EEF3:
    c.ecx = R32(c.ebp - 0xCu);  // 0045EEF3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0045EEF6 pop edi
    c.esi = Pop(c);  // 0045EEF7 pop esi
    W32(c.fs_base, c.ecx);  // 0045EEF8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045EEFF pop ebx
    c.esp = c.ebp;  // 0045EF00 mov esp, ebp
    c.ebp = Pop(c);  // 0045EF02 pop ebp
    return Ret(c, 0xC);  // 0045EF03 ret 0x0C
}

// std_vector_InsertN4_Catch (0045EE31): a catch block of std_vector_InsertN4_PROLOGUE: the new block freed (Scr_Free)
void std_vector_InsertN4_Catch(X86Context& c) {
    c.eax = R32(c.ebp - 0x18u);  // 0045EE31 mov eax, [ebp-0x18]
    Push(c, c.eax);  // 0045EE34 push eax
    CallAt(c, 0x002F5E10, 0x0045EE3A);  // 0045EE35 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0045EE3A add esp, 0x04
    return Jump(c, 0x0045EE3D);  // 0045EE3A runs on into 0045EE3D
}

// std_vector_InsertN4_PROLOGUE_InPlace (0045EE3D): the part of std_vector_InsertN4_PROLOGUE that inserts within the capacity: the tail moved (std_copy_backward_u32, std_uninitialized_copy_u32) and the gap filled (std_fill_u32, BroLvl_prologue_UninitFillN); ret 0xC
void std_vector_InsertN4_PROLOGUE_InPlace(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 0045EE3D push 0x00
    Push(c, 0x0u);  // 0045EE3F push 0x00
    CallAt(c, 0x001F2302, 0x0045EE46);  // 0045EE41 call 0x001F2302
    c.eax = R32(c.esi + 0x8u);  // 0045EE46 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0045EE49 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0045EE4C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0045EE4E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0045EE50 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0045EE55 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0045EE5C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0045EE5F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0045EE62 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0045EE63 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0045EE66 push esi
    if (ua < ub) {  // 0045EE67 jnb 0x0045EEC6
        c.ecx = c.ecx + c.edi;  // 0045EE69 add ecx, edi
        Push(c, c.ecx);  // 0045EE6B push ecx
        Push(c, c.eax);  // 0045EE6C push eax
        Push(c, c.edi);  // 0045EE6D push edi
        CallAt(c, 0x0045C990, 0x0045EE73);  // 0045EE6E call 0x0045C990
        c.eax = R32(c.esi + 0x8u);  // 0045EE73 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0045EE76 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0045EE78 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0045EE7B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0045EE7D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0045EE80 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0045EE81 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0045EE84 sub ebx, edx
        Push(c, c.ebx);  // 0045EE86 push ebx
        Push(c, c.eax);  // 0045EE87 push eax
        c.ecx = c.esi;  // 0045EE88 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0045EE8A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x0045EE96);  // 0045EE91 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 0045EE96 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0045EE99 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0045EE9C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0045EE9E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0045EEA1 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0045EEA4 mov esi, ebx
        Push(c, c.ecx);  // 0045EEA6 push ecx
        c.esi = c.esi - c.eax;  // 0045EEA7 sub esi, eax
        Push(c, c.esi);  // 0045EEA9 push esi
        Push(c, c.edi);  // 0045EEAA push edi
        CallAt(c, 0x00458F40, 0x0045EEB0);  // 0045EEAB call 0x00458F40
        c.esp = c.esp + 0xCu;  // 0045EEB0 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0045EEB3 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0045EEB6 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0045EEBD pop edi
        c.esi = Pop(c);  // 0045EEBE pop esi
        c.ebx = Pop(c);  // 0045EEBF pop ebx
        c.esp = c.ebp;  // 0045EEC0 mov esp, ebp
        c.ebp = Pop(c);  // 0045EEC2 pop ebp
        return Ret(c, 0xC);  // 0045EEC3 ret 0x0C
    }
    Push(c, c.eax);  // 0045EEC6 push eax
    c.ebx = c.eax;  // 0045EEC7 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0045EEC9 sub ebx, ecx
    Push(c, c.eax);  // 0045EECB push eax
    Push(c, c.ebx);  // 0045EECC push ebx
    CallAt(c, 0x0045C990, 0x0045EED2);  // 0045EECD call 0x0045C990
    W32(c.esi + 0x8u, c.eax);  // 0045EED2 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0045EED5 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0045EED8 push eax
    Push(c, c.ebx);  // 0045EED9 push ebx
    Push(c, c.edi);  // 0045EEDA push edi
    CallAt(c, 0x0045BCA0, 0x0045EEE0);  // 0045EEDB call 0x0045BCA0
    c.edx = R32(c.ebp + 0x8u);  // 0045EEE0 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0045EEE3 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0045EEE6 push ecx
    c.edx = c.edx + c.edi;  // 0045EEE7 add edx, edi
    Push(c, c.edx);  // 0045EEE9 push edx
    Push(c, c.edi);  // 0045EEEA push edi
    CallAt(c, 0x00458F40, 0x0045EEF0);  // 0045EEEB call 0x00458F40
    c.esp = c.esp + 0x2Cu;  // 0045EEF0 add esp, 0x2C
    c.ecx = R32(c.ebp - 0xCu);  // 0045EEF3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0045EEF6 pop edi
    c.esi = Pop(c);  // 0045EEF7 pop esi
    W32(c.fs_base, c.ecx);  // 0045EEF8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045EEFF pop ebx
    c.esp = c.ebp;  // 0045EF00 mov esp, ebp
    c.ebp = Pop(c);  // 0045EF02 pop ebp
    return Ret(c, 0xC);  // 0045EF03 ret 0x0C
}

// std_vector_ConstructN4_Catch (0045F329): a catch block of std_vector_ConstructN4_PROLOGUE: the vector cleared (BroLvl_prologue_DynArray_Clear) and the exception thrown on
void std_vector_ConstructN4_Catch(X86Context& c) {
    c.ecx = R32(c.ebp - 0x14u);  // 0045F329 mov ecx, [ebp-0x14]
    CallAt(c, 0x0045E780, 0x0045F331);  // 0045F32C call 0x0045E780
    Push(c, 0x0u);  // 0045F331 push 0x00
    Push(c, 0x0u);  // 0045F333 push 0x00
    CallAt(c, 0x001F2302, 0x0045F33A);  // 0045F335 call 0x001F2302
    x86_trap(c, 0x45F33A, "int3");  // 0045F33A int3
}

// std_list_InsertRange_PROLOGUE (0045F3E0): (ecx list, where, first, last) the frame of the range insert (SEH frame, ebx = where); runs on into its loop at 0x45F400
void std_list_InsertRange_PROLOGUE(X86Context& c) {
    Push(c, c.ebp);  // 0045F3E0 push ebp
    c.ebp = c.esp;  // 0045F3E1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0045F3E3 push 0xFFFFFFFF
    Push(c, 0x33E4D0u);  // 0045F3E5 push 0x33E4D0
    c.eax = R32(c.fs_base);  // 0045F3EA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045F3F0 push eax
    W32(c.fs_base, c.esp);  // 0045F3F1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0045F3F8 sub esp, 0x0C
    Push(c, c.ebx);  // 0045F3FB push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0045F3FC mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0045F3FF push esi
    return Jump(c, 0x0045F400);  // 0045F3FF runs on into 0045F400
}

// std_list_InsertRange_PROLOGUE_First (0045F400): a piece of std_list_InsertRange_PROLOGUE: esi = first; runs on into the loop at 0x45F403
void std_list_InsertRange_PROLOGUE_First(X86Context& c) {
    c.esi = R32(c.ebp + 0xCu);  // 0045F400 mov esi, [ebp+0x0C]
    return Jump(c, 0x0045F403);  // 0045F400 runs on into 0045F403
}

// std_list_InsertRange_PROLOGUE_Loop (0045F403): the loop of std_list_InsertRange_PROLOGUE: a node built for each element from first to last (std_list_BuyNodeScrString_PROLOGUE), the size raised (std_list_IncSize_PROLOGUE) and the node linked before where; ret 0x10
void std_list_InsertRange_PROLOGUE_Loop(X86Context& c) {
    Push(c, c.edi);  // 0045F403 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0045F404 mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.ecx);  // 0045F407 mov [ebp-0x14], ecx
    W32(c.ebp - 0x18u, c.esi);  // 0045F40A mov [ebp-0x18], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0045F40D mov dword ptr [ebp-0x04], 0x00
loc_0045F414:
    if (c.esi != R32(c.ebp + 0x10u)) {  // 0045F417 jz 0x0045F473
        c.ecx = R32(c.ebp - 0x14u);  // 0045F419 mov ecx, [ebp-0x14]
        c.eax = c.esi + 0x8u;  // 0045F41C lea eax, [esi+0x08]
        Push(c, c.eax);  // 0045F41F push eax
        c.eax = R32(c.ebx + 0x4u);  // 0045F420 mov eax, [ebx+0x04]
        Push(c, c.eax);  // 0045F423 push eax
        Push(c, c.ebx);  // 0045F424 push ebx
        CallAt(c, 0x0045D3B0, 0x0045F42A);  // 0045F425 call 0x0045D3B0
        c.ecx = R32(c.ebp - 0x14u);  // 0045F42A mov ecx, [ebp-0x14]
        Push(c, 0x1u);  // 0045F42D push 0x01
        c.edi = c.eax;  // 0045F42F mov edi, eax
        CallAt(c, 0x0045EAD0, 0x0045F436);  // 0045F431 call 0x0045EAD0
        W32(c.ebx + 0x4u, c.edi);  // 0045F436 mov [ebx+0x04], edi
        c.ecx = R32(c.edi + 0x4u);  // 0045F439 mov ecx, [edi+0x04]
        W32(c.ecx, c.edi);  // 0045F43C mov [ecx], edi
        c.esi = R32(c.esi);  // 0045F43E mov esi, [esi]
        W32(c.ebp + 0xCu, c.esi);  // 0045F440 mov [ebp+0x0C], esi
        goto loc_0045F414;  // 0045F443 jmp 0x0045F414
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0045F473 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0045F476 pop edi
    c.esi = Pop(c);  // 0045F477 pop esi
    W32(c.fs_base, c.ecx);  // 0045F478 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045F47F pop ebx
    c.esp = c.ebp;  // 0045F480 mov esp, ebp
    c.ebp = Pop(c);  // 0045F482 pop ebp
    return Ret(c, 0x10);  // 0045F483 ret 0x10
}

// std_list_InsertRange_Catch (0045F445): a catch block of std_list_InsertRange_PROLOGUE: the nodes inserted so far erased (BroLvl_prologue_StringList_Erase) and the exception thrown on; ret 0x10
void std_list_InsertRange_Catch(X86Context& c) {
    c.esi = R32(c.ebp - 0x18u);  // 0045F445 mov esi, [ebp-0x18]
    c.edi = R32(c.ebp + 0xCu);  // 0045F448 mov edi, [ebp+0x0C]
    if (c.esi == c.edi) goto loc_0045F46A;  // 0045F44D jz 0x0045F46A
    c.ebx = R32(c.ebp - 0x14u);  // 0045F44F mov ebx, [ebp-0x14]
loc_0045F452:
    c.edx = R32(c.ebp + 0x8u);  // 0045F452 mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x4u);  // 0045F455 mov eax, [edx+0x04]
    Push(c, c.eax);  // 0045F458 push eax
    c.eax = c.ebp + 0xCu;  // 0045F459 lea eax, [ebp+0x0C]
    Push(c, c.eax);  // 0045F45C push eax
    c.ecx = c.ebx;  // 0045F45D mov ecx, ebx
    CallAt(c, 0x0045E580, 0x0045F464);  // 0045F45F call 0x0045E580
    c.esi = R32(c.esi);  // 0045F464 mov esi, [esi]
    if (c.esi != c.edi) goto loc_0045F452;  // 0045F468 jnz 0x0045F452
loc_0045F46A:
    Push(c, 0x0u);  // 0045F46A push 0x00
    Push(c, 0x0u);  // 0045F46C push 0x00
    CallAt(c, 0x001F2302, 0x0045F473);  // 0045F46E call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0045F473 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0045F476 pop edi
    c.esi = Pop(c);  // 0045F477 pop esi
    W32(c.fs_base, c.ecx);  // 0045F478 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045F47F pop ebx
    c.esp = c.ebp;  // 0045F480 mov esp, ebp
    c.ebp = Pop(c);  // 0045F482 pop ebp
    return Ret(c, 0x10);  // 0045F483 ret 0x10
}

// HashMap_CopyFrom_PROLOGUE (0045F650): (ecx map, other; ret 4) other's bucket vector size, traits and list copied (WordVector_Resize_PROLOGUE, std_list_InsertRange_PROLOGUE) and the buckets pointed at the copied nodes
void HashMap_CopyFrom_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0045F650 push ebp
    c.ebp = c.esp;  // 0045F651 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0045F653 push 0xFFFFFFFF
    Push(c, 0x33E510u);  // 0045F655 push 0x33E510
    c.eax = R32(c.fs_base);  // 0045F65A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045F660 push eax
    W32(c.fs_base, c.esp);  // 0045F661 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0045F668 sub esp, 0x08
    Push(c, c.ebx);  // 0045F66B push ebx
    Push(c, c.esi);  // 0045F66C push esi
    Push(c, c.edi);  // 0045F66D push edi
    c.edi = R32(c.ebp + 0x8u);  // 0045F66E mov edi, [ebp+0x08]
    c.esi = c.ecx;  // 0045F671 mov esi, ecx
    c.ecx = R32(c.edi + 0x14u);  // 0045F673 mov ecx, [edi+0x14]
    ua = c.ecx;
    c.edx = R32(c.esi + 0x8u);  // 0045F678 mov edx, [esi+0x08]
    W32(c.ebp - 0x10u, c.esp);  // 0045F67B mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.esi);  // 0045F67E mov [ebp-0x14], esi
    if (ua == 0) {  // 0045F681 jnz 0x0045F687
        c.eax = 0u;  // 0045F683 xor eax, eax
        goto loc_0045F68F;  // 0045F685 jmp 0x0045F68F
    }
    c.eax = R32(c.edi + 0x18u);  // 0045F687 mov eax, [edi+0x18]
    c.eax = c.eax - c.ecx;  // 0045F68A sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0045F68C sar eax, 0x02
loc_0045F68F:
    Push(c, c.edx);  // 0045F68F push edx
    c.ecx = c.esi + 0x10u;  // 0045F690 lea ecx, [esi+0x10]
    Push(c, c.eax);  // 0045F693 push eax
    CallAt(c, 0x0045F250, 0x0045F699);  // 0045F694 call 0x0045F250
    c.eax = R32(c.edi + 0x20u);  // 0045F699 mov eax, [edi+0x20]
    W32(c.esi + 0x20u, c.eax);  // 0045F69C mov [esi+0x20], eax
    c.ecx = R32(c.edi + 0x24u);  // 0045F69F mov ecx, [edi+0x24]
    W32(c.esi + 0x24u, c.ecx);  // 0045F6A2 mov [esi+0x24], ecx
    c.ebx = c.esi + 0x4u;  // 0045F6A5 lea ebx, [esi+0x04]
    c.ecx = c.ebx;  // 0045F6A8 mov ecx, ebx
    CallAt(c, 0x0045E540, 0x0045F6AF);  // 0045F6AA call 0x0045E540
    c.eax = R32(c.edi + 0x8u);  // 0045F6AF mov eax, [edi+0x08]
    c.edx = R32(c.ebp + 0x8u);  // 0045F6B2 mov edx, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0045F6B5 mov ecx, [eax]
    Push(c, c.edx);  // 0045F6B7 push edx
    Push(c, c.eax);  // 0045F6B8 push eax
    c.eax = R32(c.esi + 0x8u);  // 0045F6B9 mov eax, [esi+0x08]
    Push(c, c.ecx);  // 0045F6BC push ecx
    Push(c, c.eax);  // 0045F6BD push eax
    c.ecx = c.ebx;  // 0045F6BE mov ecx, ebx
    W32(c.ebp - 0x4u, 0x0u);  // 0045F6C0 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0045F3E0, 0x0045F6CC);  // 0045F6C7 call 0x0045F3E0
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 0045F6CC mov al, byte ptr [edi]
    c.ecx = R32(c.esi + 0x8u);  // 0045F6CE mov ecx, [esi+0x08]
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0045F6D1 mov byte ptr [esi], al
    c.edx = R32(c.ecx);  // 0045F6D3 mov edx, [ecx]
    c.eax = R32(c.edi + 0x8u);  // 0045F6D5 mov eax, [edi+0x08]
    c.ebx = R32(c.eax);  // 0045F6D8 mov ebx, [eax]
    W32(c.ebp + 0x8u, c.edx);  // 0045F6DA mov [ebp+0x08], edx
    c.edx = 0u;  // 0045F6DD xor edx, edx
loc_0045F6E0:
    c.ecx = R32(c.esi + 0x14u);  // 0045F6E0 mov ecx, [esi+0x14]
    if (c.ecx == 0) goto loc_0045F74A;  // 0045F6E5 jz 0x0045F74A
    c.eax = R32(c.esi + 0x18u);  // 0045F6E7 mov eax, [esi+0x18]
    c.eax = c.eax - c.ecx;  // 0045F6EA sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0045F6EC sar eax, 0x02
    if (c.edx >= c.eax) goto loc_0045F74A;  // 0045F6F1 jnb 0x0045F74A
    c.eax = R32(c.edi + 0x14u);  // 0045F6F3 mov eax, [edi+0x14]
    c.ecx = c.edx * 4;  // 0045F6F6 lea ecx, [edx*4]
    c.eax = c.eax + c.ecx;  // 0045F6FD add eax, ecx
    if (c.ebx == R32(c.eax)) {  // 0045F701 jnz 0x0045F710
        c.eax = R32(c.esi + 0x14u);  // 0045F703 mov eax, [esi+0x14]
        c.eax = c.eax + c.ecx;  // 0045F706 add eax, ecx
        c.ecx = R32(c.ebp + 0x8u);  // 0045F708 mov ecx, [ebp+0x08]
        W32(c.eax, c.ecx);  // 0045F70B mov [eax], ecx
        c.edx = c.edx + 1u;  // 0045F70D inc edx
        goto loc_0045F6E0;  // 0045F70E jmp 0x0045F6E0
    }
    c.eax = R32(c.ebp + 0x8u);  // 0045F710 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0045F713 mov ecx, [eax]
    c.ebx = R32(c.ebx);  // 0045F715 mov ebx, [ebx]
    W32(c.ebp + 0x8u, c.ecx);  // 0045F717 mov [ebp+0x08], ecx
    goto loc_0045F6E0;  // 0045F71A jmp 0x0045F6E0
loc_0045F74A:
    c.ecx = R32(c.ebp - 0xCu);  // 0045F74A mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0045F74D pop edi
    c.esi = Pop(c);  // 0045F74E pop esi
    W32(c.fs_base, c.ecx);  // 0045F74F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045F756 pop ebx
    c.esp = c.ebp;  // 0045F757 mov esp, ebp
    c.ebp = Pop(c);  // 0045F759 pop ebp
    return Ret(c, 0x4);  // 0045F75A ret 0x04
}

// HashMap_CopyFrom_Catch (0045F71C): a catch block of HashMap_CopyFrom_PROLOGUE: the list cleared (std_list_Clear_PROLOGUE_45E540), the buckets reset (std_fill_u32_PROLOGUE) and the exception thrown on; ret 4
void HashMap_CopyFrom_Catch(X86Context& c) {
    c.esi = R32(c.ebp - 0x14u);  // 0045F71C mov esi, [ebp-0x14]
    c.ecx = c.esi + 0x4u;  // 0045F71F lea ecx, [esi+0x04]
    CallAt(c, 0x0045E540, 0x0045F727);  // 0045F722 call 0x0045E540
    c.eax = R32(c.esi + 0x18u);  // 0045F727 mov eax, [esi+0x18]
    c.edx = R32(c.esi + 0x8u);  // 0045F72A mov edx, [esi+0x08]
    c.esi = R32(c.esi + 0x14u);  // 0045F72D mov esi, [esi+0x14]
    c.ecx = c.ebp + 0x8u;  // 0045F730 lea ecx, [ebp+0x08]
    Push(c, c.ecx);  // 0045F733 push ecx
    Push(c, c.eax);  // 0045F734 push eax
    Push(c, c.esi);  // 0045F735 push esi
    W32(c.ebp + 0x8u, c.edx);  // 0045F736 mov [ebp+0x08], edx
    CallAt(c, 0x00458F40, 0x0045F73E);  // 0045F739 call 0x00458F40
    c.esp = c.esp + 0xCu;  // 0045F73E add esp, 0x0C
    Push(c, 0x0u);  // 0045F741 push 0x00
    Push(c, 0x0u);  // 0045F743 push 0x00
    CallAt(c, 0x001F2302, 0x0045F74A);  // 0045F745 call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0045F74A mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0045F74D pop edi
    c.esi = Pop(c);  // 0045F74E pop esi
    W32(c.fs_base, c.ecx);  // 0045F74F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045F756 pop ebx
    c.esp = c.ebp;  // 0045F757 mov esp, ebp
    c.ebp = Pop(c);  // 0045F759 pop ebp
    return Ret(c, 0x4);  // 0045F75A ret 0x04
}

// std_list_ClearFree (00460360): (ecx list) each node's own list cleared (std_list_Clear_2) and the node freed (Z_Free), then the head freed
void std_list_ClearFree(X86Context& c) {
    goto loc_00460360;
loc_00028400:
    Push(c, c.esi);  // 00028400 push esi
    c.esi = c.ecx;  // 00028401 mov esi, ecx
    c.eax = R32(c.esi + 0x14u);  // 00028403 mov eax, [esi+0x14]
    Push(c, c.edi);  // 00028406 push edi
    c.edi = 0u;  // 00028407 xor edi, edi
    if (c.eax != c.edi) {  // 0002840B jz 0x00028416
        Push(c, c.eax);  // 0002840D push eax
        CallAt(c, 0x000428D0, 0x00028413);  // 0002840E call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00028413 add esp, 0x04
    }
    W32(c.esi + 0x14u, c.edi);  // 00028416 mov [esi+0x14], edi
    W32(c.esi + 0x18u, c.edi);  // 00028419 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 0002841C mov [esi+0x1C], edi
    c.esi = c.esi + 0x4u;  // 0002841F add esi, 0x04
    c.ecx = c.esi;  // 00028422 mov ecx, esi
    CallAt(c, 0x00028B00, 0x00028429);  // 00028424 call 0x00028B00
    c.eax = R32(c.esi + 0x4u);  // 00028429 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0002842C push eax
    CallAt(c, 0x000428D0, 0x00028432);  // 0002842D call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00028432 add esp, 0x04
    W32(c.esi + 0x4u, c.edi);  // 00028435 mov [esi+0x04], edi
    c.edi = Pop(c);  // 00028438 pop edi
    c.esi = Pop(c);  // 00028439 pop esi
    return Ret(c);  // 0002843A ret
loc_00460360:
    c.ecx = c.ecx + 0xCu;  // 00460360 add ecx, 0x0C
    goto loc_00028400;  // 00460363 jmp 0x00028400
}

// HashMap_Insert_PROLOGUE (00460400): (ecx map, out, value; ret 8) the value's key looked up in its bucket and a node inserted when absent (std_list_BuyNodeScrString_PROLOGUE, std_list_IncSize_PROLOGUE), the buckets grown (WordVector_Resize_PROLOGUE) past the load; out = {node, inserted}
void HashMap_Insert_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00460400 push ecx
    Push(c, c.ebx);  // 00460401 push ebx
    Push(c, c.ebp);  // 00460402 push ebp
    Push(c, c.esi);  // 00460403 push esi
    c.esi = c.ecx;  // 00460404 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 00460406 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 00460409 push edi
    c.edi = R32(c.esi + 0x24u);  // 0046040A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0046040D shr eax, 0x02
    if (c.edi > c.eax) goto loc_00460569;  // 00460412 jnbe 0x00460569
    c.edx = R32(c.esi + 0x14u);  // 00460418 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0046041D lea ecx, [esi+0x10]
    if (ua == 0) {  // 00460420 jnz 0x00460426
        c.eax = 0u;  // 00460422 xor eax, eax
        goto loc_0046042E;  // 00460424 jmp 0x0046042E
    }
    c.eax = R32(c.ecx + 0x8u);  // 00460426 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00460429 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0046042B sar eax, 0x02
loc_0046042E:
    c.eax = c.eax - 1u;  // 0046042E dec eax
    if (c.eax > c.edi) goto loc_0046045C;  // 00460431 jnbe 0x0046045C
    c.edx = R32(c.ecx + 0x4u);  // 00460433 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 00460438 jnz 0x0046043E
        c.eax = 0u;  // 0046043A xor eax, eax
        goto loc_00460446;  // 0046043C jmp 0x00460446
    }
    c.eax = R32(c.ecx + 0x8u);  // 0046043E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00460441 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00460443 sar eax, 0x02
loc_00460446:
    c.edx = R32(c.esi + 0x8u);  // 00460446 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 00460449 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0046044D mov [esi+0x20], eax
    Push(c, c.edx);  // 00460450 push edx
    c.eax = c.eax + 0x2u;  // 00460451 add eax, 0x02
    Push(c, c.eax);  // 00460454 push eax
    CallAt(c, 0x0045F250, 0x0046045A);  // 00460455 call 0x0045F250
    goto loc_0046046A;  // 0046045A jmp 0x0046046A
loc_0046045C:
    c.eax = R32(c.esi + 0x20u);  // 0046045C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0046046A;  // 00460461 jnb 0x0046046A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 00460463 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 00460467 mov [esi+0x20], ecx
loc_0046046A:
    c.eax = R32(c.esi + 0x20u);  // 0046046A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0046046D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 00460470 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 00460473 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 00460475 sub edx, eax
    c.edx = c.edx - 1u;  // 00460477 dec edx
    c.ebx = c.edx * 4;  // 00460478 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0046047F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 00460482 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 00460488 mov [esp+0x10], edx
    if (ua == ub) goto loc_00460566;  // 0046048C jz 0x00460566
loc_00460492:
    c.eax = R32(c.edi + 0x8u);  // 00460492 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 00460495 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00460498 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0046049D and eax, ebp
    if (c.eax == c.edx) {  // 004604A1 jnz 0x004604AA
        c.edi = R32(c.edi);  // 004604A3 mov edi, [edi]
        goto loc_0046054C;  // 004604A5 jmp 0x0046054C
    }
    c.ebp = R32(c.edi);  // 004604AA mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00460522;  // 004604AF jz 0x00460522
    c.ecx = R32(c.esi + 0x14u);  // 004604B1 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 004604B4 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 004604B8 mov eax, edx
    if (ua != ub) goto loc_004604DA;  // 004604BA jnz 0x004604DA
    c.esp = c.esp;  // 004604BC lea esp, [esp]
loc_004604C0:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 004604C2 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 004604C5 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 004604C8 mov [ecx], ebp
    if (ua == 0) goto loc_004604DA;  // 004604CA jz 0x004604DA
    c.ecx = R32(c.esi + 0x14u);  // 004604CC mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 004604CF dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 004604D0 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 004604D5 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_004604C0;  // 004604D8 jz 0x004604C0
loc_004604DA:
    c.ebx = R32(c.esi + 0x8u);  // 004604DA mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 004604DD lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 004604E2 jz 0x004604EF
        Push(c, 0x0u);  // 004604E4 push 0x00
        CallAt(c, 0x0045EAD0, 0x004604EB);  // 004604E6 call 0x0045EAD0
        c.edx = R32(c.esp + 0x10u);  // 004604EB mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 004604EF mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 004604F2 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 004604F4 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 004604F7 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 004604F9 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 004604FC mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 004604FE mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 00460501 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 00460504 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 00460507 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0046050A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0046050D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 00460510 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 00460513 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 00460516 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 00460519 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0046051C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 00460520 mov [ecx], eax
loc_00460522:
    c.eax = R32(c.esi + 0x24u);  // 00460522 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_00460545;  // 00460527 jnb 0x00460545
    c.esp = c.esp;  // 00460529 lea esp, [esp]
loc_00460530:
    c.ecx = R32(c.esi + 0x14u);  // 00460530 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 00460533 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 00460539 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_00460545;  // 0046053C jnz 0x00460545
    c.eax = c.eax - 1u;  // 0046053E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 00460541 mov [ecx], edi
    if (ua < ub) goto loc_00460530;  // 00460543 jb 0x00460530
loc_00460545:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00460566;  // 00460548 jz 0x00460566
    c.edi = c.ebp;  // 0046054A mov edi, ebp
loc_0046054C:
    c.eax = R32(c.esi + 0x14u);  // 0046054C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0046054F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 00460556 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0046055C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_00460492;  // 00460560 jnz 0x00460492
loc_00460566:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 00460566 inc [esi+0x24]
loc_00460569:
    c.ebp = R32(c.esp + 0x1Cu);  // 00460569 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0046056D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 00460570 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 00460573 mov edi, [esi+0x24]
    c.eax = c.edx;  // 00460576 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00460578 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0046057D and eax, ecx
    if (c.edi <= c.eax) {  // 00460581 jnbe 0x0046058C
        c.ecx = c.ecx >> 1u;  // 00460583 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 00460585 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 00460588 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0046058A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0046058C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0046058F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 00460596 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0046059A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0046059E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_004605B9;  // 004605A3 jz 0x004605B9
loc_004605A5:
    c.edi = R32(c.edi + 0x4u);  // 004605A5 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_00460629;  // 004605AB jbe 0x00460629
    c.eax = R32(c.esi + 0x14u);  // 004605AD mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 004605B0 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004605B3 add eax, ebx
    if (c.edi != c.ecx) goto loc_004605A5;  // 004605B7 jnz 0x004605A5
loc_004605B9:
    c.edx = R32(c.edi + 0x4u);  // 004605B9 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 004605BC push ebp
    Push(c, c.edx);  // 004605BD push edx
    c.ecx = c.esi + 0x4u;  // 004605BE lea ecx, [esi+0x04]
    Push(c, c.edi);  // 004605C1 push edi
    CallAt(c, 0x0045D3B0, 0x004605C7);  // 004605C2 call 0x0045D3B0
    Push(c, 0x1u);  // 004605C7 push 0x01
    c.ecx = c.esi + 0x4u;  // 004605C9 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 004605CC mov ebp, eax
    CallAt(c, 0x0045EAD0, 0x004605D3);  // 004605CE call 0x0045EAD0
    W32(c.edi + 0x4u, c.ebp);  // 004605D3 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 004605D6 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 004605D9 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 004605DB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 004605DE mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 004605E1 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 004605E4 add eax, ebx
    if (c.edi != c.edx) goto loc_00460617;  // 004605E8 jnz 0x00460617
    c.ebx = c.ebx;  // 004605EA lea ebx, [ebx]
loc_004605F0:
    c.eax = R32(c.esi + 0x14u);  // 004605F0 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 004605F3 add eax, ebx
    W32(c.eax, c.ecx);  // 004605F5 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 004605F7 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_00460617;  // 004605FD jz 0x00460617
    c.eax = c.eax - 1u;  // 004605FF dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 00460600 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 00460604 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0046060B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0046060E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00460611 add eax, ebx
    if (c.edi == c.edx) goto loc_004605F0;  // 00460615 jz 0x004605F0
loc_00460617:
    c.eax = R32(c.esp + 0x18u);  // 00460617 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0046061B pop edi
    c.esi = Pop(c);  // 0046061C pop esi
    c.ebp = Pop(c);  // 0046061D pop ebp
    W32(c.eax, c.ecx);  // 0046061E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00460620 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 00460624 pop ebx
    c.ecx = Pop(c);  // 00460625 pop ecx
    return Ret(c, 0x8);  // 00460626 ret 0x08
loc_00460629:
    if (R32(c.edi+0x08u) >= c.edx) goto loc_0046062F;  // 00460629 jnb 0x0046062F (reached only from 004605AB jbe 0x00460629 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 0046062B mov edi, [edi]
    goto loc_004605B9;  // 0046062D jmp 0x004605B9
loc_0046062F:
    c.eax = R32(c.esp + 0x18u);  // 0046062F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 00460633 mov [eax], edi
    c.edi = Pop(c);  // 00460635 pop edi
    c.esi = Pop(c);  // 00460636 pop esi
    c.ebp = Pop(c);  // 00460637 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 00460638 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0046063C pop ebx
    c.ecx = Pop(c);  // 0046063D pop ecx
    return Ret(c, 0x8);  // 0046063E ret 0x08
}

// HashMap_InsertSigned_PROLOGUE (00460650): (ecx map, out, value; ret 8) as HashMap_Insert_PROLOGUE with signed key compares: the node found or inserted, out = {node, inserted}
void HashMap_InsertSigned_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00460650 push ecx
    Push(c, c.ebx);  // 00460651 push ebx
    Push(c, c.ebp);  // 00460652 push ebp
    Push(c, c.esi);  // 00460653 push esi
    c.esi = c.ecx;  // 00460654 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 00460656 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 00460659 push edi
    c.edi = R32(c.esi + 0x24u);  // 0046065A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0046065D shr eax, 0x02
    if (c.edi > c.eax) goto loc_004607B9;  // 00460662 jnbe 0x004607B9
    c.edx = R32(c.esi + 0x14u);  // 00460668 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0046066D lea ecx, [esi+0x10]
    if (ua == 0) {  // 00460670 jnz 0x00460676
        c.eax = 0u;  // 00460672 xor eax, eax
        goto loc_0046067E;  // 00460674 jmp 0x0046067E
    }
    c.eax = R32(c.ecx + 0x8u);  // 00460676 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00460679 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0046067B sar eax, 0x02
loc_0046067E:
    c.eax = c.eax - 1u;  // 0046067E dec eax
    if (c.eax > c.edi) goto loc_004606AC;  // 00460681 jnbe 0x004606AC
    c.edx = R32(c.ecx + 0x4u);  // 00460683 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 00460688 jnz 0x0046068E
        c.eax = 0u;  // 0046068A xor eax, eax
        goto loc_00460696;  // 0046068C jmp 0x00460696
    }
    c.eax = R32(c.ecx + 0x8u);  // 0046068E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00460691 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00460693 sar eax, 0x02
loc_00460696:
    c.edx = R32(c.esi + 0x8u);  // 00460696 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 00460699 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0046069D mov [esi+0x20], eax
    Push(c, c.edx);  // 004606A0 push edx
    c.eax = c.eax + 0x2u;  // 004606A1 add eax, 0x02
    Push(c, c.eax);  // 004606A4 push eax
    CallAt(c, 0x0045F250, 0x004606AA);  // 004606A5 call 0x0045F250
    goto loc_004606BA;  // 004606AA jmp 0x004606BA
loc_004606AC:
    c.eax = R32(c.esi + 0x20u);  // 004606AC mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_004606BA;  // 004606B1 jnb 0x004606BA
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 004606B3 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 004606B7 mov [esi+0x20], ecx
loc_004606BA:
    c.eax = R32(c.esi + 0x20u);  // 004606BA mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 004606BD mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 004606C0 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 004606C3 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 004606C5 sub edx, eax
    c.edx = c.edx - 1u;  // 004606C7 dec edx
    c.ebx = c.edx * 4;  // 004606C8 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 004606CF mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 004606D2 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 004606D8 mov [esp+0x10], edx
    if (ua == ub) goto loc_004607B6;  // 004606DC jz 0x004607B6
loc_004606E2:
    c.eax = R32(c.edi + 0x8u);  // 004606E2 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 004606E5 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 004606E8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 004606ED and eax, ebp
    if (c.eax == c.edx) {  // 004606F1 jnz 0x004606FA
        c.edi = R32(c.edi);  // 004606F3 mov edi, [edi]
        goto loc_0046079C;  // 004606F5 jmp 0x0046079C
    }
    c.ebp = R32(c.edi);  // 004606FA mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00460772;  // 004606FF jz 0x00460772
    c.ecx = R32(c.esi + 0x14u);  // 00460701 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 00460704 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 00460708 mov eax, edx
    if (ua != ub) goto loc_0046072A;  // 0046070A jnz 0x0046072A
    c.esp = c.esp;  // 0046070C lea esp, [esp]
loc_00460710:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 00460712 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 00460715 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 00460718 mov [ecx], ebp
    if (ua == 0) goto loc_0046072A;  // 0046071A jz 0x0046072A
    c.ecx = R32(c.esi + 0x14u);  // 0046071C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0046071F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 00460720 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 00460725 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_00460710;  // 00460728 jz 0x00460710
loc_0046072A:
    c.ebx = R32(c.esi + 0x8u);  // 0046072A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0046072D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 00460732 jz 0x0046073F
        Push(c, 0x0u);  // 00460734 push 0x00
        CallAt(c, 0x0045EAD0, 0x0046073B);  // 00460736 call 0x0045EAD0
        c.edx = R32(c.esp + 0x10u);  // 0046073B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0046073F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 00460742 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 00460744 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 00460747 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 00460749 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0046074C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0046074E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 00460751 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 00460754 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 00460757 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0046075A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0046075D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 00460760 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 00460763 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 00460766 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 00460769 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0046076C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 00460770 mov [ecx], eax
loc_00460772:
    c.eax = R32(c.esi + 0x24u);  // 00460772 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_00460795;  // 00460777 jnb 0x00460795
    c.esp = c.esp;  // 00460779 lea esp, [esp]
loc_00460780:
    c.ecx = R32(c.esi + 0x14u);  // 00460780 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 00460783 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 00460789 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_00460795;  // 0046078C jnz 0x00460795
    c.eax = c.eax - 1u;  // 0046078E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 00460791 mov [ecx], edi
    if (ua < ub) goto loc_00460780;  // 00460793 jb 0x00460780
loc_00460795:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_004607B6;  // 00460798 jz 0x004607B6
    c.edi = c.ebp;  // 0046079A mov edi, ebp
loc_0046079C:
    c.eax = R32(c.esi + 0x14u);  // 0046079C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0046079F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 004607A6 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 004607AC lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_004606E2;  // 004607B0 jnz 0x004606E2
loc_004607B6:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 004607B6 inc [esi+0x24]
loc_004607B9:
    c.ebp = R32(c.esp + 0x1Cu);  // 004607B9 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 004607BD mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 004607C0 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 004607C3 mov edi, [esi+0x24]
    c.eax = c.edx;  // 004607C6 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 004607C8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 004607CD and eax, ecx
    if (c.edi <= c.eax) {  // 004607D1 jnbe 0x004607DC
        c.ecx = c.ecx >> 1u;  // 004607D3 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 004607D5 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 004607D8 sub edi, ecx
        c.eax = c.eax + c.edi;  // 004607DA add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 004607DC mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 004607DF lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 004607E6 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 004607EA mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 004607EE lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_00460809;  // 004607F3 jz 0x00460809
loc_004607F5:
    c.edi = R32(c.edi + 0x4u);  // 004607F5 mov edi, [edi+0x04]
    if (int32_t(R32(c.edi + 0x8u)) <= int32_t(c.edx)) goto loc_00460879;  // 004607FB jle 0x00460879
    c.eax = R32(c.esi + 0x14u);  // 004607FD mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00460800 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00460803 add eax, ebx
    if (c.edi != c.ecx) goto loc_004607F5;  // 00460807 jnz 0x004607F5
loc_00460809:
    c.edx = R32(c.edi + 0x4u);  // 00460809 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0046080C push ebp
    Push(c, c.edx);  // 0046080D push edx
    c.ecx = c.esi + 0x4u;  // 0046080E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 00460811 push edi
    CallAt(c, 0x0045D3B0, 0x00460817);  // 00460812 call 0x0045D3B0
    Push(c, 0x1u);  // 00460817 push 0x01
    c.ecx = c.esi + 0x4u;  // 00460819 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0046081C mov ebp, eax
    CallAt(c, 0x0045EAD0, 0x00460823);  // 0046081E call 0x0045EAD0
    W32(c.edi + 0x4u, c.ebp);  // 00460823 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 00460826 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 00460829 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0046082B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0046082E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 00460831 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 00460834 add eax, ebx
    if (c.edi != c.edx) goto loc_00460867;  // 00460838 jnz 0x00460867
    c.ebx = c.ebx;  // 0046083A lea ebx, [ebx]
loc_00460840:
    c.eax = R32(c.esi + 0x14u);  // 00460840 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 00460843 add eax, ebx
    W32(c.eax, c.ecx);  // 00460845 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 00460847 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_00460867;  // 0046084D jz 0x00460867
    c.eax = c.eax - 1u;  // 0046084F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 00460850 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 00460854 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0046085B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0046085E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00460861 add eax, ebx
    if (c.edi == c.edx) goto loc_00460840;  // 00460865 jz 0x00460840
loc_00460867:
    c.eax = R32(c.esp + 0x18u);  // 00460867 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0046086B pop edi
    c.esi = Pop(c);  // 0046086C pop esi
    c.ebp = Pop(c);  // 0046086D pop ebp
    W32(c.eax, c.ecx);  // 0046086E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00460870 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 00460874 pop ebx
    c.ecx = Pop(c);  // 00460875 pop ecx
    return Ret(c, 0x8);  // 00460876 ret 0x08
loc_00460879:
    if (int32_t(R32(c.edi+0x08u)) >= int32_t(c.edx)) goto loc_0046087F;  // 00460879 jnl 0x0046087F (reached only from 004607FB jle 0x00460879 after cmp [edi+0x08], edx)
    c.edi = R32(c.edi);  // 0046087B mov edi, [edi]
    goto loc_00460809;  // 0046087D jmp 0x00460809
loc_0046087F:
    c.eax = R32(c.esp + 0x18u);  // 0046087F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 00460883 mov [eax], edi
    c.edi = Pop(c);  // 00460885 pop edi
    c.esi = Pop(c);  // 00460886 pop esi
    c.ebp = Pop(c);  // 00460887 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 00460888 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0046088C pop ebx
    c.ecx = Pop(c);  // 0046088D pop ecx
    return Ret(c, 0x8);  // 0046088E ret 0x08
}

// BroLvl_prologue_LevelMaps_Ctor (00465920): the level object's maps constructed (HashMap_Ctor_PROLOGUE, _2, _3, _15, _16, _30) and its name strings made (ScriptString_FromRep)
void BroLvl_prologue_LevelMaps_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00465920 push 0xFFFFFFFF
    Push(c, 0x33EEC7u);  // 00465922 push 0x33EEC7
    c.eax = R32(c.fs_base);  // 00465927 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046592D push eax
    W32(c.fs_base, c.esp);  // 0046592E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00465935 sub esp, 0x08
    Push(c, c.esi);  // 00465938 push esi
    c.esi = c.ecx;  // 00465939 mov esi, ecx
    Push(c, c.edi);  // 0046593B push edi
    c.edi = 0u;  // 0046593C xor edi, edi
    W32(c.esi + 0x4u, c.edi);  // 0046593E mov [esi+0x04], edi
    W32(c.esi, 0x7F8AF8u);  // 00465941 mov dword ptr [esi], 0x7F8AF8
    W32(c.esp + 0xCu, c.esi);  // 00465947 mov [esp+0x0C], esi
    W32(c.esi + 0xCu, c.edi);  // 0046594B mov [esi+0x0C], edi
    W32(c.esi + 0x10u, c.edi);  // 0046594E mov [esi+0x10], edi
    W32(c.esi + 0x14u, c.edi);  // 00465951 mov [esi+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 00465954 mov [esp+0x18], edi
    W32(c.esi + 0x18u, c.edi);  // 00465958 mov [esi+0x18], edi
    W32(c.esi + 0x1Cu, c.edi);  // 0046595B mov [esi+0x1C], edi
    W32(c.esi + 0x20u, c.edi);  // 0046595E mov [esi+0x20], edi
    c.eax = c.esp + 0xBu;  // 00465961 lea eax, [esp+0x0B]
    Push(c, c.eax);  // 00465965 push eax
    c.edx = c.esp + 0xFu;  // 00465966 lea edx, [esp+0x0F]
    c.ecx = c.esi + 0x28u;  // 0046596A lea ecx, [esi+0x28]
    Push(c, c.edx);  // 0046596D push edx
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0046596E mov byte ptr [esp+0x20], 0x01
    W32(c.esi + 0x24u, c.edi);  // 00465973 mov [esi+0x24], edi
    CallAt(c, 0x0045F8B0, 0x0046597B);  // 00465976 call 0x0045F8B0
    W32(c.esi + 0x50u, c.edi);  // 0046597B mov [esi+0x50], edi
    W32(c.esi + 0x54u, c.edi);  // 0046597E mov [esi+0x54], edi
    W32(c.esi + 0x58u, c.edi);  // 00465981 mov [esi+0x58], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00465984 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x5Cu, uint8_t((c.eax & 0xFF)));  // 00465989 mov byte ptr [esi+0x5C], al
    c.ecx = R32(0x922EC0u);  // 0046598C mov ecx, [0x00922EC0]
    W32(c.esi + 0x60u, c.ecx);  // 00465992 mov [esi+0x60], ecx
    Push(c, c.edi);  // 00465995 push edi
    c.ecx = c.esi + 0x64u;  // 00465996 lea ecx, [esi+0x64]
    W8(c.esp + 0x1Cu, uint8_t(0x3u));  // 00465999 mov byte ptr [esp+0x1C], 0x03
    CallAt(c, 0x0011D5D0, 0x004659A3);  // 0046599E call 0x0011D5D0
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004659A3 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x68u, uint8_t((c.edx & 0xFF)));  // 004659A9 mov byte ptr [esi+0x68], dl
    W32(c.esi + 0x6Cu, c.edi);  // 004659AC mov [esi+0x6C], edi
    W32(c.esi + 0x70u, c.edi);  // 004659AF mov [esi+0x70], edi
    W32(c.esi + 0x74u, c.edi);  // 004659B2 mov [esi+0x74], edi
    W32(c.esi + 0x78u, c.edi);  // 004659B5 mov [esi+0x78], edi
    W32(c.esi + 0x7Cu, c.edi);  // 004659B8 mov [esi+0x7C], edi
    W32(c.esi + 0x80u, c.edi);  // 004659BB mov [esi+0x80], edi
    c.eax = R32(0x922EB4u);  // 004659C1 mov eax, [0x00922EB4]
    W32(c.esi + 0x84u, c.eax);  // 004659C6 mov [esi+0x84], eax
    c.ecx = R32(0x922EC0u);  // 004659CC mov ecx, [0x00922EC0]
    W32(c.esi + 0x88u, c.ecx);  // 004659D2 mov [esi+0x88], ecx
    W32(c.esi + 0x8Cu, c.edi);  // 004659D8 mov [esi+0x8C], edi
    W32(c.esi + 0x90u, c.edi);  // 004659DE mov [esi+0x90], edi
    W32(c.esi + 0x94u, c.edi);  // 004659E4 mov [esi+0x94], edi
    W32(c.esi + 0x98u, c.edi);  // 004659EA mov [esi+0x98], edi
    W32(c.esi + 0x9Cu, c.edi);  // 004659F0 mov [esi+0x9C], edi
    W32(c.esi + 0xA0u, c.edi);  // 004659F6 mov [esi+0xA0], edi
    c.edx = c.esp + 0xBu;  // 004659FC lea edx, [esp+0x0B]
    Push(c, c.edx);  // 00465A00 push edx
    c.eax = c.esp + 0xFu;  // 00465A01 lea eax, [esp+0x0F]
    c.ecx = c.esi + 0xA4u;  // 00465A05 lea ecx, [esi+0xA4]
    Push(c, c.eax);  // 00465A0B push eax
    W8(c.esp + 0x20u, uint8_t(0x8u));  // 00465A0C mov byte ptr [esp+0x20], 0x08
    CallAt(c, 0x0045F930, 0x00465A16);  // 00465A11 call 0x0045F930
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00465A16 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0xCCu, uint8_t((c.ecx & 0xFF)));  // 00465A1C mov byte ptr [esi+0xCC], cl
    W32(c.esi + 0xD0u, c.edi);  // 00465A22 mov [esi+0xD0], edi
    W32(c.esi + 0xD4u, c.edi);  // 00465A28 mov [esi+0xD4], edi
    W32(c.esi + 0xD8u, c.edi);  // 00465A2E mov [esi+0xD8], edi
    c.edx = R32(0x922EC0u);  // 00465A34 mov edx, [0x00922EC0]
    W32(c.esi + 0xDCu, c.edx);  // 00465A3A mov [esi+0xDC], edx
    c.eax = R32(0x922EC0u);  // 00465A40 mov eax, [0x00922EC0]
    W32(c.esi + 0xE0u, c.eax);  // 00465A45 mov [esi+0xE0], eax
    W32(c.esi + 0xE4u, c.edi);  // 00465A4B mov [esi+0xE4], edi
    W32(c.esi + 0xE8u, c.edi);  // 00465A51 mov [esi+0xE8], edi
    W32(c.esi + 0xECu, c.edi);  // 00465A57 mov [esi+0xEC], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00465A5D mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0xF0u, uint8_t((c.ecx & 0xFF)));  // 00465A63 mov byte ptr [esi+0xF0], cl
    c.edx = R32(0x922EC0u);  // 00465A69 mov edx, [0x00922EC0]
    W32(c.esi + 0xF4u, c.edx);  // 00465A6F mov [esi+0xF4], edx
    c.eax = R32(0x922EC0u);  // 00465A75 mov eax, [0x00922EC0]
    c.edx = c.esp + 0xBu;  // 00465A7A lea edx, [esp+0x0B]
    W32(c.esi + 0xF8u, c.eax);  // 00465A7E mov [esi+0xF8], eax
    Push(c, c.edx);  // 00465A84 push edx
    c.eax = c.esp + 0xFu;  // 00465A85 lea eax, [esp+0x0F]
    c.ecx = c.esi + 0xFCu;  // 00465A89 lea ecx, [esi+0xFC]
    Push(c, c.eax);  // 00465A8F push eax
    W8(c.esp + 0x20u, uint8_t(0xBu));  // 00465A90 mov byte ptr [esp+0x20], 0x0B
    CallAt(c, 0x0045F9B0, 0x00465A9A);  // 00465A95 call 0x0045F9B0
    c.edx = c.esp + 0xBu;  // 00465A9A lea edx, [esp+0x0B]
    Push(c, c.edx);  // 00465A9E push edx
    c.eax = c.esp + 0xFu;  // 00465A9F lea eax, [esp+0x0F]
    c.ecx = c.esi + 0x124u;  // 00465AA3 lea ecx, [esi+0x124]
    Push(c, c.eax);  // 00465AA9 push eax
    W8(c.esp + 0x20u, uint8_t(0xCu));  // 00465AAA mov byte ptr [esp+0x20], 0x0C
    CallAt(c, 0x00461C30, 0x00465AB4);  // 00465AAF call 0x00461C30
    LoadSS(c, 0, R32(0x922EACu));  // 00465AB4 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x14Cu, c.xmm[0].u[0]);  // 00465ABC movss [esi+0x14C], xmm0
    c.ecx = R32(0x922EB4u);  // 00465AC4 mov ecx, [0x00922EB4]
    W32(c.esi + 0x150u, c.ecx);  // 00465ACA mov [esi+0x150], ecx
    c.edx = R32(0x922EC0u);  // 00465AD0 mov edx, [0x00922EC0]
    W32(c.esi + 0x154u, c.edx);  // 00465AD6 mov [esi+0x154], edx
    c.eax = R32(0x922EC0u);  // 00465ADC mov eax, [0x00922EC0]
    W32(c.esi + 0x158u, c.eax);  // 00465AE1 mov [esi+0x158], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00465AE7 mov cl, byte ptr [0x00922ED0]
    c.edx = c.esp + 0xBu;  // 00465AED lea edx, [esp+0x0B]
    Push(c, c.edx);  // 00465AF1 push edx
    c.eax = c.esp + 0xFu;  // 00465AF2 lea eax, [esp+0x0F]
    W8(c.esi + 0x15Cu, uint8_t((c.ecx & 0xFF)));  // 00465AF6 mov byte ptr [esi+0x15C], cl
    c.ecx = c.esi + 0x160u;  // 00465AFC lea ecx, [esi+0x160]
    Push(c, c.eax);  // 00465B02 push eax
    W8(c.esp + 0x20u, uint8_t(0xDu));  // 00465B03 mov byte ptr [esp+0x20], 0x0D
    CallAt(c, 0x00465790, 0x00465B0D);  // 00465B08 call 0x00465790
    c.ecx = R32(0x922EC0u);  // 00465B0D mov ecx, [0x00922EC0]
    W32(c.esi + 0x188u, c.ecx);  // 00465B13 mov [esi+0x188], ecx
    W32(c.esi + 0x190u, c.edi);  // 00465B19 mov [esi+0x190], edi
    c.edx = R32(0x922EC0u);  // 00465B1F mov edx, [0x00922EC0]
    W32(c.esi + 0x194u, c.edx);  // 00465B25 mov [esi+0x194], edx
    c.eax = R32(0x922EC0u);  // 00465B2B mov eax, [0x00922EC0]
    c.edx = c.esp + 0xBu;  // 00465B30 lea edx, [esp+0x0B]
    W32(c.esi + 0x198u, c.eax);  // 00465B34 mov [esi+0x198], eax
    Push(c, c.edx);  // 00465B3A push edx
    c.eax = c.esp + 0xFu;  // 00465B3B lea eax, [esp+0x0F]
    c.ecx = c.esi + 0x19Cu;  // 00465B3F lea ecx, [esi+0x19C]
    Push(c, c.eax);  // 00465B45 push eax
    W8(c.esp + 0x20u, uint8_t(0xEu));  // 00465B46 mov byte ptr [esp+0x20], 0x0E
    CallAt(c, 0x00461CB0, 0x00465B50);  // 00465B4B call 0x00461CB0
    Push(c, c.edi);  // 00465B50 push edi
    c.ecx = c.esi + 0x1C4u;  // 00465B51 lea ecx, [esi+0x1C4]
    W8(c.esp + 0x1Cu, uint8_t(0xFu));  // 00465B57 mov byte ptr [esp+0x1C], 0x0F
    CallAt(c, 0x0011D5D0, 0x00465B61);  // 00465B5C call 0x0011D5D0
    Push(c, c.edi);  // 00465B61 push edi
    c.ecx = c.esi + 0x1C8u;  // 00465B62 lea ecx, [esi+0x1C8]
    W8(c.esp + 0x1Cu, uint8_t(0x10u));  // 00465B68 mov byte ptr [esp+0x1C], 0x10
    CallAt(c, 0x0011D5D0, 0x00465B72);  // 00465B6D call 0x0011D5D0
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00465B72 mov cl, byte ptr [0x00922ED0]
    c.edx = c.esp + 0xBu;  // 00465B78 lea edx, [esp+0x0B]
    W8(c.esi + 0x1CCu, uint8_t((c.ecx & 0xFF)));  // 00465B7C mov byte ptr [esi+0x1CC], cl
    Push(c, c.edx);  // 00465B82 push edx
    c.eax = c.esp + 0xFu;  // 00465B83 lea eax, [esp+0x0F]
    W32(c.esi + 0x1D0u, c.edi);  // 00465B87 mov [esi+0x1D0], edi
    Push(c, c.eax);  // 00465B8D push eax
    c.ecx = c.esi + 0x1D8u;  // 00465B8E lea ecx, [esi+0x1D8]
    W8(c.esp + 0x20u, uint8_t(0x11u));  // 00465B94 mov byte ptr [esp+0x20], 0x11
    W32(c.esi + 0x1D4u, c.edi);  // 00465B99 mov [esi+0x1D4], edi
    CallAt(c, 0x00461CB0, 0x00465BA4);  // 00465B9F call 0x00461CB0
    c.ecx = R32(0x922EC0u);  // 00465BA4 mov ecx, [0x00922EC0]
    W32(c.esi + 0x200u, c.ecx);  // 00465BAA mov [esi+0x200], ecx
    c.eax = c.esi;  // 00465BB0 mov eax, esi
    c.edi = Pop(c);  // 00465BB2 pop edi
    c.ecx = R32(c.esp + 0xCu);  // 00465BB3 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 00465BB7 pop esi
    W32(c.fs_base, c.ecx);  // 00465BB8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00465BBF add esp, 0x14
    return Ret(c);  // 00465BC2 ret
}

}  // namespace
}  // namespace decomp

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// LevelScript_prologue_AnimHandles_prologue_drones (0041ADB0): (key in ecx, out* in eax, value in edx) the prologue_drones anim handle table: by the hashed anim name a static handle word (0x8C5xxx) read into *out, or set from edx when out is 0; unknown names fall through to the default
static void LevelScript_prologue_AnimHandles_prologue_drones(X86Context& c) {
    if (c.ecx <= 0xEC2377F5u) {  // 0041ADB6 jnbe 0x0041AF0D
        if (c.ecx != 0xEC2377F5u) {  // 0041ADBC jz 0x0041AEF2
            if (c.ecx <= 0x7DE0D586u) {  // 0041ADC8 jnbe 0x0041AE85
                if (c.ecx != 0x7DE0D586u) {  // 0041ADCE jz 0x0041AE6A
                    if (c.ecx <= 0x37F34A02u) {  // 0041ADDA jnbe 0x0041AE43
                        if (c.ecx != 0x37F34A02u) {  // 0041ADDC jz 0x0041AE28
                            if (c.ecx != 0x38B194u) {  // 0041ADE4 jz 0x0041AE0D
                                if (c.ecx != 0x189124F2u) goto loc_0041AFDF;  // 0041ADEC jnz 0x0041AFDF
                                if (c.eax != 0) {  // 0041ADF4 jz 0x0041AE04
                                    c.ecx = R32(0x8C589Cu);  // 0041ADF6 mov ecx, [0x008C589C]
                                    W32(c.eax, c.ecx);  // 0041ADFC mov [eax], ecx
                                    c.eax = R32(0x8C589Cu);  // 0041ADFE mov eax, [0x008C589C]
                                    return Ret(c);  // 0041AE03 ret
                                }
                                W32(0x8C589Cu, c.edx);  // 0041AE04 mov [0x008C589C], edx
                                c.eax = c.edx;  // 0041AE0A mov eax, edx
                                return Ret(c);  // 0041AE0C ret
                            }
                            if (c.eax != 0) {  // 0041AE0F jz 0x0041AE1F
                                c.edx = R32(0x8C58B4u);  // 0041AE11 mov edx, [0x008C58B4]
                                W32(c.eax, c.edx);  // 0041AE17 mov [eax], edx
                                c.eax = R32(0x8C58B4u);  // 0041AE19 mov eax, [0x008C58B4]
                                return Ret(c);  // 0041AE1E ret
                            }
                            W32(0x8C58B4u, c.edx);  // 0041AE1F mov [0x008C58B4], edx
                            c.eax = c.edx;  // 0041AE25 mov eax, edx
                            return Ret(c);  // 0041AE27 ret
                        }
                        if (c.eax != 0) {  // 0041AE2A jz 0x0041AE3A
                            c.ecx = R32(0x8C5884u);  // 0041AE2C mov ecx, [0x008C5884]
                            W32(c.eax, c.ecx);  // 0041AE32 mov [eax], ecx
                            c.eax = R32(0x8C5884u);  // 0041AE34 mov eax, [0x008C5884]
                            return Ret(c);  // 0041AE39 ret
                        }
                        W32(0x8C5884u, c.edx);  // 0041AE3A mov [0x008C5884], edx
                        c.eax = c.edx;  // 0041AE40 mov eax, edx
                        return Ret(c);  // 0041AE42 ret
                    }
                    if (c.ecx != 0x3821817Du) goto loc_0041AFDF;  // 0041AE49 jnz 0x0041AFDF
                    if (c.eax != 0) {  // 0041AE51 jz 0x0041AE61
                        c.edx = R32(0x8C5890u);  // 0041AE53 mov edx, [0x008C5890]
                        W32(c.eax, c.edx);  // 0041AE59 mov [eax], edx
                        c.eax = R32(0x8C5890u);  // 0041AE5B mov eax, [0x008C5890]
                        return Ret(c);  // 0041AE60 ret
                    }
                    W32(0x8C5890u, c.edx);  // 0041AE61 mov [0x008C5890], edx
                    c.eax = c.edx;  // 0041AE67 mov eax, edx
                    return Ret(c);  // 0041AE69 ret
                }
                if (c.eax != 0) {  // 0041AE6C jz 0x0041AE7C
                    c.ecx = R32(0x8C58A8u);  // 0041AE6E mov ecx, [0x008C58A8]
                    W32(c.eax, c.ecx);  // 0041AE74 mov [eax], ecx
                    c.eax = R32(0x8C58A8u);  // 0041AE76 mov eax, [0x008C58A8]
                    return Ret(c);  // 0041AE7B ret
                }
                W32(0x8C58A8u, c.edx);  // 0041AE7C mov [0x008C58A8], edx
                c.eax = c.edx;  // 0041AE82 mov eax, edx
                return Ret(c);  // 0041AE84 ret
            }
            if (c.ecx != 0xA93D9EF3u) {  // 0041AE8B jz 0x0041AED7
                if (c.ecx != 0xB258C6F9u) {  // 0041AE93 jz 0x0041AEBC
                    if (c.ecx != 0xB57F62F1u) goto loc_0041AFDF;  // 0041AE9B jnz 0x0041AFDF
                    if (c.eax != 0) {  // 0041AEA3 jz 0x0041AEB3
                        c.edx = R32(0x8C5878u);  // 0041AEA5 mov edx, [0x008C5878]
                        W32(c.eax, c.edx);  // 0041AEAB mov [eax], edx
                        c.eax = R32(0x8C5878u);  // 0041AEAD mov eax, [0x008C5878]
                        return Ret(c);  // 0041AEB2 ret
                    }
                    W32(0x8C5878u, c.edx);  // 0041AEB3 mov [0x008C5878], edx
                    c.eax = c.edx;  // 0041AEB9 mov eax, edx
                    return Ret(c);  // 0041AEBB ret
                }
                if (c.eax != 0) {  // 0041AEBE jz 0x0041AECE
                    c.ecx = R32(0x8C586Cu);  // 0041AEC0 mov ecx, [0x008C586C]
                    W32(c.eax, c.ecx);  // 0041AEC6 mov [eax], ecx
                    c.eax = R32(0x8C586Cu);  // 0041AEC8 mov eax, [0x008C586C]
                    return Ret(c);  // 0041AECD ret
                }
                W32(0x8C586Cu, c.edx);  // 0041AECE mov [0x008C586C], edx
                c.eax = c.edx;  // 0041AED4 mov eax, edx
                return Ret(c);  // 0041AED6 ret
            }
            if (c.eax != 0) {  // 0041AED9 jz 0x0041AEE9
                c.edx = R32(0x8C5860u);  // 0041AEDB mov edx, [0x008C5860]
                W32(c.eax, c.edx);  // 0041AEE1 mov [eax], edx
                c.eax = R32(0x8C5860u);  // 0041AEE3 mov eax, [0x008C5860]
                return Ret(c);  // 0041AEE8 ret
            }
            W32(0x8C5860u, c.edx);  // 0041AEE9 mov [0x008C5860], edx
            c.eax = c.edx;  // 0041AEEF mov eax, edx
            return Ret(c);  // 0041AEF1 ret
        }
        if (c.eax != 0) {  // 0041AEF4 jz 0x0041AF04
            c.ecx = R32(0x8C583Cu);  // 0041AEF6 mov ecx, [0x008C583C]
            W32(c.eax, c.ecx);  // 0041AEFC mov [eax], ecx
            c.eax = R32(0x8C583Cu);  // 0041AEFE mov eax, [0x008C583C]
            return Ret(c);  // 0041AF03 ret
        }
        W32(0x8C583Cu, c.edx);  // 0041AF04 mov [0x008C583C], edx
        c.eax = c.edx;  // 0041AF0A mov eax, edx
        return Ret(c);  // 0041AF0C ret
    }
    if (c.ecx > 0xF2951618u) goto loc_0041AFD7;  // 0041AF13 jnbe 0x0041AFD7
    if (c.ecx == 0xF2951618u) goto loc_0041AFBC;  // 0041AF19 jz 0x0041AFBC
    c.ecx = c.ecx + 0x13DC8808u;  // 0041AF1F add ecx, 0x13DC8808
    if (c.ecx > 0x6u) goto loc_0041AFDF;  // 0041AF28 jnbe 0x0041AFDF
    switch (R32(c.ecx * 4 + 0x41B000u)) {  // 0041AF2E jmp [ecx*4+0x41B000]
    case 0x41AF50u: goto loc_0041AF50;
    case 0x41AF6Bu: goto loc_0041AF6B;
    case 0x41AF86u: goto loc_0041AF86;
    case 0x41AFA1u: goto loc_0041AFA1;
    case 0x41AFDFu: goto loc_0041AFDF;
    case 0x41AF35u: goto loc_0041AF35;
    default: return Jump(c, R32(c.ecx * 4 + 0x41B000u));
    }
loc_0041AF35:
    if (c.eax != 0) {  // 0041AF37 jz 0x0041AF47
        c.edx = R32(0x8C5800u);  // 0041AF39 mov edx, [0x008C5800]
        W32(c.eax, c.edx);  // 0041AF3F mov [eax], edx
        c.eax = R32(0x8C5800u);  // 0041AF41 mov eax, [0x008C5800]
        return Ret(c);  // 0041AF46 ret
    }
    W32(0x8C5800u, c.edx);  // 0041AF47 mov [0x008C5800], edx
    c.eax = c.edx;  // 0041AF4D mov eax, edx
    return Ret(c);  // 0041AF4F ret
loc_0041AF50:
    if (c.eax != 0) {  // 0041AF52 jz 0x0041AF62
        c.ecx = R32(0x8C580Cu);  // 0041AF54 mov ecx, [0x008C580C]
        W32(c.eax, c.ecx);  // 0041AF5A mov [eax], ecx
        c.eax = R32(0x8C580Cu);  // 0041AF5C mov eax, [0x008C580C]
        return Ret(c);  // 0041AF61 ret
    }
    W32(0x8C580Cu, c.edx);  // 0041AF62 mov [0x008C580C], edx
    c.eax = c.edx;  // 0041AF68 mov eax, edx
    return Ret(c);  // 0041AF6A ret
loc_0041AF6B:
    if (c.eax != 0) {  // 0041AF6D jz 0x0041AF7D
        c.edx = R32(0x8C5818u);  // 0041AF6F mov edx, [0x008C5818]
        W32(c.eax, c.edx);  // 0041AF75 mov [eax], edx
        c.eax = R32(0x8C5818u);  // 0041AF77 mov eax, [0x008C5818]
        return Ret(c);  // 0041AF7C ret
    }
    W32(0x8C5818u, c.edx);  // 0041AF7D mov [0x008C5818], edx
    c.eax = c.edx;  // 0041AF83 mov eax, edx
    return Ret(c);  // 0041AF85 ret
loc_0041AF86:
    if (c.eax != 0) {  // 0041AF88 jz 0x0041AF98
        c.ecx = R32(0x8C5824u);  // 0041AF8A mov ecx, [0x008C5824]
        W32(c.eax, c.ecx);  // 0041AF90 mov [eax], ecx
        c.eax = R32(0x8C5824u);  // 0041AF92 mov eax, [0x008C5824]
        return Ret(c);  // 0041AF97 ret
    }
    W32(0x8C5824u, c.edx);  // 0041AF98 mov [0x008C5824], edx
    c.eax = c.edx;  // 0041AF9E mov eax, edx
    return Ret(c);  // 0041AFA0 ret
loc_0041AFA1:
    if (c.eax != 0) {  // 0041AFA3 jz 0x0041AFB3
        c.edx = R32(0x8C5830u);  // 0041AFA5 mov edx, [0x008C5830]
        W32(c.eax, c.edx);  // 0041AFAB mov [eax], edx
        c.eax = R32(0x8C5830u);  // 0041AFAD mov eax, [0x008C5830]
        return Ret(c);  // 0041AFB2 ret
    }
    W32(0x8C5830u, c.edx);  // 0041AFB3 mov [0x008C5830], edx
    c.eax = c.edx;  // 0041AFB9 mov eax, edx
    return Ret(c);  // 0041AFBB ret
loc_0041AFBC:
    if (c.eax != 0) {  // 0041AFBE jz 0x0041AFCE
        c.ecx = R32(0x8C5854u);  // 0041AFC0 mov ecx, [0x008C5854]
        W32(c.eax, c.ecx);  // 0041AFC6 mov [eax], ecx
        c.eax = R32(0x8C5854u);  // 0041AFC8 mov eax, [0x008C5854]
        return Ret(c);  // 0041AFCD ret
    }
    W32(0x8C5854u, c.edx);  // 0041AFCE mov [0x008C5854], edx
    c.eax = c.edx;  // 0041AFD4 mov eax, edx
    return Ret(c);  // 0041AFD6 ret
loc_0041AFD7:
    if (c.ecx == 0xF295161Bu) goto loc_0041AFE2;  // 0041AFDD jz 0x0041AFE2
loc_0041AFDF:
    c.eax = 0u;  // 0041AFDF xor eax, eax
    return Ret(c);  // 0041AFE1 ret
loc_0041AFE2:
    if (c.eax != 0) {  // 0041AFE4 jz 0x0041AFF4
        c.edx = R32(0x8C5848u);  // 0041AFE6 mov edx, [0x008C5848]
        W32(c.eax, c.edx);  // 0041AFEC mov [eax], edx
        c.eax = R32(0x8C5848u);  // 0041AFEE mov eax, [0x008C5848]
        return Ret(c);  // 0041AFF3 ret
    }
    W32(0x8C5848u, c.edx);  // 0041AFF4 mov [0x008C5848], edx
    c.eax = c.edx;  // 0041AFFA mov eax, edx
    return Ret(c);  // 0041AFFC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0041ADB0) { decomp::exact::LevelScript_prologue_AnimHandles_prologue_drones(ctx); }
namespace decomp::exact {
// LevelScript_prologue_AnimHandles_prologue_wounded (0041B650): (key in ecx, out* in eax, value in edx) the prologue_wounded anim handle table: by the hashed anim name a static handle word read into *out, or set from edx when out is 0
static void LevelScript_prologue_AnimHandles_prologue_wounded(X86Context& c) {
    if (c.ecx <= 0x4D9C5D07u) {  // 0041B656 jnbe 0x0041B736
        if (c.ecx != 0x4D9C5D07u) {  // 0041B65C jz 0x0041B71B
            if (c.ecx <= 0x1EC5CEC4u) {  // 0041B668 jnbe 0x0041B6D1
                if (c.ecx != 0x1EC5CEC4u) {  // 0041B66A jz 0x0041B6B6
                    if (c.ecx != 0x38B194u) {  // 0041B672 jz 0x0041B69B
                        if (c.ecx != 0xD360D04u) goto loc_0041B7B1;  // 0041B67A jnz 0x0041B7B1
                        if (c.eax != 0) {  // 0041B682 jz 0x0041B692
                            c.ecx = R32(0x8C5ADCu);  // 0041B684 mov ecx, [0x008C5ADC]
                            W32(c.eax, c.ecx);  // 0041B68A mov [eax], ecx
                            c.eax = R32(0x8C5ADCu);  // 0041B68C mov eax, [0x008C5ADC]
                            return Ret(c);  // 0041B691 ret
                        }
                        W32(0x8C5ADCu, c.edx);  // 0041B692 mov [0x008C5ADC], edx
                        c.eax = c.edx;  // 0041B698 mov eax, edx
                        return Ret(c);  // 0041B69A ret
                    }
                    if (c.eax != 0) {  // 0041B69D jz 0x0041B6AD
                        c.edx = R32(0x8C5B3Cu);  // 0041B69F mov edx, [0x008C5B3C]
                        W32(c.eax, c.edx);  // 0041B6A5 mov [eax], edx
                        c.eax = R32(0x8C5B3Cu);  // 0041B6A7 mov eax, [0x008C5B3C]
                        return Ret(c);  // 0041B6AC ret
                    }
                    W32(0x8C5B3Cu, c.edx);  // 0041B6AD mov [0x008C5B3C], edx
                    c.eax = c.edx;  // 0041B6B3 mov eax, edx
                    return Ret(c);  // 0041B6B5 ret
                }
                if (c.eax != 0) {  // 0041B6B8 jz 0x0041B6C8
                    c.ecx = R32(0x8C5AC4u);  // 0041B6BA mov ecx, [0x008C5AC4]
                    W32(c.eax, c.ecx);  // 0041B6C0 mov [eax], ecx
                    c.eax = R32(0x8C5AC4u);  // 0041B6C2 mov eax, [0x008C5AC4]
                    return Ret(c);  // 0041B6C7 ret
                }
                W32(0x8C5AC4u, c.edx);  // 0041B6C8 mov [0x008C5AC4], edx
                c.eax = c.edx;  // 0041B6CE mov eax, edx
                return Ret(c);  // 0041B6D0 ret
            }
            if (c.ecx != 0x3D4DB5C1u) {  // 0041B6D7 jz 0x0041B700
                if (c.ecx != 0x4D9C5D04u) goto loc_0041B7B1;  // 0041B6DF jnz 0x0041B7B1
                if (c.eax != 0) {  // 0041B6E7 jz 0x0041B6F7
                    c.edx = R32(0x8C5B24u);  // 0041B6E9 mov edx, [0x008C5B24]
                    W32(c.eax, c.edx);  // 0041B6EF mov [eax], edx
                    c.eax = R32(0x8C5B24u);  // 0041B6F1 mov eax, [0x008C5B24]
                    return Ret(c);  // 0041B6F6 ret
                }
                W32(0x8C5B24u, c.edx);  // 0041B6F7 mov [0x008C5B24], edx
                c.eax = c.edx;  // 0041B6FD mov eax, edx
                return Ret(c);  // 0041B6FF ret
            }
            if (c.eax != 0) {  // 0041B702 jz 0x0041B712
                c.ecx = R32(0x8C5AF4u);  // 0041B704 mov ecx, [0x008C5AF4]
                W32(c.eax, c.ecx);  // 0041B70A mov [eax], ecx
                c.eax = R32(0x8C5AF4u);  // 0041B70C mov eax, [0x008C5AF4]
                return Ret(c);  // 0041B711 ret
            }
            W32(0x8C5AF4u, c.edx);  // 0041B712 mov [0x008C5AF4], edx
            c.eax = c.edx;  // 0041B718 mov eax, edx
            return Ret(c);  // 0041B71A ret
        }
        if (c.eax != 0) {  // 0041B71D jz 0x0041B72D
            c.edx = R32(0x8C5B30u);  // 0041B71F mov edx, [0x008C5B30]
            W32(c.eax, c.edx);  // 0041B725 mov [eax], edx
            c.eax = R32(0x8C5B30u);  // 0041B727 mov eax, [0x008C5B30]
            return Ret(c);  // 0041B72C ret
        }
        W32(0x8C5B30u, c.edx);  // 0041B72D mov [0x008C5B30], edx
        c.eax = c.edx;  // 0041B733 mov eax, edx
        return Ret(c);  // 0041B735 ret
    }
    if (c.ecx <= 0xA251A038u) {  // 0041B73C jnbe 0x0041B7A1
        if (c.ecx != 0xA251A038u) {  // 0041B73E jz 0x0041B786
            if (c.ecx != 0x563B2CE0u) {  // 0041B746 jz 0x0041B76B
                if (c.ecx != 0xA251A020u) goto loc_0041B7B1;  // 0041B74E jnz 0x0041B7B1
                if (c.eax != 0) {  // 0041B752 jz 0x0041B762
                    c.ecx = R32(0x8C5B00u);  // 0041B754 mov ecx, [0x008C5B00]
                    W32(c.eax, c.ecx);  // 0041B75A mov [eax], ecx
                    c.eax = R32(0x8C5B00u);  // 0041B75C mov eax, [0x008C5B00]
                    return Ret(c);  // 0041B761 ret
                }
                W32(0x8C5B00u, c.edx);  // 0041B762 mov [0x008C5B00], edx
                c.eax = c.edx;  // 0041B768 mov eax, edx
                return Ret(c);  // 0041B76A ret
            }
            if (c.eax != 0) {  // 0041B76D jz 0x0041B77D
                c.edx = R32(0x8C5B0Cu);  // 0041B76F mov edx, [0x008C5B0C]
                W32(c.eax, c.edx);  // 0041B775 mov [eax], edx
                c.eax = R32(0x8C5B0Cu);  // 0041B777 mov eax, [0x008C5B0C]
                return Ret(c);  // 0041B77C ret
            }
            W32(0x8C5B0Cu, c.edx);  // 0041B77D mov [0x008C5B0C], edx
            c.eax = c.edx;  // 0041B783 mov eax, edx
            return Ret(c);  // 0041B785 ret
        }
        if (c.eax != 0) {  // 0041B788 jz 0x0041B798
            c.ecx = R32(0x8C5AE8u);  // 0041B78A mov ecx, [0x008C5AE8]
            W32(c.eax, c.ecx);  // 0041B790 mov [eax], ecx
            c.eax = R32(0x8C5AE8u);  // 0041B792 mov eax, [0x008C5AE8]
            return Ret(c);  // 0041B797 ret
        }
        W32(0x8C5AE8u, c.edx);  // 0041B798 mov [0x008C5AE8], edx
        c.eax = c.edx;  // 0041B79E mov eax, edx
        return Ret(c);  // 0041B7A0 ret
    }
    if (c.ecx == 0xB30011DBu) goto loc_0041B7CF;  // 0041B7A7 jz 0x0041B7CF
    if (c.ecx == 0xD7814950u) goto loc_0041B7B4;  // 0041B7AF jz 0x0041B7B4
loc_0041B7B1:
    c.eax = 0u;  // 0041B7B1 xor eax, eax
    return Ret(c);  // 0041B7B3 ret
loc_0041B7B4:
    if (c.eax != 0) {  // 0041B7B6 jz 0x0041B7C6
        c.edx = R32(0x8C5B18u);  // 0041B7B8 mov edx, [0x008C5B18]
        W32(c.eax, c.edx);  // 0041B7BE mov [eax], edx
        c.eax = R32(0x8C5B18u);  // 0041B7C0 mov eax, [0x008C5B18]
        return Ret(c);  // 0041B7C5 ret
    }
    W32(0x8C5B18u, c.edx);  // 0041B7C6 mov [0x008C5B18], edx
    c.eax = c.edx;  // 0041B7CC mov eax, edx
    return Ret(c);  // 0041B7CE ret
loc_0041B7CF:
    if (c.eax != 0) {  // 0041B7D1 jz 0x0041B7E1
        c.ecx = R32(0x8C5AD0u);  // 0041B7D3 mov ecx, [0x008C5AD0]
        W32(c.eax, c.ecx);  // 0041B7D9 mov [eax], ecx
        c.eax = R32(0x8C5AD0u);  // 0041B7DB mov eax, [0x008C5AD0]
        return Ret(c);  // 0041B7E0 ret
    }
    W32(0x8C5AD0u, c.edx);  // 0041B7E1 mov [0x008C5AD0], edx
    c.eax = c.edx;  // 0041B7E7 mov eax, edx
    return Ret(c);  // 0041B7E9 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0041B650) { decomp::exact::LevelScript_prologue_AnimHandles_prologue_wounded(ctx); }
DECOMP_FUNC(0041BA00) { decomp::BroLvl_prologue_AnimCallByNames(ctx); }
DECOMP_FUNC(0041EAC0) { decomp::BroLvl_prologue_UpdatePitchField(ctx); }
DECOMP_FUNC(004217B0) { decomp::BroLvl_prologue_CallE30Setters(ctx); }
DECOMP_FUNC(00422250) { decomp::BroLvl_prologue_KellyAllClearLines(ctx); }
DECOMP_FUNC(00422490) { decomp::BroLvl_prologue_AllenCallLines(ctx); }
DECOMP_FUNC(00425510) { decomp::BroLvl_prologue_LaunchTowards(ctx); }
DECOMP_FUNC(004273D0) { decomp::BroLvl_prologue_Event3BloomfieldHoldUp(ctx); }
DECOMP_FUNC(00429C20) { decomp::BroLvl_prologue_SpawnEvent1AI(ctx); }
DECOMP_FUNC(0042C19D) { decomp::BroLvl_prologue_CeilingDust_DeleteLoop(ctx); }
DECOMP_FUNC(0042C220) { decomp::BroLvl_prologue_AllSquadBelowHeight(ctx); }
DECOMP_FUNC(0042C2D0) { decomp::BroLvl_prologue_StartFxThreads(ctx); }
DECOMP_FUNC(0042C6D0) { decomp::BroLvl_prologue_Event3MgRoute(ctx); }
DECOMP_FUNC(0042D1A0) { decomp::BroLvl_prologue_Event3MgHideTrigger(ctx); }
DECOMP_FUNC(0042EC30) { decomp::DynArray_Shuffle12Pair(ctx); }
DECOMP_FUNC(00430170) { decomp::BroLvl_prologue_ApplyFieldToEntities(ctx); }
DECOMP_FUNC(004309B0) { decomp::BroLvl_prologue_StartThreadsOnArgs(ctx); }
DECOMP_FUNC(00431230) { decomp::BroLvl_prologue_CheckAxisAgainstPlayer(ctx); }
DECOMP_FUNC(00431600) { decomp::BroLvl_prologue_TriggerByTargetname(ctx); }
DECOMP_FUNC(00431720) { decomp::DynArray_Shuffle12_PROLOGUE(ctx); }
DECOMP_FUNC(00432010) { decomp::BroLvl_prologue_NearestAllyLine(ctx); }
DECOMP_FUNC(00432960) { decomp::BroLvl_prologue_Event1JeepAndAA_PanzerIV(ctx); }
DECOMP_FUNC(00432DA0) { decomp::BroLvl_prologue_StartEvent1Drones(ctx); }
DECOMP_FUNC(0043D3A0) { decomp::BroLvl_prologue_RemoveFromKeyArrays(ctx); }
DECOMP_FUNC(0043D730) { decomp::BroLvl_prologue_SwapLodModel(ctx); }
DECOMP_FUNC(0043FBD0) { decomp::BroLvl_prologue_AddToKeyArray(ctx); }
DECOMP_FUNC(00446530) { decomp::BroLvl_prologue_Event3Mortars(ctx); }
DECOMP_FUNC(00448880) { decomp::BroLvl_prologue_DistantFlakFx(ctx); }
DECOMP_FUNC(0044CFB0) { decomp::BroLvl_prologue_TruckDrones(ctx); }
DECOMP_FUNC(0044D100) { decomp::BroLvl_prologue_TruckDrones_Model(ctx); }
DECOMP_FUNC(0044D145) { decomp::BroLvl_prologue_TruckDrones_Loop(ctx); }
DECOMP_FUNC(0044EDF0) { decomp::BroLvl_prologue_InitDialogueBloomfield(ctx); }
DECOMP_FUNC(0044F1E0) { decomp::BroLvl_prologue_InitDialogueKelly(ctx); }
DECOMP_FUNC(0044F690) { decomp::BroLvl_prologue_SetupDrones(ctx); }
DECOMP_FUNC(0044FA80) { decomp::BroLvl_prologue_ReserveDroneArrays(ctx); }
DECOMP_FUNC(0044FC20) { decomp::BroLvl_prologue_RegisterFourKeys(ctx); }
DECOMP_FUNC(00457FD0) { decomp::BroLvl_prologue_StartCheckpointThread(ctx); }
DECOMP_FUNC(004588D0) { decomp::LevelScript_prologue_ModuleEntry(ctx); }
DECOMP_FUNC(0045A34D) { decomp::BroLvl_prologue_FillPairs8_Loop(ctx); }
DECOMP_FUNC(0045BD50) { decomp::WaitTilOutputInst2_i_ent_PROLOGUE_VFunc1(ctx); }
DECOMP_FUNC(0045C2E0) { decomp::DynArray_ReserveString_PROLOGUE(ctx); }
DECOMP_FUNC(0045C38D) { decomp::DynArray_ReserveString_PROLOGUE_Copy(ctx); }
DECOMP_FUNC(0045C4A0) { decomp::DynArray_ReserveIntNeg1_PROLOGUE(ctx); }
DECOMP_FUNC(0045C620) { decomp::DynArray_ResizeInt_PROLOGUE(ctx); }
DECOMP_FUNC(0045CAD0) { decomp::DynArray_Resize4_PROLOGUE(ctx); }
DECOMP_FUNC(0045CDE0) { decomp::DynArray_Reserve12_PROLOGUE(ctx); }
DECOMP_FUNC(0045D428) { decomp::AllocAndConstruct_Catch(ctx); }
DECOMP_FUNC(0045D480) { decomp::DynArray_ReserveInt0_PROLOGUE(ctx); }
DECOMP_FUNC(0045D5F0) { decomp::DynArray_Assign1C(ctx); }
DECOMP_FUNC(0045D710) { decomp::anim_wad_Anim_Ctor_PROLOGUE(ctx); }
DECOMP_FUNC(0045E450) { decomp::HashMap_LowerBound_PROLOGUE(ctx); }
DECOMP_FUNC(0045E48D) { decomp::HashMap_LowerBound_PROLOGUE_Loop(ctx); }
DECOMP_FUNC(0045E6D0) { decomp::HashMap_Find_PROLOGUE(ctx); }
DECOMP_FUNC(0045E70D) { decomp::HashMap_Find_PROLOGUE_Loop(ctx); }
DECOMP_FUNC(0045EAAE) { decomp::std_list_BuyNodeKeyArray_Catch(ctx); }
DECOMP_FUNC(0045ECC0) { decomp::std_vector_InsertN4_PROLOGUE(ctx); }
DECOMP_FUNC(0045EE31) { decomp::std_vector_InsertN4_Catch(ctx); }
DECOMP_FUNC(0045EE3D) { decomp::std_vector_InsertN4_PROLOGUE_InPlace(ctx); }
DECOMP_FUNC(0045F329) { decomp::std_vector_ConstructN4_Catch(ctx); }
DECOMP_FUNC(0045F3E0) { decomp::std_list_InsertRange_PROLOGUE(ctx); }
DECOMP_FUNC(0045F400) { decomp::std_list_InsertRange_PROLOGUE_First(ctx); }
DECOMP_FUNC(0045F403) { decomp::std_list_InsertRange_PROLOGUE_Loop(ctx); }
DECOMP_FUNC(0045F445) { decomp::std_list_InsertRange_Catch(ctx); }
DECOMP_FUNC(0045F650) { decomp::HashMap_CopyFrom_PROLOGUE(ctx); }
DECOMP_FUNC(0045F71C) { decomp::HashMap_CopyFrom_Catch(ctx); }
DECOMP_FUNC(00460360) { decomp::std_list_ClearFree(ctx); }
DECOMP_FUNC(00460400) { decomp::HashMap_Insert_PROLOGUE(ctx); }
DECOMP_FUNC(00460650) { decomp::HashMap_InsertSigned_PROLOGUE(ctx); }
DECOMP_FUNC(00465920) { decomp::BroLvl_prologue_LevelMaps_Ctor(ctx); }
