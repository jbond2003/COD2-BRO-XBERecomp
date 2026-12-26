// script / LIBEATOR mission section, agent 1 round 79: libeator level script functions (one per code shape; the functions of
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

// BroLvl_liberator_WaitTillLoop_56BDA0 (0056BDA0): calls ScrField_h226a4d8b_LIBEATOR_56B5D0, Scr_WaitTill; the script interface's 0x922188, 0x922BA4, 0x922B20, 0x92222C, 0x922230, 0x922794; a loop; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitTillLoop_56BDA0(X86Context& c) {
    c.esp = c.esp - 0x44u;  // 0056BDA0 sub esp, 0x44
    LoadSS(c, 0, R32(0x922EB8u));  // 0056BDA3 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebx);  // 0056BDAB push ebx
    Push(c, c.ebp);  // 0056BDAC push ebp
    Push(c, c.esi);  // 0056BDAD push esi
    c.esi = R32(c.esp + 0x54u);  // 0056BDAE mov esi, [esp+0x54]
    Push(c, c.edi);  // 0056BDB2 push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0056BDB3 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0056BDB9 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0056BDBF movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 0056BDC5 movss xmm0, dword ptr [0x00922EAC]
    Push(c, 0x6730AE8u);  // 0056BDCD push 0x6730AE8
    Push(c, c.esi);  // 0056BDD2 push esi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0056BDD3 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922188u), 0x0056BDDF);  // 0056BDD9 call [0x00922188]
    Push(c, 0x67D29A7u);  // 0056BDDF push 0x67D29A7
    Push(c, c.esi);  // 0056BDE4 push esi
    CallAt(c, R32(0x922188u), 0x0056BDEB);  // 0056BDE5 call [0x00922188]
    Push(c, 0x1D084530u);  // 0056BDEB push 0x1D084530
    Push(c, c.esi);  // 0056BDF0 push esi
    CallAt(c, R32(0x922188u), 0x0056BDF7);  // 0056BDF1 call [0x00922188]
    c.xmm[0] = X86Xmm{};  // 0056BDF7 xorps xmm0, xmm0
    c.esp = c.esp + 0xCu;  // 0056BDFA add esp, 0x0C
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0056BDFD movss [esp+0x3C], xmm0
    c.ecx = R32(c.esp + 0x3Cu);  // 0056BE03 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 0056BE07 mov eax, esp
    W32(c.eax, c.ecx);  // 0056BE09 mov [eax], ecx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0056BE0B movss [esp+0x40], xmm0
    c.edx = R32(c.esp + 0x40u);  // 0056BE11 mov edx, [esp+0x40]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0056BE15 movss [esp+0x44], xmm0
    c.ecx = R32(c.esp + 0x44u);  // 0056BE1B mov ecx, [esp+0x44]
    W32(c.eax + 0x4u, c.edx);  // 0056BE1F mov [eax+0x04], edx
    Push(c, c.esi);  // 0056BE22 push esi
    W32(c.eax + 0x8u, c.ecx);  // 0056BE23 mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x0056BE2C);  // 0056BE26 call [0x00922BA4]
    c.edx = c.esp + 0x4Cu;  // 0056BE2C lea edx, [esp+0x4C]
    Push(c, c.esi);  // 0056BE30 push esi
    Push(c, c.edx);  // 0056BE31 push edx
    CallAt(c, R32(0x922B20u), 0x0056BE38);  // 0056BE32 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056BE38 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0056BE3A mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0056BE3E mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0056BE41 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0056BE45 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.eax);  // 0056BE48 mov [esp+0x44], eax
    c.esp = c.esp + 0x14u;  // 0056BE4C add esp, 0x14
    c.eax = c.esp;  // 0056BE4F mov eax, esp
    W32(c.eax, c.esi);  // 0056BE51 mov [eax], esi
    CallAt(c, 0x0056B5D0, 0x0056BE58);  // 0056BE53 call 0x0056B5D0
    c.ecx = R32(c.esp + 0x28u);  // 0056BE58 mov ecx, [esp+0x28]
    c.ebp = R32(c.esp + 0x14u);  // 0056BE5C mov ebp, [esp+0x14]
    W32(c.eax, c.ecx);  // 0056BE60 mov [eax], ecx
    c.edx = R32(c.esp + 0x2Cu);  // 0056BE62 mov edx, [esp+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 0056BE66 mov [eax+0x04], edx
    c.ecx = R32(c.esp + 0x30u);  // 0056BE69 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 0056BE6D add esp, 0x04
    W32(c.eax + 0x8u, c.ecx);  // 0056BE70 mov [eax+0x08], ecx
loc_0056BE73:
    Push(c, 0x2u);  // 0056BE73 push 0x02
    CallAt(c, R32(0x92222Cu), 0x0056BE7B);  // 0056BE75 call [0x0092222C]
    c.ebx = c.eax;  // 0056BE7B mov ebx, eax
    c.esp = c.esp + 0x4u;  // 0056BE7D add esp, 0x04
    c.ebx = c.ebx + 1u;  // 0056BE80 inc ebx
    c.eax = 0u;  // 0056BE81 xor eax, eax
    c.edi = 0u;  // 0056BE83 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 0056BE87 setnle al
    if (c.eax == 0) goto loc_0056BFAD;  // 0056BE8C jz 0x0056BFAD
loc_0056BE92:
    Push(c, 0x44000000u);  // 0056BE92 push 0x44000000
    CallAt(c, R32(0x922230u), 0x0056BE9D);  // 0056BE97 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83ECF4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056BE9D fsubr [0x0083ECF4]
    Push(c, 0x43000000u);  // 0056BEA3 push 0x43000000
    FstpF(c, c.esp + 0x20u);  // 0056BEA8 fstp [esp+0x20]
    CallAt(c, R32(0x922230u), 0x0056BEB2);  // 0056BEAC call [0x00922230]
    { uint32_t ea = (uint32_t)(0x7E5BF0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056BEB2 fsubr [0x007E5BF0]
    Push(c, 0x43800000u);  // 0056BEB8 push 0x43800000
    FstpF(c, c.esp + 0x20u);  // 0056BEBD fstp [esp+0x20]
    CallAt(c, R32(0x922230u), 0x0056BEC7);  // 0056BEC1 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056BEC7 fsubr [0x0083EBE8]
    Push(c, 0x40800000u);  // 0056BECD push 0x40800000
    FstpF(c, c.esp + 0x68u);  // 0056BED2 fstp [esp+0x68]
    CallAt(c, R32(0x922230u), 0x0056BEDC);  // 0056BED6 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x7BD0C8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056BEDC fadd [0x007BD0C8]
    Push(c, 0x3F800000u);  // 0056BEE2 push 0x3F800000
    FstpF(c, c.esp + 0x24u);  // 0056BEE7 fstp [esp+0x24]
    CallAt(c, R32(0x922230u), 0x0056BEF1);  // 0056BEEB call [0x00922230]
    c.edx = c.esp + 0x5Cu;  // 0056BEF1 lea edx, [esp+0x5C]
    Push(c, c.esi);  // 0056BEF5 push esi
    FstpF(c, c.esp + 0x38u);  // 0056BEF6 fstp [esp+0x38]
    Push(c, c.edx);  // 0056BEFA push edx
    CallAt(c, R32(0x922B20u), 0x0056BF01);  // 0056BEFB call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056BF01 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056BF03 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056BF06 mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.ecx);  // 0056BF09 mov [esp+0x4C], ecx
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 0056BF0D movss xmm2, dword ptr [esp+0x4C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x34u));  // 0056BF13 addss xmm2, [esp+0x34]
    W32(c.esp + 0x50u, c.edx);  // 0056BF19 mov [esp+0x50], edx
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0056BF1D movss xmm1, dword ptr [esp+0x50]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x30u));  // 0056BF23 addss xmm1, [esp+0x30]
    W32(c.esp + 0x54u, c.eax);  // 0056BF29 mov [esp+0x54], eax
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 0056BF2D movss xmm0, dword ptr [esp+0x54]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x74u));  // 0056BF33 addss xmm0, [esp+0x74]
    Push(c, 0x3F800000u);  // 0056BF39 push 0x3F800000
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 0056BF3E movss [esp+0x5C], xmm2
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 0056BF44 movss [esp+0x60], xmm1
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0056BF4A movss [esp+0x64], xmm0
    CallAt(c, R32(0x922230u), 0x0056BF56);  // 0056BF50 call [0x00922230]
    c.ebp = R32(c.esp + 0x30u);  // 0056BF56 mov ebp, [esp+0x30]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056BF5A fadd [0x0083EB20]
    c.esp = c.esp + 0x20u;  // 0056BF60 add esp, 0x20
    c.edx = c.esp + 0x3Cu;  // 0056BF63 lea edx, [esp+0x3C]
    FstpF(c, c.esp + 0x1Cu);  // 0056BF67 fstp [esp+0x1C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0056BF6B mov ecx, [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x20u)));  // 0056BF6F fld [esp+0x20]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056BF73 fadd [0x0083EB20]
    Push(c, c.ecx);  // 0056BF79 push ecx
    Push(c, c.ecx);  // 0056BF7A push ecx
    FstpF(c, c.esp);  // 0056BF7B fstp [esp]
    Push(c, c.ebp);  // 0056BF7E push ebp
    Push(c, c.edx);  // 0056BF7F push edx
    Push(c, c.esi);  // 0056BF80 push esi
    CallAt(c, R32(0x922794u), 0x0056BF87);  // 0056BF81 call [0x00922794]
    c.esp = c.esp + 0x14u;  // 0056BF87 add esp, 0x14
    c.eax = 0x2A63B2D6u;  // 0056BF8A mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 0056BF8F push eax
    Push(c, c.ecx);  // 0056BF90 push ecx
    c.eax = c.esp;  // 0056BF91 mov eax, esp
    W32(c.eax, c.esi);  // 0056BF93 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056BF9A);  // 0056BF95 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0056BF9A add esp, 0x08
    c.edi = c.edi + 1u;  // 0056BF9D inc edi
    c.eax = 0u;  // 0056BF9E xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ebx)) ? 1u : 0u);  // 0056BFA2 setl al
    if (c.eax != 0) goto loc_0056BE92;  // 0056BFA7 jnz 0x0056BE92
loc_0056BFAD:
    Push(c, 0x3F800000u);  // 0056BFAD push 0x3F800000
    Push(c, 0x3F800000u);  // 0056BFB2 push 0x3F800000
    Push(c, c.ebp);  // 0056BFB7 push ebp
    c.eax = c.esp + 0x30u;  // 0056BFB8 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0056BFBC push eax
    Push(c, c.esi);  // 0056BFBD push esi
    CallAt(c, R32(0x922794u), 0x0056BFC4);  // 0056BFBE call [0x00922794]
    c.esp = c.esp + 0x14u;  // 0056BFC4 add esp, 0x14
    c.eax = 0x2A63B2D6u;  // 0056BFC7 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 0056BFCC push eax
    Push(c, c.ecx);  // 0056BFCD push ecx
    c.eax = c.esp;  // 0056BFCE mov eax, esp
    W32(c.eax, c.esi);  // 0056BFD0 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056BFD7);  // 0056BFD2 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0056BFD7 add esp, 0x08
    goto loc_0056BE73;  // 0056BFDA jmp 0x0056BE73
}

// BroLvl_liberator_WaitTillLoop_56C500 (0056C500): a piece of FUN_0056c2f0 (+0x210); calls ScrField_h226a4d8b_LIBEATOR_56B8E0, Scr_WaitTill, Scr_Wait; the script interface's 0x922188, 0x922BA0, 0x922230, 0x9227A8, 0x9221A4; a loop; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitTillLoop_56C500(X86Context& c) {
    c.esp = c.esp - 0xC8u;  // 0056C500 sub esp, 0xC8
    Push(c, c.ebx);  // 0056C506 push ebx
    Push(c, c.ebp);  // 0056C507 push ebp
    Push(c, c.esi);  // 0056C508 push esi
    c.esi = R32(c.esp + 0xD8u);  // 0056C509 mov esi, [esp+0xD8]
    Push(c, c.edi);  // 0056C510 push edi
    Push(c, 0x6730AE8u);  // 0056C511 push 0x6730AE8
    Push(c, c.esi);  // 0056C516 push esi
    CallAt(c, R32(0x922188u), 0x0056C51D);  // 0056C517 call [0x00922188]
    Push(c, 0x67D29A7u);  // 0056C51D push 0x67D29A7
    Push(c, c.esi);  // 0056C522 push esi
    CallAt(c, R32(0x922188u), 0x0056C529);  // 0056C523 call [0x00922188]
    Push(c, 0x1D084530u);  // 0056C529 push 0x1D084530
    Push(c, c.esi);  // 0056C52E push esi
    CallAt(c, R32(0x922188u), 0x0056C535);  // 0056C52F call [0x00922188]
    c.eax = c.esp + 0x48u;  // 0056C535 lea eax, [esp+0x48]
    Push(c, c.esi);  // 0056C539 push esi
    Push(c, c.eax);  // 0056C53A push eax
    CallAt(c, R32(0x922BA0u), 0x0056C541);  // 0056C53B call [0x00922BA0]
    c.edi = R32(c.eax);  // 0056C541 mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 0056C543 mov ebx, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 0056C546 mov ebp, [eax+0x08]
    c.esp = c.esp + 0x1Cu;  // 0056C549 add esp, 0x1C
    c.eax = c.esp;  // 0056C54C mov eax, esp
    W32(c.eax, c.esi);  // 0056C54E mov [eax], esi
    CallAt(c, 0x0056B8E0, 0x0056C555);  // 0056C550 call 0x0056B8E0
    W32(c.eax, c.edi);  // 0056C555 mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 0056C557 mov [eax+0x04], ebx
    c.ebx = 0xAE6D9D1Du;  // 0056C55A mov ebx, 0xAE6D9D1D
    W32(c.eax + 0x8u, c.ebp);  // 0056C55F mov [eax+0x08], ebp
    c.esp = c.esp + 0x4u;  // 0056C562 add esp, 0x04
    c.ebp = c.ebx;  // 0056C565 mov ebp, ebx
    goto loc_0056C570;  // 0056C567 jmp 0x0056C570
loc_0056C570:
    Push(c, 0x40A00000u);  // 0056C570 push 0x40A00000
    CallAt(c, R32(0x922230u), 0x0056C57B);  // 0056C575 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056C57B fsubr [0x0083EBA8]
    Push(c, 0x40400000u);  // 0056C581 push 0x40400000
    FstpF(c, c.esp + 0x20u);  // 0056C586 fstp [esp+0x20]
    CallAt(c, R32(0x922230u), 0x0056C590);  // 0056C58A call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056C590 fsubr [0x0083EB20]
    Push(c, 0x41100000u);  // 0056C596 push 0x41100000
    FstpF(c, c.esp + 0x20u);  // 0056C59B fstp [esp+0x20]
    CallAt(c, R32(0x922230u), 0x0056C5A5);  // 0056C59F call [0x00922230]
    { uint32_t ea = (uint32_t)(0x7BD0C8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056C5A5 fsubr [0x007BD0C8]
    Push(c, 0x40000000u);  // 0056C5AB push 0x40000000
    FstpF(c, c.esp + 0x2Cu);  // 0056C5B0 fstp [esp+0x2C]
    CallAt(c, R32(0x922230u), 0x0056C5BA);  // 0056C5B4 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056C5BA fadd [0x0083EC9C]
    Push(c, 0x3F000000u);  // 0056C5C0 push 0x3F000000
    FstpF(c, c.esp + 0x38u);  // 0056C5C5 fstp [esp+0x38]
    CallAt(c, R32(0x922230u), 0x0056C5CF);  // 0056C5C9 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056C5CF fadd [0x0083EB24]
    c.ecx = c.esp + 0xA4u;  // 0056C5D5 lea ecx, [esp+0xA4]
    Push(c, c.esi);  // 0056C5DC push esi
    FstpF(c, c.esp + 0x40u);  // 0056C5DD fstp [esp+0x40]
    Push(c, c.ecx);  // 0056C5E1 push ecx
    CallAt(c, R32(0x922BA0u), 0x0056C5E8);  // 0056C5E2 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0056C5E8 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0056C5EA mov ecx, [eax+0x04]
    W32(c.esp + 0xA0u, c.edx);  // 0056C5ED mov [esp+0xA0], edx
    c.edx = R32(c.eax + 0x8u);  // 0056C5F4 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x38u);  // 0056C5F7 mov eax, [esp+0x38]
    W32(c.esp + 0xA4u, c.ecx);  // 0056C5FB mov [esp+0xA4], ecx
    W32(c.esp + 0xA8u, c.edx);  // 0056C602 mov [esp+0xA8], edx
    LoadSS(c, 0, R32(c.esp + 0xA8u));  // 0056C609 movss xmm0, dword ptr [esp+0xA8]
    c.ecx = c.esp + 0xC4u;  // 0056C612 lea ecx, [esp+0xC4]
    W32(c.esp + 0x2Cu, c.eax);  // 0056C619 mov [esp+0x2C], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 0056C61D addss xmm0, [esp+0x2C]
    Push(c, c.esi);  // 0056C623 push esi
    Push(c, c.ecx);  // 0056C624 push ecx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0056C625 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922BA0u), 0x0056C631);  // 0056C62B call [0x00922BA0]
    c.edx = R32(c.eax);  // 0056C631 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0056C633 mov ecx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.edx);  // 0056C636 mov [esp+0x6C], edx
    c.edx = R32(c.eax + 0x8u);  // 0056C63A mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x38u);  // 0056C63D mov eax, [esp+0x38]
    W32(c.esp + 0x70u, c.ecx);  // 0056C641 mov [esp+0x70], ecx
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 0056C645 movss xmm0, dword ptr [esp+0x70]
    c.ecx = c.esp + 0xE4u;  // 0056C64B lea ecx, [esp+0xE4]
    W32(c.esp + 0x34u, c.eax);  // 0056C652 mov [esp+0x34], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 0056C656 addss xmm0, [esp+0x34]
    Push(c, c.esi);  // 0056C65C push esi
    Push(c, c.ecx);  // 0056C65D push ecx
    W32(c.esp + 0x7Cu, c.edx);  // 0056C65E mov [esp+0x7C], edx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0056C662 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922BA0u), 0x0056C66E);  // 0056C668 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0056C66E mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0056C670 mov ecx, [eax+0x04]
    W32(c.esp + 0x68u, c.edx);  // 0056C673 mov [esp+0x68], edx
    c.edx = R32(c.eax + 0x8u);  // 0056C677 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x44u);  // 0056C67A mov eax, [esp+0x44]
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 0056C67E movss xmm0, dword ptr [esp+0x68]
    W32(c.esp + 0x3Cu, c.eax);  // 0056C684 mov [esp+0x3C], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 0056C688 addss xmm0, [esp+0x3C]
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0056C68E movss [esp+0x8C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0056C697 movss xmm0, dword ptr [esp+0x4C]
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0056C69D movss [esp+0x90], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0056C6A6 movss xmm0, dword ptr [esp+0x58]
    Push(c, 0x3F000000u);  // 0056C6AC push 0x3F000000
    W32(c.esp + 0x70u, c.ecx);  // 0056C6B1 mov [esp+0x70], ecx
    W32(c.esp + 0x74u, c.edx);  // 0056C6B5 mov [esp+0x74], edx
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 0056C6B9 movss [esp+0x98], xmm0
    Push(c, 0x3F800000u);  // 0056C6C2 push 0x3F800000
    c.edi = R32(c.esp + 0x58u);  // 0056C6C7 mov edi, [esp+0x58]
    Push(c, c.edi);  // 0056C6CB push edi
    c.ecx = c.esp + 0x98u;  // 0056C6CC lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 0056C6D3 push ecx
    Push(c, c.esi);  // 0056C6D4 push esi
    CallAt(c, R32(0x9227A8u), 0x0056C6DB);  // 0056C6D5 call [0x009227A8]
    c.esp = c.esp + 0x40u;  // 0056C6DB add esp, 0x40
    Push(c, c.ebx);  // 0056C6DE push ebx
    Push(c, c.ecx);  // 0056C6DF push ecx
    c.eax = c.esp;  // 0056C6E0 mov eax, esp
    W32(c.eax, c.esi);  // 0056C6E2 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056C6E9);  // 0056C6E4 call 0x0011E570
    c.edx = R32(c.esp + 0x30u);  // 0056C6E9 mov edx, [esp+0x30]
    Push(c, c.edx);  // 0056C6ED push edx
    CallAt(c, 0x0011E4F0, 0x0056C6F3);  // 0056C6EE call 0x0011E4F0
    c.eax = c.esp + 0xA8u;  // 0056C6F3 lea eax, [esp+0xA8]
    Push(c, c.esi);  // 0056C6FA push esi
    Push(c, c.eax);  // 0056C6FB push eax
    CallAt(c, R32(0x922BA0u), 0x0056C702);  // 0056C6FC call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056C702 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056C704 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056C707 mov eax, [eax+0x08]
    W32(c.esp + 0x8Cu, c.ecx);  // 0056C70A mov [esp+0x8C], ecx
    c.ecx = c.esp + 0xC8u;  // 0056C711 lea ecx, [esp+0xC8]
    Push(c, c.esi);  // 0056C718 push esi
    Push(c, c.ecx);  // 0056C719 push ecx
    W32(c.esp + 0x98u, c.edx);  // 0056C71A mov [esp+0x98], edx
    W32(c.esp + 0x9Cu, c.eax);  // 0056C721 mov [esp+0x9C], eax
    CallAt(c, R32(0x922BA0u), 0x0056C72E);  // 0056C728 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0056C72E mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0056C730 mov ecx, [eax+0x04]
    W32(c.esp + 0x70u, c.edx);  // 0056C733 mov [esp+0x70], edx
    c.edx = R32(c.eax + 0x8u);  // 0056C737 mov edx, [eax+0x08]
    c.eax = c.esp + 0xE8u;  // 0056C73A lea eax, [esp+0xE8]
    Push(c, c.esi);  // 0056C741 push esi
    Push(c, c.eax);  // 0056C742 push eax
    W32(c.esp + 0x7Cu, c.ecx);  // 0056C743 mov [esp+0x7C], ecx
    W32(c.esp + 0x80u, c.edx);  // 0056C747 mov [esp+0x80], edx
    CallAt(c, R32(0x922BA0u), 0x0056C754);  // 0056C74E call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056C754 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056C756 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056C759 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0xA4u));  // 0056C75C movss xmm0, dword ptr [esp+0xA4]
    LoadSS(c, 1, R32(c.esp + 0x7Cu));  // 0056C765 movss xmm1, dword ptr [esp+0x7C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 0056C76B subss xmm0, [esp+0x40]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x38u);  // 0056C771 subss xmm1, [esp+0x38]
    Push(c, 0x3F800000u);  // 0056C777 push 0x3F800000
    Push(c, 0x3F000000u);  // 0056C77C push 0x3F000000
    W32(c.esp + 0x98u, c.ecx);  // 0056C781 mov [esp+0x98], ecx
    LoadSS(c, 2, R32(c.esp + 0x98u));  // 0056C788 movss xmm2, dword ptr [esp+0x98]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x44u);  // 0056C791 subss xmm2, [esp+0x44]
    Push(c, c.edi);  // 0056C797 push edi
    c.ecx = c.esp + 0x60u;  // 0056C798 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0056C79C push ecx
    Push(c, c.esi);  // 0056C79D push esi
    W32(c.esp + 0xA8u, c.edx);  // 0056C79E mov [esp+0xA8], edx
    W32(c.esp + 0xACu, c.eax);  // 0056C7A5 mov [esp+0xAC], eax
    W32(c.esp + 0x68u, c.xmm[2].u[0]);  // 0056C7AC movss [esp+0x68], xmm2
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 0056C7B2 movss [esp+0x6C], xmm1
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0056C7B8 movss [esp+0x70], xmm0
    CallAt(c, R32(0x9227A8u), 0x0056C7C4);  // 0056C7BE call [0x009227A8]
    c.esp = c.esp + 0x38u;  // 0056C7C4 add esp, 0x38
    Push(c, c.ebp);  // 0056C7C7 push ebp
    Push(c, c.ecx);  // 0056C7C8 push ecx
    c.eax = c.esp;  // 0056C7C9 mov eax, esp
    W32(c.eax, c.esi);  // 0056C7CB mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056C7D2);  // 0056C7CD call 0x0011E570
    Push(c, 0x1EF3B22Eu);  // 0056C7D2 push 0x1EF3B22E
    Push(c, c.esi);  // 0056C7D7 push esi
    CallAt(c, R32(0x9221A4u), 0x0056C7DE);  // 0056C7D8 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0056C7DE add esp, 0x10
    goto loc_0056C570;  // 0056C7E1 jmp 0x0056C570
}

// BroLvl_liberator_WaitTill_56DEB0 (0056DEB0): a piece of FUN_0056dd30 (+0x180); calls Scr_WaitTill, Scr_WaitFrames, ScrHandle_GetString2B28, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_GetString; the script interface's 0x922188, 0x922360, 0x9227FC, 0x922568, 0x922548, 0x922660, 0x92265C, 0x922664, 0x922668, 0x9221A4, 0x922564; an SEH frame
void BroLvl_liberator_WaitTill_56DEB0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0056DEB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0056DEB6 push 0xFFFFFFFF
    Push(c, 0x34C2BFu);  // 0056DEB8 push 0x34C2BF
    Push(c, c.eax);  // 0056DEBD push eax
    c.eax = R32(0x921E54u);  // 0056DEBE mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 0056DEC3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0056DECA sub esp, 0x10
    if (c.eax != 0) {  // 0056DECF jz 0x0056DED6
        c.eax = c.eax + 0x4u;  // 0056DED1 add eax, 0x04
        goto loc_0056DED8;  // 0056DED4 jmp 0x0056DED8
    }
    c.eax = 0u;  // 0056DED6 xor eax, eax
loc_0056DED8:
    c.eax = R32(c.eax);  // 0056DED8 mov eax, [eax]
    Push(c, 0xF0CF45DDu);  // 0056DEDA push 0xF0CF45DD
    Push(c, c.eax);  // 0056DEDF push eax
    CallAt(c, R32(0x922188u), 0x0056DEE6);  // 0056DEE0 call [0x00922188]
    c.eax = R32(0x921E54u);  // 0056DEE6 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0056DEEB add esp, 0x08
    if (c.eax != 0) {  // 0056DEF0 jz 0x0056DEF7
        c.ecx = c.eax + 0x4u;  // 0056DEF2 lea ecx, [eax+0x04]
        goto loc_0056DEF9;  // 0056DEF5 jmp 0x0056DEF9
    }
    c.ecx = 0u;  // 0056DEF7 xor ecx, ecx
loc_0056DEF9:
    c.eax = 0xC8DE08F3u;  // 0056DEF9 mov eax, 0xC8DE08F3
    Push(c, c.eax);  // 0056DEFE push eax
    Push(c, c.ecx);  // 0056DEFF push ecx
    c.ecx = R32(c.ecx);  // 0056DF00 mov ecx, [ecx]
    c.eax = c.esp;  // 0056DF02 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0056DF04 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0056DF08 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0056DF0F);  // 0056DF0A call 0x0011E570
    Push(c, 0x1u);  // 0056DF0F push 0x01
    CallAt(c, R32(0x922360u), 0x0056DF17);  // 0056DF11 call [0x00922360]
    LoadSS(c, 0, R32(0x83ECDCu));  // 0056DF17 movss xmm0, dword ptr [0x0083ECDC]
    c.eax = R32(0x921E68u);  // 0056DF1F mov eax, [0x00921E68]
    c.edx = c.esp + 0x10u;  // 0056DF24 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0056DF28 push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0056DF29 movss [esp+0x14], xmm0
    c.xmm[0] = X86Xmm{};  // 0056DF2F xorps xmm0, xmm0
    Push(c, c.eax);  // 0056DF32 push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0056DF33 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0056DF39 movss [esp+0x20], xmm0
    CallAt(c, R32(0x9227FCu), 0x0056DF45);  // 0056DF3F call [0x009227FC]
    Push(c, 0x0u);  // 0056DF45 push 0x00
    CallAt(c, 0x0011E540, 0x0056DF4C);  // 0056DF47 call 0x0011E540
    c.ecx = R32(0x921E54u);  // 0056DF4C mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xCD4u);  // 0056DF52 mov eax, [ecx+0xCD4]
    Push(c, c.eax);  // 0056DF58 push eax
    CallAt(c, R32(0x922568u), 0x0056DF5F);  // 0056DF59 call [0x00922568]
    c.ecx = R32(0x921E54u);  // 0056DF5F mov ecx, [0x00921E54]
    c.esp = c.esp + 0x1Cu;  // 0056DF65 add esp, 0x1C
    c.edx = c.esp;  // 0056DF68 lea edx, [esp]
    Push(c, c.edx);  // 0056DF6B push edx
    c.ecx = c.ecx + 0xBA0u;  // 0056DF6C add ecx, 0xBA0
    CallAt(c, 0x00119DE0, 0x0056DF77);  // 0056DF72 call 0x00119DE0
    c.ecx = R32(0x921E54u);  // 0056DF77 mov ecx, [0x00921E54]
    c.ecx = R32(c.ecx + 0xCD4u);  // 0056DF7D mov ecx, [ecx+0xCD4]
    Push(c, 0x0u);  // 0056DF83 push 0x00
    Push(c, c.eax);  // 0056DF85 push eax
    Push(c, c.ecx);  // 0056DF86 push ecx
    W32(c.esp + 0x24u, 0x0u);  // 0056DF87 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x922548u), 0x0056DF95);  // 0056DF8F call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0056DF95 add esp, 0x0C
    c.ecx = c.esp;  // 0056DF98 lea ecx, [esp]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0056DF9B mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0056DFA8);  // 0056DFA3 call 0x0011D640
    c.edx = R32(0x921E54u);  // 0056DFA8 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD4u);  // 0056DFAE mov eax, [edx+0xCD4]
    Push(c, 0x0u);  // 0056DFB4 push 0x00
    Push(c, c.eax);  // 0056DFB6 push eax
    CallAt(c, R32(0x922660u), 0x0056DFBD);  // 0056DFB7 call [0x00922660]
    c.eax = R32(0x921E54u);  // 0056DFBD mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD4u);  // 0056DFC2 mov eax, [eax+0xCD4]
    Push(c, 0x0u);  // 0056DFC8 push 0x00
    Push(c, c.eax);  // 0056DFCA push eax
    CallAt(c, R32(0x92265Cu), 0x0056DFD1);  // 0056DFCB call [0x0092265C]
    c.ecx = R32(0x921E54u);  // 0056DFD1 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xCD4u);  // 0056DFD7 mov eax, [ecx+0xCD4]
    Push(c, 0xC28D0000u);  // 0056DFDD push 0xC28D0000
    Push(c, c.eax);  // 0056DFE2 push eax
    CallAt(c, R32(0x922664u), 0x0056DFE9);  // 0056DFE3 call [0x00922664]
    c.edx = R32(0x921E54u);  // 0056DFE9 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD4u);  // 0056DFEF mov eax, [edx+0xCD4]
    Push(c, 0x428D0000u);  // 0056DFF5 push 0x428D0000
    Push(c, c.eax);  // 0056DFFA push eax
    CallAt(c, R32(0x922668u), 0x0056E001);  // 0056DFFB call [0x00922668]
    c.eax = R32(0x921E54u);  // 0056E001 mov eax, [0x00921E54]
    c.esp = c.esp + 0x20u;  // 0056E006 add esp, 0x20
    if (c.eax != 0) {  // 0056E00B jz 0x0056E012
        c.eax = c.eax + 0x4u;  // 0056E00D add eax, 0x04
        goto loc_0056E014;  // 0056E010 jmp 0x0056E014
    }
    c.eax = 0u;  // 0056E012 xor eax, eax
loc_0056E014:
    c.eax = R32(c.eax);  // 0056E014 mov eax, [eax]
    Push(c, 0xB6369017u);  // 0056E016 push 0xB6369017
    Push(c, c.eax);  // 0056E01B push eax
    CallAt(c, R32(0x9221A4u), 0x0056E022);  // 0056E01C call [0x009221A4]
    c.eax = R32(0x921E54u);  // 0056E022 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0056E027 add esp, 0x08
    if (c.eax != 0) {  // 0056E02C jz 0x0056E033
        c.ecx = c.eax + 0x4u;  // 0056E02E lea ecx, [eax+0x04]
        goto loc_0056E035;  // 0056E031 jmp 0x0056E035
    }
    c.ecx = 0u;  // 0056E033 xor ecx, ecx
loc_0056E035:
    c.eax = 0xDADE08F3u;  // 0056E035 mov eax, 0xDADE08F3
    Push(c, c.eax);  // 0056E03A push eax
    Push(c, c.ecx);  // 0056E03B push ecx
    c.ecx = R32(c.ecx);  // 0056E03C mov ecx, [ecx]
    c.eax = c.esp;  // 0056E03E mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0056E040 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0056E044 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0056E04B);  // 0056E046 call 0x0011E570
    Push(c, 0x2u);  // 0056E04B push 0x02
    CallAt(c, R32(0x922360u), 0x0056E053);  // 0056E04D call [0x00922360]
    c.edx = R32(0x921E54u);  // 0056E053 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD4u);  // 0056E059 mov eax, [edx+0xCD4]
    Push(c, c.eax);  // 0056E05F push eax
    CallAt(c, R32(0x922564u), 0x0056E066);  // 0056E060 call [0x00922564]
    c.ecx = R32(0x921E54u);  // 0056E066 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xCD4u);  // 0056E06C mov eax, [ecx+0xCD4]
    Push(c, c.eax);  // 0056E072 push eax
    CallAt(c, 0x0011DB20, 0x0056E078);  // 0056E073 call 0x0011DB20
    c.esp = c.esp + 0x14u;  // 0056E078 add esp, 0x14
    if (c.eax == 0) {  // 0056E07D jnz 0x0056E084
        c.eax = 0x922E94u;  // 0056E07F mov eax, 0x922E94
    }
    Push(c, 0xCE67DD8u);  // 0056E084 push 0xCE67DD8
    c.ecx = c.eax;  // 0056E089 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0056E090);  // 0056E08B call 0x00458DA0
    c.edx = R32(0x921E54u);  // 0056E090 mov edx, [0x00921E54]
    Push(c, 0x0u);  // 0056E096 push 0x00
    Push(c, c.eax);  // 0056E098 push eax
    c.eax = R32(c.edx + 0xCD4u);  // 0056E099 mov eax, [edx+0xCD4]
    Push(c, c.eax);  // 0056E09F push eax
    CallAt(c, R32(0x922548u), 0x0056E0A6);  // 0056E0A0 call [0x00922548]
    c.ecx = R32(0x921E54u);  // 0056E0A6 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xCD4u);  // 0056E0AC mov edx, [ecx+0xCD4]
    Push(c, 0x42A00000u);  // 0056E0B2 push 0x42A00000
    Push(c, c.edx);  // 0056E0B7 push edx
    CallAt(c, R32(0x922660u), 0x0056E0BE);  // 0056E0B8 call [0x00922660]
    c.eax = R32(0x921E54u);  // 0056E0BE mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xCD4u);  // 0056E0C3 mov ecx, [eax+0xCD4]
    Push(c, 0x42A00000u);  // 0056E0C9 push 0x42A00000
    Push(c, c.ecx);  // 0056E0CE push ecx
    CallAt(c, R32(0x92265Cu), 0x0056E0D5);  // 0056E0CF call [0x0092265C]
    c.edx = R32(0x921E54u);  // 0056E0D5 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD4u);  // 0056E0DB mov eax, [edx+0xCD4]
    Push(c, 0xC1200000u);  // 0056E0E1 push 0xC1200000
    Push(c, c.eax);  // 0056E0E6 push eax
    CallAt(c, R32(0x922664u), 0x0056E0ED);  // 0056E0E7 call [0x00922664]
    c.ecx = R32(0x921E54u);  // 0056E0ED mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xCD4u);  // 0056E0F3 mov edx, [ecx+0xCD4]
    Push(c, 0x42F00000u);  // 0056E0F9 push 0x42F00000
    Push(c, c.edx);  // 0056E0FE push edx
    CallAt(c, R32(0x922668u), 0x0056E105);  // 0056E0FF call [0x00922668]
    c.ecx = R32(c.esp + 0x3Cu);  // 0056E105 mov ecx, [esp+0x3C]
    W32(c.fs_base, c.ecx);  // 0056E109 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x48u;  // 0056E110 add esp, 0x48
    return Ret(c);  // 0056E113 ret
}

// BroLvl_liberator_Wait_576ED0 (00576ED0): calls DynArray_Resize, Scr_Wait; the script interface's 0x922B20, 0x922558
void BroLvl_liberator_Wait_576ED0(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00576ED0 sub esp, 0x18
    Push(c, c.esi);  // 00576ED3 push esi
    c.esi = R32(0x921E54u);  // 00576ED4 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00576EDA mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 00576EE0 add esi, 0xDB4
    if (c.eax <= 0x8u) {  // 00576EE9 jnbe 0x00576EF6
        Push(c, 0xCu);  // 00576EEB push 0x0C
        Push(c, 0x9u);  // 00576EED push 0x09
        c.ecx = c.esi;  // 00576EEF mov ecx, esi
        CallAt(c, 0x00015A90, 0x00576EF6);  // 00576EF1 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00576EF6 mov eax, [esi]
    c.eax = c.eax + 0x20u;  // 00576EF8 add eax, 0x20
    c.eax = R32(c.eax);  // 00576EFB mov eax, [eax]
    Push(c, c.eax);  // 00576EFD push eax
    c.ecx = c.esp + 0x14u;  // 00576EFE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00576F02 push ecx
    CallAt(c, R32(0x922B20u), 0x00576F09);  // 00576F03 call [0x00922B20]
    c.edx = R32(c.eax);  // 00576F09 mov edx, [eax]
    c.esi = R32(0x921E54u);  // 00576F0B mov esi, [0x00921E54]
    W32(c.esp + 0xCu, c.edx);  // 00576F11 mov [esp+0x0C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00576F15 mov ecx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 00576F18 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x8u);  // 00576F1C mov edx, [eax+0x08]
    c.esi = c.esi + 0xDB4u;  // 00576F1F add esi, 0xDB4
    W32(c.esp + 0x14u, c.edx);  // 00576F25 mov [esp+0x14], edx
    c.eax = R32(c.esi + 0x8u);  // 00576F29 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 00576F2C add esp, 0x08
    if (c.eax <= 0x8u) {  // 00576F32 jnbe 0x00576F3F
        Push(c, 0xCu);  // 00576F34 push 0x0C
        Push(c, 0x9u);  // 00576F36 push 0x09
        c.ecx = c.esi;  // 00576F38 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00576F3F);  // 00576F3A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00576F3F mov eax, [esi]
    c.edx = R32(c.eax + 0x20u);  // 00576F41 mov edx, [eax+0x20]
    c.ecx = c.esp + 0x4u;  // 00576F44 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00576F48 push ecx
    c.eax = c.eax + 0x20u;  // 00576F49 add eax, 0x20
    Push(c, 0x44FA0000u);  // 00576F4C push 0x44FA0000
    Push(c, c.edx);  // 00576F51 push edx
    CallAt(c, R32(0x922558u), 0x00576F58);  // 00576F52 call [0x00922558]
    Push(c, 0x3E19999Au);  // 00576F58 push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x00576F62);  // 00576F5D call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 00576F62 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00576F68 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 00576F6E add esi, 0xDB4
    c.esp = c.esp + 0x10u;  // 00576F74 add esp, 0x10
    if (c.eax <= 0x6u) {  // 00576F7A jnbe 0x00576F87
        Push(c, 0xAu);  // 00576F7C push 0x0A
        Push(c, 0x7u);  // 00576F7E push 0x07
        c.ecx = c.esi;  // 00576F80 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00576F87);  // 00576F82 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00576F87 mov eax, [esi]
    c.eax = c.eax + 0x18u;  // 00576F89 add eax, 0x18
    c.eax = R32(c.eax);  // 00576F8C mov eax, [eax]
    Push(c, c.eax);  // 00576F8E push eax
    c.ecx = c.esp + 0x14u;  // 00576F8F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00576F93 push ecx
    CallAt(c, R32(0x922B20u), 0x00576F9A);  // 00576F94 call [0x00922B20]
    c.edx = R32(c.eax);  // 00576F9A mov edx, [eax]
    c.esi = R32(0x921E54u);  // 00576F9C mov esi, [0x00921E54]
    W32(c.esp + 0xCu, c.edx);  // 00576FA2 mov [esp+0x0C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00576FA6 mov ecx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 00576FA9 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x8u);  // 00576FAD mov edx, [eax+0x08]
    c.esi = c.esi + 0xDB4u;  // 00576FB0 add esi, 0xDB4
    W32(c.esp + 0x14u, c.edx);  // 00576FB6 mov [esp+0x14], edx
    c.eax = R32(c.esi + 0x8u);  // 00576FBA mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 00576FBD add esp, 0x08
    if (c.eax <= 0x6u) {  // 00576FC3 jnbe 0x00576FD0
        Push(c, 0xAu);  // 00576FC5 push 0x0A
        Push(c, 0x7u);  // 00576FC7 push 0x07
        c.ecx = c.esi;  // 00576FC9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00576FD0);  // 00576FCB call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00576FD0 mov eax, [esi]
    c.edx = R32(c.eax + 0x18u);  // 00576FD2 mov edx, [eax+0x18]
    c.ecx = c.esp + 0x4u;  // 00576FD5 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00576FD9 push ecx
    c.eax = c.eax + 0x18u;  // 00576FDA add eax, 0x18
    Push(c, 0x44FA0000u);  // 00576FDD push 0x44FA0000
    Push(c, c.edx);  // 00576FE2 push edx
    CallAt(c, R32(0x922558u), 0x00576FE9);  // 00576FE3 call [0x00922558]
    Push(c, 0x3E19999Au);  // 00576FE9 push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x00576FF3);  // 00576FEE call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 00576FF3 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 00576FF9 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 00576FFF add esi, 0xDB4
    c.esp = c.esp + 0x10u;  // 00577005 add esp, 0x10
    if (c.eax <= 0x4u) {  // 0057700B jnbe 0x00577018
        Push(c, 0x8u);  // 0057700D push 0x08
        Push(c, 0x5u);  // 0057700F push 0x05
        c.ecx = c.esi;  // 00577011 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00577018);  // 00577013 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00577018 mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 0057701A add eax, 0x10
    c.eax = R32(c.eax);  // 0057701D mov eax, [eax]
    Push(c, c.eax);  // 0057701F push eax
    c.ecx = c.esp + 0x14u;  // 00577020 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00577024 push ecx
    CallAt(c, R32(0x922B20u), 0x0057702B);  // 00577025 call [0x00922B20]
    c.edx = R32(c.eax);  // 0057702B mov edx, [eax]
    c.esi = R32(0x921E54u);  // 0057702D mov esi, [0x00921E54]
    W32(c.esp + 0xCu, c.edx);  // 00577033 mov [esp+0x0C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00577037 mov ecx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0057703A mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x8u);  // 0057703E mov edx, [eax+0x08]
    c.esi = c.esi + 0xDB4u;  // 00577041 add esi, 0xDB4
    W32(c.esp + 0x14u, c.edx);  // 00577047 mov [esp+0x14], edx
    c.eax = R32(c.esi + 0x8u);  // 0057704B mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 0057704E add esp, 0x08
    if (c.eax <= 0x4u) {  // 00577054 jnbe 0x00577061
        Push(c, 0x8u);  // 00577056 push 0x08
        Push(c, 0x5u);  // 00577058 push 0x05
        c.ecx = c.esi;  // 0057705A mov ecx, esi
        CallAt(c, 0x00015A90, 0x00577061);  // 0057705C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00577061 mov eax, [esi]
    c.edx = R32(c.eax + 0x10u);  // 00577063 mov edx, [eax+0x10]
    c.ecx = c.esp + 0x4u;  // 00577066 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0057706A push ecx
    c.eax = c.eax + 0x10u;  // 0057706B add eax, 0x10
    Push(c, 0x44FA0000u);  // 0057706E push 0x44FA0000
    Push(c, c.edx);  // 00577073 push edx
    CallAt(c, R32(0x922558u), 0x0057707A);  // 00577074 call [0x00922558]
    Push(c, 0x3E19999Au);  // 0057707A push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x00577084);  // 0057707F call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 00577084 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 0057708A mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 00577090 add esi, 0xDB4
    c.esp = c.esp + 0x10u;  // 00577096 add esp, 0x10
    if (c.eax <= 0x2u) {  // 0057709C jnbe 0x005770A9
        Push(c, 0x6u);  // 0057709E push 0x06
        Push(c, 0x3u);  // 005770A0 push 0x03
        c.ecx = c.esi;  // 005770A2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005770A9);  // 005770A4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005770A9 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005770AB add eax, 0x08
    c.eax = R32(c.eax);  // 005770AE mov eax, [eax]
    Push(c, c.eax);  // 005770B0 push eax
    c.ecx = c.esp + 0x14u;  // 005770B1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005770B5 push ecx
    CallAt(c, R32(0x922B20u), 0x005770BC);  // 005770B6 call [0x00922B20]
    c.edx = R32(c.eax);  // 005770BC mov edx, [eax]
    c.esi = R32(0x921E54u);  // 005770BE mov esi, [0x00921E54]
    W32(c.esp + 0xCu, c.edx);  // 005770C4 mov [esp+0x0C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005770C8 mov ecx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 005770CB mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x8u);  // 005770CF mov edx, [eax+0x08]
    c.esi = c.esi + 0xDB4u;  // 005770D2 add esi, 0xDB4
    W32(c.esp + 0x14u, c.edx);  // 005770D8 mov [esp+0x14], edx
    c.eax = R32(c.esi + 0x8u);  // 005770DC mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 005770DF add esp, 0x08
    if (c.eax <= 0x2u) {  // 005770E5 jnbe 0x005770F2
        Push(c, 0x6u);  // 005770E7 push 0x06
        Push(c, 0x3u);  // 005770E9 push 0x03
        c.ecx = c.esi;  // 005770EB mov ecx, esi
        CallAt(c, 0x00015A90, 0x005770F2);  // 005770ED call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005770F2 mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 005770F4 mov edx, [eax+0x08]
    c.ecx = c.esp + 0x4u;  // 005770F7 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 005770FB push ecx
    c.eax = c.eax + 0x8u;  // 005770FC add eax, 0x08
    Push(c, 0x44FA0000u);  // 005770FF push 0x44FA0000
    Push(c, c.edx);  // 00577104 push edx
    CallAt(c, R32(0x922558u), 0x0057710B);  // 00577105 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 0057710B add esp, 0x0C
    c.esi = Pop(c);  // 0057710E pop esi
    c.esp = c.esp + 0x18u;  // 0057710F add esp, 0x18
    return Ret(c);  // 00577112 ret
}

// BroLvl_liberator_FighterFlyby_WaitTillLoop_57D2CD (0057D2CD): a piece of BroLvl_liberator_FighterFlyby (+0x6AD); the texts active, update_objective_, done; calls ScriptString_FromText, DynArray_ReserveString_PROLOGUE, ScriptString_Release, ScrString_AppendInt, Scr_HashScriptString, Scr_WaitTill; the script interface's 0x9222A4, 0x9222D0, 0x9222D4, 0x922928, 0x92216C, 0x92239C, 0x9222BC; a loop
void BroLvl_liberator_FighterFlyby_WaitTillLoop_57D2CD(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0057D2CD lea ecx, [ecx]
loc_0057D2D0:
    Push(c, 0x83AECCu);  // 0057D2D0 push 0x83AECC
    c.ecx = c.esp + 0x10u;  // 0057D2D5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0057D2DE);  // 0057D2D9 call 0x0011EB50
    c.eax = R32(0x921E54u);  // 0057D2DE mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0xBD8u);  // 0057D2E3 mov esi, [eax+0xBD8]
    c.ecx = R32(c.eax + 0x880u);  // 0057D2E9 mov ecx, [eax+0x880]
    ua = c.esi; ub = c.ecx;
    c.edi = c.eax + 0x878u;  // 0057D2F1 lea edi, [eax+0x878]
    W32(c.esp + 0x28u, 0x0u);  // 0057D2F7 mov dword ptr [esp+0x28], 0x00
    if (ua >= ub) {  // 0057D2FF jb 0x0057D315
        c.eax = c.esi + 0x4u;  // 0057D301 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0057D304 push eax
        c.ecx = c.esi + 0x1u;  // 0057D305 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0057D308 push ecx
        c.ecx = c.edi;  // 0057D309 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x0057D310);  // 0057D30B call 0x0045C2E0
        c.eax = R32(0x921E54u);  // 0057D310 mov eax, [0x00921E54]
    }
    c.edx = R32(c.edi);  // 0057D315 mov edx, [edi]
    c.eax = R32(c.eax + 0xBD8u);  // 0057D317 mov eax, [eax+0xBD8]
    c.ecx = c.edx + c.esi * 4;  // 0057D31D lea ecx, [edx+esi*4]
    Push(c, c.ecx);  // 0057D320 push ecx
    c.ecx = c.esp + 0x10u;  // 0057D321 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0057D325 push ecx
    Push(c, c.eax);  // 0057D326 push eax
    CallAt(c, R32(0x9222A4u), 0x0057D32D);  // 0057D327 call [0x009222A4]
    c.esp = c.esp + 0xCu;  // 0057D32D add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0057D330 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.ebx);  // 0057D334 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x0057D33D);  // 0057D338 call 0x0011D640
    c.edx = R32(0x921E54u);  // 0057D33D mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xBD8u);  // 0057D343 mov eax, [edx+0xBD8]
    Push(c, c.eax);  // 0057D349 push eax
    CallAt(c, R32(0x9222D0u), 0x0057D350);  // 0057D34A call [0x009222D0]
    c.eax = R32(0x921E54u);  // 0057D350 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xBD8u);  // 0057D355 mov eax, [eax+0xBD8]
    Push(c, c.eax);  // 0057D35B push eax
    CallAt(c, R32(0x9222D4u), 0x0057D362);  // 0057D35C call [0x009222D4]
    c.ecx = R32(0x921E54u);  // 0057D362 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xBD8u);  // 0057D368 mov eax, [ecx+0xBD8]
    c.esp = c.esp + 0x8u;  // 0057D36E add esp, 0x08
    c.eax = c.eax - 1u;  // 0057D371 dec eax
    if (c.eax > 0xCu) goto loc_0057D40B;  // 0057D375 jnbe 0x0057D40B
    switch (R32(c.eax * 4 + 0x57D4E4u)) {  // 0057D37B jmp [eax*4+0x57D4E4]
    case 0x57D382u: goto loc_0057D382;
    case 0x57D405u: goto loc_0057D405;
    case 0x57D3A6u: goto loc_0057D3A6;
    case 0x57D40Bu: goto loc_0057D40B;
    case 0x57D3CAu: goto loc_0057D3CA;
    default: return Jump(c, R32(c.eax * 4 + 0x57D4E4u));
    }
loc_0057D382:
    c.esi = R32(c.ecx + 0x4u);  // 0057D382 mov esi, [ecx+0x04]
    Push(c, 0xCu);  // 0057D385 push 0x0C
    CallAt(c, R32(0x922928u), 0x0057D38D);  // 0057D387 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0057D38D add esp, 0x04
    if (c.eax == 0) goto loc_0057D3EE;  // 0057D392 jz 0x0057D3EE
    W32(c.eax, 0x7F5BA0u);  // 0057D394 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x5673A0u);  // 0057D39A mov dword ptr [eax+0x04], 0x5673A0
    W32(c.eax + 0x8u, c.esi);  // 0057D3A1 mov [eax+0x08], esi
    goto loc_0057D3F0;  // 0057D3A4 jmp 0x0057D3F0
loc_0057D3A6:
    c.esi = R32(c.ecx + 0x4u);  // 0057D3A6 mov esi, [ecx+0x04]
    Push(c, 0xCu);  // 0057D3A9 push 0x0C
    CallAt(c, R32(0x922928u), 0x0057D3B1);  // 0057D3AB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0057D3B1 add esp, 0x04
    if (c.eax == 0) goto loc_0057D3EE;  // 0057D3B6 jz 0x0057D3EE
    W32(c.eax, 0x7F5BA0u);  // 0057D3B8 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x567390u);  // 0057D3BE mov dword ptr [eax+0x04], 0x567390
    W32(c.eax + 0x8u, c.esi);  // 0057D3C5 mov [eax+0x08], esi
    goto loc_0057D3F0;  // 0057D3C8 jmp 0x0057D3F0
loc_0057D3CA:
    c.esi = R32(c.ecx + 0x4u);  // 0057D3CA mov esi, [ecx+0x04]
    Push(c, 0xCu);  // 0057D3CD push 0x0C
    CallAt(c, R32(0x922928u), 0x0057D3D5);  // 0057D3CF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0057D3D5 add esp, 0x04
    if (c.eax == 0) goto loc_0057D3EE;  // 0057D3DA jz 0x0057D3EE
    W32(c.eax, 0x7F5BA0u);  // 0057D3DC mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x5673B0u);  // 0057D3E2 mov dword ptr [eax+0x04], 0x5673B0
    W32(c.eax + 0x8u, c.esi);  // 0057D3E9 mov [eax+0x08], esi
    goto loc_0057D3F0;  // 0057D3EC jmp 0x0057D3F0
loc_0057D3EE:
    c.eax = 0u;  // 0057D3EE xor eax, eax
loc_0057D3F0:
    Push(c, 0x0u);  // 0057D3F0 push 0x00
    Push(c, c.eax);  // 0057D3F2 push eax
    Push(c, c.esi);  // 0057D3F3 push esi
    Push(c, 0x0u);  // 0057D3F4 push 0x00
    Push(c, 0x0u);  // 0057D3F6 push 0x00
    Push(c, 0x0u);  // 0057D3F8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0057D400);  // 0057D3FA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0057D400 add esp, 0x18
    goto loc_0057D40B;  // 0057D403 jmp 0x0057D40B
loc_0057D405:
    CallAt(c, R32(0x92239Cu), 0x0057D40B);  // 0057D405 call [0x0092239C]
loc_0057D40B:
    c.ecx = R32(0x921E54u);  // 0057D40B mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xBD8u);  // 0057D411 mov edx, [ecx+0xBD8]
    Push(c, c.edx);  // 0057D417 push edx
    c.eax = c.esp + 0x18u;  // 0057D418 lea eax, [esp+0x18]
    Push(c, 0x805518u);  // 0057D41C push 0x805518
    Push(c, c.eax);  // 0057D421 push eax
    CallAt(c, 0x0011A7D0, 0x0057D427);  // 0057D422 call 0x0011A7D0
    c.ecx = c.esp + 0x20u;  // 0057D427 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0057D42B push ecx
    c.edx = c.esp + 0x28u;  // 0057D42C lea edx, [esp+0x28]
    Push(c, c.edx);  // 0057D430 push edx
    W32(c.esp + 0x3Cu, 0x1u);  // 0057D431 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D8B0, 0x0057D43E);  // 0057D439 call 0x0011D8B0
    c.eax = R32(0x921E54u);  // 0057D43E mov eax, [0x00921E54]
    c.esp = c.esp + 0x14u;  // 0057D443 add esp, 0x14
    if (c.eax != 0) {  // 0057D448 jz 0x0057D44F
        c.ecx = c.eax + 0x4u;  // 0057D44A lea ecx, [eax+0x04]
        goto loc_0057D451;  // 0057D44D jmp 0x0057D451
    }
    c.ecx = 0u;  // 0057D44F xor ecx, ecx
loc_0057D451:
    c.eax = R32(c.esp + 0x18u);  // 0057D451 mov eax, [esp+0x18]
    Push(c, c.eax);  // 0057D455 push eax
    Push(c, c.ecx);  // 0057D456 push ecx
    c.ecx = R32(c.ecx);  // 0057D457 mov ecx, [ecx]
    c.eax = c.esp;  // 0057D459 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0057D45B mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0057D45F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0057D466);  // 0057D461 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0057D466 add esp, 0x08
    Push(c, 0x83AE34u);  // 0057D469 push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 0057D46E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0057D477);  // 0057D472 call 0x0011EB50
    c.edx = R32(0x921E54u);  // 0057D477 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xBD8u);  // 0057D47D mov eax, [edx+0xBD8]
    c.ecx = c.esp + 0x10u;  // 0057D483 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0057D487 push ecx
    Push(c, c.eax);  // 0057D488 push eax
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0057D489 mov byte ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9222BCu), 0x0057D494);  // 0057D48E call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0057D494 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0057D497 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0057D49B mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D640, 0x0057D4A5);  // 0057D4A0 call 0x0011D640
    c.eax = R32(0x921E54u);  // 0057D4A5 mov eax, [0x00921E54]
    W32(c.eax + 0xBD8u, R32(c.eax + 0xBD8u) + 1u);  // 0057D4AA inc [eax+0xBD8]
    c.ecx = c.esp + 0x14u;  // 0057D4B0 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebx);  // 0057D4B4 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x0057D4BD);  // 0057D4B8 call 0x0011D640
    c.edx = R32(0x921E54u);  // 0057D4BD mov edx, [0x00921E54]
    if (int32_t(R32(c.edx + 0xBD8u)) < int32_t(0xEu)) goto loc_0057D2D0;  // 0057D4CA jl 0x0057D2D0
    c.ecx = R32(c.esp + 0x20u);  // 0057D4D0 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0057D4D4 pop edi
    c.esi = Pop(c);  // 0057D4D5 pop esi
    W32(c.fs_base, c.ecx);  // 0057D4D6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0057D4DD pop ebx
    c.esp = c.esp + 0x20u;  // 0057D4DE add esp, 0x20
    return Ret(c);  // 0057D4E1 ret
}

// BroLvl_liberator_WaitFramesLoop_582220 (00582220): calls DynArray_Resize, BroLvl_liberator_Call922568, Scr_WaitFrames, BroLvl_liberator_Call922568_LIBEATOR; the script interface's 0x922568, 0x922564, 0x922588; a loop; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitFramesLoop_582220(X86Context& c) {
    Push(c, c.ebx);  // 00582220 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00582221 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 00582225 push ebp
    Push(c, c.esi);  // 00582226 push esi
    Push(c, c.edi);  // 00582227 push edi
    c.ebp = 0xCu;  // 00582228 mov ebp, 0x0C
    c.ecx = c.ecx;  // 0058222D lea ecx, [ecx]
loc_00582230:
    c.eax = R32(0x921E54u);  // 00582230 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xAA4u);  // 00582235 mov ecx, [eax+0xAA4]
    Push(c, c.ecx);  // 0058223B push ecx
    CallAt(c, R32(0x922568u), 0x00582242);  // 0058223C call [0x00922568]
    c.edx = R32(0x921E54u);  // 00582242 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xBA4u);  // 00582248 mov eax, [edx+0xBA4]
    Push(c, c.eax);  // 0058224E push eax
    CallAt(c, R32(0x922564u), 0x00582255);  // 0058224F call [0x00922564]
    c.esp = c.esp + 0x8u;  // 00582255 add esp, 0x08
    c.esi = 0u;  // 00582258 xor esi, esi
    c.ebx = c.ebx;  // 0058225A lea ebx, [ebx]
loc_00582260:
    c.edi = R32(0x921E54u);  // 00582260 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xAE8u);  // 00582266 mov eax, [edi+0xAE8]
    c.edi = c.edi + 0xAE0u;  // 0058226C add edi, 0xAE0
    if (c.esi < c.eax) {  // 00582274 jnb 0x0058227D
        c.ecx = R32(c.edi);  // 00582276 mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 00582278 lea eax, [ecx+esi*4]
        goto loc_00582291;  // 0058227B jmp 0x00582291
    }
    c.eax = c.esi + 0x1u;  // 0058227D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00582280 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00582283 push edx
    Push(c, c.eax);  // 00582284 push eax
    c.ecx = c.edi;  // 00582285 mov ecx, edi
    CallAt(c, 0x00015A90, 0x0058228C);  // 00582287 call 0x00015A90
    c.eax = R32(c.edi);  // 0058228C mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 0058228E lea eax, [eax+esi*4]
loc_00582291:
    c.ecx = R32(c.eax);  // 00582291 mov ecx, [eax]
    Push(c, c.ecx);  // 00582293 push ecx
    CallAt(c, R32(0x922568u), 0x0058229A);  // 00582294 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 0058229A add esp, 0x04
    c.esi = c.esi + 1u;  // 0058229D inc esi
    if (int32_t(c.esi) < int32_t(0x8u)) goto loc_00582260;  // 005822A1 jl 0x00582260
    c.esi = R32(0x921E54u);  // 005822A3 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005822A9 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005822AF add esi, 0xAE0
    if (c.eax <= 0xBu) {  // 005822B8 jnbe 0x005822C4
        Push(c, 0xFu);  // 005822BA push 0x0F
        Push(c, c.ebp);  // 005822BC push ebp
        c.ecx = c.esi;  // 005822BD mov ecx, esi
        CallAt(c, 0x00015A90, 0x005822C4);  // 005822BF call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005822C4 mov eax, [esi]
    c.edx = R32(c.eax + 0x2Cu);  // 005822C6 mov edx, [eax+0x2C]
    c.eax = c.eax + 0x2Cu;  // 005822C9 add eax, 0x2C
    Push(c, c.edx);  // 005822CC push edx
    CallAt(c, R32(0x922568u), 0x005822D3);  // 005822CD call [0x00922568]
    c.esi = R32(0x921E54u);  // 005822D3 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005822D9 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005822DF add esi, 0xAE0
    c.esp = c.esp + 0x4u;  // 005822E5 add esp, 0x04
    if (c.eax <= c.ebp) {  // 005822EA jnbe 0x005822F7
        Push(c, 0x10u);  // 005822EC push 0x10
        Push(c, 0xDu);  // 005822EE push 0x0D
        c.ecx = c.esi;  // 005822F0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005822F7);  // 005822F2 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005822F7 mov eax, [esi]
    c.eax = c.eax + 0x30u;  // 005822F9 add eax, 0x30
    c.eax = R32(c.eax);  // 005822FC mov eax, [eax]
    Push(c, c.eax);  // 005822FE push eax
    CallAt(c, R32(0x922568u), 0x00582305);  // 005822FF call [0x00922568]
    c.eax = R32(0x921E54u);  // 00582305 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 0058230A add esp, 0x04
    if (c.eax != 0) {  // 0058230F jz 0x00582316
        c.ecx = c.eax + 0x4u;  // 00582311 lea ecx, [eax+0x04]
        goto loc_00582318;  // 00582314 jmp 0x00582318
    }
    c.ecx = 0u;  // 00582316 xor ecx, ecx
loc_00582318:
    Push(c, c.ecx);  // 00582318 push ecx
    c.ecx = R32(c.ecx);  // 00582319 mov ecx, [ecx]
    c.eax = c.esp;  // 0058231B mov eax, esp
    W32(c.eax, c.ecx);  // 0058231D mov [eax], ecx
    CallAt(c, 0x0057F150, 0x00582324);  // 0058231F call 0x0057F150
    Push(c, c.ebx);  // 00582324 push ebx
    CallAt(c, R32(0x922588u), 0x0058232B);  // 00582325 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 0058232B mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 00582331 add esp, 0x08
    if (c.eax != c.ecx) goto loc_00582353;  // 00582336 jnz 0x00582353
loc_00582338:
    Push(c, 0x0u);  // 00582338 push 0x00
    CallAt(c, 0x0011E540, 0x0058233F);  // 0058233A call 0x0011E540
    Push(c, c.ebx);  // 0058233F push ebx
    CallAt(c, R32(0x922588u), 0x00582346);  // 00582340 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 00582346 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 0058234C add esp, 0x08
    if (c.eax == c.ecx) goto loc_00582338;  // 00582351 jz 0x00582338
loc_00582353:
    c.esi = 0u;  // 00582353 xor esi, esi
    goto loc_00582360;  // 00582355 jmp 0x00582360
loc_00582360:
    c.edi = R32(0x921E54u);  // 00582360 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xAE8u);  // 00582366 mov eax, [edi+0xAE8]
    c.edi = c.edi + 0xAE0u;  // 0058236C add edi, 0xAE0
    if (c.esi >= c.eax) {  // 00582374 jb 0x00582385
        c.eax = c.esi + 0x1u;  // 00582376 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00582379 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0058237C push ecx
        Push(c, c.eax);  // 0058237D push eax
        c.ecx = c.edi;  // 0058237E mov ecx, edi
        CallAt(c, 0x00015A90, 0x00582385);  // 00582380 call 0x00015A90
    }
    c.edx = R32(c.edi);  // 00582385 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00582387 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 0058238A mov eax, [eax]
    Push(c, c.eax);  // 0058238C push eax
    CallAt(c, R32(0x922564u), 0x00582393);  // 0058238D call [0x00922564]
    c.esp = c.esp + 0x4u;  // 00582393 add esp, 0x04
    c.esi = c.esi + 1u;  // 00582396 inc esi
    if (int32_t(c.esi) < int32_t(0x8u)) goto loc_00582360;  // 0058239A jl 0x00582360
    c.esi = R32(0x921E54u);  // 0058239C mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005823A2 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005823A8 add esi, 0xAE0
    if (c.eax <= 0xBu) {  // 005823B1 jnbe 0x005823BD
        Push(c, 0xFu);  // 005823B3 push 0x0F
        Push(c, c.ebp);  // 005823B5 push ebp
        c.ecx = c.esi;  // 005823B6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005823BD);  // 005823B8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005823BD mov eax, [esi]
    c.ecx = R32(c.eax + 0x2Cu);  // 005823BF mov ecx, [eax+0x2C]
    c.eax = c.eax + 0x2Cu;  // 005823C2 add eax, 0x2C
    Push(c, c.ecx);  // 005823C5 push ecx
    CallAt(c, R32(0x922564u), 0x005823CC);  // 005823C6 call [0x00922564]
    c.esi = R32(0x921E54u);  // 005823CC mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005823D2 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005823D8 add esi, 0xAE0
    c.esp = c.esp + 0x4u;  // 005823DE add esp, 0x04
    if (c.eax <= c.ebp) {  // 005823E3 jnbe 0x005823F0
        Push(c, 0x10u);  // 005823E5 push 0x10
        Push(c, 0xDu);  // 005823E7 push 0x0D
        c.ecx = c.esi;  // 005823E9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005823F0);  // 005823EB call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005823F0 mov eax, [esi]
    c.edx = R32(c.eax + 0x30u);  // 005823F2 mov edx, [eax+0x30]
    c.eax = c.eax + 0x30u;  // 005823F5 add eax, 0x30
    Push(c, c.edx);  // 005823F8 push edx
    CallAt(c, R32(0x922564u), 0x005823FF);  // 005823F9 call [0x00922564]
    c.eax = R32(0x921E54u);  // 005823FF mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xAA4u);  // 00582404 mov ecx, [eax+0xAA4]
    Push(c, c.ecx);  // 0058240A push ecx
    CallAt(c, R32(0x922564u), 0x00582411);  // 0058240B call [0x00922564]
    c.edx = R32(0x921E54u);  // 00582411 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xBA4u);  // 00582417 mov eax, [edx+0xBA4]
    Push(c, c.eax);  // 0058241D push eax
    CallAt(c, R32(0x922568u), 0x00582424);  // 0058241E call [0x00922568]
    c.eax = R32(0x921E54u);  // 00582424 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 00582429 add esp, 0x0C
    if (c.eax != 0) {  // 0058242E jz 0x00582435
        c.ecx = c.eax + 0x4u;  // 00582430 lea ecx, [eax+0x04]
        goto loc_00582437;  // 00582433 jmp 0x00582437
    }
    c.ecx = 0u;  // 00582435 xor ecx, ecx
loc_00582437:
    Push(c, c.ecx);  // 00582437 push ecx
    c.ecx = R32(c.ecx);  // 00582438 mov ecx, [ecx]
    c.eax = c.esp;  // 0058243A mov eax, esp
    W32(c.eax, c.ecx);  // 0058243C mov [eax], ecx
    CallAt(c, 0x0057F290, 0x00582443);  // 0058243E call 0x0057F290
    Push(c, c.ebx);  // 00582443 push ebx
    CallAt(c, R32(0x922588u), 0x0058244A);  // 00582444 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 0058244A mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 00582450 add esp, 0x08
    if (c.eax == c.ecx) goto loc_00582230;  // 00582455 jz 0x00582230
    goto loc_00582460;  // 0058245B jmp 0x00582460
loc_00582460:
    Push(c, 0x0u);  // 00582460 push 0x00
    CallAt(c, 0x0011E540, 0x00582467);  // 00582462 call 0x0011E540
    Push(c, c.ebx);  // 00582467 push ebx
    CallAt(c, R32(0x922588u), 0x0058246E);  // 00582468 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 0058246E mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 00582474 add esp, 0x08
    if (c.eax != c.ecx) goto loc_00582460;  // 00582479 jnz 0x00582460
    goto loc_00582230;  // 0058247B jmp 0x00582230
}

// BroLvl_liberator_WaitFramesLoop_599A60 (00599A60): a piece of FUN_00599830 (+0x230); calls DynArray_Resize, Scr_WaitFrames, Scr_Wait, BroLvl_liberator_PlayDialogArray; the script interface's 0x922188, 0x922B20, 0x922268, 0x9221A4; a loop
void BroLvl_liberator_WaitFramesLoop_599A60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(0x921E54u);  // 00599A60 mov eax, [0x00921E54]
    c.esp = c.esp - 0x30u;  // 00599A65 sub esp, 0x30
    ua = c.eax;
    Push(c, c.ebx);  // 00599A6A push ebx
    Push(c, c.esi);  // 00599A6B push esi
    Push(c, c.edi);  // 00599A6C push edi
    if (ua != 0) {  // 00599A6D jz 0x00599A74
        c.eax = c.eax + 0x4u;  // 00599A6F add eax, 0x04
        goto loc_00599A76;  // 00599A72 jmp 0x00599A76
    }
    c.eax = 0u;  // 00599A74 xor eax, eax
loc_00599A76:
    c.eax = R32(c.eax);  // 00599A76 mov eax, [eax]
    Push(c, 0x799424BFu);  // 00599A78 push 0x799424BF
    Push(c, c.eax);  // 00599A7D push eax
    CallAt(c, R32(0x922188u), 0x00599A84);  // 00599A7E call [0x00922188]
    c.eax = R32(0x921E54u);  // 00599A84 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00599A89 add esp, 0x08
    if (c.eax != 0) {  // 00599A8E jz 0x00599A95
        c.eax = c.eax + 0x4u;  // 00599A90 add eax, 0x04
        goto loc_00599A97;  // 00599A93 jmp 0x00599A97
    }
    c.eax = 0u;  // 00599A95 xor eax, eax
loc_00599A97:
    c.eax = R32(c.eax);  // 00599A97 mov eax, [eax]
    Push(c, 0xBDC1533u);  // 00599A99 push 0xBDC1533
    Push(c, c.eax);  // 00599A9E push eax
    CallAt(c, R32(0x922188u), 0x00599AA5);  // 00599A9F call [0x00922188]
    c.esi = R32(0x921E54u);  // 00599AA5 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 00599AAB mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 00599AB1 add esi, 0xCFC
    c.edi = 0x5u;  // 00599AB7 mov edi, 0x05
    c.esp = c.esp + 0x8u;  // 00599ABC add esp, 0x08
    if (c.eax <= c.edi) {  // 00599AC1 jnbe 0x00599ACE
        Push(c, 0x9u);  // 00599AC3 push 0x09
        Push(c, 0x6u);  // 00599AC5 push 0x06
        c.ecx = c.esi;  // 00599AC7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00599ACE);  // 00599AC9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00599ACE mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 00599AD0 add eax, 0x14
    c.eax = R32(c.eax);  // 00599AD3 mov eax, [eax]
    Push(c, 0x6730AE8u);  // 00599AD5 push 0x6730AE8
    Push(c, c.eax);  // 00599ADA push eax
    CallAt(c, R32(0x922188u), 0x00599AE1);  // 00599ADB call [0x00922188]
    c.eax = R32(0x921E54u);  // 00599AE1 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00599AE6 add esp, 0x08
    if (c.eax != 0) {  // 00599AEB jz 0x00599AF2
        c.eax = c.eax + 0x4u;  // 00599AED add eax, 0x04
        goto loc_00599AF4;  // 00599AF0 jmp 0x00599AF4
    }
    c.eax = 0u;  // 00599AF2 xor eax, eax
loc_00599AF4:
    c.eax = R32(c.eax);  // 00599AF4 mov eax, [eax]
    Push(c, 0xABC3C85Au);  // 00599AF6 push 0xABC3C85A
    Push(c, c.eax);  // 00599AFB push eax
    CallAt(c, R32(0x922188u), 0x00599B02);  // 00599AFC call [0x00922188]
    c.eax = R32(0x921E54u);  // 00599B02 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00599B07 add esp, 0x08
    if (c.eax != 0) {  // 00599B0C jz 0x00599B13
        c.eax = c.eax + 0x4u;  // 00599B0E add eax, 0x04
        goto loc_00599B15;  // 00599B11 jmp 0x00599B15
    }
    c.eax = 0u;  // 00599B13 xor eax, eax
loc_00599B15:
    c.eax = R32(c.eax);  // 00599B15 mov eax, [eax]
    Push(c, 0x25C145F6u);  // 00599B17 push 0x25C145F6
    Push(c, c.eax);  // 00599B1C push eax
    CallAt(c, R32(0x922188u), 0x00599B23);  // 00599B1D call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00599B23 add esp, 0x08
loc_00599B26:
    Push(c, 0x0u);  // 00599B26 push 0x00
    CallAt(c, 0x0011E540, 0x00599B2D);  // 00599B28 call 0x0011E540
    c.esi = R32(0x921E54u);  // 00599B2D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 00599B33 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 00599B39 add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 00599B3F add esp, 0x04
    if (c.eax <= c.edi) {  // 00599B44 jnbe 0x00599B51
        Push(c, 0x9u);  // 00599B46 push 0x09
        Push(c, 0x6u);  // 00599B48 push 0x06
        c.ecx = c.esi;  // 00599B4A mov ecx, esi
        CallAt(c, 0x00015A90, 0x00599B51);  // 00599B4C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00599B51 mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 00599B53 add eax, 0x14
    c.eax = R32(c.eax);  // 00599B56 mov eax, [eax]
    Push(c, c.eax);  // 00599B58 push eax
    c.ecx = c.esp + 0x28u;  // 00599B59 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00599B5D push ecx
    CallAt(c, R32(0x922B20u), 0x00599B64);  // 00599B5E call [0x00922B20]
    c.edx = R32(c.eax);  // 00599B64 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 00599B66 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 00599B6A mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 00599B6D mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 00599B71 mov edx, [eax+0x08]
    c.eax = R32(0x921E68u);  // 00599B74 mov eax, [0x00921E68]
    Push(c, c.eax);  // 00599B79 push eax
    c.ecx = c.esp + 0x3Cu;  // 00599B7A lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00599B7E push ecx
    W32(c.esp + 0x24u, c.edx);  // 00599B7F mov [esp+0x24], edx
    CallAt(c, R32(0x922B20u), 0x00599B89);  // 00599B83 call [0x00922B20]
    c.edx = R32(c.eax);  // 00599B89 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00599B8B mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00599B8F mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00599B92 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00599B96 mov edx, [eax+0x08]
    c.eax = c.esp + 0x1Cu;  // 00599B99 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00599B9D push eax
    c.ecx = c.esp + 0x2Cu;  // 00599B9E lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00599BA2 push ecx
    W32(c.esp + 0x38u, c.edx);  // 00599BA3 mov [esp+0x38], edx
    CallAt(c, R32(0x922268u), 0x00599BAD);  // 00599BA7 call [0x00922268]
    x87_push(c, double(F(0x83EF08u)));  // 00599BAD fld [0x0083EF08]
    c.esp = c.esp + 0x18u;  // 00599BB3 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00599BB6 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00599BB8 fstp st0
    if (da > db) {  // 00599BBA jbe 0x00599BC3
        c.eax = 0x1u;  // 00599BBC mov eax, 0x01
        goto loc_00599BC5;  // 00599BC1 jmp 0x00599BC5
    }
    c.eax = 0u;  // 00599BC3 xor eax, eax
loc_00599BC5:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00599BC5 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00599BD0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00599B26;  // 00599BD4 jnp 0x00599B26
    c.eax = R32(0x921E54u);  // 00599BDA mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00599BE1 jz 0x00599BE8
        c.eax = c.eax + 0x4u;  // 00599BE3 add eax, 0x04
        goto loc_00599BEA;  // 00599BE6 jmp 0x00599BEA
    }
    c.eax = 0u;  // 00599BE8 xor eax, eax
loc_00599BEA:
    c.eax = R32(c.eax);  // 00599BEA mov eax, [eax]
    Push(c, 0xF123B299u);  // 00599BEC push 0xF123B299
    Push(c, c.eax);  // 00599BF1 push eax
    CallAt(c, R32(0x9221A4u), 0x00599BF8);  // 00599BF2 call [0x009221A4]
    Push(c, 0x3FA00000u);  // 00599BF8 push 0x3FA00000
    CallAt(c, 0x0011E4F0, 0x00599C02);  // 00599BFD call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 00599C02 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 00599C08 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 00599C0E add esi, 0xC94
    c.esp = c.esp + 0xCu;  // 00599C14 add esp, 0x0C
    ua = c.eax; ub = 0x3u;
    c.ebx = 0x1u;  // 00599C1A mov ebx, 0x01
    if (ua <= ub) {  // 00599C1F jnbe 0x00599C2C
        Push(c, 0x7u);  // 00599C21 push 0x07
        Push(c, 0x4u);  // 00599C23 push 0x04
        c.ecx = c.esi;  // 00599C25 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00599C2C);  // 00599C27 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00599C2C mov esi, [esi]
    Push(c, c.ecx);  // 00599C2E push ecx
    c.eax = c.esp;  // 00599C2F mov eax, esp
    Push(c, c.edi);  // 00599C31 push edi
    c.esi = c.esi + 0xCu;  // 00599C32 add esi, 0x0C
    c.esi = R32(c.esi);  // 00599C35 mov esi, [esi]
    Push(c, c.ebx);  // 00599C37 push ebx
    W8(c.eax, uint8_t(0x1u));  // 00599C38 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 00599C3B push ecx
    c.eax = c.esp;  // 00599C3C mov eax, esp
    W32(c.eax, c.esi);  // 00599C3E mov [eax], esi
    CallAt(c, 0x00593690, 0x00599C45);  // 00599C40 call 0x00593690
    Push(c, 0x3F800000u);  // 00599C45 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00599C4F);  // 00599C4A call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00599C4F add esp, 0x14
    c.edi = Pop(c);  // 00599C52 pop edi
    c.esi = Pop(c);  // 00599C53 pop esi
    c.ebx = Pop(c);  // 00599C54 pop ebx
    c.esp = c.esp + 0x30u;  // 00599C55 add esp, 0x30
    return Ret(c);  // 00599C58 ret
}

// BroLvl_liberator_WaitTillLoop_5B16A0 (005B16A0): a piece of FUN_005b0ac0 (+0xBE0); the texts r_znear; calls Scr_WaitTill, Scr_AddThreadImport, Scr_Wait, BroLvl_liberator_PlayDialogArray, BroLvl_liberator_CheckNoLock, Scr_WaitFrames, ScrField_h226a4d8b_LIBEATOR_56B8E0; the script interface's 0x9221A4, 0x922588, 0x9227FC, 0x9222E8; a loop
void BroLvl_liberator_WaitTillLoop_5B16A0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921E54u);  // 005B16A0 mov eax, [0x00921E54]
    ua = c.eax;
    Push(c, c.esi);  // 005B16A7 push esi
    if (ua != 0) {  // 005B16A8 jz 0x005B16AF
        c.ecx = c.eax + 0x4u;  // 005B16AA lea ecx, [eax+0x04]
        goto loc_005B16B1;  // 005B16AD jmp 0x005B16B1
    }
    c.ecx = 0u;  // 005B16AF xor ecx, ecx
loc_005B16B1:
    c.eax = 0xC8C84A20u;  // 005B16B1 mov eax, 0xC8C84A20
    Push(c, c.eax);  // 005B16B6 push eax
    Push(c, c.ecx);  // 005B16B7 push ecx
    c.ecx = R32(c.ecx);  // 005B16B8 mov ecx, [ecx]
    c.eax = c.esp;  // 005B16BA mov eax, esp
    W32(c.eax, c.ecx);  // 005B16BC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005B16C3);  // 005B16BE call 0x0011E570
    c.eax = R32(0x921E54u);  // 005B16C3 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B16C8 add esp, 0x08
    if (c.eax != 0) {  // 005B16CD jz 0x005B16D4
        c.ecx = c.eax + 0x4u;  // 005B16CF lea ecx, [eax+0x04]
        goto loc_005B16D6;  // 005B16D2 jmp 0x005B16D6
    }
    c.ecx = 0u;  // 005B16D4 xor ecx, ecx
loc_005B16D6:
    c.edx = R32(c.ecx);  // 005B16D6 mov edx, [ecx]
    Push(c, c.ecx);  // 005B16D8 push ecx
    c.eax = c.esp;  // 005B16D9 mov eax, esp
    Push(c, 0x5B0000u);  // 005B16DB push 0x5B0000
    Push(c, 0x0u);  // 005B16E0 push 0x00
    Push(c, 0x0u);  // 005B16E2 push 0x00
    Push(c, 0x0u);  // 005B16E4 push 0x00
    Push(c, 0x0u);  // 005B16E6 push 0x00
    W32(c.eax, c.edx);  // 005B16E8 mov [eax], edx
    CallAt(c, 0x0011A910, 0x005B16EF);  // 005B16EA call 0x0011A910
    c.eax = R32(0x921E54u);  // 005B16EF mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B16F4 add esp, 0x18
    if (c.eax != 0) {  // 005B16F9 jz 0x005B1700
        c.ecx = c.eax + 0x4u;  // 005B16FB lea ecx, [eax+0x04]
        goto loc_005B1702;  // 005B16FE jmp 0x005B1702
    }
    c.ecx = 0u;  // 005B1700 xor ecx, ecx
loc_005B1702:
    c.eax = 0x1455B627u;  // 005B1702 mov eax, 0x1455B627
    Push(c, c.eax);  // 005B1707 push eax
    Push(c, c.ecx);  // 005B1708 push ecx
    c.ecx = R32(c.ecx);  // 005B1709 mov ecx, [ecx]
    c.eax = c.esp;  // 005B170B mov eax, esp
    W32(c.eax, c.ecx);  // 005B170D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005B1714);  // 005B170F call 0x0011E570
    c.eax = R32(0x921E54u);  // 005B1714 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xDD4u);  // 005B1719 mov ecx, [eax+0xDD4]
    c.esp = c.esp + 0x8u;  // 005B171F add esp, 0x08
    if (c.ecx == 0) {  // 005B1724 jnz 0x005B1759
        Push(c, 0x3F800000u);  // 005B1726 push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x005B1730);  // 005B172B call 0x0011E4F0
        c.edx = R32(0x921E68u);  // 005B1730 mov edx, [0x00921E68]
        c.esi = c.esp;  // 005B1736 mov esi, esp
        c.eax = 0xDu;  // 005B1738 mov eax, 0x0D
        Push(c, c.eax);  // 005B173D push eax
        c.ecx = 0x3u;  // 005B173E mov ecx, 0x03
        Push(c, c.ecx);  // 005B1743 push ecx
        Push(c, c.ecx);  // 005B1744 push ecx
        c.eax = c.esp;  // 005B1745 mov eax, esp
        W8(c.esi, uint8_t(0x1u));  // 005B1747 mov byte ptr [esi], 0x01
        W32(c.eax, c.edx);  // 005B174A mov [eax], edx
        CallAt(c, 0x00593690, 0x005B1751);  // 005B174C call 0x00593690
        c.eax = R32(0x921E54u);  // 005B1751 mov eax, [0x00921E54]
        c.esp = c.esp + 0x10u;  // 005B1756 add esp, 0x10
    }
    if (c.eax != 0) {  // 005B175B jz 0x005B1762
        c.eax = c.eax + 0x4u;  // 005B175D add eax, 0x04
        goto loc_005B1764;  // 005B1760 jmp 0x005B1764
    }
    c.eax = 0u;  // 005B1762 xor eax, eax
loc_005B1764:
    c.eax = R32(c.eax);  // 005B1764 mov eax, [eax]
    Push(c, 0xDADE08F3u);  // 005B1766 push 0xDADE08F3
    Push(c, c.eax);  // 005B176B push eax
    CallAt(c, R32(0x9221A4u), 0x005B1772);  // 005B176C call [0x009221A4]
    Push(c, 0x3F000000u);  // 005B1772 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005B177C);  // 005B1777 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 005B177C mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B1781 add esp, 0x0C
    if (c.eax != 0) {  // 005B1786 jz 0x005B178D
        c.eax = c.eax + 0x4u;  // 005B1788 add eax, 0x04
        goto loc_005B178F;  // 005B178B jmp 0x005B178F
    }
    c.eax = 0u;  // 005B178D xor eax, eax
loc_005B178F:
    c.eax = R32(c.eax);  // 005B178F mov eax, [eax]
    Push(c, 0xF0CF45DDu);  // 005B1791 push 0xF0CF45DD
    Push(c, c.eax);  // 005B1796 push eax
    CallAt(c, R32(0x9221A4u), 0x005B179D);  // 005B1797 call [0x009221A4]
    c.edx = R32(0x921E54u);  // 005B179D mov edx, [0x00921E54]
    W8(c.edx + 0xC90u, uint8_t(0x0u));  // 005B17A3 mov byte ptr [edx+0xC90], 0x00
    c.eax = R32(0x921E54u);  // 005B17AA mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B17AF add esp, 0x08
    if (c.eax != 0) {  // 005B17B4 jz 0x005B17BB
        c.ecx = c.eax + 0x4u;  // 005B17B6 lea ecx, [eax+0x04]
        goto loc_005B17BD;  // 005B17B9 jmp 0x005B17BD
    }
    c.ecx = 0u;  // 005B17BB xor ecx, ecx
loc_005B17BD:
    c.eax = 0x1323ABCCu;  // 005B17BD mov eax, 0x1323ABCC
    Push(c, c.eax);  // 005B17C2 push eax
    Push(c, c.ecx);  // 005B17C3 push ecx
    c.ecx = R32(c.ecx);  // 005B17C4 mov ecx, [ecx]
    c.eax = c.esp;  // 005B17C6 mov eax, esp
    W32(c.eax, c.ecx);  // 005B17C8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005B17CF);  // 005B17CA call 0x0011E570
    c.esp = c.esp + 0x4u;  // 005B17CF add esp, 0x04
    c.eax = c.esp;  // 005B17D2 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 005B17D4 mov byte ptr [eax], 0x01
    c.edx = R32(0x921E68u);  // 005B17D7 mov edx, [0x00921E68]
    Push(c, c.ecx);  // 005B17DD push ecx
    c.eax = c.esp;  // 005B17DE mov eax, esp
    W32(c.eax, c.edx);  // 005B17E0 mov [eax], edx
    CallAt(c, 0x0056C7F0, 0x005B17E7);  // 005B17E2 call 0x0056C7F0
    c.eax = R32(0x921E54u);  // 005B17E7 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD4u);  // 005B17EC mov eax, [eax+0xCD4]
    Push(c, c.eax);  // 005B17F2 push eax
    CallAt(c, R32(0x922588u), 0x005B17F9);  // 005B17F3 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 005B17F9 mov ecx, [0x00921E68]
    c.esp = c.esp + 0xCu;  // 005B17FF add esp, 0x0C
    if (c.eax != c.ecx) goto loc_005B182D;  // 005B1804 jnz 0x005B182D
loc_005B1806:
    Push(c, 0x0u);  // 005B1806 push 0x00
    CallAt(c, 0x0011E540, 0x005B180D);  // 005B1808 call 0x0011E540
    c.ecx = R32(0x921E54u);  // 005B180D mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xCD4u);  // 005B1813 mov eax, [ecx+0xCD4]
    Push(c, c.eax);  // 005B1819 push eax
    CallAt(c, R32(0x922588u), 0x005B1820);  // 005B181A call [0x00922588]
    c.ecx = R32(0x921E68u);  // 005B1820 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 005B1826 add esp, 0x08
    if (c.eax == c.ecx) goto loc_005B1806;  // 005B182B jz 0x005B1806
loc_005B182D:
    Push(c, c.ecx);  // 005B182D push ecx
    c.eax = c.esp;  // 005B182E mov eax, esp
    W32(c.eax, c.ecx);  // 005B1830 mov [eax], ecx
    CallAt(c, 0x0056B8E0, 0x005B1837);  // 005B1832 call 0x0056B8E0
    c.edx = R32(0x921E68u);  // 005B1837 mov edx, [0x00921E68]
    Push(c, c.eax);  // 005B183D push eax
    Push(c, c.edx);  // 005B183E push edx
    CallAt(c, R32(0x9227FCu), 0x005B1845);  // 005B183F call [0x009227FC]
    c.eax = R32(0x921E54u);  // 005B1845 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xC78u);  // 005B184A mov ecx, [eax+0xC78]
    Push(c, c.ecx);  // 005B1850 push ecx
    Push(c, 0x83C35Cu);  // 005B1851 push 0x83C35C
    CallAt(c, R32(0x9222E8u), 0x005B185C);  // 005B1856 call [0x009222E8]
    c.esp = c.esp + 0x14u;  // 005B185C add esp, 0x14
    c.esi = Pop(c);  // 005B185F pop esi
    return Ret(c);  // 005B1860 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0056BDA0) { decomp::BroLvl_liberator_WaitTillLoop_56BDA0(ctx); }
DECOMP_FUNC(0056C500) { decomp::BroLvl_liberator_WaitTillLoop_56C500(ctx); }
DECOMP_FUNC(0056DEB0) { decomp::BroLvl_liberator_WaitTill_56DEB0(ctx); }
DECOMP_FUNC(00576ED0) { decomp::BroLvl_liberator_Wait_576ED0(ctx); }
DECOMP_FUNC(0057D2CD) { decomp::BroLvl_liberator_FighterFlyby_WaitTillLoop_57D2CD(ctx); }
DECOMP_FUNC(00582220) { decomp::BroLvl_liberator_WaitFramesLoop_582220(ctx); }
DECOMP_FUNC(00599A60) { decomp::BroLvl_liberator_WaitFramesLoop_599A60(ctx); }
DECOMP_FUNC(005B16A0) { decomp::BroLvl_liberator_WaitTillLoop_5B16A0(ctx); }
