// script / LIBEATOR mission section, agent 2 round 40: libeator level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_libeator_EndOn_SetAngles (0056BFE0): calls the script interface's Scr_EndOn (3 times), the script interface's ScrEnt_SetAngles, the script interface's ScrEnt_GetAngles, ScrField_h226a4d8b_LIBEATOR_56B8E0, the script interface's Scr_RandomFloat (5 times), the script interface's ScrEnt_GetAngles (3 times), the script interface's GScr_RotateTo, Scr_WaitTill, Scr_Wait, the script interface's ScrEnt_GetAngles (3 times), the script interface's GScr_RotateTo, Scr_WaitTill
void BroLvl_libeator_EndOn_SetAngles(X86Context& c) {
    c.esp = c.esp - 0xC8u;  // 0056BFE0 sub esp, 0xC8
    Push(c, c.ebx);  // 0056BFE6 push ebx
    Push(c, c.ebp);  // 0056BFE7 push ebp
    Push(c, c.esi);  // 0056BFE8 push esi
    c.esi = R32(c.esp + 0xD8u);  // 0056BFE9 mov esi, [esp+0xD8]
    Push(c, c.edi);  // 0056BFF0 push edi
    Push(c, 0x6730AE8u);  // 0056BFF1 push 0x6730AE8
    Push(c, c.esi);  // 0056BFF6 push esi
    CallAt(c, R32(0x922188u), 0x0056BFFD);  // 0056BFF7 call [0x00922188]
    Push(c, 0x67D29A7u);  // 0056BFFD push 0x67D29A7
    Push(c, c.esi);  // 0056C002 push esi
    CallAt(c, R32(0x922188u), 0x0056C009);  // 0056C003 call [0x00922188]
    Push(c, 0x1D084530u);  // 0056C009 push 0x1D084530
    Push(c, c.esi);  // 0056C00E push esi
    CallAt(c, R32(0x922188u), 0x0056C015);  // 0056C00F call [0x00922188]
    c.xmm[0] = X86Xmm{};  // 0056C015 xorps xmm0, xmm0
    c.esp = c.esp + 0xCu;  // 0056C018 add esp, 0x0C
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0056C01B movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 0056C021 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0056C025 mov eax, esp
    W32(c.eax, c.ecx);  // 0056C027 mov [eax], ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0056C029 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 0056C02F mov edx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0056C033 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 0056C039 mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 0056C03D mov [eax+0x04], edx
    Push(c, c.esi);  // 0056C040 push esi
    W32(c.eax + 0x8u, c.ecx);  // 0056C041 mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x0056C04A);  // 0056C044 call [0x00922BA4]
    c.edx = c.esp + 0x4Cu;  // 0056C04A lea edx, [esp+0x4C]
    Push(c, c.esi);  // 0056C04E push esi
    Push(c, c.edx);  // 0056C04F push edx
    CallAt(c, R32(0x922BA0u), 0x0056C056);  // 0056C050 call [0x00922BA0]
    c.edi = R32(c.eax);  // 0056C056 mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 0056C058 mov ebx, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 0056C05B mov ebp, [eax+0x08]
    c.esp = c.esp + 0x14u;  // 0056C05E add esp, 0x14
    c.eax = c.esp;  // 0056C061 mov eax, esp
    W32(c.eax, c.esi);  // 0056C063 mov [eax], esi
    CallAt(c, 0x0056B8E0, 0x0056C06A);  // 0056C065 call 0x0056B8E0
    W32(c.eax, c.edi);  // 0056C06A mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 0056C06C mov [eax+0x04], ebx
    c.ebx = 0xAE6D9D1Du;  // 0056C06F mov ebx, 0xAE6D9D1D
    W32(c.eax + 0x8u, c.ebp);  // 0056C074 mov [eax+0x08], ebp
    c.esp = c.esp + 0x4u;  // 0056C077 add esp, 0x04
    c.ebp = c.ebx;  // 0056C07A mov ebp, ebx
    c.esp = c.esp;  // 0056C07C lea esp, [esp]
loc_0056C080:
    Push(c, 0x41000000u);  // 0056C080 push 0x41000000
    CallAt(c, R32(0x922230u), 0x0056C08B);  // 0056C085 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x7BD0C8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056C08B fsubr [0x007BD0C8]
    Push(c, 0x40800000u);  // 0056C091 push 0x40800000
    FstpF(c, c.esp + 0x28u);  // 0056C096 fstp [esp+0x28]
    CallAt(c, R32(0x922230u), 0x0056C0A0);  // 0056C09A call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056C0A0 fsubr [0x0083EBA8]
    Push(c, 0x41800000u);  // 0056C0A6 push 0x41800000
    FstpF(c, c.esp + 0x30u);  // 0056C0AB fstp [esp+0x30]
    CallAt(c, R32(0x922230u), 0x0056C0B5);  // 0056C0AF call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83ED78u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056C0B5 fsubr [0x0083ED78]
    Push(c, 0x40400000u);  // 0056C0BB push 0x40400000
    FstpF(c, c.esp + 0x38u);  // 0056C0C0 fstp [esp+0x38]
    CallAt(c, R32(0x922230u), 0x0056C0CA);  // 0056C0C4 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056C0CA fadd [0x0083EBA8]
    Push(c, 0x3F000000u);  // 0056C0D0 push 0x3F000000
    FstpF(c, c.esp + 0x4Cu);  // 0056C0D5 fstp [esp+0x4C]
    CallAt(c, R32(0x922230u), 0x0056C0DF);  // 0056C0D9 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056C0DF fadd [0x0083EB24]
    c.eax = c.esp + 0xA4u;  // 0056C0E5 lea eax, [esp+0xA4]
    Push(c, c.esi);  // 0056C0EC push esi
    FstpF(c, c.esp + 0x48u);  // 0056C0ED fstp [esp+0x48]
    Push(c, c.eax);  // 0056C0F1 push eax
    CallAt(c, R32(0x922BA0u), 0x0056C0F8);  // 0056C0F2 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056C0F8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056C0FA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056C0FD mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 0056C100 mov [esp+0x30], ecx
    c.ecx = R32(c.esp + 0x44u);  // 0056C104 mov ecx, [esp+0x44]
    W32(c.esp + 0x34u, c.edx);  // 0056C108 mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.eax);  // 0056C10C mov [esp+0x38], eax
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0056C110 movss xmm0, dword ptr [esp+0x38]
    c.edx = c.esp + 0xC4u;  // 0056C116 lea edx, [esp+0xC4]
    W32(c.esp + 0x2Cu, c.ecx);  // 0056C11D mov [esp+0x2C], ecx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 0056C121 addss xmm0, [esp+0x2C]
    Push(c, c.esi);  // 0056C127 push esi
    Push(c, c.edx);  // 0056C128 push edx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0056C129 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922BA0u), 0x0056C135);  // 0056C12F call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056C135 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056C137 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056C13A mov eax, [eax+0x08]
    W32(c.esp + 0xA8u, c.ecx);  // 0056C13D mov [esp+0xA8], ecx
    c.ecx = R32(c.esp + 0x48u);  // 0056C144 mov ecx, [esp+0x48]
    W32(c.esp + 0xACu, c.edx);  // 0056C148 mov [esp+0xAC], edx
    LoadSS(c, 0, R32(c.esp + 0xACu));  // 0056C14F movss xmm0, dword ptr [esp+0xAC]
    c.edx = c.esp + 0xE4u;  // 0056C158 lea edx, [esp+0xE4]
    W32(c.esp + 0x34u, c.ecx);  // 0056C15F mov [esp+0x34], ecx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 0056C163 addss xmm0, [esp+0x34]
    Push(c, c.esi);  // 0056C169 push esi
    Push(c, c.edx);  // 0056C16A push edx
    W32(c.esp + 0xB8u, c.eax);  // 0056C16B mov [esp+0xB8], eax
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0056C172 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922BA0u), 0x0056C17E);  // 0056C178 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056C17E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056C180 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056C183 mov eax, [eax+0x08]
    W32(c.esp + 0x74u, c.ecx);  // 0056C186 mov [esp+0x74], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 0056C18A mov ecx, [esp+0x4C]
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 0056C18E movss xmm0, dword ptr [esp+0x74]
    W32(c.esp + 0x3Cu, c.ecx);  // 0056C194 mov [esp+0x3C], ecx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 0056C198 addss xmm0, [esp+0x3C]
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0056C19E movss [esp+0x8C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0056C1A7 movss xmm0, dword ptr [esp+0x58]
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0056C1AD movss [esp+0x90], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0056C1B6 movss xmm0, dword ptr [esp+0x60]
    Push(c, 0x3F000000u);  // 0056C1BC push 0x3F000000
    W32(c.esp + 0x7Cu, c.edx);  // 0056C1C1 mov [esp+0x7C], edx
    W32(c.esp + 0x80u, c.eax);  // 0056C1C5 mov [esp+0x80], eax
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 0056C1CC movss [esp+0x98], xmm0
    Push(c, 0x3F800000u);  // 0056C1D5 push 0x3F800000
    c.edi = R32(c.esp + 0x6Cu);  // 0056C1DA mov edi, [esp+0x6C]
    Push(c, c.edi);  // 0056C1DE push edi
    c.edx = c.esp + 0x98u;  // 0056C1DF lea edx, [esp+0x98]
    Push(c, c.edx);  // 0056C1E6 push edx
    Push(c, c.esi);  // 0056C1E7 push esi
    CallAt(c, R32(0x9227A8u), 0x0056C1EE);  // 0056C1E8 call [0x009227A8]
    c.esp = c.esp + 0x40u;  // 0056C1EE add esp, 0x40
    Push(c, c.ebx);  // 0056C1F1 push ebx
    Push(c, c.ecx);  // 0056C1F2 push ecx
    c.eax = c.esp;  // 0056C1F3 mov eax, esp
    W32(c.eax, c.esi);  // 0056C1F5 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056C1FC);  // 0056C1F7 call 0x0011E570
    c.eax = R32(c.esp + 0x38u);  // 0056C1FC mov eax, [esp+0x38]
    Push(c, c.eax);  // 0056C200 push eax
    CallAt(c, 0x0011E4F0, 0x0056C206);  // 0056C201 call 0x0011E4F0
    c.ecx = c.esp + 0xA8u;  // 0056C206 lea ecx, [esp+0xA8]
    Push(c, c.esi);  // 0056C20D push esi
    Push(c, c.ecx);  // 0056C20E push ecx
    CallAt(c, R32(0x922BA0u), 0x0056C215);  // 0056C20F call [0x00922BA0]
    c.edx = R32(c.eax);  // 0056C215 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0056C217 mov ecx, [eax+0x04]
    W32(c.esp + 0x8Cu, c.edx);  // 0056C21A mov [esp+0x8C], edx
    c.edx = R32(c.eax + 0x8u);  // 0056C221 mov edx, [eax+0x08]
    c.eax = c.esp + 0xC8u;  // 0056C224 lea eax, [esp+0xC8]
    Push(c, c.esi);  // 0056C22B push esi
    Push(c, c.eax);  // 0056C22C push eax
    W32(c.esp + 0x98u, c.ecx);  // 0056C22D mov [esp+0x98], ecx
    W32(c.esp + 0x9Cu, c.edx);  // 0056C234 mov [esp+0x9C], edx
    CallAt(c, R32(0x922BA0u), 0x0056C241);  // 0056C23B call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056C241 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056C243 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056C246 mov eax, [eax+0x08]
    W32(c.esp + 0x70u, c.ecx);  // 0056C249 mov [esp+0x70], ecx
    c.ecx = c.esp + 0xE8u;  // 0056C24D lea ecx, [esp+0xE8]
    Push(c, c.esi);  // 0056C254 push esi
    Push(c, c.ecx);  // 0056C255 push ecx
    W32(c.esp + 0x7Cu, c.edx);  // 0056C256 mov [esp+0x7C], edx
    W32(c.esp + 0x80u, c.eax);  // 0056C25A mov [esp+0x80], eax
    CallAt(c, R32(0x922BA0u), 0x0056C267);  // 0056C261 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0056C267 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0056C269 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(c.esp + 0xA4u));  // 0056C26C movss xmm0, dword ptr [esp+0xA4]
    LoadSS(c, 1, R32(c.esp + 0x7Cu));  // 0056C275 movss xmm1, dword ptr [esp+0x7C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x4Cu);  // 0056C27B subss xmm0, [esp+0x4C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x48u);  // 0056C281 subss xmm1, [esp+0x48]
    Push(c, 0x3F800000u);  // 0056C287 push 0x3F800000
    W32(c.esp + 0x94u, c.edx);  // 0056C28C mov [esp+0x94], edx
    c.edx = R32(c.eax + 0x8u);  // 0056C293 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x94u));  // 0056C296 movss xmm2, dword ptr [esp+0x94]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x48u);  // 0056C29F subss xmm2, [esp+0x48]
    Push(c, 0x3F000000u);  // 0056C2A5 push 0x3F000000
    Push(c, c.edi);  // 0056C2AA push edi
    c.eax = c.esp + 0x6Cu;  // 0056C2AB lea eax, [esp+0x6C]
    Push(c, c.eax);  // 0056C2AF push eax
    Push(c, c.esi);  // 0056C2B0 push esi
    W32(c.esp + 0xA8u, c.ecx);  // 0056C2B1 mov [esp+0xA8], ecx
    W32(c.esp + 0xACu, c.edx);  // 0056C2B8 mov [esp+0xAC], edx
    W32(c.esp + 0x74u, c.xmm[2].u[0]);  // 0056C2BF movss [esp+0x74], xmm2
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 0056C2C5 movss [esp+0x78], xmm1
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0056C2CB movss [esp+0x7C], xmm0
    CallAt(c, R32(0x9227A8u), 0x0056C2D7);  // 0056C2D1 call [0x009227A8]
    c.esp = c.esp + 0x38u;  // 0056C2D7 add esp, 0x38
    Push(c, c.ebp);  // 0056C2DA push ebp
    Push(c, c.ecx);  // 0056C2DB push ecx
    c.eax = c.esp;  // 0056C2DC mov eax, esp
    W32(c.eax, c.esi);  // 0056C2DE mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056C2E5);  // 0056C2E0 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0056C2E5 add esp, 0x08
    goto loc_0056C080;  // 0056C2E8 jmp 0x0056C080
}

// BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find (0056EC50): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_WaitTill, the script interface's GScr_FreeSound (8 times), the script interface's GScr_Delete
void BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0056EC50 sub esp, 0x10
    Push(c, c.ebx);  // 0056EC53 push ebx
    Push(c, c.ebp);  // 0056EC54 push ebp
    Push(c, c.esi);  // 0056EC55 push esi
    Push(c, c.edi);  // 0056EC56 push edi
    c.edi = R32(c.esp + 0x28u);  // 0056EC57 mov edi, [esp+0x28]
    Push(c, c.edi);  // 0056EC5B push edi
    CallAt(c, 0x0011DB20, 0x0056EC61);  // 0056EC5C call 0x0011DB20
    c.esi = c.eax;  // 0056EC61 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056EC63 add esp, 0x04
    if (c.esi == 0) {  // 0056EC68 jnz 0x0056EC6F
        c.esi = 0x922E94u;  // 0056EC6A mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0056EC6F push 0x3768B8
    c.ecx = c.esi;  // 0056EC74 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056EC7B);  // 0056EC76 call 0x0011DB70
    if (c.eax == 0) {  // 0056EC7D jnz 0x0056EC91
        c.eax = R32(0x922EC0u);  // 0056EC7F mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056EC84 push eax
        Push(c, 0x3768B8u);  // 0056EC85 push 0x3768B8
        c.ecx = c.esi;  // 0056EC8A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056EC91);  // 0056EC8C call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0056EC91 mov eax, [eax]
    Push(c, c.edi);  // 0056EC93 push edi
    W32(c.esp + 0x14u, c.eax);  // 0056EC94 mov [esp+0x14], eax
    CallAt(c, 0x0011DB20, 0x0056EC9D);  // 0056EC98 call 0x0011DB20
    c.esi = c.eax;  // 0056EC9D mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056EC9F add esp, 0x04
    if (c.esi == 0) {  // 0056ECA4 jnz 0x0056ECAB
        c.esi = 0x922E94u;  // 0056ECA6 mov esi, 0x922E94
    }
    Push(c, 0x6ED1731u);  // 0056ECAB push 0x6ED1731
    c.ecx = c.esi;  // 0056ECB0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056ECB7);  // 0056ECB2 call 0x0011DB70
    if (c.eax == 0) {  // 0056ECB9 jnz 0x0056ECCD
        c.eax = R32(0x922EC0u);  // 0056ECBB mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056ECC0 push eax
        Push(c, 0x6ED1731u);  // 0056ECC1 push 0x6ED1731
        c.ecx = c.esi;  // 0056ECC6 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056ECCD);  // 0056ECC8 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0056ECCD mov ecx, [eax]
    Push(c, c.edi);  // 0056ECCF push edi
    W32(c.esp + 0x18u, c.ecx);  // 0056ECD0 mov [esp+0x18], ecx
    CallAt(c, 0x0011DB20, 0x0056ECD9);  // 0056ECD4 call 0x0011DB20
    c.esi = c.eax;  // 0056ECD9 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056ECDB add esp, 0x04
    if (c.esi == 0) {  // 0056ECE0 jnz 0x0056ECE7
        c.esi = 0x922E94u;  // 0056ECE2 mov esi, 0x922E94
    }
    Push(c, 0x6ED1732u);  // 0056ECE7 push 0x6ED1732
    c.ecx = c.esi;  // 0056ECEC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056ECF3);  // 0056ECEE call 0x0011DB70
    if (c.eax == 0) {  // 0056ECF5 jnz 0x0056ED09
        c.eax = R32(0x922EC0u);  // 0056ECF7 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056ECFC push eax
        Push(c, 0x6ED1732u);  // 0056ECFD push 0x6ED1732
        c.ecx = c.esi;  // 0056ED02 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056ED09);  // 0056ED04 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0056ED09 mov edx, [eax]
    Push(c, c.edi);  // 0056ED0B push edi
    W32(c.esp + 0x1Cu, c.edx);  // 0056ED0C mov [esp+0x1C], edx
    CallAt(c, 0x0011DB20, 0x0056ED15);  // 0056ED10 call 0x0011DB20
    c.esi = c.eax;  // 0056ED15 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056ED17 add esp, 0x04
    if (c.esi == 0) {  // 0056ED1C jnz 0x0056ED23
        c.esi = 0x922E94u;  // 0056ED1E mov esi, 0x922E94
    }
    Push(c, 0x6ED1733u);  // 0056ED23 push 0x6ED1733
    c.ecx = c.esi;  // 0056ED28 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056ED2F);  // 0056ED2A call 0x0011DB70
    if (c.eax == 0) {  // 0056ED31 jnz 0x0056ED45
        c.eax = R32(0x922EC0u);  // 0056ED33 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056ED38 push eax
        Push(c, 0x6ED1733u);  // 0056ED39 push 0x6ED1733
        c.ecx = c.esi;  // 0056ED3E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056ED45);  // 0056ED40 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0056ED45 mov eax, [eax]
    c.ebp = R32(c.esp + 0x2Cu);  // 0056ED47 mov ebp, [esp+0x2C]
    Push(c, c.ebp);  // 0056ED4B push ebp
    W32(c.esp + 0x20u, c.eax);  // 0056ED4C mov [esp+0x20], eax
    CallAt(c, 0x0011DB20, 0x0056ED55);  // 0056ED50 call 0x0011DB20
    c.esi = c.eax;  // 0056ED55 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056ED57 add esp, 0x04
    if (c.esi == 0) {  // 0056ED5C jnz 0x0056ED63
        c.esi = 0x922E94u;  // 0056ED5E mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0056ED63 push 0x3768B8
    c.ecx = c.esi;  // 0056ED68 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056ED6F);  // 0056ED6A call 0x0011DB70
    if (c.eax == 0) {  // 0056ED71 jnz 0x0056ED85
        c.eax = R32(0x922EC0u);  // 0056ED73 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056ED78 push eax
        Push(c, 0x3768B8u);  // 0056ED79 push 0x3768B8
        c.ecx = c.esi;  // 0056ED7E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056ED85);  // 0056ED80 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0056ED85 mov ecx, [eax]
    Push(c, c.ebp);  // 0056ED87 push ebp
    W32(c.esp + 0x30u, c.ecx);  // 0056ED88 mov [esp+0x30], ecx
    CallAt(c, 0x0011DB20, 0x0056ED91);  // 0056ED8C call 0x0011DB20
    c.esi = c.eax;  // 0056ED91 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056ED93 add esp, 0x04
    if (c.esi == 0) {  // 0056ED98 jnz 0x0056ED9F
        c.esi = 0x922E94u;  // 0056ED9A mov esi, 0x922E94
    }
    Push(c, 0x6ED1731u);  // 0056ED9F push 0x6ED1731
    c.ecx = c.esi;  // 0056EDA4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056EDAB);  // 0056EDA6 call 0x0011DB70
    if (c.eax == 0) {  // 0056EDAD jnz 0x0056EDC1
        c.eax = R32(0x922EC0u);  // 0056EDAF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056EDB4 push eax
        Push(c, 0x6ED1731u);  // 0056EDB5 push 0x6ED1731
        c.ecx = c.esi;  // 0056EDBA mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056EDC1);  // 0056EDBC call 0x0011EA10
    }
    c.ebx = R32(c.eax);  // 0056EDC1 mov ebx, [eax]
    Push(c, c.ebp);  // 0056EDC3 push ebp
    CallAt(c, 0x0011DB20, 0x0056EDC9);  // 0056EDC4 call 0x0011DB20
    c.esi = c.eax;  // 0056EDC9 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056EDCB add esp, 0x04
    if (c.esi == 0) {  // 0056EDD0 jnz 0x0056EDD7
        c.esi = 0x922E94u;  // 0056EDD2 mov esi, 0x922E94
    }
    Push(c, 0x6ED1732u);  // 0056EDD7 push 0x6ED1732
    c.ecx = c.esi;  // 0056EDDC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056EDE3);  // 0056EDDE call 0x0011DB70
    if (c.eax == 0) {  // 0056EDE5 jnz 0x0056EDF9
        c.eax = R32(0x922EC0u);  // 0056EDE7 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056EDEC push eax
        Push(c, 0x6ED1732u);  // 0056EDED push 0x6ED1732
        c.ecx = c.esi;  // 0056EDF2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056EDF9);  // 0056EDF4 call 0x0011EA10
    }
    c.edi = R32(c.eax);  // 0056EDF9 mov edi, [eax]
    Push(c, c.ebp);  // 0056EDFB push ebp
    CallAt(c, 0x0011DB20, 0x0056EE01);  // 0056EDFC call 0x0011DB20
    c.esi = c.eax;  // 0056EE01 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056EE03 add esp, 0x04
    if (c.esi == 0) {  // 0056EE08 jnz 0x0056EE0F
        c.esi = 0x922E94u;  // 0056EE0A mov esi, 0x922E94
    }
    Push(c, 0x6ED1733u);  // 0056EE0F push 0x6ED1733
    c.ecx = c.esi;  // 0056EE14 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056EE1B);  // 0056EE16 call 0x0011DB70
    if (c.eax == 0) {  // 0056EE1D jnz 0x0056EE31
        c.eax = R32(0x922EC0u);  // 0056EE1F mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056EE24 push eax
        Push(c, 0x6ED1733u);  // 0056EE25 push 0x6ED1733
        c.ecx = c.esi;  // 0056EE2A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056EE31);  // 0056EE2C call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 0056EE31 mov esi, [eax]
    c.edx = R32(c.esp + 0x28u);  // 0056EE33 mov edx, [esp+0x28]
    c.eax = 0x6730AE8u;  // 0056EE37 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0056EE3C push eax
    Push(c, c.ecx);  // 0056EE3D push ecx
    c.eax = c.esp;  // 0056EE3E mov eax, esp
    W32(c.eax, c.edx);  // 0056EE40 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0056EE47);  // 0056EE42 call 0x0011E570
    c.eax = R32(c.esp + 0x18u);  // 0056EE47 mov eax, [esp+0x18]
    c.ecx = R32(0x922EC0u);  // 0056EE4B mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 0056EE51 add esp, 0x08
    if (c.eax != c.ecx) {  // 0056EE56 jz 0x0056EE62
        Push(c, c.eax);  // 0056EE58 push eax
        CallAt(c, R32(0x9221F4u), 0x0056EE5F);  // 0056EE59 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056EE5F add esp, 0x04
    }
    c.eax = R32(c.esp + 0x14u);  // 0056EE62 mov eax, [esp+0x14]
    if (c.eax != R32(0x922EC0u)) {  // 0056EE6C jz 0x0056EE78
        Push(c, c.eax);  // 0056EE6E push eax
        CallAt(c, R32(0x9221F4u), 0x0056EE75);  // 0056EE6F call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056EE75 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 0056EE78 mov eax, [esp+0x18]
    if (c.eax != R32(0x922EC0u)) {  // 0056EE82 jz 0x0056EE8E
        Push(c, c.eax);  // 0056EE84 push eax
        CallAt(c, R32(0x9221F4u), 0x0056EE8B);  // 0056EE85 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056EE8B add esp, 0x04
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0056EE8E mov eax, [esp+0x1C]
    if (c.eax != R32(0x922EC0u)) {  // 0056EE98 jz 0x0056EEA4
        Push(c, c.eax);  // 0056EE9A push eax
        CallAt(c, R32(0x9221F4u), 0x0056EEA1);  // 0056EE9B call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056EEA1 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 0056EEA4 mov eax, [esp+0x2C]
    if (c.eax != R32(0x922EC0u)) {  // 0056EEAE jz 0x0056EEBA
        Push(c, c.eax);  // 0056EEB0 push eax
        CallAt(c, R32(0x9221F4u), 0x0056EEB7);  // 0056EEB1 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056EEB7 add esp, 0x04
    }
    if (c.ebx != R32(0x922EC0u)) {  // 0056EEC0 jz 0x0056EECC
        Push(c, c.ebx);  // 0056EEC2 push ebx
        CallAt(c, R32(0x9221F4u), 0x0056EEC9);  // 0056EEC3 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056EEC9 add esp, 0x04
    }
    if (c.edi != R32(0x922EC0u)) {  // 0056EED2 jz 0x0056EEDE
        Push(c, c.edi);  // 0056EED4 push edi
        CallAt(c, R32(0x9221F4u), 0x0056EEDB);  // 0056EED5 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056EEDB add esp, 0x04
    }
    if (c.esi != R32(0x922EC0u)) {  // 0056EEE4 jz 0x0056EEF0
        Push(c, c.esi);  // 0056EEE6 push esi
        CallAt(c, R32(0x9221F4u), 0x0056EEED);  // 0056EEE7 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056EEED add esp, 0x04
    }
    Push(c, c.ebp);  // 0056EEF0 push ebp
    CallAt(c, R32(0x922214u), 0x0056EEF7);  // 0056EEF1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056EEF7 add esp, 0x04
    if (c.eax != 0) {  // 0056EEFC jz 0x0056EF08
        Push(c, c.ebp);  // 0056EEFE push ebp
        CallAt(c, R32(0x922540u), 0x0056EF05);  // 0056EEFF call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0056EF05 add esp, 0x04
    }
    c.edi = Pop(c);  // 0056EF08 pop edi
    c.esi = Pop(c);  // 0056EF09 pop esi
    c.ebp = Pop(c);  // 0056EF0A pop ebp
    c.ebx = Pop(c);  // 0056EF0B pop ebx
    c.esp = c.esp + 0x10u;  // 0056EF0C add esp, 0x10
    return Ret(c);  // 0056EF0F ret
}

// BroLvl_liberator_BombWaterImpact (0056FD40): calls Scr_WaitTill, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, ScrField_003768B8_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_FreeSound, ScrField_06ED1731_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_FreeSound, ScrField_06ED1732_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_FreeSound, ScrField_06ED1733_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_FreeSound, the script interface's GScr_Delete, Scr_StartThread_ent_i_f_LIBEATOR ("impact_bomb_water_ns"), Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_liberator_BombWaterImpact(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0056FD40 push 0xFFFFFFFF
    Push(c, 0x34C3CAu);  // 0056FD42 push 0x34C3CA
    c.eax = R32(c.fs_base);  // 0056FD47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056FD4D push eax
    W32(c.fs_base, c.esp);  // 0056FD4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0056FD55 sub esp, 0x1C
    Push(c, c.ebx);  // 0056FD58 push ebx
    Push(c, c.esi);  // 0056FD59 push esi
    Push(c, c.edi);  // 0056FD5A push edi
    c.edi = R32(c.esp + 0x3Cu);  // 0056FD5B mov edi, [esp+0x3C]
    c.eax = 0x80CECB27u;  // 0056FD5F mov eax, 0x80CECB27
    Push(c, c.eax);  // 0056FD64 push eax
    Push(c, c.ecx);  // 0056FD65 push ecx
    c.eax = c.esp;  // 0056FD66 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0056FD68 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 0056FD6C mov [eax], edi
    CallAt(c, 0x0011E570, 0x0056FD73);  // 0056FD6E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0056FD73 add esp, 0x08
    Push(c, 0x83AB88u);  // 0056FD76 push 0x83AB88
    c.ecx = c.esp + 0x40u;  // 0056FD7B lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x0056FD84);  // 0056FD7F call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 0056FD84 lea eax, [esp+0x1C]
    Push(c, c.edi);  // 0056FD88 push edi
    Push(c, c.eax);  // 0056FD89 push eax
    W32(c.esp + 0x38u, 0x0u);  // 0056FD8A mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x922B20u), 0x0056FD98);  // 0056FD92 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056FD98 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 0056FD9A mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 0056FD9E mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 0056FDA1 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 0056FDA5 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0056FDA8 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0056FDAA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0056FDAE push ecx
    c.edx = c.esp + 0x4Cu;  // 0056FDAF lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0056FDB3 push edx
    W32(c.esp + 0x2Cu, c.eax);  // 0056FDB4 mov [esp+0x2C], eax
    CallAt(c, R32(0x9222F0u), 0x0056FDBE);  // 0056FDB8 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0056FDBE add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 0056FDC1 lea ecx, [esp+0x3C]
    c.ebx = c.eax;  // 0056FDC5 mov ebx, eax
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0056FDC7 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0056FDD4);  // 0056FDCF call 0x0011D640
    Push(c, c.ecx);  // 0056FDD4 push ecx
    c.eax = c.esp;  // 0056FDD5 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0056FDD7 mov [esp+0x40], esp
    c.esi = c.esp + 0x40u;  // 0056FDDB lea esi, [esp+0x40]
    W32(c.eax, c.edi);  // 0056FDDF mov [eax], edi
    CallAt(c, 0x0056AE40, 0x0056FDE6);  // 0056FDE1 call 0x0056AE40
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0056FDE6 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056FDE8 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 0056FDED jz 0x0056FE31
        Push(c, c.edi);  // 0056FDEF push edi
        CallAt(c, 0x0011DB20, 0x0056FDF5);  // 0056FDF0 call 0x0011DB20
        c.esi = c.eax;  // 0056FDF5 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0056FDF7 add esp, 0x04
        if (c.esi == 0) {  // 0056FDFC jnz 0x0056FE03
            c.esi = 0x922E94u;  // 0056FDFE mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 0056FE03 push 0x3768B8
        c.ecx = c.esi;  // 0056FE08 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0056FE0F);  // 0056FE0A call 0x0011DB70
        if (c.eax == 0) {  // 0056FE11 jnz 0x0056FE25
            c.eax = R32(0x922EC0u);  // 0056FE13 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0056FE18 push eax
            Push(c, 0x3768B8u);  // 0056FE19 push 0x3768B8
            c.ecx = c.esi;  // 0056FE1E mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0056FE25);  // 0056FE20 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0056FE25 mov eax, [eax]
        Push(c, c.eax);  // 0056FE27 push eax
        CallAt(c, R32(0x9221F4u), 0x0056FE2E);  // 0056FE28 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056FE2E add esp, 0x04
    }
    Push(c, c.ecx);  // 0056FE31 push ecx
    c.eax = c.esp;  // 0056FE32 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0056FE34 mov [esp+0x40], esp
    c.esi = c.esp + 0x40u;  // 0056FE38 lea esi, [esp+0x40]
    W32(c.eax, c.edi);  // 0056FE3C mov [eax], edi
    CallAt(c, 0x0056A9C0, 0x0056FE43);  // 0056FE3E call 0x0056A9C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056FE43 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056FE45 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0056FE4A jz 0x0056FE8E
        Push(c, c.edi);  // 0056FE4C push edi
        CallAt(c, 0x0011DB20, 0x0056FE52);  // 0056FE4D call 0x0011DB20
        c.esi = c.eax;  // 0056FE52 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0056FE54 add esp, 0x04
        if (c.esi == 0) {  // 0056FE59 jnz 0x0056FE60
            c.esi = 0x922E94u;  // 0056FE5B mov esi, 0x922E94
        }
        Push(c, 0x6ED1731u);  // 0056FE60 push 0x6ED1731
        c.ecx = c.esi;  // 0056FE65 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0056FE6C);  // 0056FE67 call 0x0011DB70
        if (c.eax == 0) {  // 0056FE6E jnz 0x0056FE82
            c.eax = R32(0x922EC0u);  // 0056FE70 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0056FE75 push eax
            Push(c, 0x6ED1731u);  // 0056FE76 push 0x6ED1731
            c.ecx = c.esi;  // 0056FE7B mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0056FE82);  // 0056FE7D call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0056FE82 mov eax, [eax]
        Push(c, c.eax);  // 0056FE84 push eax
        CallAt(c, R32(0x9221F4u), 0x0056FE8B);  // 0056FE85 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056FE8B add esp, 0x04
    }
    Push(c, c.ecx);  // 0056FE8E push ecx
    c.eax = c.esp;  // 0056FE8F mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0056FE91 mov [esp+0x40], esp
    c.esi = c.esp + 0x40u;  // 0056FE95 lea esi, [esp+0x40]
    W32(c.eax, c.edi);  // 0056FE99 mov [eax], edi
    CallAt(c, 0x0056AAB0, 0x0056FEA0);  // 0056FE9B call 0x0056AAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056FEA0 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056FEA2 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0056FEA7 jz 0x0056FEEB
        Push(c, c.edi);  // 0056FEA9 push edi
        CallAt(c, 0x0011DB20, 0x0056FEAF);  // 0056FEAA call 0x0011DB20
        c.esi = c.eax;  // 0056FEAF mov esi, eax
        c.esp = c.esp + 0x4u;  // 0056FEB1 add esp, 0x04
        if (c.esi == 0) {  // 0056FEB6 jnz 0x0056FEBD
            c.esi = 0x922E94u;  // 0056FEB8 mov esi, 0x922E94
        }
        Push(c, 0x6ED1732u);  // 0056FEBD push 0x6ED1732
        c.ecx = c.esi;  // 0056FEC2 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0056FEC9);  // 0056FEC4 call 0x0011DB70
        if (c.eax == 0) {  // 0056FECB jnz 0x0056FEDF
            c.eax = R32(0x922EC0u);  // 0056FECD mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0056FED2 push eax
            Push(c, 0x6ED1732u);  // 0056FED3 push 0x6ED1732
            c.ecx = c.esi;  // 0056FED8 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0056FEDF);  // 0056FEDA call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0056FEDF mov eax, [eax]
        Push(c, c.eax);  // 0056FEE1 push eax
        CallAt(c, R32(0x9221F4u), 0x0056FEE8);  // 0056FEE2 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056FEE8 add esp, 0x04
    }
    Push(c, c.ecx);  // 0056FEEB push ecx
    c.eax = c.esp;  // 0056FEEC mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0056FEEE mov [esp+0x40], esp
    c.esi = c.esp + 0x40u;  // 0056FEF2 lea esi, [esp+0x40]
    W32(c.eax, c.edi);  // 0056FEF6 mov [eax], edi
    CallAt(c, 0x0056B150, 0x0056FEFD);  // 0056FEF8 call 0x0056B150
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056FEFD mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056FEFF add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0056FF04 jz 0x0056FF48
        Push(c, c.edi);  // 0056FF06 push edi
        CallAt(c, 0x0011DB20, 0x0056FF0C);  // 0056FF07 call 0x0011DB20
        c.esi = c.eax;  // 0056FF0C mov esi, eax
        c.esp = c.esp + 0x4u;  // 0056FF0E add esp, 0x04
        if (c.esi == 0) {  // 0056FF13 jnz 0x0056FF1A
            c.esi = 0x922E94u;  // 0056FF15 mov esi, 0x922E94
        }
        Push(c, 0x6ED1733u);  // 0056FF1A push 0x6ED1733
        c.ecx = c.esi;  // 0056FF1F mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0056FF26);  // 0056FF21 call 0x0011DB70
        if (c.eax == 0) {  // 0056FF28 jnz 0x0056FF3C
            c.eax = R32(0x922EC0u);  // 0056FF2A mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0056FF2F push eax
            Push(c, 0x6ED1733u);  // 0056FF30 push 0x6ED1733
            c.ecx = c.esi;  // 0056FF35 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0056FF3C);  // 0056FF37 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0056FF3C mov eax, [eax]
        Push(c, c.eax);  // 0056FF3E push eax
        CallAt(c, R32(0x9221F4u), 0x0056FF45);  // 0056FF3F call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056FF45 add esp, 0x04
    }
    Push(c, c.edi);  // 0056FF48 push edi
    CallAt(c, R32(0x922540u), 0x0056FF4F);  // 0056FF49 call [0x00922540]
    c.ecx = c.esp;  // 0056FF4F mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0056FF51 mov [esp+0x40], esp
    Push(c, 0x8057ACu);  // 0056FF55 push 0x8057AC
    CallAt(c, 0x0011EB50, 0x0056FF5F);  // 0056FF5A call 0x0011EB50
    Push(c, c.ecx);  // 0056FF5F push ecx
    c.eax = c.esp;  // 0056FF60 mov eax, esp
    W32(c.eax, c.ebx);  // 0056FF62 mov [eax], ebx
    c.eax = c.esp + 0x44u;  // 0056FF64 lea eax, [esp+0x44]
    W32(c.esp + 0x44u, c.esp);  // 0056FF68 mov [esp+0x44], esp
    Push(c, c.eax);  // 0056FF6C push eax
    CallAt(c, 0x0056F060, 0x0056FF72);  // 0056FF6D call 0x0056F060
    Push(c, 0x3F800000u);  // 0056FF72 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0056FF7C);  // 0056FF77 call 0x0011E4F0
    Push(c, c.ebx);  // 0056FF7C push ebx
    CallAt(c, R32(0x922540u), 0x0056FF83);  // 0056FF7D call [0x00922540]
    c.ecx = R32(c.esp + 0x3Cu);  // 0056FF83 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x14u;  // 0056FF87 add esp, 0x14
    c.edi = Pop(c);  // 0056FF8A pop edi
    c.esi = Pop(c);  // 0056FF8B pop esi
    W32(c.fs_base, c.ecx);  // 0056FF8C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0056FF93 pop ebx
    c.esp = c.esp + 0x28u;  // 0056FF94 add esp, 0x28
    return Ret(c);  // 0056FF97 ret
}

// BroLvl_libeator_RandomFloatRange_RandomInt_script_origin (00579E4A): calls the script interface's Scr_RandomFloatRange (3 times), the script interface's Scr_RandomInt (3 times), the script interface's ScrEnt_GetOrigin (3 times), the script interface's GScr_Spawn ("script_origin"), Scr_Wait, the script interface's GScr_PlaySound ("flak_generic_pushed"), the script interface's Scr_RandomInt, the script interface's ScrEnt_GetOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_libeator_RandomFloatRange_RandomInt_script_origin(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_00579E4A;
loc_00579E40:
    W32(c.esp + 0x18u, 0x1F4u);  // 00579E40 mov dword ptr [esp+0x18], 0x1F4
    goto loc_00579E50;  // 00579E48 jmp 0x00579E50
loc_00579E4A:
    c.ebx = c.ebx;  // 00579E4A lea ebx, [ebx]
loc_00579E50:
    Push(c, 0x3F800000u);  // 00579E50 push 0x3F800000
    Push(c, 0xBF800000u);  // 00579E55 push 0xBF800000
    CallAt(c, R32(0x922238u), 0x00579E60);  // 00579E5A call [0x00922238]
    Push(c, 0x3F800000u);  // 00579E60 push 0x3F800000
    FstpF(c, c.esp + 0x30u);  // 00579E65 fstp [esp+0x30]
    Push(c, 0xBF800000u);  // 00579E69 push 0xBF800000
    CallAt(c, R32(0x922238u), 0x00579E74);  // 00579E6E call [0x00922238]
    Push(c, 0x40000000u);  // 00579E74 push 0x40000000
    FstpF(c, c.esp + 0x30u);  // 00579E79 fstp [esp+0x30]
    Push(c, 0xC0000000u);  // 00579E7D push 0xC0000000
    CallAt(c, R32(0x922238u), 0x00579E88);  // 00579E82 call [0x00922238]
    FstpF(c, c.esp + 0x38u);  // 00579E88 fstp [esp+0x38]
    Push(c, 0xC00u);  // 00579E8C push 0xC00
    CallAt(c, R32(0x92222Cu), 0x00579E97);  // 00579E91 call [0x0092222C]
    c.esi = c.eax;  // 00579E97 mov esi, eax
    Push(c, 0xC00u);  // 00579E99 push 0xC00
    c.esi = c.esi + 0x400u;  // 00579E9E add esi, 0x400
    CallAt(c, R32(0x92222Cu), 0x00579EAA);  // 00579EA4 call [0x0092222C]
    c.edi = c.eax;  // 00579EAA mov edi, eax
    Push(c, 0x600u);  // 00579EAC push 0x600
    c.edi = c.edi + 0x400u;  // 00579EB1 add edi, 0x400
    CallAt(c, R32(0x92222Cu), 0x00579EBD);  // 00579EB7 call [0x0092222C]
    LoadSS(c, 1, R32(0x922EACu));  // 00579EBD movss xmm1, dword ptr [0x00922EAC]
    c.ecx = c.eax;  // 00579EC5 mov ecx, eax
    c.eax = R32(c.esp + 0x48u);  // 00579EC7 mov eax, [esp+0x48]
    W32(c.esp + 0x34u, c.eax);  // 00579ECB mov [esp+0x34], eax
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 00579ECF cvtsi2ss xmm0, esi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 00579ED3 mulss xmm0, [esp+0x34]
    c.esi = R32(0x922EC0u);  // 00579ED9 mov esi, [0x00922EC0]
    c.esp = c.esp + 0x24u;  // 00579EDF add esp, 0x24
    c.ecx = c.ecx + 0x200u;  // 00579EE2 add ecx, 0x200
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00579EEB lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ebp = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00579EEF cvttss2si ebp, xmm0
    if (!EvenParity(ua & ub)) {  // 00579EF3 jp 0x00579EF7
        c.ebp = c.esi;  // 00579EF5 mov ebp, esi
    }
    c.edx = R32(c.esp + 0x1Cu);  // 00579EF7 mov edx, [esp+0x1C]
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 00579EFB cvtsi2ss xmm0, edi
    W32(c.esp + 0x10u, c.edx);  // 00579EFF mov [esp+0x10], edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 00579F03 mulss xmm0, [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00579F0C lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.edi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00579F10 cvttss2si edi, xmm0
    if (!EvenParity(ua & ub)) {  // 00579F14 jp 0x00579F18
        c.edi = c.esi;  // 00579F16 mov edi, esi
    }
    c.eax = R32(c.esp + 0x20u);  // 00579F18 mov eax, [esp+0x20]
    W32(c.esp + 0x10u, c.eax);  // 00579F1C mov [esp+0x10], eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00579F20 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 00579F24 mulss xmm0, [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00579F2D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00579F31 jnp 0x00579F37
        c.esi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00579F33 cvttss2si esi, xmm0
    }
    c.ecx = R32(0x921E54u);  // 00579F37 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA20u);  // 00579F3D mov edx, [ecx+0xA20]
    Push(c, c.edx);  // 00579F43 push edx
    c.eax = c.esp + 0x6Cu;  // 00579F44 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 00579F48 push eax
    CallAt(c, R32(0x922B20u), 0x00579F4F);  // 00579F49 call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 00579F4F mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 00579F52 mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 00579F54 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 00579F57 mov [esp+0x38], edx
    c.edx = R32(0x921E54u);  // 00579F5B mov edx, [0x00921E54]
    W32(c.esp + 0x34u, c.ecx);  // 00579F61 mov [esp+0x34], ecx
    c.ecx = uint32_t(sse_cvtt(F(c.esp + 0x34u)));  // 00579F65 cvttss2si ecx, [esp+0x34]
    W32(c.esp + 0x3Cu, c.eax);  // 00579F6B mov [esp+0x3C], eax
    c.eax = R32(c.edx + 0xA20u);  // 00579F6F mov eax, [edx+0xA20]
    c.ebp = c.ebp + c.ecx;  // 00579F75 add ebp, ecx
    Push(c, c.eax);  // 00579F77 push eax
    c.ecx = c.esp + 0x8Cu;  // 00579F78 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 00579F7F push ecx
    CallAt(c, R32(0x922B20u), 0x00579F86);  // 00579F80 call [0x00922B20]
    c.edx = R32(c.eax);  // 00579F86 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00579F88 mov ecx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.edx);  // 00579F8B mov [esp+0x6C], edx
    c.edx = R32(c.eax + 0x8u);  // 00579F8F mov edx, [eax+0x08]
    W32(c.esp + 0x70u, c.ecx);  // 00579F92 mov [esp+0x70], ecx
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x70u)));  // 00579F96 cvttss2si eax, [esp+0x70]
    c.edi = c.edi + c.eax;  // 00579F9C add edi, eax
    c.eax = R32(0x921E54u);  // 00579F9E mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 00579FA3 mov ecx, [eax+0xA20]
    W32(c.esp + 0x74u, c.edx);  // 00579FA9 mov [esp+0x74], edx
    Push(c, c.ecx);  // 00579FAD push ecx
    c.edx = c.esp + 0x88u;  // 00579FAE lea edx, [esp+0x88]
    Push(c, c.edx);  // 00579FB5 push edx
    CallAt(c, R32(0x922B20u), 0x00579FBC);  // 00579FB6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00579FBC mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00579FBE mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00579FC1 mov eax, [eax+0x08]
    W32(c.esp + 0x70u, c.eax);  // 00579FC4 mov [esp+0x70], eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x70u)));  // 00579FC8 cvttss2si eax, [esp+0x70]
    c.esp = c.esp + 0x18u;  // 00579FCE add esp, 0x18
    c.esi = c.esi + c.eax;  // 00579FD1 add esi, eax
    W32(c.esp + 0x50u, c.ecx);  // 00579FD3 mov [esp+0x50], ecx
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 00579FD7 cvtsi2ss xmm0, esi
    c.xmm[1].f[0] = float(int32_t(c.edi));  // 00579FDB cvtsi2ss xmm1, edi
    c.xmm[2].f[0] = float(int32_t(c.ebp));  // 00579FDF cvtsi2ss xmm2, ebp
    Push(c, 0x83AB88u);  // 00579FE3 push 0x83AB88
    c.ecx = c.esp + 0x2Cu;  // 00579FE8 lea ecx, [esp+0x2C]
    W32(c.esp + 0x58u, c.edx);  // 00579FEC mov [esp+0x58], edx
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 00579FF0 movss [esp+0x48], xmm2
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00579FF6 movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00579FFC movss [esp+0x50], xmm0
    CallAt(c, 0x0011EB50, 0x0057A007);  // 0057A002 call 0x0011EB50
    c.ebp = 0u;  // 0057A007 xor ebp, ebp
    Push(c, c.ebp);  // 0057A009 push ebp
    c.ecx = c.esp + 0x48u;  // 0057A00A lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0057A00E push ecx
    Push(c, c.eax);  // 0057A00F push eax
    W32(c.esp + 0xACu, c.ebp);  // 0057A010 mov [esp+0xAC], ebp
    CallAt(c, R32(0x9222F0u), 0x0057A01D);  // 0057A017 call [0x009222F0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0057A01D or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 0057A020 add esp, 0x0C
    c.ecx = c.esp + 0x28u;  // 0057A023 lea ecx, [esp+0x28]
    c.edi = c.eax;  // 0057A027 mov edi, eax
    W32(c.esp + 0xA0u, c.esi);  // 0057A029 mov [esp+0xA0], esi
    CallAt(c, 0x0011D640, 0x0057A035);  // 0057A030 call 0x0011D640
    c.edx = R32(0x921E54u);  // 0057A035 mov edx, [0x00921E54]
    c.ecx = R32(c.edx + 0xAA8u);  // 0057A03B mov ecx, [edx+0xAA8]
    LoadSS(c, 0, R32(0x83EDC8u));  // 0057A041 movss xmm0, dword ptr [0x0083EDC8]
    c.eax = 0x2u;  // 0057A049 mov eax, 0x02
    c.eax = c.eax - c.ecx;  // 0057A04E sub eax, ecx
    c.eax = c.eax + c.eax * 4;  // 0057A050 lea eax, [eax+eax*4]
    c.eax = c.eax << 1u;  // 0057A053 shl eax, 0x01
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057A055 cvtsi2ss xmm1, eax
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057A059 mulss xmm1, xmm0
    Push(c, c.ecx);  // 0057A05D push ecx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057A05E addss xmm1, xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 0057A062 movss [esp], xmm1
    CallAt(c, 0x0011E4F0, 0x0057A06C);  // 0057A067 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0057A06C add esp, 0x04
    Push(c, 0x805D38u);  // 0057A06F push 0x805D38
    c.ecx = c.esp + 0x18u;  // 0057A074 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0057A07D);  // 0057A078 call 0x0011EB50
    Push(c, c.ebp);  // 0057A07D push ebp
    Push(c, c.ebp);  // 0057A07E push ebp
    Push(c, c.ebp);  // 0057A07F push ebp
    c.ecx = c.esp + 0x20u;  // 0057A080 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0057A084 push ecx
    Push(c, c.edi);  // 0057A085 push edi
    W32(c.esp + 0xB4u, 0x1u);  // 0057A086 mov dword ptr [esp+0xB4], 0x01
    CallAt(c, R32(0x9221DCu), 0x0057A097);  // 0057A091 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0057A097 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0057A09A lea ecx, [esp+0x14]
    W32(c.esp + 0xA0u, c.esi);  // 0057A09E mov [esp+0xA0], esi
    CallAt(c, 0x0011D640, 0x0057A0AA);  // 0057A0A5 call 0x0011D640
    Push(c, 0x4u);  // 0057A0AA push 0x04
    CallAt(c, R32(0x92222Cu), 0x0057A0B2);  // 0057A0AC call [0x0092222C]
    c.esi = c.eax;  // 0057A0B2 mov esi, eax
    c.eax = R32(0x921E54u);  // 0057A0B4 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 0057A0B9 add esp, 0x04
    c.esi = c.esi + 0x2u;  // 0057A0BC add esi, 0x02
    if (c.eax != c.ebp) {  // 0057A0C1 jz 0x0057A0C6
        c.ebp = c.eax + 0x4u;  // 0057A0C3 lea ebp, [eax+0x04]
    }
    c.edx = c.esp + 0x8Cu;  // 0057A0C6 lea edx, [esp+0x8C]
    Push(c, c.edi);  // 0057A0CD push edi
    Push(c, c.edx);  // 0057A0CE push edx
    CallAt(c, R32(0x922B20u), 0x0057A0D5);  // 0057A0CF call [0x00922B20]
    c.ecx = R32(c.eax + 0x4u);  // 0057A0D5 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0x8u);  // 0057A0D8 mov edx, [eax+0x08]
    c.ebx = R32(c.eax);  // 0057A0DB mov ebx, [eax]
    c.ebp = R32(c.ebp);  // 0057A0DD mov ebp, [ebp]
    Push(c, 0x1Cu);  // 0057A0E0 push 0x1C
    W32(c.esp + 0x48u, c.ecx);  // 0057A0E2 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0057A0E6 mov [esp+0x4C], edx
    CallAt(c, R32(0x922928u), 0x0057A0F0);  // 0057A0EA call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0057A0F0 add esp, 0x0C
    if (c.eax != 0) {  // 0057A0F5 jz 0x0057A11F
        c.edx = R32(c.esp + 0x3Cu);  // 0057A0F7 mov edx, [esp+0x3C]
        c.ecx = c.eax + 0x10u;  // 0057A0FB lea ecx, [eax+0x10]
        W32(c.eax, 0x80543Cu);  // 0057A0FE mov dword ptr [eax], 0x80543C
        W32(c.eax + 0x4u, 0x569CE0u);  // 0057A104 mov dword ptr [eax+0x04], 0x569CE0
        W32(c.eax + 0x8u, c.ebp);  // 0057A10B mov [eax+0x08], ebp
        W32(c.ecx, c.ebx);  // 0057A10E mov [ecx], ebx
        W32(c.ecx + 0x4u, c.edx);  // 0057A110 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x40u);  // 0057A113 mov edx, [esp+0x40]
        W32(c.eax + 0xCu, c.esi);  // 0057A117 mov [eax+0x0C], esi
        W32(c.ecx + 0x8u, c.edx);  // 0057A11A mov [ecx+0x08], edx
        goto loc_0057A121;  // 0057A11D jmp 0x0057A121
    }
    c.eax = 0u;  // 0057A11F xor eax, eax
loc_0057A121:
    Push(c, 0x0u);  // 0057A121 push 0x00
    Push(c, c.eax);  // 0057A123 push eax
    Push(c, c.ebp);  // 0057A124 push ebp
    Push(c, 0x0u);  // 0057A125 push 0x00
    Push(c, 0x0u);  // 0057A127 push 0x00
    Push(c, 0x0u);  // 0057A129 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0057A131);  // 0057A12B call [0x0092216C]
    Push(c, 0xCu);  // 0057A131 push 0x0C
    CallAt(c, R32(0x922928u), 0x0057A139);  // 0057A133 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0057A139 add esp, 0x1C
    if (c.eax != 0) {  // 0057A13E jz 0x0057A152
        W32(c.eax, 0x7F5BA0u);  // 0057A140 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x569CC0u);  // 0057A146 mov dword ptr [eax+0x04], 0x569CC0
        W32(c.eax + 0x8u, c.edi);  // 0057A14D mov [eax+0x08], edi
        goto loc_0057A154;  // 0057A150 jmp 0x0057A154
    }
    c.eax = 0u;  // 0057A152 xor eax, eax
loc_0057A154:
    Push(c, 0x0u);  // 0057A154 push 0x00
    Push(c, c.eax);  // 0057A156 push eax
    Push(c, c.edi);  // 0057A157 push edi
    Push(c, 0x0u);  // 0057A158 push 0x00
    Push(c, 0x0u);  // 0057A15A push 0x00
    Push(c, 0x0u);  // 0057A15C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0057A164);  // 0057A15E call [0x0092216C]
    c.eax = R32(c.esp + 0x30u);  // 0057A164 mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 0057A168 add esp, 0x18
    c.eax = c.eax - 1u;  // 0057A16B dec eax
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0057A16C mov [esp+0x18], eax
    if (ua != 0) goto loc_00579E50;  // 0057A170 jnz 0x00579E50
    Push(c, 0x40400000u);  // 0057A176 push 0x40400000
    CallAt(c, R32(0x922230u), 0x0057A181);  // 0057A17B call [0x00922230]
    FstpF(c, c.esp);  // 0057A181 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0057A189);  // 0057A184 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 0057A189 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xC90u)));  // 0057A18E mov cl, byte ptr [eax+0xC90]
    c.esp = c.esp + 0x4u;  // 0057A194 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_00579E40;  // 0057A199 jnz 0x00579E40
    c.ecx = R32(c.esp + 0x98u);  // 0057A19F mov ecx, [esp+0x98]
    c.edi = Pop(c);  // 0057A1A6 pop edi
    c.esi = Pop(c);  // 0057A1A7 pop esi
    c.ebp = Pop(c);  // 0057A1A8 pop ebp
    W32(c.fs_base, c.ecx);  // 0057A1A9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0057A1B0 pop ebx
    c.esp = c.esp + 0x94u;  // 0057A1B1 add esp, 0x94
    return Ret(c);  // 0057A1B7 ret
}

// BroLvl_libeator_EndOn_StartThreadFunctor1 (0057E9D0): calls the script interface's Scr_EndOn, Scr_StartThreadFunctor1, the script interface's Scr_EndOn, the script interface's Scr_RandomFloat, the script interface's Scr_RandomInt, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill
void BroLvl_libeator_EndOn_StartThreadFunctor1(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0xC0u;  // 0057E9D0 sub esp, 0xC0
    Push(c, c.esi);  // 0057E9D6 push esi
    c.esi = R32(c.esp + 0xC8u);  // 0057E9D7 mov esi, [esp+0xC8]
    Push(c, c.edi);  // 0057E9DE push edi
    Push(c, 0x6730AE8u);  // 0057E9DF push 0x6730AE8
    Push(c, c.esi);  // 0057E9E4 push esi
    CallAt(c, R32(0x922188u), 0x0057E9EB);  // 0057E9E5 call [0x00922188]
    c.esp = c.esp + 0x4u;  // 0057E9EB add esp, 0x04
    c.eax = c.esp;  // 0057E9EE mov eax, esp
    Push(c, 0x5739C0u);  // 0057E9F0 push 0x5739C0
    Push(c, 0x0u);  // 0057E9F5 push 0x00
    Push(c, 0x0u);  // 0057E9F7 push 0x00
    Push(c, 0x0u);  // 0057E9F9 push 0x00
    Push(c, 0x0u);  // 0057E9FB push 0x00
    W32(c.eax, c.esi);  // 0057E9FD mov [eax], esi
    CallAt(c, 0x0011A910, 0x0057EA04);  // 0057E9FF call 0x0011A910
    Push(c, 0x25C145F6u);  // 0057EA04 push 0x25C145F6
    Push(c, c.esi);  // 0057EA09 push esi
    CallAt(c, R32(0x922188u), 0x0057EA10);  // 0057EA0A call [0x00922188]
    c.esp = c.esp + 0x20u;  // 0057EA10 add esp, 0x20
loc_0057EA13:
    Push(c, 0x3F800000u);  // 0057EA13 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0057EA1E);  // 0057EA18 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 0057EA1E fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0057EA24 fxch st1
    c.esp = c.esp + 0x4u;  // 0057EA26 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0057EA29 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0057EA2B fstp st0
    if (da >= db) {  // 0057EA2D jb 0x0057EBC0
        Push(c, 0x3u);  // 0057EA33 push 0x03
        CallAt(c, R32(0x92222Cu), 0x0057EA3B);  // 0057EA35 call [0x0092222C]
        c.esp = c.esp + 0x4u;  // 0057EA3B add esp, 0x04
        c.eax = c.eax + 1u;  // 0057EA3E inc eax
        c.eax = c.eax - 1u;  // 0057EA3F dec eax
        if (c.eax != 0) {  // 0057EA40 jz 0x0057EB45
            c.eax = c.eax - 1u;  // 0057EA46 dec eax
            if (c.eax != 0) {  // 0057EA47 jz 0x0057EAC7
                c.eax = c.eax - 1u;  // 0057EA49 dec eax
                if (c.eax != 0) goto loc_0057EA13;  // 0057EA4A jnz 0x0057EA13
                c.edi = R32(0x8C917Cu);  // 0057EA4C mov edi, [0x008C917C]
                c.eax = c.esp + 0x68u;  // 0057EA52 lea eax, [esp+0x68]
                Push(c, c.esi);  // 0057EA56 push esi
                Push(c, c.eax);  // 0057EA57 push eax
                CallAt(c, R32(0x922BA0u), 0x0057EA5E);  // 0057EA58 call [0x00922BA0]
                c.ecx = R32(c.eax);  // 0057EA5E mov ecx, [eax]
                W32(c.esp + 0x64u, c.ecx);  // 0057EA60 mov [esp+0x64], ecx
                c.edx = R32(c.eax + 0x4u);  // 0057EA64 mov edx, [eax+0x04]
                W32(c.esp + 0x68u, c.edx);  // 0057EA67 mov [esp+0x68], edx
                c.eax = R32(c.eax + 0x8u);  // 0057EA6B mov eax, [eax+0x08]
                c.ecx = c.esp + 0x88u;  // 0057EA6E lea ecx, [esp+0x88]
                Push(c, c.esi);  // 0057EA75 push esi
                Push(c, c.ecx);  // 0057EA76 push ecx
                W32(c.esp + 0x74u, c.eax);  // 0057EA77 mov [esp+0x74], eax
                CallAt(c, R32(0x922B20u), 0x0057EA81);  // 0057EA7B call [0x00922B20]
                c.edx = R32(c.eax);  // 0057EA81 mov edx, [eax]
                W32(c.esp + 0x30u, c.edx);  // 0057EA83 mov [esp+0x30], edx
                c.ecx = R32(c.eax + 0x4u);  // 0057EA87 mov ecx, [eax+0x04]
                W32(c.esp + 0x34u, c.ecx);  // 0057EA8A mov [esp+0x34], ecx
                c.edx = R32(c.eax + 0x8u);  // 0057EA8E mov edx, [eax+0x08]
                Push(c, c.edi);  // 0057EA91 push edi
                c.eax = c.esp + 0x70u;  // 0057EA92 lea eax, [esp+0x70]
                Push(c, c.eax);  // 0057EA96 push eax
                c.ecx = c.esp + 0x38u;  // 0057EA97 lea ecx, [esp+0x38]
                Push(c, c.ecx);  // 0057EA9B push ecx
                Push(c, 0xE8AB817Eu);  // 0057EA9C push 0xE8AB817E
                Push(c, c.esi);  // 0057EAA1 push esi
                W32(c.esp + 0x4Cu, c.edx);  // 0057EAA2 mov [esp+0x4C], edx
                CallAt(c, R32(0x9224C0u), 0x0057EAAC);  // 0057EAA6 call [0x009224C0]
                c.esp = c.esp + 0x24u;  // 0057EAAC add esp, 0x24
                c.eax = 0xE8AB817Eu;  // 0057EAAF mov eax, 0xE8AB817E
                Push(c, c.eax);  // 0057EAB4 push eax
                Push(c, c.ecx);  // 0057EAB5 push ecx
                c.eax = c.esp;  // 0057EAB6 mov eax, esp
                W32(c.eax, c.esi);  // 0057EAB8 mov [eax], esi
                CallAt(c, 0x0011E570, 0x0057EABF);  // 0057EABA call 0x0011E570
                c.esp = c.esp + 0x8u;  // 0057EABF add esp, 0x08
                goto loc_0057EA13;  // 0057EAC2 jmp 0x0057EA13
            }
            c.edi = R32(0x8C9170u);  // 0057EAC7 mov edi, [0x008C9170]
            c.edx = c.esp + 0xB0u;  // 0057EACD lea edx, [esp+0xB0]
            Push(c, c.esi);  // 0057EAD4 push esi
            Push(c, c.edx);  // 0057EAD5 push edx
            CallAt(c, R32(0x922BA0u), 0x0057EADC);  // 0057EAD6 call [0x00922BA0]
            c.ecx = R32(c.eax);  // 0057EADC mov ecx, [eax]
            W32(c.esp + 0x58u, c.ecx);  // 0057EADE mov [esp+0x58], ecx
            c.edx = R32(c.eax + 0x4u);  // 0057EAE2 mov edx, [eax+0x04]
            W32(c.esp + 0x5Cu, c.edx);  // 0057EAE5 mov [esp+0x5C], edx
            c.eax = R32(c.eax + 0x8u);  // 0057EAE9 mov eax, [eax+0x08]
            c.ecx = c.esp + 0xA0u;  // 0057EAEC lea ecx, [esp+0xA0]
            Push(c, c.esi);  // 0057EAF3 push esi
            Push(c, c.ecx);  // 0057EAF4 push ecx
            W32(c.esp + 0x68u, c.eax);  // 0057EAF5 mov [esp+0x68], eax
            CallAt(c, R32(0x922B20u), 0x0057EAFF);  // 0057EAF9 call [0x00922B20]
            c.edx = R32(c.eax);  // 0057EAFF mov edx, [eax]
            W32(c.esp + 0x48u, c.edx);  // 0057EB01 mov [esp+0x48], edx
            c.ecx = R32(c.eax + 0x4u);  // 0057EB05 mov ecx, [eax+0x04]
            W32(c.esp + 0x4Cu, c.ecx);  // 0057EB08 mov [esp+0x4C], ecx
            c.edx = R32(c.eax + 0x8u);  // 0057EB0C mov edx, [eax+0x08]
            Push(c, c.edi);  // 0057EB0F push edi
            c.eax = c.esp + 0x64u;  // 0057EB10 lea eax, [esp+0x64]
            Push(c, c.eax);  // 0057EB14 push eax
            c.ecx = c.esp + 0x50u;  // 0057EB15 lea ecx, [esp+0x50]
            Push(c, c.ecx);  // 0057EB19 push ecx
            Push(c, 0xE8AB817Fu);  // 0057EB1A push 0xE8AB817F
            Push(c, c.esi);  // 0057EB1F push esi
            W32(c.esp + 0x64u, c.edx);  // 0057EB20 mov [esp+0x64], edx
            CallAt(c, R32(0x9224C0u), 0x0057EB2A);  // 0057EB24 call [0x009224C0]
            c.esp = c.esp + 0x24u;  // 0057EB2A add esp, 0x24
            c.eax = 0xE8AB817Fu;  // 0057EB2D mov eax, 0xE8AB817F
            Push(c, c.eax);  // 0057EB32 push eax
            Push(c, c.ecx);  // 0057EB33 push ecx
            c.eax = c.esp;  // 0057EB34 mov eax, esp
            W32(c.eax, c.esi);  // 0057EB36 mov [eax], esi
            CallAt(c, 0x0011E570, 0x0057EB3D);  // 0057EB38 call 0x0011E570
            c.esp = c.esp + 0x8u;  // 0057EB3D add esp, 0x08
            goto loc_0057EA13;  // 0057EB40 jmp 0x0057EA13
        }
        c.edi = R32(0x8C9164u);  // 0057EB45 mov edi, [0x008C9164]
        c.edx = c.esp + 0x74u;  // 0057EB4B lea edx, [esp+0x74]
        Push(c, c.esi);  // 0057EB4F push esi
        Push(c, c.edx);  // 0057EB50 push edx
        CallAt(c, R32(0x922BA0u), 0x0057EB57);  // 0057EB51 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 0057EB57 mov ecx, [eax]
        W32(c.esp + 0x1Cu, c.ecx);  // 0057EB59 mov [esp+0x1C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0057EB5D mov edx, [eax+0x04]
        W32(c.esp + 0x20u, c.edx);  // 0057EB60 mov [esp+0x20], edx
        c.eax = R32(c.eax + 0x8u);  // 0057EB64 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x94u;  // 0057EB67 lea ecx, [esp+0x94]
        Push(c, c.esi);  // 0057EB6E push esi
        Push(c, c.ecx);  // 0057EB6F push ecx
        W32(c.esp + 0x2Cu, c.eax);  // 0057EB70 mov [esp+0x2C], eax
        CallAt(c, R32(0x922B20u), 0x0057EB7A);  // 0057EB74 call [0x00922B20]
        c.edx = R32(c.eax);  // 0057EB7A mov edx, [eax]
        W32(c.esp + 0x3Cu, c.edx);  // 0057EB7C mov [esp+0x3C], edx
        c.ecx = R32(c.eax + 0x4u);  // 0057EB80 mov ecx, [eax+0x04]
        W32(c.esp + 0x40u, c.ecx);  // 0057EB83 mov [esp+0x40], ecx
        c.edx = R32(c.eax + 0x8u);  // 0057EB87 mov edx, [eax+0x08]
        Push(c, c.edi);  // 0057EB8A push edi
        c.eax = c.esp + 0x28u;  // 0057EB8B lea eax, [esp+0x28]
        Push(c, c.eax);  // 0057EB8F push eax
        c.ecx = c.esp + 0x44u;  // 0057EB90 lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 0057EB94 push ecx
        Push(c, 0xE8AB817Cu);  // 0057EB95 push 0xE8AB817C
        Push(c, c.esi);  // 0057EB9A push esi
        W32(c.esp + 0x58u, c.edx);  // 0057EB9B mov [esp+0x58], edx
        CallAt(c, R32(0x9224C0u), 0x0057EBA5);  // 0057EB9F call [0x009224C0]
        c.esp = c.esp + 0x24u;  // 0057EBA5 add esp, 0x24
        c.eax = 0xE8AB817Cu;  // 0057EBA8 mov eax, 0xE8AB817C
        Push(c, c.eax);  // 0057EBAD push eax
        Push(c, c.ecx);  // 0057EBAE push ecx
        c.eax = c.esp;  // 0057EBAF mov eax, esp
        W32(c.eax, c.esi);  // 0057EBB1 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0057EBB8);  // 0057EBB3 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0057EBB8 add esp, 0x08
        goto loc_0057EA13;  // 0057EBBB jmp 0x0057EA13
    }
    c.edi = R32(0x8C914Cu);  // 0057EBC0 mov edi, [0x008C914C]
    c.edx = c.esp + 0xA4u;  // 0057EBC6 lea edx, [esp+0xA4]
    Push(c, c.esi);  // 0057EBCD push esi
    Push(c, c.edx);  // 0057EBCE push edx
    CallAt(c, R32(0x922BA0u), 0x0057EBD5);  // 0057EBCF call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0057EBD5 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 0057EBD7 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0057EBDB mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 0057EBDE mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0057EBE2 mov eax, [eax+0x08]
    c.ecx = c.esp + 0xC4u;  // 0057EBE5 lea ecx, [esp+0xC4]
    Push(c, c.esi);  // 0057EBEC push esi
    Push(c, c.ecx);  // 0057EBED push ecx
    W32(c.esp + 0x5Cu, c.eax);  // 0057EBEE mov [esp+0x5C], eax
    CallAt(c, R32(0x922B20u), 0x0057EBF8);  // 0057EBF2 call [0x00922B20]
    c.edx = R32(c.eax);  // 0057EBF8 mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 0057EBFA mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 0057EBFE mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 0057EC01 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0057EC05 mov edx, [eax+0x08]
    Push(c, c.edi);  // 0057EC08 push edi
    c.eax = c.esp + 0x58u;  // 0057EC09 lea eax, [esp+0x58]
    Push(c, c.eax);  // 0057EC0D push eax
    c.ecx = c.esp + 0x20u;  // 0057EC0E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0057EC12 push ecx
    Push(c, 0x6A3BCC1u);  // 0057EC13 push 0x6A3BCC1
    Push(c, c.esi);  // 0057EC18 push esi
    W32(c.esp + 0x34u, c.edx);  // 0057EC19 mov [esp+0x34], edx
    CallAt(c, R32(0x9224C0u), 0x0057EC23);  // 0057EC1D call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0057EC23 add esp, 0x24
    c.eax = 0x6A3BCC1u;  // 0057EC26 mov eax, 0x6A3BCC1
    Push(c, c.eax);  // 0057EC2B push eax
    Push(c, c.ecx);  // 0057EC2C push ecx
    c.eax = c.esp;  // 0057EC2D mov eax, esp
    W32(c.eax, c.esi);  // 0057EC2F mov [eax], esi
    CallAt(c, 0x0011E570, 0x0057EC36);  // 0057EC31 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0057EC36 add esp, 0x08
    goto loc_0057EA13;  // 0057EC39 jmp 0x0057EA13
}

// BroLvl_libeator_EndOn_Wait_Metal_Break (0057F5C0): calls the script interface's Scr_EndOn (2 times), Scr_Wait, the script interface's Scr_RandomInt, DynArray_Resize ("Metal_Break"), the script interface's GScr_PlaySound, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize4_PROLOGUE, DynArray_Resize, the script interface's GScr_DoDamage, the script interface's Client_GetButton1, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_libeator_EndOn_Wait_Metal_Break(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0057F5C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0057F5C6 push 0xFFFFFFFF
    Push(c, 0x34CA9Au);  // 0057F5C8 push 0x34CA9A
    Push(c, c.eax);  // 0057F5CD push eax
    c.eax = R32(0x921E54u);  // 0057F5CE mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 0057F5D3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0057F5DA sub esp, 0x24
    Push(c, c.ebx);  // 0057F5DD push ebx
    Push(c, c.ebp);  // 0057F5DE push ebp
    c.ebp = 0u;  // 0057F5DF xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 0057F5E3 push esi
    Push(c, c.edi);  // 0057F5E4 push edi
    if (ua != ub) {  // 0057F5E5 jz 0x0057F5EC
        c.eax = c.eax + 0x4u;  // 0057F5E7 add eax, 0x04
        goto loc_0057F5EE;  // 0057F5EA jmp 0x0057F5EE
    }
    c.eax = 0u;  // 0057F5EC xor eax, eax
loc_0057F5EE:
    c.eax = R32(c.eax);  // 0057F5EE mov eax, [eax]
    Push(c, 0x7D1E69EDu);  // 0057F5F0 push 0x7D1E69ED
    Push(c, c.eax);  // 0057F5F5 push eax
    CallAt(c, R32(0x922188u), 0x0057F5FC);  // 0057F5F6 call [0x00922188]
    c.eax = R32(0x921E54u);  // 0057F5FC mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0057F601 add esp, 0x08
    if (c.eax != c.ebp) {  // 0057F606 jz 0x0057F60D
        c.eax = c.eax + 0x4u;  // 0057F608 add eax, 0x04
        goto loc_0057F60F;  // 0057F60B jmp 0x0057F60F
    }
    c.eax = 0u;  // 0057F60D xor eax, eax
loc_0057F60F:
    c.eax = R32(c.eax);  // 0057F60F mov eax, [eax]
    Push(c, 0x4A16EA34u);  // 0057F611 push 0x4A16EA34
    Push(c, c.eax);  // 0057F616 push eax
    CallAt(c, R32(0x922188u), 0x0057F61D);  // 0057F617 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0057F61D add esp, 0x08
    c.esi = 0u;  // 0057F620 xor esi, esi
loc_0057F622:
    Push(c, 0x3D4CCCCDu);  // 0057F622 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0057F62C);  // 0057F627 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0057F62C add esp, 0x04
    c.esi = c.esi + 1u;  // 0057F62F inc esi
    c.eax = 0u;  // 0057F630 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(0x4B0u)) ? 1u : 0u);  // 0057F638 setnle al
    if (c.eax == c.ebp) goto loc_0057F7C1;  // 0057F63D jz 0x0057F7C1
    c.eax = R32(0x921E54u);  // 0057F643 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xADCu);  // 0057F648 mov eax, [eax+0xADC]
    c.eax = c.eax + 1u;  // 0057F64E inc eax
    c.ecx = 0u;  // 0057F64F xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0057F653 setnle cl
    W32(c.esp + 0x14u, c.ebp);  // 0057F656 mov [esp+0x14], ebp
    c.eax = c.ecx;  // 0057F65A mov eax, ecx
    if (c.eax == c.ebp) goto loc_0057F7C1;  // 0057F65E jz 0x0057F7C1
    W32(c.esp + 0x18u, c.ebp);  // 0057F664 mov [esp+0x18], ebp
loc_0057F668:
    Push(c, 0xAu);  // 0057F668 push 0x0A
    CallAt(c, R32(0x92222Cu), 0x0057F670);  // 0057F66A call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0057F670 add esp, 0x04
    Push(c, 0x805F8Cu);  // 0057F673 push 0x805F8C
    c.ecx = c.esp + 0x14u;  // 0057F678 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0057F67C mov esi, eax
    CallAt(c, 0x0011EB50, 0x0057F683);  // 0057F67E call 0x0011EB50
    c.ebx = R32(0x921E54u);  // 0057F683 mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xDBCu);  // 0057F689 mov eax, [ebx+0xDBC]
    c.ebx = c.ebx + 0xDB4u;  // 0057F68F add ebx, 0xDB4
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x3Cu, c.ebp);  // 0057F697 mov [esp+0x3C], ebp
    if (ua >= ub) {  // 0057F69B jb 0x0057F6AC
        c.edx = c.esi + 0x4u;  // 0057F69D lea edx, [esi+0x04]
        Push(c, c.edx);  // 0057F6A0 push edx
        c.eax = c.esi + 0x1u;  // 0057F6A1 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0057F6A4 push eax
        c.ecx = c.ebx;  // 0057F6A5 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0057F6AC);  // 0057F6A7 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0057F6AC mov eax, [ebx]
    Push(c, c.ebp);  // 0057F6AE push ebp
    Push(c, c.ebp);  // 0057F6AF push ebp
    c.edi = c.esi * 4;  // 0057F6B0 lea edi, [esi*4]
    c.eax = c.eax + c.edi;  // 0057F6B7 add eax, edi
    c.eax = R32(c.eax);  // 0057F6B9 mov eax, [eax]
    Push(c, c.ebp);  // 0057F6BB push ebp
    c.ecx = c.esp + 0x1Cu;  // 0057F6BC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0057F6C0 push ecx
    Push(c, c.eax);  // 0057F6C1 push eax
    CallAt(c, R32(0x9221DCu), 0x0057F6C8);  // 0057F6C2 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0057F6C8 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0057F6CB lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0057F6CF mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0057F6DC);  // 0057F6D7 call 0x0011D640
    c.ebx = R32(0x921E54u);  // 0057F6DC mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xDBCu);  // 0057F6E2 mov eax, [ebx+0xDBC]
    c.ebx = c.ebx + 0xDB4u;  // 0057F6E8 add ebx, 0xDB4
    if (c.esi >= c.eax) {  // 0057F6F0 jb 0x0057F701
        c.edx = c.esi + 0x4u;  // 0057F6F2 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0057F6F5 push edx
        c.eax = c.esi + 0x1u;  // 0057F6F6 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0057F6F9 push eax
        c.ecx = c.ebx;  // 0057F6FA mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0057F701);  // 0057F6FC call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0057F701 mov eax, [ebx]
    c.ecx = R32(c.eax + c.edi * 1);  // 0057F703 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0057F706 add eax, edi
    Push(c, c.ecx);  // 0057F708 push ecx
    c.edx = c.esp + 0x2Cu;  // 0057F709 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0057F70D push edx
    CallAt(c, R32(0x922B20u), 0x0057F714);  // 0057F70E call [0x00922B20]
    c.ecx = R32(c.eax);  // 0057F714 mov ecx, [eax]
    c.ebx = R32(0x921E54u);  // 0057F716 mov ebx, [0x00921E54]
    W32(c.esp + 0x24u, c.ecx);  // 0057F71C mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0057F720 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0057F723 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0057F727 mov eax, [eax+0x08]
    c.ebx = c.ebx + 0xBC0u;  // 0057F72A add ebx, 0xBC0
    W32(c.esp + 0x2Cu, c.eax);  // 0057F730 mov [esp+0x2C], eax
    c.eax = R32(c.ebx + 0x8u);  // 0057F734 mov eax, [ebx+0x08]
    c.esp = c.esp + 0x8u;  // 0057F737 add esp, 0x08
    if (c.esi >= c.eax) {  // 0057F73C jb 0x0057F74D
        c.ecx = c.esi + 0x4u;  // 0057F73E lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0057F741 push ecx
        c.edx = c.esi + 0x1u;  // 0057F742 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0057F745 push edx
        c.ecx = c.ebx;  // 0057F746 mov ecx, ebx
        CallAt(c, 0x0045CAD0, 0x0057F74D);  // 0057F748 call 0x0045CAD0
    }
    c.ebp = R32(0x921E54u);  // 0057F74D mov ebp, [0x00921E54]
    c.ebx = R32(c.ebx);  // 0057F753 mov ebx, [ebx]
    c.eax = R32(c.ebp + 0xDBCu);  // 0057F755 mov eax, [ebp+0xDBC]
    c.ebp = c.ebp + 0xDB4u;  // 0057F75B add ebp, 0xDB4
    c.ebx = c.ebx + c.edi;  // 0057F761 add ebx, edi
    if (c.esi >= c.eax) {  // 0057F765 jb 0x0057F774
        c.eax = c.esi + 0x4u;  // 0057F767 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0057F76A push eax
        c.esi = c.esi + 1u;  // 0057F76B inc esi
        Push(c, c.esi);  // 0057F76C push esi
        c.ecx = c.ebp;  // 0057F76D mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0057F774);  // 0057F76F call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0057F774 mov eax, [ebp]
    c.xmm[0].f[0] = float(int32_t(R32(c.ebx)));  // 0057F777 cvtsi2ss xmm0, [ebx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECA4u));  // 0057F77B mulss xmm0, [0x0083ECA4]
    c.edx = R32(c.eax + c.edi * 1);  // 0057F783 mov edx, [eax+edi*1]
    c.ecx = c.esp + 0x1Cu;  // 0057F786 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0057F78A push ecx
    c.eax = c.eax + c.edi;  // 0057F78B add eax, edi
    Push(c, c.ecx);  // 0057F78D push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0057F78E movss [esp], xmm0
    Push(c, c.edx);  // 0057F793 push edx
    CallAt(c, R32(0x922558u), 0x0057F79A);  // 0057F794 call [0x00922558]
    c.eax = R32(c.esp + 0x20u);  // 0057F79A mov eax, [esp+0x20]
    c.ecx = R32(0x921E54u);  // 0057F79E mov ecx, [0x00921E54]
    c.ecx = R32(c.ecx + 0xADCu);  // 0057F7A4 mov ecx, [ecx+0xADC]
    c.esp = c.esp + 0xCu;  // 0057F7AA add esp, 0x0C
    c.eax = c.eax + 1u;  // 0057F7AD inc eax
    c.ecx = c.ecx + 1u;  // 0057F7AE inc ecx
    c.ebp = 0u;  // 0057F7AF xor ebp, ebp
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);  // 0057F7B3 mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0057F668;  // 0057F7B7 jl 0x0057F668
    c.esi = R32(c.esp + 0x18u);  // 0057F7BD mov esi, [esp+0x18]
loc_0057F7C1:
    c.edx = R32(0x921E68u);  // 0057F7C1 mov edx, [0x00921E68]
    Push(c, c.edx);  // 0057F7C7 push edx
    CallAt(c, R32(0x922808u), 0x0057F7CE);  // 0057F7C8 call [0x00922808]
    c.esp = c.esp + 0x4u;  // 0057F7CE add esp, 0x04
    if (c.eax == 0) goto loc_0057F622;  // 0057F7D3 jz 0x0057F622
    c.eax = R32(0x921E54u);  // 0057F7D9 mov eax, [0x00921E54]
    c.edi = R32(c.eax + 0xADCu);  // 0057F7DE mov edi, [eax+0xADC]
    c.edi = c.edi + 1u;  // 0057F7E4 inc edi
    Push(c, 0x3F800000u);  // 0057F7E5 push 0x3F800000
    W32(c.eax + 0xADCu, c.edi);  // 0057F7EA mov [eax+0xADC], edi
    CallAt(c, 0x0011E4F0, 0x0057F7F5);  // 0057F7F0 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 0057F7F5 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 0057F7FA add esp, 0x04
    if (c.eax != c.ebp) {  // 0057F7FF jz 0x0057F806
        c.eax = c.eax + 0x4u;  // 0057F801 add eax, 0x04
        goto loc_0057F808;  // 0057F804 jmp 0x0057F808
    }
    c.eax = 0u;  // 0057F806 xor eax, eax
loc_0057F808:
    c.esi = R32(c.eax);  // 0057F808 mov esi, [eax]
    Push(c, 0xCu);  // 0057F80A push 0x0C
    CallAt(c, R32(0x922928u), 0x0057F812);  // 0057F80C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0057F812 add esp, 0x04
    if (c.eax != c.ebp) {  // 0057F817 jz 0x0057F82B
        W32(c.eax, 0x7F5BA0u);  // 0057F819 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57F5C0u);  // 0057F81F mov dword ptr [eax+0x04], 0x57F5C0
        W32(c.eax + 0x8u, c.esi);  // 0057F826 mov [eax+0x08], esi
        goto loc_0057F82D;  // 0057F829 jmp 0x0057F82D
    }
    c.eax = 0u;  // 0057F82B xor eax, eax
loc_0057F82D:
    Push(c, c.ebp);  // 0057F82D push ebp
    Push(c, c.eax);  // 0057F82E push eax
    Push(c, c.esi);  // 0057F82F push esi
    Push(c, c.ebp);  // 0057F830 push ebp
    Push(c, c.ebp);  // 0057F831 push ebp
    Push(c, c.ebp);  // 0057F832 push ebp
    CallAt(c, R32(0x92216Cu), 0x0057F839);  // 0057F833 call [0x0092216C]
    c.ecx = R32(c.esp + 0x4Cu);  // 0057F839 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 0057F83D add esp, 0x18
    c.edi = Pop(c);  // 0057F840 pop edi
    c.esi = Pop(c);  // 0057F841 pop esi
    c.ebp = Pop(c);  // 0057F842 pop ebp
    W32(c.fs_base, c.ecx);  // 0057F843 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0057F84A pop ebx
    c.esp = c.esp + 0x30u;  // 0057F84B add esp, 0x30
    return Ret(c);  // 0057F84E ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0056BFE0) { decomp::BroLvl_libeator_EndOn_SetAngles(ctx); }
DECOMP_FUNC(0056EC50) { decomp::BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find(ctx); }
DECOMP_FUNC(0056FD40) { decomp::BroLvl_liberator_BombWaterImpact(ctx); }
DECOMP_FUNC(00579E4A) { decomp::BroLvl_libeator_RandomFloatRange_RandomInt_script_origin(ctx); }
DECOMP_FUNC(0057E9D0) { decomp::BroLvl_libeator_EndOn_StartThreadFunctor1(ctx); }
DECOMP_FUNC(0057F5C0) { decomp::BroLvl_libeator_EndOn_Wait_Metal_Break(ctx); }
