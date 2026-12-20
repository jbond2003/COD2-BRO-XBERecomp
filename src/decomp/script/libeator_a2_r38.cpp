// script / LIBEATOR mission section, agent 2 round 38: libeator level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_libeator_GetOrigin_Unlink (0056A030): calls the script interface's ScrEnt_GetOrigin (3 times), the script interface's GScr_Unlink, the script interface's ScrEnt_GetOrigin (3 times), the script interface's ScrEnt_SetOrigin, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, Scr_WaitFrames
void BroLvl_libeator_GetOrigin_Unlink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x84u;  // 0056A030 sub esp, 0x84
    Push(c, c.esi);  // 0056A036 push esi
    c.esi = R32(c.esp + 0x8Cu);  // 0056A037 mov esi, [esp+0x8C]
    c.eax = c.esp + 0x10u;  // 0056A03E lea eax, [esp+0x10]
    Push(c, c.esi);  // 0056A042 push esi
    Push(c, c.eax);  // 0056A043 push eax
    CallAt(c, R32(0x922B20u), 0x0056A04A);  // 0056A044 call [0x00922B20]
    c.ecx = R32(0x921E54u);  // 0056A04A mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA20u);  // 0056A050 mov edx, [ecx+0xA20]
    Push(c, c.edx);  // 0056A056 push edx
    c.eax = c.esp + 0x1Cu;  // 0056A057 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0056A05B push eax
    CallAt(c, R32(0x922B20u), 0x0056A062);  // 0056A05C call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056A062 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056A064 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056A067 mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 0056A06A mov [esp+0x14], ecx
    c.ecx = c.esp + 0x44u;  // 0056A06E lea ecx, [esp+0x44]
    Push(c, c.esi);  // 0056A072 push esi
    Push(c, c.ecx);  // 0056A073 push ecx
    W32(c.esp + 0x20u, c.edx);  // 0056A074 mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 0056A078 mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x0056A082);  // 0056A07C call [0x00922B20]
    c.edx = R32(c.eax);  // 0056A082 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0056A084 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0056A087 mov [esp+0x28], edx
    c.edx = R32(c.eax + 0x8u);  // 0056A08B mov edx, [eax+0x08]
    Push(c, c.esi);  // 0056A08E push esi
    W32(c.esp + 0x30u, c.ecx);  // 0056A08F mov [esp+0x30], ecx
    W32(c.esp + 0x34u, c.edx);  // 0056A093 mov [esp+0x34], edx
    CallAt(c, R32(0x92250Cu), 0x0056A09D);  // 0056A097 call [0x0092250C]
    c.esp = c.esp + 0x1Cu;  // 0056A09D add esp, 0x1C
loc_0056A0A0:
    c.eax = R32(0x921E54u);  // 0056A0A0 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 0056A0A5 mov ecx, [eax+0xA20]
    Push(c, c.ecx);  // 0056A0AB push ecx
    c.edx = c.esp + 0x50u;  // 0056A0AC lea edx, [esp+0x50]
    Push(c, c.edx);  // 0056A0B0 push edx
    CallAt(c, R32(0x922B20u), 0x0056A0B7);  // 0056A0B1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056A0B7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056A0B9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056A0BC mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0056A0BF movss xmm0, dword ptr [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 0056A0C5 add esp, 0x08
    W32(c.esp + 0x28u, c.ecx);  // 0056A0C8 mov [esp+0x28], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x28u);
    W32(c.esp + 0x30u, c.eax);  // 0056A0D1 mov [esp+0x30], eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 0056A0D5 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x2Cu, c.edx);  // 0056A0D9 mov [esp+0x2C], edx
    if (EvenParity(ua & ub)) goto loc_0056A105;  // 0056A0DD jp 0x0056A105
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0056A0DF movss xmm0, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.esp + 0x2Cu)));  // 0056A0EA lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0056A105;  // 0056A0EE jp 0x0056A105
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0056A0F0 movss xmm0, dword ptr [esp+0x0C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.esp + 0x30u)));  // 0056A0FB lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0056A1B0;  // 0056A0FF jnp 0x0056A1B0
loc_0056A105:
    c.ecx = R32(0x921E54u);  // 0056A105 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA20u);  // 0056A10B mov edx, [ecx+0xA20]
    Push(c, c.edx);  // 0056A111 push edx
    c.eax = c.esp + 0x74u;  // 0056A112 lea eax, [esp+0x74]
    Push(c, c.eax);  // 0056A116 push eax
    CallAt(c, R32(0x922B20u), 0x0056A11D);  // 0056A117 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056A11D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056A11F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056A122 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 0056A125 mov [esp+0x48], ecx
    c.ecx = R32(0x921E54u);  // 0056A129 mov ecx, [0x00921E54]
    W32(c.esp + 0x4Cu, c.edx);  // 0056A12F mov [esp+0x4C], edx
    c.edx = R32(c.ecx + 0xA20u);  // 0056A133 mov edx, [ecx+0xA20]
    W32(c.esp + 0x50u, c.eax);  // 0056A139 mov [esp+0x50], eax
    Push(c, c.edx);  // 0056A13D push edx
    c.eax = c.esp + 0x64u;  // 0056A13E lea eax, [esp+0x64]
    Push(c, c.eax);  // 0056A142 push eax
    CallAt(c, R32(0x922B20u), 0x0056A149);  // 0056A143 call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 0056A149 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 0056A14C mov ecx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 0056A14E movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 0056A154 subss xmm0, [esp+0x14]
    c.eax = R32(c.eax + 0x8u);  // 0056A15A mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0056A15D movss [esp+0x2C], xmm0
    W32(c.esp + 0x48u, c.edx);  // 0056A163 mov [esp+0x48], edx
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0056A167 movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 0056A16D subss xmm0, [esp+0x18]
    c.edx = R32(c.esp + 0x2Cu);  // 0056A173 mov edx, [esp+0x2C]
    W32(c.esp + 0x44u, c.ecx);  // 0056A177 mov [esp+0x44], ecx
    c.esp = c.esp + 0x4u;  // 0056A17B add esp, 0x04
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0056A17E movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0056A184 movss xmm0, dword ptr [esp+0x24]
    c.ecx = c.esp;  // 0056A18A mov ecx, esp
    W32(c.ecx, c.edx);  // 0056A18C mov [ecx], edx
    W32(c.esp + 0x48u, c.eax);  // 0056A18E mov [esp+0x48], eax
    c.eax = R32(c.esp + 0x2Cu);  // 0056A192 mov eax, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0056A196 movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 0056A19C mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 0056A1A0 mov [ecx+0x04], eax
    Push(c, c.esi);  // 0056A1A3 push esi
    W32(c.ecx + 0x8u, c.edx);  // 0056A1A4 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0056A1AD);  // 0056A1A7 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0056A1AD add esp, 0x10
loc_0056A1B0:
    c.eax = R32(0x921E54u);  // 0056A1B0 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 0056A1B5 mov ecx, [eax+0xA20]
    Push(c, c.ecx);  // 0056A1BB push ecx
    c.edx = c.esp + 0x68u;  // 0056A1BC lea edx, [esp+0x68]
    Push(c, c.edx);  // 0056A1C0 push edx
    CallAt(c, R32(0x922B20u), 0x0056A1C7);  // 0056A1C1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056A1C7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056A1C9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056A1CC mov eax, [eax+0x08]
    W32(c.esp + 0xCu, c.ecx);  // 0056A1CF mov [esp+0x0C], ecx
    c.ecx = R32(0x921E54u);  // 0056A1D3 mov ecx, [0x00921E54]
    W32(c.esp + 0x10u, c.edx);  // 0056A1D9 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0xCD4u);  // 0056A1DD mov edx, [ecx+0xCD4]
    W32(c.esp + 0x14u, c.eax);  // 0056A1E3 mov [esp+0x14], eax
    Push(c, c.edx);  // 0056A1E7 push edx
    c.eax = c.esp + 0x88u;  // 0056A1E8 lea eax, [esp+0x88]
    Push(c, c.eax);  // 0056A1EF push eax
    CallAt(c, R32(0x922BA0u), 0x0056A1F6);  // 0056A1F0 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0056A1F6 mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 0056A1F8 add esp, 0x04
    c.ecx = c.esp;  // 0056A1FB mov ecx, esp
    W32(c.ecx, c.edx);  // 0056A1FD mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0056A1FF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056A202 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0056A205 mov [ecx+0x04], edx
    Push(c, c.esi);  // 0056A208 push esi
    W32(c.ecx + 0x8u, c.eax);  // 0056A209 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0056A212);  // 0056A20C call [0x00922BA4]
    Push(c, 0x0u);  // 0056A212 push 0x00
    CallAt(c, 0x0011E540, 0x0056A219);  // 0056A214 call 0x0011E540
    c.esp = c.esp + 0x14u;  // 0056A219 add esp, 0x14
    goto loc_0056A0A0;  // 0056A21C jmp 0x0056A0A0
}

// BroLvl_libeator_EndOn_GetOrigin (0056C2F0): calls the script interface's Scr_EndOn (3 times), the script interface's ScrEnt_GetOrigin, ScrField_h226a4d8b_LIBEATOR_56B5D0, the script interface's Scr_RandomInt, the script interface's Scr_RandomFloat (5 times), the script interface's ScrEnt_GetOrigin, the script interface's Scr_RandomFloat, the script interface's GScr_MoveTo, Scr_WaitTill, the script interface's GScr_MoveTo, Scr_WaitTill
void BroLvl_libeator_EndOn_GetOrigin(X86Context& c) {
    c.esp = c.esp - 0x44u;  // 0056C2F0 sub esp, 0x44
    LoadSS(c, 0, R32(0x922EB8u));  // 0056C2F3 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebx);  // 0056C2FB push ebx
    Push(c, c.ebp);  // 0056C2FC push ebp
    Push(c, c.esi);  // 0056C2FD push esi
    c.esi = R32(c.esp + 0x54u);  // 0056C2FE mov esi, [esp+0x54]
    Push(c, c.edi);  // 0056C302 push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0056C303 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0056C309 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0056C30F movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 0056C315 movss xmm0, dword ptr [0x00922EAC]
    Push(c, 0x6730AE8u);  // 0056C31D push 0x6730AE8
    Push(c, c.esi);  // 0056C322 push esi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0056C323 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922188u), 0x0056C32F);  // 0056C329 call [0x00922188]
    Push(c, 0x67D29A7u);  // 0056C32F push 0x67D29A7
    Push(c, c.esi);  // 0056C334 push esi
    CallAt(c, R32(0x922188u), 0x0056C33B);  // 0056C335 call [0x00922188]
    Push(c, 0x1D084530u);  // 0056C33B push 0x1D084530
    Push(c, c.esi);  // 0056C340 push esi
    CallAt(c, R32(0x922188u), 0x0056C347);  // 0056C341 call [0x00922188]
    c.eax = c.esp + 0x54u;  // 0056C347 lea eax, [esp+0x54]
    Push(c, c.esi);  // 0056C34B push esi
    Push(c, c.eax);  // 0056C34C push eax
    CallAt(c, R32(0x922B20u), 0x0056C353);  // 0056C34D call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056C353 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 0056C355 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 0056C359 mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 0056C35C mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 0056C360 mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.eax);  // 0056C363 mov [esp+0x4C], eax
    c.esp = c.esp + 0x1Cu;  // 0056C367 add esp, 0x1C
    c.eax = c.esp;  // 0056C36A mov eax, esp
    W32(c.eax, c.esi);  // 0056C36C mov [eax], esi
    CallAt(c, 0x0056B5D0, 0x0056C373);  // 0056C36E call 0x0056B5D0
    c.ecx = R32(c.esp + 0x28u);  // 0056C373 mov ecx, [esp+0x28]
    c.ebp = R32(c.esp + 0x14u);  // 0056C377 mov ebp, [esp+0x14]
    W32(c.eax, c.ecx);  // 0056C37B mov [eax], ecx
    c.edx = R32(c.esp + 0x2Cu);  // 0056C37D mov edx, [esp+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 0056C381 mov [eax+0x04], edx
    c.ecx = R32(c.esp + 0x30u);  // 0056C384 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 0056C388 add esp, 0x04
    W32(c.eax + 0x8u, c.ecx);  // 0056C38B mov [eax+0x08], ecx
    c.edi = c.edi;  // 0056C38E mov edi, edi
loc_0056C390:
    Push(c, 0x2u);  // 0056C390 push 0x02
    CallAt(c, R32(0x92222Cu), 0x0056C398);  // 0056C392 call [0x0092222C]
    c.ebx = c.eax;  // 0056C398 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 0056C39A add esp, 0x04
    c.ebx = c.ebx + 1u;  // 0056C39D inc ebx
    c.eax = 0u;  // 0056C39E xor eax, eax
    c.edi = 0u;  // 0056C3A0 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 0056C3A4 setnle al
    if (c.eax == 0) goto loc_0056C4CB;  // 0056C3A9 jz 0x0056C4CB
loc_0056C3B0:
    Push(c, 0x42820000u);  // 0056C3B0 push 0x42820000
    CallAt(c, R32(0x922230u), 0x0056C3BB);  // 0056C3B5 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EEACu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 0056C3BB fsubr [0x0083EEAC]
    Push(c, 0x41880000u);  // 0056C3C1 push 0x41880000
    FstpF(c, c.esp + 0x20u);  // 0056C3C6 fstp [esp+0x20]
    CallAt(c, R32(0x922230u), 0x0056C3D0);  // 0056C3CA call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83ED78u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 0056C3D0 fsubr [0x0083ED78]
    Push(c, 0x42040000u);  // 0056C3D6 push 0x42040000
    FstpF(c, c.esp + 0x20u);  // 0056C3DB fstp [esp+0x20]
    CallAt(c, R32(0x922230u), 0x0056C3E5);  // 0056C3DF call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBB8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 0056C3E5 fsubr [0x0083EBB8]
    Push(c, 0x40400000u);  // 0056C3EB push 0x40400000
    FstpF(c, c.esp + 0x68u);  // 0056C3F0 fstp [esp+0x68]
    CallAt(c, R32(0x922230u), 0x0056C3FA);  // 0056C3F4 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83ECD0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0056C3FA fadd [0x0083ECD0]
    Push(c, 0x3F800000u);  // 0056C400 push 0x3F800000
    FstpF(c, c.esp + 0x24u);  // 0056C405 fstp [esp+0x24]
    CallAt(c, R32(0x922230u), 0x0056C40F);  // 0056C409 call [0x00922230]
    c.edx = c.esp + 0x5Cu;  // 0056C40F lea edx, [esp+0x5C]
    Push(c, c.esi);  // 0056C413 push esi
    FstpF(c, c.esp + 0x38u);  // 0056C414 fstp [esp+0x38]
    Push(c, c.edx);  // 0056C418 push edx
    CallAt(c, R32(0x922B20u), 0x0056C41F);  // 0056C419 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056C41F mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056C421 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056C424 mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.ecx);  // 0056C427 mov [esp+0x4C], ecx
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 0056C42B movss xmm2, dword ptr [esp+0x4C]
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.esp + 0x34u);  // 0056C431 addss xmm2, [esp+0x34]
    W32(c.esp + 0x50u, c.edx);  // 0056C437 mov [esp+0x50], edx
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0056C43B movss xmm1, dword ptr [esp+0x50]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x30u);  // 0056C441 addss xmm1, [esp+0x30]
    W32(c.esp + 0x54u, c.eax);  // 0056C447 mov [esp+0x54], eax
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 0056C44B movss xmm0, dword ptr [esp+0x54]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x74u);  // 0056C451 addss xmm0, [esp+0x74]
    Push(c, 0x3F800000u);  // 0056C457 push 0x3F800000
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 0056C45C movss [esp+0x5C], xmm2
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 0056C462 movss [esp+0x60], xmm1
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0056C468 movss [esp+0x64], xmm0
    CallAt(c, R32(0x922230u), 0x0056C474);  // 0056C46E call [0x00922230]
    c.ebp = R32(c.esp + 0x30u);  // 0056C474 mov ebp, [esp+0x30]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0056C478 fadd [0x0083EB20]
    c.esp = c.esp + 0x20u;  // 0056C47E add esp, 0x20
    c.edx = c.esp + 0x3Cu;  // 0056C481 lea edx, [esp+0x3C]
    FstpF(c, c.esp + 0x1Cu);  // 0056C485 fstp [esp+0x1C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0056C489 mov ecx, [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x20u)));  // 0056C48D fld [esp+0x20]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0056C491 fadd [0x0083EB20]
    Push(c, c.ecx);  // 0056C497 push ecx
    Push(c, c.ecx);  // 0056C498 push ecx
    FstpF(c, c.esp);  // 0056C499 fstp [esp]
    Push(c, c.ebp);  // 0056C49C push ebp
    Push(c, c.edx);  // 0056C49D push edx
    Push(c, c.esi);  // 0056C49E push esi
    CallAt(c, R32(0x922794u), 0x0056C4A5);  // 0056C49F call [0x00922794]
    c.esp = c.esp + 0x14u;  // 0056C4A5 add esp, 0x14
    c.eax = 0x2A63B2D6u;  // 0056C4A8 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 0056C4AD push eax
    Push(c, c.ecx);  // 0056C4AE push ecx
    c.eax = c.esp;  // 0056C4AF mov eax, esp
    W32(c.eax, c.esi);  // 0056C4B1 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056C4B8);  // 0056C4B3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0056C4B8 add esp, 0x08
    c.edi = c.edi + 1u;  // 0056C4BB inc edi
    c.eax = 0u;  // 0056C4BC xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ebx)) ? 1u : 0u);  // 0056C4C0 setl al
    if (c.eax != 0) goto loc_0056C3B0;  // 0056C4C5 jnz 0x0056C3B0
loc_0056C4CB:
    Push(c, 0x3F800000u);  // 0056C4CB push 0x3F800000
    Push(c, 0x3F800000u);  // 0056C4D0 push 0x3F800000
    Push(c, c.ebp);  // 0056C4D5 push ebp
    c.eax = c.esp + 0x30u;  // 0056C4D6 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0056C4DA push eax
    Push(c, c.esi);  // 0056C4DB push esi
    CallAt(c, R32(0x922794u), 0x0056C4E2);  // 0056C4DC call [0x00922794]
    c.esp = c.esp + 0x14u;  // 0056C4E2 add esp, 0x14
    c.eax = 0x2A63B2D6u;  // 0056C4E5 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 0056C4EA push eax
    Push(c, c.ecx);  // 0056C4EB push ecx
    c.eax = c.esp;  // 0056C4EC mov eax, esp
    W32(c.eax, c.esi);  // 0056C4EE mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056C4F5);  // 0056C4F0 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0056C4F5 add esp, 0x08
    goto loc_0056C390;  // 0056C4F8 jmp 0x0056C390
}

// BroLvl_liberator_CrouchAtOrigin (00575220): calls Scr_WaitTill, the script interface's Client_GetStance, the script interface's GScr_PlayerAllowPmFlag100000 ("crouch"), the script interface's GScr_PlayerAllowPmFlag80000, Scr_WaitFrames, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's GScr_PlayerSetInt_58c, Scr_Wait, the script interface's GScr_PlayerAllowPmFlag80000, the script interface's GScr_PlayerSetInt_58c, the script interface's GScr_Unlink, the script interface's GScr_Delete, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_liberator_CrouchAtOrigin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00575220 push 0xFFFFFFFF
    Push(c, 0x34C6E3u);  // 00575222 push 0x34C6E3
    c.eax = R32(c.fs_base);  // 00575227 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0057522D push eax
    W32(c.fs_base, c.esp);  // 0057522E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00575235 sub esp, 0x20
    Push(c, c.esi);  // 00575238 push esi
    Push(c, c.edi);  // 00575239 push edi
    Push(c, 0x0u);  // 0057523A push 0x00
    c.ecx = c.esp + 0xCu;  // 0057523C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5D0, 0x00575245);  // 00575240 call 0x0011D5D0
    c.edi = R32(c.esp + 0x38u);  // 00575245 mov edi, [esp+0x38]
    c.eax = 0xE2A210CFu;  // 00575249 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0057524E push eax
    Push(c, c.ecx);  // 0057524F push ecx
    c.eax = c.esp;  // 00575250 mov eax, esp
    W32(c.esp + 0x38u, 0x0u);  // 00575252 mov dword ptr [esp+0x38], 0x00
    W32(c.esp + 0x14u, c.esp);  // 0057525A mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 0057525E mov [eax], edi
    CallAt(c, 0x0011E570, 0x00575265);  // 00575260 call 0x0011E570
    c.ecx = R32(0x921E68u);  // 00575265 mov ecx, [0x00921E68]
    c.eax = c.esp + 0x10u;  // 0057526B lea eax, [esp+0x10]
    Push(c, c.eax);  // 0057526F push eax
    Push(c, c.ecx);  // 00575270 push ecx
    CallAt(c, R32(0x922600u), 0x00575277);  // 00575271 call [0x00922600]
    c.edx = c.esp + 0x18u;  // 00575277 lea edx, [esp+0x18]
    Push(c, 0x83AE7Cu);  // 0057527B push 0x83AE7C
    Push(c, c.edx);  // 00575280 push edx
    CallAt(c, 0x0011D7C0, 0x00575286);  // 00575281 call 0x0011D7C0
    c.esp = c.esp + 0x18u;  // 00575286 add esp, 0x18
    if ((c.eax & 0xFF) == 0) {  // 0057528B jnz 0x0057536E
        c.eax = R32(0x921E68u);  // 00575291 mov eax, [0x00921E68]
        Push(c, 0x1u);  // 00575296 push 0x01
        Push(c, c.eax);  // 00575298 push eax
        CallAt(c, R32(0x922824u), 0x0057529F);  // 00575299 call [0x00922824]
        c.ecx = R32(0x921E68u);  // 0057529F mov ecx, [0x00921E68]
        Push(c, 0x0u);  // 005752A5 push 0x00
        Push(c, c.ecx);  // 005752A7 push ecx
        CallAt(c, R32(0x922820u), 0x005752AE);  // 005752A8 call [0x00922820]
        Push(c, 0x0u);  // 005752AE push 0x00
        CallAt(c, 0x0011E540, 0x005752B5);  // 005752B0 call 0x0011E540
        c.esp = c.esp + 0x14u;  // 005752B5 add esp, 0x14
        Push(c, 0x83AB88u);  // 005752B8 push 0x83AB88
        c.ecx = c.esp + 0x3Cu;  // 005752BD lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x005752C6);  // 005752C1 call 0x0011EB50
        c.esi = c.eax;  // 005752C6 mov esi, eax
        c.edx = R32(0x921E68u);  // 005752C8 mov edx, [0x00921E68]
        Push(c, c.edx);  // 005752CE push edx
        c.eax = c.esp + 0x20u;  // 005752CF lea eax, [esp+0x20]
        Push(c, c.eax);  // 005752D3 push eax
        W8(c.esp + 0x38u, uint8_t(0x1u));  // 005752D4 mov byte ptr [esp+0x38], 0x01
        CallAt(c, R32(0x922B20u), 0x005752DF);  // 005752D9 call [0x00922B20]
        c.ecx = R32(c.eax);  // 005752DF mov ecx, [eax]
        W32(c.esp + 0x18u, c.ecx);  // 005752E1 mov [esp+0x18], ecx
        c.edx = R32(c.eax + 0x4u);  // 005752E5 mov edx, [eax+0x04]
        Push(c, 0x0u);  // 005752E8 push 0x00
        c.ecx = c.esp + 0x1Cu;  // 005752EA lea ecx, [esp+0x1C]
        W32(c.esp + 0x20u, c.edx);  // 005752EE mov [esp+0x20], edx
        c.eax = R32(c.eax + 0x8u);  // 005752F2 mov eax, [eax+0x08]
        Push(c, c.ecx);  // 005752F5 push ecx
        Push(c, c.esi);  // 005752F6 push esi
        W32(c.esp + 0x2Cu, c.eax);  // 005752F7 mov [esp+0x2C], eax
        CallAt(c, R32(0x9222F0u), 0x00575301);  // 005752FB call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 00575301 add esp, 0x14
        c.ecx = c.esp + 0x38u;  // 00575304 lea ecx, [esp+0x38]
        c.esi = c.eax;  // 00575308 mov esi, eax
        W8(c.esp + 0x30u, uint8_t(0x0u));  // 0057530A mov byte ptr [esp+0x30], 0x00
        CallAt(c, 0x0011D640, 0x00575314);  // 0057530F call 0x0011D640
        c.edx = R32(0x921E68u);  // 00575314 mov edx, [0x00921E68]
        Push(c, c.esi);  // 0057531A push esi
        Push(c, c.edx);  // 0057531B push edx
        CallAt(c, R32(0x9224FCu), 0x00575322);  // 0057531C call [0x009224FC]
        c.eax = R32(0x921E68u);  // 00575322 mov eax, [0x00921E68]
        Push(c, 0x1u);  // 00575327 push 0x01
        Push(c, c.eax);  // 00575329 push eax
        CallAt(c, R32(0x922844u), 0x00575330);  // 0057532A call [0x00922844]
        Push(c, 0x3E99999Au);  // 00575330 push 0x3E99999A
        CallAt(c, 0x0011E4F0, 0x0057533A);  // 00575335 call 0x0011E4F0
        c.ecx = R32(0x921E68u);  // 0057533A mov ecx, [0x00921E68]
        Push(c, 0x1u);  // 00575340 push 0x01
        Push(c, c.ecx);  // 00575342 push ecx
        CallAt(c, R32(0x922820u), 0x00575349);  // 00575343 call [0x00922820]
        c.edx = R32(0x921E68u);  // 00575349 mov edx, [0x00921E68]
        Push(c, 0x0u);  // 0057534F push 0x00
        Push(c, c.edx);  // 00575351 push edx
        CallAt(c, R32(0x922844u), 0x00575358);  // 00575352 call [0x00922844]
        c.eax = R32(0x921E68u);  // 00575358 mov eax, [0x00921E68]
        Push(c, c.eax);  // 0057535D push eax
        CallAt(c, R32(0x92250Cu), 0x00575364);  // 0057535E call [0x0092250C]
        Push(c, c.esi);  // 00575364 push esi
        CallAt(c, R32(0x922540u), 0x0057536B);  // 00575365 call [0x00922540]
        c.esp = c.esp + 0x2Cu;  // 0057536B add esp, 0x2C
    }
    Push(c, 0x0u);  // 0057536E push 0x00
    CallAt(c, 0x0011E540, 0x00575375);  // 00575370 call 0x0011E540
    Push(c, 0xCu);  // 00575375 push 0x0C
    CallAt(c, R32(0x922928u), 0x0057537D);  // 00575377 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0057537D add esp, 0x08
    if (c.eax != 0) {  // 00575382 jz 0x00575396
        W32(c.eax, 0x7F5BA0u);  // 00575384 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x575220u);  // 0057538A mov dword ptr [eax+0x04], 0x575220
        W32(c.eax + 0x8u, c.edi);  // 00575391 mov [eax+0x08], edi
        goto loc_00575398;  // 00575394 jmp 0x00575398
    }
    c.eax = 0u;  // 00575396 xor eax, eax
loc_00575398:
    Push(c, 0x0u);  // 00575398 push 0x00
    Push(c, c.eax);  // 0057539A push eax
    Push(c, c.edi);  // 0057539B push edi
    Push(c, 0x0u);  // 0057539C push 0x00
    Push(c, 0x0u);  // 0057539E push 0x00
    Push(c, 0x0u);  // 005753A0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005753A8);  // 005753A2 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005753A8 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 005753AB lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 005753AF mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005753BC);  // 005753B7 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 005753BC mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 005753C0 pop edi
    W32(c.fs_base, c.ecx);  // 005753C1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005753C8 pop esi
    c.esp = c.esp + 0x2Cu;  // 005753C9 add esp, 0x2C
    return Ret(c);  // 005753CC ret
}

// BroLvl_libeator_Wait_RandomFloat_Flak_Hit (00598F3A): calls Scr_Wait, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_RandomInt, DynArray_Resize ("Flak_Hit"), the script interface's GScr_PlaySound, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Wait, the script interface's Scr_RandomInt, BroLvl_liberator_PlayDialogArray, the script interface's Scr_RandomFloat; sets to 1 the byte +0x8E4 of an object it holds (the level object for a notify)
void BroLvl_libeator_Wait_RandomFloat_Flak_Hit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.ebx = c.ebx;  // 00598F3A lea ebx, [ebx]
loc_00598F40:
    Push(c, 0x41200000u);  // 00598F40 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x00598F4A);  // 00598F45 call 0x0011E4F0
    c.ecx = R32(0x921E54u);  // 00598F4A mov ecx, [0x00921E54]
    c.esi = R32(c.ecx + 0xC7Cu);  // 00598F50 mov esi, [ecx+0xC7C]
    Push(c, 0x41500000u);  // 00598F56 push 0x41500000
    CallAt(c, R32(0x922230u), 0x00598F61);  // 00598F5B call [0x00922230]
    c.edx = 0x3u;  // 00598F61 mov edx, 0x03
    c.edx = c.edx - c.esi;  // 00598F66 sub edx, esi
    W32(c.esp + 0x1Cu, c.edx);  // 00598F68 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00598F6C fimul [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00598F70 add esp, 0x04
    FstpF(c, c.esp);  // 00598F73 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00598F7B);  // 00598F76 call 0x0011E4F0
    Push(c, 0xAu);  // 00598F7B push 0x0A
    CallAt(c, R32(0x92222Cu), 0x00598F83);  // 00598F7D call [0x0092222C]
    c.esp = c.esp + 0x8u;  // 00598F83 add esp, 0x08
    Push(c, 0x80747Cu);  // 00598F86 push 0x80747C
    c.ecx = c.esp + 0x14u;  // 00598F8B lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00598F8F mov esi, eax
    CallAt(c, 0x0011EB50, 0x00598F96);  // 00598F91 call 0x0011EB50
    c.edi = R32(0x921E54u);  // 00598F96 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0x96Cu);  // 00598F9C mov eax, [edi+0x96C]
    c.edi = c.edi + 0x964u;  // 00598FA2 add edi, 0x964
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x38u, c.ebx);  // 00598FAA mov [esp+0x38], ebx
    if (ua >= ub) {  // 00598FAE jb 0x00598FBF
        c.eax = c.esi + 0x4u;  // 00598FB0 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00598FB3 push eax
        c.ecx = c.esi + 0x1u;  // 00598FB4 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00598FB7 push ecx
        c.ecx = c.edi;  // 00598FB8 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00598FBF);  // 00598FBA call 0x00015A90
    }
    c.edi = R32(c.edi);  // 00598FBF mov edi, [edi]
    Push(c, c.ebx);  // 00598FC1 push ebx
    Push(c, c.ebx);  // 00598FC2 push ebx
    c.ebp = c.esi * 4;  // 00598FC3 lea ebp, [esi*4]
    Push(c, c.ebx);  // 00598FCA push ebx
    c.edx = c.esp + 0x1Cu;  // 00598FCB lea edx, [esp+0x1C]
    c.edi = c.edi + c.ebp;  // 00598FCF add edi, ebp
    c.edi = R32(c.edi);  // 00598FD1 mov edi, [edi]
    Push(c, c.edx);  // 00598FD3 push edx
    Push(c, c.edi);  // 00598FD4 push edi
    CallAt(c, R32(0x9221DCu), 0x00598FDB);  // 00598FD5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00598FDB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00598FDE lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00598FE2 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00598FEF);  // 00598FEA call 0x0011D640
    c.edi = R32(0x921E54u);  // 00598FEF mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDBCu);  // 00598FF5 mov eax, [edi+0xDBC]
    c.edi = c.edi + 0xDB4u;  // 00598FFB add edi, 0xDB4
    if (c.esi >= c.eax) {  // 00599003 jb 0x00599014
        c.eax = c.esi + 0x4u;  // 00599005 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00599008 push eax
        c.ecx = c.esi + 0x1u;  // 00599009 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0059900C push ecx
        c.ecx = c.edi;  // 0059900D mov ecx, edi
        CallAt(c, 0x00015A90, 0x00599014);  // 0059900F call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00599014 mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 00599016 mov edx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 00599019 add eax, ebp
    Push(c, c.edx);  // 0059901B push edx
    c.eax = c.esp + 0x28u;  // 0059901C lea eax, [esp+0x28]
    Push(c, c.eax);  // 00599020 push eax
    CallAt(c, R32(0x922B20u), 0x00599027);  // 00599021 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00599027 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00599029 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0059902D mov edx, [eax+0x04]
    c.ecx = R32(0x921E54u);  // 00599030 mov ecx, [0x00921E54]
    W32(c.esp + 0x24u, c.edx);  // 00599036 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 0059903A mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.eax);  // 0059903D mov [esp+0x28], eax
    c.eax = R32(c.ecx + 0xC7Cu);  // 00599041 mov eax, [ecx+0xC7C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1388u));  // 00599047 imul eax, eax, 0x1388
    c.eax = c.eax + 0x1388u;  // 0059904D add eax, 0x1388
    c.edi = c.ecx + 0xDB4u;  // 00599052 lea edi, [ecx+0xDB4]
    W32(c.esp + 0x1Cu, c.eax);  // 00599058 mov [esp+0x1C], eax
    c.eax = R32(c.edi + 0x8u);  // 0059905C mov eax, [edi+0x08]
    c.esp = c.esp + 0x8u;  // 0059905F add esp, 0x08
    if (c.esi >= c.eax) {  // 00599064 jb 0x00599073
        c.ecx = c.esi + 0x4u;  // 00599066 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00599069 push ecx
        c.esi = c.esi + 1u;  // 0059906A inc esi
        Push(c, c.esi);  // 0059906B push esi
        c.ecx = c.edi;  // 0059906C mov ecx, edi
        CallAt(c, 0x00015A90, 0x00599073);  // 0059906E call 0x00015A90
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00599073 fild [esp+0x14]
    c.eax = R32(c.edi);  // 00599077 mov eax, [edi]
    c.edx = c.esp + 0x18u;  // 00599079 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0059907D push edx
    FstpF(c, c.esp + 0x18u);  // 0059907E fstp [esp+0x18]
    c.eax = c.eax + c.ebp;  // 00599082 add eax, ebp
    c.ecx = R32(c.esp + 0x18u);  // 00599084 mov ecx, [esp+0x18]
    c.eax = R32(c.eax);  // 00599088 mov eax, [eax]
    Push(c, c.ecx);  // 0059908A push ecx
    Push(c, c.eax);  // 0059908B push eax
    CallAt(c, R32(0x922558u), 0x00599092);  // 0059908C call [0x00922558]
    Push(c, 0x40400000u);  // 00599092 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0059909C);  // 00599097 call 0x0011E4F0
    c.edx = R32(0x921E54u);  // 0059909C mov edx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x8E4u)));  // 005990A2 mov al, byte ptr [edx+0x8E4]
    c.esp = c.esp + 0x10u;  // 005990A8 add esp, 0x10
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {  // 005990AD jz 0x005990E9
        Push(c, 0x2u);  // 005990AF push 0x02
        CallAt(c, R32(0x92222Cu), 0x005990B7);  // 005990B1 call [0x0092222C]
        c.edx = R32(0x921E68u);  // 005990B7 mov edx, [0x00921E68]
        c.eax = c.eax + 0x11u;  // 005990BD add eax, 0x11
        c.esi = c.esp;  // 005990C0 mov esi, esp
        Push(c, c.eax);  // 005990C2 push eax
        c.ecx = 0x7u;  // 005990C3 mov ecx, 0x07
        Push(c, c.ecx);  // 005990C8 push ecx
        Push(c, c.ecx);  // 005990C9 push ecx
        c.eax = c.esp;  // 005990CA mov eax, esp
        W8(c.esi, uint8_t(0x1u));  // 005990CC mov byte ptr [esi], 0x01
        W32(c.eax, c.edx);  // 005990CF mov [eax], edx
        CallAt(c, 0x00593690, 0x005990D6);  // 005990D1 call 0x00593690
        c.eax = R32(0x921E54u);  // 005990D6 mov eax, [0x00921E54]
        c.esp = c.esp + 0x10u;  // 005990DB add esp, 0x10
        W8(c.eax + 0x8E4u, uint8_t((c.ebx & 0xFF)));  // 005990DE mov byte ptr [eax+0x8E4], bl
        goto loc_00598F40;  // 005990E4 jmp 0x00598F40
    }
    Push(c, 0x3F800000u);  // 005990E9 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005990F4);  // 005990EE call [0x00922230]
    x87_push(c, double(F(0x7E4400u)));  // 005990F4 fld [0x007E4400]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005990FA fxch st1
    c.esp = c.esp + 0x4u;  // 005990FC add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005990FF fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00599101 fstp st0
    if (!(da >= db)) goto loc_00598F40;  // 00599103 jb 0x00598F40
    c.ecx = R32(0x921E54u);  // 00599109 mov ecx, [0x00921E54]
    W8(c.ecx + 0x8E4u, uint8_t(0x1u));  // 0059910F mov byte ptr [ecx+0x8E4], 0x01
    goto loc_00598F40;  // 00599116 jmp 0x00598F40
}

// BroLvl_libeator_Wait_PlaySound_Bombay_Open (00599120): calls Scr_Wait, the script interface's GScr_PlaySound ("Bombay_Open"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, DynArray_Resize, BroLvl_liberator_PlayDialogArray, DynArray_Resize, BroLvl_liberator_PlayDialogArray; in an SEH frame, its script strings released
void BroLvl_libeator_Wait_PlaySound_Bombay_Open(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00599120 push 0xFFFFFFFF
    Push(c, 0x34CF38u);  // 00599122 push 0x34CF38
    c.eax = R32(c.fs_base);  // 00599127 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0059912D push eax
    W32(c.fs_base, c.esp);  // 0059912E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00599135 push ecx
    Push(c, c.ebx);  // 00599136 push ebx
    Push(c, c.esi);  // 00599137 push esi
    Push(c, c.edi);  // 00599138 push edi
    Push(c, 0x41000000u);  // 00599139 push 0x41000000
    CallAt(c, 0x0011E4F0, 0x00599143);  // 0059913E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00599143 add esp, 0x04
    Push(c, 0x8074BCu);  // 00599146 push 0x8074BC
    c.ecx = c.esp + 0x10u;  // 0059914B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00599154);  // 0059914F call 0x0011EB50
    c.eax = R32(0x921E54u);  // 00599154 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD4u);  // 00599159 mov eax, [eax+0xCD4]
    Push(c, 0x0u);  // 0059915F push 0x00
    Push(c, 0x0u);  // 00599161 push 0x00
    Push(c, 0x0u);  // 00599163 push 0x00
    c.ecx = c.esp + 0x18u;  // 00599165 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00599169 push ecx
    Push(c, c.eax);  // 0059916A push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0059916B mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221DCu), 0x00599179);  // 00599173 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00599179 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0059917C lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00599180 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0059918D);  // 00599188 call 0x0011D640
    c.eax = R32(0x921E54u);  // 0059918D mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00599194 jz 0x0059919B
        c.eax = c.eax + 0x4u;  // 00599196 add eax, 0x04
        goto loc_0059919D;  // 00599199 jmp 0x0059919D
    }
    c.eax = 0u;  // 0059919B xor eax, eax
loc_0059919D:
    c.esi = R32(c.eax);  // 0059919D mov esi, [eax]
    Push(c, 0xCu);  // 0059919F push 0x0C
    CallAt(c, R32(0x922928u), 0x005991A7);  // 005991A1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005991A7 add esp, 0x04
    if (c.eax != 0) {  // 005991AC jz 0x005991C0
        W32(c.eax, 0x7F5BA0u);  // 005991AE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x569550u);  // 005991B4 mov dword ptr [eax+0x04], 0x569550
        W32(c.eax + 0x8u, c.esi);  // 005991BB mov [eax+0x08], esi
        goto loc_005991C2;  // 005991BE jmp 0x005991C2
    }
    c.eax = 0u;  // 005991C0 xor eax, eax
loc_005991C2:
    Push(c, 0x0u);  // 005991C2 push 0x00
    Push(c, c.eax);  // 005991C4 push eax
    Push(c, c.esi);  // 005991C5 push esi
    Push(c, 0x0u);  // 005991C6 push 0x00
    Push(c, 0x0u);  // 005991C8 push 0x00
    Push(c, 0x0u);  // 005991CA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005991D2);  // 005991CC call [0x0092216C]
    c.edx = R32(0x921E54u);  // 005991D2 mov edx, [0x00921E54]
    c.edi = 0x2u;  // 005991D8 mov edi, 0x02
    Push(c, 0x40D00000u);  // 005991DD push 0x40D00000
    W32(c.edx + 0x9F8u, c.edi);  // 005991E2 mov [edx+0x9F8], edi
    CallAt(c, 0x0011E4F0, 0x005991ED);  // 005991E8 call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005991ED mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005991F3 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005991F9 add esi, 0xC94
    c.esp = c.esp + 0x1Cu;  // 005991FF add esp, 0x1C
    ua = c.eax; ub = c.edi;
    c.ebx = 0x7u;  // 00599204 mov ebx, 0x07
    if (ua <= ub) {  // 00599209 jnbe 0x00599216
        Push(c, 0x6u);  // 0059920B push 0x06
        Push(c, 0x3u);  // 0059920D push 0x03
        c.ecx = c.esi;  // 0059920F mov ecx, esi
        CallAt(c, 0x00015A90, 0x00599216);  // 00599211 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00599216 mov eax, [esi]
    Push(c, c.ecx);  // 00599218 push ecx
    c.ecx = c.esp;  // 00599219 mov ecx, esp
    Push(c, c.edi);  // 0059921B push edi
    c.eax = c.eax + 0x8u;  // 0059921C add eax, 0x08
    c.eax = R32(c.eax);  // 0059921F mov eax, [eax]
    Push(c, c.ebx);  // 00599221 push ebx
    W8(c.ecx, uint8_t(0x1u));  // 00599222 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 00599225 push ecx
    c.ecx = c.esp;  // 00599226 mov ecx, esp
    W32(c.ecx, c.eax);  // 00599228 mov [ecx], eax
    CallAt(c, 0x00593690, 0x0059922F);  // 0059922A call 0x00593690
    c.esi = R32(0x921E54u);  // 0059922F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 00599235 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 0059923B add esi, 0xC94
    c.esp = c.esp + 0x10u;  // 00599241 add esp, 0x10
    ua = c.eax;
    c.edi = 0x3u;  // 00599246 mov edi, 0x03
    c.ebx = 0x6u;  // 0059924B mov ebx, 0x06
    if (int32_t(ua) == 0) {  // 00599250 jnbe 0x0059925D
        Push(c, 0x4u);  // 00599252 push 0x04
        Push(c, 0x1u);  // 00599254 push 0x01
        c.ecx = c.esi;  // 00599256 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059925D);  // 00599258 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0059925D mov esi, [esi]
    c.eax = R32(c.esi);  // 0059925F mov eax, [esi]
    Push(c, c.ecx);  // 00599261 push ecx
    c.ecx = c.esp;  // 00599262 mov ecx, esp
    Push(c, c.edi);  // 00599264 push edi
    Push(c, c.ebx);  // 00599265 push ebx
    W8(c.ecx, uint8_t(0x1u));  // 00599266 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 00599269 push ecx
    c.ecx = c.esp;  // 0059926A mov ecx, esp
    W32(c.ecx, c.eax);  // 0059926C mov [ecx], eax
    CallAt(c, 0x00593690, 0x00599273);  // 0059926E call 0x00593690
    c.ecx = R32(c.esp + 0x20u);  // 00599273 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 00599277 add esp, 0x10
    c.edi = Pop(c);  // 0059927A pop edi
    c.esi = Pop(c);  // 0059927B pop esi
    W32(c.fs_base, c.ecx);  // 0059927C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00599283 pop ebx
    c.esp = c.esp + 0x10u;  // 00599284 add esp, 0x10
    return Ret(c);  // 00599287 ret
}

// BroLvl_libeator_PlayDialogArray_Ent_ClearFlag400 (005B1A00): calls BroLvl_liberator_PlayDialogArray, the script interface's Ent_ClearFlag400, the script interface's Scr_SetHintString, the script interface's Ent_SetTargetEnt, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_libeator_PlayDialogArray_Ent_ClearFlag400(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B1A00 push 0xFFFFFFFF
    Push(c, 0x34DEAFu);  // 005B1A02 push 0x34DEAF
    c.eax = R32(c.fs_base);  // 005B1A07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B1A0D push eax
    W32(c.fs_base, c.esp);  // 005B1A0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B1A15 push ecx
    c.edx = R32(0x921E68u);  // 005B1A16 mov edx, [0x00921E68]
    Push(c, c.esi);  // 005B1A1C push esi
    c.eax = 0x3u;  // 005B1A1D mov eax, 0x03
    c.ecx = c.eax;  // 005B1A22 mov ecx, eax
    Push(c, c.ecx);  // 005B1A24 push ecx
    c.esi = c.esp;  // 005B1A25 mov esi, esp
    Push(c, c.eax);  // 005B1A27 push eax
    Push(c, c.ecx);  // 005B1A28 push ecx
    Push(c, c.ecx);  // 005B1A29 push ecx
    c.eax = c.esp;  // 005B1A2A mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 005B1A2C mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 005B1A2F mov [eax], edx
    CallAt(c, 0x00593690, 0x005B1A36);  // 005B1A31 call 0x00593690
    c.eax = R32(0x921E54u);  // 005B1A36 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD8u);  // 005B1A3B mov eax, [eax+0xCD8]
    Push(c, c.eax);  // 005B1A41 push eax
    CallAt(c, R32(0x922564u), 0x005B1A48);  // 005B1A42 call [0x00922564]
    c.esp = c.esp + 0x14u;  // 005B1A48 add esp, 0x14
    Push(c, 0x83B124u);  // 005B1A4B push 0x83B124
    c.ecx = c.esp + 0x8u;  // 005B1A50 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B1A59);  // 005B1A54 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005B1A59 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xCD8u);  // 005B1A5F mov eax, [ecx+0xCD8]
    c.edx = c.esp + 0x4u;  // 005B1A65 lea edx, [esp+0x04]
    Push(c, c.edx);  // 005B1A69 push edx
    Push(c, c.eax);  // 005B1A6A push eax
    W32(c.esp + 0x18u, 0x0u);  // 005B1A6B mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9225B4u), 0x005B1A79);  // 005B1A73 call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 005B1A79 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 005B1A7C lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005B1A80 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B1A8D);  // 005B1A88 call 0x0011D640
    c.eax = R32(0x921E54u);  // 005B1A8D mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xCD8u);  // 005B1A92 mov ecx, [eax+0xCD8]
    Push(c, 0x6B97CC00u);  // 005B1A98 push 0x6B97CC00
    Push(c, c.ecx);  // 005B1A9D push ecx
    CallAt(c, R32(0x9225C0u), 0x005B1AA4);  // 005B1A9E call [0x009225C0]
    c.eax = R32(0x921E54u);  // 005B1AA4 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B1AA9 add esp, 0x08
    if (c.eax != 0) {  // 005B1AAE jz 0x005B1AB5
        c.eax = c.eax + 0x4u;  // 005B1AB0 add eax, 0x04
        goto loc_005B1AB7;  // 005B1AB3 jmp 0x005B1AB7
    }
    c.eax = 0u;  // 005B1AB5 xor eax, eax
loc_005B1AB7:
    c.esi = R32(c.eax);  // 005B1AB7 mov esi, [eax]
    Push(c, 0xCu);  // 005B1AB9 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B1AC1);  // 005B1ABB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B1AC1 add esp, 0x04
    if (c.eax != 0) {  // 005B1AC6 jz 0x005B1ADA
        W32(c.eax, 0x7F5BA0u);  // 005B1AC8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x577120u);  // 005B1ACE mov dword ptr [eax+0x04], 0x577120
        W32(c.eax + 0x8u, c.esi);  // 005B1AD5 mov [eax+0x08], esi
        goto loc_005B1ADC;  // 005B1AD8 jmp 0x005B1ADC
    }
    c.eax = 0u;  // 005B1ADA xor eax, eax
loc_005B1ADC:
    Push(c, 0x0u);  // 005B1ADC push 0x00
    Push(c, c.eax);  // 005B1ADE push eax
    Push(c, c.esi);  // 005B1ADF push esi
    Push(c, 0x0u);  // 005B1AE0 push 0x00
    Push(c, 0x0u);  // 005B1AE2 push 0x00
    Push(c, 0x0u);  // 005B1AE4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B1AEC);  // 005B1AE6 call [0x0092216C]
    c.edx = R32(0x921E54u);  // 005B1AEC mov edx, [0x00921E54]
    c.esi = R32(c.edx + 0xCD4u);  // 005B1AF2 mov esi, [edx+0xCD4]
    Push(c, 0xCu);  // 005B1AF8 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B1B00);  // 005B1AFA call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005B1B00 add esp, 0x1C
    if (c.eax != 0) {  // 005B1B05 jz 0x005B1B19
        W32(c.eax, 0x7F5BA0u);  // 005B1B07 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56DEB0u);  // 005B1B0D mov dword ptr [eax+0x04], 0x56DEB0
        W32(c.eax + 0x8u, c.esi);  // 005B1B14 mov [eax+0x08], esi
        goto loc_005B1B1B;  // 005B1B17 jmp 0x005B1B1B
    }
    c.eax = 0u;  // 005B1B19 xor eax, eax
loc_005B1B1B:
    Push(c, 0x0u);  // 005B1B1B push 0x00
    Push(c, c.eax);  // 005B1B1D push eax
    Push(c, c.esi);  // 005B1B1E push esi
    Push(c, 0x0u);  // 005B1B1F push 0x00
    Push(c, 0x0u);  // 005B1B21 push 0x00
    Push(c, 0x0u);  // 005B1B23 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B1B2B);  // 005B1B25 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B1B2B mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B1B30 add esp, 0x18
    if (c.eax != 0) {  // 005B1B35 jz 0x005B1B3C
        c.eax = c.eax + 0x4u;  // 005B1B37 add eax, 0x04
        goto loc_005B1B3E;  // 005B1B3A jmp 0x005B1B3E
    }
    c.eax = 0u;  // 005B1B3C xor eax, eax
loc_005B1B3E:
    c.esi = R32(c.eax);  // 005B1B3E mov esi, [eax]
    Push(c, 0xCu);  // 005B1B40 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B1B48);  // 005B1B42 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B1B48 add esp, 0x04
    if (c.eax != 0) {  // 005B1B4D jz 0x005B1B61
        W32(c.eax, 0x7F5BA0u);  // 005B1B4F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56E120u);  // 005B1B55 mov dword ptr [eax+0x04], 0x56E120
        W32(c.eax + 0x8u, c.esi);  // 005B1B5C mov [eax+0x08], esi
        goto loc_005B1B63;  // 005B1B5F jmp 0x005B1B63
    }
    c.eax = 0u;  // 005B1B61 xor eax, eax
loc_005B1B63:
    Push(c, 0x0u);  // 005B1B63 push 0x00
    Push(c, c.eax);  // 005B1B65 push eax
    Push(c, c.esi);  // 005B1B66 push esi
    Push(c, 0x0u);  // 005B1B67 push 0x00
    Push(c, 0x0u);  // 005B1B69 push 0x00
    Push(c, 0x0u);  // 005B1B6B push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B1B73);  // 005B1B6D call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B1B73 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B1B78 add esp, 0x18
    if (c.eax != 0) {  // 005B1B7D jz 0x005B1B84
        c.eax = c.eax + 0x4u;  // 005B1B7F add eax, 0x04
        goto loc_005B1B86;  // 005B1B82 jmp 0x005B1B86
    }
    c.eax = 0u;  // 005B1B84 xor eax, eax
loc_005B1B86:
    c.esi = R32(c.eax);  // 005B1B86 mov esi, [eax]
    Push(c, 0xCu);  // 005B1B88 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B1B90);  // 005B1B8A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B1B90 add esp, 0x04
    if (c.eax != 0) {  // 005B1B95 jz 0x005B1BA9
        W32(c.eax, 0x7F5BA0u);  // 005B1B97 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B16A0u);  // 005B1B9D mov dword ptr [eax+0x04], 0x5B16A0
        W32(c.eax + 0x8u, c.esi);  // 005B1BA4 mov [eax+0x08], esi
        goto loc_005B1BAB;  // 005B1BA7 jmp 0x005B1BAB
    }
    c.eax = 0u;  // 005B1BA9 xor eax, eax
loc_005B1BAB:
    Push(c, 0x0u);  // 005B1BAB push 0x00
    Push(c, c.eax);  // 005B1BAD push eax
    Push(c, c.esi);  // 005B1BAE push esi
    Push(c, 0x0u);  // 005B1BAF push 0x00
    Push(c, 0x0u);  // 005B1BB1 push 0x00
    Push(c, 0x0u);  // 005B1BB3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B1BBB);  // 005B1BB5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 005B1BBB mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 005B1BBF add esp, 0x18
    W32(c.fs_base, c.ecx);  // 005B1BC2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005B1BC9 pop esi
    c.esp = c.esp + 0x10u;  // 005B1BCA add esp, 0x10
    return Ret(c);  // 005B1BCD ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0056A030) { decomp::BroLvl_libeator_GetOrigin_Unlink(ctx); }
DECOMP_FUNC(0056C2F0) { decomp::BroLvl_libeator_EndOn_GetOrigin(ctx); }
DECOMP_FUNC(00575220) { decomp::BroLvl_liberator_CrouchAtOrigin(ctx); }
DECOMP_FUNC(00598F3A) { decomp::BroLvl_libeator_Wait_RandomFloat_Flak_Hit(ctx); }
DECOMP_FUNC(00599120) { decomp::BroLvl_libeator_Wait_PlaySound_Bombay_Open(ctx); }
DECOMP_FUNC(005B1A00) { decomp::BroLvl_libeator_PlayDialogArray_Ent_ClearFlag400(ctx); }
