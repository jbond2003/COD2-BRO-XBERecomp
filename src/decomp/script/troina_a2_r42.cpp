// script / TROINA mission section, agent 2 round 42: troina level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_troina_EndOn_Wait_SQD_HAW_MVT_08_MoveMove (00665A40): calls the script interface's Scr_EndOn, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_MVT_08_MoveMove"), Scr_Wait, the script interface's Scr_RandomFloatRange, the script interface's Scr_Cos, the script interface's Scr_Sin, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetHealth (2 times), BroScr_MortarThinkWithDefaults, Scr_Wait, the script interface's Scr_RandomFloatRange, the script interface's Scr_Cos, the script interface's Scr_Sin, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetHealth (2 times), BroScr_MortarThinkWithDefaults, Scr_Wait, the script interface's ScrEnt_GetHealth (2 times), BroScr_MortarThinkWithDefaults; in an SEH frame, its script strings released
void BroLvl_troina_EndOn_Wait_SQD_HAW_MVT_08_MoveMove(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00665A40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00665A46 push 0xFFFFFFFF
    Push(c, 0x358E30u);  // 00665A48 push 0x358E30
    Push(c, c.eax);  // 00665A4D push eax
    c.eax = R32(0x921F4Cu);  // 00665A4E mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 00665A53 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 00665A5A sub esp, 0x60
    ua = c.eax;
    Push(c, c.esi);  // 00665A5F push esi
    Push(c, c.edi);  // 00665A60 push edi
    if (ua != 0) {  // 00665A61 jz 0x00665A68
        c.eax = c.eax + 0x4u;  // 00665A63 add eax, 0x04
        goto loc_00665A6A;  // 00665A66 jmp 0x00665A6A
    }
    c.eax = 0u;  // 00665A68 xor eax, eax
loc_00665A6A:
    c.eax = R32(c.eax);  // 00665A6A mov eax, [eax]
    Push(c, 0x443DC4FCu);  // 00665A6C push 0x443DC4FC
    Push(c, c.eax);  // 00665A71 push eax
    CallAt(c, R32(0x922188u), 0x00665A78);  // 00665A72 call [0x00922188]
    c.eax = R32(c.esp + 0x84u);  // 00665A78 mov eax, [esp+0x84]
    W32(c.esp + 0x1Cu, c.eax);  // 00665A7F mov [esp+0x1C], eax
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00665A83 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA8u));  // 00665A89 mulss xmm0, [0x0083EBA8]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED74u));  // 00665A91 mulss xmm0, [0x0083ED74]
    c.esp = c.esp + 0x4u;  // 00665A99 add esp, 0x04
    W32(c.esp, c.xmm[0].u[0]);  // 00665A9C movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x00665AA6);  // 00665AA1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00665AA6 add esp, 0x04
    Push(c, 0x80ADF8u);  // 00665AA9 push 0x80ADF8
    c.ecx = c.esp + 0x14u;  // 00665AAE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00665AB7);  // 00665AB2 call 0x0011EB50
    c.ecx = R32(0x921F4Cu);  // 00665AB7 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8E8u);  // 00665ABD mov eax, [ecx+0x8E8]
    Push(c, 0x0u);  // 00665AC3 push 0x00
    Push(c, 0x3A873F32u);  // 00665AC5 push 0x3A873F32
    c.edx = c.esp + 0x18u;  // 00665ACA lea edx, [esp+0x18]
    Push(c, c.edx);  // 00665ACE push edx
    Push(c, c.eax);  // 00665ACF push eax
    W32(c.esp + 0x80u, 0x0u);  // 00665AD0 mov dword ptr [esp+0x80], 0x00
    CallAt(c, R32(0x92220Cu), 0x00665AE1);  // 00665ADB call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00665AE1 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00665AE4 lea ecx, [esp+0x10]
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 00665AE8 mov dword ptr [esp+0x70], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00665AF5);  // 00665AF0 call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 00665AF5 movss xmm0, dword ptr [esp+0x7C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED74u));  // 00665AFB mulss xmm0, [0x0083ED74]
    Push(c, c.ecx);  // 00665B03 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00665B04 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x00665B0E);  // 00665B09 call 0x0011E4F0
    Push(c, 0x43B40000u);  // 00665B0E push 0x43B40000
    Push(c, 0x0u);  // 00665B13 push 0x00
    CallAt(c, R32(0x922238u), 0x00665B1B);  // 00665B15 call [0x00922238]
    FstpF(c, c.esp + 0x14u);  // 00665B1B fstp [esp+0x14]
    c.esi = R32(c.esp + 0x14u);  // 00665B1F mov esi, [esp+0x14]
    Push(c, c.esi);  // 00665B23 push esi
    CallAt(c, R32(0x922244u), 0x00665B2A);  // 00665B24 call [0x00922244]
    FstpF(c, c.esp + 0x20u);  // 00665B2A fstp [esp+0x20]
    Push(c, c.esi);  // 00665B2E push esi
    CallAt(c, R32(0x922240u), 0x00665B35);  // 00665B2F call [0x00922240]
    FstpF(c, c.esp + 0x20u);  // 00665B35 fstp [esp+0x20]
    c.esp = c.esp + 0x14u;  // 00665B39 add esp, 0x14
    Push(c, 0x83AB88u);  // 00665B3C push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 00665B41 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00665B4A);  // 00665B45 call 0x0011EB50
    c.eax = R32(c.esp + 0xCu);  // 00665B4A mov eax, [esp+0x0C]
    c.edx = R32(0x921F4Cu);  // 00665B4E mov edx, [0x00921F4C]
    LoadSS(c, 0, R32(0x83EE48u));  // 00665B54 movss xmm0, dword ptr [0x0083EE48]
    c.ecx = R32(c.esp + 0x10u);  // 00665B5C mov ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 00665B60 mov [esp+0x18], eax
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00665B64 movss xmm1, dword ptr [esp+0x18]
    c.eax = R32(c.edx + 0x7F8u);  // 00665B6A mov eax, [edx+0x7F8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00665B70 mulss xmm1, xmm0
    W32(c.esp + 0x18u, c.ecx);  // 00665B74 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00665B78 movss [esp+0x1C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00665B7E movss xmm1, dword ptr [esp+0x18]
    Push(c, c.eax);  // 00665B84 push eax
    c.ecx = c.esp + 0x54u;  // 00665B85 lea ecx, [esp+0x54]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00665B89 mulss xmm1, xmm0
    Push(c, c.ecx);  // 00665B8D push ecx
    W32(c.esp + 0x78u, 0x1u);  // 00665B8E mov dword ptr [esp+0x78], 0x01
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00665B96 movss [esp+0x4C], xmm1
    CallAt(c, R32(0x922B20u), 0x00665BA2);  // 00665B9C call [0x00922B20]
    c.edx = R32(c.eax);  // 00665BA2 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00665BA4 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00665BA7 mov [esp+0x28], edx
    c.edx = R32(c.eax + 0x8u);  // 00665BAB mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 00665BAE movss xmm2, dword ptr [esp+0x28]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x4Cu));  // 00665BB4 addss xmm2, [esp+0x4C]
    W32(c.esp + 0x2Cu, c.ecx);  // 00665BBA mov [esp+0x2C], ecx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00665BBE movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 00665BC4 addss xmm0, [esp+0x24]
    W32(c.esp + 0x30u, c.edx);  // 00665BCA mov [esp+0x30], edx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00665BCE movss xmm1, dword ptr [esp+0x30]
    Push(c, 0x0u);  // 00665BD4 push 0x00
    c.eax = c.esp + 0x38u;  // 00665BD6 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00665BDA push eax
    c.ecx = c.esp + 0x24u;  // 00665BDB lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00665BDF push ecx
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 00665BE0 movss [esp+0x40], xmm2
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00665BE6 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 00665BEC movss [esp+0x48], xmm1
    CallAt(c, R32(0x9222F0u), 0x00665BF8);  // 00665BF2 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00665BF8 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00665BFB lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00665BFF mov esi, eax
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 00665C01 mov dword ptr [esp+0x70], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00665C0E);  // 00665C09 call 0x0011D640
    LoadSS(c, 0, R32(0x83EBECu));  // 00665C0E movss xmm0, dword ptr [0x0083EBEC]
    c.eax = 0xD4F7F8B4u;  // 00665C16 mov eax, 0xD4F7F8B4
    Push(c, c.eax);  // 00665C1B push eax
    Push(c, c.ecx);  // 00665C1C push ecx
    c.eax = c.esp;  // 00665C1D mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00665C1F movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00665C23 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.esp + 0x24u, c.esp);  // 00665C2B mov [esp+0x24], esp
    Push(c, c.ecx);  // 00665C2F push ecx
    c.eax = c.esp;  // 00665C30 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00665C32 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EBF8u));  // 00665C36 movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x28u, c.esp);  // 00665C3E mov [esp+0x28], esp
    Push(c, c.ecx);  // 00665C42 push ecx
    c.eax = c.esp;  // 00665C43 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00665C45 movss [eax], xmm0
    c.edx = R32(0x921F4Cu);  // 00665C49 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x7F8u);  // 00665C4F mov eax, [edx+0x7F8]
    W32(c.esp + 0x2Cu, c.esp);  // 00665C55 mov [esp+0x2C], esp
    Push(c, c.eax);  // 00665C59 push eax
    CallAt(c, R32(0x922B90u), 0x00665C60);  // 00665C5A call [0x00922B90]
    c.ecx = R32(0x921F4Cu);  // 00665C60 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x7F8u);  // 00665C66 mov edx, [ecx+0x7F8]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00665C6C cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC24u));  // 00665C70 mulss xmm0, [0x0083EC24]
    Push(c, c.edx);  // 00665C78 push edx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00665C79 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922B90u), 0x00665C85);  // 00665C7F call [0x00922B90]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00665C85 cvtsi2ss xmm0, eax
    c.eax = R32(c.esp + 0x34u);  // 00665C89 mov eax, [esp+0x34]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC24u));  // 00665C8D mulss xmm0, [0x0083EC24]
    c.esp = c.esp + 0x8u;  // 00665C95 add esp, 0x08
    Push(c, c.eax);  // 00665C98 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00665C99 movss [esp+0x2C], xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 00665C9F mov ecx, [esp+0x2C]
    LoadSS(c, 0, R32(0x83EBECu));  // 00665CA3 movss xmm0, dword ptr [0x0083EBEC]
    Push(c, c.ecx);  // 00665CAB push ecx
    Push(c, c.ecx);  // 00665CAC push ecx
    c.eax = c.esp;  // 00665CAD mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00665CAF mov [esp+0x38], esp
    Push(c, c.ecx);  // 00665CB3 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00665CB4 movss [eax], xmm0
    c.eax = c.esp;  // 00665CB8 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00665CBA mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 00665CBE mov [eax], esi
    CallAt(c, 0x0016FA40, 0x00665CC5);  // 00665CC0 call 0x0016FA40
    x87_push(c, double(F(c.esp + 0x9Cu)));  // 00665CC5 fld [esp+0x9C]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00665CCC fmul [0x0083EB24]
    FstpF(c, c.esp + 0x3Cu);  // 00665CD2 fstp [esp+0x3C]
    c.esi = R32(c.esp + 0x3Cu);  // 00665CD6 mov esi, [esp+0x3C]
    Push(c, c.esi);  // 00665CDA push esi
    CallAt(c, 0x0011E4F0, 0x00665CE0);  // 00665CDB call 0x0011E4F0
    Push(c, 0x43B40000u);  // 00665CE0 push 0x43B40000
    Push(c, 0x0u);  // 00665CE5 push 0x00
    CallAt(c, R32(0x922238u), 0x00665CED);  // 00665CE7 call [0x00922238]
    FstpF(c, c.esp + 0x34u);  // 00665CED fstp [esp+0x34]
    c.edi = R32(c.esp + 0x34u);  // 00665CF1 mov edi, [esp+0x34]
    Push(c, c.edi);  // 00665CF5 push edi
    CallAt(c, R32(0x922244u), 0x00665CFC);  // 00665CF6 call [0x00922244]
    FstpF(c, c.esp + 0x40u);  // 00665CFC fstp [esp+0x40]
    Push(c, c.edi);  // 00665D00 push edi
    CallAt(c, R32(0x922240u), 0x00665D07);  // 00665D01 call [0x00922240]
    FstpF(c, c.esp + 0x40u);  // 00665D07 fstp [esp+0x40]
    c.esp = c.esp + 0x34u;  // 00665D0B add esp, 0x34
    Push(c, 0x83AB88u);  // 00665D0E push 0x83AB88
    c.ecx = c.esp + 0x80u;  // 00665D13 lea ecx, [esp+0x80]
    CallAt(c, 0x0011EB50, 0x00665D1F);  // 00665D1A call 0x0011EB50
    c.edx = R32(c.esp + 0xCu);  // 00665D1F mov edx, [esp+0x0C]
    c.ecx = R32(0x921F4Cu);  // 00665D23 mov ecx, [0x00921F4C]
    LoadSS(c, 0, R32(0x83EE38u));  // 00665D29 movss xmm0, dword ptr [0x0083EE38]
    c.eax = R32(c.esp + 0x10u);  // 00665D31 mov eax, [esp+0x10]
    W32(c.esp + 0x1Cu, c.edx);  // 00665D35 mov [esp+0x1C], edx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 00665D39 movss xmm1, dword ptr [esp+0x1C]
    c.edx = R32(c.ecx + 0x7F8u);  // 00665D3F mov edx, [ecx+0x7F8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00665D45 mulss xmm1, xmm0
    W32(c.esp + 0x1Cu, c.eax);  // 00665D49 mov [esp+0x1C], eax
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00665D4D movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 00665D53 movss xmm1, dword ptr [esp+0x1C]
    Push(c, c.edx);  // 00665D59 push edx
    c.eax = c.esp + 0x60u;  // 00665D5A lea eax, [esp+0x60]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00665D5E mulss xmm1, xmm0
    Push(c, c.eax);  // 00665D62 push eax
    W32(c.esp + 0x78u, 0x2u);  // 00665D63 mov dword ptr [esp+0x78], 0x02
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00665D6B movss [esp+0x4C], xmm1
    CallAt(c, R32(0x922B20u), 0x00665D77);  // 00665D71 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00665D77 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00665D79 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00665D7C mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 00665D7F mov [esp+0x28], ecx
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 00665D83 movss xmm2, dword ptr [esp+0x28]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x4Cu));  // 00665D89 addss xmm2, [esp+0x4C]
    W32(c.esp + 0x2Cu, c.edx);  // 00665D8F mov [esp+0x2C], edx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00665D93 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 00665D99 addss xmm0, [esp+0x20]
    Push(c, 0x0u);  // 00665D9F push 0x00
    c.ecx = c.esp + 0x44u;  // 00665DA1 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00665DA5 push ecx
    c.edx = c.esp + 0x8Cu;  // 00665DA6 lea edx, [esp+0x8C]
    W32(c.esp + 0x38u, c.eax);  // 00665DAD mov [esp+0x38], eax
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 00665DB1 movss xmm1, dword ptr [esp+0x38]
    Push(c, c.edx);  // 00665DB7 push edx
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 00665DB8 movss [esp+0x4C], xmm2
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00665DBE movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00665DC4 movss [esp+0x54], xmm1
    CallAt(c, R32(0x9222F0u), 0x00665DD0);  // 00665DCA call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00665DD0 add esp, 0x14
    c.ecx = c.esp + 0x7Cu;  // 00665DD3 lea ecx, [esp+0x7C]
    c.edi = c.eax;  // 00665DD7 mov edi, eax
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 00665DD9 mov dword ptr [esp+0x70], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00665DE6);  // 00665DE1 call 0x0011D640
    LoadSS(c, 0, R32(0x83EBECu));  // 00665DE6 movss xmm0, dword ptr [0x0083EBEC]
    c.eax = 0xD4F7F8B4u;  // 00665DEE mov eax, 0xD4F7F8B4
    Push(c, c.eax);  // 00665DF3 push eax
    Push(c, c.ecx);  // 00665DF4 push ecx
    c.eax = c.esp;  // 00665DF5 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00665DF7 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00665DFB movss xmm0, dword ptr [0x0083EC9C]
    W32(c.esp + 0x24u, c.esp);  // 00665E03 mov [esp+0x24], esp
    Push(c, c.ecx);  // 00665E07 push ecx
    c.eax = c.esp;  // 00665E08 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00665E0A movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EBF8u));  // 00665E0E movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x28u, c.esp);  // 00665E16 mov [esp+0x28], esp
    Push(c, c.ecx);  // 00665E1A push ecx
    c.eax = c.esp;  // 00665E1B mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00665E1D movss [eax], xmm0
    c.eax = R32(0x921F4Cu);  // 00665E21 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x7F8u);  // 00665E26 mov ecx, [eax+0x7F8]
    W32(c.esp + 0x2Cu, c.esp);  // 00665E2C mov [esp+0x2C], esp
    Push(c, c.ecx);  // 00665E30 push ecx
    CallAt(c, R32(0x922B90u), 0x00665E37);  // 00665E31 call [0x00922B90]
    c.edx = R32(0x921F4Cu);  // 00665E37 mov edx, [0x00921F4C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00665E3D cvtsi2ss xmm0, eax
    c.eax = R32(c.edx + 0x7F8u);  // 00665E41 mov eax, [edx+0x7F8]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x806260u));  // 00665E47 mulss xmm0, [0x00806260]
    Push(c, c.eax);  // 00665E4F push eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00665E50 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922B90u), 0x00665E5C);  // 00665E56 call [0x00922B90]
    c.ecx = R32(c.esp + 0x34u);  // 00665E5C mov ecx, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 00665E60 add esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00665E63 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x806260u));  // 00665E67 mulss xmm0, [0x00806260]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00665E6F movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 00665E75 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 00665E79 push ecx
    Push(c, c.edx);  // 00665E7A push edx
    LoadSS(c, 0, R32(0x83EBECu));  // 00665E7B movss xmm0, dword ptr [0x0083EBEC]
    Push(c, c.ecx);  // 00665E83 push ecx
    c.eax = c.esp;  // 00665E84 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00665E86 mov [esp+0x38], esp
    Push(c, c.ecx);  // 00665E8A push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00665E8B movss [eax], xmm0
    c.eax = c.esp;  // 00665E8F mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00665E91 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 00665E95 mov [eax], edi
    CallAt(c, 0x0016FA40, 0x00665E9C);  // 00665E97 call 0x0016FA40
    Push(c, c.esi);  // 00665E9C push esi
    CallAt(c, 0x0011E4F0, 0x00665EA2);  // 00665E9D call 0x0011E4F0
    LoadSS(c, 0, R32(0x83EBECu));  // 00665EA2 movss xmm0, dword ptr [0x0083EBEC]
    c.esp = c.esp + 0x24u;  // 00665EAA add esp, 0x24
    c.eax = 0xD4F7F8B4u;  // 00665EAD mov eax, 0xD4F7F8B4
    Push(c, c.eax);  // 00665EB2 push eax
    Push(c, c.ecx);  // 00665EB3 push ecx
    c.eax = c.esp;  // 00665EB4 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00665EB6 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00665EBA movss xmm0, dword ptr [0x0083EC9C]
    W32(c.esp + 0x24u, c.esp);  // 00665EC2 mov [esp+0x24], esp
    Push(c, c.ecx);  // 00665EC6 push ecx
    c.eax = c.esp;  // 00665EC7 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00665EC9 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EBF8u));  // 00665ECD movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x28u, c.esp);  // 00665ED5 mov [esp+0x28], esp
    Push(c, c.ecx);  // 00665ED9 push ecx
    c.eax = c.esp;  // 00665EDA mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00665EDC movss [eax], xmm0
    c.eax = R32(0x921F4Cu);  // 00665EE0 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x7F8u);  // 00665EE5 mov ecx, [eax+0x7F8]
    W32(c.esp + 0x2Cu, c.esp);  // 00665EEB mov [esp+0x2C], esp
    Push(c, c.ecx);  // 00665EEF push ecx
    CallAt(c, R32(0x922B90u), 0x00665EF6);  // 00665EF0 call [0x00922B90]
    c.eax = c.eax + 0x1F4u;  // 00665EF6 add eax, 0x1F4
    c.ecx = c.esp;  // 00665EFB mov ecx, esp
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00665EFD cvtsi2ss xmm0, eax
    W32(c.ecx, c.xmm[0].u[0]);  // 00665F01 movss [ecx], xmm0
    c.edx = R32(0x921F4Cu);  // 00665F05 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x7F8u);  // 00665F0B mov eax, [edx+0x7F8]
    W32(c.esp + 0x30u, c.esp);  // 00665F11 mov [esp+0x30], esp
    Push(c, c.eax);  // 00665F15 push eax
    CallAt(c, R32(0x922B90u), 0x00665F1C);  // 00665F16 call [0x00922B90]
    c.ecx = c.esp;  // 00665F1C mov ecx, esp
    c.eax = c.eax + 0x1F4u;  // 00665F1E add eax, 0x1F4
    W32(c.esp + 0x34u, c.esp);  // 00665F23 mov [esp+0x34], esp
    Push(c, c.ecx);  // 00665F27 push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00665F28 cvtsi2ss xmm0, eax
    W32(c.ecx, c.xmm[0].u[0]);  // 00665F2C movss [ecx], xmm0
    LoadSS(c, 0, R32(0x83EBECu));  // 00665F30 movss xmm0, dword ptr [0x0083EBEC]
    c.eax = c.esp;  // 00665F38 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00665F3A movss [eax], xmm0
    W32(c.esp + 0x38u, c.esp);  // 00665F3E mov [esp+0x38], esp
    Push(c, c.ecx);  // 00665F42 push ecx
    c.ecx = R32(0x921F4Cu);  // 00665F43 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x7F8u);  // 00665F49 mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 00665F4F mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00665F51 mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 00665F55 mov [eax], edx
    CallAt(c, 0x0016FA40, 0x00665F5C);  // 00665F57 call 0x0016FA40
    c.ecx = R32(c.esp + 0x88u);  // 00665F5C mov ecx, [esp+0x88]
    c.esp = c.esp + 0x20u;  // 00665F63 add esp, 0x20
    c.edi = Pop(c);  // 00665F66 pop edi
    W32(c.fs_base, c.ecx);  // 00665F67 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00665F6E pop esi
    c.esp = c.esp + 0x6Cu;  // 00665F6F add esp, 0x6C
    return Ret(c);  // 00665F72 ret
}

// BroLvl_troina_Event6ChurchSherman (00678890): calls Scr_WaitOnObject, the script interface's GScr_SpawnVehicle ("Troina_ChurchSherman1", "event6_sherman1", "v_sherman"), the script interface's ScrEnt_SetHealth, Scr_StartThread_ent_str_PROLOGUE, the script interface's GScr_GetVehicleNode ("targetname", "day_379"), the script interface's GScr_Vehicle_AttachPath, Scr_WaitTill, the script interface's GScr_Vehicle_StartPath, the script interface's GScr_Vehicle_SetSpeed, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "day_381"), the script interface's GScr_Vehicle_SetWaitNode, ScrWait_NotifyName ("reached_wait_node"), the script interface's GScr_GetVehicleNode ("targetname", "day_382"), the script interface's GScr_Vehicle_SetWaitNode, ScrWait_NotifyName ("reached_wait_node"), the script interface's Scr_QueueNotify, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_HashName ("objective_6_tank_dead"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x41F00000, 0x40A00000, 0x8AFF96C1, 0x40400000); sets to 1 the bytes +0x40, +0x3C, +0x89E of an object it holds (the level object for a notify); threads of BroScr_TankInit_2, BroLvl_troina_Event6ChurchSherman_2; in an SEH frame, its script strings released
void BroLvl_troina_Event6ChurchSherman(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00678890 push 0xFFFFFFFF
    Push(c, 0x35A21Au);  // 00678892 push 0x35A21A
    c.eax = R32(c.fs_base);  // 00678897 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067889D push eax
    W32(c.fs_base, c.esp);  // 0067889E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 006788A5 sub esp, 0x28
    c.eax = R32(0x921F4Cu);  // 006788A8 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x88Cu);  // 006788AD mov ecx, [eax+0x88C]
    Push(c, c.ebx);  // 006788B3 push ebx
    Push(c, c.esi);  // 006788B4 push esi
    Push(c, c.edi);  // 006788B5 push edi
    Push(c, c.ecx);  // 006788B6 push ecx
    CallAt(c, 0x0011E780, 0x006788BC);  // 006788B7 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 006788BC add esp, 0x04
    Push(c, 0x814A68u);  // 006788BF push 0x814A68
    c.ecx = c.esp + 0x18u;  // 006788C4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006788CD);  // 006788C8 call 0x0011EB50
    Push(c, 0x813E90u);  // 006788CD push 0x813E90
    c.ecx = c.esp + 0x14u;  // 006788D2 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0x0u);  // 006788D6 mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0011EB50, 0x006788E3);  // 006788DE call 0x0011EB50
    Push(c, 0x7F790Cu);  // 006788E3 push 0x7F790C
    c.ecx = c.esp + 0x10u;  // 006788E8 lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006788EC mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011EB50, 0x006788F6);  // 006788F1 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006788F6 xorps xmm0, xmm0
    Push(c, 0x0u);  // 006788F9 push 0x00
    c.edx = c.esp + 0x20u;  // 006788FB lea edx, [esp+0x20]
    Push(c, c.edx);  // 006788FF push edx
    c.eax = c.esp + 0x30u;  // 00678900 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00678904 push eax
    c.ecx = c.esp + 0x20u;  // 00678905 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00678909 push ecx
    c.edx = c.esp + 0x20u;  // 0067890A lea edx, [esp+0x20]
    Push(c, c.edx);  // 0067890E push edx
    c.eax = c.esp + 0x20u;  // 0067890F lea eax, [esp+0x20]
    Push(c, c.eax);  // 00678913 push eax
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00678914 mov byte ptr [esp+0x54], 0x02
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00678919 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0067891F movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00678925 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0067892B movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00678931 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00678937 movss [esp+0x48], xmm0
    CallAt(c, R32(0x9222FCu), 0x00678943);  // 0067893D call [0x009222FC]
    c.ecx = R32(0x921F4Cu);  // 00678943 mov ecx, [0x00921F4C]
    W32(c.ecx + 0x944u, c.eax);  // 00678949 mov [ecx+0x944], eax
    c.esp = c.esp + 0x18u;  // 0067894F add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 00678952 lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00678956 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x00678960);  // 0067895B call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00678960 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 00678964 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x0067896E);  // 00678969 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 0067896E or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 00678971 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.edi);  // 00678975 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0067897E);  // 00678979 call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 0067897E mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x944u);  // 00678984 mov eax, [edx+0x944]
    Push(c, 0x186A0u);  // 0067898A push 0x186A0
    Push(c, c.eax);  // 0067898F push eax
    CallAt(c, R32(0x922B94u), 0x00678996);  // 00678990 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 00678996 add esp, 0x08
    Push(c, 0x922E90u);  // 00678999 push 0x922E90
    Push(c, c.ecx);  // 0067899E push ecx
    c.ecx = R32(0x921F4Cu);  // 0067899F mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x944u);  // 006789A5 mov edx, [ecx+0x944]
    c.eax = c.esp;  // 006789AB mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006789AD mov [esp+0x1C], esp
    Push(c, 0x1673C0u);  // 006789B1 push 0x1673C0
    Push(c, 0x0u);  // 006789B6 push 0x00
    Push(c, 0x0u);  // 006789B8 push 0x00
    Push(c, 0x0u);  // 006789BA push 0x00
    Push(c, 0x0u);  // 006789BC push 0x00
    W32(c.eax, c.edx);  // 006789BE mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x006789C5);  // 006789C0 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006789C5 add esp, 0x1C
    Push(c, 0x82DDA8u);  // 006789C8 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006789CD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006789D6);  // 006789D1 call 0x0011EB50
    c.ebx = 0x3u;  // 006789D6 mov ebx, 0x03
    W32(c.esp + 0x3Cu, c.ebx);  // 006789DB mov [esp+0x3C], ebx
    Push(c, 0x814A60u);  // 006789DF push 0x814A60
    c.ecx = c.esp + 0x18u;  // 006789E4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006789ED);  // 006789E8 call 0x0011EB50
    Push(c, 0x0u);  // 006789ED push 0x00
    Push(c, 0x0u);  // 006789EF push 0x00
    c.eax = c.esp + 0x18u;  // 006789F1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006789F5 push eax
    c.ecx = c.esp + 0x20u;  // 006789F6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006789FA push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 006789FB mov byte ptr [esp+0x4C], 0x04
    CallAt(c, R32(0x9221D0u), 0x00678A06);  // 00678A00 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00678A06 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00678A09 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 00678A0D mov [esp+0x18], eax
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00678A11 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00678A1A);  // 00678A15 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00678A1A lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.edi);  // 00678A1E mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00678A27);  // 00678A22 call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 00678A27 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x944u);  // 00678A2D mov eax, [edx+0x944]
    c.ecx = c.esp + 0x18u;  // 00678A33 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00678A37 push ecx
    Push(c, c.eax);  // 00678A38 push eax
    CallAt(c, R32(0x92287Cu), 0x00678A3F);  // 00678A39 call [0x0092287C]
    c.eax = R32(0x921F4Cu);  // 00678A3F mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x84Au)));  // 00678A44 mov cl, byte ptr [eax+0x84A]
    c.esp = c.esp + 0x8u;  // 00678A4A add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 00678A4F jnz 0x00678A70
        c.edx = R32(c.eax + 0x4u);  // 00678A51 mov edx, [eax+0x04]
        c.ecx = 0x37DF3724u;  // 00678A54 mov ecx, 0x37DF3724
        Push(c, c.ecx);  // 00678A59 push ecx
        Push(c, c.ecx);  // 00678A5A push ecx
        c.ecx = c.esp;  // 00678A5B mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00678A5D mov [esp+0x1C], esp
        W32(c.ecx, c.edx);  // 00678A61 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x00678A68);  // 00678A63 call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 00678A68 mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 00678A6D add esp, 0x08
    }
    c.eax = R32(c.eax + 0x944u);  // 00678A70 mov eax, [eax+0x944]
    Push(c, c.eax);  // 00678A76 push eax
    CallAt(c, R32(0x922880u), 0x00678A7D);  // 00678A77 call [0x00922880]
    c.eax = R32(0x921F4Cu);  // 00678A7D mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x944u);  // 00678A82 mov eax, [eax+0x944]
    Push(c, 0x41F00000u);  // 00678A88 push 0x41F00000
    Push(c, 0x40A00000u);  // 00678A8D push 0x40A00000
    Push(c, c.eax);  // 00678A92 push eax
    CallAt(c, R32(0x922890u), 0x00678A99);  // 00678A93 call [0x00922890]
    c.eax = R32(0x921F4Cu);  // 00678A99 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 00678A9E add esp, 0x10
    if (c.eax != 0) {  // 00678AA3 jz 0x00678AAA
        c.eax = c.eax + 0x4u;  // 00678AA5 add eax, 0x04
        goto loc_00678AAC;  // 00678AA8 jmp 0x00678AAC
    }
    c.eax = 0u;  // 00678AAA xor eax, eax
loc_00678AAC:
    c.esi = R32(c.eax);  // 00678AAC mov esi, [eax]
    Push(c, 0xCu);  // 00678AAE push 0x0C
    CallAt(c, R32(0x922928u), 0x00678AB6);  // 00678AB0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00678AB6 add esp, 0x04
    if (c.eax != 0) {  // 00678ABB jz 0x00678ACF
        W32(c.eax, 0x7F5BA0u);  // 00678ABD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6728B0u);  // 00678AC3 mov dword ptr [eax+0x04], 0x6728B0
        W32(c.eax + 0x8u, c.esi);  // 00678ACA mov [eax+0x08], esi
        goto loc_00678AD1;  // 00678ACD jmp 0x00678AD1
    }
    c.eax = 0u;  // 00678ACF xor eax, eax
loc_00678AD1:
    Push(c, 0x0u);  // 00678AD1 push 0x00
    Push(c, c.eax);  // 00678AD3 push eax
    Push(c, c.esi);  // 00678AD4 push esi
    Push(c, 0x0u);  // 00678AD5 push 0x00
    Push(c, 0x0u);  // 00678AD7 push 0x00
    Push(c, 0x0u);  // 00678AD9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00678AE1);  // 00678ADB call [0x0092216C]
    c.ecx = R32(0x921F4Cu);  // 00678AE1 mov ecx, [0x00921F4C]
    c.esi = R32(c.ecx + 0x944u);  // 00678AE7 mov esi, [ecx+0x944]
    Push(c, 0xCu);  // 00678AED push 0x0C
    CallAt(c, R32(0x922928u), 0x00678AF5);  // 00678AEF call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00678AF5 add esp, 0x1C
    if (c.eax != 0) {  // 00678AFA jz 0x00678B0E
        W32(c.eax, 0x7F5BA0u);  // 00678AFC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x66CE90u);  // 00678B02 mov dword ptr [eax+0x04], 0x66CE90
        W32(c.eax + 0x8u, c.esi);  // 00678B09 mov [eax+0x08], esi
        goto loc_00678B10;  // 00678B0C jmp 0x00678B10
    }
    c.eax = 0u;  // 00678B0E xor eax, eax
loc_00678B10:
    Push(c, 0x0u);  // 00678B10 push 0x00
    Push(c, c.eax);  // 00678B12 push eax
    Push(c, c.esi);  // 00678B13 push esi
    Push(c, 0x0u);  // 00678B14 push 0x00
    Push(c, 0x0u);  // 00678B16 push 0x00
    Push(c, 0x0u);  // 00678B18 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00678B20);  // 00678B1A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00678B20 add esp, 0x18
    Push(c, 0x82DDA8u);  // 00678B23 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00678B28 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00678B31);  // 00678B2C call 0x0011EB50
    c.ebx = 0x5u;  // 00678B31 mov ebx, 0x05
    Push(c, 0x814A58u);  // 00678B36 push 0x814A58
    c.ecx = c.esp + 0x18u;  // 00678B3B lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.ebx);  // 00678B3F mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x00678B48);  // 00678B43 call 0x0011EB50
    Push(c, 0x0u);  // 00678B48 push 0x00
    Push(c, 0x0u);  // 00678B4A push 0x00
    c.edx = c.esp + 0x18u;  // 00678B4C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00678B50 push edx
    c.eax = c.esp + 0x20u;  // 00678B51 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00678B55 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x6u));  // 00678B56 mov byte ptr [esp+0x4C], 0x06
    CallAt(c, R32(0x9221D0u), 0x00678B61);  // 00678B5B call [0x009221D0]
    c.ecx = R32(0x921F4Cu);  // 00678B61 mov ecx, [0x00921F4C]
    c.edx = c.esp + 0x1Cu;  // 00678B67 lea edx, [esp+0x1C]
    W32(c.esp + 0x1Cu, c.eax);  // 00678B6B mov [esp+0x1C], eax
    c.eax = R32(c.ecx + 0x944u);  // 00678B6F mov eax, [ecx+0x944]
    Push(c, c.edx);  // 00678B75 push edx
    Push(c, c.eax);  // 00678B76 push eax
    CallAt(c, R32(0x922888u), 0x00678B7D);  // 00678B77 call [0x00922888]
    c.esp = c.esp + 0x18u;  // 00678B7D add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00678B80 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00678B84 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00678B8D);  // 00678B88 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00678B8D lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.edi);  // 00678B91 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00678B9A);  // 00678B95 call 0x0011D640
    Push(c, 0x83ABE8u);  // 00678B9A push 0x83ABE8
    Push(c, c.ecx);  // 00678B9F push ecx
    c.ecx = R32(0x921F4Cu);  // 00678BA0 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x944u);  // 00678BA6 mov edx, [ecx+0x944]
    c.eax = c.esp;  // 00678BAC mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00678BAE mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00678BB2 mov [eax], edx
    CallAt(c, 0x0011E750, 0x00678BB9);  // 00678BB4 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00678BB9 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00678BBC push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00678BC1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00678BCA);  // 00678BC5 call 0x0011EB50
    c.ebx = 0x7u;  // 00678BCA mov ebx, 0x07
    Push(c, 0x813EA0u);  // 00678BCF push 0x813EA0
    c.ecx = c.esp + 0x18u;  // 00678BD4 lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.ebx);  // 00678BD8 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x00678BE1);  // 00678BDC call 0x0011EB50
    Push(c, 0x0u);  // 00678BE1 push 0x00
    Push(c, 0x0u);  // 00678BE3 push 0x00
    c.eax = c.esp + 0x18u;  // 00678BE5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00678BE9 push eax
    c.ecx = c.esp + 0x20u;  // 00678BEA lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00678BEE push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 00678BEF mov byte ptr [esp+0x4C], 0x08
    CallAt(c, R32(0x9221D0u), 0x00678BFA);  // 00678BF4 call [0x009221D0]
    c.edx = R32(0x921F4Cu);  // 00678BFA mov edx, [0x00921F4C]
    c.ecx = c.esp + 0x1Cu;  // 00678C00 lea ecx, [esp+0x1C]
    W32(c.esp + 0x1Cu, c.eax);  // 00678C04 mov [esp+0x1C], eax
    c.eax = R32(c.edx + 0x944u);  // 00678C08 mov eax, [edx+0x944]
    Push(c, c.ecx);  // 00678C0E push ecx
    Push(c, c.eax);  // 00678C0F push eax
    CallAt(c, R32(0x922888u), 0x00678C16);  // 00678C10 call [0x00922888]
    c.esp = c.esp + 0x18u;  // 00678C16 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00678C19 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00678C1D mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00678C26);  // 00678C21 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00678C26 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.edi);  // 00678C2A mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00678C33);  // 00678C2E call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 00678C33 mov edx, [0x00921F4C]
    Push(c, 0x83ABE8u);  // 00678C39 push 0x83ABE8
    Push(c, c.ecx);  // 00678C3E push ecx
    c.ecx = R32(c.edx + 0x944u);  // 00678C3F mov ecx, [edx+0x944]
    c.eax = c.esp;  // 00678C45 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00678C47 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00678C4B mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00678C52);  // 00678C4D call 0x0011E750
    c.eax = R32(0x921F4Cu);  // 00678C52 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00678C57 add esp, 0x08
    if (c.eax != 0) {  // 00678C5C jz 0x00678C63
        c.eax = c.eax + 0x4u;  // 00678C5E add eax, 0x04
        goto loc_00678C65;  // 00678C61 jmp 0x00678C65
    }
    c.eax = 0u;  // 00678C63 xor eax, eax
loc_00678C65:
    c.edx = R32(c.eax);  // 00678C65 mov edx, [eax]
    Push(c, 0x8AFF96C1u);  // 00678C67 push 0x8AFF96C1
    Push(c, c.edx);  // 00678C6C push edx
    CallAt(c, R32(0x9221A4u), 0x00678C73);  // 00678C6D call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 00678C73 mov eax, [0x00921F4C]
    c.xmm[0] = X86Xmm{};  // 00678C78 xorps xmm0, xmm0
    W8(c.eax + 0x89Eu, uint8_t(0x1u));  // 00678C7B mov byte ptr [eax+0x89E], 0x01
    c.ecx = R32(0x921F4Cu);  // 00678C82 mov ecx, [0x00921F4C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00678C88 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00678C8E movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00678C94 movss [esp+0x38], xmm0
    c.edx = R32(c.ecx + 0x944u);  // 00678C9A mov edx, [ecx+0x944]
    Push(c, c.edx);  // 00678CA0 push edx
    CallAt(c, R32(0x922B90u), 0x00678CA7);  // 00678CA1 call [0x00922B90]
    c.edx = R32(0x921F4Cu);  // 00678CA7 mov edx, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 00678CAD add esp, 0x0C
    c.ecx = c.esp + 0x28u;  // 00678CB0 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00678CB4 push ecx
    c.eax = c.eax + 0x3E8u;  // 00678CB5 add eax, 0x3E8
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00678CBA cvtsi2ss xmm0, eax
    c.eax = R32(c.edx + 0x944u);  // 00678CBE mov eax, [edx+0x944]
    Push(c, c.ecx);  // 00678CC4 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00678CC5 movss [esp], xmm0
    Push(c, c.eax);  // 00678CCA push eax
    CallAt(c, R32(0x922558u), 0x00678CD1);  // 00678CCB call [0x00922558]
    c.eax = R32(0x921F4Cu);  // 00678CD1 mov eax, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 00678CD6 add esp, 0x0C
    if (c.eax != 0) {  // 00678CDB jz 0x00678CE2
        c.esi = c.eax + 0x4u;  // 00678CDD lea esi, [eax+0x04]
        goto loc_00678CE4;  // 00678CE0 jmp 0x00678CE4
    }
    c.esi = 0u;  // 00678CE2 xor esi, esi
loc_00678CE4:
    c.ecx = c.esp + 0x14u;  // 00678CE4 lea ecx, [esp+0x14]
    Push(c, 0x813754u);  // 00678CE8 push 0x813754
    Push(c, c.ecx);  // 00678CED push ecx
    CallAt(c, 0x0011D890, 0x00678CF3);  // 00678CEE call 0x0011D890
    c.edx = R32(c.eax);  // 00678CF3 mov edx, [eax]
    c.eax = R32(c.esi);  // 00678CF5 mov eax, [esi]
    Push(c, c.edx);  // 00678CF7 push edx
    Push(c, c.eax);  // 00678CF8 push eax
    CallAt(c, R32(0x9221A4u), 0x00678CFF);  // 00678CF9 call [0x009221A4]
    Push(c, 0x40400000u);  // 00678CFF push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00678D09);  // 00678D04 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 00678D09 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x14u;  // 00678D0E add esp, 0x14
    if (c.eax != 0) {  // 00678D13 jz 0x00678D1A
        c.eax = c.eax + 0x4u;  // 00678D15 add eax, 0x04
        goto loc_00678D1C;  // 00678D18 jmp 0x00678D1C
    }
    c.eax = 0u;  // 00678D1A xor eax, eax
loc_00678D1C:
    c.esi = R32(c.eax);  // 00678D1C mov esi, [eax]
    Push(c, 0xCu);  // 00678D1E push 0x0C
    CallAt(c, R32(0x922928u), 0x00678D26);  // 00678D20 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00678D26 add esp, 0x04
    if (c.eax != 0) {  // 00678D2B jz 0x00678D3F
        W32(c.eax, 0x7F5BA0u);  // 00678D2D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x667DF0u);  // 00678D33 mov dword ptr [eax+0x04], 0x667DF0
        W32(c.eax + 0x8u, c.esi);  // 00678D3A mov [eax+0x08], esi
        goto loc_00678D41;  // 00678D3D jmp 0x00678D41
    }
    c.eax = 0u;  // 00678D3F xor eax, eax
loc_00678D41:
    Push(c, 0x0u);  // 00678D41 push 0x00
    Push(c, c.eax);  // 00678D43 push eax
    Push(c, c.esi);  // 00678D44 push esi
    Push(c, 0x0u);  // 00678D45 push 0x00
    Push(c, 0x0u);  // 00678D47 push 0x00
    Push(c, 0x0u);  // 00678D49 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00678D51);  // 00678D4B call [0x0092216C]
    c.ecx = R32(c.esp + 0x4Cu);  // 00678D51 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 00678D55 add esp, 0x18
    c.edi = Pop(c);  // 00678D58 pop edi
    c.esi = Pop(c);  // 00678D59 pop esi
    W32(c.fs_base, c.ecx);  // 00678D5A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00678D61 pop ebx
    c.esp = c.esp + 0x34u;  // 00678D62 add esp, 0x34
    return Ret(c);  // 00678D65 ret
}

// BroLvl_troina_KickOpenDoor (0067A170): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's ScrEnt_SetAnimname ("kick_open"), BroLvl_troina_RunWithOneEntryArray ("Door_Kick_wood"), BroLvl_troina_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_675260, BroLvl_troina_RunWithOneEntryArray_675590, Scr_StartThread_ent_str_f_f_ORAN, Scr_HashName ("kick"), Scr_HashName ("single_anim"), Scr_WaitTillArgs, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's ScrEnt_SetAnimname, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_ConnectPaths (2 times), the script interface's Ent_RotateYaw, the script interface's GScr_PlaySound, the script interface's Ent_RotateYaw, the script interface's GScr_PlaySound, ScrWait_NotifyName ("rotatedone", "rotatedone", "rotatedone"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x4C202FDE, 0x555635D6, 0x13C3D9C2, 0xA4717EAC, 0x3E800000, 0xC2B40000, 0x42B40000, 0x83E43796); in an SEH frame, its script strings released
void BroLvl_troina_KickOpenDoor(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0067A170 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0067A176 push 0xFFFFFFFF
    Push(c, 0x35A35Fu);  // 0067A178 push 0x35A35F
    Push(c, c.eax);  // 0067A17D push eax
    W32(c.fs_base, c.esp);  // 0067A17E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0067A185 sub esp, 0x08
    Push(c, c.ebx);  // 0067A188 push ebx
    Push(c, c.esi);  // 0067A189 push esi
    c.esi = R32(c.esp + 0x24u);  // 0067A18A mov esi, [esp+0x24]
    Push(c, c.edi);  // 0067A18E push edi
    Push(c, c.esi);  // 0067A18F push esi
    CallAt(c, 0x0011DB20, 0x0067A195);  // 0067A190 call 0x0011DB20
    c.edi = c.eax;  // 0067A195 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0067A197 add esp, 0x04
    if (c.edi == 0) {  // 0067A19C jnz 0x0067A1A3
        c.edi = 0x922E94u;  // 0067A19E mov edi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 0067A1A3 push 0x4C202FDE
    c.ecx = c.edi;  // 0067A1A8 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0067A1AF);  // 0067A1AA call 0x0011DB70
    if (c.eax == 0) {  // 0067A1B1 jnz 0x0067A1CD
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0067A1B3 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 0067A1B8 mov byte ptr [esp+0x0C], al
        c.ecx = R32(c.esp + 0xCu);  // 0067A1BC mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0067A1C0 push ecx
        Push(c, 0x4C202FDEu);  // 0067A1C1 push 0x4C202FDE
        c.ecx = c.edi;  // 0067A1C6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0067A1CD);  // 0067A1C8 call 0x0011EA10
    }
    c.edx = c.esp + 0x10u;  // 0067A1CD lea edx, [esp+0x10]
    Push(c, c.edx);  // 0067A1D1 push edx
    c.ecx = c.esp + 0x10u;  // 0067A1D2 lea ecx, [esp+0x10]
    W8(c.eax, uint8_t(0x1u));  // 0067A1D6 mov byte ptr [eax], 0x01
    W32(c.esp + 0x10u, c.esi);  // 0067A1D9 mov [esp+0x10], esi
    CallAt(c, 0x0011A170, 0x0067A1E2);  // 0067A1DD call 0x0011A170
    Push(c, c.eax);  // 0067A1E2 push eax
    Push(c, c.esi);  // 0067A1E3 push esi
    W32(c.esp + 0x24u, 0x0u);  // 0067A1E4 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011DB20, 0x0067A1F1);  // 0067A1EC call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0067A1F1 add esp, 0x04
    if (c.eax == 0) {  // 0067A1F6 jnz 0x0067A1FD
        c.eax = 0x922E94u;  // 0067A1F8 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 0067A1FD push 0x555635D6
    c.ecx = c.eax;  // 0067A202 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0067A209);  // 0067A204 call 0x00458DA0
    c.ecx = c.eax;  // 0067A209 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0067A210);  // 0067A20B call 0x0011D600
    c.ecx = c.esp + 0x10u;  // 0067A210 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0067A214 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0067A221);  // 0067A21C call 0x0011D640
    Push(c, 0x814AD8u);  // 0067A221 push 0x814AD8
    c.ecx = c.esp + 0x10u;  // 0067A226 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0067A22F);  // 0067A22A call 0x0011EB50
    Push(c, c.ecx);  // 0067A22F push ecx
    c.eax = c.esp + 0x10u;  // 0067A230 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 0067A234 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0067A236 mov [esp+0x14], esp
    Push(c, c.eax);  // 0067A23A push eax
    W32(c.esp + 0x24u, 0x1u);  // 0067A23B mov dword ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D5E0, 0x0067A248);  // 0067A243 call 0x0011D5E0
    Push(c, c.esi);  // 0067A248 push esi
    CallAt(c, R32(0x922C44u), 0x0067A24F);  // 0067A249 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0067A24F add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0067A252 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0067A256 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0067A263);  // 0067A25E call 0x0011D640
    Push(c, 0x7F62BCu);  // 0067A263 push 0x7F62BC
    c.ecx = c.esp + 0x2Cu;  // 0067A268 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0067A271);  // 0067A26C call 0x0011EB50
    Push(c, c.ecx);  // 0067A271 push ecx
    c.eax = c.esp;  // 0067A272 mov eax, esp
    W32(c.esp + 0x20u, 0x2u);  // 0067A274 mov dword ptr [esp+0x20], 0x02
    W32(c.esp + 0x14u, c.esp);  // 0067A27C mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0067A280 mov [eax], esi
    CallAt(c, 0x00675500, 0x0067A287);  // 0067A282 call 0x00675500
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x3Cu)));  // 0067A287 mov bl, byte ptr [esp+0x3C]
    c.esp = c.esp + 0x4u;  // 0067A28B add esp, 0x04
    if ((c.ebx & 0xFF) == 0) {  // 0067A290 jnz 0x0067A2AF
        c.ecx = R32(c.esp + 0x2Cu);  // 0067A292 mov ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0067A296 push ecx
        Push(c, c.ecx);  // 0067A297 push ecx
        c.ecx = c.esp;  // 0067A298 mov ecx, esp
        W32(c.esp + 0x40u, c.esp);  // 0067A29A mov [esp+0x40], esp
        Push(c, 0x922E90u);  // 0067A29E push 0x922E90
        CallAt(c, 0x0011D5E0, 0x0067A2A8);  // 0067A2A3 call 0x0011D5E0
        c.eax = 0x13C3D9C2u;  // 0067A2A8 mov eax, 0x13C3D9C2
        goto loc_0067A2CA;  // 0067A2AD jmp 0x0067A2CA
    }
    c.edx = R32(c.esp + 0x2Cu);  // 0067A2AF mov edx, [esp+0x2C]
    Push(c, c.edx);  // 0067A2B3 push edx
    Push(c, c.ecx);  // 0067A2B4 push ecx
    c.ecx = c.esp;  // 0067A2B5 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0067A2B7 mov [esp+0x40], esp
    Push(c, 0x922E90u);  // 0067A2BB push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0067A2C5);  // 0067A2C0 call 0x0011D5E0
    c.eax = 0xA4717EACu;  // 0067A2C5 mov eax, 0xA4717EAC
loc_0067A2CA:
    Push(c, c.eax);  // 0067A2CA push eax
    Push(c, c.ecx);  // 0067A2CB push ecx
    c.eax = c.esp;  // 0067A2CC mov eax, esp
    W32(c.eax, c.esi);  // 0067A2CE mov [eax], esi
    W32(c.esp + 0x48u, c.esp);  // 0067A2D0 mov [esp+0x48], esp
    CallAt(c, 0x00675260, 0x0067A2D9);  // 0067A2D4 call 0x00675260
    c.esp = c.esp + 0x10u;  // 0067A2D9 add esp, 0x10
    Push(c, c.ecx);  // 0067A2DC push ecx
    c.eax = c.esp;  // 0067A2DD mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0067A2DF mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0067A2E3 mov [eax], esi
    CallAt(c, 0x00675590, 0x0067A2EA);  // 0067A2E5 call 0x00675590
    c.esp = c.esp + 0x4u;  // 0067A2EA add esp, 0x04
    if ((c.ebx & 0xFF) == 0) {  // 0067A2EF jnz 0x0067A30A
        c.eax = c.esp + 0x2Cu;  // 0067A2F1 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 0067A2F5 push eax
        Push(c, 0x922E90u);  // 0067A2F6 push 0x922E90
        c.ecx = c.esp + 0x40u;  // 0067A2FB lea ecx, [esp+0x40]
        W32(c.esp + 0x40u, 0x13C3D9C2u);  // 0067A2FF mov dword ptr [esp+0x40], 0x13C3D9C2
        Push(c, c.ecx);  // 0067A307 push ecx
        goto loc_0067A321;  // 0067A308 jmp 0x0067A321
    }
    c.edx = c.esp + 0x2Cu;  // 0067A30A lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0067A30E push edx
    Push(c, 0x922E90u);  // 0067A30F push 0x922E90
    c.eax = c.esp + 0x40u;  // 0067A314 lea eax, [esp+0x40]
    W32(c.esp + 0x40u, 0xA4717EACu);  // 0067A318 mov dword ptr [esp+0x40], 0xA4717EAC
    Push(c, c.eax);  // 0067A320 push eax
loc_0067A321:
    Push(c, c.ecx);  // 0067A321 push ecx
    c.eax = c.esp;  // 0067A322 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0067A324 mov [esp+0x20], esp
    Push(c, 0x674DE0u);  // 0067A328 push 0x674DE0
    Push(c, 0x0u);  // 0067A32D push 0x00
    Push(c, 0x0u);  // 0067A32F push 0x00
    Push(c, 0x0u);  // 0067A331 push 0x00
    Push(c, 0x0u);  // 0067A333 push 0x00
    W32(c.eax, c.esi);  // 0067A335 mov [eax], esi
    CallAt(c, 0x004B05C0, 0x0067A33C);  // 0067A337 call 0x004B05C0
    c.esp = c.esp + 0x24u;  // 0067A33C add esp, 0x24
    Push(c, c.ecx);  // 0067A33F push ecx
    c.eax = c.esp;  // 0067A340 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0067A342 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 0067A346 push ecx
    W32(c.eax, 0x0u);  // 0067A347 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0067A34D mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0067A34F mov [esp+0x40], esp
    c.ecx = c.esp + 0x18u;  // 0067A353 lea ecx, [esp+0x18]
    Push(c, 0x7FADECu);  // 0067A357 push 0x7FADEC
    Push(c, c.ecx);  // 0067A35C push ecx
    W32(c.eax, 0x0u);  // 0067A35D mov dword ptr [eax], 0x00
    CallAt(c, 0x0011D890, 0x0067A368);  // 0067A363 call 0x0011D890
    c.edx = R32(c.eax);  // 0067A368 mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 0067A36A add esp, 0x08
    Push(c, c.edx);  // 0067A36D push edx
    c.eax = c.esp + 0x18u;  // 0067A36E lea eax, [esp+0x18]
    Push(c, 0x83CE88u);  // 0067A372 push 0x83CE88
    Push(c, c.eax);  // 0067A377 push eax
    CallAt(c, 0x0011D890, 0x0067A37D);  // 0067A378 call 0x0011D890
    c.ecx = R32(c.eax);  // 0067A37D mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 0067A37F add esp, 0x08
    Push(c, c.ecx);  // 0067A382 push ecx
    Push(c, c.ecx);  // 0067A383 push ecx
    c.eax = c.esp;  // 0067A384 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0067A386 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 0067A38A mov [eax], esi
    CallAt(c, 0x0011E650, 0x0067A391);  // 0067A38C call 0x0011E650
    Push(c, c.esi);  // 0067A391 push esi
    CallAt(c, 0x0011DB20, 0x0067A397);  // 0067A392 call 0x0011DB20
    c.esp = c.esp + 0x18u;  // 0067A397 add esp, 0x18
    if (c.eax == 0) {  // 0067A39C jnz 0x0067A3A3
        c.eax = 0x922E94u;  // 0067A39E mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 0067A3A3 push 0x555635D6
    c.ecx = c.eax;  // 0067A3A8 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0067A3AF);  // 0067A3AA call 0x00458DA0
    Push(c, c.ecx);  // 0067A3AF push ecx
    c.ecx = c.esp;  // 0067A3B0 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0067A3B2 mov [esp+0x3C], esp
    Push(c, c.eax);  // 0067A3B6 push eax
    CallAt(c, 0x0011D5E0, 0x0067A3BC);  // 0067A3B7 call 0x0011D5E0
    Push(c, c.esi);  // 0067A3BC push esi
    CallAt(c, R32(0x922C44u), 0x0067A3C3);  // 0067A3BD call [0x00922C44]
    Push(c, c.esi);  // 0067A3C3 push esi
    CallAt(c, 0x0011DB20, 0x0067A3C9);  // 0067A3C4 call 0x0011DB20
    c.esi = c.eax;  // 0067A3C9 mov esi, eax
    c.esp = c.esp + 0xCu;  // 0067A3CB add esp, 0x0C
    if (c.esi == 0) {  // 0067A3D0 jnz 0x0067A3D7
        c.esi = 0x922E94u;  // 0067A3D2 mov esi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 0067A3D7 push 0x4C202FDE
    c.ecx = c.esi;  // 0067A3DC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0067A3E3);  // 0067A3DE call 0x0011DB70
    if (c.eax == 0) {  // 0067A3E5 jnz 0x0067A402
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0067A3E7 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x38u, uint8_t((c.edx & 0xFF)));  // 0067A3ED mov byte ptr [esp+0x38], dl
        c.eax = R32(c.esp + 0x38u);  // 0067A3F1 mov eax, [esp+0x38]
        Push(c, c.eax);  // 0067A3F5 push eax
        Push(c, 0x4C202FDEu);  // 0067A3F6 push 0x4C202FDE
        c.ecx = c.esi;  // 0067A3FB mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0067A402);  // 0067A3FD call 0x0011EA10
    }
    c.esi = R32(c.esp + 0x34u);  // 0067A402 mov esi, [esp+0x34]
    Push(c, c.esi);  // 0067A406 push esi
    W8(c.eax, uint8_t(0x0u));  // 0067A407 mov byte ptr [eax], 0x00
    CallAt(c, R32(0x922214u), 0x0067A410);  // 0067A40A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0067A410 add esp, 0x04
    if (c.eax != 0) {  // 0067A415 jz 0x0067A421
        Push(c, c.esi);  // 0067A417 push esi
        CallAt(c, R32(0x922574u), 0x0067A41E);  // 0067A418 call [0x00922574]
        c.esp = c.esp + 0x4u;  // 0067A41E add esp, 0x04
    }
    c.edi = R32(c.esp + 0x30u);  // 0067A421 mov edi, [esp+0x30]
    Push(c, c.edi);  // 0067A425 push edi
    CallAt(c, R32(0x922214u), 0x0067A42C);  // 0067A426 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0067A42C add esp, 0x04
    if (c.eax != 0) {  // 0067A431 jz 0x0067A43D
        Push(c, c.edi);  // 0067A433 push edi
        CallAt(c, R32(0x922574u), 0x0067A43A);  // 0067A434 call [0x00922574]
        c.esp = c.esp + 0x4u;  // 0067A43A add esp, 0x04
    }
    Push(c, c.esi);  // 0067A43D push esi
    CallAt(c, R32(0x922214u), 0x0067A444);  // 0067A43E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0067A444 add esp, 0x04
    if (c.eax != 0) {  // 0067A449 jz 0x0067A475
        Push(c, 0x0u);  // 0067A44B push 0x00
        Push(c, 0x0u);  // 0067A44D push 0x00
        Push(c, 0x3E800000u);  // 0067A44F push 0x3E800000
        Push(c, 0xC2B40000u);  // 0067A454 push 0xC2B40000
        Push(c, c.esi);  // 0067A459 push esi
        CallAt(c, R32(0x9227B0u), 0x0067A460);  // 0067A45A call [0x009227B0]
        Push(c, 0x0u);  // 0067A460 push 0x00
        Push(c, 0x0u);  // 0067A462 push 0x00
        Push(c, 0x0u);  // 0067A464 push 0x00
        c.ecx = c.esp + 0x48u;  // 0067A466 lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 0067A46A push ecx
        Push(c, c.esi);  // 0067A46B push esi
        CallAt(c, R32(0x9221DCu), 0x0067A472);  // 0067A46C call [0x009221DC]
        c.esp = c.esp + 0x28u;  // 0067A472 add esp, 0x28
    }
    Push(c, c.edi);  // 0067A475 push edi
    CallAt(c, R32(0x922214u), 0x0067A47C);  // 0067A476 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0067A47C add esp, 0x04
    if (c.eax != 0) {  // 0067A481 jz 0x0067A4AD
        Push(c, 0x0u);  // 0067A483 push 0x00
        Push(c, 0x0u);  // 0067A485 push 0x00
        Push(c, 0x3E800000u);  // 0067A487 push 0x3E800000
        Push(c, 0x42B40000u);  // 0067A48C push 0x42B40000
        Push(c, c.edi);  // 0067A491 push edi
        CallAt(c, R32(0x9227B0u), 0x0067A498);  // 0067A492 call [0x009227B0]
        Push(c, 0x0u);  // 0067A498 push 0x00
        Push(c, 0x0u);  // 0067A49A push 0x00
        Push(c, 0x0u);  // 0067A49C push 0x00
        c.edx = c.esp + 0x48u;  // 0067A49E lea edx, [esp+0x48]
        Push(c, c.edx);  // 0067A4A2 push edx
        Push(c, c.edi);  // 0067A4A3 push edi
        CallAt(c, R32(0x9221DCu), 0x0067A4AA);  // 0067A4A4 call [0x009221DC]
        c.esp = c.esp + 0x28u;  // 0067A4AA add esp, 0x28
    }
    Push(c, c.esi);  // 0067A4AD push esi
    CallAt(c, R32(0x922214u), 0x0067A4B4);  // 0067A4AE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0067A4B4 add esp, 0x04
    if (c.eax == 0) goto loc_0067A4D5;  // 0067A4B9 jz 0x0067A4D5
    Push(c, c.edi);  // 0067A4BB push edi
    CallAt(c, R32(0x922214u), 0x0067A4C2);  // 0067A4BC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0067A4C2 add esp, 0x04
    if (c.eax == 0) goto loc_0067A4D5;  // 0067A4C7 jz 0x0067A4D5
    Push(c, 0x83ABC8u);  // 0067A4C9 push 0x83ABC8
    Push(c, c.ecx);  // 0067A4CE push ecx
    c.eax = c.esp;  // 0067A4CF mov eax, esp
    W32(c.eax, c.esi);  // 0067A4D1 mov [eax], esi
    goto loc_0067A507;  // 0067A4D3 jmp 0x0067A507
loc_0067A4D5:
    Push(c, c.esi);  // 0067A4D5 push esi
    CallAt(c, R32(0x922214u), 0x0067A4DC);  // 0067A4D6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0067A4DC add esp, 0x04
    if (c.eax != 0) {  // 0067A4E1 jz 0x0067A4EF
        Push(c, 0x83ABC8u);  // 0067A4E3 push 0x83ABC8
        Push(c, c.ecx);  // 0067A4E8 push ecx
        c.eax = c.esp;  // 0067A4E9 mov eax, esp
        W32(c.eax, c.esi);  // 0067A4EB mov [eax], esi
        goto loc_0067A507;  // 0067A4ED jmp 0x0067A507
    }
    Push(c, c.edi);  // 0067A4EF push edi
    CallAt(c, R32(0x922214u), 0x0067A4F6);  // 0067A4F0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0067A4F6 add esp, 0x04
    if (c.eax == 0) goto loc_0067A513;  // 0067A4FB jz 0x0067A513
    Push(c, 0x83ABC8u);  // 0067A4FD push 0x83ABC8
    Push(c, c.ecx);  // 0067A502 push ecx
    c.eax = c.esp;  // 0067A503 mov eax, esp
    W32(c.eax, c.edi);  // 0067A505 mov [eax], edi
loc_0067A507:
    W32(c.esp + 0x40u, c.esp);  // 0067A507 mov [esp+0x40], esp
    CallAt(c, 0x0011E750, 0x0067A510);  // 0067A50B call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0067A510 add esp, 0x08
loc_0067A513:
    c.eax = R32(0x921F4Cu);  // 0067A513 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0067A51A jz 0x0067A521
        c.eax = c.eax + 0x4u;  // 0067A51C add eax, 0x04
        goto loc_0067A523;  // 0067A51F jmp 0x0067A523
    }
    c.eax = 0u;  // 0067A521 xor eax, eax
loc_0067A523:
    c.eax = R32(c.eax);  // 0067A523 mov eax, [eax]
    Push(c, 0x83E43796u);  // 0067A525 push 0x83E43796
    Push(c, c.eax);  // 0067A52A push eax
    CallAt(c, R32(0x9221A4u), 0x0067A531);  // 0067A52B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0067A531 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 0067A534 lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0067A538 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0067A545);  // 0067A540 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0067A545 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0067A549 pop edi
    c.esi = Pop(c);  // 0067A54A pop esi
    W32(c.fs_base, c.ecx);  // 0067A54B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0067A552 pop ebx
    c.esp = c.esp + 0x14u;  // 0067A553 add esp, 0x14
    return Ret(c);  // 0067A556 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00665A40) { decomp::BroLvl_troina_EndOn_Wait_SQD_HAW_MVT_08_MoveMove(ctx); }
DECOMP_FUNC(00678890) { decomp::BroLvl_troina_Event6ChurchSherman(ctx); }
DECOMP_FUNC(0067A170) { decomp::BroLvl_troina_KickOpenDoor(ctx); }
