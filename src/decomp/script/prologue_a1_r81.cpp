// script / PROLOGUE mission section, agent 1 round 81: prologue level script functions (one per code shape; the functions of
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

// BroLvl_prologue_WaitFramesLoop_41F4A0 (0041F4A0): a piece of FUN_0041f3a0 (+0x100); the texts Bip01 Helmet; calls Scr_WaitFrames, ScriptString_FromText, ScriptString_Release, BroScr_LerpPlayerAngles_2; the script interface's 0x9221A4, 0x922188, 0x92261C, 0x922B20, 0x922284, 0x922230; a loop; an SEH frame
void BroLvl_prologue_WaitFramesLoop_41F4A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0041F4A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0041F4A6 push 0xFFFFFFFF
    Push(c, 0x33B484u);  // 0041F4A8 push 0x33B484
    Push(c, c.eax);  // 0041F4AD push eax
    c.eax = R32(0x921CBCu);  // 0041F4AE mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 0041F4B3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x88u;  // 0041F4BA sub esp, 0x88
    Push(c, c.esi);  // 0041F4C0 push esi
    c.esi = 0u;  // 0041F4C1 xor esi, esi
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 0041F4C5 push edi
    if (ua != ub) {  // 0041F4C6 jz 0x0041F4CD
        c.eax = c.eax + 0x4u;  // 0041F4C8 add eax, 0x04
        goto loc_0041F4CF;  // 0041F4CB jmp 0x0041F4CF
    }
    c.eax = 0u;  // 0041F4CD xor eax, eax
loc_0041F4CF:
    c.eax = R32(c.eax);  // 0041F4CF mov eax, [eax]
    Push(c, 0x6B57AFD4u);  // 0041F4D1 push 0x6B57AFD4
    Push(c, c.eax);  // 0041F4D6 push eax
    CallAt(c, R32(0x9221A4u), 0x0041F4DD);  // 0041F4D7 call [0x009221A4]
    Push(c, 0x2u);  // 0041F4DD push 0x02
    CallAt(c, 0x0011E540, 0x0041F4E4);  // 0041F4DF call 0x0011E540
    c.eax = R32(0x921CBCu);  // 0041F4E4 mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 0041F4E9 add esp, 0x0C
    if (c.eax != c.esi) {  // 0041F4EE jz 0x0041F4F5
        c.eax = c.eax + 0x4u;  // 0041F4F0 add eax, 0x04
        goto loc_0041F4F7;  // 0041F4F3 jmp 0x0041F4F7
    }
    c.eax = 0u;  // 0041F4F5 xor eax, eax
loc_0041F4F7:
    c.eax = R32(c.eax);  // 0041F4F7 mov eax, [eax]
    Push(c, 0x6B57AFD4u);  // 0041F4F9 push 0x6B57AFD4
    Push(c, c.eax);  // 0041F4FE push eax
    CallAt(c, R32(0x922188u), 0x0041F505);  // 0041F4FF call [0x00922188]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xBCu)));  // 0041F505 mov al, byte ptr [esp+0xBC]
    c.esp = c.esp + 0x8u;  // 0041F50C add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0041F511 jz 0x0041F562
        LoadSS(c, 0, R32(0x83EBA8u));  // 0041F513 movss xmm0, dword ptr [0x0083EBA8]
        c.edx = R32(c.esp + 0xA8u);  // 0041F51B mov edx, [esp+0xA8]
        Push(c, c.ecx);  // 0041F522 push ecx
        c.eax = c.esp;  // 0041F523 mov eax, esp
        W8(c.eax, uint8_t(0x0u));  // 0041F525 mov byte ptr [eax], 0x00
        W32(c.esp + 0xCu, c.esp);  // 0041F528 mov [esp+0x0C], esp
        Push(c, c.ecx);  // 0041F52C push ecx
        c.ecx = R32(c.esp + 0xACu);  // 0041F52D mov ecx, [esp+0xAC]
        c.eax = c.esp;  // 0041F534 mov eax, esp
        W32(c.eax, c.xmm[0].u[0]);  // 0041F536 movss [eax], xmm0
        W32(c.esp + 0x10u, c.esp);  // 0041F53A mov [esp+0x10], esp
        c.esp = c.esp - 0xCu;  // 0041F53E sub esp, 0x0C
        c.eax = c.esp;  // 0041F541 mov eax, esp
        W32(c.eax, c.ecx);  // 0041F543 mov [eax], ecx
        c.ecx = R32(c.esp + 0xC0u);  // 0041F545 mov ecx, [esp+0xC0]
        W32(c.eax + 0x4u, c.edx);  // 0041F54C mov [eax+0x04], edx
        c.edx = R32(0x921CD0u);  // 0041F54F mov edx, [0x00921CD0]
        Push(c, c.ecx);  // 0041F555 push ecx
        W32(c.eax + 0x8u, c.ecx);  // 0041F556 mov [eax+0x08], ecx
        c.eax = c.esp;  // 0041F559 mov eax, esp
        W32(c.eax, c.edx);  // 0041F55B mov [eax], edx
        goto loc_0041F6FC;  // 0041F55D jmp 0x0041F6FC
    }
    Push(c, 0x7F512Cu);  // 0041F562 push 0x7F512C
    c.ecx = c.esp + 0x28u;  // 0041F567 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0041F570);  // 0041F56B call 0x0011EB50
    c.eax = R32(0x921CBCu);  // 0041F570 mov eax, [0x00921CBC]
    LoadSS(c, 0, R32(0x922EB8u));  // 0041F575 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x848u);  // 0041F57D mov eax, [eax+0x848]
    c.ecx = c.esp + 0x24u;  // 0041F583 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0041F587 push ecx
    c.edx = c.esp + 0x1Cu;  // 0041F588 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0041F58C push edx
    Push(c, c.eax);  // 0041F58D push eax
    W32(c.esp + 0xA4u, c.esi);  // 0041F58E mov [esp+0xA4], esi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0041F595 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0041F59B movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0041F5A1 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0041F5AD);  // 0041F5A7 call [0x0092261C]
    c.ecx = R32(c.esp + 0x28u);  // 0041F5AD mov ecx, [esp+0x28]
    c.eax = R32(c.esp + 0x24u);  // 0041F5B1 mov eax, [esp+0x24]
    c.edx = R32(c.esp + 0x2Cu);  // 0041F5B5 mov edx, [esp+0x2C]
    W32(c.esp + 0x38u, c.ecx);  // 0041F5B9 mov [esp+0x38], ecx
    c.esp = c.esp + 0xCu;  // 0041F5BD add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 0041F5C0 lea ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.eax);  // 0041F5C4 mov [esp+0x28], eax
    W32(c.esp + 0x30u, c.edx);  // 0041F5C8 mov [esp+0x30], edx
    W32(c.esp + 0x98u, 0xFFFFFFFFu);  // 0041F5CC mov dword ptr [esp+0x98], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041F5DC);  // 0041F5D7 call 0x0011D640
    c.eax = R32(0x921CD0u);  // 0041F5DC mov eax, [0x00921CD0]
    Push(c, c.eax);  // 0041F5E1 push eax
    c.ecx = c.esp + 0x7Cu;  // 0041F5E2 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0041F5E6 push ecx
    CallAt(c, R32(0x922B20u), 0x0041F5ED);  // 0041F5E7 call [0x00922B20]
    c.edx = R32(c.eax);  // 0041F5ED mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0041F5EF mov ecx, [eax+0x04]
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0041F5F2 movss xmm1, dword ptr [esp+0x38]
    W32(c.esp + 0x14u, c.edx);  // 0041F5F8 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 0041F5FC mov edx, [eax+0x08]
    LoadSS(c, 3, R32(c.esp + 0x14u));  // 0041F5FF movss xmm3, dword ptr [esp+0x14]
    W32(c.esp + 0x1Cu, c.edx);  // 0041F605 mov [esp+0x1C], edx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0041F609 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 0041F60F addss xmm0, [0x0083EB3C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0041F617 subss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0041F61B movss xmm0, dword ptr [esp+0x34]
    W32(c.esp + 0x18u, c.ecx);  // 0041F621 mov [esp+0x18], ecx
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 0041F625 movss xmm2, dword ptr [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0041F62B subss xmm0, xmm2
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 0041F62F movss xmm2, dword ptr [esp+0x30]
    c.eax = c.esp + 0x3Cu;  // 0041F635 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0041F639 push eax
    c.ecx = c.esp + 0x24u;  // 0041F63A lea ecx, [esp+0x24]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0041F63E movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0041F644 movss xmm0, dword ptr [0x00922EB8]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 0041F64C subss xmm2, xmm3
    Push(c, c.ecx);  // 0041F650 push ecx
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 0041F651 movss [esp+0x44], xmm2
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0041F657 movss [esp+0x4C], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0041F65D movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0041F663 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0041F669 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922284u), 0x0041F675);  // 0041F66F call [0x00922284]
    c.eax = R32(c.esp + 0x2Cu);  // 0041F675 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 0041F679 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x28u);  // 0041F67D mov edx, [esp+0x28]
    W32(c.esp + 0x20u, c.eax);  // 0041F681 mov [esp+0x20], eax
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0041F685 movss xmm1, dword ptr [esp+0x20]
    c.esp = c.esp + 0xCu;  // 0041F68B add esp, 0x0C
    W32(c.esp + 0x18u, c.ecx);  // 0041F68E mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0041F692 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EE48u);  // 0041F698 subss xmm0, [0x0083EE48]
    c.eax = c.esp;  // 0041F6A0 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0041F6A2 mov [esp+0x0C], esp
    W32(c.esp + 0x10u, c.edx);  // 0041F6A6 mov [esp+0x10], edx
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 0041F6AA movss xmm2, dword ptr [esp+0x10]
    Push(c, c.ecx);  // 0041F6B0 push ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041F6B1 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0041F6B7 movss xmm0, dword ptr [0x0083EB20]
    W8(c.eax, uint8_t(0x0u));  // 0041F6BF mov byte ptr [eax], 0x00
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0041F6C2 movss [esp+0x14], xmm2
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0041F6C8 movss [esp+0x18], xmm1
    W32(c.esp + 0x10u, c.esp);  // 0041F6CE mov [esp+0x10], esp
    c.eax = c.esp;  // 0041F6D2 mov eax, esp
    c.ecx = R32(c.esp + 0x18u);  // 0041F6D4 mov ecx, [esp+0x18]
    W32(c.eax, c.xmm[0].u[0]);  // 0041F6D8 movss [eax], xmm0
    c.eax = R32(c.esp + 0x14u);  // 0041F6DC mov eax, [esp+0x14]
    c.esp = c.esp - 0xCu;  // 0041F6E0 sub esp, 0x0C
    c.edx = c.esp;  // 0041F6E3 mov edx, esp
    W32(c.edx, c.eax);  // 0041F6E5 mov [edx], eax
    c.eax = R32(c.esp + 0x28u);  // 0041F6E7 mov eax, [esp+0x28]
    W32(c.edx + 0x4u, c.ecx);  // 0041F6EB mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0041F6EE push ecx
    c.ecx = R32(0x921CD0u);  // 0041F6EF mov ecx, [0x00921CD0]
    W32(c.edx + 0x8u, c.eax);  // 0041F6F5 mov [edx+0x08], eax
    c.eax = c.esp;  // 0041F6F8 mov eax, esp
    W32(c.eax, c.ecx);  // 0041F6FA mov [eax], ecx
loc_0041F6FC:
    W32(c.esp + 0x20u, c.esp);  // 0041F6FC mov [esp+0x20], esp
    CallAt(c, 0x00123900, 0x0041F705);  // 0041F700 call 0x00123900
    c.edi = uint32_t(sse_cvtt(F(c.esp + 0xC8u)));  // 0041F705 cvttss2si edi, [esp+0xC8]
    c.eax = 0u;  // 0041F70E xor eax, eax
    c.esp = c.esp + 0x18u;  // 0041F710 add esp, 0x18
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.esi)) ? 1u : 0u);  // 0041F715 setnle al
    if (c.eax == c.esi) goto loc_0041F971;  // 0041F71A jz 0x0041F971
loc_0041F720:
    Push(c, 0x7F512Cu);  // 0041F720 push 0x7F512C
    c.ecx = c.esp + 0x28u;  // 0041F725 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0041F72E);  // 0041F729 call 0x0011EB50
    c.edx = R32(0x921CBCu);  // 0041F72E mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x848u);  // 0041F734 mov eax, [edx+0x848]
    LoadSS(c, 0, R32(0x922EB8u));  // 0041F73A movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x24u;  // 0041F742 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0041F746 push ecx
    c.edx = c.esp + 0x1Cu;  // 0041F747 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0041F74B push edx
    Push(c, c.eax);  // 0041F74C push eax
    W32(c.esp + 0xA4u, 0x1u);  // 0041F74D mov dword ptr [esp+0xA4], 0x01
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0041F758 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0041F75E movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0041F764 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0041F770);  // 0041F76A call [0x0092261C]
    c.ecx = R32(c.esp + 0x28u);  // 0041F770 mov ecx, [esp+0x28]
    c.eax = R32(c.esp + 0x24u);  // 0041F774 mov eax, [esp+0x24]
    c.edx = R32(c.esp + 0x2Cu);  // 0041F778 mov edx, [esp+0x2C]
    W32(c.esp + 0x38u, c.ecx);  // 0041F77C mov [esp+0x38], ecx
    c.esp = c.esp + 0xCu;  // 0041F780 add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 0041F783 lea ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.eax);  // 0041F787 mov [esp+0x28], eax
    W32(c.esp + 0x30u, c.edx);  // 0041F78B mov [esp+0x30], edx
    W32(c.esp + 0x98u, 0xFFFFFFFFu);  // 0041F78F mov dword ptr [esp+0x98], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041F79F);  // 0041F79A call 0x0011D640
    c.eax = R32(0x921CD0u);  // 0041F79F mov eax, [0x00921CD0]
    Push(c, c.eax);  // 0041F7A4 push eax
    c.ecx = c.esp + 0x88u;  // 0041F7A5 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 0041F7AC push ecx
    CallAt(c, R32(0x922B20u), 0x0041F7B3);  // 0041F7AD call [0x00922B20]
    c.edx = R32(c.eax);  // 0041F7B3 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0041F7B5 mov ecx, [eax+0x04]
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0041F7B8 movss xmm1, dword ptr [esp+0x38]
    W32(c.esp + 0x48u, c.edx);  // 0041F7BE mov [esp+0x48], edx
    c.edx = R32(c.eax + 0x8u);  // 0041F7C2 mov edx, [eax+0x08]
    LoadSS(c, 3, R32(c.esp + 0x48u));  // 0041F7C5 movss xmm3, dword ptr [esp+0x48]
    W32(c.esp + 0x50u, c.edx);  // 0041F7CB mov [esp+0x50], edx
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 0041F7CF movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 0041F7D5 addss xmm0, [0x0083EB3C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0041F7DD subss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0041F7E1 movss xmm0, dword ptr [esp+0x34]
    W32(c.esp + 0x4Cu, c.ecx);  // 0041F7E7 mov [esp+0x4C], ecx
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 0041F7EB movss xmm2, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0041F7F1 subss xmm0, xmm2
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 0041F7F5 movss xmm2, dword ptr [esp+0x30]
    c.eax = c.esp + 0x80u;  // 0041F7FB lea eax, [esp+0x80]
    Push(c, c.eax);  // 0041F802 push eax
    c.ecx = c.esp + 0x18u;  // 0041F803 lea ecx, [esp+0x18]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0041F807 movss [esp+0x88], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0041F810 movss xmm0, dword ptr [0x00922EB8]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 0041F818 subss xmm2, xmm3
    Push(c, c.ecx);  // 0041F81C push ecx
    W32(c.esp + 0x88u, c.xmm[2].u[0]);  // 0041F81D movss [esp+0x88], xmm2
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 0041F826 movss [esp+0x90], xmm1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0041F82F movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0041F835 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0041F83B movss [esp+0x24], xmm0
    CallAt(c, R32(0x922284u), 0x0041F847);  // 0041F841 call [0x00922284]
    c.ecx = R32(c.esp + 0x24u);  // 0041F847 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x1Cu);  // 0041F84B mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 0041F84F mov eax, [esp+0x20]
    W32(c.esp + 0x84u, c.ecx);  // 0041F853 mov [esp+0x84], ecx
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 0041F85A movss xmm0, dword ptr [esp+0x84]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EE48u);  // 0041F863 subss xmm0, [0x0083EE48]
    W32(c.esp + 0x7Cu, c.edx);  // 0041F86B mov [esp+0x7C], edx
    LoadSS(c, 2, R32(c.esp + 0x7Cu));  // 0041F86F movss xmm2, dword ptr [esp+0x7C]
    W32(c.esp + 0x80u, c.eax);  // 0041F875 mov [esp+0x80], eax
    LoadSS(c, 1, R32(c.esp + 0x80u));  // 0041F87C movss xmm1, dword ptr [esp+0x80]
    W32(c.esp + 0x70u, c.xmm[2].u[0]);  // 0041F885 movss [esp+0x70], xmm2
    c.edx = R32(c.esp + 0x70u);  // 0041F88B mov edx, [esp+0x70]
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0041F88F movss [esp+0x74], xmm1
    c.eax = R32(c.esp + 0x74u);  // 0041F895 mov eax, [esp+0x74]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0041F899 movss [esp+0x78], xmm0
    c.ecx = R32(c.esp + 0x78u);  // 0041F89F mov ecx, [esp+0x78]
    Push(c, 0x41200000u);  // 0041F8A3 push 0x41200000
    W32(c.esp + 0x60u, c.edx);  // 0041F8A8 mov [esp+0x60], edx
    W32(c.esp + 0x64u, c.eax);  // 0041F8AC mov [esp+0x64], eax
    W32(c.esp + 0x68u, c.ecx);  // 0041F8B0 mov [esp+0x68], ecx
    CallAt(c, R32(0x922230u), 0x0041F8BA);  // 0041F8B4 call [0x00922230]
    FstpF(c, c.esp + 0x1Cu);  // 0041F8BA fstp [esp+0x1C]
    Push(c, 0x41200000u);  // 0041F8BE push 0x41200000
    CallAt(c, R32(0x922230u), 0x0041F8C9);  // 0041F8C3 call [0x00922230]
    FstpF(c, c.esp + 0x70u);  // 0041F8C9 fstp [esp+0x70]
    x87_push(c, double(F(c.esp + 0x6Cu)));  // 0041F8CD fld [esp+0x6C]
    Push(c, 0x41200000u);  // 0041F8D1 push 0x41200000
    { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0041F8D6 fadd [0x0083ECE8]
    FstpF(c, c.esp + 0x78u);  // 0041F8DC fstp [esp+0x78]
    CallAt(c, R32(0x922230u), 0x0041F8E6);  // 0041F8E0 call [0x00922230]
    LoadSS(c, 0, R32(0x83EB20u));  // 0041F8E6 movss xmm0, dword ptr [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x78u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0041F8EE fsubr [esp+0x78]
    x87_push(c, double(F(c.esp + 0x68u)));  // 0041F8F2 fld [esp+0x68]
    c.esp = c.esp + 0x18u;  // 0041F8F6 add esp, 0x18
    { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0041F8F9 fadd [0x0083ECE8]
    c.eax = c.esp;  // 0041F8FF mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0041F901 mov byte ptr [eax], 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0041F904 fsub [esp+0x5C]
    FstpF(c, c.esp + 0x38u);  // 0041F908 fstp [esp+0x38]
    x87_push(c, double(F(c.esp + 0x54u)));  // 0041F90C fld [esp+0x54]
    { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0041F910 fadd [0x0083ECE8]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0041F916 fsub [esp+0x0C]
    W32(c.esp + 0xCu, c.esp);  // 0041F91A mov [esp+0x0C], esp
    Push(c, c.ecx);  // 0041F91E push ecx
    c.eax = c.esp;  // 0041F91F mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0041F921 movss [eax], xmm0
    FstpF(c, c.esp + 0x40u);  // 0041F925 fstp [esp+0x40]
    c.eax = R32(c.esp + 0x3Cu);  // 0041F929 mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 0041F92D mov ecx, [esp+0x40]
    FstpF(c, c.esp + 0x44u);  // 0041F931 fstp [esp+0x44]
    W32(c.esp + 0x10u, c.esp);  // 0041F935 mov [esp+0x10], esp
    c.esp = c.esp - 0xCu;  // 0041F939 sub esp, 0x0C
    c.edx = c.esp;  // 0041F93C mov edx, esp
    W32(c.edx, c.eax);  // 0041F93E mov [edx], eax
    c.eax = R32(c.esp + 0x50u);  // 0041F940 mov eax, [esp+0x50]
    W32(c.edx + 0x4u, c.ecx);  // 0041F944 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0041F947 push ecx
    c.ecx = R32(0x921CD0u);  // 0041F948 mov ecx, [0x00921CD0]
    W32(c.edx + 0x8u, c.eax);  // 0041F94E mov [edx+0x08], eax
    c.eax = c.esp;  // 0041F951 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0041F953 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0041F957 mov [eax], ecx
    CallAt(c, 0x00123900, 0x0041F95E);  // 0041F959 call 0x00123900
    c.esp = c.esp + 0x18u;  // 0041F95E add esp, 0x18
    c.esi = c.esi + 1u;  // 0041F961 inc esi
    c.eax = 0u;  // 0041F962 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 0041F966 setl al
    if (c.eax != 0) goto loc_0041F720;  // 0041F96B jnz 0x0041F720
loc_0041F971:
    LoadSS(c, 0, R32(0x83EBA8u));  // 0041F971 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.ecx);  // 0041F979 push ecx
    c.eax = c.esp;  // 0041F97A mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0041F97C mov byte ptr [eax], 0x00
    W32(c.esp + 0xCu, c.esp);  // 0041F97F mov [esp+0x0C], esp
    Push(c, c.ecx);  // 0041F983 push ecx
    c.ecx = R32(c.esp + 0xB0u);  // 0041F984 mov ecx, [esp+0xB0]
    c.eax = c.esp;  // 0041F98B mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0041F98D movss [eax], xmm0
    c.eax = R32(c.esp + 0xACu);  // 0041F991 mov eax, [esp+0xAC]
    W32(c.esp + 0x10u, c.esp);  // 0041F998 mov [esp+0x10], esp
    c.esp = c.esp - 0xCu;  // 0041F99C sub esp, 0x0C
    c.edx = c.esp;  // 0041F99F mov edx, esp
    W32(c.edx, c.eax);  // 0041F9A1 mov [edx], eax
    c.eax = R32(c.esp + 0xC0u);  // 0041F9A3 mov eax, [esp+0xC0]
    W32(c.edx + 0x4u, c.ecx);  // 0041F9AA mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0041F9AD push ecx
    c.ecx = R32(0x921CD0u);  // 0041F9AE mov ecx, [0x00921CD0]
    W32(c.edx + 0x8u, c.eax);  // 0041F9B4 mov [edx+0x08], eax
    c.eax = c.esp;  // 0041F9B7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0041F9B9 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0041F9BD mov [eax], ecx
    CallAt(c, 0x00123900, 0x0041F9C4);  // 0041F9BF call 0x00123900
    c.ecx = R32(c.esp + 0xA8u);  // 0041F9C4 mov ecx, [esp+0xA8]
    c.esp = c.esp + 0x18u;  // 0041F9CB add esp, 0x18
    c.edi = Pop(c);  // 0041F9CE pop edi
    W32(c.fs_base, c.ecx);  // 0041F9CF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0041F9D6 pop esi
    c.esp = c.esp + 0x94u;  // 0041F9D7 add esp, 0x94
    return Ret(c);  // 0041F9DD ret
}

// BroLvl_prologue_WaitTillLoop_420270 (00420270): the texts targetname; calls Scr_WaitTill, ScrHandle_GetString2AA0, ScriptString_Release, BroScr_NodeHasScriptWaittill, ScrPathNodeField_script_waittill, Scr_HashScriptString, BroScr_PathNodeHasScriptDelay, ScrPathNodeField_script_delay, Scr_Wait, ScriptString_FromText; the script interface's 0x922188, 0x922DF0, 0x922DF4, 0x922D14, 0x922688, 0x922E0C, 0x922D24, 0x9221CC, 0x922684, 0x922B20, 0x922B90, 0x922558; a loop; an SEH frame
void BroLvl_prologue_WaitTillLoop_420270(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00420270 push 0xFFFFFFFF
    Push(c, 0x33B53Au);  // 00420272 push 0x33B53A
    c.eax = R32(c.fs_base);  // 00420277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042027D push eax
    W32(c.fs_base, c.esp);  // 0042027E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 00420285 sub esp, 0x44
    Push(c, c.ebx);  // 00420288 push ebx
    Push(c, c.esi);  // 00420289 push esi
    c.esi = R32(c.esp + 0x5Cu);  // 0042028A mov esi, [esp+0x5C]
    Push(c, c.edi);  // 0042028E push edi
    Push(c, 0x6730AE8u);  // 0042028F push 0x6730AE8
    Push(c, c.esi);  // 00420294 push esi
    CallAt(c, R32(0x922188u), 0x0042029B);  // 00420295 call [0x00922188]
    Push(c, c.esi);  // 0042029B push esi
    CallAt(c, R32(0x922DF0u), 0x004202A2);  // 0042029C call [0x00922DF0]
    FstpF(c, c.esp + 0x34u);  // 004202A2 fstp [esp+0x34]
    Push(c, 0x40800000u);  // 004202A6 push 0x40800000
    Push(c, c.esi);  // 004202AB push esi
    CallAt(c, R32(0x922DF4u), 0x004202B2);  // 004202AC call [0x00922DF4]
    Push(c, 0x1u);  // 004202B2 push 0x01
    Push(c, c.esi);  // 004202B4 push esi
    CallAt(c, R32(0x922D14u), 0x004202BB);  // 004202B5 call [0x00922D14]
    c.eax = R32(c.esp + 0x80u);  // 004202BB mov eax, [esp+0x80]
    c.esp = c.esp + 0x1Cu;  // 004202C2 add esp, 0x1C
    if (c.eax == 0) goto loc_004204D7;  // 004202C7 jz 0x004204D7
    if (c.eax == 0xFFFFFFFFu) goto loc_004204D7;  // 004202D0 jz 0x004204D7
    c.eax = c.esp + 0x64u;  // 004202D6 lea eax, [esp+0x64]
    Push(c, c.eax);  // 004202DA push eax
    Push(c, c.esi);  // 004202DB push esi
    CallAt(c, R32(0x922688u), 0x004202E2);  // 004202DC call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004202E2 add esp, 0x08
    c.eax = 0x32304Cu;  // 004202E5 mov eax, 0x32304C
    Push(c, c.eax);  // 004202EA push eax
    Push(c, c.ecx);  // 004202EB push ecx
    c.eax = c.esp;  // 004202EC mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 004202EE mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 004202F2 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004202F9);  // 004202F4 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004202F9 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004202FC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00420300 push ecx
    c.ecx = c.esp + 0x68u;  // 00420301 lea ecx, [esp+0x68]
    CallAt(c, 0x00119A80, 0x0042030A);  // 00420305 call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x10u;  // 0042030D lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00420311 setnz bl
    CallAt(c, 0x0011D640, 0x00420319);  // 00420314 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00420536;  // 0042031B jz 0x00420536
    W32(c.esp + 0x24u, 0x32304Cu);  // 00420321 mov dword ptr [esp+0x24], 0x32304C
    c.esp = c.esp;  // 00420329 lea esp, [esp]
loc_00420330:
    c.edx = R32(c.esp + 0x64u);  // 00420330 mov edx, [esp+0x64]
    Push(c, c.edx);  // 00420334 push edx
    c.eax = c.esp + 0x64u;  // 00420335 lea eax, [esp+0x64]
    Push(c, c.eax);  // 00420339 push eax
    CallAt(c, 0x00198B60, 0x0042033F);  // 0042033A call 0x00198B60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0042033F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00420341 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_004203D2;  // 00420346 jz 0x004203D2
    Push(c, 0x0u);  // 0042034C push 0x00
    Push(c, c.esi);  // 0042034E push esi
    CallAt(c, R32(0x922D14u), 0x00420355);  // 0042034F call [0x00922D14]
    c.eax = R32(0x921CBCu);  // 00420355 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0042035A add esp, 0x08
    if (c.eax != 0) {  // 0042035F jz 0x00420366
        c.edi = c.eax + 0x4u;  // 00420361 lea edi, [eax+0x04]
        goto loc_00420368;  // 00420364 jmp 0x00420368
    }
    c.edi = 0u;  // 00420366 xor edi, edi
loc_00420368:
    c.ecx = R32(c.esp + 0x64u);  // 00420368 mov ecx, [esp+0x64]
    Push(c, c.ecx);  // 0042036C push ecx
    c.edx = c.esp + 0x1Cu;  // 0042036D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00420371 push edx
    CallAt(c, 0x0018B360, 0x00420377);  // 00420372 call 0x0018B360
    Push(c, c.eax);  // 00420377 push eax
    c.eax = c.esp + 0x38u;  // 00420378 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0042037C push eax
    W32(c.esp + 0x68u, 0x0u);  // 0042037D mov dword ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D8B0, 0x0042038A);  // 00420385 call 0x0011D8B0
    c.ecx = R32(c.eax);  // 0042038A mov ecx, [eax]
    c.edx = R32(c.edi);  // 0042038C mov edx, [edi]
    c.esp = c.esp + 0x10u;  // 0042038E add esp, 0x10
    Push(c, c.ecx);  // 00420391 push ecx
    Push(c, c.ecx);  // 00420392 push ecx
    c.eax = c.esp;  // 00420393 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00420395 mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 00420399 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004203A0);  // 0042039B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004203A0 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004203A3 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 004203A7 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004203B4);  // 004203AF call 0x0011D640
    Push(c, 0x0u);  // 004203B4 push 0x00
    Push(c, c.esi);  // 004203B6 push esi
    CallAt(c, R32(0x922E0Cu), 0x004203BD);  // 004203B7 call [0x00922E0C]
    Push(c, 0x1u);  // 004203BD push 0x01
    Push(c, c.esi);  // 004203BF push esi
    CallAt(c, R32(0x922D14u), 0x004203C6);  // 004203C0 call [0x00922D14]
    Push(c, 0x0u);  // 004203C6 push 0x00
    Push(c, c.esi);  // 004203C8 push esi
    CallAt(c, R32(0x922D24u), 0x004203CF);  // 004203C9 call [0x00922D24]
    c.esp = c.esp + 0x18u;  // 004203CF add esp, 0x18
loc_004203D2:
    c.eax = R32(c.esp + 0x64u);  // 004203D2 mov eax, [esp+0x64]
    Push(c, c.eax);  // 004203D6 push eax
    c.ecx = c.esp + 0x13u;  // 004203D7 lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 004203DB push ecx
    CallAt(c, 0x00198A80, 0x004203E1);  // 004203DC call 0x00198A80
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004203E1 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004203E3 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 004203E8 jz 0x00420425
        Push(c, 0x0u);  // 004203EA push 0x00
        Push(c, c.esi);  // 004203EC push esi
        CallAt(c, R32(0x922D14u), 0x004203F3);  // 004203ED call [0x00922D14]
        c.edx = R32(c.esp + 0x6Cu);  // 004203F3 mov edx, [esp+0x6C]
        Push(c, c.edx);  // 004203F7 push edx
        c.eax = c.esp + 0x40u;  // 004203F8 lea eax, [esp+0x40]
        Push(c, c.eax);  // 004203FC push eax
        CallAt(c, 0x0018B150, 0x00420402);  // 004203FD call 0x0018B150
        c.ecx = R32(c.eax);  // 00420402 mov ecx, [eax]
        c.edx = c.ecx;  // 00420404 mov edx, ecx
        Push(c, c.edx);  // 00420406 push edx
        W32(c.esp + 0x30u, c.ecx);  // 00420407 mov [esp+0x30], ecx
        CallAt(c, 0x0011E4F0, 0x00420410);  // 0042040B call 0x0011E4F0
        Push(c, 0x1u);  // 00420410 push 0x01
        Push(c, c.esi);  // 00420412 push esi
        CallAt(c, R32(0x922D14u), 0x00420419);  // 00420413 call [0x00922D14]
        Push(c, 0x0u);  // 00420419 push 0x00
        Push(c, c.esi);  // 0042041B push esi
        CallAt(c, R32(0x922D24u), 0x00420422);  // 0042041C call [0x00922D24]
        c.esp = c.esp + 0x24u;  // 00420422 add esp, 0x24
    }
    Push(c, 0x82DDA8u);  // 00420425 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0042042A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00420433);  // 0042042E call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 00420433 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00420437 push eax
    c.ecx = c.esp + 0x68u;  // 00420438 lea ecx, [esp+0x68]
    W32(c.esp + 0x5Cu, 0x1u);  // 0042043C mov dword ptr [esp+0x5C], 0x01
    CallAt(c, 0x00119A80, 0x00420449);  // 00420444 call 0x00119A80
    Push(c, 0x0u);  // 00420449 push 0x00
    Push(c, 0x0u);  // 0042044B push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0042044D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00420451 push ecx
    Push(c, c.eax);  // 00420452 push eax
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 00420453 mov byte ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9221CCu), 0x0042045E);  // 00420458 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0042045E add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 00420464 jnz 0x00420468
        c.eax = 0u;  // 00420466 xor eax, eax
    }
    c.ecx = c.esp + 0x20u;  // 00420468 lea ecx, [esp+0x20]
    W32(c.esp + 0x64u, c.eax);  // 0042046C mov [esp+0x64], eax
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00420470 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x0042047A);  // 00420475 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0042047A lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0042047E mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042048B);  // 00420486 call 0x0011D640
    c.edx = c.esp + 0x64u;  // 0042048B lea edx, [esp+0x64]
    Push(c, c.edx);  // 0042048F push edx
    Push(c, c.esi);  // 00420490 push esi
    CallAt(c, R32(0x922688u), 0x00420497);  // 00420491 call [0x00922688]
    c.eax = R32(c.esp + 0x2Cu);  // 00420497 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 0042049B add esp, 0x08
    Push(c, c.eax);  // 0042049E push eax
    Push(c, c.ecx);  // 0042049F push ecx
    c.eax = c.esp;  // 004204A0 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 004204A2 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 004204A6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004204AD);  // 004204A8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004204AD add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004204B0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004204B4 push ecx
    c.ecx = c.esp + 0x68u;  // 004204B5 lea ecx, [esp+0x68]
    CallAt(c, 0x00119A80, 0x004204BE);  // 004204B9 call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x10u;  // 004204C1 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004204C5 setnz bl
    CallAt(c, 0x0011D640, 0x004204CD);  // 004204C8 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_00420330;  // 004204CF jnz 0x00420330
    goto loc_00420536;  // 004204D5 jmp 0x00420536
loc_004204D7:
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 004204D7 movss xmm1, dword ptr [esp+0x68]
    LoadSS(c, 0, R32(0x922EB8u));  // 004204DD movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004204E8 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00420510;  // 004204EC jp 0x00420510
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 004204EE movss xmm1, dword ptr [esp+0x6C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004204F7 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00420510;  // 004204FB jp 0x00420510
    LoadSS(c, 1, R32(c.esp + 0x70u));  // 004204FD movss xmm1, dword ptr [esp+0x70]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00420506 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00420596;  // 0042050A jnp 0x00420596
loc_00420510:
    c.edx = c.esp + 0x68u;  // 00420510 lea edx, [esp+0x68]
    Push(c, c.edx);  // 00420514 push edx
    Push(c, c.esi);  // 00420515 push esi
    CallAt(c, R32(0x922684u), 0x0042051C);  // 00420516 call [0x00922684]
    c.esp = c.esp + 0x8u;  // 0042051C add esp, 0x08
    c.eax = 0x32304Cu;  // 0042051F mov eax, 0x32304C
    Push(c, c.eax);  // 00420524 push eax
    Push(c, c.ecx);  // 00420525 push ecx
    c.eax = c.esp;  // 00420526 mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 00420528 mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 0042052C mov [eax], esi
    CallAt(c, 0x0011E570, 0x00420533);  // 0042052E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00420533 add esp, 0x08
loc_00420536:
    c.eax = R32(c.esp + 0x28u);  // 00420536 mov eax, [esp+0x28]
    Push(c, c.eax);  // 0042053A push eax
    Push(c, c.esi);  // 0042053B push esi
    CallAt(c, R32(0x922DF4u), 0x00420542);  // 0042053C call [0x00922DF4]
    c.eax = R32(c.esp + 0x7Cu);  // 00420542 mov eax, [esp+0x7C]
    c.esp = c.esp + 0x8u;  // 00420546 add esp, 0x08
    if (c.eax != 0x19D45u) goto loc_00420596;  // 0042054E jnz 0x00420596
    c.ecx = c.esp + 0x44u;  // 00420550 lea ecx, [esp+0x44]
    Push(c, c.esi);  // 00420554 push esi
    Push(c, c.ecx);  // 00420555 push ecx
    CallAt(c, R32(0x922B20u), 0x0042055C);  // 00420556 call [0x00922B20]
    c.edx = R32(c.eax);  // 0042055C mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 0042055E mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 00420562 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 00420565 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 00420569 mov edx, [eax+0x08]
    Push(c, c.esi);  // 0042056C push esi
    W32(c.esp + 0x4Cu, c.edx);  // 0042056D mov [esp+0x4C], edx
    CallAt(c, R32(0x922B90u), 0x00420577);  // 00420571 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 00420577 add esp, 0x0C
    c.ecx = c.esp + 0x38u;  // 0042057A lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0042057E push ecx
    c.eax = c.eax + 0x32u;  // 0042057F add eax, 0x32
    Push(c, c.ecx);  // 00420582 push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00420583 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00420587 movss [esp], xmm0
    Push(c, c.esi);  // 0042058C push esi
    CallAt(c, R32(0x922558u), 0x00420593);  // 0042058D call [0x00922558]
    c.esp = c.esp + 0xCu;  // 00420593 add esp, 0x0C
loc_00420596:
    c.ecx = R32(c.esp + 0x50u);  // 00420596 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 0042059A pop edi
    c.esi = Pop(c);  // 0042059B pop esi
    W32(c.fs_base, c.ecx);  // 0042059C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004205A3 pop ebx
    c.esp = c.esp + 0x50u;  // 004205A4 add esp, 0x50
    return Ret(c);  // 004205A7 ret
}

// BroLvl_prologue_DroneDeathplant_WaitLoop_4286D0 (004286D0): the texts prologue_drones, deathplant, do_test; calls DynArray_Resize4_PROLOGUE, ScriptString_FromText, ScriptString_Release, Scr_WaitTillArgs, Mission_WaitForMessage, Scr_Wait; the script interface's 0x9225F0, 0x922B24, 0x9225E4, 0x922BA0, 0x922B20, 0x9224C4, 0x9222E4, 0x9222DC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_prologue_DroneDeathplant_WaitLoop_4286D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004286D0 push 0xFFFFFFFF
    Push(c, 0x33B9BAu);  // 004286D2 push 0x33B9BA
    c.eax = R32(c.fs_base);  // 004286D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004286DD push eax
    W32(c.fs_base, c.esp);  // 004286DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 004286E5 sub esp, 0x4C
    c.eax = R32(0x8C5848u);  // 004286E8 mov eax, [0x008C5848]
    Push(c, c.ebx);  // 004286ED push ebx
    Push(c, c.ebp);  // 004286EE push ebp
    Push(c, c.esi);  // 004286EF push esi
    Push(c, c.edi);  // 004286F0 push edi
    c.edi = 0u;  // 004286F1 xor edi, edi
    W32(c.esp + 0x14u, c.eax);  // 004286F3 mov [esp+0x14], eax
    W32(c.esp + 0x20u, c.edi);  // 004286F7 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 004286FB mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 004286FF mov [esp+0x28], edi
    c.esi = R32(0x8C589Cu);  // 00428703 mov esi, [0x008C589C]
    Push(c, 0x4u);  // 00428709 push 0x04
    Push(c, 0x1u);  // 0042870B push 0x01
    c.ecx = c.esp + 0x28u;  // 0042870D lea ecx, [esp+0x28]
    W32(c.esp + 0x6Cu, c.edi);  // 00428711 mov [esp+0x6C], edi
    CallAt(c, 0x0045CAD0, 0x0042871A);  // 00428715 call 0x0045CAD0
    c.ecx = R32(c.esp + 0x20u);  // 0042871A mov ecx, [esp+0x20]
    ua = R32(c.esp + 0x28u); ub = 0x1u;
    W32(c.ecx, c.esi);  // 00428723 mov [ecx], esi
    c.esi = R32(0x8C5890u);  // 00428725 mov esi, [0x008C5890]
    if (ua > ub) {  // 0042872B jbe 0x00428732
        c.eax = c.ecx + 0x4u;  // 0042872D lea eax, [ecx+0x04]
        goto loc_0042874A;  // 00428730 jmp 0x0042874A
    }
    Push(c, 0x5u);  // 00428732 push 0x05
    Push(c, 0x2u);  // 00428734 push 0x02
    c.ecx = c.esp + 0x28u;  // 00428736 lea ecx, [esp+0x28]
    CallAt(c, 0x0045CAD0, 0x0042873F);  // 0042873A call 0x0045CAD0
    c.eax = R32(c.esp + 0x20u);  // 0042873F mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x20u);  // 00428743 mov ecx, [esp+0x20]
    c.eax = c.eax + 0x4u;  // 00428747 add eax, 0x04
loc_0042874A:
    W32(c.eax, c.esi);  // 0042874A mov [eax], esi
    ua = R32(c.esp + 0x28u); ub = 0x2u;
    c.esi = R32(0x8C5860u);  // 00428751 mov esi, [0x008C5860]
    if (ua > ub) {  // 00428757 jbe 0x0042875E
        c.eax = c.ecx + 0x8u;  // 00428759 lea eax, [ecx+0x08]
        goto loc_00428776;  // 0042875C jmp 0x00428776
    }
    Push(c, 0x6u);  // 0042875E push 0x06
    Push(c, 0x3u);  // 00428760 push 0x03
    c.ecx = c.esp + 0x28u;  // 00428762 lea ecx, [esp+0x28]
    CallAt(c, 0x0045CAD0, 0x0042876B);  // 00428766 call 0x0045CAD0
    c.eax = R32(c.esp + 0x20u);  // 0042876B mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x20u);  // 0042876F mov ecx, [esp+0x20]
    c.eax = c.eax + 0x8u;  // 00428773 add eax, 0x08
loc_00428776:
    W32(c.eax, c.esi);  // 00428776 mov [eax], esi
    ua = R32(c.esp + 0x28u); ub = 0x3u;
    c.esi = R32(0x8C586Cu);  // 0042877D mov esi, [0x008C586C]
    if (ua > ub) {  // 00428783 jbe 0x0042878A
        c.eax = c.ecx + 0xCu;  // 00428785 lea eax, [ecx+0x0C]
        goto loc_004287A2;  // 00428788 jmp 0x004287A2
    }
    Push(c, 0x7u);  // 0042878A push 0x07
    Push(c, 0x4u);  // 0042878C push 0x04
    c.ecx = c.esp + 0x28u;  // 0042878E lea ecx, [esp+0x28]
    CallAt(c, 0x0045CAD0, 0x00428797);  // 00428792 call 0x0045CAD0
    c.eax = R32(c.esp + 0x20u);  // 00428797 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x20u);  // 0042879B mov ecx, [esp+0x20]
    c.eax = c.eax + 0xCu;  // 0042879F add eax, 0x0C
loc_004287A2:
    W32(c.eax, c.esi);  // 004287A2 mov [eax], esi
    ua = R32(c.esp + 0x28u); ub = 0x4u;
    c.esi = R32(0x8C5878u);  // 004287A9 mov esi, [0x008C5878]
    if (ua > ub) {  // 004287AF jbe 0x004287B6
        c.eax = c.ecx + 0x10u;  // 004287B1 lea eax, [ecx+0x10]
        goto loc_004287CE;  // 004287B4 jmp 0x004287CE
    }
    Push(c, 0x8u);  // 004287B6 push 0x08
    Push(c, 0x5u);  // 004287B8 push 0x05
    c.ecx = c.esp + 0x28u;  // 004287BA lea ecx, [esp+0x28]
    CallAt(c, 0x0045CAD0, 0x004287C3);  // 004287BE call 0x0045CAD0
    c.eax = R32(c.esp + 0x20u);  // 004287C3 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x20u);  // 004287C7 mov ecx, [esp+0x20]
    c.eax = c.eax + 0x10u;  // 004287CB add eax, 0x10
loc_004287CE:
    W32(c.eax, c.esi);  // 004287CE mov [eax], esi
    ua = R32(c.esp + 0x28u); ub = 0x5u;
    c.esi = R32(0x8C5884u);  // 004287D5 mov esi, [0x008C5884]
    if (ua > ub) {  // 004287DB jbe 0x004287E2
        c.eax = c.ecx + 0x14u;  // 004287DD lea eax, [ecx+0x14]
        goto loc_004287F6;  // 004287E0 jmp 0x004287F6
    }
    Push(c, 0x9u);  // 004287E2 push 0x09
    Push(c, 0x6u);  // 004287E4 push 0x06
    c.ecx = c.esp + 0x28u;  // 004287E6 lea ecx, [esp+0x28]
    CallAt(c, 0x0045CAD0, 0x004287EF);  // 004287EA call 0x0045CAD0
    c.eax = R32(c.esp + 0x20u);  // 004287EF mov eax, [esp+0x20]
    c.eax = c.eax + 0x14u;  // 004287F3 add eax, 0x14
loc_004287F6:
    Push(c, 0x7F498Cu);  // 004287F6 push 0x7F498C
    c.ecx = c.esp + 0x14u;  // 004287FB lea ecx, [esp+0x14]
    W32(c.eax, c.esi);  // 004287FF mov [eax], esi
    CallAt(c, 0x0011EB50, 0x00428806);  // 00428801 call 0x0011EB50
    c.esi = R32(c.esp + 0x6Cu);  // 00428806 mov esi, [esp+0x6C]
    c.ecx = c.esp + 0x10u;  // 0042880A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0042880E push ecx
    Push(c, c.esi);  // 0042880F push esi
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 00428810 mov byte ptr [esp+0x6C], 0x01
    CallAt(c, R32(0x9225F0u), 0x0042881B);  // 00428815 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0042881B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0042881E lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 00428822 mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x0042882C);  // 00428827 call 0x0011D640
    c.ebp = 0x199A4u;  // 0042882C mov ebp, 0x199A4
    W32(c.esp + 0x6Cu, c.edi);  // 00428831 mov [esp+0x6C], edi
    c.ebx = 0x4FCDC42Eu;  // 00428835 mov ebx, 0x4FCDC42E
    W32(c.esp + 0x18u, c.ebp);  // 0042883A mov [esp+0x18], ebp
    c.edi = c.edi;  // 0042883E mov edi, edi
loc_00428840:
    c.eax = R32(c.esp + 0x70u);  // 00428840 mov eax, [esp+0x70]
    c.ecx = R32(c.esp + 0x74u);  // 00428844 mov ecx, [esp+0x74]
    c.esp = c.esp - 0xCu;  // 00428848 sub esp, 0x0C
    c.edx = c.esp;  // 0042884B mov edx, esp
    W32(c.edx, c.eax);  // 0042884D mov [edx], eax
    c.eax = R32(c.esp + 0x84u);  // 0042884F mov eax, [esp+0x84]
    W32(c.edx + 0x4u, c.ecx);  // 00428856 mov [edx+0x04], ecx
    Push(c, c.esi);  // 00428859 push esi
    W32(c.edx + 0x8u, c.eax);  // 0042885A mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x00428863);  // 0042885D call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00428863 add esp, 0x10
    c.edi = 0u;  // 00428866 xor edi, edi
    goto loc_00428870;  // 00428868 jmp 0x00428870
loc_00428870:
    c.ecx = R32(0x8C58B4u);  // 00428870 mov ecx, [0x008C58B4]
    c.edx = R32(c.esp + 0x14u);  // 00428876 mov edx, [esp+0x14]
    Push(c, 0x1u);  // 0042887A push 0x01
    Push(c, 0x3F800000u);  // 0042887C push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 00428881 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 00428886 push 0x3F800000
    Push(c, c.ecx);  // 0042888B push ecx
    Push(c, c.edx);  // 0042888C push edx
    Push(c, 0x4FCDC42Eu);  // 0042888D push 0x4FCDC42E
    Push(c, c.esi);  // 00428892 push esi
    CallAt(c, R32(0x9225E4u), 0x00428899);  // 00428893 call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 00428899 add esp, 0x1C
    c.eax = c.esp;  // 0042889C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0042889E mov [esp+0x20], esp
    Push(c, c.ecx);  // 004288A2 push ecx
    W32(c.eax, 0x0u);  // 004288A3 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 004288A9 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004288AB mov [esp+0x24], esp
    Push(c, c.ebp);  // 004288AF push ebp
    Push(c, c.ebx);  // 004288B0 push ebx
    Push(c, c.ecx);  // 004288B1 push ecx
    W32(c.eax, 0x0u);  // 004288B2 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 004288B8 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004288BA mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 004288BE mov [eax], esi
    CallAt(c, 0x0011E650, 0x004288C5);  // 004288C0 call 0x0011E650
    c.esp = c.esp + 0x14u;  // 004288C5 add esp, 0x14
    c.edi = c.edi + 1u;  // 004288C8 inc edi
    c.eax = 0u;  // 004288C9 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x3u)) ? 1u : 0u);  // 004288CE setl al
    if (c.eax != 0) goto loc_00428870;  // 004288D3 jnz 0x00428870
    Push(c, 0x83AE54u);  // 004288D5 push 0x83AE54
    c.ecx = c.esp + 0x14u;  // 004288DA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004288E3);  // 004288DE call 0x0011EB50
    c.edi = R32(c.esp + 0x6Cu);  // 004288E3 mov edi, [esp+0x6C]
    ua = c.edi; ub = R32(c.esp + 0x28u);
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 004288EB mov byte ptr [esp+0x64], 0x02
    if (ua < ub) {  // 004288F0 jnb 0x004288FF
        c.eax = R32(c.esp + 0x20u);  // 004288F2 mov eax, [esp+0x20]
        c.ecx = c.eax + c.edi * 4;  // 004288F6 lea ecx, [eax+edi*4]
        W32(c.esp + 0x6Cu, c.ecx);  // 004288F9 mov [esp+0x6C], ecx
        goto loc_0042891B;  // 004288FD jmp 0x0042891B
    }
    c.edx = c.edi + 0x4u;  // 004288FF lea edx, [edi+0x04]
    Push(c, c.edx);  // 00428902 push edx
    c.eax = c.edi + 0x1u;  // 00428903 lea eax, [edi+0x01]
    Push(c, c.eax);  // 00428906 push eax
    c.ecx = c.esp + 0x28u;  // 00428907 lea ecx, [esp+0x28]
    CallAt(c, 0x0045CAD0, 0x00428910);  // 0042890B call 0x0045CAD0
    c.ecx = R32(c.esp + 0x20u);  // 00428910 mov ecx, [esp+0x20]
    c.edx = c.ecx + c.edi * 4;  // 00428914 lea edx, [ecx+edi*4]
    W32(c.esp + 0x6Cu, c.edx);  // 00428917 mov [esp+0x6C], edx
loc_0042891B:
    c.eax = c.esp + 0x44u;  // 0042891B lea eax, [esp+0x44]
    Push(c, c.esi);  // 0042891F push esi
    Push(c, c.eax);  // 00428920 push eax
    CallAt(c, R32(0x922BA0u), 0x00428927);  // 00428921 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00428927 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 00428929 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0042892D mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 00428930 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00428934 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x58u;  // 00428937 lea ecx, [esp+0x58]
    Push(c, c.esi);  // 0042893B push esi
    Push(c, c.ecx);  // 0042893C push ecx
    W32(c.esp + 0x44u, c.eax);  // 0042893D mov [esp+0x44], eax
    CallAt(c, R32(0x922B20u), 0x00428947);  // 00428941 call [0x00922B20]
    c.edx = R32(c.eax);  // 00428947 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 00428949 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 0042894D mov ecx, [eax+0x04]
    Push(c, 0x1u);  // 00428950 push 0x01
    W32(c.esp + 0x50u, c.ecx);  // 00428952 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 00428956 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x80u);  // 00428959 mov eax, [esp+0x80]
    Push(c, 0x0u);  // 00428960 push 0x00
    W32(c.esp + 0x58u, c.edx);  // 00428962 mov [esp+0x58], edx
    c.eax = R32(c.eax);  // 00428966 mov eax, [eax]
    c.ecx = c.esp + 0x28u;  // 00428968 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0042896C push ecx
    Push(c, c.eax);  // 0042896D push eax
    c.edx = c.esp + 0x4Cu;  // 0042896E lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00428972 push edx
    c.eax = c.esp + 0x5Cu;  // 00428973 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00428977 push eax
    Push(c, 0x632EF00u);  // 00428978 push 0x632EF00
    Push(c, c.esi);  // 0042897D push esi
    CallAt(c, R32(0x9224C4u), 0x00428984);  // 0042897E call [0x009224C4]
    c.esp = c.esp + 0x30u;  // 00428984 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 00428987 lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 0042898B mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x00428995);  // 00428990 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00428995 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 00428999 push ecx
    c.eax = 0x632EF00u;  // 0042899A mov eax, 0x632EF00
    Push(c, c.eax);  // 0042899F push eax
    Push(c, c.ecx);  // 004289A0 push ecx
    c.eax = c.esp;  // 004289A1 mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 004289A3 mov [esp+0x78], esp
    W32(c.eax, c.esi);  // 004289A7 mov [eax], esi
    CallAt(c, 0x00135630, 0x004289AE);  // 004289A9 call 0x00135630
    Push(c, 0x82E098u);  // 004289AE push 0x82E098
    Push(c, 0x7F5FA0u);  // 004289B3 push 0x7F5FA0
    CallAt(c, R32(0x9222E4u), 0x004289BE);  // 004289B8 call [0x009222E4]
    Push(c, 0x7F5FA0u);  // 004289BE push 0x7F5FA0
    CallAt(c, R32(0x9222DCu), 0x004289C9);  // 004289C3 call [0x009222DC]
    c.esp = c.esp + 0x18u;  // 004289C9 add esp, 0x18
    if (int32_t(c.eax) >= int32_t(0x1u)) goto loc_004289EE;  // 004289CF jnl 0x004289EE
loc_004289D1:
    Push(c, 0x3F000000u);  // 004289D1 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004289DB);  // 004289D6 call 0x0011E4F0
    Push(c, 0x7F5FA0u);  // 004289DB push 0x7F5FA0
    CallAt(c, R32(0x9222DCu), 0x004289E6);  // 004289E0 call [0x009222DC]
    c.esp = c.esp + 0x8u;  // 004289E6 add esp, 0x08
    if (int32_t(c.eax) < int32_t(0x1u)) goto loc_004289D1;  // 004289EC jl 0x004289D1
loc_004289EE:
    c.edi = c.edi + 1u;  // 004289EE inc edi
    ua = c.edi; ub = 0x5u;
    W32(c.esp + 0x6Cu, c.edi);  // 004289F2 mov [esp+0x6C], edi
    if (int32_t(ua) <= int32_t(ub)) goto loc_00428840;  // 004289F6 jle 0x00428840
    W32(c.esp + 0x6Cu, 0x0u);  // 004289FC mov dword ptr [esp+0x6C], 0x00
    goto loc_00428840;  // 00428A04 jmp 0x00428840
}

// BroLvl_prologue_StukaFlyby_Wait_42A4D0 (0042A4D0): a piece of BroLvl_prologue_StukaFlyby (+0x660); the texts script_model, c_1stInffallW_Multi2_01, wounded_drones, prologue_wounded, c_1stInffall_medic; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, Scr_Wait, Scr_StartThread_ent_ent_i_PROLOGUE; the script interface's 0x922B20, 0x9222F0, 0x922BA0, 0x922BA4, 0x922548, 0x922B54, 0x9225F0, 0x922928, 0x92216C; an SEH frame
void BroLvl_prologue_StukaFlyby_Wait_42A4D0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0042A4D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0042A4D6 push 0xFFFFFFFF
    Push(c, 0x33BB7Eu);  // 0042A4D8 push 0x33BB7E
    Push(c, c.eax);  // 0042A4DD push eax
    W32(c.fs_base, c.esp);  // 0042A4DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0042A4E5 sub esp, 0x24
    Push(c, c.ebx);  // 0042A4E8 push ebx
    Push(c, c.ebp);  // 0042A4E9 push ebp
    Push(c, c.esi);  // 0042A4EA push esi
    Push(c, c.edi);  // 0042A4EB push edi
    c.edi = R32(c.esp + 0x48u);  // 0042A4EC mov edi, [esp+0x48]
    if (c.edi == 0x1u) goto loc_0042A804;  // 0042A4F3 jz 0x0042A804
    Push(c, 0x83AB98u);  // 0042A4F9 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0042A4FE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0042A507);  // 0042A502 call 0x0011EB50
    c.ebx = R32(c.esp + 0x44u);  // 0042A507 mov ebx, [esp+0x44]
    c.eax = c.esp + 0x28u;  // 0042A50B lea eax, [esp+0x28]
    Push(c, c.ebx);  // 0042A50F push ebx
    Push(c, c.eax);  // 0042A510 push eax
    W32(c.esp + 0x44u, 0x0u);  // 0042A511 mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x922B20u), 0x0042A51F);  // 0042A519 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0042A51F mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0042A521 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0042A525 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0042A528 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0042A52C mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0042A52F push 0x00
    c.ecx = c.esp + 0x28u;  // 0042A531 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0042A535 push ecx
    c.edx = c.esp + 0x20u;  // 0042A536 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0042A53A push edx
    W32(c.esp + 0x38u, c.eax);  // 0042A53B mov [esp+0x38], eax
    CallAt(c, R32(0x9222F0u), 0x0042A545);  // 0042A53F call [0x009222F0]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0042A545 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0042A548 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0042A54B lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0042A54F mov esi, eax
    W32(c.esp + 0x3Cu, c.ebp);  // 0042A551 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0042A55A);  // 0042A555 call 0x0011D640
    c.eax = c.esp + 0x28u;  // 0042A55A lea eax, [esp+0x28]
    Push(c, c.ebx);  // 0042A55E push ebx
    Push(c, c.eax);  // 0042A55F push eax
    CallAt(c, R32(0x922BA0u), 0x0042A566);  // 0042A560 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0042A566 mov edx, [eax]
    Push(c, c.ecx);  // 0042A568 push ecx
    c.ecx = c.esp;  // 0042A569 mov ecx, esp
    W32(c.ecx, c.edx);  // 0042A56B mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0042A56D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0042A570 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0042A573 mov [ecx+0x04], edx
    Push(c, c.esi);  // 0042A576 push esi
    W32(c.ecx + 0x8u, c.eax);  // 0042A577 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0042A580);  // 0042A57A call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0042A580 add esp, 0x10
    Push(c, 0x7F60FCu);  // 0042A583 push 0x7F60FC
    c.ecx = c.esp + 0x14u;  // 0042A588 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0042A591);  // 0042A58C call 0x0011EB50
    Push(c, 0x0u);  // 0042A591 push 0x00
    c.ecx = c.esp + 0x14u;  // 0042A593 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0042A597 push ecx
    Push(c, c.esi);  // 0042A598 push esi
    W32(c.esp + 0x48u, 0x1u);  // 0042A599 mov dword ptr [esp+0x48], 0x01
    CallAt(c, R32(0x922548u), 0x0042A5A7);  // 0042A5A1 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0042A5A7 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0042A5AA lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 0042A5AE mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0042A5B7);  // 0042A5B2 call 0x0011D640
    Push(c, 0x7F60ECu);  // 0042A5B7 push 0x7F60EC
    c.ecx = c.esp + 0x14u;  // 0042A5BC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0042A5C5);  // 0042A5C0 call 0x0011EB50
    Push(c, c.ecx);  // 0042A5C5 push ecx
    c.edx = c.esp + 0x14u;  // 0042A5C6 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0042A5CA mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0042A5CC mov [esp+0x18], esp
    Push(c, c.edx);  // 0042A5D0 push edx
    W32(c.esp + 0x44u, 0x2u);  // 0042A5D1 mov dword ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D5E0, 0x0042A5DE);  // 0042A5D9 call 0x0011D5E0
    Push(c, c.esi);  // 0042A5DE push esi
    CallAt(c, R32(0x922B54u), 0x0042A5E5);  // 0042A5DF call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0042A5E5 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0042A5E8 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 0042A5EC mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0042A5F5);  // 0042A5F0 call 0x0011D640
    Push(c, 0x7F4978u);  // 0042A5F5 push 0x7F4978
    c.ecx = c.esp + 0x14u;  // 0042A5FA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0042A603);  // 0042A5FE call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0042A603 lea eax, [esp+0x10]
    W32(c.esp + 0x3Cu, 0x3u);  // 0042A607 mov dword ptr [esp+0x3C], 0x03
    Push(c, c.eax);  // 0042A60F push eax
    Push(c, c.esi);  // 0042A610 push esi
    CallAt(c, R32(0x9225F0u), 0x0042A617);  // 0042A611 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0042A617 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0042A61A lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebp);  // 0042A61E mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x0042A627);  // 0042A622 call 0x0011D640
    c.eax = 0u;  // 0042A627 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x3u)) ? 1u : 0u);  // 0042A62C setl al
    if (c.eax != 0) {  // 0042A631 jz 0x0042A799
        Push(c, 0x83AB98u);  // 0042A637 push 0x83AB98
        c.ecx = c.esp + 0x14u;  // 0042A63C lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0042A645);  // 0042A640 call 0x0011EB50
        c.ecx = c.esp + 0x28u;  // 0042A645 lea ecx, [esp+0x28]
        Push(c, c.ebx);  // 0042A649 push ebx
        Push(c, c.ecx);  // 0042A64A push ecx
        W32(c.esp + 0x44u, 0x4u);  // 0042A64B mov dword ptr [esp+0x44], 0x04
        CallAt(c, R32(0x922B20u), 0x0042A659);  // 0042A653 call [0x00922B20]
        c.edx = R32(c.eax);  // 0042A659 mov edx, [eax]
        W32(c.esp + 0x24u, c.edx);  // 0042A65B mov [esp+0x24], edx
        c.ecx = R32(c.eax + 0x4u);  // 0042A65F mov ecx, [eax+0x04]
        W32(c.esp + 0x28u, c.ecx);  // 0042A662 mov [esp+0x28], ecx
        c.edx = R32(c.eax + 0x8u);  // 0042A666 mov edx, [eax+0x08]
        Push(c, 0x0u);  // 0042A669 push 0x00
        c.eax = c.esp + 0x28u;  // 0042A66B lea eax, [esp+0x28]
        Push(c, c.eax);  // 0042A66F push eax
        c.ecx = c.esp + 0x20u;  // 0042A670 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0042A674 push ecx
        W32(c.esp + 0x38u, c.edx);  // 0042A675 mov [esp+0x38], edx
        CallAt(c, R32(0x9222F0u), 0x0042A67F);  // 0042A679 call [0x009222F0]
        c.edi = c.eax;  // 0042A67F mov edi, eax
        c.esp = c.esp + 0x14u;  // 0042A681 add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 0042A684 lea ecx, [esp+0x10]
        W32(c.esp + 0x14u, c.edi);  // 0042A688 mov [esp+0x14], edi
        W32(c.esp + 0x3Cu, c.ebp);  // 0042A68C mov [esp+0x3C], ebp
        CallAt(c, 0x0011D640, 0x0042A695);  // 0042A690 call 0x0011D640
        c.edx = c.esp + 0x28u;  // 0042A695 lea edx, [esp+0x28]
        Push(c, c.ebx);  // 0042A699 push ebx
        Push(c, c.edx);  // 0042A69A push edx
        CallAt(c, R32(0x922BA0u), 0x0042A6A1);  // 0042A69B call [0x00922BA0]
        c.edx = R32(c.eax);  // 0042A6A1 mov edx, [eax]
        Push(c, c.ecx);  // 0042A6A3 push ecx
        c.ecx = c.esp;  // 0042A6A4 mov ecx, esp
        W32(c.ecx, c.edx);  // 0042A6A6 mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 0042A6A8 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0042A6AB mov eax, [eax+0x08]
        W32(c.ecx + 0x4u, c.edx);  // 0042A6AE mov [ecx+0x04], edx
        Push(c, c.edi);  // 0042A6B1 push edi
        W32(c.ecx + 0x8u, c.eax);  // 0042A6B2 mov [ecx+0x08], eax
        CallAt(c, R32(0x922BA4u), 0x0042A6BB);  // 0042A6B5 call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 0042A6BB add esp, 0x10
        Push(c, 0x7F60D8u);  // 0042A6BE push 0x7F60D8
        c.ecx = c.esp + 0x14u;  // 0042A6C3 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0042A6CC);  // 0042A6C7 call 0x0011EB50
        Push(c, 0x0u);  // 0042A6CC push 0x00
        c.ecx = c.esp + 0x14u;  // 0042A6CE lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0042A6D2 push ecx
        Push(c, c.edi);  // 0042A6D3 push edi
        W32(c.esp + 0x48u, 0x5u);  // 0042A6D4 mov dword ptr [esp+0x48], 0x05
        CallAt(c, R32(0x922548u), 0x0042A6E2);  // 0042A6DC call [0x00922548]
        c.esp = c.esp + 0xCu;  // 0042A6E2 add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 0042A6E5 lea ecx, [esp+0x10]
        W32(c.esp + 0x3Cu, c.ebp);  // 0042A6E9 mov [esp+0x3C], ebp
        CallAt(c, 0x0011D640, 0x0042A6F2);  // 0042A6ED call 0x0011D640
        Push(c, 0x7F60ECu);  // 0042A6F2 push 0x7F60EC
        c.ecx = c.esp + 0x14u;  // 0042A6F7 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0042A700);  // 0042A6FB call 0x0011EB50
        Push(c, c.ecx);  // 0042A700 push ecx
        c.edx = c.esp + 0x14u;  // 0042A701 lea edx, [esp+0x14]
        c.ecx = c.esp;  // 0042A705 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0042A707 mov [esp+0x1C], esp
        Push(c, c.edx);  // 0042A70B push edx
        W32(c.esp + 0x44u, 0x6u);  // 0042A70C mov dword ptr [esp+0x44], 0x06
        CallAt(c, 0x0011D5E0, 0x0042A719);  // 0042A714 call 0x0011D5E0
        Push(c, c.edi);  // 0042A719 push edi
        CallAt(c, R32(0x922B54u), 0x0042A720);  // 0042A71A call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 0042A720 add esp, 0x08
        c.ecx = c.esp + 0x10u;  // 0042A723 lea ecx, [esp+0x10]
        W32(c.esp + 0x3Cu, c.ebp);  // 0042A727 mov [esp+0x3C], ebp
        CallAt(c, 0x0011D640, 0x0042A730);  // 0042A72B call 0x0011D640
        Push(c, 0x7F4978u);  // 0042A730 push 0x7F4978
        c.ecx = c.esp + 0x14u;  // 0042A735 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0042A73E);  // 0042A739 call 0x0011EB50
        c.eax = c.esp + 0x10u;  // 0042A73E lea eax, [esp+0x10]
        Push(c, c.eax);  // 0042A742 push eax
        W32(c.esp + 0x40u, 0x7u);  // 0042A743 mov dword ptr [esp+0x40], 0x07
        Push(c, c.edi);  // 0042A74B push edi
        CallAt(c, R32(0x9225F0u), 0x0042A752);  // 0042A74C call [0x009225F0]
        c.esp = c.esp + 0x8u;  // 0042A752 add esp, 0x08
        c.ecx = c.esp + 0x10u;  // 0042A755 lea ecx, [esp+0x10]
        W32(c.esp + 0x3Cu, c.ebp);  // 0042A759 mov [esp+0x3C], ebp
        CallAt(c, 0x0011D640, 0x0042A762);  // 0042A75D call 0x0011D640
        Push(c, 0x3F000000u);  // 0042A762 push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x0042A76C);  // 0042A767 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0042A76C add esp, 0x04
        c.ecx = c.esp + 0x48u;  // 0042A76F lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 0042A773 push ecx
        c.edx = c.esp + 0x18u;  // 0042A774 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0042A778 push edx
        Push(c, c.ecx);  // 0042A779 push ecx
        c.eax = c.esp;  // 0042A77A mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0042A77C mov [esp+0x24], esp
        Push(c, 0x4240F0u);  // 0042A780 push 0x4240F0
        Push(c, 0x0u);  // 0042A785 push 0x00
        Push(c, 0x0u);  // 0042A787 push 0x00
        Push(c, 0x0u);  // 0042A789 push 0x00
        Push(c, 0x0u);  // 0042A78B push 0x00
        W32(c.eax, c.esi);  // 0042A78D mov [eax], esi
        CallAt(c, 0x0045AD90, 0x0042A794);  // 0042A78F call 0x0045AD90
        c.esp = c.esp + 0x20u;  // 0042A794 add esp, 0x20
        goto loc_0042A7F7;  // 0042A797 jmp 0x0042A7F7
    }
    if (c.edi == 0x3u) {  // 0042A79C jnz 0x0042A7A5
        c.edi = 0x2CD39B10u;  // 0042A79E mov edi, 0x2CD39B10
        goto loc_0042A7B4;  // 0042A7A3 jmp 0x0042A7B4
    }
    c.eax = 0u;  // 0042A7A5 xor eax, eax
    SetLow8(c.eax, (c.edi == 0x4u) ? 1u : 0u);  // 0042A7AA setz al
    c.eax = c.eax + 0x2CD39B16u;  // 0042A7AD add eax, 0x2CD39B16
    c.edi = c.eax;  // 0042A7B2 mov edi, eax
loc_0042A7B4:
    Push(c, 0x3F000000u);  // 0042A7B4 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0042A7BE);  // 0042A7B9 call 0x0011E4F0
    Push(c, 0x10u);  // 0042A7BE push 0x10
    CallAt(c, R32(0x922928u), 0x0042A7C6);  // 0042A7C0 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0042A7C6 add esp, 0x08
    if (c.eax != 0) {  // 0042A7CB jz 0x0042A7E2
        W32(c.eax, 0x7F4B00u);  // 0042A7CD mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x424330u);  // 0042A7D3 mov dword ptr [eax+0x04], 0x424330
        W32(c.eax + 0x8u, c.esi);  // 0042A7DA mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0042A7DD mov [eax+0x0C], edi
        goto loc_0042A7E4;  // 0042A7E0 jmp 0x0042A7E4
    }
    c.eax = 0u;  // 0042A7E2 xor eax, eax
loc_0042A7E4:
    Push(c, 0x0u);  // 0042A7E4 push 0x00
    Push(c, c.eax);  // 0042A7E6 push eax
    Push(c, c.esi);  // 0042A7E7 push esi
    Push(c, 0x0u);  // 0042A7E8 push 0x00
    Push(c, 0x0u);  // 0042A7EA push 0x00
    Push(c, 0x0u);  // 0042A7EC push 0x00
    CallAt(c, R32(0x92216Cu), 0x0042A7F4);  // 0042A7EE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0042A7F4 add esp, 0x18
loc_0042A7F7:
    Push(c, 0x3DCCCCCDu);  // 0042A7F7 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0042A801);  // 0042A7FC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0042A801 add esp, 0x04
loc_0042A804:
    c.ecx = R32(c.esp + 0x34u);  // 0042A804 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 0042A808 pop edi
    c.esi = Pop(c);  // 0042A809 pop esi
    c.ebp = Pop(c);  // 0042A80A pop ebp
    W32(c.fs_base, c.ecx);  // 0042A80B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0042A812 pop ebx
    c.esp = c.esp + 0x30u;  // 0042A813 add esp, 0x30
    return Ret(c);  // 0042A816 ret
}

// BroLvl_prologue_Event2KickDoor_WaitTill_433C30 (00433C30): the texts event2_door, targetname, event2_kick_door, event2_kick_door_trigger, prologue_zone05, Door_Kick_wood; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroLvl_prologue_FindZone_WaitOnObject, Scr_WaitTillArgs; the script interface's 0x9221C4, 0x9221CC, 0x922790, 0x922710, 0x922AB8, 0x922AC0, 0x9223FC, 0x922684, 0x922338, 0x922928, 0x92216C, 0x9224C0, 0x922574, 0x9221DC, 0x9227A8, 0x92268C; an SEH frame
void BroLvl_prologue_Event2KickDoor_WaitTill_433C30(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00433C30 push 0xFFFFFFFF
    Push(c, 0x33C40Eu);  // 00433C32 push 0x33C40E
    c.eax = R32(c.fs_base);  // 00433C37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00433C3D push eax
    W32(c.fs_base, c.esp);  // 00433C3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00433C45 sub esp, 0x38
    Push(c, c.ebx);  // 00433C48 push ebx
    Push(c, c.ebp);  // 00433C49 push ebp
    c.ebp = R32(0x8C59E0u);  // 00433C4A mov ebp, [0x008C59E0]
    Push(c, c.esi);  // 00433C50 push esi
    Push(c, c.edi);  // 00433C51 push edi
    Push(c, 0x7F6738u);  // 00433C52 push 0x7F6738
    c.ecx = c.esp + 0x14u;  // 00433C57 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00433C60);  // 00433C5B call 0x0011EB50
    Push(c, 0x0u);  // 00433C60 push 0x00
    Push(c, 0x0u);  // 00433C62 push 0x00
    Push(c, 0x0u);  // 00433C64 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00433C66 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00433C6A push 0xD786B4C
    Push(c, c.eax);  // 00433C6F push eax
    W32(c.esp + 0x64u, 0x0u);  // 00433C70 mov dword ptr [esp+0x64], 0x00
    CallAt(c, R32(0x9221C4u), 0x00433C7E);  // 00433C78 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00433C7E or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00433C81 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00433C84 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00433C88 mov esi, eax
    W32(c.esp + 0x50u, c.ebx);  // 00433C8A mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00433C93);  // 00433C8E call 0x0011D640
    Push(c, 0x82DDA8u);  // 00433C93 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00433C98 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00433CA1);  // 00433C9C call 0x0011EB50
    Push(c, 0x7F6724u);  // 00433CA1 push 0x7F6724
    c.ecx = c.esp + 0x14u;  // 00433CA6 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, 0x1u);  // 00433CAA mov dword ptr [esp+0x54], 0x01
    CallAt(c, 0x0011EB50, 0x00433CB7);  // 00433CB2 call 0x0011EB50
    Push(c, 0x0u);  // 00433CB7 push 0x00
    Push(c, 0x0u);  // 00433CB9 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00433CBB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00433CBF push ecx
    c.edx = c.esp + 0x1Cu;  // 00433CC0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00433CC4 push edx
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 00433CC5 mov byte ptr [esp+0x60], 0x02
    CallAt(c, R32(0x9221CCu), 0x00433CD0);  // 00433CCA call [0x009221CC]
    c.edi = c.eax;  // 00433CD0 mov edi, eax
    c.esp = c.esp + 0x10u;  // 00433CD2 add esp, 0x10
    if (c.edi == c.ebx) {  // 00433CD7 jnz 0x00433CDB
        c.edi = 0u;  // 00433CD9 xor edi, edi
    }
    c.ecx = c.esp + 0x10u;  // 00433CDB lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00433CDF mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x00433CE9);  // 00433CE4 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00433CE9 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.ebx);  // 00433CED mov [esp+0x50], ebx
    CallAt(c, 0x0011D640, 0x00433CF6);  // 00433CF1 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00433CF6 mov eax, [0x00921CBC]
    c.eax = R32(c.eax + 0x85Cu);  // 00433CFB mov eax, [eax+0x85C]
    Push(c, 0x1u);  // 00433D01 push 0x01
    Push(c, c.eax);  // 00433D03 push eax
    CallAt(c, R32(0x922790u), 0x00433D0A);  // 00433D04 call [0x00922790]
    c.ebx = R32(c.esp + 0x60u);  // 00433D0A mov ebx, [esp+0x60]
    Push(c, 0x70B89A4u);  // 00433D0E push 0x70B89A4
    Push(c, 0x70B89A4u);  // 00433D13 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 00433D18 push 0x70B89A4
    Push(c, c.ebx);  // 00433D1D push ebx
    CallAt(c, R32(0x922710u), 0x00433D24);  // 00433D1E call [0x00922710]
    c.ecx = c.esp + 0x54u;  // 00433D24 lea ecx, [esp+0x54]
    Push(c, c.edi);  // 00433D28 push edi
    Push(c, c.ecx);  // 00433D29 push ecx
    CallAt(c, R32(0x922AB8u), 0x00433D30);  // 00433D2A call [0x00922AB8]
    c.edx = R32(c.eax);  // 00433D30 mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 00433D32 mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 00433D36 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 00433D39 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 00433D3D mov edx, [eax+0x08]
    c.eax = c.esp + 0x5Cu;  // 00433D40 lea eax, [esp+0x5C]
    Push(c, c.edi);  // 00433D44 push edi
    Push(c, c.eax);  // 00433D45 push eax
    W32(c.esp + 0x60u, c.edx);  // 00433D46 mov [esp+0x60], edx
    CallAt(c, R32(0x922AC0u), 0x00433D50);  // 00433D4A call [0x00922AC0]
    c.ecx = R32(c.eax);  // 00433D50 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00433D52 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x4Cu, c.ecx);  // 00433D5A mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00433D5E mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 00433D61 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 00433D65 mov eax, [eax+0x08]
    Push(c, c.ebp);  // 00433D68 push ebp
    c.ecx = c.esp + 0x50u;  // 00433D69 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00433D6D push ecx
    c.edx = c.esp + 0x60u;  // 00433D6E lea edx, [esp+0x60]
    W32(c.esp + 0x5Cu, c.eax);  // 00433D72 mov [esp+0x5C], eax
    Push(c, c.edx);  // 00433D76 push edx
    c.eax = c.esp + 0x4Cu;  // 00433D77 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 00433D7B push eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00433D7C movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00433D82 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00433D88 movss [esp+0x58], xmm0
    CallAt(c, R32(0x9223FCu), 0x00433D94);  // 00433D8E call [0x009223FC]
    c.ecx = R32(0x921CBCu);  // 00433D94 mov ecx, [0x00921CBC]
    c.eax = R32(c.ecx + 0x85Cu);  // 00433D9A mov eax, [ecx+0x85C]
    c.edx = c.esp + 0x50u;  // 00433DA0 lea edx, [esp+0x50]
    Push(c, c.edx);  // 00433DA4 push edx
    Push(c, c.eax);  // 00433DA5 push eax
    CallAt(c, R32(0x922684u), 0x00433DAC);  // 00433DA6 call [0x00922684]
    c.esp = c.esp + 0x40u;  // 00433DAC add esp, 0x40
    c.eax = 0x32304Cu;  // 00433DAF mov eax, 0x32304C
    Push(c, c.eax);  // 00433DB4 push eax
    Push(c, c.ecx);  // 00433DB5 push ecx
    c.ecx = R32(0x921CBCu);  // 00433DB6 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x85Cu);  // 00433DBC mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 00433DC2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00433DC4 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00433DC8 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00433DCF);  // 00433DCA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00433DCF add esp, 0x08
    Push(c, 0x7F6708u);  // 00433DD2 push 0x7F6708
    c.ecx = c.esp + 0x18u;  // 00433DD7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00433DE0);  // 00433DDB call 0x0011EB50
    Push(c, 0x0u);  // 00433DE0 push 0x00
    Push(c, 0x0u);  // 00433DE2 push 0x00
    Push(c, 0x0u);  // 00433DE4 push 0x00
    c.eax = c.esp + 0x20u;  // 00433DE6 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00433DEA push 0xD786B4C
    Push(c, c.eax);  // 00433DEF push eax
    W32(c.esp + 0x64u, 0x3u);  // 00433DF0 mov dword ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221C4u), 0x00433DFE);  // 00433DF8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00433DFE add esp, 0x14
    c.edi = c.eax;  // 00433E01 mov edi, eax
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00433E03 mov dword ptr [esp+0x50], 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 00433E0B lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x00433E14);  // 00433E0F call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00433E14 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00433E19 push eax
    Push(c, c.ecx);  // 00433E1A push ecx
    c.eax = c.esp;  // 00433E1B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00433E1D mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 00433E21 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00433E28);  // 00433E23 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 00433E28 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00433E2D add esp, 0x08
    if (c.eax != 0) {  // 00433E32 jz 0x00433E39
        c.edi = c.eax + 0x4u;  // 00433E34 lea edi, [eax+0x04]
        goto loc_00433E3B;  // 00433E37 jmp 0x00433E3B
    }
    c.edi = 0u;  // 00433E39 xor edi, edi
loc_00433E3B:
    Push(c, c.ecx);  // 00433E3B push ecx
    c.ecx = c.esp;  // 00433E3C mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00433E3E mov [esp+0x18], esp
    Push(c, 0x7F66F8u);  // 00433E42 push 0x7F66F8
    CallAt(c, 0x0011EB50, 0x00433E4C);  // 00433E47 call 0x0011EB50
    Push(c, c.ecx);  // 00433E4C push ecx
    c.ecx = R32(c.edi);  // 00433E4D mov ecx, [edi]
    c.eax = c.esp;  // 00433E4F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00433E51 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00433E55 mov [eax], ecx
    CallAt(c, 0x00421760, 0x00433E5C);  // 00433E57 call 0x00421760
    c.edx = R32(0x921CBCu);  // 00433E5C mov edx, [0x00921CBC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x858u)));  // 00433E62 mov al, byte ptr [edx+0x858]
    c.esp = c.esp + 0x8u;  // 00433E68 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00433EE3;  // 00433E6D jnz 0x00433EE3
    Push(c, 0x1u);  // 00433E6F push 0x01
    Push(c, 0x6DDF84D0u);  // 00433E71 push 0x6DDF84D0
    CallAt(c, R32(0x922338u), 0x00433E7C);  // 00433E76 call [0x00922338]
    c.eax = R32(0x921CBCu);  // 00433E7C mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00433E81 add esp, 0x08
    if (c.eax != 0) {  // 00433E86 jz 0x00433E8D
        c.eax = c.eax + 0x4u;  // 00433E88 add eax, 0x04
        goto loc_00433E8F;  // 00433E8B jmp 0x00433E8F
    }
    c.eax = 0u;  // 00433E8D xor eax, eax
loc_00433E8F:
    LoadSS(c, 0, R32(0x83EB20u));  // 00433E8F movss xmm0, dword ptr [0x0083EB20]
    c.edi = R32(c.eax);  // 00433E97 mov edi, [eax]
    Push(c, 0x14u);  // 00433E99 push 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00433E9B movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x00433EA7);  // 00433EA1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00433EA7 add esp, 0x04
    if (c.eax != 0) {  // 00433EAC jz 0x00433ECE
        c.ecx = R32(c.esp + 0x14u);  // 00433EAE mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4A58u);  // 00433EB2 mov dword ptr [eax], 0x7F4A58
        W32(c.eax + 0x4u, 0x42FBD0u);  // 00433EB8 mov dword ptr [eax+0x04], 0x42FBD0
        W32(c.eax + 0x8u, c.edi);  // 00433EBF mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x58763228u);  // 00433EC2 mov dword ptr [eax+0x0C], 0x58763228
        W32(c.eax + 0x10u, c.ecx);  // 00433EC9 mov [eax+0x10], ecx
        goto loc_00433ED0;  // 00433ECC jmp 0x00433ED0
    }
    c.eax = 0u;  // 00433ECE xor eax, eax
loc_00433ED0:
    Push(c, 0x0u);  // 00433ED0 push 0x00
    Push(c, c.eax);  // 00433ED2 push eax
    Push(c, c.edi);  // 00433ED3 push edi
    Push(c, 0x0u);  // 00433ED4 push 0x00
    Push(c, 0x0u);  // 00433ED6 push 0x00
    Push(c, 0x0u);  // 00433ED8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00433EE0);  // 00433EDA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00433EE0 add esp, 0x18
loc_00433EE3:
    c.edx = R32(0x921CBCu);  // 00433EE3 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x85Cu);  // 00433EE9 mov eax, [edx+0x85C]
    Push(c, c.ebp);  // 00433EEF push ebp
    c.ecx = c.esp + 0x28u;  // 00433EF0 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00433EF4 push ecx
    c.edx = c.esp + 0x38u;  // 00433EF5 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00433EF9 push edx
    Push(c, 0x13C3D9C2u);  // 00433EFA push 0x13C3D9C2
    Push(c, c.eax);  // 00433EFF push eax
    CallAt(c, R32(0x9224C0u), 0x00433F06);  // 00433F00 call [0x009224C0]
    c.esp = c.esp + 0x10u;  // 00433F06 add esp, 0x10
    c.eax = c.esp;  // 00433F09 mov eax, esp
    W32(c.eax, 0x0u);  // 00433F0B mov dword ptr [eax], 0x00
    W32(c.esp + 0x18u, c.esp);  // 00433F11 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00433F15 push ecx
    c.eax = c.esp;  // 00433F16 mov eax, esp
    W32(c.eax, 0x0u);  // 00433F18 mov dword ptr [eax], 0x00
    W32(c.esp + 0x1Cu, c.esp);  // 00433F1E mov [esp+0x1C], esp
    c.eax = 0x34280Bu;  // 00433F22 mov eax, 0x34280B
    Push(c, c.eax);  // 00433F27 push eax
    c.ecx = 0x13C3D9C2u;  // 00433F28 mov ecx, 0x13C3D9C2
    Push(c, c.ecx);  // 00433F2D push ecx
    Push(c, c.ecx);  // 00433F2E push ecx
    c.ecx = R32(0x921CBCu);  // 00433F2F mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x85Cu);  // 00433F35 mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 00433F3B mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00433F3D mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00433F41 mov [eax], edx
    CallAt(c, 0x0011E650, 0x00433F48);  // 00433F43 call 0x0011E650
    c.eax = R32(0x921CBCu);  // 00433F48 mov eax, [0x00921CBC]
    c.eax = R32(c.eax + 0x85Cu);  // 00433F4D mov eax, [eax+0x85C]
    Push(c, 0x0u);  // 00433F53 push 0x00
    Push(c, c.eax);  // 00433F55 push eax
    CallAt(c, R32(0x922790u), 0x00433F5C);  // 00433F56 call [0x00922790]
    Push(c, c.esi);  // 00433F5C push esi
    CallAt(c, R32(0x922574u), 0x00433F63);  // 00433F5D call [0x00922574]
    c.esp = c.esp + 0x20u;  // 00433F63 add esp, 0x20
    Push(c, 0x7F62BCu);  // 00433F66 push 0x7F62BC
    c.ecx = c.esp + 0x18u;  // 00433F6B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00433F74);  // 00433F6F call 0x0011EB50
    Push(c, 0x0u);  // 00433F74 push 0x00
    Push(c, 0x0u);  // 00433F76 push 0x00
    Push(c, 0x0u);  // 00433F78 push 0x00
    c.ecx = c.esp + 0x20u;  // 00433F7A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00433F7E push ecx
    Push(c, c.esi);  // 00433F7F push esi
    W32(c.esp + 0x64u, 0x4u);  // 00433F80 mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221DCu), 0x00433F8E);  // 00433F88 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00433F8E add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00433F91 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00433F95 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00433FA2);  // 00433F9D call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 00433FA2 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 00433FA5 movss xmm1, dword ptr [0x0083EB64]
    Push(c, 0x0u);  // 00433FAD push 0x00
    Push(c, 0x3E19999Au);  // 00433FAF push 0x3E19999A
    Push(c, 0x3ECCCCCDu);  // 00433FB4 push 0x3ECCCCCD
    c.edx = c.esp + 0x48u;  // 00433FB9 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00433FBD push edx
    Push(c, c.esi);  // 00433FBE push esi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00433FBF movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00433FC5 movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00433FCB movss [esp+0x58], xmm0
    CallAt(c, R32(0x9227A8u), 0x00433FD7);  // 00433FD1 call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 00433FD7 add esp, 0x14
    c.eax = 0xAE6D9D1Du;  // 00433FDA mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 00433FDF push eax
    Push(c, c.ecx);  // 00433FE0 push ecx
    c.eax = c.esp;  // 00433FE1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00433FE3 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00433FE7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00433FEE);  // 00433FE9 call 0x0011E570
    c.eax = R32(0x921CD0u);  // 00433FEE mov eax, [0x00921CD0]
    c.ecx = R32(0x921CBCu);  // 00433FF3 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x85Cu);  // 00433FF9 mov edx, [ecx+0x85C]
    Push(c, c.eax);  // 00433FFF push eax
    Push(c, c.edx);  // 00434000 push edx
    CallAt(c, R32(0x92268Cu), 0x00434007);  // 00434001 call [0x0092268C]
    Push(c, 0x738B1A5u);  // 00434007 push 0x738B1A5
    Push(c, 0xC1165808u);  // 0043400C push 0xC1165808
    Push(c, 0x70B89A4u);  // 00434011 push 0x70B89A4
    Push(c, c.ebx);  // 00434016 push ebx
    CallAt(c, R32(0x922710u), 0x0043401D);  // 00434017 call [0x00922710]
    c.eax = R32(0x921CBCu);  // 0043401D mov eax, [0x00921CBC]
    c.esp = c.esp + 0x20u;  // 00434022 add esp, 0x20
    if (c.eax != 0) {  // 00434027 jz 0x0043402E
        c.eax = c.eax + 0x4u;  // 00434029 add eax, 0x04
        goto loc_00434030;  // 0043402C jmp 0x00434030
    }
    c.eax = 0u;  // 0043402E xor eax, eax
loc_00434030:
    c.esi = R32(c.eax);  // 00434030 mov esi, [eax]
    Push(c, 0xCu);  // 00434032 push 0x0C
    CallAt(c, R32(0x922928u), 0x0043403A);  // 00434034 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0043403A add esp, 0x04
    if (c.eax != 0) {  // 0043403F jz 0x00434053
        W32(c.eax, 0x7F5BA0u);  // 00434041 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x426EA0u);  // 00434047 mov dword ptr [eax+0x04], 0x426EA0
        W32(c.eax + 0x8u, c.esi);  // 0043404E mov [eax+0x08], esi
        goto loc_00434055;  // 00434051 jmp 0x00434055
    }
    c.eax = 0u;  // 00434053 xor eax, eax
loc_00434055:
    Push(c, 0x0u);  // 00434055 push 0x00
    Push(c, c.eax);  // 00434057 push eax
    Push(c, c.esi);  // 00434058 push esi
    Push(c, 0x0u);  // 00434059 push 0x00
    Push(c, 0x0u);  // 0043405B push 0x00
    Push(c, 0x0u);  // 0043405D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00434065);  // 0043405F call [0x0092216C]
    c.ecx = R32(c.esp + 0x60u);  // 00434065 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x18u;  // 00434069 add esp, 0x18
    c.edi = Pop(c);  // 0043406C pop edi
    c.esi = Pop(c);  // 0043406D pop esi
    c.ebp = Pop(c);  // 0043406E pop ebp
    W32(c.fs_base, c.ecx);  // 0043406F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00434076 pop ebx
    c.esp = c.esp + 0x44u;  // 00434077 add esp, 0x44
    return Ret(c);  // 0043407A ret
}

// BroLvl_prologue_Event4TigerBomb_WaitTill_436120 (00436120): the texts event4_tiger1, script_model, prologue_vehicles02, explosive_pack, event4_use_bomb, Plant_Bomb, done; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait, BroLvl_prologue_Event4TigerDeath; the script interface's 0x9221C4, 0x9222F0, 0x922494, 0x922548, 0x922BA0, 0x922288, 0x92228C, 0x922B20, 0x922B24, 0x922BA4, 0x9221DC, 0x9222BC, 0x922544, 0x922540; an SEH frame
void BroLvl_prologue_Event4TigerBomb_WaitTill_436120(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00436120 push 0xFFFFFFFF
    Push(c, 0x33C69Au);  // 00436122 push 0x33C69A
    c.eax = R32(c.fs_base);  // 00436127 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043612D push eax
    W32(c.fs_base, c.esp);  // 0043612E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00436135 sub esp, 0x38
    Push(c, c.ebx);  // 00436138 push ebx
    Push(c, c.ebp);  // 00436139 push ebp
    Push(c, c.esi);  // 0043613A push esi
    Push(c, c.edi);  // 0043613B push edi
    Push(c, 0x7F6418u);  // 0043613C push 0x7F6418
    c.ecx = c.esp + 0x14u;  // 00436141 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0043614A);  // 00436145 call 0x0011EB50
    Push(c, 0x0u);  // 0043614A push 0x00
    Push(c, 0x0u);  // 0043614C push 0x00
    Push(c, 0x0u);  // 0043614E push 0x00
    c.eax = c.esp + 0x1Cu;  // 00436150 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00436154 push 0xD786B4C
    Push(c, c.eax);  // 00436159 push eax
    W32(c.esp + 0x64u, 0x0u);  // 0043615A mov dword ptr [esp+0x64], 0x00
    CallAt(c, R32(0x9221C4u), 0x00436168);  // 00436162 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00436168 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0043616B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0043616E lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00436172 mov ebx, eax
    W32(c.esp + 0x50u, c.edi);  // 00436174 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0043617D);  // 00436178 call 0x0011D640
    Push(c, 0x83AB98u);  // 0043617D push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 00436182 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0043618B);  // 00436186 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0043618B xorps xmm0, xmm0
    Push(c, 0x0u);  // 0043618E push 0x00
    c.ecx = c.esp + 0x34u;  // 00436190 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00436194 push ecx
    c.edx = c.esp + 0x18u;  // 00436195 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00436199 push edx
    W32(c.esp + 0x5Cu, 0x1u);  // 0043619A mov dword ptr [esp+0x5C], 0x01
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004361A2 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004361A8 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004361AE movss [esp+0x44], xmm0
    CallAt(c, R32(0x9222F0u), 0x004361BA);  // 004361B4 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 004361BA add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004361BD lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004361C1 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 004361C3 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x004361CC);  // 004361C7 call 0x0011D640
    Push(c, 0x7F6A20u);  // 004361CC push 0x7F6A20
    c.ecx = c.esp + 0x14u;  // 004361D1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004361DA);  // 004361D5 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 004361DA lea eax, [esp+0x10]
    Push(c, c.eax);  // 004361DE push eax
    W32(c.esp + 0x54u, 0x2u);  // 004361DF mov dword ptr [esp+0x54], 0x02
    CallAt(c, R32(0x922494u), 0x004361ED);  // 004361E7 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 004361ED add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 004361F0 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 004361F4 mov ebp, eax
    W32(c.esp + 0x50u, c.edi);  // 004361F6 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x004361FF);  // 004361FA call 0x0011D640
    Push(c, 0x7F6A10u);  // 004361FF push 0x7F6A10
    c.ecx = c.esp + 0x14u;  // 00436204 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0043620D);  // 00436208 call 0x0011EB50
    Push(c, c.ebp);  // 0043620D push ebp
    c.ecx = c.esp + 0x14u;  // 0043620E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00436212 push ecx
    Push(c, c.esi);  // 00436213 push esi
    W32(c.esp + 0x5Cu, 0x3u);  // 00436214 mov dword ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x922548u), 0x00436222);  // 0043621C call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00436222 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00436225 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.edi);  // 00436229 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00436232);  // 0043622D call 0x0011D640
    c.edx = c.esp + 0x3Cu;  // 00436232 lea edx, [esp+0x3C]
    Push(c, c.ebx);  // 00436236 push ebx
    Push(c, c.edx);  // 00436237 push edx
    CallAt(c, R32(0x922BA0u), 0x0043623E);  // 00436238 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0043623E mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00436240 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x20u, c.ecx);  // 00436248 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0043624C mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0043624F mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00436253 mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.eax);  // 00436256 mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0043625A movss [esp+0x2C], xmm0
    c.ecx = c.esp + 0x20u;  // 00436260 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00436264 push ecx
    c.edx = c.esp + 0x30u;  // 00436265 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00436269 push edx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0043626A movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00436270 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922288u), 0x0043627C);  // 00436276 call [0x00922288]
    c.eax = R32(c.esp + 0x34u);  // 0043627C mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 00436280 mov ecx, [esp+0x38]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00436284 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB60u));  // 0043628A addss xmm0, [0x0083EB60]
    c.edx = R32(c.esp + 0x3Cu);  // 00436292 mov edx, [esp+0x3C]
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00436296 movss xmm1, dword ptr [esp+0x30]
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 0043629C movss xmm2, dword ptr [esp+0x28]
    W32(c.esp + 0x40u, c.eax);  // 004362A2 mov [esp+0x40], eax
    c.eax = c.esp + 0x4Cu;  // 004362A6 lea eax, [esp+0x4C]
    W32(c.esp + 0x44u, c.ecx);  // 004362AA mov [esp+0x44], ecx
    Push(c, c.eax);  // 004362AE push eax
    c.ecx = c.esp + 0x38u;  // 004362AF lea ecx, [esp+0x38]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004362B3 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004362B9 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 004362C1 push ecx
    W32(c.esp + 0x50u, c.edx);  // 004362C2 mov [esp+0x50], edx
    W32(c.esp + 0x54u, c.xmm[2].u[0]);  // 004362C6 movss [esp+0x54], xmm2
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 004362CC movss [esp+0x5C], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004362D2 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004362D8 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004362DE movss [esp+0x44], xmm0
    CallAt(c, R32(0x92228Cu), 0x004362EA);  // 004362E4 call [0x0092228C]
    c.edx = R32(c.esp + 0x3Cu);  // 004362EA mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 004362EE mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 004362F2 mov ecx, [esp+0x44]
    W32(c.esp + 0x30u, c.edx);  // 004362F6 mov [esp+0x30], edx
    c.edx = c.esp + 0x54u;  // 004362FA lea edx, [esp+0x54]
    Push(c, c.ebx);  // 004362FE push ebx
    Push(c, c.edx);  // 004362FF push edx
    W32(c.esp + 0x3Cu, c.eax);  // 00436300 mov [esp+0x3C], eax
    W32(c.esp + 0x40u, c.ecx);  // 00436304 mov [esp+0x40], ecx
    CallAt(c, R32(0x922B20u), 0x0043630E);  // 00436308 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0043630E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00436310 mov edx, [eax+0x04]
    LoadSS(c, 0, R32(0x83EC30u));  // 00436313 movss xmm0, dword ptr [0x0083EC30]
    LoadSS(c, 3, R32(c.esp + 0x58u));  // 0043631B movss xmm3, dword ptr [esp+0x58]
    LoadSS(c, 4, R32(c.esp + 0x54u));  // 00436321 movss xmm4, dword ptr [esp+0x54]
    LoadSS(c, 5, R32(c.esp + 0x50u));  // 00436327 movss xmm5, dword ptr [esp+0x50]
    LoadSS(c, 1, R32(0x83F048u));  // 0043632D movss xmm1, dword ptr [0x0083F048]
    c.eax = R32(c.eax + 0x8u);  // 00436335 mov eax, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 00436338 movss xmm2, dword ptr [esp+0x40]
    LoadSS(c, 6, R32(c.esp + 0x3Cu));  // 0043633E movss xmm6, dword ptr [esp+0x3C]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00436344 mulss xmm3, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00436348 mulss xmm4, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 0043634C mulss xmm5, xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00436350 movss xmm0, dword ptr [esp+0x38]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00436356 mulss xmm2, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0043635A mulss xmm0, xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 0043635E mulss xmm6, xmm1
    W32(c.esp + 0x44u, c.ecx);  // 00436362 mov [esp+0x44], ecx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 00436366 addss xmm0, [esp+0x44]
    W32(c.esp + 0x4Cu, c.eax);  // 0043636C mov [esp+0x4C], eax
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00436370 movss xmm1, dword ptr [esp+0x4C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00436376 addss xmm1, xmm2
    W32(c.esp + 0x48u, c.edx);  // 0043637A mov [esp+0x48], edx
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 0043637E movss xmm2, dword ptr [esp+0x48]
    c.esp = c.esp + 0x14u;  // 00436384 add esp, 0x14
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 00436387 addss xmm0, xmm5
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0043638B addss xmm2, xmm6
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0043638F movss [esp+0x3C], xmm0
    c.edx = R32(c.esp + 0x3Cu);  // 00436395 mov edx, [esp+0x3C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00436399 addss xmm2, xmm4
    c.ecx = c.esp;  // 0043639D mov ecx, esp
    W32(c.ecx, c.edx);  // 0043639F mov [ecx], edx
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 004363A1 movss [esp+0x40], xmm2
    c.eax = R32(c.esp + 0x40u);  // 004363A7 mov eax, [esp+0x40]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 004363AB addss xmm1, xmm3
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 004363AF movss [esp+0x44], xmm1
    c.edx = R32(c.esp + 0x44u);  // 004363B5 mov edx, [esp+0x44]
    W32(c.ecx + 0x4u, c.eax);  // 004363B9 mov [ecx+0x04], eax
    Push(c, c.esi);  // 004363BC push esi
    W32(c.ecx + 0x8u, c.edx);  // 004363BD mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x004363C6);  // 004363C0 call [0x00922B24]
    LoadSS(c, 0, R32(0x7F6A0Cu));  // 004363C6 movss xmm0, dword ptr [0x007F6A0C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004363CE movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F6A08u));  // 004363D4 movss xmm0, dword ptr [0x007F6A08]
    c.ecx = R32(c.esp + 0x40u);  // 004363DC mov ecx, [esp+0x40]
    c.esp = c.esp + 0x4u;  // 004363E0 add esp, 0x04
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004363E3 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EB64u));  // 004363E9 movss xmm0, dword ptr [0x0083EB64]
    c.edx = R32(c.esp + 0x40u);  // 004363F1 mov edx, [esp+0x40]
    c.eax = c.esp;  // 004363F5 mov eax, esp
    W32(c.eax, c.ecx);  // 004363F7 mov [eax], ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004363F9 movss [esp+0x44], xmm0
    c.ecx = R32(c.esp + 0x44u);  // 004363FF mov ecx, [esp+0x44]
    W32(c.eax + 0x4u, c.edx);  // 00436403 mov [eax+0x04], edx
    Push(c, c.esi);  // 00436406 push esi
    W32(c.eax + 0x8u, c.ecx);  // 00436407 mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x00436410);  // 0043640A call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00436410 add esp, 0x10
    Push(c, 0x7F4D9Cu);  // 00436413 push 0x7F4D9C
    c.ecx = c.esp + 0x14u;  // 00436418 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00436421);  // 0043641C call 0x0011EB50
    Push(c, 0x0u);  // 00436421 push 0x00
    Push(c, 0x0u);  // 00436423 push 0x00
    Push(c, 0x0u);  // 00436425 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00436427 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0043642B push 0xD786B4C
    Push(c, c.edx);  // 00436430 push edx
    W32(c.esp + 0x64u, 0x4u);  // 00436431 mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221C4u), 0x0043643F);  // 00436439 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0043643F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00436442 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00436446 mov ebx, eax
    W32(c.esp + 0x50u, c.edi);  // 00436448 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00436451);  // 0043644C call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00436451 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00436456 push eax
    Push(c, c.ecx);  // 00436457 push ecx
    c.eax = c.esp;  // 00436458 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0043645A mov [esp+0x18], esp
    W32(c.eax, c.ebx);  // 0043645E mov [eax], ebx
    CallAt(c, 0x0011E570, 0x00436465);  // 00436460 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00436465 add esp, 0x08
    Push(c, 0x7F69FCu);  // 00436468 push 0x7F69FC
    c.ecx = c.esp + 0x14u;  // 0043646D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00436476);  // 00436471 call 0x0011EB50
    Push(c, 0x0u);  // 00436476 push 0x00
    Push(c, 0x0u);  // 00436478 push 0x00
    Push(c, 0x0u);  // 0043647A push 0x00
    c.eax = c.esp + 0x1Cu;  // 0043647C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00436480 push eax
    Push(c, c.esi);  // 00436481 push esi
    W32(c.esp + 0x64u, 0x5u);  // 00436482 mov dword ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9221DCu), 0x00436490);  // 0043648A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00436490 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00436493 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.edi);  // 00436497 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x004364A0);  // 0043649B call 0x0011D640
    Push(c, 0x83AE34u);  // 004364A0 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004364A5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004364AE);  // 004364A9 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 004364AE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004364B2 push ecx
    Push(c, 0x4u);  // 004364B3 push 0x04
    W32(c.esp + 0x58u, 0x6u);  // 004364B5 mov dword ptr [esp+0x58], 0x06
    CallAt(c, R32(0x9222BCu), 0x004364C3);  // 004364BD call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004364C3 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004364C6 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.edi);  // 004364CA mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x004364D3);  // 004364CE call 0x0011D640
    Push(c, 0x0u);  // 004364D3 push 0x00
    Push(c, c.esi);  // 004364D5 push esi
    CallAt(c, R32(0x922544u), 0x004364DC);  // 004364D6 call [0x00922544]
    Push(c, 0x3DCCCCCDu);  // 004364DC push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004364E6);  // 004364E1 call 0x0011E4F0
    Push(c, c.ebx);  // 004364E6 push ebx
    CallAt(c, R32(0x922540u), 0x004364ED);  // 004364E7 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 004364ED add esp, 0x0C
    c.eax = c.esp;  // 004364F0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004364F2 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004364F6 mov [eax], esi
    CallAt(c, 0x0042E4A0, 0x004364FD);  // 004364F8 call 0x0042E4A0
    c.ecx = R32(c.esp + 0x4Cu);  // 004364FD mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x4u;  // 00436501 add esp, 0x04
    c.edi = Pop(c);  // 00436504 pop edi
    c.esi = Pop(c);  // 00436505 pop esi
    c.ebp = Pop(c);  // 00436506 pop ebp
    W32(c.fs_base, c.ecx);  // 00436507 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0043650E pop ebx
    c.esp = c.esp + 0x44u;  // 0043650F add esp, 0x44
    return Ret(c);  // 00436512 ret
}

// BroLvl_prologue_JeepPassengerDrones_Wait_43DA10 (0043DA10): the texts jeeppass, script_origin, event1_drones1b, shermans_go, event1_drones; calls ScriptString_FromText, ScriptString_Copy, ScriptString_Release, Scr_StartThread_ent_ent_hash_str_ent_ent_b_PROLOGUE, Scr_StartThread_ent_str_PROLOGUE, Scr_Wait, Scr_HashName, Scr_GetArgStrings, ScrField_script_increment, Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, Mission_WaitForMessage, Scr_Free; the script interface's 0x922C44, 0x922B20, 0x9222F0, 0x922BA4, 0x9221A4; an SEH frame
void BroLvl_prologue_JeepPassengerDrones_Wait_43DA10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0043DA10 push 0xFFFFFFFF
    Push(c, 0x33C947u);  // 0043DA12 push 0x33C947
    c.eax = R32(c.fs_base);  // 0043DA17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043DA1D push eax
    W32(c.fs_base, c.esp);  // 0043DA1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 0043DA25 sub esp, 0x3C
    Push(c, c.ebx);  // 0043DA28 push ebx
    Push(c, c.ebp);  // 0043DA29 push ebp
    Push(c, c.esi);  // 0043DA2A push esi
    Push(c, c.edi);  // 0043DA2B push edi
    Push(c, 0x7F72B8u);  // 0043DA2C push 0x7F72B8
    c.ecx = c.esp + 0x18u;  // 0043DA31 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0043DA3A);  // 0043DA35 call 0x0011EB50
    Push(c, c.ecx);  // 0043DA3A push ecx
    c.eax = c.esp + 0x18u;  // 0043DA3B lea eax, [esp+0x18]
    c.ecx = c.esp;  // 0043DA3F mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0043DA41 mov [esp+0x20], esp
    c.ebx = 0u;  // 0043DA45 xor ebx, ebx
    Push(c, c.eax);  // 0043DA47 push eax
    W32(c.esp + 0x5Cu, c.ebx);  // 0043DA48 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D5E0, 0x0043DA51);  // 0043DA4C call 0x0011D5E0
    c.esi = R32(c.esp + 0x60u);  // 0043DA51 mov esi, [esp+0x60]
    Push(c, c.esi);  // 0043DA55 push esi
    CallAt(c, R32(0x922C44u), 0x0043DA5C);  // 0043DA56 call [0x00922C44]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0043DA5C or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0043DA5F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0043DA62 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebp);  // 0043DA66 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x0043DA6F);  // 0043DA6A call 0x0011D640
    Push(c, 0x83AB88u);  // 0043DA6F push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 0043DA74 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0043DA7D);  // 0043DA78 call 0x0011EB50
    c.ecx = c.esp + 0x40u;  // 0043DA7D lea ecx, [esp+0x40]
    Push(c, c.esi);  // 0043DA81 push esi
    Push(c, c.ecx);  // 0043DA82 push ecx
    W32(c.esp + 0x5Cu, 0x1u);  // 0043DA83 mov dword ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x922B20u), 0x0043DA91);  // 0043DA8B call [0x00922B20]
    c.edx = R32(c.eax);  // 0043DA91 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0043DA93 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0043DA97 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0043DA9A mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0043DA9E mov edx, [eax+0x08]
    Push(c, c.ebx);  // 0043DAA1 push ebx
    c.eax = c.esp + 0x34u;  // 0043DAA2 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0043DAA6 push eax
    c.ecx = c.esp + 0x24u;  // 0043DAA7 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0043DAAB push ecx
    W32(c.esp + 0x44u, c.edx);  // 0043DAAC mov [esp+0x44], edx
    CallAt(c, R32(0x9222F0u), 0x0043DAB6);  // 0043DAB0 call [0x009222F0]
    c.edi = c.eax;  // 0043DAB6 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0043DAB8 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0043DABB lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.edi);  // 0043DABF mov [esp+0x18], edi
    W32(c.esp + 0x54u, c.ebp);  // 0043DAC3 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x0043DACC);  // 0043DAC7 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 0043DACC xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x7F72B4u));  // 0043DACF movss xmm1, dword ptr [0x007F72B4]
    c.esp = c.esp - 0xCu;  // 0043DAD7 sub esp, 0x0C
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0043DADA movss [esp+0x34], xmm0
    c.eax = R32(c.esp + 0x34u);  // 0043DAE0 mov eax, [esp+0x34]
    c.edx = c.esp;  // 0043DAE4 mov edx, esp
    W32(c.edx, c.eax);  // 0043DAE6 mov [edx], eax
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 0043DAE8 movss [esp+0x38], xmm1
    c.ecx = R32(c.esp + 0x38u);  // 0043DAEE mov ecx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0043DAF2 movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 0043DAF8 mov eax, [esp+0x3C]
    W32(c.edx + 0x4u, c.ecx);  // 0043DAFC mov [edx+0x04], ecx
    Push(c, c.edi);  // 0043DAFF push edi
    W32(c.edx + 0x8u, c.eax);  // 0043DB00 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0043DB09);  // 0043DB03 call [0x00922BA4]
    c.eax = R32(0x921CBCu);  // 0043DB09 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 0043DB0E add esp, 0x10
    if (c.eax != c.ebx) {  // 0043DB13 jz 0x0043DB1A
        c.ecx = c.eax + 0x4u;  // 0043DB15 lea ecx, [eax+0x04]
        goto loc_0043DB1C;  // 0043DB18 jmp 0x0043DB1C
    }
    c.ecx = 0u;  // 0043DB1A xor ecx, ecx
loc_0043DB1C:
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0043DB1C mov dl, byte ptr [0x00922ED0]
    c.eax = c.esp + 0x13u;  // 0043DB22 lea eax, [esp+0x13]
    Push(c, c.eax);  // 0043DB26 push eax
    Push(c, 0x922E84u);  // 0043DB27 push 0x922E84
    W8(c.esp + 0x1Bu, uint8_t((c.edx & 0xFF)));  // 0043DB2C mov byte ptr [esp+0x1B], dl
    c.edx = c.esp + 0x20u;  // 0043DB30 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0043DB34 push edx
    Push(c, 0x922E90u);  // 0043DB35 push 0x922E90
    c.eax = c.esp + 0x24u;  // 0043DB3A lea eax, [esp+0x24]
    Push(c, c.eax);  // 0043DB3E push eax
    c.edx = c.esp + 0x70u;  // 0043DB3F lea edx, [esp+0x70]
    Push(c, c.edx);  // 0043DB43 push edx
    Push(c, c.ecx);  // 0043DB44 push ecx
    c.ecx = R32(c.ecx);  // 0043DB45 mov ecx, [ecx]
    c.eax = c.esp;  // 0043DB47 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0043DB49 mov [esp+0x38], esp
    Push(c, 0x4380A0u);  // 0043DB4D push 0x4380A0
    Push(c, c.ebx);  // 0043DB52 push ebx
    Push(c, c.ebx);  // 0043DB53 push ebx
    Push(c, c.ebx);  // 0043DB54 push ebx
    Push(c, c.ebx);  // 0043DB55 push ebx
    W32(c.esp + 0x44u, 0x6A6DE2Fu);  // 0043DB56 mov dword ptr [esp+0x44], 0x6A6DE2F
    W32(c.eax, c.ecx);  // 0043DB5E mov [eax], ecx
    CallAt(c, 0x0045AA30, 0x0043DB65);  // 0043DB60 call 0x0045AA30
    c.eax = R32(0x921CBCu);  // 0043DB65 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x30u;  // 0043DB6A add esp, 0x30
    if (c.eax != c.ebx) {  // 0043DB6F jz 0x0043DB76
        c.edi = c.eax + 0x4u;  // 0043DB71 lea edi, [eax+0x04]
        goto loc_0043DB78;  // 0043DB74 jmp 0x0043DB78
    }
    c.edi = 0u;  // 0043DB76 xor edi, edi
loc_0043DB78:
    Push(c, 0x7F72A4u);  // 0043DB78 push 0x7F72A4
    c.ecx = c.esp + 0x60u;  // 0043DB7D lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x0043DB86);  // 0043DB81 call 0x0011EB50
    c.edx = R32(c.edi);  // 0043DB86 mov edx, [edi]
    Push(c, c.eax);  // 0043DB88 push eax
    Push(c, c.ecx);  // 0043DB89 push ecx
    c.eax = c.esp;  // 0043DB8A mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0043DB8C mov [esp+0x24], esp
    Push(c, 0x135ED0u);  // 0043DB90 push 0x135ED0
    Push(c, c.ebx);  // 0043DB95 push ebx
    Push(c, c.ebx);  // 0043DB96 push ebx
    Push(c, c.ebx);  // 0043DB97 push ebx
    Push(c, c.ebx);  // 0043DB98 push ebx
    W32(c.esp + 0x70u, 0x2u);  // 0043DB99 mov dword ptr [esp+0x70], 0x02
    W32(c.eax, c.edx);  // 0043DBA1 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0043DBA8);  // 0043DBA3 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0043DBA8 add esp, 0x1C
    c.ecx = c.esp + 0x5Cu;  // 0043DBAB lea ecx, [esp+0x5C]
    W32(c.esp + 0x54u, c.ebp);  // 0043DBAF mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x0043DBB8);  // 0043DBB3 call 0x0011D640
    Push(c, 0x40400000u);  // 0043DBB8 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0043DBC2);  // 0043DBBD call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 0043DBC2 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 0043DBC7 add esp, 0x04
    if (c.eax != c.ebx) {  // 0043DBCC jz 0x0043DBD3
        c.edi = c.eax + 0x4u;  // 0043DBCE lea edi, [eax+0x04]
        goto loc_0043DBD5;  // 0043DBD1 jmp 0x0043DBD5
    }
    c.edi = 0u;  // 0043DBD3 xor edi, edi
loc_0043DBD5:
    c.eax = c.esp + 0x5Cu;  // 0043DBD5 lea eax, [esp+0x5C]
    Push(c, 0x7F7298u);  // 0043DBD9 push 0x7F7298
    Push(c, c.eax);  // 0043DBDE push eax
    CallAt(c, 0x0011D890, 0x0043DBE4);  // 0043DBDF call 0x0011D890
    c.eax = R32(c.eax);  // 0043DBE4 mov eax, [eax]
    c.ecx = R32(c.edi);  // 0043DBE6 mov ecx, [edi]
    Push(c, c.eax);  // 0043DBE8 push eax
    Push(c, c.ecx);  // 0043DBE9 push ecx
    CallAt(c, R32(0x9221A4u), 0x0043DBF0);  // 0043DBEA call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0043DBF0 add esp, 0x10
    W32(c.esp + 0x34u, c.ebx);  // 0043DBF3 mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 0043DBF7 mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 0043DBFB mov [esp+0x3C], ebx
    Push(c, 0x7F72A4u);  // 0043DBFF push 0x7F72A4
    c.ecx = c.esp + 0x60u;  // 0043DC04 lea ecx, [esp+0x60]
    W32(c.esp + 0x58u, 0x3u);  // 0043DC08 mov dword ptr [esp+0x58], 0x03
    CallAt(c, 0x0011EB50, 0x0043DC15);  // 0043DC10 call 0x0011EB50
    Push(c, c.ebx);  // 0043DC15 push ebx
    c.ecx = c.esp + 0x38u;  // 0043DC16 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0043DC1A push ecx
    c.eax = 0xD786B4Cu;  // 0043DC1B mov eax, 0xD786B4C
    Push(c, c.eax);  // 0043DC20 push eax
    c.edx = c.esp + 0x68u;  // 0043DC21 lea edx, [esp+0x68]
    Push(c, c.edx);  // 0043DC25 push edx
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 0043DC26 mov byte ptr [esp+0x64], 0x04
    CallAt(c, 0x0011F5D0, 0x0043DC30);  // 0043DC2B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0043DC30 add esp, 0x10
    c.ecx = c.esp + 0x5Cu;  // 0043DC33 lea ecx, [esp+0x5C]
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 0043DC37 mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D640, 0x0043DC41);  // 0043DC3C call 0x0011D640
    Push(c, c.ecx);  // 0043DC41 push ecx
    c.eax = c.esp;  // 0043DC42 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 0043DC44 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 0043DC48 mov [eax], esi
    CallAt(c, 0x0018E320, 0x0043DC4F);  // 0043DC4A call 0x0018E320
    W32(c.eax, c.ebx);  // 0043DC4F mov [eax], ebx
    c.eax = R32(0x921CBCu);  // 0043DC51 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 0043DC56 add esp, 0x04
    if (c.eax != c.ebx) {  // 0043DC5B jz 0x0043DC62
        c.edi = c.eax + 0x4u;  // 0043DC5D lea edi, [eax+0x04]
        goto loc_0043DC64;  // 0043DC60 jmp 0x0043DC64
    }
    c.edi = 0u;  // 0043DC62 xor edi, edi
loc_0043DC64:
    Push(c, 0x7F6644u);  // 0043DC64 push 0x7F6644
    c.ecx = c.esp + 0x24u;  // 0043DC69 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0043DC72);  // 0043DC6D call 0x0011EB50
    LoadSS(c, 0, R32(0x83F1F8u));  // 0043DC72 movss xmm0, dword ptr [0x0083F1F8]
    c.ecx = c.esp + 0x5Cu;  // 0043DC7A lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0043DC7E push ecx
    c.edx = c.esp + 0x1Cu;  // 0043DC7F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0043DC83 push edx
    c.ecx = c.esp + 0x1Cu;  // 0043DC84 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0043DC88 push ecx
    c.edx = c.esp + 0x28u;  // 0043DC89 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0043DC8D push edx
    Push(c, c.eax);  // 0043DC8E push eax
    c.eax = c.esp + 0x48u;  // 0043DC8F lea eax, [esp+0x48]
    Push(c, c.eax);  // 0043DC93 push eax
    Push(c, c.ecx);  // 0043DC94 push ecx
    c.ecx = R32(c.edi);  // 0043DC95 mov ecx, [edi]
    c.eax = c.esp;  // 0043DC97 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0043DC99 mov [esp+0x40], esp
    Push(c, 0x173710u);  // 0043DC9D push 0x173710
    Push(c, c.ebx);  // 0043DCA2 push ebx
    Push(c, c.ebx);  // 0043DCA3 push ebx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0043DCA4 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 0043DCAA movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.ebx);  // 0043DCB2 push ebx
    Push(c, c.ebx);  // 0043DCB3 push ebx
    W8(c.esp + 0x84u, uint8_t(0x5u));  // 0043DCB4 mov byte ptr [esp+0x84], 0x05
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 0043DCBC mov byte ptr [esp+0x8C], bl
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043DCC3 movss [esp+0x44], xmm0
    W32(c.esp + 0x4Cu, c.ebx);  // 0043DCC9 mov [esp+0x4C], ebx
    W32(c.eax, c.ecx);  // 0043DCCD mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x0043DCD4);  // 0043DCCF call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 0043DCD4 add esp, 0x30
    c.ecx = c.esp + 0x20u;  // 0043DCD7 lea ecx, [esp+0x20]
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 0043DCDB mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D640, 0x0043DCE5);  // 0043DCE0 call 0x0011D640
    c.eax = 0x199A4u;  // 0043DCE5 mov eax, 0x199A4
    Push(c, c.eax);  // 0043DCEA push eax
    c.ecx = 0xCE00786Eu;  // 0043DCEB mov ecx, 0xCE00786E
    Push(c, c.ecx);  // 0043DCF0 push ecx
    Push(c, c.ecx);  // 0043DCF1 push ecx
    c.eax = c.esp;  // 0043DCF2 mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 0043DCF4 mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 0043DCF8 mov [eax], esi
    CallAt(c, 0x00135630, 0x0043DCFF);  // 0043DCFA call 0x00135630
    c.esp = c.esp + 0x8u;  // 0043DCFF add esp, 0x08
    c.eax = c.esp;  // 0043DD02 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 0043DD04 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 0043DD08 mov [eax], esi
    CallAt(c, 0x0018E320, 0x0043DD0F);  // 0043DD0A call 0x0018E320
    W32(c.eax, 0x1u);  // 0043DD0F mov dword ptr [eax], 0x01
    c.eax = R32(c.esp + 0x38u);  // 0043DD15 mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 0043DD19 add esp, 0x04
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x54u, c.ebp);  // 0043DD1E mov [esp+0x54], ebp
    if (ua != ub) {  // 0043DD22 jz 0x0043DD2D
        Push(c, c.eax);  // 0043DD24 push eax
        CallAt(c, 0x002F5E10, 0x0043DD2A);  // 0043DD25 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0043DD2A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 0043DD2D mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 0043DD31 pop edi
    c.esi = Pop(c);  // 0043DD32 pop esi
    c.ebp = Pop(c);  // 0043DD33 pop ebp
    W32(c.fs_base, c.ecx);  // 0043DD34 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0043DD3B pop ebx
    c.esp = c.esp + 0x48u;  // 0043DD3C add esp, 0x48
    return Ret(c);  // 0043DD3F ret
}

// BroLvl_prologue_Event3Mortars_WaitLoop_4468D0 (004468D0): a piece of BroLvl_prologue_Event3Mortars (+0x3A0); the texts artillery_dirt, event4_backtrack_mortars, script_origin; calls Scr_Wait, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, Scr_Free; the script interface's 0x922188, 0x922B20, 0x9223C4, 0x922928, 0x92216C, 0x92222C, 0x9222F0, 0x9221DC, 0x922B90, 0x922428; a loop; an SEH frame
void BroLvl_prologue_Event3Mortars_WaitLoop_4468D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.fs_base);  // 004468D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004468D6 push 0xFFFFFFFF
    Push(c, 0x33CF32u);  // 004468D8 push 0x33CF32
    Push(c, c.eax);  // 004468DD push eax
    c.eax = R32(0x921CBCu);  // 004468DE mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 004468E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 004468EA sub esp, 0x40
    Push(c, c.ebx);  // 004468ED push ebx
    c.ebx = 0u;  // 004468EE xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 004468F2 push esi
    Push(c, c.edi);  // 004468F3 push edi
    if (ua != ub) {  // 004468F4 jz 0x004468FB
        c.eax = c.eax + 0x4u;  // 004468F6 add eax, 0x04
        goto loc_004468FD;  // 004468F9 jmp 0x004468FD
    }
    c.eax = 0u;  // 004468FB xor eax, eax
loc_004468FD:
    c.eax = R32(c.eax);  // 004468FD mov eax, [eax]
    Push(c, 0xAA5F1DE8u);  // 004468FF push 0xAA5F1DE8
    Push(c, c.eax);  // 00446904 push eax
    CallAt(c, R32(0x922188u), 0x0044690B);  // 00446905 call [0x00922188]
    c.eax = R32(0x921CBCu);  // 0044690B mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x844u);  // 00446910 mov ecx, [eax+0x844]
    c.esp = c.esp + 0x8u;  // 00446916 add esp, 0x08
    if (c.ecx == 0x4E43DFD6u) {  // 0044691F jnz 0x0044692E
        Push(c, 0x40400000u);  // 00446921 push 0x40400000
        CallAt(c, 0x0011E4F0, 0x0044692B);  // 00446926 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0044692B add esp, 0x04
    }
    c.esi = R32(0x921CBCu);  // 0044692E mov esi, [0x00921CBC]
    c.ecx = c.esp + 0xCu;  // 00446934 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00446938 push ecx
    c.edx = c.esp + 0x14u;  // 00446939 lea edx, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 0044693D add esi, 0x2E8
    c.edi = 0x1178E91Bu;  // 00446943 mov edi, 0x1178E91B
    Push(c, c.edx);  // 00446948 push edx
    c.ecx = c.esi;  // 00446949 mov ecx, esi
    W32(c.esp + 0x14u, c.edi);  // 0044694B mov [esp+0x14], edi
    CallAt(c, 0x0045E6D0, 0x00446954);  // 0044694F call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00446954 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00446957 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0044695D jnz 0x0044697F
        c.eax = R32(0x922EC0u);  // 0044695F mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x1Cu;  // 00446964 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00446968 push ecx
        c.edx = c.esp + 0x14u;  // 00446969 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0044696D push edx
        c.ecx = c.esi;  // 0044696E mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 00446970 mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.eax);  // 00446974 mov [esp+0x28], eax
        CallAt(c, 0x004608A0, 0x0044697D);  // 00446978 call 0x004608A0
        c.eax = R32(c.eax);  // 0044697D mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x3u);  // 0044697F mov dword ptr [eax+0x0C], 0x03
    c.esi = R32(0x921CBCu);  // 00446986 mov esi, [0x00921CBC]
    c.eax = c.esp + 0x10u;  // 0044698C lea eax, [esp+0x10]
    Push(c, c.eax);  // 00446990 push eax
    c.ecx = c.esp + 0x10u;  // 00446991 lea ecx, [esp+0x10]
    c.esi = c.esi + 0x208u;  // 00446995 add esi, 0x208
    Push(c, c.ecx);  // 0044699B push ecx
    c.ecx = c.esi;  // 0044699C mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 0044699E mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x004469A7);  // 004469A2 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 004469A7 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 004469AA mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 004469B0 jnz 0x004469D3
        c.edx = R32(0x922EC0u);  // 004469B2 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 004469B8 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 004469BC push eax
        c.ecx = c.esp + 0x14u;  // 004469BD lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004469C1 push ecx
        c.ecx = c.esi;  // 004469C2 mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 004469C4 mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.edx);  // 004469C8 mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x004469D1);  // 004469CC call 0x004608A0
        c.eax = R32(c.eax);  // 004469D1 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x5u);  // 004469D3 mov dword ptr [eax+0x0C], 0x05
    c.esi = R32(0x921CBCu);  // 004469DA mov esi, [0x00921CBC]
    c.edx = c.esp + 0x10u;  // 004469E0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004469E4 push edx
    c.eax = c.esp + 0x10u;  // 004469E5 lea eax, [esp+0x10]
    c.esi = c.esi + 0x71Cu;  // 004469E9 add esi, 0x71C
    Push(c, c.eax);  // 004469EF push eax
    c.ecx = c.esi;  // 004469F0 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 004469F2 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x004469FB);  // 004469F6 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 004469FB mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 004469FE mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 00446A04 jnz 0x00446A27
        c.ecx = R32(0x922EC0u);  // 00446A06 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x1Cu;  // 00446A0C lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00446A10 push edx
        c.eax = c.esp + 0x14u;  // 00446A11 lea eax, [esp+0x14]
        W32(c.esp + 0x24u, c.ecx);  // 00446A15 mov [esp+0x24], ecx
        Push(c, c.eax);  // 00446A19 push eax
        c.ecx = c.esi;  // 00446A1A mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 00446A1C mov [esp+0x24], edi
        CallAt(c, 0x004608A0, 0x00446A25);  // 00446A20 call 0x004608A0
        c.eax = R32(c.eax);  // 00446A25 mov eax, [eax]
    }
    Push(c, 0x7F7C7Cu);  // 00446A27 push 0x7F7C7C
    c.ecx = c.esp + 0x14u;  // 00446A2C lea ecx, [esp+0x14]
    W32(c.eax + 0xCu, c.ebx);  // 00446A30 mov [eax+0x0C], ebx
    Push(c, c.ecx);  // 00446A33 push ecx
    c.ecx = R32(0x921CBCu);  // 00446A34 mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x488u;  // 00446A3A add ecx, 0x488
    W32(c.esp + 0x18u, c.edi);  // 00446A40 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x00446A49);  // 00446A44 call 0x00461120
    c.ecx = c.eax;  // 00446A49 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00446A50);  // 00446A4B call 0x0011DD20
    W32(c.esp + 0x28u, c.ebx);  // 00446A50 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00446A54 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00446A58 mov [esp+0x30], ebx
    Push(c, 0x7F7D18u);  // 00446A5C push 0x7F7D18
    c.ecx = c.esp + 0x10u;  // 00446A61 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.ebx);  // 00446A65 mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x00446A6E);  // 00446A69 call 0x0011EB50
    Push(c, c.ebx);  // 00446A6E push ebx
    c.edx = c.esp + 0x2Cu;  // 00446A6F lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00446A73 push edx
    c.eax = 0xD786B4Cu;  // 00446A74 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00446A79 push eax
    c.eax = c.esp + 0x18u;  // 00446A7A lea eax, [esp+0x18]
    Push(c, c.eax);  // 00446A7E push eax
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 00446A7F mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011F5D0, 0x00446A89);  // 00446A84 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00446A89 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00446A8C lea ecx, [esp+0x0C]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00446A90 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x00446A99);  // 00446A94 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00446A99 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00446AA0 jz 0x00446AA7
        c.ecx = c.eax + 0x4u;  // 00446AA2 lea ecx, [eax+0x04]
        goto loc_00446AA9;  // 00446AA5 jmp 0x00446AA9
    }
    c.ecx = 0u;  // 00446AA7 xor ecx, ecx
loc_00446AA9:
    c.edx = c.esp + 0x10u;  // 00446AA9 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00446AAD push edx
    c.eax = c.esp + 0x10u;  // 00446AAE lea eax, [esp+0x10]
    Push(c, c.eax);  // 00446AB2 push eax
    c.edx = c.esp + 0x30u;  // 00446AB3 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00446AB7 push edx
    Push(c, c.ecx);  // 00446AB8 push ecx
    c.ecx = R32(c.ecx);  // 00446AB9 mov ecx, [ecx]
    c.eax = c.esp;  // 00446ABB mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00446ABD mov [esp+0x2C], esp
    Push(c, 0x170A90u);  // 00446AC1 push 0x170A90
    Push(c, c.ebx);  // 00446AC6 push ebx
    Push(c, c.ebx);  // 00446AC7 push ebx
    Push(c, c.ebx);  // 00446AC8 push ebx
    Push(c, c.ebx);  // 00446AC9 push ebx
    W32(c.esp + 0x34u, c.edi);  // 00446ACA mov [esp+0x34], edi
    W32(c.esp + 0x30u, 0xAA5F1DE8u);  // 00446ACE mov dword ptr [esp+0x30], 0xAA5F1DE8
    W32(c.eax, c.ecx);  // 00446AD6 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x00446ADD);  // 00446AD8 call 0x0045DEF0
    c.esp = c.esp + 0x24u;  // 00446ADD add esp, 0x24
    c.esi = 0u;  // 00446AE0 xor esi, esi
    c.edi = 0xF90D48F4u;  // 00446AE2 mov edi, 0xF90D48F4
    goto loc_00446AF0;  // 00446AE7 jmp 0x00446AF0
loc_00446AF0:
    c.edx = R32(0x921CD0u);  // 00446AF0 mov edx, [0x00921CD0]
    Push(c, c.edx);  // 00446AF6 push edx
    c.eax = c.esp + 0x38u;  // 00446AF7 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00446AFB push eax
    CallAt(c, R32(0x922B20u), 0x00446B02);  // 00446AFC call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 00446B02 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 00446B05 mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 00446B07 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x7E5C14u));  // 00446B0A movss xmm0, dword ptr [0x007E5C14]
    c.esp = c.esp + 0x8u;  // 00446B12 add esp, 0x08
    W32(c.esp + 0x20u, c.edx);  // 00446B15 mov [esp+0x20], edx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x20u);
    W32(c.esp + 0x1Cu, c.ecx);  // 00446B1E mov [esp+0x1C], ecx
    W32(c.esp + 0x24u, c.eax);  // 00446B22 mov [esp+0x24], eax
    if (!(fa > fb)) goto loc_00446BE0;  // 00446B26 jbe 0x00446BE0
    CallAt(c, R32(0x9223C4u), 0x00446B32);  // 00446B2C call [0x009223C4]
    c.ecx = 0u;  // 00446B32 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 00446B36 setnle cl
    c.eax = c.ecx;  // 00446B39 mov eax, ecx
    if (c.eax == c.ebx) goto loc_00446BA9;  // 00446B3D jz 0x00446BA9
    c.eax = R32(0x921CBCu);  // 00446B3F mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00446B46 jz 0x00446B4D
        c.eax = c.eax + 0x4u;  // 00446B48 add eax, 0x04
        goto loc_00446B4F;  // 00446B4B jmp 0x00446B4F
    }
    c.eax = 0u;  // 00446B4D xor eax, eax
loc_00446B4F:
    c.esi = R32(c.eax);  // 00446B4F mov esi, [eax]
    Push(c, 0x14u);  // 00446B51 push 0x14
    CallAt(c, R32(0x922928u), 0x00446B59);  // 00446B53 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00446B59 add esp, 0x04
    if (c.eax != c.ebx) {  // 00446B5E jz 0x00446B7E
        W32(c.eax, 0x7F4B90u);  // 00446B60 mov dword ptr [eax], 0x7F4B90
        W32(c.eax + 0x4u, 0x431E90u);  // 00446B66 mov dword ptr [eax+0x04], 0x431E90
        W32(c.eax + 0x8u, c.esi);  // 00446B6D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00446B70 mov [eax+0x0C], edi
        c.edx = R32(0x922EBCu);  // 00446B73 mov edx, [0x00922EBC]
        W32(c.eax + 0x10u, c.edx);  // 00446B79 mov [eax+0x10], edx
        goto loc_00446B80;  // 00446B7C jmp 0x00446B80
    }
    c.eax = 0u;  // 00446B7E xor eax, eax
loc_00446B80:
    Push(c, c.ebx);  // 00446B80 push ebx
    Push(c, c.eax);  // 00446B81 push eax
    Push(c, c.esi);  // 00446B82 push esi
    Push(c, c.ebx);  // 00446B83 push ebx
    Push(c, c.ebx);  // 00446B84 push ebx
    Push(c, c.ebx);  // 00446B85 push ebx
    CallAt(c, R32(0x92216Cu), 0x00446B8C);  // 00446B86 call [0x0092216C]
    CallAt(c, R32(0x9223C4u), 0x00446B92);  // 00446B8C call [0x009223C4]
    Push(c, 0xBB8u);  // 00446B92 push 0xBB8
    c.esi = c.eax;  // 00446B97 mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x00446B9F);  // 00446B99 call [0x0092222C]
    c.eax = c.eax + 0xBB8u;  // 00446B9F add eax, 0xBB8
    c.esp = c.esp + 0x1Cu;  // 00446BA4 add esp, 0x1C
    c.esi = c.esi + c.eax;  // 00446BA7 add esi, eax
loc_00446BA9:
    c.eax = R32(0x921CD0u);  // 00446BA9 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 00446BAE push eax
    c.ecx = c.esp + 0x44u;  // 00446BAF lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00446BB3 push ecx
    CallAt(c, R32(0x922B20u), 0x00446BBA);  // 00446BB4 call [0x00922B20]
    c.edx = R32(c.eax);  // 00446BBA mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00446BBC mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(0x7F7D14u));  // 00446BBF movss xmm0, dword ptr [0x007F7D14]
    W32(c.esp + 0x18u, c.edx);  // 00446BC7 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x8u);  // 00446BCB mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00446BCE add esp, 0x08
    W32(c.esp + 0x14u, c.ecx);  // 00446BD1 mov [esp+0x14], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x14u);
    W32(c.esp + 0x18u, c.edx);  // 00446BDA mov [esp+0x18], edx
    if (fa > fb) goto loc_00446BF2;  // 00446BDE jnbe 0x00446BF2
loc_00446BE0:
    Push(c, 0x3F000000u);  // 00446BE0 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00446BEA);  // 00446BE5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00446BEA add esp, 0x04
    goto loc_00446AF0;  // 00446BED jmp 0x00446AF0
loc_00446BF2:
    c.eax = R32(0x921CBCu);  // 00446BF2 mov eax, [0x00921CBC]
    Push(c, 0x83AB88u);  // 00446BF7 push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 00446BFC lea ecx, [esp+0x10]
    W8(c.eax + 0xF0u, uint8_t(0x1u));  // 00446C00 mov byte ptr [eax+0xF0], 0x01
    CallAt(c, 0x0011EB50, 0x00446C0C);  // 00446C07 call 0x0011EB50
    c.ecx = R32(0x921CD0u);  // 00446C0C mov ecx, [0x00921CD0]
    Push(c, c.ecx);  // 00446C12 push ecx
    c.edx = c.esp + 0x44u;  // 00446C13 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00446C17 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 00446C18 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x922B20u), 0x00446C23);  // 00446C1D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00446C23 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00446C25 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00446C29 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00446C2C mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00446C30 mov eax, [eax+0x08]
    Push(c, c.ebx);  // 00446C33 push ebx
    c.ecx = c.esp + 0x28u;  // 00446C34 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00446C38 push ecx
    c.edx = c.esp + 0x1Cu;  // 00446C39 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00446C3D push edx
    W32(c.esp + 0x38u, c.eax);  // 00446C3E mov [esp+0x38], eax
    CallAt(c, R32(0x9222F0u), 0x00446C48);  // 00446C42 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00446C48 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00446C4B lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00446C4F mov esi, eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00446C51 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x00446C5A);  // 00446C55 call 0x0011D640
    Push(c, 0x7F7C7Cu);  // 00446C5A push 0x7F7C7C
    c.ecx = c.esp + 0x10u;  // 00446C5F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00446C68);  // 00446C63 call 0x0011EB50
    Push(c, c.ebx);  // 00446C68 push ebx
    Push(c, c.ebx);  // 00446C69 push ebx
    Push(c, c.ebx);  // 00446C6A push ebx
    c.eax = c.esp + 0x18u;  // 00446C6B lea eax, [esp+0x18]
    Push(c, c.eax);  // 00446C6F push eax
    Push(c, c.esi);  // 00446C70 push esi
    W8(c.esp + 0x68u, uint8_t(0x3u));  // 00446C71 mov byte ptr [esp+0x68], 0x03
    CallAt(c, R32(0x9221DCu), 0x00446C7C);  // 00446C76 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00446C7C add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00446C7F lea ecx, [esp+0x0C]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00446C83 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x00446C8C);  // 00446C87 call 0x0011D640
    c.ecx = R32(0x921CD0u);  // 00446C8C mov ecx, [0x00921CD0]
    Push(c, c.ecx);  // 00446C92 push ecx
    CallAt(c, R32(0x922B90u), 0x00446C99);  // 00446C93 call [0x00922B90]
    c.edx = R32(0x921CD0u);  // 00446C99 mov edx, [0x00921CD0]
    c.eax = c.eax + 0x64u;  // 00446C9F add eax, 0x64
    Push(c, c.edx);  // 00446CA2 push edx
    W32(c.esp + 0x18u, c.eax);  // 00446CA3 mov [esp+0x18], eax
    CallAt(c, R32(0x922B90u), 0x00446CAD);  // 00446CA7 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 00446CAD add eax, 0x64
    W32(c.esp + 0x14u, c.eax);  // 00446CB0 mov [esp+0x14], eax
    c.eax = R32(0x921CD0u);  // 00446CB4 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 00446CB9 push eax
    c.ecx = c.esp + 0x4Cu;  // 00446CBA lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00446CBE push ecx
    CallAt(c, R32(0x922B20u), 0x00446CC5);  // 00446CBF call [0x00922B20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00446CC5 fild [esp+0x20]
    c.edx = R32(c.eax);  // 00446CC9 mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 00446CCB mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 00446CCF mov ecx, [eax+0x04]
    FstpF(c, c.esp + 0x20u);  // 00446CD2 fstp [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00446CD6 fild [esp+0x1C]
    W32(c.esp + 0x48u, c.ecx);  // 00446CDA mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 00446CDE mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x20u);  // 00446CE1 mov eax, [esp+0x20]
    Push(c, c.eax);  // 00446CE5 push eax
    FstpF(c, c.esp + 0x20u);  // 00446CE6 fstp [esp+0x20]
    c.ecx = R32(c.esp + 0x20u);  // 00446CEA mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 00446CEE push ecx
    W32(c.esp + 0x54u, c.edx);  // 00446CEF mov [esp+0x54], edx
    c.edx = c.esp + 0x4Cu;  // 00446CF3 lea edx, [esp+0x4C]
    Push(c, 0x43800000u);  // 00446CF7 push 0x43800000
    Push(c, c.edx);  // 00446CFC push edx
    CallAt(c, R32(0x922428u), 0x00446D03);  // 00446CFD call [0x00922428]
    c.eax = R32(c.esp + 0x48u);  // 00446D03 mov eax, [esp+0x48]
    c.esp = c.esp + 0x20u;  // 00446D07 add esp, 0x20
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00446D0A mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (c.eax != c.ebx) {  // 00446D14 jz 0x00446D1F
        Push(c, c.eax);  // 00446D16 push eax
        CallAt(c, 0x002F5E10, 0x00446D1C);  // 00446D17 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00446D1C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 00446D1F mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 00446D23 pop edi
    c.esi = Pop(c);  // 00446D24 pop esi
    W32(c.fs_base, c.ecx);  // 00446D25 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00446D2C pop ebx
    c.esp = c.esp + 0x4Cu;  // 00446D2D add esp, 0x4C
    return Ret(c);  // 00446D30 ret
}

// BroLvl_prologue_WaitLoop_447F30 (00447F30): the texts script_origin; calls ScriptString_FromText, ScriptString_Release, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_Wait, DynArray_Shuffle12, DynArray_Reserve12_PROLOGUE, Scr_WaitFrames, StringMap_Index_PROLOGUE_461120; the script interface's 0x922B20, 0x9222F0, 0x922188, 0x922928, 0x92216C, 0x922238, 0x922B24, 0x9221DC, 0x922444; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_prologue_WaitLoop_447F30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00447F30 push 0xFFFFFFFF
    Push(c, 0x33CFF0u);  // 00447F32 push 0x33CFF0
    c.eax = R32(c.fs_base);  // 00447F37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00447F3D push eax
    W32(c.fs_base, c.esp);  // 00447F3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 00447F45 sub esp, 0x4C
    Push(c, c.ebx);  // 00447F48 push ebx
    Push(c, c.ebp);  // 00447F49 push ebp
    Push(c, c.esi);  // 00447F4A push esi
    Push(c, c.edi);  // 00447F4B push edi
    Push(c, 0x83AB88u);  // 00447F4C push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00447F51 lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, 0x0u);  // 00447F55 mov dword ptr [esp+0x68], 0x00
    CallAt(c, 0x0011EB50, 0x00447F62);  // 00447F5D call 0x0011EB50
    c.eax = R32(0x921CD0u);  // 00447F62 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 00447F67 push eax
    c.ecx = c.esp + 0x48u;  // 00447F68 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00447F6C push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 00447F6D mov byte ptr [esp+0x6C], 0x01
    CallAt(c, R32(0x922B20u), 0x00447F78);  // 00447F72 call [0x00922B20]
    c.edx = R32(c.eax);  // 00447F78 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 00447F7A mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 00447F7E mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 00447F81 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 00447F85 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00447F88 push 0x00
    c.eax = c.esp + 0x44u;  // 00447F8A lea eax, [esp+0x44]
    Push(c, c.eax);  // 00447F8E push eax
    c.ecx = c.esp + 0x20u;  // 00447F8F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00447F93 push ecx
    W32(c.esp + 0x54u, c.edx);  // 00447F94 mov [esp+0x54], edx
    CallAt(c, R32(0x9222F0u), 0x00447F9E);  // 00447F98 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00447F9E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00447FA1 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00447FA5 mov edi, eax
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 00447FA7 mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x00447FB1);  // 00447FAC call 0x0011D640
    Push(c, 0x1863FE3Du);  // 00447FB1 push 0x1863FE3D
    Push(c, c.edi);  // 00447FB6 push edi
    CallAt(c, R32(0x922188u), 0x00447FBD);  // 00447FB7 call [0x00922188]
    Push(c, 0x10u);  // 00447FBD push 0x10
    CallAt(c, R32(0x922928u), 0x00447FC5);  // 00447FBF call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00447FC5 add esp, 0x0C
    if (c.eax != 0) {  // 00447FCA jz 0x00447FE8
        c.edx = R32(c.esp + 0x80u);  // 00447FCC mov edx, [esp+0x80]
        W32(c.eax, 0x7F4B00u);  // 00447FD3 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x41A7B0u);  // 00447FD9 mov dword ptr [eax+0x04], 0x41A7B0
        W32(c.eax + 0x8u, c.edi);  // 00447FE0 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.edx);  // 00447FE3 mov [eax+0x0C], edx
        goto loc_00447FEA;  // 00447FE6 jmp 0x00447FEA
    }
    c.eax = 0u;  // 00447FE8 xor eax, eax
loc_00447FEA:
    Push(c, 0x0u);  // 00447FEA push 0x00
    Push(c, c.eax);  // 00447FEC push eax
    Push(c, c.edi);  // 00447FED push edi
    Push(c, 0x0u);  // 00447FEE push 0x00
    Push(c, 0x0u);  // 00447FF0 push 0x00
    Push(c, 0x0u);  // 00447FF2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00447FFA);  // 00447FF4 call [0x0092216C]
    c.esi = R32(0x921CBCu);  // 00447FFA mov esi, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00448000 add esp, 0x18
    c.eax = c.esp + 0x7Cu;  // 00448003 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 00448007 push eax
    c.ecx = c.esp + 0x84u;  // 00448008 lea ecx, [esp+0x84]
    c.esi = c.esi + 0x208u;  // 0044800F add esi, 0x208
    Push(c, c.ecx);  // 00448015 push ecx
    c.ecx = c.esi;  // 00448016 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0044801D);  // 00448018 call 0x0045E6D0
    c.eax = R32(c.esp + 0x80u);  // 0044801D mov eax, [esp+0x80]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00448027 jnz 0x0044804D
        c.edx = R32(c.esp + 0x7Cu);  // 00448029 mov edx, [esp+0x7C]
        c.eax = R32(0x922EC0u);  // 0044802D mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 00448032 lea ecx, [esp+0x18]
        W32(c.esp + 0x18u, c.edx);  // 00448036 mov [esp+0x18], edx
        Push(c, c.ecx);  // 0044803A push ecx
        c.edx = c.esp + 0x2Cu;  // 0044803B lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0044803F push edx
        c.ecx = c.esi;  // 00448040 mov ecx, esi
        W32(c.esp + 0x24u, c.eax);  // 00448042 mov [esp+0x24], eax
        CallAt(c, 0x004608A0, 0x0044804B);  // 00448046 call 0x004608A0
        c.eax = R32(c.eax);  // 0044804B mov eax, [eax]
    }
    c.ebx = R32(c.eax + 0xCu);  // 0044804D mov ebx, [eax+0x0C]
    c.esi = R32(0x921CBCu);  // 00448050 mov esi, [0x00921CBC]
    c.eax = c.esp + 0x7Cu;  // 00448056 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 0044805A push eax
    c.ecx = c.esp + 0x84u;  // 0044805B lea ecx, [esp+0x84]
    c.esi = c.esi + 0x2E8u;  // 00448062 add esi, 0x2E8
    Push(c, c.ecx);  // 00448068 push ecx
    c.ecx = c.esi;  // 00448069 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00448070);  // 0044806B call 0x0045E6D0
    c.eax = R32(c.esp + 0x80u);  // 00448070 mov eax, [esp+0x80]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0044807A jnz 0x004480A0
        c.edx = R32(c.esp + 0x7Cu);  // 0044807C mov edx, [esp+0x7C]
        c.eax = R32(0x922EC0u);  // 00448080 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 00448085 lea ecx, [esp+0x18]
        W32(c.esp + 0x18u, c.edx);  // 00448089 mov [esp+0x18], edx
        Push(c, c.ecx);  // 0044808D push ecx
        c.edx = c.esp + 0x24u;  // 0044808E lea edx, [esp+0x24]
        Push(c, c.edx);  // 00448092 push edx
        c.ecx = c.esi;  // 00448093 mov ecx, esi
        W32(c.esp + 0x24u, c.eax);  // 00448095 mov [esp+0x24], eax
        CallAt(c, 0x004608A0, 0x0044809E);  // 00448099 call 0x004608A0
        c.eax = R32(c.eax);  // 0044809E mov eax, [eax]
    }
    c.eax = R32(c.eax + 0xCu);  // 004480A0 mov eax, [eax+0x0C]
    c.esp = c.esp - 0x8u;  // 004480A3 sub esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 004480A6 cvtsi2ss xmm0, ebx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 004480AA movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004480B0 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 004480B4 movss [esp], xmm0
    CallAt(c, R32(0x922238u), 0x004480BF);  // 004480B9 call [0x00922238]
    FstpF(c, c.esp + 0x88u);  // 004480BF fstp [esp+0x88]
    c.eax = R32(c.esp + 0x88u);  // 004480C6 mov eax, [esp+0x88]
    Push(c, c.eax);  // 004480CD push eax
    CallAt(c, 0x0011E4F0, 0x004480D3);  // 004480CE call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004480D3 add esp, 0x0C
loc_004480D6:
    Push(c, 0x3DCCCCCDu);  // 004480D6 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004480E0);  // 004480DB call 0x0011E4F0
    c.ecx = c.esp + 0x74u;  // 004480E0 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 004480E4 push ecx
    CallAt(c, 0x001A97C0, 0x004480EA);  // 004480E5 call 0x001A97C0
    c.eax = R32(c.esp + 0x80u);  // 004480EA mov eax, [esp+0x80]
    c.esp = c.esp + 0x8u;  // 004480F1 add esp, 0x08
    c.ebx = 0u;  // 004480F4 xor ebx, ebx
    if (int32_t(c.eax) <= 0) goto loc_004480D6;  // 004480F8 jle 0x004480D6
    c.esi = 0u;  // 004480FA xor esi, esi
    W32(c.esp + 0x10u, c.esi);  // 004480FC mov [esp+0x10], esi
    goto loc_00448106;  // 00448100 jmp 0x00448106
loc_00448102:
    c.esi = R32(c.esp + 0x10u);  // 00448102 mov esi, [esp+0x10]
loc_00448106:
    if (c.ebx >= c.eax) {  // 00448108 jb 0x0044811B
        c.eax = c.ebx + 0x1u;  // 0044810A lea eax, [ebx+0x01]
        c.ecx = c.eax + 0x3u;  // 0044810D lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00448110 push ecx
        Push(c, c.eax);  // 00448111 push eax
        c.ecx = c.esp + 0x78u;  // 00448112 lea ecx, [esp+0x78]
        CallAt(c, 0x0045CDE0, 0x0044811B);  // 00448116 call 0x0045CDE0
    }
    c.edx = R32(c.esp + 0x70u);  // 0044811B mov edx, [esp+0x70]
    c.eax = c.esi + c.edx * 1;  // 0044811F lea eax, [esi+edx*1]
    c.edx = R32(c.eax);  // 00448122 mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 00448124 sub esp, 0x0C
    c.ecx = c.esp;  // 00448127 mov ecx, esp
    W32(c.ecx, c.edx);  // 00448129 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0044812B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0044812E mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00448131 mov [ecx+0x04], edx
    Push(c, c.edi);  // 00448134 push edi
    W32(c.ecx + 0x8u, c.eax);  // 00448135 mov [ecx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x0044813E);  // 00448138 call [0x00922B24]
    Push(c, 0x0u);  // 0044813E push 0x00
    CallAt(c, 0x0011E540, 0x00448145);  // 00448140 call 0x0011E540
    c.esp = c.esp + 0x14u;  // 00448145 add esp, 0x14
    c.ecx = c.esp + 0x7Cu;  // 00448148 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0044814C push ecx
    c.ecx = R32(0x921CBCu);  // 0044814D mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x488u;  // 00448153 add ecx, 0x488
    CallAt(c, 0x00461120, 0x0044815E);  // 00448159 call 0x00461120
    Push(c, 0x0u);  // 0044815E push 0x00
    Push(c, 0x0u);  // 00448160 push 0x00
    Push(c, 0x0u);  // 00448162 push 0x00
    Push(c, c.eax);  // 00448164 push eax
    Push(c, c.edi);  // 00448165 push edi
    CallAt(c, R32(0x9221DCu), 0x0044816C);  // 00448166 call [0x009221DC]
    c.edx = c.esp + 0x64u;  // 0044816C lea edx, [esp+0x64]
    Push(c, c.edi);  // 00448170 push edi
    Push(c, c.edx);  // 00448171 push edx
    CallAt(c, R32(0x922B20u), 0x00448178);  // 00448172 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00448178 mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 0044817A mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 0044817E mov edx, [eax+0x04]
    Push(c, 0x44800000u);  // 00448181 push 0x44800000
    c.ecx = c.esp + 0x64u;  // 00448186 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 0044818A push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 0044818B mov [esp+0x6C], edx
    c.eax = R32(c.eax + 0x8u);  // 0044818F mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 00448192 push 0x40000000
    Push(c, 0x3ECCCCCDu);  // 00448197 push 0x3ECCCCCD
    W32(c.esp + 0x78u, c.eax);  // 0044819C mov [esp+0x78], eax
    CallAt(c, R32(0x922444u), 0x004481A6);  // 004481A0 call [0x00922444]
    c.esi = R32(0x921CBCu);  // 004481A6 mov esi, [0x00921CBC]
    c.esp = c.esp + 0x2Cu;  // 004481AC add esp, 0x2C
    c.edx = c.esp + 0x7Cu;  // 004481AF lea edx, [esp+0x7C]
    Push(c, c.edx);  // 004481B3 push edx
    c.eax = c.esp + 0x18u;  // 004481B4 lea eax, [esp+0x18]
    c.esi = c.esi + 0x208u;  // 004481B8 add esi, 0x208
    Push(c, c.eax);  // 004481BE push eax
    c.ecx = c.esi;  // 004481BF mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004481C6);  // 004481C1 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 004481C6 mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004481CD jnz 0x004481F8
        c.ecx = R32(c.esp + 0x7Cu);  // 004481CF mov ecx, [esp+0x7C]
        c.edx = R32(0x922EC0u);  // 004481D3 mov edx, [0x00922EC0]
        W32(c.esp + 0x20u, c.ecx);  // 004481D9 mov [esp+0x20], ecx
        c.eax = c.esp + 0x20u;  // 004481DD lea eax, [esp+0x20]
        Push(c, c.eax);  // 004481E1 push eax
        c.ecx = c.esp + 0x34u;  // 004481E2 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 004481E6 push ecx
        c.ecx = c.esi;  // 004481E7 mov ecx, esi
        W32(c.esp + 0x2Cu, c.edx);  // 004481E9 mov [esp+0x2C], edx
        CallAt(c, 0x004608A0, 0x004481F2);  // 004481ED call 0x004608A0
        c.eax = R32(c.eax);  // 004481F2 mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 004481F4 mov [esp+0x14], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 004481F8 mov ebp, [eax+0x0C]
    c.esi = R32(0x921CBCu);  // 004481FB mov esi, [0x00921CBC]
    c.edx = c.esp + 0x7Cu;  // 00448201 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 00448205 push edx
    c.eax = c.esp + 0x1Cu;  // 00448206 lea eax, [esp+0x1C]
    c.esi = c.esi + 0x2E8u;  // 0044820A add esi, 0x2E8
    Push(c, c.eax);  // 00448210 push eax
    c.ecx = c.esi;  // 00448211 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00448218);  // 00448213 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00448218 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0044821F jnz 0x0044824A
        c.ecx = R32(c.esp + 0x7Cu);  // 00448221 mov ecx, [esp+0x7C]
        c.edx = R32(0x922EC0u);  // 00448225 mov edx, [0x00922EC0]
        W32(c.esp + 0x28u, c.ecx);  // 0044822B mov [esp+0x28], ecx
        c.eax = c.esp + 0x28u;  // 0044822F lea eax, [esp+0x28]
        Push(c, c.eax);  // 00448233 push eax
        c.ecx = c.esp + 0x3Cu;  // 00448234 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 00448238 push ecx
        c.ecx = c.esi;  // 00448239 mov ecx, esi
        W32(c.esp + 0x34u, c.edx);  // 0044823B mov [esp+0x34], edx
        CallAt(c, 0x004608A0, 0x00448244);  // 0044823F call 0x004608A0
        c.eax = R32(c.eax);  // 00448244 mov eax, [eax]
        W32(c.esp + 0x18u, c.eax);  // 00448246 mov [esp+0x18], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 0044824A mov eax, [eax+0x0C]
    c.esp = c.esp - 0x8u;  // 0044824D sub esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.ebp));  // 00448250 cvtsi2ss xmm0, ebp
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00448254 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0044825A cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0044825E movss [esp], xmm0
    CallAt(c, R32(0x922238u), 0x00448269);  // 00448263 call [0x00922238]
    FstpF(c, c.esp + 0x88u);  // 00448269 fstp [esp+0x88]
    c.edx = R32(c.esp + 0x88u);  // 00448270 mov edx, [esp+0x88]
    Push(c, c.edx);  // 00448277 push edx
    CallAt(c, 0x0011E4F0, 0x0044827D);  // 00448278 call 0x0011E4F0
    c.edx = R32(c.esp + 0x1Cu);  // 0044827D mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x84u);  // 00448281 mov eax, [esp+0x84]
    c.esp = c.esp + 0xCu;  // 00448288 add esp, 0x0C
    c.ebx = c.ebx + 1u;  // 0044828B inc ebx
    c.edx = c.edx + 0xCu;  // 0044828C add edx, 0x0C
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x10u, c.edx);  // 00448291 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00448102;  // 00448295 jl 0x00448102
    goto loc_004480D6;  // 0044829B jmp 0x004480D6
}

// BroLvl_prologue_Event1Shermans_WaitFrames_44DA60 (0044DA60): the texts event1_sherman1, targetname, event1_sherman1_path, event1_sherman2, event1_sherman2_path; calls ScriptString_FromText, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrField_h147beb00, ScriptString_Copy, BroScr_TankInit_2, Scr_WaitFrames, BroLvl_prologue_ClearDeathCallbacksAndDelete; the script interface's 0x9221C4, 0x9221D0, 0x922B94, 0x92287C, 0x922928, 0x92216C, 0x922880; an SEH frame
void BroLvl_prologue_Event1Shermans_WaitFrames_44DA60(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0044DA60 push 0xFFFFFFFF
    Push(c, 0x33D44Cu);  // 0044DA62 push 0x33D44C
    c.eax = R32(c.fs_base);  // 0044DA67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0044DA6D push eax
    W32(c.fs_base, c.esp);  // 0044DA6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0044DA75 sub esp, 0x0C
    Push(c, c.ebp);  // 0044DA78 push ebp
    Push(c, c.esi);  // 0044DA79 push esi
    Push(c, c.edi);  // 0044DA7A push edi
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0044DA7B or ebp, 0xFFFFFFFF
    Push(c, 0x7F7584u);  // 0044DA7E push 0x7F7584
    c.ecx = c.esp + 0x14u;  // 0044DA83 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.ebp);  // 0044DA87 mov [esp+0x10], ebp
    CallAt(c, 0x0011EB50, 0x0044DA90);  // 0044DA8B call 0x0011EB50
    Push(c, 0x0u);  // 0044DA90 push 0x00
    Push(c, 0x0u);  // 0044DA92 push 0x00
    Push(c, 0x0u);  // 0044DA94 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0044DA96 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0044DA9A push 0xD786B4C
    Push(c, c.eax);  // 0044DA9F push eax
    W32(c.esp + 0x34u, 0x0u);  // 0044DAA0 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x0044DAAE);  // 0044DAA8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0044DAAE add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0044DAB1 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0044DAB5 mov edi, eax
    W32(c.esp + 0x20u, c.ebp);  // 0044DAB7 mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x0044DAC0);  // 0044DABB call 0x0011D640
    Push(c, 0x82DDA8u);  // 0044DAC0 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0044DAC5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0044DACE);  // 0044DAC9 call 0x0011EB50
    Push(c, 0x7F8258u);  // 0044DACE push 0x7F8258
    c.ecx = c.esp + 0x14u;  // 0044DAD3 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0x1u);  // 0044DAD7 mov dword ptr [esp+0x24], 0x01
    CallAt(c, 0x0011EB50, 0x0044DAE4);  // 0044DADF call 0x0011EB50
    Push(c, 0x0u);  // 0044DAE4 push 0x00
    Push(c, 0x0u);  // 0044DAE6 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0044DAE8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0044DAEC push ecx
    c.edx = c.esp + 0x1Cu;  // 0044DAED lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0044DAF1 push edx
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0044DAF2 mov byte ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9221D0u), 0x0044DAFD);  // 0044DAF7 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0044DAFD add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0044DB00 lea ecx, [esp+0x10]
    W32(c.esp + 0xCu, c.eax);  // 0044DB04 mov [esp+0x0C], eax
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0044DB08 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D640, 0x0044DB12);  // 0044DB0D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0044DB12 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.ebp);  // 0044DB16 mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x0044DB1F);  // 0044DB1A call 0x0011D640
    Push(c, c.edi);  // 0044DB1F push edi
    CallAt(c, 0x0011DB20, 0x0044DB25);  // 0044DB20 call 0x0011DB20
    c.esi = c.eax;  // 0044DB25 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0044DB27 add esp, 0x04
    if (c.esi == 0) {  // 0044DB2C jnz 0x0044DB33
        c.esi = 0x922E94u;  // 0044DB2E mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 0044DB33 push 0xFD2768EA
    c.ecx = c.esi;  // 0044DB38 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0044DB3F);  // 0044DB3A call 0x0011DB70
    if (c.eax == 0) {  // 0044DB41 jnz 0x0044DB50
        Push(c, c.ebp);  // 0044DB43 push ebp
        Push(c, 0xFD2768EAu);  // 0044DB44 push 0xFD2768EA
        c.ecx = c.esi;  // 0044DB49 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0044DB50);  // 0044DB4B call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0xCu);  // 0044DB50 mov ecx, [esp+0x0C]
    Push(c, 0x3E8u);  // 0044DB54 push 0x3E8
    Push(c, c.edi);  // 0044DB59 push edi
    W32(c.eax, c.ecx);  // 0044DB5A mov [eax], ecx
    CallAt(c, R32(0x922B94u), 0x0044DB62);  // 0044DB5C call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 0044DB62 add esp, 0x04
    c.eax = c.esp;  // 0044DB65 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0044DB67 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0044DB6B mov [eax], edi
    CallAt(c, 0x0012DA10, 0x0044DB72);  // 0044DB6D call 0x0012DA10
    c.ecx = c.esp;  // 0044DB72 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0044DB74 mov [esp+0x18], esp
    Push(c, 0x922E90u);  // 0044DB78 push 0x922E90
    W32(c.eax, 0x0u);  // 0044DB7D mov dword ptr [eax], 0x00
    CallAt(c, 0x0011D5E0, 0x0044DB88);  // 0044DB83 call 0x0011D5E0
    Push(c, c.ecx);  // 0044DB88 push ecx
    c.eax = c.esp;  // 0044DB89 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044DB8B mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 0044DB8F mov [eax], edi
    CallAt(c, 0x001673C0, 0x0044DB96);  // 0044DB91 call 0x001673C0
    c.edx = c.esp + 0x14u;  // 0044DB96 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0044DB9A push edx
    Push(c, c.edi);  // 0044DB9B push edi
    CallAt(c, R32(0x92287Cu), 0x0044DBA2);  // 0044DB9C call [0x0092287C]
    Push(c, 0x10u);  // 0044DBA2 push 0x10
    CallAt(c, R32(0x922928u), 0x0044DBAA);  // 0044DBA4 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0044DBAA add esp, 0x14
    if (c.eax != 0) {  // 0044DBAF jz 0x0044DBCB
        W32(c.eax, 0x7F4A7Cu);  // 0044DBB1 mov dword ptr [eax], 0x7F4A7C
        W32(c.eax + 0x4u, 0x44B2C0u);  // 0044DBB7 mov dword ptr [eax+0x04], 0x44B2C0
        W32(c.eax + 0x8u, c.edi);  // 0044DBBE mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 0044DBC1 mov byte ptr [eax+0x0C], 0x00
        W8(c.eax + 0xDu, uint8_t(0x1u));  // 0044DBC5 mov byte ptr [eax+0x0D], 0x01
        goto loc_0044DBCD;  // 0044DBC9 jmp 0x0044DBCD
    }
    c.eax = 0u;  // 0044DBCB xor eax, eax
loc_0044DBCD:
    Push(c, 0x0u);  // 0044DBCD push 0x00
    Push(c, c.eax);  // 0044DBCF push eax
    Push(c, c.edi);  // 0044DBD0 push edi
    Push(c, 0x0u);  // 0044DBD1 push 0x00
    Push(c, 0x0u);  // 0044DBD3 push 0x00
    Push(c, 0x0u);  // 0044DBD5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0044DBDD);  // 0044DBD7 call [0x0092216C]
    Push(c, c.edi);  // 0044DBDD push edi
    CallAt(c, R32(0x922880u), 0x0044DBE4);  // 0044DBDE call [0x00922880]
    LoadSS(c, 0, R32(0x83EB24u));  // 0044DBE4 movss xmm0, dword ptr [0x0083EB24]
    Push(c, 0x10u);  // 0044DBEC push 0x10
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044DBEE movss [esp+0x34], xmm0
    CallAt(c, R32(0x922928u), 0x0044DBFA);  // 0044DBF4 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 0044DBFA add esp, 0x20
    if (c.eax != 0) {  // 0044DBFF jz 0x0044DC1A
        c.ecx = R32(c.esp + 0x14u);  // 0044DC01 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4A70u);  // 0044DC05 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x420850u);  // 0044DC0B mov dword ptr [eax+0x04], 0x420850
        W32(c.eax + 0x8u, c.edi);  // 0044DC12 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 0044DC15 mov [eax+0x0C], ecx
        goto loc_0044DC1C;  // 0044DC18 jmp 0x0044DC1C
    }
    c.eax = 0u;  // 0044DC1A xor eax, eax
loc_0044DC1C:
    Push(c, 0x0u);  // 0044DC1C push 0x00
    Push(c, c.eax);  // 0044DC1E push eax
    Push(c, c.edi);  // 0044DC1F push edi
    Push(c, 0x0u);  // 0044DC20 push 0x00
    Push(c, 0x0u);  // 0044DC22 push 0x00
    Push(c, 0x0u);  // 0044DC24 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0044DC2C);  // 0044DC26 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0044DC2C add esp, 0x18
    Push(c, 0x7F7574u);  // 0044DC2F push 0x7F7574
    c.ecx = c.esp + 0x18u;  // 0044DC34 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0044DC3D);  // 0044DC38 call 0x0011EB50
    Push(c, 0x0u);  // 0044DC3D push 0x00
    Push(c, 0x0u);  // 0044DC3F push 0x00
    Push(c, 0x0u);  // 0044DC41 push 0x00
    c.edx = c.esp + 0x20u;  // 0044DC43 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0044DC47 push 0xD786B4C
    Push(c, c.edx);  // 0044DC4C push edx
    W32(c.esp + 0x34u, 0x3u);  // 0044DC4D mov dword ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221C4u), 0x0044DC5B);  // 0044DC55 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0044DC5B add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0044DC5E lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0044DC62 mov esi, eax
    W32(c.esp + 0x20u, c.ebp);  // 0044DC64 mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x0044DC6D);  // 0044DC68 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0044DC6D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0044DC72 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0044DC7B);  // 0044DC76 call 0x0011EB50
    Push(c, 0x7F8240u);  // 0044DC7B push 0x7F8240
    c.ecx = c.esp + 0x18u;  // 0044DC80 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0x4u);  // 0044DC84 mov dword ptr [esp+0x24], 0x04
    CallAt(c, 0x0011EB50, 0x0044DC91);  // 0044DC8C call 0x0011EB50
    Push(c, 0x0u);  // 0044DC91 push 0x00
    Push(c, 0x0u);  // 0044DC93 push 0x00
    c.eax = c.esp + 0x18u;  // 0044DC95 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0044DC99 push eax
    c.ecx = c.esp + 0x20u;  // 0044DC9A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0044DC9E push ecx
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 0044DC9F mov byte ptr [esp+0x30], 0x05
    CallAt(c, R32(0x9221D0u), 0x0044DCAA);  // 0044DCA4 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0044DCAA add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0044DCAD lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, c.eax);  // 0044DCB1 mov [esp+0x0C], eax
    W8(c.esp + 0x20u, uint8_t(0x4u));  // 0044DCB5 mov byte ptr [esp+0x20], 0x04
    CallAt(c, 0x0011D640, 0x0044DCBF);  // 0044DCBA call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0044DCBF lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebp);  // 0044DCC3 mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x0044DCCC);  // 0044DCC7 call 0x0011D640
    Push(c, c.esi);  // 0044DCCC push esi
    CallAt(c, 0x0011DB20, 0x0044DCD2);  // 0044DCCD call 0x0011DB20
    c.ebp = c.eax;  // 0044DCD2 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0044DCD4 add esp, 0x04
    if (c.ebp == 0) {  // 0044DCD9 jnz 0x0044DCE0
        c.ebp = 0x922E94u;  // 0044DCDB mov ebp, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 0044DCE0 push 0xFD2768EA
    c.ecx = c.ebp;  // 0044DCE5 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0044DCEC);  // 0044DCE7 call 0x0011DB70
    if (c.eax == 0) {  // 0044DCEE jnz 0x0044DCFE
        Push(c, 0xFFFFFFFFu);  // 0044DCF0 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 0044DCF2 push 0xFD2768EA
        c.ecx = c.ebp;  // 0044DCF7 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0044DCFE);  // 0044DCF9 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0xCu);  // 0044DCFE mov edx, [esp+0x0C]
    Push(c, 0x3E8u);  // 0044DD02 push 0x3E8
    Push(c, c.esi);  // 0044DD07 push esi
    W32(c.eax, c.edx);  // 0044DD08 mov [eax], edx
    CallAt(c, R32(0x922B94u), 0x0044DD10);  // 0044DD0A call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 0044DD10 add esp, 0x04
    c.eax = c.esp;  // 0044DD13 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0044DD15 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0044DD19 mov [eax], esi
    CallAt(c, 0x0012DA10, 0x0044DD20);  // 0044DD1B call 0x0012DA10
    c.ecx = c.esp;  // 0044DD20 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0044DD22 mov [esp+0x18], esp
    Push(c, 0x922E90u);  // 0044DD26 push 0x922E90
    W32(c.eax, 0x0u);  // 0044DD2B mov dword ptr [eax], 0x00
    CallAt(c, 0x0011D5E0, 0x0044DD36);  // 0044DD31 call 0x0011D5E0
    Push(c, c.ecx);  // 0044DD36 push ecx
    c.eax = c.esp;  // 0044DD37 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044DD39 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0044DD3D mov [eax], esi
    CallAt(c, 0x001673C0, 0x0044DD44);  // 0044DD3F call 0x001673C0
    c.eax = c.esp + 0x14u;  // 0044DD44 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0044DD48 push eax
    Push(c, c.esi);  // 0044DD49 push esi
    CallAt(c, R32(0x92287Cu), 0x0044DD50);  // 0044DD4A call [0x0092287C]
    Push(c, 0x10u);  // 0044DD50 push 0x10
    CallAt(c, R32(0x922928u), 0x0044DD58);  // 0044DD52 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0044DD58 add esp, 0x14
    if (c.eax != 0) {  // 0044DD5D jz 0x0044DD79
        W32(c.eax, 0x7F4A7Cu);  // 0044DD5F mov dword ptr [eax], 0x7F4A7C
        W32(c.eax + 0x4u, 0x44B2C0u);  // 0044DD65 mov dword ptr [eax+0x04], 0x44B2C0
        W32(c.eax + 0x8u, c.esi);  // 0044DD6C mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 0044DD6F mov byte ptr [eax+0x0C], 0x00
        W8(c.eax + 0xDu, uint8_t(0x1u));  // 0044DD73 mov byte ptr [eax+0x0D], 0x01
        goto loc_0044DD7B;  // 0044DD77 jmp 0x0044DD7B
    }
    c.eax = 0u;  // 0044DD79 xor eax, eax
loc_0044DD7B:
    Push(c, 0x0u);  // 0044DD7B push 0x00
    Push(c, c.eax);  // 0044DD7D push eax
    Push(c, c.esi);  // 0044DD7E push esi
    Push(c, 0x0u);  // 0044DD7F push 0x00
    Push(c, 0x0u);  // 0044DD81 push 0x00
    Push(c, 0x0u);  // 0044DD83 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0044DD8B);  // 0044DD85 call [0x0092216C]
    Push(c, c.esi);  // 0044DD8B push esi
    CallAt(c, R32(0x922880u), 0x0044DD92);  // 0044DD8C call [0x00922880]
    LoadSS(c, 0, R32(0x83EB24u));  // 0044DD92 movss xmm0, dword ptr [0x0083EB24]
    Push(c, 0x10u);  // 0044DD9A push 0x10
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044DD9C movss [esp+0x34], xmm0
    CallAt(c, R32(0x922928u), 0x0044DDA8);  // 0044DDA2 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 0044DDA8 add esp, 0x20
    if (c.eax != 0) {  // 0044DDAD jz 0x0044DDC8
        c.ecx = R32(c.esp + 0x14u);  // 0044DDAF mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4A70u);  // 0044DDB3 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x420850u);  // 0044DDB9 mov dword ptr [eax+0x04], 0x420850
        W32(c.eax + 0x8u, c.esi);  // 0044DDC0 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0044DDC3 mov [eax+0x0C], ecx
        goto loc_0044DDCA;  // 0044DDC6 jmp 0x0044DDCA
    }
    c.eax = 0u;  // 0044DDC8 xor eax, eax
loc_0044DDCA:
    Push(c, 0x0u);  // 0044DDCA push 0x00
    Push(c, c.eax);  // 0044DDCC push eax
    Push(c, c.esi);  // 0044DDCD push esi
    Push(c, 0x0u);  // 0044DDCE push 0x00
    Push(c, 0x0u);  // 0044DDD0 push 0x00
    Push(c, 0x0u);  // 0044DDD2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0044DDDA);  // 0044DDD4 call [0x0092216C]
    c.edx = R32(0x921CBCu);  // 0044DDDA mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x844u);  // 0044DDE0 mov eax, [edx+0x844]
    c.esp = c.esp + 0x18u;  // 0044DDE6 add esp, 0x18
    if (c.eax == 0x392E691Bu) {  // 0044DDEE jnz 0x0044DE14
        Push(c, 0x0u);  // 0044DDF0 push 0x00
        CallAt(c, 0x0011E540, 0x0044DDF7);  // 0044DDF2 call 0x0011E540
        c.eax = c.esp;  // 0044DDF7 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0044DDF9 mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 0044DDFD mov [eax], edi
        CallAt(c, 0x004205B0, 0x0044DE04);  // 0044DDFF call 0x004205B0
        c.eax = c.esp;  // 0044DE04 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0044DE06 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 0044DE0A mov [eax], esi
        CallAt(c, 0x004205B0, 0x0044DE11);  // 0044DE0C call 0x004205B0
        c.esp = c.esp + 0x4u;  // 0044DE11 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 0044DE14 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 0044DE18 pop edi
    c.esi = Pop(c);  // 0044DE19 pop esi
    W32(c.fs_base, c.ecx);  // 0044DE1A mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0044DE21 pop ebp
    c.esp = c.esp + 0x18u;  // 0044DE22 add esp, 0x18
    return Ret(c);  // 0044DE25 ret
}

// BroLvl_prologue_Event1StukaCrash_WaitTill_4549D3 (004549D3): a piece of BroLvl_prologue_Event1StukaCrash (+0xFE3); the texts artillery_dirt, event2_wall_explosion_trigger, Pro_E02L01_KEL_TheresTheB, artillery_distant_buidling; calls HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_StartThread_ent_str_f_PROLOGUE, DynArray_Reserve12_PROLOGUE; the script interface's 0x9221C4, 0x922928, 0x92216C, 0x922D6C; no return of its own (runs on or jumps on)
void BroLvl_prologue_Event1StukaCrash_WaitTill_4549D3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esi + 0x8u);  // 004549D3 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 004549D6 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 004549DC jnz 0x004549FF
        c.edx = R32(0x922EC0u);  // 004549DE mov edx, [0x00922EC0]
        c.eax = c.esp + 0x20u;  // 004549E4 lea eax, [esp+0x20]
        Push(c, c.eax);  // 004549E8 push eax
        c.ecx = c.esp + 0x1Cu;  // 004549E9 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004549ED push ecx
        c.ecx = c.esi;  // 004549EE mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 004549F0 mov [esp+0x28], edi
        W32(c.esp + 0x2Cu, c.edx);  // 004549F4 mov [esp+0x2C], edx
        CallAt(c, 0x004608A0, 0x004549FD);  // 004549F8 call 0x004608A0
        c.eax = R32(c.eax);  // 004549FD mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 004549FF mov [eax+0x0C], ebx
    c.esi = R32(0x921CBCu);  // 00454A02 mov esi, [0x00921CBC]
    c.edx = c.esp + 0x18u;  // 00454A08 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00454A0C push edx
    c.eax = c.esp + 0x18u;  // 00454A0D lea eax, [esp+0x18]
    c.esi = c.esi + 0x208u;  // 00454A11 add esi, 0x208
    Push(c, c.eax);  // 00454A17 push eax
    c.ecx = c.esi;  // 00454A18 mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 00454A1A mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x00454A23);  // 00454A1E call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00454A23 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 00454A26 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 00454A2C jnz 0x00454A4F
        c.ecx = R32(0x922EC0u);  // 00454A2E mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x20u;  // 00454A34 lea edx, [esp+0x20]
        Push(c, c.edx);  // 00454A38 push edx
        c.eax = c.esp + 0x1Cu;  // 00454A39 lea eax, [esp+0x1C]
        W32(c.esp + 0x28u, c.ecx);  // 00454A3D mov [esp+0x28], ecx
        Push(c, c.eax);  // 00454A41 push eax
        c.ecx = c.esi;  // 00454A42 mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 00454A44 mov [esp+0x28], edi
        CallAt(c, 0x004608A0, 0x00454A4D);  // 00454A48 call 0x004608A0
        c.eax = R32(c.eax);  // 00454A4D mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x2u);  // 00454A4F mov dword ptr [eax+0x0C], 0x02
    c.esi = R32(0x921CBCu);  // 00454A56 mov esi, [0x00921CBC]
    c.ecx = c.esp + 0x18u;  // 00454A5C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00454A60 push ecx
    c.edx = c.esp + 0x18u;  // 00454A61 lea edx, [esp+0x18]
    c.esi = c.esi + 0x71Cu;  // 00454A65 add esi, 0x71C
    Push(c, c.edx);  // 00454A6B push edx
    c.ecx = c.esi;  // 00454A6C mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 00454A6E mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x00454A77);  // 00454A72 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00454A77 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 00454A7A mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 00454A80 jnz 0x00454AA2
        c.eax = R32(0x922EC0u);  // 00454A82 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x20u;  // 00454A87 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00454A8B push ecx
        c.edx = c.esp + 0x1Cu;  // 00454A8C lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00454A90 push edx
        c.ecx = c.esi;  // 00454A91 mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 00454A93 mov [esp+0x28], edi
        W32(c.esp + 0x2Cu, c.eax);  // 00454A97 mov [esp+0x2C], eax
        CallAt(c, 0x004608A0, 0x00454AA0);  // 00454A9B call 0x004608A0
        c.eax = R32(c.eax);  // 00454AA0 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 00454AA2 mov [eax+0x0C], ebx
    c.ecx = R32(0x921CBCu);  // 00454AA5 mov ecx, [0x00921CBC]
    Push(c, 0x7F7C7Cu);  // 00454AAB push 0x7F7C7C
    c.eax = c.esp + 0x1Cu;  // 00454AB0 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00454AB4 push eax
    c.ecx = c.ecx + 0x488u;  // 00454AB5 add ecx, 0x488
    W32(c.esp + 0x20u, c.edi);  // 00454ABB mov [esp+0x20], edi
    CallAt(c, 0x00461120, 0x00454AC4);  // 00454ABF call 0x00461120
    c.ecx = c.eax;  // 00454AC4 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00454ACB);  // 00454AC6 call 0x0011DD20
    Push(c, 0x7F5E94u);  // 00454ACB push 0x7F5E94
    c.ecx = c.esp + 0x1Cu;  // 00454AD0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00454AD9);  // 00454AD4 call 0x0011EB50
    Push(c, c.ebx);  // 00454AD9 push ebx
    Push(c, c.ebx);  // 00454ADA push ebx
    Push(c, c.ebx);  // 00454ADB push ebx
    c.ecx = c.esp + 0x24u;  // 00454ADC lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00454AE0 push 0xD786B4C
    Push(c, c.ecx);  // 00454AE5 push ecx
    W32(c.esp + 0x60u, 0x6u);  // 00454AE6 mov dword ptr [esp+0x60], 0x06
    CallAt(c, R32(0x9221C4u), 0x00454AF4);  // 00454AEE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00454AF4 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00454AF7 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00454AFB mov esi, eax
    W32(c.esp + 0x4Cu, c.ebp);  // 00454AFD mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x00454B06);  // 00454B01 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00454B06 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00454B0B push eax
    Push(c, c.ecx);  // 00454B0C push ecx
    c.eax = c.esp;  // 00454B0D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00454B0F mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00454B13 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00454B1A);  // 00454B15 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00454B1A add esp, 0x08
    Push(c, 0x7F8994u);  // 00454B1D push 0x7F8994
    c.ecx = c.esp + 0x18u;  // 00454B22 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00454B2B);  // 00454B26 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBA8u));  // 00454B2B movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x18u;  // 00454B33 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00454B37 push edx
    Push(c, c.eax);  // 00454B38 push eax
    Push(c, c.ecx);  // 00454B39 push ecx
    c.ecx = R32(0x921CBCu);  // 00454B3A mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x840u);  // 00454B40 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 00454B46 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00454B48 mov [esp+0x2C], esp
    Push(c, 0x41FE40u);  // 00454B4C push 0x41FE40
    Push(c, c.ebx);  // 00454B51 push ebx
    Push(c, c.ebx);  // 00454B52 push ebx
    Push(c, c.ebx);  // 00454B53 push ebx
    Push(c, c.ebx);  // 00454B54 push ebx
    W32(c.esp + 0x6Cu, 0x7u);  // 00454B55 mov dword ptr [esp+0x6C], 0x07
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00454B5D movss [esp+0x38], xmm0
    W32(c.eax, c.edx);  // 00454B63 mov [eax], edx
    CallAt(c, 0x0045AC20, 0x00454B6A);  // 00454B65 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 00454B6A add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 00454B6D lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, c.ebp);  // 00454B71 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x00454B7A);  // 00454B75 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00454B7A mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00454B81 jz 0x00454B88
        c.eax = c.eax + 0x4u;  // 00454B83 add eax, 0x04
        goto loc_00454B8A;  // 00454B86 jmp 0x00454B8A
    }
    c.eax = 0u;  // 00454B88 xor eax, eax
loc_00454B8A:
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00454B8A movss xmm0, dword ptr [0x0083EC9C]
    c.esi = R32(c.eax);  // 00454B92 mov esi, [eax]
    Push(c, 0x14u);  // 00454B94 push 0x14
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00454B96 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922928u), 0x00454BA2);  // 00454B9C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00454BA2 add esp, 0x04
    ua = c.eax; ub = c.ebx;
    c.edi = 0x42FBD0u;  // 00454BA7 mov edi, 0x42FBD0
    if (ua != ub) {  // 00454BAC jz 0x00454BCA
        c.ecx = R32(c.esp + 0x18u);  // 00454BAE mov ecx, [esp+0x18]
        W32(c.eax, 0x7F4A58u);  // 00454BB2 mov dword ptr [eax], 0x7F4A58
        W32(c.eax + 0x4u, c.edi);  // 00454BB8 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00454BBB mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xC1165808u);  // 00454BBE mov dword ptr [eax+0x0C], 0xC1165808
        W32(c.eax + 0x10u, c.ecx);  // 00454BC5 mov [eax+0x10], ecx
        goto loc_00454BCC;  // 00454BC8 jmp 0x00454BCC
    }
    c.eax = 0u;  // 00454BCA xor eax, eax
loc_00454BCC:
    Push(c, c.ebx);  // 00454BCC push ebx
    Push(c, c.eax);  // 00454BCD push eax
    Push(c, c.esi);  // 00454BCE push esi
    Push(c, c.ebx);  // 00454BCF push ebx
    Push(c, c.ebx);  // 00454BD0 push ebx
    Push(c, c.ebx);  // 00454BD1 push ebx
    CallAt(c, R32(0x92216Cu), 0x00454BD8);  // 00454BD2 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00454BD8 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00454BDD add esp, 0x18
    if (c.eax != c.ebx) {  // 00454BE2 jz 0x00454BE9
        c.eax = c.eax + 0x4u;  // 00454BE4 add eax, 0x04
        goto loc_00454BEB;  // 00454BE7 jmp 0x00454BEB
    }
    c.eax = 0u;  // 00454BE9 xor eax, eax
loc_00454BEB:
    LoadSS(c, 0, R32(0x83EB98u));  // 00454BEB movss xmm0, dword ptr [0x0083EB98]
    c.esi = R32(c.eax);  // 00454BF3 mov esi, [eax]
    Push(c, 0x14u);  // 00454BF5 push 0x14
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00454BF7 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922928u), 0x00454C03);  // 00454BFD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00454C03 add esp, 0x04
    if (c.eax != c.ebx) {  // 00454C08 jz 0x00454C26
        c.edx = R32(c.esp + 0x18u);  // 00454C0A mov edx, [esp+0x18]
        W32(c.eax, 0x7F4A58u);  // 00454C0E mov dword ptr [eax], 0x7F4A58
        W32(c.eax + 0x4u, c.edi);  // 00454C14 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00454C17 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x70B89A4u);  // 00454C1A mov dword ptr [eax+0x0C], 0x70B89A4
        W32(c.eax + 0x10u, c.edx);  // 00454C21 mov [eax+0x10], edx
        goto loc_00454C28;  // 00454C24 jmp 0x00454C28
    }
    c.eax = 0u;  // 00454C26 xor eax, eax
loc_00454C28:
    Push(c, c.ebx);  // 00454C28 push ebx
    Push(c, c.eax);  // 00454C29 push eax
    Push(c, c.esi);  // 00454C2A push esi
    Push(c, c.ebx);  // 00454C2B push ebx
    Push(c, c.ebx);  // 00454C2C push ebx
    Push(c, c.ebx);  // 00454C2D push ebx
    CallAt(c, R32(0x92216Cu), 0x00454C34);  // 00454C2E call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00454C34 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00454C39 add esp, 0x18
    if (c.eax != c.ebx) {  // 00454C3E jz 0x00454C45
        c.eax = c.eax + 0x4u;  // 00454C40 add eax, 0x04
        goto loc_00454C47;  // 00454C43 jmp 0x00454C47
    }
    c.eax = 0u;  // 00454C45 xor eax, eax
loc_00454C47:
    LoadSS(c, 0, R32(0x83EB5Cu));  // 00454C47 movss xmm0, dword ptr [0x0083EB5C]
    c.esi = R32(c.eax);  // 00454C4F mov esi, [eax]
    Push(c, 0x14u);  // 00454C51 push 0x14
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00454C53 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922928u), 0x00454C5F);  // 00454C59 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00454C5F add esp, 0x04
    if (c.eax != c.ebx) {  // 00454C64 jz 0x00454C82
        c.ecx = R32(c.esp + 0x18u);  // 00454C66 mov ecx, [esp+0x18]
        W32(c.eax, 0x7F4A58u);  // 00454C6A mov dword ptr [eax], 0x7F4A58
        W32(c.eax + 0x4u, c.edi);  // 00454C70 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00454C73 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x226688FCu);  // 00454C76 mov dword ptr [eax+0x0C], 0x226688FC
        W32(c.eax + 0x10u, c.ecx);  // 00454C7D mov [eax+0x10], ecx
        goto loc_00454C84;  // 00454C80 jmp 0x00454C84
    }
    c.eax = 0u;  // 00454C82 xor eax, eax
loc_00454C84:
    Push(c, c.ebx);  // 00454C84 push ebx
    Push(c, c.eax);  // 00454C85 push eax
    Push(c, c.esi);  // 00454C86 push esi
    Push(c, c.ebx);  // 00454C87 push ebx
    Push(c, c.ebx);  // 00454C88 push ebx
    Push(c, c.ebx);  // 00454C89 push ebx
    CallAt(c, R32(0x92216Cu), 0x00454C90);  // 00454C8A call [0x0092216C]
    c.edx = R32(0x921CBCu);  // 00454C90 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x848u);  // 00454C96 mov eax, [edx+0x848]
    Push(c, 0x2u);  // 00454C9C push 0x02
    Push(c, c.eax);  // 00454C9E push eax
    CallAt(c, R32(0x922D6Cu), 0x00454CA5);  // 00454C9F call [0x00922D6C]
    c.ecx = R32(0x921CBCu);  // 00454CA5 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x840u);  // 00454CAB mov edx, [ecx+0x840]
    Push(c, 0x1u);  // 00454CB1 push 0x01
    Push(c, c.edx);  // 00454CB3 push edx
    CallAt(c, R32(0x922D6Cu), 0x00454CBA);  // 00454CB4 call [0x00922D6C]
    c.esi = R32(0x921CBCu);  // 00454CBA mov esi, [0x00921CBC]
    c.esp = c.esp + 0x28u;  // 00454CC0 add esp, 0x28
    c.eax = c.esp + 0x18u;  // 00454CC3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00454CC7 push eax
    c.ecx = c.esp + 0x18u;  // 00454CC8 lea ecx, [esp+0x18]
    c.esi = c.esi + 0x2E8u;  // 00454CCC add esi, 0x2E8
    Push(c, c.ecx);  // 00454CD2 push ecx
    c.edi = 0x6BE56F34u;  // 00454CD3 mov edi, 0x6BE56F34
    c.ecx = c.esi;  // 00454CD8 mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 00454CDA mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x00454CE3);  // 00454CDE call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 00454CE3 mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x14u);  // 00454CE6 mov ecx, [esp+0x14]
    if (c.ecx == c.eax) {  // 00454CEC jnz 0x00454D0F
        c.edx = R32(0x922EC0u);  // 00454CEE mov edx, [0x00922EC0]
        c.eax = c.esp + 0x20u;  // 00454CF4 lea eax, [esp+0x20]
        Push(c, c.eax);  // 00454CF8 push eax
        c.ecx = c.esp + 0x1Cu;  // 00454CF9 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00454CFD push ecx
        c.ecx = c.esi;  // 00454CFE mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 00454D00 mov [esp+0x28], edi
        W32(c.esp + 0x2Cu, c.edx);  // 00454D04 mov [esp+0x2C], edx
        CallAt(c, 0x004608A0, 0x00454D0D);  // 00454D08 call 0x004608A0
        c.ecx = R32(c.eax);  // 00454D0D mov ecx, [eax]
    }
    W32(c.ecx + 0xCu, 0x5u);  // 00454D0F mov dword ptr [ecx+0x0C], 0x05
    c.esi = R32(0x921CBCu);  // 00454D16 mov esi, [0x00921CBC]
    c.edx = c.esp + 0x18u;  // 00454D1C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00454D20 push edx
    c.eax = c.esp + 0x18u;  // 00454D21 lea eax, [esp+0x18]
    c.esi = c.esi + 0x208u;  // 00454D25 add esi, 0x208
    Push(c, c.eax);  // 00454D2B push eax
    c.ecx = c.esi;  // 00454D2C mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 00454D2E mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x00454D37);  // 00454D32 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00454D37 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 00454D3A mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 00454D40 jnz 0x00454D63
        c.ecx = R32(0x922EC0u);  // 00454D42 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x20u;  // 00454D48 lea edx, [esp+0x20]
        Push(c, c.edx);  // 00454D4C push edx
        c.eax = c.esp + 0x1Cu;  // 00454D4D lea eax, [esp+0x1C]
        W32(c.esp + 0x28u, c.ecx);  // 00454D51 mov [esp+0x28], ecx
        Push(c, c.eax);  // 00454D55 push eax
        c.ecx = c.esi;  // 00454D56 mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 00454D58 mov [esp+0x28], edi
        CallAt(c, 0x004608A0, 0x00454D61);  // 00454D5C call 0x004608A0
        c.eax = R32(c.eax);  // 00454D61 mov eax, [eax]
    }
    Push(c, 0x7F7D50u);  // 00454D63 push 0x7F7D50
    c.ecx = c.esp + 0x1Cu;  // 00454D68 lea ecx, [esp+0x1C]
    c.ebp = 0xAu;  // 00454D6C mov ebp, 0x0A
    W32(c.eax + 0xCu, c.ebp);  // 00454D71 mov [eax+0x0C], ebp
    Push(c, c.ecx);  // 00454D74 push ecx
    c.ecx = R32(0x921CBCu);  // 00454D75 mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x488u;  // 00454D7B add ecx, 0x488
    W32(c.esp + 0x20u, c.edi);  // 00454D81 mov [esp+0x20], edi
    CallAt(c, 0x00461120, 0x00454D8A);  // 00454D85 call 0x00461120
    c.ecx = c.eax;  // 00454D8A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00454D91);  // 00454D8C call 0x0011DD20
    W32(c.esp + 0x2Cu, c.ebx);  // 00454D91 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00454D95 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 00454D99 mov [esp+0x34], ebx
    LoadSS(c, 0, R32(0x7F8990u));  // 00454D9D movss xmm0, dword ptr [0x007F8990]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00454DA5 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F898Cu));  // 00454DAB movss xmm0, dword ptr [0x007F898C]
    Push(c, 0x4u);  // 00454DB3 push 0x04
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00454DB5 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F8988u));  // 00454DBB movss xmm0, dword ptr [0x007F8988]
    Push(c, 0x1u);  // 00454DC3 push 0x01
    c.ecx = c.esp + 0x34u;  // 00454DC5 lea ecx, [esp+0x34]
    W32(c.esp + 0x54u, 0x8u);  // 00454DC9 mov dword ptr [esp+0x54], 0x08
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00454DD1 movss [esp+0x48], xmm0
    CallAt(c, 0x0045CDE0, 0x00454DDC);  // 00454DD7 call 0x0045CDE0
    c.eax = R32(c.esp + 0x2Cu);  // 00454DDC mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x38u);  // 00454DE0 mov ecx, [esp+0x38]
    LoadSS(c, 0, R32(0x7F8984u));  // 00454DE4 movss xmm0, dword ptr [0x007F8984]
    c.edx = c.eax;  // 00454DEC mov edx, eax
    W32(c.edx, c.ecx);  // 00454DEE mov [edx], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00454DF0 mov ecx, [esp+0x3C]
    W32(c.edx + 0x4u, c.ecx);  // 00454DF4 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x40u);  // 00454DF7 mov ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00454DFB movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F7BF8u));  // 00454E01 movss xmm0, dword ptr [0x007F7BF8]
    W32(c.edx + 0x8u, c.ecx);  // 00454E09 mov [edx+0x08], ecx
    ua = R32(c.esp + 0x34u); ub = 0x1u;
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00454E11 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x7F8980u));  // 00454E17 movss xmm0, dword ptr [0x007F8980]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00454E1F movss [esp+0x40], xmm0
    if (ua <= ub) {  // 00454E25 jnbe 0x00454E38
        Push(c, 0x5u);  // 00454E27 push 0x05
        Push(c, 0x2u);  // 00454E29 push 0x02
        c.ecx = c.esp + 0x34u;  // 00454E2B lea ecx, [esp+0x34]
        CallAt(c, 0x0045CDE0, 0x00454E34);  // 00454E2F call 0x0045CDE0
        c.eax = R32(c.esp + 0x2Cu);  // 00454E34 mov eax, [esp+0x2C]
    }
    c.edx = R32(c.esp + 0x38u);  // 00454E38 mov edx, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 00454E3C mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(0x7F897Cu));  // 00454E40 movss xmm0, dword ptr [0x007F897C]
    W32(c.eax + 0xCu, c.edx);  // 00454E48 mov [eax+0x0C], edx
    c.edx = R32(c.esp + 0x40u);  // 00454E4B mov edx, [esp+0x40]
    return Jump(c, 0x00454E4F);  // 00454E4B runs on into 00454E4F
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041F4A0) { decomp::BroLvl_prologue_WaitFramesLoop_41F4A0(ctx); }
DECOMP_FUNC(00420270) { decomp::BroLvl_prologue_WaitTillLoop_420270(ctx); }
DECOMP_FUNC(004286D0) { decomp::BroLvl_prologue_DroneDeathplant_WaitLoop_4286D0(ctx); }
DECOMP_FUNC(0042A4D0) { decomp::BroLvl_prologue_StukaFlyby_Wait_42A4D0(ctx); }
DECOMP_FUNC(00433C30) { decomp::BroLvl_prologue_Event2KickDoor_WaitTill_433C30(ctx); }
DECOMP_FUNC(00436120) { decomp::BroLvl_prologue_Event4TigerBomb_WaitTill_436120(ctx); }
DECOMP_FUNC(0043DA10) { decomp::BroLvl_prologue_JeepPassengerDrones_Wait_43DA10(ctx); }
DECOMP_FUNC(004468D0) { decomp::BroLvl_prologue_Event3Mortars_WaitLoop_4468D0(ctx); }
DECOMP_FUNC(00447F30) { decomp::BroLvl_prologue_WaitLoop_447F30(ctx); }
DECOMP_FUNC(0044DA60) { decomp::BroLvl_prologue_Event1Shermans_WaitFrames_44DA60(ctx); }
DECOMP_FUNC(004549D3) { decomp::BroLvl_prologue_Event1StukaCrash_WaitTill_4549D3(ctx); }
