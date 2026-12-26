// script / MONS1 mission section, agent 2 round 48: mons1 level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_mons1_RandomFloat_GetOrigin (006E47E0): calls the script interface's Scr_RandomFloat (3 times), the script interface's ScrEnt_GetOrigin, the script interface's Scr_VectorToAngles, the script interface's Scr_AnglesToForward, Vec3_SetScaled, the script interface's GScr_LocationalTraceSurface, the script interface's Scr_SpawnTracer, Scr_StartThread_ent_arrent_vec_i_OMAHEACH, the script interface's Scr_RandomFloat (3 times), the script interface's ScrEnt_GetOrigin, the script interface's Scr_SpawnTracer; sets to 1 the byte +0x88 of an object it holds (the level object for a notify); threads of BroLvl_mons1_HmgBulletImpacts; in an SEH frame, its script strings released
void BroLvl_mons1_RandomFloat_GetOrigin(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006E47E0 push 0xFFFFFFFF
    Push(c, 0x360854u);  // 006E47E2 push 0x360854
    c.eax = R32(c.fs_base);  // 006E47E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E47ED push eax
    W32(c.fs_base, c.esp);  // 006E47EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x78u;  // 006E47F5 sub esp, 0x78
    LoadSS(c, 0, R32(0x922EB8u));  // 006E47F8 movss xmm0, dword ptr [0x00922EB8]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x98u)));  // 006E4800 mov al, byte ptr [esp+0x98]
    ua = (c.eax & 0xFF);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006E4809 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006E480F movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006E4815 movss [esp+0x14], xmm0
    if (ua == 0) goto loc_006E4B90;  // 006E481B jz 0x006E4B90
    Push(c, 0x43480000u);  // 006E4821 push 0x43480000
    CallAt(c, R32(0x922230u), 0x006E482C);  // 006E4826 call [0x00922230]
    FstpF(c, c.esp + 0x8u);  // 006E482C fstp [esp+0x08]
    Push(c, 0x43480000u);  // 006E4830 push 0x43480000
    CallAt(c, R32(0x922230u), 0x006E483B);  // 006E4835 call [0x00922230]
    FstpF(c, c.esp + 0x8u);  // 006E483B fstp [esp+0x08]
    Push(c, 0x42C80000u);  // 006E483F push 0x42C80000
    CallAt(c, R32(0x922230u), 0x006E484A);  // 006E4844 call [0x00922230]
    c.eax = R32(c.esp + 0xA8u);  // 006E484A mov eax, [esp+0xA8]
    LoadSS(c, 0, R32(0x83EF08u));  // 006E4851 movss xmm0, dword ptr [0x0083EF08]
    { uint32_t ea = (uint32_t)(0x83EB90u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006E4859 fsubr [0x0083EB90]
    c.xmm[1] = c.xmm[0];  // 006E485F movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xCu);  // 006E4862 subss xmm1, [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 006E4868 subss xmm0, [esp+0x10]
    FstpF(c, c.esp + 0x14u);  // 006E486E fstp [esp+0x14]
    Push(c, c.eax);  // 006E4872 push eax
    c.ecx = c.esp + 0x4Cu;  // 006E4873 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 006E4877 push ecx
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 006E4878 movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006E487E movss [esp+0x48], xmm0
    CallAt(c, R32(0x922B20u), 0x006E488A);  // 006E4884 call [0x00922B20]
    c.edx = R32(c.eax);  // 006E488A mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006E488C mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 006E488F mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 006E4893 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 006E4896 movss xmm2, dword ptr [esp+0x2C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x44u));  // 006E489C addss xmm2, [esp+0x44]
    W32(c.esp + 0x30u, c.ecx);  // 006E48A2 mov [esp+0x30], ecx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 006E48A6 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x48u));  // 006E48AC addss xmm1, [esp+0x48]
    W32(c.esp + 0x34u, c.edx);  // 006E48B2 mov [esp+0x34], edx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006E48B6 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 006E48BC addss xmm0, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 006E48C2 movss [esp+0x2C], xmm2
    c.eax = R32(c.esp + 0x2Cu);  // 006E48C8 mov eax, [esp+0x2C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006E48CC movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 006E48D2 mov edx, [esp+0x34]
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 006E48D6 movss [esp+0x30], xmm1
    c.ecx = R32(c.esp + 0x30u);  // 006E48DC mov ecx, [esp+0x30]
    W32(c.esp + 0x20u, c.eax);  // 006E48E0 mov [esp+0x20], eax
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 006E48E4 movss xmm2, dword ptr [esp+0x20]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0xA0u);  // 006E48EA subss xmm2, [esp+0xA0]
    W32(c.esp + 0x24u, c.ecx);  // 006E48F3 mov [esp+0x24], ecx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 006E48F7 movss xmm1, dword ptr [esp+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xA4u);  // 006E48FD subss xmm1, [esp+0xA4]
    W32(c.esp + 0x28u, c.edx);  // 006E4906 mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 006E490A movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xA8u);  // 006E4910 subss xmm0, [esp+0xA8]
    c.eax = c.esp + 0x44u;  // 006E4919 lea eax, [esp+0x44]
    Push(c, c.eax);  // 006E491D push eax
    c.ecx = c.esp + 0x30u;  // 006E491E lea ecx, [esp+0x30]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006E4922 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006E4928 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 006E4930 push ecx
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 006E4931 movss [esp+0x4C], xmm2
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 006E4937 movss [esp+0x50], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006E493D movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006E4943 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006E4949 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922284u), 0x006E4955);  // 006E494F call [0x00922284]
    c.edx = R32(c.esp + 0x34u);  // 006E4955 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 006E4959 mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 006E495D mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(0x922EB8u));  // 006E4961 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x40u, c.edx);  // 006E4969 mov [esp+0x40], edx
    c.edx = c.esp + 0x40u;  // 006E496D lea edx, [esp+0x40]
    W32(c.esp + 0x44u, c.eax);  // 006E4971 mov [esp+0x44], eax
    Push(c, c.edx);  // 006E4975 push edx
    c.eax = c.esp + 0x38u;  // 006E4976 lea eax, [esp+0x38]
    Push(c, c.eax);  // 006E497A push eax
    W32(c.esp + 0x50u, c.ecx);  // 006E497B mov [esp+0x50], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006E497F movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006E4985 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006E498B movss [esp+0x44], xmm0
    CallAt(c, R32(0x922290u), 0x006E4997);  // 006E4991 call [0x00922290]
    c.esp = c.esp + 0x20u;  // 006E4997 add esp, 0x20
    W32(c.esp + 0xCu, c.esp);  // 006E499A mov [esp+0x0C], esp
    c.eax = c.esp;  // 006E499E mov eax, esp
    LoadSS(c, 0, R32(0x83EC28u));  // 006E49A0 movss xmm0, dword ptr [0x0083EC28]
    c.edx = R32(c.esp + 0x1Cu);  // 006E49A8 mov edx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 006E49AC sub esp, 0x0C
    W32(c.eax, c.xmm[0].u[0]);  // 006E49AF movss [eax], xmm0
    c.eax = R32(c.esp + 0x2Cu);  // 006E49B3 mov eax, [esp+0x2C]
    c.ecx = c.esp;  // 006E49B7 mov ecx, esp
    W32(c.ecx, c.edx);  // 006E49B9 mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 006E49BB mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 006E49BF mov [ecx+0x04], eax
    c.eax = c.esp + 0x4Cu;  // 006E49C2 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 006E49C6 push eax
    W32(c.ecx + 0x8u, c.edx);  // 006E49C7 mov [ecx+0x08], edx
    CallAt(c, 0x00182090, 0x006E49CF);  // 006E49CA call 0x00182090
    LoadSS(c, 2, R32(c.eax));  // 006E49CF movss xmm2, dword ptr [eax]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 006E49D3 movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 006E49D8 movss xmm1, dword ptr [eax+0x04]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0xA0u));  // 006E49DD addss xmm2, [esp+0xA0]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xA8u));  // 006E49E6 addss xmm0, [esp+0xA8]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0xA4u));  // 006E49EF addss xmm1, [esp+0xA4]
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 006E49F8 movss [esp+0x2C], xmm2
    c.ecx = R32(c.esp + 0x2Cu);  // 006E49FE mov ecx, [esp+0x2C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006E4A02 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006E4A08 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x34u);  // 006E4A10 mov eax, [esp+0x34]
    c.esp = c.esp + 0x14u;  // 006E4A14 add esp, 0x14
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 006E4A17 movss [esp+0x1C], xmm1
    c.edx = R32(c.esp + 0x1Cu);  // 006E4A1D mov edx, [esp+0x1C]
    W32(c.esp + 0xCu, c.ecx);  // 006E4A21 mov [esp+0x0C], ecx
    Push(c, 0x0u);  // 006E4A25 push 0x00
    c.ecx = c.esp + 0x78u;  // 006E4A27 lea ecx, [esp+0x78]
    W32(c.esp + 0x14u, c.edx);  // 006E4A2B mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.eax);  // 006E4A2F mov [esp+0x18], eax
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 006E4A33 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006E4A39 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 006E4A3F movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, 0x0u);  // 006E4A45 mov dword ptr [esp+0x68], 0x00
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006E4A4D movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 006E4A53 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 006E4A59 movss [esp+0x74], xmm0
    CallAt(c, 0x0011D5D0, 0x006E4A64);  // 006E4A5F call 0x0011D5D0
    c.ecx = R32(0x922E84u);  // 006E4A64 mov ecx, [0x00922E84]
    Push(c, c.ecx);  // 006E4A6A push ecx
    Push(c, 0x0u);  // 006E4A6B push 0x00
    c.edx = c.esp + 0x14u;  // 006E4A6D lea edx, [esp+0x14]
    Push(c, c.edx);  // 006E4A71 push edx
    c.eax = c.esp + 0x98u;  // 006E4A72 lea eax, [esp+0x98]
    Push(c, c.eax);  // 006E4A79 push eax
    c.ecx = c.esp + 0x64u;  // 006E4A7A lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 006E4A7E push ecx
    W32(c.esp + 0x94u, 0x0u);  // 006E4A7F mov dword ptr [esp+0x94], 0x00
    CallAt(c, R32(0x922414u), 0x006E4A90);  // 006E4A8A call [0x00922414]
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 006E4A90 movss xmm1, dword ptr [esp+0x6C]
    LoadSS(c, 0, R32(0x922EB8u));  // 006E4A96 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x14u;  // 006E4A9E add esp, 0x14
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006E4AA4 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006E4ACC;  // 006E4AA8 jp 0x006E4ACC
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 006E4AAA movss xmm1, dword ptr [esp+0x5C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006E4AB3 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006E4ACC;  // 006E4AB7 jp 0x006E4ACC
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 006E4AB9 movss xmm1, dword ptr [esp+0x60]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006E4AC2 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006E4B77;  // 006E4AC6 jnp 0x006E4B77
loc_006E4ACC:
    c.edx = R32(c.esp + 0x58u);  // 006E4ACC mov edx, [esp+0x58]
    c.ecx = R32(c.esp + 0x60u);  // 006E4AD0 mov ecx, [esp+0x60]
    c.eax = R32(c.esp + 0x5Cu);  // 006E4AD4 mov eax, [esp+0x5C]
    W32(c.esp + 0x30u, c.edx);  // 006E4AD8 mov [esp+0x30], edx
    c.edx = R32(c.esp + 0x68u);  // 006E4ADC mov edx, [esp+0x68]
    W32(c.esp + 0x38u, c.ecx);  // 006E4AE0 mov [esp+0x38], ecx
    c.ecx = R32(c.esp + 0x70u);  // 006E4AE4 mov ecx, [esp+0x70]
    W32(c.esp + 0x18u, c.edx);  // 006E4AE8 mov [esp+0x18], edx
    W32(c.esp + 0x34u, c.eax);  // 006E4AEC mov [esp+0x34], eax
    c.eax = R32(c.esp + 0x6Cu);  // 006E4AF0 mov eax, [esp+0x6C]
    c.edx = c.esp + 0x74u;  // 006E4AF4 lea edx, [esp+0x74]
    W32(c.esp + 0x20u, c.ecx);  // 006E4AF8 mov [esp+0x20], ecx
    Push(c, c.edx);  // 006E4AFC push edx
    c.ecx = c.esp + 0x4u;  // 006E4AFD lea ecx, [esp+0x04]
    W32(c.esp + 0x20u, c.eax);  // 006E4B01 mov [esp+0x20], eax
    CallAt(c, 0x0011D5E0, 0x006E4B0A);  // 006E4B05 call 0x0011D5E0
    c.eax = c.esp + 0x30u;  // 006E4B0A lea eax, [esp+0x30]
    Push(c, c.eax);  // 006E4B0E push eax
    c.ecx = c.esp + 0x90u;  // 006E4B0F lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 006E4B16 push ecx
    W8(c.esp + 0x88u, uint8_t(0x1u));  // 006E4B17 mov byte ptr [esp+0x88], 0x01
    CallAt(c, R32(0x922454u), 0x006E4B25);  // 006E4B1F call [0x00922454]
    c.eax = R32(0x921FDCu);  // 006E4B25 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006E4B2A add esp, 0x08
    if (c.eax != 0) {  // 006E4B2F jz 0x006E4B36
        c.eax = c.eax + 0x4u;  // 006E4B31 add eax, 0x04
        goto loc_006E4B38;  // 006E4B34 jmp 0x006E4B38
    }
    c.eax = 0u;  // 006E4B36 xor eax, eax
loc_006E4B38:
    c.eax = R32(c.eax);  // 006E4B38 mov eax, [eax]
    c.edx = c.esp + 0x18u;  // 006E4B3A lea edx, [esp+0x18]
    Push(c, c.edx);  // 006E4B3E push edx
    c.ecx = c.esp + 0x4u;  // 006E4B3F lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 006E4B43 push ecx
    c.edx = c.esp + 0x38u;  // 006E4B44 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006E4B48 push edx
    Push(c, c.ecx);  // 006E4B49 push ecx
    c.ecx = c.esp;  // 006E4B4A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006E4B4C mov [esp+0x18], esp
    Push(c, 0x6DE5C0u);  // 006E4B50 push 0x6DE5C0
    Push(c, 0x0u);  // 006E4B55 push 0x00
    Push(c, 0x0u);  // 006E4B57 push 0x00
    Push(c, 0x0u);  // 006E4B59 push 0x00
    Push(c, 0x0u);  // 006E4B5B push 0x00
    W32(c.ecx, c.eax);  // 006E4B5D mov [ecx], eax
    CallAt(c, 0x006D1370, 0x006E4B64);  // 006E4B5F call 0x006D1370
    c.esp = c.esp + 0x24u;  // 006E4B64 add esp, 0x24
    c.ecx = c.esp;  // 006E4B67 lea ecx, [esp]
    W8(c.esp + 0x80u, uint8_t(0x0u));  // 006E4B6A mov byte ptr [esp+0x80], 0x00
    CallAt(c, 0x0011D640, 0x006E4B77);  // 006E4B72 call 0x0011D640
loc_006E4B77:
    c.ecx = c.esp + 0x74u;  // 006E4B77 lea ecx, [esp+0x74]
    W32(c.esp + 0x80u, 0xFFFFFFFFu);  // 006E4B7B mov dword ptr [esp+0x80], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E4B8B);  // 006E4B86 call 0x0011D640
    goto loc_006E4C6B;  // 006E4B8B jmp 0x006E4C6B
loc_006E4B90:
    Push(c, 0x41800000u);  // 006E4B90 push 0x41800000
    CallAt(c, R32(0x922230u), 0x006E4B9B);  // 006E4B95 call [0x00922230]
    FstpF(c, c.esp + 0x8u);  // 006E4B9B fstp [esp+0x08]
    Push(c, 0x41800000u);  // 006E4B9F push 0x41800000
    CallAt(c, R32(0x922230u), 0x006E4BAA);  // 006E4BA4 call [0x00922230]
    LoadSS(c, 0, R32(0x83EBB8u));  // 006E4BAA movss xmm0, dword ptr [0x0083EBB8]
    FstpF(c, c.esp + 0x10u);  // 006E4BB2 fstp [esp+0x10]
    c.xmm[1] = c.xmm[0];  // 006E4BB6 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x10u);  // 006E4BB9 subss xmm1, [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xCu);  // 006E4BBF subss xmm0, [esp+0x0C]
    Push(c, 0x42000000u);  // 006E4BC5 push 0x42000000
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 006E4BCA movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006E4BD0 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922230u), 0x006E4BDC);  // 006E4BD6 call [0x00922230]
    c.ecx = R32(c.esp + 0xA8u);  // 006E4BDC mov ecx, [esp+0xA8]
    { uint32_t ea = (uint32_t)(0x83EEACu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006E4BE3 fadd [0x0083EEAC]
    Push(c, c.ecx);  // 006E4BE9 push ecx
    c.edx = c.esp + 0x58u;  // 006E4BEA lea edx, [esp+0x58]
    Push(c, c.edx);  // 006E4BEE push edx
    FstpF(c, c.esp + 0x40u);  // 006E4BEF fstp [esp+0x40]
    CallAt(c, R32(0x922B20u), 0x006E4BF9);  // 006E4BF3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006E4BF9 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006E4BFB mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006E4BFE mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 006E4C01 mov [esp+0x2C], ecx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 006E4C05 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x38u));  // 006E4C0B addss xmm0, [esp+0x38]
    W32(c.esp + 0x30u, c.edx);  // 006E4C11 mov [esp+0x30], edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006E4C15 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 006E4C1B movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 006E4C21 addss xmm0, [esp+0x3C]
    c.ecx = R32(c.esp + 0x44u);  // 006E4C27 mov ecx, [esp+0x44]
    W32(c.esp + 0x34u, c.eax);  // 006E4C2B mov [esp+0x34], eax
    x87_push(c, double(F(c.esp + 0x34u)));  // 006E4C2F fld [esp+0x34]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006E4C33 fadd [esp+0x40]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006E4C37 movss [esp+0x48], xmm0
    c.edx = R32(c.esp + 0x48u);  // 006E4C3D mov edx, [esp+0x48]
    W32(c.esp + 0x20u, c.ecx);  // 006E4C41 mov [esp+0x20], ecx
    c.ecx = c.esp + 0x20u;  // 006E4C45 lea ecx, [esp+0x20]
    FstpF(c, c.esp + 0x4Cu);  // 006E4C49 fstp [esp+0x4C]
    c.eax = R32(c.esp + 0x4Cu);  // 006E4C4D mov eax, [esp+0x4C]
    W32(c.esp + 0x24u, c.edx);  // 006E4C51 mov [esp+0x24], edx
    Push(c, c.ecx);  // 006E4C55 push ecx
    c.edx = c.esp + 0xA4u;  // 006E4C56 lea edx, [esp+0xA4]
    Push(c, c.edx);  // 006E4C5D push edx
    W32(c.esp + 0x30u, c.eax);  // 006E4C5E mov [esp+0x30], eax
    CallAt(c, R32(0x922454u), 0x006E4C68);  // 006E4C62 call [0x00922454]
    c.esp = c.esp + 0x1Cu;  // 006E4C68 add esp, 0x1C
loc_006E4C6B:
    c.eax = R32(c.esp + 0x88u);  // 006E4C6B mov eax, [esp+0x88]
    c.edx = R32(c.esp + 0xCu);  // 006E4C72 mov edx, [esp+0x0C]
    c.ecx = c.eax;  // 006E4C76 mov ecx, eax
    W32(c.ecx, c.edx);  // 006E4C78 mov [ecx], edx
    c.edx = R32(c.esp + 0x10u);  // 006E4C7A mov edx, [esp+0x10]
    W32(c.ecx + 0x4u, c.edx);  // 006E4C7E mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x14u);  // 006E4C81 mov edx, [esp+0x14]
    W32(c.ecx + 0x8u, c.edx);  // 006E4C85 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x78u);  // 006E4C88 mov ecx, [esp+0x78]
    W32(c.fs_base, c.ecx);  // 006E4C8C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x84u;  // 006E4C93 add esp, 0x84
    return Ret(c);  // 006E4C99 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006E47E0) { decomp::BroLvl_mons1_RandomFloat_GetOrigin(ctx); }
