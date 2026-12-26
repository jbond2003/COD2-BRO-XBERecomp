// script / GELA mission section, agent 1 round 83: gela level script functions (one per code shape; the functions of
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

// BroLvl_gela_TankTurretFire_WaitTill_5C1EC0 (005C1EC0): the texts panzer_turret_fire, mf_20_mortar_w, tank_generic; calls Scr_GetVectorImport, ScrVec_Call22B20, Scr_WaitTill, ScrHandle_GetString2C28, ScriptString_Release, Scr_HashScriptString, ScrField_vehicletype, ScriptString_FromText, Scr_Wait, ScriptString_FromRep, ScrField_he5d3774f_IsDefined, ScrField_he5d3774f, ScriptString_Assign, ScriptString_SetText, ScrField_script_exploder_IsDefined, ScrField_script_exploder, BroScr_Exploder, ScrHandle_GetString2B48; the script interface's 0x922188, 0x9228D0, 0x922230, 0x922B20, 0x92222C, 0x9228CC, 0x9221DC, 0x922268, 0x9221C4, 0x9221E0, 0x922428, 0x9228D4, 0x922BA0, 0x922290, 0x922898; an SEH frame
void BroLvl_gela_TankTurretFire_WaitTill_5C1EC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005C1EC0 push 0xFFFFFFFF
    Push(c, 0x34F443u);  // 005C1EC2 push 0x34F443
    c.eax = R32(c.fs_base);  // 005C1EC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C1ECD push eax
    W32(c.fs_base, c.esp);  // 005C1ECE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 005C1ED5 sub esp, 0x54
    Push(c, c.ebx);  // 005C1ED8 push ebx
    Push(c, c.ebp);  // 005C1ED9 push ebp
    Push(c, c.esi);  // 005C1EDA push esi
    c.esi = R32(c.esp + 0x70u);  // 005C1EDB mov esi, [esp+0x70]
    Push(c, c.edi);  // 005C1EDF push edi
    Push(c, 0x24F76131u);  // 005C1EE0 push 0x24F76131
    Push(c, c.esi);  // 005C1EE5 push esi
    CallAt(c, R32(0x922188u), 0x005C1EEC);  // 005C1EE6 call [0x00922188]
    Push(c, 0x6730AE8u);  // 005C1EEC push 0x6730AE8
    Push(c, c.esi);  // 005C1EF1 push esi
    CallAt(c, R32(0x922188u), 0x005C1EF8);  // 005C1EF2 call [0x00922188]
    Push(c, c.esi);  // 005C1EF8 push esi
    CallAt(c, R32(0x9228D0u), 0x005C1EFF);  // 005C1EF9 call [0x009228D0]
    c.ebp = R32(c.esp + 0x98u);  // 005C1EFF mov ebp, [esp+0x98]
    c.xmm[0] = X86Xmm{};  // 005C1F06 xorps xmm0, xmm0
    c.edi = R32(c.esp + 0x8Cu);  // 005C1F09 mov edi, [esp+0x8C]
    c.esp = c.esp + 0x14u;  // 005C1F10 add esp, 0x14
    W32(c.esp + 0x74u, c.ebp);  // 005C1F13 mov [esp+0x74], ebp
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 005C1F17 movss xmm1, dword ptr [esp+0x74]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(0x922EACu)));  // 005C1F24 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005C1F28 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005C1F2E movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005C1F34 movss [esp+0x30], xmm0
    if (!EvenParity(ua & ub)) goto loc_005C21D4;  // 005C1F3A jnp 0x005C21D4
    LoadSS(c, 2, R32(0x83EB20u));  // 005C1F40 movss xmm2, dword ptr [0x0083EB20]
    W32(c.esp + 0x74u, c.ebp);  // 005C1F48 mov [esp+0x74], ebp
    if (c.xmm[2].f[0] > F(c.esp + 0x74u)) {  // 005C1F51 jbe 0x005C1F5A
        c.eax = 0x1u;  // 005C1F53 mov eax, 0x01
        goto loc_005C1F5C;  // 005C1F58 jmp 0x005C1F5C
    }
    c.eax = 0u;  // 005C1F5A xor eax, eax
loc_005C1F5C:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 005C1F5C cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 005C1F63 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005C1F67 jnp 0x005C207C
        x87_push(c, double(F(0x83EB20u)));  // 005C1F6D fld [0x0083EB20]
        { uint32_t ea = (uint32_t)(c.esp + 0x84u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C1F73 fsub [esp+0x84]
        FstpF(c, c.esp + 0x84u);  // 005C1F7A fstp [esp+0x84]
        c.ebp = R32(c.esp + 0x84u);  // 005C1F81 mov ebp, [esp+0x84]
        W32(c.esp + 0x74u, c.ebp);  // 005C1F88 mov [esp+0x74], ebp
        LoadSS(c, 0, R32(c.esp + 0x74u));  // 005C1F8C movss xmm0, dword ptr [esp+0x74]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EF08u));  // 005C1F92 mulss xmm0, [0x0083EF08]
        W32(c.esp + 0x74u, c.ebp);  // 005C1F9A mov [esp+0x74], ebp
        x87_push(c, double(F(c.esp + 0x74u)));  // 005C1F9E fld [esp+0x74]
        { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 005C1FA2 fadd st0, st0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005C1FA4 movss [esp+0x10], xmm0
        FstpF(c, c.esp + 0x74u);  // 005C1FAA fstp [esp+0x74]
        c.eax = R32(c.esp + 0x74u);  // 005C1FAE mov eax, [esp+0x74]
        Push(c, c.eax);  // 005C1FB2 push eax
        CallAt(c, R32(0x922230u), 0x005C1FB9);  // 005C1FB3 call [0x00922230]
        c.ebx = R32(c.esp + 0x14u);  // 005C1FB9 mov ebx, [esp+0x14]
        { uint32_t ea = (uint32_t)(c.esp + 0x88u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C1FBD fsubr [esp+0x88]
        W32(c.esp + 0x78u, c.ebx);  // 005C1FC4 mov [esp+0x78], ebx
        LoadSS(c, 0, R32(c.esp + 0x78u));  // 005C1FC8 movss xmm0, dword ptr [esp+0x78]
        { uint32_t ea = (uint32_t)(0x83F090u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C1FCE fmul [0x0083F090]
        W32(c.esp + 0x78u, c.ebp);  // 005C1FD4 mov [esp+0x78], ebp
        FstpF(c, c.esp + 0x18u);  // 005C1FD8 fstp [esp+0x18]
        x87_push(c, double(F(c.esp + 0x78u)));  // 005C1FDC fld [esp+0x78]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 005C1FE0 addss xmm0, [esp+0x18]
        { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 005C1FE6 fadd st0, st0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005C1FE8 movss [esp+0x18], xmm0
        FstpF(c, c.esp + 0x78u);  // 005C1FEE fstp [esp+0x78]
        c.ecx = R32(c.esp + 0x78u);  // 005C1FF2 mov ecx, [esp+0x78]
        Push(c, c.ecx);  // 005C1FF6 push ecx
        CallAt(c, R32(0x922230u), 0x005C1FFD);  // 005C1FF7 call [0x00922230]
        { uint32_t ea = (uint32_t)(c.esp + 0x8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C1FFD fsubr [esp+0x8C]
        W32(c.esp + 0x8Cu, c.ebx);  // 005C2004 mov [esp+0x8C], ebx
        LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 005C200B movss xmm0, dword ptr [esp+0x8C]
        { uint32_t ea = (uint32_t)(0x83F090u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C2014 fmul [0x0083F090]
        c.edx = c.esp + 0x3Cu;  // 005C201A lea edx, [esp+0x3C]
        Push(c, c.edi);  // 005C201E push edi
        FstpF(c, c.esp + 0x80u);  // 005C201F fstp [esp+0x80]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x80u));  // 005C2026 addss xmm0, [esp+0x80]
        Push(c, c.edx);  // 005C202F push edx
        W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 005C2030 movss [esp+0x94], xmm0
        CallAt(c, R32(0x922B20u), 0x005C203F);  // 005C2039 call [0x00922B20]
        c.ecx = R32(c.eax);  // 005C203F mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 005C2041 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 005C2044 mov eax, [eax+0x08]
        LoadSS(c, 0, R32(c.esp + 0x24u));  // 005C2047 movss xmm0, dword ptr [esp+0x24]
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005C204D movss [esp+0x44], xmm0
        LoadSS(c, 0, R32(c.esp + 0x94u));  // 005C2053 movss xmm0, dword ptr [esp+0x94]
        W32(c.esp + 0x58u, c.eax);  // 005C205C mov [esp+0x58], eax
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005C2060 movss [esp+0x48], xmm0
        LoadSS(c, 0, R32(c.esp + 0x58u));  // 005C2066 movss xmm0, dword ptr [esp+0x58]
        c.esp = c.esp + 0x10u;  // 005C206C add esp, 0x10
        W32(c.esp + 0x40u, c.ecx);  // 005C206F mov [esp+0x40], ecx
        W32(c.esp + 0x44u, c.edx);  // 005C2073 mov [esp+0x44], edx
        goto loc_005C21B6;  // 005C2077 jmp 0x005C21B6
    }
    W32(c.esp + 0x74u, c.ebp);  // 005C207C mov [esp+0x74], ebp
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 005C2080 movss xmm1, dword ptr [esp+0x74]
    if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 005C2089 jbe 0x005C2092
        c.eax = 0x1u;  // 005C208B mov eax, 0x01
        goto loc_005C2094;  // 005C2090 jmp 0x005C2094
    }
    c.eax = 0u;  // 005C2092 xor eax, eax
loc_005C2094:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 005C2094 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 005C209B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005C21D4;  // 005C209F jnp 0x005C21D4
    LoadSS(c, 0, R32(0x83EBA8u));  // 005C20A5 movss xmm0, dword ptr [0x0083EBA8]
    LoadSS(c, 1, R32(c.esp + 0x84u));  // 005C20AD movss xmm1, dword ptr [esp+0x84]
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_005C21D4;  // 005C20B9 jb 0x005C21D4
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 005C20BF subss xmm0, xmm1
    Push(c, 0x43AF0000u);  // 005C20C3 push 0x43AF0000
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 005C20C8 movss [esp+0x88], xmm0
    CallAt(c, R32(0x922230u), 0x005C20D7);  // 005C20D1 call [0x00922230]
    c.ebp = R32(c.esp + 0x88u);  // 005C20D7 mov ebp, [esp+0x88]
    { uint32_t ea = (uint32_t)(0x83EBF0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C20DE fadd [0x0083EBF0]
    W32(c.esp + 0x88u, c.ebp);  // 005C20E4 mov [esp+0x88], ebp
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 005C20EB movss xmm0, dword ptr [esp+0x88]
    FstpF(c, c.esp + 0x78u);  // 005C20F4 fstp [esp+0x78]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x78u));  // 005C20F8 mulss xmm0, [esp+0x78]
    Push(c, 0x0u);  // 005C20FE push 0x00
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 005C2100 movss [esp+0x8C], xmm0
    CallAt(c, R32(0x92222Cu), 0x005C210F);  // 005C2109 call [0x0092222C]
    c.xmm[0] = X86Xmm{};  // 005C210F xorps xmm0, xmm0
    c.ecx = c.esp + 0x48u;  // 005C2112 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005C2116 push ecx
    c.edx = c.esp + 0x40u;  // 005C2117 lea edx, [esp+0x40]
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 005C211B cvtsi2ss xmm1, eax
    Push(c, c.edx);  // 005C211F push edx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005C2120 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 005C2126 movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005C212C movss [esp+0x58], xmm0
    CallAt(c, 0x0011A660, 0x005C2137);  // 005C2132 call 0x0011A660
    LoadSS(c, 0, R32(c.esp + 0x94u));  // 005C2137 movss xmm0, dword ptr [esp+0x94]
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 005C2140 movss xmm1, dword ptr [esp+0x4C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005C2146 mulss xmm1, xmm0
    W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 005C214A movss [esp+0x94], xmm1
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 005C2153 movss xmm1, dword ptr [esp+0x48]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005C2159 mulss xmm1, xmm0
    W32(c.esp + 0x84u, c.xmm[1].u[0]);  // 005C215D movss [esp+0x84], xmm1
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 005C2166 movss xmm1, dword ptr [esp+0x44]
    c.esp = c.esp + 0x10u;  // 005C216C add esp, 0x10
    c.eax = c.esp + 0x4Cu;  // 005C216F lea eax, [esp+0x4C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005C2173 mulss xmm1, xmm0
    Push(c, c.eax);  // 005C2177 push eax
    c.ecx = c.esp + 0x7Cu;  // 005C2178 lea ecx, [esp+0x7C]
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 005C217C movss [esp+0x44], xmm1
    CallAt(c, 0x00119DA0, 0x005C2187);  // 005C2182 call 0x00119DA0
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 005C2187 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 005C218C movss xmm2, dword ptr [eax]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 005C2190 movss xmm0, dword ptr [eax+0x08]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x74u));  // 005C2195 addss xmm1, [esp+0x74]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x40u));  // 005C219B addss xmm2, [esp+0x40]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x84u));  // 005C21A1 addss xmm0, [esp+0x84]
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 005C21AA movss [esp+0x34], xmm2
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 005C21B0 movss [esp+0x38], xmm1
loc_005C21B6:
    c.ecx = R32(c.esp + 0x34u);  // 005C21B6 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 005C21BA mov edx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005C21BE movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 005C21C4 mov eax, [esp+0x3C]
    W32(c.esp + 0x28u, c.ecx);  // 005C21C8 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 005C21CC mov [esp+0x2C], edx
    W32(c.esp + 0x30u, c.eax);  // 005C21D0 mov [esp+0x30], eax
loc_005C21D4:
    c.ecx = c.esp + 0x28u;  // 005C21D4 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005C21D8 push ecx
    Push(c, c.edi);  // 005C21D9 push edi
    Push(c, c.esi);  // 005C21DA push esi
    CallAt(c, R32(0x9228CCu), 0x005C21E1);  // 005C21DB call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 005C21E1 add esp, 0x0C
    c.eax = 0x3D70A110u;  // 005C21E4 mov eax, 0x3D70A110
    Push(c, c.eax);  // 005C21E9 push eax
    Push(c, c.ecx);  // 005C21EA push ecx
    c.eax = c.esp;  // 005C21EB mov eax, esp
    W32(c.esp + 0x8Cu, c.esp);  // 005C21ED mov [esp+0x8C], esp
    W32(c.eax, c.esi);  // 005C21F4 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005C21FB);  // 005C21F6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005C21FB add esp, 0x08
    c.edx = c.esp + 0x84u;  // 005C21FE lea edx, [esp+0x84]
    Push(c, c.edx);  // 005C2205 push edx
    c.ecx = c.esp + 0x7Cu;  // 005C2206 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011A0D0, 0x005C220F);  // 005C220A call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x84u;  // 005C2212 lea ecx, [esp+0x84]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 005C2219 setnz bl
    CallAt(c, 0x0011D640, 0x005C2221);  // 005C221C call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005C25B8;  // 005C2223 jz 0x005C25B8
    c.eax = c.esp + 0x84u;  // 005C2229 lea eax, [esp+0x84]
    Push(c, c.eax);  // 005C2230 push eax
    c.ecx = c.esp + 0x7Cu;  // 005C2231 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011A0D0, 0x005C223A);  // 005C2235 call 0x0011A0D0
    Push(c, c.eax);  // 005C223A push eax
    c.ecx = c.esp + 0x18u;  // 005C223B lea ecx, [esp+0x18]
    c.ebx = 0u;  // 005C223F xor ebx, ebx
    Push(c, c.ecx);  // 005C2241 push ecx
    W32(c.esp + 0x74u, c.ebx);  // 005C2242 mov [esp+0x74], ebx
    CallAt(c, 0x0011D8B0, 0x005C224B);  // 005C2246 call 0x0011D8B0
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005C224B or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 005C224E add esp, 0x08
    c.ecx = c.esp + 0x84u;  // 005C2251 lea ecx, [esp+0x84]
    W32(c.esp + 0x6Cu, c.ebp);  // 005C2258 mov [esp+0x6C], ebp
    CallAt(c, 0x0011D640, 0x005C2261);  // 005C225C call 0x0011D640
    if (R32(c.esp + 0x14u) != 0x2FBCD8EBu) goto loc_005C25F9;  // 005C2269 jnz 0x005C25F9
    Push(c, c.ecx);  // 005C226F push ecx
    c.eax = c.esp;  // 005C2270 mov eax, esp
    W32(c.esp + 0x88u, c.esp);  // 005C2272 mov [esp+0x88], esp
    W32(c.eax, c.esi);  // 005C2279 mov [eax], esi
    CallAt(c, 0x0018EC80, 0x005C2280);  // 005C227B call 0x0018EC80
    Push(c, c.eax);  // 005C2280 push eax
    c.edx = c.esp + 0x18u;  // 005C2281 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005C2285 push edx
    CallAt(c, 0x0011D8B0, 0x005C228B);  // 005C2286 call 0x0011D8B0
    c.eax = R32(c.esp + 0x1Cu);  // 005C228B mov eax, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 005C228F add esp, 0x0C
    ua = c.eax; ub = 0x9B9346CEu;
    c.ecx = c.esp + 0x84u;  // 005C2297 lea ecx, [esp+0x84]
    if (ua == ub) {  // 005C229E jnz 0x005C22BF
        Push(c, 0x7F5F34u);  // 005C22A0 push 0x7F5F34
        CallAt(c, 0x0011EB50, 0x005C22AA);  // 005C22A5 call 0x0011EB50
        Push(c, c.ebx);  // 005C22AA push ebx
        Push(c, c.ebx);  // 005C22AB push ebx
        Push(c, c.ebx);  // 005C22AC push ebx
        c.eax = c.esp + 0x90u;  // 005C22AD lea eax, [esp+0x90]
        W32(c.esp + 0x78u, 0x1u);  // 005C22B4 mov dword ptr [esp+0x78], 0x01
        Push(c, c.eax);  // 005C22BC push eax
        goto loc_005C22DC;  // 005C22BD jmp 0x005C22DC
    }
    Push(c, 0x809370u);  // 005C22BF push 0x809370
    CallAt(c, 0x0011EB50, 0x005C22C9);  // 005C22C4 call 0x0011EB50
    Push(c, c.ebx);  // 005C22C9 push ebx
    Push(c, c.ebx);  // 005C22CA push ebx
    Push(c, c.ebx);  // 005C22CB push ebx
    c.ecx = c.esp + 0x90u;  // 005C22CC lea ecx, [esp+0x90]
    W32(c.esp + 0x78u, 0x2u);  // 005C22D3 mov dword ptr [esp+0x78], 0x02
    Push(c, c.ecx);  // 005C22DB push ecx
loc_005C22DC:
    Push(c, c.esi);  // 005C22DC push esi
    CallAt(c, R32(0x9221DCu), 0x005C22E3);  // 005C22DD call [0x009221DC]
    c.ecx = c.esp + 0x98u;  // 005C22E3 lea ecx, [esp+0x98]
    c.esp = c.esp + 0x14u;  // 005C22EA add esp, 0x14
    W32(c.esp + 0x6Cu, c.ebp);  // 005C22ED mov [esp+0x6C], ebp
    CallAt(c, 0x0011D640, 0x005C22F6);  // 005C22F1 call 0x0011D640
    c.edx = c.esp + 0x4Cu;  // 005C22F6 lea edx, [esp+0x4C]
    Push(c, c.edi);  // 005C22FA push edi
    Push(c, c.edx);  // 005C22FB push edx
    CallAt(c, R32(0x922B20u), 0x005C2302);  // 005C22FC call [0x00922B20]
    c.ecx = R32(c.eax);  // 005C2302 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 005C2304 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 005C2308 mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 005C230B mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 005C230F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x60u;  // 005C2312 lea ecx, [esp+0x60]
    Push(c, c.esi);  // 005C2316 push esi
    Push(c, c.ecx);  // 005C2317 push ecx
    W32(c.esp + 0x58u, c.eax);  // 005C2318 mov [esp+0x58], eax
    CallAt(c, R32(0x922B20u), 0x005C2322);  // 005C231C call [0x00922B20]
    c.edx = R32(c.eax);  // 005C2322 mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 005C2324 mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 005C2328 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 005C232B mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 005C232F mov edx, [eax+0x08]
    c.eax = c.esp + 0x50u;  // 005C2332 lea eax, [esp+0x50]
    Push(c, c.eax);  // 005C2336 push eax
    c.ecx = c.esp + 0x48u;  // 005C2337 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005C233B push ecx
    W32(c.esp + 0x54u, c.edx);  // 005C233C mov [esp+0x54], edx
    CallAt(c, R32(0x922268u), 0x005C2346);  // 005C2340 call [0x00922268]
    { uint32_t ea = (uint32_t)(0x83ED50u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C2346 fmul [0x0083ED50]
    c.esp = c.esp + 0x18u;  // 005C234C add esp, 0x18
    FstpF(c, c.esp + 0x84u);  // 005C234F fstp [esp+0x84]
    c.ecx = R32(c.esp + 0x84u);  // 005C2356 mov ecx, [esp+0x84]
    W32(c.esp + 0x84u, c.ecx);  // 005C235D mov [esp+0x84], ecx
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 005C2364 movss xmm0, dword ptr [esp+0x84]
    if (c.xmm[0].f[0] > F(0x83EBF8u)) {  // 005C2374 jbe 0x005C237D
        c.eax = 0x1u;  // 005C2376 mov eax, 0x01
        goto loc_005C237F;  // 005C237B jmp 0x005C237F
    }
    c.eax = 0u;  // 005C237D xor eax, eax
loc_005C237F:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005C237F cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005C238A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005C238E jnp 0x005C2399
        Push(c, c.ecx);  // 005C2390 push ecx
        CallAt(c, 0x0011E4F0, 0x005C2396);  // 005C2391 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005C2396 add esp, 0x04
    }
    Push(c, c.ebx);  // 005C2399 push ebx
    c.ecx = c.esp + 0x78u;  // 005C239A lea ecx, [esp+0x78]
    CallAt(c, 0x0011D5D0, 0x005C23A3);  // 005C239E call 0x0011D5D0
    Push(c, c.ecx);  // 005C23A3 push ecx
    W32(c.esp + 0x88u, c.esp);  // 005C23A4 mov [esp+0x88], esp
    c.eax = c.esp;  // 005C23AB mov eax, esp
    c.edx = c.esp + 0x88u;  // 005C23AD lea edx, [esp+0x88]
    Push(c, c.edx);  // 005C23B4 push edx
    W32(c.esp + 0x74u, 0x3u);  // 005C23B5 mov dword ptr [esp+0x74], 0x03
    W32(c.eax, c.edi);  // 005C23BD mov [eax], edi
    CallAt(c, 0x001917A0, 0x005C23C4);  // 005C23BF call 0x001917A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005C23C4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 005C23C6 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 005C23CB jz 0x005C23ED
        Push(c, c.ecx);  // 005C23CD push ecx
        c.eax = c.esp;  // 005C23CE mov eax, esp
        W32(c.esp + 0x88u, c.esp);  // 005C23D0 mov [esp+0x88], esp
        W32(c.eax, c.edi);  // 005C23D7 mov [eax], edi
        CallAt(c, 0x00191770, 0x005C23DE);  // 005C23D9 call 0x00191770
        c.esp = c.esp + 0x4u;  // 005C23DE add esp, 0x04
        Push(c, c.eax);  // 005C23E1 push eax
        c.ecx = c.esp + 0x78u;  // 005C23E2 lea ecx, [esp+0x78]
        CallAt(c, 0x0011D600, 0x005C23EB);  // 005C23E6 call 0x0011D600
        goto loc_005C23FB;  // 005C23EB jmp 0x005C23FB
    }
    Push(c, 0x7F5F10u);  // 005C23ED push 0x7F5F10
    c.ecx = c.esp + 0x78u;  // 005C23F2 lea ecx, [esp+0x78]
    CallAt(c, 0x0011DD20, 0x005C23FB);  // 005C23F6 call 0x0011DD20
loc_005C23FB:
    Push(c, c.ecx);  // 005C23FB push ecx
    c.eax = c.esp;  // 005C23FC mov eax, esp
    W32(c.esp + 0x88u, c.esp);  // 005C23FE mov [esp+0x88], esp
    W32(c.eax, c.edi);  // 005C2405 mov [eax], edi
    c.eax = c.esp + 0x88u;  // 005C2407 lea eax, [esp+0x88]
    Push(c, c.eax);  // 005C240E push eax
    CallAt(c, 0x0018F450, 0x005C2414);  // 005C240F call 0x0018F450
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005C2414 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 005C2416 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 005C241B jz 0x005C2456
        c.eax = R32(0x921EBCu);  // 005C241D mov eax, [0x00921EBC]
        if (c.eax != c.ebx) {  // 005C2424 jz 0x005C2429
            c.ebx = c.eax + 0x4u;  // 005C2426 lea ebx, [eax+0x04]
        }
        Push(c, c.ecx);  // 005C2429 push ecx
        c.eax = c.esp;  // 005C242A mov eax, esp
        W32(c.esp + 0x88u, c.esp);  // 005C242C mov [esp+0x88], esp
        W32(c.eax, c.edi);  // 005C2433 mov [eax], edi
        CallAt(c, 0x0018F410, 0x005C243A);  // 005C2435 call 0x0018F410
        c.ecx = R32(c.eax);  // 005C243A mov ecx, [eax]
        c.edx = R32(c.ebx);  // 005C243C mov edx, [ebx]
        c.esp = c.esp + 0x4u;  // 005C243E add esp, 0x04
        Push(c, c.ecx);  // 005C2441 push ecx
        Push(c, c.ecx);  // 005C2442 push ecx
        c.eax = c.esp;  // 005C2443 mov eax, esp
        W32(c.esp + 0x8Cu, c.esp);  // 005C2445 mov [esp+0x8C], esp
        W32(c.eax, c.edx);  // 005C244C mov [eax], edx
        CallAt(c, 0x001A9BF0, 0x005C2453);  // 005C244E call 0x001A9BF0
        c.esp = c.esp + 0x8u;  // 005C2453 add esp, 0x08
    }
    c.eax = c.esp + 0x84u;  // 005C2456 lea eax, [esp+0x84]
    Push(c, c.eax);  // 005C245D push eax
    c.ecx = c.esp + 0x7Cu;  // 005C245E lea ecx, [esp+0x7C]
    CallAt(c, 0x00119E50, 0x005C2467);  // 005C2462 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x84u;  // 005C246A lea ecx, [esp+0x84]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 005C2471 setnz bl
    CallAt(c, 0x0011D640, 0x005C2479);  // 005C2474 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 005C247B jz 0x005C2554
        c.ecx = c.esp + 0x84u;  // 005C2481 lea ecx, [esp+0x84]
        Push(c, c.ecx);  // 005C2488 push ecx
        c.ecx = c.esp + 0x7Cu;  // 005C2489 lea ecx, [esp+0x7C]
        CallAt(c, 0x00119E50, 0x005C2492);  // 005C248D call 0x00119E50
        Push(c, 0x0u);  // 005C2492 push 0x00
        Push(c, 0x0u);  // 005C2494 push 0x00
        Push(c, 0x0u);  // 005C2496 push 0x00
        Push(c, 0xD786B4Cu);  // 005C2498 push 0xD786B4C
        Push(c, c.eax);  // 005C249D push eax
        W8(c.esp + 0x80u, uint8_t(0x4u));  // 005C249E mov byte ptr [esp+0x80], 0x04
        CallAt(c, R32(0x9221C4u), 0x005C24AC);  // 005C24A6 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 005C24AC add esp, 0x14
        c.ecx = c.esp + 0x84u;  // 005C24AF lea ecx, [esp+0x84]
        W32(c.esp + 0x18u, c.eax);  // 005C24B6 mov [esp+0x18], eax
        W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 005C24BA mov byte ptr [esp+0x6C], 0x03
        CallAt(c, 0x0011D640, 0x005C24C4);  // 005C24BF call 0x0011D640
        c.edx = c.esp + 0x58u;  // 005C24C4 lea edx, [esp+0x58]
        Push(c, c.edx);  // 005C24C8 push edx
        c.ecx = c.esp + 0x7Cu;  // 005C24C9 lea ecx, [esp+0x7C]
        CallAt(c, 0x00119DA0, 0x005C24D2);  // 005C24CD call 0x00119DA0
        c.ebx = c.eax;  // 005C24D2 mov ebx, eax
        c.eax = c.esp + 0x4Cu;  // 005C24D4 lea eax, [esp+0x4C]
        Push(c, c.eax);  // 005C24D8 push eax
        c.ecx = c.esp + 0x1Cu;  // 005C24D9 lea ecx, [esp+0x1C]
        CallAt(c, 0x00119DA0, 0x005C24E2);  // 005C24DD call 0x00119DA0
        LoadSS(c, 0, R32(c.eax + 0x8u));  // 005C24E2 movss xmm0, dword ptr [eax+0x08]
        LoadSS(c, 1, R32(c.eax + 0x4u));  // 005C24E7 movss xmm1, dword ptr [eax+0x04]
        LoadSS(c, 2, R32(c.eax));  // 005C24EC movss xmm2, dword ptr [eax]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x8u);  // 005C24F0 subss xmm0, [ebx+0x08]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx + 0x4u);  // 005C24F5 subss xmm1, [ebx+0x04]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebx);  // 005C24FA subss xmm2, [ebx]
        c.ecx = c.esp + 0x40u;  // 005C24FE lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 005C2502 push ecx
        c.edx = c.esp + 0x38u;  // 005C2503 lea edx, [esp+0x38]
        Push(c, c.edx);  // 005C2507 push edx
        W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 005C2508 movss [esp+0x48], xmm2
        W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 005C250E movss [esp+0x4C], xmm1
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005C2514 movss [esp+0x50], xmm0
        CallAt(c, 0x0011A660, 0x005C251F);  // 005C251A call 0x0011A660
        c.eax = R32(c.esp + 0x3Cu);  // 005C251F mov eax, [esp+0x3C]
        c.ecx = R32(c.esp + 0x40u);  // 005C2523 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x44u);  // 005C2527 mov edx, [esp+0x44]
        Push(c, 0x0u);  // 005C252B push 0x00
        W32(c.esp + 0x4Cu, c.eax);  // 005C252D mov [esp+0x4C], eax
        Push(c, 0x0u);  // 005C2531 push 0x00
        c.eax = c.esp + 0x50u;  // 005C2533 lea eax, [esp+0x50]
        W32(c.esp + 0x54u, c.ecx);  // 005C2537 mov [esp+0x54], ecx
        Push(c, c.eax);  // 005C253B push eax
        c.ecx = c.esp + 0x88u;  // 005C253C lea ecx, [esp+0x88]
        Push(c, c.ecx);  // 005C2543 push ecx
        Push(c, c.edi);  // 005C2544 push edi
        W32(c.esp + 0x64u, c.edx);  // 005C2545 mov [esp+0x64], edx
        CallAt(c, R32(0x9221E0u), 0x005C254F);  // 005C2549 call [0x009221E0]
        c.esp = c.esp + 0x1Cu;  // 005C254F add esp, 0x1C
        goto loc_005C256C;  // 005C2552 jmp 0x005C256C
    }
    Push(c, 0x0u);  // 005C2554 push 0x00
    Push(c, 0x0u);  // 005C2556 push 0x00
    Push(c, 0x0u);  // 005C2558 push 0x00
    c.edx = c.esp + 0x80u;  // 005C255A lea edx, [esp+0x80]
    Push(c, c.edx);  // 005C2561 push edx
    Push(c, c.edi);  // 005C2562 push edi
    CallAt(c, R32(0x9221DCu), 0x005C2569);  // 005C2563 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005C2569 add esp, 0x14
loc_005C256C:
    c.eax = c.esp + 0x58u;  // 005C256C lea eax, [esp+0x58]
    Push(c, c.edi);  // 005C2570 push edi
    Push(c, c.eax);  // 005C2571 push eax
    CallAt(c, R32(0x922B20u), 0x005C2578);  // 005C2572 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005C2578 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 005C257A mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 005C257E mov edx, [eax+0x04]
    Push(c, 0x3F800000u);  // 005C2581 push 0x3F800000
    Push(c, 0x43960000u);  // 005C2586 push 0x43960000
    W32(c.esp + 0x54u, c.edx);  // 005C258B mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 005C258F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x50u;  // 005C2592 lea ecx, [esp+0x50]
    Push(c, 0x43C00000u);  // 005C2596 push 0x43C00000
    Push(c, c.ecx);  // 005C259B push ecx
    W32(c.esp + 0x60u, c.eax);  // 005C259C mov [esp+0x60], eax
    CallAt(c, R32(0x922428u), 0x005C25A6);  // 005C25A0 call [0x00922428]
    c.esp = c.esp + 0x18u;  // 005C25A6 add esp, 0x18
    c.ecx = c.esp + 0x74u;  // 005C25A9 lea ecx, [esp+0x74]
    W32(c.esp + 0x6Cu, c.ebp);  // 005C25AD mov [esp+0x6C], ebp
    CallAt(c, 0x0011D640, 0x005C25B6);  // 005C25B1 call 0x0011D640
    goto loc_005C25F9;  // 005C25B6 jmp 0x005C25F9
loc_005C25B8:
    W32(c.esp + 0x84u, c.ebp);  // 005C25B8 mov [esp+0x84], ebp
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 005C25BF movss xmm0, dword ptr [esp+0x84]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 005C25CF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005C25D3 jp 0x005C25EF
        c.eax = 0x36CA8C2Cu;  // 005C25D5 mov eax, 0x36CA8C2C
        Push(c, c.eax);  // 005C25DA push eax
        Push(c, c.ecx);  // 005C25DB push ecx
        c.eax = c.esp;  // 005C25DC mov eax, esp
        W32(c.esp + 0x8Cu, c.esp);  // 005C25DE mov [esp+0x8C], esp
        W32(c.eax, c.esi);  // 005C25E5 mov [eax], esi
        CallAt(c, 0x0011E570, 0x005C25EC);  // 005C25E7 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 005C25EC add esp, 0x08
    }
    Push(c, c.esi);  // 005C25EF push esi
    CallAt(c, R32(0x9228D4u), 0x005C25F6);  // 005C25F0 call [0x009228D4]
    c.esp = c.esp + 0x4u;  // 005C25F6 add esp, 0x04
loc_005C25F9:
    LoadSS(c, 0, R32(0x922EB8u));  // 005C25F9 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x58u;  // 005C2601 lea edx, [esp+0x58]
    Push(c, c.esi);  // 005C2605 push esi
    Push(c, c.edx);  // 005C2606 push edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005C2607 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005C260D movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005C2613 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922BA0u), 0x005C261F);  // 005C2619 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005C261F mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005C2621 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x48u, c.ecx);  // 005C2629 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 005C262D mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 005C2630 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 005C2634 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 005C2637 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005C263B push ecx
    c.edx = c.esp + 0x40u;  // 005C263C lea edx, [esp+0x40]
    Push(c, c.edx);  // 005C2640 push edx
    W32(c.esp + 0x58u, c.eax);  // 005C2641 mov [esp+0x58], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005C2645 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005C264B movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005C2651 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922290u), 0x005C265D);  // 005C2657 call [0x00922290]
    c.eax = R32(c.esp + 0x44u);  // 005C265D mov eax, [esp+0x44]
    LoadSS(c, 0, R32(0x83EB90u));  // 005C2661 movss xmm0, dword ptr [0x0083EB90]
    c.ecx = R32(c.esp + 0x48u);  // 005C2669 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 005C266D mov edx, [esp+0x4C]
    W32(c.esp + 0x2Cu, c.eax);  // 005C2671 mov [esp+0x2C], eax
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 005C2675 movss xmm1, dword ptr [esp+0x2C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005C267B mulss xmm1, xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 005C267F movss [esp+0x44], xmm1
    c.eax = R32(c.esp + 0x44u);  // 005C2685 mov eax, [esp+0x44]
    W32(c.esp + 0x30u, c.ecx);  // 005C2689 mov [esp+0x30], ecx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 005C268D movss xmm1, dword ptr [esp+0x30]
    Push(c, 0x0u);  // 005C2693 push 0x00
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005C2695 mulss xmm1, xmm0
    W32(c.esp + 0x38u, c.edx);  // 005C2699 mov [esp+0x38], edx
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 005C269D movss [esp+0x4C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 005C26A3 movss xmm1, dword ptr [esp+0x38]
    c.ecx = R32(c.esp + 0x4Cu);  // 005C26A9 mov ecx, [esp+0x4C]
    Push(c, 0x0u);  // 005C26AD push 0x00
    W32(c.esp + 0x34u, c.eax);  // 005C26AF mov [esp+0x34], eax
    Push(c, 0x3F800000u);  // 005C26B3 push 0x3F800000
    c.eax = c.esp + 0x38u;  // 005C26B8 lea eax, [esp+0x38]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005C26BC mulss xmm1, xmm0
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 005C26C0 movss [esp+0x58], xmm1
    c.edx = R32(c.esp + 0x58u);  // 005C26C6 mov edx, [esp+0x58]
    Push(c, c.eax);  // 005C26CA push eax
    Push(c, c.esi);  // 005C26CB push esi
    W32(c.esp + 0x44u, c.ecx);  // 005C26CC mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 005C26D0 mov [esp+0x48], edx
    CallAt(c, R32(0x922898u), 0x005C26DA);  // 005C26D4 call [0x00922898]
    c.esi = R32(c.esp + 0xA0u);  // 005C26DA mov esi, [esp+0xA0]
    LoadSS(c, 0, R32(0x922EACu));  // 005C26E1 movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x24u;  // 005C26E9 add esp, 0x24
    W32(c.esp + 0x84u, c.esi);  // 005C26EC mov [esp+0x84], esi
    LoadSS(c, 1, R32(c.esp + 0x84u));  // 005C26F3 movss xmm1, dword ptr [esp+0x84]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 005C26FF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005C2749;  // 005C2703 jnp 0x005C2749
    c.ecx = R32(c.esp + 0x80u);  // 005C2705 mov ecx, [esp+0x80]
    W32(c.esp + 0x84u, c.ecx);  // 005C270C mov [esp+0x84], ecx
    LoadSS(c, 1, R32(c.esp + 0x84u));  // 005C2713 movss xmm1, dword ptr [esp+0x84]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 005C271F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005C2749;  // 005C2723 jnp 0x005C2749
    Push(c, c.ecx);  // 005C2725 push ecx
    CallAt(c, R32(0x922230u), 0x005C272C);  // 005C2726 call [0x00922230]
    W32(c.esp + 0x88u, c.esi);  // 005C272C mov [esp+0x88], esi
    x87_push(c, double(F(c.esp + 0x88u)));  // 005C2733 fld [esp+0x88]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 005C273A fadd st0, st1
    FstpF(c, c.esp);  // 005C273C fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005C273F fstp st0
    CallAt(c, 0x0011E4F0, 0x005C2746);  // 005C2741 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C2746 add esp, 0x04
loc_005C2749:
    c.ecx = R32(c.esp + 0x64u);  // 005C2749 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 005C274D pop edi
    c.esi = Pop(c);  // 005C274E pop esi
    c.ebp = Pop(c);  // 005C274F pop ebp
    W32(c.fs_base, c.ecx);  // 005C2750 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005C2757 pop ebx
    c.esp = c.esp + 0x60u;  // 005C2758 add esp, 0x60
    return Ret(c);  // 005C275B ret
}

// BroLvl_gela_RunOn_5C2AB0 (005C2AB0): calls BroLvl_gela_ObjectiveThread
void BroLvl_gela_RunOn_5C2AB0(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 005C2AB0 mov eax, [esp+0x08]
    c.eax = c.eax - 1u;  // 005C2AB4 dec eax
    if (c.eax > 0x6u) goto loc_005C30D1;  // 005C2AB8 jnbe 0x005C30D1
    switch (R32(c.eax * 4 + 0x5C30D4u)) {  // 005C2ABE jmp [eax*4+0x5C30D4]
    case 0x5C30D1u: goto loc_005C30D1;
    case 0x5C2AC5u: goto loc_005C2AC5;
    case 0x5C2B7Eu: goto loc_005C2B7E;
    case 0x5C2C6Fu: goto loc_005C2C6F;
    case 0x5C2D88u: goto loc_005C2D88;
    case 0x5C2EF1u: goto loc_005C2EF1;
    default: return Jump(c, R32(c.eax * 4 + 0x5C30D4u));
    }
loc_005C2AC5:
    c.eax = R32(0x921EBCu);  // 005C2AC5 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005C2ACC jz 0x005C2AD3
        c.ecx = c.eax + 0x4u;  // 005C2ACE lea ecx, [eax+0x04]
        goto loc_005C2AD5;  // 005C2AD1 jmp 0x005C2AD5
    }
    c.ecx = 0u;  // 005C2AD3 xor ecx, ecx
loc_005C2AD5:
    Push(c, c.ecx);  // 005C2AD5 push ecx
    c.eax = c.esp;  // 005C2AD6 mov eax, esp
    W32(c.eax, 0x1u);  // 005C2AD8 mov dword ptr [eax], 0x01
    Push(c, c.ecx);  // 005C2ADE push ecx
    c.ecx = R32(c.ecx);  // 005C2ADF mov ecx, [ecx]
    c.eax = c.esp;  // 005C2AE1 mov eax, esp
    W32(c.eax, c.ecx);  // 005C2AE3 mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005C2AEA);  // 005C2AE5 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2AEA mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2AEF add esp, 0x08
    if (c.eax != 0) {  // 005C2AF4 jz 0x005C2AFB
        c.ecx = c.eax + 0x4u;  // 005C2AF6 lea ecx, [eax+0x04]
        goto loc_005C2AFD;  // 005C2AF9 jmp 0x005C2AFD
    }
    c.ecx = 0u;  // 005C2AFB xor ecx, ecx
loc_005C2AFD:
    Push(c, c.ecx);  // 005C2AFD push ecx
    c.eax = c.esp;  // 005C2AFE mov eax, esp
    W32(c.eax, 0x2u);  // 005C2B00 mov dword ptr [eax], 0x02
    c.edx = R32(c.ecx);  // 005C2B06 mov edx, [ecx]
    Push(c, c.ecx);  // 005C2B08 push ecx
    c.eax = c.esp;  // 005C2B09 mov eax, esp
    W32(c.eax, c.edx);  // 005C2B0B mov [eax], edx
    CallAt(c, 0x005BCA20, 0x005C2B12);  // 005C2B0D call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2B12 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2B17 add esp, 0x08
    if (c.eax != 0) {  // 005C2B1C jz 0x005C2B23
        c.ecx = c.eax + 0x4u;  // 005C2B1E lea ecx, [eax+0x04]
        goto loc_005C2B25;  // 005C2B21 jmp 0x005C2B25
    }
    c.ecx = 0u;  // 005C2B23 xor ecx, ecx
loc_005C2B25:
    Push(c, c.ecx);  // 005C2B25 push ecx
    c.eax = c.esp;  // 005C2B26 mov eax, esp
    W32(c.eax, 0x3u);  // 005C2B28 mov dword ptr [eax], 0x03
    Push(c, c.ecx);  // 005C2B2E push ecx
    c.ecx = R32(c.ecx);  // 005C2B2F mov ecx, [ecx]
    c.eax = c.esp;  // 005C2B31 mov eax, esp
    W32(c.eax, c.ecx);  // 005C2B33 mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005C2B3A);  // 005C2B35 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2B3A mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2B3F add esp, 0x08
    if (c.eax != 0) {  // 005C2B44 jz 0x005C2B63
        Push(c, c.ecx);  // 005C2B46 push ecx
        c.ecx = c.esp;  // 005C2B47 mov ecx, esp
        W32(c.ecx, 0x4u);  // 005C2B49 mov dword ptr [ecx], 0x04
        c.edx = R32(c.eax + 0x4u);  // 005C2B4F mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 005C2B52 add eax, 0x04
        Push(c, c.ecx);  // 005C2B55 push ecx
        c.ecx = c.esp;  // 005C2B56 mov ecx, esp
        W32(c.ecx, c.edx);  // 005C2B58 mov [ecx], edx
        CallAt(c, 0x005BCA20, 0x005C2B5F);  // 005C2B5A call 0x005BCA20
        c.esp = c.esp + 0x8u;  // 005C2B5F add esp, 0x08
        return Ret(c);  // 005C2B62 ret
    }
    Push(c, c.ecx);  // 005C2B63 push ecx
    c.ecx = c.esp;  // 005C2B64 mov ecx, esp
    W32(c.ecx, 0x4u);  // 005C2B66 mov dword ptr [ecx], 0x04
    c.eax = 0u;  // 005C2B6C xor eax, eax
    c.edx = R32(c.eax);  // 005C2B6E mov edx, [eax]
    Push(c, c.ecx);  // 005C2B70 push ecx
    c.ecx = c.esp;  // 005C2B71 mov ecx, esp
    W32(c.ecx, c.edx);  // 005C2B73 mov [ecx], edx
    CallAt(c, 0x005BCA20, 0x005C2B7A);  // 005C2B75 call 0x005BCA20
    c.esp = c.esp + 0x8u;  // 005C2B7A add esp, 0x08
    return Ret(c);  // 005C2B7D ret
loc_005C2B7E:
    c.eax = R32(0x921EBCu);  // 005C2B7E mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005C2B85 jz 0x005C2B8C
        c.ecx = c.eax + 0x4u;  // 005C2B87 lea ecx, [eax+0x04]
        goto loc_005C2B8E;  // 005C2B8A jmp 0x005C2B8E
    }
    c.ecx = 0u;  // 005C2B8C xor ecx, ecx
loc_005C2B8E:
    Push(c, c.ecx);  // 005C2B8E push ecx
    c.eax = c.esp;  // 005C2B8F mov eax, esp
    W32(c.eax, 0x1u);  // 005C2B91 mov dword ptr [eax], 0x01
    Push(c, c.ecx);  // 005C2B97 push ecx
    c.ecx = R32(c.ecx);  // 005C2B98 mov ecx, [ecx]
    c.eax = c.esp;  // 005C2B9A mov eax, esp
    W32(c.eax, c.ecx);  // 005C2B9C mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005C2BA3);  // 005C2B9E call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2BA3 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2BA8 add esp, 0x08
    if (c.eax != 0) {  // 005C2BAD jz 0x005C2BB4
        c.ecx = c.eax + 0x4u;  // 005C2BAF lea ecx, [eax+0x04]
        goto loc_005C2BB6;  // 005C2BB2 jmp 0x005C2BB6
    }
    c.ecx = 0u;  // 005C2BB4 xor ecx, ecx
loc_005C2BB6:
    Push(c, c.ecx);  // 005C2BB6 push ecx
    c.eax = c.esp;  // 005C2BB7 mov eax, esp
    W32(c.eax, 0x2u);  // 005C2BB9 mov dword ptr [eax], 0x02
    c.edx = R32(c.ecx);  // 005C2BBF mov edx, [ecx]
    Push(c, c.ecx);  // 005C2BC1 push ecx
    c.eax = c.esp;  // 005C2BC2 mov eax, esp
    W32(c.eax, c.edx);  // 005C2BC4 mov [eax], edx
    CallAt(c, 0x005BCA20, 0x005C2BCB);  // 005C2BC6 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2BCB mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2BD0 add esp, 0x08
    if (c.eax != 0) {  // 005C2BD5 jz 0x005C2BDC
        c.ecx = c.eax + 0x4u;  // 005C2BD7 lea ecx, [eax+0x04]
        goto loc_005C2BDE;  // 005C2BDA jmp 0x005C2BDE
    }
    c.ecx = 0u;  // 005C2BDC xor ecx, ecx
loc_005C2BDE:
    Push(c, c.ecx);  // 005C2BDE push ecx
    c.eax = c.esp;  // 005C2BDF mov eax, esp
    W32(c.eax, 0x3u);  // 005C2BE1 mov dword ptr [eax], 0x03
    Push(c, c.ecx);  // 005C2BE7 push ecx
    c.ecx = R32(c.ecx);  // 005C2BE8 mov ecx, [ecx]
    c.eax = c.esp;  // 005C2BEA mov eax, esp
    W32(c.eax, c.ecx);  // 005C2BEC mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005C2BF3);  // 005C2BEE call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2BF3 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2BF8 add esp, 0x08
    if (c.eax != 0) {  // 005C2BFD jz 0x005C2C04
        c.ecx = c.eax + 0x4u;  // 005C2BFF lea ecx, [eax+0x04]
        goto loc_005C2C06;  // 005C2C02 jmp 0x005C2C06
    }
    c.ecx = 0u;  // 005C2C04 xor ecx, ecx
loc_005C2C06:
    Push(c, c.ecx);  // 005C2C06 push ecx
    c.eax = c.esp;  // 005C2C07 mov eax, esp
    W32(c.eax, 0x4u);  // 005C2C09 mov dword ptr [eax], 0x04
    c.edx = R32(c.ecx);  // 005C2C0F mov edx, [ecx]
    Push(c, c.ecx);  // 005C2C11 push ecx
    c.eax = c.esp;  // 005C2C12 mov eax, esp
    W32(c.eax, c.edx);  // 005C2C14 mov [eax], edx
    CallAt(c, 0x005BCA20, 0x005C2C1B);  // 005C2C16 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2C1B mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2C20 add esp, 0x08
    if (c.eax != 0) {  // 005C2C25 jz 0x005C2C2C
        c.ecx = c.eax + 0x4u;  // 005C2C27 lea ecx, [eax+0x04]
        goto loc_005C2C2E;  // 005C2C2A jmp 0x005C2C2E
    }
    c.ecx = 0u;  // 005C2C2C xor ecx, ecx
loc_005C2C2E:
    Push(c, c.ecx);  // 005C2C2E push ecx
    c.eax = c.esp;  // 005C2C2F mov eax, esp
    W32(c.eax, 0x5u);  // 005C2C31 mov dword ptr [eax], 0x05
    Push(c, c.ecx);  // 005C2C37 push ecx
    c.ecx = R32(c.ecx);  // 005C2C38 mov ecx, [ecx]
    c.eax = c.esp;  // 005C2C3A mov eax, esp
    W32(c.eax, c.ecx);  // 005C2C3C mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005C2C43);  // 005C2C3E call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2C43 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2C48 add esp, 0x08
    if (c.eax != 0) {  // 005C2C4D jz 0x005C2C54
        c.ecx = c.eax + 0x4u;  // 005C2C4F lea ecx, [eax+0x04]
        goto loc_005C2C56;  // 005C2C52 jmp 0x005C2C56
    }
    c.ecx = 0u;  // 005C2C54 xor ecx, ecx
loc_005C2C56:
    Push(c, c.ecx);  // 005C2C56 push ecx
    c.eax = c.esp;  // 005C2C57 mov eax, esp
    W32(c.eax, 0x6u);  // 005C2C59 mov dword ptr [eax], 0x06
    c.edx = R32(c.ecx);  // 005C2C5F mov edx, [ecx]
    Push(c, c.ecx);  // 005C2C61 push ecx
    c.eax = c.esp;  // 005C2C62 mov eax, esp
    W32(c.eax, c.edx);  // 005C2C64 mov [eax], edx
    CallAt(c, 0x005BCA20, 0x005C2C6B);  // 005C2C66 call 0x005BCA20
    c.esp = c.esp + 0x8u;  // 005C2C6B add esp, 0x08
    return Ret(c);  // 005C2C6E ret
loc_005C2C6F:
    c.eax = R32(0x921EBCu);  // 005C2C6F mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005C2C76 jz 0x005C2C7D
        c.ecx = c.eax + 0x4u;  // 005C2C78 lea ecx, [eax+0x04]
        goto loc_005C2C7F;  // 005C2C7B jmp 0x005C2C7F
    }
    c.ecx = 0u;  // 005C2C7D xor ecx, ecx
loc_005C2C7F:
    Push(c, c.ecx);  // 005C2C7F push ecx
    c.eax = c.esp;  // 005C2C80 mov eax, esp
    W32(c.eax, 0x1u);  // 005C2C82 mov dword ptr [eax], 0x01
    Push(c, c.ecx);  // 005C2C88 push ecx
    c.ecx = R32(c.ecx);  // 005C2C89 mov ecx, [ecx]
    c.eax = c.esp;  // 005C2C8B mov eax, esp
    W32(c.eax, c.ecx);  // 005C2C8D mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005C2C94);  // 005C2C8F call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2C94 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2C99 add esp, 0x08
    if (c.eax != 0) {  // 005C2C9E jz 0x005C2CA5
        c.ecx = c.eax + 0x4u;  // 005C2CA0 lea ecx, [eax+0x04]
        goto loc_005C2CA7;  // 005C2CA3 jmp 0x005C2CA7
    }
    c.ecx = 0u;  // 005C2CA5 xor ecx, ecx
loc_005C2CA7:
    Push(c, c.ecx);  // 005C2CA7 push ecx
    c.eax = c.esp;  // 005C2CA8 mov eax, esp
    W32(c.eax, 0x2u);  // 005C2CAA mov dword ptr [eax], 0x02
    c.edx = R32(c.ecx);  // 005C2CB0 mov edx, [ecx]
    Push(c, c.ecx);  // 005C2CB2 push ecx
    c.eax = c.esp;  // 005C2CB3 mov eax, esp
    W32(c.eax, c.edx);  // 005C2CB5 mov [eax], edx
    CallAt(c, 0x005BCA20, 0x005C2CBC);  // 005C2CB7 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2CBC mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2CC1 add esp, 0x08
    if (c.eax != 0) {  // 005C2CC6 jz 0x005C2CCD
        c.ecx = c.eax + 0x4u;  // 005C2CC8 lea ecx, [eax+0x04]
        goto loc_005C2CCF;  // 005C2CCB jmp 0x005C2CCF
    }
    c.ecx = 0u;  // 005C2CCD xor ecx, ecx
loc_005C2CCF:
    Push(c, c.ecx);  // 005C2CCF push ecx
    c.eax = c.esp;  // 005C2CD0 mov eax, esp
    W32(c.eax, 0x3u);  // 005C2CD2 mov dword ptr [eax], 0x03
    Push(c, c.ecx);  // 005C2CD8 push ecx
    c.ecx = R32(c.ecx);  // 005C2CD9 mov ecx, [ecx]
    c.eax = c.esp;  // 005C2CDB mov eax, esp
    W32(c.eax, c.ecx);  // 005C2CDD mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005C2CE4);  // 005C2CDF call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2CE4 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2CE9 add esp, 0x08
    if (c.eax != 0) {  // 005C2CEE jz 0x005C2CF5
        c.ecx = c.eax + 0x4u;  // 005C2CF0 lea ecx, [eax+0x04]
        goto loc_005C2CF7;  // 005C2CF3 jmp 0x005C2CF7
    }
    c.ecx = 0u;  // 005C2CF5 xor ecx, ecx
loc_005C2CF7:
    Push(c, c.ecx);  // 005C2CF7 push ecx
    c.eax = c.esp;  // 005C2CF8 mov eax, esp
    W32(c.eax, 0x4u);  // 005C2CFA mov dword ptr [eax], 0x04
    c.edx = R32(c.ecx);  // 005C2D00 mov edx, [ecx]
    Push(c, c.ecx);  // 005C2D02 push ecx
    c.eax = c.esp;  // 005C2D03 mov eax, esp
    W32(c.eax, c.edx);  // 005C2D05 mov [eax], edx
    CallAt(c, 0x005BCA20, 0x005C2D0C);  // 005C2D07 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2D0C mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2D11 add esp, 0x08
    if (c.eax != 0) {  // 005C2D16 jz 0x005C2D1D
        c.ecx = c.eax + 0x4u;  // 005C2D18 lea ecx, [eax+0x04]
        goto loc_005C2D1F;  // 005C2D1B jmp 0x005C2D1F
    }
    c.ecx = 0u;  // 005C2D1D xor ecx, ecx
loc_005C2D1F:
    Push(c, c.ecx);  // 005C2D1F push ecx
    c.eax = c.esp;  // 005C2D20 mov eax, esp
    W32(c.eax, 0x5u);  // 005C2D22 mov dword ptr [eax], 0x05
    Push(c, c.ecx);  // 005C2D28 push ecx
    c.ecx = R32(c.ecx);  // 005C2D29 mov ecx, [ecx]
    c.eax = c.esp;  // 005C2D2B mov eax, esp
    W32(c.eax, c.ecx);  // 005C2D2D mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005C2D34);  // 005C2D2F call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2D34 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2D39 add esp, 0x08
    if (c.eax != 0) {  // 005C2D3E jz 0x005C2D45
        c.ecx = c.eax + 0x4u;  // 005C2D40 lea ecx, [eax+0x04]
        goto loc_005C2D47;  // 005C2D43 jmp 0x005C2D47
    }
    c.ecx = 0u;  // 005C2D45 xor ecx, ecx
loc_005C2D47:
    Push(c, c.ecx);  // 005C2D47 push ecx
    c.eax = c.esp;  // 005C2D48 mov eax, esp
    W32(c.eax, 0x6u);  // 005C2D4A mov dword ptr [eax], 0x06
    c.edx = R32(c.ecx);  // 005C2D50 mov edx, [ecx]
    Push(c, c.ecx);  // 005C2D52 push ecx
    c.eax = c.esp;  // 005C2D53 mov eax, esp
    W32(c.eax, c.edx);  // 005C2D55 mov [eax], edx
    CallAt(c, 0x005BCA20, 0x005C2D5C);  // 005C2D57 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2D5C mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2D61 add esp, 0x08
    if (c.eax != 0) {  // 005C2D66 jz 0x005C2D6D
        c.eax = c.eax + 0x4u;  // 005C2D68 add eax, 0x04
        goto loc_005C2D6F;  // 005C2D6B jmp 0x005C2D6F
    }
    c.eax = 0u;  // 005C2D6D xor eax, eax
loc_005C2D6F:
    Push(c, c.ecx);  // 005C2D6F push ecx
    c.ecx = c.esp;  // 005C2D70 mov ecx, esp
    W32(c.ecx, 0x7u);  // 005C2D72 mov dword ptr [ecx], 0x07
    c.eax = R32(c.eax);  // 005C2D78 mov eax, [eax]
    Push(c, c.ecx);  // 005C2D7A push ecx
    c.ecx = c.esp;  // 005C2D7B mov ecx, esp
    W32(c.ecx, c.eax);  // 005C2D7D mov [ecx], eax
    CallAt(c, 0x005BCA20, 0x005C2D84);  // 005C2D7F call 0x005BCA20
    c.esp = c.esp + 0x8u;  // 005C2D84 add esp, 0x08
    return Ret(c);  // 005C2D87 ret
loc_005C2D88:
    c.eax = R32(0x921EBCu);  // 005C2D88 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005C2D8F jz 0x005C2D96
        c.ecx = c.eax + 0x4u;  // 005C2D91 lea ecx, [eax+0x04]
        goto loc_005C2D98;  // 005C2D94 jmp 0x005C2D98
    }
    c.ecx = 0u;  // 005C2D96 xor ecx, ecx
loc_005C2D98:
    Push(c, c.ecx);  // 005C2D98 push ecx
    c.eax = c.esp;  // 005C2D99 mov eax, esp
    W32(c.eax, 0x1u);  // 005C2D9B mov dword ptr [eax], 0x01
    Push(c, c.ecx);  // 005C2DA1 push ecx
    c.ecx = R32(c.ecx);  // 005C2DA2 mov ecx, [ecx]
    c.eax = c.esp;  // 005C2DA4 mov eax, esp
    W32(c.eax, c.ecx);  // 005C2DA6 mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005C2DAD);  // 005C2DA8 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2DAD mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2DB2 add esp, 0x08
    if (c.eax != 0) {  // 005C2DB7 jz 0x005C2DBE
        c.ecx = c.eax + 0x4u;  // 005C2DB9 lea ecx, [eax+0x04]
        goto loc_005C2DC0;  // 005C2DBC jmp 0x005C2DC0
    }
    c.ecx = 0u;  // 005C2DBE xor ecx, ecx
loc_005C2DC0:
    Push(c, c.ecx);  // 005C2DC0 push ecx
    c.eax = c.esp;  // 005C2DC1 mov eax, esp
    W32(c.eax, 0x2u);  // 005C2DC3 mov dword ptr [eax], 0x02
    c.edx = R32(c.ecx);  // 005C2DC9 mov edx, [ecx]
    Push(c, c.ecx);  // 005C2DCB push ecx
    c.eax = c.esp;  // 005C2DCC mov eax, esp
    W32(c.eax, c.edx);  // 005C2DCE mov [eax], edx
    CallAt(c, 0x005BCA20, 0x005C2DD5);  // 005C2DD0 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2DD5 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2DDA add esp, 0x08
    if (c.eax != 0) {  // 005C2DDF jz 0x005C2DE6
        c.ecx = c.eax + 0x4u;  // 005C2DE1 lea ecx, [eax+0x04]
        goto loc_005C2DE8;  // 005C2DE4 jmp 0x005C2DE8
    }
    c.ecx = 0u;  // 005C2DE6 xor ecx, ecx
loc_005C2DE8:
    Push(c, c.ecx);  // 005C2DE8 push ecx
    c.eax = c.esp;  // 005C2DE9 mov eax, esp
    W32(c.eax, 0x3u);  // 005C2DEB mov dword ptr [eax], 0x03
    Push(c, c.ecx);  // 005C2DF1 push ecx
    c.ecx = R32(c.ecx);  // 005C2DF2 mov ecx, [ecx]
    c.eax = c.esp;  // 005C2DF4 mov eax, esp
    W32(c.eax, c.ecx);  // 005C2DF6 mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005C2DFD);  // 005C2DF8 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2DFD mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2E02 add esp, 0x08
    if (c.eax != 0) {  // 005C2E07 jz 0x005C2E0E
        c.ecx = c.eax + 0x4u;  // 005C2E09 lea ecx, [eax+0x04]
        goto loc_005C2E10;  // 005C2E0C jmp 0x005C2E10
    }
    c.ecx = 0u;  // 005C2E0E xor ecx, ecx
loc_005C2E10:
    Push(c, c.ecx);  // 005C2E10 push ecx
    c.eax = c.esp;  // 005C2E11 mov eax, esp
    W32(c.eax, 0x4u);  // 005C2E13 mov dword ptr [eax], 0x04
    c.edx = R32(c.ecx);  // 005C2E19 mov edx, [ecx]
    Push(c, c.ecx);  // 005C2E1B push ecx
    c.eax = c.esp;  // 005C2E1C mov eax, esp
    W32(c.eax, c.edx);  // 005C2E1E mov [eax], edx
    CallAt(c, 0x005BCA20, 0x005C2E25);  // 005C2E20 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2E25 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2E2A add esp, 0x08
    if (c.eax != 0) {  // 005C2E2F jz 0x005C2E36
        c.ecx = c.eax + 0x4u;  // 005C2E31 lea ecx, [eax+0x04]
        goto loc_005C2E38;  // 005C2E34 jmp 0x005C2E38
    }
    c.ecx = 0u;  // 005C2E36 xor ecx, ecx
loc_005C2E38:
    Push(c, c.ecx);  // 005C2E38 push ecx
    c.eax = c.esp;  // 005C2E39 mov eax, esp
    W32(c.eax, 0x5u);  // 005C2E3B mov dword ptr [eax], 0x05
    Push(c, c.ecx);  // 005C2E41 push ecx
    c.ecx = R32(c.ecx);  // 005C2E42 mov ecx, [ecx]
    c.eax = c.esp;  // 005C2E44 mov eax, esp
    W32(c.eax, c.ecx);  // 005C2E46 mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005C2E4D);  // 005C2E48 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2E4D mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2E52 add esp, 0x08
    if (c.eax != 0) {  // 005C2E57 jz 0x005C2E5E
        c.ecx = c.eax + 0x4u;  // 005C2E59 lea ecx, [eax+0x04]
        goto loc_005C2E60;  // 005C2E5C jmp 0x005C2E60
    }
    c.ecx = 0u;  // 005C2E5E xor ecx, ecx
loc_005C2E60:
    Push(c, c.ecx);  // 005C2E60 push ecx
    c.eax = c.esp;  // 005C2E61 mov eax, esp
    W32(c.eax, 0x6u);  // 005C2E63 mov dword ptr [eax], 0x06
    c.edx = R32(c.ecx);  // 005C2E69 mov edx, [ecx]
    Push(c, c.ecx);  // 005C2E6B push ecx
    c.eax = c.esp;  // 005C2E6C mov eax, esp
    W32(c.eax, c.edx);  // 005C2E6E mov [eax], edx
    CallAt(c, 0x005BCA20, 0x005C2E75);  // 005C2E70 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2E75 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2E7A add esp, 0x08
    if (c.eax != 0) {  // 005C2E7F jz 0x005C2E86
        c.ecx = c.eax + 0x4u;  // 005C2E81 lea ecx, [eax+0x04]
        goto loc_005C2E88;  // 005C2E84 jmp 0x005C2E88
    }
    c.ecx = 0u;  // 005C2E86 xor ecx, ecx
loc_005C2E88:
    Push(c, c.ecx);  // 005C2E88 push ecx
    c.eax = c.esp;  // 005C2E89 mov eax, esp
    W32(c.eax, 0x7u);  // 005C2E8B mov dword ptr [eax], 0x07
    Push(c, c.ecx);  // 005C2E91 push ecx
    c.ecx = R32(c.ecx);  // 005C2E92 mov ecx, [ecx]
    c.eax = c.esp;  // 005C2E94 mov eax, esp
    W32(c.eax, c.ecx);  // 005C2E96 mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005C2E9D);  // 005C2E98 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2E9D mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2EA2 add esp, 0x08
    if (c.eax != 0) {  // 005C2EA7 jz 0x005C2EAE
        c.ecx = c.eax + 0x4u;  // 005C2EA9 lea ecx, [eax+0x04]
        goto loc_005C2EB0;  // 005C2EAC jmp 0x005C2EB0
    }
    c.ecx = 0u;  // 005C2EAE xor ecx, ecx
loc_005C2EB0:
    Push(c, c.ecx);  // 005C2EB0 push ecx
    c.eax = c.esp;  // 005C2EB1 mov eax, esp
    W32(c.eax, 0x8u);  // 005C2EB3 mov dword ptr [eax], 0x08
    c.edx = R32(c.ecx);  // 005C2EB9 mov edx, [ecx]
    Push(c, c.ecx);  // 005C2EBB push ecx
    c.eax = c.esp;  // 005C2EBC mov eax, esp
    W32(c.eax, c.edx);  // 005C2EBE mov [eax], edx
    CallAt(c, 0x005BCA20, 0x005C2EC5);  // 005C2EC0 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2EC5 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2ECA add esp, 0x08
    if (c.eax != 0) {  // 005C2ECF jz 0x005C2ED6
        c.eax = c.eax + 0x4u;  // 005C2ED1 add eax, 0x04
        goto loc_005C2ED8;  // 005C2ED4 jmp 0x005C2ED8
    }
    c.eax = 0u;  // 005C2ED6 xor eax, eax
loc_005C2ED8:
    Push(c, c.ecx);  // 005C2ED8 push ecx
    c.ecx = c.esp;  // 005C2ED9 mov ecx, esp
    W32(c.ecx, 0x9u);  // 005C2EDB mov dword ptr [ecx], 0x09
    c.eax = R32(c.eax);  // 005C2EE1 mov eax, [eax]
    Push(c, c.ecx);  // 005C2EE3 push ecx
    c.ecx = c.esp;  // 005C2EE4 mov ecx, esp
    W32(c.ecx, c.eax);  // 005C2EE6 mov [ecx], eax
    CallAt(c, 0x005BCA20, 0x005C2EED);  // 005C2EE8 call 0x005BCA20
    c.esp = c.esp + 0x8u;  // 005C2EED add esp, 0x08
    return Ret(c);  // 005C2EF0 ret
loc_005C2EF1:
    c.eax = R32(0x921EBCu);  // 005C2EF1 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005C2EF8 jz 0x005C2EFF
        c.ecx = c.eax + 0x4u;  // 005C2EFA lea ecx, [eax+0x04]
        goto loc_005C2F01;  // 005C2EFD jmp 0x005C2F01
    }
    c.ecx = 0u;  // 005C2EFF xor ecx, ecx
loc_005C2F01:
    Push(c, c.ecx);  // 005C2F01 push ecx
    c.eax = c.esp;  // 005C2F02 mov eax, esp
    W32(c.eax, 0x1u);  // 005C2F04 mov dword ptr [eax], 0x01
    Push(c, c.ecx);  // 005C2F0A push ecx
    c.ecx = R32(c.ecx);  // 005C2F0B mov ecx, [ecx]
    c.eax = c.esp;  // 005C2F0D mov eax, esp
    W32(c.eax, c.ecx);  // 005C2F0F mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005C2F16);  // 005C2F11 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2F16 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2F1B add esp, 0x08
    if (c.eax != 0) {  // 005C2F20 jz 0x005C2F27
        c.ecx = c.eax + 0x4u;  // 005C2F22 lea ecx, [eax+0x04]
        goto loc_005C2F29;  // 005C2F25 jmp 0x005C2F29
    }
    c.ecx = 0u;  // 005C2F27 xor ecx, ecx
loc_005C2F29:
    Push(c, c.ecx);  // 005C2F29 push ecx
    c.eax = c.esp;  // 005C2F2A mov eax, esp
    W32(c.eax, 0x2u);  // 005C2F2C mov dword ptr [eax], 0x02
    c.edx = R32(c.ecx);  // 005C2F32 mov edx, [ecx]
    Push(c, c.ecx);  // 005C2F34 push ecx
    c.eax = c.esp;  // 005C2F35 mov eax, esp
    W32(c.eax, c.edx);  // 005C2F37 mov [eax], edx
    CallAt(c, 0x005BCA20, 0x005C2F3E);  // 005C2F39 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2F3E mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2F43 add esp, 0x08
    if (c.eax != 0) {  // 005C2F48 jz 0x005C2F4F
        c.ecx = c.eax + 0x4u;  // 005C2F4A lea ecx, [eax+0x04]
        goto loc_005C2F51;  // 005C2F4D jmp 0x005C2F51
    }
    c.ecx = 0u;  // 005C2F4F xor ecx, ecx
loc_005C2F51:
    Push(c, c.ecx);  // 005C2F51 push ecx
    c.eax = c.esp;  // 005C2F52 mov eax, esp
    W32(c.eax, 0x3u);  // 005C2F54 mov dword ptr [eax], 0x03
    Push(c, c.ecx);  // 005C2F5A push ecx
    c.ecx = R32(c.ecx);  // 005C2F5B mov ecx, [ecx]
    c.eax = c.esp;  // 005C2F5D mov eax, esp
    W32(c.eax, c.ecx);  // 005C2F5F mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005C2F66);  // 005C2F61 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2F66 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2F6B add esp, 0x08
    if (c.eax != 0) {  // 005C2F70 jz 0x005C2F77
        c.ecx = c.eax + 0x4u;  // 005C2F72 lea ecx, [eax+0x04]
        goto loc_005C2F79;  // 005C2F75 jmp 0x005C2F79
    }
    c.ecx = 0u;  // 005C2F77 xor ecx, ecx
loc_005C2F79:
    Push(c, c.ecx);  // 005C2F79 push ecx
    c.eax = c.esp;  // 005C2F7A mov eax, esp
    W32(c.eax, 0x4u);  // 005C2F7C mov dword ptr [eax], 0x04
    c.edx = R32(c.ecx);  // 005C2F82 mov edx, [ecx]
    Push(c, c.ecx);  // 005C2F84 push ecx
    c.eax = c.esp;  // 005C2F85 mov eax, esp
    W32(c.eax, c.edx);  // 005C2F87 mov [eax], edx
    CallAt(c, 0x005BCA20, 0x005C2F8E);  // 005C2F89 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2F8E mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2F93 add esp, 0x08
    if (c.eax != 0) {  // 005C2F98 jz 0x005C2F9F
        c.ecx = c.eax + 0x4u;  // 005C2F9A lea ecx, [eax+0x04]
        goto loc_005C2FA1;  // 005C2F9D jmp 0x005C2FA1
    }
    c.ecx = 0u;  // 005C2F9F xor ecx, ecx
loc_005C2FA1:
    Push(c, c.ecx);  // 005C2FA1 push ecx
    c.eax = c.esp;  // 005C2FA2 mov eax, esp
    W32(c.eax, 0x5u);  // 005C2FA4 mov dword ptr [eax], 0x05
    Push(c, c.ecx);  // 005C2FAA push ecx
    c.ecx = R32(c.ecx);  // 005C2FAB mov ecx, [ecx]
    c.eax = c.esp;  // 005C2FAD mov eax, esp
    W32(c.eax, c.ecx);  // 005C2FAF mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005C2FB6);  // 005C2FB1 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2FB6 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2FBB add esp, 0x08
    if (c.eax != 0) {  // 005C2FC0 jz 0x005C2FC7
        c.ecx = c.eax + 0x4u;  // 005C2FC2 lea ecx, [eax+0x04]
        goto loc_005C2FC9;  // 005C2FC5 jmp 0x005C2FC9
    }
    c.ecx = 0u;  // 005C2FC7 xor ecx, ecx
loc_005C2FC9:
    Push(c, c.ecx);  // 005C2FC9 push ecx
    c.eax = c.esp;  // 005C2FCA mov eax, esp
    W32(c.eax, 0x6u);  // 005C2FCC mov dword ptr [eax], 0x06
    c.edx = R32(c.ecx);  // 005C2FD2 mov edx, [ecx]
    Push(c, c.ecx);  // 005C2FD4 push ecx
    c.eax = c.esp;  // 005C2FD5 mov eax, esp
    W32(c.eax, c.edx);  // 005C2FD7 mov [eax], edx
    CallAt(c, 0x005BCA20, 0x005C2FDE);  // 005C2FD9 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C2FDE mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C2FE3 add esp, 0x08
    if (c.eax != 0) {  // 005C2FE8 jz 0x005C2FEF
        c.ecx = c.eax + 0x4u;  // 005C2FEA lea ecx, [eax+0x04]
        goto loc_005C2FF1;  // 005C2FED jmp 0x005C2FF1
    }
    c.ecx = 0u;  // 005C2FEF xor ecx, ecx
loc_005C2FF1:
    Push(c, c.ecx);  // 005C2FF1 push ecx
    c.eax = c.esp;  // 005C2FF2 mov eax, esp
    W32(c.eax, 0x7u);  // 005C2FF4 mov dword ptr [eax], 0x07
    Push(c, c.ecx);  // 005C2FFA push ecx
    c.ecx = R32(c.ecx);  // 005C2FFB mov ecx, [ecx]
    c.eax = c.esp;  // 005C2FFD mov eax, esp
    W32(c.eax, c.ecx);  // 005C2FFF mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005C3006);  // 005C3001 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C3006 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C300B add esp, 0x08
    if (c.eax != 0) {  // 005C3010 jz 0x005C3017
        c.ecx = c.eax + 0x4u;  // 005C3012 lea ecx, [eax+0x04]
        goto loc_005C3019;  // 005C3015 jmp 0x005C3019
    }
    c.ecx = 0u;  // 005C3017 xor ecx, ecx
loc_005C3019:
    Push(c, c.ecx);  // 005C3019 push ecx
    c.eax = c.esp;  // 005C301A mov eax, esp
    W32(c.eax, 0x8u);  // 005C301C mov dword ptr [eax], 0x08
    c.edx = R32(c.ecx);  // 005C3022 mov edx, [ecx]
    Push(c, c.ecx);  // 005C3024 push ecx
    c.eax = c.esp;  // 005C3025 mov eax, esp
    W32(c.eax, c.edx);  // 005C3027 mov [eax], edx
    CallAt(c, 0x005BCA20, 0x005C302E);  // 005C3029 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C302E mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C3033 add esp, 0x08
    if (c.eax != 0) {  // 005C3038 jz 0x005C303F
        c.ecx = c.eax + 0x4u;  // 005C303A lea ecx, [eax+0x04]
        goto loc_005C3041;  // 005C303D jmp 0x005C3041
    }
    c.ecx = 0u;  // 005C303F xor ecx, ecx
loc_005C3041:
    Push(c, c.ecx);  // 005C3041 push ecx
    c.eax = c.esp;  // 005C3042 mov eax, esp
    W32(c.eax, 0x9u);  // 005C3044 mov dword ptr [eax], 0x09
    Push(c, c.ecx);  // 005C304A push ecx
    c.ecx = R32(c.ecx);  // 005C304B mov ecx, [ecx]
    c.eax = c.esp;  // 005C304D mov eax, esp
    W32(c.eax, c.ecx);  // 005C304F mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005C3056);  // 005C3051 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C3056 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C305B add esp, 0x08
    if (c.eax != 0) {  // 005C3060 jz 0x005C3067
        c.ecx = c.eax + 0x4u;  // 005C3062 lea ecx, [eax+0x04]
        goto loc_005C3069;  // 005C3065 jmp 0x005C3069
    }
    c.ecx = 0u;  // 005C3067 xor ecx, ecx
loc_005C3069:
    Push(c, c.ecx);  // 005C3069 push ecx
    c.eax = c.esp;  // 005C306A mov eax, esp
    W32(c.eax, 0xAu);  // 005C306C mov dword ptr [eax], 0x0A
    c.edx = R32(c.ecx);  // 005C3072 mov edx, [ecx]
    Push(c, c.ecx);  // 005C3074 push ecx
    c.eax = c.esp;  // 005C3075 mov eax, esp
    W32(c.eax, c.edx);  // 005C3077 mov [eax], edx
    CallAt(c, 0x005BCA20, 0x005C307E);  // 005C3079 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C307E mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C3083 add esp, 0x08
    if (c.eax != 0) {  // 005C3088 jz 0x005C308F
        c.ecx = c.eax + 0x4u;  // 005C308A lea ecx, [eax+0x04]
        goto loc_005C3091;  // 005C308D jmp 0x005C3091
    }
    c.ecx = 0u;  // 005C308F xor ecx, ecx
loc_005C3091:
    Push(c, c.ecx);  // 005C3091 push ecx
    c.eax = c.esp;  // 005C3092 mov eax, esp
    W32(c.eax, 0xBu);  // 005C3094 mov dword ptr [eax], 0x0B
    Push(c, c.ecx);  // 005C309A push ecx
    c.ecx = R32(c.ecx);  // 005C309B mov ecx, [ecx]
    c.eax = c.esp;  // 005C309D mov eax, esp
    W32(c.eax, c.ecx);  // 005C309F mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005C30A6);  // 005C30A1 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005C30A6 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C30AB add esp, 0x08
    if (c.eax != 0) {  // 005C30B0 jz 0x005C30B7
        c.eax = c.eax + 0x4u;  // 005C30B2 add eax, 0x04
        goto loc_005C30B9;  // 005C30B5 jmp 0x005C30B9
    }
    c.eax = 0u;  // 005C30B7 xor eax, eax
loc_005C30B9:
    Push(c, c.ecx);  // 005C30B9 push ecx
    c.ecx = c.esp;  // 005C30BA mov ecx, esp
    W32(c.ecx, 0xCu);  // 005C30BC mov dword ptr [ecx], 0x0C
    c.edx = R32(c.eax);  // 005C30C2 mov edx, [eax]
    Push(c, c.ecx);  // 005C30C4 push ecx
    c.ecx = c.esp;  // 005C30C5 mov ecx, esp
    W32(c.ecx, c.edx);  // 005C30C7 mov [ecx], edx
    CallAt(c, 0x005BCA20, 0x005C30CE);  // 005C30C9 call 0x005BCA20
    c.esp = c.esp + 0x8u;  // 005C30CE add esp, 0x08
loc_005C30D1:
    return Ret(c);  // 005C30D1 ret
}

// BroLvl_gela_Event2bIgc_WaitTillLoop_5CB9F0 (005CB9F0): the texts gela_e2b, targetname, nod_event02_igc_saunders_end, nod_event02_igc_saunders_splode, nod_event02_igc_blackburn_splode, explosion, artillery_sand, script_origin, stop magic bullet shield; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, DynArray_Resize, Scr_WaitFrames, Scr_Wait, ScrWait_NotifyName, BroScr_DeathPhysicsLaunchNoForce, Scr_HashName, BroLvl_gela_BazookaPickup; the script interface's 0x922A30, 0x922A34, 0x9221CC, 0x922688, 0x922DF4, 0x9223A0, 0x9221DC, 0x922B20, 0x9222F0, 0x922210, 0x9221A4, 0x922B90, 0x922558; a loop; an SEH frame
void BroLvl_gela_Event2bIgc_WaitTillLoop_5CB9F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005CB9F0 push 0xFFFFFFFF
    Push(c, 0x34FE79u);  // 005CB9F2 push 0x34FE79
    c.eax = R32(c.fs_base);  // 005CB9F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CB9FD push eax
    W32(c.fs_base, c.esp);  // 005CB9FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 005CBA05 sub esp, 0x40
    Push(c, c.ebx);  // 005CBA08 push ebx
    Push(c, c.ebp);  // 005CBA09 push ebp
    Push(c, c.esi);  // 005CBA0A push esi
    Push(c, c.edi);  // 005CBA0B push edi
    Push(c, 0x80A8C4u);  // 005CBA0C push 0x80A8C4
    c.ecx = c.esp + 0x18u;  // 005CBA11 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CBA1A);  // 005CBA15 call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 005CBA1A mov eax, [esp+0x14]
    c.ebp = 0u;  // 005CBA1E xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x58u, c.ebp);  // 005CBA22 mov [esp+0x58], ebp
    if (ua != ub) {  // 005CBA26 jz 0x005CBA2D
        c.eax = c.eax + 0x6u;  // 005CBA28 add eax, 0x06
        goto loc_005CBA2F;  // 005CBA2B jmp 0x005CBA2F
    }
    c.eax = 0u;  // 005CBA2D xor eax, eax
loc_005CBA2F:
    Push(c, 0x1u);  // 005CBA2F push 0x01
    Push(c, 0x3F4CCCCDu);  // 005CBA31 push 0x3F4CCCCD
    Push(c, 0x3F000000u);  // 005CBA36 push 0x3F000000
    Push(c, 0xD493D0CFu);  // 005CBA3B push 0xD493D0CF
    Push(c, c.eax);  // 005CBA40 push eax
    CallAt(c, R32(0x922A30u), 0x005CBA47);  // 005CBA41 call [0x00922A30]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005CBA47 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005CBA4A add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005CBA4D lea ecx, [esp+0x14]
    c.esi = c.eax;  // 005CBA51 mov esi, eax
    W32(c.esp + 0x58u, c.edi);  // 005CBA53 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x005CBA5C);  // 005CBA57 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005CBA5C mov eax, [0x00921EBC]
    if (c.eax != c.ebp) {  // 005CBA63 jz 0x005CBA6A
        c.ecx = c.eax + 0x4u;  // 005CBA65 lea ecx, [eax+0x04]
        goto loc_005CBA6C;  // 005CBA68 jmp 0x005CBA6C
    }
    c.ecx = 0u;  // 005CBA6A xor ecx, ecx
loc_005CBA6C:
    c.eax = 0xD493D0CFu;  // 005CBA6C mov eax, 0xD493D0CF
    Push(c, c.eax);  // 005CBA71 push eax
    Push(c, c.ecx);  // 005CBA72 push ecx
    c.ecx = R32(c.ecx);  // 005CBA73 mov ecx, [ecx]
    c.eax = c.esp;  // 005CBA75 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005CBA77 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 005CBA7B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CBA82);  // 005CBA7D call 0x0011E570
    Push(c, c.ebp);  // 005CBA82 push ebp
    Push(c, 0x2FFCD87u);  // 005CBA83 push 0x2FFCD87
    Push(c, c.esi);  // 005CBA88 push esi
    CallAt(c, R32(0x922A34u), 0x005CBA8F);  // 005CBA89 call [0x00922A34]
    c.ecx = R32(0x921EBCu);  // 005CBA8F mov ecx, [0x00921EBC]
    c.esp = c.esp + 0x14u;  // 005CBA95 add esp, 0x14
    if (c.ecx != c.ebp) {  // 005CBA9A jz 0x005CBAA1
        c.ecx = c.ecx + 0x4u;  // 005CBA9C add ecx, 0x04
        goto loc_005CBAA3;  // 005CBA9F jmp 0x005CBAA3
    }
    c.ecx = 0u;  // 005CBAA1 xor ecx, ecx
loc_005CBAA3:
    c.edx = R32(c.ecx);  // 005CBAA3 mov edx, [ecx]
    c.eax = 0x2FFCD87u;  // 005CBAA5 mov eax, 0x2FFCD87
    Push(c, c.eax);  // 005CBAAA push eax
    Push(c, c.ecx);  // 005CBAAB push ecx
    c.eax = c.esp;  // 005CBAAC mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005CBAAE mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 005CBAB2 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005CBAB9);  // 005CBAB4 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CBAB9 add esp, 0x08
    Push(c, 0x82DDA8u);  // 005CBABC push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 005CBAC1 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005CBACA);  // 005CBAC5 call 0x0011EB50
    Push(c, 0x80A8A4u);  // 005CBACA push 0x80A8A4
    c.ecx = c.esp + 0x1Cu;  // 005CBACF lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, 0x1u);  // 005CBAD3 mov dword ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011EB50, 0x005CBAE0);  // 005CBADB call 0x0011EB50
    Push(c, c.ebp);  // 005CBAE0 push ebp
    Push(c, c.ebp);  // 005CBAE1 push ebp
    c.eax = c.esp + 0x24u;  // 005CBAE2 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005CBAE6 push eax
    c.ecx = c.esp + 0x24u;  // 005CBAE7 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005CBAEB push ecx
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 005CBAEC mov byte ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9221CCu), 0x005CBAF7);  // 005CBAF1 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005CBAF7 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 005CBAFC mov [esp+0x14], eax
    if (ua == ub) {  // 005CBB00 jnz 0x005CBB06
        W32(c.esp + 0x14u, c.ebp);  // 005CBB02 mov [esp+0x14], ebp
    }
    c.esi = R32(0x921EBCu);  // 005CBB06 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x878u);  // 005CBB0C mov eax, [esi+0x878]
    c.esi = c.esi + 0x870u;  // 005CBB12 add esi, 0x870
    if (c.eax <= c.ebp) {  // 005CBB1A jnbe 0x005CBB27
        Push(c, 0x4u);  // 005CBB1C push 0x04
        Push(c, 0x1u);  // 005CBB1E push 0x01
        c.ecx = c.esi;  // 005CBB20 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CBB27);  // 005CBB22 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005CBB27 mov esi, [esi]
    c.eax = R32(c.esi);  // 005CBB29 mov eax, [esi]
    c.edx = c.esp + 0x14u;  // 005CBB2B lea edx, [esp+0x14]
    Push(c, c.edx);  // 005CBB2F push edx
    Push(c, c.eax);  // 005CBB30 push eax
    CallAt(c, R32(0x922688u), 0x005CBB37);  // 005CBB31 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005CBB37 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 005CBB3A lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 005CBB3E mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x005CBB48);  // 005CBB43 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005CBB48 lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.edi);  // 005CBB4C mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x005CBB55);  // 005CBB50 call 0x0011D640
    c.ebx = 0x3u;  // 005CBB55 mov ebx, 0x03
    Push(c, c.ebx);  // 005CBB5A push ebx
    CallAt(c, 0x0011E540, 0x005CBB60);  // 005CBB5B call 0x0011E540
    c.eax = R32(0x921EBCu);  // 005CBB60 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x878u);  // 005CBB65 mov ecx, [eax+0x878]
    c.edx = 0u;  // 005CBB6B xor edx, edx
    c.esp = c.esp + 0x4u;  // 005CBB6D add esp, 0x04
    c.esi = 0u;  // 005CBB70 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005CBB74 setnle dl
    c.ecx = c.edx;  // 005CBB77 mov ecx, edx
    if (c.ecx == 0) goto loc_005CBBD0;  // 005CBB7B jz 0x005CBBD0
    c.ecx = c.ecx;  // 005CBB7D lea ecx, [ecx]
loc_005CBB80:
    c.edi = c.eax + 0x870u;  // 005CBB80 lea edi, [eax+0x870]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005CBB89 jnb 0x005CBB92
        c.eax = R32(c.edi);  // 005CBB8B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005CBB8D lea eax, [eax+esi*4]
        goto loc_005CBBA6;  // 005CBB90 jmp 0x005CBBA6
    }
    c.eax = c.esi + 0x1u;  // 005CBB92 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005CBB95 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005CBB98 push ecx
    Push(c, c.eax);  // 005CBB99 push eax
    c.ecx = c.edi;  // 005CBB9A mov ecx, edi
    CallAt(c, 0x00015A90, 0x005CBBA1);  // 005CBB9C call 0x00015A90
    c.edx = R32(c.edi);  // 005CBBA1 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005CBBA3 lea eax, [edx+esi*4]
loc_005CBBA6:
    c.eax = R32(c.eax);  // 005CBBA6 mov eax, [eax]
    Push(c, 0x40800000u);  // 005CBBA8 push 0x40800000
    Push(c, c.eax);  // 005CBBAD push eax
    CallAt(c, R32(0x922DF4u), 0x005CBBB4);  // 005CBBAE call [0x00922DF4]
    c.eax = R32(0x921EBCu);  // 005CBBB4 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x878u);  // 005CBBB9 mov ecx, [eax+0x878]
    c.esp = c.esp + 0x8u;  // 005CBBBF add esp, 0x08
    c.edx = 0u;  // 005CBBC2 xor edx, edx
    c.esi = c.esi + 1u;  // 005CBBC4 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005CBBC7 setl dl
    c.ecx = c.edx;  // 005CBBCA mov ecx, edx
    if (c.ecx != 0) goto loc_005CBB80;  // 005CBBCE jnz 0x005CBB80
loc_005CBBD0:
    Push(c, 0x0u);  // 005CBBD0 push 0x00
    CallAt(c, 0x0011E540, 0x005CBBD7);  // 005CBBD2 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005CBBD7 add esp, 0x04
    Push(c, 0x82DDA8u);  // 005CBBDA push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 005CBBDF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005CBBE8);  // 005CBBE3 call 0x0011EB50
    Push(c, 0x80A884u);  // 005CBBE8 push 0x80A884
    c.ecx = c.esp + 0x20u;  // 005CBBED lea ecx, [esp+0x20]
    W32(c.esp + 0x5Cu, c.ebx);  // 005CBBF1 mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x005CBBFA);  // 005CBBF5 call 0x0011EB50
    Push(c, 0x0u);  // 005CBBFA push 0x00
    Push(c, 0x0u);  // 005CBBFC push 0x00
    c.eax = c.esp + 0x20u;  // 005CBBFE lea eax, [esp+0x20]
    Push(c, c.eax);  // 005CBC02 push eax
    c.ecx = c.esp + 0x28u;  // 005CBC03 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005CBC07 push ecx
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 005CBC08 mov byte ptr [esp+0x68], 0x04
    CallAt(c, R32(0x9221CCu), 0x005CBC13);  // 005CBC0D call [0x009221CC]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005CBC13 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005CBC16 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x10u, c.eax);  // 005CBC1B mov [esp+0x10], eax
    if (ua == ub) {  // 005CBC1F jnz 0x005CBC29
        W32(c.esp + 0x10u, 0x0u);  // 005CBC21 mov dword ptr [esp+0x10], 0x00
    }
    c.ecx = c.esp + 0x1Cu;  // 005CBC29 lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 005CBC2D mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x005CBC36);  // 005CBC31 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005CBC36 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.ebp);  // 005CBC3A mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x005CBC43);  // 005CBC3E call 0x0011D640
    c.esi = R32(0x921EBCu);  // 005CBC43 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x878u);  // 005CBC49 mov eax, [esi+0x878]
    c.esi = c.esi + 0x870u;  // 005CBC4F add esi, 0x870
    if (int32_t(c.eax) == 0) {  // 005CBC57 jnbe 0x005CBC64
        Push(c, 0x4u);  // 005CBC59 push 0x04
        Push(c, 0x1u);  // 005CBC5B push 0x01
        c.ecx = c.esi;  // 005CBC5D mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CBC64);  // 005CBC5F call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005CBC64 mov esi, [esi]
    c.eax = R32(c.esi);  // 005CBC66 mov eax, [esi]
    c.edx = c.esp + 0x10u;  // 005CBC68 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005CBC6C push edx
    Push(c, c.eax);  // 005CBC6D push eax
    CallAt(c, R32(0x922688u), 0x005CBC74);  // 005CBC6E call [0x00922688]
    Push(c, 0x3F000000u);  // 005CBC74 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005CBC7E);  // 005CBC79 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005CBC7E add esp, 0x0C
    Push(c, 0x82DDA8u);  // 005CBC81 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 005CBC86 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005CBC8F);  // 005CBC8A call 0x0011EB50
    Push(c, 0x80A860u);  // 005CBC8F push 0x80A860
    c.ecx = c.esp + 0x20u;  // 005CBC94 lea ecx, [esp+0x20]
    W32(c.esp + 0x5Cu, 0x5u);  // 005CBC98 mov dword ptr [esp+0x5C], 0x05
    CallAt(c, 0x0011EB50, 0x005CBCA5);  // 005CBCA0 call 0x0011EB50
    Push(c, 0x0u);  // 005CBCA5 push 0x00
    Push(c, 0x0u);  // 005CBCA7 push 0x00
    c.eax = c.esp + 0x20u;  // 005CBCA9 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005CBCAD push eax
    c.ecx = c.esp + 0x28u;  // 005CBCAE lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005CBCB2 push ecx
    W8(c.esp + 0x68u, uint8_t(0x6u));  // 005CBCB3 mov byte ptr [esp+0x68], 0x06
    CallAt(c, R32(0x9221CCu), 0x005CBCBE);  // 005CBCB8 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005CBCBE add esp, 0x10
    if (c.eax == c.ebp) {  // 005CBCC3 jnz 0x005CBCC7
        c.eax = 0u;  // 005CBCC5 xor eax, eax
    }
    c.ecx = c.esp + 0x1Cu;  // 005CBCC7 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 005CBCCB mov [esp+0x10], eax
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 005CBCCF mov byte ptr [esp+0x58], 0x05
    CallAt(c, 0x0011D640, 0x005CBCD9);  // 005CBCD4 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005CBCD9 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.ebp);  // 005CBCDD mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x005CBCE6);  // 005CBCE1 call 0x0011D640
    c.esi = R32(0x921EBCu);  // 005CBCE6 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x878u);  // 005CBCEC mov eax, [esi+0x878]
    c.esi = c.esi + 0x870u;  // 005CBCF2 add esi, 0x870
    c.ebx = 0x1u;  // 005CBCF8 mov ebx, 0x01
    if (c.eax <= c.ebx) {  // 005CBCFF jnbe 0x005CBD0C
        Push(c, 0x5u);  // 005CBD01 push 0x05
        Push(c, 0x2u);  // 005CBD03 push 0x02
        c.ecx = c.esi;  // 005CBD05 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CBD0C);  // 005CBD07 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005CBD0C mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 005CBD0E add eax, 0x04
    c.eax = R32(c.eax);  // 005CBD11 mov eax, [eax]
    c.edx = c.esp + 0x10u;  // 005CBD13 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005CBD17 push edx
    Push(c, c.eax);  // 005CBD18 push eax
    CallAt(c, R32(0x922688u), 0x005CBD1F);  // 005CBD19 call [0x00922688]
    c.eax = R32(0x921EBCu);  // 005CBD1F mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x878u);  // 005CBD24 mov ecx, [eax+0x878]
    c.edx = 0u;  // 005CBD2A xor edx, edx
    c.esp = c.esp + 0x8u;  // 005CBD2C add esp, 0x08
    c.esi = 0u;  // 005CBD2F xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005CBD33 setnle dl
    c.ecx = c.edx;  // 005CBD36 mov ecx, edx
    if (c.ecx == 0) goto loc_005CBD8F;  // 005CBD3A jz 0x005CBD8F
    c.esp = c.esp;  // 005CBD3C lea esp, [esp]
loc_005CBD40:
    c.edi = c.eax + 0x870u;  // 005CBD40 lea edi, [eax+0x870]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005CBD49 jnb 0x005CBD52
        c.eax = R32(c.edi);  // 005CBD4B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005CBD4D lea eax, [eax+esi*4]
        goto loc_005CBD66;  // 005CBD50 jmp 0x005CBD66
    }
    c.eax = c.esi + 0x1u;  // 005CBD52 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005CBD55 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005CBD58 push ecx
    Push(c, c.eax);  // 005CBD59 push eax
    c.ecx = c.edi;  // 005CBD5A mov ecx, edi
    CallAt(c, 0x00015A90, 0x005CBD61);  // 005CBD5C call 0x00015A90
    c.edx = R32(c.edi);  // 005CBD61 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005CBD63 lea eax, [edx+esi*4]
loc_005CBD66:
    c.eax = R32(c.eax);  // 005CBD66 mov eax, [eax]
    Push(c, 0x0u);  // 005CBD68 push 0x00
    Push(c, c.ebx);  // 005CBD6A push ebx
    Push(c, c.ebx);  // 005CBD6B push ebx
    Push(c, c.eax);  // 005CBD6C push eax
    CallAt(c, R32(0x9223A0u), 0x005CBD73);  // 005CBD6D call [0x009223A0]
    c.eax = R32(0x921EBCu);  // 005CBD73 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x878u);  // 005CBD78 mov ecx, [eax+0x878]
    c.esp = c.esp + 0x10u;  // 005CBD7E add esp, 0x10
    c.edx = 0u;  // 005CBD81 xor edx, edx
    c.esi = c.esi + 1u;  // 005CBD83 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005CBD86 setl dl
    c.ecx = c.edx;  // 005CBD89 mov ecx, edx
    if (c.ecx != 0) goto loc_005CBD40;  // 005CBD8D jnz 0x005CBD40
loc_005CBD8F:
    c.eax = R32(c.eax + 0x864u);  // 005CBD8F mov eax, [eax+0x864]
    Push(c, 0x83D2ACu);  // 005CBD95 push 0x83D2AC
    Push(c, c.ecx);  // 005CBD9A push ecx
    c.ecx = c.esp;  // 005CBD9B mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005CBD9D mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 005CBDA1 mov [ecx], eax
    CallAt(c, 0x0011E750, 0x005CBDA8);  // 005CBDA3 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005CBDA8 add esp, 0x08
    Push(c, 0x80A850u);  // 005CBDAB push 0x80A850
    c.ecx = c.esp + 0x20u;  // 005CBDB0 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005CBDB9);  // 005CBDB4 call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005CBDB9 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x878u);  // 005CBDBF mov eax, [esi+0x878]
    c.esi = c.esi + 0x870u;  // 005CBDC5 add esi, 0x870
    ua = c.eax;
    W32(c.esp + 0x58u, 0x7u);  // 005CBDCD mov dword ptr [esp+0x58], 0x07
    if (int32_t(ua) == 0) {  // 005CBDD5 jnbe 0x005CBDE1
        Push(c, 0x4u);  // 005CBDD7 push 0x04
        Push(c, c.ebx);  // 005CBDD9 push ebx
        c.ecx = c.esi;  // 005CBDDA mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CBDE1);  // 005CBDDC call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005CBDE1 mov esi, [esi]
    c.eax = R32(c.esi);  // 005CBDE3 mov eax, [esi]
    Push(c, 0x0u);  // 005CBDE5 push 0x00
    Push(c, 0x0u);  // 005CBDE7 push 0x00
    Push(c, 0x0u);  // 005CBDE9 push 0x00
    c.ecx = c.esp + 0x28u;  // 005CBDEB lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005CBDEF push ecx
    Push(c, c.eax);  // 005CBDF0 push eax
    CallAt(c, R32(0x9221DCu), 0x005CBDF7);  // 005CBDF1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005CBDF7 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005CBDFA lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.ebp);  // 005CBDFE mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x005CBE07);  // 005CBE02 call 0x0011D640
    Push(c, 0x80A850u);  // 005CBE07 push 0x80A850
    c.ecx = c.esp + 0x20u;  // 005CBE0C lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005CBE15);  // 005CBE10 call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005CBE15 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x878u);  // 005CBE1B mov eax, [esi+0x878]
    c.esi = c.esi + 0x870u;  // 005CBE21 add esi, 0x870
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x58u, 0x8u);  // 005CBE29 mov dword ptr [esp+0x58], 0x08
    if (ua <= ub) {  // 005CBE31 jnbe 0x005CBE3E
        Push(c, 0x5u);  // 005CBE33 push 0x05
        Push(c, 0x2u);  // 005CBE35 push 0x02
        c.ecx = c.esi;  // 005CBE37 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CBE3E);  // 005CBE39 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005CBE3E mov eax, [esi]
    Push(c, 0x0u);  // 005CBE40 push 0x00
    Push(c, 0x0u);  // 005CBE42 push 0x00
    c.eax = c.eax + 0x4u;  // 005CBE44 add eax, 0x04
    c.eax = R32(c.eax);  // 005CBE47 mov eax, [eax]
    Push(c, 0x0u);  // 005CBE49 push 0x00
    c.edx = c.esp + 0x28u;  // 005CBE4B lea edx, [esp+0x28]
    Push(c, c.edx);  // 005CBE4F push edx
    Push(c, c.eax);  // 005CBE50 push eax
    CallAt(c, R32(0x9221DCu), 0x005CBE57);  // 005CBE51 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005CBE57 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005CBE5A lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.ebp);  // 005CBE5E mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x005CBE67);  // 005CBE62 call 0x0011D640
    Push(c, 0x0u);  // 005CBE67 push 0x00
    CallAt(c, 0x0011E540, 0x005CBE6E);  // 005CBE69 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005CBE6E add esp, 0x04
    Push(c, 0x83AB88u);  // 005CBE71 push 0x83AB88
    c.ecx = c.esp + 0x20u;  // 005CBE76 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005CBE7F);  // 005CBE7A call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CBE7F mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005CBE84 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 005CBE8A push ecx
    c.edx = c.esp + 0x48u;  // 005CBE8B lea edx, [esp+0x48]
    Push(c, c.edx);  // 005CBE8F push edx
    W32(c.esp + 0x60u, 0x9u);  // 005CBE90 mov dword ptr [esp+0x60], 0x09
    CallAt(c, R32(0x922B20u), 0x005CBE9E);  // 005CBE98 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005CBE9E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005CBEA0 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005CBEA3 mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 005CBEA6 mov [esp+0x28], ecx
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 005CBEAA movss xmm2, dword ptr [esp+0x28]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83F11Cu));  // 005CBEB0 addss xmm2, [0x0083F11C]
    W32(c.esp + 0x2Cu, c.edx);  // 005CBEB8 mov [esp+0x2C], edx
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 005CBEBC movss xmm1, dword ptr [esp+0x2C]
    Push(c, 0x0u);  // 005CBEC2 push 0x00
    c.ecx = c.esp + 0x38u;  // 005CBEC4 lea ecx, [esp+0x38]
    W32(c.esp + 0x34u, c.eax);  // 005CBEC8 mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 005CBECC movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 005CBED2 addss xmm0, [0x0083EB9C]
    Push(c, c.ecx);  // 005CBEDA push ecx
    c.edx = c.esp + 0x2Cu;  // 005CBEDB lea edx, [esp+0x2C]
    Push(c, c.edx);  // 005CBEDF push edx
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 005CBEE0 movss [esp+0x40], xmm2
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 005CBEE6 movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005CBEEC movss [esp+0x48], xmm0
    CallAt(c, R32(0x9222F0u), 0x005CBEF8);  // 005CBEF2 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005CBEF8 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005CBEFB lea ecx, [esp+0x1C]
    c.ebp = c.eax;  // 005CBEFF mov ebp, eax
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 005CBF01 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005CBF0E);  // 005CBF09 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005CBF0E mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x878u);  // 005CBF13 mov eax, [eax+0x878]
    c.ecx = 0u;  // 005CBF19 xor ecx, ecx
    c.esi = 0u;  // 005CBF1B xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005CBF1F setnle cl
    c.eax = c.ecx;  // 005CBF22 mov eax, ecx
    if (c.eax == 0) goto loc_005CBF98;  // 005CBF26 jz 0x005CBF98
    LoadSS(c, 0, R32(0x83ED04u));  // 005CBF28 movss xmm0, dword ptr [0x0083ED04]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005CBF30 movss [esp+0x1C], xmm0
    c.ebx = R32(c.esp + 0x1Cu);  // 005CBF36 mov ebx, [esp+0x1C]
    c.ebx = c.ebx;  // 005CBF3A lea ebx, [ebx]
loc_005CBF40:
    Push(c, c.ebx);  // 005CBF40 push ebx
    Push(c, c.ecx);  // 005CBF41 push ecx
    c.eax = c.esp;  // 005CBF42 mov eax, esp
    W32(c.eax, c.ebp);  // 005CBF44 mov [eax], ebp
    c.edi = R32(0x921EBCu);  // 005CBF46 mov edi, [0x00921EBC]
    c.eax = R32(c.edi + 0x878u);  // 005CBF4C mov eax, [edi+0x878]
    c.edi = c.edi + 0x870u;  // 005CBF52 add edi, 0x870
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x24u, c.esp);  // 005CBF5A mov [esp+0x24], esp
    if (ua >= ub) {  // 005CBF5E jb 0x005CBF6F
        c.eax = c.esi + 0x1u;  // 005CBF60 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 005CBF63 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005CBF66 push ecx
        Push(c, c.eax);  // 005CBF67 push eax
        c.ecx = c.edi;  // 005CBF68 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005CBF6F);  // 005CBF6A call 0x00015A90
    }
    c.edx = R32(c.edi);  // 005CBF6F mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005CBF71 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 005CBF74 mov eax, [eax]
    Push(c, c.ecx);  // 005CBF76 push ecx
    c.ecx = c.esp;  // 005CBF77 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005CBF79 mov [esp+0x28], esp
    W32(c.ecx, c.eax);  // 005CBF7D mov [ecx], eax
    CallAt(c, 0x001285E0, 0x005CBF84);  // 005CBF7F call 0x001285E0
    c.ecx = R32(0x921EBCu);  // 005CBF84 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x878u);  // 005CBF8A mov eax, [ecx+0x878]
    c.esp = c.esp + 0xCu;  // 005CBF90 add esp, 0x0C
    c.esi = c.esi + 1u;  // 005CBF93 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_005CBF40;  // 005CBF96 jl 0x005CBF40
loc_005CBF98:
    Push(c, 0x0u);  // 005CBF98 push 0x00
    CallAt(c, 0x0011E540, 0x005CBF9F);  // 005CBF9A call 0x0011E540
    c.eax = R32(0x921EBCu);  // 005CBF9F mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x878u);  // 005CBFA4 mov ecx, [eax+0x878]
    c.esp = c.esp + 0x4u;  // 005CBFAA add esp, 0x04
    if (int32_t(c.ecx) <= 0) goto loc_005CC04E;  // 005CBFAF jle 0x005CC04E
    c.ebp = 0u;  // 005CBFB5 xor ebp, ebp
    c.edi = 0x1u;  // 005CBFB7 mov edi, 0x01
    c.esp = c.esp;  // 005CBFBC lea esp, [esp]
loc_005CBFC0:
    c.esi = c.eax + 0x870u;  // 005CBFC0 lea esi, [eax+0x870]
    c.eax = R32(c.esi + 0x8u);  // 005CBFC6 mov eax, [esi+0x08]
    c.ebx = c.edi - 0x1u;  // 005CBFC9 lea ebx, [edi-0x01]
    if (c.ebx >= c.eax) {  // 005CBFCE jb 0x005CBFDC
        c.edx = c.edi + 0x3u;  // 005CBFD0 lea edx, [edi+0x03]
        Push(c, c.edx);  // 005CBFD3 push edx
        Push(c, c.edi);  // 005CBFD4 push edi
        c.ecx = c.esi;  // 005CBFD5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CBFDC);  // 005CBFD7 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005CBFDC mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 005CBFDE add eax, ebp
    c.eax = R32(c.eax);  // 005CBFE0 mov eax, [eax]
    Push(c, c.eax);  // 005CBFE2 push eax
    CallAt(c, R32(0x922210u), 0x005CBFE9);  // 005CBFE3 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005CBFE9 add esp, 0x04
    if (c.eax != 0) {  // 005CBFEE jz 0x005CC034
        c.esi = R32(0x921EBCu);  // 005CBFF0 mov esi, [0x00921EBC]
        c.eax = R32(c.esi + 0x878u);  // 005CBFF6 mov eax, [esi+0x878]
        c.esi = c.esi + 0x870u;  // 005CBFFC add esi, 0x870
        if (c.ebx >= c.eax) {  // 005CC004 jb 0x005CC012
            c.eax = c.edi + 0x3u;  // 005CC006 lea eax, [edi+0x03]
            Push(c, c.eax);  // 005CC009 push eax
            Push(c, c.edi);  // 005CC00A push edi
            c.ecx = c.esi;  // 005CC00B mov ecx, esi
            CallAt(c, 0x00015A90, 0x005CC012);  // 005CC00D call 0x00015A90
        }
        c.esi = R32(c.esi);  // 005CC012 mov esi, [esi]
        c.ecx = c.esp + 0x1Cu;  // 005CC014 lea ecx, [esp+0x1C]
        Push(c, 0x7F64F4u);  // 005CC018 push 0x7F64F4
        Push(c, c.ecx);  // 005CC01D push ecx
        c.esi = c.esi + c.ebp;  // 005CC01E add esi, ebp
        CallAt(c, 0x0011D890, 0x005CC025);  // 005CC020 call 0x0011D890
        c.edx = R32(c.eax);  // 005CC025 mov edx, [eax]
        c.eax = R32(c.esi);  // 005CC027 mov eax, [esi]
        Push(c, c.edx);  // 005CC029 push edx
        Push(c, c.eax);  // 005CC02A push eax
        CallAt(c, R32(0x9221A4u), 0x005CC031);  // 005CC02B call [0x009221A4]
        c.esp = c.esp + 0x10u;  // 005CC031 add esp, 0x10
    }
    c.eax = R32(0x921EBCu);  // 005CC034 mov eax, [0x00921EBC]
    c.edx = R32(c.eax + 0x878u);  // 005CC039 mov edx, [eax+0x878]
    c.edi = c.edi + 1u;  // 005CC03F inc edi
    c.ecx = c.edi - 0x1u;  // 005CC040 lea ecx, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 005CC043 add ebp, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_005CBFC0;  // 005CC048 jl 0x005CBFC0
loc_005CC04E:
    Push(c, 0x0u);  // 005CC04E push 0x00
    CallAt(c, 0x0011E540, 0x005CC055);  // 005CC050 call 0x0011E540
    c.xmm[0] = X86Xmm{};  // 005CC055 xorps xmm0, xmm0
    c.esi = R32(0x921EBCu);  // 005CC058 mov esi, [0x00921EBC]
    c.esi = c.esi + 0x870u;  // 005CC05E add esi, 0x870
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005CC064 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005CC06A movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005CC070 movss [esp+0x38], xmm0
    c.eax = R32(c.esi + 0x8u);  // 005CC076 mov eax, [esi+0x08]
    c.esp = c.esp + 0x4u;  // 005CC079 add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 005CC07E jnbe 0x005CC08B
        Push(c, 0x4u);  // 005CC080 push 0x04
        Push(c, 0x1u);  // 005CC082 push 0x01
        c.ecx = c.esi;  // 005CC084 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CC08B);  // 005CC086 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005CC08B mov esi, [esi]
    c.edx = R32(c.esi);  // 005CC08D mov edx, [esi]
    Push(c, c.edx);  // 005CC08F push edx
    CallAt(c, R32(0x922B90u), 0x005CC096);  // 005CC090 call [0x00922B90]
    c.esi = R32(0x921EBCu);  // 005CC096 mov esi, [0x00921EBC]
    c.eax = c.eax + 0x64u;  // 005CC09C add eax, 0x64
    c.esi = c.esi + 0x870u;  // 005CC09F add esi, 0x870
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005CC0A5 cvtsi2ss xmm0, eax
    c.eax = R32(c.esi + 0x8u);  // 005CC0A9 mov eax, [esi+0x08]
    c.esp = c.esp + 0x4u;  // 005CC0AC add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005CC0B1 movss [esp+0x1C], xmm0
    if (int32_t(ua) == 0) {  // 005CC0B7 jnbe 0x005CC0C4
        Push(c, 0x4u);  // 005CC0B9 push 0x04
        Push(c, 0x1u);  // 005CC0BB push 0x01
        c.ecx = c.esi;  // 005CC0BD mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CC0C4);  // 005CC0BF call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005CC0C4 mov esi, [esi]
    c.ecx = R32(c.esp + 0x1Cu);  // 005CC0C6 mov ecx, [esp+0x1C]
    c.edx = R32(c.esi);  // 005CC0CA mov edx, [esi]
    c.eax = c.esp + 0x2Cu;  // 005CC0CC lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005CC0D0 push eax
    Push(c, c.ecx);  // 005CC0D1 push ecx
    Push(c, c.edx);  // 005CC0D2 push edx
    CallAt(c, R32(0x922558u), 0x005CC0D9);  // 005CC0D3 call [0x00922558]
    c.xmm[0] = X86Xmm{};  // 005CC0D9 xorps xmm0, xmm0
    c.esi = R32(0x921EBCu);  // 005CC0DC mov esi, [0x00921EBC]
    c.esi = c.esi + 0x870u;  // 005CC0E2 add esi, 0x870
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005CC0E8 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005CC0EE movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005CC0F4 movss [esp+0x4C], xmm0
    c.eax = R32(c.esi + 0x8u);  // 005CC0FA mov eax, [esi+0x08]
    c.edi = 0x1u;  // 005CC0FD mov edi, 0x01
    c.esp = c.esp + 0xCu;  // 005CC102 add esp, 0x0C
    if (c.eax <= c.edi) {  // 005CC107 jnbe 0x005CC114
        Push(c, 0x5u);  // 005CC109 push 0x05
        Push(c, 0x2u);  // 005CC10B push 0x02
        c.ecx = c.esi;  // 005CC10D mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CC114);  // 005CC10F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005CC114 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 005CC116 add eax, 0x04
    c.eax = R32(c.eax);  // 005CC119 mov eax, [eax]
    Push(c, c.eax);  // 005CC11B push eax
    CallAt(c, R32(0x922B90u), 0x005CC122);  // 005CC11C call [0x00922B90]
    c.esi = R32(0x921EBCu);  // 005CC122 mov esi, [0x00921EBC]
    c.eax = c.eax + 0x64u;  // 005CC128 add eax, 0x64
    c.esi = c.esi + 0x870u;  // 005CC12B add esi, 0x870
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005CC131 cvtsi2ss xmm0, eax
    c.eax = R32(c.esi + 0x8u);  // 005CC135 mov eax, [esi+0x08]
    c.esp = c.esp + 0x4u;  // 005CC138 add esp, 0x04
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005CC13D movss [esp+0x1C], xmm0
    if (ua <= ub) {  // 005CC143 jnbe 0x005CC150
        Push(c, 0x5u);  // 005CC145 push 0x05
        Push(c, 0x2u);  // 005CC147 push 0x02
        c.ecx = c.esi;  // 005CC149 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CC150);  // 005CC14B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005CC150 mov eax, [esi]
    c.edx = R32(c.esp + 0x1Cu);  // 005CC152 mov edx, [esp+0x1C]
    c.ecx = c.esp + 0x38u;  // 005CC156 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005CC15A push ecx
    c.eax = c.eax + 0x4u;  // 005CC15B add eax, 0x04
    c.eax = R32(c.eax);  // 005CC15E mov eax, [eax]
    Push(c, c.edx);  // 005CC160 push edx
    Push(c, c.eax);  // 005CC161 push eax
    CallAt(c, R32(0x922558u), 0x005CC168);  // 005CC162 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 005CC168 add esp, 0x0C
    CallAt(c, 0x005BF290, 0x005CC170);  // 005CC16B call 0x005BF290
    c.ecx = R32(c.esp + 0x50u);  // 005CC170 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 005CC174 pop edi
    c.esi = Pop(c);  // 005CC175 pop esi
    c.ebp = Pop(c);  // 005CC176 pop ebp
    W32(c.fs_base, c.ecx);  // 005CC177 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CC17E pop ebx
    c.esp = c.esp + 0x4Cu;  // 005CC17F add esp, 0x4C
    return Ret(c);  // 005CC182 ret
}

// BroLvl_gela_Event3MortarExplode_WaitLoop_5CD100 (005CD100): the texts trig_event03_mortar_exp, pos_event03_mortar_exp, artillery_sand, ent_event03_mortar_ammo, ent_event03_mortar_team, script_origin, pos_event03_mortar_fx, smk_mist_a100_greynight_a; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, ScriptString_Release, Scr_Wait, Scr_GetArgStrings, DynArray_Resize, BroScr_DeathPhysicsLaunchNoForce, ScriptString_Copy, Mission_StartThread13D650, Scr_WaitFrames, Scr_WaitTill, Scr_Free; the script interface's 0x9221C4, 0x9221DC, 0x922568, 0x922B20, 0x9222F0, 0x92221C, 0x92242C, 0x92226C, 0x922B90, 0x922558, 0x922540, 0x9221F4; a loop; an SEH frame
void BroLvl_gela_Event3MortarExplode_WaitLoop_5CD100(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 005CD100 push 0xFFFFFFFF
    Push(c, 0x34FFBFu);  // 005CD102 push 0x34FFBF
    c.eax = R32(c.fs_base);  // 005CD107 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CD10D push eax
    W32(c.fs_base, c.esp);  // 005CD10E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 005CD115 sub esp, 0x48
    Push(c, c.ebx);  // 005CD118 push ebx
    Push(c, c.ebp);  // 005CD119 push ebp
    Push(c, c.esi);  // 005CD11A push esi
    Push(c, c.edi);  // 005CD11B push edi
    Push(c, c.ecx);  // 005CD11C push ecx
    c.ecx = c.esp;  // 005CD11D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005CD11F mov [esp+0x14], esp
    Push(c, 0x80AAD4u);  // 005CD123 push 0x80AAD4
    CallAt(c, 0x0011EB50, 0x005CD12D);  // 005CD128 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005CD132);  // 005CD12D call 0x005BD600
    c.ebp = 0u;  // 005CD132 xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 005CD134 add esp, 0x04
    W32(c.esp + 0x1Cu, c.ebp);  // 005CD137 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 005CD13B mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 005CD13F mov [esp+0x24], ebp
    Push(c, 0x80AABCu);  // 005CD143 push 0x80AABC
    c.ecx = c.esp + 0x14u;  // 005CD148 lea ecx, [esp+0x14]
    W32(c.esp + 0x64u, c.ebp);  // 005CD14C mov [esp+0x64], ebp
    CallAt(c, 0x0011EB50, 0x005CD155);  // 005CD150 call 0x0011EB50
    Push(c, c.ebp);  // 005CD155 push ebp
    Push(c, c.ebp);  // 005CD156 push ebp
    Push(c, c.ebp);  // 005CD157 push ebp
    c.eax = c.esp + 0x1Cu;  // 005CD158 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CD15C push 0xD786B4C
    Push(c, c.eax);  // 005CD161 push eax
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 005CD162 mov byte ptr [esp+0x74], 0x01
    CallAt(c, R32(0x9221C4u), 0x005CD16D);  // 005CD167 call [0x009221C4]
    c.edi = c.eax;  // 005CD16D mov edi, eax
    c.esp = c.esp + 0x14u;  // 005CD16F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CD172 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.edi);  // 005CD176 mov [esp+0x14], edi
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 005CD17A mov byte ptr [esp+0x60], 0x00
    CallAt(c, 0x0011D640, 0x005CD184);  // 005CD17F call 0x0011D640
    Push(c, 0x80A850u);  // 005CD184 push 0x80A850
    c.ecx = c.esp + 0x14u;  // 005CD189 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CD192);  // 005CD18D call 0x0011EB50
    Push(c, c.ebp);  // 005CD192 push ebp
    Push(c, c.ebp);  // 005CD193 push ebp
    Push(c, c.ebp);  // 005CD194 push ebp
    c.ecx = c.esp + 0x1Cu;  // 005CD195 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CD199 push ecx
    Push(c, c.edi);  // 005CD19A push edi
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 005CD19B mov byte ptr [esp+0x74], 0x02
    CallAt(c, R32(0x9221DCu), 0x005CD1A6);  // 005CD1A0 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005CD1A6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CD1A9 lea ecx, [esp+0x10]
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 005CD1AD mov byte ptr [esp+0x60], 0x00
    CallAt(c, 0x0011D640, 0x005CD1B7);  // 005CD1B2 call 0x0011D640
    Push(c, 0x3D4CCCCDu);  // 005CD1B7 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x005CD1C1);  // 005CD1BC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005CD1C1 add esp, 0x04
    Push(c, 0x80AAA4u);  // 005CD1C4 push 0x80AAA4
    c.ecx = c.esp + 0x14u;  // 005CD1C9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CD1D2);  // 005CD1CD call 0x0011EB50
    Push(c, c.ebp);  // 005CD1D2 push ebp
    c.edx = c.esp + 0x20u;  // 005CD1D3 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005CD1D7 push edx
    c.eax = 0x2D36ED4Eu;  // 005CD1D8 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005CD1DD push eax
    c.eax = c.esp + 0x1Cu;  // 005CD1DE lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005CD1E2 push eax
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 005CD1E3 mov byte ptr [esp+0x70], 0x03
    CallAt(c, 0x0011F5D0, 0x005CD1ED);  // 005CD1E8 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CD1ED add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CD1F0 lea ecx, [esp+0x10]
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 005CD1F4 mov byte ptr [esp+0x60], 0x00
    CallAt(c, 0x0011D640, 0x005CD1FE);  // 005CD1F9 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 005CD1FE mov eax, [esp+0x24]
    c.ecx = 0u;  // 005CD202 xor ecx, ecx
    c.esi = 0u;  // 005CD204 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005CD208 setnle cl
    if (c.ecx == c.ebp) goto loc_005CD251;  // 005CD20D jz 0x005CD251
loc_005CD210:
    if (c.esi < c.eax) {  // 005CD212 jnb 0x005CD21D
        c.ecx = R32(c.esp + 0x1Cu);  // 005CD214 mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.esi * 4;  // 005CD218 lea eax, [ecx+esi*4]
        goto loc_005CD235;  // 005CD21B jmp 0x005CD235
    }
    c.eax = c.esi + 0x1u;  // 005CD21D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005CD220 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005CD223 push edx
    Push(c, c.eax);  // 005CD224 push eax
    c.ecx = c.esp + 0x24u;  // 005CD225 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CD22E);  // 005CD229 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 005CD22E mov eax, [esp+0x1C]
    c.eax = c.eax + c.esi * 4;  // 005CD232 lea eax, [eax+esi*4]
loc_005CD235:
    c.eax = R32(c.eax);  // 005CD235 mov eax, [eax]
    Push(c, c.eax);  // 005CD237 push eax
    CallAt(c, R32(0x922568u), 0x005CD23E);  // 005CD238 call [0x00922568]
    c.eax = R32(c.esp + 0x28u);  // 005CD23E mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 005CD242 add esp, 0x04
    c.esi = c.esi + 1u;  // 005CD245 inc esi
    c.ecx = 0u;  // 005CD246 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005CD24A setl cl
    if (c.ecx != c.ebp) goto loc_005CD210;  // 005CD24F jnz 0x005CD210
loc_005CD251:
    Push(c, 0x80AA8Cu);  // 005CD251 push 0x80AA8C
    c.ecx = c.esp + 0x14u;  // 005CD256 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CD25F);  // 005CD25A call 0x0011EB50
    Push(c, c.ebp);  // 005CD25F push ebp
    c.ecx = c.esp + 0x20u;  // 005CD260 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005CD264 push ecx
    c.eax = 0x2D36ED4Eu;  // 005CD265 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005CD26A push eax
    c.edx = c.esp + 0x1Cu;  // 005CD26B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CD26F push edx
    W8(c.esp + 0x70u, uint8_t(0x4u));  // 005CD270 mov byte ptr [esp+0x70], 0x04
    CallAt(c, 0x0011F5D0, 0x005CD27A);  // 005CD275 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CD27A add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CD27D lea ecx, [esp+0x10]
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 005CD281 mov byte ptr [esp+0x60], 0x00
    CallAt(c, 0x0011D640, 0x005CD28B);  // 005CD286 call 0x0011D640
    Push(c, 0x83AB88u);  // 005CD28B push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 005CD290 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CD299);  // 005CD294 call 0x0011EB50
    c.eax = c.esp + 0x40u;  // 005CD299 lea eax, [esp+0x40]
    Push(c, c.edi);  // 005CD29D push edi
    Push(c, c.eax);  // 005CD29E push eax
    W8(c.esp + 0x68u, uint8_t(0x5u));  // 005CD29F mov byte ptr [esp+0x68], 0x05
    CallAt(c, R32(0x922B20u), 0x005CD2AA);  // 005CD2A4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005CD2AA mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005CD2AC mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005CD2AF mov eax, [eax+0x08]
    LoadSS(c, 1, R32(0x83F11Cu));  // 005CD2B2 movss xmm1, dword ptr [0x0083F11C]
    W32(c.esp + 0x30u, c.ecx);  // 005CD2BA mov [esp+0x30], ecx
    LoadSS(c, 3, R32(c.esp + 0x30u));  // 005CD2BE movss xmm3, dword ptr [esp+0x30]
    W32(c.esp + 0x34u, c.edx);  // 005CD2C4 mov [esp+0x34], edx
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 005CD2C8 movss xmm2, dword ptr [esp+0x34]
    Push(c, c.ebp);  // 005CD2CE push ebp
    c.ecx = c.esp + 0x40u;  // 005CD2CF lea ecx, [esp+0x40]
    W32(c.esp + 0x3Cu, c.eax);  // 005CD2D3 mov [esp+0x3C], eax
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 005CD2D7 movss xmm0, dword ptr [esp+0x3C]
    Push(c, c.ecx);  // 005CD2DD push ecx
    c.edx = c.esp + 0x20u;  // 005CD2DE lea edx, [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 005CD2E2 addss xmm0, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 005CD2E6 addss xmm3, xmm1
    Push(c, c.edx);  // 005CD2EA push edx
    W32(c.esp + 0x48u, c.xmm[3].u[0]);  // 005CD2EB movss [esp+0x48], xmm3
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 005CD2F1 movss [esp+0x4C], xmm2
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005CD2F7 movss [esp+0x50], xmm0
    CallAt(c, R32(0x9222F0u), 0x005CD303);  // 005CD2FD call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005CD303 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CD306 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005CD30A mov ebx, eax
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 005CD30C mov byte ptr [esp+0x60], 0x00
    CallAt(c, 0x0011D640, 0x005CD316);  // 005CD311 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 005CD316 mov eax, [esp+0x24]
    c.ecx = 0u;  // 005CD31A xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005CD31E setnle cl
    if (c.ecx == c.ebp) goto loc_005CD3D6;  // 005CD323 jz 0x005CD3D6
    c.edi = 0u;  // 005CD329 xor edi, edi
    c.esi = 0x1u;  // 005CD32B mov esi, 0x01
loc_005CD330:
    c.ebp = c.esi - 0x1u;  // 005CD330 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 005CD335 jnb 0x005CD33F
        c.eax = R32(c.esp + 0x1Cu);  // 005CD337 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 005CD33B add eax, edi
        goto loc_005CD354;  // 005CD33D jmp 0x005CD354
    }
    c.ecx = c.esi + 0x3u;  // 005CD33F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CD342 push ecx
    Push(c, c.esi);  // 005CD343 push esi
    c.ecx = c.esp + 0x24u;  // 005CD344 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CD34D);  // 005CD348 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005CD34D mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 005CD351 lea eax, [edi+edx*1]
loc_005CD354:
    c.eax = R32(c.eax);  // 005CD354 mov eax, [eax]
    Push(c, c.eax);  // 005CD356 push eax
    CallAt(c, R32(0x92221Cu), 0x005CD35D);  // 005CD357 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 005CD35D add esp, 0x04
    if (c.eax == 0) goto loc_005CD3B6;  // 005CD362 jz 0x005CD3B6
    LoadSS(c, 0, R32(0x83EF08u));  // 005CD364 movss xmm0, dword ptr [0x0083EF08]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005CD36C movss [esp+0x10], xmm0
    c.eax = R32(c.esp + 0x10u);  // 005CD372 mov eax, [esp+0x10]
    Push(c, c.eax);  // 005CD376 push eax
    Push(c, c.ecx);  // 005CD377 push ecx
    c.eax = c.esp;  // 005CD378 mov eax, esp
    W32(c.eax, c.ebx);  // 005CD37A mov [eax], ebx
    ua = c.ebp; ub = R32(c.esp + 0x2Cu);
    W32(c.esp + 0x20u, c.esp);  // 005CD380 mov [esp+0x20], esp
    if (ua < ub) {  // 005CD384 jnb 0x005CD38F
        c.ecx = R32(c.esp + 0x24u);  // 005CD386 mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 005CD38A lea eax, [edi+ecx*1]
        goto loc_005CD3A3;  // 005CD38D jmp 0x005CD3A3
    }
    c.edx = c.esi + 0x3u;  // 005CD38F lea edx, [esi+0x03]
    Push(c, c.edx);  // 005CD392 push edx
    Push(c, c.esi);  // 005CD393 push esi
    c.ecx = c.esp + 0x2Cu;  // 005CD394 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x005CD39D);  // 005CD398 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 005CD39D mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 005CD3A1 add eax, edi
loc_005CD3A3:
    c.edx = R32(c.eax);  // 005CD3A3 mov edx, [eax]
    Push(c, c.ecx);  // 005CD3A5 push ecx
    c.ecx = c.esp;  // 005CD3A6 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005CD3A8 mov [esp+0x24], esp
    W32(c.ecx, c.edx);  // 005CD3AC mov [ecx], edx
    CallAt(c, 0x001285E0, 0x005CD3B3);  // 005CD3AE call 0x001285E0
    c.esp = c.esp + 0xCu;  // 005CD3B3 add esp, 0x0C
loc_005CD3B6:
    c.eax = R32(c.esp + 0x24u);  // 005CD3B6 mov eax, [esp+0x24]
    c.esi = c.esi + 1u;  // 005CD3BA inc esi
    c.edx = 0u;  // 005CD3BB xor edx, edx
    c.ecx = c.esi - 0x1u;  // 005CD3BD lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005CD3C0 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005CD3C5 setl dl
    c.ecx = c.edx;  // 005CD3C8 mov ecx, edx
    if (c.ecx != 0) goto loc_005CD330;  // 005CD3CC jnz 0x005CD330
    c.edi = R32(c.esp + 0x14u);  // 005CD3D2 mov edi, [esp+0x14]
loc_005CD3D6:
    Push(c, 0x80AA74u);  // 005CD3D6 push 0x80AA74
    c.ecx = c.esp + 0x14u;  // 005CD3DB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CD3E4);  // 005CD3DF call 0x0011EB50
    Push(c, 0x0u);  // 005CD3E4 push 0x00
    Push(c, 0x0u);  // 005CD3E6 push 0x00
    Push(c, 0x0u);  // 005CD3E8 push 0x00
    c.eax = c.esp + 0x1Cu;  // 005CD3EA lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CD3EE push 0xD786B4C
    Push(c, c.eax);  // 005CD3F3 push eax
    W8(c.esp + 0x74u, uint8_t(0x6u));  // 005CD3F4 mov byte ptr [esp+0x74], 0x06
    CallAt(c, R32(0x9221C4u), 0x005CD3FF);  // 005CD3F9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005CD3FF add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CD402 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005CD406 mov esi, eax
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 005CD408 mov byte ptr [esp+0x60], 0x00
    CallAt(c, 0x0011D640, 0x005CD412);  // 005CD40D call 0x0011D640
    c.ecx = c.esp + 0x40u;  // 005CD412 lea ecx, [esp+0x40]
    Push(c, c.esi);  // 005CD416 push esi
    Push(c, c.ecx);  // 005CD417 push ecx
    CallAt(c, R32(0x922B20u), 0x005CD41E);  // 005CD418 call [0x00922B20]
    c.edx = R32(c.eax);  // 005CD41E mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 005CD420 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005CD424 mov ecx, [eax+0x04]
    Push(c, 0x447A0000u);  // 005CD427 push 0x447A0000
    Push(c, 0x44FA0000u);  // 005CD42C push 0x44FA0000
    W32(c.esp + 0x48u, c.ecx);  // 005CD431 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 005CD435 mov edx, [eax+0x08]
    Push(c, 0x43960000u);  // 005CD438 push 0x43960000
    c.eax = c.esp + 0x48u;  // 005CD43D lea eax, [esp+0x48]
    Push(c, c.eax);  // 005CD441 push eax
    Push(c, c.esi);  // 005CD442 push esi
    W32(c.esp + 0x58u, c.edx);  // 005CD443 mov [esp+0x58], edx
    CallAt(c, R32(0x92242Cu), 0x005CD44D);  // 005CD447 call [0x0092242C]
    c.ecx = c.esp + 0x5Cu;  // 005CD44D lea ecx, [esp+0x5C]
    Push(c, c.esi);  // 005CD451 push esi
    Push(c, c.ecx);  // 005CD452 push ecx
    CallAt(c, R32(0x922B20u), 0x005CD459);  // 005CD453 call [0x00922B20]
    c.edx = R32(c.eax);  // 005CD459 mov edx, [eax]
    W32(c.esp + 0x58u, c.edx);  // 005CD45B mov [esp+0x58], edx
    c.ecx = R32(c.eax + 0x4u);  // 005CD45F mov ecx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.ecx);  // 005CD462 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005CD466 mov edx, [eax+0x08]
    c.eax = R32(0x921EBCu);  // 005CD469 mov eax, [0x00921EBC]
    W32(c.esp + 0x60u, c.edx);  // 005CD46E mov [esp+0x60], edx
    c.ecx = R32(c.eax + 0x7F8u);  // 005CD472 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 005CD478 push ecx
    c.edx = c.esp + 0x74u;  // 005CD479 lea edx, [esp+0x74]
    Push(c, c.edx);  // 005CD47D push edx
    CallAt(c, R32(0x922B20u), 0x005CD484);  // 005CD47E call [0x00922B20]
    c.ecx = R32(c.eax);  // 005CD484 mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 005CD486 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 005CD48A mov edx, [eax+0x04]
    W32(c.esp + 0x58u, c.edx);  // 005CD48D mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 005CD491 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x60u;  // 005CD494 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 005CD498 push ecx
    c.edx = c.esp + 0x58u;  // 005CD499 lea edx, [esp+0x58]
    Push(c, c.edx);  // 005CD49D push edx
    W32(c.esp + 0x64u, c.eax);  // 005CD49E mov [esp+0x64], eax
    CallAt(c, R32(0x92226Cu), 0x005CD4A8);  // 005CD4A2 call [0x0092226C]
    x87_push(c, double(F(0x803888u)));  // 005CD4A8 fld [0x00803888]
    c.esp = c.esp + 0x34u;  // 005CD4AE add esp, 0x34
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005CD4B1 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005CD4B3 fstp st0
    if (da > db) {  // 005CD4B5 jbe 0x005CD526
        Push(c, c.ecx);  // 005CD4B7 push ecx
        c.ecx = c.esp;  // 005CD4B8 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 005CD4BA mov [esp+0x1C], esp
        Push(c, 0x922E90u);  // 005CD4BE push 0x922E90
        CallAt(c, 0x0011D5E0, 0x005CD4C8);  // 005CD4C3 call 0x0011D5E0
        Push(c, c.ecx);  // 005CD4C8 push ecx
        c.eax = c.esp;  // 005CD4C9 mov eax, esp
        W32(c.eax, 0x1u);  // 005CD4CB mov dword ptr [eax], 0x01
        W32(c.esp + 0x20u, c.esp);  // 005CD4D1 mov [esp+0x20], esp
        Push(c, c.ecx);  // 005CD4D5 push ecx
        c.eax = c.esp;  // 005CD4D6 mov eax, esp
        W32(c.eax, 0x1u);  // 005CD4D8 mov dword ptr [eax], 0x01
        W32(c.esp + 0x24u, c.esp);  // 005CD4DE mov [esp+0x24], esp
        Push(c, c.ecx);  // 005CD4E2 push ecx
        c.eax = c.esp;  // 005CD4E3 mov eax, esp
        W32(c.eax, 0x2u);  // 005CD4E5 mov dword ptr [eax], 0x02
        W32(c.esp + 0x28u, c.esp);  // 005CD4EB mov [esp+0x28], esp
        Push(c, c.ecx);  // 005CD4EF push ecx
        c.eax = c.esp;  // 005CD4F0 mov eax, esp
        W32(c.eax, 0x1u);  // 005CD4F2 mov dword ptr [eax], 0x01
        W32(c.esp + 0x2Cu, c.esp);  // 005CD4F8 mov [esp+0x2C], esp
        Push(c, c.ecx);  // 005CD4FC push ecx
        c.eax = c.esp;  // 005CD4FD mov eax, esp
        W32(c.eax, 0x3u);  // 005CD4FF mov dword ptr [eax], 0x03
        W32(c.esp + 0x30u, c.esp);  // 005CD505 mov [esp+0x30], esp
        Push(c, c.ecx);  // 005CD509 push ecx
        c.ecx = R32(0x921EBCu);  // 005CD50A mov ecx, [0x00921EBC]
        c.edx = R32(c.ecx + 0x7F8u);  // 005CD510 mov edx, [ecx+0x7F8]
        c.eax = c.esp;  // 005CD516 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 005CD518 mov [esp+0x34], esp
        W32(c.eax, c.edx);  // 005CD51C mov [eax], edx
        CallAt(c, 0x00145000, 0x005CD523);  // 005CD51E call 0x00145000
        c.esp = c.esp + 0x1Cu;  // 005CD523 add esp, 0x1C
    }
    Push(c, 0x0u);  // 005CD526 push 0x00
    CallAt(c, 0x0011E540, 0x005CD52D);  // 005CD528 call 0x0011E540
    c.ecx = R32(c.esp + 0x28u);  // 005CD52D mov ecx, [esp+0x28]
    c.eax = 0u;  // 005CD531 xor eax, eax
    c.esp = c.esp + 0x4u;  // 005CD533 add esp, 0x04
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005CD538 setnle al
    if (c.eax == 0) goto loc_005CD634;  // 005CD53D jz 0x005CD634
    c.edi = 0u;  // 005CD543 xor edi, edi
    c.esi = 0x1u;  // 005CD545 mov esi, 0x01
    c.ebx = c.ebx;  // 005CD54A lea ebx, [ebx]
loc_005CD550:
    c.ebp = c.esi - 0x1u;  // 005CD550 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 005CD555 jnb 0x005CD55F
        c.eax = R32(c.esp + 0x1Cu);  // 005CD557 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 005CD55B add eax, edi
        goto loc_005CD574;  // 005CD55D jmp 0x005CD574
    }
    c.ecx = c.esi + 0x3u;  // 005CD55F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CD562 push ecx
    Push(c, c.esi);  // 005CD563 push esi
    c.ecx = c.esp + 0x24u;  // 005CD564 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CD56D);  // 005CD568 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005CD56D mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 005CD571 lea eax, [edi+edx*1]
loc_005CD574:
    c.eax = R32(c.eax);  // 005CD574 mov eax, [eax]
    Push(c, c.eax);  // 005CD576 push eax
    CallAt(c, R32(0x92221Cu), 0x005CD57D);  // 005CD577 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 005CD57D add esp, 0x04
    if (c.eax == 0) goto loc_005CD614;  // 005CD582 jz 0x005CD614
    c.xmm[0] = X86Xmm{};  // 005CD588 xorps xmm0, xmm0
    ua = c.ebp; ub = R32(c.esp + 0x24u);
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005CD58F movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005CD595 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005CD59B movss [esp+0x3C], xmm0
    if (ua < ub) {  // 005CD5A1 jnb 0x005CD5AB
        c.eax = R32(c.esp + 0x1Cu);  // 005CD5A3 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 005CD5A7 add eax, edi
        goto loc_005CD5C0;  // 005CD5A9 jmp 0x005CD5C0
    }
    c.ecx = c.esi + 0x3u;  // 005CD5AB lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CD5AE push ecx
    Push(c, c.esi);  // 005CD5AF push esi
    c.ecx = c.esp + 0x24u;  // 005CD5B0 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CD5B9);  // 005CD5B4 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005CD5B9 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 005CD5BD lea eax, [edi+edx*1]
loc_005CD5C0:
    c.eax = R32(c.eax);  // 005CD5C0 mov eax, [eax]
    Push(c, c.eax);  // 005CD5C2 push eax
    CallAt(c, R32(0x922B90u), 0x005CD5C9);  // 005CD5C3 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 005CD5C9 add eax, 0x64
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005CD5CC cvtsi2ss xmm0, eax
    c.eax = R32(c.esp + 0x28u);  // 005CD5D0 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 005CD5D4 add esp, 0x04
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005CD5D9 movss [esp+0x10], xmm0
    if (ua < ub) {  // 005CD5DF jnb 0x005CD5EA
        c.ecx = R32(c.esp + 0x1Cu);  // 005CD5E1 mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 005CD5E5 lea eax, [edi+ecx*1]
        goto loc_005CD5FE;  // 005CD5E8 jmp 0x005CD5FE
    }
    c.edx = c.esi + 0x3u;  // 005CD5EA lea edx, [esi+0x03]
    Push(c, c.edx);  // 005CD5ED push edx
    Push(c, c.esi);  // 005CD5EE push esi
    c.ecx = c.esp + 0x24u;  // 005CD5EF lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CD5F8);  // 005CD5F3 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 005CD5F8 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 005CD5FC add eax, edi
loc_005CD5FE:
    c.edx = R32(c.esp + 0x10u);  // 005CD5FE mov edx, [esp+0x10]
    c.eax = R32(c.eax);  // 005CD602 mov eax, [eax]
    c.ecx = c.esp + 0x34u;  // 005CD604 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005CD608 push ecx
    Push(c, c.edx);  // 005CD609 push edx
    Push(c, c.eax);  // 005CD60A push eax
    CallAt(c, R32(0x922558u), 0x005CD611);  // 005CD60B call [0x00922558]
    c.esp = c.esp + 0xCu;  // 005CD611 add esp, 0x0C
loc_005CD614:
    c.ecx = R32(c.esp + 0x24u);  // 005CD614 mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 005CD618 inc esi
    c.edx = 0u;  // 005CD619 xor edx, edx
    c.eax = c.esi - 0x1u;  // 005CD61B lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005CD61E add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005CD623 setl dl
    c.eax = c.edx;  // 005CD626 mov eax, edx
    if (c.eax != 0) goto loc_005CD550;  // 005CD62A jnz 0x005CD550
    c.edi = R32(c.esp + 0x14u);  // 005CD630 mov edi, [esp+0x14]
loc_005CD634:
    Push(c, 0x80AA58u);  // 005CD634 push 0x80AA58
    c.ecx = c.esp + 0x18u;  // 005CD639 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CD642);  // 005CD63D call 0x0011EB50
    Push(c, 0x0u);  // 005CD642 push 0x00
    Push(c, 0x0u);  // 005CD644 push 0x00
    Push(c, 0x0u);  // 005CD646 push 0x00
    c.eax = c.esp + 0x20u;  // 005CD648 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005CD64C push eax
    Push(c, c.edi);  // 005CD64D push edi
    W8(c.esp + 0x74u, uint8_t(0x7u));  // 005CD64E mov byte ptr [esp+0x74], 0x07
    CallAt(c, R32(0x9221DCu), 0x005CD659);  // 005CD653 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005CD659 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005CD65C lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 005CD660 mov ebx, eax
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 005CD662 mov byte ptr [esp+0x60], 0x00
    CallAt(c, 0x0011D640, 0x005CD66C);  // 005CD667 call 0x0011D640
    Push(c, 0x40400000u);  // 005CD66C push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005CD676);  // 005CD671 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005CD676 add esp, 0x04
    Push(c, 0x80AA8Cu);  // 005CD679 push 0x80AA8C
    c.ecx = c.esp + 0x18u;  // 005CD67E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CD687);  // 005CD682 call 0x0011EB50
    Push(c, 0x0u);  // 005CD687 push 0x00
    c.ecx = c.esp + 0x20u;  // 005CD689 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005CD68D push ecx
    c.eax = 0x2D36ED4Eu;  // 005CD68E mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005CD693 push eax
    c.edx = c.esp + 0x20u;  // 005CD694 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005CD698 push edx
    W8(c.esp + 0x70u, uint8_t(0x8u));  // 005CD699 mov byte ptr [esp+0x70], 0x08
    CallAt(c, 0x0011F5D0, 0x005CD6A3);  // 005CD69E call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CD6A3 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CD6A6 lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 005CD6AA mov byte ptr [esp+0x60], 0x00
    CallAt(c, 0x0011D640, 0x005CD6B4);  // 005CD6AF call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 005CD6B4 mov eax, [esp+0x24]
    c.ecx = 0u;  // 005CD6B8 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005CD6BC setnle cl
    if (c.ecx == 0) goto loc_005CD74B;  // 005CD6C1 jz 0x005CD74B
    c.edi = 0u;  // 005CD6C7 xor edi, edi
    c.esi = 0x1u;  // 005CD6C9 mov esi, 0x01
    c.edi = c.edi;  // 005CD6CE mov edi, edi
loc_005CD6D0:
    c.ebp = c.esi - 0x1u;  // 005CD6D0 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 005CD6D5 jnb 0x005CD6DF
        c.eax = R32(c.esp + 0x1Cu);  // 005CD6D7 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 005CD6DB add eax, edi
        goto loc_005CD6F4;  // 005CD6DD jmp 0x005CD6F4
    }
    c.ecx = c.esi + 0x3u;  // 005CD6DF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CD6E2 push ecx
    Push(c, c.esi);  // 005CD6E3 push esi
    c.ecx = c.esp + 0x24u;  // 005CD6E4 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CD6ED);  // 005CD6E8 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005CD6ED mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 005CD6F1 lea eax, [edi+edx*1]
loc_005CD6F4:
    c.eax = R32(c.eax);  // 005CD6F4 mov eax, [eax]
    Push(c, c.eax);  // 005CD6F6 push eax
    CallAt(c, R32(0x92221Cu), 0x005CD6FD);  // 005CD6F7 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 005CD6FD add esp, 0x04
    if (c.eax == 0) goto loc_005CD733;  // 005CD702 jz 0x005CD733
    if (c.ebp < R32(c.esp + 0x24u)) {  // 005CD708 jnb 0x005CD712
        c.eax = R32(c.esp + 0x1Cu);  // 005CD70A mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 005CD70E add eax, edi
        goto loc_005CD727;  // 005CD710 jmp 0x005CD727
    }
    c.ecx = c.esi + 0x3u;  // 005CD712 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CD715 push ecx
    Push(c, c.esi);  // 005CD716 push esi
    c.ecx = c.esp + 0x24u;  // 005CD717 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CD720);  // 005CD71B call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005CD720 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 005CD724 lea eax, [edi+edx*1]
loc_005CD727:
    c.eax = R32(c.eax);  // 005CD727 mov eax, [eax]
    Push(c, c.eax);  // 005CD729 push eax
    CallAt(c, R32(0x922540u), 0x005CD730);  // 005CD72A call [0x00922540]
    c.esp = c.esp + 0x4u;  // 005CD730 add esp, 0x04
loc_005CD733:
    c.eax = R32(c.esp + 0x24u);  // 005CD733 mov eax, [esp+0x24]
    c.esi = c.esi + 1u;  // 005CD737 inc esi
    c.edx = 0u;  // 005CD738 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 005CD73A lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005CD73D add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005CD742 setl dl
    c.ecx = c.edx;  // 005CD745 mov ecx, edx
    if (c.ecx != 0) goto loc_005CD6D0;  // 005CD749 jnz 0x005CD6D0
loc_005CD74B:
    c.eax = R32(0x921EBCu);  // 005CD74B mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005CD752 jz 0x005CD759
        c.ecx = c.eax + 0x4u;  // 005CD754 lea ecx, [eax+0x04]
        goto loc_005CD75B;  // 005CD757 jmp 0x005CD75B
    }
    c.ecx = 0u;  // 005CD759 xor ecx, ecx
loc_005CD75B:
    c.eax = 0x4FF87903u;  // 005CD75B mov eax, 0x4FF87903
    Push(c, c.eax);  // 005CD760 push eax
    Push(c, c.ecx);  // 005CD761 push ecx
    c.ecx = R32(c.ecx);  // 005CD762 mov ecx, [ecx]
    c.eax = c.esp;  // 005CD764 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005CD766 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005CD76A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CD771);  // 005CD76C call 0x0011E570
    Push(c, c.ebx);  // 005CD771 push ebx
    CallAt(c, R32(0x9221F4u), 0x005CD778);  // 005CD772 call [0x009221F4]
    c.eax = R32(c.esp + 0x28u);  // 005CD778 mov eax, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 005CD77C add esp, 0x0C
    ua = c.eax;
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 005CD781 mov dword ptr [esp+0x60], 0xFFFFFFFF
    if (ua != 0) {  // 005CD789 jz 0x005CD794
        Push(c, c.eax);  // 005CD78B push eax
        CallAt(c, 0x002F5E10, 0x005CD791);  // 005CD78C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CD791 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x58u);  // 005CD794 mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 005CD798 pop edi
    c.esi = Pop(c);  // 005CD799 pop esi
    c.ebp = Pop(c);  // 005CD79A pop ebp
    W32(c.fs_base, c.ecx);  // 005CD79B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CD7A2 pop ebx
    c.esp = c.esp + 0x54u;  // 005CD7A3 add esp, 0x54
    return Ret(c);  // 005CD7A6 ret
}

// BroLvl_gela_Event9cScene_WaitFramesLoop_5D3040 (005D3040): the texts hawkins, bloomfield, kelly, delaney, denley, script_origin, tag_player, event9c, Gel_E09c_L, Gel_E09c_R, BG_MX_GEL_E09c, 1000; calls ScriptString_FromText, ScriptString_Copy, ScriptString_Release, Scr_WaitFrames, Scr_WaitTill, Scr_Wait, BroScr_PutGunInHand, BroLvl_gela_SetFriendlyChain, DynArray_Resize; the script interface's 0x922C44, 0x922B20, 0x9222F0, 0x9224FC, 0x922A30, 0x922928, 0x92216C, 0x9221E8, 0x9221A4, 0x9221EC, 0x922A34, 0x92230C, 0x922308, 0x922848, 0x92282C, 0x922830, 0x92284C, 0x92250C, 0x922210, 0x922DF4, 0x92268C; a loop; an SEH frame
void BroLvl_gela_Event9cScene_WaitFramesLoop_5D3040(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005D3040 push 0xFFFFFFFF
    Push(c, 0x3506FFu);  // 005D3042 push 0x3506FF
    c.eax = R32(c.fs_base);  // 005D3047 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D304D push eax
    W32(c.fs_base, c.esp);  // 005D304E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005D3055 sub esp, 0x20
    Push(c, c.ebx);  // 005D3058 push ebx
    Push(c, c.ebp);  // 005D3059 push ebp
    Push(c, c.esi);  // 005D305A push esi
    Push(c, c.edi);  // 005D305B push edi
    Push(c, 0x7F96D8u);  // 005D305C push 0x7F96D8
    c.ecx = c.esp + 0x14u;  // 005D3061 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D306A);  // 005D3065 call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005D306A mov esi, [0x00921EBC]
    Push(c, c.ecx);  // 005D3070 push ecx
    c.eax = c.esp + 0x14u;  // 005D3071 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 005D3075 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D3077 mov [esp+0x18], esp
    Push(c, c.eax);  // 005D307B push eax
    W32(c.esp + 0x40u, 0x0u);  // 005D307C mov dword ptr [esp+0x40], 0x00
    c.esi = c.esi + 0x864u;  // 005D3084 add esi, 0x864
    CallAt(c, 0x0011D5E0, 0x005D308F);  // 005D308A call 0x0011D5E0
    c.ecx = R32(c.esi);  // 005D308F mov ecx, [esi]
    Push(c, c.ecx);  // 005D3091 push ecx
    CallAt(c, R32(0x922C44u), 0x005D3098);  // 005D3092 call [0x00922C44]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005D3098 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 005D309B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005D309E lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.edi);  // 005D30A2 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x005D30AB);  // 005D30A6 call 0x0011D640
    Push(c, 0x7F602Cu);  // 005D30AB push 0x7F602C
    c.ecx = c.esp + 0x14u;  // 005D30B0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D30B9);  // 005D30B4 call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005D30B9 mov esi, [0x00921EBC]
    Push(c, c.ecx);  // 005D30BF push ecx
    c.edx = c.esp + 0x14u;  // 005D30C0 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 005D30C4 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D30C6 mov [esp+0x18], esp
    Push(c, c.edx);  // 005D30CA push edx
    W32(c.esp + 0x40u, 0x1u);  // 005D30CB mov dword ptr [esp+0x40], 0x01
    c.esi = c.esi + 0x848u;  // 005D30D3 add esi, 0x848
    CallAt(c, 0x0011D5E0, 0x005D30DE);  // 005D30D9 call 0x0011D5E0
    c.eax = R32(c.esi);  // 005D30DE mov eax, [esi]
    Push(c, c.eax);  // 005D30E0 push eax
    CallAt(c, R32(0x922C44u), 0x005D30E7);  // 005D30E1 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005D30E7 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005D30EA lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.edi);  // 005D30EE mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x005D30F7);  // 005D30F2 call 0x0011D640
    Push(c, 0x7F6024u);  // 005D30F7 push 0x7F6024
    c.ecx = c.esp + 0x14u;  // 005D30FC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D3105);  // 005D3100 call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005D3105 mov esi, [0x00921EBC]
    Push(c, c.ecx);  // 005D310B push ecx
    c.edx = c.esp + 0x14u;  // 005D310C lea edx, [esp+0x14]
    c.ecx = c.esp;  // 005D3110 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D3112 mov [esp+0x18], esp
    Push(c, c.edx);  // 005D3116 push edx
    W32(c.esp + 0x40u, 0x2u);  // 005D3117 mov dword ptr [esp+0x40], 0x02
    c.esi = c.esi + 0x840u;  // 005D311F add esi, 0x840
    CallAt(c, 0x0011D5E0, 0x005D312A);  // 005D3125 call 0x0011D5E0
    c.eax = R32(c.esi);  // 005D312A mov eax, [esi]
    Push(c, c.eax);  // 005D312C push eax
    CallAt(c, R32(0x922C44u), 0x005D3133);  // 005D312D call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005D3133 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005D3136 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.edi);  // 005D313A mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x005D3143);  // 005D313E call 0x0011D640
    Push(c, 0x7F5FB4u);  // 005D3143 push 0x7F5FB4
    c.ecx = c.esp + 0x14u;  // 005D3148 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D3151);  // 005D314C call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005D3151 mov esi, [0x00921EBC]
    Push(c, c.ecx);  // 005D3157 push ecx
    c.edx = c.esp + 0x14u;  // 005D3158 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 005D315C mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D315E mov [esp+0x18], esp
    Push(c, c.edx);  // 005D3162 push edx
    W32(c.esp + 0x40u, 0x3u);  // 005D3163 mov dword ptr [esp+0x40], 0x03
    c.esi = c.esi + 0x8D4u;  // 005D316B add esi, 0x8D4
    CallAt(c, 0x0011D5E0, 0x005D3176);  // 005D3171 call 0x0011D5E0
    c.eax = R32(c.esi);  // 005D3176 mov eax, [esi]
    Push(c, c.eax);  // 005D3178 push eax
    CallAt(c, R32(0x922C44u), 0x005D317F);  // 005D3179 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005D317F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005D3182 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.edi);  // 005D3186 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x005D318F);  // 005D318A call 0x0011D640
    Push(c, 0x7F96C0u);  // 005D318F push 0x7F96C0
    c.ecx = c.esp + 0x14u;  // 005D3194 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D319D);  // 005D3198 call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005D319D mov esi, [0x00921EBC]
    Push(c, c.ecx);  // 005D31A3 push ecx
    c.edx = c.esp + 0x14u;  // 005D31A4 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 005D31A8 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D31AA mov [esp+0x18], esp
    Push(c, c.edx);  // 005D31AE push edx
    W32(c.esp + 0x40u, 0x4u);  // 005D31AF mov dword ptr [esp+0x40], 0x04
    c.esi = c.esi + 0x8B8u;  // 005D31B7 add esi, 0x8B8
    CallAt(c, 0x0011D5E0, 0x005D31C2);  // 005D31BD call 0x0011D5E0
    c.eax = R32(c.esi);  // 005D31C2 mov eax, [esi]
    Push(c, c.eax);  // 005D31C4 push eax
    CallAt(c, R32(0x922C44u), 0x005D31CB);  // 005D31C5 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005D31CB add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005D31CE lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.edi);  // 005D31D2 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x005D31DB);  // 005D31D6 call 0x0011D640
    Push(c, 0x83AB88u);  // 005D31DB push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 005D31E0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D31E9);  // 005D31E4 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005D31E9 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x7F8u);  // 005D31EF mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 005D31F5 push edx
    c.eax = c.esp + 0x28u;  // 005D31F6 lea eax, [esp+0x28]
    Push(c, c.eax);  // 005D31FA push eax
    W32(c.esp + 0x40u, 0x5u);  // 005D31FB mov dword ptr [esp+0x40], 0x05
    CallAt(c, R32(0x922B20u), 0x005D3209);  // 005D3203 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005D3209 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 005D320B mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 005D320F mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 005D3212 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 005D3216 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 005D3219 push 0x00
    c.ecx = c.esp + 0x24u;  // 005D321B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005D321F push ecx
    c.edx = c.esp + 0x20u;  // 005D3220 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005D3224 push edx
    W32(c.esp + 0x34u, c.eax);  // 005D3225 mov [esp+0x34], eax
    CallAt(c, R32(0x9222F0u), 0x005D322F);  // 005D3229 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005D322F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D3232 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005D3236 mov esi, eax
    W32(c.esp + 0x38u, c.edi);  // 005D3238 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x005D3241);  // 005D323C call 0x0011D640
    Push(c, 0x838A54u);  // 005D3241 push 0x838A54
    c.ecx = c.esp + 0x14u;  // 005D3246 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D324F);  // 005D324A call 0x0011EB50
    Push(c, c.ecx);  // 005D324F push ecx
    c.ecx = c.esp;  // 005D3250 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D3252 mov [esp+0x18], esp
    Push(c, c.eax);  // 005D3256 push eax
    W32(c.esp + 0x40u, 0x6u);  // 005D3257 mov dword ptr [esp+0x40], 0x06
    CallAt(c, 0x0011D5E0, 0x005D3264);  // 005D325F call 0x0011D5E0
    Push(c, c.esi);  // 005D3264 push esi
    CallAt(c, R32(0x922C44u), 0x005D326B);  // 005D3265 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005D326B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005D326E lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.edi);  // 005D3272 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x005D327B);  // 005D3276 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005D327B mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005D3280 mov eax, [eax+0x7F8]
    Push(c, c.esi);  // 005D3286 push esi
    Push(c, c.eax);  // 005D3287 push eax
    CallAt(c, R32(0x9224FCu), 0x005D328E);  // 005D3288 call [0x009224FC]
    Push(c, 0x1u);  // 005D328E push 0x01
    CallAt(c, 0x0011E540, 0x005D3295);  // 005D3290 call 0x0011E540
    c.ecx = R32(0x921EBCu);  // 005D3295 mov ecx, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005D329B add esp, 0x0C
    W8(c.ecx + 0x894u, uint8_t(0x1u));  // 005D329E mov byte ptr [ecx+0x894], 0x01
    Push(c, 0x80B490u);  // 005D32A5 push 0x80B490
    c.ecx = c.esp + 0x14u;  // 005D32AA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D32B3);  // 005D32AE call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 005D32B3 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x38u, 0x7u);  // 005D32B9 mov dword ptr [esp+0x38], 0x07
    if (ua != 0) {  // 005D32C1 jz 0x005D32C8
        c.eax = c.eax + 0x6u;  // 005D32C3 add eax, 0x06
        goto loc_005D32CA;  // 005D32C6 jmp 0x005D32CA
    }
    c.eax = 0u;  // 005D32C8 xor eax, eax
loc_005D32CA:
    Push(c, 0x1u);  // 005D32CA push 0x01
    Push(c, 0x3F4CCCCDu);  // 005D32CC push 0x3F4CCCCD
    Push(c, 0x3F000000u);  // 005D32D1 push 0x3F000000
    Push(c, 0x7C7F9115u);  // 005D32D6 push 0x7C7F9115
    Push(c, c.eax);  // 005D32DB push eax
    CallAt(c, R32(0x922A30u), 0x005D32E2);  // 005D32DC call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 005D32E2 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D32E5 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 005D32E9 mov [esp+0x14], eax
    W32(c.esp + 0x38u, c.edi);  // 005D32ED mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x005D32F6);  // 005D32F1 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005D32F6 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005D32FD jz 0x005D3304
        c.ecx = c.eax + 0x4u;  // 005D32FF lea ecx, [eax+0x04]
        goto loc_005D3306;  // 005D3302 jmp 0x005D3306
    }
    c.ecx = 0u;  // 005D3304 xor ecx, ecx
loc_005D3306:
    c.edx = R32(c.ecx);  // 005D3306 mov edx, [ecx]
    c.eax = 0x7C7F9115u;  // 005D3308 mov eax, 0x7C7F9115
    Push(c, c.eax);  // 005D330D push eax
    Push(c, c.ecx);  // 005D330E push ecx
    c.eax = c.esp;  // 005D330F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005D3311 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 005D3315 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005D331C);  // 005D3317 call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005D331C mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005D3321 add esp, 0x08
    if (c.eax != 0) {  // 005D3326 jz 0x005D332D
        c.eax = c.eax + 0x4u;  // 005D3328 add eax, 0x04
        goto loc_005D332F;  // 005D332B jmp 0x005D332F
    }
    c.eax = 0u;  // 005D332D xor eax, eax
loc_005D332F:
    c.esi = R32(c.eax);  // 005D332F mov esi, [eax]
    Push(c, 0x10u);  // 005D3331 push 0x10
    CallAt(c, R32(0x922928u), 0x005D3339);  // 005D3333 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D3339 add esp, 0x04
    if (c.eax != 0) {  // 005D333E jz 0x005D3359
        W32(c.eax, 0x7F4A1Cu);  // 005D3340 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5BCA20u);  // 005D3346 mov dword ptr [eax+0x04], 0x5BCA20
        W32(c.eax + 0x8u, c.esi);  // 005D334D mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xBu);  // 005D3350 mov dword ptr [eax+0x0C], 0x0B
        goto loc_005D335B;  // 005D3357 jmp 0x005D335B
    }
    c.eax = 0u;  // 005D3359 xor eax, eax
loc_005D335B:
    Push(c, 0x0u);  // 005D335B push 0x00
    Push(c, c.eax);  // 005D335D push eax
    Push(c, c.esi);  // 005D335E push esi
    Push(c, 0x0u);  // 005D335F push 0x00
    Push(c, 0x0u);  // 005D3361 push 0x00
    Push(c, 0x0u);  // 005D3363 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D336B);  // 005D3365 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005D336B mov eax, [0x00921EBC]
    c.esi = R32(c.eax + 0x840u);  // 005D3370 mov esi, [eax+0x840]
    c.ebp = R32(c.eax + 0x864u);  // 005D3376 mov ebp, [eax+0x864]
    c.esp = c.esp + 0x18u;  // 005D337C add esp, 0x18
    Push(c, 0x80B484u);  // 005D337F push 0x80B484
    c.ecx = c.esp + 0x14u;  // 005D3384 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D338D);  // 005D3388 call 0x0011EB50
    Push(c, 0x0u);  // 005D338D push 0x00
    Push(c, 0x1D5195F3u);  // 005D338F push 0x1D5195F3
    c.eax = c.esp + 0x18u;  // 005D3394 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005D3398 push eax
    Push(c, c.esi);  // 005D3399 push esi
    W32(c.esp + 0x48u, 0x8u);  // 005D339A mov dword ptr [esp+0x48], 0x08
    CallAt(c, R32(0x9221E8u), 0x005D33A8);  // 005D33A2 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 005D33A8 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005D33AB lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005D33AF mov ebx, eax
    W32(c.esp + 0x38u, c.edi);  // 005D33B1 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x005D33BA);  // 005D33B5 call 0x0011D640
    c.eax = 0x1D5195F3u;  // 005D33BA mov eax, 0x1D5195F3
    Push(c, c.eax);  // 005D33BF push eax
    Push(c, c.ecx);  // 005D33C0 push ecx
    c.eax = c.esp;  // 005D33C1 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005D33C3 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005D33C7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005D33CE);  // 005D33C9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005D33CE add esp, 0x08
    Push(c, 0x80B478u);  // 005D33D1 push 0x80B478
    c.ecx = c.esp + 0x14u;  // 005D33D6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D33DF);  // 005D33DA call 0x0011EB50
    Push(c, 0x0u);  // 005D33DF push 0x00
    Push(c, 0x1D5195F3u);  // 005D33E1 push 0x1D5195F3
    c.ecx = c.esp + 0x18u;  // 005D33E6 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005D33EA push ecx
    Push(c, c.ebp);  // 005D33EB push ebp
    W32(c.esp + 0x48u, 0x9u);  // 005D33EC mov dword ptr [esp+0x48], 0x09
    CallAt(c, R32(0x9221E8u), 0x005D33FA);  // 005D33F4 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 005D33FA add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005D33FD lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005D3401 mov esi, eax
    W32(c.esp + 0x38u, c.edi);  // 005D3403 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x005D340C);  // 005D3407 call 0x0011D640
    c.eax = 0x1D5195F3u;  // 005D340C mov eax, 0x1D5195F3
    Push(c, c.eax);  // 005D3411 push eax
    Push(c, c.ecx);  // 005D3412 push ecx
    c.eax = c.esp;  // 005D3413 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005D3415 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 005D3419 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x005D3420);  // 005D341B call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005D3420 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005D3425 add esp, 0x08
    if (c.eax != 0) {  // 005D342A jz 0x005D3431
        c.eax = c.eax + 0x4u;  // 005D342C add eax, 0x04
        goto loc_005D3433;  // 005D342F jmp 0x005D3433
    }
    c.eax = 0u;  // 005D3431 xor eax, eax
loc_005D3433:
    c.eax = R32(c.eax);  // 005D3433 mov eax, [eax]
    Push(c, 0xE1048244u);  // 005D3435 push 0xE1048244
    Push(c, c.eax);  // 005D343A push eax
    CallAt(c, R32(0x9221A4u), 0x005D3441);  // 005D343B call [0x009221A4]
    Push(c, 0x1u);  // 005D3441 push 0x01
    CallAt(c, 0x0011E540, 0x005D3448);  // 005D3443 call 0x0011E540
    c.edx = R32(0x921EBCu);  // 005D3448 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8A0u);  // 005D344E mov eax, [edx+0x8A0]
    c.ecx = 0u;  // 005D3454 xor ecx, ecx
    c.esp = c.esp + 0xCu;  // 005D3456 add esp, 0x0C
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005D345B setnle cl
    c.eax = c.ecx;  // 005D345E mov eax, ecx
    if (c.eax == 0) goto loc_005D348A;  // 005D3462 jz 0x005D348A
loc_005D3464:
    Push(c, 0x3E4CCCCDu);  // 005D3464 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x005D346E);  // 005D3469 call 0x0011E4F0
    c.edx = R32(0x921EBCu);  // 005D346E mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8A0u);  // 005D3474 mov eax, [edx+0x8A0]
    c.ecx = 0u;  // 005D347A xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 005D347C add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005D3481 setnle cl
    c.eax = c.ecx;  // 005D3484 mov eax, ecx
    if (c.eax != 0) goto loc_005D3464;  // 005D3488 jnz 0x005D3464
loc_005D348A:
    Push(c, c.ebx);  // 005D348A push ebx
    CallAt(c, R32(0x9221ECu), 0x005D3491);  // 005D348B call [0x009221EC]
    Push(c, c.esi);  // 005D3491 push esi
    CallAt(c, R32(0x9221ECu), 0x005D3498);  // 005D3492 call [0x009221EC]
    c.edx = R32(c.esp + 0x1Cu);  // 005D3498 mov edx, [esp+0x1C]
    Push(c, 0x0u);  // 005D349C push 0x00
    Push(c, 0xF95C2FCFu);  // 005D349E push 0xF95C2FCF
    Push(c, c.edx);  // 005D34A3 push edx
    CallAt(c, R32(0x922A34u), 0x005D34AA);  // 005D34A4 call [0x00922A34]
    c.eax = R32(0x921EBCu);  // 005D34AA mov eax, [0x00921EBC]
    c.esp = c.esp + 0x14u;  // 005D34AF add esp, 0x14
    if (c.eax != 0) {  // 005D34B4 jz 0x005D34BB
        c.eax = c.eax + 0x4u;  // 005D34B6 add eax, 0x04
        goto loc_005D34BD;  // 005D34B9 jmp 0x005D34BD
    }
    c.eax = 0u;  // 005D34BB xor eax, eax
loc_005D34BD:
    c.esi = R32(c.eax);  // 005D34BD mov esi, [eax]
    Push(c, 0xCu);  // 005D34BF push 0x0C
    CallAt(c, R32(0x922928u), 0x005D34C7);  // 005D34C1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D34C7 add esp, 0x04
    if (c.eax != 0) {  // 005D34CC jz 0x005D34E0
        W32(c.eax, 0x7F5BA0u);  // 005D34CE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BAC80u);  // 005D34D4 mov dword ptr [eax+0x04], 0x5BAC80
        W32(c.eax + 0x8u, c.esi);  // 005D34DB mov [eax+0x08], esi
        goto loc_005D34E2;  // 005D34DE jmp 0x005D34E2
    }
    c.eax = 0u;  // 005D34E0 xor eax, eax
loc_005D34E2:
    Push(c, 0x0u);  // 005D34E2 push 0x00
    Push(c, c.eax);  // 005D34E4 push eax
    Push(c, c.esi);  // 005D34E5 push esi
    Push(c, 0x0u);  // 005D34E6 push 0x00
    Push(c, 0x0u);  // 005D34E8 push 0x00
    Push(c, 0x0u);  // 005D34EA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D34F2);  // 005D34EC call [0x0092216C]
    Push(c, 0x0u);  // 005D34F2 push 0x00
    CallAt(c, R32(0x92230Cu), 0x005D34FA);  // 005D34F4 call [0x0092230C]
    Push(c, 0x3E800000u);  // 005D34FA push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x005D3504);  // 005D34FF call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 005D3504 add esp, 0x20
    Push(c, 0x80B468u);  // 005D3507 push 0x80B468
    c.ecx = c.esp + 0x14u;  // 005D350C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D3515);  // 005D3510 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 005D3515 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005D3519 push eax
    W32(c.esp + 0x3Cu, 0xAu);  // 005D351A mov dword ptr [esp+0x3C], 0x0A
    CallAt(c, R32(0x922308u), 0x005D3528);  // 005D3522 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 005D3528 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 005D352B lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.edi);  // 005D352F mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x005D3538);  // 005D3533 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005D3538 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005D353F jz 0x005D3546
        c.eax = c.eax + 0x4u;  // 005D3541 add eax, 0x04
        goto loc_005D3548;  // 005D3544 jmp 0x005D3548
    }
    c.eax = 0u;  // 005D3546 xor eax, eax
loc_005D3548:
    c.esi = R32(c.eax);  // 005D3548 mov esi, [eax]
    Push(c, 0xCu);  // 005D354A push 0x0C
    CallAt(c, R32(0x922928u), 0x005D3552);  // 005D354C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D3552 add esp, 0x04
    if (c.eax != 0) {  // 005D3557 jz 0x005D356B
        W32(c.eax, 0x7F5BA0u);  // 005D3559 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B8660u);  // 005D355F mov dword ptr [eax+0x04], 0x5B8660
        W32(c.eax + 0x8u, c.esi);  // 005D3566 mov [eax+0x08], esi
        goto loc_005D356D;  // 005D3569 jmp 0x005D356D
    }
    c.eax = 0u;  // 005D356B xor eax, eax
loc_005D356D:
    Push(c, 0x0u);  // 005D356D push 0x00
    Push(c, c.eax);  // 005D356F push eax
    Push(c, c.esi);  // 005D3570 push esi
    Push(c, 0x0u);  // 005D3571 push 0x00
    Push(c, 0x0u);  // 005D3573 push 0x00
    Push(c, 0x0u);  // 005D3575 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D357D);  // 005D3577 call [0x0092216C]
    Push(c, 0x0u);  // 005D357D push 0x00
    CallAt(c, R32(0x922848u), 0x005D3585);  // 005D357F call [0x00922848]
    c.ecx = R32(0x921EBCu);  // 005D3585 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x7F8u);  // 005D358B mov eax, [ecx+0x7F8]
    Push(c, 0x0u);  // 005D3591 push 0x00
    Push(c, c.eax);  // 005D3593 push eax
    CallAt(c, R32(0x92282Cu), 0x005D359A);  // 005D3594 call [0x0092282C]
    c.edx = R32(0x921EBCu);  // 005D359A mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005D35A0 mov eax, [edx+0x7F8]
    Push(c, 0x0u);  // 005D35A6 push 0x00
    Push(c, c.eax);  // 005D35A8 push eax
    CallAt(c, R32(0x922830u), 0x005D35AF);  // 005D35A9 call [0x00922830]
    c.esp = c.esp + 0x2Cu;  // 005D35AF add esp, 0x2C
    CallAt(c, R32(0x92284Cu), 0x005D35B8);  // 005D35B2 call [0x0092284C]
    c.ecx = R32(0x921EBCu);  // 005D35B8 mov ecx, [0x00921EBC]
    if (c.ecx != 0) {  // 005D35C0 jz 0x005D35C7
        c.ecx = c.ecx + 0x4u;  // 005D35C2 add ecx, 0x04
        goto loc_005D35C9;  // 005D35C5 jmp 0x005D35C9
    }
    c.ecx = 0u;  // 005D35C7 xor ecx, ecx
loc_005D35C9:
    c.eax = 0xF95C2FCFu;  // 005D35C9 mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 005D35CE push eax
    Push(c, c.ecx);  // 005D35CF push ecx
    c.ecx = R32(c.ecx);  // 005D35D0 mov ecx, [ecx]
    c.eax = c.esp;  // 005D35D2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D35D4 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005D35D8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005D35DF);  // 005D35DA call 0x0011E570
    c.edx = R32(0x921EBCu);  // 005D35DF mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005D35E5 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 005D35EB push eax
    CallAt(c, R32(0x92250Cu), 0x005D35F2);  // 005D35EC call [0x0092250C]
    c.eax = R32(0x921EBCu);  // 005D35F2 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005D35F7 mov eax, [eax+0x7F8]
    Push(c, 0x1u);  // 005D35FD push 0x01
    Push(c, c.eax);  // 005D35FF push eax
    CallAt(c, R32(0x92282Cu), 0x005D3606);  // 005D3600 call [0x0092282C]
    c.ecx = R32(0x921EBCu);  // 005D3606 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x7F8u);  // 005D360C mov eax, [ecx+0x7F8]
    Push(c, 0x1u);  // 005D3612 push 0x01
    Push(c, c.eax);  // 005D3614 push eax
    CallAt(c, R32(0x922830u), 0x005D361B);  // 005D3615 call [0x00922830]
    c.edx = R32(0x921EBCu);  // 005D361B mov edx, [0x00921EBC]
    c.esp = c.esp + 0x1Cu;  // 005D3621 add esp, 0x1C
    c.eax = 0x7151174u;  // 005D3624 mov eax, 0x7151174
    Push(c, c.eax);  // 005D3629 push eax
    Push(c, c.ecx);  // 005D362A push ecx
    c.ecx = R32(c.edx + 0x8D4u);  // 005D362B mov ecx, [edx+0x8D4]
    c.eax = c.esp;  // 005D3631 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D3633 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005D3637 mov [eax], ecx
    CallAt(c, 0x001AD3F0, 0x005D363E);  // 005D3639 call 0x001AD3F0
    Push(c, 0x2u);  // 005D363E push 0x02
    CallAt(c, 0x0011E540, 0x005D3645);  // 005D3640 call 0x0011E540
    c.eax = R32(0x921EBCu);  // 005D3645 mov eax, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005D364A add esp, 0x0C
    if (c.eax != 0) {  // 005D364F jz 0x005D3656
        c.eax = c.eax + 0x4u;  // 005D3651 add eax, 0x04
        goto loc_005D3658;  // 005D3654 jmp 0x005D3658
    }
    c.eax = 0u;  // 005D3656 xor eax, eax
loc_005D3658:
    c.edx = R32(c.eax);  // 005D3658 mov edx, [eax]
    Push(c, 0x80B7E315u);  // 005D365A push 0x80B7E315
    Push(c, c.edx);  // 005D365F push edx
    CallAt(c, R32(0x9221A4u), 0x005D3666);  // 005D3660 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 005D3666 add esp, 0x04
    c.ecx = c.esp;  // 005D3669 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D366B mov [esp+0x18], esp
    Push(c, 0x83B5F4u);  // 005D366F push 0x83B5F4
    CallAt(c, 0x0011EB50, 0x005D3679);  // 005D3674 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005D367E);  // 005D3679 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005D367E mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005D3683 mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x4u;  // 005D3689 add esp, 0x04
    if (int32_t(c.ecx) <= 0) goto loc_005D3761;  // 005D368E jle 0x005D3761
    c.ebp = 0u;  // 005D3694 xor ebp, ebp
    c.esi = 0x1u;  // 005D3696 mov esi, 0x01
    goto loc_005D36A0;  // 005D369B jmp 0x005D36A0
loc_005D36A0:
    c.edi = c.eax + 0x8ACu;  // 005D36A0 lea edi, [eax+0x8AC]
    c.eax = R32(c.edi + 0x8u);  // 005D36A6 mov eax, [edi+0x08]
    c.ebx = c.esi - 0x1u;  // 005D36A9 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 005D36AE jb 0x005D36BC
        c.eax = c.esi + 0x3u;  // 005D36B0 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005D36B3 push eax
        Push(c, c.esi);  // 005D36B4 push esi
        c.ecx = c.edi;  // 005D36B5 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005D36BC);  // 005D36B7 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005D36BC mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 005D36BE add eax, ebp
    c.eax = R32(c.eax);  // 005D36C0 mov eax, [eax]
    Push(c, c.eax);  // 005D36C2 push eax
    CallAt(c, R32(0x922210u), 0x005D36C9);  // 005D36C3 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005D36C9 add esp, 0x04
    if (c.eax != 0) {  // 005D36CE jz 0x005D3747
        c.edi = R32(0x921EBCu);  // 005D36D0 mov edi, [0x00921EBC]
        c.eax = R32(c.edi + 0x8B4u);  // 005D36D6 mov eax, [edi+0x8B4]
        c.edi = c.edi + 0x8ACu;  // 005D36DC add edi, 0x8AC
        if (c.ebx >= c.eax) {  // 005D36E4 jb 0x005D36F2
            c.ecx = c.esi + 0x3u;  // 005D36E6 lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 005D36E9 push ecx
            Push(c, c.esi);  // 005D36EA push esi
            c.ecx = c.edi;  // 005D36EB mov ecx, edi
            CallAt(c, 0x00015A90, 0x005D36F2);  // 005D36ED call 0x00015A90
        }
        c.eax = R32(c.edi);  // 005D36F2 mov eax, [edi]
        c.edx = R32(c.eax + c.ebp * 1);  // 005D36F4 mov edx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 005D36F7 add eax, ebp
        Push(c, 0x41800000u);  // 005D36F9 push 0x41800000
        Push(c, c.edx);  // 005D36FE push edx
        CallAt(c, R32(0x922DF4u), 0x005D3705);  // 005D36FF call [0x00922DF4]
        c.edi = R32(0x921EBCu);  // 005D3705 mov edi, [0x00921EBC]
        c.eax = R32(c.edi + 0x8B4u);  // 005D370B mov eax, [edi+0x8B4]
        c.edi = c.edi + 0x8ACu;  // 005D3711 add edi, 0x8AC
        c.esp = c.esp + 0x8u;  // 005D3717 add esp, 0x08
        if (c.ebx >= c.eax) {  // 005D371C jb 0x005D372A
            c.eax = c.esi + 0x3u;  // 005D371E lea eax, [esi+0x03]
            Push(c, c.eax);  // 005D3721 push eax
            Push(c, c.esi);  // 005D3722 push esi
            c.ecx = c.edi;  // 005D3723 mov ecx, edi
            CallAt(c, 0x00015A90, 0x005D372A);  // 005D3725 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 005D372A mov eax, [edi]
        c.ecx = R32(0x921EBCu);  // 005D372C mov ecx, [0x00921EBC]
        c.edx = R32(c.ecx + 0x7F8u);  // 005D3732 mov edx, [ecx+0x7F8]
        c.eax = c.eax + c.ebp;  // 005D3738 add eax, ebp
        c.eax = R32(c.eax);  // 005D373A mov eax, [eax]
        Push(c, c.edx);  // 005D373C push edx
        Push(c, c.eax);  // 005D373D push eax
        CallAt(c, R32(0x92268Cu), 0x005D3744);  // 005D373E call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 005D3744 add esp, 0x08
    }
    c.eax = R32(0x921EBCu);  // 005D3747 mov eax, [0x00921EBC]
    c.edx = R32(c.eax + 0x8B4u);  // 005D374C mov edx, [eax+0x8B4]
    c.esi = c.esi + 1u;  // 005D3752 inc esi
    c.ecx = c.esi - 0x1u;  // 005D3753 lea ecx, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 005D3756 add ebp, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_005D36A0;  // 005D375B jl 0x005D36A0
loc_005D3761:
    Push(c, c.ecx);  // 005D3761 push ecx
    c.ecx = c.esp;  // 005D3762 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D3764 mov [esp+0x18], esp
    Push(c, 0x83B5F4u);  // 005D3768 push 0x83B5F4
    CallAt(c, 0x0011EB50, 0x005D3772);  // 005D376D call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005D3777);  // 005D3772 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005D3777 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005D377C add esp, 0x04
    if (c.eax != 0) {  // 005D3781 jz 0x005D3788
        c.eax = c.eax + 0x4u;  // 005D3783 add eax, 0x04
        goto loc_005D378A;  // 005D3786 jmp 0x005D378A
    }
    c.eax = 0u;  // 005D3788 xor eax, eax
loc_005D378A:
    c.esi = R32(c.eax);  // 005D378A mov esi, [eax]
    Push(c, 0x10u);  // 005D378C push 0x10
    CallAt(c, R32(0x922928u), 0x005D3794);  // 005D378E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D3794 add esp, 0x04
    if (c.eax != 0) {  // 005D3799 jz 0x005D37B4
        W32(c.eax, 0x7F4A1Cu);  // 005D379B mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5BCA20u);  // 005D37A1 mov dword ptr [eax+0x04], 0x5BCA20
        W32(c.eax + 0x8u, c.esi);  // 005D37A8 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xCu);  // 005D37AB mov dword ptr [eax+0x0C], 0x0C
        goto loc_005D37B6;  // 005D37B2 jmp 0x005D37B6
    }
    c.eax = 0u;  // 005D37B4 xor eax, eax
loc_005D37B6:
    Push(c, 0x0u);  // 005D37B6 push 0x00
    Push(c, c.eax);  // 005D37B8 push eax
    Push(c, c.esi);  // 005D37B9 push esi
    Push(c, 0x0u);  // 005D37BA push 0x00
    Push(c, 0x0u);  // 005D37BC push 0x00
    Push(c, 0x0u);  // 005D37BE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D37C6);  // 005D37C0 call [0x0092216C]
    c.ecx = R32(c.esp + 0x48u);  // 005D37C6 mov ecx, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 005D37CA add esp, 0x18
    c.edi = Pop(c);  // 005D37CD pop edi
    c.esi = Pop(c);  // 005D37CE pop esi
    c.ebp = Pop(c);  // 005D37CF pop ebp
    W32(c.fs_base, c.ecx);  // 005D37D0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D37D7 pop ebx
    c.esp = c.esp + 0x2Cu;  // 005D37D8 add esp, 0x2C
    return Ret(c);  // 005D37DB ret
}

// BroLvl_gela_CheckpointBridgeCleared_WaitLoop_5D6C00 (005D6C00): a piece of BroLvl_gela_CheckpointBridgeCleared (+0x480); the texts stop c47s, gela_bunkers, pos_event1_plane_, _begin, _end; calls Scr_EndOnString, ScriptString_FromText, BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800, ScrString_AppendInt, ScriptString_ConcatText, DynArray_Resize, ScriptString_Release, Scr_Wait; the script interface's 0x9221C4, 0x922234, 0x922928, 0x92216C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_gela_CheckpointBridgeCleared_WaitLoop_5D6C00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005D6C00 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005D6C06 push 0xFFFFFFFF
    Push(c, 0x350B29u);  // 005D6C08 push 0x350B29
    Push(c, c.eax);  // 005D6C0D push eax
    c.eax = R32(0x921EBCu);  // 005D6C0E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005D6C13 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 005D6C1A sub esp, 0x2C
    Push(c, c.ebx);  // 005D6C1D push ebx
    Push(c, c.ebp);  // 005D6C1E push ebp
    Push(c, c.esi);  // 005D6C1F push esi
    c.esi = 0u;  // 005D6C20 xor esi, esi
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 005D6C24 push edi
    if (ua != ub) {  // 005D6C25 jz 0x005D6C2C
        c.ecx = c.eax + 0x4u;  // 005D6C27 lea ecx, [eax+0x04]
        goto loc_005D6C2E;  // 005D6C2A jmp 0x005D6C2E
    }
    c.ecx = 0u;  // 005D6C2C xor ecx, ecx
loc_005D6C2E:
    Push(c, 0x808D10u);  // 005D6C2E push 0x808D10
    Push(c, c.ecx);  // 005D6C33 push ecx
    c.ecx = R32(c.ecx);  // 005D6C34 mov ecx, [ecx]
    c.eax = c.esp;  // 005D6C36 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005D6C38 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 005D6C3C mov [eax], ecx
    CallAt(c, 0x0011D930, 0x005D6C43);  // 005D6C3E call 0x0011D930
    c.ebx = 0u;  // 005D6C43 xor ebx, ebx
    W32(c.esp + 0x38u, c.ebx);  // 005D6C45 mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.esi);  // 005D6C49 mov [esp+0x3C], esi
    W32(c.esp + 0x40u, c.esi);  // 005D6C4D mov [esp+0x40], esi
    c.ebp = 0u;  // 005D6C51 xor ebp, ebp
    W32(c.esp + 0x4Cu, c.esi);  // 005D6C53 mov [esp+0x4C], esi
    W32(c.esp + 0x2Cu, c.ebp);  // 005D6C57 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.esi);  // 005D6C5B mov [esp+0x30], esi
    W32(c.esp + 0x34u, c.esi);  // 005D6C5F mov [esp+0x34], esi
    c.esp = c.esp + 0x4u;  // 005D6C63 add esp, 0x04
    c.ecx = c.esp;  // 005D6C66 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005D6C68 mov [esp+0x24], esp
    Push(c, 0x80A3B0u);  // 005D6C6C push 0x80A3B0
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D6C71 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011EB50, 0x005D6C7B);  // 005D6C76 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005D6C80);  // 005D6C7B call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005D6C80 add esp, 0x04
    W32(c.esp + 0x20u, c.eax);  // 005D6C83 mov [esp+0x20], eax
    goto loc_005D6C90;  // 005D6C87 jmp 0x005D6C90
loc_005D6C90:
    Push(c, c.esi);  // 005D6C90 push esi
    c.edx = c.esp + 0x18u;  // 005D6C91 lea edx, [esp+0x18]
    Push(c, 0x80B7B4u);  // 005D6C95 push 0x80B7B4
    Push(c, c.edx);  // 005D6C9A push edx
    CallAt(c, 0x0011A7D0, 0x005D6CA0);  // 005D6C9B call 0x0011A7D0
    Push(c, 0x80B7ACu);  // 005D6CA0 push 0x80B7AC
    Push(c, c.eax);  // 005D6CA5 push eax
    c.eax = c.esp + 0x24u;  // 005D6CA6 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005D6CAA push eax
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 005D6CAB mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011EEC0, 0x005D6CB5);  // 005D6CB0 call 0x0011EEC0
    Push(c, 0x0u);  // 005D6CB5 push 0x00
    Push(c, 0x0u);  // 005D6CB7 push 0x00
    Push(c, 0x0u);  // 005D6CB9 push 0x00
    Push(c, 0xD786B4Cu);  // 005D6CBB push 0xD786B4C
    Push(c, c.eax);  // 005D6CC0 push eax
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 005D6CC1 mov byte ptr [esp+0x70], 0x03
    CallAt(c, R32(0x9221C4u), 0x005D6CCC);  // 005D6CC6 call [0x009221C4]
    c.edi = c.eax;  // 005D6CCC mov edi, eax
    c.eax = R32(c.esp + 0x64u);  // 005D6CCE mov eax, [esp+0x64]
    c.esp = c.esp + 0x2Cu;  // 005D6CD2 add esp, 0x2C
    if (c.esi >= c.eax) {  // 005D6CD7 jb 0x005D6CEE
        c.ecx = c.esi + 0x4u;  // 005D6CD9 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 005D6CDC push ecx
        c.edx = c.esi + 0x1u;  // 005D6CDD lea edx, [esi+0x01]
        Push(c, c.edx);  // 005D6CE0 push edx
        c.ecx = c.esp + 0x38u;  // 005D6CE1 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D6CEA);  // 005D6CE5 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D6CEA mov ebx, [esp+0x30]
    }
    c.ecx = c.esp + 0x10u;  // 005D6CEE lea ecx, [esp+0x10]
    W32(c.ebx + c.esi * 4, c.edi);  // 005D6CF2 mov [ebx+esi*4], edi
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 005D6CF5 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x005D6CFF);  // 005D6CFA call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005D6CFF lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 005D6D03 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011D640, 0x005D6D0D);  // 005D6D08 call 0x0011D640
    Push(c, c.esi);  // 005D6D0D push esi
    c.eax = c.esp + 0x20u;  // 005D6D0E lea eax, [esp+0x20]
    Push(c, 0x80B7B4u);  // 005D6D12 push 0x80B7B4
    Push(c, c.eax);  // 005D6D17 push eax
    CallAt(c, 0x0011A7D0, 0x005D6D1D);  // 005D6D18 call 0x0011A7D0
    Push(c, 0x80B7A4u);  // 005D6D1D push 0x80B7A4
    Push(c, c.eax);  // 005D6D22 push eax
    c.ecx = c.esp + 0x2Cu;  // 005D6D23 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005D6D27 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 005D6D28 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011EEC0, 0x005D6D32);  // 005D6D2D call 0x0011EEC0
    Push(c, 0x0u);  // 005D6D32 push 0x00
    Push(c, 0x0u);  // 005D6D34 push 0x00
    Push(c, 0x0u);  // 005D6D36 push 0x00
    Push(c, 0xD786B4Cu);  // 005D6D38 push 0xD786B4C
    Push(c, c.eax);  // 005D6D3D push eax
    W8(c.esp + 0x70u, uint8_t(0x5u));  // 005D6D3E mov byte ptr [esp+0x70], 0x05
    CallAt(c, R32(0x9221C4u), 0x005D6D49);  // 005D6D43 call [0x009221C4]
    c.edi = c.eax;  // 005D6D49 mov edi, eax
    c.eax = R32(c.esp + 0x58u);  // 005D6D4B mov eax, [esp+0x58]
    c.esp = c.esp + 0x2Cu;  // 005D6D4F add esp, 0x2C
    if (c.esi >= c.eax) {  // 005D6D54 jb 0x005D6D6B
        c.edx = c.esi + 0x4u;  // 005D6D56 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005D6D59 push edx
        c.eax = c.esi + 0x1u;  // 005D6D5A lea eax, [esi+0x01]
        Push(c, c.eax);  // 005D6D5D push eax
        c.ecx = c.esp + 0x2Cu;  // 005D6D5E lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D6D67);  // 005D6D62 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D6D67 mov ebp, [esp+0x24]
    }
    c.ecx = c.esp + 0x18u;  // 005D6D6B lea ecx, [esp+0x18]
    W32(c.ebp + c.esi * 4, c.edi);  // 005D6D6F mov [ebp+esi*4], edi
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 005D6D73 mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D640, 0x005D6D7D);  // 005D6D78 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005D6D7D lea ecx, [esp+0x1C]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 005D6D81 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011D640, 0x005D6D8B);  // 005D6D86 call 0x0011D640
    c.esi = c.esi + 1u;  // 005D6D8B inc esi
    if (int32_t(c.esi) < int32_t(0xCu)) goto loc_005D6C90;  // 005D6D8F jl 0x005D6C90
    c.edi = R32(c.esp + 0x20u);  // 005D6D95 mov edi, [esp+0x20]
    c.esp = c.esp;  // 005D6D99 lea esp, [esp]
loc_005D6DA0:
    c.ecx = R32(c.esp + 0x54u);  // 005D6DA0 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x50u);  // 005D6DA4 mov edx, [esp+0x50]
    Push(c, c.ecx);  // 005D6DA8 push ecx
    Push(c, c.edx);  // 005D6DA9 push edx
    CallAt(c, R32(0x922234u), 0x005D6DB0);  // 005D6DAA call [0x00922234]
    c.esp = c.esp + 0x8u;  // 005D6DB0 add esp, 0x08
    if (c.eax > 0xBu) goto loc_005D72AD;  // 005D6DB6 jnbe 0x005D72AD
    switch (R32(c.eax * 4 + 0x5D72C0u)) {  // 005D6DBC jmp [eax*4+0x5D72C0]
    case 0x5D6DC3u: goto loc_005D6DC3;
    case 0x5D6E28u: goto loc_005D6E28;
    case 0x5D6E91u: goto loc_005D6E91;
    case 0x5D6EFAu: goto loc_005D6EFA;
    case 0x5D6F63u: goto loc_005D6F63;
    case 0x5D6FCCu: goto loc_005D6FCC;
    case 0x5D7035u: goto loc_005D7035;
    case 0x5D709Eu: goto loc_005D709E;
    case 0x5D7107u: goto loc_005D7107;
    case 0x5D7170u: goto loc_005D7170;
    case 0x5D71D9u: goto loc_005D71D9;
    case 0x5D723Bu: goto loc_005D723B;
    default: return Jump(c, R32(c.eax * 4 + 0x5D72C0u));
    }
loc_005D6DC3:
    c.eax = R32(c.esp + 0x2Cu);  // 005D6DC3 mov eax, [esp+0x2C]
    if (int32_t(c.eax) == 0) {  // 005D6DC9 jnbe 0x005D6DDC
        Push(c, 0x4u);  // 005D6DCB push 0x04
        Push(c, 0x1u);  // 005D6DCD push 0x01
        c.ecx = c.esp + 0x2Cu;  // 005D6DCF lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D6DD8);  // 005D6DD3 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D6DD8 mov ebp, [esp+0x24]
    }
    c.eax = R32(c.esp + 0x38u);  // 005D6DDC mov eax, [esp+0x38]
    if (int32_t(c.eax) == 0) {  // 005D6DE2 jnbe 0x005D6DF5
        Push(c, 0x4u);  // 005D6DE4 push 0x04
        Push(c, 0x1u);  // 005D6DE6 push 0x01
        c.ecx = c.esp + 0x38u;  // 005D6DE8 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D6DF1);  // 005D6DEC call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D6DF1 mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx);  // 005D6DF5 mov esi, [ebx]
    Push(c, 0x14u);  // 005D6DF7 push 0x14
    CallAt(c, R32(0x922928u), 0x005D6DFF);  // 005D6DF9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D6DFF add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D6E04 jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D6E0A mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D6E10 mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D6E17 mov [eax+0x08], esi
    c.ecx = R32(c.ebp);  // 005D6E1A mov ecx, [ebp]
    W32(c.eax + 0xCu, c.ecx);  // 005D6E1D mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.edi);  // 005D6E20 mov [eax+0x10], edi
    goto loc_005D729A;  // 005D6E23 jmp 0x005D729A
loc_005D6E28:
    c.eax = R32(c.esp + 0x2Cu);  // 005D6E28 mov eax, [esp+0x2C]
    c.esi = 0x1u;  // 005D6E2C mov esi, 0x01
    if (c.eax <= c.esi) {  // 005D6E33 jnbe 0x005D6E46
        Push(c, 0x5u);  // 005D6E35 push 0x05
        Push(c, 0x2u);  // 005D6E37 push 0x02
        c.ecx = c.esp + 0x2Cu;  // 005D6E39 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D6E42);  // 005D6E3D call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D6E42 mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D6E4A jnbe 0x005D6E5D
        Push(c, 0x5u);  // 005D6E4C push 0x05
        Push(c, 0x2u);  // 005D6E4E push 0x02
        c.ecx = c.esp + 0x38u;  // 005D6E50 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D6E59);  // 005D6E54 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D6E59 mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x4u);  // 005D6E5D mov esi, [ebx+0x04]
    Push(c, 0x14u);  // 005D6E60 push 0x14
    CallAt(c, R32(0x922928u), 0x005D6E68);  // 005D6E62 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D6E68 add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D6E6D jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D6E73 mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D6E79 mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D6E80 mov [eax+0x08], esi
    c.edx = R32(c.ebp + 0x4u);  // 005D6E83 mov edx, [ebp+0x04]
    W32(c.eax + 0xCu, c.edx);  // 005D6E86 mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.edi);  // 005D6E89 mov [eax+0x10], edi
    goto loc_005D729A;  // 005D6E8C jmp 0x005D729A
loc_005D6E91:
    c.eax = R32(c.esp + 0x2Cu);  // 005D6E91 mov eax, [esp+0x2C]
    c.esi = 0x2u;  // 005D6E95 mov esi, 0x02
    if (c.eax <= c.esi) {  // 005D6E9C jnbe 0x005D6EAF
        Push(c, 0x6u);  // 005D6E9E push 0x06
        Push(c, 0x3u);  // 005D6EA0 push 0x03
        c.ecx = c.esp + 0x2Cu;  // 005D6EA2 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D6EAB);  // 005D6EA6 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D6EAB mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D6EB3 jnbe 0x005D6EC6
        Push(c, 0x6u);  // 005D6EB5 push 0x06
        Push(c, 0x3u);  // 005D6EB7 push 0x03
        c.ecx = c.esp + 0x38u;  // 005D6EB9 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D6EC2);  // 005D6EBD call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D6EC2 mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x8u);  // 005D6EC6 mov esi, [ebx+0x08]
    Push(c, 0x14u);  // 005D6EC9 push 0x14
    CallAt(c, R32(0x922928u), 0x005D6ED1);  // 005D6ECB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D6ED1 add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D6ED6 jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D6EDC mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D6EE2 mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D6EE9 mov [eax+0x08], esi
    c.ecx = R32(c.ebp + 0x8u);  // 005D6EEC mov ecx, [ebp+0x08]
    W32(c.eax + 0xCu, c.ecx);  // 005D6EEF mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.edi);  // 005D6EF2 mov [eax+0x10], edi
    goto loc_005D729A;  // 005D6EF5 jmp 0x005D729A
loc_005D6EFA:
    c.eax = R32(c.esp + 0x2Cu);  // 005D6EFA mov eax, [esp+0x2C]
    c.esi = 0x3u;  // 005D6EFE mov esi, 0x03
    if (c.eax <= c.esi) {  // 005D6F05 jnbe 0x005D6F18
        Push(c, 0x7u);  // 005D6F07 push 0x07
        Push(c, 0x4u);  // 005D6F09 push 0x04
        c.ecx = c.esp + 0x2Cu;  // 005D6F0B lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D6F14);  // 005D6F0F call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D6F14 mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D6F1C jnbe 0x005D6F2F
        Push(c, 0x7u);  // 005D6F1E push 0x07
        Push(c, 0x4u);  // 005D6F20 push 0x04
        c.ecx = c.esp + 0x38u;  // 005D6F22 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D6F2B);  // 005D6F26 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D6F2B mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0xCu);  // 005D6F2F mov esi, [ebx+0x0C]
    Push(c, 0x14u);  // 005D6F32 push 0x14
    CallAt(c, R32(0x922928u), 0x005D6F3A);  // 005D6F34 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D6F3A add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D6F3F jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D6F45 mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D6F4B mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D6F52 mov [eax+0x08], esi
    c.edx = R32(c.ebp + 0xCu);  // 005D6F55 mov edx, [ebp+0x0C]
    W32(c.eax + 0xCu, c.edx);  // 005D6F58 mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.edi);  // 005D6F5B mov [eax+0x10], edi
    goto loc_005D729A;  // 005D6F5E jmp 0x005D729A
loc_005D6F63:
    c.eax = R32(c.esp + 0x2Cu);  // 005D6F63 mov eax, [esp+0x2C]
    c.esi = 0x4u;  // 005D6F67 mov esi, 0x04
    if (c.eax <= c.esi) {  // 005D6F6E jnbe 0x005D6F81
        Push(c, 0x8u);  // 005D6F70 push 0x08
        Push(c, 0x5u);  // 005D6F72 push 0x05
        c.ecx = c.esp + 0x2Cu;  // 005D6F74 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D6F7D);  // 005D6F78 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D6F7D mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D6F85 jnbe 0x005D6F98
        Push(c, 0x8u);  // 005D6F87 push 0x08
        Push(c, 0x5u);  // 005D6F89 push 0x05
        c.ecx = c.esp + 0x38u;  // 005D6F8B lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D6F94);  // 005D6F8F call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D6F94 mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x10u);  // 005D6F98 mov esi, [ebx+0x10]
    Push(c, 0x14u);  // 005D6F9B push 0x14
    CallAt(c, R32(0x922928u), 0x005D6FA3);  // 005D6F9D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D6FA3 add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D6FA8 jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D6FAE mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D6FB4 mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D6FBB mov [eax+0x08], esi
    c.ecx = R32(c.ebp + 0x10u);  // 005D6FBE mov ecx, [ebp+0x10]
    W32(c.eax + 0xCu, c.ecx);  // 005D6FC1 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.edi);  // 005D6FC4 mov [eax+0x10], edi
    goto loc_005D729A;  // 005D6FC7 jmp 0x005D729A
loc_005D6FCC:
    c.eax = R32(c.esp + 0x2Cu);  // 005D6FCC mov eax, [esp+0x2C]
    c.esi = 0x5u;  // 005D6FD0 mov esi, 0x05
    if (c.eax <= c.esi) {  // 005D6FD7 jnbe 0x005D6FEA
        Push(c, 0x9u);  // 005D6FD9 push 0x09
        Push(c, 0x6u);  // 005D6FDB push 0x06
        c.ecx = c.esp + 0x2Cu;  // 005D6FDD lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D6FE6);  // 005D6FE1 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D6FE6 mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D6FEE jnbe 0x005D7001
        Push(c, 0x9u);  // 005D6FF0 push 0x09
        Push(c, 0x6u);  // 005D6FF2 push 0x06
        c.ecx = c.esp + 0x38u;  // 005D6FF4 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D6FFD);  // 005D6FF8 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D6FFD mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x14u);  // 005D7001 mov esi, [ebx+0x14]
    Push(c, 0x14u);  // 005D7004 push 0x14
    CallAt(c, R32(0x922928u), 0x005D700C);  // 005D7006 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D700C add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D7011 jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D7017 mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D701D mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D7024 mov [eax+0x08], esi
    c.edx = R32(c.ebp + 0x14u);  // 005D7027 mov edx, [ebp+0x14]
    W32(c.eax + 0xCu, c.edx);  // 005D702A mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.edi);  // 005D702D mov [eax+0x10], edi
    goto loc_005D729A;  // 005D7030 jmp 0x005D729A
loc_005D7035:
    c.eax = R32(c.esp + 0x2Cu);  // 005D7035 mov eax, [esp+0x2C]
    c.esi = 0x6u;  // 005D7039 mov esi, 0x06
    if (c.eax <= c.esi) {  // 005D7040 jnbe 0x005D7053
        Push(c, 0xAu);  // 005D7042 push 0x0A
        Push(c, 0x7u);  // 005D7044 push 0x07
        c.ecx = c.esp + 0x2Cu;  // 005D7046 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D704F);  // 005D704A call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D704F mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D7057 jnbe 0x005D706A
        Push(c, 0xAu);  // 005D7059 push 0x0A
        Push(c, 0x7u);  // 005D705B push 0x07
        c.ecx = c.esp + 0x38u;  // 005D705D lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D7066);  // 005D7061 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D7066 mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x18u);  // 005D706A mov esi, [ebx+0x18]
    Push(c, 0x14u);  // 005D706D push 0x14
    CallAt(c, R32(0x922928u), 0x005D7075);  // 005D706F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D7075 add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D707A jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D7080 mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D7086 mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D708D mov [eax+0x08], esi
    c.ecx = R32(c.ebp + 0x18u);  // 005D7090 mov ecx, [ebp+0x18]
    W32(c.eax + 0xCu, c.ecx);  // 005D7093 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.edi);  // 005D7096 mov [eax+0x10], edi
    goto loc_005D729A;  // 005D7099 jmp 0x005D729A
loc_005D709E:
    c.eax = R32(c.esp + 0x2Cu);  // 005D709E mov eax, [esp+0x2C]
    c.esi = 0x7u;  // 005D70A2 mov esi, 0x07
    if (c.eax <= c.esi) {  // 005D70A9 jnbe 0x005D70BC
        Push(c, 0xBu);  // 005D70AB push 0x0B
        Push(c, 0x8u);  // 005D70AD push 0x08
        c.ecx = c.esp + 0x2Cu;  // 005D70AF lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D70B8);  // 005D70B3 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D70B8 mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D70C0 jnbe 0x005D70D3
        Push(c, 0xBu);  // 005D70C2 push 0x0B
        Push(c, 0x8u);  // 005D70C4 push 0x08
        c.ecx = c.esp + 0x38u;  // 005D70C6 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D70CF);  // 005D70CA call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D70CF mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x1Cu);  // 005D70D3 mov esi, [ebx+0x1C]
    Push(c, 0x14u);  // 005D70D6 push 0x14
    CallAt(c, R32(0x922928u), 0x005D70DE);  // 005D70D8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D70DE add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D70E3 jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D70E9 mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D70EF mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D70F6 mov [eax+0x08], esi
    c.edx = R32(c.ebp + 0x1Cu);  // 005D70F9 mov edx, [ebp+0x1C]
    W32(c.eax + 0xCu, c.edx);  // 005D70FC mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.edi);  // 005D70FF mov [eax+0x10], edi
    goto loc_005D729A;  // 005D7102 jmp 0x005D729A
loc_005D7107:
    c.eax = R32(c.esp + 0x2Cu);  // 005D7107 mov eax, [esp+0x2C]
    c.esi = 0x8u;  // 005D710B mov esi, 0x08
    if (c.eax <= c.esi) {  // 005D7112 jnbe 0x005D7125
        Push(c, 0xCu);  // 005D7114 push 0x0C
        Push(c, 0x9u);  // 005D7116 push 0x09
        c.ecx = c.esp + 0x2Cu;  // 005D7118 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D7121);  // 005D711C call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D7121 mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D7129 jnbe 0x005D713C
        Push(c, 0xCu);  // 005D712B push 0x0C
        Push(c, 0x9u);  // 005D712D push 0x09
        c.ecx = c.esp + 0x38u;  // 005D712F lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D7138);  // 005D7133 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D7138 mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x20u);  // 005D713C mov esi, [ebx+0x20]
    Push(c, 0x14u);  // 005D713F push 0x14
    CallAt(c, R32(0x922928u), 0x005D7147);  // 005D7141 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D7147 add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D714C jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D7152 mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D7158 mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D715F mov [eax+0x08], esi
    c.ecx = R32(c.ebp + 0x20u);  // 005D7162 mov ecx, [ebp+0x20]
    W32(c.eax + 0xCu, c.ecx);  // 005D7165 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.edi);  // 005D7168 mov [eax+0x10], edi
    goto loc_005D729A;  // 005D716B jmp 0x005D729A
loc_005D7170:
    c.eax = R32(c.esp + 0x2Cu);  // 005D7170 mov eax, [esp+0x2C]
    c.esi = 0x9u;  // 005D7174 mov esi, 0x09
    if (c.eax <= c.esi) {  // 005D717B jnbe 0x005D718E
        Push(c, 0xDu);  // 005D717D push 0x0D
        Push(c, 0xAu);  // 005D717F push 0x0A
        c.ecx = c.esp + 0x2Cu;  // 005D7181 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D718A);  // 005D7185 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D718A mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D7192 jnbe 0x005D71A5
        Push(c, 0xDu);  // 005D7194 push 0x0D
        Push(c, 0xAu);  // 005D7196 push 0x0A
        c.ecx = c.esp + 0x38u;  // 005D7198 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D71A1);  // 005D719C call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D71A1 mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x24u);  // 005D71A5 mov esi, [ebx+0x24]
    Push(c, 0x14u);  // 005D71A8 push 0x14
    CallAt(c, R32(0x922928u), 0x005D71B0);  // 005D71AA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D71B0 add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D71B5 jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D71BB mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D71C1 mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D71C8 mov [eax+0x08], esi
    c.edx = R32(c.ebp + 0x24u);  // 005D71CB mov edx, [ebp+0x24]
    W32(c.eax + 0xCu, c.edx);  // 005D71CE mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.edi);  // 005D71D1 mov [eax+0x10], edi
    goto loc_005D729A;  // 005D71D4 jmp 0x005D729A
loc_005D71D9:
    c.eax = R32(c.esp + 0x2Cu);  // 005D71D9 mov eax, [esp+0x2C]
    c.esi = 0xAu;  // 005D71DD mov esi, 0x0A
    if (c.eax <= c.esi) {  // 005D71E4 jnbe 0x005D71F7
        Push(c, 0xEu);  // 005D71E6 push 0x0E
        Push(c, 0xBu);  // 005D71E8 push 0x0B
        c.ecx = c.esp + 0x2Cu;  // 005D71EA lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D71F3);  // 005D71EE call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D71F3 mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D71FB jnbe 0x005D720E
        Push(c, 0xEu);  // 005D71FD push 0x0E
        Push(c, 0xBu);  // 005D71FF push 0x0B
        c.ecx = c.esp + 0x38u;  // 005D7201 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D720A);  // 005D7205 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D720A mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x28u);  // 005D720E mov esi, [ebx+0x28]
    Push(c, 0x14u);  // 005D7211 push 0x14
    CallAt(c, R32(0x922928u), 0x005D7219);  // 005D7213 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D7219 add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D721E jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D7220 mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D7226 mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D722D mov [eax+0x08], esi
    c.ecx = R32(c.ebp + 0x28u);  // 005D7230 mov ecx, [ebp+0x28]
    W32(c.eax + 0xCu, c.ecx);  // 005D7233 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.edi);  // 005D7236 mov [eax+0x10], edi
    goto loc_005D729A;  // 005D7239 jmp 0x005D729A
loc_005D723B:
    if (R32(c.esp + 0x2Cu) <= 0xBu) {  // 005D7240 jnbe 0x005D7253
        Push(c, 0xFu);  // 005D7242 push 0x0F
        Push(c, 0xCu);  // 005D7244 push 0x0C
        c.ecx = c.esp + 0x2Cu;  // 005D7246 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D724F);  // 005D724A call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D724F mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= 0xBu) {  // 005D7258 jnbe 0x005D726B
        Push(c, 0xFu);  // 005D725A push 0x0F
        Push(c, 0xCu);  // 005D725C push 0x0C
        c.ecx = c.esp + 0x38u;  // 005D725E lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D7267);  // 005D7262 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D7267 mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x2Cu);  // 005D726B mov esi, [ebx+0x2C]
    Push(c, 0x14u);  // 005D726E push 0x14
    CallAt(c, R32(0x922928u), 0x005D7276);  // 005D7270 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D7276 add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D727B jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D727D mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D7283 mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D728A mov [eax+0x08], esi
    c.edx = R32(c.ebp + 0x2Cu);  // 005D728D mov edx, [ebp+0x2C]
    W32(c.eax + 0xCu, c.edx);  // 005D7290 mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.edi);  // 005D7293 mov [eax+0x10], edi
    goto loc_005D729A;  // 005D7296 jmp 0x005D729A
loc_005D7298:
    c.eax = 0u;  // 005D7298 xor eax, eax
loc_005D729A:
    Push(c, 0x0u);  // 005D729A push 0x00
    Push(c, c.eax);  // 005D729C push eax
    Push(c, c.esi);  // 005D729D push esi
    Push(c, 0x0u);  // 005D729E push 0x00
    Push(c, 0x0u);  // 005D72A0 push 0x00
    Push(c, 0x0u);  // 005D72A2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D72AA);  // 005D72A4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005D72AA add esp, 0x18
loc_005D72AD:
    c.eax = R32(c.esp + 0x58u);  // 005D72AD mov eax, [esp+0x58]
    Push(c, c.eax);  // 005D72B1 push eax
    CallAt(c, 0x0011E4F0, 0x005D72B7);  // 005D72B2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005D72B7 add esp, 0x04
    goto loc_005D6DA0;  // 005D72BA jmp 0x005D6DA0
}

// BroLvl_gela_Event2MgNest3_WaitOnObjectLoop_5D7680 (005D7680): the texts trig_evnt02_mg_nest_3, npc_event02_beach_mgnest_AI, path_event02_drone_beach_B, gela_dyn_vehicles1, pos_event2_higgins_drone, script_model, v_higgins_lcvp_intro, trig_evnt02_kcheck230, done, obj 1 - mg nest cleared, stop event 2 drone death, path_event02_drone_beach_C, 231, targetname, nod_event02_igc_denly, nod_event02_igc_hawkins, nod_event02_igc_saunders, nod_event02_igc_blackburn, SQD_KEL_ALC_02_AllClearSe, SQD_HAW_MVT_10_SquadMoveI; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_StartThread_ent_arrent_i_PROLOGUE, Scr_WaitOnObject, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0, Scr_HashName, Scr_WaitFrames, BroLvl_gela_SetFriendlyChain, Scr_WaitTill, Scr_Free; the script interface's 0x922210, 0x922B90, 0x922558, 0x922494, 0x9224A4, 0x9221C4, 0x922B20, 0x9222F0, 0x922548, 0x922BA0, 0x922BA4, 0x922928, 0x92216C, 0x9222BC, 0x9221A4, 0x9221CC, 0x922688, 0x92220C; a loop; an SEH frame
void BroLvl_gela_Event2MgNest3_WaitOnObjectLoop_5D7680(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D7680 push 0xFFFFFFFF
    Push(c, 0x350C0Fu);  // 005D7682 push 0x350C0F
    c.eax = R32(c.fs_base);  // 005D7687 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D768D push eax
    W32(c.fs_base, c.esp);  // 005D768E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 005D7695 sub esp, 0x3C
    Push(c, c.ebx);  // 005D7698 push ebx
    Push(c, c.ebp);  // 005D7699 push ebp
    Push(c, c.esi);  // 005D769A push esi
    Push(c, c.edi);  // 005D769B push edi
    Push(c, c.ecx);  // 005D769C push ecx
    c.ecx = c.esp;  // 005D769D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D769F mov [esp+0x18], esp
    Push(c, 0x80B8A8u);  // 005D76A3 push 0x80B8A8
    CallAt(c, 0x0011EB50, 0x005D76AD);  // 005D76A8 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005D76B2);  // 005D76AD call 0x005BD600
    c.ebp = 0u;  // 005D76B2 xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 005D76B4 add esp, 0x04
    W32(c.esp + 0x1Cu, c.ebp);  // 005D76B7 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 005D76BB mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 005D76BF mov [esp+0x24], ebp
    Push(c, 0x80B88Cu);  // 005D76C3 push 0x80B88C
    c.ecx = c.esp + 0x18u;  // 005D76C8 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.ebp);  // 005D76CC mov [esp+0x58], ebp
    CallAt(c, 0x0011EB50, 0x005D76D5);  // 005D76D0 call 0x0011EB50
    Push(c, c.ebp);  // 005D76D5 push ebp
    c.ecx = c.esp + 0x20u;  // 005D76D6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005D76DA push ecx
    c.eax = 0x93C97595u;  // 005D76DB mov eax, 0x93C97595
    Push(c, c.eax);  // 005D76E0 push eax
    c.edx = c.esp + 0x20u;  // 005D76E1 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005D76E5 push edx
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 005D76E6 mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011F5D0, 0x005D76F0);  // 005D76EB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D76F0 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005D76F3 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 005D76F7 mov byte ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D640, 0x005D7701);  // 005D76FC call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 005D7701 mov ecx, [esp+0x24]
    c.eax = 0u;  // 005D7705 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005D7709 setnle al
    if (c.eax == c.ebp) goto loc_005D7800;  // 005D770E jz 0x005D7800
    c.edi = 0u;  // 005D7714 xor edi, edi
    c.esi = 0x1u;  // 005D7716 mov esi, 0x01
    goto loc_005D7720;  // 005D771B jmp 0x005D7720
loc_005D7720:
    c.ebx = c.esi - 0x1u;  // 005D7720 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 005D7725 jnb 0x005D772F
        c.eax = R32(c.esp + 0x1Cu);  // 005D7727 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 005D772B add eax, edi
        goto loc_005D7744;  // 005D772D jmp 0x005D7744
    }
    c.ecx = c.esi + 0x3u;  // 005D772F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D7732 push ecx
    Push(c, c.esi);  // 005D7733 push esi
    c.ecx = c.esp + 0x24u;  // 005D7734 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005D773D);  // 005D7738 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005D773D mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 005D7741 lea eax, [edi+edx*1]
loc_005D7744:
    c.eax = R32(c.eax);  // 005D7744 mov eax, [eax]
    Push(c, c.eax);  // 005D7746 push eax
    CallAt(c, R32(0x922210u), 0x005D774D);  // 005D7747 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005D774D add esp, 0x04
    if (c.eax == 0) goto loc_005D77E4;  // 005D7752 jz 0x005D77E4
    c.xmm[0] = X86Xmm{};  // 005D7758 xorps xmm0, xmm0
    ua = c.ebx; ub = R32(c.esp + 0x24u);
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005D775F movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005D7765 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005D776B movss [esp+0x3C], xmm0
    if (ua < ub) {  // 005D7771 jnb 0x005D777B
        c.eax = R32(c.esp + 0x1Cu);  // 005D7773 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 005D7777 add eax, edi
        goto loc_005D7790;  // 005D7779 jmp 0x005D7790
    }
    c.ecx = c.esi + 0x3u;  // 005D777B lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D777E push ecx
    Push(c, c.esi);  // 005D777F push esi
    c.ecx = c.esp + 0x24u;  // 005D7780 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005D7789);  // 005D7784 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005D7789 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 005D778D lea eax, [edi+edx*1]
loc_005D7790:
    c.eax = R32(c.eax);  // 005D7790 mov eax, [eax]
    Push(c, c.eax);  // 005D7792 push eax
    CallAt(c, R32(0x922B90u), 0x005D7799);  // 005D7793 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 005D7799 add eax, 0x64
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005D779C cvtsi2ss xmm0, eax
    c.eax = R32(c.esp + 0x28u);  // 005D77A0 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 005D77A4 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005D77A9 movss [esp+0x18], xmm0
    if (ua < ub) {  // 005D77AF jnb 0x005D77BA
        c.ecx = R32(c.esp + 0x1Cu);  // 005D77B1 mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 005D77B5 lea eax, [edi+ecx*1]
        goto loc_005D77CE;  // 005D77B8 jmp 0x005D77CE
    }
    c.edx = c.esi + 0x3u;  // 005D77BA lea edx, [esi+0x03]
    Push(c, c.edx);  // 005D77BD push edx
    Push(c, c.esi);  // 005D77BE push esi
    c.ecx = c.esp + 0x24u;  // 005D77BF lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005D77C8);  // 005D77C3 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 005D77C8 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 005D77CC add eax, edi
loc_005D77CE:
    c.edx = R32(c.esp + 0x18u);  // 005D77CE mov edx, [esp+0x18]
    c.eax = R32(c.eax);  // 005D77D2 mov eax, [eax]
    c.ecx = c.esp + 0x34u;  // 005D77D4 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005D77D8 push ecx
    Push(c, c.edx);  // 005D77D9 push edx
    Push(c, c.eax);  // 005D77DA push eax
    CallAt(c, R32(0x922558u), 0x005D77E1);  // 005D77DB call [0x00922558]
    c.esp = c.esp + 0xCu;  // 005D77E1 add esp, 0x0C
loc_005D77E4:
    c.ecx = R32(c.esp + 0x24u);  // 005D77E4 mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 005D77E8 inc esi
    c.edx = 0u;  // 005D77E9 xor edx, edx
    c.eax = c.esi - 0x1u;  // 005D77EB lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005D77EE add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005D77F3 setl dl
    c.eax = c.edx;  // 005D77F6 mov eax, edx
    if (c.eax != c.ebp) goto loc_005D7720;  // 005D77FA jnz 0x005D7720
loc_005D7800:
    W32(c.esp + 0x28u, c.ebp);  // 005D7800 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 005D7804 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 005D7808 mov [esp+0x30], ebp
    c.ebx = 0x2u;  // 005D780C mov ebx, 0x02
    Push(c, 0x80B870u);  // 005D7811 push 0x80B870
    c.ecx = c.esp + 0x18u;  // 005D7816 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 005D781A mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011EB50, 0x005D7823);  // 005D781E call 0x0011EB50
    Push(c, c.ebp);  // 005D7823 push ebp
    c.ecx = c.esp + 0x2Cu;  // 005D7824 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005D7828 push ecx
    c.eax = 0x2D36ED4Eu;  // 005D7829 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D782E push eax
    c.edx = c.esp + 0x20u;  // 005D782F lea edx, [esp+0x20]
    Push(c, c.edx);  // 005D7833 push edx
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 005D7834 mov byte ptr [esp+0x64], 0x03
    CallAt(c, 0x0011F5D0, 0x005D783E);  // 005D7839 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D783E add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005D7841 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7845 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D784E);  // 005D7849 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005D784E mov eax, [0x00921EBC]
    if (c.eax != c.ebp) {  // 005D7855 jz 0x005D785C
        c.ecx = c.eax + 0x4u;  // 005D7857 lea ecx, [eax+0x04]
        goto loc_005D785E;  // 005D785A jmp 0x005D785E
    }
    c.ecx = 0u;  // 005D785C xor ecx, ecx
loc_005D785E:
    c.eax = c.esp + 0x18u;  // 005D785E lea eax, [esp+0x18]
    Push(c, c.eax);  // 005D7862 push eax
    c.edx = c.esp + 0x2Cu;  // 005D7863 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 005D7867 push edx
    Push(c, c.ecx);  // 005D7868 push ecx
    c.ecx = R32(c.ecx);  // 005D7869 mov ecx, [ecx]
    c.eax = c.esp;  // 005D786B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005D786D mov [esp+0x20], esp
    Push(c, 0x5CCCD0u);  // 005D7871 push 0x5CCCD0
    Push(c, c.ebp);  // 005D7876 push ebp
    Push(c, c.ebp);  // 005D7877 push ebp
    Push(c, c.ebp);  // 005D7878 push ebp
    Push(c, c.ebp);  // 005D7879 push ebp
    W32(c.esp + 0x38u, 0x30u);  // 005D787A mov dword ptr [esp+0x38], 0x30
    W32(c.eax, c.ecx);  // 005D7882 mov [eax], ecx
    CallAt(c, 0x0045E0C0, 0x005D7889);  // 005D7884 call 0x0045E0C0
    c.esp = c.esp + 0x20u;  // 005D7889 add esp, 0x20
    Push(c, 0x808F48u);  // 005D788C push 0x808F48
    c.ecx = c.esp + 0x18u;  // 005D7891 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D789A);  // 005D7895 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 005D789A lea edx, [esp+0x14]
    Push(c, c.edx);  // 005D789E push edx
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 005D789F mov byte ptr [esp+0x58], 0x04
    CallAt(c, R32(0x922494u), 0x005D78AA);  // 005D78A4 call [0x00922494]
    c.esi = c.eax;  // 005D78AA mov esi, eax
    Push(c, c.ebp);  // 005D78AC push ebp
    Push(c, c.esi);  // 005D78AD push esi
    CallAt(c, R32(0x9224A4u), 0x005D78B4);  // 005D78AE call [0x009224A4]
    Push(c, c.esi);  // 005D78B4 push esi
    CallAt(c, 0x0011E780, 0x005D78BA);  // 005D78B5 call 0x0011E780
    c.esp = c.esp + 0x10u;  // 005D78BA add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005D78BD lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D78C1 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D78CA);  // 005D78C5 call 0x0011D640
    Push(c, 0x80B854u);  // 005D78CA push 0x80B854
    c.ecx = c.esp + 0x18u;  // 005D78CF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D78D8);  // 005D78D3 call 0x0011EB50
    Push(c, c.ebp);  // 005D78D8 push ebp
    Push(c, c.ebp);  // 005D78D9 push ebp
    Push(c, c.ebp);  // 005D78DA push ebp
    c.eax = c.esp + 0x20u;  // 005D78DB lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005D78DF push 0xD786B4C
    Push(c, c.eax);  // 005D78E4 push eax
    W8(c.esp + 0x68u, uint8_t(0x5u));  // 005D78E5 mov byte ptr [esp+0x68], 0x05
    CallAt(c, R32(0x9221C4u), 0x005D78F0);  // 005D78EA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D78F0 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005D78F3 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 005D78F7 mov ebp, eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D78F9 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7902);  // 005D78FD call 0x0011D640
    Push(c, 0x83AB98u);  // 005D7902 push 0x83AB98
    c.ecx = c.esp + 0x18u;  // 005D7907 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D7910);  // 005D790B call 0x0011EB50
    c.ecx = c.esp + 0x40u;  // 005D7910 lea ecx, [esp+0x40]
    Push(c, c.ebp);  // 005D7914 push ebp
    Push(c, c.ecx);  // 005D7915 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x6u));  // 005D7916 mov byte ptr [esp+0x5C], 0x06
    CallAt(c, R32(0x922B20u), 0x005D7921);  // 005D791B call [0x00922B20]
    c.edx = R32(c.eax);  // 005D7921 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 005D7923 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005D7927 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 005D792A mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 005D792E mov edx, [eax+0x08]
    Push(c, 0x0u);  // 005D7931 push 0x00
    c.eax = c.esp + 0x40u;  // 005D7933 lea eax, [esp+0x40]
    Push(c, c.eax);  // 005D7937 push eax
    c.ecx = c.esp + 0x24u;  // 005D7938 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005D793C push ecx
    W32(c.esp + 0x50u, c.edx);  // 005D793D mov [esp+0x50], edx
    CallAt(c, R32(0x9222F0u), 0x005D7947);  // 005D7941 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005D7947 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005D794A lea ecx, [esp+0x14]
    c.edi = c.eax;  // 005D794E mov edi, eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7950 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7959);  // 005D7954 call 0x0011D640
    Push(c, 0x80A38Cu);  // 005D7959 push 0x80A38C
    c.ecx = c.esp + 0x18u;  // 005D795E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D7967);  // 005D7962 call 0x0011EB50
    Push(c, c.esi);  // 005D7967 push esi
    c.edx = c.esp + 0x18u;  // 005D7968 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005D796C push edx
    Push(c, c.edi);  // 005D796D push edi
    W8(c.esp + 0x60u, uint8_t(0x7u));  // 005D796E mov byte ptr [esp+0x60], 0x07
    CallAt(c, R32(0x922548u), 0x005D7979);  // 005D7973 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005D7979 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 005D797C lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7980 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7989);  // 005D7984 call 0x0011D640
    c.eax = c.esp + 0x40u;  // 005D7989 lea eax, [esp+0x40]
    Push(c, c.ebp);  // 005D798D push ebp
    Push(c, c.eax);  // 005D798E push eax
    CallAt(c, R32(0x922BA0u), 0x005D7995);  // 005D798F call [0x00922BA0]
    c.edx = R32(c.eax);  // 005D7995 mov edx, [eax]
    Push(c, c.ecx);  // 005D7997 push ecx
    c.ecx = c.esp;  // 005D7998 mov ecx, esp
    W32(c.ecx, c.edx);  // 005D799A mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 005D799C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005D799F mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 005D79A2 mov [ecx+0x04], edx
    Push(c, c.edi);  // 005D79A5 push edi
    W32(c.ecx + 0x8u, c.eax);  // 005D79A6 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x005D79AF);  // 005D79A9 call [0x00922BA4]
    Push(c, 0xCu);  // 005D79AF push 0x0C
    CallAt(c, R32(0x922928u), 0x005D79B7);  // 005D79B1 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 005D79B7 add esp, 0x14
    if (c.eax != 0) {  // 005D79BC jz 0x005D79D0
        W32(c.eax, 0x7F5BA0u);  // 005D79BE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BEF20u);  // 005D79C4 mov dword ptr [eax+0x04], 0x5BEF20
        W32(c.eax + 0x8u, c.edi);  // 005D79CB mov [eax+0x08], edi
        goto loc_005D79D2;  // 005D79CE jmp 0x005D79D2
    }
    c.eax = 0u;  // 005D79D0 xor eax, eax
loc_005D79D2:
    Push(c, 0x0u);  // 005D79D2 push 0x00
    Push(c, c.eax);  // 005D79D4 push eax
    Push(c, c.edi);  // 005D79D5 push edi
    Push(c, 0x0u);  // 005D79D6 push 0x00
    Push(c, 0x0u);  // 005D79D8 push 0x00
    Push(c, 0x0u);  // 005D79DA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D79E2);  // 005D79DC call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005D79E2 add esp, 0x14
    c.ecx = c.esp;  // 005D79E5 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D79E7 mov [esp+0x1C], esp
    Push(c, 0x80B83Cu);  // 005D79EB push 0x80B83C
    CallAt(c, 0x0011EB50, 0x005D79F5);  // 005D79F0 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005D79FA);  // 005D79F5 call 0x005C30F0
    c.esp = c.esp + 0x4u;  // 005D79FA add esp, 0x04
    Push(c, 0x83AE34u);  // 005D79FD push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 005D7A02 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D7A0B);  // 005D7A06 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 005D7A0B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005D7A0F push ecx
    Push(c, 0x5u);  // 005D7A10 push 0x05
    W8(c.esp + 0x5Cu, uint8_t(0x8u));  // 005D7A12 mov byte ptr [esp+0x5C], 0x08
    CallAt(c, R32(0x9222BCu), 0x005D7A1D);  // 005D7A17 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005D7A1D add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005D7A20 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7A24 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7A2D);  // 005D7A28 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005D7A2D mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005D7A34 jz 0x005D7A3B
        c.esi = c.eax + 0x4u;  // 005D7A36 lea esi, [eax+0x04]
        goto loc_005D7A3D;  // 005D7A39 jmp 0x005D7A3D
    }
    c.esi = 0u;  // 005D7A3B xor esi, esi
loc_005D7A3D:
    c.edx = c.esp + 0x18u;  // 005D7A3D lea edx, [esp+0x18]
    Push(c, 0x808C88u);  // 005D7A41 push 0x808C88
    Push(c, c.edx);  // 005D7A46 push edx
    CallAt(c, 0x0011D890, 0x005D7A4C);  // 005D7A47 call 0x0011D890
    c.eax = R32(c.eax);  // 005D7A4C mov eax, [eax]
    c.ecx = R32(c.esi);  // 005D7A4E mov ecx, [esi]
    Push(c, c.eax);  // 005D7A50 push eax
    Push(c, c.ecx);  // 005D7A51 push ecx
    CallAt(c, R32(0x9221A4u), 0x005D7A58);  // 005D7A52 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005D7A58 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005D7A5D add esp, 0x10
    if (c.eax != 0) {  // 005D7A62 jz 0x005D7A69
        c.esi = c.eax + 0x4u;  // 005D7A64 lea esi, [eax+0x04]
        goto loc_005D7A6B;  // 005D7A67 jmp 0x005D7A6B
    }
    c.esi = 0u;  // 005D7A69 xor esi, esi
loc_005D7A6B:
    c.eax = c.esp + 0x18u;  // 005D7A6B lea eax, [esp+0x18]
    Push(c, 0x808F98u);  // 005D7A6F push 0x808F98
    Push(c, c.eax);  // 005D7A74 push eax
    CallAt(c, 0x0011D890, 0x005D7A7A);  // 005D7A75 call 0x0011D890
    c.eax = R32(c.eax);  // 005D7A7A mov eax, [eax]
    c.ecx = R32(c.esi);  // 005D7A7C mov ecx, [esi]
    Push(c, c.eax);  // 005D7A7E push eax
    Push(c, c.ecx);  // 005D7A7F push ecx
    CallAt(c, R32(0x9221A4u), 0x005D7A86);  // 005D7A80 call [0x009221A4]
    Push(c, 0x0u);  // 005D7A86 push 0x00
    CallAt(c, 0x0011E540, 0x005D7A8D);  // 005D7A88 call 0x0011E540
    c.esp = c.esp + 0x14u;  // 005D7A8D add esp, 0x14
    Push(c, 0x80B820u);  // 005D7A90 push 0x80B820
    c.ecx = c.esp + 0x18u;  // 005D7A95 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D7A9E);  // 005D7A99 call 0x0011EB50
    Push(c, 0x0u);  // 005D7A9E push 0x00
    c.ecx = c.esp + 0x2Cu;  // 005D7AA0 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005D7AA4 push ecx
    c.eax = 0x2D36ED4Eu;  // 005D7AA5 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D7AAA push eax
    c.edx = c.esp + 0x20u;  // 005D7AAB lea edx, [esp+0x20]
    Push(c, c.edx);  // 005D7AAF push edx
    W8(c.esp + 0x64u, uint8_t(0x9u));  // 005D7AB0 mov byte ptr [esp+0x64], 0x09
    CallAt(c, 0x0011F5D0, 0x005D7ABA);  // 005D7AB5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D7ABA add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005D7ABD lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7AC1 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7ACA);  // 005D7AC5 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005D7ACA mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005D7AD1 jz 0x005D7AD8
        c.ecx = c.eax + 0x4u;  // 005D7AD3 lea ecx, [eax+0x04]
        goto loc_005D7ADA;  // 005D7AD6 jmp 0x005D7ADA
    }
    c.ecx = 0u;  // 005D7AD8 xor ecx, ecx
loc_005D7ADA:
    c.eax = c.esp + 0x18u;  // 005D7ADA lea eax, [esp+0x18]
    Push(c, c.eax);  // 005D7ADE push eax
    c.edx = c.esp + 0x2Cu;  // 005D7ADF lea edx, [esp+0x2C]
    Push(c, c.edx);  // 005D7AE3 push edx
    Push(c, c.ecx);  // 005D7AE4 push ecx
    c.ecx = R32(c.ecx);  // 005D7AE5 mov ecx, [ecx]
    c.eax = c.esp;  // 005D7AE7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005D7AE9 mov [esp+0x20], esp
    Push(c, 0x5CCCD0u);  // 005D7AED push 0x5CCCD0
    Push(c, 0x0u);  // 005D7AF2 push 0x00
    Push(c, 0x0u);  // 005D7AF4 push 0x00
    Push(c, 0x0u);  // 005D7AF6 push 0x00
    Push(c, 0x0u);  // 005D7AF8 push 0x00
    W32(c.esp + 0x38u, 0x30u);  // 005D7AFA mov dword ptr [esp+0x38], 0x30
    W32(c.eax, c.ecx);  // 005D7B02 mov [eax], ecx
    CallAt(c, 0x0045E0C0, 0x005D7B09);  // 005D7B04 call 0x0045E0C0
    c.esp = c.esp + 0x1Cu;  // 005D7B09 add esp, 0x1C
    c.ecx = c.esp;  // 005D7B0C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D7B0E mov [esp+0x1C], esp
    Push(c, 0x834B10u);  // 005D7B12 push 0x834B10
    CallAt(c, 0x0011EB50, 0x005D7B1C);  // 005D7B17 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005D7B21);  // 005D7B1C call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005D7B21 add esp, 0x04
    Push(c, 0x82DDA8u);  // 005D7B24 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 005D7B29 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005D7B32);  // 005D7B2D call 0x0011EB50
    Push(c, 0x80A7E8u);  // 005D7B32 push 0x80A7E8
    c.ecx = c.esp + 0x18u;  // 005D7B37 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0xAu));  // 005D7B3B mov byte ptr [esp+0x58], 0x0A
    CallAt(c, 0x0011EB50, 0x005D7B45);  // 005D7B40 call 0x0011EB50
    Push(c, 0x0u);  // 005D7B45 push 0x00
    Push(c, 0x0u);  // 005D7B47 push 0x00
    c.edx = c.esp + 0x20u;  // 005D7B49 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005D7B4D push edx
    c.eax = c.esp + 0x20u;  // 005D7B4E lea eax, [esp+0x20]
    Push(c, c.eax);  // 005D7B52 push eax
    W8(c.esp + 0x64u, uint8_t(0xBu));  // 005D7B53 mov byte ptr [esp+0x64], 0x0B
    CallAt(c, R32(0x9221CCu), 0x005D7B5E);  // 005D7B58 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005D7B5E add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 005D7B64 mov [esp+0x10], eax
    if (ua == ub) {  // 005D7B68 jnz 0x005D7B72
        W32(c.esp + 0x10u, 0x0u);  // 005D7B6A mov dword ptr [esp+0x10], 0x00
    }
    c.ecx = c.esp + 0x14u;  // 005D7B72 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0xAu));  // 005D7B76 mov byte ptr [esp+0x54], 0x0A
    CallAt(c, 0x0011D640, 0x005D7B80);  // 005D7B7B call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005D7B80 lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7B84 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7B8D);  // 005D7B88 call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005D7B8D mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B8u);  // 005D7B93 mov eax, [ecx+0x8B8]
    c.edx = c.esp + 0x10u;  // 005D7B99 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005D7B9D push edx
    Push(c, c.eax);  // 005D7B9E push eax
    CallAt(c, R32(0x922688u), 0x005D7BA5);  // 005D7B9F call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005D7BA5 add esp, 0x08
    Push(c, 0x82DDA8u);  // 005D7BA8 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005D7BAD lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D7BB6);  // 005D7BB1 call 0x0011EB50
    Push(c, 0x80A7D0u);  // 005D7BB6 push 0x80A7D0
    c.ecx = c.esp + 0x1Cu;  // 005D7BBB lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0xCu));  // 005D7BBF mov byte ptr [esp+0x58], 0x0C
    CallAt(c, 0x0011EB50, 0x005D7BC9);  // 005D7BC4 call 0x0011EB50
    Push(c, 0x0u);  // 005D7BC9 push 0x00
    Push(c, 0x0u);  // 005D7BCB push 0x00
    c.eax = c.esp + 0x1Cu;  // 005D7BCD lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005D7BD1 push eax
    c.ecx = c.esp + 0x24u;  // 005D7BD2 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005D7BD6 push ecx
    W8(c.esp + 0x64u, uint8_t(0xDu));  // 005D7BD7 mov byte ptr [esp+0x64], 0x0D
    CallAt(c, R32(0x9221CCu), 0x005D7BE2);  // 005D7BDC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005D7BE2 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 005D7BE8 jnz 0x005D7BEC
        c.eax = 0u;  // 005D7BEA xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 005D7BEC lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 005D7BF0 mov [esp+0x10], eax
    W8(c.esp + 0x54u, uint8_t(0xCu));  // 005D7BF4 mov byte ptr [esp+0x54], 0x0C
    CallAt(c, 0x0011D640, 0x005D7BFE);  // 005D7BF9 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005D7BFE lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7C02 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7C0B);  // 005D7C06 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005D7C0B mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005D7C11 mov eax, [edx+0x864]
    c.ecx = c.esp + 0x10u;  // 005D7C17 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005D7C1B push ecx
    Push(c, c.eax);  // 005D7C1C push eax
    CallAt(c, R32(0x922688u), 0x005D7C23);  // 005D7C1D call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005D7C23 add esp, 0x08
    Push(c, 0x82DDA8u);  // 005D7C26 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005D7C2B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D7C34);  // 005D7C2F call 0x0011EB50
    Push(c, 0x80A7B4u);  // 005D7C34 push 0x80A7B4
    c.ecx = c.esp + 0x1Cu;  // 005D7C39 lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0xEu));  // 005D7C3D mov byte ptr [esp+0x58], 0x0E
    CallAt(c, 0x0011EB50, 0x005D7C47);  // 005D7C42 call 0x0011EB50
    Push(c, 0x0u);  // 005D7C47 push 0x00
    Push(c, 0x0u);  // 005D7C49 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005D7C4B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D7C4F push edx
    c.eax = c.esp + 0x24u;  // 005D7C50 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005D7C54 push eax
    W8(c.esp + 0x64u, uint8_t(0xFu));  // 005D7C55 mov byte ptr [esp+0x64], 0x0F
    CallAt(c, R32(0x9221CCu), 0x005D7C60);  // 005D7C5A call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005D7C60 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 005D7C66 jnz 0x005D7C6A
        c.eax = 0u;  // 005D7C68 xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 005D7C6A lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 005D7C6E mov [esp+0x10], eax
    W8(c.esp + 0x54u, uint8_t(0xEu));  // 005D7C72 mov byte ptr [esp+0x54], 0x0E
    CallAt(c, 0x0011D640, 0x005D7C7C);  // 005D7C77 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005D7C7C lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7C80 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7C89);  // 005D7C84 call 0x0011D640
    c.esi = R32(0x921EBCu);  // 005D7C89 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x878u);  // 005D7C8F mov eax, [esi+0x878]
    c.esi = c.esi + 0x870u;  // 005D7C95 add esi, 0x870
    if (int32_t(c.eax) == 0) {  // 005D7C9D jnbe 0x005D7CAA
        Push(c, 0x4u);  // 005D7C9F push 0x04
        Push(c, 0x1u);  // 005D7CA1 push 0x01
        c.ecx = c.esi;  // 005D7CA3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005D7CAA);  // 005D7CA5 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005D7CAA mov esi, [esi]
    c.eax = R32(c.esi);  // 005D7CAC mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 005D7CAE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005D7CB2 push ecx
    Push(c, c.eax);  // 005D7CB3 push eax
    CallAt(c, R32(0x922688u), 0x005D7CBA);  // 005D7CB4 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005D7CBA add esp, 0x08
    Push(c, 0x82DDA8u);  // 005D7CBD push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005D7CC2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D7CCB);  // 005D7CC6 call 0x0011EB50
    Push(c, 0x80A798u);  // 005D7CCB push 0x80A798
    c.ecx = c.esp + 0x1Cu;  // 005D7CD0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0x10u));  // 005D7CD4 mov byte ptr [esp+0x58], 0x10
    CallAt(c, 0x0011EB50, 0x005D7CDE);  // 005D7CD9 call 0x0011EB50
    Push(c, 0x0u);  // 005D7CDE push 0x00
    Push(c, 0x0u);  // 005D7CE0 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005D7CE2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D7CE6 push edx
    c.eax = c.esp + 0x24u;  // 005D7CE7 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005D7CEB push eax
    W8(c.esp + 0x64u, uint8_t(0x11u));  // 005D7CEC mov byte ptr [esp+0x64], 0x11
    CallAt(c, R32(0x9221CCu), 0x005D7CF7);  // 005D7CF1 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005D7CF7 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 005D7CFD jnz 0x005D7D01
        c.eax = 0u;  // 005D7CFF xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 005D7D01 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 005D7D05 mov [esp+0x10], eax
    W8(c.esp + 0x54u, uint8_t(0x10u));  // 005D7D09 mov byte ptr [esp+0x54], 0x10
    CallAt(c, 0x0011D640, 0x005D7D13);  // 005D7D0E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005D7D13 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7D17 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7D20);  // 005D7D1B call 0x0011D640
    c.esi = R32(0x921EBCu);  // 005D7D20 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x878u);  // 005D7D26 mov eax, [esi+0x878]
    c.esi = c.esi + 0x870u;  // 005D7D2C add esi, 0x870
    if (c.eax <= 0x1u) {  // 005D7D35 jnbe 0x005D7D41
        Push(c, 0x5u);  // 005D7D37 push 0x05
        Push(c, c.ebx);  // 005D7D39 push ebx
        c.ecx = c.esi;  // 005D7D3A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005D7D41);  // 005D7D3C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005D7D41 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 005D7D43 add eax, 0x04
    c.eax = R32(c.eax);  // 005D7D46 mov eax, [eax]
    c.ecx = c.esp + 0x10u;  // 005D7D48 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005D7D4C push ecx
    Push(c, c.eax);  // 005D7D4D push eax
    CallAt(c, R32(0x922688u), 0x005D7D54);  // 005D7D4E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005D7D54 add esp, 0x08
    Push(c, 0x7F5748u);  // 005D7D57 push 0x7F5748
    c.ecx = c.esp + 0x1Cu;  // 005D7D5C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005D7D65);  // 005D7D60 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005D7D65 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005D7D6B mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005D7D71 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005D7D73 push 0x9BCFE79F
    c.ecx = c.esp + 0x20u;  // 005D7D78 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005D7D7C push ecx
    Push(c, c.eax);  // 005D7D7D push eax
    W8(c.esp + 0x64u, uint8_t(0x12u));  // 005D7D7E mov byte ptr [esp+0x64], 0x12
    CallAt(c, R32(0x92220Cu), 0x005D7D89);  // 005D7D83 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005D7D89 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005D7D8C lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7D90 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7D99);  // 005D7D94 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005D7D99 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005D7D9F mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005D7DA4 push eax
    Push(c, c.ecx);  // 005D7DA5 push ecx
    c.ecx = R32(c.edx + 0x840u);  // 005D7DA6 mov ecx, [edx+0x840]
    c.eax = c.esp;  // 005D7DAC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005D7DAE mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005D7DB2 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005D7DB9);  // 005D7DB4 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005D7DB9 add esp, 0x08
    Push(c, 0x80B804u);  // 005D7DBC push 0x80B804
    c.ecx = c.esp + 0x1Cu;  // 005D7DC1 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005D7DCA);  // 005D7DC5 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005D7DCA mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005D7DD0 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005D7DD6 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005D7DD8 push 0x9BCFE79F
    c.ecx = c.esp + 0x20u;  // 005D7DDD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005D7DE1 push ecx
    Push(c, c.eax);  // 005D7DE2 push eax
    W8(c.esp + 0x64u, uint8_t(0x13u));  // 005D7DE3 mov byte ptr [esp+0x64], 0x13
    CallAt(c, R32(0x92220Cu), 0x005D7DEE);  // 005D7DE8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005D7DEE add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005D7DF1 lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7DF5 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7DFE);  // 005D7DF9 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 005D7DFE mov eax, [esp+0x28]
    ua = c.eax;
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 005D7E04 mov byte ptr [esp+0x54], 0x00
    if (ua != 0) {  // 005D7E09 jz 0x005D7E14
        Push(c, c.eax);  // 005D7E0B push eax
        CallAt(c, 0x002F5E10, 0x005D7E11);  // 005D7E0C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D7E11 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x1Cu);  // 005D7E14 mov eax, [esp+0x1C]
    ua = c.eax;
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 005D7E1A mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (ua != 0) {  // 005D7E22 jz 0x005D7E2D
        Push(c, c.eax);  // 005D7E24 push eax
        CallAt(c, 0x002F5E10, 0x005D7E2A);  // 005D7E25 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D7E2A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 005D7E2D mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 005D7E31 pop edi
    c.esi = Pop(c);  // 005D7E32 pop esi
    c.ebp = Pop(c);  // 005D7E33 pop ebp
    W32(c.fs_base, c.ecx);  // 005D7E34 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D7E3B pop ebx
    c.esp = c.esp + 0x48u;  // 005D7E3C add esp, 0x48
    return Ret(c);  // 005D7E3F ret
}

// BroLvl_gela_Event2MgNest3_WaitOnObjectLoop_5D771D (005D771D): a piece of BroLvl_gela_Event2MgNest3 (+0x9D); the texts path_event02_drone_beach_B, gela_dyn_vehicles1, pos_event2_higgins_drone, script_model, v_higgins_lcvp_intro, trig_evnt02_kcheck230, done, obj 1 - mg nest cleared, stop event 2 drone death, path_event02_drone_beach_C, 231, targetname, nod_event02_igc_denly, nod_event02_igc_hawkins, nod_event02_igc_saunders, nod_event02_igc_blackburn, SQD_KEL_ALC_02_AllClearSe, SQD_HAW_MVT_10_SquadMoveI; calls DynArray_Resize, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_StartThread_ent_arrent_i_PROLOGUE, Scr_WaitOnObject, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0, Scr_HashName, Scr_WaitFrames, BroLvl_gela_SetFriendlyChain, Scr_WaitTill, Scr_Free; the script interface's 0x922210, 0x922B90, 0x922558, 0x922494, 0x9224A4, 0x9221C4, 0x922B20, 0x9222F0, 0x922548, 0x922BA0, 0x922BA4, 0x922928, 0x92216C, 0x9222BC, 0x9221A4, 0x9221CC, 0x922688, 0x92220C; a loop
void BroLvl_gela_Event2MgNest3_WaitOnObjectLoop_5D771D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 005D771D lea ecx, [ecx]
loc_005D7720:
    c.ebx = c.esi - 0x1u;  // 005D7720 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 005D7725 jnb 0x005D772F
        c.eax = R32(c.esp + 0x1Cu);  // 005D7727 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 005D772B add eax, edi
        goto loc_005D7744;  // 005D772D jmp 0x005D7744
    }
    c.ecx = c.esi + 0x3u;  // 005D772F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D7732 push ecx
    Push(c, c.esi);  // 005D7733 push esi
    c.ecx = c.esp + 0x24u;  // 005D7734 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005D773D);  // 005D7738 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005D773D mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 005D7741 lea eax, [edi+edx*1]
loc_005D7744:
    c.eax = R32(c.eax);  // 005D7744 mov eax, [eax]
    Push(c, c.eax);  // 005D7746 push eax
    CallAt(c, R32(0x922210u), 0x005D774D);  // 005D7747 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005D774D add esp, 0x04
    if (c.eax == 0) goto loc_005D77E4;  // 005D7752 jz 0x005D77E4
    c.xmm[0] = X86Xmm{};  // 005D7758 xorps xmm0, xmm0
    ua = c.ebx; ub = R32(c.esp + 0x24u);
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005D775F movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005D7765 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005D776B movss [esp+0x3C], xmm0
    if (ua < ub) {  // 005D7771 jnb 0x005D777B
        c.eax = R32(c.esp + 0x1Cu);  // 005D7773 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 005D7777 add eax, edi
        goto loc_005D7790;  // 005D7779 jmp 0x005D7790
    }
    c.ecx = c.esi + 0x3u;  // 005D777B lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D777E push ecx
    Push(c, c.esi);  // 005D777F push esi
    c.ecx = c.esp + 0x24u;  // 005D7780 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005D7789);  // 005D7784 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005D7789 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 005D778D lea eax, [edi+edx*1]
loc_005D7790:
    c.eax = R32(c.eax);  // 005D7790 mov eax, [eax]
    Push(c, c.eax);  // 005D7792 push eax
    CallAt(c, R32(0x922B90u), 0x005D7799);  // 005D7793 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 005D7799 add eax, 0x64
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005D779C cvtsi2ss xmm0, eax
    c.eax = R32(c.esp + 0x28u);  // 005D77A0 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 005D77A4 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005D77A9 movss [esp+0x18], xmm0
    if (ua < ub) {  // 005D77AF jnb 0x005D77BA
        c.ecx = R32(c.esp + 0x1Cu);  // 005D77B1 mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 005D77B5 lea eax, [edi+ecx*1]
        goto loc_005D77CE;  // 005D77B8 jmp 0x005D77CE
    }
    c.edx = c.esi + 0x3u;  // 005D77BA lea edx, [esi+0x03]
    Push(c, c.edx);  // 005D77BD push edx
    Push(c, c.esi);  // 005D77BE push esi
    c.ecx = c.esp + 0x24u;  // 005D77BF lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005D77C8);  // 005D77C3 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 005D77C8 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 005D77CC add eax, edi
loc_005D77CE:
    c.edx = R32(c.esp + 0x18u);  // 005D77CE mov edx, [esp+0x18]
    c.eax = R32(c.eax);  // 005D77D2 mov eax, [eax]
    c.ecx = c.esp + 0x34u;  // 005D77D4 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005D77D8 push ecx
    Push(c, c.edx);  // 005D77D9 push edx
    Push(c, c.eax);  // 005D77DA push eax
    CallAt(c, R32(0x922558u), 0x005D77E1);  // 005D77DB call [0x00922558]
    c.esp = c.esp + 0xCu;  // 005D77E1 add esp, 0x0C
loc_005D77E4:
    c.ecx = R32(c.esp + 0x24u);  // 005D77E4 mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 005D77E8 inc esi
    c.edx = 0u;  // 005D77E9 xor edx, edx
    c.eax = c.esi - 0x1u;  // 005D77EB lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005D77EE add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005D77F3 setl dl
    c.eax = c.edx;  // 005D77F6 mov eax, edx
    if (c.eax != c.ebp) goto loc_005D7720;  // 005D77FA jnz 0x005D7720
    W32(c.esp + 0x28u, c.ebp);  // 005D7800 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 005D7804 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 005D7808 mov [esp+0x30], ebp
    c.ebx = 0x2u;  // 005D780C mov ebx, 0x02
    Push(c, 0x80B870u);  // 005D7811 push 0x80B870
    c.ecx = c.esp + 0x18u;  // 005D7816 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 005D781A mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011EB50, 0x005D7823);  // 005D781E call 0x0011EB50
    Push(c, c.ebp);  // 005D7823 push ebp
    c.ecx = c.esp + 0x2Cu;  // 005D7824 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005D7828 push ecx
    c.eax = 0x2D36ED4Eu;  // 005D7829 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D782E push eax
    c.edx = c.esp + 0x20u;  // 005D782F lea edx, [esp+0x20]
    Push(c, c.edx);  // 005D7833 push edx
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 005D7834 mov byte ptr [esp+0x64], 0x03
    CallAt(c, 0x0011F5D0, 0x005D783E);  // 005D7839 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D783E add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005D7841 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7845 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D784E);  // 005D7849 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005D784E mov eax, [0x00921EBC]
    if (c.eax != c.ebp) {  // 005D7855 jz 0x005D785C
        c.ecx = c.eax + 0x4u;  // 005D7857 lea ecx, [eax+0x04]
        goto loc_005D785E;  // 005D785A jmp 0x005D785E
    }
    c.ecx = 0u;  // 005D785C xor ecx, ecx
loc_005D785E:
    c.eax = c.esp + 0x18u;  // 005D785E lea eax, [esp+0x18]
    Push(c, c.eax);  // 005D7862 push eax
    c.edx = c.esp + 0x2Cu;  // 005D7863 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 005D7867 push edx
    Push(c, c.ecx);  // 005D7868 push ecx
    c.ecx = R32(c.ecx);  // 005D7869 mov ecx, [ecx]
    c.eax = c.esp;  // 005D786B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005D786D mov [esp+0x20], esp
    Push(c, 0x5CCCD0u);  // 005D7871 push 0x5CCCD0
    Push(c, c.ebp);  // 005D7876 push ebp
    Push(c, c.ebp);  // 005D7877 push ebp
    Push(c, c.ebp);  // 005D7878 push ebp
    Push(c, c.ebp);  // 005D7879 push ebp
    W32(c.esp + 0x38u, 0x30u);  // 005D787A mov dword ptr [esp+0x38], 0x30
    W32(c.eax, c.ecx);  // 005D7882 mov [eax], ecx
    CallAt(c, 0x0045E0C0, 0x005D7889);  // 005D7884 call 0x0045E0C0
    c.esp = c.esp + 0x20u;  // 005D7889 add esp, 0x20
    Push(c, 0x808F48u);  // 005D788C push 0x808F48
    c.ecx = c.esp + 0x18u;  // 005D7891 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D789A);  // 005D7895 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 005D789A lea edx, [esp+0x14]
    Push(c, c.edx);  // 005D789E push edx
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 005D789F mov byte ptr [esp+0x58], 0x04
    CallAt(c, R32(0x922494u), 0x005D78AA);  // 005D78A4 call [0x00922494]
    c.esi = c.eax;  // 005D78AA mov esi, eax
    Push(c, c.ebp);  // 005D78AC push ebp
    Push(c, c.esi);  // 005D78AD push esi
    CallAt(c, R32(0x9224A4u), 0x005D78B4);  // 005D78AE call [0x009224A4]
    Push(c, c.esi);  // 005D78B4 push esi
    CallAt(c, 0x0011E780, 0x005D78BA);  // 005D78B5 call 0x0011E780
    c.esp = c.esp + 0x10u;  // 005D78BA add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005D78BD lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D78C1 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D78CA);  // 005D78C5 call 0x0011D640
    Push(c, 0x80B854u);  // 005D78CA push 0x80B854
    c.ecx = c.esp + 0x18u;  // 005D78CF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D78D8);  // 005D78D3 call 0x0011EB50
    Push(c, c.ebp);  // 005D78D8 push ebp
    Push(c, c.ebp);  // 005D78D9 push ebp
    Push(c, c.ebp);  // 005D78DA push ebp
    c.eax = c.esp + 0x20u;  // 005D78DB lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005D78DF push 0xD786B4C
    Push(c, c.eax);  // 005D78E4 push eax
    W8(c.esp + 0x68u, uint8_t(0x5u));  // 005D78E5 mov byte ptr [esp+0x68], 0x05
    CallAt(c, R32(0x9221C4u), 0x005D78F0);  // 005D78EA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D78F0 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005D78F3 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 005D78F7 mov ebp, eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D78F9 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7902);  // 005D78FD call 0x0011D640
    Push(c, 0x83AB98u);  // 005D7902 push 0x83AB98
    c.ecx = c.esp + 0x18u;  // 005D7907 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D7910);  // 005D790B call 0x0011EB50
    c.ecx = c.esp + 0x40u;  // 005D7910 lea ecx, [esp+0x40]
    Push(c, c.ebp);  // 005D7914 push ebp
    Push(c, c.ecx);  // 005D7915 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x6u));  // 005D7916 mov byte ptr [esp+0x5C], 0x06
    CallAt(c, R32(0x922B20u), 0x005D7921);  // 005D791B call [0x00922B20]
    c.edx = R32(c.eax);  // 005D7921 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 005D7923 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005D7927 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 005D792A mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 005D792E mov edx, [eax+0x08]
    Push(c, 0x0u);  // 005D7931 push 0x00
    c.eax = c.esp + 0x40u;  // 005D7933 lea eax, [esp+0x40]
    Push(c, c.eax);  // 005D7937 push eax
    c.ecx = c.esp + 0x24u;  // 005D7938 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005D793C push ecx
    W32(c.esp + 0x50u, c.edx);  // 005D793D mov [esp+0x50], edx
    CallAt(c, R32(0x9222F0u), 0x005D7947);  // 005D7941 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005D7947 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005D794A lea ecx, [esp+0x14]
    c.edi = c.eax;  // 005D794E mov edi, eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7950 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7959);  // 005D7954 call 0x0011D640
    Push(c, 0x80A38Cu);  // 005D7959 push 0x80A38C
    c.ecx = c.esp + 0x18u;  // 005D795E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D7967);  // 005D7962 call 0x0011EB50
    Push(c, c.esi);  // 005D7967 push esi
    c.edx = c.esp + 0x18u;  // 005D7968 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005D796C push edx
    Push(c, c.edi);  // 005D796D push edi
    W8(c.esp + 0x60u, uint8_t(0x7u));  // 005D796E mov byte ptr [esp+0x60], 0x07
    CallAt(c, R32(0x922548u), 0x005D7979);  // 005D7973 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005D7979 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 005D797C lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7980 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7989);  // 005D7984 call 0x0011D640
    c.eax = c.esp + 0x40u;  // 005D7989 lea eax, [esp+0x40]
    Push(c, c.ebp);  // 005D798D push ebp
    Push(c, c.eax);  // 005D798E push eax
    CallAt(c, R32(0x922BA0u), 0x005D7995);  // 005D798F call [0x00922BA0]
    c.edx = R32(c.eax);  // 005D7995 mov edx, [eax]
    Push(c, c.ecx);  // 005D7997 push ecx
    c.ecx = c.esp;  // 005D7998 mov ecx, esp
    W32(c.ecx, c.edx);  // 005D799A mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 005D799C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005D799F mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 005D79A2 mov [ecx+0x04], edx
    Push(c, c.edi);  // 005D79A5 push edi
    W32(c.ecx + 0x8u, c.eax);  // 005D79A6 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x005D79AF);  // 005D79A9 call [0x00922BA4]
    Push(c, 0xCu);  // 005D79AF push 0x0C
    CallAt(c, R32(0x922928u), 0x005D79B7);  // 005D79B1 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 005D79B7 add esp, 0x14
    if (c.eax != 0) {  // 005D79BC jz 0x005D79D0
        W32(c.eax, 0x7F5BA0u);  // 005D79BE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BEF20u);  // 005D79C4 mov dword ptr [eax+0x04], 0x5BEF20
        W32(c.eax + 0x8u, c.edi);  // 005D79CB mov [eax+0x08], edi
        goto loc_005D79D2;  // 005D79CE jmp 0x005D79D2
    }
    c.eax = 0u;  // 005D79D0 xor eax, eax
loc_005D79D2:
    Push(c, 0x0u);  // 005D79D2 push 0x00
    Push(c, c.eax);  // 005D79D4 push eax
    Push(c, c.edi);  // 005D79D5 push edi
    Push(c, 0x0u);  // 005D79D6 push 0x00
    Push(c, 0x0u);  // 005D79D8 push 0x00
    Push(c, 0x0u);  // 005D79DA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D79E2);  // 005D79DC call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005D79E2 add esp, 0x14
    c.ecx = c.esp;  // 005D79E5 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D79E7 mov [esp+0x1C], esp
    Push(c, 0x80B83Cu);  // 005D79EB push 0x80B83C
    CallAt(c, 0x0011EB50, 0x005D79F5);  // 005D79F0 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005D79FA);  // 005D79F5 call 0x005C30F0
    c.esp = c.esp + 0x4u;  // 005D79FA add esp, 0x04
    Push(c, 0x83AE34u);  // 005D79FD push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 005D7A02 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D7A0B);  // 005D7A06 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 005D7A0B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005D7A0F push ecx
    Push(c, 0x5u);  // 005D7A10 push 0x05
    W8(c.esp + 0x5Cu, uint8_t(0x8u));  // 005D7A12 mov byte ptr [esp+0x5C], 0x08
    CallAt(c, R32(0x9222BCu), 0x005D7A1D);  // 005D7A17 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005D7A1D add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005D7A20 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7A24 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7A2D);  // 005D7A28 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005D7A2D mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005D7A34 jz 0x005D7A3B
        c.esi = c.eax + 0x4u;  // 005D7A36 lea esi, [eax+0x04]
        goto loc_005D7A3D;  // 005D7A39 jmp 0x005D7A3D
    }
    c.esi = 0u;  // 005D7A3B xor esi, esi
loc_005D7A3D:
    c.edx = c.esp + 0x18u;  // 005D7A3D lea edx, [esp+0x18]
    Push(c, 0x808C88u);  // 005D7A41 push 0x808C88
    Push(c, c.edx);  // 005D7A46 push edx
    CallAt(c, 0x0011D890, 0x005D7A4C);  // 005D7A47 call 0x0011D890
    c.eax = R32(c.eax);  // 005D7A4C mov eax, [eax]
    c.ecx = R32(c.esi);  // 005D7A4E mov ecx, [esi]
    Push(c, c.eax);  // 005D7A50 push eax
    Push(c, c.ecx);  // 005D7A51 push ecx
    CallAt(c, R32(0x9221A4u), 0x005D7A58);  // 005D7A52 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005D7A58 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005D7A5D add esp, 0x10
    if (c.eax != 0) {  // 005D7A62 jz 0x005D7A69
        c.esi = c.eax + 0x4u;  // 005D7A64 lea esi, [eax+0x04]
        goto loc_005D7A6B;  // 005D7A67 jmp 0x005D7A6B
    }
    c.esi = 0u;  // 005D7A69 xor esi, esi
loc_005D7A6B:
    c.eax = c.esp + 0x18u;  // 005D7A6B lea eax, [esp+0x18]
    Push(c, 0x808F98u);  // 005D7A6F push 0x808F98
    Push(c, c.eax);  // 005D7A74 push eax
    CallAt(c, 0x0011D890, 0x005D7A7A);  // 005D7A75 call 0x0011D890
    c.eax = R32(c.eax);  // 005D7A7A mov eax, [eax]
    c.ecx = R32(c.esi);  // 005D7A7C mov ecx, [esi]
    Push(c, c.eax);  // 005D7A7E push eax
    Push(c, c.ecx);  // 005D7A7F push ecx
    CallAt(c, R32(0x9221A4u), 0x005D7A86);  // 005D7A80 call [0x009221A4]
    Push(c, 0x0u);  // 005D7A86 push 0x00
    CallAt(c, 0x0011E540, 0x005D7A8D);  // 005D7A88 call 0x0011E540
    c.esp = c.esp + 0x14u;  // 005D7A8D add esp, 0x14
    Push(c, 0x80B820u);  // 005D7A90 push 0x80B820
    c.ecx = c.esp + 0x18u;  // 005D7A95 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D7A9E);  // 005D7A99 call 0x0011EB50
    Push(c, 0x0u);  // 005D7A9E push 0x00
    c.ecx = c.esp + 0x2Cu;  // 005D7AA0 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005D7AA4 push ecx
    c.eax = 0x2D36ED4Eu;  // 005D7AA5 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D7AAA push eax
    c.edx = c.esp + 0x20u;  // 005D7AAB lea edx, [esp+0x20]
    Push(c, c.edx);  // 005D7AAF push edx
    W8(c.esp + 0x64u, uint8_t(0x9u));  // 005D7AB0 mov byte ptr [esp+0x64], 0x09
    CallAt(c, 0x0011F5D0, 0x005D7ABA);  // 005D7AB5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D7ABA add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005D7ABD lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7AC1 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7ACA);  // 005D7AC5 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005D7ACA mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005D7AD1 jz 0x005D7AD8
        c.ecx = c.eax + 0x4u;  // 005D7AD3 lea ecx, [eax+0x04]
        goto loc_005D7ADA;  // 005D7AD6 jmp 0x005D7ADA
    }
    c.ecx = 0u;  // 005D7AD8 xor ecx, ecx
loc_005D7ADA:
    c.eax = c.esp + 0x18u;  // 005D7ADA lea eax, [esp+0x18]
    Push(c, c.eax);  // 005D7ADE push eax
    c.edx = c.esp + 0x2Cu;  // 005D7ADF lea edx, [esp+0x2C]
    Push(c, c.edx);  // 005D7AE3 push edx
    Push(c, c.ecx);  // 005D7AE4 push ecx
    c.ecx = R32(c.ecx);  // 005D7AE5 mov ecx, [ecx]
    c.eax = c.esp;  // 005D7AE7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005D7AE9 mov [esp+0x20], esp
    Push(c, 0x5CCCD0u);  // 005D7AED push 0x5CCCD0
    Push(c, 0x0u);  // 005D7AF2 push 0x00
    Push(c, 0x0u);  // 005D7AF4 push 0x00
    Push(c, 0x0u);  // 005D7AF6 push 0x00
    Push(c, 0x0u);  // 005D7AF8 push 0x00
    W32(c.esp + 0x38u, 0x30u);  // 005D7AFA mov dword ptr [esp+0x38], 0x30
    W32(c.eax, c.ecx);  // 005D7B02 mov [eax], ecx
    CallAt(c, 0x0045E0C0, 0x005D7B09);  // 005D7B04 call 0x0045E0C0
    c.esp = c.esp + 0x1Cu;  // 005D7B09 add esp, 0x1C
    c.ecx = c.esp;  // 005D7B0C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D7B0E mov [esp+0x1C], esp
    Push(c, 0x834B10u);  // 005D7B12 push 0x834B10
    CallAt(c, 0x0011EB50, 0x005D7B1C);  // 005D7B17 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005D7B21);  // 005D7B1C call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005D7B21 add esp, 0x04
    Push(c, 0x82DDA8u);  // 005D7B24 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 005D7B29 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005D7B32);  // 005D7B2D call 0x0011EB50
    Push(c, 0x80A7E8u);  // 005D7B32 push 0x80A7E8
    c.ecx = c.esp + 0x18u;  // 005D7B37 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0xAu));  // 005D7B3B mov byte ptr [esp+0x58], 0x0A
    CallAt(c, 0x0011EB50, 0x005D7B45);  // 005D7B40 call 0x0011EB50
    Push(c, 0x0u);  // 005D7B45 push 0x00
    Push(c, 0x0u);  // 005D7B47 push 0x00
    c.edx = c.esp + 0x20u;  // 005D7B49 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005D7B4D push edx
    c.eax = c.esp + 0x20u;  // 005D7B4E lea eax, [esp+0x20]
    Push(c, c.eax);  // 005D7B52 push eax
    W8(c.esp + 0x64u, uint8_t(0xBu));  // 005D7B53 mov byte ptr [esp+0x64], 0x0B
    CallAt(c, R32(0x9221CCu), 0x005D7B5E);  // 005D7B58 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005D7B5E add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 005D7B64 mov [esp+0x10], eax
    if (ua == ub) {  // 005D7B68 jnz 0x005D7B72
        W32(c.esp + 0x10u, 0x0u);  // 005D7B6A mov dword ptr [esp+0x10], 0x00
    }
    c.ecx = c.esp + 0x14u;  // 005D7B72 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0xAu));  // 005D7B76 mov byte ptr [esp+0x54], 0x0A
    CallAt(c, 0x0011D640, 0x005D7B80);  // 005D7B7B call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005D7B80 lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7B84 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7B8D);  // 005D7B88 call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005D7B8D mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B8u);  // 005D7B93 mov eax, [ecx+0x8B8]
    c.edx = c.esp + 0x10u;  // 005D7B99 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005D7B9D push edx
    Push(c, c.eax);  // 005D7B9E push eax
    CallAt(c, R32(0x922688u), 0x005D7BA5);  // 005D7B9F call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005D7BA5 add esp, 0x08
    Push(c, 0x82DDA8u);  // 005D7BA8 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005D7BAD lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D7BB6);  // 005D7BB1 call 0x0011EB50
    Push(c, 0x80A7D0u);  // 005D7BB6 push 0x80A7D0
    c.ecx = c.esp + 0x1Cu;  // 005D7BBB lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0xCu));  // 005D7BBF mov byte ptr [esp+0x58], 0x0C
    CallAt(c, 0x0011EB50, 0x005D7BC9);  // 005D7BC4 call 0x0011EB50
    Push(c, 0x0u);  // 005D7BC9 push 0x00
    Push(c, 0x0u);  // 005D7BCB push 0x00
    c.eax = c.esp + 0x1Cu;  // 005D7BCD lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005D7BD1 push eax
    c.ecx = c.esp + 0x24u;  // 005D7BD2 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005D7BD6 push ecx
    W8(c.esp + 0x64u, uint8_t(0xDu));  // 005D7BD7 mov byte ptr [esp+0x64], 0x0D
    CallAt(c, R32(0x9221CCu), 0x005D7BE2);  // 005D7BDC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005D7BE2 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 005D7BE8 jnz 0x005D7BEC
        c.eax = 0u;  // 005D7BEA xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 005D7BEC lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 005D7BF0 mov [esp+0x10], eax
    W8(c.esp + 0x54u, uint8_t(0xCu));  // 005D7BF4 mov byte ptr [esp+0x54], 0x0C
    CallAt(c, 0x0011D640, 0x005D7BFE);  // 005D7BF9 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005D7BFE lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7C02 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7C0B);  // 005D7C06 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005D7C0B mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005D7C11 mov eax, [edx+0x864]
    c.ecx = c.esp + 0x10u;  // 005D7C17 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005D7C1B push ecx
    Push(c, c.eax);  // 005D7C1C push eax
    CallAt(c, R32(0x922688u), 0x005D7C23);  // 005D7C1D call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005D7C23 add esp, 0x08
    Push(c, 0x82DDA8u);  // 005D7C26 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005D7C2B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D7C34);  // 005D7C2F call 0x0011EB50
    Push(c, 0x80A7B4u);  // 005D7C34 push 0x80A7B4
    c.ecx = c.esp + 0x1Cu;  // 005D7C39 lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0xEu));  // 005D7C3D mov byte ptr [esp+0x58], 0x0E
    CallAt(c, 0x0011EB50, 0x005D7C47);  // 005D7C42 call 0x0011EB50
    Push(c, 0x0u);  // 005D7C47 push 0x00
    Push(c, 0x0u);  // 005D7C49 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005D7C4B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D7C4F push edx
    c.eax = c.esp + 0x24u;  // 005D7C50 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005D7C54 push eax
    W8(c.esp + 0x64u, uint8_t(0xFu));  // 005D7C55 mov byte ptr [esp+0x64], 0x0F
    CallAt(c, R32(0x9221CCu), 0x005D7C60);  // 005D7C5A call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005D7C60 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 005D7C66 jnz 0x005D7C6A
        c.eax = 0u;  // 005D7C68 xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 005D7C6A lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 005D7C6E mov [esp+0x10], eax
    W8(c.esp + 0x54u, uint8_t(0xEu));  // 005D7C72 mov byte ptr [esp+0x54], 0x0E
    CallAt(c, 0x0011D640, 0x005D7C7C);  // 005D7C77 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005D7C7C lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7C80 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7C89);  // 005D7C84 call 0x0011D640
    c.esi = R32(0x921EBCu);  // 005D7C89 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x878u);  // 005D7C8F mov eax, [esi+0x878]
    c.esi = c.esi + 0x870u;  // 005D7C95 add esi, 0x870
    if (int32_t(c.eax) == 0) {  // 005D7C9D jnbe 0x005D7CAA
        Push(c, 0x4u);  // 005D7C9F push 0x04
        Push(c, 0x1u);  // 005D7CA1 push 0x01
        c.ecx = c.esi;  // 005D7CA3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005D7CAA);  // 005D7CA5 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005D7CAA mov esi, [esi]
    c.eax = R32(c.esi);  // 005D7CAC mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 005D7CAE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005D7CB2 push ecx
    Push(c, c.eax);  // 005D7CB3 push eax
    CallAt(c, R32(0x922688u), 0x005D7CBA);  // 005D7CB4 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005D7CBA add esp, 0x08
    Push(c, 0x82DDA8u);  // 005D7CBD push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005D7CC2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D7CCB);  // 005D7CC6 call 0x0011EB50
    Push(c, 0x80A798u);  // 005D7CCB push 0x80A798
    c.ecx = c.esp + 0x1Cu;  // 005D7CD0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0x10u));  // 005D7CD4 mov byte ptr [esp+0x58], 0x10
    CallAt(c, 0x0011EB50, 0x005D7CDE);  // 005D7CD9 call 0x0011EB50
    Push(c, 0x0u);  // 005D7CDE push 0x00
    Push(c, 0x0u);  // 005D7CE0 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005D7CE2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D7CE6 push edx
    c.eax = c.esp + 0x24u;  // 005D7CE7 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005D7CEB push eax
    W8(c.esp + 0x64u, uint8_t(0x11u));  // 005D7CEC mov byte ptr [esp+0x64], 0x11
    CallAt(c, R32(0x9221CCu), 0x005D7CF7);  // 005D7CF1 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005D7CF7 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 005D7CFD jnz 0x005D7D01
        c.eax = 0u;  // 005D7CFF xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 005D7D01 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 005D7D05 mov [esp+0x10], eax
    W8(c.esp + 0x54u, uint8_t(0x10u));  // 005D7D09 mov byte ptr [esp+0x54], 0x10
    CallAt(c, 0x0011D640, 0x005D7D13);  // 005D7D0E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005D7D13 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7D17 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7D20);  // 005D7D1B call 0x0011D640
    c.esi = R32(0x921EBCu);  // 005D7D20 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x878u);  // 005D7D26 mov eax, [esi+0x878]
    c.esi = c.esi + 0x870u;  // 005D7D2C add esi, 0x870
    if (c.eax <= 0x1u) {  // 005D7D35 jnbe 0x005D7D41
        Push(c, 0x5u);  // 005D7D37 push 0x05
        Push(c, c.ebx);  // 005D7D39 push ebx
        c.ecx = c.esi;  // 005D7D3A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005D7D41);  // 005D7D3C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005D7D41 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 005D7D43 add eax, 0x04
    c.eax = R32(c.eax);  // 005D7D46 mov eax, [eax]
    c.ecx = c.esp + 0x10u;  // 005D7D48 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005D7D4C push ecx
    Push(c, c.eax);  // 005D7D4D push eax
    CallAt(c, R32(0x922688u), 0x005D7D54);  // 005D7D4E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005D7D54 add esp, 0x08
    Push(c, 0x7F5748u);  // 005D7D57 push 0x7F5748
    c.ecx = c.esp + 0x1Cu;  // 005D7D5C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005D7D65);  // 005D7D60 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005D7D65 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005D7D6B mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005D7D71 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005D7D73 push 0x9BCFE79F
    c.ecx = c.esp + 0x20u;  // 005D7D78 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005D7D7C push ecx
    Push(c, c.eax);  // 005D7D7D push eax
    W8(c.esp + 0x64u, uint8_t(0x12u));  // 005D7D7E mov byte ptr [esp+0x64], 0x12
    CallAt(c, R32(0x92220Cu), 0x005D7D89);  // 005D7D83 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005D7D89 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005D7D8C lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7D90 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7D99);  // 005D7D94 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005D7D99 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005D7D9F mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005D7DA4 push eax
    Push(c, c.ecx);  // 005D7DA5 push ecx
    c.ecx = R32(c.edx + 0x840u);  // 005D7DA6 mov ecx, [edx+0x840]
    c.eax = c.esp;  // 005D7DAC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005D7DAE mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005D7DB2 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005D7DB9);  // 005D7DB4 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005D7DB9 add esp, 0x08
    Push(c, 0x80B804u);  // 005D7DBC push 0x80B804
    c.ecx = c.esp + 0x1Cu;  // 005D7DC1 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005D7DCA);  // 005D7DC5 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005D7DCA mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005D7DD0 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005D7DD6 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005D7DD8 push 0x9BCFE79F
    c.ecx = c.esp + 0x20u;  // 005D7DDD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005D7DE1 push ecx
    Push(c, c.eax);  // 005D7DE2 push eax
    W8(c.esp + 0x64u, uint8_t(0x13u));  // 005D7DE3 mov byte ptr [esp+0x64], 0x13
    CallAt(c, R32(0x92220Cu), 0x005D7DEE);  // 005D7DE8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005D7DEE add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005D7DF1 lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D7DF5 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D7DFE);  // 005D7DF9 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 005D7DFE mov eax, [esp+0x28]
    ua = c.eax;
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 005D7E04 mov byte ptr [esp+0x54], 0x00
    if (ua != 0) {  // 005D7E09 jz 0x005D7E14
        Push(c, c.eax);  // 005D7E0B push eax
        CallAt(c, 0x002F5E10, 0x005D7E11);  // 005D7E0C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D7E11 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x1Cu);  // 005D7E14 mov eax, [esp+0x1C]
    ua = c.eax;
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 005D7E1A mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (ua != 0) {  // 005D7E22 jz 0x005D7E2D
        Push(c, c.eax);  // 005D7E24 push eax
        CallAt(c, 0x002F5E10, 0x005D7E2A);  // 005D7E25 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D7E2A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 005D7E2D mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 005D7E31 pop edi
    c.esi = Pop(c);  // 005D7E32 pop esi
    c.ebp = Pop(c);  // 005D7E33 pop ebp
    W32(c.fs_base, c.ecx);  // 005D7E34 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D7E3B pop ebx
    c.esp = c.esp + 0x48u;  // 005D7E3C add esp, 0x48
    return Ret(c);  // 005D7E3F ret
}

// BroLvl_gela_Event2BeforeIgc_WaitLoop_5D8410 (005D8410): the texts stop event 2 drone death, event 2 mg D neutralized, trig_evnt02_trigs_before_igc, npc_event02_brbwire_spawners, npc_event02_suppress_target, checkpoint, event02_igc_end, 240, gela_Characters, c_hawksic1_lod2, pos_igc_tag_player, trig_evnt02_bwire, pos_event02_bwire_exp, exp_barbwire, Bazooka_Blow_Wire, ent_event02_bwire, ent_event02_bwire_sb_d; calls Scr_HashName, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Wait, PtrVector_Assign_PROLOGUE_45C270, BroLvl_gela_DynArray_Resize_Free_5D59F0, ScrValue_GetString22D8, ScriptString_Equals, BroLvl_gela_ObjectiveThread, BroLvl_gela_SetFriendlyChain, Scr_WaitOnObject, BroLvl_gela_GetEntArray_ScrWait_NotifyName_trigger, Scr_WaitFrames, Scr_Free; the script interface's 0x9221A4, 0x922540, 0x92250C, 0x922820, 0x922928, 0x92216C, 0x922710, 0x92268C, 0x9223A0, 0x922494, 0x9224A4, 0x922548, 0x922320, 0x9221C4, 0x9221DC, 0x922B20, 0x922568, 0x922794, 0x922574, 0x922564; a loop; an SEH frame
void BroLvl_gela_Event2BeforeIgc_WaitLoop_5D8410(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D8410 push 0xFFFFFFFF
    Push(c, 0x350CF5u);  // 005D8412 push 0x350CF5
    c.eax = R32(c.fs_base);  // 005D8417 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D841D push eax
    W32(c.fs_base, c.esp);  // 005D841E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 005D8425 sub esp, 0x34
    Push(c, c.ebx);  // 005D8428 push ebx
    Push(c, c.ebp);  // 005D8429 push ebp
    Push(c, c.esi);  // 005D842A push esi
    Push(c, c.edi);  // 005D842B push edi
    c.eax = R32(0x921EBCu);  // 005D842C mov eax, [0x00921EBC]
    c.ebp = 0u;  // 005D8431 xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x4Cu, c.ebp);  // 005D8435 mov [esp+0x4C], ebp
    if (ua != ub) {  // 005D8439 jz 0x005D8440
        c.esi = c.eax + 0x4u;  // 005D843B lea esi, [eax+0x04]
        goto loc_005D8442;  // 005D843E jmp 0x005D8442
    }
    c.esi = 0u;  // 005D8440 xor esi, esi
loc_005D8442:
    c.eax = c.esp + 0x10u;  // 005D8442 lea eax, [esp+0x10]
    Push(c, 0x808F98u);  // 005D8446 push 0x808F98
    Push(c, c.eax);  // 005D844B push eax
    CallAt(c, 0x0011D890, 0x005D8451);  // 005D844C call 0x0011D890
    c.eax = R32(c.eax);  // 005D8451 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005D8453 mov ecx, [esi]
    Push(c, c.eax);  // 005D8455 push eax
    Push(c, c.ecx);  // 005D8456 push ecx
    CallAt(c, R32(0x9221A4u), 0x005D845D);  // 005D8457 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005D845D mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005D8462 add esp, 0x10
    if (c.eax != c.ebp) {  // 005D8467 jz 0x005D846E
        c.esi = c.eax + 0x4u;  // 005D8469 lea esi, [eax+0x04]
        goto loc_005D8470;  // 005D846C jmp 0x005D8470
    }
    c.esi = 0u;  // 005D846E xor esi, esi
loc_005D8470:
    c.ecx = c.esp + 0x10u;  // 005D8470 lea ecx, [esp+0x10]
    Push(c, 0x80BA28u);  // 005D8474 push 0x80BA28
    Push(c, c.ecx);  // 005D8479 push ecx
    CallAt(c, 0x0011D890, 0x005D847F);  // 005D847A call 0x0011D890
    c.eax = R32(c.eax);  // 005D847F mov eax, [eax]
    c.ecx = R32(c.esi);  // 005D8481 mov ecx, [esi]
    Push(c, c.eax);  // 005D8483 push eax
    Push(c, c.ecx);  // 005D8484 push ecx
    CallAt(c, R32(0x9221A4u), 0x005D848B);  // 005D8485 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 005D848B add esp, 0x10
    W32(c.esp + 0x20u, c.ebp);  // 005D848E mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 005D8492 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 005D8496 mov [esp+0x28], ebp
    Push(c, 0x80BA08u);  // 005D849A push 0x80BA08
    c.ecx = c.esp + 0x14u;  // 005D849F lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 005D84A3 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011EB50, 0x005D84AD);  // 005D84A8 call 0x0011EB50
    Push(c, c.ebp);  // 005D84AD push ebp
    c.edx = c.esp + 0x24u;  // 005D84AE lea edx, [esp+0x24]
    Push(c, c.edx);  // 005D84B2 push edx
    c.eax = 0x2D36ED4Eu;  // 005D84B3 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D84B8 push eax
    c.eax = c.esp + 0x1Cu;  // 005D84B9 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005D84BD push eax
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 005D84BE mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011F5D0, 0x005D84C8);  // 005D84C3 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D84C8 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005D84CB lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D84CF mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005D84D9);  // 005D84D4 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 005D84D9 mov eax, [esp+0x28]
    c.ecx = 0u;  // 005D84DD xor ecx, ecx
    c.esi = 0u;  // 005D84DF xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005D84E3 setnle cl
    if (c.ecx == c.ebp) goto loc_005D8531;  // 005D84E8 jz 0x005D8531
    c.ebx = c.ebx;  // 005D84EA lea ebx, [ebx]
loc_005D84F0:
    if (c.esi < c.eax) {  // 005D84F2 jnb 0x005D84FD
        c.ecx = R32(c.esp + 0x20u);  // 005D84F4 mov ecx, [esp+0x20]
        c.eax = c.ecx + c.esi * 4;  // 005D84F8 lea eax, [ecx+esi*4]
        goto loc_005D8515;  // 005D84FB jmp 0x005D8515
    }
    c.eax = c.esi + 0x1u;  // 005D84FD lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005D8500 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005D8503 push edx
    Push(c, c.eax);  // 005D8504 push eax
    c.ecx = c.esp + 0x28u;  // 005D8505 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005D850E);  // 005D8509 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 005D850E mov eax, [esp+0x20]
    c.eax = c.eax + c.esi * 4;  // 005D8512 lea eax, [eax+esi*4]
loc_005D8515:
    c.eax = R32(c.eax);  // 005D8515 mov eax, [eax]
    Push(c, c.eax);  // 005D8517 push eax
    CallAt(c, R32(0x922540u), 0x005D851E);  // 005D8518 call [0x00922540]
    c.eax = R32(c.esp + 0x2Cu);  // 005D851E mov eax, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 005D8522 add esp, 0x04
    c.esi = c.esi + 1u;  // 005D8525 inc esi
    c.ecx = 0u;  // 005D8526 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005D852A setl cl
    if (c.ecx != c.ebp) goto loc_005D84F0;  // 005D852F jnz 0x005D84F0
loc_005D8531:
    Push(c, 0x3F000000u);  // 005D8531 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005D853B);  // 005D8536 call 0x0011E4F0
    c.ecx = R32(0x921EBCu);  // 005D853B mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x7F8u);  // 005D8541 mov eax, [ecx+0x7F8]
    Push(c, c.eax);  // 005D8547 push eax
    CallAt(c, R32(0x92250Cu), 0x005D854E);  // 005D8548 call [0x0092250C]
    c.edx = R32(0x921EBCu);  // 005D854E mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005D8554 mov eax, [edx+0x7F8]
    Push(c, 0x1u);  // 005D855A push 0x01
    Push(c, c.eax);  // 005D855C push eax
    CallAt(c, R32(0x922820u), 0x005D8563);  // 005D855D call [0x00922820]
    c.esp = c.esp + 0x10u;  // 005D8563 add esp, 0x10
    Push(c, 0x80B9E8u);  // 005D8566 push 0x80B9E8
    c.ecx = c.esp + 0x14u;  // 005D856B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D8574);  // 005D856F call 0x0011EB50
    Push(c, c.ebp);  // 005D8574 push ebp
    c.ecx = c.esp + 0x24u;  // 005D8575 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005D8579 push ecx
    c.eax = 0x93C97595u;  // 005D857A mov eax, 0x93C97595
    Push(c, c.eax);  // 005D857F push eax
    c.edx = c.esp + 0x1Cu;  // 005D8580 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D8584 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 005D8585 mov byte ptr [esp+0x5C], 0x03
    CallAt(c, 0x0011F5D0, 0x005D858F);  // 005D858A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D858F add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005D8592 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D8596 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005D85A0);  // 005D859B call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005D85A0 mov eax, [0x00921EBC]
    if (c.eax != c.ebp) {  // 005D85A7 jz 0x005D85AE
        c.esi = c.eax + 0x4u;  // 005D85A9 lea esi, [eax+0x04]
        goto loc_005D85B0;  // 005D85AC jmp 0x005D85B0
    }
    c.esi = 0u;  // 005D85AE xor esi, esi
loc_005D85B0:
    c.esp = c.esp - 0xCu;  // 005D85B0 sub esp, 0x0C
    c.ecx = c.esp;  // 005D85B3 mov ecx, esp
    c.eax = c.esp + 0x2Cu;  // 005D85B5 lea eax, [esp+0x2C]
    W32(c.esp + 0x1Cu, c.esp);  // 005D85B9 mov [esp+0x1C], esp
    Push(c, c.eax);  // 005D85BD push eax
    W32(c.ecx, c.ebp);  // 005D85BE mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 005D85C0 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 005D85C3 mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x005D85CB);  // 005D85C6 call 0x0045C270
    Push(c, c.ecx);  // 005D85CB push ecx
    c.ecx = R32(c.esi);  // 005D85CC mov ecx, [esi]
    c.eax = c.esp;  // 005D85CE mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005D85D0 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005D85D4 mov [eax], ecx
    CallAt(c, 0x005D59F0, 0x005D85DB);  // 005D85D6 call 0x005D59F0
    c.esp = c.esp + 0x10u;  // 005D85DB add esp, 0x10
    Push(c, 0x80B8C0u);  // 005D85DE push 0x80B8C0
    c.ecx = c.esp + 0x14u;  // 005D85E3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D85EC);  // 005D85E7 call 0x0011EB50
    Push(c, c.ebp);  // 005D85EC push ebp
    c.edx = c.esp + 0x24u;  // 005D85ED lea edx, [esp+0x24]
    Push(c, c.edx);  // 005D85F1 push edx
    c.eax = 0xD786B4Cu;  // 005D85F2 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005D85F7 push eax
    c.eax = c.esp + 0x1Cu;  // 005D85F8 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005D85FC push eax
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 005D85FD mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011F5D0, 0x005D8607);  // 005D8602 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D8607 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005D860A lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D860E mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005D8618);  // 005D8613 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 005D8618 mov eax, [esp+0x28]
    c.ecx = 0u;  // 005D861C xor ecx, ecx
    c.esi = 0u;  // 005D861E xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005D8622 setnle cl
    if (c.ecx == c.ebp) goto loc_005D8671;  // 005D8627 jz 0x005D8671
    c.esp = c.esp;  // 005D8629 lea esp, [esp]
loc_005D8630:
    if (c.esi < c.eax) {  // 005D8632 jnb 0x005D863D
        c.ecx = R32(c.esp + 0x20u);  // 005D8634 mov ecx, [esp+0x20]
        c.eax = c.ecx + c.esi * 4;  // 005D8638 lea eax, [ecx+esi*4]
        goto loc_005D8655;  // 005D863B jmp 0x005D8655
    }
    c.eax = c.esi + 0x1u;  // 005D863D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005D8640 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005D8643 push edx
    Push(c, c.eax);  // 005D8644 push eax
    c.ecx = c.esp + 0x28u;  // 005D8645 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005D864E);  // 005D8649 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 005D864E mov eax, [esp+0x20]
    c.eax = c.eax + c.esi * 4;  // 005D8652 lea eax, [eax+esi*4]
loc_005D8655:
    c.eax = R32(c.eax);  // 005D8655 mov eax, [eax]
    Push(c, c.eax);  // 005D8657 push eax
    CallAt(c, R32(0x922540u), 0x005D865E);  // 005D8658 call [0x00922540]
    c.eax = R32(c.esp + 0x2Cu);  // 005D865E mov eax, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 005D8662 add esp, 0x04
    c.esi = c.esi + 1u;  // 005D8665 inc esi
    c.ecx = 0u;  // 005D8666 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005D866A setl cl
    if (c.ecx != c.ebp) goto loc_005D8630;  // 005D866F jnz 0x005D8630
loc_005D8671:
    c.ecx = c.esp + 0x10u;  // 005D8671 lea ecx, [esp+0x10]
    Push(c, 0x8353B8u);  // 005D8675 push 0x8353B8
    Push(c, c.ecx);  // 005D867A push ecx
    CallAt(c, 0x0011A6B0, 0x005D8680);  // 005D867B call 0x0011A6B0
    Push(c, 0x80B9D8u);  // 005D8680 push 0x80B9D8
    Push(c, c.eax);  // 005D8685 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 005D8686 mov byte ptr [esp+0x5C], 0x05
    CallAt(c, 0x0011D7C0, 0x005D8690);  // 005D868B call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 005D8690 add esp, 0x10
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005D8693 mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 005D8695 neg bl
    SetLow8(c.ebx, (c.ebx & 0xFFu) != 0 ? 0xFFu : 0u);  // 005D8697 sbb bl, bl (the carry of the neg: the value was not 0)
    c.ecx = c.esp + 0x10u;  // 005D8699 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 005D869D inc bl
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D869F mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005D86A9);  // 005D86A4 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005D870A;  // 005D86AB jz 0x005D870A
    c.eax = R32(0x921EBCu);  // 005D86AD mov eax, [0x00921EBC]
    if (c.eax != c.ebp) {  // 005D86B4 jz 0x005D86BB
        c.eax = c.eax + 0x4u;  // 005D86B6 add eax, 0x04
        goto loc_005D86BD;  // 005D86B9 jmp 0x005D86BD
    }
    c.eax = 0u;  // 005D86BB xor eax, eax
loc_005D86BD:
    LoadSS(c, 0, R32(0x83EC24u));  // 005D86BD movss xmm0, dword ptr [0x0083EC24]
    c.esi = R32(c.eax);  // 005D86C5 mov esi, [eax]
    Push(c, 0x14u);  // 005D86C7 push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005D86C9 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x005D86D5);  // 005D86CF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D86D5 add esp, 0x04
    if (c.eax != c.ebp) {  // 005D86DA jz 0x005D86F9
        c.edx = R32(c.esp + 0x10u);  // 005D86DC mov edx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 005D86E0 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 005D86E6 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 005D86ED mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 005D86F0 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 005D86F3 mov byte ptr [eax+0x10], 0x00
        goto loc_005D86FB;  // 005D86F7 jmp 0x005D86FB
    }
    c.eax = 0u;  // 005D86F9 xor eax, eax
loc_005D86FB:
    Push(c, c.ebp);  // 005D86FB push ebp
    Push(c, c.eax);  // 005D86FC push eax
    Push(c, c.esi);  // 005D86FD push esi
    Push(c, c.ebp);  // 005D86FE push ebp
    Push(c, c.ebp);  // 005D86FF push ebp
    Push(c, c.ebp);  // 005D8700 push ebp
    CallAt(c, R32(0x92216Cu), 0x005D8707);  // 005D8701 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005D8707 add esp, 0x18
loc_005D870A:
    c.ecx = R32(0x921EBCu);  // 005D870A mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005D8710 mov eax, [ecx+0x8B4]
    c.edx = 0u;  // 005D8716 xor edx, edx
    c.esi = 0u;  // 005D8718 xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005D871C setnle dl
    c.eax = c.edx;  // 005D871F mov eax, edx
    if (c.eax == c.ebp) goto loc_005D8790;  // 005D8723 jz 0x005D8790
    goto loc_005D8730;  // 005D8725 jmp 0x005D8730
loc_005D8730:
    c.eax = R32(c.ecx + 0x8B4u);  // 005D8730 mov eax, [ecx+0x8B4]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x8ACu;  // 005D8738 lea edi, [ecx+0x8AC]
    if (ua < ub) {  // 005D873E jnb 0x005D8747
        c.eax = R32(c.edi);  // 005D8740 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005D8742 lea eax, [eax+esi*4]
        goto loc_005D875B;  // 005D8745 jmp 0x005D875B
    }
    c.eax = c.esi + 0x1u;  // 005D8747 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005D874A lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005D874D push ecx
    Push(c, c.eax);  // 005D874E push eax
    c.ecx = c.edi;  // 005D874F mov ecx, edi
    CallAt(c, 0x00015A90, 0x005D8756);  // 005D8751 call 0x00015A90
    c.edx = R32(c.edi);  // 005D8756 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005D8758 lea eax, [edx+esi*4]
loc_005D875B:
    c.eax = R32(c.eax);  // 005D875B mov eax, [eax]
    Push(c, 0x738B1A5u);  // 005D875D push 0x738B1A5
    Push(c, 0xC1165808u);  // 005D8762 push 0xC1165808
    Push(c, 0x70B89A4u);  // 005D8767 push 0x70B89A4
    Push(c, c.eax);  // 005D876C push eax
    CallAt(c, R32(0x922710u), 0x005D8773);  // 005D876D call [0x00922710]
    c.ecx = R32(0x921EBCu);  // 005D8773 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005D8779 mov eax, [ecx+0x8B4]
    c.esp = c.esp + 0x10u;  // 005D877F add esp, 0x10
    c.edx = 0u;  // 005D8782 xor edx, edx
    c.esi = c.esi + 1u;  // 005D8784 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005D8787 setl dl
    c.eax = c.edx;  // 005D878A mov eax, edx
    if (c.eax != c.ebp) goto loc_005D8730;  // 005D878E jnz 0x005D8730
loc_005D8790:
    c.ecx = c.ecx + 0x4u;  // 005D8790 add ecx, 0x04
    Push(c, c.ecx);  // 005D8793 push ecx
    c.eax = c.esp;  // 005D8794 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D8796 mov [esp+0x14], esp
    Push(c, c.ecx);  // 005D879A push ecx
    W32(c.eax, 0x2u);  // 005D879B mov dword ptr [eax], 0x02
    c.ecx = R32(c.ecx);  // 005D87A1 mov ecx, [ecx]
    c.eax = c.esp;  // 005D87A3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005D87A5 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005D87A9 mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005D87B0);  // 005D87AB call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005D87B0 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005D87B5 add esp, 0x08
    if (c.eax != c.ebp) {  // 005D87BA jz 0x005D87C1
        c.eax = c.eax + 0x4u;  // 005D87BC add eax, 0x04
        goto loc_005D87C3;  // 005D87BF jmp 0x005D87C3
    }
    c.eax = 0u;  // 005D87C1 xor eax, eax
loc_005D87C3:
    c.esi = R32(c.eax);  // 005D87C3 mov esi, [eax]
    Push(c, 0xCu);  // 005D87C5 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D87CD);  // 005D87C7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D87CD add esp, 0x04
    if (c.eax != c.ebp) {  // 005D87D2 jz 0x005D87E6
        W32(c.eax, 0x7F5BA0u);  // 005D87D4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CC190u);  // 005D87DA mov dword ptr [eax+0x04], 0x5CC190
        W32(c.eax + 0x8u, c.esi);  // 005D87E1 mov [eax+0x08], esi
        goto loc_005D87E8;  // 005D87E4 jmp 0x005D87E8
    }
    c.eax = 0u;  // 005D87E6 xor eax, eax
loc_005D87E8:
    Push(c, c.ebp);  // 005D87E8 push ebp
    Push(c, c.eax);  // 005D87E9 push eax
    Push(c, c.esi);  // 005D87EA push esi
    Push(c, c.ebp);  // 005D87EB push ebp
    Push(c, c.ebp);  // 005D87EC push ebp
    Push(c, c.ebp);  // 005D87ED push ebp
    CallAt(c, R32(0x92216Cu), 0x005D87F4);  // 005D87EE call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005D87F4 add esp, 0x14
    c.ecx = c.esp;  // 005D87F7 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005D87F9 mov [esp+0x14], esp
    Push(c, 0x80B9D4u);  // 005D87FD push 0x80B9D4
    CallAt(c, 0x0011EB50, 0x005D8807);  // 005D8802 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005D880C);  // 005D8807 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005D880C mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005D8811 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x864u);  // 005D8817 mov eax, [eax+0x864]
    Push(c, c.ecx);  // 005D881D push ecx
    Push(c, c.eax);  // 005D881E push eax
    CallAt(c, R32(0x92268Cu), 0x005D8825);  // 005D881F call [0x0092268C]
    c.eax = R32(0x921EBCu);  // 005D8825 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005D882A mov ecx, [eax+0x8B4]
    c.edx = 0u;  // 005D8830 xor edx, edx
    c.esp = c.esp + 0xCu;  // 005D8832 add esp, 0x0C
    c.esi = 0u;  // 005D8835 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005D8839 setnle dl
    c.ecx = c.edx;  // 005D883C mov ecx, edx
    if (c.ecx == c.ebp) goto loc_005D8892;  // 005D8840 jz 0x005D8892
loc_005D8842:
    c.edi = c.eax + 0x8ACu;  // 005D8842 lea edi, [eax+0x8AC]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005D884B jnb 0x005D8854
        c.eax = R32(c.edi);  // 005D884D mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005D884F lea eax, [eax+esi*4]
        goto loc_005D8868;  // 005D8852 jmp 0x005D8868
    }
    c.eax = c.esi + 0x1u;  // 005D8854 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005D8857 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005D885A push ecx
    Push(c, c.eax);  // 005D885B push eax
    c.ecx = c.edi;  // 005D885C mov ecx, edi
    CallAt(c, 0x00015A90, 0x005D8863);  // 005D885E call 0x00015A90
    c.edx = R32(c.edi);  // 005D8863 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005D8865 lea eax, [edx+esi*4]
loc_005D8868:
    c.eax = R32(c.eax);  // 005D8868 mov eax, [eax]
    Push(c, c.ebp);  // 005D886A push ebp
    Push(c, 0x1u);  // 005D886B push 0x01
    Push(c, 0x1u);  // 005D886D push 0x01
    Push(c, c.eax);  // 005D886F push eax
    CallAt(c, R32(0x9223A0u), 0x005D8876);  // 005D8870 call [0x009223A0]
    c.eax = R32(0x921EBCu);  // 005D8876 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005D887B mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x10u;  // 005D8881 add esp, 0x10
    c.edx = 0u;  // 005D8884 xor edx, edx
    c.esi = c.esi + 1u;  // 005D8886 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005D8889 setl dl
    c.ecx = c.edx;  // 005D888C mov ecx, edx
    if (c.ecx != c.ebp) goto loc_005D8842;  // 005D8890 jnz 0x005D8842
loc_005D8892:
    Push(c, 0x80B9C4u);  // 005D8892 push 0x80B9C4
    c.ecx = c.esp + 0x14u;  // 005D8897 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D88A0);  // 005D889B call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 005D88A0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005D88A4 push eax
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 005D88A5 mov byte ptr [esp+0x50], 0x06
    CallAt(c, R32(0x922494u), 0x005D88B0);  // 005D88AA call [0x00922494]
    c.esi = c.eax;  // 005D88B0 mov esi, eax
    Push(c, c.ebp);  // 005D88B2 push ebp
    Push(c, c.esi);  // 005D88B3 push esi
    CallAt(c, R32(0x9224A4u), 0x005D88BA);  // 005D88B4 call [0x009224A4]
    Push(c, c.esi);  // 005D88BA push esi
    CallAt(c, 0x0011E780, 0x005D88C0);  // 005D88BB call 0x0011E780
    c.esp = c.esp + 0x10u;  // 005D88C0 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005D88C3 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D88C7 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005D88D1);  // 005D88CC call 0x0011D640
    Push(c, 0x80B9B4u);  // 005D88D1 push 0x80B9B4
    c.ecx = c.esp + 0x14u;  // 005D88D6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D88DF);  // 005D88DA call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005D88DF mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x864u);  // 005D88E5 mov eax, [ecx+0x864]
    Push(c, c.esi);  // 005D88EB push esi
    c.edx = c.esp + 0x14u;  // 005D88EC lea edx, [esp+0x14]
    Push(c, c.edx);  // 005D88F0 push edx
    Push(c, c.eax);  // 005D88F1 push eax
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 005D88F2 mov byte ptr [esp+0x58], 0x07
    CallAt(c, R32(0x922548u), 0x005D88FD);  // 005D88F7 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005D88FD add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005D8900 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D8904 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005D890E);  // 005D8909 call 0x0011D640
    Push(c, 0x3F800000u);  // 005D890E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005D8918);  // 005D8913 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005D8918 add esp, 0x04
    Push(c, 0x80B9D8u);  // 005D891B push 0x80B9D8
    c.ecx = c.esp + 0x14u;  // 005D8920 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D8929);  // 005D8924 call 0x0011EB50
    c.eax = R32(c.eax);  // 005D8929 mov eax, [eax]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 005D892D mov byte ptr [esp+0x4C], 0x08
    if (ua != ub) {  // 005D8932 jz 0x005D8939
        c.eax = c.eax + 0x6u;  // 005D8934 add eax, 0x06
        goto loc_005D893B;  // 005D8937 jmp 0x005D893B
    }
    c.eax = 0u;  // 005D8939 xor eax, eax
loc_005D893B:
    Push(c, c.eax);  // 005D893B push eax
    CallAt(c, R32(0x922320u), 0x005D8942);  // 005D893C call [0x00922320]
    c.esp = c.esp + 0x4u;  // 005D8942 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 005D8945 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D8949 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005D8953);  // 005D894E call 0x0011D640
    Push(c, 0x80B9A0u);  // 005D8953 push 0x80B9A0
    c.ecx = c.esp + 0x14u;  // 005D8958 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D8961);  // 005D895C call 0x0011EB50
    Push(c, c.ebp);  // 005D8961 push ebp
    Push(c, c.ebp);  // 005D8962 push ebp
    Push(c, c.ebp);  // 005D8963 push ebp
    c.eax = c.esp + 0x1Cu;  // 005D8964 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D8968 push 0xD786B4C
    Push(c, c.eax);  // 005D896D push eax
    W8(c.esp + 0x60u, uint8_t(0x9u));  // 005D896E mov byte ptr [esp+0x60], 0x09
    CallAt(c, R32(0x9221C4u), 0x005D8979);  // 005D8973 call [0x009221C4]
    Push(c, c.eax);  // 005D8979 push eax
    CallAt(c, R32(0x922540u), 0x005D8980);  // 005D897A call [0x00922540]
    c.esp = c.esp + 0x18u;  // 005D8980 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005D8983 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D8987 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005D8991);  // 005D898C call 0x0011D640
    Push(c, c.ecx);  // 005D8991 push ecx
    c.ecx = c.esp;  // 005D8992 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005D8994 mov [esp+0x14], esp
    Push(c, 0x80B98Cu);  // 005D8998 push 0x80B98C
    CallAt(c, 0x0011EB50, 0x005D89A2);  // 005D899D call 0x0011EB50
    CallAt(c, 0x005BD720, 0x005D89A7);  // 005D89A2 call 0x005BD720
    c.esp = c.esp + 0x4u;  // 005D89A7 add esp, 0x04
    Push(c, 0x80B974u);  // 005D89AA push 0x80B974
    c.ecx = c.esp + 0x14u;  // 005D89AF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D89B8);  // 005D89B3 call 0x0011EB50
    Push(c, c.ebp);  // 005D89B8 push ebp
    Push(c, c.ebp);  // 005D89B9 push ebp
    Push(c, c.ebp);  // 005D89BA push ebp
    c.ecx = c.esp + 0x1Cu;  // 005D89BB lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D89BF push 0xD786B4C
    Push(c, c.ecx);  // 005D89C4 push ecx
    W8(c.esp + 0x60u, uint8_t(0xAu));  // 005D89C5 mov byte ptr [esp+0x60], 0x0A
    CallAt(c, R32(0x9221C4u), 0x005D89D0);  // 005D89CA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D89D0 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D89D3 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005D89D7 mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D89D9 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005D89E3);  // 005D89DE call 0x0011D640
    Push(c, 0x80B964u);  // 005D89E3 push 0x80B964
    c.ecx = c.esp + 0x14u;  // 005D89E8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D89F1);  // 005D89EC call 0x0011EB50
    Push(c, c.ebp);  // 005D89F1 push ebp
    Push(c, c.ebp);  // 005D89F2 push ebp
    Push(c, c.ebp);  // 005D89F3 push ebp
    c.edx = c.esp + 0x1Cu;  // 005D89F4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D89F8 push edx
    Push(c, c.esi);  // 005D89F9 push esi
    W8(c.esp + 0x60u, uint8_t(0xBu));  // 005D89FA mov byte ptr [esp+0x60], 0x0B
    CallAt(c, R32(0x9221DCu), 0x005D8A05);  // 005D89FF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005D8A05 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D8A08 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D8A0C mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005D8A16);  // 005D8A11 call 0x0011D640
    Push(c, 0x80B050u);  // 005D8A16 push 0x80B050
    c.ecx = c.esp + 0x14u;  // 005D8A1B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D8A24);  // 005D8A1F call 0x0011EB50
    Push(c, c.ebp);  // 005D8A24 push ebp
    Push(c, c.ebp);  // 005D8A25 push ebp
    Push(c, c.ebp);  // 005D8A26 push ebp
    c.eax = c.esp + 0x1Cu;  // 005D8A27 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005D8A2B push eax
    Push(c, c.esi);  // 005D8A2C push esi
    W8(c.esp + 0x60u, uint8_t(0xCu));  // 005D8A2D mov byte ptr [esp+0x60], 0x0C
    CallAt(c, R32(0x9221DCu), 0x005D8A38);  // 005D8A32 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005D8A38 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D8A3B lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D8A3F mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005D8A49);  // 005D8A44 call 0x0011D640
    W32(c.esp + 0x14u, c.ebp);  // 005D8A49 mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 005D8A4D mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 005D8A51 mov [esp+0x1C], ebp
    LoadSS(c, 0, R32(0x922EB8u));  // 005D8A55 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x80B950u);  // 005D8A5D push 0x80B950
    c.ecx = c.esp + 0x14u;  // 005D8A62 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0xDu));  // 005D8A66 mov byte ptr [esp+0x50], 0x0D
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005D8A6B movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005D8A71 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005D8A77 movss [esp+0x38], xmm0
    CallAt(c, 0x0011EB50, 0x005D8A82);  // 005D8A7D call 0x0011EB50
    Push(c, c.ebp);  // 005D8A82 push ebp
    c.ecx = c.esp + 0x18u;  // 005D8A83 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005D8A87 push ecx
    c.eax = 0x2D36ED4Eu;  // 005D8A88 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D8A8D push eax
    c.edx = c.esp + 0x1Cu;  // 005D8A8E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D8A92 push edx
    W8(c.esp + 0x5Cu, uint8_t(0xEu));  // 005D8A93 mov byte ptr [esp+0x5C], 0x0E
    CallAt(c, 0x0011F5D0, 0x005D8A9D);  // 005D8A98 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D8A9D add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005D8AA0 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0xDu));  // 005D8AA4 mov byte ptr [esp+0x4C], 0x0D
    CallAt(c, 0x0011D640, 0x005D8AAE);  // 005D8AA9 call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 005D8AAE mov eax, [esp+0x1C]
    c.ecx = 0u;  // 005D8AB2 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005D8AB6 setnle cl
    if (c.ecx == c.ebp) goto loc_005D8BAD;  // 005D8ABB jz 0x005D8BAD
    c.edi = 0u;  // 005D8AC1 xor edi, edi
    c.esi = 0x1u;  // 005D8AC3 mov esi, 0x01
loc_005D8AC8:
    c.ebx = c.esi - 0x1u;  // 005D8AC8 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 005D8ACD jnb 0x005D8AD7
        c.eax = R32(c.esp + 0x14u);  // 005D8ACF mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 005D8AD3 add eax, edi
        goto loc_005D8AEC;  // 005D8AD5 jmp 0x005D8AEC
    }
    c.ecx = c.esi + 0x3u;  // 005D8AD7 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D8ADA push ecx
    Push(c, c.esi);  // 005D8ADB push esi
    c.ecx = c.esp + 0x1Cu;  // 005D8ADC lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005D8AE5);  // 005D8AE0 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005D8AE5 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 005D8AE9 lea eax, [edi+edx*1]
loc_005D8AEC:
    c.eax = R32(c.eax);  // 005D8AEC mov eax, [eax]
    Push(c, c.eax);  // 005D8AEE push eax
    c.ecx = c.esp + 0x3Cu;  // 005D8AEF lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005D8AF3 push ecx
    CallAt(c, R32(0x922B20u), 0x005D8AFA);  // 005D8AF4 call [0x00922B20]
    c.edx = R32(c.eax);  // 005D8AFA mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 005D8AFC mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 005D8B00 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 005D8B03 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 005D8B07 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x24u);  // 005D8B0A mov eax, [esp+0x24]
    W32(c.esp + 0x3Cu, c.edx);  // 005D8B0E mov [esp+0x3C], edx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 005D8B12 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EC28u));  // 005D8B18 addss xmm0, [0x0083EC28]
    c.esp = c.esp + 0x8u;  // 005D8B20 add esp, 0x08
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005D8B25 movss [esp+0x34], xmm0
    if (ua < ub) {  // 005D8B2B jnb 0x005D8B35
        c.eax = R32(c.esp + 0x14u);  // 005D8B2D mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 005D8B31 add eax, edi
        goto loc_005D8B4A;  // 005D8B33 jmp 0x005D8B4A
    }
    c.ecx = c.esi + 0x3u;  // 005D8B35 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D8B38 push ecx
    Push(c, c.esi);  // 005D8B39 push esi
    c.ecx = c.esp + 0x1Cu;  // 005D8B3A lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005D8B43);  // 005D8B3E call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005D8B43 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 005D8B47 lea eax, [edi+edx*1]
loc_005D8B4A:
    c.eax = R32(c.eax);  // 005D8B4A mov eax, [eax]
    Push(c, c.eax);  // 005D8B4C push eax
    CallAt(c, R32(0x922568u), 0x005D8B53);  // 005D8B4D call [0x00922568]
    c.eax = R32(c.esp + 0x20u);  // 005D8B53 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 005D8B57 add esp, 0x04
    if (c.ebx < c.eax) {  // 005D8B5C jnb 0x005D8B66
        c.eax = R32(c.esp + 0x14u);  // 005D8B5E mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 005D8B62 add eax, edi
        goto loc_005D8B7B;  // 005D8B64 jmp 0x005D8B7B
    }
    c.ecx = c.esi + 0x3u;  // 005D8B66 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D8B69 push ecx
    Push(c, c.esi);  // 005D8B6A push esi
    c.ecx = c.esp + 0x1Cu;  // 005D8B6B lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005D8B74);  // 005D8B6F call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005D8B74 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 005D8B78 lea eax, [edi+edx*1]
loc_005D8B7B:
    c.eax = R32(c.eax);  // 005D8B7B mov eax, [eax]
    Push(c, c.ebp);  // 005D8B7D push ebp
    Push(c, c.ebp);  // 005D8B7E push ebp
    Push(c, 0x3C23D70Au);  // 005D8B7F push 0x3C23D70A
    c.ecx = c.esp + 0x38u;  // 005D8B84 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005D8B88 push ecx
    Push(c, c.eax);  // 005D8B89 push eax
    CallAt(c, R32(0x922794u), 0x005D8B90);  // 005D8B8A call [0x00922794]
    c.eax = R32(c.esp + 0x30u);  // 005D8B90 mov eax, [esp+0x30]
    c.esp = c.esp + 0x14u;  // 005D8B94 add esp, 0x14
    c.esi = c.esi + 1u;  // 005D8B97 inc esi
    c.ecx = 0u;  // 005D8B98 xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 005D8B9A add edi, 0x04
    c.edx = c.esi - 0x1u;  // 005D8B9D lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 005D8BA2 setl cl
    if (c.ecx != c.ebp) goto loc_005D8AC8;  // 005D8BA7 jnz 0x005D8AC8
loc_005D8BAD:
    Push(c, 0x80B950u);  // 005D8BAD push 0x80B950
    c.ecx = c.esp + 0x14u;  // 005D8BB2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D8BBB);  // 005D8BB6 call 0x0011EB50
    Push(c, c.ebp);  // 005D8BBB push ebp
    Push(c, c.ebp);  // 005D8BBC push ebp
    Push(c, c.ebp);  // 005D8BBD push ebp
    c.eax = c.esp + 0x1Cu;  // 005D8BBE lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D8BC2 push 0xD786B4C
    Push(c, c.eax);  // 005D8BC7 push eax
    W8(c.esp + 0x60u, uint8_t(0xFu));  // 005D8BC8 mov byte ptr [esp+0x60], 0x0F
    CallAt(c, R32(0x9221C4u), 0x005D8BD3);  // 005D8BCD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D8BD3 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D8BD6 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005D8BDA mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t(0xDu));  // 005D8BDC mov byte ptr [esp+0x4C], 0x0D
    CallAt(c, 0x0011D640, 0x005D8BE6);  // 005D8BE1 call 0x0011D640
    Push(c, c.esi);  // 005D8BE6 push esi
    CallAt(c, R32(0x922574u), 0x005D8BED);  // 005D8BE7 call [0x00922574]
    c.ecx = c.esp + 0x3Cu;  // 005D8BED lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 005D8BF1 push esi
    Push(c, c.ecx);  // 005D8BF2 push ecx
    CallAt(c, R32(0x922B20u), 0x005D8BF9);  // 005D8BF3 call [0x00922B20]
    c.edx = R32(c.eax);  // 005D8BF9 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 005D8BFB mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 005D8BFF mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 005D8C02 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005D8C06 mov edx, [eax+0x08]
    W32(c.esp + 0x40u, c.edx);  // 005D8C09 mov [esp+0x40], edx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 005D8C0D movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EC28u));  // 005D8C13 addss xmm0, [0x0083EC28]
    Push(c, c.ebp);  // 005D8C1B push ebp
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005D8C1C movss [esp+0x44], xmm0
    CallAt(c, 0x0011E540, 0x005D8C27);  // 005D8C22 call 0x0011E540
    Push(c, c.esi);  // 005D8C27 push esi
    CallAt(c, R32(0x922568u), 0x005D8C2E);  // 005D8C28 call [0x00922568]
    Push(c, c.ebp);  // 005D8C2E push ebp
    Push(c, c.ebp);  // 005D8C2F push ebp
    Push(c, 0x3C23D70Au);  // 005D8C30 push 0x3C23D70A
    c.eax = c.esp + 0x4Cu;  // 005D8C35 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 005D8C39 push eax
    Push(c, c.esi);  // 005D8C3A push esi
    CallAt(c, R32(0x922794u), 0x005D8C41);  // 005D8C3B call [0x00922794]
    c.edi = R32(c.esp + 0x84u);  // 005D8C41 mov edi, [esp+0x84]
    c.ebx = R32(c.esp + 0x7Cu);  // 005D8C48 mov ebx, [esp+0x7C]
    c.eax = 0u;  // 005D8C4C xor eax, eax
    c.esp = c.esp + 0x28u;  // 005D8C4E add esp, 0x28
    c.esi = 0u;  // 005D8C51 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebp)) ? 1u : 0u);  // 005D8C55 setnle al
    if (c.eax == c.ebp) goto loc_005D8C96;  // 005D8C5A jz 0x005D8C96
    c.esp = c.esp;  // 005D8C5C lea esp, [esp]
loc_005D8C60:
    if (c.esi >= c.edi) {  // 005D8C62 jb 0x005D8C7D
        c.eax = c.esi + 0x1u;  // 005D8C64 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 005D8C67 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005D8C6A push ecx
        Push(c, c.eax);  // 005D8C6B push eax
        c.ecx = c.esp + 0x5Cu;  // 005D8C6C lea ecx, [esp+0x5C]
        CallAt(c, 0x00015A90, 0x005D8C75);  // 005D8C70 call 0x00015A90
        c.ebx = R32(c.esp + 0x54u);  // 005D8C75 mov ebx, [esp+0x54]
        c.edi = R32(c.esp + 0x5Cu);  // 005D8C79 mov edi, [esp+0x5C]
    }
    c.eax = R32(c.ebx + c.esi * 4);  // 005D8C7D mov eax, [ebx+esi*4]
    Push(c, c.eax);  // 005D8C80 push eax
    CallAt(c, R32(0x922564u), 0x005D8C87);  // 005D8C81 call [0x00922564]
    c.esp = c.esp + 0x4u;  // 005D8C87 add esp, 0x04
    c.esi = c.esi + 1u;  // 005D8C8A inc esi
    c.eax = 0u;  // 005D8C8B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 005D8C8F setl al
    if (c.eax != c.ebp) goto loc_005D8C60;  // 005D8C94 jnz 0x005D8C60
loc_005D8C96:
    Push(c, 0x80B938u);  // 005D8C96 push 0x80B938
    c.ecx = c.esp + 0x14u;  // 005D8C9B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D8CA4);  // 005D8C9F call 0x0011EB50
    Push(c, c.ebp);  // 005D8CA4 push ebp
    Push(c, c.ebp);  // 005D8CA5 push ebp
    Push(c, c.ebp);  // 005D8CA6 push ebp
    c.edx = c.esp + 0x1Cu;  // 005D8CA7 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D8CAB push 0xD786B4C
    Push(c, c.edx);  // 005D8CB0 push edx
    W8(c.esp + 0x60u, uint8_t(0x10u));  // 005D8CB1 mov byte ptr [esp+0x60], 0x10
    CallAt(c, R32(0x9221C4u), 0x005D8CBC);  // 005D8CB6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D8CBC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D8CBF lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005D8CC3 mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t(0xDu));  // 005D8CC5 mov byte ptr [esp+0x4C], 0x0D
    CallAt(c, 0x0011D640, 0x005D8CCF);  // 005D8CCA call 0x0011D640
    Push(c, c.esi);  // 005D8CCF push esi
    CallAt(c, R32(0x922574u), 0x005D8CD6);  // 005D8CD0 call [0x00922574]
    c.ecx = R32(0x921EBCu);  // 005D8CD6 mov ecx, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005D8CDC add esp, 0x04
    if (c.ecx != c.ebp) {  // 005D8CE1 jz 0x005D8CE8
        c.ecx = c.ecx + 0x4u;  // 005D8CE3 add ecx, 0x04
        goto loc_005D8CEA;  // 005D8CE6 jmp 0x005D8CEA
    }
    c.ecx = 0u;  // 005D8CE8 xor ecx, ecx
loc_005D8CEA:
    Push(c, c.ecx);  // 005D8CEA push ecx
    c.eax = c.esp;  // 005D8CEB mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D8CED mov [esp+0x14], esp
    Push(c, c.ecx);  // 005D8CF1 push ecx
    W32(c.eax, 0x3u);  // 005D8CF2 mov dword ptr [eax], 0x03
    c.ecx = R32(c.ecx);  // 005D8CF8 mov ecx, [ecx]
    c.eax = c.esp;  // 005D8CFA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005D8CFC mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005D8D00 mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005D8D07);  // 005D8D02 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005D8D07 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005D8D0C add esp, 0x08
    if (c.eax != c.ebp) {  // 005D8D11 jz 0x005D8D18
        c.eax = c.eax + 0x4u;  // 005D8D13 add eax, 0x04
        goto loc_005D8D1A;  // 005D8D16 jmp 0x005D8D1A
    }
    c.eax = 0u;  // 005D8D18 xor eax, eax
loc_005D8D1A:
    c.esi = R32(c.eax);  // 005D8D1A mov esi, [eax]
    Push(c, 0xCu);  // 005D8D1C push 0x0C
    CallAt(c, R32(0x922928u), 0x005D8D24);  // 005D8D1E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D8D24 add esp, 0x04
    if (c.eax != c.ebp) {  // 005D8D29 jz 0x005D8D3D
        W32(c.eax, 0x7F5BA0u);  // 005D8D2B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CB570u);  // 005D8D31 mov dword ptr [eax+0x04], 0x5CB570
        W32(c.eax + 0x8u, c.esi);  // 005D8D38 mov [eax+0x08], esi
        goto loc_005D8D3F;  // 005D8D3B jmp 0x005D8D3F
    }
    c.eax = 0u;  // 005D8D3D xor eax, eax
loc_005D8D3F:
    Push(c, c.ebp);  // 005D8D3F push ebp
    Push(c, c.eax);  // 005D8D40 push eax
    Push(c, c.esi);  // 005D8D41 push esi
    Push(c, c.ebp);  // 005D8D42 push ebp
    Push(c, c.ebp);  // 005D8D43 push ebp
    Push(c, c.ebp);  // 005D8D44 push ebp
    CallAt(c, R32(0x92216Cu), 0x005D8D4B);  // 005D8D45 call [0x0092216C]
    c.eax = R32(c.esp + 0x2Cu);  // 005D8D4B mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 005D8D4F add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D8D54 mov byte ptr [esp+0x4C], 0x01
    if (ua != ub) {  // 005D8D59 jz 0x005D8D64
        Push(c, c.eax);  // 005D8D5B push eax
        CallAt(c, 0x002F5E10, 0x005D8D61);  // 005D8D5C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D8D61 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 005D8D64 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 005D8D6A mov byte ptr [esp+0x4C], 0x00
    if (ua != ub) {  // 005D8D6F jz 0x005D8D7A
        Push(c, c.eax);  // 005D8D71 push eax
        CallAt(c, 0x002F5E10, 0x005D8D77);  // 005D8D72 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D8D77 add esp, 0x04
    }
    ua = c.ebx; ub = c.ebp;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 005D8D7C mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != ub) {  // 005D8D84 jz 0x005D8D8F
        Push(c, c.ebx);  // 005D8D86 push ebx
        CallAt(c, 0x002F5E10, 0x005D8D8C);  // 005D8D87 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D8D8C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 005D8D8F mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 005D8D93 pop edi
    c.esi = Pop(c);  // 005D8D94 pop esi
    c.ebp = Pop(c);  // 005D8D95 pop ebp
    W32(c.fs_base, c.ecx);  // 005D8D96 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D8D9D pop ebx
    c.esp = c.esp + 0x40u;  // 005D8D9E add esp, 0x40
    return Ret(c);  // 005D8DA1 ret
}

// BroLvl_gela_Event2BeforeIgc_WaitOnObjectLoop_5D8727 (005D8727): a piece of BroLvl_gela_Event2BeforeIgc (+0x317); the texts 240, gela_Characters, c_hawksic1_lod2, event02_igc_end, pos_igc_tag_player, trig_evnt02_bwire, pos_event02_bwire_exp, exp_barbwire, Bazooka_Blow_Wire, ent_event02_bwire, ent_event02_bwire_sb_d; calls DynArray_Resize, BroLvl_gela_ObjectiveThread, ScriptString_FromText, BroLvl_gela_SetFriendlyChain, Scr_WaitOnObject, ScriptString_Release, Scr_Wait, BroLvl_gela_GetEntArray_ScrWait_NotifyName_trigger, Scr_GetArgStrings, Scr_WaitFrames, Scr_Free; the script interface's 0x922710, 0x922928, 0x92216C, 0x92268C, 0x9223A0, 0x922494, 0x9224A4, 0x922548, 0x922320, 0x9221C4, 0x922540, 0x9221DC, 0x922B20, 0x922568, 0x922794, 0x922574, 0x922564; a loop
void BroLvl_gela_Event2BeforeIgc_WaitOnObjectLoop_5D8727(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 005D8727 lea esp, [esp]
    c.edi = c.edi;  // 005D872E mov edi, edi
loc_005D8730:
    c.eax = R32(c.ecx + 0x8B4u);  // 005D8730 mov eax, [ecx+0x8B4]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x8ACu;  // 005D8738 lea edi, [ecx+0x8AC]
    if (ua < ub) {  // 005D873E jnb 0x005D8747
        c.eax = R32(c.edi);  // 005D8740 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005D8742 lea eax, [eax+esi*4]
        goto loc_005D875B;  // 005D8745 jmp 0x005D875B
    }
    c.eax = c.esi + 0x1u;  // 005D8747 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005D874A lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005D874D push ecx
    Push(c, c.eax);  // 005D874E push eax
    c.ecx = c.edi;  // 005D874F mov ecx, edi
    CallAt(c, 0x00015A90, 0x005D8756);  // 005D8751 call 0x00015A90
    c.edx = R32(c.edi);  // 005D8756 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005D8758 lea eax, [edx+esi*4]
loc_005D875B:
    c.eax = R32(c.eax);  // 005D875B mov eax, [eax]
    Push(c, 0x738B1A5u);  // 005D875D push 0x738B1A5
    Push(c, 0xC1165808u);  // 005D8762 push 0xC1165808
    Push(c, 0x70B89A4u);  // 005D8767 push 0x70B89A4
    Push(c, c.eax);  // 005D876C push eax
    CallAt(c, R32(0x922710u), 0x005D8773);  // 005D876D call [0x00922710]
    c.ecx = R32(0x921EBCu);  // 005D8773 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005D8779 mov eax, [ecx+0x8B4]
    c.esp = c.esp + 0x10u;  // 005D877F add esp, 0x10
    c.edx = 0u;  // 005D8782 xor edx, edx
    c.esi = c.esi + 1u;  // 005D8784 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005D8787 setl dl
    c.eax = c.edx;  // 005D878A mov eax, edx
    if (c.eax != c.ebp) goto loc_005D8730;  // 005D878E jnz 0x005D8730
    c.ecx = c.ecx + 0x4u;  // 005D8790 add ecx, 0x04
    Push(c, c.ecx);  // 005D8793 push ecx
    c.eax = c.esp;  // 005D8794 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D8796 mov [esp+0x14], esp
    Push(c, c.ecx);  // 005D879A push ecx
    W32(c.eax, 0x2u);  // 005D879B mov dword ptr [eax], 0x02
    c.ecx = R32(c.ecx);  // 005D87A1 mov ecx, [ecx]
    c.eax = c.esp;  // 005D87A3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005D87A5 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005D87A9 mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005D87B0);  // 005D87AB call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005D87B0 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005D87B5 add esp, 0x08
    if (c.eax != c.ebp) {  // 005D87BA jz 0x005D87C1
        c.eax = c.eax + 0x4u;  // 005D87BC add eax, 0x04
        goto loc_005D87C3;  // 005D87BF jmp 0x005D87C3
    }
    c.eax = 0u;  // 005D87C1 xor eax, eax
loc_005D87C3:
    c.esi = R32(c.eax);  // 005D87C3 mov esi, [eax]
    Push(c, 0xCu);  // 005D87C5 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D87CD);  // 005D87C7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D87CD add esp, 0x04
    if (c.eax != c.ebp) {  // 005D87D2 jz 0x005D87E6
        W32(c.eax, 0x7F5BA0u);  // 005D87D4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CC190u);  // 005D87DA mov dword ptr [eax+0x04], 0x5CC190
        W32(c.eax + 0x8u, c.esi);  // 005D87E1 mov [eax+0x08], esi
        goto loc_005D87E8;  // 005D87E4 jmp 0x005D87E8
    }
    c.eax = 0u;  // 005D87E6 xor eax, eax
loc_005D87E8:
    Push(c, c.ebp);  // 005D87E8 push ebp
    Push(c, c.eax);  // 005D87E9 push eax
    Push(c, c.esi);  // 005D87EA push esi
    Push(c, c.ebp);  // 005D87EB push ebp
    Push(c, c.ebp);  // 005D87EC push ebp
    Push(c, c.ebp);  // 005D87ED push ebp
    CallAt(c, R32(0x92216Cu), 0x005D87F4);  // 005D87EE call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005D87F4 add esp, 0x14
    c.ecx = c.esp;  // 005D87F7 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005D87F9 mov [esp+0x14], esp
    Push(c, 0x80B9D4u);  // 005D87FD push 0x80B9D4
    CallAt(c, 0x0011EB50, 0x005D8807);  // 005D8802 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005D880C);  // 005D8807 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005D880C mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005D8811 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x864u);  // 005D8817 mov eax, [eax+0x864]
    Push(c, c.ecx);  // 005D881D push ecx
    Push(c, c.eax);  // 005D881E push eax
    CallAt(c, R32(0x92268Cu), 0x005D8825);  // 005D881F call [0x0092268C]
    c.eax = R32(0x921EBCu);  // 005D8825 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005D882A mov ecx, [eax+0x8B4]
    c.edx = 0u;  // 005D8830 xor edx, edx
    c.esp = c.esp + 0xCu;  // 005D8832 add esp, 0x0C
    c.esi = 0u;  // 005D8835 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005D8839 setnle dl
    c.ecx = c.edx;  // 005D883C mov ecx, edx
    if (c.ecx == c.ebp) goto loc_005D8892;  // 005D8840 jz 0x005D8892
loc_005D8842:
    c.edi = c.eax + 0x8ACu;  // 005D8842 lea edi, [eax+0x8AC]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005D884B jnb 0x005D8854
        c.eax = R32(c.edi);  // 005D884D mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005D884F lea eax, [eax+esi*4]
        goto loc_005D8868;  // 005D8852 jmp 0x005D8868
    }
    c.eax = c.esi + 0x1u;  // 005D8854 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005D8857 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005D885A push ecx
    Push(c, c.eax);  // 005D885B push eax
    c.ecx = c.edi;  // 005D885C mov ecx, edi
    CallAt(c, 0x00015A90, 0x005D8863);  // 005D885E call 0x00015A90
    c.edx = R32(c.edi);  // 005D8863 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005D8865 lea eax, [edx+esi*4]
loc_005D8868:
    c.eax = R32(c.eax);  // 005D8868 mov eax, [eax]
    Push(c, c.ebp);  // 005D886A push ebp
    Push(c, 0x1u);  // 005D886B push 0x01
    Push(c, 0x1u);  // 005D886D push 0x01
    Push(c, c.eax);  // 005D886F push eax
    CallAt(c, R32(0x9223A0u), 0x005D8876);  // 005D8870 call [0x009223A0]
    c.eax = R32(0x921EBCu);  // 005D8876 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005D887B mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x10u;  // 005D8881 add esp, 0x10
    c.edx = 0u;  // 005D8884 xor edx, edx
    c.esi = c.esi + 1u;  // 005D8886 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005D8889 setl dl
    c.ecx = c.edx;  // 005D888C mov ecx, edx
    if (c.ecx != c.ebp) goto loc_005D8842;  // 005D8890 jnz 0x005D8842
loc_005D8892:
    Push(c, 0x80B9C4u);  // 005D8892 push 0x80B9C4
    c.ecx = c.esp + 0x14u;  // 005D8897 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D88A0);  // 005D889B call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 005D88A0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005D88A4 push eax
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 005D88A5 mov byte ptr [esp+0x50], 0x06
    CallAt(c, R32(0x922494u), 0x005D88B0);  // 005D88AA call [0x00922494]
    c.esi = c.eax;  // 005D88B0 mov esi, eax
    Push(c, c.ebp);  // 005D88B2 push ebp
    Push(c, c.esi);  // 005D88B3 push esi
    CallAt(c, R32(0x9224A4u), 0x005D88BA);  // 005D88B4 call [0x009224A4]
    Push(c, c.esi);  // 005D88BA push esi
    CallAt(c, 0x0011E780, 0x005D88C0);  // 005D88BB call 0x0011E780
    c.esp = c.esp + 0x10u;  // 005D88C0 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005D88C3 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D88C7 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005D88D1);  // 005D88CC call 0x0011D640
    Push(c, 0x80B9B4u);  // 005D88D1 push 0x80B9B4
    c.ecx = c.esp + 0x14u;  // 005D88D6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D88DF);  // 005D88DA call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005D88DF mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x864u);  // 005D88E5 mov eax, [ecx+0x864]
    Push(c, c.esi);  // 005D88EB push esi
    c.edx = c.esp + 0x14u;  // 005D88EC lea edx, [esp+0x14]
    Push(c, c.edx);  // 005D88F0 push edx
    Push(c, c.eax);  // 005D88F1 push eax
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 005D88F2 mov byte ptr [esp+0x58], 0x07
    CallAt(c, R32(0x922548u), 0x005D88FD);  // 005D88F7 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005D88FD add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005D8900 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D8904 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005D890E);  // 005D8909 call 0x0011D640
    Push(c, 0x3F800000u);  // 005D890E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005D8918);  // 005D8913 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005D8918 add esp, 0x04
    Push(c, 0x80B9D8u);  // 005D891B push 0x80B9D8
    c.ecx = c.esp + 0x14u;  // 005D8920 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D8929);  // 005D8924 call 0x0011EB50
    c.eax = R32(c.eax);  // 005D8929 mov eax, [eax]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 005D892D mov byte ptr [esp+0x4C], 0x08
    if (ua != ub) {  // 005D8932 jz 0x005D8939
        c.eax = c.eax + 0x6u;  // 005D8934 add eax, 0x06
        goto loc_005D893B;  // 005D8937 jmp 0x005D893B
    }
    c.eax = 0u;  // 005D8939 xor eax, eax
loc_005D893B:
    Push(c, c.eax);  // 005D893B push eax
    CallAt(c, R32(0x922320u), 0x005D8942);  // 005D893C call [0x00922320]
    c.esp = c.esp + 0x4u;  // 005D8942 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 005D8945 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D8949 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005D8953);  // 005D894E call 0x0011D640
    Push(c, 0x80B9A0u);  // 005D8953 push 0x80B9A0
    c.ecx = c.esp + 0x14u;  // 005D8958 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D8961);  // 005D895C call 0x0011EB50
    Push(c, c.ebp);  // 005D8961 push ebp
    Push(c, c.ebp);  // 005D8962 push ebp
    Push(c, c.ebp);  // 005D8963 push ebp
    c.eax = c.esp + 0x1Cu;  // 005D8964 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D8968 push 0xD786B4C
    Push(c, c.eax);  // 005D896D push eax
    W8(c.esp + 0x60u, uint8_t(0x9u));  // 005D896E mov byte ptr [esp+0x60], 0x09
    CallAt(c, R32(0x9221C4u), 0x005D8979);  // 005D8973 call [0x009221C4]
    Push(c, c.eax);  // 005D8979 push eax
    CallAt(c, R32(0x922540u), 0x005D8980);  // 005D897A call [0x00922540]
    c.esp = c.esp + 0x18u;  // 005D8980 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005D8983 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D8987 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005D8991);  // 005D898C call 0x0011D640
    Push(c, c.ecx);  // 005D8991 push ecx
    c.ecx = c.esp;  // 005D8992 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005D8994 mov [esp+0x14], esp
    Push(c, 0x80B98Cu);  // 005D8998 push 0x80B98C
    CallAt(c, 0x0011EB50, 0x005D89A2);  // 005D899D call 0x0011EB50
    CallAt(c, 0x005BD720, 0x005D89A7);  // 005D89A2 call 0x005BD720
    c.esp = c.esp + 0x4u;  // 005D89A7 add esp, 0x04
    Push(c, 0x80B974u);  // 005D89AA push 0x80B974
    c.ecx = c.esp + 0x14u;  // 005D89AF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D89B8);  // 005D89B3 call 0x0011EB50
    Push(c, c.ebp);  // 005D89B8 push ebp
    Push(c, c.ebp);  // 005D89B9 push ebp
    Push(c, c.ebp);  // 005D89BA push ebp
    c.ecx = c.esp + 0x1Cu;  // 005D89BB lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D89BF push 0xD786B4C
    Push(c, c.ecx);  // 005D89C4 push ecx
    W8(c.esp + 0x60u, uint8_t(0xAu));  // 005D89C5 mov byte ptr [esp+0x60], 0x0A
    CallAt(c, R32(0x9221C4u), 0x005D89D0);  // 005D89CA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D89D0 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D89D3 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005D89D7 mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D89D9 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005D89E3);  // 005D89DE call 0x0011D640
    Push(c, 0x80B964u);  // 005D89E3 push 0x80B964
    c.ecx = c.esp + 0x14u;  // 005D89E8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D89F1);  // 005D89EC call 0x0011EB50
    Push(c, c.ebp);  // 005D89F1 push ebp
    Push(c, c.ebp);  // 005D89F2 push ebp
    Push(c, c.ebp);  // 005D89F3 push ebp
    c.edx = c.esp + 0x1Cu;  // 005D89F4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D89F8 push edx
    Push(c, c.esi);  // 005D89F9 push esi
    W8(c.esp + 0x60u, uint8_t(0xBu));  // 005D89FA mov byte ptr [esp+0x60], 0x0B
    CallAt(c, R32(0x9221DCu), 0x005D8A05);  // 005D89FF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005D8A05 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D8A08 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D8A0C mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005D8A16);  // 005D8A11 call 0x0011D640
    Push(c, 0x80B050u);  // 005D8A16 push 0x80B050
    c.ecx = c.esp + 0x14u;  // 005D8A1B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D8A24);  // 005D8A1F call 0x0011EB50
    Push(c, c.ebp);  // 005D8A24 push ebp
    Push(c, c.ebp);  // 005D8A25 push ebp
    Push(c, c.ebp);  // 005D8A26 push ebp
    c.eax = c.esp + 0x1Cu;  // 005D8A27 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005D8A2B push eax
    Push(c, c.esi);  // 005D8A2C push esi
    W8(c.esp + 0x60u, uint8_t(0xCu));  // 005D8A2D mov byte ptr [esp+0x60], 0x0C
    CallAt(c, R32(0x9221DCu), 0x005D8A38);  // 005D8A32 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005D8A38 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D8A3B lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D8A3F mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005D8A49);  // 005D8A44 call 0x0011D640
    W32(c.esp + 0x14u, c.ebp);  // 005D8A49 mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 005D8A4D mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 005D8A51 mov [esp+0x1C], ebp
    LoadSS(c, 0, R32(0x922EB8u));  // 005D8A55 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x80B950u);  // 005D8A5D push 0x80B950
    c.ecx = c.esp + 0x14u;  // 005D8A62 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0xDu));  // 005D8A66 mov byte ptr [esp+0x50], 0x0D
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005D8A6B movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005D8A71 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005D8A77 movss [esp+0x38], xmm0
    CallAt(c, 0x0011EB50, 0x005D8A82);  // 005D8A7D call 0x0011EB50
    Push(c, c.ebp);  // 005D8A82 push ebp
    c.ecx = c.esp + 0x18u;  // 005D8A83 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005D8A87 push ecx
    c.eax = 0x2D36ED4Eu;  // 005D8A88 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D8A8D push eax
    c.edx = c.esp + 0x1Cu;  // 005D8A8E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D8A92 push edx
    W8(c.esp + 0x5Cu, uint8_t(0xEu));  // 005D8A93 mov byte ptr [esp+0x5C], 0x0E
    CallAt(c, 0x0011F5D0, 0x005D8A9D);  // 005D8A98 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D8A9D add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005D8AA0 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0xDu));  // 005D8AA4 mov byte ptr [esp+0x4C], 0x0D
    CallAt(c, 0x0011D640, 0x005D8AAE);  // 005D8AA9 call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 005D8AAE mov eax, [esp+0x1C]
    c.ecx = 0u;  // 005D8AB2 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005D8AB6 setnle cl
    if (c.ecx == c.ebp) goto loc_005D8BAD;  // 005D8ABB jz 0x005D8BAD
    c.edi = 0u;  // 005D8AC1 xor edi, edi
    c.esi = 0x1u;  // 005D8AC3 mov esi, 0x01
loc_005D8AC8:
    c.ebx = c.esi - 0x1u;  // 005D8AC8 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 005D8ACD jnb 0x005D8AD7
        c.eax = R32(c.esp + 0x14u);  // 005D8ACF mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 005D8AD3 add eax, edi
        goto loc_005D8AEC;  // 005D8AD5 jmp 0x005D8AEC
    }
    c.ecx = c.esi + 0x3u;  // 005D8AD7 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D8ADA push ecx
    Push(c, c.esi);  // 005D8ADB push esi
    c.ecx = c.esp + 0x1Cu;  // 005D8ADC lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005D8AE5);  // 005D8AE0 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005D8AE5 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 005D8AE9 lea eax, [edi+edx*1]
loc_005D8AEC:
    c.eax = R32(c.eax);  // 005D8AEC mov eax, [eax]
    Push(c, c.eax);  // 005D8AEE push eax
    c.ecx = c.esp + 0x3Cu;  // 005D8AEF lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005D8AF3 push ecx
    CallAt(c, R32(0x922B20u), 0x005D8AFA);  // 005D8AF4 call [0x00922B20]
    c.edx = R32(c.eax);  // 005D8AFA mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 005D8AFC mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 005D8B00 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 005D8B03 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 005D8B07 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x24u);  // 005D8B0A mov eax, [esp+0x24]
    W32(c.esp + 0x3Cu, c.edx);  // 005D8B0E mov [esp+0x3C], edx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 005D8B12 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EC28u));  // 005D8B18 addss xmm0, [0x0083EC28]
    c.esp = c.esp + 0x8u;  // 005D8B20 add esp, 0x08
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005D8B25 movss [esp+0x34], xmm0
    if (ua < ub) {  // 005D8B2B jnb 0x005D8B35
        c.eax = R32(c.esp + 0x14u);  // 005D8B2D mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 005D8B31 add eax, edi
        goto loc_005D8B4A;  // 005D8B33 jmp 0x005D8B4A
    }
    c.ecx = c.esi + 0x3u;  // 005D8B35 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D8B38 push ecx
    Push(c, c.esi);  // 005D8B39 push esi
    c.ecx = c.esp + 0x1Cu;  // 005D8B3A lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005D8B43);  // 005D8B3E call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005D8B43 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 005D8B47 lea eax, [edi+edx*1]
loc_005D8B4A:
    c.eax = R32(c.eax);  // 005D8B4A mov eax, [eax]
    Push(c, c.eax);  // 005D8B4C push eax
    CallAt(c, R32(0x922568u), 0x005D8B53);  // 005D8B4D call [0x00922568]
    c.eax = R32(c.esp + 0x20u);  // 005D8B53 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 005D8B57 add esp, 0x04
    if (c.ebx < c.eax) {  // 005D8B5C jnb 0x005D8B66
        c.eax = R32(c.esp + 0x14u);  // 005D8B5E mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 005D8B62 add eax, edi
        goto loc_005D8B7B;  // 005D8B64 jmp 0x005D8B7B
    }
    c.ecx = c.esi + 0x3u;  // 005D8B66 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D8B69 push ecx
    Push(c, c.esi);  // 005D8B6A push esi
    c.ecx = c.esp + 0x1Cu;  // 005D8B6B lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005D8B74);  // 005D8B6F call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005D8B74 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 005D8B78 lea eax, [edi+edx*1]
loc_005D8B7B:
    c.eax = R32(c.eax);  // 005D8B7B mov eax, [eax]
    Push(c, c.ebp);  // 005D8B7D push ebp
    Push(c, c.ebp);  // 005D8B7E push ebp
    Push(c, 0x3C23D70Au);  // 005D8B7F push 0x3C23D70A
    c.ecx = c.esp + 0x38u;  // 005D8B84 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005D8B88 push ecx
    Push(c, c.eax);  // 005D8B89 push eax
    CallAt(c, R32(0x922794u), 0x005D8B90);  // 005D8B8A call [0x00922794]
    c.eax = R32(c.esp + 0x30u);  // 005D8B90 mov eax, [esp+0x30]
    c.esp = c.esp + 0x14u;  // 005D8B94 add esp, 0x14
    c.esi = c.esi + 1u;  // 005D8B97 inc esi
    c.ecx = 0u;  // 005D8B98 xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 005D8B9A add edi, 0x04
    c.edx = c.esi - 0x1u;  // 005D8B9D lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 005D8BA2 setl cl
    if (c.ecx != c.ebp) goto loc_005D8AC8;  // 005D8BA7 jnz 0x005D8AC8
loc_005D8BAD:
    Push(c, 0x80B950u);  // 005D8BAD push 0x80B950
    c.ecx = c.esp + 0x14u;  // 005D8BB2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D8BBB);  // 005D8BB6 call 0x0011EB50
    Push(c, c.ebp);  // 005D8BBB push ebp
    Push(c, c.ebp);  // 005D8BBC push ebp
    Push(c, c.ebp);  // 005D8BBD push ebp
    c.eax = c.esp + 0x1Cu;  // 005D8BBE lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D8BC2 push 0xD786B4C
    Push(c, c.eax);  // 005D8BC7 push eax
    W8(c.esp + 0x60u, uint8_t(0xFu));  // 005D8BC8 mov byte ptr [esp+0x60], 0x0F
    CallAt(c, R32(0x9221C4u), 0x005D8BD3);  // 005D8BCD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D8BD3 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D8BD6 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005D8BDA mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t(0xDu));  // 005D8BDC mov byte ptr [esp+0x4C], 0x0D
    CallAt(c, 0x0011D640, 0x005D8BE6);  // 005D8BE1 call 0x0011D640
    Push(c, c.esi);  // 005D8BE6 push esi
    CallAt(c, R32(0x922574u), 0x005D8BED);  // 005D8BE7 call [0x00922574]
    c.ecx = c.esp + 0x3Cu;  // 005D8BED lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 005D8BF1 push esi
    Push(c, c.ecx);  // 005D8BF2 push ecx
    CallAt(c, R32(0x922B20u), 0x005D8BF9);  // 005D8BF3 call [0x00922B20]
    c.edx = R32(c.eax);  // 005D8BF9 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 005D8BFB mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 005D8BFF mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 005D8C02 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005D8C06 mov edx, [eax+0x08]
    W32(c.esp + 0x40u, c.edx);  // 005D8C09 mov [esp+0x40], edx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 005D8C0D movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EC28u));  // 005D8C13 addss xmm0, [0x0083EC28]
    Push(c, c.ebp);  // 005D8C1B push ebp
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005D8C1C movss [esp+0x44], xmm0
    CallAt(c, 0x0011E540, 0x005D8C27);  // 005D8C22 call 0x0011E540
    Push(c, c.esi);  // 005D8C27 push esi
    CallAt(c, R32(0x922568u), 0x005D8C2E);  // 005D8C28 call [0x00922568]
    Push(c, c.ebp);  // 005D8C2E push ebp
    Push(c, c.ebp);  // 005D8C2F push ebp
    Push(c, 0x3C23D70Au);  // 005D8C30 push 0x3C23D70A
    c.eax = c.esp + 0x4Cu;  // 005D8C35 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 005D8C39 push eax
    Push(c, c.esi);  // 005D8C3A push esi
    CallAt(c, R32(0x922794u), 0x005D8C41);  // 005D8C3B call [0x00922794]
    c.edi = R32(c.esp + 0x84u);  // 005D8C41 mov edi, [esp+0x84]
    c.ebx = R32(c.esp + 0x7Cu);  // 005D8C48 mov ebx, [esp+0x7C]
    c.eax = 0u;  // 005D8C4C xor eax, eax
    c.esp = c.esp + 0x28u;  // 005D8C4E add esp, 0x28
    c.esi = 0u;  // 005D8C51 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebp)) ? 1u : 0u);  // 005D8C55 setnle al
    if (c.eax == c.ebp) goto loc_005D8C96;  // 005D8C5A jz 0x005D8C96
    c.esp = c.esp;  // 005D8C5C lea esp, [esp]
loc_005D8C60:
    if (c.esi >= c.edi) {  // 005D8C62 jb 0x005D8C7D
        c.eax = c.esi + 0x1u;  // 005D8C64 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 005D8C67 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005D8C6A push ecx
        Push(c, c.eax);  // 005D8C6B push eax
        c.ecx = c.esp + 0x5Cu;  // 005D8C6C lea ecx, [esp+0x5C]
        CallAt(c, 0x00015A90, 0x005D8C75);  // 005D8C70 call 0x00015A90
        c.ebx = R32(c.esp + 0x54u);  // 005D8C75 mov ebx, [esp+0x54]
        c.edi = R32(c.esp + 0x5Cu);  // 005D8C79 mov edi, [esp+0x5C]
    }
    c.eax = R32(c.ebx + c.esi * 4);  // 005D8C7D mov eax, [ebx+esi*4]
    Push(c, c.eax);  // 005D8C80 push eax
    CallAt(c, R32(0x922564u), 0x005D8C87);  // 005D8C81 call [0x00922564]
    c.esp = c.esp + 0x4u;  // 005D8C87 add esp, 0x04
    c.esi = c.esi + 1u;  // 005D8C8A inc esi
    c.eax = 0u;  // 005D8C8B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 005D8C8F setl al
    if (c.eax != c.ebp) goto loc_005D8C60;  // 005D8C94 jnz 0x005D8C60
loc_005D8C96:
    Push(c, 0x80B938u);  // 005D8C96 push 0x80B938
    c.ecx = c.esp + 0x14u;  // 005D8C9B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D8CA4);  // 005D8C9F call 0x0011EB50
    Push(c, c.ebp);  // 005D8CA4 push ebp
    Push(c, c.ebp);  // 005D8CA5 push ebp
    Push(c, c.ebp);  // 005D8CA6 push ebp
    c.edx = c.esp + 0x1Cu;  // 005D8CA7 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D8CAB push 0xD786B4C
    Push(c, c.edx);  // 005D8CB0 push edx
    W8(c.esp + 0x60u, uint8_t(0x10u));  // 005D8CB1 mov byte ptr [esp+0x60], 0x10
    CallAt(c, R32(0x9221C4u), 0x005D8CBC);  // 005D8CB6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D8CBC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D8CBF lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005D8CC3 mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t(0xDu));  // 005D8CC5 mov byte ptr [esp+0x4C], 0x0D
    CallAt(c, 0x0011D640, 0x005D8CCF);  // 005D8CCA call 0x0011D640
    Push(c, c.esi);  // 005D8CCF push esi
    CallAt(c, R32(0x922574u), 0x005D8CD6);  // 005D8CD0 call [0x00922574]
    c.ecx = R32(0x921EBCu);  // 005D8CD6 mov ecx, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005D8CDC add esp, 0x04
    if (c.ecx != c.ebp) {  // 005D8CE1 jz 0x005D8CE8
        c.ecx = c.ecx + 0x4u;  // 005D8CE3 add ecx, 0x04
        goto loc_005D8CEA;  // 005D8CE6 jmp 0x005D8CEA
    }
    c.ecx = 0u;  // 005D8CE8 xor ecx, ecx
loc_005D8CEA:
    Push(c, c.ecx);  // 005D8CEA push ecx
    c.eax = c.esp;  // 005D8CEB mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D8CED mov [esp+0x14], esp
    Push(c, c.ecx);  // 005D8CF1 push ecx
    W32(c.eax, 0x3u);  // 005D8CF2 mov dword ptr [eax], 0x03
    c.ecx = R32(c.ecx);  // 005D8CF8 mov ecx, [ecx]
    c.eax = c.esp;  // 005D8CFA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005D8CFC mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005D8D00 mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005D8D07);  // 005D8D02 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005D8D07 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005D8D0C add esp, 0x08
    if (c.eax != c.ebp) {  // 005D8D11 jz 0x005D8D18
        c.eax = c.eax + 0x4u;  // 005D8D13 add eax, 0x04
        goto loc_005D8D1A;  // 005D8D16 jmp 0x005D8D1A
    }
    c.eax = 0u;  // 005D8D18 xor eax, eax
loc_005D8D1A:
    c.esi = R32(c.eax);  // 005D8D1A mov esi, [eax]
    Push(c, 0xCu);  // 005D8D1C push 0x0C
    CallAt(c, R32(0x922928u), 0x005D8D24);  // 005D8D1E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D8D24 add esp, 0x04
    if (c.eax != c.ebp) {  // 005D8D29 jz 0x005D8D3D
        W32(c.eax, 0x7F5BA0u);  // 005D8D2B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CB570u);  // 005D8D31 mov dword ptr [eax+0x04], 0x5CB570
        W32(c.eax + 0x8u, c.esi);  // 005D8D38 mov [eax+0x08], esi
        goto loc_005D8D3F;  // 005D8D3B jmp 0x005D8D3F
    }
    c.eax = 0u;  // 005D8D3D xor eax, eax
loc_005D8D3F:
    Push(c, c.ebp);  // 005D8D3F push ebp
    Push(c, c.eax);  // 005D8D40 push eax
    Push(c, c.esi);  // 005D8D41 push esi
    Push(c, c.ebp);  // 005D8D42 push ebp
    Push(c, c.ebp);  // 005D8D43 push ebp
    Push(c, c.ebp);  // 005D8D44 push ebp
    CallAt(c, R32(0x92216Cu), 0x005D8D4B);  // 005D8D45 call [0x0092216C]
    c.eax = R32(c.esp + 0x2Cu);  // 005D8D4B mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 005D8D4F add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D8D54 mov byte ptr [esp+0x4C], 0x01
    if (ua != ub) {  // 005D8D59 jz 0x005D8D64
        Push(c, c.eax);  // 005D8D5B push eax
        CallAt(c, 0x002F5E10, 0x005D8D61);  // 005D8D5C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D8D61 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 005D8D64 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 005D8D6A mov byte ptr [esp+0x4C], 0x00
    if (ua != ub) {  // 005D8D6F jz 0x005D8D7A
        Push(c, c.eax);  // 005D8D71 push eax
        CallAt(c, 0x002F5E10, 0x005D8D77);  // 005D8D72 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D8D77 add esp, 0x04
    }
    ua = c.ebx; ub = c.ebp;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 005D8D7C mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != ub) {  // 005D8D84 jz 0x005D8D8F
        Push(c, c.ebx);  // 005D8D86 push ebx
        CallAt(c, 0x002F5E10, 0x005D8D8C);  // 005D8D87 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D8D8C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 005D8D8F mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 005D8D93 pop edi
    c.esi = Pop(c);  // 005D8D94 pop esi
    c.ebp = Pop(c);  // 005D8D95 pop ebp
    W32(c.fs_base, c.ecx);  // 005D8D96 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D8D9D pop ebx
    c.esp = c.esp + 0x40u;  // 005D8D9E add esp, 0x40
    return Ret(c);  // 005D8DA1 ret
}

// BroLvl_gela_Event5TopBridge_WaitFramesLoop_5DB1C0 (005DB1C0): the texts trig_evnt05_topbridge, pvt_parker, targetname, nod_event05_bridge_flee, axis, SQD_HAW_SUP_08_PourItOn, BAN_BLO_Thatsrightrun, trig_evnt05_kcheck520, ent_evnt04_searchlight, ent_evnt04_lightbeam, trig_evnt03_bunkerB_bomb, stop gliders, stop flak, SQD_BLO_ALC_01_AllClearSa, SQD_HAW_ALC_05_ClearUp; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, ScriptString_Release, Scr_WaitFrames, ScrArray_AppendEntityList, Scr_Wait, DynArray_ReserveInt0_PROLOGUE, DynArray_Resize, Scr_WaitTill, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0, BroLvl_gela_ObjectiveThread, Scr_HashName, BroLvl_gela_Event5RangerPass, Scr_Free; the script interface's 0x9221C4, 0x922520, 0x922928, 0x92216C, 0x92268C, 0x9223D0, 0x922688, 0x92220C, 0x922540, 0x9221A4, 0x922210; a loop; an SEH frame
void BroLvl_gela_Event5TopBridge_WaitFramesLoop_5DB1C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005DB1C0 push 0xFFFFFFFF
    Push(c, 0x350F9Cu);  // 005DB1C2 push 0x350F9C
    c.eax = R32(c.fs_base);  // 005DB1C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DB1CD push eax
    W32(c.fs_base, c.esp);  // 005DB1CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 005DB1D5 sub esp, 0x2C
    Push(c, c.ebx);  // 005DB1D8 push ebx
    Push(c, c.ebp);  // 005DB1D9 push ebp
    Push(c, c.esi);  // 005DB1DA push esi
    Push(c, c.edi);  // 005DB1DB push edi
    Push(c, c.ecx);  // 005DB1DC push ecx
    c.ecx = c.esp;  // 005DB1DD mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005DB1DF mov [esp+0x14], esp
    Push(c, 0x80BFD4u);  // 005DB1E3 push 0x80BFD4
    CallAt(c, 0x0011EB50, 0x005DB1ED);  // 005DB1E8 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005DB1F2);  // 005DB1ED call 0x005BD600
    c.esp = c.esp + 0x4u;  // 005DB1F2 add esp, 0x04
    Push(c, 0x80B778u);  // 005DB1F5 push 0x80B778
    c.ecx = c.esp + 0x14u;  // 005DB1FA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DB203);  // 005DB1FE call 0x0011EB50
    c.edi = 0u;  // 005DB203 xor edi, edi
    Push(c, c.edi);  // 005DB205 push edi
    Push(c, c.edi);  // 005DB206 push edi
    Push(c, c.edi);  // 005DB207 push edi
    c.eax = c.esp + 0x1Cu;  // 005DB208 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005DB20C push 0xD786B4C
    Push(c, c.eax);  // 005DB211 push eax
    W32(c.esp + 0x58u, c.edi);  // 005DB212 mov [esp+0x58], edi
    CallAt(c, R32(0x9221C4u), 0x005DB21C);  // 005DB216 call [0x009221C4]
    Push(c, c.edi);  // 005DB21C push edi
    Push(c, c.eax);  // 005DB21D push eax
    CallAt(c, R32(0x922520u), 0x005DB224);  // 005DB21E call [0x00922520]
    c.ecx = R32(0x921EBCu);  // 005DB224 mov ecx, [0x00921EBC]
    W32(c.ecx + 0x88Cu, c.eax);  // 005DB22A mov [ecx+0x88C], eax
    c.esp = c.esp + 0x1Cu;  // 005DB230 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 005DB233 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 005DB237 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005DB244);  // 005DB23F call 0x0011D640
    Push(c, c.edi);  // 005DB244 push edi
    CallAt(c, 0x0011E540, 0x005DB24A);  // 005DB245 call 0x0011E540
    c.edx = R32(0x921EBCu);  // 005DB24A mov edx, [0x00921EBC]
    c.esi = R32(c.edx + 0x88Cu);  // 005DB250 mov esi, [edx+0x88C]
    Push(c, 0xCu);  // 005DB256 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DB25E);  // 005DB258 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005DB25E add esp, 0x08
    if (c.eax != c.edi) {  // 005DB263 jz 0x005DB277
        W32(c.eax, 0x7F5BA0u);  // 005DB265 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005DB26B mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 005DB272 mov [eax+0x08], esi
        goto loc_005DB279;  // 005DB275 jmp 0x005DB279
    }
    c.eax = 0u;  // 005DB277 xor eax, eax
loc_005DB279:
    Push(c, c.edi);  // 005DB279 push edi
    Push(c, c.eax);  // 005DB27A push eax
    Push(c, c.esi);  // 005DB27B push esi
    Push(c, c.edi);  // 005DB27C push edi
    Push(c, c.edi);  // 005DB27D push edi
    Push(c, c.edi);  // 005DB27E push edi
    CallAt(c, R32(0x92216Cu), 0x005DB285);  // 005DB27F call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005DB285 mov eax, [0x00921EBC]
    c.ecx = R32(0x921ED0u);  // 005DB28A mov ecx, [0x00921ED0]
    c.eax = R32(c.eax + 0x88Cu);  // 005DB290 mov eax, [eax+0x88C]
    Push(c, c.ecx);  // 005DB296 push ecx
    Push(c, c.eax);  // 005DB297 push eax
    CallAt(c, R32(0x92268Cu), 0x005DB29E);  // 005DB298 call [0x0092268C]
    c.esp = c.esp + 0x20u;  // 005DB29E add esp, 0x20
    W32(c.esp + 0x24u, c.edi);  // 005DB2A1 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 005DB2A5 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 005DB2A9 mov [esp+0x2C], edi
    c.esi = 0x1u;  // 005DB2AD mov esi, 0x01
    Push(c, 0x82DDA8u);  // 005DB2B2 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005DB2B7 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.esi);  // 005DB2BB mov [esp+0x48], esi
    CallAt(c, 0x0011EB50, 0x005DB2C4);  // 005DB2BF call 0x0011EB50
    SetLow8(c.ebx, 0x2u);  // 005DB2C4 mov bl, 0x02
    Push(c, 0x80BFBCu);  // 005DB2C6 push 0x80BFBC
    c.ecx = c.esp + 0x14u;  // 005DB2CB lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 005DB2CF mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011EB50, 0x005DB2D8);  // 005DB2D3 call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 005DB2D8 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005DB2DC push edx
    c.eax = c.esp + 0x18u;  // 005DB2DD lea eax, [esp+0x18]
    Push(c, c.eax);  // 005DB2E1 push eax
    c.ecx = c.esp + 0x18u;  // 005DB2E2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005DB2E6 push ecx
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 005DB2E7 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011F1B0, 0x005DB2F1);  // 005DB2EC call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 005DB2F1 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005DB2F4 lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 005DB2F8 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x005DB301);  // 005DB2FC call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005DB301 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 005DB305 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011D640, 0x005DB30F);  // 005DB30A call 0x0011D640
    W32(c.esp + 0x30u, c.edi);  // 005DB30F mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 005DB313 mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 005DB317 mov [esp+0x38], edi
    Push(c, 0x3DCCCCCDu);  // 005DB31B push 0x3DCCCCCD
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 005DB320 mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011E4F0, 0x005DB32A);  // 005DB325 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005DB32A add esp, 0x04
    Push(c, 0x83208Cu);  // 005DB32D push 0x83208C
    c.ecx = c.esp + 0x18u;  // 005DB332 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005DB33B);  // 005DB336 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 005DB33B lea edx, [esp+0x14]
    Push(c, c.edx);  // 005DB33F push edx
    c.eax = c.esp + 0x34u;  // 005DB340 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005DB344 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 005DB345 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, R32(0x9223D0u), 0x005DB350);  // 005DB34A call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 005DB350 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005DB353 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 005DB357 mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D640, 0x005DB361);  // 005DB35C call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 005DB361 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 005DB365 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 005DB369 setnle al
    if (c.eax == c.edi) goto loc_005DB3DD;  // 005DB36E jz 0x005DB3DD
loc_005DB370:
    c.ebx = c.esi - 0x1u;  // 005DB370 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 005DB375 jnb 0x005DB380
        c.ecx = R32(c.esp + 0x24u);  // 005DB377 mov ecx, [esp+0x24]
        c.ebp = c.edi + c.ecx * 1;  // 005DB37B lea ebp, [edi+ecx*1]
        goto loc_005DB395;  // 005DB37E jmp 0x005DB395
    }
    c.edx = c.esi + 0x3u;  // 005DB380 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005DB383 push edx
    Push(c, c.esi);  // 005DB384 push esi
    c.ecx = c.esp + 0x2Cu;  // 005DB385 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045D480, 0x005DB38E);  // 005DB389 call 0x0045D480
    c.eax = R32(c.esp + 0x24u);  // 005DB38E mov eax, [esp+0x24]
    c.ebp = c.edi + c.eax * 1;  // 005DB392 lea ebp, [edi+eax*1]
loc_005DB395:
    if (c.ebx < R32(c.esp + 0x38u)) {  // 005DB399 jnb 0x005DB3A4
        c.ecx = R32(c.esp + 0x30u);  // 005DB39B mov ecx, [esp+0x30]
        c.eax = c.edi + c.ecx * 1;  // 005DB39F lea eax, [edi+ecx*1]
        goto loc_005DB3B8;  // 005DB3A2 jmp 0x005DB3B8
    }
    c.edx = c.esi + 0x3u;  // 005DB3A4 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005DB3A7 push edx
    Push(c, c.esi);  // 005DB3A8 push esi
    c.ecx = c.esp + 0x38u;  // 005DB3A9 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x005DB3B2);  // 005DB3AD call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 005DB3B2 mov eax, [esp+0x30]
    c.eax = c.eax + c.edi;  // 005DB3B6 add eax, edi
loc_005DB3B8:
    c.eax = R32(c.eax);  // 005DB3B8 mov eax, [eax]
    Push(c, c.ebp);  // 005DB3BA push ebp
    Push(c, c.eax);  // 005DB3BB push eax
    CallAt(c, R32(0x922688u), 0x005DB3C2);  // 005DB3BC call [0x00922688]
    c.ecx = R32(c.esp + 0x34u);  // 005DB3C2 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 005DB3C6 add esp, 0x08
    c.esi = c.esi + 1u;  // 005DB3C9 inc esi
    c.eax = 0u;  // 005DB3CA xor eax, eax
    c.edi = c.edi + 0x4u;  // 005DB3CC add edi, 0x04
    c.edx = c.esi - 0x1u;  // 005DB3CF lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 005DB3D4 setl al
    if (c.eax != 0) goto loc_005DB370;  // 005DB3D9 jnz 0x005DB370
    c.edi = 0u;  // 005DB3DB xor edi, edi
loc_005DB3DD:
    Push(c, 0x8090B0u);  // 005DB3DD push 0x8090B0
    c.ecx = c.esp + 0x18u;  // 005DB3E2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005DB3EB);  // 005DB3E6 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005DB3EB mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005DB3F0 mov eax, [eax+0x864]
    Push(c, c.edi);  // 005DB3F6 push edi
    Push(c, 0x9BCFE79Fu);  // 005DB3F7 push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005DB3FC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005DB400 push ecx
    Push(c, c.eax);  // 005DB401 push eax
    W8(c.esp + 0x54u, uint8_t(0x6u));  // 005DB402 mov byte ptr [esp+0x54], 0x06
    CallAt(c, R32(0x92220Cu), 0x005DB40D);  // 005DB407 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005DB40D add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005DB410 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 005DB414 mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D640, 0x005DB41E);  // 005DB419 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005DB41E mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005DB424 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005DB429 push eax
    Push(c, c.ecx);  // 005DB42A push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005DB42B mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005DB431 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DB433 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005DB437 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005DB43E);  // 005DB439 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005DB43E add esp, 0x08
    Push(c, 0x808884u);  // 005DB441 push 0x808884
    c.ecx = c.esp + 0x18u;  // 005DB446 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005DB44F);  // 005DB44A call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005DB44F mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005DB455 mov eax, [edx+0x848]
    Push(c, c.edi);  // 005DB45B push edi
    Push(c, 0x9BCFE79Fu);  // 005DB45C push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005DB461 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005DB465 push ecx
    Push(c, c.eax);  // 005DB466 push eax
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 005DB467 mov byte ptr [esp+0x54], 0x07
    CallAt(c, R32(0x92220Cu), 0x005DB472);  // 005DB46C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005DB472 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005DB475 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 005DB479 mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D640, 0x005DB483);  // 005DB47E call 0x0011D640
    Push(c, c.ecx);  // 005DB483 push ecx
    c.ecx = c.esp;  // 005DB484 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005DB486 mov [esp+0x18], esp
    Push(c, 0x80BFA4u);  // 005DB48A push 0x80BFA4
    CallAt(c, 0x0011EB50, 0x005DB494);  // 005DB48F call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005DB499);  // 005DB494 call 0x005C30F0
    c.esp = c.esp + 0x4u;  // 005DB499 add esp, 0x04
    Push(c, 0x80BE80u);  // 005DB49C push 0x80BE80
    c.ecx = c.esp + 0x18u;  // 005DB4A1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005DB4AA);  // 005DB4A5 call 0x0011EB50
    Push(c, c.edi);  // 005DB4AA push edi
    Push(c, c.edi);  // 005DB4AB push edi
    Push(c, c.edi);  // 005DB4AC push edi
    c.edx = c.esp + 0x20u;  // 005DB4AD lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005DB4B1 push 0xD786B4C
    Push(c, c.edx);  // 005DB4B6 push edx
    W8(c.esp + 0x58u, uint8_t(0x8u));  // 005DB4B7 mov byte ptr [esp+0x58], 0x08
    CallAt(c, R32(0x9221C4u), 0x005DB4C2);  // 005DB4BC call [0x009221C4]
    Push(c, c.eax);  // 005DB4C2 push eax
    CallAt(c, R32(0x922540u), 0x005DB4C9);  // 005DB4C3 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 005DB4C9 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 005DB4CC lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 005DB4D0 mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D640, 0x005DB4DA);  // 005DB4D5 call 0x0011D640
    Push(c, 0x80BE68u);  // 005DB4DA push 0x80BE68
    c.ecx = c.esp + 0x18u;  // 005DB4DF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005DB4E8);  // 005DB4E3 call 0x0011EB50
    Push(c, c.edi);  // 005DB4E8 push edi
    Push(c, c.edi);  // 005DB4E9 push edi
    Push(c, c.edi);  // 005DB4EA push edi
    c.eax = c.esp + 0x20u;  // 005DB4EB lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005DB4EF push 0xD786B4C
    Push(c, c.eax);  // 005DB4F4 push eax
    W8(c.esp + 0x58u, uint8_t(0x9u));  // 005DB4F5 mov byte ptr [esp+0x58], 0x09
    CallAt(c, R32(0x9221C4u), 0x005DB500);  // 005DB4FA call [0x009221C4]
    Push(c, c.eax);  // 005DB500 push eax
    CallAt(c, R32(0x922540u), 0x005DB507);  // 005DB501 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 005DB507 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 005DB50A lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 005DB50E mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D640, 0x005DB518);  // 005DB513 call 0x0011D640
    Push(c, 0x80AC90u);  // 005DB518 push 0x80AC90
    c.ecx = c.esp + 0x18u;  // 005DB51D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005DB526);  // 005DB521 call 0x0011EB50
    Push(c, c.edi);  // 005DB526 push edi
    Push(c, c.edi);  // 005DB527 push edi
    Push(c, c.edi);  // 005DB528 push edi
    c.ecx = c.esp + 0x20u;  // 005DB529 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005DB52D push 0xD786B4C
    Push(c, c.ecx);  // 005DB532 push ecx
    W8(c.esp + 0x58u, uint8_t(0xAu));  // 005DB533 mov byte ptr [esp+0x58], 0x0A
    CallAt(c, R32(0x9221C4u), 0x005DB53E);  // 005DB538 call [0x009221C4]
    Push(c, c.eax);  // 005DB53E push eax
    CallAt(c, R32(0x922540u), 0x005DB545);  // 005DB53F call [0x00922540]
    c.esp = c.esp + 0x18u;  // 005DB545 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 005DB548 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 005DB54C mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D640, 0x005DB556);  // 005DB551 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005DB556 mov eax, [0x00921EBC]
    if (c.eax != c.edi) {  // 005DB55D jz 0x005DB564
        c.ecx = c.eax + 0x4u;  // 005DB55F lea ecx, [eax+0x04]
        goto loc_005DB566;  // 005DB562 jmp 0x005DB566
    }
    c.ecx = 0u;  // 005DB564 xor ecx, ecx
loc_005DB566:
    Push(c, c.ecx);  // 005DB566 push ecx
    c.eax = c.esp;  // 005DB567 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005DB569 mov [esp+0x18], esp
    W32(c.eax, 0x8u);  // 005DB56D mov dword ptr [eax], 0x08
    c.edx = R32(c.ecx);  // 005DB573 mov edx, [ecx]
    Push(c, c.ecx);  // 005DB575 push ecx
    c.eax = c.esp;  // 005DB576 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DB578 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005DB57C mov [eax], edx
    CallAt(c, 0x005BCA20, 0x005DB583);  // 005DB57E call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005DB583 mov eax, [0x00921EBC]
    W8(c.eax + 0x85Cu, uint8_t(0x1u));  // 005DB588 mov byte ptr [eax+0x85C], 0x01
    c.eax = R32(0x921EBCu);  // 005DB58F mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005DB594 add esp, 0x08
    if (c.eax != c.edi) {  // 005DB599 jz 0x005DB5A0
        c.esi = c.eax + 0x4u;  // 005DB59B lea esi, [eax+0x04]
        goto loc_005DB5A2;  // 005DB59E jmp 0x005DB5A2
    }
    c.esi = 0u;  // 005DB5A0 xor esi, esi
loc_005DB5A2:
    c.ecx = c.esp + 0x14u;  // 005DB5A2 lea ecx, [esp+0x14]
    Push(c, 0x80ADE8u);  // 005DB5A6 push 0x80ADE8
    Push(c, c.ecx);  // 005DB5AB push ecx
    CallAt(c, 0x0011D890, 0x005DB5B1);  // 005DB5AC call 0x0011D890
    c.eax = R32(c.eax);  // 005DB5B1 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005DB5B3 mov ecx, [esi]
    Push(c, c.eax);  // 005DB5B5 push eax
    Push(c, c.ecx);  // 005DB5B6 push ecx
    CallAt(c, R32(0x9221A4u), 0x005DB5BD);  // 005DB5B7 call [0x009221A4]
    c.esi = R32(0x921EBCu);  // 005DB5BD mov esi, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005DB5C3 add esp, 0x10
    if (c.esi != c.edi) {  // 005DB5C8 jz 0x005DB5CF
        c.esi = c.esi + 0x4u;  // 005DB5CA add esi, 0x04
        goto loc_005DB5D1;  // 005DB5CD jmp 0x005DB5D1
    }
    c.esi = 0u;  // 005DB5CF xor esi, esi
loc_005DB5D1:
    c.edx = c.esp + 0x14u;  // 005DB5D1 lea edx, [esp+0x14]
    Push(c, 0x808F5Cu);  // 005DB5D5 push 0x808F5C
    Push(c, c.edx);  // 005DB5DA push edx
    CallAt(c, 0x0011D890, 0x005DB5E0);  // 005DB5DB call 0x0011D890
    c.eax = R32(c.eax);  // 005DB5E0 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005DB5E2 mov ecx, [esi]
    Push(c, c.eax);  // 005DB5E4 push eax
    Push(c, c.ecx);  // 005DB5E5 push ecx
    CallAt(c, R32(0x9221A4u), 0x005DB5EC);  // 005DB5E6 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 005DB5EC add esp, 0x10
    W32(c.esp + 0x18u, c.edi);  // 005DB5EF mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 005DB5F3 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 005DB5F7 mov [esp+0x20], edi
    SetLow8(c.ebx, 0xBu);  // 005DB5FB mov bl, 0x0B
    Push(c, 0x83208Cu);  // 005DB5FD push 0x83208C
    c.ecx = c.esp + 0x18u;  // 005DB602 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 005DB606 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011EB50, 0x005DB60F);  // 005DB60A call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 005DB60F lea eax, [esp+0x14]
    Push(c, c.eax);  // 005DB613 push eax
    c.ecx = c.esp + 0x1Cu;  // 005DB614 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005DB618 push ecx
    W8(c.esp + 0x4Cu, uint8_t(0xCu));  // 005DB619 mov byte ptr [esp+0x4C], 0x0C
    CallAt(c, R32(0x9223D0u), 0x005DB624);  // 005DB61E call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 005DB624 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005DB627 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 005DB62B mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x005DB634);  // 005DB62F call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 005DB634 mov eax, [esp+0x20]
    c.ecx = 0u;  // 005DB638 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 005DB63C setnle cl
    if (c.ecx == c.edi) goto loc_005DB71B;  // 005DB641 jz 0x005DB71B
    c.ebp = 0u;  // 005DB647 xor ebp, ebp
    c.esi = 0x1u;  // 005DB649 mov esi, 0x01
    c.edi = c.edi;  // 005DB64E mov edi, edi
loc_005DB650:
    c.edi = c.esi - 0x1u;  // 005DB650 lea edi, [esi-0x01]
    if (c.edi < c.eax) {  // 005DB655 jnb 0x005DB660
        c.edx = R32(c.esp + 0x18u);  // 005DB657 mov edx, [esp+0x18]
        c.eax = c.edx + c.ebp * 1;  // 005DB65B lea eax, [edx+ebp*1]
        goto loc_005DB675;  // 005DB65E jmp 0x005DB675
    }
    c.eax = c.esi + 0x3u;  // 005DB660 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005DB663 push eax
    Push(c, c.esi);  // 005DB664 push esi
    c.ecx = c.esp + 0x20u;  // 005DB665 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005DB66E);  // 005DB669 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 005DB66E mov ecx, [esp+0x18]
    c.eax = c.ecx + c.ebp * 1;  // 005DB672 lea eax, [ecx+ebp*1]
loc_005DB675:
    c.eax = R32(c.eax);  // 005DB675 mov eax, [eax]
    Push(c, c.eax);  // 005DB677 push eax
    CallAt(c, R32(0x922210u), 0x005DB67E);  // 005DB678 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005DB67E add esp, 0x04
    if (c.eax == 0) goto loc_005DB6FD;  // 005DB683 jz 0x005DB6FD
    ua = c.edi; ub = R32(c.esp + 0x20u);
    LoadSS(c, 0, R32(0x83EBF8u));  // 005DB689 movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005DB691 movss [esp+0x14], xmm0
    if (ua < ub) {  // 005DB697 jnb 0x005DB6A2
        c.edx = R32(c.esp + 0x18u);  // 005DB699 mov edx, [esp+0x18]
        c.eax = c.edx + c.ebp * 1;  // 005DB69D lea eax, [edx+ebp*1]
        goto loc_005DB6B7;  // 005DB6A0 jmp 0x005DB6B7
    }
    c.eax = c.esi + 0x3u;  // 005DB6A2 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005DB6A5 push eax
    Push(c, c.esi);  // 005DB6A6 push esi
    c.ecx = c.esp + 0x20u;  // 005DB6A7 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005DB6B0);  // 005DB6AB call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 005DB6B0 mov ecx, [esp+0x18]
    c.eax = c.ecx + c.ebp * 1;  // 005DB6B4 lea eax, [ecx+ebp*1]
loc_005DB6B7:
    c.edi = R32(c.eax);  // 005DB6B7 mov edi, [eax]
    Push(c, 0x14u);  // 005DB6B9 push 0x14
    CallAt(c, R32(0x922928u), 0x005DB6C1);  // 005DB6BB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DB6C1 add esp, 0x04
    if (c.eax != 0) {  // 005DB6C6 jz 0x005DB6E8
        c.edx = R32(c.esp + 0x14u);  // 005DB6C8 mov edx, [esp+0x14]
        W32(c.eax, 0x7F49ECu);  // 005DB6CC mov dword ptr [eax], 0x7F49EC
        W32(c.eax + 0x4u, 0x5C7CA0u);  // 005DB6D2 mov dword ptr [eax+0x04], 0x5C7CA0
        W32(c.eax + 0x8u, c.edi);  // 005DB6D9 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x3u);  // 005DB6DC mov dword ptr [eax+0x0C], 0x03
        W32(c.eax + 0x10u, c.edx);  // 005DB6E3 mov [eax+0x10], edx
        goto loc_005DB6EA;  // 005DB6E6 jmp 0x005DB6EA
    }
    c.eax = 0u;  // 005DB6E8 xor eax, eax
loc_005DB6EA:
    Push(c, 0x0u);  // 005DB6EA push 0x00
    Push(c, c.eax);  // 005DB6EC push eax
    Push(c, c.edi);  // 005DB6ED push edi
    Push(c, 0x0u);  // 005DB6EE push 0x00
    Push(c, 0x0u);  // 005DB6F0 push 0x00
    Push(c, 0x0u);  // 005DB6F2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DB6FA);  // 005DB6F4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005DB6FA add esp, 0x18
loc_005DB6FD:
    c.eax = R32(c.esp + 0x20u);  // 005DB6FD mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 005DB701 inc esi
    c.edx = 0u;  // 005DB702 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 005DB704 lea ecx, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 005DB707 add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005DB70C setl dl
    c.ecx = c.edx;  // 005DB70F mov ecx, edx
    if (c.ecx != 0) goto loc_005DB650;  // 005DB713 jnz 0x005DB650
    c.edi = 0u;  // 005DB719 xor edi, edi
loc_005DB71B:
    Push(c, 0x7F5A88u);  // 005DB71B push 0x7F5A88
    c.ecx = c.esp + 0x18u;  // 005DB720 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005DB729);  // 005DB724 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005DB729 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005DB72E mov eax, [eax+0x848]
    Push(c, c.edi);  // 005DB734 push edi
    Push(c, 0x9BCFE79Fu);  // 005DB735 push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005DB73A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005DB73E push ecx
    Push(c, c.eax);  // 005DB73F push eax
    W8(c.esp + 0x54u, uint8_t(0xDu));  // 005DB740 mov byte ptr [esp+0x54], 0x0D
    CallAt(c, R32(0x92220Cu), 0x005DB74B);  // 005DB745 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005DB74B add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005DB74E lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 005DB752 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x005DB75B);  // 005DB756 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005DB75B mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005DB761 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005DB766 push eax
    Push(c, c.ecx);  // 005DB767 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 005DB768 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 005DB76E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DB770 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005DB774 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005DB77B);  // 005DB776 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005DB77B add esp, 0x08
    Push(c, 0x80A708u);  // 005DB77E push 0x80A708
    c.ecx = c.esp + 0x18u;  // 005DB783 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005DB78C);  // 005DB787 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005DB78C mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005DB792 mov eax, [edx+0x864]
    Push(c, c.edi);  // 005DB798 push edi
    Push(c, 0x9BCFE79Fu);  // 005DB799 push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005DB79E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005DB7A2 push ecx
    Push(c, c.eax);  // 005DB7A3 push eax
    W8(c.esp + 0x54u, uint8_t(0xEu));  // 005DB7A4 mov byte ptr [esp+0x54], 0x0E
    CallAt(c, R32(0x92220Cu), 0x005DB7AF);  // 005DB7A9 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005DB7AF add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005DB7B2 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 005DB7B6 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x005DB7BF);  // 005DB7BA call 0x0011D640
    CallAt(c, 0x005CF040, 0x005DB7C4);  // 005DB7BF call 0x005CF040
    c.eax = R32(c.esp + 0x18u);  // 005DB7C4 mov eax, [esp+0x18]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 005DB7CA mov byte ptr [esp+0x44], 0x04
    if (ua != ub) {  // 005DB7CF jz 0x005DB7DA
        Push(c, c.eax);  // 005DB7D1 push eax
        CallAt(c, 0x002F5E10, 0x005DB7D7);  // 005DB7D2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005DB7D7 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 005DB7DA mov eax, [esp+0x30]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 005DB7E0 mov byte ptr [esp+0x44], 0x01
    if (ua != ub) {  // 005DB7E5 jz 0x005DB7F0
        Push(c, c.eax);  // 005DB7E7 push eax
        CallAt(c, 0x002F5E10, 0x005DB7ED);  // 005DB7E8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005DB7ED add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 005DB7F0 mov eax, [esp+0x24]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 005DB7F6 mov dword ptr [esp+0x44], 0xFFFFFFFF
    if (ua != ub) {  // 005DB7FE jz 0x005DB809
        Push(c, c.eax);  // 005DB800 push eax
        CallAt(c, 0x002F5E10, 0x005DB806);  // 005DB801 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005DB806 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 005DB809 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 005DB80D pop edi
    c.esi = Pop(c);  // 005DB80E pop esi
    c.ebp = Pop(c);  // 005DB80F pop ebp
    W32(c.fs_base, c.ecx);  // 005DB810 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005DB817 pop ebx
    c.esp = c.esp + 0x38u;  // 005DB818 add esp, 0x38
    return Ret(c);  // 005DB81B ret
}

// BroLvl_gela_Event8TankWayBack_WaitTill_5E5D90 (005E5D90): the texts e08_tank_mg_target3, gela_dyn_vehicles2, m1340, event8_tank_wayback_tank1, v_m13, targetname, event8_tank_way_back1, no_turret, event8_tank_wayback_tank2, event8_tank_way_back2, event8_tank_wayback_tank3, event8_tank_way_back3, event8_ital2_targets1; calls ScriptString_FromText, ScriptString_Release, BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800, Scr_StartThread_ent_str_PROLOGUE, Scr_GetArgStrings, PtrVector_Assign_PROLOGUE_45C270, BroLvl_gela_AddToKeyArray, Scr_WaitTill, Scr_Free; the script interface's 0x9221C4, 0x9222FC, 0x9221D0, 0x922928, 0x92216C, 0x922B94, 0x92287C, 0x922880, 0x922540; an SEH frame
void BroLvl_gela_Event8TankWayBack_WaitTill_5E5D90(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005E5D90 push 0xFFFFFFFF
    Push(c, 0x351946u);  // 005E5D92 push 0x351946
    c.eax = R32(c.fs_base);  // 005E5D97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E5D9D push eax
    W32(c.fs_base, c.esp);  // 005E5D9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 005E5DA5 sub esp, 0x40
    Push(c, c.ebx);  // 005E5DA8 push ebx
    Push(c, c.ebp);  // 005E5DA9 push ebp
    Push(c, c.esi);  // 005E5DAA push esi
    Push(c, c.edi);  // 005E5DAB push edi
    Push(c, 0x80CB44u);  // 005E5DAC push 0x80CB44
    c.ecx = c.esp + 0x14u;  // 005E5DB1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E5DBA);  // 005E5DB5 call 0x0011EB50
    Push(c, 0x0u);  // 005E5DBA push 0x00
    Push(c, 0x0u);  // 005E5DBC push 0x00
    Push(c, 0x0u);  // 005E5DBE push 0x00
    c.eax = c.esp + 0x1Cu;  // 005E5DC0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005E5DC4 push 0xD786B4C
    Push(c, c.eax);  // 005E5DC9 push eax
    W32(c.esp + 0x6Cu, 0x0u);  // 005E5DCA mov dword ptr [esp+0x6C], 0x00
    CallAt(c, R32(0x9221C4u), 0x005E5DD8);  // 005E5DD2 call [0x009221C4]
    c.esi = c.eax;  // 005E5DD8 mov esi, eax
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005E5DDA or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005E5DDD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005E5DE0 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.esi);  // 005E5DE4 mov [esp+0x1C], esi
    W32(c.esp + 0x58u, c.ebx);  // 005E5DE8 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x005E5DF1);  // 005E5DEC call 0x0011D640
    Push(c, c.ecx);  // 005E5DF1 push ecx
    c.ecx = c.esp;  // 005E5DF2 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E5DF4 mov [esp+0x1C], esp
    Push(c, 0x808F34u);  // 005E5DF8 push 0x808F34
    CallAt(c, 0x0011EB50, 0x005E5E02);  // 005E5DFD call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005E5E07);  // 005E5E02 call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005E5E07 add esp, 0x04
    Push(c, 0x7FECD8u);  // 005E5E0A push 0x7FECD8
    c.ecx = c.esp + 0x1Cu;  // 005E5E0F lea ecx, [esp+0x1C]
    c.ebp = c.eax;  // 005E5E13 mov ebp, eax
    CallAt(c, 0x0011EB50, 0x005E5E1A);  // 005E5E15 call 0x0011EB50
    Push(c, 0x80CB28u);  // 005E5E1A push 0x80CB28
    c.ecx = c.esp + 0x18u;  // 005E5E1F lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, 0x1u);  // 005E5E23 mov dword ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011EB50, 0x005E5E30);  // 005E5E2B call 0x0011EB50
    Push(c, 0x7FECC0u);  // 005E5E30 push 0x7FECC0
    c.ecx = c.esp + 0x14u;  // 005E5E35 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 005E5E39 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011EB50, 0x005E5E43);  // 005E5E3E call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005E5E43 xorps xmm0, xmm0
    Push(c, c.ebp);  // 005E5E46 push ebp
    c.ecx = c.esp + 0x3Cu;  // 005E5E47 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005E5E4B push ecx
    c.edx = c.esp + 0x4Cu;  // 005E5E4C lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005E5E50 push edx
    c.eax = c.esp + 0x24u;  // 005E5E51 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005E5E55 push eax
    c.ecx = c.esp + 0x24u;  // 005E5E56 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005E5E5A push ecx
    c.edx = c.esp + 0x24u;  // 005E5E5B lea edx, [esp+0x24]
    Push(c, c.edx);  // 005E5E5F push edx
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 005E5E60 mov byte ptr [esp+0x70], 0x03
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005E5E65 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005E5E6B movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005E5E71 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005E5E77 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005E5E7D movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005E5E83 movss [esp+0x64], xmm0
    CallAt(c, R32(0x9222FCu), 0x005E5E8F);  // 005E5E89 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 005E5E8F add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005E5E92 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005E5E96 mov edi, eax
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 005E5E98 mov byte ptr [esp+0x58], 0x02
    CallAt(c, 0x0011D640, 0x005E5EA2);  // 005E5E9D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005E5EA2 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 005E5EA6 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x005E5EB0);  // 005E5EAB call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005E5EB0 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.ebx);  // 005E5EB4 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x005E5EBD);  // 005E5EB8 call 0x0011D640
    Push(c, 0x82DDA8u);  // 005E5EBD push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005E5EC2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E5ECB);  // 005E5EC6 call 0x0011EB50
    W32(c.esp + 0x58u, 0x4u);  // 005E5ECB mov dword ptr [esp+0x58], 0x04
    Push(c, 0x80CB10u);  // 005E5ED3 push 0x80CB10
    c.ecx = c.esp + 0x1Cu;  // 005E5ED8 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005E5EE1);  // 005E5EDC call 0x0011EB50
    Push(c, 0x0u);  // 005E5EE1 push 0x00
    Push(c, 0x0u);  // 005E5EE3 push 0x00
    c.eax = c.esp + 0x1Cu;  // 005E5EE5 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005E5EE9 push eax
    c.ecx = c.esp + 0x24u;  // 005E5EEA lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005E5EEE push ecx
    W8(c.esp + 0x68u, uint8_t(0x5u));  // 005E5EEF mov byte ptr [esp+0x68], 0x05
    CallAt(c, R32(0x9221D0u), 0x005E5EFA);  // 005E5EF4 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005E5EFA add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005E5EFD lea ecx, [esp+0x18]
    W32(c.esp + 0x20u, c.eax);  // 005E5F01 mov [esp+0x20], eax
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 005E5F05 mov byte ptr [esp+0x58], 0x04
    CallAt(c, 0x0011D640, 0x005E5F0F);  // 005E5F0A call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005E5F0F lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.ebx);  // 005E5F13 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x005E5F1C);  // 005E5F17 call 0x0011D640
    Push(c, 0x7F7820u);  // 005E5F1C push 0x7F7820
    c.ecx = c.esp + 0x1Cu;  // 005E5F21 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005E5F2A);  // 005E5F25 call 0x0011EB50
    Push(c, c.eax);  // 005E5F2A push eax
    Push(c, c.ecx);  // 005E5F2B push ecx
    c.eax = c.esp;  // 005E5F2C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E5F2E mov [esp+0x1C], esp
    Push(c, 0x168350u);  // 005E5F32 push 0x168350
    Push(c, 0x0u);  // 005E5F37 push 0x00
    Push(c, 0x0u);  // 005E5F39 push 0x00
    Push(c, 0x0u);  // 005E5F3B push 0x00
    Push(c, 0x0u);  // 005E5F3D push 0x00
    W32(c.esp + 0x74u, 0x6u);  // 005E5F3F mov dword ptr [esp+0x74], 0x06
    W32(c.eax, c.edi);  // 005E5F47 mov [eax], edi
    CallAt(c, 0x0045A7C0, 0x005E5F4E);  // 005E5F49 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005E5F4E add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 005E5F51 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.ebx);  // 005E5F55 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x005E5F5E);  // 005E5F59 call 0x0011D640
    Push(c, 0x10u);  // 005E5F5E push 0x10
    CallAt(c, R32(0x922928u), 0x005E5F66);  // 005E5F60 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E5F66 add esp, 0x04
    if (c.eax != 0) {  // 005E5F6B jz 0x005E5F82
        W32(c.eax, 0x7F4A28u);  // 005E5F6D mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5D1BE0u);  // 005E5F73 mov dword ptr [eax+0x04], 0x5D1BE0
        W32(c.eax + 0x8u, c.edi);  // 005E5F7A mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005E5F7D mov [eax+0x0C], esi
        goto loc_005E5F84;  // 005E5F80 jmp 0x005E5F84
    }
    c.eax = 0u;  // 005E5F82 xor eax, eax
loc_005E5F84:
    Push(c, 0x0u);  // 005E5F84 push 0x00
    Push(c, c.eax);  // 005E5F86 push eax
    Push(c, c.edi);  // 005E5F87 push edi
    Push(c, 0x0u);  // 005E5F88 push 0x00
    Push(c, 0x0u);  // 005E5F8A push 0x00
    Push(c, 0x0u);  // 005E5F8C push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E5F94);  // 005E5F8E call [0x0092216C]
    Push(c, 0xBB8u);  // 005E5F94 push 0xBB8
    Push(c, c.edi);  // 005E5F99 push edi
    CallAt(c, R32(0x922B94u), 0x005E5FA0);  // 005E5F9A call [0x00922B94]
    c.edx = c.esp + 0x40u;  // 005E5FA0 lea edx, [esp+0x40]
    Push(c, c.edx);  // 005E5FA4 push edx
    Push(c, c.edi);  // 005E5FA5 push edi
    CallAt(c, R32(0x92287Cu), 0x005E5FAC);  // 005E5FA6 call [0x0092287C]
    Push(c, c.edi);  // 005E5FAC push edi
    CallAt(c, R32(0x922880u), 0x005E5FB3);  // 005E5FAD call [0x00922880]
    c.esp = c.esp + 0x2Cu;  // 005E5FB3 add esp, 0x2C
    Push(c, 0x7FECD8u);  // 005E5FB6 push 0x7FECD8
    c.ecx = c.esp + 0x14u;  // 005E5FBB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E5FC4);  // 005E5FBF call 0x0011EB50
    Push(c, 0x80CAF4u);  // 005E5FC4 push 0x80CAF4
    c.ecx = c.esp + 0x18u;  // 005E5FC9 lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, 0x7u);  // 005E5FCD mov dword ptr [esp+0x5C], 0x07
    CallAt(c, 0x0011EB50, 0x005E5FDA);  // 005E5FD5 call 0x0011EB50
    Push(c, 0x7FECC0u);  // 005E5FDA push 0x7FECC0
    c.ecx = c.esp + 0x1Cu;  // 005E5FDF lea ecx, [esp+0x1C]
    W8(c.esp + 0x5Cu, uint8_t(0x8u));  // 005E5FE3 mov byte ptr [esp+0x5C], 0x08
    CallAt(c, 0x0011EB50, 0x005E5FED);  // 005E5FE8 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005E5FED xorps xmm0, xmm0
    Push(c, c.ebp);  // 005E5FF0 push ebp
    c.eax = c.esp + 0x48u;  // 005E5FF1 lea eax, [esp+0x48]
    Push(c, c.eax);  // 005E5FF5 push eax
    c.ecx = c.esp + 0x40u;  // 005E5FF6 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005E5FFA push ecx
    c.edx = c.esp + 0x1Cu;  // 005E5FFB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005E5FFF push edx
    c.eax = c.esp + 0x24u;  // 005E6000 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005E6004 push eax
    c.ecx = c.esp + 0x2Cu;  // 005E6005 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005E6009 push ecx
    W8(c.esp + 0x70u, uint8_t(0x9u));  // 005E600A mov byte ptr [esp+0x70], 0x09
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005E600F movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005E6015 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005E601B movss [esp+0x64], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005E6021 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005E6027 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005E602D movss [esp+0x58], xmm0
    CallAt(c, R32(0x9222FCu), 0x005E6039);  // 005E6033 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 005E6039 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 005E603C lea ecx, [esp+0x18]
    c.esi = c.eax;  // 005E6040 mov esi, eax
    W8(c.esp + 0x58u, uint8_t(0x8u));  // 005E6042 mov byte ptr [esp+0x58], 0x08
    CallAt(c, 0x0011D640, 0x005E604C);  // 005E6047 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005E604C lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 005E6050 mov byte ptr [esp+0x58], 0x07
    CallAt(c, 0x0011D640, 0x005E605A);  // 005E6055 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005E605A lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.ebx);  // 005E605E mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x005E6067);  // 005E6062 call 0x0011D640
    Push(c, 0x7F7820u);  // 005E6067 push 0x7F7820
    c.ecx = c.esp + 0x1Cu;  // 005E606C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005E6075);  // 005E6070 call 0x0011EB50
    Push(c, c.eax);  // 005E6075 push eax
    Push(c, c.ecx);  // 005E6076 push ecx
    c.eax = c.esp;  // 005E6077 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E6079 mov [esp+0x1C], esp
    Push(c, 0x168350u);  // 005E607D push 0x168350
    Push(c, 0x0u);  // 005E6082 push 0x00
    Push(c, 0x0u);  // 005E6084 push 0x00
    Push(c, 0x0u);  // 005E6086 push 0x00
    Push(c, 0x0u);  // 005E6088 push 0x00
    W32(c.esp + 0x74u, 0xAu);  // 005E608A mov dword ptr [esp+0x74], 0x0A
    W32(c.eax, c.esi);  // 005E6092 mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x005E6099);  // 005E6094 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005E6099 add esp, 0x1C
    W32(c.esp + 0x58u, c.ebx);  // 005E609C mov [esp+0x58], ebx
    c.ecx = c.esp + 0x18u;  // 005E60A0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x005E60A9);  // 005E60A4 call 0x0011D640
    Push(c, 0xBB8u);  // 005E60A9 push 0xBB8
    Push(c, c.esi);  // 005E60AE push esi
    CallAt(c, R32(0x922B94u), 0x005E60B5);  // 005E60AF call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 005E60B5 add esp, 0x08
    Push(c, 0x82DDA8u);  // 005E60B8 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005E60BD lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E60C6);  // 005E60C1 call 0x0011EB50
    Push(c, 0x80CADCu);  // 005E60C6 push 0x80CADC
    c.ecx = c.esp + 0x1Cu;  // 005E60CB lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, 0xBu);  // 005E60CF mov dword ptr [esp+0x5C], 0x0B
    CallAt(c, 0x0011EB50, 0x005E60DC);  // 005E60D7 call 0x0011EB50
    Push(c, 0x0u);  // 005E60DC push 0x00
    Push(c, 0x0u);  // 005E60DE push 0x00
    c.edx = c.esp + 0x1Cu;  // 005E60E0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005E60E4 push edx
    c.eax = c.esp + 0x24u;  // 005E60E5 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005E60E9 push eax
    W8(c.esp + 0x68u, uint8_t(0xCu));  // 005E60EA mov byte ptr [esp+0x68], 0x0C
    CallAt(c, R32(0x9221D0u), 0x005E60F5);  // 005E60EF call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005E60F5 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005E60F8 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.eax);  // 005E60FC mov [esp+0x24], eax
    W8(c.esp + 0x58u, uint8_t(0xBu));  // 005E6100 mov byte ptr [esp+0x58], 0x0B
    CallAt(c, 0x0011D640, 0x005E610A);  // 005E6105 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005E610A lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.ebx);  // 005E610E mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x005E6117);  // 005E6112 call 0x0011D640
    Push(c, 0x10u);  // 005E6117 push 0x10
    CallAt(c, R32(0x922928u), 0x005E611F);  // 005E6119 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E611F add esp, 0x04
    if (c.eax != 0) {  // 005E6124 jz 0x005E613F
        c.ecx = R32(c.esp + 0x1Cu);  // 005E6126 mov ecx, [esp+0x1C]
        W32(c.eax, 0x7F4A28u);  // 005E612A mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5D1BE0u);  // 005E6130 mov dword ptr [eax+0x04], 0x5D1BE0
        W32(c.eax + 0x8u, c.esi);  // 005E6137 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005E613A mov [eax+0x0C], ecx
        goto loc_005E6141;  // 005E613D jmp 0x005E6141
    }
    c.eax = 0u;  // 005E613F xor eax, eax
loc_005E6141:
    Push(c, 0x0u);  // 005E6141 push 0x00
    Push(c, c.eax);  // 005E6143 push eax
    Push(c, c.esi);  // 005E6144 push esi
    Push(c, 0x0u);  // 005E6145 push 0x00
    Push(c, 0x0u);  // 005E6147 push 0x00
    Push(c, 0x0u);  // 005E6149 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E6151);  // 005E614B call [0x0092216C]
    c.edx = c.esp + 0x3Cu;  // 005E6151 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 005E6155 push edx
    Push(c, c.esi);  // 005E6156 push esi
    CallAt(c, R32(0x92287Cu), 0x005E615D);  // 005E6157 call [0x0092287C]
    Push(c, c.esi);  // 005E615D push esi
    CallAt(c, R32(0x922880u), 0x005E6164);  // 005E615E call [0x00922880]
    c.esp = c.esp + 0x24u;  // 005E6164 add esp, 0x24
    Push(c, 0x7FECD8u);  // 005E6167 push 0x7FECD8
    c.ecx = c.esp + 0x14u;  // 005E616C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E6175);  // 005E6170 call 0x0011EB50
    Push(c, 0x80CAC0u);  // 005E6175 push 0x80CAC0
    c.ecx = c.esp + 0x18u;  // 005E617A lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, 0xDu);  // 005E617E mov dword ptr [esp+0x5C], 0x0D
    CallAt(c, 0x0011EB50, 0x005E618B);  // 005E6186 call 0x0011EB50
    Push(c, 0x7FECC0u);  // 005E618B push 0x7FECC0
    c.ecx = c.esp + 0x1Cu;  // 005E6190 lea ecx, [esp+0x1C]
    W8(c.esp + 0x5Cu, uint8_t(0xEu));  // 005E6194 mov byte ptr [esp+0x5C], 0x0E
    CallAt(c, 0x0011EB50, 0x005E619E);  // 005E6199 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005E619E xorps xmm0, xmm0
    Push(c, c.ebp);  // 005E61A1 push ebp
    c.eax = c.esp + 0x48u;  // 005E61A2 lea eax, [esp+0x48]
    Push(c, c.eax);  // 005E61A6 push eax
    c.ecx = c.esp + 0x40u;  // 005E61A7 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005E61AB push ecx
    c.edx = c.esp + 0x1Cu;  // 005E61AC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005E61B0 push edx
    c.eax = c.esp + 0x24u;  // 005E61B1 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005E61B5 push eax
    c.ecx = c.esp + 0x2Cu;  // 005E61B6 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005E61BA push ecx
    W8(c.esp + 0x70u, uint8_t(0xFu));  // 005E61BB mov byte ptr [esp+0x70], 0x0F
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005E61C0 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005E61C6 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005E61CC movss [esp+0x64], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005E61D2 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005E61D8 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005E61DE movss [esp+0x58], xmm0
    CallAt(c, R32(0x9222FCu), 0x005E61EA);  // 005E61E4 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 005E61EA add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 005E61ED lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 005E61F1 mov ebp, eax
    W8(c.esp + 0x58u, uint8_t(0xEu));  // 005E61F3 mov byte ptr [esp+0x58], 0x0E
    CallAt(c, 0x0011D640, 0x005E61FD);  // 005E61F8 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005E61FD lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0xDu));  // 005E6201 mov byte ptr [esp+0x58], 0x0D
    CallAt(c, 0x0011D640, 0x005E620B);  // 005E6206 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005E620B lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.ebx);  // 005E620F mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x005E6218);  // 005E6213 call 0x0011D640
    Push(c, 0x7F7820u);  // 005E6218 push 0x7F7820
    c.ecx = c.esp + 0x1Cu;  // 005E621D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005E6226);  // 005E6221 call 0x0011EB50
    Push(c, c.eax);  // 005E6226 push eax
    Push(c, c.ecx);  // 005E6227 push ecx
    c.eax = c.esp;  // 005E6228 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E622A mov [esp+0x1C], esp
    Push(c, 0x168350u);  // 005E622E push 0x168350
    Push(c, 0x0u);  // 005E6233 push 0x00
    Push(c, 0x0u);  // 005E6235 push 0x00
    Push(c, 0x0u);  // 005E6237 push 0x00
    Push(c, 0x0u);  // 005E6239 push 0x00
    W32(c.esp + 0x74u, 0x10u);  // 005E623B mov dword ptr [esp+0x74], 0x10
    W32(c.eax, c.ebp);  // 005E6243 mov [eax], ebp
    CallAt(c, 0x0045A7C0, 0x005E624A);  // 005E6245 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005E624A add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 005E624D lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.ebx);  // 005E6251 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x005E625A);  // 005E6255 call 0x0011D640
    Push(c, 0xBB8u);  // 005E625A push 0xBB8
    Push(c, c.ebp);  // 005E625F push ebp
    CallAt(c, R32(0x922B94u), 0x005E6266);  // 005E6260 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 005E6266 add esp, 0x08
    Push(c, 0x82DDA8u);  // 005E6269 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005E626E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E6277);  // 005E6272 call 0x0011EB50
    Push(c, 0x80CAA8u);  // 005E6277 push 0x80CAA8
    c.ecx = c.esp + 0x1Cu;  // 005E627C lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, 0x11u);  // 005E6280 mov dword ptr [esp+0x5C], 0x11
    CallAt(c, 0x0011EB50, 0x005E628D);  // 005E6288 call 0x0011EB50
    Push(c, 0x0u);  // 005E628D push 0x00
    Push(c, 0x0u);  // 005E628F push 0x00
    c.edx = c.esp + 0x1Cu;  // 005E6291 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005E6295 push edx
    c.eax = c.esp + 0x24u;  // 005E6296 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005E629A push eax
    W8(c.esp + 0x68u, uint8_t(0x12u));  // 005E629B mov byte ptr [esp+0x68], 0x12
    CallAt(c, R32(0x9221D0u), 0x005E62A6);  // 005E62A0 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005E62A6 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005E62A9 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.eax);  // 005E62AD mov [esp+0x28], eax
    W8(c.esp + 0x58u, uint8_t(0x11u));  // 005E62B1 mov byte ptr [esp+0x58], 0x11
    CallAt(c, 0x0011D640, 0x005E62BB);  // 005E62B6 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005E62BB lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.ebx);  // 005E62BF mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x005E62C8);  // 005E62C3 call 0x0011D640
    Push(c, 0x10u);  // 005E62C8 push 0x10
    CallAt(c, R32(0x922928u), 0x005E62D0);  // 005E62CA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E62D0 add esp, 0x04
    if (c.eax != 0) {  // 005E62D5 jz 0x005E62F0
        c.ecx = R32(c.esp + 0x1Cu);  // 005E62D7 mov ecx, [esp+0x1C]
        W32(c.eax, 0x7F4A28u);  // 005E62DB mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5D1BE0u);  // 005E62E1 mov dword ptr [eax+0x04], 0x5D1BE0
        W32(c.eax + 0x8u, c.ebp);  // 005E62E8 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ecx);  // 005E62EB mov [eax+0x0C], ecx
        goto loc_005E62F2;  // 005E62EE jmp 0x005E62F2
    }
    c.eax = 0u;  // 005E62F0 xor eax, eax
loc_005E62F2:
    Push(c, 0x0u);  // 005E62F2 push 0x00
    Push(c, c.eax);  // 005E62F4 push eax
    Push(c, c.ebp);  // 005E62F5 push ebp
    Push(c, 0x0u);  // 005E62F6 push 0x00
    Push(c, 0x0u);  // 005E62F8 push 0x00
    Push(c, 0x0u);  // 005E62FA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E6302);  // 005E62FC call [0x0092216C]
    c.edx = c.esp + 0x40u;  // 005E6302 lea edx, [esp+0x40]
    Push(c, c.edx);  // 005E6306 push edx
    Push(c, c.ebp);  // 005E6307 push ebp
    CallAt(c, R32(0x92287Cu), 0x005E630E);  // 005E6308 call [0x0092287C]
    Push(c, c.ebp);  // 005E630E push ebp
    CallAt(c, R32(0x922880u), 0x005E6315);  // 005E630F call [0x00922880]
    c.eax = 0u;  // 005E6315 xor eax, eax
    c.esp = c.esp + 0x24u;  // 005E6317 add esp, 0x24
    W32(c.esp + 0x2Cu, c.eax);  // 005E631A mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.eax);  // 005E631E mov [esp+0x30], eax
    W32(c.esp + 0x34u, c.eax);  // 005E6322 mov [esp+0x34], eax
    Push(c, 0x80C9A4u);  // 005E6326 push 0x80C9A4
    c.ecx = c.esp + 0x20u;  // 005E632B lea ecx, [esp+0x20]
    W32(c.esp + 0x5Cu, 0x13u);  // 005E632F mov dword ptr [esp+0x5C], 0x13
    CallAt(c, 0x0011EB50, 0x005E633C);  // 005E6337 call 0x0011EB50
    Push(c, 0x0u);  // 005E633C push 0x00
    c.ecx = c.esp + 0x30u;  // 005E633E lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005E6342 push ecx
    c.eax = 0xD786B4Cu;  // 005E6343 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005E6348 push eax
    c.edx = c.esp + 0x28u;  // 005E6349 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005E634D push edx
    W8(c.esp + 0x68u, uint8_t(0x14u));  // 005E634E mov byte ptr [esp+0x68], 0x14
    CallAt(c, 0x0011F5D0, 0x005E6358);  // 005E6353 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005E6358 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 005E635B lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0x13u));  // 005E635F mov byte ptr [esp+0x58], 0x13
    CallAt(c, 0x0011D640, 0x005E6369);  // 005E6364 call 0x0011D640
    c.esp = c.esp - 0xCu;  // 005E6369 sub esp, 0x0C
    c.ecx = c.esp;  // 005E636C mov ecx, esp
    c.eax = 0u;  // 005E636E xor eax, eax
    W32(c.ecx, c.eax);  // 005E6370 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 005E6372 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 005E6375 mov [ecx+0x08], eax
    c.eax = c.esp + 0x38u;  // 005E6378 lea eax, [esp+0x38]
    W32(c.esp + 0x28u, c.esp);  // 005E637C mov [esp+0x28], esp
    Push(c, c.eax);  // 005E6380 push eax
    CallAt(c, 0x0045C270, 0x005E6386);  // 005E6381 call 0x0045C270
    Push(c, c.ecx);  // 005E6386 push ecx
    c.eax = c.esp;  // 005E6387 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005E6389 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 005E638D mov [eax], edi
    CallAt(c, 0x005E1DD0, 0x005E6394);  // 005E638F call 0x005E1DD0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 005E6394 movss xmm0, dword ptr [0x007BD0C8]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005E639C movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 005E63A2 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x14u);  // 005E63AA push 0x14
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005E63AC movss [esp+0x30], xmm0
    CallAt(c, R32(0x922928u), 0x005E63B8);  // 005E63B2 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 005E63B8 add esp, 0x14
    if (c.eax != 0) {  // 005E63BD jz 0x005E63DF
        c.ecx = R32(c.esp + 0x1Cu);  // 005E63BF mov ecx, [esp+0x1C]
        c.edx = R32(c.esp + 0x18u);  // 005E63C3 mov edx, [esp+0x18]
        W32(c.eax, 0x7F4A64u);  // 005E63C7 mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x5DD460u);  // 005E63CD mov dword ptr [eax+0x04], 0x5DD460
        W32(c.eax + 0x8u, c.edi);  // 005E63D4 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 005E63D7 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005E63DA mov [eax+0x10], edx
        goto loc_005E63E1;  // 005E63DD jmp 0x005E63E1
    }
    c.eax = 0u;  // 005E63DF xor eax, eax
loc_005E63E1:
    Push(c, 0x0u);  // 005E63E1 push 0x00
    Push(c, c.eax);  // 005E63E3 push eax
    Push(c, c.edi);  // 005E63E4 push edi
    Push(c, 0x0u);  // 005E63E5 push 0x00
    Push(c, 0x0u);  // 005E63E7 push 0x00
    Push(c, 0x0u);  // 005E63E9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E63F1);  // 005E63EB call [0x0092216C]
    c.esp = c.esp + 0xCu;  // 005E63F1 add esp, 0x0C
    c.ecx = c.esp;  // 005E63F4 mov ecx, esp
    c.eax = 0u;  // 005E63F6 xor eax, eax
    W32(c.ecx, c.eax);  // 005E63F8 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 005E63FA mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 005E63FD mov [ecx+0x08], eax
    c.eax = c.esp + 0x38u;  // 005E6400 lea eax, [esp+0x38]
    W32(c.esp + 0x28u, c.esp);  // 005E6404 mov [esp+0x28], esp
    Push(c, c.eax);  // 005E6408 push eax
    CallAt(c, 0x0045C270, 0x005E640E);  // 005E6409 call 0x0045C270
    Push(c, c.ecx);  // 005E640E push ecx
    c.eax = c.esp;  // 005E640F mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005E6411 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 005E6415 mov [eax], esi
    CallAt(c, 0x005E1DD0, 0x005E641C);  // 005E6417 call 0x005E1DD0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 005E641C movss xmm0, dword ptr [0x007BD0C8]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005E6424 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 005E642A movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x14u);  // 005E6432 push 0x14
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005E6434 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922928u), 0x005E6440);  // 005E643A call [0x00922928]
    c.esp = c.esp + 0x14u;  // 005E6440 add esp, 0x14
    if (c.eax != 0) {  // 005E6445 jz 0x005E6467
        c.ecx = R32(c.esp + 0x1Cu);  // 005E6447 mov ecx, [esp+0x1C]
        c.edx = R32(c.esp + 0x18u);  // 005E644B mov edx, [esp+0x18]
        W32(c.eax, 0x7F4A64u);  // 005E644F mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x5DD460u);  // 005E6455 mov dword ptr [eax+0x04], 0x5DD460
        W32(c.eax + 0x8u, c.esi);  // 005E645C mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005E645F mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005E6462 mov [eax+0x10], edx
        goto loc_005E6469;  // 005E6465 jmp 0x005E6469
    }
    c.eax = 0u;  // 005E6467 xor eax, eax
loc_005E6469:
    Push(c, 0x0u);  // 005E6469 push 0x00
    Push(c, c.eax);  // 005E646B push eax
    Push(c, c.esi);  // 005E646C push esi
    Push(c, 0x0u);  // 005E646D push 0x00
    Push(c, 0x0u);  // 005E646F push 0x00
    Push(c, 0x0u);  // 005E6471 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E6479);  // 005E6473 call [0x0092216C]
    c.esp = c.esp + 0xCu;  // 005E6479 add esp, 0x0C
    c.ecx = c.esp;  // 005E647C mov ecx, esp
    c.eax = 0u;  // 005E647E xor eax, eax
    W32(c.ecx, c.eax);  // 005E6480 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 005E6482 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 005E6485 mov [ecx+0x08], eax
    c.eax = c.esp + 0x38u;  // 005E6488 lea eax, [esp+0x38]
    W32(c.esp + 0x28u, c.esp);  // 005E648C mov [esp+0x28], esp
    Push(c, c.eax);  // 005E6490 push eax
    CallAt(c, 0x0045C270, 0x005E6496);  // 005E6491 call 0x0045C270
    Push(c, c.ecx);  // 005E6496 push ecx
    c.eax = c.esp;  // 005E6497 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005E6499 mov [esp+0x2C], esp
    W32(c.eax, c.ebp);  // 005E649D mov [eax], ebp
    CallAt(c, 0x005E1DD0, 0x005E64A4);  // 005E649F call 0x005E1DD0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 005E64A4 movss xmm0, dword ptr [0x007BD0C8]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005E64AC movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 005E64B2 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x14u);  // 005E64BA push 0x14
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005E64BC movss [esp+0x30], xmm0
    CallAt(c, R32(0x922928u), 0x005E64C8);  // 005E64C2 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 005E64C8 add esp, 0x14
    if (c.eax != 0) {  // 005E64CD jz 0x005E64EF
        c.ecx = R32(c.esp + 0x1Cu);  // 005E64CF mov ecx, [esp+0x1C]
        c.edx = R32(c.esp + 0x18u);  // 005E64D3 mov edx, [esp+0x18]
        W32(c.eax, 0x7F4A64u);  // 005E64D7 mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x5DD460u);  // 005E64DD mov dword ptr [eax+0x04], 0x5DD460
        W32(c.eax + 0x8u, c.ebp);  // 005E64E4 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ecx);  // 005E64E7 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005E64EA mov [eax+0x10], edx
        goto loc_005E64F1;  // 005E64ED jmp 0x005E64F1
    }
    c.eax = 0u;  // 005E64EF xor eax, eax
loc_005E64F1:
    Push(c, 0x0u);  // 005E64F1 push 0x00
    Push(c, c.eax);  // 005E64F3 push eax
    Push(c, c.ebp);  // 005E64F4 push ebp
    Push(c, 0x0u);  // 005E64F5 push 0x00
    Push(c, 0x0u);  // 005E64F7 push 0x00
    Push(c, 0x0u);  // 005E64F9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E6501);  // 005E64FB call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E6501 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E6506 add esp, 0x18
    if (c.eax != 0) {  // 005E650B jz 0x005E6512
        c.ecx = c.eax + 0x4u;  // 005E650D lea ecx, [eax+0x04]
        goto loc_005E6514;  // 005E6510 jmp 0x005E6514
    }
    c.ecx = 0u;  // 005E6512 xor ecx, ecx
loc_005E6514:
    c.eax = 0xDC2D68F1u;  // 005E6514 mov eax, 0xDC2D68F1
    Push(c, c.eax);  // 005E6519 push eax
    Push(c, c.ecx);  // 005E651A push ecx
    c.ecx = R32(c.ecx);  // 005E651B mov ecx, [ecx]
    c.eax = c.esp;  // 005E651D mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005E651F mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 005E6523 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005E652A);  // 005E6525 call 0x0011E570
    Push(c, c.edi);  // 005E652A push edi
    CallAt(c, R32(0x922540u), 0x005E6531);  // 005E652B call [0x00922540]
    Push(c, c.esi);  // 005E6531 push esi
    CallAt(c, R32(0x922540u), 0x005E6538);  // 005E6532 call [0x00922540]
    Push(c, c.ebp);  // 005E6538 push ebp
    CallAt(c, R32(0x922540u), 0x005E653F);  // 005E6539 call [0x00922540]
    c.eax = R32(c.esp + 0x40u);  // 005E653F mov eax, [esp+0x40]
    c.esp = c.esp + 0x14u;  // 005E6543 add esp, 0x14
    ua = c.eax;
    W32(c.esp + 0x58u, c.ebx);  // 005E6548 mov [esp+0x58], ebx
    if (ua != 0) {  // 005E654C jz 0x005E6557
        Push(c, c.eax);  // 005E654E push eax
        CallAt(c, 0x002F5E10, 0x005E6554);  // 005E654F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E6554 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x50u);  // 005E6557 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 005E655B pop edi
    c.esi = Pop(c);  // 005E655C pop esi
    c.ebp = Pop(c);  // 005E655D pop ebp
    W32(c.fs_base, c.ecx);  // 005E655E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E6565 pop ebx
    c.esp = c.esp + 0x4Cu;  // 005E6566 add esp, 0x4C
    return Ret(c);  // 005E6569 ret
}

// BroLvl_gela_Event9Balcony1_WaitNotifyLoop_5F9330 (005F9330): the texts event9_friendly_door1, event9_friendlies_balcony, event9_friendlies_1, targetname, event9_friendlies_1_spot1, ranger_balcony1, goal, GEN_ALC_RMCALL_05, event9_friendlies_2, event9_friendlies_2_spot1, ranger_balcony2, GEN_ALC_MENVILLE_06, event9_friendlies_3, event9_friendlies_4; calls ScriptString_FromText, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, ScrHandle_GetString2C28, ScriptString_Equals, ScriptString_Copy, ScrWait_NotifyName, Scr_WaitFrames, Scr_Wait, Scr_AddThreadImport, Scr_WaitTill, Scr_Free; the script interface's 0x9221C4, 0x9227A8, 0x922520, 0x922DF4, 0x9221CC, 0x922688, 0x922C44, 0x92220C, 0x922928, 0x92216C, 0x922220, 0x922540; a loop; an SEH frame
void BroLvl_gela_Event9Balcony1_WaitNotifyLoop_5F9330(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005F9330 push 0xFFFFFFFF
    Push(c, 0x3529B5u);  // 005F9332 push 0x3529B5
    c.eax = R32(c.fs_base);  // 005F9337 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F933D push eax
    W32(c.fs_base, c.esp);  // 005F933E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 005F9345 sub esp, 0x6C
    Push(c, c.ebx);  // 005F9348 push ebx
    Push(c, c.ebp);  // 005F9349 push ebp
    Push(c, c.esi);  // 005F934A push esi
    Push(c, c.edi);  // 005F934B push edi
    c.edi = 0u;  // 005F934C xor edi, edi
    Push(c, 0x80D6E8u);  // 005F934E push 0x80D6E8
    c.ecx = c.esp + 0x1Cu;  // 005F9353 lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.edi);  // 005F9357 mov [esp+0x18], edi
    CallAt(c, 0x0011EB50, 0x005F9360);  // 005F935B call 0x0011EB50
    Push(c, c.edi);  // 005F9360 push edi
    Push(c, c.edi);  // 005F9361 push edi
    Push(c, c.edi);  // 005F9362 push edi
    c.eax = c.esp + 0x24u;  // 005F9363 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005F9367 push 0xD786B4C
    Push(c, c.eax);  // 005F936C push eax
    W32(c.esp + 0x98u, c.edi);  // 005F936D mov [esp+0x98], edi
    CallAt(c, R32(0x9221C4u), 0x005F937A);  // 005F9374 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005F937A add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005F937D lea ecx, [esp+0x18]
    c.esi = c.eax;  // 005F9381 mov esi, eax
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 005F9383 mov dword ptr [esp+0x84], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F9393);  // 005F938E call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005F9393 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFC8u));  // 005F9396 movss xmm1, dword ptr [0x0083EFC8]
    Push(c, 0x3F000000u);  // 005F939E push 0x3F000000
    Push(c, 0x3E4CCCCDu);  // 005F93A3 push 0x3E4CCCCD
    Push(c, 0x3F4CCCCDu);  // 005F93A8 push 0x3F4CCCCD
    c.ecx = c.esp + 0x70u;  // 005F93AD lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 005F93B1 push ecx
    Push(c, c.esi);  // 005F93B2 push esi
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 005F93B3 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 005F93B9 movss [esp+0x7C], xmm1
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 005F93BF movss [esp+0x80], xmm0
    CallAt(c, R32(0x9227A8u), 0x005F93CE);  // 005F93C8 call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 005F93CE add esp, 0x14
    W32(c.esp + 0x70u, c.edi);  // 005F93D1 mov [esp+0x70], edi
    W32(c.esp + 0x74u, c.edi);  // 005F93D5 mov [esp+0x74], edi
    W32(c.esp + 0x78u, c.edi);  // 005F93D9 mov [esp+0x78], edi
    Push(c, 0x80D6CCu);  // 005F93DD push 0x80D6CC
    c.ecx = c.esp + 0x1Cu;  // 005F93E2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x88u, 0x1u);  // 005F93E6 mov dword ptr [esp+0x88], 0x01
    CallAt(c, 0x0011EB50, 0x005F93F6);  // 005F93F1 call 0x0011EB50
    Push(c, c.edi);  // 005F93F6 push edi
    c.edx = c.esp + 0x74u;  // 005F93F7 lea edx, [esp+0x74]
    Push(c, c.edx);  // 005F93FB push edx
    c.eax = 0x2D36ED4Eu;  // 005F93FC mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005F9401 push eax
    c.eax = c.esp + 0x24u;  // 005F9402 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005F9406 push eax
    W8(c.esp + 0x94u, uint8_t(0x2u));  // 005F9407 mov byte ptr [esp+0x94], 0x02
    CallAt(c, 0x0011F5D0, 0x005F9414);  // 005F940F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005F9414 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005F9417 lea ecx, [esp+0x18]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 005F941B mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x005F9428);  // 005F9423 call 0x0011D640
    W32(c.esp + 0x64u, c.edi);  // 005F9428 mov [esp+0x64], edi
    W32(c.esp + 0x68u, c.edi);  // 005F942C mov [esp+0x68], edi
    W32(c.esp + 0x6Cu, c.edi);  // 005F9430 mov [esp+0x6C], edi
    c.ecx = R32(c.esp + 0x78u);  // 005F9434 mov ecx, [esp+0x78]
    c.eax = 0u;  // 005F9438 xor eax, eax
    c.esi = 0u;  // 005F943A xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 005F943E setnle al
    W8(c.esp + 0x84u, uint8_t(0x3u));  // 005F9441 mov byte ptr [esp+0x84], 0x03
    if (c.eax == c.edi) goto loc_005F9D85;  // 005F944B jz 0x005F9D85
loc_005F9451:
    if (c.esi >= c.ecx) {  // 005F9453 jb 0x005F9466
        c.edx = c.esi + 0x4u;  // 005F9455 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005F9458 push edx
        c.eax = c.esi + 0x1u;  // 005F9459 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005F945C push eax
        c.ecx = c.esp + 0x78u;  // 005F945D lea ecx, [esp+0x78]
        CallAt(c, 0x00015A90, 0x005F9466);  // 005F9461 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x70u);  // 005F9466 mov ecx, [esp+0x70]
    c.eax = c.ecx + c.esi * 4;  // 005F946A lea eax, [ecx+esi*4]
    c.eax = R32(c.eax);  // 005F946D mov eax, [eax]
    Push(c, 0x0u);  // 005F946F push 0x00
    Push(c, c.eax);  // 005F9471 push eax
    CallAt(c, R32(0x922520u), 0x005F9478);  // 005F9472 call [0x00922520]
    c.ebx = R32(c.esp + 0x74u);  // 005F9478 mov ebx, [esp+0x74]
    c.esp = c.esp + 0x8u;  // 005F947C add esp, 0x08
    ua = c.esi; ub = c.ebx;
    c.ebp = c.eax;  // 005F9481 mov ebp, eax
    if (ua >= ub) {  // 005F9483 jb 0x005F949A
        c.eax = c.esi + 0x4u;  // 005F9485 lea eax, [esi+0x04]
        Push(c, c.eax);  // 005F9488 push eax
        c.ecx = c.esi + 0x1u;  // 005F9489 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005F948C push ecx
        c.ecx = c.esp + 0x6Cu;  // 005F948D lea ecx, [esp+0x6C]
        CallAt(c, 0x00015A90, 0x005F9496);  // 005F9491 call 0x00015A90
        c.ebx = R32(c.esp + 0x6Cu);  // 005F9496 mov ebx, [esp+0x6C]
    }
    ua = c.esi; ub = c.ebx;
    c.edx = R32(c.esp + 0x64u);  // 005F949C mov edx, [esp+0x64]
    c.edi = c.edx + c.esi * 4;  // 005F94A0 lea edi, [edx+esi*4]
    c.eax = c.edi;  // 005F94A3 mov eax, edi
    W32(c.eax, c.ebp);  // 005F94A5 mov [eax], ebp
    if (ua >= ub) {  // 005F94A7 jb 0x005F94C5
        c.eax = c.esi + 0x4u;  // 005F94A9 lea eax, [esi+0x04]
        Push(c, c.eax);  // 005F94AC push eax
        c.ecx = c.esi + 0x1u;  // 005F94AD lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005F94B0 push ecx
        c.ecx = c.esp + 0x6Cu;  // 005F94B1 lea ecx, [esp+0x6C]
        CallAt(c, 0x00015A90, 0x005F94BA);  // 005F94B5 call 0x00015A90
        c.edx = R32(c.esp + 0x64u);  // 005F94BA mov edx, [esp+0x64]
        c.ebx = R32(c.esp + 0x6Cu);  // 005F94BE mov ebx, [esp+0x6C]
        c.edi = c.edx + c.esi * 4;  // 005F94C2 lea edi, [edx+esi*4]
    }
    c.eax = c.edi;  // 005F94C5 mov eax, edi
    c.eax = R32(c.eax);  // 005F94C7 mov eax, [eax]
    Push(c, 0x40000000u);  // 005F94C9 push 0x40000000
    Push(c, c.eax);  // 005F94CE push eax
    CallAt(c, R32(0x922DF4u), 0x005F94D5);  // 005F94CF call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 005F94D5 add esp, 0x08
    if (c.esi >= c.ebx) {  // 005F94DA jb 0x005F94F8
        c.ecx = c.esi + 0x4u;  // 005F94DC lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 005F94DF push ecx
        c.edx = c.esi + 0x1u;  // 005F94E0 lea edx, [esi+0x01]
        Push(c, c.edx);  // 005F94E3 push edx
        c.ecx = c.esp + 0x6Cu;  // 005F94E4 lea ecx, [esp+0x6C]
        CallAt(c, 0x00015A90, 0x005F94ED);  // 005F94E8 call 0x00015A90
        c.eax = R32(c.esp + 0x64u);  // 005F94ED mov eax, [esp+0x64]
        c.ebx = R32(c.esp + 0x6Cu);  // 005F94F1 mov ebx, [esp+0x6C]
        c.edi = c.eax + c.esi * 4;  // 005F94F5 lea edi, [eax+esi*4]
    }
    c.edx = c.esp + 0x44u;  // 005F94F8 lea edx, [esp+0x44]
    c.ecx = c.edi;  // 005F94FC mov ecx, edi
    Push(c, c.edx);  // 005F94FE push edx
    CallAt(c, 0x0011A0D0, 0x005F9504);  // 005F94FF call 0x0011A0D0
    c.edx = R32(c.esp + 0x14u);  // 005F9504 mov edx, [esp+0x14]
    c.ecx = R32(c.eax);  // 005F9508 mov ecx, [eax]
    c.edx = c.edx | 0x1u;  // 005F950A or edx, 0x01
    ua = c.ecx;
    W8(c.esp + 0x84u, uint8_t(0x4u));  // 005F950F mov byte ptr [esp+0x84], 0x04
    W32(c.esp + 0x14u, c.edx);  // 005F9517 mov [esp+0x14], edx
    if (ua != 0) {  // 005F951B jz 0x005F9576
        if (c.esi >= c.ebx) {  // 005F951F jb 0x005F953D
            c.eax = c.esi + 0x4u;  // 005F9521 lea eax, [esi+0x04]
            Push(c, c.eax);  // 005F9524 push eax
            c.ecx = c.esi + 0x1u;  // 005F9525 lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 005F9528 push ecx
            c.ecx = c.esp + 0x6Cu;  // 005F9529 lea ecx, [esp+0x6C]
            CallAt(c, 0x00015A90, 0x005F9532);  // 005F952D call 0x00015A90
            c.edx = R32(c.esp + 0x64u);  // 005F9532 mov edx, [esp+0x64]
            c.ebx = R32(c.esp + 0x6Cu);  // 005F9536 mov ebx, [esp+0x6C]
            c.edi = c.edx + c.esi * 4;  // 005F953A lea edi, [edx+esi*4]
        }
        c.eax = c.esp + 0x40u;  // 005F953D lea eax, [esp+0x40]
        c.ecx = c.edi;  // 005F9541 mov ecx, edi
        Push(c, c.eax);  // 005F9543 push eax
        CallAt(c, 0x0011A0D0, 0x005F9549);  // 005F9544 call 0x0011A0D0
        c.edx = R32(c.esp + 0x14u);  // 005F9549 mov edx, [esp+0x14]
        c.edx = c.edx | 0x2u;  // 005F954D or edx, 0x02
        Push(c, 0x80D6B8u);  // 005F9550 push 0x80D6B8
        Push(c, c.eax);  // 005F9555 push eax
        W32(c.esp + 0x8Cu, 0x5u);  // 005F9556 mov dword ptr [esp+0x8C], 0x05
        W32(c.esp + 0x1Cu, c.edx);  // 005F9561 mov [esp+0x1C], edx
        CallAt(c, 0x0011D7C0, 0x005F956A);  // 005F9565 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 005F956A add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x13u, uint8_t(0x1u));  // 005F956F mov byte ptr [esp+0x13], 0x01
        if (ua != 0) goto loc_005F957B;  // 005F9574 jnz 0x005F957B
    }
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 005F9576 mov byte ptr [esp+0x13], 0x00
loc_005F957B:
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x2u;
    W32(c.esp + 0x84u, 0x4u);  // 005F9580 mov dword ptr [esp+0x84], 0x04
    if ((ua & ub) != 0) {  // 005F958B jz 0x005F95A1
        c.eax = R32(c.esp + 0x14u);  // 005F958D mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFDu;  // 005F9591 and eax, 0xFFFFFFFD
        c.ecx = c.esp + 0x40u;  // 005F9594 lea ecx, [esp+0x40]
        W32(c.esp + 0x14u, c.eax);  // 005F9598 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x005F95A1);  // 005F959C call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x1u;
    c.ebp = 0x3u;  // 005F95A6 mov ebp, 0x03
    W32(c.esp + 0x84u, c.ebp);  // 005F95AB mov [esp+0x84], ebp
    if ((ua & ub) != 0) {  // 005F95B2 jz 0x005F95C8
        c.eax = R32(c.esp + 0x14u);  // 005F95B4 mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFEu;  // 005F95B8 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x44u;  // 005F95BB lea ecx, [esp+0x44]
        W32(c.esp + 0x14u, c.eax);  // 005F95BF mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x005F95C8);  // 005F95C3 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 005F95C8 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_005F97C6;  // 005F95CE jz 0x005F97C6
    Push(c, 0x82DDA8u);  // 005F95D4 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 005F95D9 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F95E2);  // 005F95DD call 0x0011EB50
    Push(c, 0x80D69Cu);  // 005F95E2 push 0x80D69C
    c.ecx = c.esp + 0x1Cu;  // 005F95E7 lea ecx, [esp+0x1C]
    W8(c.esp + 0x88u, uint8_t(0x6u));  // 005F95EB mov byte ptr [esp+0x88], 0x06
    CallAt(c, 0x0011EB50, 0x005F95F8);  // 005F95F3 call 0x0011EB50
    Push(c, 0x0u);  // 005F95F8 push 0x00
    Push(c, 0x0u);  // 005F95FA push 0x00
    c.ecx = c.esp + 0x24u;  // 005F95FC lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005F9600 push ecx
    c.edx = c.esp + 0x24u;  // 005F9601 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005F9605 push edx
    W8(c.esp + 0x94u, uint8_t(0x7u));  // 005F9606 mov byte ptr [esp+0x94], 0x07
    CallAt(c, R32(0x9221CCu), 0x005F9614);  // 005F960E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005F9614 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 005F961A mov [esp+0x20], eax
    if (ua == ub) {  // 005F961E jnz 0x005F9628
        W32(c.esp + 0x20u, 0x0u);  // 005F9620 mov dword ptr [esp+0x20], 0x00
    }
    c.ecx = c.esp + 0x18u;  // 005F9628 lea ecx, [esp+0x18]
    W8(c.esp + 0x84u, uint8_t(0x6u));  // 005F962C mov byte ptr [esp+0x84], 0x06
    CallAt(c, 0x0011D640, 0x005F9639);  // 005F9634 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005F9639 lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x3u));  // 005F963D mov byte ptr [esp+0x84], 0x03
    CallAt(c, 0x0011D640, 0x005F964A);  // 005F9645 call 0x0011D640
    if (c.esi >= c.ebx) {  // 005F964C jb 0x005F966A
        c.eax = c.esi + 0x4u;  // 005F964E lea eax, [esi+0x04]
        Push(c, c.eax);  // 005F9651 push eax
        c.ecx = c.esi + 0x1u;  // 005F9652 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005F9655 push ecx
        c.ecx = c.esp + 0x6Cu;  // 005F9656 lea ecx, [esp+0x6C]
        CallAt(c, 0x00015A90, 0x005F965F);  // 005F965A call 0x00015A90
        c.edx = R32(c.esp + 0x64u);  // 005F965F mov edx, [esp+0x64]
        c.ebx = R32(c.esp + 0x6Cu);  // 005F9663 mov ebx, [esp+0x6C]
        c.edi = c.edx + c.esi * 4;  // 005F9667 lea edi, [edx+esi*4]
    }
    c.ecx = c.esp + 0x20u;  // 005F966A lea ecx, [esp+0x20]
    c.eax = c.edi;  // 005F966E mov eax, edi
    c.eax = R32(c.eax);  // 005F9670 mov eax, [eax]
    Push(c, c.ecx);  // 005F9672 push ecx
    Push(c, c.eax);  // 005F9673 push eax
    CallAt(c, R32(0x922688u), 0x005F967A);  // 005F9674 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005F967A add esp, 0x08
    Push(c, 0x80D68Cu);  // 005F967D push 0x80D68C
    c.ecx = c.esp + 0x28u;  // 005F9682 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005F968B);  // 005F9686 call 0x0011EB50
    ua = c.esi; ub = c.ebx;
    W8(c.esp + 0x84u, uint8_t(0x8u));  // 005F968D mov byte ptr [esp+0x84], 0x08
    if (ua >= ub) {  // 005F9695 jb 0x005F96B3
        c.edx = c.esi + 0x4u;  // 005F9697 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005F969A push edx
        c.eax = c.esi + 0x1u;  // 005F969B lea eax, [esi+0x01]
        Push(c, c.eax);  // 005F969E push eax
        c.ecx = c.esp + 0x6Cu;  // 005F969F lea ecx, [esp+0x6C]
        CallAt(c, 0x00015A90, 0x005F96A8);  // 005F96A3 call 0x00015A90
        c.ecx = R32(c.esp + 0x64u);  // 005F96A8 mov ecx, [esp+0x64]
        c.ebx = R32(c.esp + 0x6Cu);  // 005F96AC mov ebx, [esp+0x6C]
        c.edi = c.ecx + c.esi * 4;  // 005F96B0 lea edi, [ecx+esi*4]
    }
    Push(c, c.ecx);  // 005F96B3 push ecx
    c.edx = c.esp + 0x28u;  // 005F96B4 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 005F96B8 mov ecx, esp
    W32(c.esp + 0x64u, c.esp);  // 005F96BA mov [esp+0x64], esp
    Push(c, c.edx);  // 005F96BE push edx
    CallAt(c, 0x0011D5E0, 0x005F96C4);  // 005F96BF call 0x0011D5E0
    c.eax = R32(c.edi);  // 005F96C4 mov eax, [edi]
    Push(c, c.eax);  // 005F96C6 push eax
    CallAt(c, R32(0x922C44u), 0x005F96CD);  // 005F96C7 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005F96CD add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 005F96D0 lea ecx, [esp+0x24]
    W8(c.esp + 0x84u, uint8_t(0x3u));  // 005F96D4 mov byte ptr [esp+0x84], 0x03
    CallAt(c, 0x0011D640, 0x005F96E1);  // 005F96DC call 0x0011D640
    if (c.esi >= c.ebx) {  // 005F96E3 jb 0x005F9701
        c.ecx = c.esi + 0x4u;  // 005F96E5 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 005F96E8 push ecx
        c.edx = c.esi + 0x1u;  // 005F96E9 lea edx, [esi+0x01]
        Push(c, c.edx);  // 005F96EC push edx
        c.ecx = c.esp + 0x6Cu;  // 005F96ED lea ecx, [esp+0x6C]
        CallAt(c, 0x00015A90, 0x005F96F6);  // 005F96F1 call 0x00015A90
        c.eax = R32(c.esp + 0x64u);  // 005F96F6 mov eax, [esp+0x64]
        c.ebx = R32(c.esp + 0x6Cu);  // 005F96FA mov ebx, [esp+0x6C]
        c.edi = c.eax + c.esi * 4;  // 005F96FE lea edi, [eax+esi*4]
    }
    c.ecx = c.edi;  // 005F9701 mov ecx, edi
    Push(c, 0x83AD18u);  // 005F9703 push 0x83AD18
    Push(c, c.ecx);  // 005F9708 push ecx
    c.ecx = R32(c.ecx);  // 005F9709 mov ecx, [ecx]
    c.eax = c.esp;  // 005F970B mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 005F970D mov [esp+0x68], esp
    W32(c.eax, c.ecx);  // 005F9711 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005F9718);  // 005F9713 call 0x0011E750
    Push(c, 0x1u);  // 005F9718 push 0x01
    CallAt(c, 0x0011E540, 0x005F971F);  // 005F971A call 0x0011E540
    c.esp = c.esp + 0xCu;  // 005F971F add esp, 0x0C
    Push(c, 0x80D678u);  // 005F9722 push 0x80D678
    c.ecx = c.esp + 0x2Cu;  // 005F9727 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x005F9730);  // 005F972B call 0x0011EB50
    ua = c.esi; ub = c.ebx;
    W8(c.esp + 0x84u, uint8_t(0x9u));  // 005F9732 mov byte ptr [esp+0x84], 0x09
    if (ua >= ub) {  // 005F973A jb 0x005F9758
        c.edx = c.esi + 0x4u;  // 005F973C lea edx, [esi+0x04]
        Push(c, c.edx);  // 005F973F push edx
        c.eax = c.esi + 0x1u;  // 005F9740 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005F9743 push eax
        c.ecx = c.esp + 0x6Cu;  // 005F9744 lea ecx, [esp+0x6C]
        CallAt(c, 0x00015A90, 0x005F974D);  // 005F9748 call 0x00015A90
        c.ecx = R32(c.esp + 0x64u);  // 005F974D mov ecx, [esp+0x64]
        c.ebx = R32(c.esp + 0x6Cu);  // 005F9751 mov ebx, [esp+0x6C]
        c.edi = c.ecx + c.esi * 4;  // 005F9755 lea edi, [ecx+esi*4]
    }
    Push(c, 0x0u);  // 005F9758 push 0x00
    Push(c, 0x0u);  // 005F975A push 0x00
    c.edx = c.esp + 0x30u;  // 005F975C lea edx, [esp+0x30]
    c.eax = c.edi;  // 005F9760 mov eax, edi
    c.eax = R32(c.eax);  // 005F9762 mov eax, [eax]
    Push(c, c.edx);  // 005F9764 push edx
    Push(c, c.eax);  // 005F9765 push eax
    CallAt(c, R32(0x92220Cu), 0x005F976C);  // 005F9766 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F976C add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 005F976F lea ecx, [esp+0x28]
    W8(c.esp + 0x84u, uint8_t(0x3u));  // 005F9773 mov byte ptr [esp+0x84], 0x03
    CallAt(c, 0x0011D640, 0x005F9780);  // 005F977B call 0x0011D640
    if (c.esi < c.ebx) goto loc_005F979C;  // 005F9782 jb 0x005F979C
    c.eax = c.esi + 0x4u;  // 005F9784 lea eax, [esi+0x04]
    Push(c, c.eax);  // 005F9787 push eax
    c.ecx = c.esi + 0x1u;  // 005F9788 lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 005F978B push ecx
    c.ecx = c.esp + 0x6Cu;  // 005F978C lea ecx, [esp+0x6C]
    CallAt(c, 0x00015A90, 0x005F9795);  // 005F9790 call 0x00015A90
    c.edx = R32(c.esp + 0x64u);  // 005F9795 mov edx, [esp+0x64]
    c.edi = c.edx + c.esi * 4;  // 005F9799 lea edi, [edx+esi*4]
loc_005F979C:
    c.edi = R32(c.edi);  // 005F979C mov edi, [edi]
    Push(c, 0xCu);  // 005F979E push 0x0C
    CallAt(c, R32(0x922928u), 0x005F97A6);  // 005F97A0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F97A6 add esp, 0x04
    if (c.eax == 0) goto loc_005F9C2B;  // 005F97AB jz 0x005F9C2B
    W32(c.eax, 0x7F5BA0u);  // 005F97B1 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x5F4570u);  // 005F97B7 mov dword ptr [eax+0x04], 0x5F4570
    W32(c.eax + 0x8u, c.edi);  // 005F97BE mov [eax+0x08], edi
    goto loc_005F9C2D;  // 005F97C1 jmp 0x005F9C2D
loc_005F97C6:
    if (c.esi >= c.ebx) {  // 005F97C8 jb 0x005F97E6
        c.eax = c.esi + 0x4u;  // 005F97CA lea eax, [esi+0x04]
        Push(c, c.eax);  // 005F97CD push eax
        c.ecx = c.esi + 0x1u;  // 005F97CE lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005F97D1 push ecx
        c.ecx = c.esp + 0x6Cu;  // 005F97D2 lea ecx, [esp+0x6C]
        CallAt(c, 0x00015A90, 0x005F97DB);  // 005F97D6 call 0x00015A90
        c.edx = R32(c.esp + 0x64u);  // 005F97DB mov edx, [esp+0x64]
        c.ebx = R32(c.esp + 0x6Cu);  // 005F97DF mov ebx, [esp+0x6C]
        c.edi = c.edx + c.esi * 4;  // 005F97E3 lea edi, [edx+esi*4]
    }
    c.eax = c.esp + 0x4Cu;  // 005F97E6 lea eax, [esp+0x4C]
    c.ecx = c.edi;  // 005F97EA mov ecx, edi
    Push(c, c.eax);  // 005F97EC push eax
    CallAt(c, 0x0011A0D0, 0x005F97F2);  // 005F97ED call 0x0011A0D0
    c.edx = R32(c.esp + 0x14u);  // 005F97F2 mov edx, [esp+0x14]
    c.ecx = R32(c.eax);  // 005F97F6 mov ecx, [eax]
    c.edx = c.edx | 0x4u;  // 005F97F8 or edx, 0x04
    ua = c.ecx;
    W8(c.esp + 0x84u, uint8_t(0xAu));  // 005F97FD mov byte ptr [esp+0x84], 0x0A
    W32(c.esp + 0x14u, c.edx);  // 005F9805 mov [esp+0x14], edx
    if (ua != 0) {  // 005F9809 jz 0x005F9864
        if (c.esi >= c.ebx) {  // 005F980D jb 0x005F982B
            c.ecx = c.esi + 0x4u;  // 005F980F lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 005F9812 push ecx
            c.edx = c.esi + 0x1u;  // 005F9813 lea edx, [esi+0x01]
            Push(c, c.edx);  // 005F9816 push edx
            c.ecx = c.esp + 0x6Cu;  // 005F9817 lea ecx, [esp+0x6C]
            CallAt(c, 0x00015A90, 0x005F9820);  // 005F981B call 0x00015A90
            c.eax = R32(c.esp + 0x64u);  // 005F9820 mov eax, [esp+0x64]
            c.ebx = R32(c.esp + 0x6Cu);  // 005F9824 mov ebx, [esp+0x6C]
            c.edi = c.eax + c.esi * 4;  // 005F9828 lea edi, [eax+esi*4]
        }
        c.edx = c.esp + 0x48u;  // 005F982B lea edx, [esp+0x48]
        c.ecx = c.edi;  // 005F982F mov ecx, edi
        Push(c, c.edx);  // 005F9831 push edx
        CallAt(c, 0x0011A0D0, 0x005F9837);  // 005F9832 call 0x0011A0D0
        c.ecx = R32(c.esp + 0x14u);  // 005F9837 mov ecx, [esp+0x14]
        c.ecx = c.ecx | 0x8u;  // 005F983B or ecx, 0x08
        Push(c, 0x80D664u);  // 005F983E push 0x80D664
        Push(c, c.eax);  // 005F9843 push eax
        W32(c.esp + 0x8Cu, 0xBu);  // 005F9844 mov dword ptr [esp+0x8C], 0x0B
        W32(c.esp + 0x1Cu, c.ecx);  // 005F984F mov [esp+0x1C], ecx
        CallAt(c, 0x0011D7C0, 0x005F9858);  // 005F9853 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 005F9858 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x13u, uint8_t(0x1u));  // 005F985D mov byte ptr [esp+0x13], 0x01
        if (ua != 0) goto loc_005F9869;  // 005F9862 jnz 0x005F9869
    }
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 005F9864 mov byte ptr [esp+0x13], 0x00
loc_005F9869:
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x8u;
    W32(c.esp + 0x84u, 0xAu);  // 005F986E mov dword ptr [esp+0x84], 0x0A
    if ((ua & ub) != 0) {  // 005F9879 jz 0x005F988F
        c.eax = R32(c.esp + 0x14u);  // 005F987B mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFF7u;  // 005F987F and eax, 0xFFFFFFF7
        c.ecx = c.esp + 0x48u;  // 005F9882 lea ecx, [esp+0x48]
        W32(c.esp + 0x14u, c.eax);  // 005F9886 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x005F988F);  // 005F988A call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x4u;
    W32(c.esp + 0x84u, c.ebp);  // 005F9894 mov [esp+0x84], ebp
    if ((ua & ub) != 0) {  // 005F989B jz 0x005F98B1
        c.eax = R32(c.esp + 0x14u);  // 005F989D mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFBu;  // 005F98A1 and eax, 0xFFFFFFFB
        c.ecx = c.esp + 0x4Cu;  // 005F98A4 lea ecx, [esp+0x4C]
        W32(c.esp + 0x14u, c.eax);  // 005F98A8 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x005F98B1);  // 005F98AC call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 005F98B1 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 005F98B7 jz 0x005F9A9B
        Push(c, 0x40000000u);  // 005F98BD push 0x40000000
        CallAt(c, 0x0011E4F0, 0x005F98C7);  // 005F98C2 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005F98C7 add esp, 0x04
        Push(c, 0x82DDA8u);  // 005F98CA push 0x82DDA8
        c.ecx = c.esp + 0x34u;  // 005F98CF lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x005F98D8);  // 005F98D3 call 0x0011EB50
        Push(c, 0x80D648u);  // 005F98D8 push 0x80D648
        c.ecx = c.esp + 0x30u;  // 005F98DD lea ecx, [esp+0x30]
        W8(c.esp + 0x88u, uint8_t(0xCu));  // 005F98E1 mov byte ptr [esp+0x88], 0x0C
        CallAt(c, 0x0011EB50, 0x005F98EE);  // 005F98E9 call 0x0011EB50
        Push(c, 0x0u);  // 005F98EE push 0x00
        Push(c, 0x0u);  // 005F98F0 push 0x00
        c.eax = c.esp + 0x38u;  // 005F98F2 lea eax, [esp+0x38]
        Push(c, c.eax);  // 005F98F6 push eax
        c.ecx = c.esp + 0x38u;  // 005F98F7 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 005F98FB push ecx
        W8(c.esp + 0x94u, uint8_t(0xDu));  // 005F98FC mov byte ptr [esp+0x94], 0x0D
        CallAt(c, R32(0x9221CCu), 0x005F990A);  // 005F9904 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 005F990A add esp, 0x10
        ua = c.eax; ub = 0xFFFFFFFFu;
        W32(c.esp + 0x34u, c.eax);  // 005F9910 mov [esp+0x34], eax
        if (ua == ub) {  // 005F9914 jnz 0x005F991E
            W32(c.esp + 0x34u, 0x0u);  // 005F9916 mov dword ptr [esp+0x34], 0x00
        }
        c.ecx = c.esp + 0x2Cu;  // 005F991E lea ecx, [esp+0x2C]
        W8(c.esp + 0x84u, uint8_t(0xCu));  // 005F9922 mov byte ptr [esp+0x84], 0x0C
        CallAt(c, 0x0011D640, 0x005F992F);  // 005F992A call 0x0011D640
        c.ecx = c.esp + 0x30u;  // 005F992F lea ecx, [esp+0x30]
        W8(c.esp + 0x84u, uint8_t(0x3u));  // 005F9933 mov byte ptr [esp+0x84], 0x03
        CallAt(c, 0x0011D640, 0x005F9940);  // 005F993B call 0x0011D640
        if (c.esi >= c.ebx) {  // 005F9942 jb 0x005F9960
            c.edx = c.esi + 0x4u;  // 005F9944 lea edx, [esi+0x04]
            Push(c, c.edx);  // 005F9947 push edx
            c.eax = c.esi + 0x1u;  // 005F9948 lea eax, [esi+0x01]
            Push(c, c.eax);  // 005F994B push eax
            c.ecx = c.esp + 0x6Cu;  // 005F994C lea ecx, [esp+0x6C]
            CallAt(c, 0x00015A90, 0x005F9955);  // 005F9950 call 0x00015A90
            c.ecx = R32(c.esp + 0x64u);  // 005F9955 mov ecx, [esp+0x64]
            c.ebx = R32(c.esp + 0x6Cu);  // 005F9959 mov ebx, [esp+0x6C]
            c.edi = c.ecx + c.esi * 4;  // 005F995D lea edi, [ecx+esi*4]
        }
        c.edx = c.esp + 0x34u;  // 005F9960 lea edx, [esp+0x34]
        c.eax = c.edi;  // 005F9964 mov eax, edi
        c.eax = R32(c.eax);  // 005F9966 mov eax, [eax]
        Push(c, c.edx);  // 005F9968 push edx
        Push(c, c.eax);  // 005F9969 push eax
        CallAt(c, R32(0x922688u), 0x005F9970);  // 005F996A call [0x00922688]
        c.esp = c.esp + 0x8u;  // 005F9970 add esp, 0x08
        Push(c, 0x80D638u);  // 005F9973 push 0x80D638
        c.ecx = c.esp + 0x3Cu;  // 005F9978 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x005F9981);  // 005F997C call 0x0011EB50
        ua = c.esi; ub = c.ebx;
        W8(c.esp + 0x84u, uint8_t(0xEu));  // 005F9983 mov byte ptr [esp+0x84], 0x0E
        if (ua >= ub) {  // 005F998B jb 0x005F99A9
            c.eax = c.esi + 0x4u;  // 005F998D lea eax, [esi+0x04]
            Push(c, c.eax);  // 005F9990 push eax
            c.ecx = c.esi + 0x1u;  // 005F9991 lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 005F9994 push ecx
            c.ecx = c.esp + 0x6Cu;  // 005F9995 lea ecx, [esp+0x6C]
            CallAt(c, 0x00015A90, 0x005F999E);  // 005F9999 call 0x00015A90
            c.edx = R32(c.esp + 0x64u);  // 005F999E mov edx, [esp+0x64]
            c.ebx = R32(c.esp + 0x6Cu);  // 005F99A2 mov ebx, [esp+0x6C]
            c.edi = c.edx + c.esi * 4;  // 005F99A6 lea edi, [edx+esi*4]
        }
        Push(c, c.ecx);  // 005F99A9 push ecx
        c.eax = c.esp + 0x3Cu;  // 005F99AA lea eax, [esp+0x3C]
        c.ecx = c.esp;  // 005F99AE mov ecx, esp
        W32(c.esp + 0x64u, c.esp);  // 005F99B0 mov [esp+0x64], esp
        Push(c, c.eax);  // 005F99B4 push eax
        CallAt(c, 0x0011D5E0, 0x005F99BA);  // 005F99B5 call 0x0011D5E0
        c.ecx = R32(c.edi);  // 005F99BA mov ecx, [edi]
        Push(c, c.ecx);  // 005F99BC push ecx
        CallAt(c, R32(0x922C44u), 0x005F99C3);  // 005F99BD call [0x00922C44]
        c.esp = c.esp + 0x8u;  // 005F99C3 add esp, 0x08
        c.ecx = c.esp + 0x38u;  // 005F99C6 lea ecx, [esp+0x38]
        W8(c.esp + 0x84u, uint8_t(0x3u));  // 005F99CA mov byte ptr [esp+0x84], 0x03
        CallAt(c, 0x0011D640, 0x005F99D7);  // 005F99D2 call 0x0011D640
        if (c.esi >= c.ebx) {  // 005F99D9 jb 0x005F99F7
            c.edx = c.esi + 0x4u;  // 005F99DB lea edx, [esi+0x04]
            Push(c, c.edx);  // 005F99DE push edx
            c.eax = c.esi + 0x1u;  // 005F99DF lea eax, [esi+0x01]
            Push(c, c.eax);  // 005F99E2 push eax
            c.ecx = c.esp + 0x6Cu;  // 005F99E3 lea ecx, [esp+0x6C]
            CallAt(c, 0x00015A90, 0x005F99EC);  // 005F99E7 call 0x00015A90
            c.ecx = R32(c.esp + 0x64u);  // 005F99EC mov ecx, [esp+0x64]
            c.ebx = R32(c.esp + 0x6Cu);  // 005F99F0 mov ebx, [esp+0x6C]
            c.edi = c.ecx + c.esi * 4;  // 005F99F4 lea edi, [ecx+esi*4]
        }
        c.ecx = c.edi;  // 005F99F7 mov ecx, edi
        c.edx = R32(c.ecx);  // 005F99F9 mov edx, [ecx]
        Push(c, 0x83AD18u);  // 005F99FB push 0x83AD18
        Push(c, c.ecx);  // 005F9A00 push ecx
        c.eax = c.esp;  // 005F9A01 mov eax, esp
        W32(c.esp + 0x68u, c.esp);  // 005F9A03 mov [esp+0x68], esp
        W32(c.eax, c.edx);  // 005F9A07 mov [eax], edx
        CallAt(c, 0x0011E750, 0x005F9A0E);  // 005F9A09 call 0x0011E750
        Push(c, 0x1u);  // 005F9A0E push 0x01
        CallAt(c, 0x0011E540, 0x005F9A15);  // 005F9A10 call 0x0011E540
        c.esp = c.esp + 0xCu;  // 005F9A15 add esp, 0x0C
        Push(c, 0x80D624u);  // 005F9A18 push 0x80D624
        c.ecx = c.esp + 0x40u;  // 005F9A1D lea ecx, [esp+0x40]
        CallAt(c, 0x0011EB50, 0x005F9A26);  // 005F9A21 call 0x0011EB50
        ua = c.esi; ub = c.ebx;
        W8(c.esp + 0x84u, uint8_t(0xFu));  // 005F9A28 mov byte ptr [esp+0x84], 0x0F
        if (ua >= ub) {  // 005F9A30 jb 0x005F9A4E
            c.eax = c.esi + 0x4u;  // 005F9A32 lea eax, [esi+0x04]
            Push(c, c.eax);  // 005F9A35 push eax
            c.ecx = c.esi + 0x1u;  // 005F9A36 lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 005F9A39 push ecx
            c.ecx = c.esp + 0x6Cu;  // 005F9A3A lea ecx, [esp+0x6C]
            CallAt(c, 0x00015A90, 0x005F9A43);  // 005F9A3E call 0x00015A90
            c.edx = R32(c.esp + 0x64u);  // 005F9A43 mov edx, [esp+0x64]
            c.ebx = R32(c.esp + 0x6Cu);  // 005F9A47 mov ebx, [esp+0x6C]
            c.edi = c.edx + c.esi * 4;  // 005F9A4B lea edi, [edx+esi*4]
        }
        Push(c, 0x0u);  // 005F9A4E push 0x00
        Push(c, 0x0u);  // 005F9A50 push 0x00
        c.ecx = c.esp + 0x44u;  // 005F9A52 lea ecx, [esp+0x44]
        c.eax = c.edi;  // 005F9A56 mov eax, edi
        c.eax = R32(c.eax);  // 005F9A58 mov eax, [eax]
        Push(c, c.ecx);  // 005F9A5A push ecx
        Push(c, c.eax);  // 005F9A5B push eax
        CallAt(c, R32(0x92220Cu), 0x005F9A62);  // 005F9A5C call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 005F9A62 add esp, 0x10
        c.ecx = c.esp + 0x3Cu;  // 005F9A65 lea ecx, [esp+0x3C]
        W8(c.esp + 0x84u, uint8_t(0x3u));  // 005F9A69 mov byte ptr [esp+0x84], 0x03
        CallAt(c, 0x0011D640, 0x005F9A76);  // 005F9A71 call 0x0011D640
        if (c.esi < c.ebx) goto loc_005F979C;  // 005F9A78 jb 0x005F979C
        c.edx = c.esi + 0x4u;  // 005F9A7E lea edx, [esi+0x04]
        Push(c, c.edx);  // 005F9A81 push edx
        c.eax = c.esi + 0x1u;  // 005F9A82 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005F9A85 push eax
        c.ecx = c.esp + 0x6Cu;  // 005F9A86 lea ecx, [esp+0x6C]
        CallAt(c, 0x00015A90, 0x005F9A8F);  // 005F9A8A call 0x00015A90
        c.ecx = R32(c.esp + 0x64u);  // 005F9A8F mov ecx, [esp+0x64]
        c.edi = c.ecx + c.esi * 4;  // 005F9A93 lea edi, [ecx+esi*4]
        goto loc_005F979C;  // 005F9A96 jmp 0x005F979C
    }
    if (c.esi >= c.ebx) {  // 005F9A9D jb 0x005F9ABB
        c.edx = c.esi + 0x4u;  // 005F9A9F lea edx, [esi+0x04]
        Push(c, c.edx);  // 005F9AA2 push edx
        c.eax = c.esi + 0x1u;  // 005F9AA3 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005F9AA6 push eax
        c.ecx = c.esp + 0x6Cu;  // 005F9AA7 lea ecx, [esp+0x6C]
        CallAt(c, 0x00015A90, 0x005F9AB0);  // 005F9AAB call 0x00015A90
        c.ecx = R32(c.esp + 0x64u);  // 005F9AB0 mov ecx, [esp+0x64]
        c.ebx = R32(c.esp + 0x6Cu);  // 005F9AB4 mov ebx, [esp+0x6C]
        c.edi = c.ecx + c.esi * 4;  // 005F9AB8 lea edi, [ecx+esi*4]
    }
    c.edx = c.esp + 0x54u;  // 005F9ABB lea edx, [esp+0x54]
    c.ecx = c.edi;  // 005F9ABF mov ecx, edi
    Push(c, c.edx);  // 005F9AC1 push edx
    CallAt(c, 0x0011A0D0, 0x005F9AC7);  // 005F9AC2 call 0x0011A0D0
    c.edx = R32(c.esp + 0x14u);  // 005F9AC7 mov edx, [esp+0x14]
    c.ecx = R32(c.eax);  // 005F9ACB mov ecx, [eax]
    c.edx = c.edx | 0x10u;  // 005F9ACD or edx, 0x10
    ua = c.ecx;
    W8(c.esp + 0x84u, uint8_t(0x10u));  // 005F9AD2 mov byte ptr [esp+0x84], 0x10
    W32(c.esp + 0x14u, c.edx);  // 005F9ADA mov [esp+0x14], edx
    if (ua != 0) {  // 005F9ADE jz 0x005F9B39
        if (c.esi >= c.ebx) {  // 005F9AE2 jb 0x005F9B00
            c.eax = c.esi + 0x4u;  // 005F9AE4 lea eax, [esi+0x04]
            Push(c, c.eax);  // 005F9AE7 push eax
            c.ecx = c.esi + 0x1u;  // 005F9AE8 lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 005F9AEB push ecx
            c.ecx = c.esp + 0x6Cu;  // 005F9AEC lea ecx, [esp+0x6C]
            CallAt(c, 0x00015A90, 0x005F9AF5);  // 005F9AF0 call 0x00015A90
            c.edx = R32(c.esp + 0x64u);  // 005F9AF5 mov edx, [esp+0x64]
            c.ebx = R32(c.esp + 0x6Cu);  // 005F9AF9 mov ebx, [esp+0x6C]
            c.edi = c.edx + c.esi * 4;  // 005F9AFD lea edi, [edx+esi*4]
        }
        c.eax = c.esp + 0x50u;  // 005F9B00 lea eax, [esp+0x50]
        c.ecx = c.edi;  // 005F9B04 mov ecx, edi
        Push(c, c.eax);  // 005F9B06 push eax
        CallAt(c, 0x0011A0D0, 0x005F9B0C);  // 005F9B07 call 0x0011A0D0
        c.ecx = R32(c.esp + 0x14u);  // 005F9B0C mov ecx, [esp+0x14]
        c.ecx = c.ecx | 0x20u;  // 005F9B10 or ecx, 0x20
        Push(c, 0x80D330u);  // 005F9B13 push 0x80D330
        Push(c, c.eax);  // 005F9B18 push eax
        W32(c.esp + 0x8Cu, 0x11u);  // 005F9B19 mov dword ptr [esp+0x8C], 0x11
        W32(c.esp + 0x1Cu, c.ecx);  // 005F9B24 mov [esp+0x1C], ecx
        CallAt(c, 0x0011D7C0, 0x005F9B2D);  // 005F9B28 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 005F9B2D add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x13u, uint8_t(0x1u));  // 005F9B32 mov byte ptr [esp+0x13], 0x01
        if (ua != 0) goto loc_005F9B3E;  // 005F9B37 jnz 0x005F9B3E
    }
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 005F9B39 mov byte ptr [esp+0x13], 0x00
loc_005F9B3E:
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x20u;
    W32(c.esp + 0x84u, 0x10u);  // 005F9B43 mov dword ptr [esp+0x84], 0x10
    if ((ua & ub) != 0) {  // 005F9B4E jz 0x005F9B64
        c.eax = R32(c.esp + 0x14u);  // 005F9B50 mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFDFu;  // 005F9B54 and eax, 0xFFFFFFDF
        c.ecx = c.esp + 0x50u;  // 005F9B57 lea ecx, [esp+0x50]
        W32(c.esp + 0x14u, c.eax);  // 005F9B5B mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x005F9B64);  // 005F9B5F call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x10u;
    W32(c.esp + 0x84u, c.ebp);  // 005F9B69 mov [esp+0x84], ebp
    if ((ua & ub) != 0) {  // 005F9B70 jz 0x005F9B86
        c.eax = R32(c.esp + 0x14u);  // 005F9B72 mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFEFu;  // 005F9B76 and eax, 0xFFFFFFEF
        c.ecx = c.esp + 0x54u;  // 005F9B79 lea ecx, [esp+0x54]
        W32(c.esp + 0x14u, c.eax);  // 005F9B7D mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x005F9B86);  // 005F9B81 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 005F9B86 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_005F9C42;  // 005F9B8C jz 0x005F9C42
    if (c.esi >= c.ebx) {  // 005F9B94 jb 0x005F9BB2
        c.ecx = c.esi + 0x4u;  // 005F9B96 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 005F9B99 push ecx
        c.edx = c.esi + 0x1u;  // 005F9B9A lea edx, [esi+0x01]
        Push(c, c.edx);  // 005F9B9D push edx
        c.ecx = c.esp + 0x6Cu;  // 005F9B9E lea ecx, [esp+0x6C]
        CallAt(c, 0x00015A90, 0x005F9BA7);  // 005F9BA2 call 0x00015A90
        c.eax = R32(c.esp + 0x64u);  // 005F9BA7 mov eax, [esp+0x64]
        c.ebx = R32(c.esp + 0x6Cu);  // 005F9BAB mov ebx, [esp+0x6C]
        c.edi = c.eax + c.esi * 4;  // 005F9BAF lea edi, [eax+esi*4]
    }
    c.eax = c.edi;  // 005F9BB2 mov eax, edi
    c.ebp = R32(c.eax);  // 005F9BB4 mov ebp, [eax]
    Push(c, 0xCu);  // 005F9BB6 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F9BBE);  // 005F9BB8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F9BBE add esp, 0x04
    if (c.eax != 0) {  // 005F9BC3 jz 0x005F9BD7
        W32(c.eax, 0x7F5BA0u);  // 005F9BC5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B81C0u);  // 005F9BCB mov dword ptr [eax+0x04], 0x5B81C0
        W32(c.eax + 0x8u, c.ebp);  // 005F9BD2 mov [eax+0x08], ebp
        goto loc_005F9BD9;  // 005F9BD5 jmp 0x005F9BD9
    }
    c.eax = 0u;  // 005F9BD7 xor eax, eax
loc_005F9BD9:
    Push(c, 0x0u);  // 005F9BD9 push 0x00
    Push(c, c.eax);  // 005F9BDB push eax
    Push(c, c.ebp);  // 005F9BDC push ebp
    Push(c, 0x0u);  // 005F9BDD push 0x00
    Push(c, 0x0u);  // 005F9BDF push 0x00
    Push(c, 0x0u);  // 005F9BE1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F9BE9);  // 005F9BE3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005F9BE9 add esp, 0x18
    if (c.esi >= c.ebx) {  // 005F9BEE jb 0x005F9C08
        c.ecx = c.esi + 0x4u;  // 005F9BF0 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 005F9BF3 push ecx
        c.edx = c.esi + 0x1u;  // 005F9BF4 lea edx, [esi+0x01]
        Push(c, c.edx);  // 005F9BF7 push edx
        c.ecx = c.esp + 0x6Cu;  // 005F9BF8 lea ecx, [esp+0x6C]
        CallAt(c, 0x00015A90, 0x005F9C01);  // 005F9BFC call 0x00015A90
        c.eax = R32(c.esp + 0x64u);  // 005F9C01 mov eax, [esp+0x64]
        c.edi = c.eax + c.esi * 4;  // 005F9C05 lea edi, [eax+esi*4]
    }
    c.edi = R32(c.edi);  // 005F9C08 mov edi, [edi]
    Push(c, 0xCu);  // 005F9C0A push 0x0C
    CallAt(c, R32(0x922928u), 0x005F9C12);  // 005F9C0C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F9C12 add esp, 0x04
    if (c.eax == 0) goto loc_005F9C2B;  // 005F9C17 jz 0x005F9C2B
    W32(c.eax, 0x7F5BA0u);  // 005F9C19 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x5C1810u);  // 005F9C1F mov dword ptr [eax+0x04], 0x5C1810
    W32(c.eax + 0x8u, c.edi);  // 005F9C26 mov [eax+0x08], edi
    goto loc_005F9C2D;  // 005F9C29 jmp 0x005F9C2D
loc_005F9C2B:
    c.eax = 0u;  // 005F9C2B xor eax, eax
loc_005F9C2D:
    Push(c, 0x0u);  // 005F9C2D push 0x00
    Push(c, c.eax);  // 005F9C2F push eax
    Push(c, c.edi);  // 005F9C30 push edi
    Push(c, 0x0u);  // 005F9C31 push 0x00
    Push(c, 0x0u);  // 005F9C33 push 0x00
    Push(c, 0x0u);  // 005F9C35 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F9C3D);  // 005F9C37 call [0x0092216C]
    goto loc_005F9D6E;  // 005F9C3D jmp 0x005F9D6E
loc_005F9C42:
    if (c.esi >= c.ebx) {  // 005F9C44 jb 0x005F9C62
        c.ecx = c.esi + 0x4u;  // 005F9C46 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 005F9C49 push ecx
        c.edx = c.esi + 0x1u;  // 005F9C4A lea edx, [esi+0x01]
        Push(c, c.edx);  // 005F9C4D push edx
        c.ecx = c.esp + 0x6Cu;  // 005F9C4E lea ecx, [esp+0x6C]
        CallAt(c, 0x00015A90, 0x005F9C57);  // 005F9C52 call 0x00015A90
        c.eax = R32(c.esp + 0x64u);  // 005F9C57 mov eax, [esp+0x64]
        c.ebx = R32(c.esp + 0x6Cu);  // 005F9C5B mov ebx, [esp+0x6C]
        c.edi = c.eax + c.esi * 4;  // 005F9C5F lea edi, [eax+esi*4]
    }
    c.edx = c.esp + 0x5Cu;  // 005F9C62 lea edx, [esp+0x5C]
    c.ecx = c.edi;  // 005F9C66 mov ecx, edi
    Push(c, c.edx);  // 005F9C68 push edx
    CallAt(c, 0x0011A0D0, 0x005F9C6E);  // 005F9C69 call 0x0011A0D0
    c.edx = R32(c.esp + 0x14u);  // 005F9C6E mov edx, [esp+0x14]
    c.ecx = R32(c.eax);  // 005F9C72 mov ecx, [eax]
    c.edx = c.edx | 0x40u;  // 005F9C74 or edx, 0x40
    ua = c.ecx;
    W8(c.esp + 0x84u, uint8_t(0x12u));  // 005F9C79 mov byte ptr [esp+0x84], 0x12
    W32(c.esp + 0x14u, c.edx);  // 005F9C81 mov [esp+0x14], edx
    if (ua == 0) goto loc_005F9CDE;  // 005F9C85 jz 0x005F9CDE
    if (c.esi >= c.ebx) {  // 005F9C89 jb 0x005F9CA3
        c.eax = c.esi + 0x4u;  // 005F9C8B lea eax, [esi+0x04]
        Push(c, c.eax);  // 005F9C8E push eax
        c.ecx = c.esi + 0x1u;  // 005F9C8F lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005F9C92 push ecx
        c.ecx = c.esp + 0x6Cu;  // 005F9C93 lea ecx, [esp+0x6C]
        CallAt(c, 0x00015A90, 0x005F9C9C);  // 005F9C97 call 0x00015A90
        c.edx = R32(c.esp + 0x64u);  // 005F9C9C mov edx, [esp+0x64]
        c.edi = c.edx + c.esi * 4;  // 005F9CA0 lea edi, [edx+esi*4]
    }
    c.eax = c.esp + 0x58u;  // 005F9CA3 lea eax, [esp+0x58]
    c.ecx = c.edi;  // 005F9CA7 mov ecx, edi
    Push(c, c.eax);  // 005F9CA9 push eax
    CallAt(c, 0x0011A0D0, 0x005F9CAF);  // 005F9CAA call 0x0011A0D0
    c.ecx = R32(c.esp + 0x14u);  // 005F9CAF mov ecx, [esp+0x14]
    c.ecx = c.ecx | 0x80u;  // 005F9CB3 or ecx, 0x80
    Push(c, 0x80D610u);  // 005F9CB9 push 0x80D610
    Push(c, c.eax);  // 005F9CBE push eax
    W32(c.esp + 0x8Cu, 0x13u);  // 005F9CBF mov dword ptr [esp+0x8C], 0x13
    W32(c.esp + 0x1Cu, c.ecx);  // 005F9CCA mov [esp+0x1C], ecx
    CallAt(c, 0x0011D7C0, 0x005F9CD3);  // 005F9CCE call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005F9CD3 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_005F9CDE;  // 005F9CD8 jz 0x005F9CDE
    SetLow8(c.ebx, 0x1u);  // 005F9CDA mov bl, 0x01
    goto loc_005F9CE0;  // 005F9CDC jmp 0x005F9CE0
loc_005F9CDE:
    SetLow8(c.ebx, 0u);  // 005F9CDE xor bl, bl
loc_005F9CE0:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x14u)));  // 005F9CE0 mov al, byte ptr [esp+0x14]
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x84u, 0x12u);  // 005F9CE6 mov dword ptr [esp+0x84], 0x12
    if (int8_t(ua) < 0) {  // 005F9CF1 jns 0x005F9D09
        c.eax = R32(c.esp + 0x14u);  // 005F9CF3 mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFF7Fu;  // 005F9CF7 and eax, 0xFFFFFF7F
        c.ecx = c.esp + 0x58u;  // 005F9CFC lea ecx, [esp+0x58]
        W32(c.esp + 0x14u, c.eax);  // 005F9D00 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x005F9D09);  // 005F9D04 call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x40u;
    W32(c.esp + 0x84u, 0x3u);  // 005F9D0E mov dword ptr [esp+0x84], 0x03
    if ((ua & ub) != 0) {  // 005F9D19 jz 0x005F9D2F
        c.eax = R32(c.esp + 0x14u);  // 005F9D1B mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFBFu;  // 005F9D1F and eax, 0xFFFFFFBF
        c.ecx = c.esp + 0x5Cu;  // 005F9D22 lea ecx, [esp+0x5C]
        W32(c.esp + 0x14u, c.eax);  // 005F9D26 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x005F9D2F);  // 005F9D2A call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_005F9D71;  // 005F9D31 jz 0x005F9D71
    if (c.esi >= R32(c.esp + 0x6Cu)) {  // 005F9D37 jb 0x005F9D51
        c.ecx = c.esi + 0x4u;  // 005F9D39 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 005F9D3C push ecx
        c.edx = c.esi + 0x1u;  // 005F9D3D lea edx, [esi+0x01]
        Push(c, c.edx);  // 005F9D40 push edx
        c.ecx = c.esp + 0x6Cu;  // 005F9D41 lea ecx, [esp+0x6C]
        CallAt(c, 0x00015A90, 0x005F9D4A);  // 005F9D45 call 0x00015A90
        c.eax = R32(c.esp + 0x64u);  // 005F9D4A mov eax, [esp+0x64]
        c.edi = c.eax + c.esi * 4;  // 005F9D4E lea edi, [eax+esi*4]
    }
    Push(c, c.ecx);  // 005F9D51 push ecx
    c.ecx = R32(c.edi);  // 005F9D52 mov ecx, [edi]
    c.eax = c.esp;  // 005F9D54 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 005F9D56 mov [esp+0x64], esp
    Push(c, 0x5B81C0u);  // 005F9D5A push 0x5B81C0
    Push(c, 0x0u);  // 005F9D5F push 0x00
    Push(c, 0x0u);  // 005F9D61 push 0x00
    Push(c, 0x0u);  // 005F9D63 push 0x00
    Push(c, 0x0u);  // 005F9D65 push 0x00
    W32(c.eax, c.ecx);  // 005F9D67 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x005F9D6E);  // 005F9D69 call 0x0011A910
loc_005F9D6E:
    c.esp = c.esp + 0x18u;  // 005F9D6E add esp, 0x18
loc_005F9D71:
    c.ecx = R32(c.esp + 0x78u);  // 005F9D71 mov ecx, [esp+0x78]
    c.esi = c.esi + 1u;  // 005F9D75 inc esi
    c.eax = 0u;  // 005F9D76 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005F9D7A setl al
    if (c.eax != 0) goto loc_005F9451;  // 005F9D7F jnz 0x005F9451
loc_005F9D85:
    c.ecx = R32(0x921EBCu);  // 005F9D85 mov ecx, [0x00921EBC]
    if (c.ecx != 0) {  // 005F9D8D jz 0x005F9D94
        c.ecx = c.ecx + 0x4u;  // 005F9D8F add ecx, 0x04
        goto loc_005F9D96;  // 005F9D92 jmp 0x005F9D96
    }
    c.ecx = 0u;  // 005F9D94 xor ecx, ecx
loc_005F9D96:
    c.edx = R32(c.ecx);  // 005F9D96 mov edx, [ecx]
    c.eax = 0xDF841F99u;  // 005F9D98 mov eax, 0xDF841F99
    Push(c, c.eax);  // 005F9D9D push eax
    Push(c, c.ecx);  // 005F9D9E push ecx
    c.eax = c.esp;  // 005F9D9F mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 005F9DA1 mov [esp+0x68], esp
    W32(c.eax, c.edx);  // 005F9DA5 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005F9DAC);  // 005F9DA7 call 0x0011E570
    c.edx = R32(c.esp + 0x74u);  // 005F9DAC mov edx, [esp+0x74]
    c.eax = 0u;  // 005F9DB0 xor eax, eax
    c.esp = c.esp + 0x8u;  // 005F9DB2 add esp, 0x08
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 005F9DB7 setnle al
    if (c.eax == 0) goto loc_005F9E48;  // 005F9DBC jz 0x005F9E48
    c.ebp = 0u;  // 005F9DC2 xor ebp, ebp
    c.esi = 0x1u;  // 005F9DC4 mov esi, 0x01
    c.esp = c.esp;  // 005F9DC9 lea esp, [esp]
loc_005F9DD0:
    c.eax = R32(c.esp + 0x6Cu);  // 005F9DD0 mov eax, [esp+0x6C]
    c.ebx = c.esi - 0x1u;  // 005F9DD4 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 005F9DD9 jnb 0x005F9DE4
        c.eax = R32(c.esp + 0x64u);  // 005F9DDB mov eax, [esp+0x64]
        c.edi = c.eax + c.ebp * 1;  // 005F9DDF lea edi, [eax+ebp*1]
        goto loc_005F9DF9;  // 005F9DE2 jmp 0x005F9DF9
    }
    c.ecx = c.esi + 0x3u;  // 005F9DE4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005F9DE7 push ecx
    Push(c, c.esi);  // 005F9DE8 push esi
    c.ecx = c.esp + 0x6Cu;  // 005F9DE9 lea ecx, [esp+0x6C]
    CallAt(c, 0x00015A90, 0x005F9DF2);  // 005F9DED call 0x00015A90
    c.edx = R32(c.esp + 0x64u);  // 005F9DF2 mov edx, [esp+0x64]
    c.edi = c.edx + c.ebp * 1;  // 005F9DF6 lea edi, [edx+ebp*1]
loc_005F9DF9:
    c.eax = c.edi;  // 005F9DF9 mov eax, edi
    c.eax = R32(c.eax);  // 005F9DFB mov eax, [eax]
    Push(c, c.eax);  // 005F9DFD push eax
    CallAt(c, R32(0x922220u), 0x005F9E04);  // 005F9DFE call [0x00922220]
    c.esp = c.esp + 0x4u;  // 005F9E04 add esp, 0x04
    if (c.eax != 0) {  // 005F9E09 jz 0x005F9E32
        if (c.ebx >= R32(c.esp + 0x6Cu)) {  // 005F9E0F jb 0x005F9E26
            c.eax = c.esi + 0x3u;  // 005F9E11 lea eax, [esi+0x03]
            Push(c, c.eax);  // 005F9E14 push eax
            Push(c, c.esi);  // 005F9E15 push esi
            c.ecx = c.esp + 0x6Cu;  // 005F9E16 lea ecx, [esp+0x6C]
            CallAt(c, 0x00015A90, 0x005F9E1F);  // 005F9E1A call 0x00015A90
            c.ecx = R32(c.esp + 0x64u);  // 005F9E1F mov ecx, [esp+0x64]
            c.edi = c.ecx + c.ebp * 1;  // 005F9E23 lea edi, [ecx+ebp*1]
        }
        c.edi = R32(c.edi);  // 005F9E26 mov edi, [edi]
        Push(c, c.edi);  // 005F9E28 push edi
        CallAt(c, R32(0x922540u), 0x005F9E2F);  // 005F9E29 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 005F9E2F add esp, 0x04
    }
    c.edi = R32(c.esp + 0x6Cu);  // 005F9E32 mov edi, [esp+0x6C]
    c.esi = c.esi + 1u;  // 005F9E36 inc esi
    c.eax = 0u;  // 005F9E37 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 005F9E39 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 005F9E3C lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 005F9E41 setl al
    if (c.eax != 0) goto loc_005F9DD0;  // 005F9E46 jnz 0x005F9DD0
loc_005F9E48:
    c.eax = R32(c.esp + 0x64u);  // 005F9E48 mov eax, [esp+0x64]
    ua = c.eax;
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 005F9E4E mov byte ptr [esp+0x84], 0x01
    if (ua != 0) {  // 005F9E56 jz 0x005F9E61
        Push(c, c.eax);  // 005F9E58 push eax
        CallAt(c, 0x002F5E10, 0x005F9E5E);  // 005F9E59 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005F9E5E add esp, 0x04
    }
    c.eax = R32(c.esp + 0x70u);  // 005F9E61 mov eax, [esp+0x70]
    ua = c.eax;
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 005F9E67 mov dword ptr [esp+0x84], 0xFFFFFFFF
    if (ua != 0) {  // 005F9E72 jz 0x005F9E7D
        Push(c, c.eax);  // 005F9E74 push eax
        CallAt(c, 0x002F5E10, 0x005F9E7A);  // 005F9E75 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005F9E7A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x7Cu);  // 005F9E7D mov ecx, [esp+0x7C]
    c.edi = Pop(c);  // 005F9E81 pop edi
    c.esi = Pop(c);  // 005F9E82 pop esi
    c.ebp = Pop(c);  // 005F9E83 pop ebp
    W32(c.fs_base, c.ecx);  // 005F9E84 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005F9E8B pop ebx
    c.esp = c.esp + 0x78u;  // 005F9E8C add esp, 0x78
    return Ret(c);  // 005F9E8F ret
}

// BroLvl_gela_LevelScript_gela_InternalMain_RunOn_6010A0 (006010A0): the texts r_znear, r_zfar, cg_night, artist, create_spline_files, gela_bunkers, gela_zone01, gela_zone02, gela_zone03, gela_zone04, gela_zone05, gela_zone06, gela_zone07, gela_town, gela_zone08, gela_zone09, gela_zone13, gela_zone14, gela_zone15, gela_zone16, gela_zone18, gela_zone19, gela_zone20, path_event03_shrimp_beach_0, path_event03_shrimp_beach_1, path_event03_shrimp_beach_2, path_event03_shrimp_beach_3, path_event03_shrimp_beach_4, path_event03_shrimp_beach_5, path_event03_shrimp_lci_docked, path_event01_dock_drones, path_event02_left_bunker_drones, path_event02_drone_beach_A0, path_event02_drone_beach_A1, path_event02_drone_beach_A2, path_event02_drone_beach_A3, path_event02_drone_beach_B0, path_event02_drone_beach_B1, path_event02_drone_beach_B2, path_event02_drone_beach_B3, path_event02_drone_beach_C0, path_event02_drone_beach_C1, path_event02_drone_beach_C2, path_event02_drone_beach_C3, path_event03_drone_beach_B0, path_event03_drone_beach_B1, path_event03_drone_beach_B2, path_event03_drone_beach_B3, path_event03_drone_beach_B4, path_event03_drone_beach_B5, path_event04_drone_kill_0, path_event04_drone_kill_1, path_event04_drone_kill_2, path_event05_ranger_pass0, path_event05_ranger_pass1, event10_drones_path1, event10_drones_path2, event10_drones_path3, event10_drones_path4, gela, ^3Spl files generated. Please restart and set spl_files to 0., checkpts_on, off, Water_Surf; calls BroLvl_gela_CallE30Setters, ScriptString_FromText, BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800, DynArray_ReserveString_PROLOGUE, ScriptString_SetText, DynArray_AssignString_KASSPASS, Array_ReleaseStrings, ScrCall_SendGameMessageBoldCStr_KASSPASS, ScrStringVector_Free_PROLOGUE, ScrValue_GetString22D8, ScriptString_Equals, ScriptString_Release, Bro__load_gmi__main, BroLvl_gela_SetupLevelTables, BroLvl_gela_SetupSquad, BroLvl_gela_SetupCheckpoints; the script interface's 0x9222E8, 0x922A08, 0x922A10, 0x922A14, 0x922A18, 0x922A1C, 0x922A20, 0x9222DC, 0x922928, 0x92216C; an SEH frame
void BroLvl_gela_LevelScript_gela_InternalMain_RunOn_6010A0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006010A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006010A6 push 0xFFFFFFFF
    Push(c, 0x352E59u);  // 006010A8 push 0x352E59
    Push(c, c.eax);  // 006010AD push eax
    W32(c.fs_base, c.esp);  // 006010AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006010B5 sub esp, 0x14
    Push(c, c.ebx);  // 006010B8 push ebx
    Push(c, c.esi);  // 006010B9 push esi
    Push(c, c.edi);  // 006010BA push edi
    Push(c, 0x6u);  // 006010BB push 0x06
    Push(c, 0x83C35Cu);  // 006010BD push 0x83C35C
    CallAt(c, R32(0x9222E8u), 0x006010C8);  // 006010C2 call [0x009222E8]
    Push(c, 0x3A98u);  // 006010C8 push 0x3A98
    Push(c, 0x83C34Cu);  // 006010CD push 0x83C34C
    CallAt(c, R32(0x9222E8u), 0x006010D8);  // 006010D2 call [0x009222E8]
    Push(c, 0x45FA0000u);  // 006010D8 push 0x45FA0000
    Push(c, 0x44160000u);  // 006010DD push 0x44160000
    CallAt(c, R32(0x922A08u), 0x006010E8);  // 006010E2 call [0x00922A08]
    Push(c, 0x3DB020C5u);  // 006010E8 push 0x3DB020C5
    Push(c, 0x3D408312u);  // 006010ED push 0x3D408312
    Push(c, 0x3D3020C5u);  // 006010F2 push 0x3D3020C5
    CallAt(c, R32(0x922A10u), 0x006010FD);  // 006010F7 call [0x00922A10]
    Push(c, 0x1u);  // 006010FD push 0x01
    Push(c, 0x839394u);  // 006010FF push 0x839394
    CallAt(c, R32(0x9222E8u), 0x0060110A);  // 00601104 call [0x009222E8]
    Push(c, 0x3F400000u);  // 0060110A push 0x3F400000
    CallAt(c, R32(0x922A14u), 0x00601115);  // 0060110F call [0x00922A14]
    Push(c, 0x3FC00000u);  // 00601115 push 0x3FC00000
    CallAt(c, R32(0x922A18u), 0x00601120);  // 0060111A call [0x00922A18]
    Push(c, 0x3F933333u);  // 00601120 push 0x3F933333
    CallAt(c, R32(0x922A1Cu), 0x0060112B);  // 00601125 call [0x00922A1C]
    Push(c, 0x6u);  // 0060112B push 0x06
    CallAt(c, R32(0x922A20u), 0x00601133);  // 0060112D call [0x00922A20]
    CallAt(c, 0x005BDC00, 0x00601138);  // 00601133 call 0x005BDC00
    Push(c, 0x7F4CC4u);  // 00601138 push 0x7F4CC4
    CallAt(c, R32(0x9222DCu), 0x00601143);  // 0060113D call [0x009222DC]
    c.esp = c.esp + 0x40u;  // 00601143 add esp, 0x40
    if (int32_t(c.eax) > 0) goto loc_00601CD0;  // 00601148 jnle 0x00601CD0
    Push(c, 0x802344u);  // 0060114E push 0x802344
    CallAt(c, R32(0x9222DCu), 0x00601159);  // 00601153 call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 00601159 add esp, 0x04
    if (c.eax != 0x1u) goto loc_006018BB;  // 0060115F jnz 0x006018BB
    Push(c, c.ecx);  // 00601165 push ecx
    c.ecx = c.esp;  // 00601166 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00601168 mov [esp+0x10], esp
    Push(c, 0x80A3B0u);  // 0060116C push 0x80A3B0
    CallAt(c, 0x0011EB50, 0x00601176);  // 00601171 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x0060117B);  // 00601176 call 0x005BD800
    c.ecx = c.esp;  // 0060117B mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0060117D mov [esp+0x10], esp
    Push(c, 0x80BBA0u);  // 00601181 push 0x80BBA0
    CallAt(c, 0x0011EB50, 0x0060118B);  // 00601186 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x00601190);  // 0060118B call 0x005BD800
    c.ecx = c.esp;  // 00601190 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00601192 mov [esp+0x10], esp
    Push(c, 0x80B920u);  // 00601196 push 0x80B920
    CallAt(c, 0x0011EB50, 0x006011A0);  // 0060119B call 0x0011EB50
    CallAt(c, 0x005BD800, 0x006011A5);  // 006011A0 call 0x005BD800
    c.ecx = c.esp;  // 006011A5 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006011A7 mov [esp+0x10], esp
    Push(c, 0x80BDA8u);  // 006011AB push 0x80BDA8
    CallAt(c, 0x0011EB50, 0x006011B5);  // 006011B0 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x006011BA);  // 006011B5 call 0x005BD800
    c.ecx = c.esp;  // 006011BA mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006011BC mov [esp+0x10], esp
    Push(c, 0x80BBACu);  // 006011C0 push 0x80BBAC
    CallAt(c, 0x0011EB50, 0x006011CA);  // 006011C5 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x006011CF);  // 006011CA call 0x005BD800
    c.ecx = c.esp;  // 006011CF mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006011D1 mov [esp+0x10], esp
    Push(c, 0x80BD9Cu);  // 006011D5 push 0x80BD9C
    CallAt(c, 0x0011EB50, 0x006011DF);  // 006011DA call 0x0011EB50
    CallAt(c, 0x005BD800, 0x006011E4);  // 006011DF call 0x005BD800
    c.ecx = c.esp;  // 006011E4 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006011E6 mov [esp+0x10], esp
    Push(c, 0x80BCE0u);  // 006011EA push 0x80BCE0
    CallAt(c, 0x0011EB50, 0x006011F4);  // 006011EF call 0x0011EB50
    CallAt(c, 0x005BD800, 0x006011F9);  // 006011F4 call 0x005BD800
    c.ecx = c.esp;  // 006011F9 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006011FB mov [esp+0x10], esp
    Push(c, 0x80BCD4u);  // 006011FF push 0x80BCD4
    CallAt(c, 0x0011EB50, 0x00601209);  // 00601204 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x0060120E);  // 00601209 call 0x005BD800
    c.ecx = c.esp;  // 0060120E mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00601210 mov [esp+0x10], esp
    Push(c, 0x80BE98u);  // 00601214 push 0x80BE98
    CallAt(c, 0x0011EB50, 0x0060121E);  // 00601219 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x00601223);  // 0060121E call 0x005BD800
    c.ecx = c.esp;  // 00601223 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00601225 mov [esp+0x10], esp
    Push(c, 0x808FC4u);  // 00601229 push 0x808FC4
    CallAt(c, 0x0011EB50, 0x00601233);  // 0060122E call 0x0011EB50
    CallAt(c, 0x005BD800, 0x00601238);  // 00601233 call 0x005BD800
    c.ecx = c.esp;  // 00601238 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0060123A mov [esp+0x10], esp
    Push(c, 0x8091F4u);  // 0060123E push 0x8091F4
    CallAt(c, 0x0011EB50, 0x00601248);  // 00601243 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x0060124D);  // 00601248 call 0x005BD800
    c.ecx = c.esp;  // 0060124D mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0060124F mov [esp+0x10], esp
    Push(c, 0x8091E8u);  // 00601253 push 0x8091E8
    CallAt(c, 0x0011EB50, 0x0060125D);  // 00601258 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x00601262);  // 0060125D call 0x005BD800
    c.ecx = c.esp;  // 00601262 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00601264 mov [esp+0x10], esp
    Push(c, 0x8092BCu);  // 00601268 push 0x8092BC
    CallAt(c, 0x0011EB50, 0x00601272);  // 0060126D call 0x0011EB50
    CallAt(c, 0x005BD800, 0x00601277);  // 00601272 call 0x005BD800
    c.ecx = c.esp;  // 00601277 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00601279 mov [esp+0x10], esp
    Push(c, 0x809218u);  // 0060127D push 0x809218
    CallAt(c, 0x0011EB50, 0x00601287);  // 00601282 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x0060128C);  // 00601287 call 0x005BD800
    c.ecx = c.esp;  // 0060128C mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0060128E mov [esp+0x10], esp
    Push(c, 0x8091DCu);  // 00601292 push 0x8091DC
    CallAt(c, 0x0011EB50, 0x0060129C);  // 00601297 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x006012A1);  // 0060129C call 0x005BD800
    c.ecx = c.esp;  // 006012A1 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006012A3 mov [esp+0x10], esp
    Push(c, 0x8091D0u);  // 006012A7 push 0x8091D0
    CallAt(c, 0x0011EB50, 0x006012B1);  // 006012AC call 0x0011EB50
    CallAt(c, 0x005BD800, 0x006012B6);  // 006012B1 call 0x005BD800
    c.ecx = c.esp;  // 006012B6 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006012B8 mov [esp+0x10], esp
    Push(c, 0x8092B0u);  // 006012BC push 0x8092B0
    CallAt(c, 0x0011EB50, 0x006012C6);  // 006012C1 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x006012CB);  // 006012C6 call 0x005BD800
    c.ecx = c.esp;  // 006012CB mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006012CD mov [esp+0x10], esp
    Push(c, 0x808AB0u);  // 006012D1 push 0x808AB0
    CallAt(c, 0x0011EB50, 0x006012DB);  // 006012D6 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x006012E0);  // 006012DB call 0x005BD800
    c.edi = 0u;  // 006012E0 xor edi, edi
    c.esp = c.esp + 0x4u;  // 006012E2 add esp, 0x04
    W32(c.esp + 0x14u, c.edi);  // 006012E5 mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 006012E9 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 006012ED mov [esp+0x1C], edi
    Push(c, 0x4u);  // 006012F1 push 0x04
    Push(c, 0x1u);  // 006012F3 push 0x01
    c.ecx = c.esp + 0x1Cu;  // 006012F5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.edi);  // 006012F9 mov [esp+0x30], edi
    CallAt(c, 0x0045C2E0, 0x00601302);  // 006012FD call 0x0045C2E0
    c.esi = R32(c.esp + 0x14u);  // 00601302 mov esi, [esp+0x14]
    Push(c, 0x80DDD8u);  // 00601306 push 0x80DDD8
    c.ecx = c.esi;  // 0060130B mov ecx, esi
    CallAt(c, 0x0011DD20, 0x00601312);  // 0060130D call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x1u) {  // 00601317 jnbe 0x0060132A
        Push(c, 0x5u);  // 00601319 push 0x05
        Push(c, 0x2u);  // 0060131B push 0x02
        c.ecx = c.esp + 0x1Cu;  // 0060131D lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00601326);  // 00601321 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00601326 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x4u;  // 0060132A lea ecx, [esi+0x04]
    Push(c, 0x80DDBCu);  // 0060132D push 0x80DDBC
    CallAt(c, 0x0011DD20, 0x00601337);  // 00601332 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x2u) {  // 0060133C jnbe 0x0060134F
        Push(c, 0x6u);  // 0060133E push 0x06
        Push(c, 0x3u);  // 00601340 push 0x03
        c.ecx = c.esp + 0x1Cu;  // 00601342 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0060134B);  // 00601346 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 0060134B mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x8u;  // 0060134F lea ecx, [esi+0x08]
    Push(c, 0x80DDA0u);  // 00601352 push 0x80DDA0
    CallAt(c, 0x0011DD20, 0x0060135C);  // 00601357 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x3u) {  // 00601361 jnbe 0x00601374
        Push(c, 0x7u);  // 00601363 push 0x07
        Push(c, 0x4u);  // 00601365 push 0x04
        c.ecx = c.esp + 0x1Cu;  // 00601367 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00601370);  // 0060136B call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00601370 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0xCu;  // 00601374 lea ecx, [esi+0x0C]
    Push(c, 0x80DD84u);  // 00601377 push 0x80DD84
    CallAt(c, 0x0011DD20, 0x00601381);  // 0060137C call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x4u) {  // 00601386 jnbe 0x00601399
        Push(c, 0x8u);  // 00601388 push 0x08
        Push(c, 0x5u);  // 0060138A push 0x05
        c.ecx = c.esp + 0x1Cu;  // 0060138C lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00601395);  // 00601390 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00601395 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x10u;  // 00601399 lea ecx, [esi+0x10]
    Push(c, 0x80DD68u);  // 0060139C push 0x80DD68
    CallAt(c, 0x0011DD20, 0x006013A6);  // 006013A1 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x5u) {  // 006013AB jnbe 0x006013BE
        Push(c, 0x9u);  // 006013AD push 0x09
        Push(c, 0x6u);  // 006013AF push 0x06
        c.ecx = c.esp + 0x1Cu;  // 006013B1 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x006013BA);  // 006013B5 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 006013BA mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x14u;  // 006013BE lea ecx, [esi+0x14]
    Push(c, 0x80DD4Cu);  // 006013C1 push 0x80DD4C
    CallAt(c, 0x0011DD20, 0x006013CB);  // 006013C6 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x6u) {  // 006013D0 jnbe 0x006013E3
        Push(c, 0xAu);  // 006013D2 push 0x0A
        Push(c, 0x7u);  // 006013D4 push 0x07
        c.ecx = c.esp + 0x1Cu;  // 006013D6 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x006013DF);  // 006013DA call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 006013DF mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x18u;  // 006013E3 lea ecx, [esi+0x18]
    Push(c, 0x808F68u);  // 006013E6 push 0x808F68
    CallAt(c, 0x0011DD20, 0x006013F0);  // 006013EB call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x7u) {  // 006013F5 jnbe 0x00601408
        Push(c, 0xBu);  // 006013F7 push 0x0B
        Push(c, 0x8u);  // 006013F9 push 0x08
        c.ecx = c.esp + 0x1Cu;  // 006013FB lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00601404);  // 006013FF call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00601404 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x1Cu;  // 00601408 lea ecx, [esi+0x1C]
    Push(c, 0x8093A4u);  // 0060140B push 0x8093A4
    CallAt(c, 0x0011DD20, 0x00601415);  // 00601410 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x8u) {  // 0060141A jnbe 0x0060142D
        Push(c, 0xCu);  // 0060141C push 0x0C
        Push(c, 0x9u);  // 0060141E push 0x09
        c.ecx = c.esp + 0x1Cu;  // 00601420 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00601429);  // 00601424 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00601429 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x20u;  // 0060142D lea ecx, [esi+0x20]
    Push(c, 0x80AA00u);  // 00601430 push 0x80AA00
    CallAt(c, 0x0011DD20, 0x0060143A);  // 00601435 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x9u) {  // 0060143F jnbe 0x00601452
        Push(c, 0xDu);  // 00601441 push 0x0D
        Push(c, 0xAu);  // 00601443 push 0x0A
        c.ecx = c.esp + 0x1Cu;  // 00601445 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0060144E);  // 00601449 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 0060144E mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x24u;  // 00601452 lea ecx, [esi+0x24]
    Push(c, 0x80DD30u);  // 00601455 push 0x80DD30
    CallAt(c, 0x0011DD20, 0x0060145F);  // 0060145A call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0xAu) {  // 00601464 jnbe 0x00601477
        Push(c, 0xEu);  // 00601466 push 0x0E
        Push(c, 0xBu);  // 00601468 push 0x0B
        c.ecx = c.esp + 0x1Cu;  // 0060146A lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00601473);  // 0060146E call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00601473 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x28u;  // 00601477 lea ecx, [esi+0x28]
    Push(c, 0x80DD14u);  // 0060147A push 0x80DD14
    CallAt(c, 0x0011DD20, 0x00601484);  // 0060147F call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0xBu) {  // 00601489 jnbe 0x0060149C
        Push(c, 0xFu);  // 0060148B push 0x0F
        Push(c, 0xCu);  // 0060148D push 0x0C
        c.ecx = c.esp + 0x1Cu;  // 0060148F lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00601498);  // 00601493 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00601498 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x2Cu;  // 0060149C lea ecx, [esi+0x2C]
    Push(c, 0x80DCF8u);  // 0060149F push 0x80DCF8
    CallAt(c, 0x0011DD20, 0x006014A9);  // 006014A4 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0xCu) {  // 006014AE jnbe 0x006014C1
        Push(c, 0x10u);  // 006014B0 push 0x10
        Push(c, 0xDu);  // 006014B2 push 0x0D
        c.ecx = c.esp + 0x1Cu;  // 006014B4 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x006014BD);  // 006014B8 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 006014BD mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x30u;  // 006014C1 lea ecx, [esi+0x30]
    Push(c, 0x80DCDCu);  // 006014C4 push 0x80DCDC
    CallAt(c, 0x0011DD20, 0x006014CE);  // 006014C9 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0xDu) {  // 006014D3 jnbe 0x006014E6
        Push(c, 0x11u);  // 006014D5 push 0x11
        Push(c, 0xEu);  // 006014D7 push 0x0E
        c.ecx = c.esp + 0x1Cu;  // 006014D9 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x006014E2);  // 006014DD call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 006014E2 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x34u;  // 006014E6 lea ecx, [esi+0x34]
    Push(c, 0x80DCC0u);  // 006014E9 push 0x80DCC0
    CallAt(c, 0x0011DD20, 0x006014F3);  // 006014EE call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0xEu) {  // 006014F8 jnbe 0x0060150B
        Push(c, 0x12u);  // 006014FA push 0x12
        Push(c, 0xFu);  // 006014FC push 0x0F
        c.ecx = c.esp + 0x1Cu;  // 006014FE lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00601507);  // 00601502 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00601507 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x38u;  // 0060150B lea ecx, [esi+0x38]
    Push(c, 0x80DCA4u);  // 0060150E push 0x80DCA4
    CallAt(c, 0x0011DD20, 0x00601518);  // 00601513 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0xFu) {  // 0060151D jnbe 0x00601530
        Push(c, 0x13u);  // 0060151F push 0x13
        Push(c, 0x10u);  // 00601521 push 0x10
        c.ecx = c.esp + 0x1Cu;  // 00601523 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0060152C);  // 00601527 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 0060152C mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x3Cu;  // 00601530 lea ecx, [esi+0x3C]
    Push(c, 0x80DC88u);  // 00601533 push 0x80DC88
    CallAt(c, 0x0011DD20, 0x0060153D);  // 00601538 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x10u) {  // 00601542 jnbe 0x00601555
        Push(c, 0x14u);  // 00601544 push 0x14
        Push(c, 0x11u);  // 00601546 push 0x11
        c.ecx = c.esp + 0x1Cu;  // 00601548 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00601551);  // 0060154C call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00601551 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x40u;  // 00601555 lea ecx, [esi+0x40]
    Push(c, 0x80DC6Cu);  // 00601558 push 0x80DC6C
    CallAt(c, 0x0011DD20, 0x00601562);  // 0060155D call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x11u) {  // 00601567 jnbe 0x0060157A
        Push(c, 0x15u);  // 00601569 push 0x15
        Push(c, 0x12u);  // 0060156B push 0x12
        c.ecx = c.esp + 0x1Cu;  // 0060156D lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00601576);  // 00601571 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00601576 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x44u;  // 0060157A lea ecx, [esi+0x44]
    Push(c, 0x80DC50u);  // 0060157D push 0x80DC50
    CallAt(c, 0x0011DD20, 0x00601587);  // 00601582 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x12u) {  // 0060158C jnbe 0x0060159F
        Push(c, 0x16u);  // 0060158E push 0x16
        Push(c, 0x13u);  // 00601590 push 0x13
        c.ecx = c.esp + 0x1Cu;  // 00601592 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0060159B);  // 00601596 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 0060159B mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x48u;  // 0060159F lea ecx, [esi+0x48]
    Push(c, 0x80DC34u);  // 006015A2 push 0x80DC34
    CallAt(c, 0x0011DD20, 0x006015AC);  // 006015A7 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x13u) {  // 006015B1 jnbe 0x006015C4
        Push(c, 0x17u);  // 006015B3 push 0x17
        Push(c, 0x14u);  // 006015B5 push 0x14
        c.ecx = c.esp + 0x1Cu;  // 006015B7 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x006015C0);  // 006015BB call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 006015C0 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x4Cu;  // 006015C4 lea ecx, [esi+0x4C]
    Push(c, 0x80DC18u);  // 006015C7 push 0x80DC18
    CallAt(c, 0x0011DD20, 0x006015D1);  // 006015CC call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x14u) {  // 006015D6 jnbe 0x006015E9
        Push(c, 0x18u);  // 006015D8 push 0x18
        Push(c, 0x15u);  // 006015DA push 0x15
        c.ecx = c.esp + 0x1Cu;  // 006015DC lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x006015E5);  // 006015E0 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 006015E5 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x50u;  // 006015E9 lea ecx, [esi+0x50]
    Push(c, 0x80DBFCu);  // 006015EC push 0x80DBFC
    CallAt(c, 0x0011DD20, 0x006015F6);  // 006015F1 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x15u) {  // 006015FB jnbe 0x0060160E
        Push(c, 0x19u);  // 006015FD push 0x19
        Push(c, 0x16u);  // 006015FF push 0x16
        c.ecx = c.esp + 0x1Cu;  // 00601601 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0060160A);  // 00601605 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 0060160A mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x54u;  // 0060160E lea ecx, [esi+0x54]
    Push(c, 0x80DBE0u);  // 00601611 push 0x80DBE0
    CallAt(c, 0x0011DD20, 0x0060161B);  // 00601616 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x16u) {  // 00601620 jnbe 0x00601633
        Push(c, 0x1Au);  // 00601622 push 0x1A
        Push(c, 0x17u);  // 00601624 push 0x17
        c.ecx = c.esp + 0x1Cu;  // 00601626 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0060162F);  // 0060162A call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 0060162F mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x58u;  // 00601633 lea ecx, [esi+0x58]
    Push(c, 0x80DBC4u);  // 00601636 push 0x80DBC4
    CallAt(c, 0x0011DD20, 0x00601640);  // 0060163B call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x17u) {  // 00601645 jnbe 0x00601658
        Push(c, 0x1Bu);  // 00601647 push 0x1B
        Push(c, 0x18u);  // 00601649 push 0x18
        c.ecx = c.esp + 0x1Cu;  // 0060164B lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00601654);  // 0060164F call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00601654 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x5Cu;  // 00601658 lea ecx, [esi+0x5C]
    Push(c, 0x80DBA8u);  // 0060165B push 0x80DBA8
    CallAt(c, 0x0011DD20, 0x00601665);  // 00601660 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x18u) {  // 0060166A jnbe 0x0060167D
        Push(c, 0x1Cu);  // 0060166C push 0x1C
        Push(c, 0x19u);  // 0060166E push 0x19
        c.ecx = c.esp + 0x1Cu;  // 00601670 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00601679);  // 00601674 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00601679 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x60u;  // 0060167D lea ecx, [esi+0x60]
    Push(c, 0x80DB8Cu);  // 00601680 push 0x80DB8C
    CallAt(c, 0x0011DD20, 0x0060168A);  // 00601685 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x19u) {  // 0060168F jnbe 0x006016A2
        Push(c, 0x1Du);  // 00601691 push 0x1D
        Push(c, 0x1Au);  // 00601693 push 0x1A
        c.ecx = c.esp + 0x1Cu;  // 00601695 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0060169E);  // 00601699 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 0060169E mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x64u;  // 006016A2 lea ecx, [esi+0x64]
    Push(c, 0x80DB70u);  // 006016A5 push 0x80DB70
    CallAt(c, 0x0011DD20, 0x006016AF);  // 006016AA call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x1Au) {  // 006016B4 jnbe 0x006016C7
        Push(c, 0x1Eu);  // 006016B6 push 0x1E
        Push(c, 0x1Bu);  // 006016B8 push 0x1B
        c.ecx = c.esp + 0x1Cu;  // 006016BA lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x006016C3);  // 006016BE call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 006016C3 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x68u;  // 006016C7 lea ecx, [esi+0x68]
    Push(c, 0x80DB54u);  // 006016CA push 0x80DB54
    CallAt(c, 0x0011DD20, 0x006016D4);  // 006016CF call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x1Bu) {  // 006016D9 jnbe 0x006016EC
        Push(c, 0x1Fu);  // 006016DB push 0x1F
        Push(c, 0x1Cu);  // 006016DD push 0x1C
        c.ecx = c.esp + 0x1Cu;  // 006016DF lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x006016E8);  // 006016E3 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 006016E8 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x6Cu;  // 006016EC lea ecx, [esi+0x6C]
    Push(c, 0x80DB38u);  // 006016EF push 0x80DB38
    CallAt(c, 0x0011DD20, 0x006016F9);  // 006016F4 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x1Cu) {  // 006016FE jnbe 0x00601711
        Push(c, 0x20u);  // 00601700 push 0x20
        Push(c, 0x1Du);  // 00601702 push 0x1D
        c.ecx = c.esp + 0x1Cu;  // 00601704 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0060170D);  // 00601708 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 0060170D mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x70u;  // 00601711 lea ecx, [esi+0x70]
    Push(c, 0x80DB1Cu);  // 00601714 push 0x80DB1C
    CallAt(c, 0x0011DD20, 0x0060171E);  // 00601719 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x1Du) {  // 00601723 jnbe 0x00601736
        Push(c, 0x21u);  // 00601725 push 0x21
        Push(c, 0x1Eu);  // 00601727 push 0x1E
        c.ecx = c.esp + 0x1Cu;  // 00601729 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00601732);  // 0060172D call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00601732 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x74u;  // 00601736 lea ecx, [esi+0x74]
    Push(c, 0x80DB00u);  // 00601739 push 0x80DB00
    CallAt(c, 0x0011DD20, 0x00601743);  // 0060173E call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x1Eu) {  // 00601748 jnbe 0x0060175B
        Push(c, 0x22u);  // 0060174A push 0x22
        Push(c, 0x1Fu);  // 0060174C push 0x1F
        c.ecx = c.esp + 0x1Cu;  // 0060174E lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00601757);  // 00601752 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 00601757 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x78u;  // 0060175B lea ecx, [esi+0x78]
    Push(c, 0x80DAE4u);  // 0060175E push 0x80DAE4
    CallAt(c, 0x0011DD20, 0x00601768);  // 00601763 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x1Fu) {  // 0060176D jnbe 0x00601780
        Push(c, 0x23u);  // 0060176F push 0x23
        Push(c, 0x20u);  // 00601771 push 0x20
        c.ecx = c.esp + 0x1Cu;  // 00601773 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0060177C);  // 00601777 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 0060177C mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x7Cu;  // 00601780 lea ecx, [esi+0x7C]
    Push(c, 0x80DAC8u);  // 00601783 push 0x80DAC8
    CallAt(c, 0x0011DD20, 0x0060178D);  // 00601788 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x20u) {  // 00601792 jnbe 0x006017A5
        Push(c, 0x24u);  // 00601794 push 0x24
        Push(c, 0x21u);  // 00601796 push 0x21
        c.ecx = c.esp + 0x1Cu;  // 00601798 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x006017A1);  // 0060179C call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 006017A1 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x80u;  // 006017A5 lea ecx, [esi+0x80]
    Push(c, 0x80DAB0u);  // 006017AB push 0x80DAB0
    CallAt(c, 0x0011DD20, 0x006017B5);  // 006017B0 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x21u) {  // 006017BA jnbe 0x006017CD
        Push(c, 0x25u);  // 006017BC push 0x25
        Push(c, 0x22u);  // 006017BE push 0x22
        c.ecx = c.esp + 0x1Cu;  // 006017C0 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x006017C9);  // 006017C4 call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 006017C9 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x84u;  // 006017CD lea ecx, [esi+0x84]
    Push(c, 0x80DA98u);  // 006017D3 push 0x80DA98
    CallAt(c, 0x0011DD20, 0x006017DD);  // 006017D8 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x22u) {  // 006017E2 jnbe 0x006017F5
        Push(c, 0x26u);  // 006017E4 push 0x26
        Push(c, 0x23u);  // 006017E6 push 0x23
        c.ecx = c.esp + 0x1Cu;  // 006017E8 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x006017F1);  // 006017EC call 0x0045C2E0
        c.esi = R32(c.esp + 0x14u);  // 006017F1 mov esi, [esp+0x14]
    }
    c.ecx = c.esi + 0x88u;  // 006017F5 lea ecx, [esi+0x88]
    Push(c, 0x80DA80u);  // 006017FB push 0x80DA80
    CallAt(c, 0x0011DD20, 0x00601805);  // 00601800 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) > 0x23u) {  // 0060180A jbe 0x00601814
        c.ecx = c.esi + 0x8Cu;  // 0060180C lea ecx, [esi+0x8C]
        goto loc_0060182B;  // 00601812 jmp 0x0060182B
    }
    Push(c, 0x27u);  // 00601814 push 0x27
    Push(c, 0x24u);  // 00601816 push 0x24
    c.ecx = c.esp + 0x1Cu;  // 00601818 lea ecx, [esp+0x1C]
    CallAt(c, 0x0045C2E0, 0x00601821);  // 0060181C call 0x0045C2E0
    c.ecx = R32(c.esp + 0x14u);  // 00601821 mov ecx, [esp+0x14]
    c.ecx = c.ecx + 0x8Cu;  // 00601825 add ecx, 0x8C
loc_0060182B:
    Push(c, 0x80DA68u);  // 0060182B push 0x80DA68
    CallAt(c, 0x0011DD20, 0x00601835);  // 00601830 call 0x0011DD20
    c.eax = R32(0x921EBCu);  // 00601835 mov eax, [0x00921EBC]
    if (c.eax != c.edi) {  // 0060183C jz 0x00601843
        c.esi = c.eax + 0x4u;  // 0060183E lea esi, [eax+0x04]
        goto loc_00601845;  // 00601841 jmp 0x00601845
    }
    c.esi = 0u;  // 00601843 xor esi, esi
loc_00601845:
    Push(c, c.ecx);  // 00601845 push ecx
    c.ecx = c.esp;  // 00601846 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00601848 mov [esp+0x10], esp
    Push(c, 0x82BC34u);  // 0060184C push 0x82BC34
    CallAt(c, 0x0011EB50, 0x00601856);  // 00601851 call 0x0011EB50
    c.esp = c.esp - 0xCu;  // 00601856 sub esp, 0x0C
    c.ecx = c.esp;  // 00601859 mov ecx, esp
    c.eax = c.esp + 0x24u;  // 0060185B lea eax, [esp+0x24]
    W32(c.esp + 0x20u, c.esp);  // 0060185F mov [esp+0x20], esp
    Push(c, c.eax);  // 00601863 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00601864 mov byte ptr [esp+0x3C], 0x01
    W32(c.ecx, c.edi);  // 00601869 mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 0060186B mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 0060186E mov [ecx+0x08], edi
    CallAt(c, 0x0052D4A0, 0x00601876);  // 00601871 call 0x0052D4A0
    Push(c, c.ecx);  // 00601876 push ecx
    c.ecx = R32(c.esi);  // 00601877 mov ecx, [esi]
    c.eax = c.esp;  // 00601879 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0060187B mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0060187F mov [eax], ecx
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 00601881 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x00135FB0, 0x0060188B);  // 00601886 call 0x00135FB0
    Push(c, 0x8022F4u);  // 0060188B push 0x8022F4
    CallAt(c, 0x0052CD50, 0x00601895);  // 00601890 call 0x0052CD50
    c.esp = c.esp + 0x18u;  // 00601895 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00601898 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0060189C mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0045C9C0, 0x006018A9);  // 006018A4 call 0x0045C9C0
    c.ecx = R32(c.esp + 0x20u);  // 006018A9 mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 006018AD mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 006018B4 pop edi
    c.esi = Pop(c);  // 006018B5 pop esi
    c.ebx = Pop(c);  // 006018B6 pop ebx
    c.esp = c.esp + 0x20u;  // 006018B7 add esp, 0x20
    return Ret(c);  // 006018BA ret
loc_006018BB:
    c.edx = R32(0x921EBCu);  // 006018BB mov edx, [0x00921EBC]
    c.eax = c.esp + 0xCu;  // 006018C1 lea eax, [esp+0x0C]
    Push(c, 0x80DA5Cu);  // 006018C5 push 0x80DA5C
    Push(c, c.eax);  // 006018CA push eax
    W8(c.edx + 0x868u, uint8_t(0x0u));  // 006018CB mov byte ptr [edx+0x868], 0x00
    CallAt(c, 0x0011A6B0, 0x006018D7);  // 006018D2 call 0x0011A6B0
    Push(c, 0x80DA58u);  // 006018D7 push 0x80DA58
    Push(c, c.eax);  // 006018DC push eax
    W32(c.esp + 0x38u, 0x2u);  // 006018DD mov dword ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D7C0, 0x006018EA);  // 006018E5 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006018EA add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006018ED lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006018F1 mov bl, al
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006018F3 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00601900);  // 006018FB call 0x0011D640
    c.edx = R32(0x921EBCu);  // 00601900 mov edx, [0x00921EBC]
    SetLow8(c.ecx, ((c.ebx & 0xFF) == 0) ? 1u : 0u);  // 00601908 setz cl
    W8(c.edx + 0x8C0u, uint8_t((c.ecx & 0xFF)));  // 0060190B mov byte ptr [edx+0x8C0], cl
    c.ecx = R32(0x921EBCu);  // 00601911 mov ecx, [0x00921EBC]
    Push(c, 0x80DA4Cu);  // 00601917 push 0x80DA4C
    c.ecx = c.ecx + 0x898u;  // 0060191C add ecx, 0x898
    CallAt(c, 0x0011DD20, 0x00601927);  // 00601922 call 0x0011DD20
    c.eax = R32(0x921EBCu);  // 00601927 mov eax, [0x00921EBC]
    LoadSS(c, 0, R32(0x83EB20u));  // 0060192C movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax + 0x5ACu, c.xmm[0].u[0]);  // 00601934 movss [eax+0x5AC], xmm0
    CallAt(c, 0x00148D10, 0x00601941);  // 0060193C call 0x00148D10
    c.ecx = R32(0x921EBCu);  // 00601941 mov ecx, [0x00921EBC]
    W32(c.ecx + 0x5A8u, 0x28u);  // 00601947 mov dword ptr [ecx+0x5A8], 0x28
    c.edx = R32(0x921EBCu);  // 00601951 mov edx, [0x00921EBC]
    W32(c.edx + 0x188u, 0x1u);  // 00601957 mov dword ptr [edx+0x188], 0x01
    CallAt(c, 0x005F66B0, 0x00601966);  // 00601961 call 0x005F66B0
    CallAt(c, 0x005C6F30, 0x0060196B);  // 00601966 call 0x005C6F30
    c.eax = R32(0x921EBCu);  // 0060196B mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 00601972 jz 0x00601979
        c.eax = c.eax + 0x4u;  // 00601974 add eax, 0x04
        goto loc_0060197B;  // 00601977 jmp 0x0060197B
    }
    c.eax = 0u;  // 00601979 xor eax, eax
loc_0060197B:
    c.esi = R32(c.eax);  // 0060197B mov esi, [eax]
    Push(c, 0xCu);  // 0060197D push 0x0C
    CallAt(c, R32(0x922928u), 0x00601985);  // 0060197F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00601985 add esp, 0x04
    if (c.eax != 0) {  // 0060198A jz 0x0060199E
        W32(c.eax, 0x7F5BA0u);  // 0060198C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C76D0u);  // 00601992 mov dword ptr [eax+0x04], 0x5C76D0
        W32(c.eax + 0x8u, c.esi);  // 00601999 mov [eax+0x08], esi
        goto loc_006019A0;  // 0060199C jmp 0x006019A0
    }
    c.eax = 0u;  // 0060199E xor eax, eax
loc_006019A0:
    Push(c, 0x0u);  // 006019A0 push 0x00
    Push(c, c.eax);  // 006019A2 push eax
    Push(c, c.esi);  // 006019A3 push esi
    Push(c, 0x0u);  // 006019A4 push 0x00
    Push(c, 0x0u);  // 006019A6 push 0x00
    Push(c, 0x0u);  // 006019A8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006019B0);  // 006019AA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006019B0 add esp, 0x18
    CallAt(c, 0x005FFF70, 0x006019B8);  // 006019B3 call 0x005FFF70
    c.eax = R32(0x921EBCu);  // 006019B8 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 006019BF jz 0x006019C6
        c.eax = c.eax + 0x4u;  // 006019C1 add eax, 0x04
        goto loc_006019C8;  // 006019C4 jmp 0x006019C8
    }
    c.eax = 0u;  // 006019C6 xor eax, eax
loc_006019C8:
    c.esi = R32(c.eax);  // 006019C8 mov esi, [eax]
    Push(c, 0xCu);  // 006019CA push 0x0C
    CallAt(c, R32(0x922928u), 0x006019D2);  // 006019CC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006019D2 add esp, 0x04
    if (c.eax != 0) {  // 006019D7 jz 0x006019EB
        W32(c.eax, 0x7F5BA0u);  // 006019D9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5FFCE0u);  // 006019DF mov dword ptr [eax+0x04], 0x5FFCE0
        W32(c.eax + 0x8u, c.esi);  // 006019E6 mov [eax+0x08], esi
        goto loc_006019ED;  // 006019E9 jmp 0x006019ED
    }
    c.eax = 0u;  // 006019EB xor eax, eax
loc_006019ED:
    Push(c, 0x0u);  // 006019ED push 0x00
    Push(c, c.eax);  // 006019EF push eax
    Push(c, c.esi);  // 006019F0 push esi
    Push(c, 0x0u);  // 006019F1 push 0x00
    Push(c, 0x0u);  // 006019F3 push 0x00
    Push(c, 0x0u);  // 006019F5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006019FD);  // 006019F7 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 006019FD mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 00601A02 add esp, 0x18
    if (c.eax != 0) {  // 00601A07 jz 0x00601A0E
        c.eax = c.eax + 0x4u;  // 00601A09 add eax, 0x04
        goto loc_00601A10;  // 00601A0C jmp 0x00601A10
    }
    c.eax = 0u;  // 00601A0E xor eax, eax
loc_00601A10:
    c.esi = R32(c.eax);  // 00601A10 mov esi, [eax]
    Push(c, 0xCu);  // 00601A12 push 0x0C
    CallAt(c, R32(0x922928u), 0x00601A1A);  // 00601A14 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00601A1A add esp, 0x04
    if (c.eax != 0) {  // 00601A1F jz 0x00601A33
        W32(c.eax, 0x7F5BA0u);  // 00601A21 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5FFE40u);  // 00601A27 mov dword ptr [eax+0x04], 0x5FFE40
        W32(c.eax + 0x8u, c.esi);  // 00601A2E mov [eax+0x08], esi
        goto loc_00601A35;  // 00601A31 jmp 0x00601A35
    }
    c.eax = 0u;  // 00601A33 xor eax, eax
loc_00601A35:
    Push(c, 0x0u);  // 00601A35 push 0x00
    Push(c, c.eax);  // 00601A37 push eax
    Push(c, c.esi);  // 00601A38 push esi
    Push(c, 0x0u);  // 00601A39 push 0x00
    Push(c, 0x0u);  // 00601A3B push 0x00
    Push(c, 0x0u);  // 00601A3D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00601A45);  // 00601A3F call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 00601A45 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 00601A4A add esp, 0x18
    if (c.eax != 0) {  // 00601A4F jz 0x00601A56
        c.eax = c.eax + 0x4u;  // 00601A51 add eax, 0x04
        goto loc_00601A58;  // 00601A54 jmp 0x00601A58
    }
    c.eax = 0u;  // 00601A56 xor eax, eax
loc_00601A58:
    c.esi = R32(c.eax);  // 00601A58 mov esi, [eax]
    Push(c, 0xCu);  // 00601A5A push 0x0C
    CallAt(c, R32(0x922928u), 0x00601A62);  // 00601A5C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00601A62 add esp, 0x04
    if (c.eax != 0) {  // 00601A67 jz 0x00601A7B
        W32(c.eax, 0x7F5BA0u);  // 00601A69 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5EA000u);  // 00601A6F mov dword ptr [eax+0x04], 0x5EA000
        W32(c.eax + 0x8u, c.esi);  // 00601A76 mov [eax+0x08], esi
        goto loc_00601A7D;  // 00601A79 jmp 0x00601A7D
    }
    c.eax = 0u;  // 00601A7B xor eax, eax
loc_00601A7D:
    Push(c, 0x0u);  // 00601A7D push 0x00
    Push(c, c.eax);  // 00601A7F push eax
    Push(c, c.esi);  // 00601A80 push esi
    Push(c, 0x0u);  // 00601A81 push 0x00
    Push(c, 0x0u);  // 00601A83 push 0x00
    Push(c, 0x0u);  // 00601A85 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00601A8D);  // 00601A87 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 00601A8D mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 00601A92 add esp, 0x18
    if (c.eax != 0) {  // 00601A97 jz 0x00601A9E
        c.eax = c.eax + 0x4u;  // 00601A99 add eax, 0x04
        goto loc_00601AA0;  // 00601A9C jmp 0x00601AA0
    }
    c.eax = 0u;  // 00601A9E xor eax, eax
loc_00601AA0:
    c.esi = R32(c.eax);  // 00601AA0 mov esi, [eax]
    Push(c, 0xCu);  // 00601AA2 push 0x0C
    CallAt(c, R32(0x922928u), 0x00601AAA);  // 00601AA4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00601AAA add esp, 0x04
    if (c.eax != 0) {  // 00601AAF jz 0x00601AC3
        W32(c.eax, 0x7F5BA0u);  // 00601AB1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5FAE70u);  // 00601AB7 mov dword ptr [eax+0x04], 0x5FAE70
        W32(c.eax + 0x8u, c.esi);  // 00601ABE mov [eax+0x08], esi
        goto loc_00601AC5;  // 00601AC1 jmp 0x00601AC5
    }
    c.eax = 0u;  // 00601AC3 xor eax, eax
loc_00601AC5:
    Push(c, 0x0u);  // 00601AC5 push 0x00
    Push(c, c.eax);  // 00601AC7 push eax
    Push(c, c.esi);  // 00601AC8 push esi
    Push(c, 0x0u);  // 00601AC9 push 0x00
    Push(c, 0x0u);  // 00601ACB push 0x00
    Push(c, 0x0u);  // 00601ACD push 0x00
    CallAt(c, R32(0x92216Cu), 0x00601AD5);  // 00601ACF call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 00601AD5 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 00601ADA add esp, 0x18
    if (c.eax != 0) {  // 00601ADF jz 0x00601AE6
        c.eax = c.eax + 0x4u;  // 00601AE1 add eax, 0x04
        goto loc_00601AE8;  // 00601AE4 jmp 0x00601AE8
    }
    c.eax = 0u;  // 00601AE6 xor eax, eax
loc_00601AE8:
    c.esi = R32(c.eax);  // 00601AE8 mov esi, [eax]
    Push(c, 0xCu);  // 00601AEA push 0x0C
    CallAt(c, R32(0x922928u), 0x00601AF2);  // 00601AEC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00601AF2 add esp, 0x04
    if (c.eax != 0) {  // 00601AF7 jz 0x00601B0B
        W32(c.eax, 0x7F5BA0u);  // 00601AF9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E4F80u);  // 00601AFF mov dword ptr [eax+0x04], 0x5E4F80
        W32(c.eax + 0x8u, c.esi);  // 00601B06 mov [eax+0x08], esi
        goto loc_00601B0D;  // 00601B09 jmp 0x00601B0D
    }
    c.eax = 0u;  // 00601B0B xor eax, eax
loc_00601B0D:
    Push(c, 0x0u);  // 00601B0D push 0x00
    Push(c, c.eax);  // 00601B0F push eax
    Push(c, c.esi);  // 00601B10 push esi
    Push(c, 0x0u);  // 00601B11 push 0x00
    Push(c, 0x0u);  // 00601B13 push 0x00
    Push(c, 0x0u);  // 00601B15 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00601B1D);  // 00601B17 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 00601B1D mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 00601B22 add esp, 0x18
    if (c.eax != 0) {  // 00601B27 jz 0x00601B2E
        c.eax = c.eax + 0x4u;  // 00601B29 add eax, 0x04
        goto loc_00601B30;  // 00601B2C jmp 0x00601B30
    }
    c.eax = 0u;  // 00601B2E xor eax, eax
loc_00601B30:
    c.esi = R32(c.eax);  // 00601B30 mov esi, [eax]
    Push(c, 0xCu);  // 00601B32 push 0x0C
    CallAt(c, R32(0x922928u), 0x00601B3A);  // 00601B34 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00601B3A add esp, 0x04
    if (c.eax != 0) {  // 00601B3F jz 0x00601B53
        W32(c.eax, 0x7F5BA0u);  // 00601B41 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E05E0u);  // 00601B47 mov dword ptr [eax+0x04], 0x5E05E0
        W32(c.eax + 0x8u, c.esi);  // 00601B4E mov [eax+0x08], esi
        goto loc_00601B55;  // 00601B51 jmp 0x00601B55
    }
    c.eax = 0u;  // 00601B53 xor eax, eax
loc_00601B55:
    Push(c, 0x0u);  // 00601B55 push 0x00
    Push(c, c.eax);  // 00601B57 push eax
    Push(c, c.esi);  // 00601B58 push esi
    Push(c, 0x0u);  // 00601B59 push 0x00
    Push(c, 0x0u);  // 00601B5B push 0x00
    Push(c, 0x0u);  // 00601B5D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00601B65);  // 00601B5F call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 00601B65 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 00601B6A add esp, 0x18
    if (c.eax != 0) {  // 00601B6F jz 0x00601B76
        c.eax = c.eax + 0x4u;  // 00601B71 add eax, 0x04
        goto loc_00601B78;  // 00601B74 jmp 0x00601B78
    }
    c.eax = 0u;  // 00601B76 xor eax, eax
loc_00601B78:
    c.esi = R32(c.eax);  // 00601B78 mov esi, [eax]
    Push(c, 0xCu);  // 00601B7A push 0x0C
    CallAt(c, R32(0x922928u), 0x00601B82);  // 00601B7C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00601B82 add esp, 0x04
    if (c.eax != 0) {  // 00601B87 jz 0x00601B9B
        W32(c.eax, 0x7F5BA0u);  // 00601B89 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5FDA30u);  // 00601B8F mov dword ptr [eax+0x04], 0x5FDA30
        W32(c.eax + 0x8u, c.esi);  // 00601B96 mov [eax+0x08], esi
        goto loc_00601B9D;  // 00601B99 jmp 0x00601B9D
    }
    c.eax = 0u;  // 00601B9B xor eax, eax
loc_00601B9D:
    Push(c, 0x0u);  // 00601B9D push 0x00
    Push(c, c.eax);  // 00601B9F push eax
    Push(c, c.esi);  // 00601BA0 push esi
    Push(c, 0x0u);  // 00601BA1 push 0x00
    Push(c, 0x0u);  // 00601BA3 push 0x00
    Push(c, 0x0u);  // 00601BA5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00601BAD);  // 00601BA7 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 00601BAD mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 00601BB2 add esp, 0x18
    if (c.eax != 0) {  // 00601BB7 jz 0x00601BBE
        c.eax = c.eax + 0x4u;  // 00601BB9 add eax, 0x04
        goto loc_00601BC0;  // 00601BBC jmp 0x00601BC0
    }
    c.eax = 0u;  // 00601BBE xor eax, eax
loc_00601BC0:
    c.esi = R32(c.eax);  // 00601BC0 mov esi, [eax]
    Push(c, 0xCu);  // 00601BC2 push 0x0C
    CallAt(c, R32(0x922928u), 0x00601BCA);  // 00601BC4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00601BCA add esp, 0x04
    if (c.eax != 0) {  // 00601BCF jz 0x00601BE3
        W32(c.eax, 0x7F5BA0u);  // 00601BD1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5FE110u);  // 00601BD7 mov dword ptr [eax+0x04], 0x5FE110
        W32(c.eax + 0x8u, c.esi);  // 00601BDE mov [eax+0x08], esi
        goto loc_00601BE5;  // 00601BE1 jmp 0x00601BE5
    }
    c.eax = 0u;  // 00601BE3 xor eax, eax
loc_00601BE5:
    Push(c, 0x0u);  // 00601BE5 push 0x00
    Push(c, c.eax);  // 00601BE7 push eax
    Push(c, c.esi);  // 00601BE8 push esi
    Push(c, 0x0u);  // 00601BE9 push 0x00
    Push(c, 0x0u);  // 00601BEB push 0x00
    Push(c, 0x0u);  // 00601BED push 0x00
    CallAt(c, R32(0x92216Cu), 0x00601BF5);  // 00601BEF call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 00601BF5 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 00601BFA add esp, 0x18
    if (c.eax != 0) {  // 00601BFF jz 0x00601C06
        c.eax = c.eax + 0x4u;  // 00601C01 add eax, 0x04
        goto loc_00601C08;  // 00601C04 jmp 0x00601C08
    }
    c.eax = 0u;  // 00601C06 xor eax, eax
loc_00601C08:
    c.esi = R32(c.eax);  // 00601C08 mov esi, [eax]
    Push(c, 0xCu);  // 00601C0A push 0x0C
    CallAt(c, R32(0x922928u), 0x00601C12);  // 00601C0C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00601C12 add esp, 0x04
    if (c.eax != 0) {  // 00601C17 jz 0x00601C2B
        W32(c.eax, 0x7F5BA0u);  // 00601C19 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5FB560u);  // 00601C1F mov dword ptr [eax+0x04], 0x5FB560
        W32(c.eax + 0x8u, c.esi);  // 00601C26 mov [eax+0x08], esi
        goto loc_00601C2D;  // 00601C29 jmp 0x00601C2D
    }
    c.eax = 0u;  // 00601C2B xor eax, eax
loc_00601C2D:
    Push(c, 0x0u);  // 00601C2D push 0x00
    Push(c, c.eax);  // 00601C2F push eax
    Push(c, c.esi);  // 00601C30 push esi
    Push(c, 0x0u);  // 00601C31 push 0x00
    Push(c, 0x0u);  // 00601C33 push 0x00
    Push(c, 0x0u);  // 00601C35 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00601C3D);  // 00601C37 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 00601C3D mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 00601C42 add esp, 0x18
    if (c.eax != 0) {  // 00601C47 jz 0x00601C4E
        c.eax = c.eax + 0x4u;  // 00601C49 add eax, 0x04
        goto loc_00601C50;  // 00601C4C jmp 0x00601C50
    }
    c.eax = 0u;  // 00601C4E xor eax, eax
loc_00601C50:
    c.esi = R32(c.eax);  // 00601C50 mov esi, [eax]
    Push(c, 0xCu);  // 00601C52 push 0x0C
    CallAt(c, R32(0x922928u), 0x00601C5A);  // 00601C54 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00601C5A add esp, 0x04
    if (c.eax != 0) {  // 00601C5F jz 0x00601C73
        W32(c.eax, 0x7F5BA0u);  // 00601C61 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5FBA30u);  // 00601C67 mov dword ptr [eax+0x04], 0x5FBA30
        W32(c.eax + 0x8u, c.esi);  // 00601C6E mov [eax+0x08], esi
        goto loc_00601C75;  // 00601C71 jmp 0x00601C75
    }
    c.eax = 0u;  // 00601C73 xor eax, eax
loc_00601C75:
    Push(c, 0x0u);  // 00601C75 push 0x00
    Push(c, c.eax);  // 00601C77 push eax
    Push(c, c.esi);  // 00601C78 push esi
    Push(c, 0x0u);  // 00601C79 push 0x00
    Push(c, 0x0u);  // 00601C7B push 0x00
    Push(c, 0x0u);  // 00601C7D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00601C85);  // 00601C7F call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 00601C85 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 00601C8A add esp, 0x18
    if (c.eax != 0) {  // 00601C8F jz 0x00601C96
        c.eax = c.eax + 0x4u;  // 00601C91 add eax, 0x04
        goto loc_00601C98;  // 00601C94 jmp 0x00601C98
    }
    c.eax = 0u;  // 00601C96 xor eax, eax
loc_00601C98:
    c.esi = R32(c.eax);  // 00601C98 mov esi, [eax]
    Push(c, 0xCu);  // 00601C9A push 0x0C
    CallAt(c, R32(0x922928u), 0x00601CA2);  // 00601C9C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00601CA2 add esp, 0x04
    if (c.eax != 0) {  // 00601CA7 jz 0x00601CBB
        W32(c.eax, 0x7F5BA0u);  // 00601CA9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5FA3E0u);  // 00601CAF mov dword ptr [eax+0x04], 0x5FA3E0
        W32(c.eax + 0x8u, c.esi);  // 00601CB6 mov [eax+0x08], esi
        goto loc_00601CBD;  // 00601CB9 jmp 0x00601CBD
    }
    c.eax = 0u;  // 00601CBB xor eax, eax
loc_00601CBD:
    Push(c, 0x0u);  // 00601CBD push 0x00
    Push(c, c.eax);  // 00601CBF push eax
    Push(c, c.esi);  // 00601CC0 push esi
    Push(c, 0x0u);  // 00601CC1 push 0x00
    Push(c, 0x0u);  // 00601CC3 push 0x00
    Push(c, 0x0u);  // 00601CC5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00601CCD);  // 00601CC7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00601CCD add esp, 0x18
loc_00601CD0:
    c.ecx = R32(c.esp + 0x20u);  // 00601CD0 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00601CD4 pop edi
    c.esi = Pop(c);  // 00601CD5 pop esi
    W32(c.fs_base, c.ecx);  // 00601CD6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00601CDD pop ebx
    c.esp = c.esp + 0x20u;  // 00601CDE add esp, 0x20
    return Ret(c);  // 00601CE1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005C1EC0) { decomp::BroLvl_gela_TankTurretFire_WaitTill_5C1EC0(ctx); }
DECOMP_FUNC(005C2AB0) { decomp::BroLvl_gela_RunOn_5C2AB0(ctx); }
DECOMP_FUNC(005CB9F0) { decomp::BroLvl_gela_Event2bIgc_WaitTillLoop_5CB9F0(ctx); }
DECOMP_FUNC(005CD100) { decomp::BroLvl_gela_Event3MortarExplode_WaitLoop_5CD100(ctx); }
DECOMP_FUNC(005D3040) { decomp::BroLvl_gela_Event9cScene_WaitFramesLoop_5D3040(ctx); }
DECOMP_FUNC(005D6C00) { decomp::BroLvl_gela_CheckpointBridgeCleared_WaitLoop_5D6C00(ctx); }
DECOMP_FUNC(005D7680) { decomp::BroLvl_gela_Event2MgNest3_WaitOnObjectLoop_5D7680(ctx); }
DECOMP_FUNC(005D771D) { decomp::BroLvl_gela_Event2MgNest3_WaitOnObjectLoop_5D771D(ctx); }
DECOMP_FUNC(005D8410) { decomp::BroLvl_gela_Event2BeforeIgc_WaitLoop_5D8410(ctx); }
DECOMP_FUNC(005D8727) { decomp::BroLvl_gela_Event2BeforeIgc_WaitOnObjectLoop_5D8727(ctx); }
DECOMP_FUNC(005DB1C0) { decomp::BroLvl_gela_Event5TopBridge_WaitFramesLoop_5DB1C0(ctx); }
DECOMP_FUNC(005E5D90) { decomp::BroLvl_gela_Event8TankWayBack_WaitTill_5E5D90(ctx); }
DECOMP_FUNC(005F9330) { decomp::BroLvl_gela_Event9Balcony1_WaitNotifyLoop_5F9330(ctx); }
DECOMP_FUNC(006010A0) { decomp::BroLvl_gela_LevelScript_gela_InternalMain_RunOn_6010A0(ctx); }
