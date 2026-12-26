// script / MONS1 mission section, agent 1 round 78: mons1 level script functions (one per code shape; the functions of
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

// BroLvl_mons1_StukaBombDrop_WaitNotify_6D3100 (006D3100): the texts script_model, stuka_bomb, bomb drop1, movedone, artillery_dirt; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_Wait; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x922548, 0x92250C, 0x922794, 0x9221DC, 0x922444, 0x922540; an SEH frame
void BroLvl_mons1_StukaBombDrop_WaitNotify_6D3100(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D3100 push 0xFFFFFFFF
    Push(c, 0x35F800u);  // 006D3102 push 0x35F800
    c.eax = R32(c.fs_base);  // 006D3107 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D310D push eax
    W32(c.fs_base, c.esp);  // 006D310E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 006D3115 sub esp, 0x34
    Push(c, c.esi);  // 006D3118 push esi
    Push(c, c.edi);  // 006D3119 push edi
    Push(c, 0x83AB98u);  // 006D311A push 0x83AB98
    c.ecx = c.esp + 0xCu;  // 006D311F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006D3128);  // 006D3123 call 0x0011EB50
    c.edi = R32(c.esp + 0x4Cu);  // 006D3128 mov edi, [esp+0x4C]
    c.eax = c.esp + 0x24u;  // 006D312C lea eax, [esp+0x24]
    Push(c, c.edi);  // 006D3130 push edi
    Push(c, c.eax);  // 006D3131 push eax
    W32(c.esp + 0x4Cu, 0x0u);  // 006D3132 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x922B20u), 0x006D3140);  // 006D313A call [0x00922B20]
    c.ecx = R32(c.eax);  // 006D3140 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 006D3142 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 006D3146 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 006D3149 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 006D314D mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006D3150 push 0x00
    c.ecx = c.esp + 0x18u;  // 006D3152 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006D3156 push ecx
    c.edx = c.esp + 0x18u;  // 006D3157 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006D315B push edx
    W32(c.esp + 0x28u, c.eax);  // 006D315C mov [esp+0x28], eax
    CallAt(c, R32(0x9222F0u), 0x006D3166);  // 006D3160 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006D3166 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006D3169 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 006D316D mov esi, eax
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 006D316F mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D317C);  // 006D3177 call 0x0011D640
    Push(c, c.edi);  // 006D317C push edi
    Push(c, c.esi);  // 006D317D push esi
    CallAt(c, R32(0x9224FCu), 0x006D3184);  // 006D317E call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 006D3184 add esp, 0x08
    Push(c, 0x7F766Cu);  // 006D3187 push 0x7F766C
    c.ecx = c.esp + 0xCu;  // 006D318C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006D3195);  // 006D3190 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006D3195 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9F0u);  // 006D319A mov eax, [eax+0x9F0]
    Push(c, c.eax);  // 006D31A0 push eax
    c.ecx = c.esp + 0xCu;  // 006D31A1 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006D31A5 push ecx
    Push(c, c.esi);  // 006D31A6 push esi
    W32(c.esp + 0x50u, 0x1u);  // 006D31A7 mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x922548u), 0x006D31B5);  // 006D31AF call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006D31B5 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 006D31B8 lea ecx, [esp+0x08]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 006D31BC mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D31C9);  // 006D31C4 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006D31C9 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006D31D0 jz 0x006D31D7
        c.ecx = c.eax + 0x4u;  // 006D31D2 lea ecx, [eax+0x04]
        goto loc_006D31D9;  // 006D31D5 jmp 0x006D31D9
    }
    c.ecx = 0u;  // 006D31D7 xor ecx, ecx
loc_006D31D9:
    c.edx = R32(c.ecx);  // 006D31D9 mov edx, [ecx]
    Push(c, 0x819A98u);  // 006D31DB push 0x819A98
    Push(c, c.ecx);  // 006D31E0 push ecx
    c.eax = c.esp;  // 006D31E1 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006D31E3 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 006D31E7 mov [eax], edx
    CallAt(c, 0x0011E750, 0x006D31EE);  // 006D31E9 call 0x0011E750
    Push(c, c.esi);  // 006D31EE push esi
    CallAt(c, R32(0x92250Cu), 0x006D31F5);  // 006D31EF call [0x0092250C]
    c.edi = R32(c.esp + 0x5Cu);  // 006D31F5 mov edi, [esp+0x5C]
    c.eax = c.esp + 0x30u;  // 006D31F9 lea eax, [esp+0x30]
    Push(c, c.edi);  // 006D31FD push edi
    Push(c, c.eax);  // 006D31FE push eax
    CallAt(c, R32(0x922B20u), 0x006D3205);  // 006D31FF call [0x00922B20]
    c.ecx = R32(c.eax);  // 006D3205 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 006D3207 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 006D320B mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x68u);  // 006D320E mov ecx, [esp+0x68]
    Push(c, 0x0u);  // 006D3212 push 0x00
    Push(c, 0x0u);  // 006D3214 push 0x00
    W32(c.esp + 0x2Cu, c.edx);  // 006D3216 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 006D321A mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006D321D push ecx
    c.edx = c.esp + 0x2Cu;  // 006D321E lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006D3222 push edx
    Push(c, c.esi);  // 006D3223 push esi
    W32(c.esp + 0x3Cu, c.eax);  // 006D3224 mov [esp+0x3C], eax
    CallAt(c, R32(0x922794u), 0x006D322E);  // 006D3228 call [0x00922794]
    c.esp = c.esp + 0x28u;  // 006D322E add esp, 0x28
    Push(c, 0x83AC7Cu);  // 006D3231 push 0x83AC7C
    Push(c, c.ecx);  // 006D3236 push ecx
    c.eax = c.esp;  // 006D3237 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 006D3239 mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 006D323D mov [eax], esi
    CallAt(c, 0x0011E750, 0x006D3244);  // 006D323F call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006D3244 add esp, 0x08
    Push(c, 0x7F7C7Cu);  // 006D3247 push 0x7F7C7C
    c.ecx = c.esp + 0x58u;  // 006D324C lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x006D3255);  // 006D3250 call 0x0011EB50
    Push(c, 0x0u);  // 006D3255 push 0x00
    Push(c, 0x0u);  // 006D3257 push 0x00
    Push(c, 0x0u);  // 006D3259 push 0x00
    c.eax = c.esp + 0x60u;  // 006D325B lea eax, [esp+0x60]
    Push(c, c.eax);  // 006D325F push eax
    Push(c, c.edi);  // 006D3260 push edi
    W32(c.esp + 0x58u, 0x2u);  // 006D3261 mov dword ptr [esp+0x58], 0x02
    CallAt(c, R32(0x9221DCu), 0x006D326F);  // 006D3269 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006D326F add esp, 0x14
    c.ecx = c.esp + 0x54u;  // 006D3272 lea ecx, [esp+0x54]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 006D3276 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D3283);  // 006D327E call 0x0011D640
    c.ecx = R32(0x921FFCu);  // 006D3283 mov ecx, [0x00921FFC]
    Push(c, c.ecx);  // 006D3289 push ecx
    c.edx = c.esp + 0x34u;  // 006D328A lea edx, [esp+0x34]
    Push(c, c.edx);  // 006D328E push edx
    CallAt(c, R32(0x922B20u), 0x006D3295);  // 006D328F call [0x00922B20]
    c.ecx = R32(c.eax);  // 006D3295 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 006D3297 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 006D329B mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 006D329E push 0x44834000
    c.ecx = c.esp + 0x24u;  // 006D32A3 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006D32A7 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 006D32A8 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 006D32AC mov eax, [eax+0x08]
    Push(c, 0x3F99999Au);  // 006D32AF push 0x3F99999A
    Push(c, 0x3E99999Au);  // 006D32B4 push 0x3E99999A
    W32(c.esp + 0x38u, c.eax);  // 006D32B9 mov [esp+0x38], eax
    CallAt(c, R32(0x922444u), 0x006D32C3);  // 006D32BD call [0x00922444]
    Push(c, c.esi);  // 006D32C3 push esi
    CallAt(c, R32(0x922540u), 0x006D32CA);  // 006D32C4 call [0x00922540]
    Push(c, 0x41C80000u);  // 006D32CA push 0x41C80000
    CallAt(c, 0x0011E4F0, 0x006D32D4);  // 006D32CF call 0x0011E4F0
    Push(c, c.edi);  // 006D32D4 push edi
    CallAt(c, R32(0x922540u), 0x006D32DB);  // 006D32D5 call [0x00922540]
    c.ecx = R32(c.esp + 0x60u);  // 006D32DB mov ecx, [esp+0x60]
    c.esp = c.esp + 0x24u;  // 006D32DF add esp, 0x24
    c.edi = Pop(c);  // 006D32E2 pop edi
    W32(c.fs_base, c.ecx);  // 006D32E3 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D32EA pop esi
    c.esp = c.esp + 0x40u;  // 006D32EB add esp, 0x40
    return Ret(c);  // 006D32EE ret
}

// BroLvl_mons1_Wait_6D63A0 (006D63A0): calls Scr_Wait; the script interface's 0x922B20, 0x922280, 0x92222C, 0x922230, 0x9227AC, 0x9227A4, 0x922540
void BroLvl_mons1_Wait_6D63A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x4Cu;  // 006D63A0 sub esp, 0x4C
    c.eax = R32(c.esp + 0x54u);  // 006D63A3 mov eax, [esp+0x54]
    LoadSS(c, 0, R32(0x922EB8u));  // 006D63A7 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 006D63AF push eax
    c.ecx = c.esp + 0x38u;  // 006D63B0 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006D63B4 push ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006D63B5 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006D63BB movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006D63C1 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922B20u), 0x006D63CD);  // 006D63C7 call [0x00922B20]
    c.edx = R32(c.eax);  // 006D63CD mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006D63CF mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 006D63D2 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 006D63D6 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x60u);  // 006D63D9 mov eax, [esp+0x60]
    W32(c.esp + 0x28u, c.ecx);  // 006D63DD mov [esp+0x28], ecx
    Push(c, c.eax);  // 006D63E1 push eax
    c.ecx = c.esp + 0x4Cu;  // 006D63E2 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 006D63E6 push ecx
    W32(c.esp + 0x34u, c.edx);  // 006D63E7 mov [esp+0x34], edx
    CallAt(c, R32(0x922B20u), 0x006D63F1);  // 006D63EB call [0x00922B20]
    c.edx = R32(c.eax);  // 006D63F1 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006D63F3 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 006D63F6 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 006D63FA mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 006D63FD movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 006D6403 subss xmm0, [esp+0x2C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006D6409 movss [esp+0x38], xmm0
    W32(c.esp + 0x24u, c.ecx);  // 006D640F mov [esp+0x24], ecx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 006D6413 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x30u);  // 006D6419 subss xmm0, [esp+0x30]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006D641F movss [esp+0x3C], xmm0
    W32(c.esp + 0x28u, c.edx);  // 006D6425 mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 006D6429 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 006D642F subss xmm0, [esp+0x34]
    c.eax = c.esp + 0x38u;  // 006D6435 lea eax, [esp+0x38]
    Push(c, c.eax);  // 006D6439 push eax
    c.ecx = c.esp + 0x24u;  // 006D643A lea ecx, [esp+0x24]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006D643E movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006D6444 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 006D644C push ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006D644D movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006D6453 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006D6459 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922280u), 0x006D6465);  // 006D645F call [0x00922280]
    c.edx = R32(c.esp + 0x28u);  // 006D6465 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 006D6469 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 006D646D mov ecx, [esp+0x30]
    Push(c, 0x32u);  // 006D6471 push 0x32
    W32(c.esp + 0x20u, c.edx);  // 006D6473 mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 006D6477 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 006D647B mov [esp+0x28], ecx
    CallAt(c, R32(0x92222Cu), 0x006D6485);  // 006D647F call [0x0092222C]
    c.eax = c.eax + 0xC8u;  // 006D6485 add eax, 0xC8
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006D648A cvtsi2ss xmm0, eax
    c.xmm[1] = c.xmm[0];  // 006D648E movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x20u));  // 006D6491 mulss xmm1, [esp+0x20]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 006D6497 movss [esp+0x20], xmm1
    c.xmm[1] = c.xmm[0];  // 006D649D movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 006D64A0 mulss xmm1, [esp+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 006D64A6 mulss xmm0, [esp+0x28]
    Push(c, 0x42820000u);  // 006D64AC push 0x42820000
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 006D64B1 movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006D64B7 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922230u), 0x006D64C3);  // 006D64BD call [0x00922230]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 006D64C3 movss xmm1, dword ptr [esp+0x24]
    c.xmm[0] = X86Xmm{};  // 006D64C9 xorps xmm0, xmm0
    { uint32_t ea = (uint32_t)(0x83EBC4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006D64CC fadd [0x0083EBC4]
    c.esp = c.esp + 0x20u;  // 006D64D2 add esp, 0x20
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    FstpF(c, c.esp + 0xCu);  // 006D64D8 fstp [esp+0x0C]
    if (fa > fb) {  // 006D64DC jbe 0x006D64E5
        c.eax = 0x1u;  // 006D64DE mov eax, 0x01
        goto loc_006D64E7;  // 006D64E3 jmp 0x006D64E7
    }
    c.eax = 0u;  // 006D64E5 xor eax, eax
loc_006D64E7:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006D64E7 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006D64EE lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.esi);  // 006D64F2 push esi
    Push(c, 0x451C4000u);  // 006D64F3 push 0x451C4000
    if (EvenParity(ua & ub)) {  // 006D64F8 jnp 0x006D651F
        CallAt(c, R32(0x922230u), 0x006D6500);  // 006D64FA call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EDB0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006D6500 fadd [0x0083EDB0]
        Push(c, 0x40E00000u);  // 006D6506 push 0x40E00000
        Push(c, 0x0u);  // 006D650B push 0x00
        { ST(c, 0) = -ST(c, 0); }  // 006D650D fchs
        FstpF(c, c.esp + 0x10u);  // 006D650F fstp [esp+0x10]
        Push(c, 0x41200000u);  // 006D6513 push 0x41200000
        c.edx = R32(c.esp + 0x14u);  // 006D6518 mov edx, [esp+0x14]
        Push(c, c.edx);  // 006D651C push edx
        goto loc_006D6540;  // 006D651D jmp 0x006D6540
    }
    CallAt(c, R32(0x922230u), 0x006D6525);  // 006D651F call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EDB0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006D6525 fadd [0x0083EDB0]
    Push(c, 0x40E00000u);  // 006D652B push 0x40E00000
    Push(c, 0x0u);  // 006D6530 push 0x00
    FstpF(c, c.esp + 0x10u);  // 006D6532 fstp [esp+0x10]
    c.eax = R32(c.esp + 0x10u);  // 006D6536 mov eax, [esp+0x10]
    Push(c, 0x41200000u);  // 006D653A push 0x41200000
    Push(c, c.eax);  // 006D653F push eax
loc_006D6540:
    c.esi = R32(c.esp + 0x68u);  // 006D6540 mov esi, [esp+0x68]
    Push(c, c.esi);  // 006D6544 push esi
    CallAt(c, R32(0x9227ACu), 0x006D654B);  // 006D6545 call [0x009227AC]
    c.esp = c.esp + 0x18u;  // 006D654B add esp, 0x18
    Push(c, 0x40800000u);  // 006D654E push 0x40800000
    c.ecx = c.esp + 0xCu;  // 006D6553 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006D6557 push ecx
    Push(c, c.esi);  // 006D6558 push esi
    CallAt(c, R32(0x9227A4u), 0x006D655F);  // 006D6559 call [0x009227A4]
    Push(c, 0x40800000u);  // 006D655F push 0x40800000
    CallAt(c, 0x0011E4F0, 0x006D6569);  // 006D6564 call 0x0011E4F0
    Push(c, c.esi);  // 006D6569 push esi
    CallAt(c, R32(0x922540u), 0x006D6570);  // 006D656A call [0x00922540]
    c.esp = c.esp + 0x14u;  // 006D6570 add esp, 0x14
    c.esi = Pop(c);  // 006D6573 pop esi
    c.esp = c.esp + 0x4Cu;  // 006D6574 add esp, 0x4C
    return Ret(c);  // 006D6577 ret
}

// BroLvl_mons1_Wait_6DC570 (006DC570): the texts script_origin; calls ScriptString_FromText, ScriptString_Release, Mission_Call15C390Then16FA40, Scr_HashScriptString, Scr_Wait; the script interface's 0x922238, 0x9221C4, 0x922B20, 0x9222F0, 0x9221A4, 0x922540; an SEH frame
void BroLvl_mons1_Wait_6DC570(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DC570 push 0xFFFFFFFF
    Push(c, 0x36000Eu);  // 006DC572 push 0x36000E
    c.eax = R32(c.fs_base);  // 006DC577 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DC57D push eax
    W32(c.fs_base, c.esp);  // 006DC57E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 006DC585 sub esp, 0x2C
    Push(c, c.ebx);  // 006DC588 push ebx
    Push(c, c.esi);  // 006DC589 push esi
    LoadSS(c, 0, R32(0x922EB8u));  // 006DC58A movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x43000000u);  // 006DC592 push 0x43000000
    c.ebx = 0u;  // 006DC597 xor ebx, ebx
    Push(c, 0xC3000000u);  // 006DC599 push 0xC3000000
    W32(c.esp + 0x44u, c.ebx);  // 006DC59E mov [esp+0x44], ebx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006DC5A2 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006DC5A8 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006DC5AE movss [esp+0x20], xmm0
    CallAt(c, R32(0x922238u), 0x006DC5BA);  // 006DC5B4 call [0x00922238]
    Push(c, 0x43000000u);  // 006DC5BA push 0x43000000
    FstpF(c, c.esp + 0x18u);  // 006DC5BF fstp [esp+0x18]
    Push(c, 0xC3000000u);  // 006DC5C3 push 0xC3000000
    CallAt(c, R32(0x922238u), 0x006DC5CE);  // 006DC5C8 call [0x00922238]
    Push(c, c.ebx);  // 006DC5CE push ebx
    Push(c, c.ebx);  // 006DC5CF push ebx
    Push(c, c.ebx);  // 006DC5D0 push ebx
    c.eax = c.esp + 0x64u;  // 006DC5D1 lea eax, [esp+0x64]
    Push(c, 0x2A11980Eu);  // 006DC5D5 push 0x2A11980E
    FstpF(c, c.esp + 0x28u);  // 006DC5DA fstp [esp+0x28]
    Push(c, c.eax);  // 006DC5DE push eax
    CallAt(c, R32(0x9221C4u), 0x006DC5E5);  // 006DC5DF call [0x009221C4]
    Push(c, c.eax);  // 006DC5E5 push eax
    c.ecx = c.esp + 0x50u;  // 006DC5E6 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 006DC5EA push ecx
    CallAt(c, R32(0x922B20u), 0x006DC5F1);  // 006DC5EB call [0x00922B20]
    c.edx = R32(c.eax);  // 006DC5F1 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006DC5F3 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 006DC5F6 mov [esp+0x48], edx
    x87_push(c, double(F(c.esp + 0x48u)));  // 006DC5FA fld [esp+0x48]
    c.edx = R32(c.eax + 0x8u);  // 006DC5FE mov edx, [eax+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006DC601 fadd [esp+0x38]
    W32(c.esp + 0x4Cu, c.ecx);  // 006DC605 mov [esp+0x4C], ecx
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 006DC609 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 006DC60F addss xmm0, [esp+0x34]
    FstpF(c, c.esp + 0x48u);  // 006DC615 fstp [esp+0x48]
    c.eax = R32(c.esp + 0x48u);  // 006DC619 mov eax, [esp+0x48]
    W32(c.esp + 0x50u, c.edx);  // 006DC61D mov [esp+0x50], edx
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 006DC621 movss xmm1, dword ptr [esp+0x50]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006DC627 movss [esp+0x4C], xmm0
    c.ecx = R32(c.esp + 0x4Cu);  // 006DC62D mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x2Cu;  // 006DC631 add esp, 0x2C
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 006DC634 movss [esp+0x24], xmm1
    c.edx = R32(c.esp + 0x24u);  // 006DC63A mov edx, [esp+0x24]
    W32(c.esp + 0x14u, c.ecx);  // 006DC63E mov [esp+0x14], ecx
    Push(c, 0x83AB88u);  // 006DC642 push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 006DC647 lea ecx, [esp+0x0C]
    W32(c.esp + 0x14u, c.eax);  // 006DC64B mov [esp+0x14], eax
    W32(c.esp + 0x1Cu, c.edx);  // 006DC64F mov [esp+0x1C], edx
    CallAt(c, 0x0011EB50, 0x006DC658);  // 006DC653 call 0x0011EB50
    Push(c, c.ebx);  // 006DC658 push ebx
    c.eax = c.esp + 0x14u;  // 006DC659 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006DC65D push eax
    c.ecx = c.esp + 0x10u;  // 006DC65E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006DC662 push ecx
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 006DC663 mov byte ptr [esp+0x48], 0x01
    CallAt(c, R32(0x9222F0u), 0x006DC66E);  // 006DC668 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 006DC66E add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 006DC671 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 006DC675 mov esi, eax
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006DC677 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006DC680);  // 006DC67B call 0x0011D640
    LoadSS(c, 0, R32(0x83EBF4u));  // 006DC680 movss xmm0, dword ptr [0x0083EBF4]
    LoadSS(c, 1, R32(0x83EBA8u));  // 006DC688 movss xmm1, dword ptr [0x0083EBA8]
    c.eax = 0xD4F7F8B4u;  // 006DC690 mov eax, 0xD4F7F8B4
    Push(c, c.eax);  // 006DC695 push eax
    Push(c, c.ecx);  // 006DC696 push ecx
    c.eax = c.esp;  // 006DC697 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006DC699 mov [esp+0x14], esp
    Push(c, c.ecx);  // 006DC69D push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 006DC69E movss [eax], xmm0
    W32(c.esp + 0x18u, c.esp);  // 006DC6A2 mov [esp+0x18], esp
    c.eax = c.esp;  // 006DC6A6 mov eax, esp
    Push(c, c.ecx);  // 006DC6A8 push ecx
    W32(c.eax, c.xmm[1].u[0]);  // 006DC6A9 movss [eax], xmm1
    W32(c.esp + 0x1Cu, c.esp);  // 006DC6AD mov [esp+0x1C], esp
    LoadSS(c, 1, R32(0x83EB24u));  // 006DC6B1 movss xmm1, dword ptr [0x0083EB24]
    c.eax = c.esp;  // 006DC6B9 mov eax, esp
    W32(c.eax, c.xmm[1].u[0]);  // 006DC6BB movss [eax], xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 006DC6BF movss xmm1, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 006DC6C7 push ecx
    c.eax = c.esp;  // 006DC6C8 mov eax, esp
    W32(c.eax, c.xmm[1].u[0]);  // 006DC6CA movss [eax], xmm1
    LoadSS(c, 1, R32(0x83EB98u));  // 006DC6CE movss xmm1, dword ptr [0x0083EB98]
    W32(c.esp + 0x20u, c.esp);  // 006DC6D6 mov [esp+0x20], esp
    Push(c, c.ecx);  // 006DC6DA push ecx
    c.eax = c.esp;  // 006DC6DB mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006DC6DD mov [esp+0x24], esp
    W32(c.eax, c.xmm[1].u[0]);  // 006DC6E1 movss [eax], xmm1
    Push(c, c.ecx);  // 006DC6E5 push ecx
    c.eax = c.esp;  // 006DC6E6 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006DC6E8 mov [esp+0x28], esp
    Push(c, c.ecx);  // 006DC6EC push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 006DC6ED movss [eax], xmm0
    c.eax = c.esp;  // 006DC6F1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006DC6F3 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 006DC6F7 mov [eax], esi
    CallAt(c, 0x001705A0, 0x006DC6FE);  // 006DC6F9 call 0x001705A0
    c.eax = R32(0x921FDCu);  // 006DC6FE mov eax, [0x00921FDC]
    c.esp = c.esp + 0x20u;  // 006DC703 add esp, 0x20
    if (c.eax != c.ebx) {  // 006DC708 jz 0x006DC70D
        c.ebx = c.eax + 0x4u;  // 006DC70A lea ebx, [eax+0x04]
    }
    c.edx = c.esp + 0x48u;  // 006DC70D lea edx, [esp+0x48]
    Push(c, c.edx);  // 006DC711 push edx
    c.eax = c.esp + 0x10u;  // 006DC712 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006DC716 push eax
    CallAt(c, 0x0011D8B0, 0x006DC71C);  // 006DC717 call 0x0011D8B0
    c.eax = R32(c.eax);  // 006DC71C mov eax, [eax]
    c.ecx = R32(c.ebx);  // 006DC71E mov ecx, [ebx]
    Push(c, c.eax);  // 006DC720 push eax
    Push(c, c.ecx);  // 006DC721 push ecx
    CallAt(c, R32(0x9221A4u), 0x006DC728);  // 006DC722 call [0x009221A4]
    Push(c, 0x3E800000u);  // 006DC728 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006DC732);  // 006DC72D call 0x0011E4F0
    Push(c, c.esi);  // 006DC732 push esi
    CallAt(c, R32(0x922540u), 0x006DC739);  // 006DC733 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 006DC739 add esp, 0x18
    c.ecx = c.esp + 0x48u;  // 006DC73C lea ecx, [esp+0x48]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 006DC740 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DC74D);  // 006DC748 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 006DC74D mov ecx, [esp+0x34]
    c.esi = Pop(c);  // 006DC751 pop esi
    W32(c.fs_base, c.ecx);  // 006DC752 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006DC759 pop ebx
    c.esp = c.esp + 0x38u;  // 006DC75A add esp, 0x38
    return Ret(c);  // 006DC75D ret
}

// BroLvl_mons1_EnemySpottedLines_Wait_6DDAE0 (006DDAE0): the texts SQD_SMI_ENE_03_EnemySpott, SQD_HAW_TAC_04_EstablishA, BAN_BLO_Takethatyalousy, BAN_KEL_BLO_Watchyourf; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x92220C; an SEH frame
void BroLvl_mons1_EnemySpottedLines_Wait_6DDAE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DDAE0 push 0xFFFFFFFF
    Push(c, 0x3601ADu);  // 006DDAE2 push 0x3601AD
    c.eax = R32(c.fs_base);  // 006DDAE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DDAED push eax
    W32(c.fs_base, c.esp);  // 006DDAEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006DDAF5 sub esp, 0x08
    Push(c, c.esi);  // 006DDAF8 push esi
    Push(c, 0x40C00000u);  // 006DDAF9 push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x006DDB03);  // 006DDAFE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DDB03 add esp, 0x04
    Push(c, 0x81A804u);  // 006DDB06 push 0x81A804
    c.ecx = c.esp + 0x8u;  // 006DDB0B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006DDB14);  // 006DDB0F call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006DDB14 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x938u);  // 006DDB19 mov eax, [eax+0x938]
    Push(c, 0x0u);  // 006DDB1F push 0x00
    Push(c, 0xF7458E42u);  // 006DDB21 push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 006DDB26 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006DDB2A push ecx
    Push(c, c.eax);  // 006DDB2B push eax
    W32(c.esp + 0x24u, 0x0u);  // 006DDB2C mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x006DDB3A);  // 006DDB34 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006DDB3A or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006DDB3D add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006DDB40 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006DDB44 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006DDB4D);  // 006DDB48 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006DDB4D mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006DDB53 mov eax, 0xF7458E42
    Push(c, c.eax);  // 006DDB58 push eax
    Push(c, c.ecx);  // 006DDB59 push ecx
    c.ecx = R32(c.edx + 0x938u);  // 006DDB5A mov ecx, [edx+0x938]
    c.eax = c.esp;  // 006DDB60 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006DDB62 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006DDB66 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006DDB6D);  // 006DDB68 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006DDB6D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006DDB72 add esp, 0x08
    if (c.eax != 0) {  // 006DDB77 jz 0x006DDB7E
        c.ecx = c.eax + 0x4u;  // 006DDB79 lea ecx, [eax+0x04]
        goto loc_006DDB80;  // 006DDB7C jmp 0x006DDB80
    }
    c.ecx = 0u;  // 006DDB7E xor ecx, ecx
loc_006DDB80:
    c.edx = R32(c.ecx);  // 006DDB80 mov edx, [ecx]
    c.eax = 0x8644E118u;  // 006DDB82 mov eax, 0x8644E118
    Push(c, c.eax);  // 006DDB87 push eax
    Push(c, c.ecx);  // 006DDB88 push ecx
    c.eax = c.esp;  // 006DDB89 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006DDB8B mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 006DDB8F mov [eax], edx
    CallAt(c, 0x0011E570, 0x006DDB96);  // 006DDB91 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006DDB96 add esp, 0x08
    Push(c, 0x80D7D0u);  // 006DDB99 push 0x80D7D0
    c.ecx = c.esp + 0x8u;  // 006DDB9E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006DDBA7);  // 006DDBA2 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006DDBA7 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 006DDBAC mov eax, [eax+0xA78]
    Push(c, 0x0u);  // 006DDBB2 push 0x00
    Push(c, 0xF7458E42u);  // 006DDBB4 push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 006DDBB9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006DDBBD push ecx
    Push(c, c.eax);  // 006DDBBE push eax
    W32(c.esp + 0x24u, 0x1u);  // 006DDBBF mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x006DDBCD);  // 006DDBC7 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DDBCD add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006DDBD0 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006DDBD4 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006DDBDD);  // 006DDBD8 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006DDBDD mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006DDBE3 mov eax, 0xF7458E42
    Push(c, c.eax);  // 006DDBE8 push eax
    Push(c, c.ecx);  // 006DDBE9 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 006DDBEA mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 006DDBF0 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006DDBF2 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006DDBF6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006DDBFD);  // 006DDBF8 call 0x0011E570
    Push(c, 0x40400000u);  // 006DDBFD push 0x40400000
    CallAt(c, 0x0011E4F0, 0x006DDC07);  // 006DDC02 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006DDC07 add esp, 0x0C
    Push(c, 0x8088CCu);  // 006DDC0A push 0x8088CC
    c.ecx = c.esp + 0x8u;  // 006DDC0F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006DDC18);  // 006DDC13 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006DDC18 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9FCu);  // 006DDC1E mov eax, [edx+0x9FC]
    Push(c, 0x0u);  // 006DDC24 push 0x00
    Push(c, 0xF7458E42u);  // 006DDC26 push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 006DDC2B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006DDC2F push ecx
    Push(c, c.eax);  // 006DDC30 push eax
    W32(c.esp + 0x24u, 0x2u);  // 006DDC31 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x92220Cu), 0x006DDC3F);  // 006DDC39 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DDC3F add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006DDC42 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006DDC46 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006DDC4F);  // 006DDC4A call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006DDC4F mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006DDC55 mov eax, 0xF7458E42
    Push(c, c.eax);  // 006DDC5A push eax
    Push(c, c.ecx);  // 006DDC5B push ecx
    c.ecx = R32(c.edx + 0x9FCu);  // 006DDC5C mov ecx, [edx+0x9FC]
    c.eax = c.esp;  // 006DDC62 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006DDC64 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006DDC68 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006DDC6F);  // 006DDC6A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006DDC6F add esp, 0x08
    Push(c, 0x81A7ECu);  // 006DDC72 push 0x81A7EC
    c.ecx = c.esp + 0xCu;  // 006DDC77 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006DDC80);  // 006DDC7B call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006DDC80 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x858u);  // 006DDC86 mov eax, [edx+0x858]
    Push(c, 0x0u);  // 006DDC8C push 0x00
    Push(c, 0xF7458E42u);  // 006DDC8E push 0xF7458E42
    c.ecx = c.esp + 0x10u;  // 006DDC93 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006DDC97 push ecx
    Push(c, c.eax);  // 006DDC98 push eax
    W32(c.esp + 0x24u, 0x3u);  // 006DDC99 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x92220Cu), 0x006DDCA7);  // 006DDCA1 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DDCA7 add esp, 0x10
    W32(c.esp + 0x14u, c.esi);  // 006DDCAA mov [esp+0x14], esi
    c.ecx = c.esp + 0x8u;  // 006DDCAE lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x006DDCB7);  // 006DDCB2 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006DDCB7 mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006DDCBD mov eax, 0xF7458E42
    Push(c, c.eax);  // 006DDCC2 push eax
    Push(c, c.ecx);  // 006DDCC3 push ecx
    c.ecx = R32(c.edx + 0x858u);  // 006DDCC4 mov ecx, [edx+0x858]
    c.eax = c.esp;  // 006DDCCA mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006DDCCC mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006DDCD0 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006DDCD7);  // 006DDCD2 call 0x0011E570
    c.ecx = R32(c.esp + 0x14u);  // 006DDCD7 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 006DDCDB add esp, 0x08
    W32(c.fs_base, c.ecx);  // 006DDCDE mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006DDCE5 pop esi
    c.esp = c.esp + 0x14u;  // 006DDCE6 add esp, 0x14
    return Ret(c);  // 006DDCE9 ret
}

// BroLvl_mons1_Wait_6E51C0 (006E51C0): a piece of FUN_006e4ee0 (+0x2E0); the texts ai_2_special1, targetname, ai_2_special2; calls ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_Equals, Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221CC, 0x922688; an SEH frame
void BroLvl_mons1_Wait_6E51C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006E51C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006E51C6 push 0xFFFFFFFF
    Push(c, 0x3608B2u);  // 006E51C8 push 0x3608B2
    Push(c, c.eax);  // 006E51CD push eax
    W32(c.fs_base, c.esp);  // 006E51CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006E51D5 sub esp, 0x0C
    Push(c, c.esi);  // 006E51D8 push esi
    c.esi = R32(c.esp + 0x20u);  // 006E51D9 mov esi, [esp+0x20]
    Push(c, 0x81AC5Cu);  // 006E51DD push 0x81AC5C
    Push(c, c.esi);  // 006E51E2 push esi
    CallAt(c, 0x0011DB20, 0x006E51E8);  // 006E51E3 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E51E8 add esp, 0x04
    if (c.eax == 0) {  // 006E51ED jnz 0x006E51F4
        c.eax = 0x922E94u;  // 006E51EF mov eax, 0x922E94
    }
    Push(c, 0x4CDB7271u);  // 006E51F4 push 0x4CDB7271
    c.ecx = c.eax;  // 006E51F9 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006E5200);  // 006E51FB call 0x00458DA0
    Push(c, c.eax);  // 006E5200 push eax
    CallAt(c, 0x0011D7C0, 0x006E5206);  // 006E5201 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E5206 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006E520B jz 0x006E5296
        Push(c, 0x40800000u);  // 006E5211 push 0x40800000
        CallAt(c, 0x0011E4F0, 0x006E521B);  // 006E5216 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006E521B add esp, 0x04
        Push(c, 0x82DDA8u);  // 006E521E push 0x82DDA8
        c.ecx = c.esp + 0x8u;  // 006E5223 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x006E522C);  // 006E5227 call 0x0011EB50
        Push(c, c.esi);  // 006E522C push esi
        W32(c.esp + 0x1Cu, 0x0u);  // 006E522D mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x0011DB20, 0x006E523A);  // 006E5235 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006E523A add esp, 0x04
        if (c.eax == 0) {  // 006E523F jnz 0x006E5246
            c.eax = 0x922E94u;  // 006E5241 mov eax, 0x922E94
        }
        Push(c, 0x4CDB7271u);  // 006E5246 push 0x4CDB7271
        c.ecx = c.eax;  // 006E524B mov ecx, eax
        CallAt(c, 0x00458DA0, 0x006E5252);  // 006E524D call 0x00458DA0
        Push(c, 0x0u);  // 006E5252 push 0x00
        Push(c, 0x0u);  // 006E5254 push 0x00
        c.ecx = c.esp + 0xCu;  // 006E5256 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 006E525A push ecx
        Push(c, c.eax);  // 006E525B push eax
        CallAt(c, R32(0x9221CCu), 0x006E5262);  // 006E525C call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 006E5262 add esp, 0x10
        ua = c.eax; ub = 0xFFFFFFFFu;
        W32(c.esp + 0x20u, c.eax);  // 006E5268 mov [esp+0x20], eax
        if (ua == ub) {  // 006E526C jnz 0x006E5276
            W32(c.esp + 0x20u, 0x0u);  // 006E526E mov dword ptr [esp+0x20], 0x00
        }
        c.edx = c.esp + 0x20u;  // 006E5276 lea edx, [esp+0x20]
        Push(c, c.edx);  // 006E527A push edx
        Push(c, c.esi);  // 006E527B push esi
        CallAt(c, R32(0x922688u), 0x006E5282);  // 006E527C call [0x00922688]
        c.esp = c.esp + 0x8u;  // 006E5282 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 006E5285 lea ecx, [esp+0x04]
        W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006E5289 mov dword ptr [esp+0x18], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x006E5296);  // 006E5291 call 0x0011D640
    }
    Push(c, 0x81AC4Cu);  // 006E5296 push 0x81AC4C
    Push(c, c.esi);  // 006E529B push esi
    CallAt(c, 0x0011DB20, 0x006E52A1);  // 006E529C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E52A1 add esp, 0x04
    if (c.eax == 0) {  // 006E52A6 jnz 0x006E52AD
        c.eax = 0x922E94u;  // 006E52A8 mov eax, 0x922E94
    }
    Push(c, 0x4CDB7271u);  // 006E52AD push 0x4CDB7271
    c.ecx = c.eax;  // 006E52B2 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006E52B9);  // 006E52B4 call 0x00458DA0
    Push(c, c.eax);  // 006E52B9 push eax
    CallAt(c, 0x0011D7C0, 0x006E52BF);  // 006E52BA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E52BF add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006E52C4 jz 0x006E534F
        Push(c, 0x40000000u);  // 006E52CA push 0x40000000
        CallAt(c, 0x0011E4F0, 0x006E52D4);  // 006E52CF call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006E52D4 add esp, 0x04
        Push(c, 0x82DDA8u);  // 006E52D7 push 0x82DDA8
        c.ecx = c.esp + 0x10u;  // 006E52DC lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x006E52E5);  // 006E52E0 call 0x0011EB50
        Push(c, c.esi);  // 006E52E5 push esi
        W32(c.esp + 0x1Cu, 0x1u);  // 006E52E6 mov dword ptr [esp+0x1C], 0x01
        CallAt(c, 0x0011DB20, 0x006E52F3);  // 006E52EE call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006E52F3 add esp, 0x04
        if (c.eax == 0) {  // 006E52F8 jnz 0x006E52FF
            c.eax = 0x922E94u;  // 006E52FA mov eax, 0x922E94
        }
        Push(c, 0x4CDB7271u);  // 006E52FF push 0x4CDB7271
        c.ecx = c.eax;  // 006E5304 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x006E530B);  // 006E5306 call 0x00458DA0
        Push(c, 0x0u);  // 006E530B push 0x00
        Push(c, 0x0u);  // 006E530D push 0x00
        c.ecx = c.esp + 0x14u;  // 006E530F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006E5313 push ecx
        Push(c, c.eax);  // 006E5314 push eax
        CallAt(c, R32(0x9221CCu), 0x006E531B);  // 006E5315 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 006E531B add esp, 0x10
        ua = c.eax; ub = 0xFFFFFFFFu;
        W32(c.esp + 0x8u, c.eax);  // 006E5321 mov [esp+0x08], eax
        if (ua == ub) {  // 006E5325 jnz 0x006E532F
            W32(c.esp + 0x8u, 0x0u);  // 006E5327 mov dword ptr [esp+0x08], 0x00
        }
        c.edx = c.esp + 0x8u;  // 006E532F lea edx, [esp+0x08]
        Push(c, c.edx);  // 006E5333 push edx
        Push(c, c.esi);  // 006E5334 push esi
        CallAt(c, R32(0x922688u), 0x006E533B);  // 006E5335 call [0x00922688]
        c.esp = c.esp + 0x8u;  // 006E533B add esp, 0x08
        c.ecx = c.esp + 0xCu;  // 006E533E lea ecx, [esp+0x0C]
        W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006E5342 mov dword ptr [esp+0x18], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x006E534F);  // 006E534A call 0x0011D640
    }
    c.ecx = R32(c.esp + 0x10u);  // 006E534F mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006E5353 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006E535A pop esi
    c.esp = c.esp + 0x18u;  // 006E535B add esp, 0x18
    return Ret(c);  // 006E535E ret
}

// BroLvl_mons1_Event1Drones_WaitLoop_6E5E40 (006E5E40): the texts event1_drones1, event1_drones; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_StartThread_ent_ent_str_i_f_f_f_f_b_KASSPASS, Scr_Wait, Scr_Free; the script interface's 0x922230; a loop; an SEH frame
void BroLvl_mons1_Event1Drones_WaitLoop_6E5E40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006E5E40 push 0xFFFFFFFF
    Push(c, 0x36095Eu);  // 006E5E42 push 0x36095E
    c.eax = R32(c.fs_base);  // 006E5E47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E5E4D push eax
    W32(c.fs_base, c.esp);  // 006E5E4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 006E5E55 sub esp, 0x2C
    Push(c, c.ebx);  // 006E5E58 push ebx
    Push(c, c.ebp);  // 006E5E59 push ebp
    c.ebx = 0u;  // 006E5E5A xor ebx, ebx
    Push(c, c.esi);  // 006E5E5C push esi
    Push(c, c.edi);  // 006E5E5D push edi
    W32(c.esp + 0x30u, c.ebx);  // 006E5E5E mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 006E5E62 mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 006E5E66 mov [esp+0x38], ebx
    Push(c, 0x7F754Cu);  // 006E5E6A push 0x7F754C
    c.ecx = c.esp + 0x18u;  // 006E5E6F lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.ebx);  // 006E5E73 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x006E5E7C);  // 006E5E77 call 0x0011EB50
    Push(c, c.ebx);  // 006E5E7C push ebx
    c.ecx = c.esp + 0x34u;  // 006E5E7D lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006E5E81 push ecx
    c.eax = 0xD786B4Cu;  // 006E5E82 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006E5E87 push eax
    c.edx = c.esp + 0x20u;  // 006E5E88 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006E5E8C push edx
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006E5E8D mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011F5D0, 0x006E5E97);  // 006E5E92 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006E5E97 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006E5E9A lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 006E5E9E mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x006E5EA7);  // 006E5EA2 call 0x0011D640
    c.edx = R32(c.esp + 0x38u);  // 006E5EA7 mov edx, [esp+0x38]
    c.eax = 0u;  // 006E5EAB xor eax, eax
    c.esi = 0u;  // 006E5EAD xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 006E5EB1 setnle al
    if (c.eax == c.ebx) goto loc_006E5FB0;  // 006E5EB6 jz 0x006E5FB0
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 006E5EBC mov byte ptr [esp+0x13], 0x01
loc_006E5EC1:
    c.eax = R32(0x921FDCu);  // 006E5EC1 mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006E5EC8 jz 0x006E5ECF
        c.ebp = c.eax + 0x4u;  // 006E5ECA lea ebp, [eax+0x04]
        goto loc_006E5ED1;  // 006E5ECD jmp 0x006E5ED1
    }
    c.ebp = 0u;  // 006E5ECF xor ebp, ebp
loc_006E5ED1:
    Push(c, 0x7F6644u);  // 006E5ED1 push 0x7F6644
    c.ecx = c.esp + 0x2Cu;  // 006E5ED6 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x006E5EDF);  // 006E5EDA call 0x0011EB50
    c.edi = c.eax;  // 006E5EDF mov edi, eax
    c.eax = R32(0x922EC0u);  // 006E5EE1 mov eax, [0x00922EC0]
    LoadSS(c, 0, R32(0x922EACu));  // 006E5EE6 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x24u, c.eax);  // 006E5EEE mov [esp+0x24], eax
    ua = c.esi; ub = R32(c.esp + 0x38u);
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 006E5EF6 mov byte ptr [esp+0x44], 0x02
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006E5EFB movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006E5F01 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006E5F07 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006E5F0D movss [esp+0x20], xmm0
    if (ua < ub) {  // 006E5F13 jnb 0x006E5F1E
        c.ecx = R32(c.esp + 0x30u);  // 006E5F15 mov ecx, [esp+0x30]
        c.eax = c.ecx + c.esi * 4;  // 006E5F19 lea eax, [ecx+esi*4]
        goto loc_006E5F36;  // 006E5F1C jmp 0x006E5F36
    }
    c.eax = c.esi + 0x1u;  // 006E5F1E lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 006E5F21 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006E5F24 push edx
    Push(c, c.eax);  // 006E5F25 push eax
    c.ecx = c.esp + 0x38u;  // 006E5F26 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x006E5F2F);  // 006E5F2A call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 006E5F2F mov eax, [esp+0x30]
    c.eax = c.eax + c.esi * 4;  // 006E5F33 lea eax, [eax+esi*4]
loc_006E5F36:
    c.ecx = c.esp + 0x13u;  // 006E5F36 lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 006E5F3A push ecx
    c.edx = c.esp + 0x18u;  // 006E5F3B lea edx, [esp+0x18]
    Push(c, c.edx);  // 006E5F3F push edx
    c.ecx = c.esp + 0x20u;  // 006E5F40 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006E5F44 push ecx
    c.edx = c.esp + 0x28u;  // 006E5F45 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006E5F49 push edx
    c.ecx = c.esp + 0x30u;  // 006E5F4A lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006E5F4E push ecx
    c.edx = c.esp + 0x38u;  // 006E5F4F lea edx, [esp+0x38]
    Push(c, c.edx);  // 006E5F53 push edx
    Push(c, c.edi);  // 006E5F54 push edi
    Push(c, c.eax);  // 006E5F55 push eax
    Push(c, c.ecx);  // 006E5F56 push ecx
    c.ecx = R32(c.ebp);  // 006E5F57 mov ecx, [ebp]
    c.eax = c.esp;  // 006E5F5A mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 006E5F5C mov [esp+0x50], esp
    Push(c, 0x1706B0u);  // 006E5F60 push 0x1706B0
    Push(c, c.ebx);  // 006E5F65 push ebx
    Push(c, c.ebx);  // 006E5F66 push ebx
    Push(c, c.ebx);  // 006E5F67 push ebx
    Push(c, c.ebx);  // 006E5F68 push ebx
    W32(c.eax, c.ecx);  // 006E5F69 mov [eax], ecx
    CallAt(c, 0x0052C7F0, 0x006E5F70);  // 006E5F6B call 0x0052C7F0
    c.esp = c.esp + 0x38u;  // 006E5F70 add esp, 0x38
    c.ecx = c.esp + 0x28u;  // 006E5F73 lea ecx, [esp+0x28]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 006E5F77 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x006E5F80);  // 006E5F7B call 0x0011D640
    Push(c, 0x3EB33333u);  // 006E5F80 push 0x3EB33333
    CallAt(c, R32(0x922230u), 0x006E5F8B);  // 006E5F85 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83F064u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006E5F8B fadd [0x0083F064]
    FstpF(c, c.esp);  // 006E5F91 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x006E5F99);  // 006E5F94 call 0x0011E4F0
    c.edx = R32(c.esp + 0x3Cu);  // 006E5F99 mov edx, [esp+0x3C]
    c.esp = c.esp + 0x4u;  // 006E5F9D add esp, 0x04
    c.esi = c.esi + 1u;  // 006E5FA0 inc esi
    c.eax = 0u;  // 006E5FA1 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 006E5FA5 setl al
    if (c.eax != c.ebx) goto loc_006E5EC1;  // 006E5FAA jnz 0x006E5EC1
loc_006E5FB0:
    c.eax = R32(c.esp + 0x30u);  // 006E5FB0 mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 006E5FB6 mov dword ptr [esp+0x44], 0xFFFFFFFF
    if (ua != ub) {  // 006E5FBE jz 0x006E5FC9
        Push(c, c.eax);  // 006E5FC0 push eax
        CallAt(c, 0x002F5E10, 0x006E5FC6);  // 006E5FC1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006E5FC6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 006E5FC9 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 006E5FCD pop edi
    c.esi = Pop(c);  // 006E5FCE pop esi
    c.ebp = Pop(c);  // 006E5FCF pop ebp
    W32(c.fs_base, c.ecx);  // 006E5FD0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006E5FD7 pop ebx
    c.esp = c.esp + 0x38u;  // 006E5FD8 add esp, 0x38
    return Ret(c);  // 006E5FDB ret
}

// BroLvl_mons1_WaitLoop_6ED030 (006ED030): calls DynArray_Resize, Scr_Wait, Scr_Free; the script interface's 0x922214, 0x922210, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_mons1_WaitLoop_6ED030(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006ED030 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006ED036 push 0xFFFFFFFF
    Push(c, 0x361005u);  // 006ED038 push 0x361005
    Push(c, c.eax);  // 006ED03D push eax
    W32(c.fs_base, c.esp);  // 006ED03E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 006ED045 push ebx
    Push(c, c.ebp);  // 006ED046 push ebp
    Push(c, c.esi);  // 006ED047 push esi
    Push(c, c.edi);  // 006ED048 push edi
    c.eax = R32(0x921FDCu);  // 006ED049 mov eax, [0x00921FDC]
    c.ebp = R32(c.esp + 0x28u);  // 006ED04E mov ebp, [esp+0x28]
    c.esi = 0u;  // 006ED052 xor esi, esi
    W32(c.eax + 0xA1Cu, c.esi);  // 006ED054 mov [eax+0xA1C], esi
    c.eax = 0u;  // 006ED05A xor eax, eax
    c.ebx = 0u;  // 006ED05C xor ebx, ebx
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.esi)) ? 1u : 0u);  // 006ED060 setnle al
    W32(c.esp + 0x18u, c.esi);  // 006ED063 mov [esp+0x18], esi
    if (c.eax == c.esi) goto loc_006ED106;  // 006ED069 jz 0x006ED106
loc_006ED070:
    c.edi = R32(0x921FDCu);  // 006ED070 mov edi, [0x00921FDC]
    c.eax = R32(c.edi + 0xA6Cu);  // 006ED076 mov eax, [edi+0xA6C]
    c.edi = c.edi + 0xA64u;  // 006ED07C add edi, 0xA64
    if (c.esi < c.eax) {  // 006ED084 jnb 0x006ED08D
        c.ecx = R32(c.edi);  // 006ED086 mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 006ED088 lea eax, [ecx+esi*4]
        goto loc_006ED0A1;  // 006ED08B jmp 0x006ED0A1
    }
    c.eax = c.esi + 0x1u;  // 006ED08D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 006ED090 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006ED093 push edx
    Push(c, c.eax);  // 006ED094 push eax
    c.ecx = c.edi;  // 006ED095 mov ecx, edi
    CallAt(c, 0x00015A90, 0x006ED09C);  // 006ED097 call 0x00015A90
    c.eax = R32(c.edi);  // 006ED09C mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 006ED09E lea eax, [eax+esi*4]
loc_006ED0A1:
    c.edi = R32(c.eax);  // 006ED0A1 mov edi, [eax]
    Push(c, c.edi);  // 006ED0A3 push edi
    CallAt(c, R32(0x922214u), 0x006ED0AA);  // 006ED0A4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006ED0AA add esp, 0x04
    if (c.eax == 0) goto loc_006ED0F6;  // 006ED0AF jz 0x006ED0F6
    Push(c, c.edi);  // 006ED0B1 push edi
    CallAt(c, R32(0x922210u), 0x006ED0B8);  // 006ED0B2 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006ED0B8 add esp, 0x04
    if (c.eax == 0) goto loc_006ED0F6;  // 006ED0BD jz 0x006ED0F6
    Push(c, 0xCu);  // 006ED0BF push 0x0C
    c.ebx = c.ebx + 1u;  // 006ED0C1 inc ebx
    CallAt(c, R32(0x922928u), 0x006ED0C8);  // 006ED0C2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006ED0C8 add esp, 0x04
    if (c.eax != 0) {  // 006ED0CD jz 0x006ED0E1
        W32(c.eax, 0x7F5BA0u);  // 006ED0CF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D6720u);  // 006ED0D5 mov dword ptr [eax+0x04], 0x6D6720
        W32(c.eax + 0x8u, c.edi);  // 006ED0DC mov [eax+0x08], edi
        goto loc_006ED0E3;  // 006ED0DF jmp 0x006ED0E3
    }
    c.eax = 0u;  // 006ED0E1 xor eax, eax
loc_006ED0E3:
    Push(c, 0x0u);  // 006ED0E3 push 0x00
    Push(c, c.eax);  // 006ED0E5 push eax
    Push(c, c.edi);  // 006ED0E6 push edi
    Push(c, 0x0u);  // 006ED0E7 push 0x00
    Push(c, 0x0u);  // 006ED0E9 push 0x00
    Push(c, 0x0u);  // 006ED0EB push 0x00
    CallAt(c, R32(0x92216Cu), 0x006ED0F3);  // 006ED0ED call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006ED0F3 add esp, 0x18
loc_006ED0F6:
    c.esi = c.esi + 1u;  // 006ED0F6 inc esi
    c.eax = 0u;  // 006ED0F7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 006ED0FB setl al
    if (c.eax != 0) goto loc_006ED070;  // 006ED100 jnz 0x006ED070
loc_006ED106:
    c.esi = R32(c.esp + 0x2Cu);  // 006ED106 mov esi, [esp+0x2C]
    Push(c, c.esi);  // 006ED10A push esi
    CallAt(c, R32(0x922214u), 0x006ED111);  // 006ED10B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006ED111 add esp, 0x04
    if (c.eax == 0) goto loc_006ED14F;  // 006ED116 jz 0x006ED14F
    Push(c, 0xCu);  // 006ED118 push 0x0C
    c.ebx = c.ebx + 1u;  // 006ED11A inc ebx
    CallAt(c, R32(0x922928u), 0x006ED121);  // 006ED11B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006ED121 add esp, 0x04
    if (c.eax != 0) {  // 006ED126 jz 0x006ED13A
        W32(c.eax, 0x7F5BA0u);  // 006ED128 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D6720u);  // 006ED12E mov dword ptr [eax+0x04], 0x6D6720
        W32(c.eax + 0x8u, c.esi);  // 006ED135 mov [eax+0x08], esi
        goto loc_006ED13C;  // 006ED138 jmp 0x006ED13C
    }
    c.eax = 0u;  // 006ED13A xor eax, eax
loc_006ED13C:
    Push(c, 0x0u);  // 006ED13C push 0x00
    Push(c, c.eax);  // 006ED13E push eax
    Push(c, c.esi);  // 006ED13F push esi
    Push(c, 0x0u);  // 006ED140 push 0x00
    Push(c, 0x0u);  // 006ED142 push 0x00
    Push(c, 0x0u);  // 006ED144 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006ED14C);  // 006ED146 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006ED14C add esp, 0x18
loc_006ED14F:
    c.ecx = R32(0x921FDCu);  // 006ED14F mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA1Cu);  // 006ED155 mov eax, [ecx+0xA1C]
    c.edx = 0u;  // 006ED15B xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 006ED15F setl dl
    c.eax = c.edx;  // 006ED162 mov eax, edx
    if (c.eax == 0) goto loc_006ED195;  // 006ED166 jz 0x006ED195
    goto loc_006ED170;  // 006ED168 jmp 0x006ED170
loc_006ED170:
    Push(c, 0x3DCCCCCDu);  // 006ED170 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006ED17A);  // 006ED175 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006ED17A mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA1Cu);  // 006ED17F mov eax, [eax+0xA1C]
    c.ecx = 0u;  // 006ED185 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 006ED187 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 006ED18C setl cl
    c.eax = c.ecx;  // 006ED18F mov eax, ecx
    if (c.eax != 0) goto loc_006ED170;  // 006ED193 jnz 0x006ED170
loc_006ED195:
    c.eax = R32(c.esp + 0x20u);  // 006ED195 mov eax, [esp+0x20]
    ua = c.eax;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006ED19B mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 006ED1A3 jz 0x006ED1AE
        Push(c, c.eax);  // 006ED1A5 push eax
        CallAt(c, 0x002F5E10, 0x006ED1AB);  // 006ED1A6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006ED1AB add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006ED1AE mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006ED1B2 pop edi
    c.esi = Pop(c);  // 006ED1B3 pop esi
    c.ebp = Pop(c);  // 006ED1B4 pop ebp
    W32(c.fs_base, c.ecx);  // 006ED1B5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006ED1BC pop ebx
    c.esp = c.esp + 0xCu;  // 006ED1BD add esp, 0x0C
    return Ret(c);  // 006ED1C0 ret
}

// BroLvl_mons1_StopShieldAtEndNode_WaitNotifyLoop_6F0FC0 (006F0FC0): the texts reached_end_node, stop magic bullet shield, active; calls ScrWait_NotifyName, ScrField_anim_special, Scr_HashName, Scr_Wait, ScriptString_FromText, ScriptString_Release, BroLvl_mons1_Call_6EE910; the script interface's 0x92255C, 0x9221A4, 0x922928, 0x92216C, 0x922B20, 0x922B90, 0x922558, 0x9222B4, 0x9222D0; a loop; an SEH frame
void BroLvl_mons1_StopShieldAtEndNode_WaitNotifyLoop_6F0FC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006F0FC0 push 0xFFFFFFFF
    Push(c, 0x361463u);  // 006F0FC2 push 0x361463
    c.eax = R32(c.fs_base);  // 006F0FC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F0FCD push eax
    W32(c.fs_base, c.esp);  // 006F0FCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 006F0FD5 sub esp, 0x28
    Push(c, c.esi);  // 006F0FD8 push esi
    Push(c, 0x83ABFCu);  // 006F0FD9 push 0x83ABFC
    Push(c, c.ecx);  // 006F0FDE push ecx
    c.ecx = R32(c.esp + 0x48u);  // 006F0FDF mov ecx, [esp+0x48]
    c.eax = c.esp;  // 006F0FE3 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006F0FE5 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006F0FE9 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006F0FF0);  // 006F0FEB call 0x0011E750
    c.esi = R32(c.esp + 0x4Cu);  // 006F0FF0 mov esi, [esp+0x4C]
    Push(c, 0x1u);  // 006F0FF4 push 0x01
    Push(c, c.esi);  // 006F0FF6 push esi
    CallAt(c, R32(0x92255Cu), 0x006F0FFD);  // 006F0FF7 call [0x0092255C]
    c.esp = c.esp + 0xCu;  // 006F0FFD add esp, 0x0C
    c.eax = c.esp;  // 006F1000 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006F1002 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 006F1006 mov [eax], esi
    CallAt(c, 0x00190270, 0x006F100D);  // 006F1008 call 0x00190270
    c.edx = c.esp + 0x48u;  // 006F100D lea edx, [esp+0x48]
    Push(c, 0x7F64F4u);  // 006F1011 push 0x7F64F4
    Push(c, c.edx);  // 006F1016 push edx
    W32(c.eax, 0x30BC48u);  // 006F1017 mov dword ptr [eax], 0x30BC48
    CallAt(c, 0x0011D890, 0x006F1022);  // 006F101D call 0x0011D890
    c.eax = R32(c.eax);  // 006F1022 mov eax, [eax]
    Push(c, c.eax);  // 006F1024 push eax
    Push(c, c.esi);  // 006F1025 push esi
    CallAt(c, R32(0x9221A4u), 0x006F102C);  // 006F1026 call [0x009221A4]
    Push(c, 0xCu);  // 006F102C push 0x0C
    CallAt(c, R32(0x922928u), 0x006F1034);  // 006F102E call [0x00922928]
    c.esp = c.esp + 0x18u;  // 006F1034 add esp, 0x18
    if (c.eax != 0) {  // 006F1039 jz 0x006F104D
        W32(c.eax, 0x7F5BA0u);  // 006F103B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E3860u);  // 006F1041 mov dword ptr [eax+0x04], 0x6E3860
        W32(c.eax + 0x8u, c.esi);  // 006F1048 mov [eax+0x08], esi
        goto loc_006F104F;  // 006F104B jmp 0x006F104F
    }
    c.eax = 0u;  // 006F104D xor eax, eax
loc_006F104F:
    Push(c, 0x0u);  // 006F104F push 0x00
    Push(c, c.eax);  // 006F1051 push eax
    Push(c, c.esi);  // 006F1052 push esi
    Push(c, 0x0u);  // 006F1053 push 0x00
    Push(c, 0x0u);  // 006F1055 push 0x00
    Push(c, 0x0u);  // 006F1057 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F105F);  // 006F1059 call [0x0092216C]
    Push(c, 0x3F800000u);  // 006F105F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006F1069);  // 006F1064 call 0x0011E4F0
    c.eax = c.esp + 0x3Cu;  // 006F1069 lea eax, [esp+0x3C]
    Push(c, c.esi);  // 006F106D push esi
    Push(c, c.eax);  // 006F106E push eax
    CallAt(c, R32(0x922B20u), 0x006F1075);  // 006F106F call [0x00922B20]
    c.ecx = R32(c.eax);  // 006F1075 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 006F1077 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006F107B mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 006F107E mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 006F1082 mov eax, [eax+0x08]
    Push(c, c.esi);  // 006F1085 push esi
    W32(c.esp + 0x38u, c.eax);  // 006F1086 mov [esp+0x38], eax
    CallAt(c, R32(0x922B90u), 0x006F1090);  // 006F108A call [0x00922B90]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006F1090 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EC30u));  // 006F1094 addss xmm0, [0x0083EC30]
    c.ecx = c.esp + 0x30u;  // 006F109C lea ecx, [esp+0x30]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006F10A0 movss [esp+0x6C], xmm0
    c.edx = R32(c.esp + 0x6Cu);  // 006F10A6 mov edx, [esp+0x6C]
    Push(c, c.ecx);  // 006F10AA push ecx
    Push(c, c.edx);  // 006F10AB push edx
    Push(c, c.esi);  // 006F10AC push esi
    CallAt(c, R32(0x922558u), 0x006F10B3);  // 006F10AD call [0x00922558]
    c.esp = c.esp + 0x34u;  // 006F10B3 add esp, 0x34
    goto loc_006F10C0;  // 006F10B6 jmp 0x006F10C0
loc_006F10C0:
    c.ecx = R32(0x921FDCu);  // 006F10C0 mov ecx, [0x00921FDC]
    LoadSS(c, 1, R32(c.ecx + 0x89Cu));  // 006F10C6 movss xmm1, dword ptr [ecx+0x89C]
    LoadSS(c, 0, R32(0x922EB8u));  // 006F10CE movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006F10D9 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006F1110;  // 006F10DD jp 0x006F1110
    LoadSS(c, 1, R32(c.ecx + 0x8A0u));  // 006F10DF movss xmm1, dword ptr [ecx+0x8A0]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006F10EA lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006F1110;  // 006F10EE jp 0x006F1110
    LoadSS(c, 1, R32(c.ecx + 0x8A4u));  // 006F10F0 movss xmm1, dword ptr [ecx+0x8A4]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006F10FB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006F1110;  // 006F10FF jp 0x006F1110
    Push(c, 0x3F000000u);  // 006F1101 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006F110B);  // 006F1106 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006F110B add esp, 0x04
    goto loc_006F10C0;  // 006F110E jmp 0x006F10C0
loc_006F1110:
    Push(c, 0x83AECCu);  // 006F1110 push 0x83AECC
    c.ecx = c.esp + 0x44u;  // 006F1115 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006F111E);  // 006F1119 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006F111E mov eax, [0x00921FDC]
    c.eax = c.eax + 0x89Cu;  // 006F1123 add eax, 0x89C
    c.ecx = R32(c.eax);  // 006F1128 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006F112A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006F112D mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 006F1130 mov [esp+0x14], ecx
    c.ecx = c.esp + 0x14u;  // 006F1134 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006F1138 push ecx
    W32(c.esp + 0x1Cu, c.edx);  // 006F1139 mov [esp+0x1C], edx
    Push(c, 0x2F25C88Bu);  // 006F113D push 0x2F25C88B
    c.edx = c.esp + 0x48u;  // 006F1142 lea edx, [esp+0x48]
    Push(c, c.edx);  // 006F1146 push edx
    Push(c, 0xEu);  // 006F1147 push 0x0E
    W32(c.esp + 0x44u, 0x0u);  // 006F1149 mov dword ptr [esp+0x44], 0x00
    W32(c.esp + 0x2Cu, c.eax);  // 006F1151 mov [esp+0x2C], eax
    CallAt(c, R32(0x9222B4u), 0x006F115B);  // 006F1155 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 006F115B add esp, 0x10
    c.ecx = c.esp + 0x40u;  // 006F115E lea ecx, [esp+0x40]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 006F1162 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F116F);  // 006F116A call 0x0011D640
    Push(c, 0xEu);  // 006F116F push 0x0E
    CallAt(c, R32(0x9222D0u), 0x006F1177);  // 006F1171 call [0x009222D0]
    c.eax = R32(0x921FDCu);  // 006F1177 mov eax, [0x00921FDC]
    W8(c.eax + 0x864u, uint8_t(0x1u));  // 006F117C mov byte ptr [eax+0x864], 0x01
    c.eax = R32(0x921FDCu);  // 006F1183 mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x970u)));  // 006F1188 mov cl, byte ptr [eax+0x970]
    c.esp = c.esp + 0x4u;  // 006F118E add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 006F1193 jnz 0x006F11B2
        c.edx = R32(c.eax + 0xA78u);  // 006F1195 mov edx, [eax+0xA78]
        c.ecx = 0x82F10DCBu;  // 006F119B mov ecx, 0x82F10DCB
        Push(c, c.ecx);  // 006F11A0 push ecx
        Push(c, c.ecx);  // 006F11A1 push ecx
        c.ecx = c.esp;  // 006F11A2 mov ecx, esp
        W32(c.esp + 0x4Cu, c.esp);  // 006F11A4 mov [esp+0x4C], esp
        W32(c.ecx, c.edx);  // 006F11A8 mov [ecx], edx
        CallAt(c, 0x006EE910, 0x006F11AF);  // 006F11AA call 0x006EE910
        c.esp = c.esp + 0x8u;  // 006F11AF add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 006F11B2 mov ecx, [esp+0x2C]
    W32(c.fs_base, c.ecx);  // 006F11B6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006F11BD pop esi
    c.esp = c.esp + 0x34u;  // 006F11BE add esp, 0x34
    return Ret(c);  // 006F11C1 ret
}

// BroLvl_mons1_WaitTillLoop_6F1EE0 (006F1EE0): a piece of FUN_006f1900 (+0x5E0); the texts event11_basementGuys; calls Scr_WaitTill, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x922210, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_mons1_WaitTillLoop_6F1EE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006F1EE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006F1EE6 push 0xFFFFFFFF
    Push(c, 0x361552u);  // 006F1EE8 push 0x361552
    Push(c, c.eax);  // 006F1EED push eax
    c.eax = R32(0x921FDCu);  // 006F1EEE mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 006F1EF3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006F1EFA sub esp, 0x10
    Push(c, c.ebx);  // 006F1EFD push ebx
    Push(c, c.ebp);  // 006F1EFE push ebp
    c.ebx = 0u;  // 006F1EFF xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 006F1F03 push esi
    Push(c, c.edi);  // 006F1F04 push edi
    if (ua != ub) {  // 006F1F05 jz 0x006F1F0C
        c.ecx = c.eax + 0x4u;  // 006F1F07 lea ecx, [eax+0x04]
        goto loc_006F1F0E;  // 006F1F0A jmp 0x006F1F0E
    }
    c.ecx = 0u;  // 006F1F0C xor ecx, ecx
loc_006F1F0E:
    c.eax = 0xDEB2EFE3u;  // 006F1F0E mov eax, 0xDEB2EFE3
    Push(c, c.eax);  // 006F1F13 push eax
    Push(c, c.ecx);  // 006F1F14 push ecx
    c.ecx = R32(c.ecx);  // 006F1F15 mov ecx, [ecx]
    c.eax = c.esp;  // 006F1F17 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006F1F19 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006F1F1D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006F1F24);  // 006F1F1F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006F1F24 add esp, 0x08
    W32(c.esp + 0x14u, c.ebx);  // 006F1F27 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 006F1F2B mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006F1F2F mov [esp+0x1C], ebx
    Push(c, 0x81B30Cu);  // 006F1F33 push 0x81B30C
    c.ecx = c.esp + 0x14u;  // 006F1F38 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebx);  // 006F1F3C mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x006F1F45);  // 006F1F40 call 0x0011EB50
    Push(c, c.ebx);  // 006F1F45 push ebx
    c.edx = c.esp + 0x18u;  // 006F1F46 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006F1F4A push edx
    c.eax = 0x2D36ED4Eu;  // 006F1F4B mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006F1F50 push eax
    c.eax = c.esp + 0x1Cu;  // 006F1F51 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006F1F55 push eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 006F1F56 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x006F1F60);  // 006F1F5B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006F1F60 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006F1F63 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 006F1F67 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x006F1F70);  // 006F1F6B call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 006F1F70 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 006F1F74 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006F1F78 setnle al
    if (c.eax == c.ebx) goto loc_006F2049;  // 006F1F7D jz 0x006F2049
    c.ebp = 0u;  // 006F1F83 xor ebp, ebp
    c.esi = 0x1u;  // 006F1F85 mov esi, 0x01
    c.ebx = c.ebx;  // 006F1F8A lea ebx, [ebx]
loc_006F1F90:
    c.edi = c.esi - 0x1u;  // 006F1F90 lea edi, [esi-0x01]
    if (c.edi < c.ecx) {  // 006F1F95 jnb 0x006F1FA0
        c.ecx = R32(c.esp + 0x14u);  // 006F1F97 mov ecx, [esp+0x14]
        c.eax = c.ecx + c.ebp * 1;  // 006F1F9B lea eax, [ecx+ebp*1]
        goto loc_006F1FB4;  // 006F1F9E jmp 0x006F1FB4
    }
    c.edx = c.esi + 0x3u;  // 006F1FA0 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006F1FA3 push edx
    Push(c, c.esi);  // 006F1FA4 push esi
    c.ecx = c.esp + 0x1Cu;  // 006F1FA5 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006F1FAE);  // 006F1FA9 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 006F1FAE mov eax, [esp+0x14]
    c.eax = c.eax + c.ebp;  // 006F1FB2 add eax, ebp
loc_006F1FB4:
    c.eax = R32(c.eax);  // 006F1FB4 mov eax, [eax]
    Push(c, c.eax);  // 006F1FB6 push eax
    CallAt(c, R32(0x922210u), 0x006F1FBD);  // 006F1FB7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006F1FBD add esp, 0x04
    if (c.eax == 0) goto loc_006F202F;  // 006F1FC2 jz 0x006F202F
    ua = c.edi; ub = R32(c.esp + 0x1Cu);
    c.xmm[0] = X86Xmm{};  // 006F1FC8 xorps xmm0, xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006F1FCB movss [esp+0x10], xmm0
    if (ua < ub) {  // 006F1FD1 jnb 0x006F1FDC
        c.ecx = R32(c.esp + 0x14u);  // 006F1FD3 mov ecx, [esp+0x14]
        c.eax = c.ecx + c.ebp * 1;  // 006F1FD7 lea eax, [ecx+ebp*1]
        goto loc_006F1FF0;  // 006F1FDA jmp 0x006F1FF0
    }
    c.edx = c.esi + 0x3u;  // 006F1FDC lea edx, [esi+0x03]
    Push(c, c.edx);  // 006F1FDF push edx
    Push(c, c.esi);  // 006F1FE0 push esi
    c.ecx = c.esp + 0x1Cu;  // 006F1FE1 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006F1FEA);  // 006F1FE5 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 006F1FEA mov eax, [esp+0x14]
    c.eax = c.eax + c.ebp;  // 006F1FEE add eax, ebp
loc_006F1FF0:
    c.edi = R32(c.eax);  // 006F1FF0 mov edi, [eax]
    Push(c, 0x14u);  // 006F1FF2 push 0x14
    CallAt(c, R32(0x922928u), 0x006F1FFA);  // 006F1FF4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006F1FFA add esp, 0x04
    if (c.eax != c.ebx) {  // 006F1FFF jz 0x006F201E
        c.ecx = R32(c.esp + 0x10u);  // 006F2001 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F8FA0u);  // 006F2005 mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x4u, 0x6ED1D0u);  // 006F200B mov dword ptr [eax+0x04], 0x6ED1D0
        W32(c.eax + 0x8u, c.edi);  // 006F2012 mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 006F2015 mov byte ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, c.ecx);  // 006F2019 mov [eax+0x10], ecx
        goto loc_006F2020;  // 006F201C jmp 0x006F2020
    }
    c.eax = 0u;  // 006F201E xor eax, eax
loc_006F2020:
    Push(c, c.ebx);  // 006F2020 push ebx
    Push(c, c.eax);  // 006F2021 push eax
    Push(c, c.edi);  // 006F2022 push edi
    Push(c, c.ebx);  // 006F2023 push ebx
    Push(c, c.ebx);  // 006F2024 push ebx
    Push(c, c.ebx);  // 006F2025 push ebx
    CallAt(c, R32(0x92216Cu), 0x006F202C);  // 006F2026 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006F202C add esp, 0x18
loc_006F202F:
    c.ecx = R32(c.esp + 0x1Cu);  // 006F202F mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 006F2033 inc esi
    c.eax = 0u;  // 006F2034 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 006F2036 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 006F2039 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006F203E setl al
    if (c.eax != c.ebx) goto loc_006F1F90;  // 006F2043 jnz 0x006F1F90
loc_006F2049:
    c.eax = R32(c.esp + 0x14u);  // 006F2049 mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006F204F mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 006F2057 jz 0x006F2062
        Push(c, c.eax);  // 006F2059 push eax
        CallAt(c, 0x002F5E10, 0x006F205F);  // 006F205A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F205F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 006F2062 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 006F2066 pop edi
    c.esi = Pop(c);  // 006F2067 pop esi
    c.ebp = Pop(c);  // 006F2068 pop ebp
    W32(c.fs_base, c.ecx);  // 006F2069 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F2070 pop ebx
    c.esp = c.esp + 0x1Cu;  // 006F2071 add esp, 0x1C
    return Ret(c);  // 006F2074 ret
}

// BroLvl_mons1_Event11Shutters_WaitTill_6F8C80 (006F8C80): the texts event11_shutters_trigger, fence_kick, event11_shutters_left, event11_shutters_right; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x9221C4, 0x9227B0, 0x9221DC, 0x922928, 0x92216C; an SEH frame
void BroLvl_mons1_Event11Shutters_WaitTill_6F8C80(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006F8C80 push 0xFFFFFFFF
    Push(c, 0x361CE7u);  // 006F8C82 push 0x361CE7
    c.eax = R32(c.fs_base);  // 006F8C87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F8C8D push eax
    W32(c.fs_base, c.esp);  // 006F8C8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006F8C95 sub esp, 0x08
    Push(c, c.esi);  // 006F8C98 push esi
    Push(c, c.edi);  // 006F8C99 push edi
    Push(c, 0x81BA6Cu);  // 006F8C9A push 0x81BA6C
    c.ecx = c.esp + 0x10u;  // 006F8C9F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006F8CA8);  // 006F8CA3 call 0x0011EB50
    Push(c, 0x0u);  // 006F8CA8 push 0x00
    Push(c, 0x0u);  // 006F8CAA push 0x00
    Push(c, 0x0u);  // 006F8CAC push 0x00
    c.eax = c.esp + 0x18u;  // 006F8CAE lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006F8CB2 push 0xD786B4C
    Push(c, c.eax);  // 006F8CB7 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006F8CB8 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006F8CC6);  // 006F8CC0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006F8CC6 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006F8CC9 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 006F8CCD mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006F8CCF mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F8CDC);  // 006F8CD7 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 006F8CDC mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006F8CE1 push eax
    Push(c, c.ecx);  // 006F8CE2 push ecx
    c.eax = c.esp;  // 006F8CE3 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006F8CE5 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 006F8CE9 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006F8CF0);  // 006F8CEB call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006F8CF0 add esp, 0x08
    Push(c, 0x81BA60u);  // 006F8CF3 push 0x81BA60
    c.ecx = c.esp + 0xCu;  // 006F8CF8 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006F8D01);  // 006F8CFC call 0x0011EB50
    Push(c, 0x81BA48u);  // 006F8D01 push 0x81BA48
    c.ecx = c.esp + 0x10u;  // 006F8D06 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, 0x1u);  // 006F8D0A mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011EB50, 0x006F8D17);  // 006F8D12 call 0x0011EB50
    Push(c, 0x0u);  // 006F8D17 push 0x00
    Push(c, 0x0u);  // 006F8D19 push 0x00
    Push(c, 0x0u);  // 006F8D1B push 0x00
    c.ecx = c.esp + 0x18u;  // 006F8D1D lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006F8D21 push 0xD786B4C
    Push(c, c.ecx);  // 006F8D26 push ecx
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 006F8D27 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006F8D32);  // 006F8D2C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006F8D32 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006F8D35 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 006F8D39 mov esi, eax
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 006F8D3B mov byte ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D640, 0x006F8D45);  // 006F8D40 call 0x0011D640
    Push(c, 0x81BA30u);  // 006F8D45 push 0x81BA30
    c.ecx = c.esp + 0x10u;  // 006F8D4A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006F8D53);  // 006F8D4E call 0x0011EB50
    Push(c, 0x0u);  // 006F8D53 push 0x00
    Push(c, 0x0u);  // 006F8D55 push 0x00
    Push(c, 0x0u);  // 006F8D57 push 0x00
    c.edx = c.esp + 0x18u;  // 006F8D59 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006F8D5D push 0xD786B4C
    Push(c, c.edx);  // 006F8D62 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 006F8D63 mov byte ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9221C4u), 0x006F8D6E);  // 006F8D68 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006F8D6E add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006F8D71 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 006F8D75 mov edi, eax
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 006F8D77 mov byte ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D640, 0x006F8D81);  // 006F8D7C call 0x0011D640
    Push(c, 0x0u);  // 006F8D81 push 0x00
    Push(c, 0x0u);  // 006F8D83 push 0x00
    Push(c, 0x3ECCCCCDu);  // 006F8D85 push 0x3ECCCCCD
    Push(c, 0xC2F00000u);  // 006F8D8A push 0xC2F00000
    Push(c, c.esi);  // 006F8D8F push esi
    CallAt(c, R32(0x9227B0u), 0x006F8D96);  // 006F8D90 call [0x009227B0]
    Push(c, 0x0u);  // 006F8D96 push 0x00
    Push(c, 0x0u);  // 006F8D98 push 0x00
    Push(c, 0x0u);  // 006F8D9A push 0x00
    c.eax = c.esp + 0x28u;  // 006F8D9C lea eax, [esp+0x28]
    Push(c, c.eax);  // 006F8DA0 push eax
    Push(c, c.esi);  // 006F8DA1 push esi
    CallAt(c, R32(0x9221DCu), 0x006F8DA8);  // 006F8DA2 call [0x009221DC]
    Push(c, 0x3E800000u);  // 006F8DA8 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006F8DB2);  // 006F8DAD call 0x0011E4F0
    Push(c, 0x0u);  // 006F8DB2 push 0x00
    Push(c, 0x0u);  // 006F8DB4 push 0x00
    Push(c, 0x3ECCCCCDu);  // 006F8DB6 push 0x3ECCCCCD
    Push(c, 0x42F00000u);  // 006F8DBB push 0x42F00000
    Push(c, c.edi);  // 006F8DC0 push edi
    CallAt(c, R32(0x9227B0u), 0x006F8DC7);  // 006F8DC1 call [0x009227B0]
    c.esp = c.esp + 0x40u;  // 006F8DC7 add esp, 0x40
    Push(c, 0x0u);  // 006F8DCA push 0x00
    Push(c, 0x0u);  // 006F8DCC push 0x00
    Push(c, 0x0u);  // 006F8DCE push 0x00
    c.ecx = c.esp + 0x14u;  // 006F8DD0 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006F8DD4 push ecx
    Push(c, c.edi);  // 006F8DD5 push edi
    CallAt(c, R32(0x9221DCu), 0x006F8DDC);  // 006F8DD6 call [0x009221DC]
    c.eax = R32(0x921FDCu);  // 006F8DDC mov eax, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 006F8DE1 add esp, 0x14
    if (c.eax != 0) {  // 006F8DE6 jz 0x006F8DED
        c.eax = c.eax + 0x4u;  // 006F8DE8 add eax, 0x04
        goto loc_006F8DEF;  // 006F8DEB jmp 0x006F8DEF
    }
    c.eax = 0u;  // 006F8DED xor eax, eax
loc_006F8DEF:
    c.esi = R32(c.eax);  // 006F8DEF mov esi, [eax]
    Push(c, 0xCu);  // 006F8DF1 push 0x0C
    CallAt(c, R32(0x922928u), 0x006F8DF9);  // 006F8DF3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006F8DF9 add esp, 0x04
    if (c.eax != 0) {  // 006F8DFE jz 0x006F8E12
        W32(c.eax, 0x7F5BA0u);  // 006F8E00 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F1D10u);  // 006F8E06 mov dword ptr [eax+0x04], 0x6F1D10
        W32(c.eax + 0x8u, c.esi);  // 006F8E0D mov [eax+0x08], esi
        goto loc_006F8E14;  // 006F8E10 jmp 0x006F8E14
    }
    c.eax = 0u;  // 006F8E12 xor eax, eax
loc_006F8E14:
    Push(c, 0x0u);  // 006F8E14 push 0x00
    Push(c, c.eax);  // 006F8E16 push eax
    Push(c, c.esi);  // 006F8E17 push esi
    Push(c, 0x0u);  // 006F8E18 push 0x00
    Push(c, 0x0u);  // 006F8E1A push 0x00
    Push(c, 0x0u);  // 006F8E1C push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F8E24);  // 006F8E1E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006F8E24 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 006F8E27 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006F8E2B mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F8E38);  // 006F8E33 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006F8E38 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006F8E3C pop edi
    W32(c.fs_base, c.ecx);  // 006F8E3D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006F8E44 pop esi
    c.esp = c.esp + 0x14u;  // 006F8E45 add esp, 0x14
    return Ret(c);  // 006F8E48 ret
}

// BroLvl_mons1_JesseNodes_WaitNotify_735750 (00735750): the texts targetname, jesse17, jesse18, jesse14, reached_wait_node; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName; the script interface's 0x9221D0, 0x922888, 0x922884, 0x922928, 0x92216C; an SEH frame
void BroLvl_mons1_JesseNodes_WaitNotify_735750(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00735750 push 0xFFFFFFFF
    Push(c, 0x364D8Cu);  // 00735752 push 0x364D8C
    c.eax = R32(c.fs_base);  // 00735757 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073575D push eax
    W32(c.fs_base, c.esp);  // 0073575E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00735765 sub esp, 0x14
    Push(c, c.ebx);  // 00735768 push ebx
    Push(c, c.esi);  // 00735769 push esi
    Push(c, 0x82DDA8u);  // 0073576A push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0073576F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00735778);  // 00735773 call 0x0011EB50
    Push(c, 0x81DB40u);  // 00735778 push 0x81DB40
    c.ecx = c.esp + 0xCu;  // 0073577D lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, 0x0u);  // 00735781 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EB50, 0x0073578E);  // 00735789 call 0x0011EB50
    Push(c, 0x0u);  // 0073578E push 0x00
    Push(c, 0x0u);  // 00735790 push 0x00
    c.eax = c.esp + 0x14u;  // 00735792 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00735796 push eax
    c.ecx = c.esp + 0x14u;  // 00735797 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0073579B push ecx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0073579C mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221D0u), 0x007357A7);  // 007357A1 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 007357A7 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 007357AA lea ecx, [esp+0x08]
    W32(c.esp + 0x10u, c.eax);  // 007357AE mov [esp+0x10], eax
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 007357B2 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x007357BC);  // 007357B7 call 0x0011D640
    c.esi = c.esi | 0xFFFFFFFFu;  // 007357BC or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0xCu;  // 007357BF lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.esi);  // 007357C3 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x007357CC);  // 007357C7 call 0x0011D640
    Push(c, 0x82DDA8u);  // 007357CC push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 007357D1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007357DA);  // 007357D5 call 0x0011EB50
    c.ebx = 0x2u;  // 007357DA mov ebx, 0x02
    Push(c, 0x81DB38u);  // 007357DF push 0x81DB38
    c.ecx = c.esp + 0x10u;  // 007357E4 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebx);  // 007357E8 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x007357F1);  // 007357EC call 0x0011EB50
    Push(c, 0x0u);  // 007357F1 push 0x00
    Push(c, 0x0u);  // 007357F3 push 0x00
    c.edx = c.esp + 0x10u;  // 007357F5 lea edx, [esp+0x10]
    Push(c, c.edx);  // 007357F9 push edx
    c.eax = c.esp + 0x18u;  // 007357FA lea eax, [esp+0x18]
    Push(c, c.eax);  // 007357FE push eax
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 007357FF mov byte ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221D0u), 0x0073580A);  // 00735804 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0073580A add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0073580D lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.eax);  // 00735811 mov [esp+0x18], eax
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00735815 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0073581E);  // 00735819 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0073581E lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 00735822 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0073582B);  // 00735826 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0073582B push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 00735830 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00735839);  // 00735834 call 0x0011EB50
    c.ebx = 0x4u;  // 00735839 mov ebx, 0x04
    Push(c, 0x81DB30u);  // 0073583E push 0x81DB30
    c.ecx = c.esp + 0x10u;  // 00735843 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebx);  // 00735847 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x00735850);  // 0073584B call 0x0011EB50
    Push(c, 0x0u);  // 00735850 push 0x00
    Push(c, 0x0u);  // 00735852 push 0x00
    c.ecx = c.esp + 0x10u;  // 00735854 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00735858 push ecx
    c.edx = c.esp + 0x18u;  // 00735859 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0073585D push edx
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 0073585E mov byte ptr [esp+0x34], 0x05
    CallAt(c, R32(0x9221D0u), 0x00735869);  // 00735863 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00735869 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0073586C lea ecx, [esp+0x0C]
    W32(c.esp + 0x14u, c.eax);  // 00735870 mov [esp+0x14], eax
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00735874 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0073587D);  // 00735878 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0073587D lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.esi);  // 00735881 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0073588A);  // 00735885 call 0x0011D640
    c.eax = c.esp + 0x10u;  // 0073588A lea eax, [esp+0x10]
    c.esi = R32(c.esp + 0x2Cu);  // 0073588E mov esi, [esp+0x2C]
    Push(c, c.eax);  // 00735892 push eax
    Push(c, c.esi);  // 00735893 push esi
    CallAt(c, R32(0x922888u), 0x0073589A);  // 00735894 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 0073589A add esp, 0x08
    Push(c, 0x83ABE8u);  // 0073589D push 0x83ABE8
    Push(c, c.ecx);  // 007358A2 push ecx
    c.eax = c.esp;  // 007358A3 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 007358A5 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 007358A9 mov [eax], esi
    CallAt(c, 0x0011E750, 0x007358B0);  // 007358AB call 0x0011E750
    c.ecx = c.esp + 0x1Cu;  // 007358B0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007358B4 push ecx
    c.edx = c.esp + 0x24u;  // 007358B5 lea edx, [esp+0x24]
    Push(c, c.edx);  // 007358B9 push edx
    Push(c, c.esi);  // 007358BA push esi
    CallAt(c, R32(0x922884u), 0x007358C1);  // 007358BB call [0x00922884]
    SetLow8(c.ebx, uint32_t(R8(0x922ED0u)));  // 007358C1 mov bl, byte ptr [0x00922ED0]
    Push(c, 0x10u);  // 007358C7 push 0x10
    CallAt(c, R32(0x922928u), 0x007358CF);  // 007358C9 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 007358CF add esp, 0x18
    if (c.eax != 0) {  // 007358D4 jz 0x007358EB
        W32(c.eax, 0x7F4ADCu);  // 007358D6 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x732A80u);  // 007358DC mov dword ptr [eax+0x04], 0x732A80
        W32(c.eax + 0x8u, c.esi);  // 007358E3 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 007358E6 mov byte ptr [eax+0x0C], bl
        goto loc_007358ED;  // 007358E9 jmp 0x007358ED
    }
    c.eax = 0u;  // 007358EB xor eax, eax
loc_007358ED:
    Push(c, 0x0u);  // 007358ED push 0x00
    Push(c, c.eax);  // 007358EF push eax
    Push(c, c.esi);  // 007358F0 push esi
    Push(c, 0x0u);  // 007358F1 push 0x00
    Push(c, 0x0u);  // 007358F3 push 0x00
    Push(c, 0x0u);  // 007358F5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007358FD);  // 007358F7 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 007358FD mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00735901 add esp, 0x18
    c.esi = Pop(c);  // 00735904 pop esi
    W32(c.fs_base, c.ecx);  // 00735905 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0073590C pop ebx
    c.esp = c.esp + 0x20u;  // 0073590D add esp, 0x20
    return Ret(c);  // 00735910 ret
}

// BroLvl_mons1_WaitTill_6E2EB0 (006E2EB0): the texts fake_target; calls Scr_WaitTill, ScrField_2E267BEB_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2C28, ScrField_2E267BEB_TUNISIA, ScriptString_Equals, ScriptString_Release, ScrField_7B6F1CB4_TUNISIA; the script interface's 0x922188; an SEH frame (the same code as BroLvl_tunisia_WaitTill_4BE880, 0x004BE880, of TUNISIA)
void BroLvl_mons1_WaitTill_6E2EB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006E2EB0 push 0xFFFFFFFF
    Push(c, 0x360683u);  // 006E2EB2 push 0x360683
    c.eax = R32(c.fs_base);  // 006E2EB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E2EBD push eax
    W32(c.fs_base, c.esp);  // 006E2EBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006E2EC5 sub esp, 0x0C
    Push(c, c.ebx);  // 006E2EC8 push ebx
    Push(c, c.esi);  // 006E2EC9 push esi
    Push(c, c.edi);  // 006E2ECA push edi
    W32(c.esp + 0xCu, 0x0u);  // 006E2ECB mov dword ptr [esp+0x0C], 0x00
    c.edi = R32(c.esp + 0x28u);  // 006E2ED3 mov edi, [esp+0x28]
    Push(c, 0x2F9D0580u);  // 006E2ED7 push 0x2F9D0580
    Push(c, c.edi);  // 006E2EDC push edi
    CallAt(c, R32(0x922188u), 0x006E2EE3);  // 006E2EDD call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006E2EE3 add esp, 0x08
    c.eax = 0x3D70A110u;  // 006E2EE6 mov eax, 0x3D70A110
    Push(c, c.eax);  // 006E2EEB push eax
    Push(c, c.ecx);  // 006E2EEC push ecx
    c.eax = c.esp;  // 006E2EED mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006E2EEF mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 006E2EF3 mov [eax], edi
    CallAt(c, 0x0011E570, 0x006E2EFA);  // 006E2EF5 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 006E2EFA add esp, 0x04
    c.eax = c.esp;  // 006E2EFD mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006E2EFF mov [esp+0x2C], esp
    c.esi = c.esp + 0x2Cu;  // 006E2F03 lea esi, [esp+0x2C]
    W32(c.eax, c.edi);  // 006E2F07 mov [eax], edi
    CallAt(c, 0x006E04F0, 0x006E2F0E);  // 006E2F09 call 0x006E04F0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006E2F0E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006E2F10 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_006E301A;  // 006E2F15 jz 0x006E301A
    c.eax = c.esp + 0x14u;  // 006E2F1B lea eax, [esp+0x14]
    Push(c, c.eax);  // 006E2F1F push eax
    Push(c, c.edi);  // 006E2F20 push edi
    CallAt(c, 0x0011DB20, 0x006E2F26);  // 006E2F21 call 0x0011DB20
    c.esi = c.eax;  // 006E2F26 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E2F28 add esp, 0x04
    if (c.esi == 0) {  // 006E2F2D jnz 0x006E2F34
        c.esi = 0x922E94u;  // 006E2F2F mov esi, 0x922E94
    }
    Push(c, 0x2E267BEBu);  // 006E2F34 push 0x2E267BEB
    c.ecx = c.esi;  // 006E2F39 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E2F40);  // 006E2F3B call 0x0011DB70
    if (c.eax == 0) {  // 006E2F42 jnz 0x006E2F51
        Push(c, c.eax);  // 006E2F44 push eax
        Push(c, 0x2E267BEBu);  // 006E2F45 push 0x2E267BEB
        c.ecx = c.esi;  // 006E2F4A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E2F51);  // 006E2F4C call 0x0011EA10
    }
    c.ecx = c.eax;  // 006E2F51 mov ecx, eax
    CallAt(c, 0x0011A0D0, 0x006E2F58);  // 006E2F53 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ebx = 0x1u;  // 006E2F5B mov ebx, 0x01
    W32(c.esp + 0x20u, 0x0u);  // 006E2F60 mov dword ptr [esp+0x20], 0x00
    W32(c.esp + 0xCu, c.ebx);  // 006E2F68 mov [esp+0x0C], ebx
    if (ua != ub) {  // 006E2F6C jz 0x006E2FAF
        c.ecx = c.esp + 0x10u;  // 006E2F6E lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 006E2F72 push ecx
        Push(c, c.ecx);  // 006E2F73 push ecx
        c.eax = c.esp;  // 006E2F74 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 006E2F76 mov [esp+0x30], esp
        W32(c.eax, c.edi);  // 006E2F7A mov [eax], edi
        CallAt(c, 0x006E04A0, 0x006E2F81);  // 006E2F7C call 0x006E04A0
        c.esp = c.esp + 0x4u;  // 006E2F81 add esp, 0x04
        c.ecx = c.eax;  // 006E2F84 mov ecx, eax
        CallAt(c, 0x0011A0D0, 0x006E2F8B);  // 006E2F86 call 0x0011A0D0
        W32(c.esp + 0x20u, c.ebx);  // 006E2F8B mov [esp+0x20], ebx
        Push(c, 0x7F7958u);  // 006E2F8F push 0x7F7958
        c.ebx = 0x3u;  // 006E2F94 mov ebx, 0x03
        Push(c, c.eax);  // 006E2F99 push eax
        W32(c.esp + 0x14u, c.ebx);  // 006E2F9A mov [esp+0x14], ebx
        CallAt(c, 0x0011D7C0, 0x006E2FA3);  // 006E2F9E call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 006E2FA3 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x28u, uint8_t(0x1u));  // 006E2FA8 mov byte ptr [esp+0x28], 0x01
        if (ua == 0) goto loc_006E2FB4;  // 006E2FAD jz 0x006E2FB4
    }
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 006E2FAF mov byte ptr [esp+0x28], 0x00
loc_006E2FB4:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x20u, 0x0u);  // 006E2FB7 mov dword ptr [esp+0x20], 0x00
    if ((ua & ub) != 0) {  // 006E2FBF jz 0x006E2FD1
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 006E2FC1 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x10u;  // 006E2FC4 lea ecx, [esp+0x10]
        W32(c.esp + 0xCu, c.ebx);  // 006E2FC8 mov [esp+0x0C], ebx
        CallAt(c, 0x0011D640, 0x006E2FD1);  // 006E2FCC call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006E2FD4 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if ((ua & ub) != 0) {  // 006E2FDC jz 0x006E2FE7
        c.ecx = c.esp + 0x14u;  // 006E2FDE lea ecx, [esp+0x14]
        CallAt(c, 0x0011D640, 0x006E2FE7);  // 006E2FE2 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x28u)));  // 006E2FE7 mov al, byte ptr [esp+0x28]
    if ((c.eax & 0xFF) != 0) {  // 006E2FED jz 0x006E3006
        c.eax = 0x36CA8C2Cu;  // 006E2FEF mov eax, 0x36CA8C2C
        Push(c, c.eax);  // 006E2FF4 push eax
        Push(c, c.ecx);  // 006E2FF5 push ecx
        c.eax = c.esp;  // 006E2FF6 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 006E2FF8 mov [esp+0x30], esp
        W32(c.eax, c.edi);  // 006E2FFC mov [eax], edi
        CallAt(c, 0x0011E570, 0x006E3003);  // 006E2FFE call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006E3003 add esp, 0x08
    }
    Push(c, c.ecx);  // 006E3006 push ecx
    c.eax = c.esp;  // 006E3007 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006E3009 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 006E300D mov [eax], edi
    CallAt(c, 0x006E07F0, 0x006E3014);  // 006E300F call 0x006E07F0
    c.esp = c.esp + 0x4u;  // 006E3014 add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 006E3017 mov byte ptr [eax], 0x01
loc_006E301A:
    c.ecx = R32(c.esp + 0x18u);  // 006E301A mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 006E301E pop edi
    c.esi = Pop(c);  // 006E301F pop esi
    W32(c.fs_base, c.ecx);  // 006E3020 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006E3027 pop ebx
    c.esp = c.esp + 0x18u;  // 006E3028 add esp, 0x18
    return Ret(c);  // 006E302B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D3100) { decomp::BroLvl_mons1_StukaBombDrop_WaitNotify_6D3100(ctx); }
DECOMP_FUNC(006D63A0) { decomp::BroLvl_mons1_Wait_6D63A0(ctx); }
DECOMP_FUNC(006DC570) { decomp::BroLvl_mons1_Wait_6DC570(ctx); }
DECOMP_FUNC(006DDAE0) { decomp::BroLvl_mons1_EnemySpottedLines_Wait_6DDAE0(ctx); }
DECOMP_FUNC(006E51C0) { decomp::BroLvl_mons1_Wait_6E51C0(ctx); }
DECOMP_FUNC(006E5E40) { decomp::BroLvl_mons1_Event1Drones_WaitLoop_6E5E40(ctx); }
DECOMP_FUNC(006ED030) { decomp::BroLvl_mons1_WaitLoop_6ED030(ctx); }
DECOMP_FUNC(006F0FC0) { decomp::BroLvl_mons1_StopShieldAtEndNode_WaitNotifyLoop_6F0FC0(ctx); }
DECOMP_FUNC(006F1EE0) { decomp::BroLvl_mons1_WaitTillLoop_6F1EE0(ctx); }
DECOMP_FUNC(006F8C80) { decomp::BroLvl_mons1_Event11Shutters_WaitTill_6F8C80(ctx); }
DECOMP_FUNC(00735750) { decomp::BroLvl_mons1_JesseNodes_WaitNotify_735750(ctx); }
DECOMP_FUNC(006E2EB0) { decomp::BroLvl_mons1_WaitTill_6E2EB0(ctx); }
