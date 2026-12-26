// script / PIANLUPO mission section, agent 2 round 24: pianlupo level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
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

// BroLvl_pianlupo_TigerDeath (00605AE0): calls ScrField_Slot_D6EAFAD9 ("v_tiger_italy_d1"), ScrField_Slot_CC2BACA1 ("vehicle_explode"), ScrField_Slot_D70ABFB1 ("explo_metal_rand"), ScrField_Slot_D6EAFAD9 ("v_tiger_italy_d1"), ScrField_Slot_CC2BACA1 ("vehicle_explode"), ScrField_Slot_D70ABFB1 ("explo_metal_rand"), ScrField_Slot_D70ABFB1, the script interface's GScr_PlaySound, ScrField_Slot_CC2BACA1, the script interface's GScr_PlaySound, ScrField_Slot_D6EAFAD9, the script interface's GScr_SetModel, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake
void BroLvl_pianlupo_TigerDeath(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00605AE0 sub esp, 0x18
    Push(c, c.esi);  // 00605AE3 push esi
    c.esi = R32(c.esp + 0x24u);  // 00605AE4 mov esi, [esp+0x24]
    Push(c, 0x80E0BCu);  // 00605AE8 push 0x80E0BC
    Push(c, c.ecx);  // 00605AED push ecx
    c.eax = c.esp;  // 00605AEE mov eax, esp
    W32(c.eax, c.esi);  // 00605AF0 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x00605AF7);  // 00605AF2 call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 00605AF7 add esp, 0x04
    c.ecx = c.eax;  // 00605AFA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00605B01);  // 00605AFC call 0x0011DD20
    Push(c, 0x7F4E40u);  // 00605B01 push 0x7F4E40
    Push(c, c.ecx);  // 00605B06 push ecx
    c.eax = c.esp;  // 00605B07 mov eax, esp
    W32(c.eax, c.esi);  // 00605B09 mov [eax], esi
    CallAt(c, 0x0012BC60, 0x00605B10);  // 00605B0B call 0x0012BC60
    c.esp = c.esp + 0x4u;  // 00605B10 add esp, 0x04
    c.ecx = c.eax;  // 00605B13 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00605B1A);  // 00605B15 call 0x0011DD20
    Push(c, 0x8007A8u);  // 00605B1A push 0x8007A8
    Push(c, c.ecx);  // 00605B1F push ecx
    c.eax = c.esp;  // 00605B20 mov eax, esp
    W32(c.eax, c.esi);  // 00605B22 mov [eax], esi
    CallAt(c, 0x0012E570, 0x00605B29);  // 00605B24 call 0x0012E570
    c.esp = c.esp + 0x4u;  // 00605B29 add esp, 0x04
    c.ecx = c.eax;  // 00605B2C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00605B33);  // 00605B2E call 0x0011DD20
    c.esi = R32(c.esp + 0x20u);  // 00605B33 mov esi, [esp+0x20]
    Push(c, 0x80E0BCu);  // 00605B37 push 0x80E0BC
    Push(c, c.ecx);  // 00605B3C push ecx
    c.eax = c.esp;  // 00605B3D mov eax, esp
    W32(c.eax, c.esi);  // 00605B3F mov [eax], esi
    CallAt(c, 0x0012CF80, 0x00605B46);  // 00605B41 call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 00605B46 add esp, 0x04
    c.ecx = c.eax;  // 00605B49 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00605B50);  // 00605B4B call 0x0011DD20
    Push(c, 0x7F4E40u);  // 00605B50 push 0x7F4E40
    Push(c, c.ecx);  // 00605B55 push ecx
    c.eax = c.esp;  // 00605B56 mov eax, esp
    W32(c.eax, c.esi);  // 00605B58 mov [eax], esi
    CallAt(c, 0x0012BC60, 0x00605B5F);  // 00605B5A call 0x0012BC60
    c.esp = c.esp + 0x4u;  // 00605B5F add esp, 0x04
    c.ecx = c.eax;  // 00605B62 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00605B69);  // 00605B64 call 0x0011DD20
    Push(c, 0x8007A8u);  // 00605B69 push 0x8007A8
    Push(c, c.ecx);  // 00605B6E push ecx
    c.eax = c.esp;  // 00605B6F mov eax, esp
    W32(c.eax, c.esi);  // 00605B71 mov [eax], esi
    CallAt(c, 0x0012E570, 0x00605B78);  // 00605B73 call 0x0012E570
    c.esp = c.esp + 0x4u;  // 00605B78 add esp, 0x04
    c.ecx = c.eax;  // 00605B7B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00605B82);  // 00605B7D call 0x0011DD20
    Push(c, c.ecx);  // 00605B82 push ecx
    c.eax = c.esp;  // 00605B83 mov eax, esp
    W32(c.eax, c.esi);  // 00605B85 mov [eax], esi
    CallAt(c, 0x0012E570, 0x00605B8C);  // 00605B87 call 0x0012E570
    Push(c, 0x0u);  // 00605B8C push 0x00
    Push(c, 0x0u);  // 00605B8E push 0x00
    Push(c, 0x0u);  // 00605B90 push 0x00
    Push(c, c.eax);  // 00605B92 push eax
    Push(c, c.esi);  // 00605B93 push esi
    CallAt(c, R32(0x9221DCu), 0x00605B9A);  // 00605B94 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00605B9A add esp, 0x14
    c.eax = c.esp;  // 00605B9D mov eax, esp
    W32(c.eax, c.esi);  // 00605B9F mov [eax], esi
    CallAt(c, 0x0012BC60, 0x00605BA6);  // 00605BA1 call 0x0012BC60
    Push(c, 0x0u);  // 00605BA6 push 0x00
    Push(c, 0x0u);  // 00605BA8 push 0x00
    Push(c, 0x0u);  // 00605BAA push 0x00
    Push(c, c.eax);  // 00605BAC push eax
    Push(c, c.esi);  // 00605BAD push esi
    CallAt(c, R32(0x9221DCu), 0x00605BB4);  // 00605BAE call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00605BB4 add esp, 0x14
    c.eax = c.esp;  // 00605BB7 mov eax, esp
    W32(c.eax, c.esi);  // 00605BB9 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x00605BC0);  // 00605BBB call 0x0012CF80
    c.ecx = R32(0x921F04u);  // 00605BC0 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x844u);  // 00605BC6 mov edx, [ecx+0x844]
    Push(c, c.edx);  // 00605BCC push edx
    Push(c, c.eax);  // 00605BCD push eax
    Push(c, c.esi);  // 00605BCE push esi
    CallAt(c, R32(0x922548u), 0x00605BD5);  // 00605BCF call [0x00922548]
    c.eax = c.esp + 0x20u;  // 00605BD5 lea eax, [esp+0x20]
    Push(c, c.esi);  // 00605BD9 push esi
    Push(c, c.eax);  // 00605BDA push eax
    CallAt(c, R32(0x922B20u), 0x00605BE1);  // 00605BDB call [0x00922B20]
    c.ecx = R32(c.eax);  // 00605BE1 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00605BE3 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00605BE7 mov edx, [eax+0x04]
    Push(c, 0x45002000u);  // 00605BEA push 0x45002000
    c.ecx = c.esp + 0x20u;  // 00605BEF lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00605BF3 push ecx
    W32(c.esp + 0x28u, c.edx);  // 00605BF4 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00605BF8 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 00605BFB push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 00605C00 push 0x3ECCCCCD
    W32(c.esp + 0x34u, c.eax);  // 00605C05 mov [esp+0x34], eax
    CallAt(c, R32(0x922444u), 0x00605C0F);  // 00605C09 call [0x00922444]
    c.esp = c.esp + 0x28u;  // 00605C0F add esp, 0x28
    c.esi = Pop(c);  // 00605C12 pop esi
    c.esp = c.esp + 0x18u;  // 00605C13 add esp, 0x18
    return Ret(c);  // 00605C16 ret
}

// BroLvl_pianlupo_InitDebugCvars (00606620): calls ScrCall_GScr_GetCvar ("skipto"), the script interface's GScr_SetCvar ("skipto"), ScrCall_GScr_GetCvar ("artist"), the script interface's GScr_SetCvar ("artist"); in an SEH frame, its script strings released
void BroLvl_pianlupo_InitDebugCvars(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00606620 push 0xFFFFFFFF
    Push(c, 0x353414u);  // 00606622 push 0x353414
    c.eax = R32(c.fs_base);  // 00606627 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060662D push eax
    W32(c.fs_base, c.esp);  // 0060662E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00606635 sub esp, 0x08
    Push(c, c.ebx);  // 00606638 push ebx
    c.eax = c.esp + 0x4u;  // 00606639 lea eax, [esp+0x04]
    Push(c, 0x7F4CCCu);  // 0060663D push 0x7F4CCC
    Push(c, c.eax);  // 00606642 push eax
    CallAt(c, 0x0011A6B0, 0x00606648);  // 00606643 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00606648 push 0x82DFEB
    Push(c, c.eax);  // 0060664D push eax
    W32(c.esp + 0x24u, 0x0u);  // 0060664E mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D7C0, 0x0060665B);  // 00606656 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0060665B add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0060665E lea ecx, [esp+0x04]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00606662 mov bl, al
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00606664 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00606671);  // 0060666C call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00606673 jz 0x00606688
        Push(c, 0x82E098u);  // 00606675 push 0x82E098
        Push(c, 0x7F4CCCu);  // 0060667A push 0x7F4CCC
        CallAt(c, R32(0x9222E4u), 0x00606685);  // 0060667F call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00606685 add esp, 0x08
    }
    c.ecx = c.esp + 0x8u;  // 00606688 lea ecx, [esp+0x08]
    Push(c, 0x7F4CC4u);  // 0060668C push 0x7F4CC4
    Push(c, c.ecx);  // 00606691 push ecx
    CallAt(c, 0x0011A6B0, 0x00606697);  // 00606692 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00606697 push 0x82DFEB
    Push(c, c.eax);  // 0060669C push eax
    W32(c.esp + 0x24u, 0x1u);  // 0060669D mov dword ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D7C0, 0x006066AA);  // 006066A5 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006066AA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006066AD lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006066B1 mov bl, al
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006066B3 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006066C0);  // 006066BB call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 006066C2 pop ebx
    if (ua != 0) {  // 006066C3 jz 0x006066F4
        Push(c, 0x82E098u);  // 006066C5 push 0x82E098
        Push(c, 0x7F4CC4u);  // 006066CA push 0x7F4CC4
        CallAt(c, R32(0x9222E4u), 0x006066D5);  // 006066CF call [0x009222E4]
        c.edx = R32(0x921F04u);  // 006066D5 mov edx, [0x00921F04]
        c.esp = c.esp + 0x8u;  // 006066DB add esp, 0x08
        W8(c.edx + 0x9B0u, uint8_t(0x0u));  // 006066DE mov byte ptr [edx+0x9B0], 0x00
        c.ecx = R32(c.esp + 0x8u);  // 006066E5 mov ecx, [esp+0x08]
        W32(c.fs_base, c.ecx);  // 006066E9 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x14u;  // 006066F0 add esp, 0x14
        return Ret(c);  // 006066F3 ret
    }
    c.eax = R32(0x921F04u);  // 006066F4 mov eax, [0x00921F04]
    c.ecx = R32(c.esp + 0x8u);  // 006066F9 mov ecx, [esp+0x08]
    W8(c.eax + 0x9B0u, uint8_t(0x0u));  // 006066FD mov byte ptr [eax+0x9B0], 0x00
    W32(c.fs_base, c.ecx);  // 00606704 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0060670B add esp, 0x14
    return Ret(c);  // 0060670E ret
}

// BroLvl_pianlupo_PlaySoundWithNotify (00606840): calls the script interface's GScr_PlaySoundWithNotify; in an SEH frame, its script strings released
void BroLvl_pianlupo_PlaySoundWithNotify(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00606840 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00606846 push 0xFFFFFFFF
    Push(c, 0x353438u);  // 00606848 push 0x353438
    Push(c, c.eax);  // 0060684D push eax
    W32(c.fs_base, c.esp);  // 0060684E mov fs:[0x00000000], esp
    c.ecx = R32(c.esp + 0x10u);  // 00606855 mov ecx, [esp+0x10]
    Push(c, 0x0u);  // 00606859 push 0x00
    Push(c, 0x0u);  // 0060685B push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060685D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00606861 push eax
    Push(c, c.ecx);  // 00606862 push ecx
    W32(c.esp + 0x18u, 0x0u);  // 00606863 mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x92220Cu), 0x00606871);  // 0060686B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00606871 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00606874 lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 00606878 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00606885);  // 00606880 call 0x0011D640
    c.ecx = R32(c.esp);  // 00606885 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 00606888 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0060688F add esp, 0x0C
    return Ret(c);  // 00606892 ret
}

// BroLvl_pianlupo_PlaneFallWithFireTrail (006068A0): calls the script interface's Scr_AnglesToForward, the script interface's GScr_MoverMoveGravity, the script interface's GScr_RotateVelocity, the script interface's GScr_PlaySound ("plane_fire_trail"); in an SEH frame, its script strings released
void BroLvl_pianlupo_PlaneFallWithFireTrail(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006068A0 push 0xFFFFFFFF
    Push(c, 0x35344Au);  // 006068A2 push 0x35344A
    c.eax = R32(c.fs_base);  // 006068A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006068AD push eax
    W32(c.fs_base, c.esp);  // 006068AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 006068B5 sub esp, 0x24
    LoadSS(c, 0, R32(0x922EB8u));  // 006068B8 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 006068C0 push esi
    c.eax = c.esp + 0x3Cu;  // 006068C1 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 006068C5 push eax
    c.ecx = c.esp + 0x8u;  // 006068C6 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006068CA push ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006068CB movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006068D1 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006068D7 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922290u), 0x006068E3);  // 006068DD call [0x00922290]
    c.edx = R32(c.esp + 0xCu);  // 006068E3 mov edx, [esp+0x0C]
    c.eax = R32(c.esp + 0x10u);  // 006068E7 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 006068EB mov ecx, [esp+0x14]
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 006068EF movss xmm2, dword ptr [esp+0x50]
    c.esi = R32(c.esp + 0x40u);  // 006068F5 mov esi, [esp+0x40]
    W32(c.esp + 0x18u, c.edx);  // 006068F9 mov [esp+0x18], edx
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 006068FD movss xmm3, dword ptr [esp+0x18]
    Push(c, 0x40A00000u);  // 00606903 push 0x40A00000
    c.edx = c.esp + 0x28u;  // 00606908 lea edx, [esp+0x28]
    W32(c.esp + 0x20u, c.eax);  // 0060690C mov [esp+0x20], eax
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 00606910 movss xmm1, dword ptr [esp+0x20]
    W32(c.esp + 0x24u, c.ecx);  // 00606916 mov [esp+0x24], ecx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0060691A movss xmm0, dword ptr [esp+0x24]
    Push(c, c.edx);  // 00606920 push edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00606921 mulss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00606925 mulss xmm1, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00606929 mulss xmm3, xmm2
    Push(c, c.esi);  // 0060692D push esi
    W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 0060692E movss [esp+0x30], xmm3
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00606934 movss [esp+0x34], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0060693A movss [esp+0x38], xmm0
    CallAt(c, R32(0x9227A4u), 0x00606946);  // 00606940 call [0x009227A4]
    Push(c, 0x0u);  // 00606946 push 0x00
    Push(c, 0x0u);  // 00606948 push 0x00
    Push(c, 0x40A00000u);  // 0060694A push 0x40A00000
    c.eax = c.esp + 0x6Cu;  // 0060694F lea eax, [esp+0x6C]
    Push(c, c.eax);  // 00606953 push eax
    Push(c, c.esi);  // 00606954 push esi
    CallAt(c, R32(0x9227B8u), 0x0060695B);  // 00606955 call [0x009227B8]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x80u)));  // 0060695B mov al, byte ptr [esp+0x80]
    c.esp = c.esp + 0x28u;  // 00606962 add esp, 0x28
    if ((c.eax & 0xFF) != 0) {  // 00606967 jz 0x006069A5
        Push(c, 0x7F5E14u);  // 00606969 push 0x7F5E14
        c.ecx = c.esp + 0x4Cu;  // 0060696E lea ecx, [esp+0x4C]
        CallAt(c, 0x0011EB50, 0x00606977);  // 00606972 call 0x0011EB50
        Push(c, 0x0u);  // 00606977 push 0x00
        Push(c, 0x0u);  // 00606979 push 0x00
        Push(c, 0x0u);  // 0060697B push 0x00
        c.ecx = c.esp + 0x54u;  // 0060697D lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 00606981 push ecx
        Push(c, c.esi);  // 00606982 push esi
        W32(c.esp + 0x44u, 0x0u);  // 00606983 mov dword ptr [esp+0x44], 0x00
        CallAt(c, R32(0x9221DCu), 0x00606991);  // 0060698B call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 00606991 add esp, 0x14
        c.ecx = c.esp + 0x48u;  // 00606994 lea ecx, [esp+0x48]
        W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00606998 mov dword ptr [esp+0x30], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x006069A5);  // 006069A0 call 0x0011D640
    }
    c.ecx = R32(c.esp + 0x28u);  // 006069A5 mov ecx, [esp+0x28]
    c.esi = Pop(c);  // 006069A9 pop esi
    W32(c.fs_base, c.ecx);  // 006069AA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x30u;  // 006069B1 add esp, 0x30
    return Ret(c);  // 006069B4 ret
}

// BroLvl_pianlupo_AttachM1ToRightHand (00606FF0): calls the script interface's GScr_IsSentient, BroScr_PutGunInHand, the script interface's GScr_Attach ("xmodel/worldmodel_m1", "tag_weapon_right"); in an SEH frame, its script strings released
void BroLvl_pianlupo_AttachM1ToRightHand(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00606FF0 push 0xFFFFFFFF
    Push(c, 0x3534CAu);  // 00606FF2 push 0x3534CA
    c.eax = R32(c.fs_base);  // 00606FF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00606FFD push eax
    W32(c.fs_base, c.esp);  // 00606FFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00607005 sub esp, 0x08
    Push(c, c.esi);  // 00607008 push esi
    Push(c, 0x0u);  // 00607009 push 0x00
    c.ecx = c.esp + 0x8u;  // 0060700B lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x00607014);  // 0060700F call 0x0011D5D0
    c.esi = R32(c.esp + 0x1Cu);  // 00607014 mov esi, [esp+0x1C]
    Push(c, c.esi);  // 00607018 push esi
    W32(c.esp + 0x18u, 0x0u);  // 00607019 mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x922220u), 0x00607027);  // 00607021 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 00607027 add esp, 0x04
    if (c.eax != 0) {  // 0060702C jz 0x00607047
        c.eax = 0x36B1A5u;  // 0060702E mov eax, 0x36B1A5
        Push(c, c.eax);  // 00607033 push eax
        Push(c, c.ecx);  // 00607034 push ecx
        c.eax = c.esp;  // 00607035 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 00607037 mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 0060703B mov [eax], esi
        CallAt(c, 0x001AD3F0, 0x00607042);  // 0060703D call 0x001AD3F0
        c.esp = c.esp + 0x8u;  // 00607042 add esp, 0x08
        goto loc_0060708A;  // 00607045 jmp 0x0060708A
    }
    Push(c, 0x80E304u);  // 00607047 push 0x80E304
    c.ecx = c.esp + 0x8u;  // 0060704C lea ecx, [esp+0x08]
    CallAt(c, 0x0011DD20, 0x00607055);  // 00607050 call 0x0011DD20
    Push(c, 0x831E14u);  // 00607055 push 0x831E14
    c.ecx = c.esp + 0xCu;  // 0060705A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00607063);  // 0060705E call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00607063 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00607067 push eax
    c.ecx = c.esp + 0x8u;  // 00607068 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0060706C push ecx
    Push(c, c.esi);  // 0060706D push esi
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0060706E mov byte ptr [esp+0x20], 0x01
    CallAt(c, R32(0x9224D8u), 0x00607079);  // 00607073 call [0x009224D8]
    c.esp = c.esp + 0xCu;  // 00607079 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 0060707C lea ecx, [esp+0x08]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00607080 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0060708A);  // 00607085 call 0x0011D640
loc_0060708A:
    c.ecx = c.esp + 0x4u;  // 0060708A lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0060708E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060709B);  // 00607096 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0060709B mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0060709F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006070A6 pop esi
    c.esp = c.esp + 0x14u;  // 006070A7 add esp, 0x14
    return Ret(c);  // 006070AA ret
}

// BroLvl_pianlupo_DetachM1FromRightHand (006070B0): calls the script interface's GScr_IsSentient, BroScr_PutGunInHand, the script interface's GScr_DetachEx ("xmodel/worldmodel_m1", "tag_weapon_right"); in an SEH frame, its script strings released
void BroLvl_pianlupo_DetachM1FromRightHand(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006070B0 push 0xFFFFFFFF
    Push(c, 0x3534E4u);  // 006070B2 push 0x3534E4
    c.eax = R32(c.fs_base);  // 006070B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006070BD push eax
    W32(c.fs_base, c.esp);  // 006070BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006070C5 sub esp, 0x08
    Push(c, c.esi);  // 006070C8 push esi
    Push(c, 0x0u);  // 006070C9 push 0x00
    c.ecx = c.esp + 0x8u;  // 006070CB lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x006070D4);  // 006070CF call 0x0011D5D0
    c.esi = R32(c.esp + 0x1Cu);  // 006070D4 mov esi, [esp+0x1C]
    Push(c, c.esi);  // 006070D8 push esi
    W32(c.esp + 0x18u, 0x0u);  // 006070D9 mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x922220u), 0x006070E7);  // 006070E1 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006070E7 add esp, 0x04
    if (c.eax != 0) {  // 006070EC jz 0x00607107
        c.eax = 0x7151174u;  // 006070EE mov eax, 0x7151174
        Push(c, c.eax);  // 006070F3 push eax
        Push(c, c.ecx);  // 006070F4 push ecx
        c.eax = c.esp;  // 006070F5 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 006070F7 mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 006070FB mov [eax], esi
        CallAt(c, 0x001AD3F0, 0x00607102);  // 006070FD call 0x001AD3F0
        c.esp = c.esp + 0x8u;  // 00607102 add esp, 0x08
        goto loc_0060714C;  // 00607105 jmp 0x0060714C
    }
    Push(c, 0x80E304u);  // 00607107 push 0x80E304
    c.ecx = c.esp + 0x8u;  // 0060710C lea ecx, [esp+0x08]
    CallAt(c, 0x0011DD20, 0x00607115);  // 00607110 call 0x0011DD20
    Push(c, 0x831E14u);  // 00607115 push 0x831E14
    c.ecx = c.esp + 0xCu;  // 0060711A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00607123);  // 0060711E call 0x0011EB50
    Push(c, 0x0u);  // 00607123 push 0x00
    c.eax = c.esp + 0xCu;  // 00607125 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00607129 push eax
    c.ecx = c.esp + 0xCu;  // 0060712A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0060712E push ecx
    Push(c, c.esi);  // 0060712F push esi
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00607130 mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9224D0u), 0x0060713B);  // 00607135 call [0x009224D0]
    c.esp = c.esp + 0x10u;  // 0060713B add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0060713E lea ecx, [esp+0x08]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00607142 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0060714C);  // 00607147 call 0x0011D640
loc_0060714C:
    c.ecx = c.esp + 0x4u;  // 0060714C lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00607150 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060715D);  // 00607158 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0060715D mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00607161 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00607168 pop esi
    c.esp = c.esp + 0x14u;  // 00607169 add esp, 0x14
    return Ret(c);  // 0060716C ret
}

// BroLvl_pianlupo_PlayerSwitchToSlotWeapon (00607600): calls the script interface's GScr_PlayerGetWeaponSlotWeapon, the script interface's GScr_PlayerSwitchToWeapon; in an SEH frame, its script strings released
void BroLvl_pianlupo_PlayerSwitchToSlotWeapon(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00607600 push 0xFFFFFFFF
    Push(c, 0x353556u);  // 00607602 push 0x353556
    c.eax = R32(c.fs_base);  // 00607607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060760D push eax
    W32(c.fs_base, c.esp);  // 0060760E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00607615 push ecx
    Push(c, 0x0u);  // 00607616 push 0x00
    c.ecx = c.esp + 0x4u;  // 00607618 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0x0u);  // 0060761C mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D5D0, 0x00607629);  // 00607624 call 0x0011D5D0
    c.edx = R32(0x921F18u);  // 00607629 mov edx, [0x00921F18]
    c.eax = c.esp;  // 0060762F lea eax, [esp]
    Push(c, c.eax);  // 00607632 push eax
    c.ecx = c.esp + 0x1Cu;  // 00607633 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00607637 push ecx
    Push(c, c.edx);  // 00607638 push edx
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 00607639 mov byte ptr [esp+0x18], 0x01
    CallAt(c, R32(0x922860u), 0x00607644);  // 0060763E call [0x00922860]
    c.eax = R32(c.esp + 0xCu);  // 00607644 mov eax, [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 00607648 add esp, 0x0C
    if (c.eax != 0) {  // 0060764D jz 0x00607663
        c.ecx = R32(0x921F18u);  // 0060764F mov ecx, [0x00921F18]
        c.eax = c.esp;  // 00607655 lea eax, [esp]
        Push(c, c.eax);  // 00607658 push eax
        Push(c, c.ecx);  // 00607659 push ecx
        CallAt(c, R32(0x9227E0u), 0x00607660);  // 0060765A call [0x009227E0]
        c.esp = c.esp + 0x8u;  // 00607660 add esp, 0x08
    }
    c.ecx = c.esp;  // 00607663 lea ecx, [esp]
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 00607666 mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D640, 0x00607670);  // 0060766B call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00607670 lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00607674 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00607681);  // 0060767C call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00607681 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00607685 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0060768C add esp, 0x10
    return Ret(c);  // 0060768F ret
}

// BroLvl_pianlupo_PlayerTakeAllWeaponsAndNotify (00607690): calls the script interface's GScr_PlayerTakeAllWeapons, the script interface's Scr_QueueNotify (2 times)
void BroLvl_pianlupo_PlayerTakeAllWeaponsAndNotify(X86Context& c) {
    c.eax = R32(0x921F04u);  // 00607690 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00607695 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 0060769B push ecx
    CallAt(c, R32(0x9227D0u), 0x006076A2);  // 0060769C call [0x009227D0]
    c.eax = R32(0x921F04u);  // 006076A2 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 006076A7 add esp, 0x04
    if (c.eax != 0) {  // 006076AC jz 0x006076C4
        c.edx = R32(c.eax + 0x4u);  // 006076AE mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 006076B1 add eax, 0x04
        Push(c, 0x9894741Eu);  // 006076B4 push 0x9894741E
        Push(c, c.edx);  // 006076B9 push edx
        CallAt(c, R32(0x9221A4u), 0x006076C0);  // 006076BA call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 006076C0 add esp, 0x08
        return Ret(c);  // 006076C3 ret
    }
    c.eax = 0u;  // 006076C4 xor eax, eax
    c.edx = R32(c.eax);  // 006076C6 mov edx, [eax]
    Push(c, 0x9894741Eu);  // 006076C8 push 0x9894741E
    Push(c, c.edx);  // 006076CD push edx
    CallAt(c, R32(0x9221A4u), 0x006076D4);  // 006076CE call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006076D4 add esp, 0x08
    return Ret(c);  // 006076D7 ret
}

// Bro_pianlupo__CheckPoint_0 (00607DD0): calls the script interface's GScr_SaveCheckpoint ("chk0"); in an SEH frame, its script strings released
void Bro_pianlupo__CheckPoint_0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00607DD0 push 0xFFFFFFFF
    Push(c, 0x3535BEu);  // 00607DD2 push 0x3535BE
    c.eax = R32(c.fs_base);  // 00607DD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00607DDD push eax
    W32(c.fs_base, c.esp);  // 00607DDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00607DE5 push ecx
    c.eax = R32(0x921F04u);  // 00607DE6 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x864u);  // 00607DEB mov ecx, [eax+0x864]
    if (c.ecx != 0) goto loc_00607E3E;  // 00607DF3 jnz 0x00607E3E
    Push(c, 0x80E390u);  // 00607DF5 push 0x80E390
    c.ecx = c.esp + 0x4u;  // 00607DFA lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00607E03);  // 00607DFE call 0x0011EB50
    c.eax = R32(c.esp);  // 00607E03 mov eax, [esp]
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00607E08 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00607E10 jz 0x00607E17
        c.eax = c.eax + 0x6u;  // 00607E12 add eax, 0x06
        goto loc_00607E19;  // 00607E15 jmp 0x00607E19
    }
    c.eax = 0u;  // 00607E17 xor eax, eax
loc_00607E19:
    Push(c, c.eax);  // 00607E19 push eax
    CallAt(c, R32(0x922320u), 0x00607E20);  // 00607E1A call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00607E20 add esp, 0x04
    c.ecx = c.esp;  // 00607E23 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00607E26 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00607E33);  // 00607E2E call 0x0011D640
    c.eax = R32(0x921F04u);  // 00607E33 mov eax, [0x00921F04]
    W32(c.eax + 0x864u, R32(c.eax + 0x864u) + 1u);  // 00607E38 inc [eax+0x864]
loc_00607E3E:
    c.ecx = R32(c.esp + 0x4u);  // 00607E3E mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00607E42 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00607E49 add esp, 0x10
    return Ret(c);  // 00607E4C ret
}

// Bro_pianlupo__CheckPoint_1 (00607E50): calls the script interface's GScr_SaveCheckpoint ("chk1"); in an SEH frame, its script strings released
void Bro_pianlupo__CheckPoint_1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00607E50 push 0xFFFFFFFF
    Push(c, 0x3535D0u);  // 00607E52 push 0x3535D0
    c.eax = R32(c.fs_base);  // 00607E57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00607E5D push eax
    W32(c.fs_base, c.esp);  // 00607E5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00607E65 push ecx
    c.eax = R32(0x921F04u);  // 00607E66 mov eax, [0x00921F04]
    if (R32(c.eax + 0x864u) != 0x1u) goto loc_00607EBD;  // 00607E72 jnz 0x00607EBD
    Push(c, 0x801CF0u);  // 00607E74 push 0x801CF0
    c.ecx = c.esp + 0x4u;  // 00607E79 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00607E82);  // 00607E7D call 0x0011EB50
    c.eax = R32(c.esp);  // 00607E82 mov eax, [esp]
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00607E87 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00607E8F jz 0x00607E96
        c.eax = c.eax + 0x6u;  // 00607E91 add eax, 0x06
        goto loc_00607E98;  // 00607E94 jmp 0x00607E98
    }
    c.eax = 0u;  // 00607E96 xor eax, eax
loc_00607E98:
    Push(c, c.eax);  // 00607E98 push eax
    CallAt(c, R32(0x922320u), 0x00607E9F);  // 00607E99 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00607E9F add esp, 0x04
    c.ecx = c.esp;  // 00607EA2 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00607EA5 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00607EB2);  // 00607EAD call 0x0011D640
    c.eax = R32(0x921F04u);  // 00607EB2 mov eax, [0x00921F04]
    W32(c.eax + 0x864u, R32(c.eax + 0x864u) + 1u);  // 00607EB7 inc [eax+0x864]
loc_00607EBD:
    c.ecx = R32(c.esp + 0x4u);  // 00607EBD mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00607EC1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00607EC8 add esp, 0x10
    return Ret(c);  // 00607ECB ret
}

// Bro_pianlupo__CheckPoint_3 (00607ED0): calls the script interface's GScr_SaveCheckpoint ("chk3"); in an SEH frame, its script strings released
void Bro_pianlupo__CheckPoint_3(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00607ED0 push 0xFFFFFFFF
    Push(c, 0x3535E2u);  // 00607ED2 push 0x3535E2
    c.eax = R32(c.fs_base);  // 00607ED7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00607EDD push eax
    W32(c.fs_base, c.esp);  // 00607EDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00607EE5 push ecx
    c.eax = R32(0x921F04u);  // 00607EE6 mov eax, [0x00921F04]
    if (R32(c.eax + 0x864u) != 0x2u) goto loc_00607F3D;  // 00607EF2 jnz 0x00607F3D
    Push(c, 0x800E5Cu);  // 00607EF4 push 0x800E5C
    c.ecx = c.esp + 0x4u;  // 00607EF9 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00607F02);  // 00607EFD call 0x0011EB50
    c.eax = R32(c.esp);  // 00607F02 mov eax, [esp]
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00607F07 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00607F0F jz 0x00607F16
        c.eax = c.eax + 0x6u;  // 00607F11 add eax, 0x06
        goto loc_00607F18;  // 00607F14 jmp 0x00607F18
    }
    c.eax = 0u;  // 00607F16 xor eax, eax
loc_00607F18:
    Push(c, c.eax);  // 00607F18 push eax
    CallAt(c, R32(0x922320u), 0x00607F1F);  // 00607F19 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00607F1F add esp, 0x04
    c.ecx = c.esp;  // 00607F22 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00607F25 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00607F32);  // 00607F2D call 0x0011D640
    c.eax = R32(0x921F04u);  // 00607F32 mov eax, [0x00921F04]
    W32(c.eax + 0x864u, R32(c.eax + 0x864u) + 1u);  // 00607F37 inc [eax+0x864]
loc_00607F3D:
    c.ecx = R32(c.esp + 0x4u);  // 00607F3D mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00607F41 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00607F48 add esp, 0x10
    return Ret(c);  // 00607F4B ret
}

// Bro_pianlupo__CheckPoint_5 (00607F50): calls the script interface's GScr_SaveCheckpoint ("chk5"); in an SEH frame, its script strings released
void Bro_pianlupo__CheckPoint_5(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00607F50 push 0xFFFFFFFF
    Push(c, 0x3535F4u);  // 00607F52 push 0x3535F4
    c.eax = R32(c.fs_base);  // 00607F57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00607F5D push eax
    W32(c.fs_base, c.esp);  // 00607F5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00607F65 push ecx
    c.eax = R32(0x921F04u);  // 00607F66 mov eax, [0x00921F04]
    if (R32(c.eax + 0x864u) != 0x3u) goto loc_00607FBD;  // 00607F72 jnz 0x00607FBD
    Push(c, 0x800F40u);  // 00607F74 push 0x800F40
    c.ecx = c.esp + 0x4u;  // 00607F79 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00607F82);  // 00607F7D call 0x0011EB50
    c.eax = R32(c.esp);  // 00607F82 mov eax, [esp]
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00607F87 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00607F8F jz 0x00607F96
        c.eax = c.eax + 0x6u;  // 00607F91 add eax, 0x06
        goto loc_00607F98;  // 00607F94 jmp 0x00607F98
    }
    c.eax = 0u;  // 00607F96 xor eax, eax
loc_00607F98:
    Push(c, c.eax);  // 00607F98 push eax
    CallAt(c, R32(0x922320u), 0x00607F9F);  // 00607F99 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00607F9F add esp, 0x04
    c.ecx = c.esp;  // 00607FA2 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00607FA5 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00607FB2);  // 00607FAD call 0x0011D640
    c.eax = R32(0x921F04u);  // 00607FB2 mov eax, [0x00921F04]
    W32(c.eax + 0x864u, R32(c.eax + 0x864u) + 1u);  // 00607FB7 inc [eax+0x864]
loc_00607FBD:
    c.ecx = R32(c.esp + 0x4u);  // 00607FBD mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00607FC1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00607FC8 add esp, 0x10
    return Ret(c);  // 00607FCB ret
}

// Bro_pianlupo__CheckPoint_7 (00607FD0): calls the script interface's GScr_SaveCheckpoint ("chk7"); in an SEH frame, its script strings released
void Bro_pianlupo__CheckPoint_7(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00607FD0 push 0xFFFFFFFF
    Push(c, 0x353606u);  // 00607FD2 push 0x353606
    c.eax = R32(c.fs_base);  // 00607FD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00607FDD push eax
    W32(c.fs_base, c.esp);  // 00607FDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00607FE5 push ecx
    c.eax = R32(0x921F04u);  // 00607FE6 mov eax, [0x00921F04]
    if (R32(c.eax + 0x864u) != 0x4u) goto loc_0060803D;  // 00607FF2 jnz 0x0060803D
    Push(c, 0x800A0Cu);  // 00607FF4 push 0x800A0C
    c.ecx = c.esp + 0x4u;  // 00607FF9 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00608002);  // 00607FFD call 0x0011EB50
    c.eax = R32(c.esp);  // 00608002 mov eax, [esp]
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00608007 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0060800F jz 0x00608016
        c.eax = c.eax + 0x6u;  // 00608011 add eax, 0x06
        goto loc_00608018;  // 00608014 jmp 0x00608018
    }
    c.eax = 0u;  // 00608016 xor eax, eax
loc_00608018:
    Push(c, c.eax);  // 00608018 push eax
    CallAt(c, R32(0x922320u), 0x0060801F);  // 00608019 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0060801F add esp, 0x04
    c.ecx = c.esp;  // 00608022 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00608025 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00608032);  // 0060802D call 0x0011D640
    c.eax = R32(0x921F04u);  // 00608032 mov eax, [0x00921F04]
    W32(c.eax + 0x864u, R32(c.eax + 0x864u) + 1u);  // 00608037 inc [eax+0x864]
loc_0060803D:
    c.ecx = R32(c.esp + 0x4u);  // 0060803D mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00608041 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00608048 add esp, 0x10
    return Ret(c);  // 0060804B ret
}

// Bro_pianlupo__CheckPoint_10 (00608050): calls the script interface's GScr_SaveCheckpoint ("chk10"); in an SEH frame, its script strings released
void Bro_pianlupo__CheckPoint_10(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00608050 push 0xFFFFFFFF
    Push(c, 0x353618u);  // 00608052 push 0x353618
    c.eax = R32(c.fs_base);  // 00608057 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060805D push eax
    W32(c.fs_base, c.esp);  // 0060805E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00608065 push ecx
    c.eax = R32(0x921F04u);  // 00608066 mov eax, [0x00921F04]
    if (R32(c.eax + 0x864u) != 0x5u) goto loc_006080BD;  // 00608072 jnz 0x006080BD
    Push(c, 0x80E398u);  // 00608074 push 0x80E398
    c.ecx = c.esp + 0x4u;  // 00608079 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00608082);  // 0060807D call 0x0011EB50
    c.eax = R32(c.esp);  // 00608082 mov eax, [esp]
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00608087 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0060808F jz 0x00608096
        c.eax = c.eax + 0x6u;  // 00608091 add eax, 0x06
        goto loc_00608098;  // 00608094 jmp 0x00608098
    }
    c.eax = 0u;  // 00608096 xor eax, eax
loc_00608098:
    Push(c, c.eax);  // 00608098 push eax
    CallAt(c, R32(0x922320u), 0x0060809F);  // 00608099 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0060809F add esp, 0x04
    c.ecx = c.esp;  // 006080A2 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006080A5 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006080B2);  // 006080AD call 0x0011D640
    c.eax = R32(0x921F04u);  // 006080B2 mov eax, [0x00921F04]
    W32(c.eax + 0x864u, R32(c.eax + 0x864u) + 1u);  // 006080B7 inc [eax+0x864]
loc_006080BD:
    c.ecx = R32(c.esp + 0x4u);  // 006080BD mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006080C1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006080C8 add esp, 0x10
    return Ret(c);  // 006080CB ret
}

// Bro_pianlupo__CheckPoint_11 (006080D0): calls the script interface's GScr_SaveCheckpoint ("chk11"); in an SEH frame, its script strings released
void Bro_pianlupo__CheckPoint_11(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006080D0 push 0xFFFFFFFF
    Push(c, 0x35362Au);  // 006080D2 push 0x35362A
    c.eax = R32(c.fs_base);  // 006080D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006080DD push eax
    W32(c.fs_base, c.esp);  // 006080DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006080E5 push ecx
    c.eax = R32(0x921F04u);  // 006080E6 mov eax, [0x00921F04]
    if (R32(c.eax + 0x864u) != 0x6u) goto loc_0060813D;  // 006080F2 jnz 0x0060813D
    Push(c, 0x80E3A0u);  // 006080F4 push 0x80E3A0
    c.ecx = c.esp + 0x4u;  // 006080F9 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00608102);  // 006080FD call 0x0011EB50
    c.eax = R32(c.esp);  // 00608102 mov eax, [esp]
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00608107 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0060810F jz 0x00608116
        c.eax = c.eax + 0x6u;  // 00608111 add eax, 0x06
        goto loc_00608118;  // 00608114 jmp 0x00608118
    }
    c.eax = 0u;  // 00608116 xor eax, eax
loc_00608118:
    Push(c, c.eax);  // 00608118 push eax
    CallAt(c, R32(0x922320u), 0x0060811F);  // 00608119 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0060811F add esp, 0x04
    c.ecx = c.esp;  // 00608122 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00608125 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00608132);  // 0060812D call 0x0011D640
    c.eax = R32(0x921F04u);  // 00608132 mov eax, [0x00921F04]
    W32(c.eax + 0x864u, R32(c.eax + 0x864u) + 1u);  // 00608137 inc [eax+0x864]
loc_0060813D:
    c.ecx = R32(c.esp + 0x4u);  // 0060813D mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00608141 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00608148 add esp, 0x10
    return Ret(c);  // 0060814B ret
}

// Bro_pianlupo__CheckPoint_12 (00608150): calls the script interface's GScr_SaveCheckpoint ("chk12"); in an SEH frame, its script strings released
void Bro_pianlupo__CheckPoint_12(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00608150 push 0xFFFFFFFF
    Push(c, 0x35363Cu);  // 00608152 push 0x35363C
    c.eax = R32(c.fs_base);  // 00608157 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060815D push eax
    W32(c.fs_base, c.esp);  // 0060815E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00608165 push ecx
    c.eax = R32(0x921F04u);  // 00608166 mov eax, [0x00921F04]
    if (R32(c.eax + 0x864u) != 0x7u) goto loc_006081BD;  // 00608172 jnz 0x006081BD
    Push(c, 0x80E3A8u);  // 00608174 push 0x80E3A8
    c.ecx = c.esp + 0x4u;  // 00608179 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00608182);  // 0060817D call 0x0011EB50
    c.eax = R32(c.esp);  // 00608182 mov eax, [esp]
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00608187 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0060818F jz 0x00608196
        c.eax = c.eax + 0x6u;  // 00608191 add eax, 0x06
        goto loc_00608198;  // 00608194 jmp 0x00608198
    }
    c.eax = 0u;  // 00608196 xor eax, eax
loc_00608198:
    Push(c, c.eax);  // 00608198 push eax
    CallAt(c, R32(0x922320u), 0x0060819F);  // 00608199 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0060819F add esp, 0x04
    c.ecx = c.esp;  // 006081A2 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006081A5 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006081B2);  // 006081AD call 0x0011D640
    c.eax = R32(0x921F04u);  // 006081B2 mov eax, [0x00921F04]
    W32(c.eax + 0x864u, R32(c.eax + 0x864u) + 1u);  // 006081B7 inc [eax+0x864]
loc_006081BD:
    c.ecx = R32(c.esp + 0x4u);  // 006081BD mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006081C1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006081C8 add esp, 0x10
    return Ret(c);  // 006081CB ret
}

// BroLvl_pianlupo_Vec3SquareComponents (00608570): (vec*) each of the three floats of the vector squared in place
void BroLvl_pianlupo_Vec3SquareComponents(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00608570 sub esp, 0x0C
    c.eax = R32(c.esp + 0x10u);  // 00608573 mov eax, [esp+0x10]
    LoadSS(c, 0, R32(c.eax));  // 00608577 movss xmm0, dword ptr [eax]
    c.xmm[1] = c.xmm[0];  // 0060857B movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0060857E mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00608582 movss xmm0, dword ptr [eax+0x04]
    W32(c.esp, c.xmm[1].u[0]);  // 00608587 movss [esp], xmm1
    c.ecx = R32(c.esp);  // 0060858C mov ecx, [esp]
    c.xmm[1] = c.xmm[0];  // 0060858F movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00608592 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00608596 movss xmm0, dword ptr [eax+0x08]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0060859B movss [esp+0x04], xmm1
    c.edx = R32(c.esp + 0x4u);  // 006085A1 mov edx, [esp+0x04]
    c.xmm[1] = c.xmm[0];  // 006085A5 movaps xmm1, xmm0
    W32(c.eax, c.ecx);  // 006085A8 mov [eax], ecx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 006085AA mulss xmm1, xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 006085AE movss [esp+0x08], xmm1
    c.ecx = R32(c.esp + 0x8u);  // 006085B4 mov ecx, [esp+0x08]
    W32(c.eax + 0x4u, c.edx);  // 006085B8 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 006085BB mov [eax+0x08], ecx
    c.esp = c.esp + 0xCu;  // 006085BE add esp, 0x0C
    return Ret(c);  // 006085C1 ret
}

// BroLvl_pianlupo_SetGoalNodeByTargetname (006088A0): calls the script interface's GScr_GetNode ("targetname"), the script interface's GScr_SetGoalNode; in an SEH frame, its script strings released
void BroLvl_pianlupo_SetGoalNodeByTargetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006088A0 push 0xFFFFFFFF
    Push(c, 0x3536A2u);  // 006088A2 push 0x3536A2
    c.eax = R32(c.fs_base);  // 006088A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006088AD push eax
    W32(c.fs_base, c.esp);  // 006088AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006088B5 sub esp, 0x08
    Push(c, 0x82DDA8u);  // 006088B8 push 0x82DDA8
    c.ecx = c.esp + 0x4u;  // 006088BD lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0x0u);  // 006088C1 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011EB50, 0x006088CE);  // 006088C9 call 0x0011EB50
    Push(c, 0x0u);  // 006088CE push 0x00
    Push(c, 0x0u);  // 006088D0 push 0x00
    c.eax = c.esp + 0x8u;  // 006088D2 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006088D6 push eax
    c.ecx = c.esp + 0x24u;  // 006088D7 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006088DB push ecx
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 006088DC mov byte ptr [esp+0x20], 0x01
    CallAt(c, R32(0x9221CCu), 0x006088E7);  // 006088E1 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006088E7 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.eax);  // 006088ED mov [esp+0x04], eax
    if (ua == ub) {  // 006088F1 jnz 0x006088FB
        W32(c.esp + 0x4u, 0x0u);  // 006088F3 mov dword ptr [esp+0x04], 0x00
    }
    c.ecx = c.esp;  // 006088FB lea ecx, [esp]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 006088FE mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x00608908);  // 00608903 call 0x0011D640
    c.eax = R32(0x921F18u);  // 00608908 mov eax, [0x00921F18]
    c.edx = c.esp + 0x4u;  // 0060890D lea edx, [esp+0x04]
    Push(c, c.edx);  // 00608911 push edx
    Push(c, c.eax);  // 00608912 push eax
    CallAt(c, R32(0x922618u), 0x00608919);  // 00608913 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00608919 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0060891C lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00608920 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060892D);  // 00608928 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0060892D mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00608931 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00608938 add esp, 0x14
    return Ret(c);  // 0060893B ret
}

// BroLvl_pianlupo_MoveFriendlyChainTrigger (00608940): calls BroScr_MoveFriendlyChainTrigger; in an SEH frame, its script strings released
void BroLvl_pianlupo_MoveFriendlyChainTrigger(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00608940 push 0xFFFFFFFF
    Push(c, 0x3536B4u);  // 00608942 push 0x3536B4
    c.eax = R32(c.fs_base);  // 00608947 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060894D push eax
    W32(c.fs_base, c.esp);  // 0060894E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00608955 push ecx
    Push(c, c.ecx);  // 00608956 push ecx
    c.eax = c.esp + 0x18u;  // 00608957 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 0060895B mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0060895D mov [esp+0x04], esp
    Push(c, c.eax);  // 00608961 push eax
    W32(c.esp + 0x14u, 0x0u);  // 00608962 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x0060896F);  // 0060896A call 0x0011D5E0
    CallAt(c, 0x001A7B70, 0x00608974);  // 0060896F call 0x001A7B70
    c.esp = c.esp + 0x4u;  // 00608974 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 00608977 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0060897B mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00608988);  // 00608983 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00608988 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0060898C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00608993 add esp, 0x10
    return Ret(c);  // 00608996 ret
}

// BroLvl_pianlupo_ActorSetFloat82cFromInt (00608A40): calls the script interface's ScrActor_SetFloat_82c
void BroLvl_pianlupo_ActorSetFloat82cFromInt(X86Context& c) {
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0xCu)));  // 00608A40 cvtsi2ss xmm0, [esp+0x0C]
    c.eax = R32(c.esp + 0x8u);  // 00608A46 mov eax, [esp+0x08]
    Push(c, c.ecx);  // 00608A4A push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00608A4B movss [esp], xmm0
    Push(c, c.eax);  // 00608A50 push eax
    CallAt(c, R32(0x922C8Cu), 0x00608A57);  // 00608A51 call [0x00922C8C]
    c.esp = c.esp + 0x8u;  // 00608A57 add esp, 0x08
    return Ret(c);  // 00608A5A ret
}

// BroLvl_pianlupo_GiveDefaultWeapons (00608A60): calls the script interface's GScr_PlayerGiveWeapon ("m1garand"), the script interface's GScr_PlayerGiveWeapon ("thompson"), the script interface's GScr_PlayerGiveWeapon ("fraggrenade"), the script interface's GScr_PlayerSwitchToWeapon ("m1garand"); in an SEH frame, its script strings released
void BroLvl_pianlupo_GiveDefaultWeapons(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00608A60 push 0xFFFFFFFF
    Push(c, 0x3536F0u);  // 00608A62 push 0x3536F0
    c.eax = R32(c.fs_base);  // 00608A67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00608A6D push eax
    W32(c.fs_base, c.esp);  // 00608A6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00608A75 sub esp, 0x08
    Push(c, c.esi);  // 00608A78 push esi
    Push(c, 0x7F88C0u);  // 00608A79 push 0x7F88C0
    c.ecx = c.esp + 0x8u;  // 00608A7E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00608A87);  // 00608A82 call 0x0011EB50
    c.ecx = R32(0x921F18u);  // 00608A87 mov ecx, [0x00921F18]
    c.eax = c.esp + 0x4u;  // 00608A8D lea eax, [esp+0x04]
    Push(c, c.eax);  // 00608A91 push eax
    Push(c, c.ecx);  // 00608A92 push ecx
    W32(c.esp + 0x1Cu, 0x0u);  // 00608A93 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x9227C4u), 0x00608AA1);  // 00608A9B call [0x009227C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00608AA1 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00608AA4 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00608AA7 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00608AAB mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00608AB4);  // 00608AAF call 0x0011D640
    Push(c, 0x7F88CCu);  // 00608AB4 push 0x7F88CC
    c.ecx = c.esp + 0x8u;  // 00608AB9 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00608AC2);  // 00608ABD call 0x0011EB50
    c.eax = R32(0x921F18u);  // 00608AC2 mov eax, [0x00921F18]
    c.edx = c.esp + 0x4u;  // 00608AC7 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00608ACB push edx
    Push(c, c.eax);  // 00608ACC push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 00608ACD mov dword ptr [esp+0x1C], 0x01
    CallAt(c, R32(0x9227C4u), 0x00608ADB);  // 00608AD5 call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 00608ADB add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00608ADE lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00608AE2 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00608AEB);  // 00608AE6 call 0x0011D640
    Push(c, 0x839978u);  // 00608AEB push 0x839978
    c.ecx = c.esp + 0x8u;  // 00608AF0 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00608AF9);  // 00608AF4 call 0x0011EB50
    c.edx = R32(0x921F18u);  // 00608AF9 mov edx, [0x00921F18]
    c.ecx = c.esp + 0x4u;  // 00608AFF lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00608B03 push ecx
    Push(c, c.edx);  // 00608B04 push edx
    W32(c.esp + 0x1Cu, 0x2u);  // 00608B05 mov dword ptr [esp+0x1C], 0x02
    CallAt(c, R32(0x9227C4u), 0x00608B13);  // 00608B0D call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 00608B13 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00608B16 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00608B1A mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00608B23);  // 00608B1E call 0x0011D640
    Push(c, 0x7F88C0u);  // 00608B23 push 0x7F88C0
    c.ecx = c.esp + 0xCu;  // 00608B28 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00608B31);  // 00608B2C call 0x0011EB50
    c.ecx = R32(0x921F18u);  // 00608B31 mov ecx, [0x00921F18]
    c.eax = c.esp + 0x8u;  // 00608B37 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00608B3B push eax
    Push(c, c.ecx);  // 00608B3C push ecx
    W32(c.esp + 0x1Cu, 0x3u);  // 00608B3D mov dword ptr [esp+0x1C], 0x03
    CallAt(c, R32(0x9227E0u), 0x00608B4B);  // 00608B45 call [0x009227E0]
    c.esp = c.esp + 0x8u;  // 00608B4B add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00608B4E lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 00608B52 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00608B5B);  // 00608B56 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00608B5B mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 00608B5F pop esi
    W32(c.fs_base, c.ecx);  // 00608B60 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00608B67 add esp, 0x14
    return Ret(c);  // 00608B6A ret
}

// BroLvl_pianlupo_RandomlyNegateInt (00608BA0): (out*, value) *out = -value or value, by the script interface's Scr_RandomInt(1)
void BroLvl_pianlupo_RandomlyNegateInt(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x1u);  // 00608BA0 push 0x01
    CallAt(c, R32(0x92222Cu), 0x00608BA8);  // 00608BA2 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 00608BA8 add esp, 0x04
    ua = c.eax; ub = 0x1u;
    c.eax = R32(c.esp + 0x4u);  // 00608BAE mov eax, [esp+0x04]
    if (int32_t(ua) < int32_t(ub)) {  // 00608BB2 jnl 0x00608BBD
        c.ecx = R32(c.esp + 0x8u);  // 00608BB4 mov ecx, [esp+0x08]
        c.ecx = 0u - c.ecx;  // 00608BB8 neg ecx
        W32(c.eax, c.ecx);  // 00608BBA mov [eax], ecx
        return Ret(c);  // 00608BBC ret
    }
    c.edx = R32(c.esp + 0x8u);  // 00608BBD mov edx, [esp+0x08]
    W32(c.eax, c.edx);  // 00608BC1 mov [eax], edx
    return Ret(c);  // 00608BC3 ret
}

// BroLvl_pianlupo_RandomlyNegateFloat (00608BD0): (out*, value) *out = -value or value, by the script interface's Scr_RandomFloat(1.0) against the float at 0x83EB24
void BroLvl_pianlupo_RandomlyNegateFloat(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0x3F800000u);  // 00608BD0 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x00608BDB);  // 00608BD5 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 00608BDB fld [0x0083EB24]
    c.eax = R32(c.esp + 0x8u);  // 00608BE1 mov eax, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00608BE5 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00608BE8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00608BEA fstp st0
    if (da > db) {  // 00608BEC jbe 0x00608BFC
        c.xmm[0] = X86Xmm{};  // 00608BEE xorps xmm0, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x8u);  // 00608BF1 subss xmm0, [esp+0x08]
        W32(c.eax, c.xmm[0].u[0]);  // 00608BF7 movss [eax], xmm0
        return Ret(c);  // 00608BFB ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 00608BFC mov ecx, [esp+0x08]
    W32(c.eax, c.ecx);  // 00608C00 mov [eax], ecx
    return Ret(c);  // 00608C02 ret
}

// BroLvl_pianlupo_SpawnOriginSoundOnPlayer (00608C10): calls the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's GScr_PlaySound; in an SEH frame, its script strings released
void BroLvl_pianlupo_SpawnOriginSoundOnPlayer(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00608C10 push 0xFFFFFFFF
    Push(c, 0x35370Au);  // 00608C12 push 0x35370A
    c.eax = R32(c.fs_base);  // 00608C17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00608C1D push eax
    W32(c.fs_base, c.esp);  // 00608C1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00608C25 sub esp, 0x1C
    Push(c, c.esi);  // 00608C28 push esi
    Push(c, 0x83AB88u);  // 00608C29 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 00608C2E lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, 0x0u);  // 00608C32 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011EB50, 0x00608C3F);  // 00608C3A call 0x0011EB50
    c.eax = R32(0x921F18u);  // 00608C3F mov eax, [0x00921F18]
    Push(c, c.eax);  // 00608C44 push eax
    c.ecx = c.esp + 0x18u;  // 00608C45 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00608C49 push ecx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00608C4A mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x922B20u), 0x00608C55);  // 00608C4F call [0x00922B20]
    c.edx = R32(c.eax);  // 00608C55 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 00608C57 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 00608C5B mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 00608C5E mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 00608C62 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00608C65 push 0x00
    c.eax = c.esp + 0x14u;  // 00608C67 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00608C6B push eax
    c.ecx = c.esp + 0x14u;  // 00608C6C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00608C70 push ecx
    W32(c.esp + 0x24u, c.edx);  // 00608C71 mov [esp+0x24], edx
    CallAt(c, R32(0x9222F0u), 0x00608C7B);  // 00608C75 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00608C7B add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00608C7E lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00608C82 mov esi, eax
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 00608C84 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x00608C8E);  // 00608C89 call 0x0011D640
    c.edx = R32(0x921F18u);  // 00608C8E mov edx, [0x00921F18]
    Push(c, c.edx);  // 00608C94 push edx
    Push(c, c.esi);  // 00608C95 push esi
    CallAt(c, R32(0x9224FCu), 0x00608C9C);  // 00608C96 call [0x009224FC]
    c.eax = R32(0x922E88u);  // 00608C9C mov eax, [0x00922E88]
    Push(c, 0x0u);  // 00608CA1 push 0x00
    Push(c, 0x1u);  // 00608CA3 push 0x01
    Push(c, c.eax);  // 00608CA5 push eax
    c.ecx = c.esp + 0x48u;  // 00608CA6 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00608CAA push ecx
    Push(c, c.esi);  // 00608CAB push esi
    CallAt(c, R32(0x9221DCu), 0x00608CB2);  // 00608CAC call [0x009221DC]
    c.edx = R32(0x921F04u);  // 00608CB2 mov edx, [0x00921F04]
    W32(c.edx + 0x94Cu, c.eax);  // 00608CB8 mov [edx+0x94C], eax
    c.eax = R32(0x921F04u);  // 00608CBE mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 00608CC3 add esp, 0x1C
    c.ecx = c.esp + 0x34u;  // 00608CC6 lea ecx, [esp+0x34]
    W8(c.eax + 0x9BCu, uint8_t(0x1u));  // 00608CCA mov byte ptr [eax+0x9BC], 0x01
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00608CD1 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00608CDE);  // 00608CD9 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00608CDE mov ecx, [esp+0x20]
    c.esi = Pop(c);  // 00608CE2 pop esi
    W32(c.fs_base, c.ecx);  // 00608CE3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00608CEA add esp, 0x28
    return Ret(c);  // 00608CED ret
}

// BroLvl_pianlupo_FreeLevelSound (00608CF0): calls the script interface's GScr_FreeSound
void BroLvl_pianlupo_FreeLevelSound(X86Context& c) {
    c.eax = R32(0x921F04u);  // 00608CF0 mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x9BCu)));  // 00608CF5 mov cl, byte ptr [eax+0x9BC]
    if ((c.ecx & 0xFF) != 0) {  // 00608CFD jz 0x00608D2D
        c.eax = R32(c.eax + 0x94Cu);  // 00608CFF mov eax, [eax+0x94C]
        Push(c, c.eax);  // 00608D05 push eax
        CallAt(c, R32(0x9221F4u), 0x00608D0C);  // 00608D06 call [0x009221F4]
        c.ecx = R32(0x921F04u);  // 00608D0C mov ecx, [0x00921F04]
        W8(c.ecx + 0x9BCu, uint8_t(0x0u));  // 00608D12 mov byte ptr [ecx+0x9BC], 0x00
        c.edx = R32(0x921F04u);  // 00608D19 mov edx, [0x00921F04]
        c.eax = R32(0x922EC0u);  // 00608D1F mov eax, [0x00922EC0]
        c.esp = c.esp + 0x4u;  // 00608D24 add esp, 0x04
        W32(c.edx + 0x94Cu, c.eax);  // 00608D27 mov [edx+0x94C], eax
    }
    return Ret(c);  // 00608D2D ret
}

// BroLvl_pianlupo_ZoneClearLevelField (00608D40): calls the script interface's GScr_ZoneClearField34
void BroLvl_pianlupo_ZoneClearLevelField(X86Context& c) {
    c.eax = R32(0x921F04u);  // 00608D40 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x844u);  // 00608D45 mov ecx, [eax+0x844]
    Push(c, c.ecx);  // 00608D4B push ecx
    CallAt(c, R32(0x9224A8u), 0x00608D52);  // 00608D4C call [0x009224A8]
    c.ecx = Pop(c);  // 00608D52 pop ecx
    return Ret(c);  // 00608D53 ret
}

// LevelScript_pianlupo_AnimHandles_pianlupo_shooting_drones (006096B0): no calls: works on its arguments and the words they point to
void LevelScript_pianlupo_AnimHandles_pianlupo_shooting_drones(X86Context& c) {
    if (c.ecx <= 0xB3B0CD9Bu) {  // 006096B6 jnbe 0x006097BD
        if (c.ecx != 0xB3B0CD9Bu) {  // 006096BC jz 0x006097A2
            if (c.ecx <= 0x95E17D35u) {  // 006096C8 jnbe 0x00609758
                if (c.ecx != 0x95E17D35u) {  // 006096CE jz 0x0060973D
                    if (c.ecx != 0x85AFAE9u) {  // 006096D6 jz 0x00609722
                        if (c.ecx != 0x5EA0D02Eu) {  // 006096DE jz 0x00609707
                            if (c.ecx != 0x95E17D34u) goto loc_0060985F;  // 006096E6 jnz 0x0060985F
                            if (c.eax != 0) {  // 006096EE jz 0x006096FE
                                c.ecx = R32(0x8CA0D0u);  // 006096F0 mov ecx, [0x008CA0D0]
                                W32(c.eax, c.ecx);  // 006096F6 mov [eax], ecx
                                c.eax = R32(0x8CA0D0u);  // 006096F8 mov eax, [0x008CA0D0]
                                return Ret(c);  // 006096FD ret
                            }
                            W32(0x8CA0D0u, c.edx);  // 006096FE mov [0x008CA0D0], edx
                            c.eax = c.edx;  // 00609704 mov eax, edx
                            return Ret(c);  // 00609706 ret
                        }
                        if (c.eax != 0) {  // 00609709 jz 0x00609719
                            c.edx = R32(0x8CA07Cu);  // 0060970B mov edx, [0x008CA07C]
                            W32(c.eax, c.edx);  // 00609711 mov [eax], edx
                            c.eax = R32(0x8CA07Cu);  // 00609713 mov eax, [0x008CA07C]
                            return Ret(c);  // 00609718 ret
                        }
                        W32(0x8CA07Cu, c.edx);  // 00609719 mov [0x008CA07C], edx
                        c.eax = c.edx;  // 0060971F mov eax, edx
                        return Ret(c);  // 00609721 ret
                    }
                    if (c.eax != 0) {  // 00609724 jz 0x00609734
                        c.ecx = R32(0x8CA10Cu);  // 00609726 mov ecx, [0x008CA10C]
                        W32(c.eax, c.ecx);  // 0060972C mov [eax], ecx
                        c.eax = R32(0x8CA10Cu);  // 0060972E mov eax, [0x008CA10C]
                        return Ret(c);  // 00609733 ret
                    }
                    W32(0x8CA10Cu, c.edx);  // 00609734 mov [0x008CA10C], edx
                    c.eax = c.edx;  // 0060973A mov eax, edx
                    return Ret(c);  // 0060973C ret
                }
                if (c.eax != 0) {  // 0060973F jz 0x0060974F
                    c.edx = R32(0x8CA0C4u);  // 00609741 mov edx, [0x008CA0C4]
                    W32(c.eax, c.edx);  // 00609747 mov [eax], edx
                    c.eax = R32(0x8CA0C4u);  // 00609749 mov eax, [0x008CA0C4]
                    return Ret(c);  // 0060974E ret
                }
                W32(0x8CA0C4u, c.edx);  // 0060974F mov [0x008CA0C4], edx
                c.eax = c.edx;  // 00609755 mov eax, edx
                return Ret(c);  // 00609757 ret
            }
            if (c.ecx != 0x95E17D36u) {  // 0060975E jz 0x00609787
                if (c.ecx != 0xB27E611Fu) goto loc_0060985F;  // 00609766 jnz 0x0060985F
                if (c.eax != 0) {  // 0060976E jz 0x0060977E
                    c.ecx = R32(0x8CA0F4u);  // 00609770 mov ecx, [0x008CA0F4]
                    W32(c.eax, c.ecx);  // 00609776 mov [eax], ecx
                    c.eax = R32(0x8CA0F4u);  // 00609778 mov eax, [0x008CA0F4]
                    return Ret(c);  // 0060977D ret
                }
                W32(0x8CA0F4u, c.edx);  // 0060977E mov [0x008CA0F4], edx
                c.eax = c.edx;  // 00609784 mov eax, edx
                return Ret(c);  // 00609786 ret
            }
            if (c.eax != 0) {  // 00609789 jz 0x00609799
                c.edx = R32(0x8CA0B8u);  // 0060978B mov edx, [0x008CA0B8]
                W32(c.eax, c.edx);  // 00609791 mov [eax], edx
                c.eax = R32(0x8CA0B8u);  // 00609793 mov eax, [0x008CA0B8]
                return Ret(c);  // 00609798 ret
            }
            W32(0x8CA0B8u, c.edx);  // 00609799 mov [0x008CA0B8], edx
            c.eax = c.edx;  // 0060979F mov eax, edx
            return Ret(c);  // 006097A1 ret
        }
        if (c.eax != 0) {  // 006097A4 jz 0x006097B4
            c.ecx = R32(0x8CA0ACu);  // 006097A6 mov ecx, [0x008CA0AC]
            W32(c.eax, c.ecx);  // 006097AC mov [eax], ecx
            c.eax = R32(0x8CA0ACu);  // 006097AE mov eax, [0x008CA0AC]
            return Ret(c);  // 006097B3 ret
        }
        W32(0x8CA0ACu, c.edx);  // 006097B4 mov [0x008CA0AC], edx
        c.eax = c.edx;  // 006097BA mov eax, edx
        return Ret(c);  // 006097BC ret
    }
    if (c.ecx <= 0xB9752E02u) {  // 006097C3 jnbe 0x0060984F
        if (c.ecx != 0xB9752E02u) {  // 006097C9 jz 0x00609834
            if (c.ecx != 0xB3B0CD9Cu) {  // 006097D1 jz 0x00609819
                if (c.ecx != 0xB3B0CD9Du) {  // 006097D9 jz 0x006097FE
                    if (c.ecx != 0xB3B0CD9Eu) goto loc_0060985F;  // 006097E1 jnz 0x0060985F
                    if (c.eax != 0) {  // 006097E5 jz 0x006097F5
                        c.edx = R32(0x8CA088u);  // 006097E7 mov edx, [0x008CA088]
                        W32(c.eax, c.edx);  // 006097ED mov [eax], edx
                        c.eax = R32(0x8CA088u);  // 006097EF mov eax, [0x008CA088]
                        return Ret(c);  // 006097F4 ret
                    }
                    W32(0x8CA088u, c.edx);  // 006097F5 mov [0x008CA088], edx
                    c.eax = c.edx;  // 006097FB mov eax, edx
                    return Ret(c);  // 006097FD ret
                }
                if (c.eax != 0) {  // 00609800 jz 0x00609810
                    c.ecx = R32(0x8CA094u);  // 00609802 mov ecx, [0x008CA094]
                    W32(c.eax, c.ecx);  // 00609808 mov [eax], ecx
                    c.eax = R32(0x8CA094u);  // 0060980A mov eax, [0x008CA094]
                    return Ret(c);  // 0060980F ret
                }
                W32(0x8CA094u, c.edx);  // 00609810 mov [0x008CA094], edx
                c.eax = c.edx;  // 00609816 mov eax, edx
                return Ret(c);  // 00609818 ret
            }
            if (c.eax != 0) {  // 0060981B jz 0x0060982B
                c.edx = R32(0x8CA0A0u);  // 0060981D mov edx, [0x008CA0A0]
                W32(c.eax, c.edx);  // 00609823 mov [eax], edx
                c.eax = R32(0x8CA0A0u);  // 00609825 mov eax, [0x008CA0A0]
                return Ret(c);  // 0060982A ret
            }
            W32(0x8CA0A0u, c.edx);  // 0060982B mov [0x008CA0A0], edx
            c.eax = c.edx;  // 00609831 mov eax, edx
            return Ret(c);  // 00609833 ret
        }
        if (c.eax != 0) {  // 00609836 jz 0x00609846
            c.ecx = R32(0x8CA0DCu);  // 00609838 mov ecx, [0x008CA0DC]
            W32(c.eax, c.ecx);  // 0060983E mov [eax], ecx
            c.eax = R32(0x8CA0DCu);  // 00609840 mov eax, [0x008CA0DC]
            return Ret(c);  // 00609845 ret
        }
        W32(0x8CA0DCu, c.edx);  // 00609846 mov [0x008CA0DC], edx
        c.eax = c.edx;  // 0060984C mov eax, edx
        return Ret(c);  // 0060984E ret
    }
    if (c.ecx == 0xBD4B82E2u) goto loc_0060987D;  // 00609855 jz 0x0060987D
    if (c.ecx == 0xC183B2D0u) goto loc_00609862;  // 0060985D jz 0x00609862
loc_0060985F:
    c.eax = 0u;  // 0060985F xor eax, eax
    return Ret(c);  // 00609861 ret
loc_00609862:
    if (c.eax != 0) {  // 00609864 jz 0x00609874
        c.edx = R32(0x8CA0E8u);  // 00609866 mov edx, [0x008CA0E8]
        W32(c.eax, c.edx);  // 0060986C mov [eax], edx
        c.eax = R32(0x8CA0E8u);  // 0060986E mov eax, [0x008CA0E8]
        return Ret(c);  // 00609873 ret
    }
    W32(0x8CA0E8u, c.edx);  // 00609874 mov [0x008CA0E8], edx
    c.eax = c.edx;  // 0060987A mov eax, edx
    return Ret(c);  // 0060987C ret
loc_0060987D:
    if (c.eax != 0) {  // 0060987F jz 0x0060988F
        c.ecx = R32(0x8CA100u);  // 00609881 mov ecx, [0x008CA100]
        W32(c.eax, c.ecx);  // 00609887 mov [eax], ecx
        c.eax = R32(0x8CA100u);  // 00609889 mov eax, [0x008CA100]
        return Ret(c);  // 0060988E ret
    }
    W32(0x8CA100u, c.edx);  // 0060988F mov [0x008CA100], edx
    c.eax = c.edx;  // 00609895 mov eax, edx
    return Ret(c);  // 00609897 ret
}

// LevelScript_pianlupo_AnimHandle_GetSet (00609CD0): calls BroScr_AnimHandle_GetSet, a tail jump to LevelScript_piano_lupo_AnimHandles_piano_lupo_howitzer, a tail jump to LevelScript_piano_lupo_AnimHandles_piano_lupo_willyjeep, a tail jump to LevelScript_piano_lupo_AnimHandles_howitzer_m2a1, a tail jump to LevelScript_piano_lupo_AnimHandles_piano_lupo_ev6_idlers, a tail jump to LevelScript_piano_lupo_AnimHandles_piano_lupo_gets_crushed, a tail jump to LevelScript_piano_lupo_AnimHandles_generic_human, a tail jump to LevelScript_piano_lupo_AnimHandles_piano_lupo_kubelfly, a tail jump to BroLvl_pianlupo_StaticByKey, a tail jump to LevelScript_piano_lupo_AnimHandles_piano_lupo_shooting_drones, a tail jump to LevelScript_piano_lupo_AnimHandles_piano_lupo_drones, a tail jump to LevelScript_piano_lupo_AnimHandles_piano_lupo_sbms, a tail jump to LevelScript_piano_lupo_AnimHandles_piano_lupo_quad50
void LevelScript_pianlupo_AnimHandle_GetSet(X86Context& c) {
    Push(c, c.ebx);  // 00609CD0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00609CD1 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 00609CD5 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00609CD6 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00609CDA push esi
    c.esi = R32(c.esp + 0x18u);  // 00609CDB mov esi, [esp+0x18]
    Push(c, c.edi);  // 00609CDF push edi
    c.edi = R32(c.esp + 0x20u);  // 00609CE0 mov edi, [esp+0x20]
    Push(c, c.edi);  // 00609CE4 push edi
    Push(c, c.esi);  // 00609CE5 push esi
    Push(c, c.ebx);  // 00609CE6 push ebx
    Push(c, c.ebp);  // 00609CE7 push ebp
    CallAt(c, 0x00124AB0, 0x00609CED);  // 00609CE8 call 0x00124AB0
    c.esp = c.esp + 0x10u;  // 00609CED add esp, 0x10
    if (c.eax != 0) {  // 00609CF2 jz 0x00609CFE
        c.edi = Pop(c);  // 00609CF4 pop edi
        c.esi = Pop(c);  // 00609CF5 pop esi
        c.ebp = Pop(c);  // 00609CF6 pop ebp
        c.eax = 0x1u;  // 00609CF7 mov eax, 0x01
        c.ebx = Pop(c);  // 00609CFC pop ebx
        return Ret(c);  // 00609CFD ret
    }
    if (c.ebp > 0x7340F460u) goto loc_00609DCD;  // 00609D04 jnbe 0x00609DCD
    if (c.ebp != 0x7340F460u) {  // 00609D0A jz 0x00609D9C
        if (c.ebp <= 0x2B2AA94Cu) {  // 00609D16 jnbe 0x00609D6E
            if (c.ebp != 0x2B2AA94Cu) {  // 00609D18 jz 0x00609D5F
                if (c.ebp != 0x179713DEu) {  // 00609D20 jz 0x00609D50
                    if (c.ebp != 0x1E5E63A5u) {  // 00609D28 jz 0x00609D41
                        if (c.ebp != 0x1EA433F0u) goto loc_00609DA4;  // 00609D30 jnz 0x00609DA4
                        c.edx = c.edi;  // 00609D32 mov edx, edi
                        c.edi = Pop(c);  // 00609D34 pop edi
                        c.eax = c.esi;  // 00609D35 mov eax, esi
                        c.esi = Pop(c);  // 00609D37 pop esi
                        c.ebp = Pop(c);  // 00609D38 pop ebp
                        c.ecx = c.ebx;  // 00609D39 mov ecx, ebx
                        c.ebx = Pop(c);  // 00609D3B pop ebx
                        return Jump(c, 0x00608E70);  // 00609D3C jmp 0x00608E70
                    }
                    c.edx = c.edi;  // 00609D41 mov edx, edi
                    c.edi = Pop(c);  // 00609D43 pop edi
                    c.eax = c.esi;  // 00609D44 mov eax, esi
                    c.esi = Pop(c);  // 00609D46 pop esi
                    c.ebp = Pop(c);  // 00609D47 pop ebp
                    c.ecx = c.ebx;  // 00609D48 mov ecx, ebx
                    c.ebx = Pop(c);  // 00609D4A pop ebx
                    return Jump(c, 0x00608DB0);  // 00609D4B jmp 0x00608DB0
                }
                c.edx = c.edi;  // 00609D50 mov edx, edi
                c.edi = Pop(c);  // 00609D52 pop edi
                c.eax = c.esi;  // 00609D53 mov eax, esi
                c.esi = Pop(c);  // 00609D55 pop esi
                c.ebp = Pop(c);  // 00609D56 pop ebp
                c.ecx = c.ebx;  // 00609D57 mov ecx, ebx
                c.ebx = Pop(c);  // 00609D59 pop ebx
                return Jump(c, 0x00609A50);  // 00609D5A jmp 0x00609A50
            }
            c.edx = c.edi;  // 00609D5F mov edx, edi
            c.edi = Pop(c);  // 00609D61 pop edi
            c.ecx = c.esi;  // 00609D62 mov ecx, esi
            c.esi = Pop(c);  // 00609D64 pop esi
            c.ebp = Pop(c);  // 00609D65 pop ebp
            c.eax = c.ebx;  // 00609D66 mov eax, ebx
            c.ebx = Pop(c);  // 00609D68 pop ebx
            return Jump(c, 0x006098D0);  // 00609D69 jmp 0x006098D0
        }
        if (c.ebp != 0x3B8FE918u) {  // 00609D74 jz 0x00609D8D
            if (c.ebp != 0x56E1BDD9u) goto loc_00609DA4;  // 00609D7C jnz 0x00609DA4
            c.edx = c.edi;  // 00609D7E mov edx, edi
            c.edi = Pop(c);  // 00609D80 pop edi
            c.eax = c.esi;  // 00609D81 mov eax, esi
            c.esi = Pop(c);  // 00609D83 pop esi
            c.ebp = Pop(c);  // 00609D84 pop ebp
            c.ecx = c.ebx;  // 00609D85 mov ecx, ebx
            c.ebx = Pop(c);  // 00609D87 pop ebx
            return Jump(c, 0x00608D60);  // 00609D88 jmp 0x00608D60
        }
        c.edx = c.edi;  // 00609D8D mov edx, edi
        c.edi = Pop(c);  // 00609D8F pop edi
        c.eax = c.esi;  // 00609D90 mov eax, esi
        c.esi = Pop(c);  // 00609D92 pop esi
        c.ebp = Pop(c);  // 00609D93 pop ebp
        c.ecx = c.ebx;  // 00609D94 mov ecx, ebx
        c.ebx = Pop(c);  // 00609D96 pop ebx
        return Jump(c, 0x00608FB0);  // 00609D97 jmp 0x00608FB0
    }
    if (c.ebx == 0x671D0A9Bu) goto loc_00609DAB;  // 00609DA2 jz 0x00609DAB
loc_00609DA4:
    c.edi = Pop(c);  // 00609DA4 pop edi
    c.esi = Pop(c);  // 00609DA5 pop esi
    c.ebp = Pop(c);  // 00609DA6 pop ebp
    c.eax = 0u;  // 00609DA7 xor eax, eax
    c.ebx = Pop(c);  // 00609DA9 pop ebx
    return Ret(c);  // 00609DAA ret
loc_00609DAB:
    if (c.esi != 0) {  // 00609DAD jz 0x00609DC0
        c.eax = R32(0x8CA118u);  // 00609DAF mov eax, [0x008CA118]
        c.edi = Pop(c);  // 00609DB4 pop edi
        W32(c.esi, c.eax);  // 00609DB5 mov [esi], eax
        c.eax = R32(0x8CA118u);  // 00609DB7 mov eax, [0x008CA118]
        c.esi = Pop(c);  // 00609DBC pop esi
        c.ebp = Pop(c);  // 00609DBD pop ebp
        c.ebx = Pop(c);  // 00609DBE pop ebx
        return Ret(c);  // 00609DBF ret
    }
    W32(0x8CA118u, c.edi);  // 00609DC0 mov [0x008CA118], edi
    c.eax = c.edi;  // 00609DC6 mov eax, edi
    c.edi = Pop(c);  // 00609DC8 pop edi
    c.esi = Pop(c);  // 00609DC9 pop esi
    c.ebp = Pop(c);  // 00609DCA pop ebp
    c.ebx = Pop(c);  // 00609DCB pop ebx
    return Ret(c);  // 00609DCC ret
loc_00609DCD:
    if (c.ebp <= 0xD15BB726u) {  // 00609DD3 jnbe 0x00609E2B
        if (c.ebp != 0xD15BB726u) {  // 00609DD5 jz 0x00609E1C
            if (c.ebp != 0x7935C623u) {  // 00609DDD jz 0x00609E0D
                if (c.ebp != 0xAFE738CDu) {  // 00609DE5 jz 0x00609DFE
                    if (c.ebp != 0xB46842C5u) goto loc_00609DA4;  // 00609DED jnz 0x00609DA4
                    c.edx = c.edi;  // 00609DEF mov edx, edi
                    c.edi = Pop(c);  // 00609DF1 pop edi
                    c.eax = c.esi;  // 00609DF2 mov eax, esi
                    c.esi = Pop(c);  // 00609DF4 pop esi
                    c.ebp = Pop(c);  // 00609DF5 pop ebp
                    c.ecx = c.ebx;  // 00609DF6 mov ecx, ebx
                    c.ebx = Pop(c);  // 00609DF8 pop ebx
                    return Jump(c, 0x00608EE0);  // 00609DF9 jmp 0x00608EE0
                }
                c.edx = c.edi;  // 00609DFE mov edx, edi
                c.edi = Pop(c);  // 00609E00 pop edi
                c.eax = c.esi;  // 00609E01 mov eax, esi
                c.esi = Pop(c);  // 00609E03 pop esi
                c.ebp = Pop(c);  // 00609E04 pop ebp
                c.ecx = c.ebx;  // 00609E05 mov ecx, ebx
                c.ebx = Pop(c);  // 00609E07 pop ebx
                return Jump(c, 0x00608F10);  // 00609E08 jmp 0x00608F10
            }
            c.edx = c.edi;  // 00609E0D mov edx, edi
            c.edi = Pop(c);  // 00609E0F pop edi
            c.eax = c.esi;  // 00609E10 mov eax, esi
            c.esi = Pop(c);  // 00609E12 pop esi
            c.ebp = Pop(c);  // 00609E13 pop ebp
            c.ecx = c.ebx;  // 00609E14 mov ecx, ebx
            c.ebx = Pop(c);  // 00609E16 pop ebx
            return Jump(c, 0x006096B0);  // 00609E17 jmp 0x006096B0
        }
        c.edx = c.edi;  // 00609E1C mov edx, edi
        c.edi = Pop(c);  // 00609E1E pop edi
        c.eax = c.esi;  // 00609E1F mov eax, esi
        c.esi = Pop(c);  // 00609E21 pop esi
        c.ebp = Pop(c);  // 00609E22 pop ebp
        c.ecx = c.ebx;  // 00609E23 mov ecx, ebx
        c.ebx = Pop(c);  // 00609E25 pop ebx
        return Jump(c, 0x00609AD0);  // 00609E26 jmp 0x00609AD0
    }
    if (c.ebp != 0xFB2C9565u) {  // 00609E31 jz 0x00609E4E
        if (c.ebp != 0xFD7F96B3u) goto loc_00609DA4;  // 00609E39 jnz 0x00609DA4
        c.edx = c.edi;  // 00609E3F mov edx, edi
        c.edi = Pop(c);  // 00609E41 pop edi
        c.eax = c.esi;  // 00609E42 mov eax, esi
        c.esi = Pop(c);  // 00609E44 pop esi
        c.ebp = Pop(c);  // 00609E45 pop ebp
        c.ecx = c.ebx;  // 00609E46 mov ecx, ebx
        c.ebx = Pop(c);  // 00609E48 pop ebx
        return Jump(c, 0x00609A20);  // 00609E49 jmp 0x00609A20
    }
    c.edx = c.edi;  // 00609E4E mov edx, edi
    c.edi = Pop(c);  // 00609E50 pop edi
    c.eax = c.esi;  // 00609E51 mov eax, esi
    c.esi = Pop(c);  // 00609E53 pop esi
    c.ebp = Pop(c);  // 00609E54 pop ebp
    c.ecx = c.ebx;  // 00609E55 mov ecx, ebx
    c.ebx = Pop(c);  // 00609E57 pop ebx
    return Jump(c, 0x00609A80);  // 00609E58 jmp 0x00609A80
}

// LevelScript_pianlupo_AnimHandle_Lookup (00609E80): calls BroScr_AnimHandle_Lookup, LevelScript_piano_lupo_AnimHandles_piano_lupo_howitzer, LevelScript_piano_lupo_AnimHandles_piano_lupo_willyjeep, LevelScript_piano_lupo_AnimHandles_howitzer_m2a1, LevelScript_piano_lupo_AnimHandles_piano_lupo_ev6_idlers, LevelScript_piano_lupo_AnimHandles_piano_lupo_gets_crushed, LevelScript_piano_lupo_AnimHandles_generic_human, LevelScript_piano_lupo_AnimHandles_piano_lupo_kubelfly, BroLvl_pianlupo_StaticByKey, LevelScript_piano_lupo_AnimHandles_piano_lupo_shooting_drones, LevelScript_piano_lupo_AnimHandles_piano_lupo_drones, LevelScript_piano_lupo_AnimHandles_piano_lupo_sbms, LevelScript_piano_lupo_AnimHandles_piano_lupo_quad50
void LevelScript_pianlupo_AnimHandle_Lookup(X86Context& c) {
    Push(c, c.ecx);  // 00609E80 push ecx
    Push(c, c.esi);  // 00609E81 push esi
    c.esi = R32(c.esp + 0xCu);  // 00609E82 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00609E86 push edi
    c.edi = R32(c.esp + 0x14u);  // 00609E87 mov edi, [esp+0x14]
    Push(c, c.edi);  // 00609E8B push edi
    Push(c, c.esi);  // 00609E8C push esi
    CallAt(c, 0x00124BE0, 0x00609E92);  // 00609E8D call 0x00124BE0
    c.esp = c.esp + 0x8u;  // 00609E92 add esp, 0x08
    if (c.eax != 0) goto loc_0060A001;  // 00609E97 jnz 0x0060A001
    if (c.esi <= 0x7340F460u) {  // 00609EA3 jnbe 0x00609F67
        if (c.esi != 0x7340F460u) {  // 00609EA9 jz 0x00609F4F
            if (c.esi <= 0x2B2AA94Cu) {  // 00609EB5 jnbe 0x00609F19
                if (c.esi != 0x2B2AA94Cu) {  // 00609EB7 jz 0x00609F08
                    if (c.esi != 0x179713DEu) {  // 00609EBF jz 0x00609EF7
                        if (c.esi != 0x1E5E63A5u) {  // 00609EC7 jz 0x00609EE6
                            if (c.esi != 0x1EA433F0u) goto loc_00609FDD;  // 00609ECF jnz 0x00609FDD
                            c.edx = 0u;  // 00609ED5 xor edx, edx
                            c.eax = c.esp + 0x8u;  // 00609ED7 lea eax, [esp+0x08]
                            c.ecx = c.edi;  // 00609EDB mov ecx, edi
                            CallAt(c, 0x00608E70, 0x00609EE2);  // 00609EDD call 0x00608E70
                            c.edi = Pop(c);  // 00609EE2 pop edi
                            c.esi = Pop(c);  // 00609EE3 pop esi
                            c.ecx = Pop(c);  // 00609EE4 pop ecx
                            return Ret(c);  // 00609EE5 ret
                        }
                        c.edx = 0u;  // 00609EE6 xor edx, edx
                        c.eax = c.esp + 0x8u;  // 00609EE8 lea eax, [esp+0x08]
                        c.ecx = c.edi;  // 00609EEC mov ecx, edi
                        CallAt(c, 0x00608DB0, 0x00609EF3);  // 00609EEE call 0x00608DB0
                        c.edi = Pop(c);  // 00609EF3 pop edi
                        c.esi = Pop(c);  // 00609EF4 pop esi
                        c.ecx = Pop(c);  // 00609EF5 pop ecx
                        return Ret(c);  // 00609EF6 ret
                    }
                    c.edx = 0u;  // 00609EF7 xor edx, edx
                    c.eax = c.esp + 0x8u;  // 00609EF9 lea eax, [esp+0x08]
                    c.ecx = c.edi;  // 00609EFD mov ecx, edi
                    CallAt(c, 0x00609A50, 0x00609F04);  // 00609EFF call 0x00609A50
                    c.edi = Pop(c);  // 00609F04 pop edi
                    c.esi = Pop(c);  // 00609F05 pop esi
                    c.ecx = Pop(c);  // 00609F06 pop ecx
                    return Ret(c);  // 00609F07 ret
                }
                c.edx = 0u;  // 00609F08 xor edx, edx
                c.ecx = c.esp + 0x8u;  // 00609F0A lea ecx, [esp+0x08]
                c.eax = c.edi;  // 00609F0E mov eax, edi
                CallAt(c, 0x006098D0, 0x00609F15);  // 00609F10 call 0x006098D0
                c.edi = Pop(c);  // 00609F15 pop edi
                c.esi = Pop(c);  // 00609F16 pop esi
                c.ecx = Pop(c);  // 00609F17 pop ecx
                return Ret(c);  // 00609F18 ret
            }
            if (c.esi != 0x3B8FE918u) {  // 00609F1F jz 0x00609F3E
                if (c.esi != 0x56E1BDD9u) goto loc_00609FDD;  // 00609F27 jnz 0x00609FDD
                c.edx = 0u;  // 00609F2D xor edx, edx
                c.eax = c.esp + 0x8u;  // 00609F2F lea eax, [esp+0x08]
                c.ecx = c.edi;  // 00609F33 mov ecx, edi
                CallAt(c, 0x00608D60, 0x00609F3A);  // 00609F35 call 0x00608D60
                c.edi = Pop(c);  // 00609F3A pop edi
                c.esi = Pop(c);  // 00609F3B pop esi
                c.ecx = Pop(c);  // 00609F3C pop ecx
                return Ret(c);  // 00609F3D ret
            }
            c.edx = 0u;  // 00609F3E xor edx, edx
            c.eax = c.esp + 0x8u;  // 00609F40 lea eax, [esp+0x08]
            c.ecx = c.edi;  // 00609F44 mov ecx, edi
            CallAt(c, 0x00608FB0, 0x00609F4B);  // 00609F46 call 0x00608FB0
            c.edi = Pop(c);  // 00609F4B pop edi
            c.esi = Pop(c);  // 00609F4C pop esi
            c.ecx = Pop(c);  // 00609F4D pop ecx
            return Ret(c);  // 00609F4E ret
        }
        c.ecx = R32(0x8CA118u);  // 00609F4F mov ecx, [0x008CA118]
        c.eax = 0u;  // 00609F55 xor eax, eax
        SetLow8(c.eax, (c.edi != 0x671D0A9Bu) ? 1u : 0u);  // 00609F5D setnz al
        c.edi = Pop(c);  // 00609F60 pop edi
        c.esi = Pop(c);  // 00609F61 pop esi
        c.eax = c.eax - 1u;  // 00609F62 dec eax
        c.eax = c.eax & c.ecx;  // 00609F63 and eax, ecx
        c.ecx = Pop(c);  // 00609F65 pop ecx
        return Ret(c);  // 00609F66 ret
    }
    if (c.esi <= 0xD15BB726u) {  // 00609F6D jnbe 0x00609FCD
        if (c.esi != 0xD15BB726u) {  // 00609F6F jz 0x00609FBC
            if (c.esi != 0x7935C623u) {  // 00609F77 jz 0x00609FAB
                if (c.esi != 0xAFE738CDu) {  // 00609F7F jz 0x00609F9A
                    if (c.esi != 0xB46842C5u) goto loc_00609FDD;  // 00609F87 jnz 0x00609FDD
                    c.edx = 0u;  // 00609F89 xor edx, edx
                    c.eax = c.esp + 0x8u;  // 00609F8B lea eax, [esp+0x08]
                    c.ecx = c.edi;  // 00609F8F mov ecx, edi
                    CallAt(c, 0x00608EE0, 0x00609F96);  // 00609F91 call 0x00608EE0
                    c.edi = Pop(c);  // 00609F96 pop edi
                    c.esi = Pop(c);  // 00609F97 pop esi
                    c.ecx = Pop(c);  // 00609F98 pop ecx
                    return Ret(c);  // 00609F99 ret
                }
                c.edx = 0u;  // 00609F9A xor edx, edx
                c.eax = c.esp + 0x8u;  // 00609F9C lea eax, [esp+0x08]
                c.ecx = c.edi;  // 00609FA0 mov ecx, edi
                CallAt(c, 0x00608F10, 0x00609FA7);  // 00609FA2 call 0x00608F10
                c.edi = Pop(c);  // 00609FA7 pop edi
                c.esi = Pop(c);  // 00609FA8 pop esi
                c.ecx = Pop(c);  // 00609FA9 pop ecx
                return Ret(c);  // 00609FAA ret
            }
            c.edx = 0u;  // 00609FAB xor edx, edx
            c.eax = c.esp + 0x8u;  // 00609FAD lea eax, [esp+0x08]
            c.ecx = c.edi;  // 00609FB1 mov ecx, edi
            CallAt(c, 0x006096B0, 0x00609FB8);  // 00609FB3 call 0x006096B0
            c.edi = Pop(c);  // 00609FB8 pop edi
            c.esi = Pop(c);  // 00609FB9 pop esi
            c.ecx = Pop(c);  // 00609FBA pop ecx
            return Ret(c);  // 00609FBB ret
        }
        c.edx = 0u;  // 00609FBC xor edx, edx
        c.eax = c.esp + 0x8u;  // 00609FBE lea eax, [esp+0x08]
        c.ecx = c.edi;  // 00609FC2 mov ecx, edi
        CallAt(c, 0x00609AD0, 0x00609FC9);  // 00609FC4 call 0x00609AD0
        c.edi = Pop(c);  // 00609FC9 pop edi
        c.esi = Pop(c);  // 00609FCA pop esi
        c.ecx = Pop(c);  // 00609FCB pop ecx
        return Ret(c);  // 00609FCC ret
    }
    if (c.esi == 0xFB2C9565u) goto loc_00609FF4;  // 00609FD3 jz 0x00609FF4
    if (c.esi == 0xFD7F96B3u) goto loc_00609FE3;  // 00609FDB jz 0x00609FE3
loc_00609FDD:
    c.edi = Pop(c);  // 00609FDD pop edi
    c.eax = 0u;  // 00609FDE xor eax, eax
    c.esi = Pop(c);  // 00609FE0 pop esi
    c.ecx = Pop(c);  // 00609FE1 pop ecx
    return Ret(c);  // 00609FE2 ret
loc_00609FE3:
    c.edx = 0u;  // 00609FE3 xor edx, edx
    c.eax = c.esp + 0x8u;  // 00609FE5 lea eax, [esp+0x08]
    c.ecx = c.edi;  // 00609FE9 mov ecx, edi
    CallAt(c, 0x00609A20, 0x00609FF0);  // 00609FEB call 0x00609A20
    c.edi = Pop(c);  // 00609FF0 pop edi
    c.esi = Pop(c);  // 00609FF1 pop esi
    c.ecx = Pop(c);  // 00609FF2 pop ecx
    return Ret(c);  // 00609FF3 ret
loc_00609FF4:
    c.edx = 0u;  // 00609FF4 xor edx, edx
    c.eax = c.esp + 0x8u;  // 00609FF6 lea eax, [esp+0x08]
    c.ecx = c.edi;  // 00609FFA mov ecx, edi
    CallAt(c, 0x00609A80, 0x0060A001);  // 00609FFC call 0x00609A80
loc_0060A001:
    c.edi = Pop(c);  // 0060A001 pop edi
    c.esi = Pop(c);  // 0060A002 pop esi
    c.ecx = Pop(c);  // 0060A003 pop ecx
    return Ret(c);  // 0060A004 ret
}

// BroLvl_pianlupo_IsLevelAnimTreeName (0060A010): calls the script interface's _strncpy ("Howitzer_m2a1", "flak88", "flakvierling", "flakvierling_base" ...)
void BroLvl_pianlupo_IsLevelAnimTreeName(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x58u;  // 0060A010 sub esp, 0x58
    c.eax = R32(c.esp + 0x5Cu);  // 0060A013 mov eax, [esp+0x5C]
    ua = c.eax; ub = 0x16u;
    W32(c.esp, 0x7FFAF8u);  // 0060A01A mov dword ptr [esp], 0x7FFAF8
    W32(c.esp + 0x4u, 0x7F49D4u);  // 0060A021 mov dword ptr [esp+0x04], 0x7F49D4
    W32(c.esp + 0x8u, 0x7F49C4u);  // 0060A029 mov dword ptr [esp+0x08], 0x7F49C4
    W32(c.esp + 0xCu, 0x7F49B0u);  // 0060A031 mov dword ptr [esp+0x0C], 0x7F49B0
    W32(c.esp + 0x10u, 0x83A894u);  // 0060A039 mov dword ptr [esp+0x10], 0x83A894
    W32(c.esp + 0x14u, 0x7F49A8u);  // 0060A041 mov dword ptr [esp+0x14], 0x7F49A8
    W32(c.esp + 0x18u, 0x7F499Cu);  // 0060A049 mov dword ptr [esp+0x18], 0x7F499C
    W32(c.esp + 0x1Cu, 0x80E500u);  // 0060A051 mov dword ptr [esp+0x1C], 0x80E500
    W32(c.esp + 0x20u, 0x80E4E8u);  // 0060A059 mov dword ptr [esp+0x20], 0x80E4E8
    W32(c.esp + 0x24u, 0x80E4D0u);  // 0060A061 mov dword ptr [esp+0x24], 0x80E4D0
    W32(c.esp + 0x28u, 0x80E4BCu);  // 0060A069 mov dword ptr [esp+0x28], 0x80E4BC
    W32(c.esp + 0x2Cu, 0x80E4A8u);  // 0060A071 mov dword ptr [esp+0x2C], 0x80E4A8
    W32(c.esp + 0x30u, 0x80E494u);  // 0060A079 mov dword ptr [esp+0x30], 0x80E494
    W32(c.esp + 0x34u, 0x80E480u);  // 0060A081 mov dword ptr [esp+0x34], 0x80E480
    W32(c.esp + 0x38u, 0x80E470u);  // 0060A089 mov dword ptr [esp+0x38], 0x80E470
    W32(c.esp + 0x3Cu, 0x80E454u);  // 0060A091 mov dword ptr [esp+0x3C], 0x80E454
    W32(c.esp + 0x40u, 0x80E43Cu);  // 0060A099 mov dword ptr [esp+0x40], 0x80E43C
    W32(c.esp + 0x44u, 0x80E424u);  // 0060A0A1 mov dword ptr [esp+0x44], 0x80E424
    W32(c.esp + 0x48u, 0x7F4970u);  // 0060A0A9 mov dword ptr [esp+0x48], 0x7F4970
    W32(c.esp + 0x4Cu, 0x7F4960u);  // 0060A0B1 mov dword ptr [esp+0x4C], 0x7F4960
    W32(c.esp + 0x50u, 0x7F4954u);  // 0060A0B9 mov dword ptr [esp+0x50], 0x7F4954
    W32(c.esp + 0x54u, 0x7F4948u);  // 0060A0C1 mov dword ptr [esp+0x54], 0x7F4948
    if (int32_t(ua) < int32_t(ub)) {  // 0060A0C9 jnl 0x0060A0EB
        c.ecx = R32(c.esp + 0x64u);  // 0060A0CB mov ecx, [esp+0x64]
        c.edx = R32(c.esp + c.eax * 4);  // 0060A0CF mov edx, [esp+eax*4]
        c.eax = R32(c.esp + 0x60u);  // 0060A0D2 mov eax, [esp+0x60]
        Push(c, c.ecx);  // 0060A0D6 push ecx
        Push(c, c.edx);  // 0060A0D7 push edx
        Push(c, c.eax);  // 0060A0D8 push eax
        CallAt(c, R32(0x922160u), 0x0060A0DF);  // 0060A0D9 call [0x00922160]
        c.esp = c.esp + 0xCu;  // 0060A0DF add esp, 0x0C
        SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0060A0E4 setnz al
        c.esp = c.esp + 0x58u;  // 0060A0E7 add esp, 0x58
        return Ret(c);  // 0060A0EA ret
    }
    SetLow8(c.eax, 0u);  // 0060A0EB xor al, al
    c.esp = c.esp + 0x58u;  // 0060A0ED add esp, 0x58
    return Ret(c);  // 0060A0F0 ret
}

// BroLvl_pianlupo_PlayerSetGoalEntities (0060B710): calls the script interface's GScr_SetGoalEntity (3 times)
void BroLvl_pianlupo_PlayerSetGoalEntities(X86Context& c) {
    c.eax = R32(0x921F04u);  // 0060B710 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0060B715 mov ecx, [eax+0x7F8]
    c.edx = R32(c.eax + 0x8B8u);  // 0060B71B mov edx, [eax+0x8B8]
    Push(c, c.ecx);  // 0060B721 push ecx
    Push(c, c.edx);  // 0060B722 push edx
    CallAt(c, R32(0x92268Cu), 0x0060B729);  // 0060B723 call [0x0092268C]
    c.eax = R32(0x921F04u);  // 0060B729 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0060B72E mov ecx, [eax+0x7F8]
    c.edx = R32(c.eax + 0x854u);  // 0060B734 mov edx, [eax+0x854]
    Push(c, c.ecx);  // 0060B73A push ecx
    Push(c, c.edx);  // 0060B73B push edx
    CallAt(c, R32(0x92268Cu), 0x0060B742);  // 0060B73C call [0x0092268C]
    c.eax = R32(0x921F04u);  // 0060B742 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0060B747 mov ecx, [eax+0x7F8]
    c.edx = R32(c.eax + 0x880u);  // 0060B74D mov edx, [eax+0x880]
    Push(c, c.ecx);  // 0060B753 push ecx
    Push(c, c.edx);  // 0060B754 push edx
    CallAt(c, R32(0x92268Cu), 0x0060B75B);  // 0060B755 call [0x0092268C]
    c.esp = c.esp + 0x18u;  // 0060B75B add esp, 0x18
    return Ret(c);  // 0060B75E ret
}

// BroLvl_pianlupo_ActorDeathSetup (0060B760): calls Scr_EndOnString ("death"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_7e4, the script interface's ScrActor_SetInt_1308
void BroLvl_pianlupo_ActorDeathSetup(X86Context& c) {
    Push(c, c.esi);  // 0060B760 push esi
    c.esi = R32(c.esp + 0x8u);  // 0060B761 mov esi, [esp+0x08]
    Push(c, 0x831F60u);  // 0060B765 push 0x831F60
    Push(c, c.ecx);  // 0060B76A push ecx
    c.eax = c.esp;  // 0060B76B mov eax, esp
    W32(c.eax, c.esi);  // 0060B76D mov [eax], esi
    CallAt(c, 0x0011D930, 0x0060B774);  // 0060B76F call 0x0011D930
    Push(c, 0x41000000u);  // 0060B774 push 0x41000000
    Push(c, c.esi);  // 0060B779 push esi
    CallAt(c, R32(0x922DF4u), 0x0060B780);  // 0060B77A call [0x00922DF4]
    Push(c, 0x47C35000u);  // 0060B780 push 0x47C35000
    Push(c, c.esi);  // 0060B785 push esi
    CallAt(c, R32(0x922D0Cu), 0x0060B78C);  // 0060B786 call [0x00922D0C]
    Push(c, 0x0u);  // 0060B78C push 0x00
    Push(c, c.esi);  // 0060B78E push esi
    CallAt(c, R32(0x922D24u), 0x0060B795);  // 0060B78F call [0x00922D24]
    c.esp = c.esp + 0x20u;  // 0060B795 add esp, 0x20
    c.esi = Pop(c);  // 0060B798 pop esi
    return Ret(c);  // 0060B799 ret
}

// BroLvl_pianlupo_Ev3GateFailsafeCheck (0060C5B0): calls the script interface's GScr_GetEntArray ("ev3_get_through_gate_failsafe"), the script interface's GScr_IsTouching, the script interface's ScrEnt_GetAngles, the script interface's GScr_ActorTryTeleport, the script interface's GScr_IsTouching, the script interface's ScrEnt_GetAngles, the script interface's GScr_ActorTryTeleport, the script interface's GScr_IsTouching, the script interface's ScrEnt_GetAngles, the script interface's GScr_ActorTryTeleport, the script interface's GScr_IsTouching, the script interface's ScrEnt_GetAngles, the script interface's GScr_ActorTryTeleport; in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev3GateFailsafeCheck(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0060C5B0 push 0xFFFFFFFF
    Push(c, 0x3539D6u);  // 0060C5B2 push 0x3539D6
    c.eax = R32(c.fs_base);  // 0060C5B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060C5BD push eax
    W32(c.fs_base, c.esp);  // 0060C5BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 0060C5C5 sub esp, 0x4C
    Push(c, c.esi);  // 0060C5C8 push esi
    Push(c, 0x80E7ECu);  // 0060C5C9 push 0x80E7EC
    c.ecx = c.esp + 0x8u;  // 0060C5CE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0060C5D7);  // 0060C5D2 call 0x0011EB50
    Push(c, 0x0u);  // 0060C5D7 push 0x00
    Push(c, 0x0u);  // 0060C5D9 push 0x00
    Push(c, 0x0u);  // 0060C5DB push 0x00
    c.eax = c.esp + 0x10u;  // 0060C5DD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0060C5E1 push 0xD786B4C
    Push(c, c.eax);  // 0060C5E6 push eax
    W32(c.esp + 0x6Cu, 0x0u);  // 0060C5E7 mov dword ptr [esp+0x6C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0060C5F5);  // 0060C5EF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060C5F5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0060C5F8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0060C5FC mov esi, eax
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0060C5FE mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060C60B);  // 0060C606 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 0060C60B mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x854u);  // 0060C611 mov eax, [ecx+0x854]
    Push(c, c.eax);  // 0060C617 push eax
    Push(c, c.esi);  // 0060C618 push esi
    CallAt(c, R32(0x922530u), 0x0060C61F);  // 0060C619 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 0060C61F add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0060C624 jz 0x0060C69E
        c.edx = R32(0x921F04u);  // 0060C626 mov edx, [0x00921F04]
        c.eax = R32(c.edx + 0x854u);  // 0060C62C mov eax, [edx+0x854]
        Push(c, c.eax);  // 0060C632 push eax
        c.ecx = c.esp + 0x3Cu;  // 0060C633 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 0060C637 push ecx
        CallAt(c, R32(0x922BA0u), 0x0060C63E);  // 0060C638 call [0x00922BA0]
        c.edx = R32(c.eax);  // 0060C63E mov edx, [eax]
        LoadSS(c, 0, R32(0x80E7E8u));  // 0060C640 movss xmm0, dword ptr [0x0080E7E8]
        W32(c.esp + 0x10u, c.edx);  // 0060C648 mov [esp+0x10], edx
        c.ecx = R32(c.eax + 0x4u);  // 0060C64C mov ecx, [eax+0x04]
        W32(c.esp + 0x14u, c.ecx);  // 0060C64F mov [esp+0x14], ecx
        c.edx = R32(c.eax + 0x8u);  // 0060C653 mov edx, [eax+0x08]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0060C656 movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(0x80E7E4u));  // 0060C65C movss xmm0, dword ptr [0x0080E7E4]
        Push(c, 0x1u);  // 0060C664 push 0x01
        W32(c.esp + 0x1Cu, c.edx);  // 0060C666 mov [esp+0x1C], edx
        c.edx = R32(0x921F04u);  // 0060C66A mov edx, [0x00921F04]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0060C670 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x80E7E0u));  // 0060C676 movss xmm0, dword ptr [0x0080E7E0]
        c.eax = c.esp + 0x14u;  // 0060C67E lea eax, [esp+0x14]
        Push(c, c.eax);  // 0060C682 push eax
        c.ecx = c.esp + 0x24u;  // 0060C683 lea ecx, [esp+0x24]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0060C687 movss [esp+0x2C], xmm0
        c.eax = R32(c.edx + 0x854u);  // 0060C68D mov eax, [edx+0x854]
        Push(c, c.ecx);  // 0060C693 push ecx
        Push(c, c.eax);  // 0060C694 push eax
        CallAt(c, R32(0x9226F8u), 0x0060C69B);  // 0060C695 call [0x009226F8]
        c.esp = c.esp + 0x18u;  // 0060C69B add esp, 0x18
    }
    c.ecx = R32(0x921F04u);  // 0060C69E mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x880u);  // 0060C6A4 mov eax, [ecx+0x880]
    Push(c, c.eax);  // 0060C6AA push eax
    Push(c, c.esi);  // 0060C6AB push esi
    CallAt(c, R32(0x922530u), 0x0060C6B2);  // 0060C6AC call [0x00922530]
    c.esp = c.esp + 0x8u;  // 0060C6B2 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0060C6B7 jz 0x0060C731
        c.edx = R32(0x921F04u);  // 0060C6B9 mov edx, [0x00921F04]
        c.eax = R32(c.edx + 0x880u);  // 0060C6BF mov eax, [edx+0x880]
        Push(c, c.eax);  // 0060C6C5 push eax
        c.ecx = c.esp + 0x3Cu;  // 0060C6C6 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 0060C6CA push ecx
        CallAt(c, R32(0x922BA0u), 0x0060C6D1);  // 0060C6CB call [0x00922BA0]
        c.edx = R32(c.eax);  // 0060C6D1 mov edx, [eax]
        LoadSS(c, 0, R32(0x80E7E8u));  // 0060C6D3 movss xmm0, dword ptr [0x0080E7E8]
        W32(c.esp + 0x1Cu, c.edx);  // 0060C6DB mov [esp+0x1C], edx
        c.ecx = R32(c.eax + 0x4u);  // 0060C6DF mov ecx, [eax+0x04]
        W32(c.esp + 0x20u, c.ecx);  // 0060C6E2 mov [esp+0x20], ecx
        c.edx = R32(c.eax + 0x8u);  // 0060C6E6 mov edx, [eax+0x08]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0060C6E9 movss [esp+0x10], xmm0
        LoadSS(c, 0, R32(0x80E7E4u));  // 0060C6EF movss xmm0, dword ptr [0x0080E7E4]
        Push(c, 0x1u);  // 0060C6F7 push 0x01
        W32(c.esp + 0x28u, c.edx);  // 0060C6F9 mov [esp+0x28], edx
        c.edx = R32(0x921F04u);  // 0060C6FD mov edx, [0x00921F04]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0060C703 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x80E7E0u));  // 0060C709 movss xmm0, dword ptr [0x0080E7E0]
        c.eax = c.esp + 0x20u;  // 0060C711 lea eax, [esp+0x20]
        Push(c, c.eax);  // 0060C715 push eax
        c.ecx = c.esp + 0x18u;  // 0060C716 lea ecx, [esp+0x18]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0060C71A movss [esp+0x20], xmm0
        c.eax = R32(c.edx + 0x880u);  // 0060C720 mov eax, [edx+0x880]
        Push(c, c.ecx);  // 0060C726 push ecx
        Push(c, c.eax);  // 0060C727 push eax
        CallAt(c, R32(0x9226F8u), 0x0060C72E);  // 0060C728 call [0x009226F8]
        c.esp = c.esp + 0x18u;  // 0060C72E add esp, 0x18
    }
    c.ecx = R32(0x921F04u);  // 0060C731 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x960u);  // 0060C737 mov eax, [ecx+0x960]
    Push(c, c.eax);  // 0060C73D push eax
    Push(c, c.esi);  // 0060C73E push esi
    CallAt(c, R32(0x922530u), 0x0060C745);  // 0060C73F call [0x00922530]
    c.esp = c.esp + 0x8u;  // 0060C745 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0060C74A jz 0x0060C7C4
        c.edx = R32(0x921F04u);  // 0060C74C mov edx, [0x00921F04]
        c.eax = R32(c.edx + 0x960u);  // 0060C752 mov eax, [edx+0x960]
        Push(c, c.eax);  // 0060C758 push eax
        c.ecx = c.esp + 0x3Cu;  // 0060C759 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 0060C75D push ecx
        CallAt(c, R32(0x922BA0u), 0x0060C764);  // 0060C75E call [0x00922BA0]
        c.edx = R32(c.eax);  // 0060C764 mov edx, [eax]
        LoadSS(c, 0, R32(0x80E7E8u));  // 0060C766 movss xmm0, dword ptr [0x0080E7E8]
        W32(c.esp + 0x1Cu, c.edx);  // 0060C76E mov [esp+0x1C], edx
        c.ecx = R32(c.eax + 0x4u);  // 0060C772 mov ecx, [eax+0x04]
        W32(c.esp + 0x20u, c.ecx);  // 0060C775 mov [esp+0x20], ecx
        c.edx = R32(c.eax + 0x8u);  // 0060C779 mov edx, [eax+0x08]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0060C77C movss [esp+0x10], xmm0
        LoadSS(c, 0, R32(0x80E7E4u));  // 0060C782 movss xmm0, dword ptr [0x0080E7E4]
        Push(c, 0x1u);  // 0060C78A push 0x01
        W32(c.esp + 0x28u, c.edx);  // 0060C78C mov [esp+0x28], edx
        c.edx = R32(0x921F04u);  // 0060C790 mov edx, [0x00921F04]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0060C796 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x80E7E0u));  // 0060C79C movss xmm0, dword ptr [0x0080E7E0]
        c.eax = c.esp + 0x20u;  // 0060C7A4 lea eax, [esp+0x20]
        Push(c, c.eax);  // 0060C7A8 push eax
        c.ecx = c.esp + 0x18u;  // 0060C7A9 lea ecx, [esp+0x18]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0060C7AD movss [esp+0x20], xmm0
        c.eax = R32(c.edx + 0x960u);  // 0060C7B3 mov eax, [edx+0x960]
        Push(c, c.ecx);  // 0060C7B9 push ecx
        Push(c, c.eax);  // 0060C7BA push eax
        CallAt(c, R32(0x9226F8u), 0x0060C7C1);  // 0060C7BB call [0x009226F8]
        c.esp = c.esp + 0x18u;  // 0060C7C1 add esp, 0x18
    }
    c.ecx = R32(0x921F04u);  // 0060C7C4 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x8B8u);  // 0060C7CA mov eax, [ecx+0x8B8]
    Push(c, c.eax);  // 0060C7D0 push eax
    Push(c, c.esi);  // 0060C7D1 push esi
    CallAt(c, R32(0x922530u), 0x0060C7D8);  // 0060C7D2 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 0060C7D8 add esp, 0x08
    ua = (c.eax & 0xFF);
    c.esi = Pop(c);  // 0060C7DD pop esi
    if (ua != 0) {  // 0060C7DE jz 0x0060C858
        c.edx = R32(0x921F04u);  // 0060C7E0 mov edx, [0x00921F04]
        c.eax = R32(c.edx + 0x8B8u);  // 0060C7E6 mov eax, [edx+0x8B8]
        Push(c, c.eax);  // 0060C7EC push eax
        c.ecx = c.esp + 0x44u;  // 0060C7ED lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 0060C7F1 push ecx
        CallAt(c, R32(0x922BA0u), 0x0060C7F8);  // 0060C7F2 call [0x00922BA0]
        c.edx = R32(c.eax);  // 0060C7F8 mov edx, [eax]
        LoadSS(c, 0, R32(0x80E7E8u));  // 0060C7FA movss xmm0, dword ptr [0x0080E7E8]
        W32(c.esp + 0x24u, c.edx);  // 0060C802 mov [esp+0x24], edx
        c.ecx = R32(c.eax + 0x4u);  // 0060C806 mov ecx, [eax+0x04]
        W32(c.esp + 0x28u, c.ecx);  // 0060C809 mov [esp+0x28], ecx
        c.edx = R32(c.eax + 0x8u);  // 0060C80D mov edx, [eax+0x08]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0060C810 movss [esp+0x30], xmm0
        LoadSS(c, 0, R32(0x80E7E4u));  // 0060C816 movss xmm0, dword ptr [0x0080E7E4]
        Push(c, 0x1u);  // 0060C81E push 0x01
        W32(c.esp + 0x30u, c.edx);  // 0060C820 mov [esp+0x30], edx
        c.edx = R32(0x921F04u);  // 0060C824 mov edx, [0x00921F04]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0060C82A movss [esp+0x38], xmm0
        LoadSS(c, 0, R32(0x80E7E0u));  // 0060C830 movss xmm0, dword ptr [0x0080E7E0]
        c.eax = c.esp + 0x28u;  // 0060C838 lea eax, [esp+0x28]
        Push(c, c.eax);  // 0060C83C push eax
        c.ecx = c.esp + 0x38u;  // 0060C83D lea ecx, [esp+0x38]
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0060C841 movss [esp+0x40], xmm0
        c.eax = R32(c.edx + 0x8B8u);  // 0060C847 mov eax, [edx+0x8B8]
        Push(c, c.ecx);  // 0060C84D push ecx
        Push(c, c.eax);  // 0060C84E push eax
        CallAt(c, R32(0x9226F8u), 0x0060C855);  // 0060C84F call [0x009226F8]
        c.esp = c.esp + 0x18u;  // 0060C855 add esp, 0x18
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 0060C858 mov ecx, [esp+0x4C]
    W32(c.fs_base, c.ecx);  // 0060C85C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x58u;  // 0060C863 add esp, 0x58
    return Ret(c);  // 0060C866 ret
}

// BroLvl_pianlupo_StopTwoSounds (0060D210): calls the script interface's GScr_StopSound (2 times)
void BroLvl_pianlupo_StopTwoSounds(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0060D210 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0060D214 push eax
    CallAt(c, R32(0x9221ECu), 0x0060D21B);  // 0060D215 call [0x009221EC]
    c.ecx = R32(c.esp + 0x10u);  // 0060D21B mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 0060D21F push ecx
    CallAt(c, R32(0x9221ECu), 0x0060D226);  // 0060D220 call [0x009221EC]
    c.esp = c.esp + 0x8u;  // 0060D226 add esp, 0x08
    return Ret(c);  // 0060D229 ret
}

// Bro_pianlupo__event4_wall_up (0060D4F0): calls the script interface's GScr_GetEntArray ("ev4_no_go_back_trig"), Scr_HashName ("piano_lupo::event4_wall_up"), the script interface's GScr_GetEntVar, the script interface's GScr_GetEntArray ("ev4_no_go_back"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo; in an SEH frame, its script strings released
void Bro_pianlupo__event4_wall_up(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060D4F0 push 0xFFFFFFFF
    Push(c, 0x353B46u);  // 0060D4F2 push 0x353B46
    c.eax = R32(c.fs_base);  // 0060D4F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060D4FD push eax
    W32(c.fs_base, c.esp);  // 0060D4FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0060D505 sub esp, 0x2C
    Push(c, c.esi);  // 0060D508 push esi
    Push(c, 0x80EA40u);  // 0060D509 push 0x80EA40
    c.ecx = c.esp + 0x8u;  // 0060D50E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0060D517);  // 0060D512 call 0x0011EB50
    Push(c, 0x0u);  // 0060D517 push 0x00
    Push(c, 0x0u);  // 0060D519 push 0x00
    Push(c, 0x0u);  // 0060D51B push 0x00
    c.eax = c.esp + 0x10u;  // 0060D51D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0060D521 push 0xD786B4C
    Push(c, c.eax);  // 0060D526 push eax
    W32(c.esp + 0x4Cu, 0x0u);  // 0060D527 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0060D535);  // 0060D52F call [0x009221C4]
    c.ecx = c.esp + 0x1Cu;  // 0060D535 lea ecx, [esp+0x1C]
    Push(c, 0x80EA24u);  // 0060D539 push 0x80EA24
    Push(c, c.ecx);  // 0060D53E push ecx
    c.esi = c.eax;  // 0060D53F mov esi, eax
    CallAt(c, 0x0011D890, 0x0060D546);  // 0060D541 call 0x0011D890
    c.eax = R32(c.eax);  // 0060D546 mov eax, [eax]
    Push(c, c.eax);  // 0060D548 push eax
    Push(c, 0xE2A210CFu);  // 0060D549 push 0xE2A210CF
    Push(c, c.esi);  // 0060D54E push esi
    CallAt(c, R32(0x9221C0u), 0x0060D555);  // 0060D54F call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 0060D555 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 0060D558 lea ecx, [esp+0x04]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0060D55C mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060D569);  // 0060D564 call 0x0011D640
    Push(c, 0x80EA14u);  // 0060D569 push 0x80EA14
    c.ecx = c.esp + 0x8u;  // 0060D56E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0060D577);  // 0060D572 call 0x0011EB50
    Push(c, 0x0u);  // 0060D577 push 0x00
    Push(c, 0x0u);  // 0060D579 push 0x00
    Push(c, 0x0u);  // 0060D57B push 0x00
    c.edx = c.esp + 0x10u;  // 0060D57D lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0060D581 push 0xD786B4C
    Push(c, c.edx);  // 0060D586 push edx
    W32(c.esp + 0x4Cu, 0x1u);  // 0060D587 mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0060D595);  // 0060D58F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060D595 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0060D598 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0060D59C mov esi, eax
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0060D59E mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060D5AB);  // 0060D5A6 call 0x0011D640
    c.eax = c.esp + 0x24u;  // 0060D5AB lea eax, [esp+0x24]
    Push(c, c.esi);  // 0060D5AF push esi
    Push(c, c.eax);  // 0060D5B0 push eax
    CallAt(c, R32(0x922B20u), 0x0060D5B7);  // 0060D5B1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060D5B7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0060D5B9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0060D5BC mov eax, [eax+0x08]
    Push(c, 0x3E4CCCCDu);  // 0060D5BF push 0x3E4CCCCD
    W32(c.esp + 0x18u, c.ecx);  // 0060D5C4 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0060D5C8 movss xmm0, dword ptr [esp+0x18]
    Push(c, 0x3E4CCCCDu);  // 0060D5CE push 0x3E4CCCCD
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0060D5D3 movss [esp+0x28], xmm0
    W32(c.esp + 0x20u, c.edx);  // 0060D5D9 mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0060D5DD movss xmm0, dword ptr [esp+0x20]
    Push(c, 0x3F000000u);  // 0060D5E3 push 0x3F000000
    c.ecx = c.esp + 0x2Cu;  // 0060D5E8 lea ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0060D5EC movss [esp+0x30], xmm0
    W32(c.esp + 0x28u, c.eax);  // 0060D5F2 mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0060D5F6 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7F65B4u));  // 0060D5FC addss xmm0, [0x007F65B4]
    Push(c, c.ecx);  // 0060D604 push ecx
    Push(c, c.esi);  // 0060D605 push esi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0060D606 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922794u), 0x0060D612);  // 0060D60C call [0x00922794]
    c.ecx = R32(c.esp + 0x4Cu);  // 0060D612 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x1Cu;  // 0060D616 add esp, 0x1C
    c.esi = Pop(c);  // 0060D619 pop esi
    W32(c.fs_base, c.ecx);  // 0060D61A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x38u;  // 0060D621 add esp, 0x38
    return Ret(c);  // 0060D624 ret
}

// BroLvl_pianlupo_OrchardTrees (0060D760): calls the script interface's GScr_GetEntArray ("block_hax_orchard"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, the script interface's GScr_GetEntArray ("tree_hax1"), the script interface's GScr_GetEntArray ("tree_hax2"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's GScr_SetModel ("p_env_olivesplited") (2 times); in an SEH frame, its script strings released
void BroLvl_pianlupo_OrchardTrees(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060D760 push 0xFFFFFFFF
    Push(c, 0x353B9Au);  // 0060D762 push 0x353B9A
    c.eax = R32(c.fs_base);  // 0060D767 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060D76D push eax
    W32(c.fs_base, c.esp);  // 0060D76E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 0060D775 sub esp, 0x30
    Push(c, c.ebx);  // 0060D778 push ebx
    Push(c, c.ebp);  // 0060D779 push ebp
    Push(c, c.esi);  // 0060D77A push esi
    Push(c, c.edi);  // 0060D77B push edi
    Push(c, 0x80EAB0u);  // 0060D77C push 0x80EAB0
    c.ecx = c.esp + 0x14u;  // 0060D781 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060D78A);  // 0060D785 call 0x0011EB50
    Push(c, 0x0u);  // 0060D78A push 0x00
    Push(c, 0x0u);  // 0060D78C push 0x00
    Push(c, 0x0u);  // 0060D78E push 0x00
    c.eax = c.esp + 0x1Cu;  // 0060D790 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060D794 push 0xD786B4C
    Push(c, c.eax);  // 0060D799 push eax
    W32(c.esp + 0x5Cu, 0x0u);  // 0060D79A mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0060D7A8);  // 0060D7A2 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0060D7A8 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0060D7AB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060D7AE lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0060D7B2 mov edi, eax
    W32(c.esp + 0x48u, c.esi);  // 0060D7B4 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0060D7BD);  // 0060D7B8 call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 0060D7BD lea ecx, [esp+0x34]
    Push(c, c.edi);  // 0060D7C1 push edi
    Push(c, c.ecx);  // 0060D7C2 push ecx
    CallAt(c, R32(0x922B20u), 0x0060D7C9);  // 0060D7C3 call [0x00922B20]
    c.edx = R32(c.eax);  // 0060D7C9 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0060D7CB mov ecx, [eax+0x04]
    Push(c, 0x3DCCCCCDu);  // 0060D7CE push 0x3DCCCCCD
    W32(c.esp + 0x28u, c.edx);  // 0060D7D3 mov [esp+0x28], edx
    c.edx = R32(c.eax + 0x8u);  // 0060D7D7 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 0060D7DA movss xmm2, dword ptr [esp+0x28]
    Push(c, 0x3DCCCCCDu);  // 0060D7E0 push 0x3DCCCCCD
    Push(c, 0x3F000000u);  // 0060D7E5 push 0x3F000000
    c.eax = c.esp + 0x3Cu;  // 0060D7EA lea eax, [esp+0x3C]
    W32(c.esp + 0x38u, c.edx);  // 0060D7EE mov [esp+0x38], edx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0060D7F2 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EC0Cu));  // 0060D7F8 addss xmm0, [0x0083EC0C]
    Push(c, c.eax);  // 0060D800 push eax
    W32(c.esp + 0x38u, c.ecx);  // 0060D801 mov [esp+0x38], ecx
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0060D805 movss xmm1, dword ptr [esp+0x38]
    Push(c, c.edi);  // 0060D80B push edi
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 0060D80C movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0060D812 movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0060D818 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922794u), 0x0060D824);  // 0060D81E call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 0060D824 add esp, 0x1C
    Push(c, 0x80EAA4u);  // 0060D827 push 0x80EAA4
    c.ecx = c.esp + 0x14u;  // 0060D82C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060D835);  // 0060D830 call 0x0011EB50
    Push(c, 0x0u);  // 0060D835 push 0x00
    Push(c, 0x0u);  // 0060D837 push 0x00
    Push(c, 0x0u);  // 0060D839 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0060D83B lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060D83F push 0xD786B4C
    Push(c, c.ecx);  // 0060D844 push ecx
    W32(c.esp + 0x5Cu, 0x1u);  // 0060D845 mov dword ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0060D853);  // 0060D84D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060D853 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060D856 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0060D85A mov edi, eax
    W32(c.esp + 0x48u, c.esi);  // 0060D85C mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0060D865);  // 0060D860 call 0x0011D640
    Push(c, 0x80EA98u);  // 0060D865 push 0x80EA98
    c.ecx = c.esp + 0x14u;  // 0060D86A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060D873);  // 0060D86E call 0x0011EB50
    Push(c, 0x0u);  // 0060D873 push 0x00
    Push(c, 0x0u);  // 0060D875 push 0x00
    Push(c, 0x0u);  // 0060D877 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0060D879 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0060D87D push 0xD786B4C
    Push(c, c.edx);  // 0060D882 push edx
    W32(c.esp + 0x5Cu, 0x2u);  // 0060D883 mov dword ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0060D891);  // 0060D88B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060D891 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060D894 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 0060D898 mov ebx, eax
    W32(c.esp + 0x48u, c.esi);  // 0060D89A mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0060D8A3);  // 0060D89E call 0x0011D640
    Push(c, 0x83AB98u);  // 0060D8A3 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0060D8A8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060D8B1);  // 0060D8AC call 0x0011EB50
    c.eax = c.esp + 0x34u;  // 0060D8B1 lea eax, [esp+0x34]
    Push(c, c.edi);  // 0060D8B5 push edi
    Push(c, c.eax);  // 0060D8B6 push eax
    W32(c.esp + 0x50u, 0x3u);  // 0060D8B7 mov dword ptr [esp+0x50], 0x03
    CallAt(c, R32(0x922B20u), 0x0060D8C5);  // 0060D8BF call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060D8C5 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0060D8C7 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060D8CB mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0060D8CE mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0060D8D2 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0060D8D5 push 0x00
    c.ecx = c.esp + 0x34u;  // 0060D8D7 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0060D8DB push ecx
    c.edx = c.esp + 0x20u;  // 0060D8DC lea edx, [esp+0x20]
    Push(c, c.edx);  // 0060D8E0 push edx
    W32(c.esp + 0x44u, c.eax);  // 0060D8E1 mov [esp+0x44], eax
    CallAt(c, R32(0x9222F0u), 0x0060D8EB);  // 0060D8E5 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0060D8EB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060D8EE lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 0060D8F2 mov ebp, eax
    W32(c.esp + 0x48u, c.esi);  // 0060D8F4 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0060D8FD);  // 0060D8F8 call 0x0011D640
    Push(c, 0x83AB98u);  // 0060D8FD push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0060D902 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060D90B);  // 0060D906 call 0x0011EB50
    c.eax = c.esp + 0x34u;  // 0060D90B lea eax, [esp+0x34]
    Push(c, c.ebx);  // 0060D90F push ebx
    Push(c, c.eax);  // 0060D910 push eax
    W32(c.esp + 0x50u, 0x4u);  // 0060D911 mov dword ptr [esp+0x50], 0x04
    CallAt(c, R32(0x922B20u), 0x0060D91F);  // 0060D919 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060D91F mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0060D921 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060D925 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0060D928 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0060D92C mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0060D92F push 0x00
    c.ecx = c.esp + 0x34u;  // 0060D931 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0060D935 push ecx
    c.edx = c.esp + 0x20u;  // 0060D936 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0060D93A push edx
    W32(c.esp + 0x44u, c.eax);  // 0060D93B mov [esp+0x44], eax
    CallAt(c, R32(0x9222F0u), 0x0060D945);  // 0060D93F call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0060D945 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060D948 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 0060D94C mov [esp+0x18], eax
    W32(c.esp + 0x48u, c.esi);  // 0060D950 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0060D959);  // 0060D954 call 0x0011D640
    c.eax = c.esp + 0x34u;  // 0060D959 lea eax, [esp+0x34]
    Push(c, c.edi);  // 0060D95D push edi
    Push(c, c.eax);  // 0060D95E push eax
    CallAt(c, R32(0x922BA0u), 0x0060D965);  // 0060D95F call [0x00922BA0]
    c.edx = R32(c.eax);  // 0060D965 mov edx, [eax]
    Push(c, c.ecx);  // 0060D967 push ecx
    c.ecx = c.esp;  // 0060D968 mov ecx, esp
    W32(c.ecx, c.edx);  // 0060D96A mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0060D96C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0060D96F mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0060D972 mov [ecx+0x04], edx
    Push(c, c.ebp);  // 0060D975 push ebp
    W32(c.ecx + 0x8u, c.eax);  // 0060D976 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0060D97F);  // 0060D979 call [0x00922BA4]
    c.ecx = c.esp + 0x44u;  // 0060D97F lea ecx, [esp+0x44]
    Push(c, c.ebx);  // 0060D983 push ebx
    Push(c, c.ecx);  // 0060D984 push ecx
    CallAt(c, R32(0x922BA0u), 0x0060D98B);  // 0060D985 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0060D98B mov ecx, [eax]
    c.edi = R32(c.esp + 0x30u);  // 0060D98D mov edi, [esp+0x30]
    c.esp = c.esp + 0xCu;  // 0060D991 add esp, 0x0C
    c.edx = c.esp;  // 0060D994 mov edx, esp
    W32(c.edx, c.ecx);  // 0060D996 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0060D998 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0060D99B mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0060D99E mov [edx+0x04], ecx
    Push(c, c.edi);  // 0060D9A1 push edi
    W32(c.edx + 0x8u, c.eax);  // 0060D9A2 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0060D9AB);  // 0060D9A5 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0060D9AB add esp, 0x10
    Push(c, 0x80EA84u);  // 0060D9AE push 0x80EA84
    c.ecx = c.esp + 0x14u;  // 0060D9B3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060D9BC);  // 0060D9B7 call 0x0011EB50
    Push(c, 0x0u);  // 0060D9BC push 0x00
    c.ecx = c.esp + 0x14u;  // 0060D9BE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0060D9C2 push ecx
    Push(c, c.ebp);  // 0060D9C3 push ebp
    W32(c.esp + 0x54u, 0x5u);  // 0060D9C4 mov dword ptr [esp+0x54], 0x05
    CallAt(c, R32(0x922548u), 0x0060D9D2);  // 0060D9CC call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0060D9D2 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0060D9D5 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 0060D9D9 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0060D9E2);  // 0060D9DD call 0x0011D640
    Push(c, 0x80EA84u);  // 0060D9E2 push 0x80EA84
    c.ecx = c.esp + 0x18u;  // 0060D9E7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0060D9F0);  // 0060D9EB call 0x0011EB50
    Push(c, 0x0u);  // 0060D9F0 push 0x00
    c.edx = c.esp + 0x18u;  // 0060D9F2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0060D9F6 push edx
    Push(c, c.edi);  // 0060D9F7 push edi
    W32(c.esp + 0x54u, 0x6u);  // 0060D9F8 mov dword ptr [esp+0x54], 0x06
    CallAt(c, R32(0x922548u), 0x0060DA06);  // 0060DA00 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0060DA06 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 0060DA09 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0060DA0D mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0060DA16);  // 0060DA11 call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 0060DA16 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 0060DA1A pop edi
    c.esi = Pop(c);  // 0060DA1B pop esi
    c.ebp = Pop(c);  // 0060DA1C pop ebp
    W32(c.fs_base, c.ecx);  // 0060DA1D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0060DA24 pop ebx
    c.esp = c.esp + 0x3Cu;  // 0060DA25 add esp, 0x3C
    return Ret(c);  // 0060DA28 ret
}

// BroLvl_pianlupo_Ev5MoveMgTarget (0060F3B0): calls the script interface's GScr_GetEntArray ("ev5_mg1_targ"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo; in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev5MoveMgTarget(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060F3B0 push 0xFFFFFFFF
    Push(c, 0x353D28u);  // 0060F3B2 push 0x353D28
    c.eax = R32(c.fs_base);  // 0060F3B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060F3BD push eax
    W32(c.fs_base, c.esp);  // 0060F3BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0060F3C5 sub esp, 0x1C
    Push(c, c.esi);  // 0060F3C8 push esi
    Push(c, 0x80ED10u);  // 0060F3C9 push 0x80ED10
    c.ecx = c.esp + 0x8u;  // 0060F3CE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0060F3D7);  // 0060F3D2 call 0x0011EB50
    Push(c, 0x0u);  // 0060F3D7 push 0x00
    Push(c, 0x0u);  // 0060F3D9 push 0x00
    Push(c, 0x0u);  // 0060F3DB push 0x00
    c.eax = c.esp + 0x10u;  // 0060F3DD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0060F3E1 push 0xD786B4C
    Push(c, c.eax);  // 0060F3E6 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 0060F3E7 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0060F3F5);  // 0060F3EF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060F3F5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0060F3F8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0060F3FC mov esi, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0060F3FE mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060F40B);  // 0060F406 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 0060F40B mov ecx, [esp+0x34]
    Push(c, c.ecx);  // 0060F40F push ecx
    c.edx = c.esp + 0x18u;  // 0060F410 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0060F414 push edx
    CallAt(c, R32(0x922B20u), 0x0060F41B);  // 0060F415 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060F41B mov ecx, [eax]
    Push(c, 0x0u);  // 0060F41D push 0x00
    W32(c.esp + 0x14u, c.ecx);  // 0060F41F mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060F423 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 0060F426 push 0x00
    Push(c, 0x3D4CCCCDu);  // 0060F428 push 0x3D4CCCCD
    c.ecx = c.esp + 0x1Cu;  // 0060F42D lea ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.edx);  // 0060F431 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0060F435 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0060F438 push ecx
    Push(c, c.esi);  // 0060F439 push esi
    W32(c.esp + 0x2Cu, c.eax);  // 0060F43A mov [esp+0x2C], eax
    CallAt(c, R32(0x922794u), 0x0060F444);  // 0060F43E call [0x00922794]
    c.ecx = R32(c.esp + 0x3Cu);  // 0060F444 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x1Cu;  // 0060F448 add esp, 0x1C
    c.esi = Pop(c);  // 0060F44B pop esi
    W32(c.fs_base, c.ecx);  // 0060F44C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0060F453 add esp, 0x28
    return Ret(c);  // 0060F456 ret
}

// Bro_pianlupo__event6_tree_fall (006106D0): calls the script interface's GScr_GetEntArray ("ev6_tree_faller_real"), Scr_HashName ("piano_lupo::event6_tree_fall"), the script interface's GScr_GetEntVar, the script interface's GScr_GetEntArray ("ev6_tree_fall"), the script interface's GScr_MoveTo, the script interface's ScrEnt_SetAngles, the script interface's GScr_GetEntArray ("ev6_tree_fall_clip"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo; in an SEH frame, its script strings released
void Bro_pianlupo__event6_tree_fall(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006106D0 push 0xFFFFFFFF
    Push(c, 0x353E5Eu);  // 006106D2 push 0x353E5E
    c.eax = R32(c.fs_base);  // 006106D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006106DD push eax
    W32(c.fs_base, c.esp);  // 006106DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 006106E5 sub esp, 0x2C
    Push(c, c.esi);  // 006106E8 push esi
    Push(c, 0x80EEACu);  // 006106E9 push 0x80EEAC
    c.ecx = c.esp + 0x8u;  // 006106EE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006106F7);  // 006106F2 call 0x0011EB50
    Push(c, 0x0u);  // 006106F7 push 0x00
    Push(c, 0x0u);  // 006106F9 push 0x00
    Push(c, 0x0u);  // 006106FB push 0x00
    c.eax = c.esp + 0x10u;  // 006106FD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00610701 push 0xD786B4C
    Push(c, c.eax);  // 00610706 push eax
    W32(c.esp + 0x4Cu, 0x0u);  // 00610707 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00610715);  // 0061070F call [0x009221C4]
    c.ecx = c.esp + 0x1Cu;  // 00610715 lea ecx, [esp+0x1C]
    Push(c, 0x80EE8Cu);  // 00610719 push 0x80EE8C
    Push(c, c.ecx);  // 0061071E push ecx
    c.esi = c.eax;  // 0061071F mov esi, eax
    CallAt(c, 0x0011D890, 0x00610726);  // 00610721 call 0x0011D890
    c.eax = R32(c.eax);  // 00610726 mov eax, [eax]
    Push(c, c.eax);  // 00610728 push eax
    Push(c, 0xE2A210CFu);  // 00610729 push 0xE2A210CF
    Push(c, c.esi);  // 0061072E push esi
    CallAt(c, R32(0x9221C0u), 0x00610735);  // 0061072F call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00610735 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 00610738 lea ecx, [esp+0x04]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0061073C mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00610749);  // 00610744 call 0x0011D640
    Push(c, 0x80EE7Cu);  // 00610749 push 0x80EE7C
    c.ecx = c.esp + 0x8u;  // 0061074E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00610757);  // 00610752 call 0x0011EB50
    Push(c, 0x0u);  // 00610757 push 0x00
    Push(c, 0x0u);  // 00610759 push 0x00
    Push(c, 0x0u);  // 0061075B push 0x00
    c.edx = c.esp + 0x10u;  // 0061075D lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00610761 push 0xD786B4C
    Push(c, c.edx);  // 00610766 push edx
    W32(c.esp + 0x4Cu, 0x1u);  // 00610767 mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00610775);  // 0061076F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00610775 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00610778 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0061077C mov esi, eax
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0061077E mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061078B);  // 00610786 call 0x0011D640
    LoadSS(c, 0, R32(0x80EE78u));  // 0061078B movss xmm0, dword ptr [0x0080EE78]
    Push(c, 0x3DCCCCCDu);  // 00610793 push 0x3DCCCCCD
    Push(c, 0x3DCCCCCDu);  // 00610798 push 0x3DCCCCCD
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0061079D movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x80EE74u));  // 006107A3 movss xmm0, dword ptr [0x0080EE74]
    Push(c, 0x3E99999Au);  // 006107AB push 0x3E99999A
    c.eax = c.esp + 0x18u;  // 006107B0 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006107B4 push eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006107B5 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x80EE70u));  // 006107BB movss xmm0, dword ptr [0x0080EE70]
    Push(c, c.esi);  // 006107C3 push esi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006107C4 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922794u), 0x006107D0);  // 006107CA call [0x00922794]
    LoadSS(c, 0, R32(0x7FCB84u));  // 006107D0 movss xmm0, dword ptr [0x007FCB84]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006107D8 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EEB4u));  // 006107DE movss xmm0, dword ptr [0x0083EEB4]
    c.edx = R32(c.esp + 0x20u);  // 006107E6 mov edx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 006107EA add esp, 0x08
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006107ED movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x80E3B0u));  // 006107F3 movss xmm0, dword ptr [0x0080E3B0]
    c.eax = R32(c.esp + 0x1Cu);  // 006107FB mov eax, [esp+0x1C]
    c.ecx = c.esp;  // 006107FF mov ecx, esp
    W32(c.ecx, c.edx);  // 00610801 mov [ecx], edx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00610803 movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 00610809 mov edx, [esp+0x20]
    W32(c.ecx + 0x4u, c.eax);  // 0061080D mov [ecx+0x04], eax
    Push(c, c.esi);  // 00610810 push esi
    W32(c.ecx + 0x8u, c.edx);  // 00610811 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x0061081A);  // 00610814 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0061081A add esp, 0x10
    Push(c, 0x80EE5Cu);  // 0061081D push 0x80EE5C
    c.ecx = c.esp + 0x8u;  // 00610822 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0061082B);  // 00610826 call 0x0011EB50
    Push(c, 0x0u);  // 0061082B push 0x00
    W32(c.esp + 0x3Cu, 0x2u);  // 0061082D mov dword ptr [esp+0x3C], 0x02
    Push(c, 0x0u);  // 00610835 push 0x00
    Push(c, 0x0u);  // 00610837 push 0x00
    c.eax = c.esp + 0x10u;  // 00610839 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0061083D push 0xD786B4C
    Push(c, c.eax);  // 00610842 push eax
    CallAt(c, R32(0x9221C4u), 0x00610849);  // 00610843 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00610849 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0061084C lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00610850 mov esi, eax
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00610852 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061085F);  // 0061085A call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0061085F lea ecx, [esp+0x24]
    Push(c, c.esi);  // 00610863 push esi
    Push(c, c.ecx);  // 00610864 push ecx
    CallAt(c, R32(0x922B20u), 0x0061086B);  // 00610865 call [0x00922B20]
    c.edx = R32(c.eax);  // 0061086B mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0061086D mov ecx, [eax+0x04]
    Push(c, 0x3DCCCCCDu);  // 00610870 push 0x3DCCCCCD
    W32(c.esp + 0x18u, c.edx);  // 00610875 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x8u);  // 00610879 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0061087C movss xmm0, dword ptr [esp+0x18]
    Push(c, 0x3DCCCCCDu);  // 00610882 push 0x3DCCCCCD
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00610887 movss [esp+0x28], xmm0
    W32(c.esp + 0x20u, c.ecx);  // 0061088D mov [esp+0x20], ecx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00610891 movss xmm0, dword ptr [esp+0x20]
    Push(c, 0x3E99999Au);  // 00610897 push 0x3E99999A
    c.eax = c.esp + 0x2Cu;  // 0061089C lea eax, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006108A0 movss [esp+0x30], xmm0
    W32(c.esp + 0x28u, c.edx);  // 006108A6 mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 006108AA movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7F7684u));  // 006108B0 addss xmm0, [0x007F7684]
    Push(c, c.eax);  // 006108B8 push eax
    Push(c, c.esi);  // 006108B9 push esi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006108BA movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922794u), 0x006108C6);  // 006108C0 call [0x00922794]
    c.ecx = R32(c.esp + 0x4Cu);  // 006108C6 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x1Cu;  // 006108CA add esp, 0x1C
    W32(c.fs_base, c.ecx);  // 006108CD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006108D4 pop esi
    c.esp = c.esp + 0x38u;  // 006108D5 add esp, 0x38
    return Ret(c);  // 006108D8 ret
}

// BroLvl_pianlupo_SetSquadFlag30 (00611510): calls the script interface's ScrSentient_SetInt_30 (2 times), the script interface's GScr_IsAlive, the script interface's ScrSentient_SetInt_30, the script interface's GScr_IsAlive, the script interface's ScrSentient_SetInt_30
void BroLvl_pianlupo_SetSquadFlag30(X86Context& c) {
    c.eax = R32(0x921F04u);  // 00611510 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x880u);  // 00611515 mov ecx, [eax+0x880]
    Push(c, 0x1u);  // 0061151B push 0x01
    Push(c, c.ecx);  // 0061151D push ecx
    CallAt(c, R32(0x922E0Cu), 0x00611524);  // 0061151E call [0x00922E0C]
    c.edx = R32(0x921F04u);  // 00611524 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 0061152A mov eax, [edx+0x95C]
    Push(c, c.eax);  // 00611530 push eax
    CallAt(c, R32(0x922214u), 0x00611537);  // 00611531 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00611537 add esp, 0x0C
    if (c.eax != 0) {  // 0061153C jz 0x00611556
        c.ecx = R32(0x921F04u);  // 0061153E mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x95Cu);  // 00611544 mov edx, [ecx+0x95C]
        Push(c, 0x1u);  // 0061154A push 0x01
        Push(c, c.edx);  // 0061154C push edx
        CallAt(c, R32(0x922E0Cu), 0x00611553);  // 0061154D call [0x00922E0C]
        c.esp = c.esp + 0x8u;  // 00611553 add esp, 0x08
    }
    c.eax = R32(0x921F04u);  // 00611556 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x854u);  // 0061155B mov eax, [eax+0x854]
    Push(c, c.eax);  // 00611561 push eax
    CallAt(c, R32(0x922210u), 0x00611568);  // 00611562 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00611568 add esp, 0x04
    if (c.eax != 0) {  // 0061156D jz 0x00611587
        c.ecx = R32(0x921F04u);  // 0061156F mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x854u);  // 00611575 mov edx, [ecx+0x854]
        Push(c, 0x1u);  // 0061157B push 0x01
        Push(c, c.edx);  // 0061157D push edx
        CallAt(c, R32(0x922E0Cu), 0x00611584);  // 0061157E call [0x00922E0C]
        c.esp = c.esp + 0x8u;  // 00611584 add esp, 0x08
    }
    c.eax = R32(0x921F04u);  // 00611587 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x960u);  // 0061158C mov eax, [eax+0x960]
    Push(c, c.eax);  // 00611592 push eax
    CallAt(c, R32(0x922210u), 0x00611599);  // 00611593 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00611599 add esp, 0x04
    if (c.eax != 0) {  // 0061159E jz 0x006115B8
        c.ecx = R32(0x921F04u);  // 006115A0 mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x960u);  // 006115A6 mov edx, [ecx+0x960]
        Push(c, 0x1u);  // 006115AC push 0x01
        Push(c, c.edx);  // 006115AE push edx
        CallAt(c, R32(0x922E0Cu), 0x006115B5);  // 006115AF call [0x00922E0C]
        c.esp = c.esp + 0x8u;  // 006115B5 add esp, 0x08
    }
    return Ret(c);  // 006115B8 ret
}

// BroLvl_pianlupo_SetSquadFlag30B (006115C0): calls the script interface's ScrSentient_SetInt_30 (2 times), the script interface's GScr_IsAlive, the script interface's ScrSentient_SetInt_30, the script interface's GScr_IsAlive, the script interface's ScrSentient_SetInt_30
void BroLvl_pianlupo_SetSquadFlag30B(X86Context& c) {
    c.eax = R32(0x921F04u);  // 006115C0 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x880u);  // 006115C5 mov ecx, [eax+0x880]
    Push(c, 0x0u);  // 006115CB push 0x00
    Push(c, c.ecx);  // 006115CD push ecx
    CallAt(c, R32(0x922E0Cu), 0x006115D4);  // 006115CE call [0x00922E0C]
    c.edx = R32(0x921F04u);  // 006115D4 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 006115DA mov eax, [edx+0x95C]
    Push(c, c.eax);  // 006115E0 push eax
    CallAt(c, R32(0x922214u), 0x006115E7);  // 006115E1 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 006115E7 add esp, 0x0C
    if (c.eax != 0) {  // 006115EC jz 0x00611606
        c.ecx = R32(0x921F04u);  // 006115EE mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x95Cu);  // 006115F4 mov edx, [ecx+0x95C]
        Push(c, 0x0u);  // 006115FA push 0x00
        Push(c, c.edx);  // 006115FC push edx
        CallAt(c, R32(0x922E0Cu), 0x00611603);  // 006115FD call [0x00922E0C]
        c.esp = c.esp + 0x8u;  // 00611603 add esp, 0x08
    }
    c.eax = R32(0x921F04u);  // 00611606 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x854u);  // 0061160B mov eax, [eax+0x854]
    Push(c, c.eax);  // 00611611 push eax
    CallAt(c, R32(0x922210u), 0x00611618);  // 00611612 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00611618 add esp, 0x04
    if (c.eax != 0) {  // 0061161D jz 0x00611637
        c.ecx = R32(0x921F04u);  // 0061161F mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x854u);  // 00611625 mov edx, [ecx+0x854]
        Push(c, 0x0u);  // 0061162B push 0x00
        Push(c, c.edx);  // 0061162D push edx
        CallAt(c, R32(0x922E0Cu), 0x00611634);  // 0061162E call [0x00922E0C]
        c.esp = c.esp + 0x8u;  // 00611634 add esp, 0x08
    }
    c.eax = R32(0x921F04u);  // 00611637 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x960u);  // 0061163C mov eax, [eax+0x960]
    Push(c, c.eax);  // 00611642 push eax
    CallAt(c, R32(0x922210u), 0x00611649);  // 00611643 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00611649 add esp, 0x04
    if (c.eax != 0) {  // 0061164E jz 0x00611668
        c.ecx = R32(0x921F04u);  // 00611650 mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x960u);  // 00611656 mov edx, [ecx+0x960]
        Push(c, 0x0u);  // 0061165C push 0x00
        Push(c, c.edx);  // 0061165E push edx
        CallAt(c, R32(0x922E0Cu), 0x00611665);  // 0061165F call [0x00922E0C]
        c.esp = c.esp + 0x8u;  // 00611665 add esp, 0x08
    }
    return Ret(c);  // 00611668 ret
}

// BroLvl_pianlupo_LocationalTraceSurface (00611670): calls the script interface's GScr_LocationalTraceSurface; in an SEH frame, its script strings released
void BroLvl_pianlupo_LocationalTraceSurface(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00611670 push 0xFFFFFFFF
    Push(c, 0x353F56u);  // 00611672 push 0x353F56
    c.eax = R32(c.fs_base);  // 00611677 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061167D push eax
    W32(c.fs_base, c.esp);  // 0061167E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00611685 sub esp, 0x30
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 00611688 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EEACu));  // 0061168E addss xmm0, [0x0083EEAC]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB9Cu);  // 00611696 subss xmm0, [0x0083EB9C]
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 0061169E movss xmm1, dword ptr [esp+0x44]
    Push(c, c.esi);  // 006116A4 push esi
    c.esi = 0u;  // 006116A5 xor esi, esi
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 006116A7 movss [esp+0x04], xmm1
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 006116AD movss xmm1, dword ptr [esp+0x4C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006116B3 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006116B9 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 006116C1 push esi
    c.ecx = c.esp + 0x34u;  // 006116C2 lea ecx, [esp+0x34]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 006116C6 movss [esp+0x0C], xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006116CC movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006116D2 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006116D8 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.esi);  // 006116DE mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006116E2 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006116E8 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006116EE movss [esp+0x30], xmm0
    CallAt(c, 0x0011D5D0, 0x006116F9);  // 006116F4 call 0x0011D5D0
    c.eax = R32(0x922E84u);  // 006116F9 mov eax, [0x00922E84]
    Push(c, c.eax);  // 006116FE push eax
    Push(c, c.esi);  // 006116FF push esi
    c.ecx = c.esp + 0xCu;  // 00611700 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00611704 push ecx
    c.edx = c.esp + 0x54u;  // 00611705 lea edx, [esp+0x54]
    Push(c, c.edx);  // 00611709 push edx
    c.eax = c.esp + 0x20u;  // 0061170A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0061170E push eax
    W32(c.esp + 0x50u, c.esi);  // 0061170F mov [esp+0x50], esi
    CallAt(c, R32(0x922414u), 0x00611719);  // 00611713 call [0x00922414]
    c.esi = R32(c.esp + 0x58u);  // 00611719 mov esi, [esp+0x58]
    c.edx = R32(c.esp + 0x28u);  // 0061171D mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 00611721 mov eax, [esp+0x2C]
    c.ecx = c.esi;  // 00611725 mov ecx, esi
    W32(c.ecx, c.edx);  // 00611727 mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 00611729 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 0061172D mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 00611730 mov [ecx+0x08], edx
    c.esp = c.esp + 0x14u;  // 00611733 add esp, 0x14
    c.ecx = c.esp + 0x30u;  // 00611736 lea ecx, [esp+0x30]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0061173A mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00611747);  // 00611742 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 00611747 mov ecx, [esp+0x34]
    c.eax = c.esi;  // 0061174B mov eax, esi
    c.esi = Pop(c);  // 0061174D pop esi
    W32(c.fs_base, c.ecx);  // 0061174E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x3Cu;  // 00611755 add esp, 0x3C
    return Ret(c);  // 00611758 ret
}

// BroLvl_pianlupo_SetSquadActorInts (00611B70): calls the script interface's ScrActor_SetInt_7e8 (3 times), the script interface's ScrSentient_SetInt_30 (3 times), the script interface's GScr_IsAlive, the script interface's ScrSentient_SetInt_30, the script interface's ScrActor_SetInt_7e8
void BroLvl_pianlupo_SetSquadActorInts(X86Context& c) {
    c.eax = R32(0x921F04u);  // 00611B70 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x880u);  // 00611B75 mov ecx, [eax+0x880]
    Push(c, 0x1u);  // 00611B7B push 0x01
    Push(c, c.ecx);  // 00611B7D push ecx
    CallAt(c, R32(0x922D14u), 0x00611B84);  // 00611B7E call [0x00922D14]
    c.edx = R32(0x921F04u);  // 00611B84 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 00611B8A mov eax, [edx+0x854]
    Push(c, 0x1u);  // 00611B90 push 0x01
    Push(c, c.eax);  // 00611B92 push eax
    CallAt(c, R32(0x922D14u), 0x00611B99);  // 00611B93 call [0x00922D14]
    c.ecx = R32(0x921F04u);  // 00611B99 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x960u);  // 00611B9F mov edx, [ecx+0x960]
    Push(c, 0x1u);  // 00611BA5 push 0x01
    Push(c, c.edx);  // 00611BA7 push edx
    CallAt(c, R32(0x922D14u), 0x00611BAE);  // 00611BA8 call [0x00922D14]
    c.eax = R32(0x921F04u);  // 00611BAE mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x880u);  // 00611BB3 mov ecx, [eax+0x880]
    Push(c, 0x1u);  // 00611BB9 push 0x01
    Push(c, c.ecx);  // 00611BBB push ecx
    CallAt(c, R32(0x922E0Cu), 0x00611BC2);  // 00611BBC call [0x00922E0C]
    c.edx = R32(0x921F04u);  // 00611BC2 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 00611BC8 mov eax, [edx+0x854]
    Push(c, 0x1u);  // 00611BCE push 0x01
    Push(c, c.eax);  // 00611BD0 push eax
    CallAt(c, R32(0x922E0Cu), 0x00611BD7);  // 00611BD1 call [0x00922E0C]
    c.ecx = R32(0x921F04u);  // 00611BD7 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x960u);  // 00611BDD mov edx, [ecx+0x960]
    Push(c, 0x1u);  // 00611BE3 push 0x01
    Push(c, c.edx);  // 00611BE5 push edx
    CallAt(c, R32(0x922E0Cu), 0x00611BEC);  // 00611BE6 call [0x00922E0C]
    c.eax = R32(0x921F04u);  // 00611BEC mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x8B8u);  // 00611BF1 mov ecx, [eax+0x8B8]
    Push(c, c.ecx);  // 00611BF7 push ecx
    CallAt(c, R32(0x922214u), 0x00611BFE);  // 00611BF8 call [0x00922214]
    c.esp = c.esp + 0x34u;  // 00611BFE add esp, 0x34
    if (c.eax == 0) goto loc_00611C4B;  // 00611C03 jz 0x00611C4B
    c.edx = R32(0x921F04u);  // 00611C05 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 00611C0B mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 00611C11 push eax
    CallAt(c, R32(0x922210u), 0x00611C18);  // 00611C12 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00611C18 add esp, 0x04
    if (c.eax == 0) goto loc_00611C4B;  // 00611C1D jz 0x00611C4B
    c.eax = R32(0x921F04u);  // 00611C1F mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x8B8u);  // 00611C24 mov ecx, [eax+0x8B8]
    Push(c, 0x1u);  // 00611C2A push 0x01
    Push(c, c.ecx);  // 00611C2C push ecx
    CallAt(c, R32(0x922E0Cu), 0x00611C33);  // 00611C2D call [0x00922E0C]
    c.edx = R32(0x921F04u);  // 00611C33 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 00611C39 mov eax, [edx+0x8B8]
    Push(c, 0x1u);  // 00611C3F push 0x01
    Push(c, c.eax);  // 00611C41 push eax
    CallAt(c, R32(0x922D14u), 0x00611C48);  // 00611C42 call [0x00922D14]
    c.esp = c.esp + 0x10u;  // 00611C48 add esp, 0x10
loc_00611C4B:
    return Ret(c);  // 00611C4B ret
}

// BroLvl_pianlupo_SetSquadActorIntsB (00611C50): calls the script interface's ScrActor_SetInt_7e8 (3 times), the script interface's ScrSentient_SetInt_30 (3 times), the script interface's GScr_IsAlive, the script interface's ScrSentient_SetInt_30, the script interface's ScrActor_SetInt_7e8
void BroLvl_pianlupo_SetSquadActorIntsB(X86Context& c) {
    c.eax = R32(0x921F04u);  // 00611C50 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x880u);  // 00611C55 mov ecx, [eax+0x880]
    Push(c, 0x0u);  // 00611C5B push 0x00
    Push(c, c.ecx);  // 00611C5D push ecx
    CallAt(c, R32(0x922D14u), 0x00611C64);  // 00611C5E call [0x00922D14]
    c.edx = R32(0x921F04u);  // 00611C64 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 00611C6A mov eax, [edx+0x854]
    Push(c, 0x0u);  // 00611C70 push 0x00
    Push(c, c.eax);  // 00611C72 push eax
    CallAt(c, R32(0x922D14u), 0x00611C79);  // 00611C73 call [0x00922D14]
    c.ecx = R32(0x921F04u);  // 00611C79 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x960u);  // 00611C7F mov edx, [ecx+0x960]
    Push(c, 0x0u);  // 00611C85 push 0x00
    Push(c, c.edx);  // 00611C87 push edx
    CallAt(c, R32(0x922D14u), 0x00611C8E);  // 00611C88 call [0x00922D14]
    c.eax = R32(0x921F04u);  // 00611C8E mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x880u);  // 00611C93 mov ecx, [eax+0x880]
    Push(c, 0x0u);  // 00611C99 push 0x00
    Push(c, c.ecx);  // 00611C9B push ecx
    CallAt(c, R32(0x922E0Cu), 0x00611CA2);  // 00611C9C call [0x00922E0C]
    c.edx = R32(0x921F04u);  // 00611CA2 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 00611CA8 mov eax, [edx+0x854]
    Push(c, 0x0u);  // 00611CAE push 0x00
    Push(c, c.eax);  // 00611CB0 push eax
    CallAt(c, R32(0x922E0Cu), 0x00611CB7);  // 00611CB1 call [0x00922E0C]
    c.ecx = R32(0x921F04u);  // 00611CB7 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x960u);  // 00611CBD mov edx, [ecx+0x960]
    Push(c, 0x0u);  // 00611CC3 push 0x00
    Push(c, c.edx);  // 00611CC5 push edx
    CallAt(c, R32(0x922E0Cu), 0x00611CCC);  // 00611CC6 call [0x00922E0C]
    c.eax = R32(0x921F04u);  // 00611CCC mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x8B8u);  // 00611CD1 mov ecx, [eax+0x8B8]
    Push(c, c.ecx);  // 00611CD7 push ecx
    CallAt(c, R32(0x922214u), 0x00611CDE);  // 00611CD8 call [0x00922214]
    c.esp = c.esp + 0x34u;  // 00611CDE add esp, 0x34
    if (c.eax == 0) goto loc_00611D2B;  // 00611CE3 jz 0x00611D2B
    c.edx = R32(0x921F04u);  // 00611CE5 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 00611CEB mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 00611CF1 push eax
    CallAt(c, R32(0x922210u), 0x00611CF8);  // 00611CF2 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00611CF8 add esp, 0x04
    if (c.eax == 0) goto loc_00611D2B;  // 00611CFD jz 0x00611D2B
    c.eax = R32(0x921F04u);  // 00611CFF mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x8B8u);  // 00611D04 mov ecx, [eax+0x8B8]
    Push(c, 0x0u);  // 00611D0A push 0x00
    Push(c, c.ecx);  // 00611D0C push ecx
    CallAt(c, R32(0x922E0Cu), 0x00611D13);  // 00611D0D call [0x00922E0C]
    c.edx = R32(0x921F04u);  // 00611D13 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 00611D19 mov eax, [edx+0x8B8]
    Push(c, 0x0u);  // 00611D1F push 0x00
    Push(c, c.eax);  // 00611D21 push eax
    CallAt(c, R32(0x922D14u), 0x00611D28);  // 00611D22 call [0x00922D14]
    c.esp = c.esp + 0x10u;  // 00611D28 add esp, 0x10
loc_00611D2B:
    return Ret(c);  // 00611D2B ret
}

// BroLvl_pianlupo_DestroyLevelHud (00612000): calls the script interface's GScr_HudDestroy
void BroLvl_pianlupo_DestroyLevelHud(X86Context& c) {
    c.eax = R32(0x921F04u);  // 00612000 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x9A4u);  // 00612005 mov ecx, [eax+0x9A4]
    c.eax = c.eax + 0x9A4u;  // 0061200B add eax, 0x9A4
    if (c.ecx != 0xFFFFFFFFu) {  // 00612013 jz 0x0061202E
        Push(c, c.eax);  // 00612015 push eax
        CallAt(c, R32(0x92291Cu), 0x0061201C);  // 00612016 call [0x0092291C]
        c.eax = R32(0x921F04u);  // 0061201C mov eax, [0x00921F04]
        c.esp = c.esp + 0x4u;  // 00612021 add esp, 0x04
        W32(c.eax + 0x9A4u, 0xFFFFFFFFu);  // 00612024 mov dword ptr [eax+0x9A4], 0xFFFFFFFF
    }
    return Ret(c);  // 0061202E ret
}

// BroLvl_pianlupo_DeleteEvent9Kkt (006120D0): calls the script interface's GScr_GetEntArray ("event9_kkt"), the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_pianlupo_DeleteEvent9Kkt(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006120D0 push 0xFFFFFFFF
    Push(c, 0x353FC8u);  // 006120D2 push 0x353FC8
    c.eax = R32(c.fs_base);  // 006120D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006120DD push eax
    W32(c.fs_base, c.esp);  // 006120DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006120E5 push ecx
    Push(c, c.esi);  // 006120E6 push esi
    Push(c, c.edi);  // 006120E7 push edi
    c.edi = 0x1u;  // 006120E8 mov edi, 0x01
    c.ecx = c.ecx;  // 006120ED lea ecx, [ecx]
loc_006120F0:
    Push(c, 0x80EFFCu);  // 006120F0 push 0x80EFFC
    c.ecx = c.esp + 0xCu;  // 006120F5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006120FE);  // 006120F9 call 0x0011EB50
    Push(c, c.edi);  // 006120FE push edi
    c.ecx = c.esp + 0xCu;  // 006120FF lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0x0u);  // 00612103 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EC30, 0x00612110);  // 0061210B call 0x0011EC30
    Push(c, 0x0u);  // 00612110 push 0x00
    Push(c, 0x0u);  // 00612112 push 0x00
    Push(c, 0x0u);  // 00612114 push 0x00
    c.eax = c.esp + 0x14u;  // 00612116 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0061211A push 0xD786B4C
    Push(c, c.eax);  // 0061211F push eax
    CallAt(c, R32(0x9221C4u), 0x00612126);  // 00612120 call [0x009221C4]
    c.esi = c.eax;  // 00612126 mov esi, eax
    Push(c, c.esi);  // 00612128 push esi
    CallAt(c, R32(0x922214u), 0x0061212F);  // 00612129 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 0061212F add esp, 0x18
    if (c.eax != 0) {  // 00612134 jz 0x00612140
        Push(c, c.esi);  // 00612136 push esi
        CallAt(c, R32(0x922540u), 0x0061213D);  // 00612137 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0061213D add esp, 0x04
    }
    c.ecx = c.esp + 0x8u;  // 00612140 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00612144 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00612151);  // 0061214C call 0x0011D640
    c.edi = c.edi + 1u;  // 00612151 inc edi
    if (int32_t(c.edi) < int32_t(0x3u)) goto loc_006120F0;  // 00612155 jl 0x006120F0
    c.ecx = R32(c.esp + 0xCu);  // 00612157 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0061215B pop edi
    c.esi = Pop(c);  // 0061215C pop esi
    W32(c.fs_base, c.ecx);  // 0061215D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00612164 add esp, 0x10
    return Ret(c);  // 00612167 ret
}

// ScrField_hc17829fb_IsDefined_PIANLUPO (00612390): calls ScrIface_Jump9E8, ScriptKeyTable_Find
void ScrField_hc17829fb_IsDefined_PIANLUPO(X86Context& c) {
    Push(c, c.edi);  // 00612390 push edi
    c.edi = R32(c.esp + 0x8u);  // 00612391 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00612395 push edi
    CallAt(c, R32(0x922214u), 0x0061239C);  // 00612396 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0061239C add esp, 0x04
    if (c.eax != 0) {  // 006123A1 jz 0x006123B0
        Push(c, c.edi);  // 006123A3 push edi
        CallAt(c, 0x0011DB20, 0x006123A9);  // 006123A4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006123A9 add esp, 0x04
        if (c.eax != 0) goto loc_006123B7;  // 006123AE jnz 0x006123B7
    }
    W8(c.esi, uint8_t(0x0u));  // 006123B0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 006123B3 mov eax, esi
    c.edi = Pop(c);  // 006123B5 pop edi
    return Ret(c);  // 006123B6 ret
loc_006123B7:
    Push(c, 0xC17829FBu);  // 006123B7 push 0xC17829FB
    c.ecx = c.eax;  // 006123BC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x006123C3);  // 006123BE call 0x0011DB70
    if (c.eax != 0) {  // 006123C5 jz 0x006123D7
        c.eax = R32(c.eax);  // 006123C7 mov eax, [eax]
        SetLow8(c.eax, (c.eax != 0xFEFEFEFEu) ? 1u : 0u);  // 006123CE setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006123D1 mov byte ptr [esi], al
        c.eax = c.esi;  // 006123D3 mov eax, esi
        c.edi = Pop(c);  // 006123D5 pop edi
        return Ret(c);  // 006123D6 ret
    }
    c.eax = 0u;  // 006123D7 xor eax, eax
    SetLow8(c.eax, (c.eax != 0xFEFEFEFEu) ? 1u : 0u);  // 006123DE setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 006123E1 mov byte ptr [esi], al
    c.eax = c.esi;  // 006123E3 mov eax, esi
    c.edi = Pop(c);  // 006123E5 pop edi
    return Ret(c);  // 006123E6 ret
}

// BroLvl_pianlupo_DeleteLevelEnts (00613110): calls the script interface's GScr_Delete (2 times), a tail jump to the script interface's GScr_Delete
void BroLvl_pianlupo_DeleteLevelEnts(X86Context& c) {
    c.eax = R32(0x921F04u);  // 00613110 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x948u);  // 00613115 mov ecx, [eax+0x948]
    Push(c, c.ecx);  // 0061311B push ecx
    CallAt(c, R32(0x922214u), 0x00613122);  // 0061311C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00613122 add esp, 0x04
    if (c.eax != 0) {  // 00613127 jz 0x0061313F
        c.edx = R32(0x921F04u);  // 00613129 mov edx, [0x00921F04]
        c.eax = R32(c.edx + 0x948u);  // 0061312F mov eax, [edx+0x948]
        Push(c, c.eax);  // 00613135 push eax
        CallAt(c, R32(0x922540u), 0x0061313C);  // 00613136 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0061313C add esp, 0x04
    }
    c.ecx = R32(0x921F04u);  // 0061313F mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x990u);  // 00613145 mov edx, [ecx+0x990]
    Push(c, c.edx);  // 0061314B push edx
    CallAt(c, R32(0x922214u), 0x00613152);  // 0061314C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00613152 add esp, 0x04
    if (c.eax != 0) {  // 00613157 jz 0x00613184
        c.eax = R32(0x921F04u);  // 00613159 mov eax, [0x00921F04]
        c.ecx = R32(c.eax + 0x990u);  // 0061315E mov ecx, [eax+0x990]
        Push(c, c.ecx);  // 00613164 push ecx
        CallAt(c, R32(0x922540u), 0x0061316B);  // 00613165 call [0x00922540]
        c.edx = R32(0x921F04u);  // 0061316B mov edx, [0x00921F04]
        c.eax = R32(c.edx + 0x988u);  // 00613171 mov eax, [edx+0x988]
        c.esp = c.esp + 0x4u;  // 00613177 add esp, 0x04
        W32(c.esp + 0x4u, c.eax);  // 0061317A mov [esp+0x04], eax
        return Jump(c, R32(0x922540u));  // 0061317E jmp [0x00922540]
    }
    return Ret(c);  // 00613184 ret
}

// Bro_pianlupo__event6_end_mortar_line (006145B0): calls the script interface's GScr_GetEntArray ("ev6_mortar_line_trig_end"), Scr_HashName ("piano_lupo::event6_end_mortar_line"), the script interface's GScr_GetEntVar, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_mortar_line_trig_end"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Bro_pianlupo__event6_end_mortar_line(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006145B0 push 0xFFFFFFFF
    Push(c, 0x3541B2u);  // 006145B2 push 0x3541B2
    c.eax = R32(c.fs_base);  // 006145B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006145BD push eax
    W32(c.fs_base, c.esp);  // 006145BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006145C5 sub esp, 0x0C
    Push(c, c.esi);  // 006145C8 push esi
    Push(c, 0x80F31Cu);  // 006145C9 push 0x80F31C
    c.ecx = c.esp + 0x8u;  // 006145CE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006145D7);  // 006145D2 call 0x0011EB50
    Push(c, 0x0u);  // 006145D7 push 0x00
    Push(c, 0x0u);  // 006145D9 push 0x00
    Push(c, 0x0u);  // 006145DB push 0x00
    c.eax = c.esp + 0x10u;  // 006145DD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006145E1 push 0xD786B4C
    Push(c, c.eax);  // 006145E6 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006145E7 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006145F5);  // 006145EF call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 006145F5 lea ecx, [esp+0x20]
    Push(c, 0x80F2F8u);  // 006145F9 push 0x80F2F8
    Push(c, c.ecx);  // 006145FE push ecx
    c.esi = c.eax;  // 006145FF mov esi, eax
    CallAt(c, 0x0011D890, 0x00614606);  // 00614601 call 0x0011D890
    c.eax = R32(c.eax);  // 00614606 mov eax, [eax]
    Push(c, c.eax);  // 00614608 push eax
    Push(c, 0xE2A210CFu);  // 00614609 push 0xE2A210CF
    Push(c, c.esi);  // 0061460E push esi
    CallAt(c, R32(0x9221C0u), 0x00614615);  // 0061460F call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00614615 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 00614618 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0061461C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00614629);  // 00614624 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00614629 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00614630 jz 0x00614637
        c.eax = c.eax + 0x4u;  // 00614632 add eax, 0x04
        goto loc_00614639;  // 00614635 jmp 0x00614639
    }
    c.eax = 0u;  // 00614637 xor eax, eax
loc_00614639:
    c.esi = R32(c.eax);  // 00614639 mov esi, [eax]
    Push(c, 0xCu);  // 0061463B push 0x0C
    CallAt(c, R32(0x922928u), 0x00614643);  // 0061463D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00614643 add esp, 0x04
    if (c.eax != 0) {  // 00614648 jz 0x0061465C
        W32(c.eax, 0x7F5BA0u);  // 0061464A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x603E10u);  // 00614650 mov dword ptr [eax+0x04], 0x603E10
        W32(c.eax + 0x8u, c.esi);  // 00614657 mov [eax+0x08], esi
        goto loc_0061465E;  // 0061465A jmp 0x0061465E
    }
    c.eax = 0u;  // 0061465C xor eax, eax
loc_0061465E:
    Push(c, 0x0u);  // 0061465E push 0x00
    Push(c, c.eax);  // 00614660 push eax
    Push(c, c.esi);  // 00614661 push esi
    Push(c, 0x0u);  // 00614662 push 0x00
    Push(c, 0x0u);  // 00614664 push 0x00
    Push(c, 0x0u);  // 00614666 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061466E);  // 00614668 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0061466E add esp, 0x18
    Push(c, 0x80F31Cu);  // 00614671 push 0x80F31C
    c.ecx = c.esp + 0xCu;  // 00614676 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0061467F);  // 0061467A call 0x0011EB50
    Push(c, 0x0u);  // 0061467F push 0x00
    Push(c, 0x0u);  // 00614681 push 0x00
    Push(c, 0x0u);  // 00614683 push 0x00
    c.edx = c.esp + 0x14u;  // 00614685 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00614689 push 0xD786B4C
    Push(c, c.edx);  // 0061468E push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 0061468F mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0061469D);  // 00614697 call [0x009221C4]
    Push(c, 0xCu);  // 0061469D push 0x0C
    c.esi = c.eax;  // 0061469F mov esi, eax
    CallAt(c, R32(0x922928u), 0x006146A7);  // 006146A1 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 006146A7 add esp, 0x18
    if (c.eax != 0) {  // 006146AC jz 0x006146C0
        W32(c.eax, 0x7F5BA0u);  // 006146AE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 006146B4 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 006146BB mov [eax+0x08], esi
        goto loc_006146C2;  // 006146BE jmp 0x006146C2
    }
    c.eax = 0u;  // 006146C0 xor eax, eax
loc_006146C2:
    Push(c, 0x0u);  // 006146C2 push 0x00
    Push(c, c.eax);  // 006146C4 push eax
    Push(c, c.esi);  // 006146C5 push esi
    Push(c, 0x0u);  // 006146C6 push 0x00
    Push(c, 0x0u);  // 006146C8 push 0x00
    Push(c, 0x0u);  // 006146CA push 0x00
    CallAt(c, R32(0x92216Cu), 0x006146D2);  // 006146CC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006146D2 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 006146D5 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006146D9 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006146E6);  // 006146E1 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006146E6 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 006146EA pop esi
    W32(c.fs_base, c.ecx);  // 006146EB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 006146F2 add esp, 0x18
    return Ret(c);  // 006146F5 ret
}

// Bro_pianlupo__event5_dia_29 (00618F70): calls the script interface's GScr_GetEntArray ("ev5_dia_29"), Scr_HashName ("piano_lupo::event5_dia_29"), the script interface's GScr_GetEntVar, the script interface's GScr_PlaySoundWithNotify ("PIA_E05L29_HAW_ComeOnWere"), the script interface's GScr_GetEntArray ("ev5_dia_29"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Bro_pianlupo__event5_dia_29(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00618F70 push 0xFFFFFFFF
    Push(c, 0x354742u);  // 00618F72 push 0x354742
    c.eax = R32(c.fs_base);  // 00618F77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00618F7D push eax
    W32(c.fs_base, c.esp);  // 00618F7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00618F85 sub esp, 0x0C
    Push(c, c.esi);  // 00618F88 push esi
    Push(c, 0x80F8E8u);  // 00618F89 push 0x80F8E8
    c.ecx = c.esp + 0x8u;  // 00618F8E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00618F97);  // 00618F92 call 0x0011EB50
    Push(c, 0x0u);  // 00618F97 push 0x00
    Push(c, 0x0u);  // 00618F99 push 0x00
    Push(c, 0x0u);  // 00618F9B push 0x00
    c.eax = c.esp + 0x10u;  // 00618F9D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00618FA1 push 0xD786B4C
    Push(c, c.eax);  // 00618FA6 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00618FA7 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00618FB5);  // 00618FAF call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 00618FB5 lea ecx, [esp+0x20]
    Push(c, 0x80F8CCu);  // 00618FB9 push 0x80F8CC
    Push(c, c.ecx);  // 00618FBE push ecx
    c.esi = c.eax;  // 00618FBF mov esi, eax
    CallAt(c, 0x0011D890, 0x00618FC6);  // 00618FC1 call 0x0011D890
    c.eax = R32(c.eax);  // 00618FC6 mov eax, [eax]
    Push(c, c.eax);  // 00618FC8 push eax
    Push(c, 0xE2A210CFu);  // 00618FC9 push 0xE2A210CF
    Push(c, c.esi);  // 00618FCE push esi
    CallAt(c, R32(0x9221C0u), 0x00618FD5);  // 00618FCF call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00618FD5 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 00618FD8 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00618FDC mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00618FE9);  // 00618FE4 call 0x0011D640
    Push(c, 0x80F8B0u);  // 00618FE9 push 0x80F8B0
    c.ecx = c.esp + 0x8u;  // 00618FEE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00618FF7);  // 00618FF2 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00618FF7 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 00618FFD mov eax, [edx+0x880]
    Push(c, 0x0u);  // 00619003 push 0x00
    Push(c, 0x0u);  // 00619005 push 0x00
    c.ecx = c.esp + 0xCu;  // 00619007 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0061900B push ecx
    Push(c, c.eax);  // 0061900C push eax
    W32(c.esp + 0x28u, 0x1u);  // 0061900D mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x92220Cu), 0x0061901B);  // 00619015 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0061901B add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0061901E lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00619022 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061902F);  // 0061902A call 0x0011D640
    Push(c, 0x80F8E8u);  // 0061902F push 0x80F8E8
    c.ecx = c.esp + 0xCu;  // 00619034 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0061903D);  // 00619038 call 0x0011EB50
    Push(c, 0x0u);  // 0061903D push 0x00
    Push(c, 0x0u);  // 0061903F push 0x00
    Push(c, 0x0u);  // 00619041 push 0x00
    c.edx = c.esp + 0x14u;  // 00619043 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00619047 push 0xD786B4C
    Push(c, c.edx);  // 0061904C push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 0061904D mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0061905B);  // 00619055 call [0x009221C4]
    Push(c, 0xCu);  // 0061905B push 0x0C
    c.esi = c.eax;  // 0061905D mov esi, eax
    CallAt(c, R32(0x922928u), 0x00619065);  // 0061905F call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00619065 add esp, 0x18
    if (c.eax != 0) {  // 0061906A jz 0x0061907E
        W32(c.eax, 0x7F5BA0u);  // 0061906C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 00619072 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 00619079 mov [eax+0x08], esi
        goto loc_00619080;  // 0061907C jmp 0x00619080
    }
    c.eax = 0u;  // 0061907E xor eax, eax
loc_00619080:
    Push(c, 0x0u);  // 00619080 push 0x00
    Push(c, c.eax);  // 00619082 push eax
    Push(c, c.esi);  // 00619083 push esi
    Push(c, 0x0u);  // 00619084 push 0x00
    Push(c, 0x0u);  // 00619086 push 0x00
    Push(c, 0x0u);  // 00619088 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00619090);  // 0061908A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00619090 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 00619093 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00619097 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006190A4);  // 0061909F call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006190A4 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 006190A8 pop esi
    W32(c.fs_base, c.ecx);  // 006190A9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 006190B0 add esp, 0x18
    return Ret(c);  // 006190B3 ret
}

// BroLvl_pianlupo_SetGoalPosLoopTail (0061BD7D): calls DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (6 times); in an SEH frame, its script strings released
void BroLvl_pianlupo_SetGoalPosLoopTail(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx;  // 0061BD7D lea ecx, [ecx]
loc_0061BD80:
    c.eax = R32(c.esp + 0x30u);  // 0061BD80 mov eax, [esp+0x30]
    c.ebx = c.esi - 0x1u;  // 0061BD84 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 0061BD89 jnb 0x0061BD94
        c.ecx = R32(c.esp + 0x28u);  // 0061BD8B mov ecx, [esp+0x28]
        c.edi = c.ecx + c.ebp * 1;  // 0061BD8F lea edi, [ecx+ebp*1]
        goto loc_0061BDA9;  // 0061BD92 jmp 0x0061BDA9
    }
    c.edx = c.esi + 0x3u;  // 0061BD94 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0061BD97 push edx
    Push(c, c.esi);  // 0061BD98 push esi
    c.ecx = c.esp + 0x30u;  // 0061BD99 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0061BDA2);  // 0061BD9D call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0061BDA2 mov eax, [esp+0x28]
    c.edi = c.eax + c.ebp * 1;  // 0061BDA6 lea edi, [eax+ebp*1]
loc_0061BDA9:
    c.ecx = c.esp + 0x10u;  // 0061BDA9 lea ecx, [esp+0x10]
    c.eax = c.edi;  // 0061BDAD mov eax, edi
    c.eax = R32(c.eax);  // 0061BDAF mov eax, [eax]
    Push(c, c.ecx);  // 0061BDB1 push ecx
    Push(c, c.eax);  // 0061BDB2 push eax
    CallAt(c, R32(0x922688u), 0x0061BDB9);  // 0061BDB3 call [0x00922688]
    c.eax = R32(c.esp + 0x38u);  // 0061BDB9 mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 0061BDBD add esp, 0x08
    if (c.ebx >= c.eax) {  // 0061BDC2 jb 0x0061BDD9
        c.edx = c.esi + 0x3u;  // 0061BDC4 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0061BDC7 push edx
        Push(c, c.esi);  // 0061BDC8 push esi
        c.ecx = c.esp + 0x30u;  // 0061BDC9 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0061BDD2);  // 0061BDCD call 0x00015A90
        c.eax = R32(c.esp + 0x28u);  // 0061BDD2 mov eax, [esp+0x28]
        c.edi = c.eax + c.ebp * 1;  // 0061BDD6 lea edi, [eax+ebp*1]
    }
    c.edi = R32(c.edi);  // 0061BDD9 mov edi, [edi]
    Push(c, 0xCu);  // 0061BDDB push 0x0C
    CallAt(c, R32(0x922928u), 0x0061BDE3);  // 0061BDDD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0061BDE3 add esp, 0x04
    if (c.eax != 0) {  // 0061BDE8 jz 0x0061BDFC
        W32(c.eax, 0x7F5BA0u);  // 0061BDEA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60AF70u);  // 0061BDF0 mov dword ptr [eax+0x04], 0x60AF70
        W32(c.eax + 0x8u, c.edi);  // 0061BDF7 mov [eax+0x08], edi
        goto loc_0061BDFE;  // 0061BDFA jmp 0x0061BDFE
    }
    c.eax = 0u;  // 0061BDFC xor eax, eax
loc_0061BDFE:
    Push(c, 0x0u);  // 0061BDFE push 0x00
    Push(c, c.eax);  // 0061BE00 push eax
    Push(c, c.edi);  // 0061BE01 push edi
    Push(c, 0x0u);  // 0061BE02 push 0x00
    Push(c, 0x0u);  // 0061BE04 push 0x00
    Push(c, 0x0u);  // 0061BE06 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061BE0E);  // 0061BE08 call [0x0092216C]
    c.edx = R32(c.esp + 0x48u);  // 0061BE0E mov edx, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 0061BE12 add esp, 0x18
    c.esi = c.esi + 1u;  // 0061BE15 inc esi
    c.eax = 0u;  // 0061BE16 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0061BE18 add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 0061BE1B lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 0061BE20 setl al
    if (c.eax != 0) goto loc_0061BD80;  // 0061BE25 jnz 0x0061BD80
    c.eax = R32(c.esp + 0x28u);  // 0061BE2B mov eax, [esp+0x28]
    ua = c.eax;
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 0061BE31 mov byte ptr [esp+0x78], 0x05
    if (ua != 0) {  // 0061BE36 jz 0x0061BE41
        Push(c, c.eax);  // 0061BE38 push eax
        CallAt(c, 0x002F5E10, 0x0061BE3E);  // 0061BE39 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061BE3E add esp, 0x04
    }
    c.eax = R32(c.esp + 0x4Cu);  // 0061BE41 mov eax, [esp+0x4C]
    ua = c.eax;
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 0061BE47 mov byte ptr [esp+0x78], 0x04
    if (ua != 0) {  // 0061BE4C jz 0x0061BE57
        Push(c, c.eax);  // 0061BE4E push eax
        CallAt(c, 0x002F5E10, 0x0061BE54);  // 0061BE4F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061BE54 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x34u);  // 0061BE57 mov eax, [esp+0x34]
    ua = c.eax;
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 0061BE5D mov byte ptr [esp+0x78], 0x03
    if (ua != 0) {  // 0061BE62 jz 0x0061BE6D
        Push(c, c.eax);  // 0061BE64 push eax
        CallAt(c, 0x002F5E10, 0x0061BE6A);  // 0061BE65 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061BE6A add esp, 0x04
    }
    c.eax = R32(c.esp + 0x58u);  // 0061BE6D mov eax, [esp+0x58]
    ua = c.eax;
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 0061BE73 mov byte ptr [esp+0x78], 0x02
    if (ua != 0) {  // 0061BE78 jz 0x0061BE83
        Push(c, c.eax);  // 0061BE7A push eax
        CallAt(c, 0x002F5E10, 0x0061BE80);  // 0061BE7B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061BE80 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x40u);  // 0061BE83 mov eax, [esp+0x40]
    ua = c.eax;
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0061BE89 mov byte ptr [esp+0x78], 0x01
    if (ua != 0) {  // 0061BE8E jz 0x0061BE99
        Push(c, c.eax);  // 0061BE90 push eax
        CallAt(c, 0x002F5E10, 0x0061BE96);  // 0061BE91 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061BE96 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x64u);  // 0061BE99 mov eax, [esp+0x64]
    ua = c.eax;
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 0061BE9F mov dword ptr [esp+0x78], 0xFFFFFFFF
    if (ua != 0) {  // 0061BEA7 jz 0x0061BEB2
        Push(c, c.eax);  // 0061BEA9 push eax
        CallAt(c, 0x002F5E10, 0x0061BEAF);  // 0061BEAA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061BEAF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x70u);  // 0061BEB2 mov ecx, [esp+0x70]
    c.edi = Pop(c);  // 0061BEB6 pop edi
    c.esi = Pop(c);  // 0061BEB7 pop esi
    c.ebp = Pop(c);  // 0061BEB8 pop ebp
    W32(c.fs_base, c.ecx);  // 0061BEB9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0061BEC0 pop ebx
    c.esp = c.esp + 0x6Cu;  // 0061BEC1 add esp, 0x6C
    return Ret(c);  // 0061BEC4 ret
}

// Bro_pianlupo__event3_gate_closer1 (0061CFA0): calls the script interface's GScr_GetEntArray ("ev3_first_gate_closer"), Scr_HashName ("piano_lupo::event3_gate_closer1"), the script interface's GScr_GetEntVar, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("ev3_fence1"), the script interface's Ent_RotateYaw, the script interface's GScr_GetEntArray ("ev3_first_gate_closer"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Bro_pianlupo__event3_gate_closer1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0061CFA0 push 0xFFFFFFFF
    Push(c, 0x354B14u);  // 0061CFA2 push 0x354B14
    c.eax = R32(c.fs_base);  // 0061CFA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061CFAD push eax
    W32(c.fs_base, c.esp);  // 0061CFAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0061CFB5 sub esp, 0x0C
    Push(c, c.esi);  // 0061CFB8 push esi
    Push(c, 0x8101ACu);  // 0061CFB9 push 0x8101AC
    c.ecx = c.esp + 0x8u;  // 0061CFBE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0061CFC7);  // 0061CFC2 call 0x0011EB50
    Push(c, 0x0u);  // 0061CFC7 push 0x00
    Push(c, 0x0u);  // 0061CFC9 push 0x00
    Push(c, 0x0u);  // 0061CFCB push 0x00
    c.eax = c.esp + 0x10u;  // 0061CFCD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0061CFD1 push 0xD786B4C
    Push(c, c.eax);  // 0061CFD6 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0061CFD7 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0061CFE5);  // 0061CFDF call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 0061CFE5 lea ecx, [esp+0x20]
    Push(c, 0x81018Cu);  // 0061CFE9 push 0x81018C
    Push(c, c.ecx);  // 0061CFEE push ecx
    c.esi = c.eax;  // 0061CFEF mov esi, eax
    CallAt(c, 0x0011D890, 0x0061CFF6);  // 0061CFF1 call 0x0011D890
    c.eax = R32(c.eax);  // 0061CFF6 mov eax, [eax]
    Push(c, c.eax);  // 0061CFF8 push eax
    Push(c, 0xE2A210CFu);  // 0061CFF9 push 0xE2A210CF
    Push(c, c.esi);  // 0061CFFE push esi
    CallAt(c, R32(0x9221C0u), 0x0061D005);  // 0061CFFF call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 0061D005 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 0061D008 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0061D00C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061D019);  // 0061D014 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0061D019 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0061D020 jz 0x0061D027
        c.eax = c.eax + 0x4u;  // 0061D022 add eax, 0x04
        goto loc_0061D029;  // 0061D025 jmp 0x0061D029
    }
    c.eax = 0u;  // 0061D027 xor eax, eax
loc_0061D029:
    c.esi = R32(c.eax);  // 0061D029 mov esi, [eax]
    Push(c, 0xCu);  // 0061D02B push 0x0C
    CallAt(c, R32(0x922928u), 0x0061D033);  // 0061D02D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0061D033 add esp, 0x04
    if (c.eax != 0) {  // 0061D038 jz 0x0061D04C
        W32(c.eax, 0x7F5BA0u);  // 0061D03A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x613110u);  // 0061D040 mov dword ptr [eax+0x04], 0x613110
        W32(c.eax + 0x8u, c.esi);  // 0061D047 mov [eax+0x08], esi
        goto loc_0061D04E;  // 0061D04A jmp 0x0061D04E
    }
    c.eax = 0u;  // 0061D04C xor eax, eax
loc_0061D04E:
    Push(c, 0x0u);  // 0061D04E push 0x00
    Push(c, c.eax);  // 0061D050 push eax
    Push(c, c.esi);  // 0061D051 push esi
    Push(c, 0x0u);  // 0061D052 push 0x00
    Push(c, 0x0u);  // 0061D054 push 0x00
    Push(c, 0x0u);  // 0061D056 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061D05E);  // 0061D058 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0061D05E mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0061D063 add esp, 0x18
    if (c.eax != 0) {  // 0061D068 jz 0x0061D06F
        c.eax = c.eax + 0x4u;  // 0061D06A add eax, 0x04
        goto loc_0061D071;  // 0061D06D jmp 0x0061D071
    }
    c.eax = 0u;  // 0061D06F xor eax, eax
loc_0061D071:
    c.eax = R32(c.eax);  // 0061D071 mov eax, [eax]
    Push(c, 0xB2C71186u);  // 0061D073 push 0xB2C71186
    Push(c, c.eax);  // 0061D078 push eax
    CallAt(c, R32(0x9221A4u), 0x0061D07F);  // 0061D079 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0061D07F add esp, 0x08
    Push(c, 0x80E6FCu);  // 0061D082 push 0x80E6FC
    c.ecx = c.esp + 0x8u;  // 0061D087 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0061D090);  // 0061D08B call 0x0011EB50
    Push(c, 0x0u);  // 0061D090 push 0x00
    Push(c, 0x0u);  // 0061D092 push 0x00
    Push(c, 0x0u);  // 0061D094 push 0x00
    c.edx = c.esp + 0x10u;  // 0061D096 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0061D09A push 0xD786B4C
    Push(c, c.edx);  // 0061D09F push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 0061D0A0 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0061D0AE);  // 0061D0A8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0061D0AE add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0061D0B1 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0061D0B5 mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0061D0B7 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061D0C4);  // 0061D0BF call 0x0011D640
    Push(c, 0x0u);  // 0061D0C4 push 0x00
    Push(c, 0x0u);  // 0061D0C6 push 0x00
    Push(c, 0x40000000u);  // 0061D0C8 push 0x40000000
    Push(c, 0xC2B40000u);  // 0061D0CD push 0xC2B40000
    Push(c, c.esi);  // 0061D0D2 push esi
    CallAt(c, R32(0x9227B0u), 0x0061D0D9);  // 0061D0D3 call [0x009227B0]
    c.esp = c.esp + 0x14u;  // 0061D0D9 add esp, 0x14
    Push(c, 0x8101ACu);  // 0061D0DC push 0x8101AC
    c.ecx = c.esp + 0xCu;  // 0061D0E1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0061D0EA);  // 0061D0E5 call 0x0011EB50
    Push(c, 0x0u);  // 0061D0EA push 0x00
    Push(c, 0x0u);  // 0061D0EC push 0x00
    Push(c, 0x0u);  // 0061D0EE push 0x00
    c.eax = c.esp + 0x14u;  // 0061D0F0 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0061D0F4 push 0xD786B4C
    Push(c, c.eax);  // 0061D0F9 push eax
    W32(c.esp + 0x2Cu, 0x2u);  // 0061D0FA mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0061D108);  // 0061D102 call [0x009221C4]
    Push(c, 0xCu);  // 0061D108 push 0x0C
    c.esi = c.eax;  // 0061D10A mov esi, eax
    CallAt(c, R32(0x922928u), 0x0061D112);  // 0061D10C call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0061D112 add esp, 0x18
    if (c.eax != 0) {  // 0061D117 jz 0x0061D12B
        W32(c.eax, 0x7F5BA0u);  // 0061D119 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0061D11F mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 0061D126 mov [eax+0x08], esi
        goto loc_0061D12D;  // 0061D129 jmp 0x0061D12D
    }
    c.eax = 0u;  // 0061D12B xor eax, eax
loc_0061D12D:
    Push(c, 0x0u);  // 0061D12D push 0x00
    Push(c, c.eax);  // 0061D12F push eax
    Push(c, c.esi);  // 0061D130 push esi
    Push(c, 0x0u);  // 0061D131 push 0x00
    Push(c, 0x0u);  // 0061D133 push 0x00
    Push(c, 0x0u);  // 0061D135 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061D13D);  // 0061D137 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0061D13D add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0061D140 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0061D144 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061D151);  // 0061D14C call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0061D151 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 0061D155 pop esi
    W32(c.fs_base, c.ecx);  // 0061D156 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0061D15D add esp, 0x18
    return Ret(c);  // 0061D160 ret
}

// Bro_pianlupo__event3_begin (0061EBC0): calls the script interface's GScr_GetEntArray ("ev3_start_trig"), Scr_HashName ("piano_lupo::event3_begin"), the script interface's GScr_GetEntVar, the script interface's GScr_SetCvar ("r_zfar"), BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("ev3_start_trig"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Bro_pianlupo__event3_begin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0061EBC0 push 0xFFFFFFFF
    Push(c, 0x354C26u);  // 0061EBC2 push 0x354C26
    c.eax = R32(c.fs_base);  // 0061EBC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061EBCD push eax
    W32(c.fs_base, c.esp);  // 0061EBCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0061EBD5 sub esp, 0x0C
    Push(c, c.esi);  // 0061EBD8 push esi
    Push(c, 0x810160u);  // 0061EBD9 push 0x810160
    c.ecx = c.esp + 0x8u;  // 0061EBDE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0061EBE7);  // 0061EBE2 call 0x0011EB50
    Push(c, 0x0u);  // 0061EBE7 push 0x00
    Push(c, 0x0u);  // 0061EBE9 push 0x00
    Push(c, 0x0u);  // 0061EBEB push 0x00
    c.eax = c.esp + 0x10u;  // 0061EBED lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0061EBF1 push 0xD786B4C
    Push(c, c.eax);  // 0061EBF6 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0061EBF7 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0061EC05);  // 0061EBFF call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 0061EC05 lea ecx, [esp+0x20]
    Push(c, 0x810248u);  // 0061EC09 push 0x810248
    Push(c, c.ecx);  // 0061EC0E push ecx
    c.esi = c.eax;  // 0061EC0F mov esi, eax
    CallAt(c, 0x0011D890, 0x0061EC16);  // 0061EC11 call 0x0011D890
    c.eax = R32(c.eax);  // 0061EC16 mov eax, [eax]
    Push(c, c.eax);  // 0061EC18 push eax
    Push(c, 0xE2A210CFu);  // 0061EC19 push 0xE2A210CF
    Push(c, c.esi);  // 0061EC1E push esi
    CallAt(c, R32(0x9221C0u), 0x0061EC25);  // 0061EC1F call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 0061EC25 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 0061EC28 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0061EC2C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061EC39);  // 0061EC34 call 0x0011D640
    Push(c, 0x83C354u);  // 0061EC39 push 0x83C354
    Push(c, 0x83C34Cu);  // 0061EC3E push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x0061EC49);  // 0061EC43 call [0x009222E4]
    c.esp = c.esp + 0x4u;  // 0061EC49 add esp, 0x04
    c.ecx = c.esp;  // 0061EC4C mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0061EC4E mov [esp+0x10], esp
    Push(c, 0x82E058u);  // 0061EC52 push 0x82E058
    CallAt(c, 0x0011EB50, 0x0061EC5C);  // 0061EC57 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0061EC5C lea edx, [esp+0x10]
    Push(c, c.edx);  // 0061EC60 push edx
    CallAt(c, 0x001AA3B0, 0x0061EC66);  // 0061EC61 call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 0061EC66 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 0061EC6C mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 0061EC72 push eax
    Push(c, c.ecx);  // 0061EC73 push ecx
    CallAt(c, R32(0x922618u), 0x0061EC7A);  // 0061EC74 call [0x00922618]
    c.esp = c.esp + 0x10u;  // 0061EC7A add esp, 0x10
    Push(c, 0x810160u);  // 0061EC7D push 0x810160
    c.ecx = c.esp + 0xCu;  // 0061EC82 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0061EC8B);  // 0061EC86 call 0x0011EB50
    Push(c, 0x0u);  // 0061EC8B push 0x00
    Push(c, 0x0u);  // 0061EC8D push 0x00
    Push(c, 0x0u);  // 0061EC8F push 0x00
    c.edx = c.esp + 0x14u;  // 0061EC91 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0061EC95 push 0xD786B4C
    Push(c, c.edx);  // 0061EC9A push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 0061EC9B mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0061ECA9);  // 0061ECA3 call [0x009221C4]
    Push(c, 0xCu);  // 0061ECA9 push 0x0C
    c.esi = c.eax;  // 0061ECAB mov esi, eax
    CallAt(c, R32(0x922928u), 0x0061ECB3);  // 0061ECAD call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0061ECB3 add esp, 0x18
    if (c.eax != 0) {  // 0061ECB8 jz 0x0061ECCC
        W32(c.eax, 0x7F5BA0u);  // 0061ECBA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0061ECC0 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 0061ECC7 mov [eax+0x08], esi
        goto loc_0061ECCE;  // 0061ECCA jmp 0x0061ECCE
    }
    c.eax = 0u;  // 0061ECCC xor eax, eax
loc_0061ECCE:
    Push(c, 0x0u);  // 0061ECCE push 0x00
    Push(c, c.eax);  // 0061ECD0 push eax
    Push(c, c.esi);  // 0061ECD1 push esi
    Push(c, 0x0u);  // 0061ECD2 push 0x00
    Push(c, 0x0u);  // 0061ECD4 push 0x00
    Push(c, 0x0u);  // 0061ECD6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061ECDE);  // 0061ECD8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0061ECDE add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0061ECE1 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0061ECE5 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061ECF2);  // 0061ECED call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0061ECF2 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0061ECF6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0061ECFD pop esi
    c.esp = c.esp + 0x18u;  // 0061ECFE add esp, 0x18
    return Ret(c);  // 0061ED01 ret
}

// BroLvl_pianlupo_Ev4BridgeSpawnersGoal (0061F413): calls the script interface's Scr_QueueNotify, ScrIface_Call1CC ("targetname", "ev4_bridge_spawners_goal2"), the script interface's GScr_SetGoalPosFromNode, ScrObj_SetHandle_D14, the script interface's Ent_SetSightFlags, Scr_StartThreadFunctor1, the script interface's Ent_Set29C; in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev4BridgeSpawnersGoal(X86Context& c) {
    if (c.zf) goto loc_0061F41A;  // 0061F413 jz 0x0061F41A (the flags of the code before the entry)
    c.eax = c.eax + 0x4u;  // 0061F415 add eax, 0x04
    goto loc_0061F41C;  // 0061F418 jmp 0x0061F41C
loc_0061F41A:
    c.eax = 0u;  // 0061F41A xor eax, eax
loc_0061F41C:
    c.eax = R32(c.eax);  // 0061F41C mov eax, [eax]
    Push(c, 0xC47369F0u);  // 0061F41E push 0xC47369F0
    Push(c, c.eax);  // 0061F423 push eax
    CallAt(c, R32(0x9221A4u), 0x0061F42A);  // 0061F424 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0061F42A add esp, 0x08
    Push(c, 0x82DDA8u);  // 0061F42D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0061F432 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061F43B);  // 0061F436 call 0x0011EB50
    Push(c, 0x8102BCu);  // 0061F43B push 0x8102BC
    c.ecx = c.esp + 0x18u;  // 0061F440 lea ecx, [esp+0x18]
    W8(c.esp + 0x28u, uint8_t(0xDu));  // 0061F444 mov byte ptr [esp+0x28], 0x0D
    CallAt(c, 0x0011EB50, 0x0061F44E);  // 0061F449 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0061F44E lea edx, [esp+0x10]
    Push(c, c.edx);  // 0061F452 push edx
    c.eax = c.esp + 0x18u;  // 0061F453 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0061F457 push eax
    c.ecx = c.esp + 0x20u;  // 0061F458 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0061F45C push ecx
    W8(c.esp + 0x30u, uint8_t(0xEu));  // 0061F45D mov byte ptr [esp+0x30], 0x0E
    CallAt(c, 0x0011A310, 0x0061F467);  // 0061F462 call 0x0011A310
    Push(c, c.eax);  // 0061F467 push eax
    Push(c, c.esi);  // 0061F468 push esi
    CallAt(c, R32(0x922688u), 0x0061F46F);  // 0061F469 call [0x00922688]
    c.esp = c.esp + 0x14u;  // 0061F46F add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0061F472 lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0xDu));  // 0061F476 mov byte ptr [esp+0x24], 0x0D
    CallAt(c, 0x0011D640, 0x0061F480);  // 0061F47B call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0061F480 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0061F484 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0061F48D);  // 0061F488 call 0x0011D640
    c.edx = c.esp + 0x14u;  // 0061F48D lea edx, [esp+0x14]
    Push(c, c.edx);  // 0061F491 push edx
    goto loc_0061F5A0;  // 0061F492 jmp 0x0061F5A0
loc_0061F5A0:
    c.ecx = c.esp + 0x30u;  // 0061F5A0 lea ecx, [esp+0x30]
    W32(c.esp + 0x18u, c.ebx);  // 0061F5A4 mov [esp+0x18], ebx
    CallAt(c, 0x0011A200, 0x0061F5AD);  // 0061F5A8 call 0x0011A200
    Push(c, c.ebx);  // 0061F5AD push ebx
    Push(c, c.ebx);  // 0061F5AE push ebx
    Push(c, c.ebx);  // 0061F5AF push ebx
    Push(c, c.esi);  // 0061F5B0 push esi
    CallAt(c, R32(0x9223A0u), 0x0061F5B7);  // 0061F5B1 call [0x009223A0]
    c.esp = c.esp + 0xCu;  // 0061F5B7 add esp, 0x0C
    c.eax = c.esp;  // 0061F5BA mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0061F5BC mov [esp+0x30], esp
    Push(c, 0x6070B0u);  // 0061F5C0 push 0x6070B0
    Push(c, c.ebx);  // 0061F5C5 push ebx
    Push(c, c.ebx);  // 0061F5C6 push ebx
    Push(c, c.ebx);  // 0061F5C7 push ebx
    Push(c, c.ebx);  // 0061F5C8 push ebx
    W32(c.eax, c.esi);  // 0061F5C9 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0061F5D0);  // 0061F5CB call 0x0011A910
    Push(c, 0x1u);  // 0061F5D0 push 0x01
    Push(c, c.esi);  // 0061F5D2 push esi
    CallAt(c, R32(0x92255Cu), 0x0061F5D9);  // 0061F5D3 call [0x0092255C]
    c.esp = c.esp + 0x20u;  // 0061F5D9 add esp, 0x20
    c.ecx = c.esp + 0x30u;  // 0061F5DC lea ecx, [esp+0x30]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0061F5E0 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061F5ED);  // 0061F5E8 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0061F5ED mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0061F5F1 pop edi
    c.esi = Pop(c);  // 0061F5F2 pop esi
    c.ebp = Pop(c);  // 0061F5F3 pop ebp
    W32(c.fs_base, c.ecx);  // 0061F5F4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0061F5FB pop ebx
    c.esp = c.esp + 0x18u;  // 0061F5FC add esp, 0x18
    return Ret(c);  // 0061F5FF ret
}

// Bro_pianlupo__event4_player_attacks_convoy (0061F600): calls the script interface's GScr_GetEntArray ("ev4_dmg_trigger"), Scr_HashName ("piano_lupo::event4_player_attacks_convoy"), the script interface's GScr_GetEntVar, the script interface's GScr_GetEntArray ("ev4_dmg_trigger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Bro_pianlupo__event4_player_attacks_convoy(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0061F600 push 0xFFFFFFFF
    Push(c, 0x354CD2u);  // 0061F602 push 0x354CD2
    c.eax = R32(c.fs_base);  // 0061F607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061F60D push eax
    W32(c.fs_base, c.esp);  // 0061F60E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0061F615 sub esp, 0x0C
    Push(c, c.esi);  // 0061F618 push esi
    Push(c, 0x810330u);  // 0061F619 push 0x810330
    c.ecx = c.esp + 0x8u;  // 0061F61E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0061F627);  // 0061F622 call 0x0011EB50
    Push(c, 0x0u);  // 0061F627 push 0x00
    Push(c, 0x0u);  // 0061F629 push 0x00
    Push(c, 0x0u);  // 0061F62B push 0x00
    c.eax = c.esp + 0x10u;  // 0061F62D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0061F631 push 0xD786B4C
    Push(c, c.eax);  // 0061F636 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0061F637 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0061F645);  // 0061F63F call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 0061F645 lea ecx, [esp+0x20]
    Push(c, 0x810304u);  // 0061F649 push 0x810304
    Push(c, c.ecx);  // 0061F64E push ecx
    c.esi = c.eax;  // 0061F64F mov esi, eax
    CallAt(c, 0x0011D890, 0x0061F656);  // 0061F651 call 0x0011D890
    c.eax = R32(c.eax);  // 0061F656 mov eax, [eax]
    Push(c, c.eax);  // 0061F658 push eax
    Push(c, 0xE2A210CFu);  // 0061F659 push 0xE2A210CF
    Push(c, c.esi);  // 0061F65E push esi
    CallAt(c, R32(0x9221C0u), 0x0061F665);  // 0061F65F call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 0061F665 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 0061F668 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0061F66C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061F679);  // 0061F674 call 0x0011D640
    Push(c, 0x810330u);  // 0061F679 push 0x810330
    c.ecx = c.esp + 0xCu;  // 0061F67E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0061F687);  // 0061F682 call 0x0011EB50
    Push(c, 0x0u);  // 0061F687 push 0x00
    Push(c, 0x0u);  // 0061F689 push 0x00
    Push(c, 0x0u);  // 0061F68B push 0x00
    c.edx = c.esp + 0x14u;  // 0061F68D lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0061F691 push 0xD786B4C
    Push(c, c.edx);  // 0061F696 push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 0061F697 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0061F6A5);  // 0061F69F call [0x009221C4]
    Push(c, 0xCu);  // 0061F6A5 push 0x0C
    c.esi = c.eax;  // 0061F6A7 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0061F6AF);  // 0061F6A9 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0061F6AF add esp, 0x18
    if (c.eax != 0) {  // 0061F6B4 jz 0x0061F6C8
        W32(c.eax, 0x7F5BA0u);  // 0061F6B6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0061F6BC mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 0061F6C3 mov [eax+0x08], esi
        goto loc_0061F6CA;  // 0061F6C6 jmp 0x0061F6CA
    }
    c.eax = 0u;  // 0061F6C8 xor eax, eax
loc_0061F6CA:
    Push(c, 0x0u);  // 0061F6CA push 0x00
    Push(c, c.eax);  // 0061F6CC push eax
    Push(c, c.esi);  // 0061F6CD push esi
    Push(c, 0x0u);  // 0061F6CE push 0x00
    Push(c, 0x0u);  // 0061F6D0 push 0x00
    Push(c, 0x0u);  // 0061F6D2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061F6DA);  // 0061F6D4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0061F6DA add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0061F6DD lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0061F6E1 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061F6EE);  // 0061F6E9 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0061F6EE mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 0061F6F2 pop esi
    W32(c.fs_base, c.ecx);  // 0061F6F3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0061F6FA add esp, 0x18
    return Ret(c);  // 0061F6FD ret
}

// BroLvl_pianlupo_AxisStopUseTurret (0061F8C0): calls the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's Scr_ActorStopUseTurret, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_AxisStopUseTurret(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0061F8C0 push 0xFFFFFFFF
    Push(c, 0x354D06u);  // 0061F8C2 push 0x354D06
    c.eax = R32(c.fs_base);  // 0061F8C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061F8CD push eax
    W32(c.fs_base, c.esp);  // 0061F8CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0061F8D5 sub esp, 0x10
    Push(c, c.ebx);  // 0061F8D8 push ebx
    c.ebx = 0u;  // 0061F8D9 xor ebx, ebx
    W32(c.esp + 0x8u, c.ebx);  // 0061F8DB mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0061F8DF mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0061F8E3 mov [esp+0x10], ebx
    Push(c, 0x83208Cu);  // 0061F8E7 push 0x83208C
    c.ecx = c.esp + 0x8u;  // 0061F8EC lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.ebx);  // 0061F8F0 mov [esp+0x20], ebx
    CallAt(c, 0x0011EB50, 0x0061F8F9);  // 0061F8F4 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 0061F8F9 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0061F8FD push eax
    c.ecx = c.esp + 0xCu;  // 0061F8FE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0061F902 push ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 0061F903 mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9223D0u), 0x0061F90E);  // 0061F908 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0061F90E add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0061F911 lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 0061F915 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x0061F91E);  // 0061F919 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0061F91E mov ecx, [esp+0x10]
    c.eax = 0u;  // 0061F922 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0061F926 setnle al
    if (c.eax == c.ebx) goto loc_0061F9BE;  // 0061F92B jz 0x0061F9BE
    Push(c, c.ebp);  // 0061F931 push ebp
    Push(c, c.esi);  // 0061F932 push esi
    Push(c, c.edi);  // 0061F933 push edi
    c.edi = 0u;  // 0061F934 xor edi, edi
    c.esi = 0x1u;  // 0061F936 mov esi, 0x01
    goto loc_0061F940;  // 0061F93B jmp 0x0061F940
loc_0061F940:
    c.ebp = c.esi - 0x1u;  // 0061F940 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0061F945 jnb 0x0061F950
        c.edx = R32(c.esp + 0x14u);  // 0061F947 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0061F94B lea eax, [edi+edx*1]
        goto loc_0061F965;  // 0061F94E jmp 0x0061F965
    }
    c.eax = c.esi + 0x3u;  // 0061F950 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0061F953 push eax
    Push(c, c.esi);  // 0061F954 push esi
    c.ecx = c.esp + 0x1Cu;  // 0061F955 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0061F95E);  // 0061F959 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0061F95E mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 0061F962 lea eax, [edi+ecx*1]
loc_0061F965:
    c.eax = R32(c.eax);  // 0061F965 mov eax, [eax]
    Push(c, c.eax);  // 0061F967 push eax
    CallAt(c, R32(0x922210u), 0x0061F96E);  // 0061F968 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0061F96E add esp, 0x04
    if (c.eax == 0) goto loc_0061F9A5;  // 0061F973 jz 0x0061F9A5
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 0061F979 jnb 0x0061F984
        c.edx = R32(c.esp + 0x14u);  // 0061F97B mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0061F97F lea eax, [edi+edx*1]
        goto loc_0061F999;  // 0061F982 jmp 0x0061F999
    }
    c.eax = c.esi + 0x3u;  // 0061F984 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0061F987 push eax
    Push(c, c.esi);  // 0061F988 push esi
    c.ecx = c.esp + 0x1Cu;  // 0061F989 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0061F992);  // 0061F98D call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0061F992 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 0061F996 lea eax, [edi+ecx*1]
loc_0061F999:
    c.eax = R32(c.eax);  // 0061F999 mov eax, [eax]
    Push(c, c.eax);  // 0061F99B push eax
    CallAt(c, R32(0x922730u), 0x0061F9A2);  // 0061F99C call [0x00922730]
    c.esp = c.esp + 0x4u;  // 0061F9A2 add esp, 0x04
loc_0061F9A5:
    c.ecx = R32(c.esp + 0x1Cu);  // 0061F9A5 mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 0061F9A9 inc esi
    c.eax = 0u;  // 0061F9AA xor eax, eax
    c.edi = c.edi + 0x4u;  // 0061F9AC add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0061F9AF lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0061F9B4 setl al
    if (c.eax != c.ebx) goto loc_0061F940;  // 0061F9B9 jnz 0x0061F940
    c.edi = Pop(c);  // 0061F9BB pop edi
    c.esi = Pop(c);  // 0061F9BC pop esi
    c.ebp = Pop(c);  // 0061F9BD pop ebp
loc_0061F9BE:
    c.eax = R32(c.esp + 0x8u);  // 0061F9BE mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0061F9C4 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 0061F9CC pop ebx
    if (ua != ub) {  // 0061F9CD jz 0x0061F9D8
        Push(c, c.eax);  // 0061F9CF push eax
        CallAt(c, 0x002F5E10, 0x0061F9D5);  // 0061F9D0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061F9D5 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0061F9D8 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0061F9DC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0061F9E3 add esp, 0x1C
    return Ret(c);  // 0061F9E6 ret
}

// BroLvl_pianlupo_AxisStopUseTurretLoop (0061F93D): calls DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's Scr_ActorStopUseTurret, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_AxisStopUseTurretLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0061F93D lea ecx, [ecx]
loc_0061F940:
    c.ebp = c.esi - 0x1u;  // 0061F940 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0061F945 jnb 0x0061F950
        c.edx = R32(c.esp + 0x14u);  // 0061F947 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0061F94B lea eax, [edi+edx*1]
        goto loc_0061F965;  // 0061F94E jmp 0x0061F965
    }
    c.eax = c.esi + 0x3u;  // 0061F950 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0061F953 push eax
    Push(c, c.esi);  // 0061F954 push esi
    c.ecx = c.esp + 0x1Cu;  // 0061F955 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0061F95E);  // 0061F959 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0061F95E mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 0061F962 lea eax, [edi+ecx*1]
loc_0061F965:
    c.eax = R32(c.eax);  // 0061F965 mov eax, [eax]
    Push(c, c.eax);  // 0061F967 push eax
    CallAt(c, R32(0x922210u), 0x0061F96E);  // 0061F968 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0061F96E add esp, 0x04
    if (c.eax == 0) goto loc_0061F9A5;  // 0061F973 jz 0x0061F9A5
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 0061F979 jnb 0x0061F984
        c.edx = R32(c.esp + 0x14u);  // 0061F97B mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0061F97F lea eax, [edi+edx*1]
        goto loc_0061F999;  // 0061F982 jmp 0x0061F999
    }
    c.eax = c.esi + 0x3u;  // 0061F984 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0061F987 push eax
    Push(c, c.esi);  // 0061F988 push esi
    c.ecx = c.esp + 0x1Cu;  // 0061F989 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0061F992);  // 0061F98D call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0061F992 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 0061F996 lea eax, [edi+ecx*1]
loc_0061F999:
    c.eax = R32(c.eax);  // 0061F999 mov eax, [eax]
    Push(c, c.eax);  // 0061F99B push eax
    CallAt(c, R32(0x922730u), 0x0061F9A2);  // 0061F99C call [0x00922730]
    c.esp = c.esp + 0x4u;  // 0061F9A2 add esp, 0x04
loc_0061F9A5:
    c.ecx = R32(c.esp + 0x1Cu);  // 0061F9A5 mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 0061F9A9 inc esi
    c.eax = 0u;  // 0061F9AA xor eax, eax
    c.edi = c.edi + 0x4u;  // 0061F9AC add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0061F9AF lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0061F9B4 setl al
    if (c.eax != c.ebx) goto loc_0061F940;  // 0061F9B9 jnz 0x0061F940
    c.edi = Pop(c);  // 0061F9BB pop edi
    c.esi = Pop(c);  // 0061F9BC pop esi
    c.ebp = Pop(c);  // 0061F9BD pop ebp
    c.eax = R32(c.esp + 0x8u);  // 0061F9BE mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0061F9C4 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 0061F9CC pop ebx
    if (ua != ub) {  // 0061F9CD jz 0x0061F9D8
        Push(c, c.eax);  // 0061F9CF push eax
        CallAt(c, 0x002F5E10, 0x0061F9D5);  // 0061F9D0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061F9D5 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0061F9D8 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0061F9DC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0061F9E3 add esp, 0x1C
    return Ret(c);  // 0061F9E6 ret
}

// Bro_pianlupo__event5_ruins_end (00620090): calls the script interface's GScr_GetEntArray ("ev5_ruins_end"), Scr_HashName ("piano_lupo::event5_ruins_end"), the script interface's GScr_GetEntVar, Scr_HashName ("objective 12 complete"), the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("ev5_ruins_end"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Bro_pianlupo__event5_ruins_end(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00620090 push 0xFFFFFFFF
    Push(c, 0x354D96u);  // 00620092 push 0x354D96
    c.eax = R32(c.fs_base);  // 00620097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062009D push eax
    W32(c.fs_base, c.esp);  // 0062009E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006200A5 sub esp, 0x0C
    Push(c, c.esi);  // 006200A8 push esi
    Push(c, 0x810430u);  // 006200A9 push 0x810430
    c.ecx = c.esp + 0x8u;  // 006200AE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006200B7);  // 006200B2 call 0x0011EB50
    Push(c, 0x0u);  // 006200B7 push 0x00
    Push(c, 0x0u);  // 006200B9 push 0x00
    Push(c, 0x0u);  // 006200BB push 0x00
    c.eax = c.esp + 0x10u;  // 006200BD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006200C1 push 0xD786B4C
    Push(c, c.eax);  // 006200C6 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006200C7 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006200D5);  // 006200CF call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 006200D5 lea ecx, [esp+0x20]
    Push(c, 0x810410u);  // 006200D9 push 0x810410
    Push(c, c.ecx);  // 006200DE push ecx
    c.esi = c.eax;  // 006200DF mov esi, eax
    CallAt(c, 0x0011D890, 0x006200E6);  // 006200E1 call 0x0011D890
    c.eax = R32(c.eax);  // 006200E6 mov eax, [eax]
    Push(c, c.eax);  // 006200E8 push eax
    Push(c, 0xE2A210CFu);  // 006200E9 push 0xE2A210CF
    Push(c, c.esi);  // 006200EE push esi
    CallAt(c, R32(0x9221C0u), 0x006200F5);  // 006200EF call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 006200F5 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 006200F8 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006200FC mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00620109);  // 00620104 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00620109 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00620110 jz 0x00620117
        c.esi = c.eax + 0x4u;  // 00620112 lea esi, [eax+0x04]
        goto loc_00620119;  // 00620115 jmp 0x00620119
    }
    c.esi = 0u;  // 00620117 xor esi, esi
loc_00620119:
    c.edx = c.esp + 0xCu;  // 00620119 lea edx, [esp+0x0C]
    Push(c, 0x8103F8u);  // 0062011D push 0x8103F8
    Push(c, c.edx);  // 00620122 push edx
    CallAt(c, 0x0011D890, 0x00620128);  // 00620123 call 0x0011D890
    c.eax = R32(c.eax);  // 00620128 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0062012A mov ecx, [esi]
    Push(c, c.eax);  // 0062012C push eax
    Push(c, c.ecx);  // 0062012D push ecx
    CallAt(c, R32(0x9221A4u), 0x00620134);  // 0062012E call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00620134 add esp, 0x10
    Push(c, 0x810430u);  // 00620137 push 0x810430
    c.ecx = c.esp + 0xCu;  // 0062013C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00620145);  // 00620140 call 0x0011EB50
    Push(c, 0x0u);  // 00620145 push 0x00
    Push(c, 0x0u);  // 00620147 push 0x00
    Push(c, 0x0u);  // 00620149 push 0x00
    c.eax = c.esp + 0x14u;  // 0062014B lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0062014F push 0xD786B4C
    Push(c, c.eax);  // 00620154 push eax
    W32(c.esp + 0x2Cu, 0x1u);  // 00620155 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00620163);  // 0062015D call [0x009221C4]
    Push(c, 0xCu);  // 00620163 push 0x0C
    c.esi = c.eax;  // 00620165 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0062016D);  // 00620167 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0062016D add esp, 0x18
    if (c.eax != 0) {  // 00620172 jz 0x00620186
        W32(c.eax, 0x7F5BA0u);  // 00620174 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0062017A mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 00620181 mov [eax+0x08], esi
        goto loc_00620188;  // 00620184 jmp 0x00620188
    }
    c.eax = 0u;  // 00620186 xor eax, eax
loc_00620188:
    Push(c, 0x0u);  // 00620188 push 0x00
    Push(c, c.eax);  // 0062018A push eax
    Push(c, c.esi);  // 0062018B push esi
    Push(c, 0x0u);  // 0062018C push 0x00
    Push(c, 0x0u);  // 0062018E push 0x00
    Push(c, 0x0u);  // 00620190 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00620198);  // 00620192 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00620198 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0062019B lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062019F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006201AC);  // 006201A7 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006201AC mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 006201B0 pop esi
    W32(c.fs_base, c.ecx);  // 006201B1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 006201B8 add esp, 0x18
    return Ret(c);  // 006201BB ret
}

// BroLvl_pianlupo_AxisDamageAll (00620660): calls the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_AxisDamageAll(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00620660 push 0xFFFFFFFF
    Push(c, 0x354DFAu);  // 00620662 push 0x354DFA
    c.eax = R32(c.fs_base);  // 00620667 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062066D push eax
    W32(c.fs_base, c.esp);  // 0062066E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00620675 sub esp, 0x28
    Push(c, c.ebx);  // 00620678 push ebx
    c.ebx = 0u;  // 00620679 xor ebx, ebx
    W32(c.esp + 0x8u, c.ebx);  // 0062067B mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0062067F mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00620683 mov [esp+0x10], ebx
    Push(c, 0x83208Cu);  // 00620687 push 0x83208C
    c.ecx = c.esp + 0x8u;  // 0062068C lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, c.ebx);  // 00620690 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x00620699);  // 00620694 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00620699 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0062069D push eax
    c.ecx = c.esp + 0xCu;  // 0062069E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006206A2 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 006206A3 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9223D0u), 0x006206AE);  // 006206A8 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 006206AE add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 006206B1 lea ecx, [esp+0x04]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006206B5 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006206BE);  // 006206B9 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006206BE mov ecx, [esp+0x10]
    c.eax = 0u;  // 006206C2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006206C6 setnle al
    if (c.eax == c.ebx) goto loc_006207C3;  // 006206CB jz 0x006207C3
    Push(c, c.ebp);  // 006206D1 push ebp
    Push(c, c.esi);  // 006206D2 push esi
    Push(c, c.edi);  // 006206D3 push edi
    c.edi = 0u;  // 006206D4 xor edi, edi
    c.esi = 0x1u;  // 006206D6 mov esi, 0x01
    goto loc_006206E0;  // 006206DB jmp 0x006206E0
loc_006206E0:
    c.ebp = c.esi - 0x1u;  // 006206E0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006206E5 jnb 0x006206F0
        c.edx = R32(c.esp + 0x14u);  // 006206E7 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 006206EB lea eax, [edi+edx*1]
        goto loc_00620705;  // 006206EE jmp 0x00620705
    }
    c.eax = c.esi + 0x3u;  // 006206F0 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006206F3 push eax
    Push(c, c.esi);  // 006206F4 push esi
    c.ecx = c.esp + 0x1Cu;  // 006206F5 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006206FE);  // 006206F9 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 006206FE mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00620702 lea eax, [edi+ecx*1]
loc_00620705:
    c.edx = R32(c.eax);  // 00620705 mov edx, [eax]
    Push(c, c.edx);  // 00620707 push edx
    c.eax = c.esp + 0x30u;  // 00620708 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0062070C push eax
    CallAt(c, R32(0x922B20u), 0x00620713);  // 0062070D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00620713 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00620715 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00620719 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0062071C mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00620720 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 00620723 mov [esp+0x30], eax
    c.eax = R32(c.esp + 0x24u);  // 00620727 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0062072B add esp, 0x08
    if (c.ebp < c.eax) {  // 00620730 jnb 0x0062073B
        c.ecx = R32(c.esp + 0x14u);  // 00620732 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 00620736 lea eax, [edi+ecx*1]
        goto loc_0062074F;  // 00620739 jmp 0x0062074F
    }
    c.edx = c.esi + 0x3u;  // 0062073B lea edx, [esi+0x03]
    Push(c, c.edx);  // 0062073E push edx
    Push(c, c.esi);  // 0062073F push esi
    c.ecx = c.esp + 0x1Cu;  // 00620740 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00620749);  // 00620744 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 00620749 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0062074D add eax, edi
loc_0062074F:
    c.ecx = R32(c.eax);  // 0062074F mov ecx, [eax]
    Push(c, c.ecx);  // 00620751 push ecx
    CallAt(c, R32(0x922B90u), 0x00620758);  // 00620752 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 00620758 add eax, 0x32
    W32(c.esp + 0x14u, c.eax);  // 0062075B mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 0062075F mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00620763 add esp, 0x04
    if (c.ebp < c.eax) {  // 00620768 jnb 0x00620773
        c.edx = R32(c.esp + 0x14u);  // 0062076A mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0062076E lea eax, [edi+edx*1]
        goto loc_00620788;  // 00620771 jmp 0x00620788
    }
    c.eax = c.esi + 0x3u;  // 00620773 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00620776 push eax
    Push(c, c.esi);  // 00620777 push esi
    c.ecx = c.esp + 0x1Cu;  // 00620778 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00620781);  // 0062077C call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 00620781 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00620785 lea eax, [edi+ecx*1]
loc_00620788:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00620788 fild [esp+0x10]
    c.eax = R32(c.eax);  // 0062078C mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 0062078E lea edx, [esp+0x20]
    Push(c, c.edx);  // 00620792 push edx
    FstpF(c, c.esp + 0x14u);  // 00620793 fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 00620797 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0062079B push ecx
    Push(c, c.eax);  // 0062079C push eax
    CallAt(c, R32(0x922558u), 0x006207A3);  // 0062079D call [0x00922558]
    c.ecx = R32(c.esp + 0x28u);  // 006207A3 mov ecx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 006207A7 add esp, 0x0C
    c.esi = c.esi + 1u;  // 006207AA inc esi
    c.eax = 0u;  // 006207AB xor eax, eax
    c.edi = c.edi + 0x4u;  // 006207AD add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006207B0 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006207B5 setl al
    if (c.eax != c.ebx) goto loc_006206E0;  // 006207BA jnz 0x006206E0
    c.edi = Pop(c);  // 006207C0 pop edi
    c.esi = Pop(c);  // 006207C1 pop esi
    c.ebp = Pop(c);  // 006207C2 pop ebp
loc_006207C3:
    c.eax = R32(c.esp + 0x8u);  // 006207C3 mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 006207C9 mov dword ptr [esp+0x34], 0xFFFFFFFF
    c.ebx = Pop(c);  // 006207D1 pop ebx
    if (ua != ub) {  // 006207D2 jz 0x006207DD
        Push(c, c.eax);  // 006207D4 push eax
        CallAt(c, 0x002F5E10, 0x006207DA);  // 006207D5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006207DA add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 006207DD mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 006207E1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 006207E8 add esp, 0x34
    return Ret(c);  // 006207EB ret
}

// BroLvl_pianlupo_AxisDamageAllLoop (006206DD): calls DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_AxisDamageAllLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 006206DD lea ecx, [ecx]
loc_006206E0:
    c.ebp = c.esi - 0x1u;  // 006206E0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006206E5 jnb 0x006206F0
        c.edx = R32(c.esp + 0x14u);  // 006206E7 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 006206EB lea eax, [edi+edx*1]
        goto loc_00620705;  // 006206EE jmp 0x00620705
    }
    c.eax = c.esi + 0x3u;  // 006206F0 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006206F3 push eax
    Push(c, c.esi);  // 006206F4 push esi
    c.ecx = c.esp + 0x1Cu;  // 006206F5 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006206FE);  // 006206F9 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 006206FE mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00620702 lea eax, [edi+ecx*1]
loc_00620705:
    c.edx = R32(c.eax);  // 00620705 mov edx, [eax]
    Push(c, c.edx);  // 00620707 push edx
    c.eax = c.esp + 0x30u;  // 00620708 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0062070C push eax
    CallAt(c, R32(0x922B20u), 0x00620713);  // 0062070D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00620713 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00620715 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00620719 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0062071C mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00620720 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 00620723 mov [esp+0x30], eax
    c.eax = R32(c.esp + 0x24u);  // 00620727 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0062072B add esp, 0x08
    if (c.ebp < c.eax) {  // 00620730 jnb 0x0062073B
        c.ecx = R32(c.esp + 0x14u);  // 00620732 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 00620736 lea eax, [edi+ecx*1]
        goto loc_0062074F;  // 00620739 jmp 0x0062074F
    }
    c.edx = c.esi + 0x3u;  // 0062073B lea edx, [esi+0x03]
    Push(c, c.edx);  // 0062073E push edx
    Push(c, c.esi);  // 0062073F push esi
    c.ecx = c.esp + 0x1Cu;  // 00620740 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00620749);  // 00620744 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 00620749 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0062074D add eax, edi
loc_0062074F:
    c.ecx = R32(c.eax);  // 0062074F mov ecx, [eax]
    Push(c, c.ecx);  // 00620751 push ecx
    CallAt(c, R32(0x922B90u), 0x00620758);  // 00620752 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 00620758 add eax, 0x32
    W32(c.esp + 0x14u, c.eax);  // 0062075B mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 0062075F mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00620763 add esp, 0x04
    if (c.ebp < c.eax) {  // 00620768 jnb 0x00620773
        c.edx = R32(c.esp + 0x14u);  // 0062076A mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0062076E lea eax, [edi+edx*1]
        goto loc_00620788;  // 00620771 jmp 0x00620788
    }
    c.eax = c.esi + 0x3u;  // 00620773 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00620776 push eax
    Push(c, c.esi);  // 00620777 push esi
    c.ecx = c.esp + 0x1Cu;  // 00620778 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00620781);  // 0062077C call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 00620781 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00620785 lea eax, [edi+ecx*1]
loc_00620788:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00620788 fild [esp+0x10]
    c.eax = R32(c.eax);  // 0062078C mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 0062078E lea edx, [esp+0x20]
    Push(c, c.edx);  // 00620792 push edx
    FstpF(c, c.esp + 0x14u);  // 00620793 fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 00620797 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0062079B push ecx
    Push(c, c.eax);  // 0062079C push eax
    CallAt(c, R32(0x922558u), 0x006207A3);  // 0062079D call [0x00922558]
    c.ecx = R32(c.esp + 0x28u);  // 006207A3 mov ecx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 006207A7 add esp, 0x0C
    c.esi = c.esi + 1u;  // 006207AA inc esi
    c.eax = 0u;  // 006207AB xor eax, eax
    c.edi = c.edi + 0x4u;  // 006207AD add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006207B0 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006207B5 setl al
    if (c.eax != c.ebx) goto loc_006206E0;  // 006207BA jnz 0x006206E0
    c.edi = Pop(c);  // 006207C0 pop edi
    c.esi = Pop(c);  // 006207C1 pop esi
    c.ebp = Pop(c);  // 006207C2 pop ebp
    c.eax = R32(c.esp + 0x8u);  // 006207C3 mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 006207C9 mov dword ptr [esp+0x34], 0xFFFFFFFF
    c.ebx = Pop(c);  // 006207D1 pop ebx
    if (ua != ub) {  // 006207D2 jz 0x006207DD
        Push(c, c.eax);  // 006207D4 push eax
        CallAt(c, 0x002F5E10, 0x006207DA);  // 006207D5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006207DA add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 006207DD mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 006207E1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 006207E8 add esp, 0x34
    return Ret(c);  // 006207EB ret
}

// Bro_pianlupo__event5_medic_trig (00620EA0): calls the script interface's GScr_GetEntArray ("ev5_medic_trig"), Scr_HashName ("piano_lupo::event5_medic_trig"), the script interface's GScr_GetEntVar, the script interface's Scr_EndOn, Scr_HashName ("objective 13 complete"), the script interface's Scr_QueueNotify (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev5_medic_trig"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Bro_pianlupo__event5_medic_trig(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00620EA0 push 0xFFFFFFFF
    Push(c, 0x354E48u);  // 00620EA2 push 0x354E48
    c.eax = R32(c.fs_base);  // 00620EA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00620EAD push eax
    W32(c.fs_base, c.esp);  // 00620EAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00620EB5 sub esp, 0x0C
    Push(c, c.esi);  // 00620EB8 push esi
    Push(c, 0x8104CCu);  // 00620EB9 push 0x8104CC
    c.ecx = c.esp + 0x8u;  // 00620EBE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00620EC7);  // 00620EC2 call 0x0011EB50
    Push(c, 0x0u);  // 00620EC7 push 0x00
    Push(c, 0x0u);  // 00620EC9 push 0x00
    Push(c, 0x0u);  // 00620ECB push 0x00
    c.eax = c.esp + 0x10u;  // 00620ECD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00620ED1 push 0xD786B4C
    Push(c, c.eax);  // 00620ED6 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00620ED7 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00620EE5);  // 00620EDF call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 00620EE5 lea ecx, [esp+0x20]
    Push(c, 0x8104ACu);  // 00620EE9 push 0x8104AC
    Push(c, c.ecx);  // 00620EEE push ecx
    c.esi = c.eax;  // 00620EEF mov esi, eax
    CallAt(c, 0x0011D890, 0x00620EF6);  // 00620EF1 call 0x0011D890
    c.eax = R32(c.eax);  // 00620EF6 mov eax, [eax]
    Push(c, c.eax);  // 00620EF8 push eax
    Push(c, 0xE2A210CFu);  // 00620EF9 push 0xE2A210CF
    Push(c, c.esi);  // 00620EFE push esi
    CallAt(c, R32(0x9221C0u), 0x00620F05);  // 00620EFF call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00620F05 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 00620F08 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00620F0C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00620F19);  // 00620F14 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00620F19 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00620F20 jz 0x00620F27
        c.eax = c.eax + 0x4u;  // 00620F22 add eax, 0x04
        goto loc_00620F29;  // 00620F25 jmp 0x00620F29
    }
    c.eax = 0u;  // 00620F27 xor eax, eax
loc_00620F29:
    c.eax = R32(c.eax);  // 00620F29 mov eax, [eax]
    Push(c, 0x48F60972u);  // 00620F2B push 0x48F60972
    Push(c, c.eax);  // 00620F30 push eax
    CallAt(c, R32(0x922188u), 0x00620F37);  // 00620F31 call [0x00922188]
    c.eax = R32(0x921F04u);  // 00620F37 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00620F3C add esp, 0x08
    if (c.eax != 0) {  // 00620F41 jz 0x00620F48
        c.esi = c.eax + 0x4u;  // 00620F43 lea esi, [eax+0x04]
        goto loc_00620F4A;  // 00620F46 jmp 0x00620F4A
    }
    c.esi = 0u;  // 00620F48 xor esi, esi
loc_00620F4A:
    c.edx = c.esp + 0xCu;  // 00620F4A lea edx, [esp+0x0C]
    Push(c, 0x80EA6Cu);  // 00620F4E push 0x80EA6C
    Push(c, c.edx);  // 00620F53 push edx
    CallAt(c, 0x0011D890, 0x00620F59);  // 00620F54 call 0x0011D890
    c.eax = R32(c.eax);  // 00620F59 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00620F5B mov ecx, [esi]
    Push(c, c.eax);  // 00620F5D push eax
    Push(c, c.ecx);  // 00620F5E push ecx
    CallAt(c, R32(0x9221A4u), 0x00620F65);  // 00620F5F call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00620F65 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 00620F6A add esp, 0x10
    if (c.eax != 0) {  // 00620F6F jz 0x00620F76
        c.eax = c.eax + 0x4u;  // 00620F71 add eax, 0x04
        goto loc_00620F78;  // 00620F74 jmp 0x00620F78
    }
    c.eax = 0u;  // 00620F76 xor eax, eax
loc_00620F78:
    c.eax = R32(c.eax);  // 00620F78 mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 00620F7A push 0x5DC0477D
    Push(c, c.eax);  // 00620F7F push eax
    CallAt(c, R32(0x9221A4u), 0x00620F86);  // 00620F80 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00620F86 mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x958u);  // 00620F8B mov esi, [eax+0x958]
    Push(c, 0xCu);  // 00620F91 push 0x0C
    CallAt(c, R32(0x922928u), 0x00620F99);  // 00620F93 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00620F99 add esp, 0x0C
    if (c.eax != 0) {  // 00620F9E jz 0x00620FB2
        W32(c.eax, 0x7F5BA0u);  // 00620FA0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x606D90u);  // 00620FA6 mov dword ptr [eax+0x04], 0x606D90
        W32(c.eax + 0x8u, c.esi);  // 00620FAD mov [eax+0x08], esi
        goto loc_00620FB4;  // 00620FB0 jmp 0x00620FB4
    }
    c.eax = 0u;  // 00620FB2 xor eax, eax
loc_00620FB4:
    Push(c, 0x0u);  // 00620FB4 push 0x00
    Push(c, c.eax);  // 00620FB6 push eax
    Push(c, c.esi);  // 00620FB7 push esi
    Push(c, 0x0u);  // 00620FB8 push 0x00
    Push(c, 0x0u);  // 00620FBA push 0x00
    Push(c, 0x0u);  // 00620FBC push 0x00
    CallAt(c, R32(0x92216Cu), 0x00620FC4);  // 00620FBE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00620FC4 add esp, 0x18
    Push(c, 0x8104CCu);  // 00620FC7 push 0x8104CC
    c.ecx = c.esp + 0xCu;  // 00620FCC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00620FD5);  // 00620FD0 call 0x0011EB50
    Push(c, 0x0u);  // 00620FD5 push 0x00
    Push(c, 0x0u);  // 00620FD7 push 0x00
    Push(c, 0x0u);  // 00620FD9 push 0x00
    c.ecx = c.esp + 0x14u;  // 00620FDB lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00620FDF push 0xD786B4C
    Push(c, c.ecx);  // 00620FE4 push ecx
    W32(c.esp + 0x2Cu, 0x1u);  // 00620FE5 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00620FF3);  // 00620FED call [0x009221C4]
    Push(c, 0xCu);  // 00620FF3 push 0x0C
    c.esi = c.eax;  // 00620FF5 mov esi, eax
    CallAt(c, R32(0x922928u), 0x00620FFD);  // 00620FF7 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00620FFD add esp, 0x18
    if (c.eax != 0) {  // 00621002 jz 0x00621016
        W32(c.eax, 0x7F5BA0u);  // 00621004 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0062100A mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 00621011 mov [eax+0x08], esi
        goto loc_00621018;  // 00621014 jmp 0x00621018
    }
    c.eax = 0u;  // 00621016 xor eax, eax
loc_00621018:
    Push(c, 0x0u);  // 00621018 push 0x00
    Push(c, c.eax);  // 0062101A push eax
    Push(c, c.esi);  // 0062101B push esi
    Push(c, 0x0u);  // 0062101C push 0x00
    Push(c, 0x0u);  // 0062101E push 0x00
    Push(c, 0x0u);  // 00621020 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00621028);  // 00621022 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00621028 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0062102B lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062102F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062103C);  // 00621037 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0062103C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00621040 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00621047 pop esi
    c.esp = c.esp + 0x18u;  // 00621048 add esp, 0x18
    return Ret(c);  // 0062104B ret
}

// BroLvl_pianlupo_Ev6IgcPointThreads (00621460): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_igc_point"), the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkToTagWithOffset, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo; in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev6IgcPointThreads(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00621460 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00621466 push 0xFFFFFFFF
    Push(c, 0x354EA4u);  // 00621468 push 0x354EA4
    Push(c, c.eax);  // 0062146D push eax
    c.eax = R32(0x921F04u);  // 0062146E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 00621473 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0062147A sub esp, 0x34
    ua = c.eax;
    Push(c, c.esi);  // 0062147F push esi
    Push(c, c.edi);  // 00621480 push edi
    if (ua != 0) {  // 00621481 jz 0x00621488
        c.eax = c.eax + 0x4u;  // 00621483 add eax, 0x04
        goto loc_0062148A;  // 00621486 jmp 0x0062148A
    }
    c.eax = 0u;  // 00621488 xor eax, eax
loc_0062148A:
    LoadSS(c, 0, R32(0x83EB20u));  // 0062148A movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 00621492 mov esi, [eax]
    Push(c, 0x14u);  // 00621494 push 0x14
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00621496 movss [esp+0x0C], xmm0
    CallAt(c, R32(0x922928u), 0x006214A2);  // 0062149C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006214A2 add esp, 0x04
    if (c.eax != 0) {  // 006214A7 jz 0x006214C6
        c.ecx = R32(c.esp + 0x8u);  // 006214A9 mov ecx, [esp+0x08]
        W32(c.eax, 0x7F4BE4u);  // 006214AD mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 006214B3 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 006214BA mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 006214BD mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 006214C0 mov byte ptr [eax+0x10], 0x01
        goto loc_006214C8;  // 006214C4 jmp 0x006214C8
    }
    c.eax = 0u;  // 006214C6 xor eax, eax
loc_006214C8:
    Push(c, 0x0u);  // 006214C8 push 0x00
    Push(c, c.eax);  // 006214CA push eax
    Push(c, c.esi);  // 006214CB push esi
    Push(c, 0x0u);  // 006214CC push 0x00
    Push(c, 0x0u);  // 006214CE push 0x00
    Push(c, 0x0u);  // 006214D0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006214D8);  // 006214D2 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006214D8 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006214DD add esp, 0x18
    if (c.eax != 0) {  // 006214E2 jz 0x006214E9
        c.eax = c.eax + 0x4u;  // 006214E4 add eax, 0x04
        goto loc_006214EB;  // 006214E7 jmp 0x006214EB
    }
    c.eax = 0u;  // 006214E9 xor eax, eax
loc_006214EB:
    c.esi = R32(c.eax);  // 006214EB mov esi, [eax]
    Push(c, 0xCu);  // 006214ED push 0x0C
    CallAt(c, R32(0x922928u), 0x006214F5);  // 006214EF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006214F5 add esp, 0x04
    if (c.eax != 0) {  // 006214FA jz 0x0062150E
        W32(c.eax, 0x7F5BA0u);  // 006214FC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60FB40u);  // 00621502 mov dword ptr [eax+0x04], 0x60FB40
        W32(c.eax + 0x8u, c.esi);  // 00621509 mov [eax+0x08], esi
        goto loc_00621510;  // 0062150C jmp 0x00621510
    }
    c.eax = 0u;  // 0062150E xor eax, eax
loc_00621510:
    Push(c, 0x0u);  // 00621510 push 0x00
    Push(c, c.eax);  // 00621512 push eax
    Push(c, c.esi);  // 00621513 push esi
    Push(c, 0x0u);  // 00621514 push 0x00
    Push(c, 0x0u);  // 00621516 push 0x00
    Push(c, 0x0u);  // 00621518 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00621520);  // 0062151A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00621520 add esp, 0x18
    Push(c, 0x81056Cu);  // 00621523 push 0x81056C
    c.ecx = c.esp + 0xCu;  // 00621528 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00621531);  // 0062152C call 0x0011EB50
    Push(c, 0x0u);  // 00621531 push 0x00
    Push(c, 0x0u);  // 00621533 push 0x00
    Push(c, 0x0u);  // 00621535 push 0x00
    c.edx = c.esp + 0x14u;  // 00621537 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0062153B push 0xD786B4C
    Push(c, c.edx);  // 00621540 push edx
    W32(c.esp + 0x58u, 0x0u);  // 00621541 mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x9221C4u), 0x0062154F);  // 00621549 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0062154F add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00621552 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 00621556 mov edi, eax
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00621558 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00621565);  // 00621560 call 0x0011D640
    Push(c, 0x83AB88u);  // 00621565 push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 0062156A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00621573);  // 0062156E call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00621573 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00621578 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 0062157E push ecx
    c.edx = c.esp + 0x1Cu;  // 0062157F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00621583 push edx
    W32(c.esp + 0x4Cu, 0x1u);  // 00621584 mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x922B20u), 0x00621592);  // 0062158C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00621592 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 00621594 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 00621598 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 0062159B mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 0062159F mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006215A2 push 0x00
    c.ecx = c.esp + 0x18u;  // 006215A4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006215A8 push ecx
    c.edx = c.esp + 0x18u;  // 006215A9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006215AD push edx
    W32(c.esp + 0x28u, c.eax);  // 006215AE mov [esp+0x28], eax
    CallAt(c, R32(0x9222F0u), 0x006215B8);  // 006215B2 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006215B8 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006215BB lea ecx, [esp+0x08]
    c.esi = c.eax;  // 006215BF mov esi, eax
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 006215C1 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006215CE);  // 006215C9 call 0x0011D640
    Push(c, 0x82DFEBu);  // 006215CE push 0x82DFEB
    c.ecx = c.esp + 0xCu;  // 006215D3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006215DC);  // 006215D7 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006215DC xorps xmm0, xmm0
    c.eax = R32(0x921F04u);  // 006215DF mov eax, [0x00921F04]
    Push(c, 0x0u);  // 006215E4 push 0x00
    c.ecx = c.esp + 0x10u;  // 006215E6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006215EA push ecx
    c.edx = c.esp + 0x20u;  // 006215EB lea edx, [esp+0x20]
    Push(c, c.edx);  // 006215EF push edx
    c.ecx = c.esp + 0x14u;  // 006215F0 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006215F4 push ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006215F5 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006215FB movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00621601 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00621607 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0062160D movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00621613 movss [esp+0x30], xmm0
    c.eax = R32(c.eax + 0x7F8u);  // 00621619 mov eax, [eax+0x7F8]
    Push(c, c.esi);  // 0062161F push esi
    Push(c, c.eax);  // 00621620 push eax
    W32(c.esp + 0x5Cu, 0x2u);  // 00621621 mov dword ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9224F4u), 0x0062162F);  // 00621629 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 0062162F add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 00621632 lea ecx, [esp+0x08]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00621636 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00621643);  // 0062163E call 0x0011D640
    c.edx = c.esp + 0x30u;  // 00621643 lea edx, [esp+0x30]
    Push(c, c.edi);  // 00621647 push edi
    Push(c, c.edx);  // 00621648 push edx
    CallAt(c, R32(0x922B20u), 0x0062164F);  // 00621649 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0062164F mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00621651 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00621654 mov eax, [eax+0x08]
    Push(c, 0x3DCCCCCDu);  // 00621657 push 0x3DCCCCCD
    W32(c.esp + 0x18u, c.ecx);  // 0062165C mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00621660 movss xmm0, dword ptr [esp+0x18]
    Push(c, 0x3DCCCCCDu);  // 00621666 push 0x3DCCCCCD
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0062166B movss [esp+0x34], xmm0
    W32(c.esp + 0x20u, c.edx);  // 00621671 mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00621675 movss xmm0, dword ptr [esp+0x20]
    Push(c, 0x3FC00000u);  // 0062167B push 0x3FC00000
    c.ecx = c.esp + 0x38u;  // 00621680 lea ecx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00621684 movss [esp+0x3C], xmm0
    W32(c.esp + 0x28u, c.eax);  // 0062168A mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0062168E movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EF10u);  // 00621694 subss xmm0, [0x0083EF10]
    Push(c, c.ecx);  // 0062169C push ecx
    Push(c, c.esi);  // 0062169D push esi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0062169E movss [esp+0x48], xmm0
    CallAt(c, R32(0x922794u), 0x006216AA);  // 006216A4 call [0x00922794]
    c.ecx = R32(c.esp + 0x58u);  // 006216AA mov ecx, [esp+0x58]
    c.esp = c.esp + 0x1Cu;  // 006216AE add esp, 0x1C
    c.edi = Pop(c);  // 006216B1 pop edi
    W32(c.fs_base, c.ecx);  // 006216B2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006216B9 pop esi
    c.esp = c.esp + 0x40u;  // 006216BA add esp, 0x40
    return Ret(c);  // 006216BD ret
}

// BroLvl_pianlupo_Ev8WallDamageTriggers (00621B80): calls the script interface's GScr_GetEntArray ("ev8_wall1_dmg_trig"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev8_wall2_dmg_trig"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev8WallDamageTriggers(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00621B80 push 0xFFFFFFFF
    Push(c, 0x354F26u);  // 00621B82 push 0x354F26
    c.eax = R32(c.fs_base);  // 00621B87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00621B8D push eax
    W32(c.fs_base, c.esp);  // 00621B8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00621B95 push ecx
    Push(c, c.esi);  // 00621B96 push esi
    Push(c, 0x810608u);  // 00621B97 push 0x810608
    c.ecx = c.esp + 0x8u;  // 00621B9C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00621BA5);  // 00621BA0 call 0x0011EB50
    Push(c, 0x0u);  // 00621BA5 push 0x00
    Push(c, 0x0u);  // 00621BA7 push 0x00
    Push(c, 0x0u);  // 00621BA9 push 0x00
    c.eax = c.esp + 0x10u;  // 00621BAB lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00621BAF push 0xD786B4C
    Push(c, c.eax);  // 00621BB4 push eax
    W32(c.esp + 0x24u, 0x0u);  // 00621BB5 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x00621BC3);  // 00621BBD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00621BC3 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00621BC6 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00621BCA mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00621BCC mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00621BD9);  // 00621BD4 call 0x0011D640
    Push(c, 0x10u);  // 00621BD9 push 0x10
    CallAt(c, R32(0x922928u), 0x00621BE1);  // 00621BDB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00621BE1 add esp, 0x04
    if (c.eax != 0) {  // 00621BE6 jz 0x00621C01
        W32(c.eax, 0x7F4A1Cu);  // 00621BE8 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x615C90u);  // 00621BEE mov dword ptr [eax+0x04], 0x615C90
        W32(c.eax + 0x8u, c.esi);  // 00621BF5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 00621BF8 mov dword ptr [eax+0x0C], 0x01
        goto loc_00621C03;  // 00621BFF jmp 0x00621C03
    }
    c.eax = 0u;  // 00621C01 xor eax, eax
loc_00621C03:
    Push(c, 0x0u);  // 00621C03 push 0x00
    Push(c, c.eax);  // 00621C05 push eax
    Push(c, c.esi);  // 00621C06 push esi
    Push(c, 0x0u);  // 00621C07 push 0x00
    Push(c, 0x0u);  // 00621C09 push 0x00
    Push(c, 0x0u);  // 00621C0B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00621C13);  // 00621C0D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00621C13 add esp, 0x18
    Push(c, 0x8105F4u);  // 00621C16 push 0x8105F4
    c.ecx = c.esp + 0x8u;  // 00621C1B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00621C24);  // 00621C1F call 0x0011EB50
    Push(c, 0x0u);  // 00621C24 push 0x00
    Push(c, 0x0u);  // 00621C26 push 0x00
    Push(c, 0x0u);  // 00621C28 push 0x00
    c.ecx = c.esp + 0x10u;  // 00621C2A lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00621C2E push 0xD786B4C
    Push(c, c.ecx);  // 00621C33 push ecx
    W32(c.esp + 0x24u, 0x1u);  // 00621C34 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221C4u), 0x00621C42);  // 00621C3C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00621C42 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00621C45 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00621C49 mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00621C4B mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00621C58);  // 00621C53 call 0x0011D640
    Push(c, 0x10u);  // 00621C58 push 0x10
    CallAt(c, R32(0x922928u), 0x00621C60);  // 00621C5A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00621C60 add esp, 0x04
    if (c.eax != 0) {  // 00621C65 jz 0x00621C80
        W32(c.eax, 0x7F4A1Cu);  // 00621C67 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x615C90u);  // 00621C6D mov dword ptr [eax+0x04], 0x615C90
        W32(c.eax + 0x8u, c.esi);  // 00621C74 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2u);  // 00621C77 mov dword ptr [eax+0x0C], 0x02
        goto loc_00621C82;  // 00621C7E jmp 0x00621C82
    }
    c.eax = 0u;  // 00621C80 xor eax, eax
loc_00621C82:
    Push(c, 0x0u);  // 00621C82 push 0x00
    Push(c, c.eax);  // 00621C84 push eax
    Push(c, c.esi);  // 00621C85 push esi
    Push(c, 0x0u);  // 00621C86 push 0x00
    Push(c, 0x0u);  // 00621C88 push 0x00
    Push(c, 0x0u);  // 00621C8A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00621C92);  // 00621C8C call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 00621C92 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 00621C96 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00621C99 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00621CA0 pop esi
    c.esp = c.esp + 0x10u;  // 00621CA1 add esp, 0x10
    return Ret(c);  // 00621CA4 ret
}

// BroLvl_pianlupo_AxisDamageByHealth (00622CC0): calls the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_AxisDamageByHealth(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00622CC0 push 0xFFFFFFFF
    Push(c, 0x35506Cu);  // 00622CC2 push 0x35506C
    c.eax = R32(c.fs_base);  // 00622CC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00622CCD push eax
    W32(c.fs_base, c.esp);  // 00622CCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00622CD5 sub esp, 0x1C
    Push(c, c.ebx);  // 00622CD8 push ebx
    c.ebx = 0u;  // 00622CD9 xor ebx, ebx
    W32(c.esp + 0x8u, c.ebx);  // 00622CDB mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00622CDF mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00622CE3 mov [esp+0x10], ebx
    Push(c, 0x83208Cu);  // 00622CE7 push 0x83208C
    c.ecx = c.esp + 0x8u;  // 00622CEC lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, c.ebx);  // 00622CF0 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x00622CF9);  // 00622CF4 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00622CF9 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00622CFD push eax
    c.ecx = c.esp + 0xCu;  // 00622CFE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00622D02 push ecx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00622D03 mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9223D0u), 0x00622D0E);  // 00622D08 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00622D0E add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00622D11 lea ecx, [esp+0x04]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00622D15 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00622D1E);  // 00622D19 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00622D1E mov ecx, [esp+0x10]
    c.eax = 0u;  // 00622D22 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00622D26 setnle al
    if (c.eax == c.ebx) goto loc_00622DEF;  // 00622D2B jz 0x00622DEF
    Push(c, c.ebp);  // 00622D31 push ebp
    Push(c, c.esi);  // 00622D32 push esi
    Push(c, c.edi);  // 00622D33 push edi
    c.edi = 0u;  // 00622D34 xor edi, edi
    c.esi = 0x1u;  // 00622D36 mov esi, 0x01
    goto loc_00622D40;  // 00622D3B jmp 0x00622D40
loc_00622D40:
    c.xmm[0] = X86Xmm{};  // 00622D40 xorps xmm0, xmm0
    c.ebp = c.esi - 0x1u;  // 00622D43 lea ebp, [esi-0x01]
    ua = c.ebp; ub = c.ecx;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00622D48 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00622D4E movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00622D54 movss [esp+0x28], xmm0
    if (ua < ub) {  // 00622D5A jnb 0x00622D65
        c.edx = R32(c.esp + 0x14u);  // 00622D5C mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 00622D60 lea eax, [edi+edx*1]
        goto loc_00622D7A;  // 00622D63 jmp 0x00622D7A
    }
    c.eax = c.esi + 0x3u;  // 00622D65 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00622D68 push eax
    Push(c, c.esi);  // 00622D69 push esi
    c.ecx = c.esp + 0x1Cu;  // 00622D6A lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00622D73);  // 00622D6E call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 00622D73 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00622D77 lea eax, [edi+ecx*1]
loc_00622D7A:
    c.edx = R32(c.eax);  // 00622D7A mov edx, [eax]
    Push(c, c.edx);  // 00622D7C push edx
    CallAt(c, R32(0x922B90u), 0x00622D83);  // 00622D7D call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 00622D83 add eax, 0x64
    W32(c.esp + 0x14u, c.eax);  // 00622D86 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 00622D8A mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00622D8E add esp, 0x04
    if (c.ebp < c.eax) {  // 00622D93 jnb 0x00622D9D
        c.eax = R32(c.esp + 0x14u);  // 00622D95 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 00622D99 add eax, edi
        goto loc_00622DB2;  // 00622D9B jmp 0x00622DB2
    }
    c.ecx = c.esi + 0x3u;  // 00622D9D lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00622DA0 push ecx
    Push(c, c.esi);  // 00622DA1 push esi
    c.ecx = c.esp + 0x1Cu;  // 00622DA2 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00622DAB);  // 00622DA6 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00622DAB mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00622DAF lea eax, [edi+edx*1]
loc_00622DB2:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00622DB2 fild [esp+0x10]
    c.eax = R32(c.eax);  // 00622DB6 mov eax, [eax]
    c.ecx = c.esp + 0x20u;  // 00622DB8 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00622DBC push ecx
    FstpF(c, c.esp + 0x14u);  // 00622DBD fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 00622DC1 mov edx, [esp+0x14]
    Push(c, c.edx);  // 00622DC5 push edx
    Push(c, c.eax);  // 00622DC6 push eax
    CallAt(c, R32(0x922558u), 0x00622DCD);  // 00622DC7 call [0x00922558]
    c.ecx = R32(c.esp + 0x28u);  // 00622DCD mov ecx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 00622DD1 add esp, 0x0C
    c.esi = c.esi + 1u;  // 00622DD4 inc esi
    c.edx = 0u;  // 00622DD5 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00622DD7 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00622DDA add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00622DDF setl dl
    c.eax = c.edx;  // 00622DE2 mov eax, edx
    if (c.eax != c.ebx) goto loc_00622D40;  // 00622DE6 jnz 0x00622D40
    c.edi = Pop(c);  // 00622DEC pop edi
    c.esi = Pop(c);  // 00622DED pop esi
    c.ebp = Pop(c);  // 00622DEE pop ebp
loc_00622DEF:
    c.eax = R32(c.esp + 0x8u);  // 00622DEF mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00622DF5 mov dword ptr [esp+0x28], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00622DFD pop ebx
    if (ua != ub) {  // 00622DFE jz 0x00622E09
        Push(c, c.eax);  // 00622E00 push eax
        CallAt(c, 0x002F5E10, 0x00622E06);  // 00622E01 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00622E06 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00622E09 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00622E0D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00622E14 add esp, 0x28
    return Ret(c);  // 00622E17 ret
}

// BroLvl_pianlupo_AxisDamageByHealthLoop (00622D3D): calls DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_AxisDamageByHealthLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 00622D3D lea ecx, [ecx]
loc_00622D40:
    c.xmm[0] = X86Xmm{};  // 00622D40 xorps xmm0, xmm0
    c.ebp = c.esi - 0x1u;  // 00622D43 lea ebp, [esi-0x01]
    ua = c.ebp; ub = c.ecx;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00622D48 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00622D4E movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00622D54 movss [esp+0x28], xmm0
    if (ua < ub) {  // 00622D5A jnb 0x00622D65
        c.edx = R32(c.esp + 0x14u);  // 00622D5C mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 00622D60 lea eax, [edi+edx*1]
        goto loc_00622D7A;  // 00622D63 jmp 0x00622D7A
    }
    c.eax = c.esi + 0x3u;  // 00622D65 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00622D68 push eax
    Push(c, c.esi);  // 00622D69 push esi
    c.ecx = c.esp + 0x1Cu;  // 00622D6A lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00622D73);  // 00622D6E call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 00622D73 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00622D77 lea eax, [edi+ecx*1]
loc_00622D7A:
    c.edx = R32(c.eax);  // 00622D7A mov edx, [eax]
    Push(c, c.edx);  // 00622D7C push edx
    CallAt(c, R32(0x922B90u), 0x00622D83);  // 00622D7D call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 00622D83 add eax, 0x64
    W32(c.esp + 0x14u, c.eax);  // 00622D86 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 00622D8A mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00622D8E add esp, 0x04
    if (c.ebp < c.eax) {  // 00622D93 jnb 0x00622D9D
        c.eax = R32(c.esp + 0x14u);  // 00622D95 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 00622D99 add eax, edi
        goto loc_00622DB2;  // 00622D9B jmp 0x00622DB2
    }
    c.ecx = c.esi + 0x3u;  // 00622D9D lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00622DA0 push ecx
    Push(c, c.esi);  // 00622DA1 push esi
    c.ecx = c.esp + 0x1Cu;  // 00622DA2 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00622DAB);  // 00622DA6 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00622DAB mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00622DAF lea eax, [edi+edx*1]
loc_00622DB2:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00622DB2 fild [esp+0x10]
    c.eax = R32(c.eax);  // 00622DB6 mov eax, [eax]
    c.ecx = c.esp + 0x20u;  // 00622DB8 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00622DBC push ecx
    FstpF(c, c.esp + 0x14u);  // 00622DBD fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 00622DC1 mov edx, [esp+0x14]
    Push(c, c.edx);  // 00622DC5 push edx
    Push(c, c.eax);  // 00622DC6 push eax
    CallAt(c, R32(0x922558u), 0x00622DCD);  // 00622DC7 call [0x00922558]
    c.ecx = R32(c.esp + 0x28u);  // 00622DCD mov ecx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 00622DD1 add esp, 0x0C
    c.esi = c.esi + 1u;  // 00622DD4 inc esi
    c.edx = 0u;  // 00622DD5 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00622DD7 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00622DDA add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00622DDF setl dl
    c.eax = c.edx;  // 00622DE2 mov eax, edx
    if (c.eax != c.ebx) goto loc_00622D40;  // 00622DE6 jnz 0x00622D40
    c.edi = Pop(c);  // 00622DEC pop edi
    c.esi = Pop(c);  // 00622DED pop esi
    c.ebp = Pop(c);  // 00622DEE pop ebp
    c.eax = R32(c.esp + 0x8u);  // 00622DEF mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00622DF5 mov dword ptr [esp+0x28], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00622DFD pop ebx
    if (ua != ub) {  // 00622DFE jz 0x00622E09
        Push(c, c.eax);  // 00622E00 push eax
        CallAt(c, 0x002F5E10, 0x00622E06);  // 00622E01 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00622E06 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00622E09 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00622E0D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00622E14 add esp, 0x28
    return Ret(c);  // 00622E17 ret
}

// BroLvl_pianlupo_Ev8TankArtyNodes (00622E20): calls Scr_GetVehicleNodeArray ("targetname", "ev8_tank_arty"), DynArray_ReserveIntNeg1_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev8TankArtyNodes(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00622E20 push 0xFFFFFFFF
    Push(c, 0x35508Eu);  // 00622E22 push 0x35508E
    c.eax = R32(c.fs_base);  // 00622E27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00622E2D push eax
    W32(c.fs_base, c.esp);  // 00622E2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00622E35 sub esp, 0x14
    Push(c, c.ebp);  // 00622E38 push ebp
    Push(c, c.esi);  // 00622E39 push esi
    c.esi = 0u;  // 00622E3A xor esi, esi
    Push(c, c.edi);  // 00622E3C push edi
    W32(c.esp + 0x14u, c.esi);  // 00622E3D mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.esi);  // 00622E41 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.esi);  // 00622E45 mov [esp+0x1C], esi
    Push(c, 0x82DDA8u);  // 00622E49 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00622E4E lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.esi);  // 00622E52 mov [esp+0x2C], esi
    CallAt(c, 0x0011EB50, 0x00622E5B);  // 00622E56 call 0x0011EB50
    Push(c, 0x81075Cu);  // 00622E5B push 0x81075C
    c.ecx = c.esp + 0x10u;  // 00622E60 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00622E64 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011EB50, 0x00622E6E);  // 00622E69 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00622E6E lea eax, [esp+0x14]
    Push(c, c.eax);  // 00622E72 push eax
    c.ecx = c.esp + 0x14u;  // 00622E73 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00622E77 push ecx
    c.edx = c.esp + 0x14u;  // 00622E78 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00622E7C push edx
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 00622E7D mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011F320, 0x00622E87);  // 00622E82 call 0x0011F320
    c.esp = c.esp + 0xCu;  // 00622E87 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00622E8A lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00622E8E mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D640, 0x00622E98);  // 00622E93 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00622E98 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 00622E9C mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x00622EA6);  // 00622EA1 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 00622EA6 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 00622EAA xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 00622EAE setnle al
    if (c.eax == c.esi) goto loc_00622F47;  // 00622EB3 jz 0x00622F47
    c.esp = c.esp;  // 00622EB9 lea esp, [esp]
loc_00622EC0:
    c.eax = R32(0x921F04u);  // 00622EC0 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00622EC7 jz 0x00622ECE
        c.edi = c.eax + 0x4u;  // 00622EC9 lea edi, [eax+0x04]
        goto loc_00622ED0;  // 00622ECC jmp 0x00622ED0
    }
    c.edi = 0u;  // 00622ECE xor edi, edi
loc_00622ED0:
    if (c.esi < c.ecx) {  // 00622ED2 jnb 0x00622EDD
        c.eax = R32(c.esp + 0x14u);  // 00622ED4 mov eax, [esp+0x14]
        c.ebp = c.eax + c.esi * 4;  // 00622ED8 lea ebp, [eax+esi*4]
        goto loc_00622EF5;  // 00622EDB jmp 0x00622EF5
    }
    c.eax = c.esi + 0x1u;  // 00622EDD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00622EE0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00622EE3 push ecx
    Push(c, c.eax);  // 00622EE4 push eax
    c.ecx = c.esp + 0x1Cu;  // 00622EE5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0045C4A0, 0x00622EEE);  // 00622EE9 call 0x0045C4A0
    c.edx = R32(c.esp + 0x14u);  // 00622EEE mov edx, [esp+0x14]
    c.ebp = c.edx + c.esi * 4;  // 00622EF2 lea ebp, [edx+esi*4]
loc_00622EF5:
    c.edi = R32(c.edi);  // 00622EF5 mov edi, [edi]
    Push(c, 0x10u);  // 00622EF7 push 0x10
    CallAt(c, R32(0x922928u), 0x00622EFF);  // 00622EF9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00622EFF add esp, 0x04
    if (c.eax != 0) {  // 00622F04 jz 0x00622F1E
        W32(c.eax, 0x7F8F1Cu);  // 00622F06 mov dword ptr [eax], 0x7F8F1C
        W32(c.eax + 0x4u, 0x6168F0u);  // 00622F0C mov dword ptr [eax+0x04], 0x6168F0
        W32(c.eax + 0x8u, c.edi);  // 00622F13 mov [eax+0x08], edi
        c.ecx = R32(c.ebp);  // 00622F16 mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 00622F19 mov [eax+0x0C], ecx
        goto loc_00622F20;  // 00622F1C jmp 0x00622F20
    }
    c.eax = 0u;  // 00622F1E xor eax, eax
loc_00622F20:
    Push(c, 0x0u);  // 00622F20 push 0x00
    Push(c, c.eax);  // 00622F22 push eax
    Push(c, c.edi);  // 00622F23 push edi
    Push(c, 0x0u);  // 00622F24 push 0x00
    Push(c, 0x0u);  // 00622F26 push 0x00
    Push(c, 0x0u);  // 00622F28 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00622F30);  // 00622F2A call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 00622F30 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00622F34 add esp, 0x18
    c.esi = c.esi + 1u;  // 00622F37 inc esi
    c.eax = 0u;  // 00622F38 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00622F3C setl al
    if (c.eax != 0) goto loc_00622EC0;  // 00622F41 jnz 0x00622EC0
loc_00622F47:
    c.eax = R32(c.esp + 0x14u);  // 00622F47 mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00622F4D mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != 0) {  // 00622F55 jz 0x00622F60
        Push(c, c.eax);  // 00622F57 push eax
        CallAt(c, 0x002F5E10, 0x00622F5D);  // 00622F58 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00622F5D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 00622F60 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00622F64 pop edi
    c.esi = Pop(c);  // 00622F65 pop esi
    W32(c.fs_base, c.ecx);  // 00622F66 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00622F6D pop ebp
    c.esp = c.esp + 0x20u;  // 00622F6E add esp, 0x20
    return Ret(c);  // 00622F71 ret
}

// BroLvl_pianlupo_SetupEvent5Dia03 (006253C0): calls the script interface's GScr_GetEntArray ("ev5_dia_03"), Scr_HashName ("piano_lupo::event5_dia_03"), the script interface's GScr_GetEntVar, the script interface's GScr_PlaySoundWithNotify ("PIA_E05L03_HAW_AnItalianB"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev5_dia_03"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_pianlupo_SetupEvent5Dia03(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006253C0 push 0xFFFFFFFF
    Push(c, 0x35523Cu);  // 006253C2 push 0x35523C
    c.eax = R32(c.fs_base);  // 006253C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006253CD push eax
    W32(c.fs_base, c.esp);  // 006253CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006253D5 sub esp, 0x0C
    Push(c, c.esi);  // 006253D8 push esi
    Push(c, 0x810894u);  // 006253D9 push 0x810894
    c.ecx = c.esp + 0x8u;  // 006253DE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006253E7);  // 006253E2 call 0x0011EB50
    Push(c, 0x0u);  // 006253E7 push 0x00
    Push(c, 0x0u);  // 006253E9 push 0x00
    Push(c, 0x0u);  // 006253EB push 0x00
    c.eax = c.esp + 0x10u;  // 006253ED lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006253F1 push 0xD786B4C
    Push(c, c.eax);  // 006253F6 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006253F7 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00625405);  // 006253FF call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 00625405 lea ecx, [esp+0x20]
    Push(c, 0x810878u);  // 00625409 push 0x810878
    Push(c, c.ecx);  // 0062540E push ecx
    c.esi = c.eax;  // 0062540F mov esi, eax
    CallAt(c, 0x0011D890, 0x00625416);  // 00625411 call 0x0011D890
    c.eax = R32(c.eax);  // 00625416 mov eax, [eax]
    Push(c, c.eax);  // 00625418 push eax
    Push(c, 0xE2A210CFu);  // 00625419 push 0xE2A210CF
    Push(c, c.esi);  // 0062541E push esi
    CallAt(c, R32(0x9221C0u), 0x00625425);  // 0062541F call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00625425 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 00625428 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062542C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00625439);  // 00625434 call 0x0011D640
    Push(c, 0x81085Cu);  // 00625439 push 0x81085C
    c.ecx = c.esp + 0x8u;  // 0062543E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00625447);  // 00625442 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00625447 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0062544D mov eax, [edx+0x880]
    Push(c, 0x0u);  // 00625453 push 0x00
    Push(c, 0x0u);  // 00625455 push 0x00
    c.ecx = c.esp + 0xCu;  // 00625457 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0062545B push ecx
    Push(c, c.eax);  // 0062545C push eax
    W32(c.esp + 0x28u, 0x1u);  // 0062545D mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x92220Cu), 0x0062546B);  // 00625465 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0062546B add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0062546E lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00625472 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062547F);  // 0062547A call 0x0011D640
    c.eax = R32(0x921F04u);  // 0062547F mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00625486 jz 0x0062548D
        c.eax = c.eax + 0x4u;  // 00625488 add eax, 0x04
        goto loc_0062548F;  // 0062548B jmp 0x0062548F
    }
    c.eax = 0u;  // 0062548D xor eax, eax
loc_0062548F:
    c.esi = R32(c.eax);  // 0062548F mov esi, [eax]
    Push(c, 0xCu);  // 00625491 push 0x0C
    CallAt(c, R32(0x922928u), 0x00625499);  // 00625493 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00625499 add esp, 0x04
    if (c.eax != 0) {  // 0062549E jz 0x006254B2
        W32(c.eax, 0x7F5BA0u);  // 006254A0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61E6D0u);  // 006254A6 mov dword ptr [eax+0x04], 0x61E6D0
        W32(c.eax + 0x8u, c.esi);  // 006254AD mov [eax+0x08], esi
        goto loc_006254B4;  // 006254B0 jmp 0x006254B4
    }
    c.eax = 0u;  // 006254B2 xor eax, eax
loc_006254B4:
    Push(c, 0x0u);  // 006254B4 push 0x00
    Push(c, c.eax);  // 006254B6 push eax
    Push(c, c.esi);  // 006254B7 push esi
    Push(c, 0x0u);  // 006254B8 push 0x00
    Push(c, 0x0u);  // 006254BA push 0x00
    Push(c, 0x0u);  // 006254BC push 0x00
    CallAt(c, R32(0x92216Cu), 0x006254C4);  // 006254BE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006254C4 add esp, 0x18
    Push(c, 0x810894u);  // 006254C7 push 0x810894
    c.ecx = c.esp + 0xCu;  // 006254CC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006254D5);  // 006254D0 call 0x0011EB50
    Push(c, 0x0u);  // 006254D5 push 0x00
    Push(c, 0x0u);  // 006254D7 push 0x00
    Push(c, 0x0u);  // 006254D9 push 0x00
    c.edx = c.esp + 0x14u;  // 006254DB lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006254DF push 0xD786B4C
    Push(c, c.edx);  // 006254E4 push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 006254E5 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006254F3);  // 006254ED call [0x009221C4]
    Push(c, 0xCu);  // 006254F3 push 0x0C
    c.esi = c.eax;  // 006254F5 mov esi, eax
    CallAt(c, R32(0x922928u), 0x006254FD);  // 006254F7 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 006254FD add esp, 0x18
    if (c.eax != 0) {  // 00625502 jz 0x00625516
        W32(c.eax, 0x7F5BA0u);  // 00625504 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0062550A mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 00625511 mov [eax+0x08], esi
        goto loc_00625518;  // 00625514 jmp 0x00625518
    }
    c.eax = 0u;  // 00625516 xor eax, eax
loc_00625518:
    Push(c, 0x0u);  // 00625518 push 0x00
    Push(c, c.eax);  // 0062551A push eax
    Push(c, c.esi);  // 0062551B push esi
    Push(c, 0x0u);  // 0062551C push 0x00
    Push(c, 0x0u);  // 0062551E push 0x00
    Push(c, 0x0u);  // 00625520 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00625528);  // 00625522 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00625528 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0062552B lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062552F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062553C);  // 00625537 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0062553C mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 00625540 pop esi
    W32(c.fs_base, c.ecx);  // 00625541 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00625548 add esp, 0x18
    return Ret(c);  // 0062554B ret
}

// Bro_pianlupo__event5_dia_06 (00625550): calls the script interface's GScr_GetEntArray ("ev5_bridge_backside_goal"), Scr_HashName ("piano_lupo::event5_dia_06"), the script interface's GScr_GetEntVar, the script interface's GScr_PlaySoundWithNotify ("PIA_E05L06_BLO_LookSargeT"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev5_bridge_backside_goal"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Bro_pianlupo__event5_dia_06(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00625550 push 0xFFFFFFFF
    Push(c, 0x35525Eu);  // 00625552 push 0x35525E
    c.eax = R32(c.fs_base);  // 00625557 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062555D push eax
    W32(c.fs_base, c.esp);  // 0062555E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00625565 sub esp, 0x0C
    Push(c, c.esi);  // 00625568 push esi
    Push(c, 0x80F18Cu);  // 00625569 push 0x80F18C
    c.ecx = c.esp + 0x8u;  // 0062556E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00625577);  // 00625572 call 0x0011EB50
    Push(c, 0x0u);  // 00625577 push 0x00
    Push(c, 0x0u);  // 00625579 push 0x00
    Push(c, 0x0u);  // 0062557B push 0x00
    c.eax = c.esp + 0x10u;  // 0062557D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00625581 push 0xD786B4C
    Push(c, c.eax);  // 00625586 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00625587 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00625595);  // 0062558F call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 00625595 lea ecx, [esp+0x20]
    Push(c, 0x8108BCu);  // 00625599 push 0x8108BC
    Push(c, c.ecx);  // 0062559E push ecx
    c.esi = c.eax;  // 0062559F mov esi, eax
    CallAt(c, 0x0011D890, 0x006255A6);  // 006255A1 call 0x0011D890
    c.eax = R32(c.eax);  // 006255A6 mov eax, [eax]
    Push(c, c.eax);  // 006255A8 push eax
    Push(c, 0xE2A210CFu);  // 006255A9 push 0xE2A210CF
    Push(c, c.esi);  // 006255AE push esi
    CallAt(c, R32(0x9221C0u), 0x006255B5);  // 006255AF call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 006255B5 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 006255B8 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006255BC mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006255C9);  // 006255C4 call 0x0011D640
    Push(c, 0x8108A0u);  // 006255C9 push 0x8108A0
    c.ecx = c.esp + 0x8u;  // 006255CE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006255D7);  // 006255D2 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006255D7 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 006255DD mov eax, [edx+0x854]
    Push(c, 0x0u);  // 006255E3 push 0x00
    Push(c, 0x0u);  // 006255E5 push 0x00
    c.ecx = c.esp + 0xCu;  // 006255E7 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006255EB push ecx
    Push(c, c.eax);  // 006255EC push eax
    W32(c.esp + 0x28u, 0x1u);  // 006255ED mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x92220Cu), 0x006255FB);  // 006255F5 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006255FB add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006255FE lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00625602 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062560F);  // 0062560A call 0x0011D640
    c.eax = R32(0x921F04u);  // 0062560F mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00625616 jz 0x0062561D
        c.eax = c.eax + 0x4u;  // 00625618 add eax, 0x04
        goto loc_0062561F;  // 0062561B jmp 0x0062561F
    }
    c.eax = 0u;  // 0062561D xor eax, eax
loc_0062561F:
    c.esi = R32(c.eax);  // 0062561F mov esi, [eax]
    Push(c, 0xCu);  // 00625621 push 0x0C
    CallAt(c, R32(0x922928u), 0x00625629);  // 00625623 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00625629 add esp, 0x04
    if (c.eax != 0) {  // 0062562E jz 0x00625642
        W32(c.eax, 0x7F5BA0u);  // 00625630 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61E6D0u);  // 00625636 mov dword ptr [eax+0x04], 0x61E6D0
        W32(c.eax + 0x8u, c.esi);  // 0062563D mov [eax+0x08], esi
        goto loc_00625644;  // 00625640 jmp 0x00625644
    }
    c.eax = 0u;  // 00625642 xor eax, eax
loc_00625644:
    Push(c, 0x0u);  // 00625644 push 0x00
    Push(c, c.eax);  // 00625646 push eax
    Push(c, c.esi);  // 00625647 push esi
    Push(c, 0x0u);  // 00625648 push 0x00
    Push(c, 0x0u);  // 0062564A push 0x00
    Push(c, 0x0u);  // 0062564C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00625654);  // 0062564E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00625654 add esp, 0x18
    Push(c, 0x80F18Cu);  // 00625657 push 0x80F18C
    c.ecx = c.esp + 0xCu;  // 0062565C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00625665);  // 00625660 call 0x0011EB50
    Push(c, 0x0u);  // 00625665 push 0x00
    Push(c, 0x0u);  // 00625667 push 0x00
    Push(c, 0x0u);  // 00625669 push 0x00
    c.edx = c.esp + 0x14u;  // 0062566B lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0062566F push 0xD786B4C
    Push(c, c.edx);  // 00625674 push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 00625675 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x00625683);  // 0062567D call [0x009221C4]
    Push(c, 0xCu);  // 00625683 push 0x0C
    c.esi = c.eax;  // 00625685 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0062568D);  // 00625687 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0062568D add esp, 0x18
    if (c.eax != 0) {  // 00625692 jz 0x006256A6
        W32(c.eax, 0x7F5BA0u);  // 00625694 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0062569A mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 006256A1 mov [eax+0x08], esi
        goto loc_006256A8;  // 006256A4 jmp 0x006256A8
    }
    c.eax = 0u;  // 006256A6 xor eax, eax
loc_006256A8:
    Push(c, 0x0u);  // 006256A8 push 0x00
    Push(c, c.eax);  // 006256AA push eax
    Push(c, c.esi);  // 006256AB push esi
    Push(c, 0x0u);  // 006256AC push 0x00
    Push(c, 0x0u);  // 006256AE push 0x00
    Push(c, 0x0u);  // 006256B0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006256B8);  // 006256B2 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006256B8 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 006256BB lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006256BF mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006256CC);  // 006256C7 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006256CC mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 006256D0 pop esi
    W32(c.fs_base, c.ecx);  // 006256D1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 006256D8 add esp, 0x18
    return Ret(c);  // 006256DB ret
}

// BroLvl_pianlupo_FinalDeathOrgTargets (006261B0): calls ScrCall_ScrEnt_GetTarget, Scr_GetEntArray, DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize ("final_deathorg"), the script interface's GScr_Delete, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_FinalDeathOrgTargets(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006261B0 push 0xFFFFFFFF
    Push(c, 0x355333u);  // 006261B2 push 0x355333
    c.eax = R32(c.fs_base);  // 006261B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006261BD push eax
    W32(c.fs_base, c.esp);  // 006261BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006261C5 sub esp, 0x10
    Push(c, c.edi);  // 006261C8 push edi
    c.edi = 0u;  // 006261C9 xor edi, edi
    W32(c.esp + 0x8u, c.edi);  // 006261CB mov [esp+0x08], edi
    W32(c.esp + 0xCu, c.edi);  // 006261CF mov [esp+0x0C], edi
    W32(c.esp + 0x10u, c.edi);  // 006261D3 mov [esp+0x10], edi
    c.eax = c.esp + 0x4u;  // 006261D7 lea eax, [esp+0x04]
    Push(c, c.eax);  // 006261DB push eax
    c.ecx = c.esp + 0x28u;  // 006261DC lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, c.edi);  // 006261E0 mov [esp+0x20], edi
    CallAt(c, 0x00119E50, 0x006261E9);  // 006261E4 call 0x00119E50
    Push(c, c.edi);  // 006261E9 push edi
    c.edx = c.esp + 0xCu;  // 006261EA lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006261EE push edx
    c.ecx = 0xD786B4Cu;  // 006261EF mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 006261F4 push ecx
    Push(c, c.eax);  // 006261F5 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006261F6 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x00626200);  // 006261FB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00626200 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00626203 lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00626207 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x00626211);  // 0062620C call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00626211 mov ecx, [esp+0x10]
    c.eax = 0u;  // 00626215 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 00626219 setnle al
    if (c.eax == c.edi) goto loc_006262DA;  // 0062621E jz 0x006262DA
    Push(c, c.ebx);  // 00626224 push ebx
    Push(c, c.ebp);  // 00626225 push ebp
    Push(c, c.esi);  // 00626226 push esi
    c.esi = 0x1u;  // 00626227 mov esi, 0x01
    c.esp = c.esp;  // 0062622C lea esp, [esp]
loc_00626230:
    c.ebp = c.esi - 0x1u;  // 00626230 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00626235 jnb 0x00626240
        c.eax = R32(c.esp + 0x14u);  // 00626237 mov eax, [esp+0x14]
        c.ecx = c.edi + c.eax * 1;  // 0062623B lea ecx, [edi+eax*1]
        goto loc_00626255;  // 0062623E jmp 0x00626255
    }
    c.ecx = c.esi + 0x3u;  // 00626240 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00626243 push ecx
    Push(c, c.esi);  // 00626244 push esi
    c.ecx = c.esp + 0x1Cu;  // 00626245 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0062624E);  // 00626249 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 0062624E mov edx, [esp+0x14]
    c.ecx = c.edi + c.edx * 1;  // 00626252 lea ecx, [edi+edx*1]
loc_00626255:
    c.eax = c.esp + 0x10u;  // 00626255 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00626259 push eax
    CallAt(c, 0x0011A0D0, 0x0062625F);  // 0062625A call 0x0011A0D0
    Push(c, 0x8108F4u);  // 0062625F push 0x8108F4
    Push(c, c.eax);  // 00626264 push eax
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 00626265 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D7C0, 0x0062626F);  // 0062626A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0062626F add esp, 0x08
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00626272 mov bl, al
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // 00626274 neg bl; 00626276 sbb bl, bl (carry: bl was not 0)
    c.ecx = c.esp + 0x10u;  // 00626278 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 0062627C inc bl
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0062627E mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x00626288);  // 00626283 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006262BB;  // 0062628A jz 0x006262BB
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 00626290 jnb 0x0062629B
        c.ecx = R32(c.esp + 0x14u);  // 00626292 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 00626296 lea eax, [edi+ecx*1]
        goto loc_006262AF;  // 00626299 jmp 0x006262AF
    }
    c.edx = c.esi + 0x3u;  // 0062629B lea edx, [esi+0x03]
    Push(c, c.edx);  // 0062629E push edx
    Push(c, c.esi);  // 0062629F push esi
    c.ecx = c.esp + 0x1Cu;  // 006262A0 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006262A9);  // 006262A4 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 006262A9 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006262AD add eax, edi
loc_006262AF:
    c.eax = R32(c.eax);  // 006262AF mov eax, [eax]
    Push(c, c.eax);  // 006262B1 push eax
    CallAt(c, R32(0x922540u), 0x006262B8);  // 006262B2 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006262B8 add esp, 0x04
loc_006262BB:
    c.ecx = R32(c.esp + 0x1Cu);  // 006262BB mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 006262BF inc esi
    c.eax = 0u;  // 006262C0 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006262C2 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006262C5 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006262CA setl al
    if (c.eax != 0) goto loc_00626230;  // 006262CF jnz 0x00626230
    c.esi = Pop(c);  // 006262D5 pop esi
    c.ebp = Pop(c);  // 006262D6 pop ebp
    c.edi = 0u;  // 006262D7 xor edi, edi
    c.ebx = Pop(c);  // 006262D9 pop ebx
loc_006262DA:
    c.eax = R32(c.esp + 0x8u);  // 006262DA mov eax, [esp+0x08]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006262E0 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.edi = Pop(c);  // 006262E8 pop edi
    if (ua != ub) {  // 006262E9 jz 0x006262F4
        Push(c, c.eax);  // 006262EB push eax
        CallAt(c, 0x002F5E10, 0x006262F1);  // 006262EC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006262F1 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006262F4 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006262F8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 006262FF add esp, 0x1C
    return Ret(c);  // 00626302 ret
}

// BroLvl_pianlupo_AliveSetGoalEntityLoop (00626310): calls DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's GScr_SetGoalEntity
void BroLvl_pianlupo_AliveSetGoalEntityLoop(X86Context& c) {
    Push(c, c.esi);  // 00626310 push esi
    c.esi = R32(c.esp + 0x8u);  // 00626311 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x8u);  // 00626315 mov eax, [esi+0x08]
    if (int32_t(c.eax) <= 0) goto loc_00626384;  // 0062631A jle 0x00626384
    Push(c, c.ebx);  // 0062631C push ebx
    Push(c, c.ebp);  // 0062631D push ebp
    Push(c, c.edi);  // 0062631E push edi
    c.ebx = 0u;  // 0062631F xor ebx, ebx
    c.edi = 0x1u;  // 00626321 mov edi, 0x01
loc_00626326:
    c.ebp = c.edi - 0x1u;  // 00626326 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 0062632B jb 0x00626339
        c.eax = c.edi + 0x3u;  // 0062632D lea eax, [edi+0x03]
        Push(c, c.eax);  // 00626330 push eax
        Push(c, c.edi);  // 00626331 push edi
        c.ecx = c.esi;  // 00626332 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00626339);  // 00626334 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00626339 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 0062633B add eax, ebx
    c.eax = R32(c.eax);  // 0062633D mov eax, [eax]
    Push(c, c.eax);  // 0062633F push eax
    CallAt(c, R32(0x922210u), 0x00626346);  // 00626340 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00626346 add esp, 0x04
    if (c.eax != 0) {  // 0062634B jz 0x00626373
        if (c.ebp >= R32(c.esi + 0x8u)) {  // 00626350 jb 0x0062635E
            c.ecx = c.edi + 0x3u;  // 00626352 lea ecx, [edi+0x03]
            Push(c, c.ecx);  // 00626355 push ecx
            Push(c, c.edi);  // 00626356 push edi
            c.ecx = c.esi;  // 00626357 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0062635E);  // 00626359 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0062635E mov eax, [esi]
        c.edx = R32(c.esp + 0x18u);  // 00626360 mov edx, [esp+0x18]
        c.eax = c.eax + c.ebx;  // 00626364 add eax, ebx
        c.eax = R32(c.eax);  // 00626366 mov eax, [eax]
        Push(c, c.edx);  // 00626368 push edx
        Push(c, c.eax);  // 00626369 push eax
        CallAt(c, R32(0x92268Cu), 0x00626370);  // 0062636A call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 00626370 add esp, 0x08
    }
    c.eax = R32(c.esi + 0x8u);  // 00626373 mov eax, [esi+0x08]
    c.edi = c.edi + 1u;  // 00626376 inc edi
    c.ecx = c.edi - 0x1u;  // 00626377 lea ecx, [edi-0x01]
    c.ebx = c.ebx + 0x4u;  // 0062637A add ebx, 0x04
    if (int32_t(c.ecx) < int32_t(c.eax)) goto loc_00626326;  // 0062637F jl 0x00626326
    c.edi = Pop(c);  // 00626381 pop edi
    c.ebp = Pop(c);  // 00626382 pop ebp
    c.ebx = Pop(c);  // 00626383 pop ebx
loc_00626384:
    c.esi = Pop(c);  // 00626384 pop esi
    return Ret(c);  // 00626385 ret
}

// BroLvl_pianlupo_AliveActorIntLoop (006263DA): calls DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrActor_GetInt_7e8, DynArray_Resize (2 times), the script interface's ScrActor_SetInt_7e8, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_AliveActorIntLoop(X86Context& c) {
    uint32_t ua = 0;
    c.ebx = c.ebx;  // 006263DA lea ebx, [ebx]
loc_006263E0:
    c.ecx = R32(c.esp + 0x2Cu);  // 006263E0 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 006263E4 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006263E9 jb 0x006263FD
        c.ecx = c.esi + 0x3u;  // 006263EB lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006263EE push ecx
        Push(c, c.esi);  // 006263EF push esi
        c.ecx = c.esp + 0x2Cu;  // 006263F0 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006263F9);  // 006263F4 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 006263F9 mov ebp, [esp+0x24]
    }
    c.edi = c.ebx + c.ebp * 1;  // 006263FD lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 00626400 mov eax, edi
    c.eax = R32(c.eax);  // 00626402 mov eax, [eax]
    Push(c, c.eax);  // 00626404 push eax
    CallAt(c, R32(0x922210u), 0x0062640B);  // 00626405 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0062640B add esp, 0x04
    if (c.eax == 0) goto loc_006264A0;  // 00626410 jz 0x006264A0
    c.ecx = R32(c.esp + 0x2Cu);  // 00626416 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 0062641A lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0062641F jb 0x00626436
        c.edx = c.esi + 0x3u;  // 00626421 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00626424 push edx
        Push(c, c.esi);  // 00626425 push esi
        c.ecx = c.esp + 0x2Cu;  // 00626426 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x0062642F);  // 0062642A call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 0062642F mov ebp, [esp+0x24]
        c.edi = c.ebx + c.ebp * 1;  // 00626433 lea edi, [ebx+ebp*1]
    }
    c.eax = c.edi;  // 00626436 mov eax, edi
    c.eax = R32(c.eax);  // 00626438 mov eax, [eax]
    Push(c, c.eax);  // 0062643A push eax
    CallAt(c, R32(0x922D10u), 0x00626441);  // 0062643B call [0x00922D10]
    c.ecx = 0u;  // 00626441 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 00626443 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x1u)) ? 1u : 0u);  // 00626449 setl cl
    c.eax = c.ecx;  // 0062644C mov eax, ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0062644E mov ecx, [esp+0x2C]
    ua = c.eax;
    c.eax = c.esi - 0x1u;  // 00626454 lea eax, [esi-0x01]
    if (ua != 0) {  // 00626457 jz 0x00626479
        if (c.eax >= c.ecx) {  // 0062645B jb 0x00626472
            c.edx = c.esi + 0x3u;  // 0062645D lea edx, [esi+0x03]
            Push(c, c.edx);  // 00626460 push edx
            Push(c, c.esi);  // 00626461 push esi
            c.ecx = c.esp + 0x2Cu;  // 00626462 lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x0062646B);  // 00626466 call 0x00015A90
            c.ebp = R32(c.esp + 0x24u);  // 0062646B mov ebp, [esp+0x24]
            c.edi = c.ebx + c.ebp * 1;  // 0062646F lea edi, [ebx+ebp*1]
        }
        c.eax = R32(c.edi);  // 00626472 mov eax, [edi]
        Push(c, 0x1u);  // 00626474 push 0x01
        Push(c, c.eax);  // 00626476 push eax
        goto loc_00626497;  // 00626477 jmp 0x00626497
    }
    if (c.eax >= c.ecx) {  // 0062647B jb 0x00626492
        c.ecx = c.esi + 0x3u;  // 0062647D lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00626480 push ecx
        Push(c, c.esi);  // 00626481 push esi
        c.ecx = c.esp + 0x2Cu;  // 00626482 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x0062648B);  // 00626486 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 0062648B mov ebp, [esp+0x24]
        c.edi = c.ebx + c.ebp * 1;  // 0062648F lea edi, [ebx+ebp*1]
    }
    c.edx = R32(c.edi);  // 00626492 mov edx, [edi]
    Push(c, 0x0u);  // 00626494 push 0x00
    Push(c, c.edx);  // 00626496 push edx
loc_00626497:
    CallAt(c, R32(0x922D14u), 0x0062649D);  // 00626497 call [0x00922D14]
    c.esp = c.esp + 0x8u;  // 0062649D add esp, 0x08
loc_006264A0:
    c.edx = R32(c.esp + 0x2Cu);  // 006264A0 mov edx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 006264A4 inc esi
    c.ecx = 0u;  // 006264A5 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 006264A7 lea eax, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 006264AA add ebx, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 006264AF setl cl
    c.eax = c.ecx;  // 006264B2 mov eax, ecx
    if (c.eax != 0) goto loc_006263E0;  // 006264B6 jnz 0x006263E0
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006264BE mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 006264C6 jz 0x006264D1
        Push(c, c.ebp);  // 006264C8 push ebp
        CallAt(c, 0x002F5E10, 0x006264CE);  // 006264C9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006264CE add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006264D1 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006264D5 pop edi
    c.esi = Pop(c);  // 006264D6 pop esi
    c.ebp = Pop(c);  // 006264D7 pop ebp
    W32(c.fs_base, c.ecx);  // 006264D8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006264DF pop ebx
    c.esp = c.esp + 0xCu;  // 006264E0 add esp, 0x0C
    return Ret(c);  // 006264E3 ret
}

// BroLvl_pianlupo_ActorSetFloat82cLoop (006266A0): calls DynArray_Resize, the script interface's ScrActor_SetFloat_82c, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_ActorSetFloat82cLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006266A0 push 0xFFFFFFFF
    Push(c, 0x355369u);  // 006266A2 push 0x355369
    c.eax = R32(c.fs_base);  // 006266A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006266AD push eax
    W32(c.fs_base, c.esp);  // 006266AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006266B5 push ecx
    Push(c, c.ebx);  // 006266B6 push ebx
    Push(c, c.esi);  // 006266B7 push esi
    Push(c, c.edi);  // 006266B8 push edi
    c.edi = R32(c.esp + 0x2Cu);  // 006266B9 mov edi, [esp+0x2C]
    c.esi = 0u;  // 006266BD xor esi, esi
    ua = c.edi; ub = c.esi;
    W32(c.esp + 0x18u, c.esi);  // 006266C1 mov [esp+0x18], esi
    if (int32_t(ua) <= int32_t(ub)) goto loc_00626721;  // 006266C5 jle 0x00626721
    c.eax = 0u;  // 006266C7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.esi)) ? 1u : 0u);  // 006266CB setnle al
    if (c.eax == c.esi) goto loc_00626721;  // 006266D0 jz 0x00626721
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x30u)));  // 006266D2 cvtsi2ss xmm0, [esp+0x30]
    c.ebx = R32(c.esp + 0x24u);  // 006266D8 mov ebx, [esp+0x24]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006266DC movss [esp+0x0C], xmm0
    Push(c, c.ebp);  // 006266E2 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 006266E3 mov ebp, [esp+0x10]
loc_006266E7:
    if (c.esi >= c.edi) {  // 006266E9 jb 0x00626704
        c.eax = c.esi + 0x1u;  // 006266EB lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006266EE lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006266F1 push ecx
        Push(c, c.eax);  // 006266F2 push eax
        c.ecx = c.esp + 0x30u;  // 006266F3 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x006266FC);  // 006266F7 call 0x00015A90
        c.ebx = R32(c.esp + 0x28u);  // 006266FC mov ebx, [esp+0x28]
        c.edi = R32(c.esp + 0x30u);  // 00626700 mov edi, [esp+0x30]
    }
    c.edx = R32(c.ebx + c.esi * 4);  // 00626704 mov edx, [ebx+esi*4]
    Push(c, c.ebp);  // 00626707 push ebp
    Push(c, c.edx);  // 00626708 push edx
    CallAt(c, R32(0x922C8Cu), 0x0062670F);  // 00626709 call [0x00922C8C]
    c.esp = c.esp + 0x8u;  // 0062670F add esp, 0x08
    c.esi = c.esi + 1u;  // 00626712 inc esi
    c.eax = 0u;  // 00626713 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 00626717 setl al
    if (c.eax != 0) goto loc_006266E7;  // 0062671C jnz 0x006266E7
    c.ebp = Pop(c);  // 0062671E pop ebp
    goto loc_00626725;  // 0062671F jmp 0x00626725
loc_00626721:
    c.ebx = R32(c.esp + 0x24u);  // 00626721 mov ebx, [esp+0x24]
loc_00626725:
    ua = c.ebx;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00626727 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 0062672F jz 0x0062673A
        Push(c, c.ebx);  // 00626731 push ebx
        CallAt(c, 0x002F5E10, 0x00626737);  // 00626732 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00626737 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0062673A mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0062673E pop edi
    c.esi = Pop(c);  // 0062673F pop esi
    c.ebx = Pop(c);  // 00626740 pop ebx
    W32(c.fs_base, c.ecx);  // 00626741 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00626748 add esp, 0x10
    return Ret(c);  // 0062674B ret
}

// BroLvl_pianlupo_CopyEntArrays (00626B90): calls DynArray_Resize (2 times), PtrVector_Assign_PROLOGUE_45C270, Scr_Free (2 times); in an SEH frame, its script strings released
void BroLvl_pianlupo_CopyEntArrays(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00626B90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00626B96 push 0xFFFFFFFF
    Push(c, 0x3553CBu);  // 00626B98 push 0x3553CB
    Push(c, c.eax);  // 00626B9D push eax
    W32(c.fs_base, c.esp);  // 00626B9E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 00626BA5 push ebx
    Push(c, c.ebp);  // 00626BA6 push ebp
    Push(c, c.esi);  // 00626BA7 push esi
    Push(c, c.edi);  // 00626BA8 push edi
    c.eax = R32(c.esp + 0x24u);  // 00626BA9 mov eax, [esp+0x24]
    ua = c.eax;
    W32(c.esp + 0x18u, 0x1u);  // 00626BAF mov dword ptr [esp+0x18], 0x01
    if (ua == 0) goto loc_00626C3E;  // 00626BB7 jz 0x00626C3E
    c.eax = R32(c.esp + 0x30u);  // 00626BBD mov eax, [esp+0x30]
    if (c.eax == 0) goto loc_00626C3E;  // 00626BC3 jz 0x00626C3E
    c.ebp = R32(c.esp + 0x34u);  // 00626BC5 mov ebp, [esp+0x34]
    c.eax = 0u;  // 00626BC9 xor eax, eax
    c.esi = 0u;  // 00626BCB xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 00626BCF setnle al
    if (c.eax == 0) goto loc_00626C20;  // 00626BD4 jz 0x00626C20
loc_00626BD6:
    if (c.esi >= c.ebp) {  // 00626BD8 jb 0x00626BEF
        c.eax = c.esi + 0x1u;  // 00626BDA lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00626BDD lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00626BE0 push ecx
        Push(c, c.eax);  // 00626BE1 push eax
        c.ecx = c.esp + 0x34u;  // 00626BE2 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x00626BEB);  // 00626BE6 call 0x00015A90
        c.ebp = R32(c.esp + 0x34u);  // 00626BEB mov ebp, [esp+0x34]
    }
    c.eax = R32(c.esp + 0x28u);  // 00626BEF mov eax, [esp+0x28]
    c.edx = c.eax + 0x4u;  // 00626BF3 lea edx, [eax+0x04]
    c.edi = c.eax;  // 00626BF6 mov edi, eax
    Push(c, c.edx);  // 00626BF8 push edx
    c.eax = c.eax + 1u;  // 00626BF9 inc eax
    Push(c, c.eax);  // 00626BFA push eax
    c.ecx = c.esp + 0x28u;  // 00626BFB lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00626C04);  // 00626BFF call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 00626C04 mov eax, [esp+0x2C]
    c.ecx = R32(c.eax + c.esi * 4);  // 00626C08 mov ecx, [eax+esi*4]
    c.ebx = R32(c.esp + 0x20u);  // 00626C0B mov ebx, [esp+0x20]
    c.esi = c.esi + 1u;  // 00626C0F inc esi
    c.eax = 0u;  // 00626C10 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 00626C14 setl al
    W32(c.ebx + c.edi * 4, c.ecx);  // 00626C17 mov [ebx+edi*4], ecx
    if (c.eax != 0) goto loc_00626BD6;  // 00626C1C jnz 0x00626BD6
    goto loc_00626C24;  // 00626C1E jmp 0x00626C24
loc_00626C20:
    c.ebx = R32(c.esp + 0x20u);  // 00626C20 mov ebx, [esp+0x20]
loc_00626C24:
    c.ecx = R32(c.esp + 0x38u);  // 00626C24 mov ecx, [esp+0x38]
    c.edx = c.esp + 0x20u;  // 00626C28 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00626C2C push edx
    CallAt(c, 0x0045C270, 0x00626C32);  // 00626C2D call 0x0045C270
    ua = c.ebx;
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00626C34 mov byte ptr [esp+0x18], 0x00
    if (ua == 0) goto loc_00626C54;  // 00626C39 jz 0x00626C54
    Push(c, c.ebx);  // 00626C3B push ebx
    goto loc_00626C4C;  // 00626C3C jmp 0x00626C4C
loc_00626C3E:
    c.eax = R32(c.esp + 0x20u);  // 00626C3E mov eax, [esp+0x20]
    ua = c.eax;
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00626C44 mov byte ptr [esp+0x18], 0x00
    if (ua == 0) goto loc_00626C54;  // 00626C49 jz 0x00626C54
    Push(c, c.eax);  // 00626C4B push eax
loc_00626C4C:
    CallAt(c, 0x002F5E10, 0x00626C51);  // 00626C4C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00626C51 add esp, 0x04
loc_00626C54:
    c.eax = R32(c.esp + 0x2Cu);  // 00626C54 mov eax, [esp+0x2C]
    ua = c.eax;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00626C5A mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 00626C62 jz 0x00626C6D
        Push(c, c.eax);  // 00626C64 push eax
        CallAt(c, 0x002F5E10, 0x00626C6A);  // 00626C65 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00626C6A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00626C6D mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00626C71 pop edi
    c.esi = Pop(c);  // 00626C72 pop esi
    c.ebp = Pop(c);  // 00626C73 pop ebp
    W32(c.fs_base, c.ecx);  // 00626C74 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00626C7B pop ebx
    c.esp = c.esp + 0xCu;  // 00626C7C add esp, 0x0C
    return Ret(c);  // 00626C7F ret
}

// BroLvl_pianlupo_PushLevelDefaultsTail (00626FE0): (ecx) pushes the words at 0x922EA4, 0x922E84 and 0x922EA0 for a call and runs on into 0x627000
void BroLvl_pianlupo_PushLevelDefaultsTail(X86Context& c) {
    Push(c, c.ecx);  // 00626FE0 push ecx
    c.eax = R32(0x922EA4u);  // 00626FE1 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 00626FE6 push eax
    Push(c, c.ecx);  // 00626FE7 push ecx
    c.ecx = R32(0x922E84u);  // 00626FE8 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00626FEE mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00626FF0 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 00626FF4 mov [eax], ecx
    c.edx = R32(0x922EA0u);  // 00626FF6 mov edx, [0x00922EA0]
    Push(c, c.edx);  // 00626FFC push edx
    Push(c, c.ecx);  // 00626FFD push ecx
    c.ecx = c.esp;  // 00626FFE mov ecx, esp
    return Jump(c, 0x00627000);  // 00626FFE runs on into 00627000
}

// BroLvl_pianlupo_FindAndLoadZone (00627A50): calls DynArray_ReserveString_PROLOGUE, the script interface's GScr_FindZone, a tail jump to the script interface's GScr_LoadZoneSync
void BroLvl_pianlupo_FindAndLoadZone(X86Context& c) {
    Push(c, c.esi);  // 00627A50 push esi
    c.esi = R32(0x921F04u);  // 00627A51 mov esi, [0x00921F04]
    c.eax = R32(c.esi + 0x984u);  // 00627A57 mov eax, [esi+0x984]
    c.esi = c.esi + 0x97Cu;  // 00627A5D add esi, 0x97C
    Push(c, c.edi);  // 00627A63 push edi
    c.edi = R32(c.esp + 0xCu);  // 00627A64 mov edi, [esp+0x0C]
    if (c.edi >= c.eax) {  // 00627A6A jb 0x00627A7B
        c.ecx = c.edi + 0x4u;  // 00627A6C lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 00627A6F push ecx
        c.edx = c.edi + 0x1u;  // 00627A70 lea edx, [edi+0x01]
        Push(c, c.edx);  // 00627A73 push edx
        c.ecx = c.esi;  // 00627A74 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00627A7B);  // 00627A76 call 0x0045C2E0
    }
    c.eax = R32(c.esi);  // 00627A7B mov eax, [esi]
    c.eax = c.eax + c.edi * 4;  // 00627A7D lea eax, [eax+edi*4]
    Push(c, c.eax);  // 00627A80 push eax
    CallAt(c, R32(0x922494u), 0x00627A87);  // 00627A81 call [0x00922494]
    c.ecx = R32(0x921F04u);  // 00627A87 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00627A8D add esp, 0x04
    W32(c.ecx + 0x844u, c.eax);  // 00627A90 mov [ecx+0x844], eax
    c.edx = R32(0x921F04u);  // 00627A96 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x844u);  // 00627A9C mov eax, [edx+0x844]
    c.edi = Pop(c);  // 00627AA2 pop edi
    c.esi = Pop(c);  // 00627AA3 pop esi
    W32(c.esp + 0x4u, c.eax);  // 00627AA4 mov [esp+0x04], eax
    return Jump(c, R32(0x9224ACu));  // 00627AA8 jmp [0x009224AC]
}

// BroLvl_pianlupo_VehicleDeathOverride (0062E0E0): calls Scr_EndOnString ("death"), the script interface's Vehicle_SetOverride, Scr_StartThreadFunctor1 (2 times)
void BroLvl_pianlupo_VehicleDeathOverride(X86Context& c) {
    Push(c, c.esi);  // 0062E0E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0062E0E1 mov esi, [esp+0x08]
    Push(c, 0x831F60u);  // 0062E0E5 push 0x831F60
    Push(c, c.ecx);  // 0062E0EA push ecx
    c.eax = c.esp;  // 0062E0EB mov eax, esp
    W32(c.eax, c.esi);  // 0062E0ED mov [eax], esi
    CallAt(c, 0x0011D930, 0x0062E0F4);  // 0062E0EF call 0x0011D930
    Push(c, 0x1u);  // 0062E0F4 push 0x01
    Push(c, c.esi);  // 0062E0F6 push esi
    CallAt(c, R32(0x9228C0u), 0x0062E0FD);  // 0062E0F7 call [0x009228C0]
    c.esp = c.esp + 0xCu;  // 0062E0FD add esp, 0x0C
    c.eax = c.esp;  // 0062E100 mov eax, esp
    Push(c, 0x622F80u);  // 0062E102 push 0x622F80
    Push(c, 0x0u);  // 0062E107 push 0x00
    Push(c, 0x0u);  // 0062E109 push 0x00
    Push(c, 0x0u);  // 0062E10B push 0x00
    Push(c, 0x0u);  // 0062E10D push 0x00
    W32(c.eax, c.esi);  // 0062E10F mov [eax], esi
    CallAt(c, 0x0011A910, 0x0062E116);  // 0062E111 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 0062E116 add esp, 0x14
    c.eax = c.esp;  // 0062E119 mov eax, esp
    Push(c, 0x611330u);  // 0062E11B push 0x611330
    Push(c, 0x0u);  // 0062E120 push 0x00
    Push(c, 0x0u);  // 0062E122 push 0x00
    Push(c, 0x0u);  // 0062E124 push 0x00
    Push(c, 0x0u);  // 0062E126 push 0x00
    W32(c.eax, c.esi);  // 0062E128 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0062E12F);  // 0062E12A call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0062E12F add esp, 0x18
    c.esi = Pop(c);  // 0062E132 pop esi
    return Ret(c);  // 0062E133 ret
}

// BroLvl_pianlupo_Ev6TankFarThreads (00632A70): calls Scr_GetEntArray ("ev6_tank_far"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev6TankFarThreads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00632A70 push 0xFFFFFFFF
    Push(c, 0x3561B1u);  // 00632A72 push 0x3561B1
    c.eax = R32(c.fs_base);  // 00632A77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00632A7D push eax
    W32(c.fs_base, c.esp);  // 00632A7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00632A85 sub esp, 0x10
    Push(c, c.ebx);  // 00632A88 push ebx
    Push(c, c.ebp);  // 00632A89 push ebp
    c.ebx = 0u;  // 00632A8A xor ebx, ebx
    Push(c, c.esi);  // 00632A8C push esi
    Push(c, c.edi);  // 00632A8D push edi
    W32(c.esp + 0x14u, c.ebx);  // 00632A8E mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00632A92 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00632A96 mov [esp+0x1C], ebx
    Push(c, 0x811498u);  // 00632A9A push 0x811498
    c.ecx = c.esp + 0x14u;  // 00632A9F lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebx);  // 00632AA3 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x00632AAC);  // 00632AA7 call 0x0011EB50
    Push(c, c.ebx);  // 00632AAC push ebx
    c.ecx = c.esp + 0x18u;  // 00632AAD lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00632AB1 push ecx
    c.eax = 0xD786B4Cu;  // 00632AB2 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00632AB7 push eax
    c.edx = c.esp + 0x1Cu;  // 00632AB8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00632ABC push edx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00632ABD mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x00632AC7);  // 00632AC2 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00632AC7 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00632ACA lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00632ACE mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00632AD7);  // 00632AD2 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 00632AD7 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 00632ADB xor eax, eax
    c.esi = 0u;  // 00632ADD xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00632AE1 setnle al
    if (c.eax == c.ebx) goto loc_00632B6F;  // 00632AE6 jz 0x00632B6F
    c.esp = c.esp;  // 00632AEC lea esp, [esp]
loc_00632AF0:
    c.eax = R32(0x921F04u);  // 00632AF0 mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 00632AF7 jz 0x00632AFE
        c.edi = c.eax + 0x4u;  // 00632AF9 lea edi, [eax+0x04]
        goto loc_00632B00;  // 00632AFC jmp 0x00632B00
    }
    c.edi = 0u;  // 00632AFE xor edi, edi
loc_00632B00:
    if (c.esi < c.ecx) {  // 00632B02 jnb 0x00632B0D
        c.eax = R32(c.esp + 0x14u);  // 00632B04 mov eax, [esp+0x14]
        c.ebp = c.eax + c.esi * 4;  // 00632B08 lea ebp, [eax+esi*4]
        goto loc_00632B25;  // 00632B0B jmp 0x00632B25
    }
    c.eax = c.esi + 0x1u;  // 00632B0D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00632B10 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00632B13 push ecx
    Push(c, c.eax);  // 00632B14 push eax
    c.ecx = c.esp + 0x1Cu;  // 00632B15 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00632B1E);  // 00632B19 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00632B1E mov edx, [esp+0x14]
    c.ebp = c.edx + c.esi * 4;  // 00632B22 lea ebp, [edx+esi*4]
loc_00632B25:
    c.edi = R32(c.edi);  // 00632B25 mov edi, [edi]
    Push(c, 0x10u);  // 00632B27 push 0x10
    CallAt(c, R32(0x922928u), 0x00632B2F);  // 00632B29 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00632B2F add esp, 0x04
    if (c.eax != c.ebx) {  // 00632B34 jz 0x00632B4E
        W32(c.eax, 0x7F4A28u);  // 00632B36 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x62C870u);  // 00632B3C mov dword ptr [eax+0x04], 0x62C870
        W32(c.eax + 0x8u, c.edi);  // 00632B43 mov [eax+0x08], edi
        c.ecx = R32(c.ebp);  // 00632B46 mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 00632B49 mov [eax+0x0C], ecx
        goto loc_00632B50;  // 00632B4C jmp 0x00632B50
    }
    c.eax = 0u;  // 00632B4E xor eax, eax
loc_00632B50:
    Push(c, c.ebx);  // 00632B50 push ebx
    Push(c, c.eax);  // 00632B51 push eax
    Push(c, c.edi);  // 00632B52 push edi
    Push(c, c.ebx);  // 00632B53 push ebx
    Push(c, c.ebx);  // 00632B54 push ebx
    Push(c, c.ebx);  // 00632B55 push ebx
    CallAt(c, R32(0x92216Cu), 0x00632B5C);  // 00632B56 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 00632B5C mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00632B60 add esp, 0x18
    c.esi = c.esi + 1u;  // 00632B63 inc esi
    c.eax = 0u;  // 00632B64 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00632B68 setl al
    if (c.eax != c.ebx) goto loc_00632AF0;  // 00632B6D jnz 0x00632AF0
loc_00632B6F:
    c.eax = R32(c.esp + 0x14u);  // 00632B6F mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00632B75 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 00632B7D jz 0x00632B88
        Push(c, c.eax);  // 00632B7F push eax
        CallAt(c, 0x002F5E10, 0x00632B85);  // 00632B80 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00632B85 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 00632B88 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00632B8C pop edi
    c.esi = Pop(c);  // 00632B8D pop esi
    c.ebp = Pop(c);  // 00632B8E pop ebp
    W32(c.fs_base, c.ecx);  // 00632B8F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00632B96 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00632B97 add esp, 0x1C
    return Ret(c);  // 00632B9A ret
}

// BroLvl_pianlupo_Ev6RegularMortarsThread (00632BA0): calls Scr_GetEntArray ("ev6_regular_mortars"), Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev6RegularMortarsThread(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00632BA0 push 0xFFFFFFFF
    Push(c, 0x3561CBu);  // 00632BA2 push 0x3561CB
    c.eax = R32(c.fs_base);  // 00632BA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00632BAD push eax
    W32(c.fs_base, c.esp);  // 00632BAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00632BB5 sub esp, 0x18
    Push(c, c.ebx);  // 00632BB8 push ebx
    c.ebx = 0u;  // 00632BB9 xor ebx, ebx
    W32(c.esp + 0x10u, c.ebx);  // 00632BBB mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00632BBF mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00632BC3 mov [esp+0x18], ebx
    Push(c, 0x8114A8u);  // 00632BC7 push 0x8114A8
    c.ecx = c.esp + 0x8u;  // 00632BCC lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.ebx);  // 00632BD0 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x00632BD9);  // 00632BD4 call 0x0011EB50
    Push(c, c.ebx);  // 00632BD9 push ebx
    c.ecx = c.esp + 0x14u;  // 00632BDA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00632BDE push ecx
    c.eax = 0xD786B4Cu;  // 00632BDF mov eax, 0xD786B4C
    Push(c, c.eax);  // 00632BE4 push eax
    c.edx = c.esp + 0x10u;  // 00632BE5 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00632BE9 push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00632BEA mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x00632BF4);  // 00632BEF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00632BF4 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00632BF7 lea ecx, [esp+0x04]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00632BFB mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00632C04);  // 00632BFF call 0x0011D640
    c.eax = R32(0x921F04u);  // 00632C04 mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 00632C0B jz 0x00632C12
        c.ecx = c.eax + 0x4u;  // 00632C0D lea ecx, [eax+0x04]
        goto loc_00632C14;  // 00632C10 jmp 0x00632C14
    }
    c.ecx = 0u;  // 00632C12 xor ecx, ecx
loc_00632C14:
    c.eax = c.esp + 0x4u;  // 00632C14 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00632C18 push eax
    c.edx = c.esp + 0xCu;  // 00632C19 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00632C1D push edx
    c.eax = c.esp + 0x18u;  // 00632C1E lea eax, [esp+0x18]
    Push(c, c.eax);  // 00632C22 push eax
    Push(c, c.ecx);  // 00632C23 push ecx
    c.ecx = R32(c.ecx);  // 00632C24 mov ecx, [ecx]
    c.eax = c.esp;  // 00632C26 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00632C28 mov [esp+0x1C], esp
    Push(c, 0x170A90u);  // 00632C2C push 0x170A90
    Push(c, c.ebx);  // 00632C31 push ebx
    Push(c, c.ebx);  // 00632C32 push ebx
    Push(c, c.ebx);  // 00632C33 push ebx
    Push(c, c.ebx);  // 00632C34 push ebx
    W32(c.esp + 0x28u, 0x5ADF6764u);  // 00632C35 mov dword ptr [esp+0x28], 0x5ADF6764
    W32(c.esp + 0x2Cu, 0xED2791B3u);  // 00632C3D mov dword ptr [esp+0x2C], 0xED2791B3
    W32(c.eax, c.ecx);  // 00632C45 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x00632C4C);  // 00632C47 call 0x0045DEF0
    c.eax = R32(c.esp + 0x34u);  // 00632C4C mov eax, [esp+0x34]
    c.esp = c.esp + 0x24u;  // 00632C50 add esp, 0x24
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00632C55 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 00632C5D jz 0x00632C68
        Push(c, c.eax);  // 00632C5F push eax
        CallAt(c, 0x002F5E10, 0x00632C65);  // 00632C60 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00632C65 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00632C68 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00632C6C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00632C73 pop ebx
    c.esp = c.esp + 0x24u;  // 00632C74 add esp, 0x24
    return Ret(c);  // 00632C77 ret
}

// BroLvl_pianlupo_Event8BunkerTriggers (00632D60): calls the script interface's GScr_GetEntArray ("ev8_bunker1_trig"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev8_bunker2_trig"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev8_bunker3_trig"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_pianlupo_Event8BunkerTriggers(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00632D60 push 0xFFFFFFFF
    Push(c, 0x356207u);  // 00632D62 push 0x356207
    c.eax = R32(c.fs_base);  // 00632D67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00632D6D push eax
    W32(c.fs_base, c.esp);  // 00632D6E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00632D75 push ecx
    Push(c, c.esi);  // 00632D76 push esi
    Push(c, 0x8114F4u);  // 00632D77 push 0x8114F4
    c.ecx = c.esp + 0x8u;  // 00632D7C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00632D85);  // 00632D80 call 0x0011EB50
    Push(c, 0x0u);  // 00632D85 push 0x00
    Push(c, 0x0u);  // 00632D87 push 0x00
    Push(c, 0x0u);  // 00632D89 push 0x00
    c.eax = c.esp + 0x10u;  // 00632D8B lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00632D8F push 0xD786B4C
    Push(c, c.eax);  // 00632D94 push eax
    W32(c.esp + 0x24u, 0x0u);  // 00632D95 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x00632DA3);  // 00632D9D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00632DA3 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00632DA6 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00632DAA mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00632DAC mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00632DB9);  // 00632DB4 call 0x0011D640
    Push(c, 0x10u);  // 00632DB9 push 0x10
    CallAt(c, R32(0x922928u), 0x00632DC1);  // 00632DBB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00632DC1 add esp, 0x04
    if (c.eax != 0) {  // 00632DC6 jz 0x00632DE1
        W32(c.eax, 0x7F4A1Cu);  // 00632DC8 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x62D830u);  // 00632DCE mov dword ptr [eax+0x04], 0x62D830
        W32(c.eax + 0x8u, c.esi);  // 00632DD5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 00632DD8 mov dword ptr [eax+0x0C], 0x01
        goto loc_00632DE3;  // 00632DDF jmp 0x00632DE3
    }
    c.eax = 0u;  // 00632DE1 xor eax, eax
loc_00632DE3:
    Push(c, 0x0u);  // 00632DE3 push 0x00
    Push(c, c.eax);  // 00632DE5 push eax
    Push(c, c.esi);  // 00632DE6 push esi
    Push(c, 0x0u);  // 00632DE7 push 0x00
    Push(c, 0x0u);  // 00632DE9 push 0x00
    Push(c, 0x0u);  // 00632DEB push 0x00
    CallAt(c, R32(0x92216Cu), 0x00632DF3);  // 00632DED call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00632DF3 add esp, 0x18
    Push(c, 0x8114E0u);  // 00632DF6 push 0x8114E0
    c.ecx = c.esp + 0x8u;  // 00632DFB lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00632E04);  // 00632DFF call 0x0011EB50
    Push(c, 0x0u);  // 00632E04 push 0x00
    Push(c, 0x0u);  // 00632E06 push 0x00
    Push(c, 0x0u);  // 00632E08 push 0x00
    c.ecx = c.esp + 0x10u;  // 00632E0A lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00632E0E push 0xD786B4C
    Push(c, c.ecx);  // 00632E13 push ecx
    W32(c.esp + 0x24u, 0x1u);  // 00632E14 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221C4u), 0x00632E22);  // 00632E1C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00632E22 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00632E25 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00632E29 mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00632E2B mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00632E38);  // 00632E33 call 0x0011D640
    Push(c, 0x10u);  // 00632E38 push 0x10
    CallAt(c, R32(0x922928u), 0x00632E40);  // 00632E3A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00632E40 add esp, 0x04
    if (c.eax != 0) {  // 00632E45 jz 0x00632E60
        W32(c.eax, 0x7F4A1Cu);  // 00632E47 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x62D830u);  // 00632E4D mov dword ptr [eax+0x04], 0x62D830
        W32(c.eax + 0x8u, c.esi);  // 00632E54 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2u);  // 00632E57 mov dword ptr [eax+0x0C], 0x02
        goto loc_00632E62;  // 00632E5E jmp 0x00632E62
    }
    c.eax = 0u;  // 00632E60 xor eax, eax
loc_00632E62:
    Push(c, 0x0u);  // 00632E62 push 0x00
    Push(c, c.eax);  // 00632E64 push eax
    Push(c, c.esi);  // 00632E65 push esi
    Push(c, 0x0u);  // 00632E66 push 0x00
    Push(c, 0x0u);  // 00632E68 push 0x00
    Push(c, 0x0u);  // 00632E6A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00632E72);  // 00632E6C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00632E72 add esp, 0x18
    Push(c, 0x8114CCu);  // 00632E75 push 0x8114CC
    c.ecx = c.esp + 0x8u;  // 00632E7A lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00632E83);  // 00632E7E call 0x0011EB50
    Push(c, 0x0u);  // 00632E83 push 0x00
    Push(c, 0x0u);  // 00632E85 push 0x00
    Push(c, 0x0u);  // 00632E87 push 0x00
    c.edx = c.esp + 0x10u;  // 00632E89 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00632E8D push 0xD786B4C
    Push(c, c.edx);  // 00632E92 push edx
    W32(c.esp + 0x24u, 0x2u);  // 00632E93 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x9221C4u), 0x00632EA1);  // 00632E9B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00632EA1 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00632EA4 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00632EA8 mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00632EAA mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00632EB7);  // 00632EB2 call 0x0011D640
    Push(c, 0x10u);  // 00632EB7 push 0x10
    CallAt(c, R32(0x922928u), 0x00632EBF);  // 00632EB9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00632EBF add esp, 0x04
    if (c.eax != 0) {  // 00632EC4 jz 0x00632EDF
        W32(c.eax, 0x7F4A1Cu);  // 00632EC6 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x62D830u);  // 00632ECC mov dword ptr [eax+0x04], 0x62D830
        W32(c.eax + 0x8u, c.esi);  // 00632ED3 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x3u);  // 00632ED6 mov dword ptr [eax+0x0C], 0x03
        goto loc_00632EE1;  // 00632EDD jmp 0x00632EE1
    }
    c.eax = 0u;  // 00632EDF xor eax, eax
loc_00632EE1:
    Push(c, 0x0u);  // 00632EE1 push 0x00
    Push(c, c.eax);  // 00632EE3 push eax
    Push(c, c.esi);  // 00632EE4 push esi
    Push(c, 0x0u);  // 00632EE5 push 0x00
    Push(c, 0x0u);  // 00632EE7 push 0x00
    Push(c, 0x0u);  // 00632EE9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00632EF1);  // 00632EEB call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 00632EF1 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 00632EF5 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00632EF8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00632EFF pop esi
    c.esp = c.esp + 0x10u;  // 00632F00 add esp, 0x10
    return Ret(c);  // 00632F03 ret
}

// BroLvl_pianlupo_ShootingDroneTriggerThreads (00633130): calls Scr_GetEntArray ("shooting_drone_trig"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_ShootingDroneTriggerThreads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00633130 push 0xFFFFFFFF
    Push(c, 0x35625Bu);  // 00633132 push 0x35625B
    c.eax = R32(c.fs_base);  // 00633137 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0063313D push eax
    W32(c.fs_base, c.esp);  // 0063313E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00633145 sub esp, 0x10
    Push(c, c.ebx);  // 00633148 push ebx
    c.ebx = 0u;  // 00633149 xor ebx, ebx
    Push(c, c.esi);  // 0063314B push esi
    W32(c.esp + 0xCu, c.ebx);  // 0063314C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00633150 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00633154 mov [esp+0x14], ebx
    Push(c, 0x811568u);  // 00633158 push 0x811568
    c.ecx = c.esp + 0xCu;  // 0063315D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 00633161 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x0063316A);  // 00633165 call 0x0011EB50
    Push(c, c.ebx);  // 0063316A push ebx
    c.ecx = c.esp + 0x10u;  // 0063316B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0063316F push ecx
    c.eax = 0xD786B4Cu;  // 00633170 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00633175 push eax
    c.edx = c.esp + 0x14u;  // 00633176 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0063317A push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0063317B mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x00633185);  // 00633180 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00633185 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00633188 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0063318C mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00633195);  // 00633190 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00633195 mov ecx, [esp+0x14]
    c.eax = 0u;  // 00633199 xor eax, eax
    c.esi = 0u;  // 0063319B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0063319F setnle al
    if (c.eax == c.ebx) goto loc_00633211;  // 006331A4 jz 0x00633211
    Push(c, c.edi);  // 006331A6 push edi
loc_006331A7:
    if (c.esi < c.ecx) {  // 006331A9 jnb 0x006331B4
        c.eax = R32(c.esp + 0x10u);  // 006331AB mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 006331AF lea eax, [eax+esi*4]
        goto loc_006331CC;  // 006331B2 jmp 0x006331CC
    }
    c.eax = c.esi + 0x1u;  // 006331B4 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006331B7 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006331BA push ecx
    Push(c, c.eax);  // 006331BB push eax
    c.ecx = c.esp + 0x18u;  // 006331BC lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x006331C5);  // 006331C0 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 006331C5 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 006331C9 lea eax, [edx+esi*4]
loc_006331CC:
    c.edi = R32(c.eax);  // 006331CC mov edi, [eax]
    Push(c, 0xCu);  // 006331CE push 0x0C
    CallAt(c, R32(0x922928u), 0x006331D6);  // 006331D0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006331D6 add esp, 0x04
    if (c.eax != c.ebx) {  // 006331DB jz 0x006331EF
        W32(c.eax, 0x7F5BA0u);  // 006331DD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x62ED40u);  // 006331E3 mov dword ptr [eax+0x04], 0x62ED40
        W32(c.eax + 0x8u, c.edi);  // 006331EA mov [eax+0x08], edi
        goto loc_006331F1;  // 006331ED jmp 0x006331F1
    }
    c.eax = 0u;  // 006331EF xor eax, eax
loc_006331F1:
    Push(c, c.ebx);  // 006331F1 push ebx
    Push(c, c.eax);  // 006331F2 push eax
    Push(c, c.edi);  // 006331F3 push edi
    Push(c, c.ebx);  // 006331F4 push ebx
    Push(c, c.ebx);  // 006331F5 push ebx
    Push(c, c.ebx);  // 006331F6 push ebx
    CallAt(c, R32(0x92216Cu), 0x006331FD);  // 006331F7 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 006331FD mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 00633201 add esp, 0x18
    c.esi = c.esi + 1u;  // 00633204 inc esi
    c.eax = 0u;  // 00633205 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00633209 setl al
    if (c.eax != c.ebx) goto loc_006331A7;  // 0063320E jnz 0x006331A7
    c.edi = Pop(c);  // 00633210 pop edi
loc_00633211:
    c.eax = R32(0x921F04u);  // 00633211 mov eax, [0x00921F04]
    W8(c.eax + 0x858u, uint8_t(0x1u));  // 00633216 mov byte ptr [eax+0x858], 0x01
    c.eax = R32(c.esp + 0xCu);  // 0063321D mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 00633221 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00633224 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 0063322C pop ebx
    if (ua != ub) {  // 0063322D jz 0x00633238
        Push(c, c.eax);  // 0063322F push eax
        CallAt(c, 0x002F5E10, 0x00633235);  // 00633230 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00633235 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00633238 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0063323C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00633243 add esp, 0x1C
    return Ret(c);  // 00633246 ret
}

// BroLvl_pianlupo_StukaFlybys (00633830): calls DynArray_Resize4_PROLOGUE (5 times), DynArray_Resize4_PROLOGUE ("ff6Adone_firing"), the script interface's Scr_RandomInt ("ffF@dkramer_141"), ScrIface_Jump9E8 ("Piano_Stuka_1"), BroLvl_pianlupo_KeyTable_GetArrayOrAdd, DynArray_ReserveString_PROLOGUE, ScrIface_Jump9E8 ("Piano_Stuka_2"), BroLvl_pianlupo_KeyTable_GetArrayOrAdd, DynArray_ReserveString_PROLOGUE, ScrIface_Jump9E8 ("Piano_Stuka_3"), BroLvl_pianlupo_KeyTable_GetArrayOrAdd, DynArray_ReserveString_PROLOGUE, ScrIface_Jump9E8 ("Piano_Stuka_4"), BroLvl_pianlupo_KeyTable_GetArrayOrAdd, DynArray_ReserveString_PROLOGUE, ScrIface_Jump9E8 ("Stuka_By_Long"), BroLvl_pianlupo_KeyTable_GetArrayOrAdd, DynArray_ReserveString_PROLOGUE, ScrIface_Jump9E8 ("Stuka_By_5"), BroLvl_pianlupo_KeyTable_GetArrayOrAdd, DynArray_ReserveString_PROLOGUE, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize4_PROLOGUE, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_StukaFlybys(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00633830 push 0xFFFFFFFF
    Push(c, 0x3562C7u);  // 00633832 push 0x3562C7
    c.eax = R32(c.fs_base);  // 00633837 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0063383D push eax
    W32(c.fs_base, c.esp);  // 0063383E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00633845 sub esp, 0x0C
    Push(c, c.ebx);  // 00633848 push ebx
    Push(c, c.ebp);  // 00633849 push ebp
    Push(c, c.esi);  // 0063384A push esi
    c.esi = 0u;  // 0063384B xor esi, esi
    Push(c, c.edi);  // 0063384D push edi
    W32(c.esp + 0x10u, c.esi);  // 0063384E mov [esp+0x10], esi
    W32(c.esp + 0x14u, c.esi);  // 00633852 mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.esi);  // 00633856 mov [esp+0x18], esi
    Push(c, 0x4u);  // 0063385A push 0x04
    Push(c, 0x1u);  // 0063385C push 0x01
    c.ecx = c.esp + 0x18u;  // 0063385E lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.esi);  // 00633862 mov [esp+0x2C], esi
    CallAt(c, 0x0045CAD0, 0x0063386B);  // 00633866 call 0x0045CAD0
    ua = R32(c.esp + 0x18u); ub = 0x1u;
    c.ebx = R32(c.esp + 0x10u);  // 00633870 mov ebx, [esp+0x10]
    LoadSS(c, 0, R32(0x7F4DE8u));  // 00633874 movss xmm0, dword ptr [0x007F4DE8]
    W32(c.ebx, c.xmm[0].u[0]);  // 0063387C movss [ebx], xmm0
    if (ua <= ub) {  // 00633880 jnbe 0x00633893
        Push(c, 0x5u);  // 00633882 push 0x05
        Push(c, 0x2u);  // 00633884 push 0x02
        c.ecx = c.esp + 0x18u;  // 00633886 lea ecx, [esp+0x18]
        CallAt(c, 0x0045CAD0, 0x0063388F);  // 0063388A call 0x0045CAD0
        c.ebx = R32(c.esp + 0x10u);  // 0063388F mov ebx, [esp+0x10]
    }
    ua = R32(c.esp + 0x18u); ub = 0x2u;
    LoadSS(c, 0, R32(0x83ED78u));  // 00633898 movss xmm0, dword ptr [0x0083ED78]
    W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 006338A0 movss [ebx+0x04], xmm0
    if (ua <= ub) {  // 006338A5 jnbe 0x006338B8
        Push(c, 0x6u);  // 006338A7 push 0x06
        Push(c, 0x3u);  // 006338A9 push 0x03
        c.ecx = c.esp + 0x18u;  // 006338AB lea ecx, [esp+0x18]
        CallAt(c, 0x0045CAD0, 0x006338B4);  // 006338AF call 0x0045CAD0
        c.ebx = R32(c.esp + 0x10u);  // 006338B4 mov ebx, [esp+0x10]
    }
    ua = R32(c.esp + 0x18u); ub = 0x3u;
    LoadSS(c, 0, R32(0x805EC0u));  // 006338BD movss xmm0, dword ptr [0x00805EC0]
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 006338C5 movss [ebx+0x08], xmm0
    if (ua <= ub) {  // 006338CA jnbe 0x006338DD
        Push(c, 0x7u);  // 006338CC push 0x07
        Push(c, 0x4u);  // 006338CE push 0x04
        c.ecx = c.esp + 0x18u;  // 006338D0 lea ecx, [esp+0x18]
        CallAt(c, 0x0045CAD0, 0x006338D9);  // 006338D4 call 0x0045CAD0
        c.ebx = R32(c.esp + 0x10u);  // 006338D9 mov ebx, [esp+0x10]
    }
    ua = R32(c.esp + 0x18u); ub = 0x4u;
    LoadSS(c, 0, R32(0x83ED78u));  // 006338E2 movss xmm0, dword ptr [0x0083ED78]
    W32(c.ebx + 0xCu, c.xmm[0].u[0]);  // 006338EA movss [ebx+0x0C], xmm0
    if (ua <= ub) {  // 006338EF jnbe 0x00633902
        Push(c, 0x8u);  // 006338F1 push 0x08
        Push(c, 0x5u);  // 006338F3 push 0x05
        c.ecx = c.esp + 0x18u;  // 006338F5 lea ecx, [esp+0x18]
        CallAt(c, 0x0045CAD0, 0x006338FE);  // 006338F9 call 0x0045CAD0
        c.ebx = R32(c.esp + 0x10u);  // 006338FE mov ebx, [esp+0x10]
    }
    ua = R32(c.esp + 0x18u); ub = 0x5u;
    LoadSS(c, 0, R32(0x8115C8u));  // 00633907 movss xmm0, dword ptr [0x008115C8]
    W32(c.ebx + 0x10u, c.xmm[0].u[0]);  // 0063390F movss [ebx+0x10], xmm0
    if (ua <= ub) {  // 00633914 jnbe 0x00633927
        Push(c, 0x9u);  // 00633916 push 0x09
        Push(c, 0x6u);  // 00633918 push 0x06
        c.ecx = c.esp + 0x18u;  // 0063391A lea ecx, [esp+0x18]
        CallAt(c, 0x0045CAD0, 0x00633923);  // 0063391E call 0x0045CAD0
        c.ebx = R32(c.esp + 0x10u);  // 00633923 mov ebx, [esp+0x10]
    }
    c.ebp = R32(c.esp + 0x34u);  // 00633927 mov ebp, [esp+0x34]
    ua = c.ebp; ub = 0xFFFFFFFFu;
    LoadSS(c, 0, R32(0x7FE9F0u));  // 0063392E movss xmm0, dword ptr [0x007FE9F0]
    W32(c.ebx + 0x14u, c.xmm[0].u[0]);  // 00633936 movss [ebx+0x14], xmm0
    if (ua == ub) {  // 0063393B jnz 0x0063394A
        Push(c, 0x5u);  // 0063393D push 0x05
        CallAt(c, R32(0x92222Cu), 0x00633945);  // 0063393F call [0x0092222C]
        c.esp = c.esp + 0x4u;  // 00633945 add esp, 0x04
        c.ebp = c.eax;  // 00633948 mov ebp, eax
    }
    c.edi = R32(c.esp + 0x2Cu);  // 0063394A mov edi, [esp+0x2C]
    Push(c, 0x8115B8u);  // 0063394E push 0x8115B8
    Push(c, c.edi);  // 00633953 push edi
    CallAt(c, 0x0011DB20, 0x00633959);  // 00633954 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00633959 add esp, 0x04
    if (c.eax == c.esi) {  // 0063395E jnz 0x00633965
        c.eax = 0x922E94u;  // 00633960 mov eax, 0x922E94
    }
    Push(c, 0xB910AEBAu);  // 00633965 push 0xB910AEBA
    c.ecx = c.eax;  // 0063396A mov ecx, eax
    CallAt(c, 0x00660960, 0x00633971);  // 0063396C call 0x00660960
    c.esi = c.eax;  // 00633971 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00633973 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 00633978 jnbe 0x00633985
        Push(c, 0x4u);  // 0063397A push 0x04
        Push(c, 0x1u);  // 0063397C push 0x01
        c.ecx = c.esi;  // 0063397E mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00633985);  // 00633980 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00633985 mov ecx, [esi]
    CallAt(c, 0x0011DD20, 0x0063398C);  // 00633987 call 0x0011DD20
    Push(c, 0x8115A8u);  // 0063398C push 0x8115A8
    Push(c, c.edi);  // 00633991 push edi
    CallAt(c, 0x0011DB20, 0x00633997);  // 00633992 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00633997 add esp, 0x04
    if (c.eax == 0) {  // 0063399C jnz 0x006339A3
        c.eax = 0x922E94u;  // 0063399E mov eax, 0x922E94
    }
    Push(c, 0xB910AEBAu);  // 006339A3 push 0xB910AEBA
    c.ecx = c.eax;  // 006339A8 mov ecx, eax
    CallAt(c, 0x00660960, 0x006339AF);  // 006339AA call 0x00660960
    c.esi = c.eax;  // 006339AF mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 006339B5 jnbe 0x006339C2
        Push(c, 0x5u);  // 006339B7 push 0x05
        Push(c, 0x2u);  // 006339B9 push 0x02
        c.ecx = c.esi;  // 006339BB mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x006339C2);  // 006339BD call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 006339C2 mov ecx, [esi]
    c.ecx = c.ecx + 0x4u;  // 006339C4 add ecx, 0x04
    CallAt(c, 0x0011DD20, 0x006339CC);  // 006339C7 call 0x0011DD20
    Push(c, 0x811598u);  // 006339CC push 0x811598
    Push(c, c.edi);  // 006339D1 push edi
    CallAt(c, 0x0011DB20, 0x006339D7);  // 006339D2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006339D7 add esp, 0x04
    if (c.eax == 0) {  // 006339DC jnz 0x006339E3
        c.eax = 0x922E94u;  // 006339DE mov eax, 0x922E94
    }
    Push(c, 0xB910AEBAu);  // 006339E3 push 0xB910AEBA
    c.ecx = c.eax;  // 006339E8 mov ecx, eax
    CallAt(c, 0x00660960, 0x006339EF);  // 006339EA call 0x00660960
    c.esi = c.eax;  // 006339EF mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 006339F5 jnbe 0x00633A02
        Push(c, 0x6u);  // 006339F7 push 0x06
        Push(c, 0x3u);  // 006339F9 push 0x03
        c.ecx = c.esi;  // 006339FB mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00633A02);  // 006339FD call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00633A02 mov ecx, [esi]
    c.ecx = c.ecx + 0x8u;  // 00633A04 add ecx, 0x08
    CallAt(c, 0x0011DD20, 0x00633A0C);  // 00633A07 call 0x0011DD20
    Push(c, 0x811588u);  // 00633A0C push 0x811588
    Push(c, c.edi);  // 00633A11 push edi
    CallAt(c, 0x0011DB20, 0x00633A17);  // 00633A12 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00633A17 add esp, 0x04
    if (c.eax == 0) {  // 00633A1C jnz 0x00633A23
        c.eax = 0x922E94u;  // 00633A1E mov eax, 0x922E94
    }
    Push(c, 0xB910AEBAu);  // 00633A23 push 0xB910AEBA
    c.ecx = c.eax;  // 00633A28 mov ecx, eax
    CallAt(c, 0x00660960, 0x00633A2F);  // 00633A2A call 0x00660960
    c.esi = c.eax;  // 00633A2F mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x3u) {  // 00633A35 jnbe 0x00633A42
        Push(c, 0x7u);  // 00633A37 push 0x07
        Push(c, 0x4u);  // 00633A39 push 0x04
        c.ecx = c.esi;  // 00633A3B mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00633A42);  // 00633A3D call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00633A42 mov ecx, [esi]
    c.ecx = c.ecx + 0xCu;  // 00633A44 add ecx, 0x0C
    CallAt(c, 0x0011DD20, 0x00633A4C);  // 00633A47 call 0x0011DD20
    Push(c, 0x7FD4CCu);  // 00633A4C push 0x7FD4CC
    Push(c, c.edi);  // 00633A51 push edi
    CallAt(c, 0x0011DB20, 0x00633A57);  // 00633A52 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00633A57 add esp, 0x04
    if (c.eax == 0) {  // 00633A5C jnz 0x00633A63
        c.eax = 0x922E94u;  // 00633A5E mov eax, 0x922E94
    }
    Push(c, 0xB910AEBAu);  // 00633A63 push 0xB910AEBA
    c.ecx = c.eax;  // 00633A68 mov ecx, eax
    CallAt(c, 0x00660960, 0x00633A6F);  // 00633A6A call 0x00660960
    c.esi = c.eax;  // 00633A6F mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x4u) {  // 00633A75 jnbe 0x00633A82
        Push(c, 0x8u);  // 00633A77 push 0x08
        Push(c, 0x5u);  // 00633A79 push 0x05
        c.ecx = c.esi;  // 00633A7B mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00633A82);  // 00633A7D call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00633A82 mov ecx, [esi]
    c.ecx = c.ecx + 0x10u;  // 00633A84 add ecx, 0x10
    CallAt(c, 0x0011DD20, 0x00633A8C);  // 00633A87 call 0x0011DD20
    Push(c, 0x81157Cu);  // 00633A8C push 0x81157C
    Push(c, c.edi);  // 00633A91 push edi
    CallAt(c, 0x0011DB20, 0x00633A97);  // 00633A92 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00633A97 add esp, 0x04
    if (c.eax == 0) {  // 00633A9C jnz 0x00633AA3
        c.eax = 0x922E94u;  // 00633A9E mov eax, 0x922E94
    }
    Push(c, 0xB910AEBAu);  // 00633AA3 push 0xB910AEBA
    c.ecx = c.eax;  // 00633AA8 mov ecx, eax
    CallAt(c, 0x00660960, 0x00633AAF);  // 00633AAA call 0x00660960
    c.esi = c.eax;  // 00633AAF mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x5u) {  // 00633AB5 jnbe 0x00633AC2
        Push(c, 0x9u);  // 00633AB7 push 0x09
        Push(c, 0x6u);  // 00633AB9 push 0x06
        c.ecx = c.esi;  // 00633ABB mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00633AC2);  // 00633ABD call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00633AC2 mov ecx, [esi]
    c.ecx = c.ecx + 0x14u;  // 00633AC4 add ecx, 0x14
    CallAt(c, 0x0011DD20, 0x00633ACC);  // 00633AC7 call 0x0011DD20
    Push(c, c.edi);  // 00633ACC push edi
    CallAt(c, 0x0011DB20, 0x00633AD2);  // 00633ACD call 0x0011DB20
    c.esi = c.eax;  // 00633AD2 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00633AD4 add esp, 0x04
    if (c.esi == 0) {  // 00633AD9 jnz 0x00633AE0
        c.esi = 0x922E94u;  // 00633ADB mov esi, 0x922E94
    }
    Push(c, 0x77C745B5u);  // 00633AE0 push 0x77C745B5
    c.ecx = c.esi;  // 00633AE5 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00633AEC);  // 00633AE7 call 0x0011DB70
    if (c.eax == 0) {  // 00633AEE jnz 0x00633B0F
        LoadSS(c, 0, R32(0x922EACu));  // 00633AF0 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00633AF8 movss [esp+0x34], xmm0
        c.eax = R32(c.esp + 0x34u);  // 00633AFE mov eax, [esp+0x34]
        Push(c, c.eax);  // 00633B02 push eax
        Push(c, 0x77C745B5u);  // 00633B03 push 0x77C745B5
        c.ecx = c.esi;  // 00633B08 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00633B0F);  // 00633B0A call 0x0011EA10
    }
    ua = c.ebp; ub = R32(0x922EC0u);
    c.xmm[0].f[0] = float(int32_t(c.ebp));  // 00633B15 cvtsi2ss xmm0, ebp
    if (ua == ub) {  // 00633B19 jnz 0x00633B23
        LoadSS(c, 0, R32(0x922EACu));  // 00633B1B movss xmm0, dword ptr [0x00922EAC]
    }
    W32(c.eax, c.xmm[0].u[0]);  // 00633B23 movss [eax], xmm0
    if (c.ebp >= R32(c.esp + 0x18u)) {  // 00633B2B jb 0x00633B42
        c.ecx = c.ebp + 0x4u;  // 00633B2D lea ecx, [ebp+0x04]
        Push(c, c.ecx);  // 00633B30 push ecx
        c.edx = c.ebp + 0x1u;  // 00633B31 lea edx, [ebp+0x01]
        Push(c, c.edx);  // 00633B34 push edx
        c.ecx = c.esp + 0x18u;  // 00633B35 lea ecx, [esp+0x18]
        CallAt(c, 0x0045CAD0, 0x00633B3E);  // 00633B39 call 0x0045CAD0
        c.ebx = R32(c.esp + 0x10u);  // 00633B3E mov ebx, [esp+0x10]
    }
    c.ecx = R32(c.esp + 0x30u);  // 00633B42 mov ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 00633B46 mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00633B4A movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE64u));  // 00633B50 mulss xmm0, [0x0083EE64]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00633B58 movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 00633B5E mov edx, [esp+0x34]
    LoadSS(c, 0, R32(c.ebx + c.ebp * 4));  // 00633B62 movss xmm0, dword ptr [ebx+ebp*4]
    c.eax = c.ebx + c.ebp * 4;  // 00633B67 lea eax, [ebx+ebp*4]
    W32(c.esp + 0x34u, c.edx);  // 00633B6A mov [esp+0x34], edx
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 00633B6E movss xmm1, dword ptr [esp+0x34]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00633B74 mulss xmm1, xmm0
    Push(c, c.edi);  // 00633B78 push edi
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 00633B79 movss [esp+0x30], xmm1
    CallAt(c, 0x0011DB20, 0x00633B84);  // 00633B7F call 0x0011DB20
    c.esi = c.eax;  // 00633B84 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00633B86 add esp, 0x04
    if (c.esi == 0) {  // 00633B8B jnz 0x00633B92
        c.esi = 0x922E94u;  // 00633B8D mov esi, 0x922E94
    }
    Push(c, 0x703296F4u);  // 00633B92 push 0x703296F4
    c.ecx = c.esi;  // 00633B97 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00633B9E);  // 00633B99 call 0x0011DB70
    if (c.eax == 0) {  // 00633BA0 jnz 0x00633BC1
        LoadSS(c, 0, R32(0x922EACu));  // 00633BA2 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00633BAA movss [esp+0x34], xmm0
        c.eax = R32(c.esp + 0x34u);  // 00633BB0 mov eax, [esp+0x34]
        Push(c, c.eax);  // 00633BB4 push eax
        Push(c, 0x703296F4u);  // 00633BB5 push 0x703296F4
        c.ecx = c.esi;  // 00633BBA mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00633BC1);  // 00633BBC call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 00633BC1 mov ecx, [esp+0x2C]
    Push(c, 0xCu);  // 00633BC5 push 0x0C
    W32(c.eax, c.ecx);  // 00633BC7 mov [eax], ecx
    CallAt(c, R32(0x922928u), 0x00633BCF);  // 00633BC9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00633BCF add esp, 0x04
    if (c.eax != 0) {  // 00633BD4 jz 0x00633BE8
        W32(c.eax, 0x7F5BA0u);  // 00633BD6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x62F170u);  // 00633BDC mov dword ptr [eax+0x04], 0x62F170
        W32(c.eax + 0x8u, c.edi);  // 00633BE3 mov [eax+0x08], edi
        goto loc_00633BEA;  // 00633BE6 jmp 0x00633BEA
    }
    c.eax = 0u;  // 00633BE8 xor eax, eax
loc_00633BEA:
    Push(c, 0x0u);  // 00633BEA push 0x00
    Push(c, c.eax);  // 00633BEC push eax
    Push(c, c.edi);  // 00633BED push edi
    Push(c, 0x0u);  // 00633BEE push 0x00
    Push(c, 0x0u);  // 00633BF0 push 0x00
    Push(c, 0x0u);  // 00633BF2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00633BFA);  // 00633BF4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00633BFA add esp, 0x18
    ua = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00633BFF mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != 0) {  // 00633C07 jz 0x00633C12
        Push(c, c.ebx);  // 00633C09 push ebx
        CallAt(c, 0x002F5E10, 0x00633C0F);  // 00633C0A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00633C0F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00633C12 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 00633C16 pop edi
    c.esi = Pop(c);  // 00633C17 pop esi
    c.ebp = Pop(c);  // 00633C18 pop ebp
    W32(c.fs_base, c.ecx);  // 00633C19 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00633C20 pop ebx
    c.esp = c.esp + 0x18u;  // 00633C21 add esp, 0x18
    return Ret(c);  // 00633C24 ret
}

// Bro_pianlupo__event8_init (00636DF0): calls the script interface's GScr_GetEntArray ("ev8_init_trig"), Scr_HashName ("piano_lupo::event8_init"), the script interface's GScr_GetEntVar, Scr_HashName ("objective 18 complete"), the script interface's Scr_QueueNotify (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_HashName ("naval guy move up 9b"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev8_init_trig"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Bro_pianlupo__event8_init(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00636DF0 push 0xFFFFFFFF
    Push(c, 0x3563FBu);  // 00636DF2 push 0x3563FB
    c.eax = R32(c.fs_base);  // 00636DF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00636DFD push eax
    W32(c.fs_base, c.esp);  // 00636DFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00636E05 sub esp, 0x0C
    Push(c, c.esi);  // 00636E08 push esi
    Push(c, 0x8116E8u);  // 00636E09 push 0x8116E8
    c.ecx = c.esp + 0x8u;  // 00636E0E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00636E17);  // 00636E12 call 0x0011EB50
    Push(c, 0x0u);  // 00636E17 push 0x00
    Push(c, 0x0u);  // 00636E19 push 0x00
    Push(c, 0x0u);  // 00636E1B push 0x00
    c.eax = c.esp + 0x10u;  // 00636E1D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00636E21 push 0xD786B4C
    Push(c, c.eax);  // 00636E26 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00636E27 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00636E35);  // 00636E2F call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 00636E35 lea ecx, [esp+0x20]
    Push(c, 0x8116D0u);  // 00636E39 push 0x8116D0
    Push(c, c.ecx);  // 00636E3E push ecx
    c.esi = c.eax;  // 00636E3F mov esi, eax
    CallAt(c, 0x0011D890, 0x00636E46);  // 00636E41 call 0x0011D890
    c.eax = R32(c.eax);  // 00636E46 mov eax, [eax]
    Push(c, c.eax);  // 00636E48 push eax
    Push(c, 0xE2A210CFu);  // 00636E49 push 0xE2A210CF
    Push(c, c.esi);  // 00636E4E push esi
    CallAt(c, R32(0x9221C0u), 0x00636E55);  // 00636E4F call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00636E55 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 00636E58 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00636E5C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00636E69);  // 00636E64 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00636E69 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00636E70 jz 0x00636E77
        c.esi = c.eax + 0x4u;  // 00636E72 lea esi, [eax+0x04]
        goto loc_00636E79;  // 00636E75 jmp 0x00636E79
    }
    c.esi = 0u;  // 00636E77 xor esi, esi
loc_00636E79:
    c.edx = c.esp + 0xCu;  // 00636E79 lea edx, [esp+0x0C]
    Push(c, 0x8116B8u);  // 00636E7D push 0x8116B8
    Push(c, c.edx);  // 00636E82 push edx
    CallAt(c, 0x0011D890, 0x00636E88);  // 00636E83 call 0x0011D890
    c.eax = R32(c.eax);  // 00636E88 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00636E8A mov ecx, [esi]
    Push(c, c.eax);  // 00636E8C push eax
    Push(c, c.ecx);  // 00636E8D push ecx
    CallAt(c, R32(0x9221A4u), 0x00636E94);  // 00636E8E call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00636E94 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 00636E99 add esp, 0x10
    if (c.eax != 0) {  // 00636E9E jz 0x00636EA5
        c.eax = c.eax + 0x4u;  // 00636EA0 add eax, 0x04
        goto loc_00636EA7;  // 00636EA3 jmp 0x00636EA7
    }
    c.eax = 0u;  // 00636EA5 xor eax, eax
loc_00636EA7:
    c.eax = R32(c.eax);  // 00636EA7 mov eax, [eax]
    Push(c, 0xED2791B3u);  // 00636EA9 push 0xED2791B3
    Push(c, c.eax);  // 00636EAE push eax
    CallAt(c, R32(0x9221A4u), 0x00636EB5);  // 00636EAF call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00636EB5 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00636EBA add esp, 0x08
    if (c.eax != 0) {  // 00636EBF jz 0x00636EC6
        c.eax = c.eax + 0x4u;  // 00636EC1 add eax, 0x04
        goto loc_00636EC8;  // 00636EC4 jmp 0x00636EC8
    }
    c.eax = 0u;  // 00636EC6 xor eax, eax
loc_00636EC8:
    c.esi = R32(c.eax);  // 00636EC8 mov esi, [eax]
    Push(c, 0xCu);  // 00636ECA push 0x0C
    CallAt(c, R32(0x922928u), 0x00636ED2);  // 00636ECC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00636ED2 add esp, 0x04
    if (c.eax != 0) {  // 00636ED7 jz 0x00636EEB
        W32(c.eax, 0x7F5BA0u);  // 00636ED9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x632C80u);  // 00636EDF mov dword ptr [eax+0x04], 0x632C80
        W32(c.eax + 0x8u, c.esi);  // 00636EE6 mov [eax+0x08], esi
        goto loc_00636EED;  // 00636EE9 jmp 0x00636EED
    }
    c.eax = 0u;  // 00636EEB xor eax, eax
loc_00636EED:
    Push(c, 0x0u);  // 00636EED push 0x00
    Push(c, c.eax);  // 00636EEF push eax
    Push(c, c.esi);  // 00636EF0 push esi
    Push(c, 0x0u);  // 00636EF1 push 0x00
    Push(c, 0x0u);  // 00636EF3 push 0x00
    Push(c, 0x0u);  // 00636EF5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00636EFD);  // 00636EF7 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00636EFD mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00636F02 add esp, 0x18
    if (c.eax != 0) {  // 00636F07 jz 0x00636F0E
        c.eax = c.eax + 0x4u;  // 00636F09 add eax, 0x04
        goto loc_00636F10;  // 00636F0C jmp 0x00636F10
    }
    c.eax = 0u;  // 00636F0E xor eax, eax
loc_00636F10:
    c.esi = R32(c.eax);  // 00636F10 mov esi, [eax]
    Push(c, 0xCu);  // 00636F12 push 0x0C
    CallAt(c, R32(0x922928u), 0x00636F1A);  // 00636F14 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00636F1A add esp, 0x04
    if (c.eax != 0) {  // 00636F1F jz 0x00636F33
        W32(c.eax, 0x7F5BA0u);  // 00636F21 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x632D60u);  // 00636F27 mov dword ptr [eax+0x04], 0x632D60
        W32(c.eax + 0x8u, c.esi);  // 00636F2E mov [eax+0x08], esi
        goto loc_00636F35;  // 00636F31 jmp 0x00636F35
    }
    c.eax = 0u;  // 00636F33 xor eax, eax
loc_00636F35:
    Push(c, 0x0u);  // 00636F35 push 0x00
    Push(c, c.eax);  // 00636F37 push eax
    Push(c, c.esi);  // 00636F38 push esi
    Push(c, 0x0u);  // 00636F39 push 0x00
    Push(c, 0x0u);  // 00636F3B push 0x00
    Push(c, 0x0u);  // 00636F3D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00636F45);  // 00636F3F call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00636F45 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00636F4A add esp, 0x18
    if (c.eax != 0) {  // 00636F4F jz 0x00636F56
        c.eax = c.eax + 0x4u;  // 00636F51 add eax, 0x04
        goto loc_00636F58;  // 00636F54 jmp 0x00636F58
    }
    c.eax = 0u;  // 00636F56 xor eax, eax
loc_00636F58:
    c.esi = R32(c.eax);  // 00636F58 mov esi, [eax]
    Push(c, 0xCu);  // 00636F5A push 0x0C
    CallAt(c, R32(0x922928u), 0x00636F62);  // 00636F5C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00636F62 add esp, 0x04
    if (c.eax != 0) {  // 00636F67 jz 0x00636F7B
        W32(c.eax, 0x7F5BA0u);  // 00636F69 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x633130u);  // 00636F6F mov dword ptr [eax+0x04], 0x633130
        W32(c.eax + 0x8u, c.esi);  // 00636F76 mov [eax+0x08], esi
        goto loc_00636F7D;  // 00636F79 jmp 0x00636F7D
    }
    c.eax = 0u;  // 00636F7B xor eax, eax
loc_00636F7D:
    Push(c, 0x0u);  // 00636F7D push 0x00
    Push(c, c.eax);  // 00636F7F push eax
    Push(c, c.esi);  // 00636F80 push esi
    Push(c, 0x0u);  // 00636F81 push 0x00
    Push(c, 0x0u);  // 00636F83 push 0x00
    Push(c, 0x0u);  // 00636F85 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00636F8D);  // 00636F87 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00636F8D mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00636F92 add esp, 0x18
    if (c.eax != 0) {  // 00636F97 jz 0x00636F9E
        c.eax = c.eax + 0x4u;  // 00636F99 add eax, 0x04
        goto loc_00636FA0;  // 00636F9C jmp 0x00636FA0
    }
    c.eax = 0u;  // 00636F9E xor eax, eax
loc_00636FA0:
    c.esi = R32(c.eax);  // 00636FA0 mov esi, [eax]
    Push(c, 0xCu);  // 00636FA2 push 0x0C
    CallAt(c, R32(0x922928u), 0x00636FAA);  // 00636FA4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00636FAA add esp, 0x04
    if (c.eax != 0) {  // 00636FAF jz 0x00636FC3
        W32(c.eax, 0x7F5BA0u);  // 00636FB1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x621B80u);  // 00636FB7 mov dword ptr [eax+0x04], 0x621B80
        W32(c.eax + 0x8u, c.esi);  // 00636FBE mov [eax+0x08], esi
        goto loc_00636FC5;  // 00636FC1 jmp 0x00636FC5
    }
    c.eax = 0u;  // 00636FC3 xor eax, eax
loc_00636FC5:
    Push(c, 0x0u);  // 00636FC5 push 0x00
    Push(c, c.eax);  // 00636FC7 push eax
    Push(c, c.esi);  // 00636FC8 push esi
    Push(c, 0x0u);  // 00636FC9 push 0x00
    Push(c, 0x0u);  // 00636FCB push 0x00
    Push(c, 0x0u);  // 00636FCD push 0x00
    CallAt(c, R32(0x92216Cu), 0x00636FD5);  // 00636FCF call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00636FD5 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00636FDA add esp, 0x18
    if (c.eax != 0) {  // 00636FDF jz 0x00636FE6
        c.esi = c.eax + 0x4u;  // 00636FE1 lea esi, [eax+0x04]
        goto loc_00636FE8;  // 00636FE4 jmp 0x00636FE8
    }
    c.esi = 0u;  // 00636FE6 xor esi, esi
loc_00636FE8:
    c.eax = c.esp + 0xCu;  // 00636FE8 lea eax, [esp+0x0C]
    Push(c, 0x80E158u);  // 00636FEC push 0x80E158
    Push(c, c.eax);  // 00636FF1 push eax
    CallAt(c, 0x0011D890, 0x00636FF7);  // 00636FF2 call 0x0011D890
    c.eax = R32(c.eax);  // 00636FF7 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00636FF9 mov ecx, [esi]
    Push(c, c.eax);  // 00636FFB push eax
    Push(c, c.ecx);  // 00636FFC push ecx
    CallAt(c, R32(0x9221A4u), 0x00637003);  // 00636FFD call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00637003 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 00637008 add esp, 0x10
    if (c.eax != 0) {  // 0063700D jz 0x00637014
        c.eax = c.eax + 0x4u;  // 0063700F add eax, 0x04
        goto loc_00637016;  // 00637012 jmp 0x00637016
    }
    c.eax = 0u;  // 00637014 xor eax, eax
loc_00637016:
    c.esi = R32(c.eax);  // 00637016 mov esi, [eax]
    Push(c, 0xCu);  // 00637018 push 0x0C
    CallAt(c, R32(0x922928u), 0x00637020);  // 0063701A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00637020 add esp, 0x04
    if (c.eax != 0) {  // 00637025 jz 0x00637039
        W32(c.eax, 0x7F5BA0u);  // 00637027 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x621920u);  // 0063702D mov dword ptr [eax+0x04], 0x621920
        W32(c.eax + 0x8u, c.esi);  // 00637034 mov [eax+0x08], esi
        goto loc_0063703B;  // 00637037 jmp 0x0063703B
    }
    c.eax = 0u;  // 00637039 xor eax, eax
loc_0063703B:
    Push(c, 0x0u);  // 0063703B push 0x00
    Push(c, c.eax);  // 0063703D push eax
    Push(c, c.esi);  // 0063703E push esi
    Push(c, 0x0u);  // 0063703F push 0x00
    Push(c, 0x0u);  // 00637041 push 0x00
    Push(c, 0x0u);  // 00637043 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063704B);  // 00637045 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063704B add esp, 0x18
    Push(c, 0x8116E8u);  // 0063704E push 0x8116E8
    c.ecx = c.esp + 0xCu;  // 00637053 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0063705C);  // 00637057 call 0x0011EB50
    Push(c, 0x0u);  // 0063705C push 0x00
    Push(c, 0x0u);  // 0063705E push 0x00
    Push(c, 0x0u);  // 00637060 push 0x00
    c.ecx = c.esp + 0x14u;  // 00637062 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00637066 push 0xD786B4C
    Push(c, c.ecx);  // 0063706B push ecx
    W32(c.esp + 0x2Cu, 0x1u);  // 0063706C mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0063707A);  // 00637074 call [0x009221C4]
    Push(c, 0xCu);  // 0063707A push 0x0C
    c.esi = c.eax;  // 0063707C mov esi, eax
    CallAt(c, R32(0x922928u), 0x00637084);  // 0063707E call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00637084 add esp, 0x18
    if (c.eax != 0) {  // 00637089 jz 0x0063709D
        W32(c.eax, 0x7F5BA0u);  // 0063708B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 00637091 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 00637098 mov [eax+0x08], esi
        goto loc_0063709F;  // 0063709B jmp 0x0063709F
    }
    c.eax = 0u;  // 0063709D xor eax, eax
loc_0063709F:
    Push(c, 0x0u);  // 0063709F push 0x00
    Push(c, c.eax);  // 006370A1 push eax
    Push(c, c.esi);  // 006370A2 push esi
    Push(c, 0x0u);  // 006370A3 push 0x00
    Push(c, 0x0u);  // 006370A5 push 0x00
    Push(c, 0x0u);  // 006370A7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006370AF);  // 006370A9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006370AF add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 006370B2 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006370B6 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006370C3);  // 006370BE call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006370C3 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 006370C7 pop esi
    W32(c.fs_base, c.ecx);  // 006370C8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 006370CF add esp, 0x18
    return Ret(c);  // 006370D2 ret
}

// Bro_pianlupo__event5_tank_event (006410B0): calls the script interface's GScr_GetEntArray ("ev5_tank_event_trig"), Scr_HashName ("piano_lupo::event5_tank_event"), the script interface's GScr_GetEntVar, the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_MVT_02_HustleItUp"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev5_tank_event_trig"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Bro_pianlupo__event5_tank_event(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006410B0 push 0xFFFFFFFF
    Push(c, 0x357091u);  // 006410B2 push 0x357091
    c.eax = R32(c.fs_base);  // 006410B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006410BD push eax
    W32(c.fs_base, c.esp);  // 006410BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006410C5 sub esp, 0x0C
    Push(c, c.esi);  // 006410C8 push esi
    Push(c, 0x812198u);  // 006410C9 push 0x812198
    c.ecx = c.esp + 0x8u;  // 006410CE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006410D7);  // 006410D2 call 0x0011EB50
    Push(c, 0x0u);  // 006410D7 push 0x00
    Push(c, 0x0u);  // 006410D9 push 0x00
    Push(c, 0x0u);  // 006410DB push 0x00
    c.eax = c.esp + 0x10u;  // 006410DD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006410E1 push 0xD786B4C
    Push(c, c.eax);  // 006410E6 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006410E7 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006410F5);  // 006410EF call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 006410F5 lea ecx, [esp+0x20]
    Push(c, 0x812178u);  // 006410F9 push 0x812178
    Push(c, c.ecx);  // 006410FE push ecx
    c.esi = c.eax;  // 006410FF mov esi, eax
    CallAt(c, 0x0011D890, 0x00641106);  // 00641101 call 0x0011D890
    c.eax = R32(c.eax);  // 00641106 mov eax, [eax]
    Push(c, c.eax);  // 00641108 push eax
    Push(c, 0xE2A210CFu);  // 00641109 push 0xE2A210CF
    Push(c, c.esi);  // 0064110E push esi
    CallAt(c, R32(0x9221C0u), 0x00641115);  // 0064110F call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00641115 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 00641118 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0064111C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00641129);  // 00641124 call 0x0011D640
    Push(c, 0x7F5948u);  // 00641129 push 0x7F5948
    c.ecx = c.esp + 0x8u;  // 0064112E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00641137);  // 00641132 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00641137 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0064113D mov eax, [edx+0x854]
    Push(c, 0x0u);  // 00641143 push 0x00
    Push(c, 0x0u);  // 00641145 push 0x00
    c.ecx = c.esp + 0xCu;  // 00641147 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0064114B push ecx
    Push(c, c.eax);  // 0064114C push eax
    W32(c.esp + 0x28u, 0x1u);  // 0064114D mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x92220Cu), 0x0064115B);  // 00641155 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0064115B add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0064115E lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00641162 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0064116F);  // 0064116A call 0x0011D640
    c.eax = R32(0x921F04u);  // 0064116F mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00641176 jz 0x0064117D
        c.eax = c.eax + 0x4u;  // 00641178 add eax, 0x04
        goto loc_0064117F;  // 0064117B jmp 0x0064117F
    }
    c.eax = 0u;  // 0064117D xor eax, eax
loc_0064117F:
    c.esi = R32(c.eax);  // 0064117F mov esi, [eax]
    Push(c, 0xCu);  // 00641181 push 0x0C
    CallAt(c, R32(0x922928u), 0x00641189);  // 00641183 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00641189 add esp, 0x04
    if (c.eax != 0) {  // 0064118E jz 0x006411A2
        W32(c.eax, 0x7F5BA0u);  // 00641190 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x631C40u);  // 00641196 mov dword ptr [eax+0x04], 0x631C40
        W32(c.eax + 0x8u, c.esi);  // 0064119D mov [eax+0x08], esi
        goto loc_006411A4;  // 006411A0 jmp 0x006411A4
    }
    c.eax = 0u;  // 006411A2 xor eax, eax
loc_006411A4:
    Push(c, 0x0u);  // 006411A4 push 0x00
    Push(c, c.eax);  // 006411A6 push eax
    Push(c, c.esi);  // 006411A7 push esi
    Push(c, 0x0u);  // 006411A8 push 0x00
    Push(c, 0x0u);  // 006411AA push 0x00
    Push(c, 0x0u);  // 006411AC push 0x00
    CallAt(c, R32(0x92216Cu), 0x006411B4);  // 006411AE call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006411B4 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006411B9 add esp, 0x18
    if (c.eax != 0) {  // 006411BE jz 0x006411C5
        c.eax = c.eax + 0x4u;  // 006411C0 add eax, 0x04
        goto loc_006411C7;  // 006411C3 jmp 0x006411C7
    }
    c.eax = 0u;  // 006411C5 xor eax, eax
loc_006411C7:
    c.esi = R32(c.eax);  // 006411C7 mov esi, [eax]
    Push(c, 0xCu);  // 006411C9 push 0x0C
    CallAt(c, R32(0x922928u), 0x006411D1);  // 006411CB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006411D1 add esp, 0x04
    if (c.eax != 0) {  // 006411D6 jz 0x006411EA
        W32(c.eax, 0x7F5BA0u);  // 006411D8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61F9F0u);  // 006411DE mov dword ptr [eax+0x04], 0x61F9F0
        W32(c.eax + 0x8u, c.esi);  // 006411E5 mov [eax+0x08], esi
        goto loc_006411EC;  // 006411E8 jmp 0x006411EC
    }
    c.eax = 0u;  // 006411EA xor eax, eax
loc_006411EC:
    Push(c, 0x0u);  // 006411EC push 0x00
    Push(c, c.eax);  // 006411EE push eax
    Push(c, c.esi);  // 006411EF push esi
    Push(c, 0x0u);  // 006411F0 push 0x00
    Push(c, 0x0u);  // 006411F2 push 0x00
    Push(c, 0x0u);  // 006411F4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006411FC);  // 006411F6 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006411FC mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00641201 add esp, 0x18
    if (c.eax != 0) {  // 00641206 jz 0x0064120D
        c.eax = c.eax + 0x4u;  // 00641208 add eax, 0x04
        goto loc_0064120F;  // 0064120B jmp 0x0064120F
    }
    c.eax = 0u;  // 0064120D xor eax, eax
loc_0064120F:
    c.esi = R32(c.eax);  // 0064120F mov esi, [eax]
    Push(c, 0xCu);  // 00641211 push 0x0C
    CallAt(c, R32(0x922928u), 0x00641219);  // 00641213 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00641219 add esp, 0x04
    if (c.eax != 0) {  // 0064121E jz 0x00641232
        W32(c.eax, 0x7F5BA0u);  // 00641220 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x62A850u);  // 00641226 mov dword ptr [eax+0x04], 0x62A850
        W32(c.eax + 0x8u, c.esi);  // 0064122D mov [eax+0x08], esi
        goto loc_00641234;  // 00641230 jmp 0x00641234
    }
    c.eax = 0u;  // 00641232 xor eax, eax
loc_00641234:
    Push(c, 0x0u);  // 00641234 push 0x00
    Push(c, c.eax);  // 00641236 push eax
    Push(c, c.esi);  // 00641237 push esi
    Push(c, 0x0u);  // 00641238 push 0x00
    Push(c, 0x0u);  // 0064123A push 0x00
    Push(c, 0x0u);  // 0064123C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00641244);  // 0064123E call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00641244 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00641249 add esp, 0x18
    if (c.eax != 0) {  // 0064124E jz 0x00641255
        c.eax = c.eax + 0x4u;  // 00641250 add eax, 0x04
        goto loc_00641257;  // 00641253 jmp 0x00641257
    }
    c.eax = 0u;  // 00641255 xor eax, eax
loc_00641257:
    c.esi = R32(c.eax);  // 00641257 mov esi, [eax]
    Push(c, 0xCu);  // 00641259 push 0x0C
    CallAt(c, R32(0x922928u), 0x00641261);  // 0064125B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00641261 add esp, 0x04
    if (c.eax != 0) {  // 00641266 jz 0x0064127A
        W32(c.eax, 0x7F5BA0u);  // 00641268 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x63C990u);  // 0064126E mov dword ptr [eax+0x04], 0x63C990
        W32(c.eax + 0x8u, c.esi);  // 00641275 mov [eax+0x08], esi
        goto loc_0064127C;  // 00641278 jmp 0x0064127C
    }
    c.eax = 0u;  // 0064127A xor eax, eax
loc_0064127C:
    Push(c, 0x0u);  // 0064127C push 0x00
    Push(c, c.eax);  // 0064127E push eax
    Push(c, c.esi);  // 0064127F push esi
    Push(c, 0x0u);  // 00641280 push 0x00
    Push(c, 0x0u);  // 00641282 push 0x00
    Push(c, 0x0u);  // 00641284 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064128C);  // 00641286 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064128C add esp, 0x18
    Push(c, 0x812198u);  // 0064128F push 0x812198
    c.ecx = c.esp + 0xCu;  // 00641294 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0064129D);  // 00641298 call 0x0011EB50
    Push(c, 0x0u);  // 0064129D push 0x00
    Push(c, 0x0u);  // 0064129F push 0x00
    Push(c, 0x0u);  // 006412A1 push 0x00
    c.edx = c.esp + 0x14u;  // 006412A3 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006412A7 push 0xD786B4C
    Push(c, c.edx);  // 006412AC push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 006412AD mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006412BB);  // 006412B5 call [0x009221C4]
    Push(c, 0xCu);  // 006412BB push 0x0C
    c.esi = c.eax;  // 006412BD mov esi, eax
    CallAt(c, R32(0x922928u), 0x006412C5);  // 006412BF call [0x00922928]
    c.esp = c.esp + 0x18u;  // 006412C5 add esp, 0x18
    if (c.eax != 0) {  // 006412CA jz 0x006412DE
        W32(c.eax, 0x7F5BA0u);  // 006412CC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 006412D2 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 006412D9 mov [eax+0x08], esi
        goto loc_006412E0;  // 006412DC jmp 0x006412E0
    }
    c.eax = 0u;  // 006412DE xor eax, eax
loc_006412E0:
    Push(c, 0x0u);  // 006412E0 push 0x00
    Push(c, c.eax);  // 006412E2 push eax
    Push(c, c.esi);  // 006412E3 push esi
    Push(c, 0x0u);  // 006412E4 push 0x00
    Push(c, 0x0u);  // 006412E6 push 0x00
    Push(c, 0x0u);  // 006412E8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006412F0);  // 006412EA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006412F0 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 006412F3 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006412F7 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00641304);  // 006412FF call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00641304 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 00641308 pop esi
    W32(c.fs_base, c.ecx);  // 00641309 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00641310 add esp, 0x18
    return Ret(c);  // 00641313 ret
}

// Bro_pianlupo__event6b_spawn_tanks_real (00641320): calls the script interface's GScr_GetEntArray ("ev6_fartanks_real_spawn"), Scr_HashName ("piano_lupo::event6b_spawn_tanks_real"), the script interface's GScr_GetEntVar, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_fartanks_real_spawn"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Bro_pianlupo__event6b_spawn_tanks_real(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00641320 push 0xFFFFFFFF
    Push(c, 0x3570ABu);  // 00641322 push 0x3570AB
    c.eax = R32(c.fs_base);  // 00641327 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0064132D push eax
    W32(c.fs_base, c.esp);  // 0064132E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00641335 sub esp, 0x0C
    Push(c, c.esi);  // 00641338 push esi
    Push(c, 0x8121D4u);  // 00641339 push 0x8121D4
    c.ecx = c.esp + 0x8u;  // 0064133E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00641347);  // 00641342 call 0x0011EB50
    Push(c, 0x0u);  // 00641347 push 0x00
    Push(c, 0x0u);  // 00641349 push 0x00
    Push(c, 0x0u);  // 0064134B push 0x00
    c.eax = c.esp + 0x10u;  // 0064134D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00641351 push 0xD786B4C
    Push(c, c.eax);  // 00641356 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00641357 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00641365);  // 0064135F call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 00641365 lea ecx, [esp+0x20]
    Push(c, 0x8121ACu);  // 00641369 push 0x8121AC
    Push(c, c.ecx);  // 0064136E push ecx
    c.esi = c.eax;  // 0064136F mov esi, eax
    CallAt(c, 0x0011D890, 0x00641376);  // 00641371 call 0x0011D890
    c.eax = R32(c.eax);  // 00641376 mov eax, [eax]
    Push(c, c.eax);  // 00641378 push eax
    Push(c, 0xE2A210CFu);  // 00641379 push 0xE2A210CF
    Push(c, c.esi);  // 0064137E push esi
    CallAt(c, R32(0x9221C0u), 0x00641385);  // 0064137F call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00641385 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 00641388 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0064138C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00641399);  // 00641394 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00641399 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 006413A0 jz 0x006413A7
        c.eax = c.eax + 0x4u;  // 006413A2 add eax, 0x04
        goto loc_006413A9;  // 006413A5 jmp 0x006413A9
    }
    c.eax = 0u;  // 006413A7 xor eax, eax
loc_006413A9:
    c.esi = R32(c.eax);  // 006413A9 mov esi, [eax]
    Push(c, 0xCu);  // 006413AB push 0x0C
    CallAt(c, R32(0x922928u), 0x006413B3);  // 006413AD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006413B3 add esp, 0x04
    if (c.eax != 0) {  // 006413B8 jz 0x006413CC
        W32(c.eax, 0x7F5BA0u);  // 006413BA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x632A70u);  // 006413C0 mov dword ptr [eax+0x04], 0x632A70
        W32(c.eax + 0x8u, c.esi);  // 006413C7 mov [eax+0x08], esi
        goto loc_006413CE;  // 006413CA jmp 0x006413CE
    }
    c.eax = 0u;  // 006413CC xor eax, eax
loc_006413CE:
    Push(c, 0x0u);  // 006413CE push 0x00
    Push(c, c.eax);  // 006413D0 push eax
    Push(c, c.esi);  // 006413D1 push esi
    Push(c, 0x0u);  // 006413D2 push 0x00
    Push(c, 0x0u);  // 006413D4 push 0x00
    Push(c, 0x0u);  // 006413D6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006413DE);  // 006413D8 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006413DE mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006413E3 add esp, 0x18
    if (c.eax != 0) {  // 006413E8 jz 0x006413EF
        c.eax = c.eax + 0x4u;  // 006413EA add eax, 0x04
        goto loc_006413F1;  // 006413ED jmp 0x006413F1
    }
    c.eax = 0u;  // 006413EF xor eax, eax
loc_006413F1:
    c.esi = R32(c.eax);  // 006413F1 mov esi, [eax]
    Push(c, 0xCu);  // 006413F3 push 0x0C
    CallAt(c, R32(0x922928u), 0x006413FB);  // 006413F5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006413FB add esp, 0x04
    if (c.eax != 0) {  // 00641400 jz 0x00641414
        W32(c.eax, 0x7F5BA0u);  // 00641402 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x63D750u);  // 00641408 mov dword ptr [eax+0x04], 0x63D750
        W32(c.eax + 0x8u, c.esi);  // 0064140F mov [eax+0x08], esi
        goto loc_00641416;  // 00641412 jmp 0x00641416
    }
    c.eax = 0u;  // 00641414 xor eax, eax
loc_00641416:
    Push(c, 0x0u);  // 00641416 push 0x00
    Push(c, c.eax);  // 00641418 push eax
    Push(c, c.esi);  // 00641419 push esi
    Push(c, 0x0u);  // 0064141A push 0x00
    Push(c, 0x0u);  // 0064141C push 0x00
    Push(c, 0x0u);  // 0064141E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00641426);  // 00641420 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00641426 add esp, 0x18
    Push(c, 0x8121D4u);  // 00641429 push 0x8121D4
    c.ecx = c.esp + 0xCu;  // 0064142E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00641437);  // 00641432 call 0x0011EB50
    Push(c, 0x0u);  // 00641437 push 0x00
    Push(c, 0x0u);  // 00641439 push 0x00
    Push(c, 0x0u);  // 0064143B push 0x00
    c.edx = c.esp + 0x14u;  // 0064143D lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00641441 push 0xD786B4C
    Push(c, c.edx);  // 00641446 push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 00641447 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00641455);  // 0064144F call [0x009221C4]
    Push(c, 0xCu);  // 00641455 push 0x0C
    c.esi = c.eax;  // 00641457 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0064145F);  // 00641459 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0064145F add esp, 0x18
    if (c.eax != 0) {  // 00641464 jz 0x00641478
        W32(c.eax, 0x7F5BA0u);  // 00641466 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0064146C mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 00641473 mov [eax+0x08], esi
        goto loc_0064147A;  // 00641476 jmp 0x0064147A
    }
    c.eax = 0u;  // 00641478 xor eax, eax
loc_0064147A:
    Push(c, 0x0u);  // 0064147A push 0x00
    Push(c, c.eax);  // 0064147C push eax
    Push(c, c.esi);  // 0064147D push esi
    Push(c, 0x0u);  // 0064147E push 0x00
    Push(c, 0x0u);  // 00641480 push 0x00
    Push(c, 0x0u);  // 00641482 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064148A);  // 00641484 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064148A add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0064148D lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00641491 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0064149E);  // 00641499 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0064149E mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 006414A2 pop esi
    W32(c.fs_base, c.ecx);  // 006414A3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 006414AA add esp, 0x18
    return Ret(c);  // 006414AD ret
}

// Bro_pianlupo__event6b_spawn_tanks (006423B0): calls the script interface's GScr_GetEntArray ("ev6b_spawn_tanks"), Scr_HashName ("piano_lupo::event6b_spawn_tanks"), the script interface's GScr_GetEntVar, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_HashName ("naval guy move up 5"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("ev6b_mortars"), Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, the script interface's GScr_GetEntArray ("ev6b_spawn_tanks"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; in an SEH frame, its script strings released
void Bro_pianlupo__event6b_spawn_tanks(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006423B0 push 0xFFFFFFFF
    Push(c, 0x3571B1u);  // 006423B2 push 0x3571B1
    c.eax = R32(c.fs_base);  // 006423B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006423BD push eax
    W32(c.fs_base, c.esp);  // 006423BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 006423C5 sub esp, 0x18
    Push(c, c.esi);  // 006423C8 push esi
    Push(c, c.edi);  // 006423C9 push edi
    Push(c, 0x812314u);  // 006423CA push 0x812314
    c.ecx = c.esp + 0xCu;  // 006423CF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006423D8);  // 006423D3 call 0x0011EB50
    c.edi = 0u;  // 006423D8 xor edi, edi
    Push(c, c.edi);  // 006423DA push edi
    Push(c, c.edi);  // 006423DB push edi
    Push(c, c.edi);  // 006423DC push edi
    c.eax = c.esp + 0x14u;  // 006423DD lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006423E1 push 0xD786B4C
    Push(c, c.eax);  // 006423E6 push eax
    W32(c.esp + 0x3Cu, c.edi);  // 006423E7 mov [esp+0x3C], edi
    CallAt(c, R32(0x9221C4u), 0x006423F1);  // 006423EB call [0x009221C4]
    c.ecx = c.esp + 0x24u;  // 006423F1 lea ecx, [esp+0x24]
    Push(c, 0x8122F4u);  // 006423F5 push 0x8122F4
    Push(c, c.ecx);  // 006423FA push ecx
    c.esi = c.eax;  // 006423FB mov esi, eax
    CallAt(c, 0x0011D890, 0x00642402);  // 006423FD call 0x0011D890
    c.eax = R32(c.eax);  // 00642402 mov eax, [eax]
    Push(c, c.eax);  // 00642404 push eax
    Push(c, 0xE2A210CFu);  // 00642405 push 0xE2A210CF
    Push(c, c.esi);  // 0064240A push esi
    CallAt(c, R32(0x9221C0u), 0x00642411);  // 0064240B call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00642411 add esp, 0x28
    c.ecx = c.esp + 0x8u;  // 00642414 lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00642418 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00642425);  // 00642420 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00642425 mov eax, [0x00921F04]
    if (c.eax != c.edi) {  // 0064242C jz 0x00642433
        c.eax = c.eax + 0x4u;  // 0064242E add eax, 0x04
        goto loc_00642435;  // 00642431 jmp 0x00642435
    }
    c.eax = 0u;  // 00642433 xor eax, eax
loc_00642435:
    c.esi = R32(c.eax);  // 00642435 mov esi, [eax]
    Push(c, 0xCu);  // 00642437 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064243F);  // 00642439 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064243F add esp, 0x04
    if (c.eax != c.edi) {  // 00642444 jz 0x00642458
        W32(c.eax, 0x7F5BA0u);  // 00642446 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x603FD0u);  // 0064244C mov dword ptr [eax+0x04], 0x603FD0
        W32(c.eax + 0x8u, c.esi);  // 00642453 mov [eax+0x08], esi
        goto loc_0064245A;  // 00642456 jmp 0x0064245A
    }
    c.eax = 0u;  // 00642458 xor eax, eax
loc_0064245A:
    Push(c, c.edi);  // 0064245A push edi
    Push(c, c.eax);  // 0064245B push eax
    Push(c, c.esi);  // 0064245C push esi
    Push(c, c.edi);  // 0064245D push edi
    Push(c, c.edi);  // 0064245E push edi
    Push(c, c.edi);  // 0064245F push edi
    CallAt(c, R32(0x92216Cu), 0x00642466);  // 00642460 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00642466 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064246B add esp, 0x18
    if (c.eax != c.edi) {  // 00642470 jz 0x00642477
        c.esi = c.eax + 0x4u;  // 00642472 lea esi, [eax+0x04]
        goto loc_00642479;  // 00642475 jmp 0x00642479
    }
    c.esi = 0u;  // 00642477 xor esi, esi
loc_00642479:
    c.edx = c.esp + 0x10u;  // 00642479 lea edx, [esp+0x10]
    Push(c, 0x80E234u);  // 0064247D push 0x80E234
    Push(c, c.edx);  // 00642482 push edx
    CallAt(c, 0x0011D890, 0x00642488);  // 00642483 call 0x0011D890
    c.eax = R32(c.eax);  // 00642488 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0064248A mov ecx, [esi]
    Push(c, c.eax);  // 0064248C push eax
    Push(c, c.ecx);  // 0064248D push ecx
    CallAt(c, R32(0x9221A4u), 0x00642494);  // 0064248E call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00642494 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 00642499 add esp, 0x10
    if (c.eax != c.edi) {  // 0064249E jz 0x006424A5
        c.eax = c.eax + 0x4u;  // 006424A0 add eax, 0x04
        goto loc_006424A7;  // 006424A3 jmp 0x006424A7
    }
    c.eax = 0u;  // 006424A5 xor eax, eax
loc_006424A7:
    c.esi = R32(c.eax);  // 006424A7 mov esi, [eax]
    Push(c, 0xCu);  // 006424A9 push 0x0C
    CallAt(c, R32(0x922928u), 0x006424B1);  // 006424AB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006424B1 add esp, 0x04
    if (c.eax != c.edi) {  // 006424B6 jz 0x006424CA
        W32(c.eax, 0x7F5BA0u);  // 006424B8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x614330u);  // 006424BE mov dword ptr [eax+0x04], 0x614330
        W32(c.eax + 0x8u, c.esi);  // 006424C5 mov [eax+0x08], esi
        goto loc_006424CC;  // 006424C8 jmp 0x006424CC
    }
    c.eax = 0u;  // 006424CA xor eax, eax
loc_006424CC:
    Push(c, c.edi);  // 006424CC push edi
    Push(c, c.eax);  // 006424CD push eax
    Push(c, c.esi);  // 006424CE push esi
    Push(c, c.edi);  // 006424CF push edi
    Push(c, c.edi);  // 006424D0 push edi
    Push(c, c.edi);  // 006424D1 push edi
    CallAt(c, R32(0x92216Cu), 0x006424D8);  // 006424D2 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006424D8 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006424DD add esp, 0x18
    if (c.eax != c.edi) {  // 006424E2 jz 0x006424E9
        c.eax = c.eax + 0x4u;  // 006424E4 add eax, 0x04
        goto loc_006424EB;  // 006424E7 jmp 0x006424EB
    }
    c.eax = 0u;  // 006424E9 xor eax, eax
loc_006424EB:
    c.esi = R32(c.eax);  // 006424EB mov esi, [eax]
    Push(c, 0xCu);  // 006424ED push 0x0C
    CallAt(c, R32(0x922928u), 0x006424F5);  // 006424EF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006424F5 add esp, 0x04
    if (c.eax != c.edi) {  // 006424FA jz 0x0064250E
        W32(c.eax, 0x7F5BA0u);  // 006424FC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6414B0u);  // 00642502 mov dword ptr [eax+0x04], 0x6414B0
        W32(c.eax + 0x8u, c.esi);  // 00642509 mov [eax+0x08], esi
        goto loc_00642510;  // 0064250C jmp 0x00642510
    }
    c.eax = 0u;  // 0064250E xor eax, eax
loc_00642510:
    Push(c, c.edi);  // 00642510 push edi
    Push(c, c.eax);  // 00642511 push eax
    Push(c, c.esi);  // 00642512 push esi
    Push(c, c.edi);  // 00642513 push edi
    Push(c, c.edi);  // 00642514 push edi
    Push(c, c.edi);  // 00642515 push edi
    CallAt(c, R32(0x92216Cu), 0x0064251C);  // 00642516 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0064251C mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00642521 add esp, 0x18
    if (c.eax != c.edi) {  // 00642526 jz 0x0064252D
        c.eax = c.eax + 0x4u;  // 00642528 add eax, 0x04
        goto loc_0064252F;  // 0064252B jmp 0x0064252F
    }
    c.eax = 0u;  // 0064252D xor eax, eax
loc_0064252F:
    c.esi = R32(c.eax);  // 0064252F mov esi, [eax]
    Push(c, 0xCu);  // 00642531 push 0x0C
    CallAt(c, R32(0x922928u), 0x00642539);  // 00642533 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00642539 add esp, 0x04
    if (c.eax != c.edi) {  // 0064253E jz 0x00642552
        W32(c.eax, 0x7F5BA0u);  // 00642540 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x633130u);  // 00642546 mov dword ptr [eax+0x04], 0x633130
        W32(c.eax + 0x8u, c.esi);  // 0064254D mov [eax+0x08], esi
        goto loc_00642554;  // 00642550 jmp 0x00642554
    }
    c.eax = 0u;  // 00642552 xor eax, eax
loc_00642554:
    Push(c, c.edi);  // 00642554 push edi
    Push(c, c.eax);  // 00642555 push eax
    Push(c, c.esi);  // 00642556 push esi
    Push(c, c.edi);  // 00642557 push edi
    Push(c, c.edi);  // 00642558 push edi
    Push(c, c.edi);  // 00642559 push edi
    CallAt(c, R32(0x92216Cu), 0x00642560);  // 0064255A call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00642560 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00642565 add esp, 0x18
    if (c.eax != c.edi) {  // 0064256A jz 0x00642571
        c.eax = c.eax + 0x4u;  // 0064256C add eax, 0x04
        goto loc_00642573;  // 0064256F jmp 0x00642573
    }
    c.eax = 0u;  // 00642571 xor eax, eax
loc_00642573:
    c.esi = R32(c.eax);  // 00642573 mov esi, [eax]
    Push(c, 0xCu);  // 00642575 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064257D);  // 00642577 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064257D add esp, 0x04
    if (c.eax != c.edi) {  // 00642582 jz 0x00642596
        W32(c.eax, 0x7F5BA0u);  // 00642584 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x62CD60u);  // 0064258A mov dword ptr [eax+0x04], 0x62CD60
        W32(c.eax + 0x8u, c.esi);  // 00642591 mov [eax+0x08], esi
        goto loc_00642598;  // 00642594 jmp 0x00642598
    }
    c.eax = 0u;  // 00642596 xor eax, eax
loc_00642598:
    Push(c, c.edi);  // 00642598 push edi
    Push(c, c.eax);  // 00642599 push eax
    Push(c, c.esi);  // 0064259A push esi
    Push(c, c.edi);  // 0064259B push edi
    Push(c, c.edi);  // 0064259C push edi
    Push(c, c.edi);  // 0064259D push edi
    CallAt(c, R32(0x92216Cu), 0x006425A4);  // 0064259E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006425A4 add esp, 0x18
    W32(c.esp + 0x14u, c.edi);  // 006425A7 mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 006425AB mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 006425AF mov [esp+0x1C], edi
    Push(c, 0x8122E4u);  // 006425B3 push 0x8122E4
    c.ecx = c.esp + 0xCu;  // 006425B8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, 0x1u);  // 006425BC mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011EB50, 0x006425C9);  // 006425C4 call 0x0011EB50
    Push(c, c.edi);  // 006425C9 push edi
    c.ecx = c.esp + 0x18u;  // 006425CA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006425CE push ecx
    c.eax = 0xD786B4Cu;  // 006425CF mov eax, 0xD786B4C
    Push(c, c.eax);  // 006425D4 push eax
    c.edx = c.esp + 0x14u;  // 006425D5 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006425D9 push edx
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 006425DA mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011F5D0, 0x006425E4);  // 006425DF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006425E4 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006425E7 lea ecx, [esp+0x08]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 006425EB mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D640, 0x006425F5);  // 006425F0 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006425F5 mov eax, [0x00921F04]
    if (c.eax != c.edi) {  // 006425FC jz 0x00642603
        c.ecx = c.eax + 0x4u;  // 006425FE lea ecx, [eax+0x04]
        goto loc_00642605;  // 00642601 jmp 0x00642605
    }
    c.ecx = 0u;  // 00642603 xor ecx, ecx
loc_00642605:
    c.eax = c.esp + 0xCu;  // 00642605 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00642609 push eax
    c.edx = c.esp + 0xCu;  // 0064260A lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0064260E push edx
    c.eax = c.esp + 0x1Cu;  // 0064260F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00642613 push eax
    Push(c, c.ecx);  // 00642614 push ecx
    c.ecx = R32(c.ecx);  // 00642615 mov ecx, [ecx]
    c.eax = c.esp;  // 00642617 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00642619 mov [esp+0x20], esp
    Push(c, 0x170A90u);  // 0064261D push 0x170A90
    Push(c, c.edi);  // 00642622 push edi
    Push(c, c.edi);  // 00642623 push edi
    Push(c, c.edi);  // 00642624 push edi
    Push(c, c.edi);  // 00642625 push edi
    W32(c.esp + 0x30u, 0x1518D2F9u);  // 00642626 mov dword ptr [esp+0x30], 0x1518D2F9
    W32(c.esp + 0x2Cu, 0x52ED8999u);  // 0064262E mov dword ptr [esp+0x2C], 0x52ED8999
    W32(c.eax, c.ecx);  // 00642636 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x0064263D);  // 00642638 call 0x0045DEF0
    c.esp = c.esp + 0x24u;  // 0064263D add esp, 0x24
    Push(c, 0x812314u);  // 00642640 push 0x812314
    c.ecx = c.esp + 0x10u;  // 00642645 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0064264E);  // 00642649 call 0x0011EB50
    Push(c, c.edi);  // 0064264E push edi
    Push(c, c.edi);  // 0064264F push edi
    Push(c, c.edi);  // 00642650 push edi
    c.edx = c.esp + 0x18u;  // 00642651 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00642655 push 0xD786B4C
    Push(c, c.edx);  // 0064265A push edx
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 0064265B mov byte ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221C4u), 0x00642666);  // 00642660 call [0x009221C4]
    Push(c, 0xCu);  // 00642666 push 0x0C
    c.esi = c.eax;  // 00642668 mov esi, eax
    CallAt(c, R32(0x922928u), 0x00642670);  // 0064266A call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00642670 add esp, 0x18
    if (c.eax != c.edi) {  // 00642675 jz 0x00642689
        W32(c.eax, 0x7F5BA0u);  // 00642677 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0064267D mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 00642684 mov [eax+0x08], esi
        goto loc_0064268B;  // 00642687 jmp 0x0064268B
    }
    c.eax = 0u;  // 00642689 xor eax, eax
loc_0064268B:
    Push(c, c.edi);  // 0064268B push edi
    Push(c, c.eax);  // 0064268C push eax
    Push(c, c.esi);  // 0064268D push esi
    Push(c, c.edi);  // 0064268E push edi
    Push(c, c.edi);  // 0064268F push edi
    Push(c, c.edi);  // 00642690 push edi
    CallAt(c, R32(0x92216Cu), 0x00642697);  // 00642691 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00642697 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0064269A lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0064269E mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D640, 0x006426A8);  // 006426A3 call 0x0011D640
    c.eax = R32(c.esp + 0x14u);  // 006426A8 mov eax, [esp+0x14]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006426AE mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 006426B6 jz 0x006426C1
        Push(c, c.eax);  // 006426B8 push eax
        CallAt(c, 0x002F5E10, 0x006426BE);  // 006426B9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006426BE add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 006426C1 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 006426C5 pop edi
    W32(c.fs_base, c.ecx);  // 006426C6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006426CD pop esi
    c.esp = c.esp + 0x24u;  // 006426CE add esp, 0x24
    return Ret(c);  // 006426D1 ret
}

// BroLvl_pianlupo_ShowFireUseHints (00642B90): calls HashMap_Index_PROLOGUE_14 ("fire"), ScrCall_SendGameMessageBoldCStr_KASSPASS, HashMap_Index_PROLOGUE_14 ("use"), ScrCall_SendGameMessageBoldCStr_LIBEATOR; in an SEH frame, its script strings released
void BroLvl_pianlupo_ShowFireUseHints(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00642B90 push 0xFFFFFFFF
    Push(c, 0x35723Fu);  // 00642B92 push 0x35723F
    c.eax = R32(c.fs_base);  // 00642B97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00642B9D push eax
    W32(c.fs_base, c.esp);  // 00642B9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00642BA5 sub esp, 0x10
    c.eax = 0u;  // 00642BA8 xor eax, eax
    W32(c.esp + 0x18u, c.eax);  // 00642BAA mov [esp+0x18], eax
    W32(c.esp + 0x4u, c.eax);  // 00642BAE mov [esp+0x04], eax
    W32(c.esp + 0x8u, c.eax);  // 00642BB2 mov [esp+0x08], eax
    W32(c.esp + 0xCu, c.eax);  // 00642BB6 mov [esp+0x0C], eax
    c.eax = c.esp + 0x24u;  // 00642BBA lea eax, [esp+0x24]
    Push(c, 0x82C09Cu);  // 00642BBE push 0x82C09C
    Push(c, c.eax);  // 00642BC3 push eax
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00642BC4 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D7C0, 0x00642BCE);  // 00642BC9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00642BCE add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00642BD3 jz 0x00642C04
        c.ecx = c.esp;  // 00642BD5 lea ecx, [esp]
        Push(c, c.ecx);  // 00642BD8 push ecx
        c.ecx = R32(0x921F04u);  // 00642BD9 mov ecx, [0x00921F04]
        c.ecx = c.ecx + 0x8C0u;  // 00642BDF add ecx, 0x8C0
        W32(c.esp + 0x4u, 0x32AA25u);  // 00642BE5 mov dword ptr [esp+0x04], 0x32AA25
        CallAt(c, 0x00460F80, 0x00642BF2);  // 00642BED call 0x00460F80
        Push(c, 0x812368u);  // 00642BF2 push 0x812368
        W32(c.eax, 0x1u);  // 00642BF7 mov dword ptr [eax], 0x01
        CallAt(c, 0x0052CD50, 0x00642C02);  // 00642BFD call 0x0052CD50
        goto loc_00642C47;  // 00642C02 jmp 0x00642C47
    }
    c.edx = c.esp + 0x24u;  // 00642C04 lea edx, [esp+0x24]
    Push(c, 0x812364u);  // 00642C08 push 0x812364
    Push(c, c.edx);  // 00642C0D push edx
    CallAt(c, 0x0011D7C0, 0x00642C13);  // 00642C0E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00642C13 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00642C4A;  // 00642C18 jz 0x00642C4A
    c.ecx = R32(0x921F04u);  // 00642C1A mov ecx, [0x00921F04]
    c.eax = c.esp;  // 00642C20 lea eax, [esp]
    Push(c, c.eax);  // 00642C23 push eax
    c.ecx = c.ecx + 0x8C0u;  // 00642C24 add ecx, 0x8C0
    W32(c.esp + 0x4u, 0x1DA05u);  // 00642C2A mov dword ptr [esp+0x04], 0x1DA05
    CallAt(c, 0x00460F80, 0x00642C37);  // 00642C32 call 0x00460F80
    Push(c, 0x812348u);  // 00642C37 push 0x812348
    W32(c.eax, 0x1u);  // 00642C3C mov dword ptr [eax], 0x01
    CallAt(c, 0x005B45B0, 0x00642C47);  // 00642C42 call 0x005B45B0
loc_00642C47:
    c.esp = c.esp + 0x4u;  // 00642C47 add esp, 0x04
loc_00642C4A:
    c.ecx = c.esp + 0x24u;  // 00642C4A lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00642C4E mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00642C5B);  // 00642C56 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00642C5B mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00642C5F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00642C66 add esp, 0x1C
    return Ret(c);  // 00642C69 ret
}

// BroLvl_pianlupo_TracerSweeps (00643240): calls DynArray_Reserve12_PROLOGUE (10 times), Scr_StartThread_ent_arrvec_TracerSweepAttributes_hash_PIANLUPO (2 times), Scr_Free (2 times); in an SEH frame, its script strings released
void BroLvl_pianlupo_TracerSweeps(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00643240 push 0xFFFFFFFF
    Push(c, 0x3572B1u);  // 00643242 push 0x3572B1
    c.eax = R32(c.fs_base);  // 00643247 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0064324D push eax
    W32(c.fs_base, c.esp);  // 0064324E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 00643255 sub esp, 0x44
    Push(c, c.ebx);  // 00643258 push ebx
    c.ebx = 0u;  // 00643259 xor ebx, ebx
    Push(c, c.ebp);  // 0064325B push ebp
    Push(c, c.esi);  // 0064325C push esi
    W32(c.esp + 0x14u, c.ebx);  // 0064325D mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00643261 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00643265 mov [esp+0x1C], ebx
    W32(c.esp + 0x58u, c.ebx);  // 00643269 mov [esp+0x58], ebx
    W32(c.esp + 0x20u, c.ebx);  // 0064326D mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00643271 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00643275 mov [esp+0x28], ebx
    LoadSS(c, 0, R32(0x83EB24u));  // 00643279 movss xmm0, dword ptr [0x0083EB24]
    LoadSS(c, 1, R32(0x83EC9Cu));  // 00643281 movss xmm1, dword ptr [0x0083EC9C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00643289 movss [esp+0x40], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0064328F movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x81240Cu));  // 00643295 movss xmm0, dword ptr [0x0081240C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0064329D movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x812408u));  // 006432A3 movss xmm0, dword ptr [0x00812408]
    Push(c, 0x4u);  // 006432AB push 0x04
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 006432AD movss [esp+0x48], xmm1
    LoadSS(c, 1, R32(0x83EBF8u));  // 006432B3 movss xmm1, dword ptr [0x0083EBF8]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006432BB movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x802D2Cu));  // 006432C1 movss xmm0, dword ptr [0x00802D2C]
    c.esi = 0x3u;  // 006432C9 mov esi, 0x03
    Push(c, 0x1u);  // 006432CE push 0x01
    c.ecx = c.esp + 0x1Cu;  // 006432D0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 006432D4 mov byte ptr [esp+0x60], 0x01
    W32(c.esp + 0x40u, c.esi);  // 006432D9 mov [esp+0x40], esi
    W32(c.esp + 0x44u, 0xDu);  // 006432DD mov dword ptr [esp+0x44], 0x0D
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 006432E5 movss [esp+0x50], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006432EB movss [esp+0x3C], xmm0
    CallAt(c, 0x0045CDE0, 0x006432F6);  // 006432F1 call 0x0045CDE0
    c.ebp = R32(c.esp + 0x14u);  // 006432F6 mov ebp, [esp+0x14]
    c.ecx = R32(c.esp + 0x2Cu);  // 006432FA mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 006432FE mov edx, [esp+0x30]
    LoadSS(c, 0, R32(0x812404u));  // 00643302 movss xmm0, dword ptr [0x00812404]
    c.eax = c.ebp;  // 0064330A mov eax, ebp
    W32(c.eax, c.ecx);  // 0064330C mov [eax], ecx
    c.ecx = R32(c.esp + 0x34u);  // 0064330E mov ecx, [esp+0x34]
    W32(c.eax + 0x4u, c.edx);  // 00643312 mov [eax+0x04], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00643315 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x812400u));  // 0064331B movss xmm0, dword ptr [0x00812400]
    W32(c.eax + 0x8u, c.ecx);  // 00643323 mov [eax+0x08], ecx
    ua = R32(c.esp + 0x1Cu); ub = 0x1u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0064332B movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x8123FCu));  // 00643331 movss xmm0, dword ptr [0x008123FC]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00643339 movss [esp+0x34], xmm0
    if (ua <= ub) {  // 0064333F jnbe 0x00643352
        Push(c, 0x5u);  // 00643341 push 0x05
        Push(c, 0x2u);  // 00643343 push 0x02
        c.ecx = c.esp + 0x1Cu;  // 00643345 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045CDE0, 0x0064334E);  // 00643349 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x14u);  // 0064334E mov ebp, [esp+0x14]
    }
    c.edx = R32(c.esp + 0x2Cu);  // 00643352 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 00643356 mov eax, [esp+0x30]
    LoadSS(c, 0, R32(0x8123F8u));  // 0064335A movss xmm0, dword ptr [0x008123F8]
    c.ecx = R32(c.esp + 0x34u);  // 00643362 mov ecx, [esp+0x34]
    W32(c.ebp + 0xCu, c.edx);  // 00643366 mov [ebp+0x0C], edx
    W32(c.ebp + 0x10u, c.eax);  // 00643369 mov [ebp+0x10], eax
    ua = R32(c.esp + 0x1Cu); ub = 0x2u;
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00643371 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8123F4u));  // 00643377 movss xmm0, dword ptr [0x008123F4]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0064337F movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83ECCCu));  // 00643385 movss xmm0, dword ptr [0x0083ECCC]
    W32(c.ebp + 0x14u, c.ecx);  // 0064338D mov [ebp+0x14], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00643390 movss [esp+0x34], xmm0
    if (ua <= ub) {  // 00643396 jnbe 0x006433A8
        Push(c, 0x6u);  // 00643398 push 0x06
        Push(c, c.esi);  // 0064339A push esi
        c.ecx = c.esp + 0x1Cu;  // 0064339B lea ecx, [esp+0x1C]
        CallAt(c, 0x0045CDE0, 0x006433A4);  // 0064339F call 0x0045CDE0
        c.ebp = R32(c.esp + 0x14u);  // 006433A4 mov ebp, [esp+0x14]
    }
    c.edx = R32(c.esp + 0x2Cu);  // 006433A8 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 006433AC mov eax, [esp+0x30]
    LoadSS(c, 0, R32(0x8123F0u));  // 006433B0 movss xmm0, dword ptr [0x008123F0]
    c.ecx = R32(c.esp + 0x34u);  // 006433B8 mov ecx, [esp+0x34]
    W32(c.ebp + 0x18u, c.edx);  // 006433BC mov [ebp+0x18], edx
    W32(c.ebp + 0x1Cu, c.eax);  // 006433BF mov [ebp+0x1C], eax
    ua = R32(c.esp + 0x1Cu); ub = c.esi;
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006433C6 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8123ECu));  // 006433CC movss xmm0, dword ptr [0x008123EC]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006433D4 movss [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 006433DA xorps xmm0, xmm0
    W32(c.ebp + 0x20u, c.ecx);  // 006433DD mov [ebp+0x20], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006433E0 movss [esp+0x34], xmm0
    if (ua <= ub) {  // 006433E6 jnbe 0x006433F9
        Push(c, 0x7u);  // 006433E8 push 0x07
        Push(c, 0x4u);  // 006433EA push 0x04
        c.ecx = c.esp + 0x1Cu;  // 006433EC lea ecx, [esp+0x1C]
        CallAt(c, 0x0045CDE0, 0x006433F5);  // 006433F0 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x14u);  // 006433F5 mov ebp, [esp+0x14]
    }
    c.edx = R32(c.esp + 0x2Cu);  // 006433F9 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 006433FD mov eax, [esp+0x30]
    LoadSS(c, 0, R32(0x8123E8u));  // 00643401 movss xmm0, dword ptr [0x008123E8]
    c.ecx = R32(c.esp + 0x34u);  // 00643409 mov ecx, [esp+0x34]
    W32(c.ebp + 0x24u, c.edx);  // 0064340D mov [ebp+0x24], edx
    W32(c.ebp + 0x28u, c.eax);  // 00643410 mov [ebp+0x28], eax
    ua = R32(c.esp + 0x1Cu); ub = 0x4u;
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00643418 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8123E4u));  // 0064341E movss xmm0, dword ptr [0x008123E4]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00643426 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x8123E0u));  // 0064342C movss xmm0, dword ptr [0x008123E0]
    W32(c.ebp + 0x2Cu, c.ecx);  // 00643434 mov [ebp+0x2C], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00643437 movss [esp+0x34], xmm0
    if (ua <= ub) {  // 0064343D jnbe 0x00643450
        Push(c, 0x8u);  // 0064343F push 0x08
        Push(c, 0x5u);  // 00643441 push 0x05
        c.ecx = c.esp + 0x1Cu;  // 00643443 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045CDE0, 0x0064344C);  // 00643447 call 0x0045CDE0
        c.ebp = R32(c.esp + 0x14u);  // 0064344C mov ebp, [esp+0x14]
    }
    c.edx = R32(c.esp + 0x2Cu);  // 00643450 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 00643454 mov eax, [esp+0x30]
    LoadSS(c, 0, R32(0x8123DCu));  // 00643458 movss xmm0, dword ptr [0x008123DC]
    c.ecx = R32(c.esp + 0x34u);  // 00643460 mov ecx, [esp+0x34]
    W32(c.ebp + 0x30u, c.edx);  // 00643464 mov [ebp+0x30], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00643467 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8123D8u));  // 0064346D movss xmm0, dword ptr [0x008123D8]
    W32(c.ebp + 0x34u, c.eax);  // 00643475 mov [ebp+0x34], eax
    Push(c, 0x4u);  // 00643478 push 0x04
    W32(c.ebp + 0x38u, c.ecx);  // 0064347A mov [ebp+0x38], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0064347D movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x8123D4u));  // 00643483 movss xmm0, dword ptr [0x008123D4]
    Push(c, 0x1u);  // 0064348B push 0x01
    c.ecx = c.esp + 0x28u;  // 0064348D lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00643491 movss [esp+0x3C], xmm0
    CallAt(c, 0x0045CDE0, 0x0064349C);  // 00643497 call 0x0045CDE0
    c.esi = R32(c.esp + 0x20u);  // 0064349C mov esi, [esp+0x20]
    c.eax = R32(c.esp + 0x2Cu);  // 006434A0 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 006434A4 mov ecx, [esp+0x30]
    LoadSS(c, 0, R32(0x8123D0u));  // 006434A8 movss xmm0, dword ptr [0x008123D0]
    c.edx = c.esi;  // 006434B0 mov edx, esi
    W32(c.edx, c.eax);  // 006434B2 mov [edx], eax
    c.eax = R32(c.esp + 0x34u);  // 006434B4 mov eax, [esp+0x34]
    W32(c.edx + 0x4u, c.ecx);  // 006434B8 mov [edx+0x04], ecx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006434BB movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8123CCu));  // 006434C1 movss xmm0, dword ptr [0x008123CC]
    W32(c.edx + 0x8u, c.eax);  // 006434C9 mov [edx+0x08], eax
    ua = R32(c.esp + 0x28u); ub = 0x1u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006434D1 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x8123C8u));  // 006434D7 movss xmm0, dword ptr [0x008123C8]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006434DF movss [esp+0x34], xmm0
    if (ua <= ub) {  // 006434E5 jnbe 0x006434F8
        Push(c, 0x5u);  // 006434E7 push 0x05
        Push(c, 0x2u);  // 006434E9 push 0x02
        c.ecx = c.esp + 0x28u;  // 006434EB lea ecx, [esp+0x28]
        CallAt(c, 0x0045CDE0, 0x006434F4);  // 006434EF call 0x0045CDE0
        c.esi = R32(c.esp + 0x20u);  // 006434F4 mov esi, [esp+0x20]
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 006434F8 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 006434FC mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 00643500 mov eax, [esp+0x34]
    LoadSS(c, 0, R32(0x8123C4u));  // 00643504 movss xmm0, dword ptr [0x008123C4]
    W32(c.esi + 0xCu, c.ecx);  // 0064350C mov [esi+0x0C], ecx
    W32(c.esi + 0x10u, c.edx);  // 0064350F mov [esi+0x10], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00643512 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8123C0u));  // 00643518 movss xmm0, dword ptr [0x008123C0]
    W32(c.esi + 0x14u, c.eax);  // 00643520 mov [esi+0x14], eax
    ua = R32(c.esp + 0x28u); ub = 0x2u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00643528 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x8123BCu));  // 0064352E movss xmm0, dword ptr [0x008123BC]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00643536 movss [esp+0x34], xmm0
    if (ua <= ub) {  // 0064353C jnbe 0x0064354F
        Push(c, 0x6u);  // 0064353E push 0x06
        Push(c, 0x3u);  // 00643540 push 0x03
        c.ecx = c.esp + 0x28u;  // 00643542 lea ecx, [esp+0x28]
        CallAt(c, 0x0045CDE0, 0x0064354B);  // 00643546 call 0x0045CDE0
        c.esi = R32(c.esp + 0x20u);  // 0064354B mov esi, [esp+0x20]
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 0064354F mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 00643553 mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 00643557 mov eax, [esp+0x34]
    LoadSS(c, 0, R32(0x8123B8u));  // 0064355B movss xmm0, dword ptr [0x008123B8]
    W32(c.esi + 0x18u, c.ecx);  // 00643563 mov [esi+0x18], ecx
    W32(c.esi + 0x1Cu, c.edx);  // 00643566 mov [esi+0x1C], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00643569 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8123B4u));  // 0064356F movss xmm0, dword ptr [0x008123B4]
    W32(c.esi + 0x20u, c.eax);  // 00643577 mov [esi+0x20], eax
    ua = R32(c.esp + 0x28u); ub = 0x3u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0064357F movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x8123B0u));  // 00643585 movss xmm0, dword ptr [0x008123B0]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0064358D movss [esp+0x34], xmm0
    if (ua <= ub) {  // 00643593 jnbe 0x006435A6
        Push(c, 0x7u);  // 00643595 push 0x07
        Push(c, 0x4u);  // 00643597 push 0x04
        c.ecx = c.esp + 0x28u;  // 00643599 lea ecx, [esp+0x28]
        CallAt(c, 0x0045CDE0, 0x006435A2);  // 0064359D call 0x0045CDE0
        c.esi = R32(c.esp + 0x20u);  // 006435A2 mov esi, [esp+0x20]
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 006435A6 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 006435AA mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 006435AE mov eax, [esp+0x34]
    LoadSS(c, 0, R32(0x8123ACu));  // 006435B2 movss xmm0, dword ptr [0x008123AC]
    W32(c.esi + 0x24u, c.ecx);  // 006435BA mov [esi+0x24], ecx
    W32(c.esi + 0x28u, c.edx);  // 006435BD mov [esi+0x28], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006435C0 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8123B4u));  // 006435C6 movss xmm0, dword ptr [0x008123B4]
    W32(c.esi + 0x2Cu, c.eax);  // 006435CE mov [esi+0x2C], eax
    ua = R32(c.esp + 0x28u); ub = 0x4u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006435D6 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x8123A8u));  // 006435DC movss xmm0, dword ptr [0x008123A8]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006435E4 movss [esp+0x34], xmm0
    if (ua <= ub) {  // 006435EA jnbe 0x006435FD
        Push(c, 0x8u);  // 006435EC push 0x08
        Push(c, 0x5u);  // 006435EE push 0x05
        c.ecx = c.esp + 0x28u;  // 006435F0 lea ecx, [esp+0x28]
        CallAt(c, 0x0045CDE0, 0x006435F9);  // 006435F4 call 0x0045CDE0
        c.esi = R32(c.esp + 0x20u);  // 006435F9 mov esi, [esp+0x20]
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 006435FD mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 00643601 mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 00643605 mov eax, [esp+0x34]
    W32(c.esi + 0x30u, c.ecx);  // 00643609 mov [esi+0x30], ecx
    W32(c.esi + 0x34u, c.edx);  // 0064360C mov [esi+0x34], edx
    W32(c.esi + 0x38u, c.eax);  // 0064360F mov [esi+0x38], eax
    c.eax = R32(0x921F04u);  // 00643612 mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 00643619 jz 0x00643620
        c.ecx = c.eax + 0x4u;  // 0064361B lea ecx, [eax+0x04]
        goto loc_00643622;  // 0064361E jmp 0x00643622
    }
    c.ecx = 0u;  // 00643620 xor ecx, ecx
loc_00643622:
    c.edx = c.esp + 0xCu;  // 00643622 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00643626 push edx
    c.eax = c.esp + 0x3Cu;  // 00643627 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0064362B push eax
    c.edx = c.esp + 0x1Cu;  // 0064362C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00643630 push edx
    Push(c, c.ecx);  // 00643631 push ecx
    c.ecx = R32(c.ecx);  // 00643632 mov ecx, [ecx]
    c.eax = c.esp;  // 00643634 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00643636 mov [esp+0x20], esp
    Push(c, 0x642F10u);  // 0064363A push 0x642F10
    Push(c, c.ebx);  // 0064363F push ebx
    Push(c, c.ebx);  // 00643640 push ebx
    Push(c, c.ebx);  // 00643641 push ebx
    Push(c, c.ebx);  // 00643642 push ebx
    W32(c.esp + 0x30u, 0x7E2B0CA4u);  // 00643643 mov dword ptr [esp+0x30], 0x7E2B0CA4
    W32(c.eax, c.ecx);  // 0064364B mov [eax], ecx
    CallAt(c, 0x00660BC0, 0x00643652);  // 0064364D call 0x00660BC0
    c.eax = R32(0x921F04u);  // 00643652 mov eax, [0x00921F04]
    c.esp = c.esp + 0x24u;  // 00643657 add esp, 0x24
    if (c.eax != c.ebx) {  // 0064365C jz 0x00643663
        c.ecx = c.eax + 0x4u;  // 0064365E lea ecx, [eax+0x04]
        goto loc_00643665;  // 00643661 jmp 0x00643665
    }
    c.ecx = 0u;  // 00643663 xor ecx, ecx
loc_00643665:
    c.edx = c.esp + 0xCu;  // 00643665 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00643669 push edx
    c.eax = c.esp + 0x3Cu;  // 0064366A lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0064366E push eax
    c.edx = c.esp + 0x28u;  // 0064366F lea edx, [esp+0x28]
    Push(c, c.edx);  // 00643673 push edx
    Push(c, c.ecx);  // 00643674 push ecx
    c.ecx = R32(c.ecx);  // 00643675 mov ecx, [ecx]
    c.eax = c.esp;  // 00643677 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00643679 mov [esp+0x20], esp
    Push(c, 0x642F10u);  // 0064367D push 0x642F10
    Push(c, c.ebx);  // 00643682 push ebx
    Push(c, c.ebx);  // 00643683 push ebx
    Push(c, c.ebx);  // 00643684 push ebx
    Push(c, c.ebx);  // 00643685 push ebx
    W32(c.esp + 0x30u, 0x7E2B0CA4u);  // 00643686 mov dword ptr [esp+0x30], 0x7E2B0CA4
    W32(c.eax, c.ecx);  // 0064368E mov [eax], ecx
    CallAt(c, 0x00660BC0, 0x00643695);  // 00643690 call 0x00660BC0
    c.esp = c.esp + 0x24u;  // 00643695 add esp, 0x24
    ua = c.esi; ub = c.ebx;
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 0064369A mov byte ptr [esp+0x58], bl
    if (ua != ub) {  // 0064369E jz 0x006436A9
        Push(c, c.esi);  // 006436A0 push esi
        CallAt(c, 0x002F5E10, 0x006436A6);  // 006436A1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006436A6 add esp, 0x04
    }
    ua = c.ebp; ub = c.ebx;
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 006436AB mov dword ptr [esp+0x58], 0xFFFFFFFF
    if (ua != ub) {  // 006436B3 jz 0x006436BE
        Push(c, c.ebp);  // 006436B5 push ebp
        CallAt(c, 0x002F5E10, 0x006436BB);  // 006436B6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006436BB add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x50u);  // 006436BE mov ecx, [esp+0x50]
    c.esi = Pop(c);  // 006436C2 pop esi
    c.ebp = Pop(c);  // 006436C3 pop ebp
    W32(c.fs_base, c.ecx);  // 006436C4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006436CB pop ebx
    c.esp = c.esp + 0x50u;  // 006436CC add esp, 0x50
    return Ret(c);  // 006436CF ret
}

// BroLvl_pianlupo_FlakBurstThreads (00643BB0): calls the script interface's GScr_GetEntArray (2 times), StringMap_Index_PROLOGUE_461120 ("flak_burst"), ScrCall_ScrEnt_GetOrigin (2 times), Scr_StartThread_ent_hash_vec_vec_hash_f_f_PROLOGUE; in an SEH frame, its script strings released
void BroLvl_pianlupo_FlakBurstThreads(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00643BB0 push 0xFFFFFFFF
    Push(c, 0x3572E5u);  // 00643BB2 push 0x3572E5
    c.eax = R32(c.fs_base);  // 00643BB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00643BBD push eax
    W32(c.fs_base, c.esp);  // 00643BBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00643BC5 sub esp, 0x2C
    Push(c, c.esi);  // 00643BC8 push esi
    Push(c, c.edi);  // 00643BC9 push edi
    c.eax = R32(c.esp + 0x48u);  // 00643BCA mov eax, [esp+0x48]
    ua = c.eax;
    W32(c.esp + 0x3Cu, 0x1u);  // 00643BD0 mov dword ptr [esp+0x3C], 0x01
    if (ua == 0) goto loc_00643CF3;  // 00643BD8 jz 0x00643CF3
    c.eax = R32(c.esp + 0x4Cu);  // 00643BDE mov eax, [esp+0x4C]
    if (c.eax == 0) goto loc_00643CF3;  // 00643BE4 jz 0x00643CF3
    LoadSS(c, 0, R32(0x7C6490u));  // 00643BEA movss xmm0, dword ptr [0x007C6490]
    Push(c, 0x0u);  // 00643BF2 push 0x00
    Push(c, 0x0u);  // 00643BF4 push 0x00
    Push(c, 0x0u);  // 00643BF6 push 0x00
    c.eax = c.esp + 0x54u;  // 00643BF8 lea eax, [esp+0x54]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00643BFC movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EBC0u));  // 00643C02 movss xmm0, dword ptr [0x0083EBC0]
    Push(c, 0xD786B4Cu);  // 00643C0A push 0xD786B4C
    Push(c, c.eax);  // 00643C0F push eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00643C10 movss [esp+0x20], xmm0
    CallAt(c, R32(0x9221C4u), 0x00643C1C);  // 00643C16 call [0x009221C4]
    Push(c, 0x0u);  // 00643C1C push 0x00
    Push(c, 0x0u);  // 00643C1E push 0x00
    Push(c, 0x0u);  // 00643C20 push 0x00
    c.ecx = c.esp + 0x6Cu;  // 00643C22 lea ecx, [esp+0x6C]
    c.esi = c.eax;  // 00643C26 mov esi, eax
    Push(c, 0xD786B4Cu);  // 00643C28 push 0xD786B4C
    Push(c, c.ecx);  // 00643C2D push ecx
    W32(c.esp + 0x40u, c.esi);  // 00643C2E mov [esp+0x40], esi
    CallAt(c, R32(0x9221C4u), 0x00643C38);  // 00643C32 call [0x009221C4]
    c.edi = c.eax;  // 00643C38 mov edi, eax
    Push(c, c.esi);  // 00643C3A push esi
    W32(c.esp + 0x40u, c.edi);  // 00643C3B mov [esp+0x40], edi
    CallAt(c, R32(0x922214u), 0x00643C45);  // 00643C3F call [0x00922214]
    c.esp = c.esp + 0x2Cu;  // 00643C45 add esp, 0x2C
    if (c.eax == 0) goto loc_00643CF3;  // 00643C4A jz 0x00643CF3
    Push(c, c.edi);  // 00643C50 push edi
    CallAt(c, R32(0x922214u), 0x00643C57);  // 00643C51 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00643C57 add esp, 0x04
    if (c.eax == 0) goto loc_00643CF3;  // 00643C5C jz 0x00643CF3
    c.ecx = R32(0x921F04u);  // 00643C62 mov ecx, [0x00921F04]
    Push(c, 0x7F5DC0u);  // 00643C68 push 0x7F5DC0
    c.edx = c.esp + 0xCu;  // 00643C6D lea edx, [esp+0x0C]
    c.edi = 0x32BC4Bu;  // 00643C71 mov edi, 0x32BC4B
    Push(c, c.edx);  // 00643C76 push edx
    c.ecx = c.ecx + 0x57Cu;  // 00643C77 add ecx, 0x57C
    W32(c.esp + 0x10u, c.edi);  // 00643C7D mov [esp+0x10], edi
    CallAt(c, 0x00461120, 0x00643C86);  // 00643C81 call 0x00461120
    c.ecx = c.eax;  // 00643C86 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00643C8D);  // 00643C88 call 0x0011DD20
    c.eax = R32(0x921F04u);  // 00643C8D mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00643C94 jz 0x00643C9B
        c.esi = c.eax + 0x4u;  // 00643C96 lea esi, [eax+0x04]
        goto loc_00643C9D;  // 00643C99 jmp 0x00643C9D
    }
    c.esi = 0u;  // 00643C9B xor esi, esi
loc_00643C9D:
    c.eax = c.esp + 0xCu;  // 00643C9D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00643CA1 push eax
    c.ecx = c.esp + 0x14u;  // 00643CA2 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00643CA6 push ecx
    c.edx = c.esp + 0x58u;  // 00643CA7 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00643CAB push edx
    c.eax = c.esp + 0x28u;  // 00643CAC lea eax, [esp+0x28]
    Push(c, c.eax);  // 00643CB0 push eax
    c.ecx = c.esp + 0x24u;  // 00643CB1 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, c.edi);  // 00643CB5 mov [esp+0x18], edi
    CallAt(c, 0x00119DA0, 0x00643CBE);  // 00643CB9 call 0x00119DA0
    Push(c, c.eax);  // 00643CBE push eax
    c.ecx = c.esp + 0x38u;  // 00643CBF lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00643CC3 push ecx
    c.ecx = c.esp + 0x2Cu;  // 00643CC4 lea ecx, [esp+0x2C]
    CallAt(c, 0x00119DA0, 0x00643CCD);  // 00643CC8 call 0x00119DA0
    Push(c, c.eax);  // 00643CCD push eax
    c.edx = c.esp + 0x1Cu;  // 00643CCE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00643CD2 push edx
    Push(c, c.ecx);  // 00643CD3 push ecx
    c.ecx = R32(c.esi);  // 00643CD4 mov ecx, [esi]
    c.eax = c.esp;  // 00643CD6 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00643CD8 mov [esp+0x34], esp
    Push(c, 0x6430B0u);  // 00643CDC push 0x6430B0
    Push(c, 0x0u);  // 00643CE1 push 0x00
    Push(c, 0x0u);  // 00643CE3 push 0x00
    Push(c, 0x0u);  // 00643CE5 push 0x00
    Push(c, 0x0u);  // 00643CE7 push 0x00
    W32(c.eax, c.ecx);  // 00643CE9 mov [eax], ecx
    CallAt(c, 0x0045B9E0, 0x00643CF0);  // 00643CEB call 0x0045B9E0
    c.esp = c.esp + 0x30u;  // 00643CF0 add esp, 0x30
loc_00643CF3:
    c.ecx = c.esp + 0x48u;  // 00643CF3 lea ecx, [esp+0x48]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 00643CF7 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x00643D01);  // 00643CFC call 0x0011D640
    c.ecx = c.esp + 0x4Cu;  // 00643D01 lea ecx, [esp+0x4C]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00643D05 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00643D12);  // 00643D0D call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 00643D12 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 00643D16 pop edi
    W32(c.fs_base, c.ecx);  // 00643D17 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00643D1E pop esi
    c.esp = c.esp + 0x38u;  // 00643D1F add esp, 0x38
    return Ret(c);  // 00643D22 ret
}

// BroLvl_pianlupo_Event1FlakPuffs (00643D30): calls DynArray_Reserve12_PROLOGUE (4 times), Scr_StartThread_ent_arrvec_TracerSweepAttributes_hash_PIANLUPO, Scr_StartThread_ent_str_f_f_PIANLUPO ("ev1_flakpuff2", "ev1_flakpuff1"), Scr_StartThread_ent_str_f_f_PIANLUPO ("ev1_flakpuff4", "ev1_flakpuff3"), Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_Event1FlakPuffs(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00643D30 push 0xFFFFFFFF
    Push(c, 0x357317u);  // 00643D32 push 0x357317
    c.eax = R32(c.fs_base);  // 00643D37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00643D3D push eax
    W32(c.fs_base, c.esp);  // 00643D3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00643D45 sub esp, 0x40
    Push(c, c.ebx);  // 00643D48 push ebx
    Push(c, c.ebp);  // 00643D49 push ebp
    c.ebx = 0u;  // 00643D4A xor ebx, ebx
    Push(c, c.esi);  // 00643D4C push esi
    Push(c, c.edi);  // 00643D4D push edi
    W32(c.esp + 0x20u, c.ebx);  // 00643D4E mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00643D52 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00643D56 mov [esp+0x28], ebx
    LoadSS(c, 0, R32(0x83EB20u));  // 00643D5A movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00643D62 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 00643D68 movss xmm0, dword ptr [0x007BD0C8]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00643D70 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7C6490u));  // 00643D76 movss xmm0, dword ptr [0x007C6490]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00643D7E movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 00643D84 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00643D8C movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x8124A0u));  // 00643D92 movss xmm0, dword ptr [0x008124A0]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00643D9A movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x81249Cu));  // 00643DA0 movss xmm0, dword ptr [0x0081249C]
    Push(c, 0x4u);  // 00643DA8 push 0x04
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00643DAA movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x812498u));  // 00643DB0 movss xmm0, dword ptr [0x00812498]
    c.esi = 0x3u;  // 00643DB8 mov esi, 0x03
    Push(c, 0x1u);  // 00643DBD push 0x01
    c.ecx = c.esp + 0x28u;  // 00643DBF lea ecx, [esp+0x28]
    W32(c.esp + 0x60u, c.ebx);  // 00643DC3 mov [esp+0x60], ebx
    W32(c.esp + 0x40u, c.esi);  // 00643DC7 mov [esp+0x40], esi
    W32(c.esp + 0x44u, 0x7u);  // 00643DCB mov dword ptr [esp+0x44], 0x07
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00643DD3 movss [esp+0x3C], xmm0
    CallAt(c, 0x0045CDE0, 0x00643DDE);  // 00643DD9 call 0x0045CDE0
    c.edi = R32(c.esp + 0x20u);  // 00643DDE mov edi, [esp+0x20]
    c.ecx = R32(c.esp + 0x2Cu);  // 00643DE2 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 00643DE6 mov edx, [esp+0x30]
    LoadSS(c, 0, R32(0x812494u));  // 00643DEA movss xmm0, dword ptr [0x00812494]
    c.eax = c.edi;  // 00643DF2 mov eax, edi
    W32(c.eax, c.ecx);  // 00643DF4 mov [eax], ecx
    c.ecx = R32(c.esp + 0x34u);  // 00643DF6 mov ecx, [esp+0x34]
    W32(c.eax + 0x4u, c.edx);  // 00643DFA mov [eax+0x04], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00643DFD movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x812490u));  // 00643E03 movss xmm0, dword ptr [0x00812490]
    W32(c.eax + 0x8u, c.ecx);  // 00643E0B mov [eax+0x08], ecx
    ua = R32(c.esp + 0x28u); ub = 0x1u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00643E13 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x81248Cu));  // 00643E19 movss xmm0, dword ptr [0x0081248C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00643E21 movss [esp+0x34], xmm0
    if (ua <= ub) {  // 00643E27 jnbe 0x00643E3A
        Push(c, 0x5u);  // 00643E29 push 0x05
        Push(c, 0x2u);  // 00643E2B push 0x02
        c.ecx = c.esp + 0x28u;  // 00643E2D lea ecx, [esp+0x28]
        CallAt(c, 0x0045CDE0, 0x00643E36);  // 00643E31 call 0x0045CDE0
        c.edi = R32(c.esp + 0x20u);  // 00643E36 mov edi, [esp+0x20]
    }
    c.edx = R32(c.esp + 0x2Cu);  // 00643E3A mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 00643E3E mov eax, [esp+0x30]
    LoadSS(c, 0, R32(0x812488u));  // 00643E42 movss xmm0, dword ptr [0x00812488]
    c.ecx = R32(c.esp + 0x34u);  // 00643E4A mov ecx, [esp+0x34]
    W32(c.edi + 0xCu, c.edx);  // 00643E4E mov [edi+0x0C], edx
    W32(c.edi + 0x10u, c.eax);  // 00643E51 mov [edi+0x10], eax
    ua = R32(c.esp + 0x28u); ub = 0x2u;
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00643E59 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x812484u));  // 00643E5F movss xmm0, dword ptr [0x00812484]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00643E67 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x812480u));  // 00643E6D movss xmm0, dword ptr [0x00812480]
    W32(c.edi + 0x14u, c.ecx);  // 00643E75 mov [edi+0x14], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00643E78 movss [esp+0x34], xmm0
    if (ua <= ub) {  // 00643E7E jnbe 0x00643E90
        Push(c, 0x6u);  // 00643E80 push 0x06
        Push(c, c.esi);  // 00643E82 push esi
        c.ecx = c.esp + 0x28u;  // 00643E83 lea ecx, [esp+0x28]
        CallAt(c, 0x0045CDE0, 0x00643E8C);  // 00643E87 call 0x0045CDE0
        c.edi = R32(c.esp + 0x20u);  // 00643E8C mov edi, [esp+0x20]
    }
    c.edx = R32(c.esp + 0x2Cu);  // 00643E90 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 00643E94 mov eax, [esp+0x30]
    LoadSS(c, 0, R32(0x81247Cu));  // 00643E98 movss xmm0, dword ptr [0x0081247C]
    c.ecx = R32(c.esp + 0x34u);  // 00643EA0 mov ecx, [esp+0x34]
    W32(c.edi + 0x18u, c.edx);  // 00643EA4 mov [edi+0x18], edx
    W32(c.edi + 0x1Cu, c.eax);  // 00643EA7 mov [edi+0x1C], eax
    ua = R32(c.esp + 0x28u); ub = c.esi;
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00643EAE movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x812478u));  // 00643EB4 movss xmm0, dword ptr [0x00812478]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00643EBC movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x812474u));  // 00643EC2 movss xmm0, dword ptr [0x00812474]
    W32(c.edi + 0x20u, c.ecx);  // 00643ECA mov [edi+0x20], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00643ECD movss [esp+0x34], xmm0
    if (ua <= ub) {  // 00643ED3 jnbe 0x00643EE6
        Push(c, 0x7u);  // 00643ED5 push 0x07
        Push(c, 0x4u);  // 00643ED7 push 0x04
        c.ecx = c.esp + 0x28u;  // 00643ED9 lea ecx, [esp+0x28]
        CallAt(c, 0x0045CDE0, 0x00643EE2);  // 00643EDD call 0x0045CDE0
        c.edi = R32(c.esp + 0x20u);  // 00643EE2 mov edi, [esp+0x20]
    }
    c.edx = R32(c.esp + 0x2Cu);  // 00643EE6 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 00643EEA mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 00643EEE mov ecx, [esp+0x34]
    W32(c.edi + 0x24u, c.edx);  // 00643EF2 mov [edi+0x24], edx
    W32(c.edi + 0x28u, c.eax);  // 00643EF5 mov [edi+0x28], eax
    W32(c.edi + 0x2Cu, c.ecx);  // 00643EF8 mov [edi+0x2C], ecx
    c.eax = R32(0x921F04u);  // 00643EFB mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 00643F02 jz 0x00643F09
        c.ecx = c.eax + 0x4u;  // 00643F04 lea ecx, [eax+0x04]
        goto loc_00643F0B;  // 00643F07 jmp 0x00643F0B
    }
    c.ecx = 0u;  // 00643F09 xor ecx, ecx
loc_00643F0B:
    c.edx = c.esp + 0x10u;  // 00643F0B lea edx, [esp+0x10]
    Push(c, c.edx);  // 00643F0F push edx
    c.eax = c.esp + 0x3Cu;  // 00643F10 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00643F14 push eax
    c.edx = c.esp + 0x28u;  // 00643F15 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00643F19 push edx
    Push(c, c.ecx);  // 00643F1A push ecx
    c.ecx = R32(c.ecx);  // 00643F1B mov ecx, [ecx]
    c.eax = c.esp;  // 00643F1D mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00643F1F mov [esp+0x28], esp
    Push(c, 0x642F10u);  // 00643F23 push 0x642F10
    Push(c, c.ebx);  // 00643F28 push ebx
    Push(c, c.ebx);  // 00643F29 push ebx
    Push(c, c.ebx);  // 00643F2A push ebx
    Push(c, c.ebx);  // 00643F2B push ebx
    W32(c.esp + 0x34u, 0xD981F7EBu);  // 00643F2C mov dword ptr [esp+0x34], 0xD981F7EB
    W32(c.eax, c.ecx);  // 00643F34 mov [eax], ecx
    CallAt(c, 0x00660BC0, 0x00643F3B);  // 00643F36 call 0x00660BC0
    c.eax = R32(0x921F04u);  // 00643F3B mov eax, [0x00921F04]
    c.esp = c.esp + 0x24u;  // 00643F40 add esp, 0x24
    if (c.eax != c.ebx) {  // 00643F45 jz 0x00643F4C
        c.ebp = c.eax + 0x4u;  // 00643F47 lea ebp, [eax+0x04]
        goto loc_00643F4E;  // 00643F4A jmp 0x00643F4E
    }
    c.ebp = 0u;  // 00643F4C xor ebp, ebp
loc_00643F4E:
    Push(c, 0x812464u);  // 00643F4E push 0x812464
    c.ecx = c.esp + 0x1Cu;  // 00643F53 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00643F5C);  // 00643F57 call 0x0011EB50
    c.esi = c.eax;  // 00643F5C mov esi, eax
    Push(c, 0x812454u);  // 00643F5E push 0x812454
    c.ecx = c.esp + 0x18u;  // 00643F63 lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 00643F67 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011EB50, 0x00643F71);  // 00643F6C call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00643F71 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00643F75 push edx
    Push(c, c.esi);  // 00643F76 push esi
    Push(c, c.eax);  // 00643F77 push eax
    Push(c, c.ecx);  // 00643F78 push ecx
    c.ecx = R32(c.ebp);  // 00643F79 mov ecx, [ebp]
    c.eax = c.esp;  // 00643F7C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00643F7E mov [esp+0x2C], esp
    Push(c, 0x643BB0u);  // 00643F82 push 0x643BB0
    Push(c, c.ebx);  // 00643F87 push ebx
    Push(c, c.ebx);  // 00643F88 push ebx
    Push(c, c.ebx);  // 00643F89 push ebx
    Push(c, c.ebx);  // 00643F8A push ebx
    W8(c.esp + 0x7Cu, uint8_t(0x2u));  // 00643F8B mov byte ptr [esp+0x7C], 0x02
    W32(c.esp + 0x34u, 0xD981F7EBu);  // 00643F90 mov dword ptr [esp+0x34], 0xD981F7EB
    W32(c.eax, c.ecx);  // 00643F98 mov [eax], ecx
    CallAt(c, 0x00660090, 0x00643F9F);  // 00643F9A call 0x00660090
    c.esp = c.esp + 0x24u;  // 00643F9F add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 00643FA2 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00643FA6 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x00643FB0);  // 00643FAB call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00643FB0 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00643FB4 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x00643FBD);  // 00643FB8 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00643FBD mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 00643FC4 jz 0x00643FCB
        c.ebp = c.eax + 0x4u;  // 00643FC6 lea ebp, [eax+0x04]
        goto loc_00643FCD;  // 00643FC9 jmp 0x00643FCD
    }
    c.ebp = 0u;  // 00643FCB xor ebp, ebp
loc_00643FCD:
    Push(c, 0x812444u);  // 00643FCD push 0x812444
    c.ecx = c.esp + 0x14u;  // 00643FD2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00643FDB);  // 00643FD6 call 0x0011EB50
    c.esi = c.eax;  // 00643FDB mov esi, eax
    Push(c, 0x812434u);  // 00643FDD push 0x812434
    c.ecx = c.esp + 0x18u;  // 00643FE2 lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 00643FE6 mov byte ptr [esp+0x5C], 0x03
    CallAt(c, 0x0011EB50, 0x00643FF0);  // 00643FEB call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 00643FF0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00643FF4 push edx
    Push(c, c.esi);  // 00643FF5 push esi
    Push(c, c.eax);  // 00643FF6 push eax
    Push(c, c.ecx);  // 00643FF7 push ecx
    c.ecx = R32(c.ebp);  // 00643FF8 mov ecx, [ebp]
    c.eax = c.esp;  // 00643FFB mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00643FFD mov [esp+0x2C], esp
    Push(c, 0x643BB0u);  // 00644001 push 0x643BB0
    Push(c, c.ebx);  // 00644006 push ebx
    Push(c, c.ebx);  // 00644007 push ebx
    Push(c, c.ebx);  // 00644008 push ebx
    Push(c, c.ebx);  // 00644009 push ebx
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 0064400A mov byte ptr [esp+0x7C], 0x04
    W32(c.esp + 0x3Cu, 0xD981F7EBu);  // 0064400F mov dword ptr [esp+0x3C], 0xD981F7EB
    W32(c.eax, c.ecx);  // 00644017 mov [eax], ecx
    CallAt(c, 0x00660090, 0x0064401E);  // 00644019 call 0x00660090
    c.esp = c.esp + 0x24u;  // 0064401E add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 00644021 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 00644025 mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011D640, 0x0064402F);  // 0064402A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0064402F lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00644033 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x0064403C);  // 00644037 call 0x0011D640
    ua = c.edi; ub = c.ebx;
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0064403E mov dword ptr [esp+0x58], 0xFFFFFFFF
    if (ua != ub) {  // 00644046 jz 0x00644051
        Push(c, c.edi);  // 00644048 push edi
        CallAt(c, 0x002F5E10, 0x0064404E);  // 00644049 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0064404E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x50u);  // 00644051 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 00644055 pop edi
    c.esi = Pop(c);  // 00644056 pop esi
    c.ebp = Pop(c);  // 00644057 pop ebp
    W32(c.fs_base, c.ecx);  // 00644058 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0064405F pop ebx
    c.esp = c.esp + 0x4Cu;  // 00644060 add esp, 0x4C
    return Ret(c);  // 00644063 ret
}

// BroLvl_pianlupo_Ev5FlakPuffThreads (00644400): calls Scr_StartThread_ent_str_f_f_PIANLUPO ("ev5_flak_puff2", "ev5_flak_puff1"), Scr_StartThread_ent_str_f_f_PIANLUPO ("ev5_flak_puff4", "ev5_flak_puff3"), Scr_StartThread_ent_str_f_f_PIANLUPO ("ev5_flak_puff6", "ev5_flak_puff5"), Scr_StartThread_ent_str_f_f_PIANLUPO ("ev5_flak_puff8", "ev5_flak_puff7"); in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev5FlakPuffThreads(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00644400 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00644406 push 0xFFFFFFFF
    Push(c, 0x357393u);  // 00644408 push 0x357393
    Push(c, c.eax);  // 0064440D push eax
    W32(c.fs_base, c.esp);  // 0064440E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00644415 sub esp, 0x18
    Push(c, c.ebx);  // 00644418 push ebx
    Push(c, c.ebp);  // 00644419 push ebp
    Push(c, c.esi);  // 0064441A push esi
    Push(c, c.edi);  // 0064441B push edi
    c.edi = R32(0x921F04u);  // 0064441C mov edi, [0x00921F04]
    if (c.edi != 0) {  // 00644424 jz 0x0064442B
        c.edi = c.edi + 0x4u;  // 00644426 add edi, 0x04
        goto loc_0064442D;  // 00644429 jmp 0x0064442D
    }
    c.edi = 0u;  // 0064442B xor edi, edi
loc_0064442D:
    Push(c, 0x81254Cu);  // 0064442D push 0x81254C
    c.ecx = c.esp + 0x1Cu;  // 00644432 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0064443B);  // 00644436 call 0x0011EB50
    c.esi = c.eax;  // 0064443B mov esi, eax
    Push(c, 0x81253Cu);  // 0064443D push 0x81253C
    c.ecx = c.esp + 0x18u;  // 00644442 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, 0x0u);  // 00644446 mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011EB50, 0x00644453);  // 0064444E call 0x0011EB50
    c.edx = R32(c.edi);  // 00644453 mov edx, [edi]
    c.ecx = c.esp + 0x10u;  // 00644455 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00644459 push ecx
    Push(c, c.esi);  // 0064445A push esi
    Push(c, c.eax);  // 0064445B push eax
    Push(c, c.ecx);  // 0064445C push ecx
    c.eax = c.esp;  // 0064445D mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0064445F mov [esp+0x34], esp
    Push(c, 0x643BB0u);  // 00644463 push 0x643BB0
    Push(c, 0x0u);  // 00644468 push 0x00
    Push(c, 0x0u);  // 0064446A push 0x00
    Push(c, 0x0u);  // 0064446C push 0x00
    c.ebx = 0x7E2B0CA4u;  // 0064446E mov ebx, 0x7E2B0CA4
    Push(c, 0x0u);  // 00644473 push 0x00
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 00644475 mov byte ptr [esp+0x54], 0x01
    W32(c.esp + 0x34u, c.ebx);  // 0064447A mov [esp+0x34], ebx
    W32(c.eax, c.edx);  // 0064447E mov [eax], edx
    CallAt(c, 0x00660090, 0x00644485);  // 00644480 call 0x00660090
    c.esp = c.esp + 0x24u;  // 00644485 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 00644488 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 0064448C mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x00644496);  // 00644491 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00644496 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 00644499 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebp);  // 0064449D mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x006444A6);  // 006444A1 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006444A6 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 006444AD jz 0x006444B4
        c.edi = c.eax + 0x4u;  // 006444AF lea edi, [eax+0x04]
        goto loc_006444B6;  // 006444B2 jmp 0x006444B6
    }
    c.edi = 0u;  // 006444B4 xor edi, edi
loc_006444B6:
    Push(c, 0x81252Cu);  // 006444B6 push 0x81252C
    c.ecx = c.esp + 0x14u;  // 006444BB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006444C4);  // 006444BF call 0x0011EB50
    c.esi = c.eax;  // 006444C4 mov esi, eax
    Push(c, 0x81251Cu);  // 006444C6 push 0x81251C
    c.ecx = c.esp + 0x18u;  // 006444CB lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, 0x2u);  // 006444CF mov dword ptr [esp+0x34], 0x02
    CallAt(c, 0x0011EB50, 0x006444DC);  // 006444D7 call 0x0011EB50
    c.edx = R32(c.edi);  // 006444DC mov edx, [edi]
    c.ecx = c.esp + 0x18u;  // 006444DE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006444E2 push ecx
    Push(c, c.esi);  // 006444E3 push esi
    Push(c, c.eax);  // 006444E4 push eax
    Push(c, c.ecx);  // 006444E5 push ecx
    c.eax = c.esp;  // 006444E6 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006444E8 mov [esp+0x34], esp
    Push(c, 0x643BB0u);  // 006444EC push 0x643BB0
    Push(c, 0x0u);  // 006444F1 push 0x00
    Push(c, 0x0u);  // 006444F3 push 0x00
    Push(c, 0x0u);  // 006444F5 push 0x00
    Push(c, 0x0u);  // 006444F7 push 0x00
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 006444F9 mov byte ptr [esp+0x54], 0x03
    W32(c.esp + 0x3Cu, c.ebx);  // 006444FE mov [esp+0x3C], ebx
    W32(c.eax, c.edx);  // 00644502 mov [eax], edx
    CallAt(c, 0x00660090, 0x00644509);  // 00644504 call 0x00660090
    c.esp = c.esp + 0x24u;  // 00644509 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0064450C lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 00644510 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x0064451A);  // 00644515 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0064451A lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 0064451E mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x00644527);  // 00644522 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00644527 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0064452E jz 0x00644535
        c.edi = c.eax + 0x4u;  // 00644530 lea edi, [eax+0x04]
        goto loc_00644537;  // 00644533 jmp 0x00644537
    }
    c.edi = 0u;  // 00644535 xor edi, edi
loc_00644537:
    Push(c, 0x81250Cu);  // 00644537 push 0x81250C
    c.ecx = c.esp + 0x14u;  // 0064453C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00644545);  // 00644540 call 0x0011EB50
    c.esi = c.eax;  // 00644545 mov esi, eax
    Push(c, 0x8124FCu);  // 00644547 push 0x8124FC
    c.ecx = c.esp + 0x18u;  // 0064454C lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, 0x4u);  // 00644550 mov dword ptr [esp+0x34], 0x04
    CallAt(c, 0x0011EB50, 0x0064455D);  // 00644558 call 0x0011EB50
    c.edx = R32(c.edi);  // 0064455D mov edx, [edi]
    c.ecx = c.esp + 0x18u;  // 0064455F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00644563 push ecx
    Push(c, c.esi);  // 00644564 push esi
    Push(c, c.eax);  // 00644565 push eax
    Push(c, c.ecx);  // 00644566 push ecx
    c.eax = c.esp;  // 00644567 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00644569 mov [esp+0x34], esp
    Push(c, 0x643BB0u);  // 0064456D push 0x643BB0
    Push(c, 0x0u);  // 00644572 push 0x00
    Push(c, 0x0u);  // 00644574 push 0x00
    Push(c, 0x0u);  // 00644576 push 0x00
    Push(c, 0x0u);  // 00644578 push 0x00
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 0064457A mov byte ptr [esp+0x54], 0x05
    W32(c.esp + 0x3Cu, c.ebx);  // 0064457F mov [esp+0x3C], ebx
    W32(c.eax, c.edx);  // 00644583 mov [eax], edx
    CallAt(c, 0x00660090, 0x0064458A);  // 00644585 call 0x00660090
    c.esp = c.esp + 0x24u;  // 0064458A add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0064458D lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x4u));  // 00644591 mov byte ptr [esp+0x30], 0x04
    CallAt(c, 0x0011D640, 0x0064459B);  // 00644596 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0064459B lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 0064459F mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x006445A8);  // 006445A3 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006445A8 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 006445AF jz 0x006445B6
        c.edi = c.eax + 0x4u;  // 006445B1 lea edi, [eax+0x04]
        goto loc_006445B8;  // 006445B4 jmp 0x006445B8
    }
    c.edi = 0u;  // 006445B6 xor edi, edi
loc_006445B8:
    Push(c, 0x8124ECu);  // 006445B8 push 0x8124EC
    c.ecx = c.esp + 0x24u;  // 006445BD lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006445C6);  // 006445C1 call 0x0011EB50
    c.esi = c.eax;  // 006445C6 mov esi, eax
    Push(c, 0x8124DCu);  // 006445C8 push 0x8124DC
    c.ecx = c.esp + 0x20u;  // 006445CD lea ecx, [esp+0x20]
    W32(c.esp + 0x34u, 0x6u);  // 006445D1 mov dword ptr [esp+0x34], 0x06
    CallAt(c, 0x0011EB50, 0x006445DE);  // 006445D9 call 0x0011EB50
    c.edx = R32(c.edi);  // 006445DE mov edx, [edi]
    c.ecx = c.esp + 0x18u;  // 006445E0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006445E4 push ecx
    Push(c, c.esi);  // 006445E5 push esi
    Push(c, c.eax);  // 006445E6 push eax
    Push(c, c.ecx);  // 006445E7 push ecx
    c.eax = c.esp;  // 006445E8 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006445EA mov [esp+0x34], esp
    Push(c, 0x643BB0u);  // 006445EE push 0x643BB0
    Push(c, 0x0u);  // 006445F3 push 0x00
    Push(c, 0x0u);  // 006445F5 push 0x00
    Push(c, 0x0u);  // 006445F7 push 0x00
    Push(c, 0x0u);  // 006445F9 push 0x00
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 006445FB mov byte ptr [esp+0x54], 0x07
    W32(c.esp + 0x3Cu, c.ebx);  // 00644600 mov [esp+0x3C], ebx
    W32(c.eax, c.edx);  // 00644604 mov [eax], edx
    CallAt(c, 0x00660090, 0x0064460B);  // 00644606 call 0x00660090
    c.esp = c.esp + 0x24u;  // 0064460B add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 0064460E lea ecx, [esp+0x1C]
    W8(c.esp + 0x30u, uint8_t(0x6u));  // 00644612 mov byte ptr [esp+0x30], 0x06
    CallAt(c, 0x0011D640, 0x0064461C);  // 00644617 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0064461C lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.ebp);  // 00644620 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x00644629);  // 00644624 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 00644629 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 0064462D pop edi
    c.esi = Pop(c);  // 0064462E pop esi
    c.ebp = Pop(c);  // 0064462F pop ebp
    W32(c.fs_base, c.ecx);  // 00644630 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00644637 pop ebx
    c.esp = c.esp + 0x24u;  // 00644638 add esp, 0x24
    return Ret(c);  // 0064463B ret
}

// BroLvl_pianlupo_Event5FlakPuffs (00644640): calls DynArray_Reserve12_PROLOGUE (8 times), Scr_StartThread_ent_arrvec_TracerSweepAttributes_hash_PIANLUPO, Scr_StartThread_ent_str_f_f_PIANLUPO ("ev5_flak_puff10", "ev5_flak_puff9"), Scr_StartThread_ent_str_f_f_PIANLUPO ("ev5_flak_puff12", "ev5_flak_puff11"), Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_Event5FlakPuffs(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00644640 push 0xFFFFFFFF
    Push(c, 0x3573C5u);  // 00644642 push 0x3573C5
    c.eax = R32(c.fs_base);  // 00644647 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0064464D push eax
    W32(c.fs_base, c.esp);  // 0064464E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00644655 sub esp, 0x40
    Push(c, c.ebp);  // 00644658 push ebp
    c.ebp = 0u;  // 00644659 xor ebp, ebp
    Push(c, c.esi);  // 0064465B push esi
    Push(c, c.edi);  // 0064465C push edi
    W32(c.esp + 0x1Cu, c.ebp);  // 0064465D mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 00644661 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 00644665 mov [esp+0x24], ebp
    LoadSS(c, 0, R32(0x83EB24u));  // 00644669 movss xmm0, dword ptr [0x0083EB24]
    LoadSS(c, 1, R32(0x83EC9Cu));  // 00644671 movss xmm1, dword ptr [0x0083EC9C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00644679 movss [esp+0x3C], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0064467F movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x8125F0u));  // 00644685 movss xmm0, dword ptr [0x008125F0]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0064468D movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8125ECu));  // 00644693 movss xmm0, dword ptr [0x008125EC]
    Push(c, 0x4u);  // 0064469B push 0x04
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0064469D movss [esp+0x44], xmm1
    LoadSS(c, 1, R32(0x83EBF8u));  // 006446A3 movss xmm1, dword ptr [0x0083EBF8]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006446AB movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7F7800u));  // 006446B1 movss xmm0, dword ptr [0x007F7800]
    c.edi = 0x3u;  // 006446B9 mov edi, 0x03
    Push(c, 0x1u);  // 006446BE push 0x01
    c.ecx = c.esp + 0x24u;  // 006446C0 lea ecx, [esp+0x24]
    W32(c.esp + 0x5Cu, c.ebp);  // 006446C4 mov [esp+0x5C], ebp
    W32(c.esp + 0x3Cu, c.edi);  // 006446C8 mov [esp+0x3C], edi
    W32(c.esp + 0x40u, 0xDu);  // 006446CC mov dword ptr [esp+0x40], 0x0D
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 006446D4 movss [esp+0x4C], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006446DA movss [esp+0x38], xmm0
    CallAt(c, 0x0045CDE0, 0x006446E5);  // 006446E0 call 0x0045CDE0
    c.esi = R32(c.esp + 0x1Cu);  // 006446E5 mov esi, [esp+0x1C]
    c.ecx = R32(c.esp + 0x28u);  // 006446E9 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 006446ED mov edx, [esp+0x2C]
    LoadSS(c, 0, R32(0x8125E8u));  // 006446F1 movss xmm0, dword ptr [0x008125E8]
    c.eax = c.esi;  // 006446F9 mov eax, esi
    W32(c.eax, c.ecx);  // 006446FB mov [eax], ecx
    c.ecx = R32(c.esp + 0x30u);  // 006446FD mov ecx, [esp+0x30]
    W32(c.eax + 0x4u, c.edx);  // 00644701 mov [eax+0x04], edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00644704 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8125E4u));  // 0064470A movss xmm0, dword ptr [0x008125E4]
    W32(c.eax + 0x8u, c.ecx);  // 00644712 mov [eax+0x08], ecx
    ua = R32(c.esp + 0x24u); ub = 0x1u;
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0064471A movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8125E0u));  // 00644720 movss xmm0, dword ptr [0x008125E0]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00644728 movss [esp+0x30], xmm0
    if (ua <= ub) {  // 0064472E jnbe 0x00644741
        Push(c, 0x5u);  // 00644730 push 0x05
        Push(c, 0x2u);  // 00644732 push 0x02
        c.ecx = c.esp + 0x24u;  // 00644734 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x0064473D);  // 00644738 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 0064473D mov esi, [esp+0x1C]
    }
    c.edx = R32(c.esp + 0x28u);  // 00644741 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 00644745 mov eax, [esp+0x2C]
    LoadSS(c, 0, R32(0x8125DCu));  // 00644749 movss xmm0, dword ptr [0x008125DC]
    c.ecx = R32(c.esp + 0x30u);  // 00644751 mov ecx, [esp+0x30]
    W32(c.esi + 0xCu, c.edx);  // 00644755 mov [esi+0x0C], edx
    W32(c.esi + 0x10u, c.eax);  // 00644758 mov [esi+0x10], eax
    ua = R32(c.esp + 0x24u); ub = 0x2u;
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00644760 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8125D8u));  // 00644766 movss xmm0, dword ptr [0x008125D8]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0064476E movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8125D4u));  // 00644774 movss xmm0, dword ptr [0x008125D4]
    W32(c.esi + 0x14u, c.ecx);  // 0064477C mov [esi+0x14], ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0064477F movss [esp+0x30], xmm0
    if (ua <= ub) {  // 00644785 jnbe 0x00644797
        Push(c, 0x6u);  // 00644787 push 0x06
        Push(c, c.edi);  // 00644789 push edi
        c.ecx = c.esp + 0x24u;  // 0064478A lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00644793);  // 0064478E call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 00644793 mov esi, [esp+0x1C]
    }
    c.edx = R32(c.esp + 0x28u);  // 00644797 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 0064479B mov eax, [esp+0x2C]
    LoadSS(c, 0, R32(0x8125D0u));  // 0064479F movss xmm0, dword ptr [0x008125D0]
    c.ecx = R32(c.esp + 0x30u);  // 006447A7 mov ecx, [esp+0x30]
    W32(c.esi + 0x18u, c.edx);  // 006447AB mov [esi+0x18], edx
    W32(c.esi + 0x1Cu, c.eax);  // 006447AE mov [esi+0x1C], eax
    ua = R32(c.esp + 0x24u); ub = c.edi;
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006447B5 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8125CCu));  // 006447BB movss xmm0, dword ptr [0x008125CC]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006447C3 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8123B0u));  // 006447C9 movss xmm0, dword ptr [0x008123B0]
    W32(c.esi + 0x20u, c.ecx);  // 006447D1 mov [esi+0x20], ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006447D4 movss [esp+0x30], xmm0
    if (ua <= ub) {  // 006447DA jnbe 0x006447ED
        Push(c, 0x7u);  // 006447DC push 0x07
        Push(c, 0x4u);  // 006447DE push 0x04
        c.ecx = c.esp + 0x24u;  // 006447E0 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x006447E9);  // 006447E4 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 006447E9 mov esi, [esp+0x1C]
    }
    c.edx = R32(c.esp + 0x28u);  // 006447ED mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 006447F1 mov eax, [esp+0x2C]
    LoadSS(c, 0, R32(0x8125C8u));  // 006447F5 movss xmm0, dword ptr [0x008125C8]
    c.ecx = R32(c.esp + 0x30u);  // 006447FD mov ecx, [esp+0x30]
    W32(c.esi + 0x24u, c.edx);  // 00644801 mov [esi+0x24], edx
    W32(c.esi + 0x28u, c.eax);  // 00644804 mov [esi+0x28], eax
    ua = R32(c.esp + 0x24u); ub = 0x4u;
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0064480C movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8125C4u));  // 00644812 movss xmm0, dword ptr [0x008125C4]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0064481A movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8125C0u));  // 00644820 movss xmm0, dword ptr [0x008125C0]
    W32(c.esi + 0x2Cu, c.ecx);  // 00644828 mov [esi+0x2C], ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0064482B movss [esp+0x30], xmm0
    if (ua <= ub) {  // 00644831 jnbe 0x00644844
        Push(c, 0x8u);  // 00644833 push 0x08
        Push(c, 0x5u);  // 00644835 push 0x05
        c.ecx = c.esp + 0x24u;  // 00644837 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00644840);  // 0064483B call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 00644840 mov esi, [esp+0x1C]
    }
    c.edx = R32(c.esp + 0x28u);  // 00644844 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 00644848 mov eax, [esp+0x2C]
    LoadSS(c, 0, R32(0x8125BCu));  // 0064484C movss xmm0, dword ptr [0x008125BC]
    c.ecx = R32(c.esp + 0x30u);  // 00644854 mov ecx, [esp+0x30]
    W32(c.esi + 0x30u, c.edx);  // 00644858 mov [esi+0x30], edx
    W32(c.esi + 0x34u, c.eax);  // 0064485B mov [esi+0x34], eax
    ua = R32(c.esp + 0x24u); ub = 0x5u;
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00644863 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8125B8u));  // 00644869 movss xmm0, dword ptr [0x008125B8]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00644871 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8125B4u));  // 00644877 movss xmm0, dword ptr [0x008125B4]
    W32(c.esi + 0x38u, c.ecx);  // 0064487F mov [esi+0x38], ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00644882 movss [esp+0x30], xmm0
    if (ua <= ub) {  // 00644888 jnbe 0x0064489B
        Push(c, 0x9u);  // 0064488A push 0x09
        Push(c, 0x6u);  // 0064488C push 0x06
        c.ecx = c.esp + 0x24u;  // 0064488E lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00644897);  // 00644892 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 00644897 mov esi, [esp+0x1C]
    }
    c.edx = R32(c.esp + 0x28u);  // 0064489B mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 0064489F mov eax, [esp+0x2C]
    LoadSS(c, 0, R32(0x8125B0u));  // 006448A3 movss xmm0, dword ptr [0x008125B0]
    c.ecx = R32(c.esp + 0x30u);  // 006448AB mov ecx, [esp+0x30]
    W32(c.esi + 0x3Cu, c.edx);  // 006448AF mov [esi+0x3C], edx
    W32(c.esi + 0x40u, c.eax);  // 006448B2 mov [esi+0x40], eax
    ua = R32(c.esp + 0x24u); ub = 0x6u;
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006448BA movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8125ACu));  // 006448C0 movss xmm0, dword ptr [0x008125AC]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006448C8 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8125A8u));  // 006448CE movss xmm0, dword ptr [0x008125A8]
    W32(c.esi + 0x44u, c.ecx);  // 006448D6 mov [esi+0x44], ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006448D9 movss [esp+0x30], xmm0
    if (ua <= ub) {  // 006448DF jnbe 0x006448F2
        Push(c, 0xAu);  // 006448E1 push 0x0A
        Push(c, 0x7u);  // 006448E3 push 0x07
        c.ecx = c.esp + 0x24u;  // 006448E5 lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x006448EE);  // 006448E9 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 006448EE mov esi, [esp+0x1C]
    }
    c.edx = R32(c.esp + 0x28u);  // 006448F2 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 006448F6 mov eax, [esp+0x2C]
    LoadSS(c, 0, R32(0x8125A4u));  // 006448FA movss xmm0, dword ptr [0x008125A4]
    c.ecx = R32(c.esp + 0x30u);  // 00644902 mov ecx, [esp+0x30]
    W32(c.esi + 0x48u, c.edx);  // 00644906 mov [esi+0x48], edx
    W32(c.esi + 0x4Cu, c.eax);  // 00644909 mov [esi+0x4C], eax
    ua = R32(c.esp + 0x24u); ub = 0x7u;
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00644911 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8125A0u));  // 00644917 movss xmm0, dword ptr [0x008125A0]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0064491F movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x81259Cu));  // 00644925 movss xmm0, dword ptr [0x0081259C]
    W32(c.esi + 0x50u, c.ecx);  // 0064492D mov [esi+0x50], ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00644930 movss [esp+0x30], xmm0
    if (ua <= ub) {  // 00644936 jnbe 0x00644949
        Push(c, 0xBu);  // 00644938 push 0x0B
        Push(c, 0x8u);  // 0064493A push 0x08
        c.ecx = c.esp + 0x24u;  // 0064493C lea ecx, [esp+0x24]
        CallAt(c, 0x0045CDE0, 0x00644945);  // 00644940 call 0x0045CDE0
        c.esi = R32(c.esp + 0x1Cu);  // 00644945 mov esi, [esp+0x1C]
    }
    c.edx = R32(c.esp + 0x28u);  // 00644949 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 0064494D mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 00644951 mov ecx, [esp+0x30]
    W32(c.esi + 0x54u, c.edx);  // 00644955 mov [esi+0x54], edx
    W32(c.esi + 0x58u, c.eax);  // 00644958 mov [esi+0x58], eax
    W32(c.esi + 0x5Cu, c.ecx);  // 0064495B mov [esi+0x5C], ecx
    c.ecx = R32(0x921F04u);  // 0064495E mov ecx, [0x00921F04]
    if (c.ecx != c.ebp) {  // 00644966 jz 0x0064496D
        c.ecx = c.ecx + 0x4u;  // 00644968 add ecx, 0x04
        goto loc_0064496F;  // 0064496B jmp 0x0064496F
    }
    c.ecx = 0u;  // 0064496D xor ecx, ecx
loc_0064496F:
    c.edx = c.esp + 0xCu;  // 0064496F lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00644973 push edx
    c.eax = c.esp + 0x38u;  // 00644974 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00644978 push eax
    c.edx = c.esp + 0x24u;  // 00644979 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0064497D push edx
    Push(c, c.ecx);  // 0064497E push ecx
    c.ecx = R32(c.ecx);  // 0064497F mov ecx, [ecx]
    c.eax = c.esp;  // 00644981 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00644983 mov [esp+0x24], esp
    Push(c, 0x642F10u);  // 00644987 push 0x642F10
    Push(c, c.ebp);  // 0064498C push ebp
    Push(c, c.ebp);  // 0064498D push ebp
    Push(c, c.ebp);  // 0064498E push ebp
    Push(c, c.ebp);  // 0064498F push ebp
    W32(c.esp + 0x30u, 0x5EB4BBF5u);  // 00644990 mov dword ptr [esp+0x30], 0x5EB4BBF5
    W32(c.eax, c.ecx);  // 00644998 mov [eax], ecx
    CallAt(c, 0x00660BC0, 0x0064499F);  // 0064499A call 0x00660BC0
    c.eax = R32(0x921F04u);  // 0064499F mov eax, [0x00921F04]
    c.esp = c.esp + 0x24u;  // 006449A4 add esp, 0x24
    if (c.eax != c.ebp) {  // 006449A9 jz 0x006449AE
        c.ebp = c.eax + 0x4u;  // 006449AB lea ebp, [eax+0x04]
    }
    Push(c, 0x81258Cu);  // 006449AE push 0x81258C
    c.ecx = c.esp + 0x18u;  // 006449B3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006449BC);  // 006449B7 call 0x0011EB50
    c.edi = c.eax;  // 006449BC mov edi, eax
    Push(c, 0x81257Cu);  // 006449BE push 0x81257C
    c.ecx = c.esp + 0x14u;  // 006449C3 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 006449C7 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011EB50, 0x006449D1);  // 006449CC call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 006449D1 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006449D5 push edx
    Push(c, c.edi);  // 006449D6 push edi
    Push(c, c.eax);  // 006449D7 push eax
    Push(c, c.ecx);  // 006449D8 push ecx
    c.ecx = R32(c.ebp);  // 006449D9 mov ecx, [ebp]
    c.eax = c.esp;  // 006449DC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006449DE mov [esp+0x28], esp
    Push(c, 0x643BB0u);  // 006449E2 push 0x643BB0
    Push(c, 0x0u);  // 006449E7 push 0x00
    Push(c, 0x0u);  // 006449E9 push 0x00
    Push(c, 0x0u);  // 006449EB push 0x00
    Push(c, 0x0u);  // 006449ED push 0x00
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 006449EF mov byte ptr [esp+0x78], 0x02
    W32(c.esp + 0x30u, 0x5EB4BBF5u);  // 006449F4 mov dword ptr [esp+0x30], 0x5EB4BBF5
    W32(c.eax, c.ecx);  // 006449FC mov [eax], ecx
    CallAt(c, 0x00660090, 0x00644A03);  // 006449FE call 0x00660090
    c.esp = c.esp + 0x24u;  // 00644A03 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 00644A06 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 00644A0A mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x00644A14);  // 00644A0F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00644A14 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 00644A18 mov byte ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D640, 0x00644A22);  // 00644A1D call 0x0011D640
    c.eax = R32(0x921F04u);  // 00644A22 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00644A29 jz 0x00644A30
        c.ebp = c.eax + 0x4u;  // 00644A2B lea ebp, [eax+0x04]
        goto loc_00644A32;  // 00644A2E jmp 0x00644A32
    }
    c.ebp = 0u;  // 00644A30 xor ebp, ebp
loc_00644A32:
    Push(c, 0x81256Cu);  // 00644A32 push 0x81256C
    c.ecx = c.esp + 0x10u;  // 00644A37 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00644A40);  // 00644A3B call 0x0011EB50
    c.edi = c.eax;  // 00644A40 mov edi, eax
    Push(c, 0x81255Cu);  // 00644A42 push 0x81255C
    c.ecx = c.esp + 0x14u;  // 00644A47 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 00644A4B mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011EB50, 0x00644A55);  // 00644A50 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 00644A55 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00644A59 push edx
    Push(c, c.edi);  // 00644A5A push edi
    Push(c, c.eax);  // 00644A5B push eax
    Push(c, c.ecx);  // 00644A5C push ecx
    c.ecx = R32(c.ebp);  // 00644A5D mov ecx, [ebp]
    c.eax = c.esp;  // 00644A60 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00644A62 mov [esp+0x28], esp
    Push(c, 0x643BB0u);  // 00644A66 push 0x643BB0
    Push(c, 0x0u);  // 00644A6B push 0x00
    Push(c, 0x0u);  // 00644A6D push 0x00
    Push(c, 0x0u);  // 00644A6F push 0x00
    Push(c, 0x0u);  // 00644A71 push 0x00
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 00644A73 mov byte ptr [esp+0x78], 0x04
    W32(c.esp + 0x38u, 0x5EB4BBF5u);  // 00644A78 mov dword ptr [esp+0x38], 0x5EB4BBF5
    W32(c.eax, c.ecx);  // 00644A80 mov [eax], ecx
    CallAt(c, 0x00660090, 0x00644A87);  // 00644A82 call 0x00660090
    c.esp = c.esp + 0x24u;  // 00644A87 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 00644A8A lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 00644A8E mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D640, 0x00644A98);  // 00644A93 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00644A98 lea ecx, [esp+0x0C]
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 00644A9C mov byte ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D640, 0x00644AA6);  // 00644AA1 call 0x0011D640
    ua = c.esi;
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00644AA8 mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (ua != 0) {  // 00644AB0 jz 0x00644ABB
        Push(c, c.esi);  // 00644AB2 push esi
        CallAt(c, 0x002F5E10, 0x00644AB8);  // 00644AB3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00644AB8 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 00644ABB mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 00644ABF pop edi
    c.esi = Pop(c);  // 00644AC0 pop esi
    W32(c.fs_base, c.ecx);  // 00644AC1 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00644AC8 pop ebp
    c.esp = c.esp + 0x4Cu;  // 00644AC9 add esp, 0x4C
    return Ret(c);  // 00644ACC ret
}

// Bro_pianlupo__event3_wave2_end (0064B1F0): calls the script interface's GScr_GetEntArray ("evt4_bridge_spawn"), Scr_HashName ("piano_lupo::event3_wave2_end"), the script interface's GScr_GetEntVar, Scr_HashName ("event3_wave2 end"), the script interface's Scr_QueueNotify (3 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("evt4_bridge_spawn"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Bro_pianlupo__event3_wave2_end(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0064B1F0 push 0xFFFFFFFF
    Push(c, 0x35788Bu);  // 0064B1F2 push 0x35788B
    c.eax = R32(c.fs_base);  // 0064B1F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0064B1FD push eax
    W32(c.fs_base, c.esp);  // 0064B1FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0064B205 sub esp, 0x0C
    Push(c, c.esi);  // 0064B208 push esi
    Push(c, 0x812A48u);  // 0064B209 push 0x812A48
    c.ecx = c.esp + 0x8u;  // 0064B20E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0064B217);  // 0064B212 call 0x0011EB50
    Push(c, 0x0u);  // 0064B217 push 0x00
    Push(c, 0x0u);  // 0064B219 push 0x00
    Push(c, 0x0u);  // 0064B21B push 0x00
    c.eax = c.esp + 0x10u;  // 0064B21D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0064B221 push 0xD786B4C
    Push(c, c.eax);  // 0064B226 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0064B227 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0064B235);  // 0064B22F call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 0064B235 lea ecx, [esp+0x20]
    Push(c, 0x812A28u);  // 0064B239 push 0x812A28
    Push(c, c.ecx);  // 0064B23E push ecx
    c.esi = c.eax;  // 0064B23F mov esi, eax
    CallAt(c, 0x0011D890, 0x0064B246);  // 0064B241 call 0x0011D890
    c.eax = R32(c.eax);  // 0064B246 mov eax, [eax]
    Push(c, c.eax);  // 0064B248 push eax
    Push(c, 0xE2A210CFu);  // 0064B249 push 0xE2A210CF
    Push(c, c.esi);  // 0064B24E push esi
    CallAt(c, R32(0x9221C0u), 0x0064B255);  // 0064B24F call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 0064B255 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 0064B258 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0064B25C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0064B269);  // 0064B264 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0064B269 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0064B270 jz 0x0064B277
        c.esi = c.eax + 0x4u;  // 0064B272 lea esi, [eax+0x04]
        goto loc_0064B279;  // 0064B275 jmp 0x0064B279
    }
    c.esi = 0u;  // 0064B277 xor esi, esi
loc_0064B279:
    c.edx = c.esp + 0xCu;  // 0064B279 lea edx, [esp+0x0C]
    Push(c, 0x80E710u);  // 0064B27D push 0x80E710
    Push(c, c.edx);  // 0064B282 push edx
    CallAt(c, 0x0011D890, 0x0064B288);  // 0064B283 call 0x0011D890
    c.eax = R32(c.eax);  // 0064B288 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0064B28A mov ecx, [esi]
    Push(c, c.eax);  // 0064B28C push eax
    Push(c, c.ecx);  // 0064B28D push ecx
    CallAt(c, R32(0x9221A4u), 0x0064B294);  // 0064B28E call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064B294 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0064B299 add esp, 0x10
    if (c.eax != 0) {  // 0064B29E jz 0x0064B2A5
        c.eax = c.eax + 0x4u;  // 0064B2A0 add eax, 0x04
        goto loc_0064B2A7;  // 0064B2A3 jmp 0x0064B2A7
    }
    c.eax = 0u;  // 0064B2A5 xor eax, eax
loc_0064B2A7:
    c.eax = R32(c.eax);  // 0064B2A7 mov eax, [eax]
    Push(c, 0xD70E427Fu);  // 0064B2A9 push 0xD70E427F
    Push(c, c.eax);  // 0064B2AE push eax
    CallAt(c, R32(0x9221A4u), 0x0064B2B5);  // 0064B2AF call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064B2B5 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064B2BA add esp, 0x08
    if (c.eax != 0) {  // 0064B2BF jz 0x0064B2C6
        c.eax = c.eax + 0x4u;  // 0064B2C1 add eax, 0x04
        goto loc_0064B2C8;  // 0064B2C4 jmp 0x0064B2C8
    }
    c.eax = 0u;  // 0064B2C6 xor eax, eax
loc_0064B2C8:
    c.eax = R32(c.eax);  // 0064B2C8 mov eax, [eax]
    Push(c, 0x3982F69Fu);  // 0064B2CA push 0x3982F69F
    Push(c, c.eax);  // 0064B2CF push eax
    CallAt(c, R32(0x9221A4u), 0x0064B2D6);  // 0064B2D0 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064B2D6 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064B2DB add esp, 0x08
    if (c.eax != 0) {  // 0064B2E0 jz 0x0064B2E7
        c.eax = c.eax + 0x4u;  // 0064B2E2 add eax, 0x04
        goto loc_0064B2E9;  // 0064B2E5 jmp 0x0064B2E9
    }
    c.eax = 0u;  // 0064B2E7 xor eax, eax
loc_0064B2E9:
    c.esi = R32(c.eax);  // 0064B2E9 mov esi, [eax]
    Push(c, 0xCu);  // 0064B2EB push 0x0C
    CallAt(c, R32(0x922928u), 0x0064B2F3);  // 0064B2ED call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064B2F3 add esp, 0x04
    if (c.eax != 0) {  // 0064B2F8 jz 0x0064B30C
        W32(c.eax, 0x7F5BA0u);  // 0064B2FA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61E4D0u);  // 0064B300 mov dword ptr [eax+0x04], 0x61E4D0
        W32(c.eax + 0x8u, c.esi);  // 0064B307 mov [eax+0x08], esi
        goto loc_0064B30E;  // 0064B30A jmp 0x0064B30E
    }
    c.eax = 0u;  // 0064B30C xor eax, eax
loc_0064B30E:
    Push(c, 0x0u);  // 0064B30E push 0x00
    Push(c, c.eax);  // 0064B310 push eax
    Push(c, c.esi);  // 0064B311 push esi
    Push(c, 0x0u);  // 0064B312 push 0x00
    Push(c, 0x0u);  // 0064B314 push 0x00
    Push(c, 0x0u);  // 0064B316 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064B31E);  // 0064B318 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0064B31E mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064B323 add esp, 0x18
    if (c.eax != 0) {  // 0064B328 jz 0x0064B32F
        c.eax = c.eax + 0x4u;  // 0064B32A add eax, 0x04
        goto loc_0064B331;  // 0064B32D jmp 0x0064B331
    }
    c.eax = 0u;  // 0064B32F xor eax, eax
loc_0064B331:
    c.esi = R32(c.eax);  // 0064B331 mov esi, [eax]
    Push(c, 0xCu);  // 0064B333 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064B33B);  // 0064B335 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064B33B add esp, 0x04
    if (c.eax != 0) {  // 0064B340 jz 0x0064B354
        W32(c.eax, 0x7F5BA0u);  // 0064B342 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x649760u);  // 0064B348 mov dword ptr [eax+0x04], 0x649760
        W32(c.eax + 0x8u, c.esi);  // 0064B34F mov [eax+0x08], esi
        goto loc_0064B356;  // 0064B352 jmp 0x0064B356
    }
    c.eax = 0u;  // 0064B354 xor eax, eax
loc_0064B356:
    Push(c, 0x0u);  // 0064B356 push 0x00
    Push(c, c.eax);  // 0064B358 push eax
    Push(c, c.esi);  // 0064B359 push esi
    Push(c, 0x0u);  // 0064B35A push 0x00
    Push(c, 0x0u);  // 0064B35C push 0x00
    Push(c, 0x0u);  // 0064B35E push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064B366);  // 0064B360 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0064B366 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064B36B add esp, 0x18
    if (c.eax != 0) {  // 0064B370 jz 0x0064B377
        c.eax = c.eax + 0x4u;  // 0064B372 add eax, 0x04
        goto loc_0064B379;  // 0064B375 jmp 0x0064B379
    }
    c.eax = 0u;  // 0064B377 xor eax, eax
loc_0064B379:
    c.esi = R32(c.eax);  // 0064B379 mov esi, [eax]
    Push(c, 0xCu);  // 0064B37B push 0x0C
    CallAt(c, R32(0x922928u), 0x0064B383);  // 0064B37D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064B383 add esp, 0x04
    if (c.eax != 0) {  // 0064B388 jz 0x0064B39C
        W32(c.eax, 0x7F5BA0u);  // 0064B38A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x62A130u);  // 0064B390 mov dword ptr [eax+0x04], 0x62A130
        W32(c.eax + 0x8u, c.esi);  // 0064B397 mov [eax+0x08], esi
        goto loc_0064B39E;  // 0064B39A jmp 0x0064B39E
    }
    c.eax = 0u;  // 0064B39C xor eax, eax
loc_0064B39E:
    Push(c, 0x0u);  // 0064B39E push 0x00
    Push(c, c.eax);  // 0064B3A0 push eax
    Push(c, c.esi);  // 0064B3A1 push esi
    Push(c, 0x0u);  // 0064B3A2 push 0x00
    Push(c, 0x0u);  // 0064B3A4 push 0x00
    Push(c, 0x0u);  // 0064B3A6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064B3AE);  // 0064B3A8 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0064B3AE mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064B3B3 add esp, 0x18
    if (c.eax != 0) {  // 0064B3B8 jz 0x0064B3BF
        c.eax = c.eax + 0x4u;  // 0064B3BA add eax, 0x04
        goto loc_0064B3C1;  // 0064B3BD jmp 0x0064B3C1
    }
    c.eax = 0u;  // 0064B3BF xor eax, eax
loc_0064B3C1:
    c.esi = R32(c.eax);  // 0064B3C1 mov esi, [eax]
    Push(c, 0xCu);  // 0064B3C3 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064B3CB);  // 0064B3C5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064B3CB add esp, 0x04
    if (c.eax != 0) {  // 0064B3D0 jz 0x0064B3E4
        W32(c.eax, 0x7F5BA0u);  // 0064B3D2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6443D0u);  // 0064B3D8 mov dword ptr [eax+0x04], 0x6443D0
        W32(c.eax + 0x8u, c.esi);  // 0064B3DF mov [eax+0x08], esi
        goto loc_0064B3E6;  // 0064B3E2 jmp 0x0064B3E6
    }
    c.eax = 0u;  // 0064B3E4 xor eax, eax
loc_0064B3E6:
    Push(c, 0x0u);  // 0064B3E6 push 0x00
    Push(c, c.eax);  // 0064B3E8 push eax
    Push(c, c.esi);  // 0064B3E9 push esi
    Push(c, 0x0u);  // 0064B3EA push 0x00
    Push(c, 0x0u);  // 0064B3EC push 0x00
    Push(c, 0x0u);  // 0064B3EE push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064B3F6);  // 0064B3F0 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0064B3F6 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064B3FB add esp, 0x18
    if (c.eax != 0) {  // 0064B400 jz 0x0064B407
        c.eax = c.eax + 0x4u;  // 0064B402 add eax, 0x04
        goto loc_0064B409;  // 0064B405 jmp 0x0064B409
    }
    c.eax = 0u;  // 0064B407 xor eax, eax
loc_0064B409:
    c.esi = R32(c.eax);  // 0064B409 mov esi, [eax]
    Push(c, 0xCu);  // 0064B40B push 0x0C
    CallAt(c, R32(0x922928u), 0x0064B413);  // 0064B40D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064B413 add esp, 0x04
    if (c.eax != 0) {  // 0064B418 jz 0x0064B42C
        W32(c.eax, 0x7F5BA0u);  // 0064B41A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x648690u);  // 0064B420 mov dword ptr [eax+0x04], 0x648690
        W32(c.eax + 0x8u, c.esi);  // 0064B427 mov [eax+0x08], esi
        goto loc_0064B42E;  // 0064B42A jmp 0x0064B42E
    }
    c.eax = 0u;  // 0064B42C xor eax, eax
loc_0064B42E:
    Push(c, 0x0u);  // 0064B42E push 0x00
    Push(c, c.eax);  // 0064B430 push eax
    Push(c, c.esi);  // 0064B431 push esi
    Push(c, 0x0u);  // 0064B432 push 0x00
    Push(c, 0x0u);  // 0064B434 push 0x00
    Push(c, 0x0u);  // 0064B436 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064B43E);  // 0064B438 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064B43E add esp, 0x18
    Push(c, 0x812A48u);  // 0064B441 push 0x812A48
    c.ecx = c.esp + 0xCu;  // 0064B446 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0064B44F);  // 0064B44A call 0x0011EB50
    Push(c, 0x0u);  // 0064B44F push 0x00
    Push(c, 0x0u);  // 0064B451 push 0x00
    Push(c, 0x0u);  // 0064B453 push 0x00
    c.eax = c.esp + 0x14u;  // 0064B455 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0064B459 push 0xD786B4C
    Push(c, c.eax);  // 0064B45E push eax
    W32(c.esp + 0x2Cu, 0x1u);  // 0064B45F mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0064B46D);  // 0064B467 call [0x009221C4]
    Push(c, 0xCu);  // 0064B46D push 0x0C
    c.esi = c.eax;  // 0064B46F mov esi, eax
    CallAt(c, R32(0x922928u), 0x0064B477);  // 0064B471 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0064B477 add esp, 0x18
    if (c.eax != 0) {  // 0064B47C jz 0x0064B490
        W32(c.eax, 0x7F5BA0u);  // 0064B47E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0064B484 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 0064B48B mov [eax+0x08], esi
        goto loc_0064B492;  // 0064B48E jmp 0x0064B492
    }
    c.eax = 0u;  // 0064B490 xor eax, eax
loc_0064B492:
    Push(c, 0x0u);  // 0064B492 push 0x00
    Push(c, c.eax);  // 0064B494 push eax
    Push(c, c.esi);  // 0064B495 push esi
    Push(c, 0x0u);  // 0064B496 push 0x00
    Push(c, 0x0u);  // 0064B498 push 0x00
    Push(c, 0x0u);  // 0064B49A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064B4A2);  // 0064B49C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064B4A2 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0064B4A5 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0064B4A9 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0064B4B6);  // 0064B4B1 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0064B4B6 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 0064B4BA pop esi
    W32(c.fs_base, c.ecx);  // 0064B4BB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0064B4C2 add esp, 0x18
    return Ret(c);  // 0064B4C5 ret
}

// BroLvl_pianlupo_Ev8Bunkers (0064ED50): calls the script interface's GScr_GetEntArray ("ev8_bunker1"), DynArray_Resize, the script interface's GScr_GetEntArray ("ev8_bunker2"), DynArray_Resize, the script interface's GScr_GetEntArray ("ev8_bunker3"), DynArray_Resize, the script interface's GScr_GetEntArray ("ev8_wall1"), DynArray_Resize, the script interface's GScr_GetEntArray ("ev8_wall2"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev8Bunkers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0064ED50 push 0xFFFFFFFF
    Push(c, 0x357C79u);  // 0064ED52 push 0x357C79
    c.eax = R32(c.fs_base);  // 0064ED57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0064ED5D push eax
    W32(c.fs_base, c.esp);  // 0064ED5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0064ED65 push ecx
    c.eax = R32(0x921F04u);  // 0064ED66 mov eax, [0x00921F04]
    Push(c, c.ebx);  // 0064ED6B push ebx
    Push(c, c.ebp);  // 0064ED6C push ebp
    Push(c, c.esi);  // 0064ED6D push esi
    Push(c, c.edi);  // 0064ED6E push edi
    c.ebp = 0u;  // 0064ED6F xor ebp, ebp
    Push(c, 0x80E63Cu);  // 0064ED71 push 0x80E63C
    c.ecx = c.esp + 0x14u;  // 0064ED76 lea ecx, [esp+0x14]
    W32(c.eax + 0x930u, c.ebp);  // 0064ED7A mov [eax+0x930], ebp
    CallAt(c, 0x0011EB50, 0x0064ED85);  // 0064ED80 call 0x0011EB50
    Push(c, c.ebp);  // 0064ED85 push ebp
    Push(c, c.ebp);  // 0064ED86 push ebp
    Push(c, c.ebp);  // 0064ED87 push ebp
    c.ecx = c.esp + 0x1Cu;  // 0064ED88 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064ED8C push 0xD786B4C
    Push(c, c.ecx);  // 0064ED91 push ecx
    W32(c.esp + 0x30u, c.ebp);  // 0064ED92 mov [esp+0x30], ebp
    CallAt(c, R32(0x9221C4u), 0x0064ED9C);  // 0064ED96 call [0x009221C4]
    c.esi = R32(0x921F04u);  // 0064ED9C mov esi, [0x00921F04]
    c.esi = c.esi + 0x8A4u;  // 0064EDA2 add esi, 0x8A4
    c.edi = c.eax;  // 0064EDA8 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 0064EDAA mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 0064EDAD add esp, 0x14
    ua = c.eax; ub = c.ebp;
    c.ebx = 0x1u;  // 0064EDB2 mov ebx, 0x01
    if (ua <= ub) {  // 0064EDB7 jnbe 0x0064EDC3
        Push(c, 0x4u);  // 0064EDB9 push 0x04
        Push(c, c.ebx);  // 0064EDBB push ebx
        c.ecx = c.esi;  // 0064EDBC mov ecx, esi
        CallAt(c, 0x00015A90, 0x0064EDC3);  // 0064EDBE call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0064EDC3 mov esi, [esi]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0064EDC5 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 0064EDC8 lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 0064EDCC mov [esi], edi
    W32(c.esp + 0x1Cu, c.ebp);  // 0064EDCE mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x0064EDD7);  // 0064EDD2 call 0x0011D640
    Push(c, 0x80E60Cu);  // 0064EDD7 push 0x80E60C
    c.ecx = c.esp + 0x14u;  // 0064EDDC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064EDE5);  // 0064EDE0 call 0x0011EB50
    Push(c, 0x0u);  // 0064EDE5 push 0x00
    Push(c, 0x0u);  // 0064EDE7 push 0x00
    Push(c, 0x0u);  // 0064EDE9 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0064EDEB lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064EDEF push 0xD786B4C
    Push(c, c.edx);  // 0064EDF4 push edx
    W32(c.esp + 0x30u, c.ebx);  // 0064EDF5 mov [esp+0x30], ebx
    CallAt(c, R32(0x9221C4u), 0x0064EDFF);  // 0064EDF9 call [0x009221C4]
    c.esi = R32(0x921F04u);  // 0064EDFF mov esi, [0x00921F04]
    c.esi = c.esi + 0x8A4u;  // 0064EE05 add esi, 0x8A4
    c.edi = c.eax;  // 0064EE0B mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 0064EE0D mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 0064EE10 add esp, 0x14
    if (c.eax <= c.ebx) {  // 0064EE15 jnbe 0x0064EE22
        Push(c, 0x5u);  // 0064EE17 push 0x05
        Push(c, 0x2u);  // 0064EE19 push 0x02
        c.ecx = c.esi;  // 0064EE1B mov ecx, esi
        CallAt(c, 0x00015A90, 0x0064EE22);  // 0064EE1D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0064EE22 mov esi, [esi]
    c.esi = c.esi + 0x4u;  // 0064EE24 add esi, 0x04
    c.ecx = c.esp + 0x10u;  // 0064EE27 lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 0064EE2B mov [esi], edi
    W32(c.esp + 0x1Cu, c.ebp);  // 0064EE2D mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x0064EE36);  // 0064EE31 call 0x0011D640
    Push(c, 0x80E600u);  // 0064EE36 push 0x80E600
    c.ecx = c.esp + 0x14u;  // 0064EE3B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064EE44);  // 0064EE3F call 0x0011EB50
    Push(c, 0x0u);  // 0064EE44 push 0x00
    Push(c, 0x0u);  // 0064EE46 push 0x00
    Push(c, 0x0u);  // 0064EE48 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0064EE4A lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064EE4E push 0xD786B4C
    Push(c, c.eax);  // 0064EE53 push eax
    W32(c.esp + 0x30u, 0x2u);  // 0064EE54 mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9221C4u), 0x0064EE62);  // 0064EE5C call [0x009221C4]
    c.esi = R32(0x921F04u);  // 0064EE62 mov esi, [0x00921F04]
    c.esi = c.esi + 0x8A4u;  // 0064EE68 add esi, 0x8A4
    c.edi = c.eax;  // 0064EE6E mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 0064EE70 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 0064EE73 add esp, 0x14
    ua = c.eax; ub = 0x2u;
    c.ebx = 0x3u;  // 0064EE79 mov ebx, 0x03
    if (ua <= ub) {  // 0064EE7E jnbe 0x0064EE8A
        Push(c, 0x6u);  // 0064EE80 push 0x06
        Push(c, c.ebx);  // 0064EE82 push ebx
        c.ecx = c.esi;  // 0064EE83 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0064EE8A);  // 0064EE85 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0064EE8A mov esi, [esi]
    c.esi = c.esi + 0x8u;  // 0064EE8C add esi, 0x08
    c.ecx = c.esp + 0x10u;  // 0064EE8F lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 0064EE93 mov [esi], edi
    W32(c.esp + 0x1Cu, c.ebp);  // 0064EE95 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x0064EE9E);  // 0064EE99 call 0x0011D640
    Push(c, 0x80F5F4u);  // 0064EE9E push 0x80F5F4
    c.ecx = c.esp + 0x14u;  // 0064EEA3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064EEAC);  // 0064EEA7 call 0x0011EB50
    Push(c, 0x0u);  // 0064EEAC push 0x00
    Push(c, 0x0u);  // 0064EEAE push 0x00
    Push(c, 0x0u);  // 0064EEB0 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0064EEB2 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064EEB6 push 0xD786B4C
    Push(c, c.ecx);  // 0064EEBB push ecx
    W32(c.esp + 0x30u, c.ebx);  // 0064EEBC mov [esp+0x30], ebx
    CallAt(c, R32(0x9221C4u), 0x0064EEC6);  // 0064EEC0 call [0x009221C4]
    c.esi = R32(0x921F04u);  // 0064EEC6 mov esi, [0x00921F04]
    c.esi = c.esi + 0x8A4u;  // 0064EECC add esi, 0x8A4
    c.edi = c.eax;  // 0064EED2 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 0064EED4 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 0064EED7 add esp, 0x14
    if (c.eax <= c.ebx) {  // 0064EEDC jnbe 0x0064EEE9
        Push(c, 0x7u);  // 0064EEDE push 0x07
        Push(c, 0x4u);  // 0064EEE0 push 0x04
        c.ecx = c.esi;  // 0064EEE2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0064EEE9);  // 0064EEE4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0064EEE9 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 0064EEEB add eax, 0x0C
    c.ecx = c.esp + 0x10u;  // 0064EEEE lea ecx, [esp+0x10]
    W32(c.eax, c.edi);  // 0064EEF2 mov [eax], edi
    W32(c.esp + 0x1Cu, c.ebp);  // 0064EEF4 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x0064EEFD);  // 0064EEF8 call 0x0011D640
    Push(c, 0x80F5E8u);  // 0064EEFD push 0x80F5E8
    c.ecx = c.esp + 0x14u;  // 0064EF02 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064EF0B);  // 0064EF06 call 0x0011EB50
    Push(c, 0x0u);  // 0064EF0B push 0x00
    Push(c, 0x0u);  // 0064EF0D push 0x00
    Push(c, 0x0u);  // 0064EF0F push 0x00
    c.edx = c.esp + 0x1Cu;  // 0064EF11 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064EF15 push 0xD786B4C
    c.ebx = 0x4u;  // 0064EF1A mov ebx, 0x04
    Push(c, c.edx);  // 0064EF1F push edx
    W32(c.esp + 0x30u, c.ebx);  // 0064EF20 mov [esp+0x30], ebx
    CallAt(c, R32(0x9221C4u), 0x0064EF2A);  // 0064EF24 call [0x009221C4]
    c.esi = R32(0x921F04u);  // 0064EF2A mov esi, [0x00921F04]
    c.esi = c.esi + 0x8A4u;  // 0064EF30 add esi, 0x8A4
    c.edi = c.eax;  // 0064EF36 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 0064EF38 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 0064EF3B add esp, 0x14
    if (c.eax <= c.ebx) {  // 0064EF40 jnbe 0x0064EF4D
        Push(c, 0x8u);  // 0064EF42 push 0x08
        Push(c, 0x5u);  // 0064EF44 push 0x05
        c.ecx = c.esi;  // 0064EF46 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0064EF4D);  // 0064EF48 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0064EF4D mov esi, [esi]
    c.esi = c.esi + 0x10u;  // 0064EF4F add esi, 0x10
    c.ecx = c.esp + 0x10u;  // 0064EF52 lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 0064EF56 mov [esi], edi
    W32(c.esp + 0x1Cu, c.ebp);  // 0064EF58 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x0064EF61);  // 0064EF5C call 0x0011D640
    Push(c, 0xCu);  // 0064EF61 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064EF69);  // 0064EF63 call [0x00922928]
    c.ecx = R32(c.esp + 0x28u);  // 0064EF69 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0064EF6D add esp, 0x04
    if (c.eax != 0) {  // 0064EF72 jz 0x0064EF86
        W32(c.eax, 0x7F5BA0u);  // 0064EF74 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x64B4D0u);  // 0064EF7A mov dword ptr [eax+0x04], 0x64B4D0
        W32(c.eax + 0x8u, c.ecx);  // 0064EF81 mov [eax+0x08], ecx
        goto loc_0064EF88;  // 0064EF84 jmp 0x0064EF88
    }
    c.eax = 0u;  // 0064EF86 xor eax, eax
loc_0064EF88:
    Push(c, 0x0u);  // 0064EF88 push 0x00
    Push(c, c.eax);  // 0064EF8A push eax
    Push(c, c.ecx);  // 0064EF8B push ecx
    Push(c, 0x0u);  // 0064EF8C push 0x00
    Push(c, 0x0u);  // 0064EF8E push 0x00
    Push(c, 0x0u);  // 0064EF90 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064EF98);  // 0064EF92 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0064EF98 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064EF9D add esp, 0x18
    if (c.eax != 0) {  // 0064EFA2 jz 0x0064EFA9
        c.eax = c.eax + 0x4u;  // 0064EFA4 add eax, 0x04
        goto loc_0064EFAB;  // 0064EFA7 jmp 0x0064EFAB
    }
    c.eax = 0u;  // 0064EFA9 xor eax, eax
loc_0064EFAB:
    c.esi = R32(c.eax);  // 0064EFAB mov esi, [eax]
    Push(c, 0xCu);  // 0064EFAD push 0x0C
    CallAt(c, R32(0x922928u), 0x0064EFB5);  // 0064EFAF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064EFB5 add esp, 0x04
    if (c.eax != 0) {  // 0064EFBA jz 0x0064EFCE
        W32(c.eax, 0x7F5BA0u);  // 0064EFBC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6058D0u);  // 0064EFC2 mov dword ptr [eax+0x04], 0x6058D0
        W32(c.eax + 0x8u, c.esi);  // 0064EFC9 mov [eax+0x08], esi
        goto loc_0064EFD0;  // 0064EFCC jmp 0x0064EFD0
    }
    c.eax = 0u;  // 0064EFCE xor eax, eax
loc_0064EFD0:
    Push(c, 0x0u);  // 0064EFD0 push 0x00
    Push(c, c.eax);  // 0064EFD2 push eax
    Push(c, c.esi);  // 0064EFD3 push esi
    Push(c, 0x0u);  // 0064EFD4 push 0x00
    Push(c, 0x0u);  // 0064EFD6 push 0x00
    Push(c, 0x0u);  // 0064EFD8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064EFE0);  // 0064EFDA call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 0064EFE0 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 0064EFE4 add esp, 0x18
    c.edi = Pop(c);  // 0064EFE7 pop edi
    c.esi = Pop(c);  // 0064EFE8 pop esi
    c.ebp = Pop(c);  // 0064EFE9 pop ebp
    c.ebx = Pop(c);  // 0064EFEA pop ebx
    W32(c.fs_base, c.ecx);  // 0064EFEB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0064EFF2 add esp, 0x10
    return Ret(c);  // 0064EFF5 ret
}

// BroLvl_pianlupo_RegisterAnimSetA (006515A0): calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_pianlupo_RegisterAnimSetA(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 006515A0 sub esp, 0x10
    c.ecx = R32(0x921F04u);  // 006515A3 mov ecx, [0x00921F04]
    Push(c, c.ebx);  // 006515A9 push ebx
    Push(c, c.ebp);  // 006515AA push ebp
    Push(c, c.esi);  // 006515AB push esi
    Push(c, c.edi);  // 006515AC push edi
    c.eax = c.esp + 0x10u;  // 006515AD lea eax, [esp+0x10]
    c.edi = 0x2F3544BFu;  // 006515B1 mov edi, 0x2F3544BF
    c.ebx = 0xF15368Du;  // 006515B6 mov ebx, 0xF15368D
    Push(c, c.eax);  // 006515BB push eax
    c.ecx = c.ecx + 0x19Cu;  // 006515BC add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.edi);  // 006515C2 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, c.ebx);  // 006515C6 mov [esp+0x14], ebx
    CallAt(c, 0x004641E0, 0x006515CF);  // 006515CA call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 006515CF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006515D3 push ecx
    c.esi = c.eax;  // 006515D4 mov esi, eax
    c.edx = c.esp + 0x14u;  // 006515D6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006515DA push edx
    c.ecx = c.esi;  // 006515DB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006515E2);  // 006515DD call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 006515E2 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 006515E6 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 006515E9 xor ebp, ebp
    if (c.eax == c.ecx) {  // 006515ED jnz 0x0065160A
        c.eax = c.esp + 0x18u;  // 006515EF lea eax, [esp+0x18]
        Push(c, c.eax);  // 006515F3 push eax
        c.ecx = c.esp + 0x14u;  // 006515F4 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006515F8 push ecx
        c.ecx = c.esi;  // 006515F9 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006515FB mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 006515FF mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00651608);  // 00651603 call 0x004608A0
        c.eax = R32(c.eax);  // 00651608 mov eax, [eax]
    }
    c.edx = R32(0x8C9E90u);  // 0065160A mov edx, [0x008C9E90]
    W32(c.eax + 0xCu, c.edx);  // 00651610 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00651613 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00651619 lea eax, [esp+0x18]
    c.edi = 0x671D0A9Bu;  // 0065161D mov edi, 0x671D0A9B
    Push(c, c.eax);  // 00651622 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00651623 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00651629 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 0065162D mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x00651636);  // 00651631 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00651636 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0065163A push ecx
    c.esi = c.eax;  // 0065163B mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0065163D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00651641 push edx
    c.ecx = c.esi;  // 00651642 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00651649);  // 00651644 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00651649 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00651650 jnz 0x0065166D
        c.eax = c.esp + 0x18u;  // 00651652 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00651656 push eax
        c.ecx = c.esp + 0x14u;  // 00651657 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0065165B push ecx
        c.ecx = c.esi;  // 0065165C mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0065165E mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00651662 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0065166B);  // 00651666 call 0x004608A0
        c.eax = R32(c.eax);  // 0065166B mov eax, [eax]
    }
    c.edx = R32(0x8C9E9Cu);  // 0065166D mov edx, [0x008C9E9C]
    W32(c.eax + 0xCu, c.edx);  // 00651673 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00651676 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 0065167C lea eax, [esp+0x18]
    c.edi = 0x5D7BF155u;  // 00651680 mov edi, 0x5D7BF155
    Push(c, c.eax);  // 00651685 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00651686 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 0065168C mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00651690 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x00651699);  // 00651694 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00651699 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0065169D push ecx
    c.esi = c.eax;  // 0065169E mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 006516A0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006516A4 push edx
    c.ecx = c.esi;  // 006516A5 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006516AC);  // 006516A7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 006516AC mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006516B3 jnz 0x006516D0
        c.eax = c.esp + 0x18u;  // 006516B5 lea eax, [esp+0x18]
        Push(c, c.eax);  // 006516B9 push eax
        c.ecx = c.esp + 0x14u;  // 006516BA lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006516BE push ecx
        c.ecx = c.esi;  // 006516BF mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006516C1 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 006516C5 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x006516CE);  // 006516C9 call 0x004608A0
        c.eax = R32(c.eax);  // 006516CE mov eax, [eax]
    }
    c.edx = R32(0x8C9EA8u);  // 006516D0 mov edx, [0x008C9EA8]
    W32(c.eax + 0xCu, c.edx);  // 006516D6 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 006516D9 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 006516DF lea eax, [esp+0x18]
    c.edi = 0x7D47EEA4u;  // 006516E3 mov edi, 0x7D47EEA4
    Push(c, c.eax);  // 006516E8 push eax
    c.ecx = c.ecx + 0x19Cu;  // 006516E9 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 006516EF mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 006516F3 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x006516FC);  // 006516F7 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 006516FC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00651700 push ecx
    c.esi = c.eax;  // 00651701 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00651703 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00651707 push edx
    c.ecx = c.esi;  // 00651708 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0065170F);  // 0065170A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0065170F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00651716 jnz 0x00651733
        c.eax = c.esp + 0x18u;  // 00651718 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0065171C push eax
        c.ecx = c.esp + 0x14u;  // 0065171D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00651721 push ecx
        c.ecx = c.esi;  // 00651722 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00651724 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00651728 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00651731);  // 0065172C call 0x004608A0
        c.eax = R32(c.eax);  // 00651731 mov eax, [eax]
    }
    c.edx = R32(0x8C9EB4u);  // 00651733 mov edx, [0x008C9EB4]
    W32(c.eax + 0xCu, c.edx);  // 00651739 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 0065173C mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00651742 lea eax, [esp+0x18]
    c.edi = 0x83EA3EB4u;  // 00651746 mov edi, 0x83EA3EB4
    Push(c, c.eax);  // 0065174B push eax
    c.ecx = c.ecx + 0x19Cu;  // 0065174C add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00651752 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00651756 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x0065175F);  // 0065175A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0065175F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00651763 push ecx
    c.esi = c.eax;  // 00651764 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00651766 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065176A push edx
    c.ecx = c.esi;  // 0065176B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00651772);  // 0065176D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00651772 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00651779 jnz 0x006517A7
        c.eax = c.esp + 0x18u;  // 0065177B lea eax, [esp+0x18]
        Push(c, c.eax);  // 0065177F push eax
        c.ecx = c.esp + 0x14u;  // 00651780 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00651784 push ecx
        c.ecx = c.esi;  // 00651785 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00651787 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 0065178B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00651794);  // 0065178F call 0x004608A0
        c.eax = R32(c.eax);  // 00651794 mov eax, [eax]
        c.edx = R32(0x8C9EC0u);  // 00651796 mov edx, [0x008C9EC0]
        c.edi = Pop(c);  // 0065179C pop edi
        c.esi = Pop(c);  // 0065179D pop esi
        c.ebp = Pop(c);  // 0065179E pop ebp
        W32(c.eax + 0xCu, c.edx);  // 0065179F mov [eax+0x0C], edx
        c.ebx = Pop(c);  // 006517A2 pop ebx
        c.esp = c.esp + 0x10u;  // 006517A3 add esp, 0x10
        return Ret(c);  // 006517A6 ret
    }
    c.ecx = R32(0x8C9EC0u);  // 006517A7 mov ecx, [0x008C9EC0]
    c.edi = Pop(c);  // 006517AD pop edi
    c.esi = Pop(c);  // 006517AE pop esi
    c.ebp = Pop(c);  // 006517AF pop ebp
    W32(c.eax + 0xCu, c.ecx);  // 006517B0 mov [eax+0x0C], ecx
    c.ebx = Pop(c);  // 006517B3 pop ebx
    c.esp = c.esp + 0x10u;  // 006517B4 add esp, 0x10
    return Ret(c);  // 006517B7 ret
}

// BroLvl_pianlupo_RegisterAnimSetB (00651F00): calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_pianlupo_RegisterAnimSetB(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00651F00 sub esp, 0x10
    c.ecx = R32(0x921F04u);  // 00651F03 mov ecx, [0x00921F04]
    Push(c, c.ebx);  // 00651F09 push ebx
    Push(c, c.ebp);  // 00651F0A push ebp
    Push(c, c.esi);  // 00651F0B push esi
    Push(c, c.edi);  // 00651F0C push edi
    c.eax = c.esp + 0x10u;  // 00651F0D lea eax, [esp+0x10]
    c.edi = 0x9D3617BCu;  // 00651F11 mov edi, 0x9D3617BC
    c.ebx = 0x6D10310u;  // 00651F16 mov ebx, 0x6D10310
    Push(c, c.eax);  // 00651F1B push eax
    c.ecx = c.ecx + 0x19Cu;  // 00651F1C add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.edi);  // 00651F22 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, c.ebx);  // 00651F26 mov [esp+0x14], ebx
    CallAt(c, 0x004641E0, 0x00651F2F);  // 00651F2A call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 00651F2F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00651F33 push ecx
    c.esi = c.eax;  // 00651F34 mov esi, eax
    c.edx = c.esp + 0x14u;  // 00651F36 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00651F3A push edx
    c.ecx = c.esi;  // 00651F3B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00651F42);  // 00651F3D call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00651F42 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 00651F46 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 00651F49 xor ebp, ebp
    if (c.eax == c.ecx) {  // 00651F4D jnz 0x00651F6A
        c.eax = c.esp + 0x18u;  // 00651F4F lea eax, [esp+0x18]
        Push(c, c.eax);  // 00651F53 push eax
        c.ecx = c.esp + 0x14u;  // 00651F54 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00651F58 push ecx
        c.ecx = c.esi;  // 00651F59 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00651F5B mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00651F5F mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00651F68);  // 00651F63 call 0x004608A0
        c.eax = R32(c.eax);  // 00651F68 mov eax, [eax]
    }
    c.edx = R32(0x8C9E48u);  // 00651F6A mov edx, [0x008C9E48]
    W32(c.eax + 0xCu, c.edx);  // 00651F70 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00651F73 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00651F79 lea eax, [esp+0x18]
    c.edi = 0x9D3617BFu;  // 00651F7D mov edi, 0x9D3617BF
    Push(c, c.eax);  // 00651F82 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00651F83 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00651F89 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00651F8D mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x00651F96);  // 00651F91 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00651F96 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00651F9A push ecx
    c.esi = c.eax;  // 00651F9B mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00651F9D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00651FA1 push edx
    c.ecx = c.esi;  // 00651FA2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00651FA9);  // 00651FA4 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00651FA9 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00651FB0 jnz 0x00651FCD
        c.eax = c.esp + 0x18u;  // 00651FB2 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00651FB6 push eax
        c.ecx = c.esp + 0x14u;  // 00651FB7 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00651FBB push ecx
        c.ecx = c.esi;  // 00651FBC mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00651FBE mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00651FC2 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00651FCB);  // 00651FC6 call 0x004608A0
        c.eax = R32(c.eax);  // 00651FCB mov eax, [eax]
    }
    c.edx = R32(0x8C9E54u);  // 00651FCD mov edx, [0x008C9E54]
    W32(c.eax + 0xCu, c.edx);  // 00651FD3 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00651FD6 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00651FDC lea eax, [esp+0x18]
    c.edi = 0x9D3617BEu;  // 00651FE0 mov edi, 0x9D3617BE
    Push(c, c.eax);  // 00651FE5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00651FE6 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00651FEC mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00651FF0 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x00651FF9);  // 00651FF4 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00651FF9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00651FFD push ecx
    c.esi = c.eax;  // 00651FFE mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00652000 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00652004 push edx
    c.ecx = c.esi;  // 00652005 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0065200C);  // 00652007 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0065200C mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00652013 jnz 0x00652030
        c.eax = c.esp + 0x18u;  // 00652015 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00652019 push eax
        c.ecx = c.esp + 0x14u;  // 0065201A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0065201E push ecx
        c.ecx = c.esi;  // 0065201F mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00652021 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00652025 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0065202E);  // 00652029 call 0x004608A0
        c.eax = R32(c.eax);  // 0065202E mov eax, [eax]
    }
    c.edx = R32(0x8C9E60u);  // 00652030 mov edx, [0x008C9E60]
    W32(c.eax + 0xCu, c.edx);  // 00652036 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00652039 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 0065203F lea eax, [esp+0x18]
    c.edi = 0x9D3617B9u;  // 00652043 mov edi, 0x9D3617B9
    Push(c, c.eax);  // 00652048 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00652049 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 0065204F mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00652053 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x0065205C);  // 00652057 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0065205C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00652060 push ecx
    c.esi = c.eax;  // 00652061 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00652063 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00652067 push edx
    c.ecx = c.esi;  // 00652068 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0065206F);  // 0065206A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0065206F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00652076 jnz 0x00652093
        c.eax = c.esp + 0x18u;  // 00652078 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0065207C push eax
        c.ecx = c.esp + 0x14u;  // 0065207D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00652081 push ecx
        c.ecx = c.esi;  // 00652082 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00652084 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00652088 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00652091);  // 0065208C call 0x004608A0
        c.eax = R32(c.eax);  // 00652091 mov eax, [eax]
    }
    c.edx = R32(0x8C9E6Cu);  // 00652093 mov edx, [0x008C9E6C]
    W32(c.eax + 0xCu, c.edx);  // 00652099 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 0065209C mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 006520A2 lea eax, [esp+0x18]
    c.edi = 0x9D3617B8u;  // 006520A6 mov edi, 0x9D3617B8
    Push(c, c.eax);  // 006520AB push eax
    c.ecx = c.ecx + 0x19Cu;  // 006520AC add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 006520B2 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 006520B6 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x006520BF);  // 006520BA call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 006520BF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006520C3 push ecx
    c.esi = c.eax;  // 006520C4 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 006520C6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006520CA push edx
    c.ecx = c.esi;  // 006520CB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006520D2);  // 006520CD call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 006520D2 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006520D9 jnz 0x006520F6
        c.eax = c.esp + 0x18u;  // 006520DB lea eax, [esp+0x18]
        Push(c, c.eax);  // 006520DF push eax
        c.ecx = c.esp + 0x14u;  // 006520E0 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006520E4 push ecx
        c.ecx = c.esi;  // 006520E5 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006520E7 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 006520EB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x006520F4);  // 006520EF call 0x004608A0
        c.eax = R32(c.eax);  // 006520F4 mov eax, [eax]
    }
    c.edx = R32(0x8C9E78u);  // 006520F6 mov edx, [0x008C9E78]
    W32(c.eax + 0xCu, c.edx);  // 006520FC mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 006520FF mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00652105 lea eax, [esp+0x18]
    c.edi = 0x9D3617BBu;  // 00652109 mov edi, 0x9D3617BB
    Push(c, c.eax);  // 0065210E push eax
    c.ecx = c.ecx + 0x19Cu;  // 0065210F add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00652115 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00652119 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x00652122);  // 0065211D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00652122 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00652126 push ecx
    c.esi = c.eax;  // 00652127 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00652129 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065212D push edx
    c.ecx = c.esi;  // 0065212E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00652135);  // 00652130 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00652135 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0065213C jnz 0x0065216A
        c.eax = c.esp + 0x18u;  // 0065213E lea eax, [esp+0x18]
        Push(c, c.eax);  // 00652142 push eax
        c.ecx = c.esp + 0x14u;  // 00652143 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00652147 push ecx
        c.ecx = c.esi;  // 00652148 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0065214A mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 0065214E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00652157);  // 00652152 call 0x004608A0
        c.eax = R32(c.eax);  // 00652157 mov eax, [eax]
        c.edx = R32(0x8C9E84u);  // 00652159 mov edx, [0x008C9E84]
        c.edi = Pop(c);  // 0065215F pop edi
        c.esi = Pop(c);  // 00652160 pop esi
        c.ebp = Pop(c);  // 00652161 pop ebp
        W32(c.eax + 0xCu, c.edx);  // 00652162 mov [eax+0x0C], edx
        c.ebx = Pop(c);  // 00652165 pop ebx
        c.esp = c.esp + 0x10u;  // 00652166 add esp, 0x10
        return Ret(c);  // 00652169 ret
    }
    c.ecx = R32(0x8C9E84u);  // 0065216A mov ecx, [0x008C9E84]
    c.edi = Pop(c);  // 00652170 pop edi
    c.esi = Pop(c);  // 00652171 pop esi
    c.ebp = Pop(c);  // 00652172 pop ebp
    W32(c.eax + 0xCu, c.ecx);  // 00652173 mov [eax+0x0C], ecx
    c.ebx = Pop(c);  // 00652176 pop ebx
    c.esp = c.esp + 0x10u;  // 00652177 add esp, 0x10
    return Ret(c);  // 0065217A ret
}

// BroLvl_pianlupo_RegisterWillyjeepAnims (00652180): calls StringMap_Index_PROLOGUE_461120 ("piano_lupo_willyjeep"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_pianlupo_RegisterWillyjeepAnims(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00652180 sub esp, 0x10
    c.ecx = R32(0x921F04u);  // 00652183 mov ecx, [0x00921F04]
    Push(c, c.ebx);  // 00652189 push ebx
    Push(c, c.ebp);  // 0065218A push ebp
    Push(c, c.esi);  // 0065218B push esi
    Push(c, c.edi);  // 0065218C push edi
    Push(c, 0x80E424u);  // 0065218D push 0x80E424
    c.eax = c.esp + 0x14u;  // 00652192 lea eax, [esp+0x14]
    c.edi = 0x3498D0u;  // 00652196 mov edi, 0x3498D0
    Push(c, c.eax);  // 0065219B push eax
    c.ecx = c.ecx + 0x238u;  // 0065219C add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 006521A2 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x006521AB);  // 006521A6 call 0x00461120
    c.ecx = c.eax;  // 006521AB mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006521B2);  // 006521AD call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 006521B2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006521B6 push ecx
    c.ecx = R32(0x921F04u);  // 006521B7 mov ecx, [0x00921F04]
    c.ebx = 0x555537BDu;  // 006521BD mov ebx, 0x555537BD
    c.ecx = c.ecx + 0x19Cu;  // 006521C2 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 006521C8 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 006521CC mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x006521D5);  // 006521D0 call 0x004641E0
    c.esi = c.eax;  // 006521D5 mov esi, eax
    c.edx = c.esp + 0x18u;  // 006521D7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006521DB push edx
    c.eax = c.esp + 0x14u;  // 006521DC lea eax, [esp+0x14]
    Push(c, c.eax);  // 006521E0 push eax
    c.ecx = c.esi;  // 006521E1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006521E8);  // 006521E3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 006521E8 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 006521EC mov ecx, [esi+0x08]
    c.ebp = 0u;  // 006521EF xor ebp, ebp
    if (c.eax == c.ecx) {  // 006521F3 jnz 0x00652210
        c.ecx = c.esp + 0x18u;  // 006521F5 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 006521F9 push ecx
        c.edx = c.esp + 0x14u;  // 006521FA lea edx, [esp+0x14]
        Push(c, c.edx);  // 006521FE push edx
        c.ecx = c.esi;  // 006521FF mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00652201 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00652205 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0065220E);  // 00652209 call 0x004608A0
        c.eax = R32(c.eax);  // 0065220E mov eax, [eax]
    }
    c.ecx = R32(0x8C9DB8u);  // 00652210 mov ecx, [0x008C9DB8]
    W32(c.eax + 0xCu, c.ecx);  // 00652216 mov [eax+0x0C], ecx
    c.ecx = R32(0x921F04u);  // 00652219 mov ecx, [0x00921F04]
    c.edx = c.esp + 0x18u;  // 0065221F lea edx, [esp+0x18]
    c.ebx = 0x70B8A34u;  // 00652223 mov ebx, 0x70B8A34
    Push(c, c.edx);  // 00652228 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00652229 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0065222F mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00652233 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0065223C);  // 00652237 call 0x004641E0
    c.esi = c.eax;  // 0065223C mov esi, eax
    c.eax = c.esp + 0x10u;  // 0065223E lea eax, [esp+0x10]
    Push(c, c.eax);  // 00652242 push eax
    c.ecx = c.esp + 0x1Cu;  // 00652243 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00652247 push ecx
    c.ecx = c.esi;  // 00652248 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0065224F);  // 0065224A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0065224F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00652256 jnz 0x00652273
        c.edx = c.esp + 0x18u;  // 00652258 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0065225C push edx
        c.eax = c.esp + 0x14u;  // 0065225D lea eax, [esp+0x14]
        Push(c, c.eax);  // 00652261 push eax
        c.ecx = c.esi;  // 00652262 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00652264 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00652268 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00652271);  // 0065226C call 0x004608A0
        c.eax = R32(c.eax);  // 00652271 mov eax, [eax]
    }
    c.ecx = R32(0x8C9DD0u);  // 00652273 mov ecx, [0x008C9DD0]
    W32(c.eax + 0xCu, c.ecx);  // 00652279 mov [eax+0x0C], ecx
    c.ecx = R32(0x921F04u);  // 0065227C mov ecx, [0x00921F04]
    c.edx = c.esp + 0x18u;  // 00652282 lea edx, [esp+0x18]
    c.ebx = 0x385D90u;  // 00652286 mov ebx, 0x385D90
    Push(c, c.edx);  // 0065228B push edx
    c.ecx = c.ecx + 0x19Cu;  // 0065228C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00652292 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00652296 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0065229F);  // 0065229A call 0x004641E0
    c.esi = c.eax;  // 0065229F mov esi, eax
    c.eax = c.esp + 0x10u;  // 006522A1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006522A5 push eax
    c.ecx = c.esp + 0x1Cu;  // 006522A6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006522AA push ecx
    c.ecx = c.esi;  // 006522AB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006522B2);  // 006522AD call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 006522B2 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006522B9 jnz 0x006522D6
        c.edx = c.esp + 0x18u;  // 006522BB lea edx, [esp+0x18]
        Push(c, c.edx);  // 006522BF push edx
        c.eax = c.esp + 0x14u;  // 006522C0 lea eax, [esp+0x14]
        Push(c, c.eax);  // 006522C4 push eax
        c.ecx = c.esi;  // 006522C5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 006522C7 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 006522CB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x006522D4);  // 006522CF call 0x004608A0
        c.eax = R32(c.eax);  // 006522D4 mov eax, [eax]
    }
    c.ecx = R32(0x8C9DDCu);  // 006522D6 mov ecx, [0x008C9DDC]
    W32(c.eax + 0xCu, c.ecx);  // 006522DC mov [eax+0x0C], ecx
    c.ecx = R32(0x921F04u);  // 006522DF mov ecx, [0x00921F04]
    c.edx = c.esp + 0x18u;  // 006522E5 lea edx, [esp+0x18]
    c.ebx = 0x6E548578u;  // 006522E9 mov ebx, 0x6E548578
    Push(c, c.edx);  // 006522EE push edx
    c.ecx = c.ecx + 0x19Cu;  // 006522EF add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 006522F5 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 006522F9 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00652302);  // 006522FD call 0x004641E0
    c.esi = c.eax;  // 00652302 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00652304 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00652308 push eax
    c.ecx = c.esp + 0x1Cu;  // 00652309 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065230D push ecx
    c.ecx = c.esi;  // 0065230E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00652315);  // 00652310 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00652315 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0065231C jnz 0x0065234A
        c.edx = c.esp + 0x18u;  // 0065231E lea edx, [esp+0x18]
        Push(c, c.edx);  // 00652322 push edx
        c.eax = c.esp + 0x14u;  // 00652323 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00652327 push eax
        c.ecx = c.esi;  // 00652328 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0065232A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0065232E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00652337);  // 00652332 call 0x004608A0
        c.eax = R32(c.eax);  // 00652337 mov eax, [eax]
        c.ecx = R32(0x8C9DC4u);  // 00652339 mov ecx, [0x008C9DC4]
        c.edi = Pop(c);  // 0065233F pop edi
        c.esi = Pop(c);  // 00652340 pop esi
        c.ebp = Pop(c);  // 00652341 pop ebp
        W32(c.eax + 0xCu, c.ecx);  // 00652342 mov [eax+0x0C], ecx
        c.ebx = Pop(c);  // 00652345 pop ebx
        c.esp = c.esp + 0x10u;  // 00652346 add esp, 0x10
        return Ret(c);  // 00652349 ret
    }
    c.edx = R32(0x8C9DC4u);  // 0065234A mov edx, [0x008C9DC4]
    c.edi = Pop(c);  // 00652350 pop edi
    c.esi = Pop(c);  // 00652351 pop esi
    c.ebp = Pop(c);  // 00652352 pop ebp
    W32(c.eax + 0xCu, c.edx);  // 00652353 mov [eax+0x0C], edx
    c.ebx = Pop(c);  // 00652356 pop ebx
    c.esp = c.esp + 0x10u;  // 00652357 add esp, 0x10
    return Ret(c);  // 0065235A ret
}

// BroLvl_pianlupo_RegisterSbmsAnims (00652AE0): calls StringMap_Index_PROLOGUE_461120 ("piano_lupo_sbms"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_pianlupo_RegisterSbmsAnims(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00652AE0 sub esp, 0x10
    c.ecx = R32(0x921F04u);  // 00652AE3 mov ecx, [0x00921F04]
    Push(c, c.esi);  // 00652AE9 push esi
    Push(c, 0x80E470u);  // 00652AEA push 0x80E470
    c.eax = c.esp + 0x8u;  // 00652AEF lea eax, [esp+0x08]
    Push(c, c.eax);  // 00652AF3 push eax
    c.ecx = c.ecx + 0x238u;  // 00652AF4 add ecx, 0x238
    W32(c.esp + 0xCu, 0x3805D3u);  // 00652AFA mov dword ptr [esp+0x0C], 0x3805D3
    CallAt(c, 0x00461120, 0x00652B07);  // 00652B02 call 0x00461120
    c.ecx = c.eax;  // 00652B07 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00652B0E);  // 00652B09 call 0x0011DD20
    c.ecx = c.esp + 0x4u;  // 00652B0E lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00652B12 push ecx
    c.ecx = R32(0x921F04u);  // 00652B13 mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x19Cu;  // 00652B19 add ecx, 0x19C
    W32(c.esp + 0x10u, 0x364CCEu);  // 00652B1F mov dword ptr [esp+0x10], 0x364CCE
    W32(c.esp + 0x8u, 0x320AE5u);  // 00652B27 mov dword ptr [esp+0x08], 0x320AE5
    CallAt(c, 0x004641E0, 0x00652B34);  // 00652B2F call 0x004641E0
    c.esi = c.eax;  // 00652B34 mov esi, eax
    c.edx = c.esp + 0xCu;  // 00652B36 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00652B3A push edx
    c.eax = c.esp + 0x8u;  // 00652B3B lea eax, [esp+0x08]
    Push(c, c.eax);  // 00652B3F push eax
    c.ecx = c.esi;  // 00652B40 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00652B47);  // 00652B42 call 0x0045E6D0
    c.eax = R32(c.esp + 0x4u);  // 00652B47 mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00652B4E jnz 0x00652B81
        c.ecx = c.esp + 0xCu;  // 00652B50 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00652B54 push ecx
        c.edx = c.esp + 0x8u;  // 00652B55 lea edx, [esp+0x08]
        Push(c, c.edx);  // 00652B59 push edx
        c.ecx = c.esi;  // 00652B5A mov ecx, esi
        W32(c.esp + 0x14u, 0x364CCEu);  // 00652B5C mov dword ptr [esp+0x14], 0x364CCE
        W32(c.esp + 0x18u, 0x0u);  // 00652B64 mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x00652B71);  // 00652B6C call 0x004608A0
        c.eax = R32(c.eax);  // 00652B71 mov eax, [eax]
        c.ecx = R32(0x8CA190u);  // 00652B73 mov ecx, [0x008CA190]
        W32(c.eax + 0xCu, c.ecx);  // 00652B79 mov [eax+0x0C], ecx
        c.esi = Pop(c);  // 00652B7C pop esi
        c.esp = c.esp + 0x10u;  // 00652B7D add esp, 0x10
        return Ret(c);  // 00652B80 ret
    }
    c.edx = R32(0x8CA190u);  // 00652B81 mov edx, [0x008CA190]
    W32(c.eax + 0xCu, c.edx);  // 00652B87 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 00652B8A pop esi
    c.esp = c.esp + 0x10u;  // 00652B8B add esp, 0x10
    return Ret(c);  // 00652B8E ret
}

// BroLvl_pianlupo_RegisterQuad50Anims (006530D0): calls StringMap_Index_PROLOGUE_461120 ("piano_lupo_quad50"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_pianlupo_RegisterQuad50Anims(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 006530D0 sub esp, 0x10
    c.ecx = R32(0x921F04u);  // 006530D3 mov ecx, [0x00921F04]
    Push(c, c.esi);  // 006530D9 push esi
    Push(c, 0x80E494u);  // 006530DA push 0x80E494
    c.eax = c.esp + 0x8u;  // 006530DF lea eax, [esp+0x08]
    c.esi = 0x391690u;  // 006530E3 mov esi, 0x391690
    Push(c, c.eax);  // 006530E8 push eax
    c.ecx = c.ecx + 0x238u;  // 006530E9 add ecx, 0x238
    W32(c.esp + 0xCu, c.esi);  // 006530EF mov [esp+0x0C], esi
    CallAt(c, 0x00461120, 0x006530F8);  // 006530F3 call 0x00461120
    c.ecx = c.eax;  // 006530F8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006530FF);  // 006530FA call 0x0011DD20
    c.ecx = c.esp + 0x4u;  // 006530FF lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00653103 push ecx
    c.ecx = R32(0x921F04u);  // 00653104 mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x19Cu;  // 0065310A add ecx, 0x19C
    W32(c.esp + 0x10u, 0x666DCD2u);  // 00653110 mov dword ptr [esp+0x10], 0x666DCD2
    W32(c.esp + 0x8u, c.esi);  // 00653118 mov [esp+0x08], esi
    CallAt(c, 0x004641E0, 0x00653121);  // 0065311C call 0x004641E0
    c.esi = c.eax;  // 00653121 mov esi, eax
    c.edx = c.esp + 0xCu;  // 00653123 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00653127 push edx
    c.eax = c.esp + 0x8u;  // 00653128 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0065312C push eax
    c.ecx = c.esi;  // 0065312D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00653134);  // 0065312F call 0x0045E6D0
    c.eax = R32(c.esp + 0x4u);  // 00653134 mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0065313B jnz 0x0065316E
        c.ecx = c.esp + 0xCu;  // 0065313D lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00653141 push ecx
        c.edx = c.esp + 0x8u;  // 00653142 lea edx, [esp+0x08]
        Push(c, c.edx);  // 00653146 push edx
        c.ecx = c.esi;  // 00653147 mov ecx, esi
        W32(c.esp + 0x14u, 0x666DCD2u);  // 00653149 mov dword ptr [esp+0x14], 0x666DCD2
        W32(c.esp + 0x18u, 0x0u);  // 00653151 mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x0065315E);  // 00653159 call 0x004608A0
        c.eax = R32(c.eax);  // 0065315E mov eax, [eax]
        c.ecx = R32(0x8CA1A8u);  // 00653160 mov ecx, [0x008CA1A8]
        W32(c.eax + 0xCu, c.ecx);  // 00653166 mov [eax+0x0C], ecx
        c.esi = Pop(c);  // 00653169 pop esi
        c.esp = c.esp + 0x10u;  // 0065316A add esp, 0x10
        return Ret(c);  // 0065316D ret
    }
    c.edx = R32(0x8CA1A8u);  // 0065316E mov edx, [0x008CA1A8]
    W32(c.eax + 0xCu, c.edx);  // 00653174 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 00653177 pop esi
    c.esp = c.esp + 0x10u;  // 00653178 add esp, 0x10
    return Ret(c);  // 0065317B ret
}

// BroLvl_pianlupo_RegisterEv6IdlerAnims (006532E0): calls StringMap_Index_PROLOGUE_461120 ("piano_lupo_ev6_idlers"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_pianlupo_RegisterEv6IdlerAnims(X86Context& c) {
    Push(c, c.ebp);  // 006532E0 push ebp
    c.ebp = c.esp;  // 006532E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 006532E3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 006532E6 sub esp, 0x10
    c.ecx = R32(0x921F04u);  // 006532E9 mov ecx, [0x00921F04]
    Push(c, c.ebx);  // 006532EF push ebx
    Push(c, c.ebp);  // 006532F0 push ebp
    Push(c, c.esi);  // 006532F1 push esi
    Push(c, c.edi);  // 006532F2 push edi
    Push(c, 0x80E4E8u);  // 006532F3 push 0x80E4E8
    c.eax = c.esp + 0x14u;  // 006532F8 lea eax, [esp+0x14]
    c.edi = 0x147B4D94u;  // 006532FC mov edi, 0x147B4D94
    Push(c, c.eax);  // 00653301 push eax
    c.ecx = c.ecx + 0x238u;  // 00653302 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 00653308 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x00653311);  // 0065330C call 0x00461120
    c.ecx = c.eax;  // 00653311 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00653318);  // 00653313 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 00653318 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0065331C push ecx
    c.ecx = R32(0x921F04u);  // 0065331D mov ecx, [0x00921F04]
    c.ebx = 0xD360D04u;  // 00653323 mov ebx, 0xD360D04
    c.ecx = c.ecx + 0x19Cu;  // 00653328 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 0065332E mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 00653332 mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x0065333B);  // 00653336 call 0x004641E0
    c.esi = c.eax;  // 0065333B mov esi, eax
    c.edx = c.esp + 0x18u;  // 0065333D lea edx, [esp+0x18]
    Push(c, c.edx);  // 00653341 push edx
    c.eax = c.esp + 0x14u;  // 00653342 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00653346 push eax
    c.ecx = c.esi;  // 00653347 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0065334E);  // 00653349 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0065334E mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 00653352 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 00653355 xor ebp, ebp
    if (c.eax == c.ecx) {  // 00653359 jnz 0x00653376
        c.ecx = c.esp + 0x18u;  // 0065335B lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0065335F push ecx
        c.edx = c.esp + 0x14u;  // 00653360 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00653364 push edx
        c.ecx = c.esi;  // 00653365 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00653367 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0065336B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00653374);  // 0065336F call 0x004608A0
        c.eax = R32(c.eax);  // 00653374 mov eax, [eax]
    }
    c.ecx = R32(0x8CA130u);  // 00653376 mov ecx, [0x008CA130]
    W32(c.eax + 0xCu, c.ecx);  // 0065337C mov [eax+0x0C], ecx
    c.ecx = R32(0x921F04u);  // 0065337F mov ecx, [0x00921F04]
    c.edx = c.esp + 0x18u;  // 00653385 lea edx, [esp+0x18]
    c.ebx = 0xA251A038u;  // 00653389 mov ebx, 0xA251A038
    Push(c, c.edx);  // 0065338E push edx
    c.ecx = c.ecx + 0x19Cu;  // 0065338F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00653395 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00653399 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x006533A2);  // 0065339D call 0x004641E0
    c.esi = c.eax;  // 006533A2 mov esi, eax
    c.eax = c.esp + 0x10u;  // 006533A4 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006533A8 push eax
    c.ecx = c.esp + 0x1Cu;  // 006533A9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006533AD push ecx
    c.ecx = c.esi;  // 006533AE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006533B5);  // 006533B0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 006533B5 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006533BC jnz 0x006533D9
        c.edx = c.esp + 0x18u;  // 006533BE lea edx, [esp+0x18]
        Push(c, c.edx);  // 006533C2 push edx
        c.eax = c.esp + 0x14u;  // 006533C3 lea eax, [esp+0x14]
        Push(c, c.eax);  // 006533C7 push eax
        c.ecx = c.esi;  // 006533C8 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 006533CA mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 006533CE mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x006533D7);  // 006533D2 call 0x004608A0
        c.eax = R32(c.eax);  // 006533D7 mov eax, [eax]
    }
    c.ecx = R32(0x8CA13Cu);  // 006533D9 mov ecx, [0x008CA13C]
    W32(c.eax + 0xCu, c.ecx);  // 006533DF mov [eax+0x0C], ecx
    c.ecx = R32(0x921F04u);  // 006533E2 mov ecx, [0x00921F04]
    c.edx = c.esp + 0x18u;  // 006533E8 lea edx, [esp+0x18]
    c.ebx = 0x3D4DB5C1u;  // 006533EC mov ebx, 0x3D4DB5C1
    Push(c, c.edx);  // 006533F1 push edx
    c.ecx = c.ecx + 0x19Cu;  // 006533F2 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 006533F8 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 006533FC mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00653405);  // 00653400 call 0x004641E0
    c.esi = c.eax;  // 00653405 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00653407 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0065340B push eax
    c.ecx = c.esp + 0x1Cu;  // 0065340C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00653410 push ecx
    c.ecx = c.esi;  // 00653411 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00653418);  // 00653413 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00653418 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0065341F jnz 0x0065343C
        c.edx = c.esp + 0x18u;  // 00653421 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00653425 push edx
        c.eax = c.esp + 0x14u;  // 00653426 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0065342A push eax
        c.ecx = c.esi;  // 0065342B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0065342D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00653431 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0065343A);  // 00653435 call 0x004608A0
        c.eax = R32(c.eax);  // 0065343A mov eax, [eax]
    }
    c.ecx = R32(0x8CA148u);  // 0065343C mov ecx, [0x008CA148]
    W32(c.eax + 0xCu, c.ecx);  // 00653442 mov [eax+0x0C], ecx
    c.ecx = R32(0x921F04u);  // 00653445 mov ecx, [0x00921F04]
    c.edx = c.esp + 0x18u;  // 0065344B lea edx, [esp+0x18]
    c.ebx = 0xA251A020u;  // 0065344F mov ebx, 0xA251A020
    Push(c, c.edx);  // 00653454 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00653455 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0065345B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0065345F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00653468);  // 00653463 call 0x004641E0
    c.esi = c.eax;  // 00653468 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0065346A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0065346E push eax
    c.ecx = c.esp + 0x1Cu;  // 0065346F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00653473 push ecx
    c.ecx = c.esi;  // 00653474 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0065347B);  // 00653476 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0065347B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00653482 jnz 0x0065349F
        c.edx = c.esp + 0x18u;  // 00653484 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00653488 push edx
        c.eax = c.esp + 0x14u;  // 00653489 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0065348D push eax
        c.ecx = c.esi;  // 0065348E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00653490 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00653494 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0065349D);  // 00653498 call 0x004608A0
        c.eax = R32(c.eax);  // 0065349D mov eax, [eax]
    }
    c.ecx = R32(0x8CA154u);  // 0065349F mov ecx, [0x008CA154]
    W32(c.eax + 0xCu, c.ecx);  // 006534A5 mov [eax+0x0C], ecx
    c.ecx = R32(0x921F04u);  // 006534A8 mov ecx, [0x00921F04]
    c.edx = c.esp + 0x18u;  // 006534AE lea edx, [esp+0x18]
    c.ebx = 0xBF3065C8u;  // 006534B2 mov ebx, 0xBF3065C8
    Push(c, c.edx);  // 006534B7 push edx
    c.ecx = c.ecx + 0x19Cu;  // 006534B8 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 006534BE mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 006534C2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x006534CB);  // 006534C6 call 0x004641E0
    c.esi = c.eax;  // 006534CB mov esi, eax
    c.eax = c.esp + 0x10u;  // 006534CD lea eax, [esp+0x10]
    Push(c, c.eax);  // 006534D1 push eax
    c.ecx = c.esp + 0x1Cu;  // 006534D2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006534D6 push ecx
    c.ecx = c.esi;  // 006534D7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006534DE);  // 006534D9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 006534DE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006534E5 jnz 0x00653502
        c.edx = c.esp + 0x18u;  // 006534E7 lea edx, [esp+0x18]
        Push(c, c.edx);  // 006534EB push edx
        c.eax = c.esp + 0x14u;  // 006534EC lea eax, [esp+0x14]
        Push(c, c.eax);  // 006534F0 push eax
        c.ecx = c.esi;  // 006534F1 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 006534F3 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 006534F7 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00653500);  // 006534FB call 0x004608A0
        c.eax = R32(c.eax);  // 00653500 mov eax, [eax]
    }
    c.ecx = R32(0x8CA178u);  // 00653502 mov ecx, [0x008CA178]
    W32(c.eax + 0xCu, c.ecx);  // 00653508 mov [eax+0x0C], ecx
    c.ecx = R32(0x921F04u);  // 0065350B mov ecx, [0x00921F04]
    c.edx = c.esp + 0x18u;  // 00653511 lea edx, [esp+0x18]
    c.ebx = 0x8897374Fu;  // 00653515 mov ebx, 0x8897374F
    Push(c, c.edx);  // 0065351A push edx
    c.ecx = c.ecx + 0x19Cu;  // 0065351B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00653521 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00653525 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0065352E);  // 00653529 call 0x004641E0
    c.esi = c.eax;  // 0065352E mov esi, eax
    c.eax = c.esp + 0x10u;  // 00653530 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00653534 push eax
    c.ecx = c.esp + 0x1Cu;  // 00653535 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00653539 push ecx
    c.ecx = c.esi;  // 0065353A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00653541);  // 0065353C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00653541 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00653548 jnz 0x00653565
        c.edx = c.esp + 0x18u;  // 0065354A lea edx, [esp+0x18]
        Push(c, c.edx);  // 0065354E push edx
        c.eax = c.esp + 0x14u;  // 0065354F lea eax, [esp+0x14]
        Push(c, c.eax);  // 00653553 push eax
        c.ecx = c.esi;  // 00653554 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00653556 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0065355A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00653563);  // 0065355E call 0x004608A0
        c.eax = R32(c.eax);  // 00653563 mov eax, [eax]
    }
    c.ecx = R32(0x8CA184u);  // 00653565 mov ecx, [0x008CA184]
    W32(c.eax + 0xCu, c.ecx);  // 0065356B mov [eax+0x0C], ecx
    c.ecx = R32(0x921F04u);  // 0065356E mov ecx, [0x00921F04]
    c.edx = c.esp + 0x18u;  // 00653574 lea edx, [esp+0x18]
    c.ebx = 0x314DB5C1u;  // 00653578 mov ebx, 0x314DB5C1
    Push(c, c.edx);  // 0065357D push edx
    c.ecx = c.ecx + 0x19Cu;  // 0065357E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00653584 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00653588 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00653591);  // 0065358C call 0x004641E0
    c.esi = c.eax;  // 00653591 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00653593 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00653597 push eax
    c.ecx = c.esp + 0x1Cu;  // 00653598 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065359C push ecx
    c.ecx = c.esi;  // 0065359D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006535A4);  // 0065359F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 006535A4 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006535AB jnz 0x006535C8
        c.edx = c.esp + 0x18u;  // 006535AD lea edx, [esp+0x18]
        Push(c, c.edx);  // 006535B1 push edx
        c.eax = c.esp + 0x14u;  // 006535B2 lea eax, [esp+0x14]
        Push(c, c.eax);  // 006535B6 push eax
        c.ecx = c.esi;  // 006535B7 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 006535B9 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 006535BD mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x006535C6);  // 006535C1 call 0x004608A0
        c.eax = R32(c.eax);  // 006535C6 mov eax, [eax]
    }
    c.ecx = R32(0x8CA160u);  // 006535C8 mov ecx, [0x008CA160]
    W32(c.eax + 0xCu, c.ecx);  // 006535CE mov [eax+0x0C], ecx
    c.ecx = R32(0x921F04u);  // 006535D1 mov ecx, [0x00921F04]
    c.edx = c.esp + 0x18u;  // 006535D7 lea edx, [esp+0x18]
    c.ebx = 0xA251A010u;  // 006535DB mov ebx, 0xA251A010
    Push(c, c.edx);  // 006535E0 push edx
    c.ecx = c.ecx + 0x19Cu;  // 006535E1 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 006535E7 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 006535EB mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x006535F4);  // 006535EF call 0x004641E0
    c.esi = c.eax;  // 006535F4 mov esi, eax
    c.eax = c.esp + 0x10u;  // 006535F6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006535FA push eax
    c.ecx = c.esp + 0x1Cu;  // 006535FB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006535FF push ecx
    c.ecx = c.esi;  // 00653600 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00653607);  // 00653602 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00653607 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0065360E jnz 0x0065362B
        c.edx = c.esp + 0x18u;  // 00653610 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00653614 push edx
        c.eax = c.esp + 0x14u;  // 00653615 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00653619 push eax
        c.ecx = c.esi;  // 0065361A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0065361C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00653620 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00653629);  // 00653624 call 0x004608A0
        c.eax = R32(c.eax);  // 00653629 mov eax, [eax]
    }
    c.ecx = R32(0x8CA16Cu);  // 0065362B mov ecx, [0x008CA16C]
    W32(c.eax + 0xCu, c.ecx);  // 00653631 mov [eax+0x0C], ecx
    c.ecx = R32(0x921F04u);  // 00653634 mov ecx, [0x00921F04]
    c.edx = c.esp + 0x18u;  // 0065363A lea edx, [esp+0x18]
    c.ebx = 0xDCAE40D6u;  // 0065363E mov ebx, 0xDCAE40D6
    Push(c, c.edx);  // 00653643 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00653644 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0065364A mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0065364E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00653657);  // 00653652 call 0x004641E0
    c.esi = c.eax;  // 00653657 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00653659 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0065365D push eax
    c.ecx = c.esp + 0x1Cu;  // 0065365E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00653662 push ecx
    c.ecx = c.esi;  // 00653663 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0065366A);  // 00653665 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0065366A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00653671 jnz 0x0065369F
        c.edx = c.esp + 0x18u;  // 00653673 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00653677 push edx
        c.eax = c.esp + 0x14u;  // 00653678 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0065367C push eax
        c.ecx = c.esi;  // 0065367D mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0065367F mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00653683 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0065368C);  // 00653687 call 0x004608A0
        c.eax = R32(c.eax);  // 0065368C mov eax, [eax]
        c.ecx = R32(0x8CA124u);  // 0065368E mov ecx, [0x008CA124]
        W32(c.eax + 0xCu, c.ecx);  // 00653694 mov [eax+0x0C], ecx
        c.edi = Pop(c);  // 00653697 pop edi
        c.esi = Pop(c);  // 00653698 pop esi
        c.ebp = Pop(c);  // 00653699 pop ebp
        c.ebx = Pop(c);  // 0065369A pop ebx
        c.esp = c.ebp;  // 0065369B mov esp, ebp
        c.ebp = Pop(c);  // 0065369D pop ebp
        return Ret(c);  // 0065369E ret
    }
    c.edx = R32(0x8CA124u);  // 0065369F mov edx, [0x008CA124]
    c.edi = Pop(c);  // 006536A5 pop edi
    W32(c.eax + 0xCu, c.edx);  // 006536A6 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 006536A9 pop esi
    c.ebp = Pop(c);  // 006536AA pop ebp
    c.ebx = Pop(c);  // 006536AB pop ebx
    c.esp = c.ebp;  // 006536AC mov esp, ebp
    c.ebp = Pop(c);  // 006536AE pop ebp
    return Ret(c);  // 006536AF ret
}

// BroLvl_pianlupo_RegisterAllAnims (0065A030): calls 0x6515A0, 0x6517C0, 0x6519E0, 0x652180, 0x651C00, BroLvl_piano_lupo_SetupDrones, 0x652AE0, 0x651F00, 0x652360, 0x652900, 0x652B90, 0x6530D0, 0x651E00, 0x651D00, 0x653180, 0x653230, a tail jump to 0x6532E0
void BroLvl_pianlupo_RegisterAllAnims(X86Context& c) {
    CallAt(c, 0x006515A0, 0x0065A035);  // 0065A030 call 0x006515A0
    CallAt(c, 0x006517C0, 0x0065A03A);  // 0065A035 call 0x006517C0
    CallAt(c, 0x006519E0, 0x0065A03F);  // 0065A03A call 0x006519E0
    CallAt(c, 0x00652180, 0x0065A044);  // 0065A03F call 0x00652180
    CallAt(c, 0x00651C00, 0x0065A049);  // 0065A044 call 0x00651C00
    CallAt(c, 0x006524E0, 0x0065A04E);  // 0065A049 call 0x006524E0
    CallAt(c, 0x00652AE0, 0x0065A053);  // 0065A04E call 0x00652AE0
    CallAt(c, 0x00651F00, 0x0065A058);  // 0065A053 call 0x00651F00
    CallAt(c, 0x00652360, 0x0065A05D);  // 0065A058 call 0x00652360
    CallAt(c, 0x00652900, 0x0065A062);  // 0065A05D call 0x00652900
    CallAt(c, 0x00652B90, 0x0065A067);  // 0065A062 call 0x00652B90
    CallAt(c, 0x006530D0, 0x0065A06C);  // 0065A067 call 0x006530D0
    CallAt(c, 0x00651E00, 0x0065A071);  // 0065A06C call 0x00651E00
    CallAt(c, 0x00651D00, 0x0065A076);  // 0065A071 call 0x00651D00
    CallAt(c, 0x00653180, 0x0065A07B);  // 0065A076 call 0x00653180
    CallAt(c, 0x00653230, 0x0065A080);  // 0065A07B call 0x00653230
    return Jump(c, 0x006532E0);  // 0065A080 jmp 0x006532E0
}

// BroLvl_pianlupo_StartFromCheckpointCvar (0065C520): calls ScrCall_GScr_GetCvar ("checkpoint"), Scr_HashScriptString, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThreadFunctor1, the script interface's GScr_RestorePlayerLoadout; in an SEH frame, its script strings released
void BroLvl_pianlupo_StartFromCheckpointCvar(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0065C520 push 0xFFFFFFFF
    Push(c, 0x35855Au);  // 0065C522 push 0x35855A
    c.eax = R32(c.fs_base);  // 0065C527 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065C52D push eax
    W32(c.fs_base, c.esp);  // 0065C52E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0065C535 sub esp, 0x0C
    c.eax = R32(0x921F04u);  // 0065C538 mov eax, [0x00921F04]
    Push(c, c.ebx);  // 0065C53D push ebx
    Push(c, c.esi);  // 0065C53E push esi
    c.ecx = c.esp + 0x8u;  // 0065C53F lea ecx, [esp+0x08]
    Push(c, 0x8353B8u);  // 0065C543 push 0x8353B8
    Push(c, c.ecx);  // 0065C548 push ecx
    W8(c.eax + 0x848u, uint8_t(0x0u));  // 0065C549 mov byte ptr [eax+0x848], 0x00
    CallAt(c, 0x0011A6B0, 0x0065C555);  // 0065C550 call 0x0011A6B0
    c.esp = c.esp + 0x8u;  // 0065C555 add esp, 0x08
    c.eax = R32(c.esp + 0x8u);  // 0065C558 mov eax, [esp+0x08]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0x0u);  // 0065C55E mov dword ptr [esp+0x1C], 0x00
    if (ua == 0) goto loc_0065C7D5;  // 0065C566 jz 0x0065C7D5
    c.edx = c.esp + 0x8u;  // 0065C56C lea edx, [esp+0x08]
    Push(c, c.edx);  // 0065C570 push edx
    c.eax = c.esp + 0x10u;  // 0065C571 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0065C575 push eax
    CallAt(c, 0x0011D8B0, 0x0065C57B);  // 0065C576 call 0x0011D8B0
    c.eax = R32(c.esp + 0x14u);  // 0065C57B mov eax, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 0065C57F add esp, 0x08
    ua = c.eax; ub = 0x302D50u;
    SetLow8(c.ebx, 0x1u);  // 0065C587 mov bl, 0x01
    if (ua != ub) goto loc_0065C5E3;  // 0065C589 jnz 0x0065C5E3
    c.ecx = R32(0x921F04u);  // 0065C58B mov ecx, [0x00921F04]
    W8(c.ecx + 0x848u, uint8_t((c.ebx & 0xFF)));  // 0065C591 mov byte ptr [ecx+0x848], bl
    c.eax = R32(0x921F04u);  // 0065C597 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0065C59E jz 0x0065C5A5
        c.eax = c.eax + 0x4u;  // 0065C5A0 add eax, 0x04
        goto loc_0065C5A7;  // 0065C5A3 jmp 0x0065C5A7
    }
    c.eax = 0u;  // 0065C5A5 xor eax, eax
loc_0065C5A7:
    c.esi = R32(c.eax);  // 0065C5A7 mov esi, [eax]
    Push(c, 0xCu);  // 0065C5A9 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065C5B1);  // 0065C5AB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065C5B1 add esp, 0x04
    if (c.eax != 0) {  // 0065C5B6 jz 0x0065C5CA
        W32(c.eax, 0x7F5BA0u);  // 0065C5B8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x65BBE0u);  // 0065C5BE mov dword ptr [eax+0x04], 0x65BBE0
        W32(c.eax + 0x8u, c.esi);  // 0065C5C5 mov [eax+0x08], esi
        goto loc_0065C5CC;  // 0065C5C8 jmp 0x0065C5CC
    }
    c.eax = 0u;  // 0065C5CA xor eax, eax
loc_0065C5CC:
    Push(c, 0x0u);  // 0065C5CC push 0x00
    Push(c, c.eax);  // 0065C5CE push eax
    Push(c, c.esi);  // 0065C5CF push esi
    Push(c, 0x0u);  // 0065C5D0 push 0x00
    Push(c, 0x0u);  // 0065C5D2 push 0x00
    Push(c, 0x0u);  // 0065C5D4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065C5DC);  // 0065C5D6 call [0x0092216C]
    c.eax = R32(c.esp + 0x24u);  // 0065C5DC mov eax, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 0065C5E0 add esp, 0x18
loc_0065C5E3:
    if (c.eax != 0x302D51u) goto loc_0065C640;  // 0065C5E8 jnz 0x0065C640
    c.edx = R32(0x921F04u);  // 0065C5EA mov edx, [0x00921F04]
    W8(c.edx + 0x848u, uint8_t((c.ebx & 0xFF)));  // 0065C5F0 mov byte ptr [edx+0x848], bl
    c.eax = R32(0x921F04u);  // 0065C5F6 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0065C5FD jz 0x0065C604
        c.eax = c.eax + 0x4u;  // 0065C5FF add eax, 0x04
        goto loc_0065C606;  // 0065C602 jmp 0x0065C606
    }
    c.eax = 0u;  // 0065C604 xor eax, eax
loc_0065C606:
    c.esi = R32(c.eax);  // 0065C606 mov esi, [eax]
    Push(c, 0xCu);  // 0065C608 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065C610);  // 0065C60A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065C610 add esp, 0x04
    if (c.eax != 0) {  // 0065C615 jz 0x0065C629
        W32(c.eax, 0x7F5BA0u);  // 0065C617 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x63F7D0u);  // 0065C61D mov dword ptr [eax+0x04], 0x63F7D0
        W32(c.eax + 0x8u, c.esi);  // 0065C624 mov [eax+0x08], esi
        goto loc_0065C62B;  // 0065C627 jmp 0x0065C62B
    }
    c.eax = 0u;  // 0065C629 xor eax, eax
loc_0065C62B:
    Push(c, 0x0u);  // 0065C62B push 0x00
    Push(c, c.eax);  // 0065C62D push eax
    Push(c, c.esi);  // 0065C62E push esi
    Push(c, 0x0u);  // 0065C62F push 0x00
    Push(c, 0x0u);  // 0065C631 push 0x00
    Push(c, 0x0u);  // 0065C633 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065C63B);  // 0065C635 call [0x0092216C]
    goto loc_0065C7BD;  // 0065C63B jmp 0x0065C7BD
loc_0065C640:
    if (c.eax == 0x302D53u) {  // 0065C645 jnz 0x0065C682
        c.eax = R32(0x921F04u);  // 0065C647 mov eax, [0x00921F04]
        W8(c.eax + 0x848u, uint8_t((c.ebx & 0xFF)));  // 0065C64C mov byte ptr [eax+0x848], bl
        c.eax = R32(0x921F04u);  // 0065C652 mov eax, [0x00921F04]
        if (c.eax != 0) {  // 0065C659 jz 0x0065C66F
            Push(c, c.ecx);  // 0065C65B push ecx
            W32(c.esp + 0x14u, c.esp);  // 0065C65C mov [esp+0x14], esp
            c.ecx = c.esp;  // 0065C660 mov ecx, esp
            c.eax = c.eax + 0x4u;  // 0065C662 add eax, 0x04
            Push(c, 0x646350u);  // 0065C665 push 0x646350
            goto loc_0065C7AC;  // 0065C66A jmp 0x0065C7AC
        }
        Push(c, c.ecx);  // 0065C66F push ecx
        W32(c.esp + 0x14u, c.esp);  // 0065C670 mov [esp+0x14], esp
        c.ecx = c.esp;  // 0065C674 mov ecx, esp
        c.eax = 0u;  // 0065C676 xor eax, eax
        Push(c, 0x646350u);  // 0065C678 push 0x646350
        goto loc_0065C7AC;  // 0065C67D jmp 0x0065C7AC
    }
    if (c.eax == 0x302D55u) {  // 0065C687 jnz 0x0065C6C4
        c.eax = R32(0x921F04u);  // 0065C689 mov eax, [0x00921F04]
        W8(c.eax + 0x848u, uint8_t((c.ebx & 0xFF)));  // 0065C68E mov byte ptr [eax+0x848], bl
        c.eax = R32(0x921F04u);  // 0065C694 mov eax, [0x00921F04]
        if (c.eax != 0) {  // 0065C69B jz 0x0065C6B1
            Push(c, c.ecx);  // 0065C69D push ecx
            W32(c.esp + 0x14u, c.esp);  // 0065C69E mov [esp+0x14], esp
            c.ecx = c.esp;  // 0065C6A2 mov ecx, esp
            c.eax = c.eax + 0x4u;  // 0065C6A4 add eax, 0x04
            Push(c, 0x612960u);  // 0065C6A7 push 0x612960
            goto loc_0065C7AC;  // 0065C6AC jmp 0x0065C7AC
        }
        Push(c, c.ecx);  // 0065C6B1 push ecx
        W32(c.esp + 0x14u, c.esp);  // 0065C6B2 mov [esp+0x14], esp
        c.ecx = c.esp;  // 0065C6B6 mov ecx, esp
        c.eax = 0u;  // 0065C6B8 xor eax, eax
        Push(c, 0x612960u);  // 0065C6BA push 0x612960
        goto loc_0065C7AC;  // 0065C6BF jmp 0x0065C7AC
    }
    if (c.eax == 0x302D57u) {  // 0065C6C9 jnz 0x0065C706
        c.eax = R32(0x921F04u);  // 0065C6CB mov eax, [0x00921F04]
        W8(c.eax + 0x848u, uint8_t((c.ebx & 0xFF)));  // 0065C6D0 mov byte ptr [eax+0x848], bl
        c.eax = R32(0x921F04u);  // 0065C6D6 mov eax, [0x00921F04]
        if (c.eax != 0) {  // 0065C6DD jz 0x0065C6F3
            Push(c, c.ecx);  // 0065C6DF push ecx
            W32(c.esp + 0x14u, c.esp);  // 0065C6E0 mov [esp+0x14], esp
            c.ecx = c.esp;  // 0065C6E4 mov ecx, esp
            c.eax = c.eax + 0x4u;  // 0065C6E6 add eax, 0x04
            Push(c, 0x6547C0u);  // 0065C6E9 push 0x6547C0
            goto loc_0065C7AC;  // 0065C6EE jmp 0x0065C7AC
        }
        Push(c, c.ecx);  // 0065C6F3 push ecx
        W32(c.esp + 0x14u, c.esp);  // 0065C6F4 mov [esp+0x14], esp
        c.ecx = c.esp;  // 0065C6F8 mov ecx, esp
        c.eax = 0u;  // 0065C6FA xor eax, eax
        Push(c, 0x6547C0u);  // 0065C6FC push 0x6547C0
        goto loc_0065C7AC;  // 0065C701 jmp 0x0065C7AC
    }
    if (c.eax == 0x605AA10u) {  // 0065C70B jnz 0x0065C742
        c.eax = R32(0x921F04u);  // 0065C70D mov eax, [0x00921F04]
        W8(c.eax + 0x848u, uint8_t((c.ebx & 0xFF)));  // 0065C712 mov byte ptr [eax+0x848], bl
        c.eax = R32(0x921F04u);  // 0065C718 mov eax, [0x00921F04]
        if (c.eax != 0) {  // 0065C71F jz 0x0065C732
            Push(c, c.ecx);  // 0065C721 push ecx
            W32(c.esp + 0x14u, c.esp);  // 0065C722 mov [esp+0x14], esp
            c.ecx = c.esp;  // 0065C726 mov ecx, esp
            c.eax = c.eax + 0x4u;  // 0065C728 add eax, 0x04
            Push(c, 0x63FCE0u);  // 0065C72B push 0x63FCE0
            goto loc_0065C7AC;  // 0065C730 jmp 0x0065C7AC
        }
        Push(c, c.ecx);  // 0065C732 push ecx
        W32(c.esp + 0x14u, c.esp);  // 0065C733 mov [esp+0x14], esp
        c.ecx = c.esp;  // 0065C737 mov ecx, esp
        c.eax = 0u;  // 0065C739 xor eax, eax
        Push(c, 0x63FCE0u);  // 0065C73B push 0x63FCE0
        goto loc_0065C7AC;  // 0065C740 jmp 0x0065C7AC
    }
    if (c.eax == 0x605AA11u) {  // 0065C747 jnz 0x0065C77E
        c.eax = R32(0x921F04u);  // 0065C749 mov eax, [0x00921F04]
        W8(c.eax + 0x848u, uint8_t((c.ebx & 0xFF)));  // 0065C74E mov byte ptr [eax+0x848], bl
        c.eax = R32(0x921F04u);  // 0065C754 mov eax, [0x00921F04]
        if (c.eax != 0) {  // 0065C75B jz 0x0065C76E
            Push(c, c.ecx);  // 0065C75D push ecx
            W32(c.esp + 0x14u, c.esp);  // 0065C75E mov [esp+0x14], esp
            c.ecx = c.esp;  // 0065C762 mov ecx, esp
            c.eax = c.eax + 0x4u;  // 0065C764 add eax, 0x04
            Push(c, 0x6553A0u);  // 0065C767 push 0x6553A0
            goto loc_0065C7AC;  // 0065C76C jmp 0x0065C7AC
        }
        Push(c, c.ecx);  // 0065C76E push ecx
        W32(c.esp + 0x14u, c.esp);  // 0065C76F mov [esp+0x14], esp
        c.ecx = c.esp;  // 0065C773 mov ecx, esp
        c.eax = 0u;  // 0065C775 xor eax, eax
        Push(c, 0x6553A0u);  // 0065C777 push 0x6553A0
        goto loc_0065C7AC;  // 0065C77C jmp 0x0065C7AC
    }
    if (c.eax != 0x605AA12u) goto loc_0065C7C0;  // 0065C783 jnz 0x0065C7C0
    c.eax = R32(0x921F04u);  // 0065C785 mov eax, [0x00921F04]
    W8(c.eax + 0x848u, uint8_t((c.ebx & 0xFF)));  // 0065C78A mov byte ptr [eax+0x848], bl
    c.eax = R32(0x921F04u);  // 0065C790 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0065C797 jz 0x0065C79E
        c.eax = c.eax + 0x4u;  // 0065C799 add eax, 0x04
        goto loc_0065C7A0;  // 0065C79C jmp 0x0065C7A0
    }
    c.eax = 0u;  // 0065C79E xor eax, eax
loc_0065C7A0:
    Push(c, c.ecx);  // 0065C7A0 push ecx
    W32(c.esp + 0x14u, c.esp);  // 0065C7A1 mov [esp+0x14], esp
    c.ecx = c.esp;  // 0065C7A5 mov ecx, esp
    Push(c, 0x6564D0u);  // 0065C7A7 push 0x6564D0
loc_0065C7AC:
    c.edx = R32(c.eax);  // 0065C7AC mov edx, [eax]
    Push(c, 0x0u);  // 0065C7AE push 0x00
    Push(c, 0x0u);  // 0065C7B0 push 0x00
    Push(c, 0x0u);  // 0065C7B2 push 0x00
    Push(c, 0x0u);  // 0065C7B4 push 0x00
    W32(c.ecx, c.edx);  // 0065C7B6 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0065C7BD);  // 0065C7B8 call 0x0011A910
loc_0065C7BD:
    c.esp = c.esp + 0x18u;  // 0065C7BD add esp, 0x18
loc_0065C7C0:
    c.eax = R32(0x921F04u);  // 0065C7C0 mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x848u)));  // 0065C7C5 mov cl, byte ptr [eax+0x848]
    if ((c.ecx & 0xFF) == 0) goto loc_0065C7D5;  // 0065C7CD jz 0x0065C7D5
    CallAt(c, R32(0x922324u), 0x0065C7D5);  // 0065C7CF call [0x00922324]
loc_0065C7D5:
    c.ecx = c.esp + 0x8u;  // 0065C7D5 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0065C7D9 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0065C7E6);  // 0065C7E1 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0065C7E6 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 0065C7EA pop esi
    W32(c.fs_base, c.ecx);  // 0065C7EB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0065C7F2 pop ebx
    c.esp = c.esp + 0x18u;  // 0065C7F3 add esp, 0x18
    return Ret(c);  // 0065C7F6 ret
}

// LevelScript_pianlupo_Main (0065F540): calls Scr_Alloc, 0x661D60, Scr_Alloc, anim_wad_Anim_Ctor_PROLOGUE, the script interface's GScr_GetLevelEnt8Handle, the script interface's GScr_GetPlayerHandle, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread ("InternalMain", "entrypoint.inl"); in an SEH frame, its script strings released
void LevelScript_pianlupo_Main(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0065F540 push 0xFFFFFFFF
    Push(c, 0x358688u);  // 0065F542 push 0x358688
    c.eax = R32(c.fs_base);  // 0065F547 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065F54D push eax
    W32(c.fs_base, c.esp);  // 0065F54E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0065F555 push ecx
    Push(c, 0x4u);  // 0065F556 push 0x04
    Push(c, 0x9C0u);  // 0065F558 push 0x9C0
    CallAt(c, 0x002FB3D0, 0x0065F562);  // 0065F55D call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0065F562 add esp, 0x08
    W32(c.esp, c.eax);  // 0065F565 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0065F56A mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0065F572 jz 0x0065F57D
        c.ecx = c.eax;  // 0065F574 mov ecx, eax
        CallAt(c, 0x00661D60, 0x0065F57B);  // 0065F576 call 0x00661D60
        goto loc_0065F57F;  // 0065F57B jmp 0x0065F57F
    }
    c.eax = 0u;  // 0065F57D xor eax, eax
loc_0065F57F:
    Push(c, c.esi);  // 0065F57F push esi
    Push(c, 0x4u);  // 0065F580 push 0x04
    Push(c, 0x19Cu);  // 0065F582 push 0x19C
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0065F587 mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(0x921F0Cu, c.eax);  // 0065F58F mov [0x00921F0C], eax
    W32(0x921F04u, c.eax);  // 0065F594 mov [0x00921F04], eax
    W32(0x922EF8u, c.eax);  // 0065F599 mov [0x00922EF8], eax
    W32(0x922EE0u, c.eax);  // 0065F59E mov [0x00922EE0], eax
    CallAt(c, 0x002FB3D0, 0x0065F5A8);  // 0065F5A3 call 0x002FB3D0
    c.esi = c.eax;  // 0065F5A8 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0065F5AA add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0065F5AD mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x1u);  // 0065F5B3 mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 0065F5BB jz 0x0065F5CE
        c.ecx = c.esi;  // 0065F5BD mov ecx, esi
        CallAt(c, 0x0045D710, 0x0065F5C4);  // 0065F5BF call 0x0045D710
        W32(c.esi, 0x8115F4u);  // 0065F5C4 mov dword ptr [esi], 0x8115F4
        c.eax = c.esi;  // 0065F5CA mov eax, esi
        goto loc_0065F5D0;  // 0065F5CC jmp 0x0065F5D0
    }
    c.eax = 0u;  // 0065F5CE xor eax, eax
loc_0065F5D0:
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0065F5D0 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921F10u, c.eax);  // 0065F5D8 mov [0x00921F10], eax
    W32(0x921F08u, c.eax);  // 0065F5DD mov [0x00921F08], eax
    W32(0x922EFCu, c.eax);  // 0065F5E2 mov [0x00922EFC], eax
    W32(0x922EE4u, c.eax);  // 0065F5E7 mov [0x00922EE4], eax
    CallAt(c, R32(0x9229ECu), 0x0065F5F2);  // 0065F5EC call [0x009229EC]
    c.ecx = R32(0x921F0Cu);  // 0065F5F2 mov ecx, [0x00921F0C]
    W32(c.ecx + 0x4u, c.eax);  // 0065F5F8 mov [ecx+0x04], eax
    CallAt(c, R32(0x9229F0u), 0x0065F601);  // 0065F5FB call [0x009229F0]
    Push(c, 0xCu);  // 0065F601 push 0x0C
    W32(0x922EECu, c.eax);  // 0065F603 mov [0x00922EEC], eax
    W32(0x9236DCu, c.eax);  // 0065F608 mov [0x009236DC], eax
    W32(0x921F18u, c.eax);  // 0065F60D mov [0x00921F18], eax
    CallAt(c, R32(0x922928u), 0x0065F618);  // 0065F612 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065F618 add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 0065F61D pop esi
    if (ua == 0) goto loc_0065F645;  // 0065F61E jz 0x0065F645
    c.ecx = R32(0x921F0Cu);  // 0065F620 mov ecx, [0x00921F0C]
    if (c.ecx != 0) {  // 0065F628 jz 0x0065F62F
        c.ecx = c.ecx + 0x4u;  // 0065F62A add ecx, 0x04
        goto loc_0065F631;  // 0065F62D jmp 0x0065F631
    }
    c.ecx = 0u;  // 0065F62F xor ecx, ecx
loc_0065F631:
    W32(c.eax, 0x7F5BA0u);  // 0065F631 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x65F530u);  // 0065F637 mov dword ptr [eax+0x04], 0x65F530
    c.edx = R32(c.ecx);  // 0065F63E mov edx, [ecx]
    W32(c.eax + 0x8u, c.edx);  // 0065F640 mov [eax+0x08], edx
    goto loc_0065F647;  // 0065F643 jmp 0x0065F647
loc_0065F645:
    c.eax = 0u;  // 0065F645 xor eax, eax
loc_0065F647:
    c.ecx = R32(0x921F0Cu);  // 0065F647 mov ecx, [0x00921F0C]
    c.ecx = R32(c.ecx + 0x4u);  // 0065F64D mov ecx, [ecx+0x04]
    Push(c, 0x1u);  // 0065F650 push 0x01
    Push(c, c.eax);  // 0065F652 push eax
    Push(c, c.ecx);  // 0065F653 push ecx
    Push(c, 0x7F8B1Cu);  // 0065F654 push 0x7F8B1C
    Push(c, 0x0u);  // 0065F659 push 0x00
    Push(c, 0x7F8B0Cu);  // 0065F65B push 0x7F8B0C
    CallAt(c, R32(0x92216Cu), 0x0065F666);  // 0065F660 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0065F666 mov ecx, [esp+0x1C]
    W32(0x9229D8u, c.eax);  // 0065F66A mov [0x009229D8], eax
    W32(c.fs_base, c.ecx);  // 0065F66F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0065F676 add esp, 0x28
    return Ret(c);  // 0065F679 ret
}

// AeThreadFunctor4_ent_ent_str_str_PIANLUPO_Ctor (0065FC30): no calls: works on its arguments and the words they point to; in an SEH frame, its script strings released (ret 0x14)
void AeThreadFunctor4_ent_ent_str_str_PIANLUPO_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0065FC30 push 0xFFFFFFFF
    Push(c, 0x358743u);  // 0065FC32 push 0x358743
    c.eax = R32(c.fs_base);  // 0065FC37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065FC3D push eax
    W32(c.fs_base, c.esp);  // 0065FC3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0065FC45 push ecx
    Push(c, c.esi);  // 0065FC46 push esi
    c.esi = c.ecx;  // 0065FC47 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0065FC49 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0065FC4D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0065FC51 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0065FC55 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0065FC58 mov eax, [esp+0x20]
    W32(c.esi, 0x80E530u);  // 0065FC5C mov dword ptr [esi], 0x80E530
    c.edx = R32(c.ecx);  // 0065FC62 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0065FC64 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0065FC67 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 0065FC69 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0065FC6D mov [esi+0x0C], ecx
    Push(c, c.edx);  // 0065FC70 push edx
    c.ecx = c.esi + 0x10u;  // 0065FC71 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 0065FC74 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x0065FC81);  // 0065FC7C call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 0065FC81 mov eax, [esp+0x28]
    Push(c, c.eax);  // 0065FC85 push eax
    c.ecx = c.esi + 0x14u;  // 0065FC86 lea ecx, [esi+0x14]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0065FC89 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x0065FC93);  // 0065FC8E call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 0065FC93 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0065FC97 mov eax, esi
    c.esi = Pop(c);  // 0065FC99 pop esi
    W32(c.fs_base, c.ecx);  // 0065FC9A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0065FCA1 add esp, 0x10
    return Ret(c, 0x14);  // 0065FCA4 ret 0x14
}

// AeThreadFunctor4_ent_ent_str_str_PIANLUPO_Invoke (0065FCB0): calls a call through [esi+0x04]; in an SEH frame, its script strings released
void AeThreadFunctor4_ent_ent_str_str_PIANLUPO_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0065FCB0 push 0xFFFFFFFF
    Push(c, 0x3586D8u);  // 0065FCB2 push 0x3586D8
    c.eax = R32(c.fs_base);  // 0065FCB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065FCBD push eax
    W32(c.fs_base, c.esp);  // 0065FCBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0065FCC5 sub esp, 0x08
    Push(c, c.esi);  // 0065FCC8 push esi
    c.esi = c.ecx;  // 0065FCC9 mov esi, ecx
    Push(c, c.ecx);  // 0065FCCB push ecx
    c.eax = c.esi + 0x14u;  // 0065FCCC lea eax, [esi+0x14]
    c.ecx = c.esp;  // 0065FCCF mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0065FCD1 mov [esp+0x08], esp
    Push(c, c.eax);  // 0065FCD5 push eax
    CallAt(c, 0x0011D5E0, 0x0065FCDB);  // 0065FCD6 call 0x0011D5E0
    Push(c, c.ecx);  // 0065FCDB push ecx
    c.edx = c.esi + 0x10u;  // 0065FCDC lea edx, [esi+0x10]
    c.ecx = c.esp;  // 0065FCDF mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0065FCE1 mov [esp+0x10], esp
    Push(c, c.edx);  // 0065FCE5 push edx
    W32(c.esp + 0x20u, 0x0u);  // 0065FCE6 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x0065FCF3);  // 0065FCEE call 0x0011D5E0
    Push(c, c.ecx);  // 0065FCF3 push ecx
    c.ecx = R32(c.esi + 0xCu);  // 0065FCF4 mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 0065FCF7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0065FCF9 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0065FCFD mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 0065FCFF mov edx, [esi+0x08]
    Push(c, c.ecx);  // 0065FD02 push ecx
    c.eax = c.esp;  // 0065FD03 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0065FD05 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0065FD09 mov [eax], edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0065FD0B mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0065FD16);  // 0065FD13 call [esi+0x04]
    c.ecx = R32(c.esp + 0x1Cu);  // 0065FD16 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 0065FD1A add esp, 0x10
    W32(c.fs_base, c.ecx);  // 0065FD1D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0065FD24 pop esi
    c.esp = c.esp + 0x14u;  // 0065FD25 add esp, 0x14
    return Ret(c);  // 0065FD28 ret
}

// AeThreadFunctor7_ent_str_i_i_str_f_Function_PIANLUPO_Ctor (0065FD30): no calls: works on its arguments and the words they point to; in an SEH frame, its script strings released (ret 0x20)
void AeThreadFunctor7_ent_str_i_i_str_f_Function_PIANLUPO_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0065FD30 push 0xFFFFFFFF
    Push(c, 0x358763u);  // 0065FD32 push 0x358763
    c.eax = R32(c.fs_base);  // 0065FD37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065FD3D push eax
    W32(c.fs_base, c.esp);  // 0065FD3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0065FD45 push ecx
    Push(c, c.esi);  // 0065FD46 push esi
    c.esi = c.ecx;  // 0065FD47 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0065FD49 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0065FD4D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0065FD51 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0065FD55 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0065FD58 mov eax, [esp+0x20]
    W32(c.esi, 0x80E53Cu);  // 0065FD5C mov dword ptr [esi], 0x80E53C
    c.edx = R32(c.ecx);  // 0065FD62 mov edx, [ecx]
    Push(c, c.eax);  // 0065FD64 push eax
    c.ecx = c.esi + 0xCu;  // 0065FD65 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 0065FD68 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 0065FD70 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x0065FD78);  // 0065FD73 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 0065FD78 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 0065FD7C mov edx, [ecx]
    c.eax = R32(c.esp + 0x28u);  // 0065FD7E mov eax, [esp+0x28]
    W32(c.esi + 0x10u, c.edx);  // 0065FD82 mov [esi+0x10], edx
    c.ecx = R32(c.eax);  // 0065FD85 mov ecx, [eax]
    c.edx = R32(c.esp + 0x2Cu);  // 0065FD87 mov edx, [esp+0x2C]
    W32(c.esi + 0x14u, c.ecx);  // 0065FD8B mov [esi+0x14], ecx
    Push(c, c.edx);  // 0065FD8E push edx
    c.ecx = c.esi + 0x18u;  // 0065FD8F lea ecx, [esi+0x18]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0065FD92 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x0065FD9C);  // 0065FD97 call 0x0011D5E0
    c.eax = R32(c.esp + 0x30u);  // 0065FD9C mov eax, [esp+0x30]
    c.ecx = R32(c.eax);  // 0065FDA0 mov ecx, [eax]
    c.edx = R32(c.esp + 0x34u);  // 0065FDA2 mov edx, [esp+0x34]
    W32(c.esi + 0x1Cu, c.ecx);  // 0065FDA6 mov [esi+0x1C], ecx
    c.eax = R32(c.edx);  // 0065FDA9 mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 0065FDAB mov ecx, [esp+0x08]
    W32(c.esi + 0x20u, c.eax);  // 0065FDAF mov [esi+0x20], eax
    c.eax = c.esi;  // 0065FDB2 mov eax, esi
    c.esi = Pop(c);  // 0065FDB4 pop esi
    W32(c.fs_base, c.ecx);  // 0065FDB5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0065FDBC add esp, 0x10
    return Ret(c, 0x20);  // 0065FDBF ret 0x20
}

// AeThreadFunctor7_ent_str_i_i_str_f_Function_PIANLUPO_Invoke (0065FDD0): calls a call through [esi+0x04]; in an SEH frame, its script strings released
void AeThreadFunctor7_ent_str_i_i_str_f_Function_PIANLUPO_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0065FDD0 push 0xFFFFFFFF
    Push(c, 0x3586D8u);  // 0065FDD2 push 0x3586D8
    c.eax = R32(c.fs_base);  // 0065FDD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065FDDD push eax
    W32(c.fs_base, c.esp);  // 0065FDDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0065FDE5 sub esp, 0x08
    Push(c, c.esi);  // 0065FDE8 push esi
    c.esi = c.ecx;  // 0065FDE9 mov esi, ecx
    c.eax = R32(c.esi + 0x20u);  // 0065FDEB mov eax, [esi+0x20]
    c.ecx = R32(c.esi + 0x1Cu);  // 0065FDEE mov ecx, [esi+0x1C]
    Push(c, c.eax);  // 0065FDF1 push eax
    Push(c, c.ecx);  // 0065FDF2 push ecx
    Push(c, c.ecx);  // 0065FDF3 push ecx
    c.edx = c.esi + 0x18u;  // 0065FDF4 lea edx, [esi+0x18]
    c.ecx = c.esp;  // 0065FDF7 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0065FDF9 mov [esp+0x10], esp
    Push(c, c.edx);  // 0065FDFD push edx
    CallAt(c, 0x0011D5E0, 0x0065FE03);  // 0065FDFE call 0x0011D5E0
    c.eax = R32(c.esi + 0x14u);  // 0065FE03 mov eax, [esi+0x14]
    c.ecx = R32(c.esi + 0x10u);  // 0065FE06 mov ecx, [esi+0x10]
    Push(c, c.eax);  // 0065FE09 push eax
    Push(c, c.ecx);  // 0065FE0A push ecx
    Push(c, c.ecx);  // 0065FE0B push ecx
    c.edx = c.esi + 0xCu;  // 0065FE0C lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 0065FE0F mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0065FE11 mov [esp+0x20], esp
    Push(c, c.edx);  // 0065FE15 push edx
    W32(c.esp + 0x30u, 0x0u);  // 0065FE16 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D5E0, 0x0065FE23);  // 0065FE1E call 0x0011D5E0
    Push(c, c.ecx);  // 0065FE23 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0065FE24 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0065FE27 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0065FE29 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0065FE2D mov [eax], ecx
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0065FE2F mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0065FE3A);  // 0065FE37 call [esi+0x04]
    c.ecx = R32(c.esp + 0x28u);  // 0065FE3A mov ecx, [esp+0x28]
    c.esp = c.esp + 0x1Cu;  // 0065FE3E add esp, 0x1C
    W32(c.fs_base, c.ecx);  // 0065FE41 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0065FE48 pop esi
    c.esp = c.esp + 0x14u;  // 0065FE49 add esp, 0x14
    return Ret(c);  // 0065FE4C ret
}

// AeThreadFunctor4_ent_str_f_str_PIANLUPO_Ctor (0065FE50): no calls: works on its arguments and the words they point to; in an SEH frame, its script strings released (ret 0x14)
void AeThreadFunctor4_ent_str_f_str_PIANLUPO_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0065FE50 push 0xFFFFFFFF
    Push(c, 0x358763u);  // 0065FE52 push 0x358763
    c.eax = R32(c.fs_base);  // 0065FE57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065FE5D push eax
    W32(c.fs_base, c.esp);  // 0065FE5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0065FE65 push ecx
    Push(c, c.esi);  // 0065FE66 push esi
    c.esi = c.ecx;  // 0065FE67 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0065FE69 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0065FE6D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0065FE71 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0065FE75 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0065FE78 mov eax, [esp+0x20]
    W32(c.esi, 0x80E548u);  // 0065FE7C mov dword ptr [esi], 0x80E548
    c.edx = R32(c.ecx);  // 0065FE82 mov edx, [ecx]
    Push(c, c.eax);  // 0065FE84 push eax
    c.ecx = c.esi + 0xCu;  // 0065FE85 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 0065FE88 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 0065FE90 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x0065FE98);  // 0065FE93 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 0065FE98 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 0065FE9C mov edx, [ecx]
    c.eax = R32(c.esp + 0x28u);  // 0065FE9E mov eax, [esp+0x28]
    Push(c, c.eax);  // 0065FEA2 push eax
    c.ecx = c.esi + 0x14u;  // 0065FEA3 lea ecx, [esi+0x14]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0065FEA6 mov byte ptr [esp+0x14], 0x01
    W32(c.esi + 0x10u, c.edx);  // 0065FEAB mov [esi+0x10], edx
    CallAt(c, 0x0011D5E0, 0x0065FEB3);  // 0065FEAE call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 0065FEB3 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0065FEB7 mov eax, esi
    c.esi = Pop(c);  // 0065FEB9 pop esi
    W32(c.fs_base, c.ecx);  // 0065FEBA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0065FEC1 add esp, 0x10
    return Ret(c, 0x14);  // 0065FEC4 ret 0x14
}

// AeThreadFunctor4_ent_str_f_str_PIANLUPO_Invoke (0065FED0): calls a call through [esi+0x04]; in an SEH frame, its script strings released
void AeThreadFunctor4_ent_str_f_str_PIANLUPO_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0065FED0 push 0xFFFFFFFF
    Push(c, 0x3586D8u);  // 0065FED2 push 0x3586D8
    c.eax = R32(c.fs_base);  // 0065FED7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065FEDD push eax
    W32(c.fs_base, c.esp);  // 0065FEDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0065FEE5 sub esp, 0x08
    Push(c, c.esi);  // 0065FEE8 push esi
    c.esi = c.ecx;  // 0065FEE9 mov esi, ecx
    Push(c, c.ecx);  // 0065FEEB push ecx
    c.eax = c.esi + 0x14u;  // 0065FEEC lea eax, [esi+0x14]
    c.ecx = c.esp;  // 0065FEEF mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0065FEF1 mov [esp+0x08], esp
    Push(c, c.eax);  // 0065FEF5 push eax
    CallAt(c, 0x0011D5E0, 0x0065FEFB);  // 0065FEF6 call 0x0011D5E0
    c.ecx = R32(c.esi + 0x10u);  // 0065FEFB mov ecx, [esi+0x10]
    Push(c, c.ecx);  // 0065FEFE push ecx
    Push(c, c.ecx);  // 0065FEFF push ecx
    c.edx = c.esi + 0xCu;  // 0065FF00 lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 0065FF03 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0065FF05 mov [esp+0x14], esp
    Push(c, c.edx);  // 0065FF09 push edx
    W32(c.esp + 0x24u, 0x0u);  // 0065FF0A mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x0065FF17);  // 0065FF12 call 0x0011D5E0
    Push(c, c.ecx);  // 0065FF17 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0065FF18 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0065FF1B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0065FF1D mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0065FF21 mov [eax], ecx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0065FF23 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0065FF2E);  // 0065FF2B call [esi+0x04]
    c.ecx = R32(c.esp + 0x1Cu);  // 0065FF2E mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 0065FF32 add esp, 0x10
    W32(c.fs_base, c.ecx);  // 0065FF35 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0065FF3C pop esi
    c.esp = c.esp + 0x14u;  // 0065FF3D add esp, 0x14
    return Ret(c);  // 0065FF40 ret
}

// AeThreadFunctor3_ent_b_ent_Invoke_PIANLUPO (0065FF70): calls a call through [ecx+0x04]
void AeThreadFunctor3_ent_b_ent_Invoke_PIANLUPO(X86Context& c) {
    c.edx = R32(c.ecx + 0x10u);  // 0065FF70 mov edx, [ecx+0x10]
    Push(c, c.ecx);  // 0065FF73 push ecx
    c.eax = c.esp;  // 0065FF74 mov eax, esp
    W32(c.eax, c.edx);  // 0065FF76 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0065FF78 mov edx, [ecx+0x08]
    c.eax = 0u;  // 0065FF7B xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xCu)));  // 0065FF7D mov al, byte ptr [ecx+0x0C]
    Push(c, c.eax);  // 0065FF80 push eax
    Push(c, c.ecx);  // 0065FF81 push ecx
    c.eax = c.esp;  // 0065FF82 mov eax, esp
    W32(c.eax, c.edx);  // 0065FF84 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0065FF89);  // 0065FF86 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 0065FF89 add esp, 0x0C
    return Ret(c);  // 0065FF8C ret
}

// AeThreadFunctor4_ent_ent_ent_i_Invoke_PIANLUPO (0065FF90): calls a call through [ecx+0x04]
void AeThreadFunctor4_ent_ent_ent_i_Invoke_PIANLUPO(X86Context& c) {
    c.eax = R32(c.ecx + 0x14u);  // 0065FF90 mov eax, [ecx+0x14]
    c.edx = R32(c.ecx + 0x10u);  // 0065FF93 mov edx, [ecx+0x10]
    Push(c, c.eax);  // 0065FF96 push eax
    Push(c, c.ecx);  // 0065FF97 push ecx
    c.eax = c.esp;  // 0065FF98 mov eax, esp
    W32(c.eax, c.edx);  // 0065FF9A mov [eax], edx
    c.edx = R32(c.ecx + 0xCu);  // 0065FF9C mov edx, [ecx+0x0C]
    Push(c, c.ecx);  // 0065FF9F push ecx
    c.eax = c.esp;  // 0065FFA0 mov eax, esp
    W32(c.eax, c.edx);  // 0065FFA2 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0065FFA4 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0065FFA7 push ecx
    c.eax = c.esp;  // 0065FFA8 mov eax, esp
    W32(c.eax, c.edx);  // 0065FFAA mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0065FFAF);  // 0065FFAC call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 0065FFAF add esp, 0x10
    return Ret(c);  // 0065FFB2 ret
}

// AeThreadFunctor10_ent_hash_vec_i_i_f_f_f_f_hash_PIANLUPO_Ctor (0065FFC0): no calls: works on its arguments and the words they point to (ret 0x2C)
void AeThreadFunctor10_ent_hash_vec_i_i_f_f_f_f_hash_PIANLUPO_Ctor(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 0065FFC0 mov edx, [esp+0x08]
    c.eax = c.ecx;  // 0065FFC4 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 0065FFC6 mov ecx, [esp+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 0065FFCA mov [eax+0x04], ecx
    W32(c.eax, 0x80E584u);  // 0065FFCD mov dword ptr [eax], 0x80E584
    c.ecx = R32(c.edx);  // 0065FFD3 mov ecx, [edx]
    c.edx = R32(c.esp + 0xCu);  // 0065FFD5 mov edx, [esp+0x0C]
    W32(c.eax + 0x8u, c.ecx);  // 0065FFD9 mov [eax+0x08], ecx
    c.ecx = R32(c.edx);  // 0065FFDC mov ecx, [edx]
    W32(c.eax + 0xCu, c.ecx);  // 0065FFDE mov [eax+0x0C], ecx
    c.ecx = R32(c.esp + 0x10u);  // 0065FFE1 mov ecx, [esp+0x10]
    Push(c, c.esi);  // 0065FFE5 push esi
    c.esi = R32(c.ecx);  // 0065FFE6 mov esi, [ecx]
    c.edx = c.eax + 0x10u;  // 0065FFE8 lea edx, [eax+0x10]
    W32(c.edx, c.esi);  // 0065FFEB mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 0065FFED mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0065FFF0 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 0065FFF3 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0065FFF6 mov [edx+0x08], ecx
    c.edx = R32(c.esp + 0x18u);  // 0065FFF9 mov edx, [esp+0x18]
    c.ecx = R32(c.edx);  // 0065FFFD mov ecx, [edx]
    c.edx = R32(c.esp + 0x1Cu);  // 0065FFFF mov edx, [esp+0x1C]
    W32(c.eax + 0x1Cu, c.ecx);  // 00660003 mov [eax+0x1C], ecx
    c.ecx = R32(c.edx);  // 00660006 mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 00660008 mov edx, [esp+0x20]
    W32(c.eax + 0x20u, c.ecx);  // 0066000C mov [eax+0x20], ecx
    c.ecx = R32(c.edx);  // 0066000F mov ecx, [edx]
    c.edx = R32(c.esp + 0x24u);  // 00660011 mov edx, [esp+0x24]
    W32(c.eax + 0x24u, c.ecx);  // 00660015 mov [eax+0x24], ecx
    c.ecx = R32(c.edx);  // 00660018 mov ecx, [edx]
    c.edx = R32(c.esp + 0x28u);  // 0066001A mov edx, [esp+0x28]
    W32(c.eax + 0x28u, c.ecx);  // 0066001E mov [eax+0x28], ecx
    c.ecx = R32(c.edx);  // 00660021 mov ecx, [edx]
    c.edx = R32(c.esp + 0x2Cu);  // 00660023 mov edx, [esp+0x2C]
    W32(c.eax + 0x2Cu, c.ecx);  // 00660027 mov [eax+0x2C], ecx
    c.ecx = R32(c.edx);  // 0066002A mov ecx, [edx]
    c.edx = R32(c.esp + 0x30u);  // 0066002C mov edx, [esp+0x30]
    W32(c.eax + 0x30u, c.ecx);  // 00660030 mov [eax+0x30], ecx
    c.ecx = R32(c.edx);  // 00660033 mov ecx, [edx]
    W32(c.eax + 0x34u, c.ecx);  // 00660035 mov [eax+0x34], ecx
    c.esi = Pop(c);  // 00660038 pop esi
    return Ret(c, 0x2C);  // 00660039 ret 0x2C
}

// AeThreadFunctor10_ent_hash_vec_i_i_f_f_f_f_hash_Invoke_PIANLUPO (00660040): no calls: works on its arguments and the words they point to
void AeThreadFunctor10_ent_hash_vec_i_i_f_f_f_f_hash_Invoke_PIANLUPO(X86Context& c) {
    c.eax = R32(c.ecx + 0x34u);  // 00660040 mov eax, [ecx+0x34]
    c.edx = R32(c.ecx + 0x30u);  // 00660043 mov edx, [ecx+0x30]
    Push(c, c.esi);  // 00660046 push esi
    Push(c, c.eax);  // 00660047 push eax
    c.eax = R32(c.ecx + 0x2Cu);  // 00660048 mov eax, [ecx+0x2C]
    Push(c, c.edx);  // 0066004B push edx
    c.edx = R32(c.ecx + 0x28u);  // 0066004C mov edx, [ecx+0x28]
    Push(c, c.eax);  // 0066004F push eax
    c.eax = R32(c.ecx + 0x24u);  // 00660050 mov eax, [ecx+0x24]
    Push(c, c.edx);  // 00660053 push edx
    c.edx = R32(c.ecx + 0x20u);  // 00660054 mov edx, [ecx+0x20]
    Push(c, c.eax);  // 00660057 push eax
    c.eax = R32(c.ecx + 0x1Cu);  // 00660058 mov eax, [ecx+0x1C]
    Push(c, c.edx);  // 0066005B push edx
    Push(c, c.eax);  // 0066005C push eax
    c.edx = c.ecx + 0x10u;  // 0066005D lea edx, [ecx+0x10]
    c.esi = R32(c.edx);  // 00660060 mov esi, [edx]
    c.esp = c.esp - 0xCu;  // 00660062 sub esp, 0x0C
    return Jump(c, 0x00660065);  // 00660062 runs on into 00660065
}

// AeThreadFunctor10_ent_hash_vec_i_i_f_f_f_f_hash_InvokeTail_PIANLUPO (00660065): calls a call through [ecx+0x04]
void AeThreadFunctor10_ent_hash_vec_i_i_f_f_f_f_hash_InvokeTail_PIANLUPO(X86Context& c) {
    c.eax = c.esp;  // 00660065 mov eax, esp
    W32(c.eax, c.esi);  // 00660067 mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 00660069 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 0066006C mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 0066006F mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 00660072 mov [eax+0x08], edx
    c.eax = R32(c.ecx + 0xCu);  // 00660075 mov eax, [ecx+0x0C]
    c.edx = R32(c.ecx + 0x8u);  // 00660078 mov edx, [ecx+0x08]
    Push(c, c.eax);  // 0066007B push eax
    Push(c, c.ecx);  // 0066007C push ecx
    c.eax = c.esp;  // 0066007D mov eax, esp
    W32(c.eax, c.edx);  // 0066007F mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00660084);  // 00660081 call [ecx+0x04]
    c.esp = c.esp + 0x30u;  // 00660084 add esp, 0x30
    c.esi = Pop(c);  // 00660087 pop esi
    return Ret(c);  // 00660088 ret
}

// Scr_StartThread_ent_hash_vec_i_i_f_f_f_f_hash_PIANLUPO (00660510): calls the script interface's ScrIface_Alloc, AeThreadFunctor10_ent_hash_vec_i_i_f_f_f_f_hash_PIANLUPO_Ctor, the script interface's Scr_CreateThread
void Scr_StartThread_ent_hash_vec_i_i_f_f_f_f_hash_PIANLUPO(X86Context& c) {
    Push(c, 0x38u);  // 00660510 push 0x38
    CallAt(c, R32(0x922928u), 0x00660518);  // 00660512 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00660518 add esp, 0x04
    if (c.eax != 0) {  // 0066051D jz 0x0066055F
        c.ecx = R32(c.esp + 0x3Cu);  // 0066051F mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x38u);  // 00660523 mov edx, [esp+0x38]
        Push(c, c.ecx);  // 00660527 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 00660528 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 0066052C push edx
        c.edx = R32(c.esp + 0x38u);  // 0066052D mov edx, [esp+0x38]
        Push(c, c.ecx);  // 00660531 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 00660532 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 00660536 push edx
        c.edx = R32(c.esp + 0x38u);  // 00660537 mov edx, [esp+0x38]
        Push(c, c.ecx);  // 0066053B push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0066053C mov ecx, [esp+0x38]
        Push(c, c.edx);  // 00660540 push edx
        c.edx = R32(c.esp + 0x38u);  // 00660541 mov edx, [esp+0x38]
        Push(c, c.ecx);  // 00660545 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 00660546 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 0066054A push edx
        Push(c, c.ecx);  // 0066054B push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0066054C mov ecx, [esp+0x38]
        c.edx = c.esp + 0x3Cu;  // 00660550 lea edx, [esp+0x3C]
        Push(c, c.edx);  // 00660554 push edx
        Push(c, c.ecx);  // 00660555 push ecx
        c.ecx = c.eax;  // 00660556 mov ecx, eax
        CallAt(c, 0x0065FFC0, 0x0066055D);  // 00660558 call 0x0065FFC0
        goto loc_00660561;  // 0066055D jmp 0x00660561
    }
    c.eax = 0u;  // 0066055F xor eax, eax
loc_00660561:
    c.edx = R32(c.esp + 0x4u);  // 00660561 mov edx, [esp+0x04]
    c.ecx = R32(c.esp + 0x10u);  // 00660565 mov ecx, [esp+0x10]
    Push(c, c.edx);  // 00660569 push edx
    c.edx = R32(c.esp + 0x10u);  // 0066056A mov edx, [esp+0x10]
    Push(c, c.eax);  // 0066056E push eax
    c.eax = R32(c.esp + 0x20u);  // 0066056F mov eax, [esp+0x20]
    Push(c, c.eax);  // 00660573 push eax
    c.eax = R32(c.esp + 0x14u);  // 00660574 mov eax, [esp+0x14]
    Push(c, c.ecx);  // 00660578 push ecx
    Push(c, c.edx);  // 00660579 push edx
    Push(c, c.eax);  // 0066057A push eax
    CallAt(c, R32(0x92216Cu), 0x00660581);  // 0066057B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00660581 add esp, 0x18
    return Ret(c);  // 00660584 ret
}

// BroLvl_pianlupo_SendGameMessageBold (00660590): calls the script interface's Scr_SendGameMessageBold; in an SEH frame, its script strings released
void BroLvl_pianlupo_SendGameMessageBold(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00660590 push 0xFFFFFFFF
    Push(c, 0x358718u);  // 00660592 push 0x358718
    c.eax = R32(c.fs_base);  // 00660597 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066059D push eax
    W32(c.fs_base, c.esp);  // 0066059E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006605A5 push ecx
    Push(c, 0x0u);  // 006605A6 push 0x00
    c.ecx = c.esp + 0x4u;  // 006605A8 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D5D0, 0x006605B1);  // 006605AC call 0x0011D5D0
    c.eax = R32(c.esp + 0x14u);  // 006605B1 mov eax, [esp+0x14]
    c.eax = R32(c.eax);  // 006605B5 mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 006605B9 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 006605C1 jz 0x006605C8
        c.eax = c.eax + 0x6u;  // 006605C3 add eax, 0x06
        goto loc_006605CA;  // 006605C6 jmp 0x006605CA
    }
    c.eax = 0u;  // 006605C8 xor eax, eax
loc_006605CA:
    Push(c, c.eax);  // 006605CA push eax
    c.ecx = c.esp + 0x4u;  // 006605CB lea ecx, [esp+0x04]
    CallAt(c, 0x0011DD20, 0x006605D4);  // 006605CF call 0x0011DD20
    c.eax = R32(c.esp);  // 006605D4 mov eax, [esp]
    if (c.eax != 0) {  // 006605D9 jz 0x006605E0
        c.eax = c.eax + 0x6u;  // 006605DB add eax, 0x06
        goto loc_006605E2;  // 006605DE jmp 0x006605E2
    }
    c.eax = 0u;  // 006605E0 xor eax, eax
loc_006605E2:
    Push(c, c.eax);  // 006605E2 push eax
    CallAt(c, R32(0x92214Cu), 0x006605E9);  // 006605E3 call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 006605E9 add esp, 0x04
    c.ecx = c.esp;  // 006605EC lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006605EF mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006605FC);  // 006605F7 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006605FC mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00660600 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00660607 add esp, 0x10
    return Ret(c);  // 0066060A ret
}

// AeThreadFunctor4_ent_ent_str_str_PIANLUPO_Dtor (00660780): no calls: works on its arguments and the words they point to; in an SEH frame, its script strings released
void AeThreadFunctor4_ent_ent_str_str_PIANLUPO_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00660780 push 0xFFFFFFFF
    Push(c, 0x358743u);  // 00660782 push 0x358743
    c.eax = R32(c.fs_base);  // 00660787 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066078D push eax
    W32(c.fs_base, c.esp);  // 0066078E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00660795 push ecx
    Push(c, c.esi);  // 00660796 push esi
    c.esi = c.ecx;  // 00660797 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00660799 mov [esp+0x04], esi
    c.ecx = c.esi + 0x14u;  // 0066079D lea ecx, [esi+0x14]
    W32(c.esp + 0x10u, 0x1u);  // 006607A0 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x006607AD);  // 006607A8 call 0x0011D640
    c.ecx = c.esi + 0x10u;  // 006607AD lea ecx, [esi+0x10]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 006607B0 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x006607BA);  // 006607B5 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006607BA mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 006607BE mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 006607C4 pop esi
    W32(c.fs_base, c.ecx);  // 006607C5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006607CC add esp, 0x10
    return Ret(c);  // 006607CF ret
}

// AeThreadFunctor7_ent_str_i_i_str_f_Function_PIANLUPO_Dtor (006607F0): no calls: works on its arguments and the words they point to; in an SEH frame, its script strings released
void AeThreadFunctor7_ent_str_i_i_str_f_Function_PIANLUPO_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006607F0 push 0xFFFFFFFF
    Push(c, 0x358763u);  // 006607F2 push 0x358763
    c.eax = R32(c.fs_base);  // 006607F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006607FD push eax
    W32(c.fs_base, c.esp);  // 006607FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00660805 push ecx
    Push(c, c.esi);  // 00660806 push esi
    c.esi = c.ecx;  // 00660807 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00660809 mov [esp+0x04], esi
    c.ecx = c.esi + 0x18u;  // 0066080D lea ecx, [esi+0x18]
    W32(c.esp + 0x10u, 0x1u);  // 00660810 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0066081D);  // 00660818 call 0x0011D640
    c.ecx = c.esi + 0xCu;  // 0066081D lea ecx, [esi+0x0C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00660820 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0066082A);  // 00660825 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0066082A mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0066082E mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 00660834 pop esi
    W32(c.fs_base, c.ecx);  // 00660835 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0066083C add esp, 0x10
    return Ret(c);  // 0066083F ret
}

// AeThreadFunctor4_ent_str_f_str_PIANLUPO_Dtor (00660860): no calls: works on its arguments and the words they point to; in an SEH frame, its script strings released
void AeThreadFunctor4_ent_str_f_str_PIANLUPO_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00660860 push 0xFFFFFFFF
    Push(c, 0x358763u);  // 00660862 push 0x358763
    c.eax = R32(c.fs_base);  // 00660867 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066086D push eax
    W32(c.fs_base, c.esp);  // 0066086E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00660875 push ecx
    Push(c, c.esi);  // 00660876 push esi
    c.esi = c.ecx;  // 00660877 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00660879 mov [esp+0x04], esi
    c.ecx = c.esi + 0x14u;  // 0066087D lea ecx, [esi+0x14]
    W32(c.esp + 0x10u, 0x1u);  // 00660880 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0066088D);  // 00660888 call 0x0011D640
    c.ecx = c.esi + 0xCu;  // 0066088D lea ecx, [esi+0x0C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00660890 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0066089A);  // 00660895 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0066089A mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0066089E mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 006608A4 pop esi
    W32(c.fs_base, c.ecx);  // 006608A5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006608AC add esp, 0x10
    return Ret(c);  // 006608AF ret
}

// AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_PIANLUPO_Ctor (00660AB0): calls Vec3Vector_Assign_PROLOGUE; in an SEH frame, its script strings released (ret 0x14)
void AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_PIANLUPO_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00660AB0 push 0xFFFFFFFF
    Push(c, 0x358808u);  // 00660AB2 push 0x358808
    c.eax = R32(c.fs_base);  // 00660AB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00660ABD push eax
    W32(c.fs_base, c.esp);  // 00660ABE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00660AC5 push ecx
    Push(c, c.esi);  // 00660AC6 push esi
    c.esi = c.ecx;  // 00660AC7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00660AC9 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 00660ACD mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 00660AD1 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 00660AD5 mov [esi+0x04], ecx
    W32(c.esi, 0x80FA44u);  // 00660AD8 mov dword ptr [esi], 0x80FA44
    c.ecx = R32(c.edx);  // 00660ADE mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 00660AE0 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 00660AE4 mov [esi+0x08], ecx
    c.eax = 0u;  // 00660AE7 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 00660AE9 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 00660AEC push edx
    W32(c.esp + 0x14u, c.eax);  // 00660AED mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 00660AF1 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 00660AF3 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 00660AF6 mov [ecx+0x08], eax
    CallAt(c, 0x0045C410, 0x00660AFE);  // 00660AF9 call 0x0045C410
    c.ecx = R32(c.esp + 0x24u);  // 00660AFE mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 00660B02 mov edx, [ecx]
    c.eax = c.esi + 0x18u;  // 00660B04 lea eax, [esi+0x18]
    W32(c.eax, c.edx);  // 00660B07 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 00660B09 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00660B0C mov [eax+0x04], edx
    c.edx = R32(c.ecx + 0x8u);  // 00660B0F mov edx, [ecx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 00660B12 mov [eax+0x08], edx
    c.edx = R32(c.ecx + 0xCu);  // 00660B15 mov edx, [ecx+0x0C]
    W32(c.eax + 0xCu, c.edx);  // 00660B18 mov [eax+0x0C], edx
    c.edx = R32(c.ecx + 0x10u);  // 00660B1B mov edx, [ecx+0x10]
    W32(c.eax + 0x10u, c.edx);  // 00660B1E mov [eax+0x10], edx
    c.ecx = R32(c.ecx + 0x14u);  // 00660B21 mov ecx, [ecx+0x14]
    c.edx = R32(c.esp + 0x28u);  // 00660B24 mov edx, [esp+0x28]
    W32(c.eax + 0x14u, c.ecx);  // 00660B28 mov [eax+0x14], ecx
    c.eax = R32(c.edx);  // 00660B2B mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 00660B2D mov ecx, [esp+0x08]
    W32(c.esi + 0x30u, c.eax);  // 00660B31 mov [esi+0x30], eax
    c.eax = c.esi;  // 00660B34 mov eax, esi
    c.esi = Pop(c);  // 00660B36 pop esi
    W32(c.fs_base, c.ecx);  // 00660B37 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00660B3E add esp, 0x10
    return Ret(c, 0x14);  // 00660B41 ret 0x14
}

// AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_Invoke_PIANLUPO (00660B50): calls Vec3Vector_Assign_PROLOGUE, a call through [esi+0x04]
void AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_Invoke_PIANLUPO(X86Context& c) {
    Push(c, c.ecx);  // 00660B50 push ecx
    Push(c, c.esi);  // 00660B51 push esi
    c.esi = c.ecx;  // 00660B52 mov esi, ecx
    c.eax = R32(c.esi + 0x30u);  // 00660B54 mov eax, [esi+0x30]
    Push(c, c.eax);  // 00660B57 push eax
    c.esp = c.esp - 0x18u;  // 00660B58 sub esp, 0x18
    c.ecx = c.esi + 0x18u;  // 00660B5B lea ecx, [esi+0x18]
    c.eax = R32(c.ecx);  // 00660B5E mov eax, [ecx]
    c.edx = c.esp;  // 00660B60 mov edx, esp
    W32(c.edx, c.eax);  // 00660B62 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 00660B64 mov eax, [ecx+0x04]
    W32(c.edx + 0x4u, c.eax);  // 00660B67 mov [edx+0x04], eax
    c.eax = R32(c.ecx + 0x8u);  // 00660B6A mov eax, [ecx+0x08]
    W32(c.edx + 0x8u, c.eax);  // 00660B6D mov [edx+0x08], eax
    c.eax = R32(c.ecx + 0xCu);  // 00660B70 mov eax, [ecx+0x0C]
    W32(c.edx + 0xCu, c.eax);  // 00660B73 mov [edx+0x0C], eax
    c.eax = R32(c.ecx + 0x10u);  // 00660B76 mov eax, [ecx+0x10]
    c.ecx = R32(c.ecx + 0x14u);  // 00660B79 mov ecx, [ecx+0x14]
    W32(c.edx + 0x10u, c.eax);  // 00660B7C mov [edx+0x10], eax
    c.esp = c.esp - 0xCu;  // 00660B7F sub esp, 0x0C
    W32(c.edx + 0x14u, c.ecx);  // 00660B82 mov [edx+0x14], ecx
    c.ecx = c.esp;  // 00660B85 mov ecx, esp
    c.eax = 0u;  // 00660B87 xor eax, eax
    c.edx = c.esi + 0xCu;  // 00660B89 lea edx, [esi+0x0C]
    W32(c.esp + 0x2Cu, c.esp);  // 00660B8C mov [esp+0x2C], esp
    Push(c, c.edx);  // 00660B90 push edx
    W32(c.ecx, c.eax);  // 00660B91 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 00660B93 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 00660B96 mov [ecx+0x08], eax
    CallAt(c, 0x0045C410, 0x00660B9E);  // 00660B99 call 0x0045C410
    Push(c, c.ecx);  // 00660B9E push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00660B9F mov ecx, [esi+0x08]
    c.eax = c.esp;  // 00660BA2 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00660BA4 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 00660BA8 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x00660BAD);  // 00660BAA call [esi+0x04]
    c.esp = c.esp + 0x2Cu;  // 00660BAD add esp, 0x2C
    c.esi = Pop(c);  // 00660BB0 pop esi
    c.ecx = Pop(c);  // 00660BB1 pop ecx
    return Ret(c);  // 00660BB2 ret
}

// Scr_StartThread_ent_arrvec_TracerSweepAttributes_hash_PIANLUPO (00660BC0): calls the script interface's ScrIface_Alloc, AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_PIANLUPO_Ctor, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Scr_StartThread_ent_arrvec_TracerSweepAttributes_hash_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00660BC0 push 0xFFFFFFFF
    Push(c, 0x3586FBu);  // 00660BC2 push 0x3586FB
    c.eax = R32(c.fs_base);  // 00660BC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00660BCD push eax
    W32(c.fs_base, c.esp);  // 00660BCE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00660BD5 push ecx
    Push(c, 0x34u);  // 00660BD6 push 0x34
    CallAt(c, R32(0x922928u), 0x00660BDE);  // 00660BD8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00660BDE add esp, 0x04
    W32(c.esp, c.eax);  // 00660BE1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00660BE6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00660BEE jz 0x00660C12
        c.ecx = R32(c.esp + 0x34u);  // 00660BF0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 00660BF4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 00660BF8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 00660BF9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 00660BFD push edx
        Push(c, c.ecx);  // 00660BFE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 00660BFF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 00660C03 lea edx, [esp+0x34]
        Push(c, c.edx);  // 00660C07 push edx
        Push(c, c.ecx);  // 00660C08 push ecx
        c.ecx = c.eax;  // 00660C09 mov ecx, eax
        CallAt(c, 0x00660AB0, 0x00660C10);  // 00660C0B call 0x00660AB0
        goto loc_00660C14;  // 00660C10 jmp 0x00660C14
    }
    c.eax = 0u;  // 00660C12 xor eax, eax
loc_00660C14:
    c.edx = R32(c.esp + 0x14u);  // 00660C14 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 00660C18 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 00660C1C push edx
    c.edx = R32(c.esp + 0x20u);  // 00660C1D mov edx, [esp+0x20]
    Push(c, c.eax);  // 00660C21 push eax
    c.eax = R32(c.esp + 0x30u);  // 00660C22 mov eax, [esp+0x30]
    Push(c, c.eax);  // 00660C26 push eax
    c.eax = R32(c.esp + 0x24u);  // 00660C27 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 00660C2B push ecx
    Push(c, c.edx);  // 00660C2C push edx
    Push(c, c.eax);  // 00660C2D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00660C2E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x00660C3C);  // 00660C36 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00660C3C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00660C40 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00660C47 add esp, 0x28
    return Ret(c);  // 00660C4A ret
}

// BroLvl_pianlupo_StringArray_Delete (00660C50): (array*) when there is one: its strings released (0x11D640), its data and the array itself freed (0x2F5E10)
void BroLvl_pianlupo_StringArray_Delete(X86Context& c) {
    Push(c, c.ebx);  // 00660C50 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00660C51 mov ebx, [esp+0x08]
    if (c.ebx == 0) goto loc_00660C94;  // 00660C57 jz 0x00660C94
    Push(c, c.esi);  // 00660C59 push esi
    c.esi = R32(c.ebx);  // 00660C5A mov esi, [ebx]
    if (c.esi == 0) goto loc_00660C8A;  // 00660C5E jz 0x00660C8A
    c.eax = R32(c.ebx + 0x8u);  // 00660C60 mov eax, [ebx+0x08]
    Push(c, c.edi);  // 00660C63 push edi
    c.edi = c.esi + c.eax * 4;  // 00660C64 lea edi, [esi+eax*4]
    if (c.esi == c.edi) goto loc_00660C7E;  // 00660C69 jz 0x00660C7E
    goto loc_00660C70;  // 00660C6B jmp 0x00660C70
loc_00660C70:
    c.ecx = c.esi;  // 00660C70 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00660C77);  // 00660C72 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00660C77 add esi, 0x04
    if (c.esi != c.edi) goto loc_00660C70;  // 00660C7C jnz 0x00660C70
loc_00660C7E:
    c.ecx = R32(c.ebx);  // 00660C7E mov ecx, [ebx]
    Push(c, c.ecx);  // 00660C80 push ecx
    CallAt(c, 0x002F5E10, 0x00660C86);  // 00660C81 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00660C86 add esp, 0x04
    c.edi = Pop(c);  // 00660C89 pop edi
loc_00660C8A:
    Push(c, c.ebx);  // 00660C8A push ebx
    CallAt(c, 0x002F5E10, 0x00660C90);  // 00660C8B call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00660C90 add esp, 0x04
    c.esi = Pop(c);  // 00660C93 pop esi
loc_00660C94:
    c.ebx = Pop(c);  // 00660C94 pop ebx
    return Ret(c);  // 00660C95 ret
}

// BroLvl_pianlupo_StringArray_DeleteLoop (00660C6D): the loop and tail of BroLvl_pianlupo_StringArray_Delete (from 0x660C6D): strings esi..edi released, then [ebx] and ebx freed (0x2F5E10)
void BroLvl_pianlupo_StringArray_DeleteLoop(X86Context& c) {
    c.ecx = c.ecx;  // 00660C6D lea ecx, [ecx]
loc_00660C70:
    c.ecx = c.esi;  // 00660C70 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00660C77);  // 00660C72 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00660C77 add esi, 0x04
    if (c.esi != c.edi) goto loc_00660C70;  // 00660C7C jnz 0x00660C70
    c.ecx = R32(c.ebx);  // 00660C7E mov ecx, [ebx]
    Push(c, c.ecx);  // 00660C80 push ecx
    CallAt(c, 0x002F5E10, 0x00660C86);  // 00660C81 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00660C86 add esp, 0x04
    c.edi = Pop(c);  // 00660C89 pop edi
    Push(c, c.ebx);  // 00660C8A push ebx
    CallAt(c, 0x002F5E10, 0x00660C90);  // 00660C8B call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00660C90 add esp, 0x04
    c.esi = Pop(c);  // 00660C93 pop esi
    c.ebx = Pop(c);  // 00660C94 pop ebx
    return Ret(c);  // 00660C95 ret
}

// AeThreadFunctor7_ent_arrent_str_arr_i_i_i_PIANLUPO_Ctor (00660CA0): calls PtrVector_Assign_PROLOGUE_45C270 (2 times); in an SEH frame, its script strings released (ret 0x20)
void AeThreadFunctor7_ent_arrent_str_arr_i_i_i_PIANLUPO_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00660CA0 push 0xFFFFFFFF
    Push(c, 0x3587EEu);  // 00660CA2 push 0x3587EE
    c.eax = R32(c.fs_base);  // 00660CA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00660CAD push eax
    W32(c.fs_base, c.esp);  // 00660CAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00660CB5 push ecx
    Push(c, c.esi);  // 00660CB6 push esi
    c.esi = c.ecx;  // 00660CB7 mov esi, ecx
    Push(c, c.edi);  // 00660CB9 push edi
    W32(c.esp + 0x8u, c.esi);  // 00660CBA mov [esp+0x08], esi
    c.eax = R32(c.esp + 0x1Cu);  // 00660CBE mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 00660CC2 mov ecx, [esp+0x20]
    W32(c.esi + 0x4u, c.eax);  // 00660CC6 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x24u);  // 00660CC9 mov eax, [esp+0x24]
    W32(c.esi, 0x810958u);  // 00660CCD mov dword ptr [esi], 0x810958
    c.edx = R32(c.ecx);  // 00660CD3 mov edx, [ecx]
    c.edi = 0u;  // 00660CD5 xor edi, edi
    c.ecx = c.esi + 0xCu;  // 00660CD7 lea ecx, [esi+0x0C]
    W32(c.esi + 0x8u, c.edx);  // 00660CDA mov [esi+0x08], edx
    Push(c, c.eax);  // 00660CDD push eax
    W32(c.esp + 0x18u, c.edi);  // 00660CDE mov [esp+0x18], edi
    W32(c.ecx, c.edi);  // 00660CE2 mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 00660CE4 mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 00660CE7 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x00660CEF);  // 00660CEA call 0x0045C270
    c.ecx = R32(c.esp + 0x28u);  // 00660CEF mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 00660CF3 push ecx
    c.ecx = c.esi + 0x18u;  // 00660CF4 lea ecx, [esi+0x18]
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 00660CF7 mov byte ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00660D01);  // 00660CFC call 0x0011D5E0
    c.edx = R32(c.esp + 0x2Cu);  // 00660D01 mov edx, [esp+0x2C]
    c.ecx = c.esi + 0x1Cu;  // 00660D05 lea ecx, [esi+0x1C]
    Push(c, c.edx);  // 00660D08 push edx
    W8(c.esp + 0x18u, uint8_t(0x2u));  // 00660D09 mov byte ptr [esp+0x18], 0x02
    W32(c.ecx, c.edi);  // 00660D0E mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 00660D10 mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 00660D13 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x00660D1B);  // 00660D16 call 0x0045C270
    c.eax = R32(c.esp + 0x30u);  // 00660D1B mov eax, [esp+0x30]
    c.ecx = R32(c.eax);  // 00660D1F mov ecx, [eax]
    c.edx = R32(c.esp + 0x34u);  // 00660D21 mov edx, [esp+0x34]
    W32(c.esi + 0x28u, c.ecx);  // 00660D25 mov [esi+0x28], ecx
    c.eax = R32(c.edx);  // 00660D28 mov eax, [edx]
    c.ecx = R32(c.esp + 0x38u);  // 00660D2A mov ecx, [esp+0x38]
    W32(c.esi + 0x2Cu, c.eax);  // 00660D2E mov [esi+0x2C], eax
    c.edx = R32(c.ecx);  // 00660D31 mov edx, [ecx]
    c.ecx = R32(c.esp + 0xCu);  // 00660D33 mov ecx, [esp+0x0C]
    W32(c.esi + 0x30u, c.edx);  // 00660D37 mov [esi+0x30], edx
    c.edi = Pop(c);  // 00660D3A pop edi
    c.eax = c.esi;  // 00660D3B mov eax, esi
    c.esi = Pop(c);  // 00660D3D pop esi
    W32(c.fs_base, c.ecx);  // 00660D3E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00660D45 add esp, 0x10
    return Ret(c, 0x20);  // 00660D48 ret 0x20
}

// AeThreadFunctor7_ent_arrent_str_arr_i_i_i_PIANLUPO_Dtor (00660DE0): calls Scr_Free (2 times); in an SEH frame, its script strings released
void AeThreadFunctor7_ent_arrent_str_arr_i_i_i_PIANLUPO_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00660DE0 push 0xFFFFFFFF
    Push(c, 0x3587EEu);  // 00660DE2 push 0x3587EE
    c.eax = R32(c.fs_base);  // 00660DE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00660DED push eax
    W32(c.fs_base, c.esp);  // 00660DEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00660DF5 push ecx
    Push(c, c.esi);  // 00660DF6 push esi
    c.esi = c.ecx;  // 00660DF7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00660DF9 mov [esp+0x04], esi
    c.eax = R32(c.esi + 0x1Cu);  // 00660DFD mov eax, [esi+0x1C]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x2u);  // 00660E02 mov dword ptr [esp+0x10], 0x02
    if (ua != 0) {  // 00660E0A jz 0x00660E15
        Push(c, c.eax);  // 00660E0C push eax
        CallAt(c, 0x002F5E10, 0x00660E12);  // 00660E0D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00660E12 add esp, 0x04
    }
    c.ecx = c.esi + 0x18u;  // 00660E15 lea ecx, [esi+0x18]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 00660E18 mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x00660E22);  // 00660E1D call 0x0011D640
    c.eax = R32(c.esi + 0xCu);  // 00660E22 mov eax, [esi+0x0C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00660E27 mov byte ptr [esp+0x10], 0x00
    if (ua != 0) {  // 00660E2C jz 0x00660E37
        Push(c, c.eax);  // 00660E2E push eax
        CallAt(c, 0x002F5E10, 0x00660E34);  // 00660E2F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00660E34 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 00660E37 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 00660E3B mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 00660E41 pop esi
    W32(c.fs_base, c.ecx);  // 00660E42 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00660E49 add esp, 0x10
    return Ret(c);  // 00660E4C ret
}

// AeThreadFunctor7_ent_arrent_str_arr_i_i_i_PIANLUPO_Invoke (00660E50): calls PtrVector_Assign_PROLOGUE_45C270 (2 times), a call through [esi+0x04]; in an SEH frame, its script strings released
void AeThreadFunctor7_ent_arrent_str_arr_i_i_i_PIANLUPO_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00660E50 push 0xFFFFFFFF
    Push(c, 0x358830u);  // 00660E52 push 0x358830
    c.eax = R32(c.fs_base);  // 00660E57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00660E5D push eax
    W32(c.fs_base, c.esp);  // 00660E5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00660E65 sub esp, 0x0C
    Push(c, c.esi);  // 00660E68 push esi
    c.esi = c.ecx;  // 00660E69 mov esi, ecx
    c.eax = R32(c.esi + 0x30u);  // 00660E6B mov eax, [esi+0x30]
    c.ecx = R32(c.esi + 0x2Cu);  // 00660E6E mov ecx, [esi+0x2C]
    c.edx = R32(c.esi + 0x28u);  // 00660E71 mov edx, [esi+0x28]
    Push(c, c.edi);  // 00660E74 push edi
    Push(c, c.eax);  // 00660E75 push eax
    Push(c, c.ecx);  // 00660E76 push ecx
    Push(c, c.edx);  // 00660E77 push edx
    c.esp = c.esp - 0xCu;  // 00660E78 sub esp, 0x0C
    c.ecx = c.esp;  // 00660E7B mov ecx, esp
    c.edi = 0u;  // 00660E7D xor edi, edi
    c.eax = c.esi + 0x1Cu;  // 00660E7F lea eax, [esi+0x1C]
    W32(c.esp + 0x20u, c.esp);  // 00660E82 mov [esp+0x20], esp
    Push(c, c.eax);  // 00660E86 push eax
    W32(c.ecx, c.edi);  // 00660E87 mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 00660E89 mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 00660E8C mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x00660E94);  // 00660E8F call 0x0045C270
    Push(c, c.ecx);  // 00660E94 push ecx
    c.edx = c.esi + 0x18u;  // 00660E95 lea edx, [esi+0x18]
    c.ecx = c.esp;  // 00660E98 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00660E9A mov [esp+0x28], esp
    Push(c, c.edx);  // 00660E9E push edx
    W32(c.esp + 0x3Cu, c.edi);  // 00660E9F mov [esp+0x3C], edi
    CallAt(c, 0x0011D5E0, 0x00660EA8);  // 00660EA3 call 0x0011D5E0
    c.esp = c.esp - 0xCu;  // 00660EA8 sub esp, 0x0C
    c.ecx = c.esp;  // 00660EAB mov ecx, esp
    c.eax = c.esi + 0xCu;  // 00660EAD lea eax, [esi+0x0C]
    W32(c.esp + 0x38u, c.esp);  // 00660EB0 mov [esp+0x38], esp
    Push(c, c.eax);  // 00660EB4 push eax
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00660EB5 mov byte ptr [esp+0x48], 0x01
    W32(c.ecx, c.edi);  // 00660EBA mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 00660EBC mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 00660EBF mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x00660EC7);  // 00660EC2 call 0x0045C270
    Push(c, c.ecx);  // 00660EC7 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00660EC8 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 00660ECB mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00660ECD mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 00660ED1 mov [eax], ecx
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00660ED3 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x00660EDE);  // 00660EDB call [esi+0x04]
    c.ecx = R32(c.esp + 0x40u);  // 00660EDE mov ecx, [esp+0x40]
    c.esp = c.esp + 0x2Cu;  // 00660EE2 add esp, 0x2C
    c.edi = Pop(c);  // 00660EE5 pop edi
    W32(c.fs_base, c.ecx);  // 00660EE6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00660EED pop esi
    c.esp = c.esp + 0x18u;  // 00660EEE add esp, 0x18
    return Ret(c);  // 00660EF1 ret
}

// Scr_StartThread_ent_arrent_str_arr_i_i_i_PIANLUPO (00660F00): calls the script interface's ScrIface_Alloc, AeThreadFunctor7_ent_arrent_str_arr_i_i_i_PIANLUPO_Ctor, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Scr_StartThread_ent_arrent_str_arr_i_i_i_PIANLUPO(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00660F00 push 0xFFFFFFFF
    Push(c, 0x3586FBu);  // 00660F02 push 0x3586FB
    c.eax = R32(c.fs_base);  // 00660F07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00660F0D push eax
    W32(c.fs_base, c.esp);  // 00660F0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00660F15 push ecx
    Push(c, 0x34u);  // 00660F16 push 0x34
    CallAt(c, R32(0x922928u), 0x00660F1E);  // 00660F18 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00660F1E add esp, 0x04
    W32(c.esp, c.eax);  // 00660F21 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00660F26 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00660F2E jz 0x00660F61
        c.ecx = R32(c.esp + 0x40u);  // 00660F30 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x3Cu);  // 00660F34 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 00660F38 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 00660F39 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 00660F3D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 00660F3E mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 00660F42 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 00660F43 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 00660F47 push edx
        c.edx = R32(c.esp + 0x3Cu);  // 00660F48 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 00660F4C push ecx
        Push(c, c.edx);  // 00660F4D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 00660F4E mov edx, [esp+0x3C]
        c.ecx = c.esp + 0x40u;  // 00660F52 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 00660F56 push ecx
        Push(c, c.edx);  // 00660F57 push edx
        c.ecx = c.eax;  // 00660F58 mov ecx, eax
        CallAt(c, 0x00660CA0, 0x00660F5F);  // 00660F5A call 0x00660CA0
        goto loc_00660F63;  // 00660F5F jmp 0x00660F63
    }
    c.eax = 0u;  // 00660F61 xor eax, eax
loc_00660F63:
    c.ecx = R32(c.esp + 0x14u);  // 00660F63 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 00660F67 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 00660F6B push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00660F6C mov ecx, [esp+0x20]
    Push(c, c.eax);  // 00660F70 push eax
    c.eax = R32(c.esp + 0x28u);  // 00660F71 mov eax, [esp+0x28]
    Push(c, c.edx);  // 00660F75 push edx
    c.edx = R32(c.esp + 0x24u);  // 00660F76 mov edx, [esp+0x24]
    Push(c, c.eax);  // 00660F7A push eax
    Push(c, c.ecx);  // 00660F7B push ecx
    Push(c, c.edx);  // 00660F7C push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00660F7D mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x00660F8B);  // 00660F85 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00660F8B mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00660F8F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00660F96 add esp, 0x28
    return Ret(c);  // 00660F99 ret
}

// BroLvl_pianlupo_Level_Ctor (00661D60): calls util_wad_Level_Ctor_PROLOGUE, HashMap_Ctor_PROLOGUE_4, HashMap_Ctor_PROLOGUE; in an SEH frame, its script strings released
void BroLvl_pianlupo_Level_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00661D60 push 0xFFFFFFFF
    Push(c, 0x3588EEu);  // 00661D62 push 0x3588EE
    c.eax = R32(c.fs_base);  // 00661D67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00661D6D push eax
    W32(c.fs_base, c.esp);  // 00661D6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00661D75 sub esp, 0x08
    Push(c, c.esi);  // 00661D78 push esi
    c.esi = c.ecx;  // 00661D79 mov esi, ecx
    Push(c, c.edi);  // 00661D7B push edi
    W32(c.esp + 0xCu, c.esi);  // 00661D7C mov [esp+0x0C], esi
    CallAt(c, 0x00465BD0, 0x00661D85);  // 00661D80 call 0x00465BD0
    W32(c.esi, 0x8134A4u);  // 00661D85 mov dword ptr [esi], 0x8134A4
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00661D8B mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x840u, uint8_t((c.eax & 0xFF)));  // 00661D90 mov byte ptr [esi+0x840], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00661D96 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x848u, uint8_t((c.ecx & 0xFF)));  // 00661D9C mov byte ptr [esi+0x848], cl
    c.edx = R32(0x922EC0u);  // 00661DA2 mov edx, [0x00922EC0]
    W32(c.esi + 0x84Cu, c.edx);  // 00661DA8 mov [esi+0x84C], edx
    c.eax = R32(0x922EC0u);  // 00661DAE mov eax, [0x00922EC0]
    W32(c.esi + 0x850u, c.eax);  // 00661DB3 mov [esi+0x850], eax
    c.edi = 0u;  // 00661DB9 xor edi, edi
    W32(c.esi + 0x854u, c.edi);  // 00661DBB mov [esi+0x854], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00661DC1 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x858u, uint8_t((c.ecx & 0xFF)));  // 00661DC7 mov byte ptr [esi+0x858], cl
    c.edx = R32(0x922EC0u);  // 00661DCD mov edx, [0x00922EC0]
    W32(c.esi + 0x85Cu, c.edx);  // 00661DD3 mov [esi+0x85C], edx
    c.eax = R32(0x922EC0u);  // 00661DD9 mov eax, [0x00922EC0]
    W32(c.esi + 0x860u, c.eax);  // 00661DDE mov [esi+0x860], eax
    c.ecx = R32(0x922EC0u);  // 00661DE4 mov ecx, [0x00922EC0]
    W32(c.esi + 0x864u, c.ecx);  // 00661DEA mov [esi+0x864], ecx
    W32(c.esi + 0x868u, c.edi);  // 00661DF0 mov [esi+0x868], edi
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00661DF6 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x86Cu, uint8_t((c.edx & 0xFF)));  // 00661DFC mov byte ptr [esi+0x86C], dl
    c.eax = R32(0x922EC0u);  // 00661E02 mov eax, [0x00922EC0]
    W32(c.esi + 0x870u, c.eax);  // 00661E07 mov [esi+0x870], eax
    W32(c.esp + 0x18u, c.edi);  // 00661E0D mov [esp+0x18], edi
    W32(c.esi + 0x874u, c.edi);  // 00661E11 mov [esi+0x874], edi
    W32(c.esi + 0x878u, c.edi);  // 00661E17 mov [esi+0x878], edi
    W32(c.esi + 0x87Cu, c.edi);  // 00661E1D mov [esi+0x87C], edi
    W32(c.esi + 0x880u, c.edi);  // 00661E23 mov [esi+0x880], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00661E29 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x884u, uint8_t((c.ecx & 0xFF)));  // 00661E2F mov byte ptr [esi+0x884], cl
    Push(c, c.edi);  // 00661E35 push edi
    c.ecx = c.esi + 0x88Cu;  // 00661E36 lea ecx, [esi+0x88C]
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00661E3C mov byte ptr [esp+0x1C], 0x01
    W32(c.esi + 0x888u, c.edi);  // 00661E41 mov [esi+0x888], edi
    CallAt(c, 0x0011D5D0, 0x00661E4C);  // 00661E47 call 0x0011D5D0
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00661E4C mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x890u, uint8_t((c.edx & 0xFF)));  // 00661E52 mov byte ptr [esi+0x890], dl
    W32(c.esi + 0x894u, c.edi);  // 00661E58 mov [esi+0x894], edi
    W32(c.esi + 0x898u, c.edi);  // 00661E5E mov [esi+0x898], edi
    W32(c.esi + 0x89Cu, c.edi);  // 00661E64 mov [esi+0x89C], edi
    W32(c.esi + 0x8A0u, c.edi);  // 00661E6A mov [esi+0x8A0], edi
    W32(c.esi + 0x8A4u, c.edi);  // 00661E70 mov [esi+0x8A4], edi
    W32(c.esi + 0x8A8u, c.edi);  // 00661E76 mov [esi+0x8A8], edi
    W32(c.esi + 0x8ACu, c.edi);  // 00661E7C mov [esi+0x8AC], edi
    W32(c.esi + 0x8B0u, c.edi);  // 00661E82 mov [esi+0x8B0], edi
    W32(c.esi + 0x8B4u, c.edi);  // 00661E88 mov [esi+0x8B4], edi
    W32(c.esi + 0x8B8u, c.edi);  // 00661E8E mov [esi+0x8B8], edi
    c.eax = R32(0x922EC0u);  // 00661E94 mov eax, [0x00922EC0]
    c.edx = c.esp + 0xBu;  // 00661E99 lea edx, [esp+0x0B]
    W32(c.esi + 0x8BCu, c.eax);  // 00661E9D mov [esi+0x8BC], eax
    Push(c, c.edx);  // 00661EA3 push edx
    c.eax = c.esp + 0xFu;  // 00661EA4 lea eax, [esp+0x0F]
    c.ecx = c.esi + 0x8C0u;  // 00661EA8 lea ecx, [esi+0x8C0]
    Push(c, c.eax);  // 00661EAE push eax
    W8(c.esp + 0x20u, uint8_t(0x4u));  // 00661EAF mov byte ptr [esp+0x20], 0x04
    CallAt(c, 0x0045FA30, 0x00661EB9);  // 00661EB4 call 0x0045FA30
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00661EB9 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8E8u, uint8_t((c.ecx & 0xFF)));  // 00661EBF mov byte ptr [esi+0x8E8], cl
    c.edx = R32(0x922EC0u);  // 00661EC5 mov edx, [0x00922EC0]
    W32(c.esi + 0x8ECu, c.edx);  // 00661ECB mov [esi+0x8EC], edx
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00661ED1 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x8F0u, uint8_t((c.eax & 0xFF)));  // 00661ED6 mov byte ptr [esi+0x8F0], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00661EDC mov cl, byte ptr [0x00922ED0]
    c.edx = c.esp + 0xBu;  // 00661EE2 lea edx, [esp+0x0B]
    Push(c, c.edx);  // 00661EE6 push edx
    c.eax = c.esp + 0xFu;  // 00661EE7 lea eax, [esp+0x0F]
    W8(c.esp + 0x1Cu, uint8_t(0x5u));  // 00661EEB mov byte ptr [esp+0x1C], 0x05
    W8(c.esi + 0x8F1u, uint8_t((c.ecx & 0xFF)));  // 00661EF0 mov byte ptr [esi+0x8F1], cl
    Push(c, c.eax);  // 00661EF6 push eax
    c.ecx = c.esi + 0x8F4u;  // 00661EF7 lea ecx, [esi+0x8F4]
    CallAt(c, 0x0045F8B0, 0x00661F02);  // 00661EFD call 0x0045F8B0
    c.ecx = R32(0x922EC0u);  // 00661F02 mov ecx, [0x00922EC0]
    W32(c.esi + 0x91Cu, c.ecx);  // 00661F08 mov [esi+0x91C], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00661F0E mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x920u, uint8_t((c.edx & 0xFF)));  // 00661F14 mov byte ptr [esi+0x920], dl
    W32(c.esi + 0x924u, c.edi);  // 00661F1A mov [esi+0x924], edi
    W32(c.esi + 0x928u, c.edi);  // 00661F20 mov [esi+0x928], edi
    W32(c.esi + 0x92Cu, c.edi);  // 00661F26 mov [esi+0x92C], edi
    c.eax = R32(0x922EC0u);  // 00661F2C mov eax, [0x00922EC0]
    W32(c.esi + 0x930u, c.eax);  // 00661F31 mov [esi+0x930], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00661F37 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x934u, uint8_t((c.ecx & 0xFF)));  // 00661F3D mov byte ptr [esi+0x934], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00661F43 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x935u, uint8_t((c.edx & 0xFF)));  // 00661F49 mov byte ptr [esi+0x935], dl
    c.eax = R32(0x922EC0u);  // 00661F4F mov eax, [0x00922EC0]
    W32(c.esi + 0x938u, c.eax);  // 00661F54 mov [esi+0x938], eax
    c.ecx = R32(0x922EC0u);  // 00661F5A mov ecx, [0x00922EC0]
    W32(c.esi + 0x93Cu, c.ecx);  // 00661F60 mov [esi+0x93C], ecx
    c.edx = R32(0x922EC0u);  // 00661F66 mov edx, [0x00922EC0]
    W32(c.esi + 0x940u, c.edx);  // 00661F6C mov [esi+0x940], edx
    c.eax = R32(0x922EC0u);  // 00661F72 mov eax, [0x00922EC0]
    W32(c.esi + 0x944u, c.eax);  // 00661F77 mov [esi+0x944], eax
    W32(c.esi + 0x948u, c.edi);  // 00661F7D mov [esi+0x948], edi
    c.ecx = R32(0x922EC0u);  // 00661F83 mov ecx, [0x00922EC0]
    W32(c.esi + 0x94Cu, c.ecx);  // 00661F89 mov [esi+0x94C], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00661F8F mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x950u, uint8_t((c.edx & 0xFF)));  // 00661F95 mov byte ptr [esi+0x950], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00661F9B mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x951u, uint8_t((c.eax & 0xFF)));  // 00661FA0 mov byte ptr [esi+0x951], al
    c.ecx = R32(0x922EC0u);  // 00661FA6 mov ecx, [0x00922EC0]
    W32(c.esi + 0x954u, c.ecx);  // 00661FAC mov [esi+0x954], ecx
    W32(c.esi + 0x958u, c.edi);  // 00661FB2 mov [esi+0x958], edi
    W32(c.esi + 0x95Cu, c.edi);  // 00661FB8 mov [esi+0x95C], edi
    W32(c.esi + 0x960u, c.edi);  // 00661FBE mov [esi+0x960], edi
    W32(c.esi + 0x964u, c.edi);  // 00661FC4 mov [esi+0x964], edi
    W32(c.esi + 0x968u, c.edi);  // 00661FCA mov [esi+0x968], edi
    W32(c.esi + 0x96Cu, c.edi);  // 00661FD0 mov [esi+0x96C], edi
    W32(c.esi + 0x970u, c.edi);  // 00661FD6 mov [esi+0x970], edi
    c.edx = R32(0x922EC0u);  // 00661FDC mov edx, [0x00922EC0]
    W32(c.esi + 0x974u, c.edx);  // 00661FE2 mov [esi+0x974], edx
    W32(c.esi + 0x978u, c.edi);  // 00661FE8 mov [esi+0x978], edi
    W32(c.esi + 0x97Cu, c.edi);  // 00661FEE mov [esi+0x97C], edi
    W32(c.esi + 0x980u, c.edi);  // 00661FF4 mov [esi+0x980], edi
    W32(c.esi + 0x984u, c.edi);  // 00661FFA mov [esi+0x984], edi
    W32(c.esi + 0x988u, c.edi);  // 00662000 mov [esi+0x988], edi
    W32(c.esi + 0x98Cu, c.edi);  // 00662006 mov [esi+0x98C], edi
    W32(c.esi + 0x990u, c.edi);  // 0066200C mov [esi+0x990], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00662012 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x994u, uint8_t((c.eax & 0xFF)));  // 00662017 mov byte ptr [esi+0x994], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0066201D mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x995u, uint8_t((c.ecx & 0xFF)));  // 00662023 mov byte ptr [esi+0x995], cl
    c.edx = R32(0x922EC0u);  // 00662029 mov edx, [0x00922EC0]
    W32(c.esi + 0x998u, c.edx);  // 0066202F mov [esi+0x998], edx
    c.eax = R32(0x922EC0u);  // 00662035 mov eax, [0x00922EC0]
    W32(c.esi + 0x99Cu, c.eax);  // 0066203A mov [esi+0x99C], eax
    W32(c.esi + 0x9A0u, c.edi);  // 00662040 mov [esi+0x9A0], edi
    W32(c.esi + 0x9A4u, 0xFFFFFFFFu);  // 00662046 mov dword ptr [esi+0x9A4], 0xFFFFFFFF
    c.ecx = R32(0x922EC0u);  // 00662050 mov ecx, [0x00922EC0]
    W32(c.esi + 0x9A8u, c.ecx);  // 00662056 mov [esi+0x9A8], ecx
    c.edx = R32(0x922EC0u);  // 0066205C mov edx, [0x00922EC0]
    W32(c.esi + 0x9ACu, c.edx);  // 00662062 mov [esi+0x9AC], edx
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00662068 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x9B0u, uint8_t((c.eax & 0xFF)));  // 0066206D mov byte ptr [esi+0x9B0], al
    c.ecx = R32(0x922EC0u);  // 00662073 mov ecx, [0x00922EC0]
    W32(c.esi + 0x9B4u, c.ecx);  // 00662079 mov [esi+0x9B4], ecx
    c.ecx = R32(c.esp + 0x10u);  // 0066207F mov ecx, [esp+0x10]
    W32(c.esi + 0x9B8u, c.edi);  // 00662083 mov [esi+0x9B8], edi
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00662089 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x9BCu, uint8_t((c.edx & 0xFF)));  // 0066208F mov byte ptr [esi+0x9BC], dl
    c.edi = Pop(c);  // 00662095 pop edi
    c.eax = c.esi;  // 00662096 mov eax, esi
    c.esi = Pop(c);  // 00662098 pop esi
    W32(c.fs_base, c.ecx);  // 00662099 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 006620A0 add esp, 0x14
    return Ret(c);  // 006620A3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00605AE0) { decomp::BroLvl_pianlupo_TigerDeath(ctx); }
DECOMP_FUNC(00606620) { decomp::BroLvl_pianlupo_InitDebugCvars(ctx); }
DECOMP_FUNC(00606840) { decomp::BroLvl_pianlupo_PlaySoundWithNotify(ctx); }
DECOMP_FUNC(006068A0) { decomp::BroLvl_pianlupo_PlaneFallWithFireTrail(ctx); }
DECOMP_FUNC(00606FF0) { decomp::BroLvl_pianlupo_AttachM1ToRightHand(ctx); }
DECOMP_FUNC(006070B0) { decomp::BroLvl_pianlupo_DetachM1FromRightHand(ctx); }
DECOMP_FUNC(00607600) { decomp::BroLvl_pianlupo_PlayerSwitchToSlotWeapon(ctx); }
DECOMP_FUNC(00607690) { decomp::BroLvl_pianlupo_PlayerTakeAllWeaponsAndNotify(ctx); }
DECOMP_FUNC(00607DD0) { decomp::Bro_pianlupo__CheckPoint_0(ctx); }
DECOMP_FUNC(00607E50) { decomp::Bro_pianlupo__CheckPoint_1(ctx); }
DECOMP_FUNC(00607ED0) { decomp::Bro_pianlupo__CheckPoint_3(ctx); }
DECOMP_FUNC(00607F50) { decomp::Bro_pianlupo__CheckPoint_5(ctx); }
DECOMP_FUNC(00607FD0) { decomp::Bro_pianlupo__CheckPoint_7(ctx); }
DECOMP_FUNC(00608050) { decomp::Bro_pianlupo__CheckPoint_10(ctx); }
DECOMP_FUNC(006080D0) { decomp::Bro_pianlupo__CheckPoint_11(ctx); }
DECOMP_FUNC(00608150) { decomp::Bro_pianlupo__CheckPoint_12(ctx); }
DECOMP_FUNC(00608570) { decomp::BroLvl_pianlupo_Vec3SquareComponents(ctx); }
DECOMP_FUNC(006088A0) { decomp::BroLvl_pianlupo_SetGoalNodeByTargetname(ctx); }
DECOMP_FUNC(00608940) { decomp::BroLvl_pianlupo_MoveFriendlyChainTrigger(ctx); }
DECOMP_FUNC(00608A40) { decomp::BroLvl_pianlupo_ActorSetFloat82cFromInt(ctx); }
DECOMP_FUNC(00608A60) { decomp::BroLvl_pianlupo_GiveDefaultWeapons(ctx); }
DECOMP_FUNC(00608BA0) { decomp::BroLvl_pianlupo_RandomlyNegateInt(ctx); }
DECOMP_FUNC(00608BD0) { decomp::BroLvl_pianlupo_RandomlyNegateFloat(ctx); }
DECOMP_FUNC(00608C10) { decomp::BroLvl_pianlupo_SpawnOriginSoundOnPlayer(ctx); }
DECOMP_FUNC(00608CF0) { decomp::BroLvl_pianlupo_FreeLevelSound(ctx); }
DECOMP_FUNC(00608D40) { decomp::BroLvl_pianlupo_ZoneClearLevelField(ctx); }
DECOMP_FUNC(006096B0) { decomp::LevelScript_pianlupo_AnimHandles_pianlupo_shooting_drones(ctx); }
DECOMP_FUNC(00609CD0) { decomp::LevelScript_pianlupo_AnimHandle_GetSet(ctx); }
DECOMP_FUNC(00609E80) { decomp::LevelScript_pianlupo_AnimHandle_Lookup(ctx); }
DECOMP_FUNC(0060A010) { decomp::BroLvl_pianlupo_IsLevelAnimTreeName(ctx); }
DECOMP_FUNC(0060B710) { decomp::BroLvl_pianlupo_PlayerSetGoalEntities(ctx); }
DECOMP_FUNC(0060B760) { decomp::BroLvl_pianlupo_ActorDeathSetup(ctx); }
DECOMP_FUNC(0060C5B0) { decomp::BroLvl_pianlupo_Ev3GateFailsafeCheck(ctx); }
DECOMP_FUNC(0060D210) { decomp::BroLvl_pianlupo_StopTwoSounds(ctx); }
DECOMP_FUNC(0060D4F0) { decomp::Bro_pianlupo__event4_wall_up(ctx); }
DECOMP_FUNC(0060D760) { decomp::BroLvl_pianlupo_OrchardTrees(ctx); }
DECOMP_FUNC(0060F3B0) { decomp::BroLvl_pianlupo_Ev5MoveMgTarget(ctx); }
DECOMP_FUNC(006106D0) { decomp::Bro_pianlupo__event6_tree_fall(ctx); }
DECOMP_FUNC(00611510) { decomp::BroLvl_pianlupo_SetSquadFlag30(ctx); }
DECOMP_FUNC(006115C0) { decomp::BroLvl_pianlupo_SetSquadFlag30B(ctx); }
DECOMP_FUNC(00611670) { decomp::BroLvl_pianlupo_LocationalTraceSurface(ctx); }
DECOMP_FUNC(00611B70) { decomp::BroLvl_pianlupo_SetSquadActorInts(ctx); }
DECOMP_FUNC(00611C50) { decomp::BroLvl_pianlupo_SetSquadActorIntsB(ctx); }
DECOMP_FUNC(00612000) { decomp::BroLvl_pianlupo_DestroyLevelHud(ctx); }
DECOMP_FUNC(006120D0) { decomp::BroLvl_pianlupo_DeleteEvent9Kkt(ctx); }
DECOMP_FUNC(00612390) { decomp::ScrField_hc17829fb_IsDefined_PIANLUPO(ctx); }
DECOMP_FUNC(00613110) { decomp::BroLvl_pianlupo_DeleteLevelEnts(ctx); }
DECOMP_FUNC(006145B0) { decomp::Bro_pianlupo__event6_end_mortar_line(ctx); }
DECOMP_FUNC(00618F70) { decomp::Bro_pianlupo__event5_dia_29(ctx); }
DECOMP_FUNC(0061BD7D) { decomp::BroLvl_pianlupo_SetGoalPosLoopTail(ctx); }
DECOMP_FUNC(0061CFA0) { decomp::Bro_pianlupo__event3_gate_closer1(ctx); }
DECOMP_FUNC(0061EBC0) { decomp::Bro_pianlupo__event3_begin(ctx); }
DECOMP_FUNC(0061F413) { decomp::BroLvl_pianlupo_Ev4BridgeSpawnersGoal(ctx); }
DECOMP_FUNC(0061F600) { decomp::Bro_pianlupo__event4_player_attacks_convoy(ctx); }
DECOMP_FUNC(0061F8C0) { decomp::BroLvl_pianlupo_AxisStopUseTurret(ctx); }
DECOMP_FUNC(0061F93D) { decomp::BroLvl_pianlupo_AxisStopUseTurretLoop(ctx); }
DECOMP_FUNC(00620090) { decomp::Bro_pianlupo__event5_ruins_end(ctx); }
DECOMP_FUNC(00620660) { decomp::BroLvl_pianlupo_AxisDamageAll(ctx); }
DECOMP_FUNC(006206DD) { decomp::BroLvl_pianlupo_AxisDamageAllLoop(ctx); }
DECOMP_FUNC(00620EA0) { decomp::Bro_pianlupo__event5_medic_trig(ctx); }
DECOMP_FUNC(00621460) { decomp::BroLvl_pianlupo_Ev6IgcPointThreads(ctx); }
DECOMP_FUNC(00621B80) { decomp::BroLvl_pianlupo_Ev8WallDamageTriggers(ctx); }
DECOMP_FUNC(00622CC0) { decomp::BroLvl_pianlupo_AxisDamageByHealth(ctx); }
DECOMP_FUNC(00622D3D) { decomp::BroLvl_pianlupo_AxisDamageByHealthLoop(ctx); }
DECOMP_FUNC(00622E20) { decomp::BroLvl_pianlupo_Ev8TankArtyNodes(ctx); }
DECOMP_FUNC(006253C0) { decomp::BroLvl_pianlupo_SetupEvent5Dia03(ctx); }
DECOMP_FUNC(00625550) { decomp::Bro_pianlupo__event5_dia_06(ctx); }
DECOMP_FUNC(006261B0) { decomp::BroLvl_pianlupo_FinalDeathOrgTargets(ctx); }
DECOMP_FUNC(00626310) { decomp::BroLvl_pianlupo_AliveSetGoalEntityLoop(ctx); }
DECOMP_FUNC(006263DA) { decomp::BroLvl_pianlupo_AliveActorIntLoop(ctx); }
DECOMP_FUNC(006266A0) { decomp::BroLvl_pianlupo_ActorSetFloat82cLoop(ctx); }
DECOMP_FUNC(00626B90) { decomp::BroLvl_pianlupo_CopyEntArrays(ctx); }
DECOMP_FUNC(00626FE0) { decomp::BroLvl_pianlupo_PushLevelDefaultsTail(ctx); }
DECOMP_FUNC(00627A50) { decomp::BroLvl_pianlupo_FindAndLoadZone(ctx); }
DECOMP_FUNC(0062E0E0) { decomp::BroLvl_pianlupo_VehicleDeathOverride(ctx); }
DECOMP_FUNC(00632A70) { decomp::BroLvl_pianlupo_Ev6TankFarThreads(ctx); }
DECOMP_FUNC(00632BA0) { decomp::BroLvl_pianlupo_Ev6RegularMortarsThread(ctx); }
DECOMP_FUNC(00632D60) { decomp::BroLvl_pianlupo_Event8BunkerTriggers(ctx); }
DECOMP_FUNC(00633130) { decomp::BroLvl_pianlupo_ShootingDroneTriggerThreads(ctx); }
DECOMP_FUNC(00633830) { decomp::BroLvl_pianlupo_StukaFlybys(ctx); }
DECOMP_FUNC(00636DF0) { decomp::Bro_pianlupo__event8_init(ctx); }
DECOMP_FUNC(006410B0) { decomp::Bro_pianlupo__event5_tank_event(ctx); }
DECOMP_FUNC(00641320) { decomp::Bro_pianlupo__event6b_spawn_tanks_real(ctx); }
DECOMP_FUNC(006423B0) { decomp::Bro_pianlupo__event6b_spawn_tanks(ctx); }
DECOMP_FUNC(00642B90) { decomp::BroLvl_pianlupo_ShowFireUseHints(ctx); }
DECOMP_FUNC(00643240) { decomp::BroLvl_pianlupo_TracerSweeps(ctx); }
DECOMP_FUNC(00643BB0) { decomp::BroLvl_pianlupo_FlakBurstThreads(ctx); }
DECOMP_FUNC(00643D30) { decomp::BroLvl_pianlupo_Event1FlakPuffs(ctx); }
DECOMP_FUNC(00644400) { decomp::BroLvl_pianlupo_Ev5FlakPuffThreads(ctx); }
DECOMP_FUNC(00644640) { decomp::BroLvl_pianlupo_Event5FlakPuffs(ctx); }
DECOMP_FUNC(0064B1F0) { decomp::Bro_pianlupo__event3_wave2_end(ctx); }
DECOMP_FUNC(0064ED50) { decomp::BroLvl_pianlupo_Ev8Bunkers(ctx); }
DECOMP_FUNC(006515A0) { decomp::BroLvl_pianlupo_RegisterAnimSetA(ctx); }
DECOMP_FUNC(00651F00) { decomp::BroLvl_pianlupo_RegisterAnimSetB(ctx); }
DECOMP_FUNC(00652180) { decomp::BroLvl_pianlupo_RegisterWillyjeepAnims(ctx); }
DECOMP_FUNC(00652AE0) { decomp::BroLvl_pianlupo_RegisterSbmsAnims(ctx); }
DECOMP_FUNC(006530D0) { decomp::BroLvl_pianlupo_RegisterQuad50Anims(ctx); }
DECOMP_FUNC(006532E0) { decomp::BroLvl_pianlupo_RegisterEv6IdlerAnims(ctx); }
DECOMP_FUNC(0065A030) { decomp::BroLvl_pianlupo_RegisterAllAnims(ctx); }
DECOMP_FUNC(0065C520) { decomp::BroLvl_pianlupo_StartFromCheckpointCvar(ctx); }
DECOMP_FUNC(0065F540) { decomp::LevelScript_pianlupo_Main(ctx); }
DECOMP_FUNC(0065FC30) { decomp::AeThreadFunctor4_ent_ent_str_str_PIANLUPO_Ctor(ctx); }
DECOMP_FUNC(0065FCB0) { decomp::AeThreadFunctor4_ent_ent_str_str_PIANLUPO_Invoke(ctx); }
DECOMP_FUNC(0065FD30) { decomp::AeThreadFunctor7_ent_str_i_i_str_f_Function_PIANLUPO_Ctor(ctx); }
DECOMP_FUNC(0065FDD0) { decomp::AeThreadFunctor7_ent_str_i_i_str_f_Function_PIANLUPO_Invoke(ctx); }
DECOMP_FUNC(0065FE50) { decomp::AeThreadFunctor4_ent_str_f_str_PIANLUPO_Ctor(ctx); }
DECOMP_FUNC(0065FED0) { decomp::AeThreadFunctor4_ent_str_f_str_PIANLUPO_Invoke(ctx); }
DECOMP_FUNC(0065FF70) { decomp::AeThreadFunctor3_ent_b_ent_Invoke_PIANLUPO(ctx); }
DECOMP_FUNC(0065FF90) { decomp::AeThreadFunctor4_ent_ent_ent_i_Invoke_PIANLUPO(ctx); }
DECOMP_FUNC(0065FFC0) { decomp::AeThreadFunctor10_ent_hash_vec_i_i_f_f_f_f_hash_PIANLUPO_Ctor(ctx); }
DECOMP_FUNC(00660040) { decomp::AeThreadFunctor10_ent_hash_vec_i_i_f_f_f_f_hash_Invoke_PIANLUPO(ctx); }
DECOMP_FUNC(00660065) { decomp::AeThreadFunctor10_ent_hash_vec_i_i_f_f_f_f_hash_InvokeTail_PIANLUPO(ctx); }
DECOMP_FUNC(00660510) { decomp::Scr_StartThread_ent_hash_vec_i_i_f_f_f_f_hash_PIANLUPO(ctx); }
DECOMP_FUNC(00660590) { decomp::BroLvl_pianlupo_SendGameMessageBold(ctx); }
DECOMP_FUNC(00660780) { decomp::AeThreadFunctor4_ent_ent_str_str_PIANLUPO_Dtor(ctx); }
DECOMP_FUNC(006607F0) { decomp::AeThreadFunctor7_ent_str_i_i_str_f_Function_PIANLUPO_Dtor(ctx); }
DECOMP_FUNC(00660860) { decomp::AeThreadFunctor4_ent_str_f_str_PIANLUPO_Dtor(ctx); }
DECOMP_FUNC(00660AB0) { decomp::AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_PIANLUPO_Ctor(ctx); }
DECOMP_FUNC(00660B50) { decomp::AeThreadFunctor4_ent_arrvec_TracerSweepAttributes_hash_Invoke_PIANLUPO(ctx); }
DECOMP_FUNC(00660BC0) { decomp::Scr_StartThread_ent_arrvec_TracerSweepAttributes_hash_PIANLUPO(ctx); }
DECOMP_FUNC(00660C50) { decomp::BroLvl_pianlupo_StringArray_Delete(ctx); }
DECOMP_FUNC(00660C6D) { decomp::BroLvl_pianlupo_StringArray_DeleteLoop(ctx); }
DECOMP_FUNC(00660CA0) { decomp::AeThreadFunctor7_ent_arrent_str_arr_i_i_i_PIANLUPO_Ctor(ctx); }
DECOMP_FUNC(00660DE0) { decomp::AeThreadFunctor7_ent_arrent_str_arr_i_i_i_PIANLUPO_Dtor(ctx); }
DECOMP_FUNC(00660E50) { decomp::AeThreadFunctor7_ent_arrent_str_arr_i_i_i_PIANLUPO_Invoke(ctx); }
DECOMP_FUNC(00660F00) { decomp::Scr_StartThread_ent_arrent_str_arr_i_i_i_PIANLUPO(ctx); }
DECOMP_FUNC(00661D60) { decomp::BroLvl_pianlupo_Level_Ctor(ctx); }
