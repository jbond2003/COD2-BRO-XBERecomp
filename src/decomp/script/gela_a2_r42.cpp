// script / GELA mission section, agent 2 round 42: gela level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_gela_HanomagBredaMg (005BA7C0): calls the script interface's GScr_SpawnTurret ("bm37_tripod", "misc_mg42"), ScrField_mgturret (2 times), ScrField_script_delay_min, ScrField_mgturret, ScrField_script_delay_max, ScrField_mgturret, ScrField_script_burst_min, ScrField_mgturret, ScrField_script_burst_max, ScrField_mgturret, the script interface's Turret_SetF54, ScrField_mgturret ("axis"), the script interface's GScr_Turret_SetTeam, ScrField_mgturret, the script interface's Turret_SetTarget, ScrField_mgturret, the script interface's GScr_Turret_MakeUnusable, the script interface's GScr_FindZone ("gela_zone20"), ScrField_mgturret ("w_itmg"), the script interface's GScr_SetModel, ScrField_mgturret ("tag_barrel"), the script interface's GScr_LinkToTagWithOffset, the script interface's ScrEnt_GetAngles, ScrField_mgturret, the script interface's ScrEnt_SetAngles, ScrField_mgturret, the script interface's GScr_Turret_SetMode, the script interface's GScr_GetEntArray ("hanomag_gunner"), the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetHealth, the script interface's ScrSentient_SetInt_30, the script interface's GScr_IsAlive, the script interface's GScr_LinkToTagWithOffset ("tag_gunner"), Scr_Wait, the script interface's GScr_IsAlive, ScrField_mgturret, the script interface's Scr_ActorUseTurret; sets to 1 the byte +0x68 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_HanomagBredaMg(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BA7C0 push 0xFFFFFFFF
    Push(c, 0x34ECD4u);  // 005BA7C2 push 0x34ECD4
    c.eax = R32(c.fs_base);  // 005BA7C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BA7CD push eax
    W32(c.fs_base, c.esp);  // 005BA7CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 005BA7D5 sub esp, 0x40
    Push(c, c.ebx);  // 005BA7D8 push ebx
    Push(c, c.ebp);  // 005BA7D9 push ebp
    Push(c, c.esi);  // 005BA7DA push esi
    Push(c, c.edi);  // 005BA7DB push edi
    Push(c, 0x808ABCu);  // 005BA7DC push 0x808ABC
    c.ecx = c.esp + 0x18u;  // 005BA7E1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005BA7EA);  // 005BA7E5 call 0x0011EB50
    Push(c, 0x839E80u);  // 005BA7EA push 0x839E80
    c.ecx = c.esp + 0x14u;  // 005BA7EF lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, 0x0u);  // 005BA7F3 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011EB50, 0x005BA800);  // 005BA7FB call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005BA800 xorps xmm0, xmm0
    Push(c, 0x0u);  // 005BA803 push 0x00
    c.eax = c.esp + 0x18u;  // 005BA805 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005BA809 push eax
    c.ecx = c.esp + 0x28u;  // 005BA80A lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005BA80E push ecx
    c.edx = c.esp + 0x1Cu;  // 005BA80F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005BA813 push edx
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 005BA814 mov byte ptr [esp+0x68], 0x01
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005BA819 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005BA81F movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005BA825 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922300u), 0x005BA831);  // 005BA82B call [0x00922300]
    c.esi = R32(c.esp + 0x70u);  // 005BA831 mov esi, [esp+0x70]
    c.esp = c.esp + 0xCu;  // 005BA835 add esp, 0x0C
    c.edi = c.eax;  // 005BA838 mov edi, eax
    c.eax = c.esp;  // 005BA83A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005BA83C mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 005BA840 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005BA847);  // 005BA842 call 0x0012D8B0
    c.esp = c.esp + 0x4u;  // 005BA847 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 005BA84A lea ecx, [esp+0x10]
    W32(c.eax, c.edi);  // 005BA84E mov [eax], edi
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 005BA850 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x005BA85A);  // 005BA855 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 005BA85A or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 005BA85D lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.edi);  // 005BA861 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x005BA86A);  // 005BA865 call 0x0011D640
    Push(c, c.ecx);  // 005BA86A push ecx
    c.eax = c.esp;  // 005BA86B mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 005BA86D mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 005BA871 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005BA878);  // 005BA873 call 0x0012D8B0
    c.eax = R32(c.eax);  // 005BA878 mov eax, [eax]
    c.ecx = c.esp;  // 005BA87A mov ecx, esp
    W32(c.esp + 0x64u, c.esp);  // 005BA87C mov [esp+0x64], esp
    W32(c.ecx, c.eax);  // 005BA880 mov [ecx], eax
    CallAt(c, 0x001904F0, 0x005BA887);  // 005BA882 call 0x001904F0
    LoadSS(c, 0, R32(0x83EB20u));  // 005BA887 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax, c.xmm[0].u[0]);  // 005BA88F movss [eax], xmm0
    c.eax = c.esp;  // 005BA893 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 005BA895 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 005BA899 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005BA8A0);  // 005BA89B call 0x0012D8B0
    c.edx = R32(c.eax);  // 005BA8A0 mov edx, [eax]
    c.ecx = c.esp;  // 005BA8A2 mov ecx, esp
    W32(c.esp + 0x64u, c.esp);  // 005BA8A4 mov [esp+0x64], esp
    W32(c.ecx, c.edx);  // 005BA8A8 mov [ecx], edx
    CallAt(c, 0x0018FB10, 0x005BA8AF);  // 005BA8AA call 0x0018FB10
    LoadSS(c, 0, R32(0x7BD0C8u));  // 005BA8AF movss xmm0, dword ptr [0x007BD0C8]
    W32(c.eax, c.xmm[0].u[0]);  // 005BA8B7 movss [eax], xmm0
    c.eax = c.esp;  // 005BA8BB mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 005BA8BD mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 005BA8C1 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005BA8C8);  // 005BA8C3 call 0x0012D8B0
    c.eax = R32(c.eax);  // 005BA8C8 mov eax, [eax]
    c.ecx = c.esp;  // 005BA8CA mov ecx, esp
    W32(c.esp + 0x64u, c.esp);  // 005BA8CC mov [esp+0x64], esp
    W32(c.ecx, c.eax);  // 005BA8D0 mov [ecx], eax
    CallAt(c, 0x00194630, 0x005BA8D7);  // 005BA8D2 call 0x00194630
    LoadSS(c, 0, R32(0x7BD0C8u));  // 005BA8D7 movss xmm0, dword ptr [0x007BD0C8]
    W32(c.eax, c.xmm[0].u[0]);  // 005BA8DF movss [eax], xmm0
    c.eax = c.esp;  // 005BA8E3 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 005BA8E5 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 005BA8E9 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005BA8F0);  // 005BA8EB call 0x0012D8B0
    W32(c.esp + 0x64u, c.esp);  // 005BA8F0 mov [esp+0x64], esp
    c.edx = R32(c.eax);  // 005BA8F4 mov edx, [eax]
    c.ecx = c.esp;  // 005BA8F6 mov ecx, esp
    W32(c.ecx, c.edx);  // 005BA8F8 mov [ecx], edx
    CallAt(c, 0x00193310, 0x005BA8FF);  // 005BA8FA call 0x00193310
    LoadSS(c, 0, R32(0x83ECE8u));  // 005BA8FF movss xmm0, dword ptr [0x0083ECE8]
    W32(c.eax, c.xmm[0].u[0]);  // 005BA907 movss [eax], xmm0
    c.eax = c.esp;  // 005BA90B mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 005BA90D mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 005BA911 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005BA918);  // 005BA913 call 0x0012D8B0
    c.eax = R32(c.eax);  // 005BA918 mov eax, [eax]
    Push(c, 0x3DCCCCCDu);  // 005BA91A push 0x3DCCCCCD
    Push(c, c.eax);  // 005BA91F push eax
    CallAt(c, R32(0x9225A4u), 0x005BA926);  // 005BA920 call [0x009225A4]
    c.esp = c.esp + 0xCu;  // 005BA926 add esp, 0x0C
    Push(c, 0x83208Cu);  // 005BA929 push 0x83208C
    c.ecx = c.esp + 0x64u;  // 005BA92E lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x005BA937);  // 005BA932 call 0x0011EB50
    Push(c, c.ecx);  // 005BA937 push ecx
    c.eax = c.esp;  // 005BA938 mov eax, esp
    W32(c.esp + 0x5Cu, 0x2u);  // 005BA93A mov dword ptr [esp+0x5C], 0x02
    W32(c.esp + 0x20u, c.esp);  // 005BA942 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 005BA946 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005BA94D);  // 005BA948 call 0x0012D8B0
    c.eax = R32(c.eax);  // 005BA94D mov eax, [eax]
    c.ecx = c.esp + 0x64u;  // 005BA94F lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 005BA953 push ecx
    Push(c, c.eax);  // 005BA954 push eax
    CallAt(c, R32(0x922598u), 0x005BA95B);  // 005BA955 call [0x00922598]
    c.esp = c.esp + 0xCu;  // 005BA95B add esp, 0x0C
    c.ecx = c.esp + 0x60u;  // 005BA95E lea ecx, [esp+0x60]
    W32(c.esp + 0x58u, c.edi);  // 005BA962 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x005BA96B);  // 005BA966 call 0x0011D640
    Push(c, c.ecx);  // 005BA96B push ecx
    c.eax = c.esp;  // 005BA96C mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 005BA96E mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 005BA972 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005BA979);  // 005BA974 call 0x0012D8B0
    c.edx = R32(0x921EBCu);  // 005BA979 mov edx, [0x00921EBC]
    c.ecx = R32(c.edx + 0x7F8u);  // 005BA97F mov ecx, [edx+0x7F8]
    c.eax = R32(c.eax);  // 005BA985 mov eax, [eax]
    Push(c, c.ecx);  // 005BA987 push ecx
    Push(c, c.eax);  // 005BA988 push eax
    CallAt(c, R32(0x922590u), 0x005BA98F);  // 005BA989 call [0x00922590]
    c.esp = c.esp + 0x8u;  // 005BA98F add esp, 0x08
    c.eax = c.esp;  // 005BA992 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 005BA994 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 005BA998 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005BA99F);  // 005BA99A call 0x0012D8B0
    c.eax = R32(c.eax);  // 005BA99F mov eax, [eax]
    Push(c, c.eax);  // 005BA9A1 push eax
    CallAt(c, R32(0x9225A0u), 0x005BA9A8);  // 005BA9A2 call [0x009225A0]
    c.esp = c.esp + 0x8u;  // 005BA9A8 add esp, 0x08
    Push(c, 0x808AB0u);  // 005BA9AB push 0x808AB0
    c.ecx = c.esp + 0x64u;  // 005BA9B0 lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x005BA9B9);  // 005BA9B4 call 0x0011EB50
    c.eax = c.esp + 0x60u;  // 005BA9B9 lea eax, [esp+0x60]
    Push(c, c.eax);  // 005BA9BD push eax
    W32(c.esp + 0x5Cu, 0x3u);  // 005BA9BE mov dword ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x922494u), 0x005BA9CC);  // 005BA9C6 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 005BA9CC add esp, 0x04
    c.ecx = c.esp + 0x60u;  // 005BA9CF lea ecx, [esp+0x60]
    c.ebp = c.eax;  // 005BA9D3 mov ebp, eax
    W32(c.esp + 0x58u, c.edi);  // 005BA9D5 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x005BA9DE);  // 005BA9D9 call 0x0011D640
    Push(c, 0x808AA8u);  // 005BA9DE push 0x808AA8
    c.ecx = c.esp + 0x64u;  // 005BA9E3 lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x005BA9EC);  // 005BA9E7 call 0x0011EB50
    Push(c, c.ecx);  // 005BA9EC push ecx
    c.eax = c.esp;  // 005BA9ED mov eax, esp
    W32(c.esp + 0x5Cu, 0x4u);  // 005BA9EF mov dword ptr [esp+0x5C], 0x04
    W32(c.esp + 0x20u, c.esp);  // 005BA9F7 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 005BA9FB mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005BAA02);  // 005BA9FD call 0x0012D8B0
    c.eax = R32(c.eax);  // 005BAA02 mov eax, [eax]
    Push(c, c.ebp);  // 005BAA04 push ebp
    c.ecx = c.esp + 0x68u;  // 005BAA05 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 005BAA09 push ecx
    Push(c, c.eax);  // 005BAA0A push eax
    CallAt(c, R32(0x922548u), 0x005BAA11);  // 005BAA0B call [0x00922548]
    c.esp = c.esp + 0x10u;  // 005BAA11 add esp, 0x10
    c.ecx = c.esp + 0x60u;  // 005BAA14 lea ecx, [esp+0x60]
    W32(c.esp + 0x58u, c.edi);  // 005BAA18 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x005BAA21);  // 005BAA1C call 0x0011D640
    Push(c, 0x838A28u);  // 005BAA21 push 0x838A28
    c.ecx = c.esp + 0x64u;  // 005BAA26 lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x005BAA2F);  // 005BAA2A call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005BAA2F xorps xmm0, xmm0
    Push(c, c.ecx);  // 005BAA32 push ecx
    c.eax = c.esp;  // 005BAA33 mov eax, esp
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005BAA35 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005BAA3B movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005BAA41 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005BAA47 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005BAA4D movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005BAA53 movss [esp+0x38], xmm0
    W32(c.esp + 0x5Cu, 0x5u);  // 005BAA59 mov dword ptr [esp+0x5C], 0x05
    W32(c.esp + 0x20u, c.esp);  // 005BAA61 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 005BAA65 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005BAA6C);  // 005BAA67 call 0x0012D8B0
    c.eax = R32(c.eax);  // 005BAA6C mov eax, [eax]
    Push(c, 0x0u);  // 005BAA6E push 0x00
    c.edx = c.esp + 0x28u;  // 005BAA70 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005BAA74 push edx
    c.ecx = c.esp + 0x38u;  // 005BAA75 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005BAA79 push ecx
    c.edx = c.esp + 0x70u;  // 005BAA7A lea edx, [esp+0x70]
    Push(c, c.edx);  // 005BAA7E push edx
    Push(c, c.esi);  // 005BAA7F push esi
    Push(c, c.eax);  // 005BAA80 push eax
    CallAt(c, R32(0x9224F4u), 0x005BAA87);  // 005BAA81 call [0x009224F4]
    c.esp = c.esp + 0x1Cu;  // 005BAA87 add esp, 0x1C
    c.ecx = c.esp + 0x60u;  // 005BAA8A lea ecx, [esp+0x60]
    W32(c.esp + 0x58u, c.edi);  // 005BAA8E mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x005BAA97);  // 005BAA92 call 0x0011D640
    c.eax = c.esp + 0x20u;  // 005BAA97 lea eax, [esp+0x20]
    Push(c, c.esi);  // 005BAA9B push esi
    Push(c, c.eax);  // 005BAA9C push eax
    CallAt(c, R32(0x922BA0u), 0x005BAAA3);  // 005BAA9D call [0x00922BA0]
    c.ecx = R32(c.eax + 0x8u);  // 005BAAA3 mov ecx, [eax+0x08]
    c.ebp = R32(c.eax);  // 005BAAA6 mov ebp, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 005BAAA8 mov ebx, [eax+0x04]
    c.esp = c.esp + 0x4u;  // 005BAAAB add esp, 0x04
    c.eax = c.esp;  // 005BAAAE mov eax, esp
    W32(c.esp + 0x38u, c.ecx);  // 005BAAB0 mov [esp+0x38], ecx
    W32(c.esp + 0x64u, c.esp);  // 005BAAB4 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 005BAAB8 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005BAABF);  // 005BAABA call 0x0012D8B0
    c.ecx = R32(c.esp + 0x38u);  // 005BAABF mov ecx, [esp+0x38]
    c.esp = c.esp - 0x8u;  // 005BAAC3 sub esp, 0x08
    c.edx = c.esp;  // 005BAAC6 mov edx, esp
    W32(c.edx, c.ebp);  // 005BAAC8 mov [edx], ebp
    W32(c.edx + 0x4u, c.ebx);  // 005BAACA mov [edx+0x04], ebx
    W32(c.edx + 0x8u, c.ecx);  // 005BAACD mov [edx+0x08], ecx
    c.edx = R32(c.eax);  // 005BAAD0 mov edx, [eax]
    Push(c, c.edx);  // 005BAAD2 push edx
    CallAt(c, R32(0x922BA4u), 0x005BAAD9);  // 005BAAD3 call [0x00922BA4]
    c.esp = c.esp + 0xCu;  // 005BAAD9 add esp, 0x0C
    c.eax = c.esp;  // 005BAADC mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 005BAADE mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 005BAAE2 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005BAAE9);  // 005BAAE4 call 0x0012D8B0
    c.eax = R32(c.eax);  // 005BAAE9 mov eax, [eax]
    Push(c, 0xAD76F051u);  // 005BAAEB push 0xAD76F051
    Push(c, c.eax);  // 005BAAF0 push eax
    CallAt(c, R32(0x922584u), 0x005BAAF7);  // 005BAAF1 call [0x00922584]
    c.esp = c.esp + 0xCu;  // 005BAAF7 add esp, 0x0C
    Push(c, 0x802DA4u);  // 005BAAFA push 0x802DA4
    c.ecx = c.esp + 0x64u;  // 005BAAFF lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x005BAB08);  // 005BAB03 call 0x0011EB50
    Push(c, 0x0u);  // 005BAB08 push 0x00
    Push(c, 0x0u);  // 005BAB0A push 0x00
    Push(c, 0x0u);  // 005BAB0C push 0x00
    Push(c, 0xD786B4Cu);  // 005BAB0E push 0xD786B4C
    c.eax = c.esp + 0x70u;  // 005BAB13 lea eax, [esp+0x70]
    W32(c.esp + 0x68u, 0x6u);  // 005BAB17 mov dword ptr [esp+0x68], 0x06
    Push(c, c.eax);  // 005BAB1F push eax
    CallAt(c, R32(0x9221C4u), 0x005BAB26);  // 005BAB20 call [0x009221C4]
    c.ecx = R32(0x921EBCu);  // 005BAB26 mov ecx, [0x00921EBC]
    W32(c.ecx + 0x860u, c.eax);  // 005BAB2C mov [ecx+0x860], eax
    c.esp = c.esp + 0x14u;  // 005BAB32 add esp, 0x14
    c.ecx = c.esp + 0x60u;  // 005BAB35 lea ecx, [esp+0x60]
    W32(c.esp + 0x58u, c.edi);  // 005BAB39 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x005BAB42);  // 005BAB3D call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005BAB42 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x860u);  // 005BAB48 mov eax, [edx+0x860]
    Push(c, 0x0u);  // 005BAB4E push 0x00
    Push(c, c.eax);  // 005BAB50 push eax
    CallAt(c, R32(0x922520u), 0x005BAB57);  // 005BAB51 call [0x00922520]
    c.ecx = R32(0x921EBCu);  // 005BAB57 mov ecx, [0x00921EBC]
    W32(c.ecx + 0x860u, c.eax);  // 005BAB5D mov [ecx+0x860], eax
    c.edx = R32(0x921EBCu);  // 005BAB63 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x860u);  // 005BAB69 mov eax, [edx+0x860]
    Push(c, 0x7D0u);  // 005BAB6F push 0x7D0
    Push(c, c.eax);  // 005BAB74 push eax
    CallAt(c, R32(0x922B94u), 0x005BAB7B);  // 005BAB75 call [0x00922B94]
    c.ecx = R32(0x921EBCu);  // 005BAB7B mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x860u);  // 005BAB81 mov edx, [ecx+0x860]
    Push(c, 0x1u);  // 005BAB87 push 0x01
    Push(c, c.edx);  // 005BAB89 push edx
    CallAt(c, R32(0x922E0Cu), 0x005BAB90);  // 005BAB8A call [0x00922E0C]
    c.eax = R32(0x921EBCu);  // 005BAB90 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x860u);  // 005BAB95 mov eax, [eax+0x860]
    Push(c, c.eax);  // 005BAB9B push eax
    CallAt(c, R32(0x922210u), 0x005BABA2);  // 005BAB9C call [0x00922210]
    c.esp = c.esp + 0x1Cu;  // 005BABA2 add esp, 0x1C
    if (c.eax != 0) {  // 005BABA7 jz 0x005BAC1B
        Push(c, 0x7FA47Cu);  // 005BABA9 push 0x7FA47C
        c.ecx = c.esp + 0x1Cu;  // 005BABAE lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x005BABB7);  // 005BABB2 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 005BABB7 xorps xmm0, xmm0
        c.ecx = R32(0x921EBCu);  // 005BABBA mov ecx, [0x00921EBC]
        Push(c, 0x0u);  // 005BABC0 push 0x00
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005BABC2 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005BABC8 movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005BABCE movss [esp+0x44], xmm0
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005BABD4 movss [esp+0x48], xmm0
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005BABDA movss [esp+0x4C], xmm0
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005BABE0 movss [esp+0x50], xmm0
        c.eax = R32(c.ecx + 0x860u);  // 005BABE6 mov eax, [ecx+0x860]
        c.edx = c.esp + 0x3Cu;  // 005BABEC lea edx, [esp+0x3C]
        Push(c, c.edx);  // 005BABF0 push edx
        c.ecx = c.esp + 0x4Cu;  // 005BABF1 lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 005BABF5 push ecx
        c.edx = c.esp + 0x24u;  // 005BABF6 lea edx, [esp+0x24]
        Push(c, c.edx);  // 005BABFA push edx
        Push(c, c.esi);  // 005BABFB push esi
        Push(c, c.eax);  // 005BABFC push eax
        W32(c.esp + 0x70u, 0x7u);  // 005BABFD mov dword ptr [esp+0x70], 0x07
        CallAt(c, R32(0x9224F4u), 0x005BAC0B);  // 005BAC05 call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 005BAC0B add esp, 0x18
        c.ecx = c.esp + 0x18u;  // 005BAC0E lea ecx, [esp+0x18]
        W32(c.esp + 0x58u, c.edi);  // 005BAC12 mov [esp+0x58], edi
        CallAt(c, 0x0011D640, 0x005BAC1B);  // 005BAC16 call 0x0011D640
    }
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x64u)));  // 005BAC1B cvtsi2ss xmm0, [esp+0x64]
    Push(c, c.ecx);  // 005BAC21 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 005BAC22 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x005BAC2C);  // 005BAC27 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005BAC2C mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x860u);  // 005BAC31 mov eax, [eax+0x860]
    Push(c, c.eax);  // 005BAC37 push eax
    CallAt(c, R32(0x922210u), 0x005BAC3E);  // 005BAC38 call [0x00922210]
    c.esp = c.esp + 0x8u;  // 005BAC3E add esp, 0x08
    if (c.eax != 0) {  // 005BAC43 jz 0x005BAC6C
        Push(c, c.ecx);  // 005BAC45 push ecx
        c.eax = c.esp;  // 005BAC46 mov eax, esp
        W32(c.esp + 0x64u, c.esp);  // 005BAC48 mov [esp+0x64], esp
        W32(c.eax, c.esi);  // 005BAC4C mov [eax], esi
        CallAt(c, 0x0012D8B0, 0x005BAC53);  // 005BAC4E call 0x0012D8B0
        c.ecx = R32(c.eax);  // 005BAC53 mov ecx, [eax]
        c.edx = R32(0x921EBCu);  // 005BAC55 mov edx, [0x00921EBC]
        c.eax = R32(c.edx + 0x860u);  // 005BAC5B mov eax, [edx+0x860]
        Push(c, c.ecx);  // 005BAC61 push ecx
        Push(c, c.eax);  // 005BAC62 push eax
        CallAt(c, R32(0x92272Cu), 0x005BAC69);  // 005BAC63 call [0x0092272C]
        c.esp = c.esp + 0xCu;  // 005BAC69 add esp, 0x0C
    }
    c.ecx = R32(c.esp + 0x50u);  // 005BAC6C mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 005BAC70 pop edi
    c.esi = Pop(c);  // 005BAC71 pop esi
    c.ebp = Pop(c);  // 005BAC72 pop ebp
    W32(c.fs_base, c.ecx);  // 005BAC73 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005BAC7A pop ebx
    c.esp = c.esp + 0x4Cu;  // 005BAC7B add esp, 0x4C
    return Ret(c);  // 005BAC7E ret
}

// BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800_EndOn_gela_dyn_vehicles2 (005C3680): calls BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_dyn_vehicles2"), the script interface's Scr_EndOn, the script interface's Scr_RandomInt, the script interface's GScr_SpawnVehicle ("Glider", "ent_event06_ambient1", "p_sta_sicily_v_waco_glider01"), the script interface's GScr_GetVehicleNode ("targetname", "event6_glider_fly_overs1"), the script interface's GScr_SpawnVehicle ("Glider", "ent_event06_ambient2", "p_sta_sicily_v_waco_glider01"), the script interface's GScr_GetVehicleNode ("targetname", "event6_glider_fly_overs2"), the script interface's GScr_SpawnVehicle ("Glider", "ent_event06_ambient3", "p_sta_sicily_v_waco_glider01"), the script interface's GScr_GetVehicleNode ("targetname", "event6_glider_fly_overs3"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's ScrIface_Alloc, the script interface's GScr_SpawnVehicle ("Glider", "ent_event06_ambient3", "p_sta_sicily_v_waco_glider01"), the script interface's GScr_GetVehicleNode ("targetname", "event6_glider_fly_overs4"), the script interface's Scr_CreateThread, the script interface's Ent_SetInList, the script interface's Scr_RandomFloat, Scr_Wait; sets to 1 the bytes +0xDC, +0xD8 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800_EndOn_gela_dyn_vehicles2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C3680 push 0xFFFFFFFF
    Push(c, 0x34F583u);  // 005C3682 push 0x34F583
    c.eax = R32(c.fs_base);  // 005C3687 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C368D push eax
    W32(c.fs_base, c.esp);  // 005C368E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xC0u;  // 005C3695 sub esp, 0xC0
    Push(c, c.ebx);  // 005C369B push ebx
    Push(c, c.ebp);  // 005C369C push ebp
    Push(c, c.esi);  // 005C369D push esi
    Push(c, c.edi);  // 005C369E push edi
    Push(c, c.ecx);  // 005C369F push ecx
    c.ecx = c.esp;  // 005C36A0 mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 005C36A2 mov [esp+0x50], esp
    Push(c, 0x808F34u);  // 005C36A6 push 0x808F34
    CallAt(c, 0x0011EB50, 0x005C36B0);  // 005C36AB call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005C36B5);  // 005C36B0 call 0x005BD800
    c.ebp = c.eax;  // 005C36B5 mov ebp, eax
    c.eax = R32(0x921EBCu);  // 005C36B7 mov eax, [0x00921EBC]
    c.ebx = 0u;  // 005C36BC xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 005C36BE add esp, 0x04
    if (c.eax != c.ebx) {  // 005C36C3 jz 0x005C36CA
        c.eax = c.eax + 0x4u;  // 005C36C5 add eax, 0x04
        goto loc_005C36CC;  // 005C36C8 jmp 0x005C36CC
    }
    c.eax = 0u;  // 005C36CA xor eax, eax
loc_005C36CC:
    c.eax = R32(c.eax);  // 005C36CC mov eax, [eax]
    Push(c, 0xDC2D68F1u);  // 005C36CE push 0xDC2D68F1
    Push(c, c.eax);  // 005C36D3 push eax
    CallAt(c, R32(0x922188u), 0x005C36DA);  // 005C36D4 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 005C36DA add esp, 0x08
    c.edi = c.edi | 0xFFFFFFFFu;  // 005C36DD or edi, 0xFFFFFFFF
loc_005C36E0:
    Push(c, 0x4u);  // 005C36E0 push 0x04
    CallAt(c, R32(0x92222Cu), 0x005C36E8);  // 005C36E2 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 005C36E8 add esp, 0x04
    if (c.eax == c.ebx) {  // 005C36ED jnz 0x005C383C
        Push(c, 0x809578u);  // 005C36F3 push 0x809578
        c.ecx = c.esp + 0x44u;  // 005C36F8 lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x005C3701);  // 005C36FC call 0x0011EB50
        Push(c, 0x809560u);  // 005C3701 push 0x809560
        c.ecx = c.esp + 0x1Cu;  // 005C3706 lea ecx, [esp+0x1C]
        W32(c.esp + 0xDCu, c.ebx);  // 005C370A mov [esp+0xDC], ebx
        CallAt(c, 0x0011EB50, 0x005C3716);  // 005C3711 call 0x0011EB50
        Push(c, 0x80904Cu);  // 005C3716 push 0x80904C
        c.ecx = c.esp + 0x3Cu;  // 005C371B lea ecx, [esp+0x3C]
        W8(c.esp + 0xDCu, uint8_t(0x1u));  // 005C371F mov byte ptr [esp+0xDC], 0x01
        CallAt(c, 0x0011EB50, 0x005C372C);  // 005C3727 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 005C372C xorps xmm0, xmm0
        Push(c, c.ebp);  // 005C372F push ebp
        c.eax = c.esp + 0xBCu;  // 005C3730 lea eax, [esp+0xBC]
        Push(c, c.eax);  // 005C3737 push eax
        c.ecx = c.esp + 0x90u;  // 005C3738 lea ecx, [esp+0x90]
        Push(c, c.ecx);  // 005C373F push ecx
        c.edx = c.esp + 0x4Cu;  // 005C3740 lea edx, [esp+0x4C]
        Push(c, c.edx);  // 005C3744 push edx
        c.eax = c.esp + 0x28u;  // 005C3745 lea eax, [esp+0x28]
        Push(c, c.eax);  // 005C3749 push eax
        c.ecx = c.esp + 0x4Cu;  // 005C374A lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 005C374E push ecx
        W8(c.esp + 0xF0u, uint8_t(0x2u));  // 005C374F mov byte ptr [esp+0xF0], 0x02
        W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 005C3757 movss [esp+0xD0], xmm0
        W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 005C3760 movss [esp+0xD4], xmm0
        W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 005C3769 movss [esp+0xD8], xmm0
        W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 005C3772 movss [esp+0xA0], xmm0
        W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 005C377B movss [esp+0xA4], xmm0
        W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 005C3784 movss [esp+0xA8], xmm0
        CallAt(c, R32(0x9222FCu), 0x005C3793);  // 005C378D call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 005C3793 add esp, 0x18
        c.ecx = c.esp + 0x38u;  // 005C3796 lea ecx, [esp+0x38]
        c.esi = c.eax;  // 005C379A mov esi, eax
        W8(c.esp + 0xD8u, uint8_t(0x1u));  // 005C379C mov byte ptr [esp+0xD8], 0x01
        CallAt(c, 0x0011D640, 0x005C37A9);  // 005C37A4 call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 005C37A9 lea ecx, [esp+0x18]
        W8(c.esp + 0xD8u, uint8_t((c.ebx & 0xFF)));  // 005C37AD mov byte ptr [esp+0xD8], bl
        CallAt(c, 0x0011D640, 0x005C37B9);  // 005C37B4 call 0x0011D640
        c.ecx = c.esp + 0x40u;  // 005C37B9 lea ecx, [esp+0x40]
        W32(c.esp + 0xD8u, c.edi);  // 005C37BD mov [esp+0xD8], edi
        CallAt(c, 0x0011D640, 0x005C37C9);  // 005C37C4 call 0x0011D640
        Push(c, 0x82DDA8u);  // 005C37C9 push 0x82DDA8
        c.ecx = c.esp + 0x4Cu;  // 005C37CE lea ecx, [esp+0x4C]
        CallAt(c, 0x0011EB50, 0x005C37D7);  // 005C37D2 call 0x0011EB50
        Push(c, 0x809544u);  // 005C37D7 push 0x809544
        c.ecx = c.esp + 0x24u;  // 005C37DC lea ecx, [esp+0x24]
        W32(c.esp + 0xDCu, 0x3u);  // 005C37E0 mov dword ptr [esp+0xDC], 0x03
        CallAt(c, 0x0011EB50, 0x005C37F0);  // 005C37EB call 0x0011EB50
        Push(c, c.ebx);  // 005C37F0 push ebx
        Push(c, c.ebx);  // 005C37F1 push ebx
        c.edx = c.esp + 0x50u;  // 005C37F2 lea edx, [esp+0x50]
        Push(c, c.edx);  // 005C37F6 push edx
        c.eax = c.esp + 0x2Cu;  // 005C37F7 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 005C37FB push eax
        W8(c.esp + 0xE8u, uint8_t(0x4u));  // 005C37FC mov byte ptr [esp+0xE8], 0x04
        CallAt(c, R32(0x9221D0u), 0x005C380A);  // 005C3804 call [0x009221D0]
        c.esp = c.esp + 0x10u;  // 005C380A add esp, 0x10
        c.ecx = c.esp + 0x20u;  // 005C380D lea ecx, [esp+0x20]
        W32(c.esp + 0x64u, c.eax);  // 005C3811 mov [esp+0x64], eax
        W8(c.esp + 0xD8u, uint8_t(0x3u));  // 005C3815 mov byte ptr [esp+0xD8], 0x03
        CallAt(c, 0x0011D640, 0x005C3822);  // 005C381D call 0x0011D640
        c.ecx = c.esp + 0x48u;  // 005C3822 lea ecx, [esp+0x48]
        W32(c.esp + 0xD8u, c.edi);  // 005C3826 mov [esp+0xD8], edi
        CallAt(c, 0x0011D640, 0x005C3832);  // 005C382D call 0x0011D640
        c.ecx = c.esp + 0x64u;  // 005C3832 lea ecx, [esp+0x64]
        Push(c, c.ecx);  // 005C3836 push ecx
        goto loc_005C3AE2;  // 005C3837 jmp 0x005C3AE2
    }
    if (c.eax == 0x1u) {  // 005C383F jnz 0x005C3990
        Push(c, 0x809578u);  // 005C3845 push 0x809578
        c.ecx = c.esp + 0x34u;  // 005C384A lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x005C3853);  // 005C384E call 0x0011EB50
        Push(c, 0x80952Cu);  // 005C3853 push 0x80952C
        c.ecx = c.esp + 0x54u;  // 005C3858 lea ecx, [esp+0x54]
        W32(c.esp + 0xDCu, 0x5u);  // 005C385C mov dword ptr [esp+0xDC], 0x05
        CallAt(c, 0x0011EB50, 0x005C386C);  // 005C3867 call 0x0011EB50
        Push(c, 0x80904Cu);  // 005C386C push 0x80904C
        c.ecx = c.esp + 0x2Cu;  // 005C3871 lea ecx, [esp+0x2C]
        W8(c.esp + 0xDCu, uint8_t(0x6u));  // 005C3875 mov byte ptr [esp+0xDC], 0x06
        CallAt(c, 0x0011EB50, 0x005C3882);  // 005C387D call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 005C3882 xorps xmm0, xmm0
        Push(c, c.ebp);  // 005C3885 push ebp
        c.edx = c.esp + 0x74u;  // 005C3886 lea edx, [esp+0x74]
        Push(c, c.edx);  // 005C388A push edx
        c.eax = c.esp + 0xA8u;  // 005C388B lea eax, [esp+0xA8]
        Push(c, c.eax);  // 005C3892 push eax
        c.ecx = c.esp + 0x3Cu;  // 005C3893 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 005C3897 push ecx
        c.edx = c.esp + 0x60u;  // 005C3898 lea edx, [esp+0x60]
        Push(c, c.edx);  // 005C389C push edx
        c.eax = c.esp + 0x3Cu;  // 005C389D lea eax, [esp+0x3C]
        Push(c, c.eax);  // 005C38A1 push eax
        W8(c.esp + 0xF0u, uint8_t(0x7u));  // 005C38A2 mov byte ptr [esp+0xF0], 0x07
        W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 005C38AA movss [esp+0x88], xmm0
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 005C38B3 movss [esp+0x8C], xmm0
        W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 005C38BC movss [esp+0x90], xmm0
        W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 005C38C5 movss [esp+0xB8], xmm0
        W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 005C38CE movss [esp+0xBC], xmm0
        W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 005C38D7 movss [esp+0xC0], xmm0
        CallAt(c, R32(0x9222FCu), 0x005C38E6);  // 005C38E0 call [0x009222FC]
        c.esp = c.esp + 0x18u;  // 005C38E6 add esp, 0x18
        c.ecx = c.esp + 0x28u;  // 005C38E9 lea ecx, [esp+0x28]
        c.esi = c.eax;  // 005C38ED mov esi, eax
        W8(c.esp + 0xD8u, uint8_t(0x6u));  // 005C38EF mov byte ptr [esp+0xD8], 0x06
        CallAt(c, 0x0011D640, 0x005C38FC);  // 005C38F7 call 0x0011D640
        c.ecx = c.esp + 0x50u;  // 005C38FC lea ecx, [esp+0x50]
        W8(c.esp + 0xD8u, uint8_t(0x5u));  // 005C3900 mov byte ptr [esp+0xD8], 0x05
        CallAt(c, 0x0011D640, 0x005C390D);  // 005C3908 call 0x0011D640
        c.ecx = c.esp + 0x30u;  // 005C390D lea ecx, [esp+0x30]
        W32(c.esp + 0xD8u, c.edi);  // 005C3911 mov [esp+0xD8], edi
        CallAt(c, 0x0011D640, 0x005C391D);  // 005C3918 call 0x0011D640
        Push(c, 0x82DDA8u);  // 005C391D push 0x82DDA8
        c.ecx = c.esp + 0x64u;  // 005C3922 lea ecx, [esp+0x64]
        CallAt(c, 0x0011EB50, 0x005C392B);  // 005C3926 call 0x0011EB50
        Push(c, 0x809510u);  // 005C392B push 0x809510
        c.ecx = c.esp + 0x5Cu;  // 005C3930 lea ecx, [esp+0x5C]
        W32(c.esp + 0xDCu, 0x8u);  // 005C3934 mov dword ptr [esp+0xDC], 0x08
        CallAt(c, 0x0011EB50, 0x005C3944);  // 005C393F call 0x0011EB50
        Push(c, c.ebx);  // 005C3944 push ebx
        Push(c, c.ebx);  // 005C3945 push ebx
        c.ecx = c.esp + 0x68u;  // 005C3946 lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 005C394A push ecx
        c.edx = c.esp + 0x64u;  // 005C394B lea edx, [esp+0x64]
        Push(c, c.edx);  // 005C394F push edx
        W8(c.esp + 0xE8u, uint8_t(0x9u));  // 005C3950 mov byte ptr [esp+0xE8], 0x09
        CallAt(c, R32(0x9221D0u), 0x005C395E);  // 005C3958 call [0x009221D0]
        c.esp = c.esp + 0x10u;  // 005C395E add esp, 0x10
        c.ecx = c.esp + 0x58u;  // 005C3961 lea ecx, [esp+0x58]
        W32(c.esp + 0x68u, c.eax);  // 005C3965 mov [esp+0x68], eax
        W8(c.esp + 0xD8u, uint8_t(0x8u));  // 005C3969 mov byte ptr [esp+0xD8], 0x08
        CallAt(c, 0x0011D640, 0x005C3976);  // 005C3971 call 0x0011D640
        c.ecx = c.esp + 0x60u;  // 005C3976 lea ecx, [esp+0x60]
        W32(c.esp + 0xD8u, c.edi);  // 005C397A mov [esp+0xD8], edi
        CallAt(c, 0x0011D640, 0x005C3986);  // 005C3981 call 0x0011D640
        c.eax = c.esp + 0x68u;  // 005C3986 lea eax, [esp+0x68]
        Push(c, c.eax);  // 005C398A push eax
        goto loc_005C3AE2;  // 005C398B jmp 0x005C3AE2
    }
    if (c.eax != 0x2u) goto loc_005C3B18;  // 005C3993 jnz 0x005C3B18
    Push(c, 0x809578u);  // 005C3999 push 0x809578
    c.ecx = c.esp + 0x48u;  // 005C399E lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x005C39A7);  // 005C39A2 call 0x0011EB50
    Push(c, 0x8094F8u);  // 005C39A7 push 0x8094F8
    c.ecx = c.esp + 0x60u;  // 005C39AC lea ecx, [esp+0x60]
    W32(c.esp + 0xDCu, 0xAu);  // 005C39B0 mov dword ptr [esp+0xDC], 0x0A
    CallAt(c, 0x0011EB50, 0x005C39C0);  // 005C39BB call 0x0011EB50
    Push(c, 0x80904Cu);  // 005C39C0 push 0x80904C
    c.ecx = c.esp + 0x40u;  // 005C39C5 lea ecx, [esp+0x40]
    W8(c.esp + 0xDCu, uint8_t(0xBu));  // 005C39C9 mov byte ptr [esp+0xDC], 0x0B
    CallAt(c, 0x0011EB50, 0x005C39D6);  // 005C39D1 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005C39D6 xorps xmm0, xmm0
    Push(c, c.ebp);  // 005C39D9 push ebp
    c.ecx = c.esp + 0x80u;  // 005C39DA lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 005C39E1 push ecx
    c.edx = c.esp + 0x9Cu;  // 005C39E2 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 005C39E9 push edx
    c.eax = c.esp + 0x50u;  // 005C39EA lea eax, [esp+0x50]
    Push(c, c.eax);  // 005C39EE push eax
    c.ecx = c.esp + 0x6Cu;  // 005C39EF lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 005C39F3 push ecx
    c.edx = c.esp + 0x50u;  // 005C39F4 lea edx, [esp+0x50]
    Push(c, c.edx);  // 005C39F8 push edx
    W8(c.esp + 0xF0u, uint8_t(0xCu));  // 005C39F9 mov byte ptr [esp+0xF0], 0x0C
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 005C3A01 movss [esp+0x94], xmm0
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 005C3A0A movss [esp+0x98], xmm0
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 005C3A13 movss [esp+0x9C], xmm0
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 005C3A1C movss [esp+0xAC], xmm0
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 005C3A25 movss [esp+0xB0], xmm0
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 005C3A2E movss [esp+0xB4], xmm0
    CallAt(c, R32(0x9222FCu), 0x005C3A3D);  // 005C3A37 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 005C3A3D add esp, 0x18
    c.ecx = c.esp + 0x3Cu;  // 005C3A40 lea ecx, [esp+0x3C]
    c.esi = c.eax;  // 005C3A44 mov esi, eax
    W8(c.esp + 0xD8u, uint8_t(0xBu));  // 005C3A46 mov byte ptr [esp+0xD8], 0x0B
    CallAt(c, 0x0011D640, 0x005C3A53);  // 005C3A4E call 0x0011D640
    c.ecx = c.esp + 0x5Cu;  // 005C3A53 lea ecx, [esp+0x5C]
    W8(c.esp + 0xD8u, uint8_t(0xAu));  // 005C3A57 mov byte ptr [esp+0xD8], 0x0A
    CallAt(c, 0x0011D640, 0x005C3A64);  // 005C3A5F call 0x0011D640
    c.ecx = c.esp + 0x44u;  // 005C3A64 lea ecx, [esp+0x44]
    W32(c.esp + 0xD8u, c.edi);  // 005C3A68 mov [esp+0xD8], edi
    CallAt(c, 0x0011D640, 0x005C3A74);  // 005C3A6F call 0x0011D640
    Push(c, 0x82DDA8u);  // 005C3A74 push 0x82DDA8
    c.ecx = c.esp + 0x38u;  // 005C3A79 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x005C3A82);  // 005C3A7D call 0x0011EB50
    Push(c, 0x8094DCu);  // 005C3A82 push 0x8094DC
    c.ecx = c.esp + 0x58u;  // 005C3A87 lea ecx, [esp+0x58]
    W32(c.esp + 0xDCu, 0xDu);  // 005C3A8B mov dword ptr [esp+0xDC], 0x0D
    CallAt(c, 0x0011EB50, 0x005C3A9B);  // 005C3A96 call 0x0011EB50
    Push(c, c.ebx);  // 005C3A9B push ebx
    Push(c, c.ebx);  // 005C3A9C push ebx
    c.eax = c.esp + 0x3Cu;  // 005C3A9D lea eax, [esp+0x3C]
    Push(c, c.eax);  // 005C3AA1 push eax
    c.ecx = c.esp + 0x60u;  // 005C3AA2 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 005C3AA6 push ecx
    W8(c.esp + 0xE8u, uint8_t(0xEu));  // 005C3AA7 mov byte ptr [esp+0xE8], 0x0E
    CallAt(c, R32(0x9221D0u), 0x005C3AB5);  // 005C3AAF call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005C3AB5 add esp, 0x10
    c.ecx = c.esp + 0x54u;  // 005C3AB8 lea ecx, [esp+0x54]
    W32(c.esp + 0x4Cu, c.eax);  // 005C3ABC mov [esp+0x4C], eax
    W8(c.esp + 0xD8u, uint8_t(0xDu));  // 005C3AC0 mov byte ptr [esp+0xD8], 0x0D
    CallAt(c, 0x0011D640, 0x005C3ACD);  // 005C3AC8 call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 005C3ACD lea ecx, [esp+0x34]
    W32(c.esp + 0xD8u, c.edi);  // 005C3AD1 mov [esp+0xD8], edi
    CallAt(c, 0x0011D640, 0x005C3ADD);  // 005C3AD8 call 0x0011D640
    c.edx = c.esp + 0x4Cu;  // 005C3ADD lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005C3AE1 push edx
loc_005C3AE2:
    Push(c, c.esi);  // 005C3AE2 push esi
    CallAt(c, R32(0x92287Cu), 0x005C3AE9);  // 005C3AE3 call [0x0092287C]
    Push(c, c.esi);  // 005C3AE9 push esi
    CallAt(c, R32(0x922880u), 0x005C3AF0);  // 005C3AEA call [0x00922880]
    Push(c, 0xCu);  // 005C3AF0 push 0x0C
    CallAt(c, R32(0x922928u), 0x005C3AF8);  // 005C3AF2 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 005C3AF8 add esp, 0x10
    if (c.eax == c.ebx) goto loc_005C3C6F;  // 005C3AFD jz 0x005C3C6F
    W32(c.eax, 0x7F5BA0u);  // 005C3B03 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x5C0AE0u);  // 005C3B09 mov dword ptr [eax+0x04], 0x5C0AE0
    W32(c.eax + 0x8u, c.esi);  // 005C3B10 mov [eax+0x08], esi
    goto loc_005C3C71;  // 005C3B13 jmp 0x005C3C71
loc_005C3B18:
    if (c.eax != 0x3u) goto loc_005C3C89;  // 005C3B1B jnz 0x005C3C89
    Push(c, 0x809578u);  // 005C3B21 push 0x809578
    c.ecx = c.esp + 0x20u;  // 005C3B26 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005C3B2F);  // 005C3B2A call 0x0011EB50
    Push(c, 0x8094F8u);  // 005C3B2F push 0x8094F8
    c.ecx = c.esp + 0x18u;  // 005C3B34 lea ecx, [esp+0x18]
    W32(c.esp + 0xDCu, 0xFu);  // 005C3B38 mov dword ptr [esp+0xDC], 0x0F
    CallAt(c, 0x0011EB50, 0x005C3B48);  // 005C3B43 call 0x0011EB50
    Push(c, 0x80904Cu);  // 005C3B48 push 0x80904C
    c.ecx = c.esp + 0x14u;  // 005C3B4D lea ecx, [esp+0x14]
    W8(c.esp + 0xDCu, uint8_t(0x10u));  // 005C3B51 mov byte ptr [esp+0xDC], 0x10
    CallAt(c, 0x0011EB50, 0x005C3B5E);  // 005C3B59 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005C3B5E xorps xmm0, xmm0
    Push(c, c.ebp);  // 005C3B61 push ebp
    c.eax = c.esp + 0xB0u;  // 005C3B62 lea eax, [esp+0xB0]
    Push(c, c.eax);  // 005C3B69 push eax
    c.ecx = c.esp + 0xCCu;  // 005C3B6A lea ecx, [esp+0xCC]
    Push(c, c.ecx);  // 005C3B71 push ecx
    c.edx = c.esp + 0x28u;  // 005C3B72 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005C3B76 push edx
    c.eax = c.esp + 0x24u;  // 005C3B77 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005C3B7B push eax
    c.ecx = c.esp + 0x24u;  // 005C3B7C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005C3B80 push ecx
    W8(c.esp + 0xF0u, uint8_t(0x11u));  // 005C3B81 mov byte ptr [esp+0xF0], 0x11
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 005C3B89 movss [esp+0xC4], xmm0
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 005C3B92 movss [esp+0xC8], xmm0
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 005C3B9B movss [esp+0xCC], xmm0
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 005C3BA4 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 005C3BAD movss [esp+0xE0], xmm0
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 005C3BB6 movss [esp+0xE4], xmm0
    CallAt(c, R32(0x9222FCu), 0x005C3BC5);  // 005C3BBF call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 005C3BC5 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005C3BC8 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005C3BCC mov esi, eax
    W8(c.esp + 0xD8u, uint8_t(0x10u));  // 005C3BCE mov byte ptr [esp+0xD8], 0x10
    CallAt(c, 0x0011D640, 0x005C3BDB);  // 005C3BD6 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005C3BDB lea ecx, [esp+0x14]
    W8(c.esp + 0xD8u, uint8_t(0xFu));  // 005C3BDF mov byte ptr [esp+0xD8], 0x0F
    CallAt(c, 0x0011D640, 0x005C3BEC);  // 005C3BE7 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005C3BEC lea ecx, [esp+0x1C]
    W32(c.esp + 0xD8u, c.edi);  // 005C3BF0 mov [esp+0xD8], edi
    CallAt(c, 0x0011D640, 0x005C3BFC);  // 005C3BF7 call 0x0011D640
    Push(c, 0x82DDA8u);  // 005C3BFC push 0x82DDA8
    c.ecx = c.esp + 0x30u;  // 005C3C01 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x005C3C0A);  // 005C3C05 call 0x0011EB50
    Push(c, 0x8094C0u);  // 005C3C0A push 0x8094C0
    c.ecx = c.esp + 0x28u;  // 005C3C0F lea ecx, [esp+0x28]
    W32(c.esp + 0xDCu, 0x12u);  // 005C3C13 mov dword ptr [esp+0xDC], 0x12
    CallAt(c, 0x0011EB50, 0x005C3C23);  // 005C3C1E call 0x0011EB50
    Push(c, c.ebx);  // 005C3C23 push ebx
    Push(c, c.ebx);  // 005C3C24 push ebx
    c.edx = c.esp + 0x34u;  // 005C3C25 lea edx, [esp+0x34]
    Push(c, c.edx);  // 005C3C29 push edx
    c.eax = c.esp + 0x30u;  // 005C3C2A lea eax, [esp+0x30]
    Push(c, c.eax);  // 005C3C2E push eax
    W8(c.esp + 0xE8u, uint8_t(0x13u));  // 005C3C2F mov byte ptr [esp+0xE8], 0x13
    CallAt(c, R32(0x9221D0u), 0x005C3C3D);  // 005C3C37 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005C3C3D add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 005C3C40 lea ecx, [esp+0x24]
    W32(c.esp + 0x6Cu, c.eax);  // 005C3C44 mov [esp+0x6C], eax
    W8(c.esp + 0xD8u, uint8_t(0x12u));  // 005C3C48 mov byte ptr [esp+0xD8], 0x12
    CallAt(c, 0x0011D640, 0x005C3C55);  // 005C3C50 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 005C3C55 lea ecx, [esp+0x2C]
    W32(c.esp + 0xD8u, c.edi);  // 005C3C59 mov [esp+0xD8], edi
    CallAt(c, 0x0011D640, 0x005C3C65);  // 005C3C60 call 0x0011D640
    c.ecx = c.esp + 0x6Cu;  // 005C3C65 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 005C3C69 push ecx
    goto loc_005C3AE2;  // 005C3C6A jmp 0x005C3AE2
loc_005C3C6F:
    c.eax = 0u;  // 005C3C6F xor eax, eax
loc_005C3C71:
    Push(c, c.ebx);  // 005C3C71 push ebx
    Push(c, c.eax);  // 005C3C72 push eax
    Push(c, c.esi);  // 005C3C73 push esi
    Push(c, c.ebx);  // 005C3C74 push ebx
    Push(c, c.ebx);  // 005C3C75 push ebx
    Push(c, c.ebx);  // 005C3C76 push ebx
    CallAt(c, R32(0x92216Cu), 0x005C3C7D);  // 005C3C77 call [0x0092216C]
    Push(c, 0x1u);  // 005C3C7D push 0x01
    Push(c, c.esi);  // 005C3C7F push esi
    CallAt(c, R32(0x922560u), 0x005C3C86);  // 005C3C80 call [0x00922560]
    c.esp = c.esp + 0x20u;  // 005C3C86 add esp, 0x20
loc_005C3C89:
    Push(c, 0x40400000u);  // 005C3C89 push 0x40400000
    CallAt(c, R32(0x922230u), 0x005C3C94);  // 005C3C8E call [0x00922230]
    { uint32_t ea = (uint32_t)(0x8090E4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C3C94 fadd [0x008090E4]
    FstpF(c, c.esp);  // 005C3C9A fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C3CA2);  // 005C3C9D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C3CA2 add esp, 0x04
    goto loc_005C36E0;  // 005C3CA5 jmp 0x005C36E0
}

// BroLvl_gela_EndScene (005C5E10): calls the script interface's Objective_SetOrigin, the script interface's Objective_ToggleRing, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, Scr_Wait, the script interface's Player_IsField60Set, Scr_WaitFrames, the script interface's Player_IsField60Set, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_Char_end"), the script interface's GScr_SetModel ("c_hawksic1_Lod1_BodyA1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetAnimname ("hawkins"), the script interface's ScrEnt_SetAnimname ("tillman"), the script interface's Actor_SetAllowedStances (2 times), Scr_Wait, the script interface's G_CreateCodNote ("eventEnd"), Scr_WaitTill, the script interface's GScr_GetEntArray ("Gel_E11_L_ent"), the script interface's GScr_GetEntArray ("Gel_E11_R_ent"), the script interface's Ent_PlaySoundAlias ("Gel_E11b_L"), Scr_WaitTill, the script interface's Ent_PlaySoundAlias ("Gel_E11b_R"), Scr_WaitTill, the script interface's GScr_StopSound (2 times), BroScr_PutGunInHand, the script interface's G_StartCodNote, Scr_Wait, the script interface's Level_EndMission ("piano_lupo"); threads of BroScr_LetterboxFadeOn; in an SEH frame, its script strings released
void BroLvl_gela_EndScene(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 005C5E10 push 0xFFFFFFFF
    Push(c, 0x34F853u);  // 005C5E12 push 0x34F853
    c.eax = R32(c.fs_base);  // 005C5E17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C5E1D push eax
    W32(c.fs_base, c.esp);  // 005C5E1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 005C5E25 sub esp, 0x60
    LoadSS(c, 0, R32(0x808C10u));  // 005C5E28 movss xmm0, dword ptr [0x00808C10]
    Push(c, c.ebx);  // 005C5E30 push ebx
    Push(c, c.ebp);  // 005C5E31 push ebp
    Push(c, c.esi);  // 005C5E32 push esi
    Push(c, c.edi);  // 005C5E33 push edi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005C5E34 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x808C0Cu));  // 005C5E3A movss xmm0, dword ptr [0x00808C0C]
    c.eax = c.esp + 0x28u;  // 005C5E42 lea eax, [esp+0x28]
    Push(c, c.eax);  // 005C5E46 push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005C5E47 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x808C08u));  // 005C5E4D movss xmm0, dword ptr [0x00808C08]
    c.ebx = 0x1u;  // 005C5E55 mov ebx, 0x01
    Push(c, c.ebx);  // 005C5E5A push ebx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005C5E5B movss [esp+0x38], xmm0
    CallAt(c, R32(0x9222CCu), 0x005C5E67);  // 005C5E61 call [0x009222CC]
    Push(c, c.ebx);  // 005C5E67 push ebx
    CallAt(c, R32(0x9222D4u), 0x005C5E6E);  // 005C5E68 call [0x009222D4]
    LoadSS(c, 0, R32(0x808C10u));  // 005C5E6E movss xmm0, dword ptr [0x00808C10]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005C5E76 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x808C0Cu));  // 005C5E7C movss xmm0, dword ptr [0x00808C0C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005C5E84 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x808C08u));  // 005C5E8A movss xmm0, dword ptr [0x00808C08]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005C5E92 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005C5E98 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0xCu;  // 005C5EA0 add esp, 0x0C
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005C5EA3 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005C5EA9 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005C5EAF movss [esp+0x24], xmm0
loc_005C5EB5:
    c.ecx = R32(0x921ED0u);  // 005C5EB5 mov ecx, [0x00921ED0]
    Push(c, c.ecx);  // 005C5EBB push ecx
    c.edx = c.esp + 0x5Cu;  // 005C5EBC lea edx, [esp+0x5C]
    Push(c, c.edx);  // 005C5EC0 push edx
    CallAt(c, R32(0x922B20u), 0x005C5EC7);  // 005C5EC1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005C5EC7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005C5EC9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005C5ECC mov eax, [eax+0x08]
    W32(c.esp + 0x54u, c.ecx);  // 005C5ECF mov [esp+0x54], ecx
    c.ecx = R32(0x921ED0u);  // 005C5ED3 mov ecx, [0x00921ED0]
    W32(c.esp + 0x58u, c.edx);  // 005C5ED9 mov [esp+0x58], edx
    Push(c, c.ecx);  // 005C5EDD push ecx
    c.edx = c.esp + 0x70u;  // 005C5EDE lea edx, [esp+0x70]
    Push(c, c.edx);  // 005C5EE2 push edx
    W32(c.esp + 0x64u, c.eax);  // 005C5EE3 mov [esp+0x64], eax
    CallAt(c, R32(0x922B20u), 0x005C5EED);  // 005C5EE7 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005C5EED mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005C5EEF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005C5EF2 mov eax, [eax+0x08]
    W32(c.esp + 0x50u, c.ecx);  // 005C5EF5 mov [esp+0x50], ecx
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 005C5EF9 movss xmm0, dword ptr [esp+0x50]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005C5EFF movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 005C5F05 movss xmm0, dword ptr [esp+0x60]
    c.ecx = R32(c.esp + 0x38u);  // 005C5F0B mov ecx, [esp+0x38]
    W32(c.esp + 0x54u, c.edx);  // 005C5F0F mov [esp+0x54], edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005C5F13 movss [esp+0x3C], xmm0
    c.edx = R32(c.esp + 0x3Cu);  // 005C5F19 mov edx, [esp+0x3C]
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 005C5F1D movss xmm0, dword ptr [esp+0x4C]
    W32(c.esp + 0x2Cu, c.ecx);  // 005C5F23 mov [esp+0x2C], ecx
    c.ecx = c.esp + 0x44u;  // 005C5F27 lea ecx, [esp+0x44]
    W32(c.esp + 0x30u, c.edx);  // 005C5F2B mov [esp+0x30], edx
    W32(c.esp + 0x58u, c.eax);  // 005C5F2F mov [esp+0x58], eax
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005C5F33 movss [esp+0x40], xmm0
    c.eax = R32(c.esp + 0x40u);  // 005C5F39 mov eax, [esp+0x40]
    Push(c, c.ecx);  // 005C5F3D push ecx
    c.edx = c.esp + 0x30u;  // 005C5F3E lea edx, [esp+0x30]
    Push(c, c.edx);  // 005C5F42 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 005C5F43 mov [esp+0x3C], eax
    CallAt(c, R32(0x92226Cu), 0x005C5F4D);  // 005C5F47 call [0x0092226C]
    x87_push(c, double(F(0x80A290u)));  // 005C5F4D fld [0x0080A290]
    c.esp = c.esp + 0x18u;  // 005C5F53 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005C5F56 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005C5F58 fstp st0
    if (da > db) {  // 005C5F5A jbe 0x005C5F60
        c.eax = c.ebx;  // 005C5F5C mov eax, ebx
        goto loc_005C5F62;  // 005C5F5E jmp 0x005C5F62
    }
    c.eax = 0u;  // 005C5F60 xor eax, eax
loc_005C5F62:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005C5F62 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005C5F6D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005C5F71 jp 0x005C5F85
        Push(c, 0x3F800000u);  // 005C5F73 push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x005C5F7D);  // 005C5F78 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005C5F7D add esp, 0x04
        goto loc_005C5EB5;  // 005C5F80 jmp 0x005C5EB5
    }
    c.eax = R32(0x921ED0u);  // 005C5F85 mov eax, [0x00921ED0]
    Push(c, c.eax);  // 005C5F8A push eax
    CallAt(c, R32(0x922814u), 0x005C5F91);  // 005C5F8B call [0x00922814]
    c.esp = c.esp + 0x4u;  // 005C5F91 add esp, 0x04
    if (c.eax != 0) goto loc_005C5FB3;  // 005C5F96 jnz 0x005C5FB3
loc_005C5F98:
    Push(c, 0x0u);  // 005C5F98 push 0x00
    CallAt(c, 0x0011E540, 0x005C5F9F);  // 005C5F9A call 0x0011E540
    c.ecx = R32(0x921ED0u);  // 005C5F9F mov ecx, [0x00921ED0]
    Push(c, c.ecx);  // 005C5FA5 push ecx
    CallAt(c, R32(0x922814u), 0x005C5FAC);  // 005C5FA6 call [0x00922814]
    c.esp = c.esp + 0x8u;  // 005C5FAC add esp, 0x08
    if (c.eax == 0) goto loc_005C5F98;  // 005C5FB1 jz 0x005C5F98
loc_005C5FB3:
    Push(c, 0x83AB88u);  // 005C5FB3 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 005C5FB8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C5FC1);  // 005C5FBC call 0x0011EB50
    c.edx = R32(0x921ED0u);  // 005C5FC1 mov edx, [0x00921ED0]
    Push(c, c.edx);  // 005C5FC7 push edx
    c.eax = c.esp + 0x68u;  // 005C5FC8 lea eax, [esp+0x68]
    Push(c, c.eax);  // 005C5FCC push eax
    W32(c.esp + 0x80u, 0x0u);  // 005C5FCD mov dword ptr [esp+0x80], 0x00
    CallAt(c, R32(0x922B20u), 0x005C5FDE);  // 005C5FD8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005C5FDE mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 005C5FE0 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 005C5FE4 mov edx, [eax+0x04]
    W32(c.esp + 0x58u, c.edx);  // 005C5FE7 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 005C5FEB mov eax, [eax+0x08]
    Push(c, 0x0u);  // 005C5FEE push 0x00
    c.ecx = c.esp + 0x58u;  // 005C5FF0 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 005C5FF4 push ecx
    c.edx = c.esp + 0x20u;  // 005C5FF5 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005C5FF9 push edx
    W32(c.esp + 0x68u, c.eax);  // 005C5FFA mov [esp+0x68], eax
    CallAt(c, R32(0x9222F0u), 0x005C6004);  // 005C5FFE call [0x009222F0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005C6004 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005C6007 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005C600A lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005C600E mov edi, eax
    W32(c.esp + 0x78u, c.esi);  // 005C6010 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x005C6019);  // 005C6014 call 0x0011D640
    c.eax = R32(0x921ED0u);  // 005C6019 mov eax, [0x00921ED0]
    Push(c, c.edi);  // 005C601E push edi
    Push(c, c.eax);  // 005C601F push eax
    CallAt(c, R32(0x9224FCu), 0x005C6026);  // 005C6020 call [0x009224FC]
    c.esp = c.esp + 0x4u;  // 005C6026 add esp, 0x04
    c.ecx = c.esp;  // 005C6029 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005C602B mov [esp+0x1C], esp
    Push(c, 0x80A280u);  // 005C602F push 0x80A280
    CallAt(c, 0x0011EB50, 0x005C6039);  // 005C6034 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005C603E);  // 005C6039 call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005C603E add esp, 0x04
    Push(c, 0x80A268u);  // 005C6041 push 0x80A268
    c.ecx = c.esp + 0x14u;  // 005C6046 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 005C604A mov edi, eax
    CallAt(c, 0x0011EB50, 0x005C6051);  // 005C604C call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005C6051 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x864u);  // 005C6057 mov eax, [ecx+0x864]
    Push(c, c.edi);  // 005C605D push edi
    c.edx = c.esp + 0x14u;  // 005C605E lea edx, [esp+0x14]
    Push(c, c.edx);  // 005C6062 push edx
    Push(c, c.eax);  // 005C6063 push eax
    W32(c.esp + 0x84u, c.ebx);  // 005C6064 mov [esp+0x84], ebx
    CallAt(c, R32(0x922548u), 0x005C6071);  // 005C606B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005C6071 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005C6074 lea ecx, [esp+0x10]
    W32(c.esp + 0x78u, c.esi);  // 005C6078 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x005C6081);  // 005C607C call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005C6081 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005C6088 jz 0x005C608F
        c.eax = c.eax + 0x4u;  // 005C608A add eax, 0x04
        goto loc_005C6091;  // 005C608D jmp 0x005C6091
    }
    c.eax = 0u;  // 005C608F xor eax, eax
loc_005C6091:
    LoadSS(c, 0, R32(0x83EC24u));  // 005C6091 movss xmm0, dword ptr [0x0083EC24]
    c.edi = R32(c.eax);  // 005C6099 mov edi, [eax]
    Push(c, 0x14u);  // 005C609B push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005C609D movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x005C60A9);  // 005C60A3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005C60A9 add esp, 0x04
    if (c.eax != 0) {  // 005C60AE jz 0x005C60CC
        c.ecx = R32(c.esp + 0x10u);  // 005C60B0 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 005C60B4 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 005C60BA mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.edi);  // 005C60C1 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 005C60C4 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 005C60C7 mov byte ptr [eax+0x10], bl
        goto loc_005C60CE;  // 005C60CA jmp 0x005C60CE
    }
    c.eax = 0u;  // 005C60CC xor eax, eax
loc_005C60CE:
    Push(c, 0x0u);  // 005C60CE push 0x00
    Push(c, c.eax);  // 005C60D0 push eax
    Push(c, c.edi);  // 005C60D1 push edi
    Push(c, 0x0u);  // 005C60D2 push 0x00
    Push(c, 0x0u);  // 005C60D4 push 0x00
    Push(c, 0x0u);  // 005C60D6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C60DE);  // 005C60D8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005C60DE add esp, 0x18
    Push(c, 0x7F96D8u);  // 005C60E1 push 0x7F96D8
    c.ecx = c.esp + 0x14u;  // 005C60E6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C60EF);  // 005C60EA call 0x0011EB50
    c.edi = R32(0x921EBCu);  // 005C60EF mov edi, [0x00921EBC]
    Push(c, c.ecx);  // 005C60F5 push ecx
    c.edx = c.esp + 0x14u;  // 005C60F6 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 005C60FA mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005C60FC mov [esp+0x1C], esp
    Push(c, c.edx);  // 005C6100 push edx
    W32(c.esp + 0x80u, 0x2u);  // 005C6101 mov dword ptr [esp+0x80], 0x02
    c.edi = c.edi + 0x864u;  // 005C610C add edi, 0x864
    CallAt(c, 0x0011D5E0, 0x005C6117);  // 005C6112 call 0x0011D5E0
    c.eax = R32(c.edi);  // 005C6117 mov eax, [edi]
    Push(c, c.eax);  // 005C6119 push eax
    CallAt(c, R32(0x922C44u), 0x005C6120);  // 005C611A call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005C6120 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005C6123 lea ecx, [esp+0x10]
    W32(c.esp + 0x78u, c.esi);  // 005C6127 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x005C6130);  // 005C612B call 0x0011D640
    Push(c, 0x80A108u);  // 005C6130 push 0x80A108
    c.ecx = c.esp + 0x14u;  // 005C6135 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C613E);  // 005C6139 call 0x0011EB50
    c.edi = R32(0x921EBCu);  // 005C613E mov edi, [0x00921EBC]
    Push(c, c.ecx);  // 005C6144 push ecx
    c.edx = c.esp + 0x14u;  // 005C6145 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 005C6149 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005C614B mov [esp+0x1C], esp
    Push(c, c.edx);  // 005C614F push edx
    W32(c.esp + 0x80u, 0x3u);  // 005C6150 mov dword ptr [esp+0x80], 0x03
    c.edi = c.edi + 0x844u;  // 005C615B add edi, 0x844
    CallAt(c, 0x0011D5E0, 0x005C6166);  // 005C6161 call 0x0011D5E0
    c.eax = R32(c.edi);  // 005C6166 mov eax, [edi]
    Push(c, c.eax);  // 005C6168 push eax
    CallAt(c, R32(0x922C44u), 0x005C616F);  // 005C6169 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005C616F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005C6172 lea ecx, [esp+0x10]
    W32(c.esp + 0x78u, c.esi);  // 005C6176 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x005C617F);  // 005C617A call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005C617F mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x864u);  // 005C6185 mov eax, [ecx+0x864]
    Push(c, 0x70B89A4u);  // 005C618B push 0x70B89A4
    Push(c, 0x70B89A4u);  // 005C6190 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 005C6195 push 0x70B89A4
    Push(c, c.eax);  // 005C619A push eax
    CallAt(c, R32(0x922710u), 0x005C61A1);  // 005C619B call [0x00922710]
    c.edx = R32(0x921EBCu);  // 005C61A1 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x844u);  // 005C61A7 mov eax, [edx+0x844]
    Push(c, 0x70B89A4u);  // 005C61AD push 0x70B89A4
    Push(c, 0x70B89A4u);  // 005C61B2 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 005C61B7 push 0x70B89A4
    Push(c, c.eax);  // 005C61BC push eax
    CallAt(c, R32(0x922710u), 0x005C61C3);  // 005C61BD call [0x00922710]
    Push(c, 0x3F800000u);  // 005C61C3 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005C61CD);  // 005C61C8 call 0x0011E4F0
    c.esp = c.esp + 0x24u;  // 005C61CD add esp, 0x24
    Push(c, 0x80A25Cu);  // 005C61D0 push 0x80A25C
    c.ecx = c.esp + 0x14u;  // 005C61D5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C61DE);  // 005C61D9 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 005C61DE mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x78u, 0x4u);  // 005C61E4 mov dword ptr [esp+0x78], 0x04
    if (ua != 0) {  // 005C61EC jz 0x005C61F3
        c.eax = c.eax + 0x6u;  // 005C61EE add eax, 0x06
        goto loc_005C61F5;  // 005C61F1 jmp 0x005C61F5
    }
    c.eax = 0u;  // 005C61F3 xor eax, eax
loc_005C61F5:
    Push(c, c.ebx);  // 005C61F5 push ebx
    Push(c, 0x3F000000u);  // 005C61F6 push 0x3F000000
    Push(c, 0x3F000000u);  // 005C61FB push 0x3F000000
    Push(c, 0x6F1EE38u);  // 005C6200 push 0x6F1EE38
    Push(c, c.eax);  // 005C6205 push eax
    CallAt(c, R32(0x922A30u), 0x005C620C);  // 005C6206 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 005C620C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005C620F lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 005C6213 mov [esp+0x18], eax
    W32(c.esp + 0x78u, c.esi);  // 005C6217 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x005C6220);  // 005C621B call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005C6220 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005C6227 jz 0x005C622E
        c.ecx = c.eax + 0x4u;  // 005C6229 lea ecx, [eax+0x04]
        goto loc_005C6230;  // 005C622C jmp 0x005C6230
    }
    c.ecx = 0u;  // 005C622E xor ecx, ecx
loc_005C6230:
    c.eax = 0x6F1EE38u;  // 005C6230 mov eax, 0x6F1EE38
    Push(c, c.eax);  // 005C6235 push eax
    Push(c, c.ecx);  // 005C6236 push ecx
    c.ecx = R32(c.ecx);  // 005C6237 mov ecx, [ecx]
    c.eax = c.esp;  // 005C6239 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005C623B mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005C623F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005C6246);  // 005C6241 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005C6246 add esp, 0x08
    Push(c, 0x80A24Cu);  // 005C6249 push 0x80A24C
    c.ecx = c.esp + 0x14u;  // 005C624E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C6257);  // 005C6252 call 0x0011EB50
    Push(c, 0x0u);  // 005C6257 push 0x00
    Push(c, 0x0u);  // 005C6259 push 0x00
    Push(c, 0x0u);  // 005C625B push 0x00
    c.edx = c.esp + 0x1Cu;  // 005C625D lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005C6261 push 0xD786B4C
    Push(c, c.edx);  // 005C6266 push edx
    W32(c.esp + 0x8Cu, 0x5u);  // 005C6267 mov dword ptr [esp+0x8C], 0x05
    CallAt(c, R32(0x9221C4u), 0x005C6278);  // 005C6272 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005C6278 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005C627B lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005C627F mov edi, eax
    W32(c.esp + 0x78u, c.esi);  // 005C6281 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x005C628A);  // 005C6285 call 0x0011D640
    Push(c, 0x80A23Cu);  // 005C628A push 0x80A23C
    c.ecx = c.esp + 0x14u;  // 005C628F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C6298);  // 005C6293 call 0x0011EB50
    Push(c, 0x0u);  // 005C6298 push 0x00
    Push(c, 0x0u);  // 005C629A push 0x00
    Push(c, 0x0u);  // 005C629C push 0x00
    c.eax = c.esp + 0x1Cu;  // 005C629E lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005C62A2 push 0xD786B4C
    Push(c, c.eax);  // 005C62A7 push eax
    W32(c.esp + 0x8Cu, 0x6u);  // 005C62A8 mov dword ptr [esp+0x8C], 0x06
    CallAt(c, R32(0x9221C4u), 0x005C62B9);  // 005C62B3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005C62B9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005C62BC lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005C62C0 mov ebx, eax
    W32(c.esp + 0x78u, c.esi);  // 005C62C2 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x005C62CB);  // 005C62C6 call 0x0011D640
    Push(c, 0x80A230u);  // 005C62CB push 0x80A230
    c.ecx = c.esp + 0x14u;  // 005C62D0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C62D9);  // 005C62D4 call 0x0011EB50
    Push(c, 0x0u);  // 005C62D9 push 0x00
    Push(c, 0x1D5195F3u);  // 005C62DB push 0x1D5195F3
    c.ecx = c.esp + 0x18u;  // 005C62E0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005C62E4 push ecx
    Push(c, c.edi);  // 005C62E5 push edi
    W32(c.esp + 0x88u, 0x7u);  // 005C62E6 mov dword ptr [esp+0x88], 0x07
    CallAt(c, R32(0x9221E8u), 0x005C62F7);  // 005C62F1 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 005C62F7 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005C62FA lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 005C62FE mov ebp, eax
    W32(c.esp + 0x78u, c.esi);  // 005C6300 mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x005C6309);  // 005C6304 call 0x0011D640
    c.eax = 0x1D5195F3u;  // 005C6309 mov eax, 0x1D5195F3
    Push(c, c.eax);  // 005C630E push eax
    Push(c, c.ecx);  // 005C630F push ecx
    c.eax = c.esp;  // 005C6310 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005C6312 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 005C6316 mov [eax], edi
    CallAt(c, 0x0011E570, 0x005C631D);  // 005C6318 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005C631D add esp, 0x08
    Push(c, 0x80A224u);  // 005C6320 push 0x80A224
    c.ecx = c.esp + 0x14u;  // 005C6325 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C632E);  // 005C6329 call 0x0011EB50
    Push(c, 0x0u);  // 005C632E push 0x00
    Push(c, 0x1D5195F3u);  // 005C6330 push 0x1D5195F3
    c.edx = c.esp + 0x18u;  // 005C6335 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005C6339 push edx
    Push(c, c.ebx);  // 005C633A push ebx
    W32(c.esp + 0x88u, 0x8u);  // 005C633B mov dword ptr [esp+0x88], 0x08
    CallAt(c, R32(0x9221E8u), 0x005C634C);  // 005C6346 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 005C634C add esp, 0x10
    c.edi = c.eax;  // 005C634F mov edi, eax
    W32(c.esp + 0x78u, c.esi);  // 005C6351 mov [esp+0x78], esi
    c.ecx = c.esp + 0x10u;  // 005C6355 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x005C635E);  // 005C6359 call 0x0011D640
    c.eax = 0x1D5195F3u;  // 005C635E mov eax, 0x1D5195F3
    Push(c, c.eax);  // 005C6363 push eax
    Push(c, c.ecx);  // 005C6364 push ecx
    c.eax = c.esp;  // 005C6365 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005C6367 mov [esp+0x18], esp
    W32(c.eax, c.ebx);  // 005C636B mov [eax], ebx
    CallAt(c, 0x0011E570, 0x005C6372);  // 005C636D call 0x0011E570
    Push(c, c.ebp);  // 005C6372 push ebp
    CallAt(c, R32(0x9221ECu), 0x005C6379);  // 005C6373 call [0x009221EC]
    Push(c, c.edi);  // 005C6379 push edi
    CallAt(c, R32(0x9221ECu), 0x005C6380);  // 005C637A call [0x009221EC]
    c.esp = c.esp + 0x10u;  // 005C6380 add esp, 0x10
    c.eax = 0x36B1A5u;  // 005C6383 mov eax, 0x36B1A5
    Push(c, c.eax);  // 005C6388 push eax
    Push(c, c.ecx);  // 005C6389 push ecx
    c.ecx = R32(0x921EBCu);  // 005C638A mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x844u);  // 005C6390 mov edx, [ecx+0x844]
    c.eax = c.esp;  // 005C6396 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005C6398 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 005C639C mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x005C63A3);  // 005C639E call 0x001AD3F0
    c.eax = R32(c.esp + 0x20u);  // 005C63A3 mov eax, [esp+0x20]
    Push(c, 0x0u);  // 005C63A7 push 0x00
    Push(c, 0xF95C2FCFu);  // 005C63A9 push 0xF95C2FCF
    Push(c, c.eax);  // 005C63AE push eax
    CallAt(c, R32(0x922A34u), 0x005C63B5);  // 005C63AF call [0x00922A34]
    Push(c, 0x41100000u);  // 005C63B5 push 0x41100000
    CallAt(c, 0x0011E4F0, 0x005C63BF);  // 005C63BA call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 005C63BF add esp, 0x18
    Push(c, 0x82BC28u);  // 005C63C2 push 0x82BC28
    c.ecx = c.esp + 0x18u;  // 005C63C7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005C63D0);  // 005C63CB call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 005C63D0 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005C63D4 push ecx
    W32(c.esp + 0x7Cu, 0x9u);  // 005C63D5 mov dword ptr [esp+0x7C], 0x09
    CallAt(c, R32(0x922434u), 0x005C63E3);  // 005C63DD call [0x00922434]
    c.esp = c.esp + 0x4u;  // 005C63E3 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 005C63E6 lea ecx, [esp+0x14]
    W32(c.esp + 0x78u, c.esi);  // 005C63EA mov [esp+0x78], esi
    CallAt(c, 0x0011D640, 0x005C63F3);  // 005C63EE call 0x0011D640
    c.ecx = R32(c.esp + 0x70u);  // 005C63F3 mov ecx, [esp+0x70]
    c.edi = Pop(c);  // 005C63F7 pop edi
    c.esi = Pop(c);  // 005C63F8 pop esi
    c.ebp = Pop(c);  // 005C63F9 pop ebp
    W32(c.fs_base, c.ecx);  // 005C63FA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005C6401 pop ebx
    c.esp = c.esp + 0x6Cu;  // 005C6402 add esp, 0x6C
    return Ret(c);  // 005C6405 ret
}

// BroLvl_gela_SetupSquad (005C6F30): calls the script interface's GScr_GetEntArray ("hawkins"), the script interface's GScr_GetEntArray ("bloomfield"), the script interface's GScr_GetEntArray ("kelly"), the script interface's GScr_GetEntArray ("denley"), the script interface's GScr_ForceSpawn, Scr_GetEntArray ("clear_squad_array"), DynArray_Resize (4 times), Scr_WaitFrames, BroLvl_gela_SetFriendlyChain, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, DynArray_Resize, the script interface's GScr_SetGoalEntity, the script interface's ScrActor_SetString_ec ("Sgt. Hawkins"), the script interface's ScrActor_SetString_ec ("Pvt. Denley"), the script interface's ScrActor_SetString_ec ("Pvt. Bloomfield"), the script interface's ScrActor_SetString_ec ("Pvt. Kelly"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroScr_MagicBulletShieldDefault; in an SEH frame, its script strings released
void BroLvl_gela_SetupSquad(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C6F30 push 0xFFFFFFFF
    Push(c, 0x34F8D9u);  // 005C6F32 push 0x34F8D9
    c.eax = R32(c.fs_base);  // 005C6F37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C6F3D push eax
    W32(c.fs_base, c.esp);  // 005C6F3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C6F45 sub esp, 0x08
    Push(c, c.ebx);  // 005C6F48 push ebx
    Push(c, c.ebp);  // 005C6F49 push ebp
    Push(c, c.esi);  // 005C6F4A push esi
    Push(c, c.edi);  // 005C6F4B push edi
    Push(c, 0x7F96D8u);  // 005C6F4C push 0x7F96D8
    c.ecx = c.esp + 0x14u;  // 005C6F51 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C6F5A);  // 005C6F55 call 0x0011EB50
    Push(c, 0x0u);  // 005C6F5A push 0x00
    Push(c, 0x0u);  // 005C6F5C push 0x00
    Push(c, 0x0u);  // 005C6F5E push 0x00
    c.eax = c.esp + 0x1Cu;  // 005C6F60 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005C6F64 push 0xD786B4C
    Push(c, c.eax);  // 005C6F69 push eax
    W32(c.esp + 0x34u, 0x0u);  // 005C6F6A mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x005C6F78);  // 005C6F72 call [0x009221C4]
    c.ecx = R32(0x921EBCu);  // 005C6F78 mov ecx, [0x00921EBC]
    W32(c.ecx + 0x864u, c.eax);  // 005C6F7E mov [ecx+0x864], eax
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005C6F84 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005C6F87 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005C6F8A lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebx);  // 005C6F8E mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x005C6F97);  // 005C6F92 call 0x0011D640
    Push(c, 0x7F602Cu);  // 005C6F97 push 0x7F602C
    c.ecx = c.esp + 0x14u;  // 005C6F9C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C6FA5);  // 005C6FA0 call 0x0011EB50
    Push(c, 0x0u);  // 005C6FA5 push 0x00
    Push(c, 0x0u);  // 005C6FA7 push 0x00
    Push(c, 0x0u);  // 005C6FA9 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005C6FAB lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005C6FAF push 0xD786B4C
    Push(c, c.edx);  // 005C6FB4 push edx
    W32(c.esp + 0x34u, 0x1u);  // 005C6FB5 mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x005C6FC3);  // 005C6FBD call [0x009221C4]
    c.ecx = R32(0x921EBCu);  // 005C6FC3 mov ecx, [0x00921EBC]
    W32(c.ecx + 0x848u, c.eax);  // 005C6FC9 mov [ecx+0x848], eax
    c.esp = c.esp + 0x14u;  // 005C6FCF add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005C6FD2 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebx);  // 005C6FD6 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x005C6FDF);  // 005C6FDA call 0x0011D640
    Push(c, 0x7F6024u);  // 005C6FDF push 0x7F6024
    c.ecx = c.esp + 0x14u;  // 005C6FE4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C6FED);  // 005C6FE8 call 0x0011EB50
    Push(c, 0x0u);  // 005C6FED push 0x00
    Push(c, 0x0u);  // 005C6FEF push 0x00
    Push(c, 0x0u);  // 005C6FF1 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005C6FF3 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005C6FF7 push 0xD786B4C
    c.ebp = 0x2u;  // 005C6FFC mov ebp, 0x02
    Push(c, c.edx);  // 005C7001 push edx
    W32(c.esp + 0x34u, c.ebp);  // 005C7002 mov [esp+0x34], ebp
    CallAt(c, R32(0x9221C4u), 0x005C700C);  // 005C7006 call [0x009221C4]
    c.ecx = R32(0x921EBCu);  // 005C700C mov ecx, [0x00921EBC]
    W32(c.ecx + 0x840u, c.eax);  // 005C7012 mov [ecx+0x840], eax
    c.esp = c.esp + 0x14u;  // 005C7018 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005C701B lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebx);  // 005C701F mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x005C7028);  // 005C7023 call 0x0011D640
    Push(c, 0x7F96C0u);  // 005C7028 push 0x7F96C0
    c.ecx = c.esp + 0x14u;  // 005C702D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C7036);  // 005C7031 call 0x0011EB50
    Push(c, 0x0u);  // 005C7036 push 0x00
    Push(c, 0x0u);  // 005C7038 push 0x00
    Push(c, 0x0u);  // 005C703A push 0x00
    c.edx = c.esp + 0x1Cu;  // 005C703C lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005C7040 push 0xD786B4C
    c.esi = 0x3u;  // 005C7045 mov esi, 0x03
    Push(c, c.edx);  // 005C704A push edx
    W32(c.esp + 0x34u, c.esi);  // 005C704B mov [esp+0x34], esi
    CallAt(c, R32(0x9221C4u), 0x005C7055);  // 005C704F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005C7055 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005C7058 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005C705C mov edi, eax
    W32(c.esp + 0x20u, c.ebx);  // 005C705E mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x005C7067);  // 005C7062 call 0x0011D640
    Push(c, 0x0u);  // 005C7067 push 0x00
    Push(c, c.edi);  // 005C7069 push edi
    CallAt(c, R32(0x922520u), 0x005C7070);  // 005C706A call [0x00922520]
    c.ecx = R32(0x921EBCu);  // 005C7070 mov ecx, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C7076 add esp, 0x08
    W32(c.ecx + 0x8B8u, c.eax);  // 005C7079 mov [ecx+0x8B8], eax
    Push(c, 0x80A2ECu);  // 005C707F push 0x80A2EC
    c.ecx = c.esp + 0x14u;  // 005C7084 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C708D);  // 005C7088 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C708D mov edx, [0x00921EBC]
    Push(c, 0x0u);  // 005C7093 push 0x00
    c.edx = c.edx + 0x8ACu;  // 005C7095 add edx, 0x8AC
    Push(c, c.edx);  // 005C709B push edx
    c.eax = 0x2D36ED4Eu;  // 005C709C mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005C70A1 push eax
    c.eax = c.esp + 0x1Cu;  // 005C70A2 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005C70A6 push eax
    W32(c.esp + 0x30u, 0x4u);  // 005C70A7 mov dword ptr [esp+0x30], 0x04
    CallAt(c, 0x0011F5D0, 0x005C70B4);  // 005C70AF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005C70B4 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005C70B7 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebx);  // 005C70BB mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x005C70C4);  // 005C70BF call 0x0011D640
    c.edi = R32(0x921EBCu);  // 005C70C4 mov edi, [0x00921EBC]
    c.eax = R32(c.edi + 0x8B4u);  // 005C70CA mov eax, [edi+0x8B4]
    c.edi = c.edi + 0x8ACu;  // 005C70D0 add edi, 0x8AC
    if (int32_t(c.eax) == 0) {  // 005C70D8 jnbe 0x005C70E5
        Push(c, 0x4u);  // 005C70DA push 0x04
        Push(c, 0x1u);  // 005C70DC push 0x01
        c.ecx = c.edi;  // 005C70DE mov ecx, edi
        CallAt(c, 0x00015A90, 0x005C70E5);  // 005C70E0 call 0x00015A90
    }
    c.ecx = R32(0x921EBCu);  // 005C70E5 mov ecx, [0x00921EBC]
    c.edi = R32(c.edi);  // 005C70EB mov edi, [edi]
    c.edx = R32(c.ecx + 0x864u);  // 005C70ED mov edx, [ecx+0x864]
    W32(c.edi, c.edx);  // 005C70F3 mov [edi], edx
    c.edi = R32(0x921EBCu);  // 005C70F5 mov edi, [0x00921EBC]
    c.eax = R32(c.edi + 0x8B4u);  // 005C70FB mov eax, [edi+0x8B4]
    c.edi = c.edi + 0x8ACu;  // 005C7101 add edi, 0x8AC
    if (c.eax <= 0x1u) {  // 005C710A jnbe 0x005C7116
        Push(c, 0x5u);  // 005C710C push 0x05
        Push(c, c.ebp);  // 005C710E push ebp
        c.ecx = c.edi;  // 005C710F mov ecx, edi
        CallAt(c, 0x00015A90, 0x005C7116);  // 005C7111 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005C7116 mov eax, [edi]
    c.ecx = R32(0x921EBCu);  // 005C7118 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x8B8u);  // 005C711E mov edx, [ecx+0x8B8]
    c.eax = c.eax + 0x4u;  // 005C7124 add eax, 0x04
    W32(c.eax, c.edx);  // 005C7127 mov [eax], edx
    c.edi = R32(0x921EBCu);  // 005C7129 mov edi, [0x00921EBC]
    c.eax = R32(c.edi + 0x8B4u);  // 005C712F mov eax, [edi+0x8B4]
    c.edi = c.edi + 0x8ACu;  // 005C7135 add edi, 0x8AC
    if (c.eax <= c.ebp) {  // 005C713D jnbe 0x005C7149
        Push(c, 0x6u);  // 005C713F push 0x06
        Push(c, c.esi);  // 005C7141 push esi
        c.ecx = c.edi;  // 005C7142 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005C7149);  // 005C7144 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005C7149 mov eax, [edi]
    c.ecx = R32(0x921EBCu);  // 005C714B mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x848u);  // 005C7151 mov edx, [ecx+0x848]
    c.eax = c.eax + 0x8u;  // 005C7157 add eax, 0x08
    W32(c.eax, c.edx);  // 005C715A mov [eax], edx
    c.edi = R32(0x921EBCu);  // 005C715C mov edi, [0x00921EBC]
    c.eax = R32(c.edi + 0x8B4u);  // 005C7162 mov eax, [edi+0x8B4]
    c.edi = c.edi + 0x8ACu;  // 005C7168 add edi, 0x8AC
    if (c.eax <= c.esi) {  // 005C7170 jnbe 0x005C717D
        Push(c, 0x7u);  // 005C7172 push 0x07
        Push(c, 0x4u);  // 005C7174 push 0x04
        c.ecx = c.edi;  // 005C7176 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005C717D);  // 005C7178 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005C717D mov eax, [edi]
    c.ecx = R32(0x921EBCu);  // 005C717F mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x840u);  // 005C7185 mov edx, [ecx+0x840]
    c.eax = c.eax + 0xCu;  // 005C718B add eax, 0x0C
    Push(c, 0x0u);  // 005C718E push 0x00
    W32(c.eax, c.edx);  // 005C7190 mov [eax], edx
    CallAt(c, 0x0011E540, 0x005C7197);  // 005C7192 call 0x0011E540
    c.ecx = c.esp;  // 005C7197 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005C7199 mov [esp+0x14], esp
    Push(c, 0x990B00u);  // 005C719D push 0x990B00
    CallAt(c, 0x0011EB50, 0x005C71A7);  // 005C71A2 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C71AC);  // 005C71A7 call 0x005BD570
    c.ecx = R32(0x921EBCu);  // 005C71AC mov ecx, [0x00921EBC]
    c.edi = R32(c.ecx + 0x8B4u);  // 005C71B2 mov edi, [ecx+0x8B4]
    c.eax = 0u;  // 005C71B8 xor eax, eax
    c.esp = c.esp + 0x4u;  // 005C71BA add esp, 0x04
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 005C71BF setnle al
    if (c.eax == 0) goto loc_005C726E;  // 005C71C4 jz 0x005C726E
    c.edi = 0u;  // 005C71CA xor edi, edi
    c.esi = 0x1u;  // 005C71CC mov esi, 0x01
loc_005C71D1:
    c.eax = R32(c.ecx + 0x8B4u);  // 005C71D1 mov eax, [ecx+0x8B4]
    c.ebx = c.ecx + 0x8ACu;  // 005C71D7 lea ebx, [ecx+0x8AC]
    c.ebp = c.esi - 0x1u;  // 005C71DD lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 005C71E2 jb 0x005C71F0
        c.eax = c.esi + 0x3u;  // 005C71E4 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005C71E7 push eax
        Push(c, c.esi);  // 005C71E8 push esi
        c.ecx = c.ebx;  // 005C71E9 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x005C71F0);  // 005C71EB call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 005C71F0 mov eax, [ebx]
    c.ecx = R32(c.eax + c.edi * 1);  // 005C71F2 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 005C71F5 add eax, edi
    Push(c, 0x41800000u);  // 005C71F7 push 0x41800000
    Push(c, c.ecx);  // 005C71FC push ecx
    CallAt(c, R32(0x922DF4u), 0x005C7203);  // 005C71FD call [0x00922DF4]
    c.ebx = R32(0x921EBCu);  // 005C7203 mov ebx, [0x00921EBC]
    c.eax = R32(c.ebx + 0x8B4u);  // 005C7209 mov eax, [ebx+0x8B4]
    c.ebx = c.ebx + 0x8ACu;  // 005C720F add ebx, 0x8AC
    c.esp = c.esp + 0x8u;  // 005C7215 add esp, 0x08
    if (c.ebp >= c.eax) {  // 005C721A jb 0x005C7228
        c.edx = c.esi + 0x3u;  // 005C721C lea edx, [esi+0x03]
        Push(c, c.edx);  // 005C721F push edx
        Push(c, c.esi);  // 005C7220 push esi
        c.ecx = c.ebx;  // 005C7221 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x005C7228);  // 005C7223 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 005C7228 mov eax, [ebx]
    c.ecx = R32(0x921EBCu);  // 005C722A mov ecx, [0x00921EBC]
    c.ecx = R32(c.ecx + 0x7F8u);  // 005C7230 mov ecx, [ecx+0x7F8]
    c.eax = c.eax + c.edi;  // 005C7236 add eax, edi
    c.eax = R32(c.eax);  // 005C7238 mov eax, [eax]
    Push(c, c.ecx);  // 005C723A push ecx
    Push(c, c.eax);  // 005C723B push eax
    CallAt(c, R32(0x92268Cu), 0x005C7242);  // 005C723C call [0x0092268C]
    c.ecx = R32(0x921EBCu);  // 005C7242 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005C7248 mov eax, [ecx+0x8B4]
    c.esp = c.esp + 0x8u;  // 005C724E add esp, 0x08
    c.esi = c.esi + 1u;  // 005C7251 inc esi
    c.ebx = 0u;  // 005C7252 xor ebx, ebx
    c.edi = c.edi + 0x4u;  // 005C7254 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 005C7257 lea edx, [esi-0x01]
    SetLow8(c.ebx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 005C725C setl bl
    c.eax = c.ebx;  // 005C725F mov eax, ebx
    if (c.eax != 0) goto loc_005C71D1;  // 005C7263 jnz 0x005C71D1
    c.ebx = 0xFFFFFFFFu;  // 005C7269 mov ebx, 0xFFFFFFFF
loc_005C726E:
    Push(c, 0x7F9680u);  // 005C726E push 0x7F9680
    c.ecx = c.esp + 0x14u;  // 005C7273 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C727C);  // 005C7277 call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005C727C mov esi, [0x00921EBC]
    Push(c, c.ecx);  // 005C7282 push ecx
    c.eax = c.esp + 0x14u;  // 005C7283 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 005C7287 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005C7289 mov [esp+0x18], esp
    Push(c, c.eax);  // 005C728D push eax
    W32(c.esp + 0x28u, 0x5u);  // 005C728E mov dword ptr [esp+0x28], 0x05
    c.esi = c.esi + 0x864u;  // 005C7296 add esi, 0x864
    CallAt(c, 0x0011D5E0, 0x005C72A1);  // 005C729C call 0x0011D5E0
    c.ecx = R32(c.esi);  // 005C72A1 mov ecx, [esi]
    Push(c, c.ecx);  // 005C72A3 push ecx
    CallAt(c, R32(0x922D2Cu), 0x005C72AA);  // 005C72A4 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005C72AA add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005C72AD lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebx);  // 005C72B1 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x005C72BA);  // 005C72B5 call 0x0011D640
    Push(c, 0x7F9674u);  // 005C72BA push 0x7F9674
    c.ecx = c.esp + 0x14u;  // 005C72BF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C72C8);  // 005C72C3 call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005C72C8 mov esi, [0x00921EBC]
    Push(c, c.ecx);  // 005C72CE push ecx
    c.edx = c.esp + 0x14u;  // 005C72CF lea edx, [esp+0x14]
    c.ecx = c.esp;  // 005C72D3 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005C72D5 mov [esp+0x18], esp
    Push(c, c.edx);  // 005C72D9 push edx
    W32(c.esp + 0x28u, 0x6u);  // 005C72DA mov dword ptr [esp+0x28], 0x06
    c.esi = c.esi + 0x8B8u;  // 005C72E2 add esi, 0x8B8
    CallAt(c, 0x0011D5E0, 0x005C72ED);  // 005C72E8 call 0x0011D5E0
    c.eax = R32(c.esi);  // 005C72ED mov eax, [esi]
    Push(c, c.eax);  // 005C72EF push eax
    CallAt(c, R32(0x922D2Cu), 0x005C72F6);  // 005C72F0 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005C72F6 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005C72F9 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebx);  // 005C72FD mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x005C7306);  // 005C7301 call 0x0011D640
    Push(c, 0x7F9664u);  // 005C7306 push 0x7F9664
    c.ecx = c.esp + 0x14u;  // 005C730B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C7314);  // 005C730F call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005C7314 mov esi, [0x00921EBC]
    Push(c, c.ecx);  // 005C731A push ecx
    c.edx = c.esp + 0x14u;  // 005C731B lea edx, [esp+0x14]
    c.ecx = c.esp;  // 005C731F mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005C7321 mov [esp+0x18], esp
    Push(c, c.edx);  // 005C7325 push edx
    W32(c.esp + 0x28u, 0x7u);  // 005C7326 mov dword ptr [esp+0x28], 0x07
    c.esi = c.esi + 0x848u;  // 005C732E add esi, 0x848
    CallAt(c, 0x0011D5E0, 0x005C7339);  // 005C7334 call 0x0011D5E0
    c.eax = R32(c.esi);  // 005C7339 mov eax, [esi]
    Push(c, c.eax);  // 005C733B push eax
    CallAt(c, R32(0x922D2Cu), 0x005C7342);  // 005C733C call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005C7342 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005C7345 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebx);  // 005C7349 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x005C7352);  // 005C734D call 0x0011D640
    Push(c, 0x7F9658u);  // 005C7352 push 0x7F9658
    c.ecx = c.esp + 0x14u;  // 005C7357 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C7360);  // 005C735B call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005C7360 mov esi, [0x00921EBC]
    Push(c, c.ecx);  // 005C7366 push ecx
    c.edx = c.esp + 0x14u;  // 005C7367 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 005C736B mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005C736D mov [esp+0x18], esp
    Push(c, c.edx);  // 005C7371 push edx
    W32(c.esp + 0x28u, 0x8u);  // 005C7372 mov dword ptr [esp+0x28], 0x08
    c.esi = c.esi + 0x840u;  // 005C737A add esi, 0x840
    CallAt(c, 0x0011D5E0, 0x005C7385);  // 005C7380 call 0x0011D5E0
    c.eax = R32(c.esi);  // 005C7385 mov eax, [esi]
    Push(c, c.eax);  // 005C7387 push eax
    CallAt(c, R32(0x922D2Cu), 0x005C738E);  // 005C7388 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005C738E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005C7391 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebx);  // 005C7395 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x005C739E);  // 005C7399 call 0x0011D640
    c.esi = 0u;  // 005C739E xor esi, esi
    c.eax = R32(0x921EBCu);  // 005C73A0 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005C73A5 mov ecx, [eax+0x8B4]
    if (int32_t(c.ecx) <= 0) goto loc_005C741E;  // 005C73AD jle 0x005C741E
    c.ebx = 0x1A95A0u;  // 005C73AF mov ebx, 0x1A95A0
loc_005C73B4:
    c.edi = c.eax + 0x8ACu;  // 005C73B4 lea edi, [eax+0x8AC]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005C73BD jnb 0x005C73C6
        c.ecx = R32(c.edi);  // 005C73BF mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 005C73C1 lea eax, [ecx+esi*4]
        goto loc_005C73DA;  // 005C73C4 jmp 0x005C73DA
    }
    c.eax = c.esi + 0x1u;  // 005C73C6 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005C73C9 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005C73CC push edx
    Push(c, c.eax);  // 005C73CD push eax
    c.ecx = c.edi;  // 005C73CE mov ecx, edi
    CallAt(c, 0x00015A90, 0x005C73D5);  // 005C73D0 call 0x00015A90
    c.eax = R32(c.edi);  // 005C73D5 mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 005C73D7 lea eax, [eax+esi*4]
loc_005C73DA:
    c.edi = R32(c.eax);  // 005C73DA mov edi, [eax]
    Push(c, 0xCu);  // 005C73DC push 0x0C
    CallAt(c, R32(0x922928u), 0x005C73E4);  // 005C73DE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005C73E4 add esp, 0x04
    if (c.eax != 0) {  // 005C73E9 jz 0x005C73F9
        W32(c.eax, 0x7F5BA0u);  // 005C73EB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 005C73F1 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 005C73F4 mov [eax+0x08], edi
        goto loc_005C73FB;  // 005C73F7 jmp 0x005C73FB
    }
    c.eax = 0u;  // 005C73F9 xor eax, eax
loc_005C73FB:
    Push(c, 0x0u);  // 005C73FB push 0x00
    Push(c, c.eax);  // 005C73FD push eax
    Push(c, c.edi);  // 005C73FE push edi
    Push(c, 0x0u);  // 005C73FF push 0x00
    Push(c, 0x0u);  // 005C7401 push 0x00
    Push(c, 0x0u);  // 005C7403 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C740B);  // 005C7405 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005C740B mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005C7410 mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x18u;  // 005C7416 add esp, 0x18
    c.esi = c.esi + 1u;  // 005C7419 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_005C73B4;  // 005C741C jl 0x005C73B4
loc_005C741E:
    c.ecx = R32(c.esp + 0x18u);  // 005C741E mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 005C7422 pop edi
    c.esi = Pop(c);  // 005C7423 pop esi
    c.ebp = Pop(c);  // 005C7424 pop ebp
    W32(c.fs_base, c.ecx);  // 005C7425 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005C742C pop ebx
    c.esp = c.esp + 0x14u;  // 005C742D add esp, 0x14
    return Ret(c);  // 005C7430 ret
}

// BroLvl_gela_Event2Igc (005CB0C0): calls BroLvl_gela_WaitTriggerOff ("trig_evnt02_kill_mgnest_ai"), the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_SetObjectiveState ("done") (3 times), BroLvl_gela_ObjectiveThread, Scr_Wait, BroLvl_gela_SetFriendlyChain, the script interface's GScr_GetNode ("targetname", "nod_event02_igc_denly"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "nod_event02_igc_hawkins"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "nod_event02_igc_saunders"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "nod_event02_igc_blackburn"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Free; sets to 1 the bytes +0x38, +0x8A8 of an object it holds (the level object for a notify); threads of BroLvl_gela_RandomBoneHits_3; in an SEH frame, its script strings released
void BroLvl_gela_Event2Igc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005CB0C0 push 0xFFFFFFFF
    Push(c, 0x34FDDBu);  // 005CB0C2 push 0x34FDDB
    c.eax = R32(c.fs_base);  // 005CB0C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CB0CD push eax
    W32(c.fs_base, c.esp);  // 005CB0CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005CB0D5 sub esp, 0x18
    Push(c, c.ebx);  // 005CB0D8 push ebx
    Push(c, c.ebp);  // 005CB0D9 push ebp
    Push(c, c.esi);  // 005CB0DA push esi
    Push(c, c.edi);  // 005CB0DB push edi
    Push(c, c.ecx);  // 005CB0DC push ecx
    c.ecx = c.esp;  // 005CB0DD mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005CB0DF mov [esp+0x14], esp
    Push(c, 0x80A800u);  // 005CB0E3 push 0x80A800
    CallAt(c, 0x0011EB50, 0x005CB0ED);  // 005CB0E8 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005CB0F2);  // 005CB0ED call 0x005BD600
    c.ebx = 0u;  // 005CB0F2 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 005CB0F4 add esp, 0x04
    W32(c.esp + 0x1Cu, c.ebx);  // 005CB0F7 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 005CB0FB mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 005CB0FF mov [esp+0x24], ebx
    Push(c, 0x83208Cu);  // 005CB103 push 0x83208C
    c.ecx = c.esp + 0x18u;  // 005CB108 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 005CB10C mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x005CB115);  // 005CB110 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 005CB115 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005CB119 push eax
    c.ecx = c.esp + 0x20u;  // 005CB11A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005CB11E push ecx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005CB11F mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9223D0u), 0x005CB12A);  // 005CB124 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 005CB12A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005CB12D lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 005CB131 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x005CB13A);  // 005CB135 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 005CB13A mov ecx, [esp+0x24]
    c.eax = 0u;  // 005CB13E xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005CB142 setnle al
    if (c.eax == c.ebx) goto loc_005CB21F;  // 005CB147 jz 0x005CB21F
    c.ebp = 0u;  // 005CB14D xor ebp, ebp
    c.esi = 0x1u;  // 005CB14F mov esi, 0x01
loc_005CB154:
    c.edi = c.esi - 0x1u;  // 005CB154 lea edi, [esi-0x01]
    if (c.edi < c.ecx) {  // 005CB159 jnb 0x005CB164
        c.edx = R32(c.esp + 0x1Cu);  // 005CB15B mov edx, [esp+0x1C]
        c.eax = c.edx + c.ebp * 1;  // 005CB15F lea eax, [edx+ebp*1]
        goto loc_005CB179;  // 005CB162 jmp 0x005CB179
    }
    c.eax = c.esi + 0x3u;  // 005CB164 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005CB167 push eax
    Push(c, c.esi);  // 005CB168 push esi
    c.ecx = c.esp + 0x24u;  // 005CB169 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CB172);  // 005CB16D call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 005CB172 mov ecx, [esp+0x1C]
    c.eax = c.ecx + c.ebp * 1;  // 005CB176 lea eax, [ecx+ebp*1]
loc_005CB179:
    c.eax = R32(c.eax);  // 005CB179 mov eax, [eax]
    Push(c, c.eax);  // 005CB17B push eax
    CallAt(c, R32(0x922210u), 0x005CB182);  // 005CB17C call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005CB182 add esp, 0x04
    if (c.eax == 0) goto loc_005CB203;  // 005CB187 jz 0x005CB203
    ua = c.edi; ub = R32(c.esp + 0x24u);
    LoadSS(c, 0, R32(0x83EBF8u));  // 005CB18D movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005CB195 movss [esp+0x18], xmm0
    if (ua < ub) {  // 005CB19B jnb 0x005CB1A6
        c.edx = R32(c.esp + 0x1Cu);  // 005CB19D mov edx, [esp+0x1C]
        c.eax = c.edx + c.ebp * 1;  // 005CB1A1 lea eax, [edx+ebp*1]
        goto loc_005CB1BB;  // 005CB1A4 jmp 0x005CB1BB
    }
    c.eax = c.esi + 0x3u;  // 005CB1A6 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005CB1A9 push eax
    Push(c, c.esi);  // 005CB1AA push esi
    c.ecx = c.esp + 0x24u;  // 005CB1AB lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CB1B4);  // 005CB1AF call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 005CB1B4 mov ecx, [esp+0x1C]
    c.eax = c.ecx + c.ebp * 1;  // 005CB1B8 lea eax, [ecx+ebp*1]
loc_005CB1BB:
    c.edi = R32(c.eax);  // 005CB1BB mov edi, [eax]
    Push(c, 0x14u);  // 005CB1BD push 0x14
    CallAt(c, R32(0x922928u), 0x005CB1C5);  // 005CB1BF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005CB1C5 add esp, 0x04
    if (c.eax != 0) {  // 005CB1CA jz 0x005CB1EC
        c.edx = R32(c.esp + 0x18u);  // 005CB1CC mov edx, [esp+0x18]
        W32(c.eax, 0x7F49ECu);  // 005CB1D0 mov dword ptr [eax], 0x7F49EC
        W32(c.eax + 0x4u, 0x5C7CA0u);  // 005CB1D6 mov dword ptr [eax+0x04], 0x5C7CA0
        W32(c.eax + 0x8u, c.edi);  // 005CB1DD mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x3u);  // 005CB1E0 mov dword ptr [eax+0x0C], 0x03
        W32(c.eax + 0x10u, c.edx);  // 005CB1E7 mov [eax+0x10], edx
        goto loc_005CB1EE;  // 005CB1EA jmp 0x005CB1EE
    }
    c.eax = 0u;  // 005CB1EC xor eax, eax
loc_005CB1EE:
    Push(c, 0x0u);  // 005CB1EE push 0x00
    Push(c, c.eax);  // 005CB1F0 push eax
    Push(c, c.edi);  // 005CB1F1 push edi
    Push(c, 0x0u);  // 005CB1F2 push 0x00
    Push(c, 0x0u);  // 005CB1F4 push 0x00
    Push(c, 0x0u);  // 005CB1F6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005CB1FE);  // 005CB1F8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005CB1FE add esp, 0x18
    c.ebx = 0u;  // 005CB201 xor ebx, ebx
loc_005CB203:
    c.ecx = R32(c.esp + 0x24u);  // 005CB203 mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 005CB207 inc esi
    c.edx = 0u;  // 005CB208 xor edx, edx
    c.eax = c.esi - 0x1u;  // 005CB20A lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 005CB20D add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005CB212 setl dl
    c.eax = c.edx;  // 005CB215 mov eax, edx
    if (c.eax != c.ebx) goto loc_005CB154;  // 005CB219 jnz 0x005CB154
loc_005CB21F:
    c.eax = R32(0x921EBCu);  // 005CB21F mov eax, [0x00921EBC]
    Push(c, 0x83AE34u);  // 005CB224 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 005CB229 lea ecx, [esp+0x18]
    W8(c.eax + 0x8A8u, uint8_t(0x1u));  // 005CB22D mov byte ptr [eax+0x8A8], 0x01
    CallAt(c, 0x0011EB50, 0x005CB239);  // 005CB234 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 005CB239 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005CB23D push ecx
    Push(c, 0x3u);  // 005CB23E push 0x03
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 005CB240 mov byte ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9222BCu), 0x005CB24B);  // 005CB245 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005CB24B add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005CB24E lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 005CB252 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x005CB25C);  // 005CB257 call 0x0011D640
    Push(c, 0x83AE34u);  // 005CB25C push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 005CB261 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CB26A);  // 005CB265 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 005CB26A lea edx, [esp+0x14]
    Push(c, c.edx);  // 005CB26E push edx
    Push(c, 0x4u);  // 005CB26F push 0x04
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 005CB271 mov byte ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9222BCu), 0x005CB27C);  // 005CB276 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005CB27C add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005CB27F lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 005CB283 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x005CB28D);  // 005CB288 call 0x0011D640
    Push(c, 0x83AE34u);  // 005CB28D push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 005CB292 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CB29B);  // 005CB296 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 005CB29B lea eax, [esp+0x14]
    Push(c, c.eax);  // 005CB29F push eax
    Push(c, 0x5u);  // 005CB2A0 push 0x05
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 005CB2A2 mov byte ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9222BCu), 0x005CB2AD);  // 005CB2A7 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005CB2AD add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005CB2B0 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 005CB2B4 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x005CB2BE);  // 005CB2B9 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005CB2BE mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005CB2C5 jz 0x005CB2CC
        c.ecx = c.eax + 0x4u;  // 005CB2C7 lea ecx, [eax+0x04]
        goto loc_005CB2CE;  // 005CB2CA jmp 0x005CB2CE
    }
    c.ecx = 0u;  // 005CB2CC xor ecx, ecx
loc_005CB2CE:
    Push(c, c.ecx);  // 005CB2CE push ecx
    c.eax = c.esp;  // 005CB2CF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CB2D1 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 005CB2D5 push ecx
    W32(c.eax, 0x1u);  // 005CB2D6 mov dword ptr [eax], 0x01
    c.ecx = R32(c.ecx);  // 005CB2DC mov ecx, [ecx]
    c.eax = c.esp;  // 005CB2DE mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005CB2E0 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005CB2E4 mov [eax], ecx
    CallAt(c, 0x005BCA20, 0x005CB2EB);  // 005CB2E6 call 0x005BCA20
    Push(c, 0x3F800000u);  // 005CB2EB push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005CB2F5);  // 005CB2F0 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 005CB2F5 add esp, 0x08
    c.ecx = c.esp;  // 005CB2F8 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CB2FA mov [esp+0x1C], esp
    Push(c, 0x834B10u);  // 005CB2FE push 0x834B10
    CallAt(c, 0x0011EB50, 0x005CB308);  // 005CB303 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CB30D);  // 005CB308 call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005CB30D add esp, 0x04
    Push(c, 0x82DDA8u);  // 005CB310 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 005CB315 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005CB31E);  // 005CB319 call 0x0011EB50
    Push(c, 0x80A7E8u);  // 005CB31E push 0x80A7E8
    c.ecx = c.esp + 0x18u;  // 005CB323 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 005CB327 mov byte ptr [esp+0x34], 0x05
    CallAt(c, 0x0011EB50, 0x005CB331);  // 005CB32C call 0x0011EB50
    Push(c, c.ebx);  // 005CB331 push ebx
    Push(c, c.ebx);  // 005CB332 push ebx
    c.edx = c.esp + 0x20u;  // 005CB333 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005CB337 push edx
    c.eax = c.esp + 0x20u;  // 005CB338 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005CB33C push eax
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 005CB33D mov byte ptr [esp+0x40], 0x06
    CallAt(c, R32(0x9221CCu), 0x005CB348);  // 005CB342 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005CB348 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 005CB34E mov [esp+0x10], eax
    if (ua == ub) {  // 005CB352 jnz 0x005CB358
        W32(c.esp + 0x10u, c.ebx);  // 005CB354 mov [esp+0x10], ebx
    }
    c.ecx = c.esp + 0x14u;  // 005CB358 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 005CB35C mov byte ptr [esp+0x30], 0x05
    CallAt(c, 0x0011D640, 0x005CB366);  // 005CB361 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005CB366 lea ecx, [esp+0x18]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 005CB36A mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x005CB374);  // 005CB36F call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005CB374 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B8u);  // 005CB37A mov eax, [ecx+0x8B8]
    c.edx = c.esp + 0x10u;  // 005CB380 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005CB384 push edx
    Push(c, c.eax);  // 005CB385 push eax
    CallAt(c, R32(0x922688u), 0x005CB38C);  // 005CB386 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005CB38C add esp, 0x08
    Push(c, 0x82DDA8u);  // 005CB38F push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005CB394 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CB39D);  // 005CB398 call 0x0011EB50
    SetLow8(c.ebx, 0x7u);  // 005CB39D mov bl, 0x07
    Push(c, 0x80A7D0u);  // 005CB39F push 0x80A7D0
    c.ecx = c.esp + 0x1Cu;  // 005CB3A4 lea ecx, [esp+0x1C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 005CB3A8 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011EB50, 0x005CB3B1);  // 005CB3AC call 0x0011EB50
    Push(c, 0x0u);  // 005CB3B1 push 0x00
    Push(c, 0x0u);  // 005CB3B3 push 0x00
    c.eax = c.esp + 0x1Cu;  // 005CB3B5 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005CB3B9 push eax
    c.ecx = c.esp + 0x24u;  // 005CB3BA lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005CB3BE push ecx
    W8(c.esp + 0x40u, uint8_t(0x8u));  // 005CB3BF mov byte ptr [esp+0x40], 0x08
    CallAt(c, R32(0x9221CCu), 0x005CB3CA);  // 005CB3C4 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005CB3CA add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 005CB3D0 jnz 0x005CB3D4
        c.eax = 0u;  // 005CB3D2 xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 005CB3D4 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 005CB3D8 mov [esp+0x10], eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 005CB3DC mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x005CB3E5);  // 005CB3E0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005CB3E5 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 005CB3E9 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x005CB3F3);  // 005CB3EE call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CB3F3 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005CB3F9 mov eax, [edx+0x864]
    c.ecx = c.esp + 0x10u;  // 005CB3FF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005CB403 push ecx
    Push(c, c.eax);  // 005CB404 push eax
    CallAt(c, R32(0x922688u), 0x005CB40B);  // 005CB405 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005CB40B add esp, 0x08
    Push(c, 0x82DDA8u);  // 005CB40E push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005CB413 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CB41C);  // 005CB417 call 0x0011EB50
    SetLow8(c.ebx, 0x9u);  // 005CB41C mov bl, 0x09
    Push(c, 0x80A7B4u);  // 005CB41E push 0x80A7B4
    c.ecx = c.esp + 0x1Cu;  // 005CB423 lea ecx, [esp+0x1C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 005CB427 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011EB50, 0x005CB430);  // 005CB42B call 0x0011EB50
    Push(c, 0x0u);  // 005CB430 push 0x00
    Push(c, 0x0u);  // 005CB432 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005CB434 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CB438 push edx
    c.eax = c.esp + 0x24u;  // 005CB439 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005CB43D push eax
    W8(c.esp + 0x40u, uint8_t(0xAu));  // 005CB43E mov byte ptr [esp+0x40], 0x0A
    CallAt(c, R32(0x9221CCu), 0x005CB449);  // 005CB443 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005CB449 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 005CB44F jnz 0x005CB453
        c.eax = 0u;  // 005CB451 xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 005CB453 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 005CB457 mov [esp+0x10], eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 005CB45B mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x005CB464);  // 005CB45F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005CB464 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 005CB468 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x005CB472);  // 005CB46D call 0x0011D640
    c.esi = R32(0x921EBCu);  // 005CB472 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x878u);  // 005CB478 mov eax, [esi+0x878]
    c.esi = c.esi + 0x870u;  // 005CB47E add esi, 0x870
    if (int32_t(c.eax) == 0) {  // 005CB486 jnbe 0x005CB493
        Push(c, 0x4u);  // 005CB488 push 0x04
        Push(c, 0x1u);  // 005CB48A push 0x01
        c.ecx = c.esi;  // 005CB48C mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CB493);  // 005CB48E call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005CB493 mov esi, [esi]
    c.eax = R32(c.esi);  // 005CB495 mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 005CB497 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005CB49B push ecx
    Push(c, c.eax);  // 005CB49C push eax
    CallAt(c, R32(0x922688u), 0x005CB4A3);  // 005CB49D call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005CB4A3 add esp, 0x08
    Push(c, 0x82DDA8u);  // 005CB4A6 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005CB4AB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CB4B4);  // 005CB4AF call 0x0011EB50
    SetLow8(c.ebx, 0xBu);  // 005CB4B4 mov bl, 0x0B
    Push(c, 0x80A798u);  // 005CB4B6 push 0x80A798
    c.ecx = c.esp + 0x1Cu;  // 005CB4BB lea ecx, [esp+0x1C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 005CB4BF mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011EB50, 0x005CB4C8);  // 005CB4C3 call 0x0011EB50
    Push(c, 0x0u);  // 005CB4C8 push 0x00
    Push(c, 0x0u);  // 005CB4CA push 0x00
    c.edx = c.esp + 0x1Cu;  // 005CB4CC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CB4D0 push edx
    c.eax = c.esp + 0x24u;  // 005CB4D1 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005CB4D5 push eax
    W8(c.esp + 0x40u, uint8_t(0xCu));  // 005CB4D6 mov byte ptr [esp+0x40], 0x0C
    CallAt(c, R32(0x9221CCu), 0x005CB4E1);  // 005CB4DB call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005CB4E1 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 005CB4E7 jnz 0x005CB4EB
        c.eax = 0u;  // 005CB4E9 xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 005CB4EB lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 005CB4EF mov [esp+0x10], eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 005CB4F3 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x005CB4FC);  // 005CB4F7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005CB4FC lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 005CB500 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x005CB50A);  // 005CB505 call 0x0011D640
    c.esi = R32(0x921EBCu);  // 005CB50A mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x878u);  // 005CB510 mov eax, [esi+0x878]
    c.esi = c.esi + 0x870u;  // 005CB516 add esi, 0x870
    if (c.eax <= 0x1u) {  // 005CB51F jnbe 0x005CB52C
        Push(c, 0x5u);  // 005CB521 push 0x05
        Push(c, 0x2u);  // 005CB523 push 0x02
        c.ecx = c.esi;  // 005CB525 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005CB52C);  // 005CB527 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005CB52C mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 005CB52E add eax, 0x04
    c.eax = R32(c.eax);  // 005CB531 mov eax, [eax]
    c.ecx = c.esp + 0x10u;  // 005CB533 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005CB537 push ecx
    Push(c, c.eax);  // 005CB538 push eax
    CallAt(c, R32(0x922688u), 0x005CB53F);  // 005CB539 call [0x00922688]
    c.eax = R32(c.esp + 0x24u);  // 005CB53F mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005CB543 add esp, 0x08
    ua = c.eax;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 005CB548 mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != 0) {  // 005CB550 jz 0x005CB55B
        Push(c, c.eax);  // 005CB552 push eax
        CallAt(c, 0x002F5E10, 0x005CB558);  // 005CB553 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CB558 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 005CB55B mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 005CB55F pop edi
    c.esi = Pop(c);  // 005CB560 pop esi
    c.ebp = Pop(c);  // 005CB561 pop ebp
    W32(c.fs_base, c.ecx);  // 005CB562 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CB569 pop ebx
    c.esp = c.esp + 0x24u;  // 005CB56A add esp, 0x24
    return Ret(c);  // 005CB56D ret
}

// BroLvl_gela_TankMg34Turret_2 (005D4100): calls the script interface's GScr_SpawnTurret ("mg34_german_tank", "misc_turret"), ScrField_mgturret (2 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrField_mgturret, ScrField_script_delay_min, ScrField_mgturret, ScrField_script_delay_max, ScrField_mgturret, ScrField_script_burst_min, ScrField_mgturret, ScrField_script_burst_max, ScrField_h629afc27_IsDefined, ScrField_h629afc27, ScrField_mgturret, the script interface's Turret_SetF54, ScrField_mgturret ("axis"), the script interface's GScr_Turret_SetTeam, ScrField_mgturret, the script interface's Turret_SetTarget, ScrField_mgturret, the script interface's GScr_Turret_MakeUnusable, ScrField_mgturret, the script interface's GScr_Turret_SetMode, the script interface's GScr_FindZone ("gela_dyn_vehicles3"), ScrField_mgturret ("v_gunturret"), the script interface's GScr_SetModel, ScrField_mgturret ("tag_gunhull"), the script interface's GScr_LinkToTagWithOffset, the script interface's ScrEnt_GetAngles, ScrField_mgturret, the script interface's ScrEnt_SetAngles, ScrField_mgturret, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, ScrField_mgturret, the script interface's GScr_Delete; sets to 1 the byte +0x4C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_TankMg34Turret_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005D4100 push 0xFFFFFFFF
    Push(c, 0x3507BFu);  // 005D4102 push 0x3507BF
    c.eax = R32(c.fs_base);  // 005D4107 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D410D push eax
    W32(c.fs_base, c.esp);  // 005D410E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005D4115 sub esp, 0x24
    Push(c, c.ebx);  // 005D4118 push ebx
    Push(c, c.ebp);  // 005D4119 push ebp
    Push(c, c.esi);  // 005D411A push esi
    Push(c, c.edi);  // 005D411B push edi
    Push(c, 0x801670u);  // 005D411C push 0x801670
    c.ecx = c.esp + 0x18u;  // 005D4121 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D412A);  // 005D4125 call 0x0011EB50
    Push(c, 0x839E8Cu);  // 005D412A push 0x839E8C
    c.ecx = c.esp + 0x14u;  // 005D412F lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0x0u);  // 005D4133 mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0011EB50, 0x005D4140);  // 005D413B call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005D4140 xorps xmm0, xmm0
    Push(c, 0x0u);  // 005D4143 push 0x00
    c.eax = c.esp + 0x18u;  // 005D4145 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005D4149 push eax
    c.ecx = c.esp + 0x24u;  // 005D414A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005D414E push ecx
    c.edx = c.esp + 0x1Cu;  // 005D414F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D4153 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D4154 mov byte ptr [esp+0x4C], 0x01
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005D4159 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005D415F movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005D4165 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922300u), 0x005D4171);  // 005D416B call [0x00922300]
    c.esi = R32(c.esp + 0x54u);  // 005D4171 mov esi, [esp+0x54]
    c.esp = c.esp + 0xCu;  // 005D4175 add esp, 0x0C
    c.edi = c.eax;  // 005D4178 mov edi, eax
    c.eax = c.esp;  // 005D417A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D417C mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 005D4180 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D4187);  // 005D4182 call 0x0012D8B0
    c.esp = c.esp + 0x4u;  // 005D4187 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 005D418A lea ecx, [esp+0x10]
    W32(c.eax, c.edi);  // 005D418E mov [eax], edi
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 005D4190 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x005D419A);  // 005D4195 call 0x0011D640
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005D419A or ebx, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 005D419D lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebx);  // 005D41A1 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x005D41AA);  // 005D41A5 call 0x0011D640
    Push(c, c.ecx);  // 005D41AA push ecx
    c.eax = c.esp;  // 005D41AB mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D41AD mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D41B1 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D41B8);  // 005D41B3 call 0x0012D8B0
    c.eax = R32(c.eax);  // 005D41B8 mov eax, [eax]
    Push(c, c.eax);  // 005D41BA push eax
    CallAt(c, 0x0011DB20, 0x005D41C0);  // 005D41BB call 0x0011DB20
    c.edi = c.eax;  // 005D41C0 mov edi, eax
    c.esp = c.esp + 0x8u;  // 005D41C2 add esp, 0x08
    if (c.edi == 0) {  // 005D41C7 jnz 0x005D41CE
        c.edi = 0x922E94u;  // 005D41C9 mov edi, 0x922E94
    }
    Push(c, 0x33227998u);  // 005D41CE push 0x33227998
    c.ecx = c.edi;  // 005D41D3 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005D41DA);  // 005D41D5 call 0x0011DB70
    if (c.eax == 0) {  // 005D41DC jnz 0x005D41F8
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005D41DE mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x44u, uint8_t((c.eax & 0xFF)));  // 005D41E3 mov byte ptr [esp+0x44], al
        c.ecx = R32(c.esp + 0x44u);  // 005D41E7 mov ecx, [esp+0x44]
        Push(c, c.ecx);  // 005D41EB push ecx
        Push(c, 0x33227998u);  // 005D41EC push 0x33227998
        c.ecx = c.edi;  // 005D41F1 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005D41F8);  // 005D41F3 call 0x0011EA10
    }
    Push(c, c.ecx);  // 005D41F8 push ecx
    W8(c.eax, uint8_t(0x0u));  // 005D41F9 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 005D41FC mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D41FE mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D4202 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D4209);  // 005D4204 call 0x0012D8B0
    c.edx = R32(c.eax);  // 005D4209 mov edx, [eax]
    c.ecx = c.esp;  // 005D420B mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 005D420D mov [esp+0x48], esp
    W32(c.ecx, c.edx);  // 005D4211 mov [ecx], edx
    CallAt(c, 0x001904F0, 0x005D4218);  // 005D4213 call 0x001904F0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 005D4218 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.eax, c.xmm[0].u[0]);  // 005D4220 movss [eax], xmm0
    c.eax = c.esp;  // 005D4224 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D4226 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D422A mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D4231);  // 005D422C call 0x0012D8B0
    c.eax = R32(c.eax);  // 005D4231 mov eax, [eax]
    c.ecx = c.esp;  // 005D4233 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 005D4235 mov [esp+0x48], esp
    W32(c.ecx, c.eax);  // 005D4239 mov [ecx], eax
    CallAt(c, 0x0018FB10, 0x005D4240);  // 005D423B call 0x0018FB10
    LoadSS(c, 0, R32(0x83ECE8u));  // 005D4240 movss xmm0, dword ptr [0x0083ECE8]
    W32(c.eax, c.xmm[0].u[0]);  // 005D4248 movss [eax], xmm0
    c.eax = c.esp;  // 005D424C mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D424E mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D4252 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D4259);  // 005D4254 call 0x0012D8B0
    c.edx = R32(c.eax);  // 005D4259 mov edx, [eax]
    c.ecx = c.esp;  // 005D425B mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 005D425D mov [esp+0x48], esp
    W32(c.ecx, c.edx);  // 005D4261 mov [ecx], edx
    CallAt(c, 0x00194630, 0x005D4268);  // 005D4263 call 0x00194630
    LoadSS(c, 0, R32(0x83EB20u));  // 005D4268 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax, c.xmm[0].u[0]);  // 005D4270 movss [eax], xmm0
    c.eax = c.esp;  // 005D4274 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D4276 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D427A mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D4281);  // 005D427C call 0x0012D8B0
    c.eax = R32(c.eax);  // 005D4281 mov eax, [eax]
    c.ecx = c.esp;  // 005D4283 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 005D4285 mov [esp+0x48], esp
    W32(c.ecx, c.eax);  // 005D4289 mov [ecx], eax
    CallAt(c, 0x00193310, 0x005D4290);  // 005D428B call 0x00193310
    LoadSS(c, 0, R32(0x83EC9Cu));  // 005D4290 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.eax, c.xmm[0].u[0]);  // 005D4298 movss [eax], xmm0
    W32(c.esp + 0x48u, c.esp);  // 005D429C mov [esp+0x48], esp
    c.eax = c.esp;  // 005D42A0 mov eax, esp
    c.ecx = c.esp + 0x48u;  // 005D42A2 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005D42A6 push ecx
    W32(c.eax, c.esi);  // 005D42A7 mov [eax], esi
    CallAt(c, 0x00194530, 0x005D42AE);  // 005D42A9 call 0x00194530
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005D42AE mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 005D42B0 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 005D42B5 jz 0x005D42E9
        Push(c, c.ecx);  // 005D42B7 push ecx
        c.eax = c.esp;  // 005D42B8 mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 005D42BA mov [esp+0x48], esp
        W32(c.eax, c.esi);  // 005D42BE mov [eax], esi
        CallAt(c, 0x001944F0, 0x005D42C5);  // 005D42C0 call 0x001944F0
        c.edi = R32(c.eax);  // 005D42C5 mov edi, [eax]
        c.eax = c.esp;  // 005D42C7 mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 005D42C9 mov [esp+0x48], esp
        W32(c.eax, c.esi);  // 005D42CD mov [eax], esi
        CallAt(c, 0x0012D8B0, 0x005D42D4);  // 005D42CF call 0x0012D8B0
        c.eax = R32(c.eax);  // 005D42D4 mov eax, [eax]
        c.xmm[0].f[0] = float(int32_t(c.edi));  // 005D42D6 cvtsi2ss xmm0, edi
        W32(c.esp, c.xmm[0].u[0]);  // 005D42DA movss [esp], xmm0
        Push(c, c.eax);  // 005D42DF push eax
        CallAt(c, R32(0x9225A4u), 0x005D42E6);  // 005D42E0 call [0x009225A4]
        c.esp = c.esp + 0x8u;  // 005D42E6 add esp, 0x08
    }
    Push(c, 0x83208Cu);  // 005D42E9 push 0x83208C
    c.ecx = c.esp + 0x48u;  // 005D42EE lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x005D42F7);  // 005D42F2 call 0x0011EB50
    Push(c, c.ecx);  // 005D42F7 push ecx
    c.eax = c.esp;  // 005D42F8 mov eax, esp
    W32(c.esp + 0x40u, 0x2u);  // 005D42FA mov dword ptr [esp+0x40], 0x02
    W32(c.esp + 0x1Cu, c.esp);  // 005D4302 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 005D4306 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D430D);  // 005D4308 call 0x0012D8B0
    c.eax = R32(c.eax);  // 005D430D mov eax, [eax]
    c.edx = c.esp + 0x48u;  // 005D430F lea edx, [esp+0x48]
    Push(c, c.edx);  // 005D4313 push edx
    Push(c, c.eax);  // 005D4314 push eax
    CallAt(c, R32(0x922598u), 0x005D431B);  // 005D4315 call [0x00922598]
    c.esp = c.esp + 0xCu;  // 005D431B add esp, 0x0C
    c.ecx = c.esp + 0x44u;  // 005D431E lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.ebx);  // 005D4322 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x005D432B);  // 005D4326 call 0x0011D640
    Push(c, c.ecx);  // 005D432B push ecx
    c.eax = c.esp;  // 005D432C mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D432E mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D4332 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D4339);  // 005D4334 call 0x0012D8B0
    c.ecx = R32(0x921EBCu);  // 005D4339 mov ecx, [0x00921EBC]
    c.ecx = R32(c.ecx + 0x7F8u);  // 005D433F mov ecx, [ecx+0x7F8]
    c.eax = R32(c.eax);  // 005D4345 mov eax, [eax]
    Push(c, c.ecx);  // 005D4347 push ecx
    Push(c, c.eax);  // 005D4348 push eax
    CallAt(c, R32(0x922590u), 0x005D434F);  // 005D4349 call [0x00922590]
    c.esp = c.esp + 0x8u;  // 005D434F add esp, 0x08
    c.eax = c.esp;  // 005D4352 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D4354 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D4358 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D435F);  // 005D435A call 0x0012D8B0
    c.eax = R32(c.eax);  // 005D435F mov eax, [eax]
    Push(c, c.eax);  // 005D4361 push eax
    CallAt(c, R32(0x9225A0u), 0x005D4368);  // 005D4362 call [0x009225A0]
    c.esp = c.esp + 0x4u;  // 005D4368 add esp, 0x04
    c.eax = c.esp;  // 005D436B mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D436D mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D4371 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D4378);  // 005D4373 call 0x0012D8B0
    c.eax = R32(c.eax);  // 005D4378 mov eax, [eax]
    Push(c, 0x78DA62F2u);  // 005D437A push 0x78DA62F2
    Push(c, c.eax);  // 005D437F push eax
    CallAt(c, R32(0x922584u), 0x005D4386);  // 005D4380 call [0x00922584]
    c.esp = c.esp + 0xCu;  // 005D4386 add esp, 0x0C
    Push(c, 0x80B56Cu);  // 005D4389 push 0x80B56C
    c.ecx = c.esp + 0x48u;  // 005D438E lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x005D4397);  // 005D4392 call 0x0011EB50
    c.edx = c.esp + 0x44u;  // 005D4397 lea edx, [esp+0x44]
    Push(c, c.edx);  // 005D439B push edx
    W32(c.esp + 0x40u, 0x3u);  // 005D439C mov dword ptr [esp+0x40], 0x03
    CallAt(c, R32(0x922494u), 0x005D43AA);  // 005D43A4 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 005D43AA add esp, 0x04
    c.ecx = c.esp + 0x44u;  // 005D43AD lea ecx, [esp+0x44]
    c.edi = c.eax;  // 005D43B1 mov edi, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 005D43B3 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x005D43BC);  // 005D43B7 call 0x0011D640
    Push(c, 0x7F77E8u);  // 005D43BC push 0x7F77E8
    c.ecx = c.esp + 0x48u;  // 005D43C1 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x005D43CA);  // 005D43C5 call 0x0011EB50
    Push(c, c.ecx);  // 005D43CA push ecx
    c.eax = c.esp;  // 005D43CB mov eax, esp
    W32(c.esp + 0x40u, 0x4u);  // 005D43CD mov dword ptr [esp+0x40], 0x04
    W32(c.esp + 0x1Cu, c.esp);  // 005D43D5 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 005D43D9 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D43E0);  // 005D43DB call 0x0012D8B0
    c.eax = R32(c.eax);  // 005D43E0 mov eax, [eax]
    Push(c, c.edi);  // 005D43E2 push edi
    c.ecx = c.esp + 0x4Cu;  // 005D43E3 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005D43E7 push ecx
    Push(c, c.eax);  // 005D43E8 push eax
    CallAt(c, R32(0x922548u), 0x005D43EF);  // 005D43E9 call [0x00922548]
    c.esp = c.esp + 0x10u;  // 005D43EF add esp, 0x10
    c.ecx = c.esp + 0x44u;  // 005D43F2 lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.ebx);  // 005D43F6 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x005D43FF);  // 005D43FA call 0x0011D640
    Push(c, 0x7F77F4u);  // 005D43FF push 0x7F77F4
    c.ecx = c.esp + 0x48u;  // 005D4404 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x005D440D);  // 005D4408 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005D440D xorps xmm0, xmm0
    Push(c, c.ecx);  // 005D4410 push ecx
    c.eax = c.esp;  // 005D4411 mov eax, esp
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005D4413 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005D4419 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005D441F movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005D4425 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005D442B movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005D4431 movss [esp+0x34], xmm0
    W32(c.esp + 0x40u, 0x5u);  // 005D4437 mov dword ptr [esp+0x40], 0x05
    W32(c.esp + 0x1Cu, c.esp);  // 005D443F mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 005D4443 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D444A);  // 005D4445 call 0x0012D8B0
    c.eax = R32(c.eax);  // 005D444A mov eax, [eax]
    Push(c, 0x0u);  // 005D444C push 0x00
    c.edx = c.esp + 0x24u;  // 005D444E lea edx, [esp+0x24]
    Push(c, c.edx);  // 005D4452 push edx
    c.ecx = c.esp + 0x34u;  // 005D4453 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005D4457 push ecx
    c.edx = c.esp + 0x54u;  // 005D4458 lea edx, [esp+0x54]
    Push(c, c.edx);  // 005D445C push edx
    Push(c, c.esi);  // 005D445D push esi
    Push(c, c.eax);  // 005D445E push eax
    CallAt(c, R32(0x9224F4u), 0x005D4465);  // 005D445F call [0x009224F4]
    c.esp = c.esp + 0x1Cu;  // 005D4465 add esp, 0x1C
    c.ecx = c.esp + 0x44u;  // 005D4468 lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.ebx);  // 005D446C mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x005D4475);  // 005D4470 call 0x0011D640
    c.eax = c.esp + 0x28u;  // 005D4475 lea eax, [esp+0x28]
    Push(c, c.esi);  // 005D4479 push esi
    Push(c, c.eax);  // 005D447A push eax
    CallAt(c, R32(0x922BA0u), 0x005D4481);  // 005D447B call [0x00922BA0]
    c.edi = R32(c.eax);  // 005D4481 mov edi, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 005D4483 mov ebp, [eax+0x04]
    c.ebx = R32(c.eax + 0x8u);  // 005D4486 mov ebx, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 005D4489 add esp, 0x04
    c.eax = c.esp;  // 005D448C mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D448E mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D4492 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D4499);  // 005D4494 call 0x0012D8B0
    c.edx = R32(c.eax);  // 005D4499 mov edx, [eax]
    c.esp = c.esp - 0x8u;  // 005D449B sub esp, 0x08
    c.ecx = c.esp;  // 005D449E mov ecx, esp
    W32(c.ecx, c.edi);  // 005D44A0 mov [ecx], edi
    W32(c.ecx + 0x4u, c.ebp);  // 005D44A2 mov [ecx+0x04], ebp
    Push(c, c.edx);  // 005D44A5 push edx
    W32(c.ecx + 0x8u, c.ebx);  // 005D44A6 mov [ecx+0x08], ebx
    CallAt(c, R32(0x922BA4u), 0x005D44AF);  // 005D44A9 call [0x00922BA4]
    c.esp = c.esp + 0xCu;  // 005D44AF add esp, 0x0C
    c.eax = c.esp;  // 005D44B2 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D44B4 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D44B8 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D44BF);  // 005D44BA call 0x0012D8B0
    c.edi = R32(c.eax);  // 005D44BF mov edi, [eax]
    Push(c, 0x10u);  // 005D44C1 push 0x10
    CallAt(c, R32(0x922928u), 0x005D44C9);  // 005D44C3 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005D44C9 add esp, 0x08
    if (c.eax != 0) {  // 005D44CE jz 0x005D44E5
        W32(c.eax, 0x7F4A28u);  // 005D44D0 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5C6580u);  // 005D44D6 mov dword ptr [eax+0x04], 0x5C6580
        W32(c.eax + 0x8u, c.edi);  // 005D44DD mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005D44E0 mov [eax+0x0C], esi
        goto loc_005D44E7;  // 005D44E3 jmp 0x005D44E7
    }
    c.eax = 0u;  // 005D44E5 xor eax, eax
loc_005D44E7:
    Push(c, 0x0u);  // 005D44E7 push 0x00
    Push(c, c.eax);  // 005D44E9 push eax
    Push(c, c.edi);  // 005D44EA push edi
    Push(c, 0x0u);  // 005D44EB push 0x00
    Push(c, 0x0u);  // 005D44ED push 0x00
    Push(c, 0x0u);  // 005D44EF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D44F7);  // 005D44F1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005D44F7 add esp, 0x18
    c.eax = 0x6730AE8u;  // 005D44FA mov eax, 0x6730AE8
    Push(c, c.eax);  // 005D44FF push eax
    Push(c, c.ecx);  // 005D4500 push ecx
    c.eax = c.esp;  // 005D4501 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 005D4503 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 005D4507 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005D450E);  // 005D4509 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 005D450E add esp, 0x04
    c.eax = c.esp;  // 005D4511 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D4513 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D4517 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D451E);  // 005D4519 call 0x0012D8B0
    c.eax = R32(c.eax);  // 005D451E mov eax, [eax]
    Push(c, c.eax);  // 005D4520 push eax
    CallAt(c, R32(0x922540u), 0x005D4527);  // 005D4521 call [0x00922540]
    c.ecx = R32(c.esp + 0x3Cu);  // 005D4527 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 005D452B add esp, 0x08
    c.edi = Pop(c);  // 005D452E pop edi
    c.esi = Pop(c);  // 005D452F pop esi
    c.ebp = Pop(c);  // 005D4530 pop ebp
    W32(c.fs_base, c.ecx);  // 005D4531 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D4538 pop ebx
    c.esp = c.esp + 0x30u;  // 005D4539 add esp, 0x30
    return Ret(c);  // 005D453C ret
}

// BroLvl_gela_BuildingTriggers (005D4540): calls Scr_Wait, the script interface's GScr_GetEntArray ("bldg1_up"), the script interface's GScr_GetEntArray ("bldg1_up_trigger"), BroScr_TriggerOff, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetEntArray ("bldg1_down"), the script interface's GScr_GetEntArray ("bldg1_down_trigger"), BroScr_TriggerOff, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetEntArray ("bldg2_down"), the script interface's GScr_GetEntArray ("bldg2_down_trigger"), BroScr_TriggerOff, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetEntArray ("bldg2_down2"), the script interface's GScr_GetEntArray ("bldg2_down_trigger2"), BroScr_TriggerOff, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetEntArray ("bldg1_down2"), the script interface's GScr_GetEntArray ("bldg1_down2_trigger"), BroScr_TriggerOff, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetEntArray ("bldg_clm"), the script interface's GScr_GetEntArray ("bldg_clm_trigger"), BroScr_TriggerOff, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_gela_BuildingTriggers(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005D4540 push 0xFFFFFFFF
    Push(c, 0x350829u);  // 005D4542 push 0x350829
    c.eax = R32(c.fs_base);  // 005D4547 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D454D push eax
    W32(c.fs_base, c.esp);  // 005D454E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005D4555 push ecx
    Push(c, c.ebx);  // 005D4556 push ebx
    Push(c, c.ebp);  // 005D4557 push ebp
    Push(c, c.esi);  // 005D4558 push esi
    Push(c, c.edi);  // 005D4559 push edi
    Push(c, 0x40A00000u);  // 005D455A push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005D4564);  // 005D455F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005D4564 add esp, 0x04
    Push(c, 0x80B634u);  // 005D4567 push 0x80B634
    c.ecx = c.esp + 0x14u;  // 005D456C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D4575);  // 005D4570 call 0x0011EB50
    Push(c, 0x0u);  // 005D4575 push 0x00
    Push(c, 0x0u);  // 005D4577 push 0x00
    Push(c, 0x0u);  // 005D4579 push 0x00
    c.eax = c.esp + 0x1Cu;  // 005D457B lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D457F push 0xD786B4C
    Push(c, c.eax);  // 005D4584 push eax
    W32(c.esp + 0x30u, 0x0u);  // 005D4585 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x005D4593);  // 005D458D call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005D4593 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005D4596 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D4599 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005D459D mov ebx, eax
    W32(c.esp + 0x1Cu, c.esi);  // 005D459F mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005D45A8);  // 005D45A3 call 0x0011D640
    Push(c, 0x80B620u);  // 005D45A8 push 0x80B620
    c.ecx = c.esp + 0x14u;  // 005D45AD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D45B6);  // 005D45B1 call 0x0011EB50
    Push(c, 0x0u);  // 005D45B6 push 0x00
    Push(c, 0x0u);  // 005D45B8 push 0x00
    Push(c, 0x0u);  // 005D45BA push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005D45BC lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D45C0 push 0xD786B4C
    Push(c, c.ecx);  // 005D45C5 push ecx
    W32(c.esp + 0x30u, 0x1u);  // 005D45C6 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221C4u), 0x005D45D4);  // 005D45CE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D45D4 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D45D7 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005D45DB mov edi, eax
    W32(c.esp + 0x1Cu, c.esi);  // 005D45DD mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005D45E6);  // 005D45E1 call 0x0011D640
    Push(c, c.ecx);  // 005D45E6 push ecx
    c.eax = c.esp;  // 005D45E7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D45E9 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005D45ED mov [eax], edi
    CallAt(c, 0x0019B830, 0x005D45F4);  // 005D45EF call 0x0019B830
    Push(c, 0x10u);  // 005D45F4 push 0x10
    CallAt(c, R32(0x922928u), 0x005D45FC);  // 005D45F6 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005D45FC add esp, 0x08
    ua = c.eax;
    c.ebp = 0x5C6870u;  // 005D4601 mov ebp, 0x5C6870
    if (ua != 0) {  // 005D4606 jz 0x005D4619
        W32(c.eax, 0x7F4A28u);  // 005D4608 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.ebp);  // 005D460E mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 005D4611 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 005D4614 mov [eax+0x0C], ebx
        goto loc_005D461B;  // 005D4617 jmp 0x005D461B
    }
    c.eax = 0u;  // 005D4619 xor eax, eax
loc_005D461B:
    Push(c, 0x0u);  // 005D461B push 0x00
    Push(c, c.eax);  // 005D461D push eax
    Push(c, c.edi);  // 005D461E push edi
    Push(c, 0x0u);  // 005D461F push 0x00
    Push(c, 0x0u);  // 005D4621 push 0x00
    Push(c, 0x0u);  // 005D4623 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D462B);  // 005D4625 call [0x0092216C]
    Push(c, 0x40A00000u);  // 005D462B push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005D4635);  // 005D4630 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 005D4635 add esp, 0x1C
    Push(c, 0x80B614u);  // 005D4638 push 0x80B614
    c.ecx = c.esp + 0x14u;  // 005D463D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D4646);  // 005D4641 call 0x0011EB50
    Push(c, 0x0u);  // 005D4646 push 0x00
    Push(c, 0x0u);  // 005D4648 push 0x00
    Push(c, 0x0u);  // 005D464A push 0x00
    c.edx = c.esp + 0x1Cu;  // 005D464C lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D4650 push 0xD786B4C
    Push(c, c.edx);  // 005D4655 push edx
    W32(c.esp + 0x30u, 0x2u);  // 005D4656 mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9221C4u), 0x005D4664);  // 005D465E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D4664 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D4667 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005D466B mov ebx, eax
    W32(c.esp + 0x1Cu, c.esi);  // 005D466D mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005D4676);  // 005D4671 call 0x0011D640
    Push(c, 0x80B600u);  // 005D4676 push 0x80B600
    c.ecx = c.esp + 0x14u;  // 005D467B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D4684);  // 005D467F call 0x0011EB50
    Push(c, 0x0u);  // 005D4684 push 0x00
    Push(c, 0x0u);  // 005D4686 push 0x00
    Push(c, 0x0u);  // 005D4688 push 0x00
    c.eax = c.esp + 0x1Cu;  // 005D468A lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D468E push 0xD786B4C
    Push(c, c.eax);  // 005D4693 push eax
    W32(c.esp + 0x30u, 0x3u);  // 005D4694 mov dword ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221C4u), 0x005D46A2);  // 005D469C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D46A2 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D46A5 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005D46A9 mov edi, eax
    W32(c.esp + 0x1Cu, c.esi);  // 005D46AB mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005D46B4);  // 005D46AF call 0x0011D640
    Push(c, c.ecx);  // 005D46B4 push ecx
    c.eax = c.esp;  // 005D46B5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D46B7 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005D46BB mov [eax], edi
    CallAt(c, 0x0019B830, 0x005D46C2);  // 005D46BD call 0x0019B830
    Push(c, 0x10u);  // 005D46C2 push 0x10
    CallAt(c, R32(0x922928u), 0x005D46CA);  // 005D46C4 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005D46CA add esp, 0x08
    if (c.eax != 0) {  // 005D46CF jz 0x005D46E2
        W32(c.eax, 0x7F4A28u);  // 005D46D1 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.ebp);  // 005D46D7 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 005D46DA mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 005D46DD mov [eax+0x0C], ebx
        goto loc_005D46E4;  // 005D46E0 jmp 0x005D46E4
    }
    c.eax = 0u;  // 005D46E2 xor eax, eax
loc_005D46E4:
    Push(c, 0x0u);  // 005D46E4 push 0x00
    Push(c, c.eax);  // 005D46E6 push eax
    Push(c, c.edi);  // 005D46E7 push edi
    Push(c, 0x0u);  // 005D46E8 push 0x00
    Push(c, 0x0u);  // 005D46EA push 0x00
    Push(c, 0x0u);  // 005D46EC push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D46F4);  // 005D46EE call [0x0092216C]
    Push(c, 0x40A00000u);  // 005D46F4 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005D46FE);  // 005D46F9 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 005D46FE add esp, 0x1C
    Push(c, 0x80B5F4u);  // 005D4701 push 0x80B5F4
    c.ecx = c.esp + 0x14u;  // 005D4706 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D470F);  // 005D470A call 0x0011EB50
    Push(c, 0x0u);  // 005D470F push 0x00
    Push(c, 0x0u);  // 005D4711 push 0x00
    Push(c, 0x0u);  // 005D4713 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005D4715 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D4719 push 0xD786B4C
    Push(c, c.ecx);  // 005D471E push ecx
    W32(c.esp + 0x30u, 0x4u);  // 005D471F mov dword ptr [esp+0x30], 0x04
    CallAt(c, R32(0x9221C4u), 0x005D472D);  // 005D4727 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D472D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D4730 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005D4734 mov ebx, eax
    W32(c.esp + 0x1Cu, c.esi);  // 005D4736 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005D473F);  // 005D473A call 0x0011D640
    Push(c, 0x80B5E0u);  // 005D473F push 0x80B5E0
    c.ecx = c.esp + 0x14u;  // 005D4744 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D474D);  // 005D4748 call 0x0011EB50
    Push(c, 0x0u);  // 005D474D push 0x00
    Push(c, 0x0u);  // 005D474F push 0x00
    Push(c, 0x0u);  // 005D4751 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005D4753 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D4757 push 0xD786B4C
    Push(c, c.edx);  // 005D475C push edx
    W32(c.esp + 0x30u, 0x5u);  // 005D475D mov dword ptr [esp+0x30], 0x05
    CallAt(c, R32(0x9221C4u), 0x005D476B);  // 005D4765 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D476B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D476E lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005D4772 mov edi, eax
    W32(c.esp + 0x1Cu, c.esi);  // 005D4774 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005D477D);  // 005D4778 call 0x0011D640
    Push(c, c.ecx);  // 005D477D push ecx
    c.eax = c.esp;  // 005D477E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D4780 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005D4784 mov [eax], edi
    CallAt(c, 0x0019B830, 0x005D478B);  // 005D4786 call 0x0019B830
    Push(c, 0x10u);  // 005D478B push 0x10
    CallAt(c, R32(0x922928u), 0x005D4793);  // 005D478D call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005D4793 add esp, 0x08
    if (c.eax != 0) {  // 005D4798 jz 0x005D47AB
        W32(c.eax, 0x7F4A28u);  // 005D479A mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.ebp);  // 005D47A0 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 005D47A3 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 005D47A6 mov [eax+0x0C], ebx
        goto loc_005D47AD;  // 005D47A9 jmp 0x005D47AD
    }
    c.eax = 0u;  // 005D47AB xor eax, eax
loc_005D47AD:
    Push(c, 0x0u);  // 005D47AD push 0x00
    Push(c, c.eax);  // 005D47AF push eax
    Push(c, c.edi);  // 005D47B0 push edi
    Push(c, 0x0u);  // 005D47B1 push 0x00
    Push(c, 0x0u);  // 005D47B3 push 0x00
    Push(c, 0x0u);  // 005D47B5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D47BD);  // 005D47B7 call [0x0092216C]
    Push(c, 0x40A00000u);  // 005D47BD push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005D47C7);  // 005D47C2 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 005D47C7 add esp, 0x1C
    Push(c, 0x80B5D4u);  // 005D47CA push 0x80B5D4
    c.ecx = c.esp + 0x14u;  // 005D47CF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D47D8);  // 005D47D3 call 0x0011EB50
    Push(c, 0x0u);  // 005D47D8 push 0x00
    Push(c, 0x0u);  // 005D47DA push 0x00
    Push(c, 0x0u);  // 005D47DC push 0x00
    c.eax = c.esp + 0x1Cu;  // 005D47DE lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D47E2 push 0xD786B4C
    Push(c, c.eax);  // 005D47E7 push eax
    W32(c.esp + 0x30u, 0x6u);  // 005D47E8 mov dword ptr [esp+0x30], 0x06
    CallAt(c, R32(0x9221C4u), 0x005D47F6);  // 005D47F0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D47F6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D47F9 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005D47FD mov ebx, eax
    W32(c.esp + 0x1Cu, c.esi);  // 005D47FF mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005D4808);  // 005D4803 call 0x0011D640
    Push(c, 0x80B5C0u);  // 005D4808 push 0x80B5C0
    c.ecx = c.esp + 0x14u;  // 005D480D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D4816);  // 005D4811 call 0x0011EB50
    Push(c, 0x0u);  // 005D4816 push 0x00
    Push(c, 0x0u);  // 005D4818 push 0x00
    Push(c, 0x0u);  // 005D481A push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005D481C lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D4820 push 0xD786B4C
    Push(c, c.ecx);  // 005D4825 push ecx
    W32(c.esp + 0x30u, 0x7u);  // 005D4826 mov dword ptr [esp+0x30], 0x07
    CallAt(c, R32(0x9221C4u), 0x005D4834);  // 005D482E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D4834 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D4837 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005D483B mov edi, eax
    W32(c.esp + 0x1Cu, c.esi);  // 005D483D mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005D4846);  // 005D4841 call 0x0011D640
    Push(c, c.ecx);  // 005D4846 push ecx
    c.eax = c.esp;  // 005D4847 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D4849 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005D484D mov [eax], edi
    CallAt(c, 0x0019B830, 0x005D4854);  // 005D484F call 0x0019B830
    Push(c, 0x10u);  // 005D4854 push 0x10
    CallAt(c, R32(0x922928u), 0x005D485C);  // 005D4856 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005D485C add esp, 0x08
    if (c.eax != 0) {  // 005D4861 jz 0x005D4874
        W32(c.eax, 0x7F4A28u);  // 005D4863 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.ebp);  // 005D4869 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 005D486C mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 005D486F mov [eax+0x0C], ebx
        goto loc_005D4876;  // 005D4872 jmp 0x005D4876
    }
    c.eax = 0u;  // 005D4874 xor eax, eax
loc_005D4876:
    Push(c, 0x0u);  // 005D4876 push 0x00
    Push(c, c.eax);  // 005D4878 push eax
    Push(c, c.edi);  // 005D4879 push edi
    Push(c, 0x0u);  // 005D487A push 0x00
    Push(c, 0x0u);  // 005D487C push 0x00
    Push(c, 0x0u);  // 005D487E push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D4886);  // 005D4880 call [0x0092216C]
    Push(c, 0x40A00000u);  // 005D4886 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005D4890);  // 005D488B call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 005D4890 add esp, 0x1C
    Push(c, 0x80B5B4u);  // 005D4893 push 0x80B5B4
    c.ecx = c.esp + 0x14u;  // 005D4898 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D48A1);  // 005D489C call 0x0011EB50
    Push(c, 0x0u);  // 005D48A1 push 0x00
    Push(c, 0x0u);  // 005D48A3 push 0x00
    Push(c, 0x0u);  // 005D48A5 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005D48A7 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D48AB push 0xD786B4C
    Push(c, c.edx);  // 005D48B0 push edx
    W32(c.esp + 0x30u, 0x8u);  // 005D48B1 mov dword ptr [esp+0x30], 0x08
    CallAt(c, R32(0x9221C4u), 0x005D48BF);  // 005D48B9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D48BF add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D48C2 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005D48C6 mov ebx, eax
    W32(c.esp + 0x1Cu, c.esi);  // 005D48C8 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005D48D1);  // 005D48CC call 0x0011D640
    Push(c, 0x80B5A0u);  // 005D48D1 push 0x80B5A0
    c.ecx = c.esp + 0x14u;  // 005D48D6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D48DF);  // 005D48DA call 0x0011EB50
    Push(c, 0x0u);  // 005D48DF push 0x00
    Push(c, 0x0u);  // 005D48E1 push 0x00
    Push(c, 0x0u);  // 005D48E3 push 0x00
    c.eax = c.esp + 0x1Cu;  // 005D48E5 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D48E9 push 0xD786B4C
    Push(c, c.eax);  // 005D48EE push eax
    W32(c.esp + 0x30u, 0x9u);  // 005D48EF mov dword ptr [esp+0x30], 0x09
    CallAt(c, R32(0x9221C4u), 0x005D48FD);  // 005D48F7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D48FD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D4900 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005D4904 mov edi, eax
    W32(c.esp + 0x1Cu, c.esi);  // 005D4906 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005D490F);  // 005D490A call 0x0011D640
    Push(c, c.ecx);  // 005D490F push ecx
    c.eax = c.esp;  // 005D4910 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D4912 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005D4916 mov [eax], edi
    CallAt(c, 0x0019B830, 0x005D491D);  // 005D4918 call 0x0019B830
    Push(c, 0x10u);  // 005D491D push 0x10
    CallAt(c, R32(0x922928u), 0x005D4925);  // 005D491F call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005D4925 add esp, 0x08
    if (c.eax != 0) {  // 005D492A jz 0x005D493D
        W32(c.eax, 0x7F4A28u);  // 005D492C mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.ebp);  // 005D4932 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 005D4935 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 005D4938 mov [eax+0x0C], ebx
        goto loc_005D493F;  // 005D493B jmp 0x005D493F
    }
    c.eax = 0u;  // 005D493D xor eax, eax
loc_005D493F:
    Push(c, 0x0u);  // 005D493F push 0x00
    Push(c, c.eax);  // 005D4941 push eax
    Push(c, c.edi);  // 005D4942 push edi
    Push(c, 0x0u);  // 005D4943 push 0x00
    Push(c, 0x0u);  // 005D4945 push 0x00
    Push(c, 0x0u);  // 005D4947 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D494F);  // 005D4949 call [0x0092216C]
    Push(c, 0x40A00000u);  // 005D494F push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005D4959);  // 005D4954 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 005D4959 add esp, 0x1C
    Push(c, 0x80B594u);  // 005D495C push 0x80B594
    c.ecx = c.esp + 0x14u;  // 005D4961 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D496A);  // 005D4965 call 0x0011EB50
    Push(c, 0x0u);  // 005D496A push 0x00
    Push(c, 0x0u);  // 005D496C push 0x00
    Push(c, 0x0u);  // 005D496E push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005D4970 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D4974 push 0xD786B4C
    Push(c, c.ecx);  // 005D4979 push ecx
    W32(c.esp + 0x30u, 0xAu);  // 005D497A mov dword ptr [esp+0x30], 0x0A
    CallAt(c, R32(0x9221C4u), 0x005D4988);  // 005D4982 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D4988 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D498B lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005D498F mov ebx, eax
    W32(c.esp + 0x1Cu, c.esi);  // 005D4991 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005D499A);  // 005D4995 call 0x0011D640
    Push(c, 0x80B580u);  // 005D499A push 0x80B580
    c.ecx = c.esp + 0x14u;  // 005D499F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D49A8);  // 005D49A3 call 0x0011EB50
    Push(c, 0x0u);  // 005D49A8 push 0x00
    Push(c, 0x0u);  // 005D49AA push 0x00
    Push(c, 0x0u);  // 005D49AC push 0x00
    c.edx = c.esp + 0x1Cu;  // 005D49AE lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D49B2 push 0xD786B4C
    Push(c, c.edx);  // 005D49B7 push edx
    W32(c.esp + 0x30u, 0xBu);  // 005D49B8 mov dword ptr [esp+0x30], 0x0B
    CallAt(c, R32(0x9221C4u), 0x005D49C6);  // 005D49C0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D49C6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D49C9 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005D49CD mov edi, eax
    W32(c.esp + 0x1Cu, c.esi);  // 005D49CF mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005D49D8);  // 005D49D3 call 0x0011D640
    Push(c, c.ecx);  // 005D49D8 push ecx
    c.eax = c.esp;  // 005D49D9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D49DB mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005D49DF mov [eax], edi
    CallAt(c, 0x0019B830, 0x005D49E6);  // 005D49E1 call 0x0019B830
    Push(c, 0x10u);  // 005D49E6 push 0x10
    CallAt(c, R32(0x922928u), 0x005D49EE);  // 005D49E8 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005D49EE add esp, 0x08
    if (c.eax != 0) {  // 005D49F3 jz 0x005D4A06
        W32(c.eax, 0x7F4A28u);  // 005D49F5 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.ebp);  // 005D49FB mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 005D49FE mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 005D4A01 mov [eax+0x0C], ebx
        goto loc_005D4A08;  // 005D4A04 jmp 0x005D4A08
    }
    c.eax = 0u;  // 005D4A06 xor eax, eax
loc_005D4A08:
    Push(c, 0x0u);  // 005D4A08 push 0x00
    Push(c, c.eax);  // 005D4A0A push eax
    Push(c, c.edi);  // 005D4A0B push edi
    Push(c, 0x0u);  // 005D4A0C push 0x00
    Push(c, 0x0u);  // 005D4A0E push 0x00
    Push(c, 0x0u);  // 005D4A10 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D4A18);  // 005D4A12 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 005D4A18 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 005D4A1C add esp, 0x18
    c.edi = Pop(c);  // 005D4A1F pop edi
    c.esi = Pop(c);  // 005D4A20 pop esi
    c.ebp = Pop(c);  // 005D4A21 pop ebp
    W32(c.fs_base, c.ecx);  // 005D4A22 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D4A29 pop ebx
    c.esp = c.esp + 0x10u;  // 005D4A2A add esp, 0x10
    return Ret(c);  // 005D4A2D ret
}

// BroLvl_gela_Event11Searchlight (005D4A30): calls Scr_GetEntArray ("pos_event11_searchlight"), DynArray_Resize, the script interface's GScr_SetEntFlag400, BroLvl_gela_WaitTriggerOff ("trig_evnt11_start"), DynArray_Resize, the script interface's Ent_ClearFlag400, DynArray_Resize, the script interface's Ent_SetInList, DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize ("angle_offset"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize ("angle_offset1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; sets to 1 the bytes +0x4C, +0x13 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_Event11Searchlight(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D4A30 push 0xFFFFFFFF
    Push(c, 0x3508A7u);  // 005D4A32 push 0x3508A7
    c.eax = R32(c.fs_base);  // 005D4A37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D4A3D push eax
    W32(c.fs_base, c.esp);  // 005D4A3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005D4A45 sub esp, 0x24
    Push(c, c.ebx);  // 005D4A48 push ebx
    c.ebx = 0u;  // 005D4A49 xor ebx, ebx
    Push(c, c.ebp);  // 005D4A4B push ebp
    W32(c.esp + 0xCu, c.ebx);  // 005D4A4C mov [esp+0x0C], ebx
    Push(c, c.esi);  // 005D4A50 push esi
    Push(c, c.edi);  // 005D4A51 push edi
    W32(c.esp + 0x28u, c.ebx);  // 005D4A52 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 005D4A56 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 005D4A5A mov [esp+0x30], ebx
    Push(c, 0x80B654u);  // 005D4A5E push 0x80B654
    c.ecx = c.esp + 0x1Cu;  // 005D4A63 lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, c.ebx);  // 005D4A67 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x005D4A70);  // 005D4A6B call 0x0011EB50
    Push(c, c.ebx);  // 005D4A70 push ebx
    c.ecx = c.esp + 0x2Cu;  // 005D4A71 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005D4A75 push ecx
    c.eax = 0x2D36ED4Eu;  // 005D4A76 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D4A7B push eax
    c.edx = c.esp + 0x24u;  // 005D4A7C lea edx, [esp+0x24]
    Push(c, c.edx);  // 005D4A80 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D4A81 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011F5D0, 0x005D4A8B);  // 005D4A86 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D4A8B add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005D4A8E lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 005D4A92 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x005D4A9B);  // 005D4A96 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 005D4A9B mov ecx, [esp+0x30]
    c.eax = 0u;  // 005D4A9F xor eax, eax
    c.esi = 0u;  // 005D4AA1 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005D4AA5 setnle al
    if (c.eax == c.ebx) goto loc_005D4AF1;  // 005D4AAA jz 0x005D4AF1
    c.esp = c.esp;  // 005D4AAC lea esp, [esp]
loc_005D4AB0:
    if (c.esi < c.ecx) {  // 005D4AB2 jnb 0x005D4ABD
        c.eax = R32(c.esp + 0x28u);  // 005D4AB4 mov eax, [esp+0x28]
        c.eax = c.eax + c.esi * 4;  // 005D4AB8 lea eax, [eax+esi*4]
        goto loc_005D4AD5;  // 005D4ABB jmp 0x005D4AD5
    }
    c.eax = c.esi + 0x1u;  // 005D4ABD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005D4AC0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005D4AC3 push ecx
    Push(c, c.eax);  // 005D4AC4 push eax
    c.ecx = c.esp + 0x30u;  // 005D4AC5 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005D4ACE);  // 005D4AC9 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 005D4ACE mov edx, [esp+0x28]
    c.eax = c.edx + c.esi * 4;  // 005D4AD2 lea eax, [edx+esi*4]
loc_005D4AD5:
    c.eax = R32(c.eax);  // 005D4AD5 mov eax, [eax]
    Push(c, c.eax);  // 005D4AD7 push eax
    CallAt(c, R32(0x922568u), 0x005D4ADE);  // 005D4AD8 call [0x00922568]
    c.ecx = R32(c.esp + 0x34u);  // 005D4ADE mov ecx, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 005D4AE2 add esp, 0x04
    c.esi = c.esi + 1u;  // 005D4AE5 inc esi
    c.eax = 0u;  // 005D4AE6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005D4AEA setl al
    if (c.eax != c.ebx) goto loc_005D4AB0;  // 005D4AEF jnz 0x005D4AB0
loc_005D4AF1:
    Push(c, c.ecx);  // 005D4AF1 push ecx
    c.ecx = c.esp;  // 005D4AF2 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005D4AF4 mov [esp+0x28], esp
    Push(c, 0x80B640u);  // 005D4AF8 push 0x80B640
    CallAt(c, 0x0011EB50, 0x005D4B02);  // 005D4AFD call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005D4B07);  // 005D4B02 call 0x005BD600
    c.ecx = R32(c.esp + 0x34u);  // 005D4B07 mov ecx, [esp+0x34]
    c.eax = 0u;  // 005D4B0B xor eax, eax
    c.esp = c.esp + 0x4u;  // 005D4B0D add esp, 0x04
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005D4B12 setnle al
    if (c.eax == c.ebx) goto loc_005D4E26;  // 005D4B17 jz 0x005D4E26
    c.ebp = 0u;  // 005D4B1D xor ebp, ebp
    c.esi = 0x1u;  // 005D4B1F mov esi, 0x01
loc_005D4B24:
    c.edi = c.esi - 0x1u;  // 005D4B24 lea edi, [esi-0x01]
    if (c.edi < c.ecx) {  // 005D4B29 jnb 0x005D4B33
        c.eax = R32(c.esp + 0x28u);  // 005D4B2B mov eax, [esp+0x28]
        c.eax = c.eax + c.ebp;  // 005D4B2F add eax, ebp
        goto loc_005D4B48;  // 005D4B31 jmp 0x005D4B48
    }
    c.ecx = c.esi + 0x3u;  // 005D4B33 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D4B36 push ecx
    Push(c, c.esi);  // 005D4B37 push esi
    c.ecx = c.esp + 0x30u;  // 005D4B38 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005D4B41);  // 005D4B3C call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 005D4B41 mov edx, [esp+0x28]
    c.eax = c.edx + c.ebp * 1;  // 005D4B45 lea eax, [edx+ebp*1]
loc_005D4B48:
    c.eax = R32(c.eax);  // 005D4B48 mov eax, [eax]
    Push(c, c.eax);  // 005D4B4A push eax
    CallAt(c, R32(0x922564u), 0x005D4B51);  // 005D4B4B call [0x00922564]
    c.eax = R32(c.esp + 0x34u);  // 005D4B51 mov eax, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 005D4B55 add esp, 0x04
    if (c.edi < c.eax) {  // 005D4B5A jnb 0x005D4B64
        c.eax = R32(c.esp + 0x28u);  // 005D4B5C mov eax, [esp+0x28]
        c.eax = c.eax + c.ebp;  // 005D4B60 add eax, ebp
        goto loc_005D4B79;  // 005D4B62 jmp 0x005D4B79
    }
    c.ecx = c.esi + 0x3u;  // 005D4B64 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D4B67 push ecx
    Push(c, c.esi);  // 005D4B68 push esi
    c.ecx = c.esp + 0x30u;  // 005D4B69 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005D4B72);  // 005D4B6D call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 005D4B72 mov edx, [esp+0x28]
    c.eax = c.edx + c.ebp * 1;  // 005D4B76 lea eax, [edx+ebp*1]
loc_005D4B79:
    c.eax = R32(c.eax);  // 005D4B79 mov eax, [eax]
    Push(c, 0x1u);  // 005D4B7B push 0x01
    Push(c, c.eax);  // 005D4B7D push eax
    CallAt(c, R32(0x922560u), 0x005D4B84);  // 005D4B7E call [0x00922560]
    c.eax = R32(c.esp + 0x38u);  // 005D4B84 mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 005D4B88 add esp, 0x08
    if (c.edi < c.eax) {  // 005D4B8D jnb 0x005D4B98
        c.eax = R32(c.esp + 0x28u);  // 005D4B8F mov eax, [esp+0x28]
        c.ecx = c.eax + c.ebp * 1;  // 005D4B93 lea ecx, [eax+ebp*1]
        goto loc_005D4BAD;  // 005D4B96 jmp 0x005D4BAD
    }
    c.ecx = c.esi + 0x3u;  // 005D4B98 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D4B9B push ecx
    Push(c, c.esi);  // 005D4B9C push esi
    c.ecx = c.esp + 0x30u;  // 005D4B9D lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005D4BA6);  // 005D4BA1 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 005D4BA6 mov edx, [esp+0x28]
    c.ecx = c.edx + c.ebp * 1;  // 005D4BAA lea ecx, [edx+ebp*1]
loc_005D4BAD:
    c.eax = c.esp + 0x1Cu;  // 005D4BAD lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005D4BB1 push eax
    CallAt(c, 0x0011A0D0, 0x005D4BB7);  // 005D4BB2 call 0x0011A0D0
    c.edx = R32(c.esp + 0x14u);  // 005D4BB7 mov edx, [esp+0x14]
    c.ecx = R32(c.eax);  // 005D4BBB mov ecx, [eax]
    c.edx = c.edx | 0x1u;  // 005D4BBD or edx, 0x01
    ua = c.ecx; ub = c.ebx;
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 005D4BC2 mov byte ptr [esp+0x3C], 0x02
    W32(c.esp + 0x14u, c.edx);  // 005D4BC7 mov [esp+0x14], edx
    if (ua == ub) goto loc_005D4C23;  // 005D4BCB jz 0x005D4C23
    if (c.edi < R32(c.esp + 0x30u)) {  // 005D4BD1 jnb 0x005D4BDB
        c.ecx = R32(c.esp + 0x28u);  // 005D4BD3 mov ecx, [esp+0x28]
        c.ecx = c.ecx + c.ebp;  // 005D4BD7 add ecx, ebp
        goto loc_005D4BF0;  // 005D4BD9 jmp 0x005D4BF0
    }
    c.edx = c.esi + 0x3u;  // 005D4BDB lea edx, [esi+0x03]
    Push(c, c.edx);  // 005D4BDE push edx
    Push(c, c.esi);  // 005D4BDF push esi
    c.ecx = c.esp + 0x30u;  // 005D4BE0 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005D4BE9);  // 005D4BE4 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 005D4BE9 mov eax, [esp+0x28]
    c.ecx = c.eax + c.ebp * 1;  // 005D4BED lea ecx, [eax+ebp*1]
loc_005D4BF0:
    c.edx = c.esp + 0x18u;  // 005D4BF0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005D4BF4 push edx
    CallAt(c, 0x0011A0D0, 0x005D4BFA);  // 005D4BF5 call 0x0011A0D0
    c.edx = R32(c.esp + 0x14u);  // 005D4BFA mov edx, [esp+0x14]
    c.edx = c.edx | 0x2u;  // 005D4BFE or edx, 0x02
    Push(c, 0x80B240u);  // 005D4C01 push 0x80B240
    Push(c, c.eax);  // 005D4C06 push eax
    W32(c.esp + 0x44u, 0x3u);  // 005D4C07 mov dword ptr [esp+0x44], 0x03
    W32(c.esp + 0x1Cu, c.edx);  // 005D4C0F mov [esp+0x1C], edx
    CallAt(c, 0x0011D7C0, 0x005D4C18);  // 005D4C13 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005D4C18 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_005D4C23;  // 005D4C1D jz 0x005D4C23
    SetLow8(c.ebx, 0x1u);  // 005D4C1F mov bl, 0x01
    goto loc_005D4C25;  // 005D4C21 jmp 0x005D4C25
loc_005D4C23:
    SetLow8(c.ebx, 0u);  // 005D4C23 xor bl, bl
loc_005D4C25:
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x2u;
    W32(c.esp + 0x3Cu, 0x2u);  // 005D4C2A mov dword ptr [esp+0x3C], 0x02
    if ((ua & ub) != 0) {  // 005D4C32 jz 0x005D4C48
        c.eax = R32(c.esp + 0x14u);  // 005D4C34 mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFDu;  // 005D4C38 and eax, 0xFFFFFFFD
        c.ecx = c.esp + 0x18u;  // 005D4C3B lea ecx, [esp+0x18]
        W32(c.esp + 0x14u, c.eax);  // 005D4C3F mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x005D4C48);  // 005D4C43 call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x1u;
    W32(c.esp + 0x3Cu, 0x0u);  // 005D4C4D mov dword ptr [esp+0x3C], 0x00
    if ((ua & ub) != 0) {  // 005D4C55 jz 0x005D4C6B
        c.eax = R32(c.esp + 0x14u);  // 005D4C57 mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFEu;  // 005D4C5B and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x1Cu;  // 005D4C5E lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, c.eax);  // 005D4C62 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x005D4C6B);  // 005D4C66 call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_005D4CCA;  // 005D4C6D jz 0x005D4CCA
    if (c.edi < R32(c.esp + 0x30u)) {  // 005D4C73 jnb 0x005D4C7D
        c.eax = R32(c.esp + 0x28u);  // 005D4C75 mov eax, [esp+0x28]
        c.eax = c.eax + c.ebp;  // 005D4C79 add eax, ebp
        goto loc_005D4C92;  // 005D4C7B jmp 0x005D4C92
    }
    c.ecx = c.esi + 0x3u;  // 005D4C7D lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D4C80 push ecx
    Push(c, c.esi);  // 005D4C81 push esi
    c.ecx = c.esp + 0x30u;  // 005D4C82 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005D4C8B);  // 005D4C86 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 005D4C8B mov edx, [esp+0x28]
    c.eax = c.edx + c.ebp * 1;  // 005D4C8F lea eax, [edx+ebp*1]
loc_005D4C92:
    c.edi = R32(c.eax);  // 005D4C92 mov edi, [eax]
    Push(c, 0xCu);  // 005D4C94 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D4C9C);  // 005D4C96 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D4C9C add esp, 0x04
    if (c.eax != 0) {  // 005D4CA1 jz 0x005D4CB5
        W32(c.eax, 0x7F5BA0u);  // 005D4CA3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BB010u);  // 005D4CA9 mov dword ptr [eax+0x04], 0x5BB010
        W32(c.eax + 0x8u, c.edi);  // 005D4CB0 mov [eax+0x08], edi
        goto loc_005D4CB7;  // 005D4CB3 jmp 0x005D4CB7
    }
    c.eax = 0u;  // 005D4CB5 xor eax, eax
loc_005D4CB7:
    Push(c, 0x0u);  // 005D4CB7 push 0x00
    Push(c, c.eax);  // 005D4CB9 push eax
    Push(c, c.edi);  // 005D4CBA push edi
    Push(c, 0x0u);  // 005D4CBB push 0x00
    Push(c, 0x0u);  // 005D4CBD push 0x00
    Push(c, 0x0u);  // 005D4CBF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D4CC7);  // 005D4CC1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005D4CC7 add esp, 0x18
loc_005D4CCA:
    c.eax = R32(c.esp + 0x30u);  // 005D4CCA mov eax, [esp+0x30]
    c.edi = c.esi - 0x1u;  // 005D4CCE lea edi, [esi-0x01]
    if (c.edi < c.eax) {  // 005D4CD3 jnb 0x005D4CDE
        c.eax = R32(c.esp + 0x28u);  // 005D4CD5 mov eax, [esp+0x28]
        c.ecx = c.eax + c.ebp * 1;  // 005D4CD9 lea ecx, [eax+ebp*1]
        goto loc_005D4CF3;  // 005D4CDC jmp 0x005D4CF3
    }
    c.ecx = c.esi + 0x3u;  // 005D4CDE lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D4CE1 push ecx
    Push(c, c.esi);  // 005D4CE2 push esi
    c.ecx = c.esp + 0x30u;  // 005D4CE3 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005D4CEC);  // 005D4CE7 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 005D4CEC mov edx, [esp+0x28]
    c.ecx = c.edx + c.ebp * 1;  // 005D4CF0 lea ecx, [edx+ebp*1]
loc_005D4CF3:
    c.eax = c.esp + 0x24u;  // 005D4CF3 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005D4CF7 push eax
    CallAt(c, 0x0011A0D0, 0x005D4CFD);  // 005D4CF8 call 0x0011A0D0
    c.ebx = R32(c.esp + 0x14u);  // 005D4CFD mov ebx, [esp+0x14]
    c.ecx = R32(c.eax);  // 005D4D01 mov ecx, [eax]
    c.ebx = c.ebx | 0x4u;  // 005D4D03 or ebx, 0x04
    ua = c.ecx;
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 005D4D08 mov byte ptr [esp+0x3C], 0x04
    W32(c.esp + 0x14u, c.ebx);  // 005D4D0D mov [esp+0x14], ebx
    if (ua == 0) goto loc_005D4D66;  // 005D4D11 jz 0x005D4D66
    if (c.edi < R32(c.esp + 0x30u)) {  // 005D4D17 jnb 0x005D4D21
        c.ecx = R32(c.esp + 0x28u);  // 005D4D19 mov ecx, [esp+0x28]
        c.ecx = c.ecx + c.ebp;  // 005D4D1D add ecx, ebp
        goto loc_005D4D36;  // 005D4D1F jmp 0x005D4D36
    }
    c.edx = c.esi + 0x3u;  // 005D4D21 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005D4D24 push edx
    Push(c, c.esi);  // 005D4D25 push esi
    c.ecx = c.esp + 0x30u;  // 005D4D26 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005D4D2F);  // 005D4D2A call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 005D4D2F mov eax, [esp+0x28]
    c.ecx = c.eax + c.ebp * 1;  // 005D4D33 lea ecx, [eax+ebp*1]
loc_005D4D36:
    c.edx = c.esp + 0x20u;  // 005D4D36 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005D4D3A push edx
    CallAt(c, 0x0011A0D0, 0x005D4D40);  // 005D4D3B call 0x0011A0D0
    Push(c, 0x80B230u);  // 005D4D40 push 0x80B230
    c.ebx = c.ebx | 0x8u;  // 005D4D45 or ebx, 0x08
    Push(c, c.eax);  // 005D4D48 push eax
    W32(c.esp + 0x44u, 0x5u);  // 005D4D49 mov dword ptr [esp+0x44], 0x05
    W32(c.esp + 0x1Cu, c.ebx);  // 005D4D51 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x005D4D5A);  // 005D4D55 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005D4D5A add esp, 0x08
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 005D4D5F mov byte ptr [esp+0x13], 0x01
    if (ua != 0) goto loc_005D4D6B;  // 005D4D64 jnz 0x005D4D6B
loc_005D4D66:
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 005D4D66 mov byte ptr [esp+0x13], 0x00
loc_005D4D6B:
    ua = (c.ebx & 0xFF); ub = 0x8u;
    W32(c.esp + 0x3Cu, 0x4u);  // 005D4D6E mov dword ptr [esp+0x3C], 0x04
    if ((ua & ub) != 0) {  // 005D4D76 jz 0x005D4D88
        c.ebx = c.ebx & 0xFFFFFFF7u;  // 005D4D78 and ebx, 0xFFFFFFF7
        c.ecx = c.esp + 0x20u;  // 005D4D7B lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.ebx);  // 005D4D7F mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x005D4D88);  // 005D4D83 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x3Cu, 0x0u);  // 005D4D8B mov dword ptr [esp+0x3C], 0x00
    if ((ua & ub) != 0) {  // 005D4D93 jz 0x005D4DA5
        c.ebx = c.ebx & 0xFFFFFFFBu;  // 005D4D95 and ebx, 0xFFFFFFFB
        c.ecx = c.esp + 0x24u;  // 005D4D98 lea ecx, [esp+0x24]
        W32(c.esp + 0x14u, c.ebx);  // 005D4D9C mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x005D4DA5);  // 005D4DA0 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 005D4DA5 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_005D4E08;  // 005D4DAB jz 0x005D4E08
    if (c.edi < R32(c.esp + 0x30u)) {  // 005D4DB1 jnb 0x005D4DBB
        c.eax = R32(c.esp + 0x28u);  // 005D4DB3 mov eax, [esp+0x28]
        c.eax = c.eax + c.ebp;  // 005D4DB7 add eax, ebp
        goto loc_005D4DD0;  // 005D4DB9 jmp 0x005D4DD0
    }
    c.ecx = c.esi + 0x3u;  // 005D4DBB lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005D4DBE push ecx
    Push(c, c.esi);  // 005D4DBF push esi
    c.ecx = c.esp + 0x30u;  // 005D4DC0 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005D4DC9);  // 005D4DC4 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 005D4DC9 mov edx, [esp+0x28]
    c.eax = c.edx + c.ebp * 1;  // 005D4DCD lea eax, [edx+ebp*1]
loc_005D4DD0:
    c.edi = R32(c.eax);  // 005D4DD0 mov edi, [eax]
    Push(c, 0xCu);  // 005D4DD2 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D4DDA);  // 005D4DD4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D4DDA add esp, 0x04
    if (c.eax != 0) {  // 005D4DDF jz 0x005D4DF3
        W32(c.eax, 0x7F5BA0u);  // 005D4DE1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BB0F0u);  // 005D4DE7 mov dword ptr [eax+0x04], 0x5BB0F0
        W32(c.eax + 0x8u, c.edi);  // 005D4DEE mov [eax+0x08], edi
        goto loc_005D4DF5;  // 005D4DF1 jmp 0x005D4DF5
    }
    c.eax = 0u;  // 005D4DF3 xor eax, eax
loc_005D4DF5:
    Push(c, 0x0u);  // 005D4DF5 push 0x00
    Push(c, c.eax);  // 005D4DF7 push eax
    Push(c, c.edi);  // 005D4DF8 push edi
    Push(c, 0x0u);  // 005D4DF9 push 0x00
    Push(c, 0x0u);  // 005D4DFB push 0x00
    Push(c, 0x0u);  // 005D4DFD push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D4E05);  // 005D4DFF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005D4E05 add esp, 0x18
loc_005D4E08:
    c.ecx = R32(c.esp + 0x30u);  // 005D4E08 mov ecx, [esp+0x30]
    c.esi = c.esi + 1u;  // 005D4E0C inc esi
    c.edx = 0u;  // 005D4E0D xor edx, edx
    c.eax = c.esi - 0x1u;  // 005D4E0F lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 005D4E12 add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005D4E17 setl dl
    c.ebx = 0u;  // 005D4E1A xor ebx, ebx
    c.eax = c.edx;  // 005D4E1C mov eax, edx
    if (c.eax != 0) goto loc_005D4B24;  // 005D4E20 jnz 0x005D4B24
loc_005D4E26:
    c.eax = R32(c.esp + 0x28u);  // 005D4E26 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005D4E2C mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 005D4E34 jz 0x005D4E3F
        Push(c, c.eax);  // 005D4E36 push eax
        CallAt(c, 0x002F5E10, 0x005D4E3C);  // 005D4E37 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D4E3C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 005D4E3F mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 005D4E43 pop edi
    c.esi = Pop(c);  // 005D4E44 pop esi
    c.ebp = Pop(c);  // 005D4E45 pop ebp
    W32(c.fs_base, c.ecx);  // 005D4E46 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D4E4D pop ebx
    c.esp = c.esp + 0x30u;  // 005D4E4E add esp, 0x30
    return Ret(c);  // 005D4E51 ret
}

// BroLvl_gela_Event2SuppressFire (005D7E40): calls the script interface's G_CreateCodNote ("gela_e2c"), Scr_WaitTill, the script interface's Ent_PlaySoundAlias ("Gel_E02_L"), Scr_WaitTill, the script interface's Ent_PlaySoundAlias ("Gel_E02_R"), Scr_WaitTill, the script interface's GScr_StopSound (2 times), the script interface's G_StartCodNote, ScrWait_NotifyName ("fire_A_start"), the script interface's GScr_GetTagOrigin ("tag_flash", "script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames, DynArray_Resize, the script interface's Actor_SetAllowedStances, the script interface's GScr_GetEntArray ("npc_event02_suppress_target"), BroLvl_gela_Wait_5C7BB0, Scr_WaitTill, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3F4CCCCD, 0x3F000000, 0xD493D0C7, 0x1D5195F3, 0x8CEA0AB4); threads of BroLvl_gela_FireALoop, BroLvl_gela_FireBLoop, BroLvl_gela_FireCLoop; in an SEH frame, its script strings released
void BroLvl_gela_Event2SuppressFire(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D7E40 push 0xFFFFFFFF
    Push(c, 0x350C49u);  // 005D7E42 push 0x350C49
    c.eax = R32(c.fs_base);  // 005D7E47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D7E4D push eax
    W32(c.fs_base, c.esp);  // 005D7E4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005D7E55 sub esp, 0x24
    Push(c, c.ebx);  // 005D7E58 push ebx
    Push(c, c.ebp);  // 005D7E59 push ebp
    Push(c, c.esi);  // 005D7E5A push esi
    Push(c, c.edi);  // 005D7E5B push edi
    Push(c, 0x80B904u);  // 005D7E5C push 0x80B904
    c.ecx = c.esp + 0x14u;  // 005D7E61 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D7E6A);  // 005D7E65 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 005D7E6A mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x3Cu, 0x0u);  // 005D7E70 mov dword ptr [esp+0x3C], 0x00
    if (ua != 0) {  // 005D7E78 jz 0x005D7E7F
        c.eax = c.eax + 0x6u;  // 005D7E7A add eax, 0x06
        goto loc_005D7E81;  // 005D7E7D jmp 0x005D7E81
    }
    c.eax = 0u;  // 005D7E7F xor eax, eax
loc_005D7E81:
    Push(c, 0x1u);  // 005D7E81 push 0x01
    Push(c, 0x3F4CCCCDu);  // 005D7E83 push 0x3F4CCCCD
    Push(c, 0x3F000000u);  // 005D7E88 push 0x3F000000
    Push(c, 0xD493D0C7u);  // 005D7E8D push 0xD493D0C7
    Push(c, c.eax);  // 005D7E92 push eax
    CallAt(c, R32(0x922A30u), 0x005D7E99);  // 005D7E93 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 005D7E99 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D7E9C lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 005D7EA0 mov ebp, eax
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005D7EA2 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D7EAF);  // 005D7EAA call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005D7EAF mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005D7EB6 jz 0x005D7EBD
        c.ecx = c.eax + 0x4u;  // 005D7EB8 lea ecx, [eax+0x04]
        goto loc_005D7EBF;  // 005D7EBB jmp 0x005D7EBF
    }
    c.ecx = 0u;  // 005D7EBD xor ecx, ecx
loc_005D7EBF:
    c.eax = 0xD493D0C7u;  // 005D7EBF mov eax, 0xD493D0C7
    Push(c, c.eax);  // 005D7EC4 push eax
    Push(c, c.ecx);  // 005D7EC5 push ecx
    c.ecx = R32(c.ecx);  // 005D7EC6 mov ecx, [ecx]
    c.eax = c.esp;  // 005D7EC8 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D7ECA mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005D7ECE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005D7ED5);  // 005D7ED0 call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005D7ED5 mov eax, [0x00921EBC]
    c.esi = R32(c.eax + 0x840u);  // 005D7EDA mov esi, [eax+0x840]
    c.edi = R32(c.eax + 0x864u);  // 005D7EE0 mov edi, [eax+0x864]
    c.esp = c.esp + 0x8u;  // 005D7EE6 add esp, 0x08
    Push(c, 0x80B8F8u);  // 005D7EE9 push 0x80B8F8
    c.ecx = c.esp + 0x14u;  // 005D7EEE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D7EF7);  // 005D7EF2 call 0x0011EB50
    Push(c, 0x0u);  // 005D7EF7 push 0x00
    Push(c, 0x1D5195F3u);  // 005D7EF9 push 0x1D5195F3
    c.edx = c.esp + 0x18u;  // 005D7EFE lea edx, [esp+0x18]
    Push(c, c.edx);  // 005D7F02 push edx
    Push(c, c.esi);  // 005D7F03 push esi
    W32(c.esp + 0x4Cu, 0x1u);  // 005D7F04 mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221E8u), 0x005D7F12);  // 005D7F0C call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 005D7F12 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005D7F15 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005D7F19 mov ebx, eax
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005D7F1B mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D7F28);  // 005D7F23 call 0x0011D640
    c.eax = 0x1D5195F3u;  // 005D7F28 mov eax, 0x1D5195F3
    Push(c, c.eax);  // 005D7F2D push eax
    Push(c, c.ecx);  // 005D7F2E push ecx
    c.eax = c.esp;  // 005D7F2F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D7F31 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 005D7F35 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005D7F3C);  // 005D7F37 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005D7F3C add esp, 0x08
    Push(c, 0x80B8ECu);  // 005D7F3F push 0x80B8EC
    c.ecx = c.esp + 0x14u;  // 005D7F44 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D7F4D);  // 005D7F48 call 0x0011EB50
    Push(c, 0x0u);  // 005D7F4D push 0x00
    Push(c, 0x1D5195F3u);  // 005D7F4F push 0x1D5195F3
    c.eax = c.esp + 0x18u;  // 005D7F54 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005D7F58 push eax
    Push(c, c.edi);  // 005D7F59 push edi
    W32(c.esp + 0x4Cu, 0x2u);  // 005D7F5A mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221E8u), 0x005D7F68);  // 005D7F62 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 005D7F68 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005D7F6B lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005D7F6F mov esi, eax
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005D7F71 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D7F7E);  // 005D7F79 call 0x0011D640
    c.eax = 0x1D5195F3u;  // 005D7F7E mov eax, 0x1D5195F3
    Push(c, c.eax);  // 005D7F83 push eax
    Push(c, c.ecx);  // 005D7F84 push ecx
    c.eax = c.esp;  // 005D7F85 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D7F87 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 005D7F8B mov [eax], edi
    CallAt(c, 0x0011E570, 0x005D7F92);  // 005D7F8D call 0x0011E570
    Push(c, c.ebx);  // 005D7F92 push ebx
    CallAt(c, R32(0x9221ECu), 0x005D7F99);  // 005D7F93 call [0x009221EC]
    Push(c, c.esi);  // 005D7F99 push esi
    CallAt(c, R32(0x9221ECu), 0x005D7FA0);  // 005D7F9A call [0x009221EC]
    Push(c, 0x0u);  // 005D7FA0 push 0x00
    Push(c, 0xFFCD87u);  // 005D7FA2 push 0xFFCD87
    Push(c, c.ebp);  // 005D7FA7 push ebp
    CallAt(c, R32(0x922A34u), 0x005D7FAE);  // 005D7FA8 call [0x00922A34]
    c.esp = c.esp + 0x1Cu;  // 005D7FAE add esp, 0x1C
    Push(c, 0x80B8DCu);  // 005D7FB1 push 0x80B8DC
    Push(c, c.ecx);  // 005D7FB6 push ecx
    c.ecx = R32(0x921EBCu);  // 005D7FB7 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005D7FBD mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005D7FC3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D7FC5 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005D7FC9 mov [eax], edx
    CallAt(c, 0x0011E750, 0x005D7FD0);  // 005D7FCB call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005D7FD0 add esp, 0x08
    Push(c, 0x8389C0u);  // 005D7FD3 push 0x8389C0
    c.ecx = c.esp + 0x18u;  // 005D7FD8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D7FE1);  // 005D7FDC call 0x0011EB50
    c.ebx = 0x3u;  // 005D7FE1 mov ebx, 0x03
    Push(c, 0x83AB88u);  // 005D7FE6 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 005D7FEB lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.ebx);  // 005D7FEF mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x005D7FF8);  // 005D7FF3 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005D7FF8 mov eax, [0x00921EBC]
    LoadSS(c, 0, R32(0x922EB8u));  // 005D7FFD movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.eax + 0x864u);  // 005D8005 mov eax, [eax+0x864]
    c.ecx = c.esp + 0x14u;  // 005D800B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005D800F push ecx
    c.edx = c.esp + 0x20u;  // 005D8010 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005D8014 push edx
    Push(c, c.eax);  // 005D8015 push eax
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 005D8016 mov byte ptr [esp+0x48], 0x04
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005D801B movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005D8021 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005D8027 movss [esp+0x30], xmm0
    CallAt(c, R32(0x92261Cu), 0x005D8033);  // 005D802D call [0x0092261C]
    c.eax = R32(c.esp + 0x28u);  // 005D8033 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 005D8037 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 005D803B mov edx, [esp+0x30]
    W32(c.esp + 0x34u, c.eax);  // 005D803F mov [esp+0x34], eax
    Push(c, 0x0u);  // 005D8043 push 0x00
    c.eax = c.esp + 0x38u;  // 005D8045 lea eax, [esp+0x38]
    W32(c.esp + 0x3Cu, c.ecx);  // 005D8049 mov [esp+0x3C], ecx
    Push(c, c.eax);  // 005D804D push eax
    c.ecx = c.esp + 0x24u;  // 005D804E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005D8052 push ecx
    W32(c.esp + 0x48u, c.edx);  // 005D8053 mov [esp+0x48], edx
    CallAt(c, R32(0x9222F0u), 0x005D805D);  // 005D8057 call [0x009222F0]
    c.esp = c.esp + 0x18u;  // 005D805D add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005D8060 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005D8064 mov esi, eax
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 005D8066 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x005D806F);  // 005D806A call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005D806F or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 005D8072 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebp);  // 005D8076 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005D807F);  // 005D807A call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005D807F mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005D8085 mov eax, [edx+0x864]
    Push(c, c.eax);  // 005D808B push eax
    Push(c, c.esi);  // 005D808C push esi
    CallAt(c, R32(0x9224FCu), 0x005D8093);  // 005D808D call [0x009224FC]
    Push(c, 0xCu);  // 005D8093 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D809B);  // 005D8095 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005D809B add esp, 0x0C
    if (c.eax != 0) {  // 005D80A0 jz 0x005D80B4
        W32(c.eax, 0x7F5BA0u);  // 005D80A2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BEFB0u);  // 005D80A8 mov dword ptr [eax+0x04], 0x5BEFB0
        W32(c.eax + 0x8u, c.esi);  // 005D80AF mov [eax+0x08], esi
        goto loc_005D80B6;  // 005D80B2 jmp 0x005D80B6
    }
    c.eax = 0u;  // 005D80B4 xor eax, eax
loc_005D80B6:
    Push(c, 0x0u);  // 005D80B6 push 0x00
    Push(c, c.eax);  // 005D80B8 push eax
    Push(c, c.esi);  // 005D80B9 push esi
    Push(c, 0x0u);  // 005D80BA push 0x00
    Push(c, 0x0u);  // 005D80BC push 0x00
    Push(c, 0x0u);  // 005D80BE push 0x00
    CallAt(c, R32(0x922168u), 0x005D80C6);  // 005D80C0 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 005D80C6 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x005D80CF);  // 005D80C9 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 005D80D1 jz 0x005D80DD
        Push(c, 0x0u);  // 005D80D3 push 0x00
        CallAt(c, 0x0011E540, 0x005D80DA);  // 005D80D5 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 005D80DA add esp, 0x04
    }
    Push(c, 0xCu);  // 005D80DD push 0x0C
    CallAt(c, R32(0x922928u), 0x005D80E5);  // 005D80DF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D80E5 add esp, 0x04
    if (c.eax != 0) {  // 005D80EA jz 0x005D80FE
        W32(c.eax, 0x7F5BA0u);  // 005D80EC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BF090u);  // 005D80F2 mov dword ptr [eax+0x04], 0x5BF090
        W32(c.eax + 0x8u, c.esi);  // 005D80F9 mov [eax+0x08], esi
        goto loc_005D8100;  // 005D80FC jmp 0x005D8100
    }
    c.eax = 0u;  // 005D80FE xor eax, eax
loc_005D8100:
    Push(c, 0x0u);  // 005D8100 push 0x00
    Push(c, c.eax);  // 005D8102 push eax
    Push(c, c.esi);  // 005D8103 push esi
    Push(c, 0x0u);  // 005D8104 push 0x00
    Push(c, 0x0u);  // 005D8106 push 0x00
    Push(c, 0x0u);  // 005D8108 push 0x00
    CallAt(c, R32(0x922168u), 0x005D8110);  // 005D810A call [0x00922168]
    c.esp = c.esp + 0x18u;  // 005D8110 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x005D8119);  // 005D8113 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 005D811B jz 0x005D8127
        Push(c, 0x0u);  // 005D811D push 0x00
        CallAt(c, 0x0011E540, 0x005D8124);  // 005D811F call 0x0011E540
        c.esp = c.esp + 0x4u;  // 005D8124 add esp, 0x04
    }
    Push(c, 0xCu);  // 005D8127 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D812F);  // 005D8129 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D812F add esp, 0x04
    if (c.eax != 0) {  // 005D8134 jz 0x005D8148
        W32(c.eax, 0x7F5BA0u);  // 005D8136 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BF190u);  // 005D813C mov dword ptr [eax+0x04], 0x5BF190
        W32(c.eax + 0x8u, c.esi);  // 005D8143 mov [eax+0x08], esi
        goto loc_005D814A;  // 005D8146 jmp 0x005D814A
    }
    c.eax = 0u;  // 005D8148 xor eax, eax
loc_005D814A:
    Push(c, 0x0u);  // 005D814A push 0x00
    Push(c, c.eax);  // 005D814C push eax
    Push(c, c.esi);  // 005D814D push esi
    Push(c, 0x0u);  // 005D814E push 0x00
    Push(c, 0x0u);  // 005D8150 push 0x00
    Push(c, 0x0u);  // 005D8152 push 0x00
    CallAt(c, R32(0x922168u), 0x005D815A);  // 005D8154 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 005D815A add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x005D8163);  // 005D815D call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 005D8165 jz 0x005D8171
        Push(c, 0x0u);  // 005D8167 push 0x00
        CallAt(c, 0x0011E540, 0x005D816E);  // 005D8169 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 005D816E add esp, 0x04
    }
    c.ecx = R32(0x921EBCu);  // 005D8171 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005D8177 mov eax, [ecx+0x8B4]
    c.edx = 0u;  // 005D817D xor edx, edx
    c.esi = 0u;  // 005D817F xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005D8183 setnle dl
    c.eax = c.edx;  // 005D8186 mov eax, edx
    if (c.eax == 0) goto loc_005D81F0;  // 005D818A jz 0x005D81F0
    c.esp = c.esp;  // 005D818C lea esp, [esp]
loc_005D8190:
    c.eax = R32(c.ecx + 0x8B4u);  // 005D8190 mov eax, [ecx+0x8B4]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x8ACu;  // 005D8198 lea edi, [ecx+0x8AC]
    if (ua < ub) {  // 005D819E jnb 0x005D81A7
        c.eax = R32(c.edi);  // 005D81A0 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005D81A2 lea eax, [eax+esi*4]
        goto loc_005D81BB;  // 005D81A5 jmp 0x005D81BB
    }
    c.eax = c.esi + 0x1u;  // 005D81A7 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005D81AA lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005D81AD push ecx
    Push(c, c.eax);  // 005D81AE push eax
    c.ecx = c.edi;  // 005D81AF mov ecx, edi
    CallAt(c, 0x00015A90, 0x005D81B6);  // 005D81B1 call 0x00015A90
    c.edx = R32(c.edi);  // 005D81B6 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005D81B8 lea eax, [edx+esi*4]
loc_005D81BB:
    c.eax = R32(c.eax);  // 005D81BB mov eax, [eax]
    Push(c, 0x70B89A4u);  // 005D81BD push 0x70B89A4
    Push(c, 0x70B89A4u);  // 005D81C2 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 005D81C7 push 0x70B89A4
    Push(c, c.eax);  // 005D81CC push eax
    CallAt(c, R32(0x922710u), 0x005D81D3);  // 005D81CD call [0x00922710]
    c.ecx = R32(0x921EBCu);  // 005D81D3 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005D81D9 mov eax, [ecx+0x8B4]
    c.esp = c.esp + 0x10u;  // 005D81DF add esp, 0x10
    c.edx = 0u;  // 005D81E2 xor edx, edx
    c.esi = c.esi + 1u;  // 005D81E4 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005D81E7 setl dl
    c.eax = c.edx;  // 005D81EA mov eax, edx
    if (c.eax != 0) goto loc_005D8190;  // 005D81EE jnz 0x005D8190
loc_005D81F0:
    Push(c, 0x80B8C0u);  // 005D81F0 push 0x80B8C0
    c.ecx = c.esp + 0x1Cu;  // 005D81F5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005D81FE);  // 005D81F9 call 0x0011EB50
    Push(c, 0x0u);  // 005D81FE push 0x00
    Push(c, 0x0u);  // 005D8200 push 0x00
    Push(c, 0x0u);  // 005D8202 push 0x00
    c.eax = c.esp + 0x24u;  // 005D8204 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005D8208 push 0xD786B4C
    Push(c, c.eax);  // 005D820D push eax
    W32(c.esp + 0x50u, 0x5u);  // 005D820E mov dword ptr [esp+0x50], 0x05
    CallAt(c, R32(0x9221C4u), 0x005D821C);  // 005D8216 call [0x009221C4]
    c.xmm[0] = X86Xmm{};  // 005D821C xorps xmm0, xmm0
    c.esp = c.esp + 0x10u;  // 005D821F add esp, 0x10
    c.ecx = c.esp;  // 005D8222 mov ecx, esp
    W32(c.ecx, 0x0u);  // 005D8224 mov dword ptr [ecx], 0x00
    Push(c, c.ecx);  // 005D822A push ecx
    c.ecx = c.esp;  // 005D822B mov ecx, esp
    W32(c.ecx, c.xmm[0].u[0]);  // 005D822D movss [ecx], xmm0
    Push(c, c.ecx);  // 005D8231 push ecx
    c.ecx = c.esp;  // 005D8232 mov ecx, esp
    W32(c.ecx, c.eax);  // 005D8234 mov [ecx], eax
    Push(c, c.ecx);  // 005D8236 push ecx
    c.ecx = c.esp;  // 005D8237 mov ecx, esp
    W32(c.ecx, c.eax);  // 005D8239 mov [ecx], eax
    CallAt(c, 0x005C7BB0, 0x005D8240);  // 005D823B call 0x005C7BB0
    c.esp = c.esp + 0x10u;  // 005D8240 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005D8243 lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.ebp);  // 005D8247 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x005D8250);  // 005D824B call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005D8250 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005D8257 jz 0x005D825E
        c.ecx = c.eax + 0x4u;  // 005D8259 lea ecx, [eax+0x04]
        goto loc_005D8260;  // 005D825C jmp 0x005D8260
    }
    c.ecx = 0u;  // 005D825E xor ecx, ecx
loc_005D8260:
    c.eax = 0xFFCD87u;  // 005D8260 mov eax, 0xFFCD87
    Push(c, c.eax);  // 005D8265 push eax
    Push(c, c.ecx);  // 005D8266 push ecx
    c.ecx = R32(c.ecx);  // 005D8267 mov ecx, [ecx]
    c.eax = c.esp;  // 005D8269 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D826B mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005D826F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005D8276);  // 005D8271 call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005D8276 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005D827B add esp, 0x08
    if (c.eax != 0) {  // 005D8280 jz 0x005D8287
        c.eax = c.eax + 0x4u;  // 005D8282 add eax, 0x04
        goto loc_005D8289;  // 005D8285 jmp 0x005D8289
    }
    c.eax = 0u;  // 005D8287 xor eax, eax
loc_005D8289:
    c.edx = R32(c.eax);  // 005D8289 mov edx, [eax]
    Push(c, 0x8CEA0AB4u);  // 005D828B push 0x8CEA0AB4
    Push(c, c.edx);  // 005D8290 push edx
    CallAt(c, R32(0x9221A4u), 0x005D8297);  // 005D8291 call [0x009221A4]
    c.ecx = R32(c.esp + 0x3Cu);  // 005D8297 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 005D829B add esp, 0x08
    c.edi = Pop(c);  // 005D829E pop edi
    c.esi = Pop(c);  // 005D829F pop esi
    c.ebp = Pop(c);  // 005D82A0 pop ebp
    W32(c.fs_base, c.ecx);  // 005D82A1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D82A8 pop ebx
    c.esp = c.esp + 0x30u;  // 005D82A9 add esp, 0x30
    return Ret(c);  // 005D82AC ret
}

// BroLvl_gela_Event8TankBlown (005E51F0): calls BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_dyn_vehicles2"), the script interface's GScr_SpawnVehicle ("m1340", "event8_tank_blown", "v_m13"), Scr_StartThread_ent_str_PROLOGUE ("no_turret"), the script interface's ScrEnt_SetHealth, the script interface's GScr_GetVehicleNode ("targetname", "event8_tank_blown1"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, Scr_GetEntArray ("event8_ital2_targets1"), PtrVector_Assign_PROLOGUE_45C270, BroLvl_gela_AddToKeyArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("event11_tank_blown1_look_at"), BroScr_TriggerOff, the script interface's ScrEnt_GetOrigin, the script interface's Ent_GetCenter, the script interface's Scr_Distance, Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's Ent_GetCenter, the script interface's Scr_Distance, BroScr_TriggerOn, Scr_WaitTill, the script interface's ScrEnt_SetHealth, Scr_WaitFrames, the script interface's GScr_PlaySound ("artillery_generic"), Scr_WaitFrames, the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_DoDamage, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_WaitTill, the script interface's GScr_Delete, Scr_Free; sets to 1 the bytes +0x64, +0x60 of an object it holds (the level object for a notify); threads of BroScr_TankGunHull_5; in an SEH frame, its script strings released
void BroLvl_gela_Event8TankBlown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 005E51F0 push 0xFFFFFFFF
    Push(c, 0x3517F8u);  // 005E51F2 push 0x3517F8
    c.eax = R32(c.fs_base);  // 005E51F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E51FD push eax
    W32(c.fs_base, c.esp);  // 005E51FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 005E5205 sub esp, 0x4C
    Push(c, c.ebx);  // 005E5208 push ebx
    Push(c, c.esi);  // 005E5209 push esi
    Push(c, c.edi);  // 005E520A push edi
    Push(c, c.ecx);  // 005E520B push ecx
    c.ecx = c.esp;  // 005E520C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E520E mov [esp+0x1C], esp
    Push(c, 0x808F34u);  // 005E5212 push 0x808F34
    CallAt(c, 0x0011EB50, 0x005E521C);  // 005E5217 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005E5221);  // 005E521C call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005E5221 add esp, 0x04
    Push(c, 0x7FECD8u);  // 005E5224 push 0x7FECD8
    c.ecx = c.esp + 0x18u;  // 005E5229 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 005E522D mov esi, eax
    CallAt(c, 0x0011EB50, 0x005E5234);  // 005E522F call 0x0011EB50
    c.ebx = 0u;  // 005E5234 xor ebx, ebx
    Push(c, 0x80CA28u);  // 005E5236 push 0x80CA28
    c.ecx = c.esp + 0x14u;  // 005E523B lea ecx, [esp+0x14]
    W32(c.esp + 0x64u, c.ebx);  // 005E523F mov [esp+0x64], ebx
    CallAt(c, 0x0011EB50, 0x005E5248);  // 005E5243 call 0x0011EB50
    Push(c, 0x7FECC0u);  // 005E5248 push 0x7FECC0
    c.ecx = c.esp + 0x10u;  // 005E524D lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 005E5251 mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011EB50, 0x005E525B);  // 005E5256 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005E525B xorps xmm0, xmm0
    Push(c, c.esi);  // 005E525E push esi
    c.eax = c.esp + 0x38u;  // 005E525F lea eax, [esp+0x38]
    Push(c, c.eax);  // 005E5263 push eax
    c.ecx = c.esp + 0x30u;  // 005E5264 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005E5268 push ecx
    c.edx = c.esp + 0x20u;  // 005E5269 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005E526D push edx
    c.eax = c.esp + 0x20u;  // 005E526E lea eax, [esp+0x20]
    Push(c, c.eax);  // 005E5272 push eax
    c.ecx = c.esp + 0x20u;  // 005E5273 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005E5277 push ecx
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 005E5278 mov byte ptr [esp+0x78], 0x02
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005E527D movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005E5283 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005E5289 movss [esp+0x54], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005E528F movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005E5295 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005E529B movss [esp+0x48], xmm0
    CallAt(c, R32(0x9222FCu), 0x005E52A7);  // 005E52A1 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 005E52A7 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 005E52AA lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005E52AE mov esi, eax
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 005E52B0 mov byte ptr [esp+0x60], 0x01
    CallAt(c, 0x0011D640, 0x005E52BA);  // 005E52B5 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005E52BA lea ecx, [esp+0x10]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 005E52BE mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x005E52C7);  // 005E52C2 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005E52C7 lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 005E52CB mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005E52D8);  // 005E52D3 call 0x0011D640
    Push(c, 0x7F7820u);  // 005E52D8 push 0x7F7820
    c.ecx = c.esp + 0x18u;  // 005E52DD lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E52E6);  // 005E52E1 call 0x0011EB50
    Push(c, c.eax);  // 005E52E6 push eax
    Push(c, c.ecx);  // 005E52E7 push ecx
    c.eax = c.esp;  // 005E52E8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005E52EA mov [esp+0x18], esp
    Push(c, 0x168350u);  // 005E52EE push 0x168350
    Push(c, c.ebx);  // 005E52F3 push ebx
    Push(c, c.ebx);  // 005E52F4 push ebx
    Push(c, c.ebx);  // 005E52F5 push ebx
    Push(c, c.ebx);  // 005E52F6 push ebx
    W32(c.esp + 0x7Cu, 0x3u);  // 005E52F7 mov dword ptr [esp+0x7C], 0x03
    W32(c.eax, c.esi);  // 005E52FF mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x005E5306);  // 005E5301 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005E5306 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 005E5309 lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 005E530D mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005E531A);  // 005E5315 call 0x0011D640
    Push(c, 0xBB8u);  // 005E531A push 0xBB8
    Push(c, c.esi);  // 005E531F push esi
    CallAt(c, R32(0x922B94u), 0x005E5326);  // 005E5320 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 005E5326 add esp, 0x08
    W32(c.esp + 0x40u, c.ebx);  // 005E5329 mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 005E532D mov [esp+0x44], ebx
    W32(c.esp + 0x48u, c.ebx);  // 005E5331 mov [esp+0x48], ebx
    Push(c, 0x82DDA8u);  // 005E5335 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 005E533A lea ecx, [esp+0x14]
    W32(c.esp + 0x64u, 0x4u);  // 005E533E mov dword ptr [esp+0x64], 0x04
    CallAt(c, 0x0011EB50, 0x005E534B);  // 005E5346 call 0x0011EB50
    Push(c, 0x80CA14u);  // 005E534B push 0x80CA14
    c.ecx = c.esp + 0x18u;  // 005E5350 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 005E5354 mov byte ptr [esp+0x64], 0x05
    CallAt(c, 0x0011EB50, 0x005E535E);  // 005E5359 call 0x0011EB50
    Push(c, c.ebx);  // 005E535E push ebx
    Push(c, c.ebx);  // 005E535F push ebx
    c.edx = c.esp + 0x18u;  // 005E5360 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005E5364 push edx
    c.eax = c.esp + 0x20u;  // 005E5365 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005E5369 push eax
    W8(c.esp + 0x70u, uint8_t(0x6u));  // 005E536A mov byte ptr [esp+0x70], 0x06
    CallAt(c, R32(0x9221D0u), 0x005E5375);  // 005E536F call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005E5375 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005E5378 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 005E537C mov [esp+0x18], eax
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 005E5380 mov byte ptr [esp+0x60], 0x05
    CallAt(c, 0x0011D640, 0x005E538A);  // 005E5385 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005E538A lea ecx, [esp+0x10]
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 005E538E mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0011D640, 0x005E5398);  // 005E5393 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005E5398 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005E539C push ecx
    Push(c, c.esi);  // 005E539D push esi
    CallAt(c, R32(0x92287Cu), 0x005E53A4);  // 005E539E call [0x0092287C]
    Push(c, c.esi);  // 005E53A4 push esi
    CallAt(c, R32(0x922880u), 0x005E53AB);  // 005E53A5 call [0x00922880]
    c.esp = c.esp + 0xCu;  // 005E53AB add esp, 0x0C
    Push(c, 0x80C9A4u);  // 005E53AE push 0x80C9A4
    c.ecx = c.esp + 0x18u;  // 005E53B3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E53BC);  // 005E53B7 call 0x0011EB50
    Push(c, c.ebx);  // 005E53BC push ebx
    c.edx = c.esp + 0x44u;  // 005E53BD lea edx, [esp+0x44]
    Push(c, c.edx);  // 005E53C1 push edx
    c.eax = 0xD786B4Cu;  // 005E53C2 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005E53C7 push eax
    c.eax = c.esp + 0x20u;  // 005E53C8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005E53CC push eax
    W8(c.esp + 0x70u, uint8_t(0x7u));  // 005E53CD mov byte ptr [esp+0x70], 0x07
    CallAt(c, 0x0011F5D0, 0x005E53D7);  // 005E53D2 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005E53D7 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005E53DA lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 005E53DE mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0011D640, 0x005E53E8);  // 005E53E3 call 0x0011D640
    c.esp = c.esp - 0xCu;  // 005E53E8 sub esp, 0x0C
    c.ecx = c.esp;  // 005E53EB mov ecx, esp
    c.edx = c.esp + 0x4Cu;  // 005E53ED lea edx, [esp+0x4C]
    W32(c.esp + 0x20u, c.esp);  // 005E53F1 mov [esp+0x20], esp
    Push(c, c.edx);  // 005E53F5 push edx
    W32(c.ecx, c.ebx);  // 005E53F6 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 005E53F8 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 005E53FB mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x005E5403);  // 005E53FE call 0x0045C270
    Push(c, c.ecx);  // 005E5403 push ecx
    c.eax = c.esp;  // 005E5404 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005E5406 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 005E540A mov [eax], esi
    CallAt(c, 0x005E1DD0, 0x005E5411);  // 005E540C call 0x005E1DD0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 005E5411 movss xmm0, dword ptr [0x007BD0C8]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005E5419 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 005E541F movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x14u);  // 005E5427 push 0x14
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005E5429 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922928u), 0x005E5435);  // 005E542F call [0x00922928]
    c.esp = c.esp + 0x14u;  // 005E5435 add esp, 0x14
    if (c.eax != c.ebx) {  // 005E543A jz 0x005E545C
        c.ecx = R32(c.esp + 0x14u);  // 005E543C mov ecx, [esp+0x14]
        c.edx = R32(c.esp + 0x10u);  // 005E5440 mov edx, [esp+0x10]
        W32(c.eax, 0x7F4A64u);  // 005E5444 mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x5DD460u);  // 005E544A mov dword ptr [eax+0x04], 0x5DD460
        W32(c.eax + 0x8u, c.esi);  // 005E5451 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005E5454 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005E5457 mov [eax+0x10], edx
        goto loc_005E545E;  // 005E545A jmp 0x005E545E
    }
    c.eax = 0u;  // 005E545C xor eax, eax
loc_005E545E:
    Push(c, c.ebx);  // 005E545E push ebx
    Push(c, c.eax);  // 005E545F push eax
    Push(c, c.esi);  // 005E5460 push esi
    Push(c, c.ebx);  // 005E5461 push ebx
    Push(c, c.ebx);  // 005E5462 push ebx
    Push(c, c.ebx);  // 005E5463 push ebx
    CallAt(c, R32(0x92216Cu), 0x005E546A);  // 005E5464 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005E546A add esp, 0x18
    Push(c, 0x80C9F8u);  // 005E546D push 0x80C9F8
    c.ecx = c.esp + 0x18u;  // 005E5472 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E547B);  // 005E5476 call 0x0011EB50
    Push(c, c.ebx);  // 005E547B push ebx
    Push(c, c.ebx);  // 005E547C push ebx
    Push(c, c.ebx);  // 005E547D push ebx
    c.eax = c.esp + 0x20u;  // 005E547E lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005E5482 push 0xD786B4C
    Push(c, c.eax);  // 005E5487 push eax
    W8(c.esp + 0x74u, uint8_t(0x8u));  // 005E5488 mov byte ptr [esp+0x74], 0x08
    CallAt(c, R32(0x9221C4u), 0x005E5493);  // 005E548D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E5493 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005E5496 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 005E549A mov edi, eax
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 005E549C mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0011D640, 0x005E54A6);  // 005E54A1 call 0x0011D640
    Push(c, c.ecx);  // 005E54A6 push ecx
    c.eax = c.esp;  // 005E54A7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005E54A9 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 005E54AD mov [eax], edi
    CallAt(c, 0x0019B830, 0x005E54B4);  // 005E54AF call 0x0019B830
    c.ecx = c.esp + 0x50u;  // 005E54B4 lea ecx, [esp+0x50]
    Push(c, c.esi);  // 005E54B8 push esi
    Push(c, c.ecx);  // 005E54B9 push ecx
    CallAt(c, R32(0x922B20u), 0x005E54C0);  // 005E54BA call [0x00922B20]
    c.edx = R32(c.eax);  // 005E54C0 mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005E54C2 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x34u, c.edx);  // 005E54CA mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 005E54CE mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 005E54D1 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 005E54D5 mov edx, [eax+0x08]
    c.eax = R32(0x921EBCu);  // 005E54D8 mov eax, [0x00921EBC]
    c.ecx = c.esp + 0x28u;  // 005E54DD lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.edx);  // 005E54E1 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x7F8u);  // 005E54E5 mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 005E54EB push ecx
    Push(c, c.eax);  // 005E54EC push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005E54ED movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005E54F3 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005E54F9 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922524u), 0x005E5505);  // 005E54FF call [0x00922524]
    c.edx = R32(c.esp + 0x30u);  // 005E5505 mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 005E5509 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 005E550D mov ecx, [esp+0x38]
    W32(c.esp + 0x48u, c.edx);  // 005E5511 mov [esp+0x48], edx
    c.edx = c.esp + 0x3Cu;  // 005E5515 lea edx, [esp+0x3C]
    W32(c.esp + 0x4Cu, c.eax);  // 005E5519 mov [esp+0x4C], eax
    Push(c, c.edx);  // 005E551D push edx
    c.eax = c.esp + 0x4Cu;  // 005E551E lea eax, [esp+0x4C]
    Push(c, c.eax);  // 005E5522 push eax
    W32(c.esp + 0x58u, c.ecx);  // 005E5523 mov [esp+0x58], ecx
    CallAt(c, R32(0x922268u), 0x005E552D);  // 005E5527 call [0x00922268]
    x87_push(c, double(F(0x80C9F4u)));  // 005E552D fld [0x0080C9F4]
    c.esp = c.esp + 0x1Cu;  // 005E5533 add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005E5536 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005E5538 fstp st0
    if (da > db) goto loc_005E55D6;  // 005E553A jnbe 0x005E55D6
loc_005E5540:
    Push(c, 0x3F800000u);  // 005E5540 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005E554A);  // 005E5545 call 0x0011E4F0
    c.ecx = c.esp + 0x50u;  // 005E554A lea ecx, [esp+0x50]
    Push(c, c.esi);  // 005E554E push esi
    Push(c, c.ecx);  // 005E554F push ecx
    CallAt(c, R32(0x922B20u), 0x005E5556);  // 005E5550 call [0x00922B20]
    c.edx = R32(c.eax);  // 005E5556 mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005E5558 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x34u, c.edx);  // 005E5560 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 005E5564 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 005E5567 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 005E556B mov edx, [eax+0x08]
    c.eax = R32(0x921EBCu);  // 005E556E mov eax, [0x00921EBC]
    c.ecx = c.esp + 0x28u;  // 005E5573 lea ecx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.edx);  // 005E5577 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x7F8u);  // 005E557B mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 005E5581 push ecx
    Push(c, c.eax);  // 005E5582 push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005E5583 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005E5589 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005E558F movss [esp+0x38], xmm0
    CallAt(c, R32(0x922524u), 0x005E559B);  // 005E5595 call [0x00922524]
    c.edx = R32(c.esp + 0x30u);  // 005E559B mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 005E559F mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 005E55A3 mov ecx, [esp+0x38]
    W32(c.esp + 0x48u, c.edx);  // 005E55A7 mov [esp+0x48], edx
    c.edx = c.esp + 0x3Cu;  // 005E55AB lea edx, [esp+0x3C]
    W32(c.esp + 0x4Cu, c.eax);  // 005E55AF mov [esp+0x4C], eax
    Push(c, c.edx);  // 005E55B3 push edx
    c.eax = c.esp + 0x4Cu;  // 005E55B4 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 005E55B8 push eax
    W32(c.esp + 0x58u, c.ecx);  // 005E55B9 mov [esp+0x58], ecx
    CallAt(c, R32(0x922268u), 0x005E55C3);  // 005E55BD call [0x00922268]
    x87_push(c, double(F(0x80C9F4u)));  // 005E55C3 fld [0x0080C9F4]
    c.esp = c.esp + 0x1Cu;  // 005E55C9 add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005E55CC fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005E55CE fstp st0
    if (!(da > db)) goto loc_005E5540;  // 005E55D0 jbe 0x005E5540
loc_005E55D6:
    Push(c, c.ecx);  // 005E55D6 push ecx
    c.eax = c.esp;  // 005E55D7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005E55D9 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 005E55DD mov [eax], edi
    CallAt(c, 0x0019B940, 0x005E55E4);  // 005E55DF call 0x0019B940
    c.esp = c.esp + 0x4u;  // 005E55E4 add esp, 0x04
    c.eax = 0xE2A210CFu;  // 005E55E7 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005E55EC push eax
    Push(c, c.ecx);  // 005E55ED push ecx
    c.eax = c.esp;  // 005E55EE mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E55F0 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 005E55F4 mov [eax], edi
    CallAt(c, 0x0011E570, 0x005E55FB);  // 005E55F6 call 0x0011E570
    Push(c, 0xAu);  // 005E55FB push 0x0A
    Push(c, c.esi);  // 005E55FD push esi
    CallAt(c, R32(0x922B94u), 0x005E5604);  // 005E55FE call [0x00922B94]
    Push(c, 0x1u);  // 005E5604 push 0x01
    CallAt(c, 0x0011E540, 0x005E560B);  // 005E5606 call 0x0011E540
    c.esp = c.esp + 0x14u;  // 005E560B add esp, 0x14
    Push(c, 0x7F50F0u);  // 005E560E push 0x7F50F0
    c.ecx = c.esp + 0x18u;  // 005E5613 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E561C);  // 005E5617 call 0x0011EB50
    Push(c, c.ebx);  // 005E561C push ebx
    Push(c, c.ebx);  // 005E561D push ebx
    Push(c, c.ebx);  // 005E561E push ebx
    c.ecx = c.esp + 0x20u;  // 005E561F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005E5623 push ecx
    Push(c, c.esi);  // 005E5624 push esi
    W8(c.esp + 0x74u, uint8_t(0x9u));  // 005E5625 mov byte ptr [esp+0x74], 0x09
    CallAt(c, R32(0x9221DCu), 0x005E5630);  // 005E562A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005E5630 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005E5633 lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 005E5637 mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0011D640, 0x005E5641);  // 005E563C call 0x0011D640
    Push(c, 0x1u);  // 005E5641 push 0x01
    CallAt(c, 0x0011E540, 0x005E5648);  // 005E5643 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005E5648 add esp, 0x04
    Push(c, 0x7F4E40u);  // 005E564B push 0x7F4E40
    c.ecx = c.esp + 0x18u;  // 005E5650 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E5659);  // 005E5654 call 0x0011EB50
    Push(c, c.ebx);  // 005E5659 push ebx
    Push(c, c.ebx);  // 005E565A push ebx
    Push(c, c.ebx);  // 005E565B push ebx
    c.edx = c.esp + 0x20u;  // 005E565C lea edx, [esp+0x20]
    Push(c, c.edx);  // 005E5660 push edx
    Push(c, c.esi);  // 005E5661 push esi
    W8(c.esp + 0x74u, uint8_t(0xAu));  // 005E5662 mov byte ptr [esp+0x74], 0x0A
    CallAt(c, R32(0x9221DCu), 0x005E566D);  // 005E5667 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005E566D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005E5670 lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 005E5674 mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0011D640, 0x005E567E);  // 005E5679 call 0x0011D640
    c.eax = c.esp + 0x4Cu;  // 005E567E lea eax, [esp+0x4C]
    Push(c, c.esi);  // 005E5682 push esi
    Push(c, c.eax);  // 005E5683 push eax
    CallAt(c, R32(0x922B20u), 0x005E568A);  // 005E5684 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005E568A mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 005E568C mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005E5690 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x3Cu;  // 005E5693 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005E5697 push ecx
    W32(c.esp + 0x44u, c.edx);  // 005E5698 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 005E569C mov eax, [eax+0x08]
    Push(c, 0x461C4000u);  // 005E569F push 0x461C4000
    Push(c, c.esi);  // 005E56A4 push esi
    W32(c.esp + 0x50u, c.eax);  // 005E56A5 mov [esp+0x50], eax
    CallAt(c, R32(0x922558u), 0x005E56AF);  // 005E56A9 call [0x00922558]
    c.edx = R32(0x921EBCu);  // 005E56AF mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005E56B5 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 005E56BB push eax
    c.ecx = c.esp + 0x64u;  // 005E56BC lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 005E56C0 push ecx
    CallAt(c, R32(0x922B20u), 0x005E56C7);  // 005E56C1 call [0x00922B20]
    c.edx = R32(c.eax);  // 005E56C7 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 005E56C9 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 005E56CD mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 005E56D0 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005E56D4 mov edx, [eax+0x08]
    W32(c.esp + 0x40u, c.edx);  // 005E56D7 mov [esp+0x40], edx
    Push(c, 0x42C80000u);  // 005E56DB push 0x42C80000
    c.eax = c.esp + 0x3Cu;  // 005E56E0 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 005E56E4 push eax
    Push(c, 0x40000000u);  // 005E56E5 push 0x40000000
    Push(c, 0x3F800000u);  // 005E56EA push 0x3F800000
    CallAt(c, R32(0x922444u), 0x005E56F5);  // 005E56EF call [0x00922444]
    c.eax = R32(0x921EBCu);  // 005E56F5 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x2Cu;  // 005E56FA add esp, 0x2C
    if (c.eax != c.ebx) {  // 005E56FF jz 0x005E5706
        c.ecx = c.eax + 0x4u;  // 005E5701 lea ecx, [eax+0x04]
        goto loc_005E5708;  // 005E5704 jmp 0x005E5708
    }
    c.ecx = 0u;  // 005E5706 xor ecx, ecx
loc_005E5708:
    c.eax = 0xDC2D68F1u;  // 005E5708 mov eax, 0xDC2D68F1
    Push(c, c.eax);  // 005E570D push eax
    Push(c, c.ecx);  // 005E570E push ecx
    c.ecx = R32(c.ecx);  // 005E570F mov ecx, [ecx]
    c.eax = c.esp;  // 005E5711 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E5713 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005E5717 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005E571E);  // 005E5719 call 0x0011E570
    Push(c, c.esi);  // 005E571E push esi
    CallAt(c, R32(0x922540u), 0x005E5725);  // 005E571F call [0x00922540]
    c.eax = R32(c.esp + 0x4Cu);  // 005E5725 mov eax, [esp+0x4C]
    c.esp = c.esp + 0xCu;  // 005E5729 add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 005E572E mov dword ptr [esp+0x60], 0xFFFFFFFF
    if (ua != ub) {  // 005E5736 jz 0x005E5741
        Push(c, c.eax);  // 005E5738 push eax
        CallAt(c, 0x002F5E10, 0x005E573E);  // 005E5739 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E573E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x58u);  // 005E5741 mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 005E5745 pop edi
    c.esi = Pop(c);  // 005E5746 pop esi
    W32(c.fs_base, c.ecx);  // 005E5747 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E574E pop ebx
    c.esp = c.esp + 0x58u;  // 005E574F add esp, 0x58
    return Ret(c);  // 005E5752 ret
}

// BroLvl_gela_Event8ShermanAmbient (005E7200): calls BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_dyn_vehicles2"), the script interface's Scr_EndOn, the script interface's GScr_GetEntArray ("e08_tank_mg_target2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomInt, the script interface's GScr_SpawnVehicle ("m1340", "event8_sherman1_ambient_background", "v_m13"), the script interface's ScrIface_Alloc ("no_turret"), the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_SpawnVehicle ("m1340", "event8_sherman1_ambient_background", "v_m13"), Scr_StartThread_ent_str_PROLOGUE ("no_turret"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, Scr_Wait; sets to 1 the byte +0x74 of an object it holds (the level object for a notify); threads of BroLvl_gela_Event8TankBlown, BroLvl_gela_Event8TankBlownFriend, BroLvl_gela_Event8TankWayBack, BroLvl_gela_Event8TankBridge, BroScr_TankGunHull_5, BroLvl_gela_TankMg34Turret; in an SEH frame, its script strings released
void BroLvl_gela_Event8ShermanAmbient(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005E7200 push 0xFFFFFFFF
    Push(c, 0x351A8Bu);  // 005E7202 push 0x351A8B
    c.eax = R32(c.fs_base);  // 005E7207 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E720D push eax
    W32(c.fs_base, c.esp);  // 005E720E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 005E7215 sub esp, 0x5C
    Push(c, c.ebx);  // 005E7218 push ebx
    Push(c, c.ebp);  // 005E7219 push ebp
    Push(c, c.esi);  // 005E721A push esi
    Push(c, c.edi);  // 005E721B push edi
    Push(c, c.ecx);  // 005E721C push ecx
    c.ecx = c.esp;  // 005E721D mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 005E721F mov [esp+0x38], esp
    Push(c, 0x808F34u);  // 005E7223 push 0x808F34
    CallAt(c, 0x0011EB50, 0x005E722D);  // 005E7228 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005E7232);  // 005E722D call 0x005BD800
    c.edi = c.eax;  // 005E7232 mov edi, eax
    c.eax = R32(0x921EBCu);  // 005E7234 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005E7239 add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x30u, c.edi);  // 005E723E mov [esp+0x30], edi
    if (ua != 0) {  // 005E7242 jz 0x005E7249
        c.eax = c.eax + 0x4u;  // 005E7244 add eax, 0x04
        goto loc_005E724B;  // 005E7247 jmp 0x005E724B
    }
    c.eax = 0u;  // 005E7249 xor eax, eax
loc_005E724B:
    c.eax = R32(c.eax);  // 005E724B mov eax, [eax]
    Push(c, 0xDC2D68F1u);  // 005E724D push 0xDC2D68F1
    Push(c, c.eax);  // 005E7252 push eax
    CallAt(c, R32(0x922188u), 0x005E7259);  // 005E7253 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 005E7259 add esp, 0x08
    Push(c, 0x80CBC0u);  // 005E725C push 0x80CBC0
    c.ecx = c.esp + 0x14u;  // 005E7261 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E726A);  // 005E7265 call 0x0011EB50
    Push(c, 0x0u);  // 005E726A push 0x00
    Push(c, 0x0u);  // 005E726C push 0x00
    Push(c, 0x0u);  // 005E726E push 0x00
    c.eax = c.esp + 0x1Cu;  // 005E7270 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005E7274 push 0xD786B4C
    Push(c, c.eax);  // 005E7279 push eax
    W32(c.esp + 0x88u, 0x0u);  // 005E727A mov dword ptr [esp+0x88], 0x00
    CallAt(c, R32(0x9221C4u), 0x005E728B);  // 005E7285 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005E728B or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005E728E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005E7291 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.eax);  // 005E7295 mov [esp+0x28], eax
    W32(c.esp + 0x74u, c.ebp);  // 005E7299 mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x005E72A2);  // 005E729D call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E72A2 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005E72A9 jz 0x005E72B0
        c.eax = c.eax + 0x4u;  // 005E72AB add eax, 0x04
        goto loc_005E72B2;  // 005E72AE jmp 0x005E72B2
    }
    c.eax = 0u;  // 005E72B0 xor eax, eax
loc_005E72B2:
    c.esi = R32(c.eax);  // 005E72B2 mov esi, [eax]
    Push(c, 0xCu);  // 005E72B4 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E72BC);  // 005E72B6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E72BC add esp, 0x04
    if (c.eax != 0) {  // 005E72C1 jz 0x005E72D5
        W32(c.eax, 0x7F5BA0u);  // 005E72C3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E51F0u);  // 005E72C9 mov dword ptr [eax+0x04], 0x5E51F0
        W32(c.eax + 0x8u, c.esi);  // 005E72D0 mov [eax+0x08], esi
        goto loc_005E72D7;  // 005E72D3 jmp 0x005E72D7
    }
    c.eax = 0u;  // 005E72D5 xor eax, eax
loc_005E72D7:
    Push(c, 0x0u);  // 005E72D7 push 0x00
    Push(c, c.eax);  // 005E72D9 push eax
    Push(c, c.esi);  // 005E72DA push esi
    Push(c, 0x0u);  // 005E72DB push 0x00
    Push(c, 0x0u);  // 005E72DD push 0x00
    Push(c, 0x0u);  // 005E72DF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E72E7);  // 005E72E1 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E72E7 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E72EC add esp, 0x18
    if (c.eax != 0) {  // 005E72F1 jz 0x005E72F8
        c.eax = c.eax + 0x4u;  // 005E72F3 add eax, 0x04
        goto loc_005E72FA;  // 005E72F6 jmp 0x005E72FA
    }
    c.eax = 0u;  // 005E72F8 xor eax, eax
loc_005E72FA:
    c.esi = R32(c.eax);  // 005E72FA mov esi, [eax]
    Push(c, 0xCu);  // 005E72FC push 0x0C
    CallAt(c, R32(0x922928u), 0x005E7304);  // 005E72FE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E7304 add esp, 0x04
    if (c.eax != 0) {  // 005E7309 jz 0x005E731D
        W32(c.eax, 0x7F5BA0u);  // 005E730B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E5760u);  // 005E7311 mov dword ptr [eax+0x04], 0x5E5760
        W32(c.eax + 0x8u, c.esi);  // 005E7318 mov [eax+0x08], esi
        goto loc_005E731F;  // 005E731B jmp 0x005E731F
    }
    c.eax = 0u;  // 005E731D xor eax, eax
loc_005E731F:
    Push(c, 0x0u);  // 005E731F push 0x00
    Push(c, c.eax);  // 005E7321 push eax
    Push(c, c.esi);  // 005E7322 push esi
    Push(c, 0x0u);  // 005E7323 push 0x00
    Push(c, 0x0u);  // 005E7325 push 0x00
    Push(c, 0x0u);  // 005E7327 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E732F);  // 005E7329 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E732F mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E7334 add esp, 0x18
    if (c.eax != 0) {  // 005E7339 jz 0x005E7340
        c.eax = c.eax + 0x4u;  // 005E733B add eax, 0x04
        goto loc_005E7342;  // 005E733E jmp 0x005E7342
    }
    c.eax = 0u;  // 005E7340 xor eax, eax
loc_005E7342:
    c.esi = R32(c.eax);  // 005E7342 mov esi, [eax]
    Push(c, 0xCu);  // 005E7344 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E734C);  // 005E7346 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E734C add esp, 0x04
    if (c.eax != 0) {  // 005E7351 jz 0x005E7365
        W32(c.eax, 0x7F5BA0u);  // 005E7353 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E5D90u);  // 005E7359 mov dword ptr [eax+0x04], 0x5E5D90
        W32(c.eax + 0x8u, c.esi);  // 005E7360 mov [eax+0x08], esi
        goto loc_005E7367;  // 005E7363 jmp 0x005E7367
    }
    c.eax = 0u;  // 005E7365 xor eax, eax
loc_005E7367:
    Push(c, 0x0u);  // 005E7367 push 0x00
    Push(c, c.eax);  // 005E7369 push eax
    Push(c, c.esi);  // 005E736A push esi
    Push(c, 0x0u);  // 005E736B push 0x00
    Push(c, 0x0u);  // 005E736D push 0x00
    Push(c, 0x0u);  // 005E736F push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E7377);  // 005E7371 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E7377 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E737C add esp, 0x18
    if (c.eax != 0) {  // 005E7381 jz 0x005E7388
        c.eax = c.eax + 0x4u;  // 005E7383 add eax, 0x04
        goto loc_005E738A;  // 005E7386 jmp 0x005E738A
    }
    c.eax = 0u;  // 005E7388 xor eax, eax
loc_005E738A:
    c.esi = R32(c.eax);  // 005E738A mov esi, [eax]
    Push(c, 0xCu);  // 005E738C push 0x0C
    CallAt(c, R32(0x922928u), 0x005E7394);  // 005E738E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E7394 add esp, 0x04
    if (c.eax != 0) {  // 005E7399 jz 0x005E73AD
        W32(c.eax, 0x7F5BA0u);  // 005E739B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E5AC0u);  // 005E73A1 mov dword ptr [eax+0x04], 0x5E5AC0
        W32(c.eax + 0x8u, c.esi);  // 005E73A8 mov [eax+0x08], esi
        goto loc_005E73AF;  // 005E73AB jmp 0x005E73AF
    }
    c.eax = 0u;  // 005E73AD xor eax, eax
loc_005E73AF:
    Push(c, 0x0u);  // 005E73AF push 0x00
    Push(c, c.eax);  // 005E73B1 push eax
    Push(c, c.esi);  // 005E73B2 push esi
    Push(c, 0x0u);  // 005E73B3 push 0x00
    Push(c, 0x0u);  // 005E73B5 push 0x00
    Push(c, 0x0u);  // 005E73B7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E73BF);  // 005E73B9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005E73BF add esp, 0x18
    SetLow8(c.ebx, 0x8u);  // 005E73C2 mov bl, 0x08
loc_005E73C4:
    Push(c, 0x3u);  // 005E73C4 push 0x03
    CallAt(c, R32(0x92222Cu), 0x005E73CC);  // 005E73C6 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 005E73CC add esp, 0x04
    if (c.eax != 0) goto loc_005E7582;  // 005E73D1 jnz 0x005E7582
    Push(c, 0x7FECD8u);  // 005E73D7 push 0x7FECD8
    c.ecx = c.esp + 0x1Cu;  // 005E73DC lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005E73E5);  // 005E73E0 call 0x0011EB50
    Push(c, 0x80CB9Cu);  // 005E73E5 push 0x80CB9C
    c.ecx = c.esp + 0x18u;  // 005E73EA lea ecx, [esp+0x18]
    W32(c.esp + 0x78u, 0x1u);  // 005E73EE mov dword ptr [esp+0x78], 0x01
    CallAt(c, 0x0011EB50, 0x005E73FB);  // 005E73F6 call 0x0011EB50
    Push(c, 0x7FECC0u);  // 005E73FB push 0x7FECC0
    c.ecx = c.esp + 0x14u;  // 005E7400 lea ecx, [esp+0x14]
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 005E7404 mov byte ptr [esp+0x78], 0x02
    CallAt(c, 0x0011EB50, 0x005E740E);  // 005E7409 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005E740E xorps xmm0, xmm0
    Push(c, c.edi);  // 005E7411 push edi
    c.ecx = c.esp + 0x40u;  // 005E7412 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005E7416 push ecx
    c.edx = c.esp + 0x50u;  // 005E7417 lea edx, [esp+0x50]
    Push(c, c.edx);  // 005E741B push edx
    c.eax = c.esp + 0x24u;  // 005E741C lea eax, [esp+0x24]
    Push(c, c.eax);  // 005E7420 push eax
    c.ecx = c.esp + 0x24u;  // 005E7421 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005E7425 push ecx
    c.edx = c.esp + 0x24u;  // 005E7426 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005E742A push edx
    W8(c.esp + 0x8Cu, uint8_t(0x3u));  // 005E742B mov byte ptr [esp+0x8C], 0x03
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005E7433 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005E7439 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005E743F movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005E7445 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005E744B movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 005E7451 movss [esp+0x68], xmm0
    CallAt(c, R32(0x9222FCu), 0x005E745D);  // 005E7457 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 005E745D add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005E7460 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005E7464 mov edi, eax
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 005E7466 mov byte ptr [esp+0x74], 0x02
    CallAt(c, 0x0011D640, 0x005E7470);  // 005E746B call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005E7470 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 005E7474 mov byte ptr [esp+0x74], 0x01
    CallAt(c, 0x0011D640, 0x005E747E);  // 005E7479 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005E747E lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, c.ebp);  // 005E7482 mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x005E748B);  // 005E7486 call 0x0011D640
    Push(c, 0x7F7820u);  // 005E748B push 0x7F7820
    c.ecx = c.esp + 0x30u;  // 005E7490 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x005E7499);  // 005E7494 call 0x0011EB50
    c.ebp = c.eax;  // 005E7499 mov ebp, eax
    Push(c, 0x10u);  // 005E749B push 0x10
    W32(c.esp + 0x78u, 0x4u);  // 005E749D mov dword ptr [esp+0x78], 0x04
    CallAt(c, R32(0x922928u), 0x005E74AB);  // 005E74A5 call [0x00922928]
    c.esi = c.eax;  // 005E74AB mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E74AD add esp, 0x04
    W32(c.esp + 0x38u, c.esi);  // 005E74B0 mov [esp+0x38], esi
    if (c.esi != 0) {  // 005E74B6 jz 0x005E74D8
        W32(c.esi, 0x7F4A40u);  // 005E74B8 mov dword ptr [esi], 0x7F4A40
        W32(c.esi + 0x4u, 0x168350u);  // 005E74BE mov dword ptr [esi+0x04], 0x168350
        Push(c, c.ebp);  // 005E74C5 push ebp
        c.ecx = c.esi + 0xCu;  // 005E74C6 lea ecx, [esi+0x0C]
        W8(c.esp + 0x78u, uint8_t(0x6u));  // 005E74C9 mov byte ptr [esp+0x78], 0x06
        W32(c.esi + 0x8u, c.edi);  // 005E74CE mov [esi+0x08], edi
        CallAt(c, 0x0011D5E0, 0x005E74D6);  // 005E74D1 call 0x0011D5E0
        goto loc_005E74DA;  // 005E74D6 jmp 0x005E74DA
    }
    c.esi = 0u;  // 005E74D8 xor esi, esi
loc_005E74DA:
    Push(c, 0x0u);  // 005E74DA push 0x00
    Push(c, c.esi);  // 005E74DC push esi
    Push(c, c.edi);  // 005E74DD push edi
    Push(c, 0x0u);  // 005E74DE push 0x00
    Push(c, 0x0u);  // 005E74E0 push 0x00
    Push(c, 0x0u);  // 005E74E2 push 0x00
    W8(c.esp + 0x8Cu, uint8_t(0x4u));  // 005E74E4 mov byte ptr [esp+0x8C], 0x04
    CallAt(c, R32(0x92216Cu), 0x005E74F2);  // 005E74EC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005E74F2 add esp, 0x18
    c.ecx = c.esp + 0x2Cu;  // 005E74F5 lea ecx, [esp+0x2C]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 005E74F9 mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005E7506);  // 005E7501 call 0x0011D640
    Push(c, 0x10u);  // 005E7506 push 0x10
    CallAt(c, R32(0x922928u), 0x005E750E);  // 005E7508 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E750E add esp, 0x04
    if (c.eax != 0) {  // 005E7513 jz 0x005E752E
        c.ecx = R32(c.esp + 0x28u);  // 005E7515 mov ecx, [esp+0x28]
        W32(c.eax, 0x7F4A28u);  // 005E7519 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5D1BE0u);  // 005E751F mov dword ptr [eax+0x04], 0x5D1BE0
        W32(c.eax + 0x8u, c.edi);  // 005E7526 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 005E7529 mov [eax+0x0C], ecx
        goto loc_005E7530;  // 005E752C jmp 0x005E7530
    }
    c.eax = 0u;  // 005E752E xor eax, eax
loc_005E7530:
    Push(c, 0x0u);  // 005E7530 push 0x00
    Push(c, c.eax);  // 005E7532 push eax
    Push(c, c.edi);  // 005E7533 push edi
    Push(c, 0x0u);  // 005E7534 push 0x00
    Push(c, 0x0u);  // 005E7536 push 0x00
    Push(c, 0x0u);  // 005E7538 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E7540);  // 005E753A call [0x0092216C]
    Push(c, 0xCu);  // 005E7540 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E7548);  // 005E7542 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005E7548 add esp, 0x1C
    if (c.eax != 0) {  // 005E754D jz 0x005E7561
        W32(c.eax, 0x7F5BA0u);  // 005E754F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E4FB0u);  // 005E7555 mov dword ptr [eax+0x04], 0x5E4FB0
        W32(c.eax + 0x8u, c.edi);  // 005E755C mov [eax+0x08], edi
        goto loc_005E7563;  // 005E755F jmp 0x005E7563
    }
    c.eax = 0u;  // 005E7561 xor eax, eax
loc_005E7563:
    Push(c, 0x0u);  // 005E7563 push 0x00
    Push(c, c.eax);  // 005E7565 push eax
    Push(c, c.edi);  // 005E7566 push edi
    Push(c, 0x0u);  // 005E7567 push 0x00
    Push(c, 0x0u);  // 005E7569 push 0x00
    Push(c, 0x0u);  // 005E756B push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E7573);  // 005E756D call [0x0092216C]
    c.edi = R32(c.esp + 0x48u);  // 005E7573 mov edi, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 005E7577 add esp, 0x18
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005E757A or ebp, 0xFFFFFFFF
    goto loc_005E76F5;  // 005E757D jmp 0x005E76F5
loc_005E7582:
    if (c.eax != 0x1u) goto loc_005E76F5;  // 005E7585 jnz 0x005E76F5
    Push(c, 0x7FECD8u);  // 005E758B push 0x7FECD8
    c.ecx = c.esp + 0x28u;  // 005E7590 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005E7599);  // 005E7594 call 0x0011EB50
    Push(c, 0x80CB9Cu);  // 005E7599 push 0x80CB9C
    c.ecx = c.esp + 0x24u;  // 005E759E lea ecx, [esp+0x24]
    W32(c.esp + 0x78u, 0x7u);  // 005E75A2 mov dword ptr [esp+0x78], 0x07
    CallAt(c, 0x0011EB50, 0x005E75AF);  // 005E75AA call 0x0011EB50
    Push(c, 0x7FECC0u);  // 005E75AF push 0x7FECC0
    c.ecx = c.esp + 0x20u;  // 005E75B4 lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 005E75B8 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011EB50, 0x005E75C1);  // 005E75BC call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005E75C1 xorps xmm0, xmm0
    Push(c, c.edi);  // 005E75C4 push edi
    c.edx = c.esp + 0x58u;  // 005E75C5 lea edx, [esp+0x58]
    Push(c, c.edx);  // 005E75C9 push edx
    c.eax = c.esp + 0x68u;  // 005E75CA lea eax, [esp+0x68]
    Push(c, c.eax);  // 005E75CE push eax
    c.ecx = c.esp + 0x30u;  // 005E75CF lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005E75D3 push ecx
    c.edx = c.esp + 0x30u;  // 005E75D4 lea edx, [esp+0x30]
    Push(c, c.edx);  // 005E75D8 push edx
    c.eax = c.esp + 0x30u;  // 005E75D9 lea eax, [esp+0x30]
    Push(c, c.eax);  // 005E75DD push eax
    W8(c.esp + 0x8Cu, uint8_t(0x9u));  // 005E75DE mov byte ptr [esp+0x8C], 0x09
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 005E75E6 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 005E75EC movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 005E75F2 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 005E75F8 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 005E75FE movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 005E7604 movss [esp+0x80], xmm0
    CallAt(c, R32(0x9222FCu), 0x005E7613);  // 005E760D call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 005E7613 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 005E7616 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 005E761A mov esi, eax
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 005E761C mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x005E7625);  // 005E7620 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 005E7625 lea ecx, [esp+0x20]
    W8(c.esp + 0x74u, uint8_t(0x7u));  // 005E7629 mov byte ptr [esp+0x74], 0x07
    CallAt(c, 0x0011D640, 0x005E7633);  // 005E762E call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 005E7633 lea ecx, [esp+0x24]
    W32(c.esp + 0x74u, c.ebp);  // 005E7637 mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x005E7640);  // 005E763B call 0x0011D640
    Push(c, 0x7F7820u);  // 005E7640 push 0x7F7820
    c.ecx = c.esp + 0x38u;  // 005E7645 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x005E764E);  // 005E7649 call 0x0011EB50
    Push(c, c.eax);  // 005E764E push eax
    Push(c, c.ecx);  // 005E764F push ecx
    c.eax = c.esp;  // 005E7650 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 005E7652 mov [esp+0x40], esp
    Push(c, 0x168350u);  // 005E7656 push 0x168350
    Push(c, 0x0u);  // 005E765B push 0x00
    Push(c, 0x0u);  // 005E765D push 0x00
    Push(c, 0x0u);  // 005E765F push 0x00
    Push(c, 0x0u);  // 005E7661 push 0x00
    W32(c.esp + 0x90u, 0xAu);  // 005E7663 mov dword ptr [esp+0x90], 0x0A
    W32(c.eax, c.esi);  // 005E766E mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x005E7675);  // 005E7670 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005E7675 add esp, 0x1C
    c.ecx = c.esp + 0x34u;  // 005E7678 lea ecx, [esp+0x34]
    W32(c.esp + 0x74u, c.ebp);  // 005E767C mov [esp+0x74], ebp
    CallAt(c, 0x0011D640, 0x005E7685);  // 005E7680 call 0x0011D640
    Push(c, 0x10u);  // 005E7685 push 0x10
    CallAt(c, R32(0x922928u), 0x005E768D);  // 005E7687 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E768D add esp, 0x04
    if (c.eax != 0) {  // 005E7692 jz 0x005E76AD
        c.ecx = R32(c.esp + 0x28u);  // 005E7694 mov ecx, [esp+0x28]
        W32(c.eax, 0x7F4A28u);  // 005E7698 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5D1BE0u);  // 005E769E mov dword ptr [eax+0x04], 0x5D1BE0
        W32(c.eax + 0x8u, c.esi);  // 005E76A5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005E76A8 mov [eax+0x0C], ecx
        goto loc_005E76AF;  // 005E76AB jmp 0x005E76AF
    }
    c.eax = 0u;  // 005E76AD xor eax, eax
loc_005E76AF:
    Push(c, 0x0u);  // 005E76AF push 0x00
    Push(c, c.eax);  // 005E76B1 push eax
    Push(c, c.esi);  // 005E76B2 push esi
    Push(c, 0x0u);  // 005E76B3 push 0x00
    Push(c, 0x0u);  // 005E76B5 push 0x00
    Push(c, 0x0u);  // 005E76B7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E76BF);  // 005E76B9 call [0x0092216C]
    Push(c, 0xCu);  // 005E76BF push 0x0C
    CallAt(c, R32(0x922928u), 0x005E76C7);  // 005E76C1 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005E76C7 add esp, 0x1C
    if (c.eax != 0) {  // 005E76CC jz 0x005E76E0
        W32(c.eax, 0x7F5BA0u);  // 005E76CE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E4FB0u);  // 005E76D4 mov dword ptr [eax+0x04], 0x5E4FB0
        W32(c.eax + 0x8u, c.esi);  // 005E76DB mov [eax+0x08], esi
        goto loc_005E76E2;  // 005E76DE jmp 0x005E76E2
    }
    c.eax = 0u;  // 005E76E0 xor eax, eax
loc_005E76E2:
    Push(c, 0x0u);  // 005E76E2 push 0x00
    Push(c, c.eax);  // 005E76E4 push eax
    Push(c, c.esi);  // 005E76E5 push esi
    Push(c, 0x0u);  // 005E76E6 push 0x00
    Push(c, 0x0u);  // 005E76E8 push 0x00
    Push(c, 0x0u);  // 005E76EA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E76F2);  // 005E76EC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005E76F2 add esp, 0x18
loc_005E76F5:
    Push(c, 0x40C00000u);  // 005E76F5 push 0x40C00000
    CallAt(c, R32(0x922230u), 0x005E7700);  // 005E76FA call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005E7700 fadd [0x0083EB98]
    FstpF(c, c.esp);  // 005E7706 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005E770E);  // 005E7709 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005E770E add esp, 0x04
    goto loc_005E73C4;  // 005E7711 jmp 0x005E73C4
}

// BroLvl_gela_CheckpointBeachIgc (005EB620): calls the script interface's GScr_SetCvarInt ("r_zfar"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone02"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_dyn_vehicles1"), the script interface's GScr_GetEntArray ("pos_checkpoint_beach_igc"), Scr_WaitFrames, BroLvl_gela_PositionArray, Scr_WaitFrames, the script interface's GScr_Delete, Scr_WaitFrames, Scr_GetEntArray ("clear_squad_array"), Scr_WaitFrames, DynArray_Resize (3 times), the script interface's GScr_GetEntArray ("rutherford"), the script interface's GScr_ForceSpawn, DynArray_Resize, Scr_WaitFrames, the script interface's ScrActor_SetString_ec ("Pvt. Rutherford"), the script interface's GScr_SetGoalEntity, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, BroLvl_gela_SetFriendlyChain, the script interface's GScr_GetNode ("targetname", "nod_event02_igc_hawkins"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetEntArray ("ent_event02_wpn_bazooka"), the script interface's GScr_FindZone ("w_usROKT_WORLD_glow", "gela_Weapons"), the script interface's GScr_SetModel, the script interface's Ent_ClearFlag400, BroLvl_gela_Event00VehicleEndNodes_RunOn_5D6620, BroLvl_gela_SpawnDukwProp_5C8930 ("pos_event2_higgins_drone"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroScr_MagicBulletShieldDefault; in an SEH frame, its script strings released
void BroLvl_gela_CheckpointBeachIgc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005EB620 push 0xFFFFFFFF
    Push(c, 0x351DE5u);  // 005EB622 push 0x351DE5
    c.eax = R32(c.fs_base);  // 005EB627 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005EB62D push eax
    W32(c.fs_base, c.esp);  // 005EB62E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005EB635 sub esp, 0x10
    Push(c, c.esi);  // 005EB638 push esi
    Push(c, c.edi);  // 005EB639 push edi
    Push(c, 0x3A98u);  // 005EB63A push 0x3A98
    Push(c, 0x83C34Cu);  // 005EB63F push 0x83C34C
    CallAt(c, R32(0x9222E8u), 0x005EB64A);  // 005EB644 call [0x009222E8]
    c.esp = c.esp + 0x4u;  // 005EB64A add esp, 0x04
    c.ecx = c.esp;  // 005EB64D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005EB64F mov [esp+0x18], esp
    Push(c, 0x80B920u);  // 005EB653 push 0x80B920
    CallAt(c, 0x0011EB50, 0x005EB65D);  // 005EB658 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005EB662);  // 005EB65D call 0x005BD800
    c.ecx = c.esp;  // 005EB662 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005EB664 mov [esp+0x18], esp
    Push(c, 0x808F48u);  // 005EB668 push 0x808F48
    CallAt(c, 0x0011EB50, 0x005EB672);  // 005EB66D call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005EB677);  // 005EB672 call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005EB677 add esp, 0x04
    Push(c, 0x80CF58u);  // 005EB67A push 0x80CF58
    c.ecx = c.esp + 0xCu;  // 005EB67F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005EB688);  // 005EB683 call 0x0011EB50
    Push(c, 0x0u);  // 005EB688 push 0x00
    Push(c, 0x0u);  // 005EB68A push 0x00
    Push(c, 0x0u);  // 005EB68C push 0x00
    c.eax = c.esp + 0x14u;  // 005EB68E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005EB692 push 0xD786B4C
    Push(c, c.eax);  // 005EB697 push eax
    W32(c.esp + 0x34u, 0x0u);  // 005EB698 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x005EB6A6);  // 005EB6A0 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005EB6A6 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005EB6A9 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005EB6AC lea ecx, [esp+0x08]
    c.esi = c.eax;  // 005EB6B0 mov esi, eax
    W32(c.esp + 0x20u, c.edi);  // 005EB6B2 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005EB6BB);  // 005EB6B6 call 0x0011D640
    Push(c, 0x0u);  // 005EB6BB push 0x00
    CallAt(c, 0x0011E540, 0x005EB6C2);  // 005EB6BD call 0x0011E540
    LoadSS(c, 0, R32(0x922EACu));  // 005EB6C2 movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x4u;  // 005EB6CA add esp, 0x04
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 005EB6CD movss [esp+0x0C], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 005EB6D3 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005EB6D7 push ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 005EB6D8 movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 005EB6DE mov edx, [esp+0x0C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005EB6E2 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 005EB6E8 mov eax, [esp+0x18]
    Push(c, c.edx);  // 005EB6EC push edx
    Push(c, c.eax);  // 005EB6ED push eax
    Push(c, c.ecx);  // 005EB6EE push ecx
    c.eax = c.esp;  // 005EB6EF mov eax, esp
    W32(c.eax, c.esi);  // 005EB6F1 mov [eax], esi
    CallAt(c, 0x005C7440, 0x005EB6F8);  // 005EB6F3 call 0x005C7440
    Push(c, 0x0u);  // 005EB6F8 push 0x00
    CallAt(c, 0x0011E540, 0x005EB6FF);  // 005EB6FA call 0x0011E540
    c.ecx = R32(0x921EBCu);  // 005EB6FF mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B8u);  // 005EB705 mov eax, [ecx+0x8B8]
    Push(c, c.eax);  // 005EB70B push eax
    CallAt(c, R32(0x922540u), 0x005EB712);  // 005EB70C call [0x00922540]
    Push(c, 0x0u);  // 005EB712 push 0x00
    CallAt(c, 0x0011E540, 0x005EB719);  // 005EB714 call 0x0011E540
    c.esp = c.esp + 0x1Cu;  // 005EB719 add esp, 0x1C
    Push(c, 0x80A2ECu);  // 005EB71C push 0x80A2EC
    c.ecx = c.esp + 0xCu;  // 005EB721 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005EB72A);  // 005EB725 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005EB72A mov edx, [0x00921EBC]
    Push(c, 0x0u);  // 005EB730 push 0x00
    c.edx = c.edx + 0x8ACu;  // 005EB732 add edx, 0x8AC
    Push(c, c.edx);  // 005EB738 push edx
    c.eax = 0x2D36ED4Eu;  // 005EB739 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005EB73E push eax
    c.eax = c.esp + 0x14u;  // 005EB73F lea eax, [esp+0x14]
    Push(c, c.eax);  // 005EB743 push eax
    W32(c.esp + 0x30u, 0x1u);  // 005EB744 mov dword ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x005EB751);  // 005EB74C call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005EB751 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005EB754 lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.edi);  // 005EB758 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005EB761);  // 005EB75C call 0x0011D640
    Push(c, 0x0u);  // 005EB761 push 0x00
    CallAt(c, 0x0011E540, 0x005EB768);  // 005EB763 call 0x0011E540
    c.esi = R32(0x921EBCu);  // 005EB768 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005EB76E mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005EB774 add esi, 0x8AC
    c.esp = c.esp + 0x4u;  // 005EB77A add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 005EB77F jnbe 0x005EB78C
        Push(c, 0x4u);  // 005EB781 push 0x04
        Push(c, 0x1u);  // 005EB783 push 0x01
        c.ecx = c.esi;  // 005EB785 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005EB78C);  // 005EB787 call 0x00015A90
    }
    c.ecx = R32(0x921EBCu);  // 005EB78C mov ecx, [0x00921EBC]
    c.esi = R32(c.esi);  // 005EB792 mov esi, [esi]
    c.edx = R32(c.ecx + 0x864u);  // 005EB794 mov edx, [ecx+0x864]
    W32(c.esi, c.edx);  // 005EB79A mov [esi], edx
    c.esi = R32(0x921EBCu);  // 005EB79C mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005EB7A2 mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005EB7A8 add esi, 0x8AC
    if (c.eax <= 0x1u) {  // 005EB7B1 jnbe 0x005EB7BE
        Push(c, 0x5u);  // 005EB7B3 push 0x05
        Push(c, 0x2u);  // 005EB7B5 push 0x02
        c.ecx = c.esi;  // 005EB7B7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005EB7BE);  // 005EB7B9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005EB7BE mov eax, [esi]
    c.ecx = R32(0x921EBCu);  // 005EB7C0 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x848u);  // 005EB7C6 mov edx, [ecx+0x848]
    c.eax = c.eax + 0x4u;  // 005EB7CC add eax, 0x04
    W32(c.eax, c.edx);  // 005EB7CF mov [eax], edx
    c.esi = R32(0x921EBCu);  // 005EB7D1 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005EB7D7 mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005EB7DD add esi, 0x8AC
    if (c.eax <= 0x2u) {  // 005EB7E6 jnbe 0x005EB7F3
        Push(c, 0x6u);  // 005EB7E8 push 0x06
        Push(c, 0x3u);  // 005EB7EA push 0x03
        c.ecx = c.esi;  // 005EB7EC mov ecx, esi
        CallAt(c, 0x00015A90, 0x005EB7F3);  // 005EB7EE call 0x00015A90
    }
    c.ecx = R32(0x921EBCu);  // 005EB7F3 mov ecx, [0x00921EBC]
    c.eax = R32(c.esi);  // 005EB7F9 mov eax, [esi]
    c.edx = R32(c.ecx + 0x840u);  // 005EB7FB mov edx, [ecx+0x840]
    c.eax = c.eax + 0x8u;  // 005EB801 add eax, 0x08
    Push(c, 0x80C354u);  // 005EB804 push 0x80C354
    c.ecx = c.esp + 0xCu;  // 005EB809 lea ecx, [esp+0x0C]
    W32(c.eax, c.edx);  // 005EB80D mov [eax], edx
    CallAt(c, 0x0011EB50, 0x005EB814);  // 005EB80F call 0x0011EB50
    Push(c, 0x0u);  // 005EB814 push 0x00
    Push(c, 0x0u);  // 005EB816 push 0x00
    Push(c, 0x0u);  // 005EB818 push 0x00
    c.eax = c.esp + 0x14u;  // 005EB81A lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005EB81E push 0xD786B4C
    Push(c, c.eax);  // 005EB823 push eax
    W32(c.esp + 0x34u, 0x2u);  // 005EB824 mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221C4u), 0x005EB832);  // 005EB82C call [0x009221C4]
    Push(c, 0x0u);  // 005EB832 push 0x00
    Push(c, c.eax);  // 005EB834 push eax
    CallAt(c, R32(0x922520u), 0x005EB83B);  // 005EB835 call [0x00922520]
    c.ecx = R32(0x921EBCu);  // 005EB83B mov ecx, [0x00921EBC]
    W32(c.ecx + 0x8A4u, c.eax);  // 005EB841 mov [ecx+0x8A4], eax
    c.esp = c.esp + 0x1Cu;  // 005EB847 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 005EB84A lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.edi);  // 005EB84E mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005EB857);  // 005EB852 call 0x0011D640
    c.esi = R32(0x921EBCu);  // 005EB857 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005EB85D mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005EB863 add esi, 0x8AC
    if (c.eax <= 0x3u) {  // 005EB86C jnbe 0x005EB879
        Push(c, 0x7u);  // 005EB86E push 0x07
        Push(c, 0x4u);  // 005EB870 push 0x04
        c.ecx = c.esi;  // 005EB872 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005EB879);  // 005EB874 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005EB879 mov eax, [esi]
    c.edx = R32(0x921EBCu);  // 005EB87B mov edx, [0x00921EBC]
    c.ecx = R32(c.edx + 0x8A4u);  // 005EB881 mov ecx, [edx+0x8A4]
    c.eax = c.eax + 0xCu;  // 005EB887 add eax, 0x0C
    Push(c, 0x0u);  // 005EB88A push 0x00
    W32(c.eax, c.ecx);  // 005EB88C mov [eax], ecx
    CallAt(c, 0x0011E540, 0x005EB893);  // 005EB88E call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005EB893 add esp, 0x04
    Push(c, 0x80C344u);  // 005EB896 push 0x80C344
    c.ecx = c.esp + 0xCu;  // 005EB89B lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005EB8A4);  // 005EB89F call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005EB8A4 mov esi, [0x00921EBC]
    Push(c, c.ecx);  // 005EB8AA push ecx
    c.edx = c.esp + 0xCu;  // 005EB8AB lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 005EB8AF mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005EB8B1 mov [esp+0x18], esp
    Push(c, c.edx);  // 005EB8B5 push edx
    W32(c.esp + 0x28u, 0x3u);  // 005EB8B6 mov dword ptr [esp+0x28], 0x03
    c.esi = c.esi + 0x8A4u;  // 005EB8BE add esi, 0x8A4
    CallAt(c, 0x0011D5E0, 0x005EB8C9);  // 005EB8C4 call 0x0011D5E0
    c.eax = R32(c.esi);  // 005EB8C9 mov eax, [esi]
    Push(c, c.eax);  // 005EB8CB push eax
    CallAt(c, R32(0x922D2Cu), 0x005EB8D2);  // 005EB8CC call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005EB8D2 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 005EB8D5 lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.edi);  // 005EB8D9 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005EB8E2);  // 005EB8DD call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005EB8E2 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005EB8E7 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x8A4u);  // 005EB8ED mov eax, [eax+0x8A4]
    Push(c, c.ecx);  // 005EB8F3 push ecx
    Push(c, c.eax);  // 005EB8F4 push eax
    CallAt(c, R32(0x92268Cu), 0x005EB8FB);  // 005EB8F5 call [0x0092268C]
    c.ecx = R32(0x921EBCu);  // 005EB8FB mov ecx, [0x00921EBC]
    c.esi = R32(c.ecx + 0x8A4u);  // 005EB901 mov esi, [ecx+0x8A4]
    Push(c, 0xCu);  // 005EB907 push 0x0C
    CallAt(c, R32(0x922928u), 0x005EB90F);  // 005EB909 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005EB90F add esp, 0x0C
    if (c.eax != 0) {  // 005EB914 jz 0x005EB928
        W32(c.eax, 0x7F5BA0u);  // 005EB916 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005EB91C mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 005EB923 mov [eax+0x08], esi
        goto loc_005EB92A;  // 005EB926 jmp 0x005EB92A
    }
    c.eax = 0u;  // 005EB928 xor eax, eax
loc_005EB92A:
    Push(c, 0x0u);  // 005EB92A push 0x00
    Push(c, c.eax);  // 005EB92C push eax
    Push(c, c.esi);  // 005EB92D push esi
    Push(c, 0x0u);  // 005EB92E push 0x00
    Push(c, 0x0u);  // 005EB930 push 0x00
    Push(c, 0x0u);  // 005EB932 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005EB93A);  // 005EB934 call [0x0092216C]
    Push(c, 0x0u);  // 005EB93A push 0x00
    CallAt(c, 0x0011E540, 0x005EB941);  // 005EB93C call 0x0011E540
    c.esp = c.esp + 0x18u;  // 005EB941 add esp, 0x18
    c.ecx = c.esp;  // 005EB944 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005EB946 mov [esp+0x18], esp
    Push(c, 0x834B10u);  // 005EB94A push 0x834B10
    CallAt(c, 0x0011EB50, 0x005EB954);  // 005EB94F call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005EB959);  // 005EB954 call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005EB959 add esp, 0x04
    Push(c, 0x82DDA8u);  // 005EB95C push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 005EB961 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EB96A);  // 005EB965 call 0x0011EB50
    Push(c, 0x80A7D0u);  // 005EB96A push 0x80A7D0
    c.ecx = c.esp + 0xCu;  // 005EB96F lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0x4u);  // 005EB973 mov dword ptr [esp+0x24], 0x04
    CallAt(c, 0x0011EB50, 0x005EB980);  // 005EB97B call 0x0011EB50
    Push(c, 0x0u);  // 005EB980 push 0x00
    Push(c, 0x0u);  // 005EB982 push 0x00
    c.edx = c.esp + 0x14u;  // 005EB984 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005EB988 push edx
    c.eax = c.esp + 0x14u;  // 005EB989 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005EB98D push eax
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 005EB98E mov byte ptr [esp+0x30], 0x05
    CallAt(c, R32(0x9221CCu), 0x005EB999);  // 005EB993 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005EB999 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 005EB99E mov [esp+0x10], eax
    if (ua == ub) {  // 005EB9A2 jnz 0x005EB9AC
        W32(c.esp + 0x10u, 0x0u);  // 005EB9A4 mov dword ptr [esp+0x10], 0x00
    }
    c.ecx = c.esp + 0x8u;  // 005EB9AC lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t(0x4u));  // 005EB9B0 mov byte ptr [esp+0x20], 0x04
    CallAt(c, 0x0011D640, 0x005EB9BA);  // 005EB9B5 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005EB9BA lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.edi);  // 005EB9BE mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005EB9C7);  // 005EB9C2 call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005EB9C7 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x864u);  // 005EB9CD mov eax, [ecx+0x864]
    c.edx = c.esp + 0x10u;  // 005EB9D3 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005EB9D7 push edx
    Push(c, c.eax);  // 005EB9D8 push eax
    CallAt(c, R32(0x922688u), 0x005EB9DF);  // 005EB9D9 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005EB9DF add esp, 0x08
    Push(c, 0x808E80u);  // 005EB9E2 push 0x808E80
    c.ecx = c.esp + 0x10u;  // 005EB9E7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EB9F0);  // 005EB9EB call 0x0011EB50
    Push(c, 0x0u);  // 005EB9F0 push 0x00
    Push(c, 0x0u);  // 005EB9F2 push 0x00
    Push(c, 0x0u);  // 005EB9F4 push 0x00
    c.eax = c.esp + 0x18u;  // 005EB9F6 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005EB9FA push 0xD786B4C
    Push(c, c.eax);  // 005EB9FF push eax
    W32(c.esp + 0x34u, 0x6u);  // 005EBA00 mov dword ptr [esp+0x34], 0x06
    CallAt(c, R32(0x9221C4u), 0x005EBA0E);  // 005EBA08 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005EBA0E add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005EBA11 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005EBA15 mov esi, eax
    W32(c.esp + 0x20u, c.edi);  // 005EBA17 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005EBA20);  // 005EBA1B call 0x0011D640
    Push(c, 0x808E6Cu);  // 005EBA20 push 0x808E6C
    c.ecx = c.esp + 0x10u;  // 005EBA25 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EBA2E);  // 005EBA29 call 0x0011EB50
    Push(c, 0x808E5Cu);  // 005EBA2E push 0x808E5C
    c.ecx = c.esp + 0x18u;  // 005EBA33 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0x7u);  // 005EBA37 mov dword ptr [esp+0x24], 0x07
    CallAt(c, 0x0011EB50, 0x005EBA44);  // 005EBA3F call 0x0011EB50
    Push(c, c.eax);  // 005EBA44 push eax
    W8(c.esp + 0x24u, uint8_t(0x8u));  // 005EBA45 mov byte ptr [esp+0x24], 0x08
    CallAt(c, R32(0x922494u), 0x005EBA50);  // 005EBA4A call [0x00922494]
    Push(c, c.eax);  // 005EBA50 push eax
    c.ecx = c.esp + 0x14u;  // 005EBA51 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EBA55 push ecx
    Push(c, c.esi);  // 005EBA56 push esi
    CallAt(c, R32(0x922548u), 0x005EBA5D);  // 005EBA57 call [0x00922548]
    c.esp = c.esp + 0x10u;  // 005EBA5D add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005EBA60 lea ecx, [esp+0x14]
    W8(c.esp + 0x20u, uint8_t(0x7u));  // 005EBA64 mov byte ptr [esp+0x20], 0x07
    CallAt(c, 0x0011D640, 0x005EBA6E);  // 005EBA69 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005EBA6E lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.edi);  // 005EBA72 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005EBA7B);  // 005EBA76 call 0x0011D640
    Push(c, c.esi);  // 005EBA7B push esi
    CallAt(c, R32(0x922564u), 0x005EBA82);  // 005EBA7C call [0x00922564]
    CallAt(c, 0x005D6620, 0x005EBA87);  // 005EBA82 call 0x005D6620
    c.ecx = c.esp;  // 005EBA87 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005EBA89 mov [esp+0x18], esp
    Push(c, 0x80B854u);  // 005EBA8D push 0x80B854
    CallAt(c, 0x0011EB50, 0x005EBA97);  // 005EBA92 call 0x0011EB50
    CallAt(c, 0x005C8930, 0x005EBA9C);  // 005EBA97 call 0x005C8930
    c.eax = R32(0x921EBCu);  // 005EBA9C mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005EBAA1 add esp, 0x04
    if (c.eax != 0) {  // 005EBAA6 jz 0x005EBAAD
        c.eax = c.eax + 0x4u;  // 005EBAA8 add eax, 0x04
        goto loc_005EBAAF;  // 005EBAAB jmp 0x005EBAAF
    }
    c.eax = 0u;  // 005EBAAD xor eax, eax
loc_005EBAAF:
    LoadSS(c, 0, R32(0x7F8190u));  // 005EBAAF movss xmm0, dword ptr [0x007F8190]
    c.esi = R32(c.eax);  // 005EBAB7 mov esi, [eax]
    Push(c, 0x10u);  // 005EBAB9 push 0x10
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005EBABB movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x005EBAC7);  // 005EBAC1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005EBAC7 add esp, 0x04
    if (c.eax != 0) {  // 005EBACC jz 0x005EBAE7
        c.edx = R32(c.esp + 0x14u);  // 005EBACE mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A70u);  // 005EBAD2 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x5BE1B0u);  // 005EBAD8 mov dword ptr [eax+0x04], 0x5BE1B0
        W32(c.eax + 0x8u, c.esi);  // 005EBADF mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 005EBAE2 mov [eax+0x0C], edx
        goto loc_005EBAE9;  // 005EBAE5 jmp 0x005EBAE9
    }
    c.eax = 0u;  // 005EBAE7 xor eax, eax
loc_005EBAE9:
    Push(c, 0x0u);  // 005EBAE9 push 0x00
    Push(c, c.eax);  // 005EBAEB push eax
    Push(c, c.esi);  // 005EBAEC push esi
    Push(c, 0x0u);  // 005EBAED push 0x00
    Push(c, 0x0u);  // 005EBAEF push 0x00
    Push(c, 0x0u);  // 005EBAF1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005EBAF9);  // 005EBAF3 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005EBAF9 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005EBAFE add esp, 0x18
    if (c.eax != 0) {  // 005EBB03 jz 0x005EBB0A
        c.eax = c.eax + 0x4u;  // 005EBB05 add eax, 0x04
        goto loc_005EBB0C;  // 005EBB08 jmp 0x005EBB0C
    }
    c.eax = 0u;  // 005EBB0A xor eax, eax
loc_005EBB0C:
    c.esi = R32(c.eax);  // 005EBB0C mov esi, [eax]
    Push(c, 0xCu);  // 005EBB0E push 0x0C
    CallAt(c, R32(0x922928u), 0x005EBB16);  // 005EBB10 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005EBB16 add esp, 0x04
    if (c.eax != 0) {  // 005EBB1B jz 0x005EBB2F
        W32(c.eax, 0x7F5BA0u);  // 005EBB1D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E9C80u);  // 005EBB23 mov dword ptr [eax+0x04], 0x5E9C80
        W32(c.eax + 0x8u, c.esi);  // 005EBB2A mov [eax+0x08], esi
        goto loc_005EBB31;  // 005EBB2D jmp 0x005EBB31
    }
    c.eax = 0u;  // 005EBB2F xor eax, eax
loc_005EBB31:
    Push(c, 0x0u);  // 005EBB31 push 0x00
    Push(c, c.eax);  // 005EBB33 push eax
    Push(c, c.esi);  // 005EBB34 push esi
    Push(c, 0x0u);  // 005EBB35 push 0x00
    Push(c, 0x0u);  // 005EBB37 push 0x00
    Push(c, 0x0u);  // 005EBB39 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005EBB41);  // 005EBB3B call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 005EBB41 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 005EBB45 add esp, 0x18
    c.edi = Pop(c);  // 005EBB48 pop edi
    W32(c.fs_base, c.ecx);  // 005EBB49 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005EBB50 pop esi
    c.esp = c.esp + 0x1Cu;  // 005EBB51 add esp, 0x1C
    return Ret(c);  // 005EBB54 ret
}

// BroLvl_gela_Event8Start (005F3BB0): calls the script interface's GScr_GetEntArray ("trig_evnt08_start"), Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_MVT_04_LetsGo"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitFrames, BroLvl_gela_Call, the script interface's GScr_MoveTo, the script interface's GScr_ConnectPaths, Scr_GetEntArray ("event6_parker_battle"), DynArray_Resize, the script interface's GScr_IsSentient, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's GScr_DoDamage, the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "jl19"), the script interface's GScr_SetGoalNode, Scr_StartThread_ent_str_PROLOGUE ("event6_parker_battle"), Scr_Free (notify hashes 0xFFFFFFFF, 0xD5091239, 0xC54429A9, 0x3F800000, 0x461C4000, 0xD509123E); threads of BroScr_StopManagerEntsByName_3; in an SEH frame, its script strings released
void BroLvl_gela_Event8Start(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005F3BB0 push 0xFFFFFFFF
    Push(c, 0x3523F9u);  // 005F3BB2 push 0x3523F9
    c.eax = R32(c.fs_base);  // 005F3BB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F3BBD push eax
    W32(c.fs_base, c.esp);  // 005F3BBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 005F3BC5 sub esp, 0x2C
    Push(c, c.ebx);  // 005F3BC8 push ebx
    Push(c, c.ebp);  // 005F3BC9 push ebp
    Push(c, c.esi);  // 005F3BCA push esi
    Push(c, c.edi);  // 005F3BCB push edi
    Push(c, 0x808CFCu);  // 005F3BCC push 0x808CFC
    c.ecx = c.esp + 0x14u;  // 005F3BD1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F3BDA);  // 005F3BD5 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 005F3BDA mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005F3BDF push eax
    Push(c, c.ecx);  // 005F3BE0 push ecx
    c.ebx = 0u;  // 005F3BE1 xor ebx, ebx
    W32(c.esp + 0x24u, c.esp);  // 005F3BE3 mov [esp+0x24], esp
    c.esi = c.esp;  // 005F3BE7 mov esi, esp
    Push(c, c.ebx);  // 005F3BE9 push ebx
    Push(c, c.ebx);  // 005F3BEA push ebx
    Push(c, c.ebx);  // 005F3BEB push ebx
    c.eax = c.esp + 0x24u;  // 005F3BEC lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005F3BF0 push 0xD786B4C
    Push(c, c.eax);  // 005F3BF5 push eax
    W32(c.esp + 0x60u, c.ebx);  // 005F3BF6 mov [esp+0x60], ebx
    CallAt(c, R32(0x9221C4u), 0x005F3C00);  // 005F3BFA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005F3C00 add esp, 0x14
    W32(c.esi, c.eax);  // 005F3C03 mov [esi], eax
    CallAt(c, 0x0011E570, 0x005F3C0A);  // 005F3C05 call 0x0011E570
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005F3C0A or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 005F3C0D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005F3C10 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebp);  // 005F3C14 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x005F3C1D);  // 005F3C18 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005F3C1D mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005F3C24 jz 0x005F3C2B
        c.eax = c.eax + 0x4u;  // 005F3C26 add eax, 0x04
        goto loc_005F3C2D;  // 005F3C29 jmp 0x005F3C2D
    }
    c.eax = 0u;  // 005F3C2B xor eax, eax
loc_005F3C2D:
    c.eax = R32(c.eax);  // 005F3C2D mov eax, [eax]
    Push(c, 0xD5091239u);  // 005F3C2F push 0xD5091239
    Push(c, c.eax);  // 005F3C34 push eax
    CallAt(c, R32(0x9221A4u), 0x005F3C3B);  // 005F3C35 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005F3C3B add esp, 0x08
    Push(c, 0x80A924u);  // 005F3C3E push 0x80A924
    c.ecx = c.esp + 0x14u;  // 005F3C43 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F3C4C);  // 005F3C47 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005F3C4C mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x864u);  // 005F3C52 mov eax, [ecx+0x864]
    Push(c, c.ebx);  // 005F3C58 push ebx
    Push(c, c.ebx);  // 005F3C59 push ebx
    c.edx = c.esp + 0x18u;  // 005F3C5A lea edx, [esp+0x18]
    Push(c, c.edx);  // 005F3C5E push edx
    Push(c, c.eax);  // 005F3C5F push eax
    W32(c.esp + 0x54u, 0x1u);  // 005F3C60 mov dword ptr [esp+0x54], 0x01
    CallAt(c, R32(0x92220Cu), 0x005F3C6E);  // 005F3C68 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F3C6E add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005F3C71 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebp);  // 005F3C75 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x005F3C7E);  // 005F3C79 call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005F3C7E mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x1Cu;  // 005F3C84 lea eax, [esp+0x1C]
    c.edi = 0x73629B4u;  // 005F3C88 mov edi, 0x73629B4
    Push(c, c.eax);  // 005F3C8D push eax
    c.ecx = c.ecx + 0x19Cu;  // 005F3C8E add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 005F3C94 mov [esp+0x14], edi
    W32(c.esp + 0x20u, 0xC54429A9u);  // 005F3C98 mov dword ptr [esp+0x20], 0xC54429A9
    CallAt(c, 0x004641E0, 0x005F3CA5);  // 005F3CA0 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 005F3CA5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005F3CA9 push ecx
    c.esi = c.eax;  // 005F3CAA mov esi, eax
    c.edx = c.esp + 0x20u;  // 005F3CAC lea edx, [esp+0x20]
    Push(c, c.edx);  // 005F3CB0 push edx
    c.ecx = c.esi;  // 005F3CB1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005F3CB8);  // 005F3CB3 call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 005F3CB8 mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x1Cu);  // 005F3CBB mov ecx, [esp+0x1C]
    if (c.ecx == c.eax) {  // 005F3CC1 jnz 0x005F3CDE
        c.eax = c.esp + 0x1Cu;  // 005F3CC3 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 005F3CC7 push eax
        c.ecx = c.esp + 0x14u;  // 005F3CC8 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005F3CCC push ecx
        c.ecx = c.esi;  // 005F3CCD mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 005F3CCF mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.ebx);  // 005F3CD3 mov [esp+0x28], ebx
        CallAt(c, 0x004608A0, 0x005F3CDC);  // 005F3CD7 call 0x004608A0
        c.ecx = R32(c.eax);  // 005F3CDC mov ecx, [eax]
    }
    c.edx = R32(0x8C98B4u);  // 005F3CDE mov edx, [0x008C98B4]
    Push(c, 0x1u);  // 005F3CE4 push 0x01
    W32(c.ecx + 0xCu, c.edx);  // 005F3CE6 mov [ecx+0x0C], edx
    CallAt(c, 0x0011E540, 0x005F3CEE);  // 005F3CE9 call 0x0011E540
    c.ecx = R32(0x921EBCu);  // 005F3CEE mov ecx, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F3CF4 add esp, 0x04
    if (c.ecx != c.ebx) {  // 005F3CF9 jz 0x005F3D00
        c.edx = c.ecx + 0x4u;  // 005F3CFB lea edx, [ecx+0x04]
        goto loc_005F3D02;  // 005F3CFE jmp 0x005F3D02
    }
    c.edx = 0u;  // 005F3D00 xor edx, edx
loc_005F3D02:
    c.eax = c.edi;  // 005F3D02 mov eax, edi
    Push(c, c.eax);  // 005F3D04 push eax
    Push(c, c.ecx);  // 005F3D05 push ecx
    c.ecx = R32(c.ecx + 0x864u);  // 005F3D06 mov ecx, [ecx+0x864]
    c.eax = c.esp;  // 005F3D0C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005F3D0E mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 005F3D12 mov [eax], ecx
    c.edx = R32(c.edx);  // 005F3D14 mov edx, [edx]
    Push(c, c.ecx);  // 005F3D16 push ecx
    c.eax = c.esp;  // 005F3D17 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005F3D19 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 005F3D1D mov [eax], edx
    CallAt(c, 0x005DBD90, 0x005F3D24);  // 005F3D1F call 0x005DBD90
    c.xmm[0] = X86Xmm{};  // 005F3D24 xorps xmm0, xmm0
    c.eax = R32(0x921EBCu);  // 005F3D27 mov eax, [0x00921EBC]
    Push(c, c.ebx);  // 005F3D2C push ebx
    Push(c, c.ebx);  // 005F3D2D push ebx
    Push(c, 0x3F800000u);  // 005F3D2E push 0x3F800000
    c.ecx = c.esp + 0x34u;  // 005F3D33 lea ecx, [esp+0x34]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005F3D37 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005F3D3D movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005F3D43 movss [esp+0x3C], xmm0
    c.eax = R32(c.eax + 0x8C8u);  // 005F3D49 mov eax, [eax+0x8C8]
    Push(c, c.ecx);  // 005F3D4F push ecx
    Push(c, c.eax);  // 005F3D50 push eax
    CallAt(c, R32(0x922794u), 0x005F3D57);  // 005F3D51 call [0x00922794]
    c.edx = R32(0x921EBCu);  // 005F3D57 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8C8u);  // 005F3D5D mov eax, [edx+0x8C8]
    Push(c, c.eax);  // 005F3D63 push eax
    CallAt(c, R32(0x922574u), 0x005F3D6A);  // 005F3D64 call [0x00922574]
    c.esp = c.esp + 0x24u;  // 005F3D6A add esp, 0x24
    W32(c.esp + 0x30u, c.ebx);  // 005F3D6D mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 005F3D71 mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 005F3D75 mov [esp+0x38], ebx
    Push(c, 0x80D2A8u);  // 005F3D79 push 0x80D2A8
    c.ecx = c.esp + 0x14u;  // 005F3D7E lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, 0x2u);  // 005F3D82 mov dword ptr [esp+0x48], 0x02
    CallAt(c, 0x0011EB50, 0x005F3D8F);  // 005F3D8A call 0x0011EB50
    Push(c, c.ebx);  // 005F3D8F push ebx
    c.ecx = c.esp + 0x34u;  // 005F3D90 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005F3D94 push ecx
    c.eax = 0x2D36ED4Eu;  // 005F3D95 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005F3D9A push eax
    c.edx = c.esp + 0x1Cu;  // 005F3D9B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005F3D9F push edx
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 005F3DA0 mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011F5D0, 0x005F3DAA);  // 005F3DA5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005F3DAA add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005F3DAD lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 005F3DB1 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x005F3DBB);  // 005F3DB6 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 005F3DBB mov ecx, [esp+0x38]
    c.eax = 0u;  // 005F3DBF xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005F3DC3 setnle al
    if (c.eax == c.ebx) goto loc_005F3EE4;  // 005F3DC8 jz 0x005F3EE4
    c.edi = 0u;  // 005F3DCE xor edi, edi
    c.esi = 0x1u;  // 005F3DD0 mov esi, 0x01
loc_005F3DD5:
    c.ebp = c.esi - 0x1u;  // 005F3DD5 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 005F3DDA jnb 0x005F3DE4
        c.eax = R32(c.esp + 0x30u);  // 005F3DDC mov eax, [esp+0x30]
        c.eax = c.eax + c.edi;  // 005F3DE0 add eax, edi
        goto loc_005F3DF9;  // 005F3DE2 jmp 0x005F3DF9
    }
    c.ecx = c.esi + 0x3u;  // 005F3DE4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005F3DE7 push ecx
    Push(c, c.esi);  // 005F3DE8 push esi
    c.ecx = c.esp + 0x38u;  // 005F3DE9 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x005F3DF2);  // 005F3DED call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 005F3DF2 mov edx, [esp+0x30]
    c.eax = c.edi + c.edx * 1;  // 005F3DF6 lea eax, [edi+edx*1]
loc_005F3DF9:
    c.eax = R32(c.eax);  // 005F3DF9 mov eax, [eax]
    Push(c, c.eax);  // 005F3DFB push eax
    CallAt(c, R32(0x922220u), 0x005F3E02);  // 005F3DFC call [0x00922220]
    c.esp = c.esp + 0x4u;  // 005F3E02 add esp, 0x04
    if (c.eax == 0) goto loc_005F3EC7;  // 005F3E07 jz 0x005F3EC7
    if (c.ebp < R32(c.esp + 0x38u)) {  // 005F3E11 jnb 0x005F3E1B
        c.eax = R32(c.esp + 0x30u);  // 005F3E13 mov eax, [esp+0x30]
        c.eax = c.eax + c.edi;  // 005F3E17 add eax, edi
        goto loc_005F3E30;  // 005F3E19 jmp 0x005F3E30
    }
    c.ecx = c.esi + 0x3u;  // 005F3E1B lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005F3E1E push ecx
    Push(c, c.esi);  // 005F3E1F push esi
    c.ecx = c.esp + 0x38u;  // 005F3E20 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x005F3E29);  // 005F3E24 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 005F3E29 mov edx, [esp+0x30]
    c.eax = c.edi + c.edx * 1;  // 005F3E2D lea eax, [edi+edx*1]
loc_005F3E30:
    c.eax = R32(c.eax);  // 005F3E30 mov eax, [eax]
    Push(c, c.eax);  // 005F3E32 push eax
    CallAt(c, R32(0x922210u), 0x005F3E39);  // 005F3E33 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005F3E39 add esp, 0x04
    if (c.eax == 0) goto loc_005F3EC7;  // 005F3E3E jz 0x005F3EC7
    if (c.ebp < R32(c.esp + 0x38u)) {  // 005F3E48 jnb 0x005F3E52
        c.eax = R32(c.esp + 0x30u);  // 005F3E4A mov eax, [esp+0x30]
        c.eax = c.eax + c.edi;  // 005F3E4E add eax, edi
        goto loc_005F3E67;  // 005F3E50 jmp 0x005F3E67
    }
    c.ecx = c.esi + 0x3u;  // 005F3E52 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005F3E55 push ecx
    Push(c, c.esi);  // 005F3E56 push esi
    c.ecx = c.esp + 0x38u;  // 005F3E57 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x005F3E60);  // 005F3E5B call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 005F3E60 mov edx, [esp+0x30]
    c.eax = c.edi + c.edx * 1;  // 005F3E64 lea eax, [edi+edx*1]
loc_005F3E67:
    c.eax = R32(c.eax);  // 005F3E67 mov eax, [eax]
    Push(c, c.eax);  // 005F3E69 push eax
    c.ecx = c.esp + 0x14u;  // 005F3E6A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F3E6E push ecx
    CallAt(c, R32(0x922B20u), 0x005F3E75);  // 005F3E6F call [0x00922B20]
    c.edx = R32(c.eax);  // 005F3E75 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 005F3E77 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 005F3E7B mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 005F3E7E mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 005F3E82 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x40u);  // 005F3E85 mov eax, [esp+0x40]
    c.esp = c.esp + 0x8u;  // 005F3E89 add esp, 0x08
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x24u, c.edx);  // 005F3E8E mov [esp+0x24], edx
    if (ua < ub) {  // 005F3E92 jnb 0x005F3E9C
        c.eax = R32(c.esp + 0x30u);  // 005F3E94 mov eax, [esp+0x30]
        c.eax = c.eax + c.edi;  // 005F3E98 add eax, edi
        goto loc_005F3EB1;  // 005F3E9A jmp 0x005F3EB1
    }
    c.ecx = c.esi + 0x3u;  // 005F3E9C lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005F3E9F push ecx
    Push(c, c.esi);  // 005F3EA0 push esi
    c.ecx = c.esp + 0x38u;  // 005F3EA1 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x005F3EAA);  // 005F3EA5 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 005F3EAA mov edx, [esp+0x30]
    c.eax = c.edi + c.edx * 1;  // 005F3EAE lea eax, [edi+edx*1]
loc_005F3EB1:
    c.eax = R32(c.eax);  // 005F3EB1 mov eax, [eax]
    c.ecx = c.esp + 0x1Cu;  // 005F3EB3 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005F3EB7 push ecx
    Push(c, 0x461C4000u);  // 005F3EB8 push 0x461C4000
    Push(c, c.eax);  // 005F3EBD push eax
    CallAt(c, R32(0x922558u), 0x005F3EC4);  // 005F3EBE call [0x00922558]
    c.esp = c.esp + 0xCu;  // 005F3EC4 add esp, 0x0C
loc_005F3EC7:
    c.ecx = R32(c.esp + 0x38u);  // 005F3EC7 mov ecx, [esp+0x38]
    c.esi = c.esi + 1u;  // 005F3ECB inc esi
    c.eax = 0u;  // 005F3ECC xor eax, eax
    c.edi = c.edi + 0x4u;  // 005F3ECE add edi, 0x04
    c.edx = c.esi - 0x1u;  // 005F3ED1 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 005F3ED6 setl al
    if (c.eax != c.ebx) goto loc_005F3DD5;  // 005F3EDB jnz 0x005F3DD5
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005F3EE1 or ebp, 0xFFFFFFFF
loc_005F3EE4:
    c.eax = R32(0x921EBCu);  // 005F3EE4 mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005F3EEB jz 0x005F3EF2
        c.eax = c.eax + 0x4u;  // 005F3EED add eax, 0x04
        goto loc_005F3EF4;  // 005F3EF0 jmp 0x005F3EF4
    }
    c.eax = 0u;  // 005F3EF2 xor eax, eax
loc_005F3EF4:
    c.eax = R32(c.eax);  // 005F3EF4 mov eax, [eax]
    Push(c, 0xD509123Eu);  // 005F3EF6 push 0xD509123E
    Push(c, c.eax);  // 005F3EFB push eax
    CallAt(c, R32(0x9221A4u), 0x005F3F02);  // 005F3EFC call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005F3F02 add esp, 0x08
    Push(c, 0x82DDA8u);  // 005F3F05 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 005F3F0A lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F3F13);  // 005F3F0E call 0x0011EB50
    Push(c, 0x80D2A0u);  // 005F3F13 push 0x80D2A0
    c.ecx = c.esp + 0x14u;  // 005F3F18 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 005F3F1C mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011EB50, 0x005F3F26);  // 005F3F21 call 0x0011EB50
    Push(c, c.ebx);  // 005F3F26 push ebx
    Push(c, c.ebx);  // 005F3F27 push ebx
    c.eax = c.esp + 0x24u;  // 005F3F28 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005F3F2C push eax
    c.ecx = c.esp + 0x1Cu;  // 005F3F2D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005F3F31 push ecx
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 005F3F32 mov byte ptr [esp+0x54], 0x05
    CallAt(c, R32(0x9221CCu), 0x005F3F3D);  // 005F3F37 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005F3F3D add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x28u, c.eax);  // 005F3F42 mov [esp+0x28], eax
    if (ua == ub) {  // 005F3F46 jnz 0x005F3F4C
        W32(c.esp + 0x28u, c.ebx);  // 005F3F48 mov [esp+0x28], ebx
    }
    c.ecx = c.esp + 0x10u;  // 005F3F4C lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 005F3F50 mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D640, 0x005F3F5A);  // 005F3F55 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005F3F5A lea ecx, [esp+0x1C]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 005F3F5E mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x005F3F68);  // 005F3F63 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005F3F68 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005F3F6E mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x28u;  // 005F3F74 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005F3F78 push ecx
    Push(c, c.eax);  // 005F3F79 push eax
    CallAt(c, R32(0x922618u), 0x005F3F80);  // 005F3F7A call [0x00922618]
    c.eax = R32(0x921EBCu);  // 005F3F80 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005F3F85 add esp, 0x08
    if (c.eax != c.ebx) {  // 005F3F8A jz 0x005F3F91
        c.esi = c.eax + 0x4u;  // 005F3F8C lea esi, [eax+0x04]
        goto loc_005F3F93;  // 005F3F8F jmp 0x005F3F93
    }
    c.esi = 0u;  // 005F3F91 xor esi, esi
loc_005F3F93:
    Push(c, 0x80D2A8u);  // 005F3F93 push 0x80D2A8
    c.ecx = c.esp + 0x30u;  // 005F3F98 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x005F3FA1);  // 005F3F9C call 0x0011EB50
    c.edx = R32(c.esi);  // 005F3FA1 mov edx, [esi]
    Push(c, c.eax);  // 005F3FA3 push eax
    Push(c, c.ecx);  // 005F3FA4 push ecx
    c.eax = c.esp;  // 005F3FA5 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005F3FA7 mov [esp+0x24], esp
    Push(c, 0x13C0D0u);  // 005F3FAB push 0x13C0D0
    Push(c, c.ebx);  // 005F3FB0 push ebx
    Push(c, c.ebx);  // 005F3FB1 push ebx
    Push(c, c.ebx);  // 005F3FB2 push ebx
    Push(c, c.ebx);  // 005F3FB3 push ebx
    W8(c.esp + 0x60u, uint8_t(0x6u));  // 005F3FB4 mov byte ptr [esp+0x60], 0x06
    W32(c.eax, c.edx);  // 005F3FB9 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x005F3FC0);  // 005F3FBB call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005F3FC0 add esp, 0x1C
    c.ecx = c.esp + 0x2Cu;  // 005F3FC3 lea ecx, [esp+0x2C]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 005F3FC7 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x005F3FD1);  // 005F3FCC call 0x0011D640
    c.eax = R32(c.esp + 0x30u);  // 005F3FD1 mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x44u, c.ebp);  // 005F3FD7 mov [esp+0x44], ebp
    if (ua != ub) {  // 005F3FDB jz 0x005F3FE6
        Push(c, c.eax);  // 005F3FDD push eax
        CallAt(c, 0x002F5E10, 0x005F3FE3);  // 005F3FDE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005F3FE3 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 005F3FE6 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 005F3FEA pop edi
    c.esi = Pop(c);  // 005F3FEB pop esi
    c.ebp = Pop(c);  // 005F3FEC pop ebp
    W32(c.fs_base, c.ecx);  // 005F3FED mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005F3FF4 pop ebx
    c.esp = c.esp + 0x38u;  // 005F3FF5 add esp, 0x38
    return Ret(c);  // 005F3FF8 ret
}

// BroLvl_gela_DynArray_Resize_SetEntFlag4000000_targetname (005F7D3D): calls DynArray_Resize, the script interface's GScr_SetEntFlag4000000, the script interface's GScr_PlayerAllowPmFlag200000, the script interface's GScr_PlayerAllowPmFlag100000, the script interface's GScr_PlayerAllowPmFlag80000, the script interface's Client_SetFlag400000, the script interface's Client_SetFlag800000, Scr_WaitFrames, the script interface's GScr_GetVehicleNode ("targetname", "path_evnt01_DukwB"), the script interface's GScr_GetEntArray ("entDukw_evnt01_B"), Scr_WaitFrames, the script interface's GScr_Vehicle_AttachPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_Vehicle_StartPath (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("entDukw_evnt01_C"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's GScr_GetEntArray ("pos_event01_dukwC"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_gela_DukwGunnerDrone, BroLvl_gela_DroneMuzzleUntilEnd, BroLvl_gela_DukwProp; in an SEH frame, its script strings released
void BroLvl_gela_DynArray_Resize_SetEntFlag4000000_targetname(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx;  // 005F7D3D lea ecx, [ecx]
loc_005F7D40:
    c.eax = R32(c.ebp + 0x8B4u);  // 005F7D40 mov eax, [ebp+0x8B4]
    c.ebp = c.ebp + 0x8ACu;  // 005F7D46 add ebp, 0x8AC
    if (c.ebx < c.eax) {  // 005F7D4E jnb 0x005F7D58
        c.eax = R32(c.ebp);  // 005F7D50 mov eax, [ebp]
        c.eax = c.eax + c.ebx * 4;  // 005F7D53 lea eax, [eax+ebx*4]
        goto loc_005F7D6D;  // 005F7D56 jmp 0x005F7D6D
    }
    c.eax = c.ebx + 0x1u;  // 005F7D58 lea eax, [ebx+0x01]
    c.ecx = c.eax + 0x3u;  // 005F7D5B lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005F7D5E push ecx
    Push(c, c.eax);  // 005F7D5F push eax
    c.ecx = c.ebp;  // 005F7D60 mov ecx, ebp
    CallAt(c, 0x00015A90, 0x005F7D67);  // 005F7D62 call 0x00015A90
    c.edx = R32(c.ebp);  // 005F7D67 mov edx, [ebp]
    c.eax = c.edx + c.ebx * 4;  // 005F7D6A lea eax, [edx+ebx*4]
loc_005F7D6D:
    c.eax = R32(c.eax);  // 005F7D6D mov eax, [eax]
    Push(c, c.eax);  // 005F7D6F push eax
    CallAt(c, R32(0x922A40u), 0x005F7D76);  // 005F7D70 call [0x00922A40]
    c.ebp = R32(0x921EBCu);  // 005F7D76 mov ebp, [0x00921EBC]
    c.eax = R32(c.ebp + 0x8B4u);  // 005F7D7C mov eax, [ebp+0x8B4]
    c.esp = c.esp + 0x4u;  // 005F7D82 add esp, 0x04
    c.ecx = 0u;  // 005F7D85 xor ecx, ecx
    c.ebx = c.ebx + 1u;  // 005F7D87 inc ebx
    SetLow8(c.ecx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 005F7D8A setl cl
    c.eax = c.ecx;  // 005F7D8D mov eax, ecx
    if (c.eax != 0) goto loc_005F7D40;  // 005F7D91 jnz 0x005F7D40
    c.ebp = R32(c.ebp + 0x7F8u);  // 005F7D93 mov ebp, [ebp+0x7F8]
    Push(c, 0x0u);  // 005F7D99 push 0x00
    Push(c, c.ebp);  // 005F7D9B push ebp
    CallAt(c, R32(0x922828u), 0x005F7DA2);  // 005F7D9C call [0x00922828]
    c.edx = R32(0x921EBCu);  // 005F7DA2 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005F7DA8 mov eax, [edx+0x7F8]
    Push(c, 0x1u);  // 005F7DAE push 0x01
    Push(c, c.eax);  // 005F7DB0 push eax
    CallAt(c, R32(0x922824u), 0x005F7DB7);  // 005F7DB1 call [0x00922824]
    c.eax = R32(0x921EBCu);  // 005F7DB7 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005F7DBC mov eax, [eax+0x7F8]
    Push(c, 0x0u);  // 005F7DC2 push 0x00
    Push(c, c.eax);  // 005F7DC4 push eax
    CallAt(c, R32(0x922820u), 0x005F7DCB);  // 005F7DC5 call [0x00922820]
    c.ecx = R32(0x921EBCu);  // 005F7DCB mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x7F8u);  // 005F7DD1 mov eax, [ecx+0x7F8]
    Push(c, 0x0u);  // 005F7DD7 push 0x00
    Push(c, c.eax);  // 005F7DD9 push eax
    CallAt(c, R32(0x92282Cu), 0x005F7DE0);  // 005F7DDA call [0x0092282C]
    c.edx = R32(0x921EBCu);  // 005F7DE0 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005F7DE6 mov eax, [edx+0x7F8]
    Push(c, 0x0u);  // 005F7DEC push 0x00
    Push(c, c.eax);  // 005F7DEE push eax
    CallAt(c, R32(0x922830u), 0x005F7DF5);  // 005F7DEF call [0x00922830]
    Push(c, 0x0u);  // 005F7DF5 push 0x00
    CallAt(c, 0x0011E540, 0x005F7DFC);  // 005F7DF7 call 0x0011E540
    c.esp = c.esp + 0x2Cu;  // 005F7DFC add esp, 0x2C
    Push(c, 0x82DDA8u);  // 005F7DFF push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 005F7E04 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005F7E0D);  // 005F7E08 call 0x0011EB50
    c.ebx = 0x27u;  // 005F7E0D mov ebx, 0x27
    Push(c, 0x80D488u);  // 005F7E12 push 0x80D488
    c.ecx = c.esp + 0x20u;  // 005F7E17 lea ecx, [esp+0x20]
    W32(c.esp + 0x6Cu, c.ebx);  // 005F7E1B mov [esp+0x6C], ebx
    CallAt(c, 0x0011EB50, 0x005F7E24);  // 005F7E1F call 0x0011EB50
    Push(c, 0x0u);  // 005F7E24 push 0x00
    Push(c, 0x0u);  // 005F7E26 push 0x00
    c.eax = c.esp + 0x18u;  // 005F7E28 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005F7E2C push eax
    c.ecx = c.esp + 0x28u;  // 005F7E2D lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005F7E31 push ecx
    W8(c.esp + 0x78u, uint8_t(0x28u));  // 005F7E32 mov byte ptr [esp+0x78], 0x28
    CallAt(c, R32(0x9221D0u), 0x005F7E3D);  // 005F7E37 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005F7E3D add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 005F7E40 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 005F7E44 mov [esp+0x14], eax
    W8(c.esp + 0x68u, uint8_t((c.ebx & 0xFF)));  // 005F7E48 mov byte ptr [esp+0x68], bl
    CallAt(c, 0x0011D640, 0x005F7E51);  // 005F7E4C call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005F7E51 lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, c.edi);  // 005F7E55 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F7E5E);  // 005F7E59 call 0x0011D640
    Push(c, 0x80D4E8u);  // 005F7E5E push 0x80D4E8
    c.ecx = c.esp + 0x20u;  // 005F7E63 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F7E6C);  // 005F7E67 call 0x0011EB50
    Push(c, 0x0u);  // 005F7E6C push 0x00
    Push(c, 0x0u);  // 005F7E6E push 0x00
    Push(c, 0x0u);  // 005F7E70 push 0x00
    c.edx = c.esp + 0x28u;  // 005F7E72 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 005F7E76 push 0xD786B4C
    Push(c, c.edx);  // 005F7E7B push edx
    W32(c.esp + 0x7Cu, 0x29u);  // 005F7E7C mov dword ptr [esp+0x7C], 0x29
    CallAt(c, R32(0x9221C4u), 0x005F7E8A);  // 005F7E84 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005F7E8A add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005F7E8D lea ecx, [esp+0x1C]
    c.ebp = c.eax;  // 005F7E91 mov ebp, eax
    W32(c.esp + 0x68u, c.edi);  // 005F7E93 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F7E9C);  // 005F7E97 call 0x0011D640
    Push(c, 0x0u);  // 005F7E9C push 0x00
    CallAt(c, 0x0011E540, 0x005F7EA3);  // 005F7E9E call 0x0011E540
    c.eax = c.esp + 0x18u;  // 005F7EA3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005F7EA7 push eax
    Push(c, c.ebp);  // 005F7EA8 push ebp
    CallAt(c, R32(0x92287Cu), 0x005F7EAF);  // 005F7EA9 call [0x0092287C]
    Push(c, 0xCu);  // 005F7EAF push 0x0C
    CallAt(c, R32(0x922928u), 0x005F7EB7);  // 005F7EB1 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 005F7EB7 add esp, 0x10
    if (c.eax != 0) {  // 005F7EBC jz 0x005F7ED0
        W32(c.eax, 0x7F5BA0u);  // 005F7EBE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D6230u);  // 005F7EC4 mov dword ptr [eax+0x04], 0x5D6230
        W32(c.eax + 0x8u, c.esi);  // 005F7ECB mov [eax+0x08], esi
        goto loc_005F7ED2;  // 005F7ECE jmp 0x005F7ED2
    }
    c.eax = 0u;  // 005F7ED0 xor eax, eax
loc_005F7ED2:
    Push(c, 0x0u);  // 005F7ED2 push 0x00
    Push(c, c.eax);  // 005F7ED4 push eax
    Push(c, c.esi);  // 005F7ED5 push esi
    Push(c, 0x0u);  // 005F7ED6 push 0x00
    Push(c, 0x0u);  // 005F7ED8 push 0x00
    Push(c, 0x0u);  // 005F7EDA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F7EE2);  // 005F7EDC call [0x0092216C]
    Push(c, 0x3F000000u);  // 005F7EE2 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005F7EEC);  // 005F7EE7 call 0x0011E4F0
    Push(c, c.ebp);  // 005F7EEC push ebp
    CallAt(c, R32(0x922880u), 0x005F7EF3);  // 005F7EED call [0x00922880]
    Push(c, c.esi);  // 005F7EF3 push esi
    CallAt(c, R32(0x922880u), 0x005F7EFA);  // 005F7EF4 call [0x00922880]
    Push(c, 0xCu);  // 005F7EFA push 0x0C
    CallAt(c, R32(0x922928u), 0x005F7F02);  // 005F7EFC call [0x00922928]
    c.ebx = R32(c.esp + 0x40u);  // 005F7F02 mov ebx, [esp+0x40]
    c.esp = c.esp + 0x28u;  // 005F7F06 add esp, 0x28
    if (c.eax != 0) {  // 005F7F0B jz 0x005F7F1F
        W32(c.eax, 0x7F5BA0u);  // 005F7F0D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F1AC0u);  // 005F7F13 mov dword ptr [eax+0x04], 0x5F1AC0
        W32(c.eax + 0x8u, c.ebx);  // 005F7F1A mov [eax+0x08], ebx
        goto loc_005F7F21;  // 005F7F1D jmp 0x005F7F21
    }
    c.eax = 0u;  // 005F7F1F xor eax, eax
loc_005F7F21:
    Push(c, 0x0u);  // 005F7F21 push 0x00
    Push(c, c.eax);  // 005F7F23 push eax
    Push(c, c.ebx);  // 005F7F24 push ebx
    Push(c, 0x0u);  // 005F7F25 push 0x00
    Push(c, 0x0u);  // 005F7F27 push 0x00
    Push(c, 0x0u);  // 005F7F29 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F7F31);  // 005F7F2B call [0x0092216C]
    Push(c, 0xCu);  // 005F7F31 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F7F39);  // 005F7F33 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F7F39 add esp, 0x1C
    if (c.eax != 0) {  // 005F7F3E jz 0x005F7F52
        W32(c.eax, 0x7F5BA0u);  // 005F7F40 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE600u);  // 005F7F46 mov dword ptr [eax+0x04], 0x5BE600
        W32(c.eax + 0x8u, c.ebx);  // 005F7F4D mov [eax+0x08], ebx
        goto loc_005F7F54;  // 005F7F50 jmp 0x005F7F54
    }
    c.eax = 0u;  // 005F7F52 xor eax, eax
loc_005F7F54:
    Push(c, 0x0u);  // 005F7F54 push 0x00
    Push(c, c.eax);  // 005F7F56 push eax
    Push(c, c.ebx);  // 005F7F57 push ebx
    Push(c, 0x0u);  // 005F7F58 push 0x00
    Push(c, 0x0u);  // 005F7F5A push 0x00
    Push(c, 0x0u);  // 005F7F5C push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F7F64);  // 005F7F5E call [0x0092216C]
    Push(c, 0xCu);  // 005F7F64 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F7F6C);  // 005F7F66 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F7F6C add esp, 0x1C
    if (c.eax != 0) {  // 005F7F71 jz 0x005F7F85
        W32(c.eax, 0x7F5BA0u);  // 005F7F73 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D63A0u);  // 005F7F79 mov dword ptr [eax+0x04], 0x5D63A0
        W32(c.eax + 0x8u, c.ebp);  // 005F7F80 mov [eax+0x08], ebp
        goto loc_005F7F87;  // 005F7F83 jmp 0x005F7F87
    }
    c.eax = 0u;  // 005F7F85 xor eax, eax
loc_005F7F87:
    Push(c, 0x0u);  // 005F7F87 push 0x00
    Push(c, c.eax);  // 005F7F89 push eax
    Push(c, c.ebp);  // 005F7F8A push ebp
    Push(c, 0x0u);  // 005F7F8B push 0x00
    Push(c, 0x0u);  // 005F7F8D push 0x00
    Push(c, 0x0u);  // 005F7F8F push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F7F97);  // 005F7F91 call [0x0092216C]
    Push(c, 0xCu);  // 005F7F97 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F7F9F);  // 005F7F99 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F7F9F add esp, 0x1C
    if (c.eax != 0) {  // 005F7FA4 jz 0x005F7FB8
        W32(c.eax, 0x7F5BA0u);  // 005F7FA6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE600u);  // 005F7FAC mov dword ptr [eax+0x04], 0x5BE600
        W32(c.eax + 0x8u, c.ebp);  // 005F7FB3 mov [eax+0x08], ebp
        goto loc_005F7FBA;  // 005F7FB6 jmp 0x005F7FBA
    }
    c.eax = 0u;  // 005F7FB8 xor eax, eax
loc_005F7FBA:
    Push(c, 0x0u);  // 005F7FBA push 0x00
    Push(c, c.eax);  // 005F7FBC push eax
    Push(c, c.ebp);  // 005F7FBD push ebp
    Push(c, 0x0u);  // 005F7FBE push 0x00
    Push(c, 0x0u);  // 005F7FC0 push 0x00
    Push(c, 0x0u);  // 005F7FC2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F7FCA);  // 005F7FC4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005F7FCA add esp, 0x18
    Push(c, 0x80A418u);  // 005F7FCD push 0x80A418
    c.ecx = c.esp + 0x20u;  // 005F7FD2 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F7FDB);  // 005F7FD6 call 0x0011EB50
    Push(c, 0x0u);  // 005F7FDB push 0x00
    Push(c, 0x0u);  // 005F7FDD push 0x00
    Push(c, 0x0u);  // 005F7FDF push 0x00
    c.ecx = c.esp + 0x28u;  // 005F7FE1 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 005F7FE5 push 0xD786B4C
    Push(c, c.ecx);  // 005F7FEA push ecx
    W32(c.esp + 0x7Cu, 0x2Au);  // 005F7FEB mov dword ptr [esp+0x7C], 0x2A
    CallAt(c, R32(0x9221C4u), 0x005F7FF9);  // 005F7FF3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005F7FF9 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005F7FFC lea ecx, [esp+0x1C]
    c.ebx = c.eax;  // 005F8000 mov ebx, eax
    W32(c.esp + 0x68u, c.edi);  // 005F8002 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F800B);  // 005F8006 call 0x0011D640
    Push(c, 0xCu);  // 005F800B push 0x0C
    CallAt(c, R32(0x922928u), 0x005F8013);  // 005F800D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F8013 add esp, 0x04
    if (c.eax != 0) {  // 005F8018 jz 0x005F802C
        W32(c.eax, 0x7F5BA0u);  // 005F801A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F1AC0u);  // 005F8020 mov dword ptr [eax+0x04], 0x5F1AC0
        W32(c.eax + 0x8u, c.ebx);  // 005F8027 mov [eax+0x08], ebx
        goto loc_005F802E;  // 005F802A jmp 0x005F802E
    }
    c.eax = 0u;  // 005F802C xor eax, eax
loc_005F802E:
    Push(c, 0x0u);  // 005F802E push 0x00
    Push(c, c.eax);  // 005F8030 push eax
    Push(c, c.ebx);  // 005F8031 push ebx
    Push(c, 0x0u);  // 005F8032 push 0x00
    Push(c, 0x0u);  // 005F8034 push 0x00
    Push(c, 0x0u);  // 005F8036 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F803E);  // 005F8038 call [0x0092216C]
    Push(c, 0x0u);  // 005F803E push 0x00
    CallAt(c, 0x0011E540, 0x005F8045);  // 005F8040 call 0x0011E540
    c.esp = c.esp + 0x1Cu;  // 005F8045 add esp, 0x1C
    Push(c, 0x80A404u);  // 005F8048 push 0x80A404
    c.ecx = c.esp + 0x20u;  // 005F804D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005F8056);  // 005F8051 call 0x0011EB50
    Push(c, 0x0u);  // 005F8056 push 0x00
    Push(c, 0x0u);  // 005F8058 push 0x00
    Push(c, 0x0u);  // 005F805A push 0x00
    c.edx = c.esp + 0x28u;  // 005F805C lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 005F8060 push 0xD786B4C
    Push(c, c.edx);  // 005F8065 push edx
    W32(c.esp + 0x7Cu, 0x2Bu);  // 005F8066 mov dword ptr [esp+0x7C], 0x2B
    CallAt(c, R32(0x9221C4u), 0x005F8074);  // 005F806E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005F8074 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005F8077 lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.eax);  // 005F807B mov [esp+0x2C], eax
    W32(c.esp + 0x68u, c.edi);  // 005F807F mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005F8088);  // 005F8083 call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 005F8088 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 005F808C push eax
    c.ecx = c.esp + 0x58u;  // 005F808D lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 005F8091 push ecx
    CallAt(c, R32(0x922B20u), 0x005F8098);  // 005F8092 call [0x00922B20]
    c.edx = R32(c.eax);  // 005F8098 mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 005F809A mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 005F809E mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 005F80A1 push 0x00
    Push(c, 0x0u);  // 005F80A3 push 0x00
    W32(c.esp + 0x5Cu, c.ecx);  // 005F80A5 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005F80A9 mov edx, [eax+0x08]
    Push(c, 0x42880000u);  // 005F80AC push 0x42880000
    c.eax = c.esp + 0x5Cu;  // 005F80B1 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 005F80B5 push eax
    Push(c, c.ebx);  // 005F80B6 push ebx
    W32(c.esp + 0x6Cu, c.edx);  // 005F80B7 mov [esp+0x6C], edx
    CallAt(c, R32(0x922794u), 0x005F80C1);  // 005F80BB call [0x00922794]
    Push(c, 0xCu);  // 005F80C1 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F80C9);  // 005F80C3 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 005F80C9 add esp, 0x20
    if (c.eax != 0) {  // 005F80CE jz 0x005F80E2
        W32(c.eax, 0x7F5BA0u);  // 005F80D0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D63A0u);  // 005F80D6 mov dword ptr [eax+0x04], 0x5D63A0
        W32(c.eax + 0x8u, c.ebx);  // 005F80DD mov [eax+0x08], ebx
        goto loc_005F80E4;  // 005F80E0 jmp 0x005F80E4
    }
    c.eax = 0u;  // 005F80E2 xor eax, eax
loc_005F80E4:
    Push(c, 0x0u);  // 005F80E4 push 0x00
    Push(c, c.eax);  // 005F80E6 push eax
    Push(c, c.ebx);  // 005F80E7 push ebx
    Push(c, 0x0u);  // 005F80E8 push 0x00
    Push(c, 0x0u);  // 005F80EA push 0x00
    Push(c, 0x0u);  // 005F80EC push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F80F4);  // 005F80EE call [0x0092216C]
    Push(c, 0xCu);  // 005F80F4 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F80FC);  // 005F80F6 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F80FC add esp, 0x1C
    if (c.eax != 0) {  // 005F8101 jz 0x005F8115
        W32(c.eax, 0x7F5BA0u);  // 005F8103 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE600u);  // 005F8109 mov dword ptr [eax+0x04], 0x5BE600
        W32(c.eax + 0x8u, c.ebx);  // 005F8110 mov [eax+0x08], ebx
        goto loc_005F8117;  // 005F8113 jmp 0x005F8117
    }
    c.eax = 0u;  // 005F8115 xor eax, eax
loc_005F8117:
    Push(c, 0x0u);  // 005F8117 push 0x00
    Push(c, c.eax);  // 005F8119 push eax
    Push(c, c.ebx);  // 005F811A push ebx
    Push(c, 0x0u);  // 005F811B push 0x00
    Push(c, 0x0u);  // 005F811D push 0x00
    Push(c, 0x0u);  // 005F811F push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F8127);  // 005F8121 call [0x0092216C]
    Push(c, 0xCu);  // 005F8127 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F812F);  // 005F8129 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F812F add esp, 0x1C
    ua = c.eax;
    c.edi = 0x5BEF20u;  // 005F8134 mov edi, 0x5BEF20
    if (ua != 0) {  // 005F8139 jz 0x005F8149
        W32(c.eax, 0x7F5BA0u);  // 005F813B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 005F8141 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005F8144 mov [eax+0x08], esi
        goto loc_005F814B;  // 005F8147 jmp 0x005F814B
    }
    c.eax = 0u;  // 005F8149 xor eax, eax
loc_005F814B:
    Push(c, 0x0u);  // 005F814B push 0x00
    Push(c, c.eax);  // 005F814D push eax
    Push(c, c.esi);  // 005F814E push esi
    Push(c, 0x0u);  // 005F814F push 0x00
    Push(c, 0x0u);  // 005F8151 push 0x00
    Push(c, 0x0u);  // 005F8153 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F815B);  // 005F8155 call [0x0092216C]
    Push(c, 0xCu);  // 005F815B push 0x0C
    CallAt(c, R32(0x922928u), 0x005F8163);  // 005F815D call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F8163 add esp, 0x1C
    if (c.eax != 0) {  // 005F8168 jz 0x005F8178
        W32(c.eax, 0x7F5BA0u);  // 005F816A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 005F8170 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.ebp);  // 005F8173 mov [eax+0x08], ebp
        goto loc_005F817A;  // 005F8176 jmp 0x005F817A
    }
    c.eax = 0u;  // 005F8178 xor eax, eax
loc_005F817A:
    Push(c, 0x0u);  // 005F817A push 0x00
    Push(c, c.eax);  // 005F817C push eax
    Push(c, c.ebp);  // 005F817D push ebp
    Push(c, 0x0u);  // 005F817E push 0x00
    Push(c, 0x0u);  // 005F8180 push 0x00
    Push(c, 0x0u);  // 005F8182 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F818A);  // 005F8184 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005F818A mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005F818F add esp, 0x18
    if (c.eax != 0) {  // 005F8194 jz 0x005F819B
        c.eax = c.eax + 0x4u;  // 005F8196 add eax, 0x04
        goto loc_005F819D;  // 005F8199 jmp 0x005F819D
    }
    c.eax = 0u;  // 005F819B xor eax, eax
loc_005F819D:
    LoadSS(c, 0, R32(0x80D484u));  // 005F819D movss xmm0, dword ptr [0x0080D484]
    c.esi = R32(c.eax);  // 005F81A5 mov esi, [eax]
    Push(c, 0x10u);  // 005F81A7 push 0x10
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005F81A9 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922928u), 0x005F81B5);  // 005F81AF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F81B5 add esp, 0x04
    if (c.eax != 0) {  // 005F81BA jz 0x005F81D5
        c.ecx = R32(c.esp + 0x2Cu);  // 005F81BC mov ecx, [esp+0x2C]
        W32(c.eax, 0x7F4A70u);  // 005F81C0 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x5C9000u);  // 005F81C6 mov dword ptr [eax+0x04], 0x5C9000
        W32(c.eax + 0x8u, c.esi);  // 005F81CD mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005F81D0 mov [eax+0x0C], ecx
        goto loc_005F81D7;  // 005F81D3 jmp 0x005F81D7
    }
    c.eax = 0u;  // 005F81D5 xor eax, eax
loc_005F81D7:
    Push(c, 0x0u);  // 005F81D7 push 0x00
    Push(c, c.eax);  // 005F81D9 push eax
    Push(c, c.esi);  // 005F81DA push esi
    Push(c, 0x0u);  // 005F81DB push 0x00
    Push(c, 0x0u);  // 005F81DD push 0x00
    Push(c, 0x0u);  // 005F81DF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F81E7);  // 005F81E1 call [0x0092216C]
    c.ecx = R32(c.esp + 0x78u);  // 005F81E7 mov ecx, [esp+0x78]
    c.esp = c.esp + 0x18u;  // 005F81EB add esp, 0x18
    c.edi = Pop(c);  // 005F81EE pop edi
    c.esi = Pop(c);  // 005F81EF pop esi
    c.ebp = Pop(c);  // 005F81F0 pop ebp
    W32(c.fs_base, c.ecx);  // 005F81F1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005F81F8 pop ebx
    c.esp = c.esp + 0x5Cu;  // 005F81F9 add esp, 0x5C
    return Ret(c);  // 005F81FC ret
}

// BroLvl_gela_Start_Event6BunkerGate (005FAED0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("event6_salad"), the script interface's Scr_QueueNotify, BroLvl_gela_SetFriendlyChain, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0 ("trig_evnt06_kcheck610"), the script interface's Scr_QueueNotify (2 times), the script interface's GScr_MoveTo, the script interface's GScr_ConnectPaths, BroLvl_gela_SetFriendlyChain, the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's GScr_DoDamage, the script interface's Scr_QueueNotify, Scr_Free (notify hashes 0xFFFFFFFF, 0x79752C1A, 0x41E00000, 0xE64F3B1F, 0xF56DD690, 0x3F800000, 0x461C4000, 0x6628D17E); threads of BroLvl_gela_Event6BunkerGate; in an SEH frame, its script strings released
void BroLvl_gela_Start_Event6BunkerGate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005FAED0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005FAED6 push 0xFFFFFFFF
    Push(c, 0x352A5Fu);  // 005FAED8 push 0x352A5F
    Push(c, c.eax);  // 005FAEDD push eax
    c.eax = R32(0x921EBCu);  // 005FAEDE mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005FAEE3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 005FAEEA sub esp, 0x38
    Push(c, c.ebx);  // 005FAEED push ebx
    Push(c, c.ebp);  // 005FAEEE push ebp
    c.ebp = 0u;  // 005FAEEF xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 005FAEF3 push esi
    Push(c, c.edi);  // 005FAEF4 push edi
    if (ua != ub) {  // 005FAEF5 jz 0x005FAEFC
        c.eax = c.eax + 0x4u;  // 005FAEF7 add eax, 0x04
        goto loc_005FAEFE;  // 005FAEFA jmp 0x005FAEFE
    }
    c.eax = 0u;  // 005FAEFC xor eax, eax
loc_005FAEFE:
    c.esi = R32(c.eax);  // 005FAEFE mov esi, [eax]
    Push(c, 0xCu);  // 005FAF00 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FAF08);  // 005FAF02 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FAF08 add esp, 0x04
    if (c.eax != c.ebp) {  // 005FAF0D jz 0x005FAF21
        W32(c.eax, 0x7F5BA0u);  // 005FAF0F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5DB820u);  // 005FAF15 mov dword ptr [eax+0x04], 0x5DB820
        W32(c.eax + 0x8u, c.esi);  // 005FAF1C mov [eax+0x08], esi
        goto loc_005FAF23;  // 005FAF1F jmp 0x005FAF23
    }
    c.eax = 0u;  // 005FAF21 xor eax, eax
loc_005FAF23:
    Push(c, c.ebp);  // 005FAF23 push ebp
    Push(c, c.eax);  // 005FAF24 push eax
    Push(c, c.esi);  // 005FAF25 push esi
    Push(c, c.ebp);  // 005FAF26 push ebp
    Push(c, c.ebp);  // 005FAF27 push ebp
    Push(c, c.ebp);  // 005FAF28 push ebp
    CallAt(c, R32(0x92216Cu), 0x005FAF2F);  // 005FAF29 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FAF2F mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FAF34 add esp, 0x18
    if (c.eax != c.ebp) {  // 005FAF39 jz 0x005FAF40
        c.eax = c.eax + 0x4u;  // 005FAF3B add eax, 0x04
        goto loc_005FAF42;  // 005FAF3E jmp 0x005FAF42
    }
    c.eax = 0u;  // 005FAF40 xor eax, eax
loc_005FAF42:
    c.esi = R32(c.eax);  // 005FAF42 mov esi, [eax]
    Push(c, 0xCu);  // 005FAF44 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FAF4C);  // 005FAF46 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FAF4C add esp, 0x04
    if (c.eax != c.ebp) {  // 005FAF51 jz 0x005FAF65
        W32(c.eax, 0x7F5BA0u);  // 005FAF53 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C00F0u);  // 005FAF59 mov dword ptr [eax+0x04], 0x5C00F0
        W32(c.eax + 0x8u, c.esi);  // 005FAF60 mov [eax+0x08], esi
        goto loc_005FAF67;  // 005FAF63 jmp 0x005FAF67
    }
    c.eax = 0u;  // 005FAF65 xor eax, eax
loc_005FAF67:
    Push(c, c.ebp);  // 005FAF67 push ebp
    Push(c, c.eax);  // 005FAF68 push eax
    Push(c, c.esi);  // 005FAF69 push esi
    Push(c, c.ebp);  // 005FAF6A push ebp
    Push(c, c.ebp);  // 005FAF6B push ebp
    Push(c, c.ebp);  // 005FAF6C push ebp
    CallAt(c, R32(0x92216Cu), 0x005FAF73);  // 005FAF6D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FAF73 add esp, 0x18
    Push(c, 0x80D7A8u);  // 005FAF76 push 0x80D7A8
    c.ecx = c.esp + 0x14u;  // 005FAF7B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005FAF84);  // 005FAF7F call 0x0011EB50
    Push(c, c.ebp);  // 005FAF84 push ebp
    Push(c, c.ebp);  // 005FAF85 push ebp
    Push(c, c.ebp);  // 005FAF86 push ebp
    c.eax = c.esp + 0x1Cu;  // 005FAF87 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005FAF8B push 0xD786B4C
    Push(c, c.eax);  // 005FAF90 push eax
    W32(c.esp + 0x64u, c.ebp);  // 005FAF91 mov [esp+0x64], ebp
    CallAt(c, R32(0x9221C4u), 0x005FAF9B);  // 005FAF95 call [0x009221C4]
    c.ecx = R32(0x921EBCu);  // 005FAF9B mov ecx, [0x00921EBC]
    W32(c.ecx + 0x8C4u, c.eax);  // 005FAFA1 mov [ecx+0x8C4], eax
    c.esp = c.esp + 0x14u;  // 005FAFA7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005FAFAA lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 005FAFAE mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005FAFBB);  // 005FAFB6 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005FAFBB mov eax, [0x00921EBC]
    if (c.eax != c.ebp) {  // 005FAFC2 jz 0x005FAFC9
        c.eax = c.eax + 0x4u;  // 005FAFC4 add eax, 0x04
        goto loc_005FAFCB;  // 005FAFC7 jmp 0x005FAFCB
    }
    c.eax = 0u;  // 005FAFC9 xor eax, eax
loc_005FAFCB:
    c.eax = R32(c.eax);  // 005FAFCB mov eax, [eax]
    Push(c, 0x79752C1Au);  // 005FAFCD push 0x79752C1A
    Push(c, c.eax);  // 005FAFD2 push eax
    CallAt(c, R32(0x9221A4u), 0x005FAFD9);  // 005FAFD3 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 005FAFD9 add esp, 0x04
    c.ecx = c.esp;  // 005FAFDC mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FAFDE mov [esp+0x14], esp
    Push(c, 0x80D7A4u);  // 005FAFE2 push 0x80D7A4
    CallAt(c, 0x0011EB50, 0x005FAFEC);  // 005FAFE7 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005FAFF1);  // 005FAFEC call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005FAFF1 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005FAFF6 add esp, 0x04
    if (c.eax != c.ebp) {  // 005FAFFB jz 0x005FB002
        c.eax = c.eax + 0x4u;  // 005FAFFD add eax, 0x04
        goto loc_005FB004;  // 005FB000 jmp 0x005FB004
    }
    c.eax = 0u;  // 005FB002 xor eax, eax
loc_005FB004:
    c.esi = R32(c.eax);  // 005FB004 mov esi, [eax]
    Push(c, 0xCu);  // 005FB006 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FB00E);  // 005FB008 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FB00E add esp, 0x04
    if (c.eax != c.ebp) {  // 005FB013 jz 0x005FB027
        W32(c.eax, 0x7F5BA0u);  // 005FB015 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F86A0u);  // 005FB01B mov dword ptr [eax+0x04], 0x5F86A0
        W32(c.eax + 0x8u, c.esi);  // 005FB022 mov [eax+0x08], esi
        goto loc_005FB029;  // 005FB025 jmp 0x005FB029
    }
    c.eax = 0u;  // 005FB027 xor eax, eax
loc_005FB029:
    Push(c, c.ebp);  // 005FB029 push ebp
    Push(c, c.eax);  // 005FB02A push eax
    Push(c, c.esi);  // 005FB02B push esi
    Push(c, c.ebp);  // 005FB02C push ebp
    Push(c, c.ebp);  // 005FB02D push ebp
    Push(c, c.ebp);  // 005FB02E push ebp
    CallAt(c, R32(0x92216Cu), 0x005FB035);  // 005FB02F call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005FB035 add esp, 0x14
    c.ecx = c.esp;  // 005FB038 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FB03A mov [esp+0x14], esp
    Push(c, 0x80D7A4u);  // 005FB03E push 0x80D7A4
    CallAt(c, 0x0011EB50, 0x005FB048);  // 005FB043 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 005FB048 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005FB04C push edx
    CallAt(c, 0x001AA3B0, 0x005FB052);  // 005FB04D call 0x001AA3B0
    c.ecx = R32(0x921ED0u);  // 005FB052 mov ecx, [0x00921ED0]
    c.eax = c.esp + 0x1Cu;  // 005FB058 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005FB05C push eax
    Push(c, c.ecx);  // 005FB05D push ecx
    CallAt(c, R32(0x922618u), 0x005FB064);  // 005FB05E call [0x00922618]
    c.eax = R32(0x921EBCu);  // 005FB064 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005FB069 add esp, 0x10
    if (c.eax != c.ebp) {  // 005FB06E jz 0x005FB075
        c.eax = c.eax + 0x4u;  // 005FB070 add eax, 0x04
        goto loc_005FB077;  // 005FB073 jmp 0x005FB077
    }
    c.eax = 0u;  // 005FB075 xor eax, eax
loc_005FB077:
    c.esi = R32(c.eax);  // 005FB077 mov esi, [eax]
    Push(c, 0xCu);  // 005FB079 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FB081);  // 005FB07B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FB081 add esp, 0x04
    if (c.eax != c.ebp) {  // 005FB086 jz 0x005FB09A
        W32(c.eax, 0x7F5BA0u);  // 005FB088 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C0180u);  // 005FB08E mov dword ptr [eax+0x04], 0x5C0180
        W32(c.eax + 0x8u, c.esi);  // 005FB095 mov [eax+0x08], esi
        goto loc_005FB09C;  // 005FB098 jmp 0x005FB09C
    }
    c.eax = 0u;  // 005FB09A xor eax, eax
loc_005FB09C:
    Push(c, c.ebp);  // 005FB09C push ebp
    Push(c, c.eax);  // 005FB09D push eax
    Push(c, c.esi);  // 005FB09E push esi
    Push(c, c.ebp);  // 005FB09F push ebp
    Push(c, c.ebp);  // 005FB0A0 push ebp
    Push(c, c.ebp);  // 005FB0A1 push ebp
    CallAt(c, R32(0x92216Cu), 0x005FB0A8);  // 005FB0A2 call [0x0092216C]
    Push(c, 0x41E00000u);  // 005FB0A8 push 0x41E00000
    CallAt(c, 0x0011E4F0, 0x005FB0B2);  // 005FB0AD call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 005FB0B2 add esp, 0x18
    c.ecx = c.esp;  // 005FB0B5 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FB0B7 mov [esp+0x14], esp
    Push(c, 0x80D78Cu);  // 005FB0BB push 0x80D78C
    CallAt(c, 0x0011EB50, 0x005FB0C5);  // 005FB0C0 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005FB0CA);  // 005FB0C5 call 0x005C30F0
    c.eax = R32(0x921EBCu);  // 005FB0CA mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005FB0CF add esp, 0x04
    if (c.eax != c.ebp) {  // 005FB0D4 jz 0x005FB0DB
        c.eax = c.eax + 0x4u;  // 005FB0D6 add eax, 0x04
        goto loc_005FB0DD;  // 005FB0D9 jmp 0x005FB0DD
    }
    c.eax = 0u;  // 005FB0DB xor eax, eax
loc_005FB0DD:
    c.eax = R32(c.eax);  // 005FB0DD mov eax, [eax]
    Push(c, 0xE64F3B1Fu);  // 005FB0DF push 0xE64F3B1F
    Push(c, c.eax);  // 005FB0E4 push eax
    CallAt(c, R32(0x9221A4u), 0x005FB0EB);  // 005FB0E5 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005FB0EB mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005FB0F0 add esp, 0x08
    if (c.eax != c.ebp) {  // 005FB0F5 jz 0x005FB0FC
        c.eax = c.eax + 0x4u;  // 005FB0F7 add eax, 0x04
        goto loc_005FB0FE;  // 005FB0FA jmp 0x005FB0FE
    }
    c.eax = 0u;  // 005FB0FC xor eax, eax
loc_005FB0FE:
    c.eax = R32(c.eax);  // 005FB0FE mov eax, [eax]
    Push(c, 0xF56DD690u);  // 005FB100 push 0xF56DD690
    Push(c, c.eax);  // 005FB105 push eax
    CallAt(c, R32(0x9221A4u), 0x005FB10C);  // 005FB106 call [0x009221A4]
    c.xmm[0] = X86Xmm{};  // 005FB10C xorps xmm0, xmm0
    c.edx = R32(0x921EBCu);  // 005FB10F mov edx, [0x00921EBC]
    Push(c, c.ebp);  // 005FB115 push ebp
    Push(c, c.ebp);  // 005FB116 push ebp
    Push(c, 0x3F800000u);  // 005FB117 push 0x3F800000
    c.ecx = c.esp + 0x38u;  // 005FB11C lea ecx, [esp+0x38]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FB120 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005FB126 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005FB12C movss [esp+0x40], xmm0
    c.eax = R32(c.edx + 0x8C4u);  // 005FB132 mov eax, [edx+0x8C4]
    Push(c, c.ecx);  // 005FB138 push ecx
    Push(c, c.eax);  // 005FB139 push eax
    CallAt(c, R32(0x922794u), 0x005FB140);  // 005FB13A call [0x00922794]
    c.edx = R32(0x921EBCu);  // 005FB140 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8C4u);  // 005FB146 mov eax, [edx+0x8C4]
    Push(c, c.eax);  // 005FB14C push eax
    CallAt(c, R32(0x922574u), 0x005FB153);  // 005FB14D call [0x00922574]
    c.esp = c.esp + 0x1Cu;  // 005FB153 add esp, 0x1C
    c.ecx = c.esp;  // 005FB156 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FB158 mov [esp+0x14], esp
    Push(c, 0x809490u);  // 005FB15C push 0x809490
    CallAt(c, 0x0011EB50, 0x005FB166);  // 005FB161 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005FB16B);  // 005FB166 call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005FB16B add esp, 0x04
    W32(c.esp + 0x18u, c.ebp);  // 005FB16E mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 005FB172 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 005FB176 mov [esp+0x20], ebp
    c.ebx = 0x1u;  // 005FB17A mov ebx, 0x01
    Push(c, 0x83208Cu);  // 005FB17F push 0x83208C
    c.ecx = c.esp + 0x14u;  // 005FB184 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebx);  // 005FB188 mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x005FB191);  // 005FB18C call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 005FB191 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005FB195 push eax
    c.ecx = c.esp + 0x1Cu;  // 005FB196 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005FB19A push ecx
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 005FB19B mov byte ptr [esp+0x58], 0x02
    CallAt(c, R32(0x9223D0u), 0x005FB1A6);  // 005FB1A0 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 005FB1A6 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005FB1A9 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 005FB1AD mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x005FB1B6);  // 005FB1B1 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 005FB1B6 mov ecx, [esp+0x20]
    c.eax = 0u;  // 005FB1BA xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005FB1BE setnle al
    if (c.eax == c.ebp) goto loc_005FB26F;  // 005FB1C3 jz 0x005FB26F
    c.edi = 0u;  // 005FB1C9 xor edi, edi
    c.esi = c.ebx;  // 005FB1CB mov esi, ebx
    c.ecx = c.ecx;  // 005FB1CD lea ecx, [ecx]
loc_005FB1D0:
    c.ebx = c.esi - 0x1u;  // 005FB1D0 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 005FB1D5 jnb 0x005FB1E0
        c.edx = R32(c.esp + 0x18u);  // 005FB1D7 mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 005FB1DB lea eax, [edi+edx*1]
        goto loc_005FB1F5;  // 005FB1DE jmp 0x005FB1F5
    }
    c.eax = c.esi + 0x3u;  // 005FB1E0 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005FB1E3 push eax
    Push(c, c.esi);  // 005FB1E4 push esi
    c.ecx = c.esp + 0x20u;  // 005FB1E5 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005FB1EE);  // 005FB1E9 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 005FB1EE mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 005FB1F2 lea eax, [edi+ecx*1]
loc_005FB1F5:
    c.edx = R32(c.eax);  // 005FB1F5 mov edx, [eax]
    Push(c, c.edx);  // 005FB1F7 push edx
    c.eax = c.esp + 0x40u;  // 005FB1F8 lea eax, [esp+0x40]
    Push(c, c.eax);  // 005FB1FC push eax
    CallAt(c, R32(0x922B20u), 0x005FB203);  // 005FB1FD call [0x00922B20]
    c.ecx = R32(c.eax);  // 005FB203 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 005FB205 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 005FB209 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 005FB20C mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 005FB210 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.eax);  // 005FB213 mov [esp+0x40], eax
    c.eax = R32(c.esp + 0x28u);  // 005FB217 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 005FB21B add esp, 0x08
    if (c.ebx < c.eax) {  // 005FB220 jnb 0x005FB22B
        c.ecx = R32(c.esp + 0x18u);  // 005FB222 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 005FB226 lea eax, [edi+ecx*1]
        goto loc_005FB23F;  // 005FB229 jmp 0x005FB23F
    }
    c.edx = c.esi + 0x3u;  // 005FB22B lea edx, [esi+0x03]
    Push(c, c.edx);  // 005FB22E push edx
    Push(c, c.esi);  // 005FB22F push esi
    c.ecx = c.esp + 0x20u;  // 005FB230 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005FB239);  // 005FB234 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 005FB239 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 005FB23D add eax, edi
loc_005FB23F:
    c.eax = R32(c.eax);  // 005FB23F mov eax, [eax]
    c.ecx = c.esp + 0x30u;  // 005FB241 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005FB245 push ecx
    Push(c, 0x461C4000u);  // 005FB246 push 0x461C4000
    Push(c, c.eax);  // 005FB24B push eax
    CallAt(c, R32(0x922558u), 0x005FB252);  // 005FB24C call [0x00922558]
    c.ecx = R32(c.esp + 0x2Cu);  // 005FB252 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0xCu;  // 005FB256 add esp, 0x0C
    c.esi = c.esi + 1u;  // 005FB259 inc esi
    c.eax = 0u;  // 005FB25A xor eax, eax
    c.edi = c.edi + 0x4u;  // 005FB25C add edi, 0x04
    c.edx = c.esi - 0x1u;  // 005FB25F lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 005FB264 setl al
    if (c.eax != c.ebp) goto loc_005FB1D0;  // 005FB269 jnz 0x005FB1D0
loc_005FB26F:
    c.eax = R32(0x921EBCu);  // 005FB26F mov eax, [0x00921EBC]
    if (c.eax != c.ebp) {  // 005FB276 jz 0x005FB27D
        c.eax = c.eax + 0x4u;  // 005FB278 add eax, 0x04
        goto loc_005FB27F;  // 005FB27B jmp 0x005FB27F
    }
    c.eax = 0u;  // 005FB27D xor eax, eax
loc_005FB27F:
    c.eax = R32(c.eax);  // 005FB27F mov eax, [eax]
    Push(c, 0x6628D17Eu);  // 005FB281 push 0x6628D17E
    Push(c, c.eax);  // 005FB286 push eax
    CallAt(c, R32(0x9221A4u), 0x005FB28D);  // 005FB287 call [0x009221A4]
    c.eax = R32(c.esp + 0x20u);  // 005FB28D mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 005FB291 add esp, 0x08
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 005FB296 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua != ub) {  // 005FB29E jz 0x005FB2A9
        Push(c, c.eax);  // 005FB2A0 push eax
        CallAt(c, 0x002F5E10, 0x005FB2A6);  // 005FB2A1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005FB2A6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 005FB2A9 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 005FB2AD pop edi
    c.esi = Pop(c);  // 005FB2AE pop esi
    c.ebp = Pop(c);  // 005FB2AF pop ebp
    W32(c.fs_base, c.ecx);  // 005FB2B0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005FB2B7 pop ebx
    c.esp = c.esp + 0x44u;  // 005FB2B8 add esp, 0x44
    return Ret(c);  // 005FB2BB ret
}

// BroLvl_gela_QueueNotify_GetCvarInt_skipto (005FB560): calls the script interface's Scr_QueueNotify, the script interface's GScr_GetCvarInt ("skipto"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_bunkers"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_dyn_vehicles1"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone15"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_dyn_vehicles2"), BroLvl_gela_WaitTriggerOff ("trig_evnt09_start"), the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's GScr_DoDamage, BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone09"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone13"), the script interface's GScr_FindZone ("gela_zone18"), Scr_WaitOnObject, Scr_HashName ("stop flak"), the script interface's Scr_QueueNotify (2 times), Scr_HashName ("event8_mortars_stop"), the script interface's Scr_QueueNotify, the script interface's GScr_MusicPlay, BroLvl_gela_SetFriendlyChain, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (notify hashes 0xFFFFFFFF, 0x461C4000, 0xDC2D68F1); sets to 1 the byte +0x44 of an object it holds (the level object for a notify); threads of BroLvl_gela_FriendlyFireLines, BroLvl_gela_Event9Balcony1, BroLvl_gela_Event8SecondStoryDrones, BroLvl_gela_Event9RangerPatrol; in an SEH frame, its script strings released
void BroLvl_gela_QueueNotify_GetCvarInt_skipto(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005FB560 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005FB566 push 0xFFFFFFFF
    Push(c, 0x352AABu);  // 005FB568 push 0x352AAB
    Push(c, c.eax);  // 005FB56D push eax
    c.eax = R32(0x921EBCu);  // 005FB56E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005FB573 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 005FB57A sub esp, 0x28
    Push(c, c.ebp);  // 005FB57D push ebp
    Push(c, c.esi);  // 005FB57E push esi
    Push(c, c.edi);  // 005FB57F push edi
    c.edi = 0u;  // 005FB580 xor edi, edi
    if (c.eax != c.edi) {  // 005FB584 jz 0x005FB58B
        c.eax = c.eax + 0x4u;  // 005FB586 add eax, 0x04
        goto loc_005FB58D;  // 005FB589 jmp 0x005FB58D
    }
    c.eax = 0u;  // 005FB58B xor eax, eax
loc_005FB58D:
    c.eax = R32(c.eax);  // 005FB58D mov eax, [eax]
    Push(c, 0x602615Au);  // 005FB58F push 0x602615A
    Push(c, c.eax);  // 005FB594 push eax
    CallAt(c, R32(0x9221A4u), 0x005FB59B);  // 005FB595 call [0x009221A4]
    Push(c, 0x7F4CCCu);  // 005FB59B push 0x7F4CCC
    CallAt(c, R32(0x9222DCu), 0x005FB5A6);  // 005FB5A0 call [0x009222DC]
    c.esp = c.esp + 0xCu;  // 005FB5A6 add esp, 0x0C
    if (int32_t(c.eax) <= int32_t(0x8u)) goto loc_005FB615;  // 005FB5AC jle 0x005FB615
    c.eax = R32(0x921EBCu);  // 005FB5AE mov eax, [0x00921EBC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8C0u)));  // 005FB5B3 mov cl, byte ptr [eax+0x8C0]
    if ((c.ecx & 0xFF) != 0) goto loc_005FB615;  // 005FB5BB jnz 0x005FB615
    Push(c, c.ecx);  // 005FB5BD push ecx
    c.ecx = c.esp;  // 005FB5BE mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005FB5C0 mov [esp+0x10], esp
    Push(c, 0x80A3B0u);  // 005FB5C4 push 0x80A3B0
    CallAt(c, 0x0011EB50, 0x005FB5CE);  // 005FB5C9 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005FB5D3);  // 005FB5CE call 0x005BD860
    c.ecx = c.esp;  // 005FB5D3 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005FB5D5 mov [esp+0x10], esp
    Push(c, 0x808F48u);  // 005FB5D9 push 0x808F48
    CallAt(c, 0x0011EB50, 0x005FB5E3);  // 005FB5DE call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005FB5E8);  // 005FB5E3 call 0x005BD860
    c.ecx = c.esp;  // 005FB5E8 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005FB5EA mov [esp+0x10], esp
    Push(c, 0x809218u);  // 005FB5EE push 0x809218
    CallAt(c, 0x0011EB50, 0x005FB5F8);  // 005FB5F3 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005FB5FD);  // 005FB5F8 call 0x005BD800
    c.ecx = c.esp;  // 005FB5FD mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005FB5FF mov [esp+0x10], esp
    Push(c, 0x808F34u);  // 005FB603 push 0x808F34
    CallAt(c, 0x0011EB50, 0x005FB60D);  // 005FB608 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005FB612);  // 005FB60D call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005FB612 add esp, 0x04
loc_005FB615:
    Push(c, c.ecx);  // 005FB615 push ecx
    c.ecx = c.esp;  // 005FB616 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005FB618 mov [esp+0x10], esp
    Push(c, 0x80D818u);  // 005FB61C push 0x80D818
    CallAt(c, 0x0011EB50, 0x005FB626);  // 005FB621 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005FB62B);  // 005FB626 call 0x005BD600
    c.esp = c.esp + 0x4u;  // 005FB62B add esp, 0x04
    W32(c.esp + 0x10u, c.edi);  // 005FB62E mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.edi);  // 005FB632 mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 005FB636 mov [esp+0x18], edi
    Push(c, 0x83208Cu);  // 005FB63A push 0x83208C
    c.ecx = c.esp + 0x10u;  // 005FB63F lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 005FB643 mov [esp+0x40], edi
    CallAt(c, 0x0011EB50, 0x005FB64C);  // 005FB647 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 005FB64C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005FB650 push ecx
    c.edx = c.esp + 0x14u;  // 005FB651 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005FB655 push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 005FB656 mov byte ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9223D0u), 0x005FB661);  // 005FB65B call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 005FB661 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005FB664 lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 005FB668 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x005FB672);  // 005FB66D call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 005FB672 mov ecx, [esp+0x18]
    c.eax = 0u;  // 005FB676 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 005FB67A setnle al
    if (c.eax == c.edi) goto loc_005FB730;  // 005FB67F jz 0x005FB730
    c.esi = 0x1u;  // 005FB685 mov esi, 0x01
    c.ebx = c.ebx;  // 005FB68A lea ebx, [ebx]
loc_005FB690:
    c.ebp = c.esi - 0x1u;  // 005FB690 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 005FB695 jnb 0x005FB69F
        c.eax = R32(c.esp + 0x10u);  // 005FB697 mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 005FB69B add eax, edi
        goto loc_005FB6B4;  // 005FB69D jmp 0x005FB6B4
    }
    c.ecx = c.esi + 0x3u;  // 005FB69F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005FB6A2 push ecx
    Push(c, c.esi);  // 005FB6A3 push esi
    c.ecx = c.esp + 0x18u;  // 005FB6A4 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x005FB6AD);  // 005FB6A8 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 005FB6AD mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 005FB6B1 lea eax, [edi+edx*1]
loc_005FB6B4:
    c.eax = R32(c.eax);  // 005FB6B4 mov eax, [eax]
    Push(c, c.eax);  // 005FB6B6 push eax
    c.ecx = c.esp + 0x2Cu;  // 005FB6B7 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005FB6BB push ecx
    CallAt(c, R32(0x922B20u), 0x005FB6C2);  // 005FB6BC call [0x00922B20]
    c.edx = R32(c.eax);  // 005FB6C2 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 005FB6C4 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 005FB6C8 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 005FB6CB mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 005FB6CF mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x20u);  // 005FB6D2 mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 005FB6D6 add esp, 0x08
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x24u, c.edx);  // 005FB6DB mov [esp+0x24], edx
    if (ua < ub) {  // 005FB6DF jnb 0x005FB6E9
        c.eax = R32(c.esp + 0x10u);  // 005FB6E1 mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 005FB6E5 add eax, edi
        goto loc_005FB6FE;  // 005FB6E7 jmp 0x005FB6FE
    }
    c.ecx = c.esi + 0x3u;  // 005FB6E9 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005FB6EC push ecx
    Push(c, c.esi);  // 005FB6ED push esi
    c.ecx = c.esp + 0x18u;  // 005FB6EE lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x005FB6F7);  // 005FB6F2 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 005FB6F7 mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 005FB6FB lea eax, [edi+edx*1]
loc_005FB6FE:
    c.eax = R32(c.eax);  // 005FB6FE mov eax, [eax]
    c.ecx = c.esp + 0x1Cu;  // 005FB700 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005FB704 push ecx
    Push(c, 0x461C4000u);  // 005FB705 push 0x461C4000
    Push(c, c.eax);  // 005FB70A push eax
    CallAt(c, R32(0x922558u), 0x005FB711);  // 005FB70B call [0x00922558]
    c.ecx = R32(c.esp + 0x24u);  // 005FB711 mov ecx, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 005FB715 add esp, 0x0C
    c.esi = c.esi + 1u;  // 005FB718 inc esi
    c.eax = 0u;  // 005FB719 xor eax, eax
    c.edi = c.edi + 0x4u;  // 005FB71B add edi, 0x04
    c.edx = c.esi - 0x1u;  // 005FB71E lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 005FB723 setl al
    if (c.eax != 0) goto loc_005FB690;  // 005FB728 jnz 0x005FB690
    c.edi = 0u;  // 005FB72E xor edi, edi
loc_005FB730:
    Push(c, c.ecx);  // 005FB730 push ecx
    c.ecx = c.esp;  // 005FB731 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005FB733 mov [esp+0x10], esp
    Push(c, 0x8091F4u);  // 005FB737 push 0x8091F4
    CallAt(c, 0x0011EB50, 0x005FB741);  // 005FB73C call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005FB746);  // 005FB741 call 0x005BD860
    c.ecx = c.esp;  // 005FB746 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005FB748 mov [esp+0x10], esp
    Push(c, 0x8091E8u);  // 005FB74C push 0x8091E8
    CallAt(c, 0x0011EB50, 0x005FB756);  // 005FB751 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005FB75B);  // 005FB756 call 0x005BD860
    c.esp = c.esp + 0x4u;  // 005FB75B add esp, 0x04
    Push(c, 0x8091D0u);  // 005FB75E push 0x8091D0
    c.ecx = c.esp + 0x10u;  // 005FB763 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005FB76C);  // 005FB767 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 005FB76C lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005FB770 push eax
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 005FB771 mov byte ptr [esp+0x40], 0x02
    CallAt(c, R32(0x922494u), 0x005FB77C);  // 005FB776 call [0x00922494]
    Push(c, c.eax);  // 005FB77C push eax
    CallAt(c, 0x0011E780, 0x005FB782);  // 005FB77D call 0x0011E780
    c.esp = c.esp + 0x8u;  // 005FB782 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005FB785 lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 005FB789 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x005FB793);  // 005FB78E call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005FB793 mov eax, [0x00921EBC]
    if (c.eax != c.edi) {  // 005FB79A jz 0x005FB7A1
        c.esi = c.eax + 0x4u;  // 005FB79C lea esi, [eax+0x04]
        goto loc_005FB7A3;  // 005FB79F jmp 0x005FB7A3
    }
    c.esi = 0u;  // 005FB7A1 xor esi, esi
loc_005FB7A3:
    c.ecx = c.esp + 0xCu;  // 005FB7A3 lea ecx, [esp+0x0C]
    Push(c, 0x808F5Cu);  // 005FB7A7 push 0x808F5C
    Push(c, c.ecx);  // 005FB7AC push ecx
    CallAt(c, 0x0011D890, 0x005FB7B2);  // 005FB7AD call 0x0011D890
    c.eax = R32(c.eax);  // 005FB7B2 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005FB7B4 mov ecx, [esi]
    Push(c, c.eax);  // 005FB7B6 push eax
    Push(c, c.ecx);  // 005FB7B7 push ecx
    CallAt(c, R32(0x9221A4u), 0x005FB7BE);  // 005FB7B8 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005FB7BE mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005FB7C3 add esp, 0x10
    if (c.eax != c.edi) {  // 005FB7C8 jz 0x005FB7CF
        c.eax = c.eax + 0x4u;  // 005FB7CA add eax, 0x04
        goto loc_005FB7D1;  // 005FB7CD jmp 0x005FB7D1
    }
    c.eax = 0u;  // 005FB7CF xor eax, eax
loc_005FB7D1:
    c.eax = R32(c.eax);  // 005FB7D1 mov eax, [eax]
    Push(c, 0xDC2D68F1u);  // 005FB7D3 push 0xDC2D68F1
    Push(c, c.eax);  // 005FB7D8 push eax
    CallAt(c, R32(0x9221A4u), 0x005FB7DF);  // 005FB7D9 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005FB7DF mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005FB7E4 add esp, 0x08
    if (c.eax != c.edi) {  // 005FB7E9 jz 0x005FB7F0
        c.esi = c.eax + 0x4u;  // 005FB7EB lea esi, [eax+0x04]
        goto loc_005FB7F2;  // 005FB7EE jmp 0x005FB7F2
    }
    c.esi = 0u;  // 005FB7F0 xor esi, esi
loc_005FB7F2:
    c.edx = c.esp + 0xCu;  // 005FB7F2 lea edx, [esp+0x0C]
    Push(c, 0x80CC9Cu);  // 005FB7F6 push 0x80CC9C
    Push(c, c.edx);  // 005FB7FB push edx
    CallAt(c, 0x0011D890, 0x005FB801);  // 005FB7FC call 0x0011D890
    c.eax = R32(c.eax);  // 005FB801 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005FB803 mov ecx, [esi]
    Push(c, c.eax);  // 005FB805 push eax
    Push(c, c.ecx);  // 005FB806 push ecx
    CallAt(c, R32(0x9221A4u), 0x005FB80D);  // 005FB807 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 005FB80D add esp, 0x10
    Push(c, 0x8087A4u);  // 005FB810 push 0x8087A4
    c.ecx = c.esp + 0x10u;  // 005FB815 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005FB81E);  // 005FB819 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 005FB81E lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005FB822 push eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 005FB823 mov byte ptr [esp+0x40], 0x03
    CallAt(c, R32(0x922308u), 0x005FB82E);  // 005FB828 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 005FB82E add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 005FB831 lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 005FB835 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x005FB83F);  // 005FB83A call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005FB83F mov ecx, [0x00921EBC]
    Push(c, c.ecx);  // 005FB845 push ecx
    W32(c.ecx + 0x8A0u, 0x2u);  // 005FB846 mov dword ptr [ecx+0x8A0], 0x02
    c.ecx = c.esp;  // 005FB850 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005FB852 mov [esp+0x10], esp
    Push(c, 0x804DBCu);  // 005FB856 push 0x804DBC
    CallAt(c, 0x0011EB50, 0x005FB860);  // 005FB85B call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005FB865);  // 005FB860 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005FB865 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005FB86A add esp, 0x04
    if (c.eax != c.edi) {  // 005FB86F jz 0x005FB876
        c.eax = c.eax + 0x4u;  // 005FB871 add eax, 0x04
        goto loc_005FB878;  // 005FB874 jmp 0x005FB878
    }
    c.eax = 0u;  // 005FB876 xor eax, eax
loc_005FB878:
    c.esi = R32(c.eax);  // 005FB878 mov esi, [eax]
    Push(c, 0xCu);  // 005FB87A push 0x0C
    CallAt(c, R32(0x922928u), 0x005FB882);  // 005FB87C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FB882 add esp, 0x04
    if (c.eax != c.edi) {  // 005FB887 jz 0x005FB89B
        W32(c.eax, 0x7F5BA0u);  // 005FB889 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5DC7E0u);  // 005FB88F mov dword ptr [eax+0x04], 0x5DC7E0
        W32(c.eax + 0x8u, c.esi);  // 005FB896 mov [eax+0x08], esi
        goto loc_005FB89D;  // 005FB899 jmp 0x005FB89D
    }
    c.eax = 0u;  // 005FB89B xor eax, eax
loc_005FB89D:
    Push(c, c.edi);  // 005FB89D push edi
    Push(c, c.eax);  // 005FB89E push eax
    Push(c, c.esi);  // 005FB89F push esi
    Push(c, c.edi);  // 005FB8A0 push edi
    Push(c, c.edi);  // 005FB8A1 push edi
    Push(c, c.edi);  // 005FB8A2 push edi
    CallAt(c, R32(0x92216Cu), 0x005FB8A9);  // 005FB8A3 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FB8A9 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FB8AE add esp, 0x18
    if (c.eax != c.edi) {  // 005FB8B3 jz 0x005FB8BA
        c.eax = c.eax + 0x4u;  // 005FB8B5 add eax, 0x04
        goto loc_005FB8BC;  // 005FB8B8 jmp 0x005FB8BC
    }
    c.eax = 0u;  // 005FB8BA xor eax, eax
loc_005FB8BC:
    c.esi = R32(c.eax);  // 005FB8BC mov esi, [eax]
    Push(c, 0xCu);  // 005FB8BE push 0x0C
    CallAt(c, R32(0x922928u), 0x005FB8C6);  // 005FB8C0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FB8C6 add esp, 0x04
    if (c.eax != c.edi) {  // 005FB8CB jz 0x005FB8DF
        W32(c.eax, 0x7F5BA0u);  // 005FB8CD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C4720u);  // 005FB8D3 mov dword ptr [eax+0x04], 0x5C4720
        W32(c.eax + 0x8u, c.esi);  // 005FB8DA mov [eax+0x08], esi
        goto loc_005FB8E1;  // 005FB8DD jmp 0x005FB8E1
    }
    c.eax = 0u;  // 005FB8DF xor eax, eax
loc_005FB8E1:
    Push(c, c.edi);  // 005FB8E1 push edi
    Push(c, c.eax);  // 005FB8E2 push eax
    Push(c, c.esi);  // 005FB8E3 push esi
    Push(c, c.edi);  // 005FB8E4 push edi
    Push(c, c.edi);  // 005FB8E5 push edi
    Push(c, c.edi);  // 005FB8E6 push edi
    CallAt(c, R32(0x92216Cu), 0x005FB8ED);  // 005FB8E7 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FB8ED mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FB8F2 add esp, 0x18
    if (c.eax != c.edi) {  // 005FB8F7 jz 0x005FB8FE
        c.eax = c.eax + 0x4u;  // 005FB8F9 add eax, 0x04
        goto loc_005FB900;  // 005FB8FC jmp 0x005FB900
    }
    c.eax = 0u;  // 005FB8FE xor eax, eax
loc_005FB900:
    c.esi = R32(c.eax);  // 005FB900 mov esi, [eax]
    Push(c, 0xCu);  // 005FB902 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FB90A);  // 005FB904 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FB90A add esp, 0x04
    if (c.eax != c.edi) {  // 005FB90F jz 0x005FB923
        W32(c.eax, 0x7F5BA0u);  // 005FB911 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F9330u);  // 005FB917 mov dword ptr [eax+0x04], 0x5F9330
        W32(c.eax + 0x8u, c.esi);  // 005FB91E mov [eax+0x08], esi
        goto loc_005FB925;  // 005FB921 jmp 0x005FB925
    }
    c.eax = 0u;  // 005FB923 xor eax, eax
loc_005FB925:
    Push(c, c.edi);  // 005FB925 push edi
    Push(c, c.eax);  // 005FB926 push eax
    Push(c, c.esi);  // 005FB927 push esi
    Push(c, c.edi);  // 005FB928 push edi
    Push(c, c.edi);  // 005FB929 push edi
    Push(c, c.edi);  // 005FB92A push edi
    CallAt(c, R32(0x92216Cu), 0x005FB931);  // 005FB92B call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FB931 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FB936 add esp, 0x18
    if (c.eax != c.edi) {  // 005FB93B jz 0x005FB942
        c.eax = c.eax + 0x4u;  // 005FB93D add eax, 0x04
        goto loc_005FB944;  // 005FB940 jmp 0x005FB944
    }
    c.eax = 0u;  // 005FB942 xor eax, eax
loc_005FB944:
    c.esi = R32(c.eax);  // 005FB944 mov esi, [eax]
    Push(c, 0xCu);  // 005FB946 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FB94E);  // 005FB948 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FB94E add esp, 0x04
    if (c.eax != c.edi) {  // 005FB953 jz 0x005FB967
        W32(c.eax, 0x7F5BA0u);  // 005FB955 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5DC640u);  // 005FB95B mov dword ptr [eax+0x04], 0x5DC640
        W32(c.eax + 0x8u, c.esi);  // 005FB962 mov [eax+0x08], esi
        goto loc_005FB969;  // 005FB965 jmp 0x005FB969
    }
    c.eax = 0u;  // 005FB967 xor eax, eax
loc_005FB969:
    Push(c, c.edi);  // 005FB969 push edi
    Push(c, c.eax);  // 005FB96A push eax
    Push(c, c.esi);  // 005FB96B push esi
    Push(c, c.edi);  // 005FB96C push edi
    Push(c, c.edi);  // 005FB96D push edi
    Push(c, c.edi);  // 005FB96E push edi
    CallAt(c, R32(0x92216Cu), 0x005FB975);  // 005FB96F call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FB975 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FB97A add esp, 0x18
    if (c.eax != c.edi) {  // 005FB97F jz 0x005FB986
        c.eax = c.eax + 0x4u;  // 005FB981 add eax, 0x04
        goto loc_005FB988;  // 005FB984 jmp 0x005FB988
    }
    c.eax = 0u;  // 005FB986 xor eax, eax
loc_005FB988:
    c.esi = R32(c.eax);  // 005FB988 mov esi, [eax]
    Push(c, 0xCu);  // 005FB98A push 0x0C
    CallAt(c, R32(0x922928u), 0x005FB992);  // 005FB98C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FB992 add esp, 0x04
    if (c.eax != c.edi) {  // 005FB997 jz 0x005FB9AB
        W32(c.eax, 0x7F5BA0u);  // 005FB999 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F4780u);  // 005FB99F mov dword ptr [eax+0x04], 0x5F4780
        W32(c.eax + 0x8u, c.esi);  // 005FB9A6 mov [eax+0x08], esi
        goto loc_005FB9AD;  // 005FB9A9 jmp 0x005FB9AD
    }
    c.eax = 0u;  // 005FB9AB xor eax, eax
loc_005FB9AD:
    Push(c, c.edi);  // 005FB9AD push edi
    Push(c, c.eax);  // 005FB9AE push eax
    Push(c, c.esi);  // 005FB9AF push esi
    Push(c, c.edi);  // 005FB9B0 push edi
    Push(c, c.edi);  // 005FB9B1 push edi
    Push(c, c.edi);  // 005FB9B2 push edi
    CallAt(c, R32(0x92216Cu), 0x005FB9B9);  // 005FB9B3 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FB9B9 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FB9BE add esp, 0x18
    if (c.eax != c.edi) {  // 005FB9C3 jz 0x005FB9CA
        c.eax = c.eax + 0x4u;  // 005FB9C5 add eax, 0x04
        goto loc_005FB9CC;  // 005FB9C8 jmp 0x005FB9CC
    }
    c.eax = 0u;  // 005FB9CA xor eax, eax
loc_005FB9CC:
    c.esi = R32(c.eax);  // 005FB9CC mov esi, [eax]
    Push(c, 0xCu);  // 005FB9CE push 0x0C
    CallAt(c, R32(0x922928u), 0x005FB9D6);  // 005FB9D0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FB9D6 add esp, 0x04
    if (c.eax != c.edi) {  // 005FB9DB jz 0x005FB9EF
        W32(c.eax, 0x7F5BA0u);  // 005FB9DD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F9E90u);  // 005FB9E3 mov dword ptr [eax+0x04], 0x5F9E90
        W32(c.eax + 0x8u, c.esi);  // 005FB9EA mov [eax+0x08], esi
        goto loc_005FB9F1;  // 005FB9ED jmp 0x005FB9F1
    }
    c.eax = 0u;  // 005FB9EF xor eax, eax
loc_005FB9F1:
    Push(c, c.edi);  // 005FB9F1 push edi
    Push(c, c.eax);  // 005FB9F2 push eax
    Push(c, c.esi);  // 005FB9F3 push esi
    Push(c, c.edi);  // 005FB9F4 push edi
    Push(c, c.edi);  // 005FB9F5 push edi
    Push(c, c.edi);  // 005FB9F6 push edi
    CallAt(c, R32(0x92216Cu), 0x005FB9FD);  // 005FB9F7 call [0x0092216C]
    c.eax = R32(c.esp + 0x28u);  // 005FB9FD mov eax, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 005FBA01 add esp, 0x18
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005FBA06 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 005FBA0E jz 0x005FBA19
        Push(c, c.eax);  // 005FBA10 push eax
        CallAt(c, 0x002F5E10, 0x005FBA16);  // 005FBA11 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005FBA16 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 005FBA19 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 005FBA1D pop edi
    c.esi = Pop(c);  // 005FBA1E pop esi
    W32(c.fs_base, c.ecx);  // 005FBA1F mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005FBA26 pop ebp
    c.esp = c.esp + 0x34u;  // 005FBA27 add esp, 0x34
    return Ret(c);  // 005FBA2A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005BA7C0) { decomp::BroLvl_gela_HanomagBredaMg(ctx); }
DECOMP_FUNC(005C3680) { decomp::BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800_EndOn_gela_dyn_vehicles2(ctx); }
DECOMP_FUNC(005C5E10) { decomp::BroLvl_gela_EndScene(ctx); }
DECOMP_FUNC(005C6F30) { decomp::BroLvl_gela_SetupSquad(ctx); }
DECOMP_FUNC(005CB0C0) { decomp::BroLvl_gela_Event2Igc(ctx); }
DECOMP_FUNC(005D4100) { decomp::BroLvl_gela_TankMg34Turret_2(ctx); }
DECOMP_FUNC(005D4540) { decomp::BroLvl_gela_BuildingTriggers(ctx); }
DECOMP_FUNC(005D4A30) { decomp::BroLvl_gela_Event11Searchlight(ctx); }
DECOMP_FUNC(005D7E40) { decomp::BroLvl_gela_Event2SuppressFire(ctx); }
DECOMP_FUNC(005E51F0) { decomp::BroLvl_gela_Event8TankBlown(ctx); }
DECOMP_FUNC(005E7200) { decomp::BroLvl_gela_Event8ShermanAmbient(ctx); }
DECOMP_FUNC(005EB620) { decomp::BroLvl_gela_CheckpointBeachIgc(ctx); }
DECOMP_FUNC(005F3BB0) { decomp::BroLvl_gela_Event8Start(ctx); }
DECOMP_FUNC(005F7D3D) { decomp::BroLvl_gela_DynArray_Resize_SetEntFlag4000000_targetname(ctx); }
DECOMP_FUNC(005FAED0) { decomp::BroLvl_gela_Start_Event6BunkerGate(ctx); }
DECOMP_FUNC(005FB560) { decomp::BroLvl_gela_QueueNotify_GetCvarInt_skipto(ctx); }
