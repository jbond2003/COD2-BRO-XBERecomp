// script / ORAN mission section, agent 1 round 83: oran level script functions (one per code shape; the functions of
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

// BroLvl_oran_Event2TowerPanzerGuy_WaitLoop_47F820 (0047F820): a piece of BroLvl_oran_Event2TowerPanzerGuy (+0x480); the texts tag_player, script_origin, turret_cover_org, m1garand, fraggrenade, trigger_regroup_gate; calls BroLvl_oran_Wait_HudSetTextByHash, Scr_Wait, ScriptString_FromText, DynArray_Reserve12_PROLOGUE, ScriptString_Release, Scr_WaitFrames, Scr_WaitTill, Scr_Free; the script interface's 0x922804, 0x9221A4, 0x922BA0, 0x92228C, 0x92261C, 0x922B20, 0x9222F0, 0x92252C, 0x9224FC, 0x922B24, 0x9221C4, 0x922540, 0x92250C, 0x922820, 0x922824, 0x922828, 0x922E0C, 0x92255C, 0x922268, 0x922794, 0x92282C, 0x922830, 0x9227C4, 0x9227E0, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_oran_Event2TowerPanzerGuy_WaitLoop_47F820(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0047F820 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0047F826 push 0xFFFFFFFF
    Push(c, 0x340B0Cu);  // 0047F828 push 0x340B0C
    Push(c, c.eax);  // 0047F82D push eax
    c.eax = R32(0x921D04u);  // 0047F82E mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 0047F833 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 0047F83A sub esp, 0x40
    Push(c, c.ebx);  // 0047F83D push ebx
    Push(c, c.ebp);  // 0047F83E push ebp
    Push(c, c.esi);  // 0047F83F push esi
    c.esi = 0u;  // 0047F840 xor esi, esi
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 0047F844 push edi
    if (ua != ub) {  // 0047F845 jz 0x0047F84C
        c.eax = c.eax + 0x4u;  // 0047F847 add eax, 0x04
        goto loc_0047F84E;  // 0047F84A jmp 0x0047F84E
    }
    c.eax = 0u;  // 0047F84C xor eax, eax
loc_0047F84E:
    LoadSS(c, 0, R32(0x922EACu));  // 0047F84E movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(c.eax);  // 0047F856 mov eax, [eax]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0047F858 movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 0047F85E mov edx, [esp+0x10]
    c.ecx = 0xA1498081u;  // 0047F862 mov ecx, 0xA1498081
    Push(c, c.edx);  // 0047F867 push edx
    Push(c, c.ecx);  // 0047F868 push ecx
    Push(c, c.ecx);  // 0047F869 push ecx
    c.ecx = c.esp;  // 0047F86A mov ecx, esp
    W32(c.ecx, c.eax);  // 0047F86C mov [ecx], eax
    CallAt(c, 0x00474790, 0x0047F873);  // 0047F86E call 0x00474790
    c.eax = R32(0x921D1Cu);  // 0047F873 mov eax, [0x00921D1C]
    Push(c, c.eax);  // 0047F878 push eax
    CallAt(c, R32(0x922804u), 0x0047F87F);  // 0047F879 call [0x00922804]
    c.esp = c.esp + 0x10u;  // 0047F87F add esp, 0x10
    if (c.eax != 0) goto loc_0047F8A4;  // 0047F884 jnz 0x0047F8A4
loc_0047F886:
    Push(c, 0x3DCCCCCDu);  // 0047F886 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0047F890);  // 0047F88B call 0x0011E4F0
    c.ecx = R32(0x921D1Cu);  // 0047F890 mov ecx, [0x00921D1C]
    Push(c, c.ecx);  // 0047F896 push ecx
    CallAt(c, R32(0x922804u), 0x0047F89D);  // 0047F897 call [0x00922804]
    c.esp = c.esp + 0x8u;  // 0047F89D add esp, 0x08
    if (c.eax == 0) goto loc_0047F886;  // 0047F8A2 jz 0x0047F886
loc_0047F8A4:
    c.eax = R32(0x921D04u);  // 0047F8A4 mov eax, [0x00921D04]
    if (c.eax != c.esi) {  // 0047F8AB jz 0x0047F8B2
        c.eax = c.eax + 0x4u;  // 0047F8AD add eax, 0x04
        goto loc_0047F8B4;  // 0047F8B0 jmp 0x0047F8B4
    }
    c.eax = 0u;  // 0047F8B2 xor eax, eax
loc_0047F8B4:
    c.eax = R32(c.eax);  // 0047F8B4 mov eax, [eax]
    Push(c, 0x9A0D43E2u);  // 0047F8B6 push 0x9A0D43E2
    Push(c, c.eax);  // 0047F8BB push eax
    CallAt(c, R32(0x9221A4u), 0x0047F8C2);  // 0047F8BC call [0x009221A4]
    c.edx = R32(0x921D1Cu);  // 0047F8C2 mov edx, [0x00921D1C]
    Push(c, 0xDE8903AAu);  // 0047F8C8 push 0xDE8903AA
    Push(c, c.edx);  // 0047F8CD push edx
    CallAt(c, R32(0x9221A4u), 0x0047F8D4);  // 0047F8CE call [0x009221A4]
    W32(c.esp + 0x30u, c.esi);  // 0047F8D4 mov [esp+0x30], esi
    W32(c.esp + 0x34u, c.esi);  // 0047F8D8 mov [esp+0x34], esi
    W32(c.esp + 0x38u, c.esi);  // 0047F8DC mov [esp+0x38], esi
    c.edi = R32(c.esp + 0x70u);  // 0047F8E0 mov edi, [esp+0x70]
    c.eax = c.esp + 0x3Cu;  // 0047F8E4 lea eax, [esp+0x3C]
    Push(c, c.edi);  // 0047F8E8 push edi
    Push(c, c.eax);  // 0047F8E9 push eax
    W32(c.esp + 0x70u, c.esi);  // 0047F8EA mov [esp+0x70], esi
    CallAt(c, R32(0x922BA0u), 0x0047F8F4);  // 0047F8EE call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0047F8F4 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0047F8F6 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x5Cu, c.ecx);  // 0047F8FE mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0047F902 mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 0047F905 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 0047F909 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x5Cu;  // 0047F90C lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0047F910 push ecx
    c.edx = c.esp + 0x54u;  // 0047F911 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0047F915 push edx
    W32(c.esp + 0x6Cu, c.eax);  // 0047F916 mov [esp+0x6C], eax
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0047F91A movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0047F920 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0047F926 movss [esp+0x60], xmm0
    CallAt(c, R32(0x92228Cu), 0x0047F932);  // 0047F92C call [0x0092228C]
    c.ecx = R32(c.esp + 0x5Cu);  // 0047F932 mov ecx, [esp+0x5C]
    c.eax = R32(c.esp + 0x58u);  // 0047F936 mov eax, [esp+0x58]
    c.edx = R32(c.esp + 0x60u);  // 0047F93A mov edx, [esp+0x60]
    c.esp = c.esp + 0x20u;  // 0047F93E add esp, 0x20
    W32(c.esp + 0x30u, c.ecx);  // 0047F941 mov [esp+0x30], ecx
    Push(c, 0x838A54u);  // 0047F945 push 0x838A54
    c.ecx = c.esp + 0x14u;  // 0047F94A lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.eax);  // 0047F94E mov [esp+0x30], eax
    W32(c.esp + 0x38u, c.edx);  // 0047F952 mov [esp+0x38], edx
    CallAt(c, 0x0011EB50, 0x0047F95B);  // 0047F956 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0047F95B movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x10u;  // 0047F963 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0047F967 push eax
    c.ecx = c.esp + 0x3Cu;  // 0047F968 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0047F96C push ecx
    Push(c, c.edi);  // 0047F96D push edi
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 0047F96E mov byte ptr [esp+0x64], 0x01
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0047F973 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0047F979 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0047F97F movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0047F98B);  // 0047F985 call [0x0092261C]
    c.ecx = R32(c.esp + 0x4Cu);  // 0047F98B mov ecx, [esp+0x4C]
    c.edx = R32(c.esp + 0x44u);  // 0047F98F mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0047F993 mov eax, [esp+0x48]
    c.esp = c.esp + 0xCu;  // 0047F997 add esp, 0x0C
    W32(c.esp + 0x4Cu, c.ecx);  // 0047F99A mov [esp+0x4C], ecx
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0047F99E movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EC84u));  // 0047F9A4 addss xmm0, [0x0083EC84]
    W32(c.esp + 0x44u, c.edx);  // 0047F9AC mov [esp+0x44], edx
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 0047F9B0 movss xmm2, dword ptr [esp+0x44]
    W32(c.esp + 0x48u, c.eax);  // 0047F9B6 mov [esp+0x48], eax
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 0047F9BA movss xmm1, dword ptr [esp+0x48]
    Push(c, 0x4u);  // 0047F9C0 push 0x04
    Push(c, 0x1u);  // 0047F9C2 push 0x01
    c.ecx = c.esp + 0x28u;  // 0047F9C4 lea ecx, [esp+0x28]
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 0047F9C8 movss [esp+0x4C], xmm2
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 0047F9CE movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0047F9D4 movss [esp+0x54], xmm0
    CallAt(c, 0x0045CDE0, 0x0047F9DF);  // 0047F9DA call 0x0045CDE0
    c.ebp = R32(c.esp + 0x20u);  // 0047F9DF mov ebp, [esp+0x20]
    c.eax = R32(c.esp + 0x44u);  // 0047F9E3 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0047F9E7 mov ecx, [esp+0x48]
    c.edx = c.ebp;  // 0047F9EB mov edx, ebp
    W32(c.edx, c.eax);  // 0047F9ED mov [edx], eax
    c.eax = R32(c.esp + 0x4Cu);  // 0047F9EF mov eax, [esp+0x4C]
    W32(c.edx + 0x4u, c.ecx);  // 0047F9F3 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 0047F9F6 mov [edx+0x08], eax
    c.ecx = c.esp + 0x10u;  // 0047F9F9 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0047F9FD mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0047FA07);  // 0047FA02 call 0x0011D640
    LoadSS(c, 0, R32(0x7E5BF0u));  // 0047FA07 movss xmm0, dword ptr [0x007E5BF0]
    LoadSS(c, 4, R32(c.esp + 0x34u));  // 0047FA0F movss xmm4, dword ptr [esp+0x34]
    LoadSS(c, 5, R32(c.esp + 0x30u));  // 0047FA15 movss xmm5, dword ptr [esp+0x30]
    LoadSS(c, 6, R32(c.esp + 0x2Cu));  // 0047FA1B movss xmm6, dword ptr [esp+0x2C]
    ua = R32(c.esp + 0x28u); ub = c.esi;
    c.xmm[1] = c.xmm[4];  // 0047FA25 movaps xmm1, xmm4
    c.xmm[2] = c.xmm[5];  // 0047FA28 movaps xmm2, xmm5
    c.xmm[3] = c.xmm[6];  // 0047FA2B movaps xmm3, xmm6
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0047FA2E mulss xmm1, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0047FA32 mulss xmm2, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0047FA36 mulss xmm3, xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0047FA3A movss [esp+0x10], xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0047FA40 movss [esp+0x14], xmm2
    W32(c.esp + 0x44u, c.xmm[3].u[0]);  // 0047FA46 movss [esp+0x44], xmm3
    if (ua <= ub) {  // 0047FA4C jnbe 0x0047FA83
        Push(c, 0x4u);  // 0047FA4E push 0x04
        Push(c, 0x1u);  // 0047FA50 push 0x01
        c.ecx = c.esp + 0x28u;  // 0047FA52 lea ecx, [esp+0x28]
        CallAt(c, 0x0045CDE0, 0x0047FA5B);  // 0047FA56 call 0x0045CDE0
        LoadSS(c, 5, R32(c.esp + 0x30u));  // 0047FA5B movss xmm5, dword ptr [esp+0x30]
        LoadSS(c, 4, R32(c.esp + 0x34u));  // 0047FA61 movss xmm4, dword ptr [esp+0x34]
        LoadSS(c, 3, R32(c.esp + 0x44u));  // 0047FA67 movss xmm3, dword ptr [esp+0x44]
        LoadSS(c, 6, R32(c.esp + 0x2Cu));  // 0047FA6D movss xmm6, dword ptr [esp+0x2C]
        LoadSS(c, 2, R32(c.esp + 0x14u));  // 0047FA73 movss xmm2, dword ptr [esp+0x14]
        LoadSS(c, 1, R32(c.esp + 0x10u));  // 0047FA79 movss xmm1, dword ptr [esp+0x10]
        c.ebp = R32(c.esp + 0x20u);  // 0047FA7F mov ebp, [esp+0x20]
    }
    LoadSS(c, 0, R32(c.ebp + 0x8u));  // 0047FA83 movss xmm0, dword ptr [ebp+0x08]
    ua = R32(c.esp + 0x28u); ub = 0x1u;
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0047FA8D addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ebp + 0x4u));  // 0047FA91 movss xmm1, dword ptr [ebp+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBB8u);  // 0047FA96 subss xmm0, [0x0083EBB8]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0047FA9E addss xmm1, xmm2
    LoadSS(c, 2, R32(c.ebp));  // 0047FAA2 movss xmm2, dword ptr [ebp]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0047FAA7 addss xmm2, xmm3
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 0047FAAB movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0047FAB1 movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0047FAB7 movss [esp+0x4C], xmm0
    c.ebx = 0x2u;  // 0047FABD mov ebx, 0x02
    if (ua > ub) {  // 0047FAC2 jbe 0x0047FAC9
        c.eax = c.ebp + 0xCu;  // 0047FAC4 lea eax, [ebp+0x0C]
        goto loc_0047FAF2;  // 0047FAC7 jmp 0x0047FAF2
    }
    Push(c, 0x5u);  // 0047FAC9 push 0x05
    Push(c, c.ebx);  // 0047FACB push ebx
    c.ecx = c.esp + 0x28u;  // 0047FACC lea ecx, [esp+0x28]
    CallAt(c, 0x0045CDE0, 0x0047FAD5);  // 0047FAD0 call 0x0045CDE0
    c.eax = R32(c.esp + 0x20u);  // 0047FAD5 mov eax, [esp+0x20]
    LoadSS(c, 5, R32(c.esp + 0x30u));  // 0047FAD9 movss xmm5, dword ptr [esp+0x30]
    LoadSS(c, 4, R32(c.esp + 0x34u));  // 0047FADF movss xmm4, dword ptr [esp+0x34]
    LoadSS(c, 6, R32(c.esp + 0x2Cu));  // 0047FAE5 movss xmm6, dword ptr [esp+0x2C]
    c.ebp = R32(c.esp + 0x20u);  // 0047FAEB mov ebp, [esp+0x20]
    c.eax = c.eax + 0xCu;  // 0047FAEF add eax, 0x0C
loc_0047FAF2:
    c.ecx = R32(c.esp + 0x44u);  // 0047FAF2 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 0047FAF6 mov edx, [esp+0x48]
    LoadSS(c, 0, R32(0x7BD0C8u));  // 0047FAFA movss xmm0, dword ptr [0x007BD0C8]
    W32(c.eax, c.ecx);  // 0047FB02 mov [eax], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 0047FB04 mov ecx, [esp+0x4C]
    W32(c.eax + 0x4u, c.edx);  // 0047FB08 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0047FB0B mov [eax+0x08], ecx
    ua = R32(c.esp + 0x28u); ub = 0x1u;
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0047FB13 mulss xmm4, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 0047FB17 mulss xmm5, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0047FB1B mulss xmm6, xmm0
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 0047FB1F movss [esp+0x14], xmm4
    W32(c.esp + 0x10u, c.xmm[5].u[0]);  // 0047FB25 movss [esp+0x10], xmm5
    W32(c.esp + 0x44u, c.xmm[6].u[0]);  // 0047FB2B movss [esp+0x44], xmm6
    if (ua <= ub) {  // 0047FB31 jnbe 0x0047FB4A
        Push(c, 0x5u);  // 0047FB33 push 0x05
        Push(c, c.ebx);  // 0047FB35 push ebx
        c.ecx = c.esp + 0x28u;  // 0047FB36 lea ecx, [esp+0x28]
        CallAt(c, 0x0045CDE0, 0x0047FB3F);  // 0047FB3A call 0x0045CDE0
        c.eax = R32(c.esp + 0x20u);  // 0047FB3F mov eax, [esp+0x20]
        c.ebp = R32(c.esp + 0x20u);  // 0047FB43 mov ebp, [esp+0x20]
        c.eax = c.eax + 0xCu;  // 0047FB47 add eax, 0x0C
    }
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0047FB4A movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0047FB4F movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 0047FB54 movss xmm2, dword ptr [eax]
    ua = R32(c.esp + 0x28u); ub = c.ebx;
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0047FB5C addss xmm0, [esp+0x14]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x10u));  // 0047FB62 addss xmm1, [esp+0x10]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x44u));  // 0047FB68 addss xmm2, [esp+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83F01Cu);  // 0047FB6E subss xmm0, [0x0083F01C]
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 0047FB76 movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0047FB7C movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0047FB82 movss [esp+0x4C], xmm0
    if (ua > ub) {  // 0047FB88 jbe 0x0047FB8F
        c.eax = c.ebp + 0x18u;  // 0047FB8A lea eax, [ebp+0x18]
        goto loc_0047FBA7;  // 0047FB8D jmp 0x0047FBA7
    }
    Push(c, 0x6u);  // 0047FB8F push 0x06
    Push(c, 0x3u);  // 0047FB91 push 0x03
    c.ecx = c.esp + 0x28u;  // 0047FB93 lea ecx, [esp+0x28]
    CallAt(c, 0x0045CDE0, 0x0047FB9C);  // 0047FB97 call 0x0045CDE0
    c.eax = R32(c.esp + 0x20u);  // 0047FB9C mov eax, [esp+0x20]
    c.ebp = R32(c.esp + 0x20u);  // 0047FBA0 mov ebp, [esp+0x20]
    c.eax = c.eax + 0x18u;  // 0047FBA4 add eax, 0x18
loc_0047FBA7:
    c.edx = R32(c.esp + 0x44u);  // 0047FBA7 mov edx, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0047FBAB mov ecx, [esp+0x48]
    W32(c.eax, c.edx);  // 0047FBAF mov [eax], edx
    c.edx = R32(c.esp + 0x4Cu);  // 0047FBB1 mov edx, [esp+0x4C]
    W32(c.eax + 0x4u, c.ecx);  // 0047FBB5 mov [eax+0x04], ecx
    Push(c, 0x83AB88u);  // 0047FBB8 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 0047FBBD lea ecx, [esp+0x14]
    W32(c.eax + 0x8u, c.edx);  // 0047FBC1 mov [eax+0x08], edx
    CallAt(c, 0x0011EB50, 0x0047FBC9);  // 0047FBC4 call 0x0011EB50
    c.eax = R32(0x921D1Cu);  // 0047FBC9 mov eax, [0x00921D1C]
    Push(c, c.eax);  // 0047FBCE push eax
    c.ecx = c.esp + 0x3Cu;  // 0047FBCF lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0047FBD3 push ecx
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0047FBD4 mov byte ptr [esp+0x60], bl
    CallAt(c, R32(0x922B20u), 0x0047FBDE);  // 0047FBD8 call [0x00922B20]
    c.edx = R32(c.eax);  // 0047FBDE mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 0047FBE0 mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0047FBE4 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 0047FBE7 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 0047FBEB mov edx, [eax+0x08]
    Push(c, c.esi);  // 0047FBEE push esi
    c.eax = c.esp + 0x50u;  // 0047FBEF lea eax, [esp+0x50]
    Push(c, c.eax);  // 0047FBF3 push eax
    c.ecx = c.esp + 0x20u;  // 0047FBF4 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0047FBF8 push ecx
    W32(c.esp + 0x60u, c.edx);  // 0047FBF9 mov [esp+0x60], edx
    CallAt(c, R32(0x9222F0u), 0x0047FC03);  // 0047FBFD call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0047FC03 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0047FC06 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0047FC0A mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0047FC14);  // 0047FC0F call 0x0011D640
    c.edx = R32(0x921D04u);  // 0047FC14 mov edx, [0x00921D04]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x888u)));  // 0047FC1A mov al, byte ptr [edx+0x888]
    if ((c.eax & 0xFF) == 0) {  // 0047FC22 jnz 0x0047FD16
        c.eax = R32(0x921D1Cu);  // 0047FC28 mov eax, [0x00921D1C]
        Push(c, c.eax);  // 0047FC2D push eax
        Push(c, c.edi);  // 0047FC2E push edi
        CallAt(c, R32(0x92252Cu), 0x0047FC35);  // 0047FC2F call [0x0092252C]
        c.esp = c.esp + 0x8u;  // 0047FC35 add esp, 0x08
        Push(c, 0x83AB88u);  // 0047FC38 push 0x83AB88
        c.ecx = c.esp + 0x14u;  // 0047FC3D lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0047FC46);  // 0047FC41 call 0x0011EB50
        c.ecx = R32(0x921D1Cu);  // 0047FC46 mov ecx, [0x00921D1C]
        Push(c, c.ecx);  // 0047FC4C push ecx
        c.edx = c.esp + 0x3Cu;  // 0047FC4D lea edx, [esp+0x3C]
        Push(c, c.edx);  // 0047FC51 push edx
        W8(c.esp + 0x60u, uint8_t(0x3u));  // 0047FC52 mov byte ptr [esp+0x60], 0x03
        CallAt(c, R32(0x922B20u), 0x0047FC5D);  // 0047FC57 call [0x00922B20]
        c.ecx = R32(c.eax);  // 0047FC5D mov ecx, [eax]
        W32(c.esp + 0x4Cu, c.ecx);  // 0047FC5F mov [esp+0x4C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0047FC63 mov edx, [eax+0x04]
        W32(c.esp + 0x50u, c.edx);  // 0047FC66 mov [esp+0x50], edx
        c.eax = R32(c.eax + 0x8u);  // 0047FC6A mov eax, [eax+0x08]
        Push(c, c.esi);  // 0047FC6D push esi
        c.ecx = c.esp + 0x50u;  // 0047FC6E lea ecx, [esp+0x50]
        Push(c, c.ecx);  // 0047FC72 push ecx
        c.edx = c.esp + 0x20u;  // 0047FC73 lea edx, [esp+0x20]
        Push(c, c.edx);  // 0047FC77 push edx
        W32(c.esp + 0x60u, c.eax);  // 0047FC78 mov [esp+0x60], eax
        CallAt(c, R32(0x9222F0u), 0x0047FC82);  // 0047FC7C call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 0047FC82 add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 0047FC85 lea ecx, [esp+0x10]
        c.ebx = c.eax;  // 0047FC89 mov ebx, eax
        W8(c.esp + 0x58u, uint8_t(0x0u));  // 0047FC8B mov byte ptr [esp+0x58], 0x00
        CallAt(c, 0x0011D640, 0x0047FC95);  // 0047FC90 call 0x0011D640
        c.eax = R32(0x921D1Cu);  // 0047FC95 mov eax, [0x00921D1C]
        Push(c, c.ebx);  // 0047FC9A push ebx
        Push(c, c.eax);  // 0047FC9B push eax
        CallAt(c, R32(0x9224FCu), 0x0047FCA2);  // 0047FC9C call [0x009224FC]
        c.esp = c.esp + 0x8u;  // 0047FCA2 add esp, 0x08
        Push(c, 0x838A54u);  // 0047FCA5 push 0x838A54
        c.ecx = c.esp + 0x14u;  // 0047FCAA lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0047FCB3);  // 0047FCAE call 0x0011EB50
        LoadSS(c, 0, R32(0x922EB8u));  // 0047FCB3 movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x10u;  // 0047FCBB lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0047FCBF push ecx
        c.edx = c.esp + 0x3Cu;  // 0047FCC0 lea edx, [esp+0x3C]
        Push(c, c.edx);  // 0047FCC4 push edx
        Push(c, c.edi);  // 0047FCC5 push edi
        W8(c.esp + 0x64u, uint8_t(0x4u));  // 0047FCC6 mov byte ptr [esp+0x64], 0x04
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0047FCCB movss [esp+0x44], xmm0
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0047FCD1 movss [esp+0x48], xmm0
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0047FCD7 movss [esp+0x4C], xmm0
        CallAt(c, R32(0x92261Cu), 0x0047FCE3);  // 0047FCDD call [0x0092261C]
        c.ecx = R32(c.esp + 0x44u);  // 0047FCE3 mov ecx, [esp+0x44]
        c.edx = R32(c.esp + 0x48u);  // 0047FCE7 mov edx, [esp+0x48]
        c.eax = c.esp;  // 0047FCEB mov eax, esp
        W32(c.eax, c.ecx);  // 0047FCED mov [eax], ecx
        c.ecx = R32(c.esp + 0x4Cu);  // 0047FCEF mov ecx, [esp+0x4C]
        W32(c.eax + 0x4u, c.edx);  // 0047FCF3 mov [eax+0x04], edx
        Push(c, c.ebx);  // 0047FCF6 push ebx
        W32(c.eax + 0x8u, c.ecx);  // 0047FCF7 mov [eax+0x08], ecx
        CallAt(c, R32(0x922B24u), 0x0047FD00);  // 0047FCFA call [0x00922B24]
        c.esp = c.esp + 0x10u;  // 0047FD00 add esp, 0x10
        c.ecx = c.esp + 0x10u;  // 0047FD03 lea ecx, [esp+0x10]
        W8(c.esp + 0x58u, uint8_t(0x0u));  // 0047FD07 mov byte ptr [esp+0x58], 0x00
        CallAt(c, 0x0011D640, 0x0047FD11);  // 0047FD0C call 0x0011D640
        goto loc_0047FDD2;  // 0047FD11 jmp 0x0047FDD2
    }
    Push(c, 0x7FA53Cu);  // 0047FD16 push 0x7FA53C
    c.ecx = c.esp + 0x14u;  // 0047FD1B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047FD24);  // 0047FD1F call 0x0011EB50
    Push(c, c.esi);  // 0047FD24 push esi
    Push(c, c.esi);  // 0047FD25 push esi
    Push(c, c.esi);  // 0047FD26 push esi
    c.edx = c.esp + 0x1Cu;  // 0047FD27 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0047FD2B push 0xD786B4C
    Push(c, c.edx);  // 0047FD30 push edx
    W8(c.esp + 0x6Cu, uint8_t(0x5u));  // 0047FD31 mov byte ptr [esp+0x6C], 0x05
    CallAt(c, R32(0x9221C4u), 0x0047FD3C);  // 0047FD36 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0047FD3C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0047FD3F lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0047FD43 mov edi, eax
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0047FD45 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0047FD4F);  // 0047FD4A call 0x0011D640
    Push(c, c.edi);  // 0047FD4F push edi
    CallAt(c, R32(0x922540u), 0x0047FD56);  // 0047FD50 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0047FD56 add esp, 0x04
    Push(c, 0x83AB88u);  // 0047FD59 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 0047FD5E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047FD67);  // 0047FD62 call 0x0011EB50
    c.eax = R32(0x921D1Cu);  // 0047FD67 mov eax, [0x00921D1C]
    Push(c, c.eax);  // 0047FD6C push eax
    c.ecx = c.esp + 0x3Cu;  // 0047FD6D lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0047FD71 push ecx
    W8(c.esp + 0x60u, uint8_t(0x6u));  // 0047FD72 mov byte ptr [esp+0x60], 0x06
    CallAt(c, R32(0x922B20u), 0x0047FD7D);  // 0047FD77 call [0x00922B20]
    c.edx = R32(c.eax);  // 0047FD7D mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 0047FD7F mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0047FD83 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 0047FD86 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 0047FD8A mov edx, [eax+0x08]
    Push(c, c.esi);  // 0047FD8D push esi
    c.eax = c.esp + 0x50u;  // 0047FD8E lea eax, [esp+0x50]
    Push(c, c.eax);  // 0047FD92 push eax
    c.ecx = c.esp + 0x20u;  // 0047FD93 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0047FD97 push ecx
    W32(c.esp + 0x60u, c.edx);  // 0047FD98 mov [esp+0x60], edx
    CallAt(c, R32(0x9222F0u), 0x0047FDA2);  // 0047FD9C call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0047FDA2 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0047FDA5 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 0047FDA9 mov ebx, eax
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0047FDAB mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0047FDB5);  // 0047FDB0 call 0x0011D640
    c.edx = R32(0x921D1Cu);  // 0047FDB5 mov edx, [0x00921D1C]
    Push(c, c.edx);  // 0047FDBB push edx
    CallAt(c, R32(0x92250Cu), 0x0047FDC2);  // 0047FDBC call [0x0092250C]
    c.eax = R32(0x921D1Cu);  // 0047FDC2 mov eax, [0x00921D1C]
    Push(c, c.ebx);  // 0047FDC7 push ebx
    Push(c, c.eax);  // 0047FDC8 push eax
    CallAt(c, R32(0x9224FCu), 0x0047FDCF);  // 0047FDC9 call [0x009224FC]
    c.esp = c.esp + 0xCu;  // 0047FDCF add esp, 0x0C
loc_0047FDD2:
    c.ecx = R32(0x921D1Cu);  // 0047FDD2 mov ecx, [0x00921D1C]
    Push(c, 0x1u);  // 0047FDD8 push 0x01
    Push(c, c.ecx);  // 0047FDDA push ecx
    CallAt(c, R32(0x922820u), 0x0047FDE1);  // 0047FDDB call [0x00922820]
    c.edx = R32(0x921D1Cu);  // 0047FDE1 mov edx, [0x00921D1C]
    Push(c, 0x1u);  // 0047FDE7 push 0x01
    Push(c, c.edx);  // 0047FDE9 push edx
    CallAt(c, R32(0x922824u), 0x0047FDF0);  // 0047FDEA call [0x00922824]
    c.eax = R32(0x921D1Cu);  // 0047FDF0 mov eax, [0x00921D1C]
    Push(c, 0x1u);  // 0047FDF5 push 0x01
    Push(c, c.eax);  // 0047FDF7 push eax
    CallAt(c, R32(0x922828u), 0x0047FDFE);  // 0047FDF8 call [0x00922828]
    c.ecx = R32(0x921D1Cu);  // 0047FDFE mov ecx, [0x00921D1C]
    Push(c, c.esi);  // 0047FE04 push esi
    Push(c, c.ecx);  // 0047FE05 push ecx
    CallAt(c, R32(0x922E0Cu), 0x0047FE0C);  // 0047FE06 call [0x00922E0C]
    c.edx = R32(0x921D1Cu);  // 0047FE0C mov edx, [0x00921D1C]
    Push(c, 0x1u);  // 0047FE12 push 0x01
    Push(c, c.edx);  // 0047FE14 push edx
    CallAt(c, R32(0x92255Cu), 0x0047FE1B);  // 0047FE15 call [0x0092255C]
    c.eax = R32(0x921D04u);  // 0047FE1B mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x9BCu);  // 0047FE20 mov eax, [eax+0x9BC]
    LoadSS(c, 0, R32(0x83EC84u));  // 0047FE26 movss xmm0, dword ptr [0x0083EC84]
    Push(c, c.eax);  // 0047FE2E push eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0047FE2F movss [esp+0x3C], xmm0
    CallAt(c, R32(0x92250Cu), 0x0047FE3B);  // 0047FE35 call [0x0092250C]
    c.ecx = R32(0x921D04u);  // 0047FE3B mov ecx, [0x00921D04]
    Push(c, c.esi);  // 0047FE41 push esi
    W8(c.ecx + 0x855u, uint8_t(0x0u));  // 0047FE42 mov byte ptr [ecx+0x855], 0x00
    CallAt(c, 0x0011E540, 0x0047FE4E);  // 0047FE49 call 0x0011E540
    c.edx = R32(0x921D1Cu);  // 0047FE4E mov edx, [0x00921D1C]
    Push(c, c.esi);  // 0047FE54 push esi
    Push(c, c.edx);  // 0047FE55 push edx
    CallAt(c, R32(0x92255Cu), 0x0047FE5C);  // 0047FE56 call [0x0092255C]
    c.edx = R32(c.esp + 0x60u);  // 0047FE5C mov edx, [esp+0x60]
    c.eax = 0u;  // 0047FE60 xor eax, eax
    c.esp = c.esp + 0x38u;  // 0047FE62 add esp, 0x38
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.esi)) ? 1u : 0u);  // 0047FE67 setnle al
    if (c.eax == c.esi) goto loc_0047FF98;  // 0047FE6C jz 0x0047FF98
loc_0047FE72:
    if (c.esi < R32(c.esp + 0x28u)) {  // 0047FE76 jnb 0x0047FE82
        c.edi = c.esi + c.esi * 2;  // 0047FE78 lea edi, [esi+esi*2]
        c.edi = c.edi << 2u;  // 0047FE7B shl edi, 0x02
        c.ebp = c.ebp + c.edi;  // 0047FE7E add ebp, edi
        goto loc_0047FEA0;  // 0047FE80 jmp 0x0047FEA0
    }
    c.eax = c.esi + 0x4u;  // 0047FE82 lea eax, [esi+0x04]
    Push(c, c.eax);  // 0047FE85 push eax
    c.ecx = c.esi + 0x1u;  // 0047FE86 lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 0047FE89 push ecx
    c.ecx = c.esp + 0x28u;  // 0047FE8A lea ecx, [esp+0x28]
    CallAt(c, 0x0045CDE0, 0x0047FE93);  // 0047FE8E call 0x0045CDE0
    c.edx = R32(c.esp + 0x20u);  // 0047FE93 mov edx, [esp+0x20]
    c.edi = c.esi + c.esi * 2;  // 0047FE97 lea edi, [esi+esi*2]
    c.edi = c.edi << 2u;  // 0047FE9A shl edi, 0x02
    c.ebp = c.edi + c.edx * 1;  // 0047FE9D lea ebp, [edi+edx*1]
loc_0047FEA0:
    c.eax = R32(0x921D1Cu);  // 0047FEA0 mov eax, [0x00921D1C]
    Push(c, c.eax);  // 0047FEA5 push eax
    c.ecx = c.esp + 0x3Cu;  // 0047FEA6 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0047FEAA push ecx
    CallAt(c, R32(0x922B20u), 0x0047FEB1);  // 0047FEAB call [0x00922B20]
    c.edx = R32(c.eax);  // 0047FEB1 mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 0047FEB3 mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0047FEB7 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 0047FEBA mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 0047FEBE mov edx, [eax+0x08]
    c.eax = c.ebp;  // 0047FEC1 mov eax, ebp
    Push(c, c.eax);  // 0047FEC3 push eax
    c.eax = c.esp + 0x50u;  // 0047FEC4 lea eax, [esp+0x50]
    Push(c, c.eax);  // 0047FEC8 push eax
    W32(c.esp + 0x5Cu, c.edx);  // 0047FEC9 mov [esp+0x5C], edx
    CallAt(c, R32(0x922268u), 0x0047FED3);  // 0047FECD call [0x00922268]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0047FED3 fdiv [esp+0x20]
    c.eax = R32(c.esp + 0x38u);  // 0047FED7 mov eax, [esp+0x38]
    c.esp = c.esp + 0x10u;  // 0047FEDB add esp, 0x10
    ua = c.esi;
    FstpF(c, c.esp + 0x14u);  // 0047FEE0 fstp [esp+0x14]
    if (ua == 0) {  // 0047FEE4 jnz 0x0047FF37
        ua = c.eax;
        c.edi = R32(c.esp + 0x14u);  // 0047FEE8 mov edi, [esp+0x14]
        W32(c.esp + 0x18u, c.edi);  // 0047FEEC mov [esp+0x18], edi
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 0047FEF0 movss xmm0, dword ptr [esp+0x18]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 0047FEF6 mulss xmm0, [0x0083EB24]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0047FEFE movss [esp+0x1C], xmm0
        if (int32_t(ua) == 0) {  // 0047FF04 jnbe 0x0047FF13
            Push(c, 0x4u);  // 0047FF06 push 0x04
            Push(c, 0x1u);  // 0047FF08 push 0x01
            c.ecx = c.esp + 0x28u;  // 0047FF0A lea ecx, [esp+0x28]
            CallAt(c, 0x0045CDE0, 0x0047FF13);  // 0047FF0E call 0x0045CDE0
        }
        c.ecx = R32(c.esp + 0x1Cu);  // 0047FF13 mov ecx, [esp+0x1C]
        c.edx = R32(c.esp + 0x20u);  // 0047FF17 mov edx, [esp+0x20]
        Push(c, 0x0u);  // 0047FF1B push 0x00
        Push(c, c.ecx);  // 0047FF1D push ecx
        Push(c, c.edi);  // 0047FF1E push edi
        Push(c, c.edx);  // 0047FF1F push edx
        Push(c, c.ebx);  // 0047FF20 push ebx
        CallAt(c, R32(0x922794u), 0x0047FF27);  // 0047FF21 call [0x00922794]
        LoadSS(c, 0, R32(0x83EE48u));  // 0047FF27 movss xmm0, dword ptr [0x0083EE48]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0047FF2F movss [esp+0x24], xmm0
        goto loc_0047FF64;  // 0047FF35 jmp 0x0047FF64
    }
    if (c.esi >= c.eax) {  // 0047FF39 jb 0x0047FF53
        c.eax = c.esi + 0x4u;  // 0047FF3B lea eax, [esi+0x04]
        Push(c, c.eax);  // 0047FF3E push eax
        c.ecx = c.esi + 0x1u;  // 0047FF3F lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0047FF42 push ecx
        c.ecx = c.esp + 0x28u;  // 0047FF43 lea ecx, [esp+0x28]
        CallAt(c, 0x0045CDE0, 0x0047FF4C);  // 0047FF47 call 0x0045CDE0
        c.edx = R32(c.esp + 0x20u);  // 0047FF4C mov edx, [esp+0x20]
        c.ebp = c.edi + c.edx * 1;  // 0047FF50 lea ebp, [edi+edx*1]
    }
    c.eax = R32(c.esp + 0x14u);  // 0047FF53 mov eax, [esp+0x14]
    Push(c, 0x0u);  // 0047FF57 push 0x00
    Push(c, 0x0u);  // 0047FF59 push 0x00
    Push(c, c.eax);  // 0047FF5B push eax
    Push(c, c.ebp);  // 0047FF5C push ebp
    Push(c, c.ebx);  // 0047FF5D push ebx
    CallAt(c, R32(0x922794u), 0x0047FF64);  // 0047FF5E call [0x00922794]
loc_0047FF64:
    c.esp = c.esp + 0x14u;  // 0047FF64 add esp, 0x14
    c.eax = 0x2A63B2D6u;  // 0047FF67 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 0047FF6C push eax
    Push(c, c.ecx);  // 0047FF6D push ecx
    c.eax = c.esp;  // 0047FF6E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0047FF70 mov [esp+0x20], esp
    W32(c.eax, c.ebx);  // 0047FF74 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x0047FF7B);  // 0047FF76 call 0x0011E570
    c.edx = R32(c.esp + 0x30u);  // 0047FF7B mov edx, [esp+0x30]
    c.ebp = R32(c.esp + 0x28u);  // 0047FF7F mov ebp, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 0047FF83 add esp, 0x08
    c.esi = c.esi + 1u;  // 0047FF86 inc esi
    c.eax = 0u;  // 0047FF87 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0047FF8B setl al
    if (c.eax != 0) goto loc_0047FE72;  // 0047FF90 jnz 0x0047FE72
    c.esi = 0u;  // 0047FF96 xor esi, esi
loc_0047FF98:
    c.ecx = R32(0x921D1Cu);  // 0047FF98 mov ecx, [0x00921D1C]
    Push(c, c.ecx);  // 0047FF9E push ecx
    CallAt(c, R32(0x92250Cu), 0x0047FFA5);  // 0047FF9F call [0x0092250C]
    Push(c, c.ebx);  // 0047FFA5 push ebx
    CallAt(c, R32(0x922540u), 0x0047FFAC);  // 0047FFA6 call [0x00922540]
    c.edx = R32(0x921D04u);  // 0047FFAC mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x7F8u);  // 0047FFB2 mov eax, [edx+0x7F8]
    Push(c, 0x1u);  // 0047FFB8 push 0x01
    Push(c, c.eax);  // 0047FFBA push eax
    CallAt(c, R32(0x922828u), 0x0047FFC1);  // 0047FFBB call [0x00922828]
    c.eax = R32(0x921D04u);  // 0047FFC1 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x7F8u);  // 0047FFC6 mov eax, [eax+0x7F8]
    Push(c, 0x1u);  // 0047FFCC push 0x01
    Push(c, c.eax);  // 0047FFCE push eax
    CallAt(c, R32(0x92282Cu), 0x0047FFD5);  // 0047FFCF call [0x0092282C]
    c.ecx = R32(0x921D04u);  // 0047FFD5 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x7F8u);  // 0047FFDB mov eax, [ecx+0x7F8]
    Push(c, 0x1u);  // 0047FFE1 push 0x01
    Push(c, c.eax);  // 0047FFE3 push eax
    CallAt(c, R32(0x922830u), 0x0047FFEA);  // 0047FFE4 call [0x00922830]
    c.eax = R32(0x921D04u);  // 0047FFEA mov eax, [0x00921D04]
    c.esp = c.esp + 0x20u;  // 0047FFEF add esp, 0x20
    if (c.eax != c.esi) {  // 0047FFF4 jz 0x0047FFFB
        c.eax = c.eax + 0x4u;  // 0047FFF6 add eax, 0x04
        goto loc_0047FFFD;  // 0047FFF9 jmp 0x0047FFFD
    }
    c.eax = 0u;  // 0047FFFB xor eax, eax
loc_0047FFFD:
    c.eax = R32(c.eax);  // 0047FFFD mov eax, [eax]
    Push(c, 0x9A0D43E2u);  // 0047FFFF push 0x9A0D43E2
    Push(c, c.eax);  // 00480004 push eax
    CallAt(c, R32(0x9221A4u), 0x0048000B);  // 00480005 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0048000B add esp, 0x08
    Push(c, 0x7F88C0u);  // 0048000E push 0x7F88C0
    c.ecx = c.esp + 0x18u;  // 00480013 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0048001C);  // 00480017 call 0x0011EB50
    c.eax = R32(0x921D1Cu);  // 0048001C mov eax, [0x00921D1C]
    c.edx = c.esp + 0x14u;  // 00480021 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00480025 push edx
    Push(c, c.eax);  // 00480026 push eax
    W8(c.esp + 0x60u, uint8_t(0x7u));  // 00480027 mov byte ptr [esp+0x60], 0x07
    CallAt(c, R32(0x9227C4u), 0x00480032);  // 0048002C call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 00480032 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00480035 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 00480039 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x00480043);  // 0048003E call 0x0011D640
    Push(c, 0x839978u);  // 00480043 push 0x839978
    c.ecx = c.esp + 0x18u;  // 00480048 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00480051);  // 0048004C call 0x0011EB50
    c.edx = R32(0x921D1Cu);  // 00480051 mov edx, [0x00921D1C]
    c.ecx = c.esp + 0x14u;  // 00480057 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0048005B push ecx
    Push(c, c.edx);  // 0048005C push edx
    W8(c.esp + 0x60u, uint8_t(0x8u));  // 0048005D mov byte ptr [esp+0x60], 0x08
    CallAt(c, R32(0x9227C4u), 0x00480068);  // 00480062 call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 00480068 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0048006B lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0048006F mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x00480079);  // 00480074 call 0x0011D640
    Push(c, 0x7F88C0u);  // 00480079 push 0x7F88C0
    c.ecx = c.esp + 0x18u;  // 0048007E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00480087);  // 00480082 call 0x0011EB50
    c.ecx = R32(0x921D1Cu);  // 00480087 mov ecx, [0x00921D1C]
    c.eax = c.esp + 0x14u;  // 0048008D lea eax, [esp+0x14]
    Push(c, c.eax);  // 00480091 push eax
    Push(c, c.ecx);  // 00480092 push ecx
    W8(c.esp + 0x60u, uint8_t(0x9u));  // 00480093 mov byte ptr [esp+0x60], 0x09
    CallAt(c, R32(0x9227E0u), 0x0048009E);  // 00480098 call [0x009227E0]
    c.esp = c.esp + 0x8u;  // 0048009E add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004800A1 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 004800A5 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x004800AF);  // 004800AA call 0x0011D640
    c.edx = R32(0x921D04u);  // 004800AF mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x7F8u);  // 004800B5 mov eax, [edx+0x7F8]
    Push(c, 0x1u);  // 004800BB push 0x01
    Push(c, c.eax);  // 004800BD push eax
    CallAt(c, R32(0x922828u), 0x004800C4);  // 004800BE call [0x00922828]
    c.eax = R32(0x921D04u);  // 004800C4 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x7F8u);  // 004800C9 mov eax, [eax+0x7F8]
    Push(c, 0x1u);  // 004800CF push 0x01
    Push(c, c.eax);  // 004800D1 push eax
    CallAt(c, R32(0x92282Cu), 0x004800D8);  // 004800D2 call [0x0092282C]
    c.ecx = R32(0x921D04u);  // 004800D8 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x7F8u);  // 004800DE mov eax, [ecx+0x7F8]
    Push(c, 0x1u);  // 004800E4 push 0x01
    Push(c, c.eax);  // 004800E6 push eax
    CallAt(c, R32(0x922830u), 0x004800ED);  // 004800E7 call [0x00922830]
    c.edx = R32(0x921D1Cu);  // 004800ED mov edx, [0x00921D1C]
    Push(c, 0x1u);  // 004800F3 push 0x01
    Push(c, c.edx);  // 004800F5 push edx
    CallAt(c, R32(0x92255Cu), 0x004800FC);  // 004800F6 call [0x0092255C]
    c.esp = c.esp + 0x20u;  // 004800FC add esp, 0x20
    Push(c, 0x7FA524u);  // 004800FF push 0x7FA524
    c.ecx = c.esp + 0x18u;  // 00480104 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0048010D);  // 00480108 call 0x0011EB50
    Push(c, c.esi);  // 0048010D push esi
    Push(c, c.esi);  // 0048010E push esi
    Push(c, c.esi);  // 0048010F push esi
    c.eax = c.esp + 0x20u;  // 00480110 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00480114 push 0xD786B4C
    Push(c, c.eax);  // 00480119 push eax
    W8(c.esp + 0x6Cu, uint8_t(0xAu));  // 0048011A mov byte ptr [esp+0x6C], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00480125);  // 0048011F call [0x009221C4]
    c.edi = c.eax;  // 00480125 mov edi, eax
    Push(c, 0x10u);  // 00480127 push 0x10
    CallAt(c, R32(0x922928u), 0x0048012F);  // 00480129 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0048012F add esp, 0x18
    if (c.eax != c.esi) {  // 00480134 jz 0x0048014F
        W32(c.eax, 0x7F4B00u);  // 00480136 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x471060u);  // 0048013C mov dword ptr [eax+0x04], 0x471060
        W32(c.eax + 0x8u, c.edi);  // 00480143 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0xD32323Du);  // 00480146 mov dword ptr [eax+0x0C], 0xD32323D
        goto loc_00480151;  // 0048014D jmp 0x00480151
    }
    c.eax = 0u;  // 0048014F xor eax, eax
loc_00480151:
    Push(c, c.esi);  // 00480151 push esi
    Push(c, c.eax);  // 00480152 push eax
    Push(c, c.edi);  // 00480153 push edi
    Push(c, c.esi);  // 00480154 push esi
    Push(c, c.esi);  // 00480155 push esi
    Push(c, c.esi);  // 00480156 push esi
    CallAt(c, R32(0x92216Cu), 0x0048015D);  // 00480157 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0048015D add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00480160 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 00480164 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x0048016E);  // 00480169 call 0x0011D640
    ua = c.ebp; ub = c.esi;
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 00480170 mov dword ptr [esp+0x58], 0xFFFFFFFF
    if (ua != ub) {  // 00480178 jz 0x00480183
        Push(c, c.ebp);  // 0048017A push ebp
        CallAt(c, 0x002F5E10, 0x00480180);  // 0048017B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00480180 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x50u);  // 00480183 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 00480187 pop edi
    c.esi = Pop(c);  // 00480188 pop esi
    c.ebp = Pop(c);  // 00480189 pop ebp
    W32(c.fs_base, c.ecx);  // 0048018A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00480191 pop ebx
    c.esp = c.esp + 0x4Cu;  // 00480192 add esp, 0x4C
    return Ret(c);  // 00480195 ret
}

// BroLvl_oran_StukaAttackRun_WaitTillLoop_4853F0 (004853F0): the texts start_shooting, targetname, oran_planes::Crash_Wait, stop_shooting, downed_stuka_explode, drop_bombs, shake, dust, stuka_dust, damage, damage_player, landing_sound, Oran_Spit_Land, bigexplosion, plane_explosion; calls ScrHandle_GetString2AE8, ScriptString_Release, ScrHandle_GetString2B10, ScriptString_Equals, Scr_AddThreadImport, ScriptString_FromText, ScrField_85AE1DDC_IsDefined_ORAN, ScrField_85AE1DDC_ORAN, ScrField_94CE1DDC_IsDefined_ORAN, ScrField_94CE1DDC_ORAN, ScrField_44AF95A3_ORAN, Scr_HashName, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Call16FC30_Args_171920, ScrVec_Call22B20, Scr_CallImport221DC, ScrField_16257847_ORAN, ScrField_1E04C0EB_IsDefined_ORAN, ScrField_1E04C0EB_ORAN, ScrField_E3889522_ORAN, ScrField_C4DEF844_ORAN, ScriptString_Copy, ScrString_PassToImport, Scr_WaitTillArgsNoFlag; the script interface's 0x922188, 0x922B90, 0x9221D0, 0x9221BC, 0x922888, 0x922990, 0x922928, 0x92216C, 0x9221A4, 0x922444, 0x922558, 0x922884, 0x922C2C; a loop; an SEH frame
void BroLvl_oran_StukaAttackRun_WaitTillLoop_4853F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004853F0 push 0xFFFFFFFF
    Push(c, 0x3411D2u);  // 004853F2 push 0x3411D2
    c.eax = R32(c.fs_base);  // 004853F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004853FD push eax
    W32(c.fs_base, c.esp);  // 004853FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xA8u;  // 00485405 sub esp, 0xA8
    Push(c, c.ebx);  // 0048540B push ebx
    Push(c, c.ebp);  // 0048540C push ebp
    Push(c, c.esi);  // 0048540D push esi
    Push(c, c.edi);  // 0048540E push edi
    c.esi = 0u;  // 0048540F xor esi, esi
    W32(c.esp + 0x18u, c.esi);  // 00485411 mov [esp+0x18], esi
    c.edi = R32(c.esp + 0xC8u);  // 00485415 mov edi, [esp+0xC8]
    Push(c, 0x8AB1D0Cu);  // 0048541C push 0x8AB1D0C
    Push(c, c.edi);  // 00485421 push edi
    CallAt(c, R32(0x922188u), 0x00485428);  // 00485422 call [0x00922188]
    Push(c, c.edi);  // 00485428 push edi
    CallAt(c, R32(0x922B90u), 0x0048542F);  // 00485429 call [0x00922B90]
    c.ecx = R32(0x8C62A0u);  // 0048542F mov ecx, [0x008C62A0]
    c.esp = c.esp + 0xCu;  // 00485435 add esp, 0x0C
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_00485F56;  // 0048543A jle 0x00485F56
    c.eax = c.esp + 0x24u;  // 00485440 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00485444 push eax
    c.ecx = c.esp + 0xD0u;  // 00485445 lea ecx, [esp+0xD0]
    CallAt(c, 0x00119BE0, 0x00485451);  // 0048544C call 0x00119BE0
    ua = R32(c.eax); ub = c.esi;
    c.ecx = c.esp + 0x24u;  // 00485453 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 00485457 setz bl
    CallAt(c, 0x0011D640, 0x0048545F);  // 0048545A call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_00485F56;  // 00485461 jnz 0x00485F56
    c.ecx = R32(c.esp + 0xCCu);  // 00485467 mov ecx, [esp+0xCC]
    c.edx = c.esp + 0x34u;  // 0048546E lea edx, [esp+0x34]
    W32(c.esp + 0x14u, c.ecx);  // 00485472 mov [esp+0x14], ecx
    Push(c, c.edx);  // 00485476 push edx
    c.ecx = c.esp + 0x18u;  // 00485477 lea ecx, [esp+0x18]
    CallAt(c, 0x00119C90, 0x00485480);  // 0048547B call 0x00119C90
    ua = R32(c.eax); ub = c.esi;
    c.ebx = 0x1u;  // 00485482 mov ebx, 0x01
    W32(c.esp + 0xC0u, c.esi);  // 00485487 mov [esp+0xC0], esi
    W32(c.esp + 0x18u, c.ebx);  // 0048548E mov [esp+0x18], ebx
    if (ua != ub) {  // 00485492 jz 0x004854C7
        c.eax = c.esp + 0x24u;  // 00485494 lea eax, [esp+0x24]
        Push(c, c.eax);  // 00485498 push eax
        c.ecx = c.esp + 0x18u;  // 00485499 lea ecx, [esp+0x18]
        CallAt(c, 0x00119C90, 0x004854A2);  // 0048549D call 0x00119C90
        Push(c, 0x7FAB00u);  // 004854A2 push 0x7FAB00
        Push(c, c.eax);  // 004854A7 push eax
        W32(c.esp + 0xC8u, c.ebx);  // 004854A8 mov [esp+0xC8], ebx
        W32(c.esp + 0x20u, 0x3u);  // 004854AF mov dword ptr [esp+0x20], 0x03
        CallAt(c, 0x0011D7C0, 0x004854BC);  // 004854B7 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 004854BC add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x13u, uint8_t((c.ebx & 0xFF)));  // 004854C1 mov byte ptr [esp+0x13], bl
        if (ua != 0) goto loc_004854CC;  // 004854C5 jnz 0x004854CC
    }
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 004854C7 mov byte ptr [esp+0x13], 0x00
loc_004854CC:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 004854CC mov al, byte ptr [esp+0x18]
    c.ebx = 0x2u;  // 004854D0 mov ebx, 0x02
    ua = (c.ebx & 0xFF); ub = (c.eax & 0xFF);
    W32(c.esp + 0xC0u, c.esi);  // 004854D7 mov [esp+0xC0], esi
    if ((ua & ub) != 0) {  // 004854DE jz 0x004854F4
        c.eax = R32(c.esp + 0x18u);  // 004854E0 mov eax, [esp+0x18]
        c.eax = c.eax & 0xFFFFFFFDu;  // 004854E4 and eax, 0xFFFFFFFD
        c.ecx = c.esp + 0x24u;  // 004854E7 lea ecx, [esp+0x24]
        W32(c.esp + 0x18u, c.eax);  // 004854EB mov [esp+0x18], eax
        CallAt(c, 0x0011D640, 0x004854F4);  // 004854EF call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 004854F4 mov al, byte ptr [esp+0x18]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004854F8 or ebp, 0xFFFFFFFF
    ua = (c.eax & 0xFF); ub = 0x1u;
    W32(c.esp + 0xC0u, c.ebp);  // 004854FD mov [esp+0xC0], ebp
    if ((ua & ub) != 0) {  // 00485504 jz 0x0048551A
        c.eax = R32(c.esp + 0x18u);  // 00485506 mov eax, [esp+0x18]
        c.eax = c.eax & 0xFFFFFFFEu;  // 0048550A and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x34u;  // 0048550D lea ecx, [esp+0x34]
        W32(c.esp + 0x18u, c.eax);  // 00485511 mov [esp+0x18], eax
        CallAt(c, 0x0011D640, 0x0048551A);  // 00485515 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0048551A mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 00485520 jz 0x0048553C
        Push(c, c.ecx);  // 00485522 push ecx
        c.eax = c.esp;  // 00485523 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 00485525 mov [esp+0x20], esp
        Push(c, 0x481E70u);  // 00485529 push 0x481E70
        Push(c, c.esi);  // 0048552E push esi
        Push(c, c.esi);  // 0048552F push esi
        Push(c, c.esi);  // 00485530 push esi
        Push(c, c.esi);  // 00485531 push esi
        W32(c.eax, c.edi);  // 00485532 mov [eax], edi
        CallAt(c, 0x0011A910, 0x00485539);  // 00485534 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 00485539 add esp, 0x18
    }
    Push(c, 0x82DDA8u);  // 0048553C push 0x82DDA8
    c.ecx = c.esp + 0x2Cu;  // 00485541 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0048554A);  // 00485545 call 0x0011EB50
    c.ecx = c.esp + 0x24u;  // 0048554A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0048554E push ecx
    c.ecx = c.esp + 0x18u;  // 0048554F lea ecx, [esp+0x18]
    W32(c.esp + 0xC4u, c.ebx);  // 00485553 mov [esp+0xC4], ebx
    CallAt(c, 0x00119BE0, 0x0048555F);  // 0048555A call 0x00119BE0
    Push(c, 0x0u);  // 0048555F push 0x00
    Push(c, 0x0u);  // 00485561 push 0x00
    c.edx = c.esp + 0x30u;  // 00485563 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00485567 push edx
    Push(c, c.eax);  // 00485568 push eax
    W8(c.esp + 0xD0u, uint8_t(0x3u));  // 00485569 mov byte ptr [esp+0xD0], 0x03
    CallAt(c, R32(0x9221D0u), 0x00485577);  // 00485571 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00485577 add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 0048557A lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, c.eax);  // 0048557E mov [esp+0x14], eax
    W8(c.esp + 0xC0u, uint8_t((c.ebx & 0xFF)));  // 00485582 mov byte ptr [esp+0xC0], bl
    CallAt(c, 0x0011D640, 0x0048558E);  // 00485589 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 0048558E lea ecx, [esp+0x28]
    W32(c.esp + 0xC0u, c.ebp);  // 00485592 mov [esp+0xC0], ebp
    CallAt(c, 0x0011D640, 0x0048559E);  // 00485599 call 0x0011D640
    Push(c, c.ecx);  // 0048559E push ecx
    c.eax = c.esp;  // 0048559F mov eax, esp
    c.esi = c.esp + 0x17u;  // 004855A1 lea esi, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 004855A5 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 004855A9 mov [eax], edi
    CallAt(c, 0x00470140, 0x004855B0);  // 004855AB call 0x00470140
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004855B0 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004855B2 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 004855B7 jz 0x004855D2
        Push(c, c.ecx);  // 004855B9 push ecx
        c.eax = c.esp;  // 004855BA mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 004855BC mov [esp+0x20], esp
        W32(c.eax, c.edi);  // 004855C0 mov [eax], edi
        CallAt(c, 0x00470100, 0x004855C7);  // 004855C2 call 0x00470100
        c.eax = R32(c.eax);  // 004855C7 mov eax, [eax]
        c.esp = c.esp + 0x4u;  // 004855C9 add esp, 0x04
        W32(c.esp + 0x2Cu, c.eax);  // 004855CC mov [esp+0x2C], eax
        goto loc_004855DA;  // 004855D0 jmp 0x004855DA
    }
    W32(c.esp + 0x2Cu, 0x32u);  // 004855D2 mov dword ptr [esp+0x2C], 0x32
loc_004855DA:
    Push(c, c.ecx);  // 004855DA push ecx
    c.eax = c.esp;  // 004855DB mov eax, esp
    c.esi = c.esp + 0x17u;  // 004855DD lea esi, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 004855E1 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 004855E5 mov [eax], edi
    CallAt(c, 0x00470370, 0x004855EC);  // 004855E7 call 0x00470370
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004855EC mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004855EE add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 004855F3 jz 0x0048560E
        Push(c, c.ecx);  // 004855F5 push ecx
        c.eax = c.esp;  // 004855F6 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 004855F8 mov [esp+0x20], esp
        W32(c.eax, c.edi);  // 004855FC mov [eax], edi
        CallAt(c, 0x00470330, 0x00485603);  // 004855FE call 0x00470330
        c.ecx = R32(c.eax);  // 00485603 mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 00485605 add esp, 0x04
        W32(c.esp + 0x40u, c.ecx);  // 00485608 mov [esp+0x40], ecx
        goto loc_00485616;  // 0048560C jmp 0x00485616
    }
    W32(c.esp + 0x40u, 0x0u);  // 0048560E mov dword ptr [esp+0x40], 0x00
loc_00485616:
    Push(c, c.ecx);  // 00485616 push ecx
    c.eax = c.esp;  // 00485617 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00485619 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 0048561D mov [eax], edi
    CallAt(c, 0x00470290, 0x00485624);  // 0048561F call 0x00470290
    c.edx = c.esp + 0x20u;  // 00485624 lea edx, [esp+0x20]
    Push(c, 0x7F9A5Cu);  // 00485628 push 0x7F9A5C
    Push(c, c.edx);  // 0048562D push edx
    W8(c.eax, uint8_t(0x0u));  // 0048562E mov byte ptr [eax], 0x00
    CallAt(c, 0x0011D890, 0x00485636);  // 00485631 call 0x0011D890
    c.eax = R32(c.eax);  // 00485636 mov eax, [eax]
    Push(c, c.eax);  // 00485638 push eax
    Push(c, 0x6730AE8u);  // 00485639 push 0x6730AE8
    Push(c, c.edi);  // 0048563E push edi
    CallAt(c, R32(0x9221BCu), 0x00485645);  // 0048563F call [0x009221BC]
    c.esp = c.esp + 0x18u;  // 00485645 add esp, 0x18
    c.eax = c.esp + 0x28u;  // 00485648 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0048564C push eax
    c.ecx = c.esp + 0x18u;  // 0048564D lea ecx, [esp+0x18]
    CallAt(c, 0x00119BE0, 0x00485656);  // 00485651 call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x28u;  // 00485659 lea ecx, [esp+0x28]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0048565D setnz bl
    CallAt(c, 0x0011D640, 0x00485665);  // 00485660 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00485E1F;  // 00485667 jz 0x00485E1F
    c.ecx = c.ecx;  // 0048566D lea ecx, [ecx]
loc_00485670:
    c.ecx = c.esp + 0x14u;  // 00485670 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00485674 push ecx
    Push(c, c.edi);  // 00485675 push edi
    CallAt(c, R32(0x922888u), 0x0048567C);  // 00485676 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 0048567C add esp, 0x08
    c.eax = 0x1EAC1477u;  // 0048567F mov eax, 0x1EAC1477
    Push(c, c.eax);  // 00485684 push eax
    Push(c, c.ecx);  // 00485685 push ecx
    c.eax = c.esp;  // 00485686 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00485688 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 0048568C mov [eax], edi
    CallAt(c, 0x0011E570, 0x00485693);  // 0048568E call 0x0011E570
    c.edx = R32(c.esp + 0x1Cu);  // 00485693 mov edx, [esp+0x1C]
    Push(c, 0x80044F23u);  // 00485697 push 0x80044F23
    Push(c, c.edx);  // 0048569C push edx
    c.eax = c.esp + 0xA4u;  // 0048569D lea eax, [esp+0xA4]
    Push(c, c.eax);  // 004856A4 push eax
    CallAt(c, R32(0x922990u), 0x004856AB);  // 004856A5 call [0x00922990]
    Push(c, c.edi);  // 004856AB push edi
    CallAt(c, 0x0011DB20, 0x004856B1);  // 004856AC call 0x0011DB20
    c.esi = c.eax;  // 004856B1 mov esi, eax
    c.esp = c.esp + 0x18u;  // 004856B3 add esp, 0x18
    if (c.esi == 0) {  // 004856B8 jnz 0x004856BF
        c.esi = 0x922E94u;  // 004856BA mov esi, 0x922E94
    }
    Push(c, 0x44AF95A3u);  // 004856BF push 0x44AF95A3
    c.ecx = c.esi;  // 004856C4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004856CB);  // 004856C6 call 0x0011DB70
    if (c.eax == 0) {  // 004856CD jnz 0x004856EA
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004856CF mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x58u, uint8_t((c.ecx & 0xFF)));  // 004856D5 mov byte ptr [esp+0x58], cl
        c.edx = R32(c.esp + 0x58u);  // 004856D9 mov edx, [esp+0x58]
        Push(c, c.edx);  // 004856DD push edx
        Push(c, 0x44AF95A3u);  // 004856DE push 0x44AF95A3
        c.ecx = c.esi;  // 004856E3 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004856EA);  // 004856E5 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00485712;  // 004856ED jnz 0x00485712
    c.eax = c.esp + 0x5Cu;  // 004856EF lea eax, [esp+0x5C]
    Push(c, c.eax);  // 004856F3 push eax
    c.ecx = c.esp + 0x18u;  // 004856F4 lea ecx, [esp+0x18]
    CallAt(c, 0x00119C90, 0x004856FD);  // 004856F8 call 0x00119C90
    c.edx = R32(c.esp + 0x18u);  // 004856FD mov edx, [esp+0x18]
    c.ecx = R32(c.eax);  // 00485701 mov ecx, [eax]
    c.edx = c.edx | 0x4u;  // 00485703 or edx, 0x04
    ua = c.ecx;
    W32(c.esp + 0x18u, c.edx);  // 00485708 mov [esp+0x18], edx
    if (ua == 0) goto loc_00485712;  // 0048570C jz 0x00485712
    SetLow8(c.ebx, 0x1u);  // 0048570E mov bl, 0x01
    goto loc_00485714;  // 00485710 jmp 0x00485714
loc_00485712:
    SetLow8(c.ebx, 0u);  // 00485712 xor bl, bl
loc_00485714:
    if ((uint32_t(R8(c.esp + 0x18u)) & 0x4u) != 0) {  // 00485719 jz 0x0048572F
        c.eax = R32(c.esp + 0x18u);  // 0048571B mov eax, [esp+0x18]
        c.eax = c.eax & 0xFFFFFFFBu;  // 0048571F and eax, 0xFFFFFFFB
        c.ecx = c.esp + 0x5Cu;  // 00485722 lea ecx, [esp+0x5C]
        W32(c.esp + 0x18u, c.eax);  // 00485726 mov [esp+0x18], eax
        CallAt(c, 0x0011D640, 0x0048572F);  // 0048572A call 0x0011D640
    }
    Push(c, c.edi);  // 0048572F push edi
    CallAt(c, 0x0011DB20, 0x00485735);  // 00485730 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00485735 add esp, 0x04
    ua = (c.ebx & 0xFF);
    c.esi = c.eax;  // 0048573A mov esi, eax
    if (ua == 0) goto loc_00485CEA;  // 0048573C jz 0x00485CEA
    if (c.esi == 0) {  // 00485744 jnz 0x0048574B
        c.esi = 0x922E94u;  // 00485746 mov esi, 0x922E94
    }
    Push(c, 0x16257847u);  // 0048574B push 0x16257847
    c.ecx = c.esi;  // 00485750 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00485757);  // 00485752 call 0x0011DB70
    if (c.eax == 0) {  // 00485759 jnz 0x00485776
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0048575B mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x64u, uint8_t((c.ecx & 0xFF)));  // 00485761 mov byte ptr [esp+0x64], cl
        c.edx = R32(c.esp + 0x64u);  // 00485765 mov edx, [esp+0x64]
        Push(c, c.edx);  // 00485769 push edx
        Push(c, 0x16257847u);  // 0048576A push 0x16257847
        c.ecx = c.esi;  // 0048576F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00485776);  // 00485771 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_004857B8;  // 00485779 jz 0x004857B8
    c.eax = c.esp + 0x80u;  // 0048577B lea eax, [esp+0x80]
    Push(c, c.eax);  // 00485782 push eax
    c.ecx = c.esp + 0x18u;  // 00485783 lea ecx, [esp+0x18]
    CallAt(c, 0x00119C90, 0x0048578C);  // 00485787 call 0x00119C90
    c.ecx = R32(c.esp + 0x18u);  // 0048578C mov ecx, [esp+0x18]
    c.ecx = c.ecx | 0x8u;  // 00485790 or ecx, 0x08
    Push(c, 0x7FAB00u);  // 00485793 push 0x7FAB00
    Push(c, c.eax);  // 00485798 push eax
    W32(c.esp + 0xC8u, 0x4u);  // 00485799 mov dword ptr [esp+0xC8], 0x04
    W32(c.esp + 0x20u, c.ecx);  // 004857A4 mov [esp+0x20], ecx
    CallAt(c, 0x0011D7C0, 0x004857AD);  // 004857A8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004857AD add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004857B8;  // 004857B2 jz 0x004857B8
    SetLow8(c.ebx, 0x1u);  // 004857B4 mov bl, 0x01
    goto loc_004857BA;  // 004857B6 jmp 0x004857BA
loc_004857B8:
    SetLow8(c.ebx, 0u);  // 004857B8 xor bl, bl
loc_004857BA:
    ua = uint32_t(R8(c.esp + 0x18u)); ub = 0x8u;
    W32(c.esp + 0xC0u, c.ebp);  // 004857BF mov [esp+0xC0], ebp
    if ((ua & ub) != 0) {  // 004857C6 jz 0x004857DF
        c.eax = R32(c.esp + 0x18u);  // 004857C8 mov eax, [esp+0x18]
        c.eax = c.eax & 0xFFFFFFF7u;  // 004857CC and eax, 0xFFFFFFF7
        c.ecx = c.esp + 0x80u;  // 004857CF lea ecx, [esp+0x80]
        W32(c.esp + 0x18u, c.eax);  // 004857D6 mov [esp+0x18], eax
        CallAt(c, 0x0011D640, 0x004857DF);  // 004857DA call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_0048581E;  // 004857E1 jz 0x0048581E
    Push(c, 0xCu);  // 004857E3 push 0x0C
    CallAt(c, R32(0x922928u), 0x004857EB);  // 004857E5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004857EB add esp, 0x04
    if (c.eax != 0) {  // 004857F0 jz 0x00485804
        W32(c.eax, 0x7F5BA0u);  // 004857F2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x481E70u);  // 004857F8 mov dword ptr [eax+0x04], 0x481E70
        W32(c.eax + 0x8u, c.edi);  // 004857FF mov [eax+0x08], edi
        goto loc_00485806;  // 00485802 jmp 0x00485806
    }
    c.eax = 0u;  // 00485804 xor eax, eax
loc_00485806:
    Push(c, 0x0u);  // 00485806 push 0x00
    Push(c, c.eax);  // 00485808 push eax
    Push(c, c.edi);  // 00485809 push edi
    Push(c, 0x0u);  // 0048580A push 0x00
    Push(c, 0x0u);  // 0048580C push 0x00
    Push(c, 0x0u);  // 0048580E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00485816);  // 00485810 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00485816 add esp, 0x18
    goto loc_00485C8A;  // 00485819 jmp 0x00485C8A
loc_0048581E:
    c.ecx = c.esp + 0x50u;  // 0048581E lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00485822 push ecx
    c.ecx = c.esp + 0x18u;  // 00485823 lea ecx, [esp+0x18]
    CallAt(c, 0x00119C90, 0x0048582C);  // 00485827 call 0x00119C90
    Push(c, 0x7FAAF0u);  // 0048582C push 0x7FAAF0
    Push(c, c.eax);  // 00485831 push eax
    W32(c.esp + 0xC8u, 0x5u);  // 00485832 mov dword ptr [esp+0xC8], 0x05
    CallAt(c, 0x0011D7C0, 0x00485842);  // 0048583D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00485842 add esp, 0x08
    c.ecx = c.esp + 0x50u;  // 00485845 lea ecx, [esp+0x50]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00485849 mov bl, al
    W32(c.esp + 0xC0u, c.ebp);  // 0048584B mov [esp+0xC0], ebp
    CallAt(c, 0x0011D640, 0x00485857);  // 00485852 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00485859 jz 0x0048586F
        Push(c, 0xB8155170u);  // 0048585B push 0xB8155170
        Push(c, c.edi);  // 00485860 push edi
        CallAt(c, R32(0x9221A4u), 0x00485867);  // 00485861 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 00485867 add esp, 0x08
        goto loc_00485C8A;  // 0048586A jmp 0x00485C8A
    }
    c.edx = c.esp + 0x7Cu;  // 0048586F lea edx, [esp+0x7C]
    Push(c, c.edx);  // 00485873 push edx
    c.ecx = c.esp + 0x18u;  // 00485874 lea ecx, [esp+0x18]
    CallAt(c, 0x00119C90, 0x0048587D);  // 00485878 call 0x00119C90
    Push(c, 0x7FAAD8u);  // 0048587D push 0x7FAAD8
    Push(c, c.eax);  // 00485882 push eax
    W32(c.esp + 0xC8u, 0x6u);  // 00485883 mov dword ptr [esp+0xC8], 0x06
    CallAt(c, 0x0011D7C0, 0x00485893);  // 0048588E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00485893 add esp, 0x08
    c.ecx = c.esp + 0x7Cu;  // 00485896 lea ecx, [esp+0x7C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0048589A mov bl, al
    W32(c.esp + 0xC0u, c.ebp);  // 0048589C mov [esp+0xC0], ebp
    CallAt(c, 0x0011D640, 0x004858A8);  // 004858A3 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004858AA jz 0x004858C0
        Push(c, 0xE63828Eu);  // 004858AC push 0xE63828E
        Push(c, c.edi);  // 004858B1 push edi
        CallAt(c, R32(0x9221A4u), 0x004858B8);  // 004858B2 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004858B8 add esp, 0x08
        goto loc_00485C8A;  // 004858BB jmp 0x00485C8A
    }
    c.eax = c.esp + 0x48u;  // 004858C0 lea eax, [esp+0x48]
    Push(c, c.eax);  // 004858C4 push eax
    c.ecx = c.esp + 0x18u;  // 004858C5 lea ecx, [esp+0x18]
    CallAt(c, 0x00119C90, 0x004858CE);  // 004858C9 call 0x00119C90
    Push(c, 0x7FAACCu);  // 004858CE push 0x7FAACC
    Push(c, c.eax);  // 004858D3 push eax
    W32(c.esp + 0xC8u, 0x7u);  // 004858D4 mov dword ptr [esp+0xC8], 0x07
    CallAt(c, 0x0011D7C0, 0x004858E4);  // 004858DF call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004858E4 add esp, 0x08
    c.ecx = c.esp + 0x48u;  // 004858E7 lea ecx, [esp+0x48]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004858EB mov bl, al
    W32(c.esp + 0xC0u, c.ebp);  // 004858ED mov [esp+0xC0], ebp
    CallAt(c, 0x0011D640, 0x004858F9);  // 004858F4 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004858FB jz 0x00485957
        c.ecx = R32(c.esp + 0x40u);  // 004858FD mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x2Cu);  // 00485901 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 00485905 push ecx
        Push(c, c.edx);  // 00485906 push edx
        Push(c, c.ecx);  // 00485907 push ecx
        c.eax = c.esp;  // 00485908 mov eax, esp
        W32(c.eax, 0x100u);  // 0048590A mov dword ptr [eax], 0x100
        LoadSS(c, 0, R32(0x922EACu));  // 00485910 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x2Cu, c.esp);  // 00485918 mov [esp+0x2C], esp
        W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0048591C movss [esp+0x78], xmm0
        c.eax = R32(c.esp + 0x78u);  // 00485922 mov eax, [esp+0x78]
        LoadSS(c, 0, R32(0x83EC24u));  // 00485926 movss xmm0, dword ptr [0x0083EC24]
        Push(c, c.eax);  // 0048592E push eax
        Push(c, c.ecx);  // 0048592F push ecx
        c.eax = c.esp;  // 00485930 mov eax, esp
        W32(c.eax, c.xmm[0].u[0]);  // 00485932 movss [eax], xmm0
        c.ecx = R32(0x922EC0u);  // 00485936 mov ecx, [0x00922EC0]
        W32(c.esp + 0x34u, c.esp);  // 0048593C mov [esp+0x34], esp
        Push(c, c.ecx);  // 00485940 push ecx
        Push(c, c.ecx);  // 00485941 push ecx
        c.eax = c.esp;  // 00485942 mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 00485944 mov [esp+0x3C], esp
        W32(c.eax, c.edi);  // 00485948 mov [eax], edi
        CallAt(c, 0x00171920, 0x0048594F);  // 0048594A call 0x00171920
        c.esp = c.esp + 0x1Cu;  // 0048594F add esp, 0x1C
        goto loc_00485C8A;  // 00485952 jmp 0x00485C8A
    }
    c.edx = c.esp + 0x60u;  // 00485957 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0048595B push edx
    c.ecx = c.esp + 0x18u;  // 0048595C lea ecx, [esp+0x18]
    CallAt(c, 0x00119C90, 0x00485965);  // 00485960 call 0x00119C90
    Push(c, 0x7FAAC4u);  // 00485965 push 0x7FAAC4
    Push(c, c.eax);  // 0048596A push eax
    W32(c.esp + 0xC8u, 0x8u);  // 0048596B mov dword ptr [esp+0xC8], 0x08
    CallAt(c, 0x0011D7C0, 0x0048597B);  // 00485976 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0048597B add esp, 0x08
    c.ecx = c.esp + 0x60u;  // 0048597E lea ecx, [esp+0x60]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00485982 mov bl, al
    W32(c.esp + 0xC0u, c.ebp);  // 00485984 mov [esp+0xC0], ebp
    CallAt(c, 0x0011D640, 0x00485990);  // 0048598B call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004859C6;  // 00485992 jz 0x004859C6
    c.eax = c.esp + 0xA0u;  // 00485994 lea eax, [esp+0xA0]
    Push(c, c.eax);  // 0048599B push eax
loc_0048599C:
    c.ecx = c.esp + 0xCCu;  // 0048599C lea ecx, [esp+0xCC]
    CallAt(c, 0x00119DA0, 0x004859A8);  // 004859A3 call 0x00119DA0
    Push(c, 0x455AC000u);  // 004859A8 push 0x455AC000
    Push(c, c.eax);  // 004859AD push eax
    Push(c, 0x40400000u);  // 004859AE push 0x40400000
    Push(c, 0x3E4CCCCDu);  // 004859B3 push 0x3E4CCCCD
    CallAt(c, R32(0x922444u), 0x004859BE);  // 004859B8 call [0x00922444]
    c.esp = c.esp + 0x10u;  // 004859BE add esp, 0x10
    goto loc_00485C8A;  // 004859C1 jmp 0x00485C8A
loc_004859C6:
    c.ecx = c.esp + 0x70u;  // 004859C6 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 004859CA push ecx
    c.ecx = c.esp + 0x18u;  // 004859CB lea ecx, [esp+0x18]
    CallAt(c, 0x00119C90, 0x004859D4);  // 004859CF call 0x00119C90
    Push(c, 0x7FAABCu);  // 004859D4 push 0x7FAABC
    Push(c, c.eax);  // 004859D9 push eax
    W32(c.esp + 0xC8u, 0x9u);  // 004859DA mov dword ptr [esp+0xC8], 0x09
    CallAt(c, 0x0011D7C0, 0x004859EA);  // 004859E5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004859EA add esp, 0x08
    c.ecx = c.esp + 0x70u;  // 004859ED lea ecx, [esp+0x70]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004859F1 mov bl, al
    W32(c.esp + 0xC0u, c.ebp);  // 004859F3 mov [esp+0xC0], ebp
    CallAt(c, 0x0011D640, 0x004859FF);  // 004859FA call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00485A01 jz 0x00485A37
        Push(c, 0x7FAAB0u);  // 00485A03 push 0x7FAAB0
        c.ecx = c.esp + 0x48u;  // 00485A08 lea ecx, [esp+0x48]
        CallAt(c, 0x0011EB50, 0x00485A11);  // 00485A0C call 0x0011EB50
        c.edx = c.esp + 0x44u;  // 00485A11 lea edx, [esp+0x44]
        Push(c, c.edx);  // 00485A15 push edx
        c.eax = c.esp + 0xCCu;  // 00485A16 lea eax, [esp+0xCC]
        Push(c, c.eax);  // 00485A1D push eax
        W32(c.esp + 0xC8u, 0xAu);  // 00485A1E mov dword ptr [esp+0xC8], 0x0A
        CallAt(c, 0x0011A3C0, 0x00485A2E);  // 00485A29 call 0x0011A3C0
        c.ecx = c.esp + 0x4Cu;  // 00485A2E lea ecx, [esp+0x4C]
        goto loc_00485C7B;  // 00485A32 jmp 0x00485C7B
    }
    Push(c, c.ecx);  // 00485A37 push ecx
    c.eax = c.esp;  // 00485A38 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00485A3A mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 00485A3E mov [eax], edi
    CallAt(c, 0x00470610, 0x00485A45);  // 00485A40 call 0x00470610
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00485A45 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00485A47 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 00485A4C jz 0x00485A8B
        c.ecx = c.esp + 0x68u;  // 00485A4E lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 00485A52 push ecx
        c.ecx = c.esp + 0x18u;  // 00485A53 lea ecx, [esp+0x18]
        CallAt(c, 0x00119C90, 0x00485A5C);  // 00485A57 call 0x00119C90
        c.ebx = R32(c.esp + 0x18u);  // 00485A5C mov ebx, [esp+0x18]
        Push(c, 0x836254u);  // 00485A60 push 0x836254
        c.ebx = c.ebx | 0x10u;  // 00485A65 or ebx, 0x10
        Push(c, c.eax);  // 00485A68 push eax
        W32(c.esp + 0xC8u, 0xBu);  // 00485A69 mov dword ptr [esp+0xC8], 0x0B
        W32(c.esp + 0x20u, c.ebx);  // 00485A74 mov [esp+0x20], ebx
        CallAt(c, 0x0011D7C0, 0x00485A7D);  // 00485A78 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00485A7D add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_00485A8F;  // 00485A82 jz 0x00485A8F
        W8(c.esp + 0x13u, uint8_t(0x1u));  // 00485A84 mov byte ptr [esp+0x13], 0x01
        goto loc_00485A94;  // 00485A89 jmp 0x00485A94
    }
    c.ebx = R32(c.esp + 0x18u);  // 00485A8B mov ebx, [esp+0x18]
loc_00485A8F:
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 00485A8F mov byte ptr [esp+0x13], 0x00
loc_00485A94:
    ua = (c.ebx & 0xFF); ub = 0x10u;
    W32(c.esp + 0xC0u, c.ebp);  // 00485A97 mov [esp+0xC0], ebp
    if ((ua & ub) != 0) {  // 00485A9E jz 0x00485AB0
        c.ebx = c.ebx & 0xFFFFFFEFu;  // 00485AA0 and ebx, 0xFFFFFFEF
        c.ecx = c.esp + 0x68u;  // 00485AA3 lea ecx, [esp+0x68]
        W32(c.esp + 0x18u, c.ebx);  // 00485AA7 mov [esp+0x18], ebx
        CallAt(c, 0x0011D640, 0x00485AB0);  // 00485AAB call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00485AB0 mov al, byte ptr [esp+0x13]
    Push(c, c.ecx);  // 00485AB4 push ecx
    ua = (c.eax & 0xFF);
    c.eax = c.esp;  // 00485AB7 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00485AB9 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 00485ABD mov [eax], edi
    if (ua != 0) {  // 00485ABF jz 0x00485B23
        c.esi = c.esp + 0x3Fu;  // 00485AC1 lea esi, [esp+0x3F]
        CallAt(c, 0x00470060, 0x00485ACA);  // 00485AC5 call 0x00470060
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00485ACA mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 00485ACC add esp, 0x04
        if ((c.ecx & 0xFF) == 0) goto loc_00485C8A;  // 00485AD1 jz 0x00485C8A
        c.xmm[0] = X86Xmm{};  // 00485AD7 xorps xmm0, xmm0
        Push(c, c.ecx);  // 00485ADA push ecx
        c.eax = c.esp;  // 00485ADB mov eax, esp
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 00485ADD movss [esp+0x8C], xmm0
        W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 00485AE6 movss [esp+0x90], xmm0
        W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 00485AEF movss [esp+0x94], xmm0
        W32(c.esp + 0x24u, c.esp);  // 00485AF8 mov [esp+0x24], esp
        W32(c.eax, c.edi);  // 00485AFC mov [eax], edi
        CallAt(c, 0x00470010, 0x00485B03);  // 00485AFE call 0x00470010
        c.ecx = R32(0x8C6298u);  // 00485B03 mov ecx, [0x008C6298]
        c.eax = R32(c.eax);  // 00485B09 mov eax, [eax]
        c.edx = c.esp + 0x8Cu;  // 00485B0B lea edx, [esp+0x8C]
        Push(c, c.edx);  // 00485B12 push edx
        Push(c, c.ecx);  // 00485B13 push ecx
        Push(c, c.eax);  // 00485B14 push eax
        CallAt(c, R32(0x922558u), 0x00485B1B);  // 00485B15 call [0x00922558]
        c.esp = c.esp + 0x10u;  // 00485B1B add esp, 0x10
        goto loc_00485C8A;  // 00485B1E jmp 0x00485C8A
    }
    CallAt(c, 0x00470420, 0x00485B28);  // 00485B23 call 0x00470420
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00485B28 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00485B2A add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 00485B2F jz 0x00485B68
        c.edx = c.esp + 0x78u;  // 00485B31 lea edx, [esp+0x78]
        Push(c, c.edx);  // 00485B35 push edx
        c.ecx = c.esp + 0x18u;  // 00485B36 lea ecx, [esp+0x18]
        CallAt(c, 0x00119C90, 0x00485B3F);  // 00485B3A call 0x00119C90
        Push(c, 0x7FAAA0u);  // 00485B3F push 0x7FAAA0
        c.ebx = c.ebx | 0x20u;  // 00485B44 or ebx, 0x20
        Push(c, c.eax);  // 00485B47 push eax
        W32(c.esp + 0xC8u, 0xCu);  // 00485B48 mov dword ptr [esp+0xC8], 0x0C
        W32(c.esp + 0x20u, c.ebx);  // 00485B53 mov [esp+0x20], ebx
        CallAt(c, 0x0011D7C0, 0x00485B5C);  // 00485B57 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00485B5C add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x13u, uint8_t(0x1u));  // 00485B61 mov byte ptr [esp+0x13], 0x01
        if (ua != 0) goto loc_00485B6D;  // 00485B66 jnz 0x00485B6D
    }
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 00485B68 mov byte ptr [esp+0x13], 0x00
loc_00485B6D:
    ua = (c.ebx & 0xFF); ub = 0x20u;
    W32(c.esp + 0xC0u, c.ebp);  // 00485B70 mov [esp+0xC0], ebp
    if ((ua & ub) != 0) {  // 00485B77 jz 0x00485B89
        c.ebx = c.ebx & 0xFFFFFFDFu;  // 00485B79 and ebx, 0xFFFFFFDF
        c.ecx = c.esp + 0x78u;  // 00485B7C lea ecx, [esp+0x78]
        W32(c.esp + 0x18u, c.ebx);  // 00485B80 mov [esp+0x18], ebx
        CallAt(c, 0x0011D640, 0x00485B89);  // 00485B84 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00485B89 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_00485BCF;  // 00485B8F jz 0x00485BCF
    c.ecx = R32(0x921D04u);  // 00485B91 mov ecx, [0x00921D04]
    if (c.ecx != 0) {  // 00485B99 jz 0x00485BA0
        c.ecx = c.ecx + 0x4u;  // 00485B9B add ecx, 0x04
        goto loc_00485BA2;  // 00485B9E jmp 0x00485BA2
    }
    c.ecx = 0u;  // 00485BA0 xor ecx, ecx
loc_00485BA2:
    Push(c, c.ecx);  // 00485BA2 push ecx
    c.ecx = R32(c.ecx);  // 00485BA3 mov ecx, [ecx]
    c.eax = c.esp;  // 00485BA5 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00485BA7 mov [esp+0x24], esp
    Push(c, 0x4674D0u);  // 00485BAB push 0x4674D0
    Push(c, 0x0u);  // 00485BB0 push 0x00
    Push(c, 0x0u);  // 00485BB2 push 0x00
    Push(c, 0x0u);  // 00485BB4 push 0x00
    Push(c, 0x0u);  // 00485BB6 push 0x00
    W32(c.eax, c.ecx);  // 00485BB8 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00485BBF);  // 00485BBA call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00485BBF add esp, 0x18
    c.edx = c.esp + 0xACu;  // 00485BC2 lea edx, [esp+0xAC]
    Push(c, c.edx);  // 00485BC9 push edx
    goto loc_0048599C;  // 00485BCA jmp 0x0048599C
loc_00485BCF:
    Push(c, c.ecx);  // 00485BCF push ecx
    c.eax = c.esp;  // 00485BD0 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00485BD2 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 00485BD6 mov [eax], edi
    CallAt(c, 0x00470660, 0x00485BDD);  // 00485BD8 call 0x00470660
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00485BDD mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00485BDF add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 00485BE4 jz 0x00485C20
        c.eax = c.esp + 0x84u;  // 00485BE6 lea eax, [esp+0x84]
        Push(c, c.eax);  // 00485BED push eax
        c.ecx = c.esp + 0x18u;  // 00485BEE lea ecx, [esp+0x18]
        CallAt(c, 0x00119C90, 0x00485BF7);  // 00485BF2 call 0x00119C90
        Push(c, 0x7FAA90u);  // 00485BF7 push 0x7FAA90
        c.ebx = c.ebx | 0x40u;  // 00485BFC or ebx, 0x40
        Push(c, c.eax);  // 00485BFF push eax
        W32(c.esp + 0xC8u, 0xDu);  // 00485C00 mov dword ptr [esp+0xC8], 0x0D
        W32(c.esp + 0x20u, c.ebx);  // 00485C0B mov [esp+0x20], ebx
        CallAt(c, 0x0011D7C0, 0x00485C14);  // 00485C0F call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00485C14 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x13u, uint8_t(0x1u));  // 00485C19 mov byte ptr [esp+0x13], 0x01
        if (ua != 0) goto loc_00485C25;  // 00485C1E jnz 0x00485C25
    }
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 00485C20 mov byte ptr [esp+0x13], 0x00
loc_00485C25:
    ua = (c.ebx & 0xFF); ub = 0x40u;
    W32(c.esp + 0xC0u, c.ebp);  // 00485C28 mov [esp+0xC0], ebp
    if ((ua & ub) != 0) {  // 00485C2F jz 0x00485C44
        c.ebx = c.ebx & 0xFFFFFFBFu;  // 00485C31 and ebx, 0xFFFFFFBF
        c.ecx = c.esp + 0x84u;  // 00485C34 lea ecx, [esp+0x84]
        W32(c.esp + 0x18u, c.ebx);  // 00485C3B mov [esp+0x18], ebx
        CallAt(c, 0x0011D640, 0x00485C44);  // 00485C3F call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00485C44 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_00485C8A;  // 00485C4A jz 0x00485C8A
    Push(c, 0x7F9784u);  // 00485C4C push 0x7F9784
    c.ecx = c.esp + 0x40u;  // 00485C51 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x00485C5A);  // 00485C55 call 0x0011EB50
    c.ecx = c.esp + 0x3Cu;  // 00485C5A lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00485C5E push ecx
    c.edx = c.esp + 0xCCu;  // 00485C5F lea edx, [esp+0xCC]
    Push(c, c.edx);  // 00485C66 push edx
    W32(c.esp + 0xC8u, 0xEu);  // 00485C67 mov dword ptr [esp+0xC8], 0x0E
    CallAt(c, 0x0011A3C0, 0x00485C77);  // 00485C72 call 0x0011A3C0
    c.ecx = c.esp + 0x44u;  // 00485C77 lea ecx, [esp+0x44]
loc_00485C7B:
    c.esp = c.esp + 0x8u;  // 00485C7B add esp, 0x08
    W32(c.esp + 0xC0u, c.ebp);  // 00485C7E mov [esp+0xC0], ebp
    CallAt(c, 0x0011D640, 0x00485C8A);  // 00485C85 call 0x0011D640
loc_00485C8A:
    Push(c, 0x82DDA8u);  // 00485C8A push 0x82DDA8
    c.ecx = c.esp + 0x38u;  // 00485C8F lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x00485C98);  // 00485C93 call 0x0011EB50
    c.eax = c.esp + 0x74u;  // 00485C98 lea eax, [esp+0x74]
    Push(c, c.eax);  // 00485C9C push eax
    c.ecx = c.esp + 0x18u;  // 00485C9D lea ecx, [esp+0x18]
    W32(c.esp + 0xC4u, 0xFu);  // 00485CA1 mov dword ptr [esp+0xC4], 0x0F
    CallAt(c, 0x00119BE0, 0x00485CB1);  // 00485CAC call 0x00119BE0
    Push(c, 0x0u);  // 00485CB1 push 0x00
    Push(c, 0x0u);  // 00485CB3 push 0x00
    c.ecx = c.esp + 0x3Cu;  // 00485CB5 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00485CB9 push ecx
    Push(c, c.eax);  // 00485CBA push eax
    W8(c.esp + 0xD0u, uint8_t(0x10u));  // 00485CBB mov byte ptr [esp+0xD0], 0x10
    CallAt(c, R32(0x9221D0u), 0x00485CC9);  // 00485CC3 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00485CC9 add esp, 0x10
    c.ecx = c.esp + 0x74u;  // 00485CCC lea ecx, [esp+0x74]
    W32(c.esp + 0x14u, c.eax);  // 00485CD0 mov [esp+0x14], eax
    W8(c.esp + 0xC0u, uint8_t(0xFu));  // 00485CD4 mov byte ptr [esp+0xC0], 0x0F
    CallAt(c, 0x0011D640, 0x00485CE1);  // 00485CDC call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 00485CE1 lea ecx, [esp+0x34]
    goto loc_00485DEE;  // 00485CE5 jmp 0x00485DEE
loc_00485CEA:
    if (c.esi == 0) {  // 00485CEC jnz 0x00485CF3
        c.esi = 0x922E94u;  // 00485CEE mov esi, 0x922E94
    }
    Push(c, 0x44AF95A3u);  // 00485CF3 push 0x44AF95A3
    c.ecx = c.esi;  // 00485CF8 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00485CFF);  // 00485CFA call 0x0011DB70
    if (c.eax == 0) {  // 00485D01 jnz 0x00485D1E
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00485D03 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4Cu, uint8_t((c.edx & 0xFF)));  // 00485D09 mov byte ptr [esp+0x4C], dl
        c.eax = R32(c.esp + 0x4Cu);  // 00485D0D mov eax, [esp+0x4C]
        Push(c, c.eax);  // 00485D11 push eax
        Push(c, 0x44AF95A3u);  // 00485D12 push 0x44AF95A3
        c.ecx = c.esi;  // 00485D17 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00485D1E);  // 00485D19 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00485D93;  // 00485D21 jz 0x00485D93
    c.ecx = R32(c.esp + 0x14u);  // 00485D23 mov ecx, [esp+0x14]
    Push(c, 0x80044F23u);  // 00485D27 push 0x80044F23
    Push(c, c.ecx);  // 00485D2C push ecx
    c.edx = c.esp + 0xA4u;  // 00485D2D lea edx, [esp+0xA4]
    Push(c, c.edx);  // 00485D34 push edx
    CallAt(c, R32(0x922990u), 0x00485D3B);  // 00485D35 call [0x00922990]
    c.ecx = R32(c.eax);  // 00485D3B mov ecx, [eax]
    c.esp = c.esp + 0xCu;  // 00485D3D add esp, 0x0C
    if (c.ecx == c.ebp) goto loc_00485D93;  // 00485D42 jz 0x00485D93
    c.eax = R32(c.esp + 0x14u);  // 00485D44 mov eax, [esp+0x14]
    Push(c, 0x80044F23u);  // 00485D48 push 0x80044F23
    Push(c, c.eax);  // 00485D4D push eax
    c.ecx = c.esp + 0xA0u;  // 00485D4E lea ecx, [esp+0xA0]
    Push(c, c.ecx);  // 00485D55 push ecx
    CallAt(c, R32(0x922990u), 0x00485D5C);  // 00485D56 call [0x00922990]
    c.edx = R32(c.eax);  // 00485D5C mov edx, [eax]
    c.eax = c.esp + 0x60u;  // 00485D5E lea eax, [esp+0x60]
    Push(c, c.eax);  // 00485D62 push eax
    c.ecx = c.esp + 0x24u;  // 00485D63 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00485D67 push ecx
    Push(c, c.edi);  // 00485D68 push edi
    W32(c.esp + 0x6Cu, c.edx);  // 00485D69 mov [esp+0x6C], edx
    CallAt(c, R32(0x922884u), 0x00485D73);  // 00485D6D call [0x00922884]
    c.edx = R32(c.esp + 0x2Cu);  // 00485D73 mov edx, [esp+0x2C]
    Push(c, 0x80044F23u);  // 00485D77 push 0x80044F23
    Push(c, c.edx);  // 00485D7C push edx
    c.eax = c.esp + 0x50u;  // 00485D7D lea eax, [esp+0x50]
    Push(c, c.eax);  // 00485D81 push eax
    CallAt(c, R32(0x922990u), 0x00485D88);  // 00485D82 call [0x00922990]
    c.ecx = R32(c.eax);  // 00485D88 mov ecx, [eax]
    c.esp = c.esp + 0x24u;  // 00485D8A add esp, 0x24
    W32(c.esp + 0x14u, c.ecx);  // 00485D8D mov [esp+0x14], ecx
    goto loc_00485DFA;  // 00485D91 jmp 0x00485DFA
loc_00485D93:
    Push(c, 0x82DDA8u);  // 00485D93 push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 00485D98 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00485DA1);  // 00485D9C call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 00485DA1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00485DA5 push edx
    c.ecx = c.esp + 0x18u;  // 00485DA6 lea ecx, [esp+0x18]
    W32(c.esp + 0xC4u, 0x11u);  // 00485DAA mov dword ptr [esp+0xC4], 0x11
    CallAt(c, 0x00119BE0, 0x00485DBA);  // 00485DB5 call 0x00119BE0
    Push(c, 0x0u);  // 00485DBA push 0x00
    Push(c, 0x0u);  // 00485DBC push 0x00
    c.ecx = c.esp + 0x2Cu;  // 00485DBE lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00485DC2 push ecx
    Push(c, c.eax);  // 00485DC3 push eax
    W8(c.esp + 0xD0u, uint8_t(0x12u));  // 00485DC4 mov byte ptr [esp+0xD0], 0x12
    CallAt(c, R32(0x9221D0u), 0x00485DD2);  // 00485DCC call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00485DD2 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 00485DD5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 00485DD9 mov [esp+0x14], eax
    W8(c.esp + 0xC0u, uint8_t(0x11u));  // 00485DDD mov byte ptr [esp+0xC0], 0x11
    CallAt(c, 0x0011D640, 0x00485DEA);  // 00485DE5 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00485DEA lea ecx, [esp+0x24]
loc_00485DEE:
    W32(c.esp + 0xC0u, c.ebp);  // 00485DEE mov [esp+0xC0], ebp
    CallAt(c, 0x0011D640, 0x00485DFA);  // 00485DF5 call 0x0011D640
loc_00485DFA:
    c.edx = c.esp + 0x28u;  // 00485DFA lea edx, [esp+0x28]
    Push(c, c.edx);  // 00485DFE push edx
    c.ecx = c.esp + 0x18u;  // 00485DFF lea ecx, [esp+0x18]
    CallAt(c, 0x00119BE0, 0x00485E08);  // 00485E03 call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x28u;  // 00485E0B lea ecx, [esp+0x28]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00485E0F setnz bl
    CallAt(c, 0x0011D640, 0x00485E17);  // 00485E12 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_00485670;  // 00485E19 jnz 0x00485670
loc_00485E1F:
    c.eax = c.esp + 0x1Cu;  // 00485E1F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00485E23 push eax
    c.ecx = c.esp + 0x18u;  // 00485E24 lea ecx, [esp+0x18]
    CallAt(c, 0x00119C90, 0x00485E2D);  // 00485E28 call 0x00119C90
    Push(c, 0x7F9A4Cu);  // 00485E2D push 0x7F9A4C
    Push(c, c.eax);  // 00485E32 push eax
    W32(c.esp + 0xC8u, 0x13u);  // 00485E33 mov dword ptr [esp+0xC8], 0x13
    CallAt(c, 0x0011D7C0, 0x00485E43);  // 00485E3E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00485E43 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00485E46 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00485E4A mov bl, al
    W32(c.esp + 0xC0u, c.ebp);  // 00485E4C mov [esp+0xC0], ebp
    CallAt(c, 0x0011D640, 0x00485E58);  // 00485E53 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00485E5A jz 0x00485E92
        c.ecx = c.esp + 0x1Cu;  // 00485E5C lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00485E60 push ecx
        c.ecx = c.esp + 0x18u;  // 00485E61 lea ecx, [esp+0x18]
        CallAt(c, 0x00119C90, 0x00485E6A);  // 00485E65 call 0x00119C90
        Push(c, c.ecx);  // 00485E6A push ecx
        c.ecx = c.esp;  // 00485E6B mov ecx, esp
        W32(c.esp + 0x34u, c.esp);  // 00485E6D mov [esp+0x34], esp
        Push(c, c.eax);  // 00485E71 push eax
        W32(c.esp + 0xC8u, 0x14u);  // 00485E72 mov dword ptr [esp+0xC8], 0x14
        CallAt(c, 0x0011D5E0, 0x00485E82);  // 00485E7D call 0x0011D5E0
        Push(c, c.edi);  // 00485E82 push edi
        CallAt(c, R32(0x922C2Cu), 0x00485E89);  // 00485E83 call [0x00922C2C]
        c.esp = c.esp + 0x8u;  // 00485E89 add esp, 0x08
        c.ecx = c.esp + 0x1Cu;  // 00485E8C lea ecx, [esp+0x1C]
        goto loc_00485EF9;  // 00485E90 jmp 0x00485EF9
    }
    c.edx = c.esp + 0x1Cu;  // 00485E92 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00485E96 push edx
    c.ecx = c.esp + 0x18u;  // 00485E97 lea ecx, [esp+0x18]
    CallAt(c, 0x00119C90, 0x00485EA0);  // 00485E9B call 0x00119C90
    Push(c, 0x7F9A3Cu);  // 00485EA0 push 0x7F9A3C
    Push(c, c.eax);  // 00485EA5 push eax
    W32(c.esp + 0xC8u, 0x15u);  // 00485EA6 mov dword ptr [esp+0xC8], 0x15
    CallAt(c, 0x0011D7C0, 0x00485EB6);  // 00485EB1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00485EB6 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00485EB9 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00485EBD mov bl, al
    W32(c.esp + 0xC0u, c.ebp);  // 00485EBF mov [esp+0xC0], ebp
    CallAt(c, 0x0011D640, 0x00485ECB);  // 00485EC6 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00485F05;  // 00485ECD jz 0x00485F05
    c.eax = c.esp + 0x2Cu;  // 00485ECF lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00485ED3 push eax
    c.ecx = c.esp + 0x18u;  // 00485ED4 lea ecx, [esp+0x18]
    CallAt(c, 0x00119C90, 0x00485EDD);  // 00485ED8 call 0x00119C90
    Push(c, c.eax);  // 00485EDD push eax
    c.ecx = c.esp + 0xCCu;  // 00485EDE lea ecx, [esp+0xCC]
    W32(c.esp + 0xC4u, 0x16u);  // 00485EE5 mov dword ptr [esp+0xC4], 0x16
    CallAt(c, 0x0011A0A0, 0x00485EF5);  // 00485EF0 call 0x0011A0A0
    c.ecx = c.esp + 0x2Cu;  // 00485EF5 lea ecx, [esp+0x2C]
loc_00485EF9:
    W32(c.esp + 0xC0u, c.ebp);  // 00485EF9 mov [esp+0xC0], ebp
    CallAt(c, 0x0011D640, 0x00485F05);  // 00485F00 call 0x0011D640
loc_00485F05:
    c.ecx = c.esp + 0x14u;  // 00485F05 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00485F09 push ecx
    Push(c, c.edi);  // 00485F0A push edi
    CallAt(c, R32(0x922888u), 0x00485F11);  // 00485F0B call [0x00922888]
    c.esp = c.esp + 0x4u;  // 00485F11 add esp, 0x04
    c.eax = c.esp;  // 00485F14 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00485F16 mov [esp+0x34], esp
    Push(c, c.ecx);  // 00485F1A push ecx
    W32(c.eax, 0x0u);  // 00485F1B mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 00485F21 mov eax, esp
    W32(c.eax, 0x0u);  // 00485F23 mov dword ptr [eax], 0x00
    W32(c.esp + 0x38u, c.esp);  // 00485F29 mov [esp+0x38], esp
    c.eax = 0x485DE552u;  // 00485F2D mov eax, 0x485DE552
    Push(c, c.eax);  // 00485F32 push eax
    c.ecx = 0x1EAC1477u;  // 00485F33 mov ecx, 0x1EAC1477
    Push(c, c.ecx);  // 00485F38 push ecx
    Push(c, c.ecx);  // 00485F39 push ecx
    c.eax = c.esp;  // 00485F3A mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00485F3C mov [esp+0x44], esp
    W32(c.eax, c.edi);  // 00485F40 mov [eax], edi
    CallAt(c, 0x0011E6D0, 0x00485F47);  // 00485F42 call 0x0011E6D0
    Push(c, 0x8AB1D0Cu);  // 00485F47 push 0x8AB1D0C
    Push(c, c.edi);  // 00485F4C push edi
    CallAt(c, R32(0x9221A4u), 0x00485F53);  // 00485F4D call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 00485F53 add esp, 0x1C
loc_00485F56:
    c.ecx = R32(c.esp + 0xB8u);  // 00485F56 mov ecx, [esp+0xB8]
    c.edi = Pop(c);  // 00485F5D pop edi
    c.esi = Pop(c);  // 00485F5E pop esi
    c.ebp = Pop(c);  // 00485F5F pop ebp
    W32(c.fs_base, c.ecx);  // 00485F60 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00485F67 pop ebx
    c.esp = c.esp + 0xB4u;  // 00485F68 add esp, 0xB4
    return Ret(c);  // 00485F6E ret
}

// BroLvl_oran_Event5Motorpool_WaitTill_491CA0 (00491CA0): a piece of BroLvl_oran_Event5Motorpool (+0x4C0); the texts event7_door_end, oran_zone12, targetname, outro_hawkins, outro_denley, script_origin, ORA_E07_L, ORA_E07_R, event7, trigger_start_outro; calls Scr_WaitTill, ScriptString_FromText, FUN_004910b0, ScriptString_Release, Scr_WaitOnObjectNoFlag, BroLvl_oran_SetCutsceneModels_2; the script interface's 0x9221C4, 0x922494, 0x9224A4, 0x9221CC, 0x922AB8, 0x9222F0, 0x9221E8, 0x922A30, 0x922364, 0x922928, 0x92216C, 0x922B20, 0x9224FC, 0x92282C, 0x922830, 0x922828, 0x922824, 0x9221EC, 0x922A34, 0x9221A4; an SEH frame
void BroLvl_oran_Event5Motorpool_WaitTill_491CA0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00491CA0 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921D04u);  // 00491CA6 mov ecx, [0x00921D04]
    Push(c, 0xFFFFFFFFu);  // 00491CAC push 0xFFFFFFFF
    Push(c, 0x341A5Bu);  // 00491CAE push 0x341A5B
    Push(c, c.eax);  // 00491CB3 push eax
    W32(c.fs_base, c.esp);  // 00491CB4 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00491CBB sub esp, 0x30
    ua = c.ecx;
    Push(c, c.ebx);  // 00491CC0 push ebx
    Push(c, c.ebp);  // 00491CC1 push ebp
    Push(c, c.esi);  // 00491CC2 push esi
    Push(c, c.edi);  // 00491CC3 push edi
    if (ua != 0) {  // 00491CC4 jz 0x00491CCB
        c.ecx = c.ecx + 0x4u;  // 00491CC6 add ecx, 0x04
        goto loc_00491CCD;  // 00491CC9 jmp 0x00491CCD
    }
    c.ecx = 0u;  // 00491CCB xor ecx, ecx
loc_00491CCD:
    c.eax = 0x4B5355FFu;  // 00491CCD mov eax, 0x4B5355FF
    Push(c, c.eax);  // 00491CD2 push eax
    Push(c, c.ecx);  // 00491CD3 push ecx
    c.ecx = R32(c.ecx);  // 00491CD4 mov ecx, [ecx]
    c.eax = c.esp;  // 00491CD6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00491CD8 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00491CDC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00491CE3);  // 00491CDE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00491CE3 add esp, 0x08
    Push(c, 0x7FAFD4u);  // 00491CE6 push 0x7FAFD4
    c.ecx = c.esp + 0x14u;  // 00491CEB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00491CF4);  // 00491CEF call 0x0011EB50
    Push(c, c.ecx);  // 00491CF4 push ecx
    W32(c.esp + 0x18u, c.esp);  // 00491CF5 mov [esp+0x18], esp
    c.esi = c.esp;  // 00491CF9 mov esi, esp
    Push(c, 0x0u);  // 00491CFB push 0x00
    Push(c, 0x0u);  // 00491CFD push 0x00
    Push(c, 0x0u);  // 00491CFF push 0x00
    c.edx = c.esp + 0x20u;  // 00491D01 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00491D05 push 0xD786B4C
    Push(c, c.edx);  // 00491D0A push edx
    W32(c.esp + 0x60u, 0x0u);  // 00491D0B mov dword ptr [esp+0x60], 0x00
    CallAt(c, R32(0x9221C4u), 0x00491D19);  // 00491D13 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00491D19 add esp, 0x14
    W32(c.esi, c.eax);  // 00491D1C mov [esi], eax
    CallAt(c, 0x004910B0, 0x00491D23);  // 00491D1E call 0x004910B0
    c.esi = c.esi | 0xFFFFFFFFu;  // 00491D23 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 00491D26 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 00491D29 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 00491D2D mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x00491D36);  // 00491D31 call 0x0011D640
    Push(c, 0x7FAFC8u);  // 00491D36 push 0x7FAFC8
    c.ecx = c.esp + 0x14u;  // 00491D3B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00491D44);  // 00491D3F call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00491D44 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00491D48 push eax
    W32(c.esp + 0x4Cu, 0x1u);  // 00491D49 mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x922494u), 0x00491D57);  // 00491D51 call [0x00922494]
    Push(c, 0xBF800000u);  // 00491D57 push 0xBF800000
    Push(c, c.eax);  // 00491D5C push eax
    CallAt(c, R32(0x9224A4u), 0x00491D63);  // 00491D5D call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 00491D63 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00491D66 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 00491D6A mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x00491D73);  // 00491D6E call 0x0011D640
    Push(c, 0x7FAFC8u);  // 00491D73 push 0x7FAFC8
    c.ecx = c.esp + 0x14u;  // 00491D78 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00491D81);  // 00491D7C call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 00491D81 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00491D85 push ecx
    W32(c.esp + 0x4Cu, 0x2u);  // 00491D86 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x922494u), 0x00491D94);  // 00491D8E call [0x00922494]
    Push(c, c.eax);  // 00491D94 push eax
    CallAt(c, 0x0011E7C0, 0x00491D9A);  // 00491D95 call 0x0011E7C0
    c.esp = c.esp + 0x8u;  // 00491D9A add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00491D9D lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 00491DA1 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x00491DAA);  // 00491DA5 call 0x0011D640
    c.eax = R32(0x921D04u);  // 00491DAA mov eax, [0x00921D04]
    if (c.eax != 0) {  // 00491DB1 jz 0x00491DB8
        c.ecx = c.eax + 0x4u;  // 00491DB3 lea ecx, [eax+0x04]
        goto loc_00491DBA;  // 00491DB6 jmp 0x00491DBA
    }
    c.ecx = 0u;  // 00491DB8 xor ecx, ecx
loc_00491DBA:
    c.edx = R32(c.ecx);  // 00491DBA mov edx, [ecx]
    Push(c, c.ecx);  // 00491DBC push ecx
    c.eax = c.esp;  // 00491DBD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00491DBF mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00491DC3 mov [eax], edx
    CallAt(c, 0x0046A530, 0x00491DCA);  // 00491DC5 call 0x0046A530
    c.esp = c.esp + 0x4u;  // 00491DCA add esp, 0x04
    Push(c, 0x82DDA8u);  // 00491DCD push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00491DD2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00491DDB);  // 00491DD6 call 0x0011EB50
    c.ebx = 0x3u;  // 00491DDB mov ebx, 0x03
    Push(c, 0x7FAFB8u);  // 00491DE0 push 0x7FAFB8
    c.ecx = c.esp + 0x14u;  // 00491DE5 lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, c.ebx);  // 00491DE9 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x00491DF2);  // 00491DED call 0x0011EB50
    Push(c, 0x0u);  // 00491DF2 push 0x00
    Push(c, 0x0u);  // 00491DF4 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00491DF6 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00491DFA push eax
    c.ecx = c.esp + 0x1Cu;  // 00491DFB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00491DFF push ecx
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 00491E00 mov byte ptr [esp+0x58], 0x04
    CallAt(c, R32(0x9221CCu), 0x00491E0B);  // 00491E05 call [0x009221CC]
    c.edi = c.eax;  // 00491E0B mov edi, eax
    c.esp = c.esp + 0x10u;  // 00491E0D add esp, 0x10
    if (c.edi == c.esi) {  // 00491E12 jnz 0x00491E16
        c.edi = 0u;  // 00491E14 xor edi, edi
    }
    c.ecx = c.esp + 0x10u;  // 00491E16 lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 00491E1A mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x00491E23);  // 00491E1E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00491E23 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 00491E27 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x00491E30);  // 00491E2B call 0x0011D640
    Push(c, 0x82DDA8u);  // 00491E30 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00491E35 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00491E3E);  // 00491E39 call 0x0011EB50
    c.ebx = 0x5u;  // 00491E3E mov ebx, 0x05
    Push(c, 0x7FAFA8u);  // 00491E43 push 0x7FAFA8
    c.ecx = c.esp + 0x18u;  // 00491E48 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebx);  // 00491E4C mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x00491E55);  // 00491E50 call 0x0011EB50
    Push(c, 0x0u);  // 00491E55 push 0x00
    Push(c, 0x0u);  // 00491E57 push 0x00
    c.edx = c.esp + 0x18u;  // 00491E59 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00491E5D push edx
    c.eax = c.esp + 0x20u;  // 00491E5E lea eax, [esp+0x20]
    Push(c, c.eax);  // 00491E62 push eax
    W8(c.esp + 0x58u, uint8_t(0x6u));  // 00491E63 mov byte ptr [esp+0x58], 0x06
    CallAt(c, R32(0x9221CCu), 0x00491E6E);  // 00491E68 call [0x009221CC]
    c.ebp = c.eax;  // 00491E6E mov ebp, eax
    c.esp = c.esp + 0x10u;  // 00491E70 add esp, 0x10
    if (c.ebp == c.esi) {  // 00491E75 jnz 0x00491E79
        c.ebp = 0u;  // 00491E77 xor ebp, ebp
    }
    c.ecx = c.esp + 0x14u;  // 00491E79 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 00491E7D mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x00491E86);  // 00491E81 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00491E86 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 00491E8A mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x00491E93);  // 00491E8E call 0x0011D640
    Push(c, 0x83AB88u);  // 00491E93 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 00491E98 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00491EA1);  // 00491E9C call 0x0011EB50
    c.ecx = c.esp + 0x34u;  // 00491EA1 lea ecx, [esp+0x34]
    Push(c, c.edi);  // 00491EA5 push edi
    Push(c, c.ecx);  // 00491EA6 push ecx
    W32(c.esp + 0x50u, 0x7u);  // 00491EA7 mov dword ptr [esp+0x50], 0x07
    CallAt(c, R32(0x922AB8u), 0x00491EB5);  // 00491EAF call [0x00922AB8]
    c.edx = R32(c.eax);  // 00491EB5 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00491EB7 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 00491EBA mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 00491EBE mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 00491EC1 movss xmm2, dword ptr [esp+0x24]
    W32(c.esp + 0x28u, c.ecx);  // 00491EC7 mov [esp+0x28], ecx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00491ECB movss xmm1, dword ptr [esp+0x28]
    Push(c, 0x0u);  // 00491ED1 push 0x00
    c.eax = c.esp + 0x34u;  // 00491ED3 lea eax, [esp+0x34]
    W32(c.esp + 0x30u, c.edx);  // 00491ED7 mov [esp+0x30], edx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00491EDB movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 00491EE1 addss xmm0, [0x007E5BF0]
    Push(c, c.eax);  // 00491EE9 push eax
    c.ecx = c.esp + 0x24u;  // 00491EEA lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00491EEE push ecx
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 00491EEF movss [esp+0x3C], xmm2
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 00491EF5 movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00491EFB movss [esp+0x44], xmm0
    CallAt(c, R32(0x9222F0u), 0x00491F07);  // 00491F01 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00491F07 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00491F0A lea ecx, [esp+0x14]
    c.edi = c.eax;  // 00491F0E mov edi, eax
    W32(c.esp + 0x48u, c.esi);  // 00491F10 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x00491F19);  // 00491F14 call 0x0011D640
    Push(c, 0x83AB88u);  // 00491F19 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 00491F1E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00491F27);  // 00491F22 call 0x0011EB50
    c.edx = c.esp + 0x34u;  // 00491F27 lea edx, [esp+0x34]
    Push(c, c.ebp);  // 00491F2B push ebp
    Push(c, c.edx);  // 00491F2C push edx
    W32(c.esp + 0x50u, 0x8u);  // 00491F2D mov dword ptr [esp+0x50], 0x08
    CallAt(c, R32(0x922AB8u), 0x00491F3B);  // 00491F35 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00491F3B mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00491F3D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00491F40 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 00491F43 mov [esp+0x24], ecx
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 00491F47 movss xmm2, dword ptr [esp+0x24]
    W32(c.esp + 0x28u, c.edx);  // 00491F4D mov [esp+0x28], edx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00491F51 movss xmm1, dword ptr [esp+0x28]
    Push(c, 0x0u);  // 00491F57 push 0x00
    c.ecx = c.esp + 0x34u;  // 00491F59 lea ecx, [esp+0x34]
    W32(c.esp + 0x30u, c.eax);  // 00491F5D mov [esp+0x30], eax
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00491F61 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 00491F67 addss xmm0, [0x007E5BF0]
    Push(c, c.ecx);  // 00491F6F push ecx
    c.edx = c.esp + 0x24u;  // 00491F70 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00491F74 push edx
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 00491F75 movss [esp+0x3C], xmm2
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 00491F7B movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00491F81 movss [esp+0x44], xmm0
    CallAt(c, R32(0x9222F0u), 0x00491F8D);  // 00491F87 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00491F8D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00491F90 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 00491F94 mov ebp, eax
    W32(c.esp + 0x48u, c.esi);  // 00491F96 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x00491F9F);  // 00491F9A call 0x0011D640
    Push(c, 0x7FAF9Cu);  // 00491F9F push 0x7FAF9C
    c.ecx = c.esp + 0x18u;  // 00491FA4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00491FAD);  // 00491FA8 call 0x0011EB50
    Push(c, 0x0u);  // 00491FAD push 0x00
    Push(c, 0xAC6B7235u);  // 00491FAF push 0xAC6B7235
    c.eax = c.esp + 0x1Cu;  // 00491FB4 lea eax, [esp+0x1C]
    W32(c.esp + 0x50u, 0x9u);  // 00491FB8 mov dword ptr [esp+0x50], 0x09
    Push(c, c.eax);  // 00491FC0 push eax
    Push(c, c.edi);  // 00491FC1 push edi
    CallAt(c, R32(0x9221E8u), 0x00491FC8);  // 00491FC2 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 00491FC8 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00491FCB lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 00491FCF mov ebx, eax
    W32(c.esp + 0x48u, c.esi);  // 00491FD1 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x00491FDA);  // 00491FD5 call 0x0011D640
    c.eax = 0xAC6B7235u;  // 00491FDA mov eax, 0xAC6B7235
    Push(c, c.eax);  // 00491FDF push eax
    Push(c, c.ecx);  // 00491FE0 push ecx
    c.eax = c.esp;  // 00491FE1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00491FE3 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 00491FE7 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00491FEE);  // 00491FE9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00491FEE add esp, 0x08
    Push(c, 0x7FAF90u);  // 00491FF1 push 0x7FAF90
    c.ecx = c.esp + 0x18u;  // 00491FF6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00491FFF);  // 00491FFA call 0x0011EB50
    Push(c, 0x0u);  // 00491FFF push 0x00
    Push(c, 0xAC6B7236u);  // 00492001 push 0xAC6B7236
    c.ecx = c.esp + 0x1Cu;  // 00492006 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049200A push ecx
    Push(c, c.ebp);  // 0049200B push ebp
    W32(c.esp + 0x58u, 0xAu);  // 0049200C mov dword ptr [esp+0x58], 0x0A
    CallAt(c, R32(0x9221E8u), 0x0049201A);  // 00492014 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 0049201A add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0049201D lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 00492021 mov [esp+0x10], eax
    W32(c.esp + 0x48u, c.esi);  // 00492025 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0049202E);  // 00492029 call 0x0011D640
    c.eax = 0xAC6B7236u;  // 0049202E mov eax, 0xAC6B7236
    Push(c, c.eax);  // 00492033 push eax
    Push(c, c.ecx);  // 00492034 push ecx
    c.eax = c.esp;  // 00492035 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00492037 mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 0049203B mov [eax], ebp
    CallAt(c, 0x0011E570, 0x00492042);  // 0049203D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00492042 add esp, 0x08
    Push(c, 0x7FAF88u);  // 00492045 push 0x7FAF88
    c.ecx = c.esp + 0x18u;  // 0049204A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00492053);  // 0049204E call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 00492053 mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x48u, 0xBu);  // 00492059 mov dword ptr [esp+0x48], 0x0B
    if (ua != 0) {  // 00492061 jz 0x00492068
        c.eax = c.eax + 0x6u;  // 00492063 add eax, 0x06
        goto loc_0049206A;  // 00492066 jmp 0x0049206A
    }
    c.eax = 0u;  // 00492068 xor eax, eax
loc_0049206A:
    Push(c, 0x1u);  // 0049206A push 0x01
    Push(c, 0x0u);  // 0049206C push 0x00
    Push(c, 0x0u);  // 0049206E push 0x00
    Push(c, 0x8FCFBFFBu);  // 00492070 push 0x8FCFBFFB
    Push(c, c.eax);  // 00492075 push eax
    CallAt(c, R32(0x922A30u), 0x0049207C);  // 00492076 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 0049207C add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0049207F lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 00492083 mov ebp, eax
    W32(c.esp + 0x48u, c.esi);  // 00492085 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0049208E);  // 00492089 call 0x0011D640
    c.eax = R32(0x921D04u);  // 0049208E mov eax, [0x00921D04]
    if (c.eax != 0) {  // 00492095 jz 0x0049209C
        c.ecx = c.eax + 0x4u;  // 00492097 lea ecx, [eax+0x04]
        goto loc_0049209E;  // 0049209A jmp 0x0049209E
    }
    c.ecx = 0u;  // 0049209C xor ecx, ecx
loc_0049209E:
    c.edx = R32(c.ecx);  // 0049209E mov edx, [ecx]
    c.eax = 0x8FCFBFFBu;  // 004920A0 mov eax, 0x8FCFBFFB
    Push(c, c.eax);  // 004920A5 push eax
    Push(c, c.ecx);  // 004920A6 push ecx
    c.eax = c.esp;  // 004920A7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004920A9 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 004920AD mov [eax], edx
    CallAt(c, 0x0011E570, 0x004920B4);  // 004920AF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004920B4 add esp, 0x08
    Push(c, 0x7FAF74u);  // 004920B7 push 0x7FAF74
    c.ecx = c.esp + 0x18u;  // 004920BC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004920C5);  // 004920C0 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004920C5 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004920CA push eax
    Push(c, c.ecx);  // 004920CB push ecx
    W32(c.esp + 0x20u, c.esp);  // 004920CC mov [esp+0x20], esp
    c.edi = c.esp;  // 004920D0 mov edi, esp
    Push(c, 0x0u);  // 004920D2 push 0x00
    Push(c, 0x0u);  // 004920D4 push 0x00
    Push(c, 0x0u);  // 004920D6 push 0x00
    c.eax = c.esp + 0x28u;  // 004920D8 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004920DC push 0xD786B4C
    Push(c, c.eax);  // 004920E1 push eax
    W32(c.esp + 0x64u, 0xCu);  // 004920E2 mov dword ptr [esp+0x64], 0x0C
    CallAt(c, R32(0x9221C4u), 0x004920F0);  // 004920EA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004920F0 add esp, 0x14
    W32(c.edi, c.eax);  // 004920F3 mov [edi], eax
    CallAt(c, 0x0011E570, 0x004920FA);  // 004920F5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004920FA add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004920FD lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 00492101 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0049210A);  // 00492105 call 0x0011D640
    Push(c, 0x381A18B8u);  // 0049210A push 0x381A18B8
    CallAt(c, R32(0x922364u), 0x00492115);  // 0049210F call [0x00922364]
    c.eax = R32(0x921D04u);  // 00492115 mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 0049211A add esp, 0x04
    if (c.eax != 0) {  // 0049211F jz 0x00492126
        c.eax = c.eax + 0x4u;  // 00492121 add eax, 0x04
        goto loc_00492128;  // 00492124 jmp 0x00492128
    }
    c.eax = 0u;  // 00492126 xor eax, eax
loc_00492128:
    LoadSS(c, 0, R32(0x83EBA8u));  // 00492128 movss xmm0, dword ptr [0x0083EBA8]
    c.edi = R32(c.eax);  // 00492130 mov edi, [eax]
    Push(c, 0x14u);  // 00492132 push 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00492134 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x00492140);  // 0049213A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00492140 add esp, 0x04
    if (c.eax != 0) {  // 00492145 jz 0x00492164
        c.ecx = R32(c.esp + 0x14u);  // 00492147 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4BE4u);  // 0049214B mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 00492151 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.edi);  // 00492158 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 0049215B mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 0049215E mov byte ptr [eax+0x10], 0x01
        goto loc_00492166;  // 00492162 jmp 0x00492166
    }
    c.eax = 0u;  // 00492164 xor eax, eax
loc_00492166:
    Push(c, 0x0u);  // 00492166 push 0x00
    Push(c, c.eax);  // 00492168 push eax
    Push(c, c.edi);  // 00492169 push edi
    Push(c, 0x0u);  // 0049216A push 0x00
    Push(c, 0x0u);  // 0049216C push 0x00
    Push(c, 0x0u);  // 0049216E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00492176);  // 00492170 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00492176 add esp, 0x18
    Push(c, 0x83AB88u);  // 00492179 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 0049217E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00492187);  // 00492182 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 00492187 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x7F8u);  // 0049218D mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 00492193 push eax
    c.ecx = c.esp + 0x38u;  // 00492194 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00492198 push ecx
    W32(c.esp + 0x50u, 0xDu);  // 00492199 mov dword ptr [esp+0x50], 0x0D
    CallAt(c, R32(0x922B20u), 0x004921A7);  // 004921A1 call [0x00922B20]
    c.edx = R32(c.eax);  // 004921A7 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 004921A9 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 004921AD mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 004921B0 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 004921B4 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 004921B7 push 0x00
    c.eax = c.esp + 0x34u;  // 004921B9 lea eax, [esp+0x34]
    Push(c, c.eax);  // 004921BD push eax
    c.ecx = c.esp + 0x24u;  // 004921BE lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004921C2 push ecx
    W32(c.esp + 0x44u, c.edx);  // 004921C3 mov [esp+0x44], edx
    CallAt(c, R32(0x9222F0u), 0x004921CD);  // 004921C7 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 004921CD add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004921D0 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004921D4 mov edi, eax
    W32(c.esp + 0x48u, c.esi);  // 004921D6 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x004921DF);  // 004921DA call 0x0011D640
    c.edx = R32(0x921D04u);  // 004921DF mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x7F8u);  // 004921E5 mov eax, [edx+0x7F8]
    Push(c, c.edi);  // 004921EB push edi
    Push(c, c.eax);  // 004921EC push eax
    CallAt(c, R32(0x9224FCu), 0x004921F3);  // 004921ED call [0x009224FC]
    c.eax = R32(0x921D04u);  // 004921F3 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x7F8u);  // 004921F8 mov eax, [eax+0x7F8]
    Push(c, 0x0u);  // 004921FE push 0x00
    Push(c, c.eax);  // 00492200 push eax
    CallAt(c, R32(0x92282Cu), 0x00492207);  // 00492201 call [0x0092282C]
    c.ecx = R32(0x921D04u);  // 00492207 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x7F8u);  // 0049220D mov eax, [ecx+0x7F8]
    Push(c, 0x0u);  // 00492213 push 0x00
    Push(c, c.eax);  // 00492215 push eax
    CallAt(c, R32(0x922830u), 0x0049221C);  // 00492216 call [0x00922830]
    c.edx = R32(0x921D04u);  // 0049221C mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x7F8u);  // 00492222 mov eax, [edx+0x7F8]
    Push(c, 0x0u);  // 00492228 push 0x00
    Push(c, c.eax);  // 0049222A push eax
    CallAt(c, R32(0x922828u), 0x00492231);  // 0049222B call [0x00922828]
    c.eax = R32(0x921D04u);  // 00492231 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x7F8u);  // 00492236 mov eax, [eax+0x7F8]
    Push(c, 0x0u);  // 0049223C push 0x00
    Push(c, c.eax);  // 0049223E push eax
    CallAt(c, R32(0x922824u), 0x00492245);  // 0049223F call [0x00922824]
    Push(c, c.ebx);  // 00492245 push ebx
    CallAt(c, R32(0x9221ECu), 0x0049224C);  // 00492246 call [0x009221EC]
    c.ecx = R32(c.esp + 0x3Cu);  // 0049224C mov ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00492250 push ecx
    CallAt(c, R32(0x9221ECu), 0x00492257);  // 00492251 call [0x009221EC]
    Push(c, 0x0u);  // 00492257 push 0x00
    Push(c, 0xCFE91A9Cu);  // 00492259 push 0xCFE91A9C
    Push(c, c.ebp);  // 0049225E push ebp
    CallAt(c, R32(0x922A34u), 0x00492265);  // 0049225F call [0x00922A34]
    c.eax = R32(0x921D04u);  // 00492265 mov eax, [0x00921D04]
    c.esp = c.esp + 0x3Cu;  // 0049226A add esp, 0x3C
    if (c.eax != 0) {  // 0049226F jz 0x00492276
        c.eax = c.eax + 0x4u;  // 00492271 add eax, 0x04
        goto loc_00492278;  // 00492274 jmp 0x00492278
    }
    c.eax = 0u;  // 00492276 xor eax, eax
loc_00492278:
    c.eax = R32(c.eax);  // 00492278 mov eax, [eax]
    Push(c, 0xB909BCA2u);  // 0049227A push 0xB909BCA2
    Push(c, c.eax);  // 0049227F push eax
    CallAt(c, R32(0x9221A4u), 0x00492286);  // 00492280 call [0x009221A4]
    c.eax = R32(0x921D04u);  // 00492286 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049228B add esp, 0x08
    if (c.eax != 0) {  // 00492290 jz 0x00492297
        c.eax = c.eax + 0x4u;  // 00492292 add eax, 0x04
        goto loc_00492299;  // 00492295 jmp 0x00492299
    }
    c.eax = 0u;  // 00492297 xor eax, eax
loc_00492299:
    c.esi = R32(c.eax);  // 00492299 mov esi, [eax]
    Push(c, 0xCu);  // 0049229B push 0x0C
    CallAt(c, R32(0x922928u), 0x004922A3);  // 0049229D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004922A3 add esp, 0x04
    if (c.eax != 0) {  // 004922A8 jz 0x004922BC
        W32(c.eax, 0x7F5BA0u);  // 004922AA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46A340u);  // 004922B0 mov dword ptr [eax+0x04], 0x46A340
        W32(c.eax + 0x8u, c.esi);  // 004922B7 mov [eax+0x08], esi
        goto loc_004922BE;  // 004922BA jmp 0x004922BE
    }
    c.eax = 0u;  // 004922BC xor eax, eax
loc_004922BE:
    Push(c, 0x0u);  // 004922BE push 0x00
    Push(c, c.eax);  // 004922C0 push eax
    Push(c, c.esi);  // 004922C1 push esi
    Push(c, 0x0u);  // 004922C2 push 0x00
    Push(c, 0x0u);  // 004922C4 push 0x00
    Push(c, 0x0u);  // 004922C6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004922CE);  // 004922C8 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 004922CE mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 004922D3 add esp, 0x18
    if (c.eax != 0) {  // 004922D8 jz 0x004922DF
        c.eax = c.eax + 0x4u;  // 004922DA add eax, 0x04
        goto loc_004922E1;  // 004922DD jmp 0x004922E1
    }
    c.eax = 0u;  // 004922DF xor eax, eax
loc_004922E1:
    c.esi = R32(c.eax);  // 004922E1 mov esi, [eax]
    Push(c, 0xCu);  // 004922E3 push 0x0C
    CallAt(c, R32(0x922928u), 0x004922EB);  // 004922E5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004922EB add esp, 0x04
    if (c.eax != 0) {  // 004922F0 jz 0x00492304
        W32(c.eax, 0x7F5BA0u);  // 004922F2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46A4B0u);  // 004922F8 mov dword ptr [eax+0x04], 0x46A4B0
        W32(c.eax + 0x8u, c.esi);  // 004922FF mov [eax+0x08], esi
        goto loc_00492306;  // 00492302 jmp 0x00492306
    }
    c.eax = 0u;  // 00492304 xor eax, eax
loc_00492306:
    Push(c, 0x0u);  // 00492306 push 0x00
    Push(c, c.eax);  // 00492308 push eax
    Push(c, c.esi);  // 00492309 push esi
    Push(c, 0x0u);  // 0049230A push 0x00
    Push(c, 0x0u);  // 0049230C push 0x00
    Push(c, 0x0u);  // 0049230E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00492316);  // 00492310 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 00492316 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 0049231B add esp, 0x18
    if (c.eax != 0) {  // 00492320 jz 0x00492327
        c.ecx = c.eax + 0x4u;  // 00492322 lea ecx, [eax+0x04]
        goto loc_00492329;  // 00492325 jmp 0x00492329
    }
    c.ecx = 0u;  // 00492327 xor ecx, ecx
loc_00492329:
    c.edx = R32(c.ecx);  // 00492329 mov edx, [ecx]
    c.eax = 0xCFE91A9Cu;  // 0049232B mov eax, 0xCFE91A9C
    Push(c, c.eax);  // 00492330 push eax
    Push(c, c.ecx);  // 00492331 push ecx
    c.eax = c.esp;  // 00492332 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00492334 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00492338 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0049233F);  // 0049233A call 0x0011E570
    c.ecx = R32(c.esp + 0x48u);  // 0049233F mov ecx, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 00492343 add esp, 0x08
    c.edi = Pop(c);  // 00492346 pop edi
    c.esi = Pop(c);  // 00492347 pop esi
    c.ebp = Pop(c);  // 00492348 pop ebp
    W32(c.fs_base, c.ecx);  // 00492349 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00492350 pop ebx
    c.esp = c.esp + 0x3Cu;  // 00492351 add esp, 0x3C
    return Ret(c);  // 00492354 ret
}

// BroLvl_oran_Event7Door_WaitTillLoop_493090 (00493090): the texts event7_door_end, ORA_E05L07_BLO_ItLooksLik, door_event7_0, targetname, event7_kick_0, node_event7_control_moveup_0_, trigger_event7_run_to_flak, door_event7_bunker, axis, node_event7_control_moveup_1_0, node_event7_control_moveup_1_1, trigger_event7_at_flak, flakvierling_1, event7_vierling_friendlynode_a, event7_vierling_friendlynode_b; calls ScriptString_FromText, BroLvl_oran_RotateDoorOpen_WaitTill_490FE0, ScriptString_Release, BroLvl_oran_Call, DynArray_Resize, BroLvl_oran_SoldierOpenDoor, BroLvl_oran_SpawnFourField602384D4, BroLvl_oran_StartThread4742A0, Scr_WaitTill, FUN_004910b0, Scr_Wait, Mission_NamedEntCall15AA80, Mission_NamedEntShow, Scr_Free; the script interface's 0x9221C4, 0x9221CC, 0x9221A4, 0x9223D0, 0x922210, 0x922B90, 0x922558, 0x922688; a loop; an SEH frame
void BroLvl_oran_Event7Door_WaitTillLoop_493090(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00493090 push 0xFFFFFFFF
    Push(c, 0x341C05u);  // 00493092 push 0x341C05
    c.eax = R32(c.fs_base);  // 00493097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0049309D push eax
    W32(c.fs_base, c.esp);  // 0049309E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 004930A5 sub esp, 0x30
    Push(c, c.ebx);  // 004930A8 push ebx
    Push(c, c.ebp);  // 004930A9 push ebp
    Push(c, c.esi);  // 004930AA push esi
    Push(c, c.edi);  // 004930AB push edi
    Push(c, 0x7FAFD4u);  // 004930AC push 0x7FAFD4
    c.ecx = c.esp + 0x14u;  // 004930B1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004930BA);  // 004930B5 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB64u));  // 004930BA movss xmm0, dword ptr [0x0083EB64]
    Push(c, c.ecx);  // 004930C2 push ecx
    c.eax = c.esp;  // 004930C3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004930C5 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 004930C9 push ecx
    W32(c.esp + 0x20u, c.esp);  // 004930CA mov [esp+0x20], esp
    c.esi = c.esp;  // 004930CE mov esi, esp
    Push(c, 0x0u);  // 004930D0 push 0x00
    Push(c, 0x0u);  // 004930D2 push 0x00
    Push(c, 0x0u);  // 004930D4 push 0x00
    W32(c.eax, c.xmm[0].u[0]);  // 004930D6 movss [eax], xmm0
    c.eax = c.esp + 0x24u;  // 004930DA lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004930DE push 0xD786B4C
    Push(c, c.eax);  // 004930E3 push eax
    W32(c.esp + 0x64u, 0x0u);  // 004930E4 mov dword ptr [esp+0x64], 0x00
    CallAt(c, R32(0x9221C4u), 0x004930F2);  // 004930EC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004930F2 add esp, 0x14
    W32(c.esi, c.eax);  // 004930F5 mov [esi], eax
    CallAt(c, 0x00490FE0, 0x004930FC);  // 004930F7 call 0x00490FE0
    c.esp = c.esp + 0x8u;  // 004930FC add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004930FF lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00493103 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00493110);  // 0049310B call 0x0011D640
    Push(c, c.ecx);  // 00493110 push ecx
    c.ecx = c.esp;  // 00493111 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00493113 mov [esp+0x1C], esp
    Push(c, 0x7FB290u);  // 00493117 push 0x7FB290
    CallAt(c, 0x0011EB50, 0x00493121);  // 0049311C call 0x0011EB50
    Push(c, c.ecx);  // 00493121 push ecx
    c.ecx = R32(0x921D04u);  // 00493122 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 00493128 mov edx, [ecx+0x850]
    c.eax = c.esp;  // 0049312E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00493130 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00493134 mov [eax], edx
    CallAt(c, 0x00470FE0, 0x0049313B);  // 00493136 call 0x00470FE0
    c.esp = c.esp + 0x8u;  // 0049313B add esp, 0x08
    Push(c, 0x7FB280u);  // 0049313E push 0x7FB280
    c.ecx = c.esp + 0x1Cu;  // 00493143 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0049314C);  // 00493147 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 0049314C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00493151 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, 0x1u);  // 00493155 mov dword ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011EB50, 0x00493162);  // 0049315D call 0x0011EB50
    Push(c, 0x7FB270u);  // 00493162 push 0x7FB270
    c.ecx = c.esp + 0x14u;  // 00493167 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 0049316B mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011EB50, 0x00493175);  // 00493170 call 0x0011EB50
    c.edi = R32(0x922E84u);  // 00493175 mov edi, [0x00922E84]
    Push(c, 0x0u);  // 0049317B push 0x00
    Push(c, 0x0u);  // 0049317D push 0x00
    Push(c, 0x0u);  // 0049317F push 0x00
    c.eax = c.esp + 0x24u;  // 00493181 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00493185 push 0xD786B4C
    Push(c, c.eax);  // 0049318A push eax
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 0049318B mov byte ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x9221C4u), 0x00493196);  // 00493190 call [0x009221C4]
    Push(c, 0x0u);  // 00493196 push 0x00
    Push(c, 0x0u);  // 00493198 push 0x00
    c.ecx = c.esp + 0x30u;  // 0049319A lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0049319E push ecx
    c.edx = c.esp + 0x30u;  // 0049319F lea edx, [esp+0x30]
    Push(c, c.edx);  // 004931A3 push edx
    c.ebp = c.eax;  // 004931A4 mov ebp, eax
    CallAt(c, R32(0x9221CCu), 0x004931AC);  // 004931A6 call [0x009221CC]
    c.esi = c.eax;  // 004931AC mov esi, eax
    c.esp = c.esp + 0x24u;  // 004931AE add esp, 0x24
    if (c.esi == 0xFFFFFFFFu) {  // 004931B4 jnz 0x004931B8
        c.esi = 0u;  // 004931B6 xor esi, esi
    }
    c.ebx = R32(0x921D04u);  // 004931B8 mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x8D0u);  // 004931BE mov eax, [ebx+0x8D0]
    c.ebx = c.ebx + 0x8C8u;  // 004931C4 add ebx, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004931CC jnbe 0x004931D9
        Push(c, 0x4u);  // 004931CE push 0x04
        Push(c, 0x1u);  // 004931D0 push 0x01
        c.ecx = c.ebx;  // 004931D2 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004931D9);  // 004931D4 call 0x00015A90
    }
    c.ecx = R32(0x922EB4u);  // 004931D9 mov ecx, [0x00922EB4]
    c.eax = R32(c.ebx);  // 004931DF mov eax, [ebx]
    c.eax = R32(c.eax);  // 004931E1 mov eax, [eax]
    LoadSS(c, 0, R32(0x83EDA4u));  // 004931E3 movss xmm0, dword ptr [0x0083EDA4]
    Push(c, c.ecx);  // 004931EB push ecx
    Push(c, c.ecx);  // 004931EC push ecx
    c.ecx = c.esp;  // 004931ED mov ecx, esp
    W32(c.ecx, c.xmm[0].u[0]);  // 004931EF movss [ecx], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 004931F3 movss xmm0, dword ptr [0x0083EB68]
    Push(c, c.ecx);  // 004931FB push ecx
    c.ecx = c.esp;  // 004931FC mov ecx, esp
    Push(c, c.ecx);  // 004931FE push ecx
    W32(c.ecx, c.edi);  // 004931FF mov [ecx], edi
    c.ecx = c.esp;  // 00493201 mov ecx, esp
    Push(c, c.ecx);  // 00493203 push ecx
    W32(c.ecx, c.xmm[0].u[0]);  // 00493204 movss [ecx], xmm0
    c.ecx = c.esp;  // 00493208 mov ecx, esp
    Push(c, c.esi);  // 0049320A push esi
    W32(c.ecx, c.ebp);  // 0049320B mov [ecx], ebp
    Push(c, c.ecx);  // 0049320D push ecx
    c.ecx = c.esp;  // 0049320E mov ecx, esp
    W32(c.ecx, c.eax);  // 00493210 mov [ecx], eax
    CallAt(c, 0x004906C0, 0x00493217);  // 00493212 call 0x004906C0
    c.esp = c.esp + 0x1Cu;  // 00493217 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 0049321A lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0049321E mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D640, 0x00493228);  // 00493223 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00493228 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0049322C mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x00493236);  // 00493231 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 00493236 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 00493239 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.edi);  // 0049323D mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x00493246);  // 00493241 call 0x0011D640
    Push(c, c.ecx);  // 00493246 push ecx
    c.eax = c.esp;  // 00493247 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00493249 mov [esp+0x1C], esp
    W8(c.eax, uint8_t(0x0u));  // 0049324D mov byte ptr [eax], 0x00
    CallAt(c, 0x004753A0, 0x00493255);  // 00493250 call 0x004753A0
    LoadSS(c, 0, R32(0x83EB24u));  // 00493255 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x1Cu, c.esp);  // 0049325D mov [esp+0x1C], esp
    c.eax = c.esp;  // 00493261 mov eax, esp
    Push(c, c.ecx);  // 00493263 push ecx
    c.ecx = c.esp;  // 00493264 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00493266 mov [esp+0x20], esp
    Push(c, 0x7FB250u);  // 0049326A push 0x7FB250
    W32(c.eax, c.xmm[0].u[0]);  // 0049326F movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00493278);  // 00493273 call 0x0011EB50
    CallAt(c, 0x0047D7A0, 0x0049327D);  // 00493278 call 0x0047D7A0
    c.esp = c.esp + 0x8u;  // 0049327D add esp, 0x08
    Push(c, 0x7FB234u);  // 00493280 push 0x7FB234
    c.ecx = c.esp + 0x1Cu;  // 00493285 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0049328E);  // 00493289 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0049328E mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00493293 push eax
    Push(c, c.ecx);  // 00493294 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00493295 mov [esp+0x1C], esp
    c.esi = c.esp;  // 00493299 mov esi, esp
    c.ebp = 0u;  // 0049329B xor ebp, ebp
    Push(c, c.ebp);  // 0049329D push ebp
    Push(c, c.ebp);  // 0049329E push ebp
    Push(c, c.ebp);  // 0049329F push ebp
    c.edx = c.esp + 0x2Cu;  // 004932A0 lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004932A4 push 0xD786B4C
    Push(c, c.edx);  // 004932A9 push edx
    W32(c.esp + 0x64u, 0x4u);  // 004932AA mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221C4u), 0x004932B8);  // 004932B2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004932B8 add esp, 0x14
    W32(c.esi, c.eax);  // 004932BB mov [esi], eax
    CallAt(c, 0x0011E570, 0x004932C2);  // 004932BD call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004932C2 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004932C5 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.edi);  // 004932C9 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x004932D2);  // 004932CD call 0x0011D640
    c.eax = R32(0x921D04u);  // 004932D2 mov eax, [0x00921D04]
    if (c.eax != c.ebp) {  // 004932D9 jz 0x004932E0
        c.eax = c.eax + 0x4u;  // 004932DB add eax, 0x04
        goto loc_004932E2;  // 004932DE jmp 0x004932E2
    }
    c.eax = 0u;  // 004932E0 xor eax, eax
loc_004932E2:
    c.eax = R32(c.eax);  // 004932E2 mov eax, [eax]
    Push(c, 0x7E4E9DCBu);  // 004932E4 push 0x7E4E9DCB
    Push(c, c.eax);  // 004932E9 push eax
    CallAt(c, R32(0x9221A4u), 0x004932F0);  // 004932EA call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004932F0 add esp, 0x08
    Push(c, 0x7FB220u);  // 004932F3 push 0x7FB220
    c.ecx = c.esp + 0x1Cu;  // 004932F8 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00493301);  // 004932FC call 0x0011EB50
    Push(c, c.ecx);  // 00493301 push ecx
    W32(c.esp + 0x18u, c.esp);  // 00493302 mov [esp+0x18], esp
    c.esi = c.esp;  // 00493306 mov esi, esp
    Push(c, c.ebp);  // 00493308 push ebp
    Push(c, c.ebp);  // 00493309 push ebp
    Push(c, c.ebp);  // 0049330A push ebp
    c.eax = c.esp + 0x28u;  // 0049330B lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0049330F push 0xD786B4C
    Push(c, c.eax);  // 00493314 push eax
    W32(c.esp + 0x60u, 0x5u);  // 00493315 mov dword ptr [esp+0x60], 0x05
    CallAt(c, R32(0x9221C4u), 0x00493323);  // 0049331D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00493323 add esp, 0x14
    W32(c.esi, c.eax);  // 00493326 mov [esi], eax
    CallAt(c, 0x004910B0, 0x0049332D);  // 00493328 call 0x004910B0
    c.esp = c.esp + 0x4u;  // 0049332D add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 00493330 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.edi);  // 00493334 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x0049333D);  // 00493338 call 0x0011D640
    W32(c.esp + 0x28u, c.ebp);  // 0049333D mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00493341 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 00493345 mov [esp+0x30], ebp
    Push(c, 0x83208Cu);  // 00493349 push 0x83208C
    c.ecx = c.esp + 0x1Cu;  // 0049334E lea ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, 0x6u);  // 00493352 mov dword ptr [esp+0x4C], 0x06
    CallAt(c, 0x0011EB50, 0x0049335F);  // 0049335A call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 0049335F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00493363 push ecx
    c.edx = c.esp + 0x2Cu;  // 00493364 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00493368 push edx
    W8(c.esp + 0x50u, uint8_t(0x7u));  // 00493369 mov byte ptr [esp+0x50], 0x07
    CallAt(c, R32(0x9223D0u), 0x00493374);  // 0049336E call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00493374 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00493377 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 0049337B mov byte ptr [esp+0x48], 0x06
    CallAt(c, 0x0011D640, 0x00493385);  // 00493380 call 0x0011D640
    c.eax = R32(c.esp + 0x30u);  // 00493385 mov eax, [esp+0x30]
    c.ecx = 0u;  // 00493389 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0049338D setnle cl
    if (c.ecx == c.ebp) goto loc_00493482;  // 00493392 jz 0x00493482
    c.edi = 0u;  // 00493398 xor edi, edi
    c.esi = 0x1u;  // 0049339A mov esi, 0x01
loc_004933A0:
    c.ebx = c.esi - 0x1u;  // 004933A0 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 004933A5 jnb 0x004933AF
        c.eax = R32(c.esp + 0x28u);  // 004933A7 mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 004933AB add eax, edi
        goto loc_004933C4;  // 004933AD jmp 0x004933C4
    }
    c.ecx = c.esi + 0x3u;  // 004933AF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004933B2 push ecx
    Push(c, c.esi);  // 004933B3 push esi
    c.ecx = c.esp + 0x30u;  // 004933B4 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x004933BD);  // 004933B8 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 004933BD mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 004933C1 lea eax, [edi+edx*1]
loc_004933C4:
    c.eax = R32(c.eax);  // 004933C4 mov eax, [eax]
    Push(c, c.eax);  // 004933C6 push eax
    CallAt(c, R32(0x922210u), 0x004933CD);  // 004933C7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004933CD add esp, 0x04
    if (c.eax == 0) goto loc_00493466;  // 004933D2 jz 0x00493466
    c.xmm[0] = X86Xmm{};  // 004933D8 xorps xmm0, xmm0
    ua = c.ebx; ub = R32(c.esp + 0x30u);
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004933DF movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004933E5 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004933EB movss [esp+0x3C], xmm0
    if (ua < ub) {  // 004933F1 jnb 0x004933FB
        c.eax = R32(c.esp + 0x28u);  // 004933F3 mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 004933F7 add eax, edi
        goto loc_00493410;  // 004933F9 jmp 0x00493410
    }
    c.ecx = c.esi + 0x3u;  // 004933FB lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004933FE push ecx
    Push(c, c.esi);  // 004933FF push esi
    c.ecx = c.esp + 0x30u;  // 00493400 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00493409);  // 00493404 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 00493409 mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 0049340D lea eax, [edi+edx*1]
loc_00493410:
    c.eax = R32(c.eax);  // 00493410 mov eax, [eax]
    Push(c, c.eax);  // 00493412 push eax
    CallAt(c, R32(0x922B90u), 0x00493419);  // 00493413 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 00493419 add eax, 0x64
    W32(c.esp + 0x28u, c.eax);  // 0049341C mov [esp+0x28], eax
    c.eax = R32(c.esp + 0x34u);  // 00493420 mov eax, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 00493424 add esp, 0x04
    if (c.ebx < c.eax) {  // 00493429 jnb 0x00493434
        c.ecx = R32(c.esp + 0x28u);  // 0049342B mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 0049342F lea eax, [edi+ecx*1]
        goto loc_00493448;  // 00493432 jmp 0x00493448
    }
    c.edx = c.esi + 0x3u;  // 00493434 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00493437 push edx
    Push(c, c.esi);  // 00493438 push esi
    c.ecx = c.esp + 0x30u;  // 00493439 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00493442);  // 0049343D call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 00493442 mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 00493446 add eax, edi
loc_00493448:
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00493448 fild [esp+0x24]
    c.eax = R32(c.eax);  // 0049344C mov eax, [eax]
    c.ecx = c.esp + 0x34u;  // 0049344E lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00493452 push ecx
    FstpF(c, c.esp + 0x28u);  // 00493453 fstp [esp+0x28]
    c.edx = R32(c.esp + 0x28u);  // 00493457 mov edx, [esp+0x28]
    Push(c, c.edx);  // 0049345B push edx
    Push(c, c.eax);  // 0049345C push eax
    CallAt(c, R32(0x922558u), 0x00493463);  // 0049345D call [0x00922558]
    c.esp = c.esp + 0xCu;  // 00493463 add esp, 0x0C
loc_00493466:
    c.eax = R32(c.esp + 0x30u);  // 00493466 mov eax, [esp+0x30]
    c.esi = c.esi + 1u;  // 0049346A inc esi
    c.edx = 0u;  // 0049346B xor edx, edx
    c.ecx = c.esi - 0x1u;  // 0049346D lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00493470 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00493475 setl dl
    c.ecx = c.edx;  // 00493478 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_004933A0;  // 0049347C jnz 0x004933A0
loc_00493482:
    Push(c, 0x82DDA8u);  // 00493482 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00493487 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00493490);  // 0049348B call 0x0011EB50
    SetLow8(c.ebx, 0x8u);  // 00493490 mov bl, 0x08
    Push(c, 0x7FB200u);  // 00493492 push 0x7FB200
    c.ecx = c.esp + 0x18u;  // 00493497 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0049349B mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011EB50, 0x004934A4);  // 0049349F call 0x0011EB50
    Push(c, c.ebp);  // 004934A4 push ebp
    Push(c, c.ebp);  // 004934A5 push ebp
    c.eax = c.esp + 0x18u;  // 004934A6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004934AA push eax
    c.ecx = c.esp + 0x20u;  // 004934AB lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004934AF push ecx
    W8(c.esp + 0x58u, uint8_t(0x9u));  // 004934B0 mov byte ptr [esp+0x58], 0x09
    CallAt(c, R32(0x9221CCu), 0x004934BB);  // 004934B5 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004934BB add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 004934C1 mov [esp+0x18], eax
    if (ua == ub) {  // 004934C5 jnz 0x004934CB
        W32(c.esp + 0x18u, c.ebp);  // 004934C7 mov [esp+0x18], ebp
    }
    c.esi = R32(0x921D04u);  // 004934CB mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004934D1 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004934D7 add esi, 0x8C8
    if (c.eax <= c.ebp) {  // 004934DF jnbe 0x004934EC
        Push(c, 0x4u);  // 004934E1 push 0x04
        Push(c, 0x1u);  // 004934E3 push 0x01
        c.ecx = c.esi;  // 004934E5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004934EC);  // 004934E7 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004934EC mov esi, [esi]
    c.eax = R32(c.esi);  // 004934EE mov eax, [esi]
    c.edx = c.esp + 0x18u;  // 004934F0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004934F4 push edx
    Push(c, c.eax);  // 004934F5 push eax
    CallAt(c, R32(0x922688u), 0x004934FC);  // 004934F6 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004934FC add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004934FF lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 00493503 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0049350C);  // 00493507 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0049350C lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 00493510 mov byte ptr [esp+0x48], 0x06
    CallAt(c, 0x0011D640, 0x0049351A);  // 00493515 call 0x0011D640
    Push(c, 0x3F000000u);  // 0049351A push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00493524);  // 0049351F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00493524 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00493527 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0049352C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00493535);  // 00493530 call 0x0011EB50
    SetLow8(c.ebx, 0xAu);  // 00493535 mov bl, 0x0A
    Push(c, 0x7FB1E0u);  // 00493537 push 0x7FB1E0
    c.ecx = c.esp + 0x18u;  // 0049353C lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00493540 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011EB50, 0x00493549);  // 00493544 call 0x0011EB50
    Push(c, c.ebp);  // 00493549 push ebp
    Push(c, c.ebp);  // 0049354A push ebp
    c.eax = c.esp + 0x18u;  // 0049354B lea eax, [esp+0x18]
    Push(c, c.eax);  // 0049354F push eax
    c.ecx = c.esp + 0x20u;  // 00493550 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00493554 push ecx
    W8(c.esp + 0x58u, uint8_t(0xBu));  // 00493555 mov byte ptr [esp+0x58], 0x0B
    CallAt(c, R32(0x9221CCu), 0x00493560);  // 0049355A call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00493560 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 00493566 mov [esp+0x18], eax
    if (ua == ub) {  // 0049356A jnz 0x00493570
        W32(c.esp + 0x18u, c.ebp);  // 0049356C mov [esp+0x18], ebp
    }
    c.esi = R32(0x921D04u);  // 00493570 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00493576 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0049357C add esi, 0x8C8
    c.edi = 0x1u;  // 00493582 mov edi, 0x01
    if (c.eax <= c.edi) {  // 00493589 jnbe 0x00493596
        Push(c, 0x5u);  // 0049358B push 0x05
        Push(c, 0x2u);  // 0049358D push 0x02
        c.ecx = c.esi;  // 0049358F mov ecx, esi
        CallAt(c, 0x00015A90, 0x00493596);  // 00493591 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00493596 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 00493598 add eax, 0x04
    c.eax = R32(c.eax);  // 0049359B mov eax, [eax]
    c.edx = c.esp + 0x18u;  // 0049359D lea edx, [esp+0x18]
    Push(c, c.edx);  // 004935A1 push edx
    Push(c, c.eax);  // 004935A2 push eax
    CallAt(c, R32(0x922688u), 0x004935A9);  // 004935A3 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004935A9 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004935AC lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004935B0 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x004935B9);  // 004935B4 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004935B9 lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 004935BD mov byte ptr [esp+0x48], 0x06
    CallAt(c, 0x0011D640, 0x004935C7);  // 004935C2 call 0x0011D640
    Push(c, 0x7FB1C8u);  // 004935C7 push 0x7FB1C8
    c.ecx = c.esp + 0x1Cu;  // 004935CC lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004935D5);  // 004935D0 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004935D5 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004935DA push eax
    Push(c, c.ecx);  // 004935DB push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 004935DC mov [esp+0x2C], esp
    c.esi = c.esp;  // 004935E0 mov esi, esp
    Push(c, c.ebp);  // 004935E2 push ebp
    Push(c, c.ebp);  // 004935E3 push ebp
    Push(c, c.ebp);  // 004935E4 push ebp
    c.eax = c.esp + 0x2Cu;  // 004935E5 lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004935E9 push 0xD786B4C
    Push(c, c.eax);  // 004935EE push eax
    W8(c.esp + 0x64u, uint8_t(0xCu));  // 004935EF mov byte ptr [esp+0x64], 0x0C
    CallAt(c, R32(0x9221C4u), 0x004935FA);  // 004935F4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004935FA add esp, 0x14
    W32(c.esi, c.eax);  // 004935FD mov [esi], eax
    CallAt(c, 0x0011E570, 0x00493604);  // 004935FF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00493604 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00493607 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 0049360B mov byte ptr [esp+0x48], 0x06
    CallAt(c, 0x0011D640, 0x00493615);  // 00493610 call 0x0011D640
    Push(c, c.ecx);  // 00493615 push ecx
    W32(c.esp + 0x28u, c.esp);  // 00493616 mov [esp+0x28], esp
    c.eax = c.esp;  // 0049361A mov eax, esp
    Push(c, c.ecx);  // 0049361C push ecx
    c.ecx = c.esp;  // 0049361D mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0049361F mov [esp+0x2C], esp
    Push(c, 0x7F8CB8u);  // 00493623 push 0x7F8CB8
    W8(c.eax, uint8_t(0x0u));  // 00493628 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x00493630);  // 0049362B call 0x0011EB50
    CallAt(c, 0x0015ABE0, 0x00493635);  // 00493630 call 0x0015ABE0
    Push(c, 0x3E4CCCCDu);  // 00493635 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0049363F);  // 0049363A call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 0049363F add esp, 0x08
    W32(c.esp + 0x28u, c.esp);  // 00493642 mov [esp+0x28], esp
    c.eax = c.esp;  // 00493646 mov eax, esp
    Push(c, c.ecx);  // 00493648 push ecx
    c.ecx = c.esp;  // 00493649 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0049364B mov [esp+0x2C], esp
    Push(c, 0x7F8CB8u);  // 0049364F push 0x7F8CB8
    W8(c.eax, uint8_t(0x1u));  // 00493654 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0049365C);  // 00493657 call 0x0011EB50
    CallAt(c, 0x00136990, 0x00493661);  // 0049365C call 0x00136990
    c.esp = c.esp + 0x8u;  // 00493661 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00493664 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00493669 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00493672);  // 0049366D call 0x0011EB50
    SetLow8(c.ebx, 0xDu);  // 00493672 mov bl, 0x0D
    Push(c, 0x7FB1A8u);  // 00493674 push 0x7FB1A8
    c.ecx = c.esp + 0x18u;  // 00493679 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0049367D mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011EB50, 0x00493686);  // 00493681 call 0x0011EB50
    Push(c, c.ebp);  // 00493686 push ebp
    Push(c, c.ebp);  // 00493687 push ebp
    c.ecx = c.esp + 0x18u;  // 00493688 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0049368C push ecx
    c.edx = c.esp + 0x20u;  // 0049368D lea edx, [esp+0x20]
    Push(c, c.edx);  // 00493691 push edx
    W8(c.esp + 0x58u, uint8_t(0xEu));  // 00493692 mov byte ptr [esp+0x58], 0x0E
    CallAt(c, R32(0x9221CCu), 0x0049369D);  // 00493697 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0049369D add esp, 0x10
    W32(c.esp + 0x18u, c.eax);  // 004936A0 mov [esp+0x18], eax
    if (c.eax == 0xFFFFFFFFu) {  // 004936A7 jnz 0x004936AD
        W32(c.esp + 0x18u, c.ebp);  // 004936A9 mov [esp+0x18], ebp
    }
    c.esi = R32(0x921D04u);  // 004936AD mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004936B3 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004936B9 add esi, 0x8C8
    if (c.eax <= c.ebp) {  // 004936C1 jnbe 0x004936CD
        Push(c, 0x4u);  // 004936C3 push 0x04
        Push(c, c.edi);  // 004936C5 push edi
        c.ecx = c.esi;  // 004936C6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004936CD);  // 004936C8 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004936CD mov esi, [esi]
    c.eax = R32(c.esi);  // 004936CF mov eax, [esi]
    c.ecx = c.esp + 0x18u;  // 004936D1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004936D5 push ecx
    Push(c, c.eax);  // 004936D6 push eax
    CallAt(c, R32(0x922688u), 0x004936DD);  // 004936D7 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004936DD add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004936E0 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004936E4 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x004936ED);  // 004936E8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004936ED lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 004936F1 mov byte ptr [esp+0x48], 0x06
    CallAt(c, 0x0011D640, 0x004936FB);  // 004936F6 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004936FB push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 00493700 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00493709);  // 00493704 call 0x0011EB50
    SetLow8(c.ebx, 0xFu);  // 00493709 mov bl, 0x0F
    Push(c, 0x7FB188u);  // 0049370B push 0x7FB188
    c.ecx = c.esp + 0x24u;  // 00493710 lea ecx, [esp+0x24]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00493714 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011EB50, 0x0049371D);  // 00493718 call 0x0011EB50
    Push(c, c.ebp);  // 0049371D push ebp
    Push(c, c.ebp);  // 0049371E push ebp
    c.edx = c.esp + 0x2Cu;  // 0049371F lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00493723 push edx
    c.eax = c.esp + 0x2Cu;  // 00493724 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00493728 push eax
    W8(c.esp + 0x58u, uint8_t(0x10u));  // 00493729 mov byte ptr [esp+0x58], 0x10
    CallAt(c, R32(0x9221CCu), 0x00493734);  // 0049372E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00493734 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 0049373A mov [esp+0x1C], eax
    if (ua == ub) {  // 0049373E jnz 0x00493744
        W32(c.esp + 0x1Cu, c.ebp);  // 00493740 mov [esp+0x1C], ebp
    }
    c.esi = R32(0x921D04u);  // 00493744 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 0049374A mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00493750 add esi, 0x8C8
    if (c.eax <= c.edi) {  // 00493758 jnbe 0x00493765
        Push(c, 0x5u);  // 0049375A push 0x05
        Push(c, 0x2u);  // 0049375C push 0x02
        c.ecx = c.esi;  // 0049375E mov ecx, esi
        CallAt(c, 0x00015A90, 0x00493765);  // 00493760 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00493765 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 00493767 add eax, 0x04
    c.eax = R32(c.eax);  // 0049376A mov eax, [eax]
    c.ecx = c.esp + 0x1Cu;  // 0049376C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00493770 push ecx
    Push(c, c.eax);  // 00493771 push eax
    CallAt(c, R32(0x922688u), 0x00493778);  // 00493772 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00493778 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0049377B lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0049377F mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x00493788);  // 00493783 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00493788 lea ecx, [esp+0x24]
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 0049378C mov byte ptr [esp+0x48], 0x06
    CallAt(c, 0x0011D640, 0x00493796);  // 00493791 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 00493796 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 0049379C mov dword ptr [esp+0x48], 0xFFFFFFFF
    if (ua != ub) {  // 004937A4 jz 0x004937AF
        Push(c, c.eax);  // 004937A6 push eax
        CallAt(c, 0x002F5E10, 0x004937AC);  // 004937A7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004937AC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x40u);  // 004937AF mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 004937B3 pop edi
    c.esi = Pop(c);  // 004937B4 pop esi
    c.ebp = Pop(c);  // 004937B5 pop ebp
    W32(c.fs_base, c.ecx);  // 004937B6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004937BD pop ebx
    c.esp = c.esp + 0x3Cu;  // 004937BE add esp, 0x3C
    return Ret(c);  // 004937C1 ret
}

// BroLvl_oran_Event3Barracks_WaitTillLoop_4938C0 (004938C0): the texts targetname, node_event3_barrack_0, door_barracks_0, barracks_kick_0, ORA_E03L08_BLO_CoverMe, trigger_event3_enter_barracks, ORA_E03L07_KEL_StayDownWa, node_event3_barrack_1, ORA_E03L10_BLO_HawkAndVic, node_event3_outside_1, event3_barracks_guy, ORA_E03L20_BLO_GoodShot, event3_blocker, node_event3_office_second_, node_event3_office_, ORA_E03L19_KEL_WaitUp; calls ScriptString_FromText, DynArray_Resize, Scr_StartThread_ent_i_f_f_i_i_i_ORAN, ScriptString_Release, BroLvl_oran_SpawnFourField602384D4, Scr_WaitTill, BroLvl_oran_Call, BroLvl_oran_Call_474FA0, Scr_Wait, BroLvl_oran_GetEntArray_DynArray_Resize, ScrString_AppendInt; the script interface's 0x9221CC, 0x9221C4, 0x922928, 0x92216C, 0x9221A4, 0x922688, 0x922540; a loop; an SEH frame
void BroLvl_oran_Event3Barracks_WaitTillLoop_4938C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004938C0 push 0xFFFFFFFF
    Push(c, 0x341C87u);  // 004938C2 push 0x341C87
    c.eax = R32(c.fs_base);  // 004938C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004938CD push eax
    W32(c.fs_base, c.esp);  // 004938CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 004938D5 sub esp, 0x30
    Push(c, c.ebx);  // 004938D8 push ebx
    Push(c, c.ebp);  // 004938D9 push ebp
    Push(c, c.esi);  // 004938DA push esi
    Push(c, c.edi);  // 004938DB push edi
    Push(c, 0x82DDA8u);  // 004938DC push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 004938E1 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004938EA);  // 004938E5 call 0x0011EB50
    Push(c, 0x7FB3F0u);  // 004938EA push 0x7FB3F0
    c.ecx = c.esp + 0x20u;  // 004938EF lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, 0x0u);  // 004938F3 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011EB50, 0x00493900);  // 004938FB call 0x0011EB50
    c.ebx = 0x1u;  // 00493900 mov ebx, 0x01
    Push(c, 0x7FB3E0u);  // 00493905 push 0x7FB3E0
    c.ecx = c.esp + 0x1Cu;  // 0049390A lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0049390E mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011EB50, 0x00493917);  // 00493912 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 00493917 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0049391C lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 00493920 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011EB50, 0x0049392A);  // 00493925 call 0x0011EB50
    Push(c, 0x7FB3D0u);  // 0049392A push 0x7FB3D0
    c.ecx = c.esp + 0x14u;  // 0049392F lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 00493933 mov byte ptr [esp+0x4C], 0x03
    CallAt(c, 0x0011EB50, 0x0049393D);  // 00493938 call 0x0011EB50
    Push(c, 0x0u);  // 0049393D push 0x00
    Push(c, 0x0u);  // 0049393F push 0x00
    c.eax = c.esp + 0x28u;  // 00493941 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00493945 push eax
    c.ecx = c.esp + 0x28u;  // 00493946 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0049394A push ecx
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 0049394B mov byte ptr [esp+0x58], 0x04
    CallAt(c, R32(0x9221CCu), 0x00493956);  // 00493950 call [0x009221CC]
    c.esi = c.eax;  // 00493956 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00493958 add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0049395E jnz 0x00493962
        c.esi = 0u;  // 00493960 xor esi, esi
    }
    c.edx = R32(0x922E84u);  // 00493962 mov edx, [0x00922E84]
    Push(c, 0x0u);  // 00493968 push 0x00
    Push(c, 0x0u);  // 0049396A push 0x00
    Push(c, 0x0u);  // 0049396C push 0x00
    c.eax = c.esp + 0x24u;  // 0049396E lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00493972 push 0xD786B4C
    Push(c, c.eax);  // 00493977 push eax
    W32(c.esp + 0x3Cu, c.edx);  // 00493978 mov [esp+0x3C], edx
    CallAt(c, R32(0x9221C4u), 0x00493982);  // 0049397C call [0x009221C4]
    Push(c, 0x0u);  // 00493982 push 0x00
    Push(c, 0x0u);  // 00493984 push 0x00
    c.ecx = c.esp + 0x30u;  // 00493986 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0049398A push ecx
    c.edx = c.esp + 0x30u;  // 0049398B lea edx, [esp+0x30]
    Push(c, c.edx);  // 0049398F push edx
    W32(c.esp + 0x48u, c.eax);  // 00493990 mov [esp+0x48], eax
    CallAt(c, R32(0x9221CCu), 0x0049399A);  // 00493994 call [0x009221CC]
    c.edi = c.eax;  // 0049399A mov edi, eax
    c.esp = c.esp + 0x24u;  // 0049399C add esp, 0x24
    if (c.edi == 0xFFFFFFFFu) {  // 004939A2 jnz 0x004939A6
        c.edi = 0u;  // 004939A4 xor edi, edi
    }
    c.ebp = R32(0x921D04u);  // 004939A6 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x8D0u);  // 004939AC mov eax, [ebp+0x8D0]
    c.ebp = c.ebp + 0x8C8u;  // 004939B2 add ebp, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004939BA jnbe 0x004939C6
        Push(c, 0x4u);  // 004939BC push 0x04
        Push(c, c.ebx);  // 004939BE push ebx
        c.ecx = c.ebp;  // 004939BF mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004939C6);  // 004939C1 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004939C6 mov eax, [ebp]
    LoadSS(c, 0, R32(0x83EDA4u));  // 004939C9 movss xmm0, dword ptr [0x0083EDA4]
    c.eax = R32(c.eax);  // 004939D1 mov eax, [eax]
    c.ecx = c.esp + 0x2Cu;  // 004939D3 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004939D7 push ecx
    c.edx = c.esp + 0x34u;  // 004939D8 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004939DC push edx
    c.ecx = c.esp + 0x30u;  // 004939DD lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004939E1 push ecx
    c.edx = c.esp + 0x40u;  // 004939E2 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004939E6 push edx
    c.ecx = c.esp + 0x34u;  // 004939E7 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004939EB push ecx
    c.edx = c.esp + 0x4Cu;  // 004939EC lea edx, [esp+0x4C]
    Push(c, c.edx);  // 004939F0 push edx
    Push(c, c.ecx);  // 004939F1 push ecx
    c.ecx = c.esp;  // 004939F2 mov ecx, esp
    Push(c, 0x4937D0u);  // 004939F4 push 0x4937D0
    Push(c, 0x0u);  // 004939F9 push 0x00
    Push(c, 0x0u);  // 004939FB push 0x00
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004939FD movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 00493A03 movss xmm0, dword ptr [0x0083EB68]
    Push(c, 0x0u);  // 00493A0B push 0x00
    Push(c, 0x0u);  // 00493A0D push 0x00
    W32(c.esp + 0x5Cu, c.esi);  // 00493A0F mov [esp+0x5C], esi
    W32(c.esp + 0x68u, c.edi);  // 00493A13 mov [esp+0x68], edi
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00493A17 movss [esp+0x64], xmm0
    W32(c.ecx, c.eax);  // 00493A1D mov [ecx], eax
    CallAt(c, 0x004B0540, 0x00493A24);  // 00493A1F call 0x004B0540
    c.esp = c.esp + 0x30u;  // 00493A24 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 00493A27 lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 00493A2B mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011D640, 0x00493A35);  // 00493A30 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00493A35 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 00493A39 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D640, 0x00493A43);  // 00493A3E call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00493A43 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 00493A47 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x00493A50);  // 00493A4B call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00493A50 lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 00493A54 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x00493A5E);  // 00493A59 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00493A5E or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x20u;  // 00493A61 lea ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.ebp);  // 00493A65 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x00493A6E);  // 00493A69 call 0x0011D640
    Push(c, c.ecx);  // 00493A6E push ecx
    c.eax = c.esp;  // 00493A6F mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00493A71 mov [esp+0x3C], esp
    W8(c.eax, uint8_t(0x0u));  // 00493A75 mov byte ptr [eax], 0x00
    CallAt(c, 0x004753A0, 0x00493A7D);  // 00493A78 call 0x004753A0
    c.esi = R32(0x921D04u);  // 00493A7D mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00493A83 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00493A89 add esi, 0x8C8
    c.esp = c.esp + 0x4u;  // 00493A8F add esp, 0x04
    ua = c.eax;
    c.edi = 0x13C3D9F5u;  // 00493A94 mov edi, 0x13C3D9F5
    if (int32_t(ua) == 0) {  // 00493A99 jnbe 0x00493AA5
        Push(c, 0x4u);  // 00493A9B push 0x04
        Push(c, c.ebx);  // 00493A9D push ebx
        c.ecx = c.esi;  // 00493A9E mov ecx, esi
        CallAt(c, 0x00015A90, 0x00493AA5);  // 00493AA0 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00493AA5 mov esi, [esi]
    Push(c, c.edi);  // 00493AA7 push edi
    Push(c, c.ecx);  // 00493AA8 push ecx
    c.ecx = R32(c.esi);  // 00493AA9 mov ecx, [esi]
    c.eax = c.esp;  // 00493AAB mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00493AAD mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 00493AB1 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00493AB8);  // 00493AB3 call 0x0011E570
    c.eax = R32(0x921D04u);  // 00493AB8 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00493ABD add esp, 0x08
    if (c.eax != 0) {  // 00493AC2 jz 0x00493AC9
        c.eax = c.eax + 0x4u;  // 00493AC4 add eax, 0x04
        goto loc_00493ACB;  // 00493AC7 jmp 0x00493ACB
    }
    c.eax = 0u;  // 00493AC9 xor eax, eax
loc_00493ACB:
    c.esi = R32(c.eax);  // 00493ACB mov esi, [eax]
    Push(c, 0xCu);  // 00493ACD push 0x0C
    CallAt(c, R32(0x922928u), 0x00493AD5);  // 00493ACF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00493AD5 add esp, 0x04
    if (c.eax != 0) {  // 00493ADA jz 0x00493AEE
        W32(c.eax, 0x7F5BA0u);  // 00493ADC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x477DB0u);  // 00493AE2 mov dword ptr [eax+0x04], 0x477DB0
        W32(c.eax + 0x8u, c.esi);  // 00493AE9 mov [eax+0x08], esi
        goto loc_00493AF0;  // 00493AEC jmp 0x00493AF0
    }
    c.eax = 0u;  // 00493AEE xor eax, eax
loc_00493AF0:
    Push(c, 0x0u);  // 00493AF0 push 0x00
    Push(c, c.eax);  // 00493AF2 push eax
    Push(c, c.esi);  // 00493AF3 push esi
    Push(c, 0x0u);  // 00493AF4 push 0x00
    Push(c, 0x0u);  // 00493AF6 push 0x00
    Push(c, 0x0u);  // 00493AF8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00493B00);  // 00493AFA call [0x0092216C]
    c.ecx = R32(0x921D04u);  // 00493B00 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 00493B06 add esp, 0x18
    if (c.ecx != 0) {  // 00493B0B jz 0x00493B12
        c.ecx = c.ecx + 0x4u;  // 00493B0D add ecx, 0x04
        goto loc_00493B14;  // 00493B10 jmp 0x00493B14
    }
    c.ecx = 0u;  // 00493B12 xor ecx, ecx
loc_00493B14:
    c.edx = R32(c.ecx);  // 00493B14 mov edx, [ecx]
    c.eax = 0x385EA131u;  // 00493B16 mov eax, 0x385EA131
    Push(c, c.eax);  // 00493B1B push eax
    Push(c, c.ecx);  // 00493B1C push ecx
    c.eax = c.esp;  // 00493B1D mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00493B1F mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 00493B23 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00493B2A);  // 00493B25 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00493B2A add esp, 0x04
    c.ecx = c.esp;  // 00493B2D mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00493B2F mov [esp+0x3C], esp
    Push(c, 0x7FB3B8u);  // 00493B33 push 0x7FB3B8
    CallAt(c, 0x0011EB50, 0x00493B3D);  // 00493B38 call 0x0011EB50
    Push(c, c.ecx);  // 00493B3D push ecx
    c.ecx = R32(0x921D04u);  // 00493B3E mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 00493B44 mov edx, [ecx+0x850]
    c.eax = c.esp;  // 00493B4A mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00493B4C mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 00493B50 mov [eax], edx
    CallAt(c, 0x00470FE0, 0x00493B57);  // 00493B52 call 0x00470FE0
    c.esp = c.esp + 0x8u;  // 00493B57 add esp, 0x08
    Push(c, 0x7FB398u);  // 00493B5A push 0x7FB398
    c.ecx = c.esp + 0x24u;  // 00493B5F lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00493B68);  // 00493B63 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 00493B68 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00493B6D push eax
    Push(c, c.ecx);  // 00493B6E push ecx
    W32(c.esp + 0x40u, c.esp);  // 00493B6F mov [esp+0x40], esp
    c.esi = c.esp;  // 00493B73 mov esi, esp
    Push(c, 0x0u);  // 00493B75 push 0x00
    Push(c, 0x0u);  // 00493B77 push 0x00
    Push(c, 0x0u);  // 00493B79 push 0x00
    c.eax = c.esp + 0x34u;  // 00493B7B lea eax, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 00493B7F push 0xD786B4C
    Push(c, c.eax);  // 00493B84 push eax
    W32(c.esp + 0x64u, 0x5u);  // 00493B85 mov dword ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9221C4u), 0x00493B93);  // 00493B8D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00493B93 add esp, 0x14
    W32(c.esi, c.eax);  // 00493B96 mov [esi], eax
    CallAt(c, 0x0011E570, 0x00493B9D);  // 00493B98 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00493B9D add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00493BA0 lea ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.ebp);  // 00493BA4 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x00493BAD);  // 00493BA8 call 0x0011D640
    c.eax = R32(0x921D04u);  // 00493BAD mov eax, [0x00921D04]
    if (c.eax != 0) {  // 00493BB4 jz 0x00493BBB
        c.eax = c.eax + 0x4u;  // 00493BB6 add eax, 0x04
        goto loc_00493BBD;  // 00493BB9 jmp 0x00493BBD
    }
    c.eax = 0u;  // 00493BBB xor eax, eax
loc_00493BBD:
    c.eax = R32(c.eax);  // 00493BBD mov eax, [eax]
    Push(c, 0x3A9320F0u);  // 00493BBF push 0x3A9320F0
    Push(c, c.eax);  // 00493BC4 push eax
    CallAt(c, R32(0x9221A4u), 0x00493BCB);  // 00493BC5 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 00493BCB add esp, 0x04
    c.ecx = c.esp;  // 00493BCE mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00493BD0 mov [esp+0x3C], esp
    Push(c, 0x7FB37Cu);  // 00493BD4 push 0x7FB37C
    CallAt(c, 0x0011EB50, 0x00493BDE);  // 00493BD9 call 0x0011EB50
    Push(c, c.ecx);  // 00493BDE push ecx
    c.ecx = R32(0x921D04u);  // 00493BDF mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x84Cu);  // 00493BE5 mov edx, [ecx+0x84C]
    c.eax = c.esp;  // 00493BEB mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00493BED mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 00493BF1 mov [eax], edx
    CallAt(c, 0x00474FA0, 0x00493BF8);  // 00493BF3 call 0x00474FA0
    c.esp = c.esp + 0x8u;  // 00493BF8 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00493BFB push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00493C00 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00493C09);  // 00493C04 call 0x0011EB50
    Push(c, 0x7FB364u);  // 00493C09 push 0x7FB364
    c.ecx = c.esp + 0x20u;  // 00493C0E lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, 0x6u);  // 00493C12 mov dword ptr [esp+0x4C], 0x06
    CallAt(c, 0x0011EB50, 0x00493C1F);  // 00493C1A call 0x0011EB50
    Push(c, 0x0u);  // 00493C1F push 0x00
    Push(c, 0x0u);  // 00493C21 push 0x00
    c.eax = c.esp + 0x20u;  // 00493C23 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00493C27 push eax
    c.ecx = c.esp + 0x28u;  // 00493C28 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00493C2C push ecx
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 00493C2D mov byte ptr [esp+0x58], 0x07
    CallAt(c, R32(0x9221CCu), 0x00493C38);  // 00493C32 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00493C38 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x20u, c.eax);  // 00493C3D mov [esp+0x20], eax
    if (ua == ub) {  // 00493C41 jnz 0x00493C4B
        W32(c.esp + 0x20u, 0x0u);  // 00493C43 mov dword ptr [esp+0x20], 0x00
    }
    c.esi = R32(0x921D04u);  // 00493C4B mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00493C51 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00493C57 add esi, 0x8C8
    if (c.eax <= 0x3u) {  // 00493C60 jnbe 0x00493C6D
        Push(c, 0x7u);  // 00493C62 push 0x07
        Push(c, 0x4u);  // 00493C64 push 0x04
        c.ecx = c.esi;  // 00493C66 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00493C6D);  // 00493C68 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00493C6D mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 00493C6F add eax, 0x0C
    c.eax = R32(c.eax);  // 00493C72 mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 00493C74 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00493C78 push edx
    Push(c, c.eax);  // 00493C79 push eax
    CallAt(c, R32(0x922688u), 0x00493C80);  // 00493C7A call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00493C80 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00493C83 lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 00493C87 mov byte ptr [esp+0x48], 0x06
    CallAt(c, 0x0011D640, 0x00493C91);  // 00493C8C call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00493C91 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.ebp);  // 00493C95 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x00493C9E);  // 00493C99 call 0x0011D640
    Push(c, c.ecx);  // 00493C9E push ecx
    c.ecx = c.esp;  // 00493C9F mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00493CA1 mov [esp+0x3C], esp
    Push(c, 0x7FB348u);  // 00493CA5 push 0x7FB348
    CallAt(c, 0x0011EB50, 0x00493CAF);  // 00493CAA call 0x0011EB50
    Push(c, c.ecx);  // 00493CAF push ecx
    c.ecx = R32(0x921D04u);  // 00493CB0 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 00493CB6 mov edx, [ecx+0x850]
    c.eax = c.esp;  // 00493CBC mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00493CBE mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 00493CC2 mov [eax], edx
    CallAt(c, 0x00474FA0, 0x00493CC9);  // 00493CC4 call 0x00474FA0
    Push(c, 0x3FC00000u);  // 00493CC9 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00493CD3);  // 00493CCE call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00493CD3 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 00493CD6 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00493CDB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00493CE4);  // 00493CDF call 0x0011EB50
    c.ebx = 0x8u;  // 00493CE4 mov ebx, 0x08
    Push(c, 0x7FB330u);  // 00493CE9 push 0x7FB330
    c.ecx = c.esp + 0x20u;  // 00493CEE lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.ebx);  // 00493CF2 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x00493CFB);  // 00493CF6 call 0x0011EB50
    c.ebp = 0u;  // 00493CFB xor ebp, ebp
    Push(c, c.ebp);  // 00493CFD push ebp
    Push(c, c.ebp);  // 00493CFE push ebp
    c.eax = c.esp + 0x20u;  // 00493CFF lea eax, [esp+0x20]
    Push(c, c.eax);  // 00493D03 push eax
    c.ecx = c.esp + 0x28u;  // 00493D04 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00493D08 push ecx
    W8(c.esp + 0x58u, uint8_t(0x9u));  // 00493D09 mov byte ptr [esp+0x58], 0x09
    CallAt(c, R32(0x9221CCu), 0x00493D14);  // 00493D0E call [0x009221CC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00493D14 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00493D17 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x20u, c.eax);  // 00493D1C mov [esp+0x20], eax
    if (ua == ub) {  // 00493D20 jnz 0x00493D26
        W32(c.esp + 0x20u, c.ebp);  // 00493D22 mov [esp+0x20], ebp
    }
    c.esi = R32(0x921D04u);  // 00493D26 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00493D2C mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00493D32 add esi, 0x8C8
    if (c.eax <= 0x2u) {  // 00493D3B jnbe 0x00493D48
        Push(c, 0x6u);  // 00493D3D push 0x06
        Push(c, 0x3u);  // 00493D3F push 0x03
        c.ecx = c.esi;  // 00493D41 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00493D48);  // 00493D43 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00493D48 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 00493D4A add eax, ebx
    c.eax = R32(c.eax);  // 00493D4C mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 00493D4E lea edx, [esp+0x20]
    Push(c, c.edx);  // 00493D52 push edx
    Push(c, c.eax);  // 00493D53 push eax
    CallAt(c, R32(0x922688u), 0x00493D5A);  // 00493D54 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00493D5A add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00493D5D lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 00493D61 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x00493D6A);  // 00493D65 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00493D6A lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.edi);  // 00493D6E mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x00493D77);  // 00493D72 call 0x0011D640
    c.eax = R32(0x921D04u);  // 00493D77 mov eax, [0x00921D04]
    if (c.eax != c.ebp) {  // 00493D7E jz 0x00493D85
        c.ecx = c.eax + 0x4u;  // 00493D80 lea ecx, [eax+0x04]
        goto loc_00493D87;  // 00493D83 jmp 0x00493D87
    }
    c.ecx = 0u;  // 00493D85 xor ecx, ecx
loc_00493D87:
    c.eax = 0x8FFAD6E7u;  // 00493D87 mov eax, 0x8FFAD6E7
    Push(c, c.eax);  // 00493D8C push eax
    Push(c, c.ecx);  // 00493D8D push ecx
    c.ecx = R32(c.ecx);  // 00493D8E mov ecx, [ecx]
    c.eax = c.esp;  // 00493D90 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00493D92 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 00493D96 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00493D9D);  // 00493D98 call 0x0011E570
    c.eax = R32(0x921D04u);  // 00493D9D mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00493DA2 add esp, 0x08
    if (c.eax != c.ebp) {  // 00493DA7 jz 0x00493DAE
        c.eax = c.eax + 0x4u;  // 00493DA9 add eax, 0x04
        goto loc_00493DB0;  // 00493DAC jmp 0x00493DB0
    }
    c.eax = 0u;  // 00493DAE xor eax, eax
loc_00493DB0:
    c.esi = R32(c.eax);  // 00493DB0 mov esi, [eax]
    Push(c, 0xCu);  // 00493DB2 push 0x0C
    CallAt(c, R32(0x922928u), 0x00493DBA);  // 00493DB4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00493DBA add esp, 0x04
    if (c.eax != c.ebp) {  // 00493DBF jz 0x00493DD3
        W32(c.eax, 0x7F5BA0u);  // 00493DC1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x492510u);  // 00493DC7 mov dword ptr [eax+0x04], 0x492510
        W32(c.eax + 0x8u, c.esi);  // 00493DCE mov [eax+0x08], esi
        goto loc_00493DD5;  // 00493DD1 jmp 0x00493DD5
    }
    c.eax = 0u;  // 00493DD3 xor eax, eax
loc_00493DD5:
    Push(c, c.ebp);  // 00493DD5 push ebp
    Push(c, c.eax);  // 00493DD6 push eax
    Push(c, c.esi);  // 00493DD7 push esi
    Push(c, c.ebp);  // 00493DD8 push ebp
    Push(c, c.ebp);  // 00493DD9 push ebp
    Push(c, c.ebp);  // 00493DDA push ebp
    CallAt(c, R32(0x92216Cu), 0x00493DE1);  // 00493DDB call [0x0092216C]
    c.ecx = R32(0x921D04u);  // 00493DE1 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 00493DE7 add esp, 0x18
    if (c.ecx != c.ebp) {  // 00493DEC jz 0x00493DF3
        c.ecx = c.ecx + 0x4u;  // 00493DEE add ecx, 0x04
        goto loc_00493DF5;  // 00493DF1 jmp 0x00493DF5
    }
    c.ecx = 0u;  // 00493DF3 xor ecx, ecx
loc_00493DF5:
    c.edx = R32(c.ecx);  // 00493DF5 mov edx, [ecx]
    c.eax = 0x155C97FFu;  // 00493DF7 mov eax, 0x155C97FF
    Push(c, c.eax);  // 00493DFC push eax
    Push(c, c.ecx);  // 00493DFD push ecx
    c.eax = c.esp;  // 00493DFE mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00493E00 mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 00493E04 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00493E0B);  // 00493E06 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00493E0B add esp, 0x08
    c.eax = 0xD786B4Cu;  // 00493E0E mov eax, 0xD786B4C
    Push(c, c.eax);  // 00493E13 push eax
    Push(c, c.ecx);  // 00493E14 push ecx
    c.ecx = c.esp;  // 00493E15 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 00493E17 mov [esp+0x40], esp
    Push(c, 0x7FB31Cu);  // 00493E1B push 0x7FB31C
    CallAt(c, 0x0011EB50, 0x00493E25);  // 00493E20 call 0x0011EB50
    CallAt(c, 0x00474830, 0x00493E2A);  // 00493E25 call 0x00474830
    c.esp = c.esp + 0x4u;  // 00493E2A add esp, 0x04
    c.ecx = c.esp;  // 00493E2D mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00493E2F mov [esp+0x3C], esp
    Push(c, 0x7FB304u);  // 00493E33 push 0x7FB304
    CallAt(c, 0x0011EB50, 0x00493E3D);  // 00493E38 call 0x0011EB50
    Push(c, c.ecx);  // 00493E3D push ecx
    c.ecx = R32(0x921D04u);  // 00493E3E mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 00493E44 mov edx, [ecx+0x850]
    c.eax = c.esp;  // 00493E4A mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00493E4C mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 00493E50 mov [eax], edx
    CallAt(c, 0x00470FE0, 0x00493E57);  // 00493E52 call 0x00470FE0
    c.eax = R32(0x921D04u);  // 00493E57 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00493E5C add esp, 0x08
    if (c.eax != c.ebp) {  // 00493E61 jz 0x00493E68
        c.eax = c.eax + 0x4u;  // 00493E63 add eax, 0x04
        goto loc_00493E6A;  // 00493E66 jmp 0x00493E6A
    }
    c.eax = 0u;  // 00493E68 xor eax, eax
loc_00493E6A:
    c.eax = R32(c.eax);  // 00493E6A mov eax, [eax]
    Push(c, 0x6941BA56u);  // 00493E6C push 0x6941BA56
    Push(c, c.eax);  // 00493E71 push eax
    CallAt(c, R32(0x9221A4u), 0x00493E78);  // 00493E72 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00493E78 add esp, 0x08
    Push(c, 0x7FB2F4u);  // 00493E7B push 0x7FB2F4
    c.ecx = c.esp + 0x24u;  // 00493E80 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00493E89);  // 00493E84 call 0x0011EB50
    Push(c, c.ebp);  // 00493E89 push ebp
    Push(c, c.ebp);  // 00493E8A push ebp
    Push(c, c.ebp);  // 00493E8B push ebp
    c.eax = c.esp + 0x2Cu;  // 00493E8C lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 00493E90 push 0xD786B4C
    Push(c, c.eax);  // 00493E95 push eax
    W32(c.esp + 0x5Cu, 0xAu);  // 00493E96 mov dword ptr [esp+0x5C], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00493EA4);  // 00493E9E call [0x009221C4]
    Push(c, c.eax);  // 00493EA4 push eax
    CallAt(c, R32(0x922540u), 0x00493EAB);  // 00493EA5 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00493EAB add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 00493EAE lea ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.edi);  // 00493EB2 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x00493EBB);  // 00493EB6 call 0x0011D640
    c.ecx = R32(0x921D04u);  // 00493EBB mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x8E0u);  // 00493EC1 mov eax, [ecx+0x8E0]
    c.edx = 0u;  // 00493EC7 xor edx, edx
    c.esi = 0u;  // 00493EC9 xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 00493ECD setnle dl
    c.eax = c.edx;  // 00493ED0 mov eax, edx
    if (c.eax == c.ebp) goto loc_00493FA4;  // 00493ED4 jz 0x00493FA4
    c.ebx = 0xBu;  // 00493EDA mov ebx, 0x0B
loc_00493EE0:
    Push(c, 0x82DDA8u);  // 00493EE0 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00493EE5 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00493EEE);  // 00493EE9 call 0x0011EB50
    Push(c, c.esi);  // 00493EEE push esi
    c.eax = c.esp + 0x3Cu;  // 00493EEF lea eax, [esp+0x3C]
    Push(c, 0x7FB2D8u);  // 00493EF3 push 0x7FB2D8
    Push(c, c.eax);  // 00493EF8 push eax
    W32(c.esp + 0x54u, c.ebx);  // 00493EF9 mov [esp+0x54], ebx
    CallAt(c, 0x0011A7D0, 0x00493F02);  // 00493EFD call 0x0011A7D0
    Push(c, 0x0u);  // 00493F02 push 0x00
    Push(c, 0x0u);  // 00493F04 push 0x00
    c.ecx = c.esp + 0x30u;  // 00493F06 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00493F0A push ecx
    Push(c, c.eax);  // 00493F0B push eax
    W8(c.esp + 0x64u, uint8_t(0xCu));  // 00493F0C mov byte ptr [esp+0x64], 0x0C
    CallAt(c, R32(0x9221CCu), 0x00493F17);  // 00493F11 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 00493F17 add esp, 0x1C
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 00493F1D mov [esp+0x20], eax
    if (ua == ub) {  // 00493F21 jnz 0x00493F2B
        W32(c.esp + 0x20u, 0x0u);  // 00493F23 mov dword ptr [esp+0x20], 0x00
    }
    c.edi = R32(0x921D04u);  // 00493F2B mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8E0u);  // 00493F31 mov eax, [edi+0x8E0]
    c.edi = c.edi + 0x8D8u;  // 00493F37 add edi, 0x8D8
    if (c.esi >= c.eax) {  // 00493F3F jb 0x00493F50
        c.eax = c.esi + 0x4u;  // 00493F41 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00493F44 push eax
        c.ecx = c.esi + 0x1u;  // 00493F45 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00493F48 push ecx
        c.ecx = c.edi;  // 00493F49 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00493F50);  // 00493F4B call 0x00015A90
    }
    c.edx = R32(c.edi);  // 00493F50 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00493F52 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00493F55 mov eax, [eax]
    c.ecx = c.esp + 0x20u;  // 00493F57 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00493F5B push ecx
    Push(c, c.eax);  // 00493F5C push eax
    CallAt(c, R32(0x922688u), 0x00493F63);  // 00493F5D call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00493F63 add esp, 0x08
    c.ecx = c.esp + 0x38u;  // 00493F66 lea ecx, [esp+0x38]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 00493F6A mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x00493F73);  // 00493F6E call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00493F73 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00493F77 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00493F84);  // 00493F7F call 0x0011D640
    c.ecx = R32(0x921D04u);  // 00493F84 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x8E0u);  // 00493F8A mov eax, [ecx+0x8E0]
    c.edx = 0u;  // 00493F90 xor edx, edx
    c.esi = c.esi + 1u;  // 00493F92 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00493F95 setl dl
    c.eax = c.edx;  // 00493F98 mov eax, edx
    if (c.eax != 0) goto loc_00493EE0;  // 00493F9C jnz 0x00493EE0
    c.ebp = 0u;  // 00493FA2 xor ebp, ebp
loc_00493FA4:
    c.ecx = R32(c.ecx + 0x8D0u);  // 00493FA4 mov ecx, [ecx+0x8D0]
    c.eax = 0u;  // 00493FAA xor eax, eax
    c.esi = 0u;  // 00493FAC xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00493FB0 setnle al
    if (c.eax == c.ebp) goto loc_004940B2;  // 00493FB5 jz 0x004940B2
    c.ebx = 0xDu;  // 00493FBB mov ebx, 0x0D
loc_00493FC0:
    Push(c, 0x82DDA8u);  // 00493FC0 push 0x82DDA8
    c.ecx = c.esp + 0x2Cu;  // 00493FC5 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00493FCE);  // 00493FC9 call 0x0011EB50
    Push(c, c.esi);  // 00493FCE push esi
    c.eax = c.esp + 0x40u;  // 00493FCF lea eax, [esp+0x40]
    Push(c, 0x7FB2C4u);  // 00493FD3 push 0x7FB2C4
    Push(c, c.eax);  // 00493FD8 push eax
    W32(c.esp + 0x54u, c.ebx);  // 00493FD9 mov [esp+0x54], ebx
    CallAt(c, 0x0011A7D0, 0x00493FE2);  // 00493FDD call 0x0011A7D0
    Push(c, c.ebp);  // 00493FE2 push ebp
    Push(c, c.ebp);  // 00493FE3 push ebp
    c.ecx = c.esp + 0x3Cu;  // 00493FE4 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00493FE8 push ecx
    Push(c, c.eax);  // 00493FE9 push eax
    W8(c.esp + 0x64u, uint8_t(0xEu));  // 00493FEA mov byte ptr [esp+0x64], 0x0E
    CallAt(c, R32(0x9221CCu), 0x00493FF5);  // 00493FEF call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 00493FF5 add esp, 0x1C
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x24u, c.eax);  // 00493FFB mov [esp+0x24], eax
    if (ua == ub) {  // 00493FFF jnz 0x00494005
        W32(c.esp + 0x24u, c.ebp);  // 00494001 mov [esp+0x24], ebp
    }
    c.edi = R32(0x921D04u);  // 00494005 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 0049400B mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 00494011 add edi, 0x8C8
    if (c.esi >= c.eax) {  // 00494019 jb 0x0049402A
        c.eax = c.esi + 0x4u;  // 0049401B lea eax, [esi+0x04]
        Push(c, c.eax);  // 0049401E push eax
        c.ecx = c.esi + 0x1u;  // 0049401F lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00494022 push ecx
        c.ecx = c.edi;  // 00494023 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0049402A);  // 00494025 call 0x00015A90
    }
    c.edx = R32(c.edi);  // 0049402A mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 0049402C lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 0049402F mov eax, [eax]
    c.ecx = c.esp + 0x24u;  // 00494031 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00494035 push ecx
    Push(c, c.eax);  // 00494036 push eax
    CallAt(c, R32(0x922688u), 0x0049403D);  // 00494037 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0049403D add esp, 0x08
    c.ecx = c.esp + 0x3Cu;  // 00494040 lea ecx, [esp+0x3C]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 00494044 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0049404D);  // 00494048 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 0049404D lea ecx, [esp+0x28]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00494051 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049405E);  // 00494059 call 0x0011D640
    Push(c, 0x3F000000u);  // 0049405E push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00494068);  // 00494063 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00494068 add esp, 0x04
    if (c.esi == c.ebp) {  // 0049406D jnz 0x0049409D
        Push(c, c.ecx);  // 0049406F push ecx
        c.ecx = c.esp;  // 00494070 mov ecx, esp
        W32(c.esp + 0x3Cu, c.esp);  // 00494072 mov [esp+0x3C], esp
        Push(c, 0x7FB2ACu);  // 00494076 push 0x7FB2AC
        CallAt(c, 0x0011EB50, 0x00494080);  // 0049407B call 0x0011EB50
        c.edx = R32(0x921D04u);  // 00494080 mov edx, [0x00921D04]
        Push(c, c.ecx);  // 00494086 push ecx
        c.ecx = R32(c.edx + 0x84Cu);  // 00494087 mov ecx, [edx+0x84C]
        c.eax = c.esp;  // 0049408D mov eax, esp
        W32(c.esp + 0x40u, c.esp);  // 0049408F mov [esp+0x40], esp
        W32(c.eax, c.ecx);  // 00494093 mov [eax], ecx
        CallAt(c, 0x00474FA0, 0x0049409A);  // 00494095 call 0x00474FA0
        c.esp = c.esp + 0x8u;  // 0049409A add esp, 0x08
    }
    c.edx = R32(0x921D04u);  // 0049409D mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x8D0u);  // 004940A3 mov eax, [edx+0x8D0]
    c.esi = c.esi + 1u;  // 004940A9 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00493FC0;  // 004940AC jl 0x00493FC0
loc_004940B2:
    c.ecx = R32(c.esp + 0x40u);  // 004940B2 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 004940B6 pop edi
    c.esi = Pop(c);  // 004940B7 pop esi
    c.ebp = Pop(c);  // 004940B8 pop ebp
    W32(c.fs_base, c.ecx);  // 004940B9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004940C0 pop ebx
    c.esp = c.esp + 0x3Cu;  // 004940C1 add esp, 0x3C
    return Ret(c);  // 004940C4 ret
}

// BroLvl_oran_AttachVehicleDrones_RunOn_4A25D0 (004A25D0): the texts driver, script_model, drone_driver, tag_driver, gunner, newton, drone_gunner, tag_gunner, passenger, v_m3a1_halftrack_troop_desert, v_m3a1_halftrack_75mm, drone_passenger, tag_passenger; calls ScriptString_Equals, ScrObj_GetString_B18, ScriptString_Release, ScriptString_FromText, ScriptString_Copy, ScrHandle_GetString2C40, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, ScrField_Slot_55576ED6, ScriptString_Assign, ScrObj_SetString_C44, ScrField_Slot_D91E5C5B, ScriptString_SetText, ScrHandle_GetString2B28, ScrString_AppendInt, ScrField_Slot_E2A39A33, DynArray_PushBack, Scr_CallThread_ent_hash_ORAN_4B09E0; the script interface's 0x922C44, 0x9225F0, 0x9224F4; an SEH frame
void BroLvl_oran_AttachVehicleDrones_RunOn_4A25D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 004A25D0 push 0xFFFFFFFF
    Push(c, 0x342457u);  // 004A25D2 push 0x342457
    c.eax = R32(c.fs_base);  // 004A25D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004A25DD push eax
    W32(c.fs_base, c.esp);  // 004A25DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 004A25E5 sub esp, 0x18
    Push(c, c.ebx);  // 004A25E8 push ebx
    Push(c, c.esi);  // 004A25E9 push esi
    Push(c, c.edi);  // 004A25EA push edi
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 004A25EB movss xmm1, dword ptr [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 004A25F1 movss xmm0, dword ptr [0x00922EB8]
    c.ebx = 0u;  // 004A25F9 xor ebx, ebx
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.xmm[1] = X86Xmm{};  // 004A25FE xorps xmm1, xmm1
    SetHigh8(c.eax, LahfOf(fa, fb));  // 004A2601 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x2Cu, c.ebx);  // 004A2605 mov [esp+0x2C], ebx
    if (EvenParity(ua & ub)) goto loc_004A2653;  // 004A2609 jp 0x004A2653
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 004A260B movss xmm2, dword ptr [esp+0x4C]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 004A2614 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004A2653;  // 004A2618 jp 0x004A2653
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 004A261A movss xmm2, dword ptr [esp+0x50]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 004A2623 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004A2653;  // 004A2627 jp 0x004A2653
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 004A2629 movss [esp+0x18], xmm1
    c.eax = R32(c.esp + 0x18u);  // 004A262F mov eax, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 004A2633 movss [esp+0x1C], xmm1
    c.ecx = R32(c.esp + 0x1Cu);  // 004A2639 mov ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 004A263D movss [esp+0x20], xmm1
    c.edx = R32(c.esp + 0x20u);  // 004A2643 mov edx, [esp+0x20]
    W32(c.esp + 0x48u, c.eax);  // 004A2647 mov [esp+0x48], eax
    W32(c.esp + 0x4Cu, c.ecx);  // 004A264B mov [esp+0x4C], ecx
    W32(c.esp + 0x50u, c.edx);  // 004A264F mov [esp+0x50], edx
loc_004A2653:
    LoadSS(c, 2, R32(c.esp + 0x54u));  // 004A2653 movss xmm2, dword ptr [esp+0x54]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 004A265C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004A26AA;  // 004A2660 jp 0x004A26AA
    LoadSS(c, 2, R32(c.esp + 0x58u));  // 004A2662 movss xmm2, dword ptr [esp+0x58]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 004A266B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004A26AA;  // 004A266F jp 0x004A26AA
    LoadSS(c, 2, R32(c.esp + 0x5Cu));  // 004A2671 movss xmm2, dword ptr [esp+0x5C]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 004A267A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004A26AA;  // 004A267E jp 0x004A26AA
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 004A2680 movss [esp+0x18], xmm1
    c.eax = R32(c.esp + 0x18u);  // 004A2686 mov eax, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 004A268A movss [esp+0x1C], xmm1
    c.ecx = R32(c.esp + 0x1Cu);  // 004A2690 mov ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 004A2694 movss [esp+0x20], xmm1
    c.edx = R32(c.esp + 0x20u);  // 004A269A mov edx, [esp+0x20]
    W32(c.esp + 0x54u, c.eax);  // 004A269E mov [esp+0x54], eax
    W32(c.esp + 0x58u, c.ecx);  // 004A26A2 mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 004A26A6 mov [esp+0x5C], edx
loc_004A26AA:
    c.eax = c.esp + 0x40u;  // 004A26AA lea eax, [esp+0x40]
    Push(c, 0x7FC068u);  // 004A26AE push 0x7FC068
    Push(c, c.eax);  // 004A26B3 push eax
    CallAt(c, 0x0011D7C0, 0x004A26B9);  // 004A26B4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004A26B9 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004A2839;  // 004A26BE jz 0x004A2839
    c.ecx = c.esp + 0x10u;  // 004A26C4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A26C8 push ecx
    c.ecx = c.esp + 0x3Cu;  // 004A26C9 lea ecx, [esp+0x3C]
    CallAt(c, 0x00119D00, 0x004A26D2);  // 004A26CD call 0x00119D00
    Push(c, 0x83AB98u);  // 004A26D2 push 0x83AB98
    Push(c, c.eax);  // 004A26D7 push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 004A26D8 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D7C0, 0x004A26E2);  // 004A26DD call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004A26E2 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A26E5 lea ecx, [esp+0x10]
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 004A26E9 mov byte ptr [esp+0x0F], al
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A26ED mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004A26F6);  // 004A26F1 call 0x0011D640
    if (uint32_t(R8(c.esp + 0xFu)) != (c.ebx & 0xFF)) {  // 004A26FA jz 0x004A2782
        Push(c, 0x7FC058u);  // 004A2700 push 0x7FC058
        c.ecx = c.esp + 0x14u;  // 004A2705 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x004A270E);  // 004A2709 call 0x0011EB50
        Push(c, c.ecx);  // 004A270E push ecx
        c.edx = c.esp + 0x14u;  // 004A270F lea edx, [esp+0x14]
        c.ecx = c.esp;  // 004A2713 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 004A2715 mov [esp+0x18], esp
        Push(c, c.edx);  // 004A2719 push edx
        W8(c.esp + 0x34u, uint8_t(0x2u));  // 004A271A mov byte ptr [esp+0x34], 0x02
        CallAt(c, 0x0011D5E0, 0x004A2724);  // 004A271F call 0x0011D5E0
        c.esi = R32(c.esp + 0x3Cu);  // 004A2724 mov esi, [esp+0x3C]
        Push(c, c.esi);  // 004A2728 push esi
        CallAt(c, R32(0x922C44u), 0x004A272F);  // 004A2729 call [0x00922C44]
        c.esp = c.esp + 0x8u;  // 004A272F add esp, 0x08
        c.ecx = c.esp + 0x10u;  // 004A2732 lea ecx, [esp+0x10]
        W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A2736 mov byte ptr [esp+0x2C], bl
        CallAt(c, 0x0011D640, 0x004A273F);  // 004A273A call 0x0011D640
        c.eax = c.esp + 0x10u;  // 004A273F lea eax, [esp+0x10]
        Push(c, c.eax);  // 004A2743 push eax
        c.ecx = c.esp + 0x3Cu;  // 004A2744 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A170, 0x004A274D);  // 004A2748 call 0x0011A170
        Push(c, c.eax);  // 004A274D push eax
        c.ecx = c.esp + 0x18u;  // 004A274E lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 004A2752 push ecx
        W8(c.esp + 0x34u, uint8_t(0x3u));  // 004A2753 mov byte ptr [esp+0x34], 0x03
        CallAt(c, 0x0011D8B0, 0x004A275D);  // 004A2758 call 0x0011D8B0
        c.ecx = R32(0x921D04u);  // 004A275D mov ecx, [0x00921D04]
        c.esp = c.esp + 0x8u;  // 004A2763 add esp, 0x08
        Push(c, c.eax);  // 004A2766 push eax
        c.ecx = c.ecx + 0x238u;  // 004A2767 add ecx, 0x238
        CallAt(c, 0x00461120, 0x004A2772);  // 004A276D call 0x00461120
        Push(c, c.eax);  // 004A2772 push eax
        Push(c, c.esi);  // 004A2773 push esi
        CallAt(c, R32(0x9225F0u), 0x004A277A);  // 004A2774 call [0x009225F0]
        c.esp = c.esp + 0x8u;  // 004A277A add esp, 0x08
        goto loc_004A2822;  // 004A277D jmp 0x004A2822
    }
    c.edx = R32(0x921D04u);  // 004A2782 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x7F8u);  // 004A2788 mov eax, [edx+0x7F8]
    c.esi = R32(c.esp + 0x38u);  // 004A278E mov esi, [esp+0x38]
    if (c.esi == c.eax) goto loc_004A282F;  // 004A2794 jz 0x004A282F
    if (uint32_t(R8(c.esp + 0x3Cu)) != (c.ebx & 0xFF)) goto loc_004A282F;  // 004A279E jnz 0x004A282F
    c.eax = c.esp + 0x10u;  // 004A27A4 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004A27A8 push eax
    c.ecx = c.esp + 0x3Cu;  // 004A27A9 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011A170, 0x004A27B2);  // 004A27AD call 0x0011A170
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x10u;  // 004A27B4 lea ecx, [esp+0x10]
    W8(c.esp + 0xFu, uint8_t((ua != ub) ? 1u : 0u));  // 004A27B8 setnz byte ptr [esp+0x0F]
    CallAt(c, 0x0011D640, 0x004A27C2);  // 004A27BD call 0x0011D640
    if (uint32_t(R8(c.esp + 0xFu)) != (c.ebx & 0xFF)) {  // 004A27C6 jz 0x004A2801
        c.ecx = c.esp + 0x10u;  // 004A27C8 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004A27CC push ecx
        c.ecx = c.esp + 0x3Cu;  // 004A27CD lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A170, 0x004A27D6);  // 004A27D1 call 0x0011A170
        Push(c, c.eax);  // 004A27D6 push eax
        Push(c, c.ecx);  // 004A27D7 push ecx
        c.eax = c.esp;  // 004A27D8 mov eax, esp
        W8(c.esp + 0x34u, uint8_t(0x4u));  // 004A27DA mov byte ptr [esp+0x34], 0x04
        W32(c.esp + 0x1Cu, c.esp);  // 004A27DF mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 004A27E3 mov [eax], esi
        CallAt(c, 0x00129610, 0x004A27EA);  // 004A27E5 call 0x00129610
        c.esp = c.esp + 0x4u;  // 004A27EA add esp, 0x04
        c.ecx = c.eax;  // 004A27ED mov ecx, eax
        CallAt(c, 0x0011D600, 0x004A27F4);  // 004A27EF call 0x0011D600
        c.ecx = c.esp + 0x10u;  // 004A27F4 lea ecx, [esp+0x10]
        W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A27F8 mov byte ptr [esp+0x2C], bl
        CallAt(c, 0x0011D640, 0x004A2801);  // 004A27FC call 0x0011D640
    }
    Push(c, 0x7FC068u);  // 004A2801 push 0x7FC068
    c.ecx = c.esp + 0x14u;  // 004A2806 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A280F);  // 004A280A call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 004A280F lea edx, [esp+0x10]
    Push(c, c.edx);  // 004A2813 push edx
    c.ecx = c.esp + 0x3Cu;  // 004A2814 lea ecx, [esp+0x3C]
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 004A2818 mov byte ptr [esp+0x30], 0x05
    CallAt(c, 0x0011A140, 0x004A2822);  // 004A281D call 0x0011A140
loc_004A2822:
    c.ecx = c.esp + 0x10u;  // 004A2822 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A2826 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004A282F);  // 004A282A call 0x0011D640
loc_004A282F:
    Push(c, 0x7F5C28u);  // 004A282F push 0x7F5C28
    goto loc_004A29F1;  // 004A2834 jmp 0x004A29F1
loc_004A2839:
    c.eax = c.esp + 0x40u;  // 004A2839 lea eax, [esp+0x40]
    Push(c, 0x7FC050u);  // 004A283D push 0x7FC050
    Push(c, c.eax);  // 004A2842 push eax
    CallAt(c, 0x0011D7C0, 0x004A2848);  // 004A2843 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004A2848 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004A2A0E;  // 004A284D jz 0x004A2A0E
    c.ecx = c.esp + 0x10u;  // 004A2853 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A2857 push ecx
    c.ecx = c.esp + 0x3Cu;  // 004A2858 lea ecx, [esp+0x3C]
    CallAt(c, 0x00119D00, 0x004A2861);  // 004A285C call 0x00119D00
    Push(c, 0x83AB98u);  // 004A2861 push 0x83AB98
    Push(c, c.eax);  // 004A2866 push eax
    W8(c.esp + 0x34u, uint8_t(0x6u));  // 004A2867 mov byte ptr [esp+0x34], 0x06
    CallAt(c, 0x0011D7C0, 0x004A2871);  // 004A286C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004A2871 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A2874 lea ecx, [esp+0x10]
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 004A2878 mov byte ptr [esp+0x0F], al
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A287C mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004A2885);  // 004A2880 call 0x0011D640
    ua = uint32_t(R8(c.esp + 0xFu)); ub = (c.ebx & 0xFF);
    c.esi = R32(c.esp + 0x38u);  // 004A2889 mov esi, [esp+0x38]
    if (ua != ub) {  // 004A288D jz 0x004A2946
        c.edx = c.esp + 0x10u;  // 004A2893 lea edx, [esp+0x10]
        Push(c, c.edx);  // 004A2897 push edx
        c.ecx = c.esp + 0x3Cu;  // 004A2898 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A170, 0x004A28A1);  // 004A289C call 0x0011A170
        Push(c, 0x7FC048u);  // 004A28A1 push 0x7FC048
        Push(c, c.eax);  // 004A28A6 push eax
        W8(c.esp + 0x34u, uint8_t(0x7u));  // 004A28A7 mov byte ptr [esp+0x34], 0x07
        CallAt(c, 0x0011D7C0, 0x004A28B1);  // 004A28AC call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 004A28B1 add esp, 0x08
        SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 004A28B4 neg al
        SetLow8(c.eax, (c.eax & 0xFFu) != 0 ? 0xFFu : 0u);  // 004A28B6 sbb al, al (the carry of the neg: the value was not 0)
        SetLow8(c.eax, (c.eax & 0xFF) + 1u);  // 004A28B8 inc al
        c.ecx = c.esp + 0x10u;  // 004A28BA lea ecx, [esp+0x10]
        W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 004A28BE mov byte ptr [esp+0x0F], al
        W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A28C2 mov byte ptr [esp+0x2C], bl
        CallAt(c, 0x0011D640, 0x004A28CB);  // 004A28C6 call 0x0011D640
        if (uint32_t(R8(c.esp + 0xFu)) == (c.ebx & 0xFF)) goto loc_004A29EC;  // 004A28CF jz 0x004A29EC
        Push(c, 0x7FC038u);  // 004A28D5 push 0x7FC038
        c.ecx = c.esp + 0x14u;  // 004A28DA lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x004A28E3);  // 004A28DE call 0x0011EB50
        c.eax = c.esp + 0x10u;  // 004A28E3 lea eax, [esp+0x10]
        Push(c, c.eax);  // 004A28E7 push eax
        c.ecx = c.esp + 0x3Cu;  // 004A28E8 lea ecx, [esp+0x3C]
        W8(c.esp + 0x30u, uint8_t(0x8u));  // 004A28EC mov byte ptr [esp+0x30], 0x08
        CallAt(c, 0x0011A140, 0x004A28F6);  // 004A28F1 call 0x0011A140
        c.ecx = c.esp + 0x10u;  // 004A28F6 lea ecx, [esp+0x10]
        W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A28FA mov byte ptr [esp+0x2C], bl
        CallAt(c, 0x0011D640, 0x004A2903);  // 004A28FE call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 004A2903 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004A2907 push ecx
        c.ecx = c.esp + 0x3Cu;  // 004A2908 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A170, 0x004A2911);  // 004A290C call 0x0011A170
        Push(c, c.eax);  // 004A2911 push eax
        c.edx = c.esp + 0x18u;  // 004A2912 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004A2916 push edx
        W8(c.esp + 0x34u, uint8_t(0x9u));  // 004A2917 mov byte ptr [esp+0x34], 0x09
        CallAt(c, 0x0011D8B0, 0x004A2921);  // 004A291C call 0x0011D8B0
        c.ecx = R32(0x921D04u);  // 004A2921 mov ecx, [0x00921D04]
        c.esp = c.esp + 0x8u;  // 004A2927 add esp, 0x08
        Push(c, c.eax);  // 004A292A push eax
        c.ecx = c.ecx + 0x238u;  // 004A292B add ecx, 0x238
        CallAt(c, 0x00461120, 0x004A2936);  // 004A2931 call 0x00461120
        Push(c, c.eax);  // 004A2936 push eax
        Push(c, c.esi);  // 004A2937 push esi
        CallAt(c, R32(0x9225F0u), 0x004A293E);  // 004A2938 call [0x009225F0]
        c.esp = c.esp + 0x8u;  // 004A293E add esp, 0x08
        goto loc_004A29DF;  // 004A2941 jmp 0x004A29DF
    }
    c.eax = R32(0x921D04u);  // 004A2946 mov eax, [0x00921D04]
    if (c.esi == R32(c.eax + 0x7F8u)) goto loc_004A29EC;  // 004A2951 jz 0x004A29EC
    if (uint32_t(R8(c.esp + 0x3Cu)) != (c.ebx & 0xFF)) goto loc_004A29EC;  // 004A295B jnz 0x004A29EC
    c.ecx = c.esp + 0x10u;  // 004A2961 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A2965 push ecx
    c.ecx = c.esp + 0x3Cu;  // 004A2966 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011A170, 0x004A296F);  // 004A296A call 0x0011A170
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x10u;  // 004A2971 lea ecx, [esp+0x10]
    W8(c.esp + 0xFu, uint8_t((ua != ub) ? 1u : 0u));  // 004A2975 setnz byte ptr [esp+0x0F]
    CallAt(c, 0x0011D640, 0x004A297F);  // 004A297A call 0x0011D640
    if (uint32_t(R8(c.esp + 0xFu)) != (c.ebx & 0xFF)) {  // 004A2983 jz 0x004A29BE
        c.edx = c.esp + 0x10u;  // 004A2985 lea edx, [esp+0x10]
        Push(c, c.edx);  // 004A2989 push edx
        c.ecx = c.esp + 0x3Cu;  // 004A298A lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A170, 0x004A2993);  // 004A298E call 0x0011A170
        Push(c, c.eax);  // 004A2993 push eax
        Push(c, c.ecx);  // 004A2994 push ecx
        c.eax = c.esp;  // 004A2995 mov eax, esp
        W8(c.esp + 0x34u, uint8_t(0xAu));  // 004A2997 mov byte ptr [esp+0x34], 0x0A
        W32(c.esp + 0x1Cu, c.esp);  // 004A299C mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 004A29A0 mov [eax], esi
        CallAt(c, 0x00129610, 0x004A29A7);  // 004A29A2 call 0x00129610
        c.esp = c.esp + 0x4u;  // 004A29A7 add esp, 0x04
        c.ecx = c.eax;  // 004A29AA mov ecx, eax
        CallAt(c, 0x0011D600, 0x004A29B1);  // 004A29AC call 0x0011D600
        c.ecx = c.esp + 0x10u;  // 004A29B1 lea ecx, [esp+0x10]
        W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A29B5 mov byte ptr [esp+0x2C], bl
        CallAt(c, 0x0011D640, 0x004A29BE);  // 004A29B9 call 0x0011D640
    }
    Push(c, 0x7FC050u);  // 004A29BE push 0x7FC050
    c.ecx = c.esp + 0x14u;  // 004A29C3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A29CC);  // 004A29C7 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 004A29CC lea eax, [esp+0x10]
    Push(c, c.eax);  // 004A29D0 push eax
    c.ecx = c.esp + 0x3Cu;  // 004A29D1 lea ecx, [esp+0x3C]
    W8(c.esp + 0x30u, uint8_t(0xBu));  // 004A29D5 mov byte ptr [esp+0x30], 0x0B
    CallAt(c, 0x0011A140, 0x004A29DF);  // 004A29DA call 0x0011A140
loc_004A29DF:
    c.ecx = c.esp + 0x10u;  // 004A29DF lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A29E3 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004A29EC);  // 004A29E7 call 0x0011D640
loc_004A29EC:
    Push(c, 0x7FA47Cu);  // 004A29EC push 0x7FA47C
loc_004A29F1:
    Push(c, c.ecx);  // 004A29F1 push ecx
    c.eax = c.esp;  // 004A29F2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A29F4 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004A29F8 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x004A29FF);  // 004A29FA call 0x0012CBB0
    c.esp = c.esp + 0x4u;  // 004A29FF add esp, 0x04
    c.ecx = c.eax;  // 004A2A02 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004A2A09);  // 004A2A04 call 0x0011DD20
    goto loc_004A2D71;  // 004A2A09 jmp 0x004A2D71
loc_004A2A0E:
    c.ecx = c.esp + 0x40u;  // 004A2A0E lea ecx, [esp+0x40]
    Push(c, 0x7FB8B4u);  // 004A2A12 push 0x7FB8B4
    Push(c, c.ecx);  // 004A2A17 push ecx
    CallAt(c, 0x0011D7C0, 0x004A2A1D);  // 004A2A18 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004A2A1D add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004A2DDF;  // 004A2A22 jz 0x004A2DDF
    c.edx = c.esp + 0x10u;  // 004A2A28 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004A2A2C push edx
    c.ecx = c.esp + 0x38u;  // 004A2A2D lea ecx, [esp+0x38]
    CallAt(c, 0x00119DE0, 0x004A2A36);  // 004A2A31 call 0x00119DE0
    Push(c, 0x7FA2C4u);  // 004A2A36 push 0x7FA2C4
    Push(c, c.eax);  // 004A2A3B push eax
    W8(c.esp + 0x34u, uint8_t(0xCu));  // 004A2A3C mov byte ptr [esp+0x34], 0x0C
    CallAt(c, 0x0011D7C0, 0x004A2A46);  // 004A2A41 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004A2A46 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A2A49 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A2A4D mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004A2A56);  // 004A2A51 call 0x0011D640
    c.eax = c.esp + 0x10u;  // 004A2A56 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004A2A5A push eax
    c.ecx = c.esp + 0x38u;  // 004A2A5B lea ecx, [esp+0x38]
    CallAt(c, 0x00119DE0, 0x004A2A64);  // 004A2A5F call 0x00119DE0
    Push(c, 0x7FA288u);  // 004A2A64 push 0x7FA288
    Push(c, c.eax);  // 004A2A69 push eax
    W8(c.esp + 0x34u, uint8_t(0xDu));  // 004A2A6A mov byte ptr [esp+0x34], 0x0D
    CallAt(c, 0x0011D7C0, 0x004A2A74);  // 004A2A6F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004A2A74 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A2A77 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A2A7B mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004A2A84);  // 004A2A7F call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004A2A84 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A2A88 push ecx
    c.ecx = c.esp + 0x38u;  // 004A2A89 lea ecx, [esp+0x38]
    CallAt(c, 0x00119DE0, 0x004A2A92);  // 004A2A8D call 0x00119DE0
    Push(c, 0x7FA2C4u);  // 004A2A92 push 0x7FA2C4
    Push(c, c.eax);  // 004A2A97 push eax
    W8(c.esp + 0x34u, uint8_t(0xEu));  // 004A2A98 mov byte ptr [esp+0x34], 0x0E
    CallAt(c, 0x0011D7C0, 0x004A2AA2);  // 004A2A9D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004A2AA2 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A2AA5 lea ecx, [esp+0x10]
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 004A2AA9 mov byte ptr [esp+0x0F], al
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A2AAD mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004A2AB6);  // 004A2AB1 call 0x0011D640
    ua = uint32_t(R8(c.esp + 0xFu)); ub = (c.ebx & 0xFF);
    c.edx = c.esp + 0x10u;  // 004A2ABA lea edx, [esp+0x10]
    Push(c, c.edx);  // 004A2ABE push edx
    if (ua == ub) goto loc_004A2C3C;  // 004A2ABF jz 0x004A2C3C
    c.ecx = c.esp + 0x3Cu;  // 004A2AC5 lea ecx, [esp+0x3C]
    CallAt(c, 0x00119D00, 0x004A2ACE);  // 004A2AC9 call 0x00119D00
    Push(c, 0x83AB98u);  // 004A2ACE push 0x83AB98
    Push(c, c.eax);  // 004A2AD3 push eax
    W8(c.esp + 0x34u, uint8_t(0xFu));  // 004A2AD4 mov byte ptr [esp+0x34], 0x0F
    CallAt(c, 0x0011D7C0, 0x004A2ADE);  // 004A2AD9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004A2ADE add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A2AE1 lea ecx, [esp+0x10]
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 004A2AE5 mov byte ptr [esp+0x0F], al
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A2AE9 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004A2AF2);  // 004A2AED call 0x0011D640
    ua = uint32_t(R8(c.esp + 0xFu)); ub = (c.ebx & 0xFF);
    c.edi = R32(c.esp + 0x44u);  // 004A2AF6 mov edi, [esp+0x44]
    if (ua != ub) {  // 004A2AFA jz 0x004A2B72
        Push(c, c.edi);  // 004A2AFC push edi
        c.eax = c.esp + 0x14u;  // 004A2AFD lea eax, [esp+0x14]
        Push(c, 0x7FC028u);  // 004A2B01 push 0x7FC028
        Push(c, c.eax);  // 004A2B06 push eax
        CallAt(c, 0x0011A7D0, 0x004A2B0C);  // 004A2B07 call 0x0011A7D0
        c.esp = c.esp + 0xCu;  // 004A2B0C add esp, 0x0C
        Push(c, c.eax);  // 004A2B0F push eax
        c.ecx = c.esp + 0x3Cu;  // 004A2B10 lea ecx, [esp+0x3C]
        W8(c.esp + 0x30u, uint8_t(0x10u));  // 004A2B14 mov byte ptr [esp+0x30], 0x10
        CallAt(c, 0x0011A140, 0x004A2B1E);  // 004A2B19 call 0x0011A140
        c.ecx = c.esp + 0x10u;  // 004A2B1E lea ecx, [esp+0x10]
        W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A2B22 mov byte ptr [esp+0x2C], bl
        CallAt(c, 0x0011D640, 0x004A2B2B);  // 004A2B26 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 004A2B2B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004A2B2F push ecx
        c.ecx = c.esp + 0x3Cu;  // 004A2B30 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A170, 0x004A2B39);  // 004A2B34 call 0x0011A170
        Push(c, c.eax);  // 004A2B39 push eax
        c.edx = c.esp + 0x18u;  // 004A2B3A lea edx, [esp+0x18]
        Push(c, c.edx);  // 004A2B3E push edx
        W8(c.esp + 0x34u, uint8_t(0x11u));  // 004A2B3F mov byte ptr [esp+0x34], 0x11
        CallAt(c, 0x0011D8B0, 0x004A2B49);  // 004A2B44 call 0x0011D8B0
        c.ecx = R32(0x921D04u);  // 004A2B49 mov ecx, [0x00921D04]
        c.esp = c.esp + 0x8u;  // 004A2B4F add esp, 0x08
        Push(c, c.eax);  // 004A2B52 push eax
        c.ecx = c.ecx + 0x238u;  // 004A2B53 add ecx, 0x238
        CallAt(c, 0x00461120, 0x004A2B5E);  // 004A2B59 call 0x00461120
        c.esi = R32(c.esp + 0x38u);  // 004A2B5E mov esi, [esp+0x38]
        Push(c, c.eax);  // 004A2B62 push eax
        Push(c, c.esi);  // 004A2B63 push esi
        CallAt(c, R32(0x9225F0u), 0x004A2B6A);  // 004A2B64 call [0x009225F0]
        c.esp = c.esp + 0x8u;  // 004A2B6A add esp, 0x08
        goto loc_004A2C12;  // 004A2B6D jmp 0x004A2C12
    }
    c.eax = R32(0x921D04u);  // 004A2B72 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x7F8u);  // 004A2B77 mov eax, [eax+0x7F8]
    c.esi = R32(c.esp + 0x38u);  // 004A2B7D mov esi, [esp+0x38]
    if (c.esi == c.eax) goto loc_004A2C1F;  // 004A2B83 jz 0x004A2C1F
    if (uint32_t(R8(c.esp + 0x3Cu)) != (c.ebx & 0xFF)) goto loc_004A2C1F;  // 004A2B8D jnz 0x004A2C1F
    c.ecx = c.esp + 0x10u;  // 004A2B93 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A2B97 push ecx
    c.ecx = c.esp + 0x3Cu;  // 004A2B98 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011A170, 0x004A2BA1);  // 004A2B9C call 0x0011A170
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x10u;  // 004A2BA3 lea ecx, [esp+0x10]
    W8(c.esp + 0xFu, uint8_t((ua != ub) ? 1u : 0u));  // 004A2BA7 setnz byte ptr [esp+0x0F]
    CallAt(c, 0x0011D640, 0x004A2BB1);  // 004A2BAC call 0x0011D640
    if (uint32_t(R8(c.esp + 0xFu)) != (c.ebx & 0xFF)) {  // 004A2BB5 jz 0x004A2BF0
        c.edx = c.esp + 0x10u;  // 004A2BB7 lea edx, [esp+0x10]
        Push(c, c.edx);  // 004A2BBB push edx
        c.ecx = c.esp + 0x3Cu;  // 004A2BBC lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A170, 0x004A2BC5);  // 004A2BC0 call 0x0011A170
        Push(c, c.eax);  // 004A2BC5 push eax
        Push(c, c.ecx);  // 004A2BC6 push ecx
        c.eax = c.esp;  // 004A2BC7 mov eax, esp
        W8(c.esp + 0x34u, uint8_t(0x12u));  // 004A2BC9 mov byte ptr [esp+0x34], 0x12
        W32(c.esp + 0x1Cu, c.esp);  // 004A2BCE mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 004A2BD2 mov [eax], esi
        CallAt(c, 0x00129610, 0x004A2BD9);  // 004A2BD4 call 0x00129610
        c.esp = c.esp + 0x4u;  // 004A2BD9 add esp, 0x04
        c.ecx = c.eax;  // 004A2BDC mov ecx, eax
        CallAt(c, 0x0011D600, 0x004A2BE3);  // 004A2BDE call 0x0011D600
        c.ecx = c.esp + 0x10u;  // 004A2BE3 lea ecx, [esp+0x10]
        W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A2BE7 mov byte ptr [esp+0x2C], bl
        CallAt(c, 0x0011D640, 0x004A2BF0);  // 004A2BEB call 0x0011D640
    }
    Push(c, c.edi);  // 004A2BF0 push edi
    c.eax = c.esp + 0x14u;  // 004A2BF1 lea eax, [esp+0x14]
    Push(c, 0x7FB8B4u);  // 004A2BF5 push 0x7FB8B4
    Push(c, c.eax);  // 004A2BFA push eax
    CallAt(c, 0x0011A7D0, 0x004A2C00);  // 004A2BFB call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 004A2C00 add esp, 0x0C
    Push(c, c.eax);  // 004A2C03 push eax
    c.ecx = c.esp + 0x3Cu;  // 004A2C04 lea ecx, [esp+0x3C]
    W8(c.esp + 0x30u, uint8_t(0x13u));  // 004A2C08 mov byte ptr [esp+0x30], 0x13
    CallAt(c, 0x0011A140, 0x004A2C12);  // 004A2C0D call 0x0011A140
loc_004A2C12:
    c.ecx = c.esp + 0x10u;  // 004A2C12 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A2C16 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004A2C1F);  // 004A2C1A call 0x0011D640
loc_004A2C1F:
    Push(c, c.edi);  // 004A2C1F push edi
    c.ecx = c.esp + 0x14u;  // 004A2C20 lea ecx, [esp+0x14]
    Push(c, 0x7F5C18u);  // 004A2C24 push 0x7F5C18
    Push(c, c.ecx);  // 004A2C29 push ecx
    CallAt(c, 0x0011A7D0, 0x004A2C2F);  // 004A2C2A call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 004A2C2F add esp, 0x0C
    W8(c.esp + 0x2Cu, uint8_t(0x14u));  // 004A2C32 mov byte ptr [esp+0x2C], 0x14
    goto loc_004A2D4B;  // 004A2C37 jmp 0x004A2D4B
loc_004A2C3C:
    c.ecx = c.esp + 0x38u;  // 004A2C3C lea ecx, [esp+0x38]
    CallAt(c, 0x00119DE0, 0x004A2C45);  // 004A2C40 call 0x00119DE0
    Push(c, 0x7FA288u);  // 004A2C45 push 0x7FA288
    Push(c, c.eax);  // 004A2C4A push eax
    W8(c.esp + 0x34u, uint8_t(0x15u));  // 004A2C4B mov byte ptr [esp+0x34], 0x15
    CallAt(c, 0x0011D7C0, 0x004A2C55);  // 004A2C50 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004A2C55 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A2C58 lea ecx, [esp+0x10]
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 004A2C5C mov byte ptr [esp+0x0F], al
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A2C60 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004A2C69);  // 004A2C64 call 0x0011D640
    if (uint32_t(R8(c.esp + 0xFu)) == (c.ebx & 0xFF)) goto loc_004A2DDF;  // 004A2C6D jz 0x004A2DDF
    c.eax = c.esp + 0x10u;  // 004A2C73 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004A2C77 push eax
    c.ecx = c.esp + 0x3Cu;  // 004A2C78 lea ecx, [esp+0x3C]
    CallAt(c, 0x00119D00, 0x004A2C81);  // 004A2C7C call 0x00119D00
    Push(c, 0x83AB98u);  // 004A2C81 push 0x83AB98
    Push(c, c.eax);  // 004A2C86 push eax
    W8(c.esp + 0x34u, uint8_t(0x16u));  // 004A2C87 mov byte ptr [esp+0x34], 0x16
    CallAt(c, 0x0011D7C0, 0x004A2C91);  // 004A2C8C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004A2C91 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A2C94 lea ecx, [esp+0x10]
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 004A2C98 mov byte ptr [esp+0x0F], al
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A2C9C mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004A2CA5);  // 004A2CA0 call 0x0011D640
    ua = uint32_t(R8(c.esp + 0xFu)); ub = (c.ebx & 0xFF);
    c.edi = R32(c.esp + 0x44u);  // 004A2CA9 mov edi, [esp+0x44]
    c.esi = R32(c.esp + 0x38u);  // 004A2CAD mov esi, [esp+0x38]
    if (ua != ub) {  // 004A2CB1 jz 0x004A2D30
        c.eax = c.edi + 0x1u;  // 004A2CB3 lea eax, [edi+0x01]
        Push(c, c.eax);  // 004A2CB6 push eax
        c.ecx = c.esp + 0x14u;  // 004A2CB7 lea ecx, [esp+0x14]
        Push(c, 0x7FC028u);  // 004A2CBB push 0x7FC028
        Push(c, c.ecx);  // 004A2CC0 push ecx
        CallAt(c, 0x0011A7D0, 0x004A2CC6);  // 004A2CC1 call 0x0011A7D0
        c.esp = c.esp + 0xCu;  // 004A2CC6 add esp, 0x0C
        Push(c, c.eax);  // 004A2CC9 push eax
        c.ecx = c.esp + 0x3Cu;  // 004A2CCA lea ecx, [esp+0x3C]
        W8(c.esp + 0x30u, uint8_t(0x17u));  // 004A2CCE mov byte ptr [esp+0x30], 0x17
        CallAt(c, 0x0011A140, 0x004A2CD8);  // 004A2CD3 call 0x0011A140
        c.ecx = c.esp + 0x10u;  // 004A2CD8 lea ecx, [esp+0x10]
        W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A2CDC mov byte ptr [esp+0x2C], bl
        CallAt(c, 0x0011D640, 0x004A2CE5);  // 004A2CE0 call 0x0011D640
        c.edx = c.esp + 0x10u;  // 004A2CE5 lea edx, [esp+0x10]
        Push(c, c.edx);  // 004A2CE9 push edx
        c.ecx = c.esp + 0x3Cu;  // 004A2CEA lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A170, 0x004A2CF3);  // 004A2CEE call 0x0011A170
        Push(c, c.eax);  // 004A2CF3 push eax
        c.eax = c.esp + 0x18u;  // 004A2CF4 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004A2CF8 push eax
        W8(c.esp + 0x34u, uint8_t(0x18u));  // 004A2CF9 mov byte ptr [esp+0x34], 0x18
        CallAt(c, 0x0011D8B0, 0x004A2D03);  // 004A2CFE call 0x0011D8B0
        c.ecx = R32(0x921D04u);  // 004A2D03 mov ecx, [0x00921D04]
        c.esp = c.esp + 0x8u;  // 004A2D09 add esp, 0x08
        Push(c, c.eax);  // 004A2D0C push eax
        c.ecx = c.ecx + 0x238u;  // 004A2D0D add ecx, 0x238
        CallAt(c, 0x00461120, 0x004A2D18);  // 004A2D13 call 0x00461120
        Push(c, c.eax);  // 004A2D18 push eax
        Push(c, c.esi);  // 004A2D19 push esi
        CallAt(c, R32(0x9225F0u), 0x004A2D20);  // 004A2D1A call [0x009225F0]
        c.esp = c.esp + 0x8u;  // 004A2D20 add esp, 0x08
        c.ecx = c.esp + 0x10u;  // 004A2D23 lea ecx, [esp+0x10]
        W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A2D27 mov byte ptr [esp+0x2C], bl
        CallAt(c, 0x0011D640, 0x004A2D30);  // 004A2D2B call 0x0011D640
    }
    c.eax = c.edi + 0x2u;  // 004A2D30 lea eax, [edi+0x02]
    Push(c, c.eax);  // 004A2D33 push eax
    c.ecx = c.esp + 0x14u;  // 004A2D34 lea ecx, [esp+0x14]
    Push(c, 0x7F5C18u);  // 004A2D38 push 0x7F5C18
    Push(c, c.ecx);  // 004A2D3D push ecx
    CallAt(c, 0x0011A7D0, 0x004A2D43);  // 004A2D3E call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 004A2D43 add esp, 0x0C
    W8(c.esp + 0x2Cu, uint8_t(0x19u));  // 004A2D46 mov byte ptr [esp+0x2C], 0x19
loc_004A2D4B:
    Push(c, c.eax);  // 004A2D4B push eax
    Push(c, c.ecx);  // 004A2D4C push ecx
    c.eax = c.esp;  // 004A2D4D mov eax, esp
    W32(c.eax, c.esi);  // 004A2D4F mov [eax], esi
    W32(c.esp + 0x1Cu, c.esp);  // 004A2D51 mov [esp+0x1C], esp
    CallAt(c, 0x0012CBB0, 0x004A2D5A);  // 004A2D55 call 0x0012CBB0
    c.ecx = c.eax;  // 004A2D5A mov ecx, eax
    c.esp = c.esp + 0x4u;  // 004A2D5C add esp, 0x04
    CallAt(c, 0x0011D600, 0x004A2D64);  // 004A2D5F call 0x0011D600
    c.ecx = c.esp + 0x10u;  // 004A2D64 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A2D68 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004A2D71);  // 004A2D6C call 0x0011D640
loc_004A2D71:
    c.edi = R32(c.esp + 0x34u);  // 004A2D71 mov edi, [esp+0x34]
    c.edx = c.esp + 0x38u;  // 004A2D75 lea edx, [esp+0x38]
    Push(c, c.edx);  // 004A2D79 push edx
    Push(c, c.ecx);  // 004A2D7A push ecx
    c.eax = c.esp;  // 004A2D7B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A2D7D mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 004A2D81 mov [eax], edi
    CallAt(c, 0x00146C40, 0x004A2D88);  // 004A2D83 call 0x00146C40
    c.esp = c.esp + 0x4u;  // 004A2D88 add esp, 0x04
    c.ecx = c.eax;  // 004A2D8B mov ecx, eax
    CallAt(c, 0x00015B50, 0x004A2D92);  // 004A2D8D call 0x00015B50
    Push(c, c.ecx);  // 004A2D92 push ecx
    c.eax = c.esp;  // 004A2D93 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A2D95 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004A2D99 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x004A2DA0);  // 004A2D9B call 0x0012CBB0
    Push(c, 0x1u);  // 004A2DA0 push 0x01
    c.ecx = c.esp + 0x5Cu;  // 004A2DA2 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 004A2DA6 push ecx
    c.edx = c.esp + 0x54u;  // 004A2DA7 lea edx, [esp+0x54]
    Push(c, c.edx);  // 004A2DAB push edx
    Push(c, c.eax);  // 004A2DAC push eax
    Push(c, c.edi);  // 004A2DAD push edi
    Push(c, c.esi);  // 004A2DAE push esi
    CallAt(c, R32(0x9224F4u), 0x004A2DB5);  // 004A2DAF call [0x009224F4]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x58u)));  // 004A2DB5 mov al, byte ptr [esp+0x58]
    c.esp = c.esp + 0x1Cu;  // 004A2DB9 add esp, 0x1C
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) goto loc_004A2DDF;  // 004A2DBE jnz 0x004A2DDF
    c.eax = c.esp + 0x38u;  // 004A2DC0 lea eax, [esp+0x38]
    Push(c, c.eax);  // 004A2DC4 push eax
    Push(c, c.ecx);  // 004A2DC5 push ecx
    c.eax = c.esp;  // 004A2DC6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A2DC8 mov [esp+0x1C], esp
    Push(c, 0x49DA00u);  // 004A2DCC push 0x49DA00
    Push(c, c.ebx);  // 004A2DD1 push ebx
    Push(c, c.ebx);  // 004A2DD2 push ebx
    Push(c, c.ebx);  // 004A2DD3 push ebx
    Push(c, c.ebx);  // 004A2DD4 push ebx
    W32(c.eax, c.edi);  // 004A2DD5 mov [eax], edi
    CallAt(c, 0x004B09E0, 0x004A2DDC);  // 004A2DD7 call 0x004B09E0
    c.esp = c.esp + 0x1Cu;  // 004A2DDC add esp, 0x1C
loc_004A2DDF:
    c.ecx = c.esp + 0x40u;  // 004A2DDF lea ecx, [esp+0x40]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004A2DE3 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004A2DF0);  // 004A2DEB call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 004A2DF0 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 004A2DF4 pop edi
    c.esi = Pop(c);  // 004A2DF5 pop esi
    W32(c.fs_base, c.ecx);  // 004A2DF6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A2DFD pop ebx
    c.esp = c.esp + 0x24u;  // 004A2DFE add esp, 0x24
    return Ret(c);  // 004A2E01 ret
}

// BroLvl_oran_CheckpointHangars_WaitOnObjectLoop_4A758A (004A758A): a piece of BroLvl_oran_CheckpointHangars (+0x40A); the texts targetname, node_event4_start_, node_hawkins_at_hangers, event3_convoy_tohanger_2_end, convoy2, v_m3a1_halftrack_troop_desert, tag_passenger2, tag_passenger3, event3_convoy_tohanger_3_end, convoy3, oran_zone04, door_armory, event1_axis_group1, event1_axis_group2, event1_panzers, event2_gate_guys, event3_entities; calls ScriptString_FromText, ScrString_AppendInt, DynArray_Resize, ScriptString_Release, BroLvl_oran_SpawnConvoyVehicle, BroLvl_oran_AttachHalftrackCrew, FUN_0047b180, Scr_WaitOnObject, BroLvl_oran_RunOn_47DAC0, ScriptString_FromRep, FUN_004745d0, BroLvl_oran_StartOnce48DFD0; the script interface's 0x9221CC, 0x922688, 0x922928, 0x92216C, 0x9221D0, 0x922AF8, 0x922AF0, 0x922494, 0x9221C4, 0x9227B0; a loop
void BroLvl_oran_CheckpointHangars_WaitOnObjectLoop_4A758A(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 004A758A lea ebx, [ebx]
loc_004A7590:
    Push(c, 0x82DDA8u);  // 004A7590 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004A7595 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004A759E);  // 004A7599 call 0x0011EB50
    Push(c, c.esi);  // 004A759E push esi
    c.edx = c.esp + 0x1Cu;  // 004A759F lea edx, [esp+0x1C]
    Push(c, 0x7FC694u);  // 004A75A3 push 0x7FC694
    Push(c, c.edx);  // 004A75A8 push edx
    W32(c.esp + 0x40u, 0x1u);  // 004A75A9 mov dword ptr [esp+0x40], 0x01
    CallAt(c, 0x0011A7D0, 0x004A75B6);  // 004A75B1 call 0x0011A7D0
    Push(c, c.ebx);  // 004A75B6 push ebx
    Push(c, c.ebx);  // 004A75B7 push ebx
    c.ecx = c.esp + 0x28u;  // 004A75B8 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004A75BC push ecx
    Push(c, c.eax);  // 004A75BD push eax
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 004A75BE mov byte ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221CCu), 0x004A75C9);  // 004A75C3 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 004A75C9 add esp, 0x1C
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 004A75CE mov [esp+0x10], eax
    if (ua == ub) {  // 004A75D2 jnz 0x004A75D8
        W32(c.esp + 0x10u, c.ebx);  // 004A75D4 mov [esp+0x10], ebx
    }
    c.ebp = R32(0x921D04u);  // 004A75D8 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x8D0u);  // 004A75DE mov eax, [ebp+0x8D0]
    c.ebp = c.ebp + 0x8C8u;  // 004A75E4 add ebp, 0x8C8
    if (c.esi >= c.eax) {  // 004A75EC jb 0x004A75FD
        c.eax = c.esi + 0x4u;  // 004A75EE lea eax, [esi+0x04]
        Push(c, c.eax);  // 004A75F1 push eax
        c.ecx = c.esi + 0x1u;  // 004A75F2 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 004A75F5 push ecx
        c.ecx = c.ebp;  // 004A75F6 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004A75FD);  // 004A75F8 call 0x00015A90
    }
    c.edx = R32(c.ebp);  // 004A75FD mov edx, [ebp]
    c.eax = c.edx + c.esi * 4;  // 004A7600 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 004A7603 mov eax, [eax]
    c.ecx = c.esp + 0x10u;  // 004A7605 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A7609 push ecx
    Push(c, c.eax);  // 004A760A push eax
    CallAt(c, R32(0x922688u), 0x004A7611);  // 004A760B call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A7611 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004A7614 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 004A7618 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x004A7622);  // 004A761D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004A7622 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.edi);  // 004A7626 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x004A762F);  // 004A762A call 0x0011D640
    c.edx = R32(0x921D04u);  // 004A762F mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x8D0u);  // 004A7635 mov eax, [edx+0x8D0]
    c.ecx = 0u;  // 004A763B xor ecx, ecx
    c.esi = c.esi + 1u;  // 004A763D inc esi
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004A7640 setl cl
    c.eax = c.ecx;  // 004A7643 mov eax, ecx
    if (c.eax != c.ebx) goto loc_004A7590;  // 004A7647 jnz 0x004A7590
    Push(c, 0x82DDA8u);  // 004A764D push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004A7652 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A765B);  // 004A7656 call 0x0011EB50
    Push(c, 0x7FADF4u);  // 004A765B push 0x7FADF4
    c.ecx = c.esp + 0x14u;  // 004A7660 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, 0x3u);  // 004A7664 mov dword ptr [esp+0x38], 0x03
    CallAt(c, 0x0011EB50, 0x004A7671);  // 004A766C call 0x0011EB50
    Push(c, c.ebx);  // 004A7671 push ebx
    Push(c, c.ebx);  // 004A7672 push ebx
    c.edx = c.esp + 0x20u;  // 004A7673 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004A7677 push edx
    c.eax = c.esp + 0x1Cu;  // 004A7678 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004A767C push eax
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 004A767D mov byte ptr [esp+0x44], 0x04
    CallAt(c, R32(0x9221CCu), 0x004A7688);  // 004A7682 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A7688 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 004A768D mov [esp+0x14], eax
    if (ua == ub) {  // 004A7691 jnz 0x004A7697
        W32(c.esp + 0x14u, c.ebx);  // 004A7693 mov [esp+0x14], ebx
    }
    c.ecx = R32(0x921D04u);  // 004A7697 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x85Cu);  // 004A769D mov eax, [ecx+0x85C]
    c.edx = c.esp + 0x14u;  // 004A76A3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004A76A7 push edx
    Push(c, c.eax);  // 004A76A8 push eax
    CallAt(c, R32(0x922688u), 0x004A76AF);  // 004A76A9 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A76AF add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A76B2 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 004A76B6 mov byte ptr [esp+0x34], 0x03
    CallAt(c, 0x0011D640, 0x004A76C0);  // 004A76BB call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A76C0 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.edi);  // 004A76C4 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x004A76CD);  // 004A76C8 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A76CD mov eax, [0x00921D04]
    if (c.eax != c.ebx) {  // 004A76D4 jz 0x004A76DB
        c.eax = c.eax + 0x4u;  // 004A76D6 add eax, 0x04
        goto loc_004A76DD;  // 004A76D9 jmp 0x004A76DD
    }
    c.eax = 0u;  // 004A76DB xor eax, eax
loc_004A76DD:
    c.esi = R32(c.eax);  // 004A76DD mov esi, [eax]
    Push(c, 0xCu);  // 004A76DF push 0x0C
    CallAt(c, R32(0x922928u), 0x004A76E7);  // 004A76E1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A76E7 add esp, 0x04
    if (c.eax != c.ebx) {  // 004A76EC jz 0x004A7700
        W32(c.eax, 0x7F5BA0u);  // 004A76EE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x473AB0u);  // 004A76F4 mov dword ptr [eax+0x04], 0x473AB0
        W32(c.eax + 0x8u, c.esi);  // 004A76FB mov [eax+0x08], esi
        goto loc_004A7702;  // 004A76FE jmp 0x004A7702
    }
    c.eax = 0u;  // 004A7700 xor eax, eax
loc_004A7702:
    Push(c, c.ebx);  // 004A7702 push ebx
    Push(c, c.eax);  // 004A7703 push eax
    Push(c, c.esi);  // 004A7704 push esi
    Push(c, c.ebx);  // 004A7705 push ebx
    Push(c, c.ebx);  // 004A7706 push ebx
    Push(c, c.ebx);  // 004A7707 push ebx
    CallAt(c, R32(0x92216Cu), 0x004A770E);  // 004A7708 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A770E add esp, 0x18
    Push(c, 0x82DDA8u);  // 004A7711 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004A7716 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004A771F);  // 004A771A call 0x0011EB50
    Push(c, 0x7FC674u);  // 004A771F push 0x7FC674
    c.ecx = c.esp + 0x1Cu;  // 004A7724 lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, 0x5u);  // 004A7728 mov dword ptr [esp+0x38], 0x05
    CallAt(c, 0x0011EB50, 0x004A7735);  // 004A7730 call 0x0011EB50
    Push(c, c.ebx);  // 004A7735 push ebx
    Push(c, c.ebx);  // 004A7736 push ebx
    c.eax = c.esp + 0x1Cu;  // 004A7737 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004A773B push eax
    c.ecx = c.esp + 0x24u;  // 004A773C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004A7740 push ecx
    W8(c.esp + 0x44u, uint8_t(0x6u));  // 004A7741 mov byte ptr [esp+0x44], 0x06
    CallAt(c, R32(0x9221D0u), 0x004A774C);  // 004A7746 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004A774C add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004A774F lea ecx, [esp+0x18]
    c.esi = c.eax;  // 004A7753 mov esi, eax
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 004A7755 mov byte ptr [esp+0x34], 0x05
    CallAt(c, 0x0011D640, 0x004A775F);  // 004A775A call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004A775F lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.edi);  // 004A7763 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x004A776C);  // 004A7767 call 0x0011D640
    Push(c, c.ecx);  // 004A776C push ecx
    c.eax = c.esp;  // 004A776D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A776F mov [esp+0x1C], esp
    c.edx = c.esp + 0x24u;  // 004A7773 lea edx, [esp+0x24]
    Push(c, c.esi);  // 004A7777 push esi
    Push(c, c.edx);  // 004A7778 push edx
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A7779 mov byte ptr [eax], bl
    CallAt(c, R32(0x922AF8u), 0x004A7781);  // 004A777B call [0x00922AF8]
    c.edx = R32(c.eax);  // 004A7781 mov edx, [eax]
    Push(c, c.ecx);  // 004A7783 push ecx
    c.ecx = c.esp;  // 004A7784 mov ecx, esp
    W32(c.ecx, c.edx);  // 004A7786 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 004A7788 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A778B mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 004A778E mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 004A7791 mov [ecx+0x08], eax
    c.ecx = c.esp + 0x30u;  // 004A7794 lea ecx, [esp+0x30]
    Push(c, c.esi);  // 004A7798 push esi
    Push(c, c.ecx);  // 004A7799 push ecx
    CallAt(c, R32(0x922AF0u), 0x004A77A0);  // 004A779A call [0x00922AF0]
    Push(c, c.ecx);  // 004A77A0 push ecx
    c.ecx = R32(c.eax);  // 004A77A1 mov ecx, [eax]
    c.edx = c.esp;  // 004A77A3 mov edx, esp
    W32(c.edx, c.ecx);  // 004A77A5 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004A77A7 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A77AA mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004A77AD push ecx
    W32(c.edx + 0x4u, c.ecx);  // 004A77AE mov [edx+0x04], ecx
    c.ecx = c.esp;  // 004A77B1 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004A77B3 mov [esp+0x38], esp
    Push(c, 0x7FA264u);  // 004A77B7 push 0x7FA264
    W32(c.edx + 0x8u, c.eax);  // 004A77BC mov [edx+0x08], eax
    CallAt(c, 0x0011EB50, 0x004A77C4);  // 004A77BF call 0x0011EB50
    Push(c, c.ecx);  // 004A77C4 push ecx
    c.ecx = c.esp;  // 004A77C5 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004A77C7 mov [esp+0x38], esp
    Push(c, 0x7FA2C4u);  // 004A77CB push 0x7FA2C4
    W32(c.esp + 0x5Cu, 0x7u);  // 004A77D0 mov dword ptr [esp+0x5C], 0x07
    CallAt(c, 0x0011EB50, 0x004A77DD);  // 004A77D8 call 0x0011EB50
    c.ecx = c.esp + 0x34u;  // 004A77DD lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004A77E1 push ecx
    W32(c.esp + 0x5Cu, c.edi);  // 004A77E2 mov [esp+0x5C], edi
    CallAt(c, 0x00489910, 0x004A77EB);  // 004A77E6 call 0x00489910
    c.esi = R32(c.eax);  // 004A77EB mov esi, [eax]
    c.esp = c.esp + 0x24u;  // 004A77ED add esp, 0x24
    W32(c.esp + 0x1Cu, c.esp);  // 004A77F0 mov [esp+0x1C], esp
    c.eax = c.esp;  // 004A77F4 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004A77F6 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 004A77F9 push ecx
    c.eax = c.esp;  // 004A77FA mov eax, esp
    W32(c.eax, 0x5u);  // 004A77FC mov dword ptr [eax], 0x05
    W32(c.esp + 0x20u, c.esp);  // 004A7802 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004A7806 push ecx
    c.eax = c.esp;  // 004A7807 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004A7809 mov [esp+0x24], esp
    W8(c.eax, uint8_t(0x1u));  // 004A780D mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 004A7810 push ecx
    c.eax = c.esp;  // 004A7811 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004A7813 mov [esp+0x28], esp
    Push(c, c.ecx);  // 004A7817 push ecx
    W8(c.eax, uint8_t(0x1u));  // 004A7818 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004A781B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A781D mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 004A7821 mov [eax], esi
    CallAt(c, 0x004A6060, 0x004A7828);  // 004A7823 call 0x004A6060
    c.esp = c.esp + 0x10u;  // 004A7828 add esp, 0x10
    c.ecx = c.esp;  // 004A782B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A782D mov [esp+0x1C], esp
    Push(c, 0x7F5C08u);  // 004A7831 push 0x7F5C08
    CallAt(c, 0x0011EB50, 0x004A783B);  // 004A7836 call 0x0011EB50
    Push(c, c.ecx);  // 004A783B push ecx
    c.eax = c.esp;  // 004A783C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A783E mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004A7842 mov [eax], esi
    CallAt(c, 0x0047B180, 0x004A7849);  // 004A7844 call 0x0047B180
    c.esp = c.esp + 0x4u;  // 004A7849 add esp, 0x04
    c.ecx = c.esp;  // 004A784C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A784E mov [esp+0x1C], esp
    Push(c, 0x7FC094u);  // 004A7852 push 0x7FC094
    CallAt(c, 0x0011EB50, 0x004A785C);  // 004A7857 call 0x0011EB50
    Push(c, c.ecx);  // 004A785C push ecx
    c.eax = c.esp;  // 004A785D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A785F mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004A7863 mov [eax], esi
    CallAt(c, 0x0047B180, 0x004A786A);  // 004A7865 call 0x0047B180
    c.esp = c.esp + 0x8u;  // 004A786A add esp, 0x08
    Push(c, 0x82DDA8u);  // 004A786D push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004A7872 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004A787B);  // 004A7876 call 0x0011EB50
    Push(c, 0x7FC654u);  // 004A787B push 0x7FC654
    c.ecx = c.esp + 0x1Cu;  // 004A7880 lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, 0x8u);  // 004A7884 mov dword ptr [esp+0x38], 0x08
    CallAt(c, 0x0011EB50, 0x004A7891);  // 004A788C call 0x0011EB50
    Push(c, c.ebx);  // 004A7891 push ebx
    Push(c, c.ebx);  // 004A7892 push ebx
    c.edx = c.esp + 0x1Cu;  // 004A7893 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004A7897 push edx
    c.eax = c.esp + 0x24u;  // 004A7898 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004A789C push eax
    W8(c.esp + 0x44u, uint8_t(0x9u));  // 004A789D mov byte ptr [esp+0x44], 0x09
    CallAt(c, R32(0x9221D0u), 0x004A78A8);  // 004A78A2 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004A78A8 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004A78AB lea ecx, [esp+0x18]
    c.esi = c.eax;  // 004A78AF mov esi, eax
    W8(c.esp + 0x34u, uint8_t(0x8u));  // 004A78B1 mov byte ptr [esp+0x34], 0x08
    CallAt(c, 0x0011D640, 0x004A78BB);  // 004A78B6 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004A78BB lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.edi);  // 004A78BF mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x004A78C8);  // 004A78C3 call 0x0011D640
    Push(c, c.ecx);  // 004A78C8 push ecx
    c.eax = c.esp;  // 004A78C9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A78CB mov [esp+0x1C], esp
    c.ecx = c.esp + 0x24u;  // 004A78CF lea ecx, [esp+0x24]
    Push(c, c.esi);  // 004A78D3 push esi
    Push(c, c.ecx);  // 004A78D4 push ecx
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A78D5 mov byte ptr [eax], bl
    CallAt(c, R32(0x922AF8u), 0x004A78DD);  // 004A78D7 call [0x00922AF8]
    Push(c, c.ecx);  // 004A78DD push ecx
    c.ecx = R32(c.eax);  // 004A78DE mov ecx, [eax]
    c.edx = c.esp;  // 004A78E0 mov edx, esp
    W32(c.edx, c.ecx);  // 004A78E2 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004A78E4 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A78E7 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 004A78EA mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 004A78ED mov [edx+0x08], eax
    Push(c, c.esi);  // 004A78F0 push esi
    c.ecx = c.esp + 0x34u;  // 004A78F1 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004A78F5 push ecx
    CallAt(c, R32(0x922AF0u), 0x004A78FC);  // 004A78F6 call [0x00922AF0]
    Push(c, c.ecx);  // 004A78FC push ecx
    c.ecx = R32(c.eax);  // 004A78FD mov ecx, [eax]
    c.edx = c.esp;  // 004A78FF mov edx, esp
    W32(c.edx, c.ecx);  // 004A7901 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004A7903 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A7906 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004A7909 push ecx
    W32(c.edx + 0x4u, c.ecx);  // 004A790A mov [edx+0x04], ecx
    c.ecx = c.esp;  // 004A790D mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004A790F mov [esp+0x38], esp
    Push(c, 0x7FA63Cu);  // 004A7913 push 0x7FA63C
    W32(c.edx + 0x8u, c.eax);  // 004A7918 mov [edx+0x08], eax
    CallAt(c, 0x0011EB50, 0x004A7920);  // 004A791B call 0x0011EB50
    Push(c, c.ecx);  // 004A7920 push ecx
    c.ecx = c.esp;  // 004A7921 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004A7923 mov [esp+0x38], esp
    Push(c, 0x7FA2C4u);  // 004A7927 push 0x7FA2C4
    W32(c.esp + 0x5Cu, 0xAu);  // 004A792C mov dword ptr [esp+0x5C], 0x0A
    CallAt(c, 0x0011EB50, 0x004A7939);  // 004A7934 call 0x0011EB50
    c.ecx = c.esp + 0x34u;  // 004A7939 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004A793D push ecx
    W32(c.esp + 0x5Cu, c.edi);  // 004A793E mov [esp+0x5C], edi
    CallAt(c, 0x00489910, 0x004A7947);  // 004A7942 call 0x00489910
    c.eax = R32(c.eax);  // 004A7947 mov eax, [eax]
    c.esp = c.esp + 0x24u;  // 004A7949 add esp, 0x24
    c.ecx = c.esp;  // 004A794C mov ecx, esp
    W8(c.ecx, uint8_t(0x1u));  // 004A794E mov byte ptr [ecx], 0x01
    W32(c.esp + 0x1Cu, c.esp);  // 004A7951 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 004A7955 push ecx
    c.ecx = c.esp;  // 004A7956 mov ecx, esp
    W32(c.ecx, 0x5u);  // 004A7958 mov dword ptr [ecx], 0x05
    W32(c.esp + 0x20u, c.esp);  // 004A795E mov [esp+0x20], esp
    Push(c, c.ecx);  // 004A7962 push ecx
    c.ecx = c.esp;  // 004A7963 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004A7965 mov [esp+0x24], esp
    Push(c, c.ecx);  // 004A7969 push ecx
    W8(c.ecx, uint8_t(0x1u));  // 004A796A mov byte ptr [ecx], 0x01
    c.ecx = c.esp;  // 004A796D mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004A796F mov [esp+0x28], esp
    Push(c, c.ecx);  // 004A7973 push ecx
    W8(c.ecx, uint8_t(0x1u));  // 004A7974 mov byte ptr [ecx], 0x01
    c.ecx = c.esp;  // 004A7977 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A7979 mov [esp+0x2C], esp
    W32(c.ecx, c.eax);  // 004A797D mov [ecx], eax
    CallAt(c, 0x004A6060, 0x004A7984);  // 004A797F call 0x004A6060
    c.esp = c.esp + 0x14u;  // 004A7984 add esp, 0x14
    Push(c, 0x7F9610u);  // 004A7987 push 0x7F9610
    c.ecx = c.esp + 0x1Cu;  // 004A798C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A7995);  // 004A7990 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 004A7995 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004A7999 push edx
    W32(c.esp + 0x38u, 0xBu);  // 004A799A mov dword ptr [esp+0x38], 0x0B
    CallAt(c, R32(0x922494u), 0x004A79A8);  // 004A79A2 call [0x00922494]
    Push(c, c.eax);  // 004A79A8 push eax
    CallAt(c, 0x0011E780, 0x004A79AE);  // 004A79A9 call 0x0011E780
    c.esp = c.esp + 0x8u;  // 004A79AE add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004A79B1 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.edi);  // 004A79B5 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x004A79BE);  // 004A79B9 call 0x0011D640
    Push(c, 0x7FB98Cu);  // 004A79BE push 0x7FB98C
    c.ecx = c.esp + 0x20u;  // 004A79C3 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004A79CC);  // 004A79C7 call 0x0011EB50
    Push(c, c.ebx);  // 004A79CC push ebx
    Push(c, c.ebx);  // 004A79CD push ebx
    Push(c, c.ebx);  // 004A79CE push ebx
    c.eax = c.esp + 0x28u;  // 004A79CF lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004A79D3 push 0xD786B4C
    Push(c, c.eax);  // 004A79D8 push eax
    W32(c.esp + 0x48u, 0xCu);  // 004A79D9 mov dword ptr [esp+0x48], 0x0C
    CallAt(c, R32(0x9221C4u), 0x004A79E7);  // 004A79E1 call [0x009221C4]
    Push(c, c.ebx);  // 004A79E7 push ebx
    Push(c, c.ebx);  // 004A79E8 push ebx
    Push(c, 0x3DCCCCCDu);  // 004A79E9 push 0x3DCCCCCD
    Push(c, 0x42F00000u);  // 004A79EE push 0x42F00000
    Push(c, c.eax);  // 004A79F3 push eax
    CallAt(c, R32(0x9227B0u), 0x004A79FA);  // 004A79F4 call [0x009227B0]
    c.esp = c.esp + 0x28u;  // 004A79FA add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 004A79FD lea ecx, [esp+0x1C]
    W32(c.esp + 0x34u, c.edi);  // 004A7A01 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x004A7A0A);  // 004A7A05 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A7A0A mov eax, [0x00921D04]
    if (c.eax != c.ebx) {  // 004A7A11 jz 0x004A7A18
        c.esi = c.eax + 0x4u;  // 004A7A13 lea esi, [eax+0x04]
        goto loc_004A7A1A;  // 004A7A16 jmp 0x004A7A1A
    }
    c.esi = 0u;  // 004A7A18 xor esi, esi
loc_004A7A1A:
    Push(c, c.ecx);  // 004A7A1A push ecx
    c.ecx = c.esp;  // 004A7A1B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A7A1D mov [esp+0x1C], esp
    Push(c, 0x7FA45Cu);  // 004A7A21 push 0x7FA45C
    CallAt(c, 0x0011EB50, 0x004A7A2B);  // 004A7A26 call 0x0011EB50
    Push(c, c.ecx);  // 004A7A2B push ecx
    c.ecx = R32(c.esi);  // 004A7A2C mov ecx, [esi]
    c.eax = c.esp;  // 004A7A2E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A7A30 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 004A7A34 mov [eax], ecx
    CallAt(c, 0x0047DAC0, 0x004A7A3B);  // 004A7A36 call 0x0047DAC0
    c.eax = R32(0x921D04u);  // 004A7A3B mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A7A40 add esp, 0x08
    if (c.eax != c.ebx) {  // 004A7A45 jz 0x004A7A4C
        c.esi = c.eax + 0x4u;  // 004A7A47 lea esi, [eax+0x04]
        goto loc_004A7A4E;  // 004A7A4A jmp 0x004A7A4E
    }
    c.esi = 0u;  // 004A7A4C xor esi, esi
loc_004A7A4E:
    Push(c, c.ecx);  // 004A7A4E push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004A7A4F mov [esp+0x1C], esp
    c.eax = c.esp;  // 004A7A53 mov eax, esp
    Push(c, c.ecx);  // 004A7A55 push ecx
    c.ecx = c.esp;  // 004A7A56 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A7A58 mov [esp+0x20], esp
    Push(c, 0x7F8C94u);  // 004A7A5C push 0x7F8C94
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A7A61 mov byte ptr [eax], bl
    CallAt(c, 0x0011EB50, 0x004A7A68);  // 004A7A63 call 0x0011EB50
    Push(c, c.ecx);  // 004A7A68 push ecx
    c.ecx = c.esp;  // 004A7A69 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A7A6B mov [esp+0x20], esp
    Push(c, c.ebx);  // 004A7A6F push ebx
    W32(c.esp + 0x44u, 0xDu);  // 004A7A70 mov dword ptr [esp+0x44], 0x0D
    CallAt(c, 0x0011D5D0, 0x004A7A7D);  // 004A7A78 call 0x0011D5D0
    c.edx = R32(c.esi);  // 004A7A7D mov edx, [esi]
    Push(c, c.ecx);  // 004A7A7F push ecx
    c.eax = c.esp;  // 004A7A80 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004A7A82 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 004A7A86 mov [eax], edx
    W32(c.esp + 0x44u, c.edi);  // 004A7A88 mov [esp+0x44], edi
    CallAt(c, 0x004745D0, 0x004A7A91);  // 004A7A8C call 0x004745D0
    c.eax = R32(0x921D04u);  // 004A7A91 mov eax, [0x00921D04]
    c.esp = c.esp + 0x10u;  // 004A7A96 add esp, 0x10
    if (c.eax != c.ebx) {  // 004A7A9B jz 0x004A7AA2
        c.esi = c.eax + 0x4u;  // 004A7A9D lea esi, [eax+0x04]
        goto loc_004A7AA4;  // 004A7AA0 jmp 0x004A7AA4
    }
    c.esi = 0u;  // 004A7AA2 xor esi, esi
loc_004A7AA4:
    Push(c, c.ecx);  // 004A7AA4 push ecx
    c.ecx = c.esp;  // 004A7AA5 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A7AA7 mov [esp+0x1C], esp
    Push(c, 0x7FA44Cu);  // 004A7AAB push 0x7FA44C
    CallAt(c, 0x0011EB50, 0x004A7AB5);  // 004A7AB0 call 0x0011EB50
    Push(c, c.ecx);  // 004A7AB5 push ecx
    c.ecx = R32(c.esi);  // 004A7AB6 mov ecx, [esi]
    c.eax = c.esp;  // 004A7AB8 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A7ABA mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 004A7ABE mov [eax], ecx
    CallAt(c, 0x0047DAC0, 0x004A7AC5);  // 004A7AC0 call 0x0047DAC0
    c.eax = R32(0x921D04u);  // 004A7AC5 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A7ACA add esp, 0x08
    if (c.eax != c.ebx) {  // 004A7ACF jz 0x004A7AD6
        c.esi = c.eax + 0x4u;  // 004A7AD1 lea esi, [eax+0x04]
        goto loc_004A7AD8;  // 004A7AD4 jmp 0x004A7AD8
    }
    c.esi = 0u;  // 004A7AD6 xor esi, esi
loc_004A7AD8:
    Push(c, c.ecx);  // 004A7AD8 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004A7AD9 mov [esp+0x1C], esp
    c.eax = c.esp;  // 004A7ADD mov eax, esp
    Push(c, c.ecx);  // 004A7ADF push ecx
    c.ecx = c.esp;  // 004A7AE0 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A7AE2 mov [esp+0x20], esp
    Push(c, 0x7FC640u);  // 004A7AE6 push 0x7FC640
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A7AEB mov byte ptr [eax], bl
    CallAt(c, 0x0011EB50, 0x004A7AF2);  // 004A7AED call 0x0011EB50
    Push(c, c.ecx);  // 004A7AF2 push ecx
    c.ecx = c.esp;  // 004A7AF3 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A7AF5 mov [esp+0x20], esp
    Push(c, c.ebx);  // 004A7AF9 push ebx
    W32(c.esp + 0x44u, 0xEu);  // 004A7AFA mov dword ptr [esp+0x44], 0x0E
    CallAt(c, 0x0011D5D0, 0x004A7B07);  // 004A7B02 call 0x0011D5D0
    c.edx = R32(c.esi);  // 004A7B07 mov edx, [esi]
    Push(c, c.ecx);  // 004A7B09 push ecx
    c.eax = c.esp;  // 004A7B0A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004A7B0C mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 004A7B10 mov [eax], edx
    W32(c.esp + 0x44u, c.edi);  // 004A7B12 mov [esp+0x44], edi
    CallAt(c, 0x004745D0, 0x004A7B1B);  // 004A7B16 call 0x004745D0
    c.eax = R32(0x921D04u);  // 004A7B1B mov eax, [0x00921D04]
    c.esp = c.esp + 0x10u;  // 004A7B20 add esp, 0x10
    if (c.eax != c.ebx) {  // 004A7B25 jz 0x004A7B2C
        c.esi = c.eax + 0x4u;  // 004A7B27 lea esi, [eax+0x04]
        goto loc_004A7B2E;  // 004A7B2A jmp 0x004A7B2E
    }
    c.esi = 0u;  // 004A7B2C xor esi, esi
loc_004A7B2E:
    Push(c, c.ecx);  // 004A7B2E push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004A7B2F mov [esp+0x1C], esp
    c.eax = c.esp;  // 004A7B33 mov eax, esp
    Push(c, c.ecx);  // 004A7B35 push ecx
    c.ecx = c.esp;  // 004A7B36 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A7B38 mov [esp+0x20], esp
    Push(c, 0x7FB758u);  // 004A7B3C push 0x7FB758
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A7B41 mov byte ptr [eax], bl
    CallAt(c, 0x0011EB50, 0x004A7B48);  // 004A7B43 call 0x0011EB50
    Push(c, c.ecx);  // 004A7B48 push ecx
    c.ecx = c.esp;  // 004A7B49 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A7B4B mov [esp+0x20], esp
    Push(c, c.ebx);  // 004A7B4F push ebx
    W32(c.esp + 0x44u, 0xFu);  // 004A7B50 mov dword ptr [esp+0x44], 0x0F
    CallAt(c, 0x0011D5D0, 0x004A7B5D);  // 004A7B58 call 0x0011D5D0
    Push(c, c.ecx);  // 004A7B5D push ecx
    c.ecx = R32(c.esi);  // 004A7B5E mov ecx, [esi]
    c.eax = c.esp;  // 004A7B60 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004A7B62 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 004A7B66 mov [eax], ecx
    W32(c.esp + 0x44u, c.edi);  // 004A7B68 mov [esp+0x44], edi
    CallAt(c, 0x004745D0, 0x004A7B71);  // 004A7B6C call 0x004745D0
    c.esp = c.esp + 0x10u;  // 004A7B71 add esp, 0x10
    CallAt(c, 0x0048E590, 0x004A7B79);  // 004A7B74 call 0x0048E590
    c.ecx = R32(c.esp + 0x2Cu);  // 004A7B79 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 004A7B7D pop edi
    c.esi = Pop(c);  // 004A7B7E pop esi
    c.ebp = Pop(c);  // 004A7B7F pop ebp
    W32(c.fs_base, c.ecx);  // 004A7B80 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A7B87 pop ebx
    c.esp = c.esp + 0x28u;  // 004A7B88 add esp, 0x28
    return Ret(c);  // 004A7B8B ret
}

// BroLvl_oran_CheckpointControlTower_WaitOnObjectLoop_4A89F0 (004A89F0): the texts spawner_event5_control, bloomfield, kelly, red_shirt, oran_zone11, oran_zone12, oran_zone09, targetname, node_event5_control_moveup_1_, event4_convoy_leave_hanger_2_end, convoy2, v_m3a1_halftrack_troop_desert_indoor, tag_passenger2, tag_passenger3, event4_convoy_leave_hanger_3_1_end, event5_control; calls ScriptString_FromText, ScriptString_Release, BroLvl_oran_MovePlayerViaScriptOrigin, BroLvl_oran_SpawnSquadMember, DynArray_Resize, ScrField_h6067ece3, Scr_WaitOnObject, Scr_WaitOnObjectNoFlag, ScrString_AppendInt, BroLvl_oran_ResetState, BroLvl_oran_SpawnConvoyVehicle, BroLvl_oran_AttachHalftrackCrew, FUN_0047b180, BroLvl_oran_GetFlakGuns, Scr_GetArgStrings, Scr_Free; the script interface's 0x9221C4, 0x9227FC, 0x922B20, 0x92249C, 0x9224A8, 0x9224A4, 0x922494, 0x9221CC, 0x922688, 0x9221D0, 0x922AF8, 0x922AF0, 0x922928, 0x92216C, 0x922B90, 0x922558, 0x922540, 0x922A14, 0x922A18, 0x922A1C, 0x922A20, 0x9221A4; a loop; an SEH frame
void BroLvl_oran_CheckpointControlTower_WaitOnObjectLoop_4A89F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004A89F0 push 0xFFFFFFFF
    Push(c, 0x342A75u);  // 004A89F2 push 0x342A75
    c.eax = R32(c.fs_base);  // 004A89F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004A89FD push eax
    W32(c.fs_base, c.esp);  // 004A89FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 004A8A05 sub esp, 0x28
    Push(c, c.ebx);  // 004A8A08 push ebx
    Push(c, c.ebp);  // 004A8A09 push ebp
    Push(c, c.esi);  // 004A8A0A push esi
    Push(c, c.edi);  // 004A8A0B push edi
    Push(c, 0x7FC57Cu);  // 004A8A0C push 0x7FC57C
    c.ecx = c.esp + 0x14u;  // 004A8A11 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A8A1A);  // 004A8A15 call 0x0011EB50
    Push(c, 0x0u);  // 004A8A1A push 0x00
    Push(c, 0x0u);  // 004A8A1C push 0x00
    Push(c, 0x0u);  // 004A8A1E push 0x00
    c.eax = c.esp + 0x1Cu;  // 004A8A20 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004A8A24 push 0xD786B4C
    Push(c, c.eax);  // 004A8A29 push eax
    W32(c.esp + 0x54u, 0x0u);  // 004A8A2A mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x9221C4u), 0x004A8A38);  // 004A8A32 call [0x009221C4]
    c.ecx = R32(0x921D04u);  // 004A8A38 mov ecx, [0x00921D04]
    W32(c.ecx + 0x94Cu, c.eax);  // 004A8A3E mov [ecx+0x94C], eax
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004A8A44 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004A8A47 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004A8A4A lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 004A8A4E mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x004A8A57);  // 004A8A52 call 0x0011D640
    LoadSS(c, 0, R32(0x7F895Cu));  // 004A8A57 movss xmm0, dword ptr [0x007F895C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004A8A5F movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x7FC7BCu));  // 004A8A65 movss xmm0, dword ptr [0x007FC7BC]
    c.eax = R32(c.esp + 0x2Cu);  // 004A8A6D mov eax, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 004A8A71 sub esp, 0x0C
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004A8A74 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x7FA928u));  // 004A8A7A movss xmm0, dword ptr [0x007FA928]
    c.ecx = R32(c.esp + 0x3Cu);  // 004A8A82 mov ecx, [esp+0x3C]
    c.edx = c.esp;  // 004A8A86 mov edx, esp
    W32(c.edx, c.eax);  // 004A8A88 mov [edx], eax
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004A8A8A movss [esp+0x40], xmm0
    c.eax = R32(c.esp + 0x40u);  // 004A8A90 mov eax, [esp+0x40]
    W32(c.edx + 0x4u, c.ecx);  // 004A8A94 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 004A8A97 mov [edx+0x08], eax
    CallAt(c, 0x0046A810, 0x004A8A9F);  // 004A8A9A call 0x0046A810
    c.xmm[0] = X86Xmm{};  // 004A8A9F xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 004A8AA2 movss xmm1, dword ptr [0x0083EB60]
    c.ecx = R32(0x921D04u);  // 004A8AAA mov ecx, [0x00921D04]
    c.edx = c.esp + 0x38u;  // 004A8AB0 lea edx, [esp+0x38]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004A8AB4 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 004A8ABA movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004A8AC0 movss [esp+0x40], xmm0
    c.eax = R32(c.ecx + 0x7F8u);  // 004A8AC6 mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 004A8ACC push edx
    Push(c, c.eax);  // 004A8ACD push eax
    CallAt(c, R32(0x9227FCu), 0x004A8AD4);  // 004A8ACE call [0x009227FC]
    LoadSS(c, 0, R32(0x7FC7B8u));  // 004A8AD4 movss xmm0, dword ptr [0x007FC7B8]
    c.esp = c.esp + 0x8u;  // 004A8ADC add esp, 0x08
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004A8ADF movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FC7B4u));  // 004A8AE5 movss xmm0, dword ptr [0x007FC7B4]
    c.ecx = R32(c.esp + 0x38u);  // 004A8AED mov ecx, [esp+0x38]
    c.eax = c.esp;  // 004A8AF1 mov eax, esp
    W32(c.eax, c.ecx);  // 004A8AF3 mov [eax], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004A8AF5 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x7FA928u));  // 004A8AFB movss xmm0, dword ptr [0x007FA928]
    c.edx = R32(c.esp + 0x3Cu);  // 004A8B03 mov edx, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004A8B07 movss [esp+0x40], xmm0
    c.ecx = R32(c.esp + 0x40u);  // 004A8B0D mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 004A8B11 push ecx
    W32(c.eax + 0x4u, c.edx);  // 004A8B12 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 004A8B15 mov [eax+0x08], ecx
    W32(c.esp + 0x2Cu, c.esp);  // 004A8B18 mov [esp+0x2C], esp
    c.eax = c.esp;  // 004A8B1C mov eax, esp
    Push(c, c.ecx);  // 004A8B1E push ecx
    c.ecx = c.esp;  // 004A8B1F mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004A8B21 mov [esp+0x30], esp
    Push(c, 0x7F602Cu);  // 004A8B25 push 0x7F602C
    W8(c.eax, uint8_t(0x0u));  // 004A8B2A mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004A8B32);  // 004A8B2D call 0x0011EB50
    c.edx = c.esp + 0x28u;  // 004A8B32 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004A8B36 push edx
    CallAt(c, 0x004706B0, 0x004A8B3C);  // 004A8B37 call 0x004706B0
    c.esi = R32(0x921D04u);  // 004A8B3C mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004A8B42 add esi, 0x8C8
    c.edi = c.eax;  // 004A8B48 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004A8B4A mov eax, [esi+0x08]
    c.esp = c.esp + 0x18u;  // 004A8B4D add esp, 0x18
    if (int32_t(c.eax) == 0) {  // 004A8B52 jnbe 0x004A8B5F
        Push(c, 0x4u);  // 004A8B54 push 0x04
        Push(c, 0x1u);  // 004A8B56 push 0x01
        c.ecx = c.esi;  // 004A8B58 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A8B5F);  // 004A8B5A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004A8B5F mov eax, [edi]
    LoadSS(c, 0, R32(0x7FC7B0u));  // 004A8B61 movss xmm0, dword ptr [0x007FC7B0]
    c.esi = R32(c.esi);  // 004A8B69 mov esi, [esi]
    c.esp = c.esp - 0xCu;  // 004A8B6B sub esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004A8B6E movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FC7ACu));  // 004A8B74 movss xmm0, dword ptr [0x007FC7AC]
    c.edx = R32(c.esp + 0x38u);  // 004A8B7C mov edx, [esp+0x38]
    c.ecx = c.esp;  // 004A8B80 mov ecx, esp
    W32(c.esi, c.eax);  // 004A8B82 mov [esi], eax
    W32(c.ecx, c.edx);  // 004A8B84 mov [ecx], edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004A8B86 movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 004A8B8C mov eax, [esp+0x3C]
    LoadSS(c, 0, R32(0x83EEB0u));  // 004A8B90 movss xmm0, dword ptr [0x0083EEB0]
    W32(c.ecx + 0x4u, c.eax);  // 004A8B98 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 004A8B9B push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 004A8B9C mov [esp+0x2C], esp
    c.eax = c.esp;  // 004A8BA0 mov eax, esp
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004A8BA2 movss [esp+0x44], xmm0
    c.edx = R32(c.esp + 0x44u);  // 004A8BA8 mov edx, [esp+0x44]
    Push(c, c.ecx);  // 004A8BAC push ecx
    W32(c.ecx + 0x8u, c.edx);  // 004A8BAD mov [ecx+0x08], edx
    c.ecx = c.esp;  // 004A8BB0 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004A8BB2 mov [esp+0x30], esp
    Push(c, 0x7F6024u);  // 004A8BB6 push 0x7F6024
    W8(c.eax, uint8_t(0x0u));  // 004A8BBB mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004A8BC3);  // 004A8BBE call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 004A8BC3 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004A8BC7 push eax
    CallAt(c, 0x004706B0, 0x004A8BCD);  // 004A8BC8 call 0x004706B0
    c.esi = R32(0x921D04u);  // 004A8BCD mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004A8BD3 add esi, 0x8C8
    c.edi = c.eax;  // 004A8BD9 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004A8BDB mov eax, [esi+0x08]
    c.esp = c.esp + 0x18u;  // 004A8BDE add esp, 0x18
    if (c.eax <= 0x1u) {  // 004A8BE4 jnbe 0x004A8BF1
        Push(c, 0x5u);  // 004A8BE6 push 0x05
        Push(c, 0x2u);  // 004A8BE8 push 0x02
        c.ecx = c.esi;  // 004A8BEA mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A8BF1);  // 004A8BEC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A8BF1 mov eax, [esi]
    c.ecx = R32(c.edi);  // 004A8BF3 mov ecx, [edi]
    LoadSS(c, 0, R32(0x7FC7B0u));  // 004A8BF5 movss xmm0, dword ptr [0x007FC7B0]
    c.eax = c.eax + 0x4u;  // 004A8BFD add eax, 0x04
    W32(c.eax, c.ecx);  // 004A8C00 mov [eax], ecx
    c.esp = c.esp - 0xCu;  // 004A8C02 sub esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004A8C05 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FC7A8u));  // 004A8C0B movss xmm0, dword ptr [0x007FC7A8]
    c.eax = R32(c.esp + 0x38u);  // 004A8C13 mov eax, [esp+0x38]
    c.edx = c.esp;  // 004A8C17 mov edx, esp
    W32(c.edx, c.eax);  // 004A8C19 mov [edx], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004A8C1B movss [esp+0x3C], xmm0
    c.ecx = R32(c.esp + 0x3Cu);  // 004A8C21 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(0x83EEB0u));  // 004A8C25 movss xmm0, dword ptr [0x0083EEB0]
    Push(c, c.ecx);  // 004A8C2D push ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004A8C2E movss [esp+0x44], xmm0
    c.eax = R32(c.esp + 0x44u);  // 004A8C34 mov eax, [esp+0x44]
    W32(c.edx + 0x4u, c.ecx);  // 004A8C38 mov [edx+0x04], ecx
    W32(c.esp + 0x2Cu, c.esp);  // 004A8C3B mov [esp+0x2C], esp
    W32(c.edx + 0x8u, c.eax);  // 004A8C3F mov [edx+0x08], eax
    c.eax = c.esp;  // 004A8C42 mov eax, esp
    Push(c, c.ecx);  // 004A8C44 push ecx
    c.ecx = c.esp;  // 004A8C45 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004A8C47 mov [esp+0x30], esp
    Push(c, 0x7F9690u);  // 004A8C4B push 0x7F9690
    W8(c.eax, uint8_t(0x0u));  // 004A8C50 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004A8C58);  // 004A8C53 call 0x0011EB50
    c.ecx = c.esp + 0x28u;  // 004A8C58 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004A8C5C push ecx
    CallAt(c, 0x004706B0, 0x004A8C62);  // 004A8C5D call 0x004706B0
    c.esi = R32(0x921D04u);  // 004A8C62 mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004A8C68 add esi, 0x8C8
    c.edi = c.eax;  // 004A8C6E mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004A8C70 mov eax, [esi+0x08]
    c.esp = c.esp + 0x18u;  // 004A8C73 add esp, 0x18
    ua = c.eax; ub = 0x2u;
    c.ebx = 0x3u;  // 004A8C79 mov ebx, 0x03
    if (ua <= ub) {  // 004A8C7E jnbe 0x004A8C8A
        Push(c, 0x6u);  // 004A8C80 push 0x06
        Push(c, c.ebx);  // 004A8C82 push ebx
        c.ecx = c.esi;  // 004A8C83 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A8C8A);  // 004A8C85 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A8C8A mov esi, [esi]
    LoadSS(c, 0, R32(0x7FC7B0u));  // 004A8C8C movss xmm0, dword ptr [0x007FC7B0]
    c.edx = R32(c.edi);  // 004A8C94 mov edx, [edi]
    c.esp = c.esp - 0xCu;  // 004A8C96 sub esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004A8C99 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FC7A4u));  // 004A8C9F movss xmm0, dword ptr [0x007FC7A4]
    c.ecx = R32(c.esp + 0x38u);  // 004A8CA7 mov ecx, [esp+0x38]
    c.eax = c.esp;  // 004A8CAB mov eax, esp
    W32(c.eax, c.ecx);  // 004A8CAD mov [eax], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004A8CAF movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83EEB0u));  // 004A8CB5 movss xmm0, dword ptr [0x0083EEB0]
    c.esi = c.esi + 0x8u;  // 004A8CBD add esi, 0x08
    W32(c.esi, c.edx);  // 004A8CC0 mov [esi], edx
    c.edx = R32(c.esp + 0x3Cu);  // 004A8CC2 mov edx, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004A8CC6 movss [esp+0x40], xmm0
    c.ecx = R32(c.esp + 0x40u);  // 004A8CCC mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 004A8CD0 push ecx
    W32(c.eax + 0x4u, c.edx);  // 004A8CD1 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 004A8CD4 mov [eax+0x08], ecx
    W32(c.esp + 0x2Cu, c.esp);  // 004A8CD7 mov [esp+0x2C], esp
    c.eax = c.esp;  // 004A8CDB mov eax, esp
    Push(c, c.ecx);  // 004A8CDD push ecx
    c.ecx = c.esp;  // 004A8CDE mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004A8CE0 mov [esp+0x30], esp
    Push(c, 0x7F9690u);  // 004A8CE4 push 0x7F9690
    W8(c.eax, uint8_t(0x0u));  // 004A8CE9 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004A8CF1);  // 004A8CEC call 0x0011EB50
    c.edx = c.esp + 0x28u;  // 004A8CF1 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004A8CF5 push edx
    CallAt(c, 0x004706B0, 0x004A8CFB);  // 004A8CF6 call 0x004706B0
    c.esi = R32(0x921D04u);  // 004A8CFB mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004A8D01 add esi, 0x8C8
    c.edi = c.eax;  // 004A8D07 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004A8D09 mov eax, [esi+0x08]
    c.esp = c.esp + 0x18u;  // 004A8D0C add esp, 0x18
    if (c.eax <= c.ebx) {  // 004A8D11 jnbe 0x004A8D1E
        Push(c, 0x7u);  // 004A8D13 push 0x07
        Push(c, 0x4u);  // 004A8D15 push 0x04
        c.ecx = c.esi;  // 004A8D17 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A8D1E);  // 004A8D19 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A8D1E mov esi, [esi]
    c.eax = R32(c.edi);  // 004A8D20 mov eax, [edi]
    c.esi = c.esi + 0xCu;  // 004A8D22 add esi, 0x0C
    W32(c.esi, c.eax);  // 004A8D25 mov [esi], eax
    c.eax = R32(0x921D04u);  // 004A8D27 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 004A8D2C mov ecx, [eax+0x8D0]
    c.edx = 0u;  // 004A8D32 xor edx, edx
    c.esi = 0u;  // 004A8D34 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 004A8D38 setnle dl
    c.ecx = c.edx;  // 004A8D3B mov ecx, edx
    if (c.ecx == 0) goto loc_004A8D99;  // 004A8D3F jz 0x004A8D99
loc_004A8D41:
    c.edi = c.eax + 0x8C8u;  // 004A8D41 lea edi, [eax+0x8C8]
    if (c.esi < R32(c.edi + 0x8u)) {  // 004A8D4A jnb 0x004A8D53
        c.eax = R32(c.edi);  // 004A8D4C mov eax, [edi]
        c.ecx = c.eax + c.esi * 4;  // 004A8D4E lea ecx, [eax+esi*4]
        goto loc_004A8D67;  // 004A8D51 jmp 0x004A8D67
    }
    c.eax = c.esi + 0x1u;  // 004A8D53 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004A8D56 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004A8D59 push ecx
    Push(c, c.eax);  // 004A8D5A push eax
    c.ecx = c.edi;  // 004A8D5B mov ecx, edi
    CallAt(c, 0x00015A90, 0x004A8D62);  // 004A8D5D call 0x00015A90
    c.edx = R32(c.edi);  // 004A8D62 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 004A8D64 lea ecx, [edx+esi*4]
loc_004A8D67:
    Push(c, c.ecx);  // 004A8D67 push ecx
    c.ecx = R32(c.ecx);  // 004A8D68 mov ecx, [ecx]
    c.eax = c.esp;  // 004A8D6A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A8D6C mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 004A8D70 mov [eax], ecx
    CallAt(c, 0x00191150, 0x004A8D77);  // 004A8D72 call 0x00191150
    W32(c.eax, 0x8u);  // 004A8D77 mov dword ptr [eax], 0x08
    c.eax = R32(0x921D04u);  // 004A8D7D mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 004A8D82 mov ecx, [eax+0x8D0]
    c.esp = c.esp + 0x4u;  // 004A8D88 add esp, 0x04
    c.edx = 0u;  // 004A8D8B xor edx, edx
    c.esi = c.esi + 1u;  // 004A8D8D inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004A8D90 setl dl
    c.ecx = c.edx;  // 004A8D93 mov ecx, edx
    if (c.ecx != 0) goto loc_004A8D41;  // 004A8D97 jnz 0x004A8D41
loc_004A8D99:
    c.eax = R32(c.eax + 0x7F8u);  // 004A8D99 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 004A8D9F push eax
    c.ecx = c.esp + 0x30u;  // 004A8DA0 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004A8DA4 push ecx
    CallAt(c, R32(0x922B20u), 0x004A8DAB);  // 004A8DA5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004A8DAB mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004A8DAD mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A8DB0 mov eax, [eax+0x08]
    Push(c, c.eax);  // 004A8DB3 push eax
    Push(c, c.edx);  // 004A8DB4 push edx
    Push(c, c.ecx);  // 004A8DB5 push ecx
    CallAt(c, R32(0x92249Cu), 0x004A8DBC);  // 004A8DB6 call [0x0092249C]
    Push(c, c.eax);  // 004A8DBC push eax
    CallAt(c, 0x0011E780, 0x004A8DC2);  // 004A8DBD call 0x0011E780
    c.edx = R32(0x921D04u);  // 004A8DC2 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x988u);  // 004A8DC8 mov eax, [edx+0x988]
    Push(c, c.eax);  // 004A8DCE push eax
    CallAt(c, R32(0x9224A8u), 0x004A8DD5);  // 004A8DCF call [0x009224A8]
    c.eax = R32(0x921D04u);  // 004A8DD5 mov eax, [0x00921D04]
    c.esi = R32(c.eax + 0x954u);  // 004A8DDA mov esi, [eax+0x954]
    Push(c, 0x0u);  // 004A8DE0 push 0x00
    Push(c, c.esi);  // 004A8DE2 push esi
    CallAt(c, R32(0x9224A4u), 0x004A8DE9);  // 004A8DE3 call [0x009224A4]
    Push(c, c.esi);  // 004A8DE9 push esi
    CallAt(c, 0x0011E780, 0x004A8DEF);  // 004A8DEA call 0x0011E780
    c.esp = c.esp + 0x28u;  // 004A8DEF add esp, 0x28
    Push(c, 0x7F94F8u);  // 004A8DF2 push 0x7F94F8
    c.ecx = c.esp + 0x14u;  // 004A8DF7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A8E00);  // 004A8DFB call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 004A8E00 lea ecx, [esp+0x10]
    c.esi = 0x1u;  // 004A8E04 mov esi, 0x01
    Push(c, c.ecx);  // 004A8E09 push ecx
    W32(c.esp + 0x44u, c.esi);  // 004A8E0A mov [esp+0x44], esi
    CallAt(c, R32(0x922494u), 0x004A8E14);  // 004A8E0E call [0x00922494]
    Push(c, 0xBF800000u);  // 004A8E14 push 0xBF800000
    Push(c, c.eax);  // 004A8E19 push eax
    CallAt(c, R32(0x9224A4u), 0x004A8E20);  // 004A8E1A call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004A8E20 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004A8E23 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 004A8E27 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x004A8E30);  // 004A8E2B call 0x0011D640
    Push(c, 0x7F94F8u);  // 004A8E30 push 0x7F94F8
    c.ecx = c.esp + 0x14u;  // 004A8E35 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A8E3E);  // 004A8E39 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 004A8E3E lea edx, [esp+0x10]
    Push(c, c.edx);  // 004A8E42 push edx
    W32(c.esp + 0x44u, 0x2u);  // 004A8E43 mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x922494u), 0x004A8E51);  // 004A8E4B call [0x00922494]
    Push(c, c.eax);  // 004A8E51 push eax
    CallAt(c, 0x0011E7C0, 0x004A8E57);  // 004A8E52 call 0x0011E7C0
    c.esp = c.esp + 0x8u;  // 004A8E57 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A8E5A lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 004A8E5E mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x004A8E67);  // 004A8E62 call 0x0011D640
    Push(c, 0x7FAFC8u);  // 004A8E67 push 0x7FAFC8
    c.ecx = c.esp + 0x14u;  // 004A8E6C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A8E75);  // 004A8E70 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 004A8E75 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004A8E79 push eax
    W32(c.esp + 0x44u, c.ebx);  // 004A8E7A mov [esp+0x44], ebx
    CallAt(c, R32(0x922494u), 0x004A8E84);  // 004A8E7E call [0x00922494]
    Push(c, c.eax);  // 004A8E84 push eax
    CallAt(c, 0x0011E780, 0x004A8E8A);  // 004A8E85 call 0x0011E780
    c.esp = c.esp + 0x8u;  // 004A8E8A add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A8E8D lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 004A8E91 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x004A8E9A);  // 004A8E95 call 0x0011D640
    Push(c, 0x7F956Cu);  // 004A8E9A push 0x7F956C
    c.ecx = c.esp + 0x14u;  // 004A8E9F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A8EA8);  // 004A8EA3 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 004A8EA8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A8EAC push ecx
    W32(c.esp + 0x44u, 0x4u);  // 004A8EAD mov dword ptr [esp+0x44], 0x04
    CallAt(c, R32(0x922494u), 0x004A8EBB);  // 004A8EB5 call [0x00922494]
    Push(c, c.eax);  // 004A8EBB push eax
    CallAt(c, 0x0011E780, 0x004A8EC1);  // 004A8EBC call 0x0011E780
    c.esp = c.esp + 0x8u;  // 004A8EC1 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A8EC4 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 004A8EC8 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x004A8ED1);  // 004A8ECC call 0x0011D640
    c.edx = R32(0x921D04u);  // 004A8ED1 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x8D0u);  // 004A8ED7 mov eax, [edx+0x8D0]
    c.ecx = 0u;  // 004A8EDD xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 004A8EE1 setnle cl
    c.eax = c.ecx;  // 004A8EE4 mov eax, ecx
    if (c.eax == 0) goto loc_004A8FB2;  // 004A8EE8 jz 0x004A8FB2
    c.edi = c.edi;  // 004A8EEE mov edi, edi
loc_004A8EF0:
    Push(c, 0x82DDA8u);  // 004A8EF0 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004A8EF5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004A8EFE);  // 004A8EF9 call 0x0011EB50
    Push(c, c.esi);  // 004A8EFE push esi
    c.edx = c.esp + 0x20u;  // 004A8EFF lea edx, [esp+0x20]
    Push(c, 0x7FC468u);  // 004A8F03 push 0x7FC468
    Push(c, c.edx);  // 004A8F08 push edx
    W32(c.esp + 0x4Cu, 0x5u);  // 004A8F09 mov dword ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011A7D0, 0x004A8F16);  // 004A8F11 call 0x0011A7D0
    Push(c, 0x0u);  // 004A8F16 push 0x00
    Push(c, 0x0u);  // 004A8F18 push 0x00
    c.ecx = c.esp + 0x28u;  // 004A8F1A lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004A8F1E push ecx
    Push(c, c.eax);  // 004A8F1F push eax
    W8(c.esp + 0x5Cu, uint8_t(0x6u));  // 004A8F20 mov byte ptr [esp+0x5C], 0x06
    CallAt(c, R32(0x9221CCu), 0x004A8F2B);  // 004A8F25 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 004A8F2B add esp, 0x1C
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x10u, c.eax);  // 004A8F30 mov [esp+0x10], eax
    if (ua == ub) {  // 004A8F34 jnz 0x004A8F3E
        W32(c.esp + 0x10u, 0x0u);  // 004A8F36 mov dword ptr [esp+0x10], 0x00
    }
    c.edi = R32(0x921D04u);  // 004A8F3E mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 004A8F44 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 004A8F4A add edi, 0x8C8
    if (c.esi >= c.eax) {  // 004A8F52 jb 0x004A8F63
        c.eax = c.esi + 0x4u;  // 004A8F54 lea eax, [esi+0x04]
        Push(c, c.eax);  // 004A8F57 push eax
        c.ecx = c.esi + 0x1u;  // 004A8F58 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 004A8F5B push ecx
        c.ecx = c.edi;  // 004A8F5C mov ecx, edi
        CallAt(c, 0x00015A90, 0x004A8F63);  // 004A8F5E call 0x00015A90
    }
    c.edx = R32(c.edi);  // 004A8F63 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 004A8F65 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 004A8F68 mov eax, [eax]
    c.ecx = c.esp + 0x10u;  // 004A8F6A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A8F6E push ecx
    Push(c, c.eax);  // 004A8F6F push eax
    CallAt(c, R32(0x922688u), 0x004A8F76);  // 004A8F70 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A8F76 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004A8F79 lea ecx, [esp+0x1C]
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 004A8F7D mov byte ptr [esp+0x40], 0x05
    CallAt(c, 0x0011D640, 0x004A8F87);  // 004A8F82 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004A8F87 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.ebp);  // 004A8F8B mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x004A8F94);  // 004A8F8F call 0x0011D640
    c.edx = R32(0x921D04u);  // 004A8F94 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x8D0u);  // 004A8F9A mov eax, [edx+0x8D0]
    c.ecx = 0u;  // 004A8FA0 xor ecx, ecx
    c.esi = c.esi + 1u;  // 004A8FA2 inc esi
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004A8FA5 setl cl
    c.eax = c.ecx;  // 004A8FA8 mov eax, ecx
    if (c.eax != 0) goto loc_004A8EF0;  // 004A8FAC jnz 0x004A8EF0
loc_004A8FB2:
    CallAt(c, 0x00492490, 0x004A8FB7);  // 004A8FB2 call 0x00492490
    Push(c, 0x82DDA8u);  // 004A8FB7 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004A8FBC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A8FC5);  // 004A8FC0 call 0x0011EB50
    Push(c, 0x7FC728u);  // 004A8FC5 push 0x7FC728
    c.ecx = c.esp + 0x18u;  // 004A8FCA lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, 0x7u);  // 004A8FCE mov dword ptr [esp+0x44], 0x07
    CallAt(c, 0x0011EB50, 0x004A8FDB);  // 004A8FD6 call 0x0011EB50
    Push(c, 0x0u);  // 004A8FDB push 0x00
    Push(c, 0x0u);  // 004A8FDD push 0x00
    c.edx = c.esp + 0x18u;  // 004A8FDF lea edx, [esp+0x18]
    Push(c, c.edx);  // 004A8FE3 push edx
    c.eax = c.esp + 0x20u;  // 004A8FE4 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004A8FE8 push eax
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 004A8FE9 mov byte ptr [esp+0x50], 0x08
    CallAt(c, R32(0x9221D0u), 0x004A8FF4);  // 004A8FEE call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004A8FF4 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004A8FF7 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 004A8FFB mov esi, eax
    W8(c.esp + 0x40u, uint8_t(0x7u));  // 004A8FFD mov byte ptr [esp+0x40], 0x07
    CallAt(c, 0x0011D640, 0x004A9007);  // 004A9002 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004A9007 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 004A900B mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x004A9014);  // 004A900F call 0x0011D640
    Push(c, c.ecx);  // 004A9014 push ecx
    c.eax = c.esp;  // 004A9015 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A9017 mov [esp+0x20], esp
    c.ecx = c.esp + 0x30u;  // 004A901B lea ecx, [esp+0x30]
    Push(c, c.esi);  // 004A901F push esi
    Push(c, c.ecx);  // 004A9020 push ecx
    W8(c.eax, uint8_t(0x0u));  // 004A9021 mov byte ptr [eax], 0x00
    CallAt(c, R32(0x922AF8u), 0x004A902A);  // 004A9024 call [0x00922AF8]
    Push(c, c.ecx);  // 004A902A push ecx
    c.ecx = R32(c.eax);  // 004A902B mov ecx, [eax]
    c.edx = c.esp;  // 004A902D mov edx, esp
    W32(c.edx, c.ecx);  // 004A902F mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004A9031 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A9034 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 004A9037 mov [edx+0x04], ecx
    c.ecx = c.esp + 0x3Cu;  // 004A903A lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 004A903E push esi
    Push(c, c.ecx);  // 004A903F push ecx
    W32(c.edx + 0x8u, c.eax);  // 004A9040 mov [edx+0x08], eax
    CallAt(c, R32(0x922AF0u), 0x004A9049);  // 004A9043 call [0x00922AF0]
    Push(c, c.ecx);  // 004A9049 push ecx
    c.ecx = R32(c.eax);  // 004A904A mov ecx, [eax]
    c.edx = c.esp;  // 004A904C mov edx, esp
    W32(c.edx, c.ecx);  // 004A904E mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004A9050 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A9053 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004A9056 push ecx
    W32(c.edx + 0x4u, c.ecx);  // 004A9057 mov [edx+0x04], ecx
    c.ecx = c.esp;  // 004A905A mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004A905C mov [esp+0x3C], esp
    Push(c, 0x7FA264u);  // 004A9060 push 0x7FA264
    W32(c.edx + 0x8u, c.eax);  // 004A9065 mov [edx+0x08], eax
    CallAt(c, 0x0011EB50, 0x004A906D);  // 004A9068 call 0x0011EB50
    Push(c, c.ecx);  // 004A906D push ecx
    c.ecx = c.esp;  // 004A906E mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004A9070 mov [esp+0x38], esp
    Push(c, 0x7FC700u);  // 004A9074 push 0x7FC700
    W32(c.esp + 0x68u, 0x9u);  // 004A9079 mov dword ptr [esp+0x68], 0x09
    CallAt(c, 0x0011EB50, 0x004A9086);  // 004A9081 call 0x0011EB50
    c.ecx = c.esp + 0x34u;  // 004A9086 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004A908A push ecx
    W32(c.esp + 0x68u, c.ebp);  // 004A908B mov [esp+0x68], ebp
    CallAt(c, 0x00489910, 0x004A9094);  // 004A908F call 0x00489910
    c.esi = R32(c.eax);  // 004A9094 mov esi, [eax]
    c.esp = c.esp + 0x24u;  // 004A9096 add esp, 0x24
    c.eax = c.esp;  // 004A9099 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A909B mov [esp+0x20], esp
    Push(c, c.ecx);  // 004A909F push ecx
    W8(c.eax, uint8_t(0x1u));  // 004A90A0 mov byte ptr [eax], 0x01
    W32(c.esp + 0x24u, c.esp);  // 004A90A3 mov [esp+0x24], esp
    c.eax = c.esp;  // 004A90A7 mov eax, esp
    Push(c, c.ecx);  // 004A90A9 push ecx
    W32(c.eax, 0x5u);  // 004A90AA mov dword ptr [eax], 0x05
    W32(c.esp + 0x28u, c.esp);  // 004A90B0 mov [esp+0x28], esp
    c.eax = c.esp;  // 004A90B4 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004A90B6 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 004A90B9 push ecx
    c.eax = c.esp;  // 004A90BA mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A90BC mov [esp+0x2C], esp
    Push(c, c.ecx);  // 004A90C0 push ecx
    W8(c.eax, uint8_t(0x1u));  // 004A90C1 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004A90C4 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004A90C6 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 004A90CA mov [eax], esi
    CallAt(c, 0x004A6060, 0x004A90D1);  // 004A90CC call 0x004A6060
    c.esp = c.esp + 0x10u;  // 004A90D1 add esp, 0x10
    c.ecx = c.esp;  // 004A90D4 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A90D6 mov [esp+0x20], esp
    Push(c, 0x7F5C08u);  // 004A90DA push 0x7F5C08
    CallAt(c, 0x0011EB50, 0x004A90E4);  // 004A90DF call 0x0011EB50
    Push(c, c.ecx);  // 004A90E4 push ecx
    c.eax = c.esp;  // 004A90E5 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004A90E7 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004A90EB mov [eax], esi
    CallAt(c, 0x0047B180, 0x004A90F2);  // 004A90ED call 0x0047B180
    c.esp = c.esp + 0x4u;  // 004A90F2 add esp, 0x04
    c.ecx = c.esp;  // 004A90F5 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A90F7 mov [esp+0x20], esp
    Push(c, 0x7FC094u);  // 004A90FB push 0x7FC094
    CallAt(c, 0x0011EB50, 0x004A9105);  // 004A9100 call 0x0011EB50
    Push(c, c.ecx);  // 004A9105 push ecx
    c.eax = c.esp;  // 004A9106 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004A9108 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004A910C mov [eax], esi
    CallAt(c, 0x0047B180, 0x004A9113);  // 004A910E call 0x0047B180
    Push(c, 0xCu);  // 004A9113 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A911B);  // 004A9115 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004A911B add esp, 0x0C
    if (c.eax != 0) {  // 004A9120 jz 0x004A9134
        W32(c.eax, 0x7F5BA0u);  // 004A9122 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4A3050u);  // 004A9128 mov dword ptr [eax+0x04], 0x4A3050
        W32(c.eax + 0x8u, c.esi);  // 004A912F mov [eax+0x08], esi
        goto loc_004A9136;  // 004A9132 jmp 0x004A9136
    }
    c.eax = 0u;  // 004A9134 xor eax, eax
loc_004A9136:
    Push(c, 0x0u);  // 004A9136 push 0x00
    Push(c, c.eax);  // 004A9138 push eax
    Push(c, c.esi);  // 004A9139 push esi
    Push(c, 0x0u);  // 004A913A push 0x00
    Push(c, 0x0u);  // 004A913C push 0x00
    Push(c, 0x0u);  // 004A913E push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A9146);  // 004A9140 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A9146 add esp, 0x18
    Push(c, 0x82DDA8u);  // 004A9149 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004A914E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A9157);  // 004A9152 call 0x0011EB50
    c.ebx = 0xAu;  // 004A9157 mov ebx, 0x0A
    Push(c, 0x7FC6DCu);  // 004A915C push 0x7FC6DC
    c.ecx = c.esp + 0x18u;  // 004A9161 lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, c.ebx);  // 004A9165 mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x004A916E);  // 004A9169 call 0x0011EB50
    c.edi = 0u;  // 004A916E xor edi, edi
    Push(c, c.edi);  // 004A9170 push edi
    Push(c, c.edi);  // 004A9171 push edi
    c.edx = c.esp + 0x18u;  // 004A9172 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004A9176 push edx
    c.eax = c.esp + 0x20u;  // 004A9177 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004A917B push eax
    W8(c.esp + 0x50u, uint8_t(0xBu));  // 004A917C mov byte ptr [esp+0x50], 0x0B
    CallAt(c, R32(0x9221D0u), 0x004A9187);  // 004A9181 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004A9187 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004A918A lea ecx, [esp+0x14]
    c.esi = c.eax;  // 004A918E mov esi, eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 004A9190 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x004A9199);  // 004A9194 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004A9199 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 004A919D mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x004A91A6);  // 004A91A1 call 0x0011D640
    Push(c, c.ecx);  // 004A91A6 push ecx
    c.eax = c.esp;  // 004A91A7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A91A9 mov [esp+0x20], esp
    c.ecx = c.esp + 0x30u;  // 004A91AD lea ecx, [esp+0x30]
    Push(c, c.esi);  // 004A91B1 push esi
    Push(c, c.ecx);  // 004A91B2 push ecx
    W8(c.eax, uint8_t(0x0u));  // 004A91B3 mov byte ptr [eax], 0x00
    CallAt(c, R32(0x922AF8u), 0x004A91BC);  // 004A91B6 call [0x00922AF8]
    Push(c, c.ecx);  // 004A91BC push ecx
    c.ecx = R32(c.eax);  // 004A91BD mov ecx, [eax]
    c.edx = c.esp;  // 004A91BF mov edx, esp
    W32(c.edx, c.ecx);  // 004A91C1 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004A91C3 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A91C6 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 004A91C9 mov [edx+0x04], ecx
    c.ecx = c.esp + 0x3Cu;  // 004A91CC lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 004A91D0 push esi
    Push(c, c.ecx);  // 004A91D1 push ecx
    W32(c.edx + 0x8u, c.eax);  // 004A91D2 mov [edx+0x08], eax
    CallAt(c, R32(0x922AF0u), 0x004A91DB);  // 004A91D5 call [0x00922AF0]
    Push(c, c.ecx);  // 004A91DB push ecx
    c.ecx = R32(c.eax);  // 004A91DC mov ecx, [eax]
    c.edx = c.esp;  // 004A91DE mov edx, esp
    W32(c.edx, c.ecx);  // 004A91E0 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004A91E2 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A91E5 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004A91E8 push ecx
    W32(c.edx + 0x4u, c.ecx);  // 004A91E9 mov [edx+0x04], ecx
    c.ecx = c.esp;  // 004A91EC mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004A91EE mov [esp+0x3C], esp
    Push(c, 0x7FA264u);  // 004A91F2 push 0x7FA264
    W32(c.edx + 0x8u, c.eax);  // 004A91F7 mov [edx+0x08], eax
    CallAt(c, 0x0011EB50, 0x004A91FF);  // 004A91FA call 0x0011EB50
    Push(c, c.ecx);  // 004A91FF push ecx
    c.ecx = c.esp;  // 004A9200 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004A9202 mov [esp+0x38], esp
    Push(c, 0x7FC700u);  // 004A9206 push 0x7FC700
    W32(c.esp + 0x68u, 0xCu);  // 004A920B mov dword ptr [esp+0x68], 0x0C
    CallAt(c, 0x0011EB50, 0x004A9218);  // 004A9213 call 0x0011EB50
    c.ecx = c.esp + 0x34u;  // 004A9218 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004A921C push ecx
    W32(c.esp + 0x68u, c.ebp);  // 004A921D mov [esp+0x68], ebp
    CallAt(c, 0x00489910, 0x004A9226);  // 004A9221 call 0x00489910
    c.esi = R32(c.eax);  // 004A9226 mov esi, [eax]
    c.xmm[0] = X86Xmm{};  // 004A9228 xorps xmm0, xmm0
    Push(c, c.esi);  // 004A922B push esi
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004A922C movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004A9232 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004A9238 movss [esp+0x60], xmm0
    CallAt(c, R32(0x922B90u), 0x004A9244);  // 004A923E call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 004A9244 add eax, 0x64
    W32(c.esp + 0x48u, c.eax);  // 004A9247 mov [esp+0x48], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004A924B fild [esp+0x48]
    c.edx = c.esp + 0x58u;  // 004A924F lea edx, [esp+0x58]
    Push(c, c.edx);  // 004A9253 push edx
    FstpF(c, c.esp + 0x4Cu);  // 004A9254 fstp [esp+0x4C]
    c.eax = R32(c.esp + 0x4Cu);  // 004A9258 mov eax, [esp+0x4C]
    Push(c, c.eax);  // 004A925C push eax
    Push(c, c.esi);  // 004A925D push esi
    CallAt(c, R32(0x922558u), 0x004A9264);  // 004A925E call [0x00922558]
    c.esp = c.esp + 0x38u;  // 004A9264 add esp, 0x38
    CallAt(c, 0x0046AD40, 0x004A926C);  // 004A9267 call 0x0046AD40
    W32(c.esp + 0x20u, c.edi);  // 004A926C mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 004A9270 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 004A9274 mov [esp+0x28], edi
    c.ebx = 0xDu;  // 004A9278 mov ebx, 0x0D
    Push(c, 0x7FC794u);  // 004A927D push 0x7FC794
    c.ecx = c.esp + 0x1Cu;  // 004A9282 lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, c.ebx);  // 004A9286 mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x004A928F);  // 004A928A call 0x0011EB50
    Push(c, c.edi);  // 004A928F push edi
    c.ecx = c.esp + 0x24u;  // 004A9290 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004A9294 push ecx
    c.eax = 0x2D36ED4Eu;  // 004A9295 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004A929A push eax
    c.edx = c.esp + 0x24u;  // 004A929B lea edx, [esp+0x24]
    Push(c, c.edx);  // 004A929F push edx
    W8(c.esp + 0x50u, uint8_t(0xEu));  // 004A92A0 mov byte ptr [esp+0x50], 0x0E
    CallAt(c, 0x0011F5D0, 0x004A92AA);  // 004A92A5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004A92AA add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004A92AD lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 004A92B1 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x004A92BA);  // 004A92B5 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 004A92BA mov ecx, [esp+0x28]
    c.eax = 0u;  // 004A92BE xor eax, eax
    c.esi = 0u;  // 004A92C0 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 004A92C4 setnle al
    if (c.eax == c.edi) goto loc_004A9311;  // 004A92C9 jz 0x004A9311
    goto loc_004A92D0;  // 004A92CB jmp 0x004A92D0
loc_004A92D0:
    if (c.esi < c.ecx) {  // 004A92D2 jnb 0x004A92DD
        c.eax = R32(c.esp + 0x20u);  // 004A92D4 mov eax, [esp+0x20]
        c.eax = c.eax + c.esi * 4;  // 004A92D8 lea eax, [eax+esi*4]
        goto loc_004A92F5;  // 004A92DB jmp 0x004A92F5
    }
    c.eax = c.esi + 0x1u;  // 004A92DD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004A92E0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004A92E3 push ecx
    Push(c, c.eax);  // 004A92E4 push eax
    c.ecx = c.esp + 0x28u;  // 004A92E5 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x004A92EE);  // 004A92E9 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 004A92EE mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 004A92F2 lea eax, [edx+esi*4]
loc_004A92F5:
    c.eax = R32(c.eax);  // 004A92F5 mov eax, [eax]
    Push(c, c.eax);  // 004A92F7 push eax
    CallAt(c, R32(0x922540u), 0x004A92FE);  // 004A92F8 call [0x00922540]
    c.ecx = R32(c.esp + 0x2Cu);  // 004A92FE mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 004A9302 add esp, 0x04
    c.esi = c.esi + 1u;  // 004A9305 inc esi
    c.eax = 0u;  // 004A9306 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004A930A setl al
    if (c.eax != c.edi) goto loc_004A92D0;  // 004A930F jnz 0x004A92D0
loc_004A9311:
    Push(c, 0x3F4CCCCDu);  // 004A9311 push 0x3F4CCCCD
    CallAt(c, R32(0x922A14u), 0x004A931C);  // 004A9316 call [0x00922A14]
    Push(c, 0x3F19999Au);  // 004A931C push 0x3F19999A
    CallAt(c, R32(0x922A18u), 0x004A9327);  // 004A9321 call [0x00922A18]
    Push(c, 0x3F800000u);  // 004A9327 push 0x3F800000
    CallAt(c, R32(0x922A1Cu), 0x004A9332);  // 004A932C call [0x00922A1C]
    Push(c, 0x6u);  // 004A9332 push 0x06
    CallAt(c, R32(0x922A20u), 0x004A933A);  // 004A9334 call [0x00922A20]
    c.eax = R32(0x921D04u);  // 004A933A mov eax, [0x00921D04]
    c.esp = c.esp + 0x10u;  // 004A933F add esp, 0x10
    if (c.eax != c.edi) {  // 004A9344 jz 0x004A934B
        c.eax = c.eax + 0x4u;  // 004A9346 add eax, 0x04
        goto loc_004A934D;  // 004A9349 jmp 0x004A934D
    }
    c.eax = 0u;  // 004A934B xor eax, eax
loc_004A934D:
    c.eax = R32(c.eax);  // 004A934D mov eax, [eax]
    Push(c, 0xCE41EFA8u);  // 004A934F push 0xCE41EFA8
    Push(c, c.eax);  // 004A9354 push eax
    CallAt(c, R32(0x9221A4u), 0x004A935B);  // 004A9355 call [0x009221A4]
    c.eax = R32(c.esp + 0x28u);  // 004A935B mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 004A935F add esp, 0x08
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x40u, c.ebp);  // 004A9364 mov [esp+0x40], ebp
    if (ua != ub) {  // 004A9368 jz 0x004A9373
        Push(c, c.eax);  // 004A936A push eax
        CallAt(c, 0x002F5E10, 0x004A9370);  // 004A936B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004A9370 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 004A9373 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 004A9377 pop edi
    c.esi = Pop(c);  // 004A9378 pop esi
    c.ebp = Pop(c);  // 004A9379 pop ebp
    W32(c.fs_base, c.ecx);  // 004A937A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A9381 pop ebx
    c.esp = c.esp + 0x34u;  // 004A9382 add esp, 0x34
    return Ret(c);  // 004A9385 ret
}

// BroLvl_oran_Event4SupplyDepot_WaitTill_4AAD10 (004AAD10): the texts trigger_event4_garage_run_1, supply_attack, supply_depot_spawner_0, supply_depot_spawner_2, trigger_event4_ai_at_supply, trigger_event4_player_at_supply, ORA_E04L20_HAW_WellBeSlau, ORA_EF04L19_HAW_WeGottaSto, ORA_E04L20a_HAW_Getoverth, trigger_event5_cleanup_tower_gunners, supply_battle_guy, node_event5_supply_moveup_2_, oran_zone11, supply_depot, trigger_event5_enter_moterpool, event5_garage_mg, door_event5_0, targetname, event5_kick_0, node_event5_motorpool_, event5_supplydepot, trigger_motorpool_block, door_motorpool_block, event5_brush_shield, oran_zone12; calls ScriptString_FromText, Scr_WaitTill, ScriptString_Release, BroLvl_oran_FindEnt94C, ScriptString_Copy, BroLvl_oran_SetupEvent4Chains, Scr_WaitFrames, BroLvl_oran_Call474B30, BroLvl_oran_StartThread487D90, BroLvl_oran_Call, DynArray_Resize, ScrThread_StartFunctor168, Scr_Wait, BroLvl_oran_GetEntArray_DynArray_Resize, BroScr_DeleteLevelEntArrays, BroLvl_oran_SpawnFourField602384D4, BroLvl_oran_StartThread4742A0, Scr_WaitOnObject, BroLvl_oran_SoldierOpenDoor, BroLvl_oran_Event5Motorpool, BroLvl_oran_DeleteArgEntities, FUN_004910b0, BroLvl_oran_BrushShieldTouchB, Scr_WaitOnObjectNoFlag, BroLvl_oran_Event5ControlTower; the script interface's 0x9221C4, 0x922928, 0x92216C, 0x922214, 0x922210, 0x922494, 0x922320, 0x922540, 0x9221CC, 0x9221A4, 0x9224A4; an SEH frame
void BroLvl_oran_Event4SupplyDepot_WaitTill_4AAD10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004AAD10 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004AAD16 push 0xFFFFFFFF
    Push(c, 0x342C99u);  // 004AAD18 push 0x342C99
    Push(c, c.eax);  // 004AAD1D push eax
    c.eax = R32(0x921D04u);  // 004AAD1E mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 004AAD23 mov fs:[0x00000000], esp
    c.eax = R32(c.eax + 0x95Cu);  // 004AAD2A mov eax, [eax+0x95C]
    c.esp = c.esp - 0x10u;  // 004AAD30 sub esp, 0x10
    Push(c, c.ebx);  // 004AAD33 push ebx
    Push(c, c.ebp);  // 004AAD34 push ebp
    c.ecx = 0u;  // 004AAD35 xor ecx, ecx
    c.ebp = 0x4u;  // 004AAD37 mov ebp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebp)) ? 1u : 0u);  // 004AAD3E setl cl
    Push(c, c.esi);  // 004AAD41 push esi
    Push(c, c.edi);  // 004AAD42 push edi
    c.edi = c.edi | 0xFFFFFFFFu;  // 004AAD43 or edi, 0xFFFFFFFF
    c.eax = c.ecx;  // 004AAD46 mov eax, ecx
    if (c.eax == 0) goto loc_004AB387;  // 004AAD4A jz 0x004AB387
    Push(c, 0x7FA79Cu);  // 004AAD50 push 0x7FA79C
    c.ecx = c.esp + 0x14u;  // 004AAD55 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004AAD5E);  // 004AAD59 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004AAD5E mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004AAD63 push eax
    Push(c, c.ecx);  // 004AAD64 push ecx
    W32(c.esp + 0x20u, c.esp);  // 004AAD65 mov [esp+0x20], esp
    c.esi = c.esp;  // 004AAD69 mov esi, esp
    Push(c, 0x0u);  // 004AAD6B push 0x00
    Push(c, 0x0u);  // 004AAD6D push 0x00
    Push(c, 0x0u);  // 004AAD6F push 0x00
    c.edx = c.esp + 0x24u;  // 004AAD71 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004AAD75 push 0xD786B4C
    Push(c, c.edx);  // 004AAD7A push edx
    W32(c.esp + 0x44u, 0x0u);  // 004AAD7B mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221C4u), 0x004AAD89);  // 004AAD83 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004AAD89 add esp, 0x14
    W32(c.esi, c.eax);  // 004AAD8C mov [esi], eax
    CallAt(c, 0x0011E570, 0x004AAD93);  // 004AAD8E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004AAD93 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004AAD96 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 004AAD9A mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004AADA3);  // 004AAD9E call 0x0011D640
    CallAt(c, 0x004664D0, 0x004AADA8);  // 004AADA3 call 0x004664D0
    c.eax = R32(0x921D04u);  // 004AADA8 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004AADAF jz 0x004AADB5
        c.eax = c.eax + c.ebp;  // 004AADB1 add eax, ebp
        goto loc_004AADB7;  // 004AADB3 jmp 0x004AADB7
    }
    c.eax = 0u;  // 004AADB5 xor eax, eax
loc_004AADB7:
    c.esi = R32(c.eax);  // 004AADB7 mov esi, [eax]
    Push(c, 0xCu);  // 004AADB9 push 0x0C
    CallAt(c, R32(0x922928u), 0x004AADC1);  // 004AADBB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004AADC1 add esp, 0x04
    if (c.eax != 0) {  // 004AADC6 jz 0x004AADDA
        W32(c.eax, 0x7F5BA0u);  // 004AADC8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x479520u);  // 004AADCE mov dword ptr [eax+0x04], 0x479520
        W32(c.eax + 0x8u, c.esi);  // 004AADD5 mov [eax+0x08], esi
        goto loc_004AADDC;  // 004AADD8 jmp 0x004AADDC
    }
    c.eax = 0u;  // 004AADDA xor eax, eax
loc_004AADDC:
    Push(c, 0x0u);  // 004AADDC push 0x00
    Push(c, c.eax);  // 004AADDE push eax
    Push(c, c.esi);  // 004AADDF push esi
    Push(c, 0x0u);  // 004AADE0 push 0x00
    Push(c, 0x0u);  // 004AADE2 push 0x00
    Push(c, 0x0u);  // 004AADE4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004AADEC);  // 004AADE6 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 004AADEC add esp, 0x14
    c.ecx = c.esp;  // 004AADEF mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004AADF1 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 004AADF5 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x004AADFF);  // 004AADFA call 0x0011D5E0
    Push(c, c.ecx);  // 004AADFF push ecx
    c.ecx = c.esp;  // 004AAE00 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004AAE02 mov [esp+0x1C], esp
    c.ebx = 0x1u;  // 004AAE06 mov ebx, 0x01
    Push(c, 0x7FCA40u);  // 004AAE0B push 0x7FCA40
    W32(c.esp + 0x34u, c.ebx);  // 004AAE10 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x004AAE19);  // 004AAE14 call 0x0011EB50
    W32(c.esp + 0x30u, c.edi);  // 004AAE19 mov [esp+0x30], edi
    CallAt(c, 0x001C4A80, 0x004AAE22);  // 004AAE1D call 0x001C4A80
    Push(c, 0x0u);  // 004AAE22 push 0x00
    CallAt(c, 0x0011E540, 0x004AAE29);  // 004AAE24 call 0x0011E540
    c.esp = c.esp + 0x8u;  // 004AAE29 add esp, 0x08
    c.eax = c.esp;  // 004AAE2C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004AAE2E mov [esp+0x1C], esp
    Push(c, c.ecx);  // 004AAE32 push ecx
    W32(c.eax, 0x7u);  // 004AAE33 mov dword ptr [eax], 0x07
    c.eax = c.esp;  // 004AAE39 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004AAE3B mov [esp+0x20], esp
    W32(c.eax, 0x5u);  // 004AAE3F mov dword ptr [eax], 0x05
    c.eax = 0xD786B4Cu;  // 004AAE45 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004AAE4A push eax
    Push(c, c.ecx);  // 004AAE4B push ecx
    c.ecx = c.esp;  // 004AAE4C mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004AAE4E mov [esp+0x28], esp
    Push(c, 0x7FCA28u);  // 004AAE52 push 0x7FCA28
    CallAt(c, 0x0011EB50, 0x004AAE5C);  // 004AAE57 call 0x0011EB50
    CallAt(c, 0x0047DC10, 0x004AAE61);  // 004AAE5C call 0x0047DC10
    c.eax = R32(0x921D04u);  // 004AAE61 mov eax, [0x00921D04]
    W32(c.eax + 0x858u, 0x3u);  // 004AAE66 mov dword ptr [eax+0x858], 0x03
    c.ecx = R32(0x921D04u);  // 004AAE70 mov ecx, [0x00921D04]
    W32(c.ecx + 0x890u, c.ebp);  // 004AAE76 mov [ecx+0x890], ebp
    c.edx = R32(0x921D04u);  // 004AAE7C mov edx, [0x00921D04]
    W32(c.edx + 0x8B0u, c.ebp);  // 004AAE82 mov [edx+0x8B0], ebp
    c.ecx = R32(0x921D04u);  // 004AAE88 mov ecx, [0x00921D04]
    c.eax = 0x8u;  // 004AAE8E mov eax, 0x08
    W32(c.ecx + 0x900u, c.eax);  // 004AAE93 mov [ecx+0x900], eax
    c.edx = R32(0x921D04u);  // 004AAE99 mov edx, [0x00921D04]
    c.esp = c.esp + 0x10u;  // 004AAE9F add esp, 0x10
    W32(c.edx + 0x950u, c.eax);  // 004AAEA2 mov [edx+0x950], eax
    c.eax = 0xD786B4Cu;  // 004AAEA8 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004AAEAD push eax
    Push(c, c.ecx);  // 004AAEAE push ecx
    c.ecx = c.esp;  // 004AAEAF mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004AAEB1 mov [esp+0x20], esp
    Push(c, 0x7FCA10u);  // 004AAEB5 push 0x7FCA10
    CallAt(c, 0x0011EB50, 0x004AAEBF);  // 004AAEBA call 0x0011EB50
    CallAt(c, 0x00489EC0, 0x004AAEC4);  // 004AAEBF call 0x00489EC0
    c.esp = c.esp + 0x8u;  // 004AAEC4 add esp, 0x08
    Push(c, 0x7F9550u);  // 004AAEC7 push 0x7F9550
    c.ecx = c.esp + 0x14u;  // 004AAECC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004AAED5);  // 004AAED0 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004AAED5 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004AAEDA push eax
    Push(c, c.ecx);  // 004AAEDB push ecx
    W32(c.esp + 0x20u, c.esp);  // 004AAEDC mov [esp+0x20], esp
    c.esi = c.esp;  // 004AAEE0 mov esi, esp
    Push(c, 0x0u);  // 004AAEE2 push 0x00
    Push(c, 0x0u);  // 004AAEE4 push 0x00
    Push(c, 0x0u);  // 004AAEE6 push 0x00
    c.eax = c.esp + 0x24u;  // 004AAEE8 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004AAEEC push 0xD786B4C
    c.ebp = 0x2u;  // 004AAEF1 mov ebp, 0x02
    Push(c, c.eax);  // 004AAEF6 push eax
    W32(c.esp + 0x44u, c.ebp);  // 004AAEF7 mov [esp+0x44], ebp
    CallAt(c, R32(0x9221C4u), 0x004AAF01);  // 004AAEFB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004AAF01 add esp, 0x14
    W32(c.esi, c.eax);  // 004AAF04 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004AAF0B);  // 004AAF06 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004AAF0B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004AAF0E lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 004AAF12 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004AAF1B);  // 004AAF16 call 0x0011D640
    Push(c, 0x7F9530u);  // 004AAF1B push 0x7F9530
    c.ecx = c.esp + 0x14u;  // 004AAF20 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004AAF29);  // 004AAF24 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004AAF29 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004AAF2E push eax
    Push(c, c.ecx);  // 004AAF2F push ecx
    W32(c.esp + 0x20u, c.esp);  // 004AAF30 mov [esp+0x20], esp
    c.esi = c.esp;  // 004AAF34 mov esi, esp
    Push(c, 0x0u);  // 004AAF36 push 0x00
    Push(c, 0x0u);  // 004AAF38 push 0x00
    Push(c, 0x0u);  // 004AAF3A push 0x00
    c.ecx = c.esp + 0x24u;  // 004AAF3C lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004AAF40 push 0xD786B4C
    Push(c, c.ecx);  // 004AAF45 push ecx
    W32(c.esp + 0x44u, 0x3u);  // 004AAF46 mov dword ptr [esp+0x44], 0x03
    CallAt(c, R32(0x9221C4u), 0x004AAF54);  // 004AAF4E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004AAF54 add esp, 0x14
    W32(c.esi, c.eax);  // 004AAF57 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004AAF5E);  // 004AAF59 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004AAF5E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004AAF61 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 004AAF65 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004AAF6E);  // 004AAF69 call 0x0011D640
    Push(c, c.ecx);  // 004AAF6E push ecx
    c.ecx = c.esp;  // 004AAF6F mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004AAF71 mov [esp+0x1C], esp
    Push(c, 0x7FC9F4u);  // 004AAF75 push 0x7FC9F4
    CallAt(c, 0x0011EB50, 0x004AAF7F);  // 004AAF7A call 0x0011EB50
    c.edx = R32(0x921D04u);  // 004AAF7F mov edx, [0x00921D04]
    Push(c, c.ecx);  // 004AAF85 push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 004AAF86 mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 004AAF8C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004AAF8E mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 004AAF92 mov [eax], ecx
    CallAt(c, 0x00470FE0, 0x004AAF99);  // 004AAF94 call 0x00470FE0
    c.esp = c.esp + 0x4u;  // 004AAF99 add esp, 0x04
    c.ecx = c.esp;  // 004AAF9C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004AAF9E mov [esp+0x1C], esp
    Push(c, 0x7FC9D8u);  // 004AAFA2 push 0x7FC9D8
    CallAt(c, 0x0011EB50, 0x004AAFAC);  // 004AAFA7 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 004AAFAC mov edx, [0x00921D04]
    Push(c, c.ecx);  // 004AAFB2 push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 004AAFB3 mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 004AAFB9 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004AAFBB mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 004AAFBF mov [eax], ecx
    CallAt(c, 0x00470FE0, 0x004AAFC6);  // 004AAFC1 call 0x00470FE0
    c.esp = c.esp + 0x4u;  // 004AAFC6 add esp, 0x04
    c.ecx = c.esp;  // 004AAFC9 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004AAFCB mov [esp+0x1C], esp
    Push(c, 0x7FC9BCu);  // 004AAFCF push 0x7FC9BC
    CallAt(c, 0x0011EB50, 0x004AAFD9);  // 004AAFD4 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 004AAFD9 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 004AAFDF push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 004AAFE0 mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 004AAFE6 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004AAFE8 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 004AAFEC mov [eax], ecx
    CallAt(c, 0x00470FE0, 0x004AAFF3);  // 004AAFEE call 0x00470FE0
    c.esi = R32(0x921D04u);  // 004AAFF3 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004AAFF9 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004AAFFF add esi, 0x8C8
    c.esp = c.esp + 0x8u;  // 004AB005 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 004AB00A jnbe 0x004AB016
        Push(c, 0x4u);  // 004AB00C push 0x04
        Push(c, c.ebx);  // 004AB00E push ebx
        c.ecx = c.esi;  // 004AB00F mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AB016);  // 004AB011 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004AB016 mov esi, [esi]
    c.edx = R32(c.esi);  // 004AB018 mov edx, [esi]
    Push(c, c.ecx);  // 004AB01A push ecx
    c.eax = c.esp;  // 004AB01B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004AB01D mov [esp+0x1C], esp
    Push(c, 0x1BC150u);  // 004AB021 push 0x1BC150
    Push(c, 0x0u);  // 004AB026 push 0x00
    Push(c, 0x0u);  // 004AB028 push 0x00
    Push(c, 0x0u);  // 004AB02A push 0x00
    Push(c, 0x0u);  // 004AB02C push 0x00
    W32(c.eax, c.edx);  // 004AB02E mov [eax], edx
    CallAt(c, 0x0011B4D0, 0x004AB035);  // 004AB030 call 0x0011B4D0
    c.esi = R32(0x921D04u);  // 004AB035 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004AB03B mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004AB041 add esi, 0x8C8
    c.esp = c.esp + 0x18u;  // 004AB047 add esp, 0x18
    if (c.eax <= c.ebx) {  // 004AB04C jnbe 0x004AB058
        Push(c, 0x5u);  // 004AB04E push 0x05
        Push(c, c.ebp);  // 004AB050 push ebp
        c.ecx = c.esi;  // 004AB051 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AB058);  // 004AB053 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004AB058 mov eax, [esi]
    Push(c, c.ecx);  // 004AB05A push ecx
    c.ecx = c.esp;  // 004AB05B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004AB05D mov [esp+0x1C], esp
    Push(c, 0x1BC150u);  // 004AB061 push 0x1BC150
    Push(c, 0x0u);  // 004AB066 push 0x00
    Push(c, 0x0u);  // 004AB068 push 0x00
    c.eax = c.eax + 0x4u;  // 004AB06A add eax, 0x04
    c.eax = R32(c.eax);  // 004AB06D mov eax, [eax]
    Push(c, 0x0u);  // 004AB06F push 0x00
    Push(c, 0x0u);  // 004AB071 push 0x00
    W32(c.ecx, c.eax);  // 004AB073 mov [ecx], eax
    CallAt(c, 0x0011B4D0, 0x004AB07A);  // 004AB075 call 0x0011B4D0
    c.esi = R32(0x921D04u);  // 004AB07A mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004AB080 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004AB086 add esi, 0x8C8
    c.esp = c.esp + 0x18u;  // 004AB08C add esp, 0x18
    ua = c.eax; ub = c.ebp;
    c.ebx = 0x3u;  // 004AB091 mov ebx, 0x03
    if (ua <= ub) {  // 004AB096 jnbe 0x004AB0A2
        Push(c, 0x6u);  // 004AB098 push 0x06
        Push(c, c.ebx);  // 004AB09A push ebx
        c.ecx = c.esi;  // 004AB09B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AB0A2);  // 004AB09D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004AB0A2 mov esi, [esi]
    c.ecx = R32(c.esi + 0x8u);  // 004AB0A4 mov ecx, [esi+0x08]
    c.esi = c.esi + 0x8u;  // 004AB0A7 add esi, 0x08
    Push(c, c.ecx);  // 004AB0AA push ecx
    CallAt(c, R32(0x922214u), 0x004AB0B1);  // 004AB0AB call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004AB0B1 add esp, 0x04
    if (c.eax == 0) goto loc_004AB133;  // 004AB0B6 jz 0x004AB133
    c.esi = R32(0x921D04u);  // 004AB0B8 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004AB0BE mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004AB0C4 add esi, 0x8C8
    if (c.eax <= c.ebp) {  // 004AB0CC jnbe 0x004AB0D8
        Push(c, 0x6u);  // 004AB0CE push 0x06
        Push(c, c.ebx);  // 004AB0D0 push ebx
        c.ecx = c.esi;  // 004AB0D1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AB0D8);  // 004AB0D3 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004AB0D8 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004AB0DA add eax, 0x08
    c.eax = R32(c.eax);  // 004AB0DD mov eax, [eax]
    Push(c, c.eax);  // 004AB0DF push eax
    CallAt(c, R32(0x922210u), 0x004AB0E6);  // 004AB0E0 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004AB0E6 add esp, 0x04
    if (c.eax == 0) goto loc_004AB133;  // 004AB0EB jz 0x004AB133
    c.esi = R32(0x921D04u);  // 004AB0ED mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004AB0F3 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004AB0F9 add esi, 0x8C8
    if (c.eax <= c.ebp) {  // 004AB101 jnbe 0x004AB10D
        Push(c, 0x6u);  // 004AB103 push 0x06
        Push(c, c.ebx);  // 004AB105 push ebx
        c.ecx = c.esi;  // 004AB106 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AB10D);  // 004AB108 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004AB10D mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 004AB10F mov edx, [eax+0x08]
    Push(c, c.ecx);  // 004AB112 push ecx
    c.ecx = c.esp;  // 004AB113 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004AB115 mov [esp+0x1C], esp
    Push(c, 0x1BC150u);  // 004AB119 push 0x1BC150
    Push(c, 0x0u);  // 004AB11E push 0x00
    Push(c, 0x0u);  // 004AB120 push 0x00
    c.eax = c.eax + 0x8u;  // 004AB122 add eax, 0x08
    Push(c, 0x0u);  // 004AB125 push 0x00
    Push(c, 0x0u);  // 004AB127 push 0x00
    W32(c.ecx, c.edx);  // 004AB129 mov [ecx], edx
    CallAt(c, 0x0011B4D0, 0x004AB130);  // 004AB12B call 0x0011B4D0
    c.esp = c.esp + 0x18u;  // 004AB130 add esp, 0x18
loc_004AB133:
    c.esi = R32(0x921D04u);  // 004AB133 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004AB139 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004AB13F add esi, 0x8C8
    if (c.eax <= c.ebx) {  // 004AB147 jnbe 0x004AB154
        Push(c, 0x7u);  // 004AB149 push 0x07
        Push(c, 0x4u);  // 004AB14B push 0x04
        c.ecx = c.esi;  // 004AB14D mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AB154);  // 004AB14F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004AB154 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004AB156 add eax, 0x0C
    c.eax = R32(c.eax);  // 004AB159 mov eax, [eax]
    Push(c, c.eax);  // 004AB15B push eax
    CallAt(c, R32(0x922214u), 0x004AB162);  // 004AB15C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004AB162 add esp, 0x04
    if (c.eax == 0) goto loc_004AB1E6;  // 004AB167 jz 0x004AB1E6
    c.esi = R32(0x921D04u);  // 004AB169 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004AB16F mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004AB175 add esi, 0x8C8
    if (c.eax <= c.ebx) {  // 004AB17D jnbe 0x004AB18A
        Push(c, 0x7u);  // 004AB17F push 0x07
        Push(c, 0x4u);  // 004AB181 push 0x04
        c.ecx = c.esi;  // 004AB183 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AB18A);  // 004AB185 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004AB18A mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004AB18C add eax, 0x0C
    c.eax = R32(c.eax);  // 004AB18F mov eax, [eax]
    Push(c, c.eax);  // 004AB191 push eax
    CallAt(c, R32(0x922210u), 0x004AB198);  // 004AB192 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004AB198 add esp, 0x04
    if (c.eax == 0) goto loc_004AB1E6;  // 004AB19D jz 0x004AB1E6
    c.esi = R32(0x921D04u);  // 004AB19F mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004AB1A5 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004AB1AB add esi, 0x8C8
    if (c.eax <= c.ebx) {  // 004AB1B3 jnbe 0x004AB1C0
        Push(c, 0x7u);  // 004AB1B5 push 0x07
        Push(c, 0x4u);  // 004AB1B7 push 0x04
        c.ecx = c.esi;  // 004AB1B9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AB1C0);  // 004AB1BB call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004AB1C0 mov eax, [esi]
    c.edx = R32(c.eax + 0xCu);  // 004AB1C2 mov edx, [eax+0x0C]
    Push(c, c.ecx);  // 004AB1C5 push ecx
    c.ecx = c.esp;  // 004AB1C6 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004AB1C8 mov [esp+0x1C], esp
    Push(c, 0x1BC150u);  // 004AB1CC push 0x1BC150
    Push(c, 0x0u);  // 004AB1D1 push 0x00
    Push(c, 0x0u);  // 004AB1D3 push 0x00
    c.eax = c.eax + 0xCu;  // 004AB1D5 add eax, 0x0C
    Push(c, 0x0u);  // 004AB1D8 push 0x00
    Push(c, 0x0u);  // 004AB1DA push 0x00
    W32(c.ecx, c.edx);  // 004AB1DC mov [ecx], edx
    CallAt(c, 0x0011B4D0, 0x004AB1E3);  // 004AB1DE call 0x0011B4D0
    c.esp = c.esp + 0x18u;  // 004AB1E3 add esp, 0x18
loc_004AB1E6:
    Push(c, 0x7FC994u);  // 004AB1E6 push 0x7FC994
    c.ecx = c.esp + 0x14u;  // 004AB1EB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004AB1F4);  // 004AB1EF call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004AB1F4 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004AB1F9 push eax
    Push(c, c.ecx);  // 004AB1FA push ecx
    W32(c.esp + 0x20u, c.esp);  // 004AB1FB mov [esp+0x20], esp
    c.esi = c.esp;  // 004AB1FF mov esi, esp
    Push(c, 0x0u);  // 004AB201 push 0x00
    Push(c, 0x0u);  // 004AB203 push 0x00
    Push(c, 0x0u);  // 004AB205 push 0x00
    c.eax = c.esp + 0x24u;  // 004AB207 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004AB20B push 0xD786B4C
    Push(c, c.eax);  // 004AB210 push eax
    W32(c.esp + 0x44u, 0x4u);  // 004AB211 mov dword ptr [esp+0x44], 0x04
    CallAt(c, R32(0x9221C4u), 0x004AB21F);  // 004AB219 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004AB21F add esp, 0x14
    W32(c.esi, c.eax);  // 004AB222 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004AB229);  // 004AB224 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004AB229 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004AB22C lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 004AB230 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004AB239);  // 004AB234 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004AB239 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004AB240 jz 0x004AB247
        c.eax = c.eax + 0x4u;  // 004AB242 add eax, 0x04
        goto loc_004AB249;  // 004AB245 jmp 0x004AB249
    }
    c.eax = 0u;  // 004AB247 xor eax, eax
loc_004AB249:
    c.esi = R32(c.eax);  // 004AB249 mov esi, [eax]
    Push(c, 0xCu);  // 004AB24B push 0x0C
    CallAt(c, R32(0x922928u), 0x004AB253);  // 004AB24D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004AB253 add esp, 0x04
    if (c.eax != 0) {  // 004AB258 jz 0x004AB26C
        W32(c.eax, 0x7F5BA0u);  // 004AB25A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46B110u);  // 004AB260 mov dword ptr [eax+0x04], 0x46B110
        W32(c.eax + 0x8u, c.esi);  // 004AB267 mov [eax+0x08], esi
        goto loc_004AB26E;  // 004AB26A jmp 0x004AB26E
    }
    c.eax = 0u;  // 004AB26C xor eax, eax
loc_004AB26E:
    Push(c, 0x0u);  // 004AB26E push 0x00
    Push(c, c.eax);  // 004AB270 push eax
    Push(c, c.esi);  // 004AB271 push esi
    Push(c, 0x0u);  // 004AB272 push 0x00
    Push(c, 0x0u);  // 004AB274 push 0x00
    Push(c, 0x0u);  // 004AB276 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004AB27E);  // 004AB278 call [0x0092216C]
    c.ecx = R32(0x921D04u);  // 004AB27E mov ecx, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 004AB284 add esp, 0x18
    if (c.ecx != 0) {  // 004AB289 jz 0x004AB290
        c.ecx = c.ecx + 0x4u;  // 004AB28B add ecx, 0x04
        goto loc_004AB292;  // 004AB28E jmp 0x004AB292
    }
    c.ecx = 0u;  // 004AB290 xor ecx, ecx
loc_004AB292:
    c.eax = 0x65F03996u;  // 004AB292 mov eax, 0x65F03996
    Push(c, c.eax);  // 004AB297 push eax
    Push(c, c.ecx);  // 004AB298 push ecx
    c.ecx = R32(c.ecx);  // 004AB299 mov ecx, [ecx]
    c.eax = c.esp;  // 004AB29B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004AB29D mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 004AB2A1 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004AB2A8);  // 004AB2A3 call 0x0011E570
    Push(c, 0x3DCCCCCDu);  // 004AB2A8 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004AB2B2);  // 004AB2AD call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004AB2B2 add esp, 0x0C
    c.eax = 0xD786B4Cu;  // 004AB2B5 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004AB2BA push eax
    Push(c, c.ecx);  // 004AB2BB push ecx
    c.ecx = c.esp;  // 004AB2BC mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004AB2BE mov [esp+0x20], esp
    Push(c, 0x7FC980u);  // 004AB2C2 push 0x7FC980
    CallAt(c, 0x0011EB50, 0x004AB2CC);  // 004AB2C7 call 0x0011EB50
    CallAt(c, 0x00474830, 0x004AB2D1);  // 004AB2CC call 0x00474830
    CallAt(c, 0x001A4540, 0x004AB2D6);  // 004AB2D1 call 0x001A4540
    c.esp = c.esp + 0x4u;  // 004AB2D6 add esp, 0x04
    c.eax = c.esp;  // 004AB2D9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004AB2DB mov [esp+0x1C], esp
    W8(c.eax, uint8_t(0x1u));  // 004AB2DF mov byte ptr [eax], 0x01
    CallAt(c, 0x004753A0, 0x004AB2E7);  // 004AB2E2 call 0x004753A0
    LoadSS(c, 0, R32(0x83EBF8u));  // 004AB2E7 movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x1Cu, c.esp);  // 004AB2EF mov [esp+0x1C], esp
    c.eax = c.esp;  // 004AB2F3 mov eax, esp
    Push(c, c.ecx);  // 004AB2F5 push ecx
    c.ecx = c.esp;  // 004AB2F6 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004AB2F8 mov [esp+0x20], esp
    Push(c, 0x7FC74Cu);  // 004AB2FC push 0x7FC74C
    W32(c.eax, c.xmm[0].u[0]);  // 004AB301 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x004AB30A);  // 004AB305 call 0x0011EB50
    CallAt(c, 0x0047D7A0, 0x004AB30F);  // 004AB30A call 0x0047D7A0
    c.esp = c.esp + 0x8u;  // 004AB30F add esp, 0x08
    Push(c, 0x7F94F8u);  // 004AB312 push 0x7F94F8
    c.ecx = c.esp + 0x14u;  // 004AB317 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004AB320);  // 004AB31B call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 004AB320 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004AB324 push edx
    W32(c.esp + 0x2Cu, 0x5u);  // 004AB325 mov dword ptr [esp+0x2C], 0x05
    CallAt(c, R32(0x922494u), 0x004AB333);  // 004AB32D call [0x00922494]
    Push(c, c.eax);  // 004AB333 push eax
    CallAt(c, 0x0011E780, 0x004AB339);  // 004AB334 call 0x0011E780
    c.esp = c.esp + 0x8u;  // 004AB339 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004AB33C lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 004AB340 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004AB349);  // 004AB344 call 0x0011D640
    Push(c, 0x7FC970u);  // 004AB349 push 0x7FC970
    c.ecx = c.esp + 0x14u;  // 004AB34E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004AB357);  // 004AB352 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 004AB357 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x28u, 0x6u);  // 004AB35D mov dword ptr [esp+0x28], 0x06
    if (ua != 0) {  // 004AB365 jz 0x004AB36C
        c.eax = c.eax + 0x6u;  // 004AB367 add eax, 0x06
        goto loc_004AB36E;  // 004AB36A jmp 0x004AB36E
    }
    c.eax = 0u;  // 004AB36C xor eax, eax
loc_004AB36E:
    Push(c, c.eax);  // 004AB36E push eax
    CallAt(c, R32(0x922320u), 0x004AB375);  // 004AB36F call [0x00922320]
    c.esp = c.esp + 0x4u;  // 004AB375 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 004AB378 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 004AB37C mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004AB385);  // 004AB380 call 0x0011D640
    goto loc_004AB38C;  // 004AB385 jmp 0x004AB38C
loc_004AB387:
    CallAt(c, 0x004664D0, 0x004AB38C);  // 004AB387 call 0x004664D0
loc_004AB38C:
    Push(c, 0x7FA17Cu);  // 004AB38C push 0x7FA17C
    c.ecx = c.esp + 0x14u;  // 004AB391 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004AB39A);  // 004AB395 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004AB39A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004AB39F push eax
    Push(c, c.ecx);  // 004AB3A0 push ecx
    W32(c.esp + 0x20u, c.esp);  // 004AB3A1 mov [esp+0x20], esp
    c.esi = c.esp;  // 004AB3A5 mov esi, esp
    Push(c, 0x0u);  // 004AB3A7 push 0x00
    Push(c, 0x0u);  // 004AB3A9 push 0x00
    Push(c, 0x0u);  // 004AB3AB push 0x00
    c.eax = c.esp + 0x24u;  // 004AB3AD lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004AB3B1 push 0xD786B4C
    Push(c, c.eax);  // 004AB3B6 push eax
    W32(c.esp + 0x44u, 0x7u);  // 004AB3B7 mov dword ptr [esp+0x44], 0x07
    CallAt(c, R32(0x9221C4u), 0x004AB3C5);  // 004AB3BF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004AB3C5 add esp, 0x14
    W32(c.esi, c.eax);  // 004AB3C8 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004AB3CF);  // 004AB3CA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004AB3CF add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004AB3D2 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 004AB3D6 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004AB3DF);  // 004AB3DA call 0x0011D640
    c.ecx = R32(0x921D04u);  // 004AB3DF mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x85Cu);  // 004AB3E5 mov eax, [ecx+0x85C]
    Push(c, c.eax);  // 004AB3EB push eax
    CallAt(c, R32(0x922540u), 0x004AB3F2);  // 004AB3EC call [0x00922540]
    c.edx = R32(0x921D04u);  // 004AB3F2 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x948u);  // 004AB3F8 mov eax, [edx+0x948]
    Push(c, c.eax);  // 004AB3FE push eax
    CallAt(c, R32(0x922540u), 0x004AB405);  // 004AB3FF call [0x00922540]
    c.esp = c.esp + 0x8u;  // 004AB405 add esp, 0x08
    Push(c, 0x7FC95Cu);  // 004AB408 push 0x7FC95C
    c.ecx = c.esp + 0x14u;  // 004AB40D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004AB416);  // 004AB411 call 0x0011EB50
    Push(c, 0x0u);  // 004AB416 push 0x00
    Push(c, 0x0u);  // 004AB418 push 0x00
    Push(c, 0x0u);  // 004AB41A push 0x00
    c.eax = c.esp + 0x1Cu;  // 004AB41C lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004AB420 push 0xD786B4C
    Push(c, c.eax);  // 004AB425 push eax
    W32(c.esp + 0x3Cu, 0x8u);  // 004AB426 mov dword ptr [esp+0x3C], 0x08
    CallAt(c, R32(0x9221C4u), 0x004AB434);  // 004AB42E call [0x009221C4]
    c.ecx = R32(0x921D04u);  // 004AB434 mov ecx, [0x00921D04]
    W32(c.ecx + 0x7F0u, c.eax);  // 004AB43A mov [ecx+0x7F0], eax
    c.esp = c.esp + 0x14u;  // 004AB440 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004AB443 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 004AB447 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004AB450);  // 004AB44B call 0x0011D640
    Push(c, 0x7FC94Cu);  // 004AB450 push 0x7FC94C
    c.ecx = c.esp + 0x1Cu;  // 004AB455 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004AB45E);  // 004AB459 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 004AB45E push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004AB463 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0x9u);  // 004AB467 mov dword ptr [esp+0x2C], 0x09
    CallAt(c, 0x0011EB50, 0x004AB474);  // 004AB46F call 0x0011EB50
    Push(c, 0x7FC93Cu);  // 004AB474 push 0x7FC93C
    c.ecx = c.esp + 0x14u;  // 004AB479 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0xAu));  // 004AB47D mov byte ptr [esp+0x2C], 0x0A
    CallAt(c, 0x0011EB50, 0x004AB487);  // 004AB482 call 0x0011EB50
    Push(c, 0x0u);  // 004AB487 push 0x00
    Push(c, 0x0u);  // 004AB489 push 0x00
    Push(c, 0x0u);  // 004AB48B push 0x00
    c.edx = c.esp + 0x24u;  // 004AB48D lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004AB491 push 0xD786B4C
    Push(c, c.edx);  // 004AB496 push edx
    W8(c.esp + 0x3Cu, uint8_t(0xBu));  // 004AB497 mov byte ptr [esp+0x3C], 0x0B
    CallAt(c, R32(0x9221C4u), 0x004AB4A2);  // 004AB49C call [0x009221C4]
    c.ebx = R32(0x922E84u);  // 004AB4A2 mov ebx, [0x00922E84]
    Push(c, 0x0u);  // 004AB4A8 push 0x00
    c.ebp = c.eax;  // 004AB4AA mov ebp, eax
    Push(c, 0x0u);  // 004AB4AC push 0x00
    c.eax = c.esp + 0x30u;  // 004AB4AE lea eax, [esp+0x30]
    Push(c, c.eax);  // 004AB4B2 push eax
    c.ecx = c.esp + 0x30u;  // 004AB4B3 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004AB4B7 push ecx
    CallAt(c, R32(0x9221CCu), 0x004AB4BE);  // 004AB4B8 call [0x009221CC]
    c.esi = c.eax;  // 004AB4BE mov esi, eax
    c.esp = c.esp + 0x24u;  // 004AB4C0 add esp, 0x24
    if (c.esi == c.edi) {  // 004AB4C5 jnz 0x004AB4C9
        c.esi = 0u;  // 004AB4C7 xor esi, esi
    }
    c.ecx = R32(0x921D04u);  // 004AB4C9 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x8D0u);  // 004AB4CF mov eax, [ecx+0x8D0]
    c.ecx = c.ecx + 0x8C8u;  // 004AB4D5 add ecx, 0x8C8
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.ecx);  // 004AB4DD mov [esp+0x1C], ecx
    if (int32_t(ua) != 0) {  // 004AB4E1 jbe 0x004AB4E7
        c.eax = R32(c.ecx);  // 004AB4E3 mov eax, [ecx]
        goto loc_004AB4F6;  // 004AB4E5 jmp 0x004AB4F6
    }
    Push(c, 0x4u);  // 004AB4E7 push 0x04
    Push(c, 0x1u);  // 004AB4E9 push 0x01
    CallAt(c, 0x00015A90, 0x004AB4F0);  // 004AB4EB call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 004AB4F0 mov edx, [esp+0x1C]
    c.eax = R32(c.edx);  // 004AB4F4 mov eax, [edx]
loc_004AB4F6:
    c.ecx = R32(0x922EB4u);  // 004AB4F6 mov ecx, [0x00922EB4]
    c.eax = R32(c.eax);  // 004AB4FC mov eax, [eax]
    LoadSS(c, 0, R32(0x83EDA4u));  // 004AB4FE movss xmm0, dword ptr [0x0083EDA4]
    Push(c, c.ecx);  // 004AB506 push ecx
    Push(c, c.ecx);  // 004AB507 push ecx
    c.ecx = c.esp;  // 004AB508 mov ecx, esp
    W32(c.ecx, c.xmm[0].u[0]);  // 004AB50A movss [ecx], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 004AB50E movss xmm0, dword ptr [0x0083EB68]
    Push(c, c.ecx);  // 004AB516 push ecx
    c.ecx = c.esp;  // 004AB517 mov ecx, esp
    Push(c, c.ecx);  // 004AB519 push ecx
    W32(c.ecx, c.ebp);  // 004AB51A mov [ecx], ebp
    c.ecx = c.esp;  // 004AB51C mov ecx, esp
    Push(c, c.ecx);  // 004AB51E push ecx
    W32(c.ecx, c.xmm[0].u[0]);  // 004AB51F movss [ecx], xmm0
    c.ecx = c.esp;  // 004AB523 mov ecx, esp
    Push(c, c.esi);  // 004AB525 push esi
    W32(c.ecx, c.ebx);  // 004AB526 mov [ecx], ebx
    Push(c, c.ecx);  // 004AB528 push ecx
    c.ecx = c.esp;  // 004AB529 mov ecx, esp
    W32(c.ecx, c.eax);  // 004AB52B mov [ecx], eax
    CallAt(c, 0x004906C0, 0x004AB532);  // 004AB52D call 0x004906C0
    c.esp = c.esp + 0x1Cu;  // 004AB532 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 004AB535 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0xAu));  // 004AB539 mov byte ptr [esp+0x28], 0x0A
    CallAt(c, 0x0011D640, 0x004AB543);  // 004AB53E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004AB543 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x9u));  // 004AB547 mov byte ptr [esp+0x28], 0x09
    CallAt(c, 0x0011D640, 0x004AB551);  // 004AB54C call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004AB551 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edi);  // 004AB555 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004AB55E);  // 004AB559 call 0x0011D640
    Push(c, c.ecx);  // 004AB55E push ecx
    c.eax = c.esp;  // 004AB55F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004AB561 mov [esp+0x1C], esp
    W8(c.eax, uint8_t(0x0u));  // 004AB565 mov byte ptr [eax], 0x00
    CallAt(c, 0x004753A0, 0x004AB56D);  // 004AB568 call 0x004753A0
    LoadSS(c, 0, R32(0x83EB24u));  // 004AB56D movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x1Cu, c.esp);  // 004AB575 mov [esp+0x1C], esp
    c.eax = c.esp;  // 004AB579 mov eax, esp
    Push(c, c.ecx);  // 004AB57B push ecx
    c.ecx = c.esp;  // 004AB57C mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004AB57E mov [esp+0x20], esp
    Push(c, 0x7FC924u);  // 004AB582 push 0x7FC924
    W32(c.eax, c.xmm[0].u[0]);  // 004AB587 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x004AB590);  // 004AB58B call 0x0011EB50
    CallAt(c, 0x0047D7A0, 0x004AB595);  // 004AB590 call 0x0047D7A0
    c.eax = R32(0x921D04u);  // 004AB595 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004AB59A add esp, 0x08
    if (c.eax != 0) {  // 004AB59F jz 0x004AB5A6
        c.eax = c.eax + 0x4u;  // 004AB5A1 add eax, 0x04
        goto loc_004AB5A8;  // 004AB5A4 jmp 0x004AB5A8
    }
    c.eax = 0u;  // 004AB5A6 xor eax, eax
loc_004AB5A8:
    c.eax = R32(c.eax);  // 004AB5A8 mov eax, [eax]
    Push(c, 0x80DD7E8u);  // 004AB5AA push 0x80DD7E8
    Push(c, c.eax);  // 004AB5AF push eax
    CallAt(c, R32(0x9221A4u), 0x004AB5B6);  // 004AB5B0 call [0x009221A4]
    CallAt(c, 0x004917E0, 0x004AB5BB);  // 004AB5B6 call 0x004917E0
    c.esp = c.esp + 0x4u;  // 004AB5BB add esp, 0x04
    c.ecx = c.esp;  // 004AB5BE mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004AB5C0 mov [esp+0x1C], esp
    Push(c, 0x7FC910u);  // 004AB5C4 push 0x7FC910
    CallAt(c, 0x0011EB50, 0x004AB5CE);  // 004AB5C9 call 0x0011EB50
    CallAt(c, 0x004796D0, 0x004AB5D3);  // 004AB5CE call 0x004796D0
    c.edx = R32(0x921D04u);  // 004AB5D3 mov edx, [0x00921D04]
    c.eax = R32(0x922E84u);  // 004AB5D9 mov eax, [0x00922E84]
    c.esp = c.esp + 0x4u;  // 004AB5DE add esp, 0x04
    Push(c, 0x7FC8F8u);  // 004AB5E1 push 0x7FC8F8
    c.ecx = c.esp + 0x1Cu;  // 004AB5E6 lea ecx, [esp+0x1C]
    W32(c.edx + 0x94Cu, c.eax);  // 004AB5EA mov [edx+0x94C], eax
    CallAt(c, 0x0011EB50, 0x004AB5F5);  // 004AB5F0 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004AB5F5 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004AB5FA push eax
    Push(c, c.ecx);  // 004AB5FB push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004AB5FC mov [esp+0x1C], esp
    c.esi = c.esp;  // 004AB600 mov esi, esp
    Push(c, 0x0u);  // 004AB602 push 0x00
    Push(c, 0x0u);  // 004AB604 push 0x00
    Push(c, 0x0u);  // 004AB606 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 004AB608 lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004AB60C push 0xD786B4C
    Push(c, c.ecx);  // 004AB611 push ecx
    W32(c.esp + 0x44u, 0xCu);  // 004AB612 mov dword ptr [esp+0x44], 0x0C
    CallAt(c, R32(0x9221C4u), 0x004AB620);  // 004AB61A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004AB620 add esp, 0x14
    W32(c.esi, c.eax);  // 004AB623 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004AB62A);  // 004AB625 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004AB62A add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004AB62D lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edi);  // 004AB631 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004AB63A);  // 004AB635 call 0x0011D640
    Push(c, 0x7FAF5Cu);  // 004AB63A push 0x7FAF5C
    c.ecx = c.esp + 0x1Cu;  // 004AB63F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004AB648);  // 004AB643 call 0x0011EB50
    Push(c, c.ecx);  // 004AB648 push ecx
    W32(c.esp + 0x18u, c.esp);  // 004AB649 mov [esp+0x18], esp
    c.esi = c.esp;  // 004AB64D mov esi, esp
    Push(c, 0x0u);  // 004AB64F push 0x00
    Push(c, 0x0u);  // 004AB651 push 0x00
    Push(c, 0x0u);  // 004AB653 push 0x00
    c.edx = c.esp + 0x28u;  // 004AB655 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004AB659 push 0xD786B4C
    Push(c, c.edx);  // 004AB65E push edx
    W32(c.esp + 0x40u, 0xDu);  // 004AB65F mov dword ptr [esp+0x40], 0x0D
    CallAt(c, R32(0x9221C4u), 0x004AB66D);  // 004AB667 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004AB66D add esp, 0x14
    W32(c.esi, c.eax);  // 004AB670 mov [esi], eax
    CallAt(c, 0x004910B0, 0x004AB677);  // 004AB672 call 0x004910B0
    c.esp = c.esp + 0x4u;  // 004AB677 add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 004AB67A lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edi);  // 004AB67E mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004AB687);  // 004AB682 call 0x0011D640
    Push(c, 0x7F90FCu);  // 004AB687 push 0x7F90FC
    c.ecx = c.esp + 0x1Cu;  // 004AB68C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004AB695);  // 004AB690 call 0x0011EB50
    Push(c, c.ecx);  // 004AB695 push ecx
    W32(c.esp + 0x18u, c.esp);  // 004AB696 mov [esp+0x18], esp
    c.esi = c.esp;  // 004AB69A mov esi, esp
    Push(c, 0x0u);  // 004AB69C push 0x00
    Push(c, 0x0u);  // 004AB69E push 0x00
    Push(c, 0x0u);  // 004AB6A0 push 0x00
    c.eax = c.esp + 0x28u;  // 004AB6A2 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004AB6A6 push 0xD786B4C
    Push(c, c.eax);  // 004AB6AB push eax
    W32(c.esp + 0x40u, 0xEu);  // 004AB6AC mov dword ptr [esp+0x40], 0x0E
    CallAt(c, R32(0x9221C4u), 0x004AB6BA);  // 004AB6B4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004AB6BA add esp, 0x14
    W32(c.esi, c.eax);  // 004AB6BD mov [esi], eax
    CallAt(c, 0x0046B610, 0x004AB6C4);  // 004AB6BF call 0x0046B610
    c.esp = c.esp + 0x4u;  // 004AB6C4 add esp, 0x04
    W32(c.esp + 0x28u, c.edi);  // 004AB6C7 mov [esp+0x28], edi
    c.ecx = c.esp + 0x18u;  // 004AB6CB lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x004AB6D4);  // 004AB6CF call 0x0011D640
    Push(c, 0x7F94F8u);  // 004AB6D4 push 0x7F94F8
    c.ecx = c.esp + 0x1Cu;  // 004AB6D9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004AB6E2);  // 004AB6DD call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 004AB6E2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004AB6E6 push ecx
    W32(c.esp + 0x2Cu, 0xFu);  // 004AB6E7 mov dword ptr [esp+0x2C], 0x0F
    CallAt(c, R32(0x922494u), 0x004AB6F5);  // 004AB6EF call [0x00922494]
    Push(c, 0xBF800000u);  // 004AB6F5 push 0xBF800000
    Push(c, c.eax);  // 004AB6FA push eax
    CallAt(c, R32(0x9224A4u), 0x004AB701);  // 004AB6FB call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004AB701 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 004AB704 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edi);  // 004AB708 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004AB711);  // 004AB70C call 0x0011D640
    Push(c, 0x7F94F8u);  // 004AB711 push 0x7F94F8
    c.ecx = c.esp + 0x1Cu;  // 004AB716 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004AB71F);  // 004AB71A call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 004AB71F lea edx, [esp+0x18]
    Push(c, c.edx);  // 004AB723 push edx
    W32(c.esp + 0x2Cu, 0x10u);  // 004AB724 mov dword ptr [esp+0x2C], 0x10
    CallAt(c, R32(0x922494u), 0x004AB732);  // 004AB72C call [0x00922494]
    Push(c, c.eax);  // 004AB732 push eax
    CallAt(c, 0x0011E7C0, 0x004AB738);  // 004AB733 call 0x0011E7C0
    c.esp = c.esp + 0x8u;  // 004AB738 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004AB73B lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edi);  // 004AB73F mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004AB748);  // 004AB743 call 0x0011D640
    Push(c, 0x7FAFC8u);  // 004AB748 push 0x7FAFC8
    c.ecx = c.esp + 0x1Cu;  // 004AB74D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004AB756);  // 004AB751 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 004AB756 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004AB75A push eax
    W32(c.esp + 0x2Cu, 0x11u);  // 004AB75B mov dword ptr [esp+0x2C], 0x11
    CallAt(c, R32(0x922494u), 0x004AB769);  // 004AB763 call [0x00922494]
    Push(c, 0x0u);  // 004AB769 push 0x00
    Push(c, c.eax);  // 004AB76B push eax
    CallAt(c, R32(0x9224A4u), 0x004AB772);  // 004AB76C call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004AB772 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 004AB775 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edi);  // 004AB779 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004AB782);  // 004AB77D call 0x0011D640
    Push(c, 0x7FAFC8u);  // 004AB782 push 0x7FAFC8
    c.ecx = c.esp + 0x20u;  // 004AB787 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004AB790);  // 004AB78B call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 004AB790 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004AB794 push ecx
    W32(c.esp + 0x2Cu, 0x12u);  // 004AB795 mov dword ptr [esp+0x2C], 0x12
    CallAt(c, R32(0x922494u), 0x004AB7A3);  // 004AB79D call [0x00922494]
    Push(c, c.eax);  // 004AB7A3 push eax
    CallAt(c, 0x0011E780, 0x004AB7A9);  // 004AB7A4 call 0x0011E780
    c.esp = c.esp + 0x8u;  // 004AB7A9 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004AB7AC lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.edi);  // 004AB7B0 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004AB7B9);  // 004AB7B4 call 0x0011D640
    CallAt(c, 0x004A50B0, 0x004AB7BE);  // 004AB7B9 call 0x004A50B0
    c.ecx = R32(c.esp + 0x20u);  // 004AB7BE mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 004AB7C2 pop edi
    c.esi = Pop(c);  // 004AB7C3 pop esi
    c.ebp = Pop(c);  // 004AB7C4 pop ebp
    W32(c.fs_base, c.ecx);  // 004AB7C5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004AB7CC pop ebx
    c.esp = c.esp + 0x1Cu;  // 004AB7CD add esp, 0x1C
    return Ret(c);  // 004AB7D0 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0047F820) { decomp::BroLvl_oran_Event2TowerPanzerGuy_WaitLoop_47F820(ctx); }
DECOMP_FUNC(004853F0) { decomp::BroLvl_oran_StukaAttackRun_WaitTillLoop_4853F0(ctx); }
DECOMP_FUNC(00491CA0) { decomp::BroLvl_oran_Event5Motorpool_WaitTill_491CA0(ctx); }
DECOMP_FUNC(00493090) { decomp::BroLvl_oran_Event7Door_WaitTillLoop_493090(ctx); }
DECOMP_FUNC(004938C0) { decomp::BroLvl_oran_Event3Barracks_WaitTillLoop_4938C0(ctx); }
DECOMP_FUNC(004A25D0) { decomp::BroLvl_oran_AttachVehicleDrones_RunOn_4A25D0(ctx); }
DECOMP_FUNC(004A758A) { decomp::BroLvl_oran_CheckpointHangars_WaitOnObjectLoop_4A758A(ctx); }
DECOMP_FUNC(004A89F0) { decomp::BroLvl_oran_CheckpointControlTower_WaitOnObjectLoop_4A89F0(ctx); }
DECOMP_FUNC(004AAD10) { decomp::BroLvl_oran_Event4SupplyDepot_WaitTill_4AAD10(ctx); }
