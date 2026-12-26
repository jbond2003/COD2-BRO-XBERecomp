// script / BUCHHOLZ mission section, agent 1 round 78: buchholz level script functions (one per code shape; the functions of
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

// BroLvl_buchholz_WaitTill_764C30 (00764C30): the texts script_origin; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroLvl_buchholz_WaitOnObject_761990, Scr_Wait; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x922794, 0x92250C, 0x922540; an SEH frame
void BroLvl_buchholz_WaitTill_764C30(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00764C30 push 0xFFFFFFFF
    Push(c, 0x367CC2u);  // 00764C32 push 0x367CC2
    c.eax = R32(c.fs_base);  // 00764C37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00764C3D push eax
    W32(c.fs_base, c.esp);  // 00764C3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 00764C45 sub esp, 0x44
    c.eax = R32(c.esp + 0x70u);  // 00764C48 mov eax, [esp+0x70]
    c.eax = c.eax + 1u;  // 00764C4C inc eax
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00764C4D cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x6Cu));  // 00764C51 mulss xmm0, [esp+0x6C]
    W32(c.esp, c.xmm[0].u[0]);  // 00764C57 movss [esp], xmm0
    Push(c, c.esi);  // 00764C5C push esi
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00764C5D cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x6Cu));  // 00764C61 mulss xmm0, [esp+0x6C]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00764C67 movss [esp+0x08], xmm0
    Push(c, c.edi);  // 00764C6D push edi
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00764C6E cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x6Cu));  // 00764C72 mulss xmm0, [esp+0x6C]
    Push(c, 0x83AB88u);  // 00764C78 push 0x83AB88
    c.ecx = c.esp + 0x7Cu;  // 00764C7D lea ecx, [esp+0x7C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00764C81 movss [esp+0x20], xmm0
    CallAt(c, 0x0011EB50, 0x00764C8C);  // 00764C87 call 0x0011EB50
    c.edi = R32(c.esp + 0x5Cu);  // 00764C8C mov edi, [esp+0x5C]
    c.eax = c.esp + 0x34u;  // 00764C90 lea eax, [esp+0x34]
    Push(c, c.edi);  // 00764C94 push edi
    Push(c, c.eax);  // 00764C95 push eax
    W32(c.esp + 0x5Cu, 0x0u);  // 00764C96 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x922B20u), 0x00764CA4);  // 00764C9E call [0x00922B20]
    c.ecx = R32(c.eax);  // 00764CA4 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 00764CA6 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 00764CAA mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 00764CAD mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 00764CB1 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00764CB4 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00764CB6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00764CBA push ecx
    c.edx = c.esp + 0x88u;  // 00764CBB lea edx, [esp+0x88]
    Push(c, c.edx);  // 00764CC2 push edx
    W32(c.esp + 0x2Cu, c.eax);  // 00764CC3 mov [esp+0x2C], eax
    CallAt(c, R32(0x9222F0u), 0x00764CCD);  // 00764CC7 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00764CCD add esp, 0x14
    c.ecx = c.esp + 0x78u;  // 00764CD0 lea ecx, [esp+0x78]
    c.esi = c.eax;  // 00764CD4 mov esi, eax
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00764CD6 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00764CE3);  // 00764CDE call 0x0011D640
    Push(c, c.esi);  // 00764CE3 push esi
    Push(c, c.edi);  // 00764CE4 push edi
    CallAt(c, R32(0x9224FCu), 0x00764CEB);  // 00764CE5 call [0x009224FC]
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 00764CEB movss xmm0, dword ptr [esp+0x70]
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 00764CF1 movss xmm1, dword ptr [esp+0x6C]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 00764CF7 movss xmm2, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 00764CFD addss xmm0, [esp+0x10]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x14u));  // 00764D03 addss xmm1, [esp+0x14]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x68u));  // 00764D09 addss xmm2, [esp+0x68]
    Push(c, 0x0u);  // 00764D0F push 0x00
    Push(c, 0x0u);  // 00764D11 push 0x00
    Push(c, 0x3F000000u);  // 00764D13 push 0x3F000000
    c.eax = c.esp + 0x74u;  // 00764D18 lea eax, [esp+0x74]
    Push(c, c.eax);  // 00764D1C push eax
    Push(c, c.esi);  // 00764D1D push esi
    W32(c.esp + 0x7Cu, c.xmm[2].u[0]);  // 00764D1E movss [esp+0x7C], xmm2
    W32(c.esp + 0x80u, c.xmm[1].u[0]);  // 00764D24 movss [esp+0x80], xmm1
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00764D2D movss [esp+0x84], xmm0
    CallAt(c, R32(0x922794u), 0x00764D3C);  // 00764D36 call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 00764D3C add esp, 0x1C
    c.eax = 0x2A63B2D6u;  // 00764D3F mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 00764D44 push eax
    Push(c, c.ecx);  // 00764D45 push ecx
    c.eax = c.esp;  // 00764D46 mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 00764D48 mov [esp+0x80], esp
    W32(c.eax, c.esi);  // 00764D4F mov [eax], esi
    CallAt(c, 0x0011E570, 0x00764D56);  // 00764D51 call 0x0011E570
    c.ecx = c.esp + 0x48u;  // 00764D56 lea ecx, [esp+0x48]
    Push(c, c.esi);  // 00764D5A push esi
    Push(c, c.ecx);  // 00764D5B push ecx
    CallAt(c, R32(0x922B20u), 0x00764D62);  // 00764D5C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00764D62 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00764D64 add esp, 0x04
    c.edx = c.esp;  // 00764D67 mov edx, esp
    W32(c.edx, c.ecx);  // 00764D69 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00764D6B mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00764D6E mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 00764D71 mov [edx+0x04], ecx
    c.ecx = c.esp + 0x34u;  // 00764D74 lea ecx, [esp+0x34]
    W32(c.edx + 0x8u, c.eax);  // 00764D78 mov [edx+0x08], eax
    Push(c, c.ecx);  // 00764D7B push ecx
    CallAt(c, 0x00761990, 0x00764D81);  // 00764D7C call 0x00761990
    Push(c, 0x0u);  // 00764D81 push 0x00
    Push(c, 0x0u);  // 00764D83 push 0x00
    Push(c, 0x3F000000u);  // 00764D85 push 0x3F000000
    c.edx = c.esp + 0x44u;  // 00764D8A lea edx, [esp+0x44]
    Push(c, c.edx);  // 00764D8E push edx
    Push(c, c.esi);  // 00764D8F push esi
    CallAt(c, R32(0x922794u), 0x00764D96);  // 00764D90 call [0x00922794]
    c.esp = c.esp + 0x24u;  // 00764D96 add esp, 0x24
    c.eax = 0x2A63B2D6u;  // 00764D99 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 00764D9E push eax
    Push(c, c.ecx);  // 00764D9F push ecx
    c.eax = c.esp;  // 00764DA0 mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 00764DA2 mov [esp+0x80], esp
    W32(c.eax, c.esi);  // 00764DA9 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00764DB0);  // 00764DAB call 0x0011E570
    Push(c, c.edi);  // 00764DB0 push edi
    CallAt(c, R32(0x92250Cu), 0x00764DB7);  // 00764DB1 call [0x0092250C]
    Push(c, 0x3DCCCCCDu);  // 00764DB7 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00764DC1);  // 00764DBC call 0x0011E4F0
    Push(c, c.esi);  // 00764DC1 push esi
    CallAt(c, R32(0x922540u), 0x00764DC8);  // 00764DC2 call [0x00922540]
    c.ecx = R32(c.esp + 0x60u);  // 00764DC8 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x14u;  // 00764DCC add esp, 0x14
    c.edi = Pop(c);  // 00764DCF pop edi
    W32(c.fs_base, c.ecx);  // 00764DD0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00764DD7 pop esi
    c.esp = c.esp + 0x50u;  // 00764DD8 add esp, 0x50
    return Ret(c);  // 00764DDB ret
}

// BroLvl_buchholz_WaitLoop_7685C0 (007685C0): calls ScrThread_StartFunctor170, Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x922188, 0x922B20, 0x922268, 0x922890; a loop; no return of its own (runs on or jumps on)
void BroLvl_buchholz_WaitLoop_7685C0(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x30u;  // 007685C0 sub esp, 0x30
    Push(c, c.ebx);  // 007685C3 push ebx
    Push(c, c.esi);  // 007685C4 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 007685C5 mov esi, [esp+0x3C]
    Push(c, c.edi);  // 007685C9 push edi
    Push(c, 0x6730AE8u);  // 007685CA push 0x6730AE8
    Push(c, c.esi);  // 007685CF push esi
    CallAt(c, R32(0x922188u), 0x007685D6);  // 007685D0 call [0x00922188]
    Push(c, 0x946D4A3Cu);  // 007685D6 push 0x946D4A3C
    Push(c, c.esi);  // 007685DB push esi
    CallAt(c, R32(0x922188u), 0x007685E2);  // 007685DC call [0x00922188]
    Push(c, 0xB1280D1Fu);  // 007685E2 push 0xB1280D1F
    Push(c, c.esi);  // 007685E7 push esi
    CallAt(c, R32(0x922188u), 0x007685EE);  // 007685E8 call [0x00922188]
    c.esp = c.esp + 0x14u;  // 007685EE add esp, 0x14
    c.eax = c.esp;  // 007685F1 mov eax, esp
    W32(c.eax, c.esi);  // 007685F3 mov [eax], esi
    Push(c, 0x7647D0u);  // 007685F5 push 0x7647D0
    c.eax = 0x7315A05u;  // 007685FA mov eax, 0x7315A05
    Push(c, c.eax);  // 007685FF push eax
    Push(c, c.ecx);  // 00768600 push ecx
    c.eax = c.esp;  // 00768601 mov eax, esp
    Push(c, 0x0u);  // 00768603 push 0x00
    Push(c, 0x0u);  // 00768605 push 0x00
    Push(c, 0x0u);  // 00768607 push 0x00
    W32(c.eax, c.esi);  // 00768609 mov [eax], esi
    CallAt(c, 0x0011A960, 0x00768610);  // 0076860B call 0x0011A960
    Push(c, 0x7315A05u);  // 00768610 push 0x7315A05
    Push(c, c.esi);  // 00768615 push esi
    CallAt(c, R32(0x922188u), 0x0076861C);  // 00768616 call [0x00922188]
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x68u)));  // 0076861C mov bl, byte ptr [esp+0x68]
    c.esp = c.esp + 0x24u;  // 00768620 add esp, 0x24
loc_00768623:
    c.eax = R32(0x92208Cu);  // 00768623 mov eax, [0x0092208C]
    Push(c, c.eax);  // 00768628 push eax
    c.ecx = c.esp + 0x28u;  // 00768629 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0076862D push ecx
    CallAt(c, R32(0x922B20u), 0x00768634);  // 0076862E call [0x00922B20]
    c.edx = R32(c.eax);  // 00768634 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 00768636 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 0076863A mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 0076863D mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 00768641 mov edx, [eax+0x08]
    c.eax = c.esp + 0x38u;  // 00768644 lea eax, [esp+0x38]
    Push(c, c.esi);  // 00768648 push esi
    Push(c, c.eax);  // 00768649 push eax
    W32(c.esp + 0x24u, c.edx);  // 0076864A mov [esp+0x24], edx
    CallAt(c, R32(0x922B20u), 0x00768654);  // 0076864E call [0x00922B20]
    c.ecx = R32(c.eax);  // 00768654 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00768656 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0076865A mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0076865D mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00768661 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x1Cu;  // 00768664 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00768668 push ecx
    c.edx = c.esp + 0x2Cu;  // 00768669 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0076866D push edx
    W32(c.esp + 0x38u, c.eax);  // 0076866E mov [esp+0x38], eax
    CallAt(c, R32(0x922268u), 0x00768678);  // 00768672 call [0x00922268]
    c.esp = c.esp + 0x18u;  // 00768678 add esp, 0x18
    ua = (c.ebx & 0xFF);
    FstpF(c, c.esp + 0x40u);  // 0076867D fstp [esp+0x40]
    if (ua != 0) goto loc_007686EA;  // 00768681 jnz 0x007686EA
    c.eax = R32(c.esp + 0x40u);  // 00768683 mov eax, [esp+0x40]
    c.xmm[0].f[0] = float(int32_t(R32(0x8CC814u)));  // 00768687 cvtsi2ss xmm0, [0x008CC814]
    W32(c.esp + 0x44u, c.eax);  // 0076868F mov [esp+0x44], eax
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 00768693 movss xmm1, dword ptr [esp+0x44]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0076869C jbe 0x007686A5
        c.eax = 0x1u;  // 0076869E mov eax, 0x01
        goto loc_007686A7;  // 007686A3 jmp 0x007686A7
    }
    c.eax = 0u;  // 007686A5 xor eax, eax
loc_007686A7:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007686A7 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 007686B2 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00768777;  // 007686B6 jnp 0x00768777
    c.xmm[0].f[0] = float(int32_t(R32(0x8CC80Cu)));  // 007686BC cvtsi2ss xmm0, [0x008CC80C]
    Push(c, c.ecx);  // 007686C4 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 007686C5 movss [esp], xmm0
    Push(c, 0x0u);  // 007686CA push 0x00
    Push(c, c.esi);  // 007686CC push esi
    CallAt(c, R32(0x922890u), 0x007686D3);  // 007686CD call [0x00922890]
    c.esp = c.esp + 0xCu;  // 007686D3 add esp, 0x0C
    Push(c, 0x3F000000u);  // 007686D6 push 0x3F000000
    SetLow8(c.ebx, 0x1u);  // 007686DB mov bl, 0x01
    CallAt(c, 0x0011E4F0, 0x007686E2);  // 007686DD call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007686E2 add esp, 0x04
    goto loc_00768623;  // 007686E5 jmp 0x00768623
loc_007686EA:
    c.ecx = R32(c.esp + 0x40u);  // 007686EA mov ecx, [esp+0x40]
    c.xmm[0].f[0] = float(int32_t(R32(0x8CC810u)));  // 007686EE cvtsi2ss xmm0, [0x008CC810]
    W32(c.esp + 0x44u, c.ecx);  // 007686F6 mov [esp+0x44], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x44u)) {  // 007686FF jbe 0x00768708
        c.eax = 0x1u;  // 00768701 mov eax, 0x01
        goto loc_0076870A;  // 00768706 jmp 0x0076870A
    }
    c.eax = 0u;  // 00768708 xor eax, eax
loc_0076870A:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0076870A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00768715 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00768777;  // 00768719 jnp 0x00768777
    Push(c, c.esi);  // 0076871B push esi
    CallAt(c, 0x0011DB20, 0x00768721);  // 0076871C call 0x0011DB20
    c.edi = c.eax;  // 00768721 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00768723 add esp, 0x04
    if (c.edi == 0) {  // 00768728 jnz 0x0076872F
        c.edi = 0x922E94u;  // 0076872A mov edi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 0076872F push 0xAA24D8BA
    c.ecx = c.edi;  // 00768734 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0076873B);  // 00768736 call 0x0011DB70
    if (c.eax == 0) {  // 0076873D jnz 0x00768751
        c.eax = R32(0x922EC0u);  // 0076873F mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00768744 push eax
        Push(c, 0xAA24D8BAu);  // 00768745 push 0xAA24D8BA
        c.ecx = c.edi;  // 0076874A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00768751);  // 0076874C call 0x0011EA10
    }
    c.xmm[0].f[0] = float(int32_t(R32(0x8CC808u)));  // 00768751 cvtsi2ss xmm0, [0x008CC808]
    c.esp = c.esp - 0x8u;  // 00768759 sub esp, 0x08
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0076875C movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 00768762 cvtsi2ss xmm0, [eax]
    W32(c.esp, c.xmm[0].u[0]);  // 00768766 movss [esp], xmm0
    Push(c, c.esi);  // 0076876B push esi
    CallAt(c, R32(0x922890u), 0x00768772);  // 0076876C call [0x00922890]
    c.esp = c.esp + 0xCu;  // 00768772 add esp, 0x0C
    SetLow8(c.ebx, 0u);  // 00768775 xor bl, bl
loc_00768777:
    Push(c, 0x3F000000u);  // 00768777 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00768781);  // 0076877C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00768781 add esp, 0x04
    goto loc_00768623;  // 00768784 jmp 0x00768623
}

// BroLvl_buchholz_PanzerIVDeath_2_RunOn_76A450 (0076A450): the texts panzerIV, _d1, vehicle_explode; calls ScriptString_FromText, ScriptString_Release, ScrHandle_GetString2B28, ScriptString_ConcatText, ScrField_Slot_D6EAFAD9, ScriptString_Assign, ScrField_Slot_CC2BACA1, ScriptString_SetText, Scr_WaitTillOutputEnt_ORAN; the script interface's 0x9225F0, 0x922548, 0x9221DC, 0x922B20, 0x922444, 0x922B90, 0x922558; an SEH frame
void BroLvl_buchholz_PanzerIVDeath_2_RunOn_76A450(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076A450 push 0xFFFFFFFF
    Push(c, 0x368198u);  // 0076A452 push 0x368198
    c.eax = R32(c.fs_base);  // 0076A457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076A45D push eax
    W32(c.fs_base, c.esp);  // 0076A45E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0076A465 sub esp, 0x2C
    Push(c, c.esi);  // 0076A468 push esi
    Push(c, 0x7F499Cu);  // 0076A469 push 0x7F499C
    c.ecx = c.esp + 0x8u;  // 0076A46E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0076A477);  // 0076A472 call 0x0011EB50
    c.esi = R32(c.esp + 0x40u);  // 0076A477 mov esi, [esp+0x40]
    c.eax = c.esp + 0x4u;  // 0076A47B lea eax, [esp+0x04]
    Push(c, c.eax);  // 0076A47F push eax
    Push(c, c.esi);  // 0076A480 push esi
    W32(c.esp + 0x40u, 0x0u);  // 0076A481 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9225F0u), 0x0076A48F);  // 0076A489 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0076A48F add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0076A492 lea ecx, [esp+0x04]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0076A496 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076A4A3);  // 0076A49E call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0076A4A3 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0076A4A7 push ecx
    c.ecx = c.esp + 0x44u;  // 0076A4A8 lea ecx, [esp+0x44]
    CallAt(c, 0x00119DE0, 0x0076A4B1);  // 0076A4AC call 0x00119DE0
    Push(c, 0x800180u);  // 0076A4B1 push 0x800180
    Push(c, c.eax);  // 0076A4B6 push eax
    c.edx = c.esp + 0xCu;  // 0076A4B7 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0076A4BB push edx
    W32(c.esp + 0x44u, 0x1u);  // 0076A4BC mov dword ptr [esp+0x44], 0x01
    CallAt(c, 0x0011EEC0, 0x0076A4C9);  // 0076A4C4 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 0076A4C9 add esp, 0x0C
    Push(c, c.eax);  // 0076A4CC push eax
    Push(c, c.ecx);  // 0076A4CD push ecx
    c.eax = c.esp;  // 0076A4CE mov eax, esp
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0076A4D0 mov byte ptr [esp+0x40], 0x02
    W32(c.esp + 0x48u, c.esp);  // 0076A4D5 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0076A4D9 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x0076A4E0);  // 0076A4DB call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 0076A4E0 add esp, 0x04
    c.ecx = c.eax;  // 0076A4E3 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0076A4EA);  // 0076A4E5 call 0x0011D600
    c.ecx = c.esp + 0x4u;  // 0076A4EA lea ecx, [esp+0x04]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0076A4EE mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x0076A4F8);  // 0076A4F3 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0076A4F8 lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0076A4FC mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076A509);  // 0076A504 call 0x0011D640
    Push(c, 0x7F4E40u);  // 0076A509 push 0x7F4E40
    Push(c, c.ecx);  // 0076A50E push ecx
    c.eax = c.esp;  // 0076A50F mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0076A511 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0076A515 mov [eax], esi
    CallAt(c, 0x0012BC60, 0x0076A51C);  // 0076A517 call 0x0012BC60
    c.esp = c.esp + 0x4u;  // 0076A51C add esp, 0x04
    c.ecx = c.eax;  // 0076A51F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0076A526);  // 0076A521 call 0x0011DD20
    c.ecx = c.esp + 0x40u;  // 0076A526 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0076A52A push ecx
    c.eax = 0x6730AE8u;  // 0076A52B mov eax, 0x6730AE8
    Push(c, c.eax);  // 0076A530 push eax
    Push(c, c.ecx);  // 0076A531 push ecx
    c.eax = c.esp;  // 0076A532 mov eax, esp
    W32(c.esp + 0x4Cu, 0x0u);  // 0076A534 mov dword ptr [esp+0x4C], 0x00
    W32(c.esp + 0x14u, c.esp);  // 0076A53C mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0076A540 mov [eax], esi
    CallAt(c, 0x004B1590, 0x0076A547);  // 0076A542 call 0x004B1590
    c.esp = c.esp + 0x8u;  // 0076A547 add esp, 0x08
    c.eax = c.esp;  // 0076A54A mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0076A54C mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 0076A550 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x0076A557);  // 0076A552 call 0x0012CF80
    Push(c, 0x0u);  // 0076A557 push 0x00
    Push(c, c.eax);  // 0076A559 push eax
    Push(c, c.esi);  // 0076A55A push esi
    CallAt(c, R32(0x922548u), 0x0076A561);  // 0076A55B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0076A561 add esp, 0x0C
    c.eax = c.esp;  // 0076A564 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0076A566 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 0076A56A mov [eax], esi
    CallAt(c, 0x0012BC60, 0x0076A571);  // 0076A56C call 0x0012BC60
    Push(c, 0x0u);  // 0076A571 push 0x00
    Push(c, 0x0u);  // 0076A573 push 0x00
    Push(c, 0x0u);  // 0076A575 push 0x00
    Push(c, c.eax);  // 0076A577 push eax
    Push(c, c.esi);  // 0076A578 push esi
    CallAt(c, R32(0x9221DCu), 0x0076A57F);  // 0076A579 call [0x009221DC]
    c.edx = c.esp + 0x3Cu;  // 0076A57F lea edx, [esp+0x3C]
    Push(c, c.esi);  // 0076A583 push esi
    Push(c, c.edx);  // 0076A584 push edx
    CallAt(c, R32(0x922B20u), 0x0076A58B);  // 0076A585 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0076A58B mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0076A58D mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0076A591 mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 0076A594 push 0x44834000
    c.ecx = c.esp + 0x30u;  // 0076A599 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0076A59D push ecx
    W32(c.esp + 0x38u, c.edx);  // 0076A59E mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0076A5A2 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 0076A5A5 push 0x40400000
    Push(c, 0x3E800000u);  // 0076A5AA push 0x3E800000
    W32(c.esp + 0x44u, c.eax);  // 0076A5AF mov [esp+0x44], eax
    CallAt(c, R32(0x922444u), 0x0076A5B9);  // 0076A5B3 call [0x00922444]
    LoadSS(c, 0, R32(0x922EB8u));  // 0076A5B9 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(0x92208Cu);  // 0076A5C1 mov edx, [0x0092208C]
    Push(c, c.edx);  // 0076A5C7 push edx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0076A5C8 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0076A5CE movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0076A5D4 movss [esp+0x54], xmm0
    CallAt(c, R32(0x922B90u), 0x0076A5E0);  // 0076A5DA call [0x00922B90]
    c.edx = R32(0x92208Cu);  // 0076A5E0 mov edx, [0x0092208C]
    c.eax = c.eax << 1u;  // 0076A5E6 shl eax, 0x01
    W32(c.esp + 0x74u, c.eax);  // 0076A5E8 mov [esp+0x74], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x74u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0076A5EC fild [esp+0x74]
    c.eax = c.esp + 0x4Cu;  // 0076A5F0 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0076A5F4 push eax
    FstpF(c, c.esp + 0x78u);  // 0076A5F5 fstp [esp+0x78]
    c.ecx = R32(c.esp + 0x78u);  // 0076A5F9 mov ecx, [esp+0x78]
    Push(c, c.ecx);  // 0076A5FD push ecx
    Push(c, c.edx);  // 0076A5FE push edx
    CallAt(c, R32(0x922558u), 0x0076A605);  // 0076A5FF call [0x00922558]
    c.ecx = R32(c.esp + 0x70u);  // 0076A605 mov ecx, [esp+0x70]
    c.esp = c.esp + 0x40u;  // 0076A609 add esp, 0x40
    W32(c.fs_base, c.ecx);  // 0076A60C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076A613 pop esi
    c.esp = c.esp + 0x38u;  // 0076A614 add esp, 0x38
    return Ret(c);  // 0076A617 ret
}

// BroLvl_buchholz_Wait_76BB40 (0076BB40): the texts ev1_mg42_guy; calls ScriptString_FromText, BroLvl_buchholz_GetSpawnedEnts, DynArray_Resize, BroLvl_buchholz_ShermanFireAtTarget, Scr_Wait, Scr_Free; the script interface's 0x92255C, 0x922210, 0x922B90, 0x922558, 0x922200, 0x9221A4; an SEH frame
void BroLvl_buchholz_Wait_76BB40(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0076BB40 push 0xFFFFFFFF
    Push(c, 0x3683A1u);  // 0076BB42 push 0x3683A1
    c.eax = R32(c.fs_base);  // 0076BB47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076BB4D push eax
    W32(c.fs_base, c.esp);  // 0076BB4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0076BB55 sub esp, 0x1C
    Push(c, c.esi);  // 0076BB58 push esi
    Push(c, c.ecx);  // 0076BB59 push ecx
    c.ecx = c.esp;  // 0076BB5A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0076BB5C mov [esp+0x08], esp
    Push(c, 0x820BE4u);  // 0076BB60 push 0x820BE4
    CallAt(c, 0x0011EB50, 0x0076BB6A);  // 0076BB65 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0076BB6A lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0076BB6E push eax
    CallAt(c, 0x0076B780, 0x0076BB74);  // 0076BB6F call 0x0076B780
    c.esp = c.esp + 0x8u;  // 0076BB74 add esp, 0x08
    c.eax = R32(c.esp + 0x10u);  // 0076BB77 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x28u, 0x0u);  // 0076BB7D mov dword ptr [esp+0x28], 0x00
    if (int32_t(ua) == 0) {  // 0076BB85 jnbe 0x0076BB94
        Push(c, 0x4u);  // 0076BB87 push 0x04
        Push(c, 0x1u);  // 0076BB89 push 0x01
        c.ecx = c.esp + 0x10u;  // 0076BB8B lea ecx, [esp+0x10]
        CallAt(c, 0x00015A90, 0x0076BB94);  // 0076BB8F call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x8u);  // 0076BB94 mov ecx, [esp+0x08]
    c.eax = R32(c.ecx);  // 0076BB98 mov eax, [ecx]
    Push(c, 0x1u);  // 0076BB9A push 0x01
    Push(c, c.eax);  // 0076BB9C push eax
    CallAt(c, R32(0x92255Cu), 0x0076BBA3);  // 0076BB9D call [0x0092255C]
    c.esp = c.esp + 0x4u;  // 0076BBA3 add esp, 0x04
    c.eax = c.esp;  // 0076BBA6 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0076BBA8 mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 0076BBAC mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 0076BBAF push ecx
    c.eax = c.esp;  // 0076BBB0 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0076BBB2 mov [esp+0x0C], esp
    W8(c.eax, uint8_t(0x1u));  // 0076BBB6 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 0076BBB9 push ecx
    c.eax = c.esp;  // 0076BBBA mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 0076BBBC mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x1Cu);  // 0076BBBF mov eax, [esp+0x1C]
    ua = c.eax;
    W32(c.esp + 0x10u, c.esp);  // 0076BBC5 mov [esp+0x10], esp
    if (int32_t(ua) == 0) {  // 0076BBC9 jnbe 0x0076BBD8
        Push(c, 0x4u);  // 0076BBCB push 0x04
        Push(c, 0x1u);  // 0076BBCD push 0x01
        c.ecx = c.esp + 0x1Cu;  // 0076BBCF lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x0076BBD8);  // 0076BBD3 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x14u);  // 0076BBD8 mov edx, [esp+0x14]
    Push(c, c.ecx);  // 0076BBDC push ecx
    c.ecx = R32(c.edx);  // 0076BBDD mov ecx, [edx]
    c.eax = c.esp;  // 0076BBDF mov eax, esp
    W32(c.eax, c.ecx);  // 0076BBE1 mov [eax], ecx
    c.edx = R32(0x922078u);  // 0076BBE3 mov edx, [0x00922078]
    W32(c.esp + 0x14u, c.esp);  // 0076BBE9 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0076BBED push ecx
    c.ecx = R32(c.edx + 0x918u);  // 0076BBEE mov ecx, [edx+0x918]
    c.eax = c.esp;  // 0076BBF4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0076BBF6 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0076BBFA mov [eax], ecx
    CallAt(c, 0x00762230, 0x0076BC01);  // 0076BBFC call 0x00762230
    c.eax = R32(c.esp + 0x24u);  // 0076BC01 mov eax, [esp+0x24]
    c.esp = c.esp + 0x14u;  // 0076BC05 add esp, 0x14
    if (int32_t(c.eax) == 0) {  // 0076BC0A jnbe 0x0076BC19
        Push(c, 0x4u);  // 0076BC0C push 0x04
        Push(c, 0x1u);  // 0076BC0E push 0x01
        c.ecx = c.esp + 0x10u;  // 0076BC10 lea ecx, [esp+0x10]
        CallAt(c, 0x00015A90, 0x0076BC19);  // 0076BC14 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x8u);  // 0076BC19 mov edx, [esp+0x08]
    c.eax = R32(c.edx);  // 0076BC1D mov eax, [edx]
    Push(c, c.eax);  // 0076BC1F push eax
    CallAt(c, R32(0x922210u), 0x0076BC26);  // 0076BC20 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0076BC26 add esp, 0x04
    if (c.eax != 0) {  // 0076BC2B jz 0x0076BCAC
        LoadSS(c, 0, R32(0x922EB8u));  // 0076BC2D movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(c.esp + 0x10u);  // 0076BC35 mov eax, [esp+0x10]
        ua = c.eax;
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0076BC3B movss [esp+0x14], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0076BC41 movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0076BC47 movss [esp+0x1C], xmm0
        if (int32_t(ua) == 0) {  // 0076BC4D jnbe 0x0076BC5C
            Push(c, 0x4u);  // 0076BC4F push 0x04
            Push(c, 0x1u);  // 0076BC51 push 0x01
            c.ecx = c.esp + 0x10u;  // 0076BC53 lea ecx, [esp+0x10]
            CallAt(c, 0x00015A90, 0x0076BC5C);  // 0076BC57 call 0x00015A90
        }
        c.eax = R32(c.esp + 0x8u);  // 0076BC5C mov eax, [esp+0x08]
        c.ecx = R32(c.eax);  // 0076BC60 mov ecx, [eax]
        Push(c, c.ecx);  // 0076BC62 push ecx
        CallAt(c, R32(0x922B90u), 0x0076BC69);  // 0076BC63 call [0x00922B90]
        c.esi = c.eax;  // 0076BC69 mov esi, eax
        c.eax = R32(c.esp + 0x14u);  // 0076BC6B mov eax, [esp+0x14]
        c.esp = c.esp + 0x4u;  // 0076BC6F add esp, 0x04
        if (int32_t(c.eax) == 0) {  // 0076BC74 jnbe 0x0076BC83
            Push(c, 0x4u);  // 0076BC76 push 0x04
            Push(c, 0x1u);  // 0076BC78 push 0x01
            c.ecx = c.esp + 0x10u;  // 0076BC7A lea ecx, [esp+0x10]
            CallAt(c, 0x00015A90, 0x0076BC83);  // 0076BC7E call 0x00015A90
        }
        c.eax = R32(c.esp + 0x8u);  // 0076BC83 mov eax, [esp+0x08]
        c.eax = R32(c.eax);  // 0076BC87 mov eax, [eax]
        c.edx = c.esi + c.esi * 1;  // 0076BC89 lea edx, [esi+esi*1]
        W32(c.esp + 0x4u, c.edx);  // 0076BC8C mov [esp+0x04], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0076BC90 fild [esp+0x04]
        c.ecx = c.esp + 0x14u;  // 0076BC94 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0076BC98 push ecx
        FstpF(c, c.esp + 0x8u);  // 0076BC99 fstp [esp+0x08]
        c.edx = R32(c.esp + 0x8u);  // 0076BC9D mov edx, [esp+0x08]
        Push(c, c.edx);  // 0076BCA1 push edx
        Push(c, c.eax);  // 0076BCA2 push eax
        CallAt(c, R32(0x922558u), 0x0076BCA9);  // 0076BCA3 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 0076BCA9 add esp, 0x0C
    }
    Push(c, 0xA6C1AAA8u);  // 0076BCAC push 0xA6C1AAA8
    CallAt(c, R32(0x922200u), 0x0076BCB7);  // 0076BCB1 call [0x00922200]
    Push(c, 0x3FC00000u);  // 0076BCB7 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0076BCC1);  // 0076BCBC call 0x0011E4F0
    c.eax = R32(0x922078u);  // 0076BCC1 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x918u);  // 0076BCC6 mov eax, [eax+0x918]
    Push(c, 0x80FD56D5u);  // 0076BCCC push 0x80FD56D5
    Push(c, c.eax);  // 0076BCD1 push eax
    CallAt(c, R32(0x9221A4u), 0x0076BCD8);  // 0076BCD2 call [0x009221A4]
    c.eax = R32(c.esp + 0x18u);  // 0076BCD8 mov eax, [esp+0x18]
    c.esp = c.esp + 0x10u;  // 0076BCDC add esp, 0x10
    ua = c.eax;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0076BCE1 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != 0) {  // 0076BCE9 jz 0x0076BCF4
        Push(c, c.eax);  // 0076BCEB push eax
        CallAt(c, 0x002F5E10, 0x0076BCF1);  // 0076BCEC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076BCF1 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 0076BCF4 mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 0076BCF8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076BCFF pop esi
    c.esp = c.esp + 0x28u;  // 0076BD00 add esp, 0x28
    return Ret(c);  // 0076BD03 ret
}

// BroLvl_buchholz_WaitTillLoop_77A16A (0077A16A): a piece of FUN_00779e00 (+0x36A); the texts script_origin; calls Scr_WaitTill, ScriptString_Copy, BroLvl_buchholz_MuzzleFlashShot, Scr_Wait, ScriptString_FromText, ScriptString_Release, BroLvl_buchholz_Flak88Fire, Scr_WaitTillTimeout; the script interface's 0x922234, 0x922B20, 0x9222F0, 0x9228CC, 0x922238, 0x9221A4, 0x922540, 0x922210; a loop
void BroLvl_buchholz_WaitTillLoop_77A16A(X86Context& c) {
    goto loc_0077A16A;
loc_0077A145:
    c.eax = 0x3D70A110u;  // 0077A145 mov eax, 0x3D70A110
    Push(c, c.eax);  // 0077A14A push eax
    Push(c, c.ecx);  // 0077A14B push ecx
    c.eax = c.esp;  // 0077A14C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0077A14E mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 0077A152 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0077A159);  // 0077A154 call 0x0011E570
    Push(c, 0x32u);  // 0077A159 push 0x32
    Push(c, 0x0u);  // 0077A15B push 0x00
    CallAt(c, R32(0x922234u), 0x0077A163);  // 0077A15D call [0x00922234]
    c.esp = c.esp + 0x10u;  // 0077A163 add esp, 0x10
    c.ebx = c.eax;  // 0077A166 mov ebx, eax
    goto loc_0077A170;  // 0077A168 jmp 0x0077A170
loc_0077A16A:
    c.ebx = c.ebx;  // 0077A16A lea ebx, [ebx]
loc_0077A170:
    c.ecx = R32(c.esp + 0x64u);  // 0077A170 mov ecx, [esp+0x64]
    c.edx = R32(c.esp + 0x68u);  // 0077A174 mov edx, [esp+0x68]
    c.esp = c.esp - 0xCu;  // 0077A178 sub esp, 0x0C
    c.eax = c.esp;  // 0077A17B mov eax, esp
    W32(c.eax, c.ecx);  // 0077A17D mov [eax], ecx
    c.ecx = R32(c.esp + 0x78u);  // 0077A17F mov ecx, [esp+0x78]
    Push(c, c.ecx);  // 0077A183 push ecx
    W32(c.eax + 0x4u, c.edx);  // 0077A184 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0077A187 mov [eax+0x08], ecx
    c.ecx = c.esp;  // 0077A18A mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0077A18C mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0077A190 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0077A19A);  // 0077A195 call 0x0011D5E0
    Push(c, c.ecx);  // 0077A19A push ecx
    c.eax = c.esp;  // 0077A19B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0077A19D mov [esp+0x2C], esp
    Push(c, c.ecx);  // 0077A1A1 push ecx
    W32(c.eax, c.ebp);  // 0077A1A2 mov [eax], ebp
    c.eax = c.esp;  // 0077A1A4 mov eax, esp
    c.edx = c.esp + 0x74u;  // 0077A1A6 lea edx, [esp+0x74]
    W32(c.esp + 0x30u, c.esp);  // 0077A1AA mov [esp+0x30], esp
    Push(c, c.edx);  // 0077A1AE push edx
    W32(c.eax, c.edi);  // 0077A1AF mov [eax], edi
    CallAt(c, 0x00761410, 0x0077A1B6);  // 0077A1B1 call 0x00761410
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0077A1B6 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x1Cu;  // 0077A1B8 add esp, 0x1C
    if ((c.ecx & 0xFF) == 0) {  // 0077A1BD jnz 0x0077A1CE
        Push(c, 0x3F800000u);  // 0077A1BF push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x0077A1C9);  // 0077A1C4 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0077A1C9 add esp, 0x04
        goto loc_0077A170;  // 0077A1CC jmp 0x0077A170
    }
    Push(c, 0x83AB88u);  // 0077A1CE push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 0077A1D3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0077A1DC);  // 0077A1D7 call 0x0011EB50
    c.eax = c.esp + 0x40u;  // 0077A1DC lea eax, [esp+0x40]
    Push(c, c.ebp);  // 0077A1E0 push ebp
    Push(c, c.eax);  // 0077A1E1 push eax
    W32(c.esp + 0x5Cu, 0x0u);  // 0077A1E2 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x922B20u), 0x0077A1F0);  // 0077A1EA call [0x00922B20]
    c.ecx = R32(c.eax);  // 0077A1F0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0077A1F2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0077A1F5 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 0077A1F8 movss xmm0, dword ptr [esp+0x74]
    LoadSS(c, 1, R32(c.esp + 0x70u));  // 0077A1FE movss xmm1, dword ptr [esp+0x70]
    LoadSS(c, 2, R32(c.esp + 0x6Cu));  // 0077A204 movss xmm2, dword ptr [esp+0x6C]
    W32(c.esp + 0x24u, c.ecx);  // 0077A20A mov [esp+0x24], ecx
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x24u));  // 0077A20E addss xmm2, [esp+0x24]
    W32(c.esp + 0x28u, c.edx);  // 0077A214 mov [esp+0x28], edx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 0077A218 addss xmm1, [esp+0x28]
    Push(c, 0x0u);  // 0077A21E push 0x00
    c.ecx = c.esp + 0x34u;  // 0077A220 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0077A224 push ecx
    c.edx = c.esp + 0x24u;  // 0077A225 lea edx, [esp+0x24]
    W32(c.esp + 0x34u, c.eax);  // 0077A229 mov [esp+0x34], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 0077A22D addss xmm0, [esp+0x34]
    Push(c, c.edx);  // 0077A233 push edx
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 0077A234 movss [esp+0x3C], xmm2
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0077A23A movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0077A240 movss [esp+0x44], xmm0
    CallAt(c, R32(0x9222F0u), 0x0077A24C);  // 0077A246 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0077A24C add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0077A24F lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0077A253 mov esi, eax
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 0077A255 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077A262);  // 0077A25D call 0x0011D640
    c.xmm[1] = X86Xmm{};  // 0077A262 xorps xmm1, xmm1
    c.eax = c.esp + 0x34u;  // 0077A265 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0077A269 push eax
    Push(c, c.esi);  // 0077A26A push esi
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 0077A26B cvtsi2ss xmm0, ebx
    Push(c, c.edi);  // 0077A26F push edi
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0077A270 movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0077A276 movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0077A27C movss [esp+0x48], xmm0
    CallAt(c, R32(0x9228CCu), 0x0077A288);  // 0077A282 call [0x009228CC]
    Push(c, 0x40600000u);  // 0077A288 push 0x40600000
    Push(c, 0x3FC00000u);  // 0077A28D push 0x3FC00000
    CallAt(c, R32(0x922238u), 0x0077A298);  // 0077A292 call [0x00922238]
    FstpF(c, c.esp + 0x10u);  // 0077A298 fstp [esp+0x10]
    c.esp = c.esp + 0x10u;  // 0077A29C add esp, 0x10
    CallAt(c, 0x0011E4F0, 0x0077A2A4);  // 0077A29F call 0x0011E4F0
    Push(c, 0x40C72AF4u);  // 0077A2A4 push 0x40C72AF4
    Push(c, c.edi);  // 0077A2A9 push edi
    CallAt(c, R32(0x9221A4u), 0x0077A2B0);  // 0077A2AA call [0x009221A4]
    Push(c, 0x3F800000u);  // 0077A2B0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0077A2BA);  // 0077A2B5 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0077A2BA add esp, 0x0C
    c.eax = c.esp;  // 0077A2BD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0077A2BF mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0077A2C3 push ecx
    W32(c.eax, c.esi);  // 0077A2C4 mov [eax], esi
    c.eax = c.esp;  // 0077A2C6 mov eax, esp
    c.ecx = c.esp + 0x1Bu;  // 0077A2C8 lea ecx, [esp+0x1B]
    W32(c.esp + 0x20u, c.esp);  // 0077A2CC mov [esp+0x20], esp
    Push(c, c.ecx);  // 0077A2D0 push ecx
    W32(c.eax, c.edi);  // 0077A2D1 mov [eax], edi
    CallAt(c, 0x007798D0, 0x0077A2D8);  // 0077A2D3 call 0x007798D0
    c.esp = c.esp + 0xCu;  // 0077A2D8 add esp, 0x0C
    Push(c, 0x3FC00000u);  // 0077A2DB push 0x3FC00000
    c.eax = 0x6EE43305u;  // 0077A2E0 mov eax, 0x6EE43305
    Push(c, c.eax);  // 0077A2E5 push eax
    Push(c, c.ecx);  // 0077A2E6 push ecx
    c.eax = c.esp;  // 0077A2E7 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0077A2E9 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 0077A2ED mov [eax], edi
    CallAt(c, 0x0011E5E0, 0x0077A2F4);  // 0077A2EF call 0x0011E5E0
    c.edx = c.esp + 0x70u;  // 0077A2F4 lea edx, [esp+0x70]
    Push(c, c.edx);  // 0077A2F8 push edx
    Push(c, c.ebp);  // 0077A2F9 push ebp
    Push(c, c.edi);  // 0077A2FA push edi
    CallAt(c, R32(0x9228CCu), 0x0077A301);  // 0077A2FB call [0x009228CC]
    Push(c, c.esi);  // 0077A301 push esi
    CallAt(c, R32(0x922540u), 0x0077A308);  // 0077A302 call [0x00922540]
    Push(c, c.ebp);  // 0077A308 push ebp
    CallAt(c, R32(0x922210u), 0x0077A30F);  // 0077A309 call [0x00922210]
    c.esp = c.esp + 0x20u;  // 0077A30F add esp, 0x20
    if (c.eax != 0) goto loc_0077A145;  // 0077A314 jnz 0x0077A145
    c.ecx = R32(c.esp + 0x4Cu);  // 0077A31A mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 0077A31E pop edi
    c.esi = Pop(c);  // 0077A31F pop esi
    c.ebp = Pop(c);  // 0077A320 pop ebp
    W32(c.fs_base, c.ecx);  // 0077A321 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0077A328 pop ebx
    c.esp = c.esp + 0x48u;  // 0077A329 add esp, 0x48
    return Ret(c);  // 0077A32C ret
}

// BroLvl_buchholz_WaitFrames_77B060 (0077B060): calls Scr_HashScriptString, BroLvl_buchholz_HashMapFindRecord, HashMap_Find_BUCHHOLZ, HashMap_Insert_BUCHHOLZ, BroLvl_buchholz_HashMapFindOrInsertB, Scr_WaitFrames, ScriptString_Copy, BroLvl_buchholz_SpawnPathFollowersCall_1, Scr_Free, ScriptString_Release; an SEH frame
void BroLvl_buchholz_WaitFrames_77B060(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0077B060 push 0xFFFFFFFF
    Push(c, 0x368CE4u);  // 0077B062 push 0x368CE4
    c.eax = R32(c.fs_base);  // 0077B067 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077B06D push eax
    W32(c.fs_base, c.esp);  // 0077B06E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0077B075 sub esp, 0x1C
    Push(c, c.esi);  // 0077B078 push esi
    c.eax = c.esp + 0x34u;  // 0077B079 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0077B07D push eax
    c.ecx = c.esp + 0x8u;  // 0077B07E lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0077B082 push ecx
    W32(c.esp + 0x30u, 0x0u);  // 0077B083 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D8B0, 0x0077B090);  // 0077B08B call 0x0011D8B0
    c.ecx = R32(0x922078u);  // 0077B090 mov ecx, [0x00922078]
    c.esp = c.esp + 0x8u;  // 0077B096 add esp, 0x08
    c.edx = c.esp + 0x4u;  // 0077B099 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0077B09D push edx
    c.ecx = c.ecx + 0x938u;  // 0077B09E add ecx, 0x938
    W32(c.esp + 0xCu, 0xB9E1265Cu);  // 0077B0A4 mov dword ptr [esp+0x0C], 0xB9E1265C
    CallAt(c, 0x0078E420, 0x0077B0B1);  // 0077B0AC call 0x0078E420
    c.esi = c.eax;  // 0077B0B1 mov esi, eax
    c.eax = c.esp + 0x8u;  // 0077B0B3 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0077B0B7 push eax
    c.ecx = c.esp + 0x18u;  // 0077B0B8 lea ecx, [esp+0x18]
    c.esi = c.esi + 0x34u;  // 0077B0BC add esi, 0x34
    Push(c, c.ecx);  // 0077B0BF push ecx
    c.ecx = c.esi;  // 0077B0C0 mov ecx, esi
    CallAt(c, 0x0078B600, 0x0077B0C7);  // 0077B0C2 call 0x0078B600
    c.ecx = R32(c.esi + 0x8u);  // 0077B0C7 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0077B0CA mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0077B0D0 jnz 0x0077B0F5
        c.edx = c.esp + 0x14u;  // 0077B0D2 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0077B0D6 push edx
        c.eax = c.esp + 0xCu;  // 0077B0D7 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0077B0DB push eax
        c.ecx = c.esi;  // 0077B0DC mov ecx, esi
        W32(c.esp + 0x1Cu, 0xB9E1265Cu);  // 0077B0DE mov dword ptr [esp+0x1C], 0xB9E1265C
        W32(c.esp + 0x20u, 0x0u);  // 0077B0E6 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x0078CBA0, 0x0077B0F3);  // 0077B0EE call 0x0078CBA0
        c.eax = R32(c.eax);  // 0077B0F3 mov eax, [eax]
    }
    c.esi = R32(c.eax + 0xCu);  // 0077B0F5 mov esi, [eax+0x0C]
    if (c.esi == 0) goto loc_0077B1B7;  // 0077B0FA jz 0x0077B1B7
    c.ecx = R32(c.esp + 0x4u);  // 0077B100 mov ecx, [esp+0x04]
    c.eax = 0xB9E1265Cu;  // 0077B104 mov eax, 0xB9E1265C
    Push(c, 0x0u);  // 0077B109 push 0x00
    Push(c, c.eax);  // 0077B10B push eax
    Push(c, c.ecx);  // 0077B10C push ecx
    CallAt(c, 0x0077ADA0, 0x0077B112);  // 0077B10D call 0x0077ADA0
    c.eax = R32(0x922078u);  // 0077B112 mov eax, [0x00922078]
    c.esp = c.esp + 0xCu;  // 0077B117 add esp, 0x0C
    if (c.eax != 0) {  // 0077B11C jz 0x0077B123
        c.ecx = c.eax + 0x4u;  // 0077B11E lea ecx, [eax+0x04]
        goto loc_0077B125;  // 0077B121 jmp 0x0077B125
    }
    c.ecx = 0u;  // 0077B123 xor ecx, ecx
loc_0077B125:
    Push(c, c.ecx);  // 0077B125 push ecx
    W32(c.esp + 0x18u, c.esp);  // 0077B126 mov [esp+0x18], esp
    c.edx = R32(c.ecx);  // 0077B12A mov edx, [ecx]
    c.eax = c.esp;  // 0077B12C mov eax, esp
    W32(c.eax, c.edx);  // 0077B12E mov [eax], edx
    c.eax = c.esp + 0x18u;  // 0077B130 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0077B134 push eax
    CallAt(c, c.esi, 0x0077B137);  // 0077B135 call esi
    c.esi = R32(c.eax);  // 0077B137 mov esi, [eax]
    Push(c, 0x0u);  // 0077B139 push 0x00
    CallAt(c, 0x0011E540, 0x0077B140);  // 0077B13B call 0x0011E540
    c.esp = c.esp + 0xCu;  // 0077B140 add esp, 0x0C
    if (c.esi == 0) goto loc_0077B1B7;  // 0077B145 jz 0x0077B1B7
    if (c.esi == 0x1u) {  // 0077B14A jnz 0x0077B187
        c.ecx = c.esp + 0x4u;  // 0077B14C lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0077B150 push ecx
        c.ecx = R32(0x922078u);  // 0077B151 mov ecx, [0x00922078]
        c.ecx = c.ecx + 0x938u;  // 0077B157 add ecx, 0x938
        CallAt(c, 0x0078E420, 0x0077B162);  // 0077B15D call 0x0078E420
        c.edx = R32(c.eax + 0x8u);  // 0077B162 mov edx, [eax+0x08]
        Push(c, c.edx);  // 0077B165 push edx
        Push(c, c.ecx);  // 0077B166 push ecx
        c.eax = c.esp + 0x3Cu;  // 0077B167 lea eax, [esp+0x3C]
        c.ecx = c.esp;  // 0077B16B mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0077B16D mov [esp+0x1C], esp
        Push(c, c.eax);  // 0077B171 push eax
        CallAt(c, 0x0011D5E0, 0x0077B177);  // 0077B172 call 0x0011D5E0
        c.ecx = c.esp + 0x10u;  // 0077B177 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0077B17B push ecx
        CallAt(c, 0x0077F700, 0x0077B181);  // 0077B17C call 0x0077F700
        c.eax = R32(c.esp + 0x14u);  // 0077B181 mov eax, [esp+0x14]
        goto loc_0077B1A7;  // 0077B185 jmp 0x0077B1A7
    }
    Push(c, c.esi);  // 0077B187 push esi
    Push(c, c.ecx);  // 0077B188 push ecx
    c.edx = c.esp + 0x3Cu;  // 0077B189 lea edx, [esp+0x3C]
    c.ecx = c.esp;  // 0077B18D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0077B18F mov [esp+0x1C], esp
    Push(c, c.edx);  // 0077B193 push edx
    CallAt(c, 0x0011D5E0, 0x0077B199);  // 0077B194 call 0x0011D5E0
    c.eax = c.esp + 0x1Cu;  // 0077B199 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0077B19D push eax
    CallAt(c, 0x0077F700, 0x0077B1A3);  // 0077B19E call 0x0077F700
    c.eax = R32(c.esp + 0x20u);  // 0077B1A3 mov eax, [esp+0x20]
loc_0077B1A7:
    c.esp = c.esp + 0xCu;  // 0077B1A7 add esp, 0x0C
    if (c.eax == 0) goto loc_0077B1B7;  // 0077B1AC jz 0x0077B1B7
    Push(c, c.eax);  // 0077B1AE push eax
    CallAt(c, 0x002F5E10, 0x0077B1B4);  // 0077B1AF call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0077B1B4 add esp, 0x04
loc_0077B1B7:
    c.ecx = c.esp + 0x34u;  // 0077B1B7 lea ecx, [esp+0x34]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0077B1BB mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077B1C8);  // 0077B1C3 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0077B1C8 mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 0077B1CC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0077B1D3 pop esi
    c.esp = c.esp + 0x28u;  // 0077B1D4 add esp, 0x28
    return Ret(c);  // 0077B1D7 ret
}

// BroLvl_buchholz_WaitTill_77FF50 (0077FF50): a piece of FUN_0077fe90 (+0xC0); the texts ev2_clear_barn1_node_delaney, ev2_clear_barn1_node_bloomfield, ev2_objective_b; calls ScriptString_FromText, BroLvl_buchholz_GetNodeByTargetname, BroLvl_buchholz_SetSightFlagsAndFloat18, Scr_WaitTill, BroLvl_buchholz_GetEntArrayFirst, BroLvl_buchholz_ReplaceObjective; the script interface's 0x922B20, 0x9221A4, 0x922928, 0x92216C
void BroLvl_buchholz_WaitTill_77FF50(X86Context& c) {
    c.esp = c.esp - 0x14u;  // 0077FF50 sub esp, 0x14
    Push(c, c.esi);  // 0077FF53 push esi
    Push(c, c.ecx);  // 0077FF54 push ecx
    c.ecx = c.esp;  // 0077FF55 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0077FF57 mov [esp+0x08], esp
    Push(c, 0x8218B8u);  // 0077FF5B push 0x8218B8
    CallAt(c, 0x0011EB50, 0x0077FF65);  // 0077FF60 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0077FF65 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0077FF69 push eax
    CallAt(c, 0x00764EB0, 0x0077FF6F);  // 0077FF6A call 0x00764EB0
    c.ecx = R32(c.eax);  // 0077FF6F mov ecx, [eax]
    c.edx = R32(0x922078u);  // 0077FF71 mov edx, [0x00922078]
    c.esp = c.esp + 0x8u;  // 0077FF77 add esp, 0x08
    Push(c, c.ecx);  // 0077FF7A push ecx
    Push(c, c.ecx);  // 0077FF7B push ecx
    c.ecx = R32(c.edx + 0x870u);  // 0077FF7C mov ecx, [edx+0x870]
    c.eax = c.esp;  // 0077FF82 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0077FF84 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0077FF88 mov [eax], ecx
    CallAt(c, 0x00766BA0, 0x0077FF8F);  // 0077FF8A call 0x00766BA0
    c.esp = c.esp + 0x4u;  // 0077FF8F add esp, 0x04
    c.ecx = c.esp;  // 0077FF92 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0077FF94 mov [esp+0x0C], esp
    Push(c, 0x821898u);  // 0077FF98 push 0x821898
    CallAt(c, 0x0011EB50, 0x0077FFA2);  // 0077FF9D call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0077FFA2 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0077FFA6 push edx
    CallAt(c, 0x00764EB0, 0x0077FFAC);  // 0077FFA7 call 0x00764EB0
    c.eax = R32(c.eax);  // 0077FFAC mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 0077FFAE add esp, 0x08
    Push(c, c.eax);  // 0077FFB1 push eax
    Push(c, c.ecx);  // 0077FFB2 push ecx
    c.ecx = R32(0x922078u);  // 0077FFB3 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x874u);  // 0077FFB9 mov edx, [ecx+0x874]
    c.eax = c.esp;  // 0077FFBF mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0077FFC1 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0077FFC5 mov [eax], edx
    CallAt(c, 0x00766BA0, 0x0077FFCC);  // 0077FFC7 call 0x00766BA0
    c.ecx = R32(0x922078u);  // 0077FFCC mov ecx, [0x00922078]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x90Fu)));  // 0077FFD2 mov al, byte ptr [ecx+0x90F]
    c.esp = c.esp + 0x8u;  // 0077FFD8 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0077FFDD jnz 0x0077FFF9
        c.eax = 0xB3860EC8u;  // 0077FFDF mov eax, 0xB3860EC8
        Push(c, c.eax);  // 0077FFE4 push eax
        Push(c, c.ecx);  // 0077FFE5 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 0077FFE6 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 0077FFE9 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0077FFEB mov [esp+0x10], esp
        W32(c.eax, c.ecx);  // 0077FFEF mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0077FFF6);  // 0077FFF1 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0077FFF6 add esp, 0x08
    }
    Push(c, c.ecx);  // 0077FFF9 push ecx
    c.ecx = c.esp;  // 0077FFFA mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0077FFFC mov [esp+0x0C], esp
    Push(c, 0x821888u);  // 00780000 push 0x821888
    CallAt(c, 0x0011EB50, 0x0078000A);  // 00780005 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0078000A lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0078000E push edx
    CallAt(c, 0x00764E40, 0x00780014);  // 0078000F call 0x00764E40
    c.eax = R32(c.eax);  // 00780014 mov eax, [eax]
    Push(c, c.eax);  // 00780016 push eax
    c.ecx = c.esp + 0x18u;  // 00780017 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0078001B push ecx
    CallAt(c, R32(0x922B20u), 0x00780022);  // 0078001C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00780022 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00780024 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00780027 mov eax, [eax+0x08]
    c.esp = c.esp + 0xCu;  // 0078002A add esp, 0x0C
    c.esi = c.esp;  // 0078002D mov esi, esp
    W8(c.esi, uint8_t(0x1u));  // 0078002F mov byte ptr [esi], 0x01
    c.esp = c.esp - 0xCu;  // 00780032 sub esp, 0x0C
    c.esi = c.esp;  // 00780035 mov esi, esp
    W32(c.esi, c.ecx);  // 00780037 mov [esi], ecx
    W32(c.esi + 0x4u, c.edx);  // 00780039 mov [esi+0x04], edx
    W32(c.esi + 0x8u, c.eax);  // 0078003C mov [esi+0x08], eax
    CallAt(c, 0x007749F0, 0x00780044);  // 0078003F call 0x007749F0
    c.edx = R32(0x922078u);  // 00780044 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x868u);  // 0078004A mov eax, [edx+0x868]
    Push(c, 0xEDC6DDD3u);  // 00780050 push 0xEDC6DDD3
    Push(c, c.eax);  // 00780055 push eax
    CallAt(c, R32(0x9221A4u), 0x0078005C);  // 00780056 call [0x009221A4]
    c.ecx = R32(0x922078u);  // 0078005C mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x930u);  // 00780062 mov edx, [ecx+0x930]
    Push(c, 0xEDC6DDD3u);  // 00780068 push 0xEDC6DDD3
    Push(c, c.edx);  // 0078006D push edx
    CallAt(c, R32(0x9221A4u), 0x00780074);  // 0078006E call [0x009221A4]
    c.eax = R32(0x922078u);  // 00780074 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x8D0u);  // 00780079 mov ecx, [eax+0x8D0]
    Push(c, 0xEDC6DDD3u);  // 0078007F push 0xEDC6DDD3
    Push(c, c.ecx);  // 00780084 push ecx
    CallAt(c, R32(0x9221A4u), 0x0078008B);  // 00780085 call [0x009221A4]
    c.eax = R32(0x922078u);  // 0078008B mov eax, [0x00922078]
    c.esp = c.esp + 0x28u;  // 00780090 add esp, 0x28
    if (c.eax != 0) {  // 00780095 jz 0x0078009C
        c.eax = c.eax + 0x4u;  // 00780097 add eax, 0x04
        goto loc_0078009E;  // 0078009A jmp 0x0078009E
    }
    c.eax = 0u;  // 0078009C xor eax, eax
loc_0078009E:
    c.esi = R32(c.eax);  // 0078009E mov esi, [eax]
    Push(c, 0xCu);  // 007800A0 push 0x0C
    CallAt(c, R32(0x922928u), 0x007800A8);  // 007800A2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007800A8 add esp, 0x04
    if (c.eax != 0) {  // 007800AD jz 0x007800C1
        W32(c.eax, 0x7F5BA0u);  // 007800AF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x77FC90u);  // 007800B5 mov dword ptr [eax+0x04], 0x77FC90
        W32(c.eax + 0x8u, c.esi);  // 007800BC mov [eax+0x08], esi
        goto loc_007800C3;  // 007800BF jmp 0x007800C3
    }
    c.eax = 0u;  // 007800C1 xor eax, eax
loc_007800C3:
    Push(c, 0x0u);  // 007800C3 push 0x00
    Push(c, c.eax);  // 007800C5 push eax
    Push(c, c.esi);  // 007800C6 push esi
    Push(c, 0x0u);  // 007800C7 push 0x00
    Push(c, 0x0u);  // 007800C9 push 0x00
    Push(c, 0x0u);  // 007800CB push 0x00
    CallAt(c, R32(0x92216Cu), 0x007800D3);  // 007800CD call [0x0092216C]
    c.eax = R32(c.esp + 0x34u);  // 007800D3 mov eax, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 007800D7 add esp, 0x18
    W32(c.eax, 0x0u);  // 007800DA mov dword ptr [eax], 0x00
    c.esi = Pop(c);  // 007800E0 pop esi
    c.esp = c.esp + 0x14u;  // 007800E1 add esp, 0x14
    return Ret(c);  // 007800E4 ret
}

// BroLvl_buchholz_SpawnCleanupGuys2_WaitLoop_780B90 (00780B90): a piece of Bro_buchholz_event3__SpawnCleanupGuys2 (+0x170); the texts walkdist, ev4_chain1; calls BroLvl_buchholz_SentientsInArray, ScriptString_FromText, BroLvl_buchholz_FollowTankAiSettings, ScrField_Default_2F68C7A5, Scr_Wait, BroLvl_buchholz_SetSightFlagsLoop, DynArray_Resize; the script interface's 0x922928, 0x92216C, 0x92268C; a loop
void BroLvl_buchholz_SpawnCleanupGuys2_WaitLoop_780B90(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00780B90 push ecx
    c.eax = R32(0x922078u);  // 00780B91 mov eax, [0x00922078]
    W8(c.eax + 0x8A4u, uint8_t(0x0u));  // 00780B96 mov byte ptr [eax+0x8A4], 0x00
    c.ecx = R32(0x922078u);  // 00780B9D mov ecx, [0x00922078]
    W8(c.ecx + 0x8A5u, uint8_t(0x0u));  // 00780BA3 mov byte ptr [ecx+0x8A5], 0x00
    c.eax = R32(0x922078u);  // 00780BAA mov eax, [0x00922078]
    ua = c.eax;
    Push(c, c.esi);  // 00780BB1 push esi
    Push(c, c.edi);  // 00780BB2 push edi
    if (ua != 0) {  // 00780BB3 jz 0x00780BBA
        c.eax = c.eax + 0x4u;  // 00780BB5 add eax, 0x04
        goto loc_00780BBC;  // 00780BB8 jmp 0x00780BBC
    }
    c.eax = 0u;  // 00780BBA xor eax, eax
loc_00780BBC:
    c.esi = R32(c.eax);  // 00780BBC mov esi, [eax]
    Push(c, 0xCu);  // 00780BBE push 0x0C
    CallAt(c, R32(0x922928u), 0x00780BC6);  // 00780BC0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00780BC6 add esp, 0x04
    if (c.eax != 0) {  // 00780BCB jz 0x00780BDF
        W32(c.eax, 0x7F5BA0u);  // 00780BCD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x771D50u);  // 00780BD3 mov dword ptr [eax+0x04], 0x771D50
        W32(c.eax + 0x8u, c.esi);  // 00780BDA mov [eax+0x08], esi
        goto loc_00780BE1;  // 00780BDD jmp 0x00780BE1
    }
    c.eax = 0u;  // 00780BDF xor eax, eax
loc_00780BE1:
    Push(c, 0x0u);  // 00780BE1 push 0x00
    Push(c, c.eax);  // 00780BE3 push eax
    Push(c, c.esi);  // 00780BE4 push esi
    Push(c, 0x0u);  // 00780BE5 push 0x00
    Push(c, 0x0u);  // 00780BE7 push 0x00
    Push(c, 0x0u);  // 00780BE9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00780BF1);  // 00780BEB call [0x0092216C]
    c.eax = R32(0x922078u);  // 00780BF1 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 00780BF6 add esp, 0x18
    if (c.eax != 0) {  // 00780BFB jz 0x00780C02
        c.eax = c.eax + 0x4u;  // 00780BFD add eax, 0x04
        goto loc_00780C04;  // 00780C00 jmp 0x00780C04
    }
    c.eax = 0u;  // 00780C02 xor eax, eax
loc_00780C04:
    c.esi = R32(c.eax);  // 00780C04 mov esi, [eax]
    Push(c, 0xCu);  // 00780C06 push 0x0C
    CallAt(c, R32(0x922928u), 0x00780C0E);  // 00780C08 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00780C0E add esp, 0x04
    if (c.eax != 0) {  // 00780C13 jz 0x00780C27
        W32(c.eax, 0x7F5BA0u);  // 00780C15 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x77F250u);  // 00780C1B mov dword ptr [eax+0x04], 0x77F250
        W32(c.eax + 0x8u, c.esi);  // 00780C22 mov [eax+0x08], esi
        goto loc_00780C29;  // 00780C25 jmp 0x00780C29
    }
    c.eax = 0u;  // 00780C27 xor eax, eax
loc_00780C29:
    Push(c, 0x0u);  // 00780C29 push 0x00
    Push(c, c.eax);  // 00780C2B push eax
    Push(c, c.esi);  // 00780C2C push esi
    Push(c, 0x0u);  // 00780C2D push 0x00
    Push(c, 0x0u);  // 00780C2F push 0x00
    Push(c, 0x0u);  // 00780C31 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00780C39);  // 00780C33 call [0x0092216C]
    c.edx = R32(0x92208Cu);  // 00780C39 mov edx, [0x0092208C]
    c.esp = c.esp + 0x14u;  // 00780C3F add esp, 0x14
    c.eax = c.esp;  // 00780C42 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00780C44 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00780C48 mov [eax], edx
    CallAt(c, 0x00767300, 0x00780C4F);  // 00780C4A call 0x00767300
    c.eax = R32(0x922078u);  // 00780C4F mov eax, [0x00922078]
    c.esp = c.esp + 0x4u;  // 00780C54 add esp, 0x04
    if (c.eax != 0) {  // 00780C59 jz 0x00780C60
        c.esi = c.eax + 0x4u;  // 00780C5B lea esi, [eax+0x04]
        goto loc_00780C62;  // 00780C5E jmp 0x00780C62
    }
    c.esi = 0u;  // 00780C60 xor esi, esi
loc_00780C62:
    Push(c, c.ecx);  // 00780C62 push ecx
    W32(c.esp + 0xCu, c.esp);  // 00780C63 mov [esp+0x0C], esp
    c.eax = c.esp;  // 00780C67 mov eax, esp
    Push(c, c.ecx);  // 00780C69 push ecx
    c.ecx = c.esp;  // 00780C6A mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00780C6C mov [esp+0x10], esp
    Push(c, 0x820894u);  // 00780C70 push 0x820894
    W32(c.eax, 0x10u);  // 00780C75 mov dword ptr [eax], 0x10
    CallAt(c, 0x0011EB50, 0x00780C80);  // 00780C7B call 0x0011EB50
    Push(c, c.ecx);  // 00780C80 push ecx
    c.ecx = R32(c.esi);  // 00780C81 mov ecx, [esi]
    c.eax = c.esp;  // 00780C83 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00780C85 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00780C89 mov [eax], ecx
    CallAt(c, 0x00767440, 0x00780C90);  // 00780C8B call 0x00767440
    c.edx = R32(0x922078u);  // 00780C90 mov edx, [0x00922078]
    c.ecx = R32(c.edx + 0x878u);  // 00780C96 mov ecx, [edx+0x878]
    c.esp = c.esp + 0x8u;  // 00780C9C add esp, 0x08
    c.eax = c.esp;  // 00780C9F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00780CA1 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00780CA5 mov [eax], ecx
    CallAt(c, 0x00134E60, 0x00780CAC);  // 00780CA7 call 0x00134E60
    Push(c, 0x40000000u);  // 00780CAC push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00780CB6);  // 00780CB1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00780CB6 add esp, 0x04
    c.ecx = c.esp;  // 00780CB9 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00780CBB mov [esp+0x0C], esp
    Push(c, 0x8219A4u);  // 00780CBF push 0x8219A4
    CallAt(c, 0x0011EB50, 0x00780CC9);  // 00780CC4 call 0x0011EB50
    CallAt(c, 0x007669E0, 0x00780CCE);  // 00780CC9 call 0x007669E0
    c.eax = R32(0x922078u);  // 00780CCE mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 00780CD3 mov ecx, [eax+0x924]
    c.esp = c.esp + 0x4u;  // 00780CD9 add esp, 0x04
    c.esi = 0u;  // 00780CDC xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_00780D24;  // 00780CE0 jle 0x00780D24
loc_00780CE2:
    c.edi = c.eax + 0x91Cu;  // 00780CE2 lea edi, [eax+0x91C]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00780CEB jb 0x00780CFC
        c.eax = c.esi + 0x1u;  // 00780CED lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00780CF0 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00780CF3 push ecx
        Push(c, c.eax);  // 00780CF4 push eax
        c.ecx = c.edi;  // 00780CF5 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00780CFC);  // 00780CF7 call 0x00015A90
    }
    c.edx = R32(c.edi);  // 00780CFC mov edx, [edi]
    c.ecx = R32(0x92208Cu);  // 00780CFE mov ecx, [0x0092208C]
    c.eax = c.edx + c.esi * 4;  // 00780D04 lea eax, [edx+esi*4]
    c.edx = R32(c.eax);  // 00780D07 mov edx, [eax]
    Push(c, c.ecx);  // 00780D09 push ecx
    Push(c, c.edx);  // 00780D0A push edx
    CallAt(c, R32(0x92268Cu), 0x00780D11);  // 00780D0B call [0x0092268C]
    c.eax = R32(0x922078u);  // 00780D11 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 00780D16 mov ecx, [eax+0x924]
    c.esp = c.esp + 0x8u;  // 00780D1C add esp, 0x08
    c.esi = c.esi + 1u;  // 00780D1F inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_00780CE2;  // 00780D22 jl 0x00780CE2
loc_00780D24:
    c.edi = Pop(c);  // 00780D24 pop edi
    c.esi = Pop(c);  // 00780D25 pop esi
    c.ecx = Pop(c);  // 00780D26 pop ecx
    return Ret(c);  // 00780D27 ret
}

// BroLvl_buchholz_Event11Start_WaitOnObject_7814C0 (007814C0): the texts buchholz_zone11, event11_start, BUC_ADDL07_DEL_Sergeantt; calls ScriptString_FromText, Scr_WaitOnObject, ScriptString_Release, BroLvl_buchholz_GetEntArrayFirst, Scr_WaitTill, BroLvl_buchholz_AddObjective; the script interface's 0x922494, 0x92220C, 0x922928, 0x92216C; an SEH frame
void BroLvl_buchholz_Event11Start_WaitOnObject_7814C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007814C0 push 0xFFFFFFFF
    Push(c, 0x3690E7u);  // 007814C2 push 0x3690E7
    c.eax = R32(c.fs_base);  // 007814C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007814CD push eax
    W32(c.fs_base, c.esp);  // 007814CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 007814D5 sub esp, 0x14
    Push(c, c.esi);  // 007814D8 push esi
    Push(c, 0x82097Cu);  // 007814D9 push 0x82097C
    c.ecx = c.esp + 0x8u;  // 007814DE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007814E7);  // 007814E2 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 007814E7 lea eax, [esp+0x04]
    Push(c, c.eax);  // 007814EB push eax
    W32(c.esp + 0x24u, 0x0u);  // 007814EC mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x922494u), 0x007814FA);  // 007814F4 call [0x00922494]
    Push(c, c.eax);  // 007814FA push eax
    CallAt(c, 0x0011E780, 0x00781500);  // 007814FB call 0x0011E780
    c.esi = c.esi | 0xFFFFFFFFu;  // 00781500 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00781503 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00781506 lea ecx, [esp+0x04]
    W32(c.esp + 0x20u, c.esi);  // 0078150A mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00781513);  // 0078150E call 0x0011D640
    Push(c, c.ecx);  // 00781513 push ecx
    c.ecx = c.esp;  // 00781514 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00781516 mov [esp+0x08], esp
    Push(c, 0x82096Cu);  // 0078151A push 0x82096C
    CallAt(c, 0x0011EB50, 0x00781524);  // 0078151F call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 00781524 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00781528 push ecx
    CallAt(c, 0x00764E40, 0x0078152E);  // 00781529 call 0x00764E40
    c.edx = R32(c.esp + 0xCu);  // 0078152E mov edx, [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 00781532 add esp, 0x08
    c.eax = 0xE2A210CFu;  // 00781535 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0078153A push eax
    Push(c, c.ecx);  // 0078153B push ecx
    c.eax = c.esp;  // 0078153C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0078153E mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00781542 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00781549);  // 00781544 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00781549 add esp, 0x08
    Push(c, 0x821A50u);  // 0078154C push 0x821A50
    c.ecx = c.esp + 0x8u;  // 00781551 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0078155A);  // 00781555 call 0x0011EB50
    c.ecx = R32(0x92208Cu);  // 0078155A mov ecx, [0x0092208C]
    Push(c, 0x0u);  // 00781560 push 0x00
    Push(c, 0xF7458E42u);  // 00781562 push 0xF7458E42
    c.eax = c.esp + 0xCu;  // 00781567 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0078156B push eax
    Push(c, c.ecx);  // 0078156C push ecx
    W32(c.esp + 0x30u, 0x1u);  // 0078156D mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x92220Cu), 0x0078157B);  // 00781575 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0078157B add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0078157E lea ecx, [esp+0x04]
    W32(c.esp + 0x20u, c.esi);  // 00781582 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x0078158B);  // 00781586 call 0x0011D640
    LoadSS(c, 0, R32(0x7D17B4u));  // 0078158B movss xmm0, dword ptr [0x007D17B4]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00781593 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x82101Cu));  // 00781599 movss xmm0, dword ptr [0x0082101C]
    c.eax = R32(c.esp + 0xCu);  // 007815A1 mov eax, [esp+0x0C]
    c.esp = c.esp - 0xCu;  // 007815A5 sub esp, 0x0C
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007815A8 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 007815AE mov ecx, [esp+0x1C]
    c.xmm[0] = X86Xmm{};  // 007815B2 xorps xmm0, xmm0
    c.edx = c.esp;  // 007815B5 mov edx, esp
    W32(c.edx, c.eax);  // 007815B7 mov [edx], eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 007815B9 movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 007815BF mov eax, [esp+0x20]
    W32(c.edx + 0x4u, c.ecx);  // 007815C3 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 007815C6 push ecx
    W32(c.edx + 0x8u, c.eax);  // 007815C7 mov [edx+0x08], eax
    c.eax = c.esp;  // 007815CA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007815CC mov [esp+0x18], esp
    W32(c.eax, 0x9u);  // 007815D0 mov dword ptr [eax], 0x09
    CallAt(c, 0x007748B0, 0x007815DB);  // 007815D6 call 0x007748B0
    c.eax = R32(0x922078u);  // 007815DB mov eax, [0x00922078]
    c.esp = c.esp + 0x10u;  // 007815E0 add esp, 0x10
    if (c.eax != 0) {  // 007815E5 jz 0x007815EC
        c.eax = c.eax + 0x4u;  // 007815E7 add eax, 0x04
        goto loc_007815EE;  // 007815EA jmp 0x007815EE
    }
    c.eax = 0u;  // 007815EC xor eax, eax
loc_007815EE:
    c.esi = R32(c.eax);  // 007815EE mov esi, [eax]
    Push(c, 0xCu);  // 007815F0 push 0x0C
    CallAt(c, R32(0x922928u), 0x007815F8);  // 007815F2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007815F8 add esp, 0x04
    if (c.eax != 0) {  // 007815FD jz 0x00781611
        W32(c.eax, 0x7F5BA0u);  // 007815FF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x77FA60u);  // 00781605 mov dword ptr [eax+0x04], 0x77FA60
        W32(c.eax + 0x8u, c.esi);  // 0078160C mov [eax+0x08], esi
        goto loc_00781613;  // 0078160F jmp 0x00781613
    }
    c.eax = 0u;  // 00781611 xor eax, eax
loc_00781613:
    Push(c, 0x0u);  // 00781613 push 0x00
    Push(c, c.eax);  // 00781615 push eax
    Push(c, c.esi);  // 00781616 push esi
    Push(c, 0x0u);  // 00781617 push 0x00
    Push(c, 0x0u);  // 00781619 push 0x00
    Push(c, 0x0u);  // 0078161B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00781623);  // 0078161D call [0x0092216C]
    c.eax = R32(0x922078u);  // 00781623 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 00781628 add esp, 0x18
    if (c.eax != 0) {  // 0078162D jz 0x00781634
        c.eax = c.eax + 0x4u;  // 0078162F add eax, 0x04
        goto loc_00781636;  // 00781632 jmp 0x00781636
    }
    c.eax = 0u;  // 00781634 xor eax, eax
loc_00781636:
    c.esi = R32(c.eax);  // 00781636 mov esi, [eax]
    Push(c, 0xCu);  // 00781638 push 0x0C
    CallAt(c, R32(0x922928u), 0x00781640);  // 0078163A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00781640 add esp, 0x04
    if (c.eax != 0) {  // 00781645 jz 0x00781659
        W32(c.eax, 0x7F5BA0u);  // 00781647 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x777AB0u);  // 0078164D mov dword ptr [eax+0x04], 0x777AB0
        W32(c.eax + 0x8u, c.esi);  // 00781654 mov [eax+0x08], esi
        goto loc_0078165B;  // 00781657 jmp 0x0078165B
    }
    c.eax = 0u;  // 00781659 xor eax, eax
loc_0078165B:
    Push(c, 0x0u);  // 0078165B push 0x00
    Push(c, c.eax);  // 0078165D push eax
    Push(c, c.esi);  // 0078165E push esi
    Push(c, 0x0u);  // 0078165F push 0x00
    Push(c, 0x0u);  // 00781661 push 0x00
    Push(c, 0x0u);  // 00781663 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0078166B);  // 00781665 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 0078166B mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 0078166F add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00781672 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00781679 pop esi
    c.esp = c.esp + 0x20u;  // 0078167A add esp, 0x20
    return Ret(c);  // 0078167D ret
}

// BroLvl_buchholz_Ev2Group1_Wait_7819C0 (007819C0): the texts ev2_group1a, ev2_group1b, BUC_ADDL01_SMI_Ihearemin; calls ScriptString_FromText, BroLvl_buchholz_HashString, BroLvl_buchholz_SpawnPathFollowers, Scr_Free, Scr_StartThread_ent_ptrvec_ORAN, Scr_Wait, ScriptString_Release; the script interface's 0x92220C; an SEH frame
void BroLvl_buchholz_Ev2Group1_Wait_7819C0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 007819C0 push 0xFFFFFFFF
    Push(c, 0x369113u);  // 007819C2 push 0x369113
    c.eax = R32(c.fs_base);  // 007819C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007819CD push eax
    W32(c.fs_base, c.esp);  // 007819CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 007819D5 sub esp, 0x20
    Push(c, 0x77FF50u);  // 007819D8 push 0x77FF50
    c.eax = 0xB9E1265Cu;  // 007819DD mov eax, 0xB9E1265C
    Push(c, c.eax);  // 007819E2 push eax
    Push(c, c.ecx);  // 007819E3 push ecx
    c.ecx = c.esp;  // 007819E4 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007819E6 mov [esp+0x10], esp
    Push(c, 0x821AE0u);  // 007819EA push 0x821AE0
    CallAt(c, 0x0011EB50, 0x007819F4);  // 007819EF call 0x0011EB50
    CallAt(c, 0x0077D260, 0x007819F9);  // 007819F4 call 0x0077D260
    LoadSS(c, 0, R32(0x83EE38u));  // 007819F9 movss xmm0, dword ptr [0x0083EE38]
    c.esp = c.esp + 0x8u;  // 00781A01 add esp, 0x08
    c.eax = c.esp;  // 00781A04 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00781A06 mov [esp+0x08], esp
    Push(c, c.ecx);  // 00781A0A push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00781A0B movss [eax], xmm0
    W32(c.esp + 0xCu, c.esp);  // 00781A0F mov [esp+0x0C], esp
    c.eax = c.esp;  // 00781A13 mov eax, esp
    Push(c, c.ecx);  // 00781A15 push ecx
    c.ecx = c.esp;  // 00781A16 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00781A18 mov [esp+0x10], esp
    Push(c, 0x821AE0u);  // 00781A1C push 0x821AE0
    W32(c.eax, 0x20u);  // 00781A21 mov dword ptr [eax], 0x20
    CallAt(c, 0x0011EB50, 0x00781A2C);  // 00781A27 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 00781A2C lea eax, [esp+0x20]
    Push(c, c.eax);  // 00781A30 push eax
    CallAt(c, 0x0077E8F0, 0x00781A36);  // 00781A31 call 0x0077E8F0
    c.eax = R32(c.esp + 0x24u);  // 00781A36 mov eax, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 00781A3A add esp, 0x10
    if (c.eax != 0) {  // 00781A3F jz 0x00781A4A
        Push(c, c.eax);  // 00781A41 push eax
        CallAt(c, 0x002F5E10, 0x00781A47);  // 00781A42 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00781A47 add esp, 0x04
    }
    Push(c, 0x760F00u);  // 00781A4A push 0x760F00
    c.eax = 0xB9E1265Cu;  // 00781A4F mov eax, 0xB9E1265C
    Push(c, c.eax);  // 00781A54 push eax
    Push(c, c.ecx);  // 00781A55 push ecx
    c.ecx = c.esp;  // 00781A56 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00781A58 mov [esp+0x10], esp
    Push(c, 0x821AD4u);  // 00781A5C push 0x821AD4
    CallAt(c, 0x0011EB50, 0x00781A66);  // 00781A61 call 0x0011EB50
    CallAt(c, 0x0077D260, 0x00781A6B);  // 00781A66 call 0x0077D260
    LoadSS(c, 0, R32(0x83EE38u));  // 00781A6B movss xmm0, dword ptr [0x0083EE38]
    c.esp = c.esp + 0x8u;  // 00781A73 add esp, 0x08
    c.eax = c.esp;  // 00781A76 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00781A78 mov [esp+0x08], esp
    Push(c, c.ecx);  // 00781A7C push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00781A7D movss [eax], xmm0
    W32(c.esp + 0xCu, c.esp);  // 00781A81 mov [esp+0x0C], esp
    c.eax = c.esp;  // 00781A85 mov eax, esp
    Push(c, c.ecx);  // 00781A87 push ecx
    c.ecx = c.esp;  // 00781A88 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00781A8A mov [esp+0x10], esp
    Push(c, 0x821AD4u);  // 00781A8E push 0x821AD4
    W32(c.eax, 0x20u);  // 00781A93 mov dword ptr [eax], 0x20
    CallAt(c, 0x0011EB50, 0x00781A9E);  // 00781A99 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00781A9E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00781AA2 push ecx
    CallAt(c, 0x0077E8F0, 0x00781AA8);  // 00781AA3 call 0x0077E8F0
    c.esp = c.esp + 0x10u;  // 00781AA8 add esp, 0x10
    c.eax = R32(0x922078u);  // 00781AAB mov eax, [0x00922078]
    ua = c.eax;
    W32(c.esp + 0x28u, 0x0u);  // 00781AB2 mov dword ptr [esp+0x28], 0x00
    if (ua != 0) {  // 00781ABA jz 0x00781AC1
        c.ecx = c.eax + 0x4u;  // 00781ABC lea ecx, [eax+0x04]
        goto loc_00781AC3;  // 00781ABF jmp 0x00781AC3
    }
    c.ecx = 0u;  // 00781AC1 xor ecx, ecx
loc_00781AC3:
    c.edx = c.esp + 0x8u;  // 00781AC3 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00781AC7 push edx
    Push(c, c.ecx);  // 00781AC8 push ecx
    c.ecx = R32(c.ecx);  // 00781AC9 mov ecx, [ecx]
    c.eax = c.esp;  // 00781ACB mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00781ACD mov [esp+0x0C], esp
    Push(c, 0x7753C0u);  // 00781AD1 push 0x7753C0
    Push(c, 0x0u);  // 00781AD6 push 0x00
    Push(c, 0x0u);  // 00781AD8 push 0x00
    Push(c, 0x0u);  // 00781ADA push 0x00
    Push(c, 0x0u);  // 00781ADC push 0x00
    W32(c.eax, c.ecx);  // 00781ADE mov [eax], ecx
    CallAt(c, 0x004B1850, 0x00781AE5);  // 00781AE0 call 0x004B1850
    Push(c, 0x40800000u);  // 00781AE5 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00781AEF);  // 00781AEA call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 00781AEF add esp, 0x20
    Push(c, 0x821AB8u);  // 00781AF2 push 0x821AB8
    c.ecx = c.esp + 0x4u;  // 00781AF7 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00781B00);  // 00781AFB call 0x0011EB50
    c.edx = R32(0x922078u);  // 00781B00 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x8D0u);  // 00781B06 mov eax, [edx+0x8D0]
    Push(c, 0x0u);  // 00781B0C push 0x00
    Push(c, 0xF7458E42u);  // 00781B0E push 0xF7458E42
    c.ecx = c.esp + 0x8u;  // 00781B13 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00781B17 push ecx
    Push(c, c.eax);  // 00781B18 push eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00781B19 mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x92220Cu), 0x00781B24);  // 00781B1E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00781B24 add esp, 0x10
    c.ecx = c.esp;  // 00781B27 lea ecx, [esp]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 00781B2A mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x00781B34);  // 00781B2F call 0x0011D640
    c.eax = R32(c.esp + 0x8u);  // 00781B34 mov eax, [esp+0x08]
    ua = c.eax;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00781B3A mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != 0) {  // 00781B42 jz 0x00781B4D
        Push(c, c.eax);  // 00781B44 push eax
        CallAt(c, 0x002F5E10, 0x00781B4A);  // 00781B45 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00781B4A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 00781B4D mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 00781B51 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x2Cu;  // 00781B58 add esp, 0x2C
    return Ret(c);  // 00781B5B ret
}

// BroLvl_buchholz_WaitTill_764AB0 (00764AB0): the texts fake_target; calls Scr_WaitTill, ScrField_2E267BEB_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2C28, ScrField_2E267BEB_TUNISIA, ScriptString_Equals, ScriptString_Release, ScrField_7B6F1CB4_TUNISIA; the script interface's 0x922188; an SEH frame (the same code as BroLvl_tunisia_WaitTill_4BE880, 0x004BE880, of TUNISIA)
void BroLvl_buchholz_WaitTill_764AB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00764AB0 push 0xFFFFFFFF
    Push(c, 0x367CB0u);  // 00764AB2 push 0x367CB0
    c.eax = R32(c.fs_base);  // 00764AB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00764ABD push eax
    W32(c.fs_base, c.esp);  // 00764ABE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00764AC5 sub esp, 0x0C
    Push(c, c.ebx);  // 00764AC8 push ebx
    Push(c, c.esi);  // 00764AC9 push esi
    Push(c, c.edi);  // 00764ACA push edi
    W32(c.esp + 0xCu, 0x0u);  // 00764ACB mov dword ptr [esp+0x0C], 0x00
    c.edi = R32(c.esp + 0x28u);  // 00764AD3 mov edi, [esp+0x28]
    Push(c, 0x2F9D0580u);  // 00764AD7 push 0x2F9D0580
    Push(c, c.edi);  // 00764ADC push edi
    CallAt(c, R32(0x922188u), 0x00764AE3);  // 00764ADD call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00764AE3 add esp, 0x08
    c.eax = 0x3D70A110u;  // 00764AE6 mov eax, 0x3D70A110
    Push(c, c.eax);  // 00764AEB push eax
    Push(c, c.ecx);  // 00764AEC push ecx
    c.eax = c.esp;  // 00764AED mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00764AEF mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 00764AF3 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00764AFA);  // 00764AF5 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00764AFA add esp, 0x04
    c.eax = c.esp;  // 00764AFD mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00764AFF mov [esp+0x2C], esp
    c.esi = c.esp + 0x2Cu;  // 00764B03 lea esi, [esp+0x2C]
    W32(c.eax, c.edi);  // 00764B07 mov [eax], edi
    CallAt(c, 0x00763B10, 0x00764B0E);  // 00764B09 call 0x00763B10
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00764B0E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00764B10 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00764C1A;  // 00764B15 jz 0x00764C1A
    c.eax = c.esp + 0x14u;  // 00764B1B lea eax, [esp+0x14]
    Push(c, c.eax);  // 00764B1F push eax
    Push(c, c.edi);  // 00764B20 push edi
    CallAt(c, 0x0011DB20, 0x00764B26);  // 00764B21 call 0x0011DB20
    c.esi = c.eax;  // 00764B26 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00764B28 add esp, 0x04
    if (c.esi == 0) {  // 00764B2D jnz 0x00764B34
        c.esi = 0x922E94u;  // 00764B2F mov esi, 0x922E94
    }
    Push(c, 0x2E267BEBu);  // 00764B34 push 0x2E267BEB
    c.ecx = c.esi;  // 00764B39 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00764B40);  // 00764B3B call 0x0011DB70
    if (c.eax == 0) {  // 00764B42 jnz 0x00764B51
        Push(c, c.eax);  // 00764B44 push eax
        Push(c, 0x2E267BEBu);  // 00764B45 push 0x2E267BEB
        c.ecx = c.esi;  // 00764B4A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00764B51);  // 00764B4C call 0x0011EA10
    }
    c.ecx = c.eax;  // 00764B51 mov ecx, eax
    CallAt(c, 0x0011A0D0, 0x00764B58);  // 00764B53 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ebx = 0x1u;  // 00764B5B mov ebx, 0x01
    W32(c.esp + 0x20u, 0x0u);  // 00764B60 mov dword ptr [esp+0x20], 0x00
    W32(c.esp + 0xCu, c.ebx);  // 00764B68 mov [esp+0x0C], ebx
    if (ua != ub) {  // 00764B6C jz 0x00764BAF
        c.ecx = c.esp + 0x10u;  // 00764B6E lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00764B72 push ecx
        Push(c, c.ecx);  // 00764B73 push ecx
        c.eax = c.esp;  // 00764B74 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 00764B76 mov [esp+0x30], esp
        W32(c.eax, c.edi);  // 00764B7A mov [eax], edi
        CallAt(c, 0x00763AC0, 0x00764B81);  // 00764B7C call 0x00763AC0
        c.esp = c.esp + 0x4u;  // 00764B81 add esp, 0x04
        c.ecx = c.eax;  // 00764B84 mov ecx, eax
        CallAt(c, 0x0011A0D0, 0x00764B8B);  // 00764B86 call 0x0011A0D0
        W32(c.esp + 0x20u, c.ebx);  // 00764B8B mov [esp+0x20], ebx
        Push(c, 0x7F7958u);  // 00764B8F push 0x7F7958
        c.ebx = 0x3u;  // 00764B94 mov ebx, 0x03
        Push(c, c.eax);  // 00764B99 push eax
        W32(c.esp + 0x14u, c.ebx);  // 00764B9A mov [esp+0x14], ebx
        CallAt(c, 0x0011D7C0, 0x00764BA3);  // 00764B9E call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00764BA3 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x28u, uint8_t(0x1u));  // 00764BA8 mov byte ptr [esp+0x28], 0x01
        if (ua == 0) goto loc_00764BB4;  // 00764BAD jz 0x00764BB4
    }
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 00764BAF mov byte ptr [esp+0x28], 0x00
loc_00764BB4:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x20u, 0x0u);  // 00764BB7 mov dword ptr [esp+0x20], 0x00
    if ((ua & ub) != 0) {  // 00764BBF jz 0x00764BD1
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 00764BC1 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x10u;  // 00764BC4 lea ecx, [esp+0x10]
        W32(c.esp + 0xCu, c.ebx);  // 00764BC8 mov [esp+0x0C], ebx
        CallAt(c, 0x0011D640, 0x00764BD1);  // 00764BCC call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00764BD4 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if ((ua & ub) != 0) {  // 00764BDC jz 0x00764BE7
        c.ecx = c.esp + 0x14u;  // 00764BDE lea ecx, [esp+0x14]
        CallAt(c, 0x0011D640, 0x00764BE7);  // 00764BE2 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x28u)));  // 00764BE7 mov al, byte ptr [esp+0x28]
    if ((c.eax & 0xFF) != 0) {  // 00764BED jz 0x00764C06
        c.eax = 0x36CA8C2Cu;  // 00764BEF mov eax, 0x36CA8C2C
        Push(c, c.eax);  // 00764BF4 push eax
        Push(c, c.ecx);  // 00764BF5 push ecx
        c.eax = c.esp;  // 00764BF6 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 00764BF8 mov [esp+0x30], esp
        W32(c.eax, c.edi);  // 00764BFC mov [eax], edi
        CallAt(c, 0x0011E570, 0x00764C03);  // 00764BFE call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00764C03 add esp, 0x08
    }
    Push(c, c.ecx);  // 00764C06 push ecx
    c.eax = c.esp;  // 00764C07 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00764C09 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 00764C0D mov [eax], edi
    CallAt(c, 0x00763E00, 0x00764C14);  // 00764C0F call 0x00763E00
    c.esp = c.esp + 0x4u;  // 00764C14 add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 00764C17 mov byte ptr [eax], 0x01
loc_00764C1A:
    c.ecx = R32(c.esp + 0x18u);  // 00764C1A mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00764C1E pop edi
    c.esi = Pop(c);  // 00764C1F pop esi
    W32(c.fs_base, c.ecx);  // 00764C20 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00764C27 pop ebx
    c.esp = c.esp + 0x18u;  // 00764C28 add esp, 0x18
    return Ret(c);  // 00764C2B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00764C30) { decomp::BroLvl_buchholz_WaitTill_764C30(ctx); }
DECOMP_FUNC(007685C0) { decomp::BroLvl_buchholz_WaitLoop_7685C0(ctx); }
DECOMP_FUNC(0076A450) { decomp::BroLvl_buchholz_PanzerIVDeath_2_RunOn_76A450(ctx); }
DECOMP_FUNC(0076BB40) { decomp::BroLvl_buchholz_Wait_76BB40(ctx); }
DECOMP_FUNC(0077A16A) { decomp::BroLvl_buchholz_WaitTillLoop_77A16A(ctx); }
DECOMP_FUNC(0077B060) { decomp::BroLvl_buchholz_WaitFrames_77B060(ctx); }
DECOMP_FUNC(0077FF50) { decomp::BroLvl_buchholz_WaitTill_77FF50(ctx); }
DECOMP_FUNC(00780B90) { decomp::BroLvl_buchholz_SpawnCleanupGuys2_WaitLoop_780B90(ctx); }
DECOMP_FUNC(007814C0) { decomp::BroLvl_buchholz_Event11Start_WaitOnObject_7814C0(ctx); }
DECOMP_FUNC(007819C0) { decomp::BroLvl_buchholz_Ev2Group1_Wait_7819C0(ctx); }
DECOMP_FUNC(00764AB0) { decomp::BroLvl_buchholz_WaitTill_764AB0(ctx); }
